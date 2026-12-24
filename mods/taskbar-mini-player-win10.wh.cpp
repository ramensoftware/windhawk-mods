// ==WindhawkMod==
// @id              taskbar-mini-player-win10
// @name            Taskbar Mini Player
// @description     A simple mini-player for the Windows 10 taskbar with an extended menu (for Windows 10 only)
// @version         1.2.2
// @author          zikensky
// @github          https://github.com/Xander1969
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lruntimeobject -lgdiplus -lshlwapi -luser32 -lgdi32 -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
A simple mini-player for the Windows 10 taskbar, featuring an expanded menu.

[Mini-player]
Includes controls for album art size and positioning, displays track title and artist information, and provides buttons for previous, play/pause, and next. It features a customizable equalizer with various presets. The player background can be set to either the album art itself or a solid color derived from the art; you can also adjust the blur and brightness of the background.

[Expanded menu]
In addition to the standard playback controls, this menu includes options for track rotation and repeat, as well as a progress slider. The audio playback is fully synchronized with Spotify (offering superior sound quality; cloud-based features are not supported). There is also a convenient volume slider that controls the application's volume within Windows—following the logic of the system volume mixer (rather than adjusting the volume within the app itself).

Both the mini-player and the expanded menu support dark and light themes, with text designed for optimal readability—ensuring nothing blends into the background.

Dark theme

