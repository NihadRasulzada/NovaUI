# NovaUI — Architecture Roadmap

> **Yenilənmə tarixi:** 3 dekabr 2026  
> **Kod bazası:** 2 dekabr 2026 tarixli təqdim edilmiş `include/`, `src/` və `examples/` snapshot-u  
> **Məqsəd:** artıq implement edilmiş funksionallığı təkrar task kimi göstərmədən, NovaUI-nın növbəti arxitektura işlərini və hər problemin həlli üçün istifadə olunmalı metodları müəyyənləşdirmək.

> **Qeyd:** təqdim edilmiş snapshot `include/`, `src/` və `examples/` fayllarını əhatə edir. Test qovluğu, CMake konfiqurasiyası və tam repository strukturu snapshot-da olmadığı üçün onların mövcudluğu və vəziyyəti təsdiqlənməyib. Bu sahələr roadmap-da yoxlanılmalı və tamamlanmalı iş kimi saxlanılır.

---

# 0. Mövcud vəziyyət

## 0.1. Artıq implement edilmiş funksionallıq

Aşağıdakı hissələr təqdim edilmiş kodda mövcuddur. Bunlar yeni development task kimi yenidən yazılmamalıdır.

| Sahə                 | Mövcud implementasiya                                                                                                                                                   | Status                                                           |
| -------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------- |
| Node ownership       | `Application`, `RowNode` və `ColumnNode` child node-ları `std::unique_ptr<Node>` ilə saxlayır. `SetRoot`, `Row` və `Column` API-ləri də bu ownership modelinə uyğundur. | Tamamlanıb                                                       |
| Node lifecycle       | `Node` üçün virtual destructor, `Render`, `Layout` və `Arrange` metodları mövcuddur.                                                                                    | İlkin kontrakt mövcuddur                                         |
| Geometry tipləri     | `Rect`, `Size` və `LayoutMetrics` yaradılıb.                                                                                                                            | Tiplər mövcuddur, ümumi layout kontraktında tam istifadə edilmir |
| Row layout           | `RowNode::Layout()` child width-lərini və aradakı `gap` dəyərlərini hesablayır; ascent/descent əsasında hündürlük müəyyən edilir.                                       | Gap hesablaması tamamlanıb                                       |
| Column layout        | `ColumnNode::Layout()` maksimum child width-ünü, child hündürlüklərinin cəmini və aradakı `gap` dəyərlərini hesablayır.                                                 | Gap hesablaması tamamlanıb                                       |
| Child validation     | `RowNode` və `ColumnNode` constructor-ları null child qəbul etmir.                                                                                                      | Tamamlanıb                                                       |
| Text rendering       | FreeType font yükləmə, UTF-8 decoding, glyph lookup, kerning, sadə avtomatik line wrapping və glyph rasterization mövcuddur.                                            | İlkin pipeline mövcuddur                                         |
| Text ölçülməsi       | `FontManager::Measure()` text üçün width, height, ascent və descent hesablayır.                                                                                         | İlkin implementasiya mövcuddur                                   |
| Text drawing sərhədi | `TextNode` və `ButtonNode` X11 API-sini birbaşa çağırmır; `INodeRenderPort` üzərindən render edir.                                                                      | İlkin abstraksiya mövcuddur                                      |
| X11 text renderer    | `X11NodeRenderAdapter` rasterized canvas-ı X11 `XImage`-ə çevirərək `XPutImage` ilə pəncərəyə çəkir.                                                                    | İlkin backend mövcuddur                                          |
| Application API      | `SetRoot`, `SetTitle` və `Run` lifecycle API-ləri mövcuddur. Root factory `std::unique_ptr<Node>` qaytarır.                                                             | İlkin lifecycle mövcuddur                                        |
| Text builder         | `TextBuilder` və `Text()` API-si text node yaratmaq, foreground/background rəngi və border təyin etmək üçün mövcuddur.                                                  | İlkin builder API tamamlanıb                                     |
| Button builder       | `ButtonBuilder` və `Button()` API-si button node yaratmaq, foreground/background rəngi və border təyin etmək üçün mövcuddur.                                            | İlkin builder API tamamlanıb                                     |
| Button visual        | `ButtonNode` text-i render edir, foreground/background rəngi və border qəbul edir.                                                                                      | Yalnız vizual hissə mövcuddur                                    |
| Border rasterization | `BorderManager::Rasterize()` canvas ətrafına rəngli, düzbucaqlı border əlavə edir.                                                                                      | İlkin implementasiya mövcuddur                                   |
| Style faylları       | `Style`, `LayoutStyle`, `TypographyStyle`, `BackgroundStyle`, `BoxStyle` və `BorderStyle` faylları yaradılıb.                                                           | Əsasən skelet səviyyəsindədir                                    |

### Vacib düzəlişlər

- `RowNode::Layout()` artıq `gap` dəyərlərini ümumi width-ə əlavə edir. `ColumnNode::Layout()` da `gap` dəyərlərini ümumi height-ə əlavə edir. Əvvəlki roadmap-da olan **“Fix Row/Column measured size to include gaps”** task-ı bağlanmalıdır və aktiv işlər siyahısında qalmamalıdır.
- `Node::m_x` və `Node::m_y` public deyil, `protected` sahələrdir. Onları public-dən private-a keçirmək kimi task lazım deyil. Bununla belə, gələcək layout kontraktında bu koordinatları vahid `Rect` bounds daxilində idarə etmək daha düzgündür.
- `TextNode` daxilindəki `font` və `font_size` sahələri `private`-dır. Problem onların public olması deyil; problem font parametrlərinin node yaradıldıqdan sonra yenilənməsi üçün setter və resurs yeniləmə mexanizminin olmamasıdır.
- Builder API-ləri, `BorderManager` və `ButtonNode` artıq yaradılıb. Roadmap bunları sıfırdan yaratmağı yox, mövcud implementasiyanı ümumi arxitekturaya inteqrasiya etməyi planlaşdırmalıdır.

## 0.2. Hazırkı API və komponentlərin real əhatəsi

