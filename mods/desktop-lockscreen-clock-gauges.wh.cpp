// ==WindhawkMod==
// @id              desktop-lockscreen-clock-gauges
// @name            Desktop & Lock Screen Clock & Gauges
// @description     Minimal clock & date plus circular CPU, RAM, GPU, Battery, and Disk gauges with alert glow, network speed, theme presets, and optional frosted cards on BOTH Windows 11 Lock Screen and Desktop.
// @version         1.2.0
// @author          Ashok Maru
// @github          https://github.com/maruashok
// @license         GPL-3.0-only
// @include         LockApp.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -ld2d1 -ldwrite -lgdi32 -luser32 -lole32 -loleaut32 -lruntimeobject -lpowrprof -lshell32 -lpdh -liphlpapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop & Lock Screen Clock & Gauges

A lightweight **Windhawk** mod for Windows 11 that displays a clean **Clock & Date** widget, optional **Greeting**, **circular system ring gauges** (CPU, RAM, GPU, Battery, and Disk) with built-in vector icons and automatic **high-usage / low-battery highlight glow**, and a compact **live network speed readout** on **both**:

- **Windows 11 Lock Screen** (`LockApp.exe` — UWP XAML overlay driven by native `DispatcherTimer`; never touches `LogonUI.exe` / `winlogon.exe`)
- **Windows 11 Desktop / Home Screen** (`explorer.exe` — click-through Direct2D overlay running on `Progman`'s thread)

## Preview

### Crimson & Ivory — Bahnschrift + Anurati, Greeting, Left Pill Icon, Seconds & Inside Ring %
![Desktop & Lock Screen Clock & Gauges Preview](https://raw.githubusercontent.com/maruashok/ChronosStats/main/screenshots/preview.jpg)

### All 5 Gauges (`2-Col Grid`), GPU `>75%` Alert Glow, Charging Bolt & Network Speed
![Desktop & Lock Screen Clock & Gauges All Features](https://raw.githubusercontent.com/maruashok/ChronosStats/main/screenshots/all-features.jpg)

### Cyber Cyan — Frosted Card Backdrop, Acrylic / Glass Sheen, 24-Hour Clock & Low-Battery Alert
![Desktop & Lock Screen Clock & Gauges Cyber Cyan Frosted Card](https://raw.githubusercontent.com/maruashok/ChronosStats/main/screenshots/cyber-cyan-glass.jpg)

### Theme Presets, Ring Thickness & Alert States
![Desktop & Lock Screen Clock & Gauges Theme Presets and Layouts](https://raw.githubusercontent.com/maruashok/ChronosStats/main/screenshots/presets-showcase.jpg)

## Why a Separate Mod?
Existing mods handle the Lock Screen and Desktop separately, with different styles and settings. **Desktop & Lock Screen Clock & Gauges** combines both screens into one lightweight mod with matching circular vector ring gauges (CPU, RAM, GPU, Battery, Disk), automatic high-usage and low-battery alert glow, live network speed, shared theme presets/hex colors/fonts/date formats, and independent 9-point placement per screen.

## Features
- **Both Screens:** Independent toggles and **9-point anchor positions** (`top`/`middle`/`bottom` × `left`/`center`/`right`) for the Lock Screen and Desktop. Groups sharing the same anchor stack cleanly.
- **Per-Module Toggles:** Show or hide **Time**, **Date**, **Greeting**, **CPU**, **RAM**, **GPU** (PDH 3D engine), **Battery** (charging bolt + auto-hidden on desktops without a battery), **Disk (`C:`)**, and **Network Speed** (`↓ / ↑`).
- **Circular Ring Gauges & Alert Glow:** Crisp built-in vector icons with rounded arcs, configurable **ring thickness** (`2–12 px`), **Below Ring** or **Inside Ring (Compact)** percentage placement, **Auto / Single Row / 2-Column Grid** layout, high-usage highlight (`>75%` default), and low-battery alert (`≤20%` default when discharging).
- **Greeting / Custom Text:** Automatic time-of-day greeting (`Good Morning / Afternoon / Evening / Night` + optional name) or custom text line above the time pill.
- **5 Built-In Theme Presets + Custom Hex:** `Crimson & Ivory`, `Cyber Cyan`, `Monochrome White`, `Emerald`, `Amber Gold`, or `Custom` (`#RGB`, `#RRGGBB`, `#AARRGGBB`).
- **Frosted Cards, Blur & Drop Shadow:** Optional translucent rounded cards with **real `AcrylicBrush` (`HostBackdrop`)** on the Lock Screen and a layered glass sheen + hairline rim on the Desktop, plus optional text drop shadow for bright wallpapers.
- **Typography & Fonts:** Built-in Windows font picker + `Custom` font input, separate **Weekday Font Override**, **Weekday Font Weight**, **Weekday Letter Spacing** (`Auto` or `0–24 px`), **Clock & Date Line Alignment**, and **Clock Pill Icon Position** (`Left` / `Right` / `Auto`).
- **Time & Date Formats:** 12/24-hour clock, live seconds, `:` or `.` time separator, locale-aware AM/PM marker, English-only ordinal suffix, and 8 date presets (`Default`, `Uppercase Spaced`, `Weekday + Month Day`, `Day Month, Year`, `DD/MM/YYYY`, `MM/DD/YYYY`, `ISO`, and `Custom`).
- **Low Overhead:** Native Lock Screen `DispatcherTimer`, cached Direct2D brushes/text formats, tight bounding-box layered DIB, skipped unchanged frames, and automatic pause when the display is off, asleep, or (on Desktop) when a fullscreen app/game is active.

## Security & Compatibility
- Exclusively targets `LockApp.exe` and `explorer.exe`. Never injects into `LogonUI.exe` or `winlogon.exe` (Secure Desktop).
- Desktop overlay runs on `Progman`'s own thread (no cross-thread owner), is click-through, survives `Win + D`, and stays strictly below normal app windows.
- Restores hidden Windows Lock Screen elements via `ReadLocalValue`/`ClearValue` so Windows' own bindings stay intact.

## Limitations & Tips
- **Primary monitor only:** Desktop layout uses the primary monitor's work area (`SPI_GETWORKAREA`).
- **Above desktop icons (click-through):** Desktop overlay sits directly above `Progman` so it survives `Win + D`; clicks always pass straight through to desktop icons.
- **GPU in Lock Screen AppContainer:** If `LockApp.exe` restricts PDH counters on a build, GPU gracefully displays `--`.
- **Per-user fonts on Lock Screen:** `LockApp.exe` runs in an AppContainer and can only load fonts installed system-wide in `C:\Windows\Fonts`.
- **Disable other lock-screen clock mods** (such as `Lock Screen Clock Styler`) to avoid conflicts.

## Credits & License
Licensed under **GPL-3.0-only**. The `LockApp.exe` UI-thread marshalling, visual-tree scanning, and local-value tracking helpers are adapted from [Lock Screen Clock Styler](https://github.com/ali0zdas/windhawk-mod-lock-screen-clock-styler) by **ali0zdas** (`GPL-3.0-only`). The `RunFromWindowThread` / `GetCurrentModuleHandle` pattern follows [Desktop Live Overlay](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/desktop-live-overlay.wh.cpp).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- General:
    - enableOnLockScreen: true
      $name: "Enable on Lock Screen"
      $description: "Show widgets on the Windows 11 Lock Screen (LockApp.exe)."
    - enableOnDesktop: true
      $name: "Enable on Desktop (Home Screen)"
      $description: "Show click-through widgets on the Windows Desktop (explorer.exe)."
    - hideDefaultLockWidgets: true
      $name: "Hide Default Lock Screen Widgets"
      $description: "Hide Windows' default Lock Screen detail cards and widgets."
    - pauseOnFullscreen: true
      $name: "Pause Desktop Updates in Fullscreen"
      $description: "Pause Desktop repaints during fullscreen games or presentation mode."
  $name: "General"
  $description: "Choose where Desktop & Lock Screen Clock & Gauges appears and power behavior."

- Modules:
    - enableTime: true
      $name: "Show Time Pill"
      $description: "Show or hide the time pill."
    - enableDate: true
      $name: "Show Date & Weekday"
      $description: "Show or hide the weekday and date lines."
    - enableCPU: true
      $name: "Show CPU Gauge"
      $description: "Show or hide the circular CPU usage gauge."
    - enableRAM: true
      $name: "Show RAM Gauge"
      $description: "Show or hide the circular RAM usage gauge."
    - enableGPU: true
      $name: "Show GPU Gauge"
      $description: "Show or hide the circular GPU 3D engine utilization gauge."
    - enableBattery: false
      $name: "Show Battery Gauge"
      $description: "Show battery % and charging state (auto-hidden on desktops without a battery)."
    - enableDisk: false
      $name: "Show Disk (C:) Gauge"
      $description: "Show circular used-space gauge for the C: drive."
    - enableNetwork: true
      $name: "Show Network Speed"
      $description: "Show compact download/upload speeds below the gauges."
    - enableGreeting: true
      $name: "Show Greeting / Custom Text"
      $description: "Show a time-of-day greeting or custom line above the time pill."
  $name: "Modules"
  $description: "Turn individual widgets on or off independently."

- LockScreenPosition:
    - clockPosition: middle-left
      $name: "Clock & Date Position"
      $description: "9-point anchor position on the Lock Screen."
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
      $name: "Stats & Gauges Position"
      $description: "9-point anchor position on the Lock Screen. Stacks cleanly if equal to Clock & Date Position."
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
      $description: "9-point anchor position on the Desktop."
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
      $name: "Stats & Gauges Position"
      $description: "9-point anchor position on the Desktop. Stacks cleanly if equal to Clock & Date Position."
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
    - statsLayout: auto
      $name: "Gauge Grid Layout"
      $description: "Auto uses a single row for up to 3 gauges and a 2-column grid for 4 or more."
      $options:
        - auto: "Auto (Row <=3, Grid 4+)"
        - row: "Single Row"
        - grid: "2-Column Grid"
    - percentPosition: inside
      $name: "Percentage Position"
      $description: "Display the percentage beneath the ring or centered inside the ring."
      $options:
        - below: "Below Ring (Icon Inside)"
        - inside: "Inside Ring (Compact)"
    - clockTextAlign: auto
      $name: "Clock & Date Line Alignment"
      $description: "Align time pill, weekday, and date relative to each other. Auto centers Uppercase Spaced and matches screen anchor otherwise."
      $options:
        - auto: "Auto"
        - left: "Left"
        - center: "Center"
        - right: "Right"
    - marginX: 54
      $name: "Horizontal Edge Margin (px)"
      $description: "Equal outer spacing from the left and right edges."
    - marginY: 48
      $name: "Vertical Edge Margin (px)"
      $description: "Outer spacing from the top and bottom edges."
    - verticalOffset: 0
      $name: "Vertical Offset (px)"
      $description: "Fine-tune both groups up (negative) or down (positive)."
    - scalePercent: 100
      $name: "Scale (%)"
      $description: "Overall size multiplier for both widgets (60-180 recommended)."
  $name: "Layout & Scale"
  $description: "Gauge arrangement, margins, offset, and overall size."

- Appearance:
    - themePreset: crimson
      $name: "Theme Preset"
      $description: "Pick a built-in color preset or select Custom to use the hex codes in Colors."
      $options:
        - crimson: "Crimson & Ivory"
        - cyber_cyan: "Cyber Cyan"
        - monochrome: "Monochrome White"
        - emerald: "Emerald"
        - amber: "Amber Gold"
        - custom: "Custom (uses Colors group below)"
    - cardBackdrop: false
      $name: "Frosted Card Backdrop"
      $description: "Draw a subtle translucent rounded card behind each widget group."
    - cardOpacity: 55
      $name: "Card Opacity (%)"
      $description: "Opacity of the frosted card backdrop (0-100)."
    - cardBlur: true
      $name: "Acrylic Blur / Glass Sheen"
      $description: "Uses real AcrylicBrush blur on Lock Screen and a layered glass sheen on Desktop rounded cards."
    - textShadow: true
      $name: "Text Drop Shadow"
      $description: "Add a subtle dark drop shadow behind text for bright wallpapers."
  $name: "Appearance & Theme Presets"
  $description: "One-click color presets, optional frosted cards, and text shadow."

- Colors:
    - primaryColor: "#FFF2D4"
      $name: "Primary Color (Hex)"
      $description: "Used when Theme Preset is set to Custom."
    - accentColor: "#E11923"
      $name: "Accent Color (Hex)"
      $description: "Used when Theme Preset is set to Custom."
    - pillTextColor: "#180A02"
      $name: "Time Pill Text Color (Hex)"
      $description: "Used when Theme Preset is set to Custom."
    - alertColor: "#FF9628"
      $name: "Alert Highlight Color (Hex)"
      $description: "Used when Theme Preset is set to Custom."
    - alertThreshold: 75
      $name: "High Usage Threshold (%)"
      $description: "Trigger highlight above this % for CPU/RAM/GPU/Disk (1-100)."
    - lowBatteryThreshold: 20
      $name: "Low Battery Threshold (%)"
      $description: "Trigger alert highlight at or below this battery % when discharging."
  $name: "Colors & Alert Thresholds"
  $description: "Custom hex codes (#RGB, #RRGGBB, #AARRGGBB) and highlight triggers."

- Fonts:
    - fontFamily: "Bahnschrift"
      $name: "Primary Font"
      $description: "Pick a built-in Windows font or choose Custom to type any font name below."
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
    - customFontFamily: "Anurati"
      $name: "Custom Primary Font"
      $description: "Typed font name used when Primary Font is set to Custom."
    - weekdayFontFamily: custom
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
    - customWeekdayFontFamily: "Anurati"
      $name: "Custom Weekday Font"
      $description: "Typed font name used when Weekday Font Override is set to Custom (falls back gracefully if not installed)."
  $name: "Fonts"
  $description: "Choose from built-in Windows fonts or type a custom font name."

- Greeting:
    - mode: auto
      $name: "Greeting Mode"
      $description: "Automatic time-of-day greeting or custom text line."
      $options:
        - auto: "Auto (Good Morning / Afternoon / Evening / Night)"
        - custom: "Custom Text"
    - userName: ""
      $name: "Your Name (Optional)"
      $description: "Appended to Auto greetings (e.g., Good Afternoon, Ashok)."
    - customText: ""
      $name: "Custom Greeting Text"
      $description: "Displayed when Greeting Mode is set to Custom Text."
  $name: "Greeting"
  $description: "Configure the optional greeting line above the clock."

- Typography:
    - weekdayWeight: auto
      $name: "Weekday Font Weight"
      $description: "Auto uses Normal for Uppercase Spaced and Light for other formats."
      $options:
        - auto: "Auto"
        - thin: "Thin"
        - light: "Light"
        - normal: "Normal"
        - semibold: "SemiBold"
        - bold: "Bold"
    - weekdaySpacing: -1
      $name: "Weekday Letter Spacing (px)"
      $description: "Set -1 for Auto (9.5 px on Uppercase Spaced, 0 otherwise), or 0-24 px."
    - ringThickness: 5
      $name: "Gauge Ring Thickness (px)"
      $description: "Progress arc thickness before scaling (2-12 px)."
  $name: "Typography & Ring Style"
  $description: "Fine-tune weekday weight, letter spacing, and circular ring thickness."

- TimeAndDate:
    - use24Hour: false
      $name: "Use 24-Hour Clock"
      $description: "Show 24-hour time instead of 12-hour AM/PM format."
    - timeSeparator: colon
      $name: "Time Separator"
      $description: "Character shown between hours, minutes, and seconds."
      $options:
        - dot: "Dot (10.45 AM)"
        - colon: "Colon (10:45 AM)"
    - pillIconPosition: left
      $name: "Clock Pill Icon Position"
      $description: "Place the small clock icon on the left or right inside the time pill. Auto puts it left for Uppercase Spaced."
      $options:
        - auto: "Auto"
        - left: "Left"
        - right: "Right"
    - showSeconds: true
      $name: "Show Seconds"
      $description: "Show live seconds inside the time pill."
    - dateFormat: uppercase_spaced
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

#include <winsock2.h>
#include <ws2ipdef.h>
#include <windows.h>
#undef GetCurrentTime
#include <d2d1.h>
#include <dwrite.h>
#include <dwrite_1.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <pdh.h>
#include <pdhmsg.h>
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

enum class HostMode { Unsupported, LockScreen, Desktop };
enum class AnchorH { Left, Center, Right };
enum class AnchorV { Top, Middle, Bottom };
enum class GaugeKind { Cpu, Ram, Gpu, Battery, Disk };
enum class StatsLayoutMode { Auto, Row, Grid2 };
enum class ClockAlignMode { Auto, Left, Center, Right };
enum class PillIconMode { Auto, Left, Right };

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

    wu::Color ToWinRT() const { return wu::Color{a, r, g, b}; }
    wu::Color ToWinRT(uint8_t alpha) const { return wu::Color{alpha, r, g, b}; }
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
    bool hideDefaultLockWidgets = true;
    bool pauseOnFullscreen = true;

    bool enableTime = true;
    bool enableDate = true;
    bool enableCPU = true;
    bool enableRAM = true;
    bool enableGPU = true;
    bool enableBattery = false;
    bool enableDisk = false;
    bool enableNetwork = true;
    bool enableGreeting = true;

    std::wstring greetingMode = L"auto";
    std::wstring greetingName;
    std::wstring greetingCustom;

    std::wstring weekdayWeight = L"auto";
    double weekdaySpacing = -1.0;
    double ringThickness = 5.0;

    AnchorPos lockClockPos{AnchorH::Left, AnchorV::Middle};
    AnchorPos lockStatsPos{AnchorH::Right, AnchorV::Middle};
    AnchorPos desktopClockPos{AnchorH::Left, AnchorV::Middle};
    AnchorPos desktopStatsPos{AnchorH::Right, AnchorV::Middle};

    StatsLayoutMode statsLayout = StatsLayoutMode::Auto;
    ClockAlignMode clockTextAlign = ClockAlignMode::Auto;
    PillIconMode pillIconPosition = PillIconMode::Left;
    bool percentInside = true;
    double marginX = 54.0;
    double marginY = 48.0;
    double verticalOffset = 0.0;
    double scale = 1.0;

    bool cardBackdrop = false;
    bool cardBlur = true;
    double cardOpacity = 0.55;
    bool textShadow = true;
    ColorRGBA cardBgColor{255, 10, 12, 18};

    ColorRGBA primaryColor{255, 255, 242, 212};
    ColorRGBA accentColor{255, 225, 25, 35};
    ColorRGBA pillTextColor{255, 24, 10, 2};
    ColorRGBA alertColor{255, 255, 150, 40};
    double alertThreshold = 75.0;
    double lowBatteryThreshold = 20.0;

    std::wstring fontFamily = L"Bahnschrift";
    std::wstring weekdayFontFamily = L"Anurati";

    bool use24Hour = false;
    bool useDotTimeSeparator = false;
    bool showSeconds = true;
    std::wstring dateFormat = L"uppercase_spaced";
    std::wstring customDateFormat = L"ddd, dd MMM yyyy";
    uint32_t generation = 0;

    std::wstring EffectiveWeekdayFont() const {
        return weekdayFontFamily.empty() ? fontFamily : weekdayFontFamily;
    }

    int EffectiveGridCols(int gaugeCount) const {
        if (gaugeCount <= 1) return 1;
        if (statsLayout == StatsLayoutMode::Row) return gaugeCount;
        if (statsLayout == StatsLayoutMode::Grid2) return 2;
        return (gaugeCount >= 4) ? 2 : gaugeCount;
    }

    bool IsSpacedPreset() const {
        return dateFormat == L"uppercase_spaced";
    }

    bool IsPillIconLeft() const {
        if (pillIconPosition == PillIconMode::Left) return true;
        if (pillIconPosition == PillIconMode::Right) return false;
        return IsSpacedPreset();
    }

    AnchorH EffectiveClockAlign(AnchorH fallback) const {
        if (clockTextAlign == ClockAlignMode::Left) return AnchorH::Left;
        if (clockTextAlign == ClockAlignMode::Center) return AnchorH::Center;
        if (clockTextAlign == ClockAlignMode::Right) return AnchorH::Right;
        return IsSpacedPreset() ? AnchorH::Center : fallback;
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

std::mutex g_settingsMutex;
ModSettings g_sharedSettings;

// ---------------------------------------------------------------------------
// Settings Parsing & Theme Presets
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

static void ApplyThemePreset(std::wstring const& preset, ModSettings& cfg) {
    if (preset == L"cyber_cyan") {
        cfg.primaryColor = {255, 234, 247, 255};
        cfg.accentColor = {255, 0, 212, 255};
        cfg.pillTextColor = {255, 6, 24, 38};
        cfg.alertColor = {255, 255, 122, 56};
        cfg.cardBgColor = {255, 8, 22, 34};
    } else if (preset == L"monochrome") {
        cfg.primaryColor = {255, 255, 255, 255};
        cfg.accentColor = {255, 255, 255, 255};
        cfg.pillTextColor = {255, 24, 24, 24};
        cfg.alertColor = {255, 255, 150, 40};
        cfg.cardBgColor = {255, 18, 18, 20};
    } else if (preset == L"emerald") {
        cfg.primaryColor = {255, 232, 255, 243};
        cfg.accentColor = {255, 16, 217, 139};
        cfg.pillTextColor = {255, 4, 33, 22};
        cfg.alertColor = {255, 255, 176, 32};
        cfg.cardBgColor = {255, 8, 28, 20};
    } else if (preset == L"amber") {
        cfg.primaryColor = {255, 255, 248, 231};
        cfg.accentColor = {255, 255, 167, 38};
        cfg.pillTextColor = {255, 31, 18, 2};
        cfg.alertColor = {255, 255, 77, 77};
        cfg.cardBgColor = {255, 28, 18, 8};
    } else if (preset == L"custom") {
        cfg.primaryColor = ParseHexColor(ReadStrSetting(L"Colors.primaryColor"), cfg.primaryColor);
        cfg.accentColor = ParseHexColor(ReadStrSetting(L"Colors.accentColor"), cfg.accentColor);
        cfg.pillTextColor = ParseHexColor(ReadStrSetting(L"Colors.pillTextColor"), cfg.pillTextColor);
        cfg.alertColor = ParseHexColor(ReadStrSetting(L"Colors.alertColor"), cfg.alertColor);
        cfg.cardBgColor = {255, 12, 12, 16};
    } else {
        // crimson (default)
        cfg.primaryColor = {255, 255, 242, 212};
        cfg.accentColor = {255, 225, 25, 35};
        cfg.pillTextColor = {255, 24, 10, 2};
        cfg.alertColor = {255, 255, 150, 40};
        cfg.cardBgColor = {255, 24, 10, 8};
    }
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
    cfg.enableGPU = Wh_GetIntSetting(L"Modules.enableGPU") != 0;
    cfg.enableBattery = Wh_GetIntSetting(L"Modules.enableBattery") != 0;
    cfg.enableDisk = Wh_GetIntSetting(L"Modules.enableDisk") != 0;
    cfg.enableNetwork = Wh_GetIntSetting(L"Modules.enableNetwork") != 0;
    cfg.enableGreeting = Wh_GetIntSetting(L"Modules.enableGreeting") != 0;

    std::wstring gm = ReadStrSetting(L"Greeting.mode");
    cfg.greetingMode = gm.empty() ? L"auto" : gm;
    cfg.greetingName = ReadStrSetting(L"Greeting.userName");
    cfg.greetingCustom = ReadStrSetting(L"Greeting.customText");

    std::wstring ww = ReadStrSetting(L"Typography.weekdayWeight");
    cfg.weekdayWeight = ww.empty() ? L"auto" : ww;
    int ws = Wh_GetIntSetting(L"Typography.weekdaySpacing");
    cfg.weekdaySpacing = (ws < 0) ? -1.0 : static_cast<double>(std::clamp(ws, 0, 24));
    int rt = Wh_GetIntSetting(L"Typography.ringThickness");
    cfg.ringThickness = static_cast<double>(std::clamp(rt <= 0 ? 5 : rt, 2, 12));

    cfg.lockClockPos = ParseAnchor(ReadStrSetting(L"LockScreenPosition.clockPosition"), {AnchorH::Left, AnchorV::Middle});
    cfg.lockStatsPos = ParseAnchor(ReadStrSetting(L"LockScreenPosition.statsPosition"), {AnchorH::Right, AnchorV::Middle});
    cfg.desktopClockPos = ParseAnchor(ReadStrSetting(L"DesktopPosition.clockPosition"), {AnchorH::Left, AnchorV::Middle});
    cfg.desktopStatsPos = ParseAnchor(ReadStrSetting(L"DesktopPosition.statsPosition"), {AnchorH::Right, AnchorV::Middle});

    std::wstring sl = ReadStrSetting(L"Layout.statsLayout");
    if (sl == L"row") cfg.statsLayout = StatsLayoutMode::Row;
    else if (sl == L"grid") cfg.statsLayout = StatsLayoutMode::Grid2;
    else cfg.statsLayout = StatsLayoutMode::Auto;

    std::wstring ca = ReadStrSetting(L"Layout.clockTextAlign");
    if (ca == L"left") cfg.clockTextAlign = ClockAlignMode::Left;
    else if (ca == L"center") cfg.clockTextAlign = ClockAlignMode::Center;
    else if (ca == L"right") cfg.clockTextAlign = ClockAlignMode::Right;
    else cfg.clockTextAlign = ClockAlignMode::Auto;

    std::wstring ip = ReadStrSetting(L"TimeAndDate.pillIconPosition");
    if (ip == L"left") cfg.pillIconPosition = PillIconMode::Left;
    else if (ip == L"right") cfg.pillIconPosition = PillIconMode::Right;
    else cfg.pillIconPosition = PillIconMode::Auto;

    cfg.percentInside = (ReadStrSetting(L"Layout.percentPosition") == L"inside");
    cfg.marginX = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.marginX"), 0, 400));
    cfg.marginY = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.marginY"), 0, 400));
    cfg.verticalOffset = static_cast<double>(std::clamp(Wh_GetIntSetting(L"Layout.verticalOffset"), -500, 500));

    int pct = Wh_GetIntSetting(L"Layout.scalePercent");
    if (pct <= 0) pct = 100;
    cfg.scale = static_cast<double>(std::clamp(pct, 50, 200)) / 100.0;

    ApplyThemePreset(ReadStrSetting(L"Appearance.themePreset"), cfg);
    cfg.cardBackdrop = Wh_GetIntSetting(L"Appearance.cardBackdrop") != 0;
    cfg.cardBlur = Wh_GetIntSetting(L"Appearance.cardBlur") != 0;
    int co = Wh_GetIntSetting(L"Appearance.cardOpacity");
    cfg.cardOpacity = static_cast<double>(std::clamp(co < 0 ? 55 : co, 0, 100)) / 100.0;
    cfg.textShadow = Wh_GetIntSetting(L"Appearance.textShadow") != 0;

    int thr = Wh_GetIntSetting(L"Colors.alertThreshold");
    if (thr <= 0) thr = 75;
    cfg.alertThreshold = static_cast<double>(std::clamp(thr, 1, 100));

    int lbt = Wh_GetIntSetting(L"Colors.lowBatteryThreshold");
    if (lbt <= 0) lbt = 20;
    cfg.lowBatteryThreshold = static_cast<double>(std::clamp(lbt, 1, 90));

    std::wstring ff = ReadStrSetting(L"Fonts.fontFamily");
    if (ff == L"custom") ff = ReadStrSetting(L"Fonts.customFontFamily");
    cfg.fontFamily = ff.empty() ? L"Bahnschrift" : ff;

    std::wstring wf = ReadStrSetting(L"Fonts.weekdayFontFamily");
    if (wf == L"custom") wf = ReadStrSetting(L"Fonts.customWeekdayFontFamily");
    cfg.weekdayFontFamily = wf;

    cfg.use24Hour = Wh_GetIntSetting(L"TimeAndDate.use24Hour") != 0;
    cfg.useDotTimeSeparator = (ReadStrSetting(L"TimeAndDate.timeSeparator") != L"colon");
    cfg.showSeconds = Wh_GetIntSetting(L"TimeAndDate.showSeconds") != 0;
    std::wstring df = ReadStrSetting(L"TimeAndDate.dateFormat");
    cfg.dateFormat = df.empty() ? L"uppercase_spaced" : df;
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
// Time / Date Formatting (Locale-Aware)
// ---------------------------------------------------------------------------

struct FormattedTime {
    std::wstring main;
    std::wstring ampm;
};

struct FormattedDate {
    std::wstring primaryLine;
    std::wstring prefix;
    std::wstring highlight;
    std::wstring suffix;
};

static bool IsEnglishUserLocale() {
    wchar_t loc[LOCALE_NAME_MAX_LENGTH]{};
    if (GetUserDefaultLocaleName(loc, ARRAYSIZE(loc)) > 0) {
        return (_wcsnicmp(loc, L"en", 2) == 0);
    }
    return true;
}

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
        wchar_t marker[32]{};
        if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"tt", marker, ARRAYSIZE(marker)) > 0 && marker[0]) {
            out.ampm = marker;
        } else {
            out.ampm = (hour >= 12) ? L"PM" : L"AM";
        }
        hour %= 12;
        if (hour == 0) hour = 12;
    }

    wchar_t buf[32]{};
    const wchar_t sep = cfg.useDotTimeSeparator ? L'.' : L':';
    if (cfg.showSeconds) {
        if (cfg.use24Hour) swprintf_s(buf, L"%02d%c%02d%c%02d", hour, sep, st.wMinute, sep, st.wSecond);
        else swprintf_s(buf, L"%d%c%02d%c%02d", hour, sep, st.wMinute, sep, st.wSecond);
    } else {
        if (cfg.use24Hour) swprintf_s(buf, L"%02d%c%02d", hour, sep, st.wMinute);
        else swprintf_s(buf, L"%d%c%02d", hour, sep, st.wMinute);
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
        d.primaryLine = weekday;
        d.prefix = std::wstring(month) + L" ";
        wchar_t ord[24]{};
        if (IsEnglishUserLocale()) {
            swprintf_s(ord, L"%d%s", st.wDay, OrdinalSuffix(st.wDay));
        } else {
            swprintf_s(ord, L"%d", st.wDay);
        }
        d.highlight = ord;
        d.suffix = L".";
    }
    return d;
}

// ---------------------------------------------------------------------------
// Hardware Samplers (CPU, RAM, GPU, Battery, Disk, Network)
// ---------------------------------------------------------------------------

struct CpuSampler {
    bool initialized = false;
    ULONGLONG prevIdle = 0, prevKernel = 0, prevUser = 0;
    double lastPercent = -1.0;

    static ULONGLONG ToU64(FILETIME const& ft) {
        return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    }
    void Reset() { initialized = false; lastPercent = -1.0; }

    double Sample() {
        FILETIME idleFt{}, kernelFt{}, userFt{};
        if (!GetSystemTimes(&idleFt, &kernelFt, &userFt)) return -1.0;
        ULONGLONG idle = ToU64(idleFt), kernel = ToU64(kernelFt), user = ToU64(userFt);
        if (!initialized) {
            prevIdle = idle; prevKernel = kernel; prevUser = user;
            initialized = true;
            return lastPercent;
        }
        ULONGLONG dIdle = idle - prevIdle, dKernel = kernel - prevKernel, dUser = user - prevUser;
        prevIdle = idle; prevKernel = kernel; prevUser = user;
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
    return std::clamp((static_cast<double>(mem.ullTotalPhys - mem.ullAvailPhys) /
                       static_cast<double>(mem.ullTotalPhys)) * 100.0, 0.0, 100.0);
}

struct GpuSampler {
    PDH_HQUERY query = nullptr;
    PDH_HCOUNTER counter = nullptr;
    bool attempted = false;
    bool primed = false;
    double lastPercent = -1.0;

    void Close() {
        if (query) { PdhCloseQuery(query); query = nullptr; }
        counter = nullptr;
        attempted = false;
        primed = false;
        lastPercent = -1.0;
    }

    bool EnsureOpen() {
        if (query && counter) return true;
        if (attempted) return false;
        attempted = true;
        if (PdhOpenQueryW(nullptr, 0, &query) != ERROR_SUCCESS) {
            query = nullptr;
            return false;
        }
        if (PdhAddEnglishCounterW(query, L"\\GPU Engine(*engtype_3D)\\Utilization Percentage", 0, &counter) != ERROR_SUCCESS) {
            Close();
            attempted = true;
            return false;
        }
        PdhCollectQueryData(query);
        primed = true;
        return true;
    }

    double Sample() {
        if (!EnsureOpen()) return -1.0;
        if (PdhCollectQueryData(query) != ERROR_SUCCESS) return lastPercent;
        if (!primed) { primed = true; return lastPercent; }

        DWORD bufSize = 0, itemCount = 0;
        PDH_STATUS st = PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufSize, &itemCount, nullptr);
        if (st != static_cast<PDH_STATUS>(PDH_MORE_DATA) || bufSize == 0) {
            return lastPercent;
        }
        std::vector<BYTE> buf(bufSize);
        auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buf.data());
        if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufSize, &itemCount, items) != ERROR_SUCCESS) {
            return lastPercent;
        }
        double total = 0.0;
        for (DWORD i = 0; i < itemCount; i++) {
            if (items[i].FmtValue.CStatus == ERROR_SUCCESS || items[i].FmtValue.CStatus == PDH_CSTATUS_NEW_DATA) {
                total += items[i].FmtValue.doubleValue;
            }
        }
        lastPercent = std::clamp(total, 0.0, 100.0);
        return lastPercent;
    }
};

struct BatterySample {
    bool present = false;
    bool charging = false;
    double percent = -1.0;
};

static BatterySample SampleBattery() {
    SYSTEM_POWER_STATUS sps{};
    BatterySample out;
    if (!GetSystemPowerStatus(&sps)) return out;
    if (sps.BatteryFlag == 128 || sps.BatteryLifePercent == 255) return out;
    out.present = true;
    out.charging = (sps.ACLineStatus == 1) || ((sps.BatteryFlag & 8) != 0);
    out.percent = std::clamp(static_cast<double>(sps.BatteryLifePercent), 0.0, 100.0);
    return out;
}

struct DiskSampler {
    ULONGLONG lastTick = 0;
    double lastPercent = -1.0;
    void Reset() { lastTick = 0; lastPercent = -1.0; }

    double Sample() {
        ULONGLONG now = GetTickCount64();
        if (lastTick != 0 && (now - lastTick) < 15000 && lastPercent >= 0.0) {
            return lastPercent;
        }
        lastTick = now;
        ULARGE_INTEGER freeAvail{}, total{}, freeTotal{};
        if (!GetDiskFreeSpaceExW(L"C:\\", &freeAvail, &total, &freeTotal) || total.QuadPart == 0) {
            return lastPercent;
        }
        double used = static_cast<double>(total.QuadPart - freeTotal.QuadPart);
        lastPercent = std::clamp((used / static_cast<double>(total.QuadPart)) * 100.0, 0.0, 100.0);
        return lastPercent;
    }
};

struct NetSampler {
    bool initialized = false;
    ULONGLONG prevTick = 0;
    ULONGLONG prevRx = 0;
    ULONGLONG prevTx = 0;
    double rxBps = 0.0;
    double txBps = 0.0;
    bool valid = false;

    void Reset() {
        initialized = false;
        valid = false;
        rxBps = txBps = 0.0;
    }

    void Sample() {
        PMIB_IF_TABLE2 table = nullptr;
        if (GetIfTable2(&table) != NO_ERROR || !table) return;

        ULONGLONG rx = 0, tx = 0;
        for (ULONG i = 0; i < table->NumEntries; i++) {
            auto const& row = table->Table[i];
            if (row.OperStatus != IfOperStatusUp) continue;
            if (row.Type != IF_TYPE_ETHERNET_CSMACD && row.Type != IF_TYPE_IEEE80211) continue;
            if (row.InterfaceAndOperStatusFlags.FilterInterface) continue;
            rx += row.InOctets;
            tx += row.OutOctets;
        }
        FreeMibTable(table);

        ULONGLONG now = GetTickCount64();
        if (!initialized) {
            prevRx = rx; prevTx = tx; prevTick = now;
            initialized = true;
            valid = true;
            return;
        }
        double dt = static_cast<double>(now - prevTick) / 1000.0;
        if (dt >= 0.25) {
            ULONGLONG dRx = (rx >= prevRx) ? (rx - prevRx) : 0;
            ULONGLONG dTx = (tx >= prevTx) ? (tx - prevTx) : 0;
            rxBps = static_cast<double>(dRx) / dt;
            txBps = static_cast<double>(dTx) / dt;
            prevRx = rx; prevTx = tx; prevTick = now;
            valid = true;
        }
    }
};

static std::wstring FormatSpeed(double bps) {
    wchar_t buf[32]{};
    if (bps >= 1048576.0) swprintf_s(buf, L"%.1f MB/s", bps / 1048576.0);
    else if (bps >= 1024.0) swprintf_s(buf, L"%.0f KB/s", bps / 1024.0);
    else swprintf_s(buf, L"%.0f B/s", std::max(0.0, bps));
    return buf;
}

static std::wstring FormatNetLine(NetSampler const& net) {
    if (!net.valid) return L"\u2193 --   \u2191 --";
    return L"\u2193 " + FormatSpeed(net.rxBps) + L"   \u2191 " + FormatSpeed(net.txBps);
}

struct StatsSnapshot {
    double cpu = -1.0;
    double ram = -1.0;
    double gpu = -1.0;
    BatterySample bat{};
    double disk = -1.0;
    std::wstring netLine;
};

struct ActiveGaugeSpec {
    GaugeKind kind;
    const wchar_t* label;
    double value;
    bool alert;
    bool charging;
};

static std::vector<ActiveGaugeSpec> BuildActiveGauges(ModSettings const& cfg, StatsSnapshot const& st) {
    std::vector<ActiveGaugeSpec> out;
    if (cfg.enableCPU) {
        out.push_back({GaugeKind::Cpu, L"CPU", st.cpu, (st.cpu >= 0.0 && st.cpu > cfg.alertThreshold), false});
    }
    if (cfg.enableRAM) {
        out.push_back({GaugeKind::Ram, L"RAM", st.ram, (st.ram >= 0.0 && st.ram > cfg.alertThreshold), false});
    }
    if (cfg.enableGPU) {
        out.push_back({GaugeKind::Gpu, L"GPU", st.gpu, (st.gpu >= 0.0 && st.gpu > cfg.alertThreshold), false});
    }
    if (cfg.enableBattery && st.bat.present) {
        bool lowAlert = (!st.bat.charging && st.bat.percent >= 0.0 && st.bat.percent <= cfg.lowBatteryThreshold);
        out.push_back({GaugeKind::Battery, L"BAT", st.bat.percent, lowAlert, st.bat.charging});
    }
    if (cfg.enableDisk) {
        out.push_back({GaugeKind::Disk, L"DISK", st.disk, (st.disk >= 0.0 && st.disk > cfg.alertThreshold), false});
    }
    return out;
}

static std::wstring FormatGreeting(SYSTEMTIME const& st, ModSettings const& cfg) {
    if (!cfg.enableGreeting) return {};
    if (cfg.greetingMode == L"custom") return cfg.greetingCustom;
    const wchar_t* base = L"Good Night";
    if (st.wHour >= 5 && st.wHour < 12) base = L"Good Morning";
    else if (st.wHour >= 12 && st.wHour < 17) base = L"Good Afternoon";
    else if (st.wHour >= 17 && st.wHour < 22) base = L"Good Evening";
    std::wstring out(base);
    if (!cfg.greetingName.empty()) {
        out += L", ";
        out += cfg.greetingName;
    }
    return out;
}

static wut::FontWeight ResolveXamlWeight(std::wstring const& key, bool spaced) {
    if (key == L"thin") return wut::FontWeights::Thin();
    if (key == L"light") return wut::FontWeights::Light();
    if (key == L"normal") return wut::FontWeights::Normal();
    if (key == L"semibold") return wut::FontWeights::SemiBold();
    if (key == L"bold") return wut::FontWeights::Bold();
    return spaced ? wut::FontWeights::Normal() : wut::FontWeights::Light();
}

static DWRITE_FONT_WEIGHT ResolveDWriteWeight(std::wstring const& key, bool spaced) {
    if (key == L"thin") return DWRITE_FONT_WEIGHT_THIN;
    if (key == L"light") return DWRITE_FONT_WEIGHT_LIGHT;
    if (key == L"normal") return DWRITE_FONT_WEIGHT_NORMAL;
    if (key == L"semibold") return DWRITE_FONT_WEIGHT_SEMI_BOLD;
    if (key == L"bold") return DWRITE_FONT_WEIGHT_BOLD;
    return spaced ? DWRITE_FONT_WEIGHT_NORMAL : DWRITE_FONT_WEIGHT_LIGHT;
}

// ---------------------------------------------------------------------------
// Power / Display Notifications
// ---------------------------------------------------------------------------

static ULONG CALLBACK DisplaySettingCallback(PVOID, ULONG type, PVOID setting) {
    if (type == PBT_POWERSETTINGCHANGE && setting) {
        auto* ps = reinterpret_cast<POWERBROADCAST_SETTING*>(setting);
        if (ps->DataLength >= sizeof(DWORD)) {
            DWORD state = *reinterpret_cast<DWORD*>(ps->Data);
            if (state == 0) g_isDisplayOn = false;
            else if (!g_isDisplayOn.exchange(true)) g_resumeTimeMs = GetTickCount64();
        }
    }
    return 0;
}

static ULONG CALLBACK SuspendResumeCallback(PVOID, ULONG type, PVOID) {
    if (type == PBT_APMSUSPEND) g_isSystemAwake = false;
    else if (type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) {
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
    GaugeKind kind = GaugeKind::Cpu;
    wuxs::Ellipse halo{nullptr};
    wuxs::Path arcPath{nullptr};
    wuxm::SolidColorBrush iconBrush{nullptr};
    wuxs::Polygon bolt{nullptr};
    wuxc::TextBlock valueText{nullptr};
    bool wasAlert = false;
    bool wasCharging = false;
    bool initialized = false;
    int lastPct = -1;
};

std::atomic<HWND> g_coreWindow{nullptr};
std::atomic<bool> g_settingsDirty{false};
UINT g_runOnUiThreadMsg = 0;

[[clang::no_destroy]] wuxc::Grid g_lockRootGrid{nullptr};
[[clang::no_destroy]] wuxc::Grid g_overlayRoot{nullptr};
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenClock;
[[clang::no_destroy]] std::optional<std::vector<TrackedElement>> g_hiddenWidgets;

[[clang::no_destroy]] wuxc::TextBlock g_greetingText{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_timeText{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_ampmText{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_dayText{nullptr};
[[clang::no_destroy]] wuxd::Run g_prefixRun{nullptr};
[[clang::no_destroy]] wuxd::Run g_highlightRun{nullptr};
[[clang::no_destroy]] wuxd::Run g_suffixRun{nullptr};
[[clang::no_destroy]] wuxc::TextBlock g_netText{nullptr};
[[clang::no_destroy]] std::optional<std::vector<CircleGaugeUi>> g_gauges;
[[clang::no_destroy]] wux::DispatcherTimer g_timer{nullptr};
winrt::event_token g_timerToken{};
std::wstring g_lastGreetingKey;

ModSettings g_uiCfg;
CpuSampler g_cpuSampler;
GpuSampler g_gpuSampler;
DiskSampler g_diskSampler;
NetSampler g_netSampler;
bool g_lastBatPresent = false;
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
    wuf::Point startPt{static_cast<float>(cx + r * std::cos(startRad)),
                       static_cast<float>(cy + r * std::sin(startRad))};
    fig.StartPoint(startPt);

    if (clamped >= 99.6) {
        double midRad = startRad + kPi;
        wuxm::ArcSegment a1;
        a1.Point({static_cast<float>(cx + r * std::cos(midRad)), static_cast<float>(cy + r * std::sin(midRad))});
        a1.Size({static_cast<float>(r), static_cast<float>(r)});
        a1.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(a1);

        wuxm::ArcSegment a2;
        a2.Point({startPt.X - 0.01f, startPt.Y});
        a2.Size({static_cast<float>(r), static_cast<float>(r)});
        a2.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(a2);
    } else {
        double endRad = startRad + (clamped / 100.0) * 2.0 * kPi;
        wuxm::ArcSegment a;
        a.Point({static_cast<float>(cx + r * std::cos(endRad)), static_cast<float>(cy + r * std::sin(endRad))});
        a.Size({static_cast<float>(r), static_cast<float>(r)});
        a.IsLargeArc(clamped > 50.0);
        a.SweepDirection(wuxm::SweepDirection::Clockwise);
        fig.Segments().Append(a);
    }
    geo.Figures().Append(fig);
    return geo;
}

static wux::UIElement BuildVectorIcon(GaugeKind kind, double size, wuxm::SolidColorBrush const& brush,
                                      wuxs::Polygon* outBolt = nullptr) {
    wuxc::Canvas canvas;
    canvas.Width(24.0);
    canvas.Height(24.0);

    auto addRect = [&](double x, double y, double w, double h, double r, bool fill, double sw) {
        wuxs::Rectangle rect;
        rect.Width(w); rect.Height(h); rect.RadiusX(r); rect.RadiusY(r);
        if (fill) rect.Fill(brush);
        else { rect.Stroke(brush); rect.StrokeThickness(sw); }
        wuxc::Canvas::SetLeft(rect, x); wuxc::Canvas::SetTop(rect, y);
        canvas.Children().Append(rect);
    };
    auto addLine = [&](double x1, double y1, double x2, double y2, double sw) {
        wuxs::Line ln;
        ln.X1(x1); ln.Y1(y1); ln.X2(x2); ln.Y2(y2);
        ln.Stroke(brush); ln.StrokeThickness(sw);
        ln.StrokeStartLineCap(wuxm::PenLineCap::Round);
        ln.StrokeEndLineCap(wuxm::PenLineCap::Round);
        canvas.Children().Append(ln);
    };

    if (kind == GaugeKind::Cpu) {
        addRect(5.0, 5.0, 14.0, 14.0, 2.0, false, 1.8);
        addRect(9.0, 9.0, 6.0, 6.0, 1.0, true, 0.0);
        for (double p : {9.0, 12.0, 15.0}) {
            addLine(p, 2.0, p, 4.8, 1.8);
            addLine(p, 19.2, p, 22.0, 1.8);
            addLine(2.0, p, 4.8, p, 1.8);
            addLine(19.2, p, 22.0, p, 1.8);
        }
    } else if (kind == GaugeKind::Ram) {
        addRect(2.2, 6.0, 19.6, 10.2, 1.8, false, 1.8);
        for (double x : {5.2, 10.4, 15.6}) addRect(x, 8.6, 3.2, 5.0, 0.7, true, 0.0);
        for (double x : {5.5, 8.75, 12.0, 15.25, 18.5}) addLine(x, 16.4, x, 19.0, 1.7);
    } else if (kind == GaugeKind::Gpu) {
        addRect(2.5, 6.5, 19.0, 11.0, 2.0, false, 1.8);
        addLine(2.5, 10.5, 2.5, 19.5, 1.8);
        wuxs::Ellipse fan1;
        fan1.Width(5.8); fan1.Height(5.8);
        fan1.Stroke(brush); fan1.StrokeThickness(1.6);
        wuxc::Canvas::SetLeft(fan1, 5.2); wuxc::Canvas::SetTop(fan1, 9.1);
        canvas.Children().Append(fan1);
        wuxs::Ellipse fan2;
        fan2.Width(5.8); fan2.Height(5.8);
        fan2.Stroke(brush); fan2.StrokeThickness(1.6);
        wuxc::Canvas::SetLeft(fan2, 13.0); wuxc::Canvas::SetTop(fan2, 9.1);
        canvas.Children().Append(fan2);
        addRect(6.5, 17.8, 4.0, 1.6, 0.4, true, 0.0);
        addRect(12.2, 17.8, 6.0, 1.6, 0.4, true, 0.0);
    } else if (kind == GaugeKind::Battery) {
        addRect(6.5, 4.5, 11.0, 17.0, 2.0, false, 1.8);
        addRect(9.5, 2.0, 5.0, 2.3, 0.8, true, 0.0);
        wuxs::Polygon bolt;
        wuxm::PointCollection pts;
        pts.Append({13.2f, 7.6f}); pts.Append({9.2f, 13.2f}); pts.Append({11.9f, 13.2f});
        pts.Append({10.8f, 18.2f}); pts.Append({14.8f, 12.2f}); pts.Append({12.1f, 12.2f});
        bolt.Points(pts);
        bolt.Fill(brush);
        bolt.Visibility(wux::Visibility::Collapsed);
        canvas.Children().Append(bolt);
        if (outBolt) *outBolt = bolt;
    } else {
        // Disk / SSD
        addRect(4.0, 3.5, 16.0, 17.0, 2.4, false, 1.8);
        addLine(7.5, 16.5, 16.5, 16.5, 1.8);
        wuxs::Ellipse led;
        led.Width(2.6); led.Height(2.6); led.Fill(brush);
        wuxc::Canvas::SetLeft(led, 15.0); wuxc::Canvas::SetTop(led, 6.8);
        canvas.Children().Append(led);
        addRect(7.5, 7.2, 5.5, 1.8, 0.6, true, 0.0);
    }

    wuxc::Viewbox vb;
    vb.Width(size); vb.Height(size); vb.Child(canvas);
    return vb;
}

static wux::UIElement WrapCardIfNeeded(wux::UIElement const& child, ModSettings const& cfg, AnchorH hAlign) {
    if (!cfg.cardBackdrop) return child;
    const double s = cfg.scale;
    wuxc::Border card;
    uint8_t bgA = static_cast<uint8_t>(std::clamp(std::lround(cfg.cardOpacity * 255.0), 0L, 255L));
    bool usedAcrylic = false;
    if (cfg.cardBlur) {
        try {
            wuxm::AcrylicBrush acrylic;
            acrylic.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
            acrylic.TintColor(cfg.cardBgColor.ToWinRT(255));
            acrylic.TintOpacity(std::clamp(cfg.cardOpacity, 0.1, 0.95));
            acrylic.FallbackColor(cfg.cardBgColor.ToWinRT(bgA));
            card.Background(acrylic);
            usedAcrylic = true;
        } catch (...) {}
    }
    if (!usedAcrylic) {
        card.Background(wuxm::SolidColorBrush(cfg.cardBgColor.ToWinRT(bgA)));
    }
    card.BorderBrush(wuxm::SolidColorBrush(cfg.accentColor.ToWinRT(85)));
    card.BorderThickness(wux::Thickness{1.0, 1.0, 1.0, 1.0});
    card.CornerRadius(wux::CornerRadius{18.0 * s, 18.0 * s, 18.0 * s, 18.0 * s});
    card.Padding(wux::Thickness{24.0 * s, 20.0 * s, 24.0 * s, 20.0 * s});
    card.HorizontalAlignment(ToXamlH(hAlign));
    card.Child(child);
    return card;
}

static wuxc::StackPanel BuildCircleGauge(ActiveGaugeSpec const& spec, ModSettings const& cfg, CircleGaugeUi& ui) {
    const double s = cfg.scale;
    const double box = 92.0 * s;
    const double strokeW = std::max(2.0, cfg.ringThickness * s);
    const double r = 36.0 * s;

    ui.kind = spec.kind;
    ui.iconBrush = wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(240));

    wuxc::StackPanel col;
    col.Orientation(wuxc::Orientation::Vertical);
    col.HorizontalAlignment(wux::HorizontalAlignment::Center);

    wuxc::Grid circle;
    circle.Width(box); circle.Height(box);

    ui.halo = wuxs::Ellipse();
    ui.halo.Width(box - 2.0 * s); ui.halo.Height(box - 2.0 * s);
    ui.halo.HorizontalAlignment(wux::HorizontalAlignment::Center);
    ui.halo.VerticalAlignment(wux::VerticalAlignment::Center);
    ui.halo.Fill(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(16)));
    ui.halo.Stroke(wuxm::SolidColorBrush(cfg.alertColor.ToWinRT(0)));
    ui.halo.StrokeThickness(2.2 * s);
    circle.Children().Append(ui.halo);

    wuxs::Ellipse track;
    track.Width(r * 2.0); track.Height(r * 2.0);
    track.HorizontalAlignment(wux::HorizontalAlignment::Center);
    track.VerticalAlignment(wux::VerticalAlignment::Center);
    track.Stroke(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(52)));
    track.StrokeThickness(strokeW);
    circle.Children().Append(track);

    ui.arcPath = wuxs::Path();
    ui.arcPath.Width(box); ui.arcPath.Height(box);
    ui.arcPath.Stroke(wuxm::SolidColorBrush(cfg.accentColor.ToWinRT(245)));
    ui.arcPath.StrokeThickness(strokeW);
    ui.arcPath.StrokeStartLineCap(wuxm::PenLineCap::Round);
    ui.arcPath.StrokeEndLineCap(wuxm::PenLineCap::Round);
    ui.arcPath.Data(BuildArcGeometry(box / 2.0, box / 2.0, r, 0.0));
    circle.Children().Append(ui.arcPath);

    if (cfg.percentInside) {
        wuxc::StackPanel inside;
        inside.Orientation(wuxc::Orientation::Vertical);
        inside.HorizontalAlignment(wux::HorizontalAlignment::Center);
        inside.VerticalAlignment(wux::VerticalAlignment::Center);
        auto icon = BuildVectorIcon(spec.kind, 20.0 * s, ui.iconBrush, &ui.bolt);
        if (auto fe = icon.try_as<wux::FrameworkElement>()) fe.HorizontalAlignment(wux::HorizontalAlignment::Center);
        inside.Children().Append(icon);

        ui.valueText = wuxc::TextBlock();
        ui.valueText.FontFamily(wuxm::FontFamily(cfg.fontFamily));
        ui.valueText.FontWeight(wut::FontWeights::SemiBold());
        ui.valueText.FontSize(13.0 * s);
        ui.valueText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(255)));
        ui.valueText.HorizontalAlignment(wux::HorizontalAlignment::Center);
        ui.valueText.Margin(wux::Thickness{0.0, 2.0 * s, 0.0, 0.0});
        ui.valueText.Text(L"--");
        inside.Children().Append(ui.valueText);
        circle.Children().Append(inside);
    } else {
        auto icon = BuildVectorIcon(spec.kind, 27.0 * s, ui.iconBrush, &ui.bolt);
        if (auto fe = icon.try_as<wux::FrameworkElement>()) {
            fe.HorizontalAlignment(wux::HorizontalAlignment::Center);
            fe.VerticalAlignment(wux::VerticalAlignment::Center);
        }
        circle.Children().Append(icon);
    }
    col.Children().Append(circle);

    wuxc::TextBlock lbl;
    lbl.FontFamily(wuxm::FontFamily(cfg.fontFamily));
    lbl.FontWeight(wut::FontWeights::Medium());
    lbl.FontSize(11.0 * s);
    lbl.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(200)));
    lbl.HorizontalAlignment(wux::HorizontalAlignment::Center);
    lbl.Margin(wux::Thickness{0.0, 5.0 * s, 0.0, 0.0});
    lbl.Text(spec.label);
    col.Children().Append(lbl);

    if (!cfg.percentInside) {
        ui.valueText = wuxc::TextBlock();
        ui.valueText.FontFamily(wuxm::FontFamily(cfg.fontFamily));
        ui.valueText.FontWeight(wut::FontWeights::SemiBold());
        ui.valueText.FontSize(15.0 * s);
        ui.valueText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(255)));
        ui.valueText.HorizontalAlignment(wux::HorizontalAlignment::Center);
        ui.valueText.Text(L"--");
        col.Children().Append(ui.valueText);
    }

    ui.initialized = false;
    return col;
}

