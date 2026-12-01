// ==WindhawkMod==
// @id              simple-wallpaper-switcher
// @name            Simple Wallpaper Switcher
// @description     Browse wallpaper folders, switch with smooth transitions, and position the picker with a snap overlay.
// @version         0.3.0
// @author          HHeitlager
// @github          https://github.com/hheitlager
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lole32 -loleaut32 -lruntimeobject -lshell32 -lcomctl32 -lshlwapi -luuid -ldwmapi -luxtheme -lgdi32 -lmsimg32 -ld2d1 -ldwrite -lwindowscodecs -lgdiplus -ladvapi32 -lshcore
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Simple Wallpaper Switcher

Browse your wallpaper collection from the Windows tray or a hotkey. Find an image, preview it in Gallery or Carousel, and apply it with an animated transition.

![Simple Wallpaper Switcher showing the picker and wallpaper changes](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/assets/simple-wallpaper-switcher-banner-v0.3.0.gif)

## Sneak peeks

| Gallery | Carousel |
|:---:|:---:|
| ![Browsing wallpapers in Gallery](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/assets/simple-wallpaper-switcher-gallery.gif) | ![Browsing wallpapers in Carousel](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/assets/simple-wallpaper-switcher-carousel.gif) |

| Systemtray Menu | Panel Types |
|:---:|:---:|
| ![Quick menu](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/assets/simple-wallpaper-switcher-taskbar-quick-menu-v0.3.0.png) | ![Panel Types](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/assets/simple-wallpaper-switcher-panel-types-v0.3.0.png) |

## Get started

1. Set **Wallpaper folder** in Windhawk. The picker supports JPEG, JFIF, PNG, BMP, and WebP.
2. Open the picker from the tray icon or press **Ctrl+Alt+W**.
3. Browse with the mouse wheel or arrow keys. Click a wallpaper or press **Enter** or **Space** to apply it.

Use the breadcrumb to browse subfolders. Click the magnifying glass or start typing to filter by filename. Press **Tab** to move between search and the results. **Esc** clears an active search or closes the picker.

## Gallery and Carousel

- **Gallery** offers Compact, Fullscreen, and Honeycomb. Fullscreen Thumbnails supports **4 × 3**, **5 × 4**, and **7 × 5** layouts. At 7 × 5, each card shows its title and expands to show metadata on hover or selection.
- **Carousel** offers Cover Flow, Deck, Curved Flow, Strip, Fan, Slanted Cards, and Straight Cards.
- Use **Quick Edit** to position Compact Gallery or Carousel. Drag the cards or floating controls in Carousel and release to save the highlighted position.
- Choose a theme, picker material, and control layout in Windhawk. Available materials vary by view.

The **tray quick menu** gives you direct access to wallpaper switching, picker views, fullscreen density, wallpaper target and fit, wallpaper mode, and transitions.

## Wallpaper mode

**Picture** applies the wallpaper you choose. **Slideshow** changes it automatically at a configurable interval from one minute to one day, with optional Shuffle. Manually applying a wallpaper restarts the countdown.

Choose the monitor under the pointer, all monitors, or a single wallpaper spanning the desktop. With **Monitor under cursor**, slideshow changes follow the pointer at the time of each change. Windows applies the chosen fit system-wide and uses Span positioning when the target is **Span across monitors**.

Choose an effect such as Fade, Wave, Iris, or Split Reveal, or use **Random**. If you choose another wallpaper during a transition, the animation retargets to the latest selection.

The last wallpaper applied stays in Windows after you disable or remove the mod.

## Default shortcuts

| Shortcut | Action |
|---|---|
| Ctrl+Alt+W | Open or close the picker |
| Ctrl+Alt+N / P / R | Apply the next, previous, or a random wallpaper |
| Ctrl+Shift+Alt+V | Switch between Gallery and Carousel |
| Ctrl+Shift+V | Cycle the current picker’s layouts or styles |
| Ctrl+Shift+T | Cycle wallpaper transitions |
| Ctrl+Shift+E | Open Quick Edit |
| Ctrl+Shift+F / O | Choose or open the wallpaper folder |

Change shortcuts in Windhawk settings.

## License

Licensed under the [MIT License](https://raw.githubusercontent.com/hheitlager/simple-wallpaper-switcher/main/LICENSE).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
  - WallpaperFolder: ""
    $name: Wallpaper folder
    $description: Folder containing the images shown in the picker.
  - Interface: grid
    $name: Picker view
    $description: Choose a continuously browsable Gallery or Carousel. Each view keeps its own layout and material settings below.
    $options:
      - grid: Gallery
      - carousel: Carousel
  - OpenHotkey: "ctrl+alt+w"
    $name: Open picker hotkey
    $description: Shortcut such as ctrl+alt+w, ctrl+shift+f1, or alt+space. Leave empty to disable it.
  - WallpaperTransition: random
    $name: Wallpaper transition
    $description: Animation used when applying a different wallpaper.
    $options:
      - none: None
      - random: Random (avoid repeating the previous effect)
      - fade: Fade
      - iris: Iris (random opening or closing)
      - slide: Slide
      - zoom: Zoom
      - wipe: Wipe (random direction)
      - dissolve: Dissolve
      - blur-fade: Blur Fade
      - split-reveal: Split Reveal (random orientation)
      - wave: Wave (random direction)
- Appearance:
  - Theme: system
    $name: Theme
    $description: Choose Windows colors or a shared theme palette for the picker and its controls.
    $options:
      - system: Windows / System
      - monochrome: Monochrome
      - catppuccin: Catppuccin Mocha
      - catppuccin-latte: Catppuccin Latte
      - emberveil: Emberveil
      - emberveil-midnight: Emberveil Midnight
      - emberveil-daybreak: Emberveil Daybreak
      - emerald: Emerald
      - dracula: Dracula
      - dracula-light: Dracula Light
      - nord: Nord
      - nord-light: Nord Light
      - gruvbox: Gruvbox Dark
      - gruvbox-light: Gruvbox Light
      - tokyo-night: Tokyo Night
      - tokyo-night-day: Tokyo Night Day
      - solarized-dark: Solarized Dark
      - solarized-light: Solarized Light
      - rose-pine: Rosé Pine
      - everforest: Everforest
      - synthwave-84: SynthWave '84
      - flexoki: Flexoki
      - kanagawa: Kanagawa
      - ayu: Ayu
      - one-dark: One Dark
  - AutomaticTheme: false
    $name: Automatic light/dark theme
    $description: Switch matching theme variants when Windows changes between light and dark mode.
  - ShowNavigationHelpers: true
    $name: Show navigation helpers
    $description: Show the entire picker helper section, including navigation hints, current view and transition, and their shortcut keycaps.
- Grid:
  - Style: grid
    $name: Gallery style
    $description: Choose a regular thumbnail grid or Honeycomb. Compact Gallery keeps its fixed rectangular layout.
    $options:
      - grid: Thumbnails
      - hexagons: Honeycomb
  - Layout: compact
    $name: Gallery layout
    $description: Compact keeps the picker small; Fullscreen uses the available monitor area.
    $options:
      - compact: Compact
      - fullscreen: Fullscreen
  - FullscreenDensity: 4x3
    $name: Fullscreen density
    $description: Columns × rows for the Thumbnails style in Fullscreen Gallery.
    $options:
      - 4x3: 4 × 3
      - 5x4: 5 × 4
      - 7x5: 7 × 5
  - Position: center
    $name: Compact Gallery position
    $description: Choose where Compact Gallery opens within the monitor's usable area; taskbars are excluded automatically. Press Ctrl+Shift+E to preview and move it (Ctrl+E remains a legacy shortcut).
    $options:
      - top-left: Top left
      - top-center: Top center
      - top-right: Top right
      - middle-left: Middle left
      - center: Center
      - middle-right: Middle right
      - bottom-left: Bottom left
      - bottom-center: Bottom center
      - bottom-right: Bottom right
  - PickerMaterial: solid
    $name: Picker material
    $description: Background behind the Gallery. Smoked-Out adds a subtle low-opacity black tint and is supported only in Fullscreen; Compact falls back to Solid. Transparent requires Fullscreen with Floating panel controls. Mica requires Windows 11 22H2 or later; Acrylic requires Windows composition.
    $options:
      - solid: Solid
      - smoked-out: Smoked-Out
      - mica: Mica
      - acrylic: Acrylic
      - transparent: Transparent
  - ControlsLayout: integrated
    $name: Control layout
    $description: Integrated controls share the picker surface. Floating panel groups the controls separately. Compact Gallery always uses integrated controls.
    $options:
      - integrated: Integrated
      - floating-panel: Floating panel
  - ControlMaterial: follow-interface
    $name: Control material
    $description: Background for the Fullscreen Gallery Floating panel. Compact Gallery uses the Picker material for its single surface.
    $options:
      - follow-interface: Follow picker
      - solid: Solid
      - mica: Mica
      - acrylic: Acrylic
  - FloatingPanelStyle: full
    $name: Floating panel style
    $description: Full shows the breadcrumb, search, and footer. Search-Only uses a compact search card; None hides the panel. Applies only to Fullscreen Gallery with Floating panel controls.
    $options:
      - full: Full
      - search-only: Search-Only
      - none: None
  $name: Gallery
- Carousel:
  - Style: cover-flow
    $name: Carousel style
    $description: Choose how wallpaper cards are arranged around the selected image.
    $options:
      - deck: Deck
      - cover-flow: Cover Flow
      - flow: Curved Flow
      - fan: Fan
      - strip: Strip
      - cards: Straight Cards
      - slant: Slanted Cards
  - Position: center
    $name: Carousel position
    $description: Place the Carousel and its floating controls near the top, center, or bottom of the usable screen. Press Ctrl+Shift+E to preview and move it; Ctrl+E remains a legacy shortcut.
    $options:
      - top: Top
      - center: Center
      - bottom: Bottom
  - PickerMaterial: transparent
    $name: Picker material
    $description: Background behind the Carousel. Smoked-Out adds a subtle low-opacity black tint over the desktop; Transparent shows the desktop unchanged.
    $options:
      - transparent: Transparent
      - smoked-out: Smoked-Out
  - ControlMaterial: solid
    $name: Control material
    $description: Carousel controls always use a Floating panel so scrolling works across the open canvas. Choose the panel background here; Solid is the default for readable controls. Mica requires Windows 11 22H2 or later.
    $options:
      - solid: Solid
      - mica: Mica
      - acrylic: Acrylic
  - FloatingPanelStyle: full
    $name: Floating panel style
    $description: Choose which controls appear in the Carousel's Floating panel. Search-Only uses a compact search card; None hides the panel.
    $options:
      - full: Full
      - search-only: Search-Only
      - none: None
- Wallpaper:
  - WallpaperTarget: monitor-under-cursor
    $name: Wallpaper target
    $description: Choose which monitors receive the selected wallpaper. Span uses Windows' system-wide Span positioning mode.
    $options:
      - monitor-under-cursor: Monitor under cursor
      - all-monitors: All monitors
      - span: Span across monitors
  - WallpaperFit: fill
    $name: Wallpaper fit
    $description: Windows applies this positioning mode system-wide. Span target overrides this with Span.
    $options:
      - fill: Fill
      - fit: Fit
      - stretch: Stretch
      - tile: Tile
      - center: Center
  - BackgroundMode: picture
    $name: Wallpaper mode
    $description: Slideshow follows Wallpaper target. With Monitor under cursor, each timed change applies to the monitor under the pointer at that moment.
    $options:
      - picture: Picture
      - slideshow: Slideshow
  - SlideshowInterval: 30m
    $name: Change picture every
    $description: Applies in Slideshow mode. Manually applying a wallpaper restarts the countdown.
    $options:
      - 1m: 1 minute
      - 10m: 10 minutes
      - 30m: 30 minutes
      - 1h: 1 hour
      - 6h: 6 hours
      - 1d: 1 day
  - SlideshowShuffle: off
    $name: Shuffle
    $description: Play wallpapers in random order in Slideshow mode.
    $options:
      - "off": Off
      - "on": On
- Hotkeys:
  - NextWallpaperHotkey: "ctrl+alt+n"
    $name: Next wallpaper hotkey
    $description: Applies the next wallpaper globally. Leave empty to disable it.
  - PreviousWallpaperHotkey: "ctrl+alt+p"
    $name: Previous wallpaper hotkey
    $description: Applies the previous wallpaper globally. Leave empty to disable it.
  - RandomWallpaperHotkey: "ctrl+alt+r"
    $name: Random wallpaper hotkey
    $description: Applies a random wallpaper globally. Leave empty to disable it.
  - QuickEdit: "ctrl+shift+e"
    $name: Quick Edit shortcut
    $description: Works while the picker is active. Ctrl+E remains available as a legacy shortcut.
  - View: "ctrl+shift+v"
    $name: Cycle picker subview shortcut
    $description: Cycles Gallery layouts or Carousel styles within the current picker category.
  - Category: "ctrl+shift+alt+v"
    $name: Cycle picker category shortcut
    $description: Switches between Gallery and Carousel while the picker is active.
  - WallpaperTransition: "ctrl+shift+t"
    $name: Cycle wallpaper transition shortcut
    $description: Selects the next transition while the picker is active.
  - ChooseFolder: "ctrl+shift+f"
    $name: Choose wallpaper folder shortcut
    $description: Opens the folder chooser while the picker is active.
  - OpenFolder: "ctrl+shift+o"
    $name: Open wallpaper folder shortcut
    $description: Opens the configured wallpaper folder while the picker is active.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <winreg.h>
#include <sddl.h>
#include <propidl.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dxgi.h>
#include <propsys.h>
#include <wincodec.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <shellscalingapi.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <windhawk_api.h>
#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif
#include <winrt/base.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>

#include <algorithm>
#include <array>
#include <unordered_map>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <memory>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace {

constexpr UINT kTrayCallback = WM_APP + 1;
constexpr UINT kChooseFolder = 1003;
constexpr UINT kFolderLabelId = 3001;
constexpr UINT kPageLabelId = 3002;
constexpr UINT kSearchEditId = 3003;
constexpr UINT kControlPanelId = 3004;
constexpr int kPickerStatusRowHeight = 20;
constexpr int kSearchOnlyFooterTop = 57;
constexpr int kSearchOnlyFooterHeight = 66;
constexpr int kFullPanelFooterTop = 52;
constexpr int kPickerFooterHeight = 84;
constexpr int kCompactPickerHeight = 400;
constexpr int kPickerSurfaceCornerRadius = 10;
constexpr int kPickerSurfaceCornerDiameter =
    kPickerSurfaceCornerRadius * 2;
constexpr UINT kTrayOpen = 2001;
constexpr UINT kTrayPrevious = 2002;
constexpr UINT kTrayNext = 2003;
constexpr UINT kTrayRandom = 2004;
constexpr UINT kTrayChooseFolder = 2005;
constexpr UINT kTrayOpenFolder = 2006;
constexpr UINT kTrayPickerViewMenu = 2007;
constexpr UINT kTrayTransitionMenu = 2008;
constexpr UINT kTrayWallpaperTargetMenu = 2040;
constexpr UINT kTrayWallpaperFitMenu = 2041;
constexpr UINT kTrayTargetMonitorUnderCursor = 2042;
constexpr UINT kTrayTargetAllMonitors = 2043;
constexpr UINT kTrayTargetSpan = 2044;
constexpr UINT kTrayFitFill = 2045;
constexpr UINT kTrayFitFit = 2046;
constexpr UINT kTrayFitStretch = 2047;
constexpr UINT kTrayFitTile = 2048;
constexpr UINT kTrayFitCenter = 2049;
constexpr UINT kTrayBackgroundModeMenu = 2050;
constexpr UINT kTrayBackgroundPicture = 2051;
constexpr UINT kTrayBackgroundSlideshow = 2052;
constexpr UINT kTraySlideshowShuffle = 2053;
constexpr UINT kTraySlideshowIntervalFirst = 2054;
constexpr UINT kTraySetGrid = 2010;
constexpr UINT kTraySetCarousel = 2011;
constexpr UINT kTraySetFullscreenGrid = 2038;
constexpr UINT kTrayTransitionNone = 2020;
constexpr UINT kTrayTransitionRandom = 2021;
constexpr UINT kTrayTransitionFade = 2022;
constexpr UINT kTrayTransitionIris = 2023;
constexpr UINT kTrayTransitionSlide = 2024;
constexpr UINT kTrayTransitionZoom = 2025;
constexpr UINT kTrayTransitionWipe = 2026;
constexpr UINT kTrayTransitionDissolve = 2027;
constexpr UINT kTrayTransitionBlurFade = 2028;
constexpr UINT kTrayTransitionSplitReveal = 2029;
constexpr UINT kTrayOpenSettings = 2030;
constexpr UINT kTraySetHoneycomb = 2031;
constexpr UINT kTraySetCarouselDeck = 2032;
constexpr UINT kTraySetCarouselFlow = 2033;
constexpr UINT kTraySetCarouselStrip = 2034;
constexpr UINT kTraySetCarouselFan = 2035;
constexpr UINT kTraySetCarouselSlant = 2036;
constexpr UINT kTraySetCarouselCards = 2037;
constexpr UINT kTrayTransitionWave = 2039;
constexpr UINT kTrayGalleryDensityFirst = 2060;
struct GalleryDensity {
    PCWSTR key;
    PCWSTR label;
    int columns;
    int rows;
};
constexpr GalleryDensity kGalleryDensities[] = {
    {L"4x3", L"4 × 3", 4, 3},
    {L"5x4", L"5 × 4", 5, 4},
    {L"7x5", L"7 × 5", 7, 5},
};
constexpr UINT kTrayDivider = 2099;
constexpr UINT kHotkeyId = 1;
constexpr UINT kNextWallpaperHotkeyId = 2;
constexpr UINT kPreviousWallpaperHotkeyId = 3;
constexpr UINT kRandomWallpaperHotkeyId = 4;
constexpr UINT kTrayIconId = 1;
// Keep this GUID unchanged between mod versions so Windows can retain the
// notification icon identity and its taskbar visibility preference.
const GUID kTrayIconGuid = {
    0x4d7b61e2, 0x7a93, 0x4f16,
    {0x9c, 0x51, 0x62, 0x2b, 0x8f, 0x34, 0xa1, 0xd7}};
constexpr UINT kGalleryClick = WM_APP + 16;
constexpr UINT kTrayXamlMenuClosed = WM_APP + 17;
constexpr UINT kDismissTrayXamlMenu = WM_APP + 18;
constexpr UINT_PTR kTrayFlyoutThemeTimer = 0xB74B;
constexpr int kNoGalleryTarget = -1;
constexpr int kGallerySearch = -2;
constexpr int kGalleryDismiss = -3;
int g_pressedGalleryTarget = kNoGalleryTarget;
std::array<bool, 5> g_galleryConsumedButtons{};
constexpr UINT kReloadSettings = WM_APP + 10;
constexpr UINT kWallpaperChangeDone = WM_APP + 11;
constexpr UINT kImageListReady = WM_APP + 12;
constexpr UINT kThumbnailPageReady = WM_APP + 13;
constexpr UINT kApplyTrayMenuCorners = WM_APP + 14;
constexpr UINT kRefreshTrayMenuChevron = WM_APP + 15;
constexpr UINT_PTR kTrayMenuSubclassId = 0xB747;
constexpr UINT_PTR kSearchFilterTimer = 0xB743;
constexpr UINT_PTR kTrayRetryTimer = 0xB744;
constexpr UINT_PTR kWallpaperSlideshowTimer = 0xB758;
constexpr UINT_PTR kGalleryBadgeTimer = 0xB759;
constexpr UINT_PTR kCarouselAnimationTimer = 0xB746;
constexpr UINT kCarouselAnimationTimerIntervalMs = 8;
constexpr UINT_PTR kPickerViewTransitionTimer = 0xB747;
constexpr UINT_PTR kCarouselThumbnailFadeTimer = 0xB748;
constexpr UINT_PTR kGridScrollAnimationTimer = 0xB749;
constexpr UINT_PTR kHoneycombFocusAnimationTimer = 0xB74A;
constexpr UINT_PTR kCarouselDiagFinalizeTimer = 0xB74B;
constexpr UINT kSearchFilterDelayMs = 160;
constexpr DWORD kCarouselThumbnailFadeDurationMs = 180;
constexpr UINT kFirstTileId = 4000;
constexpr UINT kCarouselViewId = 3005;
constexpr size_t kCompactPageSize = 12;
constexpr size_t kHoneycombSlotLimit = 27;
constexpr int kDenseGalleryColumns = 7;
constexpr int kDenseGalleryRows = 5;
// Fullscreen scrolling draws the next row as it enters the viewport.
constexpr size_t kMaxPageSize = kDenseGalleryColumns * (kDenseGalleryRows + 1);
constexpr size_t kThumbnailCachePages = 3;
constexpr size_t kMaxThumbnailWorkers = 3;
constexpr size_t kGridColumns = 4;
// Decode at a resolution suitable for the large Fullscreen Grid cards. The
// Compact interface still lays out its tiles at 128x76 and downscales these.
constexpr UINT kThumbnailWidth = 512;
constexpr UINT kThumbnailHeight = 304;
constexpr UINT kCompactThumbnailWidth = 128;
constexpr UINT kCompactThumbnailHeight = 76;
constexpr int kThumbnailCornerDiameter = kPickerSurfaceCornerDiameter;
constexpr int kCompactInterfaceBorderWidth = 2;
constexpr int kFullscreenInterfaceBorderWidth = 4;
constexpr int kBreadcrumbSearchButtonWidth = 30;
constexpr int kBreadcrumbSearchEditWidth = 150;
constexpr int kBreadcrumbSearchEditInset = 5;
constexpr int kBreadcrumbSearchEditHeight = 26;
constexpr int kFullscreenSearchEditTopInset = 12;
constexpr int kSearchEditNativeTextOffsetY = 3;
constexpr int kCompactSearchPromptOffsetY = 3;
constexpr BYTE kSmokedOutOpacity = 76;  // 30% black tint.

int SearchEditTopInset(int controlHeight) {
    return std::max(0, (controlHeight - kBreadcrumbSearchEditHeight) / 2) +
           kSearchEditNativeTextOffsetY;
}
constexpr int kSearchTextPadding = 7;
constexpr int kPickerEdgeMargin = 12;
constexpr PCWSTR kWindowClass = L"SimpleWallpaperSwitcherWindow";
constexpr PCWSTR kBackdropWindowClass = L"SimpleWallpaperSwitcherBackdrop";
constexpr PCWSTR kQuickEditOverlayClass = L"SimpleWallpaperSwitcherQuickEditOverlay";
constexpr PCWSTR kQuickEditShieldClass = L"SimpleWallpaperSwitcherQuickEditShield";
constexpr PCWSTR kQuickEditFrameClass = L"SimpleWallpaperSwitcherQuickEditFrame";
constexpr PCWSTR kQuickEditPositionNames[9] = {
    L"top-left", L"top-center", L"top-right",
    L"middle-left", L"center", L"middle-right",
    L"bottom-left", L"bottom-center", L"bottom-right"};

COLORREF g_background = RGB(48, 45, 71);
COLORREF g_surface = RGB(68, 64, 90);
COLORREF g_text = RGB(205, 214, 244);
COLORREF g_muted = RGB(166, 173, 200);
COLORREF g_accent = RGB(207, 161, 255);
std::wstring g_configuredTheme = L"system";
std::wstring g_configuredMaterial = L"solid";
std::wstring g_configuredControlMaterial = L"follow-interface";
COLORREF g_pickerTransparencyKey = RGB(1, 0, 1);
bool g_automaticTheme = false;
bool g_fullscreenGrid = false;
bool g_carouselInterface = false;
enum class CarouselStyle {
    CoverFlow,
    Deck,
    Flow,
    Strip,
    Fan,
    Slant,
    Cards,
};
CarouselStyle g_carouselStyle = CarouselStyle::CoverFlow;
CarouselStyle g_carouselStyleMorphFrom = CarouselStyle::CoverFlow;
ULONGLONG g_carouselStyleMorphStarted = 0;
constexpr ULONGLONG kCarouselStyleMorphDurationMs = 320;
bool g_hexagonGrid = false;
namespace {
int GetCarouselCanvasHeight(int monitorWidth, int monitorHeight, UINT dpi,
                            CarouselStyle style);
int MeasureCarouselCanvasHeight(int monitorWidth, int monitorHeight,
                                UINT dpi, CarouselStyle style);
}
bool g_floatingControlPanel = false;
bool g_showNavigationHelpers = true;
std::wstring g_floatingPanelStyle = L"full";
int g_fullscreenGridColumns = 4;
int g_galleryColumns = 4;
int g_galleryRows = 3;
HWND g_carouselView;
double g_carouselVisualPosition = 0.0;
double g_carouselTargetPosition = 0.0;
ULONGLONG g_carouselAnimationLastTick = 0;
bool g_carouselAnimationActive = false;
bool g_carouselStyleMorphActive = false;
constexpr size_t kCarouselGeometryWindowCount = 5;
using CarouselWindowRects = std::array<RECT, kCarouselGeometryWindowCount>;
std::array<HWND, kCarouselGeometryWindowCount> g_carouselGeometryWindows{};
// Style changes calculate destination child rectangles before starting the
// morph. Capture those destinations without briefly moving live windows.
bool g_captureCarouselLayoutOnly = false;
CarouselWindowRects g_carouselLayoutCapturedRects{};
CarouselWindowRects g_carouselGeometryStartRects{};
CarouselWindowRects g_carouselGeometryTargetRects{};
// Render both style layouts in the fixed picker-sized carousel surface.
bool g_carouselMorphCanvasRectsValid = false;
RECT g_carouselMorphCanvasFromRect{};
RECT g_carouselMorphCanvasTargetRect{};
RECT g_carouselLayoutRect{};
std::array<bool, kCarouselGeometryWindowCount> g_carouselGeometrySizeChanged{};
std::array<bool, kCarouselGeometryWindowCount> g_carouselGeometryRepaintPending{};
bool g_carouselGeometryAnimationActive = false;
ULONGLONG g_carouselGeometryAnimationStarted = 0;
constexpr ULONGLONG kCarouselGeometryAnimationDurationMs = 300;
// Diagnostic A/B: let DWM present animation updates asynchronously so we can
// isolate the cost and pacing effect of the explicit per-tick DwmFlush call.
constexpr bool kCarouselMotionDiagnosticsEnabled = true;

// Temporary telemetry for diagnosing carousel frame pacing. Per-tick samples
// are buffered in memory and logged after motion ends to avoid logging overhead
// in the animation loop.
struct CarouselMotionDiagnostics {
    bool active = false;
    LARGE_INTEGER frequency{};
    LARGE_INTEGER lastTimer{};
    LARGE_INTEGER lastDraw{};
    LARGE_INTEGER tickStart{};
    unsigned int timerTicks = 0;
    unsigned int selectionTicks = 0;
    unsigned int styleTicks = 0;
    unsigned int geometryTicks = 0;
    unsigned int timerGapsOver24Ms = 0;
    unsigned int timerGapsOver40Ms = 0;
    unsigned int drawGapsOver24Ms = 0;
    unsigned int drawGapsOver40Ms = 0;
    unsigned int carouselInvalidations = 0;
    unsigned int drawCount = 0;
    unsigned int geometryMoveCount = 0;
    unsigned int backdropPositionCount = 0;
    unsigned int layoutRepaintCount = 0;
    unsigned int layoutSynchronousCount = 0;
    unsigned int layoutDeferredCount = 0;
    unsigned int compositorSyncCount = 0;
    unsigned int treeInvalidations = 0;
    double timerGapTotalMs = 0;
    double timerGapMaxMs = 0;
    double timerWorkTotalMs = 0;
    double timerWorkMaxMs = 0;
    double drawGapTotalMs = 0;
    double drawGapMaxMs = 0;
    double drawWorkTotalMs = 0;
    double drawWorkMaxMs = 0;
    double geometryMoveTotalMs = 0;
    double geometryMoveMaxMs = 0;
    double backdropPositionTotalMs = 0;
    double backdropPositionMaxMs = 0;
    double layoutRepaintTotalMs = 0;
    double layoutRepaintMaxMs = 0;
    double compositorSyncTotalMs = 0;
    double compositorSyncMaxMs = 0;
    unsigned int geometryDamageCount = 0;
    double geometryDamageTotalMs = 0;
    double geometryDamageMaxMs = 0;
    unsigned int parentUpdateCount = 0;
    double parentUpdateTotalMs = 0;
    double parentUpdateMaxMs = 0;
    std::array<unsigned int, kCarouselGeometryWindowCount> childUpdateCount{};
    std::array<double, kCarouselGeometryWindowCount> childUpdateTotalMs{};
    std::array<double, kCarouselGeometryWindowCount> childUpdateMaxMs{};
    unsigned int bufferResizeCount = 0;
    double bufferResizeTotalMs = 0;
    double bufferResizeMaxMs = 0;
    unsigned int bufferBindCount = 0;
    double bufferBindTotalMs = 0;
    double bufferBindMaxMs = 0;
    struct BufferResizeEvent {
        LARGE_INTEGER timestamp{};
        int oldWidth = 0;
        int oldHeight = 0;
        int newWidth = 0;
        int newHeight = 0;
        double elapsedMs = 0;
        const wchar_t* caller = L"unknown";
    };
    std::array<BufferResizeEvent, 64> bufferResizeEvents{};
    size_t bufferResizeEventCount = 0;
    struct SlowBindEvent {
        LARGE_INTEGER timestamp{};
        unsigned int tick = 0;
        int width = 0;
        int height = 0;
        double elapsedMs = 0;
        const wchar_t* caller = L"unknown";
    };
    std::array<SlowBindEvent, 32> slowBindEvents{};
    size_t slowBindEventCount = 0;
};
CarouselMotionDiagnostics g_carouselMotionDiag{};

void BeginCarouselMotionDiagnostics() {
    if (!kCarouselMotionDiagnosticsEnabled ||
        g_carouselMotionDiag.active) return;
    g_carouselMotionDiag = {};
    g_carouselMotionDiag.active =
        QueryPerformanceFrequency(&g_carouselMotionDiag.frequency) != FALSE;
    if (g_carouselMotionDiag.active) {
        Wh_Log(L"[CarouselDiag][Start] carousel motion timer session started");
    }
}

double CarouselDiagElapsedMs(const LARGE_INTEGER& start,
                             const LARGE_INTEGER& end) {
    if (!g_carouselMotionDiag.frequency.QuadPart) return 0;
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 /
           (double)g_carouselMotionDiag.frequency.QuadPart;
}

void RecordCarouselMotionDraw(double workMs) {
    auto& diag = g_carouselMotionDiag;
    if (!diag.active) return;
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    if (diag.lastDraw.QuadPart) {
        const double gap = CarouselDiagElapsedMs(diag.lastDraw, now);
        diag.drawGapTotalMs += gap;
        diag.drawGapMaxMs = std::max(diag.drawGapMaxMs, gap);
        if (gap > 24.0) ++diag.drawGapsOver24Ms;
        if (gap > 40.0) ++diag.drawGapsOver40Ms;
    }
    diag.lastDraw = now;
    ++diag.drawCount;
    diag.drawWorkTotalMs += workMs;
    diag.drawWorkMaxMs = std::max(diag.drawWorkMaxMs, workMs);
}

struct CarouselMotionMeasure {
    unsigned int* count = nullptr;
    double* totalMs = nullptr;
    double* maxMs = nullptr;
    LARGE_INTEGER start{};
    CarouselMotionMeasure(unsigned int* countValue, double* totalValue,
                          double* maxValue)
        : count(countValue), totalMs(totalValue), maxMs(maxValue) {
        if (count) QueryPerformanceCounter(&start);
    }
    ~CarouselMotionMeasure() {
        if (!count) return;
        LARGE_INTEGER end{};
        QueryPerformanceCounter(&end);
        const double work = CarouselDiagElapsedMs(start, end);
        ++*count;
        *totalMs += work;
        *maxMs = std::max(*maxMs, work);
    }
};

void BeginCarouselMotionTick() {
    auto& diag = g_carouselMotionDiag;
    if (!diag.active) return;
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    if (diag.lastTimer.QuadPart) {
        const double gap = CarouselDiagElapsedMs(diag.lastTimer, now);
        diag.timerGapTotalMs += gap;
        diag.timerGapMaxMs = std::max(diag.timerGapMaxMs, gap);
        if (gap > 24.0) ++diag.timerGapsOver24Ms;
        if (gap > 40.0) ++diag.timerGapsOver40Ms;
    }
    const double gapMs = diag.lastTimer.QuadPart
        ? CarouselDiagElapsedMs(diag.lastTimer, now) : 0;
    diag.lastTimer = now;
    diag.tickStart = now;
    ++diag.timerTicks;
    if (g_carouselAnimationActive) ++diag.selectionTicks;
    if (g_carouselStyleMorphActive) ++diag.styleTicks;
    if (g_carouselGeometryAnimationActive) ++diag.geometryTicks;
}

void EndCarouselMotionTick() {
    auto& diag = g_carouselMotionDiag;
    if (!diag.active || !diag.tickStart.QuadPart) return;
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    const double work = CarouselDiagElapsedMs(diag.tickStart, now);
    diag.timerWorkTotalMs += work;
    diag.timerWorkMaxMs = std::max(diag.timerWorkMaxMs, work);
    diag.tickStart = {};
}

void FinishCarouselMotionDiagnostics() {
    auto& diag = g_carouselMotionDiag;
    if (!diag.active) return;
    const double timerGapAverage = diag.timerTicks > 1
        ? diag.timerGapTotalMs / (diag.timerTicks - 1) : 0;
    const double timerWorkAverage = diag.timerTicks
        ? diag.timerWorkTotalMs / diag.timerTicks : 0;
    const double drawGapAverage = diag.drawCount > 1
        ? diag.drawGapTotalMs / (diag.drawCount - 1) : 0;
    const double drawWorkAverage = diag.drawCount
        ? diag.drawWorkTotalMs / diag.drawCount : 0;
    const double geometryAverage = diag.geometryMoveCount
        ? diag.geometryMoveTotalMs / diag.geometryMoveCount : 0;
    const double backdropAverage = diag.backdropPositionCount
        ? diag.backdropPositionTotalMs / diag.backdropPositionCount : 0;
    const double repaintAverage = diag.layoutRepaintCount
        ? diag.layoutRepaintTotalMs / diag.layoutRepaintCount : 0;
    const double compositorSyncAverage = diag.compositorSyncCount
        ? diag.compositorSyncTotalMs / diag.compositorSyncCount : 0;
    Wh_Log(L"[CarouselDiag][Summary] ticks=%u(selection=%u style=%u geometry=%u) timerGapMs(avg=%.2f max=%.2f >24=%u >40=%u) timerWorkMs(avg=%.2f max=%.2f) cardPaints=%u cardGapMs(avg=%.2f max=%.2f >24=%u >40=%u) cardPaintMs(avg=%.2f max=%.2f) geometryMoves=%u geometryMs(avg=%.2f max=%.2f) damageCalls=%u damageMs(avg=%.2f max=%.2f) bufferResizes=%u resizeMs(total=%.2f max=%.2f) binds=%u bindMs(total=%.2f max=%.2f) backdropPositions=%u backdropMs(avg=%.2f max=%.2f) layoutRepaints=%u layoutMode(sync=%u deferred=%u) layoutMs(avg=%.2f max=%.2f) compositorSyncs=%u compositorWaitMs(avg=%.2f max=%.2f) viewInvalidations=%u treeInvalidations=%u",
           diag.timerTicks, diag.selectionTicks, diag.styleTicks,
           diag.geometryTicks, timerGapAverage, diag.timerGapMaxMs,
           diag.timerGapsOver24Ms, diag.timerGapsOver40Ms,
           timerWorkAverage, diag.timerWorkMaxMs, diag.drawCount,
           drawGapAverage, diag.drawGapMaxMs, diag.drawGapsOver24Ms,
           diag.drawGapsOver40Ms, drawWorkAverage, diag.drawWorkMaxMs,
           diag.geometryMoveCount, geometryAverage,
           diag.geometryMoveMaxMs, diag.geometryDamageCount,
           diag.geometryDamageCount ? diag.geometryDamageTotalMs / diag.geometryDamageCount : 0,
           diag.geometryDamageMaxMs, diag.bufferResizeCount,
           diag.bufferResizeTotalMs, diag.bufferResizeMaxMs,
           diag.bufferBindCount, diag.bufferBindTotalMs, diag.bufferBindMaxMs,
           diag.backdropPositionCount,
           backdropAverage, diag.backdropPositionMaxMs,
           diag.layoutRepaintCount, diag.layoutSynchronousCount,
           diag.layoutDeferredCount, repaintAverage,
           diag.layoutRepaintMaxMs, diag.compositorSyncCount,
           compositorSyncAverage, diag.compositorSyncMaxMs,
           diag.carouselInvalidations, diag.treeInvalidations);
    Wh_Log(L"[CarouselDiag][DamageSplit] parentUpdates=%u parentMs(avg=%.3f max=%.3f)",
           diag.parentUpdateCount,
           diag.parentUpdateCount ? diag.parentUpdateTotalMs / diag.parentUpdateCount : 0,
           diag.parentUpdateMaxMs);
    static const wchar_t* childNames[] = {
        L"carousel", L"control-panel", L"folder-label",
        L"search-edit", L"page-label"};
    for (size_t i = 1; i < kCarouselGeometryWindowCount; ++i) {
        Wh_Log(L"[CarouselDiag][ChildUpdate] child=%s count=%u ms(avg=%.3f max=%.3f)",
               childNames[i], diag.childUpdateCount[i],
               diag.childUpdateCount[i]
                   ? diag.childUpdateTotalMs[i] / diag.childUpdateCount[i] : 0,
               diag.childUpdateMaxMs[i]);
    }
    for (size_t i = 0; i < diag.slowBindEventCount; ++i) {
        const auto& event = diag.slowBindEvents[i];
        Wh_Log(L"[CarouselDiag][SlowBind] qpc=%lld tick=%u caller=%s size=%dx%d elapsedMs=%.3f",
               event.timestamp.QuadPart, event.tick, event.caller,
               event.width, event.height, event.elapsedMs);
    }
    for (size_t i = 0; i < diag.bufferResizeEventCount; ++i) {
        const auto& event = diag.bufferResizeEvents[i];
        Wh_Log(L"[CarouselDiag][BufferResize] qpc=%lld caller=%s old=%dx%d new=%dx%d elapsedMs=%.3f",
               event.timestamp.QuadPart, event.caller, event.oldWidth,
               event.oldHeight, event.newWidth, event.newHeight,
               event.elapsedMs);
    }
    diag.active = false;
}
bool g_suppressPickerLayoutRepaint = false;
bool g_floatingPanelEntranceActive = false;
int g_floatingPanelEntranceStartOffsetY = 0;
int g_floatingPanelEntranceCurrentOffsetY = 0;
ULONGLONG g_floatingPanelEntranceStarted = 0;
enum class PickerCanvasTransitionPhase { None, Exit, Enter };
PickerCanvasTransitionPhase g_pickerCanvasTransitionPhase =
    PickerCanvasTransitionPhase::None;
float g_pickerCanvasOpacity = 1.0f;
float g_pickerCanvasTransitionStartOpacity = 1.0f;
ULONGLONG g_pickerCanvasTransitionStarted = 0;
constexpr ULONGLONG kPickerCanvasTransitionHalfDurationMs = 120;
constexpr ULONGLONG kGridViewFadeInDurationMs = 180;
ULONGLONG g_pickerCanvasTransitionDurationMs = 160;
bool g_pickerSubviewEntranceActive = false;
ULONGLONG g_pickerSubviewEntranceStarted = 0;
ULONGLONG g_pickerSubviewEntranceDurationMs = 0;
std::wstring g_pendingPickerView;
std::wstring g_pendingPickerGridStyle;
std::wstring g_pendingPickerGridLayout;
std::wstring g_pendingPickerCarouselStyle;
bool g_pendingPickerRememberSubview = false;
size_t g_pageSize = kCompactPageSize;
std::wstring g_pickerPosition = L"center";
std::wstring g_carouselPosition = L"center";
HWND g_pickerBackdropWindow = nullptr;
HWND g_pickerInputShield = nullptr;
bool g_pickerBackdropConfigured = false;
HWND g_controlPanelBackdropWindow = nullptr;
bool g_controlPanelBackdropConfigured = false;
HWND g_statusPanelBackdropWindow = nullptr;
bool g_statusPanelBackdropConfigured = false;
HWND g_controlPanelShadowWindow = nullptr;
RECT g_controlPanelShadowBounds{};
UINT g_controlPanelShadowDpi = 0;
bool g_controlPanelShadowVisible = false;
HWND g_quickEditOverlay = nullptr;
HWND g_quickEditShield = nullptr;
HWND g_quickEditFrameWindow = nullptr;
struct QuickEditD2DSurface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previousBitmap = nullptr;
    BYTE* pixels = nullptr;
    int width = 0;
    int height = 0;
    winrt::com_ptr<ID2D1DCRenderTarget> target;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
};
QuickEditD2DSurface g_quickEditOverlaySurface;
QuickEditD2DSurface g_quickEditFrameSurface;
bool g_quickEditActive = false;
bool g_quickEditDragging = false;
bool g_quickEditCommitPendingClose = false;
bool g_quickEditPanelAboveCarousel = false;
int g_quickEditTarget = -1;
POINT g_quickEditDragOrigin{};
POINT g_quickEditLastCursor{};
ULONGLONG g_quickEditLastCarouselMove{};
RECT g_quickEditPickerOrigin{};
RECT g_quickEditEntryPickerRect{};
RECT g_quickEditMonitorRect{};
RECT g_quickEditWorkRect{};
HMONITOR g_quickEditMonitor = nullptr;
std::wstring g_quickEditEntryPickerPosition;
std::wstring g_quickEditEntryCarouselPosition;
RECT g_quickEditAnchorRects[9]{};
POINT g_quickEditCarouselTargetCenters[3]{};
RECT g_quickEditCarouselPlaceholderRects[3]{};
int g_quickEditPickerWidth = 560;
int g_quickEditPickerHeight = kCompactPickerHeight;
int g_quickEditPickerCornerDiameter = kPickerSurfaceCornerDiameter;

HWND g_hostWindow;
bool g_trayXamlReady = false;
winrt::Windows::UI::Xaml::Hosting::WindowsXamlManager g_trayXamlManager{nullptr};
winrt::Windows::UI::Xaml::Hosting::DesktopWindowXamlSource g_trayXamlSource{nullptr};
winrt::Windows::UI::Xaml::FrameworkElement g_trayXamlAnchor{nullptr};
winrt::Windows::UI::Xaml::Controls::MenuFlyout g_trayXamlFlyout{nullptr};
std::vector<const void*> g_trayThemedPopupIdentities;
HHOOK g_trayXamlMouseHook = nullptr;
HWND g_pickerWindow;
HWND g_tiles[kMaxPageSize];
HWND g_folderLabel;
HWND g_pageLabel;
HWND g_searchEdit;
HWND g_controlPanel;
HWND g_previousForegroundWindow;
struct BreadcrumbSegment {
    std::wstring label;
    std::wstring folderPath;
    bool isFolder;
};
struct BreadcrumbHitTarget {
    RECT labelRect;
    RECT menuRect;
    RECT hoverRect;
    size_t segmentIndex;
    bool hasMenu;
};
std::vector<BreadcrumbSegment> g_breadcrumbSegments;
std::vector<BreadcrumbHitTarget> g_breadcrumbHitTargets;
int g_openBreadcrumbMenuSegment = -1;
int g_hoverBreadcrumbSegment = -1;
int g_animatedBreadcrumbMenuSegment = -1;
float g_breadcrumbChevronAngle = 0.0f;
float g_breadcrumbChevronTargetAngle = 0.0f;
constexpr UINT_PTR kBreadcrumbMenuDismissTimer = 0xB741;
constexpr UINT_PTR kBreadcrumbChevronAnimationTimer = 0xB742;
bool g_breadcrumbMenuDismissActive = false;
bool g_breadcrumbMenuCursorEntered = false;
POINT g_breadcrumbMenuDismissAnchor{};
HHOOK g_breadcrumbMenuMouseHook = nullptr;
HHOOK g_pickerMouseHook = nullptr;
ULONGLONG g_breadcrumbMenuOutsideSince = 0;
int g_suppressedBreadcrumbClickSegment = -1;
ULONGLONG g_suppressBreadcrumbClickUntil = 0;
bool g_pickerCloseAfterBreadcrumbMenu = false;
HANDLE g_uiThread;
DWORD g_uiThreadId;
HANDLE g_readyEvent;
struct HotkeyBinding {
    UINT modifiers = 0;
    UINT key = 0;
};
UINT g_hotkeyModifiers = MOD_CONTROL | MOD_ALT;
UINT g_hotkeyKey = 'W';
HotkeyBinding g_nextWallpaperHotkey;
HotkeyBinding g_previousWallpaperHotkey;
HotkeyBinding g_randomWallpaperHotkey;
HotkeyBinding g_pickerQuickEditHotkey;
HotkeyBinding g_pickerViewHotkey;
HotkeyBinding g_pickerCategoryHotkey;
HotkeyBinding g_wallpaperTransitionHotkey;
HotkeyBinding g_chooseFolderHotkey;
HotkeyBinding g_openFolderHotkey;
std::wstring g_folder;
std::wstring g_lastSelectedPath;
std::vector<std::wstring> g_images;
std::vector<size_t> g_visibleImageIndices;
std::wstring g_searchQuery;
std::wstring g_pendingSearchQuery;
RECT g_breadcrumbSearchButtonRect{};
bool g_searchExpanded = false;
bool g_searchButtonHovered = false;
bool g_searchButtonClickHandled = false;
bool g_folderUnavailable;
bool g_imageScanInProgress;
std::atomic<std::uint64_t> g_folderGeneration{0};
struct CachedThumbnailPage {
    size_t page;
    std::vector<HBITMAP> bitmaps;
    struct ImageMetadata {
        UINT width = 0;
        UINT height = 0;
        ULONGLONG fileSize = 0;
    };
    std::vector<ImageMetadata> metadata;
    std::vector<winrt::com_ptr<ID2D1Bitmap>> d2dBitmaps;
    std::vector<ULONGLONG> carouselFadeStartedAt;
};
struct PendingThumbnailPage {
    std::uint64_t generation;
    size_t page;
};
std::vector<CachedThumbnailPage> g_thumbnailCache;
std::vector<PendingThumbnailPage> g_pendingThumbnailPages;
std::vector<HANDLE> g_backgroundThreads;
ULONGLONG g_carouselThumbnailFadeDeadline = 0;
bool g_carouselThumbnailFadeTimerActive = false;
SRWLOCK g_backgroundPostLock = SRWLOCK_INIT;
size_t g_page;
size_t g_viewAnchor;
// Grid pages are retained only as thumbnail-cache chunks. The visible Grid
// window is addressed by an item offset so browsing does not stop at chunk
// boundaries.
size_t g_gridScrollOffset;
int g_gridScrollDirection = 1;
double g_gridScrollPosition;
double g_gridScrollTarget;
ULONGLONG g_gridScrollLastTick;
std::vector<float> g_honeycombFocus;
ULONGLONG g_honeycombFocusLastTick;
bool g_honeycombDragActive;
bool g_honeycombDragMoved;
POINT g_honeycombDragStart{};
double g_honeycombDragStartTarget;
int g_hoveredGridImage = -1;
int g_hoveredCarouselImage = -1;
int g_currentImage = -1;
int g_selectedImage = -1;
HBRUSH g_backgroundBrush;
HBRUSH g_searchBrush;
HBRUSH g_controlPanelBrush;
HMENU g_trayRootMenu;
HWND g_trayMenuOwner;
UINT g_trayMenuHighlightedItem;
void HidePickerBackdrop();
void HideControlPanelShadow();
void HidePickerWindow(HWND hwnd);
void PositionPickerWindow(HMONITOR monitor);
void PositionPickerBackdrop();
void PositionControlPanelShadow();
void RepaintPickerLayout(HWND hwnd, bool synchronous = true);
void StartFloatingPanelEntrance();
void UpdateFloatingPanelEntrance(ULONGLONG now);
bool GetCarouselLayoutScreenRect(RECT* rect) {
    if (!g_carouselView) return false;
    if (!g_carouselInterface || IsRectEmpty(&g_carouselLayoutRect)) {
        return GetWindowRect(g_carouselView, rect) != FALSE;
    }
    *rect = g_carouselLayoutRect;
    MapWindowPoints(g_pickerWindow, HWND_DESKTOP,
                    reinterpret_cast<POINT*>(rect), 2);
    return true;
}

bool CaptureCarouselWindowRects(CarouselWindowRects* rects);
void ApplyCarouselWindowRects(const CarouselWindowRects& rects,
                              bool noRedraw = false);
void StartCarouselGeometryAnimation(const CarouselWindowRects& start,
                                    const CarouselWindowRects& target);
void ApplyPickerMaterial(HWND hwnd);
void RefreshPickerAppearance(HWND hwnd);
bool UsesTransparentFullscreenGallery();
bool UsesFloatingPanelBackdrop();
bool HasFloatingControlPanel();
bool IsSearchOnlyFloatingPanel();
std::wstring EffectiveInterfaceMaterial();
std::wstring EffectiveControlMaterial();
bool IsBackdropMaterial(const std::wstring& material);
bool DrawCarouselView(const DRAWITEMSTRUCT* item);
void MoveCarouselSelection(int delta);
void SelectCarouselImage(int image);
int HitTestCarousel(POINT point);
void ResetCarouselPosition();
void RefreshTrayIcon();
void LayoutPickerChildren(HWND hwnd);
void SetPickerCanvasLayered(bool enabled);
void SetGridTileShape(HWND tile, bool hexagon);
void PositionGridCanvasFromTiles();
bool UsesHoneycombCanvas();
bool UsesGridCanvas();
bool GridCanvasTileRect(size_t slot, RECT* tile);
int HitTestHoneycombGrid(POINT point);
void SetPickerRoundRegion(HWND window, bool rounded, int diameter);
HFONT g_pickerFont;
HFONT g_loadingFont;
HFONT g_breadcrumbIconFont;
ULONG_PTR g_gdiplusToken;
winrt::com_ptr<ID2D1Factory> g_pickerD2DFactory;
winrt::com_ptr<ID2D1DCRenderTarget> g_pickerD2DTarget;
winrt::com_ptr<ID2D1SolidColorBrush> g_pickerD2DBrush;
winrt::com_ptr<ID2D1Layer> g_pickerD2DLayer;
winrt::com_ptr<ID2D1Layer> g_pickerD2DTransitionLayer;
winrt::com_ptr<ID2D1Layer> g_pickerD2DEntranceLayer;
winrt::com_ptr<IDWriteFactory> g_pickerDWriteFactory;
winrt::com_ptr<IDWriteTextFormat> g_pickerInfoTitleFormat;
winrt::com_ptr<IDWriteTextFormat> g_pickerInfoResolutionFormat;
winrt::com_ptr<IDWriteTextFormat> g_pickerInfoDetailFormat;
UINT g_pickerInfoDpi;
winrt::com_ptr<IDWriteTextFormat> g_pickerControlTextFormat;
winrt::com_ptr<IDWriteTextFormat> g_pickerControlIconFormat;
winrt::com_ptr<IDWriteInlineObject> g_pickerControlEllipsis;
UINT g_pickerControlTextDpi;
HDC g_pickerLayerDc;
HBITMAP g_pickerLayerBitmap;
HGDIOBJ g_pickerLayerOldBitmap;
SIZE g_pickerLayerSize{};
winrt::com_ptr<IWICImagingFactory> g_carouselWicFactory;
bool g_carouselComInitialized = false;
HICON g_trayIcon;
HANDLE g_wallpaperThread;
bool g_transitionActive;
int g_transitionMode = 8;  // Random
int g_lastRandomTransition = -1;
int g_trayTransitionOverride = -2;
std::wstring g_trayPickerViewOverride;
std::wstring g_trayGridStyleOverride;
std::wstring g_trayGridLayoutOverride;
std::wstring g_trayGalleryDensityOverride;
UINT g_pendingTrayGalleryCommand = 0;
std::wstring g_trayCarouselStyleOverride;
bool g_pickerCycleStateInitialized = false;
std::wstring g_lastGridCycleStyle = L"grid";
std::wstring g_lastGridCycleLayout = L"compact";
std::wstring g_lastCarouselCycleStyle = L"cover-flow";
std::wstring g_transitionPath;
std::atomic<bool> g_shuttingDown{false};

enum class WallpaperTransition {
    Fade, Iris, Slide, Zoom, Wipe, Dissolve, BlurFade, SplitReveal,
    None, Wave, IrisClose
};

enum class WallpaperTarget {
    MonitorUnderCursor,
    AllMonitors,
    Span,
};

enum class WallpaperFit {
    Fill,
    Fit,
    Stretch,
    Tile,
    Center,
};

WallpaperTarget g_wallpaperTarget = WallpaperTarget::MonitorUnderCursor;
WallpaperFit g_wallpaperFit = WallpaperFit::Fill;
int g_trayWallpaperTargetOverride = -1;
int g_trayWallpaperFitOverride = -1;
struct SlideshowInterval {
    PCWSTR key;
    PCWSTR label;
    UINT minutes;
};
constexpr SlideshowInterval kSlideshowIntervals[] = {
    {L"1m", L"1 minute", 1},
    {L"10m", L"10 minutes", 10},
    {L"30m", L"30 minutes", 30},
    {L"1h", L"1 hour", 60},
    {L"6h", L"6 hours", 360},
    {L"1d", L"1 day", 1440},
};
bool g_slideshowEnabled = false;
bool g_slideshowShuffle = false;
UINT g_slideshowInterval = 2;
int g_trayBackgroundModeOverride = -1;
int g_traySlideshowShuffleOverride = -1;
int g_traySlideshowIntervalOverride = -1;
ULONGLONG g_slideshowDeadline = 0;

struct WallpaperTargetRequest {
    int imageIndex = -1;
    std::wstring path;
    POINT origin{};
    WallpaperTransition transition = WallpaperTransition::Fade;
    int wipeDirection = 0;
    std::uint32_t dissolveSeed = 0;
    int splitRevealDirection = 0;
    std::uint64_t generation = 0;
    WallpaperTarget target = WallpaperTarget::MonitorUnderCursor;
    WallpaperFit fit = WallpaperFit::Fill;
    RECT monitor{};
};
SRWLOCK g_wallpaperRequestLock = SRWLOCK_INIT;
WallpaperTargetRequest g_latestWallpaperRequest;
RECT g_transitionMonitor{};
bool g_transitionCurrentSuperseded = false;
NOTIFYICONDATA g_notifyIcon{};
UINT g_taskbarCreatedMessage;
std::wstring g_userStorageSuffix;

struct ImageScanJob {
    HWND notifyWindow;
    std::wstring folder;
    std::uint64_t generation;
};

struct ImageScanResult {
    std::uint64_t generation;
    bool folderUnavailable;
    std::vector<std::wstring> images;
};

struct ThumbnailPageJob {
    HWND notifyWindow;
    std::uint64_t generation;
    size_t page;
    std::vector<std::wstring> paths;
};

struct ThumbnailPageResult {
    std::uint64_t generation;
    size_t page;
    std::vector<HBITMAP> bitmaps;
    std::vector<CachedThumbnailPage::ImageMetadata> metadata;
};

void StartImageScan();
void PersistFolder();
bool PickFolder(HWND owner, std::wstring* result);
void RefreshList();
void ShowPicker();
void ClearThumbnailCache();
void SetViewAnchor(size_t image);
void ApplyImageIndex(int image);
bool HandlePickerKey(UINT key);
bool HandlePickerUiHotkey(UINT key);
void ScrollCollectionByWheel(double wheelSteps);
void SetGridScrollTarget(double target, int direction);
void EnsureHoneycombFocusAnimation();
size_t DisplayPositionForImageIndex(size_t image);
size_t GridImageIndexForSlot(size_t slot);
size_t GridVisibleSlotForImageIndex(size_t image);
size_t GridCachePageForSlot(size_t slot);
size_t GridCacheSlotForSlot(size_t slot);
size_t GridScrollStep();
bool EnsureGridImageVisible(size_t image);
void UpdateGridHover(int image);
int HitTestGridCanvas(POINT pickerPoint);
int HitTestGridCanvasAtCursor();
int HoneycombPitchXForArea(const RECT& area);
void StepRandomImage();
void UpdatePickerMouseHook();
void RemovePickerMouseHook();
size_t DisplayImageCount();
void RebuildSearchResults(bool invalidateThumbnailGeneration = true,
                          bool selectFirstResult = false);
void SetSearchExpanded(bool expanded, WCHAR initialCharacter = L'\0');
void UpdateSearchFromEdit();
void ApplyPendingSearch();
void FocusSelectedResult();
bool HandleSearchShortcut(WPARAM key);
void TogglePickerQuickEdit();
void SetTrayPickerPresentation(const std::wstring& selectedView,
                               const std::wstring& gridStyle,
                               const std::wstring& gridLayout,
                               const std::wstring& carouselStyle,
                               bool rememberCurrentSubview = true);
void BeginPickerCanvasTransition(const std::wstring& selectedView,
                                 const std::wstring& gridStyle,
                                 const std::wstring& gridLayout,
                                 const std::wstring& carouselStyle,
                                 bool rememberCurrentSubview = false);
void RestoreQuickEditStartingLayout();
RECT CalculatePickerRect(HMONITOR monitor, PCWSTR position);
void PositionQuickEditFrame();
LRESULT CALLBACK SearchEditSubclassProc(HWND hwnd, UINT message,
                                        WPARAM wParam, LPARAM lParam,
                                        UINT_PTR subclassId,
                                        DWORD_PTR referenceData);

// Settings, themes, and keyboard shortcuts

std::wstring ReadStringSetting(PCWSTR name, size_t capacity = 2048) {
    if (!name || !*name) {
        return {};
    }
    std::wstring value(capacity, L'\0');
    if (!Wh_GetStringValue(name, value.data(), (DWORD)value.size())) {
        return {};
    }
    value.resize(wcsnlen(value.c_str(), value.size()));
    return value;
}

std::wstring GetCurrentUserStorageSuffix() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        Wh_Log(L"OpenProcessToken failed while building per-user storage keys");
        return {};
    }

    DWORD tokenUserSize = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &tokenUserSize);
    if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || !tokenUserSize) {
        CloseHandle(token);
        Wh_Log(L"GetTokenInformation size query failed for the current user");
        return {};
    }

    std::vector<BYTE> tokenUserBuffer(tokenUserSize);
    if (!GetTokenInformation(token, TokenUser, tokenUserBuffer.data(),
                             tokenUserSize, &tokenUserSize)) {
        CloseHandle(token);
        Wh_Log(L"GetTokenInformation failed for the current user");
        return {};
    }
    CloseHandle(token);

    const TOKEN_USER* tokenUser =
        reinterpret_cast<const TOKEN_USER*>(tokenUserBuffer.data());
    LPWSTR sidString = nullptr;
    if (!ConvertSidToStringSidW(tokenUser->User.Sid, &sidString)) {
        Wh_Log(L"ConvertSidToStringSidW failed for the current user");
        return {};
    }

    std::wstring suffix(sidString);
    LocalFree(sidString);
    return suffix;
}

std::wstring UserStorageName(PCWSTR name) {
    if (!name || !*name || g_userStorageSuffix.empty()) {
        return {};
    }
    return std::wstring(name) + L"_" + g_userStorageSuffix;
}

std::wstring ReadConfiguredStringSetting(PCWSTR name) {
    PCWSTR setting = Wh_GetStringSetting(name);
    if (!setting) {
        return {};
    }

    std::wstring value(setting);
    Wh_FreeStringSetting(setting);
    return value;
}

std::wstring ReadConfiguredStringSetting(PCWSTR name,
                                         PCWSTR legacyName) {
    PCWSTR setting = Wh_GetStringSetting(name);
    if (setting) {
        std::wstring value(setting);
        Wh_FreeStringSetting(setting);
        return value;
    }
    return ReadConfiguredStringSetting(legacyName);
}

struct ThemeColors {
    unsigned background;
    unsigned surface;
    unsigned accent;
    unsigned secondary;
    unsigned text;
    unsigned muted;
};

COLORREF ThemeHexToColor(unsigned hex) {
    return RGB((hex >> 16) & 0xff, (hex >> 8) & 0xff, hex & 0xff);
}

unsigned ColorToThemeHex(COLORREF color) {
    return (static_cast<unsigned>(GetRValue(color)) << 16) |
           (static_cast<unsigned>(GetGValue(color)) << 8) |
           static_cast<unsigned>(GetBValue(color));
}

COLORREF MixThemeColors(COLORREF first, COLORREF second,
                        unsigned secondPercent) {
    const unsigned firstPercent = 100 - secondPercent;
    return RGB((GetRValue(first) * firstPercent +
                GetRValue(second) * secondPercent + 50) / 100,
               (GetGValue(first) * firstPercent +
                GetGValue(second) * secondPercent + 50) / 100,
               (GetBValue(first) * firstPercent +
                GetBValue(second) * secondPercent + 50) / 100);
}

COLORREF QuickEditActiveFillColor() {
    return MixThemeColors(g_background, g_accent, 42);
}

bool IsWindowsLightMode() {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    DWORD value = 0;
    DWORD valueSize = sizeof(value);
    const LONG result = RegQueryValueExW(
        key, L"AppsUseLightTheme", nullptr, nullptr,
        reinterpret_cast<BYTE*>(&value), &valueSize);
    RegCloseKey(key);
    return result == ERROR_SUCCESS && value != 0;
}

std::wstring GetEffectivePickerTheme() {
    std::wstring theme = g_configuredTheme.empty()
                             ? L"system"
                             : g_configuredTheme;
    if (!g_automaticTheme) {
        return theme;
    }
    const bool light = IsWindowsLightMode();
    if (theme == L"monochrome")
        return light ? L"monochrome-light" : L"monochrome";
    if (theme == L"catppuccin" || theme == L"catppuccin-latte")
        return light ? L"catppuccin-latte" : L"catppuccin";
    if (theme == L"emberveil" || theme == L"emberveil-daybreak")
        return light ? L"emberveil-daybreak" : L"emberveil";
    if (theme == L"dracula" || theme == L"dracula-light")
        return light ? L"dracula-light" : L"dracula";
    if (theme == L"nord" || theme == L"nord-light")
        return light ? L"nord-light" : L"nord";
    if (theme == L"gruvbox" || theme == L"gruvbox-light")
        return light ? L"gruvbox-light" : L"gruvbox";
    if (theme == L"tokyo-night" || theme == L"tokyo-night-day")
        return light ? L"tokyo-night-day" : L"tokyo-night";
    if (theme == L"solarized-dark" || theme == L"solarized-light")
        return light ? L"solarized-light" : L"solarized-dark";
    return theme;
}

ThemeColors GetPickerThemeColors(const std::wstring& theme) {
    if (theme == L"system") {
        const bool light = IsWindowsLightMode();
        const COLORREF accent = GetSysColor(COLOR_HIGHLIGHT);
        return {light ? 0xf3f3f3u : 0x1f1f1fu,
                light ? 0xf9f9f9u : 0x252525u,
                ColorToThemeHex(accent), ColorToThemeHex(accent),
                light ? 0x202020u : 0xf4f4f4u,
                light ? 0x666666u : 0xb8b8b8u};
    }
    if (theme == L"monochrome-light")
        return {0xf2f2f2, 0xf2f2f2, 0x404040, 0x666666, 0x202020, 0x666666};
    if (theme == L"monochrome")
        return {0x202020, 0x202020, 0xd0d0d0, 0xb8b8b8, 0xf4f4f4, 0xb8b8b8};
    if (theme == L"catppuccin")
        return {0x211e32, 0x302d47, 0xcfa1ff, 0x89dceb, 0xcdd6f4, 0xa6adc8};
    if (theme == L"catppuccin-latte")
        return {0xeff1f5, 0xe6e9ef, 0x8839ef, 0x179299, 0x4c4f69, 0x6c6f85};
    if (theme == L"emberveil")
        return {0x171b20, 0x171b20, 0xffbc5e, 0xd9a441, 0xf5e6c8, 0xb8a98a};
    if (theme == L"emberveil-midnight")
        return {0x0a0c0e, 0x0a0c0e, 0xffbc5e, 0xb8a98a, 0xf5e6c8, 0xb8a98a};
    if (theme == L"emberveil-daybreak")
        return {0xfff2d8, 0xfff2d8, 0xb87924, 0x8a642d, 0x1a1f26, 0x8a642d};
    if (theme == L"emerald")
        return {0x102b27, 0x102b27, 0xd4af70, 0xb6c9bd, 0xf3e8cf, 0xb6c9bd};
    if (theme == L"dracula-light")
        return {0xf8f7fc, 0xeae7f2, 0x7545b5, 0xb72f79, 0x292537, 0x655d77};
    if (theme == L"nord-light")
        return {0xeceff4, 0xe5e9f0, 0x3b668b, 0x5e81ac, 0x2e3440, 0x4c566a};
    if (theme == L"gruvbox-light")
        return {0xfbf1c7, 0xebdbb2, 0x9d0006, 0xb57614, 0x3c3836, 0x665c54};
    if (theme == L"tokyo-night-day")
        return {0xe1e2e7, 0xd5d6db, 0x2959aa, 0x7847bd, 0x343b58, 0x61709a};
    if (theme == L"dracula")
        return {0x282a36, 0x44475a, 0xbd93f9, 0xff79c6, 0xf8f8f2, 0xbfbfd0};
    if (theme == L"nord")
        return {0x2e3440, 0x4c566a, 0x88c0d0, 0xa3be8c, 0xeceff4, 0xd8dee9};
    if (theme == L"gruvbox")
        return {0x282828, 0x504945, 0xfabd2f, 0xfe8019, 0xebdbb2, 0xa89984};
    if (theme == L"tokyo-night")
        return {0x1a1b26, 0x414868, 0x7aa2f7, 0xbb9af7, 0xc0caf5, 0xa9b1d6};
    if (theme == L"solarized-light")
        return {0xfdf6e3, 0xeee8d5, 0x268bd2, 0x859900, 0x657b83, 0x586e75};
    if (theme == L"solarized-dark")
        return {0x002b36, 0x073642, 0x268bd2, 0x859900, 0x839496, 0x586e75};
    if (theme == L"rose-pine")
        return {0x191724, 0x403b50, 0xeb6f92, 0xf6c177, 0xe0def4, 0x908caa};
    if (theme == L"everforest")
        return {0x2d353b, 0x475258, 0xa7c080, 0xdbbc7f, 0xd3c6aa, 0x9da9a0};
    if (theme == L"synthwave-84")
        return {0x0e0b1f, 0x1a1038, 0xff2d9c, 0x00e5ff, 0xf8f8ff, 0xb9a6ff};
    if (theme == L"flexoki")
        return {0xfffcf0, 0xdad8ce, 0x205ea6, 0xbc5215, 0x100f0f, 0x6f6e69};
    if (theme == L"kanagawa")
        return {0x1f1f28, 0x54546d, 0x98bb6c, 0xe6c384, 0xdcd7ba, 0xc8c093};
    if (theme == L"ayu")
        return {0x0b0f14, 0x39424c, 0xffb454, 0x59c2ff, 0xe6e1cf, 0xa6a39b};
    return {0x282c34, 0x4b5263, 0x61afef, 0x98c379, 0xabb2bf, 0x9da5b4};
}

void ApplyPickerThemeColors() {
    const ThemeColors colors = GetPickerThemeColors(GetEffectivePickerTheme());
    g_background = ThemeHexToColor(colors.surface);
    g_surface = MixThemeColors(g_background, ThemeHexToColor(colors.text), 12);
    g_accent = ThemeHexToColor(colors.accent);
    g_text = ThemeHexToColor(colors.text);
    g_muted = ThemeHexToColor(colors.muted);
    const std::wstring interfaceMaterial = EffectiveInterfaceMaterial();
    const std::wstring controlMaterial = EffectiveControlMaterial();
}

bool ParseHotkeyKey(const std::wstring& token, UINT* key) {
    if (token.empty() || !key) {
        return false;
    }

    if (token.size() == 1) {
        const wchar_t character = token[0];
        if ((character >= L'a' && character <= L'z') ||
            (character >= L'A' && character <= L'Z')) {
            *key = (UINT)(character >= L'a' ? character - (L'a' - L'A')
                                           : character);
            return true;
        }
        if (character >= L'0' && character <= L'9') {
            *key = (UINT)character;
            return true;
        }
    }

    struct NamedKey {
        PCWSTR name;
        UINT value;
    };
    static const NamedKey namedKeys[] = {
        {L"space", VK_SPACE},       {L"tab", VK_TAB},
        {L"enter", VK_RETURN},      {L"return", VK_RETURN},
        {L"escape", VK_ESCAPE},     {L"esc", VK_ESCAPE},
        {L"backspace", VK_BACK},    {L"delete", VK_DELETE},
        {L"del", VK_DELETE},        {L"insert", VK_INSERT},
        {L"home", VK_HOME},         {L"end", VK_END},
        {L"pageup", VK_PRIOR},      {L"pagedown", VK_NEXT},
        {L"left", VK_LEFT},         {L"right", VK_RIGHT},
        {L"up", VK_UP},             {L"down", VK_DOWN},
    };
    for (const NamedKey& namedKey : namedKeys) {
        if (_wcsicmp(token.c_str(), namedKey.name) == 0) {
            *key = namedKey.value;
            return true;
        }
    }

    if (token.size() >= 2 && (token[0] == L'f' || token[0] == L'F')) {
        wchar_t* parsedEnd = nullptr;
        const unsigned long functionNumber =
            std::wcstoul(token.c_str() + 1, &parsedEnd, 10);
        if (parsedEnd != token.c_str() + 1 && parsedEnd &&
            *parsedEnd == L'\0' && functionNumber >= 1UL &&
            functionNumber <= 24UL) {
            *key = VK_F1 + (UINT)functionNumber - 1;
            return true;
        }
    }

    return false;
}

bool ParseHotkeyChord(const std::wstring& value, HotkeyBinding* binding) {
    if (!binding) return false;
    *binding = {};
    if (value.empty()) return true;

    bool keySeen = false;
    size_t start = 0;
    while (start < value.size()) {
        const size_t separator = value.find(L'+', start);
        const size_t end = separator == std::wstring::npos
                               ? value.size() : separator;
        const std::wstring token = value.substr(start, end - start);
        if (_wcsicmp(token.c_str(), L"ctrl") == 0 && !keySeen) {
            binding->modifiers |= MOD_CONTROL;
        } else if (_wcsicmp(token.c_str(), L"alt") == 0 && !keySeen) {
            binding->modifiers |= MOD_ALT;
        } else if (_wcsicmp(token.c_str(), L"shift") == 0 && !keySeen) {
            binding->modifiers |= MOD_SHIFT;
        } else if (_wcsicmp(token.c_str(), L"win") == 0 && !keySeen) {
            binding->modifiers |= MOD_WIN;
        } else {
            if (keySeen || !ParseHotkeyKey(token, &binding->key)) {
                *binding = {};
                return false;
            }
            keySeen = true;
        }
        if (separator == std::wstring::npos) break;
        start = separator + 1;
    }

    if (!keySeen) {
        *binding = {};
        return false;
    }
    return true;
}

HotkeyBinding ReadHotkeySetting(PCWSTR settingName, PCWSTR legacySettingName,
                                PCWSTR defaultValue, PCWSTR label) {
    PCWSTR setting = Wh_GetStringSetting(settingName);
    if (!setting && legacySettingName) {
        setting = Wh_GetStringSetting(legacySettingName);
    }
    const std::wstring value = setting ? setting : defaultValue;
    if (setting) Wh_FreeStringSetting(setting);
    HotkeyBinding binding{};
    if (!ParseHotkeyChord(value, &binding)) {
        Wh_Log(L"Invalid %ls hotkey setting '%ls'; disabling it",
               label, value.c_str());
    }
    return binding;
}

void LoadHotkeySetting() {
    PCWSTR setting = Wh_GetStringSetting(L"General.OpenHotkey");
    if (!setting) {
        setting = Wh_GetStringSetting(L"toggleHotkey");
    }
    const std::wstring value = setting ? setting : L"ctrl+alt+w";
    if (setting) {
        Wh_FreeStringSetting(setting);
    }

    HotkeyBinding openHotkey{};
    if (!ParseHotkeyChord(value, &openHotkey)) {
        Wh_Log(L"Invalid toggleHotkey setting; using Ctrl+Alt+W");
        openHotkey = {MOD_CONTROL | MOD_ALT, 'W'};
    }

    g_hotkeyModifiers = openHotkey.modifiers;
    g_hotkeyKey = openHotkey.key;
    g_nextWallpaperHotkey = ReadHotkeySetting(
        L"Hotkeys.NextWallpaperHotkey", L"General.NextWallpaperHotkey",
        L"ctrl+alt+n", L"Next wallpaper");
    g_previousWallpaperHotkey = ReadHotkeySetting(
        L"Hotkeys.PreviousWallpaperHotkey", L"General.PreviousWallpaperHotkey",
        L"ctrl+alt+p", L"Previous wallpaper");
    g_randomWallpaperHotkey = ReadHotkeySetting(
        L"Hotkeys.RandomWallpaperHotkey", L"General.RandomWallpaperHotkey",
        L"ctrl+alt+r", L"Random wallpaper");
    g_pickerQuickEditHotkey = ReadHotkeySetting(
        L"Hotkeys.QuickEdit", L"PickerHotkeys.QuickEdit",
        L"ctrl+shift+e", L"Quick Edit");
    g_pickerViewHotkey = ReadHotkeySetting(
        L"Hotkeys.View", L"PickerHotkeys.View",
        L"ctrl+shift+v", L"Picker view");
    g_pickerCategoryHotkey = ReadHotkeySetting(
        L"Hotkeys.Category", L"PickerHotkeys.Category",
        L"ctrl+shift+alt+v", L"Picker category");
    g_wallpaperTransitionHotkey = ReadHotkeySetting(
        L"Hotkeys.WallpaperTransition", L"PickerHotkeys.WallpaperTransition",
        L"ctrl+shift+t", L"Wallpaper transition");
    g_chooseFolderHotkey = ReadHotkeySetting(
        L"Hotkeys.ChooseFolder", L"PickerHotkeys.ChooseFolder",
        L"ctrl+shift+f", L"Choose folder");
    g_openFolderHotkey = ReadHotkeySetting(
        L"Hotkeys.OpenFolder", L"PickerHotkeys.OpenFolder",
        L"ctrl+shift+o", L"Open folder");
}

bool HotkeyMatches(const HotkeyBinding& binding, UINT key) {
    if (!binding.key || key != binding.key) return false;
    UINT modifiers = 0;
    if (GetKeyState(VK_CONTROL) & 0x8000) modifiers |= MOD_CONTROL;
    if (GetKeyState(VK_MENU) & 0x8000) modifiers |= MOD_ALT;
    if (GetKeyState(VK_SHIFT) & 0x8000) modifiers |= MOD_SHIFT;
    if ((GetKeyState(VK_LWIN) | GetKeyState(VK_RWIN)) & 0x8000) {
        modifiers |= MOD_WIN;
    }
    return modifiers == binding.modifiers;
}

bool RegisterHotkeyBinding(HWND hwnd, UINT id,
                           const HotkeyBinding& binding, PCWSTR label) {
    if (!binding.key) return true;
    if (RegisterHotKey(hwnd, id,
                       binding.modifiers | MOD_NOREPEAT,
                       binding.key)) {
        return true;
    }
    Wh_Log(L"Could not register %ls hotkey (error %lu)",
           label, GetLastError());
    return false;
}

bool RegisterPickerHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyId);
    UnregisterHotKey(hwnd, kNextWallpaperHotkeyId);
    UnregisterHotKey(hwnd, kPreviousWallpaperHotkeyId);
    UnregisterHotKey(hwnd, kRandomWallpaperHotkeyId);
    if (g_hotkeyKey == 0) {
        RegisterHotkeyBinding(hwnd, kNextWallpaperHotkeyId,
                              g_nextWallpaperHotkey, L"Next wallpaper");
        RegisterHotkeyBinding(hwnd, kPreviousWallpaperHotkeyId,
                              g_previousWallpaperHotkey,
                              L"Previous wallpaper");
        RegisterHotkeyBinding(hwnd, kRandomWallpaperHotkeyId,
                              g_randomWallpaperHotkey, L"Random wallpaper");
        return true;
    }

    const HotkeyBinding openHotkey{g_hotkeyModifiers, g_hotkeyKey};
    bool openRegistered = RegisterHotkeyBinding(
        hwnd, kHotkeyId, openHotkey, L"Open picker");
    constexpr UINT fallbackModifiers = MOD_CONTROL | MOD_ALT;
    constexpr UINT fallbackKey = 'W';
    if (!openRegistered &&
        (g_hotkeyModifiers != fallbackModifiers ||
         g_hotkeyKey != fallbackKey)) {
        Wh_Log(L"Configured open-picker hotkey failed; trying Ctrl+Alt+W fallback");
        openRegistered = RegisterHotkeyBinding(
            hwnd, kHotkeyId,
            HotkeyBinding{fallbackModifiers, fallbackKey},
            L"Open picker fallback");
    }

    RegisterHotkeyBinding(hwnd, kNextWallpaperHotkeyId,
                          g_nextWallpaperHotkey, L"Next wallpaper");
    RegisterHotkeyBinding(hwnd, kPreviousWallpaperHotkeyId,
                          g_previousWallpaperHotkey,
                          L"Previous wallpaper");
    RegisterHotkeyBinding(hwnd, kRandomWallpaperHotkeyId,
                          g_randomWallpaperHotkey, L"Random wallpaper");
    return openRegistered;
}

void EnsurePickerCycleStateInitialized() {
    if (g_pickerCycleStateInitialized) return;

    g_lastGridCycleStyle = ReadConfiguredStringSetting(L"Grid.Style");
    if (g_lastGridCycleStyle != L"hexagons") {
        g_lastGridCycleStyle = L"grid";
    }
    g_lastGridCycleLayout = ReadConfiguredStringSetting(L"Grid.Layout");
    if (g_lastGridCycleLayout != L"fullscreen") {
        g_lastGridCycleLayout = L"compact";
    }
    if (g_lastGridCycleStyle == L"hexagons") {
        g_lastGridCycleLayout = L"fullscreen";
    }

    g_lastCarouselCycleStyle = ReadConfiguredStringSetting(L"Carousel.Style");
    if (g_lastCarouselCycleStyle.empty()) {
        g_lastCarouselCycleStyle =
            ReadConfiguredStringSetting(L"Picker.CarouselStyle");
    }
    static constexpr std::array<PCWSTR, 7> carouselStyles = {
        L"cover-flow", L"deck", L"flow", L"strip", L"fan", L"slant",
        L"cards"};
    if (std::find_if(carouselStyles.begin(), carouselStyles.end(),
                     [](PCWSTR style) {
                         return g_lastCarouselCycleStyle == style;
                     }) == carouselStyles.end()) {
        g_lastCarouselCycleStyle = L"cover-flow";
    }
    g_pickerCycleStateInitialized = true;
}

void RememberActivePickerSubview() {
    EnsurePickerCycleStateInitialized();
    if (g_carouselInterface) {
        switch (g_carouselStyle) {
            case CarouselStyle::Deck:
                g_lastCarouselCycleStyle = L"deck";
                break;
            case CarouselStyle::Flow:
                g_lastCarouselCycleStyle = L"flow";
                break;
            case CarouselStyle::Strip:
                g_lastCarouselCycleStyle = L"strip";
                break;
            case CarouselStyle::Fan:
                g_lastCarouselCycleStyle = L"fan";
                break;
            case CarouselStyle::Slant:
                g_lastCarouselCycleStyle = L"slant";
                break;
            case CarouselStyle::Cards:
                g_lastCarouselCycleStyle = L"cards";
                break;
            default:
                g_lastCarouselCycleStyle = L"cover-flow";
                break;
        }
    } else {
        g_lastGridCycleStyle = g_hexagonGrid ? L"hexagons" : L"grid";
        g_lastGridCycleLayout = g_hexagonGrid || g_fullscreenGrid
                                    ? L"fullscreen" : L"compact";
    }
}

ULONGLONG PickerSubviewEntranceDuration() {
    if (g_carouselInterface) return 420;
    if (g_hexagonGrid) return 600;
    if (g_fullscreenGrid) {
        const size_t columns = (size_t)std::max(1, g_fullscreenGridColumns);
        const size_t rows = std::max<size_t>(
            1, (g_pageSize + columns - 1) / columns);
        return (columns - 1) * 55 + (rows - 1) * 34 + 240;
    }
    return (g_pageSize ? g_pageSize - 1 : 0) * 22 + 220;
}

float PickerSubviewEntranceProgress(ULONGLONG delayMs = 0,
                                    ULONGLONG durationMs = 220) {
    if (!g_pickerSubviewEntranceActive) return 1.0f;
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG elapsed = now > g_pickerSubviewEntranceStarted
        ? now - g_pickerSubviewEntranceStarted : 0;
    if (elapsed <= delayMs) return 0.0f;
    const float linear = std::clamp(
        (float)(elapsed - delayMs) /
            (float)std::max<ULONGLONG>(1, durationMs),
        0.0f, 1.0f);
    return 1.0f - std::pow(1.0f - linear, 3.0f);
}

float PickerSubviewEntrancePopScale(ULONGLONG delayMs,
                                    ULONGLONG durationMs) {
    if (!g_pickerSubviewEntranceActive) return 1.0f;
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG elapsed = now > g_pickerSubviewEntranceStarted
        ? now - g_pickerSubviewEntranceStarted : 0;
    if (elapsed <= delayMs) return 0.22f;
    const float t = std::clamp(
        (float)(elapsed - delayMs) /
            (float)std::max<ULONGLONG>(1, durationMs),
        0.0f, 1.0f);
    constexpr float c1 = 1.70158f;
    constexpr float c3 = c1 + 1.0f;
    const float back = 1.0f + c3 * std::pow(t - 1.0f, 3.0f) +
                       c1 * std::pow(t - 1.0f, 2.0f);
    return 0.22f + 0.78f * back;
}

void StartPickerSubviewEntrance() {
    g_pickerSubviewEntranceStarted = GetTickCount64();
    g_pickerSubviewEntranceDurationMs = PickerSubviewEntranceDuration();
    g_pickerSubviewEntranceActive = true;
    if (!SetTimer(g_pickerWindow, kPickerViewTransitionTimer, 16, nullptr)) {
        g_pickerSubviewEntranceActive = false;
    } else {
        StartFloatingPanelEntrance();
    }
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
}

void BeginPickerCanvasTransition(const std::wstring& selectedView,
                                 const std::wstring& gridStyle,
                                 const std::wstring& gridLayout,
                                 const std::wstring& carouselStyle,
                                 bool rememberCurrentSubview) {
    g_pendingPickerView = selectedView;
    g_pendingPickerGridStyle = gridStyle;
    g_pendingPickerGridLayout = gridLayout;
    g_pendingPickerCarouselStyle = carouselStyle;
    g_pendingPickerRememberSubview = rememberCurrentSubview;
    g_pickerCanvasTransitionStartOpacity = g_pickerCanvasOpacity;
    g_pickerCanvasTransitionStarted = GetTickCount64();
    g_pickerCanvasTransitionDurationMs = kPickerCanvasTransitionHalfDurationMs;
    g_pickerCanvasTransitionPhase = PickerCanvasTransitionPhase::Exit;
    if (!SetTimer(g_pickerWindow, kPickerViewTransitionTimer, 16, nullptr)) {
        g_pickerCanvasTransitionPhase = PickerCanvasTransitionPhase::None;
        g_pickerCanvasOpacity = 1.0f;
        SetTrayPickerPresentation(
            g_pendingPickerView, g_pendingPickerGridStyle,
            g_pendingPickerGridLayout, g_pendingPickerCarouselStyle,
            g_pendingPickerRememberSubview);
        return;
    }
}

bool HandlePickerUiHotkey(UINT key) {
    if (!g_pickerWindow || !IsWindowVisible(g_pickerWindow) ||
        GetForegroundWindow() != g_pickerWindow) {
        return false;
    }

    // Keep Ctrl+E as a compatibility shortcut while allowing the configured
    // Ctrl+Shift+E binding to be changed independently.
    const bool legacyQuickEdit = key == 'E' &&
        HotkeyMatches(HotkeyBinding{MOD_CONTROL, 'E'}, key);
    if (HotkeyMatches(g_pickerQuickEditHotkey, key) || legacyQuickEdit) {
        TogglePickerQuickEdit();
        return true;
    }

    EnsurePickerCycleStateInitialized();
    if (HotkeyMatches(g_pickerCategoryHotkey, key)) {
        RememberActivePickerSubview();
        if (g_carouselInterface) {
            BeginPickerCanvasTransition(L"grid", g_lastGridCycleStyle,
                                        g_lastGridCycleLayout, L"");
        } else {
            BeginPickerCanvasTransition(L"carousel", L"", L"",
                                        g_lastCarouselCycleStyle);
        }
        return true;
    }

    if (HotkeyMatches(g_pickerViewHotkey, key)) {
        RememberActivePickerSubview();
        if (g_carouselInterface) {
            static constexpr std::array<PCWSTR, 7> styles = {
                L"deck", L"cover-flow", L"flow", L"fan", L"strip",
                L"cards", L"slant"};
            size_t index = 0;
            for (size_t i = 0; i < styles.size(); ++i) {
                if (g_lastCarouselCycleStyle == styles[i]) {
                    index = i;
                    break;
                }
            }
            g_lastCarouselCycleStyle = styles[(index + 1) % styles.size()];
            SetTrayPickerPresentation(L"carousel", L"", L"",
                                      g_lastCarouselCycleStyle, false);
        } else {
            if (g_hexagonGrid) {
                g_lastGridCycleStyle = L"grid";
                g_lastGridCycleLayout = L"compact";
            } else if (!g_fullscreenGrid) {
                g_lastGridCycleStyle = L"grid";
                g_lastGridCycleLayout = L"fullscreen";
            } else {
                g_lastGridCycleStyle = L"hexagons";
                g_lastGridCycleLayout = L"fullscreen";
            }
            BeginPickerCanvasTransition(L"grid", g_lastGridCycleStyle,
                                        g_lastGridCycleLayout, L"", false);
        }
        return true;
    }

    if (HotkeyMatches(g_wallpaperTransitionHotkey, key)) {
        static constexpr std::array<int, 11> transitions = {
            -1, 8, 0, 1, 2, 3, 4, 5, 6, 7, 9};
        const auto current = std::find(transitions.begin(),
                                       transitions.end(),
                                       g_transitionMode);
        const size_t next = current == transitions.end()
            ? 0
            : (static_cast<size_t>(std::distance(transitions.begin(),
                                                  current)) + 1) %
                  transitions.size();
        g_trayTransitionOverride = transitions[next];
        g_transitionMode = transitions[next];
        if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
        return true;
    }

    if (HotkeyMatches(g_chooseFolderHotkey, key)) {
        if (!g_transitionActive) {
            std::wstring folder;
            if (PickFolder(g_pickerWindow, &folder)) {
                g_folder = std::move(folder);
                g_page = 0;
                g_currentImage = -1;
                PersistFolder();
                StartImageScan();
            }
        }
        return true;
    }

    if (HotkeyMatches(g_openFolderHotkey, key)) {
        if (!g_folder.empty()) {
            ShellExecuteW(g_pickerWindow, L"open", g_folder.c_str(),
                          nullptr, nullptr, SW_SHOWNORMAL);
        }
        return true;
    }
    return false;
}

void LoadSettings() {
    g_showNavigationHelpers = Wh_GetIntSetting(L"Appearance.ShowNavigationHelpers") != 0;
    const std::wstring pickerInterface =
        ReadConfiguredStringSetting(L"General.Interface",
                                    L"Picker.Interface");
    const std::wstring activePickerInterface =
        g_trayPickerViewOverride.empty() ? pickerInterface
                                         : g_trayPickerViewOverride;
    g_carouselInterface = activePickerInterface == L"carousel";
    const std::wstring gridLayout = g_trayGridLayoutOverride.empty()
        ? ReadConfiguredStringSetting(L"Grid.Layout")
        : g_trayGridLayoutOverride;
    const std::wstring gridStyle = g_trayGridStyleOverride.empty()
        ? ReadConfiguredStringSetting(L"Grid.Style")
        : g_trayGridStyleOverride;
    g_hexagonGrid = gridStyle == L"hexagons";
    const std::wstring density = g_trayGalleryDensityOverride.empty()
        ? ReadConfiguredStringSetting(L"Grid.FullscreenDensity")
        : g_trayGalleryDensityOverride;
    g_galleryColumns = 4;
    g_galleryRows = 3;
    for (const auto& option : kGalleryDensities) {
        if (density == option.key) {
            g_galleryColumns = option.columns;
            g_galleryRows = option.rows;
            break;
        }
    }
    // Honeycomb is intrinsically a fullscreen layout. Treat a stale or
    // conflicting Compact setting as subordinate so the selected style and
    // its renderer cannot silently fall back to Compact Grid.
    g_fullscreenGrid = g_carouselInterface ||
                       activePickerInterface == L"fullscreen-grid" ||
                       (activePickerInterface == L"grid" &&
                        (gridLayout == L"fullscreen" || g_hexagonGrid));
    std::wstring carouselStyle = g_trayCarouselStyleOverride.empty()
        ? ReadConfiguredStringSetting(L"Carousel.Style")
        : g_trayCarouselStyleOverride;
    if (carouselStyle.empty()) {
        // Keep the earlier setting path working for configurations created
        // before the Carousel section was introduced.
        carouselStyle =
            ReadConfiguredStringSetting(L"Picker.CarouselStyle");
    }
    if (carouselStyle == L"deck") {
        g_carouselStyle = CarouselStyle::Deck;
    } else if (carouselStyle == L"flow") {
        g_carouselStyle = CarouselStyle::Flow;
    } else if (carouselStyle == L"strip") {
        g_carouselStyle = CarouselStyle::Strip;
    } else if (carouselStyle == L"fan") {
        g_carouselStyle = CarouselStyle::Fan;
    } else if (carouselStyle == L"slant" ||
               carouselStyle == L"slanted-ribbon") {
        g_carouselStyle = CarouselStyle::Slant;
    } else if (carouselStyle == L"cards") {
        g_carouselStyle = CarouselStyle::Cards;
    } else {
        g_carouselStyle = CarouselStyle::CoverFlow;
    }
    if (g_carouselInterface) {
        // Carousel needs the full canvas to receive wheel input, including
        // blank space, so its controls always live in a floating panel.
        g_floatingControlPanel = true;
    } else if (g_fullscreenGrid) {
        std::wstring gridControlsLayout =
            ReadConfiguredStringSetting(L"Grid.ControlsLayout");
        if (gridControlsLayout.empty()) {
            gridControlsLayout =
                ReadConfiguredStringSetting(L"Picker.ControlsLayout");
        }
        g_floatingControlPanel = gridControlsLayout == L"floating-panel";
    } else {
        // Compact Grid has a fixed integrated layout; don't consult any of
        // the fullscreen control-layout or floating-panel settings.
        g_floatingControlPanel = false;
    }
    g_floatingPanelStyle = g_carouselInterface
        ? ReadConfiguredStringSetting(L"Carousel.FloatingPanelStyle")
        : g_fullscreenGrid
            ? ReadConfiguredStringSetting(L"Grid.FloatingPanelStyle")
            : std::wstring(L"full");
    if (g_floatingPanelStyle != L"full" &&
        g_floatingPanelStyle != L"search-only" &&
        g_floatingPanelStyle != L"none") {
        g_floatingPanelStyle = L"full";
    }
    g_configuredTheme = ReadConfiguredStringSetting(L"Appearance.Theme");
    if (g_configuredTheme.empty()) {
        g_configuredTheme = L"system";
    }
    g_automaticTheme =
        Wh_GetIntSetting(L"Appearance.AutomaticTheme") != 0;
    if (g_carouselInterface) {
        g_configuredMaterial = ReadConfiguredStringSetting(
            L"Carousel.PickerMaterial");
        if (g_configuredMaterial.empty()) {
            g_configuredMaterial = L"transparent";
        }
        if (g_configuredMaterial != L"transparent" &&
            g_configuredMaterial != L"smoked-out") {
            g_configuredMaterial = L"transparent";
        }
    } else {
        g_configuredMaterial =
            ReadConfiguredStringSetting(L"Grid.PickerMaterial");
        if (g_configuredMaterial.empty()) {
            // Read the legacy shared value if the Grid setting is unset.
            g_configuredMaterial =
                ReadConfiguredStringSetting(L"Appearance.BackgroundMaterial");
        }
        if (g_configuredMaterial.empty()) {
            g_configuredMaterial = L"solid";
        }
    }
    if (_wcsicmp(g_configuredMaterial.c_str(), L"blur") == 0) {
        // Migrate the retired Blur option to the supported Mica material.
        g_configuredMaterial = L"mica";
    }
    if (!g_fullscreenGrid &&
        _wcsicmp(g_configuredMaterial.c_str(), L"smoked-out") == 0) {
        // Smoked-Out is a fullscreen canvas material. Compact Grid has no
        // canvas backdrop layer and must remain an opaque Solid surface.
        g_configuredMaterial = L"solid";
    }
    if (g_carouselInterface) {
        g_configuredControlMaterial = ReadConfiguredStringSetting(
            L"Carousel.ControlMaterial");
        if (g_configuredControlMaterial.empty()) {
            g_configuredControlMaterial = L"solid";
        }
    } else if (g_fullscreenGrid) {
        g_configuredControlMaterial = ReadConfiguredStringSetting(
            L"Grid.ControlMaterial");
        if (g_configuredControlMaterial.empty()) {
            g_configuredControlMaterial = ReadConfiguredStringSetting(
                L"Appearance.ControlMaterial");
        }
        if (g_configuredControlMaterial.empty()) {
            g_configuredControlMaterial = L"follow-interface";
        }
    } else {
        // Compact Grid has no separate control surface or control material.
        g_configuredControlMaterial = L"follow-interface";
    }
    if (_wcsicmp(g_configuredControlMaterial.c_str(), L"blur") == 0) {
        g_configuredControlMaterial = L"mica";
    }
    if (g_carouselInterface &&
        g_configuredControlMaterial == L"follow-interface") {
        // The transparent Carousel canvas has no material to follow.
        g_configuredControlMaterial = L"solid";
    }
    g_pickerPosition = ReadConfiguredStringSetting(L"Grid.Position",
                                                    L"Picker.Position");
    if (g_pickerPosition.empty()) {
        g_pickerPosition = L"center";
    }

    // Quick edit stores the chosen anchor as a runtime preference. Keep a
    // snapshot so an explicit Grid position setting takes precedence over an
    // older position saved by the overlay.
    const std::wstring pickerSettingsSnapshot = g_pickerPosition;
    const std::wstring pickerSnapshotKey =
        UserStorageName(L"pickerPositionSettingSnapshot");
    const std::wstring pickerPositionKey =
        UserStorageName(L"pickerPosition");
    const std::wstring oldSnapshot =
        ReadStringSetting(pickerSnapshotKey.c_str());
    const size_t oldSnapshotSeparator = oldSnapshot.find(L'|');
    const std::wstring oldSnapshotPosition =
        oldSnapshot.substr(0, oldSnapshotSeparator);
    if (oldSnapshot == pickerSettingsSnapshot ||
        oldSnapshotPosition == pickerSettingsSnapshot) {
        const std::wstring savedPosition =
            ReadStringSetting(pickerPositionKey.c_str());
        if (!savedPosition.empty()) {
            g_pickerPosition = savedPosition;
        }
    } else if (!pickerSnapshotKey.empty()) {
        Wh_SetStringValue(pickerSnapshotKey.c_str(),
                          pickerSettingsSnapshot.c_str());
        if (!pickerPositionKey.empty()) {
            Wh_SetStringValue(pickerPositionKey.c_str(), L"");
        }
    }

    g_carouselPosition = ReadConfiguredStringSetting(L"Carousel.Position");
    if (g_carouselPosition != L"top" &&
        g_carouselPosition != L"center" &&
        g_carouselPosition != L"bottom") {
        g_carouselPosition = L"center";
    }
    // As with Compact Grid quick edit, retain the last overlay choice until
    // the user changes the corresponding settings-page value.
    const std::wstring carouselSettingsSnapshot = g_carouselPosition;
    const std::wstring carouselSnapshotKey =
        UserStorageName(L"carouselPositionSettingSnapshot");
    const std::wstring carouselPositionKey =
        UserStorageName(L"carouselPosition");
    const std::wstring oldCarouselSnapshot =
        ReadStringSetting(carouselSnapshotKey.c_str());
    if (oldCarouselSnapshot == carouselSettingsSnapshot) {
        const std::wstring savedPosition =
            ReadStringSetting(carouselPositionKey.c_str());
        if (savedPosition == L"top" || savedPosition == L"center" ||
            savedPosition == L"bottom") {
            g_carouselPosition = savedPosition;
        }
    } else if (!carouselSnapshotKey.empty()) {
        Wh_SetStringValue(carouselSnapshotKey.c_str(),
                          carouselSettingsSnapshot.c_str());
        if (!carouselPositionKey.empty()) {
            Wh_SetStringValue(carouselPositionKey.c_str(), L"");
        }
    }

    const std::wstring configuredFolder =
        ReadConfiguredStringSetting(L"General.WallpaperFolder",
                                    L"wallpaperFolder");
    const std::wstring folderSnapshotKey =
        UserStorageName(L"wallpaperFolderSettingSnapshot");
    const std::wstring runtimeFolderKey = UserStorageName(L"wallpaperFolder");
    const std::wstring selectedWallpaperKey =
        UserStorageName(L"lastSelectedWallpaper");
    const std::wstring lastConfiguredFolder =
        ReadStringSetting(folderSnapshotKey.c_str());
    const std::wstring storedRuntimeFolder =
        ReadStringSetting(runtimeFolderKey.c_str());

    if (configuredFolder != lastConfiguredFolder) {
        // The Windhawk folder setting changed since it was last loaded, so it
        // becomes the active folder. Keep a snapshot to distinguish this from
        // a newer folder chosen inside the picker on a later restart.
        g_folder = configuredFolder;
        if (!runtimeFolderKey.empty()) {
            Wh_SetStringValue(runtimeFolderKey.c_str(), g_folder.c_str());
        }
        if (!folderSnapshotKey.empty()) {
            Wh_SetStringValue(folderSnapshotKey.c_str(),
                              configuredFolder.c_str());
        }
    } else {
        // No Settings change: preserve the most recently chosen folder from
        // the picker's value store, falling back to the configured path if
        // there is no saved runtime value yet.
        g_folder = storedRuntimeFolder;
        if (g_folder.empty()) {
            g_folder = configuredFolder;
        }
    }
    g_lastSelectedPath = ReadStringSetting(selectedWallpaperKey.c_str());
    LoadHotkeySetting();
    PCWSTR transitionSetting =
        Wh_GetStringSetting(L"General.WallpaperTransition");
    if (!transitionSetting) {
        transitionSetting = Wh_GetStringSetting(L"wallpaperTransition");
    }
    const std::wstring transition = transitionSetting
                                        ? transitionSetting
                                        : L"random";
    if (transitionSetting) {
        Wh_FreeStringSetting(transitionSetting);
    }
    int configuredTransitionMode;
    if (transition.empty() || _wcsicmp(transition.c_str(), L"random") == 0) {
        configuredTransitionMode = 8;
    } else if (_wcsicmp(transition.c_str(), L"none") == 0) {
        configuredTransitionMode = -1;
    } else if (_wcsicmp(transition.c_str(), L"fade") == 0) {
        configuredTransitionMode = 0;
    } else if (_wcsicmp(transition.c_str(), L"iris") == 0 ||
               _wcsicmp(transition.c_str(), L"circle") == 0 ||
               _wcsicmp(transition.c_str(), L"iris-close") == 0) {
        configuredTransitionMode = 1;
    } else if (_wcsicmp(transition.c_str(), L"slide") == 0) {
        configuredTransitionMode = 2;
    } else if (_wcsicmp(transition.c_str(), L"zoom") == 0) {
        configuredTransitionMode = 3;
    } else if (_wcsicmp(transition.c_str(), L"wipe") == 0) {
        configuredTransitionMode = 4;
    } else if (_wcsicmp(transition.c_str(), L"dissolve") == 0) {
        configuredTransitionMode = 5;
    } else if (_wcsicmp(transition.c_str(), L"blur-fade") == 0) {
        configuredTransitionMode = 6;
    } else if (_wcsicmp(transition.c_str(), L"split-reveal") == 0) {
        configuredTransitionMode = 7;
    } else if (_wcsicmp(transition.c_str(), L"wave") == 0) {
        configuredTransitionMode = 9;
    } else {
        configuredTransitionMode = 8;
    }
    g_transitionMode = g_trayTransitionOverride == -2
                           ? configuredTransitionMode
                           : g_trayTransitionOverride;

    const auto readWallpaperSetting = [](PCWSTR name) {
        auto value = ReadConfiguredStringSetting((std::wstring(L"Wallpaper.") + name).c_str());
        if (value.empty() || value == L"previous") {
            return ReadConfiguredStringSetting((std::wstring(L"General.") + name).c_str());
        }
        return value;
    };
    const std::wstring configuredWallpaperTarget =
        readWallpaperSetting(L"WallpaperTarget");
    int configuredWallpaperTargetValue =
        (configuredWallpaperTarget == L"all-monitors")
            ? (int)WallpaperTarget::AllMonitors
            : (configuredWallpaperTarget == L"span")
                  ? (int)WallpaperTarget::Span
                  : (int)WallpaperTarget::MonitorUnderCursor;
    const int wallpaperTargetValue = g_trayWallpaperTargetOverride < 0
        ? configuredWallpaperTargetValue
        : g_trayWallpaperTargetOverride;
    g_wallpaperTarget = (WallpaperTarget)wallpaperTargetValue;

    const std::wstring configuredWallpaperFit =
        readWallpaperSetting(L"WallpaperFit");
    int configuredWallpaperFitValue = (int)WallpaperFit::Fill;
    if (configuredWallpaperFit == L"fit") {
        configuredWallpaperFitValue = (int)WallpaperFit::Fit;
    } else if (configuredWallpaperFit == L"stretch") {
        configuredWallpaperFitValue = (int)WallpaperFit::Stretch;
    } else if (configuredWallpaperFit == L"tile") {
        configuredWallpaperFitValue = (int)WallpaperFit::Tile;
    } else if (configuredWallpaperFit == L"center") {
        configuredWallpaperFitValue = (int)WallpaperFit::Center;
    }
    const int wallpaperFitValue = g_trayWallpaperFitOverride < 0
        ? configuredWallpaperFitValue
        : g_trayWallpaperFitOverride;
    g_wallpaperFit = (WallpaperFit)wallpaperFitValue;

    g_slideshowEnabled = g_trayBackgroundModeOverride < 0
        ? readWallpaperSetting(L"BackgroundMode") == L"slideshow"
        : g_trayBackgroundModeOverride != 0;
    const auto shuffle = ReadConfiguredStringSetting(L"Wallpaper.SlideshowShuffle");
    const bool configuredShuffle = shuffle.empty() || shuffle == L"previous"
        ? Wh_GetIntSetting(L"General.SlideshowShuffle") != 0
        : shuffle == L"on";
    g_slideshowShuffle = g_traySlideshowShuffleOverride < 0
        ? configuredShuffle
        : g_traySlideshowShuffleOverride != 0;
    const auto interval = readWallpaperSetting(L"SlideshowInterval");
    g_slideshowInterval = 2;
    for (UINT i = 0; i < std::size(kSlideshowIntervals); ++i) {
        if (interval == kSlideshowIntervals[i].key) {
            g_slideshowInterval = i;
            break;
        }
    }
    if (g_traySlideshowIntervalOverride >= 0) {
        g_slideshowInterval = static_cast<UINT>(g_traySlideshowIntervalOverride);
    }
}

// Folder indexing and navigation

bool IsImageFile(PCWSTR filename) {
    static constexpr PCWSTR extensions[] = {
        L".jpg", L".jpeg", L".jfif", L".png", L".bmp", L".webp"};
    PCWSTR extension = PathFindExtension(filename);
    for (PCWSTR candidate : extensions) {
        if (_wcsicmp(extension, candidate) == 0) {
            return true;
        }
    }
    return false;
}

bool ImagePathLess(const std::wstring& left, const std::wstring& right) {
    // All paths share the selected root, so comparing full paths naturally
    // groups subfolders while preserving numeric filename ordering.
    return StrCmpLogicalW(left.c_str(), right.c_str()) < 0;
}

bool PostBackgroundMessage(HWND window, UINT message, WPARAM wParam,
                           LPARAM lParam) {
    AcquireSRWLockShared(&g_backgroundPostLock);
    const bool posted = !g_shuttingDown.load() && window &&
                        PostMessageW(window, message, wParam, lParam);
    ReleaseSRWLockShared(&g_backgroundPostLock);
    return posted;
}

void ReapBackgroundThreads() {
    for (auto it = g_backgroundThreads.begin();
         it != g_backgroundThreads.end();) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_backgroundThreads.erase(it);
        } else {
            ++it;
        }
    }
}

bool StartBackgroundThread(LPTHREAD_START_ROUTINE procedure,
                           void* parameter) {
    ReapBackgroundThreads();
    HANDLE thread = CreateThread(nullptr, 0, procedure, parameter, 0, nullptr);
    if (!thread) {
        return false;
    }
    g_backgroundThreads.push_back(thread);
    return true;
}

void WaitForBackgroundThreads() {
    for (HANDLE thread : g_backgroundThreads) {
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    g_backgroundThreads.clear();
}

void FreeThumbnailPageResult(ThumbnailPageResult* result) {
    for (HBITMAP bitmap : result->bitmaps) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
    }
    delete result;
}

DWORD WINAPI ImageListThreadProc(void* parameter) {
    std::unique_ptr<ImageScanJob> job((ImageScanJob*)parameter);
    std::unique_ptr<ImageScanResult> result(new ImageScanResult{
        job->generation, false, {}});

    const DWORD rootAttributes = GetFileAttributesW(job->folder.c_str());
    if (rootAttributes == INVALID_FILE_ATTRIBUTES ||
        !(rootAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        result->folderUnavailable = true;
    } else {
        std::vector<std::wstring> pendingFolders{job->folder};
        bool rootWasReadable = false;
        bool cancelled = false;
        while (!pendingFolders.empty()) {
            if (g_shuttingDown.load() ||
                job->generation != g_folderGeneration.load()) {
                cancelled = true;
                break;
            }

            std::wstring folder = std::move(pendingFolders.back());
            pendingFolders.pop_back();
            std::wstring pattern = folder;
            if (!pattern.empty() && pattern.back() != L'\\' &&
                pattern.back() != L'/') {
                pattern += L'\\';
            }
            pattern += L'*';

            WIN32_FIND_DATAW data{};
            HANDLE find = FindFirstFileExW(
                pattern.c_str(), FindExInfoBasic, &data,
                FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
            if (find == INVALID_HANDLE_VALUE) {
                if (folder == job->folder) {
                    result->folderUnavailable = true;
                }
                continue;
            }
            if (folder == job->folder) {
                rootWasReadable = true;
            }

            const size_t prefixLength = pattern.size() - 1;
            do {
                if (g_shuttingDown.load() ||
                    job->generation != g_folderGeneration.load()) {
                    cancelled = true;
                    break;
                }
                if (wcscmp(data.cFileName, L".") == 0 ||
                    wcscmp(data.cFileName, L"..") == 0) {
                    continue;
                }

                if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    if (!(data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                        std::wstring child = pattern.substr(0, prefixLength);
                        child += data.cFileName;
                        pendingFolders.push_back(std::move(child));
                    }
                    continue;
                }
                if (!IsImageFile(data.cFileName)) {
                    continue;
                }

                std::wstring path = pattern.substr(0, prefixLength);
                path += data.cFileName;
                result->images.push_back(std::move(path));
            } while (FindNextFileW(find, &data));
            FindClose(find);
            if (cancelled) {
                break;
            }
        }
        if (cancelled) {
            return 0;
        }
        if (!rootWasReadable) {
            result->folderUnavailable = true;
        }
        std::sort(result->images.begin(), result->images.end(), ImagePathLess);
    }

    if (g_shuttingDown.load() ||
        job->generation != g_folderGeneration.load()) {
        return 0;
    }

    ImageScanResult* completed = result.release();
    if (!PostBackgroundMessage(job->notifyWindow, kImageListReady, 0,
                               (LPARAM)completed)) {
        delete completed;
    }
    return 0;
}
HBITMAP CreateThumbnailBitmap(
    IWICImagingFactory* factory, PCWSTR path,
    CachedThumbnailPage::ImageMetadata* metadata);

DWORD WINAPI ThumbnailPageThreadProc(void* parameter) {
    std::unique_ptr<ThumbnailPageJob> job((ThumbnailPageJob*)parameter);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    winrt::com_ptr<IWICImagingFactory> factory;
    if (SUCCEEDED(com)) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                         CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(factory.put()));
    }

    std::vector<HBITMAP> bitmaps(job->paths.size(), nullptr);
    std::vector<CachedThumbnailPage::ImageMetadata> metadata(
        job->paths.size());
    for (size_t slot = 0; factory && slot < job->paths.size(); ++slot) {
        if (g_shuttingDown.load() ||
            job->generation != g_folderGeneration.load()) {
            break;
        }
        if (job->paths[slot].empty()) {
            continue;
        }
        WIN32_FILE_ATTRIBUTE_DATA fileData{};
        if (GetFileAttributesExW(job->paths[slot].c_str(),
                                 GetFileExInfoStandard, &fileData)) {
            metadata[slot].fileSize =
                ((ULONGLONG)fileData.nFileSizeHigh << 32) |
                fileData.nFileSizeLow;
        }
        bitmaps[slot] = CreateThumbnailBitmap(factory.get(),
                                               job->paths[slot].c_str(),
                                               &metadata[slot]);
    }
    factory = nullptr;
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }

    ThumbnailPageResult* result = new ThumbnailPageResult{
        job->generation, job->page, std::move(bitmaps), std::move(metadata)};
    if (!PostBackgroundMessage(job->notifyWindow, kThumbnailPageReady, 0,
                               (LPARAM)result)) {
        FreeThumbnailPageResult(result);
    }
    return 0;
}
void PersistFolder() {
    const std::wstring key = UserStorageName(L"wallpaperFolder");
    if (!key.empty()) {
        Wh_SetStringValue(key.c_str(), g_folder.c_str());
    }
}

void PersistSelectedImage(int image) {
    if (image < 0 || image >= (int)g_images.size()) {
        return;
    }
    g_selectedImage = image;
    EnsureHoneycombFocusAnimation();
    g_lastSelectedPath = g_images[(size_t)image];
    const std::wstring key = UserStorageName(L"lastSelectedWallpaper");
    if (!key.empty()) {
        Wh_SetStringValue(key.c_str(), g_lastSelectedPath.c_str());
    }
}

std::wstring FolderDisplayName() {
    std::wstring path = g_folder;
    while (path.size() > 3 &&
           (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }
    if (path.empty()) {
        return L"Choose a wallpaper folder";
    }
    const PCWSTR name = PathFindFileNameW(path.c_str());
    return name && *name ? std::wstring(name) : path;
}

std::wstring TrimFolderSeparators(std::wstring path) {
    while (path.size() > 3 &&
           (path.back() == L'\\' || path.back() == L'/')) {
        path.pop_back();
    }
    return path;
}

bool IsImageInsideFolder(const std::wstring& imagePath,
                         const std::wstring& folderPath) {
    const std::wstring folder = TrimFolderSeparators(folderPath);
    if (imagePath.size() <= folder.size() ||
        CompareStringOrdinal(imagePath.c_str(), (int)folder.size(),
                             folder.c_str(), (int)folder.size(), TRUE) !=
            CSTR_EQUAL) {
        return false;
    }
    return (!folder.empty() &&
            (folder.back() == L'\\' || folder.back() == L'/')) ||
           imagePath[folder.size()] == L'\\' ||
           imagePath[folder.size()] == L'/';
}

struct FolderOption {
    std::wstring name;
    std::wstring path;
};

std::vector<FolderOption> DirectImageFolders(const std::wstring& folderPath) {
    std::vector<FolderOption> children;
    const std::wstring folder = TrimFolderSeparators(folderPath);
    for (const std::wstring& imagePath : g_images) {
        if (imagePath.size() <= folder.size() ||
            CompareStringOrdinal(imagePath.c_str(), (int)folder.size(),
                                 folder.c_str(), (int)folder.size(), TRUE) !=
                CSTR_EQUAL) {
            continue;
        }
        size_t relativeStart = folder.size();
        if (!folder.empty() && folder.back() != L'\\' &&
            folder.back() != L'/') {
            if (imagePath[relativeStart] != L'\\' &&
                imagePath[relativeStart] != L'/') {
                continue;
            }
            ++relativeStart;
        }
        if (relativeStart >= imagePath.size()) {
            continue;
        }
        const size_t separator = imagePath.find_first_of(L"\\/", relativeStart);
        if (separator == std::wstring::npos || separator == relativeStart) {
            continue;  // This image is directly inside the folder.
        }
        const std::wstring name =
            imagePath.substr(relativeStart, separator - relativeStart);
        const bool alreadyAdded = std::any_of(
            children.begin(), children.end(), [&name](const FolderOption& child) {
                return CompareStringOrdinal(child.name.c_str(), -1,
                                            name.c_str(), -1, TRUE) ==
                       CSTR_EQUAL;
            });
        if (alreadyAdded) {
            continue;
        }
        std::wstring childPath = folder;
        if (!childPath.empty() && childPath.back() != L'\\' &&
            childPath.back() != L'/') {
            childPath += L'\\';
        }
        childPath += name;
        children.push_back({name, std::move(childPath)});
    }
    return children;
}

int FirstImageInFolder(const std::wstring& folderPath) {
    for (size_t i = 0; i < g_images.size(); ++i) {
        if (IsImageInsideFolder(g_images[i], folderPath)) {
            return (int)i;
        }
    }
    return -1;
}

void NavigateToFolder(const std::wstring& folderPath) {
    const int image = FirstImageInFolder(folderPath);
    if (image < 0) {
        return;
    }
    SetViewAnchor((size_t)image);
    g_selectedImage = image;
    EnsureHoneycombFocusAnimation();
    g_page = 0;
    g_gridScrollOffset = 0;
    if (g_carouselInterface) {
        // Folder navigation can move the view anchor while the carousel is
        // still animating around the old selection. Rebase its visual and
        // target positions before the new thumbnail window is scheduled.
        ResetCarouselPosition();
    }
    RefreshList();
    const size_t slot = 0;
    if (g_tiles[slot]) {
        SetFocus(g_tiles[slot]);
    }
}

using DwmSetWindowAttributeFn =
    HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);

struct ApplyMenuCornerContext {
    DwmSetWindowAttributeFn setAttribute;
};

LRESULT CALLBACK TrayMenuPopupSubclassProc(HWND window, UINT message,
                                            WPARAM wParam, LPARAM lParam,
                                            UINT_PTR subclassId,
                                            DWORD_PTR referenceData);

BOOL CALLBACK ApplyMenuCornersToThreadWindow(HWND window, LPARAM parameter) {
    wchar_t className[32]{};
    if (!IsWindowVisible(window) ||
        !GetClassNameW(window, className, ARRAYSIZE(className)) ||
        wcscmp(className, L"#32768") != 0) {
        return TRUE;
    }

    const auto* context = (const ApplyMenuCornerContext*)parameter;
    constexpr DWORD kDwmwaWindowCornerPreference = 33;
    constexpr DWORD kDwmwcpRound = 2;
    // DWM rounds the popup surface, but the native menu shadow can still use
    // the unrounded window bounds. Give each root/submenu HWND the matching
    // explicit region so its shadow follows the same silhouette.
    SetPickerRoundRegion(window, true, kPickerSurfaceCornerDiameter);
    context->setAttribute(window, kDwmwaWindowCornerPreference,
                          &kDwmwcpRound, sizeof(kDwmwcpRound));
    SetWindowSubclass(window, TrayMenuPopupSubclassProc,
                      kTrayMenuSubclassId, 0);
    return TRUE;
}

void ApplyBreadcrumbMenuCorners() {
    // Native popup menus are separate #32768 windows. Apply the preference
    // to every visible popup on this thread, including the root menu and any
    // open submenu. Applying only the first match can leave the root square.
    HMODULE dwmApi = LoadLibraryW(L"dwmapi.dll");
    if (!dwmApi) {
        return;
    }

    auto setWindowAttribute = (DwmSetWindowAttributeFn)GetProcAddress(
        dwmApi, "DwmSetWindowAttribute");

    if (setWindowAttribute) {
        ApplyMenuCornerContext context{setWindowAttribute};
        EnumThreadWindows(
            GetCurrentThreadId(), ApplyMenuCornersToThreadWindow,
            (LPARAM)&context);
    }

    FreeLibrary(dwmApi);
}

// Breadcrumb menus and tray-menu drawing

Gdiplus::Color ToGdiPlusColor(COLORREF color) {
    return Gdiplus::Color(255, GetRValue(color), GetGValue(color),
                          GetBValue(color));
}

bool MeasureBreadcrumbMenuItem(HWND hwnd, MEASUREITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_MENU) {
        return false;
    }
    if (item->itemID == kTrayDivider) {
        item->itemWidth = 1;
        item->itemHeight = 9;
        return true;
    }

    const wchar_t* label =
        (const wchar_t*)(ULONG_PTR)item->itemData;
    if (!label) {
        return false;
    }

    HDC dc = GetDC(hwnd);
    if (!dc) {
        return false;
    }

    HGDIOBJ oldFont =
        g_pickerFont ? SelectObject(dc, g_pickerFont) : nullptr;

    SIZE textSize{};
    GetTextExtentPoint32W(dc, label, (int)wcslen(label), &textSize);

    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    ReleaseDC(hwnd, dc);

    // Reserve an icon gutter, a checkmark/chevron slot, and comfortable
    // trailing space. This keeps checked submenu labels such as Carousel
    // fully readable.
    item->itemWidth = (UINT)((int)textSize.cx + 70);
    const int height = (int)textSize.cy + 14;
    item->itemHeight = (UINT)(height < 29 ? 29 : height);
    return true;
}

WCHAR BreadcrumbMenuItemGlyph(UINT itemId) {
    if (itemId >= kTrayGalleryDensityFirst &&
        itemId < kTrayGalleryDensityFirst + std::size(kGalleryDensities)) {
        return 0x0020; // Reserve an empty icon slot for unchecked densities.
    }
    if (itemId >= kTraySlideshowIntervalFirst &&
        itemId < kTraySlideshowIntervalFirst + 6) return 0xE823; // Clock
    switch (itemId) {
        case kTrayBackgroundPicture: return 0xEB9F;
        case kTrayBackgroundSlideshow:
        case kTrayBackgroundModeMenu: return 0xE786;
        case kTraySlideshowShuffle: return 0;
        case kTrayFitFill: return 0xF577;
        case kTrayFitFit: return 0xE73F;
        case kTrayFitStretch: return 0xE740;
        case kTrayFitTile: return 0xF0E2;
        case kTrayFitCenter: return 0xE9A6;
        case kTrayOpen: return 0xE890;       // View
        case kTrayPrevious: return 0xE892;  // Previous
        case kTrayNext: return 0xE893;      // Next
        case kTrayRandom: return 0xE8B1;    // Shuffle
        case kTrayChooseFolder: return 0xE8B7; // Folder
        case kTrayOpenFolder: return 0xED25; // OpenFolderHorizontal
        case kTrayOpenSettings: return 0xE713; // Settings
        case kTrayPickerViewMenu: return 0xF207; // GridviewGroup
        case kTrayTransitionMenu: return 0xEABC;  // WindowsStudioEffects
        case kTrayWallpaperTargetMenu: return 0xE7F4; // PC
        case kTrayWallpaperFitMenu: return 0xE91B;    // Picture position
        case kTraySetGrid:
        case kTraySetFullscreenGrid:
            return 0xF0E2;                       // GridView
        case kTraySetHoneycomb: return 0xF207;    // GridviewGroup
        case kTraySetCarousel:
        case kTraySetCarouselDeck:
        case kTraySetCarouselFlow:
        case kTraySetCarouselStrip:
        case kTraySetCarouselFan:
        case kTraySetCarouselSlant:
        case kTraySetCarouselCards:
            return 0xF58B;                       // PPSTwoLandscape
        case kTrayTransitionNone: return 0xE711; // No transition
        case kTrayTransitionRandom: return 0xE8B1; // Shuffle
        case kTrayTransitionFade:
        case kTrayTransitionIris:
        case kTrayTransitionSlide:
        case kTrayTransitionZoom:
        case kTrayTransitionWipe:
        case kTrayTransitionDissolve:
        case kTrayTransitionBlurFade:
        case kTrayTransitionWave:
        case kTrayTransitionSplitReveal:
            return 0xE794;                  // Effects
        case kTrayTargetMonitorUnderCursor:
        case kTrayTargetAllMonitors:
        case kTrayTargetSpan:
            return 0xE7F4; // PC
        default: return 0xE8B7;             // Folder
    }
}

bool DrawPickerD2DRoundedSurface(HDC dc, const RECT& rect, float radius,
                                 COLORREF fillColor, BYTE fillAlpha,
                                 COLORREF borderColor, BYTE borderAlpha,
                                 float borderWidth);

BOOL PublishPickerCanvasSurface(POINT destination, SIZE size) {
    // UpdateLayeredWindow receives child-window placement in the parent's
    // client coordinate space. The renderers pass screen coordinates from
    // GetWindowRect, so map that point back to the picker before publishing.
    POINT parentDestination = destination;
    if (HWND parent = GetParent(g_carouselView)) {
        MapWindowPoints(HWND_DESKTOP, parent, &parentDestination, 1);
    }
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    const auto publish = [&]() {
        return UpdateLayeredWindow(
            g_carouselView, nullptr, &parentDestination, &size,
            g_pickerLayerDc, &source, 0, &blend, ULW_ALPHA);
    };

    if (publish()) {
        return TRUE;
    }

    const DWORD firstError = GetLastError();
    const LONG_PTR extendedStyle =
        GetWindowLongPtrW(g_carouselView, GWL_EXSTYLE);
    if (!(extendedStyle & WS_EX_LAYERED)) {
        Wh_Log(L"[GalleryLayer] UpdateLayeredWindow failed without layered style error=%lu",
               firstError);
        return FALSE;
    }

    // Windows can leave a layered child with stale composition state after a
    // fullscreen/Carousel transition. Reset only this shared gallery surface
    // and retry the same frame so the floating controls remain unaffected.
    SetWindowLongPtrW(g_carouselView, GWL_EXSTYLE,
                      extendedStyle & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
    SetWindowPos(g_carouselView, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE | SWP_FRAMECHANGED);
    SetWindowLongPtrW(g_carouselView, GWL_EXSTYLE, extendedStyle);
    SetWindowPos(g_carouselView, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE | SWP_FRAMECHANGED);

    const BOOL recovered = publish();
    if (!recovered) {
        Wh_Log(L"[GalleryLayer] retry failed error=%lu initialError=%lu size=%dx%d",
               GetLastError(), firstError, size.cx, size.cy);
    } else {
        Wh_Log(L"[GalleryLayer] recovered layered canvas after error=%lu",
               firstError);
    }
    return recovered;
}

bool DrawPickerD2DControlPanel(HDC dc, const RECT& bounds,
                               COLORREF backgroundColor,
                               COLORREF panelColor, float radius,
                               COLORREF borderColor, float borderWidth,
                               bool drawPanel);
bool DrawPickerD2DFill(HDC dc, const RECT& rect, COLORREF color);
struct PickerD2DTextCommand {
    std::wstring text;
    RECT rect{};
    COLORREF color{};
    bool icon = false;
    bool centered = false;
    bool ellipsis = false;
    float rotationDegrees = 0.0f;
    bool centerVertically = true;
    bool keycap = false;
};
bool DrawPickerD2DTextBatch(HDC dc, const RECT& bounds,
                            const std::vector<PickerD2DTextCommand>& commands);
void DrawPickerGdiTextFallback(
    HDC dc, const std::vector<PickerD2DTextCommand>& commands);

bool DrawBreadcrumbMenuItem(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_MENU) {
        return false;
    }

    const COLORREF dividerColor = RGB(
        (2 * GetRValue(g_background) + GetRValue(g_muted)) / 3,
        (2 * GetGValue(g_background) + GetGValue(g_muted)) / 3,
        (2 * GetBValue(g_background) + GetBValue(g_muted)) / 3);
    if (item->itemID == kTrayDivider) {
        const LONG centerY =
            (item->rcItem.top + item->rcItem.bottom) / 2;
        const RECT dividerRect{item->rcItem.left + 12, centerY,
                               item->rcItem.right - 12, centerY + 1};
        if (!DrawPickerD2DFill(item->hDC, dividerRect, dividerColor)) {
            HBRUSH divider = CreateSolidBrush(dividerColor);
            FillRect(item->hDC, &dividerRect, divider);
            DeleteObject(divider);
        }
        return true;
    }

    const wchar_t* label =
        (const wchar_t*)(ULONG_PTR)item->itemData;
    if (!label) {
        return false;
    }

    const bool highlighted =
        (item->itemState & (ODS_SELECTED | ODS_HOTLIGHT)) != 0;
    if (item->itemID == kTrayPickerViewMenu ||
        item->itemID == kTrayTransitionMenu ||
        item->itemID == kTrayWallpaperTargetMenu ||
        item->itemID == kTrayWallpaperFitMenu ||
        item->itemID == kTrayBackgroundModeMenu) {
        if (highlighted) {
            g_trayMenuHighlightedItem = item->itemID;
        } else if (g_trayMenuHighlightedItem == item->itemID) {
            g_trayMenuHighlightedItem = 0;
        }
    }

    // Keep the native popup menu for input and accessibility, but paint its
    // row surfaces and text through the shared Direct2D/DirectWrite renderer.
    if (!DrawPickerD2DFill(item->hDC, item->rcItem, g_background)) {
        FillRect(item->hDC, &item->rcItem, g_backgroundBrush);
    }
    if (highlighted) {
        RECT highlightRect = item->rcItem;
        highlightRect.left += 4;
        highlightRect.right -= 4;
        highlightRect.top += 2;
        highlightRect.bottom -= 2;
        DrawPickerD2DRoundedSurface(item->hDC, highlightRect, 5.0f,
                                    g_surface, 255, 0, 0, 0.0f);
    }

    const bool hasSubmenu = item->itemID == kTrayPickerViewMenu ||
                            item->itemID == kTrayTransitionMenu ||
                            item->itemID == kTrayWallpaperTargetMenu ||
                            item->itemID == kTrayWallpaperFitMenu ||
                            item->itemID == kTrayBackgroundModeMenu;
    const bool checked = (item->itemState & ODS_CHECKED) != 0;
    RECT iconRect{item->rcItem.left + 14, item->rcItem.top,
                  item->rcItem.left + 30, item->rcItem.bottom};
    RECT textRect = item->rcItem;
    textRect.left += 34;
    textRect.right -= checked || hasSubmenu ? 32 : 10;

    std::vector<PickerD2DTextCommand> textCommands;
    const WCHAR itemGlyph[] = {BreadcrumbMenuItemGlyph(item->itemID), L'\0'};
    if (item->itemID == kTraySlideshowShuffle) {
        const WCHAR checkbox[] = {static_cast<WCHAR>(checked ? 0xE73A : 0xE739), L'\0'};
        textCommands.push_back({checkbox, iconRect, g_text, true, false});
    } else {
        textCommands.push_back({itemGlyph, iconRect, g_text, true, false});
    }
    textCommands.push_back({label, textRect, g_text, false, false, true});
    if (checked && item->itemID != kTraySlideshowShuffle) {
        const WCHAR checkGlyph[] = {0xE73E, L'\0'};
        const RECT checkRect{item->rcItem.right - 26, item->rcItem.top,
                             item->rcItem.right - 8, item->rcItem.bottom};
        textCommands.push_back(
            {checkGlyph, checkRect, g_accent, true, true});
    }
    if (!DrawPickerD2DTextBatch(item->hDC, item->rcItem, textCommands)) {
        DrawPickerGdiTextFallback(item->hDC, textCommands);
    }
    return true;
}

void DrawTrayMenuChevronOverlay(HWND popupWindow) {
    if (!popupWindow || !g_trayRootMenu || !g_trayMenuOwner) {
        return;
    }

    RECT popupClient{};
    RECT popupScreen{};
    if (!GetClientRect(popupWindow, &popupClient) ||
        !GetWindowRect(popupWindow, &popupScreen)) {
        return;
    }

    HDC dc = GetDC(popupWindow);
    if (!dc) {
        return;
    }

    const int menuItemCount = GetMenuItemCount(g_trayRootMenu);
    if (menuItemCount <= 0) {
        ReleaseDC(popupWindow, dc);
        return;
    }

    for (int position = 0; position < menuItemCount; ++position) {
        MENUITEMINFOW menuItem{};
        menuItem.cbSize = sizeof(menuItem);
        menuItem.fMask = MIIM_ID | MIIM_SUBMENU;
        if (!GetMenuItemInfoW(g_trayRootMenu, (UINT)position, TRUE,
                              &menuItem) ||
            !menuItem.hSubMenu ||
            (menuItem.wID != kTrayPickerViewMenu &&
             menuItem.wID != kTrayTransitionMenu &&
             menuItem.wID != kTrayWallpaperTargetMenu &&
             menuItem.wID != kTrayWallpaperFitMenu &&
             menuItem.wID != kTrayBackgroundModeMenu)) {
            continue;
        }

        RECT screenItem{};
        if (!GetMenuItemRect(g_trayMenuOwner, g_trayRootMenu, position,
                             &screenItem)) {
            continue;
        }
        const POINT itemCenter{
            (screenItem.left + screenItem.right) / 2,
            (screenItem.top + screenItem.bottom) / 2};
        if (!PtInRect(&popupScreen, itemCenter)) {
            continue;
        }
        POINT topLeft{screenItem.left, screenItem.top};
        POINT bottomRight{screenItem.right, screenItem.bottom};
        ScreenToClient(popupWindow, &topLeft);
        ScreenToClient(popupWindow, &bottomRight);
        RECT itemRect{topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
        RECT visibleItem{};
        if (!IntersectRect(&visibleItem, &itemRect, &popupClient) ||
            visibleItem.right - visibleItem.left < 30) {
            continue;
        }

        // The menu manager paints its own submenu arrow after WM_DRAWITEM.
        // Cover that gutter with the row's matching background, then draw one
        // Fluent chevron over it so the two indicators don't appear doubled.
        RECT arrowBacking = visibleItem;
        arrowBacking.left = arrowBacking.right - 29;
        arrowBacking.right -= 4;
        arrowBacking.top += 2;
        arrowBacking.bottom -= 2;
        const bool highlighted =
            g_trayMenuHighlightedItem == menuItem.wID;
        if (highlighted) {
            DrawPickerD2DRoundedSurface(dc, arrowBacking, 5.0f,
                                        g_surface, 255, 0, 0, 0.0f);
        } else if (!DrawPickerD2DFill(dc, arrowBacking, g_background)) {
            FillRect(dc, &arrowBacking, g_backgroundBrush);
        }

        const WCHAR chevronGlyph[] = {0xE76C, L'\0'}; // ChevronRight
        const RECT chevronRect{visibleItem.right - 23, visibleItem.top,
                               visibleItem.right - 5, visibleItem.bottom};
        const std::vector<PickerD2DTextCommand> textCommands{
            {chevronGlyph, chevronRect,
             highlighted ? g_text : g_muted, true, true}};
        if (!DrawPickerD2DTextBatch(dc, visibleItem, textCommands)) {
            DrawPickerGdiTextFallback(dc, textCommands);
        }
    }
    ReleaseDC(popupWindow, dc);
}

BOOL CALLBACK RefreshTrayMenuChevronOnThreadWindow(HWND window,
                                                    LPARAM parameter) {
    wchar_t className[32]{};
    if (IsWindowVisible(window) &&
        GetClassNameW(window, className, ARRAYSIZE(className)) &&
        wcscmp(className, L"#32768") == 0) {
        DrawTrayMenuChevronOverlay(window);
    }
    return TRUE;
}

LRESULT CALLBACK TrayMenuPopupSubclassProc(HWND window, UINT message,
                                            WPARAM wParam, LPARAM lParam,
                                            UINT_PTR subclassId,
                                            DWORD_PTR referenceData) {
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, TrayMenuPopupSubclassProc, subclassId);
        return DefSubclassProc(window, message, wParam, lParam);
    }

    const LRESULT result =
        DefSubclassProc(window, message, wParam, lParam);
    if (message == WM_PAINT) {
        DrawTrayMenuChevronOverlay(window);
    }
    return result;
}

void InvalidateBreadcrumbSegment(HWND hwnd, int segmentIndex) {
    if (!hwnd || segmentIndex < 0) {
        return;
    }
    for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
        if ((int)target.segmentIndex == segmentIndex) {
            RECT dirty = target.hoverRect;
            InflateRect(&dirty, 2, 1);
            RECT client{};
            GetClientRect(hwnd, &client);
            RECT clipped{};
            if (IntersectRect(&clipped, &dirty, &client)) {
                InvalidateRect(hwnd, &clipped, FALSE);
            }
            return;
        }
    }
}

LRESULT CALLBACK BreadcrumbMenuMouseHookProc(int code, WPARAM message,
                                               LPARAM lParam) {
    if (code >= 0 && (message == WM_LBUTTONDOWN ||
                      message == WM_LBUTTONUP)) {
        const auto* mouse = (const MOUSEHOOKSTRUCT*)lParam;
        RECT triggerRect{
            g_breadcrumbMenuDismissAnchor.x - 16,
            g_breadcrumbMenuDismissAnchor.y - 16,
            g_breadcrumbMenuDismissAnchor.x + 16,
            g_breadcrumbMenuDismissAnchor.y + 16};
        const bool cursorAtTrigger =
            mouse && PtInRect(&triggerRect, mouse->pt);

        // TrackPopupMenuEx exits on an outside mouse-down. Keep our thread
        // hook alive until the matching up so that release cannot reopen it.
        if (g_suppressedBreadcrumbClickSegment >= 0 &&
            message == WM_LBUTTONUP) {
            const bool releaseAtTrigger = cursorAtTrigger;
            g_suppressedBreadcrumbClickSegment = -1;
            g_suppressBreadcrumbClickUntil = 0;
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            if (releaseAtTrigger) {
                return 1;
            }
        }

        if (cursorAtTrigger && g_breadcrumbMenuDismissActive &&
            g_openBreadcrumbMenuSegment >= 0) {
            g_suppressedBreadcrumbClickSegment =
                g_openBreadcrumbMenuSegment;
            g_suppressBreadcrumbClickUntil = GetTickCount64() + 5000;
            EndMenu();
            if (message == WM_LBUTTONDOWN) {
                // Stop the native menu from dismissing on press and forwarding
                // the same click to the breadcrumb.
                return 1;
            }

            // If the hook first sees the release, consume it here.
            g_suppressedBreadcrumbClickSegment = -1;
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            return 1;
        }
    }
    return CallNextHookEx(g_breadcrumbMenuMouseHook, code, message, lParam);
}

void ShowBreadcrumbFolderMenu(size_t segmentIndex, POINT anchor) {
    if (segmentIndex >= g_breadcrumbSegments.size() ||
        !g_breadcrumbSegments[segmentIndex].isFolder) {
        return;
    }

    const std::vector<FolderOption> children =
        DirectImageFolders(g_breadcrumbSegments[segmentIndex].folderPath);
    if (children.empty()) {
        return;
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }

    for (size_t i = 0; i < children.size(); ++i) {
        MENUITEMINFOW menuItem{};
        menuItem.cbSize = sizeof(menuItem);
        menuItem.fMask = MIIM_FTYPE | MIIM_ID | MIIM_DATA;
        menuItem.fType = MFT_OWNERDRAW;
        menuItem.wID = (UINT)(i + 1);
        menuItem.dwItemData =
            (ULONG_PTR)children[i].name.c_str();
        InsertMenuItemW(menu, (UINT)i, TRUE, &menuItem);
    }

    MENUINFO menuInfo{};
    menuInfo.cbSize = sizeof(menuInfo);
    menuInfo.fMask = MIM_BACKGROUND;
    menuInfo.hbrBack = g_backgroundBrush;
    SetMenuInfo(menu, &menuInfo);

    g_openBreadcrumbMenuSegment = (int)segmentIndex;
    g_animatedBreadcrumbMenuSegment = (int)segmentIndex;
    g_breadcrumbChevronTargetAngle = 90.0f;
    g_breadcrumbMenuCursorEntered = false;
    SetTimer(g_pickerWindow, kBreadcrumbChevronAnimationTimer, 16, nullptr);
    InvalidateBreadcrumbSegment(g_folderLabel, (int)segmentIndex);
    UpdateWindow(g_folderLabel);

    SetForegroundWindow(g_pickerWindow);

    g_breadcrumbMenuDismissAnchor = anchor;
    g_breadcrumbMenuOutsideSince = 0;
    g_breadcrumbMenuDismissActive = true;
    SetTimer(g_pickerWindow, kBreadcrumbMenuDismissTimer, 16, nullptr);
    g_breadcrumbMenuMouseHook = SetWindowsHookExW(
        WH_MOUSE, BreadcrumbMenuMouseHookProc, nullptr, GetCurrentThreadId());

    const UINT selected = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
        anchor.x - 8, anchor.y + 16, g_pickerWindow, nullptr);

    if (g_breadcrumbMenuMouseHook &&
        g_suppressedBreadcrumbClickSegment < 0) {
        UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
        g_breadcrumbMenuMouseHook = nullptr;
    }
    KillTimer(g_pickerWindow, kBreadcrumbMenuDismissTimer);
    g_breadcrumbMenuDismissActive = false;
    g_breadcrumbMenuOutsideSince = 0;
    g_breadcrumbMenuCursorEntered = false;

    DestroyMenu(menu);
    g_openBreadcrumbMenuSegment = -1;
    g_animatedBreadcrumbMenuSegment = (int)segmentIndex;
    g_breadcrumbChevronTargetAngle = 0.0f;
    SetTimer(g_pickerWindow, kBreadcrumbChevronAnimationTimer, 16, nullptr);
    InvalidateBreadcrumbSegment(g_folderLabel, (int)segmentIndex);
    UpdateWindow(g_folderLabel);

    if (g_pickerCloseAfterBreadcrumbMenu && g_pickerWindow) {
        g_pickerCloseAfterBreadcrumbMenu = false;
        HidePickerWindow(g_pickerWindow);
    }

    if (selected > 0 && selected <= children.size()) {
        NavigateToFolder(children[selected - 1].path);
    }
}

// Search, breadcrumb state, and page controls

void UpdateFolderLabel() {
    if (!g_folderLabel) {
        return;
    }

    const std::wstring rootName = FolderDisplayName();
    g_hoverBreadcrumbSegment = -1;
    g_breadcrumbSegments.clear();
    g_breadcrumbHitTargets.clear();
    g_breadcrumbSegments.push_back({rootName, g_folder, true});
    if (!g_folder.empty() && g_selectedImage >= 0 &&
        g_selectedImage < (int)g_images.size()) {
        const std::wstring& imagePath = g_images[(size_t)g_selectedImage];
        std::wstring rootPath = TrimFolderSeparators(g_folder);
        size_t relativeStart = std::wstring::npos;
        if (imagePath.size() >= rootPath.size() &&
            CompareStringOrdinal(imagePath.c_str(), (int)rootPath.size(),
                                 rootPath.c_str(), (int)rootPath.size(), TRUE) ==
                CSTR_EQUAL) {
            relativeStart = rootPath.size();
            if (relativeStart < imagePath.size() &&
                (imagePath[relativeStart] == L'\\' ||
                 imagePath[relativeStart] == L'/')) {
                ++relativeStart;
            } else if (relativeStart < imagePath.size() &&
                       (rootPath.empty() ||
                        (rootPath.back() != L'\\' &&
                         rootPath.back() != L'/'))) {
                relativeStart = std::wstring::npos;
            }
        }

        if (relativeStart != std::wstring::npos &&
            relativeStart < imagePath.size()) {
            std::wstring parentPath = rootPath;
            size_t start = relativeStart;
            while (start < imagePath.size()) {
                const size_t separator = imagePath.find_first_of(L"\\/", start);
                const size_t finish = separator == std::wstring::npos
                                          ? imagePath.size()
                                          : separator;
                if (finish > start) {
                    const std::wstring component =
                        imagePath.substr(start, finish - start);
                    if (separator == std::wstring::npos) {
                        g_breadcrumbSegments.push_back({component, L"", false});
                    } else {
                        if (!parentPath.empty() && parentPath.back() != L'\\' &&
                            parentPath.back() != L'/') {
                            parentPath += L'\\';
                        }
                        parentPath += component;
                        g_breadcrumbSegments.push_back(
                            {component, parentPath, true});
                    }
                }
                if (separator == std::wstring::npos) {
                    break;
                }
                start = separator + 1;
            }
        }
    }

    std::wstring accessibleLabel;
    for (const BreadcrumbSegment& segment : g_breadcrumbSegments) {
        if (!accessibleLabel.empty()) {
            accessibleLabel += L" > ";
        }
        accessibleLabel += segment.label;
    }
    SendMessageW(g_folderLabel, WM_SETREDRAW, FALSE, 0);
    SetWindowTextW(g_folderLabel, accessibleLabel.c_str());
    SendMessageW(g_folderLabel, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_folderLabel, nullptr, FALSE);
}

size_t DisplayImageCount() {
    return g_visibleImageIndices.size();
}

size_t DisplayPositionForImageIndex(size_t image) {
    const size_t count = g_visibleImageIndices.size();
    if (!count) {
        return 0;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) {
        return count;
    }
    const size_t position = (size_t)std::distance(
        g_visibleImageIndices.begin(), found);
    const size_t anchor = g_viewAnchor % count;
    return position >= anchor ? position - anchor
                              : count - (anchor - position);
}

size_t GridImageIndexForSlot(size_t slot) {
    const size_t count = g_visibleImageIndices.size();
    if (!count) {
        return g_images.size();
    }
    const size_t rawPosition = g_gridScrollOffset + slot;
    if (count <= g_pageSize && rawPosition >= count) {
        return g_images.size();
    }
    const size_t displayPosition = rawPosition % count;
    return g_visibleImageIndices[(g_viewAnchor + displayPosition) % count];
}

double GridScrollFraction() {
    const size_t step = std::max<size_t>(1, GridScrollStep());
    const double whole = std::floor(g_gridScrollPosition / (double)step);
    return std::clamp(g_gridScrollPosition / (double)step - whole,
                      0.0, 1.0);
}

size_t GridVisibleSlotForImageIndex(size_t image) {
    const size_t count = DisplayImageCount();
    const size_t position = DisplayPositionForImageIndex(image);
    if (!count || position >= count) {
        return g_pageSize;
    }
    const size_t distance =
        (position + count - g_gridScrollOffset % count) % count;
    return distance < g_pageSize ? distance : g_pageSize;
}

size_t GridCachePageForSlot(size_t slot) {
    const size_t count = DisplayImageCount();
    if (!count) {
        return 0;
    }
    const size_t position = (g_gridScrollOffset + slot) % count;
    return position / std::max<size_t>(1, g_pageSize);
}

size_t GridCacheSlotForSlot(size_t slot) {
    const size_t count = DisplayImageCount();
    if (!count) {
        return 0;
    }
    const size_t position = (g_gridScrollOffset + slot) % count;
    return position % std::max<size_t>(1, g_pageSize);
}

size_t GridScrollStep() {
    if (g_hexagonGrid && g_fullscreenGrid) {
        // Honeycomb indices are column-major, with three cells per column.
        return 3;
    }
    return (size_t)std::max(1, g_fullscreenGrid
                                   ? g_fullscreenGridColumns
                                   : (int)kGridColumns);
}

size_t NormalizeGridScrollOffset(long long offset) {
    const size_t count = DisplayImageCount();
    if (!count) {
        return 0;
    }
    const long long modulus = (long long)count;
    return (size_t)((offset % modulus + modulus) % modulus);
}

void SetGridScrollOffset(long long offset) {
    g_gridScrollOffset = NormalizeGridScrollOffset(offset);
    g_gridScrollPosition = (double)g_gridScrollOffset;
    g_gridScrollTarget = g_gridScrollPosition;
    g_gridScrollLastTick = 0;
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kGridScrollAnimationTimer);
    }
    // Page numbers now identify decode-cache chunks only.
    g_page = g_gridScrollOffset / std::max<size_t>(1, g_pageSize);
}

bool EnsureGridImageVisible(size_t image) {
    if (g_carouselInterface || !DisplayImageCount()) {
        return false;
    }
    const size_t position = DisplayPositionForImageIndex(image);
    if (position >= DisplayImageCount()) {
        return false;
    }
    const size_t capacity = std::max<size_t>(1, g_pageSize);
    if (GridVisibleSlotForImageIndex(image) < capacity) {
        return false;
    }
    const size_t step = std::max<size_t>(1, GridScrollStep());
    const size_t firstNeeded = position >= capacity
        ? position - capacity + 1
        : 0;
    long long offset = (long long)(((firstNeeded + step - 1) / step) * step);
    if (NormalizeGridScrollOffset(offset) == g_gridScrollOffset) {
        offset += (long long)step;
    }
    SetGridScrollOffset(offset);
    return true;
}

void RebuildSearchResults(bool invalidateThumbnailGeneration,
                          bool selectFirstResult) {
    g_visibleImageIndices.clear();
    g_visibleImageIndices.reserve(g_images.size());
    for (size_t i = 0; i < g_images.size(); ++i) {
        const WCHAR* filename = PathFindFileNameW(g_images[i].c_str());
        if (g_searchQuery.empty() ||
            StrStrIW(filename, g_searchQuery.c_str())) {
            g_visibleImageIndices.push_back(i);
        }
    }

    if (selectFirstResult) {
        // Start a new search at its first match instead of retaining the
        // previous wallpaper selection, which may be far into the result set.
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (int)g_visibleImageIndices.front();
    } else if (g_selectedImage < 0 ||
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)g_selectedImage) == g_visibleImageIndices.end()) {
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (int)g_visibleImageIndices.front();
    }
    g_viewAnchor = 0;
    g_gridScrollOffset = 0;
    g_page = 0;
    if (g_selectedImage >= 0) {
        EnsureGridImageVisible((size_t)g_selectedImage);
    }
    if (g_carouselInterface) {
        ResetCarouselPosition();
    }
    if (invalidateThumbnailGeneration && !g_imageScanInProgress) {
        ++g_folderGeneration;
    }
    ClearThumbnailCache();
    RefreshList();
}

void SetSearchExpanded(bool expanded, WCHAR initialCharacter) {
    if (!g_searchEdit) {
        return;
    }
    const bool searchControlAvailable = !g_floatingControlPanel ||
                                        HasFloatingControlPanel();
    if (expanded && !searchControlAvailable) {
        return;
    }
    g_searchExpanded = expanded;
    ShowWindow(g_searchEdit,
               searchControlAvailable &&
                       (expanded || IsSearchOnlyFloatingPanel())
                   ? SW_SHOW : SW_HIDE);
    if (expanded && searchControlAvailable) {
        if (initialCharacter) {
            SetWindowTextW(g_searchEdit, std::wstring(1, initialCharacter).c_str());
            UpdateSearchFromEdit();
        }
        BringWindowToTop(g_searchEdit);
        SetFocus(g_searchEdit);
        SendMessageW(g_searchEdit, EM_SETSEL, MAXLONG, MAXLONG);
    } else {
        SetWindowTextW(g_searchEdit, L"");
        if (g_pickerWindow) {
            KillTimer(g_pickerWindow, kSearchFilterTimer);
        }
        g_pendingSearchQuery.clear();
        if (!g_searchQuery.empty()) {
            g_searchQuery.clear();
            RebuildSearchResults();
        }
        if (g_tiles[0] && IsWindowVisible(g_tiles[0])) {
            SetFocus(g_tiles[0]);
        } else if (g_pickerWindow) {
            SetFocus(g_pickerWindow);
        }
    }
    for (HWND tile : g_tiles) {
        if (tile) {
            InvalidateRect(tile, nullptr, FALSE);
        }
    }
    if (g_folderLabel) {
        InvalidateRect(g_folderLabel, nullptr, FALSE);
    }
}

void UpdateSearchFromEdit() {
    if (!g_searchEdit) {
        return;
    }
    const int length = GetWindowTextLengthW(g_searchEdit);
    std::wstring query((size_t)length + 1, L'\0');
    GetWindowTextW(g_searchEdit, query.data(), length + 1);
    query.resize((size_t)length);
    g_pendingSearchQuery = std::move(query);
    if (!g_pickerWindow || g_pendingSearchQuery == g_searchQuery) {
        if (g_pickerWindow) {
            KillTimer(g_pickerWindow, kSearchFilterTimer);
        }
        return;
    }
    KillTimer(g_pickerWindow, kSearchFilterTimer);
    if (!SetTimer(g_pickerWindow, kSearchFilterTimer,
                  kSearchFilterDelayMs, nullptr)) {
        ApplyPendingSearch();
    }
}

void ApplyPendingSearch() {
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kSearchFilterTimer);
    }
    if (g_pendingSearchQuery != g_searchQuery) {
        const bool selectFirstResult = !g_pendingSearchQuery.empty();
        // Keep the pending value in sync with the active query. Moving from
        // it leaves an empty string behind, which a later keyboard handoff
        // could mistake for a request to clear the search.
        g_searchQuery = g_pendingSearchQuery;
        RebuildSearchResults(true, selectFirstResult);
        if (g_searchEdit && IsWindowVisible(g_searchEdit)) {
            InvalidateRect(g_searchEdit, nullptr, FALSE);
        }
    }
}

LRESULT CALLBACK SearchEditSubclassProc(HWND hwnd, UINT message,
                                        WPARAM wParam, LPARAM lParam,
                                        UINT_PTR subclassId,
                                        DWORD_PTR referenceData) {
    if (message == WM_MOUSEMOVE || message == WM_MOUSELEAVE) {
        if (message == WM_MOUSEMOVE) {
            TRACKMOUSEEVENT track{};
            track.cbSize = sizeof(track);
            track.dwFlags = TME_LEAVE;
            track.hwndTrack = hwnd;
            TrackMouseEvent(&track);
        }

        bool hovered = false;
        if (g_folderLabel && IsWindowVisible(g_folderLabel)) {
            POINT cursor{};
            if (GetCursorPos(&cursor) && ScreenToClient(g_folderLabel, &cursor)) {
                hovered = PtInRect(&g_breadcrumbSearchButtonRect, cursor) != FALSE;
            }
        }
        if (hovered != g_searchButtonHovered) {
            g_searchButtonHovered = hovered;
            if (g_folderLabel) {
                InvalidateRect(g_folderLabel, nullptr, FALSE);
            }
        }
    }
    if (message == WM_LBUTTONDOWN) {
        // The edit is a child of the breadcrumb, so clicks over it never reach
        // BreadcrumbSubclassProc. Treat the entire field as one search target.
        if (!g_searchExpanded) {
            SetSearchExpanded(true);
        }
    }
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) &&
        HandlePickerUiHotkey((UINT)wParam)) {
        return 0;
    }
    if (message == WM_KEYDOWN) {
        if (wParam == VK_ESCAPE && g_quickEditActive) {
            TogglePickerQuickEdit();
            return 0;
        }
        if (g_quickEditActive) {
            return 0;
        }
        if (HandleSearchShortcut(wParam)) {
            return 0;
        }
        if (wParam == VK_ESCAPE) {
            SetSearchExpanded(false);
            return 0;
        }
        if (wParam == VK_RETURN) {
            // Enter only hands off to the results when the edit has a query.
            // With an empty field, don't apply the previously selected image.
            if (GetWindowTextLengthW(hwnd) > 0) {
                FocusSelectedResult();
            }
            return 0;
        }
        if (wParam == VK_TAB) {
            FocusSelectedResult();
            return 0;
        }
        if ((wParam == VK_UP || wParam == VK_DOWN) &&
            !(GetKeyState(VK_SHIFT) & 0x8000) &&
            !(GetKeyState(VK_CONTROL) & 0x8000)) {
            FocusSelectedResult();
            return 0;
        }
    }
    // TranslateMessage can still post these control characters after the
    // keydown handler moves focus. Swallow them so the edit control doesn't
    // beep or process them as input.
    if (message == WM_CHAR &&
        (wParam == VK_ESCAPE || wParam == VK_RETURN || wParam == VK_TAB)) {
        return 0;
    }
    if (message == WM_MOUSEWHEEL) {
        ScrollCollectionByWheel(-(double)GET_WHEEL_DELTA_WPARAM(wParam) /
                                WHEEL_DELTA);
        return 0;
    }
    const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
    if (message == WM_PAINT && IsWindowVisible(hwnd) &&
        GetWindowTextLengthW(hwnd) == 0) {
        HDC dc = GetDC(hwnd);
        if (dc) {
            RECT client{};
            GetClientRect(hwnd, &client);
            const LRESULT margins = SendMessageW(hwnd, EM_GETMARGINS, 0, 0);
            HFONT editFont = (HFONT)SendMessageW(hwnd, WM_GETFONT, 0, 0);
            HGDIOBJ previousFont = editFont
                ? SelectObject(dc, editFont) : nullptr;
            const int left = client.left + LOWORD(margins);
            const WCHAR prompt[] = L"Search wallpapers";
            // Let DirectWrite center the prompt in the complete edit client
            // area. Manually offsetting a metrics-sized rectangle here made
            // the prompt sit high after the field itself was made taller.
            RECT promptRect{left, client.top, client.right, client.bottom};
            if (HasFloatingControlPanel()) {
                // The native EDIT text sits a little above its visual center.
                // Its child window is shifted down to align typed text, so
                // keep the custom empty-state prompt centered on the frame.
                OffsetRect(&promptRect, 0, -kSearchEditNativeTextOffsetY);
            } else if (!g_fullscreenGrid && !g_carouselInterface) {
                // Compact Grid uses the control's native baseline directly;
                // nudge its custom prompt up to match the framed field.
                OffsetRect(&promptRect, 0, -kCompactSearchPromptOffsetY);
            }
            const COLORREF promptColor =
                GetFocus() == hwnd ? g_text : g_muted;
            const std::vector<PickerD2DTextCommand> commands{
                {prompt, promptRect, promptColor, false, false,
                 false, 0.0f, true}};
            if (!DrawPickerD2DTextBatch(dc, client, commands)) {
                // Retain a vertically centered GDI fallback if DirectWrite
                // is unavailable.
                const int saved = SaveDC(dc);
                IntersectClipRect(dc, client.left, client.top,
                                  client.right, client.bottom);
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, promptColor);
                RECT fallbackRect = client;
                fallbackRect.left = left;
                if (HasFloatingControlPanel()) {
                    OffsetRect(&fallbackRect, 0,
                               -kSearchEditNativeTextOffsetY);
                } else if (!g_fullscreenGrid && !g_carouselInterface) {
                    OffsetRect(&fallbackRect, 0,
                               -kCompactSearchPromptOffsetY);
                }
                DrawTextW(dc, prompt, -1, &fallbackRect,
                          DT_LEFT | DT_VCENTER | DT_SINGLELINE |
                              DT_NOPREFIX);
                if (saved) RestoreDC(dc, saved);
            }
            if (previousFont) SelectObject(dc, previousFont);
            ReleaseDC(hwnd, dc);
        }
    }
    if (message == WM_SETFOCUS || message == WM_KILLFOCUS) {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    if (message == WM_CHAR || message == WM_KEYDOWN ||
        message == WM_KEYUP || message == WM_SETTEXT ||
        message == WM_PASTE || message == WM_CUT || message == WM_CLEAR ||
        message == WM_UNDO) {
        // Let normal message processing finish, then repaint without erasing
        // the field or synchronously flashing it.
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    return result;
}

void UpdatePageLabel() {
    if (!g_pageLabel) {
        return;
    }
    const size_t count = DisplayImageCount();
    std::wstring label;
    if (g_images.empty()) {
        if (g_folder.empty()) {
            label = L"Choose a wallpaper folder to get started.";
        } else if (g_imageScanInProgress) {
            label = L"Scanning wallpaper folder...";
        } else if (g_folderUnavailable) {
            label = L"Folder unavailable or unreadable.";
        } else {
            label = L"No supported images found.";
        }
    } else if (count == 0 && !g_searchQuery.empty()) {
        label = L"No matching wallpapers.";
    } else {
        const int statusImage = !g_quickEditActive && !g_carouselInterface &&
                g_hoveredGridImage >= 0
            ? g_hoveredGridImage
            : g_selectedImage;
        const size_t position = statusImage >= 0
            ? DisplayPositionForImageIndex((size_t)statusImage) + 1
            : 0;
        label = std::to_wstring(position) + L" / " + std::to_wstring(count);
    }
    SetWindowTextW(g_pageLabel, label.c_str());
}

void EnsureHoneycombFocusAnimation() {
    if (!g_pickerWindow || !UsesHoneycombCanvas()) {
        return;
    }
    if (g_honeycombFocus.size() != g_images.size()) {
        g_honeycombFocus.assign(g_images.size(), 0.0f);
    }
    bool needsAnimation = false;
    for (size_t image = 0; image < g_honeycombFocus.size(); ++image) {
        const float goal = ((int)image == g_selectedImage ||
                            (int)image == g_hoveredGridImage) ? 1.0f : 0.0f;
        if (std::fabs(goal - g_honeycombFocus[image]) > 0.004f) {
            needsAnimation = true;
            break;
        }
    }
    if (!needsAnimation || g_honeycombFocusLastTick) {
        return;
    }
    g_honeycombFocusLastTick = GetTickCount64();
    if (!SetTimer(g_pickerWindow, kHoneycombFocusAnimationTimer, 16, nullptr)) {
        for (size_t image = 0; image < g_honeycombFocus.size(); ++image) {
            g_honeycombFocus[image] =
                ((int)image == g_selectedImage ||
                 (int)image == g_hoveredGridImage) ? 1.0f : 0.0f;
        }
        g_honeycombFocusLastTick = 0;
        if (g_carouselView) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
    }
}

void UpdateGridHover(int image) {
    if (!UsesGridCanvas() || image < 0 ||
        image >= (int)g_images.size() ||
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)image) == g_visibleImageIndices.end()) {
        image = -1;
    }
    if (g_hoveredGridImage == image) {
        return;
    }
    g_hoveredGridImage = image;
    EnsureHoneycombFocusAnimation();
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
    UpdatePageLabel();
}

void UpdateCarouselHover(int image) {
    if (!g_carouselInterface || image < 0 ||
        image >= (int)g_images.size() ||
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)image) == g_visibleImageIndices.end()) {
        image = -1;
    }
    if (g_hoveredCarouselImage == image) {
        return;
    }
    g_hoveredCarouselImage = image;
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
}

bool IsPageInList(const std::vector<size_t>& pages, size_t page) {
    return std::find(pages.begin(), pages.end(), page) != pages.end();
}

std::vector<size_t> DesiredThumbnailPages() {
    std::vector<size_t> pages;
    const size_t count = DisplayImageCount();
    const size_t pageCount = (count + g_pageSize - 1) / g_pageSize;
    if (!pageCount) {
        return pages;
    }

    if (g_carouselInterface) {
        pages.push_back(g_page);
        if (pageCount > 1 && kThumbnailCachePages > 1) {
            pages.push_back((g_page + 1) % pageCount);
        }
        if (pageCount > 2 && kThumbnailCachePages > 2) {
            pages.push_back((g_page + pageCount - 1) % pageCount);
        }
        return pages;
    }

    const size_t scrollStep = std::max<size_t>(1, GridScrollStep());
    const size_t pageSize = std::max<size_t>(1, g_pageSize);
    const size_t visibleSpan = std::min(count, pageSize + scrollStep);
    const size_t offset = g_gridScrollOffset % count;
    const auto addPage = [&pages](size_t position) {
        const size_t page = position / std::max<size_t>(1, g_pageSize);
        if (!IsPageInList(pages, page)) {
            pages.push_back(page);
        }
    };
    for (size_t slot = 0; slot < visibleSpan; ++slot) {
        addPage((offset + slot) % count);
    }
    for (size_t distance = 0;
         pages.size() < kThumbnailCachePages && distance < count;
         ++distance) {
        const size_t position = g_gridScrollDirection >= 0
            ? (offset + visibleSpan + distance) % count
            : (offset + count - 1 - distance % count) % count;
        addPage(position);
    }
    return pages;
}

void DestroyCachedPage(CachedThumbnailPage& page) {
    page.d2dBitmaps.clear();
    for (HBITMAP bitmap : page.bitmaps) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
    }
    page.bitmaps.clear();
}

void ClearThumbnailCache() {
    for (CachedThumbnailPage& page : g_thumbnailCache) {
        DestroyCachedPage(page);
    }
    g_thumbnailCache.clear();
}

void SetPageCapacity(size_t pageCapacity) {
    pageCapacity = std::clamp<size_t>(pageCapacity, 1, kMaxPageSize);
    if (g_pageSize == pageCapacity) {
        return;
    }

    g_pageSize = pageCapacity;
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kGridScrollAnimationTimer);
    }
    ++g_folderGeneration;
    ClearThumbnailCache();

    g_page = 0;
    g_gridScrollOffset = 0;
    g_gridScrollPosition = 0.0;
    g_gridScrollTarget = 0.0;
    g_gridScrollLastTick = 0;
    g_hoveredGridImage = -1;
    g_hoveredCarouselImage = -1;
    if (g_selectedImage >= 0 && !g_visibleImageIndices.empty()) {
        const auto selected = std::find(g_visibleImageIndices.begin(),
                                        g_visibleImageIndices.end(),
                                        (size_t)g_selectedImage);
        if (selected != g_visibleImageIndices.end()) {
            const size_t position = (size_t)std::distance(
                g_visibleImageIndices.begin(), selected);
            const size_t count = g_visibleImageIndices.size();
            const size_t anchor = g_viewAnchor % count;
            const size_t offset = position >= anchor
                                      ? position - anchor
                                      : count - (anchor - position);
            if (g_carouselInterface) {
                g_page = offset / g_pageSize;
            } else {
                EnsureGridImageVisible((size_t)g_selectedImage);
            }
        }
    }
}

const CachedThumbnailPage::ImageMetadata* CachedImageMetadata(
    size_t page, size_t slot) {
    for (const CachedThumbnailPage& cached : g_thumbnailCache) {
        if (cached.page == page && slot < cached.metadata.size()) {
            return &cached.metadata[slot];
        }
    }
    return nullptr;
}

bool HasCachedPage(size_t page) {
    return std::any_of(g_thumbnailCache.begin(), g_thumbnailCache.end(),
                       [page](const CachedThumbnailPage& cached) {
                           return cached.page == page;
                       });
}

bool HasPendingPage(size_t page) {
    return std::any_of(
        g_pendingThumbnailPages.begin(), g_pendingThumbnailPages.end(),
        [page](const PendingThumbnailPage& pending) {
            return pending.generation == g_folderGeneration.load() &&
                   pending.page == page;
        });
}

size_t ImageIndexForPageSlot(size_t page, size_t slot) {
    const size_t count = g_visibleImageIndices.size();
    const size_t displayPosition = page * g_pageSize + slot;
    if (!count || displayPosition >= count) {
        return g_images.size();
    }
    return g_visibleImageIndices[(g_viewAnchor + displayPosition) % count];
}

size_t PageForImageIndex(size_t image) {
    if (g_visibleImageIndices.empty()) {
        return 0;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) return 0;
    const size_t position = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    const size_t count = g_visibleImageIndices.size();
    const size_t anchor = g_viewAnchor % count;
    const size_t offset = position >= anchor ? position - anchor
                                             : count - (anchor - position);
    return offset / g_pageSize;
}

size_t SlotForImageIndex(size_t image) {
    if (g_visibleImageIndices.empty()) {
        return 0;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) return 0;
    const size_t position = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    const size_t count = g_visibleImageIndices.size();
    const size_t anchor = g_viewAnchor % count;
    const size_t offset = position >= anchor ? position - anchor
                                             : count - (anchor - position);
    return offset % g_pageSize;
}

void SetViewAnchor(size_t image) {
    if (g_visibleImageIndices.empty()) {
        g_viewAnchor = 0;
        g_page = 0;
        g_gridScrollOffset = 0;
        return;
    }
    const auto found = std::find(g_visibleImageIndices.begin(),
                                 g_visibleImageIndices.end(), image);
    if (found == g_visibleImageIndices.end()) {
        g_viewAnchor = 0;
        g_page = 0;
        g_gridScrollOffset = 0;
        return;
    }
    const size_t anchor = (size_t)std::distance(g_visibleImageIndices.begin(), found);
    if (anchor != g_viewAnchor) {
        g_viewAnchor = anchor;
        // Cached page numbers now refer to a different sequence of images.
        ++g_folderGeneration;
        ClearThumbnailCache();
    }
    g_page = 0;
    g_gridScrollOffset = 0;
    g_gridScrollPosition = 0.0;
    g_gridScrollTarget = 0.0;
    g_gridScrollLastTick = 0;
    g_hoveredGridImage = -1;
    g_hoveredCarouselImage = -1;
    if (g_pickerWindow) KillTimer(g_pickerWindow, kGridScrollAnimationTimer);
}

size_t CurrentGenerationPendingCount() {
    return (size_t)std::count_if(
        g_pendingThumbnailPages.begin(), g_pendingThumbnailPages.end(),
        [](const PendingThumbnailPage& pending) {
            return pending.generation == g_folderGeneration.load();
        });
}

void PruneThumbnailCache(const std::vector<size_t>& desiredPages) {
    for (auto it = g_thumbnailCache.begin(); it != g_thumbnailCache.end();) {
        if (!IsPageInList(desiredPages, it->page)) {
            DestroyCachedPage(*it);
            it = g_thumbnailCache.erase(it);
        } else {
            ++it;
        }
    }
}

bool StartThumbnailPageLoad(size_t page) {
    if (g_visibleImageIndices.empty()) {
        return false;
    }
    std::vector<std::wstring> paths;
    paths.reserve(g_pageSize);
    for (size_t slot = 0; slot < g_pageSize; ++slot) {
        const size_t image = ImageIndexForPageSlot(page, slot);
        paths.push_back(image < g_images.size() ? g_images[image]
                                                : std::wstring());
    }
    auto* job = new ThumbnailPageJob{g_hostWindow, g_folderGeneration.load(), page,
                                     std::move(paths)};
    g_pendingThumbnailPages.push_back({g_folderGeneration.load(), page});
    if (!StartBackgroundThread(ThumbnailPageThreadProc, job)) {
        g_pendingThumbnailPages.pop_back();
        delete job;
        return false;
    }
    return true;
}

void ScheduleThumbnailWindow() {
    if (g_imageScanInProgress || g_visibleImageIndices.empty() || !g_hostWindow) {
        return;
    }
    const std::vector<size_t> desiredPages = DesiredThumbnailPages();
    PruneThumbnailCache(desiredPages);
    size_t pending = CurrentGenerationPendingCount();
    for (size_t page : desiredPages) {
        if (HasCachedPage(page) || HasPendingPage(page)) {
            continue;
        }
        if (pending >= kMaxThumbnailWorkers) {
            break;
        }
        if (StartThumbnailPageLoad(page)) {
            ++pending;
        }
    }
}

void RefreshList() {
    if (!g_tiles[0]) {
        return;
    }
    if (g_carouselInterface) {
        g_page = g_selectedImage >= 0
                     ? PageForImageIndex((size_t)g_selectedImage)
                     : 0;
        ScheduleThumbnailWindow();
        UpdateFolderLabel();
        UpdatePageLabel();
        if (g_carouselView) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        return;
    }
    if (UsesGridCanvas()) {
        if (UsesHoneycombCanvas()) {
            EnsureHoneycombFocusAnimation();
        }
        SetGridScrollOffset((long long)g_gridScrollOffset);
        ScheduleThumbnailWindow();
        for (HWND tile : g_tiles) {
            if (tile) {
                ShowWindow(tile, SW_HIDE);
            }
        }
        UpdateFolderLabel();
        UpdatePageLabel();
        if (g_carouselView) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        return;
    }
    SetGridScrollOffset(g_gridScrollOffset);
    ScheduleThumbnailWindow();
    UpdateFolderLabel();
    UpdatePageLabel();
}

void InvalidateVisibleThumbnailPage(size_t page) {
    if (g_carouselInterface) {
        if (g_carouselView &&
            IsPageInList(DesiredThumbnailPages(), page)) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        return;
    }
    if (UsesGridCanvas()) {
        if (IsPageInList(DesiredThumbnailPages(), page) && g_carouselView) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        return;
    }
    if (g_carouselView && IsPageInList(DesiredThumbnailPages(), page)) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
}

void RestartSlideshowCountdown() {
    if (!g_hostWindow) return;
    KillTimer(g_hostWindow, kWallpaperSlideshowTimer);
    g_slideshowDeadline = 0;
    if (!g_slideshowEnabled || g_folder.empty() || g_shuttingDown.load()) return;

    const UINT interval = kSlideshowIntervals[g_slideshowInterval].minutes * 60000u;
    g_slideshowDeadline = GetTickCount64() + interval;
    if (!SetTimer(g_hostWindow, kWallpaperSlideshowTimer, interval, nullptr)) {
        g_slideshowDeadline = 0;
        Wh_Log(L"Unable to start the wallpaper slideshow timer");
    }
}

void StartImageScan() {
    RestartSlideshowCountdown();
    const std::uint64_t generation = ++g_folderGeneration;
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kSearchFilterTimer);
        KillTimer(g_pickerWindow, kGridScrollAnimationTimer);
    }
    g_images.clear();
    g_visibleImageIndices.clear();
    g_searchQuery.clear();
    g_pendingSearchQuery.clear();
    g_searchExpanded = false;
    if (g_searchEdit) {
        SetWindowTextW(g_searchEdit, L"");
        ShowWindow(g_searchEdit, SW_HIDE);
    }
    g_viewAnchor = 0;
    g_page = 0;
    g_gridScrollOffset = 0;
    g_gridScrollPosition = 0.0;
    g_gridScrollTarget = 0.0;
    g_gridScrollLastTick = 0;
    g_hoveredGridImage = -1;
    g_hoveredCarouselImage = -1;
    g_selectedImage = -1;
    g_currentImage = -1;
    g_folderUnavailable = false;
    g_imageScanInProgress = false;
    ClearThumbnailCache();

    if (g_folder.empty()) {
        RefreshList();
        return;
    }

    g_imageScanInProgress = true;
    UpdateFolderLabel();
    UpdatePageLabel();
    RefreshList();

    auto* job = new ImageScanJob{g_hostWindow, g_folder, generation};
    if (!StartBackgroundThread(ImageListThreadProc, job)) {
        delete job;
        g_imageScanInProgress = false;
        g_folderUnavailable = true;
        Wh_Log(L"Could not start wallpaper scan for '%ls'",
               g_folder.c_str());
        UpdatePageLabel();
    }
}

// Folder selection, image decoding, and thumbnail loading

bool PickFolder(HWND owner, std::wstring* result) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    winrt::com_ptr<IFileDialog> dialog;
    bool picked = false;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(dialog.put())))) {
        DWORD options = 0;
        dialog->GetOptions(&options);
        dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
        dialog->SetTitle(L"Choose your wallpaper folder");
        winrt::com_ptr<IShellItem> item;
        PWSTR path = nullptr;
        if (SUCCEEDED(dialog->Show(owner)) &&
            SUCCEEDED(dialog->GetResult(item.put())) &&
            SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
            *result = path;
            CoTaskMemFree(path);
            picked = true;
        }
    }
    dialog = nullptr;
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return picked;
}

struct WallpaperRenderPlan {
    UINT scaledWidth;
    UINT scaledHeight;
    WICRect crop;
    D2D1_RECT_F destination;
};

winrt::com_ptr<IWICBitmapSource> ReadOrientedFrame(
    IWICImagingFactory* factory,
    PCWSTR path) {
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(factory->CreateDecoderFromFilename(
            path, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
            decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put()))) {
        return nullptr;
    }

    auto pixels = frame.as<IWICBitmapSource>();
    winrt::com_ptr<IWICMetadataQueryReader> metadata;
    PROPVARIANT orientation;
    PropVariantInit(&orientation);
    const bool hasOrientation =
        SUCCEEDED(frame->GetMetadataQueryReader(metadata.put())) &&
        SUCCEEDED(metadata->GetMetadataByName(
            L"/app1/ifd/{ushort=274}", &orientation)) &&
        orientation.vt == VT_UI2;

    WICBitmapTransformOptions rotation = WICBitmapTransformRotate0;
    if (hasOrientation) {
        switch (orientation.uiVal) {
            case 3:
                rotation = WICBitmapTransformRotate180;
                break;
            case 6:
                rotation = WICBitmapTransformRotate90;
                break;
            case 8:
                rotation = WICBitmapTransformRotate270;
                break;
        }
    }
    PropVariantClear(&orientation);

    if (rotation != WICBitmapTransformRotate0) {
        winrt::com_ptr<IWICBitmapFlipRotator> rotated;
        if (SUCCEEDED(factory->CreateBitmapFlipRotator(rotated.put())) &&
            SUCCEEDED(rotated->Initialize(pixels.get(), rotation))) {
            pixels = rotated.as<IWICBitmapSource>();
        }
    }
    return pixels;
}

bool MakeWallpaperRenderPlan(UINT sourceWidth,
                             UINT sourceHeight,
                             SIZE monitorSize,
                             DESKTOP_WALLPAPER_POSITION position,
                             WallpaperRenderPlan* plan) {
    if (!sourceWidth || !sourceHeight || monitorSize.cx <= 0 ||
        monitorSize.cy <= 0 || !plan) {
        return false;
    }

    const double horizontalScale = (double)monitorSize.cx / sourceWidth;
    const double verticalScale = (double)monitorSize.cy / sourceHeight;
    const double coverScale = std::max(horizontalScale, verticalScale);
    const double containScale = std::min(horizontalScale, verticalScale);
    UINT outputWidth = sourceWidth;
    UINT outputHeight = sourceHeight;

    if (position == DWPOS_FIT) {
        outputWidth = std::max<UINT>(
            1, (UINT)std::lround(sourceWidth * containScale));
        outputHeight = std::max<UINT>(
            1, (UINT)std::lround(sourceHeight * containScale));
    } else if (position == DWPOS_STRETCH) {
        outputWidth = (UINT)monitorSize.cx;
        outputHeight = (UINT)monitorSize.cy;
    } else if (position != DWPOS_CENTER && position != DWPOS_TILE) {
        outputWidth = std::max<UINT>(
            (UINT)monitorSize.cx,
            (UINT)std::ceil(sourceWidth * coverScale));
        outputHeight = std::max<UINT>(
            (UINT)monitorSize.cy,
            (UINT)std::ceil(sourceHeight * coverScale));
    }

    const UINT visibleWidth = std::min<UINT>(outputWidth, monitorSize.cx);
    const UINT visibleHeight = std::min<UINT>(outputHeight, monitorSize.cy);
    const bool cover = position == DWPOS_FILL || position == DWPOS_SPAN;
    const INT cropTop = (INT)std::lround(
        (outputHeight - visibleHeight) / (cover ? 3.0 : 2.0));
    plan->scaledWidth = outputWidth;
    plan->scaledHeight = outputHeight;
    plan->crop = {(INT)(outputWidth - visibleWidth) / 2, cropTop,
                  (INT)visibleWidth, (INT)visibleHeight};

    const float left = (monitorSize.cx - (float)visibleWidth) * 0.5f;
    const float top = (monitorSize.cy - (float)visibleHeight) * 0.5f;
    plan->destination = {left, top, left + visibleWidth, top + visibleHeight};
    return true;
}

winrt::com_ptr<IWICBitmapSource> CreateDisplayBitmap(
    IWICImagingFactory* factory,
    IWICBitmapSource* source,
    const WallpaperRenderPlan& plan) {
    winrt::com_ptr<IWICBitmapScaler> scaled;
    winrt::com_ptr<IWICBitmapClipper> visible;
    winrt::com_ptr<IWICFormatConverter> premultiplied;
    const HRESULT scaleCreated = factory->CreateBitmapScaler(scaled.put());
    if (FAILED(scaleCreated) ||
        FAILED(scaled->Initialize(source, plan.scaledWidth,
                                  plan.scaledHeight,
                                  WICBitmapInterpolationModeFant))) {
        return nullptr;
    }
    const HRESULT clipCreated = factory->CreateBitmapClipper(visible.put());
    if (FAILED(clipCreated) ||
        FAILED(visible->Initialize(scaled.get(), &plan.crop))) {
        return nullptr;
    }
    if (FAILED(factory->CreateFormatConverter(premultiplied.put())) ||
        FAILED(premultiplied->Initialize(
            visible.get(), GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0,
            WICBitmapPaletteTypeMedianCut))) {
        return nullptr;
    }
    return premultiplied.as<IWICBitmapSource>();
}

HBITMAP CreateThumbnailBitmap(
    IWICImagingFactory* factory, PCWSTR path,
    CachedThumbnailPage::ImageMetadata* metadata) {
    auto oriented = ReadOrientedFrame(factory, path);
    if (!oriented) {
        return nullptr;
    }

    UINT sourceWidth = 0;
    UINT sourceHeight = 0;
    if (FAILED(oriented->GetSize(&sourceWidth, &sourceHeight)) ||
        !sourceWidth || !sourceHeight ||
        sourceWidth > (UINT)std::numeric_limits<LONG>::max() ||
        sourceHeight > (UINT)std::numeric_limits<LONG>::max()) {
        return nullptr;
    }
    if (metadata) {
        metadata->width = sourceWidth;
        metadata->height = sourceHeight;
    }

    const double targetAspect = (double)kThumbnailWidth / kThumbnailHeight;
    const double sourceAspect = (double)sourceWidth / sourceHeight;
    WICRect crop{0, 0, (INT)sourceWidth, (INT)sourceHeight};
    if (sourceAspect > targetAspect) {
        crop.Width = std::max<INT>(
            1, (INT)std::floor(sourceHeight * targetAspect));
        crop.X = ((INT)sourceWidth - crop.Width) / 2;
    } else if (sourceAspect < targetAspect) {
        crop.Height = std::max<INT>(
            1, (INT)std::floor(sourceWidth / targetAspect));
        crop.Y = ((INT)sourceHeight - crop.Height) / 2;
    }

    winrt::com_ptr<IWICBitmapClipper> clipper;
    winrt::com_ptr<IWICBitmapScaler> scaler;
    winrt::com_ptr<IWICFormatConverter> converter;
    if (FAILED(factory->CreateBitmapClipper(clipper.put())) ||
        FAILED(clipper->Initialize(oriented.get(), &crop)) ||
        FAILED(factory->CreateBitmapScaler(scaler.put())) ||
        FAILED(scaler->Initialize(clipper.get(), kThumbnailWidth,
                                 kThumbnailHeight,
                                 WICBitmapInterpolationModeFant)) ||
        FAILED(factory->CreateFormatConverter(converter.put())) ||
        FAILED(converter->Initialize(
            scaler.get(), GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0,
            WICBitmapPaletteTypeMedianCut))) {
        return nullptr;
    }

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = (LONG)kThumbnailWidth;
    info.bmiHeader.biHeight = -(LONG)kThumbnailHeight;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP bitmap = screen
        ? CreateDIBSection(screen, &info, DIB_RGB_COLORS, &pixels, nullptr, 0)
        : nullptr;
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    if (!bitmap || !pixels ||
        FAILED(converter->CopyPixels(
            nullptr, kThumbnailWidth * 4,
            kThumbnailWidth * kThumbnailHeight * 4,
            (BYTE*)pixels))) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
        return nullptr;
    }
    return bitmap;
}

// Decode, orient, size, crop, and normalize a file into a monitor-ready frame.
winrt::com_ptr<IWICBitmapSource> LoadWallpaperPicture(
    IWICImagingFactory* factory,
    PCWSTR path,
    SIZE monitorSize,
    DESKTOP_WALLPAPER_POSITION position,
    D2D1_RECT_F* destination) {
    auto oriented = ReadOrientedFrame(factory, path);
    if (!oriented) {
        return nullptr;
    }

    UINT sourceWidth = 0;
    UINT sourceHeight = 0;
    if (FAILED(oriented->GetSize(&sourceWidth, &sourceHeight))) {
        return nullptr;
    }
    WallpaperRenderPlan plan{};
    if (!MakeWallpaperRenderPlan(sourceWidth, sourceHeight, monitorSize,
                                 position, &plan)) {
        return nullptr;
    }

    auto displayFrame = CreateDisplayBitmap(factory, oriented.get(), plan);
    if (displayFrame && destination) {
        *destination = plan.destination;
    }
    return displayFrame;
}

DESKTOP_WALLPAPER_POSITION GetWallpaperPosition(
    WallpaperTarget target, WallpaperFit fit) {
    if (target == WallpaperTarget::Span) {
        return DWPOS_SPAN;
    }
    switch (fit) {
        case WallpaperFit::Fit: return DWPOS_FIT;
        case WallpaperFit::Stretch: return DWPOS_STRETCH;
        case WallpaperFit::Tile: return DWPOS_TILE;
        case WallpaperFit::Center: return DWPOS_CENTER;
        case WallpaperFit::Fill:
        default: return DWPOS_FILL;
    }
}

BOOL CALLBACK CollectWallpaperMonitorRect(HMONITOR monitor, HDC, LPRECT,
                                          LPARAM parameter) {
    auto* rectangles = reinterpret_cast<std::vector<RECT>*>(parameter);
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfoW(monitor, &info)) {
        rectangles->push_back(info.rcMonitor);
    }
    return TRUE;
}

bool GetWallpaperMonitorRects(std::vector<RECT>* rectangles) {
    if (!rectangles) {
        return false;
    }
    rectangles->clear();
    EnumDisplayMonitors(nullptr, nullptr, CollectWallpaperMonitorRect,
                        reinterpret_cast<LPARAM>(rectangles));
    return !rectangles->empty();
}

bool GetVirtualDesktopBounds(RECT* bounds) {
    std::vector<RECT> monitors;
    if (!bounds || !GetWallpaperMonitorRects(&monitors)) {
        return false;
    }
    *bounds = monitors.front();
    for (size_t i = 1; i < monitors.size(); ++i) {
        bounds->left = std::min(bounds->left, monitors[i].left);
        bounds->top = std::min(bounds->top, monitors[i].top);
        bounds->right = std::max(bounds->right, monitors[i].right);
        bounds->bottom = std::max(bounds->bottom, monitors[i].bottom);
    }
    return bounds->right > bounds->left && bounds->bottom > bounds->top;
}

winrt::com_ptr<IWICBitmapSource> LoadWallpaperForAllMonitors(
    IWICImagingFactory* factory, PCWSTR path, const RECT& virtualBounds,
    WallpaperFit fit, COLORREF backgroundColor) {
    const int width = virtualBounds.right - virtualBounds.left;
    const int height = virtualBounds.bottom - virtualBounds.top;
    constexpr std::uint64_t kMaxCompositePixels = 40000000;
    if (!factory || !path || width <= 0 || height <= 0 ||
        (std::uint64_t)width * (std::uint64_t)height >
            kMaxCompositePixels) {
        return nullptr;
    }

    std::vector<RECT> monitors;
    if (!GetWallpaperMonitorRects(&monitors)) {
        return nullptr;
    }

    winrt::com_ptr<IWICBitmap> composite;
    if (FAILED(factory->CreateBitmap(
            (UINT)width, (UINT)height, GUID_WICPixelFormat32bppPBGRA,
            WICBitmapCacheOnLoad, composite.put()))) {
        return nullptr;
    }
    const WICRect lockRect{0, 0, width, height};
    winrt::com_ptr<IWICBitmapLock> compositeLock;
    if (FAILED(composite->Lock(&lockRect, WICBitmapLockWrite,
                               compositeLock.put()))) {
        return nullptr;
    }
    UINT compositeStride = 0;
    UINT compositeBufferSize = 0;
    BYTE* compositePixels = nullptr;
    if (FAILED(compositeLock->GetStride(&compositeStride)) ||
        FAILED(compositeLock->GetDataPointer(&compositeBufferSize,
                                             &compositePixels)) ||
        !compositePixels || compositeStride < (UINT)width * 4 ||
        compositeBufferSize < compositeStride * (UINT)height) {
        return nullptr;
    }

    const BYTE blue = GetBValue(backgroundColor);
    const BYTE green = GetGValue(backgroundColor);
    const BYTE red = GetRValue(backgroundColor);
    for (int y = 0; y < height; ++y) {
        BYTE* row = compositePixels + (size_t)y * compositeStride;
        for (int x = 0; x < width; ++x) {
            row[x * 4 + 0] = blue;
            row[x * 4 + 1] = green;
            row[x * 4 + 2] = red;
            row[x * 4 + 3] = 255;
        }
    }

    const DESKTOP_WALLPAPER_POSITION position =
        GetWallpaperPosition(WallpaperTarget::AllMonitors, fit);
    for (const RECT& monitor : monitors) {
        const SIZE monitorSize{monitor.right - monitor.left,
                               monitor.bottom - monitor.top};
        D2D1_RECT_F displayRect{};
        auto frame = LoadWallpaperPicture(factory, path, monitorSize,
                                          position, &displayRect);
        if (!frame) {
            return nullptr;
        }
        UINT frameWidth = 0;
        UINT frameHeight = 0;
        if (FAILED(frame->GetSize(&frameWidth, &frameHeight)) ||
            !frameWidth || !frameHeight) {
            return nullptr;
        }
        const UINT frameStride = frameWidth * 4;
        std::vector<BYTE> framePixels((size_t)frameStride * frameHeight);
        if (FAILED(frame->CopyPixels(nullptr, frameStride,
                                     (UINT)framePixels.size(),
                                     framePixels.data()))) {
            return nullptr;
        }

        const int destinationX = monitor.left - virtualBounds.left +
                                 (int)std::lround(displayRect.left);
        const int destinationY = monitor.top - virtualBounds.top +
                                 (int)std::lround(displayRect.top);
        for (UINT y = 0; y < frameHeight; ++y) {
            const int targetY = destinationY + (int)y;
            if (targetY < 0 || targetY >= height) {
                continue;
            }
            const int sourceX = std::max(0, -destinationX);
            const int targetX = std::max(0, destinationX);
            const UINT copyWidth = (UINT)std::max(
                0, std::min((int)frameWidth - sourceX, width - targetX));
            if (!copyWidth) {
                continue;
            }
            std::memcpy(compositePixels + (size_t)targetY * compositeStride +
                            (size_t)targetX * 4,
                        framePixels.data() + (size_t)y * frameStride +
                            (size_t)sourceX * 4,
                        (size_t)copyWidth * 4);
        }
    }

    return composite.as<IWICBitmapSource>();
}

bool SetWallpaperPosition(WallpaperTarget target, WallpaperFit fit) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(com) && com != RPC_E_CHANGED_MODE) {
        return false;
    }
    bool result = false;
    winrt::com_ptr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.put())))) {
        result = SUCCEEDED(
            wallpaper->SetPosition(GetWallpaperPosition(target, fit)));
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return result;
}

bool SetWallpaperForTarget(const RECT& monitor, PCWSTR path,
                           WallpaperTarget target, WallpaperFit fit) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(com) && com != RPC_E_CHANGED_MODE) {
        return false;
    }
    bool result = false;
    winrt::com_ptr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.put())))) {
        const bool positionSet = SUCCEEDED(
            wallpaper->SetPosition(GetWallpaperPosition(target, fit)));
        if (positionSet && target != WallpaperTarget::MonitorUnderCursor) {
            result = SUCCEEDED(wallpaper->SetWallpaper(nullptr, path));
        } else if (positionSet) {
            UINT count = 0;
            if (SUCCEEDED(wallpaper->GetMonitorDevicePathCount(&count))) {
                for (UINT i = 0; i < count; ++i) {
                    PWSTR id = nullptr;
                    RECT rect{};
                    const HRESULT gotId =
                        wallpaper->GetMonitorDevicePathAt(i, &id);
                    const bool matched = SUCCEEDED(gotId) && id &&
                        SUCCEEDED(wallpaper->GetMonitorRECT(id, &rect)) &&
                        EqualRect(&rect, &monitor);
                    if (matched) {
                        result = SUCCEEDED(wallpaper->SetWallpaper(id, path));
                        CoTaskMemFree(id);
                        break;
                    }
                    if (id) {
                        CoTaskMemFree(id);
                    }
                }
                if (!result && count == 1) {
                    result = SUCCEEDED(wallpaper->SetWallpaper(nullptr, path));
                }
            }
        }
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return result;
}

bool IsWallpaperAlreadySet(const RECT& monitor, PCWSTR path) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(com) && com != RPC_E_CHANGED_MODE) {
        return false;
    }
    bool matches = false;
    winrt::com_ptr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.put())))) {
        UINT count = 0;
        if (SUCCEEDED(wallpaper->GetMonitorDevicePathCount(&count))) {
            for (UINT i = 0; i < count; ++i) {
                PWSTR id = nullptr;
                RECT rect{};
                const HRESULT gotId = wallpaper->GetMonitorDevicePathAt(i, &id);
                const bool found = SUCCEEDED(gotId) && id &&
                    SUCCEEDED(wallpaper->GetMonitorRECT(id, &rect)) &&
                    EqualRect(&rect, &monitor);
                if (found) {
                    PWSTR current = nullptr;
                    if (SUCCEEDED(wallpaper->GetWallpaper(id, &current)) &&
                        current) {
                        matches = CompareStringOrdinal(current, -1, path, -1,
                                                       TRUE) == CSTR_EQUAL;
                        CoTaskMemFree(current);
                    }
                    CoTaskMemFree(id);
                    break;
                }
                if (id) {
                    CoTaskMemFree(id);
                }
            }
            if (!matches && count == 1) {
                PWSTR current = nullptr;
                if (SUCCEEDED(wallpaper->GetWallpaper(nullptr, &current)) &&
                    current) {
                    matches = CompareStringOrdinal(current, -1, path, -1,
                                                   TRUE) == CSTR_EQUAL;
                    CoTaskMemFree(current);
                }
            }
        }
    }
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return matches;
}

class WallpaperCanvas {
   public:
    bool Create(ID2D1Factory* factory) {
        const auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96, 96);
        if (FAILED(factory->CreateDCRenderTarget(&properties, target.put()))) {
            return false;
        }
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        dc = CreateCompatibleDC(nullptr);
        return dc != nullptr;
    }

    bool Begin(SIZE size) {
        if (!dc || size.cx <= 0 || size.cy <= 0) {
            return false;
        }
        if (bitmap && (size.cx != bitmapSize.cx || size.cy != bitmapSize.cy)) {
            SelectObject(dc, oldBitmap);
            DeleteObject(bitmap);
            bitmap = nullptr;
            oldBitmap = nullptr;
        }
        if (!bitmap) {
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(info.bmiHeader);
            info.bmiHeader.biWidth = size.cx;
            info.bmiHeader.biHeight = -size.cy;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits,
                                      nullptr, 0);
            if (!bitmap) {
                return false;
            }
            oldBitmap = SelectObject(dc, bitmap);
            bitmapSize = size;
        }
        drawSize = size;
        const RECT bounds{0, 0, size.cx, size.cy};
        if (FAILED(target->BindDC(dc, &bounds))) {
            return false;
        }
        target->BeginDraw();
        target->SetTransform(D2D1::Matrix3x2F::Identity());
        target->Clear(D2D1::ColorF(0, 0, 0, 0));
        return true;
    }

    bool Present(HWND window, POINT position) {
        if (FAILED(target->EndDraw())) {
            return false;
        }
        POINT source{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        return UpdateLayeredWindow(window, nullptr, &position, &drawSize,
                                   dc, &source, 0, &blend, ULW_ALPHA) != FALSE;
    }

    void SetAlpha(HWND window, POINT position, BYTE alpha) {
        if (!dc || !bitmap) {
            return;
        }
        POINT source{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(window, nullptr, &position, &drawSize,
                            dc, &source, 0, &blend, ULW_ALPHA);
    }

    void Destroy() {
        target = nullptr;
        if (dc) {
            if (oldBitmap) {
                SelectObject(dc, oldBitmap);
            }
            DeleteDC(dc);
            dc = nullptr;
        }
        if (bitmap) {
            DeleteObject(bitmap);
            bitmap = nullptr;
        }
        oldBitmap = nullptr;
    }

    winrt::com_ptr<ID2D1DCRenderTarget> target;

   private:
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    SIZE bitmapSize{};
    SIZE drawSize{};
};

// Wallpaper placement and animated transitions

void PlaceWallpaperOverlay(HWND window) {
    HWND progman = FindWindowW(L"Progman", nullptr);
    HWND above = progman ? GetWindow(progman, GW_HWNDPREV) : nullptr;
    for (int i = 0; above && i < 1000 &&
                    (above == window || !IsWindowVisible(above)); ++i) {
        above = GetWindow(above, GW_HWNDPREV);
    }
    const bool topmost =
        above && (GetWindowLongPtrW(above, GWL_EXSTYLE) & WS_EX_TOPMOST);
    const HWND insertAfter =
        !progman ? HWND_BOTTOM : (above && !topmost ? above : HWND_TOP);
    SetWindowPos(window, insertAfter, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

struct WallpaperChange {
    HWND notifyWindow;
    int imageIndex;
    std::wstring path;
    RECT monitor;
    WallpaperTransition transition;
    POINT origin;
    int wipeDirection;
    std::uint32_t dissolveSeed;
    int splitRevealDirection;
    WallpaperTarget target;
    WallpaperFit fit;
};

void PublishWallpaperRequest(const WallpaperChange& change) {
    AcquireSRWLockExclusive(&g_wallpaperRequestLock);
    g_latestWallpaperRequest.imageIndex = change.imageIndex;
    g_latestWallpaperRequest.path = change.path;
    g_latestWallpaperRequest.origin = change.origin;
    g_latestWallpaperRequest.transition = change.transition;
    g_latestWallpaperRequest.wipeDirection = change.wipeDirection;
    g_latestWallpaperRequest.dissolveSeed = change.dissolveSeed;
    g_latestWallpaperRequest.splitRevealDirection = change.splitRevealDirection;
    g_latestWallpaperRequest.target = change.target;
    g_latestWallpaperRequest.fit = change.fit;
    g_latestWallpaperRequest.monitor = change.monitor;
    g_latestWallpaperRequest.generation++;
    ReleaseSRWLockExclusive(&g_wallpaperRequestLock);
}

WallpaperTargetRequest ReadWallpaperRequest() {
    AcquireSRWLockShared(&g_wallpaperRequestLock);
    WallpaperTargetRequest result = g_latestWallpaperRequest;
    ReleaseSRWLockShared(&g_wallpaperRequestLock);
    return result;
}

float EaseWallpaperProgress(double elapsedSeconds, double durationSeconds) {
    if (durationSeconds <= 0.0) {
        return 1.0f;
    }
    const double linear = std::clamp(elapsedSeconds / durationSeconds, 0.0, 1.0);
    const double eased = linear < 0.5
                             ? 4.0 * linear * linear * linear
                             : 1.0 - std::pow(2.0 - 2.0 * linear, 3.0) / 2.0;
    return (float)eased;
}

std::uint32_t DissolveNoise(std::uint32_t x, std::uint32_t y,
                            std::uint32_t seed) {
    std::uint32_t value = seed + x * 0x9E3779B9u + y * 0x85EBCA6Bu;
    value ^= value >> 16;
    value *= 0x7FEB352Du;
    value ^= value >> 15;
    value *= 0x846CA68Bu;
    value ^= value >> 16;
    return value;
}

void DrawWallpaperTransitionFrame(ID2D1Factory* geometryFactory,
                                  ID2D1RenderTarget* target,
                                  ID2D1Bitmap* bitmap,
                                  ID2D1Bitmap* blurredBitmap,
                                  const D2D1_RECT_F& pictureRect,
                                  SIZE monitorSize,
                                  POINT origin,
                                  COLORREF background,
                                  WallpaperTransition transition,
                                  int wipeDirection,
                                  std::uint32_t dissolveSeed,
                                  int splitRevealDirection,
                                  float progress,
                                  ID2D1Bitmap* baseBitmap = nullptr,
                                  const D2D1_RECT_F* basePictureRect = nullptr) {
    const float width = (float)monitorSize.cx;
    const float height = (float)monitorSize.cy;
    const D2D1_RECT_F viewport{0, 0, width, height};
    const float originX = (float)origin.x;
    const float originY = (float)origin.y;
    const float circleReach =
        std::hypot(std::max(originX, width - originX),
                   std::max(originY, height - originY));

    winrt::com_ptr<ID2D1SolidColorBrush> backgroundBrush;
    target->CreateSolidColorBrush(
        D2D1::ColorF(GetRValue(background) / 255.0f,
                     GetGValue(background) / 255.0f,
                     GetBValue(background) / 255.0f, 1.0f),
        backgroundBrush.put());

    if (baseBitmap && basePictureRect) {
        target->DrawBitmap(baseBitmap, basePictureRect, 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }

    auto paint = [&](float x, float opacity) {
        if (backgroundBrush) {
            backgroundBrush->SetOpacity(opacity);
            target->FillRectangle({x, 0, x + width, height},
                                  backgroundBrush.get());
        }
        const D2D1_RECT_F destination{
            pictureRect.left + x, pictureRect.top,
            pictureRect.right + x, pictureRect.bottom};
        target->DrawBitmap(bitmap, &destination, opacity,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    };

    switch (transition) {
        case WallpaperTransition::None:
            paint(0, 1.0f);
            return;
        case WallpaperTransition::Iris: {
            winrt::com_ptr<ID2D1EllipseGeometry> aperture;
            winrt::com_ptr<ID2D1Layer> mask;
            const D2D1_POINT_2F center{originX, originY};
            if (SUCCEEDED(geometryFactory->CreateEllipseGeometry(
                    D2D1::Ellipse(center, circleReach * progress,
                                  circleReach * progress),
                    aperture.put())) &&
                SUCCEEDED(target->CreateLayer(nullptr, mask.put()))) {
                target->PushLayer(D2D1::LayerParameters(viewport,
                                                        aperture.get()),
                                  mask.get());
                paint(0, 1.0f);
                target->PopLayer();
            }
            return;
        }
        case WallpaperTransition::IrisClose: {
            if (progress <= 0.0f) {
                return;
            }
            if (progress >= 1.0f) {
                paint(0, 1.0f);
                return;
            }

            const float radius = circleReach * (1.0f - progress);
            winrt::com_ptr<ID2D1RectangleGeometry> screen;
            winrt::com_ptr<ID2D1EllipseGeometry> aperture;
            winrt::com_ptr<ID2D1GeometryGroup> reveal;
            winrt::com_ptr<ID2D1Layer> mask;
            if (SUCCEEDED(geometryFactory->CreateRectangleGeometry(
                    viewport, screen.put())) &&
                SUCCEEDED(geometryFactory->CreateEllipseGeometry(
                    D2D1::Ellipse({originX, originY}, radius, radius),
                    aperture.put()))) {
                ID2D1Geometry* shapes[]{screen.get(), aperture.get()};
                if (SUCCEEDED(geometryFactory->CreateGeometryGroup(
                        D2D1_FILL_MODE_ALTERNATE, shapes, 2, reveal.put())) &&
                    SUCCEEDED(target->CreateLayer(nullptr, mask.put()))) {
                    target->PushLayer(D2D1::LayerParameters(viewport,
                                                            reveal.get()),
                                      mask.get());
                    paint(0, 1.0f);
                    target->PopLayer();
                    return;
                }
            }
            paint(0, progress);
            return;
        }
        case WallpaperTransition::Wave: {
            if (progress <= 0.0f) {
                return;
            }
            if (progress >= 1.0f) {
                paint(0, 1.0f);
                return;
            }

            constexpr float tau = 6.28318530718f;
            constexpr int segments = 64;
            const float amplitude = std::min(width, height) * 0.035f;
            const bool vertical = wipeDirection >= 2;
            const bool reverse = (wipeDirection & 1) != 0;
            const float travel = vertical ? height : width;
            const float breadth = vertical ? width : height;
            const float sweep = (travel + 2.0f * amplitude) * progress -
                                amplitude;
            const float start = -2.0f * amplitude;
            auto wavePoint = [&](float along, float across) -> D2D1_POINT_2F {
                const float axis = reverse ? travel - along : along;
                return vertical ? D2D1_POINT_2F{across, axis}
                                : D2D1_POINT_2F{axis, across};
            };
            winrt::com_ptr<ID2D1PathGeometry> aperture;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            winrt::com_ptr<ID2D1Layer> mask;
            if (SUCCEEDED(geometryFactory->CreatePathGeometry(aperture.put())) &&
                SUCCEEDED(aperture->Open(sink.put()))) {
                sink->BeginFigure(wavePoint(start, 0), D2D1_FIGURE_BEGIN_FILLED);
                for (int i = 0; i <= segments; ++i) {
                    const float fraction = (float)i / segments;
                    const float edge = sweep + amplitude *
                        std::sin(tau * (fraction * 1.5f - progress));
                    sink->AddLine(wavePoint(edge, breadth * fraction));
                }
                sink->AddLine(wavePoint(start, breadth));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                if (SUCCEEDED(sink->Close()) &&
                    SUCCEEDED(target->CreateLayer(nullptr, mask.put()))) {
                    target->PushLayer(D2D1::LayerParameters(viewport,
                                                            aperture.get()),
                                      mask.get());
                    paint(0, 1.0f);
                    target->PopLayer();
                    return;
                }
            }
            paint(0, progress);
            return;
        }
        case WallpaperTransition::Slide:
            paint((1.0f - progress) * width,
                  0.4f + 0.6f * progress);
            return;
        case WallpaperTransition::Zoom: {
            const float scale = 1.12f - 0.12f * progress;
            target->SetTransform(D2D1::Matrix3x2F::Scale(
                scale, scale, {width * 0.5f, height * 0.5f}));
            paint(0, progress);
            target->SetTransform(D2D1::Matrix3x2F::Identity());
            return;
        }
        case WallpaperTransition::Wipe: {
            D2D1_RECT_F revealed{};
            switch (wipeDirection & 3) {
                case 0:
                    revealed = {0, 0, width * progress, height};
                    break;
                case 1:
                    revealed = {width * (1.0f - progress), 0, width, height};
                    break;
                case 2:
                    revealed = {0, 0, width, height * progress};
                    break;
                default:
                    revealed = {0, height * (1.0f - progress), width, height};
                    break;
            }
            target->PushAxisAlignedClip(revealed,
                                        D2D1_ANTIALIAS_MODE_ALIASED);
            paint(0, 1.0f);
            target->PopAxisAlignedClip();
            return;
        }
        case WallpaperTransition::Dissolve: {
            constexpr std::uint32_t columns = 40;
            constexpr std::uint32_t rows = 23;
            const float cellWidth = width / columns;
            const float cellHeight = height / rows;
            const float threshold = progress;
            for (std::uint32_t y = 0; y < rows; ++y) {
                for (std::uint32_t x = 0; x < columns; ++x) {
                    const float noise = (float)DissolveNoise(x, y, dissolveSeed) /
                                        4294967296.0f;
                    if (noise >= threshold) {
                        continue;
                    }
                    const D2D1_RECT_F cell{
                        x * cellWidth, y * cellHeight,
                        std::min(width, (x + 1) * cellWidth),
                        std::min(height, (y + 1) * cellHeight)};
                    target->PushAxisAlignedClip(cell,
                                                D2D1_ANTIALIAS_MODE_ALIASED);
                    paint(0, 1.0f);
                    target->PopAxisAlignedClip();
                }
            }
            return;
        }
        case WallpaperTransition::SplitReveal: {
            if ((splitRevealDirection & 3) == 0 ||
                (splitRevealDirection & 3) == 1) {
                D2D1_RECT_F revealed{};
                if ((splitRevealDirection & 3) == 0) {
                    const float halfWidth = width * progress * 0.5f;
                    revealed = {width * 0.5f - halfWidth, 0,
                                width * 0.5f + halfWidth, height};
                } else {
                    const float halfHeight = height * progress * 0.5f;
                    revealed = {0, height * 0.5f - halfHeight,
                                width, height * 0.5f + halfHeight};
                }
                target->PushAxisAlignedClip(revealed,
                                            D2D1_ANTIALIAS_MODE_ALIASED);
                paint(0, 1.0f);
                target->PopAxisAlignedClip();
                return;
            }

            // Diagonal modes reveal a centered band around the selected
            // corner-to-corner diagonal, expanding symmetrically outward.
            std::vector<D2D1_POINT_2F> polygon{
                {0, 0}, {width, 0}, {width, height}, {0, height}};
            const bool diagonalSlash = (splitRevealDirection & 3) == 3;
            const float a = 1.0f / width;
            const float b = diagonalSlash ? 1.0f / height : -1.0f / height;
            const float c = diagonalSlash ? -1.0f : 0.0f;
            auto clipHalfPlane = [&](float normalX, float normalY,
                                     float offset) {
                if (polygon.empty()) {
                    return;
                }
                std::vector<D2D1_POINT_2F> clipped;
                clipped.reserve(polygon.size() + 2);
                auto distance = [&](const D2D1_POINT_2F& point) {
                    return normalX * point.x + normalY * point.y + offset;
                };
                D2D1_POINT_2F previous = polygon.back();
                float previousDistance = distance(previous);
                bool previousInside = previousDistance <= progress;
                for (const D2D1_POINT_2F& current : polygon) {
                    const float currentDistance = distance(current);
                    const bool currentInside = currentDistance <= progress;
                    if (currentInside != previousInside) {
                        const float denominator =
                            previousDistance - currentDistance;
                        if (denominator != 0.0f) {
                            const float fraction =
                                (previousDistance - progress) / denominator;
                            clipped.push_back({
                                previous.x +
                                    (current.x - previous.x) * fraction,
                                previous.y +
                                    (current.y - previous.y) * fraction});
                        }
                    }
                    if (currentInside) {
                        clipped.push_back(current);
                    }
                    previous = current;
                    previousDistance = currentDistance;
                    previousInside = currentInside;
                }
                polygon = std::move(clipped);
            };
            clipHalfPlane(a, b, c);
            clipHalfPlane(-a, -b, -c);
            if (polygon.size() < 3) {
                return;
            }

            winrt::com_ptr<ID2D1PathGeometry> aperture;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            winrt::com_ptr<ID2D1Layer> mask;
            if (SUCCEEDED(geometryFactory->CreatePathGeometry(aperture.put())) &&
                SUCCEEDED(aperture->Open(sink.put()))) {
                sink->BeginFigure(polygon.front(), D2D1_FIGURE_BEGIN_FILLED);
                sink->AddLines(polygon.data() + 1,
                               (UINT)polygon.size() - 1);
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                if (SUCCEEDED(sink->Close()) &&
                    SUCCEEDED(target->CreateLayer(nullptr, mask.put()))) {
                    target->PushLayer(D2D1::LayerParameters(viewport,
                                                            aperture.get()),
                                      mask.get());
                    paint(0, 1.0f);
                    target->PopLayer();
                }
            }
            return;
        }
        case WallpaperTransition::BlurFade:
            if (!blurredBitmap) {
                paint(0, progress);
                return;
            }
            if (backgroundBrush) {
                backgroundBrush->SetOpacity(progress);
                target->FillRectangle(viewport, backgroundBrush.get());
            }
            target->DrawBitmap(blurredBitmap, &pictureRect, progress,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            target->DrawBitmap(bitmap, &pictureRect,
                               progress * progress,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            return;
        case WallpaperTransition::Fade:
        default:
            paint(0, progress);
            return;
    }
}
void SleepPumpingMessages(DWORD durationMs) {
    const ULONGLONG deadline = GetTickCount64() + durationMs;
    while (true) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            return;
        }

        const DWORD remainingMs = (DWORD)(deadline - now);
        const DWORD waitResult = MsgWaitForMultipleObjectsEx(
            0, nullptr, remainingMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waitResult == WAIT_FAILED) {
            Sleep(remainingMs);
            return;
        }

        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                PostQuitMessage((int)message.wParam);
                return;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
}

DWORD WINAPI WallpaperChangeThreadProc(void* parameter) {
    std::unique_ptr<WallpaperChange> change((WallpaperChange*)parameter);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool applied = false;
    const SIZE size{change->monitor.right - change->monitor.left,
                    change->monitor.bottom - change->monitor.top};
    const POINT position{change->monitor.left, change->monitor.top};
    DESKTOP_WALLPAPER_POSITION wallpaperPosition = DWPOS_FILL;
    COLORREF backgroundColor = RGB(0, 0, 0);
    winrt::com_ptr<IDesktopWallpaper> wallpaper;
    if (SUCCEEDED(CoCreateInstance(CLSID_DesktopWallpaper, nullptr, CLSCTX_ALL,
                                   IID_PPV_ARGS(wallpaper.put())))) {
        wallpaper->GetPosition(&wallpaperPosition);
        wallpaper->GetBackgroundColor(&backgroundColor);
    }

    double duration = 0.7;
    D2D1_RECT_F pictureRect{};
    D2D1_RECT_F basePictureRect{};
    winrt::com_ptr<IWICImagingFactory> wic;
    winrt::com_ptr<ID2D1Factory> factory;
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    winrt::com_ptr<ID2D1Bitmap> blurredBitmap;
    winrt::com_ptr<ID2D1Bitmap> baseBitmap;
    WallpaperCanvas canvas;
    HWND overlay = nullptr;
    bool shown = false;

    if (size.cx > 0 && size.cy > 0 &&
        SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(wic.put()))) &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                    factory.put())) &&
        canvas.Create(factory.get())) {
        overlay = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE,
            L"STATIC", nullptr, WS_POPUP, 0, 0, 0, 0,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (overlay) {
            SetPropW(overlay, L"NonRudeHWND", (HANDLE)TRUE);
        }
    }

    WallpaperTargetRequest target = ReadWallpaperRequest();
    if (target.generation == 0) {
        target.imageIndex = change->imageIndex;
        target.path = change->path;
        target.origin = change->origin;
        target.transition = change->transition;
        target.wipeDirection = change->wipeDirection;
        target.dissolveSeed = change->dissolveSeed;
        target.splitRevealDirection = change->splitRevealDirection;
        target.target = change->target;
        target.fit = change->fit;
        target.monitor = change->monitor;
    }
    duration = target.transition == WallpaperTransition::None ? 0.0 : 0.7;

    auto loadTarget = [&](const WallpaperTargetRequest& request,
                          winrt::com_ptr<ID2D1Bitmap>* loadedBitmap,
                          winrt::com_ptr<ID2D1Bitmap>* loadedBlurred,
                          D2D1_RECT_F* loadedRect) -> bool {
        if (!wic || !canvas.target || !loadedBitmap || !loadedBlurred ||
            !loadedRect) {
            return false;
        }
        winrt::com_ptr<IWICBitmapSource> picture;
        if (request.target == WallpaperTarget::AllMonitors) {
            picture = LoadWallpaperForAllMonitors(
                wic.get(), request.path.c_str(), request.monitor,
                request.fit, backgroundColor);
            *loadedRect = {0, 0, (float)size.cx, (float)size.cy};
        } else {
            picture = LoadWallpaperPicture(
                wic.get(), request.path.c_str(), size, wallpaperPosition,
                loadedRect);
        }
        if (!picture || !canvas.Begin(size)) {
            return false;
        }
        const HRESULT bitmapResult = canvas.target->CreateBitmapFromWicBitmap(
            picture.get(), nullptr, loadedBitmap->put());
        if (SUCCEEDED(bitmapResult) &&
            request.transition == WallpaperTransition::BlurFade) {
            UINT sourceWidth = 0;
            UINT sourceHeight = 0;
            winrt::com_ptr<IWICBitmapScaler> blurScaler;
            if (SUCCEEDED(picture->GetSize(&sourceWidth, &sourceHeight)) &&
                SUCCEEDED(wic->CreateBitmapScaler(blurScaler.put())) &&
                SUCCEEDED(blurScaler->Initialize(
                    picture.get(), std::max<UINT>(1, sourceWidth / 12),
                    std::max<UINT>(1, sourceHeight / 12),
                    WICBitmapInterpolationModeFant))) {
                canvas.target->CreateBitmapFromWicBitmap(
                    blurScaler.get(), nullptr, loadedBlurred->put());
            }
        }
        const HRESULT endResult = canvas.target->EndDraw();
        return SUCCEEDED(bitmapResult) && SUCCEEDED(endResult) &&
               loadedBitmap->get() != nullptr;
    };

    if (overlay && !loadTarget(target, &bitmap, &blurredBitmap, &pictureRect)) {
        RemovePropW(overlay, L"NonRudeHWND");
        DestroyWindow(overlay);
        overlay = nullptr;
    }

    if (overlay && bitmap) {
        float progressBase = 0.0f;
        double segmentStart = (double)GetTickCount64() / 1000.0;
        bool wallpaperCommitted = false;
        bool finished = false;

        while (!finished) {
            // Keep one overlay alive and retarget it in place. Before the
            // wallpaper is committed, preserve the current reveal progress;
            // after a commit, use the last destination as the visual base.
            float progress = progressBase;
            for (;;) {
                WallpaperTargetRequest latest = ReadWallpaperRequest();
                if (latest.generation != target.generation &&
                    !latest.path.empty()) {
                    winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                    winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                    D2D1_RECT_F nextRect{};
                    if (loadTarget(latest, &nextBitmap, &nextBlurred,
                                   &nextRect)) {
                        if (wallpaperCommitted || progress >= 0.999f) {
                            baseBitmap = bitmap;
                            basePictureRect = pictureRect;
                            progressBase = 0.0f;
                        } else {
                            progressBase = progress;
                        }
                        duration = latest.transition == WallpaperTransition::None
                                       ? 0.0 : 0.7;
                        target = std::move(latest);
                        bitmap = std::move(nextBitmap);
                        blurredBitmap = std::move(nextBlurred);
                        pictureRect = nextRect;
                        segmentStart = (double)GetTickCount64() / 1000.0;
                        progress = progressBase;
                    } else {
                        // Keep the last renderable destination if the newly
                        // selected file cannot be decoded.
                        target = std::move(latest);
                    }
                }

                const double now = (double)GetTickCount64() / 1000.0;
                const float segment = EaseWallpaperProgress(
                    now - segmentStart, duration);
                progress = progressBase + (1.0f - progressBase) * segment;
                if (!canvas.Begin(size)) {
                    break;
                }
                DrawWallpaperTransitionFrame(
                    factory.get(), canvas.target.get(), bitmap.get(),
                    blurredBitmap.get(), pictureRect, size,
                    {target.origin.x - change->monitor.left,
                     target.origin.y - change->monitor.top},
                    backgroundColor, target.transition, target.wipeDirection,
                    target.dissolveSeed, target.splitRevealDirection, progress,
                    baseBitmap.get(), baseBitmap ? &basePictureRect : nullptr);
                if (!canvas.Present(overlay, position)) {
                    break;
                }
                if (!shown) {
                    ShowWindow(overlay, SW_SHOWNOACTIVATE);
                    PlaceWallpaperOverlay(overlay);
                    shown = true;
                }
                if (progress >= 1.0f) {
                    break;
                }
                SleepPumpingMessages(16);
            }

            if (!shown || !bitmap) {
                break;
            }

            // A click can land on the final frame before the wallpaper API
            // call. Turn the completed frame into the base of the next effect.
            WallpaperTargetRequest latest = ReadWallpaperRequest();
            if (latest.generation != target.generation && !latest.path.empty()) {
                baseBitmap = bitmap;
                basePictureRect = pictureRect;
                winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                D2D1_RECT_F nextRect{};
                if (loadTarget(latest, &nextBitmap, &nextBlurred, &nextRect)) {
                    duration = latest.transition == WallpaperTransition::None
                                   ? 0.0 : 0.7;
                    target = std::move(latest);
                    bitmap = std::move(nextBitmap);
                    blurredBitmap = std::move(nextBlurred);
                    pictureRect = nextRect;
                    progressBase = 0.0f;
                    segmentStart = (double)GetTickCount64() / 1000.0;
                    continue;
                }
                target = std::move(latest);
            }

            // Keep the overlay capturable while Windows applies the wallpaper.
            // WDA_EXCLUDEFROMCAPTURE made OBS record the still-visible desktop
            // underneath this overlay, exposing the previous wallpaper.
            DwmFlush();
            applied = SetWallpaperForTarget(change->monitor,
                                             target.path.c_str(),
                                             target.target, target.fit);
            wallpaperCommitted = applied;

            if (target.transition == WallpaperTransition::None) {
                latest = ReadWallpaperRequest();
                if (latest.generation != target.generation &&
                    !latest.path.empty()) {
                    winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                    winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                    D2D1_RECT_F nextRect{};
                    if (loadTarget(latest, &nextBitmap, &nextBlurred,
                                   &nextRect)) {
                        baseBitmap = bitmap;
                        basePictureRect = pictureRect;
                        duration = latest.transition == WallpaperTransition::None
                                       ? 0.0 : 0.7;
                        target = std::move(latest);
                        bitmap = std::move(nextBitmap);
                        blurredBitmap = std::move(nextBlurred);
                        pictureRect = nextRect;
                        progressBase = 0.0f;
                        segmentStart = (double)GetTickCount64() / 1000.0;
                        continue;
                    }
                }
                finished = true;
                continue;
            }

            bool retargeted = false;
            const ULONGLONG settleStart = GetTickCount64();
            while (applied && GetTickCount64() - settleStart < 650) {
                SleepPumpingMessages(25);
                latest = ReadWallpaperRequest();
                if (latest.generation != target.generation &&
                    !latest.path.empty()) {
                    winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                    winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                    D2D1_RECT_F nextRect{};
                    if (loadTarget(latest, &nextBitmap, &nextBlurred,
                                   &nextRect)) {
                        baseBitmap = bitmap;
                        basePictureRect = pictureRect;
                        duration = latest.transition == WallpaperTransition::None
                                       ? 0.0 : 0.7;
                        target = std::move(latest);
                        bitmap = std::move(nextBitmap);
                        blurredBitmap = std::move(nextBlurred);
                        pictureRect = nextRect;
                        progressBase = 0.0f;
                        segmentStart = (double)GetTickCount64() / 1000.0;
                        retargeted = true;
                        break;
                    }
                }
            }
            if (retargeted) {
                continue;
            }
            DwmFlush();

            // Fade the final effect away. If a new request arrives during the
            // fade, restore full overlay opacity and retarget over the image
            // that Windows has just committed.
            bool restart = false;
            for (int step = 8; step >= 0; --step) {
                latest = ReadWallpaperRequest();
                if (latest.generation != target.generation &&
                    !latest.path.empty()) {
                    winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                    winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                    D2D1_RECT_F nextRect{};
                    if (loadTarget(latest, &nextBitmap, &nextBlurred,
                                   &nextRect)) {
                        baseBitmap = bitmap;
                        basePictureRect = pictureRect;
                        duration = latest.transition == WallpaperTransition::None
                                       ? 0.0 : 0.7;
                        target = std::move(latest);
                        bitmap = std::move(nextBitmap);
                        blurredBitmap = std::move(nextBlurred);
                        pictureRect = nextRect;
                        progressBase = 0.0f;
                        segmentStart = (double)GetTickCount64() / 1000.0;
                        restart = true;
                        break;
                    }
                    target = std::move(latest);
                }
                canvas.SetAlpha(overlay, position,
                                (BYTE)(step * 255 / 8));
                SleepPumpingMessages(25);
            }
            if (restart) {
                continue;
            }

            latest = ReadWallpaperRequest();
            if (latest.generation != target.generation && !latest.path.empty()) {
                // Close the small race between the last fade frame and exit.
                winrt::com_ptr<ID2D1Bitmap> nextBitmap;
                winrt::com_ptr<ID2D1Bitmap> nextBlurred;
                D2D1_RECT_F nextRect{};
                if (loadTarget(latest, &nextBitmap, &nextBlurred, &nextRect)) {
                    baseBitmap = bitmap;
                    basePictureRect = pictureRect;
                    duration = latest.transition == WallpaperTransition::None
                                   ? 0.0 : 0.7;
                    bitmap = std::move(nextBitmap);
                    blurredBitmap = std::move(nextBlurred);
                    pictureRect = nextRect;
                    target = std::move(latest);
                    progressBase = 0.0f;
                    segmentStart = (double)GetTickCount64() / 1000.0;
                    continue;
                }
                target = std::move(latest);
            }
            finished = true;
        }
    } else {
        // Rendering setup failed: apply the most recent request directly.
        target = ReadWallpaperRequest();
        applied = SetWallpaperForTarget(change->monitor, target.path.c_str(),
                                         target.target, target.fit);
    }

    if (overlay) {
        RemovePropW(overlay, L"NonRudeHWND");
        DestroyWindow(overlay);
    }
    blurredBitmap = nullptr;
    baseBitmap = nullptr;
    bitmap = nullptr;
    canvas.Destroy();
    canvas.target = nullptr;
    factory = nullptr;
    wic = nullptr;
    wallpaper = nullptr;
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    PostMessageW(change->notifyWindow, kWallpaperChangeDone,
                 (WPARAM)target.imageIndex, applied ? 1 : 0);
    return 0;
}

WallpaperTransition ChooseWallpaperTransition() {
    static std::mt19937 random(
        (unsigned)GetTickCount() ^ (unsigned)(uintptr_t)&g_wallpaperThread);
    static std::vector<int> randomTransitionBag;
    if (g_transitionMode == -1) {
        randomTransitionBag.clear();
        return WallpaperTransition::None;
    }
    if (g_transitionMode >= 0 && g_transitionMode != 8 &&
        g_transitionMode <= (int)WallpaperTransition::Wave) {
        randomTransitionBag.clear();
        g_lastRandomTransition = g_transitionMode;
        return (WallpaperTransition)g_transitionMode;
    }

    if (randomTransitionBag.empty()) {
        for (int transition = 0; transition <= (int)WallpaperTransition::Wave;
             ++transition) {
            if (transition != (int)WallpaperTransition::None) {
                randomTransitionBag.push_back(transition);
            }
        }
        std::shuffle(randomTransitionBag.begin(), randomTransitionBag.end(),
                     random);
        if (randomTransitionBag.size() > 1 &&
            randomTransitionBag.back() == g_lastRandomTransition) {
            const int previous = g_lastRandomTransition;
            const auto alternative = std::find_if(
                randomTransitionBag.begin(), randomTransitionBag.end() - 1,
                [previous](int transition) { return transition != previous; });
            if (alternative != randomTransitionBag.end() - 1) {
                std::iter_swap(alternative, randomTransitionBag.end() - 1);
            }
        }
    }

    const int choice = randomTransitionBag.back();
    randomTransitionBag.pop_back();
    g_lastRandomTransition = choice;
    return (WallpaperTransition)choice;
}
class ScopedDpiAwarenessContext {
   public:
    explicit ScopedDpiAwarenessContext(DPI_AWARENESS_CONTEXT context)
        : previous_(SetThreadDpiAwarenessContext(context)) {}

    ~ScopedDpiAwarenessContext() {
        if (previous_) {
            SetThreadDpiAwarenessContext(previous_);
        }
    }

    ScopedDpiAwarenessContext(const ScopedDpiAwarenessContext&) = delete;
    ScopedDpiAwarenessContext& operator=(
        const ScopedDpiAwarenessContext&) = delete;

   private:
    DPI_AWARENESS_CONTEXT previous_;
};

void StartWallpaperChange(int image) {
    if (g_shuttingDown.load() || image < 0 || image >= (int)g_images.size() ||
        !g_hostWindow) {
        return;
    }
    // Monitor rectangles and cursor coordinates passed to the transition
    // worker must remain in physical pixels, despite the UI thread's
    // DPI-virtualized context used to scale the picker.
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    POINT cursor{};
    GetCursorPos(&cursor);
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        Wh_Log(L"Could not identify target monitor for '%ls'",
               g_images[image].c_str());
        return;
    }

    RECT animationRect = info.rcMonitor;
    if (g_wallpaperTarget != WallpaperTarget::MonitorUnderCursor &&
        !GetVirtualDesktopBounds(&animationRect)) {
        Wh_Log(L"Could not identify the virtual desktop bounds");
        return;
    }
    if (!SetWallpaperPosition(g_wallpaperTarget, g_wallpaperFit)) {
        Wh_Log(L"Could not set the Windows wallpaper position mode");
    }

    if (!g_transitionActive &&
        g_wallpaperTarget == WallpaperTarget::MonitorUnderCursor &&
        IsWallpaperAlreadySet(info.rcMonitor, g_images[image].c_str())) {
        g_currentImage = image;
        PersistSelectedImage(image);
        for (HWND tile : g_tiles) {
            if (tile) {
                InvalidateRect(tile, nullptr, FALSE);
            }
        }
        return;
    }

    WallpaperTransition transition = ChooseWallpaperTransition();
    static std::mt19937 variationRandom(
        (unsigned)GetTickCount() ^ (unsigned)(uintptr_t)&g_transitionPath);
    std::uniform_int_distribution<int> directionDistribution(0, 3);
    int wipeDirection = 0;
    if (transition == WallpaperTransition::Wipe) {
        wipeDirection = directionDistribution(variationRandom);
    } else if (transition == WallpaperTransition::Wave) {
        static int lastWaveDirection = -1;
        if (lastWaveDirection < 0) {
            wipeDirection = directionDistribution(variationRandom);
        } else {
            std::uniform_int_distribution<int> otherDirection(1, 3);
            wipeDirection = (lastWaveDirection +
                             otherDirection(variationRandom)) % 4;
        }
        lastWaveDirection = wipeDirection;
    }

    POINT origin = cursor;
    if (transition == WallpaperTransition::Iris) {
        // Use a point on a real display even when the virtual desktop has gaps.
        std::uniform_int_distribution<LONG> x(info.rcMonitor.left,
                                              info.rcMonitor.right - 1);
        std::uniform_int_distribution<LONG> y(info.rcMonitor.top,
                                              info.rcMonitor.bottom - 1);
        origin = {x(variationRandom), y(variationRandom)};
        if (std::bernoulli_distribution{}(variationRandom)) {
            transition = WallpaperTransition::IrisClose;
        }
    }
    const int splitRevealDirection =
        transition == WallpaperTransition::SplitReveal
            ? directionDistribution(variationRandom)
            : 0;
    const std::uint32_t dissolveSeed =
        (std::uint32_t)GetTickCount() ^
        ((std::uint32_t)image * 0x9E3779B9u) ^
        (std::uint32_t)(uintptr_t)&g_transitionPath;
    WallpaperChange request{
        g_hostWindow, image, g_images[image], animationRect,
        transition, origin, wipeDirection, dissolveSeed,
        splitRevealDirection, g_wallpaperTarget, g_wallpaperFit};

    const bool geometryChangedWhileAnimating = g_transitionActive &&
        !EqualRect(&g_transitionMonitor, &animationRect);
    if (geometryChangedWhileAnimating ||
        (g_transitionActive && transition == WallpaperTransition::None)) {
        // The current overlay cannot resize mid-transition. Apply the new
        // destination immediately, then retarget the worker to that same
        // destination so its previous request cannot overwrite it.
        const bool applied = SetWallpaperForTarget(
            animationRect, request.path.c_str(), request.target, request.fit);
        request.transition = WallpaperTransition::None;
        PublishWallpaperRequest(request);
        g_transitionPath = request.path;
        g_transitionCurrentSuperseded = applied;
        if (applied) {
            g_currentImage = image;
            PersistSelectedImage(image);
            for (HWND tile : g_tiles) {
                if (tile) {
                    InvalidateRect(tile, nullptr, FALSE);
                }
            }
        }
        return;
    }

    if (transition == WallpaperTransition::None) {
        if (SetWallpaperForTarget(animationRect, request.path.c_str(),
                                  request.target, request.fit)) {
            g_currentImage = image;
            PersistSelectedImage(image);
            for (HWND tile : g_tiles) {
                if (tile) {
                    InvalidateRect(tile, nullptr, FALSE);
                }
            }
        } else {
            Wh_Log(L"Failed to apply wallpaper to the selected target for '%ls'",
                   request.path.c_str());
        }
        return;
    }

    if (g_transitionActive) {
        const WallpaperTargetRequest activeRequest = ReadWallpaperRequest();
        if (request.path == g_transitionPath &&
            activeRequest.target == request.target &&
            activeRequest.fit == request.fit &&
            EqualRect(&activeRequest.monitor, &request.monitor)) {
            return;
        }
        PublishWallpaperRequest(request);
        g_transitionPath = request.path;
        return;
    }

    if (g_wallpaperThread) {
        CloseHandle(g_wallpaperThread);
        g_wallpaperThread = nullptr;
    }
    PublishWallpaperRequest(request);
    g_transitionPath = request.path;
    g_transitionMonitor = animationRect;
    g_transitionCurrentSuperseded = false;
    g_transitionActive = true;
    auto* change = new WallpaperChange(request);
    g_wallpaperThread = CreateThread(nullptr, 0, WallpaperChangeThreadProc,
                                     change, 0, nullptr);
    if (!g_wallpaperThread) {
        Wh_Log(L"Transition worker creation failed; applying wallpaper directly");
        delete change;
        g_transitionActive = false;
        g_transitionPath.clear();
        if (SetWallpaperForTarget(animationRect, request.path.c_str(),
                                  request.target, request.fit)) {
            g_currentImage = image;
            for (HWND tile : g_tiles) {
                if (tile) {
                    InvalidateRect(tile, nullptr, FALSE);
                }
            }
        } else {
            Wh_Log(L"Failed to apply wallpaper directly for '%ls'",
                   request.path.c_str());
        }
    }
}

void ApplyImageIndex(int image) {
    if (image < 0 || image >= (int)g_images.size()) {
        return;
    }
    if (g_searchEdit && GetFocus() == g_searchEdit) {
        if (g_carouselView && (g_carouselInterface || UsesGridCanvas())) {
            SetFocus(g_carouselView);
        } else {
            const size_t slot = GridVisibleSlotForImageIndex((size_t)image);
            if (slot < g_pageSize && g_tiles[slot] &&
                IsWindowVisible(g_tiles[slot])) {
                SetFocus(g_tiles[slot]);
            } else if (g_pickerWindow) {
                SetFocus(g_pickerWindow);
            }
        }
    }
    PersistSelectedImage(image);
    UpdateFolderLabel();
    UpdatePageLabel();
    for (HWND tile : g_tiles) {
        if (tile) {
            InvalidateRect(tile, nullptr, FALSE);
        }
    }
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }

    RestartSlideshowCountdown();
    StartWallpaperChange(image);
}

void StepImage(int step) {
    if (g_images.empty()) {
        ShowPicker();
        return;
    }
    int current = g_currentImage;
    if (g_transitionActive) {
        const auto active = std::find(g_images.begin(), g_images.end(), g_transitionPath);
        if (active != g_images.end()) {
            current = (int)std::distance(g_images.begin(), active);
        }
    }
    if (current < 0) {
        current = step > 0 ? -1 : 0;
    }
    const int next = (current + step + (int)g_images.size()) %
                     (int)g_images.size();
    if (g_carouselInterface) {
        SelectCarouselImage(next);
        g_page = PageForImageIndex((size_t)next);
    } else {
        g_selectedImage = next;
        EnsureHoneycombFocusAnimation();
        EnsureGridImageVisible((size_t)next);
    }
    RefreshList();
    ApplyImageIndex(next);
}

void StepRandomImage() {
    if (g_images.empty()) {
        ShowPicker();
        return;
    }

    const int imageCount = (int)g_images.size();
    int current = g_currentImage;
    if (g_transitionActive) {
        const auto active = std::find(g_images.begin(), g_images.end(),
                                      g_transitionPath);
        if (active != g_images.end()) {
            current = (int)std::distance(g_images.begin(), active);
        }
    }
    if (current < 0 || current >= imageCount) {
        current = g_selectedImage;
    }

    static std::mt19937 random(std::random_device{}());
    int next = 0;
    if (imageCount > 1 && current >= 0 && current < imageCount) {
        std::uniform_int_distribution<int> distribution(0, imageCount - 2);
        next = distribution(random);
        if (next >= current) {
            ++next;
        }
    } else {
        std::uniform_int_distribution<int> distribution(0, imageCount - 1);
        next = distribution(random);
    }

    if (g_carouselInterface) {
        SelectCarouselImage(next);
        g_page = PageForImageIndex((size_t)next);
    } else {
        g_selectedImage = next;
        EnsureHoneycombFocusAnimation();
        EnsureGridImageVisible((size_t)next);
    }
    RefreshList();
    ApplyImageIndex(next);
}

// Collection navigation and input handling

void SetGridScrollTarget(double target, int direction) {
    if (DisplayImageCount() <= g_pageSize ||
        std::abs(target - g_gridScrollTarget) < 0.001) {
        return;
    }
    g_gridScrollDirection = direction >= 0 ? 1 : -1;
    g_gridScrollTarget = target;
    if (!g_gridScrollLastTick) {
        g_gridScrollLastTick = GetTickCount64();
    }
    if (!SetTimer(g_pickerWindow, kGridScrollAnimationTimer, 16, nullptr)) {
        SetGridScrollOffset(std::llround(g_gridScrollTarget));
        ScheduleThumbnailWindow();
        if (g_carouselView) InvalidateRect(g_carouselView, nullptr, FALSE);
        UpdateGridHover(HitTestGridCanvasAtCursor());
    }
}

void ScrollCollectionByWheel(double wheelSteps) {
    if (g_quickEditActive) {
        return;
    }
    if (g_carouselInterface) {
        MoveCarouselSelection(wheelSteps > 0.0 ? 1 : -1);
        return;
    }
    if (!DisplayImageCount() || std::abs(wheelSteps) < 0.001) {
        return;
    }
    const size_t count = DisplayImageCount();
    if (count <= g_pageSize) {
        return;
    }
    const size_t distance = std::max<size_t>(1, GridScrollStep());
    const double target =
        g_gridScrollTarget + wheelSteps * (double)distance;
    SetGridScrollTarget(target, wheelSteps > 0.0 ? 1 : -1);
}

// A layered gallery can show a card even where Windows routes a click
// through the picker. Resolve presses against the same visible geometry.
int GalleryClickTarget(POINT screen) {
    if ((!g_fullscreenGrid && !g_carouselInterface) || g_quickEditActive ||
        GetForegroundWindow() != g_pickerWindow || GetCapture()) {
        return kNoGalleryTarget;
    }
    GUITHREADINFO gui{sizeof(gui)};
    if (!GetGUIThreadInfo(0, &gui) ||
        (gui.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE | GUI_SYSTEMMENUMODE))) {
        return kNoGalleryTarget;
    }
    HWND under = WindowFromPoint(screen);
    HWND root = GetAncestor(under, GA_ROOT);
    if (g_carouselInterface && root && root != g_pickerWindow &&
        root != g_pickerInputShield && root != g_pickerBackdropWindow &&
        root != g_controlPanelBackdropWindow &&
        root != g_statusPanelBackdropWindow) {
        WCHAR name[32]{};
        GetClassNameW(root, name, 32);
        if (wcscmp(name, L"Progman") && wcscmp(name, L"WorkerW") &&
            root != GetDesktopWindow() && root != GetShellWindow()) {
            return kNoGalleryTarget;
        }
    }
    if (under == g_searchEdit && g_searchExpanded) {
        return kNoGalleryTarget; // Native caret placement and text selection.
    }
    RECT bounds{};
    if (g_folderLabel && IsWindowVisible(g_folderLabel) &&
        GetWindowRect(g_folderLabel, &bounds) && PtInRect(&bounds, screen)) {
        if (!IsSearchOnlyFloatingPanel()) {
            bounds.left = bounds.right - kBreadcrumbSearchButtonWidth -
                (g_searchExpanded ? kBreadcrumbSearchEditWidth : 0);
        }
        return PtInRect(&bounds, screen) ? kGallerySearch : kNoGalleryTarget;
    }
    for (HWND control : {g_controlPanel, g_pageLabel}) {
        if (control && IsWindowVisible(control) &&
            GetWindowRect(control, &bounds) && PtInRect(&bounds, screen)) {
            return kNoGalleryTarget;
        }
    }
    if (!g_carouselView || !IsWindowVisible(g_carouselView) ||
        !GetCarouselLayoutScreenRect(&bounds) || !PtInRect(&bounds, screen) ||
        !ScreenToClient(g_pickerWindow, &screen)) {
        return kGalleryDismiss;
    }
    const int image = g_carouselInterface
        ? HitTestCarousel(screen) : HitTestGridCanvas(screen);
    return image >= 0 ? image : kGalleryDismiss;
}

LRESULT CALLBACK PickerMouseHookProc(int code, WPARAM message,
                                     LPARAM lParam) {
    // The native breadcrumb menu owns input until TrackPopupMenuEx returns.
    // Let the menu receive the event without hit-testing the cards beneath it.
    if (code >= 0 && g_breadcrumbMenuDismissActive) {
        g_pressedGalleryTarget = kNoGalleryTarget;
        g_honeycombDragActive = false;
        g_honeycombDragMoved = false;
        return CallNextHookEx(nullptr, code, message, lParam);
    }
    if (code >= 0 && g_pickerWindow && IsWindowVisible(g_pickerWindow)) {
        const auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        if (mouse) {
            ScopedDpiAwarenessContext dpiContext(
                DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
            RECT pickerRect{};
            const bool insidePicker =
                GetWindowRect(g_pickerWindow, &pickerRect) &&
                PtInRect(&pickerRect, mouse->pt);
            const bool fullscreenGallery = g_fullscreenGrid &&
                !g_carouselInterface && GetForegroundWindow() == g_pickerWindow;
            if (fullscreenGallery) {
                // A fully transparent pixel can route input to the app below.
                // Preserve native input for picker controls and swallow both
                // halves of any button press that would reach another window.
                int button = -1;
                bool down = false;
                switch (message) {
                    case WM_LBUTTONDOWN: down = true; [[fallthrough]];
                    case WM_LBUTTONUP: button = 0; break;
                    case WM_RBUTTONDOWN: down = true; [[fallthrough]];
                    case WM_RBUTTONUP: button = 1; break;
                    case WM_MBUTTONDOWN: down = true; [[fallthrough]];
                    case WM_MBUTTONUP: button = 2; break;
                    case WM_XBUTTONDOWN: down = true; [[fallthrough]];
                    case WM_XBUTTONUP:
                        button = HIWORD(mouse->mouseData) == XBUTTON1 ? 3 : 4;
                        break;
                }
                if (button >= 0 && !down && g_galleryConsumedButtons[button]) {
                    g_galleryConsumedButtons[button] = false;
                    return 1;
                }
                if (insidePicker && message == WM_MOUSEHWHEEL) {
                    return 1;
                }
                if (insidePicker && down && button > 0 &&
                    GetAncestor(WindowFromPoint(mouse->pt), GA_ROOT) !=
                        g_pickerWindow) {
                    g_galleryConsumedButtons[button] = true;
                    return 1;
                }
            }
            if (message == WM_LBUTTONDOWN && insidePicker) {
                g_pressedGalleryTarget = GalleryClickTarget(mouse->pt);
                if (UsesHoneycombCanvas() && g_pressedGalleryTarget >= 0) {
                    g_honeycombDragActive = true;
                    g_honeycombDragMoved = false;
                    g_honeycombDragStart = mouse->pt;
                    ScreenToClient(g_pickerWindow, &g_honeycombDragStart);
                    g_honeycombDragStartTarget = g_gridScrollTarget;
                    return 1;
                }
                if (g_fullscreenGrid || g_carouselInterface) {
                    Wh_Log(L"[GalleryClick] press target=%d foreground=%d capture=%d",
                           g_pressedGalleryTarget, GetForegroundWindow() == g_pickerWindow,
                           GetCapture() != nullptr);
                }
                if (g_pressedGalleryTarget != kNoGalleryTarget) return 1;
                if (fullscreenGallery &&
                    GetAncestor(WindowFromPoint(mouse->pt), GA_ROOT) !=
                        g_pickerWindow) {
                    g_galleryConsumedButtons[0] = true;
                    return 1;
                }
            }
            if (message == WM_MOUSEMOVE && g_honeycombDragActive) {
                POINT point = mouse->pt;
                ScreenToClient(g_pickerWindow, &point);
                if (!g_honeycombDragMoved &&
                    std::abs(point.x - g_honeycombDragStart.x) > 6) {
                    g_honeycombDragMoved = true;
                }
                if (g_honeycombDragMoved) {
                    RECT canvas{};
                    if (GetWindowRect(g_carouselView, &canvas)) {
                        MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                                        reinterpret_cast<POINT*>(&canvas), 2);
                        const int pitchX = HoneycombPitchXForArea(canvas);
                        const int deltaX = point.x - g_honeycombDragStart.x;
                        const double target = g_honeycombDragStartTarget -
                            (double)deltaX / std::max(1, pitchX) *
                                (double)GridScrollStep();
                        SetGridScrollTarget(
                            target, target >= g_gridScrollTarget ? 1 : -1);
                    }
                    if (insidePicker) {
                        UpdateGridHover(HitTestGridCanvas(point));
                    } else {
                        UpdateGridHover(-1);
                    }
                    return 1;
                }
            }
            if (message == WM_LBUTTONUP && g_honeycombDragActive) {
                const int pressed = g_pressedGalleryTarget;
                const bool moved = g_honeycombDragMoved;
                g_honeycombDragActive = false;
                g_honeycombDragMoved = false;
                g_pressedGalleryTarget = kNoGalleryTarget;
                if (!moved && pressed >= 0 && insidePicker &&
                    GalleryClickTarget(mouse->pt) == pressed) {
                    PostMessageW(g_pickerWindow, kGalleryClick, 0, pressed);
                }
                return 1;
            }
            if (message == WM_LBUTTONUP && g_pressedGalleryTarget != kNoGalleryTarget) {
                const int pressed = g_pressedGalleryTarget;
                g_pressedGalleryTarget = kNoGalleryTarget;
                if (insidePicker && GalleryClickTarget(mouse->pt) == pressed) {
                    PostMessageW(g_pickerWindow, kGalleryClick, 0, pressed);
                }
                return 1;
            }
            if (message == WM_MOUSEWHEEL && insidePicker) {
                const SHORT wheelDelta =
                    (SHORT)HIWORD(mouse->mouseData);
                ScrollCollectionByWheel(-(double)wheelDelta / WHEEL_DELTA);
                // The picker-wide hook owns wheel routing for every view.
                // Consume the original message so child controls cannot
                // apply the same wheel event a second time.
                return 1;
            }
            if (message == WM_MOUSEMOVE && !g_carouselInterface) {
                POINT point = mouse->pt;
                if (insidePicker && ScreenToClient(g_pickerWindow, &point)) {
                    UpdateGridHover(HitTestGridCanvas(point));
                } else {
                    UpdateGridHover(-1);
                }
            }
        }
    }
    return CallNextHookEx(g_pickerMouseHook, code, message, lParam);
}

void RemovePickerMouseHook() {
    g_galleryConsumedButtons.fill(false);
    g_pressedGalleryTarget = kNoGalleryTarget;
    g_honeycombDragActive = false;
    g_honeycombDragMoved = false;
    if (g_pickerMouseHook) {
        UnhookWindowsHookEx(g_pickerMouseHook);
        g_pickerMouseHook = nullptr;
    }
}

void UpdatePickerMouseHook() {
    if (!g_pickerWindow || !IsWindowVisible(g_pickerWindow)) {
        RemovePickerMouseHook();
        return;
    }
    if (g_pickerMouseHook) {
        return;
    }

    HMODULE hookModule = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&PickerMouseHookProc),
            &hookModule)) {
        Wh_Log(L"Unable to resolve picker mouse-hook module (error %lu)",
               GetLastError());
        return;
    }

    g_pickerMouseHook = SetWindowsHookExW(
        WH_MOUSE_LL, PickerMouseHookProc, hookModule, 0);
    if (!g_pickerMouseHook) {
        Wh_Log(L"Unable to install picker mouse hook (error %lu)",
               GetLastError());
    }
}

void MoveSelection(int delta) {
    if (g_carouselInterface) {
        MoveCarouselSelection(delta > 0 ? 1 : -1);
        return;
    }
    if (g_visibleImageIndices.empty()) {
        return;
    }
    const int count = (int)g_visibleImageIndices.size();
    const size_t selectedPosition = g_selectedImage >= 0
        ? DisplayPositionForImageIndex((size_t)g_selectedImage)
        : count;
    const int current = selectedPosition >= (size_t)count
        ? 0
        : (int)selectedPosition;
    const int nextPosition = (current + delta % count + count) % count;
    const int next = (int)g_visibleImageIndices[
        (g_viewAnchor + (size_t)nextPosition) % (size_t)count];
    UpdateGridHover(-1);
    g_selectedImage = next;
    EnsureHoneycombFocusAnimation();
    const bool scrolled = EnsureGridImageVisible((size_t)next);
    if (scrolled) {
        RefreshList();
    } else {
        if (UsesGridCanvas()) {
            if (g_carouselView) {
                InvalidateRect(g_carouselView, nullptr, FALSE);
            }
        } else {
            for (HWND tile : g_tiles) {
                if (tile) {
                    InvalidateRect(tile, nullptr, FALSE);
                }
            }
        }
        UpdateFolderLabel();
        UpdatePageLabel();
    }
    const size_t slot = GridVisibleSlotForImageIndex((size_t)next);
    if (UsesGridCanvas() && g_carouselView) {
        SetFocus(g_carouselView);
    } else if (g_tiles[slot]) {
        SetFocus(g_tiles[slot]);
    }
}

void ResetCarouselPosition() {
    if (g_pickerWindow && !g_carouselStyleMorphActive) {
        KillTimer(g_pickerWindow, kCarouselAnimationTimer);
    }
    g_carouselAnimationActive = false;
    double position = 0.0;
    if (g_selectedImage >= 0) {
        const auto selected = std::find(g_visibleImageIndices.begin(),
                                        g_visibleImageIndices.end(),
                                        (size_t)g_selectedImage);
        if (selected != g_visibleImageIndices.end()) {
            position = (double)std::distance(g_visibleImageIndices.begin(),
                                              selected);
        }
    }
    g_carouselVisualPosition = position;
    g_carouselTargetPosition = position;
    g_carouselAnimationLastTick = 0;
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
}

void MoveCarouselSelection(int delta) {
    if (g_visibleImageIndices.empty() || !delta) {
        return;
    }
    const int count = (int)g_visibleImageIndices.size();
    auto selected = std::find(g_visibleImageIndices.begin(),
                              g_visibleImageIndices.end(),
                              g_selectedImage >= 0
                                  ? (size_t)g_selectedImage
                                  : SIZE_MAX);
    const int current = selected == g_visibleImageIndices.end()
                            ? (delta > 0 ? -1 : 0)
                            : (int)std::distance(g_visibleImageIndices.begin(),
                                                 selected);
    const int direction = delta > 0 ? 1 : -1;
    const int nextPosition = (current + direction + count) % count;
    g_selectedImage = (int)g_visibleImageIndices[(size_t)nextPosition];

    if (selected == g_visibleImageIndices.end()) {
        g_carouselTargetPosition = nextPosition;
        g_carouselVisualPosition = nextPosition;
    } else {
        g_carouselTargetPosition += direction;
        g_carouselAnimationLastTick = GetTickCount64();
        g_carouselAnimationActive = true;
        if (!SetTimer(g_pickerWindow, kCarouselAnimationTimer,
                      kCarouselAnimationTimerIntervalMs, nullptr)) {
            g_carouselAnimationActive = false;
            g_carouselVisualPosition = g_carouselTargetPosition;
            g_carouselAnimationLastTick = 0;
        }
    }
    g_page = PageForImageIndex((size_t)g_selectedImage);
    RefreshList();
    if (g_carouselView) {
        SetFocus(g_carouselView);
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
}

bool HandleSearchShortcut(WPARAM key) {
    if (key == 'S' && (GetKeyState(VK_CONTROL) & 0x8000)) {
        SetSearchExpanded(true);
        return true;
    }
    return false;
}

void FocusSelectedResult() {
    ApplyPendingSearch();
    if (g_carouselInterface || UsesGridCanvas()) {
        if (g_carouselView) {
            SetFocus(g_carouselView);
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        return;
    }
    if (g_selectedImage < 0) {
        if (g_pickerWindow) {
            SetFocus(g_pickerWindow);
        }
        return;
    }

    if (EnsureGridImageVisible((size_t)g_selectedImage)) {
        RefreshList();
    }
    const size_t slot = GridVisibleSlotForImageIndex(
        (size_t)g_selectedImage);
    if (slot < g_pageSize && g_tiles[slot] && IsWindowVisible(g_tiles[slot])) {
        SetFocus(g_tiles[slot]);
        InvalidateRect(g_tiles[slot], nullptr, FALSE);
    }
}

bool HandlePickerKey(UINT key) {
    switch (key) {
        case VK_LEFT:
            MoveSelection(g_fullscreenGrid && g_hexagonGrid ? -3 : -1);
            return true;
        case VK_RIGHT:
            MoveSelection(g_fullscreenGrid && g_hexagonGrid ? 3 : 1);
            return true;
        case VK_UP:
            if (g_carouselInterface) {
                MoveSelection(-1);
                return true;
            }
            if (g_fullscreenGrid && g_hexagonGrid) {
                MoveSelection(-1);
                return true;
            }
            MoveSelection(-(g_fullscreenGrid
                                ? g_fullscreenGridColumns
                                : (int)kGridColumns));
            return true;
        case VK_DOWN:
            if (g_carouselInterface) {
                MoveSelection(1);
                return true;
            }
            if (g_fullscreenGrid && g_hexagonGrid) {
                MoveSelection(1);
                return true;
            }
            MoveSelection(g_fullscreenGrid
                              ? g_fullscreenGridColumns
                              : (int)kGridColumns);
            return true;
        case VK_SPACE:
        case VK_RETURN:
            if (g_selectedImage >= 0) {
                ApplyImageIndex(g_selectedImage);
            }
            return true;
        default:
            return false;
    }
}

void ApplyCanvasImage(int image) {
    if (image < 0) {
        return;
    }
    if (UsesGridCanvas()) {
        g_selectedImage = image;
        UpdateGridHover(-1);
        EnsureHoneycombFocusAnimation();
        EnsureGridImageVisible((size_t)image);
        RefreshList();
    } else {
        SelectCarouselImage(image);
    }
    ApplyImageIndex(image);
}

void ApplyCanvasImageAtPickerPoint(POINT point) {
    const int image = UsesHoneycombCanvas()
        ? HitTestGridCanvas(point)
        : g_carouselInterface ? HitTestCarousel(point)
                              : HitTestGridCanvas(point);
    ApplyCanvasImage(image);
}

LRESULT CALLBACK TileSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                  LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (message == WM_ERASEBKGND) {
        // The tile HWNDs are hidden anchors, and every visible gallery canvas
        // clears its full surface in Direct2D. Suppress the legacy GDI erase
        // so it cannot flash over the shared renderer between paint messages.
        return 1;
    }
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) &&
        HandlePickerUiHotkey((UINT)wParam)) {
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_ESCAPE && g_quickEditActive) {
        TogglePickerQuickEdit();
        return 0;
    }
    if (message == WM_KEYDOWN && g_quickEditActive) {
        return 0;
    }
    if (message == WM_KEYDOWN && HandleSearchShortcut(wParam)) {
        return 0;
    }
    const int controlId = GetDlgCtrlID(hwnd);
    if (hwnd == g_carouselView && UsesGridCanvas() &&
        message == WM_MOUSEMOVE) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        TrackMouseEvent(&track);
        POINT point{static_cast<short>(LOWORD(lParam)),
                    static_cast<short>(HIWORD(lParam))};
        MapWindowPoints(hwnd, g_pickerWindow, &point, 1);
        UpdateGridHover(HitTestGridCanvas(point));
    } else if (hwnd == g_carouselView && g_carouselInterface &&
               message == WM_MOUSEMOVE) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        TrackMouseEvent(&track);
        POINT point{static_cast<short>(LOWORD(lParam)),
                    static_cast<short>(HIWORD(lParam))};
        MapWindowPoints(hwnd, g_pickerWindow, &point, 1);
        UpdateCarouselHover(HitTestCarousel(point));
    } else if (hwnd == g_carouselView && UsesGridCanvas() &&
               message == WM_MOUSELEAVE) {
        UpdateGridHover(-1);
    } else if (hwnd == g_carouselView && g_carouselInterface &&
               message == WM_MOUSELEAVE) {
        UpdateCarouselHover(-1);
    }
    if (message == WM_MOUSEWHEEL &&
        (controlId == (int)kCarouselViewId ||
         controlId >= static_cast<int>(kFirstTileId))) {
        ScrollCollectionByWheel(-(double)GET_WHEEL_DELTA_WPARAM(wParam) /
                                WHEEL_DELTA);
        return 0;
    }
    if (hwnd == g_carouselView &&
        (UsesGridCanvas() || g_carouselInterface) &&
        message == WM_SETCURSOR && LOWORD(lParam) == HTCLIENT) {
        POINT point{};
        GetCursorPos(&point);
        ScreenToClient(g_pickerWindow, &point);
        const int image = g_carouselInterface
            ? HitTestCarousel(point) : HitTestGridCanvas(point);
        SetCursor(LoadCursorW(nullptr, image >= 0 ? IDC_HAND : IDC_ARROW));
        return TRUE;
    }
    if (message == WM_KEYDOWN && wParam == VK_ESCAPE) {
        if (!g_searchQuery.empty()) {
            if (g_searchEdit) SetWindowTextW(g_searchEdit, L"");
            UpdateSearchFromEdit();
        } else {
            PostMessageW(GetAncestor(hwnd, GA_ROOT), WM_CLOSE, 0, 0);
        }
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_TAB && g_searchEdit) {
        SetSearchExpanded(true);
        return 0;
    }
    if (message == WM_CHAR && wParam >= 0x20 && wParam != 0x7F &&
        wParam != L' ' && !g_searchExpanded) {
        SetSearchExpanded(true, (WCHAR)wParam);
        return 0;
    }
    if (message == WM_KEYDOWN && HandlePickerKey((UINT)wParam)) {
        return 0;
    }
    if (message == WM_KEYUP &&
        (wParam == VK_SPACE || wParam == VK_RETURN)) {
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

LRESULT CALLBACK CarouselWheelSubclassProc(HWND hwnd, UINT message,
                                           WPARAM wParam, LPARAM lParam,
                                           UINT_PTR, DWORD_PTR) {
    if (message == WM_MOUSEWHEEL && g_carouselInterface) {
        ScrollCollectionByWheel(-(double)GET_WHEEL_DELTA_WPARAM(wParam) /
                                WHEEL_DELTA);
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

LRESULT CALLBACK BreadcrumbSubclassProc(HWND hwnd, UINT message,
                                         WPARAM wParam, LPARAM lParam,
                                         UINT_PTR, DWORD_PTR) {
    if ((message == WM_KEYDOWN || message == WM_SYSKEYDOWN) &&
        HandlePickerUiHotkey((UINT)wParam)) {
        return 0;
    }
    if (message == WM_KEYDOWN && wParam == VK_ESCAPE && g_quickEditActive) {
        TogglePickerQuickEdit();
        return 0;
    }
    if (message == WM_KEYDOWN && g_quickEditActive) {
        return 0;
    }
    if (message == WM_KEYDOWN && HandleSearchShortcut(wParam)) {
        return 0;
    }
    if (message == WM_LBUTTONDOWN) {
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        if (PtInRect(&g_breadcrumbSearchButtonRect, point)) {
            g_searchButtonClickHandled = true;
            if (!g_searchExpanded) {
                SetSearchExpanded(true);
            }
            if (g_searchEdit) {
                SetFocus(g_searchEdit);
                SendMessageW(g_searchEdit, EM_SETSEL, (WPARAM)-1, (LPARAM)-1);
            }
            return 0;
        }
    }
    if (message == WM_LBUTTONUP) {
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        if (g_searchButtonClickHandled) {
            g_searchButtonClickHandled = false;
            return 0;
        }
        if (PtInRect(&g_breadcrumbSearchButtonRect, point)) {
            SetSearchExpanded(true);
            return 0;
        }
        if (g_suppressedBreadcrumbClickSegment >= 0) {
            const ULONGLONG now = GetTickCount64();
            if (now > g_suppressBreadcrumbClickUntil) {
                g_suppressedBreadcrumbClickSegment = -1;
            } else {
                for (const BreadcrumbHitTarget& target :
                     g_breadcrumbHitTargets) {
                    if ((int)target.segmentIndex ==
                            g_suppressedBreadcrumbClickSegment &&
                        target.hasMenu &&
                        PtInRect(&target.menuRect, point)) {
                        // Consume the release from the click that just closed
                        // the popup; it must not be treated as a new click.
                        g_suppressedBreadcrumbClickSegment = -1;
                        return 0;
                    }
                }
            }
        }
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (target.hasMenu && PtInRect(&target.menuRect, point)) {
                if (g_openBreadcrumbMenuSegment ==
                    (int)target.segmentIndex) {
                    // The popup's nested message loop can deliver this click
                    // back to the breadcrumb. End tracking without reopening.
                    EndMenu();
                    return 0;
                }
                POINT anchor = point;
                ClientToScreen(hwnd, &anchor);
                ShowBreadcrumbFolderMenu(target.segmentIndex, anchor);
                return 0;
            }
            if (PtInRect(&target.labelRect, point)) {
                if (target.segmentIndex == 0) {
                    HWND parent = GetParent(hwnd);
                    SendMessageW(parent, WM_COMMAND,
                                 MAKEWPARAM(kChooseFolder, STN_CLICKED),
                                 (LPARAM)hwnd);
                } else {
                    NavigateToFolder(
                        g_breadcrumbSegments[target.segmentIndex].folderPath);
                }
                return 0;
            }
        }
        return 0;
    }
    if (message == WM_MOUSEMOVE) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        TrackMouseEvent(&track);
        const POINT point{(int)(short)LOWORD(lParam),
                          (int)(short)HIWORD(lParam)};
        const bool searchHovered = PtInRect(&g_breadcrumbSearchButtonRect, point);
        if (searchHovered != g_searchButtonHovered) {
            g_searchButtonHovered = searchHovered;
            InvalidateRect(hwnd, nullptr, FALSE);
        }

        int hoveredSegment = -1;
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (PtInRect(&target.hoverRect, point)) {
                hoveredSegment = (int)target.segmentIndex;
                break;
            }
        }
        if (hoveredSegment != g_hoverBreadcrumbSegment) {
            const int previousSegment = g_hoverBreadcrumbSegment;
            g_hoverBreadcrumbSegment = hoveredSegment;
            InvalidateBreadcrumbSegment(hwnd, previousSegment);
            InvalidateBreadcrumbSegment(hwnd, hoveredSegment);
        }
    } else if (message == WM_MOUSELEAVE) {
        POINT cursor{};
        bool stillOverSearch = false;
        if (GetCursorPos(&cursor) && ScreenToClient(hwnd, &cursor)) {
            stillOverSearch = PtInRect(&g_breadcrumbSearchButtonRect, cursor) != FALSE;
        }
        if (g_searchButtonHovered != stillOverSearch) {
            g_searchButtonHovered = stillOverSearch;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        if (g_hoverBreadcrumbSegment != -1) {
            const int previousSegment = g_hoverBreadcrumbSegment;
            g_hoverBreadcrumbSegment = -1;
            InvalidateBreadcrumbSegment(hwnd, previousSegment);
        }
    }
    if (message == WM_SETCURSOR && LOWORD(lParam) == HTCLIENT) {
        POINT cursor{};
        GetCursorPos(&cursor);
        ScreenToClient(hwnd, &cursor);
        bool clickable = false;
        clickable = PtInRect(&g_breadcrumbSearchButtonRect, cursor);
        for (const BreadcrumbHitTarget& target : g_breadcrumbHitTargets) {
            if (PtInRect(&target.hoverRect, cursor)) {
                clickable = true;
                break;
            }
        }
        SetCursor(LoadCursorW(nullptr, clickable ? IDC_HAND : IDC_ARROW));
        return TRUE;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

namespace {
struct CarouselReferenceMetrics {
    float scale;
    float monitorWidth;
    float monitorHeight;
    float bigWidth;
    float bigHeight;
    float smallWidth;
    float smallHeight;
    float gap;
    float slantSmallWidth;
    float slantGap;
    float fanWidth;
    float fanHeight;
    float fanRadius;
    float fanCenterY;
    float coverWidth;
    float coverHeight;
    float deckWidth;
    float deckHeight;
    float deckCenterY;
};

CarouselReferenceMetrics GetCarouselReferenceMetrics(int monitorWidth,
                                                     int monitorHeight,
                                                     UINT dpi) {
    const float width = (float)std::max(1, monitorWidth);
    const float height = (float)std::max(1, monitorHeight);
    const float scale = std::max(1.0f, (float)dpi / 96.0f);
    CarouselReferenceMetrics metrics{};
    metrics.scale = scale;
    metrics.monitorWidth = width;
    metrics.monitorHeight = height;
    metrics.bigWidth = std::round(width * 0.35f);
    metrics.bigHeight = std::round(metrics.bigWidth * height / width);
    metrics.smallWidth = std::round(metrics.bigWidth * 0.83f);
    metrics.smallHeight = std::round(metrics.bigHeight * 0.83f);
    metrics.gap = std::round(14.0f * scale);
    metrics.slantSmallWidth = std::round(metrics.bigWidth * 0.17f);
    metrics.slantGap = std::round(10.0f * scale);
    metrics.fanHeight = std::round(std::min(height * 0.42f,
                                            width * 0.55f));
    metrics.fanWidth = std::round(metrics.fanHeight * 0.66f);
    metrics.fanRadius = metrics.fanHeight * 3.6f;
    metrics.fanCenterY = std::round(12.0f * scale) +
                         metrics.fanHeight * 0.06f +
                         metrics.fanHeight / 2.0f;
    metrics.coverWidth = std::round(metrics.bigWidth * 0.80f);
    metrics.coverHeight = std::round(metrics.bigHeight * 0.80f);
    metrics.deckWidth = std::round(metrics.bigWidth * 0.90f);
    metrics.deckHeight = std::round(metrics.bigHeight * 0.90f);
    metrics.deckCenterY = -std::round(metrics.bigHeight * 0.02f);
    return metrics;
}

void GetCarouselMonitorSize(HWND hwnd, int fallbackWidth,
                            int fallbackHeight, int* width, int* height,
                            UINT* dpi) {
    *width = std::max(1, fallbackWidth);
    *height = std::max(1, fallbackHeight);
    *dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    if (!*dpi) {
        *dpi = 96;
    }

    const HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (monitor && GetMonitorInfoW(monitor, &info)) {
        *width = std::max(
            1, static_cast<int>(info.rcMonitor.right - info.rcMonitor.left));
        *height = std::max(
            1, static_cast<int>(info.rcMonitor.bottom - info.rcMonitor.top));
    }
}

int GetCarouselCanvasHeight(int monitorWidth, int monitorHeight, UINT dpi,
                            CarouselStyle style) {
    return MeasureCarouselCanvasHeight(monitorWidth, monitorHeight, dpi,
                                       style);
}

constexpr float kHoneycombDim = 0.28f;
constexpr float kHoneycombPop = 0.10f;
constexpr float kHoneycombActiveColumns = 2.3f;

struct HoneycombLayout {
    int columns = 0;
    int rows = 3;
    int pageCapacity = 0;
    int tileWidth = 0;
    int tileHeight = 0;
    int pitchX = 0;
    int pitchY = 0;
    int startX = 0;
    int startY = 0;
};

struct HoneycombEdgeEffect {
    float scale;
    float alpha;
};

HoneycombEdgeEffect HoneycombEdgeEffectAt(float x, float centerX,
                                           float halfWidth, int pitchX) {
    const float half = halfWidth;
    const float distance = std::fabs(x - centerX);
    const float outer = half * 0.97f;
    const float inner = std::min(pitchX * kHoneycombActiveColumns,
                                 outer * 0.6f);
    const float t = std::clamp(
        (distance - inner) / std::max(1.0f, outer - inner), 0.0f, 1.0f);
    const float eased = t * t * (3.0f - 2.0f * t);
    const float value = 1.0f - eased;
    return {value, value};
}

float HoneycombFocusAmount(size_t image) {
    if (g_quickEditActive) {
        return (int)image == g_selectedImage ? 1.0f : 0.0f;
    }
    if (image < g_honeycombFocus.size()) {
        return std::clamp(g_honeycombFocus[image], 0.0f, 1.0f);
    }
    return ((int)image == g_selectedImage ||
            (int)image == g_hoveredGridImage) ? 1.0f : 0.0f;
}

HoneycombLayout CalculateHoneycombLayout(const RECT& area) {
    const int availableWidth = (int)std::max<LONG>(
        1, area.right - area.left);
    const int availableHeight = (int)std::max<LONG>(
        1, area.bottom - area.top);
    int monitorWidth = availableWidth;
    int monitorHeight = availableHeight;
    UINT dpi = 96;
    GetCarouselMonitorSize(g_pickerWindow, availableWidth, availableHeight,
                           &monitorWidth, &monitorHeight, &dpi);

    HoneycombLayout layout{};
    layout.columns = monitorHeight > monitorWidth ? 5 : 8;
    layout.pageCapacity = layout.columns * layout.rows;
    const double scale = (double)dpi / 96.0;
    const double gap = std::round(8.0 * scale);
    const double widthGap = gap * 0.86602540378;
    const double maxHeightFromArea =
        std::max(1.0, (availableHeight - 2.5 * gap) / 3.5);
    const double widthFactor =
        1.15470053838 * (1.0 + 0.75 * (layout.columns - 1));
    const double maxHeightFromWidth = std::max(
        1.0, (availableWidth - widthGap * (layout.columns - 1)) /
                 widthFactor);
    const double tileHeight = std::min(
        std::round(monitorHeight * 0.18),
        std::min(maxHeightFromArea, maxHeightFromWidth));
    const double tileWidth = tileHeight * 1.15470053838;
    const double pitchY = tileHeight + gap;
    const double pitchX = 0.75 * tileWidth + widthGap;
    const double totalWidth =
        tileWidth + pitchX * (layout.columns - 1);
    const double totalHeight = tileHeight + 2.5 * pitchY;

    layout.tileWidth = std::max(1, (int)std::lround(tileWidth));
    layout.tileHeight = std::max(1, (int)std::lround(tileHeight));
    layout.pitchX = std::max(1, (int)std::lround(pitchX));
    layout.pitchY = std::max(1, (int)std::lround(pitchY));
    layout.startX = area.left + (int)std::lround(
        (availableWidth - totalWidth) / 2.0);
    layout.startY = area.top + (int)std::lround(
        (availableHeight - totalHeight) / 2.0);
    return layout;
}

RECT HoneycombTileRect(const HoneycombLayout& layout, size_t slot,
                       size_t image) {
    const int column = (int)(slot / layout.rows);
    // Keep the vertical stagger attached to the image's collection column.
    // Using the viewport column here resets the stagger whenever scrolling
    // moves a new collection column into the first visible slot.
    const size_t collectionPosition = DisplayPositionForImageIndex(image);
    const int row = (int)(collectionPosition % (size_t)layout.rows);
    const int staggerColumn = (int)(collectionPosition /
                                    (size_t)layout.rows);
    const int x = layout.startX + column * layout.pitchX;
    const int y = layout.startY + (staggerColumn % 2) *
                                      (layout.pitchY / 2) +
                  row * layout.pitchY;
    return {x, y, x + layout.tileWidth, y + layout.tileHeight};
}
}  // namespace

// Keep this wrapper in the picker namespace used by the mouse hook. The
// Honeycomb layout helpers above live in their own nested anonymous namespace.

// Grid geometry and Quick Edit positioning

int HoneycombPitchXForArea(const RECT& area) {
    return CalculateHoneycombLayout(area).pitchX;
}

bool UsesHoneycombCanvas() {
    return g_fullscreenGrid && g_hexagonGrid && !g_carouselInterface;
}

bool UsesGridCanvas() {
    return !g_carouselInterface;
}

void CalculateQuickEditAnchorRects() {
    if (g_carouselInterface) {
        const int workWidth = g_quickEditWorkRect.right -
                              g_quickEditWorkRect.left;
        const int workHeight = g_quickEditWorkRect.bottom -
                               g_quickEditWorkRect.top;
        const int targetWidth = std::min(520, std::max(240, workWidth - 48));
        constexpr int margin = 36;
        int monitorWidth = workWidth;
        int monitorHeight = workHeight;
        UINT dpi = 96;
        GetCarouselMonitorSize(g_pickerWindow, workWidth, workHeight,
                               &monitorWidth, &monitorHeight, &dpi);
        const int canvasHeight = GetCarouselCanvasHeight(
            monitorWidth, monitorHeight, dpi, g_carouselStyle);
        const int carouselHeight = std::max(
            1, std::min(std::max(1, workHeight - margin * 2), canvasHeight));
        const LONG centerX = g_quickEditWorkRect.left + workWidth / 2;
        const int carouselTops[3] = {
            margin,
            (workHeight - carouselHeight) / 2,
            workHeight - margin - carouselHeight};
        const int placeholderWidth = std::min(
            std::max(320, workWidth * 70 / 100),
            std::max(1, workWidth - 72));
        const int targetSeparation =
            (workHeight - carouselHeight - margin * 2) / 2;
        const int placeholderHeight = std::clamp(
            targetSeparation - 24, 64, 220);
        for (int target = 0; target < 3; ++target) {
            const LONG groupCenterY = g_quickEditWorkRect.top +
                carouselTops[target] + carouselHeight / 2;
            g_quickEditAnchorRects[target] = {
                centerX - targetWidth / 2,
                groupCenterY - carouselHeight / 2,
                centerX + targetWidth / 2,
                groupCenterY + carouselHeight / 2};
            g_quickEditCarouselTargetCenters[target] = {centerX, groupCenterY};
            g_quickEditCarouselPlaceholderRects[target] = {
                centerX - placeholderWidth / 2,
                groupCenterY - placeholderHeight / 2,
                centerX + placeholderWidth / 2,
                groupCenterY + placeholderHeight / 2};
        }
        return;
    }
    for (int target = 0; target < 9; ++target) {
        g_quickEditAnchorRects[target] = CalculatePickerRect(
            g_quickEditMonitor, kQuickEditPositionNames[target]);
    }
}

int QuickEditTargetAtPickerCenter() {
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RECT picker{};
    if (!g_pickerWindow || !GetWindowRect(g_pickerWindow, &picker)) {
        return -1;
    }
    LONG centerX = picker.left + (picker.right - picker.left) / 2;
    LONG centerY = picker.top + (picker.bottom - picker.top) / 2;
    if (g_carouselInterface && g_carouselView) {
        RECT carousel{};
        if (GetCarouselLayoutScreenRect(&carousel)) {
            centerX = carousel.left + (carousel.right - carousel.left) / 2;
            centerY = carousel.top + (carousel.bottom - carousel.top) / 2;
        }
    }
    std::int64_t nearestDistance = (std::numeric_limits<std::int64_t>::max)();
    int nearestTarget = -1;
    const int targetCount = g_carouselInterface ? 3 : 9;
    for (int target = 0; target < targetCount; ++target) {
        if (g_carouselInterface) {
            const std::int64_t dx = centerX -
                g_quickEditCarouselTargetCenters[target].x;
            const std::int64_t dy = centerY -
                g_quickEditCarouselTargetCenters[target].y;
            const std::int64_t distance = dx * dx + dy * dy;
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearestTarget = target;
            }
            continue;
        }
        const RECT& anchor = g_quickEditAnchorRects[target];
        const std::int64_t dx = centerX - (anchor.left +
            (anchor.right - anchor.left) / 2);
        const std::int64_t dy = centerY - (anchor.top +
            (anchor.bottom - anchor.top) / 2);
        const std::int64_t distance = dx * dx + dy * dy;
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestTarget = target;
        }
    }
    return nearestTarget;
}

namespace {
RECT GetCarouselQuickEditCarouselBounds();
}

bool IsQuickEditCarouselGrabPoint(POINT screenPoint) {
    if (!g_carouselView || !IsWindowVisible(g_carouselView)) {
        return false;
    }

    // The Carousel child is laid out as the card row's own viewport. Use its
    // window rectangle for the drag handle: the tighter visual-card union can
    // miss clicks in the row's gaps and varies with card perspective/scale.
    RECT cardRow{};
    bool onCardRow = GetCarouselLayoutScreenRect(&cardRow) &&
                     PtInRect(&cardRow, screenPoint);
    if (!onCardRow) {
        POINT pickerPoint = screenPoint;
        onCardRow = ScreenToClient(g_pickerWindow, &pickerPoint) &&
                    HitTestCarousel(pickerPoint) >= 0;
    }
    if (onCardRow) {
        return true;
    }

    if (!HasFloatingControlPanel()) {
        return false;
    }
    const HWND panelControls[] = {
        g_controlPanel, g_folderLabel, g_searchEdit, g_pageLabel};
    for (HWND control : panelControls) {
        RECT bounds{};
        if (control && IsWindowVisible(control) &&
            GetWindowRect(control, &bounds) && PtInRect(&bounds, screenPoint)) {
            return true;
        }
    }
    return false;
}

void PositionQuickEditShield(HWND picker) {
    if (!picker || !g_quickEditShield || !IsWindow(g_quickEditShield)) {
        return;
    }
    RECT pickerRect{};
    if (!GetWindowRect(picker, &pickerRect)) {
        return;
    }
    SetWindowPos(g_quickEditShield, HWND_TOPMOST,
                 pickerRect.left, pickerRect.top,
                 pickerRect.right - pickerRect.left,
                 pickerRect.bottom - pickerRect.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void InvalidateQuickEditOverlay() {
    if (g_quickEditOverlay) {
        // The overlay paints its complete surface in a back buffer; asking
        // Windows to erase it first exposes an unnecessary intermediate frame.
        InvalidateRect(g_quickEditOverlay, nullptr, FALSE);
    }
}


bool EnsureQuickEditD2DSurface(QuickEditD2DSurface& surface,
                               int width, int height) {
    if (width <= 0 || height <= 0) {
        return false;
    }
    if (!surface.dc) {
        surface.dc = CreateCompatibleDC(nullptr);
        if (!surface.dc) {
            return false;
        }
    }
    if (!surface.bitmap || surface.width != width ||
        surface.height != height) {
        if (surface.bitmap) {
            if (surface.previousBitmap) {
                SelectObject(surface.dc, surface.previousBitmap);
                surface.previousBitmap = nullptr;
            }
            DeleteObject(surface.bitmap);
            surface.bitmap = nullptr;
            surface.pixels = nullptr;
        }
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        surface.bitmap = CreateDIBSection(
            surface.dc, &info, DIB_RGB_COLORS,
            reinterpret_cast<void**>(&surface.pixels), nullptr, 0);
        if (!surface.bitmap || !surface.pixels) {
            return false;
        }
        surface.previousBitmap =
            SelectObject(surface.dc, surface.bitmap);
        if (!surface.previousBitmap ||
            surface.previousBitmap == HGDI_ERROR) {
            DeleteObject(surface.bitmap);
            surface.bitmap = nullptr;
            surface.pixels = nullptr;
            surface.previousBitmap = nullptr;
            return false;
        }
        surface.width = width;
        surface.height = height;
    }
    if (!g_pickerD2DFactory &&
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 g_pickerD2DFactory.put()))) {
        return false;
    }
    if (!surface.target) {
        const auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        if (FAILED(g_pickerD2DFactory->CreateDCRenderTarget(
                &properties, surface.target.put())) ||
            FAILED(surface.target->CreateSolidColorBrush(
                D2D1::ColorF(0, 0, 0, 1), surface.brush.put()))) {
            surface.brush = nullptr;
            surface.target = nullptr;
            return false;
        }
        surface.target->SetAntialiasMode(
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    }
    const RECT bounds{0, 0, width, height};
    return SUCCEEDED(surface.target->BindDC(surface.dc, &bounds));
}

void DestroyQuickEditD2DSurface(QuickEditD2DSurface& surface) {
    surface.target = nullptr;
    surface.brush = nullptr;
    if (surface.dc && surface.previousBitmap) {
        SelectObject(surface.dc, surface.previousBitmap);
    }
    if (surface.bitmap) {
        DeleteObject(surface.bitmap);
    }
    if (surface.dc) {
        DeleteDC(surface.dc);
    }
    surface.dc = nullptr;
    surface.bitmap = nullptr;
    surface.previousBitmap = nullptr;
    surface.pixels = nullptr;
    surface.width = 0;
    surface.height = 0;
}

D2D1_COLOR_F QuickEditD2DColor(COLORREF color) {
    return D2D1::ColorF(GetRValue(color) / 255.0f,
                        GetGValue(color) / 255.0f,
                        GetBValue(color) / 255.0f, 1.0f);
}

void QuickEditFillRoundedRect(QuickEditD2DSurface& surface,
                              const RECT& rect, float radius,
                              COLORREF fillColor,
                              COLORREF outlineColor,
                              float outlineWidth) {
    if (rect.right <= rect.left || rect.bottom <= rect.top) {
        return;
    }
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(
        D2D1::RectF((float)rect.left, (float)rect.top,
                    (float)rect.right, (float)rect.bottom),
        radius, radius);
    surface.brush->SetColor(QuickEditD2DColor(fillColor));
    surface.target->FillRoundedRectangle(&shape, surface.brush.get());
    if (outlineWidth > 0.0f) {
        surface.brush->SetColor(QuickEditD2DColor(outlineColor));
        surface.target->DrawRoundedRectangle(
            &shape, surface.brush.get(), outlineWidth);
    }
}

bool PublishQuickEditD2DSurface(HWND window,
                                const QuickEditD2DSurface& surface,
                                BYTE opacity) {
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RECT windowRect{};
    if (!window || !surface.dc || !GetWindowRect(window, &windowRect)) {
        return false;
    }
    HDC screenDc = GetDC(nullptr);
    if (!screenDc) {
        return false;
    }
    POINT destination{windowRect.left, windowRect.top};
    POINT source{0, 0};
    SIZE size{surface.width, surface.height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, AC_SRC_ALPHA};
    const BOOL updated = UpdateLayeredWindow(
        window, screenDc, &destination, &size, surface.dc,
        &source, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, screenDc);
    return updated != FALSE;
}

LRESULT CALLBACK QuickEditFrameProc(HWND hwnd, UINT message,
                                     WPARAM wParam, LPARAM lParam) {
    if (message == WM_ERASEBKGND) {
        return 1;
    }
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        BeginPaint(hwnd, &paint);
        RECT client{};
        GetClientRect(hwnd, &client);
        const int width = client.right - client.left;
        const int height = client.bottom - client.top;
        bool rendered = EnsureQuickEditD2DSurface(
            g_quickEditFrameSurface, width, height);
        if (rendered) {
            const size_t pixelBytes =
                (size_t)g_quickEditFrameSurface.width *
                (size_t)g_quickEditFrameSurface.height * 4;
            std::memset(g_quickEditFrameSurface.pixels, 0, pixelBytes);
            RECT transparentOverlap{};
            bool clearOverlap = false;
            ID2D1DCRenderTarget* target =
                g_quickEditFrameSurface.target.get();
            target->BeginDraw();
            target->SetTransform(D2D1::Matrix3x2F::Identity());
            target->Clear(D2D1::ColorF(0, 0, 0, 0));

            if (g_quickEditActive && g_quickEditTarget >= 0 &&
                g_quickEditTarget < 9) {
                const float inset = 3.0f;
                const D2D1_ROUNDED_RECT outline = D2D1::RoundedRect(
                    D2D1::RectF(inset, inset,
                                (float)width - inset,
                                (float)height - inset),
                    std::max(0.0f,
                        g_quickEditPickerCornerDiameter / 2.0f - inset),
                    std::max(0.0f,
                        g_quickEditPickerCornerDiameter / 2.0f - inset));
                g_quickEditFrameSurface.brush->SetColor(
                    QuickEditD2DColor(g_accent));
                target->DrawRoundedRectangle(
                    &outline, g_quickEditFrameSurface.brush.get(), 6.0f);

                RECT frameRect{};
                RECT pickerRect{};
                ScopedDpiAwarenessContext dpiContext(
                    DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
                if (!g_carouselInterface &&
                    GetWindowRect(hwnd, &frameRect) &&
                    GetWindowRect(g_pickerWindow, &pickerRect)) {
                    const RECT& targetRect =
                        g_quickEditAnchorRects[g_quickEditTarget];
                    const bool aligned =
                        std::abs(pickerRect.left - targetRect.left) <= 4 &&
                        std::abs(pickerRect.top - targetRect.top) <= 4 &&
                        std::abs(pickerRect.right - targetRect.right) <= 4 &&
                        std::abs(pickerRect.bottom - targetRect.bottom) <= 4;
                    RECT overlap{};
                    if (!aligned && IntersectRect(
                            &overlap, &frameRect, &pickerRect)) {
                        transparentOverlap = {
                            overlap.left - frameRect.left,
                            overlap.top - frameRect.top,
                            overlap.right - frameRect.left,
                            overlap.bottom - frameRect.top};
                        clearOverlap = true;
                    }
                }
            }
            const HRESULT drawResult = target->EndDraw();
            rendered = SUCCEEDED(drawResult);
            if (FAILED(drawResult)) {
                g_quickEditFrameSurface.brush = nullptr;
                g_quickEditFrameSurface.target = nullptr;
            }
            if (rendered && clearOverlap) {
                const int left = std::clamp(
                    (int)transparentOverlap.left, 0, width);
                const int top = std::clamp(
                    (int)transparentOverlap.top, 0, height);
                const int right = std::clamp(
                    (int)transparentOverlap.right, 0, width);
                const int bottom = std::clamp(
                    (int)transparentOverlap.bottom, 0, height);
                for (int y = top; y < bottom; ++y) {
                    BYTE* row = g_quickEditFrameSurface.pixels +
                        ((size_t)y * width + left) * 4;
                    std::memset(row, 0, (size_t)(right - left) * 4);
                }
            }
            if (rendered && !PublishQuickEditD2DSurface(
                    hwnd, g_quickEditFrameSurface, 255)) {
                rendered = false;
            }
        }
        if (!rendered) {
            static bool loggedFailure = false;
            if (!loggedFailure) {
                Wh_Log(L"Quick Edit Direct2D frame rendering failed");
                loggedFailure = true;
            }
        }
        EndPaint(hwnd, &paint);
        return 0;
    }
    if (message == WM_NCDESTROY) {
        DestroyQuickEditD2DSurface(g_quickEditFrameSurface);
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void PositionQuickEditFrame() {
    if (g_carouselInterface) {
        if (g_quickEditFrameWindow) {
            ShowWindow(g_quickEditFrameWindow, SW_HIDE);
        }
        return;
    }
    if (!g_quickEditActive || g_quickEditTarget < 0 ||
        g_quickEditTarget >= 9 || !g_quickEditMonitor) {
        if (g_quickEditFrameWindow) {
            ShowWindow(g_quickEditFrameWindow, SW_HIDE);
        }
        return;
    }

    const RECT& target = g_quickEditAnchorRects[g_quickEditTarget];
    const int width = target.right - target.left;
    const int height = target.bottom - target.top;
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!g_quickEditFrameWindow) {
        g_quickEditFrameWindow = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                WS_EX_LAYERED,
            kQuickEditFrameClass, L"", WS_POPUP,
            target.left, target.top, width, height,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!g_quickEditFrameWindow) {
            return;
        }
    }
    SetWindowPos(g_quickEditFrameWindow, HWND_TOPMOST,
                 target.left, target.top, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_quickEditFrameWindow, nullptr, FALSE);
}

LRESULT CALLBACK QuickEditOverlayProc(HWND hwnd, UINT message,
                                       WPARAM wParam, LPARAM lParam) {
    if (message == WM_ERASEBKGND) {
        return 1;
    }
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        BeginPaint(hwnd, &paint);
        RECT client{};
        GetClientRect(hwnd, &client);
        const int width = client.right - client.left;
        const int height = client.bottom - client.top;
        bool rendered = EnsureQuickEditD2DSurface(
            g_quickEditOverlaySurface, width, height);
        if (rendered) {
            ID2D1DCRenderTarget* target =
                g_quickEditOverlaySurface.target.get();
            target->BeginDraw();
            target->SetTransform(D2D1::Matrix3x2F::Identity());
            target->Clear(QuickEditD2DColor(RGB(19, 20, 32)));

            if (g_carouselInterface) {
                const int monitorLeft = g_quickEditMonitorRect.left;
                const int monitorTop = g_quickEditMonitorRect.top;
                for (int targetIndex = 0; targetIndex < 3; ++targetIndex) {
                    RECT placeholder =
                        g_quickEditCarouselPlaceholderRects[targetIndex];
                    OffsetRect(&placeholder, -monitorLeft, -monitorTop);
                    const bool active = targetIndex == g_quickEditTarget;
                    const float corner = (float)std::max<LONG>(
                        18, (placeholder.bottom - placeholder.top) / 3) / 2.0f;
                    QuickEditFillRoundedRect(
                        g_quickEditOverlaySurface, placeholder, corner,
                        active ? QuickEditActiveFillColor() : g_surface,
                        active ? g_accent : g_muted, active ? 3.0f : 1.0f);
                }
            } else {
                const int workWidth = g_quickEditWorkRect.right -
                                      g_quickEditWorkRect.left;
                const int workHeight = g_quickEditWorkRect.bottom -
                                       g_quickEditWorkRect.top;
                if (workWidth > 0 && workHeight > 0) {
                    int centerX[9]{};
                    int centerY[9]{};
                    for (int targetIndex = 0; targetIndex < 9;
                         ++targetIndex) {
                        const RECT& anchor =
                            g_quickEditAnchorRects[targetIndex];
                        centerX[targetIndex] =
                            (anchor.left + anchor.right) / 2 -
                            g_quickEditMonitorRect.left;
                        centerY[targetIndex] =
                            (anchor.top + anchor.bottom) / 2 -
                            g_quickEditMonitorRect.top;
                    }
                    const int minHorizontalSpacing = std::min(
                        centerX[1] - centerX[0], centerX[2] - centerX[1]);
                    const int minVerticalSpacing = std::min(
                        centerY[3] - centerY[0], centerY[6] - centerY[3]);
                    const int baseInactiveWidth = (workWidth / 3) * 90 / 100;
                    const int baseInactiveHeight =
                        (workHeight / 3) * 88 / 100;
                    const int safeInactiveHeight = std::max(
                        48, 2 * minVerticalSpacing -
                                g_quickEditPickerHeight - 12);
                    const int inactiveBoxHeight = std::min(
                        baseInactiveHeight, safeInactiveHeight);
                    const int safeInactiveWidth = std::max(
                        48, 2 * minHorizontalSpacing -
                                g_quickEditPickerWidth - 12);
                    const int inactiveBoxWidth = std::min({
                        baseInactiveWidth, safeInactiveWidth,
                        std::max(48, inactiveBoxHeight * 195 / 100)});
                    const int corner = std::max(
                        14, std::min(inactiveBoxWidth,
                                     inactiveBoxHeight) / 12);
                    for (int targetIndex = 0; targetIndex < 9;
                         ++targetIndex) {
                        const bool active =
                            targetIndex == g_quickEditTarget;
                        const int boxWidth = active
                            ? g_quickEditPickerWidth : inactiveBoxWidth;
                        const int boxHeight = active
                            ? g_quickEditPickerHeight : inactiveBoxHeight;
                        const int targetCenterX = active
                            ? (g_quickEditAnchorRects[targetIndex].left +
                               g_quickEditAnchorRects[targetIndex].right) / 2 -
                                  g_quickEditMonitorRect.left
                            : centerX[targetIndex];
                        const int targetCenterY = active
                            ? (g_quickEditAnchorRects[targetIndex].top +
                               g_quickEditAnchorRects[targetIndex].bottom) / 2 -
                                  g_quickEditMonitorRect.top
                            : centerY[targetIndex];
                        const RECT box{
                            targetCenterX - boxWidth / 2,
                            targetCenterY - boxHeight / 2,
                            targetCenterX + boxWidth / 2,
                            targetCenterY + boxHeight / 2};
                        const int cornerDiameter = active
                            ? g_quickEditPickerCornerDiameter : corner * 2;
                        QuickEditFillRoundedRect(
                            g_quickEditOverlaySurface, box,
                            cornerDiameter / 2.0f,
                            active ? QuickEditActiveFillColor() : g_surface,
                            active ? g_accent : g_muted,
                            active ? 2.0f : 1.0f);
                    }
                }
            }
            const HRESULT drawResult = target->EndDraw();
            rendered = SUCCEEDED(drawResult);
            if (FAILED(drawResult)) {
                g_quickEditOverlaySurface.brush = nullptr;
                g_quickEditOverlaySurface.target = nullptr;
            }
            if (rendered && !PublishQuickEditD2DSurface(
                    hwnd, g_quickEditOverlaySurface, 132)) {
                rendered = false;
            }
        }
        if (!rendered) {
            static bool loggedFailure = false;
            if (!loggedFailure) {
                Wh_Log(L"Quick Edit Direct2D overlay rendering failed");
                loggedFailure = true;
            }
        }
        EndPaint(hwnd, &paint);
        return 0;
    }
    if (message == WM_NCDESTROY) {
        DestroyQuickEditD2DSurface(g_quickEditOverlaySurface);
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void PersistQuickEditPosition() {
    const std::wstring positionKey = UserStorageName(L"pickerPosition");
    if (!positionKey.empty()) {
        Wh_SetStringValue(positionKey.c_str(), g_pickerPosition.c_str());
    }
}

void PersistCarouselQuickEditPosition() {
    const std::wstring positionKey = UserStorageName(L"carouselPosition");
    if (!positionKey.empty()) {
        Wh_SetStringValue(positionKey.c_str(), g_carouselPosition.c_str());
    }
}

void OffsetCarouselQuickEditChild(HWND child, int dx, int dy) {
    if (!child || !IsWindowVisible(child)) {
        return;
    }
    RECT rect{};
    if (!GetWindowRect(child, &rect)) {
        return;
    }
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&rect), 2);
    // Repaint only the moved child and exposed parent area. The carousel uses
    // an off-screen buffer, so its new position is published as one frame.
    SetWindowPos(child, nullptr, rect.left + dx, rect.top + dy, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
}

void MovePickerChildByOffset(HWND child, int dx, int dy) {
    if (!child || !IsWindow(child) || (!dx && !dy)) return;
    RECT rect{};
    if (!GetWindowRect(child, &rect)) return;
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&rect), 2);
    SetWindowPos(child, nullptr, rect.left + dx, rect.top + dy, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
}

void OffsetFloatingPanelChildren(int dy) {
    const HWND children[] = {
        g_controlPanel, g_folderLabel, g_searchEdit, g_pageLabel};
    for (HWND child : children) MovePickerChildByOffset(child, 0, dy);
    PositionPickerBackdrop();
    InvalidateRect(g_pickerWindow, nullptr, FALSE);
}

void StartFloatingPanelEntrance() {
    if (!HasFloatingControlPanel() || !g_controlPanel ||
        g_carouselGeometryAnimationActive) {
        return;
    }
    g_floatingPanelEntranceActive = true;
    g_floatingPanelEntranceStarted = GetTickCount64();
    // The controls settle toward the cards: from below when the panel sits
    // below the Carousel, and from above when it sits above the cards.
    g_floatingPanelEntranceStartOffsetY =
        g_carouselInterface && g_carouselPosition == L"bottom" ? 10 : -10;
    g_floatingPanelEntranceCurrentOffsetY =
        g_floatingPanelEntranceStartOffsetY;
    OffsetFloatingPanelChildren(g_floatingPanelEntranceCurrentOffsetY);
}

void UpdateFloatingPanelEntrance(ULONGLONG now) {
    if (!g_floatingPanelEntranceActive) return;
    const ULONGLONG duration = std::max<ULONGLONG>(
        1, g_pickerSubviewEntranceDurationMs);
    const ULONGLONG elapsed = now > g_floatingPanelEntranceStarted
        ? now - g_floatingPanelEntranceStarted : 0;
    const float linear = std::clamp((float)elapsed / (float)duration,
                                    0.0f, 1.0f);
    const float eased = 1.0f - std::pow(1.0f - linear, 3.0f);
    const int targetOffset = (int)std::lround(
        g_floatingPanelEntranceStartOffsetY * (1.0f - eased));
    const int delta = targetOffset - g_floatingPanelEntranceCurrentOffsetY;
    if (delta) {
        g_floatingPanelEntranceCurrentOffsetY = targetOffset;
        OffsetFloatingPanelChildren(delta);
    }
    if (linear >= 1.0f) {
        g_floatingPanelEntranceActive = false;
        g_floatingPanelEntranceCurrentOffsetY = 0;
        PositionPickerBackdrop();
    }
}

bool CaptureCarouselWindowRects(CarouselWindowRects* rects) {
    if (!rects || !g_pickerWindow) return false;
    g_carouselGeometryWindows = {
        g_carouselView, g_controlPanel, g_folderLabel, g_searchEdit,
        g_pageLabel};
    bool capturedAny = false;
    for (size_t i = 0; i < g_carouselGeometryWindows.size(); ++i) {
        RECT rect{};
        HWND child = g_carouselGeometryWindows[i];
        if (!child || !IsWindow(child) || !GetWindowRect(child, &rect)) {
            (*rects)[i] = {};
            continue;
        }
        MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                        reinterpret_cast<POINT*>(&rect), 2);
        (*rects)[i] = i == 0 && g_carouselInterface &&
            !IsRectEmpty(&g_carouselLayoutRect) ? g_carouselLayoutRect : rect;
        capturedAny = true;
    }
    return capturedAny;
}

void MoveCarouselLayoutWindow(HWND window, int x, int y, int width,
                              int height, BOOL repaint) {
    if (g_captureCarouselLayoutOnly && window) {
        for (size_t i = 0; i < g_carouselGeometryWindows.size(); ++i) {
            if (g_carouselGeometryWindows[i] == window) {
                g_carouselLayoutCapturedRects[i] = {
                    x, y, x + width, y + height};
                return;
            }
        }
    }
    if (window && window == g_carouselView && g_carouselInterface) {
        g_carouselLayoutRect = {x, y, x + width, y + height};
        RECT client{};
        if (GetClientRect(g_pickerWindow, &client) && !IsRectEmpty(&client)) {
            RECT current{};
            if (GetWindowRect(window, &current)) {
                MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                                reinterpret_cast<POINT*>(&current), 2);
                if (EqualRect(&current, &client)) return;
            }
            MoveWindow(window, 0, 0, client.right, client.bottom, repaint);
            return;
        }
    }
    MoveWindow(window, x, y, width, height, repaint);
}

void ApplyCarouselWindowRects(const CarouselWindowRects& rects,
                              bool noRedraw) {
    CarouselMotionMeasure geometryMeasure(
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.geometryMoveCount : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.geometryMoveTotalMs : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.geometryMoveMaxMs : nullptr);
    if (g_carouselInterface && !IsRectEmpty(&rects[0])) {
        g_carouselLayoutRect = rects[0];
    }
    HDWP deferred = BeginDeferWindowPos(
        static_cast<int>(g_carouselGeometryWindows.size()));
    bool batchReady = deferred != nullptr;
    UINT movedCount = 0;
    g_carouselGeometrySizeChanged.fill(false);
    for (size_t i = 0; i < g_carouselGeometryWindows.size(); ++i) {
        if (i == 0 && g_carouselInterface) continue;
        HWND child = g_carouselGeometryWindows[i];
        const RECT& rect = rects[i];
        if (!child || !IsWindow(child) || rect.right <= rect.left ||
            rect.bottom <= rect.top) {
            continue;
        }
        ++movedCount;
        RECT currentClient{};
        if (GetClientRect(child, &currentClient)) {
            g_carouselGeometrySizeChanged[i] =
                currentClient.right - currentClient.left !=
                    rect.right - rect.left ||
                currentClient.bottom - currentClient.top !=
                    rect.bottom - rect.top;
        }
        if (batchReady) {
            deferred = DeferWindowPos(
                deferred, child, nullptr, rect.left, rect.top,
                rect.right - rect.left, rect.bottom - rect.top,
                SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER |
                    (noRedraw ? SWP_NOREDRAW : 0));
            batchReady = deferred != nullptr;
        }
    }
    bool batchApplied = batchReady && EndDeferWindowPos(deferred);
    if (!batchApplied) {
        for (size_t i = 0; i < g_carouselGeometryWindows.size(); ++i) {
            if (i == 0 && g_carouselInterface) continue;
            HWND child = g_carouselGeometryWindows[i];
            const RECT& rect = rects[i];
            if (!child || !IsWindow(child) || rect.right <= rect.left ||
                rect.bottom <= rect.top) {
                continue;
            }
            MoveWindow(child, rect.left, rect.top,
                       rect.right - rect.left, rect.bottom - rect.top,
                       !noRedraw);
        }
    }
    if (g_carouselMotionDiag.active && movedCount > 1) {
        g_carouselMotionDiag.geometryMoveCount += movedCount - 1;
    }
}

void UpdateCarouselGeometryDamage() {
    LARGE_INTEGER damageStart{};
    const bool measureDamage = g_carouselMotionDiag.active &&
        QueryPerformanceCounter(&damageStart);
    // Let the parent accumulate the invalid regions caused by intermediate
    // moves. Repaint them synchronously once the geometry animation settles,
    // avoiding a costly parent paint on every frame.
    if (!g_carouselGeometryAnimationActive && g_pickerWindow &&
        IsWindowVisible(g_pickerWindow)) {
        LARGE_INTEGER start{};
        const bool measure = g_carouselMotionDiag.active &&
            QueryPerformanceCounter(&start);
        UpdateWindow(g_pickerWindow);
        if (measure && g_carouselMotionDiag.active) {
            LARGE_INTEGER end{};
            QueryPerformanceCounter(&end);
            auto& diag = g_carouselMotionDiag;
            const double ms = CarouselDiagElapsedMs(start, end);
            ++diag.parentUpdateCount;
            diag.parentUpdateTotalMs += ms;
            diag.parentUpdateMaxMs = std::max(diag.parentUpdateMaxMs, ms);
        }
    }
    // Remember panel children that need a layout repaint, but avoid doing
    // that synchronous work on every intermediate geometry frame. Repaint
    // them once after the animation reaches its final size.
    for (size_t i = 1; i < g_carouselGeometryWindows.size(); ++i) {
        HWND child = g_carouselGeometryWindows[i];
        if (g_carouselGeometrySizeChanged[i]) {
            g_carouselGeometryRepaintPending[i] = true;
        }
        if (!g_carouselGeometryAnimationActive &&
            g_carouselGeometryRepaintPending[i] && child &&
            IsWindow(child) && IsWindowVisible(child)) {
            LARGE_INTEGER start{};
            const bool measure = g_carouselMotionDiag.active &&
                QueryPerformanceCounter(&start);
            UpdateWindow(child);
            if (measure && g_carouselMotionDiag.active) {
                LARGE_INTEGER end{};
                QueryPerformanceCounter(&end);
                auto& diag = g_carouselMotionDiag;
                const double ms = CarouselDiagElapsedMs(start, end);
                ++diag.childUpdateCount[i];
                diag.childUpdateTotalMs[i] += ms;
                diag.childUpdateMaxMs[i] =
                    std::max(diag.childUpdateMaxMs[i], ms);
            }
            g_carouselGeometryRepaintPending[i] = false;
        }
    }
    if (measureDamage && g_carouselMotionDiag.active) {
        LARGE_INTEGER end{};
        QueryPerformanceCounter(&end);
        const double ms = CarouselDiagElapsedMs(damageStart, end);
        auto& diag = g_carouselMotionDiag;
        ++diag.geometryDamageCount;
        diag.geometryDamageTotalMs += ms;
        diag.geometryDamageMaxMs = std::max(diag.geometryDamageMaxMs, ms);
    }
}

void StartCarouselGeometryAnimation(const CarouselWindowRects& start,
                                    const CarouselWindowRects& target) {
    BeginCarouselMotionDiagnostics();
    g_carouselGeometryRepaintPending.fill(false);
    g_carouselGeometryStartRects = start;
    g_carouselGeometryTargetRects = target;
    g_carouselGeometryAnimationStarted = GetTickCount64();
    g_carouselGeometryAnimationActive = true;
    g_carouselMorphCanvasRectsValid = g_carouselInterface &&
                                      g_carouselStyleMorphActive &&
                                      g_carouselView &&
                                      start[0].right > start[0].left &&
                                      start[0].bottom > start[0].top &&
                                      target[0].right > target[0].left &&
                                      target[0].bottom > target[0].top;
    if (g_carouselMorphCanvasRectsValid) {
        g_carouselMorphCanvasFromRect = start[0];
        g_carouselMorphCanvasTargetRect = target[0];
        // The panel and card geometry now share the same animation clock.
        g_carouselStyleMorphStarted = g_carouselGeometryAnimationStarted;
    }
    g_floatingPanelEntranceActive = false;
    if (!SetTimer(g_pickerWindow, kCarouselAnimationTimer,
                      kCarouselAnimationTimerIntervalMs, nullptr)) {
        g_carouselGeometryAnimationActive = false;
        g_carouselMorphCanvasRectsValid = false;
        ApplyCarouselWindowRects(target);
        PositionPickerBackdrop();
        RepaintPickerLayout(g_pickerWindow);
        FinishCarouselMotionDiagnostics();
        return;
    }
    PositionPickerBackdrop();
    // Publish the source pose before the first animated tick.
    if (g_carouselView && IsWindowVisible(g_carouselView)) {
        ++g_carouselMotionDiag.carouselInvalidations;
        RedrawWindow(g_carouselView, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
        if (g_carouselMorphCanvasRectsValid) {
            // Ensure DWM has committed the prepared source-style canvas at
            // its union bounds before the animation timer can publish its
            // first interpolated frame.
            DwmFlush();
        }
    }
}

void OffsetCarouselQuickEditGroup(int dx, int dy) {
    // The layered canvas stays fixed. Move the card layout inside it so
    // rendering, hit testing, and snap selection use the same position.
    OffsetRect(&g_carouselLayoutRect, dx, dy);
    const HWND children[] = {
        g_controlPanel, g_folderLabel, g_searchEdit, g_pageLabel};
    for (HWND child : children) {
        OffsetCarouselQuickEditChild(child, dx, dy);
    }

    // A separately composed Acrylic/Mica control surface is a top-level
    // backdrop, so move its cached surface alongside the panel as well.
    if (g_controlPanelBackdropWindow && g_controlPanel &&
        IsWindowVisible(g_controlPanelBackdropWindow) &&
        IsWindowVisible(g_controlPanel)) {
        RECT panel{};
        if (GetWindowRect(g_controlPanel, &panel)) {
            SetWindowPos(g_controlPanelBackdropWindow, g_pickerWindow,
                         panel.left, panel.top,
                         panel.right - panel.left,
                         panel.bottom - panel.top,
                         SWP_NOACTIVATE | SWP_NOREDRAW);
        }
    }
    if (g_statusPanelBackdropWindow && g_pageLabel &&
        IsWindowVisible(g_statusPanelBackdropWindow) &&
        IsWindowVisible(g_pageLabel)) {
        RECT status{};
        if (GetWindowRect(g_pageLabel, &status)) {
            SetWindowPos(g_statusPanelBackdropWindow, g_pickerWindow,
                         status.left, status.top,
                         status.right - status.left,
                         status.bottom - status.top,
                         SWP_NOACTIVATE | SWP_NOREDRAW);
        }
    }
    if (g_carouselView) {
        RedrawWindow(g_carouselView, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
    }
}

void SetCarouselQuickEditPanelOrder(bool panelAboveCarousel) {
    if (!g_pickerWindow || !g_carouselView || !g_controlPanel ||
        !HasFloatingControlPanel()) {
        return;
    }

    RECT carousel{};
    RECT panel{};
    if (!GetCarouselLayoutScreenRect(&carousel) ||
        !GetWindowRect(g_controlPanel, &panel)) {
        return;
    }
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&carousel), 2);
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&panel), 2);
    const bool searchOnly = IsSearchOnlyFloatingPanel();
    const int panelWidth = panel.right - panel.left;
    const int panelHeight = panel.bottom - panel.top;
    const int carouselTop = carousel.top;
    const int carouselBottom = carousel.bottom;
    const int carouselHeight = carouselBottom - carouselTop;
    const int panelLeft = panel.left;
    const int panelInset = searchOnly ? 12 : 14;
    const int controlHeight = searchOnly ? 40 : 42;
    const int headerTopInset = searchOnly ? 12 : 8;
    int panelTop = panelAboveCarousel
        ? carouselTop - panelHeight - 20
        : carouselBottom + 20;
    const int headerLeft = panelLeft + panelInset;
    const int headerWidth = panelWidth - panelInset * 2;
    const int headerTop = panelTop + headerTopInset;

    MoveWindow(g_controlPanel, panelLeft, panelTop, panelWidth,
               panelHeight, FALSE);
    MoveCarouselLayoutWindow(g_carouselView, carousel.left, carouselTop,
               carousel.right - carousel.left, carouselHeight, FALSE);
    g_breadcrumbSearchButtonRect = {
        headerWidth - kBreadcrumbSearchButtonWidth, 0,
        headerWidth, controlHeight};
    MoveWindow(g_folderLabel, headerLeft, headerTop,
               headerWidth, controlHeight, FALSE);
    if (g_searchEdit) {
        if (searchOnly) {
            MoveWindow(g_searchEdit,
                       headerLeft + kBreadcrumbSearchEditInset,
                       headerTop + SearchEditTopInset(controlHeight),
                       std::max(1, headerWidth -
                           kBreadcrumbSearchButtonWidth -
                           kBreadcrumbSearchEditInset - 5),
                       kBreadcrumbSearchEditHeight, FALSE);
        } else {
            MoveWindow(g_searchEdit,
                       headerLeft + headerWidth -
                           kBreadcrumbSearchButtonWidth -
                           kBreadcrumbSearchEditWidth +
                           kBreadcrumbSearchEditInset,
                       headerTop + SearchEditTopInset(controlHeight),
                       kBreadcrumbSearchEditWidth -
                           kBreadcrumbSearchEditInset - 5,
                       kBreadcrumbSearchEditHeight, FALSE);
        }
    }
    MoveWindow(g_pageLabel, panelLeft + panelInset,
               panelTop + (searchOnly ? kSearchOnlyFooterTop : kFullPanelFooterTop),
               headerWidth, searchOnly ? kSearchOnlyFooterHeight : kPickerFooterHeight,
               FALSE);

    PositionPickerBackdrop();
    // Redraw once when the panel switches sides. Normal pointer movement
    // continues using the cached child surfaces between these transitions.
    RedrawWindow(g_pickerWindow, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN |
                     RDW_UPDATENOW);
    if (g_controlPanelBackdropWindow &&
        IsWindowVisible(g_controlPanelBackdropWindow)) {
        RedrawWindow(g_controlPanelBackdropWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW);
    }
    if (g_statusPanelBackdropWindow &&
        IsWindowVisible(g_statusPanelBackdropWindow)) {
        RedrawWindow(g_statusPanelBackdropWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW);
    }
}

RECT GetCarouselQuickEditFloatingPanelRect() {
    RECT result{};
    bool hasRect = false;
    const HWND children[] = {
        g_controlPanel, g_folderLabel, g_searchEdit, g_pageLabel};
    for (HWND child : children) {
        RECT childRect{};
        if (!child || !IsWindowVisible(child) ||
            !GetWindowRect(child, &childRect)) {
            continue;
        }
        if (!hasRect) {
            result = childRect;
            hasRect = true;
        } else {
            RECT combined{};
            UnionRect(&combined, &result, &childRect);
            result = combined;
        }
    }
    return result;
}

void ConstrainCarouselQuickEditDrag(int* dx, int* dy) {
    if (!dx || !dy) {
        return;
    }

    // Keep the visible card row within the monitor. The floating controls
    // move around the row when they approach an edge, so they must not shrink
    // the row's available drag range.
    RECT cardRow = GetCarouselQuickEditCarouselBounds();
    if (cardRow.right > cardRow.left && cardRow.bottom > cardRow.top) {
        const LONG minDx = g_quickEditWorkRect.left - cardRow.left;
        const LONG maxDx = g_quickEditWorkRect.right - cardRow.right;
        const LONG minDy = g_quickEditWorkRect.top - cardRow.top;
        const LONG maxDy = g_quickEditWorkRect.bottom - cardRow.bottom;
        if (minDx <= maxDx) {
            *dx = (int)std::clamp<LONG>((LONG)*dx, minDx, maxDx);
        } else {
            *dx = 0;
        }
        if (minDy <= maxDy) {
            *dy = (int)std::clamp<LONG>((LONG)*dy, minDy, maxDy);
        } else {
            *dy = 0;
        }
    }

    if (!*dy || !HasFloatingControlPanel()) {
        return;
    }

    RECT panel = GetCarouselQuickEditFloatingPanelRect();
    if (panel.right <= panel.left || panel.bottom <= panel.top) {
        return;
    }
    const UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    const LONG edgeMargin = MulDiv(24, dpi ? dpi : 96, 96);
    bool panelAbove = g_quickEditPanelAboveCarousel;
    if (!panelAbove && panel.bottom + *dy >=
                           g_quickEditWorkRect.bottom - edgeMargin) {
        panelAbove = true;
    } else if (panelAbove && panel.top + *dy <=
                                  g_quickEditWorkRect.top + edgeMargin) {
        panelAbove = false;
    }
    if (panelAbove != g_quickEditPanelAboveCarousel) {
        SetCarouselQuickEditPanelOrder(panelAbove);
        g_quickEditPanelAboveCarousel = panelAbove;
    }
}

LRESULT CALLBACK QuickEditShieldProc(HWND hwnd, UINT message,
                                      WPARAM wParam, LPARAM lParam) {
    if (message == WM_MOUSEWHEEL || message == WM_RBUTTONDOWN ||
        message == WM_RBUTTONUP || message == WM_MBUTTONDOWN ||
        message == WM_MBUTTONUP) {
        return 0;
    }
    if (message == WM_ERASEBKGND) {
        return 1;
    }
    if (message == WM_LBUTTONDOWN) {
        ScopedDpiAwarenessContext dpiContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        if (g_carouselInterface) {
            POINT cursor{};
            GetCursorPos(&cursor);
            if (!IsQuickEditCarouselGrabPoint(cursor)) {
                // The visible cards row remains a grab target even when the
                // floating panel is disabled. Panel controls also remain
                // available when the panel is enabled.
                return 0;
            }
        }
        g_quickEditDragging = true;
        GetCursorPos(&g_quickEditDragOrigin);
        g_quickEditLastCursor = g_quickEditDragOrigin;
        g_quickEditLastCarouselMove = GetTickCount64();
        GetWindowRect(g_pickerWindow, &g_quickEditPickerOrigin);
        if (g_carouselInterface) {
            InvalidateQuickEditOverlay();
        }
        SetCapture(hwnd);
        return 0;
    }
    if (message == WM_MOUSEMOVE && g_quickEditDragging &&
        (wParam & MK_LBUTTON)) {
        ScopedDpiAwarenessContext dpiContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        POINT cursor{};
        GetCursorPos(&cursor);
        if (g_carouselInterface) {
            int dx = cursor.x - g_quickEditLastCursor.x;
            int dy = cursor.y - g_quickEditLastCursor.y;
            ConstrainCarouselQuickEditDrag(&dx, &dy);
            const ULONGLONG now = GetTickCount64();
            constexpr ULONGLONG kCarouselDragFrameIntervalMs = 16;
            if ((dx || dy) &&
                now - g_quickEditLastCarouselMove >=
                    kCarouselDragFrameIntervalMs) {
                OffsetCarouselQuickEditGroup(dx, dy);
                g_quickEditLastCursor = cursor;
                g_quickEditLastCarouselMove = now;
                InvalidateQuickEditOverlay();
            }
            const int target = QuickEditTargetAtPickerCenter();
            if (target != g_quickEditTarget) {
                g_quickEditTarget = target;
                InvalidateQuickEditOverlay();
            }
        } else {
            RECT pickerRect{};
            GetWindowRect(g_pickerWindow, &pickerRect);
            const LONG pickerWidth = pickerRect.right - pickerRect.left;
            const LONG pickerHeight = pickerRect.bottom - pickerRect.top;
            LONG x = g_quickEditPickerOrigin.left +
                     cursor.x - g_quickEditDragOrigin.x;
            LONG y = g_quickEditPickerOrigin.top +
                     cursor.y - g_quickEditDragOrigin.y;
            const LONG maxX = std::max<LONG>(g_quickEditWorkRect.left,
                g_quickEditWorkRect.right - pickerWidth);
            const LONG maxY = std::max<LONG>(g_quickEditWorkRect.top,
                g_quickEditWorkRect.bottom - pickerHeight);
            x = std::clamp<LONG>(x, g_quickEditWorkRect.left, maxX);
            y = std::clamp<LONG>(y, g_quickEditWorkRect.top, maxY);
            SetWindowPos(g_pickerWindow, nullptr, (int)x, (int)y, 0, 0,
                         SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
        }
        if (!g_carouselInterface) {
            const int target = QuickEditTargetAtPickerCenter();
            if (target != g_quickEditTarget) {
                g_quickEditTarget = target;
                InvalidateQuickEditOverlay();
            }
            PositionQuickEditFrame();
        }
        return 0;
    }
    if (message == WM_LBUTTONUP && g_quickEditDragging) {
        g_quickEditDragging = false;
        ReleaseCapture();
        if (g_carouselInterface) {
            POINT cursor{};
            GetCursorPos(&cursor);
            int dx = cursor.x - g_quickEditLastCursor.x;
            int dy = cursor.y - g_quickEditLastCursor.y;
            ConstrainCarouselQuickEditDrag(&dx, &dy);
            if (dx || dy) {
                OffsetCarouselQuickEditGroup(dx, dy);
                g_quickEditLastCursor = cursor;
            }
        }
        g_quickEditTarget = QuickEditTargetAtPickerCenter();
        bool positionCommitted = false;
        static const wchar_t* positions[9] = {
            L"top-left", L"top-center", L"top-right",
            L"middle-left", L"center", L"middle-right",
            L"bottom-left", L"bottom-center", L"bottom-right"};
        if (g_carouselInterface && g_quickEditTarget >= 0 &&
            g_quickEditTarget < 3) {
            CarouselWindowRects startCarouselRects{};
            const bool animateCarouselPosition =
                CaptureCarouselWindowRects(&startCarouselRects);
            if (animateCarouselPosition) {
                g_carouselGeometryAnimationActive = true;
                g_suppressPickerLayoutRepaint = true;
                g_carouselLayoutCapturedRects = startCarouselRects;
                g_captureCarouselLayoutOnly = true;
            }
            // Keep the previous panel footprint before the snap. In the
            // transparent fullscreen canvas, moving the child with repaint
            // disabled can otherwise leave its old edge visible over the
            // desktop until another interaction happens.
            const bool hadVisiblePanelBackdrop =
                g_controlPanelBackdropWindow &&
                IsWindowVisible(g_controlPanelBackdropWindow);
            if (hadVisiblePanelBackdrop) {
                // DWM's accent surface may retain a thin outline at its old
                // bounds when it is moved between Carousel anchors. Hide it
                // for the geometry change so it is recreated at the target.
                ShowWindow(g_controlPanelBackdropWindow, SW_HIDE);
            }
            static const wchar_t* carouselPositions[3] = {
                L"top", L"center", L"bottom"};
            g_carouselPosition = carouselPositions[g_quickEditTarget];
            PersistCarouselQuickEditPosition();
            positionCommitted = true;
            PositionPickerWindow(g_quickEditMonitor);
            // Recompute the destination rects, then move the Carousel and
            // attached controls together using the existing animation timer.
            LayoutPickerChildren(g_pickerWindow);
            if (animateCarouselPosition) {
                g_captureCarouselLayoutOnly = false;
                g_suppressPickerLayoutRepaint = false;
                StartCarouselGeometryAnimation(startCarouselRects,
                                               g_carouselLayoutCapturedRects);
            }
        } else if (!g_carouselInterface && g_quickEditTarget >= 0 &&
                   g_quickEditTarget < 9) {
            g_pickerPosition = positions[g_quickEditTarget];
            PersistQuickEditPosition();
            PositionPickerWindow(g_quickEditMonitor);
            positionCommitted = true;
        }
        g_quickEditCommitPendingClose = positionCommitted;
        TogglePickerQuickEdit();
        return 0;
    }
    if (message == WM_CAPTURECHANGED) {
        if (g_quickEditDragging) {
            g_quickEditDragging = false;
            RestoreQuickEditStartingLayout();
            g_quickEditTarget = QuickEditTargetAtPickerCenter();
            PositionQuickEditFrame();
            InvalidateQuickEditOverlay();
        }
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void TogglePickerQuickEdit() {
    if (!g_pickerWindow || !IsWindowVisible(g_pickerWindow) ||
        (g_fullscreenGrid && !g_carouselInterface)) {
        return;
    }
    if (g_quickEditActive) {
        if (!g_quickEditCommitPendingClose) {
            RestoreQuickEditStartingLayout();
        }
        g_quickEditCommitPendingClose = false;
        g_quickEditActive = false;
        g_quickEditDragging = false;
        g_quickEditTarget = -1;
        if (g_quickEditShield) {
            DestroyWindow(g_quickEditShield);
            g_quickEditShield = nullptr;
        }
        if (g_quickEditOverlay) {
            DestroyWindow(g_quickEditOverlay);
            g_quickEditOverlay = nullptr;
        }
        if (g_quickEditFrameWindow) {
            DestroyWindow(g_quickEditFrameWindow);
            g_quickEditFrameWindow = nullptr;
        }
        if (g_carouselView) {
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        UpdatePageLabel();
        PositionPickerBackdrop();
        return;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    {
        ScopedDpiAwarenessContext dpiContext(
            DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        RECT pickerRect{};
        if (!GetWindowRect(g_pickerWindow, &pickerRect)) {
            return;
        }
        g_quickEditEntryPickerRect = pickerRect;
        POINT center{pickerRect.left + (pickerRect.right - pickerRect.left) / 2,
                     pickerRect.top + (pickerRect.bottom - pickerRect.top) / 2};
        g_quickEditMonitor = MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST);
        MONITORINFO monitorInfo{sizeof(monitorInfo)};
        if (!g_quickEditMonitor ||
            !GetMonitorInfoW(g_quickEditMonitor, &monitorInfo)) {
            return;
        }
        g_quickEditMonitorRect = monitorInfo.rcMonitor;
        g_quickEditWorkRect = monitorInfo.rcWork;
        g_quickEditEntryPickerPosition = g_pickerPosition;
        g_quickEditEntryCarouselPosition = g_carouselPosition;
        g_quickEditCommitPendingClose = false;
        g_quickEditDragging = false;
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (FAILED(GetDpiForMonitor(g_quickEditMonitor, MDT_EFFECTIVE_DPI,
                                    &dpiX, &dpiY))) {
            dpiX = dpiY = 96;
        }
        g_quickEditPickerWidth = MulDiv(560, (int)dpiX, 96);
        g_quickEditPickerHeight = MulDiv(g_showNavigationHelpers ? kCompactPickerHeight : 320, (int)dpiY, 96);
        g_quickEditPickerCornerDiameter =
            MulDiv(kPickerSurfaceCornerDiameter, (int)dpiX, 96);
        CalculateQuickEditAnchorRects();
        const int width = g_quickEditMonitorRect.right -
                          g_quickEditMonitorRect.left;
        const int height = g_quickEditMonitorRect.bottom -
                           g_quickEditMonitorRect.top;
        g_quickEditOverlay = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                WS_EX_LAYERED,
            kQuickEditOverlayClass, L"", WS_POPUP,
            g_quickEditMonitorRect.left, g_quickEditMonitorRect.top,
            width, height, nullptr, nullptr, instance, nullptr);
        if (!g_quickEditOverlay) {
            return;
        }
        // Keep it hidden until the selected target and active state have been
        // initialized so its first visible frame already contains placeholders.
    }

    const RECT& pickerRect = g_quickEditEntryPickerRect;
    g_quickEditShield = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kQuickEditShieldClass, L"", WS_POPUP,
        pickerRect.left, pickerRect.top,
        pickerRect.right - pickerRect.left,
        pickerRect.bottom - pickerRect.top, g_pickerWindow, nullptr,
        instance, nullptr);
    if (!g_quickEditShield) {
        DestroyWindow(g_quickEditOverlay);
        g_quickEditOverlay = nullptr;
        return;
    }
    SetLayeredWindowAttributes(g_quickEditShield, 0, 1, LWA_ALPHA);
    // The snap overlay dims the desktop, while the picker stays fully visible
    // above it and remains draggable through its transparent input shield.
    g_quickEditTarget = QuickEditTargetAtPickerCenter();
    g_quickEditPanelAboveCarousel =
        g_carouselInterface && g_carouselPosition == L"bottom";
    g_quickEditActive = true;
    HideControlPanelShadow();
    UpdatePageLabel();
    if (g_carouselView) {
        InvalidateRect(g_carouselView, nullptr, FALSE);
    }
    SetWindowPos(g_quickEditOverlay, HWND_TOPMOST,
                 g_quickEditMonitorRect.left, g_quickEditMonitorRect.top,
                 g_quickEditMonitorRect.right - g_quickEditMonitorRect.left,
                 g_quickEditMonitorRect.bottom - g_quickEditMonitorRect.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    // Restore the picker above the dim layer, then put the selection outline
    // above both. The first composed edit frame therefore has its target set.
    SetWindowPos(g_pickerWindow, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    // Use an owned top-level surface, kept directly above the picker, so the
    // layered Carousel child cannot cover the Quick Edit input receiver.
    PositionQuickEditShield(g_pickerWindow);
    PositionQuickEditFrame();
    InvalidateQuickEditOverlay();
}

RECT CalculatePickerRect(HMONITOR monitor, PCWSTR position) {
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (!monitor) {
        POINT cursor{};
        GetCursorPos(&cursor);
        monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
    }
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        return {};
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI,
                                &dpiX, &dpiY))) {
        dpiX = dpiY = 96;
    }
    if (g_fullscreenGrid) {
        // Fullscreen presentations use the whole monitor, including the
        // taskbar region, so every style shares the same canvas bounds.
        return info.rcMonitor;
    }
    const RECT& work = info.rcWork;
    const int width = MulDiv(560, (int)dpiX, 96);
    const int height = MulDiv(g_showNavigationHelpers ? kCompactPickerHeight : 320, (int)dpiY, 96);
    const int horizontalEdgeMargin = MulDiv(kPickerEdgeMargin,
                                            (int)dpiX, 96);
    const int verticalEdgeMargin = MulDiv(kPickerEdgeMargin,
                                          (int)dpiY, 96);

    const int workWidth = work.right - work.left;
    const int workHeight = work.bottom - work.top;
    const int horizontalMargin =
        std::min(horizontalEdgeMargin,
                 std::max(0, (workWidth - width) / 2));
    const int verticalMargin =
        std::min(verticalEdgeMargin,
                 std::max(0, (workHeight - height) / 2));
    const LONG left = work.left + horizontalMargin;
    const LONG right = std::max<LONG>(
        left, work.right - width - horizontalMargin);
    const LONG top = work.top + verticalMargin;
    const LONG bottom = std::max<LONG>(
        top, work.bottom - height - verticalMargin);
    LONG x = left + std::max<LONG>(0, (right - left) / 2);
    LONG y = top + std::max<LONG>(0, (bottom - top) / 2);

    if (!position || !*position) {
        position = L"center";
    }
    const bool isLeft = _wcsicmp(position, L"top-left") == 0 ||
                        _wcsicmp(position, L"middle-left") == 0 ||
                        _wcsicmp(position, L"bottom-left") == 0;
    const bool isRight = _wcsicmp(position, L"top-right") == 0 ||
                         _wcsicmp(position, L"middle-right") == 0 ||
                         _wcsicmp(position, L"bottom-right") == 0;
    const bool isTop = _wcsicmp(position, L"top-left") == 0 ||
                       _wcsicmp(position, L"top-center") == 0 ||
                       _wcsicmp(position, L"top-right") == 0;
    const bool isBottom = _wcsicmp(position, L"bottom-left") == 0 ||
                          _wcsicmp(position, L"bottom-center") == 0 ||
                          _wcsicmp(position, L"bottom-right") == 0;
    if (isLeft) {
        x = left;
    } else if (isRight) {
        x = right;
    }
    if (isTop) {
        y = top;
    } else if (isBottom) {
        y = bottom;
    }
    // Middle-left and middle-right already use the vertical center; the
    // three center-column anchors already use the horizontal center. Anchor
    // the compact picker within the monitor work area so taskbars are avoided.
    x = std::clamp<LONG>(x, work.left,
                         std::max<LONG>(work.left, work.right - width));
    y = std::clamp<LONG>(y, work.top,
                         std::max<LONG>(work.top, work.bottom - height));
    return {x, y, x + width, y + height};
}

void LayoutPickerChildren(HWND hwnd) {
    if (!hwnd || !g_folderLabel || !g_pageLabel) {
        return;
    }

    RECT client{};
    GetClientRect(hwnd, &client);
    const int width = client.right - client.left;
    const int height = client.bottom - client.top;
    if (width <= 0 || height <= 0) {
        return;
    }

    SetPickerCanvasLayered(g_fullscreenGrid || g_carouselInterface);

    if (!g_fullscreenGrid) {
        // Enforce Compact Grid's fixed integrated chrome at the point of
        // layout as well as during settings loading. This makes entering the
        // compact view discard any fullscreen panel state before drawing.
        g_floatingControlPanel = false;
        g_floatingPanelStyle = L"full";
        g_configuredControlMaterial = L"follow-interface";
        SetPageCapacity(kCompactPageSize);
        if (g_controlPanel) {
            ShowWindow(g_controlPanel, SW_HIDE);
        }
        g_fullscreenGridColumns = (int)kGridColumns;
        g_breadcrumbSearchButtonRect = {498, 0, 528, 33};
        // Fullscreen layouts can hide these controls (for example,
        // Search-Only hides the footer). Restore Compact Grid's header and
        // footer explicitly when switching back to this layout.
        ShowWindow(g_folderLabel, SW_SHOWNOACTIVATE);
        ShowWindow(g_pageLabel, g_showNavigationHelpers ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (g_searchEdit) {
            ShowWindow(g_searchEdit, g_searchExpanded
                ? SW_SHOWNOACTIVATE : SW_HIDE);
            MoveCarouselLayoutWindow(g_searchEdit,
                       16 + 528 - kBreadcrumbSearchButtonWidth -
                           kBreadcrumbSearchEditWidth +
                           kBreadcrumbSearchEditInset,
                       20, kBreadcrumbSearchEditWidth -
                               kBreadcrumbSearchEditInset - 5,
                       24, FALSE);
        }
        for (size_t slot = 0; slot < kMaxPageSize; ++slot) {
            if (g_tiles[slot]) {
                const int x = 14 + (int)(slot % kGridColumns) * 132;
                const int y = 59 + (int)(slot / kGridColumns) * 82;
                MoveCarouselLayoutWindow(g_tiles[slot], x, y, kCompactThumbnailWidth,
                           kCompactThumbnailHeight, FALSE);
                SetGridTileShape(g_tiles[slot], false);
            }
        }
        for (HWND tile : g_tiles) {
            if (tile) ShowWindow(tile, SW_HIDE);
        }
        PositionGridCanvasFromTiles();
        if (g_carouselView) {
            ShowWindow(g_carouselView, SW_SHOWNOACTIVATE);
            SetWindowPos(g_folderLabel, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            SetWindowPos(g_pageLabel, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            UpdateGridHover(HitTestGridCanvasAtCursor());
        }
        MoveCarouselLayoutWindow(g_pageLabel, 16, 309, 528, kPickerFooterHeight, FALSE);
        const UINT compactNoMoveOrSize =
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
        // A previous fullscreen or floating-panel layout may have left a
        // surface sibling above the layered gallery. Restore the Compact
        // stack explicitly: gallery first, then the controls that belong over
        // it. The parent material remains behind the gallery cards.
        if (g_carouselView) {
            SetWindowPos(g_carouselView, HWND_TOP, 0, 0, 0, 0,
                         compactNoMoveOrSize);
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        SetWindowPos(g_folderLabel, HWND_TOP, 0, 0, 0, 0,
                     compactNoMoveOrSize);
        if (g_searchEdit && IsWindowVisible(g_searchEdit)) {
            SetWindowPos(g_searchEdit, HWND_TOP, 0, 0, 0, 0,
                         compactNoMoveOrSize);
        }
        SetWindowPos(g_pageLabel, HWND_TOP, 0, 0, 0, 0,
                     compactNoMoveOrSize);
        InvalidateRect(g_folderLabel, nullptr, FALSE);
        if (g_searchEdit) InvalidateRect(g_searchEdit, nullptr, FALSE);
        InvalidateRect(g_pageLabel, nullptr, FALSE);
        for (HWND tile : g_tiles) {
            if (tile && IsWindowVisible(tile)) {
                InvalidateRect(tile, nullptr, FALSE);
            }
        }
        RefreshList();
        // Explicitly restore Compact Grid controls after leaving a fullscreen
        // layout. The fullscreen None/Search-Only paths can leave the owner-
        // drawn breadcrumb hidden or with stale pixels, so reassert its
        // visibility, geometry, search-button hit area, and current text.
        ShowWindow(g_folderLabel, SW_SHOWNOACTIVATE);
        ShowWindow(g_pageLabel, g_showNavigationHelpers ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (g_searchEdit) {
            ShowWindow(g_searchEdit, g_searchExpanded
                ? SW_SHOWNOACTIVATE : SW_HIDE);
        }
        g_breadcrumbSearchButtonRect = {498, 0, 528, 33};
        UpdateFolderLabel();
        UpdatePageLabel();
        RedrawWindow(g_folderLabel, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
        RedrawWindow(g_pageLabel, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
        if (g_searchEdit && IsWindowVisible(g_searchEdit)) {
            RedrawWindow(g_searchEdit, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
        }
        // MoveWindow(..., FALSE) intentionally batches layout changes, but it
        // also leaves the old child footprints untouched. Repaint the tree
        // once after the layout so compact and fullscreen layouts restore
        // every newly exposed parent/material pixel.
        RepaintPickerLayout(hwnd);
        return;
    }

    const int margin = 36;
    const bool floatingLayout = g_floatingControlPanel && g_controlPanel;
    const bool floatingPanel = HasFloatingControlPanel() && g_controlPanel;
    const bool searchOnlyPanel = floatingPanel &&
                                 IsSearchOnlyFloatingPanel();
    const int controlWidth = std::max(1, std::min(720, width - margin * 2));
    const int headerLeft = std::max(margin, (width - controlWidth) / 2);
    const int controlHeight = searchOnlyPanel ? 40 : 42;
    const int footerHeight = g_showNavigationHelpers ? kPickerFooterHeight : 0;
    const int panelWidth = searchOnlyPanel
        ? std::max(1, std::min(g_showNavigationHelpers ? 440 : 300, width - margin * 2))
        : std::max(1, std::min(720, width - margin * 2));
    const int panelHeight = g_showNavigationHelpers
        ? (searchOnlyPanel ? 130 : 144)
        : (searchOnlyPanel ? 64 : 58);
    const int panelLeft = (width - panelWidth) / 2;
    int panelTop = height - margin - panelHeight;
    int carouselTop = margin;
    int carouselHeight = std::max(1, panelTop - margin - 20);
    if (g_carouselInterface) {
        // Anchor the Carousel card row to the selected screen position. The
        // floating panel is placed relative to that row and does not affect
        // the row's top, center, or bottom alignment.
        int monitorWidth = width;
        int monitorHeight = height;
        UINT dpi = GetDpiForWindow(hwnd);
        if (!dpi) dpi = 96;
        GetCarouselMonitorSize(hwnd, width, height, &monitorWidth,
                               &monitorHeight, &dpi);
        const int controlGap = floatingPanel ? 20 : 0;
        const int preferredCanvasHeight = GetCarouselCanvasHeight(
            monitorWidth, monitorHeight, dpi, g_carouselStyle);
        carouselHeight = std::max(
            1, std::min(std::max(1, height - margin * 2),
                        preferredCanvasHeight));
        carouselTop = g_carouselPosition == L"top"
            ? margin
            : g_carouselPosition == L"bottom"
                ? height - margin - carouselHeight
                : (height - carouselHeight) / 2;
        if (floatingPanel) {
            panelTop = g_carouselPosition == L"bottom"
                ? carouselTop - controlGap - panelHeight
                : carouselTop + carouselHeight + controlGap;
        }
    }

    if (g_controlPanel) {
        if (floatingPanel) {
            MoveCarouselLayoutWindow(g_controlPanel, panelLeft, panelTop, panelWidth,
                       panelHeight, FALSE);
            // Clip the child backing to the rounded panel silhouette. The
            // D2D surface draws the matching fill and border inside this area.
            SetPickerRoundRegion(g_controlPanel, true,
                                 kPickerSurfaceCornerDiameter);
            // The child stays clipped while its parent is hidden, allowing
            // the first shown frame to already have its final geometry.
            ShowWindow(g_controlPanel, SW_SHOWNOACTIVATE);
        } else {
            ShowWindow(g_controlPanel, SW_HIDE);
            SetPickerRoundRegion(g_controlPanel, false, 0);
        }
    }

    const bool showBreadcrumb = !floatingLayout || floatingPanel;
    const bool showPageControls = !floatingLayout ||
                                  (floatingPanel && !searchOnlyPanel);
    ShowWindow(g_folderLabel,
               showBreadcrumb ? SW_SHOWNOACTIVATE : SW_HIDE);
    if (g_searchEdit) {
        ShowWindow(g_searchEdit,
                   showBreadcrumb &&
                           (g_searchExpanded || searchOnlyPanel)
                       ? SW_SHOWNOACTIVATE : SW_HIDE);
        if (!showBreadcrumb && GetFocus() == g_searchEdit) {
            SetFocus(hwnd);
        }
    }
    ShowWindow(g_pageLabel,
               (g_showNavigationHelpers && (showPageControls || searchOnlyPanel))
                   ? SW_SHOWNOACTIVATE : SW_HIDE);

    int gridTop;
    int gridBottom;
    if (floatingPanel) {
        const int panelInset = searchOnlyPanel ? 12 : 14;
        const int headerLeftInPanel = panelLeft + panelInset;
        const int headerWidth = panelWidth - panelInset * 2;
        const int headerTop = panelTop + (searchOnlyPanel ? 12 : 8);
        g_breadcrumbSearchButtonRect = {
            headerWidth - kBreadcrumbSearchButtonWidth, 0,
            headerWidth, controlHeight};
        MoveCarouselLayoutWindow(g_folderLabel, headerLeftInPanel, headerTop,
                   headerWidth, controlHeight, FALSE);
        if (g_searchEdit) {
            if (searchOnlyPanel) {
                MoveCarouselLayoutWindow(g_searchEdit,
                           headerLeftInPanel + kBreadcrumbSearchEditInset,
                           headerTop + SearchEditTopInset(controlHeight),
                           std::max(1, headerWidth -
                               kBreadcrumbSearchButtonWidth -
                               kBreadcrumbSearchEditInset - 5),
                           kBreadcrumbSearchEditHeight, FALSE);
            } else {
                MoveCarouselLayoutWindow(g_searchEdit,
                           headerLeftInPanel + headerWidth -
                               kBreadcrumbSearchButtonWidth -
                               kBreadcrumbSearchEditWidth +
                               kBreadcrumbSearchEditInset,
                           headerTop + SearchEditTopInset(controlHeight),
                           kBreadcrumbSearchEditWidth -
                               kBreadcrumbSearchEditInset - 5,
                           kBreadcrumbSearchEditHeight, FALSE);
            }
        }
        SetPickerRoundRegion(g_pageLabel, false, 0);
        MoveCarouselLayoutWindow(g_pageLabel, panelLeft + panelInset,
            panelTop + (searchOnlyPanel ? kSearchOnlyFooterTop : kFullPanelFooterTop),
            headerWidth, searchOnlyPanel ? kSearchOnlyFooterHeight : kPickerFooterHeight,
            FALSE);
        gridTop = margin;
        gridBottom = panelTop - 20;
    } else if (floatingLayout) {
        // None: leave no hidden panel footprint; the Grid can use the full
        // work area and the Carousel is positioned using only its card strip.
        g_breadcrumbSearchButtonRect = {0, 0, 0, 0};
        gridTop = margin;
        gridBottom = height - margin;
    } else {
        g_breadcrumbSearchButtonRect = {
            controlWidth - kBreadcrumbSearchButtonWidth, 0,
            controlWidth, controlHeight};
        MoveCarouselLayoutWindow(g_folderLabel, headerLeft, margin, controlWidth,
                   controlHeight, FALSE);
        if (g_searchEdit) {
            MoveCarouselLayoutWindow(g_searchEdit,
                       headerLeft + controlWidth -
                           kBreadcrumbSearchButtonWidth -
                           kBreadcrumbSearchEditWidth +
                           kBreadcrumbSearchEditInset,
                       margin + kFullscreenSearchEditTopInset,
                       kBreadcrumbSearchEditWidth -
                           kBreadcrumbSearchEditInset - 5,
                       26, FALSE);
        }
        MoveCarouselLayoutWindow(g_pageLabel, headerLeft, height - margin - footerHeight,
                   controlWidth, footerHeight, FALSE);
        gridTop = margin + controlHeight + 24;
        gridBottom = height - margin - footerHeight - 20;
    }

    const int gridLeft = margin;
    const int gridRight = width - margin;
    g_hoveredCarouselImage = -1;
    if (g_carouselInterface) {
        g_hoveredGridImage = -1;
        SetPageCapacity(kCompactPageSize);
        if (g_selectedImage >= 0) {
            g_page = PageForImageIndex((size_t)g_selectedImage);
        }
        for (HWND tile : g_tiles) {
            if (tile) {
                ShowWindow(tile, SW_HIDE);
            }
        }
        if (g_carouselView) {
            MoveCarouselLayoutWindow(g_carouselView, 0, carouselTop,
                       std::max(1, width),
                       carouselHeight, FALSE);
            ShowWindow(g_carouselView, SW_SHOWNOACTIVATE);
            InvalidateRect(g_carouselView, nullptr, FALSE);
        }
        // The carousel child is created after the floating controls and can
        // otherwise cover their breadcrumb hover surface and search edit.
        // Match the Fullscreen Grid child order after showing the gallery.
        if (floatingPanel) {
            const UINT noMoveOrSize =
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
            SetWindowPos(g_controlPanel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
            SetWindowPos(g_folderLabel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
            if (g_searchEdit) {
                SetWindowPos(g_searchEdit, HWND_TOP, 0, 0, 0, 0,
                             noMoveOrSize);
            }
            SetWindowPos(g_pageLabel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
        }
        InvalidateRect(g_folderLabel, nullptr, FALSE);
        if (g_searchEdit) InvalidateRect(g_searchEdit, nullptr, FALSE);
        InvalidateRect(g_pageLabel, nullptr, FALSE);
        RefreshList();
        PositionPickerBackdrop();
        RepaintPickerLayout(hwnd);
        return;
    }

    if (g_hexagonGrid) {
        RECT honeycombArea{gridLeft, gridTop, gridRight, gridBottom};
        const HoneycombLayout layout =
            CalculateHoneycombLayout(honeycombArea);
        g_fullscreenGridColumns = layout.columns;
        SetPageCapacity(std::min<size_t>(kHoneycombSlotLimit,
                                         (size_t)layout.pageCapacity));
        for (HWND tile : g_tiles) {
            if (tile) {
                ShowWindow(tile, SW_HIDE);
                SetGridTileShape(tile, false);
            }
        }
        if (g_carouselView) {
            MoveCarouselLayoutWindow(g_carouselView, gridLeft, gridTop,
                       std::max(1, gridRight - gridLeft),
                       std::max(1, gridBottom - gridTop), FALSE);
            ShowWindow(g_carouselView, SW_SHOWNOACTIVATE);
            InvalidateRect(g_carouselView, nullptr, FALSE);
            UpdateGridHover(HitTestGridCanvasAtCursor());
        }
        if (floatingPanel) {
            const UINT noMoveOrSize =
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
            SetWindowPos(g_controlPanel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
            SetWindowPos(g_folderLabel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
            if (g_searchEdit) {
                SetWindowPos(g_searchEdit, HWND_TOP, 0, 0, 0, 0,
                             noMoveOrSize);
            }
            SetWindowPos(g_pageLabel, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
        }
        InvalidateRect(g_folderLabel, nullptr, FALSE);
        if (g_searchEdit) InvalidateRect(g_searchEdit, nullptr, FALSE);
        InvalidateRect(g_pageLabel, nullptr, FALSE);
        RefreshList();
        PositionPickerBackdrop();
        RepaintPickerLayout(hwnd);
        return;
    } else {
        const int columns = g_galleryColumns;
        const int rows = g_galleryRows;
        g_fullscreenGridColumns = columns;
        SetPageCapacity((size_t)(columns * rows));

        const int availableWidth = std::max(1, gridRight - gridLeft);
        const int availableHeight = std::max(1, gridBottom - gridTop);
        const int gapX = std::clamp(availableWidth / (columns * 8), 1, 18);
        const int gapY = height > width ? 24 : 16;
        const int cellWidth = std::max(
            1, (availableWidth - gapX * (columns - 1)) / columns);
        int cellHeight = std::max(
            1, (availableHeight - gapY * (rows - 1)) / rows);
        if (height > width) {
            const int imageWidth = std::max(1, cellWidth - 8);
            const int naturalHeight = imageWidth *
                (int)kThumbnailHeight / (int)kThumbnailWidth + 36;
            cellHeight = std::min(cellHeight, naturalHeight);
        }
        const int contentHeight = rows * cellHeight + gapY * (rows - 1);
        const int firstRowTop = gridTop +
            std::max(0, (availableHeight - contentHeight) / 2);
        for (size_t slot = 0; slot < kMaxPageSize; ++slot) {
            if (g_tiles[slot]) {
                const int column = (int)(slot % columns);
                const int row = (int)(slot / columns);
                MoveCarouselLayoutWindow(g_tiles[slot], gridLeft + column * (cellWidth + gapX),
                           firstRowTop + row * (cellHeight + gapY), cellWidth,
                           cellHeight, FALSE);
                SetGridTileShape(g_tiles[slot], false);
            }
        }
        for (HWND tile : g_tiles) {
            if (tile) ShowWindow(tile, SW_HIDE);
        }
        if (g_carouselView) {
            MoveCarouselLayoutWindow(g_carouselView, gridLeft, gridTop,
                       std::max(1, gridRight - gridLeft),
                       std::max(1, gridBottom - gridTop), FALSE);
            ShowWindow(g_carouselView, SW_SHOWNOACTIVATE);
            InvalidateRect(g_carouselView, nullptr, FALSE);
            UpdateGridHover(HitTestGridCanvasAtCursor());
        }
    }
    if (floatingPanel) {
        const UINT noMoveOrSize = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
        SetWindowPos(g_controlPanel, HWND_TOP, 0, 0, 0, 0, noMoveOrSize);
        SetWindowPos(g_folderLabel, HWND_TOP, 0, 0, 0, 0, noMoveOrSize);
        if (g_searchEdit) {
            SetWindowPos(g_searchEdit, HWND_TOP, 0, 0, 0, 0,
                         noMoveOrSize);
        }
        SetWindowPos(g_pageLabel, HWND_TOP, 0, 0, 0, 0, noMoveOrSize);
    }
    InvalidateRect(g_folderLabel, nullptr, FALSE);
    if (g_searchEdit) InvalidateRect(g_searchEdit, nullptr, FALSE);
    InvalidateRect(g_pageLabel, nullptr, FALSE);
    for (HWND tile : g_tiles) {
        if (tile && IsWindowVisible(tile)) {
            InvalidateRect(tile, nullptr, FALSE);
        }
    }
    if (floatingPanel && g_controlPanel) {
        InvalidateRect(g_controlPanel, nullptr, FALSE);
    }
    RefreshList();
    PositionPickerBackdrop();
    RepaintPickerLayout(hwnd);
}

void RestoreQuickEditStartingLayout() {
    if (!g_pickerWindow || !IsWindow(g_pickerWindow)) {
        return;
    }

    if (g_carouselInterface) {
        g_carouselPosition = g_quickEditEntryCarouselPosition.empty()
            ? std::wstring(L"center")
            : g_quickEditEntryCarouselPosition;
        g_pickerPosition = g_quickEditEntryPickerPosition.empty()
            ? std::wstring(L"center")
            : g_quickEditEntryPickerPosition;
        g_quickEditPanelAboveCarousel = g_carouselPosition == L"bottom";
        PositionPickerWindow(g_quickEditMonitor);
        LayoutPickerChildren(g_pickerWindow);
        return;
    }

    if (g_quickEditEntryPickerRect.right > g_quickEditEntryPickerRect.left &&
        g_quickEditEntryPickerRect.bottom >
            g_quickEditEntryPickerRect.top) {
        SetWindowPos(g_pickerWindow, nullptr,
                     g_quickEditEntryPickerRect.left,
                     g_quickEditEntryPickerRect.top, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOZORDER);
    }
}

void PositionPickerWindow(HMONITOR monitor) {
    if (!g_pickerWindow) {
        return;
    }
    // CalculatePickerRect returns physical coordinates. Keep the thread in
    // the same DPI context through SetWindowPos so they are not virtualized.
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const RECT rect = CalculatePickerRect(
        monitor, g_pickerPosition.c_str());
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    const bool keepQuickEditOverlayAbove = g_quickEditActive;
    SetWindowPos(g_pickerWindow,
                 keepQuickEditOverlayAbove ? nullptr : HWND_TOPMOST,
                 rect.left, rect.top, width, height,
                 SWP_NOACTIVATE |
                     (keepQuickEditOverlayAbove ? SWP_NOZORDER : 0));
}

void RedrawPickerCanvasNow() {
    if (!g_pickerWindow || !IsWindowVisible(g_pickerWindow) ||
        !g_carouselView || !IsWindowVisible(g_carouselView)) {
        return;
    }

    // Layered child windows do not always receive their first owner-draw
    // request when shown from a hidden parent. Render one frame explicitly
    // after the picker becomes visible so the shared alpha surface is
    // initialized without waiting for the next scroll or invalidation event.
    HDC dc = GetDC(g_carouselView);
    if (!dc) {
        return;
    }
    DRAWITEMSTRUCT draw{};
    draw.CtlType = ODT_STATIC;
    draw.CtlID = kCarouselViewId;
    draw.hwndItem = g_carouselView;
    draw.hDC = dc;
    GetClientRect(g_carouselView, &draw.rcItem);
    DrawCarouselView(&draw);
    ReleaseDC(g_carouselView, dc);
}

void ShowPicker() {
    if (!g_pickerWindow) {
        return;
    }
    if (!g_folder.empty() && g_images.empty() && !g_imageScanInProgress) {
        StartImageScan();
    }
    if (!IsWindowVisible(g_pickerWindow)) {
        HWND foreground = GetForegroundWindow();
        if (foreground && GetAncestor(foreground, GA_ROOT) != g_pickerWindow &&
            foreground != g_pickerBackdropWindow &&
            foreground != g_controlPanelBackdropWindow &&
            foreground != g_statusPanelBackdropWindow) {
            g_previousForegroundWindow =
                GetAncestor(foreground, GA_ROOT);
        }
        PositionPickerWindow(nullptr);
    }
    const bool currentIsVisible = g_currentImage >= 0 &&
        std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                  (size_t)g_currentImage) != g_visibleImageIndices.end();
    if (currentIsVisible) {
        // Reopening returns to the last wallpaper applied through the mod,
        // even if the user browsed to another page before closing the picker.
        g_selectedImage = g_currentImage;
        if (g_carouselInterface) {
            g_page = PageForImageIndex((size_t)g_currentImage);
        } else {
            EnsureGridImageVisible((size_t)g_currentImage);
        }
        RefreshList();
    } else if (g_selectedImage < 0 ||
               std::find(g_visibleImageIndices.begin(), g_visibleImageIndices.end(),
                         (size_t)g_selectedImage) == g_visibleImageIndices.end()) {
        g_selectedImage = g_visibleImageIndices.empty()
                              ? -1
                              : (g_carouselInterface
                                     ? (int)g_visibleImageIndices.front()
                                     : (int)GridImageIndexForSlot(0));
    }
    const bool pickerWasHidden = !IsWindowVisible(g_pickerWindow);
    if (g_carouselInterface && pickerWasHidden) {
        ResetCarouselPosition();
    }
    if (pickerWasHidden) {
        // WM_SIZE normally lays out the children when PositionPickerWindow
        // establishes the final monitor bounds. Run it once more while the
        // parent is still hidden so the first visible frame uses final child
        // geometry instead of painting and then immediately relaying out.
        LayoutPickerChildren(g_pickerWindow);
        StartPickerSubviewEntrance();
        ShowWindow(g_pickerWindow, SW_SHOWNORMAL);
    }
    PositionPickerBackdrop();
    RedrawWindow(g_pickerWindow, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN |
                     RDW_UPDATENOW);
    if (g_pickerBackdropWindow && IsWindowVisible(g_pickerBackdropWindow)) {
        RedrawWindow(g_pickerBackdropWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW);
    }
    if (g_controlPanelBackdropWindow &&
        IsWindowVisible(g_controlPanelBackdropWindow)) {
        RedrawWindow(g_controlPanelBackdropWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW);
    }
    if (g_statusPanelBackdropWindow &&
        IsWindowVisible(g_statusPanelBackdropWindow)) {
        RedrawWindow(g_statusPanelBackdropWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_UPDATENOW);
    }
    RedrawPickerCanvasNow();
    SetForegroundWindow(g_pickerWindow);
    if ((g_carouselInterface || UsesGridCanvas()) && g_carouselView &&
        !g_transitionActive) {
        SetFocus(g_carouselView);
    } else if (g_selectedImage >= 0 && !g_transitionActive) {
        const size_t slot = GridVisibleSlotForImageIndex(
            (size_t)g_selectedImage);
        if (slot < g_pageSize && g_tiles[slot] &&
            IsWindowVisible(g_tiles[slot])) {
            SetFocus(g_tiles[slot]);
        }
    }
    UpdatePickerMouseHook();
}

void TogglePicker() {
    if (!g_pickerWindow) {
        return;
    }
    if (IsWindowVisible(g_pickerWindow)) {
        PostMessageW(g_pickerWindow, WM_CLOSE, 0, 0);
    } else {
        ShowPicker();
    }
}

// Picker controls and text rendering

HFONT CreatePickerFont(HWND hwnd) {
    UINT dpi = GetDpiForWindow(hwnd);
    if (!dpi) {
        dpi = 96;
    }
    return CreateFontW(-MulDiv(10, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                       FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                       L"Segoe UI Variable Text");
}

void DrawRotatedBreadcrumbChevron(HDC dc, const RECT& rect,
                                  float angleDegrees) {
    const WCHAR chevron[] = {0xF745, L'\0'};
    if (g_breadcrumbIconFont) {
        Gdiplus::Graphics graphics(dc);
        Gdiplus::Font iconFont(dc, g_breadcrumbIconFont);
        if (graphics.GetLastStatus() == Gdiplus::Ok &&
            iconFont.GetLastStatus() == Gdiplus::Ok) {
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            graphics.SetTextRenderingHint(
                Gdiplus::TextRenderingHintAntiAliasGridFit);
            const Gdiplus::REAL width =
                (Gdiplus::REAL)(rect.right - rect.left);
            const Gdiplus::REAL height =
                (Gdiplus::REAL)(rect.bottom - rect.top);
            graphics.TranslateTransform(
                (Gdiplus::REAL)(rect.left + rect.right) / 2.0f,
                (Gdiplus::REAL)(rect.top + rect.bottom) / 2.0f + 1.0f);
            graphics.RotateTransform(angleDegrees);
            Gdiplus::RectF layout(-width / 2.0f, -height / 2.0f,
                                  width, height);
            Gdiplus::StringFormat format;
            format.SetAlignment(Gdiplus::StringAlignmentCenter);
            format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            Gdiplus::SolidBrush brush(ToGdiPlusColor(g_muted));
            graphics.DrawString(chevron, 1, &iconFont, layout, &format,
                                &brush);
            return;
        }
    }

    const WCHAR fallbackRight[] = {0x203A, L'\0'};
    const WCHAR fallbackDown[] = {0x25BE, L'\0'};
    const WCHAR* fallback = angleDegrees >= 45.0f
                                ? fallbackDown
                                : fallbackRight;
    SetTextColor(dc, g_muted);
    RECT fallbackRect = rect;
    DrawTextW(dc, fallback, 1, &fallbackRect,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

COLORREF ControlPanelFillColor() {
    if (UsesFloatingPanelBackdrop()) {
        // Match the layered-window key to reveal the DWM material behind the
        // panel. Search and hover surfaces are painted separately.
        return g_pickerTransparencyKey;
    }
    // Keep the panel between the picker background and interactive surface
    // colors so hover and search fills remain visible on top of it.
    return RGB((GetRValue(g_background) + GetRValue(g_surface)) / 2,
               (GetGValue(g_background) + GetGValue(g_surface)) / 2,
               (GetBValue(g_background) + GetBValue(g_surface)) / 2);
}

bool DrawControlPanel(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC ||
        item->CtlID != kControlPanelId) {
        return false;
    }

    const COLORREF panelFill = ControlPanelFillColor();
    const bool materialBacked = panelFill == g_pickerTransparencyKey;
    const COLORREF borderBase = panelFill;
    const COLORREF borderColor = RGB(
        (2 * GetRValue(borderBase) + GetRValue(g_muted)) / 3,
        (2 * GetGValue(borderBase) + GetGValue(g_muted)) / 3,
        (2 * GetBValue(borderBase) + GetBValue(g_muted)) / 3);
    UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!dpi) dpi = 96;
    const float scale = (float)dpi / 96.0f;
    // Render the complete child surface in one D2D pass. For Acrylic/Mica,
    // the exact color key keeps the separate DWM backdrop visible; for Solid,
    // the parent color clears the corners before the rounded panel is drawn.
    const bool drawn = DrawPickerD2DControlPanel(
        item->hDC, item->rcItem,
        materialBacked ? g_pickerTransparencyKey : panelFill,
        panelFill, (float)kPickerSurfaceCornerRadius * scale,
        borderColor, 1.0f, !materialBacked);
    if (!drawn) {
        FillRect(item->hDC, &item->rcItem, g_controlPanelBrush);
        if (materialBacked) {
            return true;
        }
        RECT rect = item->rcItem;
        InflateRect(&rect, -1, -1);
        HGDIOBJ oldBrush = SelectObject(item->hDC, g_controlPanelBrush);
        HPEN pen = CreatePen(PS_SOLID, 1, borderColor);
        HGDIOBJ oldPen = pen ? SelectObject(item->hDC, pen) : nullptr;
        RoundRect(item->hDC, rect.left, rect.top, rect.right, rect.bottom,
                  MulDiv(kPickerSurfaceCornerDiameter, (int)dpi, 96),
                  MulDiv(kPickerSurfaceCornerDiameter, (int)dpi, 96));
        if (oldPen) SelectObject(item->hDC, oldPen);
        SelectObject(item->hDC, oldBrush);
        if (pen) DeleteObject(pen);
    }
    return true;
}

COLORREF PickerInteractiveSurfaceColor() {
    const std::wstring material =
        (g_carouselInterface || HasFloatingControlPanel())
            ? EffectiveControlMaterial()
            : EffectiveInterfaceMaterial();
    if (material == L"mica") {
        // Keep interactive fills neutral over DWM's wallpaper-tinted Mica
        // backdrop, instead of layering the theme's accent hue on top.
        const int luminance =
            299 * GetRValue(g_background) +
            587 * GetGValue(g_background) +
            114 * GetBValue(g_background);
        const BYTE neutral = luminance < 128000 ? 46 : 226;
        return RGB(neutral, neutral, neutral);
    }
    return g_surface;
}

void DrawRoundedInteractiveChrome(HDC dc, const RECT& rect, float radius,
                                  bool hovered, bool active) {
    if (!UsesFloatingPanelBackdrop()) {
        DrawPickerD2DRoundedSurface(
            dc, rect, radius, PickerInteractiveSurfaceColor(), 255,
            0, 0, 0.0f);
        return;
    }

    // The floating panel's Acrylic/Mica backdrop is already rendered behind
    // these controls. Painting a solid chip here creates an opaque patch over
    // the material (and makes the edit control look detached from its frame).
    // Keep the control transparent and show interaction with an outline.
    // Keep chrome neutral even while focused/clicked. Accent is reserved for
    // image selection and hover feedback, not the search or breadcrumb frame.
    const COLORREF color = g_muted;
    const BYTE alpha = active ? 190 : hovered ? 155 : 105;
    DrawPickerD2DRoundedSurface(dc, rect, radius, 0, 0, color, alpha,
                                active ? 1.4f : 1.0f);
}

bool DrawBreadcrumb(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC ||
        item->CtlID != kFolderLabelId) {
        return false;
    }

    HDC targetDc = item->hDC;
    const int bufferWidth = item->rcItem.right - item->rcItem.left;
    const int bufferHeight = item->rcItem.bottom - item->rcItem.top;
    HDC bufferDc = nullptr;
    HBITMAP bufferBitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    HDC dc = targetDc;
    if (bufferWidth > 0 && bufferHeight > 0) {
        bufferDc = CreateCompatibleDC(targetDc);
        if (bufferDc) {
            bufferBitmap = CreateCompatibleBitmap(
                targetDc, bufferWidth, bufferHeight);
            if (bufferBitmap) {
                oldBitmap = SelectObject(bufferDc, bufferBitmap);
                SetViewportOrgEx(bufferDc, -item->rcItem.left,
                                 -item->rcItem.top, nullptr);
                dc = bufferDc;
            } else {
                DeleteDC(bufferDc);
                bufferDc = nullptr;
            }
        }
    }

    g_breadcrumbHitTargets.clear();
    const COLORREF breadcrumbBackground = HasFloatingControlPanel()
        ? ControlPanelFillColor() : g_background;
    if (!DrawPickerD2DFill(dc, item->rcItem, breadcrumbBackground)) {
        FillRect(dc, &item->rcItem,
                 HasFloatingControlPanel() ? g_controlPanelBrush
                                           : g_backgroundBrush);
    }
    if (g_fullscreenGrid && g_floatingControlPanel &&
        !HasFloatingControlPanel()) {
        // A fullscreen None layout can still receive a queued owner-draw
        // after the breadcrumb child is hidden. Compact Grid always draws its
        // breadcrumb, even if a prior fullscreen layout left panel state set.
        g_breadcrumbSearchButtonRect = {0, 0, 0, 0};
        if (bufferDc && bufferBitmap) {
            BitBlt(targetDc, item->rcItem.left, item->rcItem.top,
                   bufferWidth, bufferHeight, bufferDc,
                   item->rcItem.left, item->rcItem.top, SRCCOPY);
            if (oldBitmap) SelectObject(bufferDc, oldBitmap);
            DeleteObject(bufferBitmap);
            DeleteDC(bufferDc);
        }
        return true;
    }
    const int saved = SaveDC(dc);
    if (!saved) {
        if (bufferDc && bufferBitmap) {
            if (oldBitmap) {
                SelectObject(bufferDc, oldBitmap);
            }
            DeleteObject(bufferBitmap);
            DeleteDC(bufferDc);
        }
        return true;
    }
    SetBkMode(dc, TRANSPARENT);
    HGDIOBJ oldFont = g_pickerFont
                          ? SelectObject(dc, g_pickerFont)
                          : nullptr;

    const int left = item->rcItem.left + 1;
    const bool compactGrid = !g_fullscreenGrid && !g_carouselInterface;
    const int expandedCompactSearchWidth =
        compactGrid && g_searchExpanded ? kBreadcrumbSearchEditWidth : 0;
    const int right = item->rcItem.right - kBreadcrumbSearchButtonWidth -
                      expandedCompactSearchWidth - 1;
    const int itemHeight = item->rcItem.bottom - item->rcItem.top;
    std::vector<PickerD2DTextCommand> textCommands;
    const auto queueText = [&](std::wstring text, const RECT& rect,
                               COLORREF color, bool icon = false,
                               bool centered = false,
                               bool ellipsis = false,
                               float rotationDegrees = 0.0f) {
        textCommands.push_back({std::move(text), rect, color, icon,
                                centered, ellipsis, rotationDegrees});
    };
    if (IsSearchOnlyFloatingPanel()) {
        RECT fieldRect{item->rcItem.left, item->rcItem.top + 2,
                       item->rcItem.right - 1, item->rcItem.bottom - 2};
        DrawRoundedInteractiveChrome(dc, fieldRect, 6.0f,
                                     g_searchButtonHovered,
                                     g_searchExpanded);

        const int searchLeft = item->rcItem.right -
                               kBreadcrumbSearchButtonWidth;
        g_breadcrumbSearchButtonRect = {
            0, 0,
            item->rcItem.right - item->rcItem.left, itemHeight};
        if (g_breadcrumbIconFont) {
            const WCHAR searchGlyph[] = {0xE721, L'\0'};
            RECT glyphRect{searchLeft, item->rcItem.top,
                           item->rcItem.right - 1, item->rcItem.bottom};
            queueText(searchGlyph, glyphRect,
                      g_searchButtonHovered || g_searchExpanded
                          ? g_text : g_muted,
                      true, true);
        }

        if (!DrawPickerD2DTextBatch(dc, item->rcItem, textCommands)) {
            DrawPickerGdiTextFallback(dc, textCommands);
        }
        if (oldFont) SelectObject(dc, oldFont);
        RestoreDC(dc, saved);
        if (bufferDc && bufferBitmap) {
            BitBlt(targetDc, item->rcItem.left, item->rcItem.top,
                   bufferWidth, bufferHeight, bufferDc,
                   item->rcItem.left, item->rcItem.top, SRCCOPY);
            if (oldBitmap) SelectObject(bufferDc, oldBitmap);
            DeleteObject(bufferBitmap);
            DeleteDC(bufferDc);
        }
        return true;
    }
    constexpr int separatorGap = 8;
    constexpr int breadcrumbIconGap = 5;
    constexpr int chipHorizontalPadding = 4;
    constexpr int separatorWidth = 16;
    int x = left;

    const WCHAR folderGlyph[] = {0xE8B7, L'\0'};
    const WCHAR pathSeparator[] = L"\\";

    if (g_breadcrumbIconFont && !g_breadcrumbSegments.empty()) {
        HGDIOBJ priorFont = SelectObject(dc, g_breadcrumbIconFont);
        SIZE iconSize{};
        GetTextExtentPoint32W(dc, folderGlyph, 1, &iconSize);
        RECT iconRect{x + chipHorizontalPadding, item->rcItem.top, right,
                      item->rcItem.bottom};
        queueText(folderGlyph, iconRect, g_muted, true);
        if (priorFont) {
            SelectObject(dc, priorFont);
        }
        x += chipHorizontalPadding + (int)iconSize.cx + breadcrumbIconGap;
    }

    for (size_t i = 0; i < g_breadcrumbSegments.size(); ++i) {
        const BreadcrumbSegment& segment = g_breadcrumbSegments[i];
        SIZE textSize{};
        GetTextExtentPoint32W(dc, segment.label.c_str(),
                              (int)segment.label.size(), &textSize);
        if (x >= right) {
            break;
        }

        const int textStart = x;
        const int visibleTextEnd =
            std::min(right, textStart + (int)textSize.cx);
        RECT labelRect{
            (i == 0 ? left : textStart - chipHorizontalPadding) -
                item->rcItem.left,
            0,
            visibleTextEnd - item->rcItem.left,
            itemHeight};
        const bool hasNextSegment = i + 1 < g_breadcrumbSegments.size();
        const bool nextIsFolder =
            hasNextSegment && g_breadcrumbSegments[i + 1].isFolder;
        const bool hasChildren =
            nextIsFolder && segment.isFolder &&
            !DirectImageFolders(segment.folderPath).empty();
        const int separatorStart = textStart + (int)textSize.cx + separatorGap;
        const bool hasMenu = nextIsFolder && hasChildren &&
                             separatorStart + separatorWidth +
                                     chipHorizontalPadding < right;
        RECT menuRect{};
        if (hasMenu) {
            // The chevron button starts right after the label; the gap before
            // its glyph belongs to the same hover and click target.
            menuRect = {
                visibleTextEnd - item->rcItem.left,
                0,
                separatorStart + separatorWidth + chipHorizontalPadding -
                    item->rcItem.left,
                itemHeight};
        } else if (segment.isFolder) {
            labelRect.right += chipHorizontalPadding;
        }

        RECT hoverRect{
            labelRect.left,
            0,
            hasMenu ? menuRect.right : labelRect.right,
            itemHeight};
        const bool chipHovered = segment.isFolder &&
            (g_hoverBreadcrumbSegment == (int)i ||
             g_openBreadcrumbMenuSegment == (int)i ||
             (hasMenu && g_animatedBreadcrumbMenuSegment == (int)i &&
              g_breadcrumbChevronAngle > 0.0f));
        if (chipHovered) {
            RECT paintRect{
                item->rcItem.left + hoverRect.left,
                item->rcItem.top + 2,
                item->rcItem.left + hoverRect.right,
                item->rcItem.bottom - 2};
            DrawRoundedInteractiveChrome(dc, paintRect, 4.0f,
                                         true, false);

        }

        RECT textRect{x, item->rcItem.top, right, item->rcItem.bottom};
        queueText(segment.label, textRect, g_text, false, false, true);
        x += (int)textSize.cx;

        if (hasNextSegment && nextIsFolder) {
            x += separatorGap;
            RECT glyphRect{
                x,
                item->rcItem.top,
                x + separatorWidth,
                item->rcItem.bottom};
            const float angle =
                g_animatedBreadcrumbMenuSegment == (int)i
                    ? g_breadcrumbChevronAngle
                    : 0.0f;
            const WCHAR chevron[] = {0xF745, L'\0'};
            queueText(chevron, glyphRect, g_muted, true, true, false, angle);
            x += separatorWidth + separatorGap;
        } else if (hasNextSegment) {
            // Use the same separator slot before the filename.
            x += separatorGap;
            RECT separatorRect{
                x,
                item->rcItem.top,
                x + separatorWidth,
                item->rcItem.bottom};
            queueText(pathSeparator, separatorRect, g_muted, false, true);
            x += separatorWidth + separatorGap;
        }

        if (segment.isFolder) {
            g_breadcrumbHitTargets.push_back(
                {labelRect, menuRect, hoverRect, i, hasMenu});
        }
    }

    const int searchLeft = item->rcItem.right - kBreadcrumbSearchButtonWidth;
    if (g_searchExpanded) {
        RECT searchFieldPaint{
            searchLeft - kBreadcrumbSearchEditWidth,
            item->rcItem.top + 2,
            item->rcItem.right - 1,
            item->rcItem.bottom - 2};
        DrawRoundedInteractiveChrome(dc, searchFieldPaint, 6.0f,
                                     g_searchButtonHovered,
                                     g_searchExpanded);
    }
    g_breadcrumbSearchButtonRect = {
        searchLeft - kBreadcrumbSearchEditWidth - item->rcItem.left, 0,
        item->rcItem.right - item->rcItem.left, itemHeight};
    RECT searchButtonPaint{searchLeft, item->rcItem.top + 2,
                           item->rcItem.right - 1,
                           item->rcItem.bottom - 2};
    if (!g_searchExpanded && g_searchButtonHovered) {
        DrawRoundedInteractiveChrome(dc, searchButtonPaint, 4.0f,
                                     true, false);
    }
    if (g_breadcrumbIconFont) {
        const WCHAR searchGlyph[] = {0xE721, L'\0'};
        RECT searchGlyphRect{searchLeft, item->rcItem.top,
                            item->rcItem.right - 1, item->rcItem.bottom};
        queueText(searchGlyph, searchGlyphRect,
                  g_searchButtonHovered || g_searchExpanded
                      ? g_text : g_muted,
                  true, true);
    }

    if (!DrawPickerD2DTextBatch(dc, item->rcItem, textCommands)) {
        DrawPickerGdiTextFallback(dc, textCommands);
    }
    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    RestoreDC(dc, saved);
    if (bufferDc && bufferBitmap) {
        BitBlt(targetDc, item->rcItem.left, item->rcItem.top,
               bufferWidth, bufferHeight, bufferDc,
               item->rcItem.left, item->rcItem.top, SRCCOPY);
        if (oldBitmap) {
            SelectObject(bufferDc, oldBitmap);
        }
        DeleteObject(bufferBitmap);
        DeleteDC(bufferDc);
    }
    return true;
}

std::wstring PickerViewStatusText() {
    if (g_carouselInterface) {
        const WCHAR* style = L"Cover Flow";
        switch (g_carouselStyle) {
            case CarouselStyle::Deck: style = L"Deck"; break;
            case CarouselStyle::Flow: style = L"Curved Flow"; break;
            case CarouselStyle::Strip: style = L"Strip"; break;
            case CarouselStyle::Fan: style = L"Fan"; break;
            case CarouselStyle::Slant: style = L"Slanted Cards"; break;
            case CarouselStyle::Cards: style = L"Straight Cards"; break;
            case CarouselStyle::CoverFlow: style = L"Cover Flow"; break;
        }
        return std::wstring(L"View: ") + style;
    }
    if (g_fullscreenGrid) {
        return g_hexagonGrid ? L"View: Honeycomb"
                             : L"View: Fullscreen";
    }
    return L"View: Compact";
}

std::wstring WallpaperTransitionStatusText() {
    switch (g_transitionMode) {
        case -1: return L"Transition: None";
        case 0: return L"Transition: Fade";
        case 1: return L"Transition: Iris";
        case 2: return L"Transition: Slide";
        case 3: return L"Transition: Zoom";
        case 4: return L"Transition: Wipe";
        case 5: return L"Transition: Dissolve";
        case 6: return L"Transition: Blur Fade";
        case 7: return L"Transition: Split Reveal";
        case 9: return L"Transition: Wave";
        case 8: return L"Transition: Random";
        default: return L"Transition: Random";
    }
}

std::vector<std::wstring> PickerShortcutKeys(const HotkeyBinding& binding) {
    if (!binding.key) return {};
    std::vector<std::wstring> keys;
    if (binding.modifiers & MOD_CONTROL) keys.emplace_back(L"Ctrl");
    if (binding.modifiers & MOD_ALT) keys.emplace_back(L"Alt");
    if (binding.modifiers & MOD_SHIFT) keys.emplace_back(L"Shift");
    if (binding.modifiers & MOD_WIN) keys.emplace_back(L"Win");
    if ((binding.key >= 'A' && binding.key <= 'Z') ||
        (binding.key >= '0' && binding.key <= '9')) {
        keys.emplace_back(1, static_cast<wchar_t>(binding.key));
    } else if (binding.key >= VK_F1 && binding.key <= VK_F24) {
        keys.push_back(L"F" + std::to_wstring(binding.key - VK_F1 + 1));
    } else {
        UINT scan = MapVirtualKeyW(binding.key, MAPVK_VK_TO_VSC_EX);
        WCHAR name[32]{};
        const LONG parameter = static_cast<LONG>((scan & 0xff) << 16) |
            ((scan & 0xff00) ? (1L << 24) : 0);
        if (!GetKeyNameTextW(parameter, name, static_cast<int>(std::size(name)))) {
            return {};
        }
        keys.emplace_back(name);
    }
    return keys;
}

bool DrawPageLabel(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC || item->CtlID != kPageLabelId) {
        return false;
    }

    const bool searchOnly = IsSearchOnlyFloatingPanel();
    const bool floatingPanel = HasFloatingControlPanel();
    const COLORREF background = floatingPanel ? ControlPanelFillColor() : g_background;
    if (!DrawPickerD2DFill(item->hDC, item->rcItem, background)) {
        FillRect(item->hDC, &item->rcItem,
                 floatingPanel ? g_controlPanelBrush : g_backgroundBrush);
    }
    const int saved = SaveDC(item->hDC);
    if (!saved) return true;
    SetBkMode(item->hDC, TRANSPARENT);
    if (g_pickerFont) SelectObject(item->hDC, g_pickerFont);

    const LONG left = item->rcItem.left + 3;
    const LONG right = item->rcItem.right - 3;
    LONG top = item->rcItem.top + 2;
    std::vector<PickerD2DTextCommand> commands;
    if (!searchOnly) {
        if (floatingPanel) {
            const RECT divider{left, top, right, top + 1};
            DrawPickerD2DFill(item->hDC, divider,
                              MixThemeColors(g_background, g_muted, 22));
            top += 2;
        }
        std::wstring navigation;
        if (g_images.empty() || DisplayImageCount() == 0) {
            WCHAR message[256]{};
            GetWindowTextW(item->hwndItem, message, static_cast<int>(std::size(message)));
            navigation = message;
        } else {
            const int image = !g_carouselInterface && g_hoveredGridImage >= 0
                ? g_hoveredGridImage : g_selectedImage;
            const size_t position = image >= 0
                ? DisplayPositionForImageIndex(static_cast<size_t>(image)) + 1 : 0;
            navigation = std::to_wstring(position) + L" / " +
                         std::to_wstring(DisplayImageCount());
            if (g_showNavigationHelpers) {
                navigation += L"  ·  Arrow keys move  ·  Enter/Space applies  ·  Scroll to browse";
            }
        }
        commands.push_back({std::move(navigation),
                            {left, top, right, top + kPickerStatusRowHeight},
                            g_muted, false, g_fullscreenGrid, true});
        top += kPickerStatusRowHeight;
    }

    const auto addStatus = [&](std::wstring label, const HotkeyBinding& binding) {
        LONG textRight = right;
        if (g_showNavigationHelpers) {
            const auto keys = PickerShortcutKeys(binding);
            std::vector<LONG> widths;
            LONG total = 0;
            for (const auto& key : keys) {
                SIZE extent{};
                GetTextExtentPoint32W(item->hDC, key.c_str(),
                                      static_cast<int>(key.size()), &extent);
                const LONG width = std::max<LONG>(17, extent.cx + 10);
                widths.push_back(width);
                total += width + 4;
            }
            if (total && total + 72 < right - left) {
                LONG x = right - total + 4;
                textRight = x - 8;
                for (size_t i = 0; i < keys.size(); ++i) {
                    const RECT cap{x, top + 2, x + widths[i],
                                   top + kPickerStatusRowHeight - 3};
                    PickerD2DTextCommand keycap{keys[i], cap, g_muted, false, true};
                    keycap.keycap = true;
                    commands.push_back(std::move(keycap));
                    x += widths[i] + 4;
                }
            }
        }
        commands.push_back({std::move(label),
                            {left, top, textRight, top + kPickerStatusRowHeight},
                            g_text, false, false, true});
        top += kPickerStatusRowHeight;
    };
    addStatus(g_carouselInterface ? L"Picker: Carousel" : L"Picker: Gallery",
              g_pickerCategoryHotkey);
    addStatus(PickerViewStatusText(), g_pickerViewHotkey);
    addStatus(WallpaperTransitionStatusText(), g_wallpaperTransitionHotkey);
    if (!DrawPickerD2DTextBatch(item->hDC, item->rcItem, commands)) {
        DrawPickerGdiTextFallback(item->hDC, commands);
    }
    RestoreDC(item->hDC, saved);
    return true;
}

// Grid, Carousel, and Honeycomb rendering

void SetGridTileShape(HWND tile, bool hexagon) {
    if (!tile) {
        return;
    }
    if (!hexagon) {
        SetWindowRgn(tile, nullptr, TRUE);
        return;
    }
    RECT rect{};
    GetClientRect(tile, &rect);
    const int width = rect.right;
    const int height = rect.bottom;
    if (width <= 0 || height <= 0) {
        return;
    }
    POINT points[6] = {
        {width / 4, 0}, {width * 3 / 4, 0},
        {width, height / 2}, {width * 3 / 4, height},
        {width / 4, height}, {0, height / 2}};
    HRGN region = CreatePolygonRgn(points, 6, WINDING);
    if (region) {
        SetWindowRgn(tile, region, TRUE);
    }
}

void PositionGridCanvasFromTiles() {
    if (!g_pickerWindow || !g_carouselView || !g_pageSize) {
        return;
    }
    RECT bounds{};
    bool hasBounds = false;
    for (size_t slot = 0; slot < g_pageSize; ++slot) {
        if (!g_tiles[slot]) continue;
        RECT tile{};
        if (!GetWindowRect(g_tiles[slot], &tile)) continue;
        MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                        reinterpret_cast<POINT*>(&tile), 2);
        if (!hasBounds) {
            bounds = tile;
            hasBounds = true;
        } else {
            bounds.left = std::min(bounds.left, tile.left);
            bounds.top = std::min(bounds.top, tile.top);
            bounds.right = std::max(bounds.right, tile.right);
            bounds.bottom = std::max(bounds.bottom, tile.bottom);
        }
    }
    if (hasBounds) {
        MoveWindow(g_carouselView, bounds.left, bounds.top,
                   std::max(1L, bounds.right - bounds.left),
                   std::max(1L, bounds.bottom - bounds.top), FALSE);
    }
}

int InterfaceBorderWidth(bool fullSize) {
    const UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    const int baseWidth = fullSize
        ? kFullscreenInterfaceBorderWidth
        : kCompactInterfaceBorderWidth;
    return std::max(1, MulDiv(baseWidth, (int)(dpi ? dpi : 96), 96));
}

std::wstring FormatImageFileSize(ULONGLONG bytes) {
    static constexpr PCWSTR units[] = {
        L"B", L"KB", L"MB", L"GB", L"TB"};
    double value = (double)bytes;
    size_t unit = 0;
    while (value >= 1024.0 && unit + 1 < sizeof(units) / sizeof(units[0])) {
        value /= 1024.0;
        ++unit;
    }
    WCHAR text[48]{};
    if (unit == 0) {
        swprintf_s(text, sizeof(text) / sizeof(text[0]),
                   L"%.0f %ls", value, units[unit]);
    } else {
        swprintf_s(text, sizeof(text) / sizeof(text[0]),
                   L"%.1f %ls", value, units[unit]);
    }
    return text;
}





bool EnsurePickerD2DTarget(int width, int height, const wchar_t* caller = L"other") {
    if (width <= 0 || height <= 0) {
        return false;
    }
    if (!g_pickerD2DFactory &&
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 g_pickerD2DFactory.put()))) {
        return false;
    }
    if (!g_pickerLayerDc) {
        g_pickerLayerDc = CreateCompatibleDC(nullptr);
        if (!g_pickerLayerDc) {
            return false;
        }
    }
    // Keep the shared DIB at its high-water dimensions. Carousel style
    // transitions can resize the owner-draw canvas on every animation tick;
    // reallocating the shared bitmap for each intermediate size causes a
    // visible hitch. Smaller panel and text draws can bind a smaller region
    // of the same bitmap without changing its allocation.
    if (!g_pickerLayerBitmap || g_pickerLayerSize.cx < width ||
        g_pickerLayerSize.cy < height) {
        const int oldWidth = g_pickerLayerSize.cx;
        const int oldHeight = g_pickerLayerSize.cy;
        const int allocationWidth = std::max(oldWidth, width);
        const int allocationHeight = std::max(oldHeight, height);
        LARGE_INTEGER resizeStart{};
        const bool measureResize = g_carouselMotionDiag.active &&
            QueryPerformanceCounter(&resizeStart);
        if (g_pickerLayerBitmap) {
            if (g_pickerLayerOldBitmap) {
                SelectObject(g_pickerLayerDc, g_pickerLayerOldBitmap);
                g_pickerLayerOldBitmap = nullptr;
            }
            DeleteObject(g_pickerLayerBitmap);
            g_pickerLayerBitmap = nullptr;
        }
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = allocationWidth;
        info.bmiHeader.biHeight = -allocationHeight;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* pixels = nullptr;
        g_pickerLayerBitmap = CreateDIBSection(
            g_pickerLayerDc, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
        if (!g_pickerLayerBitmap) {
            return false;
        }
        g_pickerLayerOldBitmap =
            SelectObject(g_pickerLayerDc, g_pickerLayerBitmap);
        g_pickerLayerSize = {allocationWidth, allocationHeight};
        if (measureResize && g_carouselMotionDiag.active) {
            LARGE_INTEGER resizeEnd{};
            QueryPerformanceCounter(&resizeEnd);
            auto& diag = g_carouselMotionDiag;
            const double ms = CarouselDiagElapsedMs(resizeStart, resizeEnd);
            ++diag.bufferResizeCount;
            diag.bufferResizeTotalMs += ms;
            diag.bufferResizeMaxMs = std::max(diag.bufferResizeMaxMs, ms);
            if (diag.bufferResizeEventCount < diag.bufferResizeEvents.size()) {
                auto& event = diag.bufferResizeEvents[diag.bufferResizeEventCount++];
                event.timestamp = resizeEnd;
                event.oldWidth = oldWidth;
                event.oldHeight = oldHeight;
                event.newWidth = width;
                event.newHeight = height;
                event.elapsedMs = ms;
                event.caller = caller;
            }
        }
    }
    if (!g_pickerD2DTarget) {
        const auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        if (FAILED(g_pickerD2DFactory->CreateDCRenderTarget(
                &properties, g_pickerD2DTarget.put())) ||
            FAILED(g_pickerD2DTarget->CreateSolidColorBrush(
                D2D1::ColorF(0, 0, 0, 1), g_pickerD2DBrush.put())) ||
            FAILED(g_pickerD2DTarget->CreateLayer(
                nullptr, g_pickerD2DLayer.put())) ||
            FAILED(g_pickerD2DTarget->CreateLayer(
                nullptr, g_pickerD2DTransitionLayer.put())) ||
            FAILED(g_pickerD2DTarget->CreateLayer(
                nullptr, g_pickerD2DEntranceLayer.put()))) {
            g_pickerD2DLayer = nullptr;
            g_pickerD2DTransitionLayer = nullptr;
            g_pickerD2DEntranceLayer = nullptr;
            g_pickerD2DBrush = nullptr;
            g_pickerD2DTarget = nullptr;
            return false;
        }
        g_pickerD2DTarget->SetAntialiasMode(
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        g_pickerD2DTarget->SetTextAntialiasMode(
            D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    const RECT bounds{0, 0, width, height};
    LARGE_INTEGER bindStart{};
    const bool measureBind = g_carouselMotionDiag.active &&
        QueryPerformanceCounter(&bindStart);
    const HRESULT bindResult = g_pickerD2DTarget->BindDC(g_pickerLayerDc, &bounds);
    if (measureBind && g_carouselMotionDiag.active) {
        LARGE_INTEGER bindEnd{};
        QueryPerformanceCounter(&bindEnd);
        auto& diag = g_carouselMotionDiag;
        const double ms = CarouselDiagElapsedMs(bindStart, bindEnd);
        ++diag.bufferBindCount;
        diag.bufferBindTotalMs += ms;
        diag.bufferBindMaxMs = std::max(diag.bufferBindMaxMs, ms);
        if (ms >= 1.0 && diag.slowBindEventCount < diag.slowBindEvents.size()) {
            auto& event = diag.slowBindEvents[diag.slowBindEventCount++];
            event.timestamp = bindEnd;
            event.tick = diag.timerTicks;
            event.width = width;
            event.height = height;
            event.elapsedMs = ms;
            event.caller = caller;
        }
    }
    return SUCCEEDED(bindResult);
}

bool DrawPickerD2DControlPanel(HDC dc, const RECT& bounds,
                               COLORREF backgroundColor,
                               COLORREF panelColor, float radius,
                               COLORREF borderColor, float borderWidth,
                               bool drawPanel) {
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    if (!dc || width <= 0 || height <= 0 ||
        !EnsurePickerD2DTarget(width, height, L"panel-fill")) {
        return false;
    }

    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    winrt::com_ptr<ID2D1SolidColorBrush> backgroundBrush;
    winrt::com_ptr<ID2D1SolidColorBrush> panelBrush;
    winrt::com_ptr<ID2D1SolidColorBrush> borderBrush;
    const auto d2dColor = [](COLORREF value) {
        return D2D1::ColorF(GetRValue(value) / 255.0f,
                            GetGValue(value) / 255.0f,
                            GetBValue(value) / 255.0f, 1.0f);
    };
    if (FAILED(target->CreateSolidColorBrush(d2dColor(backgroundColor),
                                             backgroundBrush.put())) ||
        (drawPanel && FAILED(target->CreateSolidColorBrush(
             d2dColor(panelColor), panelBrush.put()))) ||
        (drawPanel && borderWidth > 0 && FAILED(target->CreateSolidColorBrush(
             d2dColor(borderColor), borderBrush.put())))) {
        return false;
    }

    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->Clear(D2D1::ColorF(0, 0, 0, 0));
    target->FillRectangle(D2D1::RectF(0, 0, (float)width, (float)height),
                          backgroundBrush.get());
    if (drawPanel) {
        const D2D1_RECT_F panelBounds{
            1.5f, 1.5f, (float)width - 1.5f, (float)height - 1.5f};
        const float cornerRadius = std::clamp(
            radius, 0.0f, std::min(width, height) / 2.0f);
        const D2D1_ROUNDED_RECT panel = D2D1::RoundedRect(
            panelBounds, cornerRadius, cornerRadius);
        target->FillRoundedRectangle(&panel, panelBrush.get());
        if (borderBrush) {
            target->DrawRoundedRectangle(&panel, borderBrush.get(),
                                         borderWidth);
        }
    }
    if (FAILED(target->EndDraw())) {
        return false;
    }

    // The composite is fully opaque, so copy its exact RGB values. This is
    // important when backgroundColor is the layered window's transparency key.
    return BitBlt(dc, bounds.left, bounds.top, width, height,
                  g_pickerLayerDc, 0, 0, SRCCOPY) != FALSE;
}

bool DrawPickerD2DFill(HDC dc, const RECT& rect, COLORREF color) {
    return DrawPickerD2DControlPanel(dc, rect, color, color, 0.0f,
                                     color, 0.0f, false);
}

bool DrawPickerD2DTextBatch(
    HDC dc, const RECT& bounds,
    const std::vector<PickerD2DTextCommand>& commands) {
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    if (!dc || width <= 0 || height <= 0 || commands.empty() ||
        !EnsurePickerD2DTarget(width, height, L"panel-text")) {
        return false;
    }

    UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!dpi) {
        dpi = 96;
    }
    if (g_pickerControlTextDpi != dpi) {
        g_pickerControlTextFormat = nullptr;
        g_pickerControlIconFormat = nullptr;
        g_pickerControlEllipsis = nullptr;
        g_pickerControlTextDpi = dpi;
    }
    if (!g_pickerDWriteFactory &&
        FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(g_pickerDWriteFactory.put())))) {
        return false;
    }
    const float bodySize = 10.0f * dpi / 72.0f;
    const float iconSize = 9.0f * dpi / 72.0f;
    if (!g_pickerControlTextFormat &&
        FAILED(g_pickerDWriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, bodySize,
            L"en-us", g_pickerControlTextFormat.put()))) {
        return false;
    }
    if (!g_pickerControlIconFormat &&
        FAILED(g_pickerDWriteFactory->CreateTextFormat(
            L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, iconSize,
            L"en-us", g_pickerControlIconFormat.put()))) {
        return false;
    }
    g_pickerControlTextFormat->SetWordWrapping(
        DWRITE_WORD_WRAPPING_NO_WRAP);
    g_pickerControlIconFormat->SetWordWrapping(
        DWRITE_WORD_WRAPPING_NO_WRAP);
    if (!g_pickerControlEllipsis &&
        FAILED(g_pickerDWriteFactory->CreateEllipsisTrimmingSign(
            g_pickerControlTextFormat.get(),
            g_pickerControlEllipsis.put()))) {
        return false;
    }

    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    ID2D1SolidColorBrush* brush = g_pickerD2DBrush.get();
    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->Clear(D2D1::ColorF(0, 0, 0, 0));
    for (const PickerD2DTextCommand& command : commands) {
        if (command.text.empty()) {
            continue;
        }
        const RECT localRect{
            command.rect.left - bounds.left,
            command.rect.top - bounds.top,
            command.rect.right - bounds.left,
            command.rect.bottom - bounds.top};
        const float layoutWidth = (float)std::max<LONG>(
            1, localRect.right - localRect.left);
        const float layoutHeight = (float)std::max<LONG>(
            1, localRect.bottom - localRect.top);
        IDWriteTextFormat* format = command.icon
            ? g_pickerControlIconFormat.get()
            : g_pickerControlTextFormat.get();
        winrt::com_ptr<IDWriteTextLayout> layout;
        if (FAILED(g_pickerDWriteFactory->CreateTextLayout(
                command.text.c_str(), (UINT32)command.text.size(), format,
                layoutWidth, layoutHeight, layout.put()))) {
            target->EndDraw();
            return false;
        }
        layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        layout->SetTextAlignment(command.centered
            ? DWRITE_TEXT_ALIGNMENT_CENTER
            : DWRITE_TEXT_ALIGNMENT_LEADING);
        layout->SetParagraphAlignment(command.centerVertically
            ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER
            : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        if (command.ellipsis && !command.icon) {
            const DWRITE_TRIMMING trimming{
                DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            layout->SetTrimming(&trimming,
                                g_pickerControlEllipsis.get());
        }

        if (command.keycap) {
            const auto shape = D2D1::RoundedRect(
                D2D1::RectF(localRect.left + 0.5f, localRect.top + 0.5f,
                            localRect.right - 0.5f, localRect.bottom - 0.5f),
                3.0f, 3.0f);
            brush->SetColor(QuickEditD2DColor(g_surface));
            target->FillRoundedRectangle(shape, brush);
            brush->SetColor(QuickEditD2DColor(
                MixThemeColors(g_surface, g_muted, 40)));
            target->DrawRoundedRectangle(shape, brush);
        }
        brush->SetColor(D2D1::ColorF(
            GetRValue(command.color) / 255.0f,
            GetGValue(command.color) / 255.0f,
            GetBValue(command.color) / 255.0f, 1.0f));
        if (command.rotationDegrees != 0.0f) {
            const D2D1_POINT_2F center = D2D1::Point2F(
                (localRect.left + localRect.right) / 2.0f,
                (localRect.top + localRect.bottom) / 2.0f);
            target->SetTransform(D2D1::Matrix3x2F::Rotation(
                command.rotationDegrees, center));
        }
        float textTop = static_cast<float>(localRect.top);
        if (command.keycap) {
            DWRITE_OVERHANG_METRICS ink{};
            if (SUCCEEDED(layout->GetOverhangMetrics(&ink))) {
                textTop += (ink.top - ink.bottom) * 0.5f;
            }
        }
        target->DrawTextLayout(
            D2D1::Point2F(static_cast<float>(localRect.left), textTop),
            layout.get(), brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if (command.rotationDegrees != 0.0f) {
            target->SetTransform(D2D1::Matrix3x2F::Identity());
        }
    }
    if (FAILED(target->EndDraw())) {
        return false;
    }

    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    return AlphaBlend(dc, bounds.left, bounds.top, width, height,
                      g_pickerLayerDc, 0, 0, width, height, blend) != FALSE;
}

void DrawPickerGdiTextFallback(
    HDC dc, const std::vector<PickerD2DTextCommand>& commands) {
    if (!dc) {
        return;
    }
    const int saved = SaveDC(dc);
    if (!saved) {
        return;
    }
    SetBkMode(dc, TRANSPARENT);
    for (const PickerD2DTextCommand& command : commands) {
        HFONT font = command.icon ? g_breadcrumbIconFont : g_pickerFont;
        if (font) {
            SelectObject(dc, font);
        }
        SetTextColor(dc, command.color);
        if (command.icon && command.rotationDegrees != 0.0f) {
            DrawRotatedBreadcrumbChevron(dc, command.rect,
                                          command.rotationDegrees);
            continue;
        }
        UINT flags = (command.centered ? DT_CENTER : DT_LEFT) |
                     DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX;
        if (command.ellipsis) {
            flags |= DT_END_ELLIPSIS;
        }
        RECT textRect = command.rect;
        DrawTextW(dc, command.text.c_str(), (int)command.text.size(),
                  &textRect, flags);
    }
    RestoreDC(dc, saved);
}

bool DrawPickerD2DRoundedSurface(HDC dc, const RECT& rect, float radius,
                                 COLORREF fillColor, BYTE fillAlpha,
                                 COLORREF borderColor, BYTE borderAlpha,
                                 float borderWidth) {
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    if (!dc || width <= 0 || height <= 0 ||
        (fillAlpha == 0 && borderAlpha == 0) ||
        !EnsurePickerD2DTarget(width, height, L"rounded-surface")) {
        return false;
    }
    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    winrt::com_ptr<ID2D1SolidColorBrush> fillBrush;
    winrt::com_ptr<ID2D1SolidColorBrush> borderBrush;
    const float fillOpacity = fillAlpha / 255.0f;
    const float borderOpacity = borderAlpha / 255.0f;
    const auto color = [](COLORREF value, float opacity) {
        return D2D1::ColorF(GetRValue(value) / 255.0f,
                            GetGValue(value) / 255.0f,
                            GetBValue(value) / 255.0f, opacity);
    };
    const D2D1_RECT_F shapeRect{
        0.5f, 0.5f, (float)width - 0.5f, (float)height - 0.5f};
    const float cornerRadius = std::clamp(
        radius, 0.0f, std::min(width, height) / 2.0f);
    const D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(
        shapeRect, cornerRadius, cornerRadius);
    const bool fillReady = fillAlpha == 0 || SUCCEEDED(
        target->CreateSolidColorBrush(color(fillColor, fillOpacity),
                                      fillBrush.put()));
    const bool borderReady = borderAlpha == 0 || borderWidth <= 0 ||
        SUCCEEDED(target->CreateSolidColorBrush(
            color(borderColor, borderOpacity), borderBrush.put()));
    if (!fillReady || !borderReady) {
        return false;
    }

    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (fillAlpha) {
        target->FillRoundedRectangle(&rounded, fillBrush.get());
    }
    if (borderAlpha && borderWidth > 0) {
        target->DrawRoundedRectangle(&rounded, borderBrush.get(), borderWidth);
    }
    if (FAILED(target->EndDraw())) {
        return false;
    }

    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    return AlphaBlend(dc, rect.left, rect.top, width, height,
                      g_pickerLayerDc, 0, 0, width, height, blend) != FALSE;
}


namespace {
struct CarouselCardGeometry {
    Gdiplus::PointF points[4];
    Gdiplus::PointF imagePoints[4];
    Gdiplus::RectF bounds;
    Gdiplus::RectF imageBounds;
    double centerX;
    double centerY;
    double halfWidth;
    double halfHeight;
    double skew;
    float angle;
    float depth;
    float opacity;
    float closeness;
    float yaw;
    float cornerRadius;
    float scale;
    double cameraHorizon;
    double cameraDistance;
    bool slopeRight;
};

CarouselCardGeometry GetCarouselCardGeometry(const RECT& area, double delta,
                                              CarouselStyle style) {
    const int fallbackWidth =
        std::max(1, static_cast<int>(area.right - area.left));
    const int fallbackHeight =
        std::max(1, static_cast<int>(area.bottom - area.top));
    int monitorWidth = fallbackWidth;
    int monitorHeight = fallbackHeight;
    UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!dpi) dpi = 96;
    GetCarouselMonitorSize(g_pickerWindow, fallbackWidth, fallbackHeight,
                           &monitorWidth, &monitorHeight, &dpi);
    const CarouselReferenceMetrics metrics = GetCarouselReferenceMetrics(
        monitorWidth, monitorHeight, dpi);
    const float distance = (float)std::fabs(delta);
    const float sign = delta < 0.0 ? -1.0f : 1.0f;
    const float linear = std::clamp(1.0f - distance, 0.0f, 1.0f);
    const float emphasis = linear * linear * (3.0f - 2.0f * linear);
    const float centerX = (area.left + area.right) / 2.0f;
    const float rowCenterY = (area.top + area.bottom) / 2.0f;
    float cardWidth = metrics.bigWidth;
    float cardHeight = metrics.bigHeight;
    float x = centerX;
    float y = rowCenterY;
    float scale = 1.0f;
    float angle = 0.0f;
    float skew = 0.0f;
    float yaw = 0.0f;
    float alpha = 1.0f;
    float closeness = std::clamp(1.0f - distance, 0.0f, 1.0f);

    switch (style) {
        case CarouselStyle::CoverFlow: {
            constexpr float kCoverYaw = 1.05f;
            constexpr float kCoverOffset = 0.74f;
            constexpr float kCoverStep = 0.17f;
            constexpr float kCoverReach = 6.2f;
            const float first = std::min(distance, 1.0f);
            const float beyond = std::max(distance - 1.0f, 0.0f);
            const float spread = 1.0f;
            const float turnProgress = std::clamp(distance, 0.0f, 1.0f);
            const float sideTurn = turnProgress * turnProgress *
                                  (3.0f - 2.0f * turnProgress);
            x += sign * metrics.coverWidth *
                 (kCoverOffset * first + kCoverStep * beyond) *
                 (0.4f + 0.6f * spread);
            cardWidth = metrics.coverWidth;
            cardHeight = metrics.coverHeight;
            const float horizon = rowCenterY -
                                  std::round(metrics.bigHeight * 0.10f);
            y = horizon +
                (metrics.coverHeight - cardHeight) / 2.0f;
            // Keep every card the same base size. The center stays face-on,
            // while the side cards turn inward as they move away from it.
            yaw = -sign * kCoverYaw * sideTurn;
            alpha = std::clamp((kCoverReach - distance) / 1.8f,
                               0.0f, 1.0f);
            closeness = std::clamp(1.0f - distance, 0.0f, 1.0f);
            break;
        }
        case CarouselStyle::Deck: {
            constexpr float kDeckShrink = 0.14f;
            constexpr float kDeckPeek = 0.18f;
            constexpr float kDeckTilt = 3.0f;
            constexpr float kDeckReach = 5.2f;
            scale = std::max(0.45f, 1.0f - kDeckShrink * distance);
            const float spread = 1.0f;
            const float offset = metrics.deckWidth *
                (0.5f + kDeckPeek * distance - 0.5f * scale) *
                (0.3f + 0.7f * spread);
            x += sign * offset;
            y = rowCenterY + metrics.deckCenterY - metrics.deckHeight *
                0.035f * std::min(distance, 3.0f);
            cardWidth = metrics.deckWidth * scale;
            cardHeight = metrics.deckHeight * scale;
            angle = sign * kDeckTilt * std::min(distance, 2.0f);
            alpha = std::clamp((kDeckReach - distance) / 1.6f,
                               0.0f, 1.0f);
            break;
        }
        case CarouselStyle::Flow: {
            constexpr float kFlowReach = 5.6f;
            constexpr float kFlowSwing = 0.20f;
            constexpr float kFlowTilt = 8.0f;
            constexpr float kFlowMin = 0.64f;
            const float beyond = std::clamp(distance - 1.0f, 0.0f, 3.0f);
            const float size = (kFlowMin + (1.0f - kFlowMin) * emphasis) *
                               (1.0f - 0.04f * beyond);
            const float open = 1.0f;
            const float offset = metrics.bigWidth *
                (0.52f * std::min(distance, 1.0f) +
                 0.34f * std::max(distance - 1.0f, 0.0f)) * open;
            const float curve = std::tanh((float)delta * 0.9f);
            x += sign * offset;
            y += curve * kFlowSwing * metrics.bigHeight * open;
            cardWidth = metrics.bigWidth * size;
            cardHeight = metrics.bigHeight * size;
            angle = curve * kFlowTilt * open;
            alpha = std::clamp((kFlowReach - distance) / 1.6f,
                               0.0f, 1.0f);
            closeness = linear;
            break;
        }
        case CarouselStyle::Fan: {
            constexpr float kFanStepDeg = 5.0f;
            constexpr float kFanGapDeg = 4.0f;
            constexpr float kFanSmall = 0.84f;
            constexpr float kFanLift = 0.06f;
            constexpr float kFanReach = 5.0f;
            const float fanAngle = ((float)delta * kFanStepDeg +
                sign * std::min(distance, 1.0f) * kFanGapDeg);
            const float radians = fanAngle * 3.14159265f / 180.0f;
            scale = kFanSmall + (1.0f - kFanSmall) * emphasis;
            x += metrics.fanRadius * std::sin(radians);
            y = area.top + metrics.fanCenterY +
                metrics.fanRadius * (1.0f - std::cos(radians)) -
                metrics.fanHeight * kFanLift * emphasis;
            cardWidth = metrics.fanWidth * scale;
            cardHeight = metrics.fanHeight * scale;
            angle = fanAngle;
            alpha = std::clamp((kFanReach - distance) / 1.2f,
                               0.0f, 1.0f);
            closeness = emphasis;
            break;
        }
        case CarouselStyle::Slant:
        case CarouselStyle::Cards: {
            const bool slanted = style == CarouselStyle::Slant;
            const float smallWidth = metrics.slantSmallWidth;
            const float gap = metrics.slantGap;
            cardWidth = smallWidth +
                        (metrics.bigWidth - smallWidth) * closeness;
            const float shift = sign *
                (metrics.bigWidth - smallWidth) / 2.0f *
                std::min(distance, 1.0f);
            x += (float)delta * (smallWidth + gap) + shift;
            cardHeight = metrics.bigHeight;
            skew = slanted ? 0.35f : 0.0f;
            alpha = std::clamp((6.5f - distance) / 1.5f,
                               0.0f, 1.0f);
            break;
        }
        case CarouselStyle::Strip:
        default: {
            const float close = std::clamp(1.0f - distance, 0.0f, 1.0f);
            cardWidth = metrics.smallWidth +
                        (metrics.bigWidth - metrics.smallWidth) * close;
            cardHeight = metrics.smallHeight +
                         (metrics.bigHeight - metrics.smallHeight) * close;
            const float shift = sign * (metrics.bigWidth - metrics.smallWidth) /
                                2.0f * std::min(distance, 1.0f);
            x += (float)delta * (metrics.smallWidth + metrics.gap) + shift;
            closeness = close;
            break;
        }
    }

    cardWidth *= scale;
    cardHeight *= scale;
    const double halfWidth = cardWidth / 2.0;
    const double halfHeight = cardHeight / 2.0;
    const double imageReachWidth = cardWidth + std::abs(skew) * cardHeight;
    const double halfImageWidth = imageReachWidth / 2.0;
    const double radians = angle * 3.14159265358979323846 / 180.0;
    const double cosine = std::cos(radians);
    const double sine = std::sin(radians);
    const bool perspective = style == CarouselStyle::CoverFlow &&
                             std::abs(yaw) > 0.002f;
    const double horizon = rowCenterY -
                           std::round(metrics.bigHeight * 0.10f);
    const double cameraDistance = 2.4 * metrics.coverWidth;
    const double cosineYaw = std::cos(yaw);
    const double sineYaw = std::sin(yaw);

    const auto transformPoint = [&](double px, double py) {
        const double relativeY = py - y;
        const double shearedX = px - skew * relativeY;
        const double dx = shearedX - x;
        const double dy = relativeY;
        return Gdiplus::PointF(
            (Gdiplus::REAL)(x + dx * cosine - dy * sine),
            (Gdiplus::REAL)(y + dx * sine + dy * cosine));
    };
    const auto transformImagePoint = [&](double px, double py) {
        const double dx = px - x;
        const double dy = py - y;
        return Gdiplus::PointF(
            (Gdiplus::REAL)(x + dx * cosine - dy * sine),
            (Gdiplus::REAL)(y + dx * sine + dy * cosine));
    };
    const auto placePerspectivePoint = [&](double localX, double localY) {
        const double denominator = cameraDistance + localX * sineYaw;
        const double factor = cameraDistance /
            (std::abs(denominator) < 0.001 ? 0.001 : denominator);
        const double screenX = x + localX * cosineYaw * factor;
        const double screenY = horizon + ((y - horizon) + localY) * factor;
        return transformPoint(screenX, screenY);
    };

    const double left = x - halfWidth;
    const double right = x + halfWidth;
    const double top = y - halfHeight;
    const double bottom = y + halfHeight;
    Gdiplus::PointF shapePoints[4];
    if (perspective) {
        shapePoints[0] = placePerspectivePoint(-halfWidth, -halfHeight);
        shapePoints[1] = placePerspectivePoint(halfWidth, -halfHeight);
        shapePoints[2] = placePerspectivePoint(halfWidth, halfHeight);
        shapePoints[3] = placePerspectivePoint(-halfWidth, halfHeight);
    } else {
        const double xOffsets[4] = {-halfWidth, halfWidth, halfWidth,
                                    -halfWidth};
        const double yOffsets[4] = {-halfHeight, -halfHeight,
                                    halfHeight, halfHeight};
        for (int i = 0; i < 4; ++i) {
            shapePoints[i] = transformPoint(x + xOffsets[i],
                                            y + yOffsets[i]);
        }
    }

    double minX = std::numeric_limits<double>::max();
    double minY = std::numeric_limits<double>::max();
    double maxX = std::numeric_limits<double>::lowest();
    double maxY = std::numeric_limits<double>::lowest();
    for (int i = 0; i < 4; ++i) {
        minX = std::min(minX, (double)shapePoints[i].X);
        minY = std::min(minY, (double)shapePoints[i].Y);
        maxX = std::max(maxX, (double)shapePoints[i].X);
        maxY = std::max(maxY, (double)shapePoints[i].Y);
    }

    CarouselCardGeometry geometry{};
    for (int i = 0; i < 4; ++i) {
        geometry.points[i] = shapePoints[i];
    }
    const double imageLeft = x - halfImageWidth;
    const double imageRight = x + halfImageWidth;
    const double imageTop = top;
    const double imageBottom = bottom;
    const double imageXOffsets[4] = {-halfImageWidth, halfImageWidth,
                                     halfImageWidth, -halfImageWidth};
    const double imageYOffsets[4] = {-halfHeight, -halfHeight,
                                     halfHeight, halfHeight};
    for (int i = 0; i < 4; ++i) {
        geometry.imagePoints[i] = transformImagePoint(
            x + imageXOffsets[i], y + imageYOffsets[i]);
    }
    geometry.bounds = Gdiplus::RectF(
        (Gdiplus::REAL)minX, (Gdiplus::REAL)minY,
        (Gdiplus::REAL)(maxX - minX), (Gdiplus::REAL)(maxY - minY));
    geometry.imageBounds = Gdiplus::RectF(
        (Gdiplus::REAL)imageLeft, (Gdiplus::REAL)imageTop,
        (Gdiplus::REAL)(imageRight - imageLeft),
        (Gdiplus::REAL)(imageBottom - imageTop));
    geometry.centerX = x;
    geometry.centerY = y;
    geometry.halfWidth = halfWidth;
    geometry.halfHeight = halfHeight;
    geometry.skew = skew;
    geometry.angle = angle;
    geometry.depth = distance;
    geometry.opacity = alpha;
    geometry.closeness = closeness;
    geometry.yaw = yaw;
    geometry.cornerRadius =
        std::round((float)kPickerSurfaceCornerRadius * metrics.scale) *
        (1.0f - 0.7f * std::clamp(skew / 0.35f, 0.0f, 1.0f));
    geometry.scale = metrics.scale;
    geometry.cameraHorizon = horizon;
    geometry.cameraDistance = cameraDistance;
    geometry.slopeRight = delta < 0.0;
    return geometry;
}

CarouselCardGeometry InterpolateCarouselGeometry(
    const CarouselCardGeometry& from, const CarouselCardGeometry& to,
    float amount) {
    const auto mix = [amount](double a, double b) {
        return a + (b - a) * amount;
    };
    CarouselCardGeometry result{};
    for (int i = 0; i < 4; ++i) {
        result.points[i] = Gdiplus::PointF(
            (Gdiplus::REAL)mix(from.points[i].X, to.points[i].X),
            (Gdiplus::REAL)mix(from.points[i].Y, to.points[i].Y));
        result.imagePoints[i] = Gdiplus::PointF(
            (Gdiplus::REAL)mix(from.imagePoints[i].X, to.imagePoints[i].X),
            (Gdiplus::REAL)mix(from.imagePoints[i].Y, to.imagePoints[i].Y));
    }
    result.bounds = Gdiplus::RectF(
        (Gdiplus::REAL)mix(from.bounds.X, to.bounds.X),
        (Gdiplus::REAL)mix(from.bounds.Y, to.bounds.Y),
        (Gdiplus::REAL)mix(from.bounds.Width, to.bounds.Width),
        (Gdiplus::REAL)mix(from.bounds.Height, to.bounds.Height));
    result.imageBounds = Gdiplus::RectF(
        (Gdiplus::REAL)mix(from.imageBounds.X, to.imageBounds.X),
        (Gdiplus::REAL)mix(from.imageBounds.Y, to.imageBounds.Y),
        (Gdiplus::REAL)mix(from.imageBounds.Width, to.imageBounds.Width),
        (Gdiplus::REAL)mix(from.imageBounds.Height, to.imageBounds.Height));
    result.centerX = mix(from.centerX, to.centerX);
    result.centerY = mix(from.centerY, to.centerY);
    result.halfWidth = mix(from.halfWidth, to.halfWidth);
    result.halfHeight = mix(from.halfHeight, to.halfHeight);
    result.skew = mix(from.skew, to.skew);
    result.angle = (float)mix(from.angle, to.angle);
    result.depth = (float)mix(from.depth, to.depth);
    result.opacity = (float)mix(from.opacity, to.opacity);
    result.closeness = (float)mix(from.closeness, to.closeness);
    result.yaw = (float)mix(from.yaw, to.yaw);
    result.cornerRadius = (float)mix(from.cornerRadius, to.cornerRadius);
    result.scale = (float)mix(from.scale, to.scale);
    result.cameraHorizon = mix(from.cameraHorizon, to.cameraHorizon);
    result.cameraDistance = mix(from.cameraDistance, to.cameraDistance);
    result.slopeRight = amount < 0.5f ? from.slopeRight : to.slopeRight;
    return result;
}

float CarouselStyleMorphProgress() {
    if (!g_carouselStyleMorphActive) return 1.0f;
    // The style morph is marked active while settings and destination
    // geometry are being prepared. Until the stable union canvas has been
    // installed, keep drawing the exact source pose in the old canvas bounds.
    // Otherwise the first owner-draw can apply destination interpolation
    // before the canvas has moved to the coordinate space used by the morph.
    if (g_carouselGeometryAnimationActive &&
        !g_carouselMorphCanvasRectsValid) {
        return 0.0f;
    }
    const float linear = std::clamp(
        (float)(GetTickCount64() - g_carouselStyleMorphStarted) /
            (float)kCarouselStyleMorphDurationMs,
        0.0f, 1.0f);
    return linear * linear * (3.0f - 2.0f * linear);
}

double CarouselDeltaLimit(CarouselStyle style) {
    switch (style) {
        case CarouselStyle::Slant:
        case CarouselStyle::Cards:
            return 6.5;
        case CarouselStyle::Deck:
            return 5.2;
        case CarouselStyle::Fan:
            return 5.0;
        case CarouselStyle::Flow:
            return 5.6;
        case CarouselStyle::CoverFlow:
            return 6.2;
        case CarouselStyle::Strip:
        default:
            return 6.5;
    }
}

bool HasUsefulCarouselVisibility(const RECT& area,
                                 const CarouselCardGeometry& geometry,
                                 CarouselStyle style) {
    if (geometry.opacity < 0.01f || geometry.bounds.Width <= 0.0f ||
        geometry.bounds.Height <= 0.0f) {
        return false;
    }
    const double left = std::max<double>(area.left, geometry.bounds.X);
    const double right = std::min<double>(
        area.right, geometry.bounds.X + geometry.bounds.Width);
    const double top = std::max<double>(area.top, geometry.bounds.Y);
    const double bottom = std::min<double>(
        area.bottom, geometry.bounds.Y + geometry.bounds.Height);
    if (right <= left || bottom <= top) {
        return false;
    }
    if (style == CarouselStyle::CoverFlow) {
        return (right - left) / geometry.bounds.Width >= 0.30;
    }
    return true;
}

int MeasureCarouselCanvasHeight(int monitorWidth, int monitorHeight,
                                UINT dpi, CarouselStyle style) {
    const int width = std::max(1, monitorWidth);
    const int height = std::max(1, monitorHeight);
    const double margin = std::round(
        12.0 * std::max(1.0, (double)dpi / 96.0));
    const RECT referenceArea{0, 0, width, height};
    const double deltaLimit = CarouselDeltaLimit(style);
    double top = std::numeric_limits<double>::max();
    double bottom = std::numeric_limits<double>::lowest();
    const int sampleCount = (int)std::ceil(deltaLimit * 8.0);
    for (int sample = -sampleCount; sample <= sampleCount; ++sample) {
        const double delta = sample / 8.0;
        const CarouselCardGeometry geometry =
            GetCarouselCardGeometry(referenceArea, delta, style);
        if (geometry.opacity < 0.01f || geometry.bounds.Height <= 0.0f) {
            continue;
        }
        top = std::min(top, (double)geometry.bounds.Y);
        bottom = std::max(bottom,
                          (double)geometry.bounds.Y + geometry.bounds.Height);
    }
    if (top == std::numeric_limits<double>::max() || bottom <= top) {
        return std::max(1, height / 2);
    }

    if (style == CarouselStyle::Fan) {
        // Fan poses are anchored from the canvas top, so preserve their
        // measured lower edge instead of centering the arc vertically.
        return (int)std::ceil(bottom + margin);
    }

    // Every other style positions cards around the canvas center. Reserve
    // enough room for the tallest transformed pose on either side of it.
    const double centerY = height / 2.0;
    const double halfExtent = std::max(centerY - top, bottom - centerY);
    return std::max(1, (int)std::ceil(2.0 * (halfExtent + margin)));
}

bool BuildRoundedCarouselPath(Gdiplus::GraphicsPath& path,
                              const CarouselCardGeometry& geometry) {
    const Gdiplus::REAL radius = (Gdiplus::REAL)std::min(
        geometry.cornerRadius,
        std::min(geometry.bounds.Width, geometry.bounds.Height) * 0.5f);
    Gdiplus::PointF before[4];
    Gdiplus::PointF after[4];
    Gdiplus::PointF controlBefore[4];
    Gdiplus::PointF controlAfter[4];
    constexpr double kappa = 0.5522847498307936;
    for (int i = 0; i < 4; ++i) {
        const Gdiplus::PointF& corner = geometry.points[i];
        const Gdiplus::PointF& previous = geometry.points[(i + 3) % 4];
        const Gdiplus::PointF& next = geometry.points[(i + 1) % 4];
        const double previousX = previous.X - corner.X;
        const double previousY = previous.Y - corner.Y;
        const double nextX = next.X - corner.X;
        const double nextY = next.Y - corner.Y;
        const double previousLength = std::hypot(previousX, previousY);
        const double nextLength = std::hypot(nextX, nextY);
        if (previousLength <= 0.0 || nextLength <= 0.0) {
            return false;
        }
        const double cut = std::min<double>(
            radius, std::min(previousLength, nextLength) * 0.30);
        before[i] = Gdiplus::PointF(
            (Gdiplus::REAL)(corner.X + previousX * cut / previousLength),
            (Gdiplus::REAL)(corner.Y + previousY * cut / previousLength));
        after[i] = Gdiplus::PointF(
            (Gdiplus::REAL)(corner.X + nextX * cut / nextLength),
            (Gdiplus::REAL)(corner.Y + nextY * cut / nextLength));
        controlBefore[i] = Gdiplus::PointF(
            (Gdiplus::REAL)(before[i].X -
                            previousX * cut * kappa / previousLength),
            (Gdiplus::REAL)(before[i].Y -
                            previousY * cut * kappa / previousLength));
        controlAfter[i] = Gdiplus::PointF(
            (Gdiplus::REAL)(after[i].X -
                            nextX * cut * kappa / nextLength),
            (Gdiplus::REAL)(after[i].Y -
                            nextY * cut * kappa / nextLength));
    }

    if (path.StartFigure() != Gdiplus::Ok) {
        return false;
    }
    for (int i = 0; i < 4; ++i) {
        const int next = (i + 1) % 4;
        if (path.AddBezier(before[i], controlBefore[i], controlAfter[i],
                           after[i]) != Gdiplus::Ok ||
            path.AddLine(after[i], before[next]) != Gdiplus::Ok) {
            return false;
        }
    }
    return path.CloseFigure() == Gdiplus::Ok;
}

D2D1_RECT_F GetCenteredImageCrop(
    double targetWidth, double targetHeight, UINT imageWidth,
    UINT imageHeight) {
    D2D1_RECT_F source{0.0f, 0.0f,
                       (float)imageWidth, (float)imageHeight};
    if (targetWidth <= 0.0 || targetHeight <= 0.0 ||
        !imageWidth || !imageHeight) {
        return source;
    }

    const double targetAspect = targetWidth / targetHeight;
    const double imageAspect = (double)imageWidth / imageHeight;
    if (imageAspect > targetAspect) {
        const float cropWidth = (float)(imageHeight * targetAspect);
        source.left = ((float)imageWidth - cropWidth) / 2.0f;
        source.right = source.left + cropWidth;
    } else if (imageAspect < targetAspect) {
        const float cropHeight = (float)(imageWidth / targetAspect);
        source.top = ((float)imageHeight - cropHeight) / 2.0f;
        source.bottom = source.top + cropHeight;
    }
    return source;
}

void DestroyPickerLayeredSurface() {
    g_pickerD2DTarget = nullptr;
    g_pickerD2DBrush = nullptr;
    g_pickerD2DLayer = nullptr;
    g_pickerD2DTransitionLayer = nullptr;
    g_pickerD2DEntranceLayer = nullptr;
    g_pickerInfoTitleFormat = nullptr;
    g_pickerInfoResolutionFormat = nullptr;
    g_pickerInfoDetailFormat = nullptr;
    g_pickerControlTextFormat = nullptr;
    g_pickerControlIconFormat = nullptr;
    g_pickerControlEllipsis = nullptr;
    g_pickerControlTextDpi = 0;
    g_pickerDWriteFactory = nullptr;
    g_pickerInfoDpi = 0;
    if (g_pickerLayerDc) {
        if (g_pickerLayerOldBitmap) {
            SelectObject(g_pickerLayerDc, g_pickerLayerOldBitmap);
            g_pickerLayerOldBitmap = nullptr;
        }
        DeleteDC(g_pickerLayerDc);
        g_pickerLayerDc = nullptr;
    }
    if (g_pickerLayerBitmap) {
        DeleteObject(g_pickerLayerBitmap);
        g_pickerLayerBitmap = nullptr;
    }
    g_pickerLayerSize = {};
}


bool EnsurePickerInfoFormats(UINT dpi) {
    if (!dpi) {
        dpi = 96;
    }
    if (g_pickerInfoDpi != dpi) {
        g_pickerInfoTitleFormat = nullptr;
        g_pickerInfoResolutionFormat = nullptr;
        g_pickerInfoDetailFormat = nullptr;
        g_pickerInfoDpi = dpi;
    }
    if (!g_pickerDWriteFactory &&
        FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(
                g_pickerDWriteFactory.put())))) {
        return false;
    }
    if (!g_pickerInfoTitleFormat) {
        if (FAILED(g_pickerDWriteFactory->CreateTextFormat(
                L"Segoe UI Variable Text", nullptr,
                DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 11.5f * dpi / 96.0f, L"",
                g_pickerInfoTitleFormat.put()))) {
            return false;
        }
        g_pickerInfoTitleFormat->SetWordWrapping(
            DWRITE_WORD_WRAPPING_NO_WRAP);
        winrt::com_ptr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(g_pickerDWriteFactory->CreateEllipsisTrimmingSign(
                g_pickerInfoTitleFormat.get(), ellipsis.put()))) {
            const DWRITE_TRIMMING trimming{
                DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            g_pickerInfoTitleFormat->SetTrimming(&trimming,
                                                    ellipsis.get());
        }
    }
    if (!g_pickerInfoResolutionFormat) {
        if (FAILED(g_pickerDWriteFactory->CreateTextFormat(
                L"Consolas", nullptr, DWRITE_FONT_WEIGHT_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                13.0f * dpi / 96.0f, L"",
                g_pickerInfoResolutionFormat.put()))) {
            return false;
        }
        g_pickerInfoResolutionFormat->SetWordWrapping(
            DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    if (!g_pickerInfoDetailFormat) {
        if (FAILED(g_pickerDWriteFactory->CreateTextFormat(
                L"Consolas", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                10.5f * dpi / 96.0f, L"",
                g_pickerInfoDetailFormat.put()))) {
            return false;
        }
        g_pickerInfoDetailFormat->SetWordWrapping(
            DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    return true;
}

void DrawCarouselInfoBoxD2D(
    ID2D1DCRenderTarget* target, ID2D1SolidColorBrush* brush,
    const RECT& cardRect, PCWSTR imagePath,
    const CachedThumbnailPage::ImageMetadata* metadata,
    float expansion = 1.0f) {
    if (!target || !brush || !imagePath || !*imagePath || (!metadata && expansion >= 1.0f)) {
        return;
    }
    UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!dpi) dpi = 96;
    if (!EnsurePickerInfoFormats(dpi)) {
        return;
    }
    const float scale = std::max(1.0f, dpi / 96.0f);
    const float cardWidth = (float)(cardRect.right - cardRect.left);
    const float cardHeight = (float)(cardRect.bottom - cardRect.top);
    if (cardWidth <= 0 || cardHeight <= 0) {
        return;
    }

    std::wstring filename = PathFindFileNameW(imagePath);
    const WCHAR* extensionStart = PathFindExtensionW(filename.c_str());
    std::wstring extension = extensionStart && *extensionStart == L'.'
                                 ? extensionStart + 1
                                 : L"";
    if (extensionStart && *extensionStart == L'.') {
        filename.resize((size_t)(extensionStart - filename.c_str()));
    }
    if (!extension.empty()) {
        CharUpperBuffW(extension.data(), (DWORD)extension.size());
    }
    const std::wstring resolution = metadata && metadata->width && metadata->height
        ? std::to_wstring(metadata->width) + L" × " +
              std::to_wstring(metadata->height)
        : L"Resolution unavailable";
    const std::wstring fileSize = metadata && metadata->fileSize
        ? FormatImageFileSize(metadata->fileSize)
        : L"File size unavailable";

    const float margin = std::round(12.0f * scale);
    const float paddingX = std::round(9.0f * scale);
    const float paddingY = std::round(6.0f * scale);
    const float rowGap = std::round(2.0f * scale);
    const float badgeGap = std::round(6.0f * scale);
    const float badgePadX = std::round(6.0f * scale);
    const float badgePadY = std::round(2.0f * scale);
    const float maxPanelWidth = std::max(
        1.0f, std::min(cardWidth - margin * 2,
                       std::round(260.0f * scale)));
    const float maxInnerWidth =
        std::max(10.0f, maxPanelWidth - paddingX * 2);
    auto makeLayout = [&](const std::wstring& text,
                          IDWriteTextFormat* format, float width,
                          winrt::com_ptr<IDWriteTextLayout>& layout,
                          DWRITE_TEXT_METRICS& metrics) {
        if (FAILED(g_pickerDWriteFactory->CreateTextLayout(
                text.c_str(), (UINT32)text.size(), format,
                std::max(10.0f, width), 100.0f, layout.put()))) {
            return false;
        }
        return SUCCEEDED(layout->GetMetrics(&metrics));
    };

    winrt::com_ptr<IDWriteTextLayout> fullTitle, resolutionLayout,
        sizeLayout, badgeLayout;
    DWRITE_TEXT_METRICS titleMetrics{}, resolutionMetrics{}, sizeMetrics{},
        badgeMetrics{};
    if (!makeLayout(filename, g_pickerInfoTitleFormat.get(), 2000.0f,
                    fullTitle, titleMetrics) ||
        !makeLayout(resolution, g_pickerInfoResolutionFormat.get(),
                    maxInnerWidth, resolutionLayout, resolutionMetrics) ||
        !makeLayout(fileSize, g_pickerInfoDetailFormat.get(),
                    maxInnerWidth, sizeLayout, sizeMetrics)) {
        return;
    }
    const bool hasBadge = !extension.empty() &&
        makeLayout(extension, g_pickerInfoDetailFormat.get(), 100.0f,
                   badgeLayout, badgeMetrics);
    const float badgeWidth = hasBadge
        ? badgeMetrics.widthIncludingTrailingWhitespace + badgePadX * 2
        : 0.0f;
    const float badgeHeight = hasBadge
        ? badgeMetrics.height + badgePadY * 2
        : 0.0f;
    const float titleWidth = std::min(
        titleMetrics.widthIncludingTrailingWhitespace,
        std::max(10.0f, maxInnerWidth -
                            (hasBadge ? badgeWidth + badgeGap : 0.0f)));
    const float contentWidth = std::max(
        {std::min(132.0f * scale, maxInnerWidth),
         resolutionMetrics.widthIncludingTrailingWhitespace,
         sizeMetrics.widthIncludingTrailingWhitespace,
         titleWidth + (hasBadge ? badgeWidth + badgeGap : 0.0f)});
    const float titleHeight = std::max(14.0f * scale, titleMetrics.height);
    const float resolutionHeight =
        std::max(15.0f * scale, resolutionMetrics.height);
    const float sizeHeight = std::max(12.0f * scale, sizeMetrics.height);
    const float fullWidth = std::min(
        maxPanelWidth, contentWidth + paddingX * 2);
    const float fullHeight = paddingY * 2 + titleHeight + resolutionHeight +
                              sizeHeight + rowGap * 2;
    const float titleHeightWithPadding = titleHeight + paddingY * 2;
    if (cardHeight < titleHeightWithPadding + margin) return;
    expansion = std::min(expansion, std::clamp(
        (cardHeight - margin - titleHeightWithPadding) /
            (fullHeight - titleHeightWithPadding), 0.0f, 1.0f));
    const float titleOnlyWidth = std::min(
        maxPanelWidth, titleMetrics.widthIncludingTrailingWhitespace +
                           paddingX * 2);
    const float panelWidth = titleOnlyWidth + (fullWidth - titleOnlyWidth) * expansion;
    const float panelHeight = titleHeightWithPadding +
        (fullHeight - titleHeightWithPadding) * expansion;
    const float left = (float)cardRect.left + margin;
    const float bottom = (float)cardRect.bottom - margin;
    const D2D1_ROUNDED_RECT panelRect{
        {left, bottom - panelHeight, left + panelWidth, bottom},
        std::round((float)kPickerSurfaceCornerRadius * scale),
        std::round((float)kPickerSurfaceCornerRadius * scale)};
    const float br = GetRValue(g_background) / 255.0f;
    const float bg = GetGValue(g_background) / 255.0f;
    const float bb = GetBValue(g_background) / 255.0f;
    brush->SetColor(D2D1::ColorF(br, bg, bb, 232.0f / 255.0f));
    target->FillRoundedRectangle(panelRect, brush);
    brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f));
    target->DrawRoundedRectangle(panelRect, brush, std::max(1.0f, scale));

    const float textLeft = left + paddingX;
    const float textRight = left + panelWidth - paddingX;
    const float titleTop = bottom - panelHeight + paddingY;
    winrt::com_ptr<IDWriteTextLayout> titleLayout;
    DWRITE_TEXT_METRICS finalTitleMetrics{};
    if (!makeLayout(filename, g_pickerInfoTitleFormat.get(),
                    std::max(10.0f, textRight - textLeft -
                        (hasBadge ? (badgeWidth + badgeGap) * expansion : 0.0f)),
                    titleLayout, finalTitleMetrics)) {
        return;
    }
    brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f));
    target->DrawTextLayout(D2D1::Point2F(textLeft, titleTop),
                           titleLayout.get(), brush);
    if (hasBadge && expansion > 0.0f) {
        float red = 0.70f, green = 0.70f, blue = 0.75f;
        if (extension == L"PNG") {
            red = 0.96f, green = 0.42f, blue = 0.46f;
        } else if (extension == L"JPG" || extension == L"JPEG" ||
                   extension == L"JFIF") {
            red = 0.40f, green = 0.70f, blue = 0.98f;
        } else if (extension == L"WEBP") {
            red = 0.45f, green = 0.88f, blue = 0.58f;
        }
        const float badgeX = textRight - badgeWidth;
        const float badgeY = titleTop + (titleHeight - badgeHeight) / 2.0f;
        const float badgeRadius = std::round(4.0f * scale);
        brush->SetColor(D2D1::ColorF(red, green, blue, 0.18f * expansion));
        target->FillRoundedRectangle(
            {{badgeX, badgeY, badgeX + badgeWidth,
              badgeY + badgeHeight}, badgeRadius, badgeRadius}, brush);
        brush->SetColor(D2D1::ColorF(red, green, blue, expansion));
        target->DrawTextLayout(
            D2D1::Point2F(badgeX + badgePadX, badgeY + badgePadY),
            badgeLayout.get(), brush);
    }

    if (expansion <= 0.0f) return;
    target->PushAxisAlignedClip(panelRect.rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    const float resolutionTop = titleTop + titleHeight + rowGap;
    brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f * expansion));
    target->DrawTextLayout(D2D1::Point2F(textLeft, resolutionTop),
                           resolutionLayout.get(), brush);
    const float sizeTop = resolutionTop + resolutionHeight + rowGap;
    brush->SetColor(D2D1::ColorF(0.68f, 0.68f, 0.72f, 0.90f * expansion));
    target->DrawTextLayout(D2D1::Point2F(textLeft, sizeTop),
                           sizeLayout.get(), brush);
    target->PopAxisAlignedClip();
}

ID2D1Bitmap* CachedPickerD2DBitmap(size_t page, size_t slot) {
    for (CachedThumbnailPage& cached : g_thumbnailCache) {
        if (cached.page != page || slot >= cached.bitmaps.size() ||
            !cached.bitmaps[slot]) {
            continue;
        }
        if (cached.d2dBitmaps.size() < cached.bitmaps.size()) {
            cached.d2dBitmaps.resize(cached.bitmaps.size());
        }
        if (!cached.d2dBitmaps[slot] && g_pickerD2DTarget) {
            if (!g_carouselWicFactory) {
                const HRESULT comResult =
                    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
                if (FAILED(comResult) && comResult != RPC_E_CHANGED_MODE) {
                    return nullptr;
                }
                g_carouselComInitialized = SUCCEEDED(comResult);
                const HRESULT factoryResult = CoCreateInstance(
                    CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                    IID_PPV_ARGS(g_carouselWicFactory.put()));
                if (FAILED(factoryResult)) {
                    if (g_carouselComInitialized) {
                        CoUninitialize();
                        g_carouselComInitialized = false;
                    }
                    return nullptr;
                }
            }

            winrt::com_ptr<IWICBitmap> source;
            winrt::com_ptr<IWICFormatConverter> converter;
            const HRESULT bitmapResult =
                g_carouselWicFactory->CreateBitmapFromHBITMAP(
                    cached.bitmaps[slot], nullptr, WICBitmapUseAlpha,
                    source.put());
            const HRESULT converterResult = SUCCEEDED(bitmapResult)
                ? g_carouselWicFactory->CreateFormatConverter(converter.put())
                : bitmapResult;
            const HRESULT initializeResult = SUCCEEDED(converterResult)
                ? converter->Initialize(
                      source.get(), GUID_WICPixelFormat32bppPBGRA,
                      WICBitmapDitherTypeNone, nullptr, 0,
                      WICBitmapPaletteTypeMedianCut)
                : converterResult;
            if (SUCCEEDED(initializeResult)) {
                g_pickerD2DTarget->CreateBitmapFromWicBitmap(
                    converter.get(), nullptr, cached.d2dBitmaps[slot].put());
            }
        }
        return cached.d2dBitmaps[slot].get();
    }
    return nullptr;
}

float CarouselThumbnailOpacity(size_t page, size_t slot) {
    for (CachedThumbnailPage& cached : g_thumbnailCache) {
        if (cached.page != page || slot >= cached.bitmaps.size() ||
            !cached.bitmaps[slot]) {
            continue;
        }
        if (cached.carouselFadeStartedAt.size() < cached.bitmaps.size()) {
            cached.carouselFadeStartedAt.resize(cached.bitmaps.size());
        }

        ULONGLONG& startedAt = cached.carouselFadeStartedAt[slot];
        const ULONGLONG now = std::max<ULONGLONG>(1, GetTickCount64());
        if (!startedAt) {
            startedAt = now;
        }

        const double progress = std::clamp(
            (double)(now - startedAt) / kCarouselThumbnailFadeDurationMs,
            0.0, 1.0);
        if (progress < 1.0) {
            g_carouselThumbnailFadeDeadline = std::max(
                g_carouselThumbnailFadeDeadline,
                startedAt + kCarouselThumbnailFadeDurationMs);
            if (g_pickerWindow && !g_carouselThumbnailFadeTimerActive) {
                g_carouselThumbnailFadeTimerActive =
                    SetTimer(g_pickerWindow, kCarouselThumbnailFadeTimer,
                             16, nullptr) != 0;
                if (!g_carouselThumbnailFadeTimerActive) {
                    startedAt = now - kCarouselThumbnailFadeDurationMs;
                    return 1.0f;
                }
            }
        }
        const double eased = 1.0 - std::pow(1.0 - progress, 3.0);
        return (float)eased;
    }
    return 1.0f;
}

bool CreateCarouselD2DRoundedPath(
    const CarouselCardGeometry& geometry,
    winrt::com_ptr<ID2D1PathGeometry>& path) {
    if (!g_pickerD2DFactory ||
        FAILED(g_pickerD2DFactory->CreatePathGeometry(path.put()))) {
        return false;
    }
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(path->Open(sink.put()))) {
        return false;
    }

    D2D1_POINT_2F before[4];
    D2D1_POINT_2F after[4];
    D2D1_POINT_2F controlBefore[4];
    D2D1_POINT_2F controlAfter[4];
    constexpr double kappa = 0.5522847498307936;
    for (int i = 0; i < 4; ++i) {
        const Gdiplus::PointF& corner = geometry.points[i];
        const Gdiplus::PointF& previous = geometry.points[(i + 3) % 4];
        const Gdiplus::PointF& next = geometry.points[(i + 1) % 4];
        const double previousX = previous.X - corner.X;
        const double previousY = previous.Y - corner.Y;
        const double nextX = next.X - corner.X;
        const double nextY = next.Y - corner.Y;
        const double previousLength = std::hypot(previousX, previousY);
        const double nextLength = std::hypot(nextX, nextY);
        if (previousLength <= 0.0 || nextLength <= 0.0) {
            return false;
        }
        const double cut = std::min<double>(
            geometry.cornerRadius,
            std::min(previousLength, nextLength) * 0.30);
        const double previousUnitX = previousX / previousLength;
        const double previousUnitY = previousY / previousLength;
        const double nextUnitX = nextX / nextLength;
        const double nextUnitY = nextY / nextLength;
        before[i] = D2D1::Point2F(
            (float)(corner.X + previousUnitX * cut),
            (float)(corner.Y + previousUnitY * cut));
        after[i] = D2D1::Point2F(
            (float)(corner.X + nextUnitX * cut),
            (float)(corner.Y + nextUnitY * cut));
        controlBefore[i] = D2D1::Point2F(
            (float)(before[i].x - previousUnitX * cut * kappa),
            (float)(before[i].y - previousUnitY * cut * kappa));
        controlAfter[i] = D2D1::Point2F(
            (float)(after[i].x - nextUnitX * cut * kappa),
            (float)(after[i].y - nextUnitY * cut * kappa));
    }

    sink->BeginFigure(after[3], D2D1_FIGURE_BEGIN_FILLED);
    for (int i = 0; i < 4; ++i) {
        sink->AddLine(before[i]);
        sink->AddBezier({controlBefore[i], controlAfter[i], after[i]});
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close());
}

bool CreateCarouselCardContour(
    const std::vector<winrt::com_ptr<ID2D1Geometry>>& cards,
    winrt::com_ptr<ID2D1PathGeometry>& path) {
    if (cards.empty() || !g_pickerD2DFactory) {
        return false;
    }

    constexpr FLOAT kFlatteningTolerance = 0.25f;
    winrt::com_ptr<ID2D1Geometry> combined;
    for (const auto& card : cards) {
        if (!card) continue;
        if (!combined) {
            combined = card;
            continue;
        }
        winrt::com_ptr<ID2D1PathGeometry> merged;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        if (FAILED(g_pickerD2DFactory->CreatePathGeometry(merged.put())) ||
            FAILED(merged->Open(sink.put()))) {
            return false;
        }
        const HRESULT result = combined->CombineWithGeometry(
            card.get(), D2D1_COMBINE_MODE_UNION, nullptr,
            kFlatteningTolerance, sink.get());
        if (FAILED(result) || FAILED(sink->Close())) return false;
        combined = merged.as<ID2D1Geometry>();
    }
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (!combined ||
        FAILED(g_pickerD2DFactory->CreatePathGeometry(path.put())) ||
        FAILED(path->Open(sink.put()))) {
        return false;
    }
    // Stroke only the filled geometry's boundary. Widened card paths can
    // introduce extra edges in overlaps and along angled corners.
    const HRESULT result = combined->Outline(nullptr, kFlatteningTolerance,
                                             sink.get());
    if (FAILED(result) || FAILED(sink->Close())) return false;
    return true;
}

bool DrawCarouselViewD2DContent(const DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC) {
        return false;
    }
    const int canvasWidth = item->rcItem.right - item->rcItem.left;
    const int canvasHeight = item->rcItem.bottom - item->rcItem.top;
    if (!g_carouselView || !EnsurePickerD2DTarget(canvasWidth,
                                                     canvasHeight, L"carousel-canvas")) {
        return false;
    }

    // A DCRenderTarget uses the bound rectangle's upper-left as its drawing
    // origin. Keep the carousel geometry local to that bound rectangle; this
    // also keeps the buffered and direct-render paths in the same coordinate
    // space when the owner-draw item starts away from (0, 0).
    const RECT drawArea{0, 0,
        item->rcItem.right - item->rcItem.left,
        item->rcItem.bottom - item->rcItem.top};
    if (drawArea.right <= 0 || drawArea.bottom <= 0) {
        return false;
    }
    const RECT layoutArea = IsRectEmpty(&g_carouselLayoutRect)
        ? drawArea : g_carouselLayoutRect;
    RECT morphFromArea = layoutArea;
    RECT morphTargetArea = layoutArea;
    if (g_carouselMorphCanvasRectsValid &&
        g_carouselGeometryAnimationActive) {
        morphFromArea = g_carouselMorphCanvasFromRect;
        morphTargetArea = g_carouselMorphCanvasTargetRect;
    }

    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    target->BeginDraw();
    target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
    const bool canvasOpacityLayer = g_pickerCanvasOpacity < 0.999f;
    if (canvasOpacityLayer) {
        const D2D1_LAYER_PARAMETERS parameters = D2D1::LayerParameters(
            D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
            D2D1::IdentityMatrix(), g_pickerCanvasOpacity);
        target->PushLayer(&parameters, g_pickerD2DTransitionLayer.get());
    }
    target->SetTransform(D2D1::Matrix3x2F::Identity());

    const auto setColor = [](D2D1::ColorF color) {
        g_pickerD2DBrush->SetColor(color);
    };
    const D2D1::Matrix3x2F identity = D2D1::Matrix3x2F::Identity();
    const size_t count = g_visibleImageIndices.size();

    // Once browsing has settled, the selected image owns the center stage.
    // Rebase an idle scroll position if another selection path changed the
    // selected image without passing through the carousel animation helper.
    if (!g_carouselAnimationActive && g_selectedImage >= 0) {
        const auto selected = std::find(g_visibleImageIndices.begin(),
                                        g_visibleImageIndices.end(),
                                        (size_t)g_selectedImage);
        if (selected != g_visibleImageIndices.end()) {
            double selectedPosition = (double)std::distance(
                g_visibleImageIndices.begin(), selected);
            double difference = selectedPosition - g_carouselTargetPosition;
            while (difference > (double)count / 2.0) {
                difference -= (double)count;
            }
            while (difference < -(double)count / 2.0) {
                difference += (double)count;
            }
            if (std::abs(difference) > 0.001) {
                g_carouselTargetPosition += difference;
                g_carouselVisualPosition = g_carouselTargetPosition;
            }
        }
    }

    const double visiblePosition = g_carouselVisualPosition;
    const CarouselStyle style = g_carouselStyle;
    const bool styleMorphing = g_carouselStyleMorphActive;
    const float styleMorphAmount = CarouselStyleMorphProgress();
    const CarouselStyle fromStyle = g_carouselStyleMorphFrom;
    std::array<std::pair<double, size_t>, 14> drawOrder{};
    const double deltaLimit = styleMorphing
        ? std::max(CarouselDeltaLimit(style), CarouselDeltaLimit(fromStyle))
        : CarouselDeltaLimit(style);
    size_t drawOrderCount = 0;
    for (size_t position = 0; position < count; ++position) {
        double delta = (double)position - visiblePosition;
        while (delta > (double)count / 2.0) delta -= (double)count;
        while (delta < -(double)count / 2.0) delta += (double)count;
        if (std::abs(delta) <= deltaLimit &&
            drawOrderCount < drawOrder.size()) {
            drawOrder[drawOrderCount++] =
                {delta, g_visibleImageIndices[position]};
        }
    }
    std::stable_sort(drawOrder.begin(), drawOrder.begin() + drawOrderCount,
                     [](const auto& left, const auto& right) {
                         return std::abs(left.first) >
                                std::abs(right.first);
                     });

    // Keep the card closest to the center stage as the frontmost layer. At a
    // settled position this is the selected image; during movement it is the
    // card currently arriving at center. Preserve the far-to-near order of
    // every other card while moving this one to the final draw position.
    if (drawOrderCount > 1) {
        size_t centerCard = 0;
        for (size_t index = 1; index < drawOrderCount; ++index) {
            if (std::abs(drawOrder[index].first) <
                std::abs(drawOrder[centerCard].first)) {
                centerCard = index;
            }
        }
        if (centerCard + 1 < drawOrderCount) {
            std::rotate(drawOrder.begin() + centerCard,
                        drawOrder.begin() + centerCard + 1,
                        drawOrder.begin() + drawOrderCount);
        }
    }

    std::vector<winrt::com_ptr<ID2D1Geometry>> visibleCardGeometries;
    visibleCardGeometries.reserve(drawOrderCount);
    const bool coverFlow = style == CarouselStyle::CoverFlow ||
        (styleMorphing && fromStyle == CarouselStyle::CoverFlow);
    RECT activeCardRect{};
    size_t activeImageIndex = SIZE_MAX;

    for (size_t drawIndex = 0; drawIndex < drawOrderCount; ++drawIndex) {
        const double delta = drawOrder[drawIndex].first;
        const size_t imageIndex = drawOrder[drawIndex].second;
        const bool selected = (int)imageIndex == g_selectedImage;
        const float entranceProgress = PickerSubviewEntranceProgress(
            0, g_pickerSubviewEntranceDurationMs);
        const double geometryDelta = selected
            ? delta : delta * entranceProgress;
        const CarouselCardGeometry targetGeometry =
            GetCarouselCardGeometry(morphTargetArea, geometryDelta, style);
        CarouselCardGeometry geometry = styleMorphing
            ? InterpolateCarouselGeometry(
                  GetCarouselCardGeometry(morphFromArea, geometryDelta,
                                          fromStyle),
                  targetGeometry, styleMorphAmount)
            : targetGeometry;
        if (!selected) {
            geometry.opacity *= entranceProgress;
        }
        if (!HasUsefulCarouselVisibility(drawArea, geometry, style)) {
            continue;
        }

        const D2D1_RECT_F cardRect = {
            (float)(geometry.centerX - geometry.halfWidth),
            (float)(geometry.centerY - geometry.halfHeight),
            (float)(geometry.centerX + geometry.halfWidth),
            (float)(geometry.centerY + geometry.halfHeight)};
        const D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(
            cardRect, geometry.cornerRadius, geometry.cornerRadius);
        const D2D1::Matrix3x2F straight = D2D1::Matrix3x2F::Rotation(
            geometry.angle,
            D2D1::Point2F((float)geometry.centerX,
                          (float)geometry.centerY));
        const D2D1::Matrix3x2F lean(
            1.0f, 0.0f, (float)-geometry.skew, 1.0f,
            (float)(geometry.skew * geometry.centerY), 0.0f);
        const D2D1_MATRIX_3X2_F turn = lean * straight;
        const bool perspective = coverFlow && std::abs(geometry.yaw) > 0.002f;

        winrt::com_ptr<ID2D1Geometry> clip;
        if (perspective) {
            winrt::com_ptr<ID2D1PathGeometry> path;
            if (!CreateCarouselD2DRoundedPath(geometry, path)) {
                continue;
            }
            clip = path.as<ID2D1Geometry>();
        } else {
            winrt::com_ptr<ID2D1RoundedRectangleGeometry> baseGeometry;
            winrt::com_ptr<ID2D1TransformedGeometry> transformed;
            if (FAILED(g_pickerD2DFactory->CreateRoundedRectangleGeometry(
                    rounded, baseGeometry.put())) ||
                FAILED(g_pickerD2DFactory->CreateTransformedGeometry(
                    baseGeometry.get(), &turn, transformed.put()))) {
                continue;
            }
            clip = transformed.as<ID2D1Geometry>();
        }

        const size_t page = PageForImageIndex(imageIndex);
        const size_t slot = SlotForImageIndex(imageIndex);
        ID2D1Bitmap* bitmap = CachedPickerD2DBitmap(page, slot);
        const bool hovered = !g_quickEditActive &&
                             (int)imageIndex == g_hoveredCarouselImage;
        if (selected && std::abs(delta) < 0.05 && bitmap) {
            activeCardRect = {
                (LONG)std::floor(cardRect.left),
                (LONG)std::floor(cardRect.top),
                (LONG)std::ceil(cardRect.right),
                (LONG)std::ceil(cardRect.bottom)};
            activeImageIndex = imageIndex;
        }
        const float bitmapOpacity = bitmap
            ? CarouselThumbnailOpacity(page, slot)
            : 1.0f;
        // A cache miss is a loading state, not a wallpaper card. Keep the
        // selected item visible as a themed placeholder, but do not paint a
        // stack of empty card faces (or their shadows) for neighboring items.
        if (!bitmap && !selected) {
            continue;
        }
        if (g_quickEditActive || geometry.opacity > 0.05f) {
            visibleCardGeometries.push_back(clip.as<ID2D1Geometry>());
        }

        const float opacity = std::clamp(geometry.opacity, 0.0f, 1.0f);
        const D2D1_LAYER_PARAMETERS layerParameters = D2D1::LayerParameters(
            D2D1::InfiniteRect(), clip.get(),
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
            D2D1::IdentityMatrix(), opacity);
        target->PushLayer(&layerParameters, g_pickerD2DLayer.get());

        target->SetTransform(turn);
        // The charcoal card face is intentional backing for transparent
        // thumbnails. It stays inside the rounded card clip.
        setColor(D2D1::ColorF(0.10f, 0.11f, 0.14f, 1.0f));
        target->FillRectangle(cardRect, g_pickerD2DBrush.get());

        if (bitmap) {
            const D2D1_SIZE_F bitmapSize = bitmap->GetSize();
            const D2D1_RECT_F source = GetCenteredImageCrop(
                geometry.imageBounds.Width, geometry.imageBounds.Height,
                (UINT)bitmapSize.width, (UINT)bitmapSize.height);

            if (perspective) {
                target->SetTransform(identity);
                const double sineYaw = std::sin(geometry.yaw);
                const double cosineYaw = std::cos(geometry.yaw);
                const int sliceCount = std::clamp(
                    (int)std::ceil(geometry.halfWidth * 2.0 *
                                   std::abs(cosineYaw) / 4.5),
                    4, 160);
                const double fullWidth = geometry.halfWidth * 2.0;
                for (int slice = 0; slice < sliceCount; ++slice) {
                    const double u0 = (double)slice / sliceCount;
                    const double u1 = (double)(slice + 1) / sliceCount;
                    const double localX0 = -geometry.halfWidth +
                                           u0 * fullWidth;
                    const double localX1 = -geometry.halfWidth +
                                           u1 * fullWidth;
                    const auto place = [&](double localX, double localY) {
                        const double denominator = geometry.cameraDistance +
                                                   localX * sineYaw;
                        const double factor = geometry.cameraDistance /
                            (std::abs(denominator) < 0.001
                                 ? 0.001 : denominator);
                        const double screenX = geometry.centerX +
                            localX * cosineYaw * factor;
                        const double screenY = geometry.cameraHorizon +
                            ((geometry.centerY - geometry.cameraHorizon) +
                             localY) * factor;
                        const double relativeY = screenY - geometry.centerY;
                        const double shearedX = screenX -
                            geometry.skew * relativeY;
                        const double dx = shearedX - geometry.centerX;
                        const double dy = relativeY;
                        return D2D1::Point2F(
                            (float)(geometry.centerX +
                                dx * std::cos(geometry.angle * 0.01745329252) -
                                dy * std::sin(geometry.angle * 0.01745329252)),
                            (float)(geometry.centerY +
                                dx * std::sin(geometry.angle * 0.01745329252) +
                                dy * std::cos(geometry.angle * 0.01745329252)));
                    };
                    const D2D1_POINT_2F p00 =
                        place(localX0, -geometry.halfHeight);
                    const D2D1_POINT_2F p10 =
                        place(localX1, -geometry.halfHeight);
                    const D2D1_POINT_2F p01 =
                        place(localX0, geometry.halfHeight);
                    const float screenSliceWidth = std::max(
                        1.0f, (float)(p10.x - p00.x));
                    const double overlap =
                        slice + 1 < sliceCount ? 1.25 : 0.0;
                    const double localOverlap = overlap *
                        (localX1 - localX0) / screenSliceWidth;
                    const D2D1_POINT_2F p10Extended =
                        place(localX1 + localOverlap,
                              -geometry.halfHeight);
                    const double sourceU1 = std::min(
                        1.0, u1 + (u1 - u0) * overlap /
                            screenSliceWidth);

                    const double xScale =
                        (localX1 + localOverlap - localX0);
                    const double yScale = geometry.halfHeight * 2.0;
                    if (xScale <= 0.0 || yScale <= 0.0) {
                        continue;
                    }
                    const float m11 = (float)((p10Extended.x - p00.x) /
                                              xScale);
                    const float m12 = (float)((p10Extended.y - p00.y) /
                                              xScale);
                    const float m21 = (float)((p01.x - p00.x) / yScale);
                    const float m22 = (float)((p01.y - p00.y) / yScale);
                    const D2D1::Matrix3x2F sliceTransform(
                        m11, m12, m21, m22,
                        p00.x - m11 * (float)localX0 +
                            m21 * (float)geometry.halfHeight,
                        p00.y - m12 * (float)localX0 +
                            m22 * (float)geometry.halfHeight);
                    target->SetTransform(sliceTransform);
                    const D2D1_RECT_F sourceSlice = {
                        source.left + (float)(u0 *
                                              (source.right - source.left)),
                        source.top,
                        source.left + (float)(sourceU1 *
                                              (source.right - source.left)),
                        source.bottom};
                    const D2D1_RECT_F destinationSlice = {
                        (float)localX0, (float)-geometry.halfHeight,
                        (float)(localX1 + localOverlap),
                        (float)geometry.halfHeight};
                    target->DrawBitmap(bitmap, destinationSlice, bitmapOpacity,
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                        sourceSlice);
                }
            } else {
                target->SetTransform(straight);
                const D2D1_RECT_F destination = {
                    (float)geometry.imageBounds.X,
                    (float)geometry.imageBounds.Y,
                    (float)(geometry.imageBounds.X +
                            geometry.imageBounds.Width),
                    (float)(geometry.imageBounds.Y +
                            geometry.imageBounds.Height)};
                target->DrawBitmap(bitmap, destination, bitmapOpacity,
                    D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, source);
            }
        } else {
            // A missing selected thumbnail uses a small centered loading
            // marker over its themed placeholder face.
            target->SetTransform(identity);
            const float dotRadius = std::max(
                2.0f, (float)(4.0 * geometry.scale));
            const float dotGap = dotRadius * 2.8f;
            setColor(D2D1::ColorF(
                GetRValue(g_muted) / 255.0f,
                GetGValue(g_muted) / 255.0f,
                GetBValue(g_muted) / 255.0f, 0.8f));
            for (int dot = -1; dot <= 1; ++dot) {
                const D2D1_POINT_2F center = D2D1::Point2F(
                    (float)(geometry.centerX + dot * dotGap),
                    (float)geometry.centerY);
                target->FillEllipse(
                    D2D1::Ellipse(center, dotRadius, dotRadius),
                    g_pickerD2DBrush.get());
            }
        }

        target->SetTransform(identity);
        // Card depth comes from the pose. Avoid a second whole-shape shade,
        // which creates a dark plate through image transparency and looks
        // like a duplicate border.
        target->PopLayer();
        target->SetTransform(identity);

        if (!g_quickEditActive && (selected || hovered)) {
            setColor(D2D1::ColorF(
                GetRValue(g_accent) / 255.0f,
                GetGValue(g_accent) / 255.0f,
                GetBValue(g_accent) / 255.0f, 1.0f));
            target->DrawGeometry(clip.get(), g_pickerD2DBrush.get(), 3.0f);
        }
    }

    winrt::com_ptr<ID2D1PathGeometry> cardContour;
    if (CreateCarouselCardContour(visibleCardGeometries, cardContour)) {
        if (g_quickEditActive) {
            g_pickerD2DBrush->SetColor(QuickEditD2DColor(g_accent));
            target->DrawGeometry(cardContour.get(), g_pickerD2DBrush.get(), 6.0f);
        } else {
            winrt::com_ptr<ID2D1RectangleGeometry> canvas;
            winrt::com_ptr<ID2D1PathGeometry> outside;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            const auto bounds = D2D1::RectF(
                static_cast<float>(drawArea.left), static_cast<float>(drawArea.top),
                static_cast<float>(drawArea.right), static_cast<float>(drawArea.bottom));
            if (SUCCEEDED(g_pickerD2DFactory->CreateRectangleGeometry(bounds, canvas.put())) &&
                SUCCEEDED(g_pickerD2DFactory->CreatePathGeometry(outside.put())) &&
                SUCCEEDED(outside->Open(sink.put()))) {
                const HRESULT mask = canvas->CombineWithGeometry(
                    cardContour.get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, 0.25f,
                    sink.get());
                const HRESULT closed = sink->Close();
                if (SUCCEEDED(mask) && SUCCEEDED(closed)) {
                    // Paint only outside the combined cards, with no offset.
                    const auto layer = D2D1::LayerParameters(D2D1::InfiniteRect(),
                                                            outside.get());
                    target->PushLayer(&layer, g_pickerD2DLayer.get());
                    for (int band = 12; band >= 1; --band) {
                        const float alpha = 0.002f + (12 - band) * 0.003f;
                        g_pickerD2DBrush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, alpha));
                        target->DrawGeometry(cardContour.get(), g_pickerD2DBrush.get(),
                                             static_cast<float>(band * 2));
                    }
                    target->PopLayer();
                }
            }
        }
    }

    if (activeImageIndex < g_images.size()) {
        const size_t page = PageForImageIndex(activeImageIndex);
        const size_t slot = SlotForImageIndex(activeImageIndex);
        DrawCarouselInfoBoxD2D(
            target, g_pickerD2DBrush.get(), activeCardRect,
            g_images[activeImageIndex].c_str(),
            CachedImageMetadata(page, slot));
    }

    if (canvasOpacityLayer) {
        target->PopLayer();
    }
    const HRESULT drawResult = target->EndDraw();
    if (FAILED(drawResult)) {
        for (CachedThumbnailPage& page : g_thumbnailCache) {
            page.d2dBitmaps.clear();
        }
        g_pickerD2DLayer = nullptr;
        g_pickerD2DTransitionLayer = nullptr;
        g_pickerD2DEntranceLayer = nullptr;
        g_pickerD2DBrush = nullptr;
        g_pickerD2DTarget = nullptr;
        return false;
    }
    RECT windowRect{};
    if (!GetWindowRect(g_carouselView, &windowRect)) {
        return false;
    }
    POINT destination{windowRect.left, windowRect.top};
    SIZE size{canvasWidth, canvasHeight};
    return PublishPickerCanvasSurface(destination, size) != FALSE;
}

bool CreateHoneycombD2DPath(
    const RECT& rect, winrt::com_ptr<ID2D1PathGeometry>& geometry) {
    if (rect.right <= rect.left || rect.bottom <= rect.top ||
        FAILED(g_pickerD2DFactory->CreatePathGeometry(geometry.put()))) {
        return false;
    }
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(geometry->Open(sink.put()))) {
        return false;
    }
    const float left = (float)rect.left;
    const float top = (float)rect.top;
    const float width = (float)(rect.right - rect.left);
    const float height = (float)(rect.bottom - rect.top);
    const D2D1_POINT_2F points[] = {
        {left + width * 0.25f, top},
        {left + width * 0.75f, top},
        {left + width, top + height * 0.5f},
        {left + width * 0.75f, top + height},
        {left + width * 0.25f, top + height},
        {left, top + height * 0.5f}};
    sink->BeginFigure(points[0], D2D1_FIGURE_BEGIN_FILLED);
    for (size_t point = 1; point < 6; ++point) {
        sink->AddLine(points[point]);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close());
}

void DrawFullscreenGridCardShadow(ID2D1RenderTarget* target,
                                  ID2D1SolidColorBrush* brush,
                                  ID2D1Geometry* card, int canvasWidth,
                                  int canvasHeight, float opacity) {
    D2D1_RECT_F cardBounds{};
    if (FAILED(card->GetBounds(nullptr, &cardBounds))) return;
    // Fade the shadow out before the canvas clipping boundary when a card
    // scrolls or animates near the edge.
    constexpr float preferredSpread = 8.0f;
    const float spread = std::min({preferredSpread, cardBounds.left, cardBounds.top,
        canvasWidth - cardBounds.right, canvasHeight - cardBounds.bottom});
    if (spread < 1.0f || opacity <= 0.0f) return;

    winrt::com_ptr<ID2D1RectangleGeometry> extent;
    winrt::com_ptr<ID2D1PathGeometry> outside;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    const auto bounds = D2D1::RectF(cardBounds.left - spread, cardBounds.top - spread,
        cardBounds.right + spread, cardBounds.bottom + spread);
    if (FAILED(g_pickerD2DFactory->CreateRectangleGeometry(bounds, extent.put())) ||
        FAILED(g_pickerD2DFactory->CreatePathGeometry(outside.put())) ||
        FAILED(outside->Open(sink.put()))) return;
    const HRESULT mask = extent->CombineWithGeometry(
        card, D2D1_COMBINE_MODE_EXCLUDE, nullptr, 0.25f, sink.get());
    const HRESULT closed = sink->Close();
    if (FAILED(mask) || FAILED(closed)) return;

    const auto layer = D2D1::LayerParameters(bounds, outside.get());
    target->PushLayer(&layer, g_pickerD2DLayer.get());
    constexpr int bands = 6;
    for (int band = bands; band >= 1; --band) {
        const float alpha = (0.004f + (bands - band) * 0.010f) *
                            opacity * spread / preferredSpread;
        brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, alpha));
        target->DrawGeometry(card, brush, (2.0f * spread * band) / bands);
    }
    target->PopLayer();
}

bool DrawHoneycombViewD2DContent(const DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC || !g_carouselView || !UsesHoneycombCanvas()) {
        return false;
    }
    const int canvasWidth = item->rcItem.right - item->rcItem.left;
    const int canvasHeight = item->rcItem.bottom - item->rcItem.top;
    const UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!EnsurePickerD2DTarget(canvasWidth, canvasHeight, L"honeycomb-canvas") ||
        !EnsurePickerInfoFormats(dpi)) {
        return false;
    }

    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    ID2D1SolidColorBrush* brush = g_pickerD2DBrush.get();
    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->Clear(D2D1::ColorF(0, 0, 0, 0));
    const bool canvasOpacityLayer = g_pickerCanvasOpacity < 0.999f;
    if (canvasOpacityLayer) {
        const D2D1_LAYER_PARAMETERS parameters = D2D1::LayerParameters(
            D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
            D2D1::IdentityMatrix(), g_pickerCanvasOpacity);
        target->PushLayer(&parameters, g_pickerD2DTransitionLayer.get());
    }

    const RECT canvasArea{0, 0, canvasWidth, canvasHeight};
    const HoneycombLayout layout = CalculateHoneycombLayout(canvasArea);
    const size_t step = std::max<size_t>(1, GridScrollStep());
    const size_t visibleSlots = std::min(
        g_pageSize, (size_t)layout.pageCapacity);
    const size_t slotLimit = std::min(kHoneycombSlotLimit, visibleSlots + step);
    const int scrollPixels = (int)std::lround(
        GridScrollFraction() * layout.pitchX);
    const int borderWidth = std::max(1, InterfaceBorderWidth(true));

    for (int pass = 0; pass < 2; ++pass) {
        for (size_t slot = 0; slot < slotLimit; ++slot) {
            const size_t imageIndex = GridImageIndexForSlot(slot);
            if (imageIndex >= g_images.size()) {
                continue;
            }
            const float focus = HoneycombFocusAmount(imageIndex);
            const bool emphasized = focus > 0.01f;
            if (emphasized != (pass == 1)) {
                continue;
            }

            RECT tile = HoneycombTileRect(layout, slot, imageIndex);
            tile.left -= scrollPixels;
            tile.right -= scrollPixels;
            const float centerX = (tile.left + tile.right) / 2.0f;
            const float centerY = (tile.top + tile.bottom) / 2.0f;
            const float centerDistance = std::hypot(
                centerX - canvasWidth / 2.0f,
                centerY - canvasHeight / 2.0f);
            const float maximumDistance = std::max(
                1.0f, std::hypot(canvasWidth / 2.0f,
                                 canvasHeight / 2.0f));
            const ULONGLONG entranceDelay = (ULONGLONG)(
                std::clamp(centerDistance / maximumDistance, 0.0f, 1.0f) *
                260.0f);
            const float entranceOpacity = PickerSubviewEntranceProgress(
                entranceDelay, 280);
            const float entranceScale = PickerSubviewEntrancePopScale(
                entranceDelay, 280);
            HoneycombEdgeEffect edge = HoneycombEdgeEffectAt(
                centerX, canvasWidth / 2.0f, canvasWidth / 2.0f,
                layout.pitchX);
            edge.alpha *= entranceOpacity;
            if (edge.alpha < 0.01f) {
                continue;
            }
            const float visualScale =
                edge.scale * (1.0f + kHoneycombPop * focus) * entranceScale;
            const int visualWidth = std::max(
                1, (int)std::lround((tile.right - tile.left) * visualScale));
            const int visualHeight = std::max(
                1, (int)std::lround((tile.bottom - tile.top) * visualScale));
            tile.left = (int)std::lround(centerX - visualWidth / 2.0f);
            tile.right = tile.left + visualWidth;
            tile.top = (int)std::lround(centerY - visualHeight / 2.0f);
            tile.bottom = tile.top + visualHeight;
            if (tile.right <= 0 || tile.left >= canvasWidth ||
                tile.bottom <= 0 || tile.top >= canvasHeight) {
                continue;
            }

            winrt::com_ptr<ID2D1PathGeometry> shape;
            if (!CreateHoneycombD2DPath(tile, shape)) {
                continue;
            }
            const D2D1_RECT_F destination{
                (float)tile.left, (float)tile.top,
                (float)tile.right, (float)tile.bottom};

            DrawFullscreenGridCardShadow(target, brush, shape.get(),
                                         canvasWidth, canvasHeight, edge.alpha);

            const float surfaceRed = GetRValue(g_surface) / 255.0f;
            const float surfaceGreen = GetGValue(g_surface) / 255.0f;
            const float surfaceBlue = GetBValue(g_surface) / 255.0f;
            brush->SetColor(D2D1::ColorF(
                surfaceRed, surfaceGreen, surfaceBlue, edge.alpha));
            target->FillGeometry(shape.get(), brush);

            const size_t cachePage = GridCachePageForSlot(slot);
            const size_t cacheSlot = GridCacheSlotForSlot(slot);
            ID2D1Bitmap* bitmap = CachedPickerD2DBitmap(
                cachePage, cacheSlot);
            if (bitmap) {
                const D2D1_SIZE_F bitmapSize = bitmap->GetSize();
                const D2D1_RECT_F source = GetCenteredImageCrop(
                    tile.right - tile.left, tile.bottom - tile.top,
                    (UINT)bitmapSize.width, (UINT)bitmapSize.height);
                const D2D1_LAYER_PARAMETERS clipParameters =
                    D2D1::LayerParameters(
                        D2D1::InfiniteRect(), shape.get(),
                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                        D2D1::IdentityMatrix(), 1.0f);
                target->PushLayer(&clipParameters,
                                  g_pickerD2DLayer.get());
                target->DrawBitmap(
                    bitmap, destination, edge.alpha,
                    D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, source);
                target->PopLayer();
            } else if (HasPendingPage(cachePage)) {
                // Draw a small, stable loading indicator without falling
                // back to GDI text on the alpha-composited surface.
                const float radius = std::max(
                    2.0f, (float)(3.0 * dpi / 96.0));
                const float gap = radius * 2.8f;
                brush->SetColor(D2D1::ColorF(
                    GetRValue(g_muted) / 255.0f,
                    GetGValue(g_muted) / 255.0f,
                    GetBValue(g_muted) / 255.0f, 0.85f * edge.alpha));
                for (int dot = -1; dot <= 1; ++dot) {
                    target->FillEllipse(
                        D2D1::Ellipse(
                            D2D1::Point2F(
                                (tile.left + tile.right) / 2.0f + dot * gap,
                                (tile.top + tile.bottom) / 2.0f),
                            radius, radius),
                        brush);
                }
            }

            const float dimOpacity =
                kHoneycombDim * (1.0f - focus) * edge.alpha;
            if (dimOpacity > 0.005f) {
                brush->SetColor(D2D1::ColorF(0.01f, 0.02f, 0.05f,
                                             dimOpacity));
                target->FillGeometry(shape.get(), brush);
            }

            // Match the existing Honeycomb label footprint: centered in the
            // flat lower band, with a compact translucent theme surface.
            const WCHAR* filename = PathFindFileNameW(
                g_images[imageIndex].c_str());
            const std::wstring title = filename ? filename : L"";
            const float dpiScale = std::max(1.0f, (float)dpi / 96.0f);
            const float labelScale = dpiScale * visualScale;
            const float cardWidth = (float)(tile.right - tile.left);
            const float maxBannerWidth = std::max(
                1.0f, cardWidth * 0.5f - 14.0f * labelScale);
            winrt::com_ptr<IDWriteTextLayout> titleLayout;
            DWRITE_TEXT_METRICS titleMetrics{};
            DWRITE_TEXT_RANGE titleRange{0, (UINT32)title.size()};
            if (edge.scale > 0.45f &&
                SUCCEEDED(g_pickerDWriteFactory->CreateTextLayout(
                    title.c_str(), (UINT32)title.size(),
                    g_pickerInfoTitleFormat.get(), maxBannerWidth,
                    22.0f * labelScale, titleLayout.put()))) {
                titleLayout->SetFontSize(
                    g_pickerInfoTitleFormat->GetFontSize() * visualScale,
                    titleRange);
            }
            if (titleLayout && SUCCEEDED(titleLayout->GetMetrics(&titleMetrics))) {
                titleLayout->SetTextAlignment(
                    DWRITE_TEXT_ALIGNMENT_CENTER);
                titleLayout->SetParagraphAlignment(
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                const float bannerWidth = std::min(
                    maxBannerWidth,
                    titleMetrics.widthIncludingTrailingWhitespace +
                        18.0f * labelScale);
                const float textWidth = std::max(
                    1.0f, bannerWidth - 14.0f * labelScale);
                winrt::com_ptr<IDWriteTextLayout> clippedTitleLayout;
                if (FAILED(g_pickerDWriteFactory->CreateTextLayout(
                        title.c_str(), (UINT32)title.size(),
                        g_pickerInfoTitleFormat.get(), textWidth,
                        22.0f * labelScale, clippedTitleLayout.put()))) {
                    continue;
                }
                clippedTitleLayout->SetTextAlignment(
                    DWRITE_TEXT_ALIGNMENT_CENTER);
                clippedTitleLayout->SetParagraphAlignment(
                    DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                clippedTitleLayout->SetFontSize(
                    g_pickerInfoTitleFormat->GetFontSize() * visualScale,
                    titleRange);
                const float bannerHeight = 22.0f * labelScale;
                const float bannerLeft =
                    (tile.left + tile.right - bannerWidth) / 2.0f;
                const float bannerBottom = tile.bottom - 7.0f * labelScale;
                const D2D1_ROUNDED_RECT banner{
                    {bannerLeft, bannerBottom - bannerHeight,
                     bannerLeft + bannerWidth, bannerBottom},
                    6.0f * labelScale, 6.0f * labelScale};
                brush->SetColor(D2D1::ColorF(
                    GetRValue(g_background) / 255.0f,
                    GetGValue(g_background) / 255.0f,
                    GetBValue(g_background) / 255.0f,
                    (196.0f / 255.0f) * edge.alpha));
                target->FillRoundedRectangle(banner, brush);
                brush->SetColor(D2D1::ColorF(
                    GetRValue(g_text) / 255.0f,
                    GetGValue(g_text) / 255.0f,
                    GetBValue(g_text) / 255.0f, edge.alpha));
                target->DrawTextLayout(
                    D2D1::Point2F(bannerLeft + 7.0f * labelScale,
                                  banner.rect.top),
                    clippedTitleLayout.get(), brush);
            }

            const COLORREF borderColor = focus > 0.02f ? g_accent : g_muted;
            brush->SetColor(D2D1::ColorF(
                GetRValue(borderColor) / 255.0f,
                GetGValue(borderColor) / 255.0f,
                GetBValue(borderColor) / 255.0f, edge.alpha));
            target->DrawGeometry(
                shape.get(), brush,
                std::max(1.0f, (float)borderWidth * edge.scale));
        }
    }

    if (canvasOpacityLayer) {
        target->PopLayer();
    }
    const HRESULT drawResult = target->EndDraw();
    if (FAILED(drawResult)) {
        for (CachedThumbnailPage& page : g_thumbnailCache) {
            page.d2dBitmaps.clear();
        }
        g_pickerD2DLayer = nullptr;
        g_pickerD2DTransitionLayer = nullptr;
        g_pickerD2DEntranceLayer = nullptr;
        g_pickerD2DBrush = nullptr;
        g_pickerD2DTarget = nullptr;
        return false;
    }

    RECT windowRect{};
    if (!GetWindowRect(g_carouselView, &windowRect)) {
        return false;
    }
    POINT destinationPoint{windowRect.left, windowRect.top};
    SIZE surfaceSize{canvasWidth, canvasHeight};
    return PublishPickerCanvasSurface(destinationPoint, surfaceSize) != FALSE;
}

bool DrawGridViewD2DContent(const DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC || !g_carouselView || !UsesGridCanvas() ||
        UsesHoneycombCanvas()) {
        return false;
    }
    const int canvasWidth = item->rcItem.right - item->rcItem.left;
    const int canvasHeight = item->rcItem.bottom - item->rcItem.top;
    const UINT dpi = g_pickerWindow ? GetDpiForWindow(g_pickerWindow) : 96;
    if (!EnsurePickerD2DTarget(canvasWidth, canvasHeight, L"grid-canvas")) {
        if (!g_fullscreenGrid) {
            Wh_Log(L"[CompactGridRender] EnsurePickerD2DTarget failed size=%dx%d",
                   canvasWidth, canvasHeight);
        }
        return false;
    }

    ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
    ID2D1SolidColorBrush* brush = g_pickerD2DBrush.get();
    if (!g_fullscreenGrid) {
        const RECT canvasBounds{0, 0, canvasWidth, canvasHeight};
        if (FAILED(target->BindDC(item->hDC, &canvasBounds))) {
            return false;
        }
    }
    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    const bool transparentGallery = UsesTransparentFullscreenGallery() ||
        (g_fullscreenGrid && g_pickerBackdropConfigured);
    target->Clear(D2D1::ColorF(
        GetRValue(g_background) / 255.0f,
        GetGValue(g_background) / 255.0f,
        GetBValue(g_background) / 255.0f,
        transparentGallery ? 0.0f : 1.0f));
    const bool canvasOpacityLayer = g_pickerCanvasOpacity < 0.999f;
    if (canvasOpacityLayer) {
        const D2D1_LAYER_PARAMETERS parameters = D2D1::LayerParameters(
            D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
            D2D1::IdentityMatrix(), g_pickerCanvasOpacity);
        target->PushLayer(&parameters, g_pickerD2DTransitionLayer.get());
    }

    const double fraction = GridScrollFraction();
    const size_t step = std::max<size_t>(1, GridScrollStep());
    const size_t slotLimit = std::min(kMaxPageSize, g_pageSize + step);
    const bool dense = g_fullscreenGrid &&
        g_fullscreenGridColumns == kDenseGalleryColumns;
    struct BadgeAnimation {
        float start = 0.0f;
        bool expanded = false;
        ULONGLONG changed = 0;
        ULONGLONG seen = 0;
    };
    static std::unordered_map<size_t, BadgeAnimation> badgeAnimations;
    static ULONGLONG badgeFrame = 0;
    ++badgeFrame;
    const ULONGLONG badgeNow = GetTickCount64();
    bool animateBadges = false;
    const auto badgeProgress = [badgeNow](const BadgeAnimation& badge) {
        const float elapsed = std::min(
            1.0f, (float)(badgeNow - badge.changed) / 160.0f);
        const float eased = elapsed * elapsed * (3.0f - 2.0f * elapsed);
        const float end = badge.expanded ? 1.0f : 0.0f;
        return badge.start + (end - badge.start) * eased;
    };
    RECT firstRow{}, secondRow{};
    int rowPitch = 0;
    if (GridCanvasTileRect(0, &firstRow) &&
        GridCanvasTileRect(step, &secondRow)) {
        rowPitch = secondRow.top - firstRow.top;
    }
    const int scrollPixels = (int)std::lround(fraction * rowPitch);
    const float scale = std::max(1.0f, (float)(dpi ? dpi : 96) / 96.0f);

    for (int pass = 0; pass < 2; ++pass) {
        for (size_t slot = 0; slot < slotLimit; ++slot) {
            const size_t imageIndex = GridImageIndexForSlot(slot);
            if (imageIndex >= g_images.size()) {
                continue;
            }
            const bool selected = (int)imageIndex == g_selectedImage;
            const bool hovered = !g_quickEditActive &&
                                 (int)imageIndex == g_hoveredGridImage;
            const bool emphasized = selected || hovered;
            if (emphasized != (pass == 1)) {
                continue;
            }

            RECT tile{};
            if (!GridCanvasTileRect(slot, &tile)) {
                continue;
            }
            tile.top -= scrollPixels;
            tile.bottom -= scrollPixels;
            ULONGLONG entranceDelay = 0;
            if (g_fullscreenGrid) {
                const size_t columns = (size_t)std::max(
                    1, g_fullscreenGridColumns);
                const size_t row = slot / columns;
                const size_t column = slot % columns;
                entranceDelay = column * 55 + row * 34;
            } else {
                entranceDelay = slot * 22;
            }
            const float cardEntrance = PickerSubviewEntranceProgress(
                entranceDelay, 220);
            if (cardEntrance <= 0.001f) {
                continue;
            }
            const int entranceOffsetY = g_fullscreenGrid
                ? -(int)std::lround(
                    (1.0f - cardEntrance) *
                    std::max<LONG>(48L, tile.bottom - tile.top))
                : (int)std::lround((1.0f - cardEntrance) * 18.0f);
            tile.top += entranceOffsetY;
            tile.bottom += entranceOffsetY;
            if (tile.right <= 0 || tile.left >= canvasWidth ||
                tile.bottom <= 0 || tile.top >= canvasHeight) {
                continue;
            }

            const float backgroundRed = GetRValue(g_background) / 255.0f;
            const float backgroundGreen = GetGValue(g_background) / 255.0f;
            const float backgroundBlue = GetBValue(g_background) / 255.0f;
            const float cardAlpha = transparentGallery ? 0.0f : 1.0f;
            brush->SetColor(D2D1::ColorF(
                backgroundRed, backgroundGreen, backgroundBlue, cardAlpha));
            target->FillRectangle(
                D2D1::RectF((float)tile.left, (float)tile.top,
                            (float)tile.right, (float)tile.bottom),
                brush);

            RECT imageRect = tile;
            int imageCornerDiameter = MulDiv(
                kThumbnailCornerDiameter, (int)dpi, 96);
            if (g_fullscreenGrid) {
                const int cardHeight = tile.bottom - tile.top;
                imageRect.left += 4;
                imageRect.right -= 4;
                imageRect.top += 4;
                const int imageHeight = std::min<int>(
                    cardHeight - 32,
                    (imageRect.right - imageRect.left) *
                        (int)kThumbnailHeight / (int)kThumbnailWidth);
                imageRect.bottom = imageRect.top + std::max(1, imageHeight);
                imageCornerDiameter = std::min<int>(
                    (int)std::lround(
                        (double)imageCornerDiameter *
                        (imageRect.right - imageRect.left) /
                        kCompactThumbnailWidth),
                    std::max<int>(2,
                        (imageRect.bottom - imageRect.top) / 2));
            }

            const D2D1_RECT_F imageBounds{
                (float)imageRect.left, (float)imageRect.top,
                (float)imageRect.right, (float)imageRect.bottom};
            const float radius = std::max(
                1.0f, imageCornerDiameter * 0.5f);
            const D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(
                imageBounds, radius, radius);
            winrt::com_ptr<ID2D1RoundedRectangleGeometry> clip;
            if (FAILED(g_pickerD2DFactory->CreateRoundedRectangleGeometry(
                    rounded, clip.put()))) {
                continue;
            }

            const D2D1_LAYER_PARAMETERS entranceParameters =
                D2D1::LayerParameters(
                    D2D1::InfiniteRect(), nullptr,
                    D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                    D2D1::IdentityMatrix(), cardEntrance);
            target->PushLayer(&entranceParameters,
                              g_pickerD2DEntranceLayer.get());

            if (g_fullscreenGrid) {
                DrawFullscreenGridCardShadow(target, brush, clip.get(),
                                             canvasWidth, canvasHeight, 1.0f);
            }

            // This backing matches the old GDI path: in transparent-gallery
            // mode it reveals the picker backdrop, while opaque modes keep
            // the theme background visible through transparent image pixels.
            brush->SetColor(D2D1::ColorF(
                backgroundRed, backgroundGreen, backgroundBlue,
                transparentGallery ? 0.0f : 1.0f));
            target->FillGeometry(clip.get(), brush);

            const size_t cachePage = GridCachePageForSlot(slot);
            const size_t cacheSlot = GridCacheSlotForSlot(slot);
            ID2D1Bitmap* bitmap = CachedPickerD2DBitmap(
                cachePage, cacheSlot);
            const bool pagePending = HasPendingPage(cachePage);
            if (bitmap) {
                const D2D1_SIZE_F bitmapSize = bitmap->GetSize();
                const D2D1_RECT_F source = GetCenteredImageCrop(
                    imageRect.right - imageRect.left,
                    imageRect.bottom - imageRect.top,
                    (UINT)bitmapSize.width, (UINT)bitmapSize.height);
                const D2D1_LAYER_PARAMETERS clipParameters =
                    D2D1::LayerParameters(
                        D2D1::InfiniteRect(), clip.get(),
                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                        D2D1::IdentityMatrix(), 1.0f);
                target->PushLayer(&clipParameters,
                                  g_pickerD2DLayer.get());
                target->DrawBitmap(
                    bitmap, imageBounds, 1.0f,
                    D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, source);
                target->PopLayer();
            } else if (pagePending) {
                const float radius = std::max(2.0f, 3.0f * scale);
                const float gap = radius * 2.8f;
                brush->SetColor(D2D1::ColorF(
                    GetRValue(g_muted) / 255.0f,
                    GetGValue(g_muted) / 255.0f,
                    GetBValue(g_muted) / 255.0f, 0.85f));
                for (int dot = -1; dot <= 1; ++dot) {
                    target->FillEllipse(
                        D2D1::Ellipse(
                            D2D1::Point2F(
                                (imageRect.left + imageRect.right) / 2.0f +
                                    dot * gap,
                                (imageRect.top + imageRect.bottom) / 2.0f),
                            radius, radius),
                        brush);
                }
            }

            const bool hot = selected || hovered;
            const bool drawBorder = g_fullscreenGrid
                ? (bitmap || selected || hovered)
                : hot;
            if (drawBorder) {
                const int borderWidth = InterfaceBorderWidth(g_fullscreenGrid);
                const COLORREF borderColor = (selected || hovered)
                    ? g_accent : g_muted;
                RECT borderRect = imageRect;
                int borderDiameter = imageCornerDiameter;
                if (transparentGallery && g_fullscreenGrid) {
                    InflateRect(&borderRect, 2, 2);
                    borderDiameter += 4;
                }
                const D2D1_ROUNDED_RECT border = D2D1::RoundedRect(
                    D2D1::RectF(
                        (float)borderRect.left, (float)borderRect.top,
                        (float)borderRect.right, (float)borderRect.bottom),
                    std::max(1.0f, borderDiameter * 0.5f),
                    std::max(1.0f, borderDiameter * 0.5f));
                brush->SetColor(D2D1::ColorF(
                    GetRValue(borderColor) / 255.0f,
                    GetGValue(borderColor) / 255.0f,
                    GetBValue(borderColor) / 255.0f, 1.0f));
                target->DrawRoundedRectangle(
                    border, brush, (float)std::max(1, borderWidth));
            }

            if (g_fullscreenGrid) {
                const auto* metadata = CachedImageMetadata(cachePage, cacheSlot);
                float expansion = 1.0f;
                if (dense) {
                    const bool expanded = hot && metadata;
                    auto badge = badgeAnimations.find(imageIndex);
                    if (expanded && badge == badgeAnimations.end()) {
                        badge = badgeAnimations.try_emplace(imageIndex).first;
                    }
                    expansion = 0.0f;
                    if (badge != badgeAnimations.end()) {
                        auto& animation = badge->second;
                        expansion = badgeProgress(animation);
                        if (animation.expanded != expanded) {
                            animation.start = expansion;
                            animation.expanded = expanded;
                            animation.changed = badgeNow;
                        }
                        if (expanded || expansion > 0.0f) {
                            animation.seen = badgeFrame;
                            animateBadges |= badgeNow - animation.changed < 160;
                        }
                    }
                }
                DrawCarouselInfoBoxD2D(
                    target, brush, imageRect, g_images[imageIndex].c_str(),
                    metadata, expansion);
            }
            target->PopLayer();
        }
    }

    for (auto badge = badgeAnimations.begin(); badge != badgeAnimations.end();) {
        if (badge->second.seen != badgeFrame) {
            badge = badgeAnimations.erase(badge);
        } else {
            ++badge;
        }
    }
    if (animateBadges && g_pickerWindow) {
        SetTimer(g_pickerWindow, kGalleryBadgeTimer, 16, nullptr);
    }

    if (canvasOpacityLayer) {
        target->PopLayer();
    }
    const HRESULT drawResult = target->EndDraw();
    if (FAILED(drawResult)) {
        if (!g_fullscreenGrid) {
            Wh_Log(L"[CompactGridRender] EndDraw failed hr=0x%08X",
                   (unsigned int)drawResult);
        }
        for (CachedThumbnailPage& page : g_thumbnailCache) {
            page.d2dBitmaps.clear();
        }
        g_pickerD2DLayer = nullptr;
        g_pickerD2DTransitionLayer = nullptr;
        g_pickerD2DEntranceLayer = nullptr;
        g_pickerD2DBrush = nullptr;
        g_pickerD2DTarget = nullptr;
        return false;
    }

    if (!g_fullscreenGrid) {
        return true;
    }

    RECT windowRect{};
    if (!GetWindowRect(g_carouselView, &windowRect)) {
        if (!g_fullscreenGrid) {
            Wh_Log(L"[CompactGridRender] GetWindowRect failed");
        }
        return false;
    }
    POINT destinationPoint{windowRect.left, windowRect.top};
    SIZE surfaceSize{canvasWidth, canvasHeight};
    const BOOL updated =
        PublishPickerCanvasSurface(destinationPoint, surfaceSize);
    return updated != FALSE;
}

RECT GetCarouselQuickEditCarouselBounds() {
    RECT result{};
    if (!g_carouselView) {
        return result;
    }
    const CarouselStyle style = g_carouselStyle;

    RECT screenRect{};
    if (!GetCarouselLayoutScreenRect(&screenRect)) {
        return result;
    }
    // Owner-draw geometry is expressed in the picker parent's client space.
    // Match the coordinate space used by DRAWITEMSTRUCT::rcItem and
    // HitTestCarousel, then map the computed card bounds back to the desktop.
    RECT area = screenRect;
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&area), 2);
    bool hasBounds = false;
    double left = 0.0;
    double top = 0.0;
    double right = 0.0;
    double bottom = 0.0;
    const auto includeGeometry = [&](const CarouselCardGeometry& geometry) {
        if (!HasUsefulCarouselVisibility(area, geometry, style)) {
            return;
        }
        const double cardLeft = std::max<double>(area.left, geometry.bounds.X);
        const double cardTop = std::max<double>(area.top, geometry.bounds.Y);
        const double cardRight = std::min<double>(area.right,
            geometry.bounds.X + geometry.bounds.Width);
        const double cardBottom = std::min<double>(area.bottom,
            geometry.bounds.Y + geometry.bounds.Height);
        if (cardRight <= cardLeft || cardBottom <= cardTop) {
            return;
        }
        if (!hasBounds) {
            left = cardLeft;
            top = cardTop;
            right = cardRight;
            bottom = cardBottom;
            hasBounds = true;
        } else {
            left = std::min(left, cardLeft);
            top = std::min(top, cardTop);
            right = std::max(right, cardRight);
            bottom = std::max(bottom, cardBottom);
        }
    };
    if (g_visibleImageIndices.empty()) {
        if (g_imageScanInProgress) {
            for (int slot = -1; slot <= 1; ++slot) {
                includeGeometry(GetCarouselCardGeometry(area, slot, style));
            }
        }
    } else {
        const size_t count = g_visibleImageIndices.size();
        for (size_t position = 0; position < count; ++position) {
            double delta = (double)position - g_carouselVisualPosition;
            while (delta > (double)count / 2.0) delta -= (double)count;
            while (delta < -(double)count / 2.0) delta += (double)count;
            if (std::abs(delta) > CarouselDeltaLimit(style)) {
                continue;
            }
            includeGeometry(GetCarouselCardGeometry(area, delta, style));
        }
    }
    if (!hasBounds) {
        return result;
    }
    result = {
        (LONG)std::floor(left), (LONG)std::floor(top),
        (LONG)std::ceil(right), (LONG)std::ceil(bottom)};
    MapWindowPoints(g_pickerWindow, HWND_DESKTOP,
                    reinterpret_cast<POINT*>(&result), 2);
    return result;
}
}  // namespace

bool GridCanvasTileRect(size_t slot, RECT* tile) {
    if (!tile || slot >= kMaxPageSize || !g_carouselView) {
        return false;
    }
    if (!g_fullscreenGrid) {
        // Compact Grid positions its hidden button HWNDs against the picker,
        // then moves the shared canvas to the first visible tile's bounds.
        // Compute the local coordinates directly to avoid a stale or
        // virtualized screen-to-child conversion after switching views.
        const int column = (int)(slot % kGridColumns);
        const int row = (int)(slot / kGridColumns);
        const int left = column * 132;
        const int top = row * 82;
        *tile = {left, top,
                 left + (int)kCompactThumbnailWidth,
                 top + (int)kCompactThumbnailHeight};
        return true;
    }
    if (!g_tiles[slot]) {
        return false;
    }
    if (!GetWindowRect(g_tiles[slot], tile)) {
        return false;
    }
    // The owner-draw canvas uses a local drawing origin. Keep virtual tile
    // rectangles local as well so the first column is not shifted by the
    // canvas's position inside the picker window.
    MapWindowPoints(HWND_DESKTOP, g_carouselView,
                    reinterpret_cast<POINT*>(tile), 2);
    return true;
}


int HitTestGridCanvas(POINT pickerPoint) {
    if (!UsesGridCanvas() || !g_carouselView) return -1;
    RECT canvas{};
    if (!GetWindowRect(g_carouselView, &canvas)) return -1;
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&canvas), 2);
    if (!PtInRect(&canvas, pickerPoint)) return -1;
    if (UsesHoneycombCanvas()) {
        const HoneycombLayout layout = CalculateHoneycombLayout(canvas);
        const int shift = (int)std::lround(
            GridScrollFraction() * layout.pitchX);
        const float canvasCenterX =
            canvas.left + (canvas.right - canvas.left) / 2.0f;
        const float canvasHalfWidth =
            (canvas.right - canvas.left) / 2.0f;
        int hit = -1;
        double nearest = std::numeric_limits<double>::max();
        const size_t limit = std::min(
            kHoneycombSlotLimit, (size_t)layout.pageCapacity +
                              std::max<size_t>(1, GridScrollStep()));
        for (size_t slot = 0; slot < limit; ++slot) {
            const size_t image = GridImageIndexForSlot(slot);
            if (image >= g_images.size()) continue;
            RECT tile = HoneycombTileRect(layout, slot, image);
            tile.left -= shift;
            tile.right -= shift;
            const double cx = (tile.left + tile.right) / 2.0;
            const double cy = (tile.top + tile.bottom) / 2.0;
            const HoneycombEdgeEffect edge = HoneycombEdgeEffectAt(
                (float)cx, canvasCenterX, canvasHalfWidth, layout.pitchX);
            if (edge.alpha < 0.2f) continue;
            const float scale = edge.scale *
                (1.0f + kHoneycombPop *
                            HoneycombFocusAmount(image));
            if (scale <= 0.001f) continue;
            const double dx = std::abs(pickerPoint.x - cx) / scale;
            const double dy = std::abs(pickerPoint.y - cy) / scale;
            const double halfWidth = (tile.right - tile.left) / 2.0;
            const double halfHeight = (tile.bottom - tile.top) / 2.0;
            const double edgeY = dx <= halfWidth * 0.5
                ? halfHeight
                : (halfWidth - dx) * 2.0 * halfHeight / halfWidth;
            if (dx > halfWidth || dy > edgeY) continue;
            const double screenDx = pickerPoint.x - cx;
            const double screenDy = pickerPoint.y - cy;
            const double distance = screenDx * screenDx +
                                    screenDy * screenDy;
            if (distance < nearest) {
                nearest = distance;
                hit = (int)image;
            }
        }
        return hit;
    }

    POINT canvasPoint = pickerPoint;
    MapWindowPoints(g_pickerWindow, g_carouselView, &canvasPoint, 1);
    const double fraction = GridScrollFraction();
    const size_t step = std::max<size_t>(1, GridScrollStep());
    RECT firstRow{}, secondRow{};
    int rowPitch = 0;
    if (GridCanvasTileRect(0, &firstRow) &&
        GridCanvasTileRect(step, &secondRow)) {
        rowPitch = secondRow.top - firstRow.top;
    }
    const int scrollPixels = (int)std::lround(fraction * rowPitch);
    for (size_t slot = 0; slot < std::min(kMaxPageSize,
                                           g_pageSize + step); ++slot) {
        RECT tile{};
        if (!GridCanvasTileRect(slot, &tile)) continue;
        tile.top -= scrollPixels;
        tile.bottom -= scrollPixels;
        if (PtInRect(&tile, canvasPoint)) {
            const size_t image = GridImageIndexForSlot(slot);
            return image < g_images.size() ? (int)image : -1;
        }
    }
    return -1;
}

int HitTestGridCanvasAtCursor() {
    POINT point{};
    if (!GetCursorPos(&point) || !g_pickerWindow ||
        !ScreenToClient(g_pickerWindow, &point)) {
        return -1;
    }
    return HitTestGridCanvas(point);
}

bool DrawCarouselViewContent(const DRAWITEMSTRUCT* item) {
    if (UsesHoneycombCanvas()) {
        return DrawHoneycombViewD2DContent(item);
    }
    if (g_carouselInterface) {
        return DrawCarouselViewD2DContent(item);
    }
    if (UsesGridCanvas()) {
        return DrawGridViewD2DContent(item);
    }
    return false;
}

bool DrawCarouselView(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_STATIC ||
        item->CtlID != kCarouselViewId || !item->hDC) {
        return false;
    }
    struct DrawScope {
        bool enabled = g_carouselMotionDiag.active;
        LARGE_INTEGER start{};
        DrawScope() { if (enabled) QueryPerformanceCounter(&start); }
        ~DrawScope() {
            if (!enabled) return;
            LARGE_INTEGER end{};
            QueryPerformanceCounter(&end);
            RecordCarouselMotionDraw(CarouselDiagElapsedMs(start, end));
        }
    } drawMeasure;

    // Grid, Honeycomb, and Carousel all use the shared Direct2D renderer.
    // The tile HWNDs remain hidden geometry/focus anchors; they no longer own
    // a second GDI/GDI+ card-rendering path.
    if (!DrawCarouselViewContent(item)) {
        static bool loggedD2DFailure = false;
        if (!loggedD2DFailure) {
            Wh_Log(L"Shared Direct2D gallery renderer failed; frame skipped");
            loggedD2DFailure = true;
        }
        return false;
    }
    return true;
}

int HitTestCarousel(POINT point) {
    const size_t count = g_visibleImageIndices.size();
    if (!count || !g_carouselView) {
        return -1;
    }
    RECT area{};
    GetCarouselLayoutScreenRect(&area);
    MapWindowPoints(nullptr, g_pickerWindow, (POINT*)&area, 2);
    int hit = -1;
    double nearest = std::numeric_limits<double>::max();
    for (size_t position = 0; position < count; ++position) {
        double delta = (double)position - g_carouselVisualPosition;
        while (delta > (double)count / 2.0) delta -= (double)count;
        while (delta < -(double)count / 2.0) delta += (double)count;
        if (std::abs(delta) > CarouselDeltaLimit(g_carouselStyle)) continue;
        const auto geometry = GetCarouselCardGeometry(area, delta,
                                                       g_carouselStyle);
        if (!HasUsefulCarouselVisibility(area, geometry, g_carouselStyle)) {
            continue;
        }
        Gdiplus::GraphicsPath shape;
        if (BuildRoundedCarouselPath(shape, geometry) &&
            shape.IsVisible((Gdiplus::REAL)point.x,
                            (Gdiplus::REAL)point.y)) {
            const double distance = std::abs(delta);
            if (distance < nearest) {
                nearest = distance;
                hit = (int)g_visibleImageIndices[position];
            }
        }
    }
    return hit;
}

int HitTestHoneycombGrid(POINT point) {
    if (!UsesHoneycombCanvas() || !g_carouselView) {
        return -1;
    }

    RECT canvas{};
    if (!GetWindowRect(g_carouselView, &canvas)) {
        return -1;
    }
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&canvas), 2);
    const HoneycombLayout layout = CalculateHoneycombLayout(canvas);
    int hit = -1;
    double nearest = std::numeric_limits<double>::max();
    for (size_t slot = 0;
         slot < std::min<size_t>(g_pageSize, layout.pageCapacity); ++slot) {
        const size_t image = GridImageIndexForSlot(slot);
        if (image >= g_images.size()) {
            continue;
        }
        RECT tile = HoneycombTileRect(layout, slot, image);
        const int shift = (int)std::lround(
            GridScrollFraction() * layout.pitchX);
        tile.left -= shift;
        tile.right -= shift;
        const double centerX = (tile.left + tile.right) / 2.0;
        const double centerY = (tile.top + tile.bottom) / 2.0;
        const float canvasCenterX =
            canvas.left + (canvas.right - canvas.left) / 2.0f;
        const float canvasHalfWidth =
            (canvas.right - canvas.left) / 2.0f;
        const HoneycombEdgeEffect edge = HoneycombEdgeEffectAt(
            (float)centerX, canvasCenterX, canvasHalfWidth, layout.pitchX);
        if (edge.alpha < 0.2f) {
            continue;
        }
        const float scale = edge.scale *
            (1.0f + kHoneycombPop * HoneycombFocusAmount(image));
        if (scale <= 0.001f) {
            continue;
        }
        const double dx = std::abs(point.x - centerX) / scale;
        const double dy = std::abs(point.y - centerY) / scale;
        const double halfWidth = (tile.right - tile.left) / 2.0;
        const double halfHeight = (tile.bottom - tile.top) / 2.0;
        const double edgeY = dx <= halfWidth * 0.5
            ? halfHeight
            : (halfWidth - dx) * 2.0 * halfHeight / halfWidth;
        if (dx > halfWidth || dy > edgeY) {
            continue;
        }
        const double screenDx = point.x - centerX;
        const double screenDy = point.y - centerY;
        const double distance = screenDx * screenDx +
                                screenDy * screenDy;
        if (distance < nearest) {
            nearest = distance;
            hit = (int)image;
        }
    }
    return hit;
}

void SelectCarouselImage(int image) {
    if (image < 0 || image >= (int)g_images.size()) return;
    const auto target = std::find(g_visibleImageIndices.begin(),
                                  g_visibleImageIndices.end(),
                                  (size_t)image);
    if (target == g_visibleImageIndices.end()) return;
    const double position = (double)std::distance(
        g_visibleImageIndices.begin(), target);
    const size_t count = g_visibleImageIndices.size();
    double delta = position - g_carouselTargetPosition;
    while (delta > (double)count / 2.0) delta -= (double)count;
    while (delta < -(double)count / 2.0) delta += (double)count;
    g_selectedImage = image;
    g_carouselTargetPosition += delta;
    g_carouselAnimationLastTick = GetTickCount64();
    g_carouselAnimationActive =
        std::abs(g_carouselTargetPosition - g_carouselVisualPosition) > 0.001;
    if (g_pickerWindow) {
        KillTimer(g_pickerWindow, kCarouselAnimationTimer);
        if (g_carouselAnimationActive &&
            !SetTimer(g_pickerWindow, kCarouselAnimationTimer,
                      kCarouselAnimationTimerIntervalMs, nullptr)) {
            g_carouselAnimationActive = false;
            g_carouselVisualPosition = g_carouselTargetPosition;
            g_carouselAnimationLastTick = 0;
        } else if (!g_carouselAnimationActive) {
            g_carouselVisualPosition = g_carouselTargetPosition;
            g_carouselAnimationLastTick = 0;
        }
    }
    g_page = PageForImageIndex((size_t)image);
    RefreshList();
    if (g_carouselView) SetFocus(g_carouselView);
}

void StylePickerWindow(HWND hwnd) {
    const BOOL dark = TRUE;
    const DWORD corner = 2;  // DWMWCP_ROUNDSMALL
    DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark));
    DwmSetWindowAttribute(hwnd, 33, &corner, sizeof(corner));
    SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
}

struct PickerAccentPolicy {
    int state;
    int flags;
    DWORD gradientColor;
    int animationId;
};

struct PickerWindowCompositionAttributeData {
    int attribute;
    PVOID data;
    SIZE_T sizeOfData;
};

using SetWindowCompositionAttributeFn =
    BOOL(WINAPI*)(HWND, PickerWindowCompositionAttributeData*);

bool ConfigurePickerBackdrop(HWND hwnd, PCWSTR material) {
    if (!hwnd) {
        return false;
    }

    const bool mica = _wcsicmp(material, L"mica") == 0;
    const bool acrylic = _wcsicmp(material, L"acrylic") == 0;
    const bool smokedOut = _wcsicmp(material, L"smoked-out") == 0;
    constexpr DWORD kDwmwaSystemBackdropType = 38;
    constexpr UINT kDwmsbtNone = 1;
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto setComposition = user32
        ? reinterpret_cast<SetWindowCompositionAttributeFn>(
              GetProcAddress(user32, "SetWindowCompositionAttribute"))
        : nullptr;

    if (smokedOut) {
        // Smoked-Out is a simple translucent black overlay, not a DWM blur
        // material. Clear any backdrop left by an earlier Mica/Acrylic
        // selection, then layer the black surface at a fixed low opacity.
        DwmSetWindowAttribute(hwnd, kDwmwaSystemBackdropType, &kDwmsbtNone,
                              sizeof(kDwmsbtNone));
        if (setComposition) {
            PickerAccentPolicy disabledPolicy{};
            PickerWindowCompositionAttributeData disabledData{
                19, &disabledPolicy, sizeof(disabledPolicy)};
            setComposition(hwnd, &disabledData);
        }
        LONG_PTR extendedStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (!(extendedStyle & WS_EX_LAYERED)) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                              extendedStyle | WS_EX_LAYERED);
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                             SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        if (!SetLayeredWindowAttributes(hwnd, 0, kSmokedOutOpacity,
                                        LWA_ALPHA)) {
            return false;
        }
        InvalidateRect(hwnd, nullptr, TRUE);
        return true;
    }

    // A layered alpha surface is used only for Smoked-Out. Restore normal
    // window composition before configuring a DWM material or hiding it.
    LONG_PTR extendedStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (extendedStyle & WS_EX_LAYERED) {
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                          extendedStyle &
                              ~static_cast<LONG_PTR>(WS_EX_LAYERED));
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }

    if (mica) {
        // Mica uses DWM's supported system backdrop, independently from the
        // Accent-policy Acrylic material. Clear any prior Accent effect first.
        if (setComposition) {
            PickerAccentPolicy disabledPolicy{};
            PickerWindowCompositionAttributeData disabledData{
                19, &disabledPolicy, sizeof(disabledPolicy)};
            setComposition(hwnd, &disabledData);
        }
        const BOOL useDarkMode = TRUE;
        DwmSetWindowAttribute(hwnd, 20, &useDarkMode, sizeof(useDarkMode));
        constexpr UINT kDwmsbtMainWindow = 2;
        return SUCCEEDED(DwmSetWindowAttribute(
            hwnd, kDwmwaSystemBackdropType, &kDwmsbtMainWindow,
            sizeof(kDwmsbtMainWindow)));
    }

    if (!acrylic) {
        return false;
    }

    // Clear a system backdrop left by a prior Mica selection before applying
    // Accent Acrylic, so the two effects aren't composited together.
    DwmSetWindowAttribute(hwnd, kDwmwaSystemBackdropType, &kDwmsbtNone,
                          sizeof(kDwmsbtNone));
    if (!setComposition) {
        return false;
    }

    PickerAccentPolicy policy{};
    policy.state = 4;
    policy.flags = 0;
    const DWORD tintOpacity = 192;
    policy.gradientColor = (tintOpacity << 24) |
                           (static_cast<DWORD>(g_background) & 0x00ffffffu);
    if (setComposition) {
        PickerWindowCompositionAttributeData data{19, &policy,
                                                   sizeof(policy)};
        if (setComposition(hwnd, &data)) {
            return true;
        }
    }

    return false;
}

LRESULT CALLBACK PickerBackdropProc(HWND hwnd, UINT message, WPARAM wParam,
                                    LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return hwnd == g_pickerInputShield ? HTCLIENT : HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            if (hwnd == g_pickerInputShield) return MA_NOACTIVATE;
            break;
        case WM_ERASEBKGND:
            if (hwnd == g_pickerBackdropWindow &&
                _wcsicmp(EffectiveInterfaceMaterial().c_str(),
                         L"smoked-out") == 0) {
                RECT client{};
                GetClientRect(hwnd, &client);
                FillRect((HDC)wParam, &client,
                         (HBRUSH)GetStockObject(BLACK_BRUSH));
            }
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(hwnd, &paint);
            if (hwnd == g_pickerInputShield) {
                FillRect(dc, &paint.rcPaint,
                         (HBRUSH)GetStockObject(BLACK_BRUSH));
            }
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_CLOSE:
            ShowWindow(hwnd, SW_HIDE);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void HidePickerBackdrop() {
    if (g_pickerInputShield) {
        ShowWindow(g_pickerInputShield, SW_HIDE);
    }
    if (g_pickerBackdropWindow) {
        ShowWindow(g_pickerBackdropWindow, SW_HIDE);
    }
    if (g_controlPanelBackdropWindow) {
        ShowWindow(g_controlPanelBackdropWindow, SW_HIDE);
    }
    if (g_statusPanelBackdropWindow) {
        ShowWindow(g_statusPanelBackdropWindow, SW_HIDE);
    }
    HideControlPanelShadow();
}

void HidePickerWindow(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    RemovePickerMouseHook();
    if (g_quickEditActive) {
        TogglePickerQuickEdit();
    }
    const bool usesLayeredSurface = UsesTransparentFullscreenGallery() ||
        g_pickerBackdropConfigured || g_controlPanelBackdropConfigured;
    const bool wasForeground = GetForegroundWindow() == hwnd;
    if (GetFocus() == g_searchEdit) {
        SetFocus(hwnd);
    }
    KillTimer(hwnd, kSearchFilterTimer);
    const bool hadActiveSearch = !g_searchQuery.empty();
    g_searchExpanded = false;
    g_searchQuery.clear();
    g_pendingSearchQuery.clear();
    if (g_searchEdit) {
        SetWindowTextW(g_searchEdit, L"");
        ShowWindow(g_searchEdit, SW_HIDE);
    }
    if (hadActiveSearch) {
        RebuildSearchResults();
    }
    if (g_folderLabel) {
        InvalidateRect(g_folderLabel, nullptr, FALSE);
    }
    if (usesLayeredSurface || !AnimateWindow(hwnd, 130, AW_BLEND | AW_HIDE)) {
        ShowWindow(hwnd, SW_HIDE);
    }
    HidePickerBackdrop();
    if (wasForeground && g_previousForegroundWindow &&
        IsWindow(g_previousForegroundWindow)) {
        SetForegroundWindow(g_previousForegroundWindow);
    }
}

void SetPickerRoundRegion(HWND window, bool rounded, int diameter) {
    if (!window) {
        return;
    }

    // The picker is sized in physical pixels under PMv2. Measure and apply
    // its region in that same coordinate space so DPI virtualization cannot
    // leave the rounded region smaller or larger than the actual window.
    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    const DWORD cornerPreference = rounded ? 2u : 1u;
    if (!rounded) {
        SetWindowRgn(window, nullptr, TRUE);
        DwmSetWindowAttribute(window, 33, &cornerPreference,
                              sizeof(cornerPreference));
        return;
    }

    RECT bounds{};
    if (!GetWindowRect(window, &bounds)) {
        return;
    }
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    UINT dpi = GetDpiForWindow(window);
    if (!dpi) dpi = 96;
    const int scaledDiameter = MulDiv(diameter, (int)dpi, 96);
    HRGN region = CreateRoundRectRgn(0, 0, width, height,
                                     scaledDiameter, scaledDiameter);
    if (region && !SetWindowRgn(window, region, TRUE)) {
        DeleteObject(region);
    }
    DwmSetWindowAttribute(window, 33, &cornerPreference,
                          sizeof(cornerPreference));
}

void SetPickerDropShadow(HWND window, bool enabled) {
    if (!window) {
        return;
    }
    LONG_PTR classStyle = GetClassLongPtrW(window, GCL_STYLE);
    const LONG_PTR updatedStyle = enabled
        ? (classStyle | CS_DROPSHADOW)
        : (classStyle & ~static_cast<LONG_PTR>(CS_DROPSHADOW));
    if (updatedStyle != classStyle) {
        SetClassLongPtrW(window, GCL_STYLE, updatedStyle);
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

bool UsesTransparentFullscreenGallery() {
    return g_fullscreenGrid && g_floatingControlPanel &&
           _wcsicmp(g_configuredMaterial.c_str(), L"transparent") == 0;
}

bool HasFloatingControlPanel() {
    // Carousel always uses the floating control panel, just like fullscreen
    // Grid. Include it here so material-aware controls and backdrop handling
    // don't silently fall back to Compact Grid's integrated-panel behavior.
    return (g_carouselInterface || g_fullscreenGrid) &&
           g_floatingControlPanel &&
           g_floatingPanelStyle != L"none";
}

bool IsSearchOnlyFloatingPanel() {
    return HasFloatingControlPanel() &&
           g_floatingPanelStyle == L"search-only";
}

bool UsesFloatingPanelBackdrop() {
    if (!HasFloatingControlPanel()) {
        return false;
    }
    if (g_controlPanelBackdropConfigured ||
        g_statusPanelBackdropConfigured) {
        return true;
    }
    const std::wstring interfaceMaterial = EffectiveInterfaceMaterial();
    return g_pickerBackdropConfigured &&
           EffectiveControlMaterial() == interfaceMaterial &&
           IsBackdropMaterial(interfaceMaterial);
}

std::wstring EffectiveInterfaceMaterial() {
    if (!g_fullscreenGrid &&
        _wcsicmp(g_configuredMaterial.c_str(), L"smoked-out") == 0) {
        return L"solid";
    }
    if (_wcsicmp(g_configuredMaterial.c_str(), L"transparent") == 0 &&
        !UsesTransparentFullscreenGallery()) {
        return L"solid";
    }
    return g_configuredMaterial;
}

std::wstring EffectiveControlMaterial() {
    if (!g_fullscreenGrid || !g_floatingControlPanel) {
        return EffectiveInterfaceMaterial();
    }
    if (_wcsicmp(g_configuredControlMaterial.c_str(),
                 L"follow-interface") == 0) {
        const std::wstring interfaceMaterial = EffectiveInterfaceMaterial();
        // Transparent or Smoked-Out canvases still need a readable control
        // surface; the picker material only affects the canvas behind it.
        return interfaceMaterial == L"transparent" ||
                       interfaceMaterial == L"smoked-out"
                   ? L"solid"
                   : interfaceMaterial;
    }
    return g_configuredControlMaterial;
}

bool IsBackdropMaterial(const std::wstring& material) {
    return material == L"mica" || material == L"acrylic";
}

bool NeedsPickerBackdrop(const std::wstring& material) {
    return IsBackdropMaterial(material) || material == L"smoked-out";
}

void PositionPickerInputShield() {
    if (!g_pickerInputShield) return;
    if (!g_fullscreenGrid && !g_carouselInterface) {
        ShowWindow(g_pickerInputShield, SW_HIDE);
        return;
    }

    ScopedDpiAwarenessContext dpiContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    RECT bounds{};
    if (!GetWindowRect(g_pickerWindow, &bounds)) {
        ShowWindow(g_pickerInputShield, SW_HIDE);
        return;
    }

    // Keep the input surface under the picker and all visible material
    // backdrops. Picker controls and popups keep their normal hit testing.
    HWND above = g_pickerWindow;
    for (HWND next = GetWindow(above, GW_HWNDNEXT); next;
         next = GetWindow(next, GW_HWNDNEXT)) {
        if (IsWindowVisible(next) &&
            (next == g_pickerBackdropWindow ||
             next == g_controlPanelBackdropWindow ||
             next == g_statusPanelBackdropWindow)) {
            above = next;
        }
    }

    RECT current{};
    if (IsWindowVisible(g_pickerInputShield) &&
        GetWindow(g_pickerInputShield, GW_HWNDPREV) == above &&
        GetWindowRect(g_pickerInputShield, &current) &&
        EqualRect(&current, &bounds)) {
        return;
    }
    SetWindowPos(g_pickerInputShield, above, bounds.left, bounds.top,
                 bounds.right - bounds.left, bounds.bottom - bounds.top,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void PositionPickerBackdrop() {
    CarouselMotionMeasure backdropMeasure(
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.backdropPositionCount : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.backdropPositionTotalMs : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.backdropPositionMaxMs : nullptr);
    if (!g_pickerWindow || !IsWindowVisible(g_pickerWindow)) {
        HidePickerBackdrop();
        return;
    }
    struct BackdropPositionCache {
        HWND backdrop = nullptr;
        HWND target = nullptr;
        RECT bounds{};
        int radius = -1;
    };
    static BackdropPositionCache pickerCache;
    static BackdropPositionCache controlCache;
    static BackdropPositionCache statusCache;

    const auto position = [](BackdropPositionCache& cache,
                             HWND backdrop, HWND target, int radius) {
        if (!backdrop || !target || !IsWindowVisible(target)) {
            if (backdrop && IsWindowVisible(backdrop)) {
                ShowWindow(backdrop, SW_HIDE);
            }
            cache = {};
            return;
        }
        RECT bounds{};
        if (!GetWindowRect(target, &bounds)) {
            if (IsWindowVisible(backdrop)) ShowWindow(backdrop, SW_HIDE);
            cache = {};
            return;
        }
        const int width = bounds.right - bounds.left;
        const int height = bounds.bottom - bounds.top;
        if (width <= 0 || height <= 0) {
            if (IsWindowVisible(backdrop)) ShowWindow(backdrop, SW_HIDE);
            cache = {};
            return;
        }
        const bool sameBackdrop = cache.backdrop == backdrop &&
            cache.target == target;
        const bool boundsChanged = !sameBackdrop ||
            cache.bounds.left != bounds.left ||
            cache.bounds.top != bounds.top ||
            cache.bounds.right != bounds.right ||
            cache.bounds.bottom != bounds.bottom;
        const bool shapeChanged = !sameBackdrop || cache.radius != radius ||
            cache.bounds.right - cache.bounds.left != width ||
            cache.bounds.bottom - cache.bounds.top != height;
        if (boundsChanged) {
            // Place material backdrops immediately behind the picker. The
            // panel backdrop is inserted last so it sits above the gallery.
            SetWindowPos(backdrop, g_pickerWindow, bounds.left, bounds.top,
                         width, height, SWP_NOACTIVATE);
        }
        if (shapeChanged) {
            SetPickerRoundRegion(backdrop, radius > 0, radius);
        }
        cache = {backdrop, target, bounds, radius};
        if (!IsWindowVisible(backdrop)) {
            ShowWindow(backdrop, SW_SHOWNOACTIVATE);
        }
    };

    const std::wstring interfaceMaterial = EffectiveInterfaceMaterial();
    if (g_pickerBackdropConfigured &&
        NeedsPickerBackdrop(interfaceMaterial)) {
        position(pickerCache, g_pickerBackdropWindow, g_pickerWindow,
                 g_fullscreenGrid ? 0 : kPickerSurfaceCornerDiameter);
    } else if (g_pickerBackdropWindow) {
        if (IsWindowVisible(g_pickerBackdropWindow)) {
            ShowWindow(g_pickerBackdropWindow, SW_HIDE);
        }
        pickerCache = {};
    }

    const std::wstring controlMaterial = EffectiveControlMaterial();
    const bool separateControlBackdrop =
        g_controlPanelBackdropConfigured && IsBackdropMaterial(controlMaterial);
    const bool separateStatusBackdrop =
        g_statusPanelBackdropConfigured && IsBackdropMaterial(controlMaterial);
    if (separateControlBackdrop) {
        position(controlCache, g_controlPanelBackdropWindow, g_controlPanel,
                 kPickerSurfaceCornerDiameter);
    } else if (g_controlPanelBackdropWindow) {
        if (IsWindowVisible(g_controlPanelBackdropWindow)) {
            ShowWindow(g_controlPanelBackdropWindow, SW_HIDE);
        }
        controlCache = {};
    }
    if (separateStatusBackdrop && g_pageLabel &&
        IsWindowVisible(g_pageLabel)) {
        position(statusCache, g_statusPanelBackdropWindow, g_pageLabel,
                 kPickerSurfaceCornerDiameter);
    } else if (g_statusPanelBackdropWindow) {
        if (IsWindowVisible(g_statusPanelBackdropWindow)) {
            ShowWindow(g_statusPanelBackdropWindow, SW_HIDE);
        }
        statusCache = {};
    }
    PositionPickerInputShield();
    PositionControlPanelShadow();
}

void HideControlPanelShadow() {
    g_controlPanelShadowVisible = false;
    g_controlPanelShadowDpi = 0;
    if (g_controlPanelShadowWindow) {
        ShowWindow(g_controlPanelShadowWindow, SW_HIDE);
    }
}

void PositionControlPanelShadow() {
    if (g_quickEditActive || g_carouselGeometryAnimationActive ||
        g_floatingPanelEntranceActive) {
        HideControlPanelShadow();
        return;
    }
    if (!g_controlPanelShadowWindow || !g_pickerWindow ||
        !g_controlPanel || !HasFloatingControlPanel() ||
        !IsWindowVisible(g_pickerWindow) ||
        !IsWindowVisible(g_controlPanel) || UsesFloatingPanelBackdrop()) {
        HideControlPanelShadow();
        return;
    }

    RECT panel{};
    if (!GetWindowRect(g_controlPanel, &panel)) {
        HideControlPanelShadow();
        return;
    }
    const int panelWidth = panel.right - panel.left;
    const int panelHeight = panel.bottom - panel.top;
    if (panelWidth <= 0 || panelHeight <= 0) {
        HideControlPanelShadow();
        return;
    }

    UINT dpi = GetDpiForWindow(g_pickerWindow);
    if (!dpi) dpi = 96;
    if (g_controlPanelShadowVisible && g_controlPanelShadowDpi == dpi &&
        EqualRect(&panel, &g_controlPanelShadowBounds)) {
        SetWindowPos(g_controlPanelShadowWindow, g_controlPanel, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_SHOWWINDOW);
        return;
    }

    const float scale = (float)dpi / 96.0f;
    const int margin = std::max(12, (int)std::lround(22.0f * scale));
    const int offsetY = 0;
    const float blur = std::max(4.0f, 5.0f * scale);
    const int width = panelWidth + margin * 2;
    const int height = panelHeight + margin * 2;
    const int left = panel.left - margin;
    const int top = panel.top - margin;

    HDC screen = GetDC(nullptr);
    if (!screen) {
        HideControlPanelShadow();
        return;
    }
    HDC memory = CreateCompatibleDC(screen);
    BITMAPINFO bitmapInfo{};
    bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;
    void* pixels = nullptr;
    HBITMAP bitmap = memory
        ? CreateDIBSection(screen, &bitmapInfo, DIB_RGB_COLORS, &pixels,
                           nullptr, 0)
        : nullptr;
    if (!memory || !bitmap || !pixels) {
        if (bitmap) DeleteObject(bitmap);
        if (memory) DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        HideControlPanelShadow();
        return;
    }

    HGDIOBJ previous = SelectObject(memory, bitmap);
    if (!g_pickerD2DFactory &&
        FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                 g_pickerD2DFactory.put()))) {
        if (previous) SelectObject(memory, previous);
        DeleteObject(bitmap);
        DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        HideControlPanelShadow();
        return;
    }

    const auto properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
    winrt::com_ptr<ID2D1DCRenderTarget> shadowTarget;
    winrt::com_ptr<ID2D1SolidColorBrush> shadowBrush;
    const RECT bitmapBounds{0, 0, width, height};
    if (FAILED(g_pickerD2DFactory->CreateDCRenderTarget(
            &properties, shadowTarget.put())) ||
        FAILED(shadowTarget->BindDC(memory, &bitmapBounds)) ||
        FAILED(shadowTarget->CreateSolidColorBrush(
            D2D1::ColorF(0, 0, 0, 1), shadowBrush.put()))) {
        if (previous) SelectObject(memory, previous);
        DeleteObject(bitmap);
        DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        HideControlPanelShadow();
        return;
    }

    // Build a soft shadow from antialiased Direct2D strokes. The old code
    // wrote alpha values directly into the DIB; this keeps the same silhouette
    // and strength while letting Direct2D produce premultiplied edge pixels.
    shadowTarget->BeginDraw();
    shadowTarget->SetTransform(D2D1::Matrix3x2F::Identity());
    shadowTarget->Clear(D2D1::ColorF(0, 0, 0, 0));
    const float panelLeft = (float)margin;
    const float panelTop = (float)margin + offsetY;
    const float panelRight = panelLeft + panelWidth;
    const float panelBottom = panelTop + panelHeight;
    const float baseRadius = std::min(
        (float)kPickerSurfaceCornerRadius * scale,
        std::min(panelWidth, panelHeight) * 0.5f);
    const float maxExpansion = std::min(blur * 2.5f, (float)margin - 1.0f);
    const float strokeStep = std::max(1.0f, 1.25f * scale);
    constexpr float kMaxShadowAlpha = 60.0f / 255.0f;
    for (float expansion = maxExpansion; expansion >= 0.0f;
         expansion -= strokeStep) {
        const float alpha = kMaxShadowAlpha *
            std::exp(-(expansion * expansion) / (2.0f * blur * blur));
        shadowBrush->SetColor(D2D1::ColorF(0, 0, 0, alpha));
        const D2D1_RECT_F shadowRect{
            panelLeft - expansion,
            panelTop - expansion,
            panelRight + expansion,
            panelBottom + expansion};
        const float radius = baseRadius + expansion;
        const D2D1_ROUNDED_RECT rounded = D2D1::RoundedRect(
            shadowRect, radius, radius);
        shadowTarget->DrawRoundedRectangle(&rounded, shadowBrush.get(),
                                           strokeStep + 0.25f * scale);
    }
    const HRESULT shadowResult = shadowTarget->EndDraw();
    if (FAILED(shadowResult)) {
        if (previous) SelectObject(memory, previous);
        DeleteObject(bitmap);
        DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        HideControlPanelShadow();
        return;
    }

    POINT destination{left, top};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    const BOOL updated = UpdateLayeredWindow(
        g_controlPanelShadowWindow, screen, &destination, &size, memory,
        &source, 0, &blend, ULW_ALPHA);
    if (previous) SelectObject(memory, previous);
    DeleteObject(bitmap);
    DeleteDC(memory);
    ReleaseDC(nullptr, screen);
    if (!updated) {
        HideControlPanelShadow();
        return;
    }

    RECT shadowBounds{left, top, left + width, top + height};
    MapWindowPoints(HWND_DESKTOP, g_pickerWindow,
                    reinterpret_cast<POINT*>(&shadowBounds), 2);
    SetWindowPos(g_controlPanelShadowWindow, g_controlPanel,
                 shadowBounds.left, shadowBounds.top, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_controlPanelShadowBounds = panel;
    g_controlPanelShadowDpi = dpi;
    g_controlPanelShadowVisible = true;
}

void RepaintPickerLayout(HWND hwnd, bool synchronous) {
    if (g_suppressPickerLayoutRepaint || !hwnd || !IsWindowVisible(hwnd)) {
        return;
    }
    CarouselMotionMeasure repaintMeasure(
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.layoutRepaintCount : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.layoutRepaintTotalMs : nullptr,
        g_carouselMotionDiag.active ? &g_carouselMotionDiag.layoutRepaintMaxMs : nullptr);
    if (g_carouselMotionDiag.active) {
        if (synchronous) {
            ++g_carouselMotionDiag.layoutSynchronousCount;
        } else {
            ++g_carouselMotionDiag.layoutDeferredCount;
        }
    }
    // Layout changes use MoveWindow(..., FALSE) to avoid intermediate paints.
    // At animation completion, queue the tree repaint instead of blocking the
    // timer until every child and material backdrop has painted.
    const UINT repaintFlags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN |
        (synchronous ? RDW_UPDATENOW : 0);
    RedrawWindow(hwnd, nullptr, nullptr, repaintFlags);
    const HWND backdrops[] = {
        g_pickerBackdropWindow, g_controlPanelBackdropWindow,
        g_statusPanelBackdropWindow};
    for (HWND backdrop : backdrops) {
        if (backdrop && IsWindowVisible(backdrop)) {
            const UINT backdropFlags = RDW_INVALIDATE | RDW_ERASE |
                (synchronous ? RDW_UPDATENOW : 0);
            RedrawWindow(backdrop, nullptr, nullptr, backdropFlags);
        }
    }
}

void SetPickerColorKey(HWND window, bool enabled) {
    if (!window) {
        return;
    }
    const LONG_PTR style = GetWindowLongPtrW(window, GWL_EXSTYLE);
    if (enabled) {
        if (!(style & WS_EX_LAYERED)) {
            SetWindowLongPtrW(window, GWL_EXSTYLE,
                              style | WS_EX_LAYERED);
            SetWindowPos(window, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                             SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        SetLayeredWindowAttributes(window, g_pickerTransparencyKey, 0,
                                   LWA_COLORKEY);
    } else if (style & WS_EX_LAYERED) {
        SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
        SetWindowLongPtrW(window, GWL_EXSTYLE,
                          style & ~static_cast<LONG_PTR>(WS_EX_LAYERED));
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                         SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

void SetPickerCanvasLayered(bool enabled) {
    if (!g_carouselView || !IsWindow(g_carouselView)) {
        return;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(g_carouselView, GWL_EXSTYLE);
    const bool currentlyLayered = (exStyle & WS_EX_LAYERED) != 0;
    if (currentlyLayered == enabled) {
        return;
    }
    if (enabled) {
        exStyle |= WS_EX_LAYERED;
    } else {
        exStyle &= ~static_cast<LONG_PTR>(WS_EX_LAYERED);
    }
    SetWindowLongPtrW(g_carouselView, GWL_EXSTYLE, exStyle);
    SetWindowPos(g_carouselView, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE | SWP_FRAMECHANGED);
    InvalidateRect(g_carouselView, nullptr, FALSE);
}

void RedrawPickerChildren() {
    const auto redraw = [](HWND child) {
        if (child) {
            InvalidateRect(child, nullptr, FALSE);
        }
    };
    redraw(g_controlPanel);
    redraw(g_folderLabel);
    redraw(g_searchEdit);
    redraw(g_pageLabel);
    for (HWND tile : g_tiles) {
        redraw(tile);
    }
}

void ApplyPickerMaterial(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    const std::wstring interfaceMaterial = EffectiveInterfaceMaterial();
    const std::wstring controlMaterial = EffectiveControlMaterial();
    const bool floatingPanel = HasFloatingControlPanel();
    const bool wantsInterfaceBackdrop =
        NeedsPickerBackdrop(interfaceMaterial);
    const bool canUseInterfaceBackdrop =
        wantsInterfaceBackdrop && g_pickerBackdropWindow &&
        ConfigurePickerBackdrop(g_pickerBackdropWindow,
                                interfaceMaterial.c_str());
    const bool wantsSeparateControlBackdrop = floatingPanel &&
        IsBackdropMaterial(controlMaterial) &&
        (!canUseInterfaceBackdrop || controlMaterial != interfaceMaterial);
    const bool canUseSeparateControlBackdrop =
        wantsSeparateControlBackdrop && g_controlPanelBackdropWindow &&
        ConfigurePickerBackdrop(g_controlPanelBackdropWindow,
                                controlMaterial.c_str());
    const bool canUseSeparateStatusBackdrop = false;
    g_pickerBackdropConfigured = canUseInterfaceBackdrop;
    g_controlPanelBackdropConfigured = canUseSeparateControlBackdrop;
    g_statusPanelBackdropConfigured = canUseSeparateStatusBackdrop;

    const bool transparentGallery = UsesTransparentFullscreenGallery();
    // Use the theme background as the key when the gallery itself is meant to
    // reveal the desktop or an interface backdrop. Otherwise reserve a rare
    // sentinel color for the floating panel's independent backdrop.
    g_pickerTransparencyKey =
        transparentGallery || canUseInterfaceBackdrop
            ? g_background
            : RGB(1, 0, 1);
    if (g_controlPanelBrush) {
        DeleteObject(g_controlPanelBrush);
    }
    g_controlPanelBrush = CreateSolidBrush(ControlPanelFillColor());

    const bool needsColorKey = transparentGallery ||
        canUseInterfaceBackdrop || canUseSeparateControlBackdrop ||
        canUseSeparateStatusBackdrop;
    if (!needsColorKey) {
        HidePickerBackdrop();
        SetPickerColorKey(hwnd, false);
        RedrawPickerChildren();
        // Compact Grid is a rounded window even with Solid material. The
        // fullscreen gallery occupies the monitor edge-to-edge and stays
        // square.
        SetPickerRoundRegion(hwnd, !g_fullscreenGrid,
                             kPickerSurfaceCornerDiameter);
        SetPickerRoundRegion(g_pickerBackdropWindow, false, 0);
        SetPickerRoundRegion(g_controlPanelBackdropWindow, false, 0);
        SetPickerRoundRegion(g_statusPanelBackdropWindow, false, 0);
        // Floating panels have their own rounded shadow surface. Keep the
        // picker-wide class shadow for integrated layouts only; otherwise it
        // creates a second rectangular shadow behind the floating panel.
        SetPickerDropShadow(hwnd, !floatingPanel);
        const DWORD defaultCorners = g_fullscreenGrid ? 1u : 2u;
        const DWORD defaultBorder = 0xffffffffu;
        DwmSetWindowAttribute(hwnd, 33, &defaultCorners,
                              sizeof(defaultCorners));
        DwmSetWindowAttribute(hwnd, 34, &defaultBorder,
                              sizeof(defaultBorder));
        PositionControlPanelShadow();
        return;
    }

    // The full-screen floating-panel layout can reveal the desktop through
    // the gallery while its control panel uses an independent material.
    SetPickerColorKey(hwnd, true);
    const bool roundedCompactInterface =
        !transparentGallery && !g_fullscreenGrid;
    SetPickerRoundRegion(hwnd, roundedCompactInterface,
                         kPickerSurfaceCornerDiameter);
    SetPickerRoundRegion(g_pickerBackdropWindow,
                         canUseInterfaceBackdrop && !g_fullscreenGrid &&
                             !floatingPanel,
                         kPickerSurfaceCornerDiameter);
    SetPickerRoundRegion(g_controlPanelBackdropWindow,
                         canUseSeparateControlBackdrop,
                         kPickerSurfaceCornerDiameter);
    SetPickerRoundRegion(g_statusPanelBackdropWindow,
                         canUseSeparateStatusBackdrop,
                         kPickerSurfaceCornerDiameter);
    // Floating panels use a shadow fitted to the panel bounds. Avoid adding
    // the picker window's rectangular class shadow around that surface.
    SetPickerDropShadow(hwnd, !transparentGallery && !floatingPanel);
    const DWORD pickerCorners =
        (transparentGallery || g_fullscreenGrid) ? 1u : 2u;
    const DWORD pickerBorder = transparentGallery
                                   ? 0xfffffffeu  // DWMWA_COLOR_NONE
                                   : 0xffffffffu; // DWMWA_COLOR_DEFAULT
    DwmSetWindowAttribute(hwnd, 33, &pickerCorners,
                          sizeof(pickerCorners));
    DwmSetWindowAttribute(hwnd, 34, &pickerBorder,
                          sizeof(pickerBorder));
    PositionPickerBackdrop();
    RedrawPickerChildren();
}

void RefreshPickerAppearance(HWND hwnd) {
    ApplyPickerThemeColors();
    RefreshTrayIcon();
    if (g_backgroundBrush) {
        DeleteObject(g_backgroundBrush);
    }
    g_backgroundBrush = CreateSolidBrush(g_background);
    if (g_searchBrush) {
        DeleteObject(g_searchBrush);
    }
    g_searchBrush = CreateSolidBrush(PickerInteractiveSurfaceColor());
    if (g_controlPanelBrush) {
        DeleteObject(g_controlPanelBrush);
    }
    g_controlPanelBrush = CreateSolidBrush(ControlPanelFillColor());
    ApplyPickerMaterial(hwnd);
    if (hwnd) {
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
}

// Picker surfaces, materials, and backdrop windows

HICON CreateWallpaperTrayIcon() {
    constexpr int size = 32;
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return nullptr;
    }
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(screen, &info, DIB_RGB_COLORS,
                                     &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!color || !bits) {
        if (color) DeleteObject(color);
        return nullptr;
    }
    std::fill_n((DWORD*)bits, size * size, 0);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        DeleteObject(color);
        return nullptr;
    }
    HGDIOBJ oldBitmap = SelectObject(dc, color);
    const COLORREF tint = GetSysColor(COLOR_BTNTEXT);
    bool drawn = false;

    // Rasterize the Fluent tray glyph directly into its premultiplied-alpha
    // icon bitmap using the same Direct2D/DirectWrite stack as the picker.
    if (EnsurePickerD2DTarget(size, size) &&
        (g_pickerDWriteFactory || SUCCEEDED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(g_pickerDWriteFactory.put()))))) {
        winrt::com_ptr<IDWriteTextFormat> format;
        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        ID2D1DCRenderTarget* target = g_pickerD2DTarget.get();
        const RECT iconBounds{0, 0, size, size};
        const bool ready =
            g_pickerDWriteFactory &&
            SUCCEEDED(g_pickerDWriteFactory->CreateTextFormat(
                L"Segoe Fluent Icons", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                28.0f, L"en-us", format.put())) &&
            SUCCEEDED(target->CreateSolidColorBrush(
                D2D1::ColorF(GetRValue(tint) / 255.0f,
                             GetGValue(tint) / 255.0f,
                             GetBValue(tint) / 255.0f, 1.0f),
                brush.put())) &&
            SUCCEEDED(target->BindDC(dc, &iconBounds));
        if (ready) {
            format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target->BeginDraw();
            target->SetTransform(D2D1::Matrix3x2F::Identity());
            target->Clear(D2D1::ColorF(0, 0, 0, 0));
            const WCHAR glyph[] = {0xEB9F, L'\0'};
            target->DrawText(
                glyph, 1, format.get(),
                D2D1::RectF(0, 0, (float)size, (float)size),
                brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            const HRESULT drawResult = target->EndDraw();
            drawn = SUCCEEDED(drawResult);
            if (FAILED(drawResult)) {
                g_pickerD2DLayer = nullptr;
                g_pickerD2DTransitionLayer = nullptr;
                g_pickerD2DEntranceLayer = nullptr;
                g_pickerD2DBrush = nullptr;
                g_pickerD2DTarget = nullptr;
            }
        }
    }

    if (!drawn) {
        // Keep a GDI fallback so the tray icon remains available if D2D or
        // DirectWrite cannot initialize on a particular Windows session.
        std::fill_n((DWORD*)bits, size * size, 0);
        HFONT font = CreateFontW(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                                 VARIABLE_PITCH | FF_DONTCARE,
                                 L"Segoe Fluent Icons");
        HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        RECT rect{0, 0, size, size};
        const WCHAR glyph[] = {0xEB9F, L'\0'};
        DrawTextW(dc, glyph, -1, &rect,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        GdiFlush();
        DWORD* pixels = (DWORD*)bits;
        for (int i = 0; i < size * size; ++i) {
            const BYTE red = (BYTE)(pixels[i] >> 16);
            const BYTE green = (BYTE)(pixels[i] >> 8);
            const BYTE blue = (BYTE)pixels[i];
            const BYTE coverage = std::max(red, std::max(green, blue));
            const BYTE r = (BYTE)(GetRValue(tint) * coverage / 255);
            const BYTE g = (BYTE)(GetGValue(tint) * coverage / 255);
            const BYTE b = (BYTE)(GetBValue(tint) * coverage / 255);
            pixels[i] = ((DWORD)coverage << 24) | ((DWORD)r << 16) |
                        ((DWORD)g << 8) | b;
        }
        if (oldFont) SelectObject(dc, oldFont);
        if (font) DeleteObject(font);
    }

    SelectObject(dc, oldBitmap);
    DeleteDC(dc);

    BYTE maskBits[size * 4]{};
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits);
    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmMask = mask;
    iconInfo.hbmColor = color;
    HICON icon = mask ? CreateIconIndirect(&iconInfo) : nullptr;
    if (mask) DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

// Tray icon and themed context menus

void AddTrayIcon(HWND hwnd) {
    g_notifyIcon = {};
    g_notifyIcon.cbSize = sizeof(g_notifyIcon);
    g_notifyIcon.hWnd = hwnd;
    g_notifyIcon.uID = kTrayIconId;
    g_notifyIcon.guidItem = kTrayIconGuid;
    g_notifyIcon.uFlags =
        NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_GUID | NIF_SHOWTIP;
    g_notifyIcon.uCallbackMessage = kTrayCallback;
    if (!g_trayIcon) {
        g_trayIcon = CreateWallpaperTrayIcon();
    }
    g_notifyIcon.hIcon = g_trayIcon ? g_trayIcon : LoadIcon(nullptr, IDI_APPLICATION);
    wcscpy_s(g_notifyIcon.szTip, L"Simple Wallpaper Switcher");

    // Remove this window's legacy window/ID registration before switching to
    // the persistent GUID identity.
    NOTIFYICONDATA legacy{};
    legacy.cbSize = sizeof(legacy);
    legacy.hWnd = hwnd;
    legacy.uID = kTrayIconId;
    Shell_NotifyIconW(NIM_DELETE, &legacy);

    bool added = Shell_NotifyIconW(NIM_ADD, &g_notifyIcon) != FALSE;
    if (!added) {
        // A previous abrupt shutdown can leave the GUID registered in Explorer.
        NOTIFYICONDATA stale{};
        stale.cbSize = sizeof(stale);
        stale.hWnd = hwnd;
        stale.uID = kTrayIconId;
        stale.guidItem = kTrayIconGuid;
        stale.uFlags = NIF_GUID;
        if (Shell_NotifyIconW(NIM_DELETE, &stale)) {
            added = Shell_NotifyIconW(NIM_ADD, &g_notifyIcon) != FALSE;
        }
    }
    if (!added) {
        // Retain the existing window/ID route as a fallback on shells that
        // reject GUID registration, while keeping all calls on one identity.
        g_notifyIcon.uFlags &= ~NIF_GUID;
        g_notifyIcon.guidItem = {};
        added = Shell_NotifyIconW(NIM_ADD, &g_notifyIcon) != FALSE;
    }
    if (!added) {
        SetTimer(hwnd, kTrayRetryTimer, 2000, nullptr);
        return;
    }

    g_notifyIcon.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &g_notifyIcon);
    KillTimer(hwnd, kTrayRetryTimer);
}

void RefreshTrayIcon() {
    if (!g_notifyIcon.hWnd) {
        return;
    }
    HICON replacement = CreateWallpaperTrayIcon();
    if (!replacement) {
        return;
    }

    HICON previous = g_trayIcon;
    g_trayIcon = replacement;
    g_notifyIcon.hIcon = replacement;
    if (!Shell_NotifyIconW(NIM_MODIFY, &g_notifyIcon)) {
        g_trayIcon = previous;
        g_notifyIcon.hIcon = previous;
        DestroyIcon(replacement);
        Wh_Log(L"Unable to refresh the wallpaper switcher tray icon");
        return;
    }
    if (previous) {
        DestroyIcon(previous);
    }
}

bool RecreateCompactBreadcrumbLabel(HWND parent);

void SetTrayPickerPresentation(const std::wstring& selectedView,
                              const std::wstring& gridStyle,
                              const std::wstring& gridLayout,
                              const std::wstring& carouselStyle,
                              bool rememberCurrentSubview) {
    if (g_trayPickerViewOverride == selectedView &&
        g_trayGridStyleOverride == gridStyle &&
        g_trayGridLayoutOverride == gridLayout &&
        g_trayCarouselStyleOverride == carouselStyle) {
        ShowPicker();
        return;
    }

    const bool pickerVisible =
        g_pickerWindow && IsWindowVisible(g_pickerWindow);
    const bool previousFullscreenGrid = g_fullscreenGrid;
    const bool previousCarouselInterface = g_carouselInterface;
    const CarouselStyle previousCarouselStyle = g_carouselStyle;
    CarouselWindowRects previousCarouselRects{};
    const bool animateCarouselLayout = pickerVisible &&
        previousCarouselInterface && selectedView == L"carousel" &&
        CaptureCarouselWindowRects(&previousCarouselRects);
    if (animateCarouselLayout) {
        g_carouselGeometryAnimationActive = true;
        g_suppressPickerLayoutRepaint = true;
        // Keep source-style geometry active during settings loading too. A
        // synchronous paint can happen before the post-load layout pass; if
        // the destination style is already selected but the morph has not
        // started yet, that paint briefly lays out the row at its destination
        // position before the animation restores the source pose.
        g_carouselStyleMorphFrom = previousCarouselStyle;
        g_carouselStyleMorphStarted = GetTickCount64();
        g_carouselStyleMorphActive = true;
        // LoadSettings can trigger an early child layout before the explicit
        // positioning pass below. Keep every such pass in capture-only mode
        // so the source geometry stays visible until the morph starts.
        g_carouselLayoutCapturedRects = previousCarouselRects;
        g_captureCarouselLayoutOnly = true;
    }
    if (rememberCurrentSubview) {
        RememberActivePickerSubview();
    }
    g_trayPickerViewOverride = selectedView;
    g_trayGridStyleOverride = gridStyle;
    g_trayGridLayoutOverride = gridLayout;
    g_trayCarouselStyleOverride = carouselStyle;
    LoadSettings();
    RememberActivePickerSubview();
    SetPickerCanvasLayered(g_fullscreenGrid || g_carouselInterface);
    UpdatePickerMouseHook();
    if (g_carouselInterface && !previousCarouselInterface) {
        ResetCarouselPosition();
    } else if (g_carouselInterface &&
               previousCarouselStyle != g_carouselStyle) {
        if (!animateCarouselLayout) {
            g_carouselStyleMorphFrom = previousCarouselStyle;
            g_carouselStyleMorphStarted = GetTickCount64();
            g_carouselStyleMorphActive = true;
        }
        if (!SetTimer(g_pickerWindow, kCarouselAnimationTimer,
                      kCarouselAnimationTimerIntervalMs, nullptr)) {
            g_carouselStyleMorphActive = false;
        }
    } else if (animateCarouselLayout) {
        g_carouselStyleMorphActive = false;
    }
    if (previousFullscreenGrid &&
        !g_fullscreenGrid &&
        !g_carouselInterface &&
        g_pickerWindow) {
        RecreateCompactBreadcrumbLabel(g_pickerWindow);
    }
    RefreshPickerAppearance(g_pickerWindow);
    if (pickerVisible) {
        PositionPickerWindow(nullptr);
        LayoutPickerChildren(g_pickerWindow);
        if (animateCarouselLayout) {
            g_captureCarouselLayoutOnly = false;
            const CarouselWindowRects targetCarouselRects =
                g_carouselLayoutCapturedRects;
            g_suppressPickerLayoutRepaint = false;
            StartCarouselGeometryAnimation(previousCarouselRects,
                                           targetCarouselRects);
        }
    }
    if (!pickerVisible) {
        ShowPicker();
    } else {
        // The visible picker has already been laid out and the carousel
        // animation owns its redraws. Re-entering ShowPicker here resets the
        // browsed selection to the applied wallpaper and synchronously paints
        // the whole tree after the morph has started, which can expose a
        // one-frame row jump. Preserve the current selection and just restore
        // focus after a tray-menu view change.
        SetForegroundWindow(g_pickerWindow);
        if ((g_carouselInterface || UsesGridCanvas()) && g_carouselView &&
            !g_transitionActive) {
            SetFocus(g_carouselView);
        } else if (g_selectedImage >= 0 && !g_transitionActive) {
            const size_t slot = GridVisibleSlotForImageIndex(
                (size_t)g_selectedImage);
            if (slot < g_pageSize && g_tiles[slot] &&
                IsWindowVisible(g_tiles[slot])) {
                SetFocus(g_tiles[slot]);
            }
        }
        UpdatePickerMouseHook();
    }
}

bool InitializeTrayXamlMenu(HWND parentWindow) {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Hosting;
    try {
        g_trayXamlManager = WindowsXamlManager::InitializeForCurrentThread();
        g_trayXamlSource = DesktopWindowXamlSource();
        auto nativeSource =
            g_trayXamlSource.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(nativeSource->AttachToWindow(parentWindow));
        HWND islandWindow = nullptr;
        winrt::check_hresult(nativeSource->get_WindowHandle(&islandWindow));
        if (!islandWindow) {
            throw winrt::hresult_error(E_FAIL);
        }
        SetWindowPos(islandWindow, nullptr, 0, 0, 1, 1,
                     SWP_NOACTIVATE | SWP_NOZORDER);

        winrt::Windows::UI::Xaml::Controls::Grid anchor;
        anchor.Width(1.0);
        anchor.Height(1.0);
        anchor.RequestedTheme(ElementTheme::Dark);
        g_trayXamlAnchor = anchor;
        g_trayXamlSource.Content(anchor);
        g_trayXamlReady = true;
        Wh_Log(L"Tray XAML island initialized");
        return true;
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Tray XAML island initialization failed: 0x%08X",
               static_cast<unsigned>(error.code()));
    } catch (...) {
        Wh_Log(L"Tray XAML island initialization failed unexpectedly");
    }
    g_trayXamlAnchor = nullptr;
    g_trayXamlSource = nullptr;
    g_trayXamlManager = nullptr;
    return false;
}

winrt::Windows::UI::Color TrayXamlColor(COLORREF color, BYTE alpha = 255) {
    return winrt::Windows::UI::Color{
        alpha, GetRValue(color), GetGValue(color), GetBValue(color)};
}

winrt::Windows::UI::Xaml::Media::SolidColorBrush TrayXamlBrush(
    COLORREF color, BYTE alpha = 255) {
    return winrt::Windows::UI::Xaml::Media::SolidColorBrush(
        TrayXamlColor(color, alpha));
}

void AddTrayXamlThemeResources(
    winrt::Windows::UI::Xaml::ResourceDictionary const& resources) {
    using namespace winrt::Windows::UI::Xaml;
    const COLORREF border = MixThemeColors(g_background, g_muted, 28);
    const COLORREF pressed = MixThemeColors(g_background, g_accent, 48);
    const auto populate = [&](ResourceDictionary const& target) {
        const auto addBrush = [&](PCWSTR key, COLORREF color,
                                  BYTE alpha = 255) {
            target.Insert(winrt::box_value(key),
                          TrayXamlBrush(color, alpha));
        };
        const COLORREF transparent = RGB(0, 0, 0);
        addBrush(L"MenuFlyoutPresenterBackground", g_background);
        addBrush(L"MenuFlyoutPresenterBorderBrush", border);
        addBrush(L"MenuFlyoutItemBackground", transparent, 0);
        addBrush(L"MenuFlyoutItemBackgroundPointerOver", g_surface);
        addBrush(L"MenuFlyoutItemBackgroundPressed", pressed);
        addBrush(L"MenuFlyoutItemForeground", g_text);
        addBrush(L"MenuFlyoutItemForegroundPointerOver", g_text);
        addBrush(L"MenuFlyoutItemForegroundPressed", g_text);
        addBrush(L"MenuFlyoutSubItemBackground", transparent, 0);
        addBrush(L"MenuFlyoutSubItemBackgroundPointerOver", g_surface);
        addBrush(L"MenuFlyoutSubItemBackgroundPressed", pressed);
        addBrush(L"MenuFlyoutSubItemBackgroundSubMenuOpened", g_surface);
        addBrush(L"MenuFlyoutSubItemForeground", g_text);
        addBrush(L"MenuFlyoutSubItemForegroundPointerOver", g_text);
        addBrush(L"MenuFlyoutSubItemForegroundPressed", g_text);
        addBrush(L"MenuFlyoutSubItemForegroundSubMenuOpened", g_text);
        addBrush(L"MenuFlyoutSubItemChevron", g_muted);
        addBrush(L"MenuFlyoutSubItemChevronPointerOver", g_accent);
        addBrush(L"MenuFlyoutSubItemChevronPressed", g_accent);
        addBrush(L"MenuFlyoutSubItemChevronSubMenuOpened", g_accent);
        addBrush(L"MenuFlyoutItemPointerOverBackgroundThemeBrush", g_surface);
        addBrush(L"MenuFlyoutItemFocusedBackgroundThemeBrush", g_surface);
        addBrush(L"MenuFlyoutItemPointerOverForegroundThemeBrush", g_text);
        addBrush(L"MenuFlyoutItemFocusedForegroundThemeBrush", g_text);
        addBrush(L"SystemControlHighlightListLowBrush", g_surface);
        addBrush(L"SystemControlHighlightListMediumBrush", pressed);
        // MenuFlyoutSubItem uses the accent-low system brush for its
        // submenu-opened visual state on some Windows builds. Keep it aligned
        // with the theme surface so the row cannot flash Windows blue.
        addBrush(L"SystemControlHighlightListAccentLowBrush", g_surface);
        addBrush(L"SystemControlHighlightListAccentHighBrush", pressed);
        addBrush(L"SystemControlHighlightAltBaseHighBrush", g_text);
        addBrush(L"SystemControlHighlightAccentBrush", g_accent);
        // The separator template draws its own line using this theme brush;
        // setting the separator control's Background does not color that line.
        addBrush(L"MenuFlyoutSeparatorThemeBrush",
                 MixThemeColors(g_background, g_muted, 28));
    };

    // Popup trees have their own theme-resource lookup, so provide the keys
    // under each theme as well as in the presenter's direct resources.
    populate(resources);
    auto themes = resources.ThemeDictionaries();
    const wchar_t* themeNames[] = {
        L"Default", L"Light", L"HighContrast"};
    for (PCWSTR themeName : themeNames) {
        ResourceDictionary themeResources;
        populate(themeResources);
        themes.Insert(winrt::box_value(themeName), themeResources);
    }
}

void ApplyTrayXamlTheme() {
    using namespace winrt::Windows::UI::Xaml;
    if (!g_trayXamlAnchor) {
        return;
    }

    const bool lightTheme =
        GetRValue(g_text) + GetGValue(g_text) + GetBValue(g_text) < 384;
    g_trayXamlAnchor.RequestedTheme(
        lightTheme ? ElementTheme::Light : ElementTheme::Dark);

    auto resources = g_trayXamlAnchor.Resources();
    AddTrayXamlThemeResources(resources);
}

winrt::Windows::UI::Xaml::Style CreateTrayXamlPresenterStyle() {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Controls;
    Style style;
    style.TargetType(winrt::xaml_typename<MenuFlyoutPresenter>());

    const auto addSetter = [&](DependencyProperty property,
                               winrt::Windows::Foundation::IInspectable value) {
        Setter setter;
        setter.Property(property);
        setter.Value(value);
        style.Setters().Append(setter);
    };
    addSetter(Control::BackgroundProperty(), TrayXamlBrush(g_background));
    addSetter(Control::ForegroundProperty(), TrayXamlBrush(g_text));
    addSetter(Control::BorderBrushProperty(),
              TrayXamlBrush(MixThemeColors(g_background, g_muted, 28)));
    addSetter(Control::BorderThicknessProperty(),
              winrt::box_value(Thickness{1, 1, 1, 1}));
    addSetter(Control::PaddingProperty(),
              winrt::box_value(Thickness{5, 5, 5, 5}));
    addSetter(Control::CornerRadiusProperty(),
              winrt::box_value(CornerRadius{10, 10, 10, 10}));
    return style;
}

void ApplyTrayXamlThemeToElement(
    winrt::Windows::UI::Xaml::UIElement const& element) {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Controls;
    using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
    if (!element) {
        return;
    }
    if (auto presenter = element.try_as<MenuFlyoutPresenter>()) {
        presenter.Background(TrayXamlBrush(g_background));
        presenter.Foreground(TrayXamlBrush(g_text));
        presenter.BorderBrush(
            TrayXamlBrush(MixThemeColors(g_background, g_muted, 28)));
        presenter.BorderThickness(Thickness{1, 1, 1, 1});
        presenter.Padding(Thickness{5, 5, 5, 5});
        presenter.CornerRadius(CornerRadius{10, 10, 10, 10});
        AddTrayXamlThemeResources(presenter.Resources());
    }

    const int childCount = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < childCount; ++index) {
        if (auto child = VisualTreeHelper::GetChild(element, index)
                             .try_as<UIElement>()) {
            ApplyTrayXamlThemeToElement(child);
        }
    }
}

void RefreshOpenTrayXamlPopupThemes() {
    if (!g_trayXamlAnchor) {
        return;
    }
    try {
        auto xamlRoot = g_trayXamlAnchor.XamlRoot();
        if (!xamlRoot) {
            return;
        }
        auto popups =
            winrt::Windows::UI::Xaml::Media::VisualTreeHelper::
                GetOpenPopupsForXamlRoot(xamlRoot);
        for (const auto& popup : popups) {
            const void* identity = winrt::get_abi(popup);
            if (popup.IsOpen() &&
                std::find(g_trayThemedPopupIdentities.begin(),
                          g_trayThemedPopupIdentities.end(), identity) ==
                    g_trayThemedPopupIdentities.end()) {
                g_trayThemedPopupIdentities.push_back(identity);
                ApplyTrayXamlThemeToElement(popup.Child());
            }
        }
    } catch (const winrt::hresult_error&) {
    }
}

bool IsTrayXamlFlyoutWindow(HWND window) {
    if (!window) {
        return false;
    }
    if (GetAncestor(window, GA_ROOTOWNER) == g_hostWindow) {
        return true;
    }
    for (int depth = 0; window && depth < 16; ++depth) {
        if (window == g_hostWindow || IsChild(g_hostWindow, window)) {
            return true;
        }
        const HWND owner = GetWindow(window, GW_OWNER);
        if (!owner || owner == window) {
            break;
        }
        window = owner;
    }
    return false;
}

LRESULT CALLBACK TrayXamlMenuMouseHookProc(int code, WPARAM message,
                                          LPARAM lParam) {
    if (code == HC_ACTION && g_hostWindow && g_trayXamlFlyout) {
        const bool pressed = message == WM_LBUTTONDOWN ||
                             message == WM_RBUTTONDOWN ||
                             message == WM_MBUTTONDOWN;
        if (pressed) {
            const auto* mouse =
                reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            const HWND hit = WindowFromPoint(mouse->pt);
            if (!IsTrayXamlFlyoutWindow(hit)) {
                PostMessageW(g_hostWindow, kDismissTrayXamlMenu, 0, 0);
            }
        }
    }
    return CallNextHookEx(g_trayXamlMouseHook, code, message, lParam);
}

void InstallTrayXamlMenuMouseHook() {
    if (g_trayXamlMouseHook) {
        return;
    }
    HMODULE hookModule = nullptr;
    if (!GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&TrayXamlMenuMouseHookProc),
            &hookModule)) {
        Wh_Log(L"Unable to resolve XAML menu mouse-hook module (error %lu)",
               GetLastError());
        return;
    }
    g_trayXamlMouseHook = SetWindowsHookExW(
        WH_MOUSE_LL, TrayXamlMenuMouseHookProc, hookModule, 0);
    if (!g_trayXamlMouseHook) {
        Wh_Log(L"Unable to install XAML menu outside-click hook (error %lu)",
               GetLastError());
    }
}

void RemoveTrayXamlMenuMouseHook() {
    if (g_trayXamlMouseHook) {
        UnhookWindowsHookEx(g_trayXamlMouseHook);
        g_trayXamlMouseHook = nullptr;
    }
}

winrt::Windows::UI::Xaml::Controls::FontIcon CreateTrayXamlIcon(
    UINT glyph, COLORREF color) {
    using namespace winrt::Windows::UI::Xaml::Controls;
    using winrt::Windows::UI::Xaml::Media::FontFamily;
    FontIcon icon;
    icon.Glyph(std::wstring(1, static_cast<wchar_t>(glyph)));
    icon.FontFamily(FontFamily(L"Segoe Fluent Icons"));
    icon.Foreground(TrayXamlBrush(color));
    return icon;
}

winrt::Windows::UI::Xaml::Controls::MenuFlyoutSeparator
CreateTrayXamlSeparator() {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Controls;

    MenuFlyoutSeparator separator;
    const COLORREF dividerColor =
        MixThemeColors(g_background, g_muted, 28);
    const auto dividerBrush = TrayXamlBrush(dividerColor);
    separator.Background(dividerBrush);

    // The separator template resolves its brush and line height as theme
    // resources. Scope both values on the separator itself so its template
    // uses the intended muted color and a sub-DIP stroke.
    auto resources = separator.Resources();
    resources.Insert(winrt::box_value(L"MenuFlyoutSeparatorThemeBrush"),
                     dividerBrush);
    resources.Insert(winrt::box_value(L"MenuFlyoutSeparatorThemeHeight"),
                     winrt::box_value(0.75));
    return separator;
}

winrt::Windows::UI::Xaml::Controls::MenuFlyoutItem CreateTrayXamlItem(
    PCWSTR label, UINT commandId, bool checked = false) {
    using namespace winrt::Windows::UI::Xaml::Controls;
    MenuFlyoutItem item;
    item.Text(label);
    item.Foreground(TrayXamlBrush(g_text));
    item.CornerRadius(winrt::Windows::UI::Xaml::CornerRadius{
        5, 5, 5, 5});
    const UINT glyph = commandId == kTraySlideshowShuffle
        ? (checked ? 0xE73A : 0xE739)
        : (checked ? 0xE73E : BreadcrumbMenuItemGlyph(commandId));
    item.Icon(CreateTrayXamlIcon(glyph, checked ? g_accent : g_text));
    item.Click([commandId](auto const&, auto const&) {
        g_pendingTrayGalleryCommand = 0;
        if (commandId >= kTrayGalleryDensityFirst &&
            commandId < kTrayGalleryDensityFirst + std::size(kGalleryDensities) &&
            g_trayXamlFlyout) {
            // The menu host still owns focus until its Closed handler runs.
            g_pendingTrayGalleryCommand = commandId;
            return;
        }
        // Post the action so it runs after the flyout begins dismissing.
        if (g_hostWindow) {
            PostMessageW(g_hostWindow, WM_COMMAND,
                         MAKEWPARAM(commandId, 0), 0);
        }
    });
    return item;
}

winrt::Windows::UI::Xaml::Controls::MenuFlyoutSubItem
CreateTrayXamlSubmenu(PCWSTR label, UINT glyph) {
    using namespace winrt::Windows::UI::Xaml::Controls;
    MenuFlyoutSubItem item;
    item.Text(label);
    item.Foreground(TrayXamlBrush(g_text));
    item.CornerRadius(winrt::Windows::UI::Xaml::CornerRadius{
        5, 5, 5, 5});
    item.Icon(CreateTrayXamlIcon(glyph, g_text));

    // Put the submenu-open brush where this parent row resolves its template
    // resources, not only on the popup presenter that contains the row.
    AddTrayXamlThemeResources(item.Resources());
    return item;
}

winrt::Windows::UI::Xaml::Controls::MenuFlyoutSubItem
CreateWallpaperModeSubmenu(HWND hwnd) {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Controls;

    auto submenu = CreateTrayXamlSubmenu(
        L"Wallpaper mode", BreadcrumbMenuItemGlyph(kTrayBackgroundModeMenu));
    // Host ordinary controls inside the submenu so activating them does not
    // invoke the enclosing MenuFlyoutItem's dismissing command.
    auto rowTemplate = Markup::XamlReader::Load(LR"(
        <ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                         TargetType="MenuFlyoutItem">
            <ContentPresenter Content="{TemplateBinding Tag}"
                              HorizontalContentAlignment="Stretch"/>
        </ControlTemplate>)").as<ControlTemplate>();

    struct Option {
        UINT command;
        FontIcon icon;
    };
    std::vector<Option> options;
    std::vector<winrt::weak_ref<MenuFlyoutItemBase>> slideshowRows;
    std::vector<std::pair<Button, UINT>> buttons;

    const auto appendRow = [&](UIElement const& control, bool slideshowOnly) {
        MenuFlyoutItem row;
        row.IsTabStop(false);
        row.Template(rowTemplate);
        Border background;
        background.CornerRadius(CornerRadius{5, 5, 5, 5});
        background.Background(TrayXamlBrush(g_background, 0));
        background.Child(control);
        background.PointerEntered([](auto const& sender, auto const&) {
            sender.template as<Border>().Background(TrayXamlBrush(g_surface));
        });
        background.PointerExited([](auto const& sender, auto const&) {
            sender.template as<Border>().Background(TrayXamlBrush(g_background, 0));
        });
        row.Tag(background);
        submenu.Items().Append(row);
        if (slideshowOnly) {
            slideshowRows.push_back(winrt::make_weak(row.as<MenuFlyoutItemBase>()));
        }
    };
    const auto addOption = [&](PCWSTR label, UINT command, bool slideshowOnly) {
        Button button;
        button.HorizontalAlignment(HorizontalAlignment::Stretch);
        button.HorizontalContentAlignment(HorizontalAlignment::Left);
        button.Background(TrayXamlBrush(g_background, 0));
        const auto transparent = TrayXamlBrush(g_background, 0);
        for (PCWSTR key : {L"ButtonBackgroundPointerOver", L"ButtonBackgroundPressed",
                           L"ButtonBorderBrushPointerOver", L"ButtonBorderBrushPressed"}) {
            button.Resources().Insert(winrt::box_value(key), transparent);
        }
        button.BorderThickness(Thickness{0, 0, 0, 0});
        button.Padding(Thickness{10, 5, 10, 5});
        button.MinHeight(32);
        StackPanel content;
        content.Orientation(Orientation::Horizontal);
        content.Spacing(10);
        auto icon = CreateTrayXamlIcon(BreadcrumbMenuItemGlyph(command), g_text);
        icon.FontSize(16);
        icon.Width(16);
        TextBlock text;
        text.Text(label);
        text.FontFamily(winrt::Windows::UI::Xaml::Media::FontFamily(L"Segoe UI"));
        text.FontSize(14);
        text.FontWeight(winrt::Windows::UI::Text::FontWeight{400});
        text.Foreground(TrayXamlBrush(g_text));
        text.VerticalAlignment(VerticalAlignment::Center);
        content.Children().Append(icon);
        content.Children().Append(text);
        button.Content(content);
        appendRow(button, slideshowOnly);
        options.push_back({command, icon});
        buttons.emplace_back(button, command);
    };

    addOption(L"Picture", kTrayBackgroundPicture, false);
    addOption(L"Slideshow", kTrayBackgroundSlideshow, false);
    auto separator = CreateTrayXamlSeparator();
    submenu.Items().Append(separator);
    slideshowRows.push_back(winrt::make_weak(separator.as<MenuFlyoutItemBase>()));
    for (UINT i = 0; i < std::size(kSlideshowIntervals); ++i) {
        addOption(kSlideshowIntervals[i].label, kTraySlideshowIntervalFirst + i,
                  true);
    }

    CheckBox shuffle;
    shuffle.Template(Markup::XamlReader::Load(LR"(
        <ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                         TargetType="CheckBox">
            <ContentPresenter Content="{TemplateBinding Content}"
                              Background="Transparent"/>
        </ControlTemplate>)").as<ControlTemplate>());
    StackPanel shuffleContent;
    shuffleContent.Orientation(Orientation::Horizontal);
    shuffleContent.Spacing(10);
    shuffleContent.MinHeight(32);
    Border shuffleBox;
    shuffleBox.Width(16);
    shuffleBox.Height(16);
    shuffleBox.CornerRadius(CornerRadius{3, 3, 3, 3});
    shuffleBox.BorderThickness(Thickness{1, 1, 1, 1});
    shuffleBox.VerticalAlignment(VerticalAlignment::Center);
    auto shuffleCheck = CreateTrayXamlIcon(0xE73E, g_background);
    shuffleCheck.FontSize(11);
    shuffleBox.Child(shuffleCheck);
    TextBlock shuffleLabel;
    shuffleLabel.Text(L"Shuffle");
    shuffleLabel.FontSize(14);
    shuffleLabel.Foreground(TrayXamlBrush(g_text));
    shuffleLabel.VerticalAlignment(VerticalAlignment::Center);
    shuffleContent.Children().Append(shuffleBox);
    shuffleContent.Children().Append(shuffleLabel);
    shuffle.Content(shuffleContent);
    Automation::AutomationProperties::SetName(shuffle, L"Shuffle");
    shuffle.HorizontalAlignment(HorizontalAlignment::Stretch);
    shuffle.Foreground(TrayXamlBrush(g_text));
    shuffle.FontFamily(winrt::Windows::UI::Xaml::Media::FontFamily(L"Segoe UI"));
    shuffle.FontSize(14);
    shuffle.FontWeight(winrt::Windows::UI::Text::FontWeight{400});
    shuffle.Margin(Thickness{10, 0, 10, 0});
    appendRow(shuffle, true);
    const auto refresh = [options, slideshowRows, shuffleBox, shuffleCheck,
                          weakShuffle = winrt::make_weak(shuffle)] {
        const UINT modeCommand = g_slideshowEnabled
            ? kTrayBackgroundSlideshow : kTrayBackgroundPicture;
        const UINT intervalCommand =
            kTraySlideshowIntervalFirst + g_slideshowInterval;
        for (auto const& entry : options) {
            const bool checked = entry.command == modeCommand ||
                                 entry.command == intervalCommand;
            const WCHAR glyph = checked ? 0xE73E
                                        : BreadcrumbMenuItemGlyph(entry.command);
            // Update the displayed icon in place while the flyout stays open.
            entry.icon.Glyph(std::wstring(1, glyph));
            entry.icon.Foreground(TrayXamlBrush(checked ? g_accent : g_text));
        }
        for (auto const& weakRow : slideshowRows) {
            if (auto row = weakRow.get()) {
                row.Visibility(g_slideshowEnabled ? Visibility::Visible
                                                  : Visibility::Collapsed);
            }
        }
        if (auto box = weakShuffle.get()) box.IsChecked(g_slideshowShuffle);
        shuffleBox.BorderBrush(TrayXamlBrush(g_slideshowShuffle ? g_accent : g_muted));
        shuffleBox.Background(g_slideshowShuffle
            ? TrayXamlBrush(g_accent) : TrayXamlBrush(g_background, 0));
        shuffleCheck.Visibility(g_slideshowShuffle ? Visibility::Visible
                                                   : Visibility::Collapsed);
    };
    for (auto const& [button, command] : buttons) {
        button.Click([hwnd, command, refresh](auto const&, auto const&) {
            SendMessageW(hwnd, WM_COMMAND, command, 0);
            refresh();
        });
    }
    shuffle.Click([hwnd, refresh](auto const&, auto const&) {
        SendMessageW(hwnd, WM_COMMAND, kTraySlideshowShuffle, 0);
        refresh();
    });
    refresh();
    return submenu;
}

bool ShowTrayMenuXaml(HWND hwnd, POINT callbackPoint) {
    using namespace winrt::Windows::UI::Xaml;
    using namespace winrt::Windows::UI::Xaml::Controls;
    using winrt::Windows::Foundation::Point;
    if (!g_trayXamlReady || !g_trayXamlAnchor) {
        return false;
    }

    try {
        ApplyTrayXamlTheme();
        MenuFlyout flyout;
        flyout.MenuFlyoutPresenterStyle(CreateTrayXamlPresenterStyle());
        auto addItem = [&](PCWSTR text, UINT id, bool checked = false) {
            flyout.Items().Append(CreateTrayXamlItem(text, id, checked));
        };
        auto addSeparator = [&]() {
            flyout.Items().Append(CreateTrayXamlSeparator());
        };

        addItem(L"Open wallpaper picker", kTrayOpen);

        auto viewMenu = CreateTrayXamlSubmenu(
            L"Picker view", BreadcrumbMenuItemGlyph(kTrayPickerViewMenu));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Gallery: Compact", kTraySetGrid,
            !g_carouselInterface && !g_fullscreenGrid));
        const bool fullscreenThumbnails =
            !g_carouselInterface && g_fullscreenGrid && !g_hexagonGrid;
        MenuFlyoutItem fullscreenRow;
        fullscreenRow.IsTabStop(false);
        fullscreenRow.Template(Markup::XamlReader::Load(LR"(
            <ControlTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                             TargetType="MenuFlyoutItem">
                <ContentPresenter Content="{TemplateBinding Tag}"
                                  HorizontalContentAlignment="Stretch"/>
            </ControlTemplate>)").as<ControlTemplate>());
        Button fullscreenButton;
        fullscreenButton.HorizontalAlignment(HorizontalAlignment::Stretch);
        fullscreenButton.HorizontalContentAlignment(HorizontalAlignment::Left);
        fullscreenButton.Background(TrayXamlBrush(g_background, 0));
        fullscreenButton.BorderThickness(Thickness{0, 0, 0, 0});
        fullscreenButton.CornerRadius(CornerRadius{5, 5, 5, 5});
        fullscreenButton.Padding(Thickness{12, 5, 10, 5});
        fullscreenButton.MinHeight(32);
        StackPanel fullscreenContent;
        fullscreenContent.Orientation(Orientation::Horizontal);
        fullscreenContent.Spacing(10);
        auto fullscreenIcon = CreateTrayXamlIcon(
            fullscreenThumbnails ? 0xE73E : BreadcrumbMenuItemGlyph(kTraySetFullscreenGrid),
            fullscreenThumbnails ? g_accent : g_text);
        fullscreenIcon.FontSize(16);
        fullscreenIcon.Width(16);
        TextBlock fullscreenLabel;
        fullscreenLabel.Text(L"Gallery: Fullscreen");
        fullscreenLabel.FontSize(14);
        fullscreenLabel.Foreground(TrayXamlBrush(g_text));
        fullscreenLabel.VerticalAlignment(VerticalAlignment::Center);
        fullscreenContent.Children().Append(fullscreenIcon);
        fullscreenContent.Children().Append(fullscreenLabel);
        fullscreenButton.Content(fullscreenContent);
        fullscreenRow.Tag(fullscreenButton);
        viewMenu.Items().Append(fullscreenRow);

        std::vector<winrt::weak_ref<MenuFlyoutItem>> densityRows;
        for (UINT i = 0; i < std::size(kGalleryDensities); ++i) {
            const auto& density = kGalleryDensities[i];
            auto row = CreateTrayXamlItem(density.label, kTrayGalleryDensityFirst + i,
                                          density.columns == g_galleryColumns);
            row.Visibility(fullscreenThumbnails ? Visibility::Visible
                                                : Visibility::Collapsed);
            viewMenu.Items().Append(row);
            densityRows.push_back(winrt::make_weak(row));
        }
        fullscreenButton.Click([densityRows, fullscreenIcon,
                                fullscreenThumbnails](auto const&, auto const&) {
            g_pendingTrayGalleryCommand = fullscreenThumbnails ? 0 : kTraySetFullscreenGrid;
            fullscreenIcon.Glyph(L"");
            fullscreenIcon.Foreground(TrayXamlBrush(g_accent));
            for (const auto& weakRow : densityRows) {
                if (auto row = weakRow.get()) row.Visibility(Visibility::Visible);
            }
        });
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Gallery: Honeycomb", kTraySetHoneycomb,
            !g_carouselInterface && g_fullscreenGrid && g_hexagonGrid));
        viewMenu.Items().Append(CreateTrayXamlSeparator());
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Deck", kTraySetCarouselDeck,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Deck));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Cover Flow", kTraySetCarousel,
            g_carouselInterface &&
                g_carouselStyle == CarouselStyle::CoverFlow));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Curved Flow", kTraySetCarouselFlow,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Flow));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Fan", kTraySetCarouselFan,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Fan));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Strip", kTraySetCarouselStrip,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Strip));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Straight Cards", kTraySetCarouselCards,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Cards));
        viewMenu.Items().Append(CreateTrayXamlItem(
            L"Carousel: Slanted Cards", kTraySetCarouselSlant,
            g_carouselInterface && g_carouselStyle == CarouselStyle::Slant));
        flyout.Items().Append(viewMenu);

        addSeparator();
        addItem(L"Previous wallpaper", kTrayPrevious);
        addItem(L"Next wallpaper", kTrayNext);
        addItem(L"Random wallpaper", kTrayRandom);

        addSeparator();
        addItem(L"Choose wallpaper folder", kTrayChooseFolder);
        const DWORD folderAttributes = g_folder.empty()
            ? INVALID_FILE_ATTRIBUTES
            : GetFileAttributesW(g_folder.c_str());
        if (folderAttributes != INVALID_FILE_ATTRIBUTES &&
            (folderAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            addItem(L"Open wallpaper folder", kTrayOpenFolder);
        }

        addSeparator();
        auto targetMenu = CreateTrayXamlSubmenu(
            L"Wallpaper target",
            BreadcrumbMenuItemGlyph(kTrayWallpaperTargetMenu));
        targetMenu.Items().Append(CreateTrayXamlItem(
            L"Monitor under cursor", kTrayTargetMonitorUnderCursor,
            g_wallpaperTarget == WallpaperTarget::MonitorUnderCursor));
        targetMenu.Items().Append(CreateTrayXamlItem(
            L"All monitors", kTrayTargetAllMonitors,
            g_wallpaperTarget == WallpaperTarget::AllMonitors));
        targetMenu.Items().Append(CreateTrayXamlItem(
            L"Span across monitors", kTrayTargetSpan,
            g_wallpaperTarget == WallpaperTarget::Span));
        flyout.Items().Append(targetMenu);

        auto fitMenu = CreateTrayXamlSubmenu(
            L"Wallpaper fit",
            BreadcrumbMenuItemGlyph(kTrayWallpaperFitMenu));
        fitMenu.Items().Append(CreateTrayXamlItem(
            L"Fill", kTrayFitFill, g_wallpaperFit == WallpaperFit::Fill));
        fitMenu.Items().Append(CreateTrayXamlItem(
            L"Fit", kTrayFitFit, g_wallpaperFit == WallpaperFit::Fit));
        fitMenu.Items().Append(CreateTrayXamlItem(
            L"Stretch", kTrayFitStretch,
            g_wallpaperFit == WallpaperFit::Stretch));
        fitMenu.Items().Append(CreateTrayXamlItem(
            L"Tile", kTrayFitTile, g_wallpaperFit == WallpaperFit::Tile));
        fitMenu.Items().Append(CreateTrayXamlItem(
            L"Center", kTrayFitCenter,
            g_wallpaperFit == WallpaperFit::Center));
        flyout.Items().Append(fitMenu);

        flyout.Items().Append(CreateWallpaperModeSubmenu(hwnd));

        auto transitionMenu = CreateTrayXamlSubmenu(
            L"Wallpaper transition",
            BreadcrumbMenuItemGlyph(kTrayTransitionMenu));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"None", kTrayTransitionNone, g_transitionMode == -1));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Random", kTrayTransitionRandom, g_transitionMode == 8));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Fade", kTrayTransitionFade, g_transitionMode == 0));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Iris", kTrayTransitionIris, g_transitionMode == 1));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Slide", kTrayTransitionSlide, g_transitionMode == 2));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Zoom", kTrayTransitionZoom, g_transitionMode == 3));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Wipe", kTrayTransitionWipe, g_transitionMode == 4));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Dissolve", kTrayTransitionDissolve, g_transitionMode == 5));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Blur Fade", kTrayTransitionBlurFade, g_transitionMode == 6));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Split Reveal", kTrayTransitionSplitReveal,
            g_transitionMode == 7));
        transitionMenu.Items().Append(CreateTrayXamlItem(
            L"Wave", kTrayTransitionWave, g_transitionMode == 9));
        flyout.Items().Append(transitionMenu);

        addSeparator();
        addItem(L"Open Windhawk settings", kTrayOpenSettings);

        flyout.Closed([hwnd](auto const&, auto const&) {
            PostMessageW(hwnd, kTrayXamlMenuClosed, 0, 0);
        });
        g_trayXamlFlyout = flyout;
        g_trayThemedPopupIdentities.clear();

        SetWindowPos(hwnd, HWND_TOP, callbackPoint.x, callbackPoint.y,
                     1, 1, SWP_NOACTIVATE);
        ShowWindow(hwnd, SW_SHOWNORMAL);
        SetForegroundWindow(hwnd);
        flyout.ShowAt(g_trayXamlAnchor, Point{0.0f, 0.0f});
        RefreshOpenTrayXamlPopupThemes();
        InstallTrayXamlMenuMouseHook();
        SetTimer(hwnd, kTrayFlyoutThemeTimer, 24, nullptr);
        return true;
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Tray XAML flyout failed: 0x%08X",
               static_cast<unsigned>(error.code()));
    } catch (...) {
        Wh_Log(L"Tray XAML flyout failed unexpectedly");
    }
    ShowWindow(hwnd, SW_HIDE);
    g_trayXamlFlyout = nullptr;
    return false;
}

void ShowTrayMenuNative(HWND hwnd, POINT callbackPoint) {
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }

    const auto appendOwnerDrawItem = [](HMENU target, UINT id,
                                        PCWSTR label, bool checked = false) {
        MENUITEMINFOW item{};
        item.cbSize = sizeof(item);
        item.fMask = MIIM_FTYPE | MIIM_ID | MIIM_DATA | MIIM_STATE;
        item.fType = MFT_OWNERDRAW;
        item.fState = checked ? MFS_CHECKED : MFS_UNCHECKED;
        item.wID = id;
        item.dwItemData = (ULONG_PTR)label;
        InsertMenuItemW(target, GetMenuItemCount(target), TRUE, &item);
    };
    const auto appendSubmenuItem = [](HMENU target, UINT id, PCWSTR label,
                                      HMENU submenu) {
        MENUITEMINFOW item{};
        item.cbSize = sizeof(item);
        item.fMask = MIIM_FTYPE | MIIM_ID | MIIM_DATA | MIIM_SUBMENU;
        item.fType = MFT_OWNERDRAW;
        item.wID = id;
        item.dwItemData = (ULONG_PTR)label;
        item.hSubMenu = submenu;
        InsertMenuItemW(target, GetMenuItemCount(target), TRUE, &item);
    };
    const auto appendDivider = [](HMENU target) {
        MENUITEMINFOW item{};
        item.cbSize = sizeof(item);
        item.fMask = MIIM_FTYPE | MIIM_ID;
        item.fType = MFT_OWNERDRAW;
        item.wID = kTrayDivider;
        InsertMenuItemW(target, GetMenuItemCount(target), TRUE, &item);
    };

    HMENU pickerViewMenu = CreatePopupMenu();
    if (pickerViewMenu) {
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetGrid, L"Gallery: Compact",
            !g_carouselInterface && !g_fullscreenGrid);
        appendOwnerDrawItem(pickerViewMenu, kTraySetFullscreenGrid,
                            L"Gallery: Fullscreen",
                            !g_carouselInterface && g_fullscreenGrid &&
                                !g_hexagonGrid);
        if (!g_carouselInterface && g_fullscreenGrid && !g_hexagonGrid) {
            for (UINT i = 0; i < std::size(kGalleryDensities); ++i) {
                const auto& density = kGalleryDensities[i];
                appendOwnerDrawItem(pickerViewMenu, kTrayGalleryDensityFirst + i,
                                    density.label, density.columns == g_galleryColumns);
            }
        }
        appendOwnerDrawItem(pickerViewMenu, kTraySetHoneycomb,
                            L"Gallery: Honeycomb",
                            !g_carouselInterface && g_fullscreenGrid &&
                                g_hexagonGrid);
        appendDivider(pickerViewMenu);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselDeck, L"Carousel: Deck",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Deck);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarousel, L"Carousel: Cover Flow",
            g_carouselInterface &&
                g_carouselStyle == CarouselStyle::CoverFlow);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselFlow, L"Carousel: Curved Flow",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Flow);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselFan, L"Carousel: Fan",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Fan);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselStrip, L"Carousel: Strip",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Strip);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselCards, L"Carousel: Straight Cards",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Cards);
        appendOwnerDrawItem(
            pickerViewMenu, kTraySetCarouselSlant, L"Carousel: Slanted Cards",
            g_carouselInterface && g_carouselStyle == CarouselStyle::Slant);
    }

    HMENU transitionMenu = CreatePopupMenu();
    if (transitionMenu) {
        appendOwnerDrawItem(transitionMenu, kTrayTransitionNone, L"None",
                            g_transitionMode == -1);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionRandom, L"Random",
                            g_transitionMode == 8);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionFade, L"Fade",
                            g_transitionMode == 0);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionIris, L"Iris",
                            g_transitionMode == 1);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionSlide, L"Slide",
                            g_transitionMode == 2);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionZoom, L"Zoom",
                            g_transitionMode == 3);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionWipe, L"Wipe",
                            g_transitionMode == 4);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionDissolve,
                            L"Dissolve", g_transitionMode == 5);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionBlurFade,
                            L"Blur Fade", g_transitionMode == 6);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionSplitReveal,
                            L"Split Reveal", g_transitionMode == 7);
        appendOwnerDrawItem(transitionMenu, kTrayTransitionWave,
                            L"Wave", g_transitionMode == 9);
    }

    appendOwnerDrawItem(menu, kTrayOpen, L"Open wallpaper picker");
    if (pickerViewMenu) {
        appendSubmenuItem(menu, kTrayPickerViewMenu, L"Picker view",
                          pickerViewMenu);
    }
    appendDivider(menu);
    appendOwnerDrawItem(menu, kTrayPrevious, L"Previous wallpaper");
    appendOwnerDrawItem(menu, kTrayNext, L"Next wallpaper");
    appendOwnerDrawItem(menu, kTrayRandom, L"Random wallpaper");
    HMENU wallpaperTargetMenu = CreatePopupMenu();
    if (wallpaperTargetMenu) {
        appendOwnerDrawItem(
            wallpaperTargetMenu, kTrayTargetMonitorUnderCursor,
            L"Monitor under cursor",
            g_wallpaperTarget == WallpaperTarget::MonitorUnderCursor);
        appendOwnerDrawItem(wallpaperTargetMenu, kTrayTargetAllMonitors,
                            L"All monitors",
                            g_wallpaperTarget == WallpaperTarget::AllMonitors);
        appendOwnerDrawItem(wallpaperTargetMenu, kTrayTargetSpan,
                            L"Span across monitors",
                            g_wallpaperTarget == WallpaperTarget::Span);
    }

    HMENU wallpaperFitMenu = CreatePopupMenu();
    if (wallpaperFitMenu) {
        appendOwnerDrawItem(wallpaperFitMenu, kTrayFitFill, L"Fill",
                            g_wallpaperFit == WallpaperFit::Fill);
        appendOwnerDrawItem(wallpaperFitMenu, kTrayFitFit, L"Fit",
                            g_wallpaperFit == WallpaperFit::Fit);
        appendOwnerDrawItem(wallpaperFitMenu, kTrayFitStretch, L"Stretch",
                            g_wallpaperFit == WallpaperFit::Stretch);
        appendOwnerDrawItem(wallpaperFitMenu, kTrayFitTile, L"Tile",
                            g_wallpaperFit == WallpaperFit::Tile);
        appendOwnerDrawItem(wallpaperFitMenu, kTrayFitCenter, L"Center",
                            g_wallpaperFit == WallpaperFit::Center);
    }

    appendDivider(menu);
    appendOwnerDrawItem(menu, kTrayChooseFolder, L"Choose wallpaper folder");
    const DWORD folderAttributes = g_folder.empty()
        ? INVALID_FILE_ATTRIBUTES
        : GetFileAttributesW(g_folder.c_str());
    if (folderAttributes != INVALID_FILE_ATTRIBUTES &&
        (folderAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        appendOwnerDrawItem(menu, kTrayOpenFolder, L"Open wallpaper folder");
    }
    appendDivider(menu);
    if (wallpaperTargetMenu) {
        appendSubmenuItem(menu, kTrayWallpaperTargetMenu,
                          L"Wallpaper target", wallpaperTargetMenu);
    }
    if (wallpaperFitMenu) {
        appendSubmenuItem(menu, kTrayWallpaperFitMenu,
                          L"Wallpaper fit", wallpaperFitMenu);
    }
    HMENU backgroundMenu = CreatePopupMenu();
    if (backgroundMenu) {
        appendOwnerDrawItem(backgroundMenu, kTrayBackgroundPicture, L"Picture",
                            !g_slideshowEnabled);
        appendOwnerDrawItem(backgroundMenu, kTrayBackgroundSlideshow,
                            L"Slideshow", g_slideshowEnabled);
        if (g_slideshowEnabled) {
            appendDivider(backgroundMenu);
            for (UINT i = 0; i < std::size(kSlideshowIntervals); ++i) {
                appendOwnerDrawItem(backgroundMenu, kTraySlideshowIntervalFirst + i,
                                    kSlideshowIntervals[i].label, i == g_slideshowInterval);
            }
            appendOwnerDrawItem(backgroundMenu, kTraySlideshowShuffle, L"Shuffle",
                                g_slideshowShuffle);
        }
        appendSubmenuItem(menu, kTrayBackgroundModeMenu,
                          L"Wallpaper mode", backgroundMenu);
    }
    if (transitionMenu) {
        appendSubmenuItem(menu, kTrayTransitionMenu,
                          L"Wallpaper transition", transitionMenu);
    }
    appendDivider(menu);
    appendOwnerDrawItem(menu, kTrayOpenSettings, L"Open Windhawk settings");

    MENUINFO menuInfo{};
    menuInfo.cbSize = sizeof(menuInfo);
    menuInfo.fMask = MIM_BACKGROUND;
    menuInfo.hbrBack = g_backgroundBrush;
    SetMenuInfo(menu, &menuInfo);
    if (pickerViewMenu) SetMenuInfo(pickerViewMenu, &menuInfo);
    if (transitionMenu) SetMenuInfo(transitionMenu, &menuInfo);
    if (wallpaperTargetMenu) SetMenuInfo(wallpaperTargetMenu, &menuInfo);
    if (wallpaperFitMenu) SetMenuInfo(wallpaperFitMenu, &menuInfo);
    if (backgroundMenu) SetMenuInfo(backgroundMenu, &menuInfo);

    // Use the screen point supplied with the tray callback itself. The hidden
    // icons flyout may be repositioned by shell mods, so Shell_NotifyIconGetRect
    // is not reliable for locating an icon currently shown in that flyout.
    const UINT flags = TPM_RIGHTBUTTON | TPM_LEFTALIGN | TPM_TOPALIGN |
                       TPM_WORKAREA;

    SetForegroundWindow(hwnd);
    g_trayRootMenu = menu;
    g_trayMenuOwner = hwnd;
    g_trayMenuHighlightedItem = 0;
    TrackPopupMenuEx(menu, flags, callbackPoint.x, callbackPoint.y,
                     hwnd, nullptr);
    g_trayRootMenu = nullptr;
    g_trayMenuOwner = nullptr;
    g_trayMenuHighlightedItem = 0;
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
}

void ShowTrayMenu(HWND hwnd, POINT callbackPoint) {
    if (g_trayXamlReady && ShowTrayMenuXaml(hwnd, callbackPoint)) {
        return;
    }
    // Keep the known menu as a runtime fallback if XAML hosting is unavailable.
    ShowTrayMenuNative(hwnd, callbackPoint);
}

bool RecreateCompactBreadcrumbLabel(HWND parent) {
    if (!parent) {
        return false;
    }

    HWND replacement = CreateWindowExW(
        0, L"STATIC", L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS |
            SS_OWNERDRAW | SS_NOTIFY,
        16, 13, 528, 33, parent,
        (HMENU)(INT_PTR)kFolderLabelId, nullptr, nullptr);
    if (!replacement) {
        return false;
    }
    if (g_pickerFont) {
        SendMessageW(replacement, WM_SETFONT,
                     (WPARAM)g_pickerFont, TRUE);
    }
    SetWindowSubclass(replacement, BreadcrumbSubclassProc, 3,
                      (DWORD_PTR)parent);

    HWND previous = g_folderLabel;
    g_folderLabel = replacement;
    if (previous) {
        RemoveWindowSubclass(previous, BreadcrumbSubclassProc, 3);
        DestroyWindow(previous);
    }
    UpdateFolderLabel();
    return true;
}

// Picker window messages and lifecycle

LRESULT CALLBACK PickerProc(HWND hwnd, UINT message, WPARAM wParam,
                             LPARAM lParam) {
    switch (message) {
        case WM_INITMENUPOPUP:
            if (g_breadcrumbMenuDismissActive) {
                PostMessageW(hwnd, kApplyTrayMenuCorners, 0, 0);
            }
            break;
        case kApplyTrayMenuCorners:
            if (g_breadcrumbMenuDismissActive) ApplyBreadcrumbMenuCorners();
            return 0;
        case kGalleryClick: {
            if (g_breadcrumbMenuDismissActive || !IsWindowVisible(hwnd) ||
                g_quickEditActive ||
                (!g_carouselInterface && !g_fullscreenGrid)) return 0;
            const int target = static_cast<int>(lParam);
            if (target == kGalleryDismiss) {
                // The mouse hook has consumed both halves of this click.
                HidePickerWindow(hwnd);
            } else if (target == kGallerySearch) {
                SetSearchExpanded(true);
                Wh_Log(L"[GalleryClick] search focus=%d", GetFocus() == g_searchEdit);
            } else if (target >= 0 && static_cast<size_t>(target) < g_images.size()) {
                Wh_Log(L"[GalleryClick] apply image=%d", target);
                ApplyCanvasImage(target);
            }
            return 0;
        }
        case WM_CREATE: {
            Gdiplus::GdiplusStartupInput startupInput;
            if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &startupInput,
                                        nullptr) != Gdiplus::Ok) {
                g_gdiplusToken = 0;
            }
            g_pickerFont = CreatePickerFont(hwnd);
            UINT dpi = GetDpiForWindow(hwnd);
            if (!dpi) dpi = 96;
            g_loadingFont = CreateFontW(
                -MulDiv(18, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                L"Segoe Fluent Icons");
            g_breadcrumbIconFont = CreateFontW(
                -MulDiv(9, (int)dpi, 72), 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, VARIABLE_PITCH | FF_DONTCARE,
                L"Segoe Fluent Icons");
            g_controlPanel = CreateWindowExW(
                0, L"STATIC", L"",
                WS_CHILD | SS_OWNERDRAW | WS_CLIPSIBLINGS,
                0, 0, 1, 1, hwnd,
                (HMENU)(INT_PTR)kControlPanelId, nullptr, nullptr);
            if (g_controlPanel) {
                SetWindowSubclass(g_controlPanel,
                                  CarouselWheelSubclassProc, 6,
                                  (DWORD_PTR)hwnd);
            }
            g_folderLabel = CreateWindowExW(0, L"STATIC", L"",
                WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS |
                    SS_OWNERDRAW | SS_NOTIFY,
                16, 13, 528, 33, hwnd,
                (HMENU)(INT_PTR)kFolderLabelId, nullptr, nullptr);
            if (g_folderLabel && g_pickerFont) {
                SendMessageW(g_folderLabel, WM_SETFONT,
                             (WPARAM)g_pickerFont, TRUE);
            }
            if (g_folderLabel) {
                SetWindowSubclass(g_folderLabel, BreadcrumbSubclassProc, 3,
                                  (DWORD_PTR)hwnd);
            }
            g_searchEdit = CreateWindowExW(
                0, L"EDIT", L"",
                WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS |
                    ES_AUTOHSCROLL | ES_LEFT |
                    ES_NOHIDESEL,
                16 + 528 - kBreadcrumbSearchButtonWidth -
                    kBreadcrumbSearchEditWidth + kBreadcrumbSearchEditInset,
                20, kBreadcrumbSearchEditWidth - kBreadcrumbSearchEditInset - 5,
                24, hwnd,
                (HMENU)(INT_PTR)kSearchEditId, GetModuleHandleW(nullptr),
                nullptr);
            if (g_searchEdit) {
                if (g_pickerFont) {
                    SendMessageW(g_searchEdit, WM_SETFONT,
                                 (WPARAM)g_pickerFont, TRUE);
                }
                SendMessageW(g_searchEdit, EM_SETCUEBANNER, TRUE,
                             (LPARAM)L"");
                SendMessageW(g_searchEdit, EM_SETMARGINS,
                             EC_LEFTMARGIN | EC_RIGHTMARGIN,
                             MAKELONG(kSearchTextPadding,
                                      kSearchTextPadding));
                SetWindowTheme(g_searchEdit, L"", L"");
                SetWindowSubclass(g_searchEdit, SearchEditSubclassProc, 4,
                                  (DWORD_PTR)hwnd);
                ShowWindow(g_searchEdit, SW_HIDE);
            }
            g_breadcrumbSearchButtonRect = {498, 0, 528, 33};
            for (size_t slot = 0; slot < kMaxPageSize; ++slot) {
                const int x = 14 + (int)(slot % kGridColumns) * 132;
                const int y = 59 + (int)(slot / kGridColumns) * 82;
                // These button HWNDs are geometry/focus anchors for the
                // shared gallery canvas; the cards themselves are rendered
                // by the Direct2D surface. Keep the anchors hidden from their
                // first frame so they cannot flash as native buttons.
                g_tiles[slot] = CreateWindowExW(0, L"BUTTON", L"",
                    WS_CHILD | BS_OWNERDRAW, x, y,
                    kCompactThumbnailWidth, kCompactThumbnailHeight, hwnd,
                    (HMENU)(INT_PTR)(kFirstTileId + slot),
                    GetModuleHandleW(nullptr), nullptr);
                if (g_tiles[slot]) {
                    SetWindowSubclass(g_tiles[slot], TileSubclassProc, 1,
                                      (DWORD_PTR)hwnd);
                }
            }
            g_pageLabel = CreateWindowExW(0, L"STATIC", L"1 / 1",
                WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | SS_OWNERDRAW,
                16, 309, 528, kPickerFooterHeight,
                hwnd, (HMENU)(INT_PTR)kPageLabelId, nullptr, nullptr);
            if (g_pageLabel && g_pickerFont) {
                SendMessageW(g_pageLabel, WM_SETFONT,
                             (WPARAM)g_pickerFont, TRUE);
            }
            if (g_pageLabel) {
                SetWindowSubclass(g_pageLabel,
                                  CarouselWheelSubclassProc, 7,
                                  (DWORD_PTR)hwnd);
            }
            g_carouselView = CreateWindowExW(
                (g_fullscreenGrid || g_carouselInterface)
                    ? WS_EX_LAYERED : 0,
                L"STATIC", L"",
                WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS |
                    SS_OWNERDRAW | SS_NOTIFY,
                36, 78, 488, 240, hwnd,
                (HMENU)(INT_PTR)kCarouselViewId, nullptr, nullptr);
            if (g_carouselView) {
                SetWindowSubclass(g_carouselView, TileSubclassProc, 5,
                                  (DWORD_PTR)hwnd);
            }
            LayoutPickerChildren(hwnd);
            UpdateFolderLabel();
            if (!g_folder.empty()) {
                StartImageScan();
            } else {
                RefreshList();
            }
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == kCarouselViewId &&
                HIWORD(wParam) == STN_CLICKED) {
                POINT cursor{};
                if (g_carouselView && GetCursorPos(&cursor) &&
                    ScreenToClient(hwnd, &cursor)) {
                    ApplyCanvasImageAtPickerPoint(cursor);
                }
                return 0;
            }
            if (LOWORD(wParam) == kSearchEditId &&
                HIWORD(wParam) == EN_CHANGE) {
                UpdateSearchFromEdit();
                return 0;
            }
            switch (LOWORD(wParam)) {
                case kChooseFolder: {
                    if (g_transitionActive) {
                        return 0;
                    }
                    std::wstring folder;
                    if (PickFolder(hwnd, &folder)) {
                        g_folder = std::move(folder);
                        g_page = 0;
                        g_currentImage = -1;
                        PersistFolder();
                        StartImageScan();
                    }
                    return 0;
                }
            }
            if (LOWORD(wParam) >= kFirstTileId &&
                LOWORD(wParam) < kFirstTileId + g_pageSize) {
                const size_t slot = LOWORD(wParam) - kFirstTileId;
                const size_t image = GridImageIndexForSlot(slot);
                if (image < g_images.size()) {
                    SetFocus(g_tiles[slot]);
                    ApplyImageIndex((int)image);
                }
                return 0;
            }
            break;
        case WM_MEASUREITEM:
            if (MeasureBreadcrumbMenuItem(
                    hwnd, (MEASUREITEMSTRUCT*)lParam)) {
                return TRUE;
            }
            break;
        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT* item = (const DRAWITEMSTRUCT*)lParam;
            if (item && item->CtlType == ODT_MENU) {
                return DrawBreadcrumbMenuItem(item) ? TRUE : FALSE;
            }
            if (DrawCarouselView(item)) {
                return TRUE;
            }
            if (DrawControlPanel(item)) {
                return TRUE;
            }
            if (DrawPageLabel(item)) {
                return TRUE;
            }
            if (DrawBreadcrumb(item)) {
                return TRUE;
            }
            if (item && item->CtlType == ODT_BUTTON &&
                item->CtlID >= kFirstTileId &&
                item->CtlID < kFirstTileId + kMaxPageSize) {
                return TRUE;
            }
            break;
        }
        case WM_CTLCOLORSTATIC:
            SetTextColor((HDC)wParam,
                         GetDlgCtrlID((HWND)lParam) == kFolderLabelId
                             ? g_text
                             : g_muted);
            SetBkMode((HDC)wParam, TRANSPARENT);
            return (LRESULT)g_backgroundBrush;
        case WM_CTLCOLOREDIT: {
            SetTextColor((HDC)wParam, g_text);
            if (UsesFloatingPanelBackdrop()) {
                SetBkColor((HDC)wParam, g_pickerTransparencyKey);
                return (LRESULT)g_controlPanelBrush;
            }
            SetBkColor((HDC)wParam, PickerInteractiveSurfaceColor());
            return (LRESULT)g_searchBrush;
        }
        case WM_ERASEBKGND: {
            RECT client{};
            GetClientRect(hwnd, &client);
            FillRect((HDC)wParam, &client, g_backgroundBrush);
            return 1;
        }
        case WM_WINDOWPOSCHANGED: {
            const LRESULT result =
                DefWindowProcW(hwnd, message, wParam, lParam);
            // Compact Solid is not layered, but it still uses a rounded
            // region. Refresh the region whenever the picker is resized so
            // the initial pre-DPI dimensions cannot leave only one corner
            // rounded. Fullscreen surfaces stay square.
            const WINDOWPOS* windowPos =
                reinterpret_cast<const WINDOWPOS*>(lParam);
            if (hwnd == g_pickerWindow &&
                (!windowPos || !(windowPos->flags & SWP_NOSIZE))) {
                SetPickerRoundRegion(
                    hwnd, !g_fullscreenGrid &&
                              !UsesTransparentFullscreenGallery(),
                    kPickerSurfaceCornerDiameter);
            }
            PositionPickerBackdrop();
            if (g_quickEditActive) {
                PositionQuickEditShield(hwnd);
            }
            return result;
        }
        case WM_SHOWWINDOW:
            if (wParam) {
                PositionPickerBackdrop();
            } else {
                KillTimer(hwnd, kPickerViewTransitionTimer);
                g_pickerCanvasTransitionPhase =
                    PickerCanvasTransitionPhase::None;
                g_pickerCanvasOpacity = 1.0f;
                g_pickerSubviewEntranceActive = false;
                g_carouselStyleMorphActive = false;
                if (!g_carouselAnimationActive) {
                    KillTimer(hwnd, kCarouselAnimationTimer);
                }
                HidePickerBackdrop();
            }
            return 0;
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
            if (g_configuredTheme == L"system" || g_automaticTheme) {
                RefreshPickerAppearance(hwnd);
            }
            return 0;
        case WM_SETTINGCHANGE:
            if (g_configuredTheme == L"system" || g_automaticTheme) {
                RefreshPickerAppearance(hwnd);
            }
            break;
        case WM_TIMER:
            if (wParam == kCarouselDiagFinalizeTimer) {
                KillTimer(hwnd, kCarouselDiagFinalizeTimer);
                FinishCarouselMotionDiagnostics();
                return 0;
            }
            if (wParam == kPickerViewTransitionTimer) {
                const ULONGLONG now = GetTickCount64();
                const float linear = std::clamp(
                    (float)(now - g_pickerCanvasTransitionStarted) /
                        (float)std::max<ULONGLONG>(1,
                            g_pickerCanvasTransitionDurationMs),
                    0.0f, 1.0f);
                const float eased = linear * linear * (3.0f - 2.0f * linear);
                if (g_pickerCanvasTransitionPhase ==
                    PickerCanvasTransitionPhase::Exit) {
                    g_pickerCanvasOpacity =
                        g_pickerCanvasTransitionStartOpacity * (1.0f - eased);
                    if (linear >= 1.0f) {
                        const bool gridToGrid = !g_carouselInterface &&
                            g_pendingPickerView == L"grid";
                        g_pickerCanvasTransitionPhase = gridToGrid
                            ? PickerCanvasTransitionPhase::Enter
                            : PickerCanvasTransitionPhase::None;
                        g_pickerCanvasOpacity = gridToGrid ? 0.0f : 1.0f;
                        if (gridToGrid && g_carouselView) {
                            // Clear the old layered surface before moving it.
                            RedrawWindow(g_carouselView, nullptr, nullptr,
                                         RDW_INVALIDATE | RDW_UPDATENOW |
                                             RDW_NOERASE);
                        }
                        SetTrayPickerPresentation(
                            g_pendingPickerView, g_pendingPickerGridStyle,
                            g_pendingPickerGridLayout,
                            g_pendingPickerCarouselStyle,
                            g_pendingPickerRememberSubview);
                        StartPickerSubviewEntrance();
                        if (gridToGrid) {
                            if (g_pickerSubviewEntranceActive) {
                                g_pickerCanvasTransitionStarted =
                                    g_pickerSubviewEntranceStarted;
                                g_pickerCanvasTransitionDurationMs =
                                    kGridViewFadeInDurationMs;
                            } else {
                                // A timer failure must leave the new view visible.
                                g_pickerCanvasOpacity = 1.0f;
                                g_pickerCanvasTransitionPhase =
                                    PickerCanvasTransitionPhase::None;
                                KillTimer(hwnd, kPickerViewTransitionTimer);
                            }
                        }
                    }
                } else if (g_pickerCanvasTransitionPhase ==
                           PickerCanvasTransitionPhase::Enter) {
                    g_pickerCanvasOpacity = eased;
                    if (g_pickerSubviewEntranceActive &&
                        now - g_pickerSubviewEntranceStarted >=
                            g_pickerSubviewEntranceDurationMs) {
                        g_pickerSubviewEntranceActive = false;
                    }
                    if (linear >= 1.0f && !g_pickerSubviewEntranceActive &&
                        !g_floatingPanelEntranceActive) {
                        g_pickerCanvasTransitionPhase =
                            PickerCanvasTransitionPhase::None;
                        KillTimer(hwnd, kPickerViewTransitionTimer);
                    }
                } else if (g_pickerSubviewEntranceActive &&
                           now - g_pickerSubviewEntranceStarted >=
                               g_pickerSubviewEntranceDurationMs) {
                    g_pickerSubviewEntranceActive = false;
                    KillTimer(hwnd, kPickerViewTransitionTimer);
                }
                UpdateFloatingPanelEntrance(now);
                if (g_carouselView) {
                    InvalidateRect(g_carouselView, nullptr, FALSE);
                }
                if (g_controlPanel) InvalidateRect(g_controlPanel, nullptr, FALSE);
                if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                return 0;
            }
            if (wParam == kCarouselThumbnailFadeTimer) {
                const ULONGLONG now = GetTickCount64();
                if (now >= g_carouselThumbnailFadeDeadline) {
                    KillTimer(hwnd, kCarouselThumbnailFadeTimer);
                    g_carouselThumbnailFadeTimerActive = false;
                    g_carouselThumbnailFadeDeadline = 0;
                }
                if (g_carouselView) {
                    InvalidateRect(g_carouselView, nullptr, FALSE);
                }
                return 0;
            }
            if (wParam == kCarouselAnimationTimer) {
                KillTimer(hwnd, kCarouselDiagFinalizeTimer);
                BeginCarouselMotionDiagnostics();
                BeginCarouselMotionTick();
                const bool styleTransitionTick =
                    g_carouselStyleMorphActive ||
                    g_carouselGeometryAnimationActive;
                const ULONGLONG now = GetTickCount64();
                if (g_carouselAnimationActive) {
                    const double elapsed = g_carouselAnimationLastTick
                        ? (double)(now - g_carouselAnimationLastTick) / 1000.0
                        : 0.016;
                    const double dt = std::min(0.05, elapsed);
                    g_carouselAnimationLastTick = now;
                    const double difference =
                        g_carouselTargetPosition - g_carouselVisualPosition;
                    g_carouselVisualPosition += difference *
                        (1.0 - std::exp(-dt * 16.0));
                    if (std::abs(g_carouselTargetPosition -
                                 g_carouselVisualPosition) < 0.002) {
                        g_carouselAnimationActive = false;
                        g_carouselVisualPosition = g_carouselTargetPosition;
                        g_carouselAnimationLastTick = 0;
                    }
                }
                if (g_carouselStyleMorphActive &&
                    now - g_carouselStyleMorphStarted >=
                        kCarouselStyleMorphDurationMs) {
                    g_carouselStyleMorphActive = false;
                }
                bool geometryAnimationCompletedThisTick = false;
                if (g_carouselGeometryAnimationActive) {
                    const ULONGLONG elapsed = now >
                            g_carouselGeometryAnimationStarted
                        ? now - g_carouselGeometryAnimationStarted : 0;
                    const ULONGLONG duration =
                        g_carouselMorphCanvasRectsValid
                            ? kCarouselStyleMorphDurationMs
                            : kCarouselGeometryAnimationDurationMs;
                    const float linear = std::clamp(
                        (float)elapsed /
                            (float)duration,
                        0.0f, 1.0f);
                    const float eased = g_carouselMorphCanvasRectsValid
                        ? linear * linear * (3.0f - 2.0f * linear)
                        : 1.0f - std::pow(1.0f - linear, 3.0f);
                    CarouselWindowRects frame{};
                    for (size_t i = 0; i < frame.size(); ++i) {
                        const RECT& from = g_carouselGeometryStartRects[i];
                        const RECT& to = g_carouselGeometryTargetRects[i];
                        frame[i] = {
                            (LONG)std::lround(from.left +
                                (to.left - from.left) * eased),
                            (LONG)std::lround(from.top +
                                (to.top - from.top) * eased),
                            (LONG)std::lround(from.right +
                                (to.right - from.right) * eased),
                            (LONG)std::lround(from.bottom +
                                (to.bottom - from.bottom) * eased)};
                    }
                    if (linear >= 1.0f) {
                        // Commit the destination card layout and panel positions.
                        g_carouselGeometryAnimationActive = false;
                        ApplyCarouselWindowRects(
                            g_carouselGeometryTargetRects, true);
                        if (g_carouselMorphCanvasRectsValid) {
                            g_carouselStyleMorphActive = false;
                        }
                        g_carouselMorphCanvasRectsValid = false;
                        PositionPickerBackdrop();
                        geometryAnimationCompletedThisTick = true;
                    } else {
                        if (g_carouselMorphCanvasRectsValid) {
                            frame[0] = g_carouselMorphCanvasFromRect;
                        }
                        ApplyCarouselWindowRects(frame);
                        PositionPickerBackdrop();
                        UpdateCarouselGeometryDamage();
                    }
                }
                const bool motionSettled =
                    !g_carouselAnimationActive &&
                    !g_carouselStyleMorphActive &&
                    !g_carouselGeometryAnimationActive;
                if (motionSettled) {
                    KillTimer(hwnd, kCarouselAnimationTimer);
                }
                if (g_carouselView) {
                    if (g_carouselMotionDiag.active) {
                        ++g_carouselMotionDiag.carouselInvalidations;
                    }
                    // Render the animation frame before returning to the timer
                    // loop. Intermediate style frames are presented
                    // asynchronously; only the terminal frame is synchronized
                    // below so the new idle surface cannot trail it by a frame.
                    RedrawWindow(g_carouselView, nullptr, nullptr,
                                 RDW_INVALIDATE | RDW_UPDATENOW);
                    if (geometryAnimationCompletedThisTick) {
                        // On the terminal tick, publish the final carousel
                        // surface before repairing parent and panel damage.
                        // Earlier ticks retain dev.169's exact update order.
                        UpdateCarouselGeometryDamage();
                    }
                    if (!styleTransitionTick ||
                        geometryAnimationCompletedThisTick) {
                        auto& motionDiag = g_carouselMotionDiag;
                        LARGE_INTEGER syncStart{};
                        if (motionDiag.active) {
                            QueryPerformanceCounter(&syncStart);
                        }
                        DwmFlush();
                        if (motionDiag.active) {
                            LARGE_INTEGER syncEnd{};
                            QueryPerformanceCounter(&syncEnd);
                            const double waitMs = CarouselDiagElapsedMs(
                                syncStart, syncEnd);
                            ++motionDiag.compositorSyncCount;
                            motionDiag.compositorSyncTotalMs += waitMs;
                            motionDiag.compositorSyncMaxMs =
                                std::max(motionDiag.compositorSyncMaxMs,
                                         waitMs);
                        }
                    }
                }
                EndCarouselMotionTick();
                if (motionSettled && g_carouselMotionDiag.active) {
                    // Let the invalidated final frame paint before reporting
                    // the completed paint count and cadence.
                    if (!SetTimer(hwnd, kCarouselDiagFinalizeTimer, 80,
                                  nullptr)) {
                        FinishCarouselMotionDiagnostics();
                    }
                }
                return 0;
            }
            if (wParam == kGalleryBadgeTimer) {
                KillTimer(hwnd, kGalleryBadgeTimer);
                if (IsWindowVisible(hwnd) && g_carouselView) {
                    InvalidateRect(g_carouselView, nullptr, FALSE);
                }
                return 0;
            }
            if (wParam == kHoneycombFocusAnimationTimer) {
                if (!UsesHoneycombCanvas() ||
                    g_honeycombFocus.size() != g_images.size()) {
                    KillTimer(hwnd, kHoneycombFocusAnimationTimer);
                    g_honeycombFocusLastTick = 0;
                    return 0;
                }
                const ULONGLONG now = GetTickCount64();
                const double elapsed = g_honeycombFocusLastTick
                    ? (double)(now - g_honeycombFocusLastTick) / 1000.0
                    : 0.016;
                const double dt = std::min(0.05, elapsed);
                g_honeycombFocusLastTick = now;
                const float k = (float)(1.0 - std::exp(-dt * 16.0));
                bool animating = false;
                for (size_t image = 0; image < g_honeycombFocus.size();
                     ++image) {
                    const float goal = ((int)image == g_selectedImage ||
                                        (int)image == g_hoveredGridImage)
                                           ? 1.0f
                                           : 0.0f;
                    float& amount = g_honeycombFocus[image];
                    if (std::fabs(goal - amount) > 0.004f) {
                        amount += (goal - amount) * k;
                        animating = true;
                    } else {
                        amount = goal;
                    }
                }
                if (!animating) {
                    g_honeycombFocusLastTick = 0;
                    KillTimer(hwnd, kHoneycombFocusAnimationTimer);
                }
                if (g_carouselView) {
                    InvalidateRect(g_carouselView, nullptr, FALSE);
                }
                return 0;
            }
            if (wParam == kGridScrollAnimationTimer) {
                const ULONGLONG now = GetTickCount64();
                const double elapsed = g_gridScrollLastTick
                    ? (double)(now - g_gridScrollLastTick) / 1000.0
                    : 0.016;
                const double dt = std::min(0.05, elapsed);
                g_gridScrollLastTick = now;
                const double difference =
                    g_gridScrollTarget - g_gridScrollPosition;
                g_gridScrollPosition += difference *
                    (1.0 - std::exp(-dt * 7.0));
                if (std::abs(g_gridScrollTarget - g_gridScrollPosition) <
                    0.003) {
                    g_gridScrollPosition = g_gridScrollTarget;
                    g_gridScrollLastTick = 0;
                    KillTimer(hwnd, kGridScrollAnimationTimer);
                }
                const size_t step = std::max<size_t>(1, GridScrollStep());
                const long long rawBaseOffset = (long long)(
                    std::floor(g_gridScrollPosition / (double)step) * step);
                const size_t baseOffset =
                    NormalizeGridScrollOffset(rawBaseOffset);
                if (baseOffset != g_gridScrollOffset) {
                    g_gridScrollOffset = baseOffset;
                    g_page = g_gridScrollOffset /
                             std::max<size_t>(1, g_pageSize);
                    ScheduleThumbnailWindow();
                }
                if (g_carouselView) {
                    InvalidateRect(g_carouselView, nullptr, FALSE);
                }
                UpdateGridHover(HitTestGridCanvasAtCursor());
                return 0;
            }
            if (wParam == kSearchFilterTimer) {
                ApplyPendingSearch();
                return 0;
            }
            if (wParam == kBreadcrumbChevronAnimationTimer) {
                constexpr float animationStep = 12.0f;
                if (g_breadcrumbChevronAngle <
                    g_breadcrumbChevronTargetAngle) {
                    g_breadcrumbChevronAngle = std::min(
                        g_breadcrumbChevronAngle + animationStep,
                        g_breadcrumbChevronTargetAngle);
                } else if (g_breadcrumbChevronAngle >
                           g_breadcrumbChevronTargetAngle) {
                    g_breadcrumbChevronAngle = std::max(
                        g_breadcrumbChevronAngle - animationStep,
                        g_breadcrumbChevronTargetAngle);
                }
                if (g_folderLabel) {
                    InvalidateBreadcrumbSegment(
                        g_folderLabel, g_animatedBreadcrumbMenuSegment);
                    UpdateWindow(g_folderLabel);
                }
                if (g_breadcrumbChevronAngle ==
                    g_breadcrumbChevronTargetAngle) {
                    if (g_breadcrumbChevronTargetAngle == 0.0f &&
                        g_openBreadcrumbMenuSegment < 0) {
                        g_animatedBreadcrumbMenuSegment = -1;
                    }
                    KillTimer(hwnd, kBreadcrumbChevronAnimationTimer);
                }
                return 0;
            }
            if (wParam == kBreadcrumbMenuDismissTimer &&
                g_breadcrumbMenuDismissActive) {
                HWND menuWindow = FindWindowW(L"#32768", nullptr);
                RECT menuRect{};
                POINT cursor{};

                if (menuWindow && GetWindowRect(menuWindow, &menuRect) &&
                    GetCursorPos(&cursor)) {
                    InflateRect(&menuRect, 6, 6);

                    RECT triggerRect{
                        g_breadcrumbMenuDismissAnchor.x - 16,
                        g_breadcrumbMenuDismissAnchor.y - 16,
                        g_breadcrumbMenuDismissAnchor.x + 16,
                        g_breadcrumbMenuDismissAnchor.y + 16
                    };

                    const bool cursorInMenu = PtInRect(&menuRect, cursor) != 0;
                    const bool cursorAtTrigger =
                        PtInRect(&triggerRect, cursor) != 0;
                    if (cursorInMenu) {
                        g_breadcrumbMenuCursorEntered = true;
                        g_breadcrumbMenuOutsideSince = 0;
                    } else if (cursorAtTrigger) {
                        // Wait for the click's mouse-up hook to toggle closed.
                        // Closing on mouse-down lets that click's release be
                        // delivered to the breadcrumb as a second open click.
                        g_breadcrumbMenuOutsideSince = 0;
                    } else {
                        const ULONGLONG now = GetTickCount64();
                        if (!g_breadcrumbMenuOutsideSince) {
                            g_breadcrumbMenuOutsideSince = now;
                        } else if (now - g_breadcrumbMenuOutsideSince >= 180) {
                            EndMenu();
                        }
                    }
                }
                return 0;
            }
            break;
        case WM_MOUSEWHEEL:
            ScrollCollectionByWheel(
                -(double)GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA);
            return 0;
        case WM_SIZE:
            LayoutPickerChildren(hwnd);
            if (g_quickEditActive) {
                PositionQuickEditShield(hwnd);
            }
            return 0;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (HandlePickerUiHotkey((UINT)wParam)) {
                return 0;
            }
            if (wParam == VK_ESCAPE && g_quickEditActive) {
                TogglePickerQuickEdit();
                return 0;
            }
            if (g_quickEditActive) {
                return 0;
            }
            if (HandleSearchShortcut(wParam)) {
                return 0;
            }
            if (wParam == VK_TAB && g_searchEdit) {
                SetSearchExpanded(true);
                return 0;
            }
            if (wParam == VK_ESCAPE) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
                return 0;
            }
            if (HandlePickerKey((UINT)wParam)) {
                return 0;
            }
            break;
        case WM_KEYUP:
            if (wParam == VK_SPACE || wParam == VK_RETURN) {
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HWND activated = (HWND)lParam;
                if (!activated ||
                    GetAncestor(activated, GA_ROOTOWNER) != hwnd) {
                    PostMessageW(hwnd, WM_CLOSE, 0, 0);
                }
            }
            return 0;
        case WM_CLOSE:
            // TrackPopupMenuEx runs its own loop; end it before hiding the
            // picker so its native popup cannot remain stranded onscreen.
            if (g_breadcrumbMenuDismissActive) {
                g_pickerCloseAfterBreadcrumbMenu = true;
                EndMenu();
                return 0;
            }
            HidePickerWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_quickEditActive = false;
            g_quickEditDragging = false;
            if (g_quickEditOverlay) {
                DestroyWindow(g_quickEditOverlay);
                g_quickEditOverlay = nullptr;
            }
            if (g_quickEditFrameWindow) {
                DestroyWindow(g_quickEditFrameWindow);
                g_quickEditFrameWindow = nullptr;
            }
            g_quickEditShield = nullptr;
            if (g_breadcrumbMenuDismissActive) {
                EndMenu();
            }
            if (g_pickerInputShield) {
                DestroyWindow(g_pickerInputShield);
                g_pickerInputShield = nullptr;
            }
            if (g_pickerBackdropWindow) {
                DestroyWindow(g_pickerBackdropWindow);
                g_pickerBackdropWindow = nullptr;
            }
            if (g_controlPanelBackdropWindow) {
                DestroyWindow(g_controlPanelBackdropWindow);
                g_controlPanelBackdropWindow = nullptr;
            }
            if (g_statusPanelBackdropWindow) {
                DestroyWindow(g_statusPanelBackdropWindow);
                g_statusPanelBackdropWindow = nullptr;
            }
            if (g_controlPanelShadowWindow) {
                DestroyWindow(g_controlPanelShadowWindow);
                g_controlPanelShadowWindow = nullptr;
            }
            KillTimer(hwnd, kBreadcrumbMenuDismissTimer);
            KillTimer(hwnd, kBreadcrumbChevronAnimationTimer);
            KillTimer(hwnd, kSearchFilterTimer);
            KillTimer(hwnd, kCarouselAnimationTimer);
            KillTimer(hwnd, kCarouselThumbnailFadeTimer);
            KillTimer(hwnd, kGridScrollAnimationTimer);
            g_carouselThumbnailFadeTimerActive = false;
            g_carouselThumbnailFadeDeadline = 0;
            RemovePickerMouseHook();
            g_carouselAnimationActive = false;
            for (HWND tile : g_tiles) {
                if (tile) {
                    RemoveWindowSubclass(tile, TileSubclassProc, 1);
                }
            }
            if (g_carouselView) {
                RemoveWindowSubclass(g_carouselView, TileSubclassProc, 5);
                g_carouselView = nullptr;
            }
            if (g_folderLabel) {
                RemoveWindowSubclass(g_folderLabel, BreadcrumbSubclassProc, 3);
                g_folderLabel = nullptr;
            }
            if (g_controlPanel) {
                RemoveWindowSubclass(g_controlPanel,
                                     CarouselWheelSubclassProc, 6);
            }
            g_controlPanel = nullptr;
            if (g_searchEdit) {
                RemoveWindowSubclass(g_searchEdit, SearchEditSubclassProc, 4);
                g_searchEdit = nullptr;
            }
            if (g_pageLabel) {
                RemoveWindowSubclass(g_pageLabel,
                                     CarouselWheelSubclassProc, 7);
                g_pageLabel = nullptr;
            }
            if (g_breadcrumbMenuMouseHook) {
                UnhookWindowsHookEx(g_breadcrumbMenuMouseHook);
                g_breadcrumbMenuMouseHook = nullptr;
            }
            ClearThumbnailCache();
            DestroyPickerLayeredSurface();
            g_carouselWicFactory = nullptr;
            g_pickerD2DFactory = nullptr;
            if (g_carouselComInitialized) {
                CoUninitialize();
                g_carouselComInitialized = false;
            }
            if (g_pickerFont) {
                DeleteObject(g_pickerFont);
                g_pickerFont = nullptr;
            }
            if (g_loadingFont) {
                DeleteObject(g_loadingFont);
                g_loadingFont = nullptr;
            }
            if (g_breadcrumbIconFont) {
                DeleteObject(g_breadcrumbIconFont);
                g_breadcrumbIconFont = nullptr;
            }
            if (g_gdiplusToken) {
                Gdiplus::GdiplusShutdown(g_gdiplusToken);
                g_gdiplusToken = 0;
            }
            g_pickerWindow = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// Background workers and Windhawk lifecycle

void StopBackgroundPosting() {
    AcquireSRWLockExclusive(&g_backgroundPostLock);
    g_shuttingDown.store(true);
    ReleaseSRWLockExclusive(&g_backgroundPostLock);
}

void FreeQueuedBackgroundResults(HWND window) {
    MSG queued{};
    while (PeekMessageW(&queued, window, kImageListReady,
                        kThumbnailPageReady, PM_REMOVE)) {
        if (queued.message == kImageListReady) {
            delete (ImageScanResult*)queued.lParam;
        } else if (queued.message == kThumbnailPageReady) {
            FreeThumbnailPageResult((ThumbnailPageResult*)queued.lParam);
        }
    }
}

LRESULT CALLBACK HostProc(HWND hwnd, UINT message, WPARAM wParam,
                          LPARAM lParam) {
    if (g_taskbarCreatedMessage && message == g_taskbarCreatedMessage) {
        AddTrayIcon(hwnd);
        return 0;
    }

    switch (message) {
        case WM_INITMENUPOPUP:
            // The menu's #32768 window may not exist yet when its owner-draw
            // rows are first measured. Post the corner update so it runs once
            // TrackPopupMenu has created and shown the popup.
            PostMessageW(hwnd, kApplyTrayMenuCorners, 0, 0);
            break;
        case kApplyTrayMenuCorners:
            ApplyBreadcrumbMenuCorners();
            return 0;
        case kTrayXamlMenuClosed:
            KillTimer(hwnd, kTrayFlyoutThemeTimer);
            RemoveTrayXamlMenuMouseHook();
            ShowWindow(hwnd, SW_HIDE);
            g_trayXamlFlyout = nullptr;
            g_trayThemedPopupIdentities.clear();
            if (g_pendingTrayGalleryCommand) {
                const UINT command = g_pendingTrayGalleryCommand;
                g_pendingTrayGalleryCommand = 0;
                if (!g_shuttingDown.load()) {
                    PostMessageW(hwnd, WM_COMMAND, command, 0);
                }
            }
            return 0;
        case kDismissTrayXamlMenu:
            if (g_trayXamlFlyout) {
                try {
                    g_trayXamlFlyout.Hide();
                } catch (...) {
                    ShowWindow(hwnd, SW_HIDE);
                }
            }
            return 0;
        case kRefreshTrayMenuChevron:
            EnumThreadWindows(GetCurrentThreadId(),
                              RefreshTrayMenuChevronOnThreadWindow, 0);
            return 0;
        case WM_MENUSELECT:
            // Repaint the Fluent chevron after the menu manager updates the
            // native arrow for a newly highlighted submenu row.
            if (g_trayRootMenu && IsMenu(g_trayRootMenu)) {
                PostMessageW(hwnd, kRefreshTrayMenuChevron, 0, 0);
            }
            break;
        case WM_TIMER:
            if (wParam == kWallpaperSlideshowTimer) {
                if (!g_slideshowEnabled || !g_slideshowDeadline ||
                    GetTickCount64() < g_slideshowDeadline) return 0;
                RestartSlideshowCountdown();
                if (g_transitionActive || g_imageScanInProgress) return 0;
                if (g_images.empty()) {
                    if (!g_folder.empty()) StartImageScan();
                    return 0;
                }

                const int count = static_cast<int>(g_images.size());
                const int current = g_currentImage >= 0 && g_currentImage < count
                    ? g_currentImage : -1;
                int next = (current + 1) % count;
                if (g_slideshowShuffle && count > 1) {
                    static std::mt19937 random(std::random_device{}());
                    std::uniform_int_distribution<int> pick(
                        0, current >= 0 ? count - 2 : count - 1);
                    next = pick(random);
                    if (current >= 0 && next >= current) ++next;
                }
                if (next != current) StartWallpaperChange(next);
                return 0;
            }
            if (wParam == kTrayRetryTimer) {
                AddTrayIcon(hwnd);
                return 0;
            }
            if (wParam == kTrayFlyoutThemeTimer) {
                if (!g_trayXamlFlyout || !g_trayXamlFlyout.IsOpen()) {
                    KillTimer(hwnd, kTrayFlyoutThemeTimer);
                } else {
                    RefreshOpenTrayXamlPopupThemes();
                }
                return 0;
            }
            break;
        case kImageListReady: {
            std::unique_ptr<ImageScanResult> result(
                (ImageScanResult*)lParam);
            if (result->generation == g_folderGeneration.load()) {
                g_imageScanInProgress = false;
                g_folderUnavailable = result->folderUnavailable;
                g_images = std::move(result->images);
                g_page = 0;
                g_selectedImage = g_images.empty() ? -1 : 0;
                g_currentImage = -1;
                if (!g_lastSelectedPath.empty()) {
                    for (size_t i = 0; i < g_images.size(); ++i) {
                        if (CompareStringOrdinal(g_images[i].c_str(), -1,
                                                 g_lastSelectedPath.c_str(), -1,
                                                 TRUE) == CSTR_EQUAL) {
                            g_selectedImage = (int)i;
                            g_currentImage = (int)i;
                            g_page = PageForImageIndex(i);
                            break;
                        }
                    }
                }
                RebuildSearchResults(false);
            }
            return 0;
        }
        case kThumbnailPageReady: {
            std::unique_ptr<ThumbnailPageResult> result(
                (ThumbnailPageResult*)lParam);
            g_pendingThumbnailPages.erase(
                std::remove_if(
                    g_pendingThumbnailPages.begin(),
                    g_pendingThumbnailPages.end(),
                    [&](const PendingThumbnailPage& pending) {
                        return pending.generation == result->generation &&
                               pending.page == result->page;
                    }),
                g_pendingThumbnailPages.end());

            const std::vector<size_t> desired = DesiredThumbnailPages();
            if (result->generation == g_folderGeneration.load() &&
                IsPageInList(desired, result->page)) {
                for (auto it = g_thumbnailCache.begin();
                     it != g_thumbnailCache.end(); ++it) {
                    if (it->page == result->page) {
                        DestroyCachedPage(*it);
                        g_thumbnailCache.erase(it);
                        break;
                    }
                }
                g_thumbnailCache.push_back(
                    {result->page, std::move(result->bitmaps),
                     std::move(result->metadata), {}, {}});
                InvalidateVisibleThumbnailPage(result->page);
                ScheduleThumbnailWindow();
            } else {
                FreeThumbnailPageResult(result.release());
                ScheduleThumbnailWindow();
            }
            return 0;
        }
        case kWallpaperChangeDone:
            g_transitionActive = false;
            if (lParam && !g_transitionCurrentSuperseded &&
                (int)wParam >= 0 && (size_t)wParam < g_images.size() &&
                g_images[(size_t)wParam] == g_transitionPath) {
                g_currentImage = (int)wParam;
                for (HWND tile : g_tiles) {
                    if (tile) {
                        InvalidateRect(tile, nullptr, FALSE);
                    }
                }
            }
            g_transitionCurrentSuperseded = false;
            {
                const auto latest = ReadWallpaperRequest();
                const bool superseded = !latest.path.empty() &&
                    (int)wParam >= 0 && (size_t)wParam < g_images.size() &&
                    latest.path != g_images[(size_t)wParam];
                const int latestIndex = latest.imageIndex;
                g_transitionPath.clear();
                if (superseded && latestIndex >= 0 &&
                    latestIndex < (int)g_images.size()) {
                    StartWallpaperChange(latestIndex);
                }
            }
            return 0;
        case kReloadSettings:
        {
            const std::wstring previousFolder = g_folder;
            const std::wstring previousTheme = g_configuredTheme;
            const bool previousAutomaticTheme = g_automaticTheme;
            const std::wstring previousMaterial = g_configuredMaterial;
            const std::wstring previousControlMaterial =
                g_configuredControlMaterial;
            const bool previousFullscreenGrid = g_fullscreenGrid;
            const bool previousCarouselInterface = g_carouselInterface;
            const CarouselStyle previousCarouselStyle = g_carouselStyle;
            const bool previousHexagonGrid = g_hexagonGrid;
            const std::wstring previousCarouselPosition = g_carouselPosition;
            const bool previousFloatingControlPanel =
                g_floatingControlPanel;
            const std::wstring previousFloatingPanelStyle =
                g_floatingPanelStyle;
            g_trayPickerViewOverride.clear();
            g_trayGridStyleOverride.clear();
            g_trayGridLayoutOverride.clear();
            g_trayGalleryDensityOverride.clear();
            g_pendingTrayGalleryCommand = 0;
            g_trayCarouselStyleOverride.clear();
            g_trayTransitionOverride = -2;
            g_trayWallpaperTargetOverride = -1;
            g_trayWallpaperFitOverride = -1;
            g_trayBackgroundModeOverride = -1;
            g_traySlideshowIntervalOverride = -1;
            g_traySlideshowShuffleOverride = -1;
            g_pickerCycleStateInitialized = false;
            LoadSettings();
            EnsurePickerCycleStateInitialized();
            RememberActivePickerSubview();
            SetPickerCanvasLayered(g_fullscreenGrid || g_carouselInterface);
            UpdatePickerMouseHook();
            const bool returningToCompactGrid = previousFullscreenGrid &&
                !g_fullscreenGrid && !g_carouselInterface;
            if (returningToCompactGrid && g_pickerWindow) {
                // Recreate the owner-drawn breadcrumb on this view transition.
                // Reusing the hidden fullscreen child can leave it blank until
                // the whole mod window is recreated, even after invalidation.
                RecreateCompactBreadcrumbLabel(g_pickerWindow);
            }
            const bool folderChanged =
                CompareStringOrdinal(previousFolder.c_str(), -1,
                                     g_folder.c_str(), -1, TRUE) !=
                CSTR_EQUAL;
            const bool appearanceChanged =
                previousTheme != g_configuredTheme ||
                previousAutomaticTheme != g_automaticTheme ||
                previousMaterial != g_configuredMaterial ||
                previousControlMaterial != g_configuredControlMaterial ||
                previousFullscreenGrid != g_fullscreenGrid ||
                previousCarouselInterface != g_carouselInterface ||
                previousCarouselStyle != g_carouselStyle ||
                previousHexagonGrid != g_hexagonGrid ||
                previousCarouselPosition != g_carouselPosition ||
                previousFloatingControlPanel != g_floatingControlPanel ||
                previousFloatingPanelStyle != g_floatingPanelStyle;
            if (g_carouselInterface &&
                (previousCarouselInterface != g_carouselInterface ||
                 previousCarouselStyle != g_carouselStyle)) {
                ResetCarouselPosition();
            }
            if (appearanceChanged) {
                RefreshPickerAppearance(g_pickerWindow);
            }
            if (g_pickerWindow && IsWindowVisible(g_pickerWindow)) {
                PositionPickerWindow(nullptr);
                // WM_SIZE handles the resize, and this pass also covers
                // same-size settings changes. Child invalidation is
                // asynchronous so it coalesces with the resize paint.
                LayoutPickerChildren(g_pickerWindow);
            }
            if (!RegisterPickerHotkey(hwnd)) {
                Wh_Log(L"RegisterHotKey failed after settings change");
            }
            RestartSlideshowCountdown();
            if (folderChanged || (g_slideshowEnabled && !g_folder.empty() &&
                                  g_images.empty() && !g_imageScanInProgress)) {
                StartImageScan();
            } else if (g_pickerWindow) {
                // Interface, appearance, and hotkey changes do not require
                // rescanning the folder. Preserve the current selection and
                // thumbnail cache, then repaint using the new layout.
                RefreshList();
            }
            return 0;
        }
        case WM_HOTKEY:
            if (wParam == kHotkeyId) {
                TogglePicker();
            } else if (wParam == kNextWallpaperHotkeyId) {
                StepImage(1);
            } else if (wParam == kPreviousWallpaperHotkeyId) {
                StepImage(-1);
            } else if (wParam == kRandomWallpaperHotkeyId) {
                StepRandomImage();
            }
            return 0;
        case kTrayCallback:
            if (LOWORD(lParam) == WM_LBUTTONUP ||
                LOWORD(lParam) == WM_LBUTTONDBLCLK) {
                TogglePicker();
            } else if (LOWORD(lParam) == WM_RBUTTONUP) {
                // With NOTIFYICON_VERSION_4 the callback's wParam contains
                // the screen coordinates at which the icon was right-clicked.
                const POINT clickPoint{
                    (SHORT)LOWORD(wParam), (SHORT)HIWORD(wParam)};
                ShowTrayMenu(hwnd, clickPoint);
            }
            return 0;
        case WM_MEASUREITEM:
            if (MeasureBreadcrumbMenuItem(hwnd,
                                          (MEASUREITEMSTRUCT*)lParam)) {
                return TRUE;
            }
            break;
        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT* item = (const DRAWITEMSTRUCT*)lParam;
            if (item && item->CtlType == ODT_MENU &&
                DrawBreadcrumbMenuItem(item)) {
                if (item->itemID == kTrayPickerViewMenu ||
                    item->itemID == kTrayTransitionMenu ||
                    item->itemID == kTrayWallpaperTargetMenu ||
                    item->itemID == kTrayWallpaperFitMenu ||
        item->itemID == kTrayBackgroundModeMenu) {
                    // WM_DRAWITEM is sent before the system redraws its
                    // submenu arrow. Queue the custom overlay until after
                    // that native paint completes.
                    PostMessageW(hwnd, kRefreshTrayMenuChevron, 0, 0);
                }
                return TRUE;
            }
            break;
        }
        case WM_COMMAND: {
            const UINT command = LOWORD(wParam);
            if (command >= kTrayGalleryDensityFirst &&
                command < kTrayGalleryDensityFirst + std::size(kGalleryDensities)) {
                const auto& density = kGalleryDensities[command - kTrayGalleryDensityFirst];
                g_trayGalleryDensityOverride = density.key;
                g_galleryColumns = density.columns;
                g_galleryRows = density.rows;
                if (g_carouselInterface || !g_fullscreenGrid || g_hexagonGrid) {
                    SetTrayPickerPresentation(L"grid", L"grid", L"fullscreen", L"");
                } else if (g_pickerWindow && IsWindowVisible(g_pickerWindow)) {
                    LayoutPickerChildren(g_pickerWindow);
                } else {
                    ShowPicker();
                }
                if (g_pickerWindow && IsWindowVisible(g_pickerWindow)) {
                    SetForegroundWindow(g_pickerWindow);
                    SetFocus(g_carouselView && IsWindowVisible(g_carouselView)
                                 ? g_carouselView : g_pickerWindow);
                }
                return 0;
            }
            if (command >= kTraySlideshowIntervalFirst &&
                command < kTraySlideshowIntervalFirst + std::size(kSlideshowIntervals)) {
                g_slideshowInterval = command - kTraySlideshowIntervalFirst;
                g_traySlideshowIntervalOverride = static_cast<int>(g_slideshowInterval);
                RestartSlideshowCountdown();
                return 0;
            }
            switch (command) {
                case kTrayBackgroundPicture:
                case kTrayBackgroundSlideshow:
                    g_slideshowEnabled = command == kTrayBackgroundSlideshow;
                    g_trayBackgroundModeOverride = g_slideshowEnabled;
                    RestartSlideshowCountdown();
                    if (g_slideshowEnabled && !g_folder.empty() &&
                        g_images.empty() && !g_imageScanInProgress) {
                        StartImageScan();
                    }
                    return 0;
                case kTraySlideshowShuffle:
                    g_slideshowShuffle = !g_slideshowShuffle;
                    g_traySlideshowShuffleOverride = g_slideshowShuffle;
                    RestartSlideshowCountdown();
                    return 0;
                case kTrayOpen:
                    ShowPicker();
                    return 0;
                case kTrayPrevious:
                    StepImage(-1);
                    return 0;
                case kTrayNext:
                    StepImage(1);
                    return 0;
                case kTrayRandom:
                    StepRandomImage();
                    return 0;
                case kTraySetGrid:
                    if (g_pickerWindow && IsWindowVisible(g_pickerWindow) &&
                        !g_carouselInterface && g_fullscreenGrid) {
                        BeginPickerCanvasTransition(
                            L"grid", L"grid", L"compact", L"", true);
                    } else {
                        SetTrayPickerPresentation(
                            L"grid", L"grid", L"compact", L"");
                    }
                    return 0;
                case kTraySetFullscreenGrid:
                    if (g_pickerWindow && IsWindowVisible(g_pickerWindow) &&
                        !g_carouselInterface && (!g_fullscreenGrid || g_hexagonGrid)) {
                        BeginPickerCanvasTransition(
                            L"grid", L"grid", L"fullscreen", L"", true);
                    } else {
                        SetTrayPickerPresentation(
                            L"grid", L"grid", L"fullscreen", L"");
                    }
                    return 0;
                case kTraySetHoneycomb:
                    if (g_pickerWindow && IsWindowVisible(g_pickerWindow) &&
                        !g_carouselInterface && !g_hexagonGrid) {
                        BeginPickerCanvasTransition(
                            L"grid", L"hexagons", L"fullscreen", L"", true);
                    } else {
                        SetTrayPickerPresentation(
                            L"grid", L"hexagons", L"fullscreen", L"");
                    }
                    return 0;
                case kTraySetCarousel:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"cover-flow");
                    return 0;
                case kTraySetCarouselDeck:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"deck");
                    return 0;
                case kTraySetCarouselFlow:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"flow");
                    return 0;
                case kTraySetCarouselStrip:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"strip");
                    return 0;
                case kTraySetCarouselFan:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"fan");
                    return 0;
                case kTraySetCarouselSlant:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"slant");
                    return 0;
                case kTraySetCarouselCards:
                    SetTrayPickerPresentation(L"carousel", L"", L"",
                                              L"cards");
                    return 0;
                case kTrayTransitionNone:
                    g_trayTransitionOverride = -1;
                    g_transitionMode = -1;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionRandom:
                    g_trayTransitionOverride = 8;
                    g_transitionMode = 8;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionFade:
                    g_trayTransitionOverride = 0;
                    g_transitionMode = 0;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionIris:
                    g_trayTransitionOverride = 1;
                    g_transitionMode = 1;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionSlide:
                    g_trayTransitionOverride = 2;
                    g_transitionMode = 2;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionZoom:
                    g_trayTransitionOverride = 3;
                    g_transitionMode = 3;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionWipe:
                    g_trayTransitionOverride = 4;
                    g_transitionMode = 4;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionDissolve:
                    g_trayTransitionOverride = 5;
                    g_transitionMode = 5;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionBlurFade:
                    g_trayTransitionOverride = 6;
                    g_transitionMode = 6;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionWave:
                    g_transitionMode = 9;
                    g_trayTransitionOverride = g_transitionMode;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTransitionSplitReveal:
                    g_trayTransitionOverride = 7;
                    g_transitionMode = 7;
                    if (g_pageLabel) InvalidateRect(g_pageLabel, nullptr, FALSE);
                    return 0;
                case kTrayTargetMonitorUnderCursor:
                    g_trayWallpaperTargetOverride =
                        (int)WallpaperTarget::MonitorUnderCursor;
                    g_wallpaperTarget = WallpaperTarget::MonitorUnderCursor;
                    return 0;
                case kTrayTargetAllMonitors:
                    g_trayWallpaperTargetOverride =
                        (int)WallpaperTarget::AllMonitors;
                    g_wallpaperTarget = WallpaperTarget::AllMonitors;
                    return 0;
                case kTrayTargetSpan:
                    g_trayWallpaperTargetOverride =
                        (int)WallpaperTarget::Span;
                    g_wallpaperTarget = WallpaperTarget::Span;
                    return 0;
                case kTrayFitFill:
                    g_trayWallpaperFitOverride = (int)WallpaperFit::Fill;
                    g_wallpaperFit = WallpaperFit::Fill;
                    return 0;
                case kTrayFitFit:
                    g_trayWallpaperFitOverride = (int)WallpaperFit::Fit;
                    g_wallpaperFit = WallpaperFit::Fit;
                    return 0;
                case kTrayFitStretch:
                    g_trayWallpaperFitOverride =
                        (int)WallpaperFit::Stretch;
                    g_wallpaperFit = WallpaperFit::Stretch;
                    return 0;
                case kTrayFitTile:
                    g_trayWallpaperFitOverride = (int)WallpaperFit::Tile;
                    g_wallpaperFit = WallpaperFit::Tile;
                    return 0;
                case kTrayFitCenter:
                    g_trayWallpaperFitOverride = (int)WallpaperFit::Center;
                    g_wallpaperFit = WallpaperFit::Center;
                    return 0;
                case kTrayOpenSettings:
                    ShellExecuteW(hwnd, L"open",
                                  L"windhawk://home",
                                  nullptr, nullptr, SW_SHOWNORMAL);
                    return 0;
                case kTrayChooseFolder: {
                    if (g_transitionActive) {
                        return 0;
                    }
                    std::wstring folder;
                    if (PickFolder(hwnd, &folder)) {
                        g_folder = std::move(folder);
                        g_page = 0;
                        g_currentImage = -1;
                        PersistFolder();
                        StartImageScan();
                        ShowPicker();
                    }
                    return 0;
                }
                case kTrayOpenFolder:
                    if (!g_folder.empty()) {
                        ShellExecuteW(hwnd, L"open", g_folder.c_str(),
                                      nullptr, nullptr, SW_SHOWNORMAL);
                    }
                    return 0;
            }
            break;
        }
        case WM_DESTROY:
            StopBackgroundPosting();
            KillTimer(hwnd, kTrayFlyoutThemeTimer);
            RemoveTrayXamlMenuMouseHook();
            UnregisterHotKey(hwnd, kHotkeyId);
            Shell_NotifyIconW(NIM_DELETE, &g_notifyIcon);
            NOTIFYICONDATA guidIdentity{};
            guidIdentity.cbSize = sizeof(guidIdentity);
            guidIdentity.hWnd = hwnd;
            guidIdentity.uID = kTrayIconId;
            guidIdentity.guidItem = kTrayIconGuid;
            guidIdentity.uFlags = NIF_GUID;
            Shell_NotifyIconW(NIM_DELETE, &guidIdentity);
            NOTIFYICONDATA legacyIdentity{};
            legacyIdentity.cbSize = sizeof(legacyIdentity);
            legacyIdentity.hWnd = hwnd;
            legacyIdentity.uID = kTrayIconId;
            Shell_NotifyIconW(NIM_DELETE, &legacyIdentity);
            if (g_trayIcon) {
                DestroyIcon(g_trayIcon);
                g_trayIcon = nullptr;
            }
            if (g_pickerWindow) {
                DestroyWindow(g_pickerWindow);
            }
            FreeQueuedBackgroundResults(hwnd);
            g_hostWindow = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI UiThreadProc(void*) {
    bool winrtApartmentInitialized = false;
    try {
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        winrtApartmentInitialized = true;
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Unable to initialize the UI thread apartment: 0x%08X",
               static_cast<unsigned>(error.code()));
    }

    // Keep the fixed-layout picker in 96-DPI logical coordinates. Windows
    // scales this UI for the monitor that displays it, avoiding clipped text
    // and mismatched child sizes on high-DPI and mixed-DPI desktops.
    if (!SetThreadDpiAwarenessContext(
            DPI_AWARENESS_CONTEXT_UNAWARE_GDISCALED)) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_UNAWARE);
    }

    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&controls);
    ApplyPickerThemeColors();
    g_backgroundBrush = CreateSolidBrush(g_background);
    g_searchBrush = CreateSolidBrush(PickerInteractiveSurfaceColor());
    g_controlPanelBrush = CreateSolidBrush(ControlPanelFillColor());
    WNDCLASSEXW hostClass{sizeof(hostClass)};
    hostClass.lpfnWndProc = HostProc;
    hostClass.hInstance = GetModuleHandleW(nullptr);
    hostClass.lpszClassName = L"SimpleWallpaperSwitcherHost";
    RegisterClassExW(&hostClass);
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSEXW pickerClass{sizeof(pickerClass)};
    pickerClass.lpfnWndProc = PickerProc;
    // CS_DROPSHADOW is applied when the picker HWND is created and remains
    // as a rectangular shadow even if the class style is changed later.
    // Floating panels render their own rounded shadow, so omit the class
    // shadow from the start for those layouts.
    pickerClass.style = HasFloatingControlPanel() ? 0 : CS_DROPSHADOW;
    pickerClass.hInstance = GetModuleHandleW(nullptr);
    pickerClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    pickerClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    pickerClass.lpszClassName = kWindowClass;
    RegisterClassExW(&pickerClass);

    WNDCLASSEXW backdropClass{sizeof(backdropClass)};
    backdropClass.lpfnWndProc = PickerBackdropProc;
    backdropClass.hInstance = GetModuleHandleW(nullptr);
    backdropClass.lpszClassName = kBackdropWindowClass;
    RegisterClassExW(&backdropClass);

    WNDCLASSEXW quickEditOverlayClass{sizeof(quickEditOverlayClass)};
    quickEditOverlayClass.lpfnWndProc = QuickEditOverlayProc;
    quickEditOverlayClass.hInstance = GetModuleHandleW(nullptr);
    quickEditOverlayClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    quickEditOverlayClass.lpszClassName = kQuickEditOverlayClass;
    RegisterClassExW(&quickEditOverlayClass);

    WNDCLASSEXW quickEditShieldClass{sizeof(quickEditShieldClass)};
    quickEditShieldClass.lpfnWndProc = QuickEditShieldProc;
    quickEditShieldClass.hInstance = GetModuleHandleW(nullptr);
    quickEditShieldClass.hCursor = LoadCursor(nullptr, IDC_SIZEALL);
    quickEditShieldClass.lpszClassName = kQuickEditShieldClass;
    RegisterClassExW(&quickEditShieldClass);

    WNDCLASSEXW quickEditFrameClass{sizeof(quickEditFrameClass)};
    quickEditFrameClass.lpfnWndProc = QuickEditFrameProc;
    quickEditFrameClass.hInstance = GetModuleHandleW(nullptr);
    quickEditFrameClass.lpszClassName = kQuickEditFrameClass;
    RegisterClassExW(&quickEditFrameClass);

    g_hostWindow = CreateWindowExW(WS_EX_TOOLWINDOW,
        hostClass.lpszClassName, L"", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, hostClass.hInstance, nullptr);
    if (g_hostWindow) {
        if (!InitializeTrayXamlMenu(g_hostWindow)) {
            Wh_Log(L"Using the native tray menu fallback");
        }
        g_pickerWindow = CreateWindowExW(WS_EX_TOOLWINDOW,
            kWindowClass, L"Simple Wallpaper Switcher",
            WS_POPUP | WS_CLIPCHILDREN,
            CW_USEDEFAULT, CW_USEDEFAULT, 560, kCompactPickerHeight, nullptr, nullptr,
            pickerClass.hInstance, nullptr);
        if (g_pickerWindow) {
            g_pickerInputShield = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
                kBackdropWindowClass, L"", WS_POPUP,
                0, 0, 1, 1, nullptr, nullptr, pickerClass.hInstance, nullptr);
            // A nonzero alpha keeps the shield hit-testable in transparent
            // gaps while adding only a 1/255 tint behind the picker.
            if (g_pickerInputShield &&
                !SetLayeredWindowAttributes(g_pickerInputShield, 0, 1, LWA_ALPHA)) {
                DestroyWindow(g_pickerInputShield);
                g_pickerInputShield = nullptr;
            }
            g_pickerBackdropWindow = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kBackdropWindowClass, L"", WS_POPUP,
                CW_USEDEFAULT, CW_USEDEFAULT, 1, 1, nullptr, nullptr,
                pickerClass.hInstance, nullptr);
            if (g_pickerBackdropWindow) {
                const COLORREF noBorder = 0xfffffffeu;
                DwmSetWindowAttribute(
                    g_pickerBackdropWindow,
                    static_cast<DWMWINDOWATTRIBUTE>(34),
                    &noBorder, sizeof(noBorder));
            }
            g_controlPanelBackdropWindow = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kBackdropWindowClass, L"", WS_POPUP,
                CW_USEDEFAULT, CW_USEDEFAULT, 1, 1, nullptr, nullptr,
                pickerClass.hInstance, nullptr);
            if (g_controlPanelBackdropWindow) {
                const COLORREF noBorder = 0xfffffffeu;
                DwmSetWindowAttribute(
                    g_controlPanelBackdropWindow,
                    static_cast<DWMWINDOWATTRIBUTE>(34),
                    &noBorder, sizeof(noBorder));
            }
            g_statusPanelBackdropWindow = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kBackdropWindowClass, L"", WS_POPUP,
                CW_USEDEFAULT, CW_USEDEFAULT, 1, 1, nullptr, nullptr,
                pickerClass.hInstance, nullptr);
            if (g_statusPanelBackdropWindow) {
                const COLORREF noBorder = 0xfffffffeu;
                DwmSetWindowAttribute(
                    g_statusPanelBackdropWindow,
                    static_cast<DWMWINDOWATTRIBUTE>(34),
                    &noBorder, sizeof(noBorder));
            }
            g_controlPanelShadowWindow = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                    WS_EX_TRANSPARENT,
                kBackdropWindowClass, L"",
                WS_CHILD | WS_CLIPSIBLINGS,
                0, 0, 1, 1, g_pickerWindow, nullptr,
                pickerClass.hInstance, nullptr);
            StylePickerWindow(g_pickerWindow);
            ApplyPickerMaterial(g_pickerWindow);
        }
        if (g_slideshowEnabled && !g_folder.empty()) {
            StartImageScan();
        }
        AddTrayIcon(g_hostWindow);
        if (!RegisterPickerHotkey(g_hostWindow)) {
            Wh_Log(L"RegisterHotKey failed; tray icon remains available");
        }
    }
    SetEvent(g_readyEvent);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (g_trayXamlReady) {
            BOOL xamlProcessedMessage = FALSE;
            try {
                auto nativeSource =
                    g_trayXamlSource.as<IDesktopWindowXamlSourceNative2>();
                if (SUCCEEDED(nativeSource->PreTranslateMessage(
                        &message, &xamlProcessedMessage)) &&
                    xamlProcessedMessage) {
                    continue;
                }
            } catch (...) {
            }
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (g_trayXamlFlyout) {
        try {
            g_trayXamlFlyout.Hide();
        } catch (...) {
        }
        g_trayXamlFlyout = nullptr;
    }
    if (g_trayXamlSource) {
        try {
            g_trayXamlSource.Content(nullptr);
            g_trayXamlSource.Close();
        } catch (...) {
        }
        g_trayXamlSource = nullptr;
    }
    g_trayXamlAnchor = nullptr;
    if (g_trayXamlManager) {
        try {
            g_trayXamlManager.Close();
        } catch (...) {
        }
        g_trayXamlManager = nullptr;
    }
    g_trayXamlReady = false;
    if (g_hostWindow) {
        DestroyWindow(g_hostWindow);
        g_hostWindow = nullptr;
    }
    WaitForBackgroundThreads();
    if (g_backgroundBrush) {
        DeleteObject(g_backgroundBrush);
        g_backgroundBrush = nullptr;
    }
    if (g_searchBrush) {
        DeleteObject(g_searchBrush);
        g_searchBrush = nullptr;
    }
    if (g_controlPanelBrush) {
        DeleteObject(g_controlPanelBrush);
        g_controlPanelBrush = nullptr;
    }
    if (winrtApartmentInitialized) {
        winrt::uninit_apartment();
    }
    return 0;
}

}

void WhTool_ModUninit();

BOOL WhTool_ModInit() {
    g_shuttingDown.store(false);
    g_userStorageSuffix = GetCurrentUserStorageSuffix();
    if (g_userStorageSuffix.empty()) {
        Wh_Log(L"Unable to resolve current user SID; per-user picker state will not be persisted");
    }
    LoadSettings();
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0,
                              &g_uiThreadId);
    if (!g_uiThread) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    if (WaitForSingleObject(g_readyEvent, 5000) != WAIT_OBJECT_0 ||
        !g_hostWindow || !g_pickerWindow) {
        WhTool_ModUninit();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_hostWindow) {
        PostMessageW(g_hostWindow, kReloadSettings, 0, 0);
    }
}

void WhTool_ModUninit() {
    StopBackgroundPosting();
    if (g_hostWindow) {
        PostMessageW(g_hostWindow, WM_CLOSE, 0, 0);
    }
    if (g_uiThreadId) {
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    if (g_wallpaperThread) {
        WaitForSingleObject(g_wallpaperThread, INFINITE);
        CloseHandle(g_wallpaperThread);
        g_wallpaperThread = nullptr;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

#if !__has_include(<windhawk_tool_mod.h>)

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

#endif