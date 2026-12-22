// ==WindhawkMod==
// @id              taskbar-mini-player-win10
// @name            Taskbar Mini Player
// @description     A simple mini-player for the Windows 10 taskbar with an extended menu (for Windows 10 only)
// @version         1.0.0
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

Enjoy!
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- xOffset: 155
  $name: "[Player] X position (px)"
  $description: Offset from the left edge of the taskbar (or from the right edge if anchored right)
- anchorRight: true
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
  $name: "[Color] Colorize elements with album art accent"
  $description: When disabled, elements match the Windows 10 taskbar theme (white on dark, dark on light; inactive buttons are gray)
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
*/
// ==/WindhawkModSettings==

#define NOMINMAX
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

constexpr UINT WM_APP_REFRESH  = WM_APP + 1;
constexpr UINT WM_APP_SESSION  = WM_APP + 2;
constexpr UINT WM_APP_SETTINGS = WM_APP + 3;
constexpr UINT_PTR TIMER_LAYOUT = 1;
constexpr UINT_PTR TIMER_ANIM = 2;
constexpr UINT_PTR TIMER_POPUP = 1;
constexpr UINT_PTR TIMER_MEDIA = 3;
constexpr UINT_PTR TIMER_AUTOHIDE = 4;
constexpr int EQ_MAX = 32;
constexpr int AREA_COVER = 3;
constexpr int AREA_TEXT = 4;

struct Settings {
    // player window
    int xOffset = 300, yOffset = 0, width = 320, playerHeight = 0;
    int padding = 4, elemGap = 8;
    bool anchorRight = false, hideWhenIdle = false;
    int colorMode = -1;            // -1 = from cover, -2 = custom, >=0 = preset index
    DWORD customColor = 0xFFFFFF;  // 0xRRGGBB
    int miniBright = 100;
    // cover
    bool showCover = true;
    int coverX = 0, coverY = 0, coverW = 0, coverH = 0, coverRadius = 4, coverOpacity = 100;
    int coverHover = 0;            // 0 none, 1 dim, 2 dim + menu glyph
    int openPopupOn = 0;           // 0 cover, 1 text, 2 both
    // text
    int fontSize = 12, artistSize = 0, textX = 0, textY = 0, textW = 0, textExtend = 6;
    int textAlign = 0, lineSpacing = 145, artistOpacity = 69;
    bool showArtist = true;
    std::wstring titleFont = L"Segoe UI Semibold", artistFont = L"Segoe UI";
    // equalizer
    bool showEq = true, eqGradient = false;
    int eqStyle = 0, eqBars = 7, eqX = 0, eqY = 0, eqW = 0, eqH = 0, eqOpacity = 100;
    float eqAttack = 0.6f, eqDecay = 0.16f;
    // buttons
    bool showButtons = true, showPrev = true, showPlay = true, showNext = true;
    int buttonSize = 28, buttonW = 0, buttonH = 0, buttonGap = 0, buttonX = 0, buttonY = 0;
    int iconScale = 100, iconSet = 0, btnStyle = 0;
    // background
    bool blurBg = true;
    int bgMode = 0;                // 0 cover, 1 equalizer, 2 both, 3 tint
    int bgOpacity = 70, blurStrength = 30, bgFade = 42, bgX = 0, bgY = 0, bgW = 0, bgH = 0;
    int bgEqStyle = 0, bgEqBlur = 40, bgEqOpacity = 55, bgEqX = 0, bgEqW = 0, bgEqH = 100;
    // expanded menu
    bool popupAcrylic = true;
    int popupAutoHide = 0;
    bool popupTextJump = true;
    int popupWidth = 344, popupHeight = 0, popupCover = 64, popupRow = 32;
    int popupTitleSize = 15, popupArtistSize = 12, popupAppSize = 11, popupTimeSize = 11, popupListSize = 12,
        popupVolSize = 12;
    int popupIconScale = 100, popupControlsX = 0, popupSliderH = 4;
    bool showShuffle = true, showRepeat = true, showVolBtn = true, popupTextTheme = false;
    int popupBright = 100;
} g_set;

// element ids: 0 cover, 1 text, 2 equalizer, 3 buttons (always a full permutation)
static int g_order[4] = {0, 1, 2, 3};

static std::atomic<HWND> g_hwnd{nullptr};
static HWND g_tray = nullptr;
static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;
static std::atomic<bool> g_stop{false};
static double g_scale = 1.0;

// media state (UI thread only)
[[clang::no_destroy]] static WMC::GlobalSystemMediaTransportControlsSessionManager g_mgr{nullptr};
[[clang::no_destroy]] static WMC::GlobalSystemMediaTransportControlsSession g_session{nullptr};
static winrt::event_token g_tokMgr{}, g_tokSessions{}, g_tokProps{}, g_tokPlay{};
static std::wstring g_title, g_artist, g_trackKey;
static std::wstring g_pinnedAppId;  // empty = auto
static std::wstring g_curAppId;     // app id of the session being controlled
static bool g_has = false;
static bool g_playing = false;
static std::unique_ptr<G::Bitmap> g_cover;

// accent color from cover
static bool g_hasAccent = false;
static BYTE g_accR = 255, g_accG = 255, g_accB = 255;

// blurred background cache
static std::unique_ptr<G::Bitmap> g_bg;
static int g_bgW = 0, g_bgH = 0;
static bool g_bgDirty = true;

// ui state
static int g_hover = -1;
static int g_pressed = -1;
static bool g_tracking = false;

// equalizer
static std::atomic<float> g_eqLevel[EQ_MAX];
static std::atomic<int> g_nb{7};
static std::atomic<bool> g_audioOk{false};
static std::atomic<bool> g_audioStop{false};
static HANDLE g_audioThread = nullptr;
static float g_bars[EQ_MAX] = {};
static float g_caps[EQ_MAX] = {};
static bool g_eqWasVisible = false;

// popup
struct PopupItem {
    std::wstring appId, appName, title, artist;
    bool playing = false;
    std::unique_ptr<G::Bitmap> thumb;
};
static std::vector<PopupItem> g_items;  // [0] = auto
static HWND g_popup = nullptr;
static int g_popupHover = -1;
static bool g_popupTracking = false;
static DWORD g_popupClosedTick = 0;

// ================================================================ settings

struct ColorPreset {
    const wchar_t* id;
    BYTE r, g, b;
};
static const ColorPreset kPresets[] = {
    {L"white", 255, 255, 255}, {L"green", 90, 230, 130},  {L"red", 255, 95, 95},
    {L"gray", 195, 195, 203},  {L"blue", 100, 165, 255},  {L"cyan", 90, 225, 235},
    {L"purple", 185, 130, 255}, {L"pink", 255, 125, 195}, {L"orange", 255, 165, 70},
    {L"yellow", 255, 222, 90},
    {L"teal", 60, 210, 190},    {L"lime", 170, 235, 80},    {L"mint", 150, 255, 200},
    {L"sky", 135, 206, 250},    {L"lavender", 200, 180, 255}, {L"coral", 255, 127, 110},
    {L"crimson", 225, 55, 90},  {L"magenta", 255, 70, 225}, {L"peach", 255, 190, 150},
    {L"amber", 255, 191, 0},    {L"indigo", 115, 105, 255},
};

static bool IsRuUI() {
    LANGID lang = GetUserDefaultUILanguage();
    return PRIMARYLANGID(lang) == LANG_RUSSIAN;

}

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

static bool IsLetterSimple(wchar_t c) {
    return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= 0x0400 && c <= 0x04FF);
}

// ---- per-text color / brightness (mini player + expanded menu)
enum TxtId {
    TX_MINI_TITLE, TX_MINI_ARTIST, TX_P_TITLE, TX_P_ARTIST, TX_P_APP,
    TX_P_TIMEL, TX_P_TIMER, TX_P_LIST, TX_P_LISTREST, TX_P_VOL, TX_COUNT
};
struct TxtCfg {
    bool custom = false;
    BYTE r = 255, g = 255, b = 255;
    int bright = 100;
};
static TxtCfg g_txt[TX_COUNT];

static BYTE ApplyBright(int c, int pct) {
    if (pct <= 100) c = c * max(0, pct) / 100;
    else c = c + (255 - c) * (min(pct, 200) - 100) / 100;
    return (BYTE)(c < 0 ? 0 : (c > 255 ? 255 : c));
}

static G::Color TxtColor(int id, BYTE r, BYTE g, BYTE b, BYTE a, int groupBright) {
    const TxtCfg& t = g_txt[id];
    if (t.custom) {
        r = t.r;
        g = t.g;
        b = t.b;
    }
    int pct = t.bright * groupBright / 100;
    return G::Color(a, ApplyBright(r, pct), ApplyBright(g, pct), ApplyBright(b, pct));
}

