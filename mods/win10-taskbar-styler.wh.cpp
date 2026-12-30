// ==WindhawkMod==
// @id              win10-taskbar-styler
// @name            Windows 10 Taskbar Styler
// @description     Modern Windows 10 taskbar: clear, blur, acrylic and opaque modes, tint, dynamic states, smooth transitions, per-app rules, presets, rounded corners, floating pill, shadow/glow, and gradient border.
// @version         1.3.0
// @author          moonfros
// @github          https://github.com/moonfros
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lgdi32 -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 10 Taskbar Styler

Style the Windows 10 taskbar (`Shell_TrayWnd` and every `Shell_SecondaryTrayWnd`)
with a TranslucentTB-style look plus rounded corners, a floating "dock" look,
smooth transitions, an anti-aliased gradient border, and an optional soft glow.

> The Windows 10 taskbar is Win32, not XAML. This mod uses
> `SetWindowCompositionAttribute` (the same technique as TranslucentTB), window
> regions and a small layered overlay window. It does nothing on Windows 11.

## Features

- **Modes:** Normal, Clear, Blur, Acrylic, Opaque
- **Tint:** `#RRGGBB` or `#AARRGGBB`. If the color has an alpha part, it wins over
  the opacity setting; otherwise the opacity setting (0-255) is used.
- **Dynamic states:** separate style for a maximized window on that monitor, the
  Start menu, and Search / Task View.
- **Smooth transitions:** optional color/opacity fade (~150 ms configurable) using
  a lightweight timer on the taskbar thread.
- **Per-app rules:** force a specific mode/tint while listed processes
  (e.g. `chrome.exe,code.exe`) are foreground or maximized.
- **Theme & time-of-day states:** optionally switch tint based on Windows
  light/dark system theme or a day/night hour schedule.
- **Windows accent color mode:** read `HKCU\Software\Microsoft\Windows\DWM\ColorizationColor`
  with brightness and saturation offsets.
- **Presets:** `Custom`, `Glass`, `Dark Dock`, `Minimal Clear`, `Accent`.
  Any preset other than Custom overrides the matching manual settings.
- **Floating look & rounded corners:** visual inset via window region (the real
  taskbar window is never moved or resized).
- **Border & shadow/glow:** anti-aliased layered overlay with optional two-color
  gradient ring (configurable angle) and soft outer shadow/glow.
- **Extend apps under the taskbar (experimental):** makes maximized apps fill the
  whole screen so a Clear/Blur/Acrylic taskbar shows the app behind it instead of
  the wallpaper. Trade-off: the bottom edge of apps sits under the taskbar.
- **Safe taskbar tweaks:** optionally hide the "Show desktop" sliver.
- **Auto-contrast:** optional tint luminance adjustment for Clear/Blur based on
  the system light/dark theme.
- **Diagnostics:** configurable log level to explain why each state was chosen.

## Notes & honest limitations

- **Why the wallpaper shows behind a clear taskbar:** Windows reserves the taskbar
  strip, so maximized apps stop above it and nothing but the desktop is behind it.
  "Extend apps under taskbar" changes the screen work area to fix that. It is applied
  per monitor, only while the mod runs, and undone when you disable the mod. If the
  layout ever looks wrong, turn the setting off or restart Explorer.
- **Centering task buttons** is intentionally NOT included: on Windows 10 it
  requires fragile hooks into internal `MSTaskListWClass` / `ReBarWindow32` layout
  code and is not reliable without risking crashes or flickering.
- Start / Search detection uses the owning process (`StartMenuExperienceHost`,
  `SearchApp`, `SearchHost`, `SearchUI`), so it works in any display language.
  Targets Windows 10 2004 and newer.
- `Normal` mode and disabling the mod ask Explorer to repaint with its stock look.
  If the taskbar ever stays tinted, restarting Explorer fully resets it.
- Acrylic can lag while dragging windows on some Windows 10 builds. Blur and Clear
  are smoother.
- **Auto-contrast** uses the Windows light/dark theme as a fast luminance hint
  rather than decoding wallpaper images on the shell thread.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preset: custom
  $name: Preset
  $description: Quick style bundle. Choose Custom to use all manual settings below.
  $options:
  - custom: Custom (use manual settings)
  - glass: Glass (Acrylic + subtle border)
  - darkDock: Dark Dock (Floating rounded pill + shadow)
  - minimalClear: Minimal Clear (Transparent bar)
  - accent: Accent (Windows accent color)
- defaultState:
  - mode: acrylic
    $name: Appearance
    $description: Taskbar style when no dynamic state is active.
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - tintColor: "#1E1E2E"
    $name: Tint color
    $description: "#RRGGBB or #AARRGGBB. An alpha part overrides the opacity below."
  - opacity: 140
    $name: Tint opacity (0-255)
    $description: 0 is fully transparent, 255 is solid.
  $name: Default state
- maximizedState:
  - enabled: true
    $name: Enable
    $description: Switch style when a window is maximized on that monitor.
  - mode: opaque
    $name: Appearance
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - tintColor: "#14141F"
    $name: Tint color
  - opacity: 235
    $name: Tint opacity (0-255)
  $name: Maximized window state
- startMenuState:
  - enabled: true
    $name: Enable
    $description: Switch style while the Start menu is open.
  - mode: acrylic
    $name: Appearance
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - tintColor: "#202030"
    $name: Tint color
  - opacity: 190
    $name: Tint opacity (0-255)
  $name: Start menu state
- taskViewSearchState:
  - enabled: true
    $name: Enable
    $description: Switch style while Search or Task View is open.
  - mode: blur
    $name: Appearance
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - tintColor: "#1A1A28"
    $name: Tint color
  - opacity: 175
    $name: Tint opacity (0-255)
  $name: Search / Task View state
- transitions:
  - enabled: false
    $name: Enable smooth transitions
    $description: Smoothly fade tint color and opacity when changing states.
  - durationMs: 150
    $name: Duration (ms)
    $description: Transition length in milliseconds (50-1000).
  $name: Smooth transitions
- perAppRules:
  - enabled: false
    $name: Enable per-app rules
    $description: Override taskbar style for specific applications.
  - apps: ""
    $name: Process names (comma-separated)
    $description: "Example: chrome.exe,code.exe,obs64.exe"
  - trigger: foreground
    $name: Trigger condition
    $options:
    - foreground: When app is foreground
    - maximized: When app is maximized on that monitor
  - mode: opaque
    $name: Appearance
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - tintColor: "#101018"
    $name: Tint color
  - opacity: 240
    $name: Tint opacity (0-255)
  $name: Per-app rules
- themeAndSchedule:
  - useSystemTheme: false
    $name: Follow Windows light/dark theme
    $description: Automatically pick a light or dark tint for the default state.
  - lightTintColor: "#F0F0F5"
    $name: Light theme tint color
  - darkTintColor: "#1E1E2E"
    $name: Dark theme tint color
  - useSchedule: false
    $name: Enable day/night schedule
    $description: Switch to the night style between the night start hour and the day start hour.
  - dayStartHour: 7
    $name: Day start hour (0-23)
  - nightStartHour: 19
    $name: Night start hour (0-23)
  - nightMode: acrylic
    $name: Night appearance
    $options:
    - normal: Normal (Windows default)
    - clear: Clear (fully transparent)
    - blur: Blur
    - acrylic: Acrylic
    - opaque: Opaque
  - nightTintColor: "#0E0E18"
    $name: Night tint color
  - nightOpacity: 200
    $name: Night tint opacity (0-255)
  $name: Theme & schedule
- accentColor:
  - enabled: false
    $name: Use Windows accent color
    $description: "Reads HKCU\\Software\\Microsoft\\Windows\\DWM\\ColorizationColor as the tint."
  - brightnessOffset: 0
    $name: Brightness offset (-100 to 100)
  - saturationOffset: 0
    $name: Saturation offset (-100 to 100)
  $name: Windows accent color
