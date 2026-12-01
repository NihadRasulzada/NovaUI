Başa düşdüm. Sənə CSS-in bütün xüsusiyyətlərinin texniki sənədlər şəklində deyil, mövzulara bölünmüş, sistemli CSS Cheat Sheet / CSS Master Reference formasında siyahısı lazımdır.

Mən bunu aşağıdakı kimi kateqoriyalara ayırmağı tövsiyə edirəm. Bu struktur CSS-i sıfırdan professional səviyyəyə qədər öyrənmək üçün də uyğundur.

CSS – Complete Categorized Reference

1. CSS Fundamentals

- CSS Syntax
- Selectors
- Universal Selector
- Element Selector
- Class Selector
- ID Selector
- Attribute Selectors
- Combinators
- Specificity
- Inheritance
- Cascade
- CSS Variables (Custom Properties)
- CSS Units (px, em, rem, vh, vw, %)

2. Box Model

- width
- height
- min-width
- max-width
- min-height
- max-height
- margin
- margin-top, margin-right, margin-bottom, margin-left
- padding
- padding-top, padding-right, padding-bottom, padding-left
- box-sizing
- overflow
- overflow-x
- overflow-y
- overflow-wrap
- box-decoration-break
- aspect-ratio

3. Display & Visibility

- display
- visibility
- opacity
- content-visibility
- contain
- container-type
- container-name

Display values:

- block
- inline
- inline-block
- none
- flex
- inline-flex
- grid
- inline-grid
- flow-root
- table
- list-item
- contents

4. Positioning

- position
- top
- right
- bottom
- left
- inset
- inset-block
- inset-inline
- z-index
- float
- clear
- isolation

Position values:

- static
- relative
- absolute
- fixed
- sticky

5. Flexbox

- display: flex
- flex-direction
- flex-wrap
- flex-flow
- justify-content
- align-items
- align-content
- align-self
- flex
- flex-grow
- flex-shrink
- flex-basis
- order
- gap
- row-gap
- column-gap

6. CSS Grid

- display: grid
- grid-template-columns
- grid-template-rows
- grid-template-areas
- grid-template
- grid-auto-columns
- grid-auto-rows
- grid-auto-flow
- grid-column
- grid-column-start
- grid-column-end
- grid-row
- grid-row-start
- grid-row-end
- grid-area
- justify-items
- align-items
- place-items
- justify-content
- align-content
- place-content
- gap

7. Typography (Fonts & Text)

- font-family
- font-size
- font-weight
- font-style
- font-stretch
- font-variant
- font-feature-settings
- font-kerning
- font-optical-sizing
- font-size-adjust
- font-synthesis
- font
- line-height
- letter-spacing
- word-spacing
- text-align
- text-align-last
- text-indent
- text-transform
- text-decoration
- text-decoration-line
- text-decoration-color
- text-decoration-style
- text-decoration-thickness
- text-overflow
- text-shadow
- text-wrap
- text-wrap-mode
- white-space
- word-break
- overflow-wrap
- hyphens
- direction
- writing-mode
- vertical-align

8. Colors

- color
- opacity
- accent-color
- color-scheme
- caret-color
- fill
- stroke
- currentColor

Color formats:

- HEX
- RGB / RGBA
- HSL / HSLA
- HWB
- Lab / LCH
- OKLab / OKLCH
- Named Colors

9. Backgrounds

- background
- background-color
- background-image
- background-position
- background-position-x
- background-position-y
- background-repeat
- background-size
- background-attachment
- background-origin
- background-clip
- background-blend-mode

10. Borders & Corners

- border
- border-width
- border-style
- border-color
- border-top
- border-right
- border-bottom
- border-left
- border-radius
- border-top-left-radius
- border-top-right-radius
- border-bottom-left-radius
- border-bottom-right-radius
- border-image
- border-collapse
- border-spacing
- outline
- outline-width
- outline-style
- outline-color
- outline-offset

