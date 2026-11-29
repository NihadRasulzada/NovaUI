# NovaUI — Architecture Refactoring & Development Roadmap

> **Sənədin məqsədi:** NovaUI-nın mövcud kodunu senior developer yanaşması ilə arxitektura baxımından inkişaf etdirmək üçün konkret istiqamət vermək. Bu sənəd kod nümunəsi deyil. Hər mövzu üzrə mövcud problem, uyğun arxitektura yanaşması və design pattern, seçimin səbəbi, tətbiq ardıcıllığı və tamamlanma meyarları göstərilir.

---

## 0. Layihənin hazırkı vəziyyəti və hədəfi

### 0.1. Hazırda mövcud olanlar

Təqdim edilmiş kod bazasında aşağıdakılar görünür:

- `Application`: X11 display və window yaradır, event loop-u idarə edir, root node-u saxlayır və render prosesini başladır.
- `Node`: bütün UI node-ları üçün baza sinifdir; `Layout`, `Arrange` və `Render` interfeyslərini təqdim edir.
- `TextNode`: mətnin ölçüləndirilməsi və çəkilməsi ilə məşğul olur.
- `FontManager`: FreeType vasitəsilə font yükləyir, UTF-8 mətnini codepoint-lərə çevirir, kerning, line wrapping və rasterization həyata keçirir.
- `RowNode` və `ColumnNode`: child node-ları üfüqi və şaquli istiqamətdə yerləşdirir.
- Platforma: hazırda Linux/X11-dir.

Bu, işlək prototip üçün məntiqli başlanğıcdır. Növbəti mərhələnin məqsədi dərhal çoxlu widget əlavə etmək deyil. Əvvəlcə mövcud sistemlərin sərhədlərini və bir-biri ilə əlaqəsini sabitləşdirmək lazımdır.

### 0.2. Hədəf

NovaUI aşağıdakı xüsusiyyətlərə malik müstəqil C++ UI toolkit olmalıdır:

1. UI və layout kodu X11 tiplərindən asılı olmamalıdır.
2. Node tree, layout və rendering ayrı məsuliyyətlər daşımalıdır.
3. Text sistemi font resurslarını, text layout-u və rasterization-u qarışdırmamalıdır.
4. UI dəyişəndə yalnız zəruri layout və render əməliyyatları təkrarlanmalıdır.
5. Yeni widget əlavə etmək mövcud arxitekturanı dəyişməyi tələb etməməlidir.
6. Testlərin böyük hissəsi X11 pəncərəsi açmadan işləyə bilməlidir.

### 0.3. Hazırda nəyi hədəfləmirik

- İndi Wayland və Windows backend yazmaq lazım deyil. Sadəcə arxitektura gələcəkdə buna mane olmamalıdır.
- İndi CSS səviyyəsində tam style engine yaratmaq lazım deyil.
- İndi React kimi virtual DOM və diff sistemi yaratmaq lazım deyil.
- İndi plugin sistemi, reflection, ECS və ya mürəkkəb dependency injection framework lazım deyil.
- İndi GPU renderer yazmaq lazım deyil. Əvvəlcə düzgün, test edilə bilən rendering sərhədi qurulmalıdır.

**Əsas prinsip:** gələcək imkanları nəzərə al, amma yalnız real ehtiyac yaranan abstraksiyaları yarat. Overengineering etmə.

---

# 1. Hədəf arxitektura

NovaUI üçün tövsiyə olunan yanaşma **layered architecture + Ports and Adapters (Hexagonal Architecture) + Dependency Inversion** birləşməsidir.

Bu, mikroservis arxitekturası deyil. NovaUI bir native UI toolkit-dir; ona görə də eyni process daxilində modullara bölünmüş, sərhədləri aydın olan **modular monolith** yanaşması kifayətdir.

## 1.1. Məntiqi layer-lər

| Layer / modul | Məsuliyyət | Nələri bilməməlidir |
|---|---|---|
| Core | Geometry, əsas dəyərlər, ümumi tiplər, resurs qaydaları | X11, FreeType-in konkret handle-ları |
| UI | Node tree, komponentlər, parent-child münasibəti, UI lifecycle | `Display`, `GC`, `XImage` |
| Layout | Constraints, ölçüləndirmə, yerləşdirmə, alignment | Native window və X11 |
| Rendering API | Painter, draw əməliyyatları, clipping və rəng anlayışları | X11-in konkret API-si |
| Text | Font, shaping-ə hazırlıq, text layout, glyph məlumatları | X11 window və GC |
| Platform abstraction | Window, native event, platform resource interfeysləri | UI komponentlərinin daxili detalları |
| X11 backend | Xlib çağırışları, X11 window, XImage, native event translation | UI layout qaydalarının özü |
| Application | Modulları birləşdirmək, lifecycle və main loop | Hər bir aşağı səviyyəli əməliyyatın implementasiyası |

Tövsiyə olunan dependency istiqaməti:

```text
Application
  ├── UI
  ├── Layout
  ├── Rendering API
  ├── Text
  └── Platform interfaces
          ▲
          │ implements / adapts
       X11 backend

Core ← UI / Layout / Rendering API / Text
```

Oxların vacib mənası budur: **X11 backend yuxarı səviyyəli interfeysləri implement edir; Core və UI X11-ə include və link etmir.**

## 1.2. Nə üçün bu yanaşma?

Bu yanaşma üç əsas problemi həll edir:

- **Coupling:** X11 dəyişəndə `Node`, `TextNode`, `RowNode` və `ColumnNode` dəyişmək məcburiyyətində qalmırsan.
- **Testability:** Layout və UI tree testlərini native window olmadan yaza bilirsən.
- **Extensibility:** gələcəkdə başqa backend əlavə etmək X11 kodunu UI kodunun içinə yaymaq demək olmur.

---

# 2. Prioritetli problemlər və onların həlli

## 2.1. Core və UI sisteminin X11-dən asılı olması

**Prioritet:** P0 — ilk həll edilməli problemlərdən biridir.

### Mövcud problem

`Node.hpp` daxilində X11 header-ləri var. `Node::Render` `Display*`, `Window` və `GC` qəbul edir. `Text.hpp`, `Row.hpp`, `Column.hpp` və `Application.hpp` də X11 tiplərini public interfeyslərinə çıxarır.

Bu o deməkdir ki, UI komponentlərinin kontraktı X11-ə bağlıdır. X11 backend-i dəyişmək istəyəndə yalnız platforma modulunu deyil, UI komponentlərini də dəyişməli olacaqsan.