![Example](https://raw.githubusercontent.com/Xander1969/windhawk-mods/assets/dark.png)

Light theme

![Example](https://raw.githubusercontent.com/Xander1969/windhawk-mods/assets/light.png)

The settings menu offers granular control, allowing you to adjust the size of individual elements, the overall color scheme, and the position and dimensions of both the mini-player and the expanded menu.

More features and updates will be added in the future (provided I’m not feeling too lazy!). If you encounter any bugs or issues, please report them to the mod's creator.

## Why a separate mod

The Taskbar Media Widget and Taskbar Music Lounge mods cover the basics. This mod is built around things they do not
offer: an expanded menu (source picker that pins a player, shuffle and repeat, a per-app vertical volume slider, jump
to the source app), a blurred album art background, many equalizer and button styles, and a configurable element order.

Enjoy!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- xOffset: 48
  $name: "[Player] X position (px)"
  $description: Offset from the left edge of the taskbar (or from the right edge if anchored right)
- anchorRight: false
  $name: "[Player] Anchor X to the right edge"
- yOffset: 0
  $name: "[Player] Y offset (px)"
- width: 250
  $name: "[Player] Player width (px)"
- playerHeight: 0
  $name: "[Player] Player height (px)"
  $description: 0 = full taskbar height
- elementGap: 6
  $name: "[Player] Gap between elements (px)"
- hideWhenIdle: true
  $name: "[Player] Hide when nothing is playing"
- layoutOrder: "cover, text, buttons, eq"
  $name: "[Player] Element order (left to right)"
  $description: Comma-separated keywords - cover, text, eq, buttons. Omitted elements are appended at the end
- popupTextTheme: true
  $name: "[Color] Expanded menu: colorize with album art accent"
  $description: When disabled, the expanded menu matches the Windows 10 theme (white on dark, dark on light; inactive buttons are gray)
- miniTextTheme: true
  $name: "[Color] Mini player: colorize with album art accent"
  $description: When disabled, the mini player matches the Windows 10 taskbar theme (white on dark, dark on light)
- coverRadius: 0
  $name: "[Cover] Corner radius (px)"
  $description: 0 = sharp square, large value = circle
- coverSize: 0
  $name: "[Cover] Size (px)"
  $description: 0 = auto (matches taskbar height)
- coverHover: dim
  $name: "[Cover] Hover effect"
  $options:
  - none: None
  - dim: Dim only
  - glyph: Dim and menu icon
- popupOpenOn: cover
  $name: "[Menu] Open expanded menu on click"
  $options:
  - cover: Cover
  - text: Text
  - both: Cover and text
- fontSize: 12
  $name: "[Text] Title font size (px)"
- artistFontSize: 0
  $name: "[Text] Artist font size (px)"
  $description: 0 = auto (88% of title size)
- titleFont: "Segoe UI Semibold"
  $name: "[Text] Title font"
- artistFont: "Segoe UI Semibold"
  $name: "[Text] Artist font"
- showArtist: true
  $name: "[Text] Show artist"
- textAlign: left
  $name: "[Text] Alignment"
  $options:
  - left: Left
  - center: Center
  - right: Right
- lineSpacing: 145
  $name: "[Text] Line spacing (%)"
- textX: 0
  $name: "[Text] X offset (px)"
- textY: 0
  $name: "[Text] Y offset (px)"
- textWidth: 0
  $name: "[Text] Text area width (px)"
  $description: 0 = use remaining space
- textExtend: 6
  $name: "[Text] Extend text right (px)"
  $description: How far the text extends into the gap before the next element. Increase if titles truncate too early
- artistOpacity: 100
  $name: "[Text] Artist opacity (%)"
- textGradient: false
  $name: "[Text] Text gradient"
  $description: Smoothly fades the bottom part of the title and artist in the mini player
- textGradientStrength: 50
  $name: "[Text] Text gradient strength (0-100)"
  $description: 0 = no gradient, 100 = the bottom fades out completely. Used when the gradient is enabled
- showEqualizer: true
  $name: "[Equalizer] Show equalizer"
- eqStyle: sqcap_sym_thin
  $name: "[Equalizer] Style"
  $options:
  - bars: Classic
  - thin: Thin
  - mirror: Mirror
  - wave: Wave
  - rainbow: Rainbow
  - mountain: Mountain
  - squares: Square pixels
  - ribbon: Ribbon (symmetric wave)
  - capsule: Flat capsules
  - neonclean: Clean neon
  - capsulemirror: Mirror capsules
  - waveform: Waveform
  - bubbles: Bubbles
  - steps: Steps
  - glass: Glass bars
  - sqcap_thin: Square (thin)
  - sqcap_norm: Square (normal)
  - sqcap_med: Square (medium)
  - sqcap_sym_thin: Square symmetric (thin)
  - sqcap_sym_norm: Square symmetric (normal)
  - sqcap_sym_med: Square symmetric (medium)
- eqGradient: true
  $name: "[Equalizer] Equalizer gradient"
  $description: Smoothly fades the bottom part of the equalizer for any selected style
- eqGradientStrength: 50
  $name: "[Equalizer] Equalizer gradient strength (0-100)"
  $description: 0 = no gradient, 100 = the bottom fades out completely. Used when the gradient is enabled
- eqBars: 8
  $name: "[Equalizer] Number of bars"
  $description: From 3 to 32. Bars automatically become thinner when many are selected
- eqResponse: normal
  $name: "[Equalizer] Response speed"
  $options:
  - smooth: Smooth
  - normal: Normal
  - snappy: Snappy
- eqX: 0
  $name: "[Equalizer] X offset (px)"
- eqY: 0
  $name: "[Equalizer] Y offset (px)"
- eqWidth: 0
  $name: "[Equalizer] Width (px)"
  $description: 0 = auto. Set a custom value to stretch or compress horizontally
- eqHeight: 0
  $name: "[Equalizer] Height (px)"
  $description: 0 = auto (62% of player height)
- eqOpacity: 100
  $name: "[Equalizer] Opacity (%)"
- showPrev: true
  $name: "[Buttons] Show Previous button"
- showPlay: true
  $name: "[Buttons] Show Play/Pause button"
- showNext: true
  $name: "[Buttons] Show Next button"
- buttonStyle: win10
  $name: "[Buttons] Style"
  $options:
  - plain: Plain icons
  - circle: Round fill
  - rounded: Rounded squares
  - ring: Ring outline
  - solid: Solid Play button
  - glass: Glass
  - group: Shared capsule
  - win10: Windows 10 (Segoe icons, square hover)
  - win10ring: Windows 10 (Play in ring)
  - win10accent: Windows 10 (accent hover)
  - underline: Underline on hover
  - solidall: All buttons filled
  - soft: Soft squares
- buttonIconSet: windows
  $name: "[Buttons] Icon set"
  $options:
  - shapes: Drawn shapes
  - windows: Windows icons (Segoe MDL2)
- buttonSize: 30
  $name: "[Buttons] Size (px)"
  $description: From 16 to 48
- buttonWidth: 0
  $name: "[Buttons] Single button width (px)"
  $description: 0 = same as size
- buttonHeight: 0
  $name: "[Buttons] Single button height (px)"
  $description: 0 = same as size
- buttonGap: 0
  $name: "[Buttons] Gap between buttons (px)"
- buttonX: 0
  $name: "[Buttons] Block X offset (px)"
- buttonY: 0
  $name: "[Buttons] Block Y offset (px)"
- buttonIconScale: 100
  $name: "[Buttons] Icon scale (%)"
- buttonGradient: true
  $name: "[Buttons] Button gradient"
  $description: Smoothly fades the bottom part of the mini player buttons, like the equalizer gradient
- buttonGradientStrength: 50
  $name: "[Buttons] Button gradient strength (0-100)"
  $description: 0 = no gradient, 100 = the bottom fades out completely. Used when the gradient is enabled
- bgMode: cover
  $name: "[Background] Background type"
  $options:
  - none: None
  - cover: Album art
  - tint: Solid accent tint
- bgOpacity: 50
  $name: "[Background] Background brightness (0-100)"
- blurStrength: 75
  $name: "[Background] Album art blur strength (0-100)"
  $description: 0 = nearly sharp cover, 100 = heavy blur
- bgFade: 75
  $name: "[Background] Edge fade width (px)"
  $description: Soft fade width at the left and right edges. 0 = sharp edge
- popupAutoHide: 3
  $name: "[Menu] Auto-hide when cursor leaves menu (sec)"
  $description: Seconds before closing the menu when the cursor moves outside. 0 = disabled
- popupTextJump: true
  $name: "[Menu] Click card text to jump to source app"
  $description: Focuses the media app or browser tab playing audio
- popupWidth: 300
  $name: "[Menu] Width (px)"
  $description: From 260 to 700
- popupHeight: 0
  $name: "[Menu] Height (px)"
  $description: 0 = auto (fits active players), or fixed height in px
- popupCoverSize: 64
  $name: "[Menu] Cover size (px)"
  $description: From 40 to 160
- popupRowHeight: 25
  $name: "[Menu] Source list row height (px)"
- popupTitleSize: 20
  $name: "[Menu] Track title font size (px)"
- popupArtistSize: 15
  $name: "[Menu] Artist font size (px)"
- popupAppSize: 12
  $name: "[Menu] Source app font size (px)"
- popupTimeSize: 12
  $name: "[Menu] Time labels font size (px)"
- popupListSize: 12
  $name: "[Menu] Source list font size (px)"
- popupVolSize: 12
  $name: "[Menu] Volume percentage font size (px)"
- popupIconScale: 100
  $name: "[Menu] Control icon scale (%)"
- popupControlsX: 0
  $name: "[Menu] Control buttons X offset (px)"
- popupSliderThickness: 4
  $name: "[Menu] Slider thickness (px)"
- sliderThumb: hover
  $name: "[Menu] Slider thumb (track and volume)"
  $options:
  - hover: Show when the pointer is over the slider
  - always: Always show
  - never: Never show
- sliderThumbSize: 50
  $name: "[Menu] Slider thumb size (0-100)"
  $description: Applies to the track and volume sliders. 0 = no thumb. Its color is a mix of the two slider colors
- sliderRestShade: 75
  $name: "[Menu] Slider remaining part shading (0-100)"
  $description: 0 = same color as the filled part, 100 = almost black
- sliderGradient: true
  $name: "[Menu] Slider color gradient"
  $description: Smoothly blends the filled and remaining colors of the track and volume sliders
- sliderGradientStrength: 5
  $name: "[Menu] Slider gradient strength (0-100)"
  $description: 0 = no gradient, 100 = the widest blend. Used when the gradient is enabled
- animMenu: true
  $name: "[Animation] Expanded menu animation"
  $description: The menu slides out from behind the taskbar like the Windows 10 Start menu
- animMenuStyle: start
  $name: "[Animation] Menu animation style"
  $options:
  - start: Start menu (rises from the taskbar and fades in, uses the menu speed)
  - actioncenter: Action Center (slides in from the right, fixed Windows 10 timing)
- animMenuSpeed: 50
  $name: "[Animation] Expanded menu animation speed (0-100)"
  $description: 0 = no animation, 1 = slowest, 100 = lightning fast. 65 = Start menu speed
- animVolumeSlider: false
  $name: "[Animation] Volume slider animation"
  $description: On = the slider slides out from the speaker icon (solid background). Off = it opens instantly with the Windows 10 acrylic background
- animVolumeSpeed: 50
  $name: "[Animation] Volume slider animation speed (0-100)"
  $description: 0 = no animation (acrylic background), 1 = slowest, 100 = lightning fast. 65 = Start menu speed
- animThumb: true
  $name: "[Animation] Slider thumb animation"
  $description: The thumb of the track and volume sliders grows and fades in, and shrinks back
- animThumbSpeed: 70
  $name: "[Animation] Slider thumb animation speed (0-100)"
  $description: 0 = no animation, 1 = slowest, 100 = lightning fast
- popupBgMode: cover
  $name: "[Menu background] Type"
  $options:
  - none: None (plain acrylic, as before)
  - cover: Album art
  - tint: Theme color tint
- popupBgBrightness: 50
  $name: "[Menu background] Brightness (0-100)"
  $description: 100 = original colors. Lower = darker (on the light theme - whiter)
- popupBgDensity: 50
  $name: "[Menu background] Density (0-100)"
  $description: 0 = invisible, 100 = solid. Lower values let the acrylic show through
- popupBgBlur: 50
  $name: "[Menu background] Blur strength (0-100)"
- bgCrossfade: true
  $name: "[Animation] Background cross-fade on track change"
  $description: Applies to the player and the expanded menu backgrounds
- bgCrossfadeSpeed: 75
  $name: "[Animation] Background cross-fade speed (0-100)"
  $description: 0 = instant change, 1 = slowest (2 s), 100 = fastest (0.1 s)
- popupAcrylicIntensity: 10
  $name: "[Menu] Acrylic intensity (0-100)"
  $description: Tint opacity of the acrylic background for the menu and volume popup (100 = Windows 10 system default)
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#undef GetCurrentTime
#include <shlwapi.h>
#include <objidl.h>
#include <shellapi.h>
#include <mmreg.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <algorithm>
using std::min;
using std::max;
#include <gdiplus.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cwctype>
#include <initializer_list>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Media.h>

namespace G = Gdiplus;
namespace WMC = winrt::Windows::Media::Control;
namespace WSS = winrt::Windows::Storage::Streams;

// ================================================================ globals

constexpr UINT WM_APP_MEDIA    = WM_APP + 1;  // the media thread has published a new state
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;
constexpr UINT_PTR TIMER_LAYOUT = 1;
constexpr UINT_PTR TIMER_ANIM = 2;
constexpr UINT_PTR TIMER_AUTOHIDE = 3;
constexpr UINT_PTR TIMER_BGFADE = 4;  // player window: frames of the background cross-fade
constexpr UINT_PTR TIMER_POPUP = 1;  // belongs to the popup window
constexpr UINT_PTR TIMER_FX = 2;     // popup window too: ~60 fps animation steps
constexpr int EQ_MAX = 32;
constexpr int AREA_COVER = 3;
constexpr int AREA_TEXT = 4;

// same order as the "eqStyle" options
enum EqStyle {
    EQ_BARS, EQ_THIN, EQ_MIRROR, EQ_WAVE, EQ_RAINBOW, EQ_MOUNTAIN, EQ_SQUARES, EQ_RIBBON, EQ_CAPSULE,
    EQ_NEONCLEAN, EQ_CAPSULEMIRROR, EQ_WAVEFORM, EQ_BUBBLES, EQ_STEPS, EQ_GLASS, EQ_SQ_THIN, EQ_SQ_NORM,
    EQ_SQ_MED, EQ_SYM_THIN, EQ_SYM_NORM, EQ_SYM_MED
};
// same order as the "bgMode" options
enum BgMode { BG_NONE, BG_COVER, BG_TINT };

struct Settings {
    // player window
    int xOffset = 155, yOffset = 0, width = 250, playerHeight = 0, elemGap = 6;
    bool anchorRight = true, hideWhenIdle = true;
    bool popupTextTheme = true, miniTextTheme = true;  // accent colors from the album art
    // cover
    int coverSize = 0, coverRadius = 0;
    int coverHover = 1;   // 0 none, 1 dim, 2 dim + menu glyph
    int openPopupOn = 0;  // 0 cover, 1 text, 2 both
    // text
    int fontSize = 12, artistSize = 0, textX = 0, textY = 0, textW = 0, textExtend = 6;
    int textAlign = 0, lineSpacing = 145, artistOpacity = 100;
    bool showArtist = true;
    int textFade = 0;  // gradient strength 0..100, 0 = off
    std::wstring titleFont, artistFont;
    // equalizer
    bool showEq = true;
    int eqFade = 55;
    int eqStyle = EQ_SYM_THIN, eqBars = 8, eqX = 0, eqY = 0, eqW = 0, eqH = 0, eqOpacity = 100;
    float eqAttack = 0.6f, eqDecay = 0.16f;
    // buttons
    bool showPrev = true, showPlay = true, showNext = true;
    int buttonSize = 30, buttonW = 0, buttonH = 0, buttonGap = 0, buttonX = 0, buttonY = 0;
    int iconScale = 100, iconSet = 1, btnStyle = 7;
    int buttonFade = 0;
    // background
    int bgMode = BG_COVER;
    int bgOpacity = 50, blurStrength = 75, bgFade = 75;
    // expanded menu
    int popupAutoHide = 3;
    bool popupTextJump = true;
    int popupWidth = 300, popupHeight = 0, popupCover = 64, popupRow = 25;
    int popupTitleSize = 20, popupArtistSize = 15, popupAppSize = 12, popupTimeSize = 12, popupListSize = 12,
        popupVolSize = 12;
    int popupIconScale = 100, popupControlsX = 0, popupSliderH = 4, popupAcrylicIntensity = 100;
    int sliderThumb = 0;  // 0 on hover, 1 always, 2 never
    int animMenuSpeed = 65, animVolSpeed = 65, animThumbSpeed = 70;
    bool animMenu = true, animVol = true, animThumb = true;
    int animMenuStyle = 0;  // 0 Start menu, 1 Action Center
    // expanded menu background: mode 0 none, 1 cover, 2 tint
    int popupBgMode = 1, popupBgBright = 50, popupBgDensity = 60, popupBgBlur = 75;
    bool bgCrossfade = true;
    int bgCrossfadeSpeed = 70;
    int thumbSize = 50;   // 0..100
    int sliderFade = 0;   // blend strength 0..100, 0 = off
    int sliderShade = 60; // shading of the remaining part, 0..100
} g_set;

// element ids: 0 cover, 1 text, 2 equalizer, 3 buttons (always a full permutation)
static int g_order[4] = {0, 1, 2, 3};

static std::atomic<HWND> g_hwnd{nullptr};
static HWND g_tray = nullptr;
static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;
static std::atomic<bool> g_stop{false};
static HANDLE g_stopEvent = nullptr;
static double g_scale = 1.0;

// media state as shown by the UI (UI thread only, filled from the media thread)
static std::wstring g_title, g_artist;
static std::wstring g_pinnedAppId;  // empty = auto
static std::wstring g_curAppId;     // app id of the session being controlled
static bool g_has = false;
static bool g_playing = false;
// No automatic destructors: when Explorer exits, GDI+ must not be called from the shutdown thread.
[[clang::no_destroy]] static std::shared_ptr<G::Bitmap> g_cover;

// accent color from cover
static bool g_hasAccent = false;
static BYTE g_accR = 255, g_accG = 255, g_accB = 255;

// blurred background cache
[[clang::no_destroy]] static std::unique_ptr<G::Bitmap> g_bg;
static int g_bgW = 0, g_bgH = 0;
static bool g_bgDirty = true;
// expanded menu background cache
[[clang::no_destroy]] static std::unique_ptr<G::Bitmap> g_popupBg;
static bool g_popupBgDirty = true;
static bool g_popupBgLight = false;
// background cross-fade: the old picture and the current in-between frame
struct BgFade {
    std::unique_ptr<G::Bitmap> prev, mix;
};
[[clang::no_destroy]] static BgFade g_fadeMini;
[[clang::no_destroy]] static BgFade g_fadePopup;
static DWORD g_bgFadeStart = 0;  // 0 = not running

// ui state
static int g_hover = -1;
static int g_pressed = -1;
static bool g_tracking = false;
static bool g_trayCollapsed = false;  // auto-hide taskbar is currently slid away
static bool g_autoHideTimer = false;

// equalizer
static std::atomic<float> g_eqLevel[EQ_MAX];
static std::atomic<int> g_nb{8};
static std::atomic<bool> g_audioFailed{false};
static std::atomic<bool> g_audioWanted{false};
static std::atomic<bool> g_audioStop{false};
static HANDLE g_audioWake = nullptr;
static HANDLE g_audioThread = nullptr;
static float g_bars[EQ_MAX] = {};
static float g_caps[EQ_MAX] = {};
static bool g_eqWasVisible = false;
static bool g_animTimer = false;

// popup
struct PopupItem {
    std::wstring appId, appName, title, artist;
    bool playing = false;
    std::shared_ptr<G::Bitmap> thumb;
};
[[clang::no_destroy]] static std::vector<PopupItem> g_items;  // [0] = auto
static HWND g_popup = nullptr;
static int g_popupHover = -1;
static bool g_popupTracking = false;
static DWORD g_popupClosedTick = 0;

// ================================================================ settings

static std::wstring GetStr(PCWSTR name) {
    PCWSTR s = Wh_GetStringSetting(name);
    std::wstring r = s ? s : L"";
    if (s) Wh_FreeStringSetting(s);
    return r;
}

static wchar_t LowerSimple(wchar_t c) {
    if (c >= L'A' && c <= L'Z') return c + 32;
    if (c >= 0x0410 && c <= 0x042F) return c + 32;
    if (c == 0x0401) return 0x0451;
    return c;
}

// UI strings: English by default, Russian when Windows itself is in Russian
static const wchar_t* Tr(const wchar_t* en, const wchar_t* ru) {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN ? ru : en;
}

static bool IsLetterSimple(wchar_t c) {
    return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= 0x0400 && c <= 0x04FF);
}

static void ParseOrder(const std::wstring& str) {
    int out[4];
    int n = 0;
    bool used[4] = {false, false, false, false};
    std::wstring tok;

    auto flush = [&]() {
        if (tok.empty()) return;
        auto has = [&](const wchar_t* p) { return tok.find(p) != std::wstring::npos; };
        int id = -1;
        if (has(L"cov") || has(L"обл")) id = 0;
        else if (has(L"tex") || has(L"тек") || has(L"tit") || has(L"назв")) id = 1;
        else if (has(L"eq") || has(L"экв")) id = 2;
        else if (has(L"but") || has(L"btn") || has(L"кно") || has(L"ctrl")) id = 3;
        if (id >= 0 && !used[id]) {
            used[id] = true;
            out[n++] = id;
        }
        tok.clear();
    };

    for (wchar_t c : str) {
        if (IsLetterSimple(c)) tok += LowerSimple(c);
        else flush();
    }
    flush();
    for (int id = 0; id < 4; id++)
        if (!used[id]) out[n++] = id;
    for (int k = 0; k < 4; k++) g_order[k] = out[k];
}

static int GI(PCWSTR name, int lo, int hi) {
    int v = Wh_GetIntSetting(name);
    return v < lo ? lo : (v > hi ? hi : v);
}
static bool GB(PCWSTR name) { return Wh_GetIntSetting(name) != 0; }
static int GOpt(PCWSTR name, std::initializer_list<const wchar_t*> ids) {
    std::wstring v = GetStr(name);
    int i = 0;
    for (const wchar_t* id : ids) {
        if (v == id) return i;
        i++;
    }
    return 0;
}

// NOTE: runs only on the UI thread (and once before that thread exists), so there is no data race
// with drawing; Wh_ModSettingsChanged just posts a message.
static void LoadSettings() {
    Settings& S = g_set;
    S.xOffset = Wh_GetIntSetting(L"xOffset");
    S.yOffset = Wh_GetIntSetting(L"yOffset");
    S.width = max(60, Wh_GetIntSetting(L"width"));
    S.playerHeight = GI(L"playerHeight", 0, 400);
    S.anchorRight = GB(L"anchorRight");
    S.elemGap = GI(L"elementGap", 0, 80);
    S.hideWhenIdle = GB(L"hideWhenIdle");

    S.popupTextTheme = GB(L"popupTextTheme");
    S.miniTextTheme = GB(L"miniTextTheme");

    // cover
    S.coverSize = GI(L"coverSize", 0, 400);
    S.coverRadius = GI(L"coverRadius", 0, 200);
    S.coverHover = GOpt(L"coverHover", {L"none", L"dim", L"glyph"});
    S.openPopupOn = GOpt(L"popupOpenOn", {L"cover", L"text", L"both"});

    // text
    S.fontSize = GI(L"fontSize", 6, 60);
    S.artistSize = GI(L"artistFontSize", 0, 60);
    S.titleFont = GetStr(L"titleFont");
    if (S.titleFont.empty()) S.titleFont = L"Segoe UI Semibold";
    S.artistFont = GetStr(L"artistFont");
    if (S.artistFont.empty()) S.artistFont = L"Segoe UI";
    S.showArtist = GB(L"showArtist");
    S.textFade = GB(L"textGradient") ? GI(L"textGradientStrength", 0, 100) : 0;
    S.textAlign = GOpt(L"textAlign", {L"left", L"center", L"right"});
    S.lineSpacing = GI(L"lineSpacing", 80, 300);
    S.textX = Wh_GetIntSetting(L"textX");
    S.textY = Wh_GetIntSetting(L"textY");
    S.textW = GI(L"textWidth", 0, 2000);
    S.textExtend = GI(L"textExtend", -60, 200);
    S.artistOpacity = GI(L"artistOpacity", 0, 100);

    // equalizer
    S.showEq = GB(L"showEqualizer");
    S.eqFade = GB(L"eqGradient") ? GI(L"eqGradientStrength", 0, 100) : 0;
    S.eqBars = GI(L"eqBars", 3, EQ_MAX);
    g_nb.store(S.eqBars);
    S.eqX = Wh_GetIntSetting(L"eqX");
    S.eqY = Wh_GetIntSetting(L"eqY");
    S.eqW = GI(L"eqWidth", 0, 1000);
    S.eqH = GI(L"eqHeight", 0, 400);
    S.eqOpacity = GI(L"eqOpacity", 0, 100);
    S.eqStyle = GOpt(L"eqStyle", {L"bars", L"thin", L"mirror", L"wave", L"rainbow", L"mountain", L"squares",
                                  L"ribbon", L"capsule", L"neonclean", L"capsulemirror", L"waveform", L"bubbles",
                                  L"steps", L"glass", L"sqcap_thin", L"sqcap_norm", L"sqcap_med",
                                  L"sqcap_sym_thin", L"sqcap_sym_norm", L"sqcap_sym_med"});
    {
        std::wstring er = GetStr(L"eqResponse");
        if (er == L"smooth") {
            S.eqAttack = 0.30f;
            S.eqDecay = 0.08f;
        } else if (er == L"snappy") {
            S.eqAttack = 0.90f;
            S.eqDecay = 0.35f;
        } else {
            S.eqAttack = 0.60f;
            S.eqDecay = 0.16f;
        }
    }

    // buttons
    S.showPrev = GB(L"showPrev");
    S.showPlay = GB(L"showPlay");
    S.showNext = GB(L"showNext");
    S.buttonSize = GI(L"buttonSize", 16, 48);
    S.buttonW = GI(L"buttonWidth", 0, 200);
    S.buttonH = GI(L"buttonHeight", 0, 200);
    S.buttonGap = GI(L"buttonGap", -10, 60);
    S.buttonX = Wh_GetIntSetting(L"buttonX");
    S.buttonY = Wh_GetIntSetting(L"buttonY");
    S.iconScale = GI(L"buttonIconScale", 30, 250);
    S.buttonFade = GB(L"buttonGradient") ? GI(L"buttonGradientStrength", 0, 100) : 0;
    S.iconSet = GOpt(L"buttonIconSet", {L"shapes", L"windows"});
    {
        static const wchar_t* kBtn[] = {L"plain", L"circle",  L"rounded",    L"ring",      L"solid",
                                        L"glass", L"group",   L"win10",      L"win10ring", L"win10accent",
                                        L"underline", L"solidall", L"soft"};
        std::wstring bs = GetStr(L"buttonStyle");
        S.btnStyle = 0;
        for (int i = 0; i < (int)ARRAYSIZE(kBtn); i++)
            if (bs == kBtn[i]) S.btnStyle = i;
    }

    // background
    S.bgMode = GOpt(L"bgMode", {L"none", L"cover", L"tint"});
    S.bgOpacity = GI(L"bgOpacity", 0, 100);
    S.blurStrength = GI(L"blurStrength", 0, 100);
    S.bgFade = GI(L"bgFade", 0, 400);

    // expanded menu
    S.popupAutoHide = GI(L"popupAutoHide", 0, 120);

    S.popupTextJump = GB(L"popupTextJump");
    S.popupWidth = GI(L"popupWidth", 260, 700);
    S.popupHeight = GI(L"popupHeight", 0, 1200);
    S.popupCover = GI(L"popupCoverSize", 40, 160);
    S.popupRow = GI(L"popupRowHeight", 20, 70);
    S.popupTitleSize = GI(L"popupTitleSize", 8, 48);
    S.popupArtistSize = GI(L"popupArtistSize", 8, 48);
    S.popupAppSize = GI(L"popupAppSize", 8, 48);
    S.popupTimeSize = GI(L"popupTimeSize", 8, 48);
    S.popupListSize = GI(L"popupListSize", 8, 48);
    S.popupVolSize = GI(L"popupVolSize", 8, 48);
    S.popupIconScale = GI(L"popupIconScale", 50, 200);
    S.popupControlsX = Wh_GetIntSetting(L"popupControlsX");
    S.popupSliderH = GI(L"popupSliderThickness", 2, 14);
    S.popupAcrylicIntensity = GI(L"popupAcrylicIntensity", 0, 100);
    S.sliderThumb = GOpt(L"sliderThumb", {L"hover", L"always", L"never"});
    S.thumbSize = GI(L"sliderThumbSize", 0, 100);
    S.animMenu = GB(L"animMenu");
    S.animMenuStyle = GOpt(L"animMenuStyle", {L"start", L"actioncenter"});
    S.animMenuSpeed = GI(L"animMenuSpeed", 0, 100);
    S.animVol = GB(L"animVolumeSlider");
    S.animVolSpeed = GI(L"animVolumeSpeed", 0, 100);
    S.animThumb = GB(L"animThumb");
    S.animThumbSpeed = GI(L"animThumbSpeed", 0, 100);
    S.popupBgMode = GOpt(L"popupBgMode", {L"none", L"cover", L"tint"});
    S.popupBgBright = GI(L"popupBgBrightness", 0, 100);
    S.popupBgDensity = GI(L"popupBgDensity", 0, 100);
    S.popupBgBlur = GI(L"popupBgBlur", 0, 100);
    S.bgCrossfade = GB(L"bgCrossfade");
    S.bgCrossfadeSpeed = GI(L"bgCrossfadeSpeed", 0, 100);
    S.sliderShade = GI(L"sliderRestShade", 0, 100);
    S.sliderFade = GB(L"sliderGradient") ? GI(L"sliderGradientStrength", 0, 100) : 0;

    ParseOrder(GetStr(L"layoutOrder"));
}

// ================================================================ layout

struct Layout {
    G::RectF cover;
    G::RectF text;
    G::RectF eq;
    G::RectF btn[3];
    bool btnOn[3] = {false, false, false};
    bool hasEq = false;
    bool hasButtons = false;
    float eqNatW = 0;  // natural (unstretched) equalizer width
};

// many bars -> thinner bars, so the equalizer keeps a sensible width
static float EqScaleK() {
    int nb = g_set.eqBars;
    return nb <= 10 ? 1.0f : max(0.42f, 10.0f / nb);
}

static float EqWidthFor(int style, float s0) {
    const int nb = g_set.eqBars;
    const float s = s0 * EqScaleK();
    switch (style) {
        case EQ_THIN: return nb * 2 * s + (nb - 1) * 3 * s;
        case EQ_WAVE:
        case EQ_MOUNTAIN:
        case EQ_RIBBON:
        case EQ_STEPS: return min(max(38.0f, nb * 4.5f), 90.0f) * s0;
        case EQ_SQUARES: return nb * 6 * s - 1.6f * s;
        case EQ_CAPSULE:
        case EQ_CAPSULEMIRROR: return nb * 4 * s + (nb - 1) * 2.5f * s;
        case EQ_NEONCLEAN: return nb * 2.4f * s + (nb - 1) * 3 * s;
        case EQ_WAVEFORM: return nb * 2.0f * s + (nb - 1) * 1.4f * s;
        case EQ_BUBBLES: return nb * 7 * s - 0.6f * s;
        case EQ_GLASS: return nb * 4 * s + (nb - 1) * 2 * s;
        case EQ_SQ_THIN:
        case EQ_SYM_THIN: return nb * 2.0f * s + (nb - 1) * 3.0f * s;
        case EQ_SQ_NORM:
        case EQ_SYM_NORM: return nb * 2.8f * s + (nb - 1) * 2.7f * s;
        case EQ_SQ_MED:
        case EQ_SYM_MED: return nb * 3.6f * s + (nb - 1) * 2.4f * s;
        default: return nb * 3 * s + (nb - 1) * 2 * s;
    }
}
// Elements are laid out left to right in g_order. Sizes (width / height overrides) take part in the flow;
// X / Y offsets only move the element afterwards. The text takes whatever width is left.
static Layout ComputeLayout(float w, float h) {
    Layout L;
    const float s = (float)g_scale;
    const float gap = g_set.elemGap * s;

    const float cSize = g_set.coverSize > 0 ? g_set.coverSize * s : max(4.0f, h);
    const float bszDef = min((float)g_set.buttonSize * s, h - 2.0f);
    const float bw = g_set.buttonW > 0 ? g_set.buttonW * s : bszDef;
    const float bh = g_set.buttonH > 0 ? g_set.buttonH * s : bszDef;
    const bool bOn[3] = {g_set.showPrev, g_set.showPlay, g_set.showNext};
    int nBtn = 0;
    for (int i = 0; i < 3; i++)
        if (bOn[i]) nBtn++;
    const float bgap = g_set.buttonGap * s;
    const float btnsW = nBtn > 0 ? nBtn * bw + (nBtn - 1) * bgap : 0;

    L.eqNatW = EqWidthFor(g_set.eqStyle, s);
    const float eqW = g_set.eqW > 0 ? g_set.eqW * s : L.eqNatW;
    const float eqH = g_set.eqH > 0 ? g_set.eqH * s : h * 0.62f;

    const bool enabled[4] = {true, true, g_set.showEq, nBtn > 0};

    float fixedW = 0;
    int count = 0;
    for (int k = 0; k < 4; k++) {
        int id = g_order[k];
        if (id < 0 || id > 3 || !enabled[id]) continue;
        count++;
        if (id == 0) fixedW += cSize;
        else if (id == 2) fixedW += eqW;
        else if (id == 3) fixedW += btnsW;
    }
    float textW = g_set.textW > 0 ? g_set.textW * s : max(0.f, w - fixedW - (count - 1) * gap);

    float x = 0;
    for (int k = 0; k < 4; k++) {
        int id = g_order[k];
        if (id < 0 || id > 3 || !enabled[id]) continue;
        if (id == 0) {
            L.cover = G::RectF(x, (h - cSize) / 2, cSize, cSize);
            x += cSize;
        } else if (id == 1) {
            // the visible text rectangle may reach into the gap in front of the next element
            L.text = G::RectF(x + g_set.textX * s, g_set.textY * s, max(0.f, textW + g_set.textExtend * s), h);
            x += textW;
        } else if (id == 2) {
            L.eq = G::RectF(x + g_set.eqX * s, (h - eqH) / 2 + g_set.eqY * s, eqW, eqH);
            L.hasEq = true;
            x += eqW;
        } else {
            float bx = x + g_set.buttonX * s, by = (h - bh) / 2 + g_set.buttonY * s;
            int vis = 0;
            for (int i = 0; i < 3; i++) {
                if (!bOn[i]) continue;
                L.btn[i] = G::RectF(bx + vis * (bw + bgap), by, bw, bh);
                L.btnOn[i] = true;
                vis++;
            }
            L.hasButtons = true;
            x += btnsW;
        }
        x += gap;
    }
    return L;
}

// -1 none, 0..2 buttons, 3 cover, 4 text
static int HitTestArea(int px, int py) {
    HWND hwnd = g_hwnd;
    if (!hwnd) return -1;
    RECT rc;
    GetClientRect(hwnd, &rc);
    Layout L = ComputeLayout((float)rc.right, (float)rc.bottom);
    const G::REAL fx = (G::REAL)px, fy = (G::REAL)py;
    if (L.hasButtons)
        for (int i = 0; i < 3; i++)
            if (L.btnOn[i] && L.btn[i].Contains(fx, fy)) return i;
    if (g_set.openPopupOn != 1 && L.cover.Contains(fx, fy)) return AREA_COVER;
    if (g_set.openPopupOn != 0 && L.text.Contains(fx, fy)) return AREA_TEXT;
    return -1;
}

// ================================================================ drawing helpers

static void AddRoundRect(G::GraphicsPath& p, const G::RectF& r, float rad) {
    float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}

using DrawFn = void (*)(G::Graphics&, int, int);

static void PaintLayered(HWND hwnd, int w, int h, POINT* dst, DrawFn fn, BYTE alpha = 255) {
    if (!hwnd || w <= 0 || h <= 0) return;

    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ old = SelectObject(mem, dib);
        {
            // GDI+ draws straight into the DIB memory (premultiplied ARGB)
            G::Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            G::Graphics g(&surface);
            fn(g, w, h);
        }
        POINT ptSrc{0, 0};
        SIZE sz{w, h};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, screen, dst, &sz, mem, &ptSrc, 0, &bf, ULW_ALPHA);
        SelectObject(mem, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

// Same as PaintLayered, but for a normal (non-layered) window: the premultiplied-alpha bitmap is blitted
// to the window, so the DWM accent (acrylic) shows through the transparent pixels.
static void PaintGdi(HWND hwnd, int w, int h, DrawFn fn) {
    if (!hwnd || w <= 0 || h <= 0) return;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ old = SelectObject(mem, dib);
        {
            G::Bitmap surface(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            G::Graphics g(&surface);
            fn(g, w, h);
        }
        GdiFlush();
        if (HDC wdc = GetDC(hwnd)) {
            BitBlt(wdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
            ReleaseDC(hwnd, wdc);
        }
        SelectObject(mem, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

static float Smooth(float t) {
    t = t < 0 ? 0 : (t > 1 ? 1 : t);
    return t * t * (3 - 2 * t);
}

// ================================================================ theme color

static bool IsSystemLightTheme() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return false;
}

static void HsvToRgb(float h, float sat, float v, BYTE& r, BYTE& g, BYTE& b) {
    float c = v * sat;
    float hh = fmodf(h, 360.0f) / 60.0f;
    float x = c * (1 - fabsf(fmodf(hh, 2.0f) - 1));
    float rr = 0, gg = 0, bb = 0;
    if (hh < 1) { rr = c; gg = x; }
    else if (hh < 2) { rr = x; gg = c; }
    else if (hh < 3) { gg = c; bb = x; }
    else if (hh < 4) { gg = x; bb = c; }
    else if (hh < 5) { rr = x; bb = c; }
    else { rr = c; bb = x; }
    float m = v - c;
    r = (BYTE)((rr + m) * 255);
    g = (BYTE)((gg + m) * 255);
    b = (BYTE)((bb + m) * 255);
}

static void RgbToHsv(BYTE r, BYTE g, BYTE b, float& h, float& sat, float& v) {
    float rr = r / 255.0f, gg = g / 255.0f, bb = b / 255.0f;
    float mx = max(rr, max(gg, bb)), mn = min(rr, min(gg, bb)), d = mx - mn;
    v = mx;
    sat = mx > 0 ? d / mx : 0;
    h = 0;
    if (d > 1e-5f) {
        if (mx == rr) h = 60.0f * fmodf((gg - bb) / d, 6.0f);
        else if (mx == gg) h = 60.0f * ((bb - rr) / d + 2.0f);
        else h = 60.0f * ((rr - gg) / d + 4.0f);
        if (h < 0) h += 360.0f;
    }
}

static void GetThemeColor(BYTE& r, BYTE& g, BYTE& b) {
    bool light = IsSystemLightTheme();
    if (g_set.miniTextTheme && g_hasAccent) {
        r = g_accR;
        g = g_accG;
        b = g_accB;
        if (light) {
            float h, sat, v;
            RgbToHsv(r, g, b, h, sat, v);
            if (sat > 0.08f) sat = min(1.0f, sat * 1.35f + 0.15f);
            v = min(v, 0.42f);
            HsvToRgb(h, sat, v, r, g, b);
        }
        return;
    }
    if (light) {
        r = 18;
        g = 18;
        b = 18;
    } else {
        r = 255;
        g = 255;
        b = 255;
    }
}

// ================================================================ background

// Scales premultiplied pixels by `factor` and fades them out towards the left / right edges.
static void FadeBitmap(G::Bitmap& bmp, int w, int h, float factor, float fadeW) {
    G::BitmapData bd{};
    G::Rect br(0, 0, w, h);
    if (bmp.LockBits(&br, G::ImageLockModeRead | G::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) != G::Ok) return;
    for (int y = 0; y < h; y++) {
        BYTE* row = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
        for (int x = 0; x < w; x++) {
            float edge = 1.0f;
            if (fadeW >= 1.0f) edge = min(Smooth(x / fadeW), Smooth((w - 1 - x) / fadeW));
            float f = factor * edge;
            BYTE* px = row + x * 4;
            px[0] = (BYTE)(px[0] * f);
            px[1] = (BYTE)(px[1] * f);
            px[2] = (BYTE)(px[2] * f);
            px[3] = (BYTE)(px[3] * f);
        }
    }
    bmp.UnlockBits(&bd);
}

// Blurred cover (or a plain tint of the theme color when `solid`) stretched over the background rectangle.
static void BuildBackground(int w, int h, bool solid) {
    g_bg.reset();
    g_bgW = w;
    g_bgH = h;
    g_bgDirty = false;
    if ((!solid && !g_cover) || w < 8 || h < 8) return;

    const float blurDiv = 2.0f + g_set.blurStrength * 0.2f;
    const int sw = max(8, (int)(w / blurDiv)), sh = max(3, (int)(h / blurDiv));

    G::Bitmap smallBmp(sw, sh, PixelFormat32bppPARGB);
    if (solid) {
        BYTE r0, g0, b0;
        GetThemeColor(r0, g0, b0);
        G::Graphics gs(&smallBmp);
        G::LinearGradientBrush lg(G::RectF(0, 0, (G::REAL)sw, (G::REAL)sh), G::Color(255, r0, g0, b0),
                                  G::Color(255, (BYTE)(r0 * 0.55f), (BYTE)(g0 * 0.55f), (BYTE)(b0 * 0.55f)),
                                  G::LinearGradientModeVertical);
        gs.FillRectangle(&lg, G::RectF(0, 0, (G::REAL)sw, (G::REAL)sh));
    } else {
        const int CW = (int)g_cover->GetWidth(), CH = (int)g_cover->GetHeight();
        G::BitmapData cd{}, sd{};
        G::Rect cr(0, 0, CW, CH), sr(0, 0, sw, sh);
        if (g_cover->LockBits(&cr, G::ImageLockModeRead, PixelFormat32bppPARGB, &cd) != G::Ok) return;
        if (smallBmp.LockBits(&sr, G::ImageLockModeWrite, PixelFormat32bppPARGB, &sd) != G::Ok) {
            g_cover->UnlockBits(&cd);
            return;
        }
        // box-average the whole cover into a tiny image = strong blur (the cover is stretched over the area)
        for (int y = 0; y < sh; y++) {
            BYTE* drow = (BYTE*)sd.Scan0 + (size_t)y * sd.Stride;
            int y0 = y * CH / sh, y1 = max(y0 + 1, (y + 1) * CH / sh);
            for (int x = 0; x < sw; x++) {
                int x0 = x * CW / sw, x1 = max(x0 + 1, (x + 1) * CW / sw);
                long sb = 0, sg = 0, sr2 = 0, n = 0;
                for (int yy = y0; yy < y1; yy++) {
                    const BYTE* srow = (const BYTE*)cd.Scan0 + (size_t)yy * cd.Stride;
                    for (int xx = x0; xx < x1; xx++) {
                        sb += srow[xx * 4];
                        sg += srow[xx * 4 + 1];
                        sr2 += srow[xx * 4 + 2];
                        n++;
                    }
                }
                if (n == 0) n = 1;
                drow[x * 4] = (BYTE)(sb / n);
                drow[x * 4 + 1] = (BYTE)(sg / n);
                drow[x * 4 + 2] = (BYTE)(sr2 / n);
                drow[x * 4 + 3] = 255;
            }
        }
        smallBmp.UnlockBits(&sd);
        g_cover->UnlockBits(&cd);
    }

    auto big = std::make_unique<G::Bitmap>(w, h, PixelFormat32bppPARGB);
    {
        G::Graphics gb(big.get());
        gb.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
        gb.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        G::ImageAttributes ia;
        ia.SetWrapMode(G::WrapModeTileFlipXY);
        gb.DrawImage(&smallBmp, G::Rect(0, 0, w, h), 0, 0, sw, sh, G::UnitPixel, &ia);
    }
    float fadeW = min(g_set.bgFade * (float)g_scale, w * 0.5f);
    FadeBitmap(*big, w, h, g_set.bgOpacity / 100.0f * 0.8f, fadeW);
    g_bg = std::move(big);
}

// Background of the expanded menu: blurred cover (or theme tint) stretched to the size of the menu.
static void BuildPopupBackground(int w, int h, bool light) {
    g_popupBg.reset();
    g_popupBgDirty = false;
    g_popupBgLight = light;
    const bool tint = g_set.popupBgMode == 2;
    if (g_set.popupBgMode == 0 || (!tint && !g_cover) || w < 8 || h < 8) return;

    auto out = std::make_unique<G::Bitmap>(w, h, PixelFormat32bppPARGB);
    const float dw = (float)w, dh = (float)h;
    {
        G::Graphics g(out.get());
        g.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        if (tint) {
            BYTE r0, g0, b0;
            GetThemeColor(r0, g0, b0);
            G::LinearGradientBrush lg(G::RectF(0, 0, dw, dh), G::Color(255, r0, g0, b0),
                                      G::Color(255, (BYTE)(r0 * 0.55f), (BYTE)(g0 * 0.55f), (BYTE)(b0 * 0.55f)),
                                      G::LinearGradientModeVertical);
            g.FillRectangle(&lg, 0.0f, 0.0f, dw, dh);
        } else {
            // blur = shrink the cover to a few pixels and stretch it back
            const int CW = (int)g_cover->GetWidth();
            const int n = max(6, (int)(CW / (1.0f + g_set.popupBgBlur * 0.3f)));
            G::Bitmap smallBmp(n, n, PixelFormat32bppPARGB);
            {
                G::Graphics gs(&smallBmp);
                gs.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
                gs.SetPixelOffsetMode(G::PixelOffsetModeHalf);
                gs.DrawImage(g_cover.get(), G::RectF(0, 0, (G::REAL)n, (G::REAL)n));
            }
            G::ImageAttributes ia;
            ia.SetWrapMode(G::WrapModeTileFlipXY);
            g.DrawImage(&smallBmp, G::Rect(0, 0, w, h), 0, 0, n, n, G::UnitPixel, &ia);
        }
    }

    // brightness and density
    G::BitmapData bd{};
    G::Rect all(0, 0, w, h);
    if (out->LockBits(&all, G::ImageLockModeRead | G::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) != G::Ok) return;
    const float bright = g_set.popupBgBright / 100.0f, density = g_set.popupBgDensity / 100.0f;
    for (int y = 0; y < h; y++) {
        BYTE* row = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
        for (int x = 0; x < w; x++) {
            BYTE* p = row + x * 4;
            const float white = light ? p[3] * (1.0f - bright) : 0.0f;
            for (int c = 0; c < 3; c++) p[c] = (BYTE)((p[c] * bright + white) * density);
            p[3] = (BYTE)(p[3] * density);
        }
    }
    out->UnlockBits(&bd);
    g_popupBg = std::move(out);
}

// ---- background cross-fade
static int BgFadeMs() {
    return (g_set.bgCrossfade && g_set.bgCrossfadeSpeed > 0) ? 2000 - (g_set.bgCrossfadeSpeed - 1) * 1900 / 99 : 0;
}

static void ResetBgFade() {
    g_bgFadeStart = 0;
    g_fadeMini = BgFade{};
    g_fadePopup = BgFade{};
}

// Keeps what is on screen now as the starting picture. A fade already running continues from its current frame.
static void HoldBackground(BgFade& f, std::unique_ptr<G::Bitmap>& current) {
    f.prev = (g_bgFadeStart && f.mix) ? std::move(f.mix) : std::move(current);
    f.mix.reset();
    current.reset();
}

// Draws the background, or the in-between frame while the fade is running.
static void DrawFadedBg(G::Graphics& g, BgFade& f, G::Bitmap* current, int w, int h) {
    const G::RectF all(0, 0, (G::REAL)w, (G::REAL)h);
    const int ms = BgFadeMs();
    const DWORD passed = GetTickCount() - g_bgFadeStart;
    if (!g_bgFadeStart || ms <= 0 || passed >= (DWORD)ms || !f.prev || (int)f.prev->GetWidth() != w ||
        (int)f.prev->GetHeight() != h) {
        f.mix.reset();
        if (current) g.DrawImage(current, all);
        return;
    }
    const int t = (int)(Smooth(passed / (float)ms) * 256);
    if (!f.mix || (int)f.mix->GetWidth() != w || (int)f.mix->GetHeight() != h)
        f.mix = std::make_unique<G::Bitmap>(w, h, PixelFormat32bppPARGB);
    if (current && ((int)current->GetWidth() != w || (int)current->GetHeight() != h)) current = nullptr;

    // per-pixel mix of premultiplied colors, so semi-transparent pictures do not flash or darken midway
    G::Rect r(0, 0, w, h);
    G::BitmapData a{}, b{}, o{};
    if (f.prev->LockBits(&r, G::ImageLockModeRead, PixelFormat32bppPARGB, &a) != G::Ok) return;
    const bool hasNew = current && current->LockBits(&r, G::ImageLockModeRead, PixelFormat32bppPARGB, &b) == G::Ok;
    if (f.mix->LockBits(&r, G::ImageLockModeWrite, PixelFormat32bppPARGB, &o) == G::Ok) {
        for (int y = 0; y < h; y++) {
            const BYTE* pa = (const BYTE*)a.Scan0 + (size_t)y * a.Stride;
            const BYTE* pb = hasNew ? (const BYTE*)b.Scan0 + (size_t)y * b.Stride : nullptr;
            BYTE* po = (BYTE*)o.Scan0 + (size_t)y * o.Stride;
            for (int i = 0; i < w * 4; i++) po[i] = (BYTE)((pa[i] * (256 - t) + (pb ? pb[i] : 0) * t) >> 8);
        }
        f.mix->UnlockBits(&o);
    }
    if (hasNew) current->UnlockBits(&b);
    f.prev->UnlockBits(&a);
    g.DrawImage(f.mix.get(), all);
}

// ================================================================ player drawing

static void DrawButtonIcon(G::Graphics& g, int idx, const G::RectF& r, const G::SolidBrush& br) {
    float s = min(r.Width, r.Height) / 28.0f * g_set.iconScale / 100.0f;  // icon scales with the button size
    float cx = r.X + r.Width / 2, cy = r.Y + r.Height / 2;
    float h = 7 * s;
    float bar = 2 * s;

    if (idx == 0) {  // previous
        g.FillRectangle(&br, cx - h, cy - h, bar, 2 * h);
        G::PointF p[3] = {{cx + h, cy - h}, {cx + h, cy + h}, {cx - h + 3 * s, cy}};
        g.FillPolygon(&br, p, 3);
    } else if (idx == 2) {  // next
        g.FillRectangle(&br, cx + h - bar, cy - h, bar, 2 * h);
        G::PointF p[3] = {{cx - h, cy - h}, {cx - h, cy + h}, {cx + h - 3 * s, cy}};
        g.FillPolygon(&br, p, 3);
    } else if (g_playing) {  // pause
        float bw = 3 * s;
        g.FillRectangle(&br, cx - 4.5f * s, cy - h, bw, 2 * h);
        g.FillRectangle(&br, cx + 1.5f * s, cy - h, bw, 2 * h);
    } else {  // play
        G::PointF p[3] = {{cx - h + s, cy - h}, {cx - h + s, cy + h}, {cx + h, cy}};
        g.FillPolygon(&br, p, 3);
    }
}

static G::Color Lighten(BYTE r, BYTE g, BYTE b, BYTE a) {
    return G::Color(a, (BYTE)((r + 255) / 2), (BYTE)((g + 255) / 2), (BYTE)((b + 255) / 2));
}

static void DrawEq(G::Graphics& g, const G::RectF& eq, BYTE cr, BYTE cg, BYTE cb) {
    const int nb = g_set.eqBars;
    const int style_ = g_set.eqStyle;
    float s = (float)g_scale * EqScaleK();
    float baseY = eq.Y + eq.Height;
    G::Color topC(255, cr, cg, cb), botC(150, cr, cg, cb);

    switch (style_) {
        case EQ_BARS:  // classic
        case EQ_THIN:  // thin
        case EQ_RAINBOW:    // rainbow
{  // pill
            int st = style_;
            float bw = (st == EQ_THIN ? 2.0f : 3.0f) * s;
            float gap = (st == EQ_THIN ? 3.0f : 2.0f) * s;
            for (int i = 0; i < nb; i++) {
                BYTE pr = cr, pg = cg, pb = cb;
                if (st == EQ_RAINBOW) {
                    if (g_set.miniTextTheme && g_hasAccent) {  // follow the cover tone
                        float hh, ss, vv;
                        RgbToHsv(cr, cg, cb, hh, ss, vv);
                        float tt = nb > 1 ? i / (float)(nb - 1) : 0.5f;
                        HsvToRgb(hh + (tt - 0.5f) * 110.0f + 360.0f, min(0.85f, max(0.35f, ss)), 1.0f, pr, pg, pb);
                    } else {
                        HsvToRgb(i * 300.0f / (nb - 1), 0.62f, 1.0f, pr, pg, pb);
                    }
                }
                G::LinearGradientBrush grad(G::PointF(0, eq.Y), G::PointF(0, baseY), G::Color(255, pr, pg, pb),
                                            G::Color(150, pr, pg, pb));
                float x = eq.X + i * (bw + gap);
                float bh = max(2 * s, g_bars[i] * eq.Height);
                float rad = min(bw, bh) / 2;
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x, baseY - bh, bw, bh), rad);
                g.FillPath(&grad, &bp);
                if (g_caps[i] - g_bars[i] > 0.05f) {
                    G::SolidBrush capB(Lighten(pr, pg, pb, 235));
                    float cy = baseY - g_caps[i] * eq.Height - 3 * s;
                    g.FillRectangle(&capB, x, cy, bw, 1.6f * s);
                }
            }
            break;
        }
        case EQ_MIRROR: {  // mirrored from the center line
            float bw = 3 * s, gap = 2 * s;
            float cy = eq.Y + eq.Height / 2, half = eq.Height / 2;
            G::LinearGradientBrush grad(G::PointF(0, eq.Y), G::PointF(0, baseY), botC, topC);
            grad.SetBlendTriangularShape(0.5f);
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(1.2f * s, g_bars[i] * half);
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x, cy - bh, bw, bh * 2), min(bw, bh * 2) / 2);
                g.FillPath(&grad, &bp);
            }
            break;
        }
        case EQ_WAVE:  // smooth wave
        case EQ_MOUNTAIN: {  // angular mountains
            bool smooth = style_ == EQ_WAVE;
            G::PointF pts[EQ_MAX];
            for (int i = 0; i < nb; i++) {
                float lvl = max(0.06f, g_bars[i]);
                pts[i] = G::PointF(eq.X + eq.Width * i / (float)(nb - 1), baseY - lvl * eq.Height);
            }
            G::GraphicsState st = g.Save();
            g.SetClip(G::RectF(eq.X - 2 * s, eq.Y - 2 * s, eq.Width + 4 * s, eq.Height + 2 * s + 1));

            G::GraphicsPath area;
            if (smooth) area.AddCurve(pts, nb, 0.5f);
            else area.AddLines(pts, nb);
            area.AddLine(pts[nb - 1].X, pts[nb - 1].Y, pts[nb - 1].X, baseY);
            area.AddLine(pts[nb - 1].X, baseY, pts[0].X, baseY);
            area.CloseFigure();
            G::LinearGradientBrush fillB(G::PointF(0, eq.Y), G::PointF(0, baseY), G::Color(200, cr, cg, cb),
                                         G::Color(15, cr, cg, cb));
            g.FillPath(&fillB, &area);

            G::GraphicsPath line;
            if (smooth) line.AddCurve(pts, nb, 0.5f);
            else line.AddLines(pts, nb);
            G::Pen pen(G::Color(255, cr, cg, cb), 1.6f * s);
            pen.SetLineJoin(G::LineJoinRound);
            g.DrawPath(&pen, &line);

            g.Restore(st);
            break;
        }
        case EQ_SQUARES: {  // square pixels
            const int rows = 6;
            float pitchX = 6 * s, cell = 4.4f * s;
            float rowPitch = eq.Height / rows;
            float dd = max(1.6f * s, min(cell, rowPitch - 1.0f * s));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * pitchX;
                int lit = g_bars[i] > 0.03f ? (int)ceilf(g_bars[i] * rows) : 0;
                for (int k = 0; k < rows; k++) {
                    float cy = baseY - (k + 0.5f) * rowPitch;
                    float tt = k / (float)(rows - 1);
                    G::Color c = k < lit ? G::Color((BYTE)(140 + 115 * tt), cr, cg, cb) : G::Color(28, cr, cg, cb);
                    G::SolidBrush sb(c);
                    G::GraphicsPath sp;
                    AddRoundRect(sp, G::RectF(x, cy - dd / 2, dd, dd), 0.8f * s);
                    g.FillPath(&sb, &sp);
                }
            }
            break;
        }
        case EQ_RIBBON: {  // symmetric ribbon
            float cy = eq.Y + eq.Height / 2, half = eq.Height / 2;
            G::PointF up[EQ_MAX], dnRev[EQ_MAX];
            for (int i = 0; i < nb; i++) {
                float lvl = max(0.05f, g_bars[i]);
                float x = eq.X + eq.Width * i / (float)(nb - 1);
                up[i] = G::PointF(x, cy - lvl * half);
                dnRev[nb - 1 - i] = G::PointF(x, cy + lvl * half);
            }
            G::GraphicsState st = g.Save();
            g.SetClip(G::RectF(eq.X - 2 * s, eq.Y - 1 * s, eq.Width + 4 * s, eq.Height + 2 * s));
            G::GraphicsPath rib;
            rib.AddCurve(up, nb, 0.5f);
            rib.AddCurve(dnRev, nb, 0.5f);
            rib.CloseFigure();
            G::LinearGradientBrush fillB(G::PointF(0, eq.Y), G::PointF(0, baseY), G::Color(60, cr, cg, cb),
                                         G::Color(230, cr, cg, cb));
            fillB.SetBlendTriangularShape(0.5f);
            g.FillPath(&fillB, &rib);
            G::Pen pen(G::Color(255, cr, cg, cb), 1.2f * s);
            pen.SetLineJoin(G::LineJoinRound);
            g.DrawPath(&pen, &rib);
            g.Restore(st);
            break;
        }
        case EQ_CAPSULE: {  // plain flat capsules
            float bw = 4 * s, gap = 2.5f * s;
            G::SolidBrush cb2(G::Color(235, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(bw, g_bars[i] * eq.Height);
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x, baseY - bh, bw, bh), bw / 2);
                g.FillPath(&cb2, &bp);
            }
            break;
        }
        case EQ_NEONCLEAN: {  // neon core without the glow
            float bw = 2.4f * s, gap = 3.0f * s;
            G::SolidBrush core(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2 * s, g_bars[i] * eq.Height);
                G::GraphicsPath cp;
                AddRoundRect(cp, G::RectF(x, baseY - bh, bw, bh), min(bw, bh) / 2);
                g.FillPath(&core, &cp);
            }
            break;
        }
        case EQ_CAPSULEMIRROR: {  // plain flat capsules, mirrored from the center line
            float bw = 4 * s, gap = 2.5f * s;
            float cy = eq.Y + eq.Height / 2, half = eq.Height / 2;
            G::SolidBrush cb2(G::Color(235, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(bw / 2, g_bars[i] * half);
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x, cy - bh, bw, bh * 2), bw / 2);
                g.FillPath(&cb2, &bp);
            }
            break;
        }
        case EQ_WAVEFORM: {  // sound track: thin mirrored lines with round caps
            float bw = 2.0f * s, gap = 1.4f * s;
            float cy = eq.Y + eq.Height / 2, half = eq.Height / 2;
            G::Pen pen(G::Color(235, cr, cg, cb), bw);
            pen.SetStartCap(G::LineCapRound);
            pen.SetEndCap(G::LineCapRound);
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap) + bw / 2;
                float hh = max(0.6f * s, g_bars[i] * half);
                g.DrawLine(&pen, x, cy - hh, x, cy + hh);
            }
            break;
        }
        case EQ_BUBBLES: {  // bubbles
            float pitch = 7 * s, maxD = 6.4f * s;
            G::SolidBrush bb(G::Color(215, cr, cg, cb));
            float cy = eq.Y + eq.Height / 2;
            for (int i = 0; i < nb; i++) {
                float d = max(1.6f * s, g_bars[i] * min(maxD, eq.Height));
                float cx = eq.X + i * pitch + maxD / 2;
                g.FillEllipse(&bb, cx - d / 2, cy - d / 2, d, d);
            }
            break;
        }
        case EQ_STEPS: {  // stepped area
            float xw = eq.Width / nb;
            std::vector<G::PointF> pts;
            pts.push_back(G::PointF(eq.X, baseY));
            for (int i = 0; i < nb; i++) {
                float y = baseY - max(1.5f * s, g_bars[i] * eq.Height);
                pts.push_back(G::PointF(eq.X + i * xw, y));
                pts.push_back(G::PointF(eq.X + (i + 1) * xw, y));
            }
            pts.push_back(G::PointF(eq.X + eq.Width, baseY));
            G::LinearGradientBrush fb(G::PointF(0, eq.Y), G::PointF(0, baseY), G::Color(220, cr, cg, cb),
                                      G::Color(30, cr, cg, cb));
            g.FillPolygon(&fb, pts.data(), (int)pts.size());
            G::Pen pen(G::Color(255, cr, cg, cb), 1.4f * s);
            pen.SetLineJoin(G::LineJoinMiter);
            g.DrawLines(&pen, pts.data() + 1, (int)pts.size() - 2);
            break;
        }
        case EQ_GLASS: {  // glass: translucent body + bright top edge
            float bw = 4 * s, gap = 2 * s;
            G::SolidBrush body(G::Color(70, cr, cg, cb));
            G::SolidBrush cap(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2.5f * s, g_bars[i] * eq.Height);
                G::GraphicsPath bp, cp;
                AddRoundRect(bp, G::RectF(x, baseY - bh, bw, bh), min(1.5f * s, bh / 2));
                g.FillPath(&body, &bp);
                AddRoundRect(cp, G::RectF(x, baseY - bh, bw, 1.8f * s), 0.9f * s);
                g.FillPath(&cap, &cp);
            }
            break;
        }
        case EQ_SQ_THIN:
        case EQ_SQ_MED:
        case EQ_SQ_NORM: {  // sharp Win10 bars (thin / normal / medium)
            float bw = (style_ == EQ_SQ_THIN ? 2.0f : (style_ == EQ_SQ_NORM ? 2.8f : 3.6f)) * s;
            float gap = (style_ == EQ_SQ_THIN ? 3.0f : (style_ == EQ_SQ_NORM ? 2.7f : 2.4f)) * s;
            G::SolidBrush cb2(G::Color(245, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2.0f * s, g_bars[i] * eq.Height);
                g.FillRectangle(&cb2, x, baseY - bh, bw, bh);
            }
            break;
        }
        case EQ_SYM_THIN:
        case EQ_SYM_MED:
        case EQ_SYM_NORM: {  // sharp Win10 symmetric bars (thin / normal / medium)
            float bw = (style_ == EQ_SYM_THIN ? 2.0f : (style_ == EQ_SYM_NORM ? 2.8f : 3.6f)) * s;
            float gap = (style_ == EQ_SYM_THIN ? 3.0f : (style_ == EQ_SYM_NORM ? 2.7f : 2.4f)) * s;
            float cy = eq.Y + eq.Height / 2, half = eq.Height / 2;
            G::SolidBrush cb2(G::Color(245, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(1.0f * s, g_bars[i] * half);
                g.FillRectangle(&cb2, x, cy - bh, bw, bh * 2);
            }
            break;
        }
    }
}