11. Shadows & Effects

- box-shadow
- text-shadow
- filter
- backdrop-filter
- mix-blend-mode
- background-blend-mode
- clip-path
- mask
- mask-image
- mask-size
- mask-position
- mask-repeat

12. Transforms

- transform
- transform-origin
- transform-style
- transform-box
- translate
- rotate
- scale
- perspective
- perspective-origin
- backface-visibility

Transform functions:

- translate()
- translateX()
- translateY()
- rotate()
- scale()
- skew()
- matrix()
- perspective()

13. Transitions & Animations

- transition
- transition-property
- transition-duration
- transition-timing-function
- transition-delay
- animation
- animation-name
- animation-duration
- animation-delay
- animation-iteration-count
- animation-direction
- animation-fill-mode
- animation-play-state
- animation-timing-function
- animation-composition
- @keyframes

14. Responsive Design

- @media
- @container
- @supports
- @import
- @viewport (legacy)
- Media Features
- Breakpoints
- Mobile-first Design
- Fluid Typography
- Responsive Images
- Container Queries

15. Lists & Tables

Lists

- list-style
- list-style-type
- list-style-position
- list-style-image
- marker

Tables

- border-collapse
- border-spacing
- table-layout
- caption-side
- empty-cells

16. Forms & Inputs

- appearance
- accent-color
- caret-color
- resize
- field-sizing
- ::placeholder
- :checked
- :disabled
- :enabled
- :focus
- :focus-visible
- :required
- :valid
- :invalid
- :read-only
- :read-write

17. Interactions & User Interface

- cursor
- pointer-events
- user-select
- resize
- scroll-behavior
- scrollbar-width
- scrollbar-color
- scroll-snap-type
- scroll-snap-align
- touch-action
- will-change

18. CSS Logical Properties

- margin-inline
- margin-block
- padding-inline
- padding-block
- inset-inline
- inset-block
- border-inline
- border-block
- inline-size
- block-size
- min-inline-size
- max-inline-size

19. Pseudo-classes & Pseudo-elements

Pseudo-classes

- :hover
- :active
- :focus
- :focus-visible
- :focus-within
- :first-child
- :last-child
- :nth-child()
- :nth-of-type()
- :not()
- :is()
- :where()
- :has()
- :root
- :empty
- :checked
- :disabled
- :enabled

Pseudo-elements

- ::before
- ::after
- ::first-letter
- ::first-line
- ::selection
- ::placeholder
- ::marker
- ::backdrop
- ::file-selector-button

20. Advanced CSS

- CSS Nesting
- CSS Custom Properties
- CSS Cascade Layers (@layer)
- CSS Subgrid
- CSS Anchor Positioning
- CSS Container Queries
- CSS Scroll-driven Animations
- CSS View Transitions
- CSS Houdini
- CSS Feature Queries
- CSS Functions (calc(), min(), max(), clamp())
- CSS Math Functions
- CSS @font-face
- CSS @property

Bu siyahını haradan tam və səliqəli əldə edə bilərsən?

MDN CSS Guides

Əsas tövsiyəmKateqoriyalara görə CSS modulları⁠￼

CSS-Tricks Almanac

CSS xüsusiyyətləri və izahları⁠￼

MDN CSS Reference

Bütün CSS property və sintaksisləri⁠￼

Mənim təklifim: Bu siyahını özün üçün CSS Master Checklist kimi istifadə et. Hər kateqoriyanı bitirdikcə işarələ. Beləliklə, React, Tailwind və Shadcn ilə işləyərkən də CSS-in arxasındakı mexanizmləri dərindən başa düşəcəksən.

Qeyd: Bu, öyrənmə üçün kateqoriyalaşdırılmış əsas siyahıdır, CSS-in bütün standart xüsusiyyətlərinin tam inventarı deyil. Tam inventar üçün MDN Reference-ə bax.