static void UpdateCircleGauge(CircleGaugeUi& ui, ActiveGaugeSpec const& spec, ModSettings const& cfg) {
    if (!ui.arcPath || !ui.valueText) return;
    const double s = cfg.scale;
    const double box = 92.0 * s;
    const double r = 36.0 * s;
    int pctInt = (spec.value >= 0.0) ? static_cast<int>(std::lround(spec.value)) : -1;

    if (!ui.initialized || pctInt != ui.lastPct) {
        ui.lastPct = pctInt;
        if (pctInt >= 0) {
            wchar_t buf[16]{};
            swprintf_s(buf, L"%d%%", pctInt);
            ui.valueText.Text(buf);
            ui.arcPath.Data(BuildArcGeometry(box / 2.0, box / 2.0, r, spec.value));
        } else {
            ui.valueText.Text(L"--");
            ui.arcPath.Data(BuildArcGeometry(box / 2.0, box / 2.0, r, 0.0));
        }
    }

    if (ui.bolt && (!ui.initialized || spec.charging != ui.wasCharging)) {
        ui.wasCharging = spec.charging;
        ui.bolt.Visibility(spec.charging ? wux::Visibility::Visible : wux::Visibility::Collapsed);
    }

    if (!ui.initialized || spec.alert != ui.wasAlert) {
        ui.wasAlert = spec.alert;
        ui.initialized = true;
        if (spec.alert) {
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

static wux::UIElement BuildClockGlyphIcon(double size, wuxm::SolidColorBrush const& brush) {
    wuxc::Canvas canvas;
    canvas.Width(24.0);
    canvas.Height(24.0);

    // Match DesktopBackend::DrawD2DClockGlyph geometry (r = 0.42 * 24 = 10.08, sw = 0.095 * 24 = 2.28)
    constexpr double r = 10.08;
    constexpr double sw = 2.28;
    wuxs::Ellipse ring;
    ring.Width(r * 2.0);
    ring.Height(r * 2.0);
    ring.Stroke(brush);
    ring.StrokeThickness(sw);
    wuxc::Canvas::SetLeft(ring, 12.0 - r);
    wuxc::Canvas::SetTop(ring, 12.0 - r);
    canvas.Children().Append(ring);

    auto addHand = [&](double x2, double y2) {
        wuxs::Line ln;
        ln.X1(12.0); ln.Y1(12.0); ln.X2(x2); ln.Y2(y2);
        ln.Stroke(brush);
        ln.StrokeThickness(sw);
        ln.StrokeStartLineCap(wuxm::PenLineCap::Round);
        ln.StrokeEndLineCap(wuxm::PenLineCap::Round);
        canvas.Children().Append(ln);
    };
    addHand(12.0, 12.0 - r * 0.56);
    addHand(12.0 + r * 0.42, 12.0 + r * 0.14);

    wuxc::Viewbox vb;
    vb.Width(size);
    vb.Height(size);
    vb.VerticalAlignment(wux::VerticalAlignment::Center);
    vb.Child(canvas);
    return vb;
}

static wux::UIElement BuildClockGroup(ModSettings const& cfg) {
    const double s = cfg.scale;
    const bool spaced = cfg.IsSpacedPreset();
    const AnchorH textH = cfg.EffectiveClockAlign(cfg.lockClockPos.h);
    const bool iconLeft = cfg.IsPillIconLeft();

    wuxm::FontFamily mainFont(cfg.fontFamily);
    wuxm::FontFamily weekdayFont(cfg.EffectiveWeekdayFont());
    wuxm::SolidColorBrush primaryBrush(cfg.primaryColor.ToWinRT());
    wuxm::SolidColorBrush dateBrush(cfg.primaryColor.ToWinRT(spaced ? 225 : 255));
    wuxm::SolidColorBrush accentBrush(cfg.accentColor.ToWinRT());
    wuxm::SolidColorBrush pillTextBrush(cfg.pillTextColor.ToWinRT());

    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Vertical);
    panel.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));

    if (cfg.enableGreeting) {
        g_greetingText = wuxc::TextBlock();
        g_greetingText.FontFamily(mainFont);
        g_greetingText.FontWeight(wut::FontWeights::Medium());
        g_greetingText.FontSize(13.5 * s);
        g_greetingText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(205)));
        g_greetingText.HorizontalAlignment(ToXamlH(textH));
        g_greetingText.TextAlignment(ToTextAlign(textH));
        g_greetingText.Margin(wux::Thickness{0.0, 0.0, 0.0, 8.0 * s});
        g_greetingText.Visibility(wux::Visibility::Collapsed);
        panel.Children().Append(g_greetingText);
    }

    if (cfg.enableTime) {
        wuxc::Border pill;
        pill.Background(primaryBrush);
        pill.CornerRadius(wux::CornerRadius{24.0 * s, 24.0 * s, 24.0 * s, 24.0 * s});
        pill.Padding(wux::Thickness{18.0 * s, 11.0 * s, 18.0 * s, 11.0 * s});
        pill.HorizontalAlignment(ToXamlH(textH));

        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.VerticalAlignment(wux::VerticalAlignment::Center);

        auto iconEl = BuildClockGlyphIcon(18.0 * s, pillTextBrush);
        if (auto fe = iconEl.try_as<wux::FrameworkElement>()) {
            fe.VerticalAlignment(wux::VerticalAlignment::Center);
            fe.Margin(iconLeft ? wux::Thickness{0.0, 0.0, 10.0 * s, 0.0}
                               : wux::Thickness{12.0 * s, 0.0, 0.0, 0.0});
        }

        g_timeText = wuxc::TextBlock();
        g_timeText.FontFamily(mainFont);
        g_timeText.FontWeight(wut::FontWeights::SemiBold());
        g_timeText.FontSize((spaced ? 20.0 : 22.0) * s);
        g_timeText.Foreground(pillTextBrush);
        g_timeText.VerticalAlignment(wux::VerticalAlignment::Center);
        g_timeText.TextLineBounds(wux::TextLineBounds::Tight);

        g_ampmText = wuxc::TextBlock();
        g_ampmText.FontFamily(mainFont);
        g_ampmText.FontWeight(wut::FontWeights::SemiBold());
        g_ampmText.FontSize((spaced ? 20.0 : 13.0) * s);
        g_ampmText.Foreground(pillTextBrush);
        g_ampmText.VerticalAlignment(spaced ? wux::VerticalAlignment::Center : wux::VerticalAlignment::Bottom);
        g_ampmText.TextLineBounds(wux::TextLineBounds::Tight);
        g_ampmText.Margin(wux::Thickness{5.0 * s, 0.0, 0.0, 0.0});
        g_ampmText.Visibility(cfg.use24Hour ? wux::Visibility::Collapsed : wux::Visibility::Visible);

        if (iconLeft) row.Children().Append(iconEl);
        row.Children().Append(g_timeText);
        row.Children().Append(g_ampmText);
        if (!iconLeft) row.Children().Append(iconEl);

        pill.Child(row);
        panel.Children().Append(pill);
    }

    if (cfg.enableDate) {
        g_dayText = wuxc::TextBlock();
        g_dayText.FontFamily(weekdayFont);
        g_dayText.FontWeight(ResolveXamlWeight(cfg.weekdayWeight, spaced));
        g_dayText.FontSize((spaced ? 40.0 : 54.0) * s);
        g_dayText.Foreground(primaryBrush);
        g_dayText.HorizontalAlignment(ToXamlH(textH));
        g_dayText.TextAlignment(ToTextAlign(textH));
        g_dayText.Margin(wux::Thickness{0.0, cfg.enableTime ? (spaced ? 10.0 * s : 2.0 * s) : 0.0, 0.0, 0.0});
        g_dayText.Visibility(wux::Visibility::Collapsed);
        double sp = (cfg.weekdaySpacing >= 0.0) ? (cfg.weekdaySpacing * 29.0) : (spaced ? 280.0 : 0.0);
        if (sp > 0.0) g_dayText.CharacterSpacing(static_cast<int32_t>(std::lround(sp)));
        panel.Children().Append(g_dayText);

        wuxc::TextBlock dateLine;
        dateLine.FontFamily(mainFont);
        dateLine.FontWeight(spaced ? wut::FontWeights::Normal() : wut::FontWeights::Medium());
        dateLine.FontSize((spaced ? 16.0 : 24.0) * s);
        dateLine.HorizontalAlignment(ToXamlH(textH));
        dateLine.TextAlignment(ToTextAlign(textH));
        dateLine.Margin(wux::Thickness{0.0, spaced ? 4.0 * s : -2.0 * s, 0.0, 0.0});

        g_prefixRun = wuxd::Run(); g_prefixRun.Foreground(dateBrush);
        g_highlightRun = wuxd::Run(); g_highlightRun.Foreground(accentBrush);
        g_suffixRun = wuxd::Run(); g_suffixRun.Foreground(dateBrush);
        dateLine.Inlines().Append(g_prefixRun);
        dateLine.Inlines().Append(g_highlightRun);
        dateLine.Inlines().Append(g_suffixRun);
        panel.Children().Append(dateLine);
    }

    return WrapCardIfNeeded(panel, cfg, cfg.lockClockPos.h);
}