static void DrawGlyphIcon(G::Graphics& g, int idx, const G::RectF& r, const G::SolidBrush& br) {
    float px = min(r.Width, r.Height) * 0.62f * g_set.iconScale / 100.0f;
    G::Font f(L"Segoe MDL2 Assets", px, G::FontStyleRegular, G::UnitPixel);
    G::StringFormat sf;
    sf.SetAlignment(G::StringAlignmentCenter);
    sf.SetLineAlignment(G::StringAlignmentCenter);
    sf.SetFormatFlags(G::StringFormatFlagsNoWrap);
    const wchar_t* gl = idx == 0 ? L"\uE892" : (idx == 2 ? L"\uE893" : (g_playing ? L"\uE769" : L"\uE768"));
    g.DrawString(gl, -1, &f, r, &sf, &br);
}

// highlights and fills go to `g`, the icons to `gi` (so the gradient can be applied to the icons alone)
static void DrawButtons(G::Graphics& g, G::Graphics& gi, const Layout& L, BYTE cr, BYTE cg, BYTE cb) {
    const float s = (float)g_scale;
    const int st = g_set.btnStyle;
    const bool lightTone = (cr * 299 + cg * 587 + cb * 114) / 1000 > 150;
    const BYTE dk = lightTone ? 22 : 255;  // icon color on a solid accent button
    const bool glyph = g_set.iconSet == 1 || st == 7 || st == 8 || st == 9;

    int first = -1, last = -1;
    for (int i = 0; i < 3; i++)
        if (L.btnOn[i]) {
            if (first < 0) first = i;
            last = i;
        }
    if (first < 0) return;

    if (st == 6) {  // one capsule behind all visible buttons
        G::RectF u(L.btn[first].X, L.btn[first].Y, L.btn[last].X + L.btn[last].Width - L.btn[first].X,
                   L.btn[first].Height);
        u.Inflate(-1.5f * s, -2.5f * s);
        G::GraphicsPath gp;
        AddRoundRect(gp, u, u.Height / 2);
        G::SolidBrush gb(G::Color(g_has ? 40 : 20, cr, cg, cb));
        g.FillPath(&gb, &gp);
    }

    for (int i = 0; i < 3; i++) {
        if (!L.btnOn[i]) continue;
        const bool hov = g_hover == i && g_has;
        const bool prs = g_pressed == i && g_has;
        const G::RectF full = L.btn[i];
        G::RectF f = full;
        f.Inflate(-2.5f * s, -2.5f * s);
        G::Color iconC(g_has ? 255 : 90, cr, cg, cb);

        switch (st) {
            case 1: {  // filled circles
                G::SolidBrush b(G::Color(hov ? 95 : (i == 1 ? 64 : 38), cr, cg, cb));
                g.FillEllipse(&b, f);
                break;
            }
            case 2: {  // rounded squares
                G::SolidBrush b(G::Color(hov ? 95 : (i == 1 ? 64 : 38), cr, cg, cb));
                G::GraphicsPath p;
                AddRoundRect(p, f, 6 * s);
                g.FillPath(&b, &p);
                break;
            }
            case 3: {  // rings
                if (hov) {
                    G::SolidBrush b(G::Color(40, cr, cg, cb));
                    g.FillEllipse(&b, f);
                }
                G::Pen pen(G::Color(g_has ? (hov ? 255 : 160) : 60, cr, cg, cb), 1.3f * s);
                g.DrawEllipse(&pen, f);
                break;
            }
            case 4: {  // bright play button, the others plain
                if (i == 1) {
                    G::SolidBrush b(hov ? Lighten(cr, cg, cb, 255) : G::Color(g_has ? 255 : 90, cr, cg, cb));
                    g.FillEllipse(&b, f);
                    iconC = G::Color(g_has ? 255 : 130, dk, dk, dk);
                } else if (hov) {
                    G::SolidBrush b(G::Color(45, cr, cg, cb));
                    g.FillEllipse(&b, f);
                }
                break;
            }
            case 5: {  // glass: translucent fill + thin outline
                G::SolidBrush b(G::Color(hov ? 66 : 30, cr, cg, cb));
                g.FillEllipse(&b, f);
                G::Pen pen(G::Color(g_has ? 100 : 40, cr, cg, cb), 1.0f * s);
                g.DrawEllipse(&pen, f);
                break;
            }
            case 6: {  // group capsule: only hover highlight
                if (hov) {
                    G::SolidBrush b(G::Color(60, cr, cg, cb));
                    g.FillEllipse(&b, f);
                }
                break;
            }
            case 7: {  // Windows 10: flat glyphs, square highlight like the taskbar thumbnail buttons
                if (hov || prs) {
                    G::SolidBrush b(G::Color(prs ? 58 : 34, 255, 255, 255));
                    g.FillRectangle(&b, full);
                }
                break;
            }
            case 8: {  // Windows 10: Play inside a ring, prev / next flat
                if (i == 1) {
                    if (hov || prs) {
                        G::SolidBrush b(G::Color(prs ? 70 : 40, cr, cg, cb));
                        g.FillEllipse(&b, f);
                    }
                    G::Pen pen(G::Color(g_has ? (hov ? 255 : 210) : 70, cr, cg, cb), 1.5f * s);
                    g.DrawEllipse(&pen, f);
                } else if (hov || prs) {
                    G::SolidBrush b(G::Color(prs ? 58 : 34, 255, 255, 255));
                    g.FillRectangle(&b, full);
                }
                break;
            }
            case 9: {  // Windows 10: highlight in the accent color with a thin frame
                if (hov || prs) {
                    G::SolidBrush b(G::Color(prs ? 120 : 70, cr, cg, cb));
                    g.FillRectangle(&b, full);
                    G::Pen pen(G::Color(150, cr, cg, cb), 1.0f);
                    g.DrawRectangle(&pen, full.X + 0.5f, full.Y + 0.5f, full.Width - 1, full.Height - 1);
                }
                break;
            }
            case 10: {  // underline on hover
                if (hov) {
                    G::SolidBrush b(G::Color(255, cr, cg, cb));
                    float lw = full.Width * 0.5f;
                    g.FillRectangle(&b, full.X + (full.Width - lw) / 2, full.Y + full.Height - 3.5f * s, lw, 2 * s);
                }
                break;
            }
            case 11: {  // every button is a solid disk
                G::SolidBrush b(G::Color(g_has ? (hov ? 255 : 225) : 80, cr, cg, cb));
                g.FillEllipse(&b, f);
                iconC = G::Color(g_has ? 255 : 140, dk, dk, dk);
                break;
            }
            case 12: {  // soft squares
                G::SolidBrush b(G::Color(hov ? 70 : 30, cr, cg, cb));
                G::GraphicsPath p;
                AddRoundRect(p, f, 3 * s);
                g.FillPath(&b, &p);
                break;
            }
            default: {  // plain icons
                if (hov) {
                    G::SolidBrush b(G::Color(45, 255, 255, 255));
                    G::GraphicsPath p;
                    AddRoundRect(p, full, 4 * s);
                    g.FillPath(&b, &p);
                }
                break;
            }
        }
        G::SolidBrush icon(iconC);
        if (glyph) DrawGlyphIcon(gi, i, full, icon);
        else DrawButtonIcon(gi, i, full, icon);
    }
}

