// ==WindhawkMod==
// @id              tgisland-dynamic-island
// @name            Dynamic Island for Windows 10 & 11 (TGIsland)
// @description     TGIsland floating HUD for Windows 10 & 11 featuring a 4-band EQ music visualizer, timeline scrubbing, scroll-wheel volume & brightness, inline stopwatch, and redesigned live alerts.
// @version         1.0.0
// @author          Tejash
// @github          https://github.com/Tejash2649
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lshcore -ld2d1 -ldwrite -ldwmapi -lgdi32 -luser32 -lshell32 -lruntimeobject -lwindowscodecs -lavrt -lsetupapi -lwinhttp -lpdh
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island for Windows 10 & 11 (TGIsland)

**TGIsland** is an interactive floating HUD overlay built natively with hardware-accelerated Direct2D for Windows 10 and Windows 11. It brings reactive media controls, a live 4-band audio equalizer, quick hardware controls, and clean system alerts into a single fluid pill at the top (or bottom) of your screen.

---

## Key Features

- **4-Band Audio Visualizer & Peak Lightning:** Splits playback audio (speakers & Bluetooth headphones) into **Treble**, **Upper-Mid**, **Low-Mid / Volume**, and **Bass** across 4 bars (left-to-right). Bars smoothly bloom into electric purple on heavy hits and trigger a crackling lightning animation on peak bass drops.
- **Click-to-Toggle Bars & Timeline Scrubber:** Click the 4 visualizer bars (or paused grey dots) in either closed or expanded view to Play/Pause. Expand TGIsland to scrub or rewind directly along the track progress bar.
- **Scroll-Wheel Volume & Brightness:** Scroll directly on closed TGIsland to adjust system volume (with live volume HUD feedback). Scroll on the **Eye icon** to increase or decrease screen brightness on supported laptop displays.
- **Inline Stopwatch & TG Timer Sync:** Built-in `00:00` stopwatch next to the clock (continues past 59 minutes cleanly as `1h 07m`) with optional TG Timer synchronization.
- **Color Emoji Support & Redesigned Alerts:** Full color emoji rendering across track titles, notifications, and clipboard previews, alongside redesigned Volume, Notification, Clipboard, Caps/Num Lock, Battery, and Device alerts.
- **Pure Black Right-Click Menu & Themes:** Right-click TGIsland anytime to open a sleek black context menu with instant transparency presets, pin/hover options, and 5 curated themes (**Black**, **Graphite**, **Abyssal Indigo**, **Crimson Velvet**, and **Forest Obsidian**).
- **Privacy Indicators & Multi-Monitor Support:** Live pulsing microphone (orange) and camera (green) dots, plus target monitor selection and Follow Mouse mode.

---

## Controls Cheat Sheet

- **Hover or Click:** Expands TGIsland to show full media controls or calendar dashboard.
- **Click the 4 Bars / Grey Dots:** Play / Pause active media.
- **Scroll Closed TGIsland:** Adjusts system master volume.
- **Scroll Eye Icon:** Adjusts screen brightness.
- **Click Eye Icon:** Toggles Always-on-Top vs Desktop-only mode.
- **Scroll Expanded TGIsland:** Switches between Media view and Calendar dashboard.
- **Middle-Click:** Mutes / unmutes system audio.
- **Right-Click:** Opens the black TGIsland quick settings & theme menu.

---

## Credits

- Built and customized by **Tejash** as **TGIsland**.
- Based on the open-source MIT *Dynamic Island for Windows* project by **Himanshu** (`devcode90`) & `ciizerr`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Appearance:
  - Position: top-center
    $name: Position
    $description: Where TGIsland should appear on your screen.
    $options:
      - top-center: Top Center
      - top-left: Top Left
      - top-right: Top Right
      - bottom-center: Bottom Center
  - TargetMonitor: primary
    $name: Target Monitor
    $description: Select the display for TGIsland. Falls back safely to the Primary Monitor if unavailable.
    $options:
      - 'primary': Primary Monitor
      - '1': Display 1
      - '2': Display 2
      - '3': Display 3
      - '4': Display 4
      - '5': Display 5
      - 'follow': Follow Mouse (Active Monitor)
  - OffsetX: 0
    $name: Offset X
    $description: Adjust horizontal position (in pixels). Positive moves right, negative moves left.
  - OffsetY: 0
    $name: Offset Y
    $description: Adjust vertical position (in pixels). Positive moves down, negative moves up.
  - SizeScale: '1.0'
    $name: Size scale
    $description: Scales TGIsland and all its contents larger or smaller.
    $options:
      - '0.8': 0.8x
      - '1.0': 1.0x
      - '1.2': 1.2x
      - '1.5': 1.5x
      - '1.8': 1.8x
      - '2.0': 2.0x
      - '2.5': 2.5x
  - AutoHideIdleSeconds: '0'
    $name: Auto-hide idle TGIsland
    $description: Hide TGIsland when idle after this many seconds of inactivity. 0 disables auto-hide.
    $options:
      - '-1': Hide instantly
      - '0': Never hide (default)
      - '5': Hide after 5 seconds
      - '10': Hide after 10 seconds
      - '30': Hide after 30 seconds
      - '60': Hide after 60 seconds
  - UnhideOnHover: true
    $name: Unhide on hover
    $description: Allow hidden TGIsland to reappear when hovering your cursor over its area.
  - AutoDpiScale: true
    $name: Auto DPI scaling
    $description: Automatically scales TGIsland to match your monitor DPI.
  - W11Style: false
    $name: Native Windows 11 card style
    $description: Switches TGIsland from a classic rounded pill to a Windows 11 rounded card.
  - AlwaysOnTop: true
    $name: Always on top
    $description: Keeps TGIsland above other windows.
  - ExpandOnHover: true
    $name: Expand on hover
    $description: Expand TGIsland automatically on hover. Disable to expand on click only.
  - AnimationSpeed: normal
    $name: Animation speed
    $description: Controls how quickly TGIsland expands and collapses.
    $options:
      - slow: Slow
      - normal: Normal
      - fast: Fast
  $name: Appearance & Behavior
- Themes:
  - AccentColorMode: auto
    $name: Accent color mode
    $description: How the accent color is chosen. Auto samples the active album artwork.
    $options:
      - auto: Auto (album art)
      - system: Windows Accent
      - custom: Custom hex
  - CustomAccentHex: "#4cc9f0"
    $name: Custom accent hex
    $description: Hex color used when Accent color mode is set to Custom.
  - IslandBgColor: "#050507"
    $name: TGIsland background color
    $description: Hex color for TGIsland surface. Theme presets are also in the right-click menu.
  - TextPrimaryColor: "#F5F5F7"
    $name: Primary text color
    $description: Hex color for titles and main text.
  - TextSecondaryColor: "#8E8E93"
    $name: Secondary text color
    $description: Hex color for artists, timestamps, and secondary labels.
  - TintIntensity: 72
    $name: Background tint intensity
    $description: 0 to 100. Controls dark tint behind the TGIsland surface.
  - IslandOpacity: 96
    $name: TGIsland opacity
    $description: 35 to 100. Lower values make TGIsland more translucent.
  $name: Colors & Theming
- Modules:
  - Media: true
    $name: Media module
    $description: Shows album art, EQ visualizer, timeline scrubber, and playback controls.
  - Clipboard: true
    $name: Clipboard module
    $description: Shows a compact alert preview when copying text or images.
  - Battery: true
    $name: Battery module
    $description: Shows alerts for power connection and low battery.
  - Progress: true
    $name: Progress module
    $description: Shows a progress ring and status card for file transfers.
  - GameOverlay: false
    $name: Enable game overlay mode
    $description: Replaces the idle clock with live FPS, CPU, and RAM metrics.
  - ShowMetricText: false
    $name: Show labels in metric chips
    $description: Displays labels like CPU and RAM inside game overlay chips.
  - WeatherCity: ""
    $name: Weather City (Optional)
    $description: Reserved optional city setting.
  - WeatherFahrenheit: false
    $name: Use Fahrenheit
    $description: Reserved temperature unit setting.
  $name: Modules & Features
*/
// ==/WindhawkModSettings==

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <unknwn.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <setupapi.h>
#include <dbt.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <shcore.h>
#include <windowsx.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <objbase.h>
#include <wrl/client.h>
#include <uiautomation.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#include <wbemidl.h>
#include <pdh.h>
#include <pdhmsg.h>
#pragma comment(lib, "pdh.lib")

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cstring>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#if __has_include(<winrt/Windows.UI.Notifications.Management.h>) && \
    __has_include(<winrt/Windows.UI.Notifications.h>)
#define DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER 1
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#else
#define DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER 0
#endif

using Microsoft::WRL::ComPtr;
using namespace std::chrono_literals;

namespace {

constexpr wchar_t kWindowClass[] = L"Windhawk.TGIslandHud";
constexpr UINT WM_APP_LAYOUT_CHANGED = WM_APP + 0x442;
constexpr UINT WM_APP_NEW_EVENT = WM_APP + 0x443;
constexpr float kRenderPadX = 28.0f;
constexpr float kRenderPadY = 22.0f;

enum class IslandKind {
    Idle,
    Media,
    Progress,
    Clipboard,
    Notification,
    Volume,
    BatteryLow,
    CapsLock,
    Device,
    Split,
};

enum class Position {
    TopCenter,
    TopLeft,
    TopRight,
    BottomCenter,
};

enum class AccentMode {
    Auto,
    System,
    Custom,
};

struct Settings {
    Position position = Position::TopCenter;
    int targetMonitor = 0;
    int offsetX = 0;
    int offsetY = 0;
    float sizeScale = 1.0f;
    AccentMode accentMode = AccentMode::Auto;
    D2D1_COLOR_F customAccent = D2D1::ColorF(0x4cc9f0);
    float animationSpeed = 1.0f;
    bool media = true;
    bool clipboard = true;
    bool battery = true;
    bool progress = true;
    float tintOpacity = 0.72f;
    float islandOpacity = 0.96f;
    bool gameOverlay = false;
    bool showMetricText = true;
    std::wstring weatherCity;
    bool weatherFahrenheit = false;
    int autoHideIdleSeconds = 0;
    bool unhideOnHover = true;
    bool alwaysOnTop = true;
    bool expandOnHover = true;
    bool autoDpiScale = true;
    bool w11Style = false;
    // Color customization (TGIsland Black default)
    D2D1_COLOR_F islandBgColor = D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f); // #050507
    D2D1_COLOR_F textPrimaryColor = D2D1::ColorF(0.961f, 0.961f, 0.969f, 1.0f); // #F5F5F7
    D2D1_COLOR_F textSecondaryColor = D2D1::ColorF(0.557f, 0.557f, 0.576f, 1.0f); // #8E8E93
};

struct BitmapPixels {
    std::vector<uint8_t> bgra;
    UINT width = 0;
    UINT height = 0;
    uint64_t generation = 0;
    D2D1_COLOR_F sampledAccent = D2D1::ColorF(0x4cc9f0);
};

struct MediaSnapshot {
    bool available = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    std::wstring sourceAppUserModelId;
    std::wstring sourceName;
    std::wstring sourceBadge;
    BitmapPixels art;
    BitmapPixels sourceIcon;
    uint64_t artGeneration = 0;
    uint64_t sourceIconGeneration = 0;
    double artChangedAt = 0.0;
    int64_t positionTicks = 0;
    int64_t endTicks = 0;
    int64_t lastUpdatedTicks = 0;
};

struct ClipboardSnapshot {
    bool active = false;
    bool image = false;
    std::wstring text;
    std::wstring appName;
    BitmapPixels appIcon;
    double expiresAt = 0.0;
};

struct BatterySnapshot {
    bool active = false;
    bool low = false;
    bool charging = false;
    int percent = 100;
    DWORD secondsRemaining = BATTERY_LIFE_UNKNOWN;
    double expiresAt = 0.0;
};

struct ProgressSnapshot {
    bool active = false;
    int percent = 0;
};

struct NotificationSnapshot {
    bool active = false;
    std::wstring app;
    std::wstring title;
    std::wstring body;
    BitmapPixels icon;
    double expiresAt = 0.0;
};

struct VolumeSnapshot {
    bool active = false;
    int percent = 0;
    bool muted = false;
    std::wstring deviceName;
    double expiresAt = 0.0;
};

struct CapsLockSnapshot {
    bool active = false;
    bool capsOn = false;
    bool numOn = false;
    bool isNumEvent = false;
    double expiresAt = 0.0;
};

enum class DeviceEventType {
    Connected,
    Disconnected,
};

struct DeviceSnapshot {
    bool active = false;
    DeviceEventType eventType = DeviceEventType::Connected;
    std::wstring deviceName;  // e.g. "USB Drive" or "Bluetooth Device"
    bool isBluetoothLike = false;
    double expiresAt = 0.0;
};

struct SystemSnapshot {
    int volumePercent = 0;
    bool volumeMuted = false;
    int cpuPercent = 0;
    int memoryPercent = 0;
    int diskFreePercent = 0;
    int renderFps = 0;
    int gpuPercent = -1;
    bool charging = false;
    bool micActive = false;      // orange dot: microphone in use
    bool cameraActive = false;   // green dot: camera in use
    std::wstring foregroundTitle;
};

struct Activity {
    IslandKind kind = IslandKind::Idle;
    float width = 120.0f;
    float height = 36.0f;
};

struct WeatherSnapshot {
    bool hasData = false;
    float temperature = 0.0f;
    int weatherCode = 0;
    std::wstring city;
    std::wstring weatherDesc;
    std::wstring windSpeed;
    std::wstring windDir;
    std::wstring humidity;
    std::wstring feelsLike;
    double lastUpdated = 0.0;
};

struct SharedState {
    MediaSnapshot media;
    ClipboardSnapshot clipboard;
    NotificationSnapshot notification;
    VolumeSnapshot volume;
    CapsLockSnapshot capsLock;
    DeviceSnapshot device;
    BatterySnapshot battery;
    ProgressSnapshot progress;
    SystemSnapshot system;
    WeatherSnapshot weather;
    std::array<float, 4> audioBands{};
    std::array<float, 48> waveform{};
    size_t waveformWrite = 0;
    double lastAudioActiveTime = 0.0;
    bool muted = false;
};

struct SpringValue {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;

    void Reset(float v) {
        value = target = v;
        velocity = 0.0f;
    }

    void Step(float dt, float stiffness, float damping) {
        const float displacement = value - target;
        const float acceleration = -stiffness * displacement - damping * velocity;
        velocity += acceleration * dt;
        value += velocity * dt;

        if (std::fabs(value - target) < 0.01f && std::fabs(velocity) < 0.01f) {
            value = target;
            velocity = 0.0f;
        }
    }
};

Settings g_settings;
std::mutex g_stateMutex;
SharedState g_state;
std::atomic<uint64_t> g_artGenerationCounter = 0;

HWND g_hwnd = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_mediaWakeEvent = nullptr;
std::atomic<bool> g_isScrubbing{false};
std::atomic<float> g_scrubRatio{0.0f};
HANDLE g_settingsChangedEvent = nullptr;
HANDLE g_renderThread = nullptr;
HANDLE g_mediaThread = nullptr;
HANDLE g_audioThread = nullptr;
HANDLE g_weatherThread = nullptr;
HANDLE g_notificationThread = nullptr;
std::atomic<bool> g_running = false;
std::atomic<int> g_idleTab = 0;
// Accessed only by the overlay thread, including rendering and input.
bool g_stopwatchRunning = false;
double g_stopwatchAccumulated = 0.0;
double g_stopwatchStarted = 0.0;
D2D1_RECT_F g_stopwatchRect = {};
bool g_stopwatchPressed = false;
bool g_stopwatchResetClick = false;
ULONGLONG g_stopwatchLastClick = 0;
POINT g_stopwatchLastPoint = {};
D2D1_RECT_F g_eyeRect = {};
bool g_eyePressed = false;
D2D1_RECT_F g_waveformRect = {};
bool g_waveformPressed = false;
D2D1_RECT_F g_mediaButtonRects[3] = {};
std::atomic<bool> g_layoutDirty = true;
std::atomic<bool> g_clickExpanded = false;
std::atomic<int> g_pressedMediaButton = -1;
std::atomic<float> g_currentPillWidth = 0.0f;
std::atomic<float> g_currentPillHeight = 0.0f;
std::atomic<float> g_currentPillNudge = 0.0f;
std::atomic<bool> g_isHovered = false;
std::atomic<bool> g_suppressHoverUntilLeave{false};
FILETIME g_prevIdleTime = {};
FILETIME g_prevKernelTime = {};
FILETIME g_prevUserTime = {};
UINT g_shellHookMessage = 0;
bool g_volumeInitialized = false;
std::atomic<double> g_lastNudgeTime = 0.0;

constexpr GUID kSubTypeIeeeFloat = {
    0x00000003,
    0x0000,
    0x0010,
    {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71},
};



double NowSeconds() {
    using clock = std::chrono::steady_clock;
    static const auto start = clock::now();
    return std::chrono::duration<double>(clock::now() - start).count();
}

float Clamp(float v, float lo, float hi) {
    return std::max(lo, std::min(hi, v));
}

int ClampInt(int v, int lo, int hi) {
    return std::max(lo, std::min(hi, v));
}

bool EqualsNoCase(std::wstring_view a, std::wstring_view b) {
    if (a.size() != b.size()) {
        return false;
    }

    for (size_t i = 0; i < a.size(); ++i) {
        if (towlower(a[i]) != towlower(b[i])) {
            return false;
        }
    }

    return true;
}

std::wstring GetStringSettingCopy(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

D2D1_COLOR_F ColorFromHex(std::wstring text, D2D1_COLOR_F fallback) {
    if (!text.empty() && text[0] == L'#') {
        text.erase(text.begin());
    }

    if (text.size() != 6) {
        return fallback;
    }

    wchar_t* end = nullptr;
    const unsigned long rgb = wcstoul(text.c_str(), &end, 16);
    if (!end || *end != L'\0') {
        return fallback;
    }

    return D2D1::ColorF(
        ((rgb >> 16) & 0xff) / 255.0f,
        ((rgb >> 8) & 0xff) / 255.0f,
        (rgb & 0xff) / 255.0f,
        1.0f);
}

// Returns the DPI scale factor for the primary monitor (1.0 = 96 DPI = 100%)
float GetPrimaryMonitorDpiScale() {
    POINT pt = {0, 0};
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(GetModuleHandleW(L"shcore.dll"), "GetDpiForMonitor"));
    if (pGetDpiForMonitor) {
        pGetDpiForMonitor(monitor, 0 /* MDT_EFFECTIVE_DPI */, &dpiX, &dpiY);
    }
    return static_cast<float>(dpiX) / 96.0f;
}

D2D1_COLOR_F GetSystemAccentColor() {
    DWORD color = 0;
    BOOL opaque = FALSE;
    using DwmGetColorizationColor_t = HRESULT(WINAPI*)(DWORD*, BOOL*);
    auto proc = reinterpret_cast<DwmGetColorizationColor_t>(
        GetProcAddress(GetModuleHandleW(L"dwmapi.dll"), "DwmGetColorizationColor"));

    if (proc && SUCCEEDED(proc(&color, &opaque))) {
        return D2D1::ColorF(
            ((color >> 16) & 0xff) / 255.0f,
            ((color >> 8) & 0xff) / 255.0f,
            (color & 0xff) / 255.0f,
            1.0f);
    }

    return D2D1::ColorF(0x4cc9f0);
}

void LoadSettings() {
    Settings next;

    const std::wstring position = GetStringSettingCopy(L"Appearance.Position");
    if (EqualsNoCase(position, L"top-left")) {
        next.position = Position::TopLeft;
    } else if (EqualsNoCase(position, L"top-right")) {
        next.position = Position::TopRight;
    } else if (EqualsNoCase(position, L"bottom-center")) {
        next.position = Position::BottomCenter;
    }

    const std::wstring scale = GetStringSettingCopy(L"Appearance.SizeScale");
    if (!scale.empty()) {
        wchar_t* end;
        float parsedScale = wcstof(scale.c_str(), &end);
        if (end != scale.c_str() && parsedScale > 0.1f && parsedScale < 10.0f) {
            next.sizeScale = parsedScale;
        }
    }

    // Auto DPI scaling: multiply sizeScale by monitor DPI factor.
    // On a 4K 200% display this doubles the island to the right physical size.
    if (Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0) {
        next.sizeScale *= GetPrimaryMonitorDpiScale();
    }

    const std::wstring accentMode = GetStringSettingCopy(L"Themes.AccentColorMode");
    if (EqualsNoCase(accentMode, L"system")) {
        next.accentMode = AccentMode::System;
    } else if (EqualsNoCase(accentMode, L"custom")) {
        next.accentMode = AccentMode::Custom;
    }

    next.customAccent = ColorFromHex(GetStringSettingCopy(L"Themes.CustomAccentHex"), next.customAccent);

    const std::wstring speed = GetStringSettingCopy(L"Appearance.AnimationSpeed");
    if (EqualsNoCase(speed, L"slow")) {
        next.animationSpeed = 0.75f;
    } else if (EqualsNoCase(speed, L"fast")) {
        next.animationSpeed = 1.35f;
    }

    next.media = Wh_GetIntSetting(L"Modules.Media") != 0;
    next.clipboard = Wh_GetIntSetting(L"Modules.Clipboard") != 0;
    next.battery = Wh_GetIntSetting(L"Modules.Battery") != 0;
    next.progress = Wh_GetIntSetting(L"Modules.Progress") != 0;
    next.tintOpacity = Clamp(Wh_GetIntSetting(L"Themes.TintIntensity") / 100.0f, 0.0f, 1.0f);
    const int settingOpacity = Wh_GetIntSetting(L"Themes.IslandOpacity");
    const int localOpacity = Wh_GetIntValue(L"IslandOpacityOverride", -1);
    next.islandOpacity = Clamp((localOpacity >= 0 ? localOpacity : settingOpacity) / 100.0f,
                               0.35f, 1.0f);
    next.gameOverlay = Wh_GetIntSetting(L"Modules.GameOverlay") != 0;
    next.showMetricText = Wh_GetIntSetting(L"Modules.ShowMetricText") != 0;
    next.weatherCity = GetStringSettingCopy(L"Modules.WeatherCity");
    next.weatherFahrenheit = Wh_GetIntSetting(L"Modules.WeatherFahrenheit") != 0;
    const std::wstring hideSec = GetStringSettingCopy(L"Appearance.AutoHideIdleSeconds");
    next.autoHideIdleSeconds = hideSec.empty() ? 0 : _wtoi(hideSec.c_str());
    next.unhideOnHover = Wh_GetIntSetting(L"Appearance.UnhideOnHover") != 0;
    next.alwaysOnTop = Wh_GetIntSetting(L"Appearance.AlwaysOnTop") != 0;
    const int localExpandOnHover = Wh_GetIntValue(L"ExpandOnHoverOverride", -1);
    next.expandOnHover = localExpandOnHover >= 0 ? (localExpandOnHover != 0) : (Wh_GetIntSetting(L"Appearance.ExpandOnHover") != 0);
    next.autoDpiScale = Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0;
    next.offsetX = Wh_GetIntSetting(L"Appearance.OffsetX");
    next.offsetY = Wh_GetIntSetting(L"Appearance.OffsetY");

    std::wstring mon = GetStringSettingCopy(L"Appearance.TargetMonitor");
    if (mon == L"primary") next.targetMonitor = 0;
    else if (mon == L"follow") next.targetMonitor = -1;
    else next.targetMonitor = _wtoi(mon.c_str());

    const int localW11Style = Wh_GetIntValue(L"W11StyleOverride", -1);
    next.w11Style = localW11Style >= 0 ? (localW11Style != 0) : (Wh_GetIntSetting(L"Appearance.W11Style") != 0);

    // Color settings Ã¢â‚¬â€ check local theme override first, then settings YAML.
    struct ThemeColors { const wchar_t* bg; const wchar_t* fg; const wchar_t* sec; };
    static constexpr ThemeColors kThemes[] = {
        {L"#050507", L"#F5F5F7", L"#8E8E93"},  // 0: Black
        {L"#18181B", L"#FAFAFA", L"#A1A1AA"},  // 1: Graphite
        {L"#090D1A", L"#EBF2FF", L"#7B93C4"},  // 2: Abyssal Indigo
        {L"#160910", L"#FDECF3", L"#B57690"},  // 3: Crimson Velvet
        {L"#07130E", L"#E8F8F0", L"#6FA88C"},  // 4: Forest Obsidian
    };
    const int theme = Wh_GetIntValue(L"TGIslandTheme", -1);
    if (theme >= 0 && theme < static_cast<int>(ARRAYSIZE(kThemes))) {
        next.islandBgColor = ColorFromHex(kThemes[theme].bg,
                                          D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f));
        next.textPrimaryColor = ColorFromHex(kThemes[theme].fg,
                                             D2D1::ColorF(0.961f, 0.961f, 0.969f, 1.0f));
        next.textSecondaryColor = ColorFromHex(kThemes[theme].sec,
                                               D2D1::ColorF(0.557f, 0.557f, 0.576f, 1.0f));
    } else {
        next.islandBgColor = ColorFromHex(GetStringSettingCopy(L"Themes.IslandBgColor"),
                                          D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f));
        next.textPrimaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextPrimaryColor"),
                                             D2D1::ColorF(0.961f, 0.961f, 0.969f, 1.0f));
        next.textSecondaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextSecondaryColor"),
                                               D2D1::ColorF(0.557f, 0.557f, 0.576f, 1.0f));
    }

    bool cityChanged = next.weatherCity != g_settings.weatherCity;
    g_settings = next;
    g_layoutDirty = true;
    if (cityChanged && g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }
}

void EnableBlurBehind(HWND hwnd) {
    DWM_BLURBEHIND blur = {};
    blur.dwFlags = DWM_BB_ENABLE;
    blur.fEnable = FALSE;
    DwmEnableBlurBehindWindow(hwnd, &blur);
}



struct MonitorEnumData {
    std::vector<HMONITOR> monitors;
};

BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM dwData) {
    auto* data = reinterpret_cast<MonitorEnumData*>(dwData);
    data->monitors.push_back(hMonitor);
    return TRUE;
}

RECT GetAnchorWorkRect() {
    HMONITOR selectedMonitor = nullptr;

    if (g_settings.targetMonitor == -1) {
        POINT pt = {0, 0};
        GetCursorPos(&pt);
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    } else if (g_settings.targetMonitor > 0) {
        MonitorEnumData data;
        EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&data));
        
        int index = g_settings.targetMonitor - 1;
        if (index >= 0 && index < static_cast<int>(data.monitors.size())) {
            selectedMonitor = data.monitors[index];
        }
    }

    if (!selectedMonitor) {
        POINT pt = {0, 0};
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }

    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(selectedMonitor, &mi);
    return mi.rcWork;
}

bool IsAlwaysOnTopEnabled() {
    const int overrideValue = Wh_GetIntValue(L"EyeAlwaysOnTop", -1);
    return overrideValue < 0 ? g_settings.alwaysOnTop : overrideValue != 0;
}

void PositionOverlayWindow(HWND hwnd, int width, int height) {
    RECT work = GetAnchorWorkRect();
    int x = work.left + (work.right - work.left - width) / 2;
    int y = work.top + 8;

    switch (g_settings.position) {
        case Position::TopLeft:
            x = work.left + 16;
            y = work.top + 8;
            break;
        case Position::TopRight:
            x = work.right - width - 16;
            y = work.top + 8;
            break;
        case Position::BottomCenter:
            x = work.left + (work.right - work.left - width) / 2;
            y = work.bottom - height - 40;
            break;
        case Position::TopCenter:
        default:
            break;
    }

    HWND zOrder = IsAlwaysOnTopEnabled() ? HWND_TOPMOST : HWND_NOTOPMOST;
    
    // Manage owner window to firmly anchor to desktop when alwaysOnTop is false
    if (IsAlwaysOnTopEnabled()) {
        SetWindowLongPtr(hwnd, GWLP_HWNDPARENT, 0);
    } else {
        HWND hProgman = FindWindowW(L"Progman", nullptr);
        if (hProgman) {
            SetWindowLongPtr(hwnd, GWLP_HWNDPARENT, reinterpret_cast<LONG_PTR>(hProgman));
        }
    }

    x += g_settings.offsetX;
    y += g_settings.offsetY;
    SetWindowPos(hwnd, zOrder, x, y, width, height,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
}

bool DecodeImageBytesToPixels(const std::vector<uint8_t>& bytes, BitmapPixels* outPixels) {
    if (!outPixels || bytes.empty()) {
        return false;
    }

    ComPtr<IWICImagingFactory> factory;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&factory));
    if (FAILED(hr)) {
        return false;
    }

    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!mem) {
        return false;
    }

    void* locked = GlobalLock(mem);
    memcpy(locked, bytes.data(), bytes.size());
    GlobalUnlock(mem);

    ComPtr<IStream> stream;
    hr = CreateStreamOnHGlobal(mem, TRUE, &stream);
    if (FAILED(hr)) {
        GlobalFree(mem);
        return false;
    }

    ComPtr<IWICBitmapDecoder> decoder;
    hr = factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad,
                                          &decoder);
    if (FAILED(hr)) {
        return false;
    }

    ComPtr<IWICBitmapFrameDecode> frame;
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr)) {
        return false;
    }

    ComPtr<IWICFormatConverter> converter;
    hr = factory->CreateFormatConverter(&converter);
    if (FAILED(hr)) {
        return false;
    }

    hr = converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapDitherTypeNone, nullptr, 0.0,
                               WICBitmapPaletteTypeCustom);
    if (FAILED(hr)) {
        return false;
    }

    UINT width = 0;
    UINT height = 0;
    converter->GetSize(&width, &height);
    if (!width || !height || width > 2048 || height > 2048) {
        return false;
    }

    BitmapPixels pixels;
    pixels.width = width;
    pixels.height = height;
    pixels.bgra.resize(static_cast<size_t>(width) * height * 4);

    hr = converter->CopyPixels(nullptr, width * 4,
                               static_cast<UINT>(pixels.bgra.size()),
                               pixels.bgra.data());
    if (FAILED(hr)) {
        return false;
    }

    struct Bucket {
        uint32_t count = 0;
        uint32_t r = 0;
        uint32_t g = 0;
        uint32_t b = 0;
    };

    std::array<Bucket, 16 * 16 * 16> buckets{};
    for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
        const uint8_t alpha = pixels.bgra[i + 3];
        const uint8_t blue = pixels.bgra[i + 0];
        const uint8_t green = pixels.bgra[i + 1];
        const uint8_t red = pixels.bgra[i + 2];
        if (alpha < 32) {
            continue;
        }

        const int maxc = std::max({red, green, blue});
        const int minc = std::min({red, green, blue});
        const int luminance = (54 * red + 183 * green + 19 * blue) / 256;
        const int saturation = maxc - minc;
        if (luminance < 28 || luminance > 232 || saturation < 24) {
            continue;
        }

        const size_t bucketIndex = ((red >> 4) << 8) | ((green >> 4) << 4) | (blue >> 4);
        Bucket& bucket = buckets[bucketIndex];
        const uint32_t weight = 1 + static_cast<uint32_t>(saturation / 48);
        bucket.count += weight;
        bucket.r += red * weight;
        bucket.g += green * weight;
        bucket.b += blue * weight;
    }

    const Bucket* best = nullptr;
    for (const Bucket& bucket : buckets) {
        if (!best || bucket.count > best->count) {
            best = &bucket;
        }
    }

    if (best && best->count > 0) {
        pixels.sampledAccent = D2D1::ColorF(
            Clamp((best->r / static_cast<float>(best->count)) / 255.0f, 0.14f, 1.0f),
            Clamp((best->g / static_cast<float>(best->count)) / 255.0f, 0.14f, 1.0f),
            Clamp((best->b / static_cast<float>(best->count)) / 255.0f, 0.14f, 1.0f),
            1.0f);
    }

    pixels.generation = ++g_artGenerationCounter;
    *outPixels = std::move(pixels);
    return true;
}

bool IconToPixels(HICON icon, UINT size, BitmapPixels* outPixels) {
    if (!icon || !outPixels || !size) {
        return false;
    }

    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    if (!dc) {
        return false;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = static_cast<LONG>(size);
    bi.bmiHeader.biHeight = -static_cast<LONG>(size);
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(dc);
        return false;
    }

    // Fill with transparent black (alpha=0) so icon edges don't bleed dark fringe.
    HGDIOBJ old = SelectObject(dc, bitmap);
    RECT fill = {0, 0, static_cast<LONG>(size), static_cast<LONG>(size)};
    // Use NULL_BRUSH (transparent) then manually zero-fill the BGRA buffer after copy.
    FillRect(dc, &fill, reinterpret_cast<HBRUSH>(GetStockObject(NULL_BRUSH)));
    // Zero out the bits so background is fully transparent before drawing icon.
    ZeroMemory(bits, static_cast<size_t>(size) * size * 4);
    DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);

    BitmapPixels pixels;
    pixels.width = size;
    pixels.height = size;
    pixels.bgra.resize(static_cast<size_t>(size) * size * 4);
    memcpy(pixels.bgra.data(), bits, pixels.bgra.size());

    // Older icons can have no alpha in the color bitmap. Treat black pixels as
    // transparent only when the icon did not write any alpha at all.
    bool hasAlpha = false;
    for (size_t i = 3; i < pixels.bgra.size(); i += 4) {
        if (pixels.bgra[i] != 0) {
            hasAlpha = true;
            break;
        }
    }
    if (!hasAlpha) {
        // No alpha channel: treat near-black as transparent, rest as opaque.
        for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
            const bool black = pixels.bgra[i] < 4 && pixels.bgra[i + 1] < 4 && pixels.bgra[i + 2] < 4;
            pixels.bgra[i + 3] = black ? 0 : 255;
        }
    } else {
        // Convert to premultiplied alpha so D2D renders edges cleanly without dark fringing.
        for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
            const uint8_t a = pixels.bgra[i + 3];
            if (a < 255 && a > 0) {
                pixels.bgra[i + 0] = static_cast<uint8_t>(pixels.bgra[i + 0] * a / 255);
                pixels.bgra[i + 1] = static_cast<uint8_t>(pixels.bgra[i + 1] * a / 255);
                pixels.bgra[i + 2] = static_cast<uint8_t>(pixels.bgra[i + 2] * a / 255);
            }
        }
    }

    pixels.generation = ++g_artGenerationCounter;
    *outPixels = std::move(pixels);

    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    return true;
}

bool ProcessImageNameForPid(DWORD pid, std::wstring* imageName) {
    if (!pid || !imageName) {
        return false;
    }

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return false;
    }

    wchar_t path[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(path);
    const bool ok = QueryFullProcessImageNameW(process, 0, path, &size) != FALSE;
    CloseHandle(process);
    if (ok) {
        *imageName = path;
    }
    return ok;
}

HICON CopyWindowIcon(HWND hwnd, WPARAM iconType) {
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hwnd, WM_GETICON, iconType, 0,
                        SMTO_ABORTIFHUNG | SMTO_BLOCK, 80, &result);
    return result ? CopyIcon(reinterpret_cast<HICON>(result)) : nullptr;
}

HICON getProcessIcon(DWORD pid) {
    std::wstring path;
    if (ProcessImageNameForPid(pid, &path) && !path.empty()) {
        HICON hIcon = nullptr;
        UINT iconId = 0;
        // Try to fetch a high-res 64x64 icon first to avoid pixelated icons
        using PrivateExtractIconsW_t = UINT(WINAPI*)(LPCWSTR, int, int, int, HICON*, UINT*, UINT, UINT);
        static auto pPrivateExtractIconsW = reinterpret_cast<PrivateExtractIconsW_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "PrivateExtractIconsW"));
        if (pPrivateExtractIconsW && pPrivateExtractIconsW(path.c_str(), 0, 64, 64, &hIcon, &iconId, 1, 0) == 1 && hIcon) {
            return hIcon;
        }

        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_LARGEICON)) {
            return sfi.hIcon;
        }

        HICON large = nullptr;
        HICON small = nullptr;
        if (ExtractIconExW(path.c_str(), 0, &large, &small, 1) > 0) {
            if (small) {
                DestroyIcon(small);
            }
            if (large) {
                return large;
            }
        }
    }

    return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}

