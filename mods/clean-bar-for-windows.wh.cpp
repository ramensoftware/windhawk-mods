// ==WindhawkMod==
// @id              clean-bar-for-windows
// @name            Clean Bar for Windows
// @description     A lightweight, Direct2D-powered floating top bar for Windows 10 and 11, engineered for Fullscreen Exclusive (FSE) gaming with zero Alt-Tab windowed-mode drops.
// @version         1.0.0
// @author          Joeyvito Gunawan
// @github          https://github.com/joeyvitogunawan
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -lgdi32 -lshcore -ladvapi32 -lpdh -lpsapi -liphlpapi -lwinmm -lwindowscodecs -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clean Bar for Windows

**Clean Bar** is a lightweight, Direct2D-powered floating top bar for Windows 10 and Windows 11, engineered from the ground up to stay **100% compatible with Fullscreen Exclusive (FSE) games**—even when you **Alt-Tab** out and back in.

---

## Why Traditional TopBars Break Fullscreen Exclusive on Alt-Tab

Most Windows top bars reserve screen space using `SHAppBarMessage` (`ABM_NEW` / `ABM_SETPOS`), which shrinks the monitor's work area (`MONITORINFO.rcWork`) and broadcasts `WM_SETTINGCHANGE` (`SPI_SETWORKAREA`) across the system.

When you **Alt-Tab** out of a Fullscreen Exclusive game:
1. A naive top bar sees the desktop/switcher become foreground, assumes fullscreen ended, and restores `HWND_TOPMOST` or re-asserts its AppBar reservation.
2. Re-asserting or holding a reduced `rcWork` while the game is minimized or regaining focus causes Windows and DXGI/DirectX/Vulkan swapchains to clamp the game to `rcWork`—dropping your game out of **Fullscreen Exclusive into Windowed mode**.

### How Clean Bar's FSE Game Shield Solves This

- **Zero Work-Area Theft (`Overlay` mode — Default):** Never calls `SHAppBarMessage` and never alters `rcWork`. Your monitor's work area stays untouched (`rcWork.top == rcMonitor.top`), so Alt-Tabbing never shrinks your game's display bounds or triggers `SPI_SETWORKAREA`.
- **Smart Maximized Window Dodge:** In `Overlay` mode, Clean Bar can automatically shift its right capsule away from maximized desktop windows' `— □ ×` caption buttons (or auto-hide while a maximized window is focused), giving you unobstructed window controls without reserving work area.
- **Optional `Smart AppBar` Mode with Persistent Game-Session Lock:** If you prefer desktop work-area reservation, Clean Bar tracks active fullscreen/D3D and listed game windows by `HWND`. The moment a game launches, it releases the AppBar (`ABM_REMOVE`) and **keeps it released even while the game is minimized or Alt-Tabbed**—never reclaiming screen space until the game actually closes.
- **Instant DWM Cloak & Un-Topmost:** When a fullscreen game is focused, Clean Bar drops `HWND_TOPMOST`, cloaks via `DWMWA_CLOAK`, and hides (`SW_HIDE`) so Windows grants true Exclusive Fullscreen / Independent Flip with zero overlay latency.
- **Alt-Tab Transition Freeze & Zero Input Hooks:** Freezes z-order mutations while `TaskSwitcherWnd` / Task View is open, and uses zero `WH_KEYBOARD_LL` / `WH_MOUSE_LL` hooks so mouse aim and keyboard input in games are never touched.

---

## Visual Design & Features

- **3 Distinct Layouts:**
  - **Segmented Capsules (Default):** Three floating frosted-glass HUD pills (`Left`: Launcher & Active App, `Center`: Clock & Live Media, `Right`: Telemetry, Game Shield, Network, Volume, Control Center) with click-through transparent gaps between them.
  - **Unified Floating Island:** A single centered floating glass bar.
  - **Full-Width Glass Strip:** Edge-to-edge slim top bar.
- **5 Built-in Themes + Custom Accent:** `Auto` (follows Windows Light/Dark), `Obsidian`, `Midnight` (OLED), `Frost` (Light), and `Nordic`, plus system or custom hex accent colors.
- **Live Media Controls (GSMTC):** Automatically displays the playing song's album cover art, track, and artist in a dedicated capsule—click the cover or title to open the **Music Info Popup** with full artwork, album name, live progress bar, and transport controls.
- **Real-Time Telemetry & Sensor Temps:** Lightweight CPU (`GetSystemTimes`), RAM (`GlobalMemoryStatusEx`), optional GPU (`PDH`), **GPU Temperature** (`nvapi64.dll` / AMD ADL), **CPU Temperature** (LibreHardwareMonitor / OpenHardwareMonitor WMI + Windows Thermal Zone fallback), live Network rate (`GetIfTable`), and Battery status.
- **Live Weather Pill & Popup:** Shows current weather for your configured city (or `"auto"` IP location) via Open-Meteo (`WinHTTP`), with city & `°C`/`°F` editable directly in the Clean Bar Settings window.
- **Direct Scroll-Wheel Volume:** Scroll the mouse wheel directly over the Volume pill to adjust master volume; click to open the interactive **Control Center Flyout** with a draggable volume slider, Game Shield quick toggles, and system shortcuts.

---

## Quick Controls

| Target | Left Click | Right / Middle Click | Scroll Wheel |
| :--- | :--- | :--- | :--- |
| **Launcher Glyph** | Open Start Menu (`Win`) | Open Control Center | — |
| **Active App Pill** | Open Task View (`Win+Tab`) | Minimize / Restore active app | — |
| **Clock / Date** | Toggle Control Center Flyout | Toggle Control Center Flyout | — |
| **Media Buttons** | Previous / Play-Pause / Next | Open Control Center | — |
| **Media Cover / Title** | Toggle Music Info Popup | Open Quick Context Menu | Adjust Volume (±2%) |
| **Game Shield / Telemetry** | Open Control Center Flyout | Force re-evaluate Game Shield | — |
| **Volume Pill** | Open Control Center Flyout | Toggle Mute | Adjust Volume (±2%) |
| **Network Pill** | Open Windows Network Flyout | Open Control Center | — |
| **Settings Gear (⚙)** | Open Clean Bar Settings Window (`Ctrl+Alt+S`) | Open Quick Context Menu | — |
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- GamingCompatibility:
  - screenSpaceMode: overlay
    $name: Screen space mode
    $description: >-
      "overlay" never modifies the Windows work area (rcWork) and is 100% immune
      to Alt-Tab windowed-mode drops. "smart_appbar" reserves top space for
      desktop windows and automatically releases + locks it off for the entire
      lifetime of any game session (including while Alt-Tabbed).
    $options:
    - overlay: Overlay (Zero work-area theft - Best for FSE gaming)
    - smart_appbar: Smart AppBar (Auto-release for entire game session)
  - dodgeMaximizedMode: shift_caption
    $name: Maximized window behavior (Overlay mode)
    $description: >-
      How Clean Bar avoids covering maximized desktop window caption buttons
      while in Overlay mode without reserving screen space.
    $options:
    - shift_caption: Shift right capsule clear of window buttons
    - auto_hide: Auto-hide bar when a maximized window is focused
    - none: Always stay in place
  - hideDuringEntireGameSession: false
    $name: Keep hidden while Alt-Tabbed from a game
    $description: >-
      If enabled, Clean Bar stays hidden even after you Alt-Tab out of a game
      until the game exits. If disabled, it reappears cleanly on the desktop
      while keeping work-area unlocked.
  - gameProcesses: "cs2.exe, valorant.exe, valorant-win64-shipping.exe, dota2.exe, overwatch.exe, apex_legends.exe, r5apex.exe, eldenring.exe, cyberpunk2077.exe, fortniteclient-win64-shipping.exe"
    $name: Additional game process watchlist
    $description: >-
      Comma-separated .exe names that always engage FSE Game Shield as soon as
      their window exists (in addition to automatic fullscreen/D3D detection).
  $name: Gaming & FSE Compatibility
- LayoutAndMonitor:
  - barLayout: capsules
    $name: Bar layout
    $options:
    - capsules: Segmented Floating Capsules
    - island: Unified Floating Island
    - strip: Full-Width Slim Strip
  - monitorMode: primary
    $name: Target monitor
    $options:
    - primary: Primary monitor
    - monitor_1: Monitor 1
    - monitor_2: Monitor 2
    - monitor_3: Monitor 3
  - barHeightDip: 30
    $name: Bar height (DIP)
    $description: Height of the bar in device-independent pixels (24 - 44).
  - topOffsetDip: 6
    $name: Top floating offset (DIP)
    $description: Gap from the top monitor edge for floating layouts (0 - 18).
  - sideMarginDip: 12
    $name: Side margin (DIP)
  - cornerRadiusDip: 15
    $name: Capsule corner radius (DIP)
  $name: Layout & Monitor
- Appearance:
  - theme: obsidian
    $name: Color theme
    $options:
    - auto: Auto (Follow Windows theme)
    - obsidian: Obsidian (Glass Slate Dark)
    - catppuccin: Catppuccin (Mocha Glass)
    - midnight: Midnight (OLED Deep Black)
    - frost: Frost (Translucent Light)
    - nordic: Nordic (Cool Arctic Slate)
  - accentColor: "#38BDF8"
    $name: Accent color (hex or "system")
    $description: 'Hex color like #38BDF8, #A78BFA, #34D399, or "system" to follow Windows accent.'
  - opacityPercent: 82
    $name: Background opacity (%)
    $description: Glass surface opacity from 40 to 100.
  - fontFamily: "Segoe UI Variable Text"
    $name: Font family
  $name: Appearance
- Modules:
  - showLauncher: true
    $name: Show Start / Launcher button
  - showActiveApp: true
    $name: Show active window pill
  - showClock: true
    $name: Show clock and date
  - clock24Hour: false
    $name: Use 24-hour clock
  - showSeconds: false
    $name: Show seconds in clock
  - showDate: true
    $name: Show date next to clock
  - showMedia: true
    $name: Show live media pill (when active)
  - showCpuRam: true
    $name: Show CPU & RAM telemetry
  - showGpu: false
    $name: Show GPU usage (PDH)
  - showTemps: true
    $name: Show GPU / CPU temperatures
  - tempFahrenheit: false
    $name: Show PC temperatures in °F
  - showWeather: true
    $name: Show weather pill
  - weatherCity: "auto"
    $name: Weather city (or "auto" for IP location)
  - weatherFahrenheit: false
    $name: Show weather in °F
  - showNetwork: true
    $name: Show network speed
  - showBattery: true
    $name: Show battery (if present)
  - showVolume: true
    $name: Show volume control pill
  - showGameShield: true
    $name: Show FSE Game Shield badge
  - showSettings: true
    $name: Show Settings gear button (⚙)
  $name: Bar Modules
- Interactions:
  - volumeClickAction: flyout
    $name: Volume pill left-click action
    $options:
    - flyout: Open Control Center Flyout
    - mute: Toggle Mute
  - volumeStepPercent: 2
    $name: Scroll wheel volume step (%)
  $name: Mouse Interactions
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <iphlpapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <psapi.h>
#include <propvarutil.h>
#include <shlwapi.h>
#include <wbemidl.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Data.Json.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif

namespace aether {

// ============================================================================
// Constants & Messages
// ============================================================================
constexpr UINT WM_AETHER_APPBAR       = WM_APP + 0x201;
constexpr UINT WM_AETHER_RELOAD       = WM_APP + 0x202;
constexpr UINT WM_AETHER_REDRAW       = WM_APP + 0x203;
constexpr UINT WM_AETHER_GAME_EVENT   = WM_APP + 0x204;
constexpr UINT WM_AETHER_MEDIA_UPDATE   = WM_APP + 0x205;
constexpr UINT WM_AETHER_TELEM_UPDATE   = WM_APP + 0x206;
constexpr UINT WM_AETHER_WEATHER_UPDATE = WM_APP + 0x207;

constexpr UINT_PTR TIMER_FAST_CLOCK   = 1;
constexpr UINT_PTR TIMER_WATCHDOG     = 2;
constexpr UINT_PTR TIMER_FLYOUT_CHECK = 3;
constexpr UINT_PTR TIMER_MUSIC_CHECK  = 4;
constexpr UINT_PTR TIMER_WEATHER_CHECK = 5;

constexpr int HOTKEY_SETTINGS_ID      = 101;
constexpr int HOTKEY_RELOAD_ID        = 102;

// ============================================================================
// Small String & Win32 Utilities
// ============================================================================
inline std::wstring TrimCopy(std::wstring_view sv) {
    size_t start = 0;
    while (start < sv.size() && iswspace(sv[start])) ++start;
    size_t end = sv.size();
    while (end > start && iswspace(sv[end - 1])) --end;
    return std::wstring(sv.substr(start, end - start));
}

inline std::wstring ToLowerCopy(std::wstring_view sv) {
    std::wstring out(sv);
    for (wchar_t& c : out) c = static_cast<wchar_t>(towlower(c));
    return out;
}

inline std::wstring GetSettingString(PCWSTR key, PCWSTR fallback) {
    auto raw = WindhawkUtils::StringSetting::make(key);
    return (raw && *raw) ? std::wstring(raw.get()) : std::wstring(fallback);
}

inline std::wstring TruncateText(std::wstring_view text, size_t maxChars) {
    if (text.size() <= maxChars) return std::wstring(text);
    if (maxChars <= 1) return L"\u2026";
    std::wstring out(text.substr(0, maxChars - 1));
    out.push_back(L'\u2026');
    return out;
}

template <typename T>
struct ComPtr {
    T* ptr = nullptr;
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& o) noexcept : ptr(o.ptr) { o.ptr = nullptr; }
    ComPtr& operator=(ComPtr&& o) noexcept {
        if (this != &o) {
            Reset();
            ptr = o.ptr;
            o.ptr = nullptr;
        }
        return *this;
    }
    void Reset() {
        if (ptr) {
            ptr->Release();
            ptr = nullptr;
        }
    }
    T** Put() {
        Reset();
        return &ptr;
    }
    T* Get() const { return ptr; }
    T* operator->() const { return ptr; }
    explicit operator bool() const { return ptr != nullptr; }
};

// ============================================================================
// Configuration
// ============================================================================
enum class ScreenSpaceMode { Overlay, SmartAppBar };
enum class DodgeMaximizedMode { ShiftCaption, AutoHide, None };
enum class BarLayout { Capsules, Island, Strip };
enum class ThemeMode { Auto, Obsidian, Catppuccin, Midnight, Frost, Nordic };
enum class VolumeClickAction { Flyout, Mute };

struct Config {
    ScreenSpaceMode screenSpaceMode = ScreenSpaceMode::Overlay;
    DodgeMaximizedMode dodgeMode = DodgeMaximizedMode::ShiftCaption;
    bool hideDuringEntireGameSession = false;
    std::unordered_set<std::wstring> gameProcesses;

    BarLayout barLayout = BarLayout::Capsules;
    int monitorIndex = 0; // 0 = primary, 1..3 = specific
    int barHeightDip = 30;
    int topOffsetDip = 6;
    int sideMarginDip = 12;
    int cornerRadiusDip = 15;

    ThemeMode theme = ThemeMode::Obsidian;
    std::wstring accentColorStr = L"#38BDF8";
    int opacityPercent = 82;
    std::wstring fontFamily = L"Segoe UI Variable Text";

    bool showLauncher = true;
    bool showActiveApp = true;
    bool showClock = true;
    bool clock24Hour = false;
    bool showSeconds = false;
    bool showDate = true;
    bool showMedia = true;
    bool showCpuRam = true;
    bool showGpu = false;
    bool showTemps = true;
    bool tempFahrenheit = false;
    bool showWeather = true;
    std::wstring weatherCity = L"auto";
    bool weatherFahrenheit = false;
    bool showNetwork = true;
    bool showBattery = true;
    bool showVolume = true;
    bool showGameShield = true;
    bool showSettings = true;

    VolumeClickAction volumeClickAction = VolumeClickAction::Flyout;
    int volumeStepPercent = 2;
};

Config g_cfg;
std::mutex g_cfgMutex;

// Persistent in-app override helpers (backed by Windhawk local mod storage)
constexpr int kNoIntOverride = -999999;

inline int GetIntWithOverride(PCWSTR ovKey, PCWSTR settingKey, int defaultVal = 0) {
    int ov = Wh_GetIntValue(ovKey, kNoIntOverride);
    if (ov != kNoIntOverride) return ov;
    int v = Wh_GetIntSetting(settingKey);
    return v != 0 ? v : defaultVal;
}

inline bool GetBoolWithOverride(PCWSTR ovKey, PCWSTR settingKey) {
    int ov = Wh_GetIntValue(ovKey, kNoIntOverride);
    if (ov != kNoIntOverride) return ov != 0;
    return Wh_GetIntSetting(settingKey) != 0;
}

inline std::wstring GetStrWithOverride(PCWSTR ovKey, PCWSTR settingKey, PCWSTR fallback) {
    wchar_t buf[512]{};
    size_t len = Wh_GetStringValue(ovKey, buf, ARRAYSIZE(buf));
    if (len > 0) return std::wstring(buf, len);
    return GetSettingString(settingKey, fallback);
}

inline void SetIntOverride(PCWSTR ovKey, int val) {
    Wh_SetIntValue(ovKey, val);
}

inline void SetStrOverride(PCWSTR ovKey, PCWSTR val) {
    Wh_SetStringValue(ovKey, val);
}

inline void ClearAllOverrides() {
    const wchar_t* intKeys[] = {
        L"ov.hideDuringEntireGameSession", L"ov.barHeightDip", L"ov.topOffsetDip",
        L"ov.sideMarginDip", L"ov.cornerRadiusDip", L"ov.opacityPercent",
        L"ov.showLauncher", L"ov.showActiveApp", L"ov.showClock", L"ov.clock24Hour",
        L"ov.showSeconds", L"ov.showDate", L"ov.showMedia", L"ov.showCpuRam",
        L"ov.showGpu", L"ov.showTemps", L"ov.tempFahrenheit", L"ov.showWeather",
        L"ov.weatherFahrenheit", L"ov.showNetwork", L"ov.showBattery", L"ov.showVolume",
        L"ov.showGameShield", L"ov.showSettings", L"ov.volumeStepPercent"
    };
    for (PCWSTR k : intKeys) Wh_DeleteValue(k);

    const wchar_t* strKeys[] = {
        L"ov.screenSpaceMode", L"ov.dodgeMaximizedMode", L"ov.barLayout",
        L"ov.monitorMode", L"ov.theme", L"ov.accentColor", L"ov.fontFamily",
        L"ov.weatherCity", L"ov.volumeClickAction"
    };
    for (PCWSTR k : strKeys) Wh_DeleteValue(k);
}

void ParseGameProcesses(const std::wstring& csv, std::unordered_set<std::wstring>& out) {
    out.clear();
    std::wstringstream ss(csv);
    std::wstring token;
    while (std::getline(ss, token, L',')) {
        std::wstring cleaned = ToLowerCopy(TrimCopy(token));
        if (!cleaned.empty()) out.insert(cleaned);
    }
}

void LoadConfig() {
    Config c;

    std::wstring ssMode = GetStrWithOverride(L"ov.screenSpaceMode", L"GamingCompatibility.screenSpaceMode", L"overlay");
    if (ssMode == L"smart_appbar") c.screenSpaceMode = ScreenSpaceMode::SmartAppBar;
    else c.screenSpaceMode = ScreenSpaceMode::Overlay;

    std::wstring dodge = GetStrWithOverride(L"ov.dodgeMaximizedMode", L"GamingCompatibility.dodgeMaximizedMode", L"shift_caption");
    if (dodge == L"auto_hide") c.dodgeMode = DodgeMaximizedMode::AutoHide;
    else if (dodge == L"none") c.dodgeMode = DodgeMaximizedMode::None;
    else c.dodgeMode = DodgeMaximizedMode::ShiftCaption;

    c.hideDuringEntireGameSession =
        GetBoolWithOverride(L"ov.hideDuringEntireGameSession", L"GamingCompatibility.hideDuringEntireGameSession");

    ParseGameProcesses(GetSettingString(L"GamingCompatibility.gameProcesses",
        L"cs2.exe, valorant.exe, valorant-win64-shipping.exe, dota2.exe, overwatch.exe, r5apex.exe, eldenring.exe, cyberpunk2077.exe"),
        c.gameProcesses);

    std::wstring layout = GetStrWithOverride(L"ov.barLayout", L"LayoutAndMonitor.barLayout", L"capsules");
    if (layout == L"island") c.barLayout = BarLayout::Island;
    else if (layout == L"strip") c.barLayout = BarLayout::Strip;
    else c.barLayout = BarLayout::Capsules;

    std::wstring mon = GetStrWithOverride(L"ov.monitorMode", L"LayoutAndMonitor.monitorMode", L"primary");
    if (mon == L"monitor_1") c.monitorIndex = 1;
    else if (mon == L"monitor_2") c.monitorIndex = 2;
    else if (mon == L"monitor_3") c.monitorIndex = 3;
    else c.monitorIndex = 0;

    c.barHeightDip = std::clamp(GetIntWithOverride(L"ov.barHeightDip", L"LayoutAndMonitor.barHeightDip", 30), 24, 44);
    c.topOffsetDip = std::clamp(GetIntWithOverride(L"ov.topOffsetDip", L"LayoutAndMonitor.topOffsetDip", 0), 0, 18);
    c.sideMarginDip = std::clamp(GetIntWithOverride(L"ov.sideMarginDip", L"LayoutAndMonitor.sideMarginDip", 0), 0, 48);
    c.cornerRadiusDip = std::clamp(GetIntWithOverride(L"ov.cornerRadiusDip", L"LayoutAndMonitor.cornerRadiusDip", 0), 0, 22);

    std::wstring themeStr = GetStrWithOverride(L"ov.theme", L"Appearance.theme", L"obsidian");
    if (themeStr == L"auto") c.theme = ThemeMode::Auto;
    else if (themeStr == L"catppuccin") c.theme = ThemeMode::Catppuccin;
    else if (themeStr == L"midnight") c.theme = ThemeMode::Midnight;
    else if (themeStr == L"frost") c.theme = ThemeMode::Frost;
    else if (themeStr == L"nordic") c.theme = ThemeMode::Nordic;
    else c.theme = ThemeMode::Obsidian;

    c.accentColorStr = GetStrWithOverride(L"ov.accentColor", L"Appearance.accentColor", L"#38BDF8");
    c.opacityPercent = std::clamp(GetIntWithOverride(L"ov.opacityPercent", L"Appearance.opacityPercent", 82), 40, 100);
    c.fontFamily = GetStrWithOverride(L"ov.fontFamily", L"Appearance.fontFamily", L"Segoe UI Variable Text");

    c.showLauncher   = GetBoolWithOverride(L"ov.showLauncher", L"Modules.showLauncher");
    c.showActiveApp  = GetBoolWithOverride(L"ov.showActiveApp", L"Modules.showActiveApp");
    c.showClock      = GetBoolWithOverride(L"ov.showClock", L"Modules.showClock");
    c.clock24Hour    = GetBoolWithOverride(L"ov.clock24Hour", L"Modules.clock24Hour");
    c.showSeconds    = GetBoolWithOverride(L"ov.showSeconds", L"Modules.showSeconds");
    c.showDate       = GetBoolWithOverride(L"ov.showDate", L"Modules.showDate");
    c.showMedia      = GetBoolWithOverride(L"ov.showMedia", L"Modules.showMedia");
    c.showCpuRam     = GetBoolWithOverride(L"ov.showCpuRam", L"Modules.showCpuRam");
    c.showGpu        = GetBoolWithOverride(L"ov.showGpu", L"Modules.showGpu");
    c.showTemps      = GetBoolWithOverride(L"ov.showTemps", L"Modules.showTemps");
    c.tempFahrenheit = GetBoolWithOverride(L"ov.tempFahrenheit", L"Modules.tempFahrenheit");
    c.showWeather    = GetBoolWithOverride(L"ov.showWeather", L"Modules.showWeather");
    c.weatherCity    = GetStrWithOverride(L"ov.weatherCity", L"Modules.weatherCity", L"auto");
    c.weatherFahrenheit = GetBoolWithOverride(L"ov.weatherFahrenheit", L"Modules.weatherFahrenheit");
    c.showNetwork    = GetBoolWithOverride(L"ov.showNetwork", L"Modules.showNetwork");
    c.showBattery    = GetBoolWithOverride(L"ov.showBattery", L"Modules.showBattery");
    c.showVolume     = GetBoolWithOverride(L"ov.showVolume", L"Modules.showVolume");
    c.showGameShield = GetBoolWithOverride(L"ov.showGameShield", L"Modules.showGameShield");
    c.showSettings   = GetBoolWithOverride(L"ov.showSettings", L"Modules.showSettings");

    std::wstring volAct = GetStrWithOverride(L"ov.volumeClickAction", L"Interactions.volumeClickAction", L"flyout");
    c.volumeClickAction = (volAct == L"mute") ? VolumeClickAction::Mute : VolumeClickAction::Flyout;
    c.volumeStepPercent = std::clamp(GetIntWithOverride(L"ov.volumeStepPercent", L"Interactions.volumeStepPercent", 2), 1, 10);

    std::lock_guard<std::mutex> lk(g_cfgMutex);
    g_cfg = std::move(c);
}

Config SnapshotConfig() {
    std::lock_guard<std::mutex> lk(g_cfgMutex);
    return g_cfg;
}

// ============================================================================
// Theme & Color Palette
// ============================================================================
struct Palette {
    D2D1_COLOR_F bgTop;
    D2D1_COLOR_F bgBottom;
    D2D1_COLOR_F border;
    D2D1_COLOR_F specularTop;
    D2D1_COLOR_F cardFill;
    D2D1_COLOR_F cardHover;
    D2D1_COLOR_F textPrimary;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F ok;
    D2D1_COLOR_F warn;
    D2D1_COLOR_F danger;
    D2D1_COLOR_F divider;
    bool isLight = false;
};

D2D1_COLOR_F MakeColor(uint8_t r, uint8_t g, uint8_t b, float a = 1.0f) {
    return D2D1::ColorF(r / 255.0f, g / 255.0f, b / 255.0f, a);
}

bool ParseHexColor(std::wstring_view str, D2D1_COLOR_F& out) {
    std::wstring s = TrimCopy(str);
    if (!s.empty() && s[0] == L'#') s.erase(0, 1);
    if (s.size() != 6) return false;
    for (wchar_t ch : s) {
        if (!iswxdigit(ch)) return false;
    }
    unsigned int val = wcstoul(s.c_str(), nullptr, 16);
    uint8_t r = (val >> 16) & 0xFF;
    uint8_t g = (val >> 8) & 0xFF;
    uint8_t b = val & 0xFF;
    out = MakeColor(r, g, b, 1.0f);
    return true;
}

bool IsSystemLightTheme() {
    DWORD val = 0;
    DWORD size = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &size) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

D2D1_COLOR_F ReadSystemAccentColor() {
    DWORD abgr = 0;
    DWORD size = sizeof(abgr);
    if (RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\DWM",
            L"AccentColor", RRF_RT_REG_DWORD, nullptr, &abgr, &size) == ERROR_SUCCESS) {
        uint8_t r = abgr & 0xFF;
        uint8_t g = (abgr >> 8) & 0xFF;
        uint8_t b = (abgr >> 16) & 0xFF;
        return MakeColor(r, g, b, 1.0f);
    }
    return MakeColor(56, 189, 248, 1.0f);
}

Palette BuildPalette(const Config& cfg) {
    ThemeMode eff = cfg.theme;
    if (eff == ThemeMode::Auto) {
        eff = IsSystemLightTheme() ? ThemeMode::Frost : ThemeMode::Obsidian;
    }

    float op = cfg.opacityPercent / 100.0f;
    Palette p{};

    switch (eff) {
        case ThemeMode::Catppuccin:
            p.bgTop        = MakeColor(36, 39, 58, op);
            p.bgBottom     = MakeColor(24, 24, 37, std::min(1.0f, op + 0.06f));
            p.border       = MakeColor(180, 190, 254, 0.22f);
            p.specularTop  = MakeColor(205, 214, 244, 0.16f);
            p.cardFill     = MakeColor(205, 214, 244, 0.07f);
            p.cardHover    = MakeColor(205, 214, 244, 0.15f);
            p.textPrimary  = MakeColor(205, 214, 244, 0.98f);
            p.textSecondary= MakeColor(147, 153, 178, 0.90f);
            p.divider      = MakeColor(205, 214, 244, 0.10f);
            p.isLight      = false;
            break;

        case ThemeMode::Midnight:
            p.bgTop        = MakeColor(14, 15, 22, op);
            p.bgBottom     = MakeColor(7, 8, 12, std::min(1.0f, op + 0.07f));
            p.border       = MakeColor(255, 255, 255, 0.14f);
            p.specularTop  = MakeColor(255, 255, 255, 0.12f);
            p.cardFill     = MakeColor(255, 255, 255, 0.06f);
            p.cardHover    = MakeColor(255, 255, 255, 0.15f);
            p.textPrimary  = MakeColor(244, 246, 252, 0.98f);
            p.textSecondary= MakeColor(154, 165, 186, 0.88f);
            p.divider      = MakeColor(255, 255, 255, 0.10f);
            p.isLight      = false;
            break;

        case ThemeMode::Frost:
            p.bgTop        = MakeColor(248, 250, 253, op);
            p.bgBottom     = MakeColor(234, 239, 247, std::min(1.0f, op + 0.06f));
            p.border       = MakeColor(15, 23, 42, 0.14f);
            p.specularTop  = MakeColor(255, 255, 255, 0.80f);
            p.cardFill     = MakeColor(15, 23, 42, 0.05f);
            p.cardHover    = MakeColor(15, 23, 42, 0.11f);
            p.textPrimary  = MakeColor(15, 23, 42, 0.95f);
            p.textSecondary= MakeColor(71, 85, 105, 0.88f);
            p.divider      = MakeColor(15, 23, 42, 0.11f);
            p.isLight      = true;
            break;

        case ThemeMode::Nordic:
            p.bgTop        = MakeColor(28, 35, 48, op);
            p.bgBottom     = MakeColor(19, 24, 35, std::min(1.0f, op + 0.06f));
            p.border       = MakeColor(148, 197, 255, 0.20f);
            p.specularTop  = MakeColor(186, 230, 253, 0.16f);
            p.cardFill     = MakeColor(148, 197, 255, 0.08f);
            p.cardHover    = MakeColor(148, 197, 255, 0.17f);
            p.textPrimary  = MakeColor(236, 243, 252, 0.98f);
            p.textSecondary= MakeColor(152, 174, 204, 0.90f);
            p.divider      = MakeColor(148, 197, 255, 0.14f);
            p.isLight      = false;
            break;

        case ThemeMode::Obsidian:
        default:
            p.bgTop        = MakeColor(26, 30, 42, op);
            p.bgBottom     = MakeColor(16, 18, 26, std::min(1.0f, op + 0.07f));
            p.border       = MakeColor(255, 255, 255, 0.16f);
            p.specularTop  = MakeColor(255, 255, 255, 0.16f);
            p.cardFill     = MakeColor(255, 255, 255, 0.07f);
            p.cardHover    = MakeColor(255, 255, 255, 0.16f);
            p.textPrimary  = MakeColor(244, 247, 252, 0.98f);
            p.textSecondary= MakeColor(162, 172, 194, 0.88f);
            p.divider      = MakeColor(255, 255, 255, 0.11f);
            p.isLight      = false;
            break;
    }

    p.ok     = p.isLight ? MakeColor(16, 155, 92)  : MakeColor(52, 211, 153);
    p.warn   = p.isLight ? MakeColor(217, 119, 6)  : MakeColor(251, 191, 36);
    p.danger = p.isLight ? MakeColor(225, 29, 72)  : MakeColor(251, 113, 133);

    if (ToLowerCopy(TrimCopy(cfg.accentColorStr)) == L"system") {
        p.accent = ReadSystemAccentColor();
    } else if (!ParseHexColor(cfg.accentColorStr, p.accent)) {
        p.accent = MakeColor(56, 189, 248);
    }
    return p;
}