// full opacity at y0, reduced by `amount` at y1
static void FadeVertical(G::Bitmap& bmp, int w, int h, float y0, float y1, float amount) {
    G::BitmapData bd{};
    G::Rect br(0, 0, w, h);
    if (bmp.LockBits(&br, G::ImageLockModeRead | G::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) != G::Ok) return;
    const float span = max(1.0f, y1 - y0);
    for (int y = 0; y < h; y++) {
        float t = (y - y0) / span;
        t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
        const float f = 1.0f - amount * t;
        BYTE* row = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
        for (int x = 0; x < w * 4; x++) row[x] = (BYTE)(row[x] * f);
    }
    bmp.UnlockBits(&bd);
}

// With the gradient on, the icons are drawn into a temporary bitmap and faded; highlights stay solid.
static void DrawButtonLayer(G::Graphics& g, const Layout& L, BYTE cr, BYTE cg, BYTE cb) {
    if (g_set.buttonFade == 0) {
        DrawButtons(g, g, L, cr, cg, cb);
        return;
    }
    G::RectF u;
    bool first = true;
    for (int i = 0; i < 3; i++) {
        if (!L.btnOn[i]) continue;
        if (first) u = L.btn[i];
        else G::RectF::Union(u, u, L.btn[i]);
        first = false;
    }
    if (first) return;
    const int x0 = (int)floorf(u.X) - 2, y0 = (int)floorf(u.Y) - 2;
    const int bw = (int)ceilf(u.Width) + 5, bh = (int)ceilf(u.Height) + 5;
    G::Bitmap tmp(bw, bh, PixelFormat32bppPARGB);
    {
        G::Graphics gt(&tmp);
        gt.SetSmoothingMode(G::SmoothingModeAntiAlias);
        gt.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
        gt.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        gt.Clear(G::Color(0, 0, 0, 0));
        gt.TranslateTransform((G::REAL)-x0, (G::REAL)-y0);
        DrawButtons(g, gt, L, cr, cg, cb);
    }
    // the fade spans the height of the icons, not of the whole button
    const G::RectF& b = L.btn[L.btnOn[1] ? 1 : (L.btnOn[0] ? 0 : 2)];
    const float half = min(b.Width, b.Height) * 0.25f * g_set.iconScale / 100.0f;
    const float cy = b.Y + b.Height / 2 - y0;
    FadeVertical(tmp, bw, bh, cy - half, cy + half, g_set.buttonFade / 100.0f);
    g.DrawImage(&tmp, x0, y0, bw, bh);
}

// The equalizer is drawn at its natural width; when it is stretched or made translucent it goes through a
// temporary bitmap.
static void DrawEqLayer(G::Graphics& g, const Layout& L, BYTE cr, BYTE cg, BYTE cb) {
    const float s = (float)g_scale;
    const G::RectF& eq = L.eq;
    const float kx = L.eqNatW > 1 ? eq.Width / L.eqNatW : 1.0f;
    const int op = g_set.eqOpacity;
    if (g_set.eqFade == 0 && op >= 100 && fabsf(kx - 1.0f) < 0.01f) {
        DrawEq(g, eq, cr, cg, cb);
        return;
    }
    const float m = 4 * s;
    const int bw = (int)ceilf(L.eqNatW + 2 * m), bh = (int)ceilf(eq.Height + 2 * m);
    if (bw < 2 || bh < 2) return;
    G::Bitmap tmp(bw, bh, PixelFormat32bppPARGB);
    {
        G::Graphics gt(&tmp);
        gt.SetSmoothingMode(G::SmoothingModeAntiAlias);
        gt.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        gt.Clear(G::Color(0, 0, 0, 0));
        DrawEq(gt, G::RectF(m, m, L.eqNatW, eq.Height), cr, cg, cb);
    }
    if (g_set.eqFade > 0) FadeVertical(tmp, bw, bh, m, m + eq.Height, g_set.eqFade / 100.0f);
    G::ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, op / 100.0f, 0}, {0, 0, 0, 0, 1}}};
    G::ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    G::RectF dest(eq.X - m * kx, eq.Y - m, bw * kx, (G::REAL)bh);
    g.DrawImage(&tmp, dest, 0, 0, (G::REAL)bw, (G::REAL)bh, G::UnitPixel, &ia);
}

static std::unique_ptr<G::Font> MakeFont(const std::wstring& fam, float px) {
    auto f = std::make_unique<G::Font>(fam.c_str(), px, G::FontStyleRegular, G::UnitPixel);
    if (!f->IsAvailable()) f = std::make_unique<G::Font>(L"Segoe UI", px, G::FontStyleRegular, G::UnitPixel);
    return f;
}

static void DrawPlayer(G::Graphics& g, int w, int h) {
    g.Clear(G::Color(1, 0, 0, 0));  // alpha=1 so the window still receives mouse input
    g.SetSmoothingMode(G::SmoothingModeAntiAlias);
    g.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    g.SetPixelOffsetMode(G::PixelOffsetModeHalf);

    const float s = (float)g_scale;
    Layout L = ComputeLayout((float)w, (float)h);

    BYTE cr, cg, cb;
    GetThemeColor(cr, cg, cb);

    // --- background
    const bool tint = g_set.bgMode == BG_TINT;
    if (g_set.bgMode != BG_NONE) {
        if (g_bgDirty || g_bgW != w || g_bgH != h) BuildBackground(w, h, tint);
        DrawFadedBg(g, g_fadeMini, g_bg.get(), w, h);
    }

    // --- cover
    {
        const float rad = min(g_set.coverRadius * s, min(L.cover.Width, L.cover.Height) / 2);
        G::GraphicsPath path;
        if (rad > 0.5f) AddRoundRect(path, L.cover, rad);
        else path.AddRectangle(L.cover);
        if (g_cover) {
            G::GraphicsState st = g.Save();
            g.SetClip(&path);
            g.DrawImage(g_cover.get(), L.cover);
            g.Restore(st);
        } else {
            G::SolidBrush bg(G::Color(50, cr, cg, cb));
            g.FillPath(&bg, &path);
            G::Font nf(L"Segoe UI Symbol", min(L.cover.Width, L.cover.Height) * 0.5f, G::FontStyleRegular, G::UnitPixel);
            G::StringFormat cf;
            cf.SetAlignment(G::StringAlignmentCenter);
            cf.SetLineAlignment(G::StringAlignmentCenter);
            G::SolidBrush nb(G::Color(140, cr, cg, cb));
            g.DrawString(L"\u266A", -1, &nf, L.cover, &cf, &nb);
        }

        if (g_hover == AREA_COVER && g_set.coverHover > 0) {  // optional hover: dim (+ menu glyph)
            G::SolidBrush dim(G::Color(110, 0, 0, 0));
            g.FillPath(&dim, &path);
            if (g_set.coverHover == 2) {
                G::Font nf(L"Segoe UI Symbol", min(L.cover.Width, L.cover.Height) * 0.46f, G::FontStyleRegular,
                           G::UnitPixel);
                G::StringFormat cf;
                cf.SetAlignment(G::StringAlignmentCenter);
                cf.SetLineAlignment(G::StringAlignmentCenter);
                G::SolidBrush nb(G::Color(235, 255, 255, 255));
                g.DrawString(L"\u2630", -1, &nf, L.cover, &cf, &nb);
            }
        }

        if (!g_pinnedAppId.empty()) {  // pinned-source dot
            float prad = 3.5f * s;
            float cx = L.cover.X + L.cover.Width - prad - 1 * s;
            float cy = L.cover.Y + L.cover.Height - prad - 1 * s;
            G::SolidBrush dot(G::Color(255, cr, cg, cb));
            G::Pen ring(G::Color(210, 0, 0, 0), 1.3f * s);
            g.FillEllipse(&dot, cx - prad, cy - prad, prad * 2, prad * 2);
            g.DrawEllipse(&ring, cx - prad, cy - prad, prad * 2, prad * 2);
        }
    }

    // --- text
    {
        const std::wstring title = g_has ? (g_title.empty() ? std::wstring(Tr(L"Untitled", L"Без названия")) : g_title)
                                         : std::wstring(Tr(L"Nothing playing", L"Ничего не играет"));
        const float fs = g_set.fontSize * s;
        const float fa = (g_set.artistSize > 0 ? (float)g_set.artistSize : g_set.fontSize * 0.88f) * s;
        const float ls = g_set.lineSpacing / 100.0f;
        const float lineT = fs * ls;
        const float lineA = fa * ls;
        const bool hasArtist = g_set.showArtist && g_has && !g_artist.empty();
        const float block = lineT + (hasArtist ? lineA : 0);
        const float top = L.text.Y + (L.text.Height - block) / 2;

        G::StringFormat sf;
        sf.SetTrimming(G::StringTrimmingEllipsisCharacter);
        sf.SetFormatFlags(G::StringFormatFlagsNoWrap);
        sf.SetLineAlignment(G::StringAlignmentCenter);
        sf.SetAlignment(g_set.textAlign == 1 ? G::StringAlignmentCenter
                                            : (g_set.textAlign == 2 ? G::StringAlignmentFar : G::StringAlignmentNear));

        auto ft = MakeFont(g_set.titleFont, fs);
        auto fa2 = MakeFont(g_set.artistFont, fa);
        const BYTE artistA = (BYTE)(255 * g_set.artistOpacity / 100);
        // one line of text, optionally fading towards the bottom of its glyphs
        auto drawLine = [&](const std::wstring& text, const G::Font* font, const G::RectF& r, float size, BYTE a) {
            const G::Color top(a, cr, cg, cb);
            if (g_set.textFade == 0) {
                G::SolidBrush br(top);
                g.DrawString(text.c_str(), -1, font, r, &sf, &br);
                return;
            }
            const float cy = r.Y + r.Height / 2, half = size * 0.68f;
            G::LinearGradientBrush br(G::PointF(0, cy - half), G::PointF(0, cy + half), top,
                                      G::Color((BYTE)(a * (100 - g_set.textFade) / 100), cr, cg, cb));
            br.SetWrapMode(G::WrapModeTileFlipXY);
            g.DrawString(text.c_str(), -1, font, r, &sf, &br);
        };

        drawLine(title, ft.get(), G::RectF(L.text.X, top, L.text.Width, lineT), fs, 255);
        if (hasArtist)
            drawLine(g_artist, fa2.get(), G::RectF(L.text.X, top + lineT, L.text.Width, lineA), fa, artistA);
    }

    // --- equalizer
    if (L.hasEq) DrawEqLayer(g, L, cr, cg, cb);

    // --- buttons
    if (L.hasButtons) DrawButtonLayer(g, L, cr, cg, cb);
}

static void Render() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    RECT rc;
    GetClientRect(hwnd, &rc);
    PaintLayered(hwnd, rc.right, rc.bottom, nullptr, DrawPlayer);
}

// ================================================================ positioning

static void Reposition(bool force) {
    HWND hwnd = g_hwnd;
    if (!hwnd || !g_tray) return;

    RECT pr;
    GetClientRect(g_tray, &pr);
    int pw = pr.right, ph = pr.bottom;

    UINT dpi = GetDpiForWindow(g_tray);
    g_scale = dpi ? dpi / 96.0 : 1.0;

    int w = max(20, (int)(g_set.width * g_scale));
    int h = g_set.playerHeight > 0 ? min(ph, max(8, (int)(g_set.playerHeight * g_scale))) : ph;
    int off = (int)(g_set.xOffset * g_scale);
    int x = g_set.anchorRight ? pw - w - off : off;
    int y = (ph - h) / 2 + (int)(g_set.yOffset * g_scale);

    RECT cur;
    GetWindowRect(hwnd, &cur);
    MapWindowPoints(nullptr, g_tray, (POINT*)&cur, 2);
    bool changed = force || cur.left != x || cur.top != y ||
                   (cur.right - cur.left) != w || (cur.bottom - cur.top) != h;

    SetWindowPos(hwnd, HWND_TOP, x, y, w, h, SWP_NOACTIVATE);
    if (changed) Render();
}

// ================================================================ audio (WASAPI loopback -> frequency bands)

static void Fft(float* re, float* im, int n) {
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            std::swap(re[i], re[j]);
            std::swap(im[i], im[j]);
        }
    }
    for (int len = 2; len <= n; len <<= 1) {
        float ang = -2.0f * 3.14159265f / len;
        float wr = cosf(ang), wi = sinf(ang);
        for (int i = 0; i < n; i += len) {
            float cr = 1, ci = 0;
            for (int k = 0; k < len / 2; k++) {
                int u = i + k, v = i + k + len / 2;
                float tr = re[v] * cr - im[v] * ci;
                float ti = re[v] * ci + im[v] * cr;
                re[v] = re[u] - tr;
                im[v] = im[u] - ti;
                re[u] += tr;
                im[u] += ti;
                float ncr = cr * wr - ci * wi;
                ci = cr * wi + ci * wr;
                cr = ncr;
            }
        }
    }
}

static DWORD WINAPI AudioThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    const int N = 2048;
    std::vector<float> ring(N, 0.f), re(N), im(N), win(N);
    int ringPos = 0;
    for (int i = 0; i < N; i++) win[i] = 0.5f * (1.0f - cosf(2.0f * 3.14159265f * i / (N - 1)));
    float refDb = -20.0f;

    while (!g_audioStop) {
        if (!g_audioWanted) {
            WaitForSingleObject(g_audioWake, INFINITE);
            continue;
        }
        std::fill(ring.begin(), ring.end(), 0.f);

        IMMDeviceEnumerator* en = nullptr;
        IMMDevice* dev = nullptr;
        IAudioClient* ac = nullptr;
        IAudioCaptureClient* cap = nullptr;
        WAVEFORMATEX* fmt = nullptr;
        std::wstring devId;
        bool started = false;

        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                      __uuidof(IMMDeviceEnumerator), (void**)&en);
        if (SUCCEEDED(hr)) hr = en->GetDefaultAudioEndpoint(eRender, eConsole, &dev);
        if (SUCCEEDED(hr)) {
            LPWSTR id = nullptr;
            if (SUCCEEDED(dev->GetId(&id)) && id) {
                devId = id;
                CoTaskMemFree(id);
            }
            hr = dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void**)&ac);
        }
        if (SUCCEEDED(hr)) hr = ac->GetMixFormat(&fmt);
        if (SUCCEEDED(hr))
            hr = ac->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, 2000000, 0, fmt, nullptr);
        if (SUCCEEDED(hr)) hr = ac->GetService(__uuidof(IAudioCaptureClient), (void**)&cap);
        if (SUCCEEDED(hr)) hr = ac->Start();

        if (SUCCEEDED(hr)) {
            started = true;
            g_audioFailed = false;

            const int ch = max(1, (int)fmt->nChannels);
            const int bits = fmt->wBitsPerSample;
            const int rate = (int)fmt->nSamplesPerSec;
            bool isFloat = fmt->wFormatTag == WAVE_FORMAT_IEEE_FLOAT;
            if (fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
                isFloat = ((WAVEFORMATEXTENSIBLE*)fmt)->SubFormat.Data1 == WAVE_FORMAT_IEEE_FLOAT;

            float binHz = (float)rate / N;
            int lo[EQ_MAX], hi[EQ_MAX];
            int nb = 0;
            // log-spaced bands 45 Hz .. 14 kHz for the current number of bars
            auto rebuildBands = [&]() {
                nb = g_nb.load();
                auto edge = [&](int b) { return 45.0f * powf(14000.0f / 45.0f, b / (float)nb); };
                for (int b = 0; b < nb; b++) {
                    lo[b] = max(1, (int)(edge(b) / binHz));
                    hi[b] = min(N / 2, max(lo[b] + 1, (int)(edge(b + 1) / binHz)));
                }
            };
            rebuildBands();

            DWORD lastCheck = GetTickCount();
            bool bad = false;
            while (!g_audioStop && g_audioWanted && !bad) {
                Sleep(16);
                if (nb != g_nb.load()) rebuildBands();

                bool gotAny = false;
                UINT32 pk = 0;
                while (true) {
                    HRESULT h2 = cap->GetNextPacketSize(&pk);
                    if (FAILED(h2)) {
                        bad = true;
                        break;
                    }
                    if (pk == 0) break;
                    BYTE* data = nullptr;
                    UINT32 frames = 0;
                    DWORD flags = 0;
                    if (FAILED(cap->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
                        bad = true;
                        break;
                    }
                    gotAny = true;
                    bool silent = (flags & AUDCLNT_BUFFERFLAGS_SILENT) != 0;
                    for (UINT32 f = 0; f < frames; f++) {
                        float v = 0;
                        if (!silent) {
                            for (int c = 0; c < ch; c++) {
                                if (isFloat && bits == 32)
                                    v += ((const float*)data)[f * ch + c];
                                else if (!isFloat && bits == 16)
                                    v += ((const int16_t*)data)[f * ch + c] / 32768.0f;
                                else if (!isFloat && bits == 32)
                                    v += ((const int32_t*)data)[f * ch + c] / 2147483648.0f;
                            }
                            v /= ch;
                        }
                        ring[ringPos] = v;
                        ringPos = (ringPos + 1) % N;
                    }
                    cap->ReleaseBuffer(frames);
                }
                if (bad) break;

                if (!gotAny) {  // nothing is rendering: feed silence in real time
                    int n = rate * 16 / 1000;
                    for (int i = 0; i < n; i++) {
                        ring[ringPos] = 0;
                        ringPos = (ringPos + 1) % N;
                    }
                }

                for (int i = 0; i < N; i++) {
                    re[i] = ring[(ringPos + i) % N] * win[i];
                    im[i] = 0;
                }
                Fft(re.data(), im.data(), N);

                float db[EQ_MAX];
                float frameMax = -200;
                for (int b = 0; b < nb; b++) {
                    double sum = 0;
                    for (int k = lo[b]; k < hi[b]; k++) sum += (double)re[k] * re[k] + (double)im[k] * im[k];
                    float rms = (float)sqrt(sum / max(1, hi[b] - lo[b]));
                    float m = rms / (N * 0.25f);
                    db[b] = 20.0f * log10f(m + 1e-9f) + 15.0f * b / (float)max(1, nb - 1);  // slight tilt: highs are naturally quieter
                    frameMax = max(frameMax, db[b]);
                }

                if (frameMax > refDb) refDb = frameMax;
                else refDb -= 0.05f;
                refDb = max(refDb, -60.0f);

                for (int b = 0; b < nb; b++) {
                    float lvl = 0;
                    if (frameMax > -75.0f) lvl = (db[b] - (refDb - 38.0f)) / 38.0f;
                    lvl = lvl < 0 ? 0 : (lvl > 1 ? 1 : lvl);
                    g_eqLevel[b].store(lvl);
                }

                if (GetTickCount() - lastCheck > 2000) {  // default device changed?
                    lastCheck = GetTickCount();
                    IMMDevice* d2 = nullptr;
                    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &d2)) && d2) {
                        LPWSTR id2 = nullptr;
                        if (SUCCEEDED(d2->GetId(&id2)) && id2) {
                            if (devId != id2) bad = true;
                            CoTaskMemFree(id2);
                        }
                        d2->Release();
                    }
                }
            }
        }

        if (started && ac) ac->Stop();
        if (cap) cap->Release();
        if (fmt) CoTaskMemFree(fmt);
        if (ac) ac->Release();
        if (dev) dev->Release();
        if (en) en->Release();

        for (int b = 0; b < EQ_MAX; b++) g_eqLevel[b].store(0);
        if (FAILED(hr)) g_audioFailed = true;
        if (!g_audioStop && g_audioWanted) WaitForSingleObject(g_audioWake, 1000);  // retry later
    }

    CoUninitialize();
    return 0;
}

static void SetCapture(bool on) {
    if (g_audioWanted.exchange(on) == on) return;
    if (on && !g_audioThread && g_audioWake) {
        g_audioStop = false;
        g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
    }
    if (g_audioWake) SetEvent(g_audioWake);
}

static void StopAudio() {
    g_audioWanted = false;
    if (!g_audioThread) return;
    g_audioStop = true;
    SetEvent(g_audioWake);
    WaitForSingleObject(g_audioThread, INFINITE);  // the mod must not be unloaded under a running thread
    CloseHandle(g_audioThread);
    g_audioThread = nullptr;
}

static float FakeLevel(int b, float t) {
    float v = 0.35f + 0.35f * sinf(t * (3.0f + 0.9f * b) + b * 1.7f) + 0.2f * sinf(t * (7.3f - 0.4f * b) + b);
    return v < 0.05f ? 0.05f : (v > 1 ? 1 : v);
}

// returns true when the player needs a repaint
static bool StepEq() {
    const int nb = g_set.eqBars;
    float t = GetTickCount() / 1000.0f;
    bool visible = false;
    for (int b = 0; b < nb; b++) {
        float target = 0;
        if (g_playing) target = g_audioFailed ? FakeLevel(b, t) : g_eqLevel[b].load();
        float& v = g_bars[b];
        v += (target - v) * (target > v ? g_set.eqAttack : g_set.eqDecay);
        if (v < 0.004f) v = 0;
        g_caps[b] = max(v, g_caps[b] - 0.02f);
        if (v > 0 || g_caps[b] > 0.004f) visible = true;
    }
    for (int b = nb; b < EQ_MAX; b++) g_bars[b] = g_caps[b] = 0;
    bool render = visible || g_eqWasVisible;
    g_eqWasVisible = visible;
    return render;
}

// Capture and the animation timer only run while something plays (and until the bars have faded out).
static void UpdateAnimation() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    const bool active = g_set.showEq && g_playing;
    SetCapture(active);
    if (active && !g_animTimer) {
        g_animTimer = SetTimer(hwnd, TIMER_ANIM, 33, nullptr) != 0;
    } else if (!g_set.showEq && g_animTimer) {
        KillTimer(hwnd, TIMER_ANIM);
        g_animTimer = false;
        for (int b = 0; b < EQ_MAX; b++) g_bars[b] = g_caps[b] = 0;
        g_eqWasVisible = false;
    }
}