HICON getWindowIcon(HWND hwnd) {
    if (!hwnd) {
        return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
    }

    if (HICON icon = CopyWindowIcon(hwnd, ICON_BIG)) {
        return icon;
    }
    if (HICON icon = CopyWindowIcon(hwnd, ICON_SMALL)) {
        return icon;
    }

    if (auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON))) {
        return CopyIcon(icon);
    }
    if (auto icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM))) {
        return CopyIcon(icon);
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return getProcessIcon(pid);
}

std::wstring ToLowerCopy(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](wchar_t ch) { return static_cast<wchar_t>(towlower(ch)); });
    return value;
}

std::wstring BaseNameFromPath(std::wstring path) {
    const size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        path.erase(0, slash + 1);
    }
    return path;
}

std::wstring StripExtension(std::wstring value) {
    const size_t dot = value.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        value.resize(dot);
    }
    return value;
}

bool ProcessImageNameForWindow(HWND hwnd, std::wstring* imageName) {
    if (!imageName) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return false;
    }

    return ProcessImageNameForPid(pid, imageName);
}

std::wstring FriendlyMediaSourceName(std::wstring_view source) {
    const std::wstring lower = ToLowerCopy(std::wstring(source));
    if (lower.find(L"youtube") != std::wstring::npos) return L"YouTube";
    if (lower.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lower.find(L"chrome") != std::wstring::npos) return L"Chrome";
    if (lower.find(L"msedge") != std::wstring::npos || lower.find(L"edge") != std::wstring::npos) return L"Edge";
    if (lower.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lower.find(L"wmplayer") != std::wstring::npos) return L"Windows Media";
    if (lower.find(L"zune") != std::wstring::npos || lower.find(L"media") != std::wstring::npos) return L"Media Player";

    std::wstring text(source);
    const size_t bang = text.find(L'!');
    if (bang != std::wstring::npos && bang + 1 < text.size()) {
        text.erase(0, bang + 1);
    }
    const size_t dot = text.find(L'.');
    if (dot != std::wstring::npos) {
        text.resize(dot);
    }
    return text.empty() ? L"Media" : text;
}

std::wstring MediaSourceBadge(std::wstring_view sourceName) {
    const std::wstring lower = ToLowerCopy(std::wstring(sourceName));
    if (lower.find(L"youtube") != std::wstring::npos) return L"YT";
    if (lower.find(L"spotify") != std::wstring::npos) return L"SP";
    if (lower.find(L"chrome") != std::wstring::npos) return L"CH";
    if (lower.find(L"edge") != std::wstring::npos) return L"ED";
    if (lower.find(L"firefox") != std::wstring::npos) return L"FF";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (sourceName.empty()) return L"\u25b6";
    std::wstring badge;
    badge.push_back(static_cast<wchar_t>(towupper(sourceName[0])));
    return badge;
}

bool WindowLooksLikeMediaSource(HWND hwnd, const std::wstring& sourceLower) {
    if (!IsWindowVisible(hwnd) || hwnd == g_hwnd) {
        return false;
    }

    std::wstring image;
    if (!ProcessImageNameForWindow(hwnd, &image)) {
        return false;
    }

    const std::wstring base = ToLowerCopy(BaseNameFromPath(image));
    if (base.empty()) {
        return false;
    }

    return sourceLower.find(base) != std::wstring::npos ||
           (base.find(L"chrome") != std::wstring::npos && sourceLower.find(L"chrome") != std::wstring::npos) ||
           (base.find(L"msedge") != std::wstring::npos && sourceLower.find(L"edge") != std::wstring::npos) ||
           (base.find(L"vlc") != std::wstring::npos && sourceLower.find(L"vlc") != std::wstring::npos);
}

bool IsBrowserMediaSource(std::wstring_view source) {
    const std::wstring lower = ToLowerCopy(std::wstring(source));
    return lower.find(L"chrome") != std::wstring::npos ||
           lower.find(L"edge") != std::wstring::npos ||
           lower.find(L"msedge") != std::wstring::npos ||
           lower.find(L"firefox") != std::wstring::npos ||
           lower.find(L"youtube") != std::wstring::npos;
}

std::wstring SiteBadgeFromTitle(std::wstring_view title) {
    const std::wstring lower = ToLowerCopy(std::wstring(title));
    if (lower.find(L"youtube") != std::wstring::npos) return L"YT";
    if (lower.find(L"netflix") != std::wstring::npos) return L"NF";
    if (lower.find(L"prime video") != std::wstring::npos || lower.find(L"amazon") != std::wstring::npos) return L"PV";
    if (lower.find(L"disney") != std::wstring::npos) return L"D+";
    if (lower.find(L"hotstar") != std::wstring::npos) return L"HS";
    if (lower.find(L"spotify") != std::wstring::npos) return L"SP";
    if (lower.find(L"soundcloud") != std::wstring::npos) return L"SC";
    return L"WEB";
}

struct IconCacheEntry {
    DWORD pid = 0;
    std::wstring exePath;
    BitmapPixels pixels;
    uint64_t lastUsed = 0;
};

std::mutex g_iconCacheMutex;
std::unordered_map<DWORD, IconCacheEntry> g_iconCacheByPid;
uint64_t g_iconCacheClock = 0;

BitmapPixels GetCachedProcessIconPixels(DWORD pid, UINT size) {
    std::wstring exePath;
    ProcessImageNameForPid(pid, &exePath);

    {
        std::lock_guard lock(g_iconCacheMutex);
        auto it = g_iconCacheByPid.find(pid);
        if (it != g_iconCacheByPid.end() && it->second.exePath == exePath &&
            it->second.pixels.width == size) {
            it->second.lastUsed = ++g_iconCacheClock;
            return it->second.pixels;
        }
    }

    BitmapPixels pixels;
    HICON icon = getProcessIcon(pid);
    if (icon) {
        IconToPixels(icon, size, &pixels);
        DestroyIcon(icon);
    }

    if (!pixels.bgra.empty()) {
        std::lock_guard lock(g_iconCacheMutex);
        g_iconCacheByPid[pid] = IconCacheEntry{pid, exePath, pixels, ++g_iconCacheClock};
        if (g_iconCacheByPid.size() > 32) {
            auto oldest = g_iconCacheByPid.begin();
            for (auto it = g_iconCacheByPid.begin(); it != g_iconCacheByPid.end(); ++it) {
                if (it->second.lastUsed < oldest->second.lastUsed) {
                    oldest = it;
                }
            }
            g_iconCacheByPid.erase(oldest);
        }
    }

    return pixels;
}

BitmapPixels GetWindowIconPixels(HWND hwnd, UINT size) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    BitmapPixels pixels = GetCachedProcessIconPixels(pid, size);
    if (!pixels.bgra.empty()) {
        return pixels;
    }

    HICON icon = getWindowIcon(hwnd);
    if (icon) {
        IconToPixels(icon, size, &pixels);
        DestroyIcon(icon);
    }
    return pixels;
}

bool IsIgnorableForegroundWindow(HWND hwnd, const std::wstring& title) {
    wchar_t className[128] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    const std::wstring cls = ToLowerCopy(className);
    const std::wstring lowerTitle = ToLowerCopy(title);

    std::wstring image;
    ProcessImageNameForWindow(hwnd, &image);
    const std::wstring base = ToLowerCopy(BaseNameFromPath(image));

    return title.empty() ||
           hwnd == g_hwnd ||
           cls == L"shell_traywnd" ||
           cls == L"workerw" ||
           cls == L"progman" ||
           lowerTitle.find(L"windhawk") != std::wstring::npos ||
           base == L"explorer.exe" ||
           base == L"windhawk.exe";
}

BOOL CALLBACK FindMediaSourceWindowProc(HWND hwnd, LPARAM lParam) {
    auto* data = reinterpret_cast<std::pair<const std::wstring*, HWND*>*>(lParam);
    if (WindowLooksLikeMediaSource(hwnd, *data->first)) {
        *data->second = hwnd;
        return FALSE;
    }
    return TRUE;
}

std::wstring FindBrowserMediaSiteBadge(const std::wstring& sourceAppUserModelId) {
    const std::wstring sourceLower = ToLowerCopy(sourceAppUserModelId);
    HWND found = nullptr;
    std::pair<const std::wstring*, HWND*> data{&sourceLower, &found};
    EnumWindows(FindMediaSourceWindowProc, reinterpret_cast<LPARAM>(&data));
    if (found) {
        wchar_t title[192] = {};
        GetWindowTextW(found, title, ARRAYSIZE(title));
        return SiteBadgeFromTitle(title);
    }
    return L"WEB";
}

BitmapPixels FindMediaSourceIcon(const std::wstring& sourceAppUserModelId) {
    BitmapPixels pixels;
    if (IsBrowserMediaSource(sourceAppUserModelId)) {
        // Continue searching for the browser window anyway to retrieve
        // the browser's app icon or the PWA's app icon.
    }

    const std::wstring sourceLower = ToLowerCopy(sourceAppUserModelId);
    HWND found = nullptr;
    std::pair<const std::wstring*, HWND*> data{&sourceLower, &found};
    EnumWindows(FindMediaSourceWindowProc, reinterpret_cast<LPARAM>(&data));
    if (found) {
        pixels = GetWindowIconPixels(found, 32);
    }
    return pixels;
}

struct FindAppIconData {
    const std::wstring* targetName;
    HWND bestHwnd = nullptr;
    std::unordered_map<DWORD, std::wstring> pidToProcessName;
};

BOOL CALLBACK FindAppIconWindowProc(HWND hwnd, LPARAM lParam) {
    auto* d = reinterpret_cast<FindAppIconData*>(lParam);
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    if (hwnd == g_hwnd) {
        return TRUE;
    }

    // 1. Fast path: Check window title first (lightweight check without opening process handles)
    wchar_t title[128] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    std::wstring titleLower = ToLowerCopy(title);
    if (!titleLower.empty() && titleLower.find(*d->targetName) != std::wstring::npos) {
        d->bestHwnd = hwnd;
        return FALSE; // Found via title, stop enumeration
    }

    // 2. Slow path fallback: Check process executable name
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return TRUE;
    }

    std::wstring baseNoExe;
    auto it = d->pidToProcessName.find(pid);
    if (it != d->pidToProcessName.end()) {
        baseNoExe = it->second;
    } else {
        std::wstring image;
        if (ProcessImageNameForPid(pid, &image)) {
            std::wstring base = ToLowerCopy(BaseNameFromPath(image));
            baseNoExe = base;
            if (baseNoExe.size() > 4 && baseNoExe.substr(baseNoExe.size() - 4) == L".exe") {
                baseNoExe = baseNoExe.substr(0, baseNoExe.size() - 4);
            }
            d->pidToProcessName[pid] = baseNoExe;
        } else {
            d->pidToProcessName[pid] = L"";
        }
    }

    if (!baseNoExe.empty()) {
        if (baseNoExe.find(*d->targetName) != std::wstring::npos ||
            d->targetName->find(baseNoExe) != std::wstring::npos) {
            d->bestHwnd = hwnd;
            return FALSE; // Found via process name, stop enumeration
        }
    }

    return TRUE;
}

BitmapPixels FindAppIconByName(const std::wstring& appName, UINT size) {
    BitmapPixels pixels;
    if (appName.empty()) {
        return pixels;
    }

    const std::wstring appNameLower = ToLowerCopy(appName);
    FindAppIconData data;
    data.targetName = &appNameLower;

    EnumWindows(FindAppIconWindowProc, reinterpret_cast<LPARAM>(&data));

    if (data.bestHwnd) {
        pixels = GetWindowIconPixels(data.bestHwnd, size);
    }
    return pixels;
}

std::vector<uint8_t> ReadWinRtStreamBytes(
    const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& reference) {
    std::vector<uint8_t> bytes;
    if (!reference) {
        return bytes;
    }

    auto stream = reference.OpenReadAsync().get();
    if (!stream) {
        return bytes;
    }

    const uint64_t size64 = stream.Size();
    if (size64 == 0 || size64 > 8 * 1024 * 1024) {
        return bytes;
    }

    const uint32_t size = static_cast<uint32_t>(size64);
    winrt::Windows::Storage::Streams::DataReader reader(stream.GetInputStreamAt(0));
    reader.LoadAsync(size).get();
    bytes.resize(size);
    reader.ReadBytes(winrt::array_view<uint8_t>(bytes.data(), bytes.data() + bytes.size()));
    return bytes;
}

void TriggerNudge() {
    const double now = NowSeconds();
    const double previous = g_lastNudgeTime.load();
    if (now - previous < 0.45) {
        return;
    }
    g_lastNudgeTime = now;
    HWND hwnd = g_hwnd;
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
    }
}

DWORD WINAPI MediaThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    using PlaybackStatus = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    Manager manager{nullptr};
    bool loggedUnavailable = false;

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MediaSnapshot next;
        DWORD pollWaitMs = 1000;

        try {
            if (!manager) {
                manager = Manager::RequestAsync().get();
            }

            static std::wstring s_lastTrackedAumid;

            if (manager) {
                winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession session = nullptr;
                try {
                    auto current = manager.GetCurrentSession();
                    if (current) {
                        auto status = current.GetPlaybackInfo().PlaybackStatus();
                        if (status == PlaybackStatus::Playing) {
                            session = current;
                        } else {
                            // Current is paused or changing. Check if another session is actively playing.
                            auto sessions = manager.GetSessions();
                            for (uint32_t i = 0; i < sessions.Size(); ++i) {
                                auto s = sessions.GetAt(i);
                                if (s && s.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing) {
                                    session = s;
                                    break;
                                }
                            }
                            // If no other session is actively playing, stick to the current session!
                            // NEVER hijack to a random session when paused or changing tracks!
                            if (!session) {
                                session = current;
                            }
                        }
                    } else {
                        // Current session is nullptr (can happen momentarily during track change).
                        auto sessions = manager.GetSessions();
                        // 1. Is any session actively playing?
                        for (uint32_t i = 0; i < sessions.Size(); ++i) {
                            auto s = sessions.GetAt(i);
                            if (s && s.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing) {
                                session = s;
                                break;
                            }
                        }
                        // 2. If nothing is playing, match our last tracked session (e.g. Spotify during track skip)!
                        if (!session && !s_lastTrackedAumid.empty()) {
                            for (uint32_t i = 0; i < sessions.Size(); ++i) {
                                auto s = sessions.GetAt(i);
                                if (s && s.SourceAppUserModelId().c_str() == s_lastTrackedAumid) {
                                    session = s;
                                    break;
                                }
                            }
                        }
                        // 3. Fallback only if no prior session was tracked
                        if (!session && s_lastTrackedAumid.empty() && sessions.Size() > 0) {
                            session = sessions.GetAt(0);
                        }
                    }
                } catch (...) {}

                if (session) {
                    try {
                        s_lastTrackedAumid = session.SourceAppUserModelId().c_str();
                    } catch (...) {}

                    auto playback = session.GetPlaybackInfo();
                    if (playback.PlaybackStatus() == PlaybackStatus::Changing) {
                        pollWaitMs = 150; // poll faster during track transition
                    }

                    auto properties = session.TryGetMediaPropertiesAsync().get();
                    auto timeline = session.GetTimelineProperties();

                    bool audioActive = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        audioActive = (NowSeconds() - g_state.lastAudioActiveTime < 1.2);
                    }

                    next.available = true;
                    next.playing = (playback.PlaybackStatus() == PlaybackStatus::Playing) || audioActive;
                    std::wstring titleStr = properties.Title().c_str();
                    std::wstring artistStr = properties.Artist().c_str();
                    if (titleStr.empty()) {
                        std::lock_guard lock(g_stateMutex);
                        if (g_state.media.available && !g_state.media.title.empty() &&
                            g_state.media.sourceAppUserModelId == session.SourceAppUserModelId().c_str()) {
                            titleStr = g_state.media.title;
                            artistStr = g_state.media.artist;
                        }
                    }
                    next.title = titleStr;
                    next.artist = artistStr;
                    
                    if (timeline) {
                        int64_t np = timeline.Position().count();
                        int64_t ne = timeline.EndTime().count();
                        bool npP = (playback.PlaybackStatus() == PlaybackStatus::Playing);
                        
                        std::lock_guard lock(g_stateMutex);
                        if (!g_isScrubbing.load()) {
                            if (np != g_state.media.positionTicks ||
                                ne != g_state.media.endTicks ||
                                npP != g_state.media.playing) {
                                next.positionTicks = np;
                                next.endTicks = ne;
                                next.lastUpdatedTicks = GetTickCount64();
                            } else {
                                next.positionTicks = g_state.media.positionTicks;
                                next.endTicks = g_state.media.endTicks;
                                next.lastUpdatedTicks = g_state.media.lastUpdatedTicks;
                            }
                        } else {
                            next.positionTicks = g_state.media.positionTicks;
                            next.endTicks = (ne > 0) ? ne : g_state.media.endTicks;
                            next.lastUpdatedTicks = g_state.media.lastUpdatedTicks;
                        }
                    }

                    next.sourceAppUserModelId = session.SourceAppUserModelId().c_str();
                    next.sourceName = FriendlyMediaSourceName(next.sourceAppUserModelId);
                    
                    std::wstring prevSourceAppUserModelId;
                    bool hasPrevIcon = false;
                    BitmapPixels prevIcon;
                    uint64_t prevIconGeneration = 0;
                    std::wstring prevBadge;
                    {
                        std::lock_guard lock(g_stateMutex);
                        prevSourceAppUserModelId = g_state.media.sourceAppUserModelId;
                        hasPrevIcon = !g_state.media.sourceIcon.bgra.empty();
                        prevIcon = g_state.media.sourceIcon;
                        prevIconGeneration = g_state.media.sourceIconGeneration;
                        prevBadge = g_state.media.sourceBadge;
                    }

                    if (next.sourceAppUserModelId == prevSourceAppUserModelId) {
                        next.sourceBadge = prevBadge;
                        next.sourceIcon = prevIcon;
                        next.sourceIconGeneration = prevIconGeneration;
                        
                        if (!hasPrevIcon) {
                            next.sourceIcon = FindMediaSourceIcon(next.sourceAppUserModelId);
                            next.sourceIconGeneration = next.sourceIcon.generation;
                        }
                    } else {
                        next.sourceBadge = MediaSourceBadge(next.sourceName);
                        if (IsBrowserMediaSource(next.sourceAppUserModelId)) {
                            next.sourceBadge = FindBrowserMediaSiteBadge(next.sourceAppUserModelId);
                        }
                        next.sourceIcon = FindMediaSourceIcon(next.sourceAppUserModelId);
                        next.sourceIconGeneration = next.sourceIcon.generation;
                    }

                    if (auto thumbnail = properties.Thumbnail()) {
                        std::vector<uint8_t> bytes = ReadWinRtStreamBytes(thumbnail);
                        if (!bytes.empty()) {
                            BitmapPixels decoded;
                            if (DecodeImageBytesToPixels(bytes, &decoded)) {
                                next.art = std::move(decoded);
                                next.artGeneration = next.art.generation;
                                next.artChangedAt = NowSeconds();
                            }
                        }
                    }
                }
            }
        } catch (...) {
            if (!loggedUnavailable) {
                Wh_Log(L"WinRT media session unavailable; media module will fall back to idle.");
                loggedUnavailable = true;
            }
        }

        {
            std::lock_guard lock(g_stateMutex);
            const bool wasDifferent =
                next.playing != g_state.media.playing ||
                next.title != g_state.media.title ||
                next.artist != g_state.media.artist;

            if (!g_state.media.art.bgra.empty() &&
                next.title == g_state.media.title && next.artist == g_state.media.artist) {
                next.art = g_state.media.art;
                next.artGeneration = g_state.media.artGeneration;
                next.artChangedAt = g_state.media.artChangedAt;
            }
            if (next.sourceIcon.bgra.empty() &&
                next.sourceAppUserModelId == g_state.media.sourceAppUserModelId) {
                next.sourceIcon = g_state.media.sourceIcon;
                next.sourceIconGeneration = g_state.media.sourceIconGeneration;
            }

            g_state.media = std::move(next);
            if (wasDifferent && g_state.media.available) {
                TriggerNudge();
            }
        }

        HANDLE waitHandles[] = { g_stopEvent, g_mediaWakeEvent };
        WaitForMultipleObjects(2, waitHandles, FALSE, pollWaitMs);
    }

    winrt::uninit_apartment();
    return 0;
}

#if DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER
DWORD WINAPI NotificationThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using winrt::Windows::UI::Notifications::KnownNotificationBindings;
    using winrt::Windows::UI::Notifications::NotificationKinds;
    using winrt::Windows::UI::Notifications::Management::UserNotificationListener;
    using winrt::Windows::UI::Notifications::Management::UserNotificationListenerAccessStatus;

    uint32_t lastSeenId = 0;
    bool accessLogged = false;

    try {
        auto listener = UserNotificationListener::Current();
        auto access = listener.RequestAccessAsync().get();
        if (access != UserNotificationListenerAccessStatus::Allowed) {
            Wh_Log(L"Notification listener permission not granted; shell-hook notification fallback remains active.");
            winrt::uninit_apartment();
            return 0;
        }

        while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
            try {
                auto notifications = listener.GetNotificationsAsync(NotificationKinds::Toast).get();
                for (uint32_t i = 0; i < notifications.Size(); ++i) {
                    auto userNotification = notifications.GetAt(i);
                    const uint32_t id = userNotification.Id();
                    if (id <= lastSeenId) {
                        continue;
                    }

                    NotificationSnapshot snapshot;
                    snapshot.active = true;
                    snapshot.expiresAt = NowSeconds() + 4.0;
                    auto appInfo = userNotification.AppInfo();
                    auto displayInfo = appInfo.DisplayInfo();
                    snapshot.app = displayInfo.DisplayName().c_str();
                    try {
                        auto logo = displayInfo.GetLogo({32.0f, 32.0f});
                        std::vector<uint8_t> logoBytes = ReadWinRtStreamBytes(logo);
                        if (!logoBytes.empty()) {
                            DecodeImageBytesToPixels(logoBytes, &snapshot.icon);
                        }
                    } catch (...) {
                    }

                    if (snapshot.icon.bgra.empty() && !snapshot.app.empty()) {
                        snapshot.icon = FindAppIconByName(snapshot.app, 64);
                    }

                    auto notification = userNotification.Notification();
                    auto binding = notification.Visual().GetBinding(KnownNotificationBindings::ToastGeneric());
                    if (binding) {
                        auto textElements = binding.GetTextElements();
                        if (textElements.Size() > 0) {
                            snapshot.title = textElements.GetAt(0).Text().c_str();
                        }
                        if (textElements.Size() > 1) {
                            snapshot.body = textElements.GetAt(1).Text().c_str();
                        }
                    }

                    if (snapshot.title.empty()) {
                        snapshot.title = snapshot.app.empty() ? L"New notification" : snapshot.app;
                    }
                    if (!snapshot.body.empty()) {
                        snapshot.title += L" - " + snapshot.body;
                    }
                    if (snapshot.title.size() > 120) {
                        snapshot.title.resize(120);
                        snapshot.title += L"...";
                    }

                    {
                        std::lock_guard lock(g_stateMutex);
                        g_state.notification = std::move(snapshot);
                    }
                    TriggerNudge();
                    lastSeenId = id;
                }
            } catch (const winrt::hresult_error& ex) {
                const HRESULT hr = ex.to_abi();
                Wh_Log(L"NotificationThreadProc loop WinRT error: %s (0x%08X)", ex.message().c_str(), hr);
                if (hr == E_NOTIMPL || hr == E_ACCESSDENIED || hr == REGDB_E_CLASSNOTREG) {
                    Wh_Log(L"NotificationThreadProc: Fatal/Unsupported WinRT context. Exiting WinRT notification listener thread.");
                    break;
                }
            } catch (...) {
                Wh_Log(L"NotificationThreadProc loop unknown exception.");
            }

            WaitForSingleObject(g_stopEvent, 1000);
        }
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"NotificationThreadProc initialization WinRT error: %s (0x%08X). Falling back to shell hook.", ex.message().c_str(), ex.to_abi());
    } catch (...) {
        Wh_Log(L"NotificationThreadProc initialization unknown exception. Falling back to shell hook.");
    }

    winrt::uninit_apartment();
    return 0;
}
#endif

float SampleAudioAmplitude(BYTE* data, UINT32 frames, WAVEFORMATEX* format) {
    if (!data || !frames || !format || !format->nChannels) {
        return 0.0f;
    }

    double sum = 0.0;
    size_t samples = static_cast<size_t>(frames) * format->nChannels;

    if (format->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ||
        (format->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
         format->cbSize >= sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX) &&
         IsEqualGUID(reinterpret_cast<WAVEFORMATEXTENSIBLE*>(format)->SubFormat,
                     kSubTypeIeeeFloat))) {
        auto* f = reinterpret_cast<float*>(data);
        for (size_t i = 0; i < samples; ++i) {
            sum += f[i] * f[i];
        }
    } else if (format->wBitsPerSample == 16) {
        auto* s = reinterpret_cast<int16_t*>(data);
        for (size_t i = 0; i < samples; ++i) {
            const double v = s[i] / 32768.0;
            sum += v * v;
        }
    } else if (format->wBitsPerSample == 32) {
        auto* s = reinterpret_cast<int32_t*>(data);
        for (size_t i = 0; i < samples; ++i) {
            const double v = s[i] / 2147483648.0;
            sum += v * v;
        }
    } else if (format->wBitsPerSample == 24) {
        for (size_t i = 0; i < samples; ++i) {
            int32_t val = (data[i * 3 + 0] << 8) | (data[i * 3 + 1] << 16) | (static_cast<int8_t>(data[i * 3 + 2]) << 24);
            const double v = val / 2147483648.0;
            sum += v * v;
        }
    }

    const double rms = samples ? std::sqrt(sum / samples) : 0.0;
    return Clamp(static_cast<float>(rms * 4.0), 0.0f, 1.0f);
}

void PushWaveformSample(float amplitude) {
    std::lock_guard lock(g_stateMutex);
    if (amplitude > 0.015f) {
        g_state.lastAudioActiveTime = NowSeconds();
    } else {
        for (int k = 0; k < 4; ++k) {
            g_state.audioBands[k] *= 0.82f;
            if (g_state.audioBands[k] < 0.005f) {
                g_state.audioBands[k] = 0.0f;
            }
        }
    }
    
    float lastVal = 0.0f;
    if (g_state.waveformWrite > 0) {
        lastVal = g_state.waveform[(g_state.waveformWrite - 1) % g_state.waveform.size()];
    }

    // Apply an attack/release envelope (Exponential Moving Average)
    // Quick snappy attack (0.7) for beats, buttery smooth release (0.85) for decay.
    float smoothed;
    if (amplitude > lastVal) {
        smoothed = lastVal * 0.3f + amplitude * 0.7f;
    } else {
        smoothed = lastVal * 0.85f + amplitude * 0.15f;
    }

    g_state.waveform[g_state.waveformWrite % g_state.waveform.size()] = smoothed;
    ++g_state.waveformWrite;
}

void PushAudioChunks(BYTE* data, UINT32 frames, WAVEFORMATEX* format) {
    if (!data || !frames || !format || !format->nChannels) {
        PushWaveformSample(0.0f);
        return;
    }

    const UINT32 channels = format->nChannels;
    const bool isFloat =
        format->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ||
        (format->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
         format->cbSize >= sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX) &&
         IsEqualGUID(reinterpret_cast<WAVEFORMATEXTENSIBLE*>(format)->SubFormat,
                     kSubTypeIeeeFloat));
    const bool is16 = format->wBitsPerSample == 16;
    const bool is24 = format->wBitsPerSample == 24;
    const bool is32Int = !isFloat && format->wBitsPerSample == 32;

    if (!isFloat && !is16 && !is24 && !is32Int) {
        PushWaveformSample(SampleAudioAmplitude(data, frames, format));
        return;
    }

    const float sampleRate = (format->nSamplesPerSec >= 8000 && format->nSamplesPerSec <= 192000)
                             ? static_cast<float>(format->nSamplesPerSec) : 48000.0f;

    // Filter crossover frequencies:
    // Crossover 1: Bass / Sub-bass (~200 Hz)
    // Crossover 2: Lower-mid (~850 Hz)
    // Crossover 3: Upper-mid / Treble boundary (~3500 Hz)
    const float a1 = 1.0f - std::exp(-2.0f * 3.14159265f * 200.0f / sampleRate);
    const float a2 = 1.0f - std::exp(-2.0f * 3.14159265f * 850.0f / sampleRate);
    const float a3 = 1.0f - std::exp(-2.0f * 3.14159265f * 3500.0f / sampleRate);

    static float s_lp1 = 0.0f;
    static float s_lp2 = 0.0f;
    static float s_lp3 = 0.0f;

    double sumBass = 0.0;
    double sumMidBass = 0.0;
    double sumUpperMid = 0.0;
    double sumTreble = 0.0;
    double sumVolume = 0.0;

    auto* fData = isFloat ? reinterpret_cast<float*>(data) : nullptr;
    auto* s16Data = is16 ? reinterpret_cast<int16_t*>(data) : nullptr;
    auto* s32Data = is32Int ? reinterpret_cast<int32_t*>(data) : nullptr;

    for (UINT32 frame = 0; frame < frames; ++frame) {
        float mono = 0.0f;
        const size_t chOffset = static_cast<size_t>(frame) * channels;

        if (isFloat) {
            mono = (channels > 1) ? (fData[chOffset] + fData[chOffset + 1]) * 0.5f : fData[chOffset];
        } else if (is16) {
            mono = (channels > 1) ? ((s16Data[chOffset] + s16Data[chOffset + 1]) * 0.5f) / 32768.0f
                                  : s16Data[chOffset] / 32768.0f;
        } else if (is24) {
            size_t off0 = chOffset * 3;
            int32_t val0 = (data[off0 + 0] << 8) | (data[off0 + 1] << 16) | (static_cast<int8_t>(data[off0 + 2]) << 24);
            if (channels > 1) {
                size_t off1 = (chOffset + 1) * 3;
                int32_t val1 = (data[off1 + 0] << 8) | (data[off1 + 1] << 16) | (static_cast<int8_t>(data[off1 + 2]) << 24);
                mono = ((val0 + val1) * 0.5f) / 2147483648.0f;
            } else {
                mono = val0 / 2147483648.0f;
            }
        } else if (is32Int) {
            mono = (channels > 1) ? ((s32Data[chOffset] + s32Data[chOffset + 1]) * 0.5f) / 2147483648.0f
                                  : s32Data[chOffset] / 2147483648.0f;
        }

        mono = std::clamp(mono, -2.0f, 2.0f);

        // Low-pass cascade filter bank
        s_lp1 += a1 * (mono - s_lp1);
        s_lp2 += a2 * (mono - s_lp2);
        s_lp3 += a3 * (mono - s_lp3);

        if (std::isnan(s_lp1)) s_lp1 = 0.0f;
        if (std::isnan(s_lp2)) s_lp2 = 0.0f;
        if (std::isnan(s_lp3)) s_lp3 = 0.0f;

        const float bassSig = s_lp1;
        const float midBassSig = s_lp2 - s_lp1;
        const float upperMidSig = s_lp3 - s_lp2;
        const float trebleSig = mono - s_lp3;

        sumBass += bassSig * bassSig;
        sumMidBass += midBassSig * midBassSig;
        sumUpperMid += upperMidSig * upperMidSig;
        sumTreble += trebleSig * trebleSig;
        sumVolume += mono * mono;
    }

    const float invFrames = frames ? (1.0f / static_cast<float>(frames)) : 0.0f;
    const float rmsBass = std::sqrt(static_cast<float>(sumBass * invFrames));
    const float rmsMidBass = std::sqrt(static_cast<float>(sumMidBass * invFrames));
    const float rmsUpperMid = std::sqrt(static_cast<float>(sumUpperMid * invFrames));
    const float rmsTreble = std::sqrt(static_cast<float>(sumTreble * invFrames));
    const float rmsVolume = std::sqrt(static_cast<float>(sumVolume * invFrames));

    // Master volume check (reach full height when volume > 50% or when song has super high bass/treble)
    int sysVol = 50;
    {
        std::lock_guard lock(g_stateMutex);
        sysVol = g_state.system.volumePercent;
    }

    const bool isLoudVolume = (sysVol > 50);
    const bool isSuperBass = (rmsBass >= 0.16f);
    const bool isSuperTreble = (rmsTreble >= 0.026f);

    // Dynamic gain factors:
    // When volume is > 50%, high energy sections can reach full height.
    // At volume <= 50%, reaching full height is restricted to true super high bass or treble hits.
    const float bassGain = isLoudVolume ? 4.6f : (isSuperBass ? 4.3f : 3.2f);
    const float trebleGain = isLoudVolume ? 22.0f : (isSuperTreble ? 21.0f : 15.0f);
    const float midBassGain = isLoudVolume ? 6.5f : 4.5f;
    const float upperMidGain = isLoudVolume ? 11.5f : 8.0f;
    const float volumeGain = isLoudVolume ? 4.2f : 2.8f;

    // Soft-knee progressive curve so normal songs hover at 30-65% height,
    // requiring true peak punch to reach 100% full height
    auto ApplyCurve = [](float val) -> float {
        float clamped = std::clamp(val, 0.0f, 1.0f);
        return std::pow(clamped, 1.25f);
    };

    // Right side: Bass
    const float rawBass = ApplyCurve(rmsBass * bassGain);

    // Center-Right: Lil bass and more towards volume
    const float scaledMidBass = std::clamp(rmsMidBass * midBassGain, 0.0f, 1.0f);
    const float scaledVolume = std::clamp(rmsVolume * volumeGain, 0.0f, 1.0f);
    const float rawCenterRight = ApplyCurve(0.40f * scaledMidBass + 0.60f * scaledVolume);

    // Center-Left: Lil bit treble (upper midrange)
    const float rawCenterLeft = ApplyCurve(rmsUpperMid * upperMidGain);

    // Left side: Treble
    const float rawTreble = ApplyCurve(rmsTreble * trebleGain);

    // Visualizer bars layout from Left to Right:
    // [0] = Left side: Treble
    // [1] = Center-Left: Lil bit treble
    // [2] = Center-Right: Lil bass and more towards volume
    // [3] = Right side: Bass
    const float targets[4] = { rawTreble, rawCenterLeft, rawCenterRight, rawBass };

    {
        std::lock_guard lock(g_stateMutex);
        bool active = false;
        for (int k = 0; k < 4; ++k) {
            if (targets[k] > 0.02f) active = true;

            if (targets[k] > g_state.audioBands[k]) {
                // Snappy attack for beats & transients
                const float attack = (k == 0) ? 0.85f : (k == 3 ? 0.80f : 0.75f);
                g_state.audioBands[k] = g_state.audioBands[k] * (1.0f - attack) + targets[k] * attack;
            } else {
                // Smooth natural decay
                const float decay = (k == 3) ? 0.88f : (k == 2 ? 0.85f : 0.78f);
                g_state.audioBands[k] = g_state.audioBands[k] * decay + targets[k] * (1.0f - decay);
            }
        }

        if (active) {
            g_state.lastAudioActiveTime = NowSeconds();
        }

        const float avgAmp = (rawBass + rawCenterRight + rawCenterLeft + rawTreble) * 0.25f;
        g_state.waveform[g_state.waveformWrite % g_state.waveform.size()] = avgAmp;
        ++g_state.waveformWrite;
    }
}