- appearance:
  - hideBackgroundOnly: false
    $name: Hide background only
    $description: Forces a fully transparent taskbar surface in every state. Icons stay visible.
  - cornerRadius: 0
    $name: Corner radius (px)
    $description: 0 disables rounded corners. Modern values are 8-14.
  - enableFloating: false
    $name: Floating look
    $description: Visually insets the taskbar from the screen edges (the real window is not moved).
  - insetX: 10
    $name: Side inset (px)
    $description: Left and right inset for a bottom or top taskbar (top and bottom for a side taskbar).
  - insetY: 4
    $name: Edge inset (px)
    $description: Top and bottom inset for a bottom or top taskbar. The same value on both sides keeps icons centered.
  - enableBorder: false
    $name: Border
    $description: Draws a smooth ring around the taskbar.
  - borderColor: "#40FFFFFF"
    $name: Border color
    $description: "#RRGGBB or #AARRGGBB."
  - borderThickness: 1
    $name: Border thickness (px)
  - gradientBorder: false
    $name: Gradient border
    $description: Blend between the border color and the secondary border color.
  - borderColor2: "#4089B4FA"
    $name: Secondary border color
  - gradientAngle: 90
    $name: Gradient angle (degrees)
  - enableShadow: false
    $name: Shadow / glow
    $description: Soft outer drop shadow or glow around the taskbar.
  - shadowColor: "#000000"
    $name: Shadow / glow color
  - shadowOpacity: 90
    $name: Shadow / glow opacity (0-255)
  - shadowSpread: 6
    $name: Shadow / glow spread (px)
    $description: 1-20 px soft falloff radius.
  - autoContrast: false
    $name: Auto-contrast tint
    $description: Nudges tint luminance on Clear/Blur based on the system light/dark theme.
  - extendUnderTaskbar: false
    $name: Extend apps under taskbar (experimental)
    $description: "Maximized apps fill the whole screen, so a Clear, Blur or Acrylic taskbar shows the app behind it instead of the wallpaper. Trade-off: the bottom edge of apps is hidden under the taskbar. Not needed with auto-hide."
  $name: Modern look
- tweaks:
  - hideShowDesktop: false
    $name: Hide the "Show desktop" sliver
    $description: Hides the thin Show desktop button on the far edge of the taskbar.
  $name: Taskbar tweaks
- diagnostics:
  - logLevel: 1
    $name: Diagnostics log level
    $description: "0 = off, 1 = errors and lifecycle, 2 = verbose (explains why each state was chosen)."
  $name: Diagnostics
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

// ---------------------------------------------------------------------------
// Undocumented SetWindowCompositionAttribute
// ---------------------------------------------------------------------------

enum ACCENT_STATE : int {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
};

struct ACCENT_POLICY {
    int AccentState;
    DWORD AccentFlags;
    DWORD GradientColor;  // 0xAABBGGRR
    DWORD AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    int Attrib;  // 19 = WCA_ACCENT_POLICY
    PVOID pvData;
    SIZE_T cbData;
};

using PFN_SetWindowCompositionAttribute = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
static PFN_SetWindowCompositionAttribute g_swca = nullptr;

// ---------------------------------------------------------------------------
// Types
// ---------------------------------------------------------------------------

enum class Mode { Normal, Clear, Blur, Acrylic, Opaque };
enum class Preset { Custom, Glass, DarkDock, MinimalClear, Accent };
enum class AppTrigger { Foreground, Maximized };

struct StateStyle {
    bool enabled = true;
    Mode mode = Mode::Acrylic;
    COLORREF rgb = RGB(30, 30, 46);
    uint8_t alpha = 140;  // final alpha (hex alpha if given, else the opacity setting)
};

struct Settings {
    Preset preset = Preset::Custom;

    StateStyle defaultState;
    StateStyle maximizedState;
    StateStyle startMenuState;
    StateStyle taskViewSearchState;

    // Transitions
    bool transitionsEnabled = false;
    int transitionMs = 150;

    // Per-app rules
    bool perAppEnabled = false;
    std::vector<std::wstring> perAppList;
    AppTrigger perAppTrigger = AppTrigger::Foreground;
    StateStyle perAppStyle;

    // Theme & schedule
    bool useSystemTheme = false;
    COLORREF lightTintRgb = RGB(240, 240, 245);
    COLORREF darkTintRgb = RGB(30, 30, 46);
    bool useSchedule = false;
    int dayStartHour = 7;
    int nightStartHour = 19;
    StateStyle nightStyle;

    // Accent color
    bool useAccentColor = false;
    int accentBrightness = 0;  // -100..100
    int accentSaturation = 0;  // -100..100

    // Modern look
    bool hideBackgroundOnly = false;
    int radius = 0;
    bool floating = false;
    int insetX = 10;
    int insetY = 4;

    bool border = false;
    COLORREF borderRgb = RGB(255, 255, 255);
    uint8_t borderAlpha = 64;
    int borderThickness = 1;
    bool gradientBorder = false;
    COLORREF borderRgb2 = RGB(137, 180, 250);
    uint8_t borderAlpha2 = 64;
    int gradientAngle = 90;

    bool shadow = false;
    COLORREF shadowRgb = RGB(0, 0, 0);
    uint8_t shadowAlpha = 90;
    int shadowSpread = 6;

    bool autoContrast = false;
    bool extendUnderTaskbar = false;

    // Tweaks
    bool hideShowDesktop = false;

    // Diagnostics
    int logLevel = 1;  // 0=off, 1=errors/lifecycle, 2=verbose
};

struct ShapeKey {
    int w = 0, h = 0, ix = 0, iy = 0, r = 0;
    bool operator==(const ShapeKey& o) const {
        return w == o.w && h == o.h && ix == o.ix && iy == o.iy && r == o.r;
    }
};

struct OverlayKey {
    int w = 0, h = 0, r = 0, thick = 0;
    bool border = false, gradient = false, shadow = false;
    COLORREF rgb1 = 0, rgb2 = 0, shadowRgb = 0;
    uint8_t a1 = 0, a2 = 0, shadowAlpha = 0;
    int angle = 0, spread = 0;
    bool operator==(const OverlayKey& o) const {
        return w == o.w && h == o.h && r == o.r && thick == o.thick &&
               border == o.border && gradient == o.gradient && shadow == o.shadow &&
               rgb1 == o.rgb1 && rgb2 == o.rgb2 && shadowRgb == o.shadowRgb &&
               a1 == o.a1 && a2 == o.a2 && shadowAlpha == o.shadowAlpha &&
               angle == o.angle && spread == o.spread;
    }
};

static constexpr UINT_PTR kAnimTimerId = 0x5731;
static constexpr UINT kAnimIntervalMs = 16;

// Everything in here is touched only on the taskbar's own thread.
struct TaskbarInfo {
    StateStyle style;
    StateStyle animFrom;
    StateStyle animTo;
    DWORD animStartTick = 0;
    int animDurationMs = 150;
    bool animating = false;

    bool hasStyle = false;
    bool busy = false;  // re-entrancy guard
    bool hasApplied = false;
    Mode appliedMode = Mode::Normal;
    bool hasRegion = false;
    ShapeKey regionKey;
    HWND overlay = nullptr;
    bool hasOverlayKey = false;
    OverlayKey overlayKey;
    bool overlayTopmost = false;
    bool showDesktopHidden = false;
    const wchar_t* lastReason = L"";

    // Work-area extension (see ApplyWorkArea)
    bool workAreaExtended = false;
    RECT savedWork{};
    HMONITOR extendedMonitor = nullptr;
    DWORD waWindowStart = 0;
    int waAttempts = 0;
    bool waWarned = false;
};

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------

static std::mutex g_mutex;  // guards g_settings and g_taskbars (the map, not the infos)
static Settings g_settings;
static std::unordered_map<HWND, TaskbarInfo*> g_taskbars;
static std::atomic<bool> g_uninitializing{false};
static std::atomic<int> g_logLevel{1};

static UINT g_msgRefresh = 0;
static UINT g_msgCleanup = 0;

static HANDLE g_worker = nullptr;
static DWORD g_workerId = 0;

static int imin(int a, int b) { return a < b ? a : b; }
static int imax(int a, int b) { return a > b ? a : b; }
static int iclamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float fclamp01(float v) { return v < 0.f ? 0.f : (v > 1.f ? 1.f : v); }

// ---------------------------------------------------------------------------
// Color / registry helpers
// ---------------------------------------------------------------------------

static bool ReadDwordRegistry(HKEY root, const wchar_t* subKey, const wchar_t* valueName,
                              DWORD* out) {
    if (!out) return false;
    DWORD size = sizeof(DWORD);
    DWORD type = 0;
    LONG rc = RegGetValueW(root, subKey, valueName, RRF_RT_REG_DWORD, &type, out, &size);
    return rc == ERROR_SUCCESS;
}

static bool IsSystemLightTheme() {
    DWORD val = 0;
    if (ReadDwordRegistry(HKEY_CURRENT_USER,
                          L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                          L"SystemUsesLightTheme", &val)) {
        return val != 0;
    }
    return false;
}