static wux::UIElement BuildStatsGroup(ModSettings const& cfg, std::vector<ActiveGaugeSpec> const& specs) {
    const double s = cfg.scale;
    auto& gauges = g_gauges.emplace();
    gauges.reserve(specs.size());

    wuxc::StackPanel container;
    container.Orientation(wuxc::Orientation::Vertical);
    container.HorizontalAlignment(ToXamlH(cfg.lockStatsPos.h));

    if (!specs.empty()) {
        int cols = cfg.EffectiveGridCols(static_cast<int>(specs.size()));
        int rows = (static_cast<int>(specs.size()) + cols - 1) / cols;

        wuxc::Grid grid;
        grid.HorizontalAlignment(wux::HorizontalAlignment::Center);
        grid.ColumnSpacing(24.0 * s);
        grid.RowSpacing(16.0 * s);
        for (int c = 0; c < cols; c++) grid.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        for (int r = 0; r < rows; r++) grid.RowDefinitions().Append(wuxc::RowDefinition());

        for (size_t i = 0; i < specs.size(); i++) {
            CircleGaugeUi ui;
            auto el = BuildCircleGauge(specs[i], cfg, ui);
            wuxc::Grid::SetColumn(el, static_cast<int>(i) % cols);
            wuxc::Grid::SetRow(el, static_cast<int>(i) / cols);
            grid.Children().Append(el);
            gauges.push_back(std::move(ui));
        }
        container.Children().Append(grid);
    }

    if (cfg.enableNetwork) {
        g_netText = wuxc::TextBlock();
        g_netText.FontFamily(wuxm::FontFamily(cfg.fontFamily));
        g_netText.FontWeight(wut::FontWeights::Medium());
        g_netText.FontSize(11.5 * s);
        g_netText.Foreground(wuxm::SolidColorBrush(cfg.primaryColor.ToWinRT(185)));
        g_netText.HorizontalAlignment(wux::HorizontalAlignment::Center);
        g_netText.Margin(wux::Thickness{0.0, specs.empty() ? 0.0 : (14.0 * s), 0.0, 0.0});
        g_netText.Text(L"\u2193 --   \u2191 --");
        container.Children().Append(g_netText);
    }

    return WrapCardIfNeeded(container, cfg, cfg.lockStatsPos.h);
}