// --- Weather Fetching Helpers ---
std::string HttpGet(const wchar_t* host, const wchar_t* path, bool https = true) {
    std::string response;
    HINTERNET hSession = WinHttpOpen(L"DynamicIsland/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        Wh_Log(L"Weather HttpGet: WinHttpOpen failed with error %lu", GetLastError());
        return response;
    }

    HINTERNET hConnect = WinHttpConnect(hSession, host, https ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, https ? WINHTTP_FLAG_SECURE : 0);
        if (hRequest) {
            if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hRequest, nullptr)) {
                DWORD size = 0;
                DWORD downloaded = 0;
                do {
                    if (WinHttpQueryDataAvailable(hRequest, &size) && size > 0) {
                        std::vector<char> buffer(size + 1);
                        if (WinHttpReadData(hRequest, buffer.data(), size, &downloaded)) {
                            buffer[downloaded] = '\0';
                            response.append(buffer.data());
                        } else {
                            Wh_Log(L"Weather HttpGet: WinHttpReadData failed with error %lu", GetLastError());
                        }
                    }
                } while (size > 0);
            } else {
                Wh_Log(L"Weather HttpGet: WinHttpSendRequest/ReceiveResponse failed with error %lu", GetLastError());
            }
            WinHttpCloseHandle(hRequest);
        } else {
            Wh_Log(L"Weather HttpGet: WinHttpOpenRequest failed with error %lu", GetLastError());
        }
        WinHttpCloseHandle(hConnect);
    } else {
        Wh_Log(L"Weather HttpGet: WinHttpConnect failed with error %lu", GetLastError());
    }
    WinHttpCloseHandle(hSession);
    return response;
}

DWORD WINAPI WeatherThreadProc(void*) {
    // Temperature and weather module disabled
    return 0;
}

DWORD WINAPI AudioThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioClient> client;
        ComPtr<IAudioCaptureClient> capture;
        WAVEFORMATEX* mixFormat = nullptr;

        LPWSTR currentDevId = nullptr;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                      CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
        if (SUCCEEDED(hr)) {
            hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        }
        if (SUCCEEDED(hr) && device) {
            device->GetId(&currentDevId);
            hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                  reinterpret_cast<void**>(client.GetAddressOf()));
        }
        if (SUCCEEDED(hr)) {
            hr = client->GetMixFormat(&mixFormat);
        }
        if (SUCCEEDED(hr)) {
            REFERENCE_TIME bufferDuration = 10000000 / 5;
            hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                    AUDCLNT_STREAMFLAGS_LOOPBACK,
                                    bufferDuration, 0, mixFormat, nullptr);
        }
        if (SUCCEEDED(hr)) {
            hr = client->GetService(IID_PPV_ARGS(&capture));
        }
        if (SUCCEEDED(hr)) {
            hr = client->Start();
        }

        if (FAILED(hr)) {
            if (mixFormat) {
                CoTaskMemFree(mixFormat);
            }
            if (currentDevId) {
                CoTaskMemFree(currentDevId);
            }
            WaitForSingleObject(g_stopEvent, 1000);
            continue;
        }

        int checkEndpointCounter = 0;
        while (WaitForSingleObject(g_stopEvent, 16) == WAIT_TIMEOUT) {
            // Check if default audio endpoint changed (Bluetooth headphones connected/disconnected)
            if (++checkEndpointCounter >= 30) {
                checkEndpointCounter = 0;
                ComPtr<IMMDevice> currentDefault;
                if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &currentDefault))) {
                    LPWSTR newId = nullptr;
                    if (SUCCEEDED(currentDefault->GetId(&newId))) {
                        const bool changed = (currentDevId && wcscmp(currentDevId, newId) != 0);
                        CoTaskMemFree(newId);
                        if (changed) {
                            break; // Switch endpoint immediately to new Bluetooth or speaker device
                        }
                    }
                }
            }
            UINT32 packetFrames = 0;
            if (FAILED(capture->GetNextPacketSize(&packetFrames))) {
                break;
            }

            float amplitude = 0.0f;
            int packets = 0;
            while (packetFrames > 0) {
                BYTE* data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                if (FAILED(capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
                    break;
                }

                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    amplitude = std::max(amplitude, SampleAudioAmplitude(data, frames, mixFormat));
                    PushAudioChunks(data, frames, mixFormat);
                } else {
                    PushWaveformSample(0.0f);
                }
                capture->ReleaseBuffer(frames);
                ++packets;

                if (FAILED(capture->GetNextPacketSize(&packetFrames))) {
                    packetFrames = 0;
                }
            }

            if (packets > 0) {
                if (amplitude <= 0.001f) {
                    PushWaveformSample(0.0f);
                }
            } else {
                PushWaveformSample(0.0f);
            }
        }

        client->Stop();
        if (mixFormat) {
            CoTaskMemFree(mixFormat);
        }
        if (currentDevId) {
            CoTaskMemFree(currentDevId);
            currentDevId = nullptr;
        }
    }

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }

    return 0;
}

void UpdateBatterySnapshot() {
    SYSTEM_POWER_STATUS status = {};
    if (!GetSystemPowerStatus(&status)) {
        return;
    }

    bool newCharging = (status.ACLineStatus == 1);
    int newPercent = status.BatteryLifePercent == 255 ? 100 : status.BatteryLifePercent;

    bool triggerAlert = false;

    {
        std::lock_guard lock(g_stateMutex);
        static bool s_batteryInit = false;
        if (!s_batteryInit) {
            g_state.battery.charging = newCharging;
            g_state.battery.percent = newPercent;
            s_batteryInit = true;
        }

        if (g_state.battery.charging != newCharging) {
            triggerAlert = true;
        }

        if (!newCharging && newPercent < g_state.battery.percent && (newPercent == 20 || newPercent == 10)) {
            triggerAlert = true;
        }

        g_state.battery.charging = newCharging;
        g_state.battery.percent = newPercent;
        g_state.battery.secondsRemaining = status.BatteryLifeTime;
        g_state.battery.low = (!newCharging && newPercent <= 20);

        if (triggerAlert) {
            g_state.battery.active = true;
            g_state.battery.expiresAt = NowSeconds() + 4.0;
        }
    }

    if (triggerAlert) {
        TriggerNudge();
    }
}

ULONGLONG FileTimeToUInt64(FILETIME ft) {
    ULARGE_INTEGER value = {};
    value.LowPart = ft.dwLowDateTime;
    value.HighPart = ft.dwHighDateTime;
    return value.QuadPart;
}

static PDH_HQUERY g_gpuQuery = NULL;
static PDH_HCOUNTER g_gpuCounter = NULL;

static void InitGpuQuery() {
    if (g_gpuQuery == NULL) {
        if (PdhOpenQueryW(NULL, 0, &g_gpuQuery) == ERROR_SUCCESS) {
            PdhAddEnglishCounterW(g_gpuQuery, L"\\GPU Engine(*)\\Utilization Percentage", 0, &g_gpuCounter);
            PdhCollectQueryData(g_gpuQuery);
        }
    }
}

static int GetGpuUsage() {
    InitGpuQuery();
    if (!g_gpuQuery || !g_gpuCounter) return 0;
    
    PdhCollectQueryData(g_gpuQuery);
    
    DWORD bufferSize = 0;
    DWORD itemCount = 0;
    PdhGetFormattedCounterArrayW(g_gpuCounter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, NULL);
    
    if (bufferSize > 0) {
        std::vector<BYTE> buffer(bufferSize);
        PDH_FMT_COUNTERVALUE_ITEM_W* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
        
        if (PdhGetFormattedCounterArrayW(g_gpuCounter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items) == ERROR_SUCCESS) {
            double total = 0;
            for (DWORD i = 0; i < itemCount; i++) {
                if (items[i].szName && wcsstr(items[i].szName, L"engtype_3D")) {
                    total += items[i].FmtValue.doubleValue;
                }
            }
            return ClampInt(static_cast<int>(total), 0, 100);
        }
    }
    return 0;
}


void UpdateSystemSnapshot() {
    SystemSnapshot next;
    {
        std::lock_guard lock(g_stateMutex);
        next = g_state.system;
        next.charging = g_state.system.charging;
    }

    next.gpuPercent = GetGpuUsage();

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        next.memoryPercent = static_cast<int>(memory.dwMemoryLoad);
    }

    ULARGE_INTEGER freeBytesAvailable = {};
    ULARGE_INTEGER totalBytes = {};
    ULARGE_INTEGER totalFreeBytes = {};
    if (GetDiskFreeSpaceExW(L"C:\\", &freeBytesAvailable, &totalBytes, &totalFreeBytes) &&
        totalBytes.QuadPart > 0) {
        next.diskFreePercent = ClampInt(
            static_cast<int>(totalFreeBytes.QuadPart * 100 / totalBytes.QuadPart), 0, 100);
    }

    HWND foreground = GetForegroundWindow();
    if (foreground && foreground != g_hwnd) {
        wchar_t title[96] = {};
        GetWindowTextW(foreground, title, ARRAYSIZE(title));
        if (!IsIgnorableForegroundWindow(foreground, title)) {
            next.foregroundTitle = title;
            if (next.foregroundTitle.size() > 42) {
                next.foregroundTitle.resize(42);
                next.foregroundTitle += L"...";
            }

        } else {
            next.foregroundTitle.clear();
        }
    }

    FILETIME idle = {};
    FILETIME kernel = {};
    FILETIME user = {};
    if (GetSystemTimes(&idle, &kernel, &user)) {
        const ULONGLONG idleNow = FileTimeToUInt64(idle);
        const ULONGLONG kernelNow = FileTimeToUInt64(kernel);
        const ULONGLONG userNow = FileTimeToUInt64(user);
        const ULONGLONG idlePrev = FileTimeToUInt64(g_prevIdleTime);
        const ULONGLONG kernelPrev = FileTimeToUInt64(g_prevKernelTime);
        const ULONGLONG userPrev = FileTimeToUInt64(g_prevUserTime);

        const ULONGLONG total = (kernelNow - kernelPrev) + (userNow - userPrev);
        const ULONGLONG idleDelta = idleNow - idlePrev;
        if (total > 0 && kernelPrev != 0) {
            next.cpuPercent = ClampInt(static_cast<int>((total - idleDelta) * 100 / total), 0, 100);
        }

        g_prevIdleTime = idle;
        g_prevKernelTime = kernel;
        g_prevUserTime = user;
    }

    static ComPtr<IAudioEndpointVolume> s_volume;
    if (!s_volume) {
        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
        if (SUCCEEDED(hr)) {
            hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        }
        if (SUCCEEDED(hr)) {
            hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(s_volume.GetAddressOf()));
        }
    }

    if (s_volume) {
        float level = 0.0f;
        BOOL muted = FALSE;
        if (SUCCEEDED(s_volume->GetMasterVolumeLevelScalar(&level)) && SUCCEEDED(s_volume->GetMute(&muted))) {
            next.volumePercent = ClampInt(static_cast<int>(level * 100.0f + 0.5f), 0, 100);
            next.volumeMuted = muted != FALSE;
        } else {
            s_volume.Reset(); // Retry next time
        }
    }

    std::lock_guard lock(g_stateMutex);
    const bool volumeChanged =
        g_volumeInitialized &&
        (std::abs(next.volumePercent - g_state.system.volumePercent) >= 2 ||
         next.volumeMuted != g_state.system.volumeMuted);
    g_state.system = next;
    g_state.muted = next.volumeMuted;
    if (volumeChanged) {
        g_state.volume.active = true;
        g_state.volume.percent = next.volumePercent;
        g_state.volume.muted = next.volumeMuted;
        g_state.volume.deviceName = L"System audio";
        g_state.volume.expiresAt = NowSeconds() + 1.8;
        TriggerNudge();
    }
    g_volumeInitialized = true;
}

// ---- Privacy indicator helpers ----
bool IsDeviceActiveViaRegistry(const wchar_t* capability) {
    bool isActive = false;
    std::wstring basePath = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\";
    basePath += capability;

    auto CheckSubkeys = [](HKEY hKeyParent) -> bool {
        DWORD index = 0;
        wchar_t subKeyName[256];
        DWORD nameLen = ARRAYSIZE(subKeyName);
        while (RegEnumKeyExW(hKeyParent, index, subKeyName, &nameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
            HKEY hSub;
            if (RegOpenKeyExW(hKeyParent, subKeyName, 0, KEY_READ, &hSub) == ERROR_SUCCESS) {
                if (_wcsicmp(subKeyName, L"NonPackaged") == 0) {
                    DWORD npIndex = 0;
                    wchar_t npSubKeyName[256];
                    DWORD npNameLen = ARRAYSIZE(npSubKeyName);
                    while (RegEnumKeyExW(hSub, npIndex, npSubKeyName, &npNameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
                        HKEY hNpSub;
                        if (RegOpenKeyExW(hSub, npSubKeyName, 0, KEY_READ, &hNpSub) == ERROR_SUCCESS) {
                            uint64_t stopTime = 1;
                            DWORD dataSize = sizeof(stopTime);
                            if (RegQueryValueExW(hNpSub, L"LastUsedTimeStop", nullptr, nullptr, reinterpret_cast<LPBYTE>(&stopTime), &dataSize) == ERROR_SUCCESS) {
                                if (stopTime == 0) {
                                    RegCloseKey(hNpSub);
                                    RegCloseKey(hSub);
                                    return true;
                                }
                            }
                            RegCloseKey(hNpSub);
                        }
                        npIndex++;
                        npNameLen = ARRAYSIZE(npSubKeyName);
                    }
                } else {
                    uint64_t stopTime = 1;
                    DWORD dataSize = sizeof(stopTime);
                    if (RegQueryValueExW(hSub, L"LastUsedTimeStop", nullptr, nullptr, reinterpret_cast<LPBYTE>(&stopTime), &dataSize) == ERROR_SUCCESS) {
                        if (stopTime == 0) {
                            RegCloseKey(hSub);
                            return true;
                        }
                    }
                }
                RegCloseKey(hSub);
            }
            index++;
            nameLen = ARRAYSIZE(subKeyName);
        }
        return false;
    };

    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, basePath.c_str(), 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        isActive = CheckSubkeys(hKey);
        RegCloseKey(hKey);
    }
    
    if (!isActive) {
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, basePath.c_str(), 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            isActive = CheckSubkeys(hKey);
            RegCloseKey(hKey);
        }
    }
    
    return isActive;
}

bool IsMicrophoneActive() {
    return IsDeviceActiveViaRegistry(L"microphone");
}

bool IsCameraActive() {
    return IsDeviceActiveViaRegistry(L"webcam");
}

void UpdateProgressSnapshot() {
    const int progress = Wh_GetIntValue(L"ProgressPercent", -1);
    std::lock_guard lock(g_stateMutex);
    g_state.progress.active = progress >= 0 && progress <= 100;
    g_state.progress.percent = ClampInt(progress, 0, 100);
}

void UpdatePrivacyIndicators() {
    const bool mic = IsMicrophoneActive();
    const bool cam = IsCameraActive();
    std::lock_guard lock(g_stateMutex);
    g_state.system.micActive = mic;
    g_state.system.cameraActive = cam;
}

std::wstring ReadClipboardText(HWND hwnd) {
    std::wstring text;
    if (!OpenClipboard(hwnd)) {
        return text;
    }

    HANDLE data = GetClipboardData(CF_UNICODETEXT);
    if (data) {
        auto* locked = static_cast<const wchar_t*>(GlobalLock(data));
        if (locked) {
            text = locked;
            GlobalUnlock(data);
        }
    }

    CloseClipboard();
    return text;
}

bool ClipboardHasBitmap(HWND hwnd) {
    bool result = false;
    if (OpenClipboard(hwnd)) {
        result = IsClipboardFormatAvailable(CF_BITMAP) ||
                 IsClipboardFormatAvailable(CF_DIB) ||
                 IsClipboardFormatAvailable(CF_DIBV5);
        CloseClipboard();
    }
    return result;
}

bool IsLikelyToastWindow(HWND hwnd, const wchar_t* className, const wchar_t* title) {
    if (hwnd == g_hwnd || !hwnd) {
        return false;
    }

    if (GetWindow(hwnd, GW_OWNER)) {
        return false;
    }

    const std::wstring cls = ToLowerCopy(className ? className : L"");
    const std::wstring text = ToLowerCopy(title ? title : L"");

    // Classic Windows 10 toasts have clear class names
    if (cls.find(L"notification") != std::wstring::npos ||
        cls.find(L"toast") != std::wstring::npos ||
        cls.find(L"windows.ui.notifications") != std::wstring::npos) {
        return true;
    }

    // Windows 11 toasts use generic XAML or CoreWindow classes, usually hosted by
    // explorer.exe, sihost.exe, or ShellExperienceHost.exe.
    // Importantly, their title is often empty at the exact moment of creation!
    if (cls.find(L"xaml_windowedpopupclass") != std::wstring::npos ||
        cls.find(L"windows.ui.core.corewindow") != std::wstring::npos) {
        
        std::wstring image;
        if (ProcessImageNameForWindow(hwnd, &image)) {
            const std::wstring base = ToLowerCopy(BaseNameFromPath(image));
            if (base == L"explorer.exe" || base == L"sihost.exe" || base == L"shellexperiencehost.exe") {
                // Ensure it's not the start menu, search, or action center main panel
                if (text != L"start" && text != L"action center" && text != L"search" && text != L"task view") {
                    return true;
                }
            }
        }
    }

    return false;
}

void CaptureShellNotification(HWND hwnd) {
    // Grace period: ignore notifications that fire in the first 3 seconds after
    // the mod starts. sihost.exe gets injected while system windows are still
    // settling, which causes false positives (e.g. Snipping Tool windows).
    if (NowSeconds() < 3.0) {
        return;
    }

    wchar_t className[128] = {};
    wchar_t title[192] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));

    if (!IsLikelyToastWindow(hwnd, className, title)) {
        return;
    }

    NotificationSnapshot notification;
    notification.active = true;
    notification.app = L"Notification";
    notification.title = title;
    notification.expiresAt = NowSeconds() + 4.0;
    // Fetch a 64px icon to ensure crisp rendering inside the pill
    notification.icon = GetWindowIconPixels(hwnd, 64);

    if (notification.title.size() > 96) {
        notification.body = notification.title.substr(64);
        notification.title.resize(64);
        notification.title += L"...";
    }

    {
        std::lock_guard lock(g_stateMutex);
        g_state.notification = std::move(notification);
    }
    TriggerNudge();

    // Spawn a background thread to extract the full rich text body of the toast using UI Automation.
    // Modern Windows Toasts often only provide the App Name via GetWindowTextW, leaving the body hidden in the XAML tree.
    std::thread([hwnd]() {
        Sleep(400); // Give the heavy UWP XAML tree enough time to fully construct the text nodes
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (SUCCEEDED(hr)) {
            IUIAutomation* uia = nullptr;
            hr = CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation), (void**)&uia);
            if (SUCCEEDED(hr) && uia) {
                IUIAutomation2* uia2 = nullptr;
                if (SUCCEEDED(uia->QueryInterface(__uuidof(IUIAutomation2), (void**)&uia2)) && uia2) {
                    uia2->put_TransactionTimeout(500);
                    uia2->put_ConnectionTimeout(500);
                    uia2->Release();
                }
                IUIAutomationElement* windowEl = nullptr;
                if (SUCCEEDED(uia->ElementFromHandle(hwnd, &windowEl)) && windowEl) {
                    IUIAutomationCondition* cond = nullptr;
                    uia->CreateTrueCondition(&cond);
                    IUIAutomationElementArray* elements = nullptr;
                    if (SUCCEEDED(windowEl->FindAll(TreeScope_Descendants, cond, &elements)) && elements) {
                        int count = 0;
                        elements->get_Length(&count);
                        std::wstring appName;
                        std::wstring fullText;
                        for (int i = 0; i < count; ++i) {
                            IUIAutomationElement* el = nullptr;
                            if (SUCCEEDED(elements->GetElement(i, &el)) && el) {
                                BSTR name = nullptr;
                                el->get_CurrentName(&name);
                                if (name && wcslen(name) > 0) {
                                    std::wstring chunk = name;
                                    // Skip generic screen-reader labels often found in toasts
                                    if (chunk != L"Notification" && chunk != L"New notification") {
                                        if (appName.empty()) {
                                            appName = chunk;
                                        } else {
                                            if (!fullText.empty()) fullText += L"  -  ";
                                            fullText += chunk;
                                        }
                                    }
                                }
                                if (name) SysFreeString(name);
                                el->Release();
                            }
                        }
                        elements->Release();
                        
                        if (fullText.empty() && !appName.empty()) {
                            fullText = appName;
                            appName = L"Notification";
                        }
                        
                        if (!fullText.empty()) {
                            std::lock_guard lock(g_stateMutex);
                            if (g_state.notification.active) {
                                if (!appName.empty()) {
                                    g_state.notification.app = appName;
                                    if (appName != L"Notification") {
                                        BitmapPixels resolvedIcon = FindAppIconByName(appName, 64);
                                        if (!resolvedIcon.bgra.empty()) {
                                            g_state.notification.icon = std::move(resolvedIcon);
                                        }
                                    }
                                }
                                g_state.notification.title = fullText;
                            }
                        }
                    }
                    if (cond) cond->Release();
                    windowEl->Release();
                }
                uia->Release();
            }
            CoUninitialize();
        }
    }).detach();
}

void CaptureClipboard(HWND hwnd) {
    ClipboardSnapshot clip;
    clip.expiresAt = NowSeconds() + 2.5;
    HWND owner = GetClipboardOwner();
    if (!owner) {
        owner = GetForegroundWindow();
    }
    wchar_t ownerTitle[80] = {};
    if (owner) {
        GetWindowTextW(owner, ownerTitle, ARRAYSIZE(ownerTitle));
    }
    if (owner && !IsIgnorableForegroundWindow(owner, ownerTitle)) {
        DWORD pid = 0;
        GetWindowThreadProcessId(owner, &pid);
        // Fetch at 64px for crisp rendering Ã¢â‚¬â€ 18px/32px is often too small for icon APIs and returns empty.
        clip.appIcon = GetWindowIconPixels(owner, 64);

        clip.appName = ownerTitle;
        if (clip.appName.empty()) {
            std::wstring path;
            if (ProcessImageNameForPid(pid, &path)) {
                clip.appName = StripExtension(BaseNameFromPath(path));
            }
        }
        if (clip.appName.size() > 24) {
            clip.appName.resize(24);
            clip.appName += L"...";
        }
    }

    std::wstring text = ReadClipboardText(hwnd);
    if (!text.empty()) {
        constexpr size_t maxChars = 96;
        std::replace(text.begin(), text.end(), L'\r', L' ');
        std::replace(text.begin(), text.end(), L'\n', L' ');
        if (text.size() > maxChars) {
            text.resize(maxChars);
            text += L"...";
        }
        clip.text = text;
        clip.image = false;
        clip.active = true;
    } else if (ClipboardHasBitmap(hwnd)) {
        clip.text = L"Image copied";
        clip.image = true;
        clip.active = true;
    }

    if (clip.active) {
        {
            std::lock_guard lock(g_stateMutex);
            g_state.clipboard = std::move(clip);
        }
        TriggerNudge();
    }
}

void SetClickThrough(HWND hwnd, bool clickThrough) {
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const bool has = (exStyle & WS_EX_TRANSPARENT) != 0;
    if (clickThrough == has) {
        return;
    }

    if (clickThrough) {
        exStyle |= WS_EX_TRANSPARENT;
    } else {
        exStyle &= ~WS_EX_TRANSPARENT;
    }

    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
}

void SendVirtualKey(WORD vk) {
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

void OpenRelevantApp();
void ToggleEndpointMute();

ComPtr<IAudioEndpointVolume> GetDefaultEndpointVolume() {
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioEndpointVolume> volume;

    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
    if (SUCCEEDED(hr)) {
        hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    }
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(volume.GetAddressOf()));
    }
    return volume;
}

void ToggleEndpointMute() {
    ComPtr<IAudioEndpointVolume> volume = GetDefaultEndpointVolume();
    if (volume) {
        BOOL muted = FALSE;
        volume->GetMute(&muted);
        volume->SetMute(!muted, nullptr);
        std::lock_guard lock(g_stateMutex);
        g_state.muted = !muted;
    }
}

void AdjustEndpointVolume(float deltaScalar) {
    ComPtr<IAudioEndpointVolume> volume = GetDefaultEndpointVolume();
    if (!volume) {
        return;
    }

    float level = 0.0f;
    if (FAILED(volume->GetMasterVolumeLevelScalar(&level))) {
        return;
    }

    const float newLevel = std::clamp(level + deltaScalar, 0.0f, 1.0f);
    if (FAILED(volume->SetMasterVolumeLevelScalar(newLevel, nullptr))) {
        return;
    }

    BOOL muted = FALSE;
    volume->GetMute(&muted);
    if (deltaScalar > 0.0f && muted) {
        volume->SetMute(FALSE, nullptr);
        muted = FALSE;
    }

    const int newPercent = ClampInt(static_cast<int>(newLevel * 100.0f + 0.5f), 0, 100);
    const bool newMuted = (muted != FALSE);
    {
        std::lock_guard lock(g_stateMutex);
        g_state.system.volumePercent = newPercent;
        g_state.system.volumeMuted = newMuted;
        g_state.muted = newMuted;
        g_state.volume.active = true;
        g_state.volume.percent = newPercent;
        g_state.volume.muted = newMuted;
        g_state.volume.deviceName = L"System audio";
        g_state.volume.expiresAt = NowSeconds() + 1.8;
    }
    g_layoutDirty = true;
}

std::atomic<int> g_pendingBrightnessDelta{0};
std::atomic<bool> g_brightnessWorkerActive{false};

void AdjustScreenBrightness(int deltaPercent) {
    if (deltaPercent == 0) {
        return;
    }
    g_pendingBrightnessDelta.fetch_add(deltaPercent);
    if (g_brightnessWorkerActive.exchange(true)) {
        return;
    }

    std::thread([]() {
        HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

        static const CLSID clsidWbemLocator = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
        static const IID iidIWbemLocator = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};

        ComPtr<IWbemLocator> locator;
        ComPtr<IWbemServices> services;
        HRESULT hr = CoCreateInstance(clsidWbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                                      iidIWbemLocator, reinterpret_cast<void**>(locator.GetAddressOf()));
        if (SUCCEEDED(hr) && locator) {
            BSTR ns = SysAllocString(L"ROOT\\WMI");
            hr = locator->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &services);
            SysFreeString(ns);
        }
        if (SUCCEEDED(hr) && services) {
            CoSetProxyBlanket(services.Get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                              RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);

            int targetBrightness = -1;

            BSTR lang = SysAllocString(L"WQL");
            BSTR query = SysAllocString(L"SELECT CurrentBrightness FROM WmiMonitorBrightness");
            ComPtr<IEnumWbemClassObject> enumerator;
            hr = services->ExecQuery(lang, query, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &enumerator);
            SysFreeString(query);

            if (SUCCEEDED(hr) && enumerator) {
                ComPtr<IWbemClassObject> obj;
                ULONG returned = 0;
                if (enumerator->Next(WBEM_INFINITE, 1, &obj, &returned) == S_OK && returned > 0 && obj) {
                    VARIANT vtBright;
                    VariantInit(&vtBright);
                    if (SUCCEEDED(obj->Get(L"CurrentBrightness", 0, &vtBright, nullptr, nullptr))) {
                        if (vtBright.vt == VT_UI1) targetBrightness = vtBright.bVal;
                        else if (vtBright.vt == VT_I4) targetBrightness = vtBright.lVal;
                        else if (vtBright.vt == VT_UI4) targetBrightness = static_cast<int>(vtBright.ulVal);
                    }
                    VariantClear(&vtBright);
                }
            }

            std::wstring objPathStr;
            BSTR queryMethods = SysAllocString(L"SELECT __RELPATH FROM WmiMonitorBrightnessMethods");
            ComPtr<IEnumWbemClassObject> methodEnum;
            if (SUCCEEDED(services->ExecQuery(lang, queryMethods, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &methodEnum)) && methodEnum) {
                ComPtr<IWbemClassObject> mObj;
                ULONG mRet = 0;
                if (methodEnum->Next(WBEM_INFINITE, 1, &mObj, &mRet) == S_OK && mRet > 0 && mObj) {
                    VARIANT vtPath;
                    VariantInit(&vtPath);
                    if (SUCCEEDED(mObj->Get(L"__RELPATH", 0, &vtPath, nullptr, nullptr)) && vtPath.vt == VT_BSTR && vtPath.bstrVal) {
                        objPathStr = vtPath.bstrVal;
                    }
                    VariantClear(&vtPath);
                }
            }
            SysFreeString(queryMethods);
            SysFreeString(lang);

            if (targetBrightness >= 0 && !objPathStr.empty()) {
                BSTR clsName = SysAllocString(L"WmiMonitorBrightnessMethods");
                ComPtr<IWbemClassObject> cls;
                ComPtr<IWbemClassObject> inParamsDef;
                if (SUCCEEDED(services->GetObject(clsName, 0, nullptr, &cls, nullptr)) && cls) {
                    cls->GetMethod(L"WmiSetBrightness", 0, &inParamsDef, nullptr);
                }
                SysFreeString(clsName);

                while (inParamsDef) {
                    int delta = g_pendingBrightnessDelta.exchange(0);
                    if (delta == 0) {
                        break;
                    }
                    targetBrightness = ClampInt(targetBrightness + delta, 0, 100);

                    ComPtr<IWbemClassObject> inParams;
                    if (SUCCEEDED(inParamsDef->SpawnInstance(0, &inParams)) && inParams) {
                        VARIANT vtTimeout;
                        VariantInit(&vtTimeout);
                        vtTimeout.vt = VT_I4;
                        vtTimeout.lVal = 1;
                        inParams->Put(L"Timeout", 0, &vtTimeout, 0);
                        VariantClear(&vtTimeout);

                        VARIANT vtLevel;
                        VariantInit(&vtLevel);
                        vtLevel.vt = VT_UI1;
                        vtLevel.bVal = static_cast<BYTE>(targetBrightness);
                        inParams->Put(L"Brightness", 0, &vtLevel, 0);
                        VariantClear(&vtLevel);

                        BSTR objPath = SysAllocString(objPathStr.c_str());
                        BSTR methodName = SysAllocString(L"WmiSetBrightness");
                        services->ExecMethod(objPath, methodName, 0, nullptr, inParams.Get(), nullptr, nullptr);
                        SysFreeString(methodName);
                        SysFreeString(objPath);
                    }
                }
            } else {
                g_pendingBrightnessDelta.exchange(0);
            }
        } else {
            g_pendingBrightnessDelta.exchange(0);
        }

        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        g_brightnessWorkerActive = false;
    }).detach();
}

void TriggerMediaSessionCommand(int cmd) {
    std::thread([cmd]() {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        try {
            using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
            auto manager = Manager::RequestAsync().get();
            if (manager) {
                auto sessions = manager.GetSessions();
                std::wstring currentAumid;
                {
                    std::lock_guard lock(g_stateMutex);
                    currentAumid = g_state.media.sourceAppUserModelId;
                }
                winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession session = nullptr;
                for (auto const& s : sessions) {
                    if (s.SourceAppUserModelId().c_str() == currentAumid) {
                        session = s;
                        break;
                    }
                }
                if (!session) session = manager.GetCurrentSession();

                if (session) {
                    if (cmd == 0) session.TrySkipPreviousAsync().get();
                    else if (cmd == 1) session.TryTogglePlayPauseAsync().get();
                    else if (cmd == 2) session.TrySkipNextAsync().get();
                }
            }
        } catch (...) {}
        if (g_mediaWakeEvent) {
            SetEvent(g_mediaWakeEvent);
        }
    }).detach();
}

struct WindowSearch {
    std::wstring targetTitle;
    HWND foundHwnd = nullptr;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    wchar_t title[512];
    if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) > 0) {
        auto* search = reinterpret_cast<WindowSearch*>(lParam);
        std::wstring wTitle(title);
        // Case-insensitive check if window title contains currently playing media title
        auto it = std::search(
            wTitle.begin(), wTitle.end(),
            search->targetTitle.begin(), search->targetTitle.end(),
            [](wchar_t ch1, wchar_t ch2) { return towlower(ch1) == towlower(ch2); }
        );

        if (it != wTitle.end()) {
            search->foundHwnd = hwnd;
            return FALSE; // found, stop enumerating
        }
    }
    return TRUE;
}

void OpenRelevantApp() {
    std::wstring title;
    std::wstring app;
    {
        std::lock_guard lock(g_stateMutex);
        title = g_state.media.title;
        app = g_state.media.sourceAppUserModelId;
    }

    // Try to find and focus window containing track title (ideal for browser playing YouTube/Spotify)
    if (!title.empty()) {
        WindowSearch search;
        search.targetTitle = title;
        EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&search));

        if (search.foundHwnd) {
            if (IsIconic(search.foundHwnd)) {
                ShowWindow(search.foundHwnd, SW_RESTORE);
            }
            SetForegroundWindow(search.foundHwnd);
            return;
        }
    }

    // Fallback: Launch or focus via AppUserModelId or Path
    if (!app.empty()) {
        std::wstring executePath = app;
        
        // Remove surrounding quotes if any
        if (executePath.size() >= 2 && executePath.front() == L'"' && executePath.back() == L'"') {
            executePath = executePath.substr(1, executePath.size() - 2);
        }

        bool isFilePath = (executePath.find(L":\\") != std::wstring::npos || 
                           (executePath.size() >= 4 && executePath.substr(executePath.size() - 4) == L".exe"));

        if (isFilePath) {
            if (GetFileAttributesW(executePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
                // Path doesn't exist. Try 64-bit Program Files if it was in x86
                size_t x86Pos = executePath.find(L" (x86)");
                if (x86Pos != std::wstring::npos) {
                    std::wstring altPath = executePath;
                    altPath.erase(x86Pos, 6);
                    if (GetFileAttributesW(altPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                        executePath = altPath;
                    }
                }
                
                // If it STILL doesn't exist after trying alternatives, just gracefully abort!
                // Trying to guess 'brave.exe' triggers broken Windows Registry App Paths.
                if (GetFileAttributesW(executePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
                    return;
                }
            }
            
            SHELLEXECUTEINFOW sei = { sizeof(sei) };
            sei.fMask = SEE_MASK_FLAG_NO_UI;
            sei.lpFile = executePath.c_str();
            sei.nShow = SW_SHOWNORMAL;
            ShellExecuteExW(&sei);
        } else {
            // It's a UWP/Desktop AppUserModelId, launch via AppsFolder
            auto ContainsInsensitive = [](const std::wstring& haystack, const wchar_t* needle) {
                std::wstring n(needle);
                auto it = std::search(
                    haystack.begin(), haystack.end(),
                    n.begin(), n.end(),
                    [](wchar_t c1, wchar_t c2) { return towlower(c1) == towlower(c2); }
                );
                return it != haystack.end();
            };

            if (ContainsInsensitive(executePath, L"Brave")) {
                // Brave PWAs (e.g. Brave._crx_...) can have a stale AppsFolder shortcut pointing to
                // C:\Program Files (x86)\BraveSoftware\Brave-Browser\Application\chrome_proxy.exe.
                // First try focusing an existing Spotify/Brave window.
                WindowSearch braveSearch;
                braveSearch.targetTitle = L"Spotify";
                EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&braveSearch));
                if (!braveSearch.foundHwnd) {
                    braveSearch.targetTitle = L"Brave";
                    EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&braveSearch));
                }
                if (braveSearch.foundHwnd) {
                    if (IsIconic(braveSearch.foundHwnd)) {
                        ShowWindow(braveSearch.foundHwnd, SW_RESTORE);
                    }
                    SetForegroundWindow(braveSearch.foundHwnd);
                    return;
                }

                // Only use AppsFolder if chrome_proxy.exe actually exists at the expected path;
                // otherwise fall back to brave.exe directly to avoid Explorer's missing-path popup.
                const wchar_t* x86Proxy = L"C:\\Program Files (x86)\\BraveSoftware\\Brave-Browser\\Application\\chrome_proxy.exe";
                const wchar_t* x64Proxy = L"C:\\Program Files\\BraveSoftware\\Brave-Browser\\Application\\chrome_proxy.exe";
                if (GetFileAttributesW(x86Proxy) == INVALID_FILE_ATTRIBUTES &&
                    GetFileAttributesW(x64Proxy) == INVALID_FILE_ATTRIBUTES) {
                    const wchar_t* x64Brave = L"C:\\Program Files\\BraveSoftware\\Brave-Browser\\Application\\brave.exe";
                    const wchar_t* x86Brave = L"C:\\Program Files (x86)\\BraveSoftware\\Brave-Browser\\Application\\brave.exe";
                    const wchar_t* braveExe = (GetFileAttributesW(x64Brave) != INVALID_FILE_ATTRIBUTES) ? x64Brave
                                            : (GetFileAttributesW(x86Brave) != INVALID_FILE_ATTRIBUTES) ? x86Brave : nullptr;
                    if (braveExe) {
                        SHELLEXECUTEINFOW sei = { sizeof(sei) };
                        sei.fMask = SEE_MASK_FLAG_NO_UI;
                        sei.lpFile = braveExe;
                        sei.nShow = SW_SHOWNORMAL;
                        ShellExecuteExW(&sei);
                    }
                    return;
                }
            }

            std::wstring shellPath = L"shell:AppsFolder\\" + executePath;
            SHELLEXECUTEINFOW sei = { sizeof(sei) };
            sei.fMask = SEE_MASK_FLAG_NO_UI;
            sei.lpFile = shellPath.c_str();
            sei.nShow = SW_SHOWNORMAL;
            ShellExecuteExW(&sei);
        }
        return;
    }

    ShellExecuteW(nullptr, L"open", L"ms-settings:", nullptr, nullptr, SW_SHOWNORMAL);
}