// ============================================================================
// Monitor & DPI Helpers
// ============================================================================
struct MonitorEnumContext {
    int targetIndex;
    int currentIndex;
    HMONITOR result;
};

BOOL CALLBACK EnumMonitorsProc(HMONITOR mon, HDC, LPRECT, LPARAM lParam) {
    auto* ctx = reinterpret_cast<MonitorEnumContext*>(lParam);
    ++ctx->currentIndex;
    if (ctx->currentIndex == ctx->targetIndex) {
        ctx->result = mon;
        return FALSE;
    }
    return TRUE;
}

HMONITOR GetTargetMonitor(int monitorIndex) {
    if (monitorIndex > 0) {
        MonitorEnumContext ctx{monitorIndex, 0, nullptr};
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsProc, reinterpret_cast<LPARAM>(&ctx));
        if (ctx.result) return ctx.result;
    }
    return MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

bool GetMonitorBounds(HMONITOR mon, RECT& rcMonitor, RECT& rcWork) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!mon || !GetMonitorInfoW(mon, &mi)) return false;
    rcMonitor = mi.rcMonitor;
    rcWork = mi.rcWork;
    return true;
}

double GetMonitorScale(HMONITOR mon) {
    UINT dpiX = 96, dpiY = 96;
    if (mon && SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        return dpiX / 96.0;
    }
    return 1.0;
}

// ============================================================================
// Audio Control (WASAPI Endpoint Volume)
// ============================================================================
namespace audio {
struct State {
    int volumePercent = 50;
    bool muted = false;
    bool available = false;
    std::wstring deviceName;
};

State g_state;
std::mutex g_mutex;

bool GetEndpoint(ComPtr<IAudioEndpointVolume>& outVol, std::wstring* outName = nullptr) {
    ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(enumerator.Put()));
    if (FAILED(hr) || !enumerator) return false;

    ComPtr<IMMDevice> dev;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, dev.Put());
    if (FAILED(hr) || !dev) return false;

    if (outName) {
        ComPtr<IPropertyStore> props;
        if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, props.Put())) && props) {
            PROPVARIANT var;
            PropVariantInit(&var);
            if (SUCCEEDED(props->GetValue(PKEY_Device_FriendlyName, &var)) && var.vt == VT_LPWSTR && var.pwszVal) {
                *outName = var.pwszVal;
            }
            PropVariantClear(&var);
        }
    }

    hr = dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
        reinterpret_cast<void**>(outVol.Put()));
    return SUCCEEDED(hr) && outVol;
}

State Refresh() {
    State st;
    ComPtr<IAudioEndpointVolume> vol;
    if (GetEndpoint(vol, &st.deviceName)) {
        float scalar = 0.0f;
        BOOL muted = FALSE;
        if (SUCCEEDED(vol->GetMasterVolumeLevelScalar(&scalar)) &&
            SUCCEEDED(vol->GetMute(&muted))) {
            st.volumePercent = std::clamp(static_cast<int>(std::lround(scalar * 100.0f)), 0, 100);
            st.muted = (muted != FALSE);
            st.available = true;
        }
    }
    std::lock_guard<std::mutex> lk(g_mutex);
    g_state = st;
    return st;
}

State GetCached() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_state;
}

void SetVolumePercent(int pct) {
    pct = std::clamp(pct, 0, 100);
    ComPtr<IAudioEndpointVolume> vol;
    if (GetEndpoint(vol)) {
        vol->SetMasterVolumeLevelScalar(pct / 100.0f, nullptr);
        if (pct > 0) vol->SetMute(FALSE, nullptr);
    }
    Refresh();
}

void StepVolume(int delta) {
    State cur = Refresh();
    if (!cur.available) return;
    SetVolumePercent(cur.volumePercent + delta);
}

void ToggleMute() {
    ComPtr<IAudioEndpointVolume> vol;
    if (GetEndpoint(vol)) {
        BOOL muted = FALSE;
        if (SUCCEEDED(vol->GetMute(&muted))) {
            vol->SetMute(!muted, nullptr);
        }
    }
    Refresh();
}
} // namespace audio

// ============================================================================
// Media Control (WinRT GSMTC on Dedicated MTA Worker Thread)
// ============================================================================
namespace media {
struct State {
    bool active = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    std::vector<uint8_t> coverBytes;
    uint64_t coverRevision = 0;
    double durationSec = 0.0;
    double positionSec = 0.0;
    ULONGLONG positionTick = 0;
};

State g_state;
std::mutex g_mutex;

double GetInterpolatedPositionSec(const State& s) {
    double pos = s.positionSec;
    if (s.playing && s.positionTick > 0) {
        ULONGLONG now = GetTickCount64();
        if (now > s.positionTick) {
            pos += (now - s.positionTick) / 1000.0;
        }
    }
    if (s.durationSec > 0.0) pos = std::clamp(pos, 0.0, s.durationSec);
    return std::max(0.0, pos);
}

enum class Command { None, PlayPause, Next, Previous };
std::atomic<int> g_pendingCmd{0};
HANDLE g_wakeEvent = nullptr;
HANDLE g_thread = nullptr;
std::atomic<bool> g_stop{false};
HWND g_notifyHwnd = nullptr;

State GetCached() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_state;
}

void SendCommand(Command cmd) {
    g_pendingCmd.store(static_cast<int>(cmd));
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

DWORD WINAPI MediaWorkerProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    using namespace winrt::Windows::Media::Control;
    using namespace winrt::Windows::Storage::Streams;

    GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
    try {
        mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
    } catch (...) {
        mgr = nullptr;
    }

    std::wstring lastCoverTrackKey;
    std::vector<uint8_t> cachedBytes;
    uint64_t coverRev = 0;

    auto pollOnce = [&]() {
        State next;
        try {
            if (!mgr) {
                mgr = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            }
            if (mgr) {
                auto session = mgr.GetCurrentSession();
                if (session) {
                    auto pb = session.GetPlaybackInfo();
                    auto status = pb.PlaybackStatus();
                    bool isPlaying = (status == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing);
                    bool isPaused  = (status == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Paused);
                    if (isPlaying || isPaused) {
                        auto props = session.TryGetMediaPropertiesAsync().get();
                        if (props) {
                            next.title = props.Title().c_str();
                            next.artist = props.Artist().c_str();
                            next.album = props.AlbumTitle().c_str();
                            next.playing = isPlaying;
                            next.active = !next.title.empty() || !next.artist.empty();

                            if (next.active) {
                                std::wstring key = next.title + L"\n" + next.artist + L"\n" + next.album;
                                if (key != lastCoverTrackKey) {
                                    lastCoverTrackKey = key;
                                    cachedBytes.clear();
                                    try {
                                        auto thumbRef = props.Thumbnail();
                                        if (thumbRef) {
                                            auto stream = thumbRef.OpenReadAsync().get();
                                            if (stream) {
                                                uint64_t sz64 = stream.Size();
                                                if (sz64 > 0 && sz64 <= 8ULL * 1024ULL * 1024ULL) {
                                                    uint32_t sz = static_cast<uint32_t>(sz64);
                                                    DataReader reader(stream.GetInputStreamAt(0));
                                                    uint32_t loaded = reader.LoadAsync(sz).get();
                                                    if (loaded > 0) {
                                                        cachedBytes.resize(loaded);
                                                        reader.ReadBytes(cachedBytes);
                                                    }
                                                }
                                            }
                                        }
                                    } catch (...) {
                                        cachedBytes.clear();
                                    }
                                    ++coverRev;
                                }
                                next.coverBytes = cachedBytes;
                                next.coverRevision = coverRev;
                            }

                            try {
                                auto tl = session.GetTimelineProperties();
                                if (tl) {
                                    auto start = tl.StartTime();
                                    auto end = tl.EndTime();
                                    auto pos = tl.Position();
                                    double dur = std::chrono::duration<double>(end - start).count();
                                    double cur = std::chrono::duration<double>(pos - start).count();
                                    if (dur > 0.0) {
                                        next.durationSec = dur;
                                        next.positionSec = std::clamp(cur, 0.0, dur);
                                        next.positionTick = GetTickCount64();
                                    }
                                }
                            } catch (...) {}
                        }
                    }
                }
            }
        } catch (...) {}

        if (!next.active) {
            if (!lastCoverTrackKey.empty()) {
                lastCoverTrackKey.clear();
                cachedBytes.clear();
                ++coverRev;
            }
        }

        bool changed = false;
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            if (g_state.active != next.active || g_state.playing != next.playing ||
                g_state.title != next.title || g_state.artist != next.artist ||
                g_state.album != next.album || g_state.coverRevision != next.coverRevision ||
                std::abs(g_state.durationSec - next.durationSec) > 0.5 ||
                std::abs(g_state.positionSec - next.positionSec) > 1.5) {
                g_state = std::move(next);
                changed = true;
            }
        }
        if (changed && g_notifyHwnd && IsWindow(g_notifyHwnd)) {
            PostMessageW(g_notifyHwnd, WM_AETHER_MEDIA_UPDATE, 0, 0);
        }
    };

    auto handleCommand = [&]() {
        int raw = g_pendingCmd.exchange(0);
        if (raw == 0 || !mgr) return;
        try {
            auto session = mgr.GetCurrentSession();
            if (!session) return;
            switch (static_cast<Command>(raw)) {
                case Command::PlayPause: session.TryTogglePlayPauseAsync().get(); break;
                case Command::Next:      session.TrySkipNextAsync().get(); break;
                case Command::Previous:  session.TrySkipPreviousAsync().get(); break;
                default: break;
            }
        } catch (...) {}
        Sleep(120);
        pollOnce();
    };

    while (!g_stop.load()) {
        handleCommand();
        pollOnce();
        WaitForSingleObject(g_wakeEvent, 1200);
    }

    winrt::uninit_apartment();
    return 0;
}

void Start(HWND notifyHwnd) {
    g_notifyHwnd = notifyHwnd;
    g_stop.store(false);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, MediaWorkerProc, nullptr, 0, nullptr);
}

void Stop() {
    g_stop.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, 800);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
}
} // namespace media

// ============================================================================
// System Telemetry (Low-Overhead Background Poller)
// ============================================================================
namespace telemetry {
struct Snapshot {
    int cpuPercent = 0;
    int ramPercent = 0;
    double ramUsedGb = 0.0;
    double ramTotalGb = 0.0;
    int gpuPercent = -1;
    int cpuTempC = -1;
    int gpuTempC = -1;
    double netDownKBps = 0.0;
    double netUpKBps = 0.0;
    int batteryPercent = -1;
    bool batteryCharging = false;
    std::wstring activeAppName = L"Desktop";
    bool activeAppIsDesktop = true;
};

Snapshot g_snap;
std::mutex g_mutex;
HANDLE g_stopEvent = nullptr;
HANDLE g_thread = nullptr;
HWND g_notifyHwnd = nullptr;
std::atomic<bool> g_wantGpu{false};
std::atomic<bool> g_wantTemps{true};

// --- Native GPU Thermal Reader (NVIDIA NvAPI / AMD ADL) ---
int ReadNvidiaGpuTempC() {
    struct NvThermalSensor {
        uint32_t controller;
        int32_t  defaultMinTemp;
        int32_t  defaultMaxTemp;
        int32_t  currentTemp;
        uint32_t target;
    };
    struct NvGpuThermalSettings {
        uint32_t version;
        uint32_t count;
        NvThermalSensor sensor[3];
    };
    using NvQuery_t = void* (*)(unsigned int);
    using NvInit_t = int (*)();
    using NvEnum_t = int (*)(void**, int*);
    using NvTherm_t = int (*)(void*, int, NvGpuThermalSettings*);

    static bool s_tried = false;
    static NvEnum_t s_enum = nullptr;
    static NvTherm_t s_therm = nullptr;
    if (!s_tried) {
        s_tried = true;
        HMODULE hNv = LoadLibraryW(L"nvapi64.dll");
        if (hNv) {
            auto q = reinterpret_cast<NvQuery_t>(GetProcAddress(hNv, "nvapi_QueryInterface"));
            if (q) {
                auto init = reinterpret_cast<NvInit_t>(q(0x0150E828u));
                s_enum = reinterpret_cast<NvEnum_t>(q(0xE5AC921Fu));
                s_therm = reinterpret_cast<NvTherm_t>(q(0xE3640A56u));
                if (!init || init() != 0) {
                    s_enum = nullptr;
                    s_therm = nullptr;
                }
            }
        }
    }
    if (!s_enum || !s_therm) return -1;

    void* handles[64]{};
    int count = 0;
    if (s_enum(handles, &count) != 0 || count <= 0) return -1;

    NvGpuThermalSettings ts{};
    ts.version = (2u << 16) | static_cast<uint32_t>(sizeof(NvGpuThermalSettings));
    if (s_therm(handles[0], 0, &ts) == 0 && ts.count > 0) {
        for (uint32_t i = 0; i < std::min(ts.count, 3u); ++i) {
            if (ts.sensor[i].currentTemp > 0 && ts.sensor[i].currentTemp < 130) {
                return ts.sensor[i].currentTemp;
            }
        }
    }
    return -1;
}

int ReadAmdGpuTempC() {
    struct ADLTemperature {
        int iSize;
        int iTemperature;
    };
    using AdlAlloc_t = void* (__stdcall*)(int);
    using AdlCreate_t = int (*)(AdlAlloc_t, int, void**);
    using AdlNum_t = int (*)(void*, int*);
    using AdlTemp_t = int (*)(void*, int, int, ADLTemperature*);

    static bool s_tried = false;
    static void* s_ctx = nullptr;
    static AdlNum_t s_num = nullptr;
    static AdlTemp_t s_temp = nullptr;
    static AdlAlloc_t s_alloc = [](int sz) -> void* { return malloc(static_cast<size_t>(sz)); };
    if (!s_tried) {
        s_tried = true;
        HMODULE hAdl = LoadLibraryW(L"atiadlxx.dll");
        if (hAdl) {
            auto create = reinterpret_cast<AdlCreate_t>(GetProcAddress(hAdl, "ADL2_Main_Control_Create"));
            s_num = reinterpret_cast<AdlNum_t>(GetProcAddress(hAdl, "ADL2_Adapter_NumberOfAdapters_Get"));
            s_temp = reinterpret_cast<AdlTemp_t>(GetProcAddress(hAdl, "ADL2_Overdrive5_Temperature_Get"));
            if (!create || create(s_alloc, 1, &s_ctx) != 0) s_ctx = nullptr;
        }
    }
    if (!s_ctx || !s_num || !s_temp) return -1;
    int num = 0;
    if (s_num(s_ctx, &num) != 0 || num <= 0) return -1;
    for (int i = 0; i < num; ++i) {
        ADLTemperature t{sizeof(ADLTemperature), 0};
        if (s_temp(s_ctx, i, 0, &t) == 0 && t.iTemperature > 0) {
            int c = t.iTemperature / 1000;
            if (c > 0 && c < 130) return c;
        }
    }
    return -1;
}

int ReadGpuTempC() {
    int nv = ReadNvidiaGpuTempC();
    if (nv > 0) return nv;
    return ReadAmdGpuTempC();
}

// --- CPU Temp Reader (LibreHardwareMonitor/OpenHardwareMonitor WMI + PDH ThermalZone fallback) ---
int ReadCpuTempFromLhmWmi() {
    static const CLSID kCLSID_WbemLocator = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
    static const IID kIID_IWbemLocator = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
    static ULONGLONG s_lastMissTick = 0;
    ULONGLONG now = GetTickCount64();
    if (s_lastMissTick != 0 && (now - s_lastMissTick) < 15000) return -1;

    ComPtr<IWbemLocator> locator;
    if (FAILED(CoCreateInstance(kCLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
            kIID_IWbemLocator, reinterpret_cast<void**>(locator.Put()))) || !locator) {
        s_lastMissTick = now;
        return -1;
    }

    const wchar_t* namespaces[2] = {L"root\\LibreHardwareMonitor", L"root\\OpenHardwareMonitor"};
    for (const wchar_t* nsPath : namespaces) {
        BSTR ns = SysAllocString(nsPath);
        ComPtr<IWbemServices> svc;
        HRESULT hr = locator->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, svc.Put());
        SysFreeString(ns);
        if (FAILED(hr) || !svc) continue;

        CoSetProxyBlanket(svc.Get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
            RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);

        BSTR lang = SysAllocString(L"WQL");
        BSTR query = SysAllocString(L"SELECT Name, Value FROM Sensor WHERE SensorType='Temperature'");
        ComPtr<IEnumWbemClassObject> enumerator;
        hr = svc->ExecQuery(lang, query, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, enumerator.Put());
        SysFreeString(lang);
        SysFreeString(query);
        if (FAILED(hr) || !enumerator) continue;

        int bestTemp = -1;
        int bestRank = 0;
        IWbemClassObject* obj = nullptr;
        ULONG ret = 0;
        while (SUCCEEDED(enumerator->Next(500, 1, &obj, &ret)) && ret && obj) {
            VARIANT vName, vVal;
            VariantInit(&vName);
            VariantInit(&vVal);
            if (SUCCEEDED(obj->Get(L"Name", 0, &vName, nullptr, nullptr)) && vName.vt == VT_BSTR && vName.bstrVal &&
                SUCCEEDED(obj->Get(L"Value", 0, &vVal, nullptr, nullptr))) {
                std::wstring n = ToLowerCopy(vName.bstrVal);
                float fval = 0.0f;
                if (vVal.vt == VT_R4) fval = vVal.fltVal;
                else if (vVal.vt == VT_R8) fval = static_cast<float>(vVal.dblVal);

                if (fval > 5.0f && fval < 125.0f && n.find(L"distance") == std::wstring::npos) {
                    int rank = 0;
                    if (n.find(L"cpu package") != std::wstring::npos || n.find(L"tctl/tdie") != std::wstring::npos) rank = 4;
                    else if (n.find(L"core max") != std::wstring::npos || n.find(L"package") != std::wstring::npos) rank = 3;
                    else if (n.find(L"cpu") != std::wstring::npos || n.find(L"core") != std::wstring::npos) rank = 2;
                    if (rank > bestRank) {
                        bestRank = rank;
                        bestTemp = static_cast<int>(std::lround(fval));
                    }
                }
            }
            VariantClear(&vName);
            VariantClear(&vVal);
            obj->Release();
            obj = nullptr;
        }
        if (bestTemp > 0) {
            s_lastMissTick = 0;
            return bestTemp;
        }
    }

    s_lastMissTick = now;
    return -1;
}

uint64_t FileTimeToU64(const FILETIME& ft) {
    return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

std::wstring GetExeBaseName(DWORD pid) {
    if (!pid) return L"";
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) return L"";
    wchar_t path[MAX_PATH]{};
    DWORD len = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(proc, 0, path, &len) != FALSE;
    CloseHandle(proc);
    if (!ok) return L"";
    std::wstring full(path);
    size_t slash = full.find_last_of(L"\\/");
    if (slash != std::wstring::npos) full.erase(0, slash + 1);
    return full;
}

std::wstring CleanWindowDisplayName(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return L"Desktop";
    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) {
            return L"Desktop";
        }
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring exe = GetExeBaseName(pid);
    if (exe.size() > 4 && _wcsicmp(exe.c_str() + exe.size() - 4, L".exe") == 0) {
        exe.resize(exe.size() - 4);
    }
    if (!exe.empty()) {
        exe[0] = static_cast<wchar_t>(towupper(exe[0]));
        return exe;
    }
    wchar_t title[128]{};
    if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) > 0) {
        return title;
    }
    return L"Desktop";
}

DWORD WINAPI TelemetryWorkerProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    uint64_t prevIdle = 0, prevKernel = 0, prevUser = 0;
    FILETIME ftIdle{}, ftKernel{}, ftUser{};
    if (GetSystemTimes(&ftIdle, &ftKernel, &ftUser)) {
        prevIdle = FileTimeToU64(ftIdle);
        prevKernel = FileTimeToU64(ftKernel);
        prevUser = FileTimeToU64(ftUser);
    }

    DWORD prevInBytes = 0, prevOutBytes = 0;
    ULONGLONG prevNetTick = GetTickCount64();
    bool hasNetBaseline = false;
    std::vector<BYTE> ifBuf(16384);

    PDH_HQUERY gpuQuery = nullptr;
    PDH_HCOUNTER gpuCounter = nullptr;
    bool gpuInitialized = false;

    PDH_HQUERY tzQuery = nullptr;
    PDH_HCOUNTER tzCounter = nullptr;
    bool tzInitialized = false;
    int cachedCpuTemp = -1;
    int cachedGpuTemp = -1;
    int tempDiv = 0;

    while (WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT) {
        Snapshot s;

        // 1. CPU via GetSystemTimes (zero PDH overhead)
        if (GetSystemTimes(&ftIdle, &ftKernel, &ftUser)) {
            uint64_t idle = FileTimeToU64(ftIdle);
            uint64_t kernel = FileTimeToU64(ftKernel);
            uint64_t user = FileTimeToU64(ftUser);
            uint64_t dIdle = idle - prevIdle;
            uint64_t dTotal = (kernel - prevKernel) + (user - prevUser);
            if (dTotal > 0) {
                double busy = 100.0 * (1.0 - static_cast<double>(dIdle) / static_cast<double>(dTotal));
                s.cpuPercent = std::clamp(static_cast<int>(std::lround(busy)), 0, 100);
            }
            prevIdle = idle;
            prevKernel = kernel;
            prevUser = user;
        }

        // 2. RAM via GlobalMemoryStatusEx
        MEMORYSTATUSEX mem{};
        mem.dwLength = sizeof(mem);
        if (GlobalMemoryStatusEx(&mem)) {
            s.ramPercent = static_cast<int>(mem.dwMemoryLoad);
            constexpr double kGB = 1024.0 * 1024.0 * 1024.0;
            s.ramTotalGb = mem.ullTotalPhys / kGB;
            s.ramUsedGb = (mem.ullTotalPhys - mem.ullAvailPhys) / kGB;
        }

        // 3. Optional GPU via PDH (runs only on background thread when enabled)
        if (g_wantGpu.load()) {
            if (!gpuInitialized) {
                gpuInitialized = true;
                if (PdhOpenQueryW(nullptr, 0, &gpuQuery) == ERROR_SUCCESS) {
                    if (PdhAddEnglishCounterW(gpuQuery, L"\\GPU Engine(*)\\Utilization Percentage", 0, &gpuCounter) != ERROR_SUCCESS) {
                        PdhCloseQuery(gpuQuery);
                        gpuQuery = nullptr;
                        gpuCounter = nullptr;
                    } else {
                        PdhCollectQueryData(gpuQuery);
                    }
                }
            }
            if (gpuQuery && gpuCounter && PdhCollectQueryData(gpuQuery) == ERROR_SUCCESS) {
                DWORD bufSize = 0, itemCount = 0;
                PDH_STATUS st = PdhGetFormattedCounterArrayW(gpuCounter, PDH_FMT_DOUBLE, &bufSize, &itemCount, nullptr);
                if (st == static_cast<PDH_STATUS>(PDH_MORE_DATA) && bufSize > 0) {
                    std::vector<BYTE> buf(bufSize);
                    auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buf.data());
                    if (PdhGetFormattedCounterArrayW(gpuCounter, PDH_FMT_DOUBLE, &bufSize, &itemCount, items) == ERROR_SUCCESS) {
                        double maxEng = 0.0;
                        for (DWORD i = 0; i < itemCount; ++i) {
                            if (items[i].FmtValue.CStatus == ERROR_SUCCESS) {
                                maxEng = std::max(maxEng, items[i].FmtValue.doubleValue);
                            }
                        }
                        s.gpuPercent = std::clamp(static_cast<int>(std::lround(maxEng)), 0, 100);
                    }
                }
            }
        } else if (gpuQuery) {
            PdhCloseQuery(gpuQuery);
            gpuQuery = nullptr;
            gpuCounter = nullptr;
            gpuInitialized = false;
        }

        // 4. Network byte rate via GetIfTable (Ethernet / Wi-Fi active interfaces)
        DWORD ifSize = static_cast<DWORD>(ifBuf.size());
        DWORD ifRet = GetIfTable(reinterpret_cast<PMIB_IFTABLE>(ifBuf.data()), &ifSize, FALSE);
        if (ifRet == ERROR_INSUFFICIENT_BUFFER) {
            ifBuf.resize(ifSize);
            ifRet = GetIfTable(reinterpret_cast<PMIB_IFTABLE>(ifBuf.data()), &ifSize, FALSE);
        }
        if (ifRet == NO_ERROR) {
            auto* ifTable = reinterpret_cast<PMIB_IFTABLE>(ifBuf.data());
            DWORD totalIn = 0, totalOut = 0;
            for (DWORD i = 0; i < ifTable->dwNumEntries; ++i) {
                const MIB_IFROW& row = ifTable->table[i];
                if (row.dwType != IF_TYPE_ETHERNET_CSMACD && row.dwType != IF_TYPE_IEEE80211) continue;
                if (row.dwOperStatus != IF_OPER_STATUS_OPERATIONAL &&
                    row.dwOperStatus != IF_OPER_STATUS_CONNECTED) continue;
                if (row.dwSpeed == 0) continue;
                totalIn += row.dwInOctets;
                totalOut += row.dwOutOctets;
            }

            ULONGLONG now = GetTickCount64();
            if (hasNetBaseline && now > prevNetTick) {
                double dt = (now - prevNetTick) / 1000.0;
                DWORD dIn = totalIn - prevInBytes;
                DWORD dOut = totalOut - prevOutBytes;
                s.netDownKBps = (dIn / 1024.0) / dt;
                s.netUpKBps = (dOut / 1024.0) / dt;
            }
            prevInBytes = totalIn;
            prevOutBytes = totalOut;
            prevNetTick = now;
            hasNetBaseline = true;
        }

        // 5. Battery
        SYSTEM_POWER_STATUS sps{};
        if (GetSystemPowerStatus(&sps) && sps.BatteryFlag != 128 && sps.BatteryFlag != 255 &&
            sps.BatteryLifePercent <= 100) {
            s.batteryPercent = sps.BatteryLifePercent;
            s.batteryCharging = (sps.ACLineStatus == 1);
        }

        // 6. Hardware temperatures (every 2s when enabled)
        if (g_wantTemps.load()) {
            if ((tempDiv++ % 2) == 0) {
                cachedGpuTemp = ReadGpuTempC();
                int lhmCpu = ReadCpuTempFromLhmWmi();
                if (lhmCpu > 0) {
                    cachedCpuTemp = lhmCpu;
                } else {
                    if (!tzInitialized) {
                        tzInitialized = true;
                        if (PdhOpenQueryW(nullptr, 0, &tzQuery) == ERROR_SUCCESS) {
                            if (PdhAddEnglishCounterW(tzQuery, L"\\Thermal Zone Information(*)\\Temperature", 0, &tzCounter) != ERROR_SUCCESS) {
                                PdhCloseQuery(tzQuery);
                                tzQuery = nullptr;
                                tzCounter = nullptr;
                            }
                        }
                    }
                    int pdhTemp = -1;
                    if (tzQuery && tzCounter && PdhCollectQueryData(tzQuery) == ERROR_SUCCESS) {
                        DWORD bufSize = 0, itemCount = 0;
                        if (PdhGetFormattedCounterArrayW(tzCounter, PDH_FMT_DOUBLE, &bufSize, &itemCount, nullptr) == static_cast<PDH_STATUS>(PDH_MORE_DATA) && bufSize > 0) {
                            std::vector<BYTE> buf(bufSize);
                            auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buf.data());
                            if (PdhGetFormattedCounterArrayW(tzCounter, PDH_FMT_DOUBLE, &bufSize, &itemCount, items) == ERROR_SUCCESS) {
                                for (DWORD i = 0; i < itemCount; ++i) {
                                    if (items[i].FmtValue.CStatus == ERROR_SUCCESS) {
                                        double v = items[i].FmtValue.doubleValue;
                                        if (v > 200.0) v -= 273.15;
                                        int c = static_cast<int>(std::lround(v));
                                        if (c >= 15 && c <= 120) pdhTemp = std::max(pdhTemp, c);
                                    }
                                }
                            }
                        }
                    }
                    cachedCpuTemp = pdhTemp;
                }
            }
            s.cpuTempC = cachedCpuTemp;
            s.gpuTempC = cachedGpuTemp;
        }

        // 7. Audio sync
        audio::Refresh();

        {
            std::lock_guard<std::mutex> lk(g_mutex);
            s.activeAppName = g_snap.activeAppName;
            s.activeAppIsDesktop = g_snap.activeAppIsDesktop;
            g_snap = std::move(s);
        }

        if (g_notifyHwnd && IsWindow(g_notifyHwnd)) {
            PostMessageW(g_notifyHwnd, WM_AETHER_TELEM_UPDATE, 0, 0);
        }
    }

    if (tzQuery) PdhCloseQuery(tzQuery);
    if (gpuQuery) PdhCloseQuery(gpuQuery);
    CoUninitialize();
    return 0;
}

void UpdateActiveApp(HWND fg, HWND selfBar, HWND selfFlyout) {
    if (!fg || fg == selfBar || fg == selfFlyout) return;
    std::wstring name = CleanWindowDisplayName(fg);
    bool isDesk = (name == L"Desktop");
    std::lock_guard<std::mutex> lk(g_mutex);
    g_snap.activeAppName = std::move(name);
    g_snap.activeAppIsDesktop = isDesk;
}

Snapshot GetSnapshot() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_snap;
}

void Start(HWND notifyHwnd, bool wantGpu, bool wantTemps) {
    g_notifyHwnd = notifyHwnd;
    g_wantGpu.store(wantGpu);
    g_wantTemps.store(wantTemps);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, TelemetryWorkerProc, nullptr, 0, nullptr);
}