static StatsSnapshot CollectStats(ModSettings const& cfg) {
    StatsSnapshot st;
    if (cfg.enableCPU) st.cpu = g_cpuSampler.Sample();
    if (cfg.enableRAM) st.ram = SampleRamPercent();
    if (cfg.enableGPU) st.gpu = g_gpuSampler.Sample();
    if (cfg.enableBattery) st.bat = SampleBattery();
    if (cfg.enableDisk) st.disk = g_diskSampler.Sample();
    if (cfg.enableNetwork) {
        g_netSampler.Sample();
        st.netLine = FormatNetLine(g_netSampler);
    }
    return st;
}

static wuxc::Grid BuildOverlay(ModSettings const& cfg, StatsSnapshot const& st) {
    wuxc::Grid root;
    root.Name(L"WindhawkDesktopLockClockGauges");
    root.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    root.VerticalAlignment(wux::VerticalAlignment::Stretch);
    root.IsHitTestVisible(false);
    root.Margin(wux::Thickness{cfg.marginX, cfg.marginY, cfg.marginX, cfg.marginY});

    auto specs = BuildActiveGauges(cfg, st);
    bool hasClock = cfg.enableTime || cfg.enableDate || cfg.enableGreeting;
    bool hasStats = !specs.empty() || cfg.enableNetwork;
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
        combined.Spacing(24.0 * cfg.scale);
        combined.HorizontalAlignment(ToXamlH(cfg.lockClockPos.h));
        combined.Children().Append(BuildClockGroup(cfg));
        combined.Children().Append(BuildStatsGroup(cfg, specs));
        root.Children().Append(wrapAnchored(combined, cfg.lockClockPos));
    } else {
        if (hasClock) root.Children().Append(wrapAnchored(BuildClockGroup(cfg), cfg.lockClockPos));
        if (hasStats) root.Children().Append(wrapAnchored(BuildStatsGroup(cfg, specs), cfg.lockStatsPos));
    }
    return root;
}