void DismissTransientState() {
    std::lock_guard lock(g_stateMutex);
    g_state.clipboard.active = false;
    g_state.notification.active = false;
    g_state.volume.active = false;
    g_state.progress.active = false;
    Wh_SetIntValue(L"ProgressPercent", -1);
}

double StopwatchElapsed() {
    return g_stopwatchAccumulated + (g_stopwatchRunning ? NowSeconds() - g_stopwatchStarted : 0.0);
}

// TG Timer owns the Tejash stopwatch. Pipe I/O stays off the render thread.
HANDLE g_tgTimerThread = nullptr;
std::mutex g_tgTimerMutex;
struct TgTimerSnapshot {
    bool available = false;
    bool running = false;
    unsigned long long elapsed = 0;
    unsigned long long updatedAt = 0;
    unsigned long long generation = 0;
};
TgTimerSnapshot g_tgTimerSnapshot;
struct TgTimerCommand { std::string request; ULONGLONG expires; };
std::vector<TgTimerCommand> g_tgTimerCommands;

double TgTimerWallMilliseconds() {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER ticks; ticks.LowPart = ft.dwLowDateTime; ticks.HighPart = ft.dwHighDateTime;
    return static_cast<double>((ticks.QuadPart - 116444736000000000ULL) / 10000ULL);
}

bool TgTimerPipeIo(HANDLE pipe, void* buffer, DWORD size, DWORD* transferred, bool write) {
    OVERLAPPED ov = {}; ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ov.hEvent) return false;
    BOOL ok = write ? WriteFile(pipe, buffer, size, transferred, &ov)
                    : ReadFile(pipe, buffer, size, transferred, &ov);
    if (!ok && GetLastError() == ERROR_IO_PENDING) {
        HANDLE events[] = {g_stopEvent, ov.hEvent};
        if (WaitForMultipleObjects(2, events, FALSE, 1000) == WAIT_OBJECT_0 + 1) {
            ok = GetOverlappedResult(pipe, &ov, transferred, FALSE);
        } else {
            CancelIoEx(pipe, &ov);
            GetOverlappedResult(pipe, &ov, transferred, TRUE);
            ok = FALSE;
        }
    }
    CloseHandle(ov.hEvent);
    return ok != FALSE;
}

bool TgTimerRequest(const std::wstring& name, const std::string& command, TgTimerSnapshot* out) {
    HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                             OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) return false;
    std::string request = command + "\n";
    DWORD count = 0;
    bool ok = TgTimerPipeIo(pipe, request.data(), static_cast<DWORD>(request.size()), &count, true)
              && count == request.size();
    char response[160] = {}; DWORD used = 0;
    while (ok && used < sizeof(response) - 1) {
        count = 0;
        ok = TgTimerPipeIo(pipe, response + used, sizeof(response) - 1 - used, &count, false)
             && count > 0;
        used += count;
        if (memchr(response, '\n', used)) break;
    }
    CloseHandle(pipe);
    int running = 0;
    if (!ok || !memchr(response, '\n', used) ||
        sscanf(response, "TG1 %d %llu %llu %llu", &running, &out->elapsed, &out->updatedAt, &out->generation) != 4 ||
        (running != 0 && running != 1) || out->elapsed > 9007199254740991ULL ||
        out->updatedAt > 9007199254740991ULL) return false;
    out->running = running != 0; out->available = true;
    return true;
}