NovaUI üçün burada çox vacib bir arxitektura qərarı verməlisən: CSS-i C++-a birbaşa köçürməyə çalışma. CSS-in konseptlərini NovaUI-nin öz Style System-i kimi implement et.

Sənin məqsədin sadəcə Button, Text, Column, Row yaratmaq deyil. Məqsədin developer-in rahatlıqla UI qura bildiyi, Qt və ya React kimi deklarativ API təqdim edən C++ UI kitabxanası yaratmaqdır.

Mən NovaUI üçün belə bir arxitektura təklif edərdim:

1. Ümumi arxitektura

Application Layer

Application · Window · Event Loop

Component Layer

Button · Text · Input · Image · Container

Style System

Color · Font · Border · Padding · Margin · Shadow

Layout Engine

Box Model · Flexbox · Grid · Positioning

Rendering Engine

X11 · FreeType · Rasterization · Clipping

Burada ən vacib məqam budur: Component özünün necə çəkiləcəyini bilməməlidir. O, öz Style və Layout məlumatlarını təqdim etməlidir. Layout Engine ölçünü və mövqeyi hesablamalı, Rendering Engine isə nəticəni çəkməlidir.

2. Component tərəfində necə görünməlidir?

Mən component-lərin CSS property-lərini bir-bir qəbul etməsini tövsiyə etmirəm.

Məsələn, belə bir API pis seçim olardı:

Button(
"Click me",
120, 40,
Color(255, 0, 0),
2,
8,
12
);

Çünki:

- Parametrlərin mənası aydın deyil.
- Yeni property əlavə etdikdə API böyüyür.
- Hər component üçün təkrar kod yazmalı olursan.

Bunun əvəzinə Style Object yanaşmasından istifadə et.

Style.hpp

struct Style {
BoxStyle box;
LayoutStyle layout;
TypographyStyle typography;
BackgroundStyle background;
BorderStyle border;
ShadowStyle shadow;
TransformStyle transform;
InteractionStyle interaction;
};

Hər kateqoriya öz strukturuna malik olacaq.

Məsələn:

BoxStyle.hpp

struct BoxStyle {
Size width;
Size height;
Size minWidth;
Size maxWidth;
Size minHeight;
Size maxHeight;
Edges margin;
Edges padding;
BoxSizing boxSizing;
Overflow overflow;
};

TypographyStyle.hpp

struct TypographyStyle {
FontFamily fontFamily;
float fontSize;
FontWeight fontWeight;
FontStyle fontStyle;
Color color;
float lineHeight;
float letterSpacing;
float wordSpacing;
TextAlign textAlign;
TextDecoration textDecoration;
TextTransform textTransform;
};

BorderStyle.hpp

struct BorderStyle {
Edges width;
BorderType style;
Color color;
CornerRadius radius;
};

BackgroundStyle.hpp

struct BackgroundStyle {
Color color;
// Daha sonra image, gradient və s. əlavə edilə bilər.
};

LayoutStyle.hpp

struct LayoutStyle {
Display display;
Position position;
FlexDirection flexDirection;
FlexWrap flexWrap;
JustifyContent justifyContent;
AlignItems alignItems;
float gap;
int zIndex;
};

Bunlar ilkin API eskizləridir. Məsələn, Size, Edges, CornerRadius, Color kimi tipləri ayrıca yaratmalısan. float əvəzinə sonradan px, %, rem kimi vahidləri dəstəkləyən ölçü sistemi qurmaq daha düzgün olacaq.

3. Component-in istifadəsi necə olmalıdır?

Developer-in NovaUI ilə belə kod yazmasını istəyərdim:

auto button = Button("Click me");
button->SetStyle({
.box = {
.width = 140_px,
.height = 44_px,
.padding = Edges::All(12_px)
},
.background = {
.color = Color("#2563EB")
},
.border = {
.width = Edges::All(0_px),
.radius = CornerRadius::All(8_px)
},
.typography = {
.fontSize = 16,
.fontWeight = FontWeight::Medium,
.color = Color("#FFFFFF")
}
});