### Text və Button builder-ləri

`TextBuilder` və `ButtonBuilder` fluent builder yanaşması ilə node yaradır. Hər ikisi `Build()` vasitəsilə `std::unique_ptr<Node>` qaytarır. Foreground rəngi, background rəngi və border parametrləri verilə bilir.

Bu API-ni yenidən dizayn etmək hazırda prioritet deyil. İlk növbədə mövcud API-nin validation qaydaları və daxili implementasiyası vahidləşdirilməlidir.

### BorderManager

`BorderManager` hazırda ümumi draw primitive deyil. O, mövcud `RasterizedCanvas`-ı qəbul edir, ətrafına border rəngində sahə əlavə edir və yeni canvas qaytarır. `TextNode` və `ButtonNode` bu nəticəni `DrawText()` vasitəsilə render edir.

Hazırda aşağıdakılar mövcud deyil:

- Ümumi `FillRect` və `DrawRect` renderer əməliyyatları.
- Rounded corner və radius rasterization.
- Clipping contract-ı.
- Widget-lərdən asılı olmayan ümumi background/border drawing sistemi.

### ButtonNode

`ButtonNode` hazırda TextNode-a bənzər şəkildə öz `FontManager` obyektindən istifadə edir, text canvas-ı rasterize edir və border əlavə edir. Mouse/keyboard event qəbul etmir, callback saxlamır və hover/pressed/focused/disabled state-ləri yoxdur. Buna görə bu komponent hazırda **interaktiv Button widget deyil, Button görünüşünün ilkin implementasiyasıdır**.

### Style sistemi

Style faylları yaradılıb, lakin `Style` hələ node-lərin ümumi style mənbəyi kimi istifadə edilmir. `LayoutStyle` daxilində `gap` sahəsi var; `BorderStyle` daxilində width və color aktivdir. Typography, background və box style faylları əsasən gələcək property-lər üçün placeholder-dır.

`RowNode` və `ColumnNode` gap-i birbaşa öz sahələrində saxlayır. Buna görə style fayllarının mövcudluğu ümumi style sisteminin artıq implement edildiyi mənasına gəlmir.

## 0.3. Hazırda qalan əsas arxitektura problemləri

| Sahə               | Hazırkı vəziyyət                                                                                      | Problem / nəticə                                                                        |
| ------------------ | ----------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------- |
| Geometry           | `Rect` və `Size` mövcuddur, amma əsas layout `LayoutMetrics` və baseline koordinatları ilə işləyir.   | Ümumi widget ölçüsü, yerləşmə və text baseline vahid kontrakta salınmayıb.              |
| Layout             | `Node::Layout()` constraint qəbul etmir; `Arrange(int x, int baselineY)` istifadə olunur.             | Available space, min/max ölçü və alignment dəstəyi yoxdur.                              |
| Node bounds        | `Node` `m_x` və `m_y` saxlayır; `m_y` baseline koordinatıdır.                                         | Node-un real top-left bounds məlumatı ayrıca saxlanmır.                                 |
| Rendering          | `INodeRenderPort` yalnız `DrawText()` təmin edir.                                                     | Ümumi widget drawing üçün fill, rectangle və clipping əməliyyatları çatışmır.           |
| Raster format      | `FontManager` foreground rəngini background-a əvvəlcədən blend edib RGB canvas yaradır.               | Canvas başqa background üzərində şəffaf kompozisiya edilə bilmir.                       |
| X11 resource       | Hər `DrawText()` çağırışında yeni `XImage` və pixel buffer yaradılır.                                 | Resource idarəetməsi və təkrar istifadə optimallaşdırılmayıb.                           |
| Platform           | `Application.hpp/.cpp` birbaşa X11 istifadə edir; başlanğıc window ölçüsü 1600x1200 sabit verilib.    | Application və platform backend ayrılmayıb; ölçü və resize idarəetməsi ümumi API deyil. |
| Events             | Event loop yalnız `Expose` və `ClientMessage` emal edir; yalnız `ExposureMask` seçilib.               | Mouse, keyboard, resize və focus event-ləri yoxdur.                                     |
| Text Engine        | `FontManager` font lifetime, decoding, ölçmə, wrapping və rasterization işlərini birləşdirir.         | Məsuliyyətlər ayrılmayıb; `Measure()` və `Rasterize()` traversal-i təkrarlayır.         |
| Font ownership     | `FT_Library` və `FT_Face` raw handle kimi saxlanılır; copy əməliyyatları qadağan edilməyib.           | Default copy double-free və resource ownership problemi yarada bilər.                   |
| Invalidation       | Hər Expose render zamanı root layout yenidən hesablanır; hər text render-də yenidən rasterize edilir. | Dəyişməyən UI üçün lazımsız hesablama var.                                              |
| Style              | Style faylları əsasən skeleton-dur; Text və Button ayrı-ayrılıqda style saxlayır.                     | Ortaq style property-ləri və tətbiq qaydası yoxdur.                                     |
| Interaction        | Button yalnız vizual render edir.                                                                     | Click, focus və visual interaction state-ləri yoxdur.                                   |
| Builder validation | TextBuilder və ButtonBuilder rəng parse məntiqini təkrarlayır; validation davranışları eyni deyil.    | Eyni API-lər arasında fərqli validation nəticələri yarana bilər.                        |

---

# 1. Hədəf arxitektura

NovaUI üçün hədəf **layered architecture + Ports and Adapters + Dependency Inversion** yanaşması olaraq qalır. Ayrı process və mikroservis arxitekturasına ehtiyac yoxdur. Eyni process daxilində sərhədləri aydın olan modular C++ library kifayətdir.

```text
Application
  ├── UI Tree
  ├── Layout Engine
  ├── Event Dispatch
  ├── Painter / Rendering API
  ├── Text Engine
  └── Platform Contracts
          ▲
          │ implements / adapts
      X11 Backend

Core
  ├── Geometry
  ├── Color / basic value types
  └── Common utilities
```