// ================================================================ media
// All calls into media apps run on a separate thread. The player window shares its input queue with the
// taskbar, so it must never wait for another process.

static std::wstring FriendlyAppName(const std::wstring& id) {
    std::wstring low = id;
    for (auto& c : low) c = (wchar_t)towlower(c);
    auto has = [&](const wchar_t* s) { return low.find(s) != std::wstring::npos; };
    if (has(L"spotify")) return L"Spotify";
    if (has(L"chrome")) return L"Chrome";
    if (has(L"msedge") || has(L"edge")) return L"Edge";
    if (has(L"firefox")) return L"Firefox";
    if (has(L"opera")) return L"Opera";
    if (has(L"brave")) return L"Brave";
    if (has(L"yandex")) return Tr(L"Yandex", L"Яндекс");
    if (has(L"vlc")) return L"VLC";
    if (has(L"foobar")) return L"foobar2000";
    if (has(L"itunes") || has(L"applemusic")) return L"Apple Music";
    if (has(L"zune") || has(L"media.player") || has(L"groove")) return L"Media Player";

    std::wstring name = id;
    size_t bang = name.find(L'!');
    if (bang != std::wstring::npos && bang + 1 < name.size()) name = name.substr(bang + 1);
    size_t us = name.find(L'_');
    if (us != std::wstring::npos && us > 0) name = name.substr(0, us);
    if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) name.resize(name.size() - 4);
    if (!name.empty()) name[0] = (wchar_t)towupper(name[0]);
    return name.empty() ? std::wstring(Tr(L"Player", L"Плеер")) : name;
}

using RepeatMode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
using Session = WMC::GlobalSystemMediaTransportControlsSession;
using SessionManager = WMC::GlobalSystemMediaTransportControlsSessionManager;

enum class Cmd { Prev, PlayPause, Next, Seek, Shuffle, Repeat, Pin, MenuOpen, MenuClose };
struct Command {
    Cmd id;
    int64_t value;
    std::wstring text;
};

// a snapshot published by the media thread for the UI thread
struct MediaState {
    bool has = false, playing = false, canSeek = false, shuffle = false, hasAccent = false;
    BYTE accR = 255, accG = 255, accB = 255;
    std::wstring title, artist, appId;
    std::shared_ptr<G::Bitmap> cover;
    double start = 0, dur = 0, pos = 0;
    winrt::Windows::Foundation::DateTime updated{};
    RepeatMode repeat = RepeatMode::None;
    std::vector<PopupItem> sources;
};

static std::mutex g_mediaLock;  // guards g_commands and g_pending
static std::vector<Command> g_commands;
[[clang::no_destroy]] static std::unique_ptr<MediaState> g_pending;
static HANDLE g_mediaEvent = nullptr;
static HANDLE g_mediaThread = nullptr;
static std::atomic<bool> g_mediaStop{false};
static std::atomic<unsigned> g_mediaDirty{0};
constexpr unsigned DIRTY_SESSION = 1, DIRTY_PROPS = 2, DIRTY_PLAYBACK = 4;

static void SignalMedia(unsigned what) {
    g_mediaDirty.fetch_or(what);
    if (g_mediaEvent) SetEvent(g_mediaEvent);
}

static void SendCommand(Cmd id, int64_t value = 0, std::wstring text = {}) {
    {
        std::lock_guard<std::mutex> lock(g_mediaLock);
        g_commands.push_back({id, value, std::move(text)});
    }
    if (g_mediaEvent) SetEvent(g_mediaEvent);
}

// Waits for a WinRT operation with a time limit; gives up early when the mod is being unloaded.
template <typename T>
static bool Await(T const& op) {
    using Status = winrt::Windows::Foundation::AsyncStatus;
    for (int i = 0; i < 40 && !g_mediaStop; i++) {  // up to 4 s
        const Status st = op.wait_for(std::chrono::milliseconds(100));
        if (st == Status::Completed) return true;
        if (st != Status::Started) return false;
    }
    op.Cancel();
    return false;
}

// ---- album art

static bool ComputeAccent(G::Bitmap& cover, BYTE& accR, BYTE& accG, BYTE& accB) {
    int w = (int)cover.GetWidth(), h = (int)cover.GetHeight();
    G::BitmapData d{};
    G::Rect r(0, 0, w, h);
    if (cover.LockBits(&r, G::ImageLockModeRead, PixelFormat32bppPARGB, &d) != G::Ok) return false;

    double sr = 0, sg = 0, sb = 0, sw = 0;
    for (int y = 0; y < h; y++) {
        const BYTE* row = (const BYTE*)d.Scan0 + (size_t)y * d.Stride;
        for (int x = 0; x < w; x++) {
            int b = row[x * 4], gg = row[x * 4 + 1], rr = row[x * 4 + 2];
            int mx = max(rr, max(gg, b)), mn = min(rr, min(gg, b));
            double wgt = (mx - mn) + 10;
            sr += rr * wgt;
            sg += gg * wgt;
            sb += b * wgt;
            sw += wgt;
        }
    }
    cover.UnlockBits(&d);
    if (sw <= 0) return false;

    double r2 = sr / sw, g2 = sg / sw, b2 = sb / sw;
    double mx = max(r2, max(g2, b2));
    if (mx > 0) {
        double k = 255.0 / mx;  // brighten
        r2 *= k;
        g2 *= k;
        b2 *= k;
    }
    accR = (BYTE)(r2 * 0.85 + 255 * 0.15);
    accG = (BYTE)(g2 * 0.85 + 255 * 0.15);
    accB = (BYTE)(b2 * 0.85 + 255 * 0.15);
    return true;
}

static std::unique_ptr<G::Bitmap> DecodeThumb(WSS::IRandomAccessStreamReference const& ref, int T) {
    if (!ref) return nullptr;
    std::unique_ptr<G::Bitmap> out;
    try {
        auto open = ref.OpenReadAsync();
        if (!Await(open)) return nullptr;
        auto stream = open.GetResults();
        uint64_t size = stream.Size();
        if (size == 0 || size > (32u << 20)) return nullptr;

        WSS::DataReader reader(stream);
        auto load = reader.LoadAsync((uint32_t)size);
        if (!Await(load) || load.GetResults() != size) return nullptr;
        std::vector<uint8_t> buf((size_t)size);
        reader.ReadBytes(buf);

        IStream* is = SHCreateMemStream(buf.data(), (UINT)buf.size());
        if (!is) return nullptr;
        {
            G::Bitmap src(is);
            if (src.GetLastStatus() == G::Ok && src.GetWidth() > 0 && src.GetHeight() > 0) {
                UINT sw = src.GetWidth(), sh = src.GetHeight();
                UINT side = min(sw, sh);
                auto bmp = std::make_unique<G::Bitmap>(T, T, PixelFormat32bppPARGB);
                {
                    G::Graphics gg(bmp.get());
                    gg.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
                    gg.SetPixelOffsetMode(G::PixelOffsetModeHalf);
                    // centered square crop
                    gg.DrawImage(&src, G::RectF(0, 0, (G::REAL)T, (G::REAL)T),
                                 (G::REAL)((sw - side) / 2), (G::REAL)((sh - side) / 2),
                                 (G::REAL)side, (G::REAL)side, G::UnitPixel);
                }
                out = std::move(bmp);
            }
        }
        is->Release();
    } catch (...) {
        return nullptr;
    }
    return out;
}

// Lives on the media thread's stack, so no WinRT object is ever destroyed during process shutdown.
class MediaWorker {
public:
    void Run() {
        ULONGLONG nextWatch = 0, nextSources = 0;
        while (!g_mediaStop) {
            WaitForSingleObject(g_mediaEvent, menuOpen ? 500 : 2000);
            if (g_mediaStop) break;

            std::vector<Command> commands;
            {
                std::lock_guard<std::mutex> lock(g_mediaLock);
                commands.swap(g_commands);
            }
            bool publish = menuOpen;  // the progress bar of an open menu needs fresh data
            for (auto const& c : commands) {
                Execute(c);
                if (c.id == Cmd::Pin || c.id == Cmd::MenuOpen) publish = true;
                if (c.id == Cmd::Pin || c.id == Cmd::MenuOpen) nextSources = 0;
            }

            const unsigned dirty = g_mediaDirty.exchange(0);
            if (dirty & DIRTY_SESSION) {
                Attach();
                Refresh(false);
                nextSources = 0;
                publish = true;
            } else if (dirty & (DIRTY_PROPS | DIRTY_PLAYBACK)) {
                // a new thumbnail often arrives after the new title, so reload it on property changes
                if (dirty & DIRTY_PROPS) Refresh(true);
                publish = true;
            }

            if (GetTickCount64() >= nextWatch) {
                if (Watchdog()) publish = true;
                nextWatch = GetTickCount64() + 2000;
            }
            if (menuOpen && GetTickCount64() >= nextSources) {
                BuildSources();
                nextSources = GetTickCount64() + 3000;
                publish = true;
            }
            if (publish && !g_mediaStop) Publish();
        }
        ReleaseManager();
    }

private:
    SessionManager mgr{nullptr};
    Session session{nullptr};
    winrt::event_token tokCurrent{}, tokSessions{}, tokProps{}, tokPlay{};
    std::wstring appId, pinned, title, artist, trackKey;
    std::shared_ptr<G::Bitmap> cover;
    bool hasAccent = false;
    BYTE accR = 255, accG = 255, accB = 255;
    std::vector<PopupItem> sources;
    bool menuOpen = false;
    int idleTicks = 0;

    Session Pick() {
        try {
            if (!mgr) return nullptr;
            if (!pinned.empty()) {
                for (auto const& s : mgr.GetSessions())
                    if (std::wstring_view(s.SourceAppUserModelId()) == pinned) return s;
            }
            if (auto cur = mgr.GetCurrentSession()) return cur;
            // Right after boot GetCurrentSession() can still be empty while sessions already exist:
            // prefer a playing one, otherwise take any.
            Session any{nullptr};
            for (auto const& s : mgr.GetSessions()) {
                if (!any) any = s;
                if (s.GetPlaybackInfo().PlaybackStatus() ==
                    WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing)
                    return s;
            }
            return any;
        } catch (...) {
            return nullptr;
        }
    }

    void ReleaseManager() {
        Detach();
        try {
            if (mgr) {
                mgr.CurrentSessionChanged(tokCurrent);
                mgr.SessionsChanged(tokSessions);
            }
        } catch (...) {
        }
        mgr = nullptr;
    }

    // Right after logon the media service may not be ready yet: the request can throw or hang, or return a
    // manager whose events never fire. So this is retried by the watchdog.
    bool AcquireManager() {
        ReleaseManager();
        try {
            auto op = SessionManager::RequestAsync();
            if (!Await(op)) return false;
            mgr = op.GetResults();
            tokCurrent = mgr.CurrentSessionChanged([](auto&&, auto&&) { SignalMedia(DIRTY_SESSION); });
            tokSessions = mgr.SessionsChanged([](auto&&, auto&&) { SignalMedia(DIRTY_SESSION); });
            return true;
        } catch (...) {
            mgr = nullptr;
            return false;
        }
    }

    void Detach() {
        if (session) {
            try {
                session.MediaPropertiesChanged(tokProps);
                session.PlaybackInfoChanged(tokPlay);
            } catch (...) {
            }
            session = nullptr;
        }
    }

    void Attach() {
        Detach();
        try {
            session = Pick();
            std::wstring id = session ? std::wstring(session.SourceAppUserModelId().c_str()) : std::wstring();
            if (id != appId) {  // don't show the previous app's track
                title.clear();
                artist.clear();
                trackKey.clear();
                cover.reset();
                hasAccent = false;
                appId = std::move(id);
            }
            if (session) {
                tokProps = session.MediaPropertiesChanged([](auto&&, auto&&) { SignalMedia(DIRTY_PROPS); });
                tokPlay = session.PlaybackInfoChanged([](auto&&, auto&&) { SignalMedia(DIRTY_PLAYBACK); });
            }
        } catch (...) {
            session = nullptr;
        }
    }

    void Refresh(bool reloadCover) {
        if (!session) return;
        try {
            auto op = session.TryGetMediaPropertiesAsync();
            if (!Await(op)) return;
            auto props = op.GetResults();
            title = props.Title().c_str();
            artist = props.Artist().c_str();
            if (artist.empty()) artist = props.AlbumArtist().c_str();

            std::wstring key = title + L"\x1f" + artist;
            if (key != trackKey) {
                cover.reset();
                hasAccent = false;
                trackKey = std::move(key);
            }
            if (!cover || reloadCover) {
                if (auto bmp = DecodeThumb(props.Thumbnail(), 256)) {
                    hasAccent = ComputeAccent(*bmp, accR, accG, accB);
                    cover = std::move(bmp);
                }
            }
        } catch (...) {
        }
    }

    // Runs every 2 s: re-acquires a missing manager, re-checks which session should be active (events can be
    // lost) and, while nothing is found, re-creates the manager every ~10 s for the first couple of minutes.
    bool Watchdog() {
        if (!mgr) {
            if (!AcquireManager()) return false;
            Attach();
            Refresh(false);
            return true;
        }
        std::wstring id;
        try {
            if (auto s = Pick()) id = s.SourceAppUserModelId().c_str();
        } catch (...) {
        }
        if (id != appId) {
            Attach();
            Refresh(false);
            idleTicks = 0;
            return true;
        }
        if (!id.empty()) {
            idleTicks = 0;
            if (!title.empty()) return false;
            Refresh(false);  // the app was not ready to report the track yet
            return !title.empty();
        }
        if (idleTicks <= 60) idleTicks++;
        if (idleTicks % 5 == 0 && idleTicks <= 60 && AcquireManager()) {
            Attach();
            Refresh(false);
            return true;
        }
        return false;
    }

    void BuildSources() {
        std::vector<PopupItem> old = std::move(sources);
        sources.clear();
        try {
            if (!mgr) return;
            int count = 0;
            for (auto const& sess : mgr.GetSessions()) {
                if (count++ >= 8 || g_mediaStop) break;
                PopupItem it;
                it.appId = sess.SourceAppUserModelId().c_str();
                it.appName = FriendlyAppName(it.appId);
                try {
                    auto op = sess.TryGetMediaPropertiesAsync();
                    if (Await(op)) {
                        auto props = op.GetResults();
                        it.title = props.Title().c_str();
                        it.artist = props.Artist().c_str();
                        for (auto const& o : old) {
                            if (o.thumb && o.appId == it.appId && o.title == it.title && o.artist == it.artist) {
                                it.thumb = o.thumb;
                                break;
                            }
                        }
                        if (!it.thumb) it.thumb = DecodeThumb(props.Thumbnail(), 72);
                    }
                    it.playing = sess.GetPlaybackInfo().PlaybackStatus() ==
                                 WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                } catch (...) {
                }
                sources.push_back(std::move(it));
            }
        } catch (...) {
        }
    }

    void Execute(Command const& c) {
        if (c.id == Cmd::Pin) {
            pinned = c.text;
            Attach();
            Refresh(false);
            return;
        }
        if (c.id == Cmd::MenuOpen || c.id == Cmd::MenuClose) {
            menuOpen = c.id == Cmd::MenuOpen;
            return;
        }
        if (!session) return;
        try {
            switch (c.id) {
                case Cmd::Prev: (void)session.TrySkipPreviousAsync(); break;
                case Cmd::PlayPause: (void)session.TryTogglePlayPauseAsync(); break;
                case Cmd::Next: (void)session.TrySkipNextAsync(); break;
                case Cmd::Seek: (void)session.TryChangePlaybackPositionAsync(c.value); break;
                case Cmd::Shuffle: (void)session.TryChangeShuffleActiveAsync(c.value != 0); break;
                case Cmd::Repeat: (void)session.TryChangeAutoRepeatModeAsync((RepeatMode)c.value); break;
                default: break;
            }
        } catch (...) {
        }
    }

    void Publish() {
        auto st = std::make_unique<MediaState>();
        st->has = session != nullptr;
        st->appId = appId;
        st->sources = sources;
        if (session) {
            st->title = title;
            st->artist = artist;
            st->cover = cover;
            st->hasAccent = hasAccent;
            st->accR = accR;
            st->accG = accG;
            st->accB = accB;
            try {
                auto pb = session.GetPlaybackInfo();
                st->playing = pb.PlaybackStatus() ==
                              WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                if (menuOpen) {
                    if (auto mode = pb.AutoRepeatMode()) st->repeat = mode.Value();
                    if (auto sh = pb.IsShuffleActive()) st->shuffle = sh.Value();
                    auto tl = session.GetTimelineProperties();
                    st->start = tl.StartTime().count() / 1e7;
                    st->dur = tl.EndTime().count() / 1e7 - st->start;
                    st->pos = tl.Position().count() / 1e7;
                    st->updated = tl.LastUpdatedTime();
                    st->canSeek = pb.Controls().IsPlaybackPositionEnabled();
                }
            } catch (...) {
            }
        }
        {
            std::lock_guard<std::mutex> lock(g_mediaLock);
            g_pending = std::move(st);
        }
        if (HWND h = g_hwnd) PostMessageW(h, WM_APP_MEDIA, 0, 0);
    }
};

static DWORD WINAPI MediaThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    {
        MediaWorker worker;
        worker.Run();
    }
    winrt::uninit_apartment();
    return 0;
}

static void StartMedia() {
    g_mediaStop = false;
    SendCommand(Cmd::Pin, 0, g_pinnedAppId);
    g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
    if (!g_mediaThread) Wh_Log(L"Failed to start the media thread");
}

static void StopMedia() {
    g_mediaStop = true;
    if (g_mediaEvent) SetEvent(g_mediaEvent);
    if (g_mediaThread) {
        WaitForSingleObject(g_mediaThread, INFINITE);
        CloseHandle(g_mediaThread);
        g_mediaThread = nullptr;
    }
    std::lock_guard<std::mutex> lock(g_mediaLock);
    g_commands.clear();
    g_pending.reset();
}

static void ApplyVisibility() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    bool show = (g_has || !g_set.hideWhenIdle) && !g_trayCollapsed;
    ShowWindow(hwnd, show ? SW_SHOWNA : SW_HIDE);
}

static void DoButton(int idx) {
    if (g_has) SendCommand(idx == 0 ? Cmd::Prev : (idx == 1 ? Cmd::PlayPause : Cmd::Next));
}

// ================================================================ source popup + player card (Windows 10 context-menu look)

constexpr int A_BTN0 = 100;  // 100..102: prev / play-pause / next
constexpr int A_PROG = 103;
constexpr int A_VOLICON = 105;
constexpr int A_REPEAT = 106;
constexpr int A_SHUFFLE = 107;
constexpr int A_TEXT = 108;
constexpr int A_VOLPANEL = 109;  // the opened volume slider

struct CardState {
    double pos = 0, dur = 0, start = 0, rawPos = 0;
    winrt::Windows::Foundation::DateTime updated{};
    bool canSeek = false;
    float vol = 0;
    bool volOk = false, muted = false;
};
static CardState g_card;
static std::vector<ISimpleAudioVolume*> g_volCtls;
static bool g_popupLight = false;
static bool g_popupAcr = false;  // popup is a normal window with a DWM acrylic accent (not layered)
static bool g_volPopupOpen = false;  // vertical volume slider opened by a click on the speaker icon
static DWORD g_volWheelUntil = 0;    // timestamp until which the wheel-scroll percent toast stays visible
static HWND g_volWnd = nullptr;      // separate acrylic window: hover percent toast or vertical slider
static int g_volMode = 0;            // 0 hidden, 1 hover toast, 2 slider panel
static bool g_volAcr = false;
static bool g_shuffleOn = false;
static RepeatMode g_repeatMode = RepeatMode::None;

struct WhAccentPolicy {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;  // AABBGGRR
    int AnimationId;
};
struct WhCompositionAttrib {
    int Attrib;
    PVOID Data;
    SIZE_T Size;
};

// Windows 10 acrylic behind the popup (the same effect that the system context menus use)
static bool SetPopupAcrylic(HWND hwnd, bool light, bool strong = false) {
    typedef BOOL(WINAPI * Fn)(HWND, WhCompositionAttrib*);
    HMODULE u = GetModuleHandleW(L"user32.dll");
    Fn fn = u ? (Fn)GetProcAddress(u, "SetWindowCompositionAttribute") : nullptr;
    if (!fn) return false;
    // "strong" = small windows: far less tint, so the blur of what is behind them is really visible
    const int baseA = strong ? (light ? 90 : 62) : (light ? 180 : 150);
    const int scaledA = baseA * g_set.popupAcrylicIntensity / 100;
    const BYTE a = (BYTE)(scaledA < 1 ? 1 : (scaledA > 255 ? 255 : scaledA));
    const BYTE c = light ? 243 : 32;
    WhAccentPolicy ap{4 /*ACCENT_ENABLE_ACRYLICBLURBEHIND*/, 2, ((DWORD)a << 24) | ((DWORD)c << 16) | ((DWORD)c << 8) | c, 0};
    WhCompositionAttrib d{19 /*WCA_ACCENT_POLICY*/, &ap, sizeof(ap)};
    return fn(hwnd, &d) != FALSE;
}

static HINSTANCE g_instance = nullptr;  // the mod's own module (window class owner)

// One helper for every popup-like window (menu, volume slider, percent toast): top-level, topmost, no focus,
// with its own DWM acrylic. Falls back to a plain translucent layered window when acrylic is unavailable.
static bool IsSystemTransparencyEnabled() {
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return true;
}

static HWND CreateAcrylicWindow(const wchar_t* cls, int x, int y, int w, int h, bool& acrylic, bool light,
                                bool strong = false) {
    auto make = [&](bool layered) {
        return CreateWindowExW((layered ? WS_EX_LAYERED : 0) | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                               cls, L"", WS_POPUP, x, y, w, h, nullptr, nullptr, g_instance, nullptr);
    };
    acrylic = false;
    HWND wnd = nullptr;
    if (IsSystemTransparencyEnabled()) {
        wnd = make(false);
        if (wnd && SetPopupAcrylic(wnd, light, strong)) {
            acrylic = true;
        } else if (wnd) {
            DestroyWindow(wnd);
            wnd = nullptr;
        }
    }
    if (!wnd) wnd = make(true);
    return wnd;
}

static int g_drag = 0;  // 0 none, 1 progress, 2 volume

// ---- animations
static float g_thumbProg = 0, g_thumbVol = 0;       // thumb appearance, 0..1
static DWORD g_fxLast = 0;                          // previous animation step
static DWORD g_menuAnimStart = 0, g_volAnimStart = 0;  // 0 = not running
static int g_menuX = 0, g_menuY = 0, g_menuW = 0, g_menuH = 0;  // final menu rectangle
static int g_menuSlide = 0;                         // start offset from the final position (px)
static bool g_menuClosing = false;                  // the menu is sliding back behind the taskbar
static float g_closeFrom = 0;                       // where the closing started: 0 = fully open
static BYTE g_menuAlpha = 255;                      // opacity of the menu while it fades in or out
static BYTE g_closeAlpha = 255;                     // opacity at the moment the closing started
static void PaintPopupSurface();
static bool g_menuClipped = false;                  // the menu window currently has a clip region

// Same curve (Windows 10 Start menu style) for the expanded menu and the volume slider, separate speeds.
// Speed 1..100 -> 600..60 ms; 0 or a disabled toggle -> no animation
static int AnimMs(bool on, int speed) { return (on && speed > 0) ? 600 - (speed - 1) * 540 / 99 : 0; }
static bool ActionCenterStyle() { return g_set.animMenuStyle == 1; }
static int MenuAnimMs() {
    const int ms = AnimMs(g_set.animMenu, g_set.animMenuSpeed);  // 0 = animation off
    return ms > 0 && ActionCenterStyle() ? 300 : ms;
}
static int VolAnimMs() { return AnimMs(g_set.animVol, g_set.animVolSpeed); }
// the thumb is small, so its range is shorter: 400..40 ms
static int ThumbAnimMs() {
    return (g_set.animThumb && g_set.animThumbSpeed > 0) ? 400 - (g_set.animThumbSpeed - 1) * 360 / 99 : 0;
}

