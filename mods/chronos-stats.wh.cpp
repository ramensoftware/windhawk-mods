// ==WindhawkMod==
// @id              chronos-stats
// @name            Chronos Stats
// @description     Minimal clock & date plus circular CPU & RAM gauges (with >75% alert highlight) on BOTH the Windows 11 Lock Screen and Desktop.
// @version         1.0.0
// @author          Ashok Maru
// @github          https://github.com/maruashok
// @license         GPL-3.0-only
// @include         LockApp.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -lgdi32 -luser32 -lole32 -loleaut32 -lruntimeobject -lpowrprof -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chronos Stats

Brings a clean **Clock & Date widget** and **circular CPU & RAM ring gauges** (with built-in vector chip/memory icons and automatic **>75% highlight glow**) to **both**:
- **Windows 11 Lock Screen** (`LockApp.exe` — UWP XAML overlay; never touches `LogonUI.exe` / `winlogon.exe`)
- **Windows 11 Desktop / Home Screen** (`explorer.exe` — click-through Direct2D overlay running on `Progman`'s thread)

## Preview
![Chronos Stats Preview](https://raw.githubusercontent.com/maruashok/ChronosStats/main/screenshots/preview.jpg)

## Why a Separate Mod?
Existing mods handle the Lock Screen and Desktop separately, with different styles and settings. **Chronos Stats** combines both screens into one lightweight mod with matching circular vector CPU & RAM ring gauges, automatic high-usage alert glow, shared hex colors/fonts/date formats, and independent 9-point placement per screen.

## Features
- **Separate 9-Point Positioning:** Independent `top` / `middle` / `bottom` × `left` / `center` / `right` selectors for **Lock Screen** and **Desktop** (defaulting to horizontal center line: `middle-left` and `middle-right`). If two groups share the same anchor, they stack cleanly.
- **Windows Font Picker:** Dropdown populated with built-in Windows fonts, plus `Custom` for any extra font installed on your system.
- **Custom Color Codes:** Hex colors (`#RGB`, `#RRGGBB`, `#AARRGGBB`) for text/pill, accent (date highlight & normal rings), pill ink, and high-usage highlight.
- **Per-Module Toggles:** Independently enable/disable **Time**, **Date**, **CPU**, **RAM**, **Lock Screen**, and **Desktop**.
- **Date Formats:** 8 presets including `Default` (`Saturday` / `December 26th.`), `Uppercase Spaced` (`SATURDAY` / `26 DECEMBER, 2026.`), numeric formats, ISO, and `Custom` Windows date patterns, plus a separate **Time Separator** (`:` or `.`).
- **Built-in Vector Icons:** Microchip (CPU) and memory stick (RAM) are drawn as crisp vector paths — no icon font installation needed.
- **Low Overhead:** Cached Direct2D brushes/text formats, skipped unchanged frames, and automatic pause when the display is off, asleep, or (on Desktop) when a fullscreen app/game is active.

## Security & Compatibility
- Exclusively targets `LockApp.exe` (Lock Screen UI) and `explorer.exe` (Desktop). It **never** injects into `LogonUI.exe` or `winlogon.exe` (Secure Desktop), keeping sign-in untouched.
- The Desktop overlay runs on `Progman`'s own thread (no cross-thread window owner), is click-through, stays visible on `Win + D`, and remains below normal app windows.
- Disables cleanly and restores Windows Lock Screen clock/widgets using `ReadLocalValue`/`ClearValue` so Windows' own bindings stay intact.

## Limitations & Tips
- **Primary monitor only:** Desktop layout uses the primary monitor's work area (`SPI_GETWORKAREA`).
- **Above desktop icons (click-through):** The Desktop overlay sits directly above `Progman` so it survives `Win + D` reliably; clicks always pass straight through to desktop icons.
- **Disable other lock-screen clock mods** (such as `Lock Screen Clock Styler`) so they do not compete with Chronos Stats.
- **Font tip for Lock Screen:** `LockApp.exe` runs inside an AppContainer and can only load fonts installed system-wide in `C:\Windows\Fonts`. Per-user fonts work on Desktop immediately and on the Lock Screen once installed system-wide.

## Credits & License
Licensed under **GPL-3.0-only**. The `LockApp.exe` UI-thread marshalling, visual-tree scanning, and local-value tracking helpers are adapted from [Lock Screen Clock Styler](https://github.com/ali0zdas/windhawk-mod-lock-screen-clock-styler) by **ali0zdas** (`GPL-3.0-only`). The `RunFromWindowThread` / `GetCurrentModuleHandle` pattern follows [Desktop Live Overlay](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/desktop-live-overlay.wh.cpp).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
    - enableOnLockScreen: true
      $name: "Enable on Lock Screen"
      $description: "Show the widgets on the Windows 11 Lock Screen (LockApp.exe)."
    - enableOnDesktop: true
      $name: "Enable on Desktop (Home Screen)"
      $description: "Show the click-through widgets on the Windows Desktop (explorer.exe)."
    - hideDefaultLockWidgets: true
      $name: "Hide Default Lock Screen Widgets"
      $description: "Hide Windows' default Lock Screen cards and weather/status widgets."
    - pauseOnFullscreen: true
      $name: "Pause Desktop Updates in Fullscreen"
      $description: "Pause Desktop widget repaints while playing games or running fullscreen apps."
  $name: "General"
  $description: "Choose where the widgets appear and power/widget behavior."

- Modules:
    - enableTime: true
      $name: "Show Time Pill"
      $description: "Show or hide the time pill."
    - enableDate: true
      $name: "Show Date & Weekday"
      $description: "Show or hide the weekday and date lines."
    - enableCPU: true
      $name: "Show CPU Circle Gauge"
      $description: "Show or hide the circular CPU gauge."
    - enableRAM: true
      $name: "Show RAM Circle Gauge"
      $description: "Show or hide the circular RAM gauge."
  $name: "Modules"
  $description: "Turn individual modules on or off independently."

- LockScreenPosition:
    - clockPosition: middle-left
      $name: "Clock & Date Position"
      $description: "Anchor position for Clock & Date on the Lock Screen."
      $options:
        - top-left: "Top Left"
        - top-center: "Top Center"
        - top-right: "Top Right"
        - middle-left: "Middle Left"
        - middle-center: "Middle Center"
        - middle-right: "Middle Right"
        - bottom-left: "Bottom Left"
        - bottom-center: "Bottom Center"
        - bottom-right: "Bottom Right"
    - statsPosition: middle-right
      $name: "CPU & RAM Position"
      $description: "Anchor position for CPU & RAM circles on the Lock Screen. Stacks cleanly if equal to Clock & Date Position."
      $options:
        - top-left: "Top Left"
        - top-center: "Top Center"
        - top-right: "Top Right"
        - middle-left: "Middle Left"
        - middle-center: "Middle Center"
        - middle-right: "Middle Right"
        - bottom-left: "Bottom Left"
        - bottom-center: "Bottom Center"
        - bottom-right: "Bottom Right"
  $name: "Lock Screen Position"
  $description: "9-point anchor positions for the Windows 11 Lock Screen."

- DesktopPosition:
    - clockPosition: middle-left
      $name: "Clock & Date Position"
      $description: "Anchor position for Clock & Date on the Desktop."
      $options:
        - top-left: "Top Left"
        - top-center: "Top Center"
        - top-right: "Top Right"
        - middle-left: "Middle Left"
        - middle-center: "Middle Center"
        - middle-right: "Middle Right"
        - bottom-left: "Bottom Left"
        - bottom-center: "Bottom Center"
        - bottom-right: "Bottom Right"
    - statsPosition: middle-right
      $name: "CPU & RAM Position"
      $description: "Anchor position for CPU & RAM circles on the Desktop. Stacks cleanly if equal to Clock & Date Position."
      $options:
        - top-left: "Top Left"
        - top-center: "Top Center"
        - top-right: "Top Right"
        - middle-left: "Middle Left"
        - middle-center: "Middle Center"
        - middle-right: "Middle Right"
        - bottom-left: "Bottom Left"
        - bottom-center: "Bottom Center"
        - bottom-right: "Bottom Right"
  $name: "Desktop (Home Screen) Position"
  $description: "9-point anchor positions for your Desktop (above the taskbar)."

- Layout:
    - marginX: 54
      $name: "Horizontal Edge Margin (px)"
      $description: "Equal outer spacing from the left and right edges."
    - marginY: 48
      $name: "Vertical Edge Margin (px)"
      $description: "Outer spacing from the top and bottom edges (above taskbar on Desktop)."
    - verticalOffset: 0
      $name: "Vertical Offset (px)"
      $description: "Fine-tune both groups up (negative) or down (positive)."
    - scalePercent: 100
      $name: "Scale (%)"
      $description: "Overall size multiplier for both widgets (60-180 recommended)."
  $name: "Layout & Scale"
  $description: "Adjust outer margins, vertical offset, and overall size."

- Fonts:
    - fontFamily: "Segoe UI Variable Display"
      $name: "Primary Font"
      $description: "Pick an installed Windows font or choose Custom to type any font name below."
      $options:
        - Segoe UI Variable Display: "Segoe UI Variable Display"
        - Segoe UI Variable Text: "Segoe UI Variable Text"
        - Segoe UI: "Segoe UI"
        - Segoe UI Light: "Segoe UI Light"
        - Bahnschrift: "Bahnschrift"
        - Calibri: "Calibri"
        - Candara: "Candara"
        - Cascadia Code: "Cascadia Code"
        - Cascadia Mono: "Cascadia Mono"
        - Consolas: "Consolas"
        - Corbel: "Corbel"
        - Courier New: "Courier New"
        - Gabriola: "Gabriola"
        - Georgia: "Georgia"
        - Impact: "Impact"
        - Lucida Console: "Lucida Console"
        - Palatino Linotype: "Palatino Linotype"
        - Tahoma: "Tahoma"
        - Trebuchet MS: "Trebuchet MS"
        - Verdana: "Verdana"
        - custom: "Custom (uses Custom Primary Font below)"
    - customFontFamily: ""
      $name: "Custom Primary Font"
      $description: "Typed font name used when Primary Font is set to Custom."
    - weekdayFontFamily: ""
      $name: "Weekday Font Override"
      $description: "Optional separate font for the weekday line."
      $options:
        - "": "Same as Primary Font"
        - Segoe UI Variable Display: "Segoe UI Variable Display"
        - Segoe UI Light: "Segoe UI Light"
        - Bahnschrift: "Bahnschrift"
        - Cascadia Code: "Cascadia Code"
        - Consolas: "Consolas"
        - Georgia: "Georgia"
        - Impact: "Impact"
        - Trebuchet MS: "Trebuchet MS"
        - Verdana: "Verdana"
        - custom: "Custom (uses Custom Weekday Font below)"
    - customWeekdayFontFamily: ""
      $name: "Custom Weekday Font"
      $description: "Typed font name used when Weekday Font Override is set to Custom."
  $name: "Fonts"
  $description: "Choose from installed Windows fonts or type a custom font name."

- Colors:
    - primaryColor: "#FFF2D4"
      $name: "Primary Color (Hex)"
      $description: "Warm ivory text, pill background, and translucent ring track."
    - accentColor: "#E11923"
      $name: "Accent Color (Hex)"
      $description: "Date highlight and normal CPU/RAM progress ring color."
    - pillTextColor: "#180A02"
      $name: "Time Pill Text Color (Hex)"
      $description: "Clock text and icon color inside the time pill."
    - alertColor: "#FF9628"
      $name: "High Usage Highlight Color (Hex)"
      $description: "Ring, halo glow, icon, and percentage color when CPU or RAM exceeds the threshold."
    - alertThreshold: 75
      $name: "Highlight Threshold (%)"
      $description: "Trigger high-usage highlight above this percentage (1-100)."
  $name: "Colors & High Usage Highlight"
  $description: "Hex color codes (#RGB, #RRGGBB, or #AARRGGBB) and alert threshold."

- TimeAndDate:
    - use24Hour: false
      $name: "Use 24-Hour Clock"
      $description: "Show 24-hour time instead of 12-hour AM/PM format."
    - timeSeparator: dot
      $name: "Time Separator"
      $description: "Character shown between hours, minutes, and seconds."
      $options:
        - dot: "Dot (10.45 AM)"
        - colon: "Colon (10:45 AM)"
    - showSeconds: false
      $name: "Show Seconds"
      $description: "Show live seconds inside the time pill."
    - dateFormat: default
      $name: "Date Format"
      $description: "Choose a date format preset or Custom."
      $options:
        - default: "Default (Saturday / December 26th.)"
        - uppercase_spaced: "Uppercase Spaced (SATURDAY / 26 DECEMBER, 2026.)"
        - weekday_month_day: "Weekday + Month Day (Saturday / December 26)"
        - day_month_year: "Day Month, Year (26 December, 2026)"
        - numeric_dmy: "Numeric DD/MM/YYYY (26/12/2026)"
        - numeric_mdy: "Numeric MM/DD/YYYY (12/26/2026)"
        - iso: "ISO YYYY-MM-DD (2026-12-26)"
        - custom: "Custom (uses Custom Date Format below)"
    - customDateFormat: "ddd, dd MMM yyyy"
      $name: "Custom Date Format"
      $description: "Windows date format picture (used when Date Format is set to Custom)."
  $name: "Time & Date Format"
  $description: "Clock format and date display pattern."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#undef GetCurrentTime
#include <d2d1.h>
#include <dwrite.h>
#include <dwrite_1.h>
#include <powrprof.h>
#include <shellapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cwctype>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace wu = winrt::Windows::UI;
namespace wuf = winrt::Windows::Foundation;
namespace wut = winrt::Windows::UI::Text;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxd = winrt::Windows::UI::Xaml::Documents;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;

// MinGW-w64 fallback definitions for power notification callbacks
#ifndef DEVICE_NOTIFY_CALLBACK
#define DEVICE_NOTIFY_CALLBACK 2
#endif
#ifndef PBT_APMSUSPEND
#define PBT_APMSUSPEND 0x0004
#endif
#ifndef PBT_APMRESUMEAUTOMATIC
#define PBT_APMRESUMEAUTOMATIC 0x0012
#endif
#ifndef PBT_APMRESUMESUSPEND
#define PBT_APMRESUMESUSPEND 0x0007
#endif
#ifndef PBT_POWERSETTINGCHANGE
#define PBT_POWERSETTINGCHANGE 0x8013
#endif
using LocalDeviceNotifyCallback = ULONG(CALLBACK*)(PVOID Context, ULONG Type, PVOID Setting);
struct LocalDeviceNotifySubscribeParams {
    LocalDeviceNotifyCallback Callback;
    PVOID Context;
};

static constexpr GUID kGuidConsoleDisplayState = {
    0x6fe69556,
    0x704a,
    0x47a0,
    {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47},
};
static constexpr ULONGLONG kWakeGracePeriodMs = 750;
static constexpr double kPi = 3.14159265358979323846;

enum class HostMode {
    Unsupported,
    LockScreen,
    Desktop,
};

enum class AnchorH { Left, Center, Right };
enum class AnchorV { Top, Middle, Bottom };

struct AnchorPos {
    AnchorH h = AnchorH::Left;
    AnchorV v = AnchorV::Middle;
    bool operator==(AnchorPos const& o) const { return h == o.h && v == o.v; }
};

struct ColorRGBA {
    uint8_t a = 255;
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;

    wu::Color ToWinRT() const {
        return wu::Color{a, r, g, b};
    }
    wu::Color ToWinRT(uint8_t alpha) const {
        return wu::Color{alpha, r, g, b};
    }
    D2D1_COLOR_F ToD2D(float alphaScale = 1.0f) const {
        return D2D1::ColorF(
            static_cast<float>(r) / 255.0f,
            static_cast<float>(g) / 255.0f,
            static_cast<float>(b) / 255.0f,
            (static_cast<float>(a) / 255.0f) * alphaScale);
    }
};

struct ModSettings {
    bool enableOnLockScreen = true;
    bool enableOnDesktop = true;

    bool enableTime = true;
    bool enableDate = true;
    bool enableCPU = true;
    bool enableRAM = true;

    AnchorPos lockClockPos{AnchorH::Left, AnchorV::Middle};
    AnchorPos lockStatsPos{AnchorH::Right, AnchorV::Middle};
    AnchorPos desktopClockPos{AnchorH::Left, AnchorV::Middle};
    AnchorPos desktopStatsPos{AnchorH::Right, AnchorV::Middle};
    double marginX = 54.0;
    double marginY = 48.0;
    double verticalOffset = 0.0;

    std::wstring fontFamily = L"Segoe UI Variable Display";
    std::wstring weekdayFontFamily;
    double scale = 1.0;

    ColorRGBA primaryColor{255, 255, 242, 212};
    ColorRGBA accentColor{255, 225, 25, 35};
    ColorRGBA pillTextColor{255, 24, 10, 2};
    ColorRGBA alertColor{255, 255, 150, 40};
    double alertThreshold = 75.0;

    bool use24Hour = false;
    bool useDotTimeSeparator = true;
    bool showSeconds = false;
    std::wstring dateFormat = L"default";
    std::wstring customDateFormat = L"ddd, dd MMM yyyy";
    uint32_t generation = 0;

    bool hideDefaultLockWidgets = true;
    bool pauseOnFullscreen = true;

    std::wstring EffectiveWeekdayFont() const {
        return weekdayFontFamily.empty() ? fontFamily : weekdayFontFamily;
    }
};

// Shared process / power state
HostMode g_hostMode = HostMode::Unsupported;
std::atomic<bool> g_isSystemAwake{true};
std::atomic<bool> g_isDisplayOn{true};
std::atomic<ULONGLONG> g_resumeTimeMs{0};
HPOWERNOTIFY g_hDisplayNotify = nullptr;
HPOWERNOTIFY g_hSuspendResumeNotify = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

// Thread-safe settings snapshot
std::mutex g_settingsMutex;
ModSettings g_sharedSettings;

// ---------------------------------------------------------------------------
// Shared Settings Parsing
// ---------------------------------------------------------------------------

static ColorRGBA ParseHexColor(std::wstring s, ColorRGBA fallback) {
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    if (!s.empty() && s.front() == L'#') s.erase(s.begin());

    auto hexDigit = [](wchar_t ch) -> int {
        if (ch >= L'0' && ch <= L'9') return ch - L'0';
        if (ch >= L'a' && ch <= L'f') return 10 + (ch - L'a');
        if (ch >= L'A' && ch <= L'F') return 10 + (ch - L'A');
        return -1;
    };

    if (s.size() == 3) {
        int r = hexDigit(s[0]), g = hexDigit(s[1]), b = hexDigit(s[2]);
        if (r < 0 || g < 0 || b < 0) return fallback;
        return ColorRGBA{255, static_cast<uint8_t>(r * 17), static_cast<uint8_t>(g * 17), static_cast<uint8_t>(b * 17)};
    }
    if (s.size() == 6 || s.size() == 8) {
        unsigned int v[8] = {};
        for (size_t i = 0; i < s.size(); i++) {
            int d = hexDigit(s[i]);
            if (d < 0) return fallback;
            v[i] = static_cast<unsigned int>(d);
        }
        size_t o = (s.size() == 8) ? 2 : 0;
        uint8_t a = (s.size() == 8) ? static_cast<uint8_t>((v[0] << 4) | v[1]) : 255;
        return ColorRGBA{
            a,
            static_cast<uint8_t>((v[o] << 4) | v[o + 1]),
            static_cast<uint8_t>((v[o + 2] << 4) | v[o + 3]),
            static_cast<uint8_t>((v[o + 4] << 4) | v[o + 5]),
        };
    }
    return fallback;
}

static AnchorPos ParseAnchor(std::wstring const& s, AnchorPos fallback) {
    if (s == L"top-left") return {AnchorH::Left, AnchorV::Top};
    if (s == L"top-center") return {AnchorH::Center, AnchorV::Top};
    if (s == L"top-right") return {AnchorH::Right, AnchorV::Top};
    if (s == L"middle-left") return {AnchorH::Left, AnchorV::Middle};
    if (s == L"middle-center") return {AnchorH::Center, AnchorV::Middle};
    if (s == L"middle-right") return {AnchorH::Right, AnchorV::Middle};
    if (s == L"bottom-left") return {AnchorH::Left, AnchorV::Bottom};
    if (s == L"bottom-center") return {AnchorH::Center, AnchorV::Bottom};
    if (s == L"bottom-right") return {AnchorH::Right, AnchorV::Bottom};
    return fallback;
}

static std::wstring ReadStrSetting(PCWSTR name) {
    auto s = WindhawkUtils::StringSetting::make(name);
    return s.get();
}

static ModSettings ReadSettingsFromWindhawk() {
    ModSettings cfg;
    cfg.enableOnLockScreen = Wh_GetIntSetting(L"General.enableOnLockScreen") != 0;
    cfg.enableOnDesktop = Wh_GetIntSetting(L"General.enableOnDesktop") != 0;
    cfg.hideDefaultLockWidgets = Wh_GetIntSetting(L"General.hideDefaultLockWidgets") != 0;
    cfg.pauseOnFullscreen = Wh_GetIntSetting(L"General.pauseOnFullscreen") != 0;

    cfg.enableTime = Wh_GetIntSetting(L"Modules.enableTime") != 0;
    cfg.enableDate = Wh_GetIntSetting(L"Modules.enableDate") != 0;
    cfg.enableCPU = Wh_GetIntSetting(L"Modules.enableCPU") != 0;
    cfg.enableRAM = Wh_GetIntSetting(L"Modules.enableRAM") != 0;

    cfg.lockClockPos = ParseAnchor(ReadStrSetting(L"LockScreenPosition.clockPosition"), {AnchorH::Left, AnchorV::Middle});
    cfg.lockStatsPos = ParseAnchor(ReadStrSetting(L"LockScreenPosition.statsPosition"), {AnchorH::Right, AnchorV::Middle});
    cfg.desktopClockPos = ParseAnchor(ReadStrSetting(L"DesktopPosition.clockPosition"), {AnchorH::Left, AnchorV::Middle});
    cfg.desktopStatsPos = ParseAnchor(ReadStrSetting(L"DesktopPosition.statsPosition"), {AnchorH::Right, AnchorV::Middle});

    cfg.marginX = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.marginX"), 0, 400));
    cfg.marginY = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.marginY"), 0, 400));
    cfg.verticalOffset = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.verticalOffset"), -500, 500));

    int pct = Wh_GetIntSetting(L"Layout.scalePercent");
    if (pct <= 0) pct = 100;
    cfg.scale = static_cast<double>(std::clamp(pct, 50, 200)) / 100.0;

    std::wstring ff = ReadStrSetting(L"Fonts.fontFamily");
    if (ff == L"custom") ff = ReadStrSetting(L"Fonts.customFontFamily");
    cfg.fontFamily = ff.empty() ? L"Segoe UI Variable Display" : ff;

    std::wstring wf = ReadStrSetting(L"Fonts.weekdayFontFamily");
    if (wf == L"custom") wf = ReadStrSetting(L"Fonts.customWeekdayFontFamily");
    cfg.weekdayFontFamily = wf;

    cfg.primaryColor = ParseHexColor(ReadStrSetting(L"Colors.primaryColor"), cfg.primaryColor);
    cfg.accentColor = ParseHexColor(ReadStrSetting(L"Colors.accentColor"), cfg.accentColor);
    cfg.pillTextColor = ParseHexColor(ReadStrSetting(L"Colors.pillTextColor"), cfg.pillTextColor);
    cfg.alertColor = ParseHexColor(ReadStrSetting(L"Colors.alertColor"), cfg.alertColor);

    int thr = Wh_GetIntSetting(L"Colors.alertThreshold");
    if (thr <= 0) thr = 75;
    cfg.alertThreshold = static_cast<double>(std::clamp(thr, 1, 100));

    cfg.use24Hour = Wh_GetIntSetting(L"TimeAndDate.use24Hour") != 0;
    cfg.useDotTimeSeparator = (ReadStrSetting(L"TimeAndDate.timeSeparator") != L"colon");
    cfg.showSeconds = Wh_GetIntSetting(L"TimeAndDate.showSeconds") != 0;
    std::wstring df = ReadStrSetting(L"TimeAndDate.dateFormat");
    cfg.dateFormat = df.empty() ? L"default" : df;
    std::wstring cdf = ReadStrSetting(L"TimeAndDate.customDateFormat");
    cfg.customDateFormat = cdf.empty() ? L"ddd, dd MMM yyyy" : cdf;
    return cfg;
}

static ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_sharedSettings;
}

static void RefreshSharedSettings() {
    ModSettings fresh = ReadSettingsFromWindhawk();
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    fresh.generation = g_sharedSettings.generation + 1;
    g_sharedSettings = std::move(fresh);
}

// ---------------------------------------------------------------------------
// Shared Time / Date Formatting
// ---------------------------------------------------------------------------

struct FormattedTime {
    std::wstring main;
    std::wstring ampm;
};

struct FormattedDate {
    std::wstring primaryLine;      // Weekday (for 2-line styles) or empty for 1-line styles
    std::wstring prefix;           // e.g., "December " or "26 DECEMBER, 2026."
    std::wstring highlight;        // e.g., "26th" (accent colored)
    std::wstring suffix;           // e.g., "."
};

static const wchar_t* OrdinalSuffix(int day) {
    int m = day % 100;
    if (m >= 11 && m <= 13) return L"th";
    switch (day % 10) {
        case 1: return L"st";
        case 2: return L"nd";
        case 3: return L"rd";
        default: return L"th";
    }
}

static std::wstring ToUpperStr(std::wstring s) {
    for (auto& ch : s) ch = static_cast<wchar_t>(towupper(ch));
    return s;
}

static FormattedTime FormatCurrentTime(SYSTEMTIME const& st, ModSettings const& cfg) {
    FormattedTime out;
    int hour = st.wHour;
    if (!cfg.use24Hour) {
        out.ampm = (hour >= 12) ? L"PM" : L"AM";
        hour %= 12;
        if (hour == 0) hour = 12;
    }

    wchar_t buf[32]{};
    const wchar_t sep = cfg.useDotTimeSeparator ? L'.' : L':';
    if (cfg.showSeconds) {
        if (cfg.use24Hour) {
            swprintf_s(buf, L"%02d%c%02d%c%02d", hour, sep, st.wMinute, sep, st.wSecond);
        } else {
            swprintf_s(buf, L"%d%c%02d%c%02d", hour, sep, st.wMinute, sep, st.wSecond);
        }
    } else {
        if (cfg.use24Hour) {
            swprintf_s(buf, L"%02d%c%02d", hour, sep, st.wMinute);
        } else {
            swprintf_s(buf, L"%d%c%02d", hour, sep, st.wMinute);
        }
    }
    out.main = buf;
    return out;
}

static FormattedDate FormatCurrentDate(SYSTEMTIME const& st, ModSettings const& cfg) {
    FormattedDate d;
    wchar_t weekday[64]{};
    wchar_t month[64]{};
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"dddd", weekday, ARRAYSIZE(weekday), nullptr);
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"MMMM", month, ARRAYSIZE(month), nullptr);

    if (cfg.dateFormat == L"uppercase_spaced") {
        d.primaryLine = ToUpperStr(weekday);
        wchar_t line2[96]{};
        swprintf_s(line2, L"%02d %s, %04d.", st.wDay, ToUpperStr(month).c_str(), st.wYear);
        d.prefix = line2;
    } else if (cfg.dateFormat == L"weekday_month_day") {
        d.primaryLine = weekday;
        wchar_t line2[96]{};
        swprintf_s(line2, L"%s %d", month, st.wDay);
        d.prefix = line2;
    } else if (cfg.dateFormat == L"day_month_year") {
        wchar_t line[96]{};
        swprintf_s(line, L"%d %s, %04d", st.wDay, month, st.wYear);
        d.prefix = line;
    } else if (cfg.dateFormat == L"numeric_dmy") {
        wchar_t line[32]{};
        swprintf_s(line, L"%02d/%02d/%04d", st.wDay, st.wMonth, st.wYear);
        d.prefix = line;
    } else if (cfg.dateFormat == L"numeric_mdy") {
        wchar_t line[32]{};
        swprintf_s(line, L"%02d/%02d/%04d", st.wMonth, st.wDay, st.wYear);
        d.prefix = line;
    } else if (cfg.dateFormat == L"iso") {
        wchar_t line[32]{};
        swprintf_s(line, L"%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay);
        d.prefix = line;
    } else if (cfg.dateFormat == L"custom") {
        wchar_t line[128]{};
        if (GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, cfg.customDateFormat.c_str(),
                            line, ARRAYSIZE(line), nullptr) > 0) {
            d.prefix = line;
        } else {
            swprintf_s(line, L"%02d/%02d/%04d", st.wDay, st.wMonth, st.wYear);
            d.prefix = line;
        }
    } else {
        // default (ordinal date highlight)
        d.primaryLine = weekday;
        d.prefix = std::wstring(month) + L" ";
        wchar_t ord[24]{};
        swprintf_s(ord, L"%d%s", st.wDay, OrdinalSuffix(st.wDay));
        d.highlight = ord;
        d.suffix = L".";
    }
    return d;
}