| Modul         | Məsuliyyət                                                         | Asılı olmamalıdır                  |
| ------------- | ------------------------------------------------------------------ | ---------------------------------- |
| Core          | Geometry, ölçü tipləri, rəng və ümumi value type-lar               | X11, FreeType                      |
| UI            | Node tree, widget-lər, parent-child əlaqəsi və UI state            | X11 handle-ları                    |
| Layout        | Constraints, measure, arrange və alignment                         | Native window API                  |
| Rendering API | Painter əməliyyatları, clipping və draw contract-ları              | Xlib                               |
| Text          | Font resource, text layout, glyph shaping sərhədi və rasterization | X11 window/GC                      |
| Events        | Platform-independent input event-ləri, hit testing və dispatch     | X11 event tipləri                  |
| Platform      | Window və platformadan müstəqil event contract-ları                | UI widget-lərinin daxili detalları |
| X11 Backend   | Xlib, native window, XImage və event translation                   | UI layout qaydaları                |
| Application   | Lifecycle və modulların koordinasiyası                             | Xlib-in aşağı səviyyəli detalları  |

**Əsas dependency qaydası:** `Core`, `UI`, `Layout`, `Text` və `Events` X11 header-lərini include etməməli və X11-ə link etməməlidir. X11 yalnız backend target-də qalmalıdır. FreeType də Text Engine-in implementasiya detalı olmalıdır; `FT_Face` kimi tiplər public UI header-lərinə çıxmamalıdır.

---

# 2. Qalan işlər — prioritetləşdirilmiş roadmap

## Phase 1 — Geometry və Layout kontraktını yekunlaşdırmaq

**Prioritet: P0 — növbəti əsas iş**

**Məqsəd:** mövcud `Rect`, `Size`, `LayoutMetrics`, `Layout()` və `Arrange()` təməlini constraints əsaslı ümumi layout modelinə çevirmək.

### Hazırda olan

- `Rect`, `Size` və `LayoutMetrics` mövcuddur.
- `Node::Layout()` ölçü qaytarır.
- `Node::Arrange(int x, int baselineY)` node-u yerləşdirir.
- `RowNode` və `ColumnNode` child ölçülərini saxlayır və gap-i həm ölçmə, həm yerləşdirmə zamanı nəzərə alır.
- `RowNode` baseline üçün maksimum ascent/descent istifadə edir.
- `ColumnNode` ilk child-ın baseline-ını container baseline-ı kimi istifadə edir.

### Qalan işlər

1. `Size`-ın yalnız ölçünü, `Rect`-in isə mövqe və ölçünü ifadə etməsi qaydasını yekunlaşdır.
2. `LayoutMetrics`-in ümumi ölçü tipi kimi istifadə olunub-olunmayacağını qərarlaşdır. Tövsiyə: ümumi desired size `Size` ilə ifadə olunsun, baseline isə ayrıca text/layout metadata kimi saxlanılsın.
3. `Constraints` modeli əlavə et. İlk mərhələdə minimum və maksimum width/height kifayətdir.
4. `Node::Layout()` kontraktını constraint qəbul edən `Measure(constraints)` metoduna keçir. Nəticə desired size və lazım olduqda baseline metadata qaytarmalıdır.
5. `Arrange(int x, int baselineY)` kontraktını `Arrange(Rect)` formasına keçir. `Arrange` ölçünü yenidən hesablamamalı, parent tərəfindən ayrılmış yekun bounds-u tətbiq etməlidir.
6. Node-un `m_x` və `m_y` sahələrini ayrıca koordinat kimi saxlamaq əvəzinə vahid bounds məlumatına bağla. `m_x/m_y` hazırda `protected` olduğuna görə public/private dəyişiklik task-ı lazım deyil.
7. Koordinat sistemini dəqiqləşdir: top-left, baseline, local space, parent space və window space fərqləri sənədləşdirilsin.
8. Row/Column üçün empty container, bir child, nested container və fərqli ascent/descent ssenarilərini testlərlə sabitləşdir.
9. `gap` mənfi dəyər qəbul etməməlidir. Constructor validation və ya ayrıca `SetGap()` metodu ilə qayda tətbiq edilsin. `gap`-in hazırkı public mutable field olması da nəzərdən keçirilsin.
10. Main-axis və cross-axis alignment davranışını constraints modelindən sonra əlavə et. Padding bu mərhələnin məcburi hissəsi deyil.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Ölçünü hesablamaq:** `Node::Measure(const Constraints&)` — hazırkı `Node::Layout()`-ın yerini almalıdır.
- **Yerləşdirmək:** `Node::Arrange(const Rect&)` — parent tərəfindən təyin olunmuş bounds-u tətbiq etməlidir.
- **Container ölçüsü:** `RowNode::Measure()` child width-lərini, aradakı gap-ləri və baseline metadata-nı birləşdirməlidir. `ColumnNode::Measure()` maksimum width, child height-ləri və gap-ləri hesablamalıdır.
- **Container yerləşdirməsi:** `RowNode::Arrange()` və `ColumnNode::Arrange()` child-lara ayrılmış Rect-ləri ötürməlidir.
- **Bounds əldə etmək:** gələcək `GetBounds()` metodu node-un yerləşdirilmiş Rect məlumatını qaytarmalıdır.
- **Gap validation:** constructor və ya `SetGap()` mənfi dəyəri qəbul etməməlidir.

### Tamamlanma meyarları

- Measure nəticəsi faktiki arrange olunan ölçü ilə uyğundur.
- Row/Column gap həm ölçüdə, həm yerləşdirmədə nəzərə alınır.
- Nested layout X11 olmadan unit test edilə bilir.
- Text baseline metadata-sı ümumi Rect semantikasını pozmur.
- Eyni constraints eyni layout nəticəsini verir.

---

## Phase 2 — Rendering API-ni Painter səviyyəsinə genişləndirmək

**Prioritet: P0**

**Məqsəd:** mövcud `INodeRenderPort` abstraksiyasını Text, Button və gələcək widget-lər üçün istifadə edilə bilən platform-independent Painter contract-a çevirmək.