static bool ReadWindowsAccentColor(COLORREF* outRgb) {
    DWORD val = 0;
    if (!ReadDwordRegistry(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                           L"ColorizationColor", &val)) {
        return false;
    }
    // ColorizationColor is 0xAARRGGBB.
    *outRgb = RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
    return true;
}

static COLORREF AdjustRgbSatBright(COLORREF rgb, int satOffset, int brightOffset) {
    float r = GetRValue(rgb) / 255.f;
    float g = GetGValue(rgb) / 255.f;
    float b = GetBValue(rgb) / 255.f;

    float maxC = std::max({r, g, b});
    float minC = std::min({r, g, b});
    float delta = maxC - minC;

    float h = 0.f;
    float s = 0.f;
    float l = (maxC + minC) * 0.5f;

    if (delta > 0.0001f) {
        s = l > 0.5f ? delta / (2.f - maxC - minC) : delta / (maxC + minC);
        if (maxC == r) h = (g - b) / delta + (g < b ? 6.f : 0.f);
        else if (maxC == g) h = (b - r) / delta + 2.f;
        else h = (r - g) / delta + 4.f;
        h /= 6.f;
    }

    s = fclamp01(s + satOffset / 100.f);
    l = fclamp01(l + brightOffset / 100.f);

    auto hueToRgb = [](float p, float q, float t) {
        if (t < 0.f) t += 1.f;
        if (t > 1.f) t -= 1.f;
        if (t < 1.f / 6.f) return p + (q - p) * 6.f * t;
        if (t < 1.f / 2.f) return q;
        if (t < 2.f / 3.f) return p + (q - p) * (2.f / 3.f - t) * 6.f;
        return p;
    };

    if (s < 0.0001f) {
        r = g = b = l;
    } else {
        float q = l < 0.5f ? l * (1.f + s) : l + s - l * s;
        float p = 2.f * l - q;
        r = hueToRgb(p, q, h + 1.f / 3.f);
        g = hueToRgb(p, q, h);
        b = hueToRgb(p, q, h - 1.f / 3.f);
    }

    return RGB(static_cast<uint8_t>(r * 255.f + 0.5f),
               static_cast<uint8_t>(g * 255.f + 0.5f),
               static_cast<uint8_t>(b * 255.f + 0.5f));
}