static void ResetUiRefs() {
    g_greetingText = nullptr;
    g_timeText = nullptr; g_ampmText = nullptr; g_dayText = nullptr;
    g_prefixRun = nullptr; g_highlightRun = nullptr; g_suffixRun = nullptr;
    g_netText = nullptr;
    g_gauges.reset();
    g_lastTimeKey.clear(); g_lastDateKey.clear();
    g_lastGreetingKey.clear();
    g_cpuSampler.Reset(); g_gpuSampler.Close(); g_diskSampler.Reset(); g_netSampler.Reset();
}

static void UpdateContent() {
    if (!g_overlayRoot) return;
    SYSTEMTIME st{};
    GetLocalTime(&st);

    if (g_uiCfg.enableGreeting && g_greetingText) {
        std::wstring gr = FormatGreeting(st, g_uiCfg);
        if (gr != g_lastGreetingKey) {
            g_lastGreetingKey = gr;
            g_greetingText.Text(gr);
            g_greetingText.Visibility(gr.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        }
    }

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

    StatsSnapshot snap = CollectStats(g_uiCfg);
    if (g_uiCfg.enableBattery && snap.bat.present != g_lastBatPresent) {
        g_lastBatPresent = snap.bat.present;
        g_settingsDirty = true;
        return;
    }

    auto specs = BuildActiveGauges(g_uiCfg, snap);
    if (g_gauges) {
        auto& gauges = *g_gauges;
        for (size_t i = 0; i < specs.size() && i < gauges.size(); i++) {
            UpdateCircleGauge(gauges[i], specs[i], g_uiCfg);
        }
    }
    if (g_uiCfg.enableNetwork && g_netText) {
        g_netText.Text(snap.netLine);
    }
}

static void RestoreTracked(std::optional<std::vector<TrackedElement>>& opt) {
    if (!opt) return;
    auto prop = wux::UIElement::VisibilityProperty();
    for (auto& t : *opt) {
        if (!t.element) continue;
        try {
            if (t.hadLocalValue) t.element.SetValue(prop, t.originalValue);
            else t.element.ClearValue(prop);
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
        tracked.erase(std::remove_if(tracked.begin(), tracked.end(), [&found](TrackedElement const& t) {
            if (!t.element) return true;
            return std::none_of(found.begin(), found.end(), [&t](wux::FrameworkElement const& el) { return el == t.element; });
        }), tracked.end());
    }
    if (!hide) { RestoreTracked(opt); return; }
    if (!opt) opt.emplace();
    auto& tracked = *opt;
    auto prop = wux::UIElement::VisibilityProperty();
    for (auto const& el : found) {
        if (!el) continue;
        if (std::any_of(tracked.begin(), tracked.end(), [&el](TrackedElement const& t) { return t.element == el; })) continue;
        TrackedElement entry;
        entry.element = el;
        try {
            auto localVal = el.ReadLocalValue(prop);
            entry.hadLocalValue = !(localVal == wux::DependencyProperty::UnsetValue());
            if (entry.hadLocalValue) entry.originalValue = localVal;
        } catch (...) { entry.hadLocalValue = false; }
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
            if (g_lockRootGrid.Children().IndexOf(g_overlayRoot, idx)) g_lockRootGrid.Children().RemoveAt(idx);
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
                if (auto g = el.try_as<wuxc::Grid>()) { res.root = g; res.hasLockRoot = true; }
            }
        } else if (name == L"MainPageContainer") {
            if (!res.hasLockRoot && !res.root) {
                if (auto g = el.try_as<wuxc::Grid>()) res.root = g;
            }
        } else if (name == L"TimeAndDatePanel" || name == L"Time" || name == L"Date") {
            res.clockEls.push_back(el);
        } else if (name == L"AdaptiveCardDetailContainer" || name == L"DetailTextPanel" || name == L"LockWidgetCanvas") {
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
    try { win = wux::Window::Current(); if (!win || !win.Visible()) return; } catch (...) { return; }
    wux::UIElement content{nullptr};
    try { content = win.Content(); } catch (...) { return; }
    if (!content) return;

    ScanResult scan;
    ScanNode(content, scan, 0);
    if (!scan.root) return;

    if (g_lockRootGrid != scan.root) {
        RemoveOverlay(); ResetUiRefs(); g_lockRootGrid = scan.root;
    }

    bool anyMod = g_uiCfg.enableTime || g_uiCfg.enableDate || g_uiCfg.enableGreeting ||
                  g_uiCfg.enableCPU || g_uiCfg.enableRAM ||
                  g_uiCfg.enableGPU || g_uiCfg.enableBattery || g_uiCfg.enableDisk ||
                  g_uiCfg.enableNetwork;
    bool active = g_uiCfg.enableOnLockScreen && anyMod;
    SyncTracked(g_hiddenClock, scan.clockEls, g_uiCfg.enableOnLockScreen && (g_uiCfg.enableTime || g_uiCfg.enableDate));
    SyncTracked(g_hiddenWidgets, scan.widgetEls, g_uiCfg.enableOnLockScreen && g_uiCfg.hideDefaultLockWidgets);

    if (!active) { RemoveOverlay(); ResetUiRefs(); return; }

    if (!g_overlayRoot || !IsOverlayAttached()) {
        RemoveOverlay(); ResetUiRefs();
        try {
            StatsSnapshot snap = CollectStats(g_uiCfg);
            g_lastBatPresent = snap.bat.present;
            g_overlayRoot = BuildOverlay(g_uiCfg, snap);
            g_lockRootGrid.Children().Append(g_overlayRoot);
        } catch (...) { g_overlayRoot = nullptr; }
    }
    UpdateContent();
}

static void WINAPI RebuildOnUiThread(PVOID) {
    g_settingsDirty = false;
    g_uiCfg = GetSettingsSnapshot();
    if (g_timer) {
        int ms = g_uiCfg.showSeconds ? 500 : 1000;
        g_timer.Interval(std::chrono::milliseconds(ms));
    }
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
            if (p && p->proc) { try { p->proc(p->param); p->ran = true; } catch (...) {} }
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

    HWND wnd = g_coreWindow.load();
    if (!wnd || !IsWindow(wnd) || !IsWindowVisible(wnd)) return;
    try { auto w = wux::Window::Current(); if (!w || !w.Visible()) return; } catch (...) { return; }

    if (g_settingsDirty.exchange(false)) {
        try { RebuildOnUiThread(nullptr); } catch (...) { g_settingsDirty = true; }
        return;
    }
    if (!g_lockRootGrid || (g_uiCfg.enableOnLockScreen && !g_overlayRoot) || !IsOverlayAttached()) {
        AttachToTree();
    } else if (g_overlayRoot) {
        UpdateContent();
    }
}

static void WINAPI StartTimerOnUiThread(PVOID) {
    try {
        if (!g_timer) {
            g_timer = wux::DispatcherTimer();
            int ms = g_uiCfg.showSeconds ? 500 : 1000;
            g_timer.Interval(std::chrono::milliseconds(ms));
            g_timerToken = g_timer.Tick([](wuf::IInspectable const&, wuf::IInspectable const&) {
                try { OnUiTick(); } catch (...) {}
            });
            g_timer.Start();
        }
        AttachToTree();
    } catch (...) {}
}

static void WINAPI TeardownOnUiThread(PVOID) {
    if (g_timer) {
        try {
            g_timer.Stop();
            g_timer.Tick(g_timerToken);
        } catch (...) {}
        g_timer = nullptr;
    }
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
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hWnd;
        return FALSE;
    }
    return TRUE;
}

static DWORD WINAPI WorkerProc(LPVOID) {
    // One-shot bootstrap: find CoreWindow, install native DispatcherTimer on UI thread, then exit.
    while (WaitForSingleObject(g_stopEvent, 250) == WAIT_TIMEOUT) {
        if (!g_isSystemAwake.load() || !g_isDisplayOn.load()) continue;
        HWND wnd = nullptr;
        EnumWindows(FindCoreWindowProc, reinterpret_cast<LPARAM>(&wnd));
        if (!wnd || !IsWindowVisible(wnd)) continue;
        g_coreWindow = wnd;
        if (RunOnUiThread(wnd, StartTimerOnUiThread, nullptr)) {
            break;
        }
        g_coreWindow = nullptr;
    }
    return 0;
}

BOOL Init() {
    g_uiCfg = GetSettingsSnapshot();
    g_runOnUiThreadMsg = RegisterWindowMessageW(L"Windhawk_DesktopLockClockGauges_Lock_RunOnUi_v12");
    if (!g_runOnUiThreadMsg) return FALSE;
    g_workerThread = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
    return g_workerThread != nullptr;
}

void SettingsChanged() {
    HWND wnd = g_coreWindow.load();
    if (wnd && IsWindow(wnd) && RunOnUiThread(wnd, RebuildOnUiThread, nullptr)) {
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
    if (wnd && IsWindow(wnd)) {
        RunOnUiThread(wnd, TeardownOnUiThread, nullptr);
    }
    g_coreWindow = nullptr;
}

}  // namespace LockBackend

// ===========================================================================
// BACKEND 2: DESKTOP / HOME SCREEN (explorer.exe — Direct2D + DirectWrite)
// ===========================================================================

namespace DesktopBackend {

constexpr UINT_PTR kTimerId = 0xF1E9;
constexpr wchar_t kWndClass[] = L"Windhawk_DesktopLockClockGauges_DesktopOverlay_v12";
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

uint32_t g_cachedGen = 0;
float g_cachedDpiScale = 0.0f;
IDWriteTextFormat* g_fTime = nullptr;
IDWriteTextFormat* g_fAmpm = nullptr;
IDWriteTextFormat* g_fDay = nullptr;
IDWriteTextFormat* g_fDate = nullptr;
IDWriteTextFormat* g_fLbl = nullptr;
IDWriteTextFormat* g_fVal = nullptr;
IDWriteTextFormat* g_fValInside = nullptr;
IDWriteTextFormat* g_fGreeting = nullptr;
IDWriteTextFormat* g_fNet = nullptr;

ID2D1SolidColorBrush* g_brPrimary = nullptr;
ID2D1SolidColorBrush* g_brSoft = nullptr;
ID2D1SolidColorBrush* g_brTrack = nullptr;
ID2D1SolidColorBrush* g_brAccent = nullptr;
ID2D1SolidColorBrush* g_brPillText = nullptr;
ID2D1SolidColorBrush* g_brAlert = nullptr;
ID2D1SolidColorBrush* g_brAlertFill = nullptr;
ID2D1SolidColorBrush* g_brAlertStroke = nullptr;
ID2D1SolidColorBrush* g_brIdleFill = nullptr;
ID2D1SolidColorBrush* g_brCardFill = nullptr;
ID2D1SolidColorBrush* g_brCardBorder = nullptr;
ID2D1SolidColorBrush* g_brShadow = nullptr;

HDC g_memDC = nullptr;
HBITMAP g_dib = nullptr;
HBITMAP g_oldDib = nullptr;
int g_bufW = 0, g_bufH = 0;

ModSettings g_cfg;
CpuSampler g_cpuSampler;
GpuSampler g_gpuSampler;
DiskSampler g_diskSampler;
NetSampler g_netSampler;
StatsSnapshot g_stats;
RECT g_workArea{};
RECT g_lastPlacedRect{};
std::wstring g_lastRenderKey;

template <typename T>
static void SafeRelease(T*& p) { if (p) { p->Release(); p = nullptr; } }

static HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&GetCurrentModuleHandle), &module);
    return module;
}