// ---------------------------------------------------------------------------
// Shared CPU & RAM Samplers (no GB readout)
// ---------------------------------------------------------------------------

struct CpuSampler {
    bool initialized = false;
    ULONGLONG prevIdle = 0;
    ULONGLONG prevKernel = 0;
    ULONGLONG prevUser = 0;
    double lastPercent = -1.0;

    static ULONGLONG ToU64(FILETIME const& ft) {
        return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    }

    void Reset() {
        initialized = false;
        lastPercent = -1.0;
    }

    double Sample() {
        FILETIME idleFt{}, kernelFt{}, userFt{};
        if (!GetSystemTimes(&idleFt, &kernelFt, &userFt)) return -1.0;
        ULONGLONG idle = ToU64(idleFt);
        ULONGLONG kernel = ToU64(kernelFt);
        ULONGLONG user = ToU64(userFt);
        if (!initialized) {
            prevIdle = idle;
            prevKernel = kernel;
            prevUser = user;
            initialized = true;
            return lastPercent;
        }
        ULONGLONG dIdle = idle - prevIdle;
        ULONGLONG dKernel = kernel - prevKernel;
        ULONGLONG dUser = user - prevUser;
        prevIdle = idle;
        prevKernel = kernel;
        prevUser = user;
        ULONGLONG total = dKernel + dUser;
        if (total == 0) return lastPercent;
        double busy = static_cast<double>(total >= dIdle ? (total - dIdle) : 0);
        lastPercent = std::clamp((busy / static_cast<double>(total)) * 100.0, 0.0, 100.0);
        return lastPercent;
    }
};