static COLORREF LerpColor(COLORREF a, COLORREF b, float t) {
    t = fclamp01(t);
    int r = static_cast<int>(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5f);
    int g = static_cast<int>(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5f);
    int bl = static_cast<int>(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5f);
    return RGB(iclamp(r, 0, 255), iclamp(g, 0, 255), iclamp(bl, 0, 255));
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static Mode ParseMode(PCWSTR s) {
    if (!s) return Mode::Normal;
    if (_wcsicmp(s, L"clear") == 0) return Mode::Clear;
    if (_wcsicmp(s, L"blur") == 0) return Mode::Blur;
    if (_wcsicmp(s, L"acrylic") == 0) return Mode::Acrylic;
    if (_wcsicmp(s, L"opaque") == 0) return Mode::Opaque;
    return Mode::Normal;
}

static Preset ParsePreset(PCWSTR s) {
    if (!s) return Preset::Custom;
    if (_wcsicmp(s, L"glass") == 0) return Preset::Glass;
    if (_wcsicmp(s, L"darkDock") == 0) return Preset::DarkDock;
    if (_wcsicmp(s, L"minimalClear") == 0) return Preset::MinimalClear;
    if (_wcsicmp(s, L"accent") == 0) return Preset::Accent;
    return Preset::Custom;
}

// Accepts "#RRGGBB", "#AARRGGBB" (with or without '#' / "0x").
static bool ParseHexColor(PCWSTR str, COLORREF* rgb, uint8_t* alpha, bool* hasAlpha) {
    if (!str || !rgb) return false;
    while (*str == L' ' || *str == L'\t') str++;
    if (*str == L'#') {
        str++;
    } else if (str[0] == L'0' && (str[1] == L'x' || str[1] == L'X')) {
        str += 2;
    }
    size_t len = wcslen(str);
    while (len > 0 && (str[len - 1] == L' ' || str[len - 1] == L'\t')) len--;
    if (len != 6 && len != 8) return false;

    uint32_t value = 0;
    for (size_t i = 0; i < len; i++) {
        wchar_t c = str[i];
        uint32_t d;
        if (c >= L'0' && c <= L'9') d = c - L'0';
        else if (c >= L'a' && c <= L'f') d = 10 + (c - L'a');
        else if (c >= L'A' && c <= L'F') d = 10 + (c - L'A');
        else return false;
        value = (value << 4) | d;
    }

    uint8_t a = 255;
    if (len == 8) a = static_cast<uint8_t>((value >> 24) & 0xFF);
    *rgb = RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
    if (alpha) *alpha = a;
    if (hasAlpha) *hasAlpha = (len == 8);
    return true;
}

static void LoadStyle(StateStyle& st, const wchar_t* prefix, bool hasToggle) {
    const std::wstring base(prefix);

    st.enabled = hasToggle ? (Wh_GetIntSetting((base + L".enabled").c_str()) != 0) : true;

    PCWSTR modeStr = Wh_GetStringSetting((base + L".mode").c_str());
    st.mode = ParseMode(modeStr);
    Wh_FreeStringSetting(modeStr);

    const uint8_t opacity =
        static_cast<uint8_t>(iclamp(Wh_GetIntSetting((base + L".opacity").c_str()), 0, 255));

    PCWSTR colorStr = Wh_GetStringSetting((base + L".tintColor").c_str());
    uint8_t hexAlpha = 255;
    bool hasAlpha = false;
    if (!ParseHexColor(colorStr, &st.rgb, &hexAlpha, &hasAlpha)) {
        if (g_logLevel.load() >= 1) {
            Wh_Log(L"Invalid tint color for %s, using fallback", prefix);
        }
        st.rgb = RGB(30, 30, 46);
        hasAlpha = false;
    }
    Wh_FreeStringSetting(colorStr);

    st.alpha = hasAlpha ? hexAlpha : opacity;
}

static std::vector<std::wstring> ParseProcessList(PCWSTR raw) {
    std::vector<std::wstring> list;
    if (!raw) return list;
    std::wstring current;
    for (const wchar_t* p = raw;; ++p) {
        if (*p == L',' || *p == L';' || *p == L'\0') {
            while (!current.empty() && (current.front() == L' ' || current.front() == L'\t'))
                current.erase(current.begin());
            while (!current.empty() && (current.back() == L' ' || current.back() == L'\t'))
                current.pop_back();
            if (!current.empty()) list.push_back(current);
            current.clear();
            if (*p == L'\0') break;
        } else {
            current.push_back(*p);
        }
    }
    return list;
}

static void ApplyPresetDefaults(Settings& s) {
    switch (s.preset) {
        case Preset::Glass:
            s.defaultState.mode = Mode::Acrylic;
            s.defaultState.rgb = RGB(28, 32, 48);
            s.defaultState.alpha = 110;
            s.floating = false;
            s.radius = 0;
            s.border = true;
            s.borderRgb = RGB(255, 255, 255);
            s.borderAlpha = 50;
            s.borderThickness = 1;
            break;
        case Preset::DarkDock:
            s.defaultState.mode = Mode::Acrylic;
            s.defaultState.rgb = RGB(18, 18, 28);
            s.defaultState.alpha = 200;
            s.floating = true;
            s.insetX = 12;
            s.insetY = 4;
            s.radius = 10;
            s.border = true;
            s.borderRgb = RGB(255, 255, 255);
            s.borderAlpha = 45;
            s.borderThickness = 1;
            s.shadow = true;
            s.shadowRgb = RGB(0, 0, 0);
            s.shadowAlpha = 90;
            s.shadowSpread = 6;
            break;
        case Preset::MinimalClear:
            s.defaultState.mode = Mode::Clear;
            s.defaultState.alpha = 0;
            s.floating = false;
            s.radius = 0;
            s.border = false;
            s.shadow = false;
            break;
        case Preset::Accent:
            s.useAccentColor = true;
            s.defaultState.mode = Mode::Acrylic;
            s.defaultState.alpha = 155;
            s.border = true;
            s.borderAlpha = 60;
            break;
        case Preset::Custom:
            break;
    }
}

static void LoadSettings() {
    Settings s;

    s.logLevel = iclamp(Wh_GetIntSetting(L"diagnostics.logLevel"), 0, 2);
    g_logLevel.store(s.logLevel);

    PCWSTR presetStr = Wh_GetStringSetting(L"preset");
    s.preset = ParsePreset(presetStr);
    Wh_FreeStringSetting(presetStr);

    LoadStyle(s.defaultState, L"defaultState", false);
    LoadStyle(s.maximizedState, L"maximizedState", true);
    LoadStyle(s.startMenuState, L"startMenuState", true);
    LoadStyle(s.taskViewSearchState, L"taskViewSearchState", true);

    s.transitionsEnabled = Wh_GetIntSetting(L"transitions.enabled") != 0;
    s.transitionMs = iclamp(Wh_GetIntSetting(L"transitions.durationMs"), 50, 1000);

    s.perAppEnabled = Wh_GetIntSetting(L"perAppRules.enabled") != 0;
    PCWSTR appsStr = Wh_GetStringSetting(L"perAppRules.apps");
    s.perAppList = ParseProcessList(appsStr);
    Wh_FreeStringSetting(appsStr);
    PCWSTR trigStr = Wh_GetStringSetting(L"perAppRules.trigger");
    s.perAppTrigger = (trigStr && _wcsicmp(trigStr, L"maximized") == 0) ? AppTrigger::Maximized
                                                                        : AppTrigger::Foreground;
    Wh_FreeStringSetting(trigStr);
    LoadStyle(s.perAppStyle, L"perAppRules", false);

    s.useSystemTheme = Wh_GetIntSetting(L"themeAndSchedule.useSystemTheme") != 0;
    {
        PCWSTR lc = Wh_GetStringSetting(L"themeAndSchedule.lightTintColor");
        if (!ParseHexColor(lc, &s.lightTintRgb, nullptr, nullptr)) s.lightTintRgb = RGB(240, 240, 245);
        Wh_FreeStringSetting(lc);

        PCWSTR dc = Wh_GetStringSetting(L"themeAndSchedule.darkTintColor");
        if (!ParseHexColor(dc, &s.darkTintRgb, nullptr, nullptr)) s.darkTintRgb = RGB(30, 30, 46);
        Wh_FreeStringSetting(dc);
    }
    s.useSchedule = Wh_GetIntSetting(L"themeAndSchedule.useSchedule") != 0;
    s.dayStartHour = iclamp(Wh_GetIntSetting(L"themeAndSchedule.dayStartHour"), 0, 23);
    s.nightStartHour = iclamp(Wh_GetIntSetting(L"themeAndSchedule.nightStartHour"), 0, 23);
    {
        PCWSTR nm = Wh_GetStringSetting(L"themeAndSchedule.nightMode");
        s.nightStyle.mode = ParseMode(nm);
        Wh_FreeStringSetting(nm);

        uint8_t nOpacity = static_cast<uint8_t>(
            iclamp(Wh_GetIntSetting(L"themeAndSchedule.nightOpacity"), 0, 255));
        PCWSTR nc = Wh_GetStringSetting(L"themeAndSchedule.nightTintColor");
        uint8_t na = 255;
        bool hasA = false;
        if (!ParseHexColor(nc, &s.nightStyle.rgb, &na, &hasA)) s.nightStyle.rgb = RGB(14, 14, 24);
        Wh_FreeStringSetting(nc);
        s.nightStyle.alpha = hasA ? na : nOpacity;
    }

    s.useAccentColor = Wh_GetIntSetting(L"accentColor.enabled") != 0;
    s.accentBrightness = iclamp(Wh_GetIntSetting(L"accentColor.brightnessOffset"), -100, 100);
    s.accentSaturation = iclamp(Wh_GetIntSetting(L"accentColor.saturationOffset"), -100, 100);

    s.hideBackgroundOnly = Wh_GetIntSetting(L"appearance.hideBackgroundOnly") != 0;
    s.radius = iclamp(Wh_GetIntSetting(L"appearance.cornerRadius"), 0, 64);
    s.floating = Wh_GetIntSetting(L"appearance.enableFloating") != 0;
    s.insetX = iclamp(Wh_GetIntSetting(L"appearance.insetX"), 0, 200);
    s.insetY = iclamp(Wh_GetIntSetting(L"appearance.insetY"), 0, 60);
    s.border = Wh_GetIntSetting(L"appearance.enableBorder") != 0;
    s.borderThickness = iclamp(Wh_GetIntSetting(L"appearance.borderThickness"), 1, 8);

    {
        PCWSTR bc = Wh_GetStringSetting(L"appearance.borderColor");
        bool hasAlpha = false;
        uint8_t a = 255;
        if (!ParseHexColor(bc, &s.borderRgb, &a, &hasAlpha)) {
            s.borderRgb = RGB(255, 255, 255);
            s.borderAlpha = 64;
        } else {
            s.borderAlpha = hasAlpha ? a : 180;
        }
        Wh_FreeStringSetting(bc);
    }

    s.gradientBorder = Wh_GetIntSetting(L"appearance.gradientBorder") != 0;
    {
        PCWSTR bc2 = Wh_GetStringSetting(L"appearance.borderColor2");
        bool hasAlpha = false;
        uint8_t a = 255;
        if (!ParseHexColor(bc2, &s.borderRgb2, &a, &hasAlpha)) {
            s.borderRgb2 = RGB(137, 180, 250);
            s.borderAlpha2 = 64;
        } else {
            s.borderAlpha2 = hasAlpha ? a : 180;
        }
        Wh_FreeStringSetting(bc2);
    }
    s.gradientAngle = Wh_GetIntSetting(L"appearance.gradientAngle") % 360;
    if (s.gradientAngle < 0) s.gradientAngle += 360;

    s.shadow = Wh_GetIntSetting(L"appearance.enableShadow") != 0;
    {
        PCWSTR sc = Wh_GetStringSetting(L"appearance.shadowColor");
        if (!ParseHexColor(sc, &s.shadowRgb, nullptr, nullptr)) s.shadowRgb = RGB(0, 0, 0);
        Wh_FreeStringSetting(sc);
    }
    s.shadowAlpha =
        static_cast<uint8_t>(iclamp(Wh_GetIntSetting(L"appearance.shadowOpacity"), 0, 255));
    s.shadowSpread = iclamp(Wh_GetIntSetting(L"appearance.shadowSpread"), 1, 20);
    s.autoContrast = Wh_GetIntSetting(L"appearance.autoContrast") != 0;
    s.extendUnderTaskbar = Wh_GetIntSetting(L"appearance.extendUnderTaskbar") != 0;

    s.hideShowDesktop = Wh_GetIntSetting(L"tweaks.hideShowDesktop") != 0;

    if (s.preset != Preset::Custom) {
        ApplyPresetDefaults(s);
    }

    std::lock_guard<std::mutex> lock(g_mutex);
    g_settings = s;
}

static Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Dynamic state detection
// ---------------------------------------------------------------------------

enum class Overlay { None, Start, Search, TaskView };

static bool GetProcessBaseName(DWORD pid, wchar_t* out, size_t cap) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return false;
    wchar_t path[MAX_PATH];
    DWORD len = MAX_PATH;
    BOOL ok = QueryFullProcessImageNameW(h, 0, path, &len);
    CloseHandle(h);
    if (!ok) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    wcsncpy(out, name, cap - 1);
    out[cap - 1] = L'\0';
    return true;
}

static bool MatchesAppList(const wchar_t* exe, const std::vector<std::wstring>& list) {
    if (!exe || !*exe) return false;
    for (const auto& item : list) {
        if (_wcsicmp(exe, item.c_str()) == 0) return true;
    }
    return false;
}

// Process names are language independent, unlike window titles.
static Overlay ClassifyForeground(wchar_t* outExe, size_t outExeCap) {
    if (outExe && outExeCap > 0) outExe[0] = L'\0';
    HWND fg = GetForegroundWindow();
    if (!fg) return Overlay::None;

    wchar_t cls[64] = {};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    if (wcscmp(cls, L"MultitaskingViewFrame") == 0) return Overlay::TaskView;

    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid || pid == GetCurrentProcessId()) return Overlay::None;

    wchar_t exe[MAX_PATH] = {};
    if (!GetProcessBaseName(pid, exe, ARRAYSIZE(exe))) return Overlay::None;
    if (outExe && outExeCap > 0) {
        wcsncpy(outExe, exe, outExeCap - 1);
        outExe[outExeCap - 1] = L'\0';
    }

    if (_wcsicmp(exe, L"StartMenuExperienceHost.exe") == 0) return Overlay::Start;
    if (_wcsicmp(exe, L"SearchApp.exe") == 0 || _wcsicmp(exe, L"SearchHost.exe") == 0 ||
        _wcsicmp(exe, L"SearchUI.exe") == 0) {
        return Overlay::Search;
    }
    return Overlay::None;
}

