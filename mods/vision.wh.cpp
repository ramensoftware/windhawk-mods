// ==WindhawkMod==
// @id              vision
// @name            Vision
// @description     Per-window opacity, pinning, relative soft dimming, and Warm Tint blue light filter via title-bar gestures with an Acrylic HUD
// @author          Ashix
// @version         1.2026.2412
// @license         MIT
// @github          https://github.com/k-ashix
// @twitter         https://x.com/k_ashix
// @donateUrl       https://ko-fi.com/kashix
// @include         windhawk-mod.exe
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -ldwmapi -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Vision

![Vision Screenshot](https://raw.githubusercontent.com/k-ashix/ashix-windhawk-mods/main/Vision/Vision.png)

Control any window's **opacity**, **always-on-top** state, and **per-window dimming overlay** directly from its title bar.

| Action | Default Trigger | Notes |
|---|---|---|
| Adjust Opacity | `Alt + Shift + Wheel` over title bar | 25%–100%, 5% step |
| Toggle Saved App Opacity | `Alt + Shift + Double-Click` over title bar | Toggles ON | OFF without erasing saved app opacity |
| Toggle Pin (Always on Top) | `Alt + Shift + Middle-Click` over title bar | Pins or unpins the window |
| Adjust Dim | `Ctrl + Wheel` over title bar | Soft per-window overlay, never 100% pitch black |
| Toggle Saved App Dim | `Ctrl + Double-Click` over title bar | Toggles ON | OFF without erasing saved app dim |

### Highlights
- **Relative Per-Window Dimming (Respects Active Monitor Brightness):** Dim any individual window below your monitor's current hardware brightness without ever touching DDC/CI, WMI, gamma ramps, or OSD brightness. If your monitor is at 30%, `Dim | Off (Monitor)` stays at your exact 30% ceiling and never pushes hardware brightness higher.
- **Saved Per-App Dim & Opacity Levels:** Each app remembers your last dim and opacity levels per Windows user, so you can toggle them back on with a quick title-bar click.
- **Near-Header Acrylic Toast HUD:** Subtle frosted Acrylic feedback appears near the active window's header when adjusting dim, opacity, or pin state, then fades out smoothly.
- **Screenshot & Recording Control:** Choose whether dim overlays, reduced opacity, and the HUD toast are hidden from or included in screenshots and screen recordings (`exclude_all`, `show_dim`, `show_controls`, `show_all`).
- **Responsive Resize & Window Tracking:** Dim overlays track live moves and resizes smoothly with cached DWM border insets and zero idle polling.
- **Standalone Tool Mod:** Runs in its own dedicated Windhawk tool process (compatible with both Windhawk 1.7.3 and 2.0) and restores all modified windows when disabled or unloaded.

### How Vision Differs from Similar Mods
- **Background Dimmer** dims all *inactive* windows behind the active one using a global backdrop. Vision instead lets you manually dim *any specific window* (including the active one you are reading) to its own level with `Ctrl + Wheel` over the header, and remembers that dim level per app.
- **Scroll Window Opacity** adjusts window transparency with a modifier + scroll wheel, but does not offer a per-window relative dimming overlay or saved per-app dim/opacity quick-toggles.
- **Middle Click Minimize** and **Always On Top Windows** focus on window state actions (minimize/close/pin via click or hotkey) without per-window dimming or opacity controls.
- **Window Rules** applies static rules automatically when matching windows open, whereas Vision is designed for instant, interactive on-the-fly adjustments directly from any title bar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- triggers:
  - opacityModifier: alt_shift
    $name: Opacity & Pin Modifier
    $description: Key(s) held while scrolling or clicking a title bar to change opacity or pin
    $options:
      - alt_shift: Alt + Shift
      - ctrl_shift: Ctrl + Shift
      - ctrl_alt: Ctrl + Alt
      - ctrl_shift_alt: Ctrl + Shift + Alt
      - win_shift: Win + Shift
      - alt: Alt
      - ctrl: Ctrl
      - shift: Shift
  - opacityToggleAction: double_left
    $name: Toggle Saved App Opacity
    $description: Mouse action with the Opacity Modifier on a title bar to toggle saved per-app opacity ON | OFF
    $options:
      - double_left: Double Left-Click
      - disabled: Disabled
  - pinButton: middle
    $name: Pin Window Button
    $description: Mouse button pressed with the Opacity Modifier on a title bar to toggle Always-on-Top
    $options:
      - middle: Middle Click
      - right: Right Click
      - x1: Mouse Back (XButton1)
      - x2: Mouse Forward (XButton2)
      - disabled: Disabled
  - dimModifier: ctrl
    $name: Dim Modifier
    $description: Key(s) held while scrolling or clicking a title bar to adjust window dimming
    $options:
      - ctrl: Ctrl
      - alt: Alt
      - shift: Shift
      - ctrl_shift: Ctrl + Shift
      - alt_shift: Alt + Shift
      - ctrl_alt: Ctrl + Alt
      - ctrl_shift_alt: Ctrl + Shift + Alt
  - dimToggleAction: double_left
    $name: Toggle Saved App Dim
    $description: Mouse action with the Dim Modifier on a title bar to toggle saved per-app dim ON | OFF
    $options:
      - double_left: Double Left-Click
      - middle: Middle Click
      - disabled: Disabled
  - warmthModifier: ctrl_shift_alt
    $name: Warm Tint Modifier
    $description: Key(s) held while scrolling or clicking a title bar to adjust Warm Tint (Blue Light Filter)
    $options:
      - ctrl_shift_alt: Ctrl + Shift + Alt
      - ctrl_shift: Ctrl + Shift
      - ctrl_alt: Ctrl + Alt
      - alt_shift: Alt + Shift
      - win_shift: Win + Shift
      - alt: Alt
      - ctrl: Ctrl
      - shift: Shift
  - warmthToggleAction: double_left
    $name: Toggle Saved App Warm Tint
    $description: Mouse action with the Warm Tint Modifier on a title bar to toggle saved per-app Warm Tint ON | OFF
    $options:
      - double_left: Double Left-Click
      - middle: Middle Click
      - disabled: Disabled
  - opacityStep: 5
    $name: Opacity Scroll Step (%)
    $description: Percentage change per mouse wheel notch (1-25)
  - opacityMin: 25
    $name: Minimum Opacity (%)
    $description: Lowest allowed window opacity (10-95)
  - dimStep: 5
    $name: Dim Scroll Step (%)
    $description: Percentage change per mouse wheel notch (1-25)
  - dimMaxAlphaPercent: 90
    $name: Maximum Dim Darkness (%)
    $description: Upper limit on dim overlay darkness (10-95%) so dimmed windows stay readable
  - warmthStep: 5
    $name: Warm Tint Scroll Step (%)
    $description: Percentage change per mouse wheel notch (1-25)
  - warmthMaxAlphaPercent: 55
    $name: Maximum Warm Tint Depth (%)
    $description: Upper limit on Warm Tint depth (10-80%) tuned to keep dark text crisp with zero haze
  $name: Triggers | Steps & Limits
- appearance:
  - dimColorPreset: soft_charcoal
    $name: Dim Tint
    $description: Predefined dim overlay color or Custom Dim Color below
    $options:
      - soft_charcoal: Soft Charcoal (#141418)
      - warm_slate: Warm Night Slate (#1A1614)
      - cool_navy: Cool Midnight Navy (#0E141E)
      - neutral_gray: Neutral Dim Gray (#242428)
      - oled_black: Deep OLED Black (#000000)
      - custom: Custom Hex Color
  - dimCustomHexColor: "#141418"
    $name: Custom Dim Color (#RRGGBB)
    $description: Used only when Dim Tint is set to Custom Hex Color
  - warmthColorPreset: eyecare_depth
    $name: Warm Tint Color
    $description: Low-haze deep warm tones calibrated so text stays sharp without milky washout
    $options:
      - eyecare_depth: Eye-Care Depth (#9A5B28)
      - warm_paper: Warm Paper (#8C6A4A)
      - sunset_amber: Sunset Amber (#9E4B1A)
      - deep_espresso: Deep Espresso (#6E3F1C)
      - custom: Custom Hex Color
  - warmthCustomHexColor: "#9A5B28"
    $name: Custom Warm Tint Color (#RRGGBB)
    $description: Used only when Warm Tint Color is set to Custom Hex Color
  - persistWhenUnfocused: true
    $name: Keep Effects When Unfocused
    $description: Keep dimmed or Warm Tint windows active after switching apps; turn off for active window only
  - captureBehavior: exclude_all
    $name: Screenshot Visibility
    $description: Choose whether dim overlays, Warm Tint, reduced opacity, and HUD appear in captures
    $options:
      - exclude_all: Hide Dim, Warm Tint, Opacity & HUD (Default)
      - show_dim: Show Overlays & Opacity (Hide HUD)
      - show_controls: Show HUD Only (Hide Overlays & Opacity)
      - show_all: Show All
  - restoreOpacityOnCapture: true
    $name: Restore Opacity During Excluded Captures
    $description: Temporarily restore 100% window opacity during screenshots when opacity is excluded
  $name: Appearance | Colors & Display
- textClarity:
  - keepTextCrisp: false
    $name: Enable Readability Boost
    $description: Keep text easier to read on dimmed or see-through windows
  - crispMode: contrast_anchor
    $name: Readability Mode
    $description: Choose how Readability Boost protects text clarity
    $options:
      - contrast_anchor: Dark Backing (adds dark tint behind see-through windows | softens heavy dim)
      - hover_focus_crisp: Active Window Clear (clears opacity | lightens dim on focused app)
      - smart_floor: Safe Minimum (stops windows from getting too dark or see-through)
  - crispStrength: 65
    $name: Boost Strength (%)
    $description: How strong the readability adjustment is (20-95%)
  $name: Readability Boost
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <sddl.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif

#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

namespace {

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 101;
constexpr UINT WM_APP_HOOK_WHEEL      = WM_APP + 102;
constexpr UINT WM_APP_HOOK_BUTTON     = WM_APP + 103;
constexpr UINT WM_APP_HOOK_DBLCLICK   = WM_APP + 104;
constexpr UINT WM_APP_MASK_ALT        = WM_APP + 105;
constexpr UINT WM_APP_ENSURE_ZORDER   = WM_APP + 106;
constexpr UINT_PTR TIMER_SAVE_PRESETS    = 4;
constexpr UINT_PTR TIMER_ZORDER_SYNC     = 5;
constexpr UINT_PTR TIMER_LEDGER_WATCHDOG = 6;
constexpr UINT_PTR TIMER_ZORDER_SETTLE   = 7;
constexpr UINT_PTR TIMER_TOAST_ANIM      = 8;
constexpr UINT_PTR TIMER_MOVESIZE_TRACK  = 9;
constexpr UINT_PTR TIMER_DIM_ANIM        = 10;

constexpr wchar_t kCtrlClass[]        = L"Vision_ControlWnd";
constexpr wchar_t kDimClass[]         = L"Vision_DimOverlayWnd";
constexpr wchar_t kWarmthClass[]      = L"Vision_WarmthOverlayWnd";
constexpr wchar_t kToastClass[]       = L"Vision_ToastHudWnd";

enum class ModCombo {
    AltShift,
    CtrlShift,
    CtrlAlt,
    CtrlShiftAlt,
    WinShift,
    Alt,
    Ctrl,
    Shift
};

enum class ButtonAction {
    Disabled,
    Middle,
    Right,
    X1,
    X2,
    DoubleLeft
};

enum class CaptureMode {
    ExcludeAll,
    ShowDimOnly,
    ShowControlsOnly,
    ShowAll
};

enum class CrispTextMode {
    ContrastAnchor,
    HoverFocusCrisp,
    SmartFloor
};

struct Settings {
    ModCombo opacityMod = ModCombo::AltShift;
    ButtonAction opacityToggle = ButtonAction::DoubleLeft;
    ButtonAction pinButton = ButtonAction::Middle;
    ModCombo dimMod = ModCombo::Ctrl;
    ButtonAction dimToggle = ButtonAction::DoubleLeft;
    int opacityStep = 5;
    int opacityMin = 25;
    int dimStep = 5;
    int dimMaxAlphaPercent = 90;
    CaptureMode captureMode = CaptureMode::ExcludeAll;
    bool restoreOpacityOnCapture = true;
    bool keepTextCrisp = false;
    CrispTextMode crispMode = CrispTextMode::ContrastAnchor;
    int crispStrength = 65;
    COLORREF dimColor = RGB(0x14, 0x14, 0x18);
    bool persistWhenUnfocused = true;
    ModCombo warmthMod = ModCombo::CtrlShiftAlt;
    ButtonAction warmthToggle = ButtonAction::DoubleLeft;
    int warmthStep = 5;
    int warmthMaxAlphaPercent = 55;
    COLORREF warmthColor = RGB(0x9A, 0x5B, 0x28);
};

struct WindowState {
    HWND target = nullptr;
    std::wstring exeName;
    bool addedLayered = false;
    bool hadLayered = false;
    bool isPerPixelLayered = false;
    BYTE origAlpha = 255;
    COLORREF origColorKey = 0;
    DWORD origLayeredFlags = 0;
    int opacityPct = 100;
    BYTE currentAlpha = 255;
    bool wasTopmost = false;
    bool pinnedByMod = false;

    bool dimActive = false;
    int dimBrightness = 100;
    BYTE lastAppliedAlpha = 255;
    bool alphaApplied = false;
    float animStartAlpha = 0.0f;
    float animCurrentAlpha = 0.0f;
    float animTargetAlpha = 0.0f;
    LARGE_INTEGER animStartTick{};
    float animDurationMs = 110.0f;
    bool alphaAnimActive = false;
    bool destroyWhenAlphaZero = false;
    bool desiredTopmost = false;
    bool pendingTopmostSync = false;
    ULONGLONG pendingTopmostExpireTick = 0;
    HWND overlayHwnd = nullptr;
    RECT lastOverlayRect{};
    RECT dragInsets{};
    bool hasDragInsets = false;
    bool overlayPainted = false;
    DWORD lastCornerPref = 0;
    bool isMoveSizing = false;

    // Independent Warmth (Blue Light Filter) state — zero coupling with Dim or Opacity.
    bool warmthActive = false;
    int warmthPct = 0;
    BYTE warmthLastAppliedAlpha = 0;
    bool warmthAlphaApplied = false;
    float warmthAnimStartAlpha = 0.0f;
    float warmthAnimCurrentAlpha = 0.0f;
    float warmthAnimTargetAlpha = 0.0f;
    LARGE_INTEGER warmthAnimStartTick{};
    float warmthAnimDurationMs = 220.0f;
    bool warmthAlphaAnimActive = false;
    bool warmthDestroyWhenZero = false;
    HWND warmthOverlayHwnd = nullptr;
    RECT warmthLastRect{};
    bool warmthPainted = false;
    DWORD warmthLastCornerPref = 0;
};

struct CachedDIB {
    HDC memDC = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ oldBmp = nullptr;
    int width = 0;
    int height = 0;

    void Release() {
        if (memDC && oldBmp) {
            SelectObject(memDC, oldBmp);
            oldBmp = nullptr;
        }
        if (bmp) {
            DeleteObject(bmp);
            bmp = nullptr;
        }
        if (memDC) {
            DeleteDC(memDC);
            memDC = nullptr;
        }
        width = 0;
        height = 0;
    }

    bool Ensure(HDC screenDC, int w, int h) {
        if (memDC && bmp && width == w && height == h) return true;
        Release();
        memDC = CreateCompatibleDC(screenDC);
        if (!memDC) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        bmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bmp) {
            Release();
            return false;
        }
        oldBmp = SelectObject(memDC, bmp);
        width = w;
        height = h;
        return true;
    }
};

// State owned exclusively by the worker UI thread unless marked atomic.
Settings g_settings;
std::atomic<int> g_hookOpacityMod{static_cast<int>(ModCombo::AltShift)};
std::atomic<int> g_hookOpacityToggle{static_cast<int>(ButtonAction::DoubleLeft)};
std::atomic<int> g_hookPinButton{static_cast<int>(ButtonAction::Middle)};
std::atomic<int> g_hookDimMod{static_cast<int>(ModCombo::Ctrl)};
std::atomic<int> g_hookDimToggle{static_cast<int>(ButtonAction::DoubleLeft)};
std::atomic<int> g_hookWarmthMod{static_cast<int>(ModCombo::CtrlShiftAlt)};
std::atomic<int> g_hookWarmthToggle{static_cast<int>(ButtonAction::DoubleLeft)};
std::atomic<HWND> g_atomicCtrlWnd{nullptr};
std::atomic<HWND> g_atomicToastWnd{nullptr};
std::atomic<int> g_activeOverlayCount{0};
std::atomic<bool> g_zOrderCheckPending{false};

HBRUSH g_dimBrush = nullptr;
HBRUSH g_warmthBrush = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<DWORD> g_workerThreadId{0};
HANDLE g_readyEvent = nullptr;
HANDLE g_mouseHookThread = nullptr;
std::atomic<DWORD> g_mouseHookThreadId{0};
HANDLE g_hookReadyEvent = nullptr;
HHOOK g_mouseHook = nullptr;
std::vector<HWINEVENTHOOK> g_winEventHooks;
ULONG_PTR g_gdiplusToken = 0;

HWND g_ctrlWnd = nullptr;
HWND g_toastWnd = nullptr;
HWND g_lastNormalForeground = nullptr;
HWND g_moveSizeTarget = nullptr;
bool g_watchdogActive = false;
bool g_captureSessionActive = false;
LARGE_INTEGER g_qpcFreq{};
CachedDIB g_toastDib;

inline float QuinticSCurve(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

inline float CubicEaseOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

// Cinematic asymmetric Slow-Fast-Slow curve (20% slow start | 40% fast middle | 35% slow settle, normalized).
inline float CinematicSCurve(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    constexpr float p1 = 0.20f / 0.95f;         // ~0.2105
    constexpr float p2 = (0.20f + 0.40f) / 0.95f; // ~0.6316
    // Smooth cosine velocity ramp across [0, p1], high cruise [p1, p2], gentle decel [p2, 1].
    constexpr float vMax = 1.0f / (0.5f * p1 + (p2 - p1) + 0.5f * (1.0f - p2));
    if (t <= p1) {
        float u = t / p1;
        return vMax * p1 * (0.5f * u - std::sin(3.14159265f * u) / (2.0f * 3.14159265f));
    }
    float a1 = 0.5f * vMax * p1;
    if (t <= p2) {
        return a1 + vMax * (t - p1);
    }
    float a2 = a1 + vMax * (p2 - p1);
    float d2 = 1.0f - p2;
    float u = (t - p2) / d2;
    return std::clamp(a2 + vMax * d2 * (0.5f * u + std::sin(3.14159265f * u) / (2.0f * 3.14159265f)), 0.0f, 1.0f);
}

struct ToastState {
    bool active = false;
    enum class Phase { Hidden, FadeIn, Hold, FadeOut } phase = Phase::Hidden;
    float alpha = 0.0f;
    float startAlpha = 0.0f;
    LARGE_INTEGER phaseTick{};
    HWND target = nullptr;
    wchar_t glyph = L'\xE706';
    std::wstring text;
    int pct = 100;
    float displayPct = 0.0f;
    float startPct = 0.0f;
    float targetPct = 0.0f;
    LARGE_INTEGER barTick{};
    bool barAnimActive = false;
    bool barRetargeted = false;
    float barDurationMs = 180.0f;
    float thumbPulse = 0.0f;
    LARGE_INTEGER pulseTick{};
    bool pulseActive = false;
    float fadeProgress = 0.0f;
    int stepSize = 5;
    bool showBar = false;
    bool useCustomTint = false;
    COLORREF barTint = RGB(0x14, 0x14, 0x18);
    int baseX = 0;
    int baseY = 0;
    int lastX = -100000;
    int lastY = -100000;
    int lastW = 0;
    int lastH = 0;
    BYTE lastMasterAlpha = 255;
    bool alphaInitialized = false;
    bool windowShown = false;
    UINT dpi = 96;
};
ToastState g_toast;

std::wstring g_userSidSuffix;
struct ExeCacheEntry {
    HANDLE process = nullptr;
    std::wstring exe;
};

std::map<HWND, WindowState> g_ledger;
std::unordered_map<DWORD, ExeCacheEntry> g_pidExeCache;
std::map<std::wstring, int> g_appPresets;
std::map<std::wstring, int> g_appOpacityPresets;
std::map<std::wstring, int> g_appWarmthPresets;
std::atomic<bool> g_unloading{false};

HWND g_lastWheelTarget = nullptr;
float g_wheelAccumOpacity = 0.0f;
float g_wheelAccumDim = 0.0f;
float g_wheelAccumWarmth = 0.0f;

// Hook-thread-only gesture state (never accessed from the worker thread).
ULONGLONG g_lastDimDownTick = 0;
POINT g_lastDimDownPt{};
HWND g_lastDimDownTarget = nullptr;
ULONGLONG g_lastOpacityDownTick = 0;
POINT g_lastOpacityDownPt{};
HWND g_lastOpacityDownTarget = nullptr;
ULONGLONG g_lastWarmthDownTick = 0;
POINT g_lastWarmthDownPt{};
HWND g_lastWarmthDownTarget = nullptr;
bool g_swallowNextLeftUp = false;
ULONGLONG g_swallowLeftUpTick = 0;
UINT g_swallowUpMsg = 0;
WORD g_swallowUpXButton = 0;
ULONGLONG g_swallowUpTick = 0;
bool g_altMaskedForHold = false;

// -----------------------------------------------------------------------------
// Settings & Parsing
// -----------------------------------------------------------------------------

ModCombo ParseModCombo(PCWSTR s, ModCombo fallback) {
    if (wcscmp(s, L"alt_shift") == 0) return ModCombo::AltShift;
    if (wcscmp(s, L"ctrl_shift") == 0) return ModCombo::CtrlShift;
    if (wcscmp(s, L"ctrl_alt") == 0) return ModCombo::CtrlAlt;
    if (wcscmp(s, L"ctrl_shift_alt") == 0) return ModCombo::CtrlShiftAlt;
    if (wcscmp(s, L"win_shift") == 0) return ModCombo::WinShift;
    if (wcscmp(s, L"alt") == 0) return ModCombo::Alt;
    if (wcscmp(s, L"ctrl") == 0) return ModCombo::Ctrl;
    if (wcscmp(s, L"shift") == 0) return ModCombo::Shift;
    return fallback;
}

ButtonAction ParseButtonAction(PCWSTR s, ButtonAction fallback) {
    if (wcscmp(s, L"middle") == 0) return ButtonAction::Middle;
    if (wcscmp(s, L"right") == 0) return ButtonAction::Right;
    if (wcscmp(s, L"x1") == 0) return ButtonAction::X1;
    if (wcscmp(s, L"x2") == 0) return ButtonAction::X2;
    if (wcscmp(s, L"double_left") == 0) return ButtonAction::DoubleLeft;
    if (wcscmp(s, L"disabled") == 0) return ButtonAction::Disabled;
    return fallback;
}

COLORREF ParseHexColor(PCWSTR hex, COLORREF fallback) {
    if (*hex == L'#') ++hex;
    if (wcslen(hex) != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long val = wcstoul(hex, &end, 16);
    if (!end || *end != L'\0') return fallback;
    return RGB(static_cast<BYTE>((val >> 16) & 0xFF),
               static_cast<BYTE>((val >> 8) & 0xFF),
               static_cast<BYTE>(val & 0xFF));
}

void RefreshDimBrush(COLORREF color) {
    if (g_dimBrush) {
        DeleteObject(g_dimBrush);
        g_dimBrush = nullptr;
    }
    g_dimBrush = CreateSolidBrush(color);
}

void RefreshWarmthBrush(COLORREF color) {
    if (g_warmthBrush) {
        DeleteObject(g_warmthBrush);
        g_warmthBrush = nullptr;
    }
    g_warmthBrush = CreateSolidBrush(color);
}

void LoadSettings() {
    Settings s;

    auto opacityModStr = WindhawkUtils::StringSetting::make(L"triggers.opacityModifier");
    s.opacityMod = ParseModCombo(opacityModStr.get(), ModCombo::AltShift);

    auto opacityToggleStr = WindhawkUtils::StringSetting::make(L"triggers.opacityToggleAction");
    s.opacityToggle = ParseButtonAction(opacityToggleStr.get(), ButtonAction::DoubleLeft);

    auto pinButtonStr = WindhawkUtils::StringSetting::make(L"triggers.pinButton");
    s.pinButton = ParseButtonAction(pinButtonStr.get(), ButtonAction::Middle);

    auto dimModStr = WindhawkUtils::StringSetting::make(L"triggers.dimModifier");
    s.dimMod = ParseModCombo(dimModStr.get(), ModCombo::Ctrl);

    auto dimToggleStr = WindhawkUtils::StringSetting::make(L"triggers.dimToggleAction");
    s.dimToggle = ParseButtonAction(dimToggleStr.get(), ButtonAction::DoubleLeft);

    s.opacityStep = std::clamp(Wh_GetIntSetting(L"triggers.opacityStep"), 1, 25);
    s.opacityMin = std::clamp(Wh_GetIntSetting(L"triggers.opacityMin"), 10, 95);
    s.dimStep = std::clamp(Wh_GetIntSetting(L"triggers.dimStep"), 1, 25);
    s.dimMaxAlphaPercent = std::clamp(Wh_GetIntSetting(L"triggers.dimMaxAlphaPercent"), 10, 95);

    auto warmthModStr = WindhawkUtils::StringSetting::make(L"triggers.warmthModifier");
    s.warmthMod = ParseModCombo(warmthModStr.get(), ModCombo::CtrlShiftAlt);
    auto warmthToggleStr = WindhawkUtils::StringSetting::make(L"triggers.warmthToggleAction");
    s.warmthToggle = ParseButtonAction(warmthToggleStr.get(), ButtonAction::DoubleLeft);
    s.warmthStep = std::clamp(Wh_GetIntSetting(L"triggers.warmthStep"), 1, 25);
    s.warmthMaxAlphaPercent = std::clamp(Wh_GetIntSetting(L"triggers.warmthMaxAlphaPercent"), 10, 80);

    auto colorPresetStr = WindhawkUtils::StringSetting::make(L"appearance.dimColorPreset");
    if (wcscmp(colorPresetStr.get(), L"warm_slate") == 0) {
        s.dimColor = RGB(0x1A, 0x16, 0x14);
    } else if (wcscmp(colorPresetStr.get(), L"cool_navy") == 0) {
        s.dimColor = RGB(0x0E, 0x14, 0x1E);
    } else if (wcscmp(colorPresetStr.get(), L"neutral_gray") == 0) {
        s.dimColor = RGB(0x24, 0x24, 0x28);
    } else if (wcscmp(colorPresetStr.get(), L"oled_black") == 0) {
        s.dimColor = RGB(0x00, 0x00, 0x00);
    } else if (wcscmp(colorPresetStr.get(), L"custom") == 0) {
        auto customHexStr = WindhawkUtils::StringSetting::make(L"appearance.dimCustomHexColor");
        s.dimColor = ParseHexColor(customHexStr.get(), RGB(0x14, 0x14, 0x18));
    } else {
        s.dimColor = RGB(0x14, 0x14, 0x18);
    }

    auto warmthPresetStr = WindhawkUtils::StringSetting::make(L"appearance.warmthColorPreset");
    if (wcscmp(warmthPresetStr.get(), L"warm_paper") == 0) {
        s.warmthColor = RGB(0x8C, 0x6A, 0x4A); // Soft paperback low-haze warmth
    } else if (wcscmp(warmthPresetStr.get(), L"sunset_amber") == 0) {
        s.warmthColor = RGB(0x9E, 0x4B, 0x1A); // Rich evening sunset depth
    } else if (wcscmp(warmthPresetStr.get(), L"deep_espresso") == 0) {
        s.warmthColor = RGB(0x6E, 0x3F, 0x1C); // Ultra-deep OLED night reading
    } else if (wcscmp(warmthPresetStr.get(), L"custom") == 0) {
        auto customWarmHex = WindhawkUtils::StringSetting::make(L"appearance.warmthCustomHexColor");
        s.warmthColor = ParseHexColor(customWarmHex.get(), RGB(0x9A, 0x5B, 0x28));
    } else {
        s.warmthColor = RGB(0x9A, 0x5B, 0x28); // Eye-Care Depth default (velvety, zero milky haze)
    }

    s.persistWhenUnfocused = Wh_GetIntSetting(L"appearance.persistWhenUnfocused") != 0;

    auto captureStr = WindhawkUtils::StringSetting::make(L"appearance.captureBehavior");
    if (wcscmp(captureStr.get(), L"show_dim") == 0) {
        s.captureMode = CaptureMode::ShowDimOnly;
    } else if (wcscmp(captureStr.get(), L"show_controls") == 0) {
        s.captureMode = CaptureMode::ShowControlsOnly;
    } else if (wcscmp(captureStr.get(), L"show_all") == 0) {
        s.captureMode = CaptureMode::ShowAll;
    } else {
        s.captureMode = CaptureMode::ExcludeAll;
    }

    s.restoreOpacityOnCapture = Wh_GetIntSetting(L"appearance.restoreOpacityOnCapture") != 0;

    s.keepTextCrisp = Wh_GetIntSetting(L"textClarity.keepTextCrisp") != 0;
    auto crispModeStr = WindhawkUtils::StringSetting::make(L"textClarity.crispMode");
    if (wcscmp(crispModeStr.get(), L"hover_focus_crisp") == 0) {
        s.crispMode = CrispTextMode::HoverFocusCrisp;
    } else if (wcscmp(crispModeStr.get(), L"smart_floor") == 0) {
        s.crispMode = CrispTextMode::SmartFloor;
    } else {
        s.crispMode = CrispTextMode::ContrastAnchor;
    }
    s.crispStrength = std::clamp(Wh_GetIntSetting(L"textClarity.crispStrength"), 20, 95);

    g_settings = s;
    g_hookOpacityMod.store(static_cast<int>(s.opacityMod), std::memory_order_relaxed);
    g_hookOpacityToggle.store(static_cast<int>(s.opacityToggle), std::memory_order_relaxed);
    g_hookPinButton.store(static_cast<int>(s.pinButton), std::memory_order_relaxed);
    g_hookDimMod.store(static_cast<int>(s.dimMod), std::memory_order_relaxed);
    g_hookDimToggle.store(static_cast<int>(s.dimToggle), std::memory_order_relaxed);
    g_hookWarmthMod.store(static_cast<int>(s.warmthMod), std::memory_order_relaxed);
    g_hookWarmthToggle.store(static_cast<int>(s.warmthToggle), std::memory_order_relaxed);
    RefreshDimBrush(g_settings.dimColor);
    RefreshWarmthBrush(g_settings.warmthColor);
}

// -----------------------------------------------------------------------------
// Per-User, Per-App Preset Persistence (Windhawk Local Storage)
// -----------------------------------------------------------------------------

std::wstring InitUserSidSuffix() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return L"";
    }

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::wstring suffix;
    if (size > 0) {
        std::vector<BYTE> buf(size);
        if (GetTokenInformation(token, TokenUser, buf.data(), size, &size)) {
            const auto* user = reinterpret_cast<const TOKEN_USER*>(buf.data());
            LPWSTR sidStr = nullptr;
            if (ConvertSidToStringSidW(user->User.Sid, &sidStr) && sidStr) {
                suffix = L"_";
                suffix += sidStr;
                LocalFree(sidStr);
            }
        }
    }
    CloseHandle(token);
    return suffix;
}

void ParsePresetMap(PCWSTR key, std::map<std::wstring, int>& outMap, int minVal, int maxVal) {
    outMap.clear();
    std::vector<wchar_t> buf(32768, L'\0');
    size_t len = Wh_GetStringValue(key, buf.data(), buf.size());
    if (len == 0) return;

    std::wstring raw(buf.data());
    size_t pos = 0;
    while (pos < raw.size()) {
        size_t semi = raw.find(L';', pos);
        if (semi == std::wstring::npos) semi = raw.size();
        std::wstring entry = raw.substr(pos, semi - pos);
        size_t eq = entry.find(L'=');
        if (eq != std::wstring::npos && eq > 0) {
            std::wstring exe = entry.substr(0, eq);
            int val = _wtoi(entry.substr(eq + 1).c_str());
            outMap[exe] = std::clamp(val, minVal, maxVal);
        }
        pos = semi + 1;
    }
}

void SerializePresetMap(PCWSTR key, const std::map<std::wstring, int>& inMap) {
    std::wstring out;
    for (const auto& [exe, val] : inMap) {
        if (!out.empty()) out += L';';
        out += exe + L'=' + std::to_wstring(val);
    }
    Wh_SetStringValue(key, out.c_str());
}

void LoadPresetsFromStorage() {
    std::wstring dimKey = L"perAppDimPresets" + g_userSidSuffix;
    std::wstring opKey = L"perAppOpacityPresets" + g_userSidSuffix;
    std::wstring warmKey = L"perAppWarmthPresets" + g_userSidSuffix;
    ParsePresetMap(dimKey.c_str(), g_appPresets, 0, 100);
    ParsePresetMap(opKey.c_str(), g_appOpacityPresets, 10, 100);
    ParsePresetMap(warmKey.c_str(), g_appWarmthPresets, 0, 100);
}

void SavePresetsToStorage() {
    std::wstring dimKey = L"perAppDimPresets" + g_userSidSuffix;
    std::wstring opKey = L"perAppOpacityPresets" + g_userSidSuffix;
    std::wstring warmKey = L"perAppWarmthPresets" + g_userSidSuffix;
    SerializePresetMap(dimKey.c_str(), g_appPresets);
    SerializePresetMap(opKey.c_str(), g_appOpacityPresets);
    SerializePresetMap(warmKey.c_str(), g_appWarmthPresets);
}

// -----------------------------------------------------------------------------
// Window & Safety Utilities
// -----------------------------------------------------------------------------

bool IsOwnOverlayWindow(HWND hwnd) {
    if (!hwnd) return false;
    if (hwnd == g_ctrlWnd || hwnd == g_toastWnd) return true;
    for (const auto& [_, st] : g_ledger) {
        if (st.overlayHwnd == hwnd || st.warmthOverlayHwnd == hwnd) return true;
    }
    return false;
}

bool IsModifierComboDown(ModCombo combo) {
    bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
    bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    bool win = ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
               ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);

    switch (combo) {
        case ModCombo::AltShift:  return alt && shift && !ctrl && !win;
        case ModCombo::CtrlShift: return ctrl && shift && !alt && !win;
        case ModCombo::CtrlAlt:      return ctrl && alt && !shift && !win;
        case ModCombo::CtrlShiftAlt: return ctrl && shift && alt && !win;
        case ModCombo::WinShift:     return win && shift && !ctrl && !alt;
        case ModCombo::Alt:       return alt && !ctrl && !shift && !win;
        case ModCombo::Ctrl:      return ctrl && !alt && !shift && !win;
        case ModCombo::Shift:     return shift && !ctrl && !alt && !win;
    }
    return false;
}

// Per-monitor fullscreen check so a fullscreen video on one display does not disable
// gestures on other monitors.
bool IsFullscreenOnTargetMonitor(HWND target, POINT pt) {
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (!hMon) return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(hMon, &mi)) return false;

    auto coversMonitor = [&](HWND hwnd) -> bool {
        if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;
        if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) != hMon) return false;
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        // Standard titled/maximized windows are not fullscreen.
        if ((style & WS_CAPTION) == WS_CAPTION) return false;
        RECT rc{};
        if (!GetWindowRect(hwnd, &rc)) return false;
        return rc.left <= mi.rcMonitor.left && rc.top <= mi.rcMonitor.top &&
               rc.right >= mi.rcMonitor.right && rc.bottom >= mi.rcMonitor.bottom;
    };

    if (coversMonitor(target)) return true;

    HWND fg = GetForegroundWindow();
    if (fg && fg != target && coversMonitor(fg)) {
        wchar_t cls[64]{};
        if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0) {
            if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0) {
                return false;
            }
        }
        return true;
    }
    return false;
}

bool IsMonitorControlAppExe(const std::wstring& exe) {
    if (exe.empty()) return false;
    return exe == L"eye-careu.exe" ||
           exe == L"eyecareu.exe" ||
           exe == L"display pilot.exe" ||
           exe == L"displaypilot.exe" ||
           exe == L"display pilot 2.exe" ||
           exe == L"displaypilot2.exe" ||
           exe == L"benqdisplaypilot.exe" ||
           exe == L"palettemasterultimate.exe" ||
           exe == L"twinkle tray.exe" ||
           exe == L"twinkletray.exe" ||
           exe == L"monitorian.exe" ||
           exe == L"displaybuddy.exe" ||
           exe == L"clickmonitorddc.exe" ||
           exe == L"f.lux.exe";
}

bool IsProtectedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || IsOwnOverlayWindow(hwnd)) return true;

    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, kDimClass) == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"Progman") == 0 ||
            wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
            wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
            return true;
        }
    }
    return false;
}