static double SampleRamPercent() {
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (!GlobalMemoryStatusEx(&mem) || mem.ullTotalPhys == 0) return -1.0;
    double used = static_cast<double>(mem.ullTotalPhys - mem.ullAvailPhys);
    double total = static_cast<double>(mem.ullTotalPhys);
    return std::clamp((used / total) * 100.0, 0.0, 100.0);
}

// ---------------------------------------------------------------------------
// Power / Display Notifications (shared)
// ---------------------------------------------------------------------------

static ULONG CALLBACK DisplaySettingCallback(PVOID, ULONG type, PVOID setting) {
    if (type == PBT_POWERSETTINGCHANGE && setting) {
        auto* ps = reinterpret_cast<POWERBROADCAST_SETTING*>(setting);
        if (ps->DataLength >= sizeof(DWORD)) {
            DWORD state = *reinterpret_cast<DWORD*>(ps->Data);
            if (state == 0) {
                g_isDisplayOn = false;
            } else if (!g_isDisplayOn.exchange(true)) {
                g_resumeTimeMs = GetTickCount64();
            }
        }
    }
    return 0;
}

static ULONG CALLBACK SuspendResumeCallback(PVOID, ULONG type, PVOID) {
    if (type == PBT_APMSUSPEND) {
        g_isSystemAwake = false;
    } else if (type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) {
        g_isSystemAwake = true;
        g_resumeTimeMs = GetTickCount64();
    }
    return 0;
}

// ===========================================================================
// BACKEND 1: LOCK SCREEN (LockApp.exe — UWP XAML)
// ===========================================================================

namespace LockBackend {

struct TrackedElement {
    wux::FrameworkElement element{nullptr};
    bool hadLocalValue = false;
    wuf::IInspectable originalValue{nullptr};
};

struct CircleGaugeUi {
    wuxs::Ellipse halo{nullptr};
    wuxs::Path arcPath{nullptr};
    wuxm::SolidColorBrush iconBrush{nullptr};
    wuxc::TextBlock valueText{nullptr};
    bool wasAlert = false;
    bool initialized = false;
    int lastPct = -1;
};

std::atomic<HWND> g_coreWindow{nullptr};
std::atomic<HHOOK> g_getMessageHook{nullptr};
std::atomic<bool> g_settingsDirty{false};
UINT g_runOnUiThreadMsg = 0;

[[clang::no_destroy]] wuxc::Grid g_lockRootGrid{nullptr};
[[clang::no_destroy]] wuxc::Grid g_overlayRoot{nullptr};
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenClock;
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenWidgets;

[[clang::no_destroy]] wuxc::TextBlock g_timeText{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_ampmText{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_dayText{nullptr};
[[clang::no_destroy]] wuxd::Run g_prefixRun{nullptr};
[[clang::no_destroy]] wuxd::Run g_highlightRun{nullptr};
[[clang::no_destroy]] wuxd::Run g_suffixRun{nullptr};

[[clang::no_destroy]] CircleGaugeUi g_cpuGauge;
[[clang::no_destroy]] CircleGaugeUi g_ramGauge;

ModSettings g_uiCfg;
CpuSampler g_cpuSampler;
ULONGLONG g_lastUiTick = 0;
ULONGLONG g_lastFullScan = 0;
std::wstring g_lastTimeKey;
std::wstring g_lastDateKey;

static wux::HorizontalAlignment ToXamlH(AnchorH h) {
    switch (h) {
        case AnchorH::Left: return wux::HorizontalAlignment::Left;
        case AnchorH::Center: return wux::HorizontalAlignment::Center;
        case AnchorH::Right: return wux::HorizontalAlignment::Right;
    }
    return wux::HorizontalAlignment::Left;
}

static wux::VerticalAlignment ToXamlV(AnchorV v) {
    switch (v) {
        case AnchorV::Top: return wux::VerticalAlignment::Top;
        case AnchorV::Middle: return wux::VerticalAlignment::Center;
        case AnchorV::Bottom: return wux::VerticalAlignment::Bottom;
    }
    return wux::VerticalAlignment::Center;
}

static wux::TextAlignment ToTextAlign(AnchorH h) {
    switch (h) {
        case AnchorH::Left: return wux::TextAlignment::Left;
        case AnchorH::Center: return wux::TextAlignment::Center;
        case AnchorH::Right: return wux::TextAlignment::Right;
    }
    return wux::TextAlignment::Left;
}

static wuxm::PathGeometry BuildArcGeometry(double cx, double cy, double r, double pct) {
    wuxm::PathGeometry geo;
    if (pct <= 0.2) return geo;

    double clamped = std::clamp(pct, 0.5, 100.0);
    wuxm::PathFigure fig;
    fig.IsClosed(false);
    fig.IsFilled(false);

    double startRad = -kPi / 2.0;
    wuf::Point startPt{
        static_cast<float>(cx + r * std::cos(startRad)),
        static_cast<float>(cy + r * std::sin(startRad)),
    };
    fig.StartPoint(startPt);

    if (clamped >= 99.6) {
        // Two 180-degree arcs for a complete closed ring without degenerate endpoint
        double midRad = startRad + kPi;
        wuxm::ArcSegment arc1;
        arc1.Point({static_cast<float>(cx + r * std::cos(midRad)), static_cast<float>(cy + r * std::sin(midRad))});
        arc1.Size({static_cast<float>(r), static_cast<float>(r)});
        arc1.IsLargeArc(false);
        arc1.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(arc1);

        wuxm::ArcSegment arc2;
        arc2.Point({startPt.X - 0.01f, startPt.Y});
        arc2.Size({static_cast<float>(r), static_cast<float>(r)});
        arc2.IsLargeArc(false);
        arc2.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(arc2);
    } else {
        double sweep = (clamped / 100.0) * 2.0 * kPi;
        double endRad = startRad + sweep;
        wuxm::ArcSegment arc;
        arc.Point({static_cast<float>(cx + r * std::cos(endRad)), static_cast<float>(cy + r * std::sin(endRad))});
        arc.Size({static_cast<float>(r), static_cast<float>(r)});
        arc.IsLargeArc(clamped > 50.0);
        arc.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(arc);
    }

    geo.Figures().Append(fig);
    return geo;
}

static wux::UIElement BuildCpuVectorIcon(double size, wuxm::SolidColorBrush const& brush) {
    wuxc::Canvas canvas;
    canvas.Width(24.0);
    canvas.Height(24.0);

    auto addRect = [&](double x, double y, double w, double h, double r, bool fill, double strokeW) {
        wuxs::Rectangle rect;
        rect.Width(w);
        rect.Height(h);
        rect.RadiusX(r);
        rect.RadiusY(r);
        if (fill) {
            rect.Fill(brush);
        } else {
            rect.Stroke(brush);
            rect.StrokeThickness(strokeW);
        }
        wuxc::Canvas::SetLeft(rect, x);
        wuxc::Canvas::SetTop(rect, y);
        canvas.Children().Append(rect);
    };
    auto addPin = [&](double x1, double y1, double x2, double y2) {
        wuxs::Line ln;
        ln.X1(x1); ln.Y1(y1); ln.X2(x2); ln.Y2(y2);
        ln.Stroke(brush);
        ln.StrokeThickness(1.8);
        ln.StrokeStartLineCap(wuxm::PenLineCap::Round);
        ln.StrokeEndLineCap(wuxm::PenLineCap::Round);
        canvas.Children().Append(ln);
    };

    addRect(5.0, 5.0, 14.0, 14.0, 2.0, false, 1.8);
    addRect(9.0, 9.0, 6.0, 6.0, 1.0, true, 0.0);
    for (double p : {9.0, 12.0, 15.0}) {
        addPin(p, 2.0, p, 4.8);
        addPin(p, 19.2, p, 22.0);
        addPin(2.0, p, 4.8, p);
        addPin(19.2, p, 22.0, p);
    }

    wuxc::Viewbox vb;
    vb.Width(size);
    vb.Height(size);
    vb.Child(canvas);
    return vb;
}

static wux::UIElement BuildRamVectorIcon(double size, wuxm::SolidColorBrush const& brush) {
    wuxc::Canvas canvas;
    canvas.Width(24.0);
    canvas.Height(24.0);

    auto addRect = [&](double x, double y, double w, double h, double r, bool fill, double strokeW) {
        wuxs::Rectangle rect;
        rect.Width(w);
        rect.Height(h);
        rect.RadiusX(r);
        rect.RadiusY(r);
        if (fill) {
            rect.Fill(brush);
        } else {
            rect.Stroke(brush);
            rect.StrokeThickness(strokeW);
        }
        wuxc::Canvas::SetLeft(rect, x);
        wuxc::Canvas::SetTop(rect, y);
        canvas.Children().Append(rect);
    };
    auto addPin = [&](double x, double y1, double y2) {
        wuxs::Line ln;
        ln.X1(x); ln.Y1(y1); ln.X2(x); ln.Y2(y2);
        ln.Stroke(brush);
        ln.StrokeThickness(1.7);
        ln.StrokeStartLineCap(wuxm::PenLineCap::Round);
        ln.StrokeEndLineCap(wuxm::PenLineCap::Round);
        canvas.Children().Append(ln);
    };

    // Horizontal RAM module PCB + 3 memory chips + 5 bottom contact pins
    addRect(2.2, 6.0, 19.6, 10.2, 1.8, false, 1.8);
    addRect(5.2, 8.6, 3.2, 5.0, 0.7, true, 0.0);
    addRect(10.4, 8.6, 3.2, 5.0, 0.7, true, 0.0);
    addRect(15.6, 8.6, 3.2, 5.0, 0.7, true, 0.0);
    for (double x : {5.5, 8.75, 12.0, 15.25, 18.5}) {
        addPin(x, 16.4, 19.0);
    }

    wuxc::Viewbox vb;
    vb.Width(size);
    vb.Height(size);
    vb.Child(canvas);
    return vb;
}

static wuxc::StackPanel BuildCircleGauge(const wchar_t* label, bool isCpu, ModSettings const& cfg, CircleGaugeUi& ui) {
    const double s = cfg.scale;
    const double box = 92.0 * s;
    const double r = 36.0 * s;
    const double strokeW = std::max(3.5, 5.0 * s);

    ui.iconBrush = wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(240));

    wuxc::StackPanel col;
    col.Orientation(wuxc::Orientation::Vertical);
    col.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::Grid circle;
    circle.Width(box);
    circle.Height(box);

    // Subtle background / alert glow halo
    ui.halo = wuxs::Ellipse();
    ui.halo.Width(box - 2.0 * s);
    ui.halo.Height(box - 2.0 * s);
    ui.halo.HorizontalAlignment(wux::HorizontalAlignment::Center);
    ui.halo.VerticalAlignment(wux::VerticalAlignment::Center);
    ui.halo.Fill(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(16)));
    ui.halo.Stroke(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(0)));
    ui.halo.StrokeThickness(2.2 * s);
    circle.Children().Append(ui.halo);