void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, 800);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
} // namespace telemetry

inline std::wstring FormatTemp(double tempC, bool useFahrenheit, bool showUnit = true) {
    double val = useFahrenheit ? (tempC * 9.0 / 5.0 + 32.0) : tempC;
    int rounded = static_cast<int>(std::lround(val));
    if (!showUnit) return std::to_wstring(rounded) + L"\u00B0";
    return std::to_wstring(rounded) + (useFahrenheit ? L"\u00B0F" : L"\u00B0C");
}

// ============================================================================
// Weather Engine (WinHTTP + Open-Meteo / ipwho.is, 0 API keys required)
// ============================================================================
namespace weather {
struct WeatherSnapshot {
    bool hasData = false;
    bool isLoading = false;
    bool hasError = false;
    std::wstring queryCity = L"auto";
    std::wstring cityDisplay = L"Locating\u2026";
    std::wstring conditionText;
    std::wstring errorText;
    std::wstring updatedTimeStr;
    int wmoCode = 0;
    bool isDay = true;
    double tempC = 0.0;
    double feelsLikeC = 0.0;
    int humidityPct = 0;
    double windKmh = 0.0;
};

static std::mutex g_mutex;
static WeatherSnapshot g_snap;
static HWND g_notifyHwnd = nullptr;
static HANDLE g_thread = nullptr;
static HANDLE g_wakeEvent = nullptr;
static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_enabled{false};
static std::atomic<bool> g_forceRefresh{false};
static std::wstring g_targetCity = L"auto";

inline std::wstring Utf8ToWide(std::string_view s) {
    if (s.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (len <= 0) return {};
    std::wstring out(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), len);
    return out;
}

inline std::string WideToUtf8(std::wstring_view s) {
    if (s.empty()) return {};
    int len = WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return {};
    std::string out(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), len, nullptr, nullptr);
    return out;
}

inline std::wstring UrlEncodeUtf8(std::wstring_view s) {
    std::string utf8 = WideToUtf8(s);
    std::wstring out;
    out.reserve(utf8.size() * 2);
    static constexpr wchar_t kHex[] = L"0123456789ABCDEF";
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<wchar_t>(c));
        } else if (c == ' ') {
            out.push_back(L'+');
        } else {
            out.push_back(L'%');
            out.push_back(kHex[(c >> 4) & 0xF]);
            out.push_back(kHex[c & 0xF]);
        }
    }
    return out;
}

inline std::wstring DescribeWmoCode(int code) {
    switch (code) {
    case 0: return L"Clear Sky";
    case 1: return L"Mainly Clear";
    case 2: return L"Partly Cloudy";
    case 3: return L"Overcast";
    case 45:
    case 48: return L"Fog";
    case 51:
    case 53:
    case 55: return L"Drizzle";
    case 56:
    case 57: return L"Freezing Drizzle";
    case 61: return L"Light Rain";
    case 63: return L"Rain";
    case 65: return L"Heavy Rain";
    case 66:
    case 67: return L"Freezing Rain";
    case 71:
    case 73:
    case 75:
    case 77: return L"Snow";
    case 80:
    case 81:
    case 82: return L"Rain Showers";
    case 85:
    case 86: return L"Snow Showers";
    case 95:
    case 96:
    case 99: return L"Thunderstorm";
    default: return L"Cloudy";
    }
}

inline std::string HttpGetUtf8(const std::wstring& url) {
    const WH_URL_CONTENT* content = Wh_GetUrlContent(url.c_str(), nullptr);
    if (!content) return {};

    std::string body;
    if (content->statusCode == 200 && content->data && content->length > 0 &&
        content->length <= 512 * 1024) {
        body.assign(content->data, content->length);
    }
    Wh_FreeUrlContent(content);
    return body;
}

inline bool TryParseJson(const std::string& utf8, winrt::Windows::Data::Json::JsonObject& outObj) {
    if (utf8.empty()) return false;
    return winrt::Windows::Data::Json::JsonObject::TryParse(Utf8ToWide(utf8), outObj);
}

inline bool ResolveAutoLocation(double& lat, double& lon, std::wstring& cityDisplay) {
    winrt::Windows::Data::Json::JsonObject root(nullptr);
    if (!TryParseJson(HttpGetUtf8(L"https://ipwho.is/"), root)) return false;
    if (!root.GetNamedBoolean(L"success", false)) return false;
    lat = root.GetNamedNumber(L"latitude", 0.0);
    lon = root.GetNamedNumber(L"longitude", 0.0);
    if (lat == 0.0 && lon == 0.0) return false;
    std::wstring city = std::wstring(root.GetNamedString(L"city", L""));
    std::wstring cc = std::wstring(root.GetNamedString(L"country_code", L""));
    if (!city.empty() && !cc.empty()) cityDisplay = city + L", " + cc;
    else if (!city.empty()) cityDisplay = city;
    else cityDisplay = L"Local Weather";
    return true;
}

inline bool ResolveNamedCity(const std::wstring& query, double& lat, double& lon, std::wstring& cityDisplay) {
    auto tryQuery = [&](const std::wstring& q) -> bool {
        if (q.empty()) return false;
        std::wstring url = L"https://geocoding-api.open-meteo.com/v1/search?name=" +
                           UrlEncodeUtf8(q) + L"&count=1&language=en&format=json";
        winrt::Windows::Data::Json::JsonObject root(nullptr);
        if (!TryParseJson(HttpGetUtf8(url), root)) return false;
        if (!root.HasKey(L"results")) return false;
        auto arr = root.GetNamedArray(L"results");
        if (arr.Size() == 0) return false;
        auto item = arr.GetObjectAt(0);
        lat = item.GetNamedNumber(L"latitude", 0.0);
        lon = item.GetNamedNumber(L"longitude", 0.0);
        std::wstring name = std::wstring(item.GetNamedString(L"name", q));
        std::wstring cc = std::wstring(item.GetNamedString(L"country_code", L""));
        cityDisplay = cc.empty() ? name : (name + L", " + cc);
        return true;
    };

    if (tryQuery(query)) return true;
    size_t comma = query.find(L',');
    if (comma != std::wstring::npos) {
        std::wstring shortQ = TrimCopy(std::wstring_view(query).substr(0, comma));
        if (!shortQ.empty() && tryQuery(shortQ)) return true;
    }
    return false;
}

inline bool FetchForecast(double lat, double lon, WeatherSnapshot& snap) {
    wchar_t urlBuf[512]{};
    swprintf_s(urlBuf,
               L"https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
               L"&current=temperature_2m,relative_humidity_2m,apparent_temperature,is_day,weather_code,wind_speed_10m"
               L"&wind_speed_unit=kmh&timezone=auto",
               lat, lon);
    winrt::Windows::Data::Json::JsonObject root(nullptr);
    if (!TryParseJson(HttpGetUtf8(urlBuf), root)) return false;
    if (!root.HasKey(L"current")) return false;
    auto cur = root.GetNamedObject(L"current");
    snap.tempC = cur.GetNamedNumber(L"temperature_2m", 0.0);
    snap.feelsLikeC = cur.GetNamedNumber(L"apparent_temperature", snap.tempC);
    snap.humidityPct = static_cast<int>(std::lround(cur.GetNamedNumber(L"relative_humidity_2m", 0.0)));
    snap.windKmh = cur.GetNamedNumber(L"wind_speed_10m", 0.0);
    snap.wmoCode = static_cast<int>(std::lround(cur.GetNamedNumber(L"weather_code", 0.0)));
    snap.isDay = (static_cast<int>(std::lround(cur.GetNamedNumber(L"is_day", 1.0))) != 0);
    snap.conditionText = DescribeWmoCode(snap.wmoCode);

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t tbuf[32]{};
    swprintf_s(tbuf, L"%02u:%02u", st.wHour, st.wMinute);
    snap.updatedTimeStr = tbuf;
    snap.hasData = true;
    snap.hasError = false;
    snap.errorText.clear();
    return true;
}

inline DWORD WINAPI WeatherWorkerProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    std::wstring cachedQuery;
    double cachedLat = 0.0;
    double cachedLon = 0.0;
    std::wstring cachedDisplay;
    bool hasCachedCoords = false;
    ULONGLONG lastFetchTick = 0;

    while (!g_stop.load()) {
        bool enabled = g_enabled.load();
        std::wstring city;
        {
            std::lock_guard<std::mutex> lk(g_mutex);
            city = g_targetCity;
        }
        std::wstring normCity = ToLowerCopy(TrimCopy(city));
        if (normCity.empty()) normCity = L"auto";

        ULONGLONG now = GetTickCount64();
        bool cityChanged = (normCity != cachedQuery);
        bool force = g_forceRefresh.exchange(false);
        bool due = enabled && (!hasCachedCoords || cityChanged || force || (now - lastFetchTick) >= 900000ULL);

        if (due) {
            {
                std::lock_guard<std::mutex> lk(g_mutex);
                g_snap.isLoading = true;
                g_snap.queryCity = normCity;
                if (cityChanged) {
                    g_snap.hasError = false;
                    g_snap.errorText.clear();
                    if (normCity != L"auto") g_snap.cityDisplay = TrimCopy(city);
                    else g_snap.cityDisplay = L"Locating\u2026";
                }
            }
            if (g_notifyHwnd) PostMessageW(g_notifyHwnd, WM_AETHER_WEATHER_UPDATE, 0, 0);

            if (cityChanged || !hasCachedCoords) {
                hasCachedCoords = false;
                double lat = 0.0, lon = 0.0;
                std::wstring disp;
                bool okLoc = (normCity == L"auto")
                                 ? ResolveAutoLocation(lat, lon, disp)
                                 : ResolveNamedCity(TrimCopy(city), lat, lon, disp);
                if (okLoc) {
                    cachedQuery = normCity;
                    cachedLat = lat;
                    cachedLon = lon;
                    cachedDisplay = disp;
                    hasCachedCoords = true;
                } else {
                    std::lock_guard<std::mutex> lk(g_mutex);
                    g_snap.isLoading = false;
                    g_snap.hasError = true;
                    g_snap.errorText = (normCity == L"auto") ? L"Location lookup failed" : L"City not found";
                    lastFetchTick = GetTickCount64() - 840000ULL; // Retry in ~60s on failure
                }
            }

            if (hasCachedCoords && !g_stop.load()) {
                WeatherSnapshot next;
                {
                    std::lock_guard<std::mutex> lk(g_mutex);
                    next = g_snap;
                }
                next.queryCity = normCity;
                next.cityDisplay = cachedDisplay;
                next.isLoading = false;
                if (FetchForecast(cachedLat, cachedLon, next)) {
                    std::lock_guard<std::mutex> lk(g_mutex);
                    g_snap = std::move(next);
                    lastFetchTick = GetTickCount64();
                } else {
                    std::lock_guard<std::mutex> lk(g_mutex);
                    g_snap.isLoading = false;
                    g_snap.hasError = true;
                    g_snap.errorText = L"Weather fetch failed";
                    lastFetchTick = GetTickCount64() - 840000ULL;
                }
            }

            if (g_notifyHwnd) PostMessageW(g_notifyHwnd, WM_AETHER_WEATHER_UPDATE, 0, 0);
        }

        DWORD waitMs = enabled ? 30000 : 60000;
        if (g_wakeEvent) WaitForSingleObject(g_wakeEvent, waitMs);
        else Sleep(waitMs);
    }

    winrt::uninit_apartment();
    return 0;
}

inline WeatherSnapshot GetCached() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_snap;
}

inline void SetConfig(bool enabled, const std::wstring& city) {
    std::wstring trimmed = TrimCopy(city);
    if (trimmed.empty()) trimmed = L"auto";
    bool changed = (g_enabled.exchange(enabled) != enabled);
    {
        std::lock_guard<std::mutex> lk(g_mutex);
        if (ToLowerCopy(g_targetCity) != ToLowerCopy(trimmed)) {
            g_targetCity = trimmed;
            changed = true;
        }
    }
    if (changed && g_wakeEvent) SetEvent(g_wakeEvent);
}

inline void TriggerRefresh() {
    g_forceRefresh.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

inline void Start(HWND notifyHwnd, bool enabled, const std::wstring& city) {
    g_notifyHwnd = notifyHwnd;
    g_stop.store(false);
    g_wakeEvent = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    SetConfig(enabled, city);
    g_thread = CreateThread(nullptr, 0, WeatherWorkerProc, nullptr, 0, nullptr);
}

inline void Stop() {
    g_stop.store(true);
    if (g_wakeEvent) SetEvent(g_wakeEvent);
    if (g_thread) {
        WaitForSingleObject(g_thread, 1200);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
}
} // namespace weather

// ============================================================================
// FSE Game Shield (Alt-Tab Safe Work-Area & Fullscreen Session Engine)
// ============================================================================
namespace gameshield {
struct TrackedGame {
    HWND hwnd = nullptr;
    std::wstring exeName;
    ULONGLONG nonFullscreenSinceTick = 0;
    bool fromWatchlist = false;
};

struct ShieldState {
    bool isAltTabActive = false;
    bool isGameForeground = false;
    bool isGameSessionAlive = false;
    bool isMaximizedDesktopForeground = false;
    bool appBarCurrentlyRegistered = false;
    std::wstring activeGameExe;
};

std::vector<TrackedGame> g_tracked;
ShieldState g_state;
std::mutex g_mutex;

bool IsShellClass(const wchar_t* cls) {
    return _wcsicmp(cls, L"Progman") == 0 ||
           _wcsicmp(cls, L"WorkerW") == 0 ||
           _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
           _wcsicmp(cls, L"LogonUI") == 0 ||
           _wcsicmp(cls, L"LockApp") == 0;
}

bool IsAltTabSurface(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    wchar_t cls[128]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
    return _wcsicmp(cls, L"TaskSwitcherWnd") == 0 ||
           _wcsicmp(cls, L"MultitaskingViewFrame") == 0 ||
           _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
           _wcsicmp(cls, L"ForegroundStaging") == 0;
}

bool IsSystemUiProcess(const std::wstring& exeLower) {
    return exeLower == L"logonui.exe" ||
           exeLower == L"lockapp.exe" ||
           exeLower == L"winlogon.exe" ||
           exeLower == L"searchhost.exe" ||
           exeLower == L"startmenuexperiencehost.exe" ||
           exeLower == L"shellexperiencehost.exe" ||
           exeLower == L"explorer.exe";
}

RECT GetBestWindowRect(HWND hwnd) {
    RECT r{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r)))) {
        GetWindowRect(hwnd, &r);
    }
    return r;
}

bool IsWindowCoveringMonitor(HWND hwnd, HMONITOR mon) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;

    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return false;

    RECT r = GetBestWindowRect(hwnd);
    constexpr LONG kTol = 4;
    bool covers = (r.left   <= rcMon.left   + kTol &&
                   r.top    <= rcMon.top    + kTol &&
                   r.right  >= rcMon.right  - kTol &&
                   r.bottom >= rcMon.bottom - kTol);
    if (!covers) return false;

    // A normal maximized desktop window (e.g. browser when Windows taskbar is auto-hidden)
    // has WS_CAPTION and IsZoomed() == TRUE. Real fullscreen / borderless games either
    // drop WS_CAPTION or are not zoomed standard titlebar windows.
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (IsZoomed(hwnd) && ((style & WS_CAPTION) == WS_CAPTION)) {
        return false;
    }
    return true;
}

bool IsMaximizedDesktopWindow(HWND hwnd, HMONITOR mon) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return false;
    wchar_t cls[128]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) && IsShellClass(cls)) return false;
    if (MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST) != mon) return false;
    if (IsZoomed(hwnd)) return true;

    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return false;
    RECT r = GetBestWindowRect(hwnd);
    return (r.top <= rcWork.top + 8 && (r.right - r.left) >= (rcMon.right - rcMon.left) * 0.75);
}

bool MatchesWatchlist(const std::wstring& exeLower, const Config& cfg) {
    return !exeLower.empty() && cfg.gameProcesses.find(exeLower) != cfg.gameProcesses.end();
}

void ApplyAppBarState(HWND barHwnd, bool wantReserved, int heightPx, HMONITOR mon) {
    std::lock_guard<std::mutex> lk(g_mutex);
    if (!barHwnd || !IsWindow(barHwnd)) return;

    if (!wantReserved) {
        if (g_state.appBarCurrentlyRegistered) {
            APPBARDATA abd{};
            abd.cbSize = sizeof(abd);
            abd.hWnd = barHwnd;
            SHAppBarMessage(ABM_REMOVE, &abd);
            g_state.appBarCurrentlyRegistered = false;
        }
        return;
    }

    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;

    if (!g_state.appBarCurrentlyRegistered) {
        APPBARDATA abd{};
        abd.cbSize = sizeof(abd);
        abd.hWnd = barHwnd;
        abd.uCallbackMessage = WM_AETHER_APPBAR;
        if (SHAppBarMessage(ABM_NEW, &abd)) {
            g_state.appBarCurrentlyRegistered = true;
        }
    }

    if (g_state.appBarCurrentlyRegistered) {
        // Only issue ABM_SETPOS if top work area is not already reserved to heightPx
        LONG currentTopReserve = rcWork.top - rcMon.top;
        if (currentTopReserve != heightPx) {
            APPBARDATA abd{};
            abd.cbSize = sizeof(abd);
            abd.hWnd = barHwnd;
            abd.uEdge = ABE_TOP;
            abd.rc = rcMon;
            abd.rc.bottom = rcMon.top + heightPx;
            SHAppBarMessage(ABM_QUERYPOS, &abd);
            abd.rc.bottom = abd.rc.top + heightPx;
            SHAppBarMessage(ABM_SETPOS, &abd);
        }
    }
}

ShieldState Evaluate(HWND barHwnd, HWND flyoutHwnd, HWND settingsHwnd, HWND musicHwnd, HWND weatherHwnd, HMONITOR targetMon, int barReservedPx, const Config& cfg) {
    HWND fg = GetForegroundWindow();

    if (IsAltTabSurface(fg)) {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_state.isAltTabActive = true;
        return g_state;
    }

    ULONGLONG now = GetTickCount64();

    // Check D3D exclusive fullscreen / presentation mode notification state
    bool qunsFullscreen = false;
    QUERY_USER_NOTIFICATION_STATE qns = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&qns))) {
        if (qns == QUNS_RUNNING_D3D_FULL_SCREEN || qns == QUNS_PRESENTATION_MODE) {
            qunsFullscreen = true;
        }
    }

    bool fgOnTargetMon = (fg && MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) == targetMon);
    bool fgIsOwn = (fg && (fg == barHwnd || fg == flyoutHwnd || fg == settingsHwnd || fg == musicHwnd || fg == weatherHwnd));

    std::wstring fgExeLower;
    bool fgIsShell = false;
    if (fg && !fgIsOwn) {
        wchar_t cls[128]{};
        if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) && IsShellClass(cls)) {
            fgIsShell = true;
        } else {
            DWORD pid = 0;
            GetWindowThreadProcessId(fg, &pid);
            fgExeLower = ToLowerCopy(telemetry::GetExeBaseName(pid));
            if (IsSystemUiProcess(fgExeLower)) {
                fgIsShell = true;
            }
        }
    }

    bool fgWatchlist = (!fgIsOwn && !fgIsShell && MatchesWatchlist(fgExeLower, cfg));
    bool fgCovers = (!fgIsOwn && !fgIsShell && fgOnTargetMon && IsWindowCoveringMonitor(fg, targetMon));
    bool fgFullscreen = (!fgIsOwn && !fgIsShell && (fgCovers || (qunsFullscreen && fgOnTargetMon)));

    {
        std::lock_guard<std::mutex> lk(g_mutex);
        g_state.isAltTabActive = false;

        // Prune dead windows or windows that cleanly left fullscreen into small windowed mode
        for (size_t i = 0; i < g_tracked.size();) {
            TrackedGame& tg = g_tracked[i];
            if (!IsWindow(tg.hwnd)) {
                g_tracked.erase(g_tracked.begin() + i);
                continue;
            }
            // If minimized (e.g. Alt-Tabbed!) or in watchlist, NEVER prune!
            if (IsIconic(tg.hwnd) || tg.fromWatchlist) {
                tg.nonFullscreenSinceTick = 0;
                ++i;
                continue;
            }
            // If it is visible, not minimized, and no longer covering the monitor for >1.5s, release it
            if (IsWindowVisible(tg.hwnd) && !IsWindowCoveringMonitor(tg.hwnd, targetMon)) {
                if (tg.nonFullscreenSinceTick == 0) {
                    tg.nonFullscreenSinceTick = now;
                } else if (now - tg.nonFullscreenSinceTick > 1500) {
                    g_tracked.erase(g_tracked.begin() + i);
                    continue;
                }
            } else {
                tg.nonFullscreenSinceTick = 0;
            }
            ++i;
        }

        // Track new fullscreen / game window
        if (fg && !fgIsOwn && !fgIsShell && (fgFullscreen || fgWatchlist)) {
            auto it = std::find_if(g_tracked.begin(), g_tracked.end(),
                [fg](const TrackedGame& t) { return t.hwnd == fg; });
            if (it == g_tracked.end()) {
                TrackedGame tg;
                tg.hwnd = fg;
                tg.exeName = fgExeLower.empty() ? L"game" : fgExeLower;
                tg.fromWatchlist = fgWatchlist;
                g_tracked.push_back(std::move(tg));
            } else {
                it->nonFullscreenSinceTick = 0;
                it->fromWatchlist = it->fromWatchlist || fgWatchlist;
            }
        }

        bool fgIsTracked = std::any_of(g_tracked.begin(), g_tracked.end(),
            [fg](const TrackedGame& t) { return t.hwnd == fg; });

        g_state.isGameSessionAlive = !g_tracked.empty();
        g_state.isGameForeground = fgFullscreen ||
                                   (fgIsTracked && fgOnTargetMon) ||
                                   (fgWatchlist && fgOnTargetMon && !IsIconic(fg));
        g_state.activeGameExe = g_tracked.empty() ? L"" : g_tracked.front().exeName;
        g_state.isMaximizedDesktopForeground =
            (!g_state.isGameForeground && !fgIsOwn && !fgIsShell && IsMaximizedDesktopWindow(fg, targetMon));
    }

    // Enforce Screen Space Mode safely:
    // - Overlay: NEVER register AppBar.
    // - SmartAppBar: ONLY reserve if NO game session is alive (even Alt-Tabbed!).
    bool wantReserve = (cfg.screenSpaceMode == ScreenSpaceMode::SmartAppBar) && !g_state.isGameSessionAlive;
    ApplyAppBarState(barHwnd, wantReserve, barReservedPx, targetMon);

    std::lock_guard<std::mutex> lk(g_mutex);
    return g_state;
}

ShieldState GetState() {
    std::lock_guard<std::mutex> lk(g_mutex);
    return g_state;
}
} // namespace gameshield

// ============================================================================
// Direct2D + DirectWrite Layered Surface & Vector Primitives
// ============================================================================
namespace gfx {
ComPtr<IWICImagingFactory> g_wicFactory;

bool DecodeCoverToWicBitmap(const std::vector<uint8_t>& bytes, ComPtr<IWICBitmap>& outBmp) {
    outBmp.Reset();
    if (bytes.empty()) return false;
    if (!g_wicFactory) {
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                __uuidof(IWICImagingFactory), reinterpret_cast<void**>(g_wicFactory.Put()))) || !g_wicFactory) {
            return false;
        }
    }
    ComPtr<IWICStream> stream;
    if (FAILED(g_wicFactory->CreateStream(stream.Put())) || !stream) return false;
    if (FAILED(stream->InitializeFromMemory(const_cast<BYTE*>(bytes.data()),
            static_cast<DWORD>(bytes.size())))) return false;

    ComPtr<IWICBitmapDecoder> decoder;
    if (FAILED(g_wicFactory->CreateDecoderFromStream(stream.Get(), nullptr,
            WICDecodeMetadataCacheOnDemand, decoder.Put())) || !decoder) return false;

    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, frame.Put())) || !frame) return false;

    ComPtr<IWICFormatConverter> converter;
    if (FAILED(g_wicFactory->CreateFormatConverter(converter.Put())) || !converter) return false;
    if (FAILED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) return false;

    return SUCCEEDED(g_wicFactory->CreateBitmapFromSource(converter.Get(),
        WICBitmapCacheOnLoad, outBmp.Put())) && outBmp;
}

struct LayeredSurface {
    ComPtr<ID2D1Factory> d2dFactory;
    ComPtr<IDWriteFactory> dwriteFactory;
    ComPtr<ID2D1DCRenderTarget> dcTarget;
    ComPtr<ID2D1Bitmap> cachedCoverBmp;
    uint64_t cachedCoverRev = 0;
    HDC memDC = nullptr;
    HBITMAP dib = nullptr;
    HBITMAP oldBmp = nullptr;
    int widthPx = 0;
    int heightPx = 0;

    bool Init() {
        if (!d2dFactory) {
            if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                    __uuidof(ID2D1Factory), nullptr, reinterpret_cast<void**>(d2dFactory.Put())))) {
                return false;
            }
        }
        if (!dwriteFactory) {
            if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                    __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(dwriteFactory.Put())))) {
                return false;
            }
        }
        return EnsureTarget();
    }

    bool EnsureTarget() {
        if (dcTarget) return true;
        cachedCoverBmp.Reset();
        cachedCoverRev = 0;
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f, D2D1_RENDER_TARGET_USAGE_NONE, D2D1_FEATURE_LEVEL_DEFAULT);
        return SUCCEEDED(d2dFactory->CreateDCRenderTarget(&props, dcTarget.Put())) && dcTarget;
    }

    ID2D1Bitmap* GetCoverBitmap(uint64_t rev, const std::vector<uint8_t>& bytes) {
        if (!dcTarget) return nullptr;
        if (cachedCoverRev != rev) {
            cachedCoverBmp.Reset();
            cachedCoverRev = rev;
            if (!bytes.empty()) {
                ComPtr<IWICBitmap> wic;
                if (DecodeCoverToWicBitmap(bytes, wic) && wic) {
                    dcTarget->CreateBitmapFromWicBitmap(wic.Get(), nullptr, cachedCoverBmp.Put());
                }
            }
        }
        return cachedCoverBmp.Get();
    }

    bool Resize(int wPx, int hPx) {
        if (wPx <= 0 || hPx <= 0) return false;
        if (memDC && dib && wPx == widthPx && hPx == heightPx) return true;

        DestroyBitmap();
        if (!memDC) memDC = CreateCompatibleDC(nullptr);
        if (!memDC) return false;

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = wPx;
        bmi.bmiHeader.biHeight = -hPx; // top-down
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        dib = CreateDIBSection(memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib) return false;
        oldBmp = static_cast<HBITMAP>(SelectObject(memDC, dib));
        widthPx = wPx;
        heightPx = hPx;
        return true;
    }

    void DestroyBitmap() {
        if (memDC && oldBmp) {
            SelectObject(memDC, oldBmp);
            oldBmp = nullptr;
        }
        if (dib) {
            DeleteObject(dib);
            dib = nullptr;
        }
        widthPx = 0;
        heightPx = 0;
    }

    void Cleanup() {
        cachedCoverBmp.Reset();
        cachedCoverRev = 0;
        dcTarget.Reset();
        DestroyBitmap();
        if (memDC) {
            DeleteDC(memDC);
            memDC = nullptr;
        }
        dwriteFactory.Reset();
        d2dFactory.Reset();
    }

    ~LayeredSurface() { Cleanup(); }
};

void DrawRoundedBitmap(ID2D1RenderTarget* rt, ID2D1Factory* factory, ID2D1Bitmap* bmp,
                       const D2D1_RECT_F& rect, float radius) {
    if (!rt || !factory || !bmp) return;
    ComPtr<ID2D1RoundedRectangleGeometry> geo;
    if (SUCCEEDED(factory->CreateRoundedRectangleGeometry(
            D2D1::RoundedRect(rect, radius, radius), geo.Put())) && geo) {
        rt->PushLayer(D2D1::LayerParameters(rect, geo.Get()), nullptr);
        rt->DrawBitmap(bmp, rect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        rt->PopLayer();
    } else {
        rt->DrawBitmap(bmp, rect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }
}

float MeasureTextWidth(IDWriteFactory* dw, IDWriteTextFormat* fmt, std::wstring_view text) {
    if (!dw || !fmt || text.empty()) return 0.0f;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(dw->CreateTextLayout(text.data(), static_cast<UINT32>(text.size()), fmt,
            2000.0f, 100.0f, layout.Put())) || !layout) {
        return 0.0f;
    }
    DWRITE_TEXT_METRICS m{};
    if (SUCCEEDED(layout->GetMetrics(&m))) {
        return m.widthIncludingTrailingWhitespace;
    }
    return 0.0f;
}

void DrawGlassCapsule(ID2D1RenderTarget* rt, const D2D1_RECT_F& rect, float radius,
                      const Palette& pal, const D2D1_COLOR_F* customBorder = nullptr) {
    D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(rect, radius, radius);

    // Dual-layer soft floating drop shadow
    if (radius > 0.0f) {
        D2D1_ROUNDED_RECT shadowFar = D2D1::RoundedRect(
            D2D1::RectF(rect.left - 0.5f, rect.top + 2.0f, rect.right + 0.5f, rect.bottom + 4.0f),
            radius + 0.5f, radius + 0.5f);
        ComPtr<ID2D1SolidColorBrush> shFar;
        rt->CreateSolidColorBrush(MakeColor(0, 0, 0, pal.isLight ? 0.07f : 0.18f), shFar.Put());
        if (shFar) rt->FillRoundedRectangle(shadowFar, shFar.Get());
    }
    D2D1_ROUNDED_RECT shadowNear = D2D1::RoundedRect(
        D2D1::RectF(rect.left, rect.top + 1.0f, rect.right, rect.bottom + 2.0f),
        radius, radius);
    ComPtr<ID2D1SolidColorBrush> shNear;
    rt->CreateSolidColorBrush(MakeColor(0, 0, 0, pal.isLight ? 0.10f : 0.26f), shNear.Put());
    if (shNear) rt->FillRoundedRectangle(shadowNear, shNear.Get());

    // Vertical frosted-glass gradient fill
    D2D1_GRADIENT_STOP stops[2] = {
        {0.0f, pal.bgTop},
        {1.0f, pal.bgBottom}
    };
    ComPtr<ID2D1GradientStopCollection> stopCol;
    ComPtr<ID2D1LinearGradientBrush> gradBrush;
    rt->CreateGradientStopCollection(stops, 2, stopCol.Put());
    if (stopCol) {
        rt->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(
                D2D1::Point2F(0, rect.top), D2D1::Point2F(0, rect.bottom)),
            stopCol.Get(), gradBrush.Put());
    }
    if (gradBrush) {
        rt->FillRoundedRectangle(rr, gradBrush.Get());
    }

    // Crisp 1px luminous border
    ComPtr<ID2D1SolidColorBrush> borderBrush;
    rt->CreateSolidColorBrush(customBorder ? *customBorder : pal.border, borderBrush.Put());
    if (borderBrush) {
        D2D1_ROUNDED_RECT inner = D2D1::RoundedRect(
            D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f, rect.right - 0.5f, rect.bottom - 0.5f),
            std::max(0.0f, radius - 0.5f), std::max(0.0f, radius - 0.5f));
        rt->DrawRoundedRectangle(inner, borderBrush.Get(), 1.0f);
    }

    // Subtle top specular highlight
    ComPtr<ID2D1SolidColorBrush> specBrush;
    rt->CreateSolidColorBrush(pal.specularTop, specBrush.Put());
    if (specBrush && (rect.right - rect.left) > radius * 2.4f) {
        float inset = std::max(radius * 0.85f, 8.0f);
        rt->DrawLine(D2D1::Point2F(rect.left + inset, rect.top + 1.0f),
                     D2D1::Point2F(rect.right - inset, rect.top + 1.0f),
                     specBrush.Get(), 0.75f);
    }
}