void ClearPidExeCache() {
    for (auto& [_, entry] : g_pidExeCache) {
        if (entry.process) CloseHandle(entry.process);
    }
    g_pidExeCache.clear();
}

void PruneExitedPidExeCache() {
    for (auto it = g_pidExeCache.begin(); it != g_pidExeCache.end(); ) {
        if (!it->second.process || WaitForSingleObject(it->second.process, 0) != WAIT_TIMEOUT) {
            if (it->second.process) CloseHandle(it->second.process);
            it = g_pidExeCache.erase(it);
        } else {
            ++it;
        }
    }
}

// Worker-thread cached exe-name lookup per PID with an open SYNCHRONIZE handle
// so Windows cannot reuse the PID while cached and exited processes are evicted.
std::wstring GetWindowExeName(HWND hwnd) {
    auto ledgerIt = g_ledger.find(hwnd);
    if (ledgerIt != g_ledger.end() && !ledgerIt->second.exeName.empty()) {
        return ledgerIt->second.exeName;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return L"";

    auto cacheIt = g_pidExeCache.find(pid);
    if (cacheIt != g_pidExeCache.end()) {
        if (cacheIt->second.process && WaitForSingleObject(cacheIt->second.process, 0) == WAIT_TIMEOUT) {
            return cacheIt->second.exe;
        }
        if (cacheIt->second.process) CloseHandle(cacheIt->second.process);
        g_pidExeCache.erase(cacheIt);
    }

    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid);
    if (!hProc) return L"";
    wchar_t path[MAX_PATH]{};
    DWORD size = ARRAYSIZE(path);
    std::wstring result;
    if (!QueryFullProcessImageNameW(hProc, 0, path, &size)) {
        CloseHandle(hProc);
        return L"";
    }
    const wchar_t* slash = wcsrchr(path, L'\\');
    result = slash ? (slash + 1) : path;
    for (auto& ch : result) ch = static_cast<wchar_t>(towlower(ch));

    if (g_pidExeCache.size() >= 512) {
        PruneExitedPidExeCache();
        if (g_pidExeCache.size() >= 512) {
            ClearPidExeCache();
        }
    }
    g_pidExeCache.emplace(pid, ExeCacheEntry{hProc, result});
    return result;
}