### Tövsiyə olunan yanaşma: Ports and Adapters + Dependency Inversion

- **Port:** Core/UI tərəfindən tələb edilən platformadan müstəqil interfeys və ya kontraktdır.
- **Adapter:** həmin kontraktı konkret texnologiyaya uyğunlaşdıran implementasiyadır.
- X11 backend adapter rolunu oynayır.
- Yuxarı səviyyəli UI kodu konkret X11 siniflərinə deyil, abstraksiyalara söykənir.

### Necə etməlisən?

1. X11-dən asılı olan bütün public header-ləri müəyyən et.
2. UI node-un render kontraktını native handle-lar qəbul etməyən formaya gətir. Node platforma resursuna yox, platformadan müstəqil rendering kontekstinə müraciət etməlidir.
3. Native window əməliyyatlarını ayrıca platform interfeysinin arxasına keçir: window yaratmaq, göstərmək, ölçü dəyişikliklərini almaq, event gözləmək və s.
4. X11 implementasiyası bu interfeysləri reallaşdırsın və Xlib handle-larını yalnız öz modulunda saxlasın.
5. `Application` platforma interfeysinin implementasiyasını istifadə etsin; UI node-ları X11 backend-in mövcudluğundan xəbərdar olmasın.
6. CMake dependency-lərini də bu sərhədə uyğun ayır. UI/Core target-ləri X11-i birbaşa link etməməlidir; X11 yalnız X11 backend target-in dependency-si olmalıdır.

### Hansı pattern-lər?

- **Ports and Adapters:** X11 və UI arasındakı sərhədi qurur.
- **Dependency Inversion Principle:** yüksək səviyyəli UI modulları aşağı səviyyəli Xlib detallarından asılı olmur.
- **Adapter:** Xlib-in native API-sini NovaUI-nın platform/rendering kontraktına uyğunlaşdırır.
- **Strategy:** runtime-da fərqli backend seçmək ehtiyacı yaranarsa, eyni interfeysin müxtəlif implementasiyalarını istifadə etməyə imkan verir. İlk gündən dinamik plugin sistemi qurmaq lazım deyil.

### Nə etməməlisən?

- Hər Xlib funksiyası üçün ayrıca abstrakt sinif yaratma.
- X11 tiplərini `void*` ilə Core-a ötürüb problemi gizlətmə.
- UI komponentlərinə `#ifdef PLATFORM_X11` əlavə etmə.
- Hələ mövcud olmayan platformalar üçün boş implementasiyalar yazma.

### Tamamlanma meyarları

- `include/novaui` public UI header-lərində X11 include-ları yoxdur.
- `Node`, `TextNode`, `RowNode`, `ColumnNode` X11 tiplərindən istifadə etmir.
- X11 dependency-si yalnız backend modulunda qalır.
- Layout və node tree unit testləri X server olmadan işləyir.

---

## 2.2. Geometry modelinin UI layout üçün yetərli olmaması

**Prioritet:** P0.

### Mövcud problem

Hazırkı `Rect` yalnız `width`, `ascent`, `descent` saxlayır. Ascent və descent text baseline hesablaması üçün faydalıdır, amma ümumi UI komponentlərinin ölçü və yerləşməsini ifadə etmək üçün uyğun ümumi model deyil.

Məsələn, Button, Image, Border və Container üçün `x`, `y`, `width`, `height` anlayışları lazımdır. Text-ə aid baseline məlumatı isə ayrıca saxlanmalıdır.

### Tövsiyə olunan yanaşma: Value Objects / Geometry model

Geometry-ni sadə, müstəqil dəyər tipləri kimi modelləşdir:

- `Point`: mövqe.
- `Size`: en və hündürlük.
- `Rect`: mövqe və ölçü.
- `Insets`: dörd tərəf üzrə padding/margin kimi məsafələr.
- `Constraints`: komponentə verilən minimum/maksimum ölçü məhdudiyyətləri.
- `Baseline` və ya text metrics: yalnız text/layout üçün lazım olan baseline məlumatı.

Bunlar **Value Object** yanaşmasıdır: identity və lifecycle daşımırlar, dəyərləri ilə müqayisə olunurlar.

### Necə etməlisən?

1. Text metriklərini ümumi `Rect`-dən ayır.
2. Geometry tiplərinin mənasını müəyyən et: hansı koordinat parent-ə, hansı ölçü local space-ə aiddir.
3. Layout ölçüləri ilə platformanın fiziki pixel koordinatlarını fərqləndir. İlk versiyada integer pixel saxlamaq olar; DPI scaling və fractional layout planlaşdırılırsa, logical coordinate üçün floating-point seçimini erkən et və bütün sistemdə ardıcıl saxla.
4. Rect intersection, containment və offset kimi əməliyyatların davranışını müəyyən et. Bunlar sonradan hit testing və clipping üçün də istifadə olunacaq.
5. Geometry tipləri üçün X11-dən asılı olmayan unit testlər yaz.

### Tamamlanma meyarları

- Ümumi UI ölçüsü `width/height` ilə ifadə olunur.
- Text baseline məlumatı yalnız lazım olan text/layout nəticəsində saxlanılır.
- Geometry modulu X11 və FreeType-dən asılı deyil.

---

## 2.3. Layout sisteminin sərbəst ölçüləndirmə və constraints modelinin olmaması

**Prioritet:** P0.

### Mövcud problem

Hazırkı `Layout(Display*, GC*)` hər node-un öz ölçüsünü hesablayır, `Arrange(x, baselineY)` isə koordinat verir. `RowNode` child ölçülərini toplayır; `ColumnNode` isə hündürlükləri toplayaraq yerləşdirir.

Bu, sadə nümunələr üçün işləyir. Amma parent child-a nə qədər yer ayıra biləcəyini demir. Minimum/maksimum ölçü, available space, alignment, padding və overflow kimi qaydalar yoxdur.

### Tövsiyə olunan yanaşma: Constraint-based, two-pass layout

Layout-u iki əsas mərhələyə böl:

1. **Measure:** parent child-a constraints verir; child həmin məhdudiyyətlər daxilində istədiyi ölçünü bildirir.
2. **Arrange:** parent yekun ölçü və mövqeləri müəyyən edir, child-lara onların final rect-lərini verir.

Bu, retained UI toolkit-lərdə geniş istifadə olunan layout yanaşmasıdır. Burada ayrıca böyük design pattern tətbiq etməkdənsə, aydın alqoritm və kontrakt müəyyənləşdirmək daha vacibdir.