Bu API-nin üstünlüyü odur ki, gələcəkdə Button, Input, Card, Container və digər component-lər eyni Style sistemindən istifadə edəcək.

Məsələn:

Button

Button("Submit")
->SetStyle(buttonStyle);

Text

Text("Hello NovaUI")
->SetStyle(textStyle);

Container

Container({
Text("NovaUI"),
Button("Get Started")
})
->SetStyle(cardStyle);

Burada bir prinsipə diqqət et: bütün style property-ləri bütün component-lər üçün mənalı deyil. Məsələn, fontSize Button və Text üçün aktualdır, amma Container-in öz mətn məzmunu yoxdursa, onun typography xüsusiyyətləri yalnız uşaqlarına miras qala bilər.

4. Component-lər üçün ayrıca variant sistemi

CSS-də pseudo-class və state anlayışları var. NovaUI-də də bunların qarşılığını yaratmalısan.

Məsələn, Button:

Button("Submit")
->SetStyle({
.background = {
.color = Color("#2563EB")
}
})
->SetHoverStyle({
.background = {
.color = Color("#1D4ED8")
}
})
->SetActiveStyle({
.background = {
.color = Color("#1E40AF")
}
});

Burada CSS-in aşağıdakı anlayışlarını implement etmiş olursan:

CSS NovaUI
:hover SetHoverStyle()
:active SetActiveStyle()
:focus SetFocusStyle()
:disabled SetDisabledStyle()

Daha sonra bunları ayrıca StyleState və StyleResolver sistemi ilə idarə edə bilərsən.

5. Component kataloqu necə olmalıdır?

Mən NovaUI-ni aşağıdakı kimi qruplaşdırardım:

Layout Components

Container

Row

Column

Stack

Flex

Grid

Spacer

ScrollView

Typography Components

Text

Heading

Paragraph

Label

RichText

Interactive Components

Button

IconButton

Input

Checkbox

RadioButton

Switch

Slider

Visual Components

Image

Icon

Card

Divider

Badge

ProgressBar

Bu component-lərin hamısı eyni Node bazasından törəyə bilər. Lakin hər component özünə uyğun ölçmə, layout və render davranışına malik olmalıdır.

6. CSS-dən NovaUI-yə uyğunlaşdırma

Bütün CSS xüsusiyyətlərini eynilə implement etmək lazım deyil. Onları NovaUI üçün funksional qruplara böl:

CSS kateqoriyası NovaUI subsystem
Box Model Box Model Engine
Typography Font & Text Engine
Borders Border Renderer
Backgrounds Background Renderer
Flexbox Flex Layout Engine
Grid Grid Layout Engine
Positioning Positioning Engine
Shadows Effects Renderer
Transforms Transform Engine
Animations Animation Engine
Pseudo-classes State & Interaction System
Responsive Constraint & Adaptive Layout
Colors Color System
Overflow Clipping & Scrolling System

7. Tövsiyə etdiyim folder strukturu

NovaUI/
├── include/
│ └── NovaUI/
│ ├── Core/
│ │ ├── Application.hpp
│ │ ├── Node.hpp
│ │ └── Window.hpp
│ │
│ ├── Components/
│ │ ├── Button.hpp
│ │ ├── Text.hpp
│ │ ├── Input.hpp
│ │ ├── Container.hpp
│ │ └── Image.hpp
│ │
│ ├── Style/
│ │ ├── Style.hpp
│ │ ├── BoxStyle.hpp
│ │ ├── TypographyStyle.hpp
│ │ ├── BorderStyle.hpp
│ │ ├── BackgroundStyle.hpp
│ │ ├── ShadowStyle.hpp
│ │ └── TransformStyle.hpp
│ │
│ ├── Layout/
│ │ ├── BoxModel.hpp
│ │ ├── FlexLayout.hpp
│ │ ├── GridLayout.hpp
│ │ └── Positioning.hpp
│ │
│ ├── Graphics/
│ │ ├── Color.hpp
│ │ ├── Painter.hpp
│ │ ├── BorderRenderer.hpp
│ │ └── ShadowRenderer.hpp
│ │
│ └── Typography/
│ ├── FontManager.hpp
│ └── TextMetrics.hpp
│
└── src/