DWORD WINAPI TgTimerThreadProc(void*) {
    wchar_t username[256] = {};
    if (!GetEnvironmentVariableW(L"USERNAME", username, ARRAYSIZE(username))) return 0;
    std::wstring pipe = L"\\\\.\\pipe\\TGTimer.DynamicIsland."; pipe += username;
    ULONGLONG lastLaunch = 0;
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        std::string command = "status";
        {
            std::lock_guard lock(g_tgTimerMutex);
            while (!g_tgTimerCommands.empty() && GetTickCount64() >= g_tgTimerCommands.front().expires)
                g_tgTimerCommands.erase(g_tgTimerCommands.begin());
            if (!g_tgTimerCommands.empty()) command = g_tgTimerCommands.front().request;
        }
        TgTimerSnapshot snapshot;
        bool ok = TgTimerRequest(pipe, command, &snapshot);
        {
            std::lock_guard lock(g_tgTimerMutex);
            if (ok) {
                g_tgTimerSnapshot = snapshot;
                if (command != "status" && !g_tgTimerCommands.empty() && g_tgTimerCommands.front().request == command)
                    g_tgTimerCommands.erase(g_tgTimerCommands.begin());
            } else g_tgTimerSnapshot.available = false;
        }
        // A click can reopen the app after it was explicitly quit.
        if (!ok && command != "status" && (!lastLaunch || GetTickCount64() - lastLaunch > 5000)) {
            wchar_t appData[32768] = {};
            if (GetEnvironmentVariableW(L"APPDATA", appData, ARRAYSIZE(appData))) {
                std::wstring shortcut = appData;
                shortcut += L"\\Microsoft\\Windows\\Start Menu\\Programs\\TG Timer.lnk";
                ShellExecuteW(nullptr, L"open", shortcut.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            lastLaunch = GetTickCount64();
        }
        WaitForSingleObject(g_stopEvent, ok ? 150 : 400);
    }
    return 0;
}

void QueueTgTimerCommand(const char* action) {
    static unsigned long long sequence = 0;
    char id[96];
    snprintf(id, sizeof(id), "%lu_%llu_%llu", GetCurrentProcessId(), GetTickCount64(), ++sequence);
    std::lock_guard lock(g_tgTimerMutex);
    if (g_tgTimerCommands.size() < 32)
        g_tgTimerCommands.push_back({std::string(action) + " " + id, GetTickCount64() + 10000});
}

void RefreshTgTimerSnapshot() {
    TgTimerSnapshot snapshot;
    { std::lock_guard lock(g_tgTimerMutex); snapshot = g_tgTimerSnapshot; }
    if (!snapshot.available) return;
    const double seconds = (snapshot.elapsed + (snapshot.running ?
        std::max(0.0, TgTimerWallMilliseconds() - snapshot.updatedAt) : 0.0)) / 1000.0;
    if (g_stopwatchRunning != snapshot.running ||
        fabs(StopwatchElapsed() - seconds) > 0.02) g_layoutDirty = true;
    g_stopwatchRunning = snapshot.running;
    g_stopwatchAccumulated = seconds;
    g_stopwatchStarted = NowSeconds();
}

void ToggleStopwatch() {
    QueueTgTimerCommand("toggle");
}

void ResetStopwatch() {
    QueueTgTimerCommand("reset");
}

bool StopwatchHit(float x, float y) {
    const auto& r = g_stopwatchRect;
    return r.right > r.left && x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool EyeHit(float x, float y) {
    const auto& r = g_eyeRect;
    return r.right > r.left && x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

bool WaveformHit(float x, float y) {
    const auto& r = g_waveformRect;
    return r.right > r.left && x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

int MediaButtonHit(float x, float y) {
    for (int i = 0; i < 3; ++i) {
        const auto& r = g_mediaButtonRects[i];
        if (r.right > r.left && x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
            return i;
        }
    }
    return -1;
}

struct DarkMenuItem {
    UINT id = 0;
    std::wstring text;
    bool checked = false;
    bool separator = false;
};

void ShowContextMenu(HWND hwnd, POINT screenPoint) {
    const bool isPinned = Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0;
    const bool isGameOverlay = Wh_GetIntValue(L"GameOverlayPinned", 0) != 0;
    const int activeW11 = Wh_GetIntValue(L"W11StyleOverride", -1) >= 0
                          ? Wh_GetIntValue(L"W11StyleOverride", 0)
                          : Wh_GetIntSetting(L"Appearance.W11Style");
    const int activeExpandOnHover = Wh_GetIntValue(L"ExpandOnHoverOverride", -1) >= 0
                          ? Wh_GetIntValue(L"ExpandOnHoverOverride", 0)
                          : Wh_GetIntSetting(L"Appearance.ExpandOnHover");
    const int activeOpacity = Wh_GetIntValue(L"IslandOpacityOverride", -1);
    const int activeTheme = Wh_GetIntValue(L"TGIslandTheme", -1);

    std::vector<DarkMenuItem> items = {
        {1,  L"Dismiss Active Alerts", false, false},
        {2,  L"Pin TGIsland Expanded", isPinned, false},
        {3,  isGameOverlay ? L"Hide Game Overlay" : L"Show Game Overlay", isGameOverlay, false},
        {10, activeW11 ? L"Use Classic TGIsland Pill" : L"Use Windows 11 Card Style", false, false},
        {11, activeExpandOnHover ? L"Switch to Click-to-Expand" : L"Switch to Hover-to-Expand", false, false},
        {0,  L"", false, true},
        {4,  L"Opacity 100%", activeOpacity == 100, false},
        {5,  L"Opacity 85%",  activeOpacity == 85,  false},
        {6,  L"Opacity 70%",  activeOpacity == 70,  false},
        {7,  L"Opacity 55%",  activeOpacity == 55,  false},
        {8,  L"Reset Opacity", activeOpacity < 0,   false},
        {0,  L"", false, true},
        {20, L"Theme: Black (Default)", activeTheme <= 0, false},
        {21, L"Theme: Graphite",        activeTheme == 1, false},
        {22, L"Theme: Abyssal Indigo",  activeTheme == 2, false},
        {23, L"Theme: Crimson Velvet",  activeTheme == 3, false},
        {24, L"Theme: Forest Obsidian", activeTheme == 4, false},
        {0,  L"", false, true},
        {9,  L"Open Windhawk Settings", false, false},
    };

    HMENU menu = CreatePopupMenu();
    HBRUSH bgBrush = CreateSolidBrush(RGB(10, 10, 12));
    if (bgBrush) {
        MENUINFO mi = {};
        mi.cbSize = sizeof(mi);
        mi.fMask = MIM_BACKGROUND | MIM_STYLE;
        mi.dwStyle = MNS_NOCHECK;
        mi.hbrBack = bgBrush;
        SetMenuInfo(menu, &mi);
    }

    for (auto& item : items) {
        UINT flags = MF_OWNERDRAW;
        if (item.separator) flags |= MF_SEPARATOR;
        AppendMenuW(menu, flags, item.id, reinterpret_cast<LPCWSTR>(&item));
    }

    SetForegroundWindow(hwnd);
    const UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    screenPoint.x, screenPoint.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
    if (bgBrush) {
        DeleteObject(bgBrush);
    }

    switch (cmd) {
        case 1:
            DismissTransientState();
            break;
        case 2:
            Wh_SetIntValue(L"TGIslandPinnedExpanded", isPinned ? 0 : 1);
            g_layoutDirty = true;
            break;
        case 3:
            Wh_SetIntValue(L"GameOverlayPinned", isGameOverlay ? 0 : 1);
            g_layoutDirty = true;
            break;
        case 4:
            Wh_SetIntValue(L"IslandOpacityOverride", 100);
            LoadSettings();
            break;
        case 5:
            Wh_SetIntValue(L"IslandOpacityOverride", 85);
            LoadSettings();
            break;
        case 6:
            Wh_SetIntValue(L"IslandOpacityOverride", 70);
            LoadSettings();
            break;
        case 7:
            Wh_SetIntValue(L"IslandOpacityOverride", 55);
            LoadSettings();
            break;
        case 8:
            Wh_SetIntValue(L"IslandOpacityOverride", -1);
            LoadSettings();
            break;
        case 9: {
            wchar_t currentProcessPath[MAX_PATH] = {};
            GetModuleFileNameW(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath));

            HINSTANCE result = ShellExecuteW(nullptr, L"open",
                                             currentProcessPath,
                                             nullptr,
                                             nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(result) <= 32) {
                Wh_Log(L"Failed to open Windhawk settings.");
            }
            break;
        }
        case 10:
            Wh_SetIntValue(L"W11StyleOverride", activeW11 ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            break;
        case 11:
            Wh_SetIntValue(L"ExpandOnHoverOverride", activeExpandOnHover ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            Wh_SetIntValue(L"TGIslandTheme", static_cast<int>(cmd - 20));
            LoadSettings();
            break;
    }
}

class Renderer {
   public:
    bool Initialize(HWND hwnd) {
        hwnd_ = hwnd;

        HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                       __uuidof(ID2D1Factory),
                                       reinterpret_cast<void**>(d2dFactory_.GetAddressOf()));
        if (FAILED(hr)) {
            return false;
        }

        hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                 reinterpret_cast<IUnknown**>(dwriteFactory_.GetAddressOf()));
        if (FAILED(hr)) {
            return false;
        }

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);

        hr = d2dFactory_->CreateDCRenderTarget(&props, &target_);
        if (FAILED(hr)) {
            return false;
        }

        // Apple SF Pro-like: use Segoe UI Variable Display for clean modern look.
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         13.5f, L"", &textFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Small", nullptr,
                                         DWRITE_FONT_WEIGHT_NORMAL,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         11.0f, L"", &smallTextFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         18.0f, L"", &clockFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         13.0f, L"", &timeFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe Fluent Icons", nullptr,
                                         DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         16.0f, L"", &iconFormat_);

        if (textFormat_) {
            textFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (smallTextFormat_) {
            smallTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (clockFormat_) {
            clockFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            clockFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            clockFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (timeFormat_) {
            timeFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            timeFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            timeFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (iconFormat_) {
            iconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }

        return CreateBackingBitmap(520, 140);
    }

    bool Render(const SharedState& state, const Settings& settings, const Activity& primary,
                const std::optional<Activity>& secondary, float width, float height,
                float nudge, bool hover, bool pinned, double now) {
        EnsureTextFormats(settings.sizeScale);
        const int pixelWidth = std::max(1, static_cast<int>(std::ceil(width + kRenderPadX * 2.0f)));
        const int pixelHeight = std::max(1, static_cast<int>(std::ceil(height + kRenderPadY * 2.0f)));

        if (pixelWidth != bitmapWidth_ || pixelHeight != bitmapHeight_) {
            if (!CreateBackingBitmap(pixelWidth, pixelHeight)) {
                return false;
            }
            PositionOverlayWindow(hwnd_, pixelWidth, pixelHeight);
        } else if (g_layoutDirty.exchange(false)) {
            PositionOverlayWindow(hwnd_, pixelWidth, pixelHeight);
        }

        RECT rc = {0, 0, bitmapWidth_, bitmapHeight_};
        HRESULT hr = target_->BindDC(memDc_, &rc);
        if (FAILED(hr)) {
            return false;
        }

        g_stopwatchRect = {};
        g_eyeRect = {};
        g_waveformRect = {};
        for (auto& r : g_mediaButtonRects) {
            r = {};
        }
        target_->BeginDraw();
        target_->Clear(D2D1::ColorF(0, 0.0f));

        EnsureBrushes(settings, state);
        settingsOpacity_ = settings.islandOpacity;

        const float hoverScale = hover || pinned ? 1.025f : 1.0f;
        const float scale = hoverScale;

        const float top = kRenderPadY + nudge;
        const float left = kRenderPadX;
        
        if (width >= 2.0f && height >= 2.0f) {
            if (secondary) {
                const float gap = 12.0f * settings.sizeScale;
                const float maxH = std::max(primary.height, secondary->height);
                const float pTop = top + (maxH - primary.height) * 0.5f;
                const float sTop = top + (maxH - secondary->height) * 0.5f;

                DrawPill(state, settings, primary,
                         D2D1::RectF(left, pTop, left + primary.width, pTop + primary.height),
                         scale, now);
                DrawPill(state, settings, *secondary,
                         D2D1::RectF(left + primary.width + gap, sTop,
                                      left + primary.width + gap + secondary->width,
                                      sTop + secondary->height),
                         scale, now);
            } else {
                DrawPill(state, settings, primary,
                         D2D1::RectF(left, top, left + width, top + height), scale, now);
            }
        }

        hr = target_->EndDraw();
        if (FAILED(hr)) {
            return false;
        }

        POINT src = {0, 0};
        SIZE size = {bitmapWidth_, bitmapHeight_};
        POINT dst = {};
        RECT winRect = {};
        GetWindowRect(hwnd_, &winRect);
        dst.x = winRect.left;
        dst.y = winRect.top;

        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.SourceConstantAlpha = static_cast<BYTE>(Clamp(settings.islandOpacity, 0.35f, 1.0f) * 255.0f);
        blend.AlphaFormat = AC_SRC_ALPHA;

        return UpdateLayeredWindow(hwnd_, nullptr, &dst, &size, memDc_, &src, 0, &blend,
                                   ULW_ALPHA) != FALSE;
    }

    void Shutdown() {
        artBitmap_.Reset();
        notificationIconBitmap_.Reset();
        mediaSourceIconBitmap_.Reset();
        clipboardIconBitmap_.Reset();
        accentBrush_.Reset();
        redBrush_.Reset();
        textBrush_.Reset();
        mutedBrush_.Reset();
        tintBrush_.Reset();
        shadowBrush_.Reset();
        target_.Reset();
        textFormat_.Reset();
        smallTextFormat_.Reset();
        boldTextFormat_.Reset();
        hugeTextFormat_.Reset();
        clockFormat_.Reset();
        timeFormat_.Reset();
        iconFormat_.Reset();
        dwriteFactory_.Reset();
        d2dFactory_.Reset();

        if (oldBitmap_) {
            SelectObject(memDc_, oldBitmap_);
            oldBitmap_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
        }
        if (memDc_) {
            DeleteDC(memDc_);
            memDc_ = nullptr;
        }
    }

   private:
    bool CreateBackingBitmap(int width, int height) {
        if (oldBitmap_) {
            SelectObject(memDc_, oldBitmap_);
            oldBitmap_ = nullptr;
        }
        if (dib_) {
            DeleteObject(dib_);
            dib_ = nullptr;
        }
        if (!memDc_) {
            HDC screen = GetDC(nullptr);
            memDc_ = CreateCompatibleDC(screen);
            ReleaseDC(nullptr, screen);
            if (!memDc_) {
                return false;
            }
        }

        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = width;
        bi.bmiHeader.biHeight = -height;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;
        dib_ = CreateDIBSection(memDc_, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib_) {
            return false;
        }

        oldBitmap_ = static_cast<HBITMAP>(SelectObject(memDc_, dib_));
        bitmapWidth_ = width;
        bitmapHeight_ = height;
        return true;
    }

    float lastFontScale_ = 0.0f;
    void EnsureTextFormats(float scale) {
        if (std::abs(scale - lastFontScale_) < 0.001f) {
            return;
        }

        textFormat_ = nullptr;
        smallTextFormat_ = nullptr;
        clockFormat_ = nullptr;
        timeFormat_ = nullptr;
        iconFormat_ = nullptr;

        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         13.5f, L"", &textFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Small", nullptr,
                                         DWRITE_FONT_WEIGHT_NORMAL,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         11.0f, L"", &smallTextFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         18.0f, L"", &clockFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         13.0f, L"", &timeFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         12.0f, L"", &boldTextFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr,
                                         DWRITE_FONT_WEIGHT_BOLD,
                                         DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         42.0f, L"", &hugeTextFormat_);
        dwriteFactory_->CreateTextFormat(L"Segoe Fluent Icons", nullptr,
                                         DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         16.0f, L"", &iconFormat_);

        if (textFormat_) {
            textFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (smallTextFormat_) {
            smallTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (boldTextFormat_) {
            boldTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        if (hugeTextFormat_) {
            hugeTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            hugeTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        if (clockFormat_) {
            clockFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            clockFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            clockFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (timeFormat_) {
            timeFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            timeFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            timeFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (iconFormat_) {
            iconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }

        lastFontScale_ = scale;
    }

    void EnsureBrushes(const Settings& settings, const SharedState& state) {
        D2D1_COLOR_F accent = settings.customAccent;
        if (settings.accentMode == AccentMode::System) {
            accent = GetSystemAccentColor();
        } else if (settings.accentMode == AccentMode::Auto && !state.media.art.bgra.empty()) {
            accent = state.media.art.sampledAccent;
        }

        if (!accentBrush_) target_->CreateSolidColorBrush(accent, &accentBrush_);
        else accentBrush_->SetColor(accent);

        if (!redBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.27f, 0.27f, 1.0f), &redBrush_);

        // Use user-configured text colors.
        D2D1_COLOR_F primary = settings.textPrimaryColor;
        primary.a = 0.96f;
        if (!textBrush_) target_->CreateSolidColorBrush(primary, &textBrush_);
        else textBrush_->SetColor(primary);

        D2D1_COLOR_F secondary = settings.textSecondaryColor;
        secondary.a = 0.72f;
        if (!mutedBrush_) target_->CreateSolidColorBrush(secondary, &mutedBrush_);
        else mutedBrush_->SetColor(secondary);

        // Cache TGIsland bg color with opacity applied.
        islandBgColor_ = settings.islandBgColor;
        islandBgColor_.a = 1.0f;
        
        D2D1_COLOR_F tintColor = D2D1::ColorF(0.010f, 0.010f, 0.012f, settings.tintOpacity);
        if (!tintBrush_) target_->CreateSolidColorBrush(tintColor, &tintBrush_);
        else tintBrush_->SetColor(tintColor);

        if (!shadowBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.70f), &shadowBrush_);
    }

    void DrawPill(const SharedState& state, const Settings& settings, const Activity& activity,
                  D2D1_RECT_F rect, float scale, double now) {
        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float w = (rect.right - rect.left) * scale;
        const float h = (rect.bottom - rect.top) * scale;
        rect = D2D1::RectF(cx - w * 0.5f, cy - h * 0.5f, cx + w * 0.5f, cy + h * 0.5f);

        float radius = settings.w11Style ? 8.0f * settings.sizeScale : (rect.bottom - rect.top) * 0.5f;
        if (!settings.w11Style) {
            radius = std::min(radius, 44.0f * settings.sizeScale);
        }
        DrawSoftShadow(rect, radius);

        D2D1_ROUNDED_RECT pill = D2D1::RoundedRect(rect, radius, radius);
        DrawPillSurface(rect, radius, activity.kind, settings.w11Style);

        if (activity.kind == IslandKind::Progress) {
            DrawProgressRing(rect, state.progress.percent);
        }

        if (activity.kind == IslandKind::BatteryLow) {
            const float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 2.1));
            redBrush_->SetOpacity(0.45f + 0.45f * pulse);
            target_->DrawRoundedRectangle(pill, redBrush_.Get(), 2.0f);
            redBrush_->SetOpacity(1.0f);
        } else {
            accentBrush_->SetOpacity(activity.kind == IslandKind::Idle ? 0.18f : 0.34f);
            target_->DrawRoundedRectangle(pill, accentBrush_.Get(), 1.0f);
            accentBrush_->SetOpacity(1.0f);
        }

        if (!settings.w11Style) {
            ComPtr<ID2D1SolidColorBrush> highlight;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.10f * settingsOpacity_), &highlight);
            target_->DrawRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(rect.left + 1, rect.top + 1, rect.right - 1,
                                              rect.bottom - 1),
                                  radius - 1, radius - 1),
                highlight.Get(), 1.0f);
        }

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        D2D1_POINT_2F pillCenter = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        target_->SetTransform(D2D1::Matrix3x2F::Scale(settings.sizeScale, settings.sizeScale, pillCenter) * oldTransform);

        float invScale = 1.0f / settings.sizeScale;
        float unW = (rect.right - rect.left) * invScale;
        float unH = (rect.bottom - rect.top) * invScale;
        D2D1_RECT_F unscaledRect = D2D1::RectF(pillCenter.x - unW * 0.5f, pillCenter.y - unH * 0.5f, pillCenter.x + unW * 0.5f, pillCenter.y + unH * 0.5f);

        D2D1_RECT_F contentRect = unscaledRect;
        contentRect.right = std::max(contentRect.left + 1.0f, contentRect.right - 30.0f);
        switch (activity.kind) {
            case IslandKind::Media:
                DrawMedia(state, contentRect, now);
                break;
            case IslandKind::Clipboard:
                DrawClipboard(state, contentRect);
                break;
            case IslandKind::Notification:
                DrawNotification(state, contentRect);
                break;
            case IslandKind::Volume:
                DrawVolume(state, contentRect);
                break;
            case IslandKind::CapsLock:
                DrawCapsLock(state, contentRect);
                break;
            case IslandKind::Device:
                DrawDevice(state, contentRect);
                break;
            case IslandKind::BatteryLow:
                DrawBattery(state, contentRect);
                break;
            case IslandKind::Progress:
                DrawProgress(state, contentRect);
                break;
            case IslandKind::Idle:
            default:
                DrawIdleDashboard(state, contentRect, settings, now);
                break;
        }

        // Ã¢â€â‚¬Ã¢â€â‚¬ Apple-style privacy indicator dots Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬Ã¢â€â‚¬
        // Green dot = camera in use, Orange dot = mic in use.
        // Drawn in top-right corner of pill, outside content area.
        DrawPrivacyDots(state, contentRect, now);
        if (unscaledRect.right - unscaledRect.left >= 40.0f) DrawEyeToggle(unscaledRect);

        target_->SetTransform(oldTransform);
    }

    void DrawEyeToggle(D2D1_RECT_F rect) {
        const float x = rect.right - 16.0f;
        const float y = (rect.top + rect.bottom) * 0.5f;
        const float divX = rect.right - 31.0f;
        mutedBrush_->SetOpacity(0.4f);
        target_->DrawLine(D2D1::Point2F(divX, y - 8), D2D1::Point2F(divX, y + 8), mutedBrush_.Get(), 1.0f);
        mutedBrush_->SetOpacity(1.0f);
        textBrush_->SetOpacity(0.96f);
        target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), 9.0f, 5.0f), textBrush_.Get(), 1.3f);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), 2.2f, 2.2f), textBrush_.Get());
        if (!IsAlwaysOnTopEnabled()) {
            target_->DrawLine(D2D1::Point2F(x - 10.0f, y - 8.0f),
                              D2D1::Point2F(x + 10.0f, y + 8.0f), textBrush_.Get(), 1.8f);
        }
        textBrush_->SetOpacity(1.0f);
        D2D1_MATRIX_3X2_F t;
        target_->GetTransform(&t);
        D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
        auto tl = matrix.TransformPoint(D2D1::Point2F(rect.right - 29.0f, rect.top));
        auto br = matrix.TransformPoint(D2D1::Point2F(rect.right - 2.0f, rect.bottom));
        g_eyeRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
    }

    void DrawSoftShadow(D2D1_RECT_F rect, float radius) {
        UNREFERENCED_PARAMETER(rect);
        UNREFERENCED_PARAMETER(radius);
    }

    // Apple Dynamic Island privacy dots.
    // Placed inside the pill near the top-right edge Ã¢â‚¬â€ pulsing glow like iPhone.
    void DrawPrivacyDots(const SharedState& state, D2D1_RECT_F rect, double now) {
        const bool mic = state.system.micActive;
        const bool cam = state.system.cameraActive;
        if (!mic && !cam) return;

        // Soft breathing pulse (0.75 Hz like iPhone).
        const float pulse = 0.72f + 0.28f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 0.75));

        const float dotR   = 4.5f;   // dot radius
        const float gap    = 5.5f;   // gap between dots
        const float margin = 10.0f;  // from right edge
        const float dotY   = rect.top + (rect.bottom - rect.top) * 0.5f;

        float x = rect.right - margin - dotR;

        // Green = camera (rightmost when both active).
        if (cam) {
            ComPtr<ID2D1SolidColorBrush> camBrush;
            // Bright iOS camera green.
            target_->CreateSolidColorBrush(
                D2D1::ColorF(0.133f, 0.776f, 0.239f, pulse * settingsOpacity_), &camBrush);
            if (camBrush) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR),
                                     camBrush.Get());
                // Glow halo.
                ComPtr<ID2D1SolidColorBrush> glow;
                target_->CreateSolidColorBrush(
                    D2D1::ColorF(0.133f, 0.776f, 0.239f, 0.18f * pulse * settingsOpacity_), &glow);
                if (glow) {
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY),
                                                        dotR * 2.2f, dotR * 2.2f), glow.Get());
                }
            }
            x -= (dotR * 2.0f + gap);
        }

        // Orange = microphone.
        if (mic) {
            ComPtr<ID2D1SolidColorBrush> micBrush;
            // iOS orange.
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1.0f, 0.584f, 0.0f, pulse * settingsOpacity_), &micBrush);
            if (micBrush) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR),
                                     micBrush.Get());
                ComPtr<ID2D1SolidColorBrush> glow;
                target_->CreateSolidColorBrush(
                    D2D1::ColorF(1.0f, 0.584f, 0.0f, 0.18f * pulse * settingsOpacity_), &glow);
                if (glow) {
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY),
                                                        dotR * 2.2f, dotR * 2.2f), glow.Get());
                }
            }
        }
    }

    void DrawPillSurface(D2D1_RECT_F rect, float radius, IslandKind kind, bool w11Style) {
        UNREFERENCED_PARAMETER(kind);

        if (tintBrush_) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                          tintBrush_.Get());
        }

        // User-defined pill background color.
        ComPtr<ID2D1SolidColorBrush> blackBrush;
        D2D1_COLOR_F bg = islandBgColor_;
        bg.a = settingsOpacity_;
        target_->CreateSolidColorBrush(bg, &blackBrush);
        if (blackBrush) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                          blackBrush.Get());
        }

        if (w11Style) {
            // In Windows 11 style, we draw a double-layer modern border.
            // Windows 11 uses a very subtle 1px border. In dark mode, it's white with 15% opacity.
            ComPtr<ID2D1SolidColorBrush> border;
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.15f * settingsOpacity_), &border);
            if (border) {
                target_->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                                  rect.right - 0.5f, rect.bottom - 0.5f),
                                      radius, radius),
                    border.Get(), 1.0f);
            }
        } else {
            // Thin top-edge gloss: simulates iPhone notch glass shine.
            ComPtr<ID2D1SolidColorBrush> gloss;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.055f * settingsOpacity_),
                                           &gloss);
            if (gloss) {
                D2D1_RECT_F glossLine = D2D1::RectF(rect.left + radius, rect.top + 0.5f,
                                                    rect.right - radius, rect.top + 1.2f);
                target_->FillRectangle(glossLine, gloss.Get());
            }

            // Outer border: extremely subtle white rim like iPhone Dynamic Island edge.
            ComPtr<ID2D1SolidColorBrush> border;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f * settingsOpacity_),
                                           &border);
            if (border) {
                target_->DrawRoundedRectangle(D2D1::RoundedRect(
                    D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                rect.right - 0.5f, rect.bottom - 0.5f),
                    radius, radius), border.Get(), 0.8f);
            }
        }
    }

    void DrawAccentGlow(D2D1_RECT_F rect, const Activity& activity, double now) {
        float opacity = activity.kind == IslandKind::Media ? 0.23f : 0.12f;
        if (activity.kind == IslandKind::BatteryLow) {
            redBrush_->SetOpacity(0.18f);
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.right - 38, rect.top + 20), 56, 36),
                                 redBrush_.Get());
            redBrush_->SetOpacity(1.0f);
            return;
        }

        opacity += 0.05f * (0.5f + 0.5f * std::sin(static_cast<float>(now * 1.7)));
        accentBrush_->SetOpacity(opacity);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + 48, rect.top + 10), 70, 42),
                             accentBrush_.Get());
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.right - 58, rect.bottom - 8), 76, 42),
                             accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);
    }

    static void GetWeatherIconAndText(int code, std::wstring& icon, std::wstring& text) {
        switch (code) {
            case 113: icon = L"Ã¢Ëœâ‚¬Ã¯Â¸Â"; break;
            case 116: icon = L"Ã¢â€ºâ€¦"; break;
            case 119: case 122: icon = L"Ã¢ËœÂÃ¯Â¸Â"; break;
            case 143: case 248: case 260: icon = L"Ã°Å¸Å’Â«Ã¯Â¸Â"; break;
            case 200: case 386: case 389: case 392: case 395: icon = L"Ã¢â€ºË†Ã¯Â¸Â"; break;
            case 176: case 263: case 266: case 281: case 284: case 293: case 296: case 299: case 302: case 305: case 308: case 311: case 314: case 353: case 356: case 359: icon = L"Ã°Å¸Å’Â§Ã¯Â¸Â"; break;
            case 179: case 182: case 185: case 227: case 230: case 317: case 320: case 323: case 326: case 329: case 332: case 335: case 338: case 350: case 362: case 365: case 368: case 371: icon = L"Ã¢Ââ€žÃ¯Â¸Â"; break;
            default: icon = L"Ã°Å¸Å’Â¡Ã¯Â¸Â"; break;
        }
    }

    static int GetDaysInMonth(int year, int month) {
        if (month == 2) {
            bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            return leap ? 29 : 28;
        }
        if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
        return 31;
    }

    static int GetDayOfWeek(int year, int month, int day) {
        if (month < 3) { month += 12; year -= 1; }
        int k = year % 100;
        int j = year / 100;
        int h = (day + 13 * (month + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
        return (h + 6) % 7;
    }



    void DrawInlineStopwatch(D2D1_RECT_F rect) {
        const auto seconds = static_cast<unsigned long long>(StopwatchElapsed());
        wchar_t elapsed[64];
        const auto h = seconds / 3600;
        const auto m = (seconds % 3600) / 60;
        const auto s = seconds % 60;
        if (h > 0) {
            swprintf_s(elapsed, L"%llu:%02llu:%02llu", h, m, s);
        } else {
            swprintf_s(elapsed, L"%02llu:%02llu", m, s);
        }
        const float cy = (rect.top + rect.bottom) * 0.5f;
        mutedBrush_->SetOpacity(0.4f);
        target_->DrawLine(D2D1::Point2F(rect.left, cy - 8), D2D1::Point2F(rect.left, cy + 8), mutedBrush_.Get(), 1.0f);
        mutedBrush_->SetOpacity(1.0f);
        auto brush = textBrush_.Get();
        brush->SetOpacity(0.96f);
        target_->DrawTextW(elapsed, static_cast<UINT32>(wcslen(elapsed)), timeFormat_.Get(),
            D2D1::RectF(rect.left + 6, rect.top, rect.right, rect.bottom), brush);
        brush->SetOpacity(1.0f);
        D2D1_MATRIX_3X2_F t;
        target_->GetTransform(&t);
        D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
        auto tl = matrix.TransformPoint(D2D1::Point2F(rect.left, rect.top));
        auto br = matrix.TransformPoint(D2D1::Point2F(rect.right, rect.bottom));
        g_stopwatchRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
    }

    void DrawCalendarDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now, float scale, SYSTEMTIME& local) {
        ComPtr<ID2D1SolidColorBrush> calBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.04f * settingsOpacity_), &calBg);
        D2D1_RECT_F leftBlock = D2D1::RectF(rect.left + 22.0f * scale, rect.top + 16.0f * scale,
                                            rect.left + 115.0f * scale, rect.bottom - 22.0f * scale);
        target_->FillRoundedRectangle(D2D1::RoundedRect(leftBlock, 12.0f * scale, 12.0f * scale), calBg.Get());
        
        ComPtr<ID2D1SolidColorBrush> calHeader;
        target_->CreateSolidColorBrush(D2D1::ColorF(0.85f, 0.25f, 0.20f, 0.9f * settingsOpacity_), &calHeader);
        
        wchar_t monthName[32] = {};
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &local, L"MMMM", monthName, ARRAYSIZE(monthName), nullptr);
        for (int i = 0; monthName[i]; ++i) monthName[i] = towupper(monthName[i]);
        
        target_->DrawTextW(monthName, static_cast<UINT32>(wcslen(monthName)), boldTextFormat_.Get(),
                           D2D1::RectF(leftBlock.left, leftBlock.top + 6.0f * scale, leftBlock.right, leftBlock.top + 24.0f * scale),
                           calHeader.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        wchar_t yearStr[16] = {};
        swprintf_s(yearStr, L"%d", local.wYear);
        mutedBrush_->SetOpacity(0.45f);
        target_->DrawTextW(yearStr, static_cast<UINT32>(wcslen(yearStr)), boldTextFormat_.Get(),
                           D2D1::RectF(leftBlock.left, leftBlock.top + 20.0f * scale, leftBlock.right, leftBlock.top + 38.0f * scale),
                           mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        wchar_t dayStr[16] = {};
        swprintf_s(dayStr, L"%d", local.wDay);
        textBrush_->SetOpacity(0.96f);
        target_->DrawTextW(dayStr, static_cast<UINT32>(wcslen(dayStr)), hugeTextFormat_.Get(),
                           D2D1::RectF(leftBlock.left, leftBlock.top + 30.0f * scale, leftBlock.right, leftBlock.top + 80.0f * scale),
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        wchar_t weekdayName[32] = {};
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &local, L"dddd", weekdayName, ARRAYSIZE(weekdayName), nullptr);
        mutedBrush_->SetOpacity(0.75f);
        target_->DrawTextW(weekdayName, static_cast<UINT32>(wcslen(weekdayName)), boldTextFormat_.Get(),
                           D2D1::RectF(leftBlock.left, leftBlock.bottom - 22.0f * scale, leftBlock.right, leftBlock.bottom),
                           mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        // Right Grid
        const float gridStart = rect.left + 144.0f * scale;
        const float gridTop = rect.top + 30.0f * scale;
        const float colW = 31.0f * scale;
        const float rowH = 18.0f * scale;
        const wchar_t* days[] = {L"S", L"M", L"T", L"W", L"T", L"F", L"S"};
        
        for (int i = 0; i < 7; ++i) {
            D2D1_RECT_F cell = D2D1::RectF(gridStart + i * colW, gridTop, gridStart + (i+1)*colW, gridTop + rowH);
            ComPtr<ID2D1SolidColorBrush> brush = (i == 0 || i == 6) ? calHeader : mutedBrush_;
            target_->DrawTextW(days[i], 1, boldTextFormat_.Get(), cell, brush.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        }

        int startDay = GetDayOfWeek(local.wYear, local.wMonth, 1);
        int totalDays = GetDaysInMonth(local.wYear, local.wMonth);
        
        int row = 1;
        int col = startDay;
        textBrush_->SetOpacity(0.85f);
        for (int d = 1; d <= totalDays; ++d) {
            D2D1_RECT_F cell = D2D1::RectF(gridStart + col * colW, gridTop + row * rowH + 4.0f * scale, 
                                           gridStart + (col+1)*colW, gridTop + (row+1)*rowH + 4.0f * scale);
            
            if (d == local.wDay) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cell.left + colW*0.5f, cell.top + rowH*0.5f), 10.0f*scale, 10.0f*scale), calHeader.Get());
                target_->DrawTextW(std::to_wstring(d).c_str(), static_cast<UINT32>(std::to_wstring(d).length()), boldTextFormat_.Get(), cell, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            } else {
                ComPtr<ID2D1SolidColorBrush> dBrush = (col == 0 || col == 6) ? calHeader : textBrush_;
                if (col == 0 || col == 6) dBrush->SetOpacity(0.6f);
                target_->DrawTextW(std::to_wstring(d).c_str(), static_cast<UINT32>(std::to_wstring(d).length()), boldTextFormat_.Get(), cell, dBrush.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            }
            
            col++;
            if (col > 6) { col = 0; row++; }
        }
        wchar_t clock[32] = {};
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, clock, ARRAYSIZE(clock));
        const float cx = (rect.left + rect.right) * 0.5f;
        auto clockRect = D2D1::RectF(cx - 84, rect.bottom - 23, cx + 6, rect.bottom - 1);
        target_->DrawTextW(clock, static_cast<UINT32>(wcslen(clock)), timeFormat_.Get(), clockRect, textBrush_.Get());
        DrawInlineStopwatch(D2D1::RectF(cx + 10, clockRect.top, cx + 84, clockRect.bottom));
    }

    void DrawWeatherDashboard(const SharedState&, D2D1_RECT_F, const Settings&, double, float, bool, const std::wstring&, const std::wstring&) {}

    void DrawIdleDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                           double now) {
        if (settings.gameOverlay || Wh_GetIntValue(L"GameOverlayPinned", 0) != 0) {
            DrawGameOverlay(state, rect, 1.0f);
            return;
        }
        target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        
        bool privacyActive = state.system.micActive || state.system.cameraActive;
        if (!clockFormat_ && !timeFormat_) return;

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        wchar_t timeBuf[32] = {};
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, timeBuf, ARRAYSIZE(timeBuf));

        const float scale = 1.0f;
        const float width = rect.right - rect.left;

        if (rect.bottom - rect.top < 100.0f) {
            // Collapsed Mode - Show Time cleanly (temperature removed)
            float shiftX = 0.0f;
            if (state.system.micActive && state.system.cameraActive) {
                shiftX = 30.0f * scale;
            } else if (state.system.micActive || state.system.cameraActive) {
                shiftX = 16.0f * scale;
            }

            D2D1_RECT_F timeRect = D2D1::RectF(rect.left + 10.0f * scale, rect.top,
                                               rect.right - 86.0f * scale - shiftX, rect.bottom);
            textBrush_->SetOpacity(0.96f);
            target_->DrawTextW(timeBuf, static_cast<UINT32>(wcslen(timeBuf)),
                               timeFormat_ ? timeFormat_.Get() : clockFormat_.Get(),
                               timeRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            DrawInlineStopwatch(D2D1::RectF(timeRect.right + 4, rect.top, rect.right - 10 - shiftX, rect.bottom));
            textBrush_->SetOpacity(1.0f);
            target_->PopAxisAlignedClip();
            return;
        }

        // Expanded Mode: Show Calendar Dashboard (weather removed)
        DrawCalendarDashboard(state, rect, settings, now, scale, local);

        target_->PopAxisAlignedClip();
    }

    void DrawGameOverlay(const SharedState& state, D2D1_RECT_F rect, float unused_scale) {
        const float scale = 1.0f;
        ComPtr<ID2D1SolidColorBrush> panelBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.080f * settingsOpacity_), &panelBrush);

        D2D1_RECT_F fpsPanel = D2D1::RectF(rect.left + 10.0f * scale, rect.top + 10.0f * scale,
                                          rect.left + 84.0f * scale, rect.bottom - 10.0f * scale);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fpsPanel, 15.0f * scale, 15.0f * scale), panelBrush.Get());

        ComPtr<ID2D1SolidColorBrush> fpsIconBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(0.0f, 1.0f, 0.65f, 1.0f), &fpsIconBrush);
        D2D1_POINT_2F fpsCenter = D2D1::Point2F(fpsPanel.left + 18.0f * scale, fpsPanel.top + 17.0f * scale);
        DrawGameIcon(fpsCenter, 7.0f * scale, 0, fpsIconBrush.Get(), scale);

        if (g_settings.showMetricText) {
            mutedBrush_->SetOpacity(0.44f);
            target_->DrawTextW(L"FPS", 3, smallTextFormat_.Get(),
                               D2D1::RectF(fpsPanel.left + 31.0f * scale, fpsPanel.top + 6.0f * scale,
                                           fpsPanel.right - 10.0f * scale, fpsPanel.top + 24.0f * scale),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        }

        wchar_t fpsValue[16] = {};
        swprintf_s(fpsValue, L"%d", state.system.renderFps);
        textBrush_->SetOpacity(0.96f);
        D2D1_RECT_F fpsValueRect = g_settings.showMetricText 
            ? D2D1::RectF(fpsPanel.left + 16.0f * scale, fpsPanel.top + 23.0f * scale, fpsPanel.right - 10.0f * scale, fpsPanel.bottom - 4.0f * scale)
            : D2D1::RectF(fpsPanel.left + 31.0f * scale, fpsPanel.top + 10.0f * scale, fpsPanel.right - 10.0f * scale, fpsPanel.bottom - 4.0f * scale);
        target_->DrawTextW(fpsValue, static_cast<UINT32>(wcslen(fpsValue)), textFormat_.Get(),
                           fpsValueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        const float cardTop = rect.top + 10.0f * scale;
        const float cardW = 62.0f * scale;
        const float gap = 6.0f * scale;
        const float start = fpsPanel.right + 8.0f * scale;
        DrawGameMetricCard(D2D1::RectF(start, cardTop, start + cardW, rect.bottom - 10.0f * scale),
                           L"CPU", state.system.cpuPercent, 1, scale);
        DrawGameMetricCard(D2D1::RectF(start + cardW + gap, cardTop,
                                       start + cardW * 2.0f + gap, rect.bottom - 10.0f * scale),
                           L"RAM", state.system.memoryPercent, 2, scale);
        DrawGameMetricCard(D2D1::RectF(start + cardW * 2.0f + gap * 2.0f, cardTop,
                                       start + cardW * 3.0f + gap * 2.0f, rect.bottom - 10.0f * scale),
                           L"GPU", state.system.gpuPercent, 3, scale);
        DrawGameMetricCard(D2D1::RectF(start + cardW * 3.0f + gap * 3.0f, cardTop,
                                       start + cardW * 4.0f + gap * 3.0f, rect.bottom - 10.0f * scale),
                           L"DSK", 100 - state.system.diskFreePercent, 4, scale);

        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawGameMetricCard(D2D1_RECT_F rect, const wchar_t* label, int percent, int iconKind, float unused_scale) {
        const float scale = 1.0f;
        D2D1_COLOR_F metricColor = D2D1::ColorF(0.0f, 0.82f, 1.0f, 1.0f);
        switch (iconKind) {
            case 1:
                metricColor = D2D1::ColorF(0.0f, 0.82f, 1.0f, 1.0f);
                break;
            case 2:
                metricColor = D2D1::ColorF(0.83f, 0.0f, 1.0f, 1.0f);
                break;
            case 3:
                metricColor = D2D1::ColorF(0.0f, 1.0f, 0.60f, 1.0f);
                break;
            case 4:
                metricColor = D2D1::ColorF(1.0f, 0.48f, 0.0f, 1.0f);
                break;
            default:
                metricColor = D2D1::ColorF(0.0f, 1.0f, 0.65f, 1.0f);
                break;
        }

        ComPtr<ID2D1SolidColorBrush> metricBrush;
        target_->CreateSolidColorBrush(metricColor, &metricBrush);

        ComPtr<ID2D1SolidColorBrush> cardBrush;
        ComPtr<ID2D1SolidColorBrush> borderBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.080f * settingsOpacity_), &cardBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.060f * settingsOpacity_), &borderBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(rect, 16.0f * scale, 16.0f * scale), cardBrush.Get());
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, 16.0f * scale, 16.0f * scale), borderBrush.Get(), 1.0f * scale);

        metricBrush->SetOpacity(0.24f * settingsOpacity_);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, 16.0f * scale, 16.0f * scale), metricBrush.Get(), 1.2f * scale);
        metricBrush->SetOpacity(1.0f);

        DrawGameIcon(D2D1::Point2F(rect.left + 18.0f * scale, rect.top + 18.0f * scale), 8.0f * scale, iconKind, metricBrush.Get(), scale);

        if (g_settings.showMetricText) {
            mutedBrush_->SetOpacity(0.56f);
            target_->DrawTextW(label, static_cast<UINT32>(wcslen(label)), smallTextFormat_.Get(),
                               D2D1::RectF(rect.left + 31.0f * scale, rect.top + 6.0f * scale,
                                           rect.right - 5.0f * scale, rect.top + 24.0f * scale),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        }

        wchar_t value[16] = {};
        if (percent < 0) {
            wcscpy_s(value, ARRAYSIZE(value), L"--");
        } else {
            swprintf_s(value, L"%d%%", percent);
        }
        textBrush_->SetOpacity(0.90f);
        D2D1_RECT_F valueRect = g_settings.showMetricText 
            ? D2D1::RectF(rect.left + 10.0f * scale, rect.top + 22.0f * scale, rect.right - 8.0f * scale, rect.bottom - 8.0f * scale)
            : D2D1::RectF(rect.left + 31.0f * scale, rect.top + 10.0f * scale, rect.right - 5.0f * scale, rect.bottom - 8.0f * scale);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        const float pct = percent < 0 ? 0.0f : Clamp(percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F track = D2D1::RectF(rect.left + 10.0f * scale, rect.bottom - 6.0f * scale,
                                       rect.right - 10.0f * scale, rect.bottom - 3.0f * scale);
        borderBrush->SetOpacity(0.12f * settingsOpacity_);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.5f * scale, 1.5f * scale), borderBrush.Get());
        D2D1_RECT_F fillRect = D2D1::RectF(track.left, track.top,
                                          track.left + (track.right - track.left) * pct,
                                          track.bottom);
        metricBrush->SetOpacity(0.85f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, 1.5f * scale, 1.5f * scale), metricBrush.Get());
        metricBrush->SetOpacity(1.0f);
    }

    void DrawGameIcon(D2D1_POINT_2F center, float radius, int kind, ID2D1SolidColorBrush* customBrush = nullptr, float unused_scale = 1.0f) {
        const float scale = 1.0f;
        ID2D1SolidColorBrush* brush = customBrush ? customBrush : accentBrush_.Get();
        brush->SetOpacity(0.88f);
        switch (kind) {
            case 1: {
                const float size = radius * 0.82f;
                D2D1_RECT_F outerRect = D2D1::RectF(center.x - size, center.y - size, center.x + size, center.y + size);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(outerRect, 2.0f * scale, 2.0f * scale), brush, 1.4f * scale);
                const float dieSize = size * 0.45f;
                D2D1_RECT_F dieRect = D2D1::RectF(center.x - dieSize, center.y - dieSize, center.x + dieSize, center.y + dieSize);
                target_->FillRoundedRectangle(D2D1::RoundedRect(dieRect, 1.0f * scale, 1.0f * scale), brush);
                const float pinLength = 2.0f * scale;
                const float pinSpacing = size * 0.45f;
                for (float offset = -pinSpacing; offset <= pinSpacing + 0.1f * scale; offset += pinSpacing) {
                    target_->DrawLine(D2D1::Point2F(center.x + offset, center.y - size),
                                      D2D1::Point2F(center.x + offset, center.y - size - pinLength),
                                      brush, 1.0f * scale);
                    target_->DrawLine(D2D1::Point2F(center.x + offset, center.y + size),
                                      D2D1::Point2F(center.x + offset, center.y + size + pinLength),
                                      brush, 1.0f * scale);
                    target_->DrawLine(D2D1::Point2F(center.x - size, center.y + offset),
                                      D2D1::Point2F(center.x - size - pinLength, center.y + offset),
                                      brush, 1.0f * scale);
                    target_->DrawLine(D2D1::Point2F(center.x + size, center.y + offset),
                                      D2D1::Point2F(center.x + size + pinLength, center.y + offset),
                                      brush, 1.0f * scale);
                }
                break;
            }
            case 2: {
                const float w = radius * 1.15f;
                const float h = radius * 0.45f;
                D2D1_RECT_F pcb = D2D1::RectF(center.x - w, center.y - h, center.x + w, center.y + h);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(pcb, 1.0f * scale, 1.0f * scale), brush, 1.3f * scale);
                const float chipW = (w * 2.0f - 6.0f * scale) / 3.0f;
                const float chipH = h * 0.65f;
                for (int i = 0; i < 3; ++i) {
                    float cx = center.x - w + 2.0f * scale + i * (chipW + 1.0f * scale);
                    D2D1_RECT_F chip = D2D1::RectF(cx, center.y - chipH, cx + chipW, center.y + chipH);
                    target_->FillRectangle(chip, brush);
                }
                const float pinY = center.y + h;
                for (float px = center.x - w + 2.0f * scale; px <= center.x + w - 2.0f * scale; px += 2.2f * scale) {
                    target_->DrawLine(D2D1::Point2F(px, pinY),
                                      D2D1::Point2F(px, pinY + 1.2f * scale),
                                      brush, 0.9f * scale);
                }
                break;
            }
            case 3: {
                const float w = radius * 1.1f;
                const float h = radius * 0.7f;
                D2D1_RECT_F shroud = D2D1::RectF(center.x - w, center.y - h, center.x + w, center.y + h);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(shroud, 1.5f * scale, 1.5f * scale), brush, 1.3f * scale);
                target_->DrawLine(D2D1::Point2F(center.x - w - 1.5f * scale, center.y - h - 1.0f * scale),
                                  D2D1::Point2F(center.x - w - 1.5f * scale, center.y + h + 1.0f * scale),
                                  brush, 1.4f * scale);
                const float fanR = h * 0.75f;
                target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y), fanR, fanR), brush, 1.2f * scale);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y), 1.5f * scale, 1.5f * scale), brush);
                for (int i = 0; i < 4; ++i) {
                    float angle = i * 3.14159f / 4.0f;
                    float dx = std::cos(angle) * fanR;
                    float dy = std::sin(angle) * fanR;
                    target_->DrawLine(D2D1::Point2F(center.x - dx, center.y - dy),
                                      D2D1::Point2F(center.x + dx, center.y + dy),
                                      brush, 0.8f * scale);
                }
                target_->DrawLine(D2D1::Point2F(center.x - w + 3.0f * scale, center.y + h + 1.2f * scale),
                                  D2D1::Point2F(center.x + w - 2.0f * scale, center.y + h + 1.2f * scale),
                                  brush, 1.0f * scale);
                break;
            }
            case 4: {
                const float w = radius * 0.85f;
                const float h = radius * 1.05f;
                D2D1_RECT_F enc = D2D1::RectF(center.x - w, center.y - h, center.x + w, center.y + h);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(enc, 2.0f * scale, 2.0f * scale), brush, 1.3f * scale);
                const float platR = w * 0.82f;
                const float platY = center.y + h - platR - 2.0f * scale;
                target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, platY), platR, platR), brush, 1.2f * scale);
                target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, platY), 2.0f * scale, 2.0f * scale), brush, 1.0f * scale);
                const float pivotX = center.x - w + 3.0f * scale;
                const float pivotY = center.y - h + 3.5f * scale;
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pivotX, pivotY), 1.5f * scale, 1.5f * scale), brush);
                target_->DrawLine(D2D1::Point2F(pivotX, pivotY),
                                  D2D1::Point2F(center.x + 1.0f * scale, platY - 1.0f * scale),
                                  brush, 1.1f * scale);
                break;
            }
            case 0:
            default: {
                const float dialR = radius * 1.05f;
                target_->DrawEllipse(D2D1::Ellipse(center, dialR, dialR), brush, 1.3f * scale);
                for (int i = 0; i < 5; ++i) {
                    float angle = -3.14159f * 0.8f + i * 3.14159f * 0.4f;
                    float dx1 = std::cos(angle) * dialR;
                    float dy1 = std::sin(angle) * dialR;
                    float dx2 = std::cos(angle) * (dialR - 2.0f * scale);
                    float dy2 = std::sin(angle) * (dialR - 2.0f * scale);
                    target_->DrawLine(D2D1::Point2F(center.x + dx1, center.y + dy1),
                                      D2D1::Point2F(center.x + dx2, center.y + dy2),
                                      brush, 0.9f * scale);
                }
                target_->FillEllipse(D2D1::Ellipse(center, 1.6f * scale, 1.6f * scale), brush);
                const float needleAngle = -3.14159f * 0.25f;
                const float needleLen = dialR * 0.85f;
                target_->DrawLine(center,
                                  D2D1::Point2F(center.x + std::cos(needleAngle) * needleLen,
                                                center.y + std::sin(needleAngle) * needleLen),
                                  brush, 1.4f * scale);
                break;
            }
        }
        brush->SetOpacity(1.0f);
    }

    void DrawPageDots(D2D1_RECT_F rect, int active, int count, float unused_scale) {
        const float scale = 1.0f;
        const float gap = 6.0f * scale;
        const float total = count * 3.0f * scale + (count - 1) * gap;
        const float start = (rect.left + rect.right - total) * 0.5f;
        const float y = rect.bottom - 7.0f * scale;
        for (int i = 0; i < count; ++i) {
            mutedBrush_->SetOpacity(i == active ? 0.45f : 0.16f);
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(start + i * (3.0f * scale + gap), y),
                                               (i == active ? 2.0f : 1.5f) * scale,
                                               (i == active ? 2.0f : 1.5f) * scale),
                                 mutedBrush_.Get());
        }
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawMetricChip(const SharedState& state, D2D1_RECT_F rect, const wchar_t* label, int percent, int iconKind) {
        const float scale = 1.0f;
        D2D1_COLOR_F metricColor = D2D1::ColorF(0.0f, 0.82f, 1.0f, 1.0f);
        switch (iconKind) {
            case 1: {
                if (state.battery.low) {
                    metricColor = D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f);
                } else if (state.system.charging) {
                    metricColor = D2D1::ColorF(1.0f, 0.80f, 0.0f, 1.0f);
                } else {
                    metricColor = D2D1::ColorF(0.0f, 0.90f, 0.50f, 1.0f);
                }
                break;
            }
            case 2:
                metricColor = D2D1::ColorF(0.0f, 0.65f, 1.0f, 1.0f);
                break;
            case 3:
            default:
                metricColor = D2D1::ColorF(0.83f, 0.0f, 1.0f, 1.0f);
                break;
        }

        ComPtr<ID2D1SolidColorBrush> metricBrush;
        target_->CreateSolidColorBrush(metricColor, &metricBrush);

        ComPtr<ID2D1SolidColorBrush> chipBg;
        ComPtr<ID2D1SolidColorBrush> chipBorder;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.070f * settingsOpacity_), &chipBg);
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.060f * settingsOpacity_), &chipBorder);
        target_->FillRoundedRectangle(D2D1::RoundedRect(rect, 11.0f * scale, 11.0f * scale), chipBg.Get());
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, 11.0f * scale, 11.0f * scale), chipBorder.Get(), 1.0f * scale);

        metricBrush->SetOpacity(0.24f * settingsOpacity_);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, 11.0f * scale, 11.0f * scale), metricBrush.Get(), 1.2f * scale);
        metricBrush->SetOpacity(1.0f);

        D2D1_POINT_2F iconCenter = D2D1::Point2F(rect.left + 14.5f * scale, rect.top + 13.0f * scale);
        const float radius = 5.5f * scale;
        
        switch (iconKind) {
            case 1: {
                const float w = 6.2f * scale;
                const float h = 3.4f * scale;
                D2D1_RECT_F batBody = D2D1::RectF(iconCenter.x - w, iconCenter.y - h, iconCenter.x + w - 1.2f * scale, iconCenter.y + h);
                metricBrush->SetOpacity(0.85f);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(batBody, 0.8f * scale, 0.8f * scale), metricBrush.Get(), 1.1f * scale);
                
                D2D1_RECT_F batTip = D2D1::RectF(iconCenter.x + w - 1.2f * scale, iconCenter.y - h * 0.45f, iconCenter.x + w, iconCenter.y + h * 0.45f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(batTip, 0.4f * scale, 0.4f * scale), metricBrush.Get());
                
                const float fillPercent = percent < 0 ? 0.0f : Clamp(percent / 100.0f, 0.0f, 1.0f);
                const float fillW = (batBody.right - batBody.left - 2.0f * scale) * fillPercent;
                if (fillW > 0.5f * scale) {
                    D2D1_RECT_F batFill = D2D1::RectF(batBody.left + 1.0f * scale, batBody.top + 1.0f * scale, batBody.left + 1.0f * scale + fillW, batBody.bottom - 1.0f * scale);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(batFill, 0.4f * scale, 0.4f * scale), metricBrush.Get());
                }
                
                if (state.system.charging) {
                    ComPtr<ID2D1SolidColorBrush> boltBrush;
                    target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.85f, 0.0f, 1.0f), &boltBrush);
                    D2D1_POINT_2F p1 = D2D1::Point2F(iconCenter.x - 0.8f * scale, iconCenter.y - 3.2f * scale);
                    D2D1_POINT_2F p2 = D2D1::Point2F(iconCenter.x - 1.6f * scale, iconCenter.y + 0.3f * scale);
                    D2D1_POINT_2F p3 = D2D1::Point2F(iconCenter.x - 0.4f * scale, iconCenter.y + 0.3f * scale);
                    D2D1_POINT_2F p4 = D2D1::Point2F(iconCenter.x - 1.2f * scale, iconCenter.y + 3.6f * scale);
                    D2D1_POINT_2F p5 = D2D1::Point2F(iconCenter.x + 0.6f * scale, iconCenter.y - 0.1f * scale);
                    D2D1_POINT_2F p6 = D2D1::Point2F(iconCenter.x - 0.4f * scale, iconCenter.y - 0.1f * scale);
                    ComPtr<ID2D1PathGeometry> boltGeom;
                    d2dFactory_->CreatePathGeometry(&boltGeom);
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(boltGeom->Open(&sink))) {
                        sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddLine(p2);
                        sink->AddLine(p3);
                        sink->AddLine(p4);
                        sink->AddLine(p5);
                        sink->AddLine(p6);
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sink->Close();
                        target_->FillGeometry(boltGeom.Get(), boltBrush.Get());
                        ComPtr<ID2D1SolidColorBrush> outline;
                        target_->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.8f), &outline);
                        target_->DrawGeometry(boltGeom.Get(), outline.Get(), 0.5f * scale);
                    }
                }
                break;
            }
            case 2: {
                D2D1_RECT_F spkBox = D2D1::RectF(iconCenter.x - radius * 0.95f, iconCenter.y - radius * 0.45f, iconCenter.x - radius * 0.35f, iconCenter.y + radius * 0.45f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(spkBox, 0.5f * scale, 0.5f * scale), metricBrush.Get());
                
                ComPtr<ID2D1PathGeometry> coneGeom;
                d2dFactory_->CreatePathGeometry(&coneGeom);
                ComPtr<ID2D1GeometrySink> coneSink;
                if (SUCCEEDED(coneGeom->Open(&coneSink))) {
                    coneSink->BeginFigure(D2D1::Point2F(iconCenter.x - radius * 0.35f, iconCenter.y - radius * 0.45f), D2D1_FIGURE_BEGIN_FILLED);
                    coneSink->AddLine(D2D1::Point2F(iconCenter.x + radius * 0.15f, iconCenter.y - radius * 0.85f));
                    coneSink->AddLine(D2D1::Point2F(iconCenter.x + radius * 0.15f, iconCenter.y + radius * 0.85f));
                    coneSink->AddLine(D2D1::Point2F(iconCenter.x - radius * 0.35f, iconCenter.y + radius * 0.45f));
                    coneSink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    coneSink->Close();
                    target_->FillGeometry(coneGeom.Get(), metricBrush.Get());
                }
                
                if (state.system.volumeMuted) {
                    const float off = radius * 0.35f;
                    const float xCenter = iconCenter.x + radius * 0.60f;
                    target_->DrawLine(D2D1::Point2F(xCenter - off, iconCenter.y - off),
                                      D2D1::Point2F(xCenter + off, iconCenter.y + off),
                                      metricBrush.Get(), 1.2f * scale);
                    target_->DrawLine(D2D1::Point2F(xCenter - off, iconCenter.y + off),
                                      D2D1::Point2F(xCenter + off, iconCenter.y - off),
                                      metricBrush.Get(), 1.2f * scale);
                } else {
                    const float xCenter = iconCenter.x + radius * 0.15f;
                    if (percent > 0) {
                        ComPtr<ID2D1PathGeometry> wave1;
                        d2dFactory_->CreatePathGeometry(&wave1);
                        ComPtr<ID2D1GeometrySink> sink1;
                        if (SUCCEEDED(wave1->Open(&sink1))) {
                            sink1->BeginFigure(D2D1::Point2F(xCenter + radius * 0.28f, iconCenter.y - radius * 0.38f), D2D1_FIGURE_BEGIN_HOLLOW);
                            sink1->AddBezier(D2D1::BezierSegment(
                                D2D1::Point2F(xCenter + radius * 0.5f, iconCenter.y - radius * 0.18f),
                                D2D1::Point2F(xCenter + radius * 0.5f, iconCenter.y + radius * 0.18f),
                                D2D1::Point2F(xCenter + radius * 0.28f, iconCenter.y + radius * 0.38f)
                            ));
                            sink1->EndFigure(D2D1_FIGURE_END_OPEN);
                            sink1->Close();
                            target_->DrawGeometry(wave1.Get(), metricBrush.Get(), 1.2f * scale);
                        }
                    }
                    if (percent > 50) {
                        ComPtr<ID2D1PathGeometry> wave2;
                        d2dFactory_->CreatePathGeometry(&wave2);
                        ComPtr<ID2D1GeometrySink> sink2;
                        if (SUCCEEDED(wave2->Open(&sink2))) {
                            sink2->BeginFigure(D2D1::Point2F(xCenter + radius * 0.55f, iconCenter.y - radius * 0.72f), D2D1_FIGURE_BEGIN_HOLLOW);
                            sink2->AddBezier(D2D1::BezierSegment(
                                D2D1::Point2F(xCenter + radius * 0.88f, iconCenter.y - radius * 0.35f),
                                D2D1::Point2F(xCenter + radius * 0.88f, iconCenter.y + radius * 0.35f),
                                D2D1::Point2F(xCenter + radius * 0.55f, iconCenter.y + radius * 0.72f)
                            ));
                            sink2->EndFigure(D2D1_FIGURE_END_OPEN);
                            sink2->Close();
                            target_->DrawGeometry(wave2.Get(), metricBrush.Get(), 1.2f * scale);
                        }
                    }
                }
                break;
            }
            case 3:
            default: {
                const float size = radius * 0.78f;
                D2D1_RECT_F outerRect = D2D1::RectF(iconCenter.x - size, iconCenter.y - size, iconCenter.x + size, iconCenter.y + size);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(outerRect, 1.5f * scale, 1.5f * scale), metricBrush.Get(), 1.1f * scale);
                
                const float dieSize = size * 0.42f;
                D2D1_RECT_F dieRect = D2D1::RectF(iconCenter.x - dieSize, iconCenter.y - dieSize, iconCenter.x + dieSize, iconCenter.y + dieSize);
                target_->FillRoundedRectangle(D2D1::RoundedRect(dieRect, 0.5f * scale, 0.5f * scale), metricBrush.Get());
                
                const float pinLength = 1.6f * scale;
                const float pinSpacing = size * 0.5f;
                for (float offset = -pinSpacing; offset <= pinSpacing + 0.1f; offset += pinSpacing * 2.0f) {
                    target_->DrawLine(D2D1::Point2F(iconCenter.x + offset, iconCenter.y - size),
                                      D2D1::Point2F(iconCenter.x + offset, iconCenter.y - size - pinLength),
                                      metricBrush.Get(), 0.9f * scale);
                    target_->DrawLine(D2D1::Point2F(iconCenter.x + offset, iconCenter.y + size),
                                      D2D1::Point2F(iconCenter.x + offset, iconCenter.y + size + pinLength),
                                      metricBrush.Get(), 0.9f * scale);
                    target_->DrawLine(D2D1::Point2F(iconCenter.x - size, iconCenter.y + offset),
                                      D2D1::Point2F(iconCenter.x - size - pinLength, iconCenter.y + offset),
                                      metricBrush.Get(), 0.9f * scale);
                    target_->DrawLine(D2D1::Point2F(iconCenter.x + size, iconCenter.y + offset),
                                      D2D1::Point2F(iconCenter.x + size + pinLength, iconCenter.y + offset),
                                      metricBrush.Get(), 0.9f * scale);
                }
                break;
            }
        }

        if (g_settings.showMetricText) {
            D2D1_RECT_F labelRect = D2D1::RectF(rect.left + 23.0f * scale, rect.top + 3.0f * scale, rect.right - 2.0f * scale, rect.top + 20.0f * scale);
            mutedBrush_->SetOpacity(0.48f);
            target_->DrawTextW(label, static_cast<UINT32>(wcslen(label)), smallTextFormat_.Get(), labelRect,
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        }

        wchar_t value[16] = {};
        if (percent < 0) {
            wcscpy_s(value, ARRAYSIZE(value), L"--");
        } else {
            swprintf_s(value, L"%d%%", percent);
        }
        textBrush_->SetOpacity(0.90f);
        D2D1_RECT_F valueRect = g_settings.showMetricText
            ? D2D1::RectF(rect.left + 7.5f * scale, rect.top + 14.5f * scale, rect.right - 2.0f * scale, rect.bottom - 8.0f * scale)
            : D2D1::RectF(rect.left + 23.0f * scale, rect.top + 8.0f * scale, rect.right - 2.0f * scale, rect.bottom - 8.0f * scale);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);

        const float clamped = percent < 0 ? 0.0f : Clamp(percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F meterTrack = D2D1::RectF(rect.left + 8.0f * scale, rect.bottom - 6.0f * scale, rect.right - 8.0f * scale, rect.bottom - 4.0f * scale);
        chipBorder->SetOpacity(0.12f * settingsOpacity_);
        target_->FillRoundedRectangle(D2D1::RoundedRect(meterTrack, 1.0f * scale, 1.0f * scale), chipBorder.Get());
        
        D2D1_RECT_F meterFill = D2D1::RectF(meterTrack.left, meterTrack.top,
                                           meterTrack.left + (meterTrack.right - meterTrack.left) * clamped,
                                           meterTrack.bottom);
        metricBrush->SetOpacity(0.85f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(meterFill, 1.0f * scale, 1.0f * scale), metricBrush.Get());
        
        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawMiniUsageBars(D2D1_RECT_F rect, int memory, int cpu) {
        const int bars = 18;
        const float gap = 3.0f;
        const float barWidth = ((rect.right - rect.left) - gap * (bars - 1)) / bars;
        for (int i = 0; i < bars; ++i) {
            const float mix = i / static_cast<float>(bars - 1);
            const float value = (memory * (1.0f - mix) + cpu * mix) / 100.0f;
            const float x = rect.left + i * (barWidth + gap);
            const float h = 2.0f + value * (rect.bottom - rect.top);
            accentBrush_->SetOpacity(0.18f + 0.38f * value);
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(x, rect.bottom - h, x + barWidth, rect.bottom),
                                  barWidth * 0.5f, barWidth * 0.5f),
                accentBrush_.Get());
        }
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawMedia(const SharedState& state, D2D1_RECT_F rect, double now) {
        const float height = rect.bottom - rect.top;

        float radius = g_settings.w11Style ? 8.0f * g_settings.sizeScale : height * 0.5f;
        if (!g_settings.w11Style) radius = std::min(radius, 44.0f * g_settings.sizeScale);
        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        d2dFactory_->CreateRoundedRectangleGeometry(D2D1::RoundedRect(rect, radius, radius), &mask);
        ComPtr<ID2D1Layer> layer;
        target_->CreateLayer(&layer);

        float expandedAlpha = std::clamp((height - 60.0f) / 60.0f, 0.0f, 1.0f);
        float collapsedAlpha = std::clamp((80.0f - height) / 30.0f, 0.0f, 1.0f);

        // Expanded UI
        if (expandedAlpha > 0.01f && mask && layer) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), expandedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer.Get());
            
            int tab = g_idleTab % 2;
            if (tab < 0) tab += 2;

            if (tab == 0) {
                // Expanded Apple DI media: large square art on left, text center.
                SYSTEMTIME local = {};
                GetLocalTime(&local);
                wchar_t timeBuf[32] = {};
                GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, timeBuf, ARRAYSIZE(timeBuf));

                const float artSize = 64.0f;
                D2D1_RECT_F artRect = D2D1::RectF(rect.left + 24.0f, rect.top + 20.0f,
                                                  rect.left + 24.0f + artSize, rect.top + 20.0f + artSize);
                DrawAlbumArt(state.media, artRect, now, 16.0f, true);

                float shiftX = 0.0f;
                if (state.system.micActive && state.system.cameraActive) {
                    shiftX = 30.0f;
                } else if (state.system.micActive || state.system.cameraActive) {
                    shiftX = 16.0f;
                }

                const float waveW = 32.0f;
                const float waveH = 20.0f;
                D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 24.0f - shiftX - waveW,
                                                   rect.top + 20.0f + (artSize - waveH) * 0.5f,
                                                   rect.right - 24.0f - shiftX,
                                                   rect.top + 20.0f + (artSize + waveH) * 0.5f);

                const float textLeft = artRect.right + 18.0f;
                const float textRight = waveRect.left - 16.0f;

                // Time & Source badge at top
                std::wstring headerText = timeBuf;
                if (!state.media.sourceName.empty()) {
                    headerText = state.media.sourceName + L" \u2022 " + timeBuf;
                }
                D2D1_RECT_F headerRect = D2D1::RectF(textLeft, rect.top + 16.0f, textRight, rect.top + 32.0f);
                mutedBrush_->SetOpacity(0.70f);
                target_->DrawTextW(headerText.c_str(), static_cast<UINT32>(headerText.size()),
                                   smallTextFormat_.Get(), headerRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
                mutedBrush_->SetOpacity(0.50f);
                
                // Title Ã¢â‚¬â€ bold, prominent.
                D2D1_RECT_F titleRect = D2D1::RectF(textLeft, rect.top + 34.0f, textRight, rect.top + 54.0f);
                DrawMarqueeText(state.media.title.empty() ? L"Unknown" : state.media.title,
                                titleRect, textFormat_.Get(), textBrush_.Get(), now, 42.0f);

                // Artist Ã¢â‚¬â€ muted below title.
                D2D1_RECT_F artistRect = D2D1::RectF(textLeft, rect.top + 54.0f, textRight, rect.top + 74.0f);
                mutedBrush_->SetOpacity(0.55f);
                DrawMarqueeText(state.media.artist.empty() ? L"" : state.media.artist,
                                artistRect, smallTextFormat_.Get(), mutedBrush_.Get(), now, 30.0f);
                mutedBrush_->SetOpacity(0.50f);

                const bool isMediaPlaying = state.media.playing || ((now - state.lastAudioActiveTime) < 1.0);
                DrawWaveform(state, waveRect, isMediaPlaying);

                // Timeline (Interactive Scrubber)
                const float scrubberY = rect.top + 114.0f;
                double duration = state.media.endTicks / 10000000.0;
                double currentPosition = 0.0;
                if (g_isScrubbing.load()) {
                    currentPosition = std::clamp(static_cast<double>(g_scrubRatio.load()), 0.0, 1.0) * duration;
                } else {
                    currentPosition = state.media.positionTicks / 10000000.0;
                    if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                        currentPosition += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
                    }
                }
                currentPosition = std::max(0.0, std::min(currentPosition, duration));

                auto FormatTime = [](double seconds) -> std::wstring {
                    if (seconds <= 0.0 || _isnan(seconds)) return L"0:00";
                    const int total = static_cast<int>(seconds);
                    const int h = total / 3600;
                    const int m = (total % 3600) / 60;
                    const int s = total % 60;
                    wchar_t buf[32];
                    if (h > 0) {
                        swprintf_s(buf, L"%d:%02d:%02d", h, m, s);
                    } else {
                        swprintf_s(buf, L"%d:%02d", m, s);
                    }
                    return buf;
                };

                std::wstring elapsedStr = FormatTime(currentPosition);
                std::wstring remainStr = L"-" + FormatTime(duration - currentPosition);

                const float scrubLeft = rect.left + 24.0f;
                const float scrubRight = rect.right - 24.0f;
                const bool hasHours = (duration >= 3600.0);
                const float elWidth = hasHours ? 50.0f : 40.0f;
                const float remWidth = hasHours ? 54.0f : 36.0f;
                
                mutedBrush_->SetOpacity(0.8f);
                D2D1_RECT_F elRect = D2D1::RectF(scrubLeft, scrubberY - 8.0f, scrubLeft + elWidth, scrubberY + 8.0f);
                target_->DrawTextW(elapsedStr.c_str(), static_cast<UINT32>(elapsedStr.size()), smallTextFormat_.Get(), elRect, mutedBrush_.Get());
                
                D2D1_RECT_F remRect = D2D1::RectF(scrubRight - remWidth, scrubberY - 8.0f, scrubRight, scrubberY + 8.0f);
                target_->DrawTextW(remainStr.c_str(), static_cast<UINT32>(remainStr.size()), smallTextFormat_.Get(), remRect, mutedBrush_.Get());

                const float barLeft = elRect.right + 4.0f;
                const float barRight = remRect.left - 4.0f;
                const float progress = duration > 0.0 ? static_cast<float>(currentPosition / duration) : 0.0f;

                ComPtr<ID2D1SolidColorBrush> scrubBg;
                target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.15f), &scrubBg);
                target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(barLeft, scrubberY - 2.5f, barRight, scrubberY + 2.5f), 2.5f, 2.5f), scrubBg.Get());

                ComPtr<ID2D1SolidColorBrush> scrubFg;
                target_->CreateSolidColorBrush(state.media.art.bgra.empty() ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.9f) : state.media.art.sampledAccent, &scrubFg);
                const float scrubW = (barRight - barLeft) * progress;
                target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(barLeft, scrubberY - 2.5f, barLeft + scrubW, scrubberY + 2.5f), 2.5f, 2.5f), scrubFg.Get());

                // Interactive scrubber thumb knob
                if (duration > 0.0) {
                    const float thumbRadius = g_isScrubbing.load() ? 6.0f : 4.5f;
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(barLeft + scrubW, scrubberY), thumbRadius, thumbRadius), scrubFg.Get());
                    ComPtr<ID2D1SolidColorBrush> thumbCenter;
                    target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.9f), &thumbCenter);
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(barLeft + scrubW, scrubberY), 2.0f, 2.0f), thumbCenter.Get());
                }

                // Controls
                const float cy = rect.top + 148.0f;
                const float cx = (rect.left + rect.right) * 0.5f;
                DrawMediaControls(state.media.playing, 
                                  D2D1::Point2F(cx - 64.0f, cy),
                                  D2D1::Point2F(cx, cy),
                                  D2D1::Point2F(cx + 64.0f, cy));
            } else if (tab == 1) {
                SYSTEMTIME local = {}; GetLocalTime(&local);
                DrawCalendarDashboard(state, rect, g_settings, now, 1.0f, local);
            }

            // Pagination dots (Vertical on the right edge)
            const float scale = 1.0f;
            float shiftX = 0.0f;
            if (state.system.micActive && state.system.cameraActive) {
                shiftX = 30.0f * scale;
            } else if (state.system.micActive || state.system.cameraActive) {
                shiftX = 16.0f * scale;
            }
            const float dotX = rect.right - 10.0f * scale - shiftX;
            const float dotY = (rect.top + rect.bottom) * 0.5f;
            const float spacing = 8.0f * scale;
            const float r = 2.5f * scale;
            
            ComPtr<ID2D1SolidColorBrush> activeDot, inactiveDot;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.85f * settingsOpacity_), &activeDot);
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.25f * settingsOpacity_), &inactiveDot);

            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, dotY - spacing * 0.5f), r, r), tab == 0 ? activeDot.Get() : inactiveDot.Get());
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, dotY + spacing * 0.5f), r, r), tab == 1 ? activeDot.Get() : inactiveDot.Get());

            target_->PopLayer();
        }

        // Collapsed UI - Shows BOTH Time and Song
        if (collapsedAlpha > 0.01f && mask && layer) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), collapsedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer.Get());
            
            SYSTEMTIME local = {};
            GetLocalTime(&local);
            wchar_t timeBuf[32] = {};
            GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, timeBuf, ARRAYSIZE(timeBuf));

            const float cy = (rect.top + rect.bottom) * 0.5f;

            float shiftX = 0.0f;
            if (state.system.micActive && state.system.cameraActive) {
                shiftX = 30.0f;
            } else if (state.system.micActive || state.system.cameraActive) {
                shiftX = 16.0f;
            }

            // 1. Time on the left
            const float timeWidth = 62.0f;
            D2D1_RECT_F timeRect = D2D1::RectF(rect.left + 14.0f, cy - 9.0f, rect.left + 14.0f + timeWidth, cy + 9.0f);
            textBrush_->SetOpacity(0.96f);
            target_->DrawTextW(timeBuf, static_cast<UINT32>(wcslen(timeBuf)),
                               smallTextFormat_.Get(), timeRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            textBrush_->SetOpacity(1.0f);

            // Stopwatch sits between the clock and media information.
            DrawInlineStopwatch(D2D1::RectF(timeRect.right + 4, cy - 15, timeRect.right + 78, cy + 15));
            // Divider before the album art.
            const float divX = timeRect.right + 82.0f;
            ComPtr<ID2D1SolidColorBrush> divider;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.12f * settingsOpacity_), &divider);
            if (divider) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(divX, cy - 8.0f, divX + 1.2f, cy + 8.0f), 0.6f, 0.6f),
                    divider.Get());
            }

            // 3. Album Art
            const float artPadding = 5.0f;
            const float artSize = std::min(26.0f, height - artPadding * 2.0f);
            const float artX = divX + 8.0f;
            D2D1_RECT_F artRect = D2D1::RectF(artX, cy - artSize * 0.5f, artX + artSize, cy + artSize * 0.5f);
            DrawAlbumArt(state.media, artRect, now, 6.0f, false);

            // 4. Waveform on the right
            const float waveW = 28.0f;
            const float waveH = 16.0f;
            const float waveRight = rect.right - 14.0f - shiftX;
            const float waveLeft = waveRight - waveW;
            D2D1_RECT_F waveRect = D2D1::RectF(waveLeft, cy - waveH * 0.5f, waveRight, cy + waveH * 0.5f);
            const bool isMediaPlaying = state.media.playing || ((now - state.lastAudioActiveTime) < 1.0);
            DrawWaveform(state, waveRect, isMediaPlaying);

            // 5. Song Title & Artist in the middle
            const float textLeft = artRect.right + 8.0f;
            const float textRight = waveRect.left - 8.0f;
            if (textRight > textLeft + 20.0f) {
                D2D1_RECT_F songTextRect = D2D1::RectF(textLeft, cy - 9.0f, textRight, cy + 9.0f);
                std::wstring songLabel = state.media.title.empty() ? L"Playing" : state.media.title;
                if (!state.media.artist.empty()) {
                    songLabel += L" \u2022 " + state.media.artist;
                }
                DrawMarqueeText(songLabel, songTextRect, smallTextFormat_.Get(), textBrush_.Get(), now, 32.0f);
            }

            target_->PopLayer();
        }
    }

    void DrawMediaControls(bool playing, D2D1_POINT_2F prev, D2D1_POINT_2F play, D2D1_POINT_2F next) {
        DrawMediaButton(prev, 16.0f, 0, false);
        DrawMediaButton(play, 22.0f, playing ? 1 : 2, true);
        DrawMediaButton(next, 16.0f, 3, false);
    }

    void DrawMediaButton(D2D1_POINT_2F center, float radius, int kind, bool primary) {
        int buttonCmd = (kind == 0) ? 0 : ((kind == 1 || kind == 2) ? 1 : 2);
        bool isPressed = (g_pressedMediaButton.load() == buttonCmd);

        {
            const float hitR = primary ? 24.0f : 20.0f;
            D2D1_MATRIX_3X2_F t;
            target_->GetTransform(&t);
            D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
            auto tl = matrix.TransformPoint(D2D1::Point2F(center.x - hitR, center.y - hitR));
            auto br = matrix.TransformPoint(D2D1::Point2F(center.x + hitR, center.y + hitR));
            g_mediaButtonRects[buttonCmd] = D2D1::RectF(tl.x, tl.y, br.x, br.y);
        }

        if (isPressed) {
            radius *= 0.88f; // Shrink by 12% on click
        }

        ComPtr<ID2D1SolidColorBrush> bg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, primary ? (isPressed ? 0.16f : 0.080f) : (isPressed ? 0.10f : 0.040f)), &bg);
        target_->FillEllipse(D2D1::Ellipse(center, radius, radius), bg.Get());
        accentBrush_->SetOpacity(primary ? (isPressed ? 1.0f : 0.88f) : (isPressed ? 0.80f : 0.62f));

        if (kind == 1) {  // pause
            const float h = radius * 0.72f;
            target_->FillRoundedRectangle(D2D1::RoundedRect(
                                             D2D1::RectF(center.x - 4.0f, center.y - h * 0.5f,
                                                         center.x - 1.5f, center.y + h * 0.5f),
                                             1.0f, 1.0f),
                                         accentBrush_.Get());
            target_->FillRoundedRectangle(D2D1::RoundedRect(
                                             D2D1::RectF(center.x + 1.5f, center.y - h * 0.5f,
                                                         center.x + 4.0f, center.y + h * 0.5f),
                                             1.0f, 1.0f),
                                         accentBrush_.Get());
        } else {
            const float dir = kind == 0 ? -1.0f : 1.0f;
            const float tri = radius * (primary ? 0.70f : 0.62f);
            
            // The combined bounding box of the triangle and the line is not centered.
            // We apply a slight horizontal shift to perfectly center the next/prev icons inside the circle.
            const float cx = (kind == 0 || kind == 3) ? center.x - dir * radius * 0.16f : center.x;

            D2D1_POINT_2F p1 = D2D1::Point2F(cx - dir * tri * 0.35f, center.y - tri * 0.58f);
            D2D1_POINT_2F p2 = D2D1::Point2F(cx - dir * tri * 0.35f, center.y + tri * 0.58f);
            D2D1_POINT_2F p3 = D2D1::Point2F(cx + dir * tri * 0.55f, center.y);
            ComPtr<ID2D1PathGeometry> geom;
            d2dFactory_->CreatePathGeometry(&geom);
            ComPtr<ID2D1GeometrySink> sink;
            geom->Open(&sink);
            sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p2);
            sink->AddLine(p3);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            target_->FillGeometry(geom.Get(), accentBrush_.Get());

            if (kind == 0 || kind == 3) {
                const float x = cx + dir * radius * 0.55f;
                target_->DrawLine(D2D1::Point2F(x, center.y - radius * 0.45f),
                                  D2D1::Point2F(x, center.y + radius * 0.45f),
                                  accentBrush_.Get(), 1.5f);
            }
        }

        accentBrush_->SetOpacity(1.0f);
    }

    void DrawAlbumArt(const MediaSnapshot& media, D2D1_RECT_F rect, double now, float radius = 9.0f, bool drawBadge = true) {
        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        HRESULT hrMask = d2dFactory_->CreateRoundedRectangleGeometry(
            D2D1::RoundedRect(rect, radius, radius), &mask);
        ComPtr<ID2D1Layer> layer;
        HRESULT hrLayer = target_->CreateLayer(nullptr, &layer);
        const bool roundedClip = SUCCEEDED(hrMask) && SUCCEEDED(hrLayer) && mask && layer;
        if (roundedClip) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer.Get());
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        if (!media.art.bgra.empty()) {
            if (artGeneration_ != media.art.generation || !artBitmap_) {
                D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                target_->CreateBitmap(D2D1::SizeU(media.art.width, media.art.height),
                                      media.art.bgra.data(), media.art.width * 4,
                                      &props, &artBitmap_);
                artGeneration_ = media.art.generation;
            }

            D2D1_RECT_F dst = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
            target_->DrawBitmap(artBitmap_.Get(), dst, 1.0f,
                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
            if (!media.sourceIcon.bgra.empty()) {
                D2D1_RECT_F iconRect = D2D1::RectF(rect.left + 11, rect.top + 11,
                                                  rect.right - 11, rect.bottom - 11);
                DrawBitmapPixels(media.sourceIcon, iconRect, mediaSourceIconBitmap_,
                                 mediaSourceIconGeneration_, 0.95f);
            } else {
                target_->DrawTextW(media.sourceBadge.empty() ? L"\u25b6" : media.sourceBadge.c_str(),
                                   static_cast<UINT32>(media.sourceBadge.empty() ? 1 : media.sourceBadge.size()),
                                   textFormat_.Get(), rect, textBrush_.Get());
            }
        }

        if (drawBadge && !media.sourceIcon.bgra.empty()) {
            D2D1_RECT_F badge = D2D1::RectF(rect.right - 24, rect.bottom - 22,
                                           rect.right - 3, rect.bottom - 3);
            DrawCircularBitmapPixels(media.sourceIcon,
                                     D2D1::Point2F((badge.left + badge.right) * 0.5f,
                                                   (badge.top + badge.bottom) * 0.5f),
                                     9.5f, mediaSourceIconBitmap_,
                                     mediaSourceIconGeneration_, 0.98f);
        }

        if (roundedClip) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
    }

    void DrawBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F rect,
                          ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                          float opacity = 1.0f) {
        if (pixels.bgra.empty()) {
            return;
        }

        if (cachedGeneration != pixels.generation || !cache) {
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            target_->CreateBitmap(D2D1::SizeU(pixels.width, pixels.height),
                                  pixels.bgra.data(), pixels.width * 4,
                                  &props, &cache);
            cachedGeneration = pixels.generation;
        }

        if (cache) {
            target_->DrawBitmap(cache.Get(), rect, opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
    }

    // Draws a bitmap filling a rounded-rect badge with a small inset for polish.
    void DrawRoundedBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F badge,
                                 float cornerRadius,
                                 ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                 float opacity = 1.0f) {
        if (pixels.bgra.empty()) return;

        // 2px inset so the icon has clean edges inside the badge.
        const float pad = 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(badge.left + pad, badge.top + pad,
                                           badge.right - pad, badge.bottom - pad);
        const float innerR = std::max(0.0f, cornerRadius - pad);

        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        d2dFactory_->CreateRoundedRectangleGeometry(
            D2D1::RoundedRect(iconRect, innerR, innerR), &mask);
        ComPtr<ID2D1Layer> layer;
        target_->CreateLayer(nullptr, &layer);

        if (mask && layer) {
            target_->PushLayer(
                D2D1::LayerParameters(iconRect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                layer.Get());
            DrawBitmapPixels(pixels, iconRect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, iconRect, cache, cachedGeneration, opacity);
        }
    }

    void DrawCircularBitmapPixels(const BitmapPixels& pixels, D2D1_POINT_2F center, float radius,
                                  ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                  float opacity = 1.0f) {
        if (pixels.bgra.empty()) {
            return;
        }

        D2D1_RECT_F rect = D2D1::RectF(center.x - radius, center.y - radius,
                                      center.x + radius, center.y + radius);
        ComPtr<ID2D1EllipseGeometry> ellipse;
        d2dFactory_->CreateEllipseGeometry(D2D1::Ellipse(center, radius, radius), &ellipse);
        ComPtr<ID2D1Layer> layer;
        target_->CreateLayer(nullptr, &layer);

        if (ellipse && layer) {
            target_->PushLayer(D2D1::LayerParameters(
                                  rect, ellipse.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                              layer.Get());
            DrawBitmapPixels(pixels, rect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, rect, cache, cachedGeneration, opacity);
        }

        ComPtr<ID2D1SolidColorBrush> border;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.12f), &border);
        if (border) {
            target_->DrawEllipse(D2D1::Ellipse(center, radius, radius), border.Get(), 1.0f);
        }
    }

    void DrawMarqueeText(const std::wstring& text, D2D1_RECT_F rect, IDWriteTextFormat* format,
                         ID2D1Brush* brush, double now, float speed) {
        if (!format || !brush || text.empty()) {
            return;
        }

        ComPtr<IDWriteTextLayout> layout;
        dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                         format, 2000.0f, rect.bottom - rect.top, &layout);
        DWRITE_TEXT_METRICS metrics = {};
        if (layout) {
            layout->GetMetrics(&metrics);
        }

        const float available = rect.right - rect.left;
        
        // We only want to clip horizontally so we don't bleed out of the pill.
        // We expand the vertical bounds so descenders/ascenders aren't cut off.
        D2D1_RECT_F clipRect = rect;
        clipRect.top -= 10.0f;
        clipRect.bottom += 10.0f;
        target_->PushAxisAlignedClip(clipRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        if (metrics.widthIncludingTrailingWhitespace <= available) {
            target_->DrawTextLayout(D2D1::Point2F(rect.left, rect.top), layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        } else {
            const float cycle = metrics.widthIncludingTrailingWhitespace + 38.0f;
            const float offset = std::fmod(static_cast<float>(now) * speed, cycle);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset, rect.top), layout.Get(),
                                    brush, D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset + cycle, rect.top),
                                    layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
        }
        target_->PopAxisAlignedClip();
    }

    void DrawWaveform(const SharedState& state, D2D1_RECT_F rect, bool isPlaying) {
        constexpr size_t count = 4;
        const float availableW = rect.right - rect.left;
        const float availableH = rect.bottom - rect.top;
        const float barWidth = availableW >= 30.0f ? 3.5f : 3.0f;
        const float gap = availableW >= 30.0f ? 4.0f : 3.5f;
        const float totalW = count * barWidth + (count - 1) * gap;
        const float startX = rect.left + std::max(0.0f, (availableW - totalW) * 0.5f);
        const float centerY = (rect.top + rect.bottom) * 0.5f;

        {
            D2D1_MATRIX_3X2_F t;
            target_->GetTransform(&t);
            D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
            auto tl = matrix.TransformPoint(D2D1::Point2F(rect.left - 4.0f, rect.top - 4.0f));
            auto br = matrix.TransformPoint(D2D1::Point2F(rect.right + 4.0f, rect.bottom + 4.0f));
            g_waveformRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
        }

        // When paused or stopped: clean grey dots
        if (!isPlaying) {
            ComPtr<ID2D1SolidColorBrush> greyBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(0.55f, 0.55f, 0.58f, 0.60f), &greyBrush);
            if (greyBrush) {
                for (size_t i = 0; i < count; ++i) {
                    const float dotX = startX + i * (barWidth + gap) + barWidth * 0.5f;
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, centerY), 1.4f, 1.4f), greyBrush.Get());
                }
            }
            return;
        }

        const float maxH = availableH * 0.88f;
        const float minH = barWidth;

        float maxBand = 0.0f;
        for (float val : state.audioBands) {
            if (val > maxBand) maxBand = val;
        }
        const bool hasRealAudio = (maxBand > 0.035f);
        const double now = NowSeconds();

        // Procedural rhythmic simulations for fallback when loopback stream is quiet/restricted:
        const double t0 = now * 14.0;
        const float treblePulse = std::pow(std::max(0.0f, std::sin(static_cast<float>(t0))), 6.0f);
        const float trebleJitter = 0.15f * std::cos(static_cast<float>(now * 23.0));
        const float sim0 = Clamp(0.12f + 0.65f * treblePulse + trebleJitter, 0.08f, 0.95f);

        const double t1 = now * 7.5;
        const float midTrebleWave = 0.5f + 0.5f * std::sin(static_cast<float>(t1 + 0.8f));
        const float midTrebleHarmonic = 0.25f * std::sin(static_cast<float>(t1 * 2.2f));
        const float sim1 = Clamp(0.20f + 0.55f * midTrebleWave + midTrebleHarmonic, 0.10f, 0.88f);

        const double t2 = now * 4.5;
        const float volBreath = 0.5f + 0.5f * std::sin(static_cast<float>(t2));
        const float lowMidPulse = 0.35f * std::pow(std::max(0.0f, std::sin(static_cast<float>(now * 4.0 + 0.3f))), 3.0f);
        const float sim2 = Clamp(0.25f + 0.45f * volBreath + lowMidPulse, 0.12f, 0.90f);

        const double t3 = now * 4.0;
        const float kick = std::pow(std::max(0.0f, std::sin(static_cast<float>(t3))), 8.0f);
        const float subBassSustain = 0.25f * (0.5f + 0.5f * std::sin(static_cast<float>(now * 2.0)));
        const float sim3 = Clamp(0.18f + 0.72f * kick + subBassSustain, 0.10f, 0.98f);

        const D2D1_COLOR_F baseColor = accentBrush_ ? accentBrush_->GetColor() : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.9f);
        const D2D1_COLOR_F electricPurple = D2D1::ColorF(0.72f, 0.16f, 1.0f, 1.0f); // Vibrant neon electric purple

        float barAmps[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float barTops[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float barXs[4]   = { 0.0f, 0.0f, 0.0f, 0.0f };

        for (size_t i = 0; i < count; ++i) {
            float amp = 0.0f;
            if (hasRealAudio) {
                // Visualizer bars layout from Left to Right:
                // i = 0: Left side (Treble)
                // i = 1: Center-Left (Lil bit treble)
                // i = 2: Center-Right (Lil bass & more towards volume)
                // i = 3: Right side (Bass)
                amp = Clamp(state.audioBands[i], 0.02f, 1.0f);
            } else {
                if (i == 0) amp = sim0;
                else if (i == 1) amp = sim1;
                else if (i == 2) amp = sim2;
                else amp = sim3;
            }
            barAmps[i] = amp;

            const float h = std::clamp(minH + amp * (maxH - minH), minH, maxH);
            const float x = startX + i * (barWidth + gap);
            barXs[i] = x;
            barTops[i] = centerY - h * 0.5f;

            // Height ratio from 0.0 to 1.0
            const float heightRatio = (h - minH) / std::max(1.0f, (maxH - minH));

            // Smooth gradual transition to electric purple as the bar approaches full height
            // Starts turning purple past 52% height, reaching full glowing purple at 95%+
            const float purpleRatio = std::clamp((heightRatio - 0.52f) / 0.44f, 0.0f, 1.0f);
            const float purpleMix = purpleRatio * purpleRatio * (3.0f - 2.0f * purpleRatio); // smoothstep

            D2D1_COLOR_F barColor = D2D1::ColorF(
                baseColor.r * (1.0f - purpleMix) + electricPurple.r * purpleMix,
                baseColor.g * (1.0f - purpleMix) + electricPurple.g * purpleMix,
                baseColor.b * (1.0f - purpleMix) + electricPurple.b * purpleMix,
                0.55f + 0.45f * heightRatio
            );

            ComPtr<ID2D1SolidColorBrush> barBrush;
            target_->CreateSolidColorBrush(barColor, &barBrush);
            if (barBrush) {
                D2D1_RECT_F bar = D2D1::RectF(x, barTops[i], x + barWidth, centerY + h * 0.5f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(bar, barWidth * 0.5f, barWidth * 0.5f), barBrush.Get());

                // If bar reached near full height and is purple, add subtle glowing neon core highlight
                if (purpleMix > 0.80f) {
                    ComPtr<ID2D1SolidColorBrush> coreHighlight;
                    target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.40f * (purpleMix - 0.80f) / 0.20f), &coreHighlight);
                    if (coreHighlight) {
                        D2D1_RECT_F coreRect = D2D1::RectF(x + barWidth * 0.25f, barTops[i] + 1.0f,
                                                           x + barWidth * 0.75f, centerY + h * 0.5f - 1.0f);
                        target_->FillRoundedRectangle(D2D1::RoundedRect(coreRect, 1.0f, 1.0f), coreHighlight.Get());
                    }
                }
            }
        }

        // Thunder / Lightning animation when bass is high and bars reach highest height:
        const float bassAmp = barAmps[3];
        const float maxAmp = std::max({ barAmps[0], barAmps[1], barAmps[2], barAmps[3] });
        const bool isThunderActive = (bassAmp >= 0.80f) && (maxAmp >= 0.85f);

        if (isThunderActive) {
            // Thunder bolt centered over the peak bass bar
            const float boltBaseX = barXs[3] + barWidth * 0.5f;
            const float boltBaseY = barTops[3];
            const float boltTopY = boltBaseY - 8.5f;

            // 30Hz high-voltage lightning jitter
            const int frame = static_cast<int>(now * 30.0);
            const float j1 = std::sin(frame * 12.9898f) * 1.4f;
            const float j2 = std::cos(frame * 78.233f) * 1.4f;
            const float j3 = std::sin(frame * 43.123f) * 1.4f;

            // Stylized crackling zigzag lightning bolt:
            D2D1_POINT_2F p0 = D2D1::Point2F(boltBaseX - 1.2f + j1 * 0.6f, boltTopY);
            D2D1_POINT_2F p1 = D2D1::Point2F(boltBaseX + 2.4f + j2, boltTopY + 2.2f);
            D2D1_POINT_2F p2 = D2D1::Point2F(boltBaseX - 1.8f + j3, boltTopY + 4.4f);
            D2D1_POINT_2F p3 = D2D1::Point2F(boltBaseX + 1.8f + j1, boltTopY + 6.6f);
            D2D1_POINT_2F p4 = D2D1::Point2F(boltBaseX + j2 * 0.4f, boltBaseY - 0.5f);

            // 1. Electric Purple Glow Stroke
            ComPtr<ID2D1SolidColorBrush> boltGlowBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(0.78f, 0.16f, 1.0f, 0.85f), &boltGlowBrush);
            if (boltGlowBrush) {
                target_->DrawLine(p0, p1, boltGlowBrush.Get(), 2.8f);
                target_->DrawLine(p1, p2, boltGlowBrush.Get(), 2.8f);
                target_->DrawLine(p2, p3, boltGlowBrush.Get(), 2.8f);
                target_->DrawLine(p3, p4, boltGlowBrush.Get(), 2.8f);

                // Secondary electric arc branching towards center
                D2D1_POINT_2F branch = D2D1::Point2F(p2.x - 3.2f - j2, p2.y - 1.6f + j1);
                target_->DrawLine(p2, branch, boltGlowBrush.Get(), 2.0f);
            }

            // 2. Bright White High-Voltage Core
            ComPtr<ID2D1SolidColorBrush> boltCoreBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f), &boltCoreBrush);
            if (boltCoreBrush) {
                target_->DrawLine(p0, p1, boltCoreBrush.Get(), 1.1f);
                target_->DrawLine(p1, p2, boltCoreBrush.Get(), 1.1f);
                target_->DrawLine(p2, p3, boltCoreBrush.Get(), 1.1f);
                target_->DrawLine(p3, p4, boltCoreBrush.Get(), 1.1f);

                D2D1_POINT_2F branch = D2D1::Point2F(p2.x - 3.2f - j2, p2.y - 1.6f + j1);
                target_->DrawLine(p2, branch, boltCoreBrush.Get(), 0.9f);

                // Small electric sparks dancing at the top of the bolt
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(p0.x + j3 * 1.5f, p0.y - 1.0f), 0.9f, 0.9f), boltCoreBrush.Get());
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(branch.x - 1.0f, branch.y), 0.7f, 0.7f), boltCoreBrush.Get());
            }
        }
    }

    void DrawClipboard(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 40.0f || rect.right - rect.left < 100.0f) return;
        const double now = NowSeconds();
        const float ttl = 2.5f;
        const float remaining = Clamp(static_cast<float>(state.clipboard.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;
        const float cy = (rect.top + rect.bottom) * 0.5f;

        // Left glowing accent rail
        D2D1_RECT_F rail = D2D1::RectF(rect.left + 8.0f, rect.top + 11.0f, rect.left + 11.0f, rect.bottom - 11.0f);
        accentBrush_->SetOpacity(0.85f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(rail, 1.5f, 1.5f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);

        // Circular icon plate
        const float iconSz = (rect.bottom - rect.top) - 18.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 17.0f, cy - iconSz * 0.5f,
                                        rect.left + 17.0f + iconSz, cy + iconSz * 0.5f);
        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &badgeBg);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F((badge.left + badge.right) * 0.5f, cy), iconSz * 0.5f, iconSz * 0.5f), badgeBg.Get());

        if (!state.clipboard.appIcon.bgra.empty()) {
            DrawCircularBitmapPixels(state.clipboard.appIcon,
                                     D2D1::Point2F((badge.left + badge.right) * 0.5f, cy), iconSz * 0.48f,
                                     clipboardIconBitmap_, clipboardIconGeneration_, 0.96f);
        } else {
            // Crisp vector clipboard icon (works on Win10 & Win11)
            const float px = (badge.left + badge.right) * 0.5f;
            const float s = iconSz * 0.25f;
            ComPtr<ID2D1SolidColorBrush> clipBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.90f), &clipBrush);
            target_->DrawRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(px - s * 0.85f, cy - s * 0.9f, px + s * 0.85f, cy + s * 1.1f), 2.5f, 2.5f),
                clipBrush.Get(), 1.4f);
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(px - s * 0.45f, cy - s * 1.15f, px + s * 0.45f, cy - s * 0.65f), 1.5f, 1.5f),
                accentBrush_.Get());
        }

        const float tx = badge.right + 12.0f;
        // Tag pill + source
        const std::wstring tag = state.clipboard.image ? L"IMAGE COPIED" : L"CLIPPED";
        D2D1_RECT_F tagPill = D2D1::RectF(tx, rect.top + 9.0f, tx + 68.0f, rect.top + 23.0f);
        ComPtr<ID2D1SolidColorBrush> pillBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &pillBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(tagPill, 4.0f, 4.0f), pillBg.Get());
        accentBrush_->SetOpacity(0.95f);
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            target_->DrawTextW(tag.c_str(), static_cast<UINT32>(tag.size()),
                               smallTextFormat_.Get(), tagPill, accentBrush_.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
        accentBrush_->SetOpacity(1.0f);

        if (!state.clipboard.appName.empty()) {
            D2D1_RECT_F srcRect = D2D1::RectF(tagPill.right + 8.0f, rect.top + 9.0f, rect.right - 16.0f, rect.top + 24.0f);
            mutedBrush_->SetOpacity(0.60f);
            target_->DrawTextW(state.clipboard.appName.c_str(), static_cast<UINT32>(state.clipboard.appName.size()),
                               smallTextFormat_.Get(), srcRect, mutedBrush_.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
        }

        D2D1_RECT_F textRect = D2D1::RectF(tx, rect.top + 25.0f, rect.right - 16.0f, rect.bottom - 10.0f);
        DrawMarqueeText(state.clipboard.text.empty() ? L"Copied to clipboard" : state.clipboard.text,
                        textRect, textFormat_.Get(), textBrush_.Get(), now, 34.0f);

        // Slim animated decay bar along bottom
        D2D1_RECT_F track = D2D1::RectF(tx, rect.bottom - 6.0f, rect.right - 16.0f, rect.bottom - 4.0f);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &trackBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.0f, 1.0f), trackBrush.Get());
        D2D1_RECT_F fill = D2D1::RectF(track.left, track.top, track.left + (track.right - track.left) * progress, track.bottom);
        accentBrush_->SetOpacity(0.75f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 1.0f, 1.0f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawNotification(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 48.0f || rect.right - rect.left < 120.0f) return;
        const double now = NowSeconds();
        const float ttl = 4.0f;
        const float remaining = Clamp(static_cast<float>(state.notification.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;
        const float cy = (rect.top + rect.bottom) * 0.5f;

        // Subtle vertical accent bar on left edge
        D2D1_RECT_F rail = D2D1::RectF(rect.left + 8.0f, rect.top + 10.0f, rect.left + 11.0f, rect.bottom - 10.0f);
        accentBrush_->SetOpacity(0.90f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(rail, 1.5f, 1.5f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);

        // Circular icon plate with soft accent border
        const float iconSz = (rect.bottom - rect.top) - 18.0f;
        const float iconCx = rect.left + 18.0f + iconSz * 0.5f;
        D2D1_RECT_F badge = D2D1::RectF(iconCx - iconSz * 0.5f, cy - iconSz * 0.5f,
                                        iconCx + iconSz * 0.5f, cy + iconSz * 0.5f);

        if (!state.notification.icon.bgra.empty()) {
            DrawCircularBitmapPixels(state.notification.icon, D2D1::Point2F(iconCx, cy), iconSz * 0.48f,
                                     notificationIconBitmap_, notificationIconGeneration_, 1.0f);

            // Sleek pulsing unread dot
            ComPtr<ID2D1SolidColorBrush> dotBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.27f, 0.23f, 1.0f), &dotBrush);
            const float dotR = 3.8f;
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(badge.right - 3.0f, badge.top + 3.0f), dotR, dotR), dotBrush.Get());
        } else {
            DrawNotificationFallbackIcon(D2D1::Point2F(iconCx, cy), iconSz * 0.46f);
        }

        const float tx = badge.right + 12.0f;
        // App badge header
        D2D1_RECT_F appRect = D2D1::RectF(tx, rect.top + 9.0f, rect.right - 16.0f, rect.top + 24.0f);
        accentBrush_->SetOpacity(0.88f);
        const std::wstring appLabel = state.notification.app.empty() ? L"Notification" : state.notification.app;
        target_->DrawTextW(appLabel.c_str(), static_cast<UINT32>(appLabel.size()),
                           smallTextFormat_.Get(), appRect, accentBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
        accentBrush_->SetOpacity(1.0f);

        // Title with full color emoji support
        D2D1_RECT_F titleRect = D2D1::RectF(tx, rect.top + 24.0f, rect.right - 16.0f, rect.bottom - 10.0f);
        textBrush_->SetOpacity(0.96f);
        DrawMarqueeText(state.notification.title.empty() ? L"New Notification" : state.notification.title,
                        titleRect, textFormat_.Get(), textBrush_.Get(), now, 28.0f);
        textBrush_->SetOpacity(0.90f);

        // Slim progress bar
        D2D1_RECT_F track = D2D1::RectF(tx, rect.bottom - 6.0f, rect.right - 16.0f, rect.bottom - 4.0f);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &trackBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.0f, 1.0f), trackBrush.Get());
        D2D1_RECT_F fill = D2D1::RectF(track.left, track.top,
                                       track.left + (track.right - track.left) * progress, track.bottom);
        accentBrush_->SetOpacity(0.80f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 1.0f, 1.0f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawVolume(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const bool muted = state.volume.muted || state.volume.percent == 0;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float pct = Clamp(state.volume.percent / 100.0f, 0.0f, 1.0f);

        // Circular speaker badge on left (pure vector Direct2D - crisp on Win10 & Win11)
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        const float iconCx = rect.left + 14.0f + badgeSz * 0.5f;
        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.09f), &badgeBg);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(iconCx, cy), badgeSz * 0.5f, badgeSz * 0.5f), badgeBg.Get());

        ComPtr<ID2D1SolidColorBrush> spkBrush;
        target_->CreateSolidColorBrush(muted ? D2D1::ColorF(1.0f, 0.35f, 0.30f, 0.90f) : D2D1::ColorF(1, 1, 1, 0.92f), &spkBrush);
        const float s = badgeSz * 0.22f;
        ComPtr<ID2D1PathGeometry> cone;
        d2dFactory_->CreatePathGeometry(&cone);
        ComPtr<ID2D1GeometrySink> sink;
        if (cone && SUCCEEDED(cone->Open(&sink))) {
            sink->BeginFigure(D2D1::Point2F(iconCx - s * 1.1f, cy - s * 0.45f), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(iconCx - s * 0.45f, cy - s * 0.45f));
            sink->AddLine(D2D1::Point2F(iconCx + s * 0.25f, cy - s * 1.05f));
            sink->AddLine(D2D1::Point2F(iconCx + s * 0.25f, cy + s * 1.05f));
            sink->AddLine(D2D1::Point2F(iconCx - s * 0.45f, cy + s * 0.45f));
            sink->AddLine(D2D1::Point2F(iconCx - s * 1.1f, cy + s * 0.45f));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            target_->FillGeometry(cone.Get(), spkBrush.Get());
        }
        if (muted) {
            target_->DrawLine(D2D1::Point2F(iconCx + s * 0.55f, cy - s * 0.5f),
                              D2D1::Point2F(iconCx + s * 1.25f, cy + s * 0.5f), spkBrush.Get(), 1.6f);
            target_->DrawLine(D2D1::Point2F(iconCx + s * 1.25f, cy - s * 0.5f),
                              D2D1::Point2F(iconCx + s * 0.55f, cy + s * 0.5f), spkBrush.Get(), 1.6f);
        } else {
            if (pct > 0.05f) {
                target_->DrawLine(D2D1::Point2F(iconCx + s * 0.65f, cy - s * 0.45f),
                                  D2D1::Point2F(iconCx + s * 0.65f, cy + s * 0.45f), accentBrush_.Get(), 1.6f);
            }
            if (pct > 0.45f) {
                target_->DrawLine(D2D1::Point2F(iconCx + s * 1.08f, cy - s * 0.80f),
                                  D2D1::Point2F(iconCx + s * 1.08f, cy + s * 0.80f), accentBrush_.Get(), 1.6f);
            }
        }

        // Right-side pill chip for percentage / MUTED
        const float chipW = 46.0f;
        const float chipH = 20.0f;
        D2D1_RECT_F chipRect = D2D1::RectF(rect.right - 12.0f - chipW, cy - chipH * 0.5f,
                                           rect.right - 12.0f, cy + chipH * 0.5f);
        ComPtr<ID2D1SolidColorBrush> chipBg;
        target_->CreateSolidColorBrush(muted ? D2D1::ColorF(1.0f, 0.25f, 0.22f, 0.20f)
                                             : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f), &chipBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(chipRect, chipH * 0.5f, chipH * 0.5f), chipBg.Get());

        wchar_t value[16] = {};
        if (muted) wcscpy_s(value, ARRAYSIZE(value), L"MUTE");
        else swprintf_s(value, L"%d%%", state.volume.percent);
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            textBrush_->SetOpacity(0.95f);
            target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), smallTextFormat_.Get(),
                               chipRect, textBrush_.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        // Center volume slider bar + label
        const float barLeft = iconCx + badgeSz * 0.5f + 12.0f;
        const float barRight = chipRect.left - 12.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(barLeft, cy - 17.0f, barRight, cy - 2.0f);
        mutedBrush_->SetOpacity(0.60f);
        target_->DrawTextW(L"VOLUME", 6, smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));

        D2D1_RECT_F track = D2D1::RectF(barLeft, cy + 4.0f, barRight, cy + 10.0f);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.10f), &trackBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 3.0f, 3.0f), trackBrush.Get());

        const float fillEnd = track.left + (track.right - track.left) * pct;
        D2D1_RECT_F fill = D2D1::RectF(track.left, track.top, std::max(track.left + 4.0f, fillEnd), track.bottom);
        accentBrush_->SetOpacity(muted ? 0.25f : 0.92f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 3.0f, 3.0f), accentBrush_.Get());
        if (!muted && pct > 0.02f) {
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(fillEnd, cy + 7.0f), 4.0f, 4.0f), textBrush_.Get());
        }
        accentBrush_->SetOpacity(1.0f);
        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawCapsLock(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 110.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 14.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 12.0f, cy - badgeSz * 0.5f,
                                        rect.left + 12.0f + badgeSz, cy + badgeSz * 0.5f);

        const wchar_t* glyph = state.capsLock.isNumEvent ? L"1" : L"A";
        const std::wstring label = state.capsLock.isNumEvent ? L"Num Lock" : L"Caps Lock";
        const bool isOn = state.capsLock.isNumEvent ? state.capsLock.numOn : state.capsLock.capsOn;

        // Tactile keycap with glowing top highlight
        ComPtr<ID2D1SolidColorBrush> keyBg;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.18f) : D2D1::ColorF(1, 1, 1, 0.08f), &keyBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, 8.0f, 8.0f), keyBg.Get());

        ComPtr<ID2D1SolidColorBrush> keyBorder;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.65f) : D2D1::ColorF(1, 1, 1, 0.16f), &keyBorder);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(badge, 8.0f, 8.0f), keyBorder.Get(), 1.2f);

        textBrush_->SetOpacity(0.96f);
        target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), timeFormat_.Get(), badge,
                           textBrush_.Get(), (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));

        // Status pill on right (ON green pill vs OFF muted pill)
        const float pillW = 38.0f;
        const float pillH = 20.0f;
        D2D1_RECT_F statusPill = D2D1::RectF(rect.right - 12.0f - pillW, cy - pillH * 0.5f,
                                             rect.right - 12.0f, cy + pillH * 0.5f);
        ComPtr<ID2D1SolidColorBrush> pillBg;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.90f)
                                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f), &pillBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(statusPill, pillH * 0.5f, pillH * 0.5f), pillBg.Get());

        ComPtr<ID2D1SolidColorBrush> pillFg;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.03f, 0.05f, 0.04f, 1.0f)
                                            : D2D1::ColorF(0.85f, 0.85f, 0.88f, 0.85f), &pillFg);
        const std::wstring status = isOn ? L"ON" : L"OFF";
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), smallTextFormat_.Get(),
                               statusPill, pillFg.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 12.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 10.0f, statusPill.left - 8.0f, cy + 10.0f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           textFormat_.Get(), labelRect, textBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
        textBrush_->SetOpacity(0.90f);
    }

    void DrawDevice(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 100.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const bool connected = (state.device.eventType == DeviceEventType::Connected);

        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        const float cx = rect.left + 14.0f + badgeSz * 0.5f;
        D2D1_RECT_F badge = D2D1::RectF(cx - badgeSz * 0.5f, cy - badgeSz * 0.5f,
                                        cx + badgeSz * 0.5f, cy + badgeSz * 0.5f);

        // Glowing colored status ring
        ComPtr<ID2D1SolidColorBrush> ringBg;
        target_->CreateSolidColorBrush(connected ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.16f)
                                                 : D2D1::ColorF(1.0f, 0.27f, 0.22f, 0.16f), &ringBg);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), badgeSz * 0.5f, badgeSz * 0.5f), ringBg.Get());
        ComPtr<ID2D1SolidColorBrush> ringBorder;
        target_->CreateSolidColorBrush(connected ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.70f)
                                                 : D2D1::ColorF(1.0f, 0.27f, 0.22f, 0.70f), &ringBorder);
        target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), badgeSz * 0.5f, badgeSz * 0.5f), ringBorder.Get(), 1.2f);

        // Minimal plug glyph
        const float ps = badgeSz * 0.24f;
        ComPtr<ID2D1SolidColorBrush> iconBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.92f), &iconBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - ps * 0.45f, cy - ps * 0.7f, cx + ps * 0.45f, cy + ps * 0.65f), 2.0f, 2.0f), iconBrush.Get());
        target_->FillRectangle(D2D1::RectF(cx - ps * 0.35f, cy - ps * 1.15f, cx - ps * 0.12f, cy - ps * 0.7f), iconBrush.Get());
        target_->FillRectangle(D2D1::RectF(cx + ps * 0.12f, cy - ps * 1.15f, cx + ps * 0.35f, cy - ps * 0.7f), iconBrush.Get());

        // Right-aligned status pill
        const float pillW = 68.0f;
        const float pillH = 20.0f;
        D2D1_RECT_F statusPill = D2D1::RectF(rect.right - 12.0f - pillW, cy - pillH * 0.5f,
                                             rect.right - 12.0f, cy + pillH * 0.5f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(statusPill, pillH * 0.5f, pillH * 0.5f), ringBg.Get());
        const std::wstring statusText = connected ? L"PAIRED" : L"REMOVED";
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(statusText.c_str(), static_cast<UINT32>(statusText.size()),
                               smallTextFormat_.Get(), statusPill, ringBorder.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 12.0f;
        const std::wstring& name = state.device.deviceName.empty()
            ? (state.device.isBluetoothLike ? std::wstring(L"Bluetooth") : std::wstring(L"USB Device"))
            : state.device.deviceName;
        D2D1_RECT_F nameRect = D2D1::RectF(tx, cy - 10.0f, statusPill.left - 8.0f, cy + 10.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(name.c_str(), static_cast<UINT32>(name.size()),
                           textFormat_.Get(), nameRect, textBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
        textBrush_->SetOpacity(0.90f);
    }

    void DrawNotificationFallbackIcon(D2D1_POINT_2F center, float radius) {
        ComPtr<ID2D1SolidColorBrush> bg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f * settingsOpacity_), &bg);
        target_->FillEllipse(D2D1::Ellipse(center, radius, radius), bg.Get());

        accentBrush_->SetOpacity(0.92f);
        ComPtr<ID2D1PathGeometry> bellGeom;
        d2dFactory_->CreatePathGeometry(&bellGeom);
        ComPtr<ID2D1GeometrySink> sink;
        if (SUCCEEDED(bellGeom->Open(&sink))) {
            const float r = radius * 0.72f;
            sink->BeginFigure(D2D1::Point2F(center.x - r * 0.15f, center.y - r * 0.7f), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddBezier(D2D1::BezierSegment(
                D2D1::Point2F(center.x - r * 0.4f, center.y - r * 0.7f),
                D2D1::Point2F(center.x - r * 0.5f, center.y - r * 0.2f),
                D2D1::Point2F(center.x - r * 0.55f, center.y + r * 0.2f)
            ));
            sink->AddBezier(D2D1::BezierSegment(
                D2D1::Point2F(center.x - r * 0.6f, center.y + r * 0.45f),
                D2D1::Point2F(center.x - r * 0.85f, center.y + r * 0.55f),
                D2D1::Point2F(center.x - r * 0.85f, center.y + r * 0.6f)
            ));
            sink->AddLine(D2D1::Point2F(center.x + r * 0.85f, center.y + r * 0.6f));
            sink->AddBezier(D2D1::BezierSegment(
                D2D1::Point2F(center.x + r * 0.85f, center.y + r * 0.55f),
                D2D1::Point2F(center.x + r * 0.6f, center.y + r * 0.45f),
                D2D1::Point2F(center.x + r * 0.55f, center.y + r * 0.2f)
            ));
            sink->AddBezier(D2D1::BezierSegment(
                D2D1::Point2F(center.x + r * 0.5f, center.y - r * 0.2f),
                D2D1::Point2F(center.x + r * 0.4f, center.y - r * 0.7f),
                D2D1::Point2F(center.x + r * 0.15f, center.y - r * 0.7f)
            ));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();

            target_->FillGeometry(bellGeom.Get(), accentBrush_.Get());
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y + r * 0.7f), r * 0.22f, r * 0.22f), accentBrush_.Get());
        }
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawBattery(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        const float cx = rect.left + 14.0f + badgeSz * 0.5f;
        D2D1_RECT_F badge = D2D1::RectF(cx - badgeSz * 0.5f, cy - badgeSz * 0.5f,
                                        cx + badgeSz * 0.5f, cy + badgeSz * 0.5f);

        D2D1_COLOR_F toneColor = state.battery.low
            ? D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f)
            : (state.battery.charging ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
                                      : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.90f));
        ComPtr<ID2D1SolidColorBrush> toneBrush;
        target_->CreateSolidColorBrush(toneColor, &toneBrush);

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(toneColor.r, toneColor.g, toneColor.b, 0.14f), &badgeBg);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), badgeSz * 0.5f, badgeSz * 0.5f), badgeBg.Get());

        // Compact vector battery inside circular plate
        const float bw = badgeSz * 0.50f;
        const float bh = badgeSz * 0.32f;
        D2D1_RECT_F batRect = D2D1::RectF(cx - bw * 0.5f - 1.0f, cy - bh * 0.5f, cx + bw * 0.5f - 1.0f, cy + bh * 0.5f);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(batRect, 2.0f, 2.0f), toneBrush.Get(), 1.3f);
        target_->FillRectangle(D2D1::RectF(batRect.right, cy - 2.5f, batRect.right + 2.0f, cy + 2.5f), toneBrush.Get());

        const float pct = Clamp(state.battery.percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F fillRect = D2D1::RectF(batRect.left + 2.0f, batRect.top + 2.0f,
                                           batRect.left + 2.0f + (bw - 4.0f) * pct, batRect.bottom - 2.0f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, 1.0f, 1.0f), toneBrush.Get());

        // Right-aligned percentage chip
        const float chipW = 48.0f;
        const float chipH = 22.0f;
        D2D1_RECT_F chipRect = D2D1::RectF(rect.right - 12.0f - chipW, cy - chipH * 0.5f,
                                           rect.right - 12.0f, cy + chipH * 0.5f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(chipRect, chipH * 0.5f, chipH * 0.5f), badgeBg.Get());

        wchar_t pctBuf[16] = {};
        swprintf_s(pctBuf, L"%d%%", state.battery.percent);
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(pctBuf, static_cast<UINT32>(wcslen(pctBuf)), smallTextFormat_.Get(),
                               chipRect, toneBrush.Get(),
                               (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 12.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 17.0f, chipRect.left - 8.0f, cy - 1.0f);
        std::wstring label = state.battery.low ? L"LOW BATTERY" : (state.battery.charging ? L"CHARGING" : L"BATTERY");
        mutedBrush_->SetOpacity(0.65f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));

        wchar_t subBuf[96] = {};
        if (state.battery.secondsRemaining != BATTERY_LIFE_UNKNOWN && !state.battery.charging) {
            const DWORD minutes = state.battery.secondsRemaining / 60;
            swprintf_s(subBuf, ARRAYSIZE(subBuf), L"%luh %02lum remaining", minutes / 60, minutes % 60);
        } else {
            wcscpy_s(subBuf, ARRAYSIZE(subBuf), state.battery.charging ? L"Power Connected" : L"On Battery");
        }
        D2D1_RECT_F subRect = D2D1::RectF(tx, cy - 1.0f, chipRect.left - 8.0f, cy + 17.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(subBuf, static_cast<UINT32>(wcslen(subBuf)), textFormat_.Get(),
                           subRect, textBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));
        textBrush_->SetOpacity(0.90f);
    }

    void DrawProgress(const SharedState& state, D2D1_RECT_F rect) {
        const float cy = (rect.top + rect.bottom) * 0.5f;
        wchar_t buffer[64] = {};
        swprintf_s(buffer, L"Transfer  •  %d%%", state.progress.percent);
        target_->DrawTextW(buffer, static_cast<UINT32>(wcslen(buffer)), smallTextFormat_.Get(),
                           D2D1::RectF(rect.left + 18.0f, cy - 15.0f, rect.right - 18.0f, cy),
                           textBrush_.Get(),
                           (D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT));

        D2D1_RECT_F track = D2D1::RectF(rect.left + 18.0f, cy + 5.0f, rect.right - 18.0f, cy + 10.0f);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.10f), &trackBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 2.5f, 2.5f), trackBrush.Get());
        const float pct = Clamp(state.progress.percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F fill = D2D1::RectF(track.left, track.top, track.left + (track.right - track.left) * pct, track.bottom);
        accentBrush_->SetOpacity(0.90f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 2.5f, 2.5f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawProgressRing(D2D1_RECT_F rect, int percent) {
        ComPtr<ID2D1PathGeometry> geometry;
        d2dFactory_->CreatePathGeometry(&geometry);
        ComPtr<ID2D1GeometrySink> sink;
        geometry->Open(&sink);

        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float rx = (rect.right - rect.left) * 0.5f + 6.0f;
        const float ry = (rect.bottom - rect.top) * 0.5f + 6.0f;
        const float start = -3.14159265f * 0.5f;
        const float sweep = 2.0f * 3.14159265f * Clamp(percent / 100.0f, 0.0f, 1.0f);
        const int segments = std::max(2, static_cast<int>(48 * percent / 100.0f));

        auto pointAt = [&](float a) {
            return D2D1::Point2F(cx + std::cos(a) * rx, cy + std::sin(a) * ry);
        };

        sink->BeginFigure(pointAt(start), D2D1_FIGURE_BEGIN_HOLLOW);
        for (int i = 1; i <= segments; ++i) {
            const float a = start + sweep * i / segments;
            sink->AddLine(pointAt(a));
        }
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();

        accentBrush_->SetOpacity(0.92f);
        target_->DrawGeometry(geometry.Get(), accentBrush_.Get(), 3.0f);
        accentBrush_->SetOpacity(1.0f);
    }

    HWND hwnd_ = nullptr;
    HDC memDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBitmap_ = nullptr;
    int bitmapWidth_ = 0;
    int bitmapHeight_ = 0;

    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    ComPtr<IDWriteTextFormat> textFormat_;
    ComPtr<IDWriteTextFormat> smallTextFormat_;
    ComPtr<IDWriteTextFormat> boldTextFormat_;
    ComPtr<IDWriteTextFormat> hugeTextFormat_;
    ComPtr<IDWriteTextFormat> clockFormat_;
    ComPtr<IDWriteTextFormat> timeFormat_;
    ComPtr<IDWriteTextFormat> iconFormat_;
    ComPtr<ID2D1SolidColorBrush> accentBrush_;
    ComPtr<ID2D1SolidColorBrush> redBrush_;
    ComPtr<ID2D1SolidColorBrush> textBrush_;
    ComPtr<ID2D1SolidColorBrush> mutedBrush_;
    ComPtr<ID2D1SolidColorBrush> tintBrush_;
    ComPtr<ID2D1SolidColorBrush> shadowBrush_;
    ComPtr<ID2D1Bitmap> artBitmap_;
    ComPtr<ID2D1Bitmap> notificationIconBitmap_;
    ComPtr<ID2D1Bitmap> mediaSourceIconBitmap_;
    ComPtr<ID2D1Bitmap> clipboardIconBitmap_;
    uint64_t artGeneration_ = 0;
    uint64_t notificationIconGeneration_ = 0;
    uint64_t mediaSourceIconGeneration_ = 0;
    uint64_t clipboardIconGeneration_ = 0;
    float settingsOpacity_ = 0.96f;
    D2D1_COLOR_F islandBgColor_ = D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f);
};