// Vector icons (12x12 centered around cx, cy)
void DrawLauncherIcon(ID2D1RenderTarget* rt, float cx, float cy, ID2D1Brush* brush) {
    constexpr float g = 2.6f;
    constexpr float r = 1.6f;
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - g, cy - g), r, r), brush);
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + g, cy - g), r, r), brush);
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - g, cy + g), r, r), brush);
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + g, cy + g), r, r), brush);
}

void DrawShieldIcon(ID2D1RenderTarget* rt, ID2D1Factory* factory, float cx, float cy,
                    ID2D1Brush* brush, bool filled) {
    ComPtr<ID2D1PathGeometry> geo;
    if (FAILED(factory->CreatePathGeometry(geo.Put())) || !geo) return;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(geo->Open(sink.Put())) || !sink) return;
    sink->BeginFigure(D2D1::Point2F(cx, cy - 5.5f), filled ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddLine(D2D1::Point2F(cx + 4.5f, cy - 3.8f));
    sink->AddLine(D2D1::Point2F(cx + 4.2f, cy + 0.8f));
    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + 3.0f, cy + 4.0f), D2D1::Point2F(cx, cy + 5.6f)));
    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - 3.0f, cy + 4.0f), D2D1::Point2F(cx - 4.2f, cy + 0.8f)));
    sink->AddLine(D2D1::Point2F(cx - 4.5f, cy - 3.8f));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    if (filled) rt->FillGeometry(geo.Get(), brush);
    else rt->DrawGeometry(geo.Get(), brush, 1.3f);
}

void DrawSpeakerIcon(ID2D1RenderTarget* rt, ID2D1Factory* factory, float cx, float cy,
                     int volPct, bool muted, ID2D1Brush* brush, ID2D1Brush* muteBrush) {
    ComPtr<ID2D1PathGeometry> geo;
    if (SUCCEEDED(factory->CreatePathGeometry(geo.Put())) && geo) {
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(geo->Open(sink.Put())) && sink) {
            sink->BeginFigure(D2D1::Point2F(cx - 5.0f, cy - 2.0f), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(cx - 2.6f, cy - 2.0f));
            sink->AddLine(D2D1::Point2F(cx + 0.4f, cy - 4.8f));
            sink->AddLine(D2D1::Point2F(cx + 0.4f, cy + 4.8f));
            sink->AddLine(D2D1::Point2F(cx - 2.6f, cy + 2.0f));
            sink->AddLine(D2D1::Point2F(cx - 5.0f, cy + 2.0f));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            rt->FillGeometry(geo.Get(), muted ? muteBrush : brush);
        }
    }
    if (muted) {
        rt->DrawLine(D2D1::Point2F(cx + 2.2f, cy - 2.4f), D2D1::Point2F(cx + 5.6f, cy + 2.4f), muteBrush, 1.4f);
        rt->DrawLine(D2D1::Point2F(cx + 5.6f, cy - 2.4f), D2D1::Point2F(cx + 2.2f, cy + 2.4f), muteBrush, 1.4f);
    } else {
        if (volPct > 5) {
            rt->DrawLine(D2D1::Point2F(cx + 2.4f, cy - 2.0f), D2D1::Point2F(cx + 2.4f, cy + 2.0f), brush, 1.3f);
        }
        if (volPct > 45) {
            rt->DrawLine(D2D1::Point2F(cx + 4.7f, cy - 3.6f), D2D1::Point2F(cx + 4.7f, cy + 3.6f), brush, 1.3f);
        }
    }
}

void DrawMediaGlyph(ID2D1RenderTarget* rt, ID2D1Factory* factory, float cx, float cy,
                    int kind /*0=prev,1=play,2=pause,3=next*/, ID2D1Brush* brush) {
    if (kind == 2) {
        rt->FillRectangle(D2D1::RectF(cx - 3.2f, cy - 4.0f, cx - 1.0f, cy + 4.0f), brush);
        rt->FillRectangle(D2D1::RectF(cx + 1.0f, cy - 4.0f, cx + 3.2f, cy + 4.0f), brush);
        return;
    }
    auto drawTri = [&](float x0, float y0, float x1, float y1, float x2, float y2) {
        ComPtr<ID2D1PathGeometry> geo;
        if (FAILED(factory->CreatePathGeometry(geo.Put())) || !geo) return;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geo->Open(sink.Put())) || !sink) return;
        sink->BeginFigure(D2D1::Point2F(x0, y0), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(D2D1::Point2F(x1, y1));
        sink->AddLine(D2D1::Point2F(x2, y2));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        rt->FillGeometry(geo.Get(), brush);
    };
    if (kind == 1) {
        drawTri(cx - 2.6f, cy - 4.2f, cx + 4.2f, cy, cx - 2.6f, cy + 4.2f);
    } else if (kind == 0) {
        rt->FillRectangle(D2D1::RectF(cx - 4.0f, cy - 3.6f, cx - 2.5f, cy + 3.6f), brush);
        drawTri(cx + 3.5f, cy - 3.6f, cx - 2.0f, cy, cx + 3.5f, cy + 3.6f);
    } else if (kind == 3) {
        drawTri(cx - 3.5f, cy - 3.6f, cx + 2.0f, cy, cx - 3.5f, cy + 3.6f);
        rt->FillRectangle(D2D1::RectF(cx + 2.5f, cy - 3.6f, cx + 4.0f, cy + 3.6f), brush);
    }
}

void DrawGearIcon(ID2D1RenderTarget* rt, float cx, float cy, ID2D1Brush* brush) {
    // Clean 8-tooth gear vector glyph
    constexpr float kPi = 3.14159265f;
    for (int i = 0; i < 8; ++i) {
        float ang = i * (kPi * 0.25f);
        float c = std::cos(ang), s = std::sin(ang);
        rt->DrawLine(D2D1::Point2F(cx + c * 3.4f, cy + s * 3.4f),
                     D2D1::Point2F(cx + c * 5.3f, cy + s * 5.3f),
                     brush, 1.8f);
    }
    rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 3.3f, 3.3f), brush, 1.5f);
}

void DrawToggleSwitch(ID2D1RenderTarget* rt, const D2D1_RECT_F& r, bool on,
                      const Palette& pal, ID2D1Brush* accentBrush, ID2D1Brush* trackOffBrush) {
    float h = r.bottom - r.top;
    float rad = h * 0.5f;
    rt->FillRoundedRectangle(D2D1::RoundedRect(r, rad, rad), on ? accentBrush : trackOffBrush);
    ComPtr<ID2D1SolidColorBrush> knob;
    rt->CreateSolidColorBrush(on ? MakeColor(255, 255, 255, 0.98f) : pal.textSecondary, knob.Put());
    if (knob) {
        float kr = rad - 2.5f;
        float kx = on ? (r.right - rad) : (r.left + rad);
        float ky = (r.top + r.bottom) * 0.5f;
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, ky), kr, kr), knob.Get());
    }
}

void DrawWeatherIcon(ID2D1RenderTarget* rt, ID2D1Factory* /*factory*/, float cx, float cy,
                     int wmoCode, bool isDay, float scale,
                     ID2D1Brush* cloudBrush, ID2D1Brush* sunBrush, ID2D1Brush* rainBrush) {
    auto S = [&](float v) { return v * scale; };
    auto drawSun = [&](float sx, float sy, float r) {
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sx, sy), r, r), sunBrush);
        constexpr float kPi = 3.14159265f;
        for (int i = 0; i < 8; ++i) {
            float ang = i * (kPi * 0.25f);
            float c = std::cos(ang), s = std::sin(ang);
            rt->DrawLine(D2D1::Point2F(sx + c * (r + S(1.4f)), sy + s * (r + S(1.4f))),
                         D2D1::Point2F(sx + c * (r + S(3.0f)), sy + s * (r + S(3.0f))),
                         sunBrush, S(1.2f));
        }
    };
    auto drawMoon = [&](float mx, float my, float r) {
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(mx, my), r, r), sunBrush);
        ComPtr<ID2D1SolidColorBrush> cut;
        rt->CreateSolidColorBrush(MakeColor(18, 22, 32, 0.92f), cut.Put());
        if (cut) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(mx + r * 0.48f, my - r * 0.25f), r * 0.85f, r * 0.85f), cut.Get());
        }
    };
    auto drawCloud = [&](float ox, float oy, float cs) {
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ox - S(2.6f) * cs, oy + S(0.6f) * cs), S(2.8f) * cs, S(2.6f) * cs), cloudBrush);
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ox + S(0.4f) * cs, oy - S(1.0f) * cs), S(3.3f) * cs, S(3.2f) * cs), cloudBrush);
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ox + S(3.3f) * cs, oy + S(0.8f) * cs), S(2.5f) * cs, S(2.3f) * cs), cloudBrush);
        rt->FillRoundedRectangle(D2D1::RoundedRect(
            D2D1::RectF(ox - S(4.8f) * cs, oy + S(0.3f) * cs, ox + S(5.2f) * cs, oy + S(3.2f) * cs),
            S(1.5f), S(1.5f)), cloudBrush);
    };

    if (wmoCode == 0 || wmoCode == 1) {
        if (isDay) drawSun(cx, cy, S(3.4f));
        else drawMoon(cx, cy, S(4.0f));
        return;
    }
    if (wmoCode == 2) {
        if (isDay) drawSun(cx + S(2.4f), cy - S(2.2f), S(2.4f));
        else drawMoon(cx + S(2.4f), cy - S(2.2f), S(2.6f));
        drawCloud(cx - S(0.5f), cy + S(1.2f), 0.92f);
        return;
    }
    if (wmoCode == 45 || wmoCode == 48) {
        drawCloud(cx, cy - S(1.5f), 0.9f);
        rt->DrawLine(D2D1::Point2F(cx - S(4.5f), cy + S(3.2f)), D2D1::Point2F(cx + S(4.5f), cy + S(3.2f)), cloudBrush, S(1.3f));
        rt->DrawLine(D2D1::Point2F(cx - S(3.0f), cy + S(5.2f)), D2D1::Point2F(cx + S(3.5f), cy + S(5.2f)), cloudBrush, S(1.3f));
        return;
    }
    if ((wmoCode >= 51 && wmoCode <= 67) || (wmoCode >= 80 && wmoCode <= 82)) {
        drawCloud(cx, cy - S(1.8f), 0.95f);
        for (int i = -1; i <= 1; ++i) {
            float rx = cx + i * S(2.7f);
            rt->DrawLine(D2D1::Point2F(rx, cy + S(2.2f)), D2D1::Point2F(rx - S(1.0f), cy + S(5.0f)), rainBrush, S(1.4f));
        }
        return;
    }
    if ((wmoCode >= 71 && wmoCode <= 77) || wmoCode == 85 || wmoCode == 86) {
        drawCloud(cx, cy - S(1.8f), 0.95f);
        for (int i = -1; i <= 1; ++i) {
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + i * S(2.7f), cy + S(3.6f)), S(1.0f), S(1.0f)), cloudBrush);
        }
        return;
    }
    if (wmoCode >= 95) {
        drawCloud(cx, cy - S(2.0f), 0.95f);
        rt->DrawLine(D2D1::Point2F(cx + S(0.5f), cy + S(1.4f)), D2D1::Point2F(cx - S(1.5f), cy + S(3.6f)), sunBrush, S(1.6f));
        rt->DrawLine(D2D1::Point2F(cx - S(1.5f), cy + S(3.6f)), D2D1::Point2F(cx + S(1.0f), cy + S(3.6f)), sunBrush, S(1.6f));
        rt->DrawLine(D2D1::Point2F(cx + S(1.0f), cy + S(3.6f)), D2D1::Point2F(cx - S(0.8f), cy + S(6.0f)), sunBrush, S(1.6f));
        return;
    }
    drawCloud(cx, cy + S(0.2f), 1.0f);
}
} // namespace gfx

// ============================================================================
// UI State, Hit Zones, TopBar Window & Control Center Flyout
// ============================================================================
namespace ui {

enum class ZoneId {
    None = 0,
    Launcher,
    ActiveApp,
    Clock,
    MediaInfo,
    MediaPrev,
    MediaPlayPause,
    MediaNext,
    Telemetry,
    GameShield,
    Network,
    Volume,
    Weather,
    ControlCenter,
    Settings
};

struct HitZone {
    ZoneId id = ZoneId::None;
    D2D1_RECT_F rect{}; // in DIPs relative to window
};

enum class FlyoutZoneId {
    None = 0,
    OpenSettings,
    ToggleAltTabHide,
    ToggleScreenMode,
    VolumeSlider,
    MuteButton,
    MediaPrev,
    MediaPlayPause,
    MediaNext,
    ActionTaskMgr,
    ActionSound,
    ActionDisplay,
    ActionLock
};

struct FlyoutHitZone {
    FlyoutZoneId id = FlyoutZoneId::None;
    D2D1_RECT_F rect{};
};

enum class MusicZoneId {
    None = 0,
    Prev,
    PlayPause,
    Next,
    OpenControlCenter
};

struct MusicHitZone {
    MusicZoneId id = MusicZoneId::None;
    D2D1_RECT_F rect{};
};

enum class WeatherZoneId {
    None = 0,
    Refresh,
    ChangeCity,
    ToggleUnit
};

struct WeatherHitZone {
    WeatherZoneId id = WeatherZoneId::None;
    D2D1_RECT_F rect{};
};

HWND g_barHwnd = nullptr;
HWND g_flyoutHwnd = nullptr;
HWND g_settingsHwnd = nullptr;
HWND g_musicHwnd = nullptr;
HWND g_weatherHwnd = nullptr;
bool g_settingsOpen = false;
bool g_musicOpen = false;
bool g_weatherOpen = false;
void CloseSettingsWindow();
void CloseMusicPopup();
void CloseWeatherPopup();
HANDLE g_uiThread = nullptr;
DWORD g_uiThreadId = 0;
HANDLE g_stopEvent = nullptr;

gfx::LayeredSurface g_barSurface;
gfx::LayeredSurface g_flyoutSurface;
gfx::LayeredSurface g_settingsSurface;
gfx::LayeredSurface g_musicSurface;
gfx::LayeredSurface g_weatherSurface;

float g_musicAnchorCenterDip = 0.0f;
std::vector<MusicHitZone> g_musicZones;
MusicZoneId g_musicHovered = MusicZoneId::None;

float g_weatherAnchorCenterDip = 0.0f;
std::vector<WeatherHitZone> g_weatherZones;
WeatherZoneId g_weatherHovered = WeatherZoneId::None;

ComPtr<IDWriteTextFormat> g_fmtMain;
ComPtr<IDWriteTextFormat> g_fmtBold;
ComPtr<IDWriteTextFormat> g_fmtSmall;
ComPtr<IDWriteTypography> g_tabularTypo;
std::wstring g_loadedFontFamily;

std::vector<HitZone> g_barZones;
std::vector<D2D1_RECT_F> g_capsuleRects;
ZoneId g_hoveredZone = ZoneId::None;
bool g_trackingBarMouse = false;
bool g_barVisible = false;

bool g_flyoutOpen = false;
float g_flyoutAnchorCenterDip = 0.0f;
std::vector<FlyoutHitZone> g_flyoutZones;
FlyoutZoneId g_flyoutHovered = FlyoutZoneId::None;
D2D1_RECT_F g_sliderTrackRect{};
bool g_draggingVolume = false;

HMONITOR g_activeMonitor = nullptr;
double g_activeScale = 1.0;
int g_barWinW_Dip = 0;
int g_barWinH_Dip = 0;

void EnsureTextFormats(const Config& cfg) {
    if (!g_barSurface.dwriteFactory) return;
    if (g_fmtMain && g_loadedFontFamily == cfg.fontFamily) return;

    g_fmtMain.Reset();
    g_fmtBold.Reset();
    g_fmtSmall.Reset();
    g_tabularTypo.Reset();
    g_loadedFontFamily = cfg.fontFamily;

    const wchar_t* font = cfg.fontFamily.empty() ? L"Segoe UI" : cfg.fontFamily.c_str();
    auto* dw = g_barSurface.dwriteFactory.Get();

    if (FAILED(dw->CreateTextFormat(font, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"", g_fmtMain.Put()))) {
        dw->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"", g_fmtMain.Put());
    }
    if (FAILED(dw->CreateTextFormat(font, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"", g_fmtBold.Put()))) {
        dw->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f, L"", g_fmtBold.Put());
    }
    if (FAILED(dw->CreateTextFormat(font, nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.0f, L"", g_fmtSmall.Put()))) {
        dw->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.0f, L"", g_fmtSmall.Put());
    }

    for (auto* f : {g_fmtMain.Get(), g_fmtBold.Get(), g_fmtSmall.Get()}) {
        if (f) {
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
    }

    if (SUCCEEDED(dw->CreateTypography(g_tabularTypo.Put())) && g_tabularTypo) {
        g_tabularTypo->AddFontFeature(DWRITE_FONT_FEATURE{DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
    }
}

void DrawTabularText(ID2D1RenderTarget* rt, IDWriteFactory* dw, IDWriteTextFormat* fmt,
                     std::wstring_view text, const D2D1_RECT_F& rect, ID2D1Brush* brush) {
    if (!dw || !fmt || text.empty()) return;
    ComPtr<IDWriteTextLayout> layout;
    if (SUCCEEDED(dw->CreateTextLayout(text.data(), static_cast<UINT32>(text.size()),
            fmt, std::max(1.0f, rect.right - rect.left), std::max(1.0f, rect.bottom - rect.top),
            layout.Put())) && layout) {
        if (g_tabularTypo) {
            layout->SetTypography(g_tabularTypo.Get(), DWRITE_TEXT_RANGE{0, static_cast<UINT32>(text.size())});
        }
        // Optical cap-height centering so text aligns cleanly with vector icons
        float drawY = rect.top;
        DWRITE_LINE_METRICS lm{};
        UINT32 lineCount = 0;
        if (SUCCEEDED(layout->GetLineMetrics(&lm, 1, &lineCount)) && lineCount > 0) {
            float cy = (rect.top + rect.bottom) * 0.5f;
            float em = fmt->GetFontSize();
            drawY = cy - (lm.baseline - em * 0.355f);
        }
        rt->DrawTextLayout(D2D1::Point2F(rect.left, drawY), layout.Get(), brush,
            D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
}

std::wstring FormatClockText(const Config& cfg) {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    wchar_t timeBuf[64]{};
    if (cfg.clock24Hour) {
        if (cfg.showSeconds) swprintf_s(timeBuf, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
        else                 swprintf_s(timeBuf, L"%02u:%02u", st.wHour, st.wMinute);
    } else {
        WORD h12 = st.wHour % 12;
        if (h12 == 0) h12 = 12;
        const wchar_t* ampm = (st.wHour >= 12) ? L"PM" : L"AM";
        if (cfg.showSeconds) swprintf_s(timeBuf, L"%u:%02u:%02u %s", h12, st.wMinute, st.wSecond, ampm);
        else                 swprintf_s(timeBuf, L"%u:%02u %s", h12, st.wMinute, ampm);
    }

    if (!cfg.showDate) return timeBuf;

    wchar_t dateBuf[64]{};
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd, MMM d", dateBuf, ARRAYSIZE(dateBuf), nullptr);
    return std::wstring(dateBuf) + L"  \u00B7  " + timeBuf;
}

std::wstring FormatNetRate(double kbps) {
    wchar_t buf[32]{};
    if (kbps >= 1024.0) swprintf_s(buf, L"%.1fM", kbps / 1024.0);
    else if (kbps >= 10.0) swprintf_s(buf, L"%.0fK", kbps);
    else swprintf_s(buf, L"%.1fK", kbps);
    return buf;
}

void ApplyCloakAndHide(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    BOOL cloak = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_HIDEWINDOW | SWP_NOOWNERZORDER);
    if (IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_HIDE);
}

void ApplyUncloakAndShowTopmost(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    BOOL cloak = FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void CloseFlyout() {
    if (!g_flyoutOpen) return;
    g_flyoutOpen = false;
    g_draggingVolume = false;
    g_flyoutHovered = FlyoutZoneId::None;
    if (g_flyoutHwnd && IsWindow(g_flyoutHwnd)) {
        KillTimer(g_flyoutHwnd, TIMER_FLYOUT_CHECK);
        ApplyCloakAndHide(g_flyoutHwnd);
    }
}

void RenderTopBar(const Config& cfg, const gameshield::ShieldState& shield) {
    if (!g_barHwnd || !IsWindow(g_barHwnd)) return;

    // Respect FSE Game Shield visibility rules:
    bool shouldHide = shield.isGameForeground ||
                      (shield.isGameSessionAlive && cfg.hideDuringEntireGameSession) ||
                      (cfg.screenSpaceMode == ScreenSpaceMode::Overlay &&
                       cfg.dodgeMode == DodgeMaximizedMode::AutoHide &&
                       shield.isMaximizedDesktopForeground);

    if (shouldHide) {
        CloseFlyout();
        CloseMusicPopup();
        CloseWeatherPopup();
        if (shield.isGameForeground && g_settingsOpen) {
            CloseSettingsWindow();
        }
        if (g_barVisible || IsWindowVisible(g_barHwnd)) {
            ApplyCloakAndHide(g_barHwnd);
            g_barVisible = false;
        }
        return;
    }

    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;
    double scale = GetMonitorScale(mon);
    g_activeMonitor = mon;
    g_activeScale = scale;

    if (!g_barSurface.Init()) return;
    EnsureTextFormats(cfg);

    int monWidthPx = rcMon.right - rcMon.left;
    float monWidthDip = static_cast<float>(monWidthPx / scale);

    float barH = static_cast<float>(cfg.barHeightDip);
    float topOff = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.topOffsetDip);
    float sideM = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.sideMarginDip);
    float radius = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.cornerRadiusDip);
    radius = std::min(radius, barH * 0.5f);

    // Extra vertical shadow padding inside layered surface
    constexpr float kShadowPad = 6.0f;
    float winH_Dip = barH + kShadowPad;
    int winX_Px = rcMon.left;
    int winY_Px = rcMon.top + static_cast<int>(std::lround(topOff * scale));
    int winW_Px = monWidthPx;
    int winH_Px = static_cast<int>(std::lround(winH_Dip * scale));

    g_barWinW_Dip = static_cast<int>(std::ceil(monWidthDip));
    g_barWinH_Dip = static_cast<int>(std::ceil(winH_Dip));

    if (!g_barSurface.Resize(winW_Px, winH_Px)) return;

    auto* rt = g_barSurface.dcTarget.Get();
    auto* dw = g_barSurface.dwriteFactory.Get();
    auto* fac = g_barSurface.d2dFactory.Get();
    RECT bindRc{0, 0, winW_Px, winH_Px};
    if (FAILED(rt->BindDC(g_barSurface.memDC, &bindRc))) return;

    rt->SetDpi(static_cast<float>(96.0 * scale), static_cast<float>(96.0 * scale));
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    Palette pal = BuildPalette(cfg);
    ComPtr<ID2D1SolidColorBrush> brText, brSub, brAccent, brHover, brOk, brWarn, brDanger, brDiv;
    rt->CreateSolidColorBrush(pal.textPrimary, brText.Put());
    rt->CreateSolidColorBrush(pal.textSecondary, brSub.Put());
    rt->CreateSolidColorBrush(pal.accent, brAccent.Put());
    rt->CreateSolidColorBrush(pal.cardHover, brHover.Put());
    rt->CreateSolidColorBrush(pal.ok, brOk.Put());
    rt->CreateSolidColorBrush(pal.warn, brWarn.Put());
    rt->CreateSolidColorBrush(pal.danger, brDanger.Put());
    rt->CreateSolidColorBrush(pal.divider, brDiv.Put());

    telemetry::Snapshot telem = telemetry::GetSnapshot();
    media::State med = media::GetCached();
    audio::State aud = audio::GetCached();
    weather::WeatherSnapshot wth = weather::GetCached();

    g_barZones.clear();
    g_capsuleRects.clear();

    // Helper: measure & lay out segments
    struct Item {
        ZoneId id;
        float width;
        std::wstring text;
    };

    auto measure = [&](std::wstring_view s, bool bold = false) -> float {
        return gfx::MeasureTextWidth(dw, bold ? g_fmtBold.Get() : g_fmtMain.Get(), s);
    };

    // --- Build Left Items ---
    std::vector<Item> leftItems;
    if (cfg.showLauncher) {
        leftItems.push_back({ZoneId::Launcher, 28.0f, L""});
    }
    if (cfg.showActiveApp) {
        std::wstring app = TruncateText(telem.activeAppName, 22);
        float w = 22.0f + measure(app, true) + 10.0f;
        leftItems.push_back({ZoneId::ActiveApp, std::max(64.0f, w), app});
    }

    // --- Build Media Items (own floating pill with cover art + transport controls) ---
    std::vector<Item> mediaItems;
    if (cfg.showMedia && med.active) {
        std::wstring track = med.title;
        if (!med.artist.empty()) track += L" \u2014 " + med.artist;
        track = TruncateText(track, 24);
        mediaItems.push_back({ZoneId::MediaInfo, 26.0f + measure(track, false) + 8.0f, track});
        mediaItems.push_back({ZoneId::MediaPrev, 18.0f, L""});
        mediaItems.push_back({ZoneId::MediaPlayPause, 18.0f, L""});
        mediaItems.push_back({ZoneId::MediaNext, 18.0f, L""});
    }

    // --- Build Center Items (Dead-center Clock capsule) ---
    std::vector<Item> centerItems;
    std::wstring clockStr = cfg.showClock ? FormatClockText(cfg) : L"";
    if (cfg.showClock) {
        float w = measure(clockStr, true) + 22.0f;
        centerItems.push_back({ZoneId::Clock, w, clockStr});
    }

    // --- Build Telemetry Metric Segments (shared between measure and render) ---
    struct TelemChip {
        std::wstring label;
        int pct = -1;
        int tempC = -1;
    };
    std::vector<TelemChip> telemChips;
    if (cfg.showCpuRam || cfg.showTemps) {
        if (cfg.showCpuRam || (cfg.showTemps && telem.cpuTempC >= 0)) {
            telemChips.push_back({L"CPU", cfg.showCpuRam ? telem.cpuPercent : -1, cfg.showTemps ? telem.cpuTempC : -1});
        }
        if (cfg.showCpuRam) {
            telemChips.push_back({L"RAM", telem.ramPercent, -1});
        }
        bool showGpuPct = (cfg.showCpuRam && cfg.showGpu && telem.gpuPercent >= 0);
        bool showGpuTemp = (cfg.showTemps && telem.gpuTempC >= 0);
        if (showGpuPct || showGpuTemp) {
            telemChips.push_back({L"GPU", showGpuPct ? telem.gpuPercent : -1, showGpuTemp ? telem.gpuTempC : -1});
        }
    }

    auto measureSmall = [&](std::wstring_view s) -> float {
        return gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), s);
    };

    // --- Build Weather Items (own compact glass pill or right group) ---
    std::vector<Item> weatherItems;
    if (cfg.showWeather) {
        std::wstring wTxt;
        if (wth.hasData) wTxt = FormatTemp(wth.tempC, cfg.weatherFahrenheit, true);
        else if (wth.hasError) wTxt = L"--\u00B0";
        else wTxt = L"\u2026";
        float ww = 22.0f + measure(wTxt, true) + 10.0f;
        weatherItems.push_back({ZoneId::Weather, std::max(54.0f, ww), wTxt});
    }

    // --- Build Right Items ---
    std::vector<Item> rightItems;
    if (!telemChips.empty()) {
        float tw = 18.0f;
        for (size_t i = 0; i < telemChips.size(); ++i) {
            if (i > 0) tw += 10.0f;
            const auto& c = telemChips[i];
            tw += measureSmall(c.label) + 4.0f;
            if (c.pct >= 0) tw += measureSmall(std::to_wstring(c.pct) + L"%");
            if (c.tempC >= 0) {
                if (c.pct >= 0) tw += 4.0f;
                tw += measureSmall(FormatTemp(c.tempC, cfg.tempFahrenheit, true));
            }
        }
        rightItems.push_back({ZoneId::Telemetry, tw, L""});
    }
    if (cfg.showNetwork) {
        std::wstring net = L"\u2193 " + FormatNetRate(telem.netDownKBps);
        rightItems.push_back({ZoneId::Network, measure(net, false) + 16.0f, net});
    }
    if (cfg.showBattery && telem.batteryPercent >= 0) {
        wchar_t bat[24]{};
        swprintf_s(bat, L"%s%d%%", telem.batteryCharging ? L"\u26A1" : L"", telem.batteryPercent);
        rightItems.push_back({ZoneId::ControlCenter, measure(bat, false) + 16.0f, bat});
    }
    if (cfg.showVolume && aud.available) {
        wchar_t vol[16]{};
        if (aud.muted) wcscpy_s(vol, L"Mute");
        else swprintf_s(vol, L"%d%%", aud.volumePercent);
        rightItems.push_back({ZoneId::Volume, 20.0f + measure(vol, false) + 14.0f, vol});
    }
    if (cfg.showGameShield) {
        rightItems.push_back({ZoneId::GameShield, 26.0f, L""});
    }
    if (cfg.showSettings) {
        rightItems.push_back({ZoneId::Settings, 26.0f, L""});
    }
    if (rightItems.empty()) {
        rightItems.push_back({ZoneId::ControlCenter, 28.0f, L""});
    }

    auto sumWidth = [](const std::vector<Item>& items, float padEach) {
        float sum = padEach * 2.0f;
        for (const auto& it : items) sum += it.width;
        return sum;
    };

    float rightClearance = sideM;
    if (cfg.screenSpaceMode == ScreenSpaceMode::Overlay &&
        cfg.dodgeMode == DodgeMaximizedMode::ShiftCaption &&
        shield.isMaximizedDesktopForeground &&
        cfg.barLayout == BarLayout::Capsules) {
        rightClearance = std::max(rightClearance, 148.0f);
    }

    float capPad = 7.0f;
    float leftW    = leftItems.empty() ? 0.0f : sumWidth(leftItems, capPad);
    float mediaW   = mediaItems.empty() ? 0.0f : sumWidth(mediaItems, capPad);
    float centerW  = centerItems.empty() ? 0.0f : sumWidth(centerItems, capPad);
    float weatherW = weatherItems.empty() ? 0.0f : sumWidth(weatherItems, capPad);
    float rightW   = rightItems.empty() ? 0.0f : sumWidth(rightItems, capPad);

    float leftX    = sideM;
    float mediaX   = leftItems.empty() ? sideM : (leftX + leftW + 8.0f);
    float centerX  = (monWidthDip - centerW) * 0.5f;
    float rightX   = monWidthDip - rightClearance - rightW;
    float weatherX = (weatherW > 0) ? (rightX - 8.0f - weatherW) : rightX;

    // Prevent overlap on narrower displays while prioritizing dead-center clock
    float leftBoundary = (mediaW > 0) ? (mediaX + mediaW) : (leftX + leftW);
    if (centerW > 0 && centerX < leftBoundary + 8.0f) {
        if (mediaW > 0) {
            mediaW = 0.0f; // drop media pill gracefully if too narrow
            mediaItems.clear();
            leftBoundary = leftX + leftW;
        }
        if (centerX < leftBoundary + 8.0f) centerX = leftBoundary + 8.0f;
    }
    float rightBoundary = (weatherW > 0) ? weatherX : rightX;
    if (centerW > 0 && centerX + centerW + 8.0f > rightBoundary) {
        if (weatherW > 0 && (centerX + centerW + 8.0f > rightX - 4.0f || rightBoundary - 8.0f < centerX + centerW)) {
            float needed = (centerX + centerW + 8.0f) - weatherX;
            if (needed > 0 && weatherW > 0 && rightX - (centerX + centerW + 8.0f) < weatherW + 8.0f) {
                weatherW = 0.0f;
                weatherItems.clear();
                rightBoundary = rightX;
            }
        }
        if (centerX + centerW + 8.0f > rightBoundary) {
            centerX = std::max(leftBoundary + 8.0f, rightBoundary - centerW - 8.0f);
        }
    }

    auto renderGroup = [&](const std::vector<Item>& items, float startX, float y0, float h) {
        float x = startX;
        for (size_t idx = 0; idx < items.size(); ++idx) {
            const auto& it = items[idx];
            D2D1_RECT_F r = D2D1::RectF(x + 1.0f, y0 + 3.0f, x + it.width - 1.0f, y0 + h - 3.0f);
            g_barZones.push_back({it.id, D2D1::RectF(x, y0, x + it.width, y0 + h)});

            if (g_hoveredZone == it.id && brHover) {
                float hr = std::min(radius, (h - 6.0f) * 0.5f);
                rt->FillRoundedRectangle(D2D1::RoundedRect(r, hr, hr), brHover.Get());
            }

            float cy = y0 + h * 0.5f;
            switch (it.id) {
                case ZoneId::Launcher:
                    gfx::DrawLauncherIcon(rt, (r.left + r.right) * 0.5f, cy,
                        g_hoveredZone == ZoneId::Launcher ? brAccent.Get() : brText.Get());
                    break;

                case ZoneId::ActiveApp: {
                    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(r.left + 10.0f, cy), 3.0f, 3.0f),
                        telem.activeAppIsDesktop ? brSub.Get() : brAccent.Get());
                    D2D1_RECT_F tr = D2D1::RectF(r.left + 19.0f, y0, r.right - 6.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtBold.Get(), it.text, tr, brText.Get());
                    break;
                }

                case ZoneId::Clock: {
                    auto dotPos = it.text.find(L"\u00B7");
                    if (dotPos != std::wstring::npos && dotPos > 1 && dotPos + 2 < it.text.size()) {
                        std::wstring datePart = TrimCopy(it.text.substr(0, dotPos));
                        std::wstring timePart = TrimCopy(it.text.substr(dotPos + 1));
                        float wDate = measure(datePart, false);
                        float wTime = measure(timePart, true);
                        float totalW = wDate + 14.0f + wTime;
                        float xCur = (r.left + r.right - totalW) * 0.5f;
                        DrawTabularText(rt, dw, g_fmtMain.Get(), datePart,
                            D2D1::RectF(xCur, y0, xCur + wDate + 2.0f, y0 + h), brSub.Get());
                        xCur += wDate + 7.0f;
                        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(xCur, cy), 2.0f, 2.0f), brAccent.Get());
                        xCur += 7.0f;
                        DrawTabularText(rt, dw, g_fmtBold.Get(), timePart,
                            D2D1::RectF(xCur, y0, xCur + wTime + 4.0f, y0 + h), brText.Get());
                    } else {
                        float wt = measure(it.text, true);
                        float xCur = (r.left + r.right - wt) * 0.5f;
                        D2D1_RECT_F tr = D2D1::RectF(xCur, y0, xCur + wt + 4.0f, y0 + h);
                        DrawTabularText(rt, dw, g_fmtBold.Get(), it.text, tr, brText.Get());
                    }
                    break;
                }

                case ZoneId::MediaInfo: {
                    float artSz = std::min(18.0f, h - 10.0f);
                    float artX = r.left + 4.0f;
                    float artY = cy - artSz * 0.5f;
                    D2D1_RECT_F artRc = D2D1::RectF(artX, artY, artX + artSz, artY + artSz);
                    ID2D1Bitmap* cov = g_barSurface.GetCoverBitmap(med.coverRevision, med.coverBytes);
                    if (cov) {
                        gfx::DrawRoundedBitmap(rt, fac, cov, artRc, 4.0f);
                        ComPtr<ID2D1SolidColorBrush> artRim;
                        rt->CreateSolidColorBrush(pal.border, artRim.Put());
                        if (artRim) rt->DrawRoundedRectangle(D2D1::RoundedRect(artRc, 4.0f, 4.0f), artRim.Get(), 0.75f);
                    } else {
                        rt->FillRoundedRectangle(D2D1::RoundedRect(artRc, 4.0f, 4.0f), brHover.Get());
                        gfx::DrawMediaGlyph(rt, fac, artX + artSz * 0.5f, cy, med.playing ? 2 : 1, brAccent.Get());
                    }
                    D2D1_RECT_F tr = D2D1::RectF(artX + artSz + 7.0f, y0, r.right - 4.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtMain.Get(), it.text, tr, brText.Get());
                    break;
                }

                case ZoneId::MediaPrev:
                    gfx::DrawMediaGlyph(rt, fac, (r.left + r.right) * 0.5f, cy, 0,
                        g_hoveredZone == ZoneId::MediaPrev ? brText.Get() : brSub.Get());
                    break;

                case ZoneId::MediaPlayPause:
                    gfx::DrawMediaGlyph(rt, fac, (r.left + r.right) * 0.5f, cy,
                        med.playing ? 2 : 1, brAccent.Get());
                    break;

                case ZoneId::MediaNext:
                    gfx::DrawMediaGlyph(rt, fac, (r.left + r.right) * 0.5f, cy, 3,
                        g_hoveredZone == ZoneId::MediaNext ? brText.Get() : brSub.Get());
                    break;

                case ZoneId::Telemetry: {
                    float xCur = r.left + 9.0f;
                    for (size_t i = 0; i < telemChips.size(); ++i) {
                        if (i > 0) xCur += 10.0f;
                        const auto& c = telemChips[i];
                        float wl = measureSmall(c.label);
                        DrawTabularText(rt, dw, g_fmtSmall.Get(), c.label,
                            D2D1::RectF(xCur, y0, xCur + wl + 2.0f, y0 + h), brSub.Get());
                        xCur += wl + 4.0f;
                        if (c.pct >= 0) {
                            std::wstring pStr = std::to_wstring(c.pct) + L"%";
                            float wp = measureSmall(pStr);
                            ID2D1Brush* pb = (c.pct >= 90) ? brDanger.Get() : (c.pct >= 75 ? brWarn.Get() : brText.Get());
                            DrawTabularText(rt, dw, g_fmtSmall.Get(), pStr,
                                D2D1::RectF(xCur, y0, xCur + wp + 2.0f, y0 + h), pb);
                            xCur += wp;
                        }
                        if (c.tempC >= 0) {
                            if (c.pct >= 0) xCur += 4.0f;
                            std::wstring tStr = FormatTemp(c.tempC, cfg.tempFahrenheit, true);
                            float wt = measureSmall(tStr);
                            ID2D1Brush* tb = (c.tempC >= 88) ? brDanger.Get()
                                           : (c.tempC >= 75 ? brWarn.Get()
                                           : (c.pct >= 0 ? brAccent.Get() : brText.Get()));
                            DrawTabularText(rt, dw, g_fmtSmall.Get(), tStr,
                                D2D1::RectF(xCur, y0, xCur + wt + 2.0f, y0 + h), tb);
                            xCur += wt;
                        }
                    }
                    break;
                }

                case ZoneId::Weather: {
                    ComPtr<ID2D1SolidColorBrush> brSun;
                    rt->CreateSolidColorBrush(MakeColor(251, 191, 36, 0.96f), brSun.Put());
                    gfx::DrawWeatherIcon(rt, fac, r.left + 12.0f, cy,
                        wth.hasData ? wth.wmoCode : 2, wth.isDay, 0.92f,
                        brText.Get(), brSun ? brSun.Get() : brWarn.Get(), brAccent.Get());
                    D2D1_RECT_F tr = D2D1::RectF(r.left + 22.0f, y0, r.right - 4.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtBold.Get(), it.text, tr,
                        wth.hasError ? brWarn.Get() : brText.Get());
                    break;
                }

                case ZoneId::Network: {
                    D2D1_RECT_F tr = D2D1::RectF(r.left + 8.0f, y0, r.right - 8.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtSmall.Get(), it.text, tr, brSub.Get());
                    break;
                }

                case ZoneId::ControlCenter: {
                    D2D1_RECT_F tr = D2D1::RectF(r.left + 8.0f, y0, r.right - 8.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtSmall.Get(), it.text, tr, brText.Get());
                    break;
                }

                case ZoneId::Volume: {
                    gfx::DrawSpeakerIcon(rt, fac, r.left + 11.0f, cy, aud.volumePercent, aud.muted,
                        brText.Get(), brDanger.Get());
                    D2D1_RECT_F tr = D2D1::RectF(r.left + 21.0f, y0, r.right - 6.0f, y0 + h);
                    DrawTabularText(rt, dw, g_fmtSmall.Get(), it.text, tr,
                        aud.muted ? brDanger.Get() : brText.Get());
                    break;
                }

                case ZoneId::GameShield: {
                    ID2D1Brush* sb = brOk.Get();
                    if (shield.isGameSessionAlive) sb = brWarn.Get();
                    else if (cfg.screenSpaceMode == ScreenSpaceMode::SmartAppBar) sb = brAccent.Get();
                    gfx::DrawShieldIcon(rt, fac, (r.left + r.right) * 0.5f, cy, sb,
                        shield.isGameSessionAlive || cfg.screenSpaceMode == ScreenSpaceMode::Overlay);
                    break;
                }

                case ZoneId::Settings:
                    gfx::DrawGearIcon(rt, (r.left + r.right) * 0.5f, cy,
                        g_hoveredZone == ZoneId::Settings ? brAccent.Get() : brSub.Get());
                    break;

                default: break;
            }
            x += it.width;
        }
    };

    if (cfg.barLayout == BarLayout::Capsules) {
        if (!leftItems.empty()) {
            D2D1_RECT_F cr = D2D1::RectF(leftX, 0.0f, leftX + leftW, barH);
            g_capsuleRects.push_back(cr);
            gfx::DrawGlassCapsule(rt, cr, radius, pal);
            renderGroup(leftItems, leftX + capPad, 0.0f, barH);
        }
        if (!mediaItems.empty()) {
            D2D1_RECT_F cr = D2D1::RectF(mediaX, 0.0f, mediaX + mediaW, barH);
            g_capsuleRects.push_back(cr);
            D2D1_COLOR_F mediaRim = pal.accent;
            mediaRim.a = med.playing ? 0.35f : pal.border.a;
            gfx::DrawGlassCapsule(rt, cr, radius, pal, &mediaRim);
            renderGroup(mediaItems, mediaX + capPad, 0.0f, barH);
        }
        if (!centerItems.empty()) {
            D2D1_RECT_F cr = D2D1::RectF(centerX, 0.0f, centerX + centerW, barH);
            g_capsuleRects.push_back(cr);
            gfx::DrawGlassCapsule(rt, cr, radius, pal);
            renderGroup(centerItems, centerX + capPad, 0.0f, barH);
        }
        if (!weatherItems.empty()) {
            D2D1_RECT_F cr = D2D1::RectF(weatherX, 0.0f, weatherX + weatherW, barH);
            g_capsuleRects.push_back(cr);
            gfx::DrawGlassCapsule(rt, cr, radius, pal);
            renderGroup(weatherItems, weatherX + capPad, 0.0f, barH);
        }
        if (!rightItems.empty()) {
            D2D1_RECT_F cr = D2D1::RectF(rightX, 0.0f, rightX + rightW, barH);
            g_capsuleRects.push_back(cr);
            gfx::DrawGlassCapsule(rt, cr, radius, pal);
            renderGroup(rightItems, rightX + capPad, 0.0f, barH);
        }
    } else if (cfg.barLayout == BarLayout::Island) {
        float islandLeft = sideM;
        float islandRight = monWidthDip - rightClearance;
        D2D1_RECT_F cr = D2D1::RectF(islandLeft, 0.0f, islandRight, barH);
        g_capsuleRects.push_back(cr);
        gfx::DrawGlassCapsule(rt, cr, radius, pal);
        if (!leftItems.empty())    renderGroup(leftItems, islandLeft + capPad, 0.0f, barH);
        if (!mediaItems.empty())   renderGroup(mediaItems, mediaX + capPad, 0.0f, barH);
        if (!centerItems.empty())  renderGroup(centerItems, centerX + capPad, 0.0f, barH);
        if (!weatherItems.empty()) renderGroup(weatherItems, weatherX + capPad, 0.0f, barH);
        if (!rightItems.empty())   renderGroup(rightItems, islandRight - rightW + capPad, 0.0f, barH);
    } else {
        // Strip (full-width edge-to-edge)
        D2D1_RECT_F cr = D2D1::RectF(0.0f, 0.0f, monWidthDip, barH);
        g_capsuleRects.push_back(cr);
        gfx::DrawGlassCapsule(rt, cr, 0.0f, pal);
        if (!leftItems.empty())    renderGroup(leftItems, 6.0f, 0.0f, barH);
        if (!mediaItems.empty())   renderGroup(mediaItems, mediaX + capPad, 0.0f, barH);
        if (!centerItems.empty())  renderGroup(centerItems, centerX + capPad, 0.0f, barH);
        if (!weatherItems.empty()) renderGroup(weatherItems, weatherX + capPad, 0.0f, barH);
        if (!rightItems.empty())   renderGroup(rightItems, monWidthDip - rightW, 0.0f, barH);
    }

    HRESULT hrEnd = rt->EndDraw();
    if (hrEnd == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_barSurface.dcTarget.Reset();
        g_barSurface.EnsureTarget();
    }

    if (!g_barVisible) {
        ApplyUncloakAndShowTopmost(g_barHwnd);
        g_barVisible = true;
    }

    POINT ptDst{winX_Px, winY_Px};
    SIZE sz{winW_Px, winH_Px};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_barHwnd, nullptr, &ptDst, &sz, g_barSurface.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