8. NovaUI üçün implementasiya ardıcıllığı

Sənin hazırkı NovaUI vəziyyətini nəzərə alsaq, artıq Node, TextNode, ColumnNode, RowNode, Layout/Arrange və FreeType əsaslı text rendering üzərində işləmisən. Ona görə mən belə davam edərdim.

NovaUI Style & Component Roadmap

- Phase 1 — Core Style System
  İlk prioritet
  - Color
  - Size / Units
  - Edges
  - BoxStyle
  - TypographyStyle
  - BorderStyle
  - BackgroundStyle
  - Style
- Phase 2 — Box Model
  - Content box
  - Padding box
  - Border box
  - Margin
  - Box sizing
  - Min / Max dimensions
  - Overflow
- Phase 3 — Visual Rendering
  - Background color
  - Border
  - Border radius
  - Outline
  - Box shadow
  - Clipping
  - Gradient
- Phase 4 — Typography
  - Font weight
  - Font style
  - Line height
  - Text alignment
  - Letter spacing
  - Text decoration
  - Text wrapping
- Phase 5 — Layout Engine
  - Flexbox
  - Alignment
  - Gap
  - Grid
  - Positioning
- Phase 6 — Component System
  - Button
  - Input
  - Checkbox
  - Card
  - Image
  - ScrollView
  - Switch
- Phase 7 — Interaction & Animation
  - Hover
  - Active
  - Focus
  - Disabled
  - Transitions
  - Animations

Ən vacib arxitektura qərarım

NovaUI-də üç şeyi bir-birindən ayır:

- Component – Nədir? Məsələn, Button.
- Style – Necə görünür? Məsələn, mavi background, 8px radius.
- Layout – Harada və hansı ölçüdə yerləşir? Məsələn, 140×44px.

Bu üç məsələni bir-birinə qarışdırmasan, gələcəkdə Grid, Flexbox, Border Radius, Shadow və digər xüsusiyyətləri əlavə etmək xeyli asanlaşacaq.

Məncə, hazırda NovaUI-də yeni component-lər yazmağa tələsmə. Əvvəlcə Style System + Box Model + Rendering üçlüyünü düzgün qur. Bu, kitabxananın gələcək inkişafı üçün fundamental təməldir.

NovaUI üçün component arxitekturası hazırlayırsansa, React, React Native, Flutter və SwiftUI-nin component/widget kataloqlarını müqayisə etmək çox faydalıdır.

Burada bir fərqi nəzərə alaq:

- React: HTML elementləri və developer-in yaratdığı reusable component-lər.
- React Native: Native mobil UI komponentləri.
- Flutter: Widget əsaslı UI sistemi.
- SwiftUI: View və Controls əsaslı deklarativ UI sistemi.

Aşağıda bunların component-lərini funksional kateqoriyalar üzrə qruplaşdırmışam. Məqsəd NovaUI üçün də istifadə edə biləcəyin geniş komponent kataloqu yaratmaqdır.

1. Layout Components

React

- Fragment
- Suspense
- StrictMode
- Portal
- Developer-defined Container, Stack, Grid

React Native

- View
- SafeAreaView
- ScrollView
- FlatList
- SectionList
- VirtualizedList

Flutter

- Container
- Row
- Column
- Stack
- Wrap
- Center
- Align
- Padding
- SizedBox
- Expanded
- Flexible
- Spacer
- ConstrainedBox
- FractionallySizedBox
- FittedBox
- LayoutBuilder