static bool ParseHexColor(const std::wstring& in, BYTE& r, BYTE& g, BYTE& b) {
    std::wstring s;
    for (wchar_t c : in)
        if (c != L'#' && c != L' ') s += c;
    if (s.size() == 3) {
        std::wstring d;
        for (wchar_t c : s) {
            d += c;
            d += c;
        }
        s = d;
    }
    if (s.size() != 6) return false;
    for (wchar_t c : s)
        if (!iswxdigit(c)) return false;
    DWORD v = wcstoul(s.c_str(), nullptr, 16);
    r = (BYTE)((v >> 16) & 0xFF);
    g = (BYTE)((v >> 8) & 0xFF);
    b = (BYTE)(v & 0xFF);
    return true;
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
    S.padding = 0;
    S.elemGap = GI(L"elementGap", 0, 80);
    S.hideWhenIdle = GB(L"hideWhenIdle");
    S.miniBright = 100;

    // cover
    S.showCover = true;
    S.coverX = 0;
    S.coverY = 0;
    S.coverW = GI(L"coverSize", 0, 400);
    S.coverH = S.coverW;
    S.coverRadius = GI(L"coverRadius", 0, 200);
    S.coverOpacity = 100;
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
    S.textAlign = GOpt(L"textAlign", {L"left", L"center", L"right"});
    S.lineSpacing = GI(L"lineSpacing", 80, 300);
    S.textX = Wh_GetIntSetting(L"textX");
    S.textY = Wh_GetIntSetting(L"textY");
    S.textW = GI(L"textWidth", 0, 2000);
    S.textExtend = GI(L"textExtend", -60, 200);
    S.artistOpacity = GI(L"artistOpacity", 0, 100);

    // equalizer
    S.showEq = GB(L"showEqualizer");
    S.eqGradient = GB(L"eqGradient");
    S.eqBars = GI(L"eqBars", 3, EQ_MAX);
    g_nb.store(S.eqBars);
    S.eqX = Wh_GetIntSetting(L"eqX");
    S.eqY = Wh_GetIntSetting(L"eqY");
    S.eqW = GI(L"eqWidth", 0, 1000);
    S.eqH = GI(L"eqHeight", 0, 400);
    S.eqOpacity = GI(L"eqOpacity", 0, 100);
        {
        static const wchar_t* kStyles[] = {
            L"bars", L"thin", L"mirror", L"dots", L"wave", L"blocks", L"circles", L"lollipop", L"rainbow",
            L"mountain", L"outline", L"pill", L"squares", L"neon", L"mirrordots", L"dashes", L"line", L"ribbon",
            L"capsule", L"neonclean", L"capsulemirror", L"waveform", L"bubbles", L"triangles", L"steps", L"glass",
            L"twotone", L"hairline", L"sqcap_thin", L"sqcap_med", L"sqcap_sym_thin", L"sqcap_sym_med",
            L"sqcap_norm", L"sqcap_sym_norm"};
        std::wstring es = GetStr(L"eqStyle");
        S.eqStyle = 0;
        for (int i = 0; i < (int)ARRAYSIZE(kStyles); i++)
            if (es == kStyles[i]) S.eqStyle = i;
    }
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
    S.showButtons = true;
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
    {
        int bm = GOpt(L"bgMode", {L"none", L"cover", L"tint"});
        S.blurBg = (bm != 0);
        S.bgMode = (bm == 2) ? 3 : 0;  // 0 = cover, 3 = tint
    }
    S.bgOpacity = GI(L"bgOpacity", 0, 100);
    S.blurStrength = GI(L"blurStrength", 0, 100);
    S.bgFade = GI(L"bgFade", 0, 400);
    S.bgX = 0;
    S.bgY = 0;
    S.bgW = 0;
    S.bgH = 0;


    // colors
    S.popupTextTheme = GB(L"popupTextTheme");
    S.colorMode = S.popupTextTheme ? -1 : -3;
    S.customColor = 0xFFFFFF;


    // expanded menu
    S.popupAcrylic = true;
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
    S.showShuffle = true;
    S.showRepeat = true;
    S.showVolBtn = true;
    S.popupTextTheme = GB(L"popupTextTheme");
    S.popupTextTheme = GB(L"popupTextTheme");
    S.popupBright = 100;

    for (int i = 0; i < TX_COUNT; i++) {
        g_txt[i].custom = false;
        g_txt[i].bright = 100;
    }


    for (int i = 0; i < TX_COUNT; i++) {
        g_txt[i].custom = false;
        g_txt[i].bright = 100;
    }

    ParseOrder(GetStr(L"layoutOrder"));

}

// ================================================================ layout

