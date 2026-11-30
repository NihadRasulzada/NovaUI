# NovaUI — Updated Architecture Roadmap

> **Yenilənmə tarixi:** 30 noyabr 2026  
> **Əsas:** təqdim edilmiş son `include/`, `src/` və `examples/` kod snapshot-u.  
> **Məqsəd:** artıq implement edilmiş işləri təkrar task kimi göstərmədən, NovaUI-nın növbəti arxitektura mərhələlərini prioritetləşdirmək.

---

## 0. Mövcud vəziyyət

### 0.1. Artıq implement edilmiş təməl — təkrar task deyil

Aşağıdakı işlər təqdim edilmiş kodda görünür və roadmap-dan ayrıca development task kimi çıxarılıb:

- `Node::Render()` artıq `Display*`, `Window` və `GC` qəbul etmir; `INodeRenderPort` abstraksiyasından istifadə edir.
- `INodeRenderPort` və `X11NodeRenderAdapter` ayrılıb. `TextNode` X11 `XImage`, `Visual` və `XPutImage` əməliyyatlarını birbaşa icra etmir.
- `Rect`, `Size` və `LayoutMetrics` tipləri yaradılıb. Text üçün `ascent`/`descent` məlumatı ümumi `Rect`-dən ayrıdır.
- `RowNode` və `ColumnNode` üçün ilkin `Layout()` və `Arrange()` mərhələləri mövcuddur.
- `Row` və `Column` kompozisiyası, child-ların ardıcıl yerləşdirilməsi və `gap` parametri mövcuddur.
- FreeType inteqrasiyası, font yükləmə, UTF-8 decoding, glyph lookup, kerning, sadə line wrapping və glyph rasterization işlənib.
- `Application` üçün root factory, title, run lifecycle və X11 event loop mövcuddur.

Bunlar hazırkı arxitekturanın başlanğıc nöqtəsidir. Eyni işləri sıfırdan qurmaq lazım deyil.

### 0.2. Hazırkı kodda qalan əsas məhdudiyyətlər

| Sahə          | Hazırkı vəziyyət                                                                                            | Nəticə                                                                   |
| ------------- | ----------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------ |
| Geometry      | `Rect` və `Size` var, amma əsas layout kontraktı hələ `LayoutMetrics` və baseline koordinatları üzərindədir | Ümumi widget-lər üçün vahid ölçü/yerləşdirmə modeli tamamlanmayıb        |
| Layout        | `Layout()` constraints almır; `Arrange(x, baselineY)` istifadə olunur                                       | Min/max ölçü, available space və alignment yoxdur                        |
| Row/Column    | `gap` yerləşdirmədə istifadə olunur, amma ölçü hesablamasına daxil edilmir                                  | Ölçülən nəticə faktiki yerləşdirilən ölçüdən kiçik ola bilər             |
| Ownership     | Child-lar və root `std::shared_ptr<Node>` ilə saxlanılır                                                    | Eyni node bir neçə parent-ə verilə bilər; single-parent qaydası qorunmur |
| Rendering     | Render port yalnız `DrawText()` təmin edir                                                                  | Rectangle, fill, clipping və digər widget əməliyyatları yoxdur           |
| Platform      | `Application.hpp/.cpp` birbaşa X11 istifadə edir                                                            | X11 hələ UI/application sərhədindən çıxarılmayıb                         |
| Text          | `FontManager` font resursu, decoding, layout, wrapping və rasterization işlərini birləşdirir                | Ölçmə və rasterization alqoritmləri təkrarlanır; cache və shaping yoxdur |
| Events        | Yalnız `Expose` və `ClientMessage` idarə olunur                                                             | Mouse, keyboard, resize, focus və click yoxdur                           |
| Invalidation  | Hər redraw zamanı `Layout()` və `Rasterize()` yenidən çağırılır                                             | Lazımsız hesablamalar və rasterization baş verir                         |
| Style/widgets | Ümumi style modeli və interaktiv widget-lər yoxdur                                                          | Button, border, radius və digər komponentlər üçün baza çatışmır          |

---

# 1. Hədəf arxitektura