### Necə etməlisən?

1. `Measure` girişində available size və min/max constraints anlayışını təqdim et.
2. `Measure` nəticəsində ölçü qaytarılsın; text-ə lazım olan baseline əlavə layout metadata kimi daşınsın.
3. `Arrange` ölçünü yenidən hesablamasın. Ona parent tərəfindən ayrılmış final rect verilsin.
4. `Row` üçün ilkin qayda: child-ların enləri və gap-lər toplanır, hündürlük isə ən böyük child hündürlüyünə görə hesablanır.
5. `Column` üçün ilkin qayda: child-ların hündürlükləri və gap-lər toplanır, en isə ən böyük child eninə görə hesablanır.
6. Daha sonra main-axis və cross-axis alignment əlavə et.
7. Padding və margin semantics-i əvvəlcədən dəqiq müəyyənləşdir. Eyni məsafəni həm parent, həm child tətbiq etməsin.
8. Overflow davranışını müəyyən et: child ayrılmış sahədən böyükdürsə kəsilir, daşır, yoxsa scroll tələb edir?
9. Layout hesablamasını X11-dən müstəqil saxla.

### Row/Column üçün inkişaf ardıcıllığı

1. Sadə intrinsic sizing.
2. Constraints.
3. Gap.
4. Padding.
5. Main-axis alignment.
6. Cross-axis alignment.
7. Min/max ölçülər.
8. Expand/fill və flexible child davranışı.
9. Overflow və clipping inteqrasiyası.

### Tamamlanma meyarları

- Eyni input constraints eyni layout nəticəsini verir.
- Nested Row/Column testləri mümkündür.
- Layout hesablaması X server tələb etmir.
- Text baseline və ümumi component size bir-birinə qarışmır.

---

## 2.4. Node tree ownership və parent-child münasibəti

**Prioritet:** P0.

### Mövcud problem

`RowNode` və `ColumnNode` child-ları `std::shared_ptr<Node>` ilə saxlayır. Bu, eyni node-un bir neçə parent tərəfindən paylaşılmasına imkan verir. Halbuki klassik UI tree-də bir child-ın bir parent-i olur.

`shared_ptr` avtomatik olaraq düzgün tree ownership demək deyil. O, lazımsız shared ownership və gələcəkdə parent/child bir-birini `shared_ptr` ilə saxlayarsa reference cycle riski yarada bilər.

### Tövsiyə olunan yanaşma: Composite pattern + explicit ownership

- **Composite:** həm leaf node-lar (məsələn, Text), həm də container node-lar (Row, Column) eyni Node interfeysi ilə işləyir.
- UI tree ağac strukturu olduğuna görə ownership qaydası da ağacın strukturunu əks etdirməlidir.

### Necə etməlisən?

1. Əvvəlcə qərar ver: node yalnız bir parent-ə sahib ola bilərmi? Tövsiyə olunan cavab: bəli.
2. Tree ownership-i parent/container üzərində cəmləşdir. Child-ların sahibi container olsun.
3. Bu qaydaya uyğun olaraq child-lar üçün exclusive ownership (`unique_ptr`) yanaşmasını nəzərdən keçir.
4. Parent pointer lazımdırsa, onu owning olmayan əlaqə kimi saxla; parent child-ı sahib kimi saxlamasın.
5. Node başqa parent-ə əlavə ediləndə nə baş verdiyini müəyyən et: qadağan edilir, yoxsa əvvəlki parent-dən detach olunur?
6. Root node-un sahibi `Application` və ya ayrıca UI tree sahibi olsun.
7. Factory/helper funksiyaları da seçilmiş ownership qaydasına uyğun nəticə qaytarsın.
8. Node tree-də cycle yaratmağın qarşısını al.

### Pattern və prinsip

- **Composite:** tree-də leaf və container node-ların vahid interfeyslə işləməsi.
- **RAII və exclusive ownership:** resurs və obyekt ömrü aydın olur.
- **Single-parent invariant:** node tree-nin struktur qaydasıdır, ayrıca pattern deyil.

### Tamamlanma meyarları

- Hər node-un maksimum bir parent-i var.
- Ownership qaydası API-dən aydın görünür.
- Parent/child arasında `shared_ptr` cycle yoxdur.
- Node silinəndə onun child-larının və bağlı resurslarının ömrü proqnozlaşdırılandır.

---

## 2.5. Rendering məsuliyyətlərinin TextNode daxilində cəmlənməsi

**Prioritet:** P0.

### Mövcud problem

`TextNode::Render` hazırda həm text rasterization edir, həm X11 Visual və Depth alır, həm `XImage` yaradır, həm memory ayırır, həm RGB-ni X11 pixel formatına çevirir, həm də `XPutImage` çağırır.

Bu, iki fərqli məsuliyyəti birləşdirir:

- *Nə çəkilməlidir?* — UI/Text komponentinin məsuliyyəti.
- *Bu platformada necə çəkilməlidir?* — rendering backend-in məsuliyyəti.

### Tövsiyə olunan yanaşma: Painter abstraction + Adapter

UI component platforma API-si çağırmaq əvəzinə yüksək səviyyəli draw əməliyyatları təqdim edən `Painter`/render context istifadə etməlidir.

Rendering API məsələn, text, rectangle, image, fill, clipping kimi platformadan müstəqil əməliyyatları ifadə etməlidir. X11 renderer isə bu əməliyyatları Xlib vasitəsilə icra etməlidir.

### Necə etməlisən?

1. UI-nın ehtiyac duyduğu minimal draw əməliyyatlarının siyahısını çıxar.
2. Rendering API-ni X11 tipləri olmadan müəyyən et.
3. `TextNode` yalnız text layout/raster məlumatını rendering API-yə təqdim etsin; XImage yaratmasın.
4. X11 renderer pixel formatı, Visual, Depth, XImage və `XPutImage` detalları ilə məşğul olsun.
5. X11 resource-larının allocation/free prosesini backend daxilində RAII ilə idarə et.
6. `XFlush` çağırışlarının yerini backend və frame/event loop səviyyəsində müəyyən et; hər node-un özünün flush etməsinə imkan vermə.
7. İlk mərhələdə sadə birbaşa Painter interfeysi kifayətdir. Draw command buffer, batching və GPU pipeline-ı ehtiyac yaranana qədər əlavə etmə.

### Hansı pattern-lər?