Activity ActivityForKind(IslandKind kind, const Settings& settings, const SharedState& state) {
    Activity activity;
    activity.kind = kind;

    switch (kind) {
        case IslandKind::Media:
            activity.width = 418.0f;
            activity.height = 40.0f;
            break;
        case IslandKind::Progress:
            activity.width = 230.0f;
            activity.height = 48.0f;
            break;
        case IslandKind::Clipboard:
            activity.width = 340.0f;
            activity.height = 56.0f;
            break;
        case IslandKind::Notification:
            activity.width = 360.0f;
            activity.height = 58.0f;
            break;
        case IslandKind::Volume:
            activity.width = 300.0f;
            activity.height = 54.0f;
            break;
        case IslandKind::BatteryLow:
            activity.width = 290.0f;
            activity.height = 52.0f;
            break;
        case IslandKind::CapsLock:
            activity.width = 180.0f;
            activity.height = 42.0f;
            break;
        case IslandKind::Device:
            activity.width = 240.0f;
            activity.height = 50.0f;
            break;
        case IslandKind::Idle:
        default:
            if (settings.autoHideIdleSeconds == -1 && !g_stopwatchRunning && !state.system.micActive && !state.system.cameraActive) {
                activity.width = 0.0f;
                activity.height = 0.0f;
            } else {
                activity.width = (state.system.micActive || state.system.cameraActive) ? 210.0f : 190.0f;
                activity.height = 36.0f;
            }
            break;
    }

    if (activity.width > 0.0f) activity.width += 30.0f;
    activity.width *= settings.sizeScale;
    activity.height *= settings.sizeScale;
    return activity;
}