NovaUI üçün hədəf yenə **layered architecture + Ports and Adapters + Dependency Inversion** yanaşmasıdır. Ayrı process-lər və mikroservislər lazım deyil; eyni process daxilində sərhədləri aydın olan modular library kifayətdir.

```text
Application
  ├── UI Tree
  ├── Layout
  ├── Rendering API
  ├── Text Engine
  └── Platform Contracts
          ▲
          │ implements / adapts
      X11 Backend

Core
  ├── Geometry
  ├── Color / basic types
  └── Common utilities
```

| Modul         | Məsuliyyət                                                            | Asılı olmamalıdır                  |
| ------------- | --------------------------------------------------------------------- | ---------------------------------- |
| Core          | Geometry, ölçü tipləri, rəng və ümumi value type-lar                  | X11, FreeType                      |
| UI            | Node tree, widget-lər, parent-child əlaqəsi və UI state               | X11 handle-ları                    |
| Layout        | Constraints, measure, arrange, alignment                              | Native window API                  |
| Rendering API | Painter əməliyyatları, clipping, draw contract-ları                   | Xlib                               |
| Text          | Font resource, text layout, shaping-ə hazırlıq və glyph rasterization | X11 window/GC                      |
| Platform      | Window və platformadan müstəqil event contract-ları                   | UI widget-lərinin daxili detalları |
| X11 Backend   | Xlib, native window, XImage və event translation                      | UI layout qaydaları                |
| Application   | Lifecycle və modulların koordinasiyası                                | Xlib-in aşağı səviyyəli detalları  |

**Əsas dependency qaydası:** `Core`, `UI`, `Layout` və `Text` X11-i include/link etməməlidir. X11 yalnız backend target-də qalmalıdır. FreeType də mümkün qədər Text Engine-in implementasiya detalı olmalıdır; `FT_Face` kimi tiplər public UI header-lərinə çıxmamalıdır.

---

# 2. Qalan işlər — prioritetləşdirilmiş roadmap

## Phase 1 — Geometry və Layout kontraktını tamamlamaq

**Prioritet: P0 — növbəti əsas iş**

**Məqsəd:** mövcud `Rect`, `Size`, `LayoutMetrics`, `Layout()` və `Arrange()` təməlini constraints əsaslı ümumi layout modelinə çevirmək.

### Hazırda olan

- `Rect` və `Size` mövcuddur.
- `LayoutMetrics` ölçü ilə yanaşı text baseline metriklərini saxlayır.
- `RowNode` və `ColumnNode` child-ları ölçür və yerləşdirir.

### Qalan işlər

1. `Size` ümumi komponent ölçüsü, `Rect` isə mövqe və yekun bounds üçün istifadə olunsun. Bu tiplərin semantikası və koordinat sistemi sənədləşdirilsin.
2. Text-ə məxsus `ascent`, `descent` və baseline məlumatı ümumi ölçü modelindən ayrıca layout metadata kimi saxlanılsın.
3. `Constraints` modeli əlavə edilsin: ilkin mərhələdə minimum və maksimum width/height kifayətdir.
4. `Layout()` constraints qəbul edən `Measure(constraints)` kontraktına keçirilsin. Nəticə desired size və lazım olduqda baseline metadata qaytarsın.
5. `Arrange(x, baselineY)` yekun `Rect` qəbul edən formaya keçirilsin. Arrange ölçünü yenidən hesablamasın; parent-in ayırdığı sahəni tətbiq etsin.
6. `Node::m_x` və `Node::m_y` public saxlanılmasın. Yerləşdirmə məlumatı encapsulate edilsin.
7. Koordinatların top-left, baseline və local/parent space mənaları dəqiq müəyyən edilsin.
8. **Row/Column gap ölçü hesablamasına daxil edilsin.** Hazırkı `RowNode::Layout()` width-ə gap-ləri, `ColumnNode::Layout()` isə height-ə gap-ləri əlavə etmir; `Arrange()` isə həmin gap-ləri tətbiq edir.
9. Empty container, bir child, nested container və fərqli ascent/descent dəyərləri üçün davranış testlərlə sabitləşdirilsin.
10. Sonrakı mərhələdə padding, main-axis/cross-axis alignment, min/max size və expand/fill davranışı əlavə edilsin.

### Tövsiyə olunan ardıcıllıq