bool IsMonitorControlWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    return IsMonitorControlAppExe(GetWindowExeName(hwnd));
}

bool IsCaptureToolExe(const std::wstring& exe) {
    if (exe.empty()) return false;
    return exe == L"screenclippinghost.exe" ||
           exe == L"snippingtool.exe" ||
           exe == L"screensketch.exe" ||
           exe == L"gamebar.exe" ||
           exe == L"sharex.exe" ||
           exe == L"lightshot.exe" ||
           exe == L"picpick.exe" ||
           exe == L"greenshot.exe" ||
           exe == L"flameshot.exe";
}

bool IsWindowCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        return cloaked != 0;
    }
    return false;
}

// Distinguish active borderless capture overlays from normal titled editor/settings windows.
bool IsActiveCaptureOverlayWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd) || IsWindowCloaked(hwnd)) {
        return false;
    }
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc) || (rc.right - rc.left) < 120 || (rc.bottom - rc.top) < 120) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcsstr(cls, L"ScreenClipping") != nullptr) {
            return true;
        }
        if (!hasCaption && wcsstr(cls, L"Snipping") != nullptr) {
            return true;
        }
    }
    if (hasCaption) {
        // Normal titled Snipping Tool / ShareX editor windows are not active screen captures.
        return false;
    }
    std::wstring exe = GetWindowExeName(hwnd);
    if (exe == L"screenclippinghost.exe") return true;
    if (IsCaptureToolExe(exe)) {
        HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{sizeof(mi)};
        if (hMon && GetMonitorInfoW(hMon, &mi)) {
            int monW = mi.rcMonitor.right - mi.rcMonitor.left;
            int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
            if ((rc.right - rc.left) >= (monW * 3) / 4 && (rc.bottom - rc.top) >= (monH * 3) / 4) {
                return true;
            }
        }
    }
    return false;
}

// Capture overlays are detected directly via IsActiveCaptureOverlayWindow.

BOOL CALLBACK FindActiveCaptureEnumProc(HWND hwnd, LPARAM lParam) {
    if (IsActiveCaptureOverlayWindow(hwnd)) {
        *reinterpret_cast<bool*>(lParam) = true;
        return FALSE;
    }
    return TRUE;
}

bool IsAnyCaptureOverlayVisible() {
    HWND fg = GetForegroundWindow();
    if (fg && IsActiveCaptureOverlayWindow(fg)) return true;
    bool found = false;
    EnumWindows(FindActiveCaptureEnumProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

HWND GetEffectiveForegroundTarget() {
    HWND fg = GetForegroundWindow();
    if (fg && IsWindow(fg) && !IsProtectedWindow(fg)) {
        std::wstring exe = GetWindowExeName(fg);
        if (!IsMonitorControlAppExe(exe) && !IsActiveCaptureOverlayWindow(fg)) {
            g_lastNormalForeground = fg;
            return fg;
        }
    }
    if (g_lastNormalForeground && IsWindow(g_lastNormalForeground) &&
        IsWindowVisible(g_lastNormalForeground) && !IsIconic(g_lastNormalForeground)) {
        DWORD cloaked = 0;
        if (FAILED(DwmGetWindowAttribute(g_lastNormalForeground, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) || cloaked == 0) {
            return g_lastNormalForeground;
        }
    }
    return fg;
}

bool IsFullscreenNotificationBlocked() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        return state == QUNS_RUNNING_D3D_FULL_SCREEN ||
               state == QUNS_PRESENTATION_MODE ||
               state == QUNS_BUSY;
    }
    return false;
}

RECT GetVisualWindowRect(HWND hwnd) {
    RECT rc{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rc, sizeof(rc)))) {
        GetWindowRect(hwnd, &rc);
    }
    return rc;
}

// Hardware brightness invariant: Vision never polls or modifies DDC/CI, WMI,
// gamma ramps, or ICC profiles. Current monitor brightness is always 100%, and
// dimming applies a passive per-window alpha overlay relative to that baseline.

// Fast-order Z-order filter: cheap in-memory kernel checks run before class-name and DWM cloak IPC.
bool IsSkippableZOrderWindow(HWND hwnd) {
    if (!hwnd) return true;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return true;
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc) || rc.right <= rc.left || rc.bottom <= rc.top) return true;
    if (IsOwnOverlayWindow(hwnd) || IsProtectedWindow(hwnd)) return true;
    return IsWindowCloaked(hwnd);
}

struct ZOrderProbe {
    bool alreadyAbove = false;
    HWND insertAfter = nullptr;
};