    // Track ring
    wuxs::Ellipse track;
    track.Width(r * 2.0);
    track.Height(r * 2.0);
    track.HorizontalAlignment(wux::HorizontalAlignment::Center);
    track.VerticalAlignment(wux::VerticalAlignment::Center);
    track.Stroke(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(52)));
    track.StrokeThickness(strokeW);
    circle.Children().Append(track);

    // Active progress arc
    ui.arcPath = wuxs::Path();
    ui.arcPath.Width(box);
    ui.arcPath.Height(box);
    ui.arcPath.Stroke(wuxm::SolidColorBrush(cfg.accentColor.ToWinRT(245)));
    ui.arcPath.StrokeThickness(strokeW);
    ui.arcPath.StrokeStartLineCap(wuxm::PenLineCap::Round);
    ui.arcPath.StrokeEndLineCap(wuxm::PenLineCap::Round);
    ui.arcPath.Data(BuildArcGeometry(box / 2.0, box / 2.0, r, 0.0));
    circle.Children().Append(ui.arcPath);

    // Center vector icon
    auto icon = isCpu ? BuildCpuVectorIcon(27.0 * s, ui.iconBrush) : BuildRamVectorIcon(27.0 * s, ui.iconBrush);
    if (auto fe = icon.try_as<wux::FrameworkElement>()) {
        fe.HorizontalAlignment(wux::HorizontalAlignment::Center);
        fe.VerticalAlignment(wux::VerticalAlignment::Center);
    }
    circle.Children().Append(icon);
    col.Children().Append(circle);

    // Label (CPU / RAM)
    wuxc::TextBlock lbl;
    lbl.FontFamily(wuxm::FontFamily(cfg.fontFamily));
    lbl.FontWeight(wut::FontWeights::Medium());
    lbl.FontSize(11.0 * s);
    lbl.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(200)));
    lbl.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lbl.Margin(wux::Thickness{0.0, 5.0 * s, 0.0, 0.0});
    lbl.Text(label);
    col.Children().Append(lbl);

    // Percentage
    ui.valueText = wuxc::TextBlock();
    ui.valueText.FontFamily(wuxm::FontFamily(cfg.fontFamily));
    ui.valueText.FontWeight(wut::FontWeights::SemiBold());
    ui.valueText.FontSize(15.0 * s);
    ui.valueText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(255)));
    ui.valueText.HorizontalAlignment(wux::HorizontalAlignment::Center);
    ui.valueText.Text(L"--");
    col.Children().Append(ui.valueText);

    ui.initialized = false;
    ui.wasAlert = false;
    ui.lastPct = -1;
    return col;
}

static void UpdateCircleGauge(CircleGaugeUi& ui, double pct, ModSettings const& cfg) {
    if (!ui.arcPath || !ui.valueText || pct < 0.0) return;
    int pctInt = static_cast<int>(std::lround(pct));
    bool alert = pct > cfg.alertThreshold;

    const double s = cfg.scale;
    const double box = 92.0 * s;
    const double r = 36.0 * s;

    if (!ui.initialized || pctInt != ui.lastPct) {
        ui.lastPct = pctInt;
        wchar_t buf[16]{};
        swprintf_s(buf, L"%d%%", pctInt);
        ui.valueText.Text(buf);
        ui.arcPath.Data(BuildArcGeometry(box / 2.0, box / 2.0, r, pct));
    }

    if (!ui.initialized || alert != ui.wasAlert) {
        ui.wasAlert = alert;
        ui.initialized = true;
        if (alert) {
            ui.arcPath.Stroke(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(255)));
            ui.halo.Fill(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(48)));
            ui.halo.Stroke(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(210)));
            if (ui.iconBrush) ui.iconBrush.Color(cfg.alertColor.ToWinRT(255));
            ui.valueText.Foreground(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(255)));
        } else {
            ui.arcPath.Stroke(wuxm::SolidColorBrush(cfg.accentColor.ToWinRT(245)));
            ui.halo.Fill(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(16)));
            ui.halo.Stroke(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(0)));
            if (ui.iconBrush) ui.iconBrush.Color(cfg.primaryColor.ToWinRT(240));
            ui.valueText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(255)));
        }
    }
}

static wux::UIElement BuildClockGroup(ModSettings const& cfg) {
    const double s = cfg.scale;
    wuxm::FontFamily mainFont(cfg.fontFamily);
    wuxm::FontFamily weekdayFont(cfg.EffectiveWeekdayFont());
    wuxm::SolidColorBrush primaryBrush(cfg.primaryColor.ToWinRT());
    wuxm::SolidColorBrush accentBrush(cfg.accentColor.ToWinRT());
    wuxm::SolidColorBrush pillTextBrush(cfg.pillTextColor.ToWinRT());

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Vertical);
    panel.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));

    if (cfg.enableTime) {
        wuxc::Border pill;
        pill.Background(primaryBrush);
        pill.CornerRadius(wux::CornerRadius{24.0 * s, 24.0 * s, 24.0 * s, 24.0 * s});
        pill.Padding(wux::Thickness{20.0 * s, 8.0 * s, 18.0 * s, 8.0 * s});
        pill.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));

        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.VerticalAlignment(wux::VerticalAlignment::Center);

        g_timeText = wuxc::TextBlock();
        g_timeText.FontFamily(mainFont);
        g_timeText.FontWeight(wut::FontWeights::SemiBold());
        g_timeText.FontSize(22.0 * s);
        g_timeText.Foreground(pillTextBrush);
        g_timeText.VerticalAlignment(wux::VerticalAlignment::Center);
        g_timeText.Text(L"00.00");
        row.Children().Append(g_timeText);

        g_ampmText = wuxc::TextBlock();
        g_ampmText.FontFamily(mainFont);
        g_ampmText.FontWeight(wut::FontWeights::SemiBold());
        g_ampmText.FontSize(13.0 * s);
        g_ampmText.Foreground(pillTextBrush);
        g_ampmText.VerticalAlignment(wux::VerticalAlignment::Bottom);
        g_ampmText.Margin(wux::Thickness{5.0 * s, 0.0, 0.0, 3.0 * s});
        g_ampmText.Visibility(cfg.use24Hour ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        row.Children().Append(g_ampmText);

        wuxc::TextBlock icon;
        icon.FontFamily(wuxm::FontFamily(L"Segoe MDL2 Assets"));
        icon.FontSize(19.0 * s);
        icon.Foreground(pillTextBrush);
        icon.VerticalAlignment(wux::VerticalAlignment::Center);
        icon.Margin(wux::Thickness{14.0 * s, 1.0 * s, 0.0, 0.0});
        icon.Text(L"\uE121");
        row.Children().Append(icon);

        pill.Child(row);
        panel.Children().Append(pill);
    }

    if (cfg.enableDate) {
        g_dayText = wuxc::TextBlock();
        g_dayText.FontFamily(weekdayFont);
        g_dayText.FontWeight(wut::FontWeights::Light());
        g_dayText.FontSize((cfg.dateFormat == L"uppercase_spaced" ? 46.0 : 54.0) * s);
        g_dayText.Foreground(primaryBrush);
        g_dayText.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));
        g_dayText.TextAlignment(ToTextAlign(cfg.lockClockPos.h));
        g_dayText.Margin(wux::Thickness{0.0, cfg.enableTime ? (2.0 * s) : 0.0, 0.0, 0.0});
        g_dayText.Visibility(wux::Visibility::Collapsed);
        if (cfg.dateFormat == L"uppercase_spaced") {
            g_dayText.CharacterSpacing(180);
        }
        panel.Children().Append(g_dayText);

        wuxc::TextBlock dateLine;
        dateLine.FontFamily(mainFont);
        dateLine.FontWeight(wut::FontWeights::Medium());
        dateLine.FontSize(24.0 * s);
        dateLine.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));
        dateLine.TextAlignment(ToTextAlign(cfg.lockClockPos.h));
        dateLine.Margin(wux::Thickness{0.0, -2.0 * s, 0.0, 0.0});

        g_prefixRun = wuxd::Run();
        g_prefixRun.Foreground(primaryBrush);
        g_highlightRun = wuxd::Run();
        g_highlightRun.Foreground(accentBrush);
        g_suffixRun = wuxd::Run();
        g_suffixRun.Foreground(primaryBrush);

        dateLine.Inlines().Append(g_prefixRun);
        dateLine.Inlines().Append(g_highlightRun);
        dateLine.Inlines().Append(g_suffixRun);
        panel.Children().Append(dateLine);
    }

    return panel;
}

static wux::UIElement BuildStatsGroup(ModSettings const& cfg) {
    const double s = cfg.scale;
    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    row.HorizontalAlignment(ToXamlH(cfg.lockStatsPos.h));
    row.Spacing(24.0 * s);

    if (cfg.enableCPU) {
        row.Children().Append(BuildCircleGauge(L"CPU", true, cfg, g_cpuGauge));
    }
    if (cfg.enableRAM) {
        row.Children().Append(BuildCircleGauge(L"RAM", false, cfg, g_ramGauge));
    }
    return row;
}