std::vector<IslandKind> ChooseActivities(const SharedState& state, const Settings& settings, double now) {
    std::vector<IslandKind> activities;

    if (state.clipboard.active && now < state.clipboard.expiresAt) {
        activities.push_back(IslandKind::Clipboard);
    }
    if (state.capsLock.active && now < state.capsLock.expiresAt) {
        activities.push_back(IslandKind::CapsLock);
    }
    if (state.device.active && now < state.device.expiresAt) {
        activities.push_back(IslandKind::Device);
    }
    if (state.volume.active && now < state.volume.expiresAt) {
        activities.push_back(IslandKind::Volume);
    }
    if (state.notification.active && now < state.notification.expiresAt) {
        activities.push_back(IslandKind::Notification);
    }
    if (settings.battery && state.battery.active && now < state.battery.expiresAt) {
        activities.push_back(IslandKind::BatteryLow);
    }
    if (settings.progress && state.progress.active) {
        activities.push_back(IslandKind::Progress);
    }
    if (settings.media && state.media.available) {
        activities.push_back(IslandKind::Media);
    }

    if (activities.empty()) {
        activities.push_back(IslandKind::Idle);
    }

    return activities;
}

bool IsCursorOccludedAboveWindow(HWND hwnd, POINT cursor) {
    for (HWND w = GetWindow(hwnd, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
        if (!IsWindowVisible(w) || IsIconic(w)) continue;
        BOOL cloaked = FALSE;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) {
            continue;
        }
        RECT wr = {};
        if (GetWindowRect(w, &wr) && PtInRect(&wr, cursor)) {
            LONG exStyle = GetWindowLongW(w, GWL_EXSTYLE);
            if (!(exStyle & WS_EX_TRANSPARENT)) {
                return true;
            }
        }
    }
    return false;
}

bool IsPointInPill(float px, float py, D2D1_RECT_F rect, float radius) {
    if (px < rect.left || px > rect.right || py < rect.top || py > rect.bottom) {
        return false;
    }
    const float maxR = std::min((rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f);
    radius = std::clamp(radius, 0.0f, maxR);
    if (radius <= 0.001f) {
        return true;
    }
    if (px >= rect.left + radius && px <= rect.right - radius) {
        return true;
    }
    if (py >= rect.top + radius && py <= rect.bottom - radius) {
        return true;
    }
    const float cx = (px < rect.left + radius) ? (rect.left + radius) : (rect.right - radius);
    const float cy = (py < rect.top + radius) ? (rect.top + radius) : (rect.bottom - radius);
    const float dx = px - cx;
    const float dy = py - cy;
    return (dx * dx + dy * dy) <= (radius * radius);
}

bool IsCursorInVisiblePill(POINT cursor, const RECT& windowRect, float width, float height, float nudge,
                           const Settings& settings, const Activity& primary,
                           const std::optional<Activity>& secondary) {
    if (width < 4.0f || height < 4.0f) {
        return false;
    }

    const float localX = static_cast<float>(cursor.x - windowRect.left);
    const float localY = static_cast<float>(cursor.y - windowRect.top);

    const float top = kRenderPadY + nudge;
    const float left = kRenderPadX;
    const float scale = (g_isHovered.load() || Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0) ? 1.025f : 1.0f;

    if (secondary) {
        const float gap = 12.0f * settings.sizeScale;
        const float maxH = std::max(primary.height, secondary->height);
        const float pTop = top + (maxH - primary.height) * 0.5f;
        const float sTop = top + (maxH - secondary->height) * 0.5f;

        D2D1_RECT_F pRect = D2D1::RectF(left, pTop, left + primary.width, pTop + primary.height);
        const float pcx = (pRect.left + pRect.right) * 0.5f;
        const float pcy = (pRect.top + pRect.bottom) * 0.5f;
        const float pw = (pRect.right - pRect.left) * scale;
        const float ph = (pRect.bottom - pRect.top) * scale;
        pRect = D2D1::RectF(pcx - pw * 0.5f, pcy - ph * 0.5f, pcx + pw * 0.5f, pcy + ph * 0.5f);

        float pRadius = settings.w11Style ? 8.0f * settings.sizeScale : (pRect.bottom - pRect.top) * 0.5f;
        if (!settings.w11Style) pRadius = std::min(pRadius, 44.0f * settings.sizeScale);

        if (IsPointInPill(localX, localY, pRect, pRadius)) {
            return true;
        }

        D2D1_RECT_F sRect = D2D1::RectF(left + primary.width + gap, sTop,
                                       left + primary.width + gap + secondary->width,
                                       sTop + secondary->height);
        const float scx = (sRect.left + sRect.right) * 0.5f;
        const float scy = (sRect.top + sRect.bottom) * 0.5f;
        const float sw = (sRect.right - sRect.left) * scale;
        const float sh = (sRect.bottom - sRect.top) * scale;
        sRect = D2D1::RectF(scx - sw * 0.5f, scy - sh * 0.5f, scx + sw * 0.5f, scy + sh * 0.5f);

        float sRadius = settings.w11Style ? 8.0f * settings.sizeScale : (sRect.bottom - sRect.top) * 0.5f;
        if (!settings.w11Style) sRadius = std::min(sRadius, 44.0f * settings.sizeScale);

        return IsPointInPill(localX, localY, sRect, sRadius);
    } else {
        D2D1_RECT_F rect = D2D1::RectF(left, top, left + width, top + height);
        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float w = (rect.right - rect.left) * scale;
        const float h = (rect.bottom - rect.top) * scale;
        rect = D2D1::RectF(cx - w * 0.5f, cy - h * 0.5f, cx + w * 0.5f, cy + h * 0.5f);

        float radius = settings.w11Style ? 8.0f * settings.sizeScale : (rect.bottom - rect.top) * 0.5f;
        if (!settings.w11Style) radius = std::min(radius, 44.0f * settings.sizeScale);

        return IsPointInPill(localX, localY, rect, radius);
    }
}

constexpr UINT WM_APP_CAPSLOCK = WM_APP + 0x444;
HHOOK g_keyboardHook = nullptr;
HANDLE g_keyboardThread = nullptr;
DWORD g_keyboardThreadId = 0;

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
            auto* kbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
            if (kbd->vkCode == VK_CAPITAL || kbd->vkCode == VK_NUMLOCK) {
                PostMessageW(g_hwnd, WM_APP_CAPSLOCK, kbd->vkCode, 0);
            }
        }
    }
    return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}