struct MaxEnumData {
    HMONITOR monitor;
    bool found;
    bool matchAppList;
    const std::vector<std::wstring>* apps;
};

static BOOL CALLBACK EnumMaximizedProc(HWND hwnd, LPARAM lParam) {
    auto* d = reinterpret_cast<MaxEnumData*>(lParam);
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || !IsZoomed(hwnd)) return TRUE;
    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;

    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
        cloaked) {
        return TRUE;
    }
    if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != d->monitor) return TRUE;

    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        return TRUE;
    }

    if (d->matchAppList && d->apps) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        wchar_t exe[MAX_PATH] = {};
        if (pid && GetProcessBaseName(pid, exe, ARRAYSIZE(exe)) &&
            MatchesAppList(exe, *d->apps)) {
            d->found = true;
            return FALSE;
        }
        return TRUE;
    }

    d->found = true;
    return FALSE;
}

static bool IsNightTime(const Settings& s) {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    int h = st.wHour;
    if (s.nightStartHour > s.dayStartHour) {
        return h >= s.nightStartHour || h < s.dayStartHour;
    }
    return h >= s.nightStartHour && h < s.dayStartHour;
}

static StateStyle ResolveStyle(HWND taskbar, const Settings& s, const wchar_t** outReason) {
    if (s.hideBackgroundOnly) {
        if (outReason) *outReason = L"hideBackgroundOnly";
        StateStyle clear;
        clear.mode = Mode::Clear;
        clear.alpha = 0;
        return clear;
    }

    wchar_t fgExe[MAX_PATH] = {};
    Overlay ov = ClassifyForeground(fgExe, ARRAYSIZE(fgExe));

    switch (ov) {
        case Overlay::Start:
            if (s.startMenuState.enabled) {
                if (outReason) *outReason = L"startMenu";
                return s.startMenuState;
            }
            break;
        case Overlay::Search:
        case Overlay::TaskView:
            if (s.taskViewSearchState.enabled) {
                if (outReason) *outReason = L"taskView/search";
                return s.taskViewSearchState;
            }
            break;
        default:
            break;
    }

    if (s.perAppEnabled && !s.perAppList.empty()) {
        if (s.perAppTrigger == AppTrigger::Foreground && MatchesAppList(fgExe, s.perAppList)) {
            if (outReason) *outReason = L"perApp(foreground)";
            return s.perAppStyle;
        }
        if (s.perAppTrigger == AppTrigger::Maximized) {
            MaxEnumData d{MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), false, true,
                          &s.perAppList};
            EnumWindows(EnumMaximizedProc, reinterpret_cast<LPARAM>(&d));
            if (d.found) {
                if (outReason) *outReason = L"perApp(maximized)";
                return s.perAppStyle;
            }
        }
    }

    if (s.maximizedState.enabled) {
        MaxEnumData d{MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), false, false, nullptr};
        EnumWindows(EnumMaximizedProc, reinterpret_cast<LPARAM>(&d));
        if (d.found) {
            if (outReason) *outReason = L"maximized";
            return s.maximizedState;
        }
    }

    StateStyle st = s.defaultState;
    const wchar_t* reason = L"default";

    if (s.useSchedule && IsNightTime(s)) {
        st = s.nightStyle;
        reason = L"schedule(night)";
    } else if (s.useSystemTheme) {
        const bool light = IsSystemLightTheme();
        st.rgb = light ? s.lightTintRgb : s.darkTintRgb;
        reason = light ? L"theme(light)" : L"theme(dark)";
    }

    if (s.useAccentColor) {
        COLORREF accent = st.rgb;
        if (ReadWindowsAccentColor(&accent)) {
            st.rgb = AdjustRgbSatBright(accent, s.accentSaturation, s.accentBrightness);
            reason = L"accentColor";
        }
    }

    if (s.autoContrast && (st.mode == Mode::Clear || st.mode == Mode::Blur)) {
        const bool light = IsSystemLightTheme();
        st.rgb = AdjustRgbSatBright(st.rgb, 0, light ? 15 : -15);
    }

    if (outReason) *outReason = reason;
    return st;
}

// ---------------------------------------------------------------------------
// Applying the look (all of this runs on the taskbar thread)
// ---------------------------------------------------------------------------

static DWORD MakeAbgr(COLORREF rgb, uint8_t a) {
    return (static_cast<DWORD>(a) << 24) | (static_cast<DWORD>(GetBValue(rgb)) << 16) |
           (static_cast<DWORD>(GetGValue(rgb)) << 8) | static_cast<DWORD>(GetRValue(rgb));
}

static void SetAccent(HWND hwnd, const ACCENT_POLICY& policy) {
    ACCENT_POLICY p = policy;
    WINDOWCOMPOSITIONATTRIBDATA data{};
    data.Attrib = 19;
    data.pvData = &p;
    data.cbData = sizeof(p);
    if (!g_swca(hwnd, &data) && g_logLevel.load() >= 1) {
        Wh_Log(L"SetWindowCompositionAttribute failed (err=%lu)", GetLastError());
    }
}

static void ApplyAccent(HWND hwnd, TaskbarInfo& info, const StateStyle& st) {
    if (!g_swca) return;

    ACCENT_POLICY p{};
    p.AccentFlags = 2;
    switch (st.mode) {
        case Mode::Normal:
            p.AccentState = ACCENT_DISABLED;
            p.AccentFlags = 0;
            break;
        case Mode::Clear:
            p.AccentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
            p.GradientColor = 0;
            break;
        case Mode::Blur:
            p.AccentState = ACCENT_ENABLE_BLURBEHIND;
            p.GradientColor = MakeAbgr(st.rgb, st.alpha);
            break;
        case Mode::Acrylic:
            p.AccentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
            // Alpha 0 with acrylic can glitch on Windows 10.
            p.GradientColor = MakeAbgr(st.rgb, st.alpha == 0 ? 1 : st.alpha);
            break;
        case Mode::Opaque:
            p.AccentState = ACCENT_ENABLE_GRADIENT;
            p.GradientColor = MakeAbgr(st.rgb, 255);
            break;
    }
    SetAccent(hwnd, p);

    const bool leavingStyled = info.hasApplied && info.appliedMode != Mode::Normal;
    info.hasApplied = true;
    info.appliedMode = st.mode;

    // Going back to Normal: ask Explorer to repaint with its own stock accent.
    if (st.mode == Mode::Normal && leavingStyled) {
        SendMessageW(hwnd, WM_THEMECHANGED, 0, 0);
    }
}

static void DestroyOverlay(TaskbarInfo& info) {
    if (info.overlay && IsWindow(info.overlay)) DestroyWindow(info.overlay);
    info.overlay = nullptr;
    info.hasOverlayKey = false;
}

static void ApplyTweaks(HWND taskbar, TaskbarInfo& info, const Settings& s) {
    HWND tray = FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (!tray) return;
    HWND showDesktop = FindWindowExW(tray, nullptr, L"TrayShowDesktopButtonWClass", nullptr);
    if (!showDesktop) return;

    if (s.hideShowDesktop) {
        if (!info.showDesktopHidden) {
            ShowWindow(showDesktop, SW_HIDE);
            info.showDesktopHidden = true;
        }
    } else if (info.showDesktopHidden) {
        ShowWindow(showDesktop, SW_SHOW);
        info.showDesktopHidden = false;
    }
}