1. Mövcud `LayoutMetrics` semantikasını dəqiqləşdir.
2. Row/Column gap ölçü uyğunsuzluğunu düzəlt.
3. `Constraints` və measure nəticəsini əlavə et.
4. `Arrange(Rect)` kontraktına keç.
5. Baseline alignment-i ayrıca qayda kimi saxla.
6. Padding və alignment-i mərhələli əlavə et.

### Tamamlanma meyarları

- Measure nəticəsi faktiki arrange olunan ölçü ilə uyğundur.
- Row/Column gap həm ölçüdə, həm yerləşdirmədə nəzərə alınır.
- Nested layout X11 olmadan unit test edilə bilir.
- Text baseline məlumatı ümumi `Rect` semantikasını pozmur.
- Eyni constraints eyni layout nəticəsini verir.

---

## Phase 2 — Node tree ownership və parent invariant

**Prioritet: P0**

**Məqsəd:** node tree-də ownership və lifecycle qaydalarını açıq etmək.

### Hazırkı vəziyyət

`RowNode`, `ColumnNode` və `Application` child/root node-ları `std::shared_ptr<Node>` ilə saxlayır. Kodda single-parent invariant və parent əlaqəsi yoxdur.

### Qalan işlər

1. NovaUI node tree-si üçün qaydanı təsdiqlə: bir node maksimum bir parent-ə sahib ola bilər.
2. Tree ownership üçün `std::unique_ptr<Node>` modelinə keçidi həyata keçir. Container öz child-larının sahibi olsun; `Application` root node-un sahibi olsun.
3. `Row()`, `Column()` və `SetRoot()` factory/API-lərini seçilmiş ownership modelinə uyğunlaşdır.
4. Parent pointer lazım olduqda onu non-owning əlaqə kimi saxla; parent child-ı `shared_ptr` ilə geri sahiblenməsin.
5. Eyni node-un ikinci parent-ə əlavə edilməsini qadağan et və ya açıq detach/attach qaydası müəyyən et.
6. Cycle yaranmasının qarşısını al.
7. Node destruction və child lifecycle davranışını test et.

### Qərar qeydi

Tree strukturu üçün default seçim exclusive ownership olmalıdır. `shared_ptr` yalnız node-un bir neçə müstəqil owner tərəfindən paylaşılması real use-case ilə sübut olunarsa saxlanılsın.

### Tamamlanma meyarları

- Hər node-un maksimum bir parent-i olur.
- Ownership API-dən aydın görünür.
- Parent-child reference cycle mümkün deyil.
- Root və child destruction qaydası proqnozlaşdırılandır.

---

## Phase 3 — Rendering API-ni genişləndirmək və X11 renderer-i təmizləmək

**Prioritet: P0**

**Məqsəd:** mövcud `INodeRenderPort` abstraksiyasını widget-lər üçün yararlı platform-independent Painter contract-a çevirmək.

### Hazırda olan

- `INodeRenderPort` mövcuddur.
- `X11NodeRenderAdapter` X11 `Visual`, `XImage`, pixel conversion və `XPutImage` işlərini görür.
- `TextNode` X11 drawing API-sini birbaşa çağırmır.

### Qalan işlər

1. Mövcud portu birdən-birə yenidən yazmaq əvəzinə ehtiyaca uyğun genişləndir: `DrawText` ilə yanaşı `FillRect`, `DrawRect` və clipping əməliyyatları əlavə et.
2. `TextNode` yalnız text layout/raster nəticəsini render portuna təqdim etsin.
3. `RasterizedCanvas` üçün background-a əvvəlcədən blend edilmiş RGB əvəzinə alpha coverage və ya aydın RGBA kontraktı müəyyən et. Hazırkı ağ background üzərində blend edilmiş canvas fərqli background üzərində düzgün şəffaf görünməyə bilər.
4. Render metodlarının data-nı dəyişməsinə ehtiyac yoxdursa, `RasterizedCanvas` `const` reference ilə ötürülsün.
5. X11 `XImage` və ona aid buffer allocation/free prosesini RAII ilə idarə et.
6. `XFlush()` çağırışı `DrawText()` daxilindən çıxarılsın; frame/draw cycle sonunda bir dəfə flush edilsin.
7. Clipping koordinatlarının local, window və ya device space-dən hansında olduğu müəyyənləşdirilsin.
8. Fake renderer ilə UI rendering contract testləri yazılsın.
9. `X11NodeRenderAdapter.hpp` X11 backend-in header-i kimi saxlanılsın; ümumi UI public API-si onu tələb etməsin.