SwiftUI

- VStack
- HStack
- ZStack
- LazyVStack
- LazyHStack
- LazyVGrid
- LazyHGrid
- Grid
- ScrollView
- GeometryReader
- Spacer
- Divider

2. Text & Typography Components

React React Native Flutter SwiftUI
h1–h6 Text Text Text
p Text RichText Text
span Text SelectableText Text
strong Text Text.rich Text
label Text DefaultTextStyle Label
pre Text SelectableText Text
code Text RichText Text

Əlavə imkanlar:

- Rich Text
- Selectable Text
- Text Span
- Text Input
- Markdown Text
- Attributed Text

3. Buttons & Actions

React ecosystem React Native Flutter SwiftUI
Button Button ElevatedButton Button
IconButton Pressable TextButton Button
ToggleButton TouchableOpacity OutlinedButton Menu
DropdownButton TouchableHighlight IconButton ControlGroup
ActionButton TouchableWithoutFeedback FloatingActionButton ShareLink
SplitButton Pressable FilledButton Link

4. Form & Input Components

React ecosystem React Native Flutter SwiftUI
Input TextInput TextField TextField
TextArea TextInput multiline TextField multiline TextEditor
Checkbox Switch / custom Checkbox Toggle
Radio custom Radio Picker
Select custom DropdownButton Picker
Slider custom Slider Slider
Range Slider custom RangeSlider Slider
DatePicker custom DatePicker DatePicker
TimePicker custom TimePicker DatePicker
FileInput ImagePicker / custom File picker PhotosPicker
Form custom Form Form
SearchInput TextInput SearchBar Searchable

5. Navigation Components

React ecosystem React Native Flutter SwiftUI
Navbar custom NavigationBar TabView
Sidebar custom NavigationDrawer NavigationSplitView
Tabs custom TabBar TabView
Breadcrumb custom custom custom
Drawer custom Drawer NavigationStack
Menu custom MenuAnchor Menu
Dropdown custom DropdownMenu Menu
Navigation Link custom Navigator NavigationLink
Pagination custom custom custom
Bottom Navigation custom NavigationBar TabView
Top Navigation custom AppBar NavigationStack
Navigation Rail custom NavigationRail NavigationSplitView

6. Data Display Components

React ecosystem React Native Flutter SwiftUI
Table custom DataTable Table
List FlatList ListView List
Grid custom GridView LazyVGrid
Card custom Card custom View
Avatar custom CircleAvatar custom View
Badge custom Badge badge modifier
Chip custom Chip custom View
Accordion custom ExpansionTile DisclosureGroup
TreeView custom custom OutlineGroup
Carousel custom PageView TabView
Timeline custom custom custom View
ProgressBar custom LinearProgressIndicator ProgressView
Circular Progress custom CircularProgressIndicator ProgressView
Tooltip custom Tooltip help modifier

7. Images, Icons & Media

React ecosystem React Native Flutter SwiftUI
Image Image Image Image
Video custom / library VideoPlayer VideoPlayer
Audio custom / library AudioPlayer custom
Icon SVG / icon libraries Icon Image / SF Symbols
Avatar custom CircleAvatar custom View
ImageBackground ImageBackground DecorationImage background
Gallery custom GridView LazyVGrid
WebView WebView library WebView plugin WebView wrapper

8. Dialogs, Overlays & Popups

React ecosystem React Native Flutter SwiftUI
Modal Modal Dialog sheet
Alert Alert AlertDialog alert
Toast custom custom / package custom overlay
Snackbar custom SnackBar custom overlay
Popover custom Popover popover
Tooltip custom Tooltip help
Bottom Sheet custom ModalBottomSheet sheet
Context Menu custom ContextMenu contextMenu
Dropdown Menu custom DropdownMenu Menu
Loading Overlay custom ModalBarrier overlay