// How far the panel still is from its final place: 1 = start, 0 = arrived. Sets start to 0 when it is over.
static float AnimLeft(DWORD& start, int ms) {
    const float t = (start && ms > 0) ? (GetTickCount() - start) / (float)ms : 1.0f;
    if (t >= 1.0f) {
        start = 0;
        return 0.0f;
    }
    const float u = 1.0f - t;
    return u * u * u * u * u;  // fast start, long soft stop
}

// Animated slider is drawn inside the menu; otherwise it is a separate acrylic window
static bool VolInPopup() { return VolAnimMs() > 0; }

// value of a CSS-style cubic bezier timing curve at time t (0..1)
static float Bezier(float t, float x1, float y1, float x2, float y2) {
    auto at = [](float u, float a, float b) {
        const float v = 1.0f - u;
        return 3 * v * v * u * a + 3 * v * u * u * b + u * u * u;
    };
    float lo = 0, hi = 1;
    for (int i = 0; i < 20; i++) {
        const float mid = (lo + hi) / 2;
        if (at(mid, x1, x2) < t) lo = mid;
        else hi = mid;
    }
    return at((lo + hi) / 2, y1, y2);
}

// closing is quicker than opening: half the time for the Start style, 200 ms for Action Center
static int MenuCloseMs() { return ActionCenterStyle() ? 200 : max(1, MenuAnimMs() / 2); }

// Opacity of the whole menu. An acrylic window is made layered only while it fades, so its normal look is
// untouched afterwards. (The non-acrylic window takes the value when it is painted.)
static void SetMenuAlpha(BYTE alpha) {
    g_menuAlpha = alpha;
    if (!g_popup || !g_popupAcr) return;
    const LONG_PTR ex = GetWindowLongPtrW(g_popup, GWL_EXSTYLE);
    if (alpha < 255) {
        if (!(ex & WS_EX_LAYERED)) SetWindowLongPtrW(g_popup, GWL_EXSTYLE, ex | WS_EX_LAYERED);
        SetLayeredWindowAttributes(g_popup, 0, alpha, LWA_ALPHA);
    } else if (ex & WS_EX_LAYERED) {
        SetWindowLongPtrW(g_popup, GWL_EXSTYLE, ex & ~(LONG_PTR)WS_EX_LAYERED);
    }
}

// Windows 10 Start menu style: the menu rises a short way out of the taskbar while fading in, and sinks back
// while fading out.
static void ApplyMenuPos() {
    if (!g_popup) return;
    float off = 0;  // share of the slide distance still (opening) or already (closing) travelled away
    float opacity = 1;
    if (g_menuClosing) {
        const float t = min(1.0f, (GetTickCount() - g_menuAnimStart) / (float)MenuCloseMs());
        off = g_closeFrom + (1.0f - g_closeFrom) * Bezier(t, 0.7f, 0.0f, 1.0f, 0.5f);  // Fluent "accelerate"
        opacity = ActionCenterStyle() ? 1.0f : g_closeAlpha / 255.0f * (1.0f - t);
    } else if (g_menuAnimStart) {
        const int ms = MenuAnimMs();
        const float t = ms > 0 ? (GetTickCount() - g_menuAnimStart) / (float)ms : 1.0f;
        if (t >= 1.0f) {
            g_menuAnimStart = 0;
        } else {
            off = 1.0f - Bezier(t, 0.1f, 0.9f, 0.2f, 1.0f);  // Fluent "decelerate"
            if (!ActionCenterStyle()) opacity = min(1.0f, t / 0.6f);  // opaque before the movement settles
        }
    }
    const bool moving = g_menuClosing || g_menuAnimStart;
    const BYTE alpha = (BYTE)std::lround(opacity * 255);
    bool repaint = moving || alpha != g_menuAlpha;
    SetMenuAlpha(alpha);
    int x = g_menuX, y = g_menuY;
    if (ActionCenterStyle()) {
        // slides in from the right; whatever is past the final right edge is clipped away
        const int shift = (int)std::lround(g_menuW * off);
        x += shift;
        if (moving) {
            SetWindowRgn(g_popup, CreateRectRgn(0, 0, g_menuW - shift, g_menuH), FALSE);
            g_menuClipped = true;
        } else if (g_menuClipped) {
            SetWindowRgn(g_popup, nullptr, TRUE);
            g_menuClipped = false;
            repaint = true;
        }
    } else {
        y += (int)std::lround(g_menuSlide * off);
    }
    SetWindowPos(g_popup, moving && !ActionCenterStyle() ? g_tray : HWND_TOPMOST, x, y, g_menuW, g_menuH,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (repaint) PaintPopupSurface();
}

static double g_dragPos = 0;
static int g_dragX = 0;  // cursor position the drag position was last computed from
static unsigned g_popupTick = 0;

// ---- per-app volume (WASAPI audio sessions matched by process name)

static std::wstring ProcBaseName(DWORD pid) {
    std::wstring r;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        WCHAR buf[MAX_PATH];
        DWORD n = MAX_PATH;
        if (QueryFullProcessImageNameW(h, 0, buf, &n)) {
            std::wstring p(buf, n);
            size_t sl = p.find_last_of(L"\\/");
            if (sl != std::wstring::npos) p = p.substr(sl + 1);
            if (p.size() > 4 && _wcsicmp(p.c_str() + p.size() - 4, L".exe") == 0) p.resize(p.size() - 4);
            for (auto& c : p) c = LowerSimple(c);
            r = p;
        }
        CloseHandle(h);
    }
    return r;
}

static bool AppMatchesProc(const std::wstring& appId, const std::wstring& proc) {
    if (proc.empty() || appId.empty()) return false;
    std::wstring a = appId;
    for (auto& c : a) c = LowerSimple(c);
    std::wstring tok = a;
    size_t bang = tok.find(L'!');
    if (bang != std::wstring::npos && bang + 1 < tok.size()) tok = tok.substr(bang + 1);
    if (tok.size() > 4 && tok.compare(tok.size() - 4, 4, L".exe") == 0) tok.resize(tok.size() - 4);
    size_t us = tok.find(L'_');
    if (us != std::wstring::npos && us > 0) tok = tok.substr(0, us);

    if (tok == proc) return true;
    if (tok.size() >= 4 && (proc.find(tok) != std::wstring::npos || tok.find(proc) != std::wstring::npos)) return true;
    if (proc.size() >= 4 && a.find(proc) != std::wstring::npos) return true;
    return false;
}

static void ReleaseVolCtls() {
    for (auto* v : g_volCtls) v->Release();
    g_volCtls.clear();
}

static void GatherVolCtls(const std::wstring& appId) {
    ReleaseVolCtls();
    if (appId.empty()) return;

    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioSessionManager2* mgr = nullptr;
    IAudioSessionEnumerator* se = nullptr;

    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  (void**)&en);
    if (SUCCEEDED(hr)) hr = en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev);
    if (SUCCEEDED(hr)) hr = dev->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, (void**)&mgr);
    if (SUCCEEDED(hr)) hr = mgr->GetSessionEnumerator(&se);
    if (SUCCEEDED(hr)) {
        int count = 0;
        se->GetCount(&count);
        for (int i = 0; i < count; i++) {
            IAudioSessionControl* c = nullptr;
            if (FAILED(se->GetSession(i, &c)) || !c) continue;
            IAudioSessionControl2* c2 = nullptr;
            if (SUCCEEDED(c->QueryInterface(__uuidof(IAudioSessionControl2), (void**)&c2)) && c2) {
                DWORD pid = 0;
                if (c2->IsSystemSoundsSession() != S_OK && SUCCEEDED(c2->GetProcessId(&pid)) && pid) {
                    if (AppMatchesProc(appId, ProcBaseName(pid))) {
                        ISimpleAudioVolume* v = nullptr;
                        if (SUCCEEDED(c->QueryInterface(__uuidof(ISimpleAudioVolume), (void**)&v)) && v)
                            g_volCtls.push_back(v);
                    }
                }
                c2->Release();
            }
            c->Release();
        }
    }
    if (se) se->Release();
    if (mgr) mgr->Release();
    if (dev) dev->Release();
    if (en) en->Release();
}

static void UpdateCardVolume() {
    g_card.volOk = false;
    if (g_volCtls.empty()) return;
    float v = 0;
    BOOL m = FALSE;
    if (SUCCEEDED(g_volCtls[0]->GetMasterVolume(&v))) {
        g_card.vol = v;
        g_card.volOk = true;
    }
    g_volCtls[0]->GetMute(&m);
    g_card.muted = m != FALSE;
}

static void SetAppVolume(float v) {
    v = v < 0 ? 0 : (v > 1 ? 1 : v);
    for (auto* c : g_volCtls) {
        c->SetMasterVolume(v, nullptr);
        if (v > 0.001f) c->SetMute(FALSE, nullptr);
    }
    g_card.vol = v;
    if (v > 0.001f) g_card.muted = false;
}

static void ToggleMute() {
    if (g_volCtls.empty()) return;
    BOOL want = g_card.muted ? FALSE : TRUE;
    for (auto* c : g_volCtls) c->SetMute(want, nullptr);
    g_card.muted = want != FALSE;
}

// ---- timeline

// the position keeps advancing between two snapshots of the player
static void UpdateCardTimeline() {
    g_card.pos = 0;
    if (g_card.dur <= 0.5) return;
    double pos = g_card.rawPos;
    if (g_playing) pos += std::chrono::duration<double>(winrt::clock::now() - g_card.updated).count();
    pos -= g_card.start;
    g_card.pos = pos < 0 ? 0 : (pos > g_card.dur ? g_card.dur : pos);
}

static std::wstring FmtTime(double sec) {
    int t = (int)(sec + 0.5);
    if (t < 0) t = 0;
    int hh = t / 3600, mm = (t % 3600) / 60, ss = t % 60;
    wchar_t buf[32];
    if (hh > 0) _snwprintf(buf, 32, L"%d:%02d:%02d", hh, mm, ss);
    else _snwprintf(buf, 32, L"%d:%02d", mm, ss);
    buf[31] = 0;
    return buf;
}

// ---- layout

struct PopupLayout {
    float W = 0, H = 0;
    G::RectF cover, title, artist, appName, timeL, timeR, track, volIcon, repeatBtn, shuffleBtn, textArea;
    G::RectF btn[3];
    float sepY = 0, itemsTop = 0, itemH = 0;
};

// exact width of a time label; all digits are measured as zeros so it doesn't jitter every second
static float TimeLabelWidth(std::wstring t) {
    for (auto& c : t)
        if (c >= L'0' && c <= L'9') c = L'0';
    G::Bitmap bmp(1, 1, PixelFormat32bppPARGB);
    G::Graphics g(&bmp);
    g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    G::Font font(L"Segoe UI", g_set.popupTimeSize * (float)g_scale, G::FontStyleRegular, G::UnitPixel);
    G::RectF box;
    g.MeasureString(t.c_str(), -1, &font, G::PointF(0, 0), G::StringFormat::GenericTypographic(), &box);
    return ceilf(box.Width) + 1;
}

static PopupLayout ComputePopupLayout(int nItems) {
    const float s = (float)g_scale;
    PopupLayout P;
    P.W = g_set.popupWidth * s;
    const float pad = 14 * s;
    const float th = 22 * s * g_set.popupTitleSize / 15.0f;
    const float ah = 18 * s * g_set.popupArtistSize / 12.0f;
    const float ph = 18 * s * g_set.popupAppSize / 11.0f;
    const float block = th + 1 * s + ah + 2 * s + ph;

    // Header: the cover sits flush in the top left corner (inside the 1px border) and the text highlight
    // reaches the right border; both end on the same line.
    const float headerH = floorf(max(g_set.popupCover * s + pad, block + 8 * s) + 8 * s);
    P.cover = G::RectF(1, 1, headerH - 1, headerH - 1);
    P.textArea = G::RectF(headerH, 1, max(0.0f, P.W - 1 - headerH), headerH - 1);

    const float tx = headerH + 6 * s, tw = max(40 * s, P.W - tx - pad);
    const float ty = (headerH - block) / 2;
    P.title = G::RectF(tx, ty, tw, th);
    P.artist = G::RectF(tx, ty + th + 1 * s, tw, ah);
    P.appName = G::RectF(tx, ty + th + 1 * s + ah + 2 * s, tw, ph);

    const float py = headerH + 8 * s;
    const float rowH = max(20 * s, g_set.popupTimeSize * 1.8f * s);
    // the times sit at a fixed distance from the menu edges; the track takes whatever is left between them
    const float edge = 10 * s;
    const bool hasDur = g_has && g_card.dur > 0;
    // left: the shown (played or dragged-to) time, right: the full length
    const float wl = TimeLabelWidth(hasDur ? FmtTime(g_drag == 1 ? g_dragPos : g_card.pos) : L"-:--");
    const float wr = TimeLabelWidth(hasDur ? FmtTime(g_card.dur) : L"-:--");
    const float gap = max(6 * s, g_set.thumbSize * 0.12f * s);  // just enough for the thumb
    const float trackL = edge + wl + gap - 7 * s;                       // SliderSpan insets the line by 7
    const float trackR = P.W - edge - wr - gap + 7 * s;
    P.timeL = G::RectF(edge, py, wl, rowH);
    P.timeR = G::RectF(P.W - edge - wr, py, wr, rowH);
    P.track = G::RectF(trackL, py, max(20 * s, trackR - trackL), rowH);

    const float by = py + rowH + 6 * s;
    const float bs = 36 * s;
    // shuffle | prev play next | repeat, volume at the far right
    const float volX = P.W - pad - bs;
    const float controlsX = min((P.W - 3 * bs) / 2, volX - 4 * bs) + g_set.popupControlsX * s;
    for (int i = 0; i < 3; i++) P.btn[i] = G::RectF(controlsX + i * bs, by, bs, bs);
    P.shuffleBtn = G::RectF(controlsX - bs, by, bs, bs);
    P.repeatBtn = G::RectF(controlsX + 3 * bs, by, bs, bs);
    P.volIcon = G::RectF(volX, by, bs, bs);

    P.sepY = by + bs + 8 * s;
    P.itemsTop = P.sepY + 4 * s;
    P.itemH = g_set.popupRow * s;
    float autoH = P.itemsTop + nItems * P.itemH + 4 * s;
    P.H = g_set.popupHeight > 0 ? g_set.popupHeight * s : autoH;

    return P;
}

static G::RectF PopupItemRect(const PopupLayout& P, int i) {
    return G::RectF(1, P.itemsTop + i * P.itemH, P.W - 2, P.itemH);
}

static void SliderSpan(const G::RectF& r, float& x0, float& x1) {
    float m = 7 * (float)g_scale;
    x0 = r.X + m;
    x1 = r.X + r.Width - m;
}

static double SliderFrac(const G::RectF& r, int px) {
    float x0, x1;
    SliderSpan(r, x0, x1);
    double t = (px - x0) / (double)(x1 - x0);
    return t < 0 ? 0 : (t > 1 ? 1 : t);
}

static G::RectF VolPanelRect(const PopupLayout& P);

static int PopupHit(int px, int py) {
    if (!g_popup) return -1;
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    float fx = (float)px, fy = (float)py;
    if (VolInPopup() && g_volPopupOpen && VolPanelRect(P).Contains(fx, fy)) return A_VOLPANEL;  // it covers what is below
    for (int i = 0; i < 3; i++)
        if (P.btn[i].Contains(fx, fy)) return A_BTN0 + i;
    if (P.track.Contains(fx, fy)) return A_PROG;
    if (P.volIcon.Contains(fx, fy)) return A_VOLICON;
    if (P.repeatBtn.Contains(fx, fy)) return A_REPEAT;
    if (P.shuffleBtn.Contains(fx, fy)) return A_SHUFFLE;
    if (g_set.popupTextJump && g_has && P.textArea.Contains(fx, fy)) return A_TEXT;
    for (int i = 0; i < (int)g_items.size(); i++) {
        G::RectF r = PopupItemRect(P, i);
        if (r.Y + r.Height > P.H - 2.0f) break;
        if (r.Contains(fx, fy)) return i;
    }
    return -1;
}

// ---- jump to the application (or browser tab) the music comes from
struct JumpCtx {
    std::wstring appId, title;
    HWND best = nullptr;
    int score = 0;
};

static BOOL CALLBACK EnumJumpProc(HWND h, LPARAM lp) {
    JumpCtx* c = (JumpCtx*)lp;
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return TRUE;
    if (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;
    wchar_t cap[512];
    if (GetWindowTextW(h, cap, 512) <= 0) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (!pid || pid == GetCurrentProcessId()) return TRUE;
    if (!AppMatchesProc(c->appId, ProcBaseName(pid))) return TRUE;
    int score = 1;  // a window of the right app; a window whose title contains the track wins (browser tabs)
    if (!c->title.empty() && StrStrIW(cap, c->title.c_str())) score = 3;
    if (score > c->score) {
        c->score = score;
        c->best = h;
    }
    return TRUE;
}

static void JumpToSourceApp() {
    if (g_curAppId.empty()) return;
    JumpCtx c;
    c.appId = g_curAppId;
    c.title = g_title;
    EnumWindows(EnumJumpProc, (LPARAM)&c);
    if (c.best) {
        if (IsIconic(c.best)) ShowWindow(c.best, SW_RESTORE);
        SetForegroundWindow(c.best);
    } else {
        // packaged apps: start / activate by AppUserModelID
        std::wstring uri = L"shell:AppsFolder\\" + g_curAppId;
        SHELLEXECUTEINFOW ei{sizeof(ei)};
        ei.fMask = SEE_MASK_ASYNCOK | SEE_MASK_FLAG_NO_UI;
        ei.lpVerb = L"open";
        ei.lpFile = uri.c_str();
        ei.nShow = SW_SHOWNORMAL;
        ShellExecuteExW(&ei);
    }
}

static void PlacePopup(int pw, int ph, int& x, int& y) {
    RECT trayRc;
    GetWindowRect(g_tray, &trayRc);
    RECT cl;
    GetClientRect(g_hwnd, &cl);
    Layout L = ComputeLayout((float)cl.right, (float)cl.bottom);
    POINT anchor{(LONG)L.cover.X, 0};
    ClientToScreen(g_hwnd, &anchor);

    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g_tray, MONITOR_DEFAULTTONEAREST), &mi);

    x = min((int)anchor.x, (int)mi.rcMonitor.right - pw - 8);
    x = max(x, (int)mi.rcMonitor.left + 8);
    bool above = (trayRc.top + trayRc.bottom) / 2 > (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;
    y = above ? trayRc.top - ph - 1 : trayRc.bottom + 1;
}

// ---- drawing

// Two-color fill with a soft join around position p (0..1 along the brush), width set by the strength.
static void SetSliderBlend(G::LinearGradientBrush& br, float p, const G::Color& filled, const G::Color& rest) {
    const float half = min(g_set.sliderFade / 200.0f, max(0.0f, min(p, 1.0f - p)));
    const float a = min(max(p - half, 0.0005f), 0.999f);
    const float b = min(max(p + half, a + 0.0005f), 0.9995f);
    const G::Color colors[4] = {filled, filled, rest, rest};
    const G::REAL stops[4] = {0.0f, a, b, 1.0f};
    br.SetInterpolationColors(colors, stops, 4);
}

// Color of the remaining part: 0 = the accent itself, 100 = almost black.
static G::Color SliderRestColor(BYTE r, BYTE g, BYTE b) {
    const int keep = 100 - g_set.sliderShade * 92 / 100;
    return G::Color(255, (BYTE)(r * keep / 100), (BYTE)(g * keep / 100), (BYTE)(b * keep / 100));
}

// Thumb of both sliders: a neutral color halfway between the filled and the remaining part.
// grow: 0 = hidden, 1 = full size (linear animation progress, eased here)
static void DrawThumb(G::Graphics& g, float x, float y, const G::Color& filled, const G::Color& rest, float grow) {
    const float k = Smooth(grow);
    const float radius = g_set.thumbSize * 0.12f * (float)g_scale * k;
    if (radius < 0.3f) return;
    G::SolidBrush br(G::Color((BYTE)(255 * k), (BYTE)((filled.GetR() + rest.GetR()) / 2),
                              (BYTE)((filled.GetG() + rest.GetG()) / 2), (BYTE)((filled.GetB() + rest.GetB()) / 2)));
    g.FillEllipse(&br, x - radius, y - radius, radius * 2, radius * 2);
}

static bool SliderThumbVisible(bool hovered) {
    return g_set.sliderThumb == 1 || (g_set.sliderThumb == 0 && hovered);
}

static void DrawSlider(G::Graphics& g, const G::RectF& r, double frac, bool filled, float thumbGrow,
                       const G::Color& rest, const G::Color& accent) {
    float s = (float)g_scale;
    float x0, x1;
    SliderSpan(r, x0, x1);
    float cy = r.Y + r.Height / 2, th = g_set.popupSliderH * s;
    frac = frac < 0 ? 0 : (frac > 1 ? 1 : frac);
    float fx = x0 + (x1 - x0) * (float)frac;

    G::GraphicsPath tp;
    AddRoundRect(tp, G::RectF(x0, cy - th / 2, x1 - x0, th), th / 2);
    if (filled && g_set.sliderFade > 0) {
        const float gx0 = x0 - 1, gx1 = x1 + 1;
        G::LinearGradientBrush br(G::PointF(gx0, 0), G::PointF(gx1, 0), accent, rest);
        SetSliderBlend(br, (fx - gx0) / (gx1 - gx0), accent, rest);
        g.FillPath(&br, &tp);
    } else {
        G::SolidBrush tb(rest);
        g.FillPath(&tb, &tp);
        if (filled && fx - x0 > 0.5f) {
            G::SolidBrush ab(accent);
            G::GraphicsPath fp;
            AddRoundRect(fp, G::RectF(x0, cy - th / 2, max(th, fx - x0), th), th / 2);
            g.FillPath(&ab, &fp);
        }
    }
    if (filled) DrawThumb(g, fx, cy, accent, rest, thumbGrow);
}

static double VolumeVerticalFrac(const G::RectF& r, int py) {
    float top = r.Y + 7 * (float)g_scale;
    float bottom = r.Y + r.Height - 7 * (float)g_scale;
    double v = (bottom - py) / (double)(bottom - top);
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}

static void CycleRepeatMode() {
    if (!g_has) return;
    const RepeatMode next = g_repeatMode == RepeatMode::None
                                ? RepeatMode::List
                                : (g_repeatMode == RepeatMode::List ? RepeatMode::Track : RepeatMode::None);
    SendCommand(Cmd::Repeat, (int64_t)next);
    g_repeatMode = next;  // the real state arrives with the next snapshot
}

static void ToggleShuffle() {
    if (!g_has) return;
    g_shuffleOn = !g_shuffleOn;
    SendCommand(Cmd::Shuffle, g_shuffleOn);
}

// The menu uses the same color as the mini player (the "Цвет" setting); on the light menu it is darkened
// when it would be unreadable.
static void PopupAccent(BYTE& r, BYTE& g, BYTE& b, bool light) {
    if (g_hasAccent) {
        r = g_accR;
        g = g_accG;
        b = g_accB;
    } else {
        if (light) {
            r = 0;
            g = 90;
            b = 175;
        } else {
            r = 110;
            g = 175;
            b = 255;
        }
        return;
    }
    if (light) {
        float h, sat, v;
        RgbToHsv(r, g, b, h, sat, v);
        if (sat > 0.08f) sat = min(1.0f, sat * 1.35f + 0.15f);
        v = min(v, 0.42f);
        HsvToRgb(h, sat, v, r, g, b);
    }
}