### Hazırda olan

- `INodeRenderPort` mövcuddur, lakin yalnız `DrawText()` metodu var.
- `X11NodeRenderAdapter` X11 `Visual`, `XImage`, pixel conversion və `XPutImage` işlərini görür.
- TextNode və ButtonNode Xlib çağırışlarını birbaşa icra etmir.
- BorderManager canvas üzərində düzbucaqlı border yarada bilir, amma bu ümumi Painter primitive deyil.

### Qalan işlər

1. `INodeRenderPort`-u minimal Painter contract-a genişləndir. İlk mərhələdə `FillRect`, `DrawRect` və mövcud `DrawText` kifayətdir.
2. Clipping ehtiyacı üçün vahid koordinat contract-ı müəyyən et. Lazım olduqda `PushClip`/`PopClip` və ya ekvivalent clip metodları əlavə et.
3. Rounded rectangle və radius əməliyyatlarını yalnız clipping və əsas shape rendering sabitləşəndən sonra əlavə et.
4. `RasterizedCanvas` üçün alpha coverage və ya RGBA formatı müəyyən et. Hazırkı canvas foreground rəngini background-a əvvəlcədən blend edir; buna görə başqa background üzərində düzgün şəffaflıq təmin edilmir.
5. Render metodları canvas məlumatını dəyişmirsə, `RasterizedCanvas`-ı const reference ilə qəbul et.
6. `X11NodeRenderAdapter` yalnız Painter contract-ını implement etsin; UI node-ları X11 `Visual`, `XImage` və `GC` bilməsin.
7. Rendering contract üçün Fake Painter yarat və X11 olmadan drawing əməliyyatlarını test et.
8. GPU renderer, draw command buffer və batching bu mərhələyə daxil deyil. Ölçülə bilən performans ehtiyacı yaranana qədər təxirə salınsın.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Sadə sahə çəkmək:** Painter-in `FillRect()` metodu.
- **Kontur çəkmək:** Painter-in `DrawRect()` metodu.
- **Text canvas çəkmək:** mövcud `DrawText()` metodu; sonradan ümumiləşdirilərsə `DrawImage()` kimi adlandırıla bilər.
- **Clipping:** Painter-in `PushClip()` və `PopClip()` metodları və ya eyni məsuliyyəti daşıyan clip API-si.
- **X11 implementasiyası:** `X11NodeRenderAdapter` bu metodları Xlib əməliyyatlarına çevirməlidir.
- **Rendering testləri:** Fake Painter çağırılan draw metodlarını qeydə almalı və gözlənilən əməliyyatları yoxlamalıdır.

### Tamamlanma meyarları

- UI node-ları Xlib çağırmır.
- Painter contract Text, fill, rectangle və clipping üçün ilkin ehtiyacları qarşılayır.
- Border və background widget-lər tərəfindən ayrıca X11 kodu yazılmadan çəkilə bilir.
- Fake Painter ilə rendering logic test edilir.

---

## Phase 3 — X11 platform backend və Application ayrılması

**Prioritet: P0**

**Məqsəd:** X11 window və event lifecycle-ını `Application`-dan çıxarmaq.

### Hazırkı vəziyyət

`Application.hpp` X11 header-lərini include edir və `Display`, `Window`, `GC` tiplərini saxlayır. `Application.cpp` `XOpenDisplay`, window creation, event loop və native event handling əməliyyatlarını birbaşa icra edir. `InitializeWindow()`, `RunEventLoop()`, `HandleEvent()` və `Render()` metodları mövcuddur, lakin platformadan asılıdır.

### Qalan işlər

1. Platform window üçün minimal contract müəyyən et: create/destroy, show, title, size dəyişmə/oxuma və event gözləmə/oxuma əməliyyatları. Hazırkı 1600x1200 sabit ölçü Application-dan konfiqurasiya edilə bilən platform-independent ölçü parametrinə çevrilməlidir.
2. X11 display/window/GC ownership-ını X11 backend resource-larına keçir.
3. `Application` yalnız lifecycle orchestration, root UI tree və render axınını idarə etsin.
4. X11 native event-ləri NovaUI platform-independent event-lərinə çevirən adapter yarat.
5. `Application.hpp`-dən X11 header-lərini və native tipləri çıxar.
6. X11 backend-specific header-lər ayrıca backend modulunda qalsın.
7. CMake target dependency-lərini ayır: Core/UI/Layout/Text target-ləri X11-ə link etməsin; X11 yalnız backend target-in dependency-si olsun.
8. Initialization yarıda uğursuz olduqda bütün native resource-ların düzgün azad olunmasını təmin et.
9. Fake platform backend ilə Application lifecycle testləri yaz.
10. Window ölçüsü dəyişəndə platform layer resize event göndərməli və root layout yenidən ölçülməlidir.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Window lifecycle:** `IPlatformWindow` səviyyəsində `Create()`, `Destroy()`, `Show()`, `SetTitle()` və `GetSize()` məsuliyyətləri.
- **Event gözləmək:** platform event source üçün `WaitEvent()` və ya `PollEvent()`.
- **Application lifecycle:** `Application::Run()` platform interface vasitəsilə işləməlidir; X11 funksiyalarını birbaşa çağırmamalıdır.
- **Native event çevirmək:** `X11EventAdapter::TranslateEvent()` XEvent-i ümumi NovaUI event-inə çevirməlidir.
- **Rendering:** `Application::Render()` Painter interface istifadə etməlidir, X11 adapter-i özü yaratmaq və X11 handle-larını idarə etmək Application-ın işi olmamalıdır.

### Tamamlanma meyarları

- `Application` public API-si X11 tiplərini açıqlamır.
- Native window və resource lifecycle backend-dədir.
- X11 event-ləri ümumi NovaUI event modelinə çevrilir.
- Core/UI/Layout/Text X11 olmadan compile və test olunur.

---

## Phase 4 — Text Engine və FontManager refactor

**Prioritet: P1**

**Məqsəd:** font resource management, UTF-8 decoding, text layout və glyph rasterization məsuliyyətlərini ayırmaq.