// Single-pass Z-order check directly above target.
// When isForegroundNormal is true, target is the active non-topmost foreground window:
// Windows' foreground lock blocks non-foreground SetWindowPos(HWND_TOP) from rising above it,
// so we place overlay at the bottom of the topmost band (below Taskbar/menus/toast/pinned apps, above target).
ZOrderProbe InspectZOrderAboveTarget(HWND overlay, HWND target, bool targetTop, bool isForegroundNormal) {
    ZOrderProbe out{};
    bool wantTopBand = targetTop || isForegroundNormal;
    out.insertAfter = wantTopBand ? HWND_TOPMOST : HWND_TOP;
    HWND prev = GetWindow(target, GW_HWNDPREV);
    while (prev) {
        if (prev == overlay) {
            out.alreadyAbove = true;
            return out;
        }
        bool prevTop = (GetWindowLongPtrW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
        if (isForegroundNormal) {
            if (prevTop) {
                // First topmost window above the normal band: insert overlay right beneath it
                // so menus, Taskbar, Toast HUD, and pinned windows always stay above the dim overlay.
                if (IsWindowVisible(prev) && !IsIconic(prev) && !IsWindowCloaked(prev)) {
                    out.insertAfter = prev;
                    return out;
                }
            }
            prev = GetWindow(prev, GW_HWNDPREV);
            continue;
        }
        if (!targetTop && prevTop) {
            // Reached the topmost band boundary: only use HWND_TOP if target itself is foreground.
            HWND fg = GetForegroundWindow();
            if (fg && fg != target && fg != overlay && !IsOwnOverlayWindow(fg)) {
                out.insertAfter = fg;
            } else {
                out.insertAfter = HWND_TOP;
            }
            return out;
        }
        if (IsSkippableZOrderWindow(prev)) {
            prev = GetWindow(prev, GW_HWNDPREV);
            continue;
        }
        if (targetTop && !prevTop) {
            out.insertAfter = HWND_TOPMOST;
            return out;
        }
        out.insertAfter = prev;
        return out;
    }
    return out;
}

// Retry walking up Z-order if SetWindowPos rejects an elevated/higher-ZBID/closed insertAfter handle.
// For unfocused background targets (wantTopBand == false), NEVER fall back to HWND_TOP so the
// background window's overlay can never float on top of the active foreground app.
bool SetOverlayPosWithFallback(HWND overlay, HWND target, HWND initialInsertAfter, bool wantTopBand,
                               int x, int y, int w, int h, UINT flags) {
    if (initialInsertAfter && initialInsertAfter != HWND_TOP &&
        SetWindowPos(overlay, initialInsertAfter, x, y, w, h, flags)) {
        return true;
    }
    if (initialInsertAfter && initialInsertAfter != HWND_TOP &&
        initialInsertAfter != HWND_TOPMOST && initialInsertAfter != HWND_NOTOPMOST) {
        HWND cur = GetWindow(initialInsertAfter, GW_HWNDPREV);
        for (int hops = 0; cur && hops < 16; ++hops, cur = GetWindow(cur, GW_HWNDPREV)) {
            bool curTop = (GetWindowLongPtrW(cur, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
            if (!wantTopBand && curTop) break;
            if (wantTopBand && !curTop) continue;
            if (IsSkippableZOrderWindow(cur)) continue;
            if (SetWindowPos(overlay, cur, x, y, w, h, flags)) {
                return true;
            }
        }
    }
    if (wantTopBand) {
        return SetWindowPos(overlay, HWND_TOPMOST, x, y, w, h, flags) != FALSE;
    }
    // Background target fallback: try anchoring strictly behind the active foreground window.
    HWND fg = GetForegroundWindow();
    if (fg && fg != target && fg != overlay && !IsOwnOverlayWindow(fg)) {
        if (SetWindowPos(overlay, fg, x, y, w, h, flags)) {
            return true;
        }
        // Final safety net: hide overlay rather than leaking it on top of the foreground app.
        if (IsWindowVisible(overlay)) ShowWindow(overlay, SW_HIDE);
        return false;
    }
    return SetWindowPos(overlay, HWND_TOP, x, y, w, h, flags) != FALSE;
}

void UpdateActiveOverlayCount() {
    int activeOverlays = 0;
    bool needWatchdog = false;
    for (const auto& [tHwnd, st] : g_ledger) {
        if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
            ++activeOverlays;
            needWatchdog = true;
        }
        if (st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd)) {
            ++activeOverlays;
            needWatchdog = true;
        }
        if (!needWatchdog && (st.dimActive || st.warmthActive || st.opacityPct < 100 || st.pendingTopmostSync)) {
            needWatchdog = true;
        }
    }
    g_activeOverlayCount.store(activeOverlays, std::memory_order_relaxed);
    if (g_ctrlWnd) {
        if (needWatchdog && !g_watchdogActive) {
            SetTimer(g_ctrlWnd, TIMER_LEDGER_WATCHDOG, 500, nullptr);
            g_watchdogActive = true;
        } else if (!needWatchdog && g_watchdogActive) {
            KillTimer(g_ctrlWnd, TIMER_LEDGER_WATCHDOG);
            g_watchdogActive = false;
        }
    }
}

// -----------------------------------------------------------------------------
// Dim Overlay Management
// -----------------------------------------------------------------------------

DWORD GetDimOverlayAffinity() {
    return (g_settings.captureMode == CaptureMode::ShowDimOnly ||
            g_settings.captureMode == CaptureMode::ShowAll)
        ? WDA_NONE
        : WDA_EXCLUDEFROMCAPTURE;
}

DWORD GetHudAffinity() {
    bool showHud = (g_settings.captureMode == CaptureMode::ShowControlsOnly ||
                    g_settings.captureMode == CaptureMode::ShowAll);
    return showHud ? WDA_NONE : WDA_EXCLUDEFROMCAPTURE;
}

bool ShouldExcludeOpacityDuringCapture() {
    if (!g_settings.restoreOpacityOnCapture) return false;
    return (g_settings.captureMode == CaptureMode::ExcludeAll ||
            g_settings.captureMode == CaptureMode::ShowControlsOnly);
}

// Dim overlays & Toast HUD use WDA_EXCLUDEFROMCAPTURE natively in DWM; capture scanning is only needed for opacity restore.
bool NeedsCaptureSessionTracking() {
    if (!ShouldExcludeOpacityDuringCapture()) return false;
    for (const auto& [_, st] : g_ledger) {
        if (st.opacityPct < 100) return true;
    }
    return false;
}


bool ShouldShowDimOverlay(const WindowState& st) {
    if (st.dimActive && st.dimBrightness < 100) return true;
    if (g_settings.keepTextCrisp &&
        g_settings.crispMode == CrispTextMode::ContrastAnchor &&
        st.opacityPct < 100) {
        return true;
    }
    return false;
}

BYTE ComputeOverlayAlpha(const WindowState& st) {
    double dimAlpha = 0.0;
    if (st.dimActive && st.dimBrightness < 100) {
        int effBrightness = std::clamp(st.dimBrightness, 0, 100);
        if (g_settings.keepTextCrisp) {
            if (g_settings.crispMode == CrispTextMode::SmartFloor) {
                int minBrightFloor = std::clamp(100 - g_settings.crispStrength, 25, 75);
                effBrightness = std::max(effBrightness, minBrightFloor);
            } else if (g_settings.crispMode == CrispTextMode::HoverFocusCrisp) {
                HWND effFg = GetEffectiveForegroundTarget();
                if (st.target == effFg) {
                    int lift = (100 - effBrightness) * (g_settings.crispStrength / 2) / 100;
                    effBrightness = std::min(100, effBrightness + lift);
                }
            }
        }
        double t = (100.0 - effBrightness) / 100.0;
        // Single built-in gentle perceptual curve (soft at low steps, smooth deep roll-off).
        double effectiveDimRatio = std::pow(t, 1.35);
        double maxAlpha = (g_settings.dimMaxAlphaPercent / 100.0) * 255.0;
        if (g_settings.keepTextCrisp && g_settings.crispMode == CrispTextMode::ContrastAnchor) {
            double clarityScale = 1.0 - (g_settings.crispStrength / 220.0);
            maxAlpha *= std::clamp(clarityScale, 0.55, 0.95);
        }
        dimAlpha = effectiveDimRatio * maxAlpha;
    }

    if (g_settings.keepTextCrisp &&
        g_settings.crispMode == CrispTextMode::ContrastAnchor &&
        st.opacityPct < 100) {
        double transRatio = (100.0 - st.opacityPct) / 100.0;
        double anchorAlpha = transRatio * (g_settings.crispStrength / 100.0) * 115.0;
        dimAlpha = std::max(dimAlpha, anchorAlpha);
    }

    int alpha = static_cast<int>(std::lround(dimAlpha));
    return static_cast<BYTE>(std::clamp(alpha, 0, 242));
}

bool ResolveTargetTopmost(WindowState& st, bool& outInAsyncBand) {
    bool actualTop = (GetWindowLongPtrW(st.target, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (st.pendingTopmostSync) {
        if (actualTop == st.desiredTopmost || GetTickCount64() > st.pendingTopmostExpireTick) {
            st.pendingTopmostSync = false;
        }
    }
    outInAsyncBand = st.pendingTopmostSync && (actualTop != st.desiredTopmost);
    return st.pendingTopmostSync ? st.desiredTopmost : actualTop;
}

void PositionOverlayAboveTarget(WindowState& st, bool forceZOrder) {
    HWND overlay = st.overlayHwnd;
    HWND target = st.target;
    if (!overlay || !IsWindow(overlay) || !target || !IsWindow(target)) return;

    bool hideForFocus = false;
    if (!g_settings.persistWhenUnfocused) {
        HWND effFg = GetEffectiveForegroundTarget();
        hideForFocus = (target != effFg);
    }
    if (IsIconic(target) || !IsWindowVisible(target) || IsWindowCloaked(target) || hideForFocus) {
        if (IsWindowVisible(overlay)) ShowWindow(overlay, SW_HIDE);
        SetRectEmpty(&st.lastOverlayRect);
        return;
    }

    RECT rc{};
    if (st.isMoveSizing && st.hasDragInsets && GetWindowRect(target, &rc)) {
        // Use cached DWM border insets during live drag/resize to eliminate 1-frame DWM IPC lag.
        rc.left += st.dragInsets.left;
        rc.top += st.dragInsets.top;
        rc.right += st.dragInsets.right;
        rc.bottom += st.dragInsets.bottom;
    } else {
        rc = GetVisualWindowRect(target);
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    bool visible = IsWindowVisible(overlay) != 0;
    bool prevValid = !IsRectEmpty(&st.lastOverlayRect);
    int oldW = prevValid ? (st.lastOverlayRect.right - st.lastOverlayRect.left) : 0;
    int oldH = prevValid ? (st.lastOverlayRect.bottom - st.lastOverlayRect.top) : 0;
    bool posChanged = !prevValid || rc.left != st.lastOverlayRect.left || rc.top != st.lastOverlayRect.top;
    bool sizeChanged = !prevValid || w != oldW || h != oldH;
    bool rectChanged = posChanged || sizeChanged;

    // Live drag/resize fast-path: skip Z-order walk and DWM corner calls for instant ~120Hz tracking.
    if (st.isMoveSizing && visible && !forceZOrder) {
        if (!rectChanged) return;
        UINT fastFlags = SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOZORDER;
        if (!posChanged) fastFlags |= SWP_NOMOVE;
        if (!sizeChanged && st.overlayPainted) {
            fastFlags |= SWP_NOSIZE | SWP_NOREDRAW;
        } else if (!sizeChanged) {
            fastFlags |= SWP_NOSIZE;
        }
        if (SetWindowPos(overlay, nullptr, rc.left, rc.top, w, h, fastFlags)) {
            st.lastOverlayRect = rc;
            if (sizeChanged || !st.overlayPainted) {
                if (!st.overlayPainted) InvalidateRect(overlay, nullptr, FALSE);
                UpdateWindow(overlay);
                st.overlayPainted = true;
            }
        }
        return;
    }

    bool inAsyncBandTransition = false;
    bool targetTop = ResolveTargetTopmost(st, inAsyncBandTransition);
    // Active non-topmost foreground targets use bottom-of-topmost lock so Windows' foreground lock
    // never pushes the dim overlay behind the active window (and clicks never cause bright flashes).
    bool isForegroundNormal = (!targetTop && !inAsyncBandTransition && target == GetForegroundWindow());
    bool desiredOverlayTop = targetTop || isForegroundNormal;
    bool overlayTop = (GetWindowLongPtrW(overlay, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    bool bandMismatch = (desiredOverlayTop != overlayTop);

    ZOrderProbe probe{};
    bool zOrderOk = false;
    if (!bandMismatch && !inAsyncBandTransition && (forceZOrder || rectChanged || !visible)) {
        probe = InspectZOrderAboveTarget(overlay, target, targetTop, isForegroundNormal);
        zOrderOk = probe.alreadyAbove;
    }

    if (!rectChanged && visible && (zOrderOk || (!forceZOrder && !bandMismatch))) {
        return;
    }

    // Only switch to square corners when maximized (avoid corner-pop flicker during moves/resizes).
    DWORD cornerPref = IsZoomed(target) ? 1 /*DWMWCP_DONOTROUND*/ : 2 /*DWMWCP_ROUND*/;
    if (cornerPref != st.lastCornerPref) {
        st.lastCornerPref = cornerPref;
        DwmSetWindowAttribute(overlay, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
    }

    if (bandMismatch) {
        SetWindowPos(overlay, desiredOverlayTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOREDRAW);
        if (!inAsyncBandTransition) {
            probe = InspectZOrderAboveTarget(overlay, target, targetTop, isForegroundNormal);
            zOrderOk = probe.alreadyAbove;
        }
    }

    UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (!visible) flags |= SWP_SHOWWINDOW;
    if (!posChanged) flags |= SWP_NOMOVE;
    if (!sizeChanged && visible && st.overlayPainted) {
        flags |= SWP_NOSIZE | SWP_NOREDRAW;
    } else if (!sizeChanged) {
        flags |= SWP_NOSIZE;
    }

    bool moved = false;
    if (zOrderOk) {
        flags |= SWP_NOZORDER;
        moved = SetWindowPos(overlay, nullptr, rc.left, rc.top, w, h, flags) != FALSE;
    } else if (inAsyncBandTransition) {
        // Target has not yet completed SWP_ASYNCWINDOWPOS; keep overlay in desired band without walking stale Z-order.
        moved = SetWindowPos(overlay, desiredOverlayTop ? HWND_TOPMOST : HWND_NOTOPMOST, rc.left, rc.top, w, h, flags) != FALSE;
    } else {
        // Place directly above target (bottom of topmost band for foreground normal target, or strictly behind active window).
        moved = SetOverlayPosWithFallback(overlay, target, probe.insertAfter, desiredOverlayTop, rc.left, rc.top, w, h, flags);
    }

    if (moved) {
        st.lastOverlayRect = rc;
        if (sizeChanged || !visible || !st.overlayPainted) {
            // Guarantee full paint on frame 0 and synchronous dirty-strip paint during resize floods.
            if (!st.overlayPainted) {
                InvalidateRect(overlay, nullptr, FALSE);
            }
            UpdateWindow(overlay);
            st.overlayPainted = true;
        }
    }
}

void ApplyOverlayAlphaIfChanged(WindowState& st, BYTE alpha) {
    if (!st.overlayHwnd || !IsWindow(st.overlayHwnd)) return;
    if (!st.alphaApplied || st.lastAppliedAlpha != alpha) {
        SetLayeredWindowAttributes(st.overlayHwnd, 0, alpha, LWA_ALPHA);
        st.lastAppliedAlpha = alpha;
        st.alphaApplied = true;
    }
}

void SyncDimOverlay(WindowState& st, bool smoothAlpha = false, float durationMs = 110.0f) {
    if (!ShouldShowDimOverlay(st)) {
        if (smoothAlpha && st.overlayHwnd && IsWindow(st.overlayHwnd) &&
            IsWindowVisible(st.overlayHwnd) && st.animCurrentAlpha > 0.5f) {
            st.animStartAlpha = st.animCurrentAlpha;
            st.animTargetAlpha = 0.0f;
            st.animDurationMs = durationMs;
            QueryPerformanceCounter(&st.animStartTick);
            st.alphaAnimActive = true;
            st.destroyWhenAlphaZero = true;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_DIM_ANIM, 8, nullptr);
            return;
        }
        if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
            DestroyWindow(st.overlayHwnd);
        }
        st.overlayHwnd = nullptr;
        st.alphaApplied = false;
        st.animStartAlpha = 0.0f;
        st.animCurrentAlpha = 0.0f;
        st.animTargetAlpha = 0.0f;
        st.alphaAnimActive = false;
        st.destroyWhenAlphaZero = false;
        st.overlayPainted = false;
        SetRectEmpty(&st.lastOverlayRect);
        st.lastCornerPref = 0;
        UpdateActiveOverlayCount();
        return;
    }

    st.destroyWhenAlphaZero = false;
    bool newlyCreated = false;
    if (!st.overlayHwnd || !IsWindow(st.overlayHwnd)) {
        RECT rc = GetVisualWindowRect(st.target);
        // Unowned overlay avoids cross-thread input attachment and hung-app deadlocks.
        st.overlayHwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
            kDimClass, L"", WS_POPUP,
            rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!st.overlayHwnd) return;
        SetWindowDisplayAffinity(st.overlayHwnd, GetDimOverlayAffinity());
        DWORD cornerPref = IsZoomed(st.target) ? 1 /*DWMWCP_DONOTROUND*/ : 2 /*DWMWCP_ROUND*/;
        st.lastCornerPref = cornerPref;
        DwmSetWindowAttribute(st.overlayHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
        SetRectEmpty(&st.lastOverlayRect);
        st.alphaApplied = false;
        st.animCurrentAlpha = 0.0f;
        st.overlayPainted = false;
        newlyCreated = true;
        UpdateActiveOverlayCount();
    }

    BYTE targetAlpha = ComputeOverlayAlpha(st);
    if (smoothAlpha) {
        if (newlyCreated) {
            // Start at alpha 0 on frame 0 so the overlay fades in cleanly with zero dark flash.
            ApplyOverlayAlphaIfChanged(st, 0);
            PositionOverlayAboveTarget(st, true);
        } else if (!IsWindowVisible(st.overlayHwnd)) {
            PositionOverlayAboveTarget(st, true);
        }
        float targetF = static_cast<float>(targetAlpha);
        if (std::fabs(st.animCurrentAlpha - targetF) < 0.5f) {
            st.animCurrentAlpha = targetF;
            st.animTargetAlpha = targetF;
            st.alphaAnimActive = false;
            ApplyOverlayAlphaIfChanged(st, targetAlpha);
        } else {
            st.animStartAlpha = st.animCurrentAlpha;
            st.animTargetAlpha = targetF;
            st.animDurationMs = durationMs;
            QueryPerformanceCounter(&st.animStartTick);
            st.alphaAnimActive = true;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_DIM_ANIM, 8, nullptr);
        }
    } else {
        st.alphaAnimActive = false;
        st.animCurrentAlpha = static_cast<float>(targetAlpha);
        st.animTargetAlpha = static_cast<float>(targetAlpha);
        ApplyOverlayAlphaIfChanged(st, targetAlpha);
        PositionOverlayAboveTarget(st, true);
    }
}

inline bool ShouldShowWarmthOverlay(const WindowState& st) {
    return st.warmthActive && st.warmthPct > 0;
}

inline BYTE ComputeWarmthAlpha(const WindowState& st) {
    if (!st.warmthActive || st.warmthPct <= 0) return 0;
    double ratio = std::clamp(st.warmthPct, 0, 100) / 100.0;
    // Unified perceptual curve (pow 1.35) matching Dim & Opacity for silky low-step control.
    double curved = std::pow(ratio, 1.35);
    double maxAlpha = (std::clamp(g_settings.warmthMaxAlphaPercent, 10, 80) / 100.0) * 255.0;
    int alpha = static_cast<int>(std::lround(curved * maxAlpha));
    return static_cast<BYTE>(std::clamp(alpha, 0, 204));
}

void ApplyWarmthAlphaIfChanged(WindowState& st, BYTE alpha) {
    if (!st.warmthOverlayHwnd || !IsWindow(st.warmthOverlayHwnd)) return;
    if (!st.warmthAlphaApplied || st.warmthLastAppliedAlpha != alpha) {
        SetLayeredWindowAttributes(st.warmthOverlayHwnd, 0, alpha, LWA_ALPHA);
        st.warmthLastAppliedAlpha = alpha;
        st.warmthAlphaApplied = true;
    }
}

void PositionWarmthOverlayAboveTarget(WindowState& st, bool forceZOrder) {
    HWND overlay = st.warmthOverlayHwnd;
    HWND target = st.target;
    if (!overlay || !IsWindow(overlay) || !target || !IsWindow(target)) return;

    bool hideForFocus = false;
    if (!g_settings.persistWhenUnfocused) {
        HWND effFg = GetEffectiveForegroundTarget();
        hideForFocus = (target != effFg);
    }
    if (IsIconic(target) || !IsWindowVisible(target) || IsWindowCloaked(target) || hideForFocus) {
        if (IsWindowVisible(overlay)) ShowWindow(overlay, SW_HIDE);
        SetRectEmpty(&st.warmthLastRect);
        return;
    }

    RECT rc{};
    if (st.isMoveSizing && st.hasDragInsets && GetWindowRect(target, &rc)) {
        rc.left += st.dragInsets.left;
        rc.top += st.dragInsets.top;
        rc.right += st.dragInsets.right;
        rc.bottom += st.dragInsets.bottom;
    } else {
        rc = GetVisualWindowRect(target);
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    bool visible = IsWindowVisible(overlay) != 0;
    bool prevValid = !IsRectEmpty(&st.warmthLastRect);
    int oldW = prevValid ? (st.warmthLastRect.right - st.warmthLastRect.left) : 0;
    int oldH = prevValid ? (st.warmthLastRect.bottom - st.warmthLastRect.top) : 0;
    bool posChanged = !prevValid || rc.left != st.warmthLastRect.left || rc.top != st.warmthLastRect.top;
    bool sizeChanged = !prevValid || w != oldW || h != oldH;
    bool rectChanged = posChanged || sizeChanged;

    if (st.isMoveSizing && visible && !forceZOrder) {
        if (!rectChanged) return;
        UINT fastFlags = SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOZORDER;
        if (!posChanged) fastFlags |= SWP_NOMOVE;
        if (!sizeChanged && st.warmthPainted) {
            fastFlags |= SWP_NOSIZE | SWP_NOREDRAW;
        } else if (!sizeChanged) {
            fastFlags |= SWP_NOSIZE;
        }
        if (SetWindowPos(overlay, nullptr, rc.left, rc.top, w, h, fastFlags)) {
            st.warmthLastRect = rc;
            if (sizeChanged || !st.warmthPainted) {
                if (!st.warmthPainted) InvalidateRect(overlay, nullptr, FALSE);
                UpdateWindow(overlay);
                st.warmthPainted = true;
            }
        }
        return;
    }

    // Deterministic stack order: target < overlayHwnd (Dim, if visible) < warmthOverlayHwnd (Warmth) < g_toastWnd.
    HWND anchorHwnd = (st.overlayHwnd && IsWindow(st.overlayHwnd) && IsWindowVisible(st.overlayHwnd))
        ? st.overlayHwnd
        : target;

    bool inAsyncBandTransition = false;
    bool targetTop = ResolveTargetTopmost(st, inAsyncBandTransition);
    bool isForegroundNormal = (!targetTop && !inAsyncBandTransition && target == GetForegroundWindow());
    bool desiredOverlayTop = targetTop || isForegroundNormal;
    bool overlayTop = (GetWindowLongPtrW(overlay, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    bool bandMismatch = (desiredOverlayTop != overlayTop);

    ZOrderProbe probe{};
    bool zOrderOk = false;
    if (!bandMismatch && !inAsyncBandTransition && (forceZOrder || rectChanged || !visible)) {
        probe = InspectZOrderAboveTarget(overlay, anchorHwnd, targetTop, isForegroundNormal);
        zOrderOk = probe.alreadyAbove;
    }

    if (!rectChanged && visible && (zOrderOk || (!forceZOrder && !bandMismatch))) {
        return;
    }

    DWORD cornerPref = IsZoomed(target) ? 1 /*DWMWCP_DONOTROUND*/ : 2 /*DWMWCP_ROUND*/;
    if (cornerPref != st.warmthLastCornerPref) {
        st.warmthLastCornerPref = cornerPref;
        DwmSetWindowAttribute(overlay, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
    }

    if (bandMismatch) {
        SetWindowPos(overlay, desiredOverlayTop ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOREDRAW);
        if (!inAsyncBandTransition) {
            probe = InspectZOrderAboveTarget(overlay, anchorHwnd, targetTop, isForegroundNormal);
            zOrderOk = probe.alreadyAbove;
        }
    }

    UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (!visible) flags |= SWP_SHOWWINDOW;
    if (!posChanged) flags |= SWP_NOMOVE;
    if (!sizeChanged && visible && st.warmthPainted) {
        flags |= SWP_NOSIZE | SWP_NOREDRAW;
    } else if (!sizeChanged) {
        flags |= SWP_NOSIZE;
    }

    bool moved = false;
    if (zOrderOk) {
        flags |= SWP_NOZORDER;
        moved = SetWindowPos(overlay, nullptr, rc.left, rc.top, w, h, flags) != FALSE;
    } else if (inAsyncBandTransition) {
        moved = SetWindowPos(overlay, desiredOverlayTop ? HWND_TOPMOST : HWND_NOTOPMOST, rc.left, rc.top, w, h, flags) != FALSE;
    } else {
        moved = SetOverlayPosWithFallback(overlay, target, probe.insertAfter, desiredOverlayTop, rc.left, rc.top, w, h, flags);
    }

    if (moved) {
        st.warmthLastRect = rc;
        if (sizeChanged || !visible || !st.warmthPainted) {
            if (!st.warmthPainted) InvalidateRect(overlay, nullptr, FALSE);
            UpdateWindow(overlay);
            st.warmthPainted = true;
        }
    }
}

void SyncWarmthOverlay(WindowState& st, bool smoothAlpha = false, float durationMs = 220.0f) {
    if (!ShouldShowWarmthOverlay(st)) {
        if (smoothAlpha && st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd) &&
            IsWindowVisible(st.warmthOverlayHwnd) && st.warmthAnimCurrentAlpha > 0.5f) {
            st.warmthAnimStartAlpha = st.warmthAnimCurrentAlpha;
            st.warmthAnimTargetAlpha = 0.0f;
            st.warmthAnimDurationMs = durationMs;
            QueryPerformanceCounter(&st.warmthAnimStartTick);
            st.warmthAlphaAnimActive = true;
            st.warmthDestroyWhenZero = true;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_DIM_ANIM, 8, nullptr);
            return;
        }
        if (st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd)) {
            DestroyWindow(st.warmthOverlayHwnd);
        }
        st.warmthOverlayHwnd = nullptr;
        st.warmthAlphaApplied = false;
        st.warmthAnimStartAlpha = 0.0f;
        st.warmthAnimCurrentAlpha = 0.0f;
        st.warmthAnimTargetAlpha = 0.0f;
        st.warmthAlphaAnimActive = false;
        st.warmthDestroyWhenZero = false;
        st.warmthPainted = false;
        SetRectEmpty(&st.warmthLastRect);
        st.warmthLastCornerPref = 0;
        UpdateActiveOverlayCount();
        return;
    }

    st.warmthDestroyWhenZero = false;
    bool newlyCreated = false;
    if (!st.warmthOverlayHwnd || !IsWindow(st.warmthOverlayHwnd)) {
        RECT rc = GetVisualWindowRect(st.target);
        st.warmthOverlayHwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
            kWarmthClass, L"", WS_POPUP,
            rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!st.warmthOverlayHwnd) return;
        SetWindowDisplayAffinity(st.warmthOverlayHwnd, GetDimOverlayAffinity());
        DWORD cornerPref = IsZoomed(st.target) ? 1 /*DWMWCP_DONOTROUND*/ : 2 /*DWMWCP_ROUND*/;
        st.warmthLastCornerPref = cornerPref;
        DwmSetWindowAttribute(st.warmthOverlayHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
        SetRectEmpty(&st.warmthLastRect);
        st.warmthAlphaApplied = false;
        st.warmthAnimCurrentAlpha = 0.0f;
        st.warmthPainted = false;
        newlyCreated = true;
        UpdateActiveOverlayCount();
    }

    BYTE targetAlpha = ComputeWarmthAlpha(st);
    if (smoothAlpha) {
        if (newlyCreated) {
            ApplyWarmthAlphaIfChanged(st, 0);
            PositionWarmthOverlayAboveTarget(st, true);
        } else if (!IsWindowVisible(st.warmthOverlayHwnd)) {
            PositionWarmthOverlayAboveTarget(st, true);
        }
        float targetF = static_cast<float>(targetAlpha);
        if (std::fabs(st.warmthAnimCurrentAlpha - targetF) < 0.5f) {
            st.warmthAnimCurrentAlpha = targetF;
            st.warmthAnimTargetAlpha = targetF;
            st.warmthAlphaAnimActive = false;
            ApplyWarmthAlphaIfChanged(st, targetAlpha);
        } else {
            st.warmthAnimStartAlpha = st.warmthAnimCurrentAlpha;
            st.warmthAnimTargetAlpha = targetF;
            st.warmthAnimDurationMs = durationMs;
            QueryPerformanceCounter(&st.warmthAnimStartTick);
            st.warmthAlphaAnimActive = true;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_DIM_ANIM, 8, nullptr);
        }
    } else {
        st.warmthAlphaAnimActive = false;
        st.warmthAnimCurrentAlpha = static_cast<float>(targetAlpha);
        st.warmthAnimTargetAlpha = static_cast<float>(targetAlpha);
        ApplyWarmthAlphaIfChanged(st, targetAlpha);
        PositionWarmthOverlayAboveTarget(st, true);
    }
}

void TickDimOverlayAnimations() {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    bool anyActive = false;
    bool reapedOverlay = false;

    for (auto& [_, st] : g_ledger) {
        if (st.alphaAnimActive) {
            if (!st.overlayHwnd || !IsWindow(st.overlayHwnd)) {
                st.alphaAnimActive = false;
                st.destroyWhenAlphaZero = false;
            } else {
                float elapsedMs = static_cast<float>((now.QuadPart - st.animStartTick.QuadPart) * 1000.0 / g_qpcFreq.QuadPart);
                float t = std::clamp(elapsedMs / std::max(1.0f, st.animDurationMs), 0.0f, 1.0f);
                float s = CinematicSCurve(t);
                st.animCurrentAlpha = st.animStartAlpha + (st.animTargetAlpha - st.animStartAlpha) * s;
                BYTE nextAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(st.animCurrentAlpha)), 0, 242));
                ApplyOverlayAlphaIfChanged(st, nextAlpha);

                if (t >= 1.0f) {
                    st.animCurrentAlpha = st.animTargetAlpha;
                    st.alphaAnimActive = false;
                    if (st.destroyWhenAlphaZero && !ShouldShowDimOverlay(st)) {
                        DestroyWindow(st.overlayHwnd);
                        st.overlayHwnd = nullptr;
                        st.alphaApplied = false;
                        st.overlayPainted = false;
                        st.destroyWhenAlphaZero = false;
                        SetRectEmpty(&st.lastOverlayRect);
                        st.lastCornerPref = 0;
                        reapedOverlay = true;
                    }
                } else {
                    anyActive = true;
                }
            }
        }

        if (st.warmthAlphaAnimActive) {
            if (!st.warmthOverlayHwnd || !IsWindow(st.warmthOverlayHwnd)) {
                st.warmthAlphaAnimActive = false;
                st.warmthDestroyWhenZero = false;
            } else {
                float elapsedMs = static_cast<float>((now.QuadPart - st.warmthAnimStartTick.QuadPart) * 1000.0 / g_qpcFreq.QuadPart);
                float t = std::clamp(elapsedMs / std::max(1.0f, st.warmthAnimDurationMs), 0.0f, 1.0f);
                float s = CinematicSCurve(t);
                st.warmthAnimCurrentAlpha = st.warmthAnimStartAlpha + (st.warmthAnimTargetAlpha - st.warmthAnimStartAlpha) * s;
                BYTE nextAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(st.warmthAnimCurrentAlpha)), 0, 217));
                ApplyWarmthAlphaIfChanged(st, nextAlpha);

                if (t >= 1.0f) {
                    st.warmthAnimCurrentAlpha = st.warmthAnimTargetAlpha;
                    st.warmthAlphaAnimActive = false;
                    if (st.warmthDestroyWhenZero && !ShouldShowWarmthOverlay(st)) {
                        DestroyWindow(st.warmthOverlayHwnd);
                        st.warmthOverlayHwnd = nullptr;
                        st.warmthAlphaApplied = false;
                        st.warmthPainted = false;
                        st.warmthDestroyWhenZero = false;
                        SetRectEmpty(&st.warmthLastRect);
                        st.warmthLastCornerPref = 0;
                        reapedOverlay = true;
                    }
                } else {
                    anyActive = true;
                }
            }
        }
    }

    if (reapedOverlay) {
        UpdateActiveOverlayCount();
    }
    if (!anyActive && g_ctrlWnd) {
        KillTimer(g_ctrlWnd, TIMER_DIM_ANIM);
    }
}

// -----------------------------------------------------------------------------
// Ledger & Cleanup
// -----------------------------------------------------------------------------