static wuxc::Grid BuildOverlay(ModSettings const& cfg) {
    wuxc::Grid root;
    root.Name(L"WindhawkChronosStats");
    root.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    root.VerticalAlignment(wux::VerticalAlignment::Stretch);
    root.IsHitTestVisible(false);
    root.Margin(wux::Thickness{cfg.marginX, cfg.marginY, cfg.marginX, cfg.marginY});

    bool hasClock = cfg.enableTime || cfg.enableDate;
    bool hasStats = cfg.enableCPU || cfg.enableRAM;
    if (!hasClock && !hasStats) return root;

    auto wrapAnchored = [&](wux::UIElement const& child, AnchorPos pos) {
        wuxm::TranslateTransform shift;
        shift.Y(cfg.verticalOffset);
        wuxc::Grid holder;
        holder.HorizontalAlignment(ToXamlH(pos.h));
        holder.VerticalAlignment(ToXamlV(pos.v));
        holder.RenderTransform(shift);
        holder.Children().Append(child);
        return holder;
    };

    if (hasClock && hasStats && cfg.lockClockPos == cfg.lockStatsPos) {
        wuxc::StackPanel combined;
        combined.Orientation(wuxc::Orientation::Vertical);
        combined.Spacing(28.0 * cfg.scale);
        combined.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));
        combined.Children().Append(BuildClockGroup(cfg));
        combined.Children().Append(BuildStatsGroup(cfg));
        root.Children().Append(wrapAnchored(combined, cfg.lockClockPos));
    } else {
        if (hasClock) root.Children().Append(wrapAnchored(BuildClockGroup(cfg), cfg.lockClockPos));
        if (hasStats) root.Children().Append(wrapAnchored(BuildStatsGroup(cfg), cfg.lockStatsPos));
    }
    return root;
}

static void ResetUiRefs() {
    g_timeText = nullptr;
    g_ampmText = nullptr;
    g_dayText = nullptr;
    g_prefixRun = nullptr;
    g_highlightRun = nullptr;
    g_suffixRun = nullptr;
    g_cpuGauge = CircleGaugeUi{};
    g_ramGauge = CircleGaugeUi{};
    g_lastTimeKey.clear();
    g_lastDateKey.clear();
    g_cpuSampler.Reset();
}

static void UpdateContent() {
    if (!g_overlayRoot) return;
    SYSTEMTIME st{};
    GetLocalTime(&st);

    if (g_uiCfg.enableTime && g_timeText) {
        auto ft = FormatCurrentTime(st, g_uiCfg);
        std::wstring key = ft.main + L"|" + ft.ampm;
        if (key != g_lastTimeKey) {
            g_lastTimeKey = key;
            g_timeText.Text(ft.main);
            if (g_ampmText) g_ampmText.Text(ft.ampm);
        }
    }

    if (g_uiCfg.enableDate && (g_dayText || g_prefixRun)) {
        wchar_t dk[32]{};
        swprintf_s(dk, L"%04d-%02d-%02d", st.wYear, st.wMonth, st.wDay);
        if (g_lastDateKey != dk) {
            g_lastDateKey = dk;
            auto fd = FormatCurrentDate(st, g_uiCfg);
            if (g_dayText) {
                g_dayText.Text(fd.primaryLine);
                g_dayText.Visibility(fd.primaryLine.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
            }
            if (g_prefixRun) g_prefixRun.Text(fd.prefix);
            if (g_highlightRun) g_highlightRun.Text(fd.highlight);
            if (g_suffixRun) g_suffixRun.Text(fd.suffix);
        }
    }

    if (g_uiCfg.enableCPU) {
        UpdateCircleGauge(g_cpuGauge, g_cpuSampler.Sample(), g_uiCfg);
    }
    if (g_uiCfg.enableRAM) {
        UpdateCircleGauge(g_ramGauge, SampleRamPercent(), g_uiCfg);
    }
}

static void RestoreTracked(std::optional<std::vector<TrackedElement>>& opt) {
    if (!opt) return;
    auto prop = wux::UIElement::VisibilityProperty();
    for (auto& t : *opt) {
        if (!t.element) continue;
        try {
            if (t.hadLocalValue) {
                t.element.SetValue(prop, t.originalValue);
            } else {
                t.element.ClearValue(prop);
            }
        } catch (...) {
            try { t.element.ClearValue(prop); } catch (...) {}
        }
    }
    opt.reset();
}

static void SyncTracked(std::optional<std::vector<TrackedElement>>& opt,
                        std::vector<wux::FrameworkElement> const& found,
                        bool hide) {
    if (opt) {
        auto& tracked = *opt;
        tracked.erase(
            std::remove_if(tracked.begin(), tracked.end(),
                           [&found](TrackedElement const& t) {
                               if (!t.element) return true;
                               return std::none_of(
                                   found.begin(), found.end(),
                                   [&t](wux::FrameworkElement const& el) {
                                       return el == t.element;
                                   });
                           }),
            tracked.end());
    }

    if (!hide) {
        RestoreTracked(opt);
        return;
    }

    if (!opt) opt.emplace();
    auto& tracked = *opt;
    auto prop = wux::UIElement::VisibilityProperty();

    for (auto const& el : found) {
        if (!el) continue;
        bool exists = std::any_of(
            tracked.begin(), tracked.end(),
            [&el](TrackedElement const& t) { return t.element == el; });
        if (exists) continue;

        TrackedElement entry;
        entry.element = el;
        try {
            auto localVal = el.ReadLocalValue(prop);
            entry.hadLocalValue = !(localVal == wux::DependencyProperty::UnsetValue());
            if (entry.hadLocalValue) {
                entry.originalValue = localVal;
            }
        } catch (...) {
            entry.hadLocalValue = false;
        }
        tracked.push_back(entry);
    }

    for (auto& t : tracked) {
        try { t.element.Visibility(wux::Visibility::Collapsed); } catch (...) {}
    }
    if (tracked.empty()) opt.reset();
}

static void RemoveOverlay() {
    if (g_overlayRoot && g_lockRootGrid) {
        uint32_t idx = 0;
        try {
            if (g_lockRootGrid.Children().IndexOf(g_overlayRoot, idx)) {
                g_lockRootGrid.Children().RemoveAt(idx);
            }
        } catch (...) {}
    }
    g_overlayRoot = nullptr;
}

static bool IsOverlayAttached() {
    if (!g_overlayRoot || !g_lockRootGrid) return false;
    uint32_t idx = 0;
    try { return g_lockRootGrid.Children().IndexOf(g_overlayRoot, idx); } catch (...) { return false; }
}

struct ScanResult {
    wuxc::Grid root{nullptr};
    bool hasLockRoot = false;
    std::vector<wux::FrameworkElement> clockEls;
    std::vector<wux::FrameworkElement> widgetEls;
};

static void ScanNode(wux::DependencyObject const& node, ScanResult& res, int depth) {
    if (!node || depth > 96) return;
    if (g_overlayRoot && node == g_overlayRoot) return;

    if (auto el = node.try_as<wux::FrameworkElement>()) {
        auto name = el.Name();
        if (name == L"LockRootGrid") {
            if (!res.hasLockRoot) {
                if (auto g = el.try_as<wuxc::Grid>()) {
                    res.root = g;
                    res.hasLockRoot = true;
                }
            }
        } else if (name == L"MainPageContainer") {
            if (!res.hasLockRoot && !res.root) {
                if (auto g = el.try_as<wuxc::Grid>()) res.root = g;
            }
        } else if (name == L"TimeAndDatePanel" || name == L"Time" || name == L"Date") {
            res.clockEls.push_back(el);
        } else if (name == L"AdaptiveCardDetailContainer" ||
                   name == L"DetailTextPanel" ||
                   name == L"LockWidgetCanvas") {
            res.widgetEls.push_back(el);
        }
    }

    int count = 0;
    try { count = wuxm::VisualTreeHelper::GetChildrenCount(node); } catch (...) { return; }
    for (int i = 0; i < count; i++) {
        try { ScanNode(wuxm::VisualTreeHelper::GetChild(node, i), res, depth + 1); } catch (...) {}
    }
}

static void AttachToTree() {
    if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) return;

    wux::Window win{nullptr};
    try {
        win = wux::Window::Current();
        if (!win || !win.Visible()) return;
    } catch (...) { return; }

    wux::UIElement content{nullptr};
    try { content = win.Content(); } catch (...) { return; }
    if (!content) return;

    ScanResult scan;
    ScanNode(content, scan, 0);
    if (!scan.root) return;

    if (g_lockRootGrid != scan.root) {
        RemoveOverlay();
        ResetUiRefs();
        g_lockRootGrid = scan.root;
    }

    bool active = g_uiCfg.enableOnLockScreen &&
                  (g_uiCfg.enableTime || g_uiCfg.enableDate || g_uiCfg.enableCPU || g_uiCfg.enableRAM);
    bool hideStockClock = g_uiCfg.enableOnLockScreen && (g_uiCfg.enableTime || g_uiCfg.enableDate);
    SyncTracked(g_hiddenClock, scan.clockEls, hideStockClock);
    SyncTracked(g_hiddenWidgets, scan.widgetEls, g_uiCfg.enableOnLockScreen && g_uiCfg.hideDefaultLockWidgets);

    if (!active) {
        RemoveOverlay();
        ResetUiRefs();
        return;
    }

    if (!g_overlayRoot || !IsOverlayAttached()) {
        RemoveOverlay();
        ResetUiRefs();
        try {
            g_overlayRoot = BuildOverlay(g_uiCfg);
            g_lockRootGrid.Children().Append(g_overlayRoot);
            Wh_Log(L"Lock Screen overlay attached.");
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Lock Screen attach failed: %s", e.message().c_str());
            g_overlayRoot = nullptr;
        } catch (...) {
            g_overlayRoot = nullptr;
        }
    }
    UpdateContent();
}

static void WINAPI RebuildOnUiThread(PVOID) {
    g_settingsDirty = false;
    g_uiCfg = GetSettingsSnapshot();
    RestoreTracked(g_hiddenClock);
    RestoreTracked(g_hiddenWidgets);
    RemoveOverlay();
    ResetUiRefs();
    g_lockRootGrid = nullptr;
    AttachToTree();
}

using RunProc = void(WINAPI*)(PVOID);
struct RunParam { RunProc proc; PVOID param; bool ran; };

static LRESULT CALLBACK RunHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runOnUiThreadMsg) {
            auto* p = reinterpret_cast<RunParam*>(cwp->lParam);
            if (p && p->proc) {
                try { p->proc(p->param); p->ran = true; } catch (...) {}
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunOnUiThread(HWND hWnd, RunProc proc, PVOID param) {
    if (!hWnd || !proc) return false;
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) { proc(param); return true; }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) return false;
    RunParam p{proc, param, false};
    SendMessageW(hWnd, g_runOnUiThreadMsg, 0, reinterpret_cast<LPARAM>(&p));
    UnhookWindowsHookEx(hook);
    return p.ran;
}

static void OnUiTick() {
    if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) return;
    ULONGLONG now = GetTickCount64();
    ULONGLONG rt = g_resumeTimeMs.load();
    if (rt != 0 && (now < rt || (now - rt) < kWakeGracePeriodMs)) return;

    int interval = g_uiCfg.showSeconds ? 500 : 1000;
    if ((now - g_lastUiTick) < static_cast<ULONGLONG>(interval)) return;

    HWND wnd = g_coreWindow.load();
    if (!wnd || !IsWindow(wnd) || !IsWindowVisible(wnd)) return;
    try {
        auto w = wux::Window::Current();
        if (!w || !w.Visible()) return;
    } catch (...) { return; }

    g_lastUiTick = now;

    if (g_settingsDirty.exchange(false)) {
        try { RebuildOnUiThread(nullptr); } catch (...) { g_settingsDirty = true; }
        return;
    }

    if (!g_lockRootGrid || (g_uiCfg.enableOnLockScreen && !g_overlayRoot) || (now - g_lastFullScan) >= 3000) {
        g_lastFullScan = now;
        AttachToTree();
    } else if (g_overlayRoot) {
        UpdateContent();
    }
}

static LRESULT CALLBACK GetMsgHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        try { OnUiTick(); } catch (...) {}
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static void WINAPI TeardownOnUiThread(PVOID) {
    HHOOK hook = g_getMessageHook.exchange(nullptr);
    if (hook) UnhookWindowsHookEx(hook);
    RestoreTracked(g_hiddenClock);
    RestoreTracked(g_hiddenWidgets);
    RemoveOverlay();
    ResetUiRefs();
    g_lockRootGrid = nullptr;
}

static BOOL CALLBACK FindCoreWindowProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    WCHAR cls[128]{};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

static DWORD WINAPI WorkerProc(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
        if (g_getMessageHook.load()) break;
        if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) continue;
        HWND wnd = nullptr;
        EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&wnd));
        if (!wnd || !IsWindowVisible(wnd)) continue;
        DWORD tid = GetWindowThreadProcessId(wnd, nullptr);
        HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, GetMsgHookProc, nullptr, tid);
        if (hook) {
            g_coreWindow = wnd;
            g_getMessageHook = hook;
            break;
        }
    }

    while (WaitForSingleObject(g_stopEvent, 500) == WAIT_TIMEOUT) {
        if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) continue;
        ULONGLONG now = GetTickCount64();
        ULONGLONG rt = g_resumeTimeMs.load();
        if (rt != 0 && (now < rt || (now - rt) < kWakeGracePeriodMs)) continue;
        HWND wnd = g_coreWindow.load();
        if (!wnd) continue;
        if (!IsWindow(wnd)) break;
        if (!IsWindowVisible(wnd)) continue;
        PostMessageW(wnd, WM_NULL, 0, 0);
    }
    return 0;
}