void RenderFlyout() {
    if (!g_flyoutOpen || !g_flyoutHwnd || !IsWindow(g_flyoutHwnd)) return;

    Config cfg = SnapshotConfig();
    gameshield::ShieldState shield = gameshield::GetState();
    if (shield.isGameForeground) {
        CloseFlyout();
        return;
    }

    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;
    double scale = GetMonitorScale(mon);

    if (!g_flyoutSurface.Init()) return;
    EnsureTextFormats(cfg);

    constexpr float kW = 336.0f;
    constexpr float kH = 316.0f;
    int wPx = static_cast<int>(std::lround(kW * scale));
    int hPx = static_cast<int>(std::lround(kH * scale));
    if (!g_flyoutSurface.Resize(wPx, hPx)) return;

    float monW_Dip = static_cast<float>((rcMon.right - rcMon.left) / scale);
    float desiredX = std::clamp(g_flyoutAnchorCenterDip - kW * 0.5f, 8.0f, std::max(8.0f, monW_Dip - kW - 8.0f));
    float topOff = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.topOffsetDip);
    float desiredY = topOff + cfg.barHeightDip + 8.0f;

    int dstX = rcMon.left + static_cast<int>(std::lround(desiredX * scale));
    int dstY = rcMon.top + static_cast<int>(std::lround(desiredY * scale));

    auto* rt = g_flyoutSurface.dcTarget.Get();
    auto* dw = g_flyoutSurface.dwriteFactory.Get();
    auto* fac = g_flyoutSurface.d2dFactory.Get();
    RECT bindRc{0, 0, wPx, hPx};
    if (FAILED(rt->BindDC(g_flyoutSurface.memDC, &bindRc))) return;

    rt->SetDpi(static_cast<float>(96.0 * scale), static_cast<float>(96.0 * scale));
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    Palette pal = BuildPalette(cfg);
    ComPtr<ID2D1SolidColorBrush> brText, brSub, brAccent, brCard, brHover, brOk, brWarn, brDanger;
    rt->CreateSolidColorBrush(pal.textPrimary, brText.Put());
    rt->CreateSolidColorBrush(pal.textSecondary, brSub.Put());
    rt->CreateSolidColorBrush(pal.accent, brAccent.Put());
    rt->CreateSolidColorBrush(pal.cardFill, brCard.Put());
    rt->CreateSolidColorBrush(pal.cardHover, brHover.Put());
    rt->CreateSolidColorBrush(pal.ok, brOk.Put());
    rt->CreateSolidColorBrush(pal.warn, brWarn.Put());
    rt->CreateSolidColorBrush(pal.danger, brDanger.Put());

    gfx::DrawGlassCapsule(rt, D2D1::RectF(4.0f, 2.0f, kW - 4.0f, kH - 6.0f), 14.0f, pal);

    g_flyoutZones.clear();
    float pad = 16.0f;
    float y = 14.0f;

    // Header + Settings shortcut pill
    DrawTabularText(rt, dw, g_fmtBold.Get(), L"Clean Bar Control Center",
        D2D1::RectF(pad, y, kW - pad - 86.0f, y + 22.0f), brText.Get());
    D2D1_RECT_F settingsPill = D2D1::RectF(kW - pad - 80.0f, y - 1.0f, kW - pad, y + 21.0f);
    g_flyoutZones.push_back({FlyoutZoneId::OpenSettings, settingsPill});
    rt->FillRoundedRectangle(D2D1::RoundedRect(settingsPill, 6.0f, 6.0f),
        g_flyoutHovered == FlyoutZoneId::OpenSettings ? brHover.Get() : brCard.Get());
    gfx::DrawGearIcon(rt, settingsPill.left + 13.0f, y + 10.0f, brAccent.Get());
    DrawTabularText(rt, dw, g_fmtSmall.Get(), L"Settings",
        D2D1::RectF(settingsPill.left + 24.0f, settingsPill.top, settingsPill.right - 4.0f, settingsPill.bottom),
        brText.Get());
    y += 28.0f;

    // 1. Game Shield Card
    D2D1_RECT_F shieldCard = D2D1::RectF(pad, y, kW - pad, y + 78.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(shieldCard, 10.0f, 10.0f), brCard.Get());
    gfx::DrawShieldIcon(rt, fac, pad + 16.0f, y + 20.0f,
        shield.isGameSessionAlive ? brWarn.Get() : brOk.Get(), true);

    std::wstring shieldTitle = shield.isGameSessionAlive
        ? (L"Game Active: " + (shield.activeGameExe.empty() ? L"Fullscreen" : shield.activeGameExe))
        : (cfg.screenSpaceMode == ScreenSpaceMode::Overlay
            ? L"FSE Shield: Zero Work-Area Mode"
            : L"Smart AppBar: Desktop Mode");
    DrawTabularText(rt, dw, g_fmtBold.Get(), shieldTitle,
        D2D1::RectF(pad + 30.0f, y + 8.0f, kW - pad - 10.0f, y + 28.0f), brText.Get());

    D2D1_RECT_F btnMode = D2D1::RectF(pad + 10.0f, y + 38.0f, pad + 148.0f, y + 66.0f);
    D2D1_RECT_F btnAlt  = D2D1::RectF(pad + 154.0f, y + 38.0f, kW - pad - 10.0f, y + 66.0f);
    g_flyoutZones.push_back({FlyoutZoneId::ToggleScreenMode, btnMode});
    g_flyoutZones.push_back({FlyoutZoneId::ToggleAltTabHide, btnAlt});

    rt->FillRoundedRectangle(D2D1::RoundedRect(btnMode, 7.0f, 7.0f),
        g_flyoutHovered == FlyoutZoneId::ToggleScreenMode ? brHover.Get() : brCard.Get());
    rt->FillRoundedRectangle(D2D1::RoundedRect(btnAlt, 7.0f, 7.0f),
        g_flyoutHovered == FlyoutZoneId::ToggleAltTabHide ? brHover.Get() : brCard.Get());

    DrawTabularText(rt, dw, g_fmtSmall.Get(),
        cfg.screenSpaceMode == ScreenSpaceMode::Overlay ? L"Mode: Overlay" : L"Mode: Smart AppBar",
        D2D1::RectF(btnMode.left + 8.0f, btnMode.top, btnMode.right - 6.0f, btnMode.bottom), brAccent.Get());
    DrawTabularText(rt, dw, g_fmtSmall.Get(),
        cfg.hideDuringEntireGameSession ? L"Alt-Tab Hide: ON" : L"Alt-Tab Hide: OFF",
        D2D1::RectF(btnAlt.left + 8.0f, btnAlt.top, btnAlt.right - 6.0f, btnAlt.bottom),
        cfg.hideDuringEntireGameSession ? brWarn.Get() : brSub.Get());

    y += 88.0f;

    // 2. Volume Card
    audio::State aud = audio::GetCached();
    D2D1_RECT_F volCard = D2D1::RectF(pad, y, kW - pad, y + 58.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(volCard, 10.0f, 10.0f), brCard.Get());

    D2D1_RECT_F muteBtn = D2D1::RectF(pad + 8.0f, y + 10.0f, pad + 38.0f, y + 48.0f);
    g_flyoutZones.push_back({FlyoutZoneId::MuteButton, muteBtn});
    if (g_flyoutHovered == FlyoutZoneId::MuteButton) {
        rt->FillRoundedRectangle(D2D1::RoundedRect(muteBtn, 7.0f, 7.0f), brHover.Get());
    }
    gfx::DrawSpeakerIcon(rt, fac, pad + 23.0f, y + 30.0f, aud.volumePercent, aud.muted,
        brText.Get(), brDanger.Get());

    std::wstring devTitle = aud.deviceName.empty() ? L"Master Volume" : TruncateText(aud.deviceName, 26);
    DrawTabularText(rt, dw, g_fmtSmall.Get(), devTitle,
        D2D1::RectF(pad + 44.0f, y + 6.0f, kW - pad - 48.0f, y + 24.0f), brSub.Get());

    wchar_t volVal[16]{};
    swprintf_s(volVal, L"%d%%", aud.muted ? 0 : aud.volumePercent);
    DrawTabularText(rt, dw, g_fmtBold.Get(), volVal,
        D2D1::RectF(kW - pad - 44.0f, y + 6.0f, kW - pad - 8.0f, y + 24.0f), brText.Get());

    g_sliderTrackRect = D2D1::RectF(pad + 44.0f, y + 32.0f, kW - pad - 14.0f, y + 44.0f);
    g_flyoutZones.push_back({FlyoutZoneId::VolumeSlider,
        D2D1::RectF(g_sliderTrackRect.left - 4.0f, g_sliderTrackRect.top - 6.0f,
                    g_sliderTrackRect.right + 4.0f, g_sliderTrackRect.bottom + 6.0f)});

    D2D1_RECT_F barBg = D2D1::RectF(g_sliderTrackRect.left, y + 35.0f, g_sliderTrackRect.right, y + 41.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(barBg, 3.0f, 3.0f), brHover.Get());
    float frac = aud.muted ? 0.0f : (aud.volumePercent / 100.0f);
    float fillW = (barBg.right - barBg.left) * frac;
    if (fillW > 2.0f) {
        D2D1_RECT_F barFill = D2D1::RectF(barBg.left, barBg.top, barBg.left + fillW, barBg.bottom);
        rt->FillRoundedRectangle(D2D1::RoundedRect(barFill, 3.0f, 3.0f), brAccent.Get());
    }
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(barBg.left + fillW, y + 38.0f), 6.0f, 6.0f), brText.Get());

    y += 68.0f;

    // 3. Media & Telemetry Summary Card
    media::State med = media::GetCached();
    telemetry::Snapshot telem = telemetry::GetSnapshot();
    D2D1_RECT_F infoCard = D2D1::RectF(pad, y, kW - pad, y + 66.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(infoCard, 10.0f, 10.0f), brCard.Get());

    if (med.active) {
        std::wstring mline = TruncateText(med.title, 26);
        std::wstring msub  = med.artist.empty() ? L"Media Playing" : TruncateText(med.artist, 28);
        DrawTabularText(rt, dw, g_fmtBold.Get(), mline,
            D2D1::RectF(pad + 12.0f, y + 6.0f, kW - pad - 96.0f, y + 26.0f), brText.Get());
        DrawTabularText(rt, dw, g_fmtSmall.Get(), msub,
            D2D1::RectF(pad + 12.0f, y + 24.0f, kW - pad - 96.0f, y + 40.0f), brSub.Get());

        D2D1_RECT_F bPrev = D2D1::RectF(kW - pad - 92.0f, y + 10.0f, kW - pad - 64.0f, y + 38.0f);
        D2D1_RECT_F bPlay = D2D1::RectF(kW - pad - 62.0f, y + 10.0f, kW - pad - 34.0f, y + 38.0f);
        D2D1_RECT_F bNext = D2D1::RectF(kW - pad - 32.0f, y + 10.0f, kW - pad - 4.0f,  y + 38.0f);
        g_flyoutZones.push_back({FlyoutZoneId::MediaPrev, bPrev});
        g_flyoutZones.push_back({FlyoutZoneId::MediaPlayPause, bPlay});
        g_flyoutZones.push_back({FlyoutZoneId::MediaNext, bNext});

        for (auto [zid, br] : {std::pair{FlyoutZoneId::MediaPrev, bPrev},
                               {FlyoutZoneId::MediaPlayPause, bPlay},
                               {FlyoutZoneId::MediaNext, bNext}}) {
            if (g_flyoutHovered == zid) {
                rt->FillRoundedRectangle(D2D1::RoundedRect(br, 6.0f, 6.0f), brHover.Get());
            }
        }
        gfx::DrawMediaGlyph(rt, fac, (bPrev.left + bPrev.right) * 0.5f, (bPrev.top + bPrev.bottom) * 0.5f, 0, brText.Get());
        gfx::DrawMediaGlyph(rt, fac, (bPlay.left + bPlay.right) * 0.5f, (bPlay.top + bPlay.bottom) * 0.5f, med.playing ? 2 : 1, brAccent.Get());
        gfx::DrawMediaGlyph(rt, fac, (bNext.left + bNext.right) * 0.5f, (bNext.top + bNext.bottom) * 0.5f, 3, brText.Get());
    } else {
        DrawTabularText(rt, dw, g_fmtBold.Get(), L"System Telemetry",
            D2D1::RectF(pad + 12.0f, y + 8.0f, kW - pad - 110.0f, y + 26.0f), brText.Get());
        if (cfg.showWeather) {
            weather::WeatherSnapshot wth = weather::GetCached();
            if (wth.hasData) {
                std::wstring wSum = TruncateText(wth.cityDisplay, 14) + L" \u00B7 " + FormatTemp(wth.tempC, cfg.weatherFahrenheit, true);
                float ww = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), wSum);
                DrawTabularText(rt, dw, g_fmtSmall.Get(), wSum,
                    D2D1::RectF(kW - pad - 12.0f - ww, y + 8.0f, kW - pad - 10.0f, y + 26.0f), brAccent.Get());
            }
        }
    }

    std::wstring tline = L"CPU " + std::to_wstring(telem.cpuPercent) + L"%";
    if (cfg.showTemps && telem.cpuTempC >= 0) {
        tline += L" (" + FormatTemp(telem.cpuTempC, cfg.tempFahrenheit, true) + L")";
    }
    if (cfg.showTemps && telem.gpuTempC >= 0) {
        tline += L"  \u00B7  GPU " + FormatTemp(telem.gpuTempC, cfg.tempFahrenheit, true);
    }
    wchar_t ramNet[64]{};
    swprintf_s(ramNet, L"  \u00B7  RAM %.0f/%.0fG  \u00B7  \u2193%s",
        telem.ramUsedGb, telem.ramTotalGb, FormatNetRate(telem.netDownKBps).c_str());
    tline += ramNet;
    DrawTabularText(rt, dw, g_fmtSmall.Get(), tline,
        D2D1::RectF(pad + 12.0f, y + 42.0f, kW - pad - 12.0f, y + 60.0f), brSub.Get());

    y += 76.0f;

    // 4. Quick Action Buttons Row
    struct Act { FlyoutZoneId id; const wchar_t* label; };
    Act acts[4] = {
        {FlyoutZoneId::ActionTaskMgr, L"Task Mgr"},
        {FlyoutZoneId::ActionSound,   L"Sound"},
        {FlyoutZoneId::ActionDisplay, L"Display"},
        {FlyoutZoneId::ActionLock,    L"Lock"}
    };
    float btnW = (kW - pad * 2.0f - 18.0f) / 4.0f;
    for (int i = 0; i < 4; ++i) {
        float bx = pad + i * (btnW + 6.0f);
        D2D1_RECT_F br = D2D1::RectF(bx, y, bx + btnW, y + 32.0f);
        g_flyoutZones.push_back({acts[i].id, br});
        rt->FillRoundedRectangle(D2D1::RoundedRect(br, 8.0f, 8.0f),
            g_flyoutHovered == acts[i].id ? brHover.Get() : brCard.Get());
        float tw = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), acts[i].label);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), acts[i].label,
            D2D1::RectF(bx + std::max(4.0f, (btnW - tw) * 0.5f), y, bx + btnW - 4.0f, y + 32.0f),
            acts[i].id == FlyoutZoneId::ActionLock ? brWarn.Get() : brText.Get());
    }

    HRESULT hrEnd = rt->EndDraw();
    if (hrEnd == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_flyoutSurface.dcTarget.Reset();
        g_flyoutSurface.EnsureTarget();
    }

    ApplyUncloakAndShowTopmost(g_flyoutHwnd);
    POINT ptDst{dstX, dstY};
    SIZE sz{wPx, hPx};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_flyoutHwnd, nullptr, &ptDst, &sz, g_flyoutSurface.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