9. Feedback & Status Components

React ecosystem React Native Flutter SwiftUI
Spinner ActivityIndicator CircularProgressIndicator ProgressView
ProgressBar custom LinearProgressIndicator ProgressView
Skeleton custom custom redacted
Badge custom Badge badge
Status Indicator custom custom custom View
Empty State custom custom ContentUnavailableView
Error View custom custom ContentUnavailableView
Refresh Indicator custom RefreshIndicator refreshable

10. Gesture & Interaction Components

React ecosystem React Native Flutter SwiftUI
Click Handler Pressable GestureDetector onTapGesture
Drag PanResponder Draggable onDrag
Long Press onLongPress onLongPress onLongPressGesture
Swipe Gesture library Dismissible swipeActions
Pinch Zoom Gesture library InteractiveViewer MagnifyGesture
Hover CSS / events MouseRegion onHover
Focus focus events Focus FocusState
Keyboard keyboard events KeyboardListener onKeyPress

11. Date, Time & Calendar Components

React ecosystem React Native Flutter SwiftUI
DatePicker custom DatePicker DatePicker
TimePicker custom TimePicker DatePicker
Calendar custom Calendar package DatePicker
DateRangePicker custom DateRangePicker custom
MonthPicker custom custom custom
Countdown custom Timer / custom TimelineView
Clock custom custom TimelineView

12. Charts & Data Visualization

Bu kateqoriya NovaUI üçün xüsusilə maraqlıdır. Çünki gələcəkdə desktop dashboard və admin panel hazırlamaq istəyə bilərsən.

React ecosystem React Native Flutter SwiftUI
LineChart chart library LineChart Charts
BarChart chart library BarChart Charts
PieChart chart library PieChart Charts
AreaChart chart library custom Charts
ScatterChart chart library custom Charts
DonutChart chart library custom Charts
CandlestickChart chart library custom Charts
Gauge custom custom Gauge

13. Scrolling & Virtualization

React ecosystem React Native Flutter SwiftUI
ScrollView ScrollView SingleChildScrollView ScrollView
Virtual List FlatList ListView.builder LazyVStack
Virtual Grid custom GridView.builder LazyVGrid
Horizontal List FlatList horizontal ListView horizontal LazyHStack
Refresh custom RefreshIndicator refreshable
Page Scroller custom PageView TabView

14. Shapes, Borders & Decoration

Bu hissə NovaUI-nin Graphics və Rendering Engine-i ilə birbaşa əlaqəlidir.

React ecosystem React Native Flutter SwiftUI
Border CSS BoxDecoration overlay / stroke
Rounded Rectangle CSS BoxDecoration RoundedRectangle
Circle CSS Circle Circle
Ellipse CSS Ellipse Ellipse
Line SVG / CSS CustomPaint Path
Path SVG Path Path
Gradient CSS LinearGradient LinearGradient
Shadow CSS BoxShadow shadow
Clip CSS / SVG ClipPath clipShape
Mask CSS ShaderMask mask

15. Accessibility Components & Features

React ecosystem React Native Flutter SwiftUI
Accessible Label aria-label Semantics accessibilityLabel
Accessible Group role Semantics accessibilityElement
Focus Management focus API FocusScope FocusState
Live Announcement aria-live Semantics accessibilityAnnouncement
Hidden Element aria-hidden ExcludeSemantics accessibilityHidden
Accessible Actions aria-* Custom Semantics accessibilityAction

16. System & Platform Components

React Native Flutter SwiftUI
StatusBar SystemChrome StatusBar configuration
KeyboardAvoidingView viewInsets Keyboard handling
SafeAreaView SafeArea safeAreaInset
PlatformColor ColorScheme Color
AppState WidgetsBinding ScenePhase
Linking UrlLauncher openURL
Clipboard Clipboard PasteButton / Pasteboard APIs
Haptic Feedback HapticFeedback SensoryFeedback