// Segoe MDL2 Assets speaker glyphs: stepped like the Windows tray icon (1 / 2 / 3 waves)
static const wchar_t* VolumeGlyph(bool ok, bool muted, float v) {
    if (!ok) return L"\uE995";
    if (muted) return L"\uE74F";
    if (v <= 0.001f) return L"\uE74F";  // 0% looks the same as mute
    if (v <= 0.33f) return L"\uE993";
    if (v <= 0.66f) return L"\uE994";
    return L"\uE995";
}

static void VolWndSize(int mode, int& w, int& h) {
    float s = (float)g_scale;
    const float k = max(0.7f, g_set.popupVolSize / 12.0f);  // grows with the percent text size
    if (mode == 2) {  // narrow vertical slider
        w = (int)ceilf(32 * s * k);
        h = (int)ceilf(98 * s);
    } else {  // hover toast with the percent
        w = (int)ceilf(46 * s * k);
        h = (int)ceilf(26 * s * k);
    }
}

static G::RectF VolTrackRect(int w, int h) {
    float s = (float)g_scale;
    float top = 12 * s + g_set.popupVolSize * 0.875f * s;  // under the percent text
    return G::RectF(w / 2.0f - 9 * s, top, 18 * s, h - top - 6 * s);
}

// Panel rectangle in menu coordinates: its bottom edge is the top edge of the speaker highlight
static G::RectF VolPanelRect(const PopupLayout& P) {
    int w, h;
    VolWndSize(2, w, h);
    const float bottom = (float)std::lround(P.volIcon.Y);
    const float height = min((float)h, bottom - 1);
    const float x = (float)std::lround(P.volIcon.X + P.volIcon.Width / 2 - w / 2.0f);
    return G::RectF(min(x, P.W - w - 1), bottom - height, (float)w, height);
}

// toast = only the percent; otherwise the vertical slider (drawn over the menu, so it is opaque)
static void DrawVolContent(G::Graphics& g, int w, int h, bool toast, bool solid) {

    const float s = (float)g_scale;
    const bool light = g_popupLight;
    const BYTE fg = light ? 0 : 255;
    const G::Color cBg = light ? G::Color(255, 243, 243, 243) : G::Color(255, 43, 43, 43);
    const G::Color cBorder = light ? G::Color(255, 204, 204, 204) : G::Color(255, 76, 76, 76);
    BYTE aR = fg, aG = fg, aB = fg;
    if (g_set.popupTextTheme) {
        PopupAccent(aR, aG, aB, light);
    }
    const G::Color accent(255, aR, aG, aB);  // same as an active button
    const G::Color cRest = SliderRestColor(aR, aG, aB);
    const G::Color cPct(165, aR, aG, aB);

    if (solid) {
        G::SolidBrush bg(cBg);
        g.FillRectangle(&bg, 0.0f, 0.0f, (G::REAL)w, (G::REAL)h);
    }
    G::Pen border(cBorder, 1.0f);
    g.DrawRectangle(&border, 0.5f, 0.5f, (G::REAL)w - 1, (G::REAL)h - 1);

    wchar_t pct[16];
    int percent = (int)std::lround((g_card.muted ? 0.0f : g_card.vol) * 100.0f);
    _snwprintf(pct, 16, L"%d%%", percent);
    pct[15] = 0;

    G::StringFormat sfCenter;
    sfCenter.SetAlignment(G::StringAlignmentCenter);
    sfCenter.SetLineAlignment(G::StringAlignmentCenter);
    sfCenter.SetFormatFlags(G::StringFormatFlagsNoWrap);
    G::SolidBrush bPct(cPct);

    if (toast) {
        G::Font f(L"Segoe UI Semibold", g_set.popupVolSize * s, G::FontStyleRegular, G::UnitPixel);
        g.DrawString(pct, -1, &f, G::RectF(0, 0, (G::REAL)w, (G::REAL)h), &sfCenter, &bPct);
        return;
    }

    G::Font f(L"Segoe UI Semibold", g_set.popupVolSize * 0.875f * s, G::FontStyleRegular, G::UnitPixel);
    g.DrawString(pct, -1, &f, G::RectF(0, 3 * s, (G::REAL)w, 16 * s * max(1.0f, g_set.popupVolSize / 12.0f)), &sfCenter, &bPct);

    G::RectF tr = VolTrackRect(w, h);
    float cx = w / 2.0f;
    float top = tr.Y + 7 * s, bottom = tr.Y + tr.Height - 7 * s;
    float value = g_card.muted ? 0.0f : g_card.vol;
    float fy = bottom - (bottom - top) * value;
    if (g_set.sliderFade > 0) {
        const float gy0 = bottom + 3 * s, gy1 = top - 3 * s;  // runs upwards, past the round caps
        G::LinearGradientBrush br(G::PointF(0, gy0), G::PointF(0, gy1), accent, cRest);
        SetSliderBlend(br, (gy0 - fy) / (gy0 - gy1), accent, cRest);
        G::Pen blended(&br, 3.5f * s);
        blended.SetStartCap(G::LineCapRound);
        blended.SetEndCap(G::LineCapRound);
        g.DrawLine(&blended, cx, bottom, cx, top);
    } else {
        G::Pen rail(cRest, 3.5f * s);
        rail.SetStartCap(G::LineCapRound);
        rail.SetEndCap(G::LineCapRound);
        g.DrawLine(&rail, cx, top, cx, bottom);
        G::Pen active(accent, 3.5f * s);
        active.SetStartCap(G::LineCapRound);
        active.SetEndCap(G::LineCapRound);
        g.DrawLine(&active, cx, bottom, cx, fy);
    }
    DrawThumb(g, cx, fy, accent, cRest, g_thumbVol);
}