using RunProc = void(WINAPI*)(PVOID);
struct RunParam { RunProc proc; PVOID param; bool ran; };

static LRESULT CALLBACK RunHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == g_runMsg) {
            auto* p = reinterpret_cast<RunParam*>(cwp->lParam);
            if (p && p->proc) { p->proc(p->param); p->ran = true; }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd, RunProc proc, PVOID param) {
    if (!hWnd || !IsWindow(hWnd) || !proc) return false;
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) { proc(param); return true; }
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
    if (g_memDC && g_oldDib) { SelectObject(g_memDC, g_oldDib); g_oldDib = nullptr; }
    if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }
    if (!g_memDC) g_memDC = CreateCompatibleDC(nullptr);

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    g_dib = CreateDIBSection(g_memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_dib) return false;
    g_oldDib = static_cast<HBITMAP>(SelectObject(g_memDC, g_dib));
    g_bufW = w; g_bufH = h;
    return true;
}

static void DestroySurface() {
    if (g_memDC && g_oldDib) { SelectObject(g_memDC, g_oldDib); g_oldDib = nullptr; }
    if (g_dib) { DeleteObject(g_dib); g_dib = nullptr; }
    if (g_memDC) { DeleteDC(g_memDC); g_memDC = nullptr; }
    g_bufW = g_bufH = 0;
}

static void DestroyStyleResources() {
    SafeRelease(g_fTime); SafeRelease(g_fAmpm); SafeRelease(g_fDay);
    SafeRelease(g_fDate); SafeRelease(g_fLbl); SafeRelease(g_fVal);
    SafeRelease(g_fValInside); SafeRelease(g_fGreeting); SafeRelease(g_fNet);
    SafeRelease(g_brPrimary); SafeRelease(g_brSoft); SafeRelease(g_brTrack);
    SafeRelease(g_brAccent); SafeRelease(g_brPillText); SafeRelease(g_brAlert);
    SafeRelease(g_brAlertFill); SafeRelease(g_brAlertStroke); SafeRelease(g_brIdleFill);
    SafeRelease(g_brCardFill); SafeRelease(g_brCardBorder); SafeRelease(g_brShadow);
    g_cachedGen = 0; g_cachedDpiScale = 0.0f;
}

static bool CreateD2DResources() {
    if (!g_d2dFactory && FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_d2dFactory))) return false;
    if (!g_dwFactory && FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                                   reinterpret_cast<IUnknown**>(&g_dwFactory)))) return false;
    if (!g_dcTarget) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f, D2D1_RENDER_TARGET_USAGE_NONE, D2D1_FEATURE_LEVEL_DEFAULT);
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&props, &g_dcTarget))) return false;
    }
    if (!g_roundStroke) {
        D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND);
        g_d2dFactory->CreateStrokeStyle(&sp, nullptr, 0, &g_roundStroke);
    }
    return true;
}

static bool EnsureStyleResources(float dpiScale) {
    if (g_cachedGen == g_cfg.generation && std::fabs(g_cachedDpiScale - dpiScale) < 0.001f &&
        g_fTime && g_brPrimary) return true;
    DestroyStyleResources();

    const float s = static_cast<float>(g_cfg.scale) * dpiScale;
    auto makeFmt = [&](std::wstring const& fam, DWRITE_FONT_WEIGHT w, float sz) -> IDWriteTextFormat* {
        IDWriteTextFormat* f = nullptr;
        g_dwFactory->CreateTextFormat(fam.c_str(), nullptr, w, DWRITE_FONT_STYLE_NORMAL,
                                      DWRITE_FONT_STRETCH_NORMAL, sz, L"", &f);
        return f;
    };

    bool spaced = g_cfg.IsSpacedPreset();
    g_fTime = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, (spaced ? 20.0f : 22.0f) * s);
    g_fAmpm = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, (spaced ? 20.0f : 13.0f) * s);
    g_fDay = makeFmt(g_cfg.EffectiveWeekdayFont(), ResolveDWriteWeight(g_cfg.weekdayWeight, spaced),
                     (spaced ? 40.0f : 54.0f) * s);
    g_fDate = makeFmt(g_cfg.fontFamily, spaced ? DWRITE_FONT_WEIGHT_NORMAL : DWRITE_FONT_WEIGHT_MEDIUM,
                      (spaced ? 16.0f : 24.0f) * s);
    g_fGreeting = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_MEDIUM, 13.5f * s);
    g_fLbl = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_MEDIUM, 11.0f * s);
    g_fVal = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, 15.0f * s);
    g_fValInside = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.0f * s);
    g_fNet = makeFmt(g_cfg.fontFamily, DWRITE_FONT_WEIGHT_MEDIUM, 11.5f * s);
    if (g_fLbl) g_fLbl->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    if (g_fVal) g_fVal->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    if (g_fValInside) g_fValInside->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    if (g_fNet) g_fNet->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);

    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(1.0f), &g_brPrimary);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.78f), &g_brSoft);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.21f), &g_brTrack);
    g_dcTarget->CreateSolidColorBrush(g_cfg.accentColor.ToD2D(0.96f), &g_brAccent);
    g_dcTarget->CreateSolidColorBrush(g_cfg.pillTextColor.ToD2D(1.0f), &g_brPillText);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(1.0f), &g_brAlert);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(0.19f), &g_brAlertFill);
    g_dcTarget->CreateSolidColorBrush(g_cfg.alertColor.ToD2D(0.82f), &g_brAlertStroke);
    g_dcTarget->CreateSolidColorBrush(g_cfg.primaryColor.ToD2D(0.06f), &g_brIdleFill);
    g_dcTarget->CreateSolidColorBrush(g_cfg.cardBgColor.ToD2D(static_cast<float>(g_cfg.cardOpacity)), &g_brCardFill);
    g_dcTarget->CreateSolidColorBrush(g_cfg.accentColor.ToD2D(0.35f), &g_brCardBorder);
    g_dcTarget->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.55f), &g_brShadow);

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
                                             fmt, maxW, 500.0f, &layout))) return nullptr;
    if (charSpacing > 0.0f && text.size() > 1) {
        IDWriteTextLayout1* l1 = nullptr;
        if (SUCCEEDED(layout->QueryInterface(__uuidof(IDWriteTextLayout1), reinterpret_cast<void**>(&l1)))) {
            // Apply spacing between characters only (no trailing gap after last glyph)
            DWRITE_TEXT_RANGE range{0, static_cast<UINT32>(text.size() - 1)};
            l1->SetCharacterSpacing(0.0f, charSpacing, 0.0f, range);
            l1->Release();
        }
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    outSize = {m.widthIncludingTrailingWhitespace, m.height};
    return layout;
}