### Hazırda olan

- `FontManager` `FT_Library` və `FT_Face` handle-larını saxlayır və destructor daxilində azad edir.
- Roboto font-u `assets/fonts/roboto/Roboto-Regular.ttf` yolundan yüklənir.
- UTF-8 decoder `FontManager.cpp` daxilində ayrıca free helper kimi mövcuddur.
- Glyph lookup, kerning, sadə character-based line wrapping və glyph rasterization işlənir.
- `Measure()` və `Rasterize()` eyni text traversal məntiqinin ayrı implementasiyalarından istifadə edir.
- `TextNode` font family və size dəyərlərini private sahələrdə saxlayır, amma onları dəyişmək üçün public setter-lər yoxdur.

### Qalan işlər

1. `FT_Library` üçün paylaşılmış, idarə olunan font library resource-u yarat. Hər TextNode və ButtonNode üçün ayrıca FreeType library initialize etməkdən çəkin.
2. `FT_Face` ownership-ını ayrıca RAII resource ilə idarə et.
3. Raw FreeType handle saxlayan siniflərdə copy constructor və copy assignment əməliyyatlarını qadağan et. Ehtiyac olduqda move əməliyyatlarını açıq müəyyən et.
4. UTF-8 decoder-i ayrıca test edilə bilən modul/funksiya kimi ayır və `std::string_view` qəbul etməsini təmin et.
5. `Measure()` və `Rasterize()` üçün ortaq `TextLayoutResult` yarat. Glyph id, mövqe, advance, line və yekun ölçü bir dəfə hesablanmalıdır.
6. Glyph bitmap generation həmin `TextLayoutResult`-dan istifadə etməlidir; ikinci dəfə text traversal aparılmamalıdır.
7. Font resolution-u hard-coded Roboto path-dən ayır. Font family və path seçimi konfiqurasiya edilə bilməlidir.
8. `TextNode` üçün font family, font size və text dəyişikliklərini idarə edən setter-lər müəyyən et. Bu setter-lər text layout və raster cache-i invalid etməlidir.
9. `TextOptions`-un foreground/background, max width və ölçü parametrlərinin dəyişmə qaydasını dəqiqləşdir.
10. Hazırkı line wrapping character əsaslıdır. Word wrapping tələb olunarsa ayrıca qayda kimi əlavə et; onu mövcud davranışla eyniləşdirmə.
11. FreeType glyph rasterization ilə kompleks script shaping-in fərqli məsuliyyətlər olduğunu qoru. Ərəb dili, bidi və ligature tələbi yarandıqda HarfBuzz inteqrasiyasını ayrıca mərhələ kimi əlavə et.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **UTF-8 decoding:** ayrıca `Utf8Decoder::Decode()` metodu; input-u `std::string_view` kimi qəbul etməlidir.
- **Text layout hesablamaq:** `TextLayoutEngine::BuildLayout()` metodu; glyph placement, advance, kerning, line break və ölçünü vahid nəticədə toplamalıdır.
- **Ölçünü qaytarmaq:** `FontManager::Measure()` ayrıca traversal etməməli, `TextLayoutResult` ölçüsündən istifadə etməlidir.
- **Rasterization:** `FontManager::Rasterize(const TextLayoutResult&)` layout nəticəsinə əsasən bitmap yaratmalıdır.
- **Font seçmək:** `FontResolver::Resolve()` font family/path seçimini hard-coded asset yolundan ayırmalıdır.
- **Parametr dəyişmək:** `TextNode::SetFontFamily()`, `SetFontSize()` və `SetText()` kimi setter-lər Text Engine resurslarını yeniləməli və uyğun invalidation yaratmalıdır.

### Testlər

- ASCII və multi-byte UTF-8.
- Invalid və truncated UTF-8.
- Empty text və newline.
- Character-based wrapping və gələcək word wrapping.
- Kerning tətbiq olunan glyph cütləri.
- Font tapılmadıqda error handling.
- Measure ölçüsü ilə raster nəticəsinin uyğunluğu.
- Text/font option dəyişəndə nəticənin yenilənməsi.
- Font resource copy/move və destruction lifecycle.

### Tamamlanma meyarları

- FreeType handle ownership və copy/move qaydaları təhlükəsizdir.
- Measure və Rasterize eyni text layout nəticəsindən istifadə edir.
- Font path hard-coded deyil.
- UI node-ları FreeType resource management detallarını daşımır.
- Gələcək shaping engine üçün ayrıca inteqrasiya nöqtəsi var.

---

## Phase 5 — Input Event, Hit Testing və Interaction

**Prioritet: P1**

**Məqsəd:** mouse/keyboard input-u UI tree-yə çatdırmaq və Button daxil olmaqla interaktiv widget-lər üçün event sistemi yaratmaq.

### Hazırda olan

- `Application::RunEventLoop()` event loop-u başladır.
- `Application::HandleEvent()` yalnız `Expose` və `ClientMessage` emal edir.
- `XSelectInput()` hazırda yalnız `ExposureMask` seçir.
- `ButtonNode` yalnız vizual render edir; callback və interaction state yoxdur.

### Qalan işlər

1. Platform-independent event modellərini müəyyən et: pointer move/down/up, wheel, key down/up, window resize və focus.
2. X11 backend native event-ləri həmin modellərə çevirməlidir.
3. Phase 1-də yaradılan node bounds məlumatı əsasında hit testing əlavə et.
4. İlk versiyada sadə target dispatch kifayətdir. Bubbling/capture modelini yalnız real ehtiyac yarananda əlavə et.
5. Keyboard event-ləri üçün Focus Manager yarat.
6. Drag əməliyyatları üçün pointer capture mexanizmini sonrakı mərhələyə saxla.
7. Widget callback/event handler contract-ı müəyyən et. Button üçün `onClick` callback-i olmalıdır.
8. Click yalnız uyğun pointer press/release ardıcıllığında və eyni target üzərində tamamlandıqda çağırılmalıdır.
9. Button state-lərini normal, hover, pressed, focused və disabled kimi müəyyən et. Bu state-lər gələcək `Render()` çağırışında görünüşə təsir etməlidir.
10. UI state dəyişdikdə uyğun layout və ya paint invalidation çağırılsın.