BOOL Init() {
    g_uiCfg = GetSettingsSnapshot();
    g_runOnUiThreadMsg = RegisterWindowMessageW(L"Windhawk_ChronosStats_Lock_RunOnUi_v1");
    if (!g_runOnUiThreadMsg) return FALSE;
    g_workerThread = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
    return g_workerThread != nullptr;
}

void SettingsChanged() {
    HWND wnd = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (hook && wnd && IsWindow(wnd) && RunOnUiThread(wnd, RebuildOnUiThread, nullptr)) {
        return;
    }
    g_settingsDirty = true;
}

void Uninit() {
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    HWND wnd = g_coreWindow.load();
    HHOOK hook = g_getMessageHook.load();
    if (wnd && hook && IsWindow(wnd)) {
        if (!RunOnUiThread(wnd, TeardownOnUiThread, nullptr)) {
            HHOOK rem = g_getMessageHook.exchange(nullptr);
            if (rem) UnhookWindowsHookEx(rem);
        }
    } else {
        HHOOK rem = g_getMessageHook.exchange(nullptr);
        if (rem) UnhookWindowsHookEx(rem);
    }
    g_coreWindow = nullptr;
}

}  // namespace LockBackend

// ===========================================================================
// BACKEND 2: DESKTOP / HOME SCREEN (explorer.exe — Direct2D + DirectWrite)
// ===========================================================================

namespace DesktopBackend {

constexpr UINT_PTR kTimerId = 0xF1E9;
constexpr wchar_t kWndClass[] = L"Windhawk_ChronosStats_DesktopOverlay_v2";
constexpr UINT kMsgSettingsChanged = WM_APP + 101;
constexpr UINT kMsgDestroy = WM_APP + 102;

UINT g_runMsg = 0;
std::mutex g_runMutex;

std::atomic<HWND> g_hwnd{nullptr};
std::atomic<HWND> g_progman{nullptr};
bool g_classRegistered = false;

ID2D1Factory* g_d2dFactory = nullptr;
IDWriteFactory* g_dwFactory = nullptr;
ID2D1DCRenderTarget* g_dcTarget = nullptr;
ID2D1StrokeStyle* g_roundStroke = nullptr;

// Cached style resources (recreated only when settings or DPI change)
uint32_t g_cachedGen = 0;
float g_cachedDpiScale = 0.0f;
IDWriteTextFormat* g_fTime = nullptr;
IDWriteTextFormat* g_fAmpm = nullptr;
IDWriteTextFormat* g_fDay = nullptr;
IDWriteTextFormat* g_fDate = nullptr;
IDWriteTextFormat* g_fLbl = nullptr;
IDWriteTextFormat* g_fVal = nullptr;
ID2D1SolidColorBrush* g_brPrimary = nullptr;
ID2D1SolidColorBrush* g_brSoft = nullptr;
ID2D1SolidColorBrush* g_brTrack = nullptr;
ID2D1SolidColorBrush* g_brAccent = nullptr;
ID2D1SolidColorBrush* g_brPillText = nullptr;
ID2D1SolidColorBrush* g_brAlert = nullptr;
ID2D1SolidColorBrush* g_brAlertFill = nullptr;
ID2D1SolidColorBrush* g_brAlertStroke = nullptr;
ID2D1SolidColorBrush* g_brIdleFill = nullptr;

HDC g_memDC = nullptr;
HBITMAP g_dib = nullptr;
HBITMAP g_oldDib = nullptr;
int g_bufW = 0;
int g_bufH = 0;

ModSettings g_cfg;
CpuSampler g_cpuSampler;
double g_lastCpu = -1.0;
double g_lastRam = -1.0;
RECT g_workArea{};
RECT g_lastPlacedArea{};
std::wstring g_lastRenderKey;

template <typename T>
static void SafeRelease(T*& p) {
    if (p) { p->Release(); p = nullptr; }
}

static HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(&GetCurrentModuleHandle),
                            &module)) {
        return nullptr;
    }
    return module;
}

using RunProc = void(WINAPI*)(PVOID);
struct RunParam { RunProc proc; PVOID param; bool ran; };

static LRESULT CALLBACK RunHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runMsg) {
            auto* p = reinterpret_cast<RunParam*>(cwp->lParam);
            if (p && p->proc) {
                p->proc(p->param);
                p->ran = true;
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, RunProc proc, PVOID param) {
    if (!hWnd || !IsWindow(hWnd) || !proc) return false;
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    std::lock_guard<std::mutex> lock(g_runMutex);
    if (!g_runMsg) return false;
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunHookProc, nullptr, tid);
    if (!hook) return false;
    RunParam p{proc, param, false};
    SendMessageW(hWnd, g_runMsg, 0, reinterpret_cast<LPARAM>(&p));
    UnhookWindowsHookEx(hook);
    return p.ran;
}

static bool IsFullscreenActive() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        return (state == QUNS_RUNNING_D3D_FULL_SCREEN ||
                state == QUNS_PRESENTATION_MODE ||
                state == QUNS_BUSY);
    }
    return false;
}

static bool EnsureSurface(int w, int h) {
    if (w <= 0 || h <= 0) return false;
    if (g_memDC && g_dib && g_bufW == w && g_bufH == h) return true;

    if (g_memDC && g_oldDib) {
        SelectObject(g_memDC, g_oldDib);
        g_oldDib = nullptr;
    }
    if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }
    if (!g_memDC) g_memDC = CreateCompatibleDC(nullptr);

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    g_dib = CreateDIBSection(g_memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_dib) return false;
    g_oldDib = static_cast<HBITMAP>(SelectObject(g_memDC, g_dib));
    g_bufW = w;
    g_bufH = h;
    return true;
}

static void DestroySurface() {
    if (g_memDC && g_oldDib) {
        SelectObject(g_memDC, g_oldDib);
        g_oldDib = nullptr;
    }
    if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }
    if (g_memDC) { DeleteDC(g_memDC); g_memDC = nullptr; }
    g_bufW = g_bufH = 0;
}

static void DestroyStyleResources() {
    SafeRelease(g_fTime);
    SafeRelease(g_fAmpm);
    SafeRelease(g_fDay);
    SafeRelease(g_fDate);
    SafeRelease(g_fLbl);
    SafeRelease(g_fVal);
    SafeRelease(g_brPrimary);
    SafeRelease(g_brSoft);
    SafeRelease(g_brTrack);
    SafeRelease(g_brAccent);
    SafeRelease(g_brPillText);
    SafeRelease(g_brAlert);
    SafeRelease(g_brAlertFill);
    SafeRelease(g_brAlertStroke);
    SafeRelease(g_brIdleFill);
    g_cachedGen = 0;
    g_cachedDpiScale = 0.0f;
}

static bool CreateD2DResources() {
    if (!g_d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2dFactory))) return false;
    }
    if (!g_dwFactory) {
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(&g_dwFactory)))) return false;
    }
    if (!g_dcTarget) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f,
            D2D1_RENDER_TARGET_USAGE_NONE,
            D2D1_FEATURE_LEVEL_DEFAULT);
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&props, &g_dcTarget))) return false;
    }
    if (!g_roundStroke) {
        D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
            D2D1_LINE_JOIN_ROUND);
        g_d2dFactory->CreateStrokeStyle(&sp, nullptr, 0, &g_roundStroke);
    }
    return true;
}

static bool EnsureStyleResources(float dpiScale) {
    if (g_cachedGen == g_cfg.generation &&
        std::fabs(g_cachedDpiScale - dpiScale) < 0.001f &&
        g_fTime && g_brPrimary) {
        return true;
    }
    DestroyStyleResources();

    const float s = static_cast<float>(g_cfg.scale) * dpiScale;
    auto makeFmt = [&](std::wstring const& family, DWRITE_FONT_WEIGHT weight, float size) -> IDWriteTextFormat* {
        IDWriteTextFormat* f = nullptr;
        g_dwFactory->CreateTextFormat(family.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                      DWRITE_FONT_STRETCH_NORMAL, size, L"", &f);
        return f;
    };

    g_fTime = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, 22.0f * s);
    g_fAmpm = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.0f * s);
    g_fDay = makeFmt(g_cfg.EffectiveWeekdayFont(), DWRITE_FONT_WEIGHT_LIGHT,
                     (g_cfg.dateFormat == L"uppercase_spaced" ? 46.0f : 54.0f) * s);
    g_fDate = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_MEDIUM, 24.0f * s);
    g_fLbl = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_MEDIUM, 11.0f * s);
    g_fVal = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, 15.0f * s);
    if (g_fLbl) g_fLbl->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    if (g_fVal) g_fVal->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);

    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(1.0f), &g_brPrimary);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.78f), &g_brSoft);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.21f), &g_brTrack);
    g_dcTarget->CreateSolidColorBrush(g_cfg.accentColor.ToD2D(0.96f), &g_brAccent);
    g_dcTarget->CreateSolidColorBrush(g_cfg.pillTextColor.ToD2D(1.0f), &g_brPillText);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(1.0f), &g_brAlert);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(0.19f), &g_brAlertFill);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(0.82f), &g_brAlertStroke);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.06f), &g_brIdleFill);

    g_cachedGen = g_cfg.generation;
    g_cachedDpiScale = dpiScale;
    return g_fTime && g_brPrimary;
}

static void DestroyD2DResources() {
    DestroyStyleResources();
    SafeRelease(g_roundStroke);
    SafeRelease(g_dcTarget);
    SafeRelease(g_dwFactory);
    SafeRelease(g_d2dFactory);
}

static IDWriteTextLayout* CreateMeasuredLayout(IDWriteTextFormat* fmt, std::wstring const& text,
                                               float charSpacing, D2D1_SIZE_F& outSize, float maxW = 2000.0f) {
    outSize = {0.0f, 0.0f};
    if (!fmt || text.empty()) return nullptr;
    IDWriteTextLayout* layout = nullptr;
    if (FAILED(g_dwFactory->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                             fmt, maxW, 500.0f, &layout))) {
        return nullptr;
    }
    if (charSpacing > 0.0f) {
        IDWriteTextLayout1* l1 = nullptr;
        if (SUCCEEDED(layout->QueryInterface(__uuidof(IDWriteTextLayout1), reinterpret_cast<void**>(&l1)))) {
            DWRITE_TEXT_RANGE range{0, static_cast<UINT32>(text.size())};
            l1->SetCharacterSpacing(0.0f, charSpacing, 0.0f, range);
            l1->Release();
        }
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    outSize = {m.widthIncludingTrailingWhitespace, m.height};
    return layout;
}

static void DrawD2DCpuIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float size) {
    float u = size / 24.0f;
    float ox = cx - size / 2.0f;
    float oy = cy - size / 2.0f;
    auto pt = [&](float x, float y) { return D2D1::Point2F(ox + x * u, oy + y * u); };

    rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ox + 5.0f * u, oy + 5.0f * u, ox + 19.0f * u, oy + 19.0f * u), 2.0f * u, 2.0f * u),
                             brush, 1.8f * u, g_roundStroke);
    rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ox + 9.0f * u, oy + 9.0f * u, ox + 15.0f * u, oy + 15.0f * u), 1.0f * u, 1.0f * u),
                             brush);
    for (float p : {9.0f, 12.0f, 15.0f}) {
        rt->DrawLine(pt(p, 2.0f), pt(p, 4.8f), brush, 1.8f * u, g_roundStroke);
        rt->DrawLine(pt(p, 19.2f), pt(p, 22.0f), brush, 1.8f * u, g_roundStroke);
        rt->DrawLine(pt(2.0f, p), pt(4.8f, p), brush, 1.8f * u, g_roundStroke);
        rt->DrawLine(pt(19.2f, p), pt(22.0f, p), brush, 1.8f * u, g_roundStroke);
    }
}

static void DrawD2DRamIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float size) {
    float u = size / 24.0f;
    float ox = cx - size / 2.0f;
    float oy = cy - size / 2.0f;
    auto pt = [&](float x, float y) { return D2D1::Point2F(ox + x * u, oy + y * u); };

    rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ox + 2.2f * u, oy + 6.0f * u, ox + 21.8f * u, oy + 16.2f * u), 1.8f * u, 1.8f * u),
                             brush, 1.8f * u, g_roundStroke);
    for (float x : {5.2f, 10.4f, 15.6f}) {
        rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ox + x * u, oy + 8.6f * u, ox + (x + 3.2f) * u, oy + 13.6f * u), 0.7f * u, 0.7f * u),
                                 brush);
    }
    for (float x : {5.5f, 8.75f, 12.0f, 15.25f, 18.5f}) {
        rt->DrawLine(pt(x, 16.4f), pt(x, 19.0f), brush, 1.7f * u, g_roundStroke);
    }
}