WindowState& GetOrCreateLedgerEntry(HWND target) {
    auto it = g_ledger.find(target);
    if (it != g_ledger.end()) return it->second;

    WindowState st;
    st.target = target;
    st.exeName = GetWindowExeName(target);
    LONG_PTR ex = GetWindowLongPtrW(target, GWL_EXSTYLE);
    st.wasTopmost = (ex & WS_EX_TOPMOST) != 0;
    if ((ex & WS_EX_LAYERED) != 0) {
        st.hadLayered = true;
        BYTE a = 255;
        COLORREF crKey = 0;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(target, &crKey, &a, &flags)) {
            st.origAlpha = a;
            st.origColorKey = crKey;
            st.origLayeredFlags = flags;
            if ((flags & LWA_ALPHA) != 0) {
                st.currentAlpha = a;
                st.opacityPct = std::clamp(static_cast<int>(std::lround((a / 255.0) * 100.0)), 10, 100);
            }
        } else {
            // UpdateLayeredWindow (per-pixel alpha) — never call SetLayeredWindowAttributes on it.
            st.isPerPixelLayered = true;
        }
    }
    auto [inserted, _] = g_ledger.emplace(target, std::move(st));
    UpdateActiveOverlayCount();
    return inserted->second;
}

void RestoreWindowState(WindowState& st) {
    if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
        DestroyWindow(st.overlayHwnd);
    }
    st.overlayHwnd = nullptr;
    st.dimActive = false;
    if (st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd)) {
        DestroyWindow(st.warmthOverlayHwnd);
    }
    st.warmthOverlayHwnd = nullptr;
    st.warmthActive = false;

    if (st.target && IsWindow(st.target) && !IsHungAppWindow(st.target)) {
        if (!st.isPerPixelLayered) {
            if (st.addedLayered) {
                LONG_PTR ex = GetWindowLongPtrW(st.target, GWL_EXSTYLE);
                if ((ex & WS_EX_LAYERED) != 0) {
                    SetLayeredWindowAttributes(st.target, 0, 255, LWA_ALPHA);
                    SetWindowLongPtrW(st.target, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
                }
            } else if (st.hadLayered && st.currentAlpha != st.origAlpha) {
                SetLayeredWindowAttributes(st.target, st.origColorKey, st.origAlpha,
                                           st.origLayeredFlags ? st.origLayeredFlags : LWA_ALPHA);
            }
        }
        if (st.pinnedByMod && !st.wasTopmost) {
            SetWindowPos(st.target, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        }
    }
}

void RestoreAllWindows() {
    for (auto& [hwnd, st] : g_ledger) {
        RestoreWindowState(st);
    }
    g_ledger.clear();
    UpdateActiveOverlayCount();
    if (g_toastWnd) ShowWindow(g_toastWnd, SW_HIDE);
    g_toast.active = false;
    g_toast.phase = ToastState::Phase::Hidden;
    g_toast.windowShown = false;
    g_toast.alphaInitialized = false;
    g_toast.barAnimActive = false;
    g_toast.pulseActive = false;
    g_toast.thumbPulse = 0.0f;
    g_moveSizeTarget = nullptr;
}

UINT GetTargetDpi(HWND target) {
    UINT dpi = (target && IsWindow(target)) ? GetDpiForWindow(target) : 96;
    return dpi ? dpi : 96;
}

// -----------------------------------------------------------------------------
// Acrylic Frosted Action Toast HUD (translucent-taskmgr style + 1.5s Hold + Smooth Fade)
// -----------------------------------------------------------------------------

void ApplyToastAcrylicBackdrop(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    BOOL darkMode = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof(darkMode));
    DWORD cornerPref = 2; // DWMWCP_ROUND
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));
    MARGINS m{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(hwnd, &m);
    DWORD backdrop = 3; // DWMSBT_TRANSIENTWINDOW (Acrylic)
    DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));

    // Also apply AccentPolicy ACCENT_ENABLE_ACRYLICBLURBEHIND so acrylic stays frosted even when WS_EX_NOACTIVATE.
    struct ACCENT_POLICY {
        int AccentState;
        int AccentFlags;
        DWORD GradientColor;
        int AnimationId;
    };
    struct WINDOWCOMPOSITIONATTRIBDATA {
        int Attrib;
        void* pvData;
        size_t cbData;
    };
    using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        auto pSetWCA = reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(hUser32, "SetWindowCompositionAttribute"));
        if (pSetWCA) {
            // ABGR: 0xAA161412 = refined dark frosted acrylic translucent tint
            ACCENT_POLICY policy{4 /*ACCENT_ENABLE_ACRYLICBLURBEHIND*/, 2, 0xAA161412, 0};
            WINDOWCOMPOSITIONATTRIBDATA data{19 /*WCA_ACCENT_POLICY*/, &policy, sizeof(policy)};
            pSetWCA(hwnd, &data);
        }
    }
}

void PaintToastSurface(HDC hdc, int w, int h) {
    UINT dpi = g_toast.dpi ? g_toast.dpi : 96;
    if (!g_toastDib.Ensure(hdc, w, h)) return;

    Gdiplus::Graphics g(g_toastDib.memDC);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    // Clear to transparent 0x00000000 so DWM Acrylic frosted backdrop shines through cleanly.
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    // Subtle 1px Fluent Depth top highlight along the rounded glass card.
    float inset = static_cast<float>(MulDiv(10, dpi, 96));
    Gdiplus::Pen topHighlight(Gdiplus::Color(55, 255, 255, 255), 1.0f);
    g.DrawLine(&topHighlight, inset, 0.5f, w - inset, 0.5f);

    float padX = static_cast<float>(MulDiv(14, dpi, 96));
    float topRowH = g_toast.showBar ? static_cast<float>(MulDiv(30, dpi, 96)) : static_cast<float>(h);

    // Modern Segoe Fluent Icons glyph
    wchar_t glyphStr[2] = {g_toast.glyph, L'\0'};
    Gdiplus::Font iconFont(L"Segoe Fluent Icons", static_cast<float>(MulDiv(15, dpi, 96)),
                           Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush iconBrush(Gdiplus::Color(250, 232, 213, 196));
    Gdiplus::StringFormat iconFmt(Gdiplus::StringFormat::GenericTypographic());
    iconFmt.SetAlignment(Gdiplus::StringAlignmentCenter);
    iconFmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    float iconW = static_cast<float>(MulDiv(20, dpi, 96));
    Gdiplus::RectF iconBox(padX, 0.0f, iconW, topRowH);
    g.DrawString(glyphStr, 1, &iconFont, iconBox, &iconFmt, &iconBrush);

    // Crisp soft white label with | separator
    Gdiplus::Font labelFont(L"Segoe UI", static_cast<float>(MulDiv(13, dpi, 96)),
                            Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush labelBrush(Gdiplus::Color(252, 245, 245, 248));
    Gdiplus::StringFormat labelFmt(Gdiplus::StringFormat::GenericTypographic());
    labelFmt.SetAlignment(Gdiplus::StringAlignmentNear);
    labelFmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    Gdiplus::RectF labelBox(padX + iconW + MulDiv(10, dpi, 96), 0.0f,
                            w - (padX * 2.0f + iconW + MulDiv(10, dpi, 96)), topRowH);
    g.DrawString(g_toast.text.c_str(), -1, &labelFont, labelBox, &labelFmt, &labelBrush);

    if (g_toast.showBar) {
        float barY = static_cast<float>(MulDiv(35, dpi, 96));
        float barH = std::max(7.0f, static_cast<float>(MulDiv(8, dpi, 96)));
        float barW = w - padX * 2.0f;
        float rTrack = barH * 0.5f;

        // Sync seekbar gradient directly to the active feature tint (Dim Charcoal vs Warmth Amber).
        COLORREF tint = g_toast.useCustomTint ? g_toast.barTint : g_settings.dimColor;
        BYTE tr = GetRValue(tint), tg = GetGValue(tint), tb = GetBValue(tint);
        auto blend = [](BYTE a, BYTE b, float t) -> BYTE {
            return static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(a + (b - a) * t)), 0, 255));
        };
        Gdiplus::Color darkStop(238, tr, tg, tb);
        Gdiplus::Color midStop(245, blend(tr, 226, 0.52f), blend(tg, 198, 0.52f), blend(tb, 168, 0.52f));
        Gdiplus::Color lightStop(255, blend(tr, 252, 0.94f), blend(tg, 245, 0.94f), blend(tb, 232, 0.94f));

        // Base spectrum rail (user dimming color on left -> soft light on right).
        Gdiplus::GraphicsPath trackPath;
        trackPath.AddArc(padX, barY, barH, barH, 90.0f, 180.0f);
        trackPath.AddArc(padX + barW - barH, barY, barH, barH, 270.0f, 180.0f);
        trackPath.CloseFigure();
        Gdiplus::LinearGradientBrush trackBg(
            Gdiplus::PointF(padX, barY),
            Gdiplus::PointF(padX + barW, barY),
            Gdiplus::Color(150, tr, tg, tb),
            Gdiplus::Color(86, lightStop.GetR(), lightStop.GetG(), lightStop.GetB()));
        g.FillPath(&trackBg, &trackPath);
        Gdiplus::Pen trackEdge(Gdiplus::Color(44, 255, 255, 255), 1.0f);
        g.DrawPath(&trackEdge, &trackPath);

        float clampedPct = std::clamp(g_toast.displayPct, 0.0f, 100.0f);
        float norm = clampedPct / 100.0f;
        float thumbX = padX + rTrack + (barW - barH) * norm;
        float thumbY = barY + rTrack;

        // 3-stop Dim Tint -> Blended Mid -> Light Ceiling active fill mapped across full track width.
        float fillW = std::max(barH, (thumbX - padX) + rTrack);
        if (norm > 0.005f) {
            Gdiplus::GraphicsPath fillPath;
            fillPath.AddArc(padX, barY, barH, barH, 90.0f, 180.0f);
            fillPath.AddArc(padX + fillW - barH, barY, barH, barH, 270.0f, 180.0f);
            fillPath.CloseFigure();
            Gdiplus::LinearGradientBrush fillBrush(
                Gdiplus::PointF(padX, barY),
                Gdiplus::PointF(padX + barW, barY),
                darkStop, lightStop);
            Gdiplus::Color stops[3] = {darkStop, midStop, lightStop};
            Gdiplus::REAL positions[3] = {0.0f, 0.52f, 1.0f};
            fillBrush.SetInterpolationColors(stops, positions, 3);
            g.FillPath(&fillBrush, &fillPath);
        }

        // Subtle tactile detent ticks aligned to the user's configured step size (when readable).
        if (g_toast.stepSize >= 4 && g_toast.stepSize <= 25) {
            Gdiplus::Pen tickPen(Gdiplus::Color(42, 255, 255, 255), 1.0f);
            float tickH = std::max(2.0f, barH * 0.42f);
            for (int v = g_toast.stepSize; v < 100; v += g_toast.stepSize) {
                float tx = padX + rTrack + (barW - barH) * (v / 100.0f);
                g.DrawLine(&tickPen, tx, thumbY - tickH * 0.5f, tx, thumbY + tickH * 0.5f);
            }
        }

        // Tactile glowing thumb knob pulsing smoothly on each step (click-through).
        float pulse = std::clamp(g_toast.thumbPulse, 0.0f, 1.0f);
        float baseR = std::max(6.0f, static_cast<float>(MulDiv(6, dpi, 96)));
        float haloR = baseR + static_cast<float>(MulDiv(3, dpi, 96)) + pulse * static_cast<float>(MulDiv(2, dpi, 96));
        BYTE haloAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(46.0f + pulse * 68.0f)), 0, 148));
        Gdiplus::SolidBrush haloBrush(Gdiplus::Color(haloAlpha, lightStop.GetR(), lightStop.GetG(), lightStop.GetB()));
        g.FillEllipse(&haloBrush, thumbX - haloR, thumbY - haloR, haloR * 2.0f, haloR * 2.0f);

        float coreR = baseR + pulse * static_cast<float>(MulDiv(1, dpi, 96));
        Gdiplus::SolidBrush coreBrush(Gdiplus::Color(255, 252, 248, 242));
        g.FillEllipse(&coreBrush, thumbX - coreR, thumbY - coreR, coreR * 2.0f, coreR * 2.0f);
        Gdiplus::Pen coreRim(Gdiplus::Color(92, 20, 18, 18), 1.0f);
        g.DrawEllipse(&coreRim, thumbX - coreR, thumbY - coreR, coreR * 2.0f, coreR * 2.0f);
    }

    BitBlt(hdc, 0, 0, w, h, g_toastDib.memDC, 0, 0, SRCCOPY);
}

LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) return 1;
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        if (rc.right > 0 && rc.bottom > 0) {
            PaintToastSurface(hdc, rc.right, rc.bottom);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void RenderToastLayered(bool contentDirty) {
    if (!g_toastWnd || !IsWindow(g_toastWnd)) return;
    UINT dpi = g_toast.dpi ? g_toast.dpi : 96;
    int w = MulDiv(228, dpi, 96);
    int h = MulDiv(g_toast.showBar ? 54 : 38, dpi, 96);
    BYTE masterAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(g_toast.alpha * 255.0f)), 0, 255));

    // Calm S-curve settle on fade-in / ultra-gentle 3 DIP exit drift frozen below alpha 18 to avoid Acrylic tail jitter.
    int dstX = g_toast.baseX;
    int dstY = g_toast.baseY;
    if (g_toast.phase == ToastState::Phase::FadeIn) {
        float yOff = -(1.0f - g_toast.alpha) * MulDiv(6, dpi, 96);
        dstY = g_toast.baseY + static_cast<int>(std::lround(yOff));
    } else if (g_toast.phase == ToastState::Phase::FadeOut) {
        if (masterAlpha < 18 && g_toast.windowShown) {
            dstY = g_toast.lastY;
        } else {
            float yOff = -g_toast.fadeProgress * MulDiv(3, dpi, 96);
            dstY = g_toast.baseY + static_cast<int>(std::lround(yOff));
        }
    }

    if (!g_toast.alphaInitialized || masterAlpha != g_toast.lastMasterAlpha) {
        SetLayeredWindowAttributes(g_toastWnd, 0, masterAlpha, LWA_ALPHA);
        g_toast.lastMasterAlpha = masterAlpha;
        g_toast.alphaInitialized = true;
    }

    bool justShown = !g_toast.windowShown;
    bool posChanged = justShown || dstX != g_toast.lastX || dstY != g_toast.lastY;
    bool sizeChanged = justShown || w != g_toast.lastW || h != g_toast.lastH;

    if (justShown) {
        // Place topmost and show once; avoid re-asserting HWND_TOPMOST/SWP_SHOWWINDOW on subsequent ticks.
        SetWindowPos(g_toastWnd, HWND_TOPMOST, dstX, dstY, w, h,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
        g_toast.windowShown = true;
        g_toast.lastX = dstX;
        g_toast.lastY = dstY;
        g_toast.lastW = w;
        g_toast.lastH = h;
    } else if (posChanged || sizeChanged) {
        UINT swpFlags = SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOZORDER;
        if (!posChanged) swpFlags |= SWP_NOMOVE;
        if (!sizeChanged) swpFlags |= SWP_NOSIZE | SWP_NOREDRAW;
        SetWindowPos(g_toastWnd, nullptr, dstX, dstY, w, h, swpFlags);
        g_toast.lastX = dstX;
        g_toast.lastY = dstY;
        g_toast.lastW = w;
        g_toast.lastH = h;
    }

    // Decouple GDI+ content repaint from pure alpha/slide frames to eliminate Acrylic flicker.
    if (contentDirty || sizeChanged || justShown) {
        InvalidateRect(g_toastWnd, nullptr, FALSE);
        UpdateWindow(g_toastWnd);
    }
}

void ShowActionToast(HWND target, wchar_t glyph, const std::wstring& label, int pct, bool showBar, int stepSize = 5, COLORREF barTint = CLR_INVALID) {
    if (!g_toastWnd || !IsWindow(g_toastWnd) || g_captureSessionActive || IsFullscreenNotificationBlocked()) {
        return;
    }
    UINT dpi = GetTargetDpi(target);
    int w = MulDiv(228, dpi, 96);
    int h = MulDiv(showBar ? 54 : 38, dpi, 96);

    RECT rc = (target && IsWindow(target)) ? GetVisualWindowRect(target) : RECT{0, 0, 0, 0};
    HMONITOR hMon = (target && IsWindow(target))
        ? MonitorFromWindow(target, MONITOR_DEFAULTTONEAREST)
        : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    RECT work{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        work = mi.rcWork;
    }

    // Place compact frosted Acrylic HUD with comfortable breathing margin below the header.
    int headerClearance = MulDiv(48, dpi, 96);
    int targetX = (rc.right > rc.left) ? (rc.left + (rc.right - rc.left - w) / 2)
                                       : (work.left + (work.right - work.left - w) / 2);
    int targetY = (rc.bottom > rc.top) ? (rc.top + headerClearance)
                                       : (work.top + headerClearance);
    int margin = MulDiv(10, dpi, 96);
    g_toast.baseX = std::clamp(targetX, static_cast<int>(work.left + margin),
                               std::max<int>(work.left + margin, work.right - w - margin));
    g_toast.baseY = std::clamp(targetY, static_cast<int>(work.top + margin),
                               std::max<int>(work.top + margin, work.bottom - h - margin));

    bool wasActive = g_toast.active && g_toast.windowShown;
    bool featureChanged = wasActive && (g_toast.glyph != glyph || g_toast.showBar != showBar);
    bool contentChanged = !wasActive || g_toast.dpi != dpi || g_toast.glyph != glyph ||
                          g_toast.text != label || g_toast.showBar != showBar || g_toast.pct != pct;
    g_toast.dpi = dpi;
    g_toast.target = target;
    g_toast.glyph = glyph;
    g_toast.text = label;
    g_toast.pct = pct;
    g_toast.showBar = showBar;
    g_toast.stepSize = std::clamp(stepSize, 1, 25);
    bool newUseCustom = (barTint != CLR_INVALID);
    if (g_toast.useCustomTint != newUseCustom || (newUseCustom && g_toast.barTint != barTint)) {
        contentChanged = true;
    }
    g_toast.useCustomTint = newUseCustom;
    if (newUseCustom) g_toast.barTint = barTint;

    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    g_toast.phaseTick = now;

    float newTargetPct = static_cast<float>(std::clamp(pct, 0, 100));
    if (!wasActive || !showBar || featureChanged) {
        // Snap immediately on first open or when switching between Dim / Warm Tint / Opacity.
        g_toast.displayPct = newTargetPct;
        g_toast.startPct = newTargetPct;
        g_toast.targetPct = newTargetPct;
        g_toast.barAnimActive = false;
        g_toast.barRetargeted = false;
    } else if (std::fabs(g_toast.targetPct - newTargetPct) > 0.25f || std::fabs(g_toast.displayPct - newTargetPct) > 0.25f) {
        // Isolated notch uses CinematicSCurve (180ms); rapid consecutive notches switch to
        // CubicEaseOut (120ms) so the thumb never stalls or fights incoming scroll steps.
        g_toast.barRetargeted = g_toast.barAnimActive;
        g_toast.barDurationMs = g_toast.barRetargeted ? 120.0f : 180.0f;
        g_toast.startPct = g_toast.displayPct;
        g_toast.targetPct = newTargetPct;
        g_toast.barTick = now;
        g_toast.barAnimActive = true;
    }

    if (showBar && !featureChanged) {
        g_toast.thumbPulse = 1.0f;
        g_toast.pulseTick = now;
        g_toast.pulseActive = true;
    } else {
        // On instant 0ms feature swap, clear any leftover halo from the previous feature.
        g_toast.thumbPulse = 0.0f;
        g_toast.pulseActive = false;
    }

    g_toast.fadeProgress = 0.0f;
    if (featureChanged) {
        // Instant 0ms swap between Opacity, Dim, and Warm Tint with zero cross-fade fighting.
        g_toast.phase = ToastState::Phase::Hold;
        g_toast.alpha = 1.0f;
        g_toast.startAlpha = 1.0f;
    } else if (wasActive && g_toast.alpha >= 0.98f) {
        // Already fully visible: reset hold deadline seamlessly with zero blink.
        g_toast.phase = ToastState::Phase::Hold;
        g_toast.alpha = 1.0f;
    } else {
        // Smooth S-curve retargeting from current alpha (even if interrupted mid-fade-out).
        g_toast.startAlpha = wasActive ? g_toast.alpha : 0.0f;
        g_toast.phase = ToastState::Phase::FadeIn;
    }
    g_toast.active = true;

    RenderToastLayered(contentChanged || g_toast.pulseActive);
    if (g_ctrlWnd) {
        bool anySubAnim = g_toast.barAnimActive || g_toast.pulseActive;
        UINT interval = (g_toast.phase == ToastState::Phase::Hold && !anySubAnim) ? 1500 : 8;
        SetTimer(g_ctrlWnd, TIMER_TOAST_ANIM, interval, nullptr);
    }
}