### State yanaşması

React hook və Virtual DOM modeli yaratmaq lazım deyil. NovaUI retained-mode C++ toolkit olaraq qala bilər. Widget callback-i adi C++ callback/function ola bilər. Tətbiq state-i tətbiqin və ya komponentin aydın owner-ında saxlanıla bilər. State dəyişəndə UI invalidation mexanizmi çağırılmalıdır.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Node tapmaq:** `HitTest(Point)` verilmiş koordinatda ən üst uyğun node-u tapmalıdır.
- **Event çatdırmaq:** `EventDispatcher::DispatchEvent()` ümumi event-i target node-a çatdırmalıdır.
- **X11 event çevirmək:** `X11EventAdapter::TranslateEvent()` native XEvent-i platform-independent event-ə çevirməlidir.
- **Button click:** `ButtonNode::SetOnClick()` callback təyin etməli; pointer down/up handler-ləri click şərtini yoxlamalıdır.
- **Focus:** `FocusManager::SetFocus()` focus sahibini dəyişməli, keyboard event-lər həmin node-a göndərilməlidir.
- **Visual state:** `ButtonNode::SetState()` və ya ekvivalent state transition metodu dəyişiklikdən sonra paint invalidation yaratmalıdır.

### Tamamlanma meyarları

- UI component-lər `XEvent` tanımır.
- Pointer event-ləri düzgün node-a çatır.
- Click callback-i yalnız düzgün press/release ardıcıllığında çağırılır.
- Keyboard input focus sahibinə çatır.
- Resize root layout-u yeniləyir.
- Button interaction state-ləri render nəticəsində görünür.

---

## Phase 6 — Layout/Paint Invalidation və Cache

**Prioritet: P1**

**Məqsəd:** dəyişməyən UI üçün lazımsız layout və rasterization işlərini aradan qaldırmaq.

### Hazırda olan

- `Application::Render()` hər Expose redraw zamanı root `Layout()` çağırır.
- `TextNode::Render()` hər çağırışda `FontManager::Rasterize()` çağırır.
- `ButtonNode::Render()` da text-i hər dəfə rasterize edir.
- `X11NodeRenderAdapter::DrawText()` hər çağırışda yeni `XImage` və pixel buffer yaradır.

### Qalan işlər

1. `layoutDirty` və `paintDirty` vəziyyətlərini ayır.
2. Text, font, ölçü və child strukturunu dəyişən setter-lər doğru dirty flag-i qursun.
3. Child layout dəyişəndə parent-ə layout invalidation yayılsın.
4. Yalnız rəng/background/border kimi dəyişikliklər layout pass tələb etmədən paint invalidation yarada bilsin.
5. Text layout və glyph rasterization üçün cache əlavə et. Cache key font identity, size, glyph/text, max width və raster mode kimi parametrləri nəzərə almalıdır.
6. Cache invalidation qaydasını sənədləşdir; köhnə font və ya text nəticəsi istifadə olunmamalıdır.
7. X11 image allocation və render buffer reuse optimizasiyasını əvvəlcə profiling nəticələrinə əsasən et.
8. Layout pass sayı, rasterization sayı, cache hit/miss və redraw müddəti üçün sadə profiling göstəriciləri əlavə et.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Layout-u çirkli işarələmək:** `InvalidateLayout()` node-u və lazım gəldikdə parent chain-i layout dirty etməlidir.
- **Paint-i çirkli işarələmək:** `InvalidatePaint()` yalnız render yenilənməsini tələb edən dəyişikliklər üçün çağırılmalıdır.
- **Render qərarı:** `Application::Render()` layout dirty olduqda Measure/Arrange mərhələlərini, paint dirty olduqda render mərhələsini işlətməlidir.
- **Text layout cache:** `TextLayoutEngine::BuildLayout()` nəticəsi uyğun key ilə cache edilməlidir.
- **Raster cache:** `FontManager::Rasterize()` eyni parametrli nəticəni təkrar istifadə etməlidir.
- **Profiling:** layout və rasterization çağırışlarını sayan ölçmə nöqtələri əlavə edilməlidir.

### Tamamlanma meyarları

- Dəyişməyən UI üçün hər redraw-da tam layout aparılmır.
- Dəyişməyən text təkrar rasterize edilmir.
- Layout və paint invalidation bir-birindən ayrıdır.
- Cache köhnəlmiş nəticə qaytarmır.

---

## Phase 7 — Style, Builder və Widget API-nin vahidləşdirilməsi

**Prioritet: P2**

**Məqsəd:** hazırda yaradılmış TextBuilder, ButtonBuilder, BorderManager və style fayllarını təkrarsız, genişlənə bilən API-yə çevirmək.

### Hazırda olan

- `TextBuilder` və `ButtonBuilder` fluent builder API-ləri mövcuddur.
- Hər iki builder foreground, background və border parametrlərini qəbul edir.
- `BorderStyle` width və color saxlayır.
- `BorderManager::Rasterize()` düzbucaqlı border yaradır.
- Style faylları yaradılıb, lakin `Style` node-lər tərəfindən ümumi model kimi istifadə edilmir.
- TextBuilder və ButtonBuilder daxilində HEX color parsing məntiqi təkrarlanır və validation davranışları fərqlənir.

### Qalan işlər