// Draws an anti-aliased rounded-rect ring (solid or two-color gradient) and an
// optional soft outer shadow/glow into a premultiplied BGRA bitmap.
static bool RenderOverlay(HWND overlay, int x, int y, int w, int h, int radius,
                          const OverlayKey& k) {
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    HDC mem = CreateCompatibleDC(screen);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);

    bool ok = false;
    if (mem && bmp && bits) {
        auto* px = static_cast<uint32_t*>(bits);
        const float fw = static_cast<float>(w), fh = static_cast<float>(h);
        const float pad = k.shadow ? static_cast<float>(k.spread) : 0.f;
        const float pw = fw - pad * 2.f, ph = fh - pad * 2.f;
        const float fr = static_cast<float>(radius);
        const float ft = static_cast<float>(k.thick);
        const float hx = pw * 0.5f - fr, hy = ph * 0.5f - fr;

        const float r1 = GetRValue(k.rgb1), g1 = GetGValue(k.rgb1), b1 = GetBValue(k.rgb1);
        const float r2 = GetRValue(k.rgb2), g2 = GetGValue(k.rgb2), b2 = GetBValue(k.rgb2);
        const float a1 = k.a1 / 255.f, a2 = k.a2 / 255.f;

        const float sr = GetRValue(k.shadowRgb), sg = GetGValue(k.shadowRgb),
                    sb = GetBValue(k.shadowRgb);
        const float sa = k.shadowAlpha / 255.f;
        const float invSpread = k.spread > 0 ? (1.f / static_cast<float>(k.spread)) : 0.f;

        const float rad = static_cast<float>(k.angle) * 3.14159265f / 180.f;
        const float dirX = std::cos(rad), dirY = std::sin(rad);
        const float projSpan = (std::fabs(dirX) * fw + std::fabs(dirY) * fh) * 0.5f;
        const float invSpan = projSpan > 0.001f ? (1.f / (2.f * projSpan)) : 0.f;

        for (int j = 0; j < h; j++) {
            const float cy = static_cast<float>(j) + 0.5f - fh * 0.5f;
            const float qy = std::fabs(cy) - hy;
            for (int i = 0; i < w; i++) {
                const float cx = static_cast<float>(i) + 0.5f - fw * 0.5f;
                const float qx = std::fabs(cx) - hx;
                const float ox = qx > 0.f ? qx : 0.f, oy = qy > 0.f ? qy : 0.f;
                const float inside = (qx > qy ? qx : qy);
                const float d =
                    std::sqrt(ox * ox + oy * oy) + (inside < 0.f ? inside : 0.f) - fr;

                float outA = 0.f, outR = 0.f, outG = 0.f, outB = 0.f;

                // Soft outer shadow/glow (outside the shape, d > 0).
                if (k.shadow && d > 0.f && d < static_cast<float>(k.spread)) {
                    float falloff = 1.f - d * invSpread;
                    falloff *= falloff;  // smooth quadratic fade
                    const float sha = falloff * sa;
                    outA = sha;
                    outR = sr * sha;
                    outG = sg * sha;
                    outB = sb * sha;
                }

                // Anti-aliased border ring.
                if (k.border) {
                    const float ringCov = fclamp01(0.5f - d) - fclamp01(0.5f - (d + ft));
                    if (ringCov > 0.f) {
                        float t = 0.f;
                        if (k.gradient) {
                            t = fclamp01((cx * dirX + cy * dirY + projSpan) * invSpan);
                        }
                        const float ba = ringCov * (a1 + (a2 - a1) * t);
                        const float br = (r1 + (r2 - r1) * t) * ba;
                        const float bg = (g1 + (g2 - g1) * t) * ba;
                        const float bb = (b1 + (b2 - b1) * t) * ba;

                        // Premultiplied source-over composite.
                        const float invBa = 1.f - ba;
                        outR = br + outR * invBa;
                        outG = bg + outG * invBa;
                        outB = bb + outB * invBa;
                        outA = ba + outA * invBa;
                    }
                }

                const uint32_t ua = static_cast<uint32_t>(fclamp01(outA) * 255.f + 0.5f);
                const uint32_t ur = static_cast<uint32_t>(outR + 0.5f);
                const uint32_t ug = static_cast<uint32_t>(outG + 0.5f);
                const uint32_t ub = static_cast<uint32_t>(outB + 0.5f);
                px[j * w + i] = (ua << 24) | (ur << 16) | (ug << 8) | ub;
            }
        }

        HGDIOBJ old = SelectObject(mem, bmp);
        POINT dst{x, y};
        SIZE size{w, h};
        POINT src{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = UpdateLayeredWindow(overlay, screen, &dst, &size, mem, &src, 0, &bf, ULW_ALPHA) != 0;
        SelectObject(mem, old);
    }

    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return ok;
}

static void ApplyOverlay(HWND owner, TaskbarInfo& info, const Settings& s, int x, int y, int w,
                         int h, int r) {
    if (!s.border && !s.shadow) {
        DestroyOverlay(info);
        return;
    }

    if (!IsWindowVisible(owner)) {
        if (info.overlay && IsWindow(info.overlay)) ShowWindow(info.overlay, SW_HIDE);
        return;
    }

    const int pad = s.shadow ? s.shadowSpread : 0;
    const int ox = x - pad;
    const int oy = y - pad;
    const int ow = w + pad * 2;
    const int oh = h + pad * 2;

    const bool topmost = (GetWindowLongPtrW(owner, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    bool created = false;

    if (!info.overlay || !IsWindow(info.overlay)) {
        // A STATIC window needs no custom class or window procedure, so nothing of ours
        // stays registered after the mod unloads. Owned by the taskbar so it stays above it.
        info.overlay = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"Static",
            L"", WS_POPUP, ox, oy, ow, oh, owner, nullptr, GetModuleHandleW(nullptr), nullptr);
        info.hasOverlayKey = false;
        created = true;
        if (!info.overlay) {
            if (g_logLevel.load() >= 1) {
                Wh_Log(L"Failed to create overlay window (err=%lu)", GetLastError());
            }
            return;
        }
    }

    OverlayKey key;
    key.w = ow;
    key.h = oh;
    key.r = r;
    key.thick = imin(s.borderThickness, imax(1, imin(w, h) / 2));
    key.border = s.border;
    key.gradient = s.gradientBorder;
    key.shadow = s.shadow;
    key.rgb1 = s.borderRgb;
    key.rgb2 = s.borderRgb2;
    key.shadowRgb = s.shadowRgb;
    key.a1 = s.borderAlpha;
    key.a2 = s.borderAlpha2;
    key.shadowAlpha = s.shadowAlpha;
    key.angle = s.gradientAngle;
    key.spread = s.shadowSpread;

    if (!info.hasOverlayKey || !(key == info.overlayKey)) {
        if (RenderOverlay(info.overlay, ox, oy, ow, oh, r, key)) {
            info.overlayKey = key;
            info.hasOverlayKey = true;
        }
    }

    UINT flags = SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW;
    HWND insertAfter = nullptr;
    if (created || topmost != info.overlayTopmost) {
        insertAfter = topmost ? HWND_TOPMOST : HWND_NOTOPMOST;
        info.overlayTopmost = topmost;
    } else {
        flags |= SWP_NOZORDER;
    }
    SetWindowPos(info.overlay, insertAfter, ox, oy, 0, 0, flags);
}

static void ApplyShape(HWND hwnd, TaskbarInfo& info, const Settings& s) {
    RECT wr{};
    if (!GetWindowRect(hwnd, &wr)) return;
    const int w = wr.right - wr.left;
    const int h = wr.bottom - wr.top;
    if (w <= 0 || h <= 0) return;

    if (!s.floating && s.radius <= 0 && !s.shadow && !s.border) {
        if (info.hasRegion) {
            SetWindowRgn(hwnd, nullptr, TRUE);
            info.hasRegion = false;
        }
        DestroyOverlay(info);
        return;
    }

    // The window itself is never moved or resized. We only clip what is visible.
    int ix = s.floating ? s.insetX : 0;
    int iy = s.floating ? s.insetY : 0;
    ix = imin(ix, imax(0, (w - 64) / 2));
    iy = imin(iy, imax(0, (h - 16) / 2));
    const int pw = w - 2 * ix;
    const int ph = h - 2 * iy;
    const int r = imin(s.radius, imin(pw, ph) / 2);

    ShapeKey key;
    key.w = w;
    key.h = h;
    key.ix = ix;
    key.iy = iy;
    key.r = r;

    if (!s.floating && s.radius <= 0) {
        if (info.hasRegion) {
            SetWindowRgn(hwnd, nullptr, TRUE);
            info.hasRegion = false;
        }
    } else if (!info.hasRegion || !(key == info.regionKey)) {
        // Only touch the region when something changed: SetWindowRgn can itself cause
        // window-pos messages, and Explorer repaints the whole bar when it changes.
        HRGN rgn = r > 0 ? CreateRoundRectRgn(ix, iy, ix + pw + 1, iy + ph + 1, r * 2, r * 2)
                         : CreateRectRgn(ix, iy, ix + pw, iy + ph);
        if (rgn) {
            if (SetWindowRgn(hwnd, rgn, TRUE)) {  // the system owns rgn on success
                info.hasRegion = true;
                info.regionKey = key;
            } else {
                DeleteObject(rgn);
                if (g_logLevel.load() >= 1) Wh_Log(L"SetWindowRgn failed");
            }
        }
    }

    ApplyOverlay(hwnd, info, s, wr.left + ix, wr.top + iy, pw, ph, r);
}

// Windows reserves the taskbar strip, so maximized apps stop above it and only the
// wallpaper is behind a transparent taskbar. Setting the monitor's work area to the
// whole monitor lets apps extend underneath, so Blur/Acrylic/Clear show the app.
static void RestoreWorkArea(TaskbarInfo& info) {
    if (!info.workAreaExtended) return;
    info.workAreaExtended = false;

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!info.extendedMonitor || !GetMonitorInfoW(info.extendedMonitor, &mi)) return;

    // Only undo it if the work area is still the one we set. If it differs, Explorer
    // has already recomputed it and there is nothing to restore.
    if (!EqualRect(&mi.rcWork, &mi.rcMonitor)) return;

    RECT original = info.savedWork;
    if (!SystemParametersInfoW(SPI_SETWORKAREA, 0, &original, SPIF_SENDCHANGE) &&
        g_logLevel.load() >= 1) {
        Wh_Log(L"Failed to restore the work area (err=%lu)", GetLastError());
    }
}