DWORD WINAPI KeyboardThreadProc(void*) {
    g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_keyboardHook) {
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
    return 0;
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            AddClipboardFormatListener(hwnd);
            RegisterShellHookWindow(hwnd);
            return 0;

        case WM_DESTROY:
            RemoveClipboardFormatListener(hwnd);
            DeregisterShellHookWindow(hwnd);
            return 0;

        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                g_clickExpanded = false;
                g_isScrubbing = false;
                g_pressedMediaButton = -1;
                g_waveformPressed = false;
                g_eyePressed = false;
                g_stopwatchPressed = false;
                g_layoutDirty = true;
            }
            return 0;

        case WM_MEASUREITEM: {
            auto* mis = reinterpret_cast<MEASUREITEMSTRUCT*>(lParam);
            if (mis && mis->CtlType == ODT_MENU) {
                auto* item = reinterpret_cast<const DarkMenuItem*>(mis->itemData);
                if (item && item->separator) {
                    mis->itemWidth = 180;
                    mis->itemHeight = 9;
                } else {
                    HDC hdc = GetDC(hwnd);
                    HFONT font = CreateFontW(-13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
                    HFONT oldFont = font ? static_cast<HFONT>(SelectObject(hdc, font)) : nullptr;
                    SIZE sz = {150, 20};
                    if (item && !item->text.empty()) {
                        GetTextExtentPoint32W(hdc, item->text.c_str(), static_cast<int>(item->text.size()), &sz);
                    }
                    if (oldFont) SelectObject(hdc, oldFont);
                    if (font) DeleteObject(font);
                    ReleaseDC(hwnd, hdc);
                    mis->itemWidth = static_cast<UINT>(sz.cx + 46);
                    mis->itemHeight = 28;
                }
                return TRUE;
            }
            break;
        }

        case WM_DRAWITEM: {
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            if (dis && dis->CtlType == ODT_MENU) {
                auto* item = reinterpret_cast<const DarkMenuItem*>(dis->itemData);
                RECT rc = dis->rcItem;
                HBRUSH bg = CreateSolidBrush(RGB(10, 10, 12));
                FillRect(dis->hDC, &rc, bg);
                DeleteObject(bg);

                if (!item || item->separator) {
                    RECT lineRc = {rc.left + 10, (rc.top + rc.bottom) / 2, rc.right - 10, (rc.top + rc.bottom) / 2 + 1};
                    HBRUSH sep = CreateSolidBrush(RGB(42, 42, 48));
                    FillRect(dis->hDC, &lineRc, sep);
                    DeleteObject(sep);
                    return TRUE;
                }

                const bool selected = (dis->itemState & ODS_SELECTED) != 0;
                if (selected) {
                    RECT hiRc = {rc.left + 4, rc.top + 2, rc.right - 4, rc.bottom - 2};
                    HBRUSH hiBrush = CreateSolidBrush(RGB(34, 34, 42));
                    HPEN hiPen = CreatePen(PS_SOLID, 1, RGB(58, 58, 70));
                    HGDIOBJ oldB = SelectObject(dis->hDC, hiBrush);
                    HGDIOBJ oldP = SelectObject(dis->hDC, hiPen);
                    RoundRect(dis->hDC, hiRc.left, hiRc.top, hiRc.right, hiRc.bottom, 6, 6);
                    SelectObject(dis->hDC, oldB);
                    SelectObject(dis->hDC, oldP);
                    DeleteObject(hiBrush);
                    DeleteObject(hiPen);
                }

                SetBkMode(dis->hDC, TRANSPARENT);
                HFONT font = CreateFontW(-13, 0, 0, 0, selected ? FW_SEMIBOLD : FW_NORMAL, FALSE, FALSE, FALSE,
                                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                         CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
                HFONT oldFont = font ? static_cast<HFONT>(SelectObject(dis->hDC, font)) : nullptr;

                if (item->checked) {
                    SetTextColor(dis->hDC, RGB(120, 210, 255));
                    RECT chkRc = {rc.left + 8, rc.top, rc.left + 26, rc.bottom};
                    DrawTextW(dis->hDC, L"✓", 1, &chkRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                }

                SetTextColor(dis->hDC, selected ? RGB(255, 255, 255) : RGB(232, 232, 238));
                RECT txtRc = {rc.left + 28, rc.top, rc.right - 12, rc.bottom};
                DrawTextW(dis->hDC, item->text.c_str(), static_cast<int>(item->text.size()),
                          &txtRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

                if (oldFont) SelectObject(dis->hDC, oldFont);
                if (font) DeleteObject(font);
                return TRUE;
            }
            break;
        }

        case WM_APP_CAPSLOCK: {
            bool isNum = (wParam == VK_NUMLOCK);
            bool capsOn = (GetKeyState(VK_CAPITAL) & 0x0001) != 0;
            bool numOn = (GetKeyState(VK_NUMLOCK) & 0x0001) != 0;
            {
                std::lock_guard lock(g_stateMutex);
                g_state.capsLock.active = true;
                g_state.capsLock.capsOn = capsOn;
                g_state.capsLock.numOn = numOn;
                g_state.capsLock.isNumEvent = isNum;
                g_state.capsLock.expiresAt = NowSeconds() + 2.5;
            }
            TriggerNudge();
            return 0;
        }

        case WM_DEVICECHANGE: {
            // DBT_DEVICEARRIVAL = 0x8000, DBT_DEVICEREMOVECOMPLETE = 0x8004
            if (wParam == 0x8000 || wParam == 0x8004) {
                bool arrived = (wParam == 0x8000);
                std::wstring devName;
                bool isBt = false;

                if (lParam) {
                    auto* hdr = reinterpret_cast<DEV_BROADCAST_HDR*>(lParam);
                    if (hdr->dbch_devicetype == DBT_DEVTYP_VOLUME) {
                        devName = L"USB Drive";
                    } else if (hdr->dbch_devicetype == DBT_DEVTYP_PORT) {
                        devName = L"COM Device";
                    } else {
                        // Generic/Bluetooth OEM
                        isBt = true;
                        devName = L"Bluetooth Device";
                    }
                }

                {
                    std::lock_guard lock(g_stateMutex);
                    g_state.device.active = true;
                    g_state.device.eventType = arrived ? DeviceEventType::Connected
                                                       : DeviceEventType::Disconnected;
                    g_state.device.deviceName = devName;
                    g_state.device.isBluetoothLike = isBt;
                    g_state.device.expiresAt = NowSeconds() + 3.0;
                }
                TriggerNudge();
            }
            return 0;
        }

        case WM_CLIPBOARDUPDATE:
            if (g_settings.clipboard) {
                CaptureClipboard(hwnd);
            }
            return 0;



        case WM_APP_LAYOUT_CHANGED:
            g_layoutDirty = true;
            return 0;

        case WM_NCHITTEST: {
            POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            RECT winRect = {};
            GetWindowRect(hwnd, &winRect);
            float w = g_currentPillWidth.load();
            float h = g_currentPillHeight.load();
            float nudge = g_currentPillNudge.load();
            if (w >= 4.0f && h >= 4.0f) {
                float localX = static_cast<float>(pt.x - winRect.left);
                float localY = static_cast<float>(pt.y - winRect.top);
                const float scale = (g_isHovered.load() || Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0) ? 1.025f : 1.0f;
                D2D1_RECT_F rect = D2D1::RectF(kRenderPadX, kRenderPadY + nudge, kRenderPadX + w, kRenderPadY + nudge + h);
                const float cx = (rect.left + rect.right) * 0.5f;
                const float cy = (rect.top + rect.bottom) * 0.5f;
                const float rw = (rect.right - rect.left) * scale;
                const float rh = (rect.bottom - rect.top) * scale;
                rect = D2D1::RectF(cx - rw * 0.5f, cy - rh * 0.5f, cx + rw * 0.5f, cy + rh * 0.5f);
                float radius = g_settings.w11Style ? 8.0f * g_settings.sizeScale : (rect.bottom - rect.top) * 0.5f;
                if (!g_settings.w11Style) radius = std::min(radius, 44.0f * g_settings.sizeScale);
                if (IsPointInPill(localX, localY, rect, radius)) {
                    return HTCLIENT;
                }
            }
            return HTTRANSPARENT;
        }

        case WM_LBUTTONDOWN:
            {
                if (EyeHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                    g_eyePressed = true;
                    return 0;
                }
                if (StopwatchHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                    g_stopwatchPressed = true;
                    return 0;
                }
                if (WaveformHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                    g_waveformPressed = true;
                    return 0;
                }
                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);
                
                bool mediaActive = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = g_settings.media && g_state.media.available;
                }

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);
                const float height = static_cast<float>(clientRect.bottom - clientRect.top);
                const float width = static_cast<float>(clientRect.right - clientRect.left);

                const bool isMediaExpanded = (g_currentPillHeight.load() >= 120.0f * g_settings.sizeScale);
                if (mediaActive && isMediaExpanded && (g_idleTab % 2) == 0) {
                    float totalScale = (GetDpiForWindow(hwnd) / 96.0f) * g_settings.sizeScale;
                    float cx = width / 2.0f;
                    float cy = height / 2.0f;
                    
                    float unX = (xPos - cx) / totalScale;
                    float unY = (yPos - cy) / totalScale;

                    // Scrubber timeline hit-test (scrubberY = 22.0f)
                    const float scrubLeft = -205.0f + 24.0f;
                    const float scrubRight = 175.0f - 24.0f;
                    if (unY >= 8.0f && unY <= 34.0f && unX >= scrubLeft - 10.0f && unX <= scrubRight + 10.0f) {
                        int64_t endTicks = 0;
                        {
                            std::lock_guard lock(g_stateMutex);
                            endTicks = g_state.media.endTicks;
                        }
                        if (endTicks > 0) {
                            double dur = endTicks / 10000000.0;
                            const bool hasHours = (dur >= 3600.0);
                            const float elWidth = hasHours ? 50.0f : 40.0f;
                            const float remWidth = hasHours ? 54.0f : 36.0f;
                            const float barLeft = scrubLeft + elWidth + 4.0f;
                            const float barRight = scrubRight - remWidth - 4.0f;
                            float ratio = (unX - barLeft) / (barRight - barLeft);
                            ratio = std::clamp(ratio, 0.0f, 1.0f);
                            g_isScrubbing = true;
                            g_scrubRatio = ratio;
                            SetCapture(hwnd);
                            g_layoutDirty = true;
                            return 0;
                        }
                    }

                    // Media control buttons (use exact transformed button hitboxes)
                    int cmd = MediaButtonHit(static_cast<float>(xPos), static_cast<float>(yPos));
                    if (cmd != -1) {
                        g_pressedMediaButton = cmd;
                        SetCapture(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }
                }
            }
            break;

        case WM_MOUSEMOVE:
            {
                if (g_isScrubbing.load()) {
                    int xPos = GET_X_LPARAM(lParam);
                    RECT clientRect;
                    GetClientRect(hwnd, &clientRect);
                    const float width = static_cast<float>(clientRect.right - clientRect.left);
                    float totalScale = (GetDpiForWindow(hwnd) / 96.0f) * g_settings.sizeScale;
                    float cx = width / 2.0f;
                    float unX = (xPos - cx) / totalScale;

                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        double dur = endTicks / 10000000.0;
                        const bool hasHours = (dur >= 3600.0);
                        const float elWidth = hasHours ? 50.0f : 40.0f;
                        const float remWidth = hasHours ? 54.0f : 36.0f;
                        const float scrubLeft = -205.0f + 24.0f;
                        const float scrubRight = 175.0f - 24.0f;
                        const float barLeft = scrubLeft + elWidth + 4.0f;
                        const float barRight = scrubRight - remWidth - 4.0f;
                        float ratio = (unX - barLeft) / (barRight - barLeft);
                        ratio = std::clamp(ratio, 0.0f, 1.0f);
                        g_scrubRatio = ratio;
                        g_layoutDirty = true;
                    }
                    return 0;
                }
            }
            break;

        case WM_LBUTTONUP:
            {
                if (g_isScrubbing.load()) {
                    g_isScrubbing = false;
                    ReleaseCapture();

                    int xPos = GET_X_LPARAM(lParam);
                    RECT clientRect;
                    GetClientRect(hwnd, &clientRect);
                    const float width = static_cast<float>(clientRect.right - clientRect.left);
                    float totalScale = (GetDpiForWindow(hwnd) / 96.0f) * g_settings.sizeScale;
                    float cx = width / 2.0f;
                    float unX = (xPos - cx) / totalScale;

                    int64_t endTicks = 0;
                    std::wstring currentAumid;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                        currentAumid = g_state.media.sourceAppUserModelId;
                    }
                    if (endTicks > 0) {
                        double dur = endTicks / 10000000.0;
                        const bool hasHours = (dur >= 3600.0);
                        const float elWidth = hasHours ? 50.0f : 40.0f;
                        const float remWidth = hasHours ? 54.0f : 36.0f;
                        const float scrubLeft = -205.0f + 24.0f;
                        const float scrubRight = 175.0f - 24.0f;
                        const float barLeft = scrubLeft + elWidth + 4.0f;
                        const float barRight = scrubRight - remWidth - 4.0f;
                        float ratio = (unX - barLeft) / (barRight - barLeft);
                        ratio = std::clamp(ratio, 0.0f, 1.0f);
                        int64_t seekTicks = static_cast<int64_t>(ratio * endTicks);

                        {
                            std::lock_guard lock(g_stateMutex);
                            g_state.media.positionTicks = seekTicks;
                            g_state.media.lastUpdatedTicks = GetTickCount64();
                        }

                        std::thread([seekTicks, currentAumid]() {
                            winrt::init_apartment(winrt::apartment_type::multi_threaded);
                            try {
                                using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
                                auto manager = Manager::RequestAsync().get();
                                if (manager) {
                                    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession session = nullptr;
                                    auto sessions = manager.GetSessions();
                                    for (uint32_t i = 0; i < sessions.Size(); ++i) {
                                        auto s = sessions.GetAt(i);
                                        if (s && s.SourceAppUserModelId().c_str() == currentAumid) {
                                            session = s;
                                            break;
                                        }
                                    }
                                    if (!session) session = manager.GetCurrentSession();
                                    if (session) {
                                        session.TryChangePlaybackPositionAsync(seekTicks).get();
                                    }
                                }
                            } catch (...) {}
                            if (g_mediaWakeEvent) {
                                SetEvent(g_mediaWakeEvent);
                            }
                        }).detach();
                    }
                    g_layoutDirty = true;
                    return 0;
                }
                if (g_eyePressed) {
                    g_eyePressed = false;
                    if (EyeHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                        Wh_SetIntValue(L"EyeAlwaysOnTop", IsAlwaysOnTopEnabled() ? 0 : 1);
                        g_layoutDirty = true;
                    }
                    return 0;
                }
                if (g_stopwatchResetClick) {
                    g_stopwatchResetClick = false;
                    return 0; // Consume the second release: reset must remain paused.
                }
                if (g_stopwatchPressed) {
                    g_stopwatchPressed = false;
                    const int x = GET_X_LPARAM(lParam), y = GET_Y_LPARAM(lParam);
                    if (StopwatchHit(x, y)) {
                        const ULONGLONG clickTime = GetTickCount64();
                        if (g_stopwatchLastClick && clickTime - g_stopwatchLastClick <= GetDoubleClickTime() &&
                            abs(x - g_stopwatchLastPoint.x) <= GetSystemMetrics(SM_CXDOUBLECLK) &&
                            abs(y - g_stopwatchLastPoint.y) <= GetSystemMetrics(SM_CYDOUBLECLK)) {
                            ResetStopwatch();
                            g_stopwatchLastClick = 0;
                            g_layoutDirty = true;
                        } else {
                            ToggleStopwatch();
                            g_stopwatchLastClick = clickTime;
                            g_stopwatchLastPoint = {x, y};
                        }
                    }
                    return 0;
                }
                if (g_waveformPressed) {
                    g_waveformPressed = false;
                    if (WaveformHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                        TriggerMediaSessionCommand(1);
                    }
                    return 0;
                }
                if (g_pressedMediaButton.load() != -1) {
                    g_pressedMediaButton = -1;
                    ReleaseCapture();
                    g_layoutDirty = true;
                }

                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);
                
                bool expanded = Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0 || g_clickExpanded.load();
                if (!g_settings.expandOnHover && !expanded) {
                    g_clickExpanded = true;
                    g_layoutDirty = true;
                    return 0; // consumed click to expand
                }
                
                bool mediaActive = false;
                std::vector<IslandKind> kinds;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = g_settings.media && g_state.media.available;
                    kinds = ChooseActivities(g_state, g_settings, NowSeconds());
                }

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);
                const float height = static_cast<float>(clientRect.bottom - clientRect.top);
                const float width = static_cast<float>(clientRect.right - clientRect.left);

                const bool isMediaExpanded = (g_currentPillHeight.load() >= 120.0f * g_settings.sizeScale);
                if (mediaActive && isMediaExpanded && (g_idleTab % 2) == 0) {
                    float totalScale = (GetDpiForWindow(hwnd) / 96.0f) * g_settings.sizeScale;
                    float cx = width / 2.0f;
                    float cy = height / 2.0f;
                    
                    float unX = (xPos - cx) / totalScale;
                    float unY = (yPos - cy) / totalScale;

                    // Fallback scrubber click on release
                    const float scrubLeft = -205.0f + 24.0f;
                    const float scrubRight = 175.0f - 24.0f;
                    if (unY >= 8.0f && unY <= 34.0f && unX >= scrubLeft - 10.0f && unX <= scrubRight + 10.0f) {
                        int64_t endTicks = 0;
                        std::wstring currentAumid;
                        {
                            std::lock_guard lock(g_stateMutex);
                            endTicks = g_state.media.endTicks;
                            currentAumid = g_state.media.sourceAppUserModelId;
                        }
                        if (endTicks > 0) {
                            double dur = endTicks / 10000000.0;
                            const bool hasHours = (dur >= 3600.0);
                            const float elWidth = hasHours ? 50.0f : 40.0f;
                            const float remWidth = hasHours ? 54.0f : 36.0f;
                            const float barLeft = scrubLeft + elWidth + 4.0f;
                            const float barRight = scrubRight - remWidth - 4.0f;
                            float ratio = (unX - barLeft) / (barRight - barLeft);
                            ratio = std::clamp(ratio, 0.0f, 1.0f);
                            int64_t seekTicks = static_cast<int64_t>(ratio * endTicks);

                            {
                                std::lock_guard lock(g_stateMutex);
                                g_state.media.positionTicks = seekTicks;
                                g_state.media.lastUpdatedTicks = GetTickCount64();
                            }

                            std::thread([seekTicks, currentAumid]() {
                                winrt::init_apartment(winrt::apartment_type::multi_threaded);
                                try {
                                    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
                                    auto manager = Manager::RequestAsync().get();
                                    if (manager) {
                                        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession session = nullptr;
                                        auto sessions = manager.GetSessions();
                                        for (uint32_t i = 0; i < sessions.Size(); ++i) {
                                            auto s = sessions.GetAt(i);
                                            if (s && s.SourceAppUserModelId().c_str() == currentAumid) {
                                                session = s;
                                                break;
                                            }
                                        }
                                        if (!session) session = manager.GetCurrentSession();
                                        if (session) {
                                            session.TryChangePlaybackPositionAsync(seekTicks).get();
                                        }
                                    }
                                } catch (...) {}
                                if (g_mediaWakeEvent) {
                                    SetEvent(g_mediaWakeEvent);
                                }
                            }).detach();
                            g_layoutDirty = true;
                            return 0;
                        }
                    }

                    int cmd = MediaButtonHit(static_cast<float>(xPos), static_cast<float>(yPos));
                    if (cmd != -1) {
                        TriggerMediaSessionCommand(cmd);
                        return 0;
                    }
                }

                if (mediaActive) {
                    if (height > 45.0f && xPos > width - 30.0f) {
                        // Clicked on the right edge scroll area in Media
                        g_idleTab = (g_idleTab + 1) % 2;
                        g_layoutDirty = true;
                    } else if (height <= 45.0f && xPos < (kRenderPadX + 80.0f) * g_settings.sizeScale) {
                        // Clicked on the time portion of the collapsed media pill -> open clock
                        ShellExecuteW(nullptr, L"open", L"ms-clock:", nullptr, nullptr, SW_SHOWNORMAL);
                    } else {
                        OpenRelevantApp();
                    }
                } else {
                    if (!kinds.empty() && kinds[0] == IslandKind::Idle && height > 45.0f) {
                        g_idleTab = 0;
                        g_layoutDirty = true;
                    }
                }
            }
            return 0;

        case WM_MBUTTONUP:
            ToggleEndpointMute();
            return 0;

        case WM_CAPTURECHANGED:
            g_stopwatchPressed = false;
            g_eyePressed = false;
            g_waveformPressed = false;
            g_isScrubbing = false;
            g_pressedMediaButton = -1;
            break;

        case WM_LBUTTONDBLCLK: {
            const int xPos = GET_X_LPARAM(lParam);
            const int yPos = GET_Y_LPARAM(lParam);
            if (EyeHit(static_cast<float>(xPos), static_cast<float>(yPos))) {
                g_eyePressed = true;
                return 0;
            }
            if (WaveformHit(static_cast<float>(xPos), static_cast<float>(yPos))) {
                g_waveformPressed = true;
                return 0;
            }
            if (StopwatchHit(xPos, yPos)) {
                ResetStopwatch();
                g_stopwatchPressed = false;
                g_stopwatchResetClick = true;
                g_stopwatchLastClick = 0;
                g_layoutDirty = true;
                return 0;
            }
            if (g_currentPillHeight.load() >= 120.0f * g_settings.sizeScale) {
                int cmd = MediaButtonHit(static_cast<float>(xPos), static_cast<float>(yPos));
                if (cmd != -1) {
                    g_pressedMediaButton = cmd;
                    SetCapture(hwnd);
                    g_layoutDirty = true;
                    return 0;
                }
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);
            if (EyeHit(static_cast<float>(pt.x), static_cast<float>(pt.y))) {
                int step = static_cast<int>(std::round(-(static_cast<float>(delta) / static_cast<float>(WHEEL_DELTA)) * 5.0f));
                if (step == 0) step = (delta < 0) ? 1 : -1;
                AdjustScreenBrightness(step);
                return 0;
            }
            if (g_currentPillHeight.load() < 90.0f * g_settings.sizeScale) {
                AdjustEndpointVolume(-(static_cast<float>(delta) / static_cast<float>(WHEEL_DELTA)) * 0.02f);
                return 0;
            }

            static ULONGLONG lastScrollTime = 0;
            ULONGLONG now = GetTickCount64();
            if (now - lastScrollTime < 150) return 0; // 150ms debounce
            lastScrollTime = now;

            bool mediaActive = false;
            {
                std::lock_guard lock(g_stateMutex);
                mediaActive = g_settings.media && g_state.media.available;
            }
            int tabCount = mediaActive ? 2 : 1;
            if (delta > 0) {
                if (g_idleTab > 0) g_idleTab--;
            } else if (delta < 0) {
                if (g_idleTab < tabCount - 1) g_idleTab++;
            }
            
            g_layoutDirty = true;
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &pt);
            ShowContextMenu(hwnd, pt);
            return 0;
        }
    }

    if (msg == g_shellHookMessage) {
        if (wParam == HSHELL_WINDOWCREATED) {
            CaptureShellNotification(reinterpret_cast<HWND>(lParam));
        }
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI RenderThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kWindowClass, L"TGIsland", WS_POPUP, 0, 0, 520, 140,
        nullptr, nullptr, wc.hInstance, nullptr);

    if (!hwnd) {
        Wh_Log(L"Failed to create TGIsland overlay window.");
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    g_hwnd = hwnd;
    g_shellHookMessage = RegisterWindowMessageW(L"SHELLHOOK");
    EnableBlurBehind(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    Renderer renderer;
    if (!renderer.Initialize(hwnd)) {
        DestroyWindow(hwnd);
        g_hwnd = nullptr;
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    SpringValue widthSpring;
    SpringValue heightSpring;
    SpringValue nudgeSpring;
    widthSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 110.0f) * g_settings.sizeScale);
    heightSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 36.0f) * g_settings.sizeScale);
    nudgeSpring.Reset(0.0f);

    IslandKind previousPrimary = IslandKind::Idle;
    auto previousFrame = std::chrono::steady_clock::now();
    double nextBatteryPoll = 0.0;
    double nextProgressPoll = 0.0;
    double nextSystemPoll = 0.0;
    double nextPrivacyPoll = 0.0;

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MSG message = {};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_APP_NEW_EVENT) {
                nudgeSpring.value = -6.0f;
                nudgeSpring.velocity = 0.0f;
                nudgeSpring.target = 0.0f;
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        RefreshTgTimerSnapshot();
        const double now = NowSeconds();
        if (now >= nextBatteryPoll) {
            UpdateBatterySnapshot();
            nextBatteryPoll = now + 15.0;
        }
        if (now >= nextProgressPoll) {
            UpdateProgressSnapshot();
            nextProgressPoll = now + 0.25;
        }
        if (now >= nextSystemPoll) {
            UpdateSystemSnapshot();
            nextSystemPoll = now + 1.0;
        }
        if (now >= nextPrivacyPoll) {
            UpdatePrivacyIndicators();
            nextPrivacyPoll = now + 2.0;  // poll every 2 s
        }

        SharedState snapshot;
        {
            std::lock_guard lock(g_stateMutex);
            snapshot = g_state;
            if (g_state.clipboard.active && now >= g_state.clipboard.expiresAt) {
                g_state.clipboard.active = false;
                snapshot.clipboard.active = false;
            }
            if (g_state.notification.active && now >= g_state.notification.expiresAt) {
                g_state.notification.active = false;
                snapshot.notification.active = false;
            }
            if (g_state.volume.active && now >= g_state.volume.expiresAt) {
                g_state.volume.active = false;
                snapshot.volume.active = false;
            }
            if (g_state.capsLock.active && now >= g_state.capsLock.expiresAt) {
                g_state.capsLock.active = false;
                snapshot.capsLock.active = false;
            }
            if (g_state.battery.active && now >= g_state.battery.expiresAt) {
                g_state.battery.active = false;
                snapshot.battery.active = false;
            }
            if (g_state.device.active && now >= g_state.device.expiresAt) {
                g_state.device.active = false;
                snapshot.device.active = false;
            }
        }

        const std::vector<IslandKind> kinds = ChooseActivities(snapshot, g_settings, now);
        Activity primary = ActivityForKind(kinds[0], g_settings, snapshot);
        std::optional<Activity> secondary;
        if (kinds.size() >= 2) {
            secondary = ActivityForKind(kinds[1], g_settings, snapshot);
        }

        const bool pinned = Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0;

        if (primary.kind != previousPrimary && primary.kind != IslandKind::Idle) {
            nudgeSpring.value = -6.0f;
            nudgeSpring.velocity = 0.0f;
            nudgeSpring.target = 0.0f;
        }
        previousPrimary = primary.kind;

        RECT windowRect = {};
        GetWindowRect(hwnd, &windowRect);
        POINT cursor = {};
        GetCursorPos(&cursor);
        const bool rawHover = IsCursorInVisiblePill(cursor, windowRect, widthSpring.value, heightSpring.value,
                                                    nudgeSpring.value, g_settings, primary, secondary);
        const bool occluded = rawHover && IsCursorOccludedAboveWindow(hwnd, cursor);
        if (!rawHover) {
            g_suppressHoverUntilLeave = false;
        }

        // Detect external mouse clicks anywhere outside TGIsland (or when occluded by another window)
        static bool s_wasLButtonDown = false;
        static bool s_wasRButtonDown = false;
        const bool lDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        const bool rDown = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        const bool freshOutsideClick = ((lDown && !s_wasLButtonDown) || (rDown && !s_wasRButtonDown)) &&
                                       (!rawHover || occluded);
        s_wasLButtonDown = lDown;
        s_wasRButtonDown = rDown;

        bool needsRender = false;
        if (freshOutsideClick) {
            if (g_clickExpanded.exchange(false)) needsRender = true;
            if (g_isScrubbing.exchange(false)) needsRender = true;
            if (g_pressedMediaButton.exchange(-1) != -1) needsRender = true;
            if (rawHover && occluded) {
                g_suppressHoverUntilLeave = true;
            }
        }

        const bool hover = rawHover && !occluded && !g_suppressHoverUntilLeave.load();
        g_isHovered.store(hover);
        g_currentPillWidth.store(widthSpring.value);
        g_currentPillHeight.store(heightSpring.value);
        g_currentPillNudge.store(nudgeSpring.value);

        if (!hover && g_clickExpanded.load()) {
            g_clickExpanded = false;
            needsRender = true;
        }
        static double lastInteractionTime = NowSeconds();
        bool currentlyHidden = false;
        if (g_settings.autoHideIdleSeconds == -1) {
            currentlyHidden = true;
        } else if (g_settings.autoHideIdleSeconds > 0) {
            currentlyHidden = (now - lastInteractionTime > g_settings.autoHideIdleSeconds);
        }

        const bool overStopwatch = StopwatchHit(static_cast<float>(cursor.x - windowRect.left),
                                                   static_cast<float>(cursor.y - windowRect.top));
        // Keep the compact target still while clicking it, including double-clicks.
        const bool overEye = EyeHit(static_cast<float>(cursor.x - windowRect.left),
                                    static_cast<float>(cursor.y - windowRect.top));
        const bool compactStopwatchHover = (overStopwatch || overEye) &&
                                           heightSpring.value < 100.0f * g_settings.sizeScale;
        bool isHoverExpanded = g_settings.expandOnHover ? (hover && !compactStopwatchHover) : (hover && g_clickExpanded.load());
        
        if (currentlyHidden && !g_settings.unhideOnHover && primary.kind == IslandKind::Idle) {
            isHoverExpanded = false;
        } else if (isHoverExpanded || pinned || primary.kind != IslandKind::Idle) {
            lastInteractionTime = now;
        }
        
        bool isHidden = false;
        if (g_settings.autoHideIdleSeconds == -1) {
            isHidden = true;
        } else if (g_settings.autoHideIdleSeconds > 0) {
            isHidden = (now - lastInteractionTime > g_settings.autoHideIdleSeconds);
        }

        if (g_stopwatchRunning) isHidden = false;
        bool privacyActive = snapshot.system.micActive || snapshot.system.cameraActive;
        if (primary.kind == IslandKind::Idle) {
            if (pinned || isHoverExpanded) {
                primary.width = 410.0f * g_settings.sizeScale;
                primary.height = 184.0f * g_settings.sizeScale;
            } else if (isHidden && !privacyActive) {
                primary.width = 0.0f;
                primary.height = 0.0f;
            }
        }
        if (primary.kind == IslandKind::Idle &&
            (g_settings.gameOverlay || Wh_GetIntValue(L"GameOverlayPinned", 0) != 0)) {
            primary.width = 402.0f * g_settings.sizeScale;
            primary.height = 64.0f * g_settings.sizeScale;
        }
        if (primary.kind == IslandKind::Media) {
            if (isHoverExpanded || pinned) {
                primary.width = 410.0f * g_settings.sizeScale;
                primary.height = 184.0f * g_settings.sizeScale;
            }
        }

        float targetWidth = primary.width;
        float targetHeight = primary.height;
        if (secondary) {
            targetWidth = primary.width + secondary->width + 12.0f * g_settings.sizeScale;
            targetHeight = std::max(primary.height, secondary->height);
        }
        if (pinned) {
            targetWidth = std::max(targetWidth, 410.0f * g_settings.sizeScale);
            targetHeight = std::max(targetHeight, 64.0f * g_settings.sizeScale);
        }

        widthSpring.target = targetWidth;
        heightSpring.target = targetHeight;

        const auto currentFrame = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(currentFrame - previousFrame).count();
        previousFrame = currentFrame;
        dt = Clamp(dt, 0.001f, 0.050f);

        const float speed = g_settings.animationSpeed;
        const bool isWidthExpanding = targetWidth > widthSpring.value;
        const bool isHeightExpanding = targetHeight > heightSpring.value;

        float widthStiffness = 240.0f;
        float widthDamping = 24.0f;
        float widthStepDt = dt * speed;
        if (isWidthExpanding) {
            widthStiffness = 140.0f;
            widthDamping = 22.0f;
            widthStepDt *= 0.65f;
        } else if (targetWidth < widthSpring.value) {
            widthStiffness = 200.0f;
            widthDamping = 28.0f;
        }

        float heightStiffness = 240.0f;
        float heightDamping = 24.0f;
        float heightStepDt = dt * speed;
        if (isHeightExpanding) {
            heightStiffness = 140.0f;
            heightDamping = 22.0f;
            heightStepDt *= 0.65f;
        } else if (targetHeight < heightSpring.value) {
            heightStiffness = 200.0f;
            heightDamping = 28.0f;
        }

        widthSpring.Step(widthStepDt, widthStiffness, widthDamping);
        if (widthSpring.value < 0.0f) {
            widthSpring.value = 0.0f;
            widthSpring.velocity = 0.0f;
        }

        heightSpring.Step(heightStepDt, heightStiffness, heightDamping);
        if (heightSpring.value < 0.0f) {
            heightSpring.value = 0.0f;
            heightSpring.velocity = 0.0f;
        }

        nudgeSpring.Step(dt * speed, 280.0f, 24.0f);

        {
            std::lock_guard lock(g_stateMutex);
            g_state.system.renderFps = ClampInt(static_cast<int>(1.0f / std::max(dt, 0.001f) + 0.5f), 0, 240);
        }

        SetClickThrough(hwnd, !hover && !pinned);

        // Check if animating structurally
        if (std::abs(widthSpring.velocity) > 0.01f || std::abs(widthSpring.target - widthSpring.value) > 0.01f ||
            std::abs(heightSpring.velocity) > 0.01f || std::abs(heightSpring.target - heightSpring.value) > 0.01f ||
            std::abs(nudgeSpring.velocity) > 0.01f || std::abs(nudgeSpring.target - nudgeSpring.value) > 0.01f) {
            needsRender = true;
        }

        // Active Monitor Tracking (Follow Mouse)
        if (g_settings.targetMonitor == -1) {
            static HMONITOR s_lastMonitor = nullptr;
            POINT pt;
            GetCursorPos(&pt);
            HMONITOR currentMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
            if (currentMonitor != s_lastMonitor) {
                s_lastMonitor = currentMonitor;
                g_layoutDirty = true;
            }
        }

        // Check if layout was explicitly invalidated
        if (g_layoutDirty.load()) {
            needsRender = true;
        }

        // Hover or pinned state changes visual elements slightly
        static bool prevHover = false;
        static bool prevPinned = false;
        if (hover != prevHover || pinned != prevPinned) {
            needsRender = true;
            prevHover = hover;
            prevPinned = pinned;
        }

        // Animated activities that require continuous rendering
        if (primary.kind == IslandKind::Media || primary.kind == IslandKind::BatteryLow ||
            primary.kind == IslandKind::Clipboard || primary.kind == IslandKind::Notification) {
            needsRender = true;
        }

        static unsigned long long previousStopwatchSecond = 0;
        const auto stopwatchSecond = static_cast<unsigned long long>(StopwatchElapsed());
        if (stopwatchSecond != previousStopwatchSecond &&
            (primary.kind == IslandKind::Idle || primary.kind == IslandKind::Media || secondary)) needsRender = true;
        previousStopwatchSecond = stopwatchSecond;

        // Privacy dots
        if (snapshot.system.micActive || snapshot.system.cameraActive) {
            needsRender = true;
        }
        
        // Idle dashboard clock changes once a minute
        static SYSTEMTIME prevTime = {};
        if (primary.kind == IslandKind::Idle && !isHidden) {
            SYSTEMTIME local = {};
            GetLocalTime(&local);
            if (local.wMinute != prevTime.wMinute) {
                needsRender = true;
                prevTime = local;
            }
        }

        // Compare data snapshot to detect changes
        static uint64_t prevArtGen = 0;
        static uint64_t prevSrcIconGen = 0;
        static uint64_t prevNotifIconGen = 0;
        static uint64_t prevClipIconGen = 0;
        static int prevCpu = -1;
        static int prevRam = -1;
        static int prevDisk = -1;
        static int prevVol = -1;
        static bool prevMuted = false;
        static int prevBat = -1;
        static bool prevCharging = false;
        static int prevProg = -1;
        static std::wstring prevMediaTitle;
        
        if (snapshot.media.artGeneration != prevArtGen ||
            snapshot.media.sourceIconGeneration != prevSrcIconGen ||
            snapshot.media.title != prevMediaTitle ||
            snapshot.notification.icon.generation != prevNotifIconGen ||
            snapshot.clipboard.appIcon.generation != prevClipIconGen ||
            snapshot.system.cpuPercent != prevCpu ||
            snapshot.system.memoryPercent != prevRam ||
            snapshot.system.diskFreePercent != prevDisk ||
            snapshot.system.volumePercent != prevVol ||
            snapshot.system.volumeMuted != prevMuted ||
            snapshot.battery.percent != prevBat ||
            snapshot.battery.charging != prevCharging ||
            snapshot.progress.percent != prevProg) {
            needsRender = true;
            prevArtGen = snapshot.media.artGeneration;
            prevSrcIconGen = snapshot.media.sourceIconGeneration;
            prevMediaTitle = snapshot.media.title;
            prevNotifIconGen = snapshot.notification.icon.generation;
            prevClipIconGen = snapshot.clipboard.appIcon.generation;
            prevCpu = snapshot.system.cpuPercent;
            prevRam = snapshot.system.memoryPercent;
            prevDisk = snapshot.system.diskFreePercent;
            prevVol = snapshot.system.volumePercent;
            prevMuted = snapshot.system.volumeMuted;
            prevBat = snapshot.battery.percent;
            prevCharging = snapshot.battery.charging;
            prevProg = snapshot.progress.percent;
        }

        if (needsRender) {
            renderer.Render(snapshot, g_settings, primary, secondary,
                            widthSpring.value, heightSpring.value, nudgeSpring.value,
                            hover, pinned, now);
        }

        WaitForSingleObject(g_stopEvent, 16);
    }

    renderer.Shutdown();
    DestroyWindow(hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(kWindowClass, wc.hInstance);

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }

    return 0;
}



bool StartThreads() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mediaWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_settingsChangedEvent || !g_mediaWakeEvent) {
        return false;
    }

    g_running = true;
    g_renderThread = CreateThread(nullptr, 0, RenderThreadProc, nullptr, 0, nullptr);
    if (!g_renderThread) {
        return false;
    }

    g_tgTimerThread = CreateThread(nullptr, 0, TgTimerThreadProc, nullptr, 0, nullptr);
    g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
    g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
    g_weatherThread = nullptr;
    g_keyboardThread = CreateThread(nullptr, 0, KeyboardThreadProc, nullptr, 0, &g_keyboardThreadId);
#if DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER
    g_notificationThread = CreateThread(nullptr, 0, NotificationThreadProc, nullptr, 0, nullptr);
#endif

    return true;
}

void StopThreads() {
    if (g_keyboardThreadId != 0) {
        PostThreadMessageW(g_keyboardThreadId, WM_QUIT, 0, 0);
    }
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    HANDLE handles[] = {g_renderThread, g_tgTimerThread, g_mediaThread, g_audioThread, g_weatherThread, g_notificationThread, g_keyboardThread};
    for (HANDLE handle : handles) {
        if (handle) {
            WaitForSingleObject(handle, 3000);
            CloseHandle(handle);
        }
    }

    g_renderThread = nullptr;
    g_tgTimerThread = nullptr;
    g_mediaThread = nullptr;
    g_audioThread = nullptr;
    g_weatherThread = nullptr;
    g_notificationThread = nullptr;
    g_keyboardThread = nullptr;
    g_keyboardThreadId = 0;

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_settingsChangedEvent) {
        CloseHandle(g_settingsChangedEvent);
        g_settingsChangedEvent = nullptr;
    }
    if (g_mediaWakeEvent) {
        CloseHandle(g_mediaWakeEvent);
        g_mediaWakeEvent = nullptr;
    }

    g_running = false;
}



}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();

    if (!StartThreads()) {
        StopThreads();
        return FALSE;
    }

    g_layoutDirty = true;
    Wh_Log(L"TGIsland initialized.");
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
}

void WhTool_ModUninit() {
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    }
    StopThreads();
    Wh_Log(L"TGIsland unloaded.");
}

//////////////////////////////////////////////////////////////////////////////////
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