static void DrawD2DIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, GaugeKind kind,
                        bool charging, float cx, float cy, float size) {
    float u = size / 24.0f;
    float ox = cx - size / 2.0f, oy = cy - size / 2.0f;
    auto pt = [&](float x, float y) { return D2D1::Point2F(ox + x * u, oy + y * u); };
    auto rr = [&](float x, float y, float w, float h, float r) {
        return D2D1::RoundedRect(D2D1::RectF(ox + x * u, oy + y * u, ox + (x + w) * u, oy + (y + h) * u), r * u, r * u);
    };

    if (kind == GaugeKind::Cpu) {
        rt->DrawRoundedRectangle(rr(5, 5, 14, 14, 2), brush, 1.8f * u, g_roundStroke);
        rt->FillRoundedRectangle(rr(9, 9, 6, 6, 1), brush);
        for (float p : {9.0f, 12.0f, 15.0f}) {
            rt->DrawLine(pt(p, 2.0f), pt(p, 4.8f), brush, 1.8f * u, g_roundStroke);
            rt->DrawLine(pt(p, 19.2f), pt(p, 22.0f), brush, 1.8f * u, g_roundStroke);
            rt->DrawLine(pt(2.0f, p), pt(4.8f, p), brush, 1.8f * u, g_roundStroke);
            rt->DrawLine(pt(19.2f, p), pt(22.0f, p), brush, 1.8f * u, g_roundStroke);
        }
    } else if (kind == GaugeKind::Ram) {
        rt->DrawRoundedRectangle(rr(2.2f, 6.0f, 19.6f, 10.2f, 1.8f), brush, 1.8f * u, g_roundStroke);
        for (float x : {5.2f, 10.4f, 15.6f}) rt->FillRoundedRectangle(rr(x, 8.6f, 3.2f, 5.0f, 0.7f), brush);
        for (float x : {5.5f, 8.75f, 12.0f, 15.25f, 18.5f}) {
            rt->DrawLine(pt(x, 16.4f), pt(x, 19.0f), brush, 1.7f * u, g_roundStroke);
        }
    } else if (kind == GaugeKind::Gpu) {
        rt->DrawRoundedRectangle(rr(2.5f, 6.5f, 19.0f, 11.0f, 2.0f), brush, 1.8f * u, g_roundStroke);
        rt->DrawLine(pt(2.5f, 10.5f), pt(2.5f, 19.5f), brush, 1.8f * u, g_roundStroke);
        rt->DrawEllipse(D2D1::Ellipse(pt(8.1f, 12.0f), 2.9f * u, 2.9f * u), brush, 1.6f * u);
        rt->DrawEllipse(D2D1::Ellipse(pt(15.9f, 12.0f), 2.9f * u, 2.9f * u), brush, 1.6f * u);
        rt->FillRoundedRectangle(rr(6.5f, 17.8f, 4.0f, 1.6f, 0.4f), brush);
        rt->FillRoundedRectangle(rr(12.2f, 17.8f, 6.0f, 1.6f, 0.4f), brush);
    } else if (kind == GaugeKind::Battery) {
        rt->DrawRoundedRectangle(rr(6.5f, 4.5f, 11.0f, 17.0f, 2.0f), brush, 1.8f * u, g_roundStroke);
        rt->FillRoundedRectangle(rr(9.5f, 2.0f, 5.0f, 2.3f, 0.8f), brush);
        if (charging) {
            ID2D1PathGeometry* geo = nullptr;
            if (SUCCEEDED(g_d2dFactory->CreatePathGeometry(&geo))) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(geo->Open(&sink))) {
                    sink->BeginFigure(pt(13.2f, 7.6f), D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine(pt(9.2f, 13.2f));
                    sink->AddLine(pt(11.9f, 13.2f));
                    sink->AddLine(pt(10.8f, 18.2f));
                    sink->AddLine(pt(14.8f, 12.2f));
                    sink->AddLine(pt(12.1f, 12.2f));
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close(); sink->Release();
                    rt->FillGeometry(geo, brush);
                }
                geo->Release();
            }
        }
    } else {
        rt->DrawRoundedRectangle(rr(4.0f, 3.5f, 16.0f, 17.0f, 2.4f), brush, 1.8f * u, g_roundStroke);
        rt->DrawLine(pt(7.5f, 16.5f), pt(16.5f, 16.5f), brush, 1.8f * u, g_roundStroke);
        rt->FillEllipse(D2D1::Ellipse(pt(16.3f, 8.1f), 1.3f * u, 1.3f * u), brush);
        rt->FillRoundedRectangle(rr(7.5f, 7.2f, 5.5f, 1.8f, 0.6f), brush);
    }
}

static void DrawD2DArc(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float r, float sw, double pct) {
    if (pct <= 0.2) return;
    if (pct >= 99.6) { rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush, sw); return; }
    ID2D1PathGeometry* geo = nullptr;
    if (FAILED(g_d2dFactory->CreatePathGeometry(&geo))) return;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(geo->Open(&sink))) {
        double sr = -kPi / 2.0, er = sr + (std::clamp(pct, 0.5, 100.0) / 100.0) * 2.0 * kPi;
        sink->BeginFigure(D2D1::Point2F(cx + static_cast<float>(r * std::cos(sr)), cy + static_cast<float>(r * std::sin(sr))), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + static_cast<float>(r * std::cos(er)), cy + static_cast<float>(r * std::sin(er))),
                                      D2D1::SizeF(r, r), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      pct > 50.0 ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close(); sink->Release();
        rt->DrawGeometry(geo, brush, sw, g_roundStroke);
    }
    geo->Release();
}

static void DrawD2DClockGlyph(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float size) {
    float r = size * 0.42f, sw = std::max(1.3f, size * 0.095f);
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush, sw);
    rt->DrawLine(D2D1::Point2F(cx, cy), D2D1::Point2F(cx, cy - r * 0.56f), brush, sw, g_roundStroke);
    rt->DrawLine(D2D1::Point2F(cx, cy), D2D1::Point2F(cx + r * 0.42f, cy + r * 0.14f), brush, sw, g_roundStroke);
}