- **Adapter:** Painter əməliyyatlarını X11 çağırışlarına çevirir.
- **Strategy:** müxtəlif renderer implementasiyalarına imkan verir.
- **Facade (məhdud istifadə):** UI üçün mürəkkəb native drawing detallarını sadə Painter API arxasında gizlədir.

### Vacib rendering qərarları

- Text üçün ağ background-a əvvəlcədən blend edilmiş RGB canvas əvəzinə şəffaf alpha coverage/maska yanaşmasını nəzərdən keçir. Əks halda text-i fərqli background üzərində çəkmək çətinləşir.
- Pixel formatının, kanal sırasının və alpha qaydasının kontraktını müəyyən et.
- Clipping rect-in hansı koordinat sistemində olduğunu dəqiqləşdir.
- `Render` zamanı layout hesablaması aparılmamalıdır; render mərhələsi artıq hazır olan geometry-dən istifadə etməlidir.

### Tamamlanma meyarları

- UI component-lər Xlib çağırmır.
- X11 `XImage` və `Visual` detalları yalnız X11 backend-dədir.
- Rendering API mock/fake implementasiya ilə test edilə bilir.
- Bir node-un render etməsi üçün hər dəfə ayrıca platform flush tələb olunmur.

---

## 2.6. Text və FontManager məsuliyyətlərinin ayrılması

**Prioritet:** P1 — amma yeni widget-lərdən əvvəl təməlini düzəltmək faydalıdır.

### Mövcud problem

`FontManager` bir sinifdə bir neçə işi görür:

- FreeType library/face resurslarını idarə edir.
- UTF-8 decoding edir.
- Glyph lookup edir.
- Kerning hesablayır.
- Line wrapping edir.
- Glyph rasterize edir.
- `Measure` və `Rasterize` daxilində oxşar text traversal məntiqini təkrarlayır.

Bundan əlavə, hər `FontManager` öz `FT_Library` və `FT_Face` resurslarına sahibdir. Çoxlu TextNode olduqda bu, artıq resursların təkrar açılmasına səbəb ola bilər. Raw FreeType handle-ları olan sinfin copy semantics-i də açıq şəkildə müəyyənləşdirilməlidir.

### Tövsiyə olunan yanaşma: Single Responsibility + RAII + Cache

Bu, mütləq çoxlu abstrakt sinif yaratmaq demək deyil. Əvvəlcə məsuliyyətləri ayır, sonra yalnız real ehtiyac olan yerlərdə sinif/sərhəd yarat.

### Tövsiyə olunan məsuliyyətlər

| Məsuliyyət | Nə etməlidir |
|---|---|
| Font library lifetime | FreeType library-nin ümumi ömrünü idarə etmək |
| Font resource / face | Konkret font faylı və face resursunu idarə etmək |
| UTF-8 decoder | Byte ardıcıllığını Unicode codepoint-lərə çevirmək |
| Text layout | Glyph mövqeləri, kerning, line break və ölçünü hesablamaq |
| Shaping | Unicode mətnini düzgün glyph ardıcıllığına çevirmək |
| Glyph rasterizer | Glyph coverage/bitmap yaratmaq |
| Cache | Təkrar istifadə edilən font, layout və glyph nəticələrini saxlamaq |

### Necə etməlisən?

1. `FontManager`-in hazırkı metodlarını məsuliyyətlərə görə qruplaşdır.
2. FreeType library-nin lifetime-ını TextNode başına deyil, idarə olunan font subsystem səviyyəsində həll et.
3. `FT_Face` kimi resursları RAII obyektləri ilə idarə et. Bu resursu saxlayan tipin copy olunub-olunmayacağını açıq müəyyən et; adətən copy qadağan, move icazəli olmalıdır.
4. `Measure` və `Rasterize` eyni text layout nəticəsindən istifadə etsin. Eyni mətn iki dəfə fərqli qayda ilə hesablanmasın.
5. Font path-i `assets/fonts/Roboto-Regular.ttf` kimi working directory-dən asılı sərt yola bağlama. Font resolution və font configuration üçün ayrıca siyasət müəyyən et.
6. Font family, size, weight, style və maksimum en kimi parametrləri `TextOptions`/text style daxilində aydın modelləşdir.
7. Glyph cache açarının hansı məlumatlardan ibarət olduğunu müəyyən et: font identity, size, glyph id, rasterization mode və s.
8. Sadə Latin/UTF-8 dəstəyi ilə shaping dəstəyini eyni şey hesab etmə. Ərəb dili, ligature, bidi və kompleks script-lər lazım olduqda HarfBuzz kimi shaping engine inteqrasiyasını planlaşdır.

### Niyə HarfBuzz barədə düşünməlisən?

FreeType əsasən font və glyph rasterization/metrics təmin edir. UTF-8 decoding və sadə kerning kompleks Unicode shaping üçün kifayət deyil. NovaUI-nın hədəf dilləri və mətn tələbləri genişlənərsə, shaping ayrıca mərhələ olmalıdır. Bunu ilk refactor-da implement etmək vacib deyil; amma Text Engine dizaynı shaping nəticəsini qəbul edə biləcək formada qurulmalıdır.

### Tamamlanma meyarları

- Text ölçmə və rasterization eyni layout məlumatından istifadə edir.
- FreeType handle-larının ownership və destruction qaydaları aydındır.
- Eyni fontun təkrar yüklənməsi nəzarətdədir.
- Text ölçüsü, wrapping və font seçimi hard-coded dəyərlərdən asılı deyil.
- Gələcək shaping engine üçün arxitekturada yer var.

---

## 2.7. Application sinfinin həddindən artıq məsuliyyət daşıması

**Prioritet:** P1.

### Mövcud problem

`Application` hazırda display açır, screen seçir, window yaradır, GC yaradır, event loop işlədib event-ləri idarə edir, root factory-ni çağırır və render başladır.

Bunlar bir-biri ilə əlaqəli olsa da, hamısını bir sinifdə saxlamaq gələcəkdə test və dəyişiklikləri çətinləşdirəcək.

### Tövsiyə olunan yanaşma: Orchestrator + platform abstraction

`Application` yüksək səviyyəli lifecycle orchestrator rolunda qalsın. Native window və event loop mexanikasının detalları platform modulunda olsun.

### Necə etməlisən?

1. `Application`-ın məsuliyyətini lifecycle və modulların birləşdirilməsi ilə məhdudlaşdır.
2. X11 display/window/GC initialization və destruction hissəsini X11 backend resursuna keçir.
3. Native event-ləri platformadan müstəqil event-lərə çevir.
4. Window size və resize məlumatını application/UI sisteminə ötür.
5. Root factory, root node ownership və application lifecycle qaydalarını sənədləşdir.
6. Initialization mərhələsində xəta baş verərsə qismən yaradılmış native resursların düzgün azad olunmasını təmin et.