### İndi edilməməli olanlar

- GPU renderer.
- Draw command buffer və batching.
- Hər draw əməliyyatı üçün ayrıca interface.

Bunlar ölçülə bilən ehtiyac yaranandan sonra nəzərdən keçirilsin.

### Tamamlanma meyarları

- UI node-ları Xlib çağırmır.
- Painter contract text, fill, rectangle və clipping kimi ilkin widget ehtiyaclarını qarşılayır.
- X11 resource lifecycle-ı backend-də RAII ilə idarə olunur.
- Hər node ayrıca `XFlush()` etmir.
- Fake Painter ilə rendering logic test edilə bilir.

---

## Phase 4 — X11 platform backend və Application ayrılması

**Prioritet: P0**

**Məqsəd:** X11 window və event lifecycle-ını `Application`-dan çıxarmaq.

### Hazırkı vəziyyət

`Application.hpp` X11 header-lərini include edir və `Display`, `Window`, `GC`, `XEvent` tiplərini saxlayır. `Application.cpp` `XOpenDisplay`, window creation, event loop və native event handling əməliyyatlarını birbaşa icra edir.

### Qalan işlər

1. Platform window üçün minimal contract müəyyən et: create/destroy, show, title, size və event gözləmə/oxuma.
2. X11 display/window/GC ownership-ını X11 backend resurslarına keçir.
3. `Application` yalnız lifecycle orchestration və UI render axınını idarə etsin.
4. X11 native event-ləri NovaUI platform-independent event-lərinə çevirən adapter yarat.
5. `Application.hpp`-dən X11 header-lərini və native tipləri çıxar.
6. X11 backend-specific header-lər ayrıca backend modulunda qalsın.
7. CMake target dependency-lərini ayır: Core/UI/Layout target-ləri X11-ə link etməsin; X11 yalnız backend target-in dependency-si olsun.
8. Initialization yarıda uğursuz olduqda bütün native resource-ların düzgün azad olunmasını təmin et.
9. Fake platform backend ilə Application lifecycle testləri yaz.

### Tamamlanma meyarları

- `Application` public API-si X11 tiplərini açıqlamır.
- Native window və resource lifecycle backend-dədir.
- X11 event-ləri ümumi NovaUI event modelinə çevrilir.
- Core/UI/Layout X11 olmadan compile və test olunur.

---

## Phase 5 — Text Engine və FontManager refactor

**Prioritet: P1**

**Məqsəd:** font resource management, text layout və glyph rasterization məsuliyyətlərini ayırmaq.

### Hazırkı vəziyyət

`FontManager` hazırda FreeType library/face lifetime-ını, UTF-8 decoding-i, glyph lookup-u, kerning-i, line wrapping-i, ölçməni və rasterization-u eyni sinifdə saxlayır. `Measure()` və `Rasterize()` text traversal məntiqini ayrıca təkrarlayır.

### Qalan işlər

1. `FT_Library` və `FT_Face` üçün RAII wrapper və ya uyğun private implementation qur.
2. Raw FreeType handle saxlayan sinfin copy constructor/assignment davranışını açıq müəyyən et. Default copy qadağan edilsin; ehtiyac varsa move dəstəklənsin.
3. FreeType library lifetime-ını hər `TextNode` üçün ayrıca yaratmaq əvəzinə idarə olunan Text/Font subsystem səviyyəsinə keçir.
4. UTF-8 decoder-i ayrıca, pure və unit-test edilə bilən funksiya/modul et; `std::string`-i dəyişmədən `std::string_view` qəbul etməyi nəzərdən keçir.
5. `Measure()` və `Rasterize()` üçün ortaq `TextLayoutResult` yarat: glyph id, mövqe, advance, line və ölçü məlumatları bir dəfə hesablansın.
6. Glyph bitmap generation həmin layout nəticəsindən istifadə etsin.
7. Font resolution-u `assets/fonts/roboto/Roboto-Regular.ttf` sərt yolundan ayır. Font family/path seçimi konfiqurasiya olunsun.
8. `TextOptions` və `TextNode` property-lərinin əlaqəsini düzəlt. Hazırkı `font` və `font_size` public field-ləri sonradan dəyişdirilsə, artıq yaradılmış `m_manager` avtomatik yenilənmir.
9. Font size, weight, style, foreground/background və max width kimi seçimlərin dəyişmə/invalidation qaydasını müəyyən et.
10. Shaping engine üçün sərhəd saxla. FreeType glyph rasterization və sadə kerning kompleks script shaping ilə eyni deyil.
11. Ərəb dili, bidi və ligature dəstəyi real tələbə çevriləndə HarfBuzz inteqrasiyasını ayrıca mərhələ kimi əlavə et.