static void ApplyWorkArea(HWND hwnd, TaskbarInfo& info, const Settings& s) {
    if (!s.extendUnderTaskbar) {
        RestoreWorkArea(info);
        info.waWarned = false;
        return;
    }

    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!mon || !GetMonitorInfoW(mon, &mi)) return;

    // Already full screen (we set it, or the taskbar is auto-hidden): nothing to do.
    // This also stops the WM_SETTINGCHANGE we cause from looping.
    if (EqualRect(&mi.rcWork, &mi.rcMonitor)) return;

    // If Explorer keeps resetting the work area, stop after a few tries instead of
    // fighting it forever.
    const DWORD now = GetTickCount();
    if (now - info.waWindowStart > 2000) {
        info.waWindowStart = now;
        info.waAttempts = 0;
    }
    if (info.waAttempts >= 4) {
        if (!info.waWarned && g_logLevel.load() >= 1) {
            Wh_Log(L"Explorer keeps resetting the work area; pausing the extension");
        }
        info.waWarned = true;
        return;
    }
    info.waAttempts++;

    // rcWork is Explorer's real work area right now, so remember it for restoring.
    RECT target = mi.rcMonitor;
    const RECT previous = mi.rcWork;
    if (SystemParametersInfoW(SPI_SETWORKAREA, 0, &target, SPIF_SENDCHANGE)) {
        info.savedWork = previous;
        info.extendedMonitor = mon;
        info.workAreaExtended = true;
    } else if (g_logLevel.load() >= 1) {
        Wh_Log(L"Failed to extend the work area (err=%lu)", GetLastError());
    }
}

static void StopAnimTimer(HWND hwnd, TaskbarInfo& info) {
    if (info.animating) {
        KillTimer(hwnd, kAnimTimerId);
        info.animating = false;
    }
}

static void StepAnimation(HWND hwnd, TaskbarInfo& info) {
    const DWORD elapsed = GetTickCount() - info.animStartTick;
    const float t = info.animDurationMs > 0
                        ? static_cast<float>(elapsed) / static_cast<float>(info.animDurationMs)
                        : 1.f;
    if (t >= 1.f) {
        info.style = info.animTo;
        ApplyAccent(hwnd, info, info.style);
        StopAnimTimer(hwnd, info);
        return;
    }
    // Ease-out quadratic.
    const float e = 1.f - (1.f - t) * (1.f - t);
    StateStyle cur = info.animTo;
    cur.rgb = LerpColor(info.animFrom.rgb, info.animTo.rgb, e);
    cur.alpha = static_cast<uint8_t>(
        iclamp(static_cast<int>(info.animFrom.alpha +
                                (info.animTo.alpha - info.animFrom.alpha) * e + 0.5f),
               0, 255));
    ApplyAccent(hwnd, info, cur);
}

// recompute = true re-evaluates the dynamic state (Start open, maximized window...).
static void Refresh(HWND hwnd, TaskbarInfo& info, bool recompute, bool accent) {
    if (g_uninitializing.load() || info.busy || !IsWindow(hwnd)) return;
    info.busy = true;

    const Settings s = GetSettings();
    if (recompute || !info.hasStyle) {
        const wchar_t* reason = L"default";
        StateStyle next = ResolveStyle(hwnd, s, &reason);

        if (g_logLevel.load() >= 2 && info.lastReason != reason) {
            Wh_Log(L"Taskbar %p -> state '%s' (mode=%d, alpha=%u)", hwnd, reason,
                   static_cast<int>(next.mode), static_cast<unsigned>(next.alpha));
            info.lastReason = reason;
        }

        const bool changed = !info.hasStyle || next.mode != info.style.mode ||
                             next.rgb != info.style.rgb || next.alpha != info.style.alpha;
        if (s.transitionsEnabled && info.hasStyle && changed && next.mode != Mode::Normal &&
            info.style.mode != Mode::Normal && next.mode != Mode::Clear) {
            info.animFrom = info.style;
            info.animTo = next;
            info.animStartTick = GetTickCount();
            info.animDurationMs = s.transitionMs;
            if (!info.animating) {
                SetTimer(hwnd, kAnimTimerId, kAnimIntervalMs, nullptr);
                info.animating = true;
            }
            info.style = next;
            accent = false;
        } else {
            StopAnimTimer(hwnd, info);
            info.style = next;
            info.hasStyle = true;
            accent = true;
        }
    }

    if (accent) ApplyAccent(hwnd, info, info.style);
    ApplyShape(hwnd, info, s);
    ApplyTweaks(hwnd, info, s);
    ApplyWorkArea(hwnd, info, s);

    info.busy = false;
}

static void Restore(HWND hwnd, TaskbarInfo& info) {
    info.busy = true;  // stop our own handlers re-applying while we undo things
    StopAnimTimer(hwnd, info);
    RestoreWorkArea(info);

    // Restore the Show desktop button if we hid it.
    if (info.showDesktopHidden) {
        HWND tray = FindWindowExW(hwnd, nullptr, L"TrayNotifyWnd", nullptr);
        HWND showDesktop =
            tray ? FindWindowExW(tray, nullptr, L"TrayShowDesktopButtonWClass", nullptr) : nullptr;
        if (showDesktop) ShowWindow(showDesktop, SW_SHOW);
        info.showDesktopHidden = false;
    }

    DestroyOverlay(info);
    if (info.hasRegion) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        info.hasRegion = false;
    }
    if (g_swca) {
        ACCENT_POLICY p{};
        p.AccentState = ACCENT_DISABLED;
        SetAccent(hwnd, p);
    }
    // Explorer applies its stock look again when it handles this.
    SendMessageW(hwnd, WM_THEMECHANGED, 0, 0);
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

// ---------------------------------------------------------------------------
// Taskbar subclass (runs on the taskbar's thread)
// Windhawk's subclass callback has 5 parameters (no uIdSubclass).
// ---------------------------------------------------------------------------

static LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                            DWORD_PTR dwRefData) {
    auto* info = reinterpret_cast<TaskbarInfo*>(dwRefData);

    // Registered messages are not compile-time constants, so they can't be case labels.
    if (g_msgRefresh && uMsg == g_msgRefresh) {
        if (info) Refresh(hWnd, *info, true, true);
        return 0;
    }
    if (g_msgCleanup && uMsg == g_msgCleanup) {
        if (info) Restore(hWnd, *info);
        return 0;
    }
    // Only swallow the timer while our own animation owns it, so we never steal
    // a timer that Explorer set with the same id.
    if (uMsg == WM_TIMER && wParam == kAnimTimerId && info && info->animating) {
        if (!g_uninitializing.load()) StepAnimation(hWnd, *info);
        return 0;
    }

    if (uMsg == WM_NCDESTROY) {
        if (info) StopAnimTimer(hWnd, *info);
        LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

        bool owned = false;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            auto it = g_taskbars.find(hWnd);
            if (it != g_taskbars.end()) {
                g_taskbars.erase(it);
                owned = true;  // otherwise Wh_ModUninit already took ownership
            }
        }
        if (owned && info) {
            DestroyOverlay(*info);
            delete info;
        }
        return res;
    }

    LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
    if (g_uninitializing.load() || !info) return res;

    switch (uMsg) {
        case WM_DWMCOMPOSITIONCHANGED:
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
        case WM_DISPLAYCHANGE:
            // Explorer may have re-applied its own accent, so push ours again.
            Refresh(hWnd, *info, false, true);
            break;
        case WM_WINDOWPOSCHANGED:
            // Size, position (auto-hide) and z-order (fullscreen apps) changes.
            Refresh(hWnd, *info, false, false);
            break;
    }
    return res;
}