void HideToastImmediately() {
    if (g_ctrlWnd) KillTimer(g_ctrlWnd, TIMER_TOAST_ANIM);
    if (g_toastWnd && IsWindow(g_toastWnd)) {
        SetLayeredWindowAttributes(g_toastWnd, 0, 0, LWA_ALPHA);
        ShowWindow(g_toastWnd, SW_HIDE);
    }
    g_toast.active = false;
    g_toast.phase = ToastState::Phase::Hidden;
    g_toast.alpha = 0.0f;
    g_toast.windowShown = false;
    g_toast.alphaInitialized = false;
    g_toast.lastMasterAlpha = 0;
    g_toast.barAnimActive = false;
    g_toast.barRetargeted = false;
    g_toast.pulseActive = false;
    g_toast.thumbPulse = 0.0f;
    g_toast.target = nullptr;
}

void TickToastAnimation() {
    if (!g_toast.active || !g_toastWnd) {
        if (g_ctrlWnd) KillTimer(g_ctrlWnd, TIMER_TOAST_ANIM);
        return;
    }
    // Keep Toast strictly bound to its parent app window: hide if target closed, minimized, or unfocused.
    if (g_toast.target &&
        (!IsWindow(g_toast.target) || IsIconic(g_toast.target) ||
         !IsWindowVisible(g_toast.target) || IsWindowCloaked(g_toast.target) ||
         g_toast.target != GetForegroundWindow())) {
        HideToastImmediately();
        return;
    }
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    float elapsedMs = static_cast<float>((now.QuadPart - g_toast.phaseTick.QuadPart) * 1000.0 / g_qpcFreq.QuadPart);

    bool contentDirty = false;
    if (g_toast.barAnimActive) {
        float barElapsed = static_cast<float>((now.QuadPart - g_toast.barTick.QuadPart) * 1000.0 / g_qpcFreq.QuadPart);
        float bt = std::clamp(barElapsed / std::max(1.0f, g_toast.barDurationMs), 0.0f, 1.0f);
        float ease = g_toast.barRetargeted ? CubicEaseOut(bt) : CinematicSCurve(bt);
        g_toast.displayPct = g_toast.startPct + (g_toast.targetPct - g_toast.startPct) * ease;
        contentDirty = true;
        if (bt >= 1.0f) {
            g_toast.displayPct = g_toast.targetPct;
            g_toast.barAnimActive = false;
            g_toast.barRetargeted = false;
        }
    }
    if (g_toast.pulseActive) {
        float pulseElapsed = static_cast<float>((now.QuadPart - g_toast.pulseTick.QuadPart) * 1000.0 / g_qpcFreq.QuadPart);
        float pt = std::clamp(pulseElapsed / 220.0f, 0.0f, 1.0f);
        g_toast.thumbPulse = 1.0f - QuinticSCurve(pt);
        contentDirty = true;
        if (pt >= 1.0f) {
            g_toast.thumbPulse = 0.0f;
            g_toast.pulseActive = false;
        }
    }

    bool anySubAnim = g_toast.barAnimActive || g_toast.pulseActive;

    if (g_toast.phase == ToastState::Phase::FadeIn) {
        // C2-continuous Quintic S-Curve fade-in (180ms)
        float t = std::clamp(elapsedMs / 180.0f, 0.0f, 1.0f);
        g_toast.alpha = g_toast.startAlpha + (1.0f - g_toast.startAlpha) * QuinticSCurve(t);
        RenderToastLayered(contentDirty);
        if (t >= 1.0f) {
            g_toast.alpha = 1.0f;
            g_toast.phase = ToastState::Phase::Hold;
            g_toast.phaseTick = now;
            RenderToastLayered(false);
            if (!anySubAnim && g_ctrlWnd) {
                // Zero wakeups during steady 1.5s hold.
                SetTimer(g_ctrlWnd, TIMER_TOAST_ANIM, 1500, nullptr);
            }
        }
    } else if (g_toast.phase == ToastState::Phase::Hold) {
        if (contentDirty) {
            RenderToastLayered(true);
            if (!anySubAnim && g_ctrlWnd) {
                UINT rem = static_cast<UINT>(std::max(16.0f, 1500.0f - elapsedMs));
                SetTimer(g_ctrlWnd, TIMER_TOAST_ANIM, rem, nullptr);
            }
        }
        if (elapsedMs >= 1500.0f) {
            g_toast.startAlpha = g_toast.alpha;
            g_toast.fadeProgress = 0.0f;
            g_toast.phase = ToastState::Phase::FadeOut;
            g_toast.phaseTick = now;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_TOAST_ANIM, 8, nullptr);
        }
    } else if (g_toast.phase == ToastState::Phase::FadeOut) {
        // Perceptual gamma-weighted Quintic S-Curve fade-out (440ms) for silky Acrylic dissolve.
        float t = std::clamp(elapsedMs / 440.0f, 0.0f, 1.0f);
        float s = QuinticSCurve(t);
        g_toast.fadeProgress = s;
        g_toast.alpha = g_toast.startAlpha * std::pow(1.0f - s, 1.35f);
        RenderToastLayered(contentDirty);
        if (t >= 1.0f) {
            g_toast.alpha = 0.0f;
            g_toast.fadeProgress = 1.0f;
            SetLayeredWindowAttributes(g_toastWnd, 0, 0, LWA_ALPHA);
            g_toast.active = false;
            g_toast.phase = ToastState::Phase::Hidden;
            g_toast.windowShown = false;
            g_toast.alphaInitialized = false;
            g_toast.barAnimActive = false;
            g_toast.pulseActive = false;
            g_toast.thumbPulse = 0.0f;
            ShowWindow(g_toastWnd, SW_HIDE);
            if (g_ctrlWnd) KillTimer(g_ctrlWnd, TIMER_TOAST_ANIM);
        }
    }
}

// -----------------------------------------------------------------------------
// Core Actions (Opacity, Pin, Dim, Toggle)
// -----------------------------------------------------------------------------

int ComputeEffectiveOpacityPct(const WindowState& st) {
    int basePct = std::clamp(st.opacityPct, g_settings.opacityMin, 100);
    if (basePct >= 100) return 100;

    if (g_captureSessionActive && ShouldExcludeOpacityDuringCapture()) {
        return 100;
    }

    if (g_settings.keepTextCrisp) {
        if (g_settings.crispMode == CrispTextMode::HoverFocusCrisp) {
            HWND effFg = GetEffectiveForegroundTarget();
            if (st.target == effFg) {
                return 100;
            }
        } else if (g_settings.crispMode == CrispTextMode::SmartFloor) {
            int crispMinFloor = std::clamp(35 + (g_settings.crispStrength / 2), g_settings.opacityMin, 92);
            return std::max(basePct, crispMinFloor);
        } else if (g_settings.crispMode == CrispTextMode::ContrastAnchor) {
            int boost = (100 - basePct) * (g_settings.crispStrength / 2) / 100;
            return std::clamp(basePct + boost, g_settings.opacityMin, 100);
        }
    }
    return basePct;
}

bool EnsureTargetOpacityApplied(WindowState& st) {
    if (!st.target || !IsWindow(st.target) || st.isPerPixelLayered || IsHungAppWindow(st.target)) {
        return false;
    }
    st.opacityPct = std::clamp(st.opacityPct, g_settings.opacityMin, 100);
    int effPct = ComputeEffectiveOpacityPct(st);
    // Unified perceptual curve (pow 1.35) matching Dim & Warm Tint for gentle early notches.
    double opLoss = std::clamp((100.0 - effPct) / 100.0, 0.0, 1.0);
    double curvedLoss = std::pow(opLoss, 1.35);
    BYTE nextAlpha = static_cast<BYTE>(std::lround((1.0 - curvedLoss) * 255.0));

    if (effPct >= 100) {
        if (st.opacityPct >= 100) {
            if (st.addedLayered) {
                LONG_PTR ex = GetWindowLongPtrW(st.target, GWL_EXSTYLE);
                if ((ex & WS_EX_LAYERED) != 0) {
                    SetLayeredWindowAttributes(st.target, 0, 255, LWA_ALPHA);
                    SetWindowLongPtrW(st.target, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
                }
                st.addedLayered = false;
                st.currentAlpha = 255;
            } else if (st.hadLayered) {
                if (st.currentAlpha != st.origAlpha) {
                    SetLayeredWindowAttributes(st.target, st.origColorKey, st.origAlpha,
                                               st.origLayeredFlags ? st.origLayeredFlags : LWA_ALPHA);
                    st.currentAlpha = st.origAlpha;
                }
            }
        } else {
            LONG_PTR ex = GetWindowLongPtrW(st.target, GWL_EXSTYLE);
            if ((ex & WS_EX_LAYERED) != 0 && st.currentAlpha != 255) {
                DWORD setFlags = st.hadLayered ? (st.origLayeredFlags | LWA_ALPHA) : LWA_ALPHA;
                COLORREF setKey = st.hadLayered ? st.origColorKey : 0;
                SetLayeredWindowAttributes(st.target, setKey, 255, setFlags);
                st.currentAlpha = 255;
            }
        }
        return true;
    }

    LONG_PTR ex = GetWindowLongPtrW(st.target, GWL_EXSTYLE);
    bool needSetAttr = (st.currentAlpha != nextAlpha);
    if ((ex & WS_EX_LAYERED) == 0) {
        SetLastError(0);
        if (SetWindowLongPtrW(st.target, GWL_EXSTYLE, ex | WS_EX_LAYERED) == 0 && GetLastError() != 0) {
            return false;
        }
        st.addedLayered = true;
        needSetAttr = true;
    } else {
        BYTE actualAlpha = 255;
        DWORD flags = 0;
        if (!GetLayeredWindowAttributes(st.target, nullptr, &actualAlpha, &flags)) {
            st.isPerPixelLayered = true;
            return false;
        }
        if ((flags & LWA_ALPHA) == 0 || actualAlpha != nextAlpha) {
            needSetAttr = true;
        }
    }

    if (needSetAttr) {
        DWORD setFlags = st.hadLayered ? (st.origLayeredFlags | LWA_ALPHA) : LWA_ALPHA;
        COLORREF setKey = st.hadLayered ? st.origColorKey : 0;
        if (!SetLayeredWindowAttributes(st.target, setKey, nextAlpha, setFlags)) {
            return false;
        }
    }
    st.currentAlpha = nextAlpha;
    return true;
}

void ApplyOpacityStep(HWND target, int wheelDelta) {
    if (g_lastWheelTarget != target) {
        g_lastWheelTarget = target;
        g_wheelAccumOpacity = 0.0f;
        g_wheelAccumDim = 0.0f;
        g_wheelAccumWarmth = 0.0f;
    }
    g_wheelAccumOpacity += static_cast<float>(wheelDelta) / WHEEL_DELTA;
    int steps = static_cast<int>(g_wheelAccumOpacity);
    if (steps == 0) return;
    g_wheelAccumOpacity -= static_cast<float>(steps);

    WindowState& st = GetOrCreateLedgerEntry(target);
    int nextPct = std::clamp(st.opacityPct + steps * g_settings.opacityStep, g_settings.opacityMin, 100);
    st.opacityPct = nextPct;
    if (EnsureTargetOpacityApplied(st)) {
        if (g_settings.keepTextCrisp && g_settings.crispMode == CrispTextMode::ContrastAnchor) {
            SyncDimOverlay(st);
        }
        if (!st.exeName.empty()) {
            g_appOpacityPresets[st.exeName] = st.opacityPct;
            if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_SAVE_PRESETS, 400, nullptr);
        }
        ShowActionToast(target, L'\xE793', L"Opacity | " + std::to_wstring(st.opacityPct) + L"%", st.opacityPct, true, g_settings.opacityStep);
    }
}

void ToggleSavedAppOpacity(HWND target) {
    WindowState& st = GetOrCreateLedgerEntry(target);
    if (st.opacityPct < 100) {
        st.opacityPct = 100;
    } else {
        int preset = 80;
        if (!st.exeName.empty()) {
            auto it = g_appOpacityPresets.find(st.exeName);
            if (it != g_appOpacityPresets.end() && it->second < 100) {
                preset = it->second;
            }
        }
        st.opacityPct = std::clamp(preset, g_settings.opacityMin, 100);
    }
    if (EnsureTargetOpacityApplied(st)) {
        if (g_settings.keepTextCrisp && g_settings.crispMode == CrispTextMode::ContrastAnchor) {
            SyncDimOverlay(st);
        }
        ShowActionToast(target, L'\xE793', L"Opacity | " + std::to_wstring(st.opacityPct) + L"%", st.opacityPct, true, g_settings.opacityStep);
    }
}

void TogglePinWindow(HWND target) {
    if (IsHungAppWindow(target)) return;
    WindowState& st = GetOrCreateLedgerEntry(target);
    bool isTop = (GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    bool newTop = !isTop;
    HWND zOrder = newTop ? HWND_TOPMOST : HWND_NOTOPMOST;
    if (SetWindowPos(target, zOrder, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS)) {
        st.pinnedByMod = newTop;
        st.desiredTopmost = newTop;
        st.pendingTopmostSync = true;
        st.pendingTopmostExpireTick = GetTickCount64() + 500;
        if (ShouldShowDimOverlay(st) && st.overlayHwnd) {
            PositionOverlayAboveTarget(st, true);
        }
        if (ShouldShowWarmthOverlay(st) && st.warmthOverlayHwnd) {
            PositionWarmthOverlayAboveTarget(st, true);
        }
        // Two-stage settle after async topmost transition completes on target thread.
        if (g_ctrlWnd) {
            SetTimer(g_ctrlWnd, TIMER_ZORDER_SYNC, 60, nullptr);
            SetTimer(g_ctrlWnd, TIMER_ZORDER_SETTLE, 240, nullptr);
        }
        ShowActionToast(target, newTop ? L'\xE718' : L'\xE77A',
                        newTop ? L"Pinned | Always on Top" : L"Unpinned | Normal", 100, false);
    }
}

void SetWindowDimBrightness(HWND target, int newBrightness) {
    WindowState& st = GetOrCreateLedgerEntry(target);
    st.dimBrightness = std::clamp(newBrightness, 0, 100);
    st.dimActive = (st.dimBrightness < 100);

    if (!st.exeName.empty()) {
        g_appPresets[st.exeName] = st.dimBrightness;
        if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_SAVE_PRESETS, 400, nullptr);
    }

    SyncDimOverlay(st, true, 220.0f);
    int dimPct = std::clamp(100 - st.dimBrightness, 0, 100);
    std::wstring dimLabel = (dimPct == 0)
        ? L"Dim | Off (Monitor)"
        : (L"Dim | " + std::to_wstring(dimPct) + L"%");
    ShowActionToast(target, L'\xE706', dimLabel, st.dimBrightness, true, g_settings.dimStep);
}

void ApplyDimStep(HWND target, int wheelDelta) {
    if (g_lastWheelTarget != target) {
        g_lastWheelTarget = target;
        g_wheelAccumOpacity = 0.0f;
        g_wheelAccumDim = 0.0f;
        g_wheelAccumWarmth = 0.0f;
    }
    g_wheelAccumDim += static_cast<float>(wheelDelta) / WHEEL_DELTA;
    int steps = static_cast<int>(g_wheelAccumDim);
    if (steps == 0) return;
    g_wheelAccumDim -= static_cast<float>(steps);

    WindowState& st = GetOrCreateLedgerEntry(target);
    // When dimming was toggled off, start wheel adjustments from 100% rather than stale brightness.
    int baseBrightness = st.dimActive ? st.dimBrightness : 100;
    SetWindowDimBrightness(target, baseBrightness + steps * g_settings.dimStep);
}

void ToggleSavedAppDim(HWND target) {
    WindowState& st = GetOrCreateLedgerEntry(target);
    if (st.dimActive) {
        st.dimActive = false;
        SyncDimOverlay(st, true, 180.0f);
    } else {
        int preset = 70;
        if (!st.exeName.empty()) {
            auto it = g_appPresets.find(st.exeName);
            if (it != g_appPresets.end() && it->second < 100) {
                preset = it->second;
            }
        }
        st.dimBrightness = preset;
        st.dimActive = true;
        SyncDimOverlay(st, true, 180.0f);
    }
    int dimPct = st.dimActive ? std::clamp(100 - st.dimBrightness, 0, 100) : 0;
    int lightPct = st.dimActive ? st.dimBrightness : 100;
    std::wstring msg = (dimPct == 0)
        ? L"Dim | Off (Monitor)"
        : (L"Dim | " + std::to_wstring(dimPct) + L"%");
    ShowActionToast(target, L'\xE706', msg, lightPct, true, g_settings.dimStep);
}

// -----------------------------------------------------------------------------
// Window Procedures
// -----------------------------------------------------------------------------

void SetWindowWarmth(HWND target, int newPct) {
    WindowState& st = GetOrCreateLedgerEntry(target);
    st.warmthPct = std::clamp(newPct, 0, 100);
    st.warmthActive = (st.warmthPct > 0);

    if (!st.exeName.empty()) {
        g_appWarmthPresets[st.exeName] = st.warmthPct;
        if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_SAVE_PRESETS, 400, nullptr);
    }

    SyncWarmthOverlay(st, true, 220.0f);
    std::wstring label = (st.warmthPct == 0)
        ? L"Warm Tint | Off"
        : (L"Warm Tint | " + std::to_wstring(st.warmthPct) + L"%");
    ShowActionToast(target, L'\xE708', label, st.warmthPct, true, g_settings.warmthStep, g_settings.warmthColor);
}