void CloseMusicPopup() {
    if (!g_musicOpen) return;
    g_musicOpen = false;
    g_musicHovered = MusicZoneId::None;
    if (g_musicHwnd && IsWindow(g_musicHwnd)) {
        KillTimer(g_musicHwnd, TIMER_MUSIC_CHECK);
        ApplyCloakAndHide(g_musicHwnd);
    }
}

std::wstring FormatMmSs(double sec) {
    int total = std::max(0, static_cast<int>(std::floor(sec)));
    int m = total / 60;
    int s = total % 60;
    wchar_t buf[24]{};
    swprintf_s(buf, L"%d:%02d", m, s);
    return buf;
}

void RenderMusicPopup() {
    if (!g_musicOpen || !g_musicHwnd || !IsWindow(g_musicHwnd)) return;

    Config cfg = SnapshotConfig();
    gameshield::ShieldState shield = gameshield::GetState();
    media::State med = media::GetCached();
    if (shield.isGameForeground || !med.active) {
        CloseMusicPopup();
        return;
    }

    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;
    double scale = GetMonitorScale(mon);

    if (!g_musicSurface.Init()) return;
    EnsureTextFormats(cfg);

    constexpr float kW = 330.0f;
    constexpr float kH = 204.0f;
    int wPx = static_cast<int>(std::lround(kW * scale));
    int hPx = static_cast<int>(std::lround(kH * scale));
    if (!g_musicSurface.Resize(wPx, hPx)) return;

    float monW_Dip = static_cast<float>((rcMon.right - rcMon.left) / scale);
    float desiredX = std::clamp(g_musicAnchorCenterDip - kW * 0.5f, 8.0f, std::max(8.0f, monW_Dip - kW - 8.0f));
    float topOff = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.topOffsetDip);
    float desiredY = topOff + cfg.barHeightDip + 8.0f;

    int dstX = rcMon.left + static_cast<int>(std::lround(desiredX * scale));
    int dstY = rcMon.top + static_cast<int>(std::lround(desiredY * scale));

    auto* rt = g_musicSurface.dcTarget.Get();
    auto* dw = g_musicSurface.dwriteFactory.Get();
    auto* fac = g_musicSurface.d2dFactory.Get();
    RECT bindRc{0, 0, wPx, hPx};
    if (FAILED(rt->BindDC(g_musicSurface.memDC, &bindRc))) return;

    rt->SetDpi(static_cast<float>(96.0 * scale), static_cast<float>(96.0 * scale));
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    Palette pal = BuildPalette(cfg);
    ComPtr<ID2D1SolidColorBrush> brText, brSub, brAccent, brCard, brHover, brDiv;
    rt->CreateSolidColorBrush(pal.textPrimary, brText.Put());
    rt->CreateSolidColorBrush(pal.textSecondary, brSub.Put());
    rt->CreateSolidColorBrush(pal.accent, brAccent.Put());
    rt->CreateSolidColorBrush(pal.cardFill, brCard.Put());
    rt->CreateSolidColorBrush(pal.cardHover, brHover.Put());
    rt->CreateSolidColorBrush(pal.divider, brDiv.Put());

    D2D1_COLOR_F rimCol = pal.accent;
    rimCol.a = med.playing ? 0.35f : pal.border.a;
    gfx::DrawGlassCapsule(rt, D2D1::RectF(4.0f, 2.0f, kW - 4.0f, kH - 6.0f), 14.0f, pal, &rimCol);

    g_musicZones.clear();
    float pad = 16.0f;
    float artSz = 84.0f;
    D2D1_RECT_F artRc = D2D1::RectF(pad, 16.0f, pad + artSz, 16.0f + artSz);

    ID2D1Bitmap* cov = g_musicSurface.GetCoverBitmap(med.coverRevision, med.coverBytes);
    if (cov) {
        gfx::DrawRoundedBitmap(rt, fac, cov, artRc, 10.0f);
        ComPtr<ID2D1SolidColorBrush> artRim;
        rt->CreateSolidColorBrush(pal.border, artRim.Put());
        if (artRim) rt->DrawRoundedRectangle(D2D1::RoundedRect(artRc, 10.0f, 10.0f), artRim.Get(), 1.0f);
    } else {
        rt->FillRoundedRectangle(D2D1::RoundedRect(artRc, 10.0f, 10.0f), brCard.Get());
        gfx::DrawMediaGlyph(rt, fac, (artRc.left + artRc.right) * 0.5f, (artRc.top + artRc.bottom) * 0.5f,
            med.playing ? 2 : 1, brAccent.Get());
    }

    // Track Metadata (Right of artwork)
    float tx = pad + artSz + 14.0f;
    float tw = kW - pad - tx;

    // Status pill + Control Center button
    DrawTabularText(rt, dw, g_fmtSmall.Get(), med.playing ? L"NOW PLAYING" : L"PAUSED",
        D2D1::RectF(tx, 16.0f, tx + 96.0f, 32.0f), med.playing ? brAccent.Get() : brSub.Get());

    D2D1_RECT_F ccBtn = D2D1::RectF(kW - pad - 56.0f, 15.0f, kW - pad, 33.0f);
    g_musicZones.push_back({MusicZoneId::OpenControlCenter, ccBtn});
    rt->FillRoundedRectangle(D2D1::RoundedRect(ccBtn, 6.0f, 6.0f),
        g_musicHovered == MusicZoneId::OpenControlCenter ? brHover.Get() : brCard.Get());
    DrawTabularText(rt, dw, g_fmtSmall.Get(), L"Audio",
        D2D1::RectF(ccBtn.left + 12.0f, ccBtn.top, ccBtn.right - 4.0f, ccBtn.bottom), brSub.Get());

    // Title (up to 2 wrapped lines)
    std::wstring title = med.title.empty() ? L"Unknown Track" : med.title;
    {
        ComPtr<IDWriteTextFormat> fmtWrap;
        const wchar_t* font = cfg.fontFamily.empty() ? L"Segoe UI" : cfg.fontFamily.c_str();
        if (FAILED(dw->CreateTextFormat(font, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.5f, L"", fmtWrap.Put()))) {
            dw->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.5f, L"", fmtWrap.Put());
        }
        if (fmtWrap) {
            fmtWrap->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
            DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            ComPtr<IDWriteInlineObject> ell;
            dw->CreateEllipsisTrimmingSign(fmtWrap.Get(), ell.Put());
            fmtWrap->SetTrimming(&trim, ell.Get());
            rt->DrawText(title.c_str(), static_cast<UINT32>(title.size()), fmtWrap.Get(),
                D2D1::RectF(tx, 34.0f, tx + tw, 70.0f), brText.Get());
        }
    }

    std::wstring artist = med.artist.empty() ? L"Unknown Artist" : TruncateText(med.artist, 28);
    DrawTabularText(rt, dw, g_fmtMain.Get(), artist,
        D2D1::RectF(tx, 70.0f, tx + tw, 88.0f), brSub.Get());

    if (!med.album.empty()) {
        std::wstring alb = TruncateText(med.album, 30);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), alb,
            D2D1::RectF(tx, 88.0f, tx + tw, 104.0f), brSub.Get());
    }

    // Progress Bar & Time Stamps
    float progY = 114.0f;
    double dur = med.durationSec;
    double pos = media::GetInterpolatedPositionSec(med);
    if (dur > 0.0) {
        std::wstring tLeft = FormatMmSs(pos);
        std::wstring tRight = FormatMmSs(dur);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), tLeft,
            D2D1::RectF(pad, progY, pad + 40.0f, progY + 16.0f), brSub.Get());
        float rw = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), tRight);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), tRight,
            D2D1::RectF(kW - pad - rw - 2.0f, progY, kW - pad, progY + 16.0f), brSub.Get());

        D2D1_RECT_F barBg = D2D1::RectF(pad, progY + 20.0f, kW - pad, progY + 24.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(barBg, 2.0f, 2.0f), brHover.Get());
        float frac = static_cast<float>(std::clamp(pos / dur, 0.0, 1.0));
        float fw = (barBg.right - barBg.left) * frac;
        if (fw > 2.0f) {
            rt->FillRoundedRectangle(D2D1::RoundedRect(
                D2D1::RectF(barBg.left, barBg.top, barBg.left + fw, barBg.bottom), 2.0f, 2.0f), brAccent.Get());
        }
    } else {
        rt->DrawLine(D2D1::Point2F(pad, progY + 14.0f), D2D1::Point2F(kW - pad, progY + 14.0f), brDiv.Get(), 1.0f);
    }

    // Transport Controls Row
    float ctrlY = 148.0f;
    float cx = kW * 0.5f;
    D2D1_RECT_F bPrev = D2D1::RectF(cx - 72.0f, ctrlY, cx - 34.0f, ctrlY + 36.0f);
    D2D1_RECT_F bPlay = D2D1::RectF(cx - 22.0f, ctrlY - 2.0f, cx + 22.0f, ctrlY + 38.0f);
    D2D1_RECT_F bNext = D2D1::RectF(cx + 34.0f, ctrlY, cx + 72.0f, ctrlY + 36.0f);

    g_musicZones.push_back({MusicZoneId::Prev, bPrev});
    g_musicZones.push_back({MusicZoneId::PlayPause, bPlay});
    g_musicZones.push_back({MusicZoneId::Next, bNext});

    rt->FillRoundedRectangle(D2D1::RoundedRect(bPrev, 10.0f, 10.0f),
        g_musicHovered == MusicZoneId::Prev ? brHover.Get() : brCard.Get());
    rt->FillRoundedRectangle(D2D1::RoundedRect(bNext, 10.0f, 10.0f),
        g_musicHovered == MusicZoneId::Next ? brHover.Get() : brCard.Get());

    D2D1_COLOR_F playBg = pal.accent;
    playBg.a = (g_musicHovered == MusicZoneId::PlayPause) ? 0.95f : 0.80f;
    ComPtr<ID2D1SolidColorBrush> brPlayBg, brPlayFg;
    rt->CreateSolidColorBrush(playBg, brPlayBg.Put());
    rt->CreateSolidColorBrush(MakeColor(12, 16, 24, 0.98f), brPlayFg.Put());
    rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F((bPlay.left + bPlay.right) * 0.5f,
        (bPlay.top + bPlay.bottom) * 0.5f), 20.0f, 20.0f), brPlayBg ? brPlayBg.Get() : brAccent.Get());

    gfx::DrawMediaGlyph(rt, fac, (bPrev.left + bPrev.right) * 0.5f, (bPrev.top + bPrev.bottom) * 0.5f, 0, brText.Get());
    gfx::DrawMediaGlyph(rt, fac, (bPlay.left + bPlay.right) * 0.5f, (bPlay.top + bPlay.bottom) * 0.5f,
        med.playing ? 2 : 1, brPlayFg ? brPlayFg.Get() : brText.Get());
    gfx::DrawMediaGlyph(rt, fac, (bNext.left + bNext.right) * 0.5f, (bNext.top + bNext.bottom) * 0.5f, 3, brText.Get());

    HRESULT hrEnd = rt->EndDraw();
    if (hrEnd == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_musicSurface.dcTarget.Reset();
        g_musicSurface.EnsureTarget();
    }

    ApplyUncloakAndShowTopmost(g_musicHwnd);
    POINT ptDst{dstX, dstY};
    SIZE sz{wPx, hPx};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_musicHwnd, nullptr, &ptDst, &sz, g_musicSurface.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

void ToggleMusicPopup(float anchorCenterDip) {
    if (g_musicOpen) {
        CloseMusicPopup();
        return;
    }
    CloseFlyout();
    CloseWeatherPopup();
    g_musicAnchorCenterDip = anchorCenterDip;
    g_musicOpen = true;
    RenderMusicPopup();
    SetTimer(g_musicHwnd, TIMER_MUSIC_CHECK, 60, nullptr);
}

MusicZoneId HitTestMusic(int xPx, int yPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float y = static_cast<float>(yPx / s);
    for (const auto& z : g_musicZones) {
        if (x >= z.rect.left && x <= z.rect.right && y >= z.rect.top && y <= z.rect.bottom) {
            return z.id;
        }
    }
    return MusicZoneId::None;
}

void ToggleFlyout(float anchorCenterDip);
void RefreshBarNow();
void OpenSettingsWindowAtTab(int tab);

void CloseWeatherPopup() {
    if (!g_weatherOpen) return;
    g_weatherOpen = false;
    g_weatherHovered = WeatherZoneId::None;
    if (g_weatherHwnd && IsWindow(g_weatherHwnd)) {
        KillTimer(g_weatherHwnd, TIMER_WEATHER_CHECK);
        ApplyCloakAndHide(g_weatherHwnd);
    }
}

void RenderWeatherPopup() {
    if (!g_weatherOpen || !g_weatherHwnd || !IsWindow(g_weatherHwnd)) return;

    Config cfg = SnapshotConfig();
    gameshield::ShieldState shield = gameshield::GetState();
    if (shield.isGameForeground || !cfg.showWeather) {
        CloseWeatherPopup();
        return;
    }

    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;
    double scale = GetMonitorScale(mon);

    if (!g_weatherSurface.Init()) return;
    EnsureTextFormats(cfg);

    constexpr float kW = 308.0f;
    constexpr float kH = 194.0f;
    int wPx = static_cast<int>(std::lround(kW * scale));
    int hPx = static_cast<int>(std::lround(kH * scale));
    if (!g_weatherSurface.Resize(wPx, hPx)) return;

    float monW_Dip = static_cast<float>((rcMon.right - rcMon.left) / scale);
    float desiredX = std::clamp(g_weatherAnchorCenterDip - kW * 0.5f, 8.0f, std::max(8.0f, monW_Dip - kW - 8.0f));
    float topOff = (cfg.barLayout == BarLayout::Strip) ? 0.0f : static_cast<float>(cfg.topOffsetDip);
    float desiredY = topOff + cfg.barHeightDip + 8.0f;

    int dstX = rcMon.left + static_cast<int>(std::lround(desiredX * scale));
    int dstY = rcMon.top + static_cast<int>(std::lround(desiredY * scale));

    auto* rt = g_weatherSurface.dcTarget.Get();
    auto* dw = g_weatherSurface.dwriteFactory.Get();
    auto* fac = g_weatherSurface.d2dFactory.Get();
    RECT bindRc{0, 0, wPx, hPx};
    if (FAILED(rt->BindDC(g_weatherSurface.memDC, &bindRc))) return;

    rt->SetDpi(static_cast<float>(96.0 * scale), static_cast<float>(96.0 * scale));
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    Palette pal = BuildPalette(cfg);
    ComPtr<ID2D1SolidColorBrush> brText, brSub, brAccent, brCard, brHover, brWarn, brSun;
    rt->CreateSolidColorBrush(pal.textPrimary, brText.Put());
    rt->CreateSolidColorBrush(pal.textSecondary, brSub.Put());
    rt->CreateSolidColorBrush(pal.accent, brAccent.Put());
    rt->CreateSolidColorBrush(pal.cardFill, brCard.Put());
    rt->CreateSolidColorBrush(pal.cardHover, brHover.Put());
    rt->CreateSolidColorBrush(pal.warn, brWarn.Put());
    rt->CreateSolidColorBrush(MakeColor(251, 191, 36, 0.96f), brSun.Put());

    g_weatherZones.clear();

    D2D1_RECT_F full = D2D1::RectF(1.0f, 1.0f, kW - 1.0f, kH - 1.0f);
    gfx::DrawGlassCapsule(rt, full, 14.0f, pal);

    weather::WeatherSnapshot wth = weather::GetCached();
    float pad = 16.0f;
    float y = 14.0f;

    // Header: City + Unit Toggle Badge
    std::wstring cityTitle = wth.cityDisplay.empty() ? L"Weather" : TruncateText(wth.cityDisplay, 24);
    DrawTabularText(rt, dw, g_fmtBold.Get(), cityTitle,
        D2D1::RectF(pad, y, kW - pad - 54.0f, y + 22.0f), brText.Get());

    D2D1_RECT_F unitBtn = D2D1::RectF(kW - pad - 44.0f, y - 1.0f, kW - pad, y + 21.0f);
    g_weatherZones.push_back({WeatherZoneId::ToggleUnit, unitBtn});
    rt->FillRoundedRectangle(D2D1::RoundedRect(unitBtn, 6.0f, 6.0f),
        g_weatherHovered == WeatherZoneId::ToggleUnit ? brHover.Get() : brCard.Get());
    std::wstring unitTxt = cfg.weatherFahrenheit ? L"\u00B0F" : L"\u00B0C";
    float uw = gfx::MeasureTextWidth(dw, g_fmtBold.Get(), unitTxt);
    DrawTabularText(rt, dw, g_fmtBold.Get(), unitTxt,
        D2D1::RectF(unitBtn.left + (44.0f - uw) * 0.5f, unitBtn.top, unitBtn.right - 2.0f, unitBtn.bottom), brAccent.Get());

    y += 28.0f;

    // Hero Weather Card
    D2D1_RECT_F heroCard = D2D1::RectF(pad, y, kW - pad, y + 96.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(heroCard, 10.0f, 10.0f), brCard.Get());

    gfx::DrawWeatherIcon(rt, fac, pad + 30.0f, y + 36.0f,
        wth.hasData ? wth.wmoCode : 2, wth.isDay, 2.0f,
        brText.Get(), brSun ? brSun.Get() : brWarn.Get(), brAccent.Get());

    ComPtr<IDWriteTextFormat> fmtTempBig;
    dw->CreateTextFormat(cfg.fontFamily.empty() ? L"Segoe UI" : cfg.fontFamily.c_str(),
        nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
        24.0f, L"", fmtTempBig.Put());

    if (wth.hasData) {
        std::wstring bigTemp = FormatTemp(wth.tempC, cfg.weatherFahrenheit, true);
        if (fmtTempBig) {
            fmtTempBig->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            DrawTabularText(rt, dw, fmtTempBig.Get(), bigTemp,
                D2D1::RectF(pad + 64.0f, y + 10.0f, kW - pad - 10.0f, y + 40.0f), brText.Get());
        }
        std::wstring cond = wth.conditionText.empty() ? L"Clear" : wth.conditionText;
        DrawTabularText(rt, dw, g_fmtMain.Get(), cond,
            D2D1::RectF(pad + 64.0f, y + 42.0f, kW - pad - 10.0f, y + 60.0f), brAccent.Get());

        wchar_t statsBuf[96]{};
        swprintf_s(statsBuf, L"Feels %s  \u00B7  Humid %d%%  \u00B7  Wind %.0f km/h",
            FormatTemp(wth.feelsLikeC, cfg.weatherFahrenheit, true).c_str(),
            wth.humidityPct, wth.windKmh);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), statsBuf,
            D2D1::RectF(pad + 12.0f, y + 68.0f, kW - pad - 10.0f, y + 88.0f), brSub.Get());
    } else {
        std::wstring msg = wth.hasError ? (wth.errorText.empty() ? L"Weather unavailable" : wth.errorText)
                                        : L"Fetching local weather\u2026";
        DrawTabularText(rt, dw, g_fmtBold.Get(), msg,
            D2D1::RectF(pad + 64.0f, y + 22.0f, kW - pad - 10.0f, y + 46.0f),
            wth.hasError ? brWarn.Get() : brSub.Get());
        std::wstring hint = L"Query: " + (wth.queryCity.empty() ? L"auto" : wth.queryCity);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), hint,
            D2D1::RectF(pad + 64.0f, y + 46.0f, kW - pad - 10.0f, y + 68.0f), brSub.Get());
    }

    y += 106.0f;

    // Footer Buttons: Change City + Refresh
    float btnW = (kW - pad * 2.0f - 8.0f) * 0.5f;
    D2D1_RECT_F bCity = D2D1::RectF(pad, y, pad + btnW, y + 32.0f);
    D2D1_RECT_F bRefr = D2D1::RectF(pad + btnW + 8.0f, y, kW - pad, y + 32.0f);
    g_weatherZones.push_back({WeatherZoneId::ChangeCity, bCity});
    g_weatherZones.push_back({WeatherZoneId::Refresh, bRefr});

    rt->FillRoundedRectangle(D2D1::RoundedRect(bCity, 8.0f, 8.0f),
        g_weatherHovered == WeatherZoneId::ChangeCity ? brHover.Get() : brCard.Get());
    rt->FillRoundedRectangle(D2D1::RoundedRect(bRefr, 8.0f, 8.0f),
        g_weatherHovered == WeatherZoneId::Refresh ? brHover.Get() : brCard.Get());

    std::wstring lblCity = L"Change City";
    std::wstring lblRefr = wth.isLoading ? L"Updating\u2026" : (wth.updatedTimeStr.empty() ? L"Refresh" : L"Refresh (" + wth.updatedTimeStr + L")");
    float wc = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), lblCity);
    float wr = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), lblRefr);
    DrawTabularText(rt, dw, g_fmtSmall.Get(), lblCity,
        D2D1::RectF(bCity.left + std::max(4.0f, (btnW - wc) * 0.5f), y, bCity.right - 4.0f, y + 32.0f), brAccent.Get());
    DrawTabularText(rt, dw, g_fmtSmall.Get(), lblRefr,
        D2D1::RectF(bRefr.left + std::max(4.0f, (btnW - wr) * 0.5f), y, bRefr.right - 4.0f, y + 32.0f), brText.Get());

    HRESULT hrEnd = rt->EndDraw();
    if (hrEnd == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_weatherSurface.dcTarget.Reset();
        g_weatherSurface.EnsureTarget();
    }

    ApplyUncloakAndShowTopmost(g_weatherHwnd);
    POINT ptDst{dstX, dstY};
    SIZE sz{wPx, hPx};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_weatherHwnd, nullptr, &ptDst, &sz, g_weatherSurface.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

void ToggleWeatherPopup(float anchorCenterDip) {
    if (g_weatherOpen) {
        CloseWeatherPopup();
        return;
    }
    CloseFlyout();
    CloseMusicPopup();
    g_weatherAnchorCenterDip = anchorCenterDip;
    g_weatherOpen = true;
    RenderWeatherPopup();
    SetTimer(g_weatherHwnd, TIMER_WEATHER_CHECK, 60, nullptr);
}

WeatherZoneId HitTestWeather(int xPx, int yPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float y = static_cast<float>(yPx / s);
    for (const auto& z : g_weatherZones) {
        if (x >= z.rect.left && x <= z.rect.right && y >= z.rect.top && y <= z.rect.bottom) {
            return z.id;
        }
    }
    return WeatherZoneId::None;
}