static void DrawD2DArc(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float r, float strokeW, double pct) {
    if (pct <= 0.2) return;
    if (pct >= 99.6) {
        rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush, strokeW);
        return;
    }

    ID2D1PathGeometry* geo = nullptr;
    if (FAILED(g_d2dFactory->CreatePathGeometry(&geo))) return;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(geo->Open(&sink))) {
        double startRad = -kPi / 2.0;
        double endRad = startRad + (std::clamp(pct, 0.5, 100.0) / 100.0) * 2.0 * kPi;
        sink->BeginFigure(D2D1::Point2F(cx + static_cast<float>(r * std::cos(startRad)),
                                        cy + static_cast<float>(r * std::sin(startRad))),
                          D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddArc(D2D1::ArcSegment(
            D2D1::Point2F(cx + static_cast<float>(r * std::cos(endRad)),
                          cy + static_cast<float>(r * std::sin(endRad))),
            D2D1::SizeF(r, r), 0.0f,
            D2D1_SWEEP_DIRECTION_CLOCKWISE,
            pct > 50.0 ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
        rt->DrawGeometry(geo, brush, strokeW, g_roundStroke);
    }
    geo->Release();
}

static void DrawD2DClockGlyph(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float size) {
    float r = size * 0.42f;
    float sw = std::max(1.3f, size * 0.095f);
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush, sw);
    rt->DrawLine(D2D1::Point2F(cx, cy), D2D1::Point2F(cx, cy - r * 0.56f), brush, sw, g_roundStroke);
    rt->DrawLine(D2D1::Point2F(cx, cy), D2D1::Point2F(cx + r * 0.42f, cy + r * 0.14f), brush, sw, g_roundStroke);
}

static float AnchorX(float areaW, float elemW, float marginX, AnchorH h) {
    switch (h) {
        case AnchorH::Left: return marginX;
        case AnchorH::Center: return (areaW - elemW) / 2.0f;
        case AnchorH::Right: return areaW - marginX - elemW;
    }
    return marginX;
}

static float AnchorY(float areaH, float elemH, float marginY, float offset, AnchorV v) {
    float y = 0.0f;
    switch (v) {
        case AnchorV::Top: y = marginY; break;
        case AnchorV::Middle: y = (areaH - elemH) / 2.0f; break;
        case AnchorV::Bottom: y = areaH - marginY - elemH; break;
    }
    return y + offset;
}

static void EnsureZOrderAboveProgman(HWND hwnd, RECT const& targetRect) {
    HWND progman = g_progman.load();
    int w = targetRect.right - targetRect.left;
    int h = targetRect.bottom - targetRect.top;
    bool rectChanged = !EqualRect(&targetRect, &g_lastPlacedArea);
    bool needShow = !IsWindowVisible(hwnd);
    bool needZ = (progman && IsWindow(progman) && GetWindow(progman, GW_HWNDPREV) != hwnd);
    if (!needShow && !rectChanged && !needZ) return;

    HWND insertAfter = (progman && IsWindow(progman)) ? GetWindow(progman, GW_HWNDPREV) : HWND_BOTTOM;
    if (!insertAfter || insertAfter == hwnd) {
        insertAfter = HWND_BOTTOM;
    }
    SetWindowPos(hwnd, insertAfter, targetRect.left, targetRect.top, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_lastPlacedArea = targetRect;
}

static void RenderDesktop(bool forceRedraw = false) {
    HWND hwnd = g_hwnd.load();
    if (!hwnd || !IsWindow(hwnd)) return;

    if (!g_cfg.enableOnDesktop || (!g_cfg.enableTime && !g_cfg.enableDate && !g_cfg.enableCPU && !g_cfg.enableRAM)) {
        ShowWindow(hwnd, SW_HIDE);
        return;
    }

    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_workArea, 0);
    int areaW = g_workArea.right - g_workArea.left;
    int areaH = g_workArea.bottom - g_workArea.top;
    if (areaW <= 0 || areaH <= 0) return;

    UINT dpi = GetDpiForWindow(hwnd);
    float dpiScale = (dpi > 0) ? (static_cast<float>(dpi) / 96.0f) : 1.0f;

    SYSTEMTIME st{};
    GetLocalTime(&st);
    auto ft = FormatCurrentTime(st, g_cfg);
    auto fd = FormatCurrentDate(st, g_cfg);

    int cpuInt = (g_lastCpu >= 0.0) ? static_cast<int>(std::lround(g_lastCpu)) : -1;
    int ramInt = (g_lastRam >= 0.0) ? static_cast<int>(std::lround(g_lastRam)) : -1;

    wchar_t keyBuf[256]{};
    swprintf_s(keyBuf, L"%u|%d|%d|%d|%d|%d|%s|%s|%s|%s|%d|%d",
               g_cfg.generation, dpi,
               g_workArea.left, g_workArea.top, areaW, areaH,
               ft.main.c_str(), ft.ampm.c_str(),
               fd.primaryLine.c_str(), (fd.prefix + fd.highlight + fd.suffix).c_str(),
               cpuInt, ramInt);

    if (!forceRedraw && g_lastRenderKey == keyBuf) {
        EnsureZOrderAboveProgman(hwnd, g_lastPlacedArea);
        return;
    }

    if (!CreateD2DResources() || !EnsureStyleResources(dpiScale)) return;
    g_lastRenderKey = keyBuf;

    const float s = static_cast<float>(g_cfg.scale) * dpiScale;
    const float marginX = static_cast<float>(g_cfg.marginX) * dpiScale;
    const float marginY = static_cast<float>(g_cfg.marginY) * dpiScale;
    const float vOffset = static_cast<float>(g_cfg.verticalOffset) * dpiScale;

    bool hasClock = g_cfg.enableTime || g_cfg.enableDate;
    const float iconSize = 19.0f * s;
    const float pillPadX = 20.0f * s;
    const float pillPadY = 8.0f * s;

    float clockW = 0.0f, clockH = 0.0f, pillW = 0.0f, pillH = 0.0f;
    D2D1_SIZE_F timeSz{}, ampmSz{}, daySz{}, preSz{}, hiSz{}, sufSz{};
    IDWriteTextLayout* dayLayout = nullptr;

    if (g_cfg.enableTime) {
        if (auto* l = CreateMeasuredLayout(g_fTime, ft.main, 0.0f, timeSz)) l->Release();
        if (!ft.ampm.empty()) {
            if (auto* l = CreateMeasuredLayout(g_fAmpm, ft.ampm, 0.0f, ampmSz)) l->Release();
        }
        float ampmGap = ft.ampm.empty() ? 0.0f : (5.0f * s);
        pillW = pillPadX + timeSz.width + ampmGap + ampmSz.width + 13.0f * s + iconSize + (pillPadX - 2.0f * s);
        pillH = std::max(timeSz.height, iconSize) + pillPadY * 2.0f;
        clockW = std::max(clockW, pillW);
        clockH += pillH;
    }

    float dateLineW = 0.0f, dateLineH = 0.0f;
    if (g_cfg.enableDate) {
        if (!fd.primaryLine.empty()) {
            float daySpacing = (g_cfg.dateFormat == L"uppercase_spaced") ? (5.5f * s) : 0.0f;
            dayLayout = CreateMeasuredLayout(g_fDay, fd.primaryLine, daySpacing, daySz);
            clockW = std::max(clockW, daySz.width);
            if (clockH > 0.0f) clockH += 2.0f * s;
            clockH += daySz.height;
        }
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.prefix, 0.0f, preSz)) l->Release();
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.highlight, 0.0f, hiSz)) l->Release();
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.suffix, 0.0f, sufSz)) l->Release();
        dateLineW = preSz.width + hiSz.width + sufSz.width;
        dateLineH = std::max({preSz.height, hiSz.height, sufSz.height});
        clockW = std::max(clockW, dateLineW);
        clockH += dateLineH;
    }

    bool hasStats = g_cfg.enableCPU || g_cfg.enableRAM;
    const float box = 92.0f * s;
    const float gaugeGap = 24.0f * s;
    int gaugeCount = (g_cfg.enableCPU ? 1 : 0) + (g_cfg.enableRAM ? 1 : 0);
    float statsW = gaugeCount > 0 ? (gaugeCount * box + (gaugeCount - 1) * gaugeGap) : 0.0f;
    float statsH = gaugeCount > 0 ? (box + 5.0f * s + 15.0f * s + 22.0f * s) : 0.0f;

    float clockX = 0.0f, clockY = 0.0f, statsX = 0.0f, statsY = 0.0f;
    if (hasClock && hasStats && g_cfg.desktopClockPos == g_cfg.desktopStatsPos) {
        float stackGap = 28.0f * s;
        float totalW = std::max(clockW, statsW);
        float totalH = clockH + stackGap + statsH;
        float baseX = AnchorX(static_cast<float>(areaW), totalW, marginX, g_cfg.desktopClockPos.h);
        float baseY = AnchorY(static_cast<float>(areaH), totalH, marginY, vOffset, g_cfg.desktopClockPos.v);
        auto alignIn = [&](float ew) {
            if (g_cfg.desktopClockPos.h == AnchorH::Center) return baseX + (totalW - ew) / 2.0f;
            if (g_cfg.desktopClockPos.h == AnchorH::Right) return baseX + (totalW - ew);
            return baseX;
        };
        clockX = alignIn(clockW);
        clockY = baseY;
        statsX = alignIn(statsW);
        statsY = baseY + clockH + stackGap;
    } else {
        if (hasClock) {
            clockX = AnchorX(static_cast<float>(areaW), clockW, marginX, g_cfg.desktopClockPos.h);
            clockY = AnchorY(static_cast<float>(areaH), clockH, marginY, vOffset, g_cfg.desktopClockPos.v);
        }
        if (hasStats) {
            statsX = AnchorX(static_cast<float>(areaW), statsW, marginX, g_cfg.desktopStatsPos.h);
            statsY = AnchorY(static_cast<float>(areaH), statsH, marginY, vOffset, g_cfg.desktopStatsPos.v);
        }
    }

    // Compute tight bounding box covering drawn widgets (with halo/overhang padding)
    const float pad = std::ceil(12.0f * dpiScale);
    float bL = static_cast<float>(areaW), bT = static_cast<float>(areaH), bR = 0.0f, bB = 0.0f;
    if (hasClock) {
        bL = std::min(bL, clockX - pad);
        bT = std::min(bT, clockY - pad);
        bR = std::max(bR, clockX + clockW + pad);
        bB = std::max(bB, clockY + clockH + pad);
    }
    if (hasStats) {
        bL = std::min(bL, statsX - pad);
        bT = std::min(bT, statsY - pad);
        bR = std::max(bR, statsX + statsW + pad);
        bB = std::max(bB, statsY + statsH + pad);
    }

    int winL = std::clamp(static_cast<int>(std::floor(bL)), 0, areaW);
    int winT = std::clamp(static_cast<int>(std::floor(bT)), 0, areaH);
    int winR = std::clamp(static_cast<int>(std::ceil(bR)), winL + 1, areaW);
    int winB = std::clamp(static_cast<int>(std::ceil(bB)), winT + 1, areaH);
    int winW = winR - winL;
    int winH = winB - winT;

    if (!EnsureSurface(winW, winH)) {
        SafeRelease(dayLayout);
        return;
    }

    RECT bindRect{0, 0, winW, winH};
    if (SUCCEEDED(g_dcTarget->BindDC(g_memDC, &bindRect))) {
        g_dcTarget->BeginDraw();
        g_dcTarget->SetTransform(D2D1::Matrix3x2F::Translation(
            -static_cast<float>(winL), -static_cast<float>(winT)));
        g_dcTarget->Clear(D2D1::ColorF(0, 0, 0, 0));

        auto alignLineX = [&](float boxX, float boxW, float lineW, AnchorH h) {
            if (h == AnchorH::Center) return boxX + (boxW - lineW) / 2.0f;
            if (h == AnchorH::Right) return boxX + (boxW - lineW);
            return boxX;
        };

        if (hasClock) {
            float curY = clockY;
            if (g_cfg.enableTime) {
                float px = alignLineX(clockX, clockW, pillW, g_cfg.desktopClockPos.h);
                float pr = pillH / 2.0f;
                g_dcTarget->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(px, curY, px + pillW, curY + pillH), pr, pr), g_brPrimary);

                float tx = px + pillPadX;
                float ty = curY + (pillH - timeSz.height) / 2.0f;
                g_dcTarget->DrawText(ft.main.c_str(), static_cast<UINT32>(ft.main.size()), g_fTime,
                                     D2D1::RectF(tx, ty, tx + timeSz.width + 10.0f, ty + timeSz.height + 4.0f), g_brPillText);
                tx += timeSz.width;

                if (!ft.ampm.empty() && g_fAmpm) {
                    tx += 5.0f * s;
                    float ay = ty + timeSz.height - ampmSz.height - 2.0f * s;
                    g_dcTarget->DrawText(ft.ampm.c_str(), static_cast<UINT32>(ft.ampm.size()), g_fAmpm,
                                         D2D1::RectF(tx, ay, tx + ampmSz.width + 10.0f, ay + ampmSz.height + 4.0f), g_brPillText);
                    tx += ampmSz.width;
                }

                float iconCx = tx + 13.0f * s + iconSize / 2.0f;
                float iconCy = curY + pillH / 2.0f;
                DrawD2DClockGlyph(g_dcTarget, g_brPillText, iconCx, iconCy, iconSize);
                curY += pillH + 2.0f * s;
            }

            if (g_cfg.enableDate) {
                if (dayLayout) {
                    float dx = alignLineX(clockX, clockW, daySz.width, g_cfg.desktopClockPos.h);
                    g_dcTarget->DrawTextLayout(D2D1::Point2F(dx, curY), dayLayout, g_brPrimary);
                    curY += daySz.height - 2.0f * s;
                }
                if (g_fDate) {
                    float lx = alignLineX(clockX, clockW, dateLineW, g_cfg.desktopClockPos.h);
                    if (!fd.prefix.empty()) {
                        g_dcTarget->DrawText(fd.prefix.c_str(), static_cast<UINT32>(fd.prefix.size()), g_fDate,
                                             D2D1::RectF(lx, curY, lx + preSz.width + 20.0f, curY + dateLineH + 6.0f), g_brPrimary);
                        lx += preSz.width;
                    }
                    if (!fd.highlight.empty()) {
                        g_dcTarget->DrawText(fd.highlight.c_str(), static_cast<UINT32>(fd.highlight.size()), g_fDate,
                                             D2D1::RectF(lx, curY, lx + hiSz.width + 20.0f, curY + dateLineH + 6.0f), g_brAccent);
                        lx += hiSz.width;
                    }
                    if (!fd.suffix.empty()) {
                        g_dcTarget->DrawText(fd.suffix.c_str(), static_cast<UINT32>(fd.suffix.size()), g_fDate,
                                             D2D1::RectF(lx, curY, lx + sufSz.width + 20.0f, curY + dateLineH + 6.0f), g_brPrimary);
                    }
                }
            }
        }

        if (hasStats) {
            const float r = 36.0f * s;
            const float strokeW = std::max(3.5f, 5.0f * s);
            float gx = statsX;

            auto drawGauge = [&](const wchar_t* label, bool isCpu, double pct) {
                float cx = gx + box / 2.0f;
                float cy = statsY + box / 2.0f;
                bool alert = (pct >= 0.0 && pct > g_cfg.alertThreshold);

                float hr = (box - 2.0f * s) / 2.0f;
                g_dcTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), hr, hr), alert ? g_brAlertFill : g_brIdleFill);
                if (alert) {
                    g_dcTarget->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), hr, hr), g_brAlertStroke, 2.2f * s);
                }

                g_dcTarget->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), g_brTrack, strokeW);
                if (pct > 0.0) {
                    DrawD2DArc(g_dcTarget, alert ? g_brAlert : g_brAccent, cx, cy, r, strokeW, pct);
                }

                if (isCpu) {
                    DrawD2DCpuIcon(g_dcTarget, alert ? g_brAlert : g_brPrimary, cx, cy, 27.0f * s);
                } else {
                    DrawD2DRamIcon(g_dcTarget, alert ? g_brAlert : g_brPrimary, cx, cy, 27.0f * s);
                }

                float ly = statsY + box + 5.0f * s;
                if (g_fLbl) {
                    g_dcTarget->DrawText(label, static_cast<UINT32>(wcslen(label)), g_fLbl,
                                         D2D1::RectF(gx - 10.0f, ly, gx + box + 10.0f, ly + 18.0f * s), g_brSoft);
                }

                wchar_t vbuf[16]{};
                if (pct >= 0.0) swprintf_s(vbuf, L"%d%%", static_cast<int>(std::lround(pct)));
                else wcscpy_s(vbuf, L"--");
                float vy = ly + 16.0f * s;
                if (g_fVal) {
                    g_dcTarget->DrawText(vbuf, static_cast<UINT32>(wcslen(vbuf)), g_fVal,
                                         D2D1::RectF(gx - 10.0f, vy, gx + box + 10.0f, vy + 24.0f * s),
                                         alert ? g_brAlert : g_brPrimary);
                }

                gx += box + gaugeGap;
            };

            if (g_cfg.enableCPU) drawGauge(L"CPU", true, g_lastCpu);
            if (g_cfg.enableRAM) drawGauge(L"RAM", false, g_lastRam);
        }

        g_dcTarget->SetTransform(D2D1::Matrix3x2F::Identity());
        g_dcTarget->EndDraw();
    }

    SafeRelease(dayLayout);

    RECT targetRect{
        g_workArea.left + winL,
        g_workArea.top + winT,
        g_workArea.left + winL + winW,
        g_workArea.top + winT + winH,
    };
    POINT dstPt{targetRect.left, targetRect.top};
    SIZE dstSz{winW, winH};
    POINT srcPt{0, 0};
    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hwnd, nullptr, &dstPt, &dstSz, g_memDC, &srcPt, 0, &bf, ULW_ALPHA);
    EnsureZOrderAboveProgman(hwnd, targetRect);
}