### Pattern

- **Facade/Orchestrator:** Application yüksək səviyyəli lifecycle əməliyyatlarını sadələşdirir.
- **Adapter:** X11 native event və window əməliyyatlarını platform kontraktına çevirir.
- Hər şeyi ayrıca service-lərə bölmək lazım deyil; məsuliyyət sərhədi real mürəkkəbliklə əsaslandırılmalıdır.

### Tamamlanma meyarları

- `Application` Xlib əməliyyatlarının detallarını daşımır.
- Native resurs lifecycle-ı bir yerdə idarə olunur.
- Application lifecycle X11 olmadan fake platform backend ilə test oluna bilir.

---

## 2.8. Event, input və focus sisteminin olmaması

**Prioritet:** P1/P2 — interaktiv widget-lərdən əvvəl.

### Mövcud problem

Hazırkı event loop yalnız `Expose` və `ClientMessage` hadisələrini idarə edir. X11 input mask-larında mouse və keyboard event-ləri seçilmir. Resize, pointer, click və keyboard üçün platformadan müstəqil sistem hələ yoxdur.

### Tövsiyə olunan yanaşma: Event translation + Event Dispatcher

Native event-lər əvvəlcə ümumi NovaUI event modelinə çevrilməlidir. Sonra UI sistemi bu event-i hansı node-un qəbul etməli olduğunu müəyyənləşdirir.

### Necə etməlisən?

1. Platform event-lərini ümumi event tiplərinə çevir: pointer move, pointer down/up, wheel, key down/up, window resize, focus və s.
2. Mouse koordinatlarının window space və node-local space çevrilməsini müəyyən et.
3. **Hit testing** əlavə et: verilmiş koordinatda hansı görünən node-un olduğunu tap.
4. Event-in target node-a çatdırılma qaydasını müəyyən et.
5. Sonrakı mərhələdə capture/target/bubble propagation modelini əlavə edə bilərsən. Başlanğıcda sadə target dispatch kifayətdir.
6. Keyboard input üçün ayrıca **Focus Manager** qur: hansı node keyboard event-ləri qəbul edir?
7. Drag əməliyyatları üçün pointer capture ehtiyacını nəzərə al.
8. Event işlənəndən sonra UI dəyişibsə layout və ya paint invalidation baş versin.

### Pattern və terminlər

- **Adapter:** native X11 event-lərini ümumi event-lərə çevirir.
- **Observer** bəzi event subscription ssenarilərində yararlı ola bilər, amma hər node üçün sərbəst callback sistemi ilə başlamaq məcburi deyil.
- **Event Dispatcher:** event-in hara ötürüləcəyini idarə edən ayrıca mexanizmdir.

### Tamamlanma meyarları

- UI komponentləri `XEvent` tanımır.
- Mouse event-ləri hit testing vasitəsilə düzgün node-a çatır.
- Keyboard event-ləri focus sahibi node-a yönəlir.
- Resize event-i window ölçüsünü və root layout-u yeniləyir.

---

## 2.9. Hər renderdə layout və rasterization-un yenidən hesablanması

**Prioritet:** P1.

### Mövcud problem

`Application::Render` hər çağırışda root üçün layout hesablayır. `TextNode::Render` də hər dəfə `FontManager::Rasterize()` çağırır. Halbuki hər redraw zamanı mətn və layout dəyişmir.

### Tövsiyə olunan yanaşma: Dirty Flag + Cache

- **Layout dirty:** ölçü və ya yerləşmə yenidən hesablanmalıdır.
- **Paint dirty:** görüntü yenidən çəkilməlidir.
- **Cache:** əvvəl hesablanmış nəticə təkrar istifadə oluna bilər.

### Necə etməlisən?

1. Hər node üçün layout və paint invalidation anlayışlarını fərqləndir.
2. Child ölçüsünü dəyişən property layout dirty yaratmalıdır.
3. Yalnız rəng və ya background dəyişirsə paint dirty kifayət edə bilər.
4. Child layout-u dəyişəndə parent-lərə doğru invalidation yayılmalıdır, çünki parent ölçüsü də dəyişə bilər.
5. Paint invalidation bütün tree-ni layout-dan keçirməməlidir.
6. Text layout və glyph rasterization nəticələrini uyğun cache key-lərlə saxla.
7. Cache invalidation qaydasını sənədləşdir: font dəyişəndə, ölçü dəyişəndə, text dəyişəndə hansı cache-lər silinir?
8. İlk mərhələdə sadə dirty flag kifayətdir; mürəkkəb dependency graph qurma.

### Tamamlanma meyarları

- Dəyişməyən UI üçün təkrar layout hesablanmır.
- Dəyişməyən text hər redraw zamanı yenidən rasterize edilmir.
- Layout invalidation və paint invalidation ayrı işləyir.
- Cache nəticələri stale data yaratmır.

---

## 2.10. Style və widget sisteminin hələ müəyyən edilməməsi

**Prioritet:** P2 — layout və rendering sərhədləri oturuşandan sonra.

### Mövcud vəziyyət və problem

Hazırda font adı və ölçüsü `TextNode` daxilində sabitdir; `TextOptions`-da isə foreground/background və max width kimi dəyərlər var. Hələ ümumi style modeli yoxdur.

### Tövsiyə olunan yanaşma: Composition + lightweight Style object

İlk mərhələdə CSS engine yaratma. Sadə style/value obyektləri ilə başla.

### Necə etməlisən?

1. Text style, background, foreground, border, padding, radius və ölçü kimi dəyərləri müəyyən et.
2. Style dəyərlərinin hansı səviyyədə verildiyini seç: component property, inherited text property və ya theme default.
3. Inheritance yalnız həqiqətən məntiqli property-lər üçün olsun; bütün style property-lər avtomatik inherit edilməməlidir.
4. Widget-ləri mövcud layout və rendering imkanlarının kompozisiyası kimi yarat.
5. Button-un özündə X11 drawing və layout implement etmə; o, layout, style, text və event sistemlərini birləşdirsin.
6. Theme sistemi lazım olanda default palette və typography təmin et.

### Pattern

- **Composition:** widget-lər mövcud node-ları birləşdirir.
- **Builder/helper API:** mürəkkəb komponent quruluşlarını rahat yaratmaq üçün istifadə edilə bilər.
- **Strategy** style resolution üçün yalnız bir neçə real qayda yarandıqda lazımdır.