// ---------------------------------------------------------------------------
// Taskbar discovery
// ---------------------------------------------------------------------------

static void TrackTaskbar(HWND hwnd) {
    if (g_uninitializing.load() || !hwnd) return;

    auto* info = new TaskbarInfo();
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_taskbars.count(hwnd)) {
            delete info;
            return;
        }
        g_taskbars[hwnd] = info;
    }

    // Works from any thread: Wh_ModInit runs on a Windhawk thread, not Explorer's.
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc,
                                                       reinterpret_cast<DWORD_PTR>(info))) {
        if (g_logLevel.load() >= 1) Wh_Log(L"Failed to subclass taskbar window %p", hwnd);
        std::lock_guard<std::mutex> lock(g_mutex);
        g_taskbars.erase(hwnd);
        delete info;
        return;
    }
    PostMessageW(hwnd, g_msgRefresh, 0, 0);
}

static BOOL CALLBACK EnumTaskbarsProc(HWND hwnd, LPARAM) {
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 &&
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        TrackTaskbar(hwnd);
    }
    return TRUE;
}

static void TrackExistingTaskbars() {
    TrackTaskbar(FindWindowW(L"Shell_TrayWnd", nullptr));
    EnumWindows(EnumTaskbarsProc, 0);
}

static void PostRefreshAll() {
    std::vector<HWND> list;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto& kv : g_taskbars) list.push_back(kv.first);
    }
    for (HWND h : list) PostMessageW(h, g_msgRefresh, 0, 0);
}

// Catches taskbars created later (monitor plugged in, taskbar recreated).
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original = nullptr;

static HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style,
                                        int x, int y, int w, int h, HWND parent, HMENU menu,
                                        HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, cls, name, style, x, y, w, h, parent, menu,
                                         inst, param);
    if (hwnd && cls && !IS_INTRESOURCE(cls) && !g_uninitializing.load() &&
        (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
        TrackTaskbar(hwnd);
    }
    return hwnd;
}

// ---------------------------------------------------------------------------
// Worker thread: event driven, no polling
// ---------------------------------------------------------------------------

static constexpr UINT kDebounceMs = 40;
static UINT_PTR g_debounceTimer = 0;              // worker thread only
static std::unordered_set<HWND> g_zoomedWindows;  // worker thread only

static void ScheduleRefresh() {
    if (!g_debounceTimer) g_debounceTimer = SetTimer(nullptr, 0, kDebounceMs, nullptr);
}

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                  LONG idChild, DWORD, DWORD) {
    if (g_uninitializing.load()) return;

    switch (event) {
        case EVENT_SYSTEM_FOREGROUND:
        case EVENT_SYSTEM_MINIMIZESTART:
        case EVENT_SYSTEM_MINIMIZEEND:
            ScheduleRefresh();
            break;

        case EVENT_OBJECT_CLOAKED:
        case EVENT_OBJECT_UNCLOAKED:
            if (idObject == OBJID_WINDOW) ScheduleRefresh();
            break;

        case EVENT_OBJECT_DESTROY:
            if (idObject == OBJID_WINDOW && hwnd && g_zoomedWindows.erase(hwnd)) {
                ScheduleRefresh();
            }
            break;

        case EVENT_OBJECT_LOCATIONCHANGE: {
            // Fires constantly while windows move, so only react when a top-level
            // window actually changes between maximized and not maximized.
            if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) break;
            if (GetAncestor(hwnd, GA_ROOT) != hwnd) break;
            const bool zoomed = IsZoomed(hwnd) != 0;
            const bool was = g_zoomedWindows.count(hwnd) != 0;
            if (zoomed != was) {
                if (zoomed) g_zoomedWindows.insert(hwnd);
                else g_zoomedWindows.erase(hwnd);
                ScheduleRefresh();
            }
            break;
        }
    }
}

static DWORD WINAPI WorkerThreadProc(LPVOID param) {
    HANDLE ready = static_cast<HANDLE>(param);
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the queue

    const DWORD flags = WINEVENT_OUTOFCONTEXT;
    HWINEVENTHOOK hooks[5] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEventProc,
                        0, 0, flags),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr,
                        WinEventProc, 0, 0, flags),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY, nullptr, WinEventProc, 0, 0,
                        flags),
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                        WinEventProc, 0, 0, flags),
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEventProc, 0,
                        0, flags),
    };
    SetEvent(ready);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_TIMER && msg.hwnd == nullptr && g_debounceTimer &&
            msg.wParam == g_debounceTimer) {
            KillTimer(nullptr, g_debounceTimer);
            g_debounceTimer = 0;
            PostRefreshAll();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_debounceTimer) {
        KillTimer(nullptr, g_debounceTimer);
        g_debounceTimer = 0;
    }
    for (HWINEVENTHOOK h : hooks) {
        if (h) UnhookWinEvent(h);
    }
    g_zoomedWindows.clear();
    return 0;
}

static bool StartWorker() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) return false;

    g_worker = CreateThread(nullptr, 0, WorkerThreadProc, ready, 0, &g_workerId);
    if (!g_worker) {
        CloseHandle(ready);
        return false;
    }
    WaitForSingleObject(ready, 3000);
    CloseHandle(ready);
    return true;
}

static void StopWorker() {
    if (!g_worker) return;
    PostThreadMessageW(g_workerId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_worker, 5000);
    CloseHandle(g_worker);
    g_worker = nullptr;
    g_workerId = 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

static DWORD GetWindowsBuild() {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return 0;
    auto fn = reinterpret_cast<RtlGetVersion_t>(
        reinterpret_cast<void*>(GetProcAddress(ntdll, "RtlGetVersion")));
    if (!fn) return 0;
    OSVERSIONINFOW vi{};
    vi.dwOSVersionInfoSize = sizeof(vi);
    return fn(&vi) == 0 ? vi.dwBuildNumber : 0;
}

BOOL Wh_ModInit() {
    const DWORD build = GetWindowsBuild();
    if (build >= 22000) {
        Wh_Log(L"Windows 11 (build %lu) detected. This mod is for Windows 10 only.", build);
        return FALSE;
    }

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    g_swca = user32 ? reinterpret_cast<PFN_SetWindowCompositionAttribute>(reinterpret_cast<void*>(
                          GetProcAddress(user32, "SetWindowCompositionAttribute")))
                    : nullptr;
    if (!g_swca) {
        Wh_Log(L"SetWindowCompositionAttribute not found");
        return FALSE;
    }

    g_uninitializing = false;
    g_msgRefresh = RegisterWindowMessageW(L"Win10TaskbarStyler.Refresh");
    g_msgCleanup = RegisterWindowMessageW(L"Win10TaskbarStyler.Cleanup");
    if (!g_msgRefresh || !g_msgCleanup) return FALSE;

    LoadSettings();
    if (g_logLevel.load() >= 1) {
        Wh_Log(L"Initialized Windows 10 Taskbar Styler v1.3.0 (build %lu)", build);
    }

    Wh_SetFunctionHook(reinterpret_cast<void*>(CreateWindowExW),
                       reinterpret_cast<void*>(CreateWindowExW_Hook),
                       reinterpret_cast<void**>(&CreateWindowExW_Original));

    TrackExistingTaskbars();

    if (!StartWorker()) {
        if (g_logLevel.load() >= 1) {
            Wh_Log(L"Failed to start the event thread. Dynamic states will not update.");
        }
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    PostRefreshAll();
}

void Wh_ModUninit() {
    g_uninitializing = true;
    StopWorker();

    std::unordered_map<HWND, TaskbarInfo*> taskbars;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        taskbars.swap(g_taskbars);  // from here on this function owns the infos
    }

    for (auto& kv : taskbars) {
        HWND hwnd = kv.first;
        if (IsWindow(hwnd)) {
            // Undo everything on the taskbar's own thread (overlay, region, accent).
            DWORD_PTR result = 0;
            SendMessageTimeoutW(hwnd, g_msgCleanup, 0, 0, SMTO_ABORTIFHUNG, 3000, &result);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc);
        }
        delete kv.second;
    }
}
