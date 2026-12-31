// ==WindhawkMod==
// @id              tgisland-dynamic-island
// @name            Dynamic Island for Windows 10 & 11 (TGIsland)
// @description     TGIsland floating HUD for Windows 10 & 11 featuring a 4-band EQ music visualizer, timeline scrubbing, scroll-wheel volume & brightness, inline stopwatch, and redesigned live alerts.
// @version         1.7.3
// @author          Tejash
// @github          https://github.com/Tejash2649
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -ld2d1 -ldwrite -ldwmapi -lgdi32 -luser32 -lshell32 -lruntimeobject -lwindowscodecs -lpdh -lwinhttp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island for Windows 10 & 11 (TGIsland)

**TGIsland** is an interactive floating HUD overlay built natively with hardware-accelerated Direct2D for Windows 10 and Windows 11. It brings reactive media controls, a live 4-band audio equalizer, quick hardware controls, and clean system alerts into a single fluid pill at the top (or bottom) of your screen.

![TGIsland](https://raw.githubusercontent.com/Tejash2649/tgisland-assets/main/tgisland-preview.png)

---

## Key Features

- **4-Band Audio Visualizer & Peak Lightning:** Splits playback audio (speakers & Bluetooth headphones) into **Treble**, **Upper-Mid**, **Low-Mid / Volume**, and **Bass** across 4 bars (left-to-right). Bars smoothly bloom into electric purple on heavy hits and trigger a crackling lightning animation on peak bass drops.
- **Click-to-Toggle Bars & Timeline Scrubber:** Click the 4 visualizer bars (or paused grey dots) in either closed or expanded view to Play/Pause. Expand TGIsland to scrub or rewind directly along the track progress bar.
- **Scroll-Wheel Volume & Brightness:** Scroll directly on closed TGIsland to adjust system volume (with live volume HUD feedback). Scroll on the **Eye icon** to adjust screen brightness via WMI on supported laptop displays. When WMI brightness is unavailable (such as on desktop/external monitors), TGIsland falls back to a software gamma ramp (`SetDeviceGammaRamp`) that scales the existing screen ramp (preserving color calibration, dimming the whole screen in software below 100%, and gently lifting gamma above 100%). The original ramp is saved and restored when the mod unloads; if the process is forcefully killed before unload, the last ramp remains until reboot or display reset.
- **Built-in Stopwatch & Optional TG Timer Sync:** Click the inline `00:00` stopwatch next to the clock to start/pause, double-click to reset (continues past 59 minutes as `1:00:00`). Works standalone out of the box, with optional `Sync Stopwatch (TG Timer)` and `Sync Countdown (TG Timer)` settings to sync with the external [TG Timer](https://tgtimer.pages.dev/download) desktop study timer/countdown app over local named pipes.
- **Color Emoji Support & Redesigned Alerts:** Full color emoji rendering across track titles, notifications, and clipboard previews, alongside redesigned Volume, Notification, Clipboard, Caps/Num Lock, Battery, and Device alerts.
- **Live Animated Weather:** Displays live condition icons (**Sunny**, **Partly Cloudy**, **Cloudy**, **Rainy**, **Snowy**) with smooth animations and temperature in Celsius or Fahrenheit. Enabled by default (`Weather widget`; toggleable anytime in Windhawk Settings or the right-click menu). When enabled, fetches condition and temperature over HTTPS from `https://wttr.in` once at startup and every **15 minutes** (20 s retry on failure), using your local Windows timezone/region (or optional `WeatherLocation` setting) so VPNs do not skew the weather.
- **Pure Black Right-Click Menu & Interactive Seasonal Themes:** Right-click TGIsland anytime for a custom animated dark menu with collapsible section arrows, nested Weather controls (**Show icon only**, **Show temp only** -> **Celsius** / **Fahrenheit**, **Show both**), **Change with Seasons** (pre-selected by default using your PC's country/region and local date), 5 dark themes (**Black**, **Graphite**, **Abyssal Indigo**, **Crimson Velvet**, **Forest Obsidian**), and 4 interactive seasonal themes (**Winter Frost** with realistic cracked glass & frost veins, **Spring Bloom**, **Rainy Monsoon**, **Summer Sun**).
- **Privacy Indicators & Multi-Monitor Support:** Live pulsing microphone (orange) and camera (green) dots, plus target monitor selection and Follow Mouse mode.

---

## How TGIsland Differs from *Dynamic Island for Windows*

While TGIsland started from Himanshu's MIT codebase, it differs substantially in visuals, controls, and UX:
- **Direct2D Win10/11-Compatible Visuals:** Redesigned all alert cards (volume, notification, clipboard, Caps/Num Lock, battery, device) with crisp Direct2D vector geometry (removing Windows 11 Segoe Fluent font dependencies), color emoji support, interactive seasonal themes (**Winter Frost**, **Spring Bloom**, **Rainy Monsoon**, **Summer Sun**) with region-aware **Change with Seasons**, and a custom owner-drawn dark menu.
- **4-Band Crossover Visualizer & Interactive Bars:** Splits playback audio across 3 frequency crossovers into 4 distinct EQ bars with peak purple bloom, 30 Hz bass lightning, muted grey dots when paused, and click-to-play/pause on the bars.
- **Scroll-Wheel Volume & WMI Brightness:** Dedicated scroll-wheel controls directly on the closed pill (master volume) and on the eye icon (hardware display brightness via WMI).
- **Standalone Built-in Stopwatch + Hitbox Fixes:** Adds a clickable `00:00` clock stopwatch (with optional TG Timer pipe sync), visible-pill-only hover hitboxes, reliable outside-click dismissal, and Bluetooth endpoint switching.

---

## Controls Cheat Sheet

- **Click or Hover:** Click TGIsland to expand by default (or enable **Expand on Hover** in the menu/settings) to show full media controls or the calendar dashboard.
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
  - ExpandOnHover: false
    $name: Expand on hover
    $description: Expand TGIsland automatically on hover. When off (default), click TGIsland to expand.
  - AnimationSpeed: normal
    $name: Animation speed
    $description: Controls how quickly TGIsland expands and collapses.
    $options:
      - slow: Slow
      - normal: Normal
      - fast: Fast
  $name: Appearance & Behavior
- Themes:
  - ThemeMode: auto-season
    $name: Theme mode
    $description: Change with Seasons automatically selects Winter, Spring, Summer, or Rainy based on your PC region and date.
    $options:
      - auto-season: Change with Seasons (Auto)
      - black: Black
      - graphite: Graphite
      - indigo: Abyssal Indigo
      - crimson: Crimson Velvet
      - forest: Forest Obsidian
      - winter: Winter Frost
      - spring: Spring Bloom
      - rainy: Rainy Monsoon
      - summer: Summer Sun
      - custom: Custom hex colors below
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
    $description: Hex color for TGIsland surface (applies when Theme mode is set to Custom hex colors below).
  - TextPrimaryColor: "#F5F5F7"
    $name: Primary text color
    $description: Hex color for titles and main text (applies when Theme mode is set to Custom hex colors below).
  - TextSecondaryColor: "#8E8E93"
    $name: Secondary text color
    $description: Hex color for artists, timestamps, and secondary labels (applies when Theme mode is set to Custom hex colors below).
  - TintIntensity: 72
    $name: Background tint intensity
    $description: 0 to 100. Controls dark tint behind the TGIsland surface.
  - IslandTransparency: 4
    $name: TGIsland transparency (%)
    $description: 0 to 100. Higher values make TGIsland more transparent (0 = opaque, 100 = most transparent).
  $name: Colors & Theming
- Modules:
  - Weather: true
    $name: Weather widget
    $description: Shows animated live weather conditions and temperature in TGIsland (fetches current weather via HTTPS from wttr.in using Windows timezone/region or optional WeatherLocation).
  - WeatherLocation: ""
    $name: Weather location (optional)
    $description: Optional city/region override for weather (e.g. "Mumbai" or "London,UK"). Leave blank to use your Windows timezone/region automatically (VPN-safe).
  - WeatherDisplay: both
    $name: Weather display
    $description: Choose whether to display the weather icon, temperature, or both.
    $options:
      - both: Show both
      - icon: Show icon only
      - temp: Show temp only
  - WeatherUnit: celsius
    $name: Temperature unit
    $description: Temperature unit used by the weather widget.
    $options:
      - celsius: Celsius
      - fahrenheit: Fahrenheit
  - Media: true
    $name: Media module
    $description: Shows album art, EQ visualizer, timeline scrubber, and playback controls.
  - Clipboard: true
    $name: Clipboard module
    $description: Shows a compact alert preview when copying text or images.
  - Battery: true
    $name: Battery module
    $description: Shows alerts for power connection and low battery.
  - GameOverlay: false
    $name: Enable game overlay mode
    $description: Replaces the idle clock with live FPS, CPU, and RAM metrics.
  - ShowMetricText: false
    $name: Show labels in metric chips
    $description: Displays labels like CPU and RAM inside game overlay chips.
  - ShowStopwatch: true
    $name: Show inline stopwatch
    $description: Displays the built-in 00:00 stopwatch inside the idle and compact media pills.
  - ShowTimer: false
    $name: Show inline timer
    $description: Displays the countdown timer inside the idle and compact media pills.
  - TgTimerSync: false
    $name: Sync Stopwatch (TG Timer)
    $description: Opt-in synchronization for the inline stopwatch with the external TG Timer app via named pipe.
  - TgTimerCountdown: false
    $name: Sync Countdown (TG Timer)
    $description: Opt-in multi-user countdown/timer sync with the external TG Timer app (displays active users side by side).
  $name: Modules & Features
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <unknwn.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <dbt.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <windowsx.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <objbase.h>
#include <wrl/client.h>
#include <uiautomation.h>
#include <wbemidl.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <winhttp.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cstring>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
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
constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 0x445;
constexpr float kRenderPadX = 28.0f;
constexpr float kRenderPadY = 22.0f;

enum class IslandKind {
    Idle,
    Media,
    Clipboard,
    Notification,
    Volume,
    BatteryLow,
    CapsLock,
    Device,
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

enum class WeatherCondition {
    PartlyCloudy,
    Sunny,
    Cloudy,
    Rainy,
    Snowy,
};

enum class WeatherDisplayMode {
    IconOnly = 0,
    TempOnly = 1,
    Both = 2,
};

struct WeatherSnapshot {
    bool available = false;
    double tempC = 0.0;
    WeatherCondition condition = WeatherCondition::PartlyCloudy;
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
    float tintOpacity = 0.72f;
    float islandOpacity = 0.96f;
    bool gameOverlay = false;
    bool showMetricText = true;
    bool showStopwatch = true;
    bool showTimer = false;
    bool tgTimerSync = false;
    bool tgTimerCountdown = false;
    std::wstring weatherLocation;
    bool weather = true;
    WeatherDisplayMode weatherDisplay = WeatherDisplayMode::Both;
    bool weatherFahrenheit = false;
    int activeThemeIndex = 0;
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

using BitmapPixelsPtr = std::shared_ptr<const BitmapPixels>;

inline bool HasBitmapPixels(const BitmapPixelsPtr& ptr) {
    return ptr && !ptr->bgra.empty();
}

inline BitmapPixelsPtr MakeBitmapPixelsPtr(BitmapPixels&& pixels) {
    if (pixels.bgra.empty()) return nullptr;
    return std::make_shared<const BitmapPixels>(std::move(pixels));
}

struct MediaSnapshot {
    bool available = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    std::wstring sourceAppUserModelId;
    std::wstring sourceName;
    std::wstring sourceBadge;
    BitmapPixelsPtr art;
    BitmapPixelsPtr sourceIcon;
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
    BitmapPixelsPtr appIcon;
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

struct NotificationSnapshot {
    bool active = false;
    std::wstring app;
    std::wstring title;
    std::wstring body;
    BitmapPixelsPtr icon;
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
};

struct Activity {
    IslandKind kind = IslandKind::Idle;
    float width = 120.0f;
    float height = 36.0f;
};

struct SharedState {
    MediaSnapshot media;
    ClipboardSnapshot clipboard;
    NotificationSnapshot notification;
    VolumeSnapshot volume;
    CapsLockSnapshot capsLock;
    DeviceSnapshot device;
    BatterySnapshot battery;
    WeatherSnapshot weather;
    SystemSnapshot system;
    std::array<float, 4> audioBands{};
    std::array<float, 48> waveform{};
    size_t waveformWrite = 0;
    double lastAudioActiveTime = 0.0;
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
HANDLE g_weatherWakeEvent = nullptr;
std::atomic<bool> g_isScrubbing{false};
std::atomic<float> g_scrubRatio{0.0f};
HANDLE g_renderThread = nullptr;
HANDLE g_mediaThread = nullptr;
HANDLE g_audioThread = nullptr;
HANDLE g_notificationThread = nullptr;
HANDLE g_weatherThread = nullptr;
HANDLE g_tgTimerThread = nullptr;
std::atomic<bool> g_weatherEnabled{false};
std::atomic<bool> g_tgTimerSyncEnabled{false};
std::atomic<bool> g_tgTimerCountdownEnabled{false};
std::atomic<bool> g_tgStopwatchSyncing{false};
std::atomic<double> g_tgStopwatchSyncMinEnd{0.0};
std::atomic<double> g_tgStopwatchSyncMaxEnd{0.0};
std::atomic<bool> g_tgStopwatchSyncDone{false};
std::atomic<bool> g_tgCountdownSyncing{false};
std::atomic<double> g_tgCountdownSyncMinEnd{0.0};
std::atomic<double> g_tgCountdownSyncMaxEnd{0.0};
std::atomic<bool> g_tgCountdownSyncDone{false};
std::atomic<bool> g_tgImportOfferPending{false};
std::atomic<unsigned long long> g_tgImportOfferMs{0};
std::atomic<bool> g_menuReloadDirty{false};
DWORD WINAPI TgTimerThreadProc(void*);
std::atomic<int> g_idleTab = 0;
// Accessed only by the overlay thread, including rendering and input.
bool g_stopwatchRunning = false;
double g_stopwatchAccumulated = 0.0;
double g_stopwatchStarted = 0.0;
bool g_localTimerRunning = false;
double g_localTimerDurationSec = 300.0;
double g_localTimerRemainingSec = 300.0;
double g_localTimerStartedAt = 0.0;
std::mutex g_gammaMutex;
WORD g_origGammaRamp[3][256] = {};
bool g_gammaRampSaved = false;
int g_softBrightnessLevel = 100;
D2D1_RECT_F g_stopwatchRect = {};
bool g_stopwatchPressed = false;
bool g_stopwatchResetClick = false;
ULONGLONG g_stopwatchLastClick = 0;
POINT g_stopwatchLastPoint = {};
D2D1_RECT_F g_eyeRect = {};
bool g_eyePressed = false;
std::atomic<bool> g_eyePendingDesktopHide{false};
std::atomic<bool> g_desktopModeHidden{false};
std::atomic<bool> g_desktopCheckNeeded{true};
float g_eyeSlashProgress = 0.0f; // 0.0 = open eye (always on top), 1.0 = full backslash (desktop-only)
float g_w11MorphProgress = 0.0f; // 0.0 = normal pill, 1.0 = Windows 11 card style
D2D1_RECT_F g_waveformRect = {};
bool g_waveformPressed = false;
D2D1_RECT_F g_scrubberBarRect = {};
D2D1_RECT_F g_mediaButtonRects[3] = {};
std::atomic<bool> g_layoutDirty = true;
std::atomic<bool> g_clickExpanded = false;
std::atomic<int> g_pressedMediaButton = -1;
std::atomic<float> g_currentPillWidth = 0.0f;
std::atomic<float> g_currentPillHeight = 0.0f;
std::atomic<float> g_currentPillNudge = 0.0f;
std::atomic<bool> g_isHovered = false;
std::atomic<bool> g_suppressHoverUntilLeave{false};
std::atomic<bool> g_marqueeActive{false};
std::atomic<bool> g_pendingNudgeEvent{false};
// Seasonal animation state (render thread owns physics; input/hover atomics drive impulses)
std::atomic<bool> g_winterFrostDismissed{false};
std::atomic<int> g_seasonalClickBurst{0};
std::atomic<double> g_seasonalLastClickTime{0.0};
float g_winterFrostAmount = 1.0f;
struct SpringLeaf {
    float nx = 0.5f;
    float ny = 0.5f;
    float vx = 0.0f;
    float vy = 0.0f;
    float angle = 0.0f;
    float angularVel = 0.0f;
    float size = 6.0f;
    bool isBlossom = false;
};
std::array<SpringLeaf, 8> g_springLeaves{};
bool g_springLeavesInit = false;
// Cached mod-storage overrides (avoid reading registry/INI every 16ms frame)
std::atomic<bool> g_pinnedExpanded{false};
std::atomic<bool> g_gameOverlayPinned{false};
std::atomic<int> g_eyeAlwaysOnTopOverride{-1};
std::atomic<int> g_themeOverride{-1};
std::atomic<int> g_opacityOverride{-1};
float g_baseUserScale = 1.0f;
float g_currentDpiScale = 1.0f;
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

struct MonitorEnumData {
    std::vector<HMONITOR> monitors;
};

BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM dwData) {
    auto* data = reinterpret_cast<MonitorEnumData*>(dwData);
    data->monitors.push_back(hMonitor);
    return TRUE;
}

HMONITOR GetSelectedMonitor(int targetMonitor) {
    HMONITOR selectedMonitor = nullptr;
    if (targetMonitor == -1) {
        POINT pt = {0, 0};
        GetCursorPos(&pt);
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    } else if (targetMonitor > 0) {
        MonitorEnumData data;
        EnumDisplayMonitors(nullptr, nullptr, MonitorEnumProc, reinterpret_cast<LPARAM>(&data));
        int index = targetMonitor - 1;
        if (index >= 0 && index < static_cast<int>(data.monitors.size())) {
            selectedMonitor = data.monitors[index];
        }
    }
    if (!selectedMonitor) {
        POINT pt = {0, 0};
        selectedMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    return selectedMonitor;
}

float GetMonitorDpiScale(HMONITOR monitor) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(GetModuleHandleW(L"shcore.dll"), "GetDpiForMonitor"));
    if (pGetDpiForMonitor && monitor) {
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

void LoadSettings(bool clearOverrides = false) {
    if (clearOverrides) {
        Wh_SetIntValue(L"TGIslandTheme", -99);
        Wh_SetIntValue(L"W11StyleOverride", -1);
        Wh_SetIntValue(L"ExpandOnHoverOverride", -1);
        Wh_SetIntValue(L"IslandTransparencyOverride", -1);
        Wh_SetIntValue(L"IslandOpacityOverride", -1);
        Wh_SetIntValue(L"ShowStopwatchOverride", -1);
        Wh_SetIntValue(L"ShowTimerOverride", -1);
        Wh_SetIntValue(L"TgTimerSyncOverride", -1);
        Wh_SetIntValue(L"TgTimerCountdownOverride", -1);
        Wh_SetIntValue(L"WeatherOverride", -1);
        Wh_SetIntValue(L"WeatherDisplayOverride", -1);
        Wh_SetIntValue(L"WeatherUnitOverride", -1);
        Wh_SetIntValue(L"GameOverlayPinned", -1);
    }

    Settings next;

    const std::wstring position = GetStringSettingCopy(L"Appearance.Position");
    if (EqualsNoCase(position, L"top-left")) {
        next.position = Position::TopLeft;
    } else if (EqualsNoCase(position, L"top-right")) {
        next.position = Position::TopRight;
    } else if (EqualsNoCase(position, L"bottom-center")) {
        next.position = Position::BottomCenter;
    }

    std::wstring mon = GetStringSettingCopy(L"Appearance.TargetMonitor");
    if (mon == L"primary") next.targetMonitor = 0;
    else if (mon == L"follow") next.targetMonitor = -1;
    else next.targetMonitor = _wtoi(mon.c_str());

    float baseScale = 1.0f;
    const std::wstring scale = GetStringSettingCopy(L"Appearance.SizeScale");
    if (!scale.empty()) {
        wchar_t* end;
        float parsedScale = wcstof(scale.c_str(), &end);
        if (end != scale.c_str() && parsedScale > 0.1f && parsedScale < 10.0f) {
            baseScale = parsedScale;
        }
    }
    g_baseUserScale = baseScale;

    next.autoDpiScale = Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0;
    float dpiScale = 1.0f;
    if (next.autoDpiScale) {
        dpiScale = GetMonitorDpiScale(GetSelectedMonitor(next.targetMonitor));
    }
    g_currentDpiScale = dpiScale;
    next.sizeScale = baseScale * dpiScale;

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
    next.gameOverlay = Wh_GetIntSetting(L"Modules.GameOverlay") != 0;
    next.showMetricText = Wh_GetIntSetting(L"Modules.ShowMetricText") != 0;
    const int localShowStopwatch = clearOverrides ? -1 : Wh_GetIntValue(L"ShowStopwatchOverride", -1);
    next.showStopwatch = localShowStopwatch >= 0 ? (localShowStopwatch != 0) : (Wh_GetIntSetting(L"Modules.ShowStopwatch") != 0);
    const int localShowTimer = clearOverrides ? -1 : Wh_GetIntValue(L"ShowTimerOverride", -1);
    next.showTimer = localShowTimer >= 0 ? (localShowTimer != 0) : (Wh_GetIntSetting(L"Modules.ShowTimer") != 0);
    const int localTgTimerSync = clearOverrides ? -1 : Wh_GetIntValue(L"TgTimerSyncOverride", -1);
    next.tgTimerSync = localTgTimerSync >= 0 ? (localTgTimerSync != 0) : (Wh_GetIntSetting(L"Modules.TgTimerSync") != 0);
    const int localTgCountdown = clearOverrides ? -1 : Wh_GetIntValue(L"TgTimerCountdownOverride", -1);
    next.tgTimerCountdown = localTgCountdown >= 0 ? (localTgCountdown != 0) : (Wh_GetIntSetting(L"Modules.TgTimerCountdown") != 0);
    next.weatherLocation = GetStringSettingCopy(L"Modules.WeatherLocation");

    const int localWeather = clearOverrides ? -1 : Wh_GetIntValue(L"WeatherOverride", -1);
    next.weather = localWeather >= 0 ? (localWeather != 0) : (Wh_GetIntSetting(L"Modules.Weather") != 0);

    const int localWeatherDisplay = clearOverrides ? -1 : Wh_GetIntValue(L"WeatherDisplayOverride", -1);
    if (localWeatherDisplay >= 0 && localWeatherDisplay <= 2) {
        next.weatherDisplay = static_cast<WeatherDisplayMode>(localWeatherDisplay);
    } else {
        const std::wstring wdisp = GetStringSettingCopy(L"Modules.WeatherDisplay");
        if (EqualsNoCase(wdisp, L"icon")) next.weatherDisplay = WeatherDisplayMode::IconOnly;
        else if (EqualsNoCase(wdisp, L"temp")) next.weatherDisplay = WeatherDisplayMode::TempOnly;
        else next.weatherDisplay = WeatherDisplayMode::Both;
    }

    const int localWeatherUnit = clearOverrides ? -1 : Wh_GetIntValue(L"WeatherUnitOverride", -1);
    if (localWeatherUnit >= 0) {
        next.weatherFahrenheit = (localWeatherUnit != 0);
    } else {
        next.weatherFahrenheit = EqualsNoCase(GetStringSettingCopy(L"Modules.WeatherUnit"), L"fahrenheit");
    }

    next.tintOpacity = Clamp(Wh_GetIntSetting(L"Themes.TintIntensity") / 100.0f, 0.0f, 1.0f);
    const int settingTransparency = std::clamp(Wh_GetIntSetting(L"Themes.IslandTransparency"), 0, 100);
    const int localTransparency = clearOverrides ? -1 : Wh_GetIntValue(L"IslandTransparencyOverride", -1);
    const int effectiveTransparency = (localTransparency >= 0 && localTransparency <= 100) ? localTransparency : settingTransparency;
    g_opacityOverride = effectiveTransparency;
    next.islandOpacity = Clamp(1.0f - (static_cast<float>(effectiveTransparency) / 100.0f) * 0.94f,
                               0.06f, 1.0f);

    const std::wstring hideSec = GetStringSettingCopy(L"Appearance.AutoHideIdleSeconds");
    next.autoHideIdleSeconds = hideSec.empty() ? 0 : _wtoi(hideSec.c_str());
    next.unhideOnHover = Wh_GetIntSetting(L"Appearance.UnhideOnHover") != 0;
    next.alwaysOnTop = true;

    const int localExpandOnHover = clearOverrides ? -1 : Wh_GetIntValue(L"ExpandOnHoverOverride", -1);
    next.expandOnHover = localExpandOnHover >= 0 ? (localExpandOnHover != 0) : (Wh_GetIntSetting(L"Appearance.ExpandOnHover") != 0);

    next.offsetX = Wh_GetIntSetting(L"Appearance.OffsetX");
    next.offsetY = Wh_GetIntSetting(L"Appearance.OffsetY");

    const int localW11Style = clearOverrides ? -1 : Wh_GetIntValue(L"W11StyleOverride", -1);
    next.w11Style = localW11Style >= 0 ? (localW11Style != 0) : (Wh_GetIntSetting(L"Appearance.W11Style") != 0);

    g_pinnedExpanded = (Wh_GetIntValue(L"TGIslandPinnedExpanded", 0) != 0);
    const int localGame = clearOverrides ? -1 : Wh_GetIntValue(L"GameOverlayPinned", -1);
    g_gameOverlayPinned = (localGame >= 0) ? (localGame != 0) : next.gameOverlay;
    g_menuReloadDirty.store(true);
    g_eyeAlwaysOnTopOverride = clearOverrides ? -1 : Wh_GetIntValue(L"EyeAlwaysOnTop", -1);
    if (g_eyeAlwaysOnTopOverride.load() != 0) {
        g_desktopModeHidden = false;
    } else {
        g_eyePendingDesktopHide = false;
    }

    // Color settings - check local theme override first, then settings YAML.
    struct ThemeColors { const wchar_t* bg; const wchar_t* fg; const wchar_t* sec; };
    static constexpr ThemeColors kThemes[] = {
        {L"#050507", L"#F5F5F7", L"#8E8E93"},  // 0: Black
        {L"#18181B", L"#FAFAFA", L"#A1A1AA"},  // 1: Graphite
        {L"#090D1A", L"#EBF2FF", L"#7B93C4"},  // 2: Abyssal Indigo
        {L"#160910", L"#FDECF3", L"#B57690"},  // 3: Crimson Velvet
        {L"#07130E", L"#E8F8F0", L"#6FA88C"},  // 4: Forest Obsidian
        {L"#0B1622", L"#F4FAFF", L"#9CD1F0"},  // 5: Winter Frost
        {L"#0B1A12", L"#F4FFF7", L"#9EE0B8"},  // 6: Spring Bloom
        {L"#09111C", L"#EEF7FF", L"#8AB6DE"},  // 7: Rainy Monsoon
        {L"#1B1106", L"#FFF9EE", L"#E6B77A"},  // 8: Summer Sun
    };
    // Determine user's seasonal theme automatically from PC region (GeoID) and local month (no network access).
    auto ResolveSeasonalThemeForRegion = []() -> int {
        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const int month = local.wMonth;

        wchar_t iso2[8] = {};
        GEOID geo = GetUserGeoID(GEOCLASS_NATION);
        if (geo != GEOID_NOT_AVAILABLE) {
            GetGeoInfoW(geo, GEO_ISO2, iso2, ARRAYSIZE(iso2), 0);
        }
        auto isCountry = [&](const wchar_t* const* list, size_t count) {
            for (size_t i = 0; i < count; ++i) {
                if (_wcsicmp(iso2, list[i]) == 0) return true;
            }
            return false;
        };

        // Monsoon-dominant South & Southeast Asia (e.g. India: Jul-Oct Rainy, May-Jun Summer, Mar-Apr Spring, Dec-Feb Winter)
        static constexpr const wchar_t* kMonsoonCountries[] = {
            L"IN", L"PK", L"BD", L"LK", L"NP", L"BT", L"MM", L"TH",
            L"VN", L"LA", L"KH", L"MY", L"SG", L"PH", L"ID"
        };
        // Southern Hemisphere (reversed seasons: Dec-Feb Summer, Jun-Aug Winter)
        static constexpr const wchar_t* kSouthernCountries[] = {
            L"AU", L"NZ", L"ZA", L"AR", L"CL", L"BR", L"PE", L"UY",
            L"PY", L"BO", L"EC", L"ZW", L"NA", L"BW", L"MG"
        };

        if (isCountry(kMonsoonCountries, ARRAYSIZE(kMonsoonCountries))) {
            if (month == 12 || month <= 2) return 5;       // Winter Frost
            if (month >= 3 && month <= 4) return 6;        // Spring Bloom
            if (month >= 5 && month <= 6) return 8;        // Summer Sun
            if (month >= 7 && month <= 10) return 7;       // Rainy Monsoon
            return 5;                                      // Nov cool/winter transition
        }
        if (isCountry(kSouthernCountries, ARRAYSIZE(kSouthernCountries))) {
            if (month >= 6 && month <= 8) return 5;        // Winter Frost
            if (month >= 9 && month <= 11) return 6;       // Spring Bloom
            if (month == 12 || month <= 2) return 8;       // Summer Sun
            return 7;                                      // Rainy Monsoon (Mar-May)
        }
        // Northern Hemisphere default
        if (month == 12 || month <= 2) return 5;           // Winter Frost
        if (month >= 3 && month <= 5) return 6;            // Spring Bloom
        if (month >= 6 && month <= 8) return 8;            // Summer Sun
        return 7;                                          // Rainy Monsoon (Sep-Nov)
    };

    const int rawTheme = clearOverrides ? -99 : Wh_GetIntValue(L"TGIslandTheme", -99);
    const std::wstring themeModeSetting = GetStringSettingCopy(L"Themes.ThemeMode");
    int storedMenuTheme = rawTheme;
    int effectiveTheme = rawTheme;
    if (rawTheme == -99) {
        if (EqualsNoCase(themeModeSetting, L"custom")) {
            storedMenuTheme = -1;
            effectiveTheme = -1;
        } else if (EqualsNoCase(themeModeSetting, L"black")) {
            storedMenuTheme = 0; effectiveTheme = 0;
        } else if (EqualsNoCase(themeModeSetting, L"graphite")) {
            storedMenuTheme = 1; effectiveTheme = 1;
        } else if (EqualsNoCase(themeModeSetting, L"indigo")) {
            storedMenuTheme = 2; effectiveTheme = 2;
        } else if (EqualsNoCase(themeModeSetting, L"crimson")) {
            storedMenuTheme = 3; effectiveTheme = 3;
        } else if (EqualsNoCase(themeModeSetting, L"forest")) {
            storedMenuTheme = 4; effectiveTheme = 4;
        } else if (EqualsNoCase(themeModeSetting, L"winter")) {
            storedMenuTheme = 5; effectiveTheme = 5;
        } else if (EqualsNoCase(themeModeSetting, L"spring")) {
            storedMenuTheme = 6; effectiveTheme = 6;
        } else if (EqualsNoCase(themeModeSetting, L"rainy")) {
            storedMenuTheme = 7; effectiveTheme = 7;
        } else if (EqualsNoCase(themeModeSetting, L"summer")) {
            storedMenuTheme = 8; effectiveTheme = 8;
        } else {
            storedMenuTheme = -2;
            effectiveTheme = ResolveSeasonalThemeForRegion();
        }
    } else if (rawTheme == -2) {
        effectiveTheme = ResolveSeasonalThemeForRegion();
    }
    g_themeOverride = storedMenuTheme;
    next.activeThemeIndex = (effectiveTheme >= 0 && effectiveTheme < static_cast<int>(ARRAYSIZE(kThemes))) ? effectiveTheme : -1;
    if (effectiveTheme >= 0 && effectiveTheme < static_cast<int>(ARRAYSIZE(kThemes))) {
        next.islandBgColor = ColorFromHex(kThemes[effectiveTheme].bg,
                                          D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f));
        next.textPrimaryColor = ColorFromHex(kThemes[effectiveTheme].fg,
                                             D2D1::ColorF(0.961f, 0.961f, 0.969f, 1.0f));
        next.textSecondaryColor = ColorFromHex(kThemes[effectiveTheme].sec,
                                               D2D1::ColorF(0.557f, 0.557f, 0.576f, 1.0f));
    } else {
        next.islandBgColor = ColorFromHex(GetStringSettingCopy(L"Themes.IslandBgColor"),
                                          D2D1::ColorF(0.020f, 0.020f, 0.027f, 1.0f));
        next.textPrimaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextPrimaryColor"),
                                             D2D1::ColorF(0.961f, 0.961f, 0.969f, 1.0f));
        next.textSecondaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextSecondaryColor"),
                                               D2D1::ColorF(0.557f, 0.557f, 0.576f, 1.0f));
    }

    g_settings = next;
    static bool s_prevWeatherWake = false;
    const bool weatherTurnedOn = (next.weather && !s_prevWeatherWake);
    s_prevWeatherWake = next.weather;
    g_weatherEnabled.store(next.weather);
    if (weatherTurnedOn && g_weatherWakeEvent) {
        SetEvent(g_weatherWakeEvent);
    }
    g_tgTimerSyncEnabled.store(next.tgTimerSync);
    g_tgTimerCountdownEnabled.store(next.tgTimerCountdown);
    if ((next.tgTimerSync || next.tgTimerCountdown) && !g_tgTimerThread && g_stopEvent) {
        g_tgTimerThread = CreateThread(nullptr, 0, TgTimerThreadProc, nullptr, 0, nullptr);
    }
    g_layoutDirty = true;
}

RECT GetAnchorWorkRect() {
    HMONITOR selectedMonitor = GetSelectedMonitor(g_settings.targetMonitor);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(selectedMonitor, &mi);
    return mi.rcWork;
}

bool IsAlwaysOnTopEnabled() {
    const int overrideValue = g_eyeAlwaysOnTopOverride.load();
    return overrideValue < 0 ? g_settings.alwaysOnTop : overrideValue != 0;
}

bool IsDesktopHostWindow(HWND w) {
    WCHAR cls[64] = {};
    if (GetClassNameW(w, cls, ARRAYSIZE(cls)) == 0) return false;
    if (wcscmp(cls, L"Progman") != 0 && wcscmp(cls, L"WorkerW") != 0) return false;
    return FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr) != nullptr;
}

HWND FindDesktopHostWindow() {
    for (HWND w = GetTopWindow(nullptr); w; w = GetWindow(w, GW_HWNDNEXT)) {
        if (IsWindowVisible(w) && IsDesktopHostWindow(w)) {
            return w;
        }
    }
    return nullptr;
}

void EnsureDesktopZOrder(HWND hwnd) {
    if (!hwnd) return;
    if ((GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0) {
        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    HWND desktopHwnd = FindDesktopHostWindow();
    if (!desktopHwnd) return;
    HWND prev = GetWindow(desktopHwnd, GW_HWNDPREV);
    if (prev == hwnd) return;
    HWND insertAfter = (prev && (GetWindowLongPtrW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0)
                           ? prev
                           : HWND_NOTOPMOST;
    SetWindowPos(hwnd, insertAfter, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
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

    x += g_settings.offsetX;
    y += g_settings.offsetY;
    const bool alwaysOnTop = IsAlwaysOnTopEnabled() || g_eyePendingDesktopHide.load();
    if (alwaysOnTop) {
        SetWindowPos(hwnd, HWND_TOPMOST, x, y, width, height,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
    } else {
        SetWindowPos(hwnd, nullptr, x, y, width, height,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_SHOWWINDOW);
        EnsureDesktopZOrder(hwnd);
    }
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

                    next.available = true;
                    next.playing = (playback.PlaybackStatus() == PlaybackStatus::Playing);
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
                    BitmapPixelsPtr prevIcon;
                    uint64_t prevIconGeneration = 0;
                    std::wstring prevBadge;
                    {
                        std::lock_guard lock(g_stateMutex);
                        prevSourceAppUserModelId = g_state.media.sourceAppUserModelId;
                        hasPrevIcon = HasBitmapPixels(g_state.media.sourceIcon);
                        prevIcon = g_state.media.sourceIcon;
                        prevIconGeneration = g_state.media.sourceIconGeneration;
                        prevBadge = g_state.media.sourceBadge;
                    }

                    if (next.sourceAppUserModelId == prevSourceAppUserModelId) {
                        next.sourceBadge = prevBadge;
                        next.sourceIcon = prevIcon;
                        next.sourceIconGeneration = prevIconGeneration;
                        
                        if (!hasPrevIcon) {
                            next.sourceIcon = MakeBitmapPixelsPtr(FindMediaSourceIcon(next.sourceAppUserModelId));
                            next.sourceIconGeneration = next.sourceIcon ? next.sourceIcon->generation : 0;
                        }
                    } else {
                        next.sourceBadge = MediaSourceBadge(next.sourceName);
                        if (IsBrowserMediaSource(next.sourceAppUserModelId)) {
                            next.sourceBadge = FindBrowserMediaSiteBadge(next.sourceAppUserModelId);
                        }
                        next.sourceIcon = MakeBitmapPixelsPtr(FindMediaSourceIcon(next.sourceAppUserModelId));
                        next.sourceIconGeneration = next.sourceIcon ? next.sourceIcon->generation : 0;
                    }

                    bool isNewTrack = false;
                    bool sameSource = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        sameSource = (next.sourceAppUserModelId == g_state.media.sourceAppUserModelId);
                        isNewTrack = (next.title != g_state.media.title ||
                                      next.artist != g_state.media.artist ||
                                      !sameSource);
                    }

                    // Hash thumbnail bytes cheaply to detect late-arriving album art updates from Spotify/browsers.
                    auto HashThumbnailBytes = [](const std::vector<uint8_t>& data) -> uint64_t {
                        uint64_t h = 14695981039346656037ULL;
                        for (uint8_t b : data) {
                            h ^= static_cast<uint64_t>(b);
                            h *= 1099511628211ULL;
                        }
                        return h ^ static_cast<uint64_t>(data.size());
                    };

                    static uint64_t s_lastDecodedArtHash = 0;
                    static uint64_t s_prevTrackArtHash = 0;
                    static double s_trackChangedAt = 0.0;
                    static bool s_artSettledForTrack = false;
                    const double nowArt = NowSeconds();
                    if (isNewTrack) {
                        s_prevTrackArtHash = s_lastDecodedArtHash;
                        s_trackChangedAt = nowArt;
                        s_artSettledForTrack = false;
                    }

                    bool hasCurrentArt = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        hasCurrentArt = HasBitmapPixels(g_state.media.art) && !isNewTrack;
                    }

                    // Re-check thumbnail on track change, missing art, or during the first 10s while players
                    // (like Spotify) finish replacing the previous track's cover art.
                    const bool withinVerifyWindow = (nowArt - s_trackChangedAt) < 10.0;
                    const bool needArtCheck = isNewTrack || !hasCurrentArt ||
                                              (!s_artSettledForTrack && withinVerifyWindow);
                    if (needArtCheck) {
                        if (auto thumbnail = properties.Thumbnail()) {
                            std::vector<uint8_t> bytes = ReadWinRtStreamBytes(thumbnail);
                            if (!bytes.empty()) {
                                const uint64_t byteHash = HashThumbnailBytes(bytes);
                                const bool matchesExisting = hasCurrentArt && (byteHash == s_lastDecodedArtHash);
                                if (!matchesExisting) {
                                    BitmapPixels decoded;
                                    if (DecodeImageBytesToPixels(bytes, &decoded)) {
                                        next.art = MakeBitmapPixelsPtr(std::move(decoded));
                                        next.artGeneration = next.art ? next.art->generation : 0;
                                        next.artChangedAt = nowArt;
                                        s_lastDecodedArtHash = byteHash;
                                        if (byteHash != s_prevTrackArtHash) {
                                            s_artSettledForTrack = true;
                                        }
                                    }
                                } else if (byteHash != s_prevTrackArtHash) {
                                    s_artSettledForTrack = true;
                                }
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

            if (!HasBitmapPixels(next.art) && HasBitmapPixels(g_state.media.art) &&
                next.title == g_state.media.title && next.artist == g_state.media.artist &&
                next.sourceAppUserModelId == g_state.media.sourceAppUserModelId) {
                next.art = g_state.media.art;
                next.artGeneration = g_state.media.artGeneration;
                next.artChangedAt = g_state.media.artChangedAt;
            }
            if (!HasBitmapPixels(next.sourceIcon) &&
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
                            BitmapPixels decodedLogo;
                            if (DecodeImageBytesToPixels(logoBytes, &decodedLogo)) {
                                snapshot.icon = MakeBitmapPixelsPtr(std::move(decodedLogo));
                            }
                        }
                    } catch (...) {
                    }

                    if (!HasBitmapPixels(snapshot.icon) && !snapshot.app.empty()) {
                        snapshot.icon = MakeBitmapPixelsPtr(FindAppIconByName(snapshot.app, 64));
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
            float f0 = val0 / 2147483648.0f;
            if (channels > 1) {
                size_t off1 = (chOffset + 1) * 3;
                int32_t val1 = (data[off1 + 0] << 8) | (data[off1 + 1] << 16) | (static_cast<int8_t>(data[off1 + 2]) << 24);
                mono = (f0 + (val1 / 2147483648.0f)) * 0.5f;
            } else {
                mono = f0;
            }
        } else if (is32Int) {
            float f0 = s32Data[chOffset] / 2147483648.0f;
            mono = (channels > 1) ? (f0 + (s32Data[chOffset + 1] / 2147483648.0f)) * 0.5f : f0;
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

    // Fast-enough, volume-independent AGC with proper per-band scaling so bars actually
    // expand cleanly at ANY Windows/Bluetooth volume without flatlining as tiny dots.
    static float s_agcPeak = 0.02f;
    static float s_bandPeak[4] = {0.008f, 0.015f, 0.025f, 0.030f};
    const bool hasSignal = (rmsVolume >= 0.00005f);

    float agcScale = 1.0f;
    if (hasSignal) {
        if (rmsVolume > s_agcPeak) {
            s_agcPeak = s_agcPeak * 0.80f + rmsVolume * 0.20f;
        } else {
            s_agcPeak = s_agcPeak * 0.992f + rmsVolume * 0.008f;
        }
        s_agcPeak = std::clamp(s_agcPeak, 0.0005f, 0.45f);
        agcScale = std::clamp(0.22f / s_agcPeak, 1.0f, 120.0f);
    }

    const float rawBands[4] = {
        rmsTreble * agcScale,
        rmsUpperMid * agcScale,
        (0.45f * rmsMidBass + 0.55f * rmsVolume) * agcScale,
        rmsBass * agcScale
    };

    // Per-band slow envelope so every bar uses its full dynamic range (no dead dots)
    // while keeping bassShare awareness so normal talking videos don't spam thunder.
    const float bassShare = std::clamp(rmsBass / (rmsVolume + 0.00005f), 0.0f, 1.2f);
    const float bassPresence = std::clamp((bassShare - 0.10f) / 0.42f, 0.48f, 1.15f);

    // Gentle soft-knee curve so normal music sits vibrantly between 45%-82% height
    // and real drops punch cleanly into purple & thunder.
    float targets[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    if (hasSignal) {
        static constexpr float kBandFloors[4] = {0.018f, 0.028f, 0.060f, 0.045f};
        static constexpr float kBandBoosts[4] = {1.10f, 1.05f, 0.96f, 1.08f};
        for (int k = 0; k < 4; ++k) {
            const float val = rawBands[k];
            if (val > s_bandPeak[k]) {
                s_bandPeak[k] = s_bandPeak[k] * 0.78f + val * 0.22f;
            } else {
                s_bandPeak[k] = s_bandPeak[k] * 0.996f + val * 0.004f;
            }
            s_bandPeak[k] = std::clamp(s_bandPeak[k], kBandFloors[k], 1.2f);

            float norm = val / s_bandPeak[k];
            if (k == 3) {
                norm *= bassPresence;
            }
            const float shaped = std::tanh(std::max(0.0f, norm * kBandBoosts[k]));
            targets[k] = std::clamp(std::pow(shaped, 0.78f) * 1.12f, 0.0f, 1.0f);
        }
    }

    const float rawTreble = targets[0];
    const float rawCenterLeft = targets[1];
    const float rawCenterRight = targets[2];
    const float rawBass = targets[3];

    {
        std::lock_guard lock(g_stateMutex);
        bool active = false;
        for (int k = 0; k < 4; ++k) {
            if (targets[k] > 0.02f) active = true;

            if (targets[k] > g_state.audioBands[k]) {
                // Responsive musical attack
                const float attack = (k == 0) ? 0.62f : (k == 3 ? 0.58f : 0.54f);
                g_state.audioBands[k] = g_state.audioBands[k] * (1.0f - attack) + targets[k] * attack;
            } else {
                // Smooth fluid decay
                const float decay = (k == 3) ? 0.85f : (k == 2 ? 0.83f : 0.79f);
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
                if (amplitude <= 0.00005f) {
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

WeatherCondition ClassifyWeatherCondition(const std::string& rawDesc) {
    std::string s = rawDesc;
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    if (s.find("snow") != std::string::npos || s.find("sleet") != std::string::npos ||
        s.find("blizzard") != std::string::npos || s.find("ice") != std::string::npos ||
        s.find("flurr") != std::string::npos || s.find("freezing") != std::string::npos) {
        return WeatherCondition::Snowy;
    }
    if (s.find("rain") != std::string::npos || s.find("drizzle") != std::string::npos ||
        s.find("shower") != std::string::npos || s.find("thunder") != std::string::npos ||
        s.find("storm") != std::string::npos) {
        return WeatherCondition::Rainy;
    }
    if (s.find("partly") != std::string::npos || s.find("few") != std::string::npos ||
        s.find("scattered") != std::string::npos || s.find("mostly clear") != std::string::npos ||
        s.find("mostly sunny") != std::string::npos) {
        return WeatherCondition::PartlyCloudy;
    }
    if (s.find("cloud") != std::string::npos || s.find("overcast") != std::string::npos ||
        s.find("fog") != std::string::npos || s.find("mist") != std::string::npos ||
        s.find("haze") != std::string::npos || s.find("smoke") != std::string::npos) {
        return WeatherCondition::Cloudy;
    }
    if (s.find("sun") != std::string::npos || s.find("clear") != std::string::npos ||
        s.find("fair") != std::string::npos || s.find("hot") != std::string::npos) {
        return WeatherCondition::Sunny;
    }
    return WeatherCondition::PartlyCloudy;
}

std::wstring UrlEncodeWeatherLocation(const std::wstring& raw) {
    std::wstring out;
    for (wchar_t ch : raw) {
        if ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z') ||
            (ch >= L'0' && ch <= L'9') || ch == L'-' || ch == L'_' || ch == L'.' || ch == L',') {
            out += ch;
        } else if (ch == L' ') {
            out += L"%20";
        } else if (ch < 128) {
            wchar_t hex[8];
            swprintf_s(hex, L"%%%02X", static_cast<unsigned int>(ch));
            out += hex;
        }
    }
    return out;
}

std::wstring GetWeatherLocationFromSystem() {
    if (!g_settings.weatherLocation.empty()) {
        return UrlEncodeWeatherLocation(g_settings.weatherLocation);
    }

    DYNAMIC_TIME_ZONE_INFORMATION dtzi = {};
    if (GetDynamicTimeZoneInformation(&dtzi) != TIME_ZONE_ID_INVALID && dtzi.TimeZoneKeyName[0] != L'\0') {
        struct TzCity { const wchar_t* tz; const wchar_t* city; };
        static constexpr TzCity kTzMap[] = {
            {L"India Standard Time", L"New Delhi,India"},
            {L"Eastern Standard Time", L"New York,US"},
            {L"Central Standard Time", L"Chicago,US"},
            {L"Mountain Standard Time", L"Denver,US"},
            {L"Pacific Standard Time", L"Los Angeles,US"},
            {L"GMT Standard Time", L"London,UK"},
            {L"W. Europe Standard Time", L"Berlin,DE"},
            {L"Romance Standard Time", L"Paris,FR"},
            {L"Central European Standard Time", L"Warsaw,PL"},
            {L"Tokyo Standard Time", L"Tokyo,JP"},
            {L"China Standard Time", L"Beijing,CN"},
            {L"AUS Eastern Standard Time", L"Sydney,AU"},
            {L"Singapore Standard Time", L"Singapore"},
            {L"Korea Standard Time", L"Seoul,KR"},
            {L"Arabian Standard Time", L"Dubai,AE"},
            {L"Russian Standard Time", L"Moscow,RU"},
            {L"E. South America Standard Time", L"Sao Paulo,BR"},
            {L"SA Pacific Standard Time", L"Bogota,CO"},
            {L"Canada Central Standard Time", L"Winnipeg,CA"},
            {L"Pakistan Standard Time", L"Islamabad,PK"},
            {L"Bangladesh Standard Time", L"Dhaka,BD"},
            {L"Sri Lanka Standard Time", L"Colombo,LK"},
            {L"Nepal Standard Time", L"Kathmandu,NP"},
            {L"SE Asia Standard Time", L"Bangkok,TH"},
            {L"Taipei Standard Time", L"Taipei,TW"},
            {L"Turkey Standard Time", L"Istanbul,TR"},
            {L"South Africa Standard Time", L"Johannesburg,ZA"},
            {L"New Zealand Standard Time", L"Auckland,NZ"},
        };
        for (const auto& m : kTzMap) {
            if (_wcsicmp(dtzi.TimeZoneKeyName, m.tz) == 0) {
                return UrlEncodeWeatherLocation(m.city);
            }
        }
    }

    GEOID geoId = GetUserGeoID(GEOCLASS_NATION);
    if (geoId != GEOID_NOT_AVAILABLE) {
        WCHAR nation[128] = {};
        if (GetGeoInfoW(geoId, GEO_FRIENDLYNAME, nation, ARRAYSIZE(nation), 0) > 0) {
            return UrlEncodeWeatherLocation(nation);
        }
    }
    return L"";
}

bool FetchCurrentWeatherWttr(WeatherSnapshot* out) {
    if (!out) return false;
    HINTERNET hSession = WinHttpOpen(L"TGIsland/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                     WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return false;
    WinHttpSetTimeouts(hSession, 4000, 4000, 4000, 4000);

    const std::wstring loc = GetWeatherLocationFromSystem();
    const std::wstring reqPath = loc.empty() ? L"/?format=%25C%7C%25t&m"
                                             : (L"/" + loc + L"?format=%25C%7C%25t&m");

    bool ok = false;
    HINTERNET hConnect = WinHttpConnect(hSession, L"wttr.in", INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", reqPath.c_str(),
                                                nullptr, WINHTTP_NO_REFERER,
                                                WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (hRequest) {
            if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                   WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hRequest, nullptr)) {
                DWORD statusCode = 0;
                DWORD statusLen = sizeof(statusCode);
                if (WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusLen,
                                        WINHTTP_NO_HEADER_INDEX) && statusCode == 200) {
                    std::string body;
                    DWORD avail = 0;
                    while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0 && body.size() < 256) {
                        std::string chunk(avail, '\0');
                        DWORD readBytes = 0;
                        if (!WinHttpReadData(hRequest, chunk.data(), avail, &readBytes) || readBytes == 0) {
                            break;
                        }
                        chunk.resize(readBytes);
                        body += chunk;
                    }
                    const size_t sep = body.find('|');
                    if (sep != std::string::npos) {
                        const std::string desc = body.substr(0, sep);
                        const std::string tempPart = body.substr(sep + 1);
                        if (desc.find("Unknown") == std::string::npos && !tempPart.empty()) {
                            int sign = 1;
                            int val = 0;
                            bool hasDigit = false;
                            bool isFahr = false;
                            for (size_t i = 0; i < tempPart.size(); ++i) {
                                const unsigned char ch = static_cast<unsigned char>(tempPart[i]);
                                if (!hasDigit && ch == '-') sign = -1;
                                else if (!hasDigit && ch == '+') sign = 1;
                                else if (ch >= '0' && ch <= '9') {
                                    hasDigit = true;
                                    val = val * 10 + (ch - '0');
                                } else if (hasDigit && (ch == 'F' || ch == 'f')) {
                                    isFahr = true;
                                    break;
                                } else if (hasDigit && (ch == 'C' || ch == 'c')) {
                                    break;
                                }
                            }
                            if (hasDigit) {
                                double tc = static_cast<double>(sign * val);
                                if (isFahr) tc = (tc - 32.0) * 5.0 / 9.0;
                                if (tc >= -90.0 && tc <= 70.0) {
                                    out->available = true;
                                    out->tempC = tc;
                                    out->condition = ClassifyWeatherCondition(desc);
                                    ok = true;
                                }
                            }
                        }
                    }
                }
            }
            WinHttpCloseHandle(hRequest);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return ok;
}

DWORD WINAPI WeatherThreadProc(void*) {
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        if (!g_weatherEnabled.load()) {
            HANDLE waits[2] = {g_stopEvent, g_weatherWakeEvent};
            DWORD res = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            if (res == WAIT_OBJECT_0 || res == WAIT_FAILED) break;
            continue;
        }
        WeatherSnapshot fresh;
        const bool ok = FetchCurrentWeatherWttr(&fresh);
        if (ok && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
            {
                std::lock_guard lock(g_stateMutex);
                g_state.weather = fresh;
            }
            g_layoutDirty = true;
        }
        // Retry in 20s if initial fetch failed, else refresh every 15 minutes
        HANDLE waits[2] = {g_stopEvent, g_weatherWakeEvent};
        const DWORD timeoutMs = ok ? (15U * 60U * 1000U) : 20000U;
        DWORD res = WaitForMultipleObjects(2, waits, FALSE, timeoutMs);
        if (res == WAIT_OBJECT_0 || res == WAIT_FAILED) break;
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


void UpdateSystemSnapshot(ComPtr<IAudioEndpointVolume>& cachedVolume, std::wstring& cachedVolumeDeviceId) {
    SystemSnapshot next;
    {
        std::lock_guard lock(g_stateMutex);
        next = g_state.system;
        next.charging = g_state.system.charging;
    }

    if (g_settings.gameOverlay || g_gameOverlayPinned.load()) {
        next.gpuPercent = GetGpuUsage();
    }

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

    {
        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) &&
            SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device)) && device) {
            LPWSTR devId = nullptr;
            std::wstring newId;
            if (SUCCEEDED(device->GetId(&devId)) && devId) {
                newId = devId;
                CoTaskMemFree(devId);
            }
            if (!cachedVolume || newId != cachedVolumeDeviceId) {
                cachedVolume.Reset();
                if (SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                               reinterpret_cast<void**>(cachedVolume.GetAddressOf())))) {
                    cachedVolumeDeviceId = newId;
                }
            }
        }
    }

    if (cachedVolume) {
        float level = 0.0f;
        BOOL muted = FALSE;
        if (SUCCEEDED(cachedVolume->GetMasterVolumeLevelScalar(&level)) && SUCCEEDED(cachedVolume->GetMute(&muted))) {
            next.volumePercent = ClampInt(static_cast<int>(level * 100.0f + 0.5f), 0, 100);
            next.volumeMuted = muted != FALSE;
        } else {
            cachedVolume.Reset();
            cachedVolumeDeviceId.clear();
        }
    }

    std::lock_guard lock(g_stateMutex);
    const bool volumeChanged =
        g_volumeInitialized &&
        (std::abs(next.volumePercent - g_state.system.volumePercent) >= 2 ||
         next.volumeMuted != g_state.system.volumeMuted);
    g_state.system = next;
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
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, basePath.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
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

void UpdatePrivacyIndicators() {
    const bool mic = IsMicrophoneActive();
    const bool cam = IsCameraActive();
    std::lock_guard lock(g_stateMutex);
    g_state.system.micActive = mic;
    g_state.system.cameraActive = cam;
}

bool ShouldIgnoreClipboardContent() {
    static const UINT kExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    static const UINT kIgnore = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
    static const UINT kHistory = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");

    if ((kExclude && IsClipboardFormatAvailable(kExclude)) ||
        (kIgnore && IsClipboardFormatAvailable(kIgnore))) {
        return true;
    }
    if (kHistory && IsClipboardFormatAvailable(kHistory)) {
        HANDLE hHist = GetClipboardData(kHistory);
        if (hHist && GlobalSize(hHist) >= sizeof(DWORD)) {
            const auto* val = static_cast<const DWORD*>(GlobalLock(hHist));
            const bool blocked = (val && *val == 0);
            if (val) GlobalUnlock(hHist);
            if (blocked) return true;
        }
    }
    return false;
}

std::wstring ReadClipboardText(HWND hwnd, bool* outIgnored) {
    std::wstring text;
    if (outIgnored) *outIgnored = false;
    if (!OpenClipboard(hwnd)) {
        return text;
    }

    if (ShouldIgnoreClipboardContent()) {
        if (outIgnored) *outIgnored = true;
        CloseClipboard();
        return text;
    }

    HANDLE data = GetClipboardData(CF_UNICODETEXT);
    if (data) {
        const SIZE_T byteSize = GlobalSize(data);
        const size_t maxWchars = std::min<size_t>(byteSize / sizeof(wchar_t), 128);
        if (maxWchars > 0) {
            auto* locked = static_cast<const wchar_t*>(GlobalLock(data));
            if (locked) {
                const size_t actualLen = wcsnlen(locked, maxWchars);
                text.assign(locked, actualLen);
                GlobalUnlock(data);
            }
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
    // Grace period: ignore initial window bursts right after startup.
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
    notification.icon = MakeBitmapPixelsPtr(GetWindowIconPixels(hwnd, 64));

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
                            BitmapPixelsPtr resolvedIcon;
                            if (!appName.empty() && appName != L"Notification") {
                                resolvedIcon = MakeBitmapPixelsPtr(FindAppIconByName(appName, 64));
                            }
                            std::lock_guard lock(g_stateMutex);
                            if (g_state.notification.active) {
                                if (!appName.empty()) {
                                    g_state.notification.app = appName;
                                    if (HasBitmapPixels(resolvedIcon)) {
                                        g_state.notification.icon = std::move(resolvedIcon);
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
    bool ignored = false;
    std::wstring text = ReadClipboardText(hwnd, &ignored);
    if (ignored) {
        return;
    }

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
        clip.appIcon = MakeBitmapPixelsPtr(GetWindowIconPixels(owner, 64));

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

void ApplySoftwareBrightnessDelta(int delta) {
    if (delta == 0) return;
    std::lock_guard lock(g_gammaMutex);
    HDC hdc = GetDC(nullptr);
    if (!hdc) return;
    if (!g_gammaRampSaved) {
        if (!GetDeviceGammaRamp(hdc, g_origGammaRamp)) {
            ReleaseDC(nullptr, hdc);
            return;
        }
        g_gammaRampSaved = true;
    }
    g_softBrightnessLevel = ClampInt(g_softBrightnessLevel + delta, 30, 150);
    WORD ramp[3][256];
    if (g_softBrightnessLevel <= 100) {
        const float gain = static_cast<float>(g_softBrightnessLevel) / 100.0f;
        for (int c = 0; c < 3; ++c) {
            for (int i = 0; i < 256; ++i) {
                ramp[c][i] = static_cast<WORD>(std::clamp(g_origGammaRamp[c][i] * gain, 0.0f, 65535.0f));
            }
        }
    } else {
        // Use a strictly monotonic gamma curve above 100% so Windows accepts the ramp while lifting midtones
        const float exp = 1.0f / (1.0f + static_cast<float>(g_softBrightnessLevel - 100) / 60.0f);
        for (int c = 0; c < 3; ++c) {
            for (int i = 0; i < 256; ++i) {
                const float norm = static_cast<float>(g_origGammaRamp[c][i]) / 65535.0f;
                ramp[c][i] = static_cast<WORD>(std::clamp(std::pow(norm, exp) * 65535.0f, 0.0f, 65535.0f));
            }
        }
    }
    SetDeviceGammaRamp(hdc, ramp);
    ReleaseDC(nullptr, hdc);
}

void RestoreOriginalGammaRamp() {
    std::lock_guard lock(g_gammaMutex);
    if (!g_gammaRampSaved) return;
    HDC hdc = GetDC(nullptr);
    if (hdc) {
        SetDeviceGammaRamp(hdc, g_origGammaRamp);
        ReleaseDC(nullptr, hdc);
    }
    g_gammaRampSaved = false;
    g_softBrightnessLevel = 100;
}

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
                ApplySoftwareBrightnessDelta(g_pendingBrightnessDelta.exchange(0));
            }
        } else {
            ApplySoftwareBrightnessDelta(g_pendingBrightnessDelta.exchange(0));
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
}

double StopwatchElapsed() {
    return g_stopwatchAccumulated + (g_stopwatchRunning ? NowSeconds() - g_stopwatchStarted : 0.0);
}

// Optional TG Timer named-pipe sync. Standalone built-in stopwatch always works without it.
std::mutex g_tgTimerMutex;
struct TgTimerSnapshot {
    bool available = false;
    bool signedIn = true;
    bool running = false;
    unsigned long long elapsed = 0;
    unsigned long long updatedAt = 0;
    unsigned long long generation = 0;
};
TgTimerSnapshot g_tgTimerSnapshot;
struct TgTimerEntry {
    std::wstring label;
    double baseSeconds = 0.0;
    double updatedAtWallMs = 0.0;
    bool running = false;
    bool isCountdown = false;
};
std::vector<TgTimerEntry> g_tgTimerRemoteEntries;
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

bool IsPipeSameSession(HANDLE pipe) {
    ULONG serverSession = 0;
    DWORD currentSession = 0;
    return GetNamedPipeServerSessionId(pipe, &serverSession) &&
           ProcessIdToSessionId(GetCurrentProcessId(), &currentSession) &&
           serverSession == currentSession;
}

bool TgTimerRequest(const std::wstring& name, const std::string& command, TgTimerSnapshot* out) {
    HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                             OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) return false;
    if (!IsPipeSameSession(pipe)) {
        CloseHandle(pipe);
        return false;
    }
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
    int signedIn = 1;
    const int parsed = ok && memchr(response, '\n', used)
        ? sscanf(response, "TG1 %d %llu %llu %llu %d", &running, &out->elapsed, &out->updatedAt, &out->generation, &signedIn)
        : 0;
    if ((parsed != 4 && parsed != 5) ||
        (running != 0 && running != 1) || (signedIn != 0 && signedIn != 1) ||
        out->elapsed > 9007199254740991ULL ||
        out->updatedAt > 9007199254740991ULL) return false;
    out->running = running != 0;
    out->signedIn = (parsed == 5) ? (signedIn != 0) : true;
    out->available = true;
    return true;
}

bool TgTimerSendImportOffer(const std::wstring& name, unsigned long long elapsedMs) {
    if (elapsedMs < 1000ULL || elapsedMs > 604800000ULL) return false;
    HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                             OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) return false;
    if (!IsPipeSameSession(pipe)) {
        CloseHandle(pipe);
        return false;
    }
    static unsigned long long s_nonceSeq = 0;
    const unsigned long long nowMs = static_cast<unsigned long long>(TgTimerWallMilliseconds());
    char req[160] = {};
    snprintf(req, sizeof(req), "import-offer %llu %08lx%016llx%04llx %llu\n",
             elapsedMs, GetCurrentProcessId(), GetTickCount64(), ++s_nonceSeq, nowMs);
    DWORD count = 0;
    const DWORD reqLen = static_cast<DWORD>(strlen(req));
    bool ok = TgTimerPipeIo(pipe, req, reqLen, &count, true) && count == reqLen;
    char response[128] = {}; DWORD used = 0;
    while (ok && used < sizeof(response) - 1) {
        count = 0;
        ok = TgTimerPipeIo(pipe, response + used, sizeof(response) - 1 - used, &count, false)
             && count > 0;
        used += count;
        if (memchr(response, '\n', used)) break;
    }
    CloseHandle(pipe);
    return ok && strstr(response, "TG1-IMPORT OK") != nullptr;
}

bool TgTimerCountdownRequest(const std::wstring& name, std::vector<TgTimerEntry>* out) {
    HANDLE pipe = CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                             OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) return false;
    if (!IsPipeSameSession(pipe)) {
        CloseHandle(pipe);
        return false;
    }
    std::string request = "status\n";
    DWORD count = 0;
    bool ok = TgTimerPipeIo(pipe, request.data(), static_cast<DWORD>(request.size()), &count, true)
              && count == request.size();
    char response[1024] = {}; DWORD used = 0;
    while (ok && used < sizeof(response) - 1) {
        count = 0;
        ok = TgTimerPipeIo(pipe, response + used, sizeof(response) - 1 - used, &count, false)
             && count > 0;
        used += count;
        if (used >= 4 && memcmp(response + used - 4, "\nEND", 4) == 0) break;
        if (memchr(response, '\n', used) && strstr(response, "END")) break;
    }
    CloseHandle(pipe);
    if (!ok || used == 0) return false;
    std::string body(response, used);
    size_t pos = 0;
    out->clear();
    while (pos < body.size()) {
        size_t nl = body.find('\n', pos);
        if (nl == std::string::npos) nl = body.size();
        std::string line = body.substr(pos, nl - pos);
        pos = nl + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line == "END") continue;
        // Format per line: USER|KIND|RUNNING|MS|UPDATED_AT_MS
        size_t p1 = line.find('|');
        size_t p2 = p1 == std::string::npos ? std::string::npos : line.find('|', p1 + 1);
        size_t p3 = p2 == std::string::npos ? std::string::npos : line.find('|', p2 + 1);
        size_t p4 = p3 == std::string::npos ? std::string::npos : line.find('|', p3 + 1);
        if (p4 == std::string::npos) continue;
        std::string userUtf8 = line.substr(0, p1);
        std::string kind = line.substr(p1 + 1, p2 - p1 - 1);
        int running = atoi(line.substr(p2 + 1, p3 - p2 - 1).c_str());
        unsigned long long ms = strtoull(line.substr(p3 + 1, p4 - p3 - 1).c_str(), nullptr, 10);
        unsigned long long updatedAt = strtoull(line.substr(p4 + 1).c_str(), nullptr, 10);
        int wlen = MultiByteToWideChar(CP_UTF8, 0, userUtf8.data(), static_cast<int>(userUtf8.size()), nullptr, 0);
        std::wstring wuser(wlen > 0 ? wlen : 0, L'\0');
        if (wlen > 0) {
            MultiByteToWideChar(CP_UTF8, 0, userUtf8.data(), static_cast<int>(userUtf8.size()), wuser.data(), wlen);
        }
        TgTimerEntry entry;
        entry.label = std::move(wuser);
        entry.isCountdown = (kind == "timer" || kind == "countdown");
        entry.running = (running != 0);
        entry.baseSeconds = static_cast<double>(ms) / 1000.0;
        entry.updatedAtWallMs = static_cast<double>(updatedAt);
        out->push_back(std::move(entry));
        if (out->size() >= 4) break;
    }
    return true;
}

std::wstring FindInstalledTgTimerPath() {
    struct EnvCandidate {
        const wchar_t* env;
        const wchar_t* rel;
    };
    static constexpr EnvCandidate kCandidates[] = {
        {L"ProgramW6432",  L"\\TG Timer\\TG Timer.exe"},
        {L"ProgramFiles",  L"\\TG Timer\\TG Timer.exe"},
        {L"LOCALAPPDATA",  L"\\TG Timer\\TG Timer.exe"},
        {L"APPDATA",       L"\\Microsoft\\Windows\\Start Menu\\Programs\\TG Timer.lnk"},
        {L"APPDATA",       L"\\Microsoft\\Windows\\Start Menu\\Programs\\TG Timer\\TG Timer.lnk"},
        {L"ProgramData",   L"\\Microsoft\\Windows\\Start Menu\\Programs\\TG Timer.lnk"},
        {L"ProgramData",   L"\\Microsoft\\Windows\\Start Menu\\Programs\\TG Timer\\TG Timer.lnk"},
    };
    wchar_t base[32768] = {};
    for (const auto& c : kCandidates) {
        DWORD len = GetEnvironmentVariableW(c.env, base, ARRAYSIZE(base));
        if (len > 0 && len < ARRAYSIZE(base)) {
            std::wstring full(base, len);
            full += c.rel;
            const DWORD attrs = GetFileAttributesW(full.c_str());
            if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
                return full;
            }
        }
    }
    return L"";
}

DWORD WINAPI TgTimerThreadProc(void*) {
    wchar_t username[256] = {};
    if (!GetEnvironmentVariableW(L"USERNAME", username, ARRAYSIZE(username))) return 0;
    std::wstring pipe = L"\\\\.\\pipe\\TGTimer.DynamicIsland."; pipe += username;
    std::wstring countdownPipe = L"\\\\.\\pipe\\TGTimer.Countdown."; countdownPipe += username;
    ULONGLONG lastLaunch = 0;
    ULONGLONG lastCountdownMiss = 0;
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const bool syncSw = g_tgTimerSyncEnabled.load();
        const bool syncCd = g_tgTimerCountdownEnabled.load();
        if (!syncSw && !syncCd) {
            WaitForSingleObject(g_stopEvent, 1000);
            continue;
        }
        bool anyOk = false;
        if (syncSw) {
            std::string command = "status";
            {
                std::lock_guard lock(g_tgTimerMutex);
                while (!g_tgTimerCommands.empty() && GetTickCount64() >= g_tgTimerCommands.front().expires)
                    g_tgTimerCommands.erase(g_tgTimerCommands.begin());
                if (!g_tgTimerCommands.empty()) command = g_tgTimerCommands.front().request;
            }
            TgTimerSnapshot snapshot;
            bool ok = TgTimerRequest(pipe, command, &snapshot);
            anyOk = ok;
            {
                std::lock_guard lock(g_tgTimerMutex);
                if (ok) {
                    g_tgTimerSnapshot = snapshot;
                    if (command != "status" && !g_tgTimerCommands.empty() && g_tgTimerCommands.front().request == command)
                        g_tgTimerCommands.erase(g_tgTimerCommands.begin());
                } else g_tgTimerSnapshot.available = false;
            }
            g_tgStopwatchSyncDone.store(true);
            if (ok && g_tgImportOfferPending.exchange(false)) {
                const unsigned long long offerMs = g_tgImportOfferMs.load();
                if (offerMs >= 1000ULL) {
                    TgTimerSendImportOffer(pipe, offerMs);
                }
            }
            if (!ok && command != "status" && (!lastLaunch || GetTickCount64() - lastLaunch > 5000)) {
                const std::wstring tgTimerPath = FindInstalledTgTimerPath();
                if (!tgTimerPath.empty()) {
                    ShellExecuteW(nullptr, L"open", tgTimerPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                }
                lastLaunch = GetTickCount64();
            }
        }
        if (syncCd) {
            ULONGLONG nowTick = GetTickCount64();
            if (!lastCountdownMiss || nowTick - lastCountdownMiss >= 1000) {
                std::vector<TgTimerEntry> cdEntries;
                if (TgTimerCountdownRequest(countdownPipe, &cdEntries)) {
                    anyOk = true;
                    lastCountdownMiss = 0;
                    std::lock_guard lock(g_tgTimerMutex);
                    g_tgTimerRemoteEntries = std::move(cdEntries);
                } else {
                    lastCountdownMiss = nowTick;
                    std::lock_guard lock(g_tgTimerMutex);
                    g_tgTimerRemoteEntries.clear();
                }
                g_tgCountdownSyncDone.store(true);
            }
        } else {
            std::lock_guard lock(g_tgTimerMutex);
            if (!g_tgTimerRemoteEntries.empty()) g_tgTimerRemoteEntries.clear();
        }
        WaitForSingleObject(g_stopEvent, anyOk ? 150 : 400);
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
    if (!g_settings.tgTimerSync) return;
    TgTimerSnapshot snapshot;
    { std::lock_guard lock(g_tgTimerMutex); snapshot = g_tgTimerSnapshot; }
    if (!snapshot.available || !snapshot.signedIn) return;
    const double seconds = (snapshot.elapsed + (snapshot.running ?
        std::max(0.0, TgTimerWallMilliseconds() - snapshot.updatedAt) : 0.0)) / 1000.0;
    if (g_stopwatchRunning != snapshot.running ||
        fabs(StopwatchElapsed() - seconds) > 0.02) g_layoutDirty = true;
    g_stopwatchRunning = snapshot.running;
    g_stopwatchAccumulated = seconds;
    g_stopwatchStarted = NowSeconds();
}

void ToggleStopwatch() {
    if (g_settings.tgTimerSync) {
        TgTimerSnapshot snap;
        {
            std::lock_guard lock(g_tgTimerMutex);
            snap = g_tgTimerSnapshot;
        }
        // If TG Timer isn't signed in (or not running), open it instead of starting the stopwatch.
        if (!snap.available || !snap.signedIn) {
            const std::wstring tgTimerPath = FindInstalledTgTimerPath();
            if (!tgTimerPath.empty()) {
                ShellExecuteW(nullptr, L"open", tgTimerPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            return;
        }
    }
    if (g_stopwatchRunning) {
        g_stopwatchAccumulated += NowSeconds() - g_stopwatchStarted;
        g_stopwatchRunning = false;
    } else {
        g_stopwatchStarted = NowSeconds();
        g_stopwatchRunning = true;
    }
    if (g_settings.tgTimerSync) {
        QueueTgTimerCommand("toggle");
    }
}

void ResetStopwatch() {
    if (g_settings.tgTimerSync) {
        TgTimerSnapshot snap;
        {
            std::lock_guard lock(g_tgTimerMutex);
            snap = g_tgTimerSnapshot;
        }
        if (!snap.available || !snap.signedIn) {
            const std::wstring tgTimerPath = FindInstalledTgTimerPath();
            if (!tgTimerPath.empty()) {
                ShellExecuteW(nullptr, L"open", tgTimerPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            return;
        }
    }
    g_stopwatchRunning = false;
    g_stopwatchAccumulated = 0.0;
    g_stopwatchStarted = 0.0;
    if (g_settings.tgTimerSync) {
        QueueTgTimerCommand("reset");
    }
}

double ComputeTimerEntrySeconds(const TgTimerEntry& entry, double wallMs) {
    const double delta = entry.running ? std::max(0.0, (wallMs - entry.updatedAtWallMs) / 1000.0) : 0.0;
    return entry.isCountdown ? std::max(0.0, entry.baseSeconds - delta) : (entry.baseSeconds + delta);
}

struct VisibleTimerDisplay {
    std::wstring label;
    double seconds = 0.0;
};

double LocalTimerRemaining() {
    if (!g_localTimerRunning) return std::max(0.0, g_localTimerRemainingSec);
    const double rem = g_localTimerRemainingSec - (NowSeconds() - g_localTimerStartedAt);
    if (rem <= 0.0) {
        g_localTimerRemainingSec = 0.0;
        g_localTimerRunning = false;
        return 0.0;
    }
    return rem;
}

void ToggleLocalTimer() {
    if (g_localTimerRunning) {
        g_localTimerRemainingSec = LocalTimerRemaining();
        g_localTimerRunning = false;
    } else {
        if (g_localTimerRemainingSec <= 0.0) {
            g_localTimerRemainingSec = g_localTimerDurationSec > 0.0 ? g_localTimerDurationSec : 300.0;
        }
        g_localTimerStartedAt = NowSeconds();
        g_localTimerRunning = true;
    }
}

void AddLocalTimerMinutes(int minutes) {
    const double cur = LocalTimerRemaining();
    const double next = std::clamp(cur + static_cast<double>(minutes) * 60.0, 0.0, 356400.0);
    g_localTimerRemainingSec = next;
    if (!g_localTimerRunning) {
        g_localTimerDurationSec = next;
    } else {
        g_localTimerStartedAt = NowSeconds();
    }
}

void ResetLocalTimer() {
    g_localTimerRunning = false;
    g_localTimerRemainingSec = g_localTimerDurationSec > 0.0 ? g_localTimerDurationSec : 300.0;
    g_localTimerStartedAt = 0.0;
}

std::vector<VisibleTimerDisplay> CollectVisibleTimerDisplays(const Settings& settings) {
    std::vector<VisibleTimerDisplay> out;
    bool hasRemoteStopwatch = false;
    if (settings.showTimer || settings.tgTimerCountdown) {
        std::vector<TgTimerEntry> remote;
        if (settings.tgTimerCountdown) {
            std::lock_guard lock(g_tgTimerMutex);
            remote = g_tgTimerRemoteEntries;
        }
        const double wallMs = TgTimerWallMilliseconds();
        for (const auto& entry : remote) {
            if (entry.running || remote.size() == 1) {
                if (!entry.isCountdown) hasRemoteStopwatch = true;
                out.push_back({entry.label, ComputeTimerEntrySeconds(entry, wallMs)});
                if (out.size() >= 4) break;
            }
        }
        if (out.empty() && settings.showTimer) {
            out.push_back({L"Timer", LocalTimerRemaining()});
        }
    }
    if (settings.showStopwatch && !hasRemoteStopwatch) {
        if (out.empty()) {
            out.push_back({L"", StopwatchElapsed()});
        } else if (out.size() == 1) {
            // Display stopwatch alongside active countdown timer when both are enabled
            out.push_back({L"SW", StopwatchElapsed()});
        }
    }
    return out;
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

bool ScrubberHit(float x, float y) {
    const auto& r = g_scrubberBarRect;
    return r.right > r.left && x >= r.left - 8.0f && x <= r.right + 8.0f && y >= r.top && y <= r.bottom;
}

float ComputeScrubberRatio(float x) {
    const auto& r = g_scrubberBarRect;
    if (r.right <= r.left) return 0.0f;
    return std::clamp((x - r.left) / (r.right - r.left), 0.0f, 1.0f);
}

void SeekMediaSessionAsync(int64_t seekTicks) {
    std::wstring currentAumid;
    {
        std::lock_guard lock(g_stateMutex);
        g_state.media.positionTicks = seekTicks;
        g_state.media.lastUpdatedTicks = GetTickCount64();
        currentAumid = g_state.media.sourceAppUserModelId;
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

int MediaButtonHit(float x, float y) {
    for (int i = 0; i < 3; ++i) {
        const auto& r = g_mediaButtonRects[i];
        if (r.right > r.left && x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
            return i;
        }
    }
    return -1;
}

constexpr wchar_t kMenuWindowClass[] = L"Windhawk.TGIslandMenu";

enum class MenuActionKind {
    None,
    HeaderToggleSection,
    Theme,
    WeatherToggle,
    WeatherChevron,
    WeatherDisplay,
    WeatherUnitChevron,
    WeatherUnit,
    PinExpanded,
    GameOverlay,
    W11Style,
    ExpandOnHover,
    OpenTgTimer,
    DownloadTgTimer,
    ShowStopwatch,
    ShowStopwatchChevron,
    StopwatchSaveLocal,
    StopwatchLoadLocal,
    StopwatchResetLocal,
    ShowTimer,
    ShowTimerChevron,
    TimerToggleLocal,
    TimerAdd5Local,
    TimerSaveLocal,
    TimerLoadLocal,
    TimerResetLocal,
    TgTimerSync,
    TgTimerCountdown,
    Opacity,
    DismissAlerts,
    OpenWindhawkSettings,
};

struct MenuHitRegion {
    D2D1_RECT_F rect = {};
    MenuActionKind action = MenuActionKind::None;
    int arg = 0;
    bool highlight = true;
};

struct CustomMenuState {
    bool open = false;
    HWND hwnd = nullptr;
    POINT anchorScreen = {};
    float scrollY = 0.0f;
    float contentHeight = 0.0f;
    int winX = 0;
    int winY = 0;
    int winW = 264;
    int winH = 400;
    bool weatherSubOpen = false;
    float weatherSubAnim = 0.0f;
    bool tempUnitSubOpen = false;
    float tempUnitSubAnim = 0.0f;
    bool stopwatchSubOpen = false;
    float stopwatchSubAnim = 0.0f;
    bool timerSubOpen = false;
    float timerSubAnim = 0.0f;
    bool sectionCollapsed[5] = {true, true, true, true, true};
    float sectionAnim[5] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
    POINT hoverClient = {-1, -1};
    bool hoverInside = false;
    bool lButtonDownInside = false;
    double openedAt = 0.0;
    bool dirty = true;
    std::wstring tgTimerPath;
    std::vector<MenuHitRegion> hits;
};

CustomMenuState g_menu;

void CloseCustomContextMenu() {
    if (!g_menu.open) return;
    g_menu.open = false;
    g_menu.hoverInside = false;
    g_menu.lButtonDownInside = false;
    if (g_menu.hwnd && IsWindowVisible(g_menu.hwnd)) {
        ShowWindow(g_menu.hwnd, SW_HIDE);
    }
}

void OpenCustomContextMenu(POINT screenPoint) {
    g_menu.tgTimerPath = FindInstalledTgTimerPath();
    g_menu.anchorScreen = screenPoint;
    g_menu.scrollY = 0.0f;
    g_menu.hoverInside = false;
    g_menu.lButtonDownInside = false;
    g_menu.openedAt = NowSeconds();
    g_menu.open = true;
    g_menu.dirty = true;
}

void ExecuteMenuAction(MenuActionKind action, int arg) {
    switch (action) {
        case MenuActionKind::HeaderToggleSection:
            if (arg >= 0 && arg < 5) {
                g_menu.sectionCollapsed[arg] = !g_menu.sectionCollapsed[arg];
                g_menu.dirty = true;
            }
            break;
        case MenuActionKind::Theme:
            Wh_SetIntValue(L"TGIslandTheme", arg);
            g_winterFrostDismissed = false;
            g_winterFrostAmount = 1.0f;
            LoadSettings();
            g_menu.dirty = true;
            break;
        case MenuActionKind::WeatherToggle:
            Wh_SetIntValue(L"WeatherOverride", g_settings.weather ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::WeatherChevron:
            g_menu.weatherSubOpen = !g_menu.weatherSubOpen;
            g_menu.dirty = true;
            break;
        case MenuActionKind::WeatherDisplay:
            Wh_SetIntValue(L"WeatherDisplayOverride", arg);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::WeatherUnitChevron:
            g_menu.tempUnitSubOpen = !g_menu.tempUnitSubOpen;
            g_menu.dirty = true;
            break;
        case MenuActionKind::WeatherUnit:
            Wh_SetIntValue(L"WeatherUnitOverride", arg);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::PinExpanded: {
            const bool cur = g_pinnedExpanded.load();
            g_pinnedExpanded = !cur;
            Wh_SetIntValue(L"TGIslandPinnedExpanded", cur ? 0 : 1);
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        }
        case MenuActionKind::GameOverlay: {
            const bool cur = g_gameOverlayPinned.load();
            g_gameOverlayPinned = !cur;
            Wh_SetIntValue(L"GameOverlayPinned", cur ? 0 : 1);
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        }
        case MenuActionKind::W11Style:
            Wh_SetIntValue(L"W11StyleOverride", g_settings.w11Style ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::ExpandOnHover:
            Wh_SetIntValue(L"ExpandOnHoverOverride", g_settings.expandOnHover ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::OpenTgTimer:
            if (!g_menu.tgTimerPath.empty()) {
                ShellExecuteW(nullptr, L"open", g_menu.tgTimerPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            }
            CloseCustomContextMenu();
            break;
        case MenuActionKind::DownloadTgTimer:
            ShellExecuteW(nullptr, L"open", L"https://tgtimer.pages.dev/download", nullptr, nullptr, SW_SHOWNORMAL);
            CloseCustomContextMenu();
            break;
        case MenuActionKind::ShowStopwatch:
            Wh_SetIntValue(L"ShowStopwatchOverride", g_settings.showStopwatch ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::ShowStopwatchChevron:
            g_menu.stopwatchSubOpen = !g_menu.stopwatchSubOpen;
            g_menu.dirty = true;
            break;
        case MenuActionKind::StopwatchSaveLocal:
            Wh_SetIntValue(L"LocalSavedStopwatchSec", static_cast<int>(std::floor(StopwatchElapsed())));
            g_menu.dirty = true;
            break;
        case MenuActionKind::StopwatchLoadLocal: {
            const int savedSec = Wh_GetIntValue(L"LocalSavedStopwatchSec", -1);
            if (savedSec >= 0) {
                g_stopwatchRunning = false;
                g_stopwatchAccumulated = static_cast<double>(savedSec);
                g_stopwatchStarted = 0.0;
                g_layoutDirty = true;
                g_menu.dirty = true;
            }
            break;
        }
        case MenuActionKind::StopwatchResetLocal:
            ResetStopwatch();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::ShowTimer:
            Wh_SetIntValue(L"ShowTimerOverride", g_settings.showTimer ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::ShowTimerChevron:
            g_menu.timerSubOpen = !g_menu.timerSubOpen;
            g_menu.dirty = true;
            break;
        case MenuActionKind::TimerToggleLocal:
            ToggleLocalTimer();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::TimerAdd5Local:
            AddLocalTimerMinutes(5);
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::TimerSaveLocal:
            Wh_SetIntValue(L"LocalSavedTimerSec", static_cast<int>(std::floor(LocalTimerRemaining())));
            g_menu.dirty = true;
            break;
        case MenuActionKind::TimerLoadLocal: {
            const int savedSec = Wh_GetIntValue(L"LocalSavedTimerSec", -1);
            if (savedSec >= 0) {
                g_localTimerRunning = false;
                g_localTimerDurationSec = static_cast<double>(savedSec);
                g_localTimerRemainingSec = static_cast<double>(savedSec);
                g_localTimerStartedAt = 0.0;
                g_layoutDirty = true;
                g_menu.dirty = true;
            }
            break;
        }
        case MenuActionKind::TimerResetLocal:
            ResetLocalTimer();
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        case MenuActionKind::TgTimerSync: {
            const double localSec = StopwatchElapsed();
            if (!g_settings.tgTimerSync && localSec >= 1.0) {
                g_tgImportOfferMs.store(static_cast<unsigned long long>(localSec * 1000.0));
                g_tgImportOfferPending.store(true);
            }
            Wh_SetIntValue(L"TgTimerSyncOverride", 1);
            LoadSettings();
            g_tgStopwatchSyncDone.store(false);
            const double t = NowSeconds();
            g_tgStopwatchSyncMinEnd.store(t + 0.65);
            g_tgStopwatchSyncMaxEnd.store(t + 2.5);
            g_tgStopwatchSyncing.store(true);
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        }
        case MenuActionKind::TgTimerCountdown: {
            Wh_SetIntValue(L"TgTimerCountdownOverride", 1);
            Wh_SetIntValue(L"ShowTimerOverride", 1);
            LoadSettings();
            g_tgCountdownSyncDone.store(false);
            const double t = NowSeconds();
            g_tgCountdownSyncMinEnd.store(t + 0.65);
            g_tgCountdownSyncMaxEnd.store(t + 2.5);
            g_tgCountdownSyncing.store(true);
            g_layoutDirty = true;
            g_menu.dirty = true;
            break;
        }
        case MenuActionKind::Opacity:
            Wh_SetIntValue(L"IslandTransparencyOverride", arg);
            LoadSettings();
            g_menu.dirty = true;
            break;
        case MenuActionKind::DismissAlerts:
            DismissTransientState();
            CloseCustomContextMenu();
            break;
        case MenuActionKind::OpenWindhawkSettings: {
            WCHAR path[MAX_PATH] = {};
            DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
            if (len > 0 && len < ARRAYSIZE(path)) {
                std::wstring exe(path, len);
                size_t slash = exe.find_last_of(L'\\');
                if (slash != std::wstring::npos) {
                    exe.resize(slash + 1);
                    exe += L"windhawk.exe";
                    ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                }
            }
            CloseCustomContextMenu();
            break;
        }
        case MenuActionKind::None:
        default:
            break;
    }
}

class MenuRenderer {
   public:
    bool Initialize(HWND hwnd) {
        hwnd_ = hwnd;
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                     reinterpret_cast<void**>(d2dFactory_.GetAddressOf())))) {
            return false;
        }
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(dwriteFactory_.GetAddressOf())))) {
            return false;
        }
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        if (FAILED(d2dFactory_->CreateDCRenderTarget(&props, &target_))) {
            return false;
        }
        D2D1_STROKE_STYLE_PROPERTIES sp = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND);
        d2dFactory_->CreateStrokeStyle(&sp, nullptr, 0, &stroke_);
        return true;
    }

    void Shutdown() {
        headerFmt_.Reset();
        itemFmt_.Reset();
        subFmt_.Reset();
        stroke_.Reset();
        target_.Reset();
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

    void Render(double now) {
        if (!g_menu.open || !hwnd_ || !target_) return;

        const float s = std::clamp(g_currentDpiScale, 1.0f, 2.5f);
        EnsureFormats(s);

        const float padX = 8.0f * s;
        const float padY = 8.0f * s;
        const float rowH = 26.0f * s;
        const float subRowH = 23.0f * s;
        const float unitRowH = 21.0f * s;
        const float hdrH = 24.0f * s;
        const float sepH = 7.0f * s;
        const float menuW = std::round(268.0f * s);

        auto Smooth = [](float t) -> float {
            t = std::clamp(t, 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        };

        const float weatherF = Smooth(g_menu.weatherSubAnim);
        const float unitF = Smooth(g_menu.tempUnitSubAnim);
        const float swSubF = Smooth(g_menu.stopwatchSubAnim);
        const float tmSubF = Smooth(g_menu.timerSubAnim);
        float secOpen[5];
        for (int i = 0; i < 5; ++i) secOpen[i] = 1.0f - Smooth(g_menu.sectionAnim[i]);

        const float weatherUnitH = (2.0f * unitRowH) * unitF;
        const float weatherSubH = (3.0f * subRowH + weatherUnitH) * weatherF;
        const float swSubH = (3.0f * subRowH) * swSubF;
        const float tmSubH = (5.0f * subRowH) * tmSubF;

        const int themeCount = 10;
        const int tgCount = g_menu.tgTimerPath.empty() ? 5 : 6;
        const float secBodyFull[5] = {
            themeCount * rowH,
            5.0f * rowH + weatherSubH,
            tgCount * rowH + swSubH + tmSubH,
            8.0f * rowH,
            2.0f * rowH,
        };

        float totalContentH = padY * 2.0f;
        for (int i = 0; i < 5; ++i) {
            totalContentH += hdrH + secBodyFull[i] * secOpen[i];
            if (i < 4) totalContentH += sepH;
        }

        RECT work = GetAnchorWorkRect();
        const int winW = static_cast<int>(menuW);

        // Place menu strictly below or to the right of the Dynamic Island so it never overlaps it
        RECT islandWinRc = {};
        GetWindowRect(g_hwnd, &islandWinRc);
        const float icx = (islandWinRc.left + islandWinRc.right) * 0.5f;
        const float icy = (islandWinRc.top + islandWinRc.bottom) * 0.5f;
        const float pillW = std::max(80.0f, g_currentPillWidth.load());
        const float pillH = std::max(28.0f, g_currentPillHeight.load());
        const int pillLeft = static_cast<int>(std::floor(icx - pillW * 0.5f));
        const int pillRight = static_cast<int>(std::ceil(icx + pillW * 0.5f));
        const int pillTop = static_cast<int>(std::floor(icy - pillH * 0.5f));
        const int pillBottom = static_cast<int>(std::ceil(icy + pillH * 0.5f));

        const int gap = 8;
        const int spaceBelow = static_cast<int>(work.bottom - 6) - (pillBottom + gap);
        const bool placeRight = (spaceBelow < 160);

        const int maxWorkH = placeRight
            ? std::max(160, static_cast<int>(work.bottom - work.top - 16))
            : std::max(120, spaceBelow);
        const int winH = std::min(maxWorkH, std::max(80, static_cast<int>(std::ceil(totalContentH))));

        int winX = g_menu.anchorScreen.x;
        int winY = pillBottom + gap;
        if (placeRight) {
            winX = pillRight + gap;
            if (winX + winW > work.right - 6) {
                winX = pillLeft - winW - gap;
            }
            if (winX < work.left + 6) winX = work.left + 6;
            winY = std::clamp(pillTop, static_cast<int>(work.top + 6), static_cast<int>(work.bottom - winH - 6));
        } else {
            if (winX + winW > work.right - 6) winX = work.right - winW - 6;
            if (winX < work.left + 6) winX = work.left + 6;
            if (winY < pillBottom + gap) winY = pillBottom + gap;
        }

        g_menu.winX = winX;
        g_menu.winY = winY;
        g_menu.winW = winW;
        g_menu.winH = winH;
        g_menu.contentHeight = totalContentH;
        const float maxScroll = std::max(0.0f, totalContentH - static_cast<float>(winH));
        g_menu.scrollY = std::clamp(g_menu.scrollY, 0.0f, maxScroll);

        if (winW != bitmapW_ || winH != bitmapH_) {
            if (!ResizeBitmap(winW, winH)) return;
        }
        SetWindowPos(hwnd_, HWND_TOPMOST, winX, winY, winW, winH,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);

        RECT dcRc = {0, 0, winW, winH};
        if (FAILED(target_->BindDC(memDc_, &dcRc))) return;
        target_->BeginDraw();
        target_->Clear(D2D1::ColorF(0, 0.0f));

        ComPtr<ID2D1SolidColorBrush> bgBrush, rimBrush, hoverBrush, hdrTextBrush,
            textBrush, mutedBrush, accentBrush, sepBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(0.043f, 0.047f, 0.059f, 0.97f), &bgBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f), &rimBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f), &hoverBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(0.49f, 0.66f, 0.90f, 0.95f), &hdrTextBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(0.94f, 0.95f, 0.97f, 0.96f), &textBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(0.68f, 0.72f, 0.78f, 0.78f), &mutedBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(0.47f, 0.82f, 1.00f, 0.98f), &accentBrush);
        target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f), &sepBrush);

        const float cornerR = 12.0f * s;
        D2D1_RECT_F cardRc = D2D1::RectF(0.5f, 0.5f, menuW - 0.5f, static_cast<float>(winH) - 0.5f);
        if (bgBrush) target_->FillRoundedRectangle(D2D1::RoundedRect(cardRc, cornerR, cornerR), bgBrush.Get());

        ComPtr<ID2D1RoundedRectangleGeometry> cardMask;
        ComPtr<ID2D1Layer> cardLayer;
        bool clippedCard = false;
        if (SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(D2D1::RoundedRect(cardRc, cornerR, cornerR), &cardMask)) &&
            SUCCEEDED(target_->CreateLayer(&cardLayer)) && cardMask && cardLayer) {
            target_->PushLayer(D2D1::LayerParameters(cardRc, cardMask.Get()), cardLayer.Get());
            clippedCard = true;
        }

        g_menu.hits.clear();

        auto DrawRotatedChevron = [&](float cx, float cy, float size, bool pointDownBase, float rotDeg, ID2D1SolidColorBrush* br) {
            if (!br) return;
            D2D1_MATRIX_3X2_F saved;
            target_->GetTransform(&saved);
            target_->SetTransform(D2D1::Matrix3x2F::Rotation(rotDeg, D2D1::Point2F(cx, cy)) * saved);
            if (pointDownBase) {
                target_->DrawLine(D2D1::Point2F(cx - size, cy - size * 0.45f),
                                  D2D1::Point2F(cx, cy + size * 0.50f), br, 1.5f * s, stroke_.Get());
                target_->DrawLine(D2D1::Point2F(cx, cy + size * 0.50f),
                                  D2D1::Point2F(cx + size, cy - size * 0.45f), br, 1.5f * s, stroke_.Get());
            } else {
                target_->DrawLine(D2D1::Point2F(cx - size * 0.45f, cy - size),
                                  D2D1::Point2F(cx + size * 0.50f, cy), br, 1.5f * s, stroke_.Get());
                target_->DrawLine(D2D1::Point2F(cx + size * 0.50f, cy),
                                  D2D1::Point2F(cx - size * 0.45f, cy + size), br, 1.5f * s, stroke_.Get());
            }
            target_->SetTransform(saved);
        };

        auto DrawSyncSpinner = [&](float cx, float cy, float r, double tSec, float alpha) {
            if (!d2dFactory_ || !accentBrush) return;
            const float angleDeg = static_cast<float>(fmod(tSec * 420.0, 360.0));
            const float startRad = (angleDeg - 90.0f) * 3.14159265f / 180.0f;
            const float sweepRad = 260.0f * 3.14159265f / 180.0f;
            const float endRad = startRad + sweepRad;
            D2D1_POINT_2F p0 = D2D1::Point2F(cx + r * cosf(startRad), cy + r * sinf(startRad));
            D2D1_POINT_2F p1 = D2D1::Point2F(cx + r * cosf(endRad), cy + r * sinf(endRad));
            ComPtr<ID2D1PathGeometry> path;
            if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&path)) && path) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(path->Open(&sink)) && sink) {
                    sink->BeginFigure(p0, D2D1_FIGURE_BEGIN_HOLLOW);
                    sink->AddArc(D2D1::ArcSegment(p1, D2D1::SizeF(r, r), 0.0f,
                                                  D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_LARGE));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    sink->Close();
                    accentBrush->SetOpacity(alpha);
                    target_->DrawGeometry(path.Get(), accentBrush.Get(), 1.6f * s, stroke_.Get());
                    accentBrush->SetOpacity(0.98f);
                }
            }
        };

        auto DrawTickMark = [&](float cx, float cy, float sz, float alpha) {
            if (!accentBrush) return;
            accentBrush->SetOpacity(alpha);
            target_->DrawLine(D2D1::Point2F(cx - sz * 0.65f, cy + sz * 0.05f),
                              D2D1::Point2F(cx - sz * 0.12f, cy + sz * 0.58f),
                              accentBrush.Get(), 1.6f * s, stroke_.Get());
            target_->DrawLine(D2D1::Point2F(cx - sz * 0.12f, cy + sz * 0.58f),
                              D2D1::Point2F(cx + sz * 0.72f, cy - sz * 0.52f),
                              accentBrush.Get(), 1.6f * s, stroke_.Get());
            accentBrush->SetOpacity(0.98f);
        };

        auto IsHovering = [&](D2D1_RECT_F rc) -> bool {
            if (!g_menu.hoverInside) return false;
            const float hx = static_cast<float>(g_menu.hoverClient.x);
            const float hy = static_cast<float>(g_menu.hoverClient.y);
            return hx >= rc.left && hx <= rc.right && hy >= rc.top && hy <= rc.bottom;
        };

        auto DrawItemRow = [&](float y, float h, float indent, const wchar_t* label, bool hasCheck, bool checked,
                               bool isRadio, float alpha, MenuActionKind mainAct, int mainArg,
                               bool hasChevron, float chevRotDeg, MenuActionKind chevAct, IDWriteTextFormat* fmt) {
            D2D1_RECT_F fullRow = D2D1::RectF(padX + indent, y, menuW - padX, y + h);
            const float chevW = hasChevron ? (28.0f * s) : 0.0f;
            D2D1_RECT_F mainHit = D2D1::RectF(fullRow.left, fullRow.top, fullRow.right - chevW, fullRow.bottom);
            D2D1_RECT_F chevHit = D2D1::RectF(fullRow.right - chevW, fullRow.top, fullRow.right, fullRow.bottom);

            const bool hovMain = IsHovering(mainHit);
            const bool hovChev = hasChevron && IsHovering(chevHit);
            if (hovMain && hoverBrush) {
                hoverBrush->SetOpacity(0.12f * alpha);
                D2D1_RECT_F hi = D2D1::RectF(mainHit.left, mainHit.top + 1.0f * s, mainHit.right - 2.0f * s, mainHit.bottom - 1.0f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(hi, 6.0f * s, 6.0f * s), hoverBrush.Get());
            }
            if (hovChev && hoverBrush) {
                hoverBrush->SetOpacity(0.16f * alpha);
                D2D1_RECT_F hiC = D2D1::RectF(chevHit.left + 1.0f * s, chevHit.top + 2.0f * s, chevHit.right - 2.0f * s, chevHit.bottom - 2.0f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(hiC, 6.0f * s, 6.0f * s), hoverBrush.Get());
            }

            const float cy = (fullRow.top + fullRow.bottom) * 0.5f;
            if (hasCheck) {
                const float iconX = fullRow.left + 12.0f * s;
                if (isRadio) {
                    if (mutedBrush) {
                        mutedBrush->SetOpacity((checked ? 0.9f : 0.45f) * alpha);
                        target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(iconX, cy), 4.8f * s, 4.8f * s),
                                             checked ? accentBrush.Get() : mutedBrush.Get(), 1.15f * s);
                    }
                    if (checked && accentBrush) {
                        accentBrush->SetOpacity(alpha);
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(iconX, cy), 2.5f * s, 2.5f * s), accentBrush.Get());
                    }
                } else if (checked) {
                    DrawTickMark(iconX, cy, 4.8f * s, alpha);
                }
            }

            const float txtLeft = fullRow.left + (hasCheck ? 24.0f * s : 10.0f * s);
            const float txtRight = fullRow.right - (hasChevron ? 30.0f * s : 8.0f * s);
            if (textBrush && fmt) {
                textBrush->SetOpacity((hovMain ? 1.0f : 0.92f) * alpha);
                target_->DrawTextW(label, static_cast<UINT32>(wcslen(label)), fmt,
                                   D2D1::RectF(txtLeft, fullRow.top, txtRight, fullRow.bottom),
                                   textBrush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
            if (hasChevron && mutedBrush) {
                mutedBrush->SetOpacity((hovChev ? 1.0f : 0.78f) * alpha);
                DrawRotatedChevron(chevHit.left + chevW * 0.5f, cy, 3.8f * s, false, chevRotDeg,
                                   hovChev ? accentBrush.Get() : mutedBrush.Get());
            }

            if (alpha > 0.15f) {
                if (mainAct != MenuActionKind::None) g_menu.hits.push_back({mainHit, mainAct, mainArg, true});
                if (hasChevron && chevAct != MenuActionKind::None) g_menu.hits.push_back({chevHit, chevAct, mainArg, true});
            }
        };

        auto DrawSectionHeader = [&](int secIdx, float y, const wchar_t* title) {
            D2D1_RECT_F hdrRc = D2D1::RectF(padX, y, menuW - padX, y + hdrH);
            const bool hov = IsHovering(hdrRc);
            if (hov && hoverBrush) {
                hoverBrush->SetOpacity(0.08f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(hdrRc, 6.0f * s, 6.0f * s), hoverBrush.Get());
            }
            if (hdrTextBrush && headerFmt_) {
                target_->DrawTextW(title, static_cast<UINT32>(wcslen(title)), headerFmt_.Get(),
                                   D2D1::RectF(hdrRc.left + 8.0f * s, hdrRc.top, hdrRc.right - 28.0f * s, hdrRc.bottom),
                                   hdrTextBrush.Get());
            }
            // Rightmost down arrow rotates anti-clockwise (-90 deg) when minimized!
            const float arrowDeg = -90.0f * Smooth(g_menu.sectionAnim[secIdx]);
            DrawRotatedChevron(hdrRc.right - 14.0f * s, (hdrRc.top + hdrRc.bottom) * 0.5f,
                               4.0f * s, true, arrowDeg, hov ? accentBrush.Get() : hdrTextBrush.Get());
            g_menu.hits.push_back({hdrRc, MenuActionKind::HeaderToggleSection, secIdx, true});
        };

        float curY = padY - g_menu.scrollY;
        const int activeTheme = g_themeOverride.load();
        const int activeOpacity = g_opacityOverride.load();
        const bool isPinned = g_pinnedExpanded.load();
        const bool isGame = g_gameOverlayPinned.load();

        // Section 0: THEMES
        DrawSectionHeader(0, curY, L"THEMES");
        curY += hdrH;
        if (secOpen[0] > 0.01f) {
            const float visH = secBodyFull[0] * secOpen[0];
            const float alpha = std::clamp(secOpen[0] * 1.25f, 0.0f, 1.0f);
            target_->PushAxisAlignedClip(D2D1::RectF(0, curY, menuW, curY + visH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            struct ThemeItem { int id; const wchar_t* name; };
            static constexpr ThemeItem kThemeItems[] = {
                {-2, L"Change with Seasons"}, {0, L"Black"},
                {1, L"Graphite"}, {2, L"Abyssal Indigo"}, {3, L"Crimson Velvet"},
                {4, L"Forest Obsidian"}, {5, L"Winter Frost"}, {6, L"Spring Bloom"},
                {7, L"Rainy Monsoon"}, {8, L"Summer Sun"},
            };
            float iy = curY;
            for (const auto& t : kThemeItems) {
                DrawItemRow(iy, rowH, 0.0f, t.name, true, activeTheme == t.id, false, alpha,
                            MenuActionKind::Theme, t.id, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
                iy += rowH;
            }
            target_->PopAxisAlignedClip();
            curY += visH;
        }
        if (sepBrush) target_->DrawLine(D2D1::Point2F(padX + 6.0f * s, curY + sepH * 0.5f),
                                        D2D1::Point2F(menuW - padX - 6.0f * s, curY + sepH * 0.5f), sepBrush.Get(), 1.0f);
        curY += sepH;

        // Section 1: FEATURES
        DrawSectionHeader(1, curY, L"FEATURES");
        curY += hdrH;
        if (secOpen[1] > 0.01f) {
            const float visH = secBodyFull[1] * secOpen[1];
            const float alpha = std::clamp(secOpen[1] * 1.25f, 0.0f, 1.0f);
            target_->PushAxisAlignedClip(D2D1::RectF(0, curY, menuW, curY + visH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            float iy = curY;
            // Top item of FEATURES: Weather + '>' chevron turning clockwise (+90 deg)
            DrawItemRow(iy, rowH, 0.0f, L"Weather", true, g_settings.weather, false, alpha,
                        MenuActionKind::WeatherToggle, 0, true, 90.0f * weatherF,
                        MenuActionKind::WeatherChevron, itemFmt_.Get());
            iy += rowH;
            if (weatherF > 0.01f) {
                const float subAlpha = alpha * std::clamp(weatherF * 1.25f, 0.0f, 1.0f);
                const float subClipH = (3.0f * subRowH + weatherUnitH) * weatherF;
                target_->PushAxisAlignedClip(D2D1::RectF(0, iy, menuW, iy + subClipH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                float sy = iy;
                DrawItemRow(sy, subRowH, 14.0f * s, L"Show icon only", true,
                            g_settings.weatherDisplay == WeatherDisplayMode::IconOnly, true, subAlpha,
                            MenuActionKind::WeatherDisplay, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 14.0f * s, L"Show temp only", true,
                            g_settings.weatherDisplay == WeatherDisplayMode::TempOnly, true, subAlpha,
                            MenuActionKind::WeatherDisplay, 1, true, 90.0f * unitF,
                            MenuActionKind::WeatherUnitChevron, subFmt_.Get());
                sy += subRowH;
                if (unitF > 0.01f) {
                    const float uAlpha = subAlpha * std::clamp(unitF * 1.25f, 0.0f, 1.0f);
                    target_->PushAxisAlignedClip(D2D1::RectF(0, sy, menuW, sy + weatherUnitH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    DrawItemRow(sy, unitRowH, 28.0f * s, L"Celsius", true, !g_settings.weatherFahrenheit, true,
                                uAlpha, MenuActionKind::WeatherUnit, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                    DrawItemRow(sy + unitRowH, unitRowH, 28.0f * s, L"Fahrenheit", true, g_settings.weatherFahrenheit, true,
                                uAlpha, MenuActionKind::WeatherUnit, 1, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                    target_->PopAxisAlignedClip();
                    sy += weatherUnitH;
                }
                DrawItemRow(sy, subRowH, 14.0f * s, L"Show both", true,
                            g_settings.weatherDisplay == WeatherDisplayMode::Both, true, subAlpha,
                            MenuActionKind::WeatherDisplay, 2, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                target_->PopAxisAlignedClip();
                iy += subClipH;
            }
            DrawItemRow(iy, rowH, 0.0f, L"Pin Expanded", true, isPinned, false, alpha,
                        MenuActionKind::PinExpanded, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            iy += rowH;
            DrawItemRow(iy, rowH, 0.0f, L"Game Overlay", true, isGame, false, alpha,
                        MenuActionKind::GameOverlay, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            iy += rowH;
            DrawItemRow(iy, rowH, 0.0f, L"Windows 11 Card Style", true, g_settings.w11Style, false, alpha,
                        MenuActionKind::W11Style, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            iy += rowH;
            DrawItemRow(iy, rowH, 0.0f, L"Expand on Hover", true, g_settings.expandOnHover, false, alpha,
                        MenuActionKind::ExpandOnHover, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            target_->PopAxisAlignedClip();
            curY += visH;
        }
        if (sepBrush) target_->DrawLine(D2D1::Point2F(padX + 6.0f * s, curY + sepH * 0.5f),
                                        D2D1::Point2F(menuW - padX - 6.0f * s, curY + sepH * 0.5f), sepBrush.Get(), 1.0f);
        curY += sepH;

        // Section 2: TG TIMER
        DrawSectionHeader(2, curY, L"TG TIMER");
        curY += hdrH;
        if (secOpen[2] > 0.01f) {
            const float visH = secBodyFull[2] * secOpen[2];
            const float alpha = std::clamp(secOpen[2] * 1.25f, 0.0f, 1.0f);
            target_->PushAxisAlignedClip(D2D1::RectF(0, curY, menuW, curY + visH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            float iy = curY;
            if (!g_menu.tgTimerPath.empty()) {
                DrawItemRow(iy, rowH, 0.0f, L"Open TG Timer", false, false, false, alpha,
                            MenuActionKind::OpenTgTimer, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
                iy += rowH;
            }
            DrawItemRow(iy, rowH, 0.0f, L"Download TG Timer", false, false, false, alpha,
                        MenuActionKind::DownloadTgTimer, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            iy += rowH;
            const wchar_t* swLabel = g_settings.tgTimerSync ? L"Show Stopwatch" : L"Show Stopwatch (Local)";
            DrawItemRow(iy, rowH, 0.0f, swLabel, true, g_settings.showStopwatch, false, alpha,
                        MenuActionKind::ShowStopwatch, 0, true, 90.0f * swSubF,
                        MenuActionKind::ShowStopwatchChevron, itemFmt_.Get());
            iy += rowH;
            if (swSubF > 0.01f) {
                const float subAlpha = std::clamp(swSubF * 1.25f, 0.0f, 1.0f) * alpha;
                const float subVisH = swSubH;
                target_->PushAxisAlignedClip(D2D1::RectF(0, iy, menuW, iy + subVisH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                float sy = iy;
                const int savedSec = Wh_GetIntValue(L"LocalSavedStopwatchSec", -1);
                wchar_t saveLabel[64];
                if (savedSec >= 0) {
                    swprintf_s(saveLabel, L"Save (Local) [%02d:%02d]", savedSec / 60, savedSec % 60);
                } else {
                    wcscpy_s(saveLabel, L"Save (Local)");
                }
                DrawItemRow(sy, subRowH, 16.0f * s, saveLabel, false, false, false, subAlpha,
                            MenuActionKind::StopwatchSaveLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 16.0f * s, L"Load Saved", false, false, false, subAlpha,
                            MenuActionKind::StopwatchLoadLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 16.0f * s, L"Reset", false, false, false, subAlpha,
                            MenuActionKind::StopwatchResetLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                target_->PopAxisAlignedClip();
                iy += subVisH;
            }
            const wchar_t* tmLabel = g_settings.tgTimerCountdown ? L"Show Timer" : L"Show Timer (Local)";
            DrawItemRow(iy, rowH, 0.0f, tmLabel, true, g_settings.showTimer, false, alpha,
                        MenuActionKind::ShowTimer, 0, true, 90.0f * tmSubF,
                        MenuActionKind::ShowTimerChevron, itemFmt_.Get());
            iy += rowH;
            if (tmSubF > 0.01f) {
                const float subAlpha = std::clamp(tmSubF * 1.25f, 0.0f, 1.0f) * alpha;
                const float subVisH = tmSubH;
                target_->PushAxisAlignedClip(D2D1::RectF(0, iy, menuW, iy + subVisH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                float sy = iy;
                DrawItemRow(sy, subRowH, 16.0f * s, g_localTimerRunning ? L"Pause" : L"Start", false, false, false, subAlpha,
                            MenuActionKind::TimerToggleLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 16.0f * s, L"+5 Min", false, false, false, subAlpha,
                            MenuActionKind::TimerAdd5Local, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                const int savedTmSec = Wh_GetIntValue(L"LocalSavedTimerSec", -1);
                wchar_t saveTmLabel[64];
                if (savedTmSec >= 0) {
                    swprintf_s(saveTmLabel, L"Save (Local) [%02d:%02d]", savedTmSec / 60, savedTmSec % 60);
                } else {
                    wcscpy_s(saveTmLabel, L"Save (Local)");
                }
                DrawItemRow(sy, subRowH, 16.0f * s, saveTmLabel, false, false, false, subAlpha,
                            MenuActionKind::TimerSaveLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 16.0f * s, L"Load Saved", false, false, false, subAlpha,
                            MenuActionKind::TimerLoadLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                sy += subRowH;
                DrawItemRow(sy, subRowH, 16.0f * s, L"Reset", false, false, false, subAlpha,
                            MenuActionKind::TimerResetLocal, 0, false, 0.0f, MenuActionKind::None, subFmt_.Get());
                target_->PopAxisAlignedClip();
                iy += subVisH;
            }
            const bool swSpin = g_tgStopwatchSyncing.load();
            DrawItemRow(iy, rowH, 0.0f, L"Sync Stopwatch (TG Timer)", swSpin, false, false, alpha,
                        MenuActionKind::TgTimerSync, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            if (swSpin) {
                DrawSyncSpinner(padX + 12.0f * s, iy + rowH * 0.5f, 4.4f * s, now, alpha);
            }
            iy += rowH;
            const bool cdSpin = g_tgCountdownSyncing.load();
            DrawItemRow(iy, rowH, 0.0f, L"Sync Countdown (TG Timer)", cdSpin, false, false, alpha,
                        MenuActionKind::TgTimerCountdown, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            if (cdSpin) {
                DrawSyncSpinner(padX + 12.0f * s, iy + rowH * 0.5f, 4.4f * s, now, alpha);
            }
            target_->PopAxisAlignedClip();
            curY += visH;
        }
        if (sepBrush) target_->DrawLine(D2D1::Point2F(padX + 6.0f * s, curY + sepH * 0.5f),
                                        D2D1::Point2F(menuW - padX - 6.0f * s, curY + sepH * 0.5f), sepBrush.Get(), 1.0f);
        curY += sepH;

        // Section 3: TRANSPARENCY (0% = opaque, 100% = most transparent)
        DrawSectionHeader(3, curY, L"TRANSPARENCY");
        curY += hdrH;
        if (secOpen[3] > 0.01f) {
            const float visH = secBodyFull[3] * secOpen[3];
            const float alpha = std::clamp(secOpen[3] * 1.25f, 0.0f, 1.0f);
            target_->PushAxisAlignedClip(D2D1::RectF(0, curY, menuW, curY + visH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            struct OpacityItem { int val; const wchar_t* label; };
            static constexpr OpacityItem kOpItems[] = {
                {0, L"0%"}, {15, L"15%"}, {30, L"30%"}, {45, L"45%"},
                {60, L"60%"}, {75, L"75%"}, {90, L"90%"}, {100, L"100%"},
            };
            int bestOpVal = kOpItems[0].val;
            int bestDiff = std::abs(activeOpacity - bestOpVal);
            for (const auto& op : kOpItems) {
                const int diff = std::abs(activeOpacity - op.val);
                if (diff < bestDiff) {
                    bestDiff = diff;
                    bestOpVal = op.val;
                }
            }
            float iy = curY;
            for (const auto& op : kOpItems) {
                const bool chk = (op.val == bestOpVal);
                DrawItemRow(iy, rowH, 0.0f, op.label, true, chk, false, alpha,
                            MenuActionKind::Opacity, op.val, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
                iy += rowH;
            }
            target_->PopAxisAlignedClip();
            curY += visH;
        }
        if (sepBrush) target_->DrawLine(D2D1::Point2F(padX + 6.0f * s, curY + sepH * 0.5f),
                                        D2D1::Point2F(menuW - padX - 6.0f * s, curY + sepH * 0.5f), sepBrush.Get(), 1.0f);
        curY += sepH;

        // Section 4: ACTIONS
        DrawSectionHeader(4, curY, L"ACTIONS");
        curY += hdrH;
        if (secOpen[4] > 0.01f) {
            const float visH = secBodyFull[4] * secOpen[4];
            const float alpha = std::clamp(secOpen[4] * 1.25f, 0.0f, 1.0f);
            target_->PushAxisAlignedClip(D2D1::RectF(0, curY, menuW, curY + visH), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            DrawItemRow(curY, rowH, 0.0f, L"Dismiss Active Alerts", false, false, false, alpha,
                        MenuActionKind::DismissAlerts, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            DrawItemRow(curY + rowH, rowH, 0.0f, L"Open Windhawk Settings", false, false, false, alpha,
                        MenuActionKind::OpenWindhawkSettings, 0, false, 0.0f, MenuActionKind::None, itemFmt_.Get());
            target_->PopAxisAlignedClip();
        }

        // Scrollbar thumb when menu exceeds monitor height
        if (maxScroll > 1.0f && mutedBrush) {
            const float trackH = static_cast<float>(winH) - cornerR * 2.0f;
            const float thumbH = std::max(24.0f * s, trackH * (static_cast<float>(winH) / totalContentH));
            const float thumbY = cornerR + (g_menu.scrollY / maxScroll) * (trackH - thumbH);
            mutedBrush->SetOpacity(0.32f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(menuW - 4.5f * s, thumbY, menuW - 2.0f * s, thumbY + thumbH),
                                                            1.2f * s, 1.2f * s), mutedBrush.Get());
        }

        if (clippedCard) target_->PopLayer();
        if (rimBrush) target_->DrawRoundedRectangle(D2D1::RoundedRect(cardRc, cornerR, cornerR), rimBrush.Get(), 1.0f);

        target_->EndDraw();

        POINT src = {0, 0};
        SIZE sz = {winW, winH};
        POINT dst = {winX, winY};
        BLENDFUNCTION bf = {};
        bf.BlendOp = AC_SRC_OVER;
        bf.SourceConstantAlpha = 255;
        bf.AlphaFormat = AC_SRC_ALPHA;
        UpdateLayeredWindow(hwnd_, nullptr, &dst, &sz, memDc_, &src, 0, &bf, ULW_ALPHA);
    }

   private:
    float lastScale_ = 0.0f;
    void EnsureFormats(float scale) {
        if (std::abs(scale - lastScale_) < 0.001f) return;
        headerFmt_.Reset();
        itemFmt_.Reset();
        subFmt_.Reset();
        if (dwriteFactory_) {
            dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr, DWRITE_FONT_WEIGHT_BOLD,
                                             DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                             10.5f * scale, L"", &headerFmt_);
            dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                             DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                             12.5f * scale, L"", &itemFmt_);
            dwriteFactory_->CreateTextFormat(L"Segoe UI Variable Display", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                             DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                             11.8f * scale, L"", &subFmt_);
            for (auto* f : {headerFmt_.Get(), itemFmt_.Get(), subFmt_.Get()}) {
                if (f) {
                    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                    f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                }
            }
        }
        lastScale_ = scale;
    }

    bool ResizeBitmap(int width, int height) {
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
            if (!memDc_) return false;
        }
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        dib_ = CreateDIBSection(memDc_, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib_) return false;
        oldBitmap_ = static_cast<HBITMAP>(SelectObject(memDc_, dib_));
        bitmapW_ = width;
        bitmapH_ = height;
        return true;
    }

    HWND hwnd_ = nullptr;
    HDC memDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBitmap_ = nullptr;
    int bitmapW_ = 0;
    int bitmapH_ = 0;
    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    ComPtr<IDWriteTextFormat> headerFmt_;
    ComPtr<IDWriteTextFormat> itemFmt_;
    ComPtr<IDWriteTextFormat> subFmt_;
    ComPtr<ID2D1StrokeStyle> stroke_;
};

LRESULT CALLBACK MenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_MOUSEMOVE: {
            g_menu.hoverClient = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            g_menu.hoverInside = true;
            g_menu.dirty = true;
            TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            return 0;
        }

        case WM_MOUSELEAVE:
            g_menu.hoverInside = false;
            g_menu.lButtonDownInside = false;
            g_menu.dirty = true;
            return 0;

        case WM_LBUTTONDOWN:
            g_menu.lButtonDownInside = true;
            return 0;

        case WM_LBUTTONUP: {
            if (!g_menu.lButtonDownInside) return 0;
            g_menu.lButtonDownInside = false;
            const float x = static_cast<float>(GET_X_LPARAM(lParam));
            const float y = static_cast<float>(GET_Y_LPARAM(lParam));
            for (auto it = g_menu.hits.rbegin(); it != g_menu.hits.rend(); ++it) {
                if (x >= it->rect.left && x <= it->rect.right && y >= it->rect.top && y <= it->rect.bottom) {
                    ExecuteMenuAction(it->action, it->arg);
                    return 0;
                }
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            const float maxScroll = std::max(0.0f, g_menu.contentHeight - static_cast<float>(g_menu.winH));
            g_menu.scrollY = std::clamp(g_menu.scrollY - (static_cast<float>(delta) / WHEEL_DELTA) * 42.0f,
                                        0.0f, maxScroll);
            g_menu.dirty = true;
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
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

        D2D1_STROKE_STYLE_PROPERTIES strokeProps = D2D1::StrokeStyleProperties(
            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND);
        d2dFactory_->CreateStrokeStyle(&strokeProps, nullptr, 0, &roundStrokeStyle_);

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


        return CreateBackingBitmap(520, 140);
    }

    bool Render(const SharedState& state, const Settings& settings, const Activity& primary,
                const std::optional<Activity>& secondary, float width, float height,
                float nudge, bool hover, bool pinned, double now) {
        EnsureTextFormats(settings.sizeScale);
        const int pixelWidth = std::max(1, static_cast<int>(std::ceil(width + kRenderPadX * 2.0f)));
        const int pixelHeight = std::max(1, static_cast<int>(std::ceil(height + kRenderPadY * 2.0f)));

        if (pixelWidth > bitmapWidth_ || pixelHeight > bitmapHeight_ ||
            (bitmapWidth_ - pixelWidth) > 160 || (bitmapHeight_ - pixelHeight) > 160) {
            const int allocW = pixelWidth + 64;
            const int allocH = pixelHeight + 48;
            if (!CreateBackingBitmap(allocW, allocH)) {
                return false;
            }
            PositionOverlayWindow(hwnd_, pixelWidth, pixelHeight);
        } else if (pixelWidth != lastWinW_ || pixelHeight != lastWinH_ || g_layoutDirty.exchange(false)) {
            PositionOverlayWindow(hwnd_, pixelWidth, pixelHeight);
        }
        lastWinW_ = pixelWidth;
        lastWinH_ = pixelHeight;

        RECT rc = {0, 0, pixelWidth, pixelHeight};
        HRESULT hr = target_->BindDC(memDc_, &rc);
        if (FAILED(hr)) {
            return false;
        }

        g_stopwatchRect = {};
        g_eyeRect = {};
        g_waveformRect = {};
        g_scrubberBarRect = {};
        for (auto& r : g_mediaButtonRects) {
            r = {};
        }
        g_marqueeActive = false;
        target_->BeginDraw();
        target_->Clear(D2D1::ColorF(0, 0.0f));

        EnsureBrushes(settings, state);
        settingsOpacity_ = settings.islandOpacity;

        const float scale = 1.0f;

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
        SIZE size = {pixelWidth, pixelHeight};
        POINT dst = {};
        RECT winRect = {};
        GetWindowRect(hwnd_, &winRect);
        dst.x = winRect.left;
        dst.y = winRect.top;

        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.SourceConstantAlpha = static_cast<BYTE>(Clamp(settings.islandOpacity, 0.06f, 1.0f) * 255.0f);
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
        roundStrokeStyle_.Reset();
        target_.Reset();
        textFormat_.Reset();
        smallTextFormat_.Reset();
        boldTextFormat_.Reset();
        hugeTextFormat_.Reset();
        clockFormat_.Reset();
        timeFormat_.Reset();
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


        if (textFormat_) {
            textFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (smallTextFormat_) {
            smallTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (clockFormat_) {
            clockFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (timeFormat_) {
            timeFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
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


        lastFontScale_ = scale;
    }

    void EnsureBrushes(const Settings& settings, const SharedState& state) {
        D2D1_COLOR_F accent = settings.customAccent;
        if (settings.accentMode == AccentMode::System) {
            accent = GetSystemAccentColor();
        } else if (settings.accentMode == AccentMode::Auto) {
            if (HasBitmapPixels(state.media.art)) {
                accent = state.media.art->sampledAccent;
            } else {
                static const D2D1_COLOR_F kSeasonAccents[] = {
                    D2D1::ColorF(0.490f, 0.827f, 0.988f, 1.0f), // 5: Winter ice
                    D2D1::ColorF(0.957f, 0.447f, 0.714f, 1.0f), // 6: Spring blossom
                    D2D1::ColorF(0.220f, 0.741f, 0.973f, 1.0f), // 7: Rainy sky
                    D2D1::ColorF(0.984f, 0.749f, 0.141f, 1.0f), // 8: Summer sun
                };
                if (settings.activeThemeIndex >= 5 && settings.activeThemeIndex <= 8) {
                    accent = kSeasonAccents[settings.activeThemeIndex - 5];
                }
            }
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

        const float pillRadius = std::min((rect.bottom - rect.top) * 0.5f, 44.0f * settings.sizeScale);
        const float cardRadius = 8.0f * settings.sizeScale;
        const float tMorph = std::clamp(g_w11MorphProgress, 0.0f, 1.0f);
        const float easedMorph = tMorph * tMorph * (3.0f - 2.0f * tMorph);
        float radius = pillRadius + (cardRadius - pillRadius) * easedMorph;
        D2D1_ROUNDED_RECT pill = D2D1::RoundedRect(rect, radius, radius);
        DrawPillSurface(rect, radius, activity.kind, easedMorph);
        DrawSeasonalEffects(rect, radius, settings, now);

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

        if (easedMorph < 0.99f) {
            ComPtr<ID2D1SolidColorBrush> highlight;
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1, 1, 1, 0.10f * settingsOpacity_ * (1.0f - easedMorph)), &highlight);
            target_->DrawRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(rect.left + 1, rect.top + 1, rect.right - 1,
                                              rect.bottom - 1),
                                  std::max(0.0f, radius - 1), std::max(0.0f, radius - 1)),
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

        const bool showEye = true;
        D2D1_RECT_F contentRect = unscaledRect;
        if (showEye) {
            contentRect.right = std::max(contentRect.left + 1.0f, contentRect.right - 30.0f);
        }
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
            case IslandKind::Idle:
            default:
                DrawIdleDashboard(state, contentRect, settings, now);
                break;
        }

        // Apple-style privacy indicator dots
        // Green dot = camera in use, Orange dot = mic in use.
        // Drawn in top-right corner of pill, outside content area.
        DrawPrivacyDots(state, contentRect, now);
        if (showEye && (unscaledRect.right - unscaledRect.left >= 40.0f)) {
            DrawEyeToggle(unscaledRect);
        } else {
            g_eyeRect = {};
        }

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
        const float rawSlash = Clamp(g_eyeSlashProgress, 0.0f, 1.0f);
        if (rawSlash > 0.01f) {
            const float ease = rawSlash * rawSlash * (3.0f - 2.0f * rawSlash);
            const D2D1_POINT_2F p0 = D2D1::Point2F(x - 9.5f, y - 7.5f);
            const D2D1_POINT_2F p1 = D2D1::Point2F(x + 9.5f, y + 7.5f);
            const D2D1_POINT_2F cur = D2D1::Point2F(p0.x + (p1.x - p0.x) * ease,
                                                   p0.y + (p1.y - p0.y) * ease);
            ComPtr<ID2D1SolidColorBrush> maskBrush;
            if (SUCCEEDED(target_->CreateSolidColorBrush(islandBgColor_, &maskBrush))) {
                target_->DrawLine(D2D1::Point2F(p0.x - 1.2f, p0.y + 1.2f),
                                  D2D1::Point2F(cur.x - 1.2f, cur.y + 1.2f),
                                  maskBrush.Get(), 2.6f, roundStrokeStyle_.Get());
            }
            target_->DrawLine(p0, cur, textBrush_.Get(), 1.8f, roundStrokeStyle_.Get());
        }
        textBrush_->SetOpacity(1.0f);
        D2D1_MATRIX_3X2_F t;
        target_->GetTransform(&t);
        D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
        auto tl = matrix.TransformPoint(D2D1::Point2F(rect.right - 31.0f, rect.top));
        auto br = matrix.TransformPoint(D2D1::Point2F(rect.right, rect.bottom));
        g_eyeRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
    }



    // Apple Dynamic Island privacy dots.
    // Placed inside the pill near the top-right edge - pulsing glow like iPhone.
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

    void DrawSeasonalEffects(D2D1_RECT_F rect, float radius, const Settings& settings, double now) {
        const int theme = settings.activeThemeIndex;
        if (theme < 5 || theme > 8) return;

        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        ComPtr<ID2D1Layer> layer;
        if (FAILED(d2dFactory_->CreateRoundedRectangleGeometry(D2D1::RoundedRect(rect, radius, radius), &mask)) ||
            FAILED(target_->CreateLayer(&layer)) || !mask || !layer) {
            return;
        }

        const float w = rect.right - rect.left;
        const float h = rect.bottom - rect.top;
        if (w < 8.0f || h < 8.0f) return;

        target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer.Get());

        if (theme == 5) {
            // Winter Frost: Antigravity-style corner frost rime, dense micro-stipple powder & criss-crossing ice cracks.
            const float frost = std::clamp(g_winterFrostAmount, 0.0f, 1.0f);
            if (frost > 0.01f) {
                const float retreat = (1.0f - frost) * 28.0f * settings.sizeScale;
                const float edgeW = std::min(w * 0.34f, 84.0f * settings.sizeScale) * (0.35f + 0.65f * frost);

                // 1. Subtle frosted-glass diagonal sheen
                ComPtr<ID2D1GradientStopCollection> sheenStops;
                D2D1_GRADIENT_STOP sStops[3] = {
                    {0.00f, D2D1::ColorF(0.84f, 0.92f, 1.00f, 0.06f * frost * settingsOpacity_)},
                    {0.50f, D2D1::ColorF(0.70f, 0.85f, 0.98f, 0.01f * frost * settingsOpacity_)},
                    {1.00f, D2D1::ColorF(0.86f, 0.94f, 1.00f, 0.08f * frost * settingsOpacity_)},
                };
                if (SUCCEEDED(target_->CreateGradientStopCollection(sStops, 3, &sheenStops)) && sheenStops) {
                    ComPtr<ID2D1LinearGradientBrush> sheenBrush;
                    if (SUCCEEDED(target_->CreateLinearGradientBrush(
                            D2D1::LinearGradientBrushProperties(D2D1::Point2F(rect.left, rect.top),
                                                                D2D1::Point2F(rect.right, rect.bottom)),
                            sheenStops.Get(), &sheenBrush)) && sheenBrush) {
                        target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), sheenBrush.Get());
                    }
                }

                // 2. Soft corner frost condensation blooms (heavier in corners, clear in center)
                auto DrawFrostHaze = [&](D2D1_POINT_2F center, float rx, float ry, float peakAlpha) {
                    ComPtr<ID2D1GradientStopCollection> stops;
                    D2D1_GRADIENT_STOP g[3] = {
                        {0.00f, D2D1::ColorF(0.90f, 0.96f, 1.00f, peakAlpha * frost * settingsOpacity_)},
                        {0.45f, D2D1::ColorF(0.76f, 0.89f, 0.99f, peakAlpha * 0.42f * frost * settingsOpacity_)},
                        {1.00f, D2D1::ColorF(0.70f, 0.85f, 0.98f, 0.0f)},
                    };
                    if (SUCCEEDED(target_->CreateGradientStopCollection(g, 3, &stops)) && stops) {
                        ComPtr<ID2D1RadialGradientBrush> rBrush;
                        if (SUCCEEDED(target_->CreateRadialGradientBrush(
                                D2D1::RadialGradientBrushProperties(center, D2D1::Point2F(0.0f, 0.0f), rx, ry),
                                stops.Get(), &rBrush)) && rBrush) {
                            target_->FillEllipse(D2D1::Ellipse(center, rx, ry), rBrush.Get());
                        }
                    }
                };

                DrawFrostHaze(D2D1::Point2F(rect.right - 4.0f + retreat, rect.top + 4.0f),
                              edgeW * 1.25f, h * 0.88f, 0.28f);
                DrawFrostHaze(D2D1::Point2F(rect.left + 4.0f - retreat, rect.bottom - 4.0f),
                              edgeW * 1.20f, h * 0.85f, 0.25f);
                DrawFrostHaze(D2D1::Point2F(rect.right - 6.0f + retreat, rect.bottom - 6.0f),
                              edgeW * 1.05f, h * 0.72f, 0.20f);
                DrawFrostHaze(D2D1::Point2F(rect.left + 6.0f - retreat, rect.top + 6.0f),
                              edgeW * 0.80f, h * 0.58f, 0.14f);

                // Deterministic fast PRNG for crisp organic frost powder & intersecting ice cracks
                uint32_t rng = 0x9E3779B9u;
                auto NextF = [&]() -> float {
                    rng ^= rng << 13;
                    rng ^= rng >> 17;
                    rng ^= rng << 5;
                    return static_cast<float>(rng & 0x00FFFFFFu) / 16777216.0f;
                };

                // 3. Dense fine frost grain powder concentrated along corners & rims (fades inward)
                ComPtr<ID2D1SolidColorBrush> dustBrush;
                target_->CreateSolidColorBrush(D2D1::ColorF(0.93f, 0.97f, 1.0f, 0.3f), &dustBrush);
                if (dustBrush) {
                    const float zoneW = std::min(w * 0.44f, 118.0f * settings.sizeScale);
                    for (int i = 0; i < 210; ++i) {
                        const int corner = i % 4; // 0: TR heavy, 1: BL heavy, 2: BR med, 3: TL light
                        if (corner == 3 && (i % 8) != 3) continue;
                        const float d = NextF() * NextF(); // clustered tightly near corner/edge
                        const float spreadX = d * zoneW;
                        const float spreadY = (NextF() * NextF()) * h * 0.95f;
                        float px = rect.left;
                        float py = rect.top;
                        if (corner == 0) {
                            px = rect.right - spreadX + retreat;
                            py = rect.top + spreadY;
                        } else if (corner == 1) {
                            px = rect.left + spreadX - retreat;
                            py = rect.bottom - spreadY;
                        } else if (corner == 2) {
                            px = rect.right - spreadX * 0.85f + retreat;
                            py = rect.bottom - spreadY * 0.80f;
                        } else {
                            px = rect.left + spreadX * 0.65f - retreat;
                            py = rect.top + spreadY * 0.65f;
                        }
                        const float falloff = std::clamp(1.0f - (spreadX / std::max(1.0f, zoneW)), 0.08f, 1.0f);
                        const float pr = (0.45f + NextF() * 0.72f) * settings.sizeScale;
                        const float pa = (0.08f + NextF() * 0.42f) * falloff * frost * settingsOpacity_;
                        dustBrush->SetOpacity(pa);
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, py), pr, pr), dustBrush.Get());
                    }
                }

                // 4. Intersecting crystalline ice-crack shards (criss-crossing straight glass fractures from rims/corners)
                ComPtr<ID2D1SolidColorBrush> shardBrush;
                target_->CreateSolidColorBrush(D2D1::ColorF(0.92f, 0.97f, 1.0f, 0.35f), &shardBrush);
                if (shardBrush) {
                    const float maxLen = std::min(h * 0.85f, 34.0f * settings.sizeScale) * (0.35f + 0.65f * frost);
                    const float rimSpread = std::min(w * 0.36f, 92.0f * settings.sizeScale);
                    for (int i = 0; i < 42; ++i) {
                        const int zone = i % 3; // 0: top-right & upper rim, 1: bottom-left & lower rim, 2: bottom-right
                        float sx = 0.0f, sy = 0.0f, ang = 0.0f;
                        const float u = NextF() * NextF();
                        if (zone == 0) {
                            // Top-right corner & top-right edge shooting down-left & down-right across each other
                            if (NextF() < 0.65f) {
                                sx = rect.right - u * rimSpread + retreat;
                                sy = rect.top + NextF() * 3.0f;
                                ang = 1.15f + (NextF() - 0.5f) * 1.15f; // down-left/down-right crossing fan
                            } else {
                                sx = rect.right + 1.0f + retreat;
                                sy = rect.top + u * h * 0.85f;
                                ang = 2.65f + (NextF() - 0.5f) * 1.05f; // inward-left criss-cross
                            }
                        } else if (zone == 1) {
                            // Bottom-left corner & bottom-left edge shooting up-right & up-left crossing each other
                            if (NextF() < 0.65f) {
                                sx = rect.left + u * rimSpread - retreat;
                                sy = rect.bottom - NextF() * 3.0f;
                                ang = -1.15f + (NextF() - 0.5f) * 1.15f;
                            } else {
                                sx = rect.left - 1.0f - retreat;
                                sy = rect.bottom - u * h * 0.85f;
                                ang = -0.50f + (NextF() - 0.5f) * 1.05f;
                            }
                        } else {
                            // Bottom-right accent fractures
                            sx = rect.right - u * rimSpread * 0.72f + retreat;
                            sy = rect.bottom - NextF() * 2.5f;
                            ang = -1.95f + (NextF() - 0.5f) * 1.10f;
                        }
                        const float len = maxLen * (0.38f + NextF() * 0.75f) * (1.0f - 0.45f * u);
                        const float ex = sx + std::cos(ang) * len;
                        const float ey = sy + std::sin(ang) * len;
                        const float midT = 0.45f + NextF() * 0.25f;
                        const float bend = (NextF() - 0.5f) * 3.2f * settings.sizeScale;
                        const float mx = sx + (ex - sx) * midT - std::sin(ang) * bend;
                        const float my = sy + (ey - sy) * midT + std::cos(ang) * bend;

                        const float sa = (0.14f + NextF() * 0.36f) * (1.0f - 0.55f * u) * frost * settingsOpacity_;
                        const float sw = (0.45f + NextF() * 0.42f) * settings.sizeScale;
                        shardBrush->SetOpacity(sa);
                        target_->DrawLine(D2D1::Point2F(sx, sy), D2D1::Point2F(mx, my),
                                          shardBrush.Get(), sw, roundStrokeStyle_.Get());
                        shardBrush->SetOpacity(sa * 0.65f);
                        target_->DrawLine(D2D1::Point2F(mx, my), D2D1::Point2F(ex, ey),
                                          shardBrush.Get(), sw * 0.82f, roundStrokeStyle_.Get());
                    }
                }

                // 5. Crisp translucent frosted-glass rim specular highlight (brighter on frosted corners)
                ComPtr<ID2D1GradientStopCollection> rimStops;
                D2D1_GRADIENT_STOP rStops[3] = {
                    {0.00f, D2D1::ColorF(0.92f, 0.97f, 1.00f, 0.32f * frost * settingsOpacity_)},
                    {0.50f, D2D1::ColorF(0.75f, 0.90f, 1.00f, 0.14f * frost * settingsOpacity_)},
                    {1.00f, D2D1::ColorF(0.95f, 0.99f, 1.00f, 0.46f * frost * settingsOpacity_)},
                };
                if (SUCCEEDED(target_->CreateGradientStopCollection(rStops, 3, &rimStops)) && rimStops) {
                    ComPtr<ID2D1LinearGradientBrush> rimBrush;
                    if (SUCCEEDED(target_->CreateLinearGradientBrush(
                            D2D1::LinearGradientBrushProperties(D2D1::Point2F(rect.left, rect.bottom),
                                                                D2D1::Point2F(rect.right, rect.top)),
                            rimStops.Get(), &rimBrush)) && rimBrush) {
                        target_->DrawRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(rect.left + 0.8f, rect.top + 0.8f,
                                                          rect.right - 0.8f, rect.bottom - 0.8f),
                                              std::max(1.0f, radius - 0.8f), std::max(1.0f, radius - 0.8f)),
                            rimBrush.Get(), 1.15f);
                    }
                }
            }
        } else if (theme == 6) {
            // Spring Bloom: subtle interactive green leaves & pink cherry blossoms moved by hover & clicks.
            for (size_t i = 0; i < g_springLeaves.size(); ++i) {
                const auto& leaf = g_springLeaves[i];
                const float lx = rect.left + leaf.nx * w;
                const float ly = rect.top + leaf.ny * h;
                const float sz = leaf.size * settings.sizeScale;

                D2D1_MATRIX_3X2_F saved;
                target_->GetTransform(&saved);
                target_->SetTransform(
                    D2D1::Matrix3x2F::Rotation(leaf.angle * 57.29578f, D2D1::Point2F(lx, ly)) * saved);

                ComPtr<ID2D1SolidColorBrush> leafBrush;
                D2D1_COLOR_F col = leaf.isBlossom
                    ? D2D1::ColorF(0.98f, 0.58f, 0.78f, 0.34f * settingsOpacity_)
                    : D2D1::ColorF(0.38f, 0.88f, 0.54f, 0.30f * settingsOpacity_);
                target_->CreateSolidColorBrush(col, &leafBrush);
                if (leafBrush) {
                    ComPtr<ID2D1PathGeometry> geom;
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&geom)) && geom && SUCCEEDED(geom->Open(&sink))) {
                        sink->BeginFigure(D2D1::Point2F(lx - sz, ly), D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                            D2D1::Point2F(lx, ly - sz * 0.72f), D2D1::Point2F(lx + sz, ly)));
                        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                            D2D1::Point2F(lx, ly + sz * 0.72f), D2D1::Point2F(lx - sz, ly)));
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sink->Close();
                        target_->FillGeometry(geom.Get(), leafBrush.Get());
                    }
                }
                target_->SetTransform(saved);
            }
        } else if (theme == 7) {
            // Rainy Monsoon: animated diagonal rain streaks & bottom surface splash ripples.
            ComPtr<ID2D1SolidColorBrush> rainBrush, rippleBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(0.55f, 0.84f, 1.0f, 0.24f * settingsOpacity_), &rainBrush);
            target_->CreateSolidColorBrush(D2D1::ColorF(0.65f, 0.90f, 1.0f, 0.22f * settingsOpacity_), &rippleBrush);
            if (rainBrush) {
                for (int i = 0; i < 12; ++i) {
                    const float rxNorm = std::fmod(0.06f + i * 0.083f + static_cast<float>(now) * (0.04f + (i % 3) * 0.015f), 1.06f) - 0.03f;
                    const float dropPhase = std::fmod(static_cast<float>(now) * (1.25f + (i % 4) * 0.22f) + i * 0.37f, 1.0f);
                    const float x0 = rect.left + rxNorm * w;
                    const float y0 = rect.top - 10.0f + dropPhase * (h + 20.0f);
                    const float len = (7.0f + (i % 3) * 3.0f) * settings.sizeScale;
                    target_->DrawLine(D2D1::Point2F(x0, y0),
                                      D2D1::Point2F(x0 - len * 0.28f, y0 + len),
                                      rainBrush.Get(), 1.1f);
                }
            }
            if (rippleBrush) {
                for (int i = 0; i < 4; ++i) {
                    const float phase = std::fmod(static_cast<float>(now) * 0.65f + i * 0.27f, 1.0f);
                    const float cx = rect.left + w * (0.16f + i * 0.22f);
                    const float cy = rect.bottom - 5.0f * settings.sizeScale;
                    rippleBrush->SetOpacity((1.0f - phase) * 0.28f * settingsOpacity_);
                    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy),
                                                       (3.0f + phase * 11.0f) * settings.sizeScale,
                                                       (1.2f + phase * 3.0f) * settings.sizeScale),
                                         rippleBrush.Get(), 1.0f);
                }
                const double clickAge = now - g_seasonalLastClickTime.load();
                if (clickAge >= 0.0 && clickAge < 0.8) {
                    const float p = static_cast<float>(clickAge / 0.8);
                    rippleBrush->SetOpacity((1.0f - p) * 0.45f * settingsOpacity_);
                    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + w * 0.5f, rect.top + h * 0.5f),
                                                       p * w * 0.35f, p * h * 0.45f),
                                         rippleBrush.Get(), 1.4f);
                }
            }
        } else if (theme == 8) {
            // Summer Sun: warm upper-left golden glow & gently floating solar motes.
            const double clickAge = now - g_seasonalLastClickTime.load();
            const float flare = (clickAge >= 0.0 && clickAge < 0.7) ? (1.0f - static_cast<float>(clickAge / 0.7)) * 0.14f : 0.0f;
            const float pulse = 0.85f + 0.15f * std::sin(static_cast<float>(now * 1.8));
            ComPtr<ID2D1SolidColorBrush> sunGlow, moteBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.74f, 0.20f, (0.13f * pulse + flare) * settingsOpacity_), &sunGlow);
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.88f, 0.48f, (0.26f + flare) * settingsOpacity_), &moteBrush);
            if (sunGlow) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + w * 0.12f, rect.top + h * 0.20f),
                                                   std::min(w * 0.28f, 64.0f * settings.sizeScale), h * 0.78f), sunGlow.Get());
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.right - w * 0.08f, rect.bottom - h * 0.2f),
                                                   std::min(w * 0.22f, 44.0f * settings.sizeScale), h * 0.55f), sunGlow.Get());
            }
            if (moteBrush) {
                for (int i = 0; i < 8; ++i) {
                    const float mx = rect.left + w * (0.08f + std::fmod(i * 0.115f + 0.03f * std::sin(static_cast<float>(now) * 0.9f + i), 0.86f));
                    const float rise = std::fmod(static_cast<float>(now) * (0.18f + (i % 3) * 0.06f) + i * 0.31f, 1.0f);
                    const float my = rect.bottom - rise * h;
                    const float r = (1.5f + (i % 3) * 0.7f) * settings.sizeScale;
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(mx, my), r, r), moteBrush.Get());
                }
            }
        }

        target_->PopLayer();
    }

    void DrawPillSurface(D2D1_RECT_F rect, float radius, IslandKind kind, float w11Morph) {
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

        // Cross-fade pill gloss/rim <-> Windows 11 card border during morph animation
        const float pillAlpha = 1.0f - w11Morph;
        if (pillAlpha > 0.01f) {
            // Thin top-edge gloss: simulates iPhone notch glass shine.
            ComPtr<ID2D1SolidColorBrush> gloss;
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.055f * settingsOpacity_ * pillAlpha), &gloss);
            if (gloss && (rect.right - radius) > (rect.left + radius)) {
                D2D1_RECT_F glossLine = D2D1::RectF(rect.left + radius, rect.top + 0.5f,
                                                    rect.right - radius, rect.top + 1.2f);
                target_->FillRectangle(glossLine, gloss.Get());
            }

            // Outer border: extremely subtle white rim like iPhone Dynamic Island edge.
            ComPtr<ID2D1SolidColorBrush> border;
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f * settingsOpacity_ * pillAlpha), &border);
            if (border) {
                target_->DrawRoundedRectangle(D2D1::RoundedRect(
                    D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                rect.right - 0.5f, rect.bottom - 0.5f),
                    radius, radius), border.Get(), 0.8f);
            }
        }
        if (w11Morph > 0.01f) {
            // Windows 11 card border: crisp 1px white rim at 15% opacity.
            ComPtr<ID2D1SolidColorBrush> border;
            target_->CreateSolidColorBrush(
                D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.15f * settingsOpacity_ * w11Morph), &border);
            if (border) {
                target_->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                                  rect.right - 0.5f, rect.bottom - 0.5f),
                                      radius, radius),
                    border.Get(), 1.0f);
            }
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



    static void FormatSecondsText(double secondsValue, wchar_t* out, size_t count) {
        const auto seconds = static_cast<unsigned long long>(std::max(0.0, secondsValue));
        const auto h = seconds / 3600;
        const auto m = (seconds % 3600) / 60;
        const auto s = seconds % 60;
        if (h > 0) {
            swprintf_s(out, count, L"%llu:%02llu:%02llu", h, m, s);
        } else {
            swprintf_s(out, count, L"%02llu:%02llu", m, s);
        }
    }

    static void FormatStopwatchText(wchar_t* out, size_t count) {
        FormatSecondsText(StopwatchElapsed(), out, count);
    }

    void DrawInlineTimersStrip(D2D1_RECT_F rect, const Settings& settings, const wchar_t* preformattedSingle = nullptr) {
        const auto entries = CollectVisibleTimerDisplays(settings);
        if (entries.empty()) {
            g_stopwatchRect = {};
            return;
        }
        const float cy = (rect.top + rect.bottom) * 0.5f;
        mutedBrush_->SetOpacity(0.4f);
        target_->DrawLine(D2D1::Point2F(rect.left, cy - 8), D2D1::Point2F(rect.left, cy + 8), mutedBrush_.Get(), 1.0f);
        mutedBrush_->SetOpacity(1.0f);

        if (entries.size() <= 1 && entries[0].label.empty()) {
            wchar_t elapsed[64] = {};
            if (preformattedSingle) {
                wcscpy_s(elapsed, ARRAYSIZE(elapsed), preformattedSingle);
            } else {
                FormatSecondsText(entries[0].seconds, elapsed, ARRAYSIZE(elapsed));
            }
            textBrush_->SetOpacity(0.96f);
            target_->DrawTextW(elapsed, static_cast<UINT32>(wcslen(elapsed)), timeFormat_.Get(),
                               D2D1::RectF(rect.left + 6, rect.top, rect.right, rect.bottom), textBrush_.Get(),
                               D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            textBrush_->SetOpacity(1.0f);
        } else {
            // Multiple timers or named user timer: draw faded user label in front of crisp time
            float curX = rect.left + 6.0f;
            const float limitX = rect.right - 2.0f;
            for (size_t i = 0; i < entries.size() && curX + 20.0f < limitX; ++i) {
                if (i > 0) {
                    const float sepW = 8.0f;
                    if (curX + sepW >= limitX) break;
                    mutedBrush_->SetOpacity(0.40f);
                    target_->DrawLine(D2D1::Point2F(curX + 3.0f, cy - 5.0f),
                                      D2D1::Point2F(curX + 3.0f, cy + 5.0f), mutedBrush_.Get(), 1.0f);
                    curX += sepW;
                }
                wchar_t tbuf[64] = {};
                FormatSecondsText(entries[i].seconds, tbuf, ARRAYSIZE(tbuf));
                if (!entries[i].label.empty()) {
                    const float labelW = std::min(72.0f, MeasureTextWidth(entries[i].label, smallTextFormat_.Get(), 36.0f) + 2.0f);
                    if (curX + labelW < limitX) {
                        textBrush_->SetOpacity(0.48f);
                        DrawEllipsisText(entries[i].label, D2D1::RectF(curX, rect.top, curX + labelW, rect.bottom),
                                         smallTextFormat_.Get(), textBrush_.Get());
                        curX += labelW + 4.0f;
                    }
                }
                const float timeW = MeasureTextWidth(tbuf, timeFormat_.Get(), 42.0f) + 2.0f;
                const float drawW = std::min(timeW, std::max(1.0f, limitX - curX));
                textBrush_->SetOpacity(0.96f);
                DrawEllipsisText(tbuf, D2D1::RectF(curX, rect.top, curX + drawW, rect.bottom),
                                 timeFormat_.Get(), textBrush_.Get());
                curX += drawW + 4.0f;
            }
            textBrush_->SetOpacity(1.0f);
            mutedBrush_->SetOpacity(0.72f);
        }

        D2D1_MATRIX_3X2_F t;
        target_->GetTransform(&t);
        D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
        auto tl = matrix.TransformPoint(D2D1::Point2F(rect.left, rect.top));
        auto br = matrix.TransformPoint(D2D1::Point2F(rect.right, rect.bottom));
        g_stopwatchRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
    }

    void DrawWeatherIcon(D2D1_RECT_F iconRect, WeatherCondition cond, double now) {
        const float w = iconRect.right - iconRect.left;
        const float h = iconRect.bottom - iconRect.top;
        if (w < 6.0f || h < 6.0f) return;

        // Strictly clip falling snow / rain / rays inside this small icon box
        target_->PushAxisAlignedClip(iconRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        const float s = std::min(w, h) / 18.0f;
        const float cx = (iconRect.left + iconRect.right) * 0.5f;
        const float cy = (iconRect.top + iconRect.bottom) * 0.5f;

        auto DrawSun = [&](float sx, float sy, float coreR, float rayIn, float rayOut) {
            ComPtr<ID2D1SolidColorBrush> sunBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.80f, 0.20f, 0.96f), &sunBrush);
            if (!sunBrush) return;
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sx, sy), coreR, coreR), sunBrush.Get());
            // Positive angle increases clockwise in Direct2D screen coordinates
            const float rot = static_cast<float>(std::fmod(now * 0.72, 6.2831853));
            for (int k = 0; k < 8; ++k) {
                const float a = rot + k * (3.14159265f * 0.25f);
                const float ca = std::cos(a);
                const float sa = std::sin(a);
                target_->DrawLine(D2D1::Point2F(sx + ca * rayIn, sy + sa * rayIn),
                                  D2D1::Point2F(sx + ca * rayOut, sy + sa * rayOut),
                                  sunBrush.Get(), std::max(1.0f, 1.35f * s), roundStrokeStyle_.Get());
            }
        };

        auto DrawCloud = [&](float ccx, float ccy, float cw, float ch, D2D1_COLOR_F col) {
            ComPtr<ID2D1SolidColorBrush> cloudBrush;
            target_->CreateSolidColorBrush(col, &cloudBrush);
            if (!cloudBrush) return;
            D2D1_RECT_F baseRect = D2D1::RectF(ccx - cw * 0.50f, ccy + ch * 0.02f,
                                                ccx + cw * 0.50f, ccy + ch * 0.48f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(baseRect, ch * 0.23f, ch * 0.23f), cloudBrush.Get());
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ccx - cw * 0.22f, ccy + ch * 0.08f),
                                               cw * 0.23f, ch * 0.27f), cloudBrush.Get());
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ccx + cw * 0.03f, ccy - ch * 0.12f),
                                               cw * 0.28f, ch * 0.35f), cloudBrush.Get());
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(ccx + cw * 0.26f, ccy + ch * 0.10f),
                                               cw * 0.20f, ch * 0.23f), cloudBrush.Get());
        };

        switch (cond) {
            case WeatherCondition::Sunny: {
                DrawSun(cx, cy, 3.8f * s, 5.3f * s, 7.8f * s);
                break;
            }
            case WeatherCondition::Cloudy: {
                const float drift = 0.55f * s * std::sin(static_cast<float>(now * 1.4));
                DrawCloud(cx + drift, cy + 0.8f * s, 14.4f * s, 9.5f * s, D2D1::ColorF(0.95f, 0.97f, 1.0f, 0.96f));
                break;
            }
            case WeatherCondition::PartlyCloudy: {
                DrawSun(cx + 3.0f * s, cy - 2.6f * s, 2.9f * s, 4.1f * s, 6.1f * s);
                const float drift = 0.40f * s * std::sin(static_cast<float>(now * 1.4));
                DrawCloud(cx - 1.2f * s + drift, cy + 1.8f * s, 12.6f * s, 8.4f * s,
                          D2D1::ColorF(0.96f, 0.98f, 1.0f, 0.97f));
                break;
            }
            case WeatherCondition::Rainy: {
                DrawCloud(cx, cy - 1.6f * s, 13.8f * s, 8.2f * s, D2D1::ColorF(0.58f, 0.64f, 0.72f, 0.96f));
                ComPtr<ID2D1SolidColorBrush> dropBrush;
                target_->CreateSolidColorBrush(D2D1::ColorF(0.36f, 0.78f, 1.0f, 0.95f), &dropBrush);
                if (dropBrush) {
                    const float topY = cy + 2.2f * s;
                    const float botY = iconRect.bottom - 0.5f * s;
                    for (int i = 0; i < 3; ++i) {
                        const float phase = static_cast<float>(std::fmod(now * 2.15 + i * 0.33, 1.0));
                        const float rx = cx + (-4.0f + i * 4.0f) * s;
                        const float ry = topY + phase * std::max(3.0f * s, botY - topY);
                        const float alpha = (1.0f - phase * 0.65f) * 0.95f;
                        dropBrush->SetOpacity(alpha);
                        target_->DrawLine(D2D1::Point2F(rx, ry),
                                          D2D1::Point2F(rx - 1.2f * s, ry + 3.1f * s),
                                          dropBrush.Get(), std::max(1.0f, 1.25f * s), roundStrokeStyle_.Get());
                    }
                }
                break;
            }
            case WeatherCondition::Snowy: {
                DrawCloud(cx, cy - 2.2f * s, 13.4f * s, 7.6f * s, D2D1::ColorF(0.84f, 0.90f, 0.96f, 0.96f));
                ComPtr<ID2D1SolidColorBrush> snowBrush;
                target_->CreateSolidColorBrush(D2D1::ColorF(0.92f, 0.97f, 1.0f, 0.95f), &snowBrush);
                if (snowBrush) {
                    const float topY = cy + 1.8f * s;
                    const float botY = iconRect.bottom - 0.8f * s;
                    for (int i = 0; i < 5; ++i) {
                        const float phase = static_cast<float>(std::fmod(now * (0.85 + (i % 2) * 0.25) + i * 0.21, 1.0));
                        const float sx = cx + (-5.0f + i * 2.5f) * s +
                                         0.9f * s * std::sin(static_cast<float>(now * 3.0 + i * 1.4));
                        const float sy = topY + phase * std::max(3.0f * s, botY - topY);
                        snowBrush->SetOpacity((1.0f - phase * 0.55f) * 0.95f);
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(sx, sy), 1.15f * s, 1.15f * s), snowBrush.Get());
                    }
                }
                break;
            }
        }

        target_->PopAxisAlignedClip();
    }

    static std::wstring FormatWeatherTempString(const SharedState& state, const Settings& settings) {
        if (!state.weather.available) {
            return settings.weatherFahrenheit ? L"--\u00B0F" : L"--\u00B0C";
        }
        const double t = settings.weatherFahrenheit ? (state.weather.tempC * 9.0 / 5.0 + 32.0) : state.weather.tempC;
        const int rounded = static_cast<int>(std::round(t));
        wchar_t buf[24] = {};
        swprintf_s(buf, L"%d\u00B0%c", rounded, settings.weatherFahrenheit ? L'F' : L'C');
        return buf;
    }

    float EstimateWeatherStripWidth(const SharedState& state, const Settings& settings) {
        if (!settings.weather) return 0.0f;
        const bool showIcon = (settings.weatherDisplay != WeatherDisplayMode::TempOnly);
        const bool showTemp = (settings.weatherDisplay != WeatherDisplayMode::IconOnly);
        float w = 6.0f;
        if (showIcon) w += 19.0f;
        if (showIcon && showTemp) w += 3.0f;
        if (showTemp) {
            const std::wstring ts = FormatWeatherTempString(state, settings);
            w += MeasureTextWidth(ts, timeFormat_.Get(), 28.0f) + 4.0f;
        }
        return w + 4.0f;
    }

    void DrawWeatherBadge(D2D1_RECT_F rect, const SharedState& state, const Settings& settings, double now, bool drawRightDivider) {
        if (!settings.weather) return;
        const bool showIcon = (settings.weatherDisplay != WeatherDisplayMode::TempOnly);
        const bool showTemp = (settings.weatherDisplay != WeatherDisplayMode::IconOnly);
        const float cy = (rect.top + rect.bottom) * 0.5f;
        float curX = rect.left + 4.0f;

        if (showIcon) {
            const float sz = std::min(18.0f, std::max(12.0f, (rect.bottom - rect.top) - 8.0f));
            D2D1_RECT_F iconRect = D2D1::RectF(curX, cy - sz * 0.5f, curX + sz, cy + sz * 0.5f);
            DrawWeatherIcon(iconRect, state.weather.condition, now);
            curX += sz + (showTemp ? 3.0f : 0.0f);
        }
        if (showTemp) {
            const std::wstring ts = FormatWeatherTempString(state, settings);
            const float rightPad = drawRightDivider ? 6.0f : 2.0f;
            D2D1_RECT_F tempRect = D2D1::RectF(curX, rect.top, std::max(curX + 4.0f, rect.right - rightPad), rect.bottom);
            textBrush_->SetOpacity(0.95f);
            DrawEllipsisText(ts, tempRect, timeFormat_.Get(), textBrush_.Get());
            textBrush_->SetOpacity(1.0f);
        }
        if (drawRightDivider) {
            mutedBrush_->SetOpacity(0.4f);
            target_->DrawLine(D2D1::Point2F(rect.right - 2.0f, cy - 8.0f),
                              D2D1::Point2F(rect.right - 2.0f, cy + 8.0f), mutedBrush_.Get(), 1.0f);
            mutedBrush_->SetOpacity(1.0f);
        }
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
        
        DrawEllipsisText(monthName,
                         D2D1::RectF(leftBlock.left + 4.0f * scale, leftBlock.top + 6.0f * scale,
                                     leftBlock.right - 4.0f * scale, leftBlock.top + 24.0f * scale),
                         boldTextFormat_.Get(), calHeader.Get());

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
        DrawEllipsisText(weekdayName,
                         D2D1::RectF(leftBlock.left + 4.0f * scale, leftBlock.bottom - 22.0f * scale,
                                     leftBlock.right - 4.0f * scale, leftBlock.bottom),
                         boldTextFormat_.Get(), mutedBrush_.Get());

        // Right Grid
        const float gridStart = rect.left + 144.0f * scale;
        const float gridTop = rect.top + 30.0f * scale;
        if (settings.weather) {
            const float wBadgeW = std::min(90.0f * scale, EstimateWeatherStripWidth(state, settings));
            DrawWeatherBadge(D2D1::RectF(rect.right - 14.0f * scale - wBadgeW, rect.top + 6.0f * scale,
                                         rect.right - 12.0f * scale, rect.top + 26.0f * scale),
                             state, settings, now, false);
        }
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
        if (CollectVisibleTimerDisplays(settings).empty()) {
            g_stopwatchRect = {};
            auto clockRect = D2D1::RectF(cx - 70, rect.bottom - 23, cx + 70, rect.bottom - 1);
            target_->DrawTextW(clock, static_cast<UINT32>(wcslen(clock)), timeFormat_.Get(), clockRect, textBrush_.Get());
        } else {
            auto clockRect = D2D1::RectF(cx - 84, rect.bottom - 23, cx + 6, rect.bottom - 1);
            target_->DrawTextW(clock, static_cast<UINT32>(wcslen(clock)), timeFormat_.Get(), clockRect, textBrush_.Get());
            DrawInlineTimersStrip(D2D1::RectF(cx + 10, clockRect.top, cx + 120, clockRect.bottom), settings);
        }
    }

    void DrawIdleDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                           double now) {
        if (settings.gameOverlay || g_gameOverlayPinned.load()) {
            DrawGameOverlay(state, rect, 1.0f);
            return;
        }
        if (!clockFormat_ && !timeFormat_) return;
        target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        wchar_t timeBuf[32] = {};
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, timeBuf, ARRAYSIZE(timeBuf));

        const float scale = 1.0f;

        if (rect.bottom - rect.top < 100.0f) {
            // Collapsed Mode - Measure time & stopwatch so neither clips
            float shiftX = 0.0f;
            if (state.system.micActive && state.system.cameraActive) {
                shiftX = 30.0f * scale;
            } else if (state.system.micActive || state.system.cameraActive) {
                shiftX = 16.0f * scale;
            }

            IDWriteTextFormat* clockFmt = timeFormat_ ? timeFormat_.Get() : clockFormat_.Get();

            const float rightLimit = rect.right - 10.0f * scale - shiftX;
            float timeLeft = rect.left + 10.0f * scale;
            if (settings.weather) {
                const float weatherW = EstimateWeatherStripWidth(state, settings);
                D2D1_RECT_F weatherRect = D2D1::RectF(rect.left + 8.0f * scale, rect.top,
                                                      rect.left + 8.0f * scale + weatherW, rect.bottom);
                DrawWeatherBadge(weatherRect, state, settings, now, true);
                timeLeft = weatherRect.right + 2.0f * scale;
            }
            const auto timerEntries = CollectVisibleTimerDisplays(settings);
            if (timerEntries.empty()) {
                g_stopwatchRect = {};
                D2D1_RECT_F timeRect = D2D1::RectF(timeLeft, rect.top, rightLimit, rect.bottom);
                textBrush_->SetOpacity(0.96f);
                DrawEllipsisText(timeBuf, timeRect, clockFmt, textBrush_.Get());
            } else {
                const float totalW = std::max(80.0f, rightLimit - timeLeft - 4.0f);
                float neededTimerW = 42.0f;
                wchar_t elapsed[64] = {};
                if (timerEntries.size() <= 1 && timerEntries[0].label.empty()) {
                    FormatSecondsText(timerEntries[0].seconds, elapsed, ARRAYSIZE(elapsed));
                    neededTimerW = MeasureTextWidth(elapsed, timeFormat_.Get(), 42.0f) + 14.0f;
                } else {
                    float wSum = 12.0f;
                    for (size_t i = 0; i < timerEntries.size(); ++i) {
                        if (i > 0) wSum += 8.0f;
                        if (!timerEntries[i].label.empty()) {
                            wSum += std::min(72.0f, MeasureTextWidth(timerEntries[i].label, smallTextFormat_.Get(), 36.0f) + 6.0f);
                        }
                        wchar_t tb[64] = {};
                        FormatSecondsText(timerEntries[i].seconds, tb, ARRAYSIZE(tb));
                        wSum += MeasureTextWidth(tb, timeFormat_.Get(), 42.0f) + 6.0f;
                    }
                    neededTimerW = wSum;
                }
                const float timeMeasured = MeasureTextWidth(timeBuf, clockFmt, 62.0f);
                const float minTimeW = std::max(44.0f, timeMeasured + 10.0f);
                const float minSwW = std::max(44.0f, neededTimerW);
                float timeBoxW = totalW * 0.52f;
                if (totalW >= minTimeW + minSwW) {
                    timeBoxW = std::clamp(timeBoxW, minTimeW, totalW - minSwW);
                } else {
                    timeBoxW = std::max(44.0f, minTimeW * totalW / (minTimeW + minSwW));
                }

                D2D1_RECT_F timeRect = D2D1::RectF(timeLeft, rect.top, timeLeft + timeBoxW, rect.bottom);
                textBrush_->SetOpacity(0.96f);
                DrawEllipsisText(timeBuf, timeRect, clockFmt, textBrush_.Get());
                DrawInlineTimersStrip(D2D1::RectF(timeRect.right + 4.0f, rect.top, rightLimit, rect.bottom),
                                      settings, (timerEntries.size() <= 1 && timerEntries[0].label.empty()) ? elapsed : nullptr);
            }
            textBrush_->SetOpacity(1.0f);
            target_->PopAxisAlignedClip();
            return;
        }

        // Expanded Mode: Show Calendar Dashboard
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
        const float cardW = 66.0f * scale;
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
            ? D2D1::RectF(rect.left + 10.0f * scale, rect.top + 22.0f * scale, rect.right - 6.0f * scale, rect.bottom - 8.0f * scale)
            : D2D1::RectF(rect.left + 26.0f * scale, rect.top + 10.0f * scale, rect.right - 4.0f * scale, rect.bottom - 8.0f * scale);
        DrawEllipsisText(value, valueRect, textFormat_.Get(), textBrush_.Get());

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
                DrawEllipsisText(headerText, headerRect, smallTextFormat_.Get(), mutedBrush_.Get());
                mutedBrush_->SetOpacity(0.50f);
                
                // Title - bold, prominent.
                D2D1_RECT_F titleRect = D2D1::RectF(textLeft, rect.top + 34.0f, textRight, rect.top + 54.0f);
                DrawMarqueeText(state.media.title.empty() ? L"Unknown" : state.media.title,
                                titleRect, textFormat_.Get(), textBrush_.Get(), now, 42.0f);

                // Artist - muted below title.
                D2D1_RECT_F artistRect = D2D1::RectF(textLeft, rect.top + 54.0f, textRight, rect.top + 74.0f);
                mutedBrush_->SetOpacity(0.55f);
                DrawMarqueeText(state.media.artist.empty() ? L"" : state.media.artist,
                                artistRect, smallTextFormat_.Get(), mutedBrush_.Get(), now, 30.0f);
                mutedBrush_->SetOpacity(0.50f);

                const bool isMediaPlaying = state.media.playing;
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
                {
                    D2D1_MATRIX_3X2_F t;
                    target_->GetTransform(&t);
                    D2D1::Matrix3x2F matrix(t._11, t._12, t._21, t._22, t._31, t._32);
                    auto tl = matrix.TransformPoint(D2D1::Point2F(barLeft, scrubberY - 12.0f));
                    auto br = matrix.TransformPoint(D2D1::Point2F(barRight, scrubberY + 12.0f));
                    g_scrubberBarRect = D2D1::RectF(tl.x, tl.y, br.x, br.y);
                }
                const float progress = duration > 0.0 ? static_cast<float>(currentPosition / duration) : 0.0f;

                ComPtr<ID2D1SolidColorBrush> scrubBg;
                target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.15f), &scrubBg);
                target_->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(barLeft, scrubberY - 2.5f, barRight, scrubberY + 2.5f), 2.5f, 2.5f), scrubBg.Get());

                ComPtr<ID2D1SolidColorBrush> scrubFg;
                target_->CreateSolidColorBrush(HasBitmapPixels(state.media.art) ? state.media.art->sampledAccent : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.9f), &scrubFg);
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

            // 1. Time on the left (uses timeFormat_ & full pill height to match Idle clock size/alignment)
            const float timeMeasured = MeasureTextWidth(timeBuf, timeFormat_.Get(), 54.0f);
            const float timeWidth = std::clamp(timeMeasured + 8.0f, 56.0f, 88.0f);
            D2D1_RECT_F timeRect = D2D1::RectF(rect.left + 14.0f, rect.top, rect.left + 14.0f + timeWidth, rect.bottom);
            textBrush_->SetOpacity(0.96f);
            DrawEllipsisText(timeBuf, timeRect, timeFormat_.Get(), textBrush_.Get());
            textBrush_->SetOpacity(1.0f);

            // Stopwatch / multi-user timers between clock and media information.
            const auto timerEntries = CollectVisibleTimerDisplays(g_settings);
            float divX = timeRect.right + 8.0f;
            if (timerEntries.empty()) {
                g_stopwatchRect = {};
            } else {
                wchar_t elapsed[64] = {};
                float swBoxW = 56.0f;
                if (timerEntries.size() <= 1 && timerEntries[0].label.empty()) {
                    FormatSecondsText(timerEntries[0].seconds, elapsed, ARRAYSIZE(elapsed));
                    const float swMeasured = MeasureTextWidth(elapsed, timeFormat_.Get(), 42.0f);
                    swBoxW = std::clamp(swMeasured + 14.0f, 54.0f, 96.0f);
                } else {
                    float wSum = 12.0f;
                    for (size_t i = 0; i < timerEntries.size(); ++i) {
                        if (i > 0) wSum += 8.0f;
                        if (!timerEntries[i].label.empty()) {
                            wSum += std::min(72.0f, MeasureTextWidth(timerEntries[i].label, smallTextFormat_.Get(), 36.0f) + 6.0f);
                        }
                        wchar_t tb[64] = {};
                        FormatSecondsText(timerEntries[i].seconds, tb, ARRAYSIZE(tb));
                        wSum += MeasureTextWidth(tb, timeFormat_.Get(), 42.0f) + 6.0f;
                    }
                    swBoxW = std::clamp(wSum, 64.0f, 220.0f);
                }
                const float swLeft = timeRect.right + 4.0f;
                DrawInlineTimersStrip(D2D1::RectF(swLeft, rect.top, swLeft + swBoxW, rect.bottom),
                                      g_settings, (timerEntries.size() <= 1 && timerEntries[0].label.empty()) ? elapsed : nullptr);
                divX = swLeft + swBoxW + 4.0f;
            }
            // Divider before the album art.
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
            const bool isMediaPlaying = state.media.playing;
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
        target_->CreateSolidColorBrush(
            D2D1::ColorF(1, 1, 1, primary ? (isPressed ? 0.24f : 0.16f) : (isPressed ? 0.16f : 0.09f)), &bg);
        target_->FillEllipse(D2D1::Ellipse(center, radius, radius), bg.Get());
        ComPtr<ID2D1SolidColorBrush> ring;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, primary ? 0.22f : 0.12f), &ring);
        if (ring) {
            target_->DrawEllipse(D2D1::Ellipse(center, radius, radius), ring.Get(), 1.0f);
        }
        // High-contrast crisp glyph so controls stay clearly visible on dark album art accents
        ComPtr<ID2D1SolidColorBrush> iconBrush;
        target_->CreateSolidColorBrush(
            D2D1::ColorF(0.97f, 0.98f, 1.0f, primary ? (isPressed ? 1.0f : 0.96f) : (isPressed ? 0.95f : 0.86f)),
            &iconBrush);
        ID2D1SolidColorBrush* glyph = iconBrush ? iconBrush.Get() : accentBrush_.Get();

        if (kind == 1) {  // pause
            const float h = radius * 0.72f;
            target_->FillRoundedRectangle(D2D1::RoundedRect(
                                             D2D1::RectF(center.x - 4.0f, center.y - h * 0.5f,
                                                         center.x - 1.5f, center.y + h * 0.5f),
                                             1.0f, 1.0f),
                                         glyph);
            target_->FillRoundedRectangle(D2D1::RoundedRect(
                                             D2D1::RectF(center.x + 1.5f, center.y - h * 0.5f,
                                                         center.x + 4.0f, center.y + h * 0.5f),
                                             1.0f, 1.0f),
                                         glyph);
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
            target_->FillGeometry(geom.Get(), glyph);

            if (kind == 0 || kind == 3) {
                const float x = cx + dir * radius * 0.55f;
                target_->DrawLine(D2D1::Point2F(x, center.y - radius * 0.45f),
                                  D2D1::Point2F(x, center.y + radius * 0.45f),
                                  glyph, 1.6f);
            }
        }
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

        if (HasBitmapPixels(media.art)) {
            if (artGeneration_ != media.art->generation || !artBitmap_) {
                D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                target_->CreateBitmap(D2D1::SizeU(media.art->width, media.art->height),
                                      media.art->bgra.data(), media.art->width * 4,
                                      &props, &artBitmap_);
                artGeneration_ = media.art->generation;
            }

            D2D1_RECT_F dst = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
            target_->DrawBitmap(artBitmap_.Get(), dst, 1.0f,
                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
            if (HasBitmapPixels(media.sourceIcon)) {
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

        if (drawBadge && HasBitmapPixels(media.sourceIcon)) {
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

    void DrawBitmapPixels(const BitmapPixelsPtr& pixels, D2D1_RECT_F rect,
                          ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                          float opacity = 1.0f) {
        if (!HasBitmapPixels(pixels)) {
            return;
        }

        if (cachedGeneration != pixels->generation || !cache) {
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            target_->CreateBitmap(D2D1::SizeU(pixels->width, pixels->height),
                                  pixels->bgra.data(), pixels->width * 4,
                                  &props, &cache);
            cachedGeneration = pixels->generation;
        }

        if (cache) {
            target_->DrawBitmap(cache.Get(), rect, opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
    }

    void DrawCircularBitmapPixels(const BitmapPixelsPtr& pixels, D2D1_POINT_2F center, float radius,
                                  ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                  float opacity = 1.0f) {
        if (!HasBitmapPixels(pixels)) {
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

    float MeasureTextWidth(const std::wstring& text, IDWriteTextFormat* format, float fallback = 0.0f) {
        if (!dwriteFactory_ || !format || text.empty()) return fallback;
        ComPtr<IDWriteTextLayout> layout;
        if (SUCCEEDED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                       format, 2000.0f, 100.0f, &layout)) && layout) {
            layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            DWRITE_TEXT_METRICS metrics = {};
            if (SUCCEEDED(layout->GetMetrics(&metrics))) {
                return std::ceil(metrics.widthIncludingTrailingWhitespace);
            }
        }
        return fallback;
    }

    void DrawEllipsisText(const std::wstring& text, D2D1_RECT_F rect, IDWriteTextFormat* format,
                          ID2D1Brush* brush) {
        if (!format || !brush || text.empty()) return;
        const float w = std::max(1.0f, rect.right - rect.left);
        const float h = std::max(1.0f, rect.bottom - rect.top);
        ComPtr<IDWriteTextLayout> layout;
        if (dwriteFactory_ &&
            SUCCEEDED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                       format, w, h, &layout)) && layout) {
            layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            ComPtr<IDWriteInlineObject> trimSign;
            DWRITE_TRIMMING trimming = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            dwriteFactory_->CreateEllipsisTrimmingSign(format, &trimSign);
            layout->SetTrimming(&trimming, trimSign.Get());
            target_->DrawTextLayout(D2D1::Point2F(rect.left, rect.top), layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            return;
        }
        target_->DrawTextW(text.c_str(), static_cast<UINT32>(text.size()), format, rect, brush,
                           D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
    }

    D2D1_RECT_F DrawCenteredPillTag(float anchorX, float limitX, float cy, float pillH,
                                    const std::wstring& text, IDWriteTextFormat* format,
                                    ID2D1Brush* fgBrush, ID2D1Brush* bgBrush,
                                    float minW, float padX, bool alignLeft,
                                    float cornerRadius = -1.0f) {
        const float maxW = std::max(minW > 0.0f ? minW : 24.0f,
                                    alignLeft ? (limitX - anchorX) : (anchorX - limitX));
        const float measured = MeasureTextWidth(text, format, std::max(0.0f, minW - padX));
        const float pillW = std::min(maxW, std::max(minW, measured + padX));
        const float left = alignLeft ? anchorX : (anchorX - pillW);
        const float right = alignLeft ? (anchorX + pillW) : anchorX;
        D2D1_RECT_F pillRect = D2D1::RectF(left, cy - pillH * 0.5f, right, cy + pillH * 0.5f);
        const float radius = cornerRadius >= 0.0f ? cornerRadius : (pillH * 0.5f);
        if (bgBrush) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(pillRect, radius, radius), bgBrush);
        }
        if (format && fgBrush && !text.empty()) {
            ComPtr<IDWriteTextLayout> layout;
            if (dwriteFactory_ &&
                SUCCEEDED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                           format, std::max(1.0f, pillW - 4.0f),
                                                           std::max(1.0f, pillH), &layout)) && layout) {
                layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                ComPtr<IDWriteInlineObject> trimSign;
                DWRITE_TRIMMING trimming = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                dwriteFactory_->CreateEllipsisTrimmingSign(format, &trimSign);
                layout->SetTrimming(&trimming, trimSign.Get());
                target_->DrawTextLayout(D2D1::Point2F(pillRect.left + 2.0f, pillRect.top), layout.Get(),
                                        fgBrush, D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            } else {
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                target_->DrawTextW(text.c_str(), static_cast<UINT32>(text.size()), format, pillRect,
                                   fgBrush, D2D1_DRAW_TEXT_OPTIONS_CLIP | D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
                format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        }
        return pillRect;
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
            g_marqueeActive = true;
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

        const double now = NowSeconds();
        const D2D1_COLOR_F baseColor = accentBrush_ ? accentBrush_->GetColor() : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.9f);
        const D2D1_COLOR_F electricPurple = D2D1::ColorF(0.72f, 0.16f, 1.0f, 1.0f); // Vibrant neon electric purple

        float barAmps[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float barTops[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float barXs[4]   = { 0.0f, 0.0f, 0.0f, 0.0f };

        for (size_t i = 0; i < count; ++i) {
            // Visualizer bars layout from Left to Right:
            // i = 0: Left side (Treble)
            // i = 1: Center-Left (Lil bit treble)
            // i = 2: Center-Right (Lil bass & more towards volume)
            // i = 3: Right side (Bass)
            const float amp = Clamp(state.audioBands[i], 0.0f, 1.0f);
            barAmps[i] = amp;

            const float h = std::clamp(minH + amp * (maxH - minH), minH, maxH);
            const float x = startX + i * (barWidth + gap);
            barXs[i] = x;
            barTops[i] = centerY - h * 0.5f;

            // Height ratio from 0.0 to 1.0
            const float heightRatio = (h - minH) / std::max(1.0f, (maxH - minH));

            // Smooth gradual transition to electric purple as the bar approaches full height
            // Starts turning purple past 46% height, reaching full glowing purple around 90%+
            const float purpleRatio = std::clamp((heightRatio - 0.46f) / 0.44f, 0.0f, 1.0f);
            const float purpleMix = purpleRatio * purpleRatio * (3.0f - 2.0f * purpleRatio); // smoothstep

            D2D1_COLOR_F barColor = D2D1::ColorF(
                baseColor.r * (1.0f - purpleMix) + electricPurple.r * purpleMix,
                baseColor.g * (1.0f - purpleMix) + electricPurple.g * purpleMix,
                baseColor.b * (1.0f - purpleMix) + electricPurple.b * purpleMix,
                0.68f + 0.32f * heightRatio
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

        // Thunder / Lightning animation reserved for true peak bass drops:
        const float bassAmp = barAmps[3];
        const float maxAmp = std::max({ barAmps[0], barAmps[1], barAmps[2], barAmps[3] });
        const bool isThunderActive = (bassAmp >= 0.86f) && (maxAmp >= 0.90f);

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

        if (HasBitmapPixels(state.clipboard.appIcon)) {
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
        // Tag pill (auto-sized so "IMAGE COPIED" / "CLIPPED" never clips) + source
        const std::wstring tag = state.clipboard.image ? L"IMAGE COPIED" : L"CLIPPED";
        ComPtr<ID2D1SolidColorBrush> pillBg;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &pillBg);
        accentBrush_->SetOpacity(0.95f);
        D2D1_RECT_F tagPill = DrawCenteredPillTag(tx, rect.right - 16.0f, rect.top + 16.0f, 16.0f,
                                                  tag, smallTextFormat_.Get(), accentBrush_.Get(),
                                                  pillBg.Get(), 56.0f, 16.0f, true, 4.0f);
        accentBrush_->SetOpacity(1.0f);

        if (!state.clipboard.appName.empty() && tagPill.right + 14.0f < rect.right - 16.0f) {
            D2D1_RECT_F srcRect = D2D1::RectF(tagPill.right + 8.0f, rect.top + 9.0f, rect.right - 16.0f, rect.top + 24.0f);
            mutedBrush_->SetOpacity(0.60f);
            DrawEllipsisText(state.clipboard.appName, srcRect, smallTextFormat_.Get(), mutedBrush_.Get());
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

        if (HasBitmapPixels(state.notification.icon)) {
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
        DrawEllipsisText(appLabel, appRect, smallTextFormat_.Get(), accentBrush_.Get());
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

        // Right-side pill chip for percentage / MUTE (expands if needed)
        const float barLeft = iconCx + badgeSz * 0.5f + 12.0f;
        ComPtr<ID2D1SolidColorBrush> chipBg;
        target_->CreateSolidColorBrush(muted ? D2D1::ColorF(1.0f, 0.25f, 0.22f, 0.20f)
                                             : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f), &chipBg);
        wchar_t value[16] = {};
        if (muted) wcscpy_s(value, ARRAYSIZE(value), L"MUTE");
        else swprintf_s(value, L"%d%%", state.volume.percent);
        textBrush_->SetOpacity(0.95f);
        D2D1_RECT_F chipRect = DrawCenteredPillTag(rect.right - 12.0f, barLeft + 52.0f, cy, 20.0f,
                                                   value, smallTextFormat_.Get(), textBrush_.Get(),
                                                   chipBg.Get(), 46.0f, 16.0f, false);

        // Center volume slider bar + label
        const float barRight = chipRect.left - 12.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(barLeft, cy - 17.0f, barRight, cy - 2.0f);
        mutedBrush_->SetOpacity(0.60f);
        DrawEllipsisText(L"VOLUME", labelRect, smallTextFormat_.Get(), mutedBrush_.Get());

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

        // Status pill on right (ON green pill vs OFF muted pill, expands to fit)
        const float tx = badge.right + 12.0f;
        ComPtr<ID2D1SolidColorBrush> pillBg;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 0.90f)
                                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.12f), &pillBg);
        ComPtr<ID2D1SolidColorBrush> pillFg;
        target_->CreateSolidColorBrush(isOn ? D2D1::ColorF(0.03f, 0.05f, 0.04f, 1.0f)
                                            : D2D1::ColorF(0.85f, 0.85f, 0.88f, 0.85f), &pillFg);
        const std::wstring status = isOn ? L"ON" : L"OFF";
        D2D1_RECT_F statusPill = DrawCenteredPillTag(rect.right - 12.0f, tx + 48.0f, cy, 20.0f,
                                                     status, smallTextFormat_.Get(), pillFg.Get(),
                                                     pillBg.Get(), 38.0f, 16.0f, false);

        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 10.0f, statusPill.left - 8.0f, cy + 10.0f);
        DrawEllipsisText(label, labelRect, textFormat_.Get(), textBrush_.Get());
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

        // Right-aligned status pill (auto-sized so "PAIRED" / "REMOVED" never clips)
        const float tx = badge.right + 12.0f;
        const std::wstring statusText = connected ? L"PAIRED" : L"REMOVED";
        D2D1_RECT_F statusPill = DrawCenteredPillTag(rect.right - 12.0f, tx + 48.0f, cy, 20.0f,
                                                     statusText, smallTextFormat_.Get(),
                                                     ringBorder.Get(), ringBg.Get(), 64.0f, 18.0f, false);

        const std::wstring& name = state.device.deviceName.empty()
            ? (state.device.isBluetoothLike ? std::wstring(L"Bluetooth") : std::wstring(L"USB Device"))
            : state.device.deviceName;
        D2D1_RECT_F nameRect = D2D1::RectF(tx, cy - 10.0f, statusPill.left - 8.0f, cy + 10.0f);
        textBrush_->SetOpacity(0.95f);
        DrawMarqueeText(name, nameRect, textFormat_.Get(), textBrush_.Get(), NowSeconds(), 24.0f);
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

        // Right-aligned percentage chip (expands to fit)
        const float tx = badge.right + 12.0f;
        wchar_t pctBuf[16] = {};
        swprintf_s(pctBuf, L"%d%%", state.battery.percent);
        D2D1_RECT_F chipRect = DrawCenteredPillTag(rect.right - 12.0f, tx + 64.0f, cy, 22.0f,
                                                   pctBuf, smallTextFormat_.Get(),
                                                   toneBrush.Get(), badgeBg.Get(), 48.0f, 16.0f, false);

        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 17.0f, chipRect.left - 8.0f, cy - 1.0f);
        std::wstring label = state.battery.low ? L"LOW BATTERY" : (state.battery.charging ? L"CHARGING" : L"BATTERY");
        mutedBrush_->SetOpacity(0.65f);
        DrawEllipsisText(label, labelRect, smallTextFormat_.Get(), mutedBrush_.Get());

        wchar_t subBuf[96] = {};
        if (state.battery.secondsRemaining != BATTERY_LIFE_UNKNOWN && !state.battery.charging) {
            const DWORD minutes = state.battery.secondsRemaining / 60;
            swprintf_s(subBuf, ARRAYSIZE(subBuf), L"%luh %02lum remaining", minutes / 60, minutes % 60);
        } else {
            wcscpy_s(subBuf, ARRAYSIZE(subBuf), state.battery.charging ? L"Power Connected" : L"On Battery");
        }
        D2D1_RECT_F subRect = D2D1::RectF(tx, cy - 1.0f, chipRect.left - 8.0f, cy + 17.0f);
        textBrush_->SetOpacity(0.95f);
        DrawEllipsisText(subBuf, subRect, textFormat_.Get(), textBrush_.Get());
        textBrush_->SetOpacity(0.90f);
    }

    HWND hwnd_ = nullptr;
    HDC memDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HBITMAP oldBitmap_ = nullptr;
    int bitmapWidth_ = 0;
    int bitmapHeight_ = 0;
    int lastWinW_ = 0;
    int lastWinH_ = 0;

    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    ComPtr<IDWriteTextFormat> textFormat_;
    ComPtr<IDWriteTextFormat> smallTextFormat_;
    ComPtr<IDWriteTextFormat> boldTextFormat_;
    ComPtr<IDWriteTextFormat> hugeTextFormat_;
    ComPtr<IDWriteTextFormat> clockFormat_;
    ComPtr<IDWriteTextFormat> timeFormat_;
    ComPtr<ID2D1SolidColorBrush> accentBrush_;
    ComPtr<ID2D1SolidColorBrush> redBrush_;
    ComPtr<ID2D1SolidColorBrush> textBrush_;
    ComPtr<ID2D1SolidColorBrush> mutedBrush_;
    ComPtr<ID2D1SolidColorBrush> tintBrush_;
    ComPtr<ID2D1SolidColorBrush> shadowBrush_;
    ComPtr<ID2D1StrokeStyle> roundStrokeStyle_;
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

    const auto visibleTimers = CollectVisibleTimerDisplays(settings);
    const bool longStopwatch = settings.showStopwatch && StopwatchElapsed() >= 3600.0;
    float extraTimerWidth = 0.0f;
    if (visibleTimers.empty()) {
        extraTimerWidth = -58.0f;
    } else if (visibleTimers.size() > 1 || (visibleTimers.size() == 1 && !visibleTimers[0].label.empty())) {
        float estW = 14.0f;
        for (size_t i = 0; i < visibleTimers.size(); ++i) {
            if (i > 0) estW += 10.0f;
            if (!visibleTimers[i].label.empty()) {
                estW += std::min(72.0f, static_cast<float>(visibleTimers[i].label.size()) * 7.2f + 6.0f);
            }
            estW += (visibleTimers[i].seconds >= 3600.0 ? 64.0f : 44.0f) + 6.0f;
        }
        extraTimerWidth = std::max(0.0f, estW - 64.0f);
    }

    switch (kind) {
        case IslandKind::Media:
            activity.width = std::clamp(418.0f + (longStopwatch ? 20.0f : 0.0f) + extraTimerWidth, 340.0f, 600.0f);
            activity.height = 40.0f;
            break;
        case IslandKind::Clipboard: {
            float w = 340.0f + (state.clipboard.image ? 22.0f : 0.0f);
            const size_t approxChars = (state.clipboard.image ? 12 : state.clipboard.text.size()) + state.clipboard.appName.size();
            if (approxChars > 18) {
                w = std::min(460.0f, w + static_cast<float>(approxChars - 18) * 5.0f);
            }
            activity.width = w;
            activity.height = 56.0f;
            break;
        }
        case IslandKind::Notification: {
            float w = 360.0f;
            const size_t approxChars = state.notification.app.size() + state.notification.title.size();
            if (approxChars > 26) {
                w = std::min(480.0f, w + static_cast<float>(approxChars - 26) * 4.5f);
            }
            activity.width = w;
            activity.height = 58.0f;
            break;
        }
        case IslandKind::Volume:
            activity.width = 300.0f;
            activity.height = 54.0f;
            break;
        case IslandKind::BatteryLow:
            activity.width = 300.0f;
            activity.height = 52.0f;
            break;
        case IslandKind::CapsLock:
            activity.width = 196.0f;
            activity.height = 42.0f;
            break;
        case IslandKind::Device: {
            float w = 240.0f + (state.device.eventType == DeviceEventType::Disconnected ? 12.0f : 0.0f);
            if (state.device.deviceName.size() > 12) {
                w = std::min(400.0f, w + static_cast<float>(state.device.deviceName.size() - 12) * 7.0f);
            }
            activity.width = w;
            activity.height = 50.0f;
            break;
        }
        case IslandKind::Idle:
        default:
            if (settings.autoHideIdleSeconds == -1 && !g_stopwatchRunning &&
                !settings.tgTimerCountdown && !state.system.micActive && !state.system.cameraActive) {
                activity.width = 0.0f;
                activity.height = 0.0f;
            } else {
                float weatherW = 0.0f;
                if (settings.weather) {
                    const bool wIcon = (settings.weatherDisplay != WeatherDisplayMode::TempOnly);
                    const bool wTemp = (settings.weatherDisplay != WeatherDisplayMode::IconOnly);
                    weatherW = (wIcon ? 20.0f : 0.0f) + (wTemp ? 36.0f : 0.0f) + 10.0f;
                }
                const float baseW = visibleTimers.empty()
                    ? ((state.system.micActive || state.system.cameraActive) ? 140.0f : 116.0f)
                    : ((state.system.micActive || state.system.cameraActive) ? 210.0f : 190.0f);
                const float addW = visibleTimers.empty() ? 0.0f : ((longStopwatch ? 20.0f : 0.0f) + extraTimerWidth);
                activity.width = std::min(580.0f, baseW + addW + weatherW);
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
    const float scale = 1.0f;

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
                const float scale = 1.0f;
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
                if (g_settings.activeThemeIndex == 5) {
                    g_winterFrostDismissed.store(true);
                }
                g_seasonalClickBurst.fetch_add(1);
                g_seasonalLastClickTime.store(NowSeconds());
                g_layoutDirty = true;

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

                const bool isMediaExpanded = (g_currentPillHeight.load() >= 120.0f * g_settings.sizeScale);
                if (mediaActive && isMediaExpanded && (g_idleTab % 2) == 0) {
                    if (ScrubberHit(static_cast<float>(xPos), static_cast<float>(yPos))) {
                        int64_t endTicks = 0;
                        {
                            std::lock_guard lock(g_stateMutex);
                            endTicks = g_state.media.endTicks;
                        }
                        if (endTicks > 0) {
                            g_isScrubbing = true;
                            g_scrubRatio = ComputeScrubberRatio(static_cast<float>(xPos));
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
                    g_scrubRatio = ComputeScrubberRatio(static_cast<float>(xPos));
                    g_layoutDirty = true;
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
                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        const float ratio = ComputeScrubberRatio(static_cast<float>(xPos));
                        SeekMediaSessionAsync(static_cast<int64_t>(ratio * endTicks));
                    }
                    g_layoutDirty = true;
                    return 0;
                }
                if (g_eyePressed) {
                    g_eyePressed = false;
                    if (EyeHit(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam))) {
                        if (g_eyePendingDesktopHide.load()) {
                            g_eyePendingDesktopHide = false;
                            g_eyeAlwaysOnTopOverride = 1;
                            Wh_SetIntValue(L"EyeAlwaysOnTop", 1);
                        } else if (IsAlwaysOnTopEnabled()) {
                            // Animate '\' down first; desktop-only mode engages when slash completes
                            g_eyePendingDesktopHide = true;
                        } else {
                            g_eyeAlwaysOnTopOverride = 1;
                            Wh_SetIntValue(L"EyeAlwaysOnTop", 1);
                            g_desktopModeHidden = false;
                            RECT wr = {};
                            if (GetWindowRect(hwnd, &wr)) {
                                PositionOverlayWindow(hwnd, wr.right - wr.left, wr.bottom - wr.top);
                            }
                        }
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
                
                bool expanded = g_pinnedExpanded.load() || g_clickExpanded.load();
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
                    if (ScrubberHit(static_cast<float>(xPos), static_cast<float>(yPos))) {
                        int64_t endTicks = 0;
                        {
                            std::lock_guard lock(g_stateMutex);
                            endTicks = g_state.media.endTicks;
                        }
                        if (endTicks > 0) {
                            const float ratio = ComputeScrubberRatio(static_cast<float>(xPos));
                            SeekMediaSessionAsync(static_cast<int64_t>(ratio * endTicks));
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

        case WM_APP_NEW_EVENT:
            g_pendingNudgeEvent.store(true);
            return 0;

        case WM_APP_RELOAD_SETTINGS:
            LoadSettings(wParam != 0);
            return 0;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_RBUTTONUP: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &pt);
            OpenCustomContextMenu(pt);
            return 0;
        }
    }

    if (msg == g_shellHookMessage) {
        g_desktopCheckNeeded.store(true);
        if (wParam == HSHELL_WINDOWCREATED) {
            CaptureShellNotification(reinterpret_cast<HWND>(lParam));
        }
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void CALLBACK DesktopWinEventProc(HWINEVENTHOOK, DWORD, HWND eventHwnd, LONG idObject,
                                  LONG idChild, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF &&
        eventHwnd != g_hwnd && eventHwnd != g_menu.hwnd) {
        g_desktopCheckNeeded.store(true);
    }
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
    {
        // Keep the island visible during taskbar thumbnail / Aero Peek previews when uncovered
        BOOL excludeFromPeek = TRUE;
        DwmSetWindowAttribute(hwnd, static_cast<DWMWINDOWATTRIBUTE>(12), &excludeFromPeek, sizeof(excludeFromPeek));
    }
    g_desktopModeHidden.store(false);
    g_eyeSlashProgress = IsAlwaysOnTopEnabled() ? 0.0f : 1.0f;
    g_w11MorphProgress = g_settings.w11Style ? 1.0f : 0.0f;
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    if (!IsAlwaysOnTopEnabled()) {
        EnsureDesktopZOrder(hwnd);
    }

    Renderer renderer;
    if (!renderer.Initialize(hwnd)) {
        DestroyWindow(hwnd);
        g_hwnd = nullptr;
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    WNDCLASSEXW mwc = {};
    mwc.cbSize = sizeof(mwc);
    mwc.lpfnWndProc = MenuWndProc;
    mwc.hInstance = wc.hInstance;
    mwc.lpszClassName = kMenuWindowClass;
    mwc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&mwc);

    HWND menuHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kMenuWindowClass, L"TGIslandMenu", WS_POPUP, 0, 0, 268, 400,
        nullptr, nullptr, wc.hInstance, nullptr);
    g_menu.hwnd = menuHwnd;
    MenuRenderer menuRenderer;
    if (menuHwnd) {
        menuRenderer.Initialize(menuHwnd);
    }

    HWINEVENTHOOK desktopHook = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND, nullptr,
        DesktopWinEventProc,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);

    SpringValue widthSpring;
    SpringValue heightSpring;
    SpringValue nudgeSpring;
    widthSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 110.0f) * g_settings.sizeScale);
    heightSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 36.0f) * g_settings.sizeScale);
    nudgeSpring.Reset(0.0f);

    ComPtr<IAudioEndpointVolume> cachedVolume;
    std::wstring cachedVolumeDeviceId;

    IslandKind previousPrimary = IslandKind::Idle;
    auto previousFrame = std::chrono::steady_clock::now();
    double nextBatteryPoll = 0.0;
    double nextSystemPoll = 0.0;
    double nextPrivacyPoll = 0.0;

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MSG message = {};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (g_pendingNudgeEvent.exchange(false)) {
            nudgeSpring.value = -6.0f;
            nudgeSpring.velocity = 0.0f;
            nudgeSpring.target = 0.0f;
        }

        RefreshTgTimerSnapshot();
        const double now = NowSeconds();
        if (now >= nextBatteryPoll) {
            UpdateBatterySnapshot();
            nextBatteryPoll = now + 15.0;
        }
        if (now >= nextSystemPoll) {
            UpdateSystemSnapshot(cachedVolume, cachedVolumeDeviceId);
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

        const bool pinned = g_pinnedExpanded.load();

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
        const bool desktopHidden = g_desktopModeHidden.load();
        const bool rawHover = !desktopHidden && IsWindowVisible(hwnd) &&
                              IsCursorInVisiblePill(cursor, windowRect, widthSpring.value, heightSpring.value,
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
        const bool freshDown = (lDown && !s_wasLButtonDown) || (rDown && !s_wasRButtonDown);
        const bool freshOutsideClick = freshDown && (!rawHover || occluded);
        s_wasLButtonDown = lDown;
        s_wasRButtonDown = rDown;

        if (g_menu.open) {
            if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
                CloseCustomContextMenu();
            } else if (freshDown && (now - g_menu.openedAt) > 0.12) {
                RECT mrc = {g_menu.winX, g_menu.winY, g_menu.winX + g_menu.winW, g_menu.winY + g_menu.winH};
                if (!PtInRect(&mrc, cursor)) {
                    CloseCustomContextMenu();
                }
            }
        }

        bool needsRender = false;
        if (freshOutsideClick) {
            bool overOpenMenu = false;
            if (g_menu.open) {
                RECT mrc = {g_menu.winX, g_menu.winY, g_menu.winX + g_menu.winW, g_menu.winY + g_menu.winH};
                overOpenMenu = (PtInRect(&mrc, cursor) != FALSE);
            }
            if (!overOpenMenu && g_clickExpanded.exchange(false)) needsRender = true;
            if (g_isScrubbing.exchange(false)) needsRender = true;
            if (g_pressedMediaButton.exchange(-1) != -1) needsRender = true;
            if (rawHover && occluded) {
                g_suppressHoverUntilLeave = true;
            }
        }

        const bool hover = rawHover && !occluded && !g_suppressHoverUntilLeave.load();
        if (!hover && g_winterFrostDismissed.load()) {
            g_winterFrostDismissed.store(false);
        }
        g_isHovered.store(hover);
        g_currentPillWidth.store(widthSpring.value);
        g_currentPillHeight.store(heightSpring.value);
        g_currentPillNudge.store(nudgeSpring.value);

        if (!hover && g_clickExpanded.load() && g_settings.expandOnHover) {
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

        const float localCursorX = static_cast<float>(cursor.x - windowRect.left);
        const float localCursorY = static_cast<float>(cursor.y - windowRect.top);
        const bool overStopwatch = StopwatchHit(localCursorX, localCursorY);
        // Keep the compact target still while clicking/hovering stopwatch, right strip, or eye icon.
        const bool overEye = EyeHit(localCursorX, localCursorY);
        const bool overRightStrip = (primary.kind == IslandKind::Idle &&
                                     g_stopwatchRect.right > g_stopwatchRect.left &&
                                     localCursorX >= g_stopwatchRect.left);
        const bool compactStopwatchHover = (overStopwatch || overEye || overRightStrip) &&
                                           heightSpring.value < 100.0f * g_settings.sizeScale;
        static bool s_hoverExpandLocked = false;
        if (!hover) {
            s_hoverExpandLocked = false;
        }
        bool isHoverExpanded = false;
        if (g_settings.expandOnHover) {
            if (hover) {
                if (s_hoverExpandLocked) {
                    isHoverExpanded = true;
                } else if (!compactStopwatchHover) {
                    s_hoverExpandLocked = true;
                    isHoverExpanded = true;
                }
            }
        } else {
            isHoverExpanded = g_clickExpanded.load();
        }
        
        if (currentlyHidden && !g_settings.unhideOnHover && primary.kind == IslandKind::Idle) {
            isHoverExpanded = false;
            s_hoverExpandLocked = false;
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
            (g_settings.gameOverlay || g_gameOverlayPinned.load())) {
            primary.width = 418.0f * g_settings.sizeScale;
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

        float widthStiffness = 210.0f;
        float widthDamping = 27.0f;
        float widthStepDt = dt * speed;
        if (isWidthExpanding) {
            widthStiffness = 185.0f;
            widthDamping = 26.5f;
            widthStepDt *= 0.90f;
        } else if (targetWidth < widthSpring.value) {
            widthStiffness = 215.0f;
            widthDamping = 28.5f;
        }

        float heightStiffness = 210.0f;
        float heightDamping = 27.0f;
        float heightStepDt = dt * speed;
        if (isHeightExpanding) {
            heightStiffness = 185.0f;
            heightDamping = 26.5f;
            heightStepDt *= 0.90f;
        } else if (targetHeight < heightSpring.value) {
            heightStiffness = 215.0f;
            heightDamping = 28.5f;
        }

        constexpr int kSpringSubSteps = 3;
        const float wSubDt = widthStepDt / static_cast<float>(kSpringSubSteps);
        const float hSubDt = heightStepDt / static_cast<float>(kSpringSubSteps);
        for (int s = 0; s < kSpringSubSteps; ++s) {
            widthSpring.Step(wSubDt, widthStiffness, widthDamping);
            heightSpring.Step(hSubDt, heightStiffness, heightDamping);
        }
        if (widthSpring.value < 0.0f) {
            widthSpring.value = 0.0f;
            widthSpring.velocity = 0.0f;
        }
        if (heightSpring.value < 0.0f) {
            heightSpring.value = 0.0f;
            heightSpring.velocity = 0.0f;
        }

        nudgeSpring.Step(dt * speed, 280.0f, 24.0f);

        // Smoothly morph between Normal pill (0.0) and Windows 11 card style (1.0) with an expanding pop
        static bool s_prevW11Style = g_settings.w11Style;
        if (g_settings.w11Style != s_prevW11Style) {
            s_prevW11Style = g_settings.w11Style;
            widthSpring.velocity += 220.0f * g_settings.sizeScale;
            heightSpring.velocity += 105.0f * g_settings.sizeScale;
            needsRender = true;
        }
        const float w11Target = g_settings.w11Style ? 1.0f : 0.0f;
        if (std::abs(g_w11MorphProgress - w11Target) > 0.003f) {
            const float morphStep = dt * 3.8f * speed;
            if (g_w11MorphProgress < w11Target) {
                g_w11MorphProgress = std::min(w11Target, g_w11MorphProgress + morphStep);
            } else {
                g_w11MorphProgress = std::max(w11Target, g_w11MorphProgress - morphStep);
            }
            needsRender = true;
        } else {
            g_w11MorphProgress = w11Target;
        }

        // Animate eye '\' slash downward from top; enter desktop-only mode when bottom tip completes
        const bool wantSlash = !IsAlwaysOnTopEnabled() || g_eyePendingDesktopHide.load();
        const float slashTarget = wantSlash ? 1.0f : 0.0f;
        if (std::abs(g_eyeSlashProgress - slashTarget) > 0.004f) {
            const float slashStep = dt * (wantSlash ? 3.8f : 4.5f);
            if (g_eyeSlashProgress < slashTarget) {
                g_eyeSlashProgress = std::min(slashTarget, g_eyeSlashProgress + slashStep);
            } else {
                g_eyeSlashProgress = std::max(slashTarget, g_eyeSlashProgress - slashStep);
            }
            needsRender = true;
        } else {
            g_eyeSlashProgress = slashTarget;
        }

        if (g_eyePendingDesktopHide.load() && g_eyeSlashProgress >= 1.0f) {
            g_eyePendingDesktopHide = false;
            g_eyeAlwaysOnTopOverride = 0;
            Wh_SetIntValue(L"EyeAlwaysOnTop", 0);
            g_layoutDirty = true;
            needsRender = true;
        }

        // Desktop-only visibility: sit just above Desktop (below all app windows) so apps naturally cover it when overlapping
        static bool s_prevAlwaysOnTop = true;
        static double s_nextDesktopCheck = 0.0;
        const bool curAlwaysOnTop = IsAlwaysOnTopEnabled();
        if (!curAlwaysOnTop && !g_eyePendingDesktopHide.load()) {
            if (s_prevAlwaysOnTop || g_desktopCheckNeeded.exchange(false) || now >= s_nextDesktopCheck) {
                EnsureDesktopZOrder(hwnd);
                s_nextDesktopCheck = now + 0.35;
            }
        } else if (!s_prevAlwaysOnTop && curAlwaysOnTop) {
            RECT wr = {};
            if (GetWindowRect(hwnd, &wr)) {
                PositionOverlayWindow(hwnd, wr.right - wr.left, wr.bottom - wr.top);
            }
        }
        s_prevAlwaysOnTop = curAlwaysOnTop;
        g_desktopModeHidden.store(false);

        // Seasonal theme animation & cursor physics (only animate when visible & interacting)
        bool seasonalAnimating = false;
        const bool seasonalVisible = (widthSpring.value >= 2.0f && heightSpring.value >= 2.0f && !isHidden);
        if (!seasonalVisible) {
            g_seasonalClickBurst.exchange(0);
        } else if (g_settings.activeThemeIndex == 5) {
            const float targetFrost = g_winterFrostDismissed.load() ? 0.0f : 1.0f;
            const float step = dt * (g_winterFrostDismissed.load() ? 3.8f : 1.3f);
            if (std::abs(g_winterFrostAmount - targetFrost) > 0.005f) {
                g_winterFrostAmount = (g_winterFrostAmount < targetFrost)
                    ? std::min(targetFrost, g_winterFrostAmount + step)
                    : std::max(targetFrost, g_winterFrostAmount - step);
                seasonalAnimating = true;
            } else {
                g_winterFrostAmount = targetFrost;
            }
        } else if (g_settings.activeThemeIndex == 6) {
            if (!g_springLeavesInit) {
                for (size_t i = 0; i < g_springLeaves.size(); ++i) {
                    g_springLeaves[i].nx = 0.08f + static_cast<float>(i) * 0.115f;
                    g_springLeaves[i].ny = (i % 2 == 0) ? 0.28f : 0.72f;
                    g_springLeaves[i].angle = static_cast<float>(i) * 0.8f;
                    g_springLeaves[i].angularVel = ((i % 2 == 0) ? 0.6f : -0.6f);
                    g_springLeaves[i].size = 5.0f + static_cast<float>(i % 3) * 1.5f;
                    g_springLeaves[i].isBlossom = (i % 2 == 1);
                }
                g_springLeavesInit = true;
            }
            static POINT s_prevCursor = {};
            static bool s_hasPrevCursor = false;
            float cursorDx = 0.0f;
            float cursorDy = 0.0f;
            float curNx = 0.5f;
            float curNy = 0.5f;
            if (hover && widthSpring.value > 4.0f && heightSpring.value > 4.0f) {
                const float lx = static_cast<float>(cursor.x - windowRect.left) - kRenderPadX;
                const float ly = static_cast<float>(cursor.y - windowRect.top) - (kRenderPadY + nudgeSpring.value);
                curNx = std::clamp(lx / widthSpring.value, 0.0f, 1.0f);
                curNy = std::clamp(ly / heightSpring.value, 0.0f, 1.0f);
                if (s_hasPrevCursor) {
                    cursorDx = std::clamp((cursor.x - s_prevCursor.x) / std::max(20.0f, widthSpring.value), -0.35f, 0.35f);
                    cursorDy = std::clamp((cursor.y - s_prevCursor.y) / std::max(16.0f, heightSpring.value), -0.35f, 0.35f);
                }
                s_prevCursor = cursor;
                s_hasPrevCursor = true;
            } else {
                s_hasPrevCursor = false;
            }
            const int clicks = g_seasonalClickBurst.exchange(0);
            bool anyLeafMoving = false;
            for (size_t i = 0; i < g_springLeaves.size(); ++i) {
                auto& leaf = g_springLeaves[i];
                if (hover) {
                    leaf.vx += 0.04f * std::cos(static_cast<float>(now) * 1.1f + static_cast<float>(i)) * dt;
                    leaf.vy += 0.05f * std::sin(static_cast<float>(now) * 1.4f + static_cast<float>(i) * 1.7f) * dt;
                    const float dx = leaf.nx - curNx;
                    const float dy = leaf.ny - curNy;
                    const float dist2 = dx * dx + dy * dy;
                    if (dist2 < 0.08f) {
                        const float push = (0.08f - dist2) * 14.0f;
                        const float dist = std::max(0.02f, std::sqrt(dist2));
                        leaf.vx += ((dx / dist) * push * 0.25f + cursorDx * 9.0f) * dt * 6.0f;
                        leaf.vy += ((dy / dist) * push * 0.45f + cursorDy * 9.0f) * dt * 6.0f;
                        leaf.angularVel += (cursorDx - cursorDy) * 8.0f;
                    }
                }
                if (clicks > 0) {
                    const float angle = static_cast<float>(i) * 2.39996f + static_cast<float>(now);
                    leaf.vx += std::cos(angle) * 0.95f;
                    leaf.vy += std::sin(angle) * 1.35f;
                    leaf.angularVel += ((i % 2 == 0) ? 7.5f : -7.5f);
                }
                leaf.vx *= std::exp(-2.8f * dt);
                leaf.vy *= std::exp(-2.8f * dt);
                leaf.angularVel *= std::exp(-2.2f * dt);
                if (std::abs(leaf.vx) < 0.004f) leaf.vx = 0.0f;
                if (std::abs(leaf.vy) < 0.004f) leaf.vy = 0.0f;
                if (std::abs(leaf.angularVel) < 0.01f) leaf.angularVel = 0.0f;
                if (leaf.vx != 0.0f || leaf.vy != 0.0f || leaf.angularVel != 0.0f) {
                    anyLeafMoving = true;
                }
                leaf.nx += leaf.vx * dt;
                leaf.ny += leaf.vy * dt;
                leaf.angle += leaf.angularVel * dt;
                if (leaf.nx < 0.05f) { leaf.nx = 0.05f; leaf.vx = std::abs(leaf.vx) * 0.7f; }
                if (leaf.nx > 0.95f) { leaf.nx = 0.95f; leaf.vx = -std::abs(leaf.vx) * 0.7f; }
                if (leaf.ny < 0.16f) { leaf.ny = 0.16f; leaf.vy = std::abs(leaf.vy) * 0.7f; }
                if (leaf.ny > 0.84f) { leaf.ny = 0.84f; leaf.vy = -std::abs(leaf.vy) * 0.7f; }
            }
            seasonalAnimating = (hover || isHoverExpanded || pinned || anyLeafMoving);
        } else if (g_settings.activeThemeIndex == 7 || g_settings.activeThemeIndex == 8) {
            g_seasonalClickBurst.exchange(0);
            const bool recentClick = (now - g_seasonalLastClickTime.load()) < 1.0;
            seasonalAnimating = (hover || isHoverExpanded || pinned || recentClick);
        } else {
            g_seasonalClickBurst.exchange(0);
        }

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

        // Active Monitor Tracking (Follow Mouse) + dynamic per-monitor DPI scaling
        if (g_settings.targetMonitor == -1) {
            static HMONITOR s_lastMonitor = nullptr;
            POINT pt;
            GetCursorPos(&pt);
            HMONITOR currentMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
            if (currentMonitor != s_lastMonitor) {
                s_lastMonitor = currentMonitor;
                if (g_settings.autoDpiScale) {
                    const float newDpi = GetMonitorDpiScale(currentMonitor);
                    if (std::abs(newDpi - g_currentDpiScale) > 0.01f) {
                        g_currentDpiScale = newDpi;
                        g_settings.sizeScale = g_baseUserScale * newDpi;
                    }
                }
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

        // Only render continuously while something is actively animating
        const bool mediaAnimating =
            (primary.kind == IslandKind::Media) &&
            (snapshot.media.playing ||
             ((now - snapshot.lastAudioActiveTime) < 1.0) ||
             g_marqueeActive.load() ||
             g_isScrubbing.load() ||
             (g_pressedMediaButton.load() != -1));
        if (mediaAnimating || primary.kind == IslandKind::BatteryLow ||
            primary.kind == IslandKind::Clipboard || primary.kind == IslandKind::Notification) {
            needsRender = true;
        }

        static unsigned long long previousStopwatchSecond = 0;
        unsigned long long timerHash = static_cast<unsigned long long>(StopwatchElapsed());
        if (g_settings.tgTimerCountdown) {
            const auto vTimers = CollectVisibleTimerDisplays(g_settings);
            for (const auto& t : vTimers) {
                timerHash = timerHash * 1315423911ULL + static_cast<unsigned long long>(t.seconds);
            }
        }
        static double s_nextIdleWeatherRender = 0.0;
        const bool weatherActiveVisible =
            g_settings.weather &&
            (g_settings.weatherDisplay != WeatherDisplayMode::TempOnly) &&
            (primary.kind == IslandKind::Idle || secondary) &&
            !isHidden;
        bool weatherAnimating = false;
        if (weatherActiveVisible) {
            if (hover || isHoverExpanded || pinned || g_menu.open) {
                weatherAnimating = true;
            } else if (now >= s_nextIdleWeatherRender) {
                s_nextIdleWeatherRender = now + 0.16; // ~6 fps subtle animation when idle
                weatherAnimating = true;
            }
        }
        if ((timerHash != previousStopwatchSecond || seasonalAnimating || weatherAnimating) &&
            (primary.kind == IslandKind::Idle || primary.kind == IslandKind::Media || secondary ||
             (g_settings.activeThemeIndex >= 5 && widthSpring.value >= 2.0f))) needsRender = true;
        previousStopwatchSecond = timerHash;

        // Privacy dots
        if (snapshot.system.micActive || snapshot.system.cameraActive) {
            needsRender = true;
        }
        
        // Clock changes once a minute (Idle and Media pills both show the clock)
        static SYSTEMTIME prevTime = {};
        if ((primary.kind == IslandKind::Idle || primary.kind == IslandKind::Media) && !isHidden) {
            SYSTEMTIME local = {};
            GetLocalTime(&local);
            if (local.wMinute != prevTime.wMinute || local.wHour != prevTime.wHour) {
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
        static bool prevMediaPlaying = false;
        static bool prevMediaAvailable = false;
        static std::wstring prevMediaTitle;
        static std::wstring prevMediaArtist;
        static bool prevWeatherAvail = false;
        static double prevWeatherTemp = -999.0;
        static WeatherCondition prevWeatherCond = WeatherCondition::PartlyCloudy;
        
        const uint64_t notifIconGen = snapshot.notification.icon ? snapshot.notification.icon->generation : 0;
        const uint64_t clipIconGen = snapshot.clipboard.appIcon ? snapshot.clipboard.appIcon->generation : 0;
        const bool showMetrics = (primary.kind == IslandKind::Idle) &&
                                 (g_settings.gameOverlay || g_gameOverlayPinned.load());

        if (snapshot.media.artGeneration != prevArtGen ||
            snapshot.media.sourceIconGeneration != prevSrcIconGen ||
            snapshot.media.title != prevMediaTitle ||
            snapshot.media.artist != prevMediaArtist ||
            snapshot.media.playing != prevMediaPlaying ||
            snapshot.media.available != prevMediaAvailable ||
            snapshot.weather.available != prevWeatherAvail ||
            std::abs(snapshot.weather.tempC - prevWeatherTemp) > 0.1 ||
            snapshot.weather.condition != prevWeatherCond ||
            notifIconGen != prevNotifIconGen ||
            clipIconGen != prevClipIconGen ||
            (showMetrics && (snapshot.system.cpuPercent != prevCpu ||
                             snapshot.system.memoryPercent != prevRam ||
                             snapshot.system.diskFreePercent != prevDisk)) ||
            snapshot.system.volumePercent != prevVol ||
            snapshot.system.volumeMuted != prevMuted ||
            snapshot.battery.percent != prevBat ||
            snapshot.battery.charging != prevCharging) {
            needsRender = true;
            prevArtGen = snapshot.media.artGeneration;
            prevSrcIconGen = snapshot.media.sourceIconGeneration;
            prevMediaTitle = snapshot.media.title;
            prevMediaArtist = snapshot.media.artist;
            prevMediaPlaying = snapshot.media.playing;
            prevMediaAvailable = snapshot.media.available;
            prevWeatherAvail = snapshot.weather.available;
            prevWeatherTemp = snapshot.weather.tempC;
            prevWeatherCond = snapshot.weather.condition;
            prevNotifIconGen = notifIconGen;
            prevClipIconGen = clipIconGen;
            if (showMetrics) {
                prevCpu = snapshot.system.cpuPercent;
                prevRam = snapshot.system.memoryPercent;
                prevDisk = snapshot.system.diskFreePercent;
            }
            prevVol = snapshot.system.volumePercent;
            prevMuted = snapshot.system.volumeMuted;
            prevBat = snapshot.battery.percent;
            prevCharging = snapshot.battery.charging;
        }

        if (needsRender) {
            renderer.Render(snapshot, g_settings, primary, secondary,
                            widthSpring.value, heightSpring.value, nudgeSpring.value,
                            hover, pinned, now);
        }

        if (g_menu.open) {
            bool menuAnim = false;
            const float mStep = dt * 6.8f;
            auto StepTarget = [&](float& val, float target) {
                if (std::abs(val - target) > 0.004f) {
                    val = (val < target) ? std::min(target, val + mStep) : std::max(target, val - mStep);
                    menuAnim = true;
                } else {
                    val = target;
                }
            };
            StepTarget(g_menu.weatherSubAnim, g_menu.weatherSubOpen ? 1.0f : 0.0f);
            StepTarget(g_menu.tempUnitSubAnim, (g_menu.weatherSubOpen && g_menu.tempUnitSubOpen) ? 1.0f : 0.0f);
            StepTarget(g_menu.stopwatchSubAnim, g_menu.stopwatchSubOpen ? 1.0f : 0.0f);
            StepTarget(g_menu.timerSubAnim, g_menu.timerSubOpen ? 1.0f : 0.0f);
            for (int i = 0; i < 5; ++i) {
                StepTarget(g_menu.sectionAnim[i], g_menu.sectionCollapsed[i] ? 1.0f : 0.0f);
            }
            if (g_tgStopwatchSyncing.load()) {
                if ((now >= g_tgStopwatchSyncMinEnd.load() && g_tgStopwatchSyncDone.load()) ||
                    now >= g_tgStopwatchSyncMaxEnd.load()) {
                    g_tgStopwatchSyncing.store(false);
                    g_menu.dirty = true;
                } else {
                    menuAnim = true;
                }
            }
            if (g_tgCountdownSyncing.load()) {
                if ((now >= g_tgCountdownSyncMinEnd.load() && g_tgCountdownSyncDone.load()) ||
                    now >= g_tgCountdownSyncMaxEnd.load()) {
                    g_tgCountdownSyncing.store(false);
                    g_menu.dirty = true;
                } else {
                    menuAnim = true;
                }
            }
            if (menuAnim || g_menu.dirty || g_menuReloadDirty.exchange(false)) {
                g_menu.dirty = false;
                menuRenderer.Render(now);
            }
        }

        const bool fastFrame = needsRender || seasonalAnimating || g_menu.open;
        WaitForSingleObject(g_stopEvent, fastFrame ? 8 : 16);
    }

    if (desktopHook) {
        UnhookWinEvent(desktopHook);
        desktopHook = nullptr;
    }

    CloseCustomContextMenu();
    menuRenderer.Shutdown();
    if (menuHwnd) {
        DestroyWindow(menuHwnd);
        g_menu.hwnd = nullptr;
    }
    UnregisterClassW(kMenuWindowClass, wc.hInstance);

    cachedVolume.Reset();
    renderer.Shutdown();
    DestroyWindow(hwnd);
    g_hwnd = nullptr;
    UnregisterClassW(kWindowClass, wc.hInstance);

    if (g_gpuQuery) {
        PdhCloseQuery(g_gpuQuery);
        g_gpuQuery = nullptr;
        g_gpuCounter = nullptr;
    }

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }

    return 0;
}

bool StartThreads() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_mediaWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_weatherWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_mediaWakeEvent || !g_weatherWakeEvent) {
        return false;
    }

    g_renderThread = CreateThread(nullptr, 0, RenderThreadProc, nullptr, 0, nullptr);
    if (!g_renderThread) {
        return false;
    }

    if (g_settings.tgTimerSync || g_settings.tgTimerCountdown) {
        g_tgTimerThread = CreateThread(nullptr, 0, TgTimerThreadProc, nullptr, 0, nullptr);
    }
    g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
    g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
    g_keyboardThread = CreateThread(nullptr, 0, KeyboardThreadProc, nullptr, 0, &g_keyboardThreadId);
    g_weatherThread = CreateThread(nullptr, 0, WeatherThreadProc, nullptr, 0, nullptr);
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
    if (g_mediaWakeEvent) {
        CloseHandle(g_mediaWakeEvent);
        g_mediaWakeEvent = nullptr;
    }
    if (g_weatherWakeEvent) {
        CloseHandle(g_weatherWakeEvent);
        g_weatherWakeEvent = nullptr;
    }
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
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_APP_RELOAD_SETTINGS, 1, 0);
    } else {
        LoadSettings(true);
    }
}

void WhTool_ModUninit() {
    RestoreOriginalGammaRamp();
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    }
    StopThreads();
    RestoreOriginalGammaRamp();
    Wh_Log(L"TGIsland unloaded.");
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