1. Mövcud Builder API-lərini saxla; `Text()` və `Button()` factory-lərini yenidən sıfırdan yaratma.
2. HEX color parsing və validation qaydasını bir ortaq utility-yə keçir. Həm TextBuilder, həm ButtonBuilder eyni parser-dən istifadə etməlidir.
3. HEX input-un formatını tam yoxla: `#RRGGBB` ölçüsü, başlanğıc simvolu və bütün hex rəqəmləri valid olmalıdır.
4. Border width validation-ı bütün giriş nöqtələrində eyniləşdir: `TextBuilder::SetBorder()`, `TextNode::SetBorder()` və `ButtonNode::SetBorder()` eyni qaydanı tətbiq etməlidir. Hazırda Text tərəfi mənfi width-i saxlayır və problem sonradan `BorderManager` rasterization zamanı üzə çıxa bilər.
5. `Style` daxilində yalnız real ehtiyac olan property-ləri mərhələli aktiv et. Hazırda bütün CSS property-lərini implement etməyə çalışma.
6. Foreground/background/border property-lərinin Text və Button arasında necə paylaşılacağını müəyyən et. Eyni property-lər üçün iki ayrı saxlanma və render məntiqi yaranmasın.
7. `BorderManager`-in indiki rasterized-canvas yanaşmasını qorumaqla yanaşı, Painter API hazır olduqdan sonra border drawing-in ümumi renderer primitive-ləri ilə həll olunmasını qiymətləndir.
8. Border radius və clipping-i yalnız Painter-in shape/clip contract-ı hazır olduqdan sonra planlaşdır.
9. ButtonNode-un TextNode ilə təkrarlanan font/rasterization logic-ini ortaq Text rendering/layout məsuliyyətinə keçir. Button ayrıca interaktiv widget və style sahibi olaraq qalmalıdır.
10. Padding hazırkı Button API-nin tələbi deyil və bu mərhələnin məcburi işi kimi əlavə edilməməlidir.
11. Theme sistemi yalnız bir neçə widget ortaq default-lara ehtiyac duyanda əlavə edilsin.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Rəng parse etmək:** ortaq `Color::FromHex()` və ya `ParseHexColor()` metodu; hər iki builder eyni metodu çağırmalıdır.
- **Builder yaratmaq:** mövcud `TextBuilder::Build()` və `ButtonBuilder::Build()` metodları saxlanılmalıdır.
- **Style tətbiq etmək:** node-lər üçün vahid `SetStyle()` və ya constructor-a ötürülən immutable style dəyəri seçilməlidir; hər iki yanaşmanı paralel saxlamamaq lazımdır.
- **Border çəkmək:** ilkin mərhələdə mövcud `BorderManager::Rasterize()`; Painter hazır olduqdan sonra `DrawRect()` və gələcək `DrawRoundedRect()` əməliyyatları.
- **Button text render-i:** Button öz font traversal/rasterization implementasiyasını saxlamamalı; ortaq Text Engine nəticəsindən istifadə etməlidir.

### Tamamlanma meyarları

- Builder-lər eyni rəng və border validation qaydalarından istifadə edir.
- Text və Button style property-ləri təkrarlanmır.
- Button visual rendering Text Engine və Painter üzərində qurulur.
- Style sistemi CSS engine-ə çevrilmədən genişlənə bilir.
- Mövcud `Text()` və `Button()` istifadə forması qorunur.

---

## Phase 8 — Test, Stabilizasiya və Distribution

**Prioritet: P1 / P2**

**Məqsəd:** NovaUI-nı yalnız daxili example-da işləyən prototipdən istifadə edilə bilən C++ library-yə çevirmək.

### Qalan işlər

1. Core Geometry və layout üçün X11-siz unit testlər.
2. Node ownership və lifecycle testləri.
3. Row/Column measure və arrange testləri; gap daxil olmaqla empty, single-child və nested ssenarilər.
4. Fake Painter ilə UI render contract testləri.
5. Text decoder/layout/rasterization testləri.
6. FreeType resource lifecycle və copy/move safety testləri.
7. X11 backend üçün integration testləri.
8. Screenshot/golden rendering testləri.
9. Event dispatch, hit testing, focus və Button click testləri.
10. AddressSanitizer və UndefinedBehaviorSanitizer build variantları.
11. Compiler warning-ləri və clean build yoxlaması.
12. Public/private header sərhədlərini müəyyən et.
13. CMake install/export target-ləri və dependency discovery qaydasını hazırla.
14. Font asset resolution və library istifadəçisinin font təmin etmə qaydasını sənədləşdir.
15. README, API documentation və minimal external consumer example əlavə et.

### Problemi həll etmək üçün istifadə olunacaq metodlar

- **Unit test:** Core, Layout, Text decoder və event logic üçün native window tələb etməyən testlər.
- **Fake dependency:** Fake Painter və Fake Platform Window vasitəsilə UI/Application logic-i X11-dən ayıraraq yoxlamaq.
- **Integration test:** X11 backend-in window, event və drawing inteqrasiyasını ayrıca yoxlamaq.
- **Golden test:** eyni input və font parametrləri üçün raster nəticələrini əvvəlcədən təsdiqlənmiş screenshot/reference output ilə müqayisə etmək.
- **Sanitizer:** resource lifecycle, memory safety və undefined behavior problemlərini aşkar etmək.

### Tamamlanma meyarları

- Core, Layout, Text və event logic testlərinin böyük hissəsi X server olmadan işləyir.
- X11 backend ayrıca integration test olunur.
- Başqa CMake layihəsi NovaUI-nı documented üsulla əlavə edib build edə bilir.
- Təmiz build qovluğundan sıfırdan build uğurludur.

---

# 3. Aktiv development issue-lər

Aşağıdakı siyahı yalnız snapshot-a əsasən həqiqətən qalan işləri göstərir. Row/Column gap hesablaması artıq implement edildiyi üçün aktiv issue deyil.