void ApplyWarmthStep(HWND target, int wheelDelta) {
    if (g_lastWheelTarget != target) {
        g_lastWheelTarget = target;
        g_wheelAccumOpacity = 0.0f;
        g_wheelAccumDim = 0.0f;
        g_wheelAccumWarmth = 0.0f;
    }
    g_wheelAccumWarmth += static_cast<float>(wheelDelta) / WHEEL_DELTA;
    int steps = static_cast<int>(g_wheelAccumWarmth);
    if (steps == 0) return;
    g_wheelAccumWarmth -= static_cast<float>(steps);

    WindowState& st = GetOrCreateLedgerEntry(target);
    int basePct = st.warmthActive ? st.warmthPct : 0;
    SetWindowWarmth(target, basePct + steps * g_settings.warmthStep);
}

void ToggleSavedAppWarmth(HWND target) {
    WindowState& st = GetOrCreateLedgerEntry(target);
    if (st.warmthActive) {
        st.warmthActive = false;
        SyncWarmthOverlay(st, true, 180.0f);
    } else {
        int preset = 35;
        if (!st.exeName.empty()) {
            auto it = g_appWarmthPresets.find(st.exeName);
            if (it != g_appWarmthPresets.end() && it->second > 0) {
                preset = it->second;
            }
        }
        st.warmthPct = preset;
        st.warmthActive = true;
        SyncWarmthOverlay(st, true, 180.0f);
    }
    int shownPct = st.warmthActive ? st.warmthPct : 0;
    std::wstring msg = (shownPct == 0)
        ? L"Warm Tint | Off"
        : (L"Warm Tint | " + std::to_wstring(shownPct) + L"%");
    ShowActionToast(target, L'\xE708', msg, shownPct, true, g_settings.warmthStep, g_settings.warmthColor);
}

LRESULT CALLBACK WarmthOverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) {
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_warmthBrush && !IsRectEmpty(&ps.rcPaint)) {
            FillRect(hdc, &ps.rcPaint, g_warmthBrush);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK DimOverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) {
        return 1;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_dimBrush && !IsRectEmpty(&ps.rcPaint)) {
            FillRect(hdc, &ps.rcPaint, g_dimBrush);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void SyncDimOverlaysFast(HWND priorityTarget, bool forceZOrder);
void SyncCaptureAndOpacity(HWND activeFg);
void ReapAndReconcileLedger(bool forceZOrder);

LRESULT CALLBACK ControlWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_RELOAD_SETTINGS: {
            LoadSettings();
            DWORD hudAffinity = GetHudAffinity();
            DWORD dimAffinity = GetDimOverlayAffinity();
            if (g_toastWnd) SetWindowDisplayAffinity(g_toastWnd, hudAffinity);
            for (auto& [tHwnd, st] : g_ledger) {
                EnsureTargetOpacityApplied(st);
                if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
                    SetWindowDisplayAffinity(st.overlayHwnd, dimAffinity);
                    InvalidateRect(st.overlayHwnd, nullptr, FALSE);
                    UpdateWindow(st.overlayHwnd);
                }
                if (st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd)) {
                    SetWindowDisplayAffinity(st.warmthOverlayHwnd, dimAffinity);
                    InvalidateRect(st.warmthOverlayHwnd, nullptr, FALSE);
                    UpdateWindow(st.warmthOverlayHwnd);
                }
                SyncDimOverlay(st);
                SyncWarmthOverlay(st);
            }
            return 0;
        }
        case WM_APP_HOOK_WHEEL: {
            HWND target = reinterpret_cast<HWND>(lParam);
            if (!target || !IsWindow(target) || IsMonitorControlWindow(target)) return 0;
            int delta = static_cast<int>(static_cast<SHORT>(HIWORD(wParam)));
            WORD mode = LOWORD(wParam);
            if (mode == 2) ApplyWarmthStep(target, delta);
            else if (mode == 1) ApplyOpacityStep(target, delta);
            else ApplyDimStep(target, delta);
            return 0;
        }
        case WM_APP_HOOK_BUTTON: {
            HWND target = reinterpret_cast<HWND>(lParam);
            if (!target || !IsWindow(target) || IsMonitorControlWindow(target)) return 0;
            if (wParam == 2) ToggleSavedAppWarmth(target);
            else if (wParam == 1) ToggleSavedAppDim(target);
            else TogglePinWindow(target);
            return 0;
        }
        case WM_APP_HOOK_DBLCLICK: {
            HWND target = reinterpret_cast<HWND>(lParam);
            if (!target || !IsWindow(target) || IsMonitorControlWindow(target)) return 0;
            if (wParam == 2) ToggleSavedAppWarmth(target);
            else if (wParam == 1) ToggleSavedAppOpacity(target);
            else ToggleSavedAppDim(target);
            return 0;
        }
        case WM_APP_MASK_ALT: {
            // Inject an unassigned virtual key so releasing Alt after a gesture
            // does not activate classic menu bars or trigger Alt+Shift layout switch.
            INPUT inputs[2]{};
            inputs[0].type = INPUT_KEYBOARD;
            inputs[0].ki.wVk = 0xE8;
            inputs[1].type = INPUT_KEYBOARD;
            inputs[1].ki.wVk = 0xE8;
            inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, inputs, sizeof(INPUT));
            return 0;
        }
        case WM_APP_ENSURE_ZORDER: {
            g_zOrderCheckPending.store(false, std::memory_order_release);
            // Repair immediately (0ms) for already-raised targets, plus a 1-frame 16ms catch-up for async click-raises.
            SyncDimOverlaysFast(GetForegroundWindow(), true);
            SetTimer(hwnd, TIMER_ZORDER_SYNC, 16, nullptr);
            return 0;
        }
        case WM_TIMER: {
            if (wParam == TIMER_MOVESIZE_TRACK) {
                if (!g_moveSizeTarget || !IsWindow(g_moveSizeTarget)) {
                    g_moveSizeTarget = nullptr;
                    KillTimer(hwnd, TIMER_MOVESIZE_TRACK);
                } else {
                    auto it = g_ledger.find(g_moveSizeTarget);
                    bool hasDim = (it != g_ledger.end() && it->second.overlayHwnd && IsWindow(it->second.overlayHwnd));
                    bool hasWarm = (it != g_ledger.end() && it->second.warmthOverlayHwnd && IsWindow(it->second.warmthOverlayHwnd));
                    if (it != g_ledger.end() && it->second.isMoveSizing && (hasDim || hasWarm)) {
                        if (hasDim) PositionOverlayAboveTarget(it->second, false);
                        if (hasWarm) PositionWarmthOverlayAboveTarget(it->second, false);
                    } else {
                        g_moveSizeTarget = nullptr;
                        KillTimer(hwnd, TIMER_MOVESIZE_TRACK);
                    }
                }
            } else if (wParam == TIMER_SAVE_PRESETS) {
                KillTimer(hwnd, TIMER_SAVE_PRESETS);
                SavePresetsToStorage();
            } else if (wParam == TIMER_ZORDER_SYNC) {
                KillTimer(hwnd, TIMER_ZORDER_SYNC);
                ReapAndReconcileLedger(true);
            } else if (wParam == TIMER_ZORDER_SETTLE) {
                KillTimer(hwnd, TIMER_ZORDER_SETTLE);
                ReapAndReconcileLedger(true);
            } else if (wParam == TIMER_TOAST_ANIM) {
                TickToastAnimation();
            } else if (wParam == TIMER_DIM_ANIM) {
                TickDimOverlayAnimations();
            } else if (wParam == TIMER_LEDGER_WATCHDOG) {
                // Active only while a window has active dim/opacity/pin; reaps dead HWNDs and heals Z-order drift.
                if (g_captureSessionActive && !IsAnyCaptureOverlayVisible()) {
                    SyncCaptureAndOpacity(GetEffectiveForegroundTarget());
                }
                ReapAndReconcileLedger(true);
            }
            return 0;
        }
        case WM_DISPLAYCHANGE: {
            for (auto& [_, st] : g_ledger) {
                SetRectEmpty(&st.lastOverlayRect);
                SetRectEmpty(&st.warmthLastRect);
                st.hasDragInsets = false;
            }
            SetTimer(hwnd, TIMER_ZORDER_SYNC, 60, nullptr);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// -----------------------------------------------------------------------------
// Dedicated Mouse Hook Thread (Fast Pre-Filtered WH_MOUSE_LL)
// -----------------------------------------------------------------------------

bool MatchesButtonMsg(ButtonAction act, UINT msg, WPARAM mouseData) {
    switch (act) {
        case ButtonAction::Middle: return msg == WM_MBUTTONDOWN;
        case ButtonAction::Right:  return msg == WM_RBUTTONDOWN;
        case ButtonAction::X1:     return msg == WM_XBUTTONDOWN && HIWORD(mouseData) == XBUTTON1;
        case ButtonAction::X2:     return msg == WM_XBUTTONDOWN && HIWORD(mouseData) == XBUTTON2;
        default:                   return false;
    }
}

bool IsHookIgnoredWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return true;
    if (hwnd == g_atomicCtrlWnd.load(std::memory_order_relaxed) ||
        hwnd == g_atomicToastWnd.load(std::memory_order_relaxed)) {
        return true;
    }

    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, kDimClass) == 0 ||
            wcscmp(cls, kWarmthClass) == 0 ||
            wcscmp(cls, kToastClass) == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"Progman") == 0 ||
            wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            return true;
        }
    }
    return false;
}

HWND FastTopBandTargetFromHook(POINT pt, bool isWheel = false) {
    HWND raw = WindowFromPoint(pt);
    if (!raw) return nullptr;
    HWND target = GetAncestor(raw, GA_ROOT);
    if (!target || IsHookIgnoredWindow(target)) return nullptr;
    if (IsFullscreenOnTargetMonitor(target, pt)) return nullptr;

    LONG_PTR style = GetWindowLongPtrW(target, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(target, GWL_EXSTYLE);
    if ((exStyle & (WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW)) != 0) {
        return nullptr;
    }

    // Avoid DwmGetWindowAttribute IPC inside WH_MOUSE_LL to prevent LowLevelHooksTimeout stalls.
    RECT rc{};
    if (!GetWindowRect(target, &rc)) return nullptr;
    UINT dpi = GetDpiForWindow(target);
    UINT effDpi = dpi ? dpi : 96;
    int winW = rc.right - rc.left;
    int winH = rc.bottom - rc.top;
    // Allow custom-chrome/borderless-header apps (Electron, WinUI, Spotify, Discord) if normal top-level size.
    if ((style & WS_CAPTION) == 0 && (winW < MulDiv(200, effDpi, 96) || winH < MulDiv(120, effDpi, 96))) {
        return nullptr;
    }

    // On maximized windows, GetWindowRect includes the offscreen resize frame (e.g. rc.top = -8);
    // clamp topEdge to the monitor top so modern 44-48 DIP headers are never cut in half.
    int topEdge = rc.top;
    if (IsZoomed(target)) {
        HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{sizeof(mi)};
        if (hMon && GetMonitorInfoW(hMon, &mi) && topEdge < mi.rcMonitor.top) {
            topEdge = mi.rcMonitor.top;
        }
    }
    int captionH = std::max<int>(
        GetSystemMetricsForDpi(SM_CYCAPTION, effDpi) +
        GetSystemMetricsForDpi(SM_CYFRAME, effDpi) +
        MulDiv(16, effDpi, 96),
        MulDiv(48, effDpi, 96));
    if (pt.x < rc.left || pt.x > rc.right || pt.y < topEdge || pt.y > topEdge + captionH) {
        return nullptr;
    }
    // Exclude Min/Max/Close caption buttons only for clicks; wheel works across the full header width.
    if (!isWheel && pt.x > rc.right - MulDiv(138, effDpi, 96)) {
        return nullptr;
    }
    return target;
}

void MaybeMaskAltOnGesture(HWND ctrlWnd) {
    if ((GetAsyncKeyState(VK_MENU) & 0x8000) != 0) {
        if (!g_altMaskedForHold) {
            g_altMaskedForHold = true;
            PostMessageW(ctrlWnd, WM_APP_MASK_ALT, 0, 0);
        }
    }
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    HWND ctrlWnd = g_atomicCtrlWnd.load(std::memory_order_relaxed);
    if (nCode < 0 || g_unloading.load(std::memory_order_relaxed) || !ctrlWnd) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    if ((GetAsyncKeyState(VK_MENU) & 0x8000) == 0) {
        g_altMaskedForHold = false;
    }

    const auto* info = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
    UINT msg = static_cast<UINT>(wParam);

    ULONGLONG nowTick = GetTickCount64();
    // Gesture Guard: expire stale button-up swallow flags if a UP event was lost (e.g. UAC/Alt+Tab).
    if (g_swallowUpMsg && (nowTick - g_swallowUpTick > 1500)) {
        g_swallowUpMsg = 0;
        g_swallowUpXButton = 0;
    }
    if (g_swallowNextLeftUp && (nowTick - g_swallowLeftUpTick > 1500)) {
        g_swallowNextLeftUp = false;
    }

    // Swallow matching button-up for any swallowed non-left button-down.
    if (g_swallowUpMsg && msg == g_swallowUpMsg &&
        (msg != WM_XBUTTONUP || HIWORD(info->mouseData) == g_swallowUpXButton)) {
        g_swallowUpMsg = 0;
        g_swallowUpXButton = 0;
        return 1;
    }
    if (msg == WM_LBUTTONUP && g_swallowNextLeftUp) {
        g_swallowNextLeftUp = false;
        return 1;
    }

    ModCombo opacityMod = static_cast<ModCombo>(g_hookOpacityMod.load(std::memory_order_relaxed));
    ButtonAction opacityToggle = static_cast<ButtonAction>(g_hookOpacityToggle.load(std::memory_order_relaxed));
    ButtonAction pinBtn = static_cast<ButtonAction>(g_hookPinButton.load(std::memory_order_relaxed));
    ModCombo dimMod = static_cast<ModCombo>(g_hookDimMod.load(std::memory_order_relaxed));
    ButtonAction dimToggle = static_cast<ButtonAction>(g_hookDimToggle.load(std::memory_order_relaxed));
    ModCombo warmthMod = static_cast<ModCombo>(g_hookWarmthMod.load(std::memory_order_relaxed));
    ButtonAction warmthToggle = static_cast<ButtonAction>(g_hookWarmthToggle.load(std::memory_order_relaxed));

    if (msg == WM_MOUSEWHEEL) {
        // Gesture Guard: wheel activity resets any pending double-click sequence.
        g_lastDimDownTick = 0;
        g_lastOpacityDownTick = 0;
        g_lastWarmthDownTick = 0;
        bool warmDown = IsModifierComboDown(warmthMod);
        bool opDown = !warmDown && IsModifierComboDown(opacityMod);
        bool dimDown = !warmDown && !opDown && IsModifierComboDown(dimMod);
        if (warmDown || opDown || dimDown) {
            if (HWND target = FastTopBandTargetFromHook(info->pt, true)) {
                MaybeMaskAltOnGesture(ctrlWnd);
                SHORT delta = static_cast<SHORT>(HIWORD(info->mouseData));
                WORD mode = warmDown ? 2 : (opDown ? 1 : 0);
                WPARAM wp = MAKEWPARAM(mode, static_cast<WORD>(delta));
                PostMessageW(ctrlWnd, WM_APP_HOOK_WHEEL, wp, reinterpret_cast<LPARAM>(target));
                return 1;
            }
        }
    } else if (msg == WM_LBUTTONDOWN) {
        bool warmDbl = (warmthToggle == ButtonAction::DoubleLeft && IsModifierComboDown(warmthMod));
        bool dimDbl = !warmDbl && (dimToggle == ButtonAction::DoubleLeft && IsModifierComboDown(dimMod));
        bool opDbl = !warmDbl && !dimDbl && (opacityToggle == ButtonAction::DoubleLeft && IsModifierComboDown(opacityMod));
        if (warmDbl || dimDbl || opDbl) {
            if (HWND target = FastTopBandTargetFromHook(info->pt)) {
                ULONGLONG& lastTick = warmDbl ? g_lastWarmthDownTick : (dimDbl ? g_lastDimDownTick : g_lastOpacityDownTick);
                POINT& lastPt = warmDbl ? g_lastWarmthDownPt : (dimDbl ? g_lastDimDownPt : g_lastOpacityDownPt);
                HWND& lastTarget = warmDbl ? g_lastWarmthDownTarget : (dimDbl ? g_lastDimDownTarget : g_lastOpacityDownTarget);
                int dx = std::abs(info->pt.x - lastPt.x);
                int dy = std::abs(info->pt.y - lastPt.y);
                if (lastTarget == target && (nowTick - lastTick) <= GetDoubleClickTime() &&
                    dx <= GetSystemMetrics(SM_CXDOUBLECLK) && dy <= GetSystemMetrics(SM_CYDOUBLECLK)) {
                    lastTick = 0;
                    lastTarget = nullptr;
                    g_swallowNextLeftUp = true;
                    g_swallowLeftUpTick = nowTick;
                    MaybeMaskAltOnGesture(ctrlWnd);
                    WPARAM mode = warmDbl ? 2 : (dimDbl ? 0 : 1);
                    PostMessageW(ctrlWnd, WM_APP_HOOK_DBLCLICK, mode,
                                 reinterpret_cast<LPARAM>(target));
                    return 1;
                }
                lastTick = nowTick;
                lastPt = info->pt;
                lastTarget = target;
            }
        }
    } else if (msg == WM_MBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_XBUTTONDOWN) {
        // Gesture Guard: non-left mouse clicks reset any pending double-click sequence.
        g_lastDimDownTick = 0;
        g_lastOpacityDownTick = 0;
        g_lastWarmthDownTick = 0;
        if (MatchesButtonMsg(warmthToggle, msg, info->mouseData) &&
            IsModifierComboDown(warmthMod)) {
            if (HWND target = FastTopBandTargetFromHook(info->pt)) {
                g_swallowUpMsg = msg + 1;
                g_swallowUpXButton = HIWORD(info->mouseData);
                g_swallowUpTick = nowTick;
                MaybeMaskAltOnGesture(ctrlWnd);
                PostMessageW(ctrlWnd, WM_APP_HOOK_BUTTON, 2, reinterpret_cast<LPARAM>(target));
                return 1;
            }
        }
        if (MatchesButtonMsg(pinBtn, msg, info->mouseData) &&
            IsModifierComboDown(opacityMod)) {
            if (HWND target = FastTopBandTargetFromHook(info->pt)) {
                g_swallowUpMsg = msg + 1;
                g_swallowUpXButton = HIWORD(info->mouseData);
                g_swallowUpTick = nowTick;
                MaybeMaskAltOnGesture(ctrlWnd);
                PostMessageW(ctrlWnd, WM_APP_HOOK_BUTTON, 0, reinterpret_cast<LPARAM>(target));
                return 1;
            }
        }
        if (MatchesButtonMsg(dimToggle, msg, info->mouseData) &&
            IsModifierComboDown(dimMod)) {
            if (HWND target = FastTopBandTargetFromHook(info->pt)) {
                g_swallowUpMsg = msg + 1;
                g_swallowUpXButton = HIWORD(info->mouseData);
                g_swallowUpTick = nowTick;
                MaybeMaskAltOnGesture(ctrlWnd);
                PostMessageW(ctrlWnd, WM_APP_HOOK_BUTTON, 1, reinterpret_cast<LPARAM>(target));
                return 1;
            }
        }
    }

    // Coalesced Z-order repair on click-down and release (catches drags, tab clicks, and menu closes).
    if ((msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP ||
         msg == WM_RBUTTONDOWN || msg == WM_RBUTTONUP ||
         msg == WM_MBUTTONDOWN || msg == WM_XBUTTONDOWN) &&
        g_activeOverlayCount.load(std::memory_order_relaxed) > 0 &&
        !g_zOrderCheckPending.exchange(true, std::memory_order_acq_rel)) {
        PostMessageW(ctrlWnd, WM_APP_ENSURE_ZORDER, 0, 0);
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI MouseHookThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);
    if (g_hookReadyEvent) SetEvent(g_hookReadyEvent);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

// -----------------------------------------------------------------------------
// Out-of-Context WinEvent Handling (Narrow Registered Ranges Only)
// -----------------------------------------------------------------------------

bool IsTransientPopupOrMenu(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return true;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0 && (style & WS_CAPTION) == 0) {
        return true;
    }
    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"#32768") == 0 ||
            wcscmp(cls, L"tooltips_class32") == 0 ||
            wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
            wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
            wcscmp(cls, L"MultitaskingViewFrame") == 0) {
            return true;
        }
    }
    return false;
}