### Tamamlanma meyarları

- Text font/rəng kimi dəyərləri component-dən alır, hard-coded qalmır.
- Button kimi widget-lər layout/rendering sistemini təkrar yazmır.
- Style API platforma detallarını açıqlamır.

---

# 3. Design pattern və arxitektura prinsipləri — harada istifadə etməli?

Pattern-i məqsəd kimi yox, konkret problemi həll edən vasitə kimi istifadə et.

| Pattern / prinsip | NovaUI-da istifadə yeri | Nəyi həll edir? | İndi lazımdır? |
|---|---|---|---|
| Ports and Adapters | UI/Core ilə X11 backend sərhədi | Platforma coupling-i | Bəli, P0 |
| Dependency Inversion | UI-nın abstract rendering/platform contract istifadə etməsi | Yuxarı səviyyəli modulların X11-dən asılılığı | Bəli, P0 |
| Adapter | X11 window, event və renderer implementasiyası | Native API-ni NovaUI kontraktına çevirmək | Bəli, P0 |
| Strategy | Fərqli platform/renderer implementasiyaları | Eyni contract üçün alternativ implementasiya | Abstraksiya qurulanda |
| Composite | Node, Row, Column, gələcək container-lər | Tree-də leaf və container-lərin eyni qaydada işləməsi | Bəli, artıq var; ownership-i dəqiqləşdir |
| RAII | FreeType və X11 native resursları | Resource leak və double-free riskləri | Bəli, P0/P1 |
| Value Object | Point, Size, Rect, Constraints, Color | Sadə dəyərlərin aydın semantikası | Bəli, P0 |
| Dirty Flag | Layout və paint invalidation | Lazımsız yenidən hesablama/render | P1 |
| Cache | Glyph, text layout və gələcək render cache | Təkrar bahalı işlərin azaldılması | P1 |
| Event Dispatcher | Input event routing | Event-in target node-a çatdırılması | P1/P2 |
| Observer | Lazım olan event subscription-lar | Publisher-subscriber əlaqəsi | Ehtiyac olduqda |
| Command Buffer | Draw əməliyyatlarını toplayıb batch etmək | Batching və daha inkişaf etmiş renderer | İndi yox; gələcək optimizasiya |

## 3.1. Xüsusilə istifadə etməməli olduğun yanaşmalar

- **Singleton-ları hər yerdə istifadə etmə.** Font system və backend lifetime-ını açıq owner idarə etsin. Testlərdə qlobal state problem yaradır.
- **Hər şeyi interface etmə.** Yalnız dəyişmə ehtimalı və ya test sərhədi olan modullarda abstraction yarat.
- **Premature plugin architecture qurma.** İkinci backend yoxdursa, dinamik plugin loader lazım deyil.
- **Virtual DOM/diff sistemi yaratma.** NovaUI hazırda retained-mode tree ilə işləyir; belə bir sistem konkret ehtiyac olmadan əlavə mürəkkəblik yaradacaq.
- **ECS istifadə etmə.** UI tree və widget composition üçün hazırda uyğun problem modeli deyil.
- **MVC/MVVM-i bütün toolkit-ə məcburi tətbiq etmə.** Bu, tətbiq səviyyəsində state/data separation üçün lazım ola bilər, amma native drawing/layout engine-in əsas arxitekturası deyil.

---

# 4. Tövsiyə olunan modul və qovluq bölgüsü

Bu, məcburi qovluq adı deyil; məsuliyyət bölgüsünün nümunəsidir. Mövcud build sisteminə uyğunlaşdır.

```text
include/novaui/
  core/
    Geometry.hpp
    Color.hpp
    Types.hpp

  ui/
    Node.hpp
    Text.hpp
    Row.hpp
    Column.hpp

  layout/
    Constraints.hpp
    LayoutResult.hpp
    LayoutEngine.hpp

  rendering/
    Painter.hpp
    RenderContext.hpp

  text/
    Font.hpp
    FontManager.hpp
    TextLayout.hpp
    Glyph.hpp

  platform/
    PlatformWindow.hpp
    PlatformEvent.hpp

src/
  core/
  ui/
  layout/
  rendering/
  text/
  application/

platform/
  x11/
    X11ApplicationBackend.*
    X11Window.*
    X11EventAdapter.*
    X11Painter.*
    X11Resources.*

examples/
tests/
  core/
  layout/
  ui/
  text/
  integration/
```

Qovluqları indi hamısını yaratmaq məcburi deyil. Əvvəl dependency qaydasını müəyyən et; sonra faylları həmin məsuliyyətlərə görə yerləşdir.

---

# 5. İcra planı — hansı ardıcıllıqla nə etməlisən?

## Phase 0 — Architecture decisions

**Məqsəd:** refactor-a başlamazdan əvvəl əsas qərarları yazılı şəkildə sabitləşdirmək.

### İşlər

- Core/UI X11-dən müstəqil olacaq.
- Node tree-də bir node-un bir parent-i olacaq.
- Ownership modeli müəyyən ediləcək.
- Geometry modelinin ölçü vahidi seçiləcək.
- Layout two-pass, constraint-based olacaq.
- Rendering API və X11 backend sərhədi müəyyən ediləcək.
- FreeType resource ownership qaydası müəyyən ediləcək.

### Deliverables

- Bir səhifəlik architecture overview.
- Dependency diagram.
- Ownership qərarı.
- Layout contract qərarı.
- Rendering contract qərarı.

### Done meyarı

Əsas arxitektura qərarları kod yazan zaman hər dəfə yenidən müzakirə olunmur; hamısı qısa qərar qeydi ilə əsaslandırılıb.

---

## Phase 1 — Core Geometry və Node ownership

**Məqsəd:** UI və Layout-un dayandığı platformadan müstəqil təməli qurmaq.

### İşlər

1. Geometry value type-larını müəyyən et.
2. Text ascent/descent məlumatını ümumi Rect-dən ayır.
3. Node ownership və parent-child invariant-ını tətbiq et.
4. Node tree lifecycle-ını müəyyən et.
5. X11 include-larını Core və UI public contract-lərindən çıxarmağa başla.

### Testlər

- Geometry əməliyyatları.
- Node tree parent-child qaydaları.
- Node destruction və ownership.

### Done meyarı

Core Geometry və Node tree X11 olmadan compile və test olunur.

---

## Phase 2 — Platform abstraction və X11 Adapter