17. React-in özündə olan HTML Components

Burada vacib bir fərq var: React-in özündə Button, Card, Input kimi hazır UI kitabxanası yoxdur. React əsasən component yaratmaq və idarə etmək üçün sistem təqdim edir. React DOM isə HTML elementlərini render edir.

React-də istifadə edilən native HTML elementləri:

Structural

- div
- main
- section
- article
- header
- footer
- nav
- aside

Text

- h1 – h6
- p
- span
- strong
- em
- small
- blockquote
- pre
- code

Interactive

- button
- a
- input
- textarea
- select
- option
- label
- form

Media

- img
- video
- audio
- canvas
- svg
- iframe

Data

- table
- thead
- tbody
- tr
- th
- td
- ul
- ol
- li

18. NovaUI üçün yekun Component Architecture

Mən bu dörd texnologiyanın yanaşmalarını birləşdirərək NovaUI üçün aşağıdakı kataloqu hədəf götürərdim.

NovaUI Component Catalog

Təklif olunan gələcək component kataloqu

Core & Layout

Container, Row, Column, Stack, Grid, Flex, Spacer, ScrollView, SafeArea

Typography

Text, Heading, Paragraph, RichText, Label, SelectableText

Actions

Button, IconButton, FloatingActionButton, Link, MenuButton

Inputs

TextInput, TextArea, Checkbox, Radio, Switch, Slider, Select, DatePicker

Navigation

TabBar, NavigationBar, Sidebar, Drawer, Breadcrumb, Pagination

Display

Card, Avatar, Badge, Chip, List, Table, TreeView, Accordion

Media

Image, Icon, Video, Audio, Gallery, Carousel

Feedback

ProgressBar, Spinner, Skeleton, Snackbar, Toast, EmptyState

Overlays

Dialog, Modal, Alert, Popover, Tooltip, BottomSheet, ContextMenu

Gestures

Draggable, Swipeable, GestureDetector, Hoverable, Focusable

Data Visualization

LineChart, BarChart, PieChart, AreaChart, Gauge

Shapes & Graphics

Rectangle, Circle, Ellipse, Path, Gradient, Border, Shadow

Accessibility

Semantics, AccessibleGroup, FocusScope

Platform

Window, Keyboard, Clipboard, SystemMenu, FilePicker

Hansı texnologiyadan nə götürməlisən?

Texnologiya NovaUI üçün öyrəniləcək əsas yanaşma
React Component composition, props, reusable components
React Native Native controls, gestures, platform integration
Flutter Widget tree, constraints, composition
SwiftUI Declarative UI, modifiers, view composition

Mənim NovaUI üçün ən vacib tövsiyəm

Component-ləri iki səviyyəyə böl:

1. Primitive Components

Bunlar fundamental komponentlərdir:

- Text
- Container
- Row
- Column
- Image
- Button
- Input
- ScrollView

2. Composite Components

Bunlar primitive komponentlərdən yaradılır:

- Card
- Dialog
- NavigationBar
- Sidebar
- Dropdown
- DataTable
- DatePicker
- TabView
- Accordion

Məsələn, Card ayrıca aşağı səviyyəli rendering mexanizmi tələb etməməlidir. Onu Container + Column + Text + Image vasitəsilə qurmaq mümkün olmalıdır.

Vacib arxitektura prinsipi: Hər görünən UI elementi üçün ayrıca C++ class yaratmaq məcburiyyətində deyilsən. Bəzi elementlər sadəcə mövcud primitive-lərin composition-u olmalıdır.

Bu yanaşma ilə NovaUI həm komponent baxımından genişlənə, həm də kod bazası idarəolunan qala bilər.

Rəsmi komponent kataloqlarını da müqayisə etmək üçün:

- React Native – Components and APIs⁠￼
- Flutter – Widget Catalog⁠￼
- SwiftUI – Views and Controls⁠￼
- React – API Reference⁠￼