### Testlər

- ASCII və multi-byte UTF-8.
- Invalid UTF-8.
- Empty text və newline.
- Line wrapping.
- Kerning.
- Font tapılmadıqda error handling.
- Measure ölçüsü ilə raster nəticəsinin uyğunluğu.
- Text/font option dəyişəndə nəticənin yenilənməsi.

### Tamamlanma meyarları

- FreeType handle ownership və copy/move qaydaları təhlükəsizdir.
- Measure və Rasterize eyni text layout nəticəsindən istifadə edir.
- Font path hard-coded deyil.
- `TextNode` FreeType resource management detallarını daşımır.
- Gələcək shaping engine üçün ayrıca inteqrasiya nöqtəsi var.

---

## Phase 6 — Input Event, Hit Testing və Interaction

**Prioritet: P1**

**Məqsəd:** mouse/keyboard input-u UI tree-yə çatdırmaq və interaktiv widget-lər üçün event sistemi yaratmaq.

### Hazırkı vəziyyət

Event loop hazırda yalnız `Expose` və `ClientMessage` hadisələrini idarə edir. X11 input mask-larında mouse, keyboard və resize event-ləri seçilmir.

### Qalan işlər

1. Platform-independent event modellərini müəyyən et: pointer move/down/up, wheel, key down/up, window resize və focus.
2. X11 event adapter-i native hadisələri həmin modellərə çevirsin.
3. Phase 1-də qurulan node `Rect` bounds-ları ilə hit testing əlavə et.
4. İlk versiyada sadə target dispatch kifayətdir; bubbling/capture modelini ehtiyac yarandıqda əlavə et.
5. Keyboard event-ləri üçün Focus Manager yarat.
6. Drag əməliyyatları üçün pointer capture mexanizmini sonrakı addım kimi əlavə et.
7. Widget API-si üçün callback/event handler contract-ı müəyyən et: məsələn, `Button` üçün `onClick`.
8. UI state dəyişəndə uyğun layout və ya paint invalidation çağırılsın.

### State yanaşması

React hook/Virtual DOM modeli yaratmaq lazım deyil. NovaUI retained-mode C++ toolkit olaraq qala bilər. Widget callback-i adi C++ callback/function ola bilər; tətbiq state-i isə tətbiqin və ya komponentin açıq owner-ında saxlanıla bilər. State dəyişdikdə UI invalidation mexanizmi çağırılsın.

### Tamamlanma meyarları

- UI component-lər `XEvent` tanımır.
- Pointer event-ləri düzgün node-a çatır.
- Click callback-i yalnız uyğun press/release ardıcıllığında çağırılır.
- Keyboard input focus sahibinə çatır.
- Resize root layout-u yeniləyir.

---

## Phase 7 — Layout/Paint Invalidation və Cache

**Prioritet: P1**

**Məqsəd:** dəyişməyən UI üçün lazımsız layout və rasterization işlərini aradan qaldırmaq.

### Hazırkı vəziyyət

`Application::Render()` hər redraw zamanı root `Layout()` çağırır. `TextNode::Render()` hər dəfə `FontManager::Rasterize()` çağırır. `X11NodeRenderAdapter::DrawText()` isə hər çağırışda yeni `XImage` yaradır.

### Qalan işlər