| ID            | Issue                                                        | Prioritet | Həll üçün əsas metod / contract                                    | Asılılıq              |
| ------------- | ------------------------------------------------------------ | --------- | ------------------------------------------------------------------ | --------------------- |
| NOVA-NEXT-001 | Finalize Geometry and baseline semantics                     | P0        | `Size`, `Rect`, baseline metadata və `GetBounds()`                 | —                     |
| NOVA-NEXT-002 | Introduce constraint-based Measure and Arrange(Rect)         | P0        | `Measure(const Constraints&)`, `Arrange(const Rect&)`              | 001                   |
| NOVA-NEXT-003 | Expand INodeRenderPort into a minimal Painter API            | P0        | `FillRect()`, `DrawRect()`, `DrawText()`, clipping contract        | —                     |
| NOVA-NEXT-004 | Move X11 window lifecycle out of Application                 | P0        | `IPlatformWindow`, `Create()`, `Show()`, `SetTitle()`, `GetSize()` | —                     |
| NOVA-NEXT-005 | Add platform-independent event contracts and X11 translation | P1        | `TranslateEvent()`, `WaitEvent()` / `PollEvent()`                  | 004                   |
| NOVA-NEXT-006 | Add alpha/coverage-based text raster output                  | P1        | `RasterizedCanvas` alpha/coverage contract                         | 003                   |
| NOVA-NEXT-007 | Add RAII and reuse for X11 image resources                   | P1        | `XImage` RAII owner/deleter, reusable image buffer                 | 003                   |
| NOVA-NEXT-008 | Refactor FreeType handles and ownership                      | P1        | RAII font library/face, deleted copy, explicit move                | —                     |
| NOVA-NEXT-009 | Share TextLayoutResult between measure and rasterization     | P1        | `BuildLayout()`, `Measure()`, `Rasterize(layout)`                  | 008                   |
| NOVA-NEXT-010 | Extract and test UTF-8 decoder                               | P1        | `Utf8Decoder::Decode(std::string_view)`                            | —                     |
| NOVA-NEXT-011 | Replace hard-coded font path and expose text options         | P1        | `FontResolver::Resolve()`, TextNode setters                        | 008, 009              |
| NOVA-NEXT-012 | Implement hit testing and basic event dispatch               | P1        | `HitTest(Point)`, `DispatchEvent()`                                | 001, 002, 005         |
| NOVA-NEXT-013 | Add focus management and Button callbacks                    | P1        | `FocusManager::SetFocus()`, `ButtonNode::SetOnClick()`             | 012                   |
| NOVA-NEXT-014 | Add layout/paint dirty flags and text caches                 | P1        | `InvalidateLayout()`, `InvalidatePaint()`, cache methods           | 002, 009              |
| NOVA-NEXT-015 | Unify builder color and border validation                    | P2        | `Color::FromHex()` / `ParseHexColor()`, shared validation          | —                     |
| NOVA-NEXT-016 | Unify Style and shared Text/Button rendering                 | P2        | `SetStyle()` or immutable style value, shared Text Engine          | 003, 009, 015         |
| NOVA-NEXT-017 | Add Button visual interaction states                         | P2        | `SetState()`, `Render()`, paint invalidation                       | 013, 016              |
| NOVA-NEXT-018 | Add unit, integration and golden rendering tests             | P1        | Unit tests, Fake Painter/Platform, X11 integration, golden tests   | Parallel, by module   |
| NOVA-NEXT-019 | Package and export NovaUI through CMake                      | P2        | CMake install/export targets and dependency discovery              | API boundaries stable |

---

# 4. Tövsiyə olunan icra ardıcıllığı

1. **Geometry və baseline kontraktını yekunlaşdır.** `Size`, `Rect` və baseline metadata-nın məsuliyyətini ayır.
2. **Constraints + Measure + Arrange(Rect) modelinə keç.** Row/Column-un hazırkı gap hesablamasını saxla; onu yenidən task etmə.
3. **Painter API-ni genişləndir.** `FillRect`, `DrawRect` və clipping contract-ını əlavə et; canvas formatını da müəyyənləşdir.
4. **X11 resource lifecycle-ını təmizlə və Application-ı platformadan ayır.** Native window/event ownership backend-də qalmalıdır.
5. **Text Engine-i refactor et.** FreeType ownership, UTF-8 decoder və ortaq `TextLayoutResult` əsas işlərdir.
6. **Platform-independent event və hit testing əlavə et.** Sonra focus və Button callback-lərini qur.
7. **Invalidation və cache mexanizmini əlavə et.** Layout, paint və text rasterization işləri yalnız ehtiyac olduqda təkrarlansın.
8. **Style və Builder API-lərini vahidləşdir.** Mövcud `Text()` və `Button()` API-lərini qoruyaraq validation və rendering təkrarlarını aradan qaldır.
9. **Button state-lərini tamamla.** Visual state-lər event və Painter sistemlərinin üzərində işləməlidir.
10. **Test və distribution işlərini paralel apar.** Hər modul öz testləri ilə bağlansın; CMake packaging API sərhədləri sabitləşəndən sonra yekunlaşdırılsın.

---

# 5. Roadmap xaricində saxlanılan işlər

Aşağıdakılar hazırkı mərhələdə məcburi arxitektura işi deyil və konkret ehtiyac yaranana qədər planı böyütməməlidir:

- GPU renderer və GPU resource management.
- Draw command buffer, batching və mürəkkəb render scheduler.
- CSS-ə bənzər tam style engine.
- Virtual DOM və React hook modeli.
- Tələbat olmadan event bubbling/capture və pointer capture kimi mürəkkəb interaction mexanizmləri.
- Real tələb olmadan HarfBuzz və kompleks text shaping inteqrasiyası.
- Hazırda Button üçün padding API-si.

---

## Son prinsip

NovaUI üçün növbəti mərhələnin məqsədi daha çox widget əlavə etmək deyil, artıq yaradılmış təməli sabit və bir-biri ilə uyğun kontraktlara çevirməkdir. `unique_ptr` əsaslı ownership, `Row`/`Column` gap hesablaması, Text/Button builder-ləri və ilkin border rasterization artıq mövcuddur. Bunları yenidən yaratmaq lazım deyil.

İşlərin əsas istiqaməti layout ölçmə/yerləşdirmə kontraktı, Painter API, platform abstraction, Text Engine ownership və input event sistemidir. Hər problem üçün əvvəlcə məsul metod müəyyən edilməli, sonra həmin metodun contract-ı testlərlə sabitlənməlidir. İmplementasiya isə bu roadmap-dakı ardıcıllıqla aparılmalıdır.