LRESULT CALLBACK WeatherWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_TIMER:
            if (wParam == TIMER_WEATHER_CHECK && g_weatherOpen) {
                if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
                    CloseWeatherPopup();
                    return 0;
                }
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
                    POINT pt{};
                    GetCursorPos(&pt);
                    RECT rWth{}, rBar{};
                    GetWindowRect(hwnd, &rWth);
                    GetWindowRect(g_barHwnd, &rBar);
                    if (!PtInRect(&rWth, pt) && !PtInRect(&rBar, pt)) {
                        CloseWeatherPopup();
                    }
                }
                return 0;
            }
            break;

        case WM_MOUSEMOVE: {
            WeatherZoneId z = HitTestWeather(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (z != g_weatherHovered) {
                g_weatherHovered = z;
                RenderWeatherPopup();
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            WeatherZoneId z = HitTestWeather(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            switch (z) {
                case WeatherZoneId::Refresh:
                    weather::TriggerRefresh();
                    RenderWeatherPopup();
                    break;
                case WeatherZoneId::ToggleUnit: {
                    bool nextF = !SnapshotConfig().weatherFahrenheit;
                    SetIntOverride(L"ov.weatherFahrenheit", nextF ? 1 : 0);
                    LoadConfig();
                    RefreshBarNow();
                    RenderWeatherPopup();
                    break;
                }
                case WeatherZoneId::ChangeCity:
                    CloseWeatherPopup();
                    OpenSettingsWindowAtTab(4);
                    break;
                default:
                    break;
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MusicWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_TIMER:
            if (wParam == TIMER_MUSIC_CHECK && g_musicOpen) {
                if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
                    CloseMusicPopup();
                    return 0;
                }
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
                    POINT pt{};
                    GetCursorPos(&pt);
                    RECT rMus{}, rBar{};
                    GetWindowRect(hwnd, &rMus);
                    GetWindowRect(g_barHwnd, &rBar);
                    if (!PtInRect(&rMus, pt) && !PtInRect(&rBar, pt)) {
                        CloseMusicPopup();
                    }
                }
                return 0;
            }
            break;

        case WM_MOUSEMOVE: {
            MusicZoneId z = HitTestMusic(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (z != g_musicHovered) {
                g_musicHovered = z;
                RenderMusicPopup();
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            MusicZoneId z = HitTestMusic(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            switch (z) {
                case MusicZoneId::Prev:
                    media::SendCommand(media::Command::Previous);
                    break;
                case MusicZoneId::PlayPause:
                    media::SendCommand(media::Command::PlayPause);
                    break;
                case MusicZoneId::Next:
                    media::SendCommand(media::Command::Next);
                    break;
                case MusicZoneId::OpenControlCenter:
                    CloseMusicPopup();
                    ToggleFlyout(g_musicAnchorCenterDip);
                    break;
                default:
                    break;
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            Config cfg = SnapshotConfig();
            audio::StepVolume(delta > 0 ? cfg.volumeStepPercent : -cfg.volumeStepPercent);
            RefreshBarNow();
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ToggleFlyout(float anchorCenterDip) {
    if (g_flyoutOpen) {
        CloseFlyout();
        return;
    }
    CloseMusicPopup();
    CloseWeatherPopup();
    g_flyoutAnchorCenterDip = anchorCenterDip;
    g_flyoutOpen = true;
    RenderFlyout();
    SetTimer(g_flyoutHwnd, TIMER_FLYOUT_CHECK, 60, nullptr);
}

void SendWinKeyCombo(WORD vkSecond = 0) {
    INPUT inputs[4]{};
    int n = 0;
    inputs[n].type = INPUT_KEYBOARD;
    inputs[n].ki.wVk = VK_LWIN;
    ++n;
    if (vkSecond) {
        inputs[n].type = INPUT_KEYBOARD;
        inputs[n].ki.wVk = vkSecond;
        ++n;
        inputs[n].type = INPUT_KEYBOARD;
        inputs[n].ki.wVk = vkSecond;
        inputs[n].ki.dwFlags = KEYEVENTF_KEYUP;
        ++n;
    }
    inputs[n].type = INPUT_KEYBOARD;
    inputs[n].ki.wVk = VK_LWIN;
    inputs[n].ki.dwFlags = KEYEVENTF_KEYUP;
    ++n;
    SendInput(static_cast<UINT>(n), inputs, sizeof(INPUT));
}

ZoneId HitTestBar(int xPx, int yPx, float* outCenterDip = nullptr) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float y = static_cast<float>(yPx / s);
    for (const auto& z : g_barZones) {
        if (x >= z.rect.left && x <= z.rect.right && y >= z.rect.top && y <= z.rect.bottom) {
            if (outCenterDip) *outCenterDip = (z.rect.left + z.rect.right) * 0.5f;
            return z.id;
        }
    }
    return ZoneId::None;
}

FlyoutZoneId HitTestFlyout(int xPx, int yPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float y = static_cast<float>(yPx / s);
    for (const auto& z : g_flyoutZones) {
        if (x >= z.rect.left && x <= z.rect.right && y >= z.rect.top && y <= z.rect.bottom) {
            return z.id;
        }
    }
    return FlyoutZoneId::None;
}

void UpdateSliderFromMouseX(int xPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float span = g_sliderTrackRect.right - g_sliderTrackRect.left;
    if (span <= 1.0f) return;
    float t = std::clamp((x - g_sliderTrackRect.left) / span, 0.0f, 1.0f);
    audio::SetVolumePercent(static_cast<int>(std::lround(t * 100.0f)));
    RenderFlyout();
    PostMessageW(g_barHwnd, WM_AETHER_REDRAW, 0, 0);
}

// ============================================================================
// Dedicated Settings Window ("Clean Bar Settings")
// ============================================================================
enum class SettingsPage { Appearance = 0, Layout = 1, Gaming = 2, Modules = 3, Weather = 4 };

enum class SettingsAct {
    None = 0,
    TitleDrag,
    CloseWin,
    SelectPage,
    ResetAll,
    SetTheme,
    SetAccent,
    SetFont,
    OpacitySlider,
    SetLayout,
    SetMonitor,
    StepHeight,
    StepTopOffset,
    StepSideMargin,
    StepRadius,
    SetScreenMode,
    SetDodgeMode,
    StepVolStep,
    ToggleFlag,
    FocusCityInput,
    ApplyCity,
    SetCityPreset,
    RefreshWeather
};

enum class BoolOpt {
    HideAltTab = 0,
    ShowLauncher,
    ShowActiveApp,
    ShowClock,
    Clock24Hour,
    ShowSeconds,
    ShowDate,
    ShowMedia,
    ShowCpuRam,
    ShowGpu,
    ShowTemps,
    TempFahrenheit,
    ShowWeather,
    WeatherFahrenheit,
    ShowNetwork,
    ShowBattery,
    ShowVolume,
    ShowGameShield,
    ShowSettings
};

struct SettingsZone {
    SettingsAct act = SettingsAct::None;
    int param = 0;
    D2D1_RECT_F rect{};
};

SettingsPage g_settingsPage = SettingsPage::Appearance;
std::vector<SettingsZone> g_settingsZones;
int g_settingsHoverIdx = -1;
D2D1_RECT_F g_opacitySliderRect{};
bool g_draggingOpacity = false;
int g_settingsPosX = -1;
int g_settingsPosY = -1;
bool g_editingWeatherCity = false;
std::wstring g_weatherCityEdit = L"auto";

void RefreshBarNow();

void RenderSettingsWindow() {
    if (!g_settingsOpen || !g_settingsHwnd || !IsWindow(g_settingsHwnd)) return;

    Config cfg = SnapshotConfig();
    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    RECT rcMon{}, rcWork{};
    if (!GetMonitorBounds(mon, rcMon, rcWork)) return;
    double scale = GetMonitorScale(mon);

    if (!g_settingsSurface.Init()) return;
    EnsureTextFormats(cfg);

    constexpr float kW = 660.0f;
    constexpr float kH = 472.0f;
    int wPx = static_cast<int>(std::lround(kW * scale));
    int hPx = static_cast<int>(std::lround(kH * scale));
    if (!g_settingsSurface.Resize(wPx, hPx)) return;

    if (g_settingsPosX < 0 || g_settingsPosY < 0) {
        g_settingsPosX = rcMon.left + ((rcMon.right - rcMon.left) - wPx) / 2;
        g_settingsPosY = rcMon.top + ((rcMon.bottom - rcMon.top) - hPx) / 2;
    }

    auto* rt = g_settingsSurface.dcTarget.Get();
    auto* dw = g_settingsSurface.dwriteFactory.Get();
    auto* fac = g_settingsSurface.d2dFactory.Get();
    RECT bindRc{0, 0, wPx, hPx};
    if (FAILED(rt->BindDC(g_settingsSurface.memDC, &bindRc))) return;

    rt->SetDpi(static_cast<float>(96.0 * scale), static_cast<float>(96.0 * scale));
    rt->BeginDraw();
    rt->Clear(D2D1::ColorF(0, 0, 0, 0));

    Palette pal = BuildPalette(cfg);
    // Keep settings panel readable at >= 94% opacity
    pal.bgTop.a = std::max(pal.bgTop.a, 0.94f);
    pal.bgBottom.a = std::max(pal.bgBottom.a, 0.96f);

    ComPtr<ID2D1SolidColorBrush> brText, brSub, brAccent, brCard, brHover, brOk, brWarn, brDanger, brDiv;
    rt->CreateSolidColorBrush(pal.textPrimary, brText.Put());
    rt->CreateSolidColorBrush(pal.textSecondary, brSub.Put());
    rt->CreateSolidColorBrush(pal.accent, brAccent.Put());
    rt->CreateSolidColorBrush(pal.cardFill, brCard.Put());
    rt->CreateSolidColorBrush(pal.cardHover, brHover.Put());
    rt->CreateSolidColorBrush(pal.ok, brOk.Put());
    rt->CreateSolidColorBrush(pal.warn, brWarn.Put());
    rt->CreateSolidColorBrush(pal.danger, brDanger.Put());
    rt->CreateSolidColorBrush(pal.divider, brDiv.Put());

    gfx::DrawGlassCapsule(rt, D2D1::RectF(4.0f, 4.0f, kW - 4.0f, kH - 6.0f), 14.0f, pal);
    g_settingsZones.clear();

    auto isHovered = [&](int idx) { return idx == g_settingsHoverIdx; };
    auto addZone = [&](SettingsAct act, int param, D2D1_RECT_F r) -> int {
        int id = static_cast<int>(g_settingsZones.size());
        g_settingsZones.push_back({act, param, r});
        return id;
    };

    // --- Titlebar ---
    D2D1_RECT_F titleDrag = D2D1::RectF(16.0f, 8.0f, kW - 56.0f, 44.0f);
    addZone(SettingsAct::TitleDrag, 0, titleDrag);
    gfx::DrawGearIcon(rt, 28.0f, 26.0f, brAccent.Get());
    DrawTabularText(rt, dw, g_fmtBold.Get(), L"Clean Bar Settings",
        D2D1::RectF(44.0f, 14.0f, 260.0f, 38.0f), brText.Get());

    // FSE badge in titlebar
    D2D1_RECT_F badgeR = D2D1::RectF(186.0f, 16.0f, 290.0f, 36.0f);
    rt->FillRoundedRectangle(D2D1::RoundedRect(badgeR, 8.0f, 8.0f), brCard.Get());
    gfx::DrawShieldIcon(rt, fac, 198.0f, 26.0f, brOk.Get(), true);
    DrawTabularText(rt, dw, g_fmtSmall.Get(), L"FSE Shield",
        D2D1::RectF(208.0f, 16.0f, 286.0f, 36.0f), brOk.Get());

    // Close button
    D2D1_RECT_F closeR = D2D1::RectF(kW - 44.0f, 14.0f, kW - 18.0f, 38.0f);
    int closeIdx = addZone(SettingsAct::CloseWin, 0, closeR);
    if (isHovered(closeIdx)) {
        rt->FillRoundedRectangle(D2D1::RoundedRect(closeR, 6.0f, 6.0f), brHover.Get());
    }
    DrawTabularText(rt, dw, g_fmtBold.Get(), L"\u2715",
        D2D1::RectF(closeR.left + 7.0f, closeR.top, closeR.right, closeR.bottom),
        isHovered(closeIdx) ? brDanger.Get() : brSub.Get());

    rt->DrawLine(D2D1::Point2F(16.0f, 46.0f), D2D1::Point2F(kW - 16.0f, 46.0f), brDiv.Get(), 1.0f);

    // --- Left Sidebar ---
    float navX = 16.0f, navW = 148.0f, navY = 58.0f;
    const wchar_t* pageNames[5] = {L"Appearance", L"Layout", L"Gaming & FSE", L"Modules", L"Sensors & Weather"};
    for (int i = 0; i < 5; ++i) {
        D2D1_RECT_F nr = D2D1::RectF(navX, navY + i * 36.0f, navX + navW, navY + i * 36.0f + 30.0f);
        int zid = addZone(SettingsAct::SelectPage, i, nr);
        bool active = (static_cast<int>(g_settingsPage) == i);
        if (active || isHovered(zid)) {
            rt->FillRoundedRectangle(D2D1::RoundedRect(nr, 8.0f, 8.0f),
                active ? brHover.Get() : brCard.Get());
        }
        if (active) {
            rt->FillRoundedRectangle(D2D1::RoundedRect(
                D2D1::RectF(nr.left + 3.0f, nr.top + 7.0f, nr.left + 6.0f, nr.bottom - 7.0f), 1.5f, 1.5f),
                brAccent.Get());
        }
        DrawTabularText(rt, dw, active ? g_fmtBold.Get() : g_fmtMain.Get(), pageNames[i],
            D2D1::RectF(nr.left + 16.0f, nr.top, nr.right - 8.0f, nr.bottom),
            active ? brText.Get() : brSub.Get());
    }

    rt->DrawLine(D2D1::Point2F(176.0f, 54.0f), D2D1::Point2F(176.0f, kH - 58.0f), brDiv.Get(), 1.0f);

    // --- Content Area ---
    float cx0 = 192.0f, cx1 = kW - 22.0f, y = 58.0f;

    auto drawSectionTitle = [&](const wchar_t* title) {
        DrawTabularText(rt, dw, g_fmtBold.Get(), title, D2D1::RectF(cx0, y, cx1, y + 20.0f), brText.Get());
        y += 24.0f;
    };

    auto drawChipRow = [&](const std::vector<std::pair<const wchar_t*, int>>& items,
                           SettingsAct act, int currentVal, int cols = 3) {
        float gap = 8.0f;
        float w = (cx1 - cx0 - gap * (cols - 1)) / cols;
        for (size_t i = 0; i < items.size(); ++i) {
            int col = static_cast<int>(i % cols);
            int row = static_cast<int>(i / cols);
            float bx = cx0 + col * (w + gap);
            float by = y + row * 34.0f;
            D2D1_RECT_F br = D2D1::RectF(bx, by, bx + w, by + 28.0f);
            int zid = addZone(act, items[i].second, br);
            bool sel = (items[i].second == currentVal);
            rt->FillRoundedRectangle(D2D1::RoundedRect(br, 7.0f, 7.0f),
                (sel || isHovered(zid)) ? brHover.Get() : brCard.Get());
            if (sel) {
                rt->DrawRoundedRectangle(D2D1::RoundedRect(br, 7.0f, 7.0f), brAccent.Get(), 1.2f);
            }
            float tw = gfx::MeasureTextWidth(dw, sel ? g_fmtBold.Get() : g_fmtSmall.Get(), items[i].first);
            DrawTabularText(rt, dw, sel ? g_fmtBold.Get() : g_fmtSmall.Get(), items[i].first,
                D2D1::RectF(bx + std::max(6.0f, (w - tw) * 0.5f), by, bx + w - 4.0f, by + 28.0f),
                sel ? brText.Get() : brSub.Get());
        }
        int rows = static_cast<int>((items.size() + cols - 1) / cols);
        y += rows * 34.0f + 8.0f;
    };

    auto drawStepper = [&](const wchar_t* label, int val, const wchar_t* unit, SettingsAct act) {
        D2D1_RECT_F rowR = D2D1::RectF(cx0, y, cx1, y + 32.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(rowR, 8.0f, 8.0f), brCard.Get());
        DrawTabularText(rt, dw, g_fmtMain.Get(), label,
            D2D1::RectF(cx0 + 12.0f, y, cx1 - 120.0f, y + 32.0f), brText.Get());

        D2D1_RECT_F bMinus = D2D1::RectF(cx1 - 110.0f, y + 4.0f, cx1 - 82.0f, y + 28.0f);
        D2D1_RECT_F bPlus  = D2D1::RectF(cx1 - 36.0f, y + 4.0f, cx1 - 8.0f, y + 28.0f);
        int zM = addZone(act, -1, bMinus);
        int zP = addZone(act, +1, bPlus);

        rt->FillRoundedRectangle(D2D1::RoundedRect(bMinus, 6.0f, 6.0f), isHovered(zM) ? brHover.Get() : brCard.Get());
        rt->FillRoundedRectangle(D2D1::RoundedRect(bPlus, 6.0f, 6.0f), isHovered(zP) ? brHover.Get() : brCard.Get());
        DrawTabularText(rt, dw, g_fmtBold.Get(), L"-", D2D1::RectF(bMinus.left + 11.0f, bMinus.top, bMinus.right, bMinus.bottom), brText.Get());
        DrawTabularText(rt, dw, g_fmtBold.Get(), L"+", D2D1::RectF(bPlus.left + 9.0f, bPlus.top, bPlus.right, bPlus.bottom), brText.Get());

        wchar_t vbuf[24]{};
        swprintf_s(vbuf, L"%d %s", val, unit);
        float tw = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), vbuf);
        DrawTabularText(rt, dw, g_fmtSmall.Get(), vbuf,
            D2D1::RectF(cx1 - 82.0f + std::max(0.0f, (46.0f - tw) * 0.5f), y, cx1 - 36.0f, y + 32.0f), brAccent.Get());
        y += 38.0f;
    };

    auto drawToggle = [&](const wchar_t* label, bool on, BoolOpt opt, float x0, float x1, float ry) {
        D2D1_RECT_F rowR = D2D1::RectF(x0, ry, x1, ry + 30.0f);
        int zid = addZone(SettingsAct::ToggleFlag, static_cast<int>(opt), rowR);
        rt->FillRoundedRectangle(D2D1::RoundedRect(rowR, 7.0f, 7.0f),
            isHovered(zid) ? brHover.Get() : brCard.Get());
        DrawTabularText(rt, dw, g_fmtSmall.Get(), label,
            D2D1::RectF(x0 + 10.0f, ry, x1 - 48.0f, ry + 30.0f), brText.Get());
        gfx::DrawToggleSwitch(rt, D2D1::RectF(x1 - 42.0f, ry + 6.0f, x1 - 10.0f, ry + 24.0f),
            on, pal, brAccent.Get(), brHover.Get());
    };

    if (g_settingsPage == SettingsPage::Appearance) {
        drawSectionTitle(L"Color Theme");
        drawChipRow({
            {L"Auto", 0}, {L"Obsidian", 1}, {L"Catppuccin", 2},
            {L"Midnight", 3}, {L"Frost", 4}, {L"Nordic", 5}
        }, SettingsAct::SetTheme, static_cast<int>(cfg.theme), 3);

        drawSectionTitle(L"Accent Color");
        struct Swatch { const wchar_t* label; const wchar_t* hex; uint8_t r, g, b; };
        Swatch swatches[6] = {
            {L"Sky", L"#38BDF8", 56, 189, 248},
            {L"Violet", L"#A78BFA", 167, 139, 250},
            {L"Emerald", L"#34D399", 52, 211, 153},
            {L"Rose", L"#FB7185", 251, 113, 133},
            {L"Amber", L"#FBBF24", 251, 191, 36},
            {L"System", L"system", 148, 163, 184}
        };
        float swW = (cx1 - cx0 - 5 * 8.0f) / 6.0f;
        for (int i = 0; i < 6; ++i) {
            float sx = cx0 + i * (swW + 8.0f);
            D2D1_RECT_F sr = D2D1::RectF(sx, y, sx + swW, y + 30.0f);
            int zid = addZone(SettingsAct::SetAccent, i, sr);
            bool sel = (ToLowerCopy(cfg.accentColorStr) == ToLowerCopy(swatches[i].hex));
            rt->FillRoundedRectangle(D2D1::RoundedRect(sr, 7.0f, 7.0f),
                (sel || isHovered(zid)) ? brHover.Get() : brCard.Get());
            if (sel) rt->DrawRoundedRectangle(D2D1::RoundedRect(sr, 7.0f, 7.0f), brAccent.Get(), 1.2f);
            ComPtr<ID2D1SolidColorBrush> sb;
            rt->CreateSolidColorBrush(MakeColor(swatches[i].r, swatches[i].g, swatches[i].b), sb.Put());
            if (sb) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sx + 13.0f, y + 15.0f), 5.0f, 5.0f), sb.Get());
            DrawTabularText(rt, dw, g_fmtSmall.Get(), swatches[i].label,
                D2D1::RectF(sx + 22.0f, y, sx + swW - 2.0f, y + 30.0f), brText.Get());
        }
        y += 42.0f;

        drawSectionTitle(L"Surface Opacity");
        D2D1_RECT_F opCard = D2D1::RectF(cx0, y, cx1, y + 40.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(opCard, 8.0f, 8.0f), brCard.Get());
        wchar_t opTxt[16]{};
        swprintf_s(opTxt, L"%d%%", cfg.opacityPercent);
        DrawTabularText(rt, dw, g_fmtBold.Get(), opTxt, D2D1::RectF(cx1 - 52.0f, y, cx1 - 8.0f, y + 40.0f), brAccent.Get());

        g_opacitySliderRect = D2D1::RectF(cx0 + 14.0f, y + 14.0f, cx1 - 64.0f, y + 26.0f);
        addZone(SettingsAct::OpacitySlider, 0, D2D1::RectF(g_opacitySliderRect.left - 4.0f, y, g_opacitySliderRect.right + 4.0f, y + 40.0f));
        D2D1_RECT_F trackBg = D2D1::RectF(g_opacitySliderRect.left, y + 17.0f, g_opacitySliderRect.right, y + 23.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(trackBg, 3.0f, 3.0f), brHover.Get());
        float frac = (cfg.opacityPercent - 40) / 60.0f;
        float fw = (trackBg.right - trackBg.left) * std::clamp(frac, 0.0f, 1.0f);
        if (fw > 2.0f) {
            rt->FillRoundedRectangle(D2D1::RoundedRect(
                D2D1::RectF(trackBg.left, trackBg.top, trackBg.left + fw, trackBg.bottom), 3.0f, 3.0f), brAccent.Get());
        }
        rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(trackBg.left + fw, y + 20.0f), 6.5f, 6.5f), brText.Get());
        y += 52.0f;

        drawSectionTitle(L"Font Family");
        int curFont = 0;
        if (cfg.fontFamily == L"Segoe UI") curFont = 1;
        else if (cfg.fontFamily == L"Cascadia Code") curFont = 2;
        drawChipRow({
            {L"Segoe UI Variable", 0}, {L"Segoe UI", 1}, {L"Cascadia Code", 2}
        }, SettingsAct::SetFont, curFont, 3);

    } else if (g_settingsPage == SettingsPage::Layout) {
        drawSectionTitle(L"Bar Layout");
        drawChipRow({
            {L"Segmented Capsules", 0}, {L"Floating Island", 1}, {L"Full-Width Strip", 2}
        }, SettingsAct::SetLayout, static_cast<int>(cfg.barLayout), 3);

        drawSectionTitle(L"Dimensions & Spacing");
        drawStepper(L"Bar Height", cfg.barHeightDip, L"DIP", SettingsAct::StepHeight);
        drawStepper(L"Top Floating Offset", cfg.topOffsetDip, L"DIP", SettingsAct::StepTopOffset);
        drawStepper(L"Side Margin", cfg.sideMarginDip, L"DIP", SettingsAct::StepSideMargin);
        drawStepper(L"Capsule Corner Radius", cfg.cornerRadiusDip, L"DIP", SettingsAct::StepRadius);

        drawSectionTitle(L"Target Monitor");
        drawChipRow({
            {L"Primary", 0}, {L"Monitor 1", 1}, {L"Monitor 2", 2}, {L"Monitor 3", 3}
        }, SettingsAct::SetMonitor, cfg.monitorIndex, 4);

    } else if (g_settingsPage == SettingsPage::Gaming) {
        gameshield::ShieldState shield = gameshield::GetState();
        drawSectionTitle(L"Screen Space Mode (FSE Alt-Tab Protection)");
        drawChipRow({
            {L"Overlay (Zero Work-Area)", 0},
            {L"Smart AppBar (Game-Locked)", 1}
        }, SettingsAct::SetScreenMode, static_cast<int>(cfg.screenSpaceMode), 2);

        drawSectionTitle(L"Maximized Window Behavior (Overlay Mode)");
        drawChipRow({
            {L"Shift Clear", 0}, {L"Auto-Hide", 1}, {L"Always Show", 2}
        }, SettingsAct::SetDodgeMode, static_cast<int>(cfg.dodgeMode), 3);

        drawSectionTitle(L"Game Session Options");
        drawToggle(L"Keep bar hidden while Alt-Tabbed out of a game",
            cfg.hideDuringEntireGameSession, BoolOpt::HideAltTab, cx0, cx1, y);
        y += 40.0f;
        drawStepper(L"Scroll Wheel Volume Step", cfg.volumeStepPercent, L"%", SettingsAct::StepVolStep);

        // Live Diagnostic Card
        D2D1_RECT_F diagR = D2D1::RectF(cx0, y + 4.0f, cx1, y + 64.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(diagR, 9.0f, 9.0f), brCard.Get());
        std::wstring s1 = shield.isGameSessionAlive
            ? (L"Game Session Tracked: " + shield.activeGameExe + L" (Work-area unlocked)")
            : L"Status: No active game session (Idle)";
        std::wstring s2 = (cfg.screenSpaceMode == ScreenSpaceMode::Overlay)
            ? L"Work Area: Untouched (rcWork.top == rcMonitor.top) - 100% FSE Safe"
            : (shield.appBarCurrentlyRegistered
                ? L"Work Area: AppBar Reserved (Desktop only; auto-releases on game launch)"
                : L"Work Area: AppBar Released (Protected for active game)");
        DrawTabularText(rt, dw, g_fmtBold.Get(), s1, D2D1::RectF(cx0 + 12.0f, y + 10.0f, cx1 - 12.0f, y + 30.0f),
            shield.isGameSessionAlive ? brWarn.Get() : brOk.Get());
        DrawTabularText(rt, dw, g_fmtSmall.Get(), s2, D2D1::RectF(cx0 + 12.0f, y + 32.0f, cx1 - 12.0f, y + 54.0f), brSub.Get());

    } else if (g_settingsPage == SettingsPage::Modules) {
        drawSectionTitle(L"Visible Widgets & Modules");
        struct ModRow { const wchar_t* label; bool val; BoolOpt opt; };
        ModRow mods[14] = {
            {L"Start / Launcher", cfg.showLauncher, BoolOpt::ShowLauncher},
            {L"Active App Pill", cfg.showActiveApp, BoolOpt::ShowActiveApp},
            {L"Clock & Date", cfg.showClock, BoolOpt::ShowClock},
            {L"24-Hour Clock", cfg.clock24Hour, BoolOpt::Clock24Hour},
            {L"Show Seconds", cfg.showSeconds, BoolOpt::ShowSeconds},
            {L"Show Date", cfg.showDate, BoolOpt::ShowDate},
            {L"Live Media Pill", cfg.showMedia, BoolOpt::ShowMedia},
            {L"CPU & RAM", cfg.showCpuRam, BoolOpt::ShowCpuRam},
            {L"GPU Usage (PDH)", cfg.showGpu, BoolOpt::ShowGpu},
            {L"Network Speed", cfg.showNetwork, BoolOpt::ShowNetwork},
            {L"Battery Status", cfg.showBattery, BoolOpt::ShowBattery},
            {L"Volume Control", cfg.showVolume, BoolOpt::ShowVolume},
            {L"FSE Game Shield", cfg.showGameShield, BoolOpt::ShowGameShield},
            {L"Settings Gear (\u2699)", cfg.showSettings, BoolOpt::ShowSettings}
        };
        float colGap = 10.0f;
        float colW = (cx1 - cx0 - colGap) * 0.5f;
        for (int i = 0; i < 14; ++i) {
            int col = i % 2;
            int row = i / 2;
            float rx0 = cx0 + col * (colW + colGap);
            float ry = y + row * 36.0f;
            drawToggle(mods[i].label, mods[i].val, mods[i].opt, rx0, rx0 + colW, ry);
        }
    } else {
        // Sensors & Weather Page
        telemetry::Snapshot telem = telemetry::GetSnapshot();
        weather::WeatherSnapshot wth = weather::GetCached();

        drawSectionTitle(L"PC Temperature Sensors (CPU & GPU)");
        float colGap = 10.0f;
        float colW = (cx1 - cx0 - colGap) * 0.5f;
        drawToggle(L"Show CPU & GPU Temps", cfg.showTemps, BoolOpt::ShowTemps, cx0, cx0 + colW, y);
        drawToggle(L"Use Fahrenheit (\u00B0F)", cfg.tempFahrenheit, BoolOpt::TempFahrenheit, cx0 + colW + colGap, cx1, y);
        y += 38.0f;

        D2D1_RECT_F sensCard = D2D1::RectF(cx0, y, cx1, y + 48.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(sensCard, 8.0f, 8.0f), brCard.Get());
        std::wstring cpuStr = (telem.cpuTempC >= 0) ? FormatTemp(telem.cpuTempC, cfg.tempFahrenheit, true) : L"N/A (Run LibreHardwareMonitor)";
        std::wstring gpuStr = (telem.gpuTempC >= 0) ? FormatTemp(telem.gpuTempC, cfg.tempFahrenheit, true) : L"N/A";
        std::wstring sensLine1 = L"Live Readings:   CPU " + cpuStr + L"   \u00B7   GPU " + gpuStr;
        DrawTabularText(rt, dw, g_fmtBold.Get(), sensLine1,
            D2D1::RectF(cx0 + 12.0f, y + 6.0f, cx1 - 12.0f, y + 24.0f), brText.Get());
        DrawTabularText(rt, dw, g_fmtSmall.Get(),
            L"GPU: NVAPI / ADL direct   \u00B7   CPU: LibreHardwareMonitor WMI or ACPI Thermal Zone",
            D2D1::RectF(cx0 + 12.0f, y + 25.0f, cx1 - 12.0f, y + 43.0f), brSub.Get());
        y += 58.0f;

        drawSectionTitle(L"Live Weather Widget");
        drawToggle(L"Show Weather Pill", cfg.showWeather, BoolOpt::ShowWeather, cx0, cx0 + colW, y);
        drawToggle(L"Weather in \u00B0F", cfg.weatherFahrenheit, BoolOpt::WeatherFahrenheit, cx0 + colW + colGap, cx1, y);
        y += 38.0f;

        drawSectionTitle(L"City (Type city name or \"auto\")");
        D2D1_RECT_F inputBox = D2D1::RectF(cx0, y, cx1 - 86.0f, y + 32.0f);
        D2D1_RECT_F applyBtn = D2D1::RectF(cx1 - 78.0f, y, cx1, y + 32.0f);
        int zInput = addZone(SettingsAct::FocusCityInput, 0, inputBox);
        int zApply = addZone(SettingsAct::ApplyCity, 0, applyBtn);

        rt->FillRoundedRectangle(D2D1::RoundedRect(inputBox, 7.0f, 7.0f),
            (g_editingWeatherCity || isHovered(zInput)) ? brHover.Get() : brCard.Get());
        rt->DrawRoundedRectangle(D2D1::RoundedRect(inputBox, 7.0f, 7.0f),
            g_editingWeatherCity ? brAccent.Get() : brDiv.Get(), g_editingWeatherCity ? 1.4f : 1.0f);

        std::wstring cityShown = g_weatherCityEdit;
        if (g_editingWeatherCity) cityShown += L"|";
        else if (cityShown.empty()) cityShown = L"auto";
        DrawTabularText(rt, dw, g_fmtMain.Get(), cityShown,
            D2D1::RectF(inputBox.left + 10.0f, y, inputBox.right - 10.0f, y + 32.0f), brText.Get());

        rt->FillRoundedRectangle(D2D1::RoundedRect(applyBtn, 7.0f, 7.0f),
            isHovered(zApply) ? brAccent.Get() : brHover.Get());
        float aw = gfx::MeasureTextWidth(dw, g_fmtBold.Get(), L"Apply");
        DrawTabularText(rt, dw, g_fmtBold.Get(), L"Apply",
            D2D1::RectF(applyBtn.left + (78.0f - aw) * 0.5f, y, applyBtn.right - 2.0f, y + 32.0f), brText.Get());
        y += 40.0f;

        // Quick Preset Cities
        const wchar_t* presets[6] = {L"Auto (IP)", L"Jakarta", L"Singapore", L"Tokyo", L"London", L"New York"};
        float pGap = 6.0f;
        float pW = (cx1 - cx0 - 5 * pGap) / 6.0f;
        for (int i = 0; i < 6; ++i) {
            float px = cx0 + i * (pW + pGap);
            D2D1_RECT_F pr = D2D1::RectF(px, y, px + pW, y + 26.0f);
            int zp = addZone(SettingsAct::SetCityPreset, i, pr);
            rt->FillRoundedRectangle(D2D1::RoundedRect(pr, 6.0f, 6.0f),
                isHovered(zp) ? brHover.Get() : brCard.Get());
            float pw = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), presets[i]);
            DrawTabularText(rt, dw, g_fmtSmall.Get(), presets[i],
                D2D1::RectF(px + std::max(3.0f, (pW - pw) * 0.5f), y, px + pW - 2.0f, y + 26.0f), brSub.Get());
        }
        y += 34.0f;

        // Live Weather Status Row
        D2D1_RECT_F wCard = D2D1::RectF(cx0, y, cx1 - 86.0f, y + 32.0f);
        D2D1_RECT_F rBtn  = D2D1::RectF(cx1 - 78.0f, y, cx1, y + 32.0f);
        rt->FillRoundedRectangle(D2D1::RoundedRect(wCard, 7.0f, 7.0f), brCard.Get());
        std::wstring wStatus;
        if (!cfg.showWeather) wStatus = L"Weather widget disabled";
        else if (wth.hasData) wStatus = wth.cityDisplay + L": " + FormatTemp(wth.tempC, cfg.weatherFahrenheit, true) + L" \u00B7 " + wth.conditionText;
        else if (wth.hasError) wStatus = L"Error: " + wth.errorText;
        else wStatus = L"Updating weather for \"" + cfg.weatherCity + L"\"\u2026";
        DrawTabularText(rt, dw, g_fmtSmall.Get(), TruncateText(wStatus, 42),
            D2D1::RectF(wCard.left + 10.0f, y, wCard.right - 8.0f, y + 32.0f),
            wth.hasError ? brWarn.Get() : (wth.hasData ? brAccent.Get() : brSub.Get()));

        int zRef = addZone(SettingsAct::RefreshWeather, 0, rBtn);
        rt->FillRoundedRectangle(D2D1::RoundedRect(rBtn, 7.0f, 7.0f), isHovered(zRef) ? brHover.Get() : brCard.Get());
        float rw = gfx::MeasureTextWidth(dw, g_fmtSmall.Get(), L"Refresh");
        DrawTabularText(rt, dw, g_fmtSmall.Get(), L"Refresh",
            D2D1::RectF(rBtn.left + (78.0f - rw) * 0.5f, y, rBtn.right - 2.0f, y + 32.0f), brText.Get());
    }

    // --- Footer Bar ---
    rt->DrawLine(D2D1::Point2F(16.0f, kH - 54.0f), D2D1::Point2F(kW - 16.0f, kH - 54.0f), brDiv.Get(), 1.0f);
    DrawTabularText(rt, dw, g_fmtSmall.Get(), L"Shortcut: Ctrl + Alt + S   \u00B7   Changes save automatically",
        D2D1::RectF(18.0f, kH - 46.0f, 380.0f, kH - 16.0f), brSub.Get());

    D2D1_RECT_F resetR = D2D1::RectF(kW - 216.0f, kH - 44.0f, kW - 102.0f, kH - 16.0f);
    D2D1_RECT_F doneR  = D2D1::RectF(kW - 92.0f,  kH - 44.0f, kW - 18.0f,  kH - 16.0f);
    int rIdx = addZone(SettingsAct::ResetAll, 0, resetR);
    int dIdx = addZone(SettingsAct::CloseWin, 0, doneR);

    rt->FillRoundedRectangle(D2D1::RoundedRect(resetR, 7.0f, 7.0f), isHovered(rIdx) ? brHover.Get() : brCard.Get());
    rt->FillRoundedRectangle(D2D1::RoundedRect(doneR, 7.0f, 7.0f), isHovered(dIdx) ? brAccent.Get() : brHover.Get());
    DrawTabularText(rt, dw, g_fmtSmall.Get(), L"Reset Defaults",
        D2D1::RectF(resetR.left + 12.0f, resetR.top, resetR.right - 6.0f, resetR.bottom), brText.Get());
    DrawTabularText(rt, dw, g_fmtBold.Get(), L"Done",
        D2D1::RectF(doneR.left + 21.0f, doneR.top, doneR.right - 6.0f, doneR.bottom), brText.Get());

    HRESULT hrEnd = rt->EndDraw();
    if (hrEnd == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_settingsSurface.dcTarget.Reset();
        g_settingsSurface.EnsureTarget();
    }

    ApplyUncloakAndShowTopmost(g_settingsHwnd);
    POINT ptDst{g_settingsPosX, g_settingsPosY};
    SIZE sz{wPx, hPx};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_settingsHwnd, nullptr, &ptDst, &sz, g_settingsSurface.memDC, &ptSrc, 0, &blend, ULW_ALPHA);
}

void OpenSettingsWindowAtTab(int tab) {
    CloseFlyout();
    CloseMusicPopup();
    CloseWeatherPopup();
    if (tab >= 0 && tab <= 4) g_settingsPage = static_cast<SettingsPage>(tab);
    g_weatherCityEdit = SnapshotConfig().weatherCity;
    g_editingWeatherCity = false;
    g_settingsOpen = true;
    RenderSettingsWindow();
    SetForegroundWindow(g_settingsHwnd);
}

void OpenSettingsWindow() {
    OpenSettingsWindowAtTab(-1);
}

void CloseSettingsWindow() {
    if (!g_settingsOpen) return;
    g_settingsOpen = false;
    g_editingWeatherCity = false;
    g_draggingOpacity = false;
    g_settingsHoverIdx = -1;
    if (g_settingsHwnd && IsWindow(g_settingsHwnd)) {
        ApplyCloakAndHide(g_settingsHwnd);
    }
}