**Məqsəd:** X11-i backend moduluna daşımaq.

### İşlər

1. Platform window contract-ını müəyyən et.
2. Platform event modelini müəyyən et.
3. X11 window creation və destruction-u backend-ə keçir.
4. X11 native event translation-u backend-ə keçir.
5. Application-ı platform contract istifadə edən orchestrator et.
6. CMake-də X11 dependency-sini backend target-ə məhdudlaşdır.

### Testlər

- Fake platform ilə Application lifecycle testləri.
- X11 integration testləri ayrıca.

### Done meyarı

UI və Core target-ləri X11-i include/link etmədən build olunur.

---

## Phase 3 — Constraint-based Layout Engine

**Məqsəd:** Row/Column-u gələcək widget-lər üçün genişlənə bilən layout sistemi üzərində qurmaq.

### İşlər

1. Constraints və layout result contract-ını müəyyən et.
2. Measure və Arrange məsuliyyətlərini ayır.
3. Row və Column-u yeni modelə keçir.
4. Nested layout testləri yaz.
5. Gap, padding və alignment-i mərhələli əlavə et.
6. Overflow davranışını müəyyən et.

### Testlər

- Empty container.
- Tək child.
- Müxtəlif ölçülü child-lar.
- Nested Row/Column.
- Minimum/maksimum constraints.
- Çox dar və çox geniş available area.
- Text baseline alignment.

### Done meyarı

Layout nəticələri deterministic-dir və X server olmadan test edilir.

---

## Phase 4 — Rendering API və X11 Painter

**Məqsəd:** UI component-lərin platformadan müstəqil draw əməliyyatları verməsini təmin etmək.

### İşlər

1. Painter-in minimal əməliyyatlarını müəyyən et.
2. Text, fill və rectangle kimi əsas əməliyyatları ayır.
3. X11 Painter implement et.
4. XImage/Visual/pixel format işlərini backend-də saxla.
5. Alpha/coverage kontraktını müəyyənləşdir.
6. Flush və frame təqdimetmə qaydasını mərkəzləşdir.

### Testlər

- Fake Painter ilə UI render testləri.
- X11 screenshot/golden testləri.
- Pixel format və alpha blending testləri.

### Done meyarı

`TextNode`, `RowNode` və `ColumnNode` X11 funksiyalarını birbaşa çağırmır.

---

## Phase 5 — Text Engine refactor

**Məqsəd:** font resource management, text layout və glyph rasterization-u ayırmaq.

### İşlər

1. FreeType library/face lifecycle-ını RAII ilə təşkil et.
2. Font loading və lookup siyasətini müəyyən et.
3. UTF-8 decoding-i ayrıca, test edilən məsuliyyət et.
4. Text layout nəticəsini Measure və Rasterize üçün ortaq istifadə et.
5. Glyph rasterization-u Painter ilə uyğunlaşdır.
6. Font/glyph/text layout cache əlavə et.
7. HarfBuzz shaping üçün gələcək inteqrasiya nöqtəsini müəyyən et.

### Testlər

- ASCII və multi-byte UTF-8.
- Invalid UTF-8.
- Newline və line wrapping.
- Kerning.
- Boş string.
- Font tapılmadıqda error handling.
- Eyni text üçün Measure və raster ölçülərinin uyğunluğu.

### Done meyarı

Text layout ölçmə və render nəticələri eyni qaydalardan gəlir; native X11 detalları Text Engine-də yoxdur.

---

## Phase 6 — Invalidation, event və interaction

**Məqsəd:** UI dəyişikliklərinin doğru və səmərəli idarə olunması.

### İşlər

1. Layout dirty və paint dirty state-lərini ayır.
2. Invalidation-ın parent-lərə yayılma qaydasını müəyyən et.
3. Window resize zamanı root layout-u yenilə.
4. Pointer event-lərini ümumi event modelinə daxil et.
5. Hit testing əlavə et.
6. Keyboard focus sistemini əlavə et.
7. Lazım olduqda event propagation və pointer capture əlavə et.

### Done meyarı

Yalnız dəyişən hissələr yenidən layout/render olunur; input event-ləri düzgün node-a çatdırılır.

---

## Phase 7 — Style və Widget API

**Məqsəd:** arxitekturanın üzərində istifadə oluna bilən toolkit API qurmaq.

### İşlər

- Text style.
- Background/foreground.
- Padding/gap/border.
- Container və Image.
- Button.
- Input.
- Focus/hover/pressed state.
- Sadə theme default-ları.

### Done meyarı

Widget-lər rendering və layout engine-in təkrar implementasiyası deyil; mövcud sistemlərin üzərində qurulur.

---

## Phase 8 — Stabilizasiya, build və distribution

**Məqsəd:** NovaUI-nı yalnız öz example layihəsində işləyən koddan istifadə edilə bilən library-yə çevirmək.

### İşlər

- Unit, integration və golden image testləri.
- AddressSanitizer və UndefinedBehaviorSanitizer build variantları.
- Compiler warning-ləri.
- Public/private header sərhədi.
- CMake install/export target-ləri.
- Dependency discovery və asset/font path siyasəti.
- README, API docs və minimal example.
- Clean build test: build qovluğu silindikdən sonra sıfırdan build.

### Done meyarı

Başqa CMake layihəsi NovaUI-nı documented üsulla əlavə edə və example-ı build/run edə bilir.

---

# 6. Test strategiyası

| Modul | Test növü | X11 lazımdır? |
|---|---|---:|
| Geometry | Unit | Xeyr |
| Node ownership/tree | Unit | Xeyr |
| Layout | Unit | Xeyr |
| UTF-8 decoder | Unit | Xeyr |
| Text layout | Unit | Xeyr, font test resource-u lazımdır |
| Glyph rasterization | Unit/golden | Xeyr, FreeType lazımdır |
| Painter contract | Fake/mock | Xeyr |
| X11 backend | Integration | Bəli |
| Full UI output | Screenshot/golden | Bəli |

Test dizaynında əsas prinsip: mümkün qədər çox logic testini X11-dən kənarda saxla. X11 testləri backend-in native inteqrasiyasını yoxlasın, bütün layout alqoritmini yox.

---

# 7. Texniki keyfiyyət və resurs idarəetməsi

## 7.1. RAII

Bütün native resursların sahibi aydın olmalıdır:

- FreeType library və face.
- X11 Display.
- X11 Window.
- X11 GC.
- XImage və onun data buffer-i.

Hər resurs üçün cavablandır:

1. Kim yaradır?
2. Kim sahibidir?
3. Kim azad edir?
4. Copy mümkündürmü?
5. Move mümkündürmü?
6. Initialization yarıda uğursuz olsa, nə baş verir?

## 7.2. Error handling

- Initialization xətaları aydın error konteksti verməlidir.
- Unsupported font və font file not found fərqli vəziyyətlərdir.
- Native backend xətaları UI component-lərin daxilində səssizcə udulmamalıdır.
- Library API-də exception siyasəti ardıcıl olmalıdır.

## 7.3. DPI və koordinat sistemi

- Logical UI coordinate ilə physical pixel anlayışını qarışdırma.
- Scale factor-un harada tətbiq olunduğunu müəyyən et.
- Layout nəticələri logical space-də, backend isə platformanın pixel koordinatlarında işləyə bilər.
- Bu qərarı gecikdirəcəksənsə, ən azı bütün ölçülərin eyni vahiddə olduğunu təmin et.

## 7.4. Performance

İlk prioritet optimizasiya deyil, ölçülə bilən və təkrarlana bilən davranışdır. Sonra aşağıdakıları ölç:

- Layout pass sayı.
- Text layout və glyph rasterization sayı.
- XImage allocation sayı.
- Draw operation sayı.
- Full-tree və partial redraw müddəti.

Ölçmədən mürəkkəb batching və cache sistemi yaratma.

---

# 8. İlk olaraq açılmalı development issue-lər

Bu issue-ləri repository-də ayrıca task kimi istifadə edə bilərsən.

| ID | Issue | Prioritet | Asılılıq |
|---|---|---|---|
| NOVA-001 | Define architecture boundaries and dependency rules | P0 | — |
| NOVA-002 | Introduce platform-independent geometry value types | P0 | NOVA-001 |
| NOVA-003 | Define Node tree ownership and parent invariant | P0 | NOVA-001 |
| NOVA-004 | Remove X11 types from Core and UI public contracts | P0 | NOVA-001, NOVA-002 |
| NOVA-005 | Introduce platform window and event contracts | P0 | NOVA-001 |
| NOVA-006 | Move X11 window lifecycle into X11 backend | P0 | NOVA-005 |
| NOVA-007 | Define constraint-based layout contract | P0 | NOVA-002 |
| NOVA-008 | Refactor Row and Column to two-pass layout | P0 | NOVA-007 |
| NOVA-009 | Introduce platform-independent Painter API | P0 | NOVA-001 |
| NOVA-010 | Implement X11 Painter adapter | P1 | NOVA-009 |
| NOVA-011 | Refactor TextNode to use Painter contract | P1 | NOVA-009, NOVA-010 |
| NOVA-012 | Define FreeType RAII ownership model | P1 | NOVA-001 |
| NOVA-013 | Share text layout result between measure and rasterize | P1 | NOVA-012 |
| NOVA-014 | Add glyph and text layout cache | P1 | NOVA-013 |
| NOVA-015 | Add layout and paint dirty flags | P1 | NOVA-007, NOVA-009 |
| NOVA-016 | Translate X11 input events to NovaUI events | P1 | NOVA-005 |
| NOVA-017 | Implement hit testing and basic event dispatch | P2 | NOVA-016, NOVA-002 |
| NOVA-018 | Add focus management | P2 | NOVA-017 |
| NOVA-019 | Define lightweight style model | P2 | NOVA-007, NOVA-009 |
| NOVA-020 | Add Button and Image components on top of existing systems | P2 | NOVA-019, NOVA-017 |
| NOVA-021 | Add unit, integration and golden rendering tests | P0/P1 | Parallel, by module |
| NOVA-022 | Package and export NovaUI through CMake | P2 | Core/API boundaries stable |

---

# 9. Refactor zamanı qəbul ediləcək əsas qərarlar

Aşağıdakı qərarları təsadüfi kod seçimləri kimi yox, qısa Architecture Decision Record (ADR) kimi saxla.

| Qərar | Tövsiyə olunan default | Nə vaxt yenidən baxılmalıdır? |
|---|---|---|
| Platform abstraction | Ports and Adapters | İkinci backend real ehtiyac olduqda |
| Node ownership | Tree üçün exclusive ownership | Node sharing use-case-i sübut olunarsa |
| Layout | Constraints + Measure/Arrange | Daha inkişaf etmiş layout davranışı lazım olduqda |
| Rendering | Sadə Painter contract | Batching/GPU renderer tələbi ölçmə ilə sübut olunarsa |
| Text | Text layout nəticəsini paylaşmaq | Shaping və bidi tələbi genişlənəndə |
| Invalidation | Layout dirty + paint dirty | Partial redraw optimizasiyası tələb olunanda |
| Events | Native-to-generic translation + dispatcher | Event routing mürəkkəbləşəndə |
| Style | Lightweight style object | Theme/inheritance ehtiyacı artanda |

ADR formatı sadə ola bilər:

- **Context:** hansı problem var?
- **Decision:** nəyi seçirik?
- **Alternatives:** hansı variantlara baxdıq?
- **Consequences:** bu seçimin faydası və qiyməti nədir?

---

# 10. Nəticə: indi konkret olaraq nədən başlamalısan?

İlk növbədə bu ardıcıllığı saxla:

1. **Arxitektura qərarlarını yaz:** dependency istiqaməti, ownership, Geometry, layout və rendering kontraktı.
2. **Geometry və Node ownership-i sabitləşdir:** bunlar digər sistemlərin təməlidir.
3. **X11 sərhədini çıxar:** X11 yalnız platform backend-də qalsın.
4. **Layout Engine-i yenilə:** constraints, Measure və Arrange.
5. **Painter API qur:** UI component-lər native X11 drawing etməsin.
6. **Text Engine-i ayır:** font resource, text layout və glyph rasterization fərqli məsuliyyətlər olsun.
7. **Dirty flags və cache əlavə et:** yalnız real dəyişiklikləri yenidən hesabla.
8. **Event və widget sisteminə keç:** Button, Input və digər interaktiv komponentləri bundan sonra qur.

## Son prinsip

NovaUI-nın keyfiyyəti neçə widget-in olmasından çox, həmin widget-lərin hansı sabit sistemlərin üzərində qurulmasından asılıdır. Əvvəl Core, Geometry, Layout, Rendering və Platform sərhədlərini düzgün qur. Sonra hər yeni komponent bu sistemlərdən istifadə edən kiçik bir kompozisiya olmalıdır.