1. `layoutDirty` və `paintDirty` anlayışlarını ayır.
2. Text, font, ölçü, padding və child strukturunu dəyişən setter-lər doğru dirty flag-i qursun.
3. Child layout dəyişəndə parent-ə doğru layout invalidation yayılsın.
4. Yalnız rəng/background kimi dəyişikliklər layout pass tələb etmədən paint invalidation yarada bilsin.
5. Text layout və glyph rasterization üçün cache əlavə et; cache key-ə font identity, size, glyph id/text və raster mode kimi vacib parametrlər daxil olsun.
6. Cache invalidation qaydasını sənədləşdir.
7. XImage allocation və render buffer reuse optimizasiyasını yalnız ölçmə nəticəsinə əsasən et.
8. Layout pass sayı, rasterization sayı və redraw müddəti üçün sadə profiling göstəriciləri əlavə et.

### Tamamlanma meyarları

- Dəyişməyən UI üçün hər redraw-da tam layout aparılmır.
- Dəyişməyən text təkrar rasterize edilmir.
- Layout və paint invalidation bir-birindən ayrıdır.
- Cache köhnəlmiş nəticə qaytarmır.

---

## Phase 8 — Lightweight Style və Widget API

**Prioritet: P2**

**Məqsəd:** mövcud layout, rendering və event sistemlərinin üzərində real UI komponentləri qurmaq.

### Hazırkı vəziyyət

`Color` və `TextOptions` mövcuddur, lakin ümumi style modeli, background/border drawing və interaktiv widget API-si yoxdur.

### Qalan işlər

1. CSS engine yaratmadan sadə value-based style modeli qur.
2. Foreground/background, typography, padding, border width/color və radius property-lərini müəyyən et.
3. Style property-lərinin component-local, inherited və ya theme default olmasını seç.
4. `BorderRadius` və clipping davranışını rendering API-də müəyyən et.
5. Container/Panel kimi sadə kompozisiya komponentləri yarat.
6. `Button`-u mövcud layout + Painter + event callback sisteminin kompozisiyası kimi qur.
7. Button state-lərini əlavə et: normal, hover, pressed, focused və disabled.
8. Daha sonra Image və Input kimi komponentlərə keç.
9. Theme sistemi yalnız bir neçə komponent ortaq default-lara ehtiyac duyanda əlavə edilsin.

### Tamamlanma meyarları

- Widget-lər X11 drawing və layout qaydalarını təkrar implement etmir.
- Button click callback-i və visual state-ləri işləyir.
- Border, radius, padding və background platformadan müstəqil təsvir olunur.
- Style API sadədir və CSS engine-ə çevrilmir.

---

## Phase 9 — Test, Stabilizasiya və Distribution

**Prioritet: P1 / P2**

**Məqsəd:** NovaUI-nı yalnız daxili example-da işləyən prototipdən istifadə edilə bilən C++ library-yə çevirmək.

### Qalan işlər

1. Core Geometry və layout üçün X11-siz unit testlər.
2. Node ownership və lifecycle testləri.
3. Fake Painter ilə UI render contract testləri.
4. Text decoder/layout/rasterization testləri.
5. X11 backend üçün integration testləri.
6. Screenshot/golden rendering testləri.
7. AddressSanitizer və UndefinedBehaviorSanitizer build variantları.
8. Compiler warning-ləri və clean build yoxlaması.
9. Public/private header sərhədlərini müəyyən et.
10. CMake install/export target-ləri və dependency discovery qaydasını hazırla.
11. Font asset resolution və library istifadəçisinin font təmin etmə qaydasını sənədləşdir.
12. README, API documentation və minimal external consumer example əlavə et.

### Tamamlanma meyarları

- Core, Layout və Text testlərinin böyük hissəsi X server olmadan işləyir.
- X11 backend ayrıca integration test olunur.
- Başqa CMake layihəsi NovaUI-nı documented üsulla əlavə edib build edə bilir.
- Təmiz build qovluğundan sıfırdan build uğurludur.

---

# 3. Yenilənmiş development issue-lər

Aşağıdakı issue-lər yalnız qalan işləri əhatə edir. Əvvəlki roadmap-dakı artıq implement edilmiş ilkin task-lar təkrar daxil edilməyib.