static void DrawVol(G::Graphics& g, int w, int h) {
    g.Clear(G::Color(0, 0, 0, 0));
    g.SetSmoothingMode(G::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    g.SetPixelOffsetMode(G::PixelOffsetModeHalf);
    DrawVolContent(g, w, h, g_volMode == 1, !g_volAcr);  // with acrylic the system draws the material
}

static void DrawVolPanel(G::Graphics& g, const PopupLayout& P) {
    if (!VolInPopup() || !g_volPopupOpen || !g_card.volOk) return;
    const G::RectF r = VolPanelRect(P);
    const float left = AnimLeft(g_volAnimStart, VolAnimMs());
    G::GraphicsState st = g.Save();
    g.SetClip(r);  // nothing is ever drawn below the top edge of the speaker highlight
    g.TranslateTransform(r.X, r.Y + (float)std::lround(r.Height * left));
    DrawVolContent(g, (int)r.Width, (int)r.Height, false, true);
    g.Restore(st);
}

static void DrawPopup(G::Graphics& g, int w, int h) {
    g.Clear(G::Color(0, 0, 0, 0));
    g.SetSmoothingMode(G::SmoothingModeAntiAlias);
    g.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    g.SetPixelOffsetMode(G::PixelOffsetModeHalf);

    const float s = (float)g_scale;
    const bool light = g_popupLight;
    const BYTE fg = light ? 0 : 255;
    const G::Color cBg = light ? G::Color(255, 243, 243, 243) : G::Color(255, 43, 43, 43);
    const G::Color cBorder = light ? G::Color(255, 204, 204, 204) : G::Color(255, 76, 76, 76);
    const G::Color cText(255, fg, fg, fg);
    const BYTE dimA = light ? 140 : 150;
    const G::Color cHover(light ? 24 : 30, fg, fg, fg);
    const G::Color cSep(light ? 40 : 48, fg, fg, fg);
    const G::Color cTrack(light ? 55 : 80, fg, fg, fg);

    BYTE aR = fg, aG = fg, aB = fg;
    if (g_set.popupTextTheme) {
        PopupAccent(aR, aG, aB, light);
    }
    const G::Color accent(255, aR, aG, aB);

    const G::Color cAccentDim(dimA, aR, aG, aB);

    PopupLayout P = ComputePopupLayout((int)g_items.size());

    // flat Win10 menu surface: square corners, 1px border
    if (!g_popupAcr) {  // with acrylic the surface stays transparent and the system draws the material
        G::SolidBrush bg(cBg);
        g.FillRectangle(&bg, 0.0f, 0.0f, (G::REAL)w, (G::REAL)h);
    }
    if (g_popupBgDirty || g_popupBgLight != light ||
        (g_popupBg && ((int)g_popupBg->GetWidth() != w || (int)g_popupBg->GetHeight() != h)))
        BuildPopupBackground(w, h, light);
    if (g_set.popupBgMode != 0) DrawFadedBg(g, g_fadePopup, g_popupBg.get(), w, h);
    G::Pen border(cBorder, 1.0f);
    g.DrawRectangle(&border, 0.5f, 0.5f, (G::REAL)w - 1, (G::REAL)h - 1);

    G::Font fTitle(L"Segoe UI Semibold", g_set.popupTitleSize * s, G::FontStyleRegular, G::UnitPixel);
    G::Font fArtist(L"Segoe UI", g_set.popupArtistSize * s, G::FontStyleRegular, G::UnitPixel);
    G::Font fApp(L"Segoe UI", g_set.popupAppSize * s, G::FontStyleRegular, G::UnitPixel);
    G::Font fTime(L"Segoe UI", g_set.popupTimeSize * s, G::FontStyleRegular, G::UnitPixel);
    G::Font fList(L"Segoe UI", g_set.popupListSize * s, G::FontStyleRegular, G::UnitPixel);
    G::Font fIcon(L"Segoe MDL2 Assets", 15 * s, G::FontStyleRegular, G::UnitPixel);

    G::StringFormat sfTrim;
    sfTrim.SetTrimming(G::StringTrimmingEllipsisCharacter);
    sfTrim.SetFormatFlags(G::StringFormatFlagsNoWrap);
    sfTrim.SetLineAlignment(G::StringAlignmentCenter);
    G::StringFormat sfTimeL(G::StringFormat::GenericTypographic());
    sfTimeL.SetFormatFlags(sfTimeL.GetFormatFlags() | G::StringFormatFlagsNoWrap);
    sfTimeL.SetLineAlignment(G::StringAlignmentCenter);
    G::StringFormat sfTimeR(&sfTimeL);
    sfTimeR.SetAlignment(G::StringAlignmentFar);
    G::StringFormat sfCenter;
    sfCenter.SetAlignment(G::StringAlignmentCenter);
    sfCenter.SetLineAlignment(G::StringAlignmentCenter);
    G::StringFormat sfPlain;
    sfPlain.SetFormatFlags(G::StringFormatFlagsNoWrap);

    G::SolidBrush bText(cText), bHover(cHover);
    G::SolidBrush bDim(G::Color(dimA, fg, fg, fg));
    G::SolidBrush bAccent(accent), bAccentDim(cAccentDim);

    // ---------------- player card
    {
        G::GraphicsPath cp;
        cp.AddRectangle(P.cover);
        if (g_has && g_cover) {
            G::GraphicsState st = g.Save();
            g.SetClip(&cp);
            g.DrawImage(g_cover.get(), P.cover);
            g.Restore(st);
        } else {
            G::SolidBrush ph(cTrack);
            g.FillPath(&ph, &cp);
            G::Font nf(L"Segoe UI Symbol", P.cover.Height * 0.5f, G::FontStyleRegular, G::UnitPixel);
            g.DrawString(L"\u266A", -1, &nf, P.cover, &sfCenter, &bDim);
        }

        const std::wstring title = g_has ? (g_title.empty() ? std::wstring(Tr(L"Untitled", L"Без названия")) : g_title)
                                         : std::wstring(Tr(L"Nothing playing", L"Ничего не играет"));
        // hovering the text shows that a click jumps to the source app
        if (g_popupHover == A_TEXT) {
            g.FillRectangle(&bHover, P.textArea);
        }
        g.DrawString(title.c_str(), -1, &fTitle, P.title, &sfTrim, &bAccent);
        if (g_has && !g_artist.empty()) g.DrawString(g_artist.c_str(), -1, &fArtist, P.artist, &sfTrim, &bAccentDim);
        if (g_has) {
            std::wstring an = FriendlyAppName(g_curAppId);
            g.DrawString(an.c_str(), -1, &fApp, P.appName, &sfTrim, &bAccentDim);
        }



        // progress
        bool hasDur = g_has && g_card.dur > 0;
        double shown = (g_drag == 1) ? g_dragPos : g_card.pos;
        std::wstring tl = hasDur ? FmtTime(shown) : L"-:--";
        std::wstring tr = hasDur ? FmtTime(g_card.dur) : L"-:--";
        g.DrawString(tl.c_str(), -1, &fTime, P.timeL, &sfTimeL, &bAccentDim);
        g.DrawString(tr.c_str(), -1, &fTime, P.timeR, &sfTimeR, &bAccentDim);
        DrawSlider(g, P.track, hasDur ? shown / g_card.dur : 0, hasDur,
                   g_thumbProg, SliderRestColor(aR, aG, aB), accent);

        // ---- transport row with the native Windows glyph font (Segoe MDL2 Assets); every icon uses the common color
        const float ic = g_set.popupIconScale / 100.0f;
        G::Font gSide(L"Segoe MDL2 Assets", 17 * s * ic, G::FontStyleRegular, G::UnitPixel);
        G::Font gMain(L"Segoe MDL2 Assets", 21 * s * ic, G::FontStyleRegular, G::UnitPixel);
        G::Font gPlay(L"Segoe MDL2 Assets", 24 * s * ic, G::FontStyleRegular, G::UnitPixel);
        G::SolidBrush icoAcc(G::Color(g_has ? 255 : 90, aR, aG, aB));
        const wchar_t* tg[3] = {L"\uE892", g_playing ? L"\uE769" : L"\uE768", L"\uE893"};
        for (int i = 0; i < 3; i++) {
            if (g_popupHover == A_BTN0 + i && g_has) g.FillRectangle(&bHover, P.btn[i]);
            g.DrawString(tg[i], -1, i == 1 ? &gPlay : &gMain, P.btn[i], &sfCenter, &icoAcc);
        }

        const G::Color inactiveBtnC = cAccentDim;

        // shuffle (state is synced with the app through the Windows media session)
        {
            if (g_popupHover == A_SHUFFLE && g_has) g.FillRectangle(&bHover, P.shuffleBtn);
            G::SolidBrush shuffleBrush(g_has ? (g_shuffleOn ? G::Color(255, aR, aG, aB) : inactiveBtnC)
                                             : G::Color(60, aR, aG, aB));
            g.DrawString(L"\uE8B1", -1, &gSide, P.shuffleBtn, &sfCenter, &shuffleBrush);
        }

        // repeat: off / all / one
        {
            const bool rOn = g_repeatMode != RepeatMode::None;
            if (g_popupHover == A_REPEAT && g_has) g.FillRectangle(&bHover, P.repeatBtn);
            G::SolidBrush repeatBrush(g_has ? (rOn ? G::Color(255, aR, aG, aB) : inactiveBtnC)
                                            : G::Color(60, aR, aG, aB));
            g.DrawString(g_repeatMode == RepeatMode::Track ? L"\uE8ED" : L"\uE8EE", -1, &gSide, P.repeatBtn,
                         &sfCenter, &repeatBrush);
        }


        // speaker: muted/0% -> color of inactive buttons (time), active -> common theme color
        {
            if ((g_popupHover == A_VOLICON || g_volPopupOpen) && g_card.volOk) g.FillRectangle(&bHover, P.volIcon);
            const bool isMuted = g_card.muted || g_card.vol <= 0.001f;
            G::Color volC = !g_card.volOk ? G::Color(90, aR, aG, aB)
                                          : (isMuted ? inactiveBtnC : G::Color(255, aR, aG, aB));
            G::SolidBrush bIcon(volC);
            g.DrawString(VolumeGlyph(g_card.volOk, g_card.muted, g_card.vol), -1, &gSide, P.volIcon, &sfCenter,
                         &bIcon);
        }
    }

    // ---------------- separator
    G::Pen sepPen(cSep, 1.0f);
    g.DrawLine(&sepPen, 1.0f, P.sepY, (G::REAL)w - 1, P.sepY);

    // ---------------- sources list
    bool pinnedFound = false;
    for (auto const& it : g_items)
        if (!it.appId.empty() && it.appId == g_pinnedAppId) pinnedFound = true;

    G::SolidBrush bCheck(accent);  // the selection tick uses the common color
    for (int i = 0; i < (int)g_items.size(); i++) {
        const PopupItem& it = g_items[i];
        G::RectF r = PopupItemRect(P, i);
        if (r.Y + r.Height > (G::REAL)h - 2.0f) break;
        bool selected = (i == 0) ? (g_pinnedAppId.empty() || !pinnedFound) : (it.appId == g_pinnedAppId);

        if (g_popupHover == i) g.FillRectangle(&bHover, r);

        if (selected)
            g.DrawString(L"\uE73E", -1, &fIcon, G::RectF(r.X + 4 * s, r.Y, 22 * s, r.Height), &sfCenter, &bCheck);

        const float thumb = min(20 * s, r.Height - 4 * s);
        G::RectF tr(r.X + 30 * s, r.Y + (r.Height - thumb) / 2, thumb, thumb);
        G::GraphicsPath tp;
        AddRoundRect(tp, tr, 2 * s);
        if (it.thumb) {
            G::GraphicsState st = g.Save();
            g.SetClip(&tp);
            g.DrawImage(it.thumb.get(), tr);
            g.Restore(st);
        } else if (i != 0) {  // the "Auto" row has no icon
            G::SolidBrush ph(cTrack);
            g.FillPath(&ph, &tp);
            G::Font nf(L"Segoe UI Symbol", 12 * s, G::FontStyleRegular, G::UnitPixel);
            g.DrawString(L"\u266A", -1, &nf, tr, &sfCenter, &bText);
        }

        float tx = r.X + 58 * s;
        float tw = max(0.f, r.X + r.Width - 30 * s - tx);
        if (i == 0) {
            // without an icon the word starts where the icons of the other rows do
            g.DrawString(Tr(L"Auto", L"Авто"), -1, &fList, G::RectF(tr.X, r.Y, tx + tw - tr.X, r.Height), &sfTrim,
                         &bAccent);
        } else {
            g.DrawString(it.appName.c_str(), -1, &fList, G::RectF(tx, r.Y, tw, r.Height), &sfTrim, &bAccent);
            std::wstring rest;
            if (!it.artist.empty()) rest = it.artist;
            if (!it.title.empty()) rest += (rest.empty() ? L"" : L" \u2013 ") + it.title;
            if (!rest.empty()) {
                G::RectF bb;
                g.MeasureString(it.appName.c_str(), -1, &fList, G::PointF(0, 0), &sfPlain, &bb);
                float nw = bb.Width - 4 * s;
                if (tw > nw + 24 * s) {
                    std::wstring full = L"  \u2014  " + rest;
                    g.DrawString(full.c_str(), -1, &fList, G::RectF(tx + nw, r.Y, tw - nw, r.Height), &sfTrim,
                                 &bAccentDim);
                }
            }
            if (it.playing) {
                G::SolidBrush ab(accent);
                g.DrawString(L"\uE768", -1, &fIcon, G::RectF(r.X + r.Width - 28 * s, r.Y, 22 * s, r.Height), &sfCenter, &ab);
            }
        }
    }

    DrawVolPanel(g, P);  // last: on top of everything
}

// ---- volume window: its own top-level acrylic window above the speaker icon
static int g_volX = 0, g_volY = 0, g_volW = 0, g_volH = 0;
static bool g_volForce = false;
static bool g_volHover = false;  // the pointer is over the acrylic volume window
static DWORD g_outsideSince = 0;  // when the cursor left the menu (auto-hide)

static void PaintVolWnd() {
    if (!g_volWnd || g_volMode == 0) return;
    RECT rc, wr;
    GetClientRect(g_volWnd, &rc);
    GetWindowRect(g_volWnd, &wr);
    POINT pos{wr.left, wr.top};
    if (g_volAcr) PaintGdi(g_volWnd, rc.right, rc.bottom, DrawVol);
    else PaintLayered(g_volWnd, rc.right, rc.bottom, &pos, DrawVol);
}

// Decides whether the toast / slider window is needed, places it above the speaker icon and repaints it.
static void SyncVolWnd() {
    int want = 0;
    if (g_popup && g_card.volOk && !g_menuClosing) {
        if (g_volPopupOpen) want = VolInPopup() ? 0 : 2;
        else if (g_popupHover == A_VOLICON && g_volWheelUntil != 0 &&
                 (int)(g_volWheelUntil - GetTickCount()) > 0)
            want = 1;
    }

    if (want == 0) {
        if (g_volWnd && g_volMode != 0) {
            ShowWindow(g_volWnd, SW_HIDE);
            g_volMode = 0;
            g_volHover = false;
        }
        return;
    }

    int w, h;
    VolWndSize(want, w, h);
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    float s = (float)g_scale;
    // final menu position, not the current one: the menu itself may still be moving
    int x = g_menuX + (int)std::lround(P.volIcon.X + P.volIcon.Width / 2) - w / 2;
    // the slider sits right on the speaker highlight, the percent toast keeps a small gap
    int y = g_menuY + (int)std::lround(P.volIcon.Y) - h - (want == 2 ? 0 : (int)(3 * s));

    bool moved = g_volForce || want != g_volMode || x != g_volX || y != g_volY || w != g_volW || h != g_volH;
    if (!g_volWnd) {
        g_volWnd = CreateAcrylicWindow(L"WhTaskbarMiniPlayerVol", x, y, w, h, g_volAcr, g_popupLight, true);
        if (!g_volWnd) return;
        moved = true;
    }
    g_volMode = want;
    if (moved) {
        g_volX = x;
        g_volY = y;
        g_volW = w;
        g_volH = h;
        g_volForce = false;
        SetWindowPos(g_volWnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    PaintVolWnd();
}

static void PaintPopupSurface() {
    if (!g_popup) return;
    RECT rc, wr;
    GetClientRect(g_popup, &rc);
    GetWindowRect(g_popup, &wr);
    POINT pos{wr.left, wr.top};
    if (g_popupAcr) PaintGdi(g_popup, rc.right, rc.bottom, DrawPopup);
    else PaintLayered(g_popup, rc.right, rc.bottom, &pos, DrawPopup, g_menuAlpha);
}

static void PaintPopup() {
    if (!g_popup) return;
    PaintPopupSurface();
    SyncVolWnd();
}

static void ResizePopup() {
    if (!g_popup) return;
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    int pw = (int)ceilf(P.W), ph = (int)ceilf(P.H);
    int x, y;
    PlacePopup(pw, ph, x, y);
    g_menuSlide = (g_menuSlide < 0 ? -ph : ph) * 35 / 100;
    g_menuX = x;
    g_menuY = y;
    g_menuW = pw;
    g_menuH = ph;
    ApplyMenuPos();
    g_volForce = true;  // keep the volume window above the popup
}

// removes the menu at once
static void DestroyPopup() {
    HWND vw = g_volWnd;
    g_volWnd = nullptr;
    g_volMode = 0;
    g_volHover = false;
    g_volPopupOpen = false;
    if (vw) DestroyWindow(vw);
    HWND p = g_popup;
    g_popup = nullptr;
    g_popupHover = -1;
    g_popupTracking = false;
    g_drag = 0;
    if (!g_menuClosing) g_popupClosedTick = GetTickCount();  // otherwise set when the closing started
    g_menuClosing = false;
    g_menuAnimStart = 0;
    g_menuAlpha = 255;
    g_menuClipped = false;
    g_outsideSince = 0;
    ReleaseVolCtls();
    if (p) {
        SendCommand(Cmd::MenuClose);
        DestroyWindow(p);
    }
}

// closes the menu with the same slide it opened with
static void ClosePopup() {
    if (!g_popup || g_menuClosing) return;
    if (MenuAnimMs() == 0) {
        DestroyPopup();
        return;
    }
    g_closeFrom = 0.0f;
    if (g_menuAnimStart) {  // closed halfway through opening: continue from the current position
        const float t = min(1.0f, (GetTickCount() - g_menuAnimStart) / (float)MenuAnimMs());
        g_closeFrom = 1.0f - Bezier(t, 0.1f, 0.9f, 0.2f, 1.0f);
    }
    g_closeAlpha = g_menuAlpha;
    g_menuClosing = true;
    g_menuAnimStart = g_popupClosedTick = GetTickCount();
    g_drag = 0;
    g_popupHover = -1;
    KillTimer(g_popup, TIMER_POPUP);
    SyncVolWnd();  // hides the separate volume window
    SendCommand(Cmd::MenuClose);
    ApplyMenuPos();
}

static void RefreshVolume() {
    GatherVolCtls(g_curAppId);
    UpdateCardVolume();
}

// Takes over the latest snapshot of the media thread.
static void ApplyMediaState() {
    std::unique_ptr<MediaState> st;
    {
        std::lock_guard<std::mutex> lock(g_mediaLock);
        st = std::move(g_pending);
    }
    if (!st) return;

    const bool appChanged = st->appId != g_curAppId;
    if (st->cover != g_cover) {
        if (BgFadeMs() > 0 && g_hwnd) {
            HoldBackground(g_fadeMini, g_bg);
            if (!g_popup) g_popupBg.reset();  // a closed menu has nothing on screen to fade from
            HoldBackground(g_fadePopup, g_popupBg);
            g_bgFadeStart = GetTickCount();
            SetTimer(g_hwnd, TIMER_BGFADE, 15, nullptr);
        }
        g_cover = std::move(st->cover);
        g_bgDirty = true;
        g_popupBgDirty = true;
    }
    g_hasAccent = st->hasAccent;
    g_accR = st->accR;
    g_accG = st->accG;
    g_accB = st->accB;
    g_has = st->has;
    g_playing = st->playing;
    g_title = std::move(st->title);
    g_artist = std::move(st->artist);
    g_curAppId = std::move(st->appId);

    UpdateAnimation();
    ApplyVisibility();
    Render();

    if (!g_popup || g_menuClosing) return;
    const size_t before = g_items.size();
    g_items.resize(1);  // keep the "Auto" row
    for (auto& src : st->sources) g_items.push_back(std::move(src));
    g_card.start = st->start;
    g_card.dur = st->dur > 0.5 ? st->dur : 0;
    g_card.rawPos = st->pos;
    g_card.updated = st->updated;
    g_card.canSeek = g_card.dur > 0 && st->canSeek;
    g_repeatMode = st->repeat;
    g_shuffleOn = st->shuffle;
    UpdateCardTimeline();
    if (appChanged) RefreshVolume();
    if (g_items.size() != before) ResizePopup();
    PaintPopup();
}

static void SelectSource(int i) {
    if (i < 0 || i >= (int)g_items.size()) return;
    g_pinnedAppId = g_items[i].appId;
    Wh_SetStringValue(L"pinnedApp", g_pinnedAppId.c_str());
    SendCommand(Cmd::Pin, 0, g_pinnedAppId);
}

static void UpdateDrag(int px) {
    if (!g_popup) return;
    if (g_drag == 1) {
        PopupLayout P = ComputePopupLayout((int)g_items.size());
        if (px != g_dragX) {  // the track shifts when the label gains a digit; don't feed that back while resting
            g_dragPos = SliderFrac(P.track, px) * g_card.dur;
            g_dragX = px;
        }
    } else if (g_drag == 3 && !VolInPopup() && g_volWnd) {  // slider in its own window
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(g_volWnd, &pt);
        SetAppVolume((float)VolumeVerticalFrac(VolTrackRect(g_volW, g_volH), pt.y));
    } else if (g_drag == 3 && VolInPopup()) {  // slider inside the menu
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(g_popup, &pt);
        const G::RectF r = VolPanelRect(ComputePopupLayout((int)g_items.size()));
        SetAppVolume((float)VolumeVerticalFrac(VolTrackRect((int)r.Width, (int)r.Height), pt.y - (int)r.Y));
    }
}

static void SeekTo(double pos) {
    if (!g_has || !g_card.canSeek || g_card.dur <= 0) return;
    SendCommand(Cmd::Seek, (int64_t)((pos + g_card.start) * 1e7));
    g_card.pos = pos;
    g_card.rawPos = pos + g_card.start;
    g_card.updated = winrt::clock::now();
}

static void EndDrag() {
    if (g_drag == 1) SeekTo(g_dragPos);
    g_drag = 0;
    PaintPopup();
}

static bool StepThumb(float& v, bool show, float step) {
    const float target = show ? 1.0f : 0.0f;
    if (v == target) return false;
    v = show ? min(1.0f, v + step) : max(0.0f, v - step);
    return true;
}

static void StepFx() {
    const DWORD now = GetTickCount();
    const int thumbMs = ThumbAnimMs();
    const float step = thumbMs > 0 ? (now - g_fxLast) / (float)thumbMs : 1.0f;
    g_fxLast = now;

    if (g_menuClosing) {
        ApplyMenuPos();
        if (now - g_menuAnimStart >= (DWORD)MenuCloseMs()) DestroyPopup();
        return;
    }

    if (g_menuAnimStart) {
        ApplyMenuPos();
        if (!g_menuAnimStart) {  // finished
            g_volForce = true;
            PaintPopup();
        }
    }

    const bool canSeek = g_has && g_card.dur > 0 && g_card.canSeek;
    const bool prog = StepThumb(g_thumbProg,
                                g_has && g_card.dur > 0 &&
                                    SliderThumbVisible(canSeek && (g_popupHover == A_PROG || g_drag == 1)),
                                step);
    const bool vol = StepThumb(
        g_thumbVol, g_volPopupOpen && SliderThumbVisible(g_popupHover == A_VOLPANEL || g_volHover || g_drag == 3), step);

    if (prog || vol || g_volAnimStart) PaintPopup();
}

static LRESULT CALLBACK VolProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_NCHITTEST:
            if (g_volMode != 2) return HTTRANSPARENT;  // the hover toast never steals the mouse
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            if (g_volAcr) PaintVolWnd();
            return 0;
        }
        case WM_SETCURSOR:
            if (g_volMode == 2) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_LBUTTONDOWN:
            if (g_volMode == 2 && g_card.volOk) {
                g_drag = 3;
                UpdateDrag(0);
                PaintPopup();
            }
            return 0;
        case WM_MOUSEMOVE: {
            const bool entered = !g_volHover;
            if (entered) {
                g_volHover = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
            }
            if (g_drag == 3) UpdateDrag(0);
            if (entered || g_drag == 3) PaintPopup();
            return 0;
        }
        case WM_MOUSELEAVE:
            g_volHover = false;
            PaintVolWnd();
            return 0;
        case WM_LBUTTONUP:
            if (g_drag == 3) EndDrag();
            return 0;
        case WM_MOUSEWHEEL:
            if (g_card.volOk) {
                SetAppVolume(g_card.vol + GET_WHEEL_DELTA_WPARAM(wp) / 120.0f * 0.05f);  // 5% per notch
                PaintPopup();
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    // no input while the menu is sliding away
    if (g_menuClosing && ((msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) || msg == WM_MOUSELEAVE)) return 0;
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            if (g_popupAcr) PaintPopup();
            return 0;
        }

        case WM_MOUSEWHEEL: {
            POINT pt{(short)LOWORD(lp), (short)HIWORD(lp)};
            ScreenToClient(hwnd, &pt);
            int hit = PopupHit(pt.x, pt.y);
            float steps = GET_WHEEL_DELTA_WPARAM(wp) / 120.0f;
            if (hit == A_PROG) {  // seek 5 s per notch
                if (g_has && g_card.dur > 0 && g_card.canSeek) {
                    double np = g_card.pos + steps * 5.0;
                    SeekTo(np < 0 ? 0 : (np > g_card.dur ? g_card.dur : np));
                    PaintPopup();
                }
            } else if (g_card.volOk && (hit == A_VOLICON || hit == A_VOLPANEL)) {
                SetAppVolume(g_card.vol + steps * 0.05f);  // 5% per notch
                if (!g_volPopupOpen) g_volWheelUntil = GetTickCount() + 1000;
                PaintPopup();
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            int px = (short)LOWORD(lp), py = (short)HIWORD(lp);
            if (g_drag) {
                UpdateDrag(px);
                PaintPopup();
            } else {
                int idx = PopupHit(px, py);
                if (idx != g_popupHover) {
                    g_popupHover = idx;
                    PaintPopup();
                }
            }
            if (!g_popupTracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_popupTracking = true;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_popupTracking = false;
            if (!g_drag) {
                g_popupHover = -1;
                PaintPopup();
            }
            return 0;

        case WM_SETCURSOR:
            if (g_popupHover >= 0) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;

        case WM_LBUTTONDOWN: {
            int px = (short)LOWORD(lp), py = (short)HIWORD(lp);
            int hit = PopupHit(px, py);
            if (hit == A_PROG && g_has && g_card.dur > 0 && g_card.canSeek) {
                const PopupLayout P = ComputePopupLayout((int)g_items.size());
                g_dragPos = SliderFrac(P.track, px) * g_card.dur;
                g_dragX = px;
                g_drag = 1;
                PaintPopup();
            } else if (hit == A_VOLPANEL && g_card.volOk) {
                g_drag = 3;
                UpdateDrag(px);
                PaintPopup();
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (g_drag) {
                EndDrag();
                return 0;
            }
            int hit = PopupHit((short)LOWORD(lp), (short)HIWORD(lp));
            bool wasVol = g_volPopupOpen;
            if (hit != A_VOLICON && hit != A_VOLPANEL) g_volPopupOpen = false;  // a click anywhere else closes the volume slider
            if (hit >= 0 && hit < A_BTN0) {
                SelectSource(hit);
            } else if (hit >= A_BTN0 && hit < A_BTN0 + 3) {
                DoButton(hit - A_BTN0);
            } else if (hit == A_VOLICON) {
                g_volPopupOpen = !wasVol && g_card.volOk;
                g_volAnimStart = g_volPopupOpen && VolInPopup() ? GetTickCount() : 0;
                g_thumbVol = 0;
            } else if (hit == A_REPEAT) {
                CycleRepeatMode();
            } else if (hit == A_SHUFFLE) {
                ToggleShuffle();
            } else if (hit == A_TEXT) {
                JumpToSourceApp();
                ClosePopup();
                return 0;
            }
            PaintPopup();
            return 0;
        }

        case WM_RBUTTONUP: {
            int hit = PopupHit((short)LOWORD(lp), (short)HIWORD(lp));
            if (hit == A_VOLICON && g_card.volOk) {
                // silent at the moment (muted or 0%) -> bring the sound back; otherwise mute like 0%
                if (g_card.vol <= 0.001f) SetAppVolume(0.25f);  // also unmutes
                else ToggleMute();
                PaintPopup();
            }
            return 0;
        }

        case WM_TIMER:
            if (wp == TIMER_FX) {
                StepFx();
                return 0;
            }
            if (wp == TIMER_POPUP) {
                bool lbtn = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
                if (g_drag) {  // the cursor may be outside the popup while dragging
                    POINT pt;
                    GetCursorPos(&pt);
                    ScreenToClient(hwnd, &pt);
                    if (!lbtn) {
                        EndDrag();
                    } else {
                        UpdateDrag(pt.x);
                        PaintPopup();
                    }
                    return 0;
                }

                // close on click outside or Esc (the popup never takes focus, so poll)
                bool down = lbtn || (GetAsyncKeyState(VK_RBUTTON) & 0x8000) || (GetAsyncKeyState(VK_MBUTTON) & 0x8000);
                POINT pt;
                GetCursorPos(&pt);
                RECT rc{g_menuX, g_menuY, g_menuX + g_menuW, g_menuY + g_menuH};  // final rect, not the sliding one
                RECT vrc{0, 0, 0, 0};
                bool inVol = g_volWnd && g_volMode && GetWindowRect(g_volWnd, &vrc) && PtInRect(&vrc, pt);
                if ((down && !PtInRect(&rc, pt) && !inVol) || (GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
                    ClosePopup();
                    return 0;
                }
                if (g_set.popupAutoHide > 0) {
                    DWORD now = GetTickCount();
                    if (PtInRect(&rc, pt) || inVol) {
                        g_outsideSince = 0;
                    } else if (!g_outsideSince) {
                        g_outsideSince = now ? now : 1;
                    } else if (now - g_outsideSince >= (DWORD)g_set.popupAutoHide * 1000) {
                        ClosePopup();
                        return 0;
                    }
                }

                g_popupTick++;
                if (g_volMode == 1 && (int)(g_volWheelUntil - GetTickCount()) <= 0) {
                    g_volWheelUntil = 0;
                    SyncVolWnd();
                }
                if (g_popupTick % 8 == 0) {  // ~4 times a second: progress + external volume changes
                    UpdateCardTimeline();
                    UpdateCardVolume();
                    PaintPopup();
                }
                if (g_popupTick % 90 == 0) {  // ~3 seconds: new audio sessions
                    RefreshVolume();
                    PaintPopup();
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void OpenPopup() {
    if (g_popup && !g_menuClosing) {
        ClosePopup();
        return;
    }
    if (GetTickCount() - g_popupClosedTick < 400) return;  // click that just closed it
    DestroyPopup();  // a menu that is still sliding away

    if (g_items.empty()) g_items.emplace_back();  // "Auto"; the last known sources stay until refreshed
    g_popupLight = IsSystemLightTheme();
    g_drag = 0;
    g_popupTick = 0;
    g_card.dur = g_card.pos = 0;
    g_card.canSeek = false;
    RefreshVolume();
    g_volPopupOpen = false;
    g_outsideSince = 0;

    PopupLayout P = ComputePopupLayout((int)g_items.size());
    int pw = (int)ceilf(P.W), ph = (int)ceilf(P.H);
    int x, y;
    PlacePopup(pw, ph, x, y);

    RECT trayRc;
    GetWindowRect(g_tray, &trayRc);
    g_menuX = x;
    g_menuY = y;
    g_menuW = pw;
    g_menuH = ph;
    g_menuSlide = (y < trayRc.top ? ph : -ph) * 35 / 100;  // bottom taskbar: from below, top taskbar: from above
    g_thumbProg = g_thumbVol = 0;
    g_volAnimStart = 0;
    const bool anim = MenuAnimMs() > 0;
    const bool center = ActionCenterStyle();
    const int startX = anim && center ? x + pw : x;
    const int startY = anim && !center ? y + g_menuSlide : y;
    g_menuAlpha = anim && !center ? 0 : 255;
    g_menuClipped = false;

    g_popup = CreateAcrylicWindow(L"WhTaskbarMiniPlayerPopup", startX, startY, pw, ph, g_popupAcr, g_popupLight);
    if (!g_popup) {
        ReleaseVolCtls();
        return;
    }
    g_popupHover = -1;
    SendCommand(Cmd::MenuOpen);
    PaintPopup();
    g_menuAnimStart = anim ? GetTickCount() : 0;
    ApplyMenuPos();  // shows the window
    PaintPopup();
    g_fxLast = GetTickCount();
    SetTimer(g_popup, TIMER_POPUP, 33, nullptr);
    SetTimer(g_popup, TIMER_FX, 10, nullptr);
}

// ================================================================ player window

// Auto-hide taskbar: while it is slid away only a thin strip stays on screen. Our child window sits on that
// strip and swallows the mouse, so the taskbar never slides out when you point at the player. The player is off
// screen at that moment anyway, so it is simply hidden while the taskbar is collapsed and shown again once the
// taskbar is out.
static void CheckTrayCollapsed() {
    HWND hw = g_hwnd;
    if (!g_tray || !hw) return;
    RECT tr;
    if (!GetWindowRect(g_tray, &tr)) return;

    bool collapsed = false;
    if (tr.right - tr.left > tr.bottom - tr.top) {  // horizontal taskbar only
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(MonitorFromWindow(g_tray, MONITOR_DEFAULTTONEAREST), &mi)) {
            bool atBottom = (tr.top + tr.bottom) / 2 > (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;
            int visible = atBottom ? mi.rcMonitor.bottom - tr.top : tr.bottom - mi.rcMonitor.top;
            collapsed = visible <= (int)(6 * g_scale);
        }
    }
    if (collapsed == g_trayCollapsed) return;
    g_trayCollapsed = collapsed;
    ApplyVisibility();
    if (!collapsed) Render();
}

static void SyncAutoHideTimer() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    APPBARDATA abd{sizeof(abd)};
    const bool autoHide = (SHAppBarMessage(ABM_GETSTATE, &abd) & ABS_AUTOHIDE) != 0;
    if (autoHide == g_autoHideTimer) return;
    if (autoHide) {
        g_autoHideTimer = SetTimer(hwnd, TIMER_AUTOHIDE, 200, nullptr) != 0;
    } else {
        KillTimer(hwnd, TIMER_AUTOHIDE);
        g_autoHideTimer = false;
        g_trayCollapsed = false;
        ApplyVisibility();
        Render();
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;

        case WM_APP_MEDIA:
            ApplyMediaState();
            return 0;
        case WM_APP_SETTINGS:
            LoadSettings();  // on the UI thread: no races with drawing
            ResetBgFade();
            g_bgDirty = true;
            g_popupBgDirty = true;
            if (g_popup) DestroyPopup();  // size, colors and acrylic of the menu are applied on the next open
            UpdateAnimation();
            ApplyVisibility();
            Reposition(true);
            return 0;

        case WM_TIMER:
            if (wp == TIMER_LAYOUT) {
                SyncAutoHideTimer();
                Reposition(false);
            } else if (wp == TIMER_BGFADE) {
                if (GetTickCount() - g_bgFadeStart >= (DWORD)BgFadeMs()) {  // last frame: the new picture
                    ResetBgFade();
                    KillTimer(hwnd, TIMER_BGFADE);
                }
                Render();
                if (g_popup) PaintPopup();
            } else if (wp == TIMER_ANIM) {
                if (StepEq()) {
                    Render();
                } else if (!g_playing) {  // bars have faded out
                    KillTimer(hwnd, TIMER_ANIM);
                    g_animTimer = false;
                }
            } else if (wp == TIMER_AUTOHIDE) {
                CheckTrayCollapsed();
            }
            return 0;

        case WM_MOUSEMOVE: {
            int idx = HitTestArea((short)LOWORD(lp), (short)HIWORD(lp));
            if (idx != g_hover) {
                g_hover = idx;
                Render();
            }
            if (!g_tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_tracking = true;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_tracking = false;
            g_hover = -1;
            Render();
            return 0;

        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            if (HitTestArea(pt.x, pt.y) >= 0) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        }

        case WM_LBUTTONDOWN:
            g_pressed = HitTestArea((short)LOWORD(lp), (short)HIWORD(lp));
            return 0;
        case WM_LBUTTONUP: {
            int idx = HitTestArea((short)LOWORD(lp), (short)HIWORD(lp));
            if (idx >= 0 && idx == g_pressed) {
                if (idx == AREA_COVER || idx == AREA_TEXT)
                    OpenPopup();
                else
                    DoButton(idx);
            }
            g_pressed = -1;
            return 0;
        }

        case WM_DESTROY:
            KillTimer(hwnd, TIMER_LAYOUT);
            KillTimer(hwnd, TIMER_ANIM);
            KillTimer(hwnd, TIMER_AUTOHIDE);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ================================================================ thread

static bool RegisterWindowClass(const wchar_t* name, WNDPROC proc) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = proc;
    wc.hInstance = g_instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = name;
    if (RegisterClassW(&wc)) return true;
    Wh_Log(L"RegisterClassW(%s) failed: %u", name, GetLastError());
    return false;
}

// waits for the taskbar (explorer may still be starting)
static HWND WaitForTaskbar() {
    for (int i = 0; i < 240 && !g_stop; i++) {
        if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(tray, &pid);
            // another explorer.exe process may be the one hosting the taskbar
            return pid == GetCurrentProcessId() ? tray : nullptr;
        }
        WaitForSingleObject(g_stopEvent, 500);
    }
    return nullptr;
}

static void RunPlayer(HWND tray) {
    g_tray = tray;
    HWND hwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE, L"WhTaskbarMiniPlayerWnd", L"",
                                WS_CHILD | WS_VISIBLE, 0, 0, 10, 10, tray, nullptr, g_instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
        return;
    }
    g_hwnd = hwnd;
    LoadSettings();  // picks up changes made while the window was being created
    Reposition(true);
    ApplyVisibility();
    SetTimer(hwnd, TIMER_LAYOUT, 1000, nullptr);
    SyncAutoHideTimer();
    StartMedia();

    if (g_stop) PostMessageW(hwnd, WM_CLOSE, 0, 0);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    DestroyPopup();
    if (IsWindow(hwnd)) DestroyWindow(hwnd);
    g_hwnd = nullptr;
    StopMedia();
    StopAudio();
}

static DWORD WINAPI ThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    G::GdiplusStartupInput gsi;
    ULONG_PTR gdiToken = 0;
    if (G::GdiplusStartup(&gdiToken, &gsi, nullptr) == G::Ok) {
        if (HWND tray = WaitForTaskbar(); tray && !g_stop) {
            const bool wnd = RegisterWindowClass(L"WhTaskbarMiniPlayerWnd", WndProc);
            const bool popup = RegisterWindowClass(L"WhTaskbarMiniPlayerPopup", PopupProc);
            const bool vol = RegisterWindowClass(L"WhTaskbarMiniPlayerVol", VolProc);
            if (wnd && popup && vol) RunPlayer(tray);
            if (vol) UnregisterClassW(L"WhTaskbarMiniPlayerVol", g_instance);
            if (popup) UnregisterClassW(L"WhTaskbarMiniPlayerPopup", g_instance);
            if (wnd) UnregisterClassW(L"WhTaskbarMiniPlayerWnd", g_instance);
        }
        // every GDI+ object has to be gone before the shutdown
        g_cover.reset();
        g_bg.reset();
        g_popupBg.reset();
        ResetBgFade();
        g_items.clear();
        G::GdiplusShutdown(gdiToken);
    }

    winrt::uninit_apartment();
    return 0;
}

// ================================================================ windhawk entry points

static void CloseEvents() {
    for (HANDLE* h : {&g_stopEvent, &g_mediaEvent, &g_audioWake}) {
        if (*h) CloseHandle(*h);
        *h = nullptr;
    }
}

BOOL Wh_ModInit() {
    LoadSettings();

    WCHAR buf[512] = {};
    size_t n = Wh_GetStringValue(L"pinnedApp", buf, ARRAYSIZE(buf));
    g_pinnedAppId = n ? std::wstring(buf) : std::wstring();

    // window classes belong to the mod, not to explorer.exe
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WndProc), &self);
    g_instance = self;

    g_stop = false;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_mediaEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_instance && g_stopEvent && g_mediaEvent && g_audioWake)
        g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) CloseEvents();
    return g_thread != nullptr;
}

void Wh_ModSettingsChanged() {
    // the UI thread reloads the settings itself (see WM_APP_SETTINGS)
    if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SETTINGS, 0, 0);
}

void Wh_ModUninit() {
    g_stop = true;
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (HWND h = g_hwnd) PostMessageW(h, WM_CLOSE, 0, 0);
    if (g_threadId) PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);  // never unload code that is still running
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    CloseEvents();
}