void ToggleSettingsWindow() {
    if (g_settingsOpen) CloseSettingsWindow();
    else OpenSettingsWindow();
}

int HitTestSettings(int xPx, int yPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float y = static_cast<float>(yPx / s);
    for (int i = static_cast<int>(g_settingsZones.size()) - 1; i >= 0; --i) {
        const auto& r = g_settingsZones[i].rect;
        if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) return i;
    }
    return -1;
}

void UpdateOpacityFromMouseX(int xPx) {
    double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
    float x = static_cast<float>(xPx / s);
    float span = g_opacitySliderRect.right - g_opacitySliderRect.left;
    if (span <= 1.0f) return;
    float t = std::clamp((x - g_opacitySliderRect.left) / span, 0.0f, 1.0f);
    int pct = 40 + static_cast<int>(std::lround(t * 60.0f));
    SetIntOverride(L"ov.opacityPercent", pct);
    LoadConfig();
    RefreshBarNow();
    RenderSettingsWindow();
}

void CommitWeatherCityEdit() {
    std::wstring val = TrimCopy(g_weatherCityEdit);
    if (val.empty()) val = L"auto";
    g_weatherCityEdit = val;
    g_editingWeatherCity = false;
    SetStrOverride(L"ov.weatherCity", val.c_str());
    LoadConfig();
    Config cur = SnapshotConfig();
    weather::SetConfig(cur.showWeather, cur.weatherCity);
    weather::TriggerRefresh();
    RefreshBarNow();
    RenderSettingsWindow();
}

LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CHAR:
            if (g_editingWeatherCity && g_settingsPage == SettingsPage::Weather) {
                wchar_t ch = static_cast<wchar_t>(wParam);
                if (ch == L'\r' || ch == L'\n') {
                    CommitWeatherCityEdit();
                } else if (ch == 0x1B) { // Escape
                    g_editingWeatherCity = false;
                    g_weatherCityEdit = SnapshotConfig().weatherCity;
                    RenderSettingsWindow();
                } else if (ch == L'\b') {
                    if (!g_weatherCityEdit.empty()) g_weatherCityEdit.pop_back();
                    RenderSettingsWindow();
                } else if (ch >= 32 && g_weatherCityEdit.size() < 48) {
                    g_weatherCityEdit.push_back(ch);
                    RenderSettingsWindow();
                }
                return 0;
            }
            break;

        case WM_KEYDOWN:
            if (g_editingWeatherCity && g_settingsPage == SettingsPage::Weather) {
                if (wParam == VK_ESCAPE) {
                    g_editingWeatherCity = false;
                    g_weatherCityEdit = SnapshotConfig().weatherCity;
                    RenderSettingsWindow();
                    return 0;
                }
                if (wParam == VK_RETURN) {
                    CommitWeatherCityEdit();
                    return 0;
                }
                if (wParam == 'V' && (GetKeyState(VK_CONTROL) & 0x8000)) {
                    if (OpenClipboard(hwnd)) {
                        HANDLE hData = GetClipboardData(CF_UNICODETEXT);
                        if (hData) {
                            if (PCWSTR clip = static_cast<PCWSTR>(GlobalLock(hData))) {
                                std::wstring pasted = TrimCopy(clip);
                                for (wchar_t c : pasted) {
                                    if (c >= 32 && g_weatherCityEdit.size() < 48) g_weatherCityEdit.push_back(c);
                                }
                                GlobalUnlock(hData);
                            }
                        }
                        CloseClipboard();
                        RenderSettingsWindow();
                    }
                    return 0;
                }
                return 0;
            }
            if (wParam == VK_ESCAPE) {
                CloseSettingsWindow();
                return 0;
            }
            break;

        case WM_WINDOWPOSCHANGED: {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && !(wp->flags & SWP_NOMOVE) && g_settingsOpen) {
                g_settingsPosX = wp->x;
                g_settingsPosY = wp->y;
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (g_draggingOpacity) {
                UpdateOpacityFromMouseX(GET_X_LPARAM(lParam));
                return 0;
            }
            int idx = HitTestSettings(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx != g_settingsHoverIdx) {
                g_settingsHoverIdx = idx;
                RenderSettingsWindow();
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int idx = HitTestSettings(x, y);
            if (idx >= 0) {
                const auto& z = g_settingsZones[idx];
                if (z.act == SettingsAct::TitleDrag) {
                    ReleaseCapture();
                    SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                    return 0;
                }
                if (z.act == SettingsAct::OpacitySlider) {
                    g_draggingOpacity = true;
                    SetCapture(hwnd);
                    UpdateOpacityFromMouseX(x);
                    return 0;
                }
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (g_draggingOpacity) {
                g_draggingOpacity = false;
                ReleaseCapture();
                return 0;
            }
            int idx = HitTestSettings(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx < 0) return 0;
            SettingsZone z = g_settingsZones[idx];
            Config cur = SnapshotConfig();
            bool changed = true;

            switch (z.act) {
                case SettingsAct::CloseWin:
                    CloseSettingsWindow();
                    return 0;
                case SettingsAct::SelectPage:
                    g_settingsPage = static_cast<SettingsPage>(z.param);
                    changed = false;
                    break;
                case SettingsAct::ResetAll:
                    ClearAllOverrides();
                    break;
                case SettingsAct::SetTheme: {
                    const wchar_t* names[6] = {L"auto", L"obsidian", L"catppuccin", L"midnight", L"frost", L"nordic"};
                    if (z.param >= 0 && z.param < 6) SetStrOverride(L"ov.theme", names[z.param]);
                    break;
                }
                case SettingsAct::SetAccent: {
                    const wchar_t* hexes[6] = {L"#38BDF8", L"#A78BFA", L"#34D399", L"#FB7185", L"#FBBF24", L"system"};
                    if (z.param >= 0 && z.param < 6) SetStrOverride(L"ov.accentColor", hexes[z.param]);
                    break;
                }
                case SettingsAct::SetFont: {
                    const wchar_t* fonts[3] = {L"Segoe UI Variable Text", L"Segoe UI", L"Cascadia Code"};
                    if (z.param >= 0 && z.param < 3) SetStrOverride(L"ov.fontFamily", fonts[z.param]);
                    break;
                }
                case SettingsAct::SetLayout: {
                    const wchar_t* layouts[3] = {L"capsules", L"island", L"strip"};
                    if (z.param >= 0 && z.param < 3) SetStrOverride(L"ov.barLayout", layouts[z.param]);
                    break;
                }
                case SettingsAct::SetMonitor: {
                    const wchar_t* mons[4] = {L"primary", L"monitor_1", L"monitor_2", L"monitor_3"};
                    if (z.param >= 0 && z.param < 4) SetStrOverride(L"ov.monitorMode", mons[z.param]);
                    break;
                }
                case SettingsAct::StepHeight:
                    SetIntOverride(L"ov.barHeightDip", std::clamp(cur.barHeightDip + z.param, 24, 44));
                    break;
                case SettingsAct::StepTopOffset:
                    SetIntOverride(L"ov.topOffsetDip", std::clamp(cur.topOffsetDip + z.param, 0, 18));
                    break;
                case SettingsAct::StepSideMargin:
                    SetIntOverride(L"ov.sideMarginDip", std::clamp(cur.sideMarginDip + z.param * 2, 0, 48));
                    break;
                case SettingsAct::StepRadius:
                    SetIntOverride(L"ov.cornerRadiusDip", std::clamp(cur.cornerRadiusDip + z.param, 0, 22));
                    break;
                case SettingsAct::SetScreenMode:
                    SetStrOverride(L"ov.screenSpaceMode", z.param == 1 ? L"smart_appbar" : L"overlay");
                    break;
                case SettingsAct::SetDodgeMode: {
                    const wchar_t* dodges[3] = {L"shift_caption", L"auto_hide", L"none"};
                    if (z.param >= 0 && z.param < 3) SetStrOverride(L"ov.dodgeMaximizedMode", dodges[z.param]);
                    break;
                }
                case SettingsAct::StepVolStep:
                    SetIntOverride(L"ov.volumeStepPercent", std::clamp(cur.volumeStepPercent + z.param, 1, 10));
                    break;
                case SettingsAct::ToggleFlag: {
                    switch (static_cast<BoolOpt>(z.param)) {
                        case BoolOpt::HideAltTab:        SetIntOverride(L"ov.hideDuringEntireGameSession", cur.hideDuringEntireGameSession ? 0 : 1); break;
                        case BoolOpt::ShowLauncher:      SetIntOverride(L"ov.showLauncher", cur.showLauncher ? 0 : 1); break;
                        case BoolOpt::ShowActiveApp:     SetIntOverride(L"ov.showActiveApp", cur.showActiveApp ? 0 : 1); break;
                        case BoolOpt::ShowClock:         SetIntOverride(L"ov.showClock", cur.showClock ? 0 : 1); break;
                        case BoolOpt::Clock24Hour:       SetIntOverride(L"ov.clock24Hour", cur.clock24Hour ? 0 : 1); break;
                        case BoolOpt::ShowSeconds:       SetIntOverride(L"ov.showSeconds", cur.showSeconds ? 0 : 1); break;
                        case BoolOpt::ShowDate:          SetIntOverride(L"ov.showDate", cur.showDate ? 0 : 1); break;
                        case BoolOpt::ShowMedia:         SetIntOverride(L"ov.showMedia", cur.showMedia ? 0 : 1); break;
                        case BoolOpt::ShowCpuRam:        SetIntOverride(L"ov.showCpuRam", cur.showCpuRam ? 0 : 1); break;
                        case BoolOpt::ShowGpu:           SetIntOverride(L"ov.showGpu", cur.showGpu ? 0 : 1); break;
                        case BoolOpt::ShowTemps:         SetIntOverride(L"ov.showTemps", cur.showTemps ? 0 : 1); break;
                        case BoolOpt::TempFahrenheit:    SetIntOverride(L"ov.tempFahrenheit", cur.tempFahrenheit ? 0 : 1); break;
                        case BoolOpt::ShowWeather:       SetIntOverride(L"ov.showWeather", cur.showWeather ? 0 : 1); break;
                        case BoolOpt::WeatherFahrenheit: SetIntOverride(L"ov.weatherFahrenheit", cur.weatherFahrenheit ? 0 : 1); break;
                        case BoolOpt::ShowNetwork:       SetIntOverride(L"ov.showNetwork", cur.showNetwork ? 0 : 1); break;
                        case BoolOpt::ShowBattery:       SetIntOverride(L"ov.showBattery", cur.showBattery ? 0 : 1); break;
                        case BoolOpt::ShowVolume:        SetIntOverride(L"ov.showVolume", cur.showVolume ? 0 : 1); break;
                        case BoolOpt::ShowGameShield:    SetIntOverride(L"ov.showGameShield", cur.showGameShield ? 0 : 1); break;
                        case BoolOpt::ShowSettings:      SetIntOverride(L"ov.showSettings", cur.showSettings ? 0 : 1); break;
                    }
                    break;
                }
                case SettingsAct::FocusCityInput:
                    g_editingWeatherCity = true;
                    SetForegroundWindow(hwnd);
                    SetFocus(hwnd);
                    changed = false;
                    break;
                case SettingsAct::ApplyCity:
                    CommitWeatherCityEdit();
                    return 0;
                case SettingsAct::SetCityPreset: {
                    const wchar_t* presets[6] = {L"auto", L"Jakarta", L"Singapore", L"Tokyo", L"London", L"New York"};
                    if (z.param >= 0 && z.param < 6) {
                        g_weatherCityEdit = presets[z.param];
                        CommitWeatherCityEdit();
                        return 0;
                    }
                    changed = false;
                    break;
                }
                case SettingsAct::RefreshWeather:
                    weather::TriggerRefresh();
                    changed = false;
                    break;
                default:
                    changed = false;
                    break;
            }
            if (z.act != SettingsAct::FocusCityInput) {
                g_editingWeatherCity = false;
            }
            if (changed) {
                LoadConfig();
                Config after = SnapshotConfig();
                telemetry::g_wantGpu.store(after.showGpu);
                telemetry::g_wantTemps.store(after.showTemps);
                weather::SetConfig(after.showWeather, after.weatherCity);
                g_weatherCityEdit = after.weatherCity;
                RefreshBarNow();
            }
            RenderSettingsWindow();
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ShowBarContextMenu(HWND hwnd, float anchorCenterDip) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    Config cfg = SnapshotConfig();
    AppendMenuW(menu, MF_STRING, 1, L"Control Center");
    AppendMenuW(menu, MF_STRING, 2, L"Clean Bar Settings...");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3,
        cfg.screenSpaceMode == ScreenSpaceMode::Overlay
            ? L"Switch to Smart AppBar"
            : L"Switch to Overlay (FSE Safe)");
    AppendMenuW(menu, MF_STRING, 4, L"Reload Clean Bar");

    POINT pt{};
    GetCursorPos(&pt);
    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_LEFTALIGN | TPM_TOPALIGN,
        pt.x, pt.y, 0, hwnd, nullptr);
    DestroyMenu(menu);

    switch (cmd) {
        case 1: ToggleFlyout(anchorCenterDip); break;
        case 2: OpenSettingsWindow(); break;
        case 3:
            SetStrOverride(L"ov.screenSpaceMode",
                cfg.screenSpaceMode == ScreenSpaceMode::Overlay ? L"smart_appbar" : L"overlay");
            LoadConfig();
            RefreshBarNow();
            if (g_settingsOpen) RenderSettingsWindow();
            break;
        case 4:
            PostMessageW(hwnd, WM_AETHER_RELOAD, 0, 0);
            break;
    }
}

void RefreshBarNow() {
    Config cfg = SnapshotConfig();
    HMONITOR mon = GetTargetMonitor(cfg.monitorIndex);
    double scale = GetMonitorScale(mon);
    int topPad = (cfg.barLayout == BarLayout::Strip) ? 0 : cfg.topOffsetDip * 2;
    int reservedPx = static_cast<int>(std::lround((cfg.barHeightDip + topPad) * scale));
    gameshield::ShieldState shield = gameshield::Evaluate(g_barHwnd, g_flyoutHwnd, g_settingsHwnd, g_musicHwnd, g_weatherHwnd, mon, reservedPx, cfg);
    RenderTopBar(cfg, shield);
    if (g_flyoutOpen) RenderFlyout();
    if (g_musicOpen) RenderMusicPopup();
    if (g_weatherOpen) RenderWeatherPopup();
}

LRESULT CALLBACK TopBarWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_NCHITTEST: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);
            double s = g_activeScale > 0.0 ? g_activeScale : 1.0;
            float x = static_cast<float>(pt.x / s);
            float y = static_cast<float>(pt.y / s);
            for (const auto& r : g_capsuleRects) {
                if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
                    return HTCLIENT;
                }
            }
            return HTTRANSPARENT;
        }

        case WM_AETHER_APPBAR:
            if (wParam == ABN_FULLSCREENAPP) {
                PostMessageW(hwnd, WM_AETHER_GAME_EVENT, 0, 0);
            }
            return 0;

        case WM_AETHER_GAME_EVENT:
        case WM_AETHER_REDRAW:
        case WM_AETHER_MEDIA_UPDATE:
            RefreshBarNow();
            return 0;

        case WM_AETHER_TELEM_UPDATE:
        case WM_AETHER_WEATHER_UPDATE:
            RefreshBarNow();
            if (g_settingsOpen && g_settingsPage == SettingsPage::Weather) {
                RenderSettingsWindow();
            }
            return 0;

        case WM_AETHER_RELOAD: {
            LoadConfig();
            Config cfg = SnapshotConfig();
            telemetry::g_wantGpu.store(cfg.showGpu);
            telemetry::g_wantTemps.store(cfg.showTemps);
            weather::SetConfig(cfg.showWeather, cfg.weatherCity);
            g_weatherCityEdit = cfg.weatherCity;
            RefreshBarNow();
            if (g_settingsOpen) RenderSettingsWindow();
            return 0;
        }

        case WM_HOTKEY:
            if (wParam == HOTKEY_SETTINGS_ID) {
                ToggleSettingsWindow();
                return 0;
            }
            if (wParam == HOTKEY_RELOAD_ID) {
                PostMessageW(hwnd, WM_AETHER_RELOAD, 0, 0);
                return 0;
            }
            break;

        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            RefreshBarNow();
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_FAST_CLOCK || wParam == TIMER_WATCHDOG) {
                RefreshBarNow();
                return 0;
            }
            break;

        case WM_MOUSEMOVE: {
            if (!g_trackingBarMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_trackingBarMouse = true;
            }
            ZoneId z = HitTestBar(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (z != g_hoveredZone) {
                g_hoveredZone = z;
                RefreshBarNow();
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_trackingBarMouse = false;
            if (g_hoveredZone != ZoneId::None) {
                g_hoveredZone = ZoneId::None;
                RefreshBarNow();
            }
            return 0;

        case WM_LBUTTONUP: {
            float centerDip = 0.0f;
            ZoneId z = HitTestBar(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), &centerDip);
            Config cfg = SnapshotConfig();
            switch (z) {
                case ZoneId::Launcher:
                    CloseFlyout();
                    SendWinKeyCombo(0);
                    break;
                case ZoneId::ActiveApp:
                    CloseFlyout();
                    SendWinKeyCombo(VK_TAB);
                    break;
                case ZoneId::MediaInfo:
                    ToggleMusicPopup(centerDip);
                    break;
                case ZoneId::MediaPrev:
                    media::SendCommand(media::Command::Previous);
                    break;
                case ZoneId::MediaPlayPause:
                    media::SendCommand(media::Command::PlayPause);
                    break;
                case ZoneId::MediaNext:
                    media::SendCommand(media::Command::Next);
                    break;
                case ZoneId::Volume:
                    if (cfg.volumeClickAction == VolumeClickAction::Mute) {
                        audio::ToggleMute();
                        RefreshBarNow();
                    } else {
                        ToggleFlyout(centerDip);
                    }
                    break;
                case ZoneId::Weather:
                    ToggleWeatherPopup(centerDip);
                    break;
                case ZoneId::Network:
                    CloseFlyout();
                    ShellExecuteW(nullptr, L"open", L"ms-availablenetworks:", nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                case ZoneId::Clock:
                case ZoneId::Telemetry:
                case ZoneId::GameShield:
                case ZoneId::ControlCenter:
                    ToggleFlyout(centerDip);
                    break;
                case ZoneId::Settings:
                    ToggleSettingsWindow();
                    break;
                default:
                    break;
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            float centerDip = 0.0f;
            ZoneId z = HitTestBar(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), &centerDip);
            if (z != ZoneId::None) ShowBarContextMenu(hwnd, centerDip);
            return 0;
        }

        case WM_MBUTTONUP: {
            ZoneId z = HitTestBar(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (z == ZoneId::Volume) {
                audio::ToggleMute();
                RefreshBarNow();
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);
            ZoneId z = HitTestBar(pt.x, pt.y);
            if (z == ZoneId::Volume || z == ZoneId::ControlCenter || z == ZoneId::GameShield ||
                z == ZoneId::MediaInfo || z == ZoneId::Weather || z == ZoneId::Settings) {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                Config cfg = SnapshotConfig();
                audio::StepVolume(delta > 0 ? cfg.volumeStepPercent : -cfg.volumeStepPercent);
                RefreshBarNow();
            }
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK FlyoutWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_TIMER:
            if (wParam == TIMER_FLYOUT_CHECK && g_flyoutOpen) {
                if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
                    CloseFlyout();
                    return 0;
                }
                if (!g_draggingVolume && (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
                    POINT pt{};
                    GetCursorPos(&pt);
                    RECT rFly{}, rBar{};
                    GetWindowRect(hwnd, &rFly);
                    GetWindowRect(g_barHwnd, &rBar);
                    if (!PtInRect(&rFly, pt) && !PtInRect(&rBar, pt)) {
                        CloseFlyout();
                    }
                }
                return 0;
            }
            break;

        case WM_MOUSEMOVE: {
            if (g_draggingVolume) {
                UpdateSliderFromMouseX(GET_X_LPARAM(lParam));
                return 0;
            }
            FlyoutZoneId z = HitTestFlyout(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (z != g_flyoutHovered) {
                g_flyoutHovered = z;
                RenderFlyout();
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            FlyoutZoneId z = HitTestFlyout(x, y);
            if (z == FlyoutZoneId::VolumeSlider) {
                g_draggingVolume = true;
                SetCapture(hwnd);
                UpdateSliderFromMouseX(x);
                return 0;
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (g_draggingVolume) {
                g_draggingVolume = false;
                ReleaseCapture();
                return 0;
            }
            FlyoutZoneId z = HitTestFlyout(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            switch (z) {
                case FlyoutZoneId::OpenSettings:
                    OpenSettingsWindow();
                    break;
                case FlyoutZoneId::ToggleScreenMode: {
                    Config cur = SnapshotConfig();
                    SetStrOverride(L"ov.screenSpaceMode",
                        cur.screenSpaceMode == ScreenSpaceMode::Overlay ? L"smart_appbar" : L"overlay");
                    LoadConfig();
                    RefreshBarNow();
                    if (g_settingsOpen) RenderSettingsWindow();
                    break;
                }
                case FlyoutZoneId::ToggleAltTabHide: {
                    Config cur = SnapshotConfig();
                    SetIntOverride(L"ov.hideDuringEntireGameSession", cur.hideDuringEntireGameSession ? 0 : 1);
                    LoadConfig();
                    RefreshBarNow();
                    if (g_settingsOpen) RenderSettingsWindow();
                    break;
                }
                case FlyoutZoneId::MuteButton:
                    audio::ToggleMute();
                    RefreshBarNow();
                    break;
                case FlyoutZoneId::MediaPrev:
                    media::SendCommand(media::Command::Previous);
                    break;
                case FlyoutZoneId::MediaPlayPause:
                    media::SendCommand(media::Command::PlayPause);
                    break;
                case FlyoutZoneId::MediaNext:
                    media::SendCommand(media::Command::Next);
                    break;
                case FlyoutZoneId::ActionTaskMgr:
                    CloseFlyout();
                    ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                case FlyoutZoneId::ActionSound:
                    CloseFlyout();
                    ShellExecuteW(nullptr, L"open", L"ms-settings:sound", nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                case FlyoutZoneId::ActionDisplay:
                    CloseFlyout();
                    ShellExecuteW(nullptr, L"open", L"ms-settings:display", nullptr, nullptr, SW_SHOWNORMAL);
                    break;
                case FlyoutZoneId::ActionLock:
                    CloseFlyout();
                    LockWorkStation();
                    break;
                default:
                    break;
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (hwnd != g_settingsHwnd) {
            telemetry::UpdateActiveApp(hwnd, g_barHwnd, g_flyoutHwnd);
        }
        if (hwnd != g_barHwnd && hwnd != g_flyoutHwnd && hwnd != g_musicHwnd && hwnd != g_weatherHwnd && !gameshield::IsAltTabSurface(hwnd)) {
            if (g_flyoutOpen) CloseFlyout();
            if (g_musicOpen) CloseMusicPopup();
            if (g_weatherOpen) CloseWeatherPopup();
        }
    }
    if (g_barHwnd && IsWindow(g_barHwnd)) {
        PostMessageW(g_barHwnd, WM_AETHER_GAME_EVENT, 0, 0);
    }
}

DWORD WINAPI UiThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSEXW wcBar{};
    wcBar.cbSize = sizeof(wcBar);
    wcBar.lpfnWndProc = TopBarWndProc;
    wcBar.hInstance = hInst;
    wcBar.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcBar.lpszClassName = L"AetherBar_MainHud";
    RegisterClassExW(&wcBar);

    WNDCLASSEXW wcFly{};
    wcFly.cbSize = sizeof(wcFly);
    wcFly.lpfnWndProc = FlyoutWndProc;
    wcFly.hInstance = hInst;
    wcFly.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcFly.lpszClassName = L"AetherBar_ControlFlyout";
    RegisterClassExW(&wcFly);

    WNDCLASSEXW wcSet{};
    wcSet.cbSize = sizeof(wcSet);
    wcSet.lpfnWndProc = SettingsWndProc;
    wcSet.hInstance = hInst;
    wcSet.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcSet.lpszClassName = L"AetherBar_SettingsWnd";
    RegisterClassExW(&wcSet);

    WNDCLASSEXW wcMus{};
    wcMus.cbSize = sizeof(wcMus);
    wcMus.lpfnWndProc = MusicWndProc;
    wcMus.hInstance = hInst;
    wcMus.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcMus.lpszClassName = L"AetherBar_MusicPopup";
    RegisterClassExW(&wcMus);

    WNDCLASSEXW wcWth{};
    wcWth.cbSize = sizeof(wcWth);
    wcWth.lpfnWndProc = WeatherWndProc;
    wcWth.hInstance = hInst;
    wcWth.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcWth.lpszClassName = L"AetherBar_WeatherPopup";
    RegisterClassExW(&wcWth);

    constexpr DWORD kExStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST;
    g_barHwnd = CreateWindowExW(kExStyle, wcBar.lpszClassName, L"CleanBar", WS_POPUP,
        0, 0, 100, 30, nullptr, nullptr, hInst, nullptr);
    g_flyoutHwnd = CreateWindowExW(kExStyle, wcFly.lpszClassName, L"CleanBarFlyout", WS_POPUP,
        0, 0, 336, 316, nullptr, nullptr, hInst, nullptr);
    g_settingsHwnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, wcSet.lpszClassName,
        L"Clean Bar Settings", WS_POPUP, 0, 0, 660, 472, nullptr, nullptr, hInst, nullptr);
    g_musicHwnd = CreateWindowExW(kExStyle, wcMus.lpszClassName, L"CleanBarMusic", WS_POPUP,
        0, 0, 330, 204, nullptr, nullptr, hInst, nullptr);
    g_weatherHwnd = CreateWindowExW(kExStyle, wcWth.lpszClassName, L"CleanBarWeather", WS_POPUP,
        0, 0, 308, 194, nullptr, nullptr, hInst, nullptr);

    RegisterHotKey(g_barHwnd, HOTKEY_SETTINGS_ID, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'S');
    RegisterHotKey(g_barHwnd, HOTKEY_RELOAD_ID, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'R');

    Config cfg = SnapshotConfig();
    audio::Refresh();
    telemetry::UpdateActiveApp(GetForegroundWindow(), g_barHwnd, g_flyoutHwnd);
    telemetry::Start(g_barHwnd, cfg.showGpu, cfg.showTemps);
    media::Start(g_barHwnd);
    weather::Start(g_barHwnd, cfg.showWeather, cfg.weatherCity);

    HWINEVENTHOOK hFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    HWINEVENTHOOK hMin = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    HWINEVENTHOOK hDest = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_DESTROY,
        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    SetTimer(g_barHwnd, TIMER_FAST_CLOCK, 500, nullptr);
    SetTimer(g_barHwnd, TIMER_WATCHDOG, 300, nullptr);
    RefreshBarNow();

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hFg) UnhookWinEvent(hFg);
    if (hMin) UnhookWinEvent(hMin);
    if (hDest) UnhookWinEvent(hDest);

    media::Stop();
    weather::Stop();
    telemetry::Stop();

    if (g_barHwnd) {
        UnregisterHotKey(g_barHwnd, HOTKEY_SETTINGS_ID);
        UnregisterHotKey(g_barHwnd, HOTKEY_RELOAD_ID);
        HMONITOR mon = GetTargetMonitor(SnapshotConfig().monitorIndex);
        gameshield::ApplyAppBarState(g_barHwnd, false, 0, mon);
        DestroyWindow(g_barHwnd);
        g_barHwnd = nullptr;
    }
    if (g_flyoutHwnd) {
        DestroyWindow(g_flyoutHwnd);
        g_flyoutHwnd = nullptr;
    }
    if (g_settingsHwnd) {
        DestroyWindow(g_settingsHwnd);
        g_settingsHwnd = nullptr;
    }
    if (g_musicHwnd) {
        DestroyWindow(g_musicHwnd);
        g_musicHwnd = nullptr;
    }
    if (g_weatherHwnd) {
        DestroyWindow(g_weatherHwnd);
        g_weatherHwnd = nullptr;
    }

    g_fmtMain.Reset();
    g_fmtBold.Reset();
    g_fmtSmall.Reset();
    g_tabularTypo.Reset();
    g_weatherSurface.Cleanup();
    g_musicSurface.Cleanup();
    g_settingsSurface.Cleanup();
    g_flyoutSurface.Cleanup();
    g_barSurface.Cleanup();
    gfx::g_wicFactory.Reset();

    UnregisterClassW(wcBar.lpszClassName, hInst);
    UnregisterClassW(wcFly.lpszClassName, hInst);
    UnregisterClassW(wcSet.lpszClassName, hInst);
    UnregisterClassW(wcMus.lpszClassName, hInst);
    UnregisterClassW(wcWth.lpszClassName, hInst);
    CoUninitialize();
    return 0;
}

bool Start() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_uiThreadId);
    return g_uiThread != nullptr;
}

void Stop() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_uiThreadId) PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 2000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void NotifySettingsChanged() {
    ClearAllOverrides();
    if (g_barHwnd && IsWindow(g_barHwnd)) {
        PostMessageW(g_barHwnd, WM_AETHER_RELOAD, 0, 0);
    }
}

} // namespace ui
} // namespace aether

// ============================================================================
// Windhawk Tool-Mod Lifecycle
// ============================================================================
BOOL WhTool_ModInit() {
    aether::LoadConfig();
    return aether::ui::Start() ? TRUE : FALSE;
}

void WhTool_ModSettingsChanged() {
    aether::ui::NotifySettingsChanged();
}

void WhTool_ModUninit() {
    aether::ui::Stop();
}

// ============================================================================
// Windhawk Dedicated Tool-Mod Process Launcher
// (Runs mod cleanly in an isolated explorer.exe -tool-mod process)
// ============================================================================
bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; ++i) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; ++i) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) + ntHeaders->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;

    WCHAR exePath[MAX_PATH]{};
    DWORD pathLen = GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath));
    if (pathLen == 0 || pathLen == ARRAYSIZE(exePath)) return;

    WCHAR cmdLine[MAX_PATH + 128]{};
    swprintf_s(cmdLine, L"\"%s\" -tool-mod \"%s\"", exePath, WH_MOD_ID);

    HMODULE kernelMod = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelMod) kernelMod = GetModuleHandleW(L"kernel32.dll");
    if (!kernelMod) return;

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto pCreateProcessInternalW = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(kernelMod, "CreateProcessInternalW"));
    if (!pCreateProcessInternalW) return;

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (pCreateProcessInternalW(nullptr, exePath, cmdLine, nullptr, nullptr, FALSE,
            NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) return;
    WhTool_ModUninit();
    ExitProcess(0);
}