| ID            | Issue                                                            | Prioritet | Asılılıq              |
| ------------- | ---------------------------------------------------------------- | --------- | --------------------- |
| NOVA-NEXT-001 | Fix Row/Column measured size to include gaps                     | P0        | —                     |
| NOVA-NEXT-002 | Finalize Geometry and baseline semantics                         | P0        | —                     |
| NOVA-NEXT-003 | Introduce constraint-based Measure and Arrange(Rect) contracts   | P0        | 001, 002              |
| NOVA-NEXT-004 | Enforce exclusive Node ownership and single-parent invariant     | P0        | —                     |
| NOVA-NEXT-005 | Expand INodeRenderPort into a minimal Painter API                | P0        | 002                   |
| NOVA-NEXT-006 | Introduce alpha/coverage-based text raster output                | P1        | 005                   |
| NOVA-NEXT-007 | Add RAII for X11 image resources and centralize frame flush      | P1        | 005                   |
| NOVA-NEXT-008 | Move X11 window lifecycle out of Application                     | P0        | —                     |
| NOVA-NEXT-009 | Add platform-independent event contracts and X11 translation     | P1        | 008                   |
| NOVA-NEXT-010 | Refactor FreeType handles with safe RAII/copy-move semantics     | P1        | —                     |
| NOVA-NEXT-011 | Share TextLayoutResult between measure and rasterization         | P1        | 010                   |
| NOVA-NEXT-012 | Extract UTF-8 decoder and add text pipeline tests                | P1        | —                     |
| NOVA-NEXT-013 | Replace hard-coded font path and synchronize TextOptions changes | P1        | 010, 011              |
| NOVA-NEXT-014 | Implement hit testing and basic event dispatch                   | P1        | 003, 009              |
| NOVA-NEXT-015 | Add focus management and Button callbacks                        | P1        | 014                   |
| NOVA-NEXT-016 | Add layout/paint dirty flags and text caches                     | P1        | 003, 011              |
| NOVA-NEXT-017 | Add lightweight style, border and radius support                 | P2        | 005, 003              |
| NOVA-NEXT-018 | Build Button and other widgets on existing systems               | P2        | 015, 017              |
| NOVA-NEXT-019 | Add unit, integration and golden rendering tests                 | P1        | Parallel, by module   |
| NOVA-NEXT-020 | Package and export NovaUI through CMake                          | P2        | API boundaries stable |

---

# 4. İndi hansı ardıcıllıqla işləməlisən?

Praktik olaraq növbəti iş ardıcıllığı belə olmalıdır:

1. **Row/Column ölçü hesablamasını düzəlt.** Gap-in ölçüyə daxil olmaması hazırda konkret layout uyğunsuzluğudur.
2. **Geometry və baseline kontraktını yekunlaşdır.** Ümumi komponent ölçüsü ilə text baseline bir-birinə qarışmasın.
3. **Constraints + Measure + Arrange(Rect) modelinə keç.** Padding və alignment-i bundan sonra qur.
4. **Node ownership qaydasını sabitləşdir.** `shared_ptr`-dan exclusive tree ownership-ə keçidi et.
5. **Painter API-ni genişləndir və X11 resource lifecycle-ını təmizlə.** Border, background və button üçün bu lazımdır.
6. **X11-i `Application`-dan çıxar.** Platformadan müstəqil application və event sərhədini qur.
7. **Text Engine-i refactor et.** Xüsusilə FreeType ownership və Measure/Rasterize təkrarını həll et.
8. **Input event və hit testing əlavə et.** Sonra `onClick` və Button state-ləri qur.
9. **Invalidation/cache əlavə et.** UI state dəyişikliklərinin səmərəli render olunmasını təmin et.
10. **Style və widget-lərə keç.** Border, radius, Button və digər komponentləri artıq sabit sistemlərin üzərində qur.

## Son prinsip

NovaUI üçün indi əsas məsələ daha çox widget yazmaq deyil; artıq yaranmış təməli ardıcıl kontraktlara çevirməkdir. Mövcud `INodeRenderPort`, `Rect`/`Size`, `Row`/`Column` və FreeType pipeline-ını atmaq lazım deyil. Onları mərhələli şəkildə genişləndir, yalnız real məsuliyyət sərhədlərini ayır və hər mərhələni kiçik testlərlə bağla.