static void CleanupResourcesAndClass() {
    DestroyD2DResources();
    DestroySurface();
    g_lastRenderKey.clear();
    SetRectEmpty(&g_lastPlacedArea);
    if (g_classRegistered) {
        UnregisterClassW(kWndClass, GetCurrentModuleHandle());
        g_classRegistered = false;
    }
    g_progman = nullptr;
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_WINDOWPOSCHANGING: {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && !(wp->flags & SWP_NOZORDER)) {
                wp->flags |= SWP_NOACTIVATE;
                HWND progman = g_progman.load();
                if (progman && IsWindow(progman)) {
                    HWND aboveProgman = GetWindow(progman, GW_HWNDPREV);
                    wp->hwndInsertAfter = (aboveProgman && aboveProgman != hWnd) ? aboveProgman : HWND_BOTTOM;
                } else {
                    wp->hwndInsertAfter = HWND_BOTTOM;
                }
            }
            return 0;
        }

        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            g_lastRenderKey.clear();
            RenderDesktop(true);
            return 0;

        case kMsgSettingsChanged:
            g_cfg = GetSettingsSnapshot();
            g_lastRenderKey.clear();
            SetTimer(hWnd, kTimerId, g_cfg.showSeconds ? 500 : 1000, nullptr);
            RenderDesktop(true);
            return 0;

        case kMsgDestroy:
            g_hwnd.store(nullptr);
            KillTimer(hWnd, kTimerId);
            DestroyWindow(hWnd);
            CleanupResourcesAndClass();
            return 0;

        case WM_TIMER:
            if (wParam == kTimerId) {
                if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) return 0;
                if (g_cfg.pauseOnFullscreen && IsFullscreenActive()) return 0;
                double cpu = g_cpuSampler.Sample();
                if (cpu >= 0.0) g_lastCpu = cpu;
                double ram = SampleRamPercent();
                if (ram >= 0.0) g_lastRam = ram;
                RenderDesktop(false);
            }
            return 0;

        case WM_DESTROY:
            KillTimer(hWnd, kTimerId);
            return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

static void WINAPI CreateOnProgmanThread(PVOID param) {
    HWND progman = reinterpret_cast<HWND>(param);
    if (g_hwnd.load() || !progman || !IsWindow(progman)) return;

    HMODULE hMod = GetCurrentModuleHandle();
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hMod;
    wc.lpszClassName = kWndClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        return;
    }
    g_classRegistered = true;

    g_cfg = GetSettingsSnapshot();
    g_cpuSampler.Reset();
    g_lastCpu = g_cpuSampler.Sample();
    g_lastRam = SampleRamPercent();
    g_lastRenderKey.clear();
    SetRectEmpty(&g_lastPlacedArea);

    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_workArea, 0);
    // Created directly on Progman's thread -> no cross-thread owner / AttachThreadInput side effect
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kWndClass, L"",
        WS_POPUP,
        g_workArea.left, g_workArea.top,
        1, 1,
        progman, nullptr, hMod, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
        UnregisterClassW(kWndClass, hMod);
        g_classRegistered = false;
        return;
    }

    g_progman = progman;
    g_hwnd = hwnd;
    SetTimer(hwnd, kTimerId, g_cfg.showSeconds ? 500 : 1000, nullptr);
    RenderDesktop(true);
    Wh_Log(L"Desktop Direct2D overlay created on Progman thread.");
}

static HWND FindOwnProgman(bool* foundOtherProcess = nullptr) {
    if (foundOtherProcess) *foundOtherProcess = false;
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) return nullptr;
    DWORD pid = 0;
    GetWindowThreadProcessId(progman, &pid);
    if (pid == GetCurrentProcessId()) return progman;
    if (foundOtherProcess) *foundOtherProcess = true;
    return nullptr;
}

static DWORD WINAPI BootstrapThreadProc(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
        bool otherShell = false;
        HWND progman = FindOwnProgman(&otherShell);
        if (otherShell) {
            // Non-shell explorer.exe instance; stop polling immediately.
            break;
        }
        if (!progman) continue;
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;
        RunFromWindowThread(progman, CreateOnProgmanThread, progman);
        break;
    }
    return 0;
}

BOOL Init() {
    g_runMsg = RegisterWindowMessageW(L"Windhawk_ChronosStats_RunOnProgman_v1");
    if (!g_runMsg) return FALSE;

    bool otherShell = false;
    HWND progman = FindOwnProgman(&otherShell);
    if (otherShell) return TRUE;  // Non-shell explorer.exe; idle cleanly.
    if (progman) {
        RunFromWindowThread(progman, CreateOnProgmanThread, progman);
        return TRUE;
    }
    g_workerThread = CreateThread(nullptr, 0, BootstrapThreadProc, nullptr, 0, nullptr);
    return g_workerThread != nullptr;
}

void SettingsChanged() {
    HWND hwnd = g_hwnd.load();
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, kMsgSettingsChanged, 0, 0);
    }
}

void Uninit() {
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    HWND hwnd = g_hwnd.load();
    if (hwnd && IsWindow(hwnd)) {
        // Destroy synchronously through our own window procedure (no unload hook needed)
        SendMessageW(hwnd, kMsgDestroy, 0, 0);
    }
}

}  // namespace DesktopBackend

// ---------------------------------------------------------------------------
// Windhawk Mod Lifecycle
// ---------------------------------------------------------------------------

static HostMode DetectHostMode() {
    wchar_t path[MAX_PATH]{};
    DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (len == 0) return HostMode::Unsupported;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? (name + 1) : path;
    if (_wcsicmp(name, L"LockApp.exe") == 0) return HostMode::LockScreen;
    if (_wcsicmp(name, L"explorer.exe") == 0) return HostMode::Desktop;
    return HostMode::Unsupported;
}

BOOL Wh_ModInit() {
    g_hostMode = DetectHostMode();
    if (g_hostMode == HostMode::Unsupported) return FALSE;

    RefreshSharedSettings();
    ModSettings initial = GetSettingsSnapshot();
    if (g_hostMode == HostMode::LockScreen && !initial.enableOnLockScreen) return FALSE;
    if (g_hostMode == HostMode::Desktop && !initial.enableOnDesktop) return FALSE;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;

    static LocalDeviceNotifySubscribeParams s_displayParams = {DisplaySettingCallback, nullptr};
    PowerSettingRegisterNotification(
        &kGuidConsoleDisplayState, DEVICE_NOTIFY_CALLBACK,
        reinterpret_cast<HANDLE>(&s_displayParams), &g_hDisplayNotify);

    static LocalDeviceNotifySubscribeParams s_suspendParams = {SuspendResumeCallback, nullptr};
    g_hSuspendResumeNotify = RegisterSuspendResumeNotification(
        reinterpret_cast<HANDLE>(&s_suspendParams), DEVICE_NOTIFY_CALLBACK);

    BOOL ok = (g_hostMode == HostMode::LockScreen)
                  ? LockBackend::Init()
                  : DesktopBackend::Init();
    if (!ok) {
        if (g_hDisplayNotify) { PowerSettingUnregisterNotification(g_hDisplayNotify); g_hDisplayNotify = nullptr; }
        if (g_hSuspendResumeNotify) { UnregisterSuspendResumeNotification(g_hSuspendResumeNotify); g_hSuspendResumeNotify = nullptr; }
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (g_hDisplayNotify) { PowerSettingUnregisterNotification(g_hDisplayNotify); g_hDisplayNotify = nullptr; }
    if (g_hSuspendResumeNotify) { UnregisterSuspendResumeNotification(g_hSuspendResumeNotify); g_hSuspendResumeNotify = nullptr; }
    if (g_stopEvent) SetEvent(g_stopEvent);

    if (g_hostMode == HostMode::LockScreen) {
        LockBackend::Uninit();
    } else if (g_hostMode == HostMode::Desktop) {
        DesktopBackend::Uninit();
    }

    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
}

void Wh_ModSettingsChanged() {
    RefreshSharedSettings();
    if (g_hostMode == HostMode::LockScreen) {
        LockBackend::SettingsChanged();
    } else if (g_hostMode == HostMode::Desktop) {
        DesktopBackend::SettingsChanged();
    }
}