struct Layout {
    G::RectF cover;
    G::RectF text;
    G::RectF eq;
    G::RectF btn[3];
    bool btnOn[3] = {false, false, false};
    bool hasCover = false;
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
        case 1: return nb * 2 * s + (nb - 1) * 3 * s;
        case 3: return nb * 4 * s + (nb - 1) * 2 * s;
        case 4:
        case 9:
        case 16:
        case 17:
        case 24: return min(max(38.0f, nb * 4.5f), 90.0f) * s0;
        case 5: return nb * 5 * s + (nb - 1) * 2 * s;
        case 6: return nb * 6 * s - 2.6f * s;
        case 7: return nb * 6 * s - 2.0f * s;
        case 10: return nb * 3.6f * s + (nb - 1) * 2.4f * s;
        case 11: return nb * 4 * s + (nb - 1) * 2 * s;
        case 12: return nb * 6 * s - 1.6f * s;
        case 13:
        case 19: return nb * 2.4f * s + (nb - 1) * 3 * s;
        case 14: return nb * 6 * s - 2.6f * s;
        case 15: return nb * 5 * s + (nb - 1) * 2 * s;
        case 18:
        case 20: return nb * 4 * s + (nb - 1) * 2.5f * s;
        case 21: return nb * 2.0f * s + (nb - 1) * 1.4f * s;
        case 22: return nb * 7 * s - 0.6f * s;
        case 23: return nb * 5 * s + (nb - 1) * 1 * s;
        case 25:
        case 26: return nb * 4 * s + (nb - 1) * 2 * s;
        case 27: return nb * 1.2f * s + (nb - 1) * 3 * s;
        case 28:
        case 30: return nb * 2.0f * s + (nb - 1) * 3.0f * s;
        case 32:
        case 33: return nb * 2.8f * s + (nb - 1) * 2.7f * s;
        case 29:
        case 31: return nb * 3.6f * s + (nb - 1) * 2.4f * s;
        default: return nb * 3 * s + (nb - 1) * 2 * s;
    }
}
// Elements are laid out left to right in g_order. Sizes (width / height overrides) take part in the flow;
// X / Y offsets only move the element afterwards. The text takes whatever width is left.
static Layout ComputeLayout(float w, float h) {
    Layout L;
    const float s = (float)g_scale;
    const float pad = g_set.padding * s, gap = g_set.elemGap * s;

    const float cs = max(4.0f, h - 2 * pad);
    const float cW = g_set.coverW > 0 ? g_set.coverW * s : cs;
    const float cH = g_set.coverH > 0 ? g_set.coverH * s : cs;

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
    const float eqH = g_set.eqH > 0 ? g_set.eqH * s : (h - 2 * pad) * 0.62f;

    const bool enabled[4] = {g_set.showCover, true, g_set.showEq, g_set.showButtons && nBtn > 0};

    float fixedW = 0;
    int count = 0;
    for (int k = 0; k < 4; k++) {
        int id = g_order[k];
        if (id < 0 || id > 3 || !enabled[id]) continue;
        count++;
        if (id == 0) fixedW += cW;
        else if (id == 2) fixedW += eqW;
        else if (id == 3) fixedW += btnsW;
    }
    float textW = g_set.textW > 0 ? g_set.textW * s : max(0.f, w - 2 * pad - fixedW - (count - 1) * gap);

    float x = pad;
    for (int k = 0; k < 4; k++) {
        int id = g_order[k];
        if (id < 0 || id > 3 || !enabled[id]) continue;
        if (id == 0) {
            L.cover = G::RectF(x + g_set.coverX * s, (h - cH) / 2 + g_set.coverY * s, cW, cH);
            L.hasCover = true;
            x += cW;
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
    if (L.hasCover && g_set.openPopupOn != 1 && L.cover.Contains(fx, fy)) return AREA_COVER;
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

static void PaintLayered(HWND hwnd, int w, int h, POINT* dst, DrawFn fn) {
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
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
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

// ================================================================ cover / accent / blurred background

static void ComputeAccent() {
    g_hasAccent = false;
    if (!g_cover) return;
    int w = (int)g_cover->GetWidth(), h = (int)g_cover->GetHeight();
    G::BitmapData d{};
    G::Rect r(0, 0, w, h);
    if (g_cover->LockBits(&r, G::ImageLockModeRead, PixelFormat32bppPARGB, &d) != G::Ok) return;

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
    g_cover->UnlockBits(&d);
    if (sw <= 0) return;

    double r2 = sr / sw, g2 = sg / sw, b2 = sb / sw;
    double mx = max(r2, max(g2, b2));
    if (mx > 0) {
        double k = 255.0 / mx;  // brighten
        r2 *= k;
        g2 *= k;
        b2 *= k;
    }
    g_accR = (BYTE)(r2 * 0.85 + 255 * 0.15);
    g_accG = (BYTE)(g2 * 0.85 + 255 * 0.15);
    g_accB = (BYTE)(b2 * 0.85 + 255 * 0.15);
    g_hasAccent = true;
}

static void ClearCover() {
    g_cover.reset();
    g_bgDirty = true;
    g_hasAccent = false;
}

static std::unique_ptr<G::Bitmap> DecodeThumb(WSS::IRandomAccessStreamReference const& ref, int T) {
    if (!ref) return nullptr;
    std::unique_ptr<G::Bitmap> out;
    try {
        auto openOp = ref.OpenReadAsync();
        if (openOp.wait_for(std::chrono::milliseconds(800)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            openOp.Cancel();
            return nullptr;
        }
        auto stream = openOp.GetResults();
        uint64_t size = stream.Size();
        if (size == 0 || size > (32u << 20)) return nullptr;

        WSS::DataReader reader(stream);
        auto loadOp = reader.LoadAsync((uint32_t)size);
        if (loadOp.wait_for(std::chrono::milliseconds(800)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            loadOp.Cancel();
            return nullptr;
        }
        loadOp.GetResults();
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

static void LoadCover(WSS::IRandomAccessStreamReference const& ref) {
    auto b = DecodeThumb(ref, 128);
    if (b) {
        g_cover = std::move(b);
        g_bgDirty = true;
        ComputeAccent();
    }
}

static void GetThemeColor(BYTE& r, BYTE& g, BYTE& b);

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

// ================================================================ theme color

static bool IsSystemLightTheme();
static void HsvToRgb(float h, float sat, float v, BYTE& r, BYTE& g, BYTE& b);
static void RgbToHsv(BYTE r, BYTE g, BYTE b, float& h, float& sat, float& v);

static void GetThemeColor(BYTE& r, BYTE& g, BYTE& b) {
    bool light = IsSystemLightTheme();
    if (g_set.colorMode == -1 && g_hasAccent) {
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

static void DrawEq(G::Graphics& g, const G::RectF& eq, BYTE cr, BYTE cg, BYTE cb, int styleSel = -1) {
    const int nb = g_set.eqBars;
    const int style_ = styleSel >= 0 ? styleSel : g_set.eqStyle;
    float s = (float)g_scale * EqScaleK();
    float baseY = eq.Y + eq.Height;
    G::Color topC(255, cr, cg, cb), botC(150, cr, cg, cb);

    switch (style_) {
        case 0:  // classic
        case 1:  // thin
        case 5:  // blocks
        case 8:    // rainbow
        case 11: {  // pill
            int st = style_;
            float bw = (st == 1 ? 2.0f : st == 5 ? 5.0f : st == 11 ? 4.0f : 3.0f) * s;
            float gap = (st == 1 ? 3.0f : 2.0f) * s;
            for (int i = 0; i < nb; i++) {
                BYTE pr = cr, pg = cg, pb = cb;
                if (st == 8) {
                    if (g_set.colorMode == -1 && g_hasAccent) {  // follow the cover tone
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
                float rad = st == 5 ? min(1.5f * s, bh / 2) : min(bw, bh) / 2;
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
        case 2: {  // mirrored from the center line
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
        case 3: {  // LED segments
            const int segs = 8;
            float bw = 4 * s, gap = 2 * s, sg = 1.4f * s;
            float segH = (eq.Height - (segs - 1) * sg) / segs;
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                int lit = g_bars[i] > 0.03f ? (int)ceilf(g_bars[i] * segs) : 0;
                int capSeg = g_caps[i] > 0.05f ? (int)ceilf(g_caps[i] * segs) - 1 : -1;
                for (int k = 0; k < segs; k++) {
                    float y = baseY - (k + 1) * segH - k * sg;
                    G::Color c;
                    if (k < lit) {
                        float tt = k / (float)(segs - 1);
                        c = G::Color((BYTE)(140 + 115 * tt), cr, cg, cb);
                    } else if (k == capSeg) {
                        c = Lighten(cr, cg, cb, 225);
                    } else {
                        c = G::Color(30, cr, cg, cb);
                    }
                    G::SolidBrush sb(c);
                    G::GraphicsPath sp;
                    AddRoundRect(sp, G::RectF(x, y, bw, segH), min(1.0f * s, segH / 2));
                    g.FillPath(&sb, &sp);
                }
            }
            break;
        }
        case 4:  // smooth wave
        case 9: {  // angular mountains
            bool smooth = style_ == 4;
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
        case 6: {  // round LED dots
            const int rows = 5;
            float pitchX = 6 * s, cell = 3.4f * s;
            float rowPitch = eq.Height / rows;
            float dd = max(1.6f * s, min(cell, rowPitch - 1.0f * s));
            for (int i = 0; i < nb; i++) {
                float cx = eq.X + i * pitchX + cell / 2;
                int lit = g_bars[i] > 0.03f ? (int)ceilf(g_bars[i] * rows) : 0;
                int capRow = g_caps[i] > 0.05f ? (int)ceilf(g_caps[i] * rows) - 1 : -1;
                for (int k = 0; k < rows; k++) {
                    float cy = baseY - (k + 0.5f) * rowPitch;
                    G::Color c;
                    if (k < lit) {
                        float tt = k / (float)(rows - 1);
                        c = G::Color((BYTE)(150 + 105 * tt), cr, cg, cb);
                    } else if (k == capRow) {
                        c = Lighten(cr, cg, cb, 225);
                    } else {
                        c = G::Color(30, cr, cg, cb);
                    }
                    G::SolidBrush sb(c);
                    g.FillEllipse(&sb, cx - dd / 2, cy - dd / 2, dd, dd);
                }
            }
            break;
        }
        case 7: {  // lollipops
            float pitchX = 6 * s;
            G::Pen stem(G::Color(190, cr, cg, cb), 1.4f * s);
            G::SolidBrush head(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) {
                float cx = eq.X + i * pitchX + 2 * s;
                float topY = baseY - max(3 * s, g_bars[i] * eq.Height);
                g.DrawLine(&stem, cx, baseY, cx, topY);
                g.FillEllipse(&head, cx - 2 * s, topY - 2 * s, 4 * s, 4 * s);
            }
            break;
        }
        case 10: {  // outlined bars
            float bw = 3.6f * s, gap = 2.4f * s;
            G::Pen pen(G::Color(255, cr, cg, cb), 1.2f * s);
            G::SolidBrush fillB(G::Color(55, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(3 * s, g_bars[i] * eq.Height);
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x + 0.6f * s, baseY - bh, bw - 1.2f * s, bh - 0.6f * s),
                             min(bw - 1.2f * s, bh) / 2);
                g.FillPath(&fillB, &bp);
                g.DrawPath(&pen, &bp);
            }
            break;
        }

        case 12: {  // square pixels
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
        case 13: {  // neon glow
            float bw = 2.4f * s, gap = 3.0f * s;
            G::SolidBrush glow(G::Color(60, cr, cg, cb));
            G::SolidBrush core(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2 * s, g_bars[i] * eq.Height);
                G::GraphicsPath gp, cp;
                AddRoundRect(gp, G::RectF(x - 1.2f * s, baseY - bh - 1.2f * s, bw + 2.4f * s, bh + 1.2f * s), 1.8f * s);
                g.FillPath(&glow, &gp);
                AddRoundRect(cp, G::RectF(x, baseY - bh, bw, bh), min(bw, bh) / 2);
                g.FillPath(&core, &cp);
            }
            break;
        }
        case 14: {  // mirrored dots from the center line
            const int rows = 3;  // dots above and below the center
            float pitchX = 6 * s;
            float cy = eq.Y + eq.Height / 2;
            float stepY = eq.Height / (2 * rows + 1);
            float dd = max(1.6f * s, min(3.4f * s, stepY - 0.8f * s));
            for (int i = 0; i < nb; i++) {
                float cx = eq.X + i * pitchX + dd / 2;
                for (int k = 0; k <= rows; k++) {
                    bool lit = (k == 0) || g_bars[i] > k / (float)(rows + 1);
                    G::SolidBrush sb(lit ? G::Color((BYTE)(235 - k * 30), cr, cg, cb) : G::Color(28, cr, cg, cb));
                    g.FillEllipse(&sb, cx - dd / 2, cy - dd / 2 - k * stepY, dd, dd);
                    if (k > 0) g.FillEllipse(&sb, cx - dd / 2, cy - dd / 2 + k * stepY, dd, dd);
                }
            }
            break;
        }
        case 15: {  // floating dashes
            float bw = 5 * s, gap = 2 * s;
            G::SolidBrush dash(Lighten(cr, cg, cb, 255));
            G::SolidBrush stem(G::Color(34, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float y = baseY - max(2 * s, g_bars[i] * eq.Height);
                g.FillRectangle(&stem, x + bw / 2 - 0.5f * s, y, 1.0f * s, baseY - y);
                G::GraphicsPath dp;
                AddRoundRect(dp, G::RectF(x, y - 1.0f * s, bw, 2.0f * s), 1.0f * s);
                g.FillPath(&dash, &dp);
            }
            break;
        }
        case 16: {  // thin line with points
            G::PointF pts[EQ_MAX];
            for (int i = 0; i < nb; i++) {
                float lvl = max(0.06f, g_bars[i]);
                pts[i] = G::PointF(eq.X + eq.Width * i / (float)(nb - 1), baseY - lvl * eq.Height);
            }
            G::GraphicsState st = g.Save();
            g.SetClip(G::RectF(eq.X - 3 * s, eq.Y - 3 * s, eq.Width + 6 * s, eq.Height + 3 * s + 1));
            G::GraphicsPath line;
            line.AddCurve(pts, nb, 0.5f);
            G::Pen pen(G::Color(255, cr, cg, cb), 1.8f * s);
            pen.SetLineJoin(G::LineJoinRound);
            g.DrawPath(&pen, &line);
            G::SolidBrush dot(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) g.FillEllipse(&dot, pts[i].X - 1.8f * s, pts[i].Y - 1.8f * s, 3.6f * s, 3.6f * s);
            g.Restore(st);
            break;
        }
        case 17: {  // symmetric ribbon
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

        case 18: {  // plain flat capsules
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
        case 19: {  // neon core without the glow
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
        case 20: {  // plain flat capsules, mirrored from the center line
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

        case 21: {  // sound track: thin mirrored lines with round caps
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
        case 22: {  // bubbles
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
        case 23: {  // triangles
            float bw = 5 * s, gap = 1 * s;
            G::SolidBrush tb(G::Color(225, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2 * s, g_bars[i] * eq.Height);
                G::PointF p[3] = {{x, baseY}, {x + bw, baseY}, {x + bw / 2, baseY - bh}};
                g.FillPolygon(&tb, p, 3);
            }
            break;
        }
        case 24: {  // stepped area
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
        case 25: {  // glass: translucent body + bright top edge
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
        case 26: {  // two-tone: dim lower half, bright upper half
            float bw = 4 * s, gap = 2 * s;
            G::SolidBrush lowB(G::Color(110, cr, cg, cb));
            G::SolidBrush hiB(G::Color(255, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(3 * s, g_bars[i] * eq.Height);
                G::GraphicsPath bp;
                AddRoundRect(bp, G::RectF(x, baseY - bh, bw, bh), min(bw, bh) / 2);
                g.FillPath(&lowB, &bp);
                G::GraphicsState st = g.Save();
                g.SetClip(&bp);
                g.FillRectangle(&hiB, G::RectF(x, baseY - bh, bw, bh * 0.5f));
                g.Restore(st);
            }
            break;
        }
        case 27: {
            float bw = 1.2f * s, gap = 3 * s;
            G::Pen pen(G::Color(210, cr, cg, cb), bw);
            G::SolidBrush dotB(Lighten(cr, cg, cb, 255));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap) + bw / 2;
                float y = baseY - max(2 * s, g_bars[i] * eq.Height);
                g.DrawLine(&pen, x, baseY, x, y);
                g.FillEllipse(&dotB, x - 1.6f * s, y - 1.6f * s, 3.2f * s, 3.2f * s);
            }
            break;
        }
        case 28:
        case 29:
        case 32: {  // sharp Win10 bars (thin / normal / medium)
            float bw = (style_ == 28 ? 2.0f : (style_ == 32 ? 2.8f : 3.6f)) * s;
            float gap = (style_ == 28 ? 3.0f : (style_ == 32 ? 2.7f : 2.4f)) * s;
            G::SolidBrush cb2(G::Color(245, cr, cg, cb));
            for (int i = 0; i < nb; i++) {
                float x = eq.X + i * (bw + gap);
                float bh = max(2.0f * s, g_bars[i] * eq.Height);
                g.FillRectangle(&cb2, x, baseY - bh, bw, bh);
            }
            break;
        }
        case 30:
        case 31:
        case 33: {  // sharp Win10 symmetric bars (thin / normal / medium)
            float bw = (style_ == 30 ? 2.0f : (style_ == 33 ? 2.8f : 3.6f)) * s;
            float gap = (style_ == 30 ? 3.0f : (style_ == 33 ? 2.7f : 2.4f)) * s;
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

static void DrawButtons(G::Graphics& g, const Layout& L, BYTE cr, BYTE cg, BYTE cb) {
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
        if (glyph) DrawGlyphIcon(g, i, full, icon);
        else DrawButtonIcon(g, i, full, icon);
    }
}

// The equalizer is drawn at its natural width; when it is stretched or made translucent it goes through a
// temporary bitmap.
static void DrawEqLayer(G::Graphics& g, const Layout& L, BYTE cr, BYTE cg, BYTE cb) {
    const float s = (float)g_scale;
    const G::RectF& eq = L.eq;
    const float kx = L.eqNatW > 1 ? eq.Width / L.eqNatW : 1.0f;
    const int op = g_set.eqOpacity;
    if (!g_set.eqGradient && op >= 100 && fabsf(kx - 1.0f) < 0.01f) {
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
    if (g_set.eqGradient) {
        G::BitmapData bd{};
        G::Rect br(0, 0, bw, bh);
        if (tmp.LockBits(&br, G::ImageLockModeRead | G::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == G::Ok) {
            float y0 = m, y1 = m + eq.Height;
            float span = max(1.0f, y1 - y0);
            for (int y = 0; y < bh; y++) {
                float t = (y - y0) / span;
                t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
                float f = 1.0f - 0.55f * t;  // top 100% -> bottom 45%
                BYTE* row = (BYTE*)bd.Scan0 + (size_t)y * bd.Stride;
                for (int x = 0; x < bw; x++) {
                    BYTE* px = row + x * 4;
                    px[0] = (BYTE)(px[0] * f);
                    px[1] = (BYTE)(px[1] * f);
                    px[2] = (BYTE)(px[2] * f);
                    px[3] = (BYTE)(px[3] * f);
                }
            }
            tmp.UnlockBits(&bd);
        }
    }
    G::ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, op / 100.0f, 0}, {0, 0, 0, 0, 1}}};
    G::ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    G::RectF dest(eq.X - m * kx, eq.Y - m, bw * kx, (G::REAL)bh);
    g.DrawImage(&tmp, dest, 0, 0, (G::REAL)bw, (G::REAL)bh, G::UnitPixel, &ia);
}

// A blurred, stretchable equalizer behind everything: the bars are drawn into a tiny bitmap and scaled up.
static void DrawEqBackground(G::Graphics& g, const G::RectF& area, BYTE cr, BYTE cg, BYTE cb) {
    const float s = (float)g_scale;
    const int style = g_set.bgEqStyle;
    const float natW = max(4.0f, EqWidthFor(style, s));
    const float rw = g_set.bgEqW > 0 ? g_set.bgEqW * s : area.Width;
    const float rh = max(4.0f, area.Height * g_set.bgEqH / 100.0f);
    const float rx = area.X + g_set.bgEqX * s;
    const float ry = area.Y + (area.Height - rh) / 2;
    const int iw = max(8, (int)rw), ih = max(4, (int)rh);
    const float div = 1.5f + g_set.bgEqBlur * 0.22f;
    const int sw = max(6, (int)(iw / div)), sh = max(3, (int)(ih / div));

    G::Bitmap smallBmp(sw, sh, PixelFormat32bppPARGB);
    {
        G::Graphics gs(&smallBmp);
        gs.SetSmoothingMode(G::SmoothingModeAntiAlias);
        gs.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        gs.Clear(G::Color(0, 0, 0, 0));
        gs.ScaleTransform(sw / natW, sh / rh);
        DrawEq(gs, G::RectF(0, 0, natW, rh), cr, cg, cb, style);
    }
    G::Bitmap big(iw, ih, PixelFormat32bppPARGB);
    {
        G::Graphics gb(&big);
        gb.SetInterpolationMode(G::InterpolationModeHighQualityBilinear);
        gb.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        gb.Clear(G::Color(0, 0, 0, 0));
        G::ImageAttributes ia;
        ia.SetWrapMode(G::WrapModeTileFlipXY);
        gb.DrawImage(&smallBmp, G::Rect(0, 0, iw, ih), 0, 0, sw, sh, G::UnitPixel, &ia);
    }
    FadeBitmap(big, iw, ih, g_set.bgEqOpacity / 100.0f, min(g_set.bgFade * s, iw * 0.5f));
    g.DrawImage(&big, rx, ry, (G::REAL)iw, (G::REAL)ih);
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

    // --- background layers (own position / stretch)
    if (g_set.blurBg) {
        const float bwid = g_set.bgW > 0 ? g_set.bgW * s : (float)w;
        const float bhei = g_set.bgH > 0 ? g_set.bgH * s : (float)h;
        const G::RectF area(g_set.bgX * s, g_set.bgY * s, bwid, bhei);
        const int m = g_set.bgMode;
        if (m == 0 || m == 2 || m == 3) {
            const bool solid = m == 3;
            if (solid || g_cover) {
                const int iw = (int)ceilf(bwid), ih = (int)ceilf(bhei);
                if (g_bgDirty || g_bgW != iw || g_bgH != ih) BuildBackground(iw, ih, solid);
                if (g_bg) g.DrawImage(g_bg.get(), area);
            }
        }
        if (m == 1 || m == 2) DrawEqBackground(g, area, cr, cg, cb);
    }

    // --- cover
    if (L.hasCover) {
        const float rad = min(g_set.coverRadius * s, min(L.cover.Width, L.cover.Height) / 2);
        G::GraphicsPath path;
        if (rad > 0.5f) AddRoundRect(path, L.cover, rad);
        else path.AddRectangle(L.cover);
        if (g_cover) {
            G::GraphicsState st = g.Save();
            g.SetClip(&path);
            if (g_set.coverOpacity >= 100) {
                g.DrawImage(g_cover.get(), L.cover);
            } else {
                G::ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                      {0, 0, 0, g_set.coverOpacity / 100.0f, 0}, {0, 0, 0, 0, 1}}};
                G::ImageAttributes ia;
                ia.SetColorMatrix(&cm);
                g.DrawImage(g_cover.get(), L.cover, 0, 0, (G::REAL)g_cover->GetWidth(), (G::REAL)g_cover->GetHeight(),
                            G::UnitPixel, &ia);
            }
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
        const std::wstring title = g_has ? (g_title.empty() ? (IsRuUI() ? L"Без названия" : L"Untitled") : g_title) : (IsRuUI() ? L"Ничего не играет" : L"Nothing playing");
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
        G::SolidBrush bt(TxtColor(TX_MINI_TITLE, cr, cg, cb, 255, g_set.miniBright));
        G::SolidBrush ba(TxtColor(TX_MINI_ARTIST, cr, cg, cb, (BYTE)(255 * g_set.artistOpacity / 100), g_set.miniBright));

        g.DrawString(title.c_str(), -1, ft.get(), G::RectF(L.text.X, top, L.text.Width, lineT), &sf, &bt);
        if (hasArtist)
            g.DrawString(g_artist.c_str(), -1, fa2.get(), G::RectF(L.text.X, top + lineT, L.text.Width, lineA), &sf, &ba);
    }

    // --- equalizer
    if (L.hasEq) DrawEqLayer(g, L, cr, cg, cb);

    // --- buttons
    if (L.hasButtons) DrawButtons(g, L, cr, cg, cb);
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

// ================================================================ audio (WASAPI loopback -> 7 bands)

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

static bool g_trayCollapsed = false;  // auto-hide taskbar is currently slid away
static DWORD WINAPI AudioThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    const int N = 2048;
    std::vector<float> ring(N, 0.f), re(N), im(N), win(N);
    int ringPos = 0;
    for (int i = 0; i < N; i++) win[i] = 0.5f * (1.0f - cosf(2.0f * 3.14159265f * i / (N - 1)));
    float refDb = -20.0f;

    while (!g_audioStop) {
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
            g_audioOk = true;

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
            while (!g_audioStop && !bad) {
                if (!g_playing || g_trayCollapsed) {
                    Sleep(100);
                    continue;
                }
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

        g_audioOk = false;
        for (int b = 0; b < EQ_MAX; b++) g_eqLevel[b].store(0);
        if (!g_audioStop) Sleep(1000);
    }

    CoUninitialize();
    return 0;
}

static void StartAudio() {
    if (g_audioThread) return;
    g_audioStop = false;
    g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
}

static void StopAudio() {
    if (!g_audioThread) return;
    g_audioStop = true;
    WaitForSingleObject(g_audioThread, INFINITE);
    CloseHandle(g_audioThread);
    g_audioThread = nullptr;
    g_audioOk = false;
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
        if (g_playing) target = g_audioOk ? g_eqLevel[b].load() : FakeLevel(b, t);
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

static bool EqNeeded() { return g_set.showEq || (g_set.blurBg && (g_set.bgMode == 1 || g_set.bgMode == 2)); }

static void ApplyEqState() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    if (EqNeeded()) {
        StartAudio();
        SetTimer(hwnd, TIMER_ANIM, 33, nullptr);
    } else {
        StopAudio();
        KillTimer(hwnd, TIMER_ANIM);
        for (int b = 0; b < EQ_MAX; b++) g_bars[b] = g_caps[b] = 0;
        g_eqWasVisible = false;
    }
}

static void PaintPopup();
static void UpdateCardTimeline();
static void RefreshPopupData();
static void UpdateRepeatMode();

// ================================================================ media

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
    if (has(L"yandex")) return IsRuUI() ? L"Яндекс" : L"Yandex";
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
    return name.empty() ? L"Плеер" : name;
}

static WMC::GlobalSystemMediaTransportControlsSession PickSession() {
    try {
        if (!g_mgr) return nullptr;
        if (!g_pinnedAppId.empty()) {
            for (auto const& s : g_mgr.GetSessions())
                if (std::wstring_view(s.SourceAppUserModelId()) == g_pinnedAppId) return s;
        }
        auto cur = g_mgr.GetCurrentSession();
        if (cur) return cur;
        // Right after boot GetCurrentSession() can still be empty while sessions already exist:
        // prefer a playing one, otherwise take any.
        WMC::GlobalSystemMediaTransportControlsSession any{nullptr};
        for (auto const& s : g_mgr.GetSessions()) {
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

// (Re)creates the session manager. Right after logon the media service may not be ready yet: the request can
// throw or hang, or return a manager whose events never fire. So this is retried from a watchdog timer.
static bool AcquireManager() {
    try {
        if (g_mgr) {
            g_mgr.CurrentSessionChanged(g_tokMgr);
            g_mgr.SessionsChanged(g_tokSessions);
        }
    } catch (...) {
    }
    g_mgr = nullptr;
    try {
        auto op = WMC::GlobalSystemMediaTransportControlsSessionManager::RequestAsync();
        if (op.wait_for(std::chrono::seconds(5)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            op.Cancel();
            return false;
        }
        g_mgr = op.GetResults();
        g_tokMgr = g_mgr.CurrentSessionChanged([](auto&&, auto&&) {
            if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SESSION, 0, 0);
        });
        g_tokSessions = g_mgr.SessionsChanged([](auto&&, auto&&) {
            if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SESSION, 0, 0);
        });
        return true;
    } catch (...) {
        g_mgr = nullptr;
        return false;
    }
}

static void ApplyVisibility() {
    HWND hwnd = g_hwnd;
    if (!hwnd) return;
    bool show = (g_has || !g_set.hideWhenIdle);
    ShowWindow(hwnd, show ? SW_SHOWNA : SW_HIDE);
}

static void RefreshMedia() {
    bool has = false, playing = false;
    std::wstring title, artist;

    try {
        if (g_session) {
            has = true;
        auto propOp = g_session.TryGetMediaPropertiesAsync();
        if (propOp.wait_for(std::chrono::milliseconds(800)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            propOp.Cancel();
            return;
        }
        auto props = propOp.GetResults();
        title = props.Title().c_str();
        artist = props.Artist().c_str();
        if (artist.empty()) artist = props.AlbumArtist().c_str();

        auto pb = g_session.GetPlaybackInfo();
        playing = pb.PlaybackStatus() ==
                  WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;

        std::wstring key = title + L"\x1f" + artist;
        if (key != g_trackKey) {
            ClearCover();
            g_trackKey = key;
            }
            if (!g_cover) LoadCover(props.Thumbnail());
        }
    } catch (...) {
    }

    if (!has) {
        ClearCover();
        g_trackKey.clear();
    }

    g_has = has;
    g_playing = playing;
    g_title = std::move(title);
    g_artist = std::move(artist);

    ApplyEqState();

    ApplyVisibility();

    if (g_popup) {
        UpdateCardTimeline();
        UpdateRepeatMode();
        PaintPopup();
    }
}

static void DetachSession() {
    if (g_session) {
        try {
            g_session.MediaPropertiesChanged(g_tokProps);
            g_session.PlaybackInfoChanged(g_tokPlay);
        } catch (...) {
        }
        g_session = nullptr;
    }
}

static void AttachSession() {
    DetachSession();
    try {
        g_session = PickSession();
        g_curAppId = g_session ? std::wstring(g_session.SourceAppUserModelId().c_str()) : std::wstring();
        if (g_session) {
            g_tokProps = g_session.MediaPropertiesChanged([](auto&&, auto&&) {
                if (HWND h = g_hwnd) PostMessageW(h, WM_APP_REFRESH, 0, 0);
            });
            g_tokPlay = g_session.PlaybackInfoChanged([](auto&&, auto&&) {
                if (HWND h = g_hwnd) PostMessageW(h, WM_APP_REFRESH, 0, 0);
            });
        }
    } catch (...) {
        g_session = nullptr;
    }
}

static void DoButton(int idx) {
    if (!g_session) return;
    try {
        switch (idx) {
            case 0: (void)g_session.TrySkipPreviousAsync(); break;
            case 1: (void)g_session.TryTogglePlayPauseAsync(); break;
            case 2: (void)g_session.TrySkipNextAsync(); break;
        }
    } catch (...) {
    }
}

// ================================================================ source popup + player card (Windows 10 context-menu look)

constexpr int A_BTN0 = 100;  // 100..102: prev / play-pause / next
constexpr int A_PROG = 103;
constexpr int A_VOL = 104;
constexpr int A_VOLICON = 105;
constexpr int A_REPEAT = 106;
constexpr int A_SHUFFLE = 107;
constexpr int A_TEXT = 108;

struct CardState {
    double pos = 0, dur = 0, start = 0;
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
static winrt::Windows::Media::MediaPlaybackAutoRepeatMode g_repeatMode =
    winrt::Windows::Media::MediaPlaybackAutoRepeatMode::None;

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
    BYTE a = strong ? (light ? 90 : 62) : (light ? 180 : 150), c = light ? 243 : 32;
    WhAccentPolicy ap{4 /*ACCENT_ENABLE_ACRYLICBLURBEHIND*/, 2, ((DWORD)a << 24) | ((DWORD)c << 16) | ((DWORD)c << 8) | c, 0};
    WhCompositionAttrib d{19 /*WCA_ACCENT_POLICY*/, &ap, sizeof(ap)};
    return fn(hwnd, &d) != FALSE;
}

// One helper for every popup-like window (menu, volume slider, percent toast): top-level, topmost, no focus,
// with its own DWM acrylic. Falls back to a plain translucent layered window when acrylic is unavailable.
static bool IsSystemTransparencyEnabled() {
    DWORD v = 1, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return true;
}
static HMODULE GetSelfModule();
static HWND CreateAcrylicWindow(const wchar_t* cls, int x, int y, int w, int h, bool& acrylic, bool light,
                                bool strong = false) {
    auto make = [&](bool layered) {
        return CreateWindowExW((layered ? WS_EX_LAYERED : 0) | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                               cls, L"", WS_POPUP, x, y, w, h, nullptr, nullptr, GetSelfModule(), nullptr);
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
static double g_dragPos = 0;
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

static void UpdateCardTimeline() {
    g_card.dur = 0;
    g_card.pos = 0;
    g_card.canSeek = false;
    if (!g_session) return;
    try {
        auto tl = g_session.GetTimelineProperties();
        double start = tl.StartTime().count() / 1e7;
        double end = tl.EndTime().count() / 1e7;
        double pos = tl.Position().count() / 1e7;
        double dur = end - start;
        if (dur > 0.5) {
            if (g_playing) {
                auto el = winrt::clock::now() - tl.LastUpdatedTime();
                pos += el.count() / 1e7;
            }
            pos -= start;
            pos = pos < 0 ? 0 : (pos > dur ? dur : pos);
            g_card.start = start;
            g_card.dur = dur;
            g_card.pos = pos;
            g_card.canSeek = g_session.GetPlaybackInfo().Controls().IsPlaybackPositionEnabled();
        }
    } catch (...) {
    }
}

static bool IsSystemLightTheme() {
    DWORD v = 0, sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS)
        return v != 0;
    return false;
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

static PopupLayout ComputePopupLayout(int nItems) {
    const float s = (float)g_scale;
    PopupLayout P;
    P.W = g_set.popupWidth * s;
    const float pad = 14 * s;
    const float cov = g_set.popupCover * s;
    P.cover = G::RectF(pad, pad, cov, cov);

    const float tx = pad + cov + 12 * s, tw = max(40 * s, P.W - tx - pad);
    const float th = 22 * s * g_set.popupTitleSize / 15.0f;
    const float ah = 18 * s * g_set.popupArtistSize / 12.0f;
    const float ph = 18 * s * g_set.popupAppSize / 11.0f;
    const float block = th + 1 * s + ah + 2 * s + ph;
    const float ty = pad + max(0.0f, (cov - block) / 2);
    P.title = G::RectF(tx, ty, tw, th);
    P.artist = G::RectF(tx, ty + th + 1 * s, tw, ah);
    P.appName = G::RectF(tx, ty + th + 1 * s + ah + 2 * s, tw, ph);
    P.textArea = G::RectF(tx, ty, tw, block);

    const float py = pad + max(cov, block) + 8 * s;
    const float tmw = 38 * s * max(1.0f, g_set.popupTimeSize / 11.0f);
    const float rowH = max(20 * s, g_set.popupTimeSize * 1.8f * s);
    P.timeL = G::RectF(pad, py, tmw, rowH);
    P.timeR = G::RectF(P.W - pad - tmw, py, tmw, rowH);
    P.track = G::RectF(pad + tmw + 2 * s, py, max(20 * s, P.W - 2 * pad - 2 * tmw - 4 * s), rowH);

    const float by = py + rowH + 6 * s;
    const float bs = 36 * s;
    // shuffle | prev play next | repeat, volume at the far right
    const float controlsX = (P.W - 3 * bs) / 2 + g_set.popupControlsX * s;
    for (int i = 0; i < 3; i++) P.btn[i] = G::RectF(controlsX + i * bs, by, bs, bs);
    P.shuffleBtn = G::RectF(controlsX - 32 * s, by, 32 * s, bs);
    P.repeatBtn = G::RectF(controlsX + 3 * bs, by, 32 * s, bs);
    P.volIcon = G::RectF(P.W - pad - 30 * s, by, 30 * s, bs);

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

static int PopupHit(int px, int py) {
    if (!g_popup) return -1;
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    float fx = (float)px, fy = (float)py;
    for (int i = 0; i < 3; i++)
        if (P.btn[i].Contains(fx, fy)) return A_BTN0 + i;
    if (P.track.Contains(fx, fy)) return A_PROG;
    if (g_set.showVolBtn && P.volIcon.Contains(fx, fy)) return A_VOLICON;
    if (g_set.showRepeat && P.repeatBtn.Contains(fx, fy)) return A_REPEAT;
    if (g_set.showShuffle && P.shuffleBtn.Contains(fx, fy)) return A_SHUFFLE;
    if (g_set.popupTextJump && g_has && P.textArea.Contains(fx, fy)) return A_TEXT;
    for (int i = 0; i < (int)g_items.size(); i++) {
        G::RectF r = PopupItemRect(P, i);
        if (r.Y + r.Height > P.H - 2.0f) break;
        if (r.Contains(fx, fy)) return i;
    }
    return -1;
}

// ---- items

static void BuildItems() {
    std::vector<PopupItem> old = std::move(g_items);
    g_items.clear();
    {
        PopupItem a;
        a.appName = IsRuUI() ? L"Авто" : L"Auto";
        g_items.push_back(std::move(a));
    }
    try {
        if (g_mgr) {
            int count = 0;
            for (auto const& sess : g_mgr.GetSessions()) {
                if (count++ >= 8) break;
                PopupItem it;
                it.appId = sess.SourceAppUserModelId().c_str();
                it.appName = FriendlyAppName(it.appId);
            try {
                auto propOp = sess.TryGetMediaPropertiesAsync();
                if (propOp.wait_for(std::chrono::milliseconds(500)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
                    propOp.Cancel();
                    g_items.push_back(std::move(it));
                    continue;
                }
                auto props = propOp.GetResults();
                it.title = props.Title().c_str();
                    it.artist = props.Artist().c_str();
                    bool reused = false;
                    for (auto& o : old) {
                        if (o.thumb && o.appId == it.appId && o.title == it.title && o.artist == it.artist) {
                            it.thumb = std::move(o.thumb);
                            reused = true;
                            break;
                        }
                    }
                    if (!reused) it.thumb = DecodeThumb(props.Thumbnail(), 72);
                    it.playing = sess.GetPlaybackInfo().PlaybackStatus() ==
                                 WMC::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                } catch (...) {
                }
                g_items.push_back(std::move(it));
            }
        }
    } catch (...) {
    }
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
        ShellExecuteW(nullptr, L"open", uri.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

static void PlacePopup(int pw, int ph, int& x, int& y) {
    RECT trayRc;
    GetWindowRect(g_tray, &trayRc);
    RECT cl;
    GetClientRect(g_hwnd, &cl);
    Layout L = ComputeLayout((float)cl.right, (float)cl.bottom);
    POINT anchor{(LONG)(L.hasCover ? L.cover.X : L.text.X), 0};
    ClientToScreen(g_hwnd, &anchor);

    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(g_tray, MONITOR_DEFAULTTONEAREST), &mi);

    x = min((int)anchor.x, (int)mi.rcMonitor.right - pw - 8);
    x = max(x, (int)mi.rcMonitor.left + 8);
    bool above = (trayRc.top + trayRc.bottom) / 2 > (mi.rcMonitor.top + mi.rcMonitor.bottom) / 2;
    y = above ? trayRc.top - ph - 1 : trayRc.bottom + 1;
}

// ---- drawing

static void DrawSlider(G::Graphics& g, const G::RectF& r, double frac, bool filled, bool thumb, bool active,
                       const G::Color& cTrack, const G::Color& accent, const G::Color& thumbC) {
    float s = (float)g_scale;
    float x0, x1;
    SliderSpan(r, x0, x1);
    float cy = r.Y + r.Height / 2, th = g_set.popupSliderH * s;
    frac = frac < 0 ? 0 : (frac > 1 ? 1 : frac);

    G::SolidBrush tb(cTrack);
    G::GraphicsPath tp;
    AddRoundRect(tp, G::RectF(x0, cy - th / 2, x1 - x0, th), th / 2);
    g.FillPath(&tb, &tp);
    if (!filled) return;

    float fx = x0 + (x1 - x0) * (float)frac;
    if (fx - x0 > 0.5f) {
        G::SolidBrush ab(accent);
        G::GraphicsPath fp;
        AddRoundRect(fp, G::RectF(x0, cy - th / 2, max(th, fx - x0), th), th / 2);
        g.FillPath(&ab, &fp);
    }
    if (thumb) {
        float tr = (active ? 7.0f : 5.0f) * s;
        G::SolidBrush thb(thumbC);
        g.FillEllipse(&thb, fx - tr, cy - tr, tr * 2, tr * 2);
    }
}

static double VolumeVerticalFrac(const G::RectF& r, int py) {
    float top = r.Y + 7 * (float)g_scale;
    float bottom = r.Y + r.Height - 7 * (float)g_scale;
    double v = (bottom - py) / (double)(bottom - top);
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}

static void UpdateRepeatMode() {  // reads repeat AND shuffle state from the active session
    if (!g_session) {
        g_shuffleOn = false;
        return;
    }
    try {
        auto pb = g_session.GetPlaybackInfo();
        auto modeRef = pb.AutoRepeatMode();
        g_repeatMode = modeRef ? modeRef.Value() : winrt::Windows::Media::MediaPlaybackAutoRepeatMode::None;
        auto sh = pb.IsShuffleActive();
        g_shuffleOn = sh ? sh.Value() : false;
    } catch (...) {
        g_repeatMode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode::None;
        g_shuffleOn = false;
    }
}

static void CycleRepeatMode() {
    if (!g_session) return;
    using M = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
    M next = M::List;
    try {
        auto currentRef = g_session.GetPlaybackInfo().AutoRepeatMode();
        M current = currentRef ? currentRef.Value() : M::None;
        if (current == M::None) next = M::List;
        else if (current == M::List) next = M::Track;
        else next = M::None;
        // TryChangeAutoRepeatModeAsync expects the enum value directly.
        (void)g_session.TryChangeAutoRepeatModeAsync(next);
        g_repeatMode = next;
    } catch (...) {
    }
}

static void ToggleShuffle() {
    if (!g_session) return;
    try {
        bool next = !g_shuffleOn;
        (void)g_session.TryChangeShuffleActiveAsync(next);
        g_shuffleOn = next;  // the real state arrives through PlaybackInfoChanged
    } catch (...) {
    }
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

    BYTE txR = aR, txG = aG, txB = aB;
    auto TC = [&](int id, BYTE a) { return TxtColor(id, txR, txG, txB, a, g_set.popupBright); };


    PopupLayout P = ComputePopupLayout((int)g_items.size());

    // flat Win10 menu surface: square corners, 1px border
    if (!g_popupAcr) {  // with acrylic the surface stays transparent and the system draws the material
        G::SolidBrush bg(cBg);
        g.FillRectangle(&bg, 0.0f, 0.0f, (G::REAL)w, (G::REAL)h);
    }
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
    G::StringFormat sfRight;
    sfRight.SetAlignment(G::StringAlignmentFar);
    sfRight.SetFormatFlags(G::StringFormatFlagsNoWrap);
    sfRight.SetLineAlignment(G::StringAlignmentCenter);
    G::StringFormat sfCenter;
    sfCenter.SetAlignment(G::StringAlignmentCenter);
    sfCenter.SetLineAlignment(G::StringAlignmentCenter);
    G::StringFormat sfPlain;
    sfPlain.SetFormatFlags(G::StringFormatFlagsNoWrap);

    G::SolidBrush bText(cText), bHover(cHover);
    G::SolidBrush bDim(G::Color(dimA, fg, fg, fg));
    G::SolidBrush bTitle(TC(TX_P_TITLE, 255)), bArtist(TC(TX_P_ARTIST, dimA)), bApp(TC(TX_P_APP, dimA));
    G::SolidBrush bTimeL(TC(TX_P_TIMEL, dimA)), bTimeR(TC(TX_P_TIMER, dimA));
    G::SolidBrush bList(TC(TX_P_LIST, 255)), bListRest(TC(TX_P_LISTREST, dimA));

    // ---------------- player card
    {
        G::GraphicsPath cp;
        AddRoundRect(cp, P.cover, 3 * s);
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

        const std::wstring title = g_has ? (g_title.empty() ? (IsRuUI() ? L"Без названия" : L"Untitled") : g_title) : (IsRuUI() ? L"Ничего не играет" : L"Nothing playing");
        // hovering the text shows that a click jumps to the source app
        if (g_popupHover == A_TEXT) {
            G::RectF textHov = P.textArea;
            textHov.Inflate(6 * s, 4 * s);
            g.FillRectangle(&bHover, textHov);
        }
        g.DrawString(title.c_str(), -1, &fTitle, P.title, &sfTrim, &bTitle);
        if (g_has && !g_artist.empty()) g.DrawString(g_artist.c_str(), -1, &fArtist, P.artist, &sfTrim, &bArtist);
        if (g_has) {
            std::wstring an = FriendlyAppName(g_curAppId);
            g.DrawString(an.c_str(), -1, &fApp, P.appName, &sfTrim, &bApp);
        }



        // progress
        bool hasDur = g_has && g_card.dur > 0;
        double shown = (g_drag == 1) ? g_dragPos : g_card.pos;
        std::wstring tl = hasDur ? FmtTime(shown) : L"-:--";
        std::wstring tr = hasDur ? FmtTime(g_card.dur) : L"-:--";
        g.DrawString(tl.c_str(), -1, &fTime, P.timeL, &sfTrim, &bTimeL);
        g.DrawString(tr.c_str(), -1, &fTime, P.timeR, &sfRight, &bTimeR);
        DrawSlider(g, P.track, hasDur ? shown / g_card.dur : 0, hasDur, hasDur && g_card.canSeek,
                   g_popupHover == A_PROG || g_drag == 1, cTrack, accent, cText);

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

        G::Color inactiveBtnC = TC(TX_P_TIMEL, dimA);

        // shuffle (state is synced with the app through the Windows media session)
        if (g_set.showShuffle) {
            if (g_popupHover == A_SHUFFLE && g_has) g.FillRectangle(&bHover, P.shuffleBtn);
            G::SolidBrush shuffleBrush(g_has ? (g_shuffleOn ? G::Color(255, aR, aG, aB) : inactiveBtnC)
                                             : G::Color(60, aR, aG, aB));
            g.DrawString(L"\uE8B1", -1, &gSide, P.shuffleBtn, &sfCenter, &shuffleBrush);
        }

        // repeat: off / all / one
        if (g_set.showRepeat) {
            using RepeatMode = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
            const bool rOn = g_repeatMode != RepeatMode::None;
            if (g_popupHover == A_REPEAT && g_has) g.FillRectangle(&bHover, P.repeatBtn);
            G::SolidBrush repeatBrush(g_has ? (rOn ? G::Color(255, aR, aG, aB) : inactiveBtnC)
                                            : G::Color(60, aR, aG, aB));
            g.DrawString(g_repeatMode == RepeatMode::Track ? L"\uE8ED" : L"\uE8EE", -1, &gSide, P.repeatBtn,
                         &sfCenter, &repeatBrush);
        }


        // speaker: muted/0% -> color of inactive buttons (time), active -> common theme color
        if (g_set.showVolBtn) {
            if (g_popupHover == A_VOLICON && g_card.volOk) g.FillRectangle(&bHover, P.volIcon);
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
        } else {
            G::SolidBrush ph(cTrack);
            g.FillPath(&ph, &tp);
            G::Font nf(i == 0 ? L"Segoe UI Semibold" : L"Segoe UI Symbol", 12 * s, G::FontStyleRegular, G::UnitPixel);
            g.DrawString(i == 0 ? L"A" : L"\u266A", -1, &nf, tr, &sfCenter, &bText);
        }

        float tx = r.X + 58 * s;
        float tw = max(0.f, r.X + r.Width - 30 * s - tx);
        if (i == 0) {
            g.DrawString(IsRuUI() ? L"Авто" : L"Auto", -1, &fList, G::RectF(tx, r.Y, tw, r.Height), &sfTrim, &bList);
        } else {
            g.DrawString(it.appName.c_str(), -1, &fList, G::RectF(tx, r.Y, tw, r.Height), &sfTrim, &bList);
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
                                 &bListRest);
                }
            }
            if (it.playing) {
                G::SolidBrush ab(accent);
                g.DrawString(L"\uE768", -1, &fIcon, G::RectF(r.X + r.Width - 28 * s, r.Y, 22 * s, r.Height), &sfCenter, &ab);
            }
        }
    }
}

// ---- volume window: its own top-level acrylic window above the speaker icon
static int g_volX = 0, g_volY = 0, g_volW = 0, g_volH = 0;
static bool g_volForce = false;
static DWORD g_outsideSince = 0;  // when the cursor left the menu (auto-hide)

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

static void DrawVol(G::Graphics& g, int w, int h) {
    g.Clear(G::Color(0, 0, 0, 0));
    g.SetSmoothingMode(G::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(G::TextRenderingHintAntiAlias);
    g.SetPixelOffsetMode(G::PixelOffsetModeHalf);

    const float s = (float)g_scale;
    const bool light = g_popupLight;
    const BYTE fg = light ? 0 : 255;
    const G::Color cBg = light ? G::Color(255, 243, 243, 243) : G::Color(255, 43, 43, 43);
    const G::Color cBorder = light ? G::Color(255, 204, 204, 204) : G::Color(255, 76, 76, 76);
    const G::Color cText(255, fg, fg, fg);
    const G::Color cTrack(light ? 75 : 100, fg, fg, fg);
    BYTE aR = fg, aG = fg, aB = fg;
    if (g_set.popupTextTheme) {
        PopupAccent(aR, aG, aB, light);
    }
    const G::Color accent(255, aR, aG, aB);
    const G::Color cPct = TxtColor(TX_P_VOL, aR, aG, aB, 165, g_set.popupBright);



    if (!g_volAcr) {  // with acrylic the system draws the material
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
    G::SolidBrush bText(cText), bPct(cPct);

    if (g_volMode == 1) {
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
    G::Pen rail(cTrack, 3.5f * s);
    rail.SetStartCap(G::LineCapRound);
    rail.SetEndCap(G::LineCapRound);
    g.DrawLine(&rail, cx, top, cx, bottom);
    G::Pen active(accent, 3.5f * s);
    active.SetStartCap(G::LineCapRound);
    active.SetEndCap(G::LineCapRound);
    g.DrawLine(&active, cx, bottom, cx, fy);
    float tR = (g_drag == 3 ? 5.5f : 4.5f) * s;
    g.FillEllipse(&bText, cx - tR, fy - tR, tR * 2, tR * 2);
}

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
    if (g_popup && g_card.volOk) {
        if (g_volPopupOpen) want = 2;
        else if (g_popupHover == A_VOLICON && g_volWheelUntil != 0 &&
                 (int)(g_volWheelUntil - GetTickCount()) > 0)
            want = 1;
    }

    if (want == 0) {
        if (g_volWnd && g_volMode != 0) {
            ShowWindow(g_volWnd, SW_HIDE);
            g_volMode = 0;
        }
        return;
    }

    int w, h;
    VolWndSize(want, w, h);
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    RECT pr;
    GetWindowRect(g_popup, &pr);
    float s = (float)g_scale;
    int x = pr.left + (int)(P.volIcon.X + P.volIcon.Width / 2) - w / 2;
    int y = pr.top + (int)P.volIcon.Y - h - (int)((want == 2 ? 6 : 3) * s);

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

static void PaintPopup() {
    if (!g_popup) return;
    RECT rc, wr;
    GetClientRect(g_popup, &rc);
    GetWindowRect(g_popup, &wr);
    POINT pos{wr.left, wr.top};
    if (g_popupAcr) PaintGdi(g_popup, rc.right, rc.bottom, DrawPopup);
    else PaintLayered(g_popup, rc.right, rc.bottom, &pos, DrawPopup);
    SyncVolWnd();
}

static void ResizePopup() {
    if (!g_popup) return;
    PopupLayout P = ComputePopupLayout((int)g_items.size());
    int pw = (int)ceilf(P.W), ph = (int)ceilf(P.H);
    int x, y;
    PlacePopup(pw, ph, x, y);
    SetWindowPos(g_popup, HWND_TOPMOST, x, y, pw, ph, SWP_NOACTIVATE);
    g_volForce = true;  // keep the volume window above the popup
}

static void ClosePopup() {
    HWND vw = g_volWnd;
    g_volWnd = nullptr;
    g_volMode = 0;
    g_volPopupOpen = false;
    if (vw) DestroyWindow(vw);
    HWND p = g_popup;
    g_popup = nullptr;
    g_popupHover = -1;
    g_popupTracking = false;
    g_drag = 0;
    g_popupClosedTick = GetTickCount();
    g_outsideSince = 0;
    ReleaseVolCtls();
    if (p) DestroyWindow(p);
    g_items.clear();
}

static void RefreshPopupData() {
    if (!g_popup) return;
    BuildItems();
    GatherVolCtls(g_curAppId);
    UpdateCardVolume();
    UpdateCardTimeline();
    UpdateRepeatMode();
    ResizePopup();
    PaintPopup();
}

static void SelectSource(int i) {
    if (i < 0 || i >= (int)g_items.size()) return;
    g_pinnedAppId = g_items[i].appId;
    Wh_SetStringValue(L"pinnedApp", g_pinnedAppId.c_str());
    AttachSession();
    RefreshMedia();
    Render();
    RefreshPopupData();  // the card now shows the newly selected player
}

static void UpdateDrag(int px) {
    if (!g_popup) return;
    if (g_drag == 1) {
        PopupLayout P = ComputePopupLayout((int)g_items.size());
        g_dragPos = SliderFrac(P.track, px) * g_card.dur;
    } else if (g_drag == 3 && g_volWnd) {  // vertical slider in its own window
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(g_volWnd, &pt);
        RECT rc;
        GetClientRect(g_volWnd, &rc);
        SetAppVolume((float)VolumeVerticalFrac(VolTrackRect(rc.right, rc.bottom), pt.y));
    }
}

static void EndDrag() {
    if (g_drag == 1 && g_session && g_card.canSeek && g_card.dur > 0) {
        try {
            (void)g_session.TryChangePlaybackPositionAsync((int64_t)((g_dragPos + g_card.start) * 1e7));
            g_card.pos = g_dragPos;
        } catch (...) {
        }
    }
    g_drag = 0;
    PaintPopup();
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
        case WM_MOUSEMOVE:
            if (g_drag == 3) {
                UpdateDrag(0);
                PaintPopup();
            }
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
            PopupLayout P = ComputePopupLayout((int)g_items.size());
            if (hit == A_PROG) {  // seek 5 s per notch
                if (g_has && g_session && g_card.dur > 0 && g_card.canSeek) {
                    double np = g_card.pos + steps * 5.0;
                    np = np < 0 ? 0 : (np > g_card.dur ? g_card.dur : np);
                    try {
                        (void)g_session.TryChangePlaybackPositionAsync((int64_t)((np + g_card.start) * 1e7));
                        g_card.pos = np;
                    } catch (...) {
                    }
                    PaintPopup();
                }
            } else if (g_card.volOk && hit == A_VOLICON) {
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
                g_drag = 1;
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
            if (hit != A_VOLICON) g_volPopupOpen = false;  // a click anywhere else closes the volume slider
            if (hit >= 0 && hit < A_BTN0) {
                SelectSource(hit);
            } else if (hit >= A_BTN0 && hit < A_BTN0 + 3) {
                DoButton(hit - A_BTN0);
            } else if (hit == A_VOLICON) {
                g_volPopupOpen = !wasVol && g_card.volOk;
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
                RECT rc;
                GetWindowRect(hwnd, &rc);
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
                    UpdateRepeatMode();
                    PaintPopup();
                }
                if (g_popupTick % 90 == 0) {  // ~3 seconds: refresh sources and audio sessions
                    size_t before = g_items.size();
                    BuildItems();
                    GatherVolCtls(g_curAppId);
                    UpdateCardVolume();
                    if (g_items.size() != before) ResizePopup();
                    PaintPopup();
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void OpenPopup() {
    if (g_popup) {
        ClosePopup();
        return;
    }
    if (GetTickCount() - g_popupClosedTick < 400) return;  // click that just closed it

    BuildItems();
    g_popupLight = IsSystemLightTheme();
    g_drag = 0;
    g_popupTick = 0;
    GatherVolCtls(g_curAppId);
    UpdateCardVolume();
    UpdateCardTimeline();
    UpdateRepeatMode();
    g_volPopupOpen = false;
    g_outsideSince = 0;

    PopupLayout P = ComputePopupLayout((int)g_items.size());
    int pw = (int)ceilf(P.W), ph = (int)ceilf(P.H);
    int x, y;
    PlacePopup(pw, ph, x, y);

    g_popup = CreateAcrylicWindow(L"WhTaskbarMiniPlayerPopup", x, y, pw, ph, g_popupAcr, g_popupLight);
    if (!g_popup) {
        g_items.clear();
        ReleaseVolCtls();
        return;
    }
    g_popupHover = -1;
    PaintPopup();
    ShowWindow(g_popup, SW_SHOWNOACTIVATE);
    SetTimer(g_popup, TIMER_POPUP, 33, nullptr);
}

// ================================================================ player window

// Auto-hide taskbar: while it is slid away only a thin strip stays on screen. Our child window sits on that
// strip and swallows the mouse, so the taskbar never slides out when you point at the player. The player is off
// screen at that moment anyway, so it is simply hidden while the taskbar is collapsed and shown again once the
// taskbar is out.
static void CheckTrayCollapsed() {
    HWND tray = g_tray;
    if (!tray || !g_hwnd) return;
    RECT rc{};
    GetWindowRect(tray, &rc);
    HMONITOR mon = MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    bool collapsed = (rc.top >= mi.rcMonitor.bottom - 4) || (rc.bottom <= mi.rcMonitor.top + 4) ||
                     (rc.left >= mi.rcMonitor.right - 4) || (rc.right <= mi.rcMonitor.left + 4);
    if (collapsed != g_trayCollapsed) {
        g_trayCollapsed = collapsed;
        LONG_PTR ex = GetWindowLongPtrW(g_hwnd, GWL_EXSTYLE);
        if (collapsed) {
            SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex | WS_EX_TRANSPARENT);
            if (g_popup) ClosePopup();
            RECT pr{};
            GetWindowRect(g_hwnd, &pr);
            MapWindowPoints(nullptr, tray, (POINT*)&pr, 2);
            int dy = (rc.top >= mi.rcMonitor.bottom - 4) ? 2 : ((rc.bottom <= mi.rcMonitor.top + 4) ? -2 : 0);
            int dx = (rc.left >= mi.rcMonitor.right - 4) ? 2 : ((rc.right <= mi.rcMonitor.left + 4) ? -2 : 0);
            SetWindowPos(g_hwnd, nullptr, pr.left + dx, pr.top + dy, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        } else {
            SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex & ~WS_EX_TRANSPARENT);
            Reposition(true);
            Render();
        }
    }
}

static int g_mediaIdleTicks = 0;

// Runs every 2 s. Covers the "mod starts before Spotify/SoundCloud/YouTube are visible" case after boot:
// re-acquires the manager if it is missing, re-checks which session should be active (events can be lost),
// and while nothing is found re-creates the manager every ~10 s for the first couple of minutes.
static void MediaWatchdog() {
    if (g_stop) return;
    if (!g_mgr) {
        if (AcquireManager()) {
            AttachSession();
            RefreshMedia();
            Render();
            RefreshPopupData();
        }
        return;
    }

    std::wstring id;
    try {
        auto s = PickSession();
        if (s) id = s.SourceAppUserModelId().c_str();
    } catch (...) {
    }

    if (id != g_curAppId) {
        AttachSession();
        RefreshMedia();
        Render();
        RefreshPopupData();
        g_mediaIdleTicks = 0;
        return;
    }
    if (!id.empty()) {
        g_mediaIdleTicks = 0;
        return;
    }

    g_mediaIdleTicks++;
    if (g_mediaIdleTicks % 5 == 0 && g_mediaIdleTicks <= 60) {
        if (AcquireManager()) {
            AttachSession();
            if (g_session) {
                RefreshMedia();
                Render();
                RefreshPopupData();
            }
        }
    }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;

        case WM_APP_REFRESH:
            RefreshMedia();
            Render();
            return 0;
        case WM_APP_SESSION:
            AttachSession();
            RefreshMedia();
            Render();
            RefreshPopupData();
            return 0;
        case WM_APP_SETTINGS:
            LoadSettings();  // on the UI thread: no races with drawing
            g_bgDirty = true;
            if (g_popup) ClosePopup();  // size, colors and acrylic of the menu are applied on the next open
            ApplyEqState();
            RefreshMedia();
            Reposition(true);
            return 0;

        case WM_TIMER:
        if (wp == TIMER_LAYOUT)
            Reposition(false);
        else if (wp == TIMER_ANIM) {
        if (!g_trayCollapsed && (g_playing || g_eqWasVisible)) {
                if (StepEq()) Render();
            }
        } else if (wp == TIMER_MEDIA) {
            if (!g_trayCollapsed) MediaWatchdog();
        } else if (wp == TIMER_AUTOHIDE) {
            CheckTrayCollapsed();
        }
        return 0;


        case WM_NCHITTEST:
            if (g_trayCollapsed) return HTTRANSPARENT;
            break;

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
            KillTimer(hwnd, TIMER_MEDIA);
            KillTimer(hwnd, TIMER_AUTOHIDE);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ================================================================ thread

static HMODULE GetSelfModule() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&WndProc, &hMod);
    return hMod;
}

static DWORD WINAPI ThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    G::GdiplusStartupInput gsi;
    ULONG_PTR gdiToken = 0;
    G::GdiplusStartup(&gdiToken, &gsi, nullptr);

    // wait for the taskbar (explorer may still be starting)
    HWND tray = nullptr;
    bool wrongProcess = false;
    for (int i = 0; i < 240 && !g_stop; i++) {
        tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (tray) {
            DWORD pid = 0;
            GetWindowThreadProcessId(tray, &pid);
            if (pid != GetCurrentProcessId()) {
                // some other explorer.exe process, not the one hosting the taskbar
                wrongProcess = true;
                tray = nullptr;
            }
            break;
        }
        Sleep(500);
    }

    if (tray && !g_stop && !wrongProcess) {
        g_tray = tray;
        HINSTANCE inst = GetSelfModule();

        WNDCLASSW wc{};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = inst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = L"WhTaskbarMiniPlayerWnd";
        bool okW = RegisterClassW(&wc) != 0;

        WNDCLASSW pc{};
        pc.lpfnWndProc = PopupProc;
        pc.hInstance = inst;
        pc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        pc.lpszClassName = L"WhTaskbarMiniPlayerPopup";
        bool okP = RegisterClassW(&pc) != 0;

        WNDCLASSW vc{};
        vc.lpfnWndProc = VolProc;
        vc.hInstance = inst;
        vc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        vc.lpszClassName = L"WhTaskbarMiniPlayerVol";
        bool okV = RegisterClassW(&vc) != 0;

        HWND hwnd = (okW && okP && okV)
                        ? CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE, wc.lpszClassName, L"",
                                          WS_CHILD | WS_VISIBLE, 0, 0, 10, 10, tray, nullptr, inst, nullptr)
                        : nullptr;

        if (hwnd) {
            g_hwnd = hwnd;
            LoadSettings();  // picks up changes made while the window was being created
            Reposition(true);
            SetTimer(hwnd, TIMER_LAYOUT, 1000, nullptr);
            ApplyEqState();

            // media session manager (may be not ready right after boot: the watchdog timer keeps retrying)
            if (!AcquireManager()) Wh_Log(L"Media session manager is not ready yet, will retry");
            SetTimer(hwnd, TIMER_MEDIA, 2000, nullptr);
            SetTimer(hwnd, TIMER_AUTOHIDE, 250, nullptr);
            AttachSession();
            RefreshMedia();
            Render();

            if (g_stop) PostMessageW(hwnd, WM_CLOSE, 0, 0);

            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }

            ClosePopup();
            if (IsWindow(hwnd)) DestroyWindow(hwnd);
            g_hwnd = nullptr;
            StopAudio();

            DetachSession();
            try {
                if (g_mgr) {
                    g_mgr.CurrentSessionChanged(g_tokMgr);
                    g_mgr.SessionsChanged(g_tokSessions);
                }
            } catch (...) {
            }
            g_mgr = nullptr;
            g_cover.reset();
            g_bg.reset();
            g_items.clear();
        }
        UnregisterClassW(vc.lpszClassName, inst);
        UnregisterClassW(pc.lpszClassName, inst);
        UnregisterClassW(wc.lpszClassName, inst);
    }

    G::GdiplusShutdown(gdiToken);
    winrt::uninit_apartment();
    return 0;
}

// ================================================================ windhawk entry points

BOOL Wh_ModInit() {
    LoadSettings();

    WCHAR buf[512] = {};
    size_t n = Wh_GetStringValue(L"pinnedApp", buf, ARRAYSIZE(buf));
    g_pinnedAppId = n ? std::wstring(buf) : std::wstring();

    g_stop = false;
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Wh_ModSettingsChanged() {
    // the UI thread reloads the settings itself (see WM_APP_SETTINGS)
    if (HWND h = g_hwnd) PostMessageW(h, WM_APP_SETTINGS, 0, 0);
}

void Wh_ModUninit() {
    g_stop = true;
    if (HWND h = g_hwnd) PostMessageW(h, WM_CLOSE, 0, 0);
    if (g_threadId) PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}