static void DrawTextWithShadow(ID2D1RenderTarget* rt, const std::wstring& txt, IDWriteTextFormat* fmt,
                               D2D1_RECT_F rect, ID2D1SolidColorBrush* brush, float dpiScale) {
    if (!fmt || txt.empty()) return;
    if (g_cfg.textShadow && g_brShadow) {
        float off = 1.5f * dpiScale;
        rt->DrawText(txt.c_str(), static_cast<UINT32>(txt.size()), fmt,
                     D2D1::RectF(rect.left + off, rect.top + off, rect.right + off, rect.bottom + off), g_brShadow);
    }
    rt->DrawText(txt.c_str(), static_cast<UINT32>(txt.size()), fmt, rect, brush);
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
    bool rectChanged = !EqualRect(&targetRect, &g_lastPlacedRect);
    bool needShow = !IsWindowVisible(hwnd);
    bool needZ = (progman && IsWindow(progman) && GetWindow(progman, GW_HWNDPREV) != hwnd);
    if (!needShow && !rectChanged && !needZ) return;

    HWND insertAfter = (progman && IsWindow(progman)) ? GetWindow(progman, GW_HWNDPREV) : HWND_BOTTOM;
    if (!insertAfter || insertAfter == hwnd) insertAfter = HWND_BOTTOM;
    SetWindowPos(hwnd, insertAfter, targetRect.left, targetRect.top, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_lastPlacedRect = targetRect;
}

static void RenderDesktop(bool forceRedraw = false) {
    HWND hwnd = g_hwnd.load();
    if (!hwnd || !IsWindow(hwnd)) return;

    SYSTEMTIME st{};
    GetLocalTime(&st);
    auto specs = BuildActiveGauges(g_cfg, g_stats);
    std::wstring greetingStr = FormatGreeting(st, g_cfg);
    bool hasClock = g_cfg.enableTime || g_cfg.enableDate || !greetingStr.empty();
    bool hasStats = !specs.empty() || g_cfg.enableNetwork;
    if (!g_cfg.enableOnDesktop || (!hasClock && !hasStats)) {
        ShowWindow(hwnd, SW_HIDE);
        return;
    }

    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_workArea, 0);
    int areaW = g_workArea.right - g_workArea.left;
    int areaH = g_workArea.bottom - g_workArea.top;
    if (areaW <= 0 || areaH <= 0) return;

    UINT dpi = GetDpiForWindow(hwnd);
    float dpiScale = (dpi > 0) ? (static_cast<float>(dpi) / 96.0f) : 1.0f;

    auto ft = FormatCurrentTime(st, g_cfg);
    auto fd = FormatCurrentDate(st, g_cfg);

    wchar_t numBuf[160]{};
    swprintf_s(numBuf, L"%u|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|",
               g_cfg.generation, dpi, g_workArea.left, g_workArea.top, areaW, areaH,
               static_cast<int>(std::lround(g_stats.cpu)),
               static_cast<int>(std::lround(g_stats.ram)),
               static_cast<int>(std::lround(g_stats.gpu)),
               g_stats.bat.present ? static_cast<int>(std::lround(g_stats.bat.percent)) : -2,
               g_stats.bat.charging ? 1 : 0,
               static_cast<int>(std::lround(g_stats.disk)));
    std::wstring key = numBuf;
    for (std::wstring const* part : {&greetingStr, &ft.main, &ft.ampm, &fd.primaryLine,
                                     &fd.prefix, &fd.highlight, &fd.suffix, &g_stats.netLine}) {
        key += *part;
        key += L'|';
    }

    if (!forceRedraw && g_lastRenderKey == key) {
        EnsureZOrderAboveProgman(hwnd, g_lastPlacedRect);
        return;
    }
    if (!CreateD2DResources() || !EnsureStyleResources(dpiScale)) return;

    const float s = static_cast<float>(g_cfg.scale) * dpiScale;
    const float marginX = static_cast<float>(g_cfg.marginX) * dpiScale;
    const float marginY = static_cast<float>(g_cfg.marginY) * dpiScale;
    const float vOffset = static_cast<float>(g_cfg.verticalOffset) * dpiScale;
    const float cardPadX = g_cfg.cardBackdrop ? (24.0f * s) : 0.0f;
    const float cardPadY = g_cfg.cardBackdrop ? (20.0f * s) : 0.0f;

    // Measure Clock group
    const bool spaced = g_cfg.IsSpacedPreset();
    const AnchorH textH = g_cfg.EffectiveClockAlign(g_cfg.desktopClockPos.h);
    const bool iconLeft = g_cfg.IsPillIconLeft();
    const float iconSize = 18.0f * s;
    const float pillPadX = 18.0f * s, pillPadY = 8.0f * s;
    const float iconGap = (iconLeft ? 10.0f : 12.0f) * s;
    float clockInnerW = 0.0f, clockInnerH = 0.0f, pillW = 0.0f, pillH = 0.0f;
    D2D1_SIZE_F greetSz{}, timeSz{}, ampmSz{}, daySz{}, preSz{}, hiSz{}, sufSz{};
    IDWriteTextLayout* dayLayout = nullptr;

    if (!greetingStr.empty()) {
        if (auto* l = CreateMeasuredLayout(g_fGreeting, greetingStr, 0.0f, greetSz)) l->Release();
        clockInnerW = std::max(clockInnerW, greetSz.width);
        clockInnerH += greetSz.height + 8.0f * s;
    }

    if (g_cfg.enableTime) {
        if (auto* l = CreateMeasuredLayout(g_fTime, ft.main, 0.0f, timeSz)) l->Release();
        if (!ft.ampm.empty()) { if (auto* l = CreateMeasuredLayout(g_fAmpm, ft.ampm, 0.0f, ampmSz)) l->Release(); }
        float ampmGap = ft.ampm.empty() ? 0.0f : (5.0f * s);
        pillW = pillPadX * 2.0f + timeSz.width + ampmGap + ampmSz.width + iconGap + iconSize;
        pillH = std::max(timeSz.height, iconSize) + pillPadY * 2.0f;
        clockInnerW = std::max(clockInnerW, pillW);
        clockInnerH += pillH;
    }
    float dateLineW = 0.0f, dateLineH = 0.0f;
    if (g_cfg.enableDate) {
        if (!fd.primaryLine.empty()) {
            float daySpacing = (g_cfg.weekdaySpacing >= 0.0) ? static_cast<float>(g_cfg.weekdaySpacing * s)
                                                             : (spaced ? (9.5f * s) : 0.0f);
            dayLayout = CreateMeasuredLayout(g_fDay, fd.primaryLine, daySpacing, daySz);
            clockInnerW = std::max(clockInnerW, daySz.width);
            if (clockInnerH > 0.0f) clockInnerH += (spaced ? 10.0f : 2.0f) * s;
            clockInnerH += daySz.height;
        }
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.prefix, 0.0f, preSz)) l->Release();
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.highlight, 0.0f, hiSz)) l->Release();
        if (auto* l = CreateMeasuredLayout(g_fDate, fd.suffix, 0.0f, sufSz)) l->Release();
        dateLineW = preSz.width + hiSz.width + sufSz.width;
        dateLineH = std::max({preSz.height, hiSz.height, sufSz.height});
        clockInnerW = std::max(clockInnerW, dateLineW);
        clockInnerH += (spaced ? 4.0f : -2.0f) * s + dateLineH;
    }
    float clockW = clockInnerW + cardPadX * 2.0f;
    float clockH = clockInnerH + cardPadY * 2.0f;

    // Measure Stats group
    const float box = 92.0f * s;
    const float colGap = 24.0f * s;
    const float rowGap = 16.0f * s;
    const float cellH = g_cfg.percentInside ? (box + 22.0f * s) : (box + 43.0f * s);
    int cols = specs.empty() ? 1 : g_cfg.EffectiveGridCols(static_cast<int>(specs.size()));
    int rows = specs.empty() ? 0 : (static_cast<int>(specs.size()) + cols - 1) / cols;
    float gridW = specs.empty() ? 0.0f : (cols * box + (cols - 1) * colGap);
    float gridH = specs.empty() ? 0.0f : (rows * cellH + (rows - 1) * rowGap);

    D2D1_SIZE_F netSz{};
    if (g_cfg.enableNetwork) {
        if (auto* l = CreateMeasuredLayout(g_fNet, g_stats.netLine, 0.0f, netSz)) l->Release();
    }
    float statsInnerW = std::max(gridW, netSz.width);
    float statsInnerH = gridH + (g_cfg.enableNetwork ? ((gridH > 0.0f ? 14.0f * s : 0.0f) + netSz.height) : 0.0f);
    float statsW = statsInnerW + cardPadX * 2.0f;
    float statsH = statsInnerH + cardPadY * 2.0f;

    // Position groups
    float clockX = 0.0f, clockY = 0.0f, statsX = 0.0f, statsY = 0.0f;
    if (hasClock && hasStats && g_cfg.desktopClockPos == g_cfg.desktopStatsPos) {
        float stackGap = 24.0f * s;
        float totalW = std::max(clockW, statsW);
        float totalH = clockH + stackGap + statsH;
        float baseX = AnchorX(static_cast<float>(areaW), totalW, marginX, g_cfg.desktopClockPos.h);
        float baseY = AnchorY(static_cast<float>(areaH), totalH, marginY, vOffset, g_cfg.desktopClockPos.v);
        auto alignIn = [&](float ew) {
            if (g_cfg.desktopClockPos.h == AnchorH::Center) return baseX + (totalW - ew) / 2.0f;
            if (g_cfg.desktopClockPos.h == AnchorH::Right) return baseX + (totalW - ew);
            return baseX;
        };
        clockX = alignIn(clockW); clockY = baseY;
        statsX = alignIn(statsW); statsY = baseY + clockH + stackGap;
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

    // Tight union bounding box
    const float pad = std::ceil(12.0f * dpiScale);
    float bL = static_cast<float>(areaW), bT = static_cast<float>(areaH), bR = 0.0f, bB = 0.0f;
    if (hasClock) {
        bL = std::min(bL, clockX - pad); bT = std::min(bT, clockY - pad);
        bR = std::max(bR, clockX + clockW + pad); bB = std::max(bB, clockY + clockH + pad);
    }
    if (hasStats) {
        bL = std::min(bL, statsX - pad); bT = std::min(bT, statsY - pad);
        bR = std::max(bR, statsX + statsW + pad); bB = std::max(bB, statsY + statsH + pad);
    }
    int winL = std::clamp(static_cast<int>(std::floor(bL)), 0, areaW);
    int winT = std::clamp(static_cast<int>(std::floor(bT)), 0, areaH);
    int winR = std::clamp(static_cast<int>(std::ceil(bR)), 0, areaW);
    int winB = std::clamp(static_cast<int>(std::ceil(bB)), 0, areaH);
    if (winR <= winL || winB <= winT) {
        SafeRelease(dayLayout);
        ShowWindow(hwnd, SW_HIDE);
        g_lastRenderKey = key;
        return;
    }
    int winW = winR - winL, winH = winB - winT;

    if (!EnsureSurface(winW, winH)) { SafeRelease(dayLayout); return; }

    bool drawnOk = false;
    RECT bindRect{0, 0, winW, winH};
    if (SUCCEEDED(g_dcTarget->BindDC(g_memDC, &bindRect))) {
        g_dcTarget->BeginDraw();
        g_dcTarget->SetTransform(D2D1::Matrix3x2F::Translation(-static_cast<float>(winL), -static_cast<float>(winT)));
        g_dcTarget->Clear(D2D1::ColorF(0, 0, 0, 0));

        auto drawCard = [&](float x, float y, float w, float h) {
            if (!g_cfg.cardBackdrop) return;
            float cr = 18.0f * s;
            auto rr = D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), cr, cr);
            if (g_cfg.cardBlur) {
                auto shadowRR = D2D1::RoundedRect(D2D1::RectF(x, y + 4.0f * dpiScale, x + w, y + h + 4.0f * dpiScale), cr, cr);
                g_dcTarget->FillRoundedRectangle(shadowRR, g_brShadow);
            }
            g_dcTarget->FillRoundedRectangle(rr, g_brCardFill);
            if (g_cfg.cardBlur) {
                ID2D1GradientStopCollection* stops = nullptr;
                D2D1_GRADIENT_STOP gs[2] = {
                    {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f)},
                    {0.55f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                };
                if (SUCCEEDED(g_dcTarget->CreateGradientStopCollection(gs, 2, &stops))) {
                    ID2D1LinearGradientBrush* sheen = nullptr;
                    if (SUCCEEDED(g_dcTarget->CreateLinearGradientBrush(
                            D2D1::LinearGradientBrushProperties(D2D1::Point2F(x, y), D2D1::Point2F(x, y + h)),
                            stops, &sheen))) {
                        g_dcTarget->FillRoundedRectangle(rr, sheen);
                        sheen->Release();
                    }
                    stops->Release();
                }
            }
            g_dcTarget->DrawRoundedRectangle(rr, g_brCardBorder, 1.0f * dpiScale);
        };
        auto alignLineX = [&](float bx, float bw, float lw, AnchorH h) {
            if (h == AnchorH::Center) return bx + (bw - lw) / 2.0f;
            if (h == AnchorH::Right) return bx + (bw - lw);
            return bx;
        };

        if (hasClock) {
            drawCard(clockX, clockY, clockW, clockH);
            float ix = clockX + cardPadX;
            float curY = clockY + cardPadY;
            if (!greetingStr.empty() && g_fGreeting) {
                float gx = alignLineX(ix, clockInnerW, greetSz.width, textH);
                DrawTextWithShadow(g_dcTarget, greetingStr, g_fGreeting,
                                   D2D1::RectF(gx, curY, gx + greetSz.width + 16.0f, curY + greetSz.height + 4.0f),
                                   g_brSoft, dpiScale);
                curY += greetSz.height + 8.0f * s;
            }
            if (g_cfg.enableTime) {
                float px = alignLineX(ix, clockInnerW, pillW, textH);
                float pr = pillH / 2.0f;
                g_dcTarget->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(px, curY, px + pillW, curY + pillH), pr, pr), g_brPrimary);
                float tx = px + pillPadX;
                if (iconLeft) {
                    DrawD2DClockGlyph(g_dcTarget, g_brPillText, tx + iconSize / 2.0f, curY + pillH / 2.0f, iconSize);
                    tx += iconSize + iconGap;
                }
                float ty = curY + (pillH - timeSz.height) / 2.0f;
                g_dcTarget->DrawText(ft.main.c_str(), static_cast<UINT32>(ft.main.size()), g_fTime,
                                     D2D1::RectF(tx, ty, tx + timeSz.width + 10.0f, ty + timeSz.height + 4.0f), g_brPillText);
                tx += timeSz.width;
                if (!ft.ampm.empty() && g_fAmpm) {
                    tx += 5.0f * s;
                    float ay = spaced ? (curY + (pillH - ampmSz.height) / 2.0f)
                                      : (ty + timeSz.height - ampmSz.height - 2.0f * s);
                    g_dcTarget->DrawText(ft.ampm.c_str(), static_cast<UINT32>(ft.ampm.size()), g_fAmpm,
                                         D2D1::RectF(tx, ay, tx + ampmSz.width + 10.0f, ay + ampmSz.height + 4.0f), g_brPillText);
                    tx += ampmSz.width;
                }
                if (!iconLeft) {
                    DrawD2DClockGlyph(g_dcTarget, g_brPillText, tx + iconGap + iconSize / 2.0f, curY + pillH / 2.0f, iconSize);
                }
                curY += pillH + (spaced ? 10.0f : 2.0f) * s;
            }
            if (g_cfg.enableDate) {
                if (dayLayout) {
                    float dx = alignLineX(ix, clockInnerW, daySz.width, textH);
                    if (g_cfg.textShadow && g_brShadow) {
                        g_dcTarget->DrawTextLayout(D2D1::Point2F(dx + 1.5f * dpiScale, curY + 1.5f * dpiScale), dayLayout, g_brShadow);
                    }
                    g_dcTarget->DrawTextLayout(D2D1::Point2F(dx, curY), dayLayout, g_brPrimary);
                    curY += daySz.height + (spaced ? 4.0f : -2.0f) * s;
                }
                if (g_fDate) {
                    auto* dateBrush = spaced ? g_brSoft : g_brPrimary;
                    float lx = alignLineX(ix, clockInnerW, dateLineW, textH);
                    if (!fd.prefix.empty()) {
                        DrawTextWithShadow(g_dcTarget, fd.prefix, g_fDate, D2D1::RectF(lx, curY, lx + preSz.width + 20.0f, curY + dateLineH + 6.0f), dateBrush, dpiScale);
                        lx += preSz.width;
                    }
                    if (!fd.highlight.empty()) {
                        DrawTextWithShadow(g_dcTarget, fd.highlight, g_fDate, D2D1::RectF(lx, curY, lx + hiSz.width + 20.0f, curY + dateLineH + 6.0f), g_brAccent, dpiScale);
                        lx += hiSz.width;
                    }
                    if (!fd.suffix.empty()) {
                        DrawTextWithShadow(g_dcTarget, fd.suffix, g_fDate, D2D1::RectF(lx, curY, lx + sufSz.width + 20.0f, curY + dateLineH + 6.0f), dateBrush, dpiScale);
                    }
                }
            }
        }

        if (hasStats) {
            drawCard(statsX, statsY, statsW, statsH);
            float sx = statsX + cardPadX;
            float sy = statsY + cardPadY;
            float gxBase = sx + (statsInnerW - gridW) / 2.0f;
            const float r = 36.0f * s;
            const float strokeW = std::max(2.0f, static_cast<float>(g_cfg.ringThickness) * s);

            for (size_t i = 0; i < specs.size(); i++) {
                auto const& sp = specs[i];
                int col = static_cast<int>(i) % cols;
                int row = static_cast<int>(i) / cols;
                float gx = gxBase + col * (box + colGap);
                float gy = sy + row * (cellH + rowGap);
                float cx = gx + box / 2.0f, cy = gy + box / 2.0f;

                float hr = (box - 2.0f * s) / 2.0f;
                g_dcTarget->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), hr, hr), sp.alert ? g_brAlertFill : g_brIdleFill);
                if (sp.alert) g_dcTarget->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), hr, hr), g_brAlertStroke, 2.2f * s);
                g_dcTarget->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), g_brTrack, strokeW);
                if (sp.value > 0.0) DrawD2DArc(g_dcTarget, sp.alert ? g_brAlert : g_brAccent, cx, cy, r, strokeW, sp.value);

                wchar_t vbuf[16]{};
                if (sp.value >= 0.0) swprintf_s(vbuf, L"%d%%", static_cast<int>(std::lround(sp.value)));
                else wcscpy_s(vbuf, L"--");

                if (g_cfg.percentInside) {
                    DrawD2DIcon(g_dcTarget, sp.alert ? g_brAlert : g_brPrimary, sp.kind, sp.charging, cx, cy - 9.0f * s, 20.0f * s);
                    DrawTextWithShadow(g_dcTarget, vbuf, g_fValInside, D2D1::RectF(gx, cy + 2.0f * s, gx + box, cy + 22.0f * s),
                                       sp.alert ? g_brAlert : g_brPrimary, dpiScale);
                    DrawTextWithShadow(g_dcTarget, sp.label, g_fLbl, D2D1::RectF(gx - 10.0f, gy + box + 5.0f * s, gx + box + 10.0f, gy + box + 23.0f * s),
                                       g_brSoft, dpiScale);
                } else {
                    DrawD2DIcon(g_dcTarget, sp.alert ? g_brAlert : g_brPrimary, sp.kind, sp.charging, cx, cy, 27.0f * s);
                    float ly = gy + box + 5.0f * s;
                    DrawTextWithShadow(g_dcTarget, sp.label, g_fLbl, D2D1::RectF(gx - 10.0f, ly, gx + box + 10.0f, ly + 18.0f * s), g_brSoft, dpiScale);
                    DrawTextWithShadow(g_dcTarget, vbuf, g_fVal, D2D1::RectF(gx - 10.0f, ly + 16.0f * s, gx + box + 10.0f, ly + 40.0f * s),
                                       sp.alert ? g_brAlert : g_brPrimary, dpiScale);
                }
            }

            if (g_cfg.enableNetwork && g_fNet) {
                float ny = sy + gridH + (gridH > 0.0f ? 14.0f * s : 0.0f);
                DrawTextWithShadow(g_dcTarget, g_stats.netLine, g_fNet,
                                   D2D1::RectF(sx - 10.0f, ny, sx + statsInnerW + 10.0f, ny + netSz.height + 6.0f),
                                   g_brSoft, dpiScale);
            }
        }

        g_dcTarget->SetTransform(D2D1::Matrix3x2F::Identity());
        HRESULT endHr = g_dcTarget->EndDraw();
        if (endHr == D2DERR_RECREATE_TARGET) {
            SafeRelease(dayLayout);
            DestroyD2DResources();
            g_lastRenderKey.clear();
            return;
        }
        drawnOk = SUCCEEDED(endHr);
    }

    SafeRelease(dayLayout);
    if (!drawnOk) return;

    RECT targetRect{g_workArea.left + winL, g_workArea.top + winT,
                    g_workArea.left + winL + winW, g_workArea.top + winT + winH};
    POINT dstPt{targetRect.left, targetRect.top};
    SIZE dstSz{winW, winH};
    POINT srcPt{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, nullptr, &dstPt, &dstSz, g_memDC, &srcPt, 0, &bf, ULW_ALPHA);
    EnsureZOrderAboveProgman(hwnd, targetRect);
    g_lastRenderKey = key;
}

static void CleanupResourcesAndClass() {
    g_gpuSampler.Close();
    DestroyD2DResources();
    DestroySurface();
    g_lastRenderKey.clear();
    SetRectEmpty(&g_lastPlacedRect);
    if (g_classRegistered) {
        UnregisterClassW(kWndClass, GetCurrentModuleHandle());
        g_classRegistered = false;
    }
    g_progman = nullptr;
}

static void SampleAllDesktopStats() {
    if (g_cfg.enableCPU) g_stats.cpu = g_cpuSampler.Sample();
    if (g_cfg.enableRAM) g_stats.ram = SampleRamPercent();
    if (g_cfg.enableGPU) g_stats.gpu = g_gpuSampler.Sample();
    if (g_cfg.enableBattery) g_stats.bat = SampleBattery();
    if (g_cfg.enableDisk) g_stats.disk = g_diskSampler.Sample();
    if (g_cfg.enableNetwork) {
        g_netSampler.Sample();
        g_stats.netLine = FormatNetLine(g_netSampler);
    }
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
                    HWND above = GetWindow(progman, GW_HWNDPREV);
                    wp->hwndInsertAfter = (above && above != hWnd) ? above : HWND_BOTTOM;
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
            SampleAllDesktopStats();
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
                SampleAllDesktopStats();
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
    g_cpuSampler.Reset(); g_gpuSampler.Close(); g_diskSampler.Reset(); g_netSampler.Reset();
    SampleAllDesktopStats();
    g_lastRenderKey.clear();
    SetRectEmpty(&g_lastPlacedRect);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &g_workArea, 0);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kWndClass, L"", WS_POPUP, g_workArea.left, g_workArea.top, 1, 1,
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
        if (otherShell) break;
        if (!progman) continue;
        if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;
        RunFromWindowThread(progman, CreateOnProgmanThread, progman);
        break;
    }
    return 0;
}

BOOL Init() {
    g_runMsg = RegisterWindowMessageW(L"Windhawk_DesktopLockClockGauges_RunOnProgman_v12");
    if (!g_runMsg) return FALSE;
    bool otherShell = false;
    HWND progman = FindOwnProgman(&otherShell);
    if (otherShell) return TRUE;
    if (progman) { RunFromWindowThread(progman, CreateOnProgmanThread, progman); return TRUE; }
    g_workerThread = CreateThread(nullptr, 0, BootstrapThreadProc, nullptr, 0, nullptr);
    return g_workerThread != nullptr;
}

void SettingsChanged() {
    HWND hwnd = g_hwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, kMsgSettingsChanged, 0, 0);
}

void Uninit() {
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    HWND hwnd = g_hwnd.load();
    if (hwnd && IsWindow(hwnd)) SendMessageW(hwnd, kMsgDestroy, 0, 0);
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

    BOOL ok = (g_hostMode == HostMode::LockScreen) ? LockBackend::Init() : DesktopBackend::Init();
    if (!ok) {
        if (g_stopEvent) SetEvent(g_stopEvent);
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

    if (g_hostMode == HostMode::LockScreen) LockBackend::Uninit();
    else if (g_hostMode == HostMode::Desktop) DesktopBackend::Uninit();

    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
}

void Wh_ModSettingsChanged() {
    RefreshSharedSettings();
    if (g_hostMode == HostMode::LockScreen) LockBackend::SettingsChanged();
    else if (g_hostMode == HostMode::Desktop) DesktopBackend::SettingsChanged();
}