void ReapAndReconcileLedger(bool forceZOrder) {
    bool reapedAny = false;
    for (auto it = g_ledger.begin(); it != g_ledger.end(); ) {
        HWND tHwnd = it->first;
        WindowState& st = it->second;
        if (!tHwnd || !IsWindow(tHwnd)) {
            if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
                DestroyWindow(st.overlayHwnd);
            }
            st.overlayHwnd = nullptr;
            if (st.warmthOverlayHwnd && IsWindow(st.warmthOverlayHwnd)) {
                DestroyWindow(st.warmthOverlayHwnd);
            }
            st.warmthOverlayHwnd = nullptr;
            it = g_ledger.erase(it);
            reapedAny = true;
            continue;
        }
        if (st.pendingTopmostSync) {
            bool actualTop = (GetWindowLongPtrW(tHwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
            if (actualTop == st.desiredTopmost || GetTickCount64() > st.pendingTopmostExpireTick) {
                st.pendingTopmostSync = false;
            }
        }
        if (ShouldShowDimOverlay(st)) {
            if (!st.overlayHwnd || !IsWindow(st.overlayHwnd)) {
                SyncDimOverlay(st);
            } else {
                ApplyOverlayAlphaIfChanged(st, ComputeOverlayAlpha(st));
                PositionOverlayAboveTarget(st, forceZOrder);
            }
        }
        if (ShouldShowWarmthOverlay(st)) {
            if (!st.warmthOverlayHwnd || !IsWindow(st.warmthOverlayHwnd)) {
                SyncWarmthOverlay(st);
            } else {
                ApplyWarmthAlphaIfChanged(st, ComputeWarmthAlpha(st));
                PositionWarmthOverlayAboveTarget(st, forceZOrder);
            }
        }
        ++it;
    }
    if (reapedAny) {
        UpdateActiveOverlayCount();
    }
}

// Fast, zero-EnumWindows, zero-IPC dim overlay Z-order & alpha sync; priorityTarget is repaired first.
void SyncDimOverlaysFast(HWND priorityTarget, bool forceZOrder) {
    if (g_ledger.empty()) return;

    auto syncOne = [&](WindowState& st) {
        if (ShouldShowDimOverlay(st)) {
            if (!st.overlayHwnd || !IsWindow(st.overlayHwnd)) {
                SyncDimOverlay(st);
            } else {
                ApplyOverlayAlphaIfChanged(st, ComputeOverlayAlpha(st));
                PositionOverlayAboveTarget(st, forceZOrder);
            }
        }
        if (ShouldShowWarmthOverlay(st)) {
            if (!st.warmthOverlayHwnd || !IsWindow(st.warmthOverlayHwnd)) {
                SyncWarmthOverlay(st);
            } else {
                ApplyWarmthAlphaIfChanged(st, ComputeWarmthAlpha(st));
                PositionWarmthOverlayAboveTarget(st, forceZOrder);
            }
        }
    };

    if (priorityTarget) {
        auto pit = g_ledger.find(priorityTarget);
        if (pit != g_ledger.end() && IsWindow(priorityTarget)) {
            syncOne(pit->second);
        }
    }

    bool reapedAny = false;
    for (auto it = g_ledger.begin(); it != g_ledger.end(); ) {
        HWND tHwnd = it->first;
        WindowState& st = it->second;
        if (!tHwnd || !IsWindow(tHwnd)) {
            if (st.overlayHwnd && IsWindow(st.overlayHwnd)) {
                DestroyWindow(st.overlayHwnd);
            }
            st.overlayHwnd = nullptr;
            it = g_ledger.erase(it);
            reapedAny = true;
            continue;
        }
        if (tHwnd != priorityTarget) {
            syncOne(st);
        }
        ++it;
    }
    if (reapedAny) {
        UpdateActiveOverlayCount();
    }
}

// Decoupled capture-state and opacity-restore sync (O(1) on normal focus switches).
void SyncCaptureAndOpacity(HWND activeFg) {
    bool captureNow = false;
    if (NeedsCaptureSessionTracking() || g_captureSessionActive) {
        if (activeFg && IsActiveCaptureOverlayWindow(activeFg)) {
            captureNow = true;
        } else if (g_captureSessionActive) {
            // Only scan top-level windows when exiting an already-active capture session.
            captureNow = IsAnyCaptureOverlayVisible();
        }
    }

    bool captureChanged = (captureNow != g_captureSessionActive);
    g_captureSessionActive = captureNow;

    if (captureNow) {
        if (g_toastWnd && IsWindowVisible(g_toastWnd)) ShowWindow(g_toastWnd, SW_HIDE);
        g_toast.active = false;
        g_toast.phase = ToastState::Phase::Hidden;
        g_toast.windowShown = false;
        g_toast.alphaInitialized = false;
        g_toast.barAnimActive = false;
        g_toast.pulseActive = false;
        g_toast.thumbPulse = 0.0f;
    }

    for (auto& [tHwnd, st] : g_ledger) {
        if (!tHwnd || !IsWindow(tHwnd)) continue;
        if (st.opacityPct < 100 || captureChanged ||
            (g_settings.keepTextCrisp && g_settings.crispMode == CrispTextMode::HoverFocusCrisp)) {
            EnsureTargetOpacityApplied(st);
        }
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                           LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;
    if (IsOwnOverlayWindow(hwnd)) return;

    if (event == EVENT_OBJECT_DESTROY) {
        if (hwnd == g_lastNormalForeground) {
            g_lastNormalForeground = nullptr;
        }
        if (g_toast.active && g_toast.target == hwnd) {
            HideToastImmediately();
        }
        auto it = g_ledger.find(hwnd);
        if (it != g_ledger.end()) {
            if (it->second.overlayHwnd && IsWindow(it->second.overlayHwnd)) {
                DestroyWindow(it->second.overlayHwnd);
            }
            it->second.overlayHwnd = nullptr;
            if (it->second.warmthOverlayHwnd && IsWindow(it->second.warmthOverlayHwnd)) {
                DestroyWindow(it->second.warmthOverlayHwnd);
            }
            it->second.warmthOverlayHwnd = nullptr;
            g_ledger.erase(it);
            UpdateActiveOverlayCount();
        }
        if (hwnd == g_moveSizeTarget) {
            g_moveSizeTarget = nullptr;
            if (g_ctrlWnd) KillTimer(g_ctrlWnd, TIMER_MOVESIZE_TRACK);
        }
        if (g_captureSessionActive || (NeedsCaptureSessionTracking() && IsActiveCaptureOverlayWindow(hwnd))) {
            SyncCaptureAndOpacity(GetEffectiveForegroundTarget());
        }
        return;
    }

    if (event == EVENT_OBJECT_REORDER) {
        if (!g_ledger.empty() &&
            (hwnd == GetDesktopWindow() || g_ledger.find(hwnd) != g_ledger.end())) {
            // Reorder already completed in win32k; repair overlay Z-order immediately (0ms) to prevent bright flash.
            SyncDimOverlaysFast(GetForegroundWindow(), true);
        }
        return;
    }

    if (event == EVENT_SYSTEM_MOVESIZESTART) {
        auto it = g_ledger.find(hwnd);
        if (it != g_ledger.end()) {
            it->second.isMoveSizing = true;
            RECT winRc{}, extRc{};
            if (GetWindowRect(hwnd, &winRc) &&
                SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &extRc, sizeof(extRc)))) {
                it->second.dragInsets = {
                    extRc.left - winRc.left,
                    extRc.top - winRc.top,
                    extRc.right - winRc.right,
                    extRc.bottom - winRc.bottom
                };
                it->second.hasDragInsets = true;
            } else {
                it->second.hasDragInsets = false;
            }
            bool hasDim = (it->second.overlayHwnd && IsWindow(it->second.overlayHwnd));
            bool hasWarm = (it->second.warmthOverlayHwnd && IsWindow(it->second.warmthOverlayHwnd));
            if (hasDim) PositionOverlayAboveTarget(it->second, true);
            if (hasWarm) PositionWarmthOverlayAboveTarget(it->second, true);
            if (hasDim || hasWarm) {
                g_moveSizeTarget = hwnd;
                if (g_ctrlWnd) SetTimer(g_ctrlWnd, TIMER_MOVESIZE_TRACK, 8, nullptr);
            }
        }
        return;
    }

    if (event == EVENT_SYSTEM_MOVESIZEEND) {
        if (hwnd == g_moveSizeTarget) {
            g_moveSizeTarget = nullptr;
            if (g_ctrlWnd) KillTimer(g_ctrlWnd, TIMER_MOVESIZE_TRACK);
        }
        auto it = g_ledger.find(hwnd);
        if (it != g_ledger.end()) {
            it->second.isMoveSizing = false;
            it->second.hasDragInsets = false;
            bool anyMoved = false;
            if (ShouldShowDimOverlay(it->second)) {
                if (!it->second.overlayHwnd || !IsWindow(it->second.overlayHwnd)) {
                    SyncDimOverlay(it->second);
                } else {
                    PositionOverlayAboveTarget(it->second, true);
                }
                anyMoved = true;
            }
            if (ShouldShowWarmthOverlay(it->second)) {
                if (!it->second.warmthOverlayHwnd || !IsWindow(it->second.warmthOverlayHwnd)) {
                    SyncWarmthOverlay(it->second);
                } else {
                    PositionWarmthOverlayAboveTarget(it->second, true);
                }
                anyMoved = true;
            }
            if (anyMoved && g_ctrlWnd) {
                SetTimer(g_ctrlWnd, TIMER_ZORDER_SYNC, 80, nullptr);
            }
        }
        return;
    }

    if (event == EVENT_SYSTEM_FOREGROUND) {
        bool isCapOverlay = (NeedsCaptureSessionTracking() || g_captureSessionActive) &&
                            IsActiveCaptureOverlayWindow(hwnd);
        if (IsTransientPopupOrMenu(hwnd) && !isCapOverlay) {
            return;
        }
        if (!IsProtectedWindow(hwnd) && !IsMonitorControlWindow(hwnd) && !isCapOverlay) {
            g_lastNormalForeground = hwnd;
        }
        // Hide Toast immediately when switching away from its parent app window.
        if (g_toast.active && g_toast.target && hwnd != g_toast.target) {
            HideToastImmediately();
        }
        // Lock dim overlay Z-order immediately BEFORE any capture/opacity IPC work.
        SyncDimOverlaysFast(hwnd, true);
        SyncCaptureAndOpacity(hwnd);
        return;
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE ||
        event == EVENT_SYSTEM_MINIMIZESTART || event == EVENT_SYSTEM_MINIMIZEEND ||
        event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE ||
        event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED) {
        if ((event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_HIDE ||
             event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED) &&
            (g_captureSessionActive || (NeedsCaptureSessionTracking() && IsActiveCaptureOverlayWindow(hwnd)))) {
            SyncCaptureAndOpacity(GetForegroundWindow());
            return;
        }

        auto it = g_ledger.find(hwnd);
        if (it != g_ledger.end()) {
            if (it->second.opacityPct < 100 &&
                (event == EVENT_SYSTEM_MINIMIZEEND || event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_UNCLOAKED)) {
                EnsureTargetOpacityApplied(it->second);
            }
            bool anyActive = false;
            bool forceZ = (event != EVENT_OBJECT_LOCATIONCHANGE);
            if (ShouldShowDimOverlay(it->second)) {
                if (!it->second.overlayHwnd || !IsWindow(it->second.overlayHwnd)) {
                    SyncDimOverlay(it->second);
                } else {
                    PositionOverlayAboveTarget(it->second, forceZ);
                }
                anyActive = true;
            }
            if (ShouldShowWarmthOverlay(it->second)) {
                if (!it->second.warmthOverlayHwnd || !IsWindow(it->second.warmthOverlayHwnd)) {
                    SyncWarmthOverlay(it->second);
                } else {
                    PositionWarmthOverlayAboveTarget(it->second, forceZ);
                }
                anyActive = true;
            }
            if (anyActive && (event == EVENT_SYSTEM_MINIMIZEEND || event == EVENT_OBJECT_UNCLOAKED ||
                event == EVENT_OBJECT_SHOW)) {
                // Two-stage settle catches both fast restores and ~250ms Win11 DWM animations.
                if (g_ctrlWnd) {
                    SetTimer(g_ctrlWnd, TIMER_ZORDER_SYNC, 40, nullptr);
                    SetTimer(g_ctrlWnd, TIMER_ZORDER_SETTLE, 260, nullptr);
                }
            }
        }
    }
}

void RegisterNarrowWinEventHooks() {
    struct Range {
        DWORD minEvent;
        DWORD maxEvent;
    };
    constexpr Range kRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_REORDER},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
    };
    for (const auto& r : kRanges) {
        HWINEVENTHOOK h = SetWinEventHook(
            r.minEvent, r.maxEvent,
            nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (h) g_winEventHooks.push_back(h);
    }
}

void UnregisterNarrowWinEventHooks() {
    for (HWINEVENTHOOK h : g_winEventHooks) {
        if (h) UnhookWinEvent(h);
    }
    g_winEventHooks.clear();
}

// -----------------------------------------------------------------------------
// Worker Thread & Tool Mod Entry Points
// -----------------------------------------------------------------------------

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // Ensure physical-pixel parity with DwmGetWindowAttribute on mixed-DPI multi-monitor setups.
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    }
    QueryPerformanceFrequency(&g_qpcFreq);
    g_userSidSuffix = InitUserSidSuffix();
    LoadSettings();
    LoadPresetsFromStorage();

    Gdiplus::GdiplusStartupInput gdiInput{};
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiInput, nullptr);

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.hInstance = hInst;
    wc.lpfnWndProc = ControlWndProc;
    wc.lpszClassName = kCtrlClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = DimOverlayWndProc;
    wc.lpszClassName = kDimClass;
    wc.style = 0;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = WarmthOverlayWndProc;
    wc.lpszClassName = kWarmthClass;
    wc.style = 0;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = ToastWndProc;
    wc.lpszClassName = kToastClass;
    wc.hCursor = nullptr;
    RegisterClassExW(&wc);

    MSG msg{};
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_ctrlWnd = CreateWindowExW(0, kCtrlClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);
    g_toastWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        kToastClass, L"", WS_POPUP, 0, 0, 228, 54, nullptr, nullptr, hInst, nullptr);
    ApplyToastAcrylicBackdrop(g_toastWnd);

    g_atomicCtrlWnd.store(g_ctrlWnd, std::memory_order_release);
    g_atomicToastWnd.store(g_toastWnd, std::memory_order_release);

    DWORD initAff = GetHudAffinity();
    if (g_toastWnd) SetWindowDisplayAffinity(g_toastWnd, initAff);

    RegisterNarrowWinEventHooks();

    if (g_readyEvent) SetEvent(g_readyEvent);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterNarrowWinEventHooks();
    if (g_ctrlWnd) {
        KillTimer(g_ctrlWnd, TIMER_MOVESIZE_TRACK);
        KillTimer(g_ctrlWnd, TIMER_ZORDER_SYNC);
        KillTimer(g_ctrlWnd, TIMER_ZORDER_SETTLE);
        KillTimer(g_ctrlWnd, TIMER_TOAST_ANIM);
        KillTimer(g_ctrlWnd, TIMER_DIM_ANIM);
        KillTimer(g_ctrlWnd, TIMER_LEDGER_WATCHDOG);
    }
    g_watchdogActive = false;
    g_moveSizeTarget = nullptr;

    SavePresetsToStorage();
    RestoreAllWindows();
    ClearPidExeCache();
    g_toastDib.Release();
    if (g_dimBrush) { DeleteObject(g_dimBrush); g_dimBrush = nullptr; }
    if (g_warmthBrush) { DeleteObject(g_warmthBrush); g_warmthBrush = nullptr; }

    g_atomicToastWnd.store(nullptr, std::memory_order_release);
    g_atomicCtrlWnd.store(nullptr, std::memory_order_release);

    if (g_toastWnd) { DestroyWindow(g_toastWnd); g_toastWnd = nullptr; }
    if (g_ctrlWnd) { DestroyWindow(g_ctrlWnd); g_ctrlWnd = nullptr; }

    UnregisterClassW(kToastClass, hInst);
    UnregisterClassW(kWarmthClass, hInst);
    UnregisterClassW(kDimClass, hInst);
    UnregisterClassW(kCtrlClass, hInst);

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    return 0;
}

} // namespace

BOOL WhTool_ModInit() {
    g_unloading.store(false);

    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD workerTid = 0;
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &workerTid);
    if (!g_workerThread) {
        if (g_readyEvent) { CloseHandle(g_readyEvent); g_readyEvent = nullptr; }
        return FALSE;
    }
    g_workerThreadId.store(workerTid, std::memory_order_release);
    if (g_readyEvent) {
        WaitForSingleObject(g_readyEvent, 3000);
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }

    g_hookReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    DWORD hookTid = 0;
    g_mouseHookThread = CreateThread(nullptr, 0, MouseHookThreadProc, nullptr, 0, &hookTid);
    if (!g_mouseHookThread) {
        if (g_hookReadyEvent) { CloseHandle(g_hookReadyEvent); g_hookReadyEvent = nullptr; }
        DWORD wTid = g_workerThreadId.load(std::memory_order_acquire);
        if (wTid) PostThreadMessageW(wTid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId.store(0, std::memory_order_release);
        return FALSE;
    }
    g_mouseHookThreadId.store(hookTid, std::memory_order_release);
    if (g_hookReadyEvent) {
        WaitForSingleObject(g_hookReadyEvent, 3000);
        CloseHandle(g_hookReadyEvent);
        g_hookReadyEvent = nullptr;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    HWND ctrlWnd = g_atomicCtrlWnd.load(std::memory_order_acquire);
    if (ctrlWnd) {
        PostMessageW(ctrlWnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_unloading.store(true, std::memory_order_release);
    DWORD hTid = g_mouseHookThreadId.load(std::memory_order_acquire);
    if (hTid) {
        PostThreadMessageW(hTid, WM_QUIT, 0, 0);
    }
    if (g_mouseHookThread) {
        WaitForSingleObject(g_mouseHookThread, 3000);
        CloseHandle(g_mouseHookThread);
        g_mouseHookThread = nullptr;
        g_mouseHookThreadId.store(0, std::memory_order_release);
    }
    DWORD wTid = g_workerThreadId.load(std::memory_order_acquire);
    if (wTid) {
        PostThreadMessageW(wTid, WM_QUIT, 0, 0);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId.store(0, std::memory_order_release);
    }
}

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

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") /
                       sizeof(WCHAR)) -
                      1];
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
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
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
