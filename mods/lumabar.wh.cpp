// ==WindhawkMod==
// @id              lumabar
// @name            LumaBar
// @description     Desktop dimming & color-temperature overlay with taskbar-scroll volume/brightness control and a floating control panel.
// @version         1.7.1
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         explorer.exe
// @compilerOptions -Wl,--export-all-symbols -lcomctl32 -luser32 -lgdi32 -ldwmapi -lole32 -ldxva2
// @license         BSD-3-Clause
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# LumaBar

A lightweight desktop dimming & color-temperature overlay for Windows with taskbar-scroll system volume and Ctrl+scroll brightness control, plus a compact floating display-control panel. It does not attempt hardware brightness control.

## Features

- Adjustable black-overlay opacity from 0% (no dimming) to 95% (near-black).
- Works across the full virtual desktop, including multiple monitors.
- Click-through and non-activating: normal mouse and keyboard interaction continues.
- Excludes applications by their exact executable path.
- Dimming returns automatically when an excluded application is minimized, closed,
  or no longer the foreground application.
- Ctrl+Alt+Up makes the screen brighter (reduces overlay opacity) in 5-point steps.
- Ctrl+Alt+Down makes the screen darker (increases overlay opacity) in 5-point steps.
- Ctrl+Alt+End toggles display effects on/off; Ctrl+Alt+F11 remains as a fallback toggle.
- Ctrl+Alt+B opens a compact floating flyout with brightness and temperature controls; Ctrl+Alt+Home restores Default temperature. All six global shortcuts are configurable in Windhawk Settings.
- When Follow Translucent Windows background settings is OFF, the control panel can use a transparent background with an independently configurable software shadow, or Dimmer's native Windows Desktop Acrylic background. Panel width and height are configurable.
- Panel placement, taskbar-edge reveal, animation style and duration, icon transition style, icon/slider colors, brightness limits, temperature limits, and global shortcuts are configurable in Windhawk Settings. Ctrl+drag the panel to move it; the position is remembered when enabled. The panel can also be linked to Windows Quick Settings (Control Center).
- Reverting or changing settings does not modify the separate Translucent Windows mod.
- No separate Dimmer application or tray app is required; the overlay runs in the first eligible Explorer process.

## Configure

Open the mod's **Settings** in Windhawk to configure the background behavior, panel placement, whether it animates from behind the taskbar, Control Center integration, hotkeys, animation styles, colors, and brightness/temperature ranges. Follow Translucent Windows background settings takes priority when enabled; Transparent control panel is used only when Follow is disabled. Show control panel shadow independently controls the software shadow. Hold Ctrl and drag the panel with the left mouse button to move it; when Remember panel position is enabled, the coordinates are saved in this mod's local storage. The flame icon toggles Default tint; the configurable reset-temperature shortcut resets it immediately. Excluded executable paths use the application's actual `.exe` path, not a Start-menu shortcut (`.lnk`).

## Panel background mode priority

- **Follow Translucent Windows background settings = ON:** Translucent Windows owns the backdrop, regardless of the transparent-panel and shadow settings.
- **Follow = OFF, Transparent control panel = ON:** no backdrop host is created; the control panel background is transparent. Show control panel shadow independently controls whether the software shadow is drawn.
- **Follow = OFF, Transparent control panel = OFF:** Dimmer requests Windows Desktop Acrylic on supported Windows 11 builds.

## Important limitations

- The default panel background is fully transparent. A soft software shadow is rendered in the transparent padding outside the controls; the shadow is intentionally click-through. The old glass mode remains available as an option, but depends on the Windows/DWM backdrop rendering path.
- Five embedded sprite frames are used for each icon. The icon state changes every 20% of the configured slider range, with selectable match-and-appear, cross-fade, pop, or none transitions. Temperature values are displayed as 0–100% mapped from configured minimum to maximum Kelvin values.
- This is a user-mode overlay, not hardware brightness control. It does not reduce the
  monitor backlight or its power usage.
- Exclusive-fullscreen games, protected video paths, UAC's secure desktop, and some
  hardware-accelerated presentation modes may bypass or appear above the overlay.
- Packaged/UWP applications can expose a host process (for example, `ApplicationFrameHost.exe`)
  as the foreground process. In those cases, excluding the packaged app's own executable
  path may not match; exclude the actual foreground host path if appropriate.
- The overlay runs inside the first eligible Explorer process. A named mutex prevents
  duplicate overlays if Windows has multiple Explorer processes.
- Default global shortcuts are **Ctrl+Alt+Up** (brighter), **Ctrl+Alt+Down** (darker),
  **Ctrl+Alt+End** (toggle), **Ctrl+Alt+F11** (fallback toggle), **Ctrl+Alt+B** (panel),
  and **Ctrl+Alt+Home** (reset color temperature to Default); all can be changed in Settings.
- Optional Control Center integration opens the panel with Windows Quick Settings and closes it when Quick Settings closes. A panel opened/owned by Control Center ignores the auto-hide timeout. Opening it manually with the configured panel hotkey always uses the auto-hide timeout, even during a Control Center session.
- Brightness shortcuts adjust the current runtime level in 5-point steps, clamped to the configured brightness slider range. The configured Windhawk opacity setting is not changed by hotkeys; a mod reload restores it.
- If another app has already registered a shortcut, the mod log reports that shortcut
  could not be registered. Arrow-key shortcuts repeat when held down.

- The mod targets explorer.exe directly and does not use the dedicated tool-mod launcher.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Enabled: true
  $name: Enable dimming
  $description: Turns the overlay on or off. Ctrl+Alt+End toggles it temporarily; Ctrl+Alt+F11 is a fallback.
- BrightnessControlMode: overlay
  $name: Brightness control mode
  $description: Choose software overlay dimming (for monitors without hardware brightness control) or actual hardware monitor brightness via DDC/CI (for supported monitors/laptops).
  $options:
    - overlay: Software overlay dimming
    - hardware: Hardware monitor brightness (DDC/CI)
- DimTaskbar: false
  $name: Dim taskbar
  $description: When OFF (default), the dimming overlay stays behind the taskbar so the taskbar and taskbar widgets (such as battery indicators) remain visible and unaffected. When ON, the overlay also dims the taskbar.
- TaskbarScrollVolume: true
  $name: Scroll taskbar to change system volume
  $description: Scroll the mouse wheel over the taskbar to raise or lower Windows system volume.
- TaskbarScrollDimming: true
  $name: Ctrl+Scroll taskbar to change brightness
  $description: Hold Ctrl and scroll the mouse wheel over the taskbar to adjust overlay brightness and show the brightness slider.
- VolumeScrollStep: 2
  $name: Taskbar volume scroll step (%)
  $description: How much system volume changes per scroll wheel notch.
  #! $min: 1
  #! $max: 10
  #! $format: slider
- DimAmount: 35
  $name: Black overlay opacity
  $description: 0 means no dimming; 95 is near-black. Higher values look darker.
  #! $min: 0
  #! $max: 95
  #! $format: slider
- ExcludedApps: [""]
  $name: Excluded executable paths
  $description: Add one full executable path per list item. Dimming is hidden only while that app is foreground.
- PanelRevealFromTaskbar: false
  $name: Appear/disappear behind the taskbar
  $description: When enabled, the panel is revealed from behind the taskbar and slides back behind it when closing. If Windows does not allow the taskbar to cover the panel, Dimmer falls back to a taskbar-edge slide.
- ShowPanelWithControlCenter: true
  $name: Show panel with Control Center (Win+A)
  $description: Open the panel when Windows Quick Settings opens and close it when Quick Settings closes. While the panel is Control Center-managed, its auto-hide delay is ignored. Ctrl+Alt+B remains independent and uses the configured auto-hide delay.
- FollowTranslucentWindowsSettings: false
  $name: Follow Translucent Windows background settings
  $description: When OFF (default), LumaBar uses Windows 11's native Desktop Acrylic backdrop (matching the native volume slider). Turn ON only if you want the separate Translucent Windows mod to override the panel background.
- PanelAnimation: springGlide
  $name: Panel opening/closing animation
  $options:
    - springGlide: Spring glide (custom smooth slide & fade)
    - dissolveRise: Dissolve and rise / dissolve and slide down
    - fadeRise: Fade and rise / fade and slide down
    - slide: Slide only
    - fade: Fade only
    - none: No animation
- PanelAnimationDurationMs: 320
  $name: Panel animation duration (ms)
  #! $min: 100
  #! $max: 1000
  #! $format: slider
- PanelAutoHideMs: 2500
  $name: Panel auto-hide delay (ms)
  $description: Delay after the pointer leaves the panel. Minimum is 500 ms.
  #! $min: 500
  #! $max: 15000
  #! $format: slider
- BrighterHotkey: "ctrl+alt+38"
  $name: Brightness up shortcut
  $description: Global shortcut to make the screen brighter. Defaults to Ctrl+Alt+Up.
  #! $format: hotkey
- DarkerHotkey: "ctrl+alt+40"
  $name: Brightness down shortcut
  $description: Global shortcut to make the screen darker. Defaults to Ctrl+Alt+Down.
  #! $format: hotkey
- ToggleEffectsHotkey: "ctrl+alt+35"
  $name: Toggle display effects shortcut
  $description: Global shortcut to toggle the dimming/color effect. Defaults to Ctrl+Alt+End.
  #! $format: hotkey
- EmergencyToggleHotkey: "ctrl+alt+122"
  $name: Fallback toggle shortcut
  $description: Secondary global shortcut to toggle the dimming/color effect. Defaults to Ctrl+Alt+F11.
  #! $format: hotkey
- PanelHotkey: "ctrl+alt+66"
  $name: Open/close panel shortcut
  $description: Global shortcut to open or close the control panel. Defaults to Ctrl+Alt+B.
  #! $format: hotkey
- DefaultTemperatureHotkey: "ctrl+alt+36"
  $name: Reset temperature shortcut
  $description: Global shortcut to reset color temperature to Default. Defaults to Ctrl+Alt+Home.
  #! $format: hotkey
- IconAnimation: matchAppear
  $name: Icon state transition
  $options:
    - matchAppear: Match and appear (smooth frame-by-frame morph)
    - crossFade: Cross-fade
    - pop: Pop and settle
    - none: Instant state change
- IconAnimationDurationMs: 220
  $name: Icon transition duration (ms)
  #! $min: 100
  #! $max: 600
  #! $format: slider
- IconColorMode: stateBased
  $name: Icon colors
  $options:
    - stateBased: Follow brightness/warmth state colors
    - custom: Use one custom color for both icons
- CustomIconColor: "#FFFFFF"
  $name: Custom icon color (hex)
  $description: Enter a color such as #FFFFFF. On Windhawk 1.7.3 this is a hex text field.
  #! $format: colorRgb
- SliderFillColor: "#37D890"
  $name: Slider fill color (hex)
  #! $format: colorRgb
- SliderTrackColor: "#39423F"
  $name: Slider track color (hex)
  #! $format: colorRgb
- BrightnessMinPercent: 5
  $name: Minimum brightness slider value (%)
  $description: Simulated brightness cannot go below 5% because the dimming overlay is capped at 95% black.
  #! $min: 5
  #! $max: 99
  #! $format: slider
- BrightnessMaxPercent: 100
  $name: Maximum brightness slider value (%)
  #! $min: 6
  #! $max: 100
  #! $format: slider
- WarmthMinKelvin: 4500
  $name: Minimum color-temperature range (K)
  #! $min: 2500
  #! $max: 8999
  #! $format: slider
- WarmthMaxKelvin: 6000
  $name: Maximum color-temperature range (K)
  #! $min: 2501
  #! $max: 10000
  #! $format: slider
- TransparentPanel: false
  $name: Transparent control panel
  $description: When Follow Translucent Windows background settings is OFF, makes the control panel background fully transparent. Leave OFF (default) to follow Windows Desktop Acrylic like the native Windows 11 volume slider.
- PanelShadow: true
  $name: Show control panel shadow
  $description: Draw a soft floating shadow around the panel. This can be enabled or disabled independently of Transparent control panel.
- PanelWidth: 280
  $name: Custom panel width (px)
  $description: Width of the floating control panel in pixels. Minimum 200, maximum 600.
  #! $min: 200
  #! $max: 600
  #! $format: slider
- PanelHeight: 70
  $name: Custom panel height (px)
  $description: Height of the floating control panel in pixels. Minimum 50, maximum 180.
  #! $min: 50
  #! $max: 180
  #! $format: slider
*/
// ==/WindhawkModSettings==

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windhawk_utils.h>

#include <commctrl.h>
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <wingdi.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <objbase.h>
#include <physicalmonitorenumerationapi.h>
#include <highlevelmonitorconfigurationapi.h>
#include <cwchar>

#ifndef WM_POINTERWHEEL
#define WM_POINTERWHEEL 0x024E
#endif

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

// Windhawk's loader requires the InternalWhModPtr data symbol and callback
// symbols to be visible in the compiled DLL. Explicit linker options in the
// metadata below ask the MinGW/LLD toolchain to export global symbols; the
// address reference in Wh_ModInit keeps the inline API pointer materialized.

namespace {

constexpr wchar_t kWindowClassName[] = L"WindhawkDimmerOverlayExclusions_3D872A1E";
constexpr wchar_t kPanelBackdropWindowClassName[] = L"WindhawkDimmerControlPanelBackdrop_3D872A1E";
constexpr wchar_t kPanelContentWindowClassName[] = L"WindhawkDimmerControlPanelContent_3D872A1E"; // crisp per-pixel control layer
constexpr int kDefaultPanelWidth = 280;
constexpr int kDefaultPanelHeight = 70;
// Extra transparent pixels around the logical panel let the software drop shadow
// extend beyond the control layout without painting any background fill.
constexpr int kPanelShadowPadding = 18;
constexpr int kPanelShadowBlurRadius = 14;
constexpr int kPanelSlideOffset = 10;
constexpr int kIconTileLeft = 10; // generous breathing room around the embedded icons
constexpr int kIconTileSize = 24;
// UI-thread-owned panel dimensions and surface state (synced in OverlayThreadProc
// and kPanelSettingsChangedMessage to avoid cross-thread races and ensure
// geometry/shadow diffs detect actual changes).
int g_panelWidth = kDefaultPanelWidth;
int g_panelHeight = kDefaultPanelHeight;
std::atomic<int> g_panelSurfacePadding{kPanelShadowPadding};
std::atomic<bool> g_panelBrightnessOnlyMode{false};
bool g_panelShadowEnabled = true;
bool g_panelFollowTranslucentWindows = true;
int PanelWidth() {
    return 208;
}
int PanelHeight() {
    return g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)
        ? 48
        : 84;
}
// Keep the two control rows proportional to the configured panel height.
// At the minimum 50 px height, their centers are 15 and 35 px, keeping the
// 24 px icons fully inside the panel instead of clipping beyond its border.
int BrightnessRowY() {
    return g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)
        ? PanelHeight() / 2
        : PanelHeight() * 3 / 10;
}
int TemperatureRowY() { return PanelHeight() * 7 / 10; }

constexpr UINT kPanelOutsideClickMessage = WM_APP + 0xD21;
constexpr UINT kPanelSettingsChangedMessage = WM_APP + 0xD23;
constexpr UINT kHotkeysChangedMessage = WM_APP + 0xD24;
constexpr UINT kTaskbarWheelMessage = WM_APP + 0xD25;
constexpr UINT_PTR kPanelAnimationTimerId = 0xD20;
constexpr UINT_PTR kIconAnimationTimerId = 0xD22;
constexpr UINT kPanelAnimationIntervalMs = 10;
constexpr UINT kPollIntervalMs = 125;
constexpr int kEmergencyHotkeyId = 0xD17;
constexpr int kBrighterHotkeyId = 0xD18;
constexpr int kDarkerHotkeyId = 0xD19;
constexpr int kToggleHotkeyId = 0xD1A;
constexpr int kPanelHotkeyId = 0xD1B;
constexpr int kDefaultTemperatureHotkeyId = 0xD1C;
constexpr int kDimStep = 5;
constexpr int kMaxExcludedApps = 128;

enum class PanelPositionMode { AboveTaskbar, OverTaskbar, BelowTaskbar, CenterScreen, CustomCoordinates };
enum class PanelAnimationMode { SpringGlide, DissolveRise, FadeRise, Slide, Fade, None };
enum class IconAnimationMode { MatchAppear, CrossFade, Pop, None };
enum class IconColorMode { StateBased, Custom };

struct HotkeySpec {
    UINT modifiers = 0;
    UINT virtualKey = 0;
};

struct Settings {
    bool enabled = true;
    bool dimTaskbar = false;
    bool taskbarScrollVolume = true;
    bool taskbarScrollDimming = true;
    int volumeScrollStep = 2;
    int dimAmount = 35;
    std::vector<std::wstring> excludedApps;
    PanelPositionMode panelPositionMode = PanelPositionMode::AboveTaskbar;
    bool rememberPanelPosition = true;
    bool panelRevealFromTaskbar = false;
    bool showPanelWithControlCenter = true;
    bool followTranslucentWindowsSettings = false;
    bool transparentPanel = false;
    bool panelShadow = true;
    int panelWidth = 280;
    int panelHeight = 70;
    int panelCustomX = 100;
    int panelCustomY = 100;
    PanelAnimationMode panelAnimation = PanelAnimationMode::DissolveRise;
    int panelAnimationDurationMs = 320;
    int panelAutoHideMs = 2500;
    IconAnimationMode iconAnimation = IconAnimationMode::MatchAppear;
    int iconAnimationDurationMs = 220;
    IconColorMode iconColorMode = IconColorMode::StateBased;
    COLORREF customIconColor = RGB(255, 255, 255);
    COLORREF sliderFillColor = RGB(55, 216, 144);
    COLORREF sliderTrackColor = RGB(57, 66, 63);
    int brightnessMinPercent = 5;
    int brightnessMaxPercent = 100;
    int warmthMinKelvin = 4500;
    int warmthMaxKelvin = 6000;
    HotkeySpec brighterHotkey{};
    HotkeySpec darkerHotkey{};
    HotkeySpec toggleEffectsHotkey{};
    HotkeySpec emergencyToggleHotkey{};
    HotkeySpec panelHotkey{};
    HotkeySpec defaultTemperatureHotkey{};
};

std::mutex g_settingsMutex;
Settings g_settings;
std::atomic<HWND> g_overlayWindow{nullptr};
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;
HANDLE g_instanceMutex = nullptr;
std::atomic<bool> g_manualEnabled{true};
std::atomic<bool> g_hardwareBrightnessMode{false};
std::atomic<bool> g_taskbarScrollVolume{true};
std::atomic<bool> g_taskbarScrollDimming{true};
std::atomic<int> g_volumeScrollStep{2};
int g_volumeWheelAccum = 0;
int g_dimWheelAccum = 0;
// Hotkeys adjust this runtime value without overwriting the persisted setting.
std::atomic<int> g_runtimeDimAmount{35};
std::atomic<int> g_configuredDimAmount{-1};
std::atomic<int> g_brightnessMinPercent{5};
std::atomic<int> g_brightnessMaxPercent{100};
std::atomic<int> g_warmthMinKelvin{4500};
std::atomic<int> g_warmthMaxKelvin{6000};
std::atomic<int> g_panelAnimationMode{static_cast<int>(PanelAnimationMode::SpringGlide)};
std::atomic<int> g_panelAnimationDurationMs{320};
std::atomic<int> g_panelAutoHideMs{2500};
std::atomic<int> g_iconAnimationMode{static_cast<int>(IconAnimationMode::MatchAppear)};
std::atomic<int> g_iconAnimationDurationMs{220};
std::atomic<bool> g_customIconColorEnabled{false};
std::atomic<COLORREF> g_customIconColor{RGB(255, 255, 255)};
std::atomic<COLORREF> g_sliderFillColor{RGB(55, 216, 144)};
std::atomic<COLORREF> g_sliderTrackColor{RGB(57, 66, 63)};
std::atomic<bool> g_hasSavedPanelPosition{false};
std::atomic<int> g_savedPanelX{0};
std::atomic<int> g_savedPanelY{0};
// 0 means Default/no tint; the selected range is an approximate software color tint.
std::atomic<int> g_runtimeTemperatureK{0};
std::atomic<int> g_lastNonDefaultTemperatureK{5000};
std::atomic<DWORD> g_overlayColor{RGB(0, 0, 0)};
std::atomic<HWND> g_panelWindow{nullptr}; // per-pixel layered control surface
HWND g_panelBackdropWindow = nullptr; // non-layered DWM/Translucent Windows material host
bool g_panelAcrylicAvailable = false;
ATOM g_panelBackdropClassAtom = 0;
bool g_panelBackdropFollowMode = true;
bool g_panelTransparentShadowMode = true;

// Translucent Windows owns the material whenever Follow is ON. Transparent
// panel mode is available only when Follow is OFF; shadow is independently optional.
Settings GetSettingsSnapshot();

bool ShouldUseTransparentShadowPanel(const Settings& settings) {
    return settings.transparentPanel && !settings.followTranslucentWindowsSettings;
}

int PanelSurfacePadding() {
    return g_panelSurfacePadding.load(std::memory_order_relaxed);
}

int PanelSurfaceWidth() {
    return PanelWidth() + PanelSurfacePadding() * 2;
}

int PanelSurfaceHeight() {
    return PanelHeight() + PanelSurfacePadding() * 2;
}

bool GetLogicalPanelRect(HWND hwnd, RECT* rect) {
    if (!hwnd || !rect || !GetWindowRect(hwnd, rect)) return false;
    const int pad = PanelSurfacePadding();
    rect->left += pad;
    rect->top += pad;
    rect->right -= pad;
    rect->bottom -= pad;
    return true;
}

void ApplyControlPanelWindowRegion(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    const int width = PanelSurfaceWidth();
    const int height = PanelSurfaceHeight();
    // In transparent-shadow mode, the window surface includes transparent padding
    // around the actual panel. A large rounded window region can clip the panel
    // controls themselves when the configured panel is short (for example 50 px),
    // because the padding-expanded corner radius consumes most of the surface.
    // Keep the full padded canvas available; per-pixel alpha already draws the
    // rounded shadow and leaves the outside transparent. Acrylic/glass mode keeps
    // its original rounded region.
    HRGN region = g_panelTransparentShadowMode
        ? CreateRectRgn(0, 0, width, height)
        : CreateRoundRectRgn(0, 0, width, height, 20, 20);
    if (region && !SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
        Wh_Log(L"Control layer SetWindowRgn failed: %lu", GetLastError());
    }
}

HHOOK g_panelMouseHook = nullptr;


bool g_draggingBrightness = false;
bool g_draggingTemperature = false;
bool g_draggingPanel = false;
POINT g_panelDragStartCursor{};
int g_panelDragStartX = 0;
int g_panelDragStartY = 0;
bool g_panelAnimating = false;
bool g_panelHiding = false;
bool g_panelRevealClipActive = false;
RECT g_panelTaskbarClipRect{};
int g_panelTargetX = 0;
int g_panelTargetY = 0;
int g_panelStartX = 0;
int g_panelStartY = 0;
int g_panelHiddenX = 0;
int g_panelHiddenY = 0;
bool g_controlCenterOpen = false;
bool g_panelControlCenterManaged = false; // Control Center owns lifetime; auto-hide is suspended.
bool g_panelSuppressedForControlCenter = false; // Manual shortcut override for the current Control Center session.
bool g_panelCloseWhenControlCenterCloses = false;
bool g_loggedBehindTaskbarFallback = false;
ULONGLONG g_panelAnimationStart = 0;
int g_panelAnimationAlpha = 255;
int g_panelAnimationStartAlpha = 255;
std::atomic<ULONGLONG> g_lastPanelInteraction{0};

// Sprite-icon state ranges: five silhouettes per row, one for each 20% segment.
// Transitions cross-fade and scale at the same anchor; the icon never translates.
int g_brightnessIconState = -1;
int g_previousBrightnessIconState = -1;
int g_brightnessIconColorState = -1;
int g_previousBrightnessIconColorState = -1;
int g_temperatureIconState = -1;
int g_previousTemperatureIconState = -1;
int g_temperatureIconColorState = -1;
int g_previousTemperatureIconColorState = -1;
int g_lastBrightnessPercentForAnim = -1;
int g_lastTemperaturePercentForAnim = -1;
int g_previousBrightnessPercentForAnim = -1;
int g_previousTemperaturePercentForAnim = -1;
double g_animDisplayBrightnessNorm = -1.0;
double g_animDisplayTempNorm = -1.0;
double g_springBrightnessVel = 0.0;
double g_springTempVel = 0.0;
ULONGLONG g_lastBrightnessAnimTick = 0;
ULONGLONG g_lastTemperatureAnimTick = 0;
ULONGLONG g_brightnessIconTransitionStart = 0;
ULONGLONG g_temperatureIconTransitionStart = 0;

struct HotkeyBinding {
    int id;
    PCWSTR settingName;
    PCWSTR description;
    bool repeat;
    HotkeySpec Settings::*settingMember;
    bool registered;
};

HotkeyBinding g_hotkeyBindings[] = {
    {kEmergencyHotkeyId, L"EmergencyToggleHotkey", L"fallback toggle", false, &Settings::emergencyToggleHotkey, false},
    {kBrighterHotkeyId, L"BrighterHotkey", L"brightness up", true, &Settings::brighterHotkey, false},
    {kDarkerHotkeyId, L"DarkerHotkey", L"brightness down", true, &Settings::darkerHotkey, false},
    {kToggleHotkeyId, L"ToggleEffectsHotkey", L"toggle display effects", false, &Settings::toggleEffectsHotkey, false},
    {kPanelHotkeyId, L"PanelHotkey", L"open/close panel", false, &Settings::panelHotkey, false},
    {kDefaultTemperatureHotkeyId, L"DefaultTemperatureHotkey", L"reset temperature", false, &Settings::defaultTemperatureHotkey, false},
};

std::wstring Trim(std::wstring value) {
    size_t first = 0;
    while (first < value.size() && iswspace(value[first])) {
        ++first;
    }

    size_t last = value.size();
    while (last > first && iswspace(value[last - 1])) {
        --last;
    }

    return value.substr(first, last - first);
}

std::wstring ExpandEnvironment(std::wstring value) {
    if (value.empty()) {
        return value;
    }

    DWORD needed = ExpandEnvironmentStringsW(value.c_str(), nullptr, 0);
    if (needed == 0 || needed > 32768) {
        return value;
    }

    std::vector<wchar_t> buffer(needed);
    DWORD written = ExpandEnvironmentStringsW(value.c_str(), buffer.data(), needed);
    if (written == 0 || written > needed) {
        return value;
    }

    return std::wstring(buffer.data());
}

std::wstring NormalizePath(std::wstring path) {
    path = Trim(std::move(path));
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') {
        path = path.substr(1, path.size() - 2);
    }
    path = Trim(std::move(path));
    if (path.empty()) {
        return path;
    }

    path = ExpandEnvironment(std::move(path));
    std::replace(path.begin(), path.end(), L'/', L'\\');

    DWORD needed = GetFullPathNameW(path.c_str(), 0, nullptr, nullptr);
    if (needed > 0 && needed < 32768) {
        std::vector<wchar_t> buffer(needed);
        DWORD written = GetFullPathNameW(path.c_str(), needed, buffer.data(), nullptr);
        if (written > 0 && written < needed) {
            path.assign(buffer.data(), written);
        }
    }

    std::replace(path.begin(), path.end(), L'/', L'\\');
    return path;
}

std::wstring ReadStringSetting(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = (raw && *raw) ? raw : (fallback ? fallback : L"");
    Wh_FreeStringSetting(raw);
    return value;
}

wchar_t LowerSettingChar(wchar_t c) {
    return static_cast<wchar_t>(towlower(c));
}

std::wstring LowerSetting(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(), LowerSettingChar);
    return value;
}

PanelPositionMode ParsePanelPositionMode(const std::wstring& value) {
    const std::wstring v = LowerSetting(value);
    if (v == L"overtaskbar") return PanelPositionMode::OverTaskbar;
    if (v == L"belowtaskbar") return PanelPositionMode::BelowTaskbar;
    if (v == L"centerscreen") return PanelPositionMode::CenterScreen;
    if (v == L"customcoordinates") return PanelPositionMode::CustomCoordinates;
    return PanelPositionMode::AboveTaskbar;
}

PanelAnimationMode ParsePanelAnimation(const std::wstring& value) {
    const std::wstring v = LowerSetting(value);
    if (v == L"dissolverise") return PanelAnimationMode::DissolveRise;
    if (v == L"faderise") return PanelAnimationMode::FadeRise;
    if (v == L"slide") return PanelAnimationMode::Slide;
    if (v == L"fade") return PanelAnimationMode::Fade;
    if (v == L"none") return PanelAnimationMode::None;
    return PanelAnimationMode::SpringGlide;
}

IconAnimationMode ParseIconAnimation(const std::wstring& value) {
    const std::wstring v = LowerSetting(value);
    if (v == L"crossfade") return IconAnimationMode::CrossFade;
    if (v == L"pop") return IconAnimationMode::Pop;
    if (v == L"none") return IconAnimationMode::None;
    return IconAnimationMode::MatchAppear;
}

IconColorMode ParseIconColorMode(const std::wstring& value) {
    return LowerSetting(value) == L"custom" ? IconColorMode::Custom : IconColorMode::StateBased;
}

int HexDigit(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    c = LowerSettingChar(c);
    if (c >= L'a' && c <= L'f') return 10 + c - L'a';
    return -1;
}

COLORREF ParseHexColor(std::wstring value, COLORREF fallback) {
    value = Trim(std::move(value));
    if (!value.empty() && value.front() == L'#') value.erase(value.begin());
    if (value.size() != 6) return fallback;
    int channels[3]{};
    for (int i = 0; i < 3; ++i) {
        const int hi = HexDigit(value[static_cast<size_t>(i) * 2]);
        const int lo = HexDigit(value[static_cast<size_t>(i) * 2 + 1]);
        if (hi < 0 || lo < 0) return fallback;
        channels[i] = hi * 16 + lo;
    }
    return RGB(channels[0], channels[1], channels[2]);
}

HotkeySpec ParseHotkeySpec(std::wstring value) {
    HotkeySpec result{};
    value = LowerSetting(Trim(std::move(value)));
    if (value.empty()) return result;

    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= value.size()) {
        const size_t plus = value.find(L'+', start);
        const size_t end = plus == std::wstring::npos ? value.size() : plus;
        std::wstring token = Trim(value.substr(start, end - start));
        if (!token.empty()) parts.push_back(std::move(token));
        if (plus == std::wstring::npos) break;
        start = plus + 1;
    }
    if (parts.empty()) return result;

    for (size_t i = 0; i + 1 < parts.size(); ++i) {
        const auto& token = parts[i];
        if (token == L"ctrl" || token == L"control") result.modifiers |= MOD_CONTROL;
        else if (token == L"alt") result.modifiers |= MOD_ALT;
        else if (token == L"shift") result.modifiers |= MOD_SHIFT;
        else if (token == L"win" || token == L"windows") result.modifiers |= MOD_WIN;
        else return HotkeySpec{};
    }

    const std::wstring& keyToken = parts.back();
    wchar_t* parseEnd = nullptr;
    unsigned long key = 0;
    if (keyToken.size() > 2 && keyToken[0] == L'0' && keyToken[1] == L'x') {
        key = std::wcstoul(keyToken.c_str() + 2, &parseEnd, 16);
        if (!parseEnd || *parseEnd != L'\0') return HotkeySpec{};
    } else {
        key = std::wcstoul(keyToken.c_str(), &parseEnd, 10);
        if (!parseEnd || parseEnd == keyToken.c_str() || *parseEnd != L'\0') {
            // Also accept a single letter for hand-edited settings; the Windhawk
            // hotkey picker normally stores a numeric virtual-key code.
            if (keyToken.size() == 1 && keyToken[0] >= L'a' && keyToken[0] <= L'z') {
                key = static_cast<unsigned long>(keyToken[0] - L'a' + L'A');
            } else {
                return HotkeySpec{};
            }
        }
    }
    if (key == 0 || key > 0xFF) return HotkeySpec{};
    result.virtualKey = static_cast<UINT>(key);
    return result;
}

HotkeySpec ReadHotkeySetting(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = raw ? raw : L"";
    Wh_FreeStringSetting(raw);
    value = Trim(std::move(value));
    if (value.empty()) value = fallback ? fallback : L"";
    HotkeySpec parsed = ParseHotkeySpec(std::move(value));
    if (parsed.virtualKey == 0) {
        Wh_Log(L"Hotkey setting %ls is empty or invalid; shortcut disabled", name);
    }
    return parsed;
}

void LoadSettings() {
    Settings updated;
    updated.enabled = Wh_GetIntSetting(L"Enabled") != 0;
    updated.dimTaskbar = Wh_GetIntSetting(L"DimTaskbar") != 0;
    g_hardwareBrightnessMode.store(
        LowerSetting(ReadStringSetting(L"BrightnessControlMode", L"overlay")) == L"hardware");
    updated.taskbarScrollVolume = Wh_GetIntSetting(L"TaskbarScrollVolume") != 0;
    updated.taskbarScrollDimming = Wh_GetIntSetting(L"TaskbarScrollDimming") != 0;
    int loadedVolStep = Wh_GetIntSetting(L"VolumeScrollStep");
    if (loadedVolStep <= 0) loadedVolStep = 2;
    updated.volumeScrollStep = std::max(1, std::min(10, loadedVolStep));
    g_taskbarScrollVolume.store(updated.taskbarScrollVolume);
    g_taskbarScrollDimming.store(updated.taskbarScrollDimming);
    g_volumeScrollStep.store(updated.volumeScrollStep);
    updated.dimAmount = std::max(0, std::min(95, Wh_GetIntSetting(L"DimAmount")));

    updated.panelPositionMode = ParsePanelPositionMode(
        ReadStringSetting(L"PanelPositionMode", L"aboveTaskbar"));
    updated.rememberPanelPosition = Wh_GetIntSetting(L"RememberPanelPosition") != 0;
    updated.panelRevealFromTaskbar = Wh_GetIntSetting(L"PanelRevealFromTaskbar") != 0;
    updated.showPanelWithControlCenter = Wh_GetIntSetting(L"ShowPanelWithControlCenter") != 0;
    updated.followTranslucentWindowsSettings = Wh_GetIntSetting(L"FollowTranslucentWindowsSettings") != 0;
    updated.transparentPanel = Wh_GetIntSetting(L"TransparentPanel") != 0;
    updated.panelShadow = Wh_GetIntSetting(L"PanelShadow") != 0;
    int loadedPanelWidth = Wh_GetIntSetting(L"PanelWidth");
    int loadedPanelHeight = Wh_GetIntSetting(L"PanelHeight");
    if (loadedPanelWidth <= 0) loadedPanelWidth = 280;
    if (loadedPanelHeight <= 0) loadedPanelHeight = 70;
    updated.panelWidth = std::max(200, std::min(600, loadedPanelWidth));
    updated.panelHeight = std::max(50, std::min(180, loadedPanelHeight));
    updated.panelCustomX = std::max(-32768, std::min(32768, Wh_GetIntSetting(L"PanelCustomX")));
    updated.panelCustomY = std::max(-32768, std::min(32768, Wh_GetIntSetting(L"PanelCustomY")));
    updated.panelAnimation = ParsePanelAnimation(
        ReadStringSetting(L"PanelAnimation", L"springGlide"));
    updated.panelAnimationDurationMs = Wh_GetIntSetting(L"PanelAnimationDurationMs");
    if (updated.panelAnimationDurationMs <= 0) updated.panelAnimationDurationMs = 320;
    updated.panelAnimationDurationMs = std::max(100, std::min(1000, updated.panelAnimationDurationMs));
    updated.panelAutoHideMs = Wh_GetIntSetting(L"PanelAutoHideMs");
    if (updated.panelAutoHideMs <= 0) updated.panelAutoHideMs = 2500;
    updated.panelAutoHideMs = std::max(500, std::min(15000, updated.panelAutoHideMs));
    updated.iconAnimation = ParseIconAnimation(
        ReadStringSetting(L"IconAnimation", L"matchAppear"));
    updated.iconAnimationDurationMs = Wh_GetIntSetting(L"IconAnimationDurationMs");
    if (updated.iconAnimationDurationMs <= 0) updated.iconAnimationDurationMs = 220;
    updated.iconAnimationDurationMs = std::max(100, std::min(600, updated.iconAnimationDurationMs));
    updated.iconColorMode = ParseIconColorMode(
        ReadStringSetting(L"IconColorMode", L"stateBased"));
    updated.customIconColor = ParseHexColor(
        ReadStringSetting(L"CustomIconColor", L"#FFFFFF"), RGB(255, 255, 255));
    updated.sliderFillColor = ParseHexColor(
        ReadStringSetting(L"SliderFillColor", L"#37D890"), RGB(55, 216, 144));
    updated.sliderTrackColor = ParseHexColor(
        ReadStringSetting(L"SliderTrackColor", L"#39423F"), RGB(57, 66, 63));

    int brightnessMin = Wh_GetIntSetting(L"BrightnessMinPercent");
    int brightnessMax = Wh_GetIntSetting(L"BrightnessMaxPercent");
    if (brightnessMin <= 0) brightnessMin = 5;
    if (brightnessMax <= 0) brightnessMax = 100;
    updated.brightnessMinPercent = std::max(5, std::min(99, brightnessMin));
    updated.brightnessMaxPercent = std::max(6, std::min(100, brightnessMax));
    if (updated.brightnessMaxPercent <= updated.brightnessMinPercent) {
        updated.brightnessMaxPercent = std::min(100, updated.brightnessMinPercent + 1);
        if (updated.brightnessMaxPercent <= updated.brightnessMinPercent) {
            updated.brightnessMinPercent = 99;
            updated.brightnessMaxPercent = 100;
        }
    }

    int warmthMin = Wh_GetIntSetting(L"WarmthMinKelvin");
    int warmthMax = Wh_GetIntSetting(L"WarmthMaxKelvin");
    if (warmthMin <= 0) warmthMin = 4500;
    if (warmthMax <= 0) warmthMax = 6000;
    updated.warmthMinKelvin = std::max(2500, std::min(8999, warmthMin));
    updated.warmthMaxKelvin = std::max(2501, std::min(10000, warmthMax));
    if (updated.warmthMaxKelvin <= updated.warmthMinKelvin) {
        updated.warmthMaxKelvin = std::min(10000, updated.warmthMinKelvin + 1);
        if (updated.warmthMaxKelvin <= updated.warmthMinKelvin) {
            updated.warmthMinKelvin = 9999;
            updated.warmthMaxKelvin = 10000;
        }
    }

    // These are Windhawk's native hotkey-setting strings (for example,
    // "ctrl+alt+38"). An empty value falls back to the documented default.
    updated.emergencyToggleHotkey = ReadHotkeySetting(L"EmergencyToggleHotkey", L"ctrl+alt+122");
    updated.brighterHotkey = ReadHotkeySetting(L"BrighterHotkey", L"ctrl+alt+38");
    updated.darkerHotkey = ReadHotkeySetting(L"DarkerHotkey", L"ctrl+alt+40");
    updated.toggleEffectsHotkey = ReadHotkeySetting(L"ToggleEffectsHotkey", L"ctrl+alt+35");
    updated.panelHotkey = ReadHotkeySetting(L"PanelHotkey", L"ctrl+alt+66");
    updated.defaultTemperatureHotkey = ReadHotkeySetting(L"DefaultTemperatureHotkey", L"ctrl+alt+36");

    for (int index = 0; index < kMaxExcludedApps; ++index) {
        PCWSTR rawPath = Wh_GetStringSetting(L"ExcludedApps[%d]", index);
        std::wstring path = rawPath ? rawPath : L"";
        Wh_FreeStringSetting(rawPath);
        path = NormalizePath(std::move(path));
        if (path.empty()) break;

        bool duplicate = false;
        for (const auto& existing : updated.excludedApps) {
            if (CompareStringOrdinal(existing.c_str(), -1, path.c_str(), -1, TRUE) == CSTR_EQUAL) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) updated.excludedApps.push_back(std::move(path));
    }

    // A saved drag position remains active until the user changes Panel position.
    // This keeps the coordinates persistent without writing to Windhawk's settings.
    const int configuredPositionMode = static_cast<int>(updated.panelPositionMode);
    const int previouslyConfiguredMode = Wh_GetIntValue(L"PanelStoredPositionMode", -1);
    const int previouslyCustomX = Wh_GetIntValue(L"PanelStoredCustomX", 100);
    const int previouslyCustomY = Wh_GetIntValue(L"PanelStoredCustomY", 100);
    if (previouslyConfiguredMode != -1 &&
        (previouslyConfiguredMode != configuredPositionMode ||
         (updated.panelPositionMode == PanelPositionMode::CustomCoordinates &&
          (previouslyCustomX != updated.panelCustomX || previouslyCustomY != updated.panelCustomY)))) {
        Wh_SetIntValue(L"PanelHasSavedPosition", 0);
    }
    Wh_SetIntValue(L"PanelStoredPositionMode", configuredPositionMode);
    Wh_SetIntValue(L"PanelStoredCustomX", updated.panelCustomX);
    Wh_SetIntValue(L"PanelStoredCustomY", updated.panelCustomY);
    if (!updated.rememberPanelPosition) {
        Wh_SetIntValue(L"PanelHasSavedPosition", 0);
    }
    g_hasSavedPanelPosition.store(updated.rememberPanelPosition &&
        Wh_GetIntValue(L"PanelHasSavedPosition", 0) != 0);
    g_savedPanelX.store(Wh_GetIntValue(L"PanelSavedX", 0));
    g_savedPanelY.store(Wh_GetIntValue(L"PanelSavedY", 0));

    const int loadedEnabled = updated.enabled ? 1 : 0;
    const int loadedDimAmount = updated.dimAmount;
    const int loadedExclusionCount = static_cast<int>(updated.excludedApps.size());

    const int previousConfiguredAmount = g_configuredDimAmount.exchange(loadedDimAmount);
    if (previousConfiguredAmount < 0 || previousConfiguredAmount != loadedDimAmount) {
        g_runtimeDimAmount.store(loadedDimAmount);
    }

    g_brightnessMinPercent.store(updated.brightnessMinPercent);
    g_brightnessMaxPercent.store(updated.brightnessMaxPercent);
    g_warmthMinKelvin.store(updated.warmthMinKelvin);
    g_warmthMaxKelvin.store(updated.warmthMaxKelvin);
    g_panelAnimationMode.store(static_cast<int>(updated.panelAnimation));
    g_panelAnimationDurationMs.store(updated.panelAnimationDurationMs);
    g_panelAutoHideMs.store(updated.panelAutoHideMs);
    g_iconAnimationMode.store(static_cast<int>(updated.iconAnimation));
    g_iconAnimationDurationMs.store(updated.iconAnimationDurationMs);
    g_customIconColorEnabled.store(updated.iconColorMode == IconColorMode::Custom);
    g_customIconColor.store(updated.customIconColor);
    g_sliderFillColor.store(updated.sliderFillColor);
    g_sliderTrackColor.store(updated.sliderTrackColor);

    // Clamp current runtime values into the newly configured ranges.
    int brightness = 100 - g_runtimeDimAmount.load();
    brightness = std::max(updated.brightnessMinPercent,
                          std::min(updated.brightnessMaxPercent, brightness));
    g_runtimeDimAmount.store(100 - brightness);
    const int minKelvin = updated.warmthMinKelvin;
    const int maxKelvin = updated.warmthMaxKelvin;
    g_lastNonDefaultTemperatureK.store(std::max(minKelvin,
        std::min(maxKelvin, g_lastNonDefaultTemperatureK.load())));
    int runtimeKelvin = g_runtimeTemperatureK.load();
    if (runtimeKelvin > 0) {
        runtimeKelvin = std::max(minKelvin, std::min(maxKelvin, runtimeKelvin));
        g_runtimeTemperatureK.store(runtimeKelvin);
        g_lastNonDefaultTemperatureK.store(runtimeKelvin);
    }

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(updated);
    }

    HWND panelWindow = g_panelWindow.load();
    if (panelWindow && IsWindow(panelWindow)) {
        PostMessageW(panelWindow, kPanelSettingsChangedMessage, 0, 0);
    }
    HWND overlayWindow = g_overlayWindow.load();
    if (overlayWindow && IsWindow(overlayWindow)) {
        PostMessageW(overlayWindow, kHotkeysChangedMessage, 0, 0);
    }
    OutputDebugStringW(L"[DimmerWH] Settings loaded\r\n");
    Wh_Log(L"Settings loaded: enabled=%d, dimAmount=%d, exclusions=%d; pid=%lu",
           loadedEnabled, loadedDimAmount, loadedExclusionCount, GetCurrentProcessId());
}

Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

struct TintStop {
    int temperature;
    COLORREF color;
    int alpha;
};

void GetTemperatureTint(int temperature, COLORREF* tintColor, BYTE* tintAlpha) {
    if (!tintColor || !tintAlpha || temperature <= 0) {
        if (tintColor) *tintColor = RGB(0, 0, 0);
        if (tintAlpha) *tintAlpha = 0;
        return;
    }

    // The configured Kelvin range maps across the warm-neutral-cool tint palette.
    constexpr TintStop stops[] = {
        {4500, RGB(255, 170, 82), 34},
        {5000, RGB(255, 210, 158), 24},
        {5500, RGB(255, 239, 226), 11},
        {6000, RGB(218, 235, 255), 15},
    };
    const int rangeMin = g_warmthMinKelvin.load();
    const int rangeMax = std::max(rangeMin + 1, g_warmthMaxKelvin.load());
    temperature = std::max(rangeMin, std::min(rangeMax, temperature));
    const double rangeFraction = static_cast<double>(temperature - rangeMin) /
                                 static_cast<double>(rangeMax - rangeMin);
    temperature = 4500 + static_cast<int>(rangeFraction * 1500.0 + 0.5);
    const TintStop* lower = &stops[0];
    const TintStop* upper = &stops[3];
    for (size_t i = 0; i < 3; ++i) {
        if (temperature >= stops[i].temperature && temperature <= stops[i + 1].temperature) {
            lower = &stops[i];
            upper = &stops[i + 1];
            break;
        }
    }

    const double fraction = upper->temperature == lower->temperature ? 0.0 :
        static_cast<double>(temperature - lower->temperature) /
        static_cast<double>(upper->temperature - lower->temperature);
    const auto lerp = [fraction](int a, int b) {
        return static_cast<int>(a + (b - a) * fraction + 0.5);
    };
    *tintColor = RGB(lerp(GetRValue(lower->color), GetRValue(upper->color)),
                     lerp(GetGValue(lower->color), GetGValue(upper->color)),
                     lerp(GetBValue(lower->color), GetBValue(upper->color)));
    *tintAlpha = static_cast<BYTE>(std::max(0, std::min(255,
        lerp(lower->alpha, upper->alpha))));
}

void GetCompositeOverlay(int dimAmount, int temperature, BYTE* outAlpha, COLORREF* outColor) {
    if (!outAlpha || !outColor) return;
    const double dimAlpha = static_cast<double>(std::max(0, std::min(95, dimAmount))) / 100.0;
    COLORREF tintColor = RGB(0, 0, 0);
    BYTE tintAlphaByte = 0;
    GetTemperatureTint(temperature, &tintColor, &tintAlphaByte);
    const double tintAlpha = static_cast<double>(tintAlphaByte) / 255.0;
    const double combinedAlpha = 1.0 - (1.0 - dimAlpha) * (1.0 - tintAlpha);
    *outAlpha = static_cast<BYTE>(std::max(0, std::min(255,
        static_cast<int>(combinedAlpha * 255.0 + 0.5))));
    if (combinedAlpha <= 0.00001) {
        *outColor = RGB(0, 0, 0);
        return;
    }
    const auto channel = [tintAlpha, combinedAlpha](int value) {
        return std::max(0, std::min(255,
            static_cast<int>(value * tintAlpha / combinedAlpha + 0.5)));
    };
    *outColor = RGB(channel(GetRValue(tintColor)), channel(GetGValue(tintColor)),
                    channel(GetBValue(tintColor)));
}

int CurrentBrightnessPercent() {
    const int minValue = g_brightnessMinPercent.load();
    const int maxValue = g_brightnessMaxPercent.load();
    return std::max(minValue, std::min(maxValue, 100 - g_runtimeDimAmount.load()));
}

int BrightnessRangePercent() {
    const int minValue = g_brightnessMinPercent.load();
    const int maxValue = std::max(minValue + 1, g_brightnessMaxPercent.load());
    return std::max(0, std::min(100,
        ((CurrentBrightnessPercent() - minValue) * 100 + (maxValue - minValue) / 2) /
        (maxValue - minValue)));
}

int CurrentTemperatureSliderValue() {
    const int minValue = g_warmthMinKelvin.load();
    const int maxValue = std::max(minValue + 1, g_warmthMaxKelvin.load());
    const int temperature = g_runtimeTemperatureK.load();
    if (temperature > 0) return std::max(minValue, std::min(maxValue, temperature));
    return std::max(minValue, std::min(maxValue, g_lastNonDefaultTemperatureK.load()));
}

int CurrentTemperaturePercent() {
    // Linear mapping across the configurable range. The default 4500-6000K range
    // yields 0% at 4500K and 100% at 6000K.
    const int minValue = g_warmthMinKelvin.load();
    const int maxValue = std::max(minValue + 1, g_warmthMaxKelvin.load());
    const int temperature = CurrentTemperatureSliderValue();
    return std::max(0, std::min(100,
        ((temperature - minValue) * 100 + (maxValue - minValue) / 2) /
        (maxValue - minValue)));
}

int SliderLeft() {
    return 46;
}

int SliderRight() {
    return PanelWidth() - 50;
}

int SliderXToValue(int x, int minValue, int maxValue) {
    const int left = SliderLeft();
    const int right = SliderRight();
    if (right <= left) return minValue;
    x = std::max(left, std::min(right, x));
    const double fraction = static_cast<double>(x - left) / (right - left);
    return std::max(minValue, std::min(maxValue,
        static_cast<int>(minValue + fraction * (maxValue - minValue) + 0.5)));
}

// Sprite masks extracted and cleaned from the icon sheet supplied by the user.

// Each state is embedded as a 24x24 alpha mask; no runtime image file is needed.

int BrightnessStateForCurrentValue() {
    const int value = BrightnessRangePercent();
    if (value <= 20) return 0;
    if (value <= 40) return 1;
    if (value <= 60) return 2;
    if (value <= 80) return 3;
    return 4;
}

int BrightnessColorStateForCurrentValue() {
    const int value = BrightnessRangePercent();
    if (value <= 20) return 0; // subdued slate-green
    if (value <= 70) return 1; // green
    return 2;                  // soft orange
}

int TemperatureStateForCurrentValue() {
    // Flame silhouettes run in reverse: low range = large flame, high range = small flame.
    const int percent = CurrentTemperaturePercent();
    if (percent <= 20) return 4;
    if (percent <= 40) return 3;
    if (percent <= 60) return 2;
    if (percent <= 80) return 1;
    return 0;
}

int TemperatureColorStateForCurrentValue() {
    if (g_runtimeTemperatureK.load() == 0) return 2; // Default is pale neutral yellow.
    const int percent = CurrentTemperaturePercent();
    if (percent <= 20) return 0; // warm amber
    if (percent <= 40) return 1; // golden amber
    if (percent <= 60) return 2; // pale yellow
    if (percent <= 80) return 3; // neutral ivory
    return 4;                   // cool blue
}

void StartIconTransitionIfVisible(ULONGLONG /*now*/) {
    HWND panelWindow = g_panelWindow.load();
    if (g_iconAnimationMode.load() == static_cast<int>(IconAnimationMode::None)) {
        g_previousBrightnessIconState = g_brightnessIconState;
        g_previousBrightnessIconColorState = g_brightnessIconColorState;
        g_previousTemperatureIconState = g_temperatureIconState;
        g_previousTemperatureIconColorState = g_temperatureIconColorState;
        g_brightnessIconTransitionStart = 0;
        g_temperatureIconTransitionStart = 0;
        if (panelWindow && IsWindow(panelWindow)) InvalidateRect(panelWindow, nullptr, FALSE);
        return;
    }
    if (panelWindow && IsWindow(panelWindow) && IsWindowVisible(panelWindow) &&
        !g_panelHiding) {
        SetTimer(panelWindow, kIconAnimationTimerId, kPanelAnimationIntervalMs, nullptr);
    } else {
        // Collapse transitions that occur while hidden, so reopening never animates
        // an outdated icon state.
        g_previousBrightnessIconState = g_brightnessIconState;
        g_previousBrightnessIconColorState = g_brightnessIconColorState;
        g_previousTemperatureIconState = g_temperatureIconState;
        g_previousTemperatureIconColorState = g_temperatureIconColorState;
        g_brightnessIconTransitionStart = 0;
        g_temperatureIconTransitionStart = 0;
    }
}

void UpdateIconTransitionStates() {
    const ULONGLONG now = GetTickCount64();
    const int brightnessPct = BrightnessRangePercent();
    const int tempPct = CurrentTemperaturePercent();
    const int brightnessState = BrightnessStateForCurrentValue();
    const int brightnessColor = BrightnessColorStateForCurrentValue();
    const int temperatureState = TemperatureStateForCurrentValue();
    const int temperatureColor = TemperatureColorStateForCurrentValue();
    bool anyChanged = false;

    if (g_brightnessIconState < 0 || g_lastBrightnessPercentForAnim < 0) {
        g_brightnessIconState = g_previousBrightnessIconState = brightnessState;
        g_brightnessIconColorState = g_previousBrightnessIconColorState = brightnessColor;
        g_lastBrightnessPercentForAnim = g_previousBrightnessPercentForAnim = brightnessPct;
        g_animDisplayBrightnessNorm = std::max(0.0, std::min(1.0, brightnessPct / 100.0));
        g_lastBrightnessAnimTick = now;
    } else if (brightnessPct != g_lastBrightnessPercentForAnim ||
               brightnessState != g_brightnessIconState ||
               brightnessColor != g_brightnessIconColorState) {
        g_previousBrightnessIconState = g_brightnessIconState;
        g_previousBrightnessIconColorState = g_brightnessIconColorState;
        // Capture the live displayed position rather than the previous target so
        // rapid repeated key taps glide smoothly without snapping or stuttering.
        if (g_animDisplayBrightnessNorm >= 0.0) {
            g_previousBrightnessPercentForAnim = static_cast<int>(g_animDisplayBrightnessNorm * 100.0 + 0.5);
        } else {
            g_previousBrightnessPercentForAnim = g_lastBrightnessPercentForAnim;
        }
        g_brightnessIconState = brightnessState;
        g_brightnessIconColorState = brightnessColor;
        g_lastBrightnessPercentForAnim = brightnessPct;
        g_brightnessIconTransitionStart = now;
        anyChanged = true;
    }

    if (g_temperatureIconState < 0 || g_lastTemperaturePercentForAnim < 0) {
        g_temperatureIconState = g_previousTemperatureIconState = temperatureState;
        g_temperatureIconColorState = g_previousTemperatureIconColorState = temperatureColor;
        g_lastTemperaturePercentForAnim = g_previousTemperaturePercentForAnim = tempPct;
        g_animDisplayTempNorm = std::max(0.0, std::min(1.0, tempPct / 100.0));
        g_lastTemperatureAnimTick = now;
    } else if (tempPct != g_lastTemperaturePercentForAnim ||
               temperatureState != g_temperatureIconState ||
               temperatureColor != g_temperatureIconColorState) {
        g_previousTemperatureIconState = g_temperatureIconState;
        g_previousTemperatureIconColorState = g_temperatureIconColorState;
        if (g_animDisplayTempNorm >= 0.0) {
            g_previousTemperaturePercentForAnim = static_cast<int>(g_animDisplayTempNorm * 100.0 + 0.5);
        } else {
            g_previousTemperaturePercentForAnim = g_lastTemperaturePercentForAnim;
        }
        g_temperatureIconState = temperatureState;
        g_temperatureIconColorState = temperatureColor;
        g_lastTemperaturePercentForAnim = tempPct;
        g_temperatureIconTransitionStart = now;
        anyChanged = true;
    }

    if (anyChanged) StartIconTransitionIfVisible(now);
}

COLORREF BrightnessIconColor(int colorState) {
    if (g_customIconColorEnabled.load()) return g_customIconColor.load();
    switch (colorState) {
        case 0: return RGB(142, 159, 151); // subdued for very dim
        case 1: return RGB(53, 216, 144);  // green normal state
        default: return RGB(255, 174, 101); // orange bright state
    }
}

COLORREF TemperatureIconColor(int colorState) {
    if (g_customIconColorEnabled.load()) return g_customIconColor.load();
    switch (colorState) {
        case 0: return RGB(255, 147, 64);   // warm amber
        case 1: return RGB(255, 183, 92);   // golden amber
        case 2: return RGB(250, 226, 142);  // pale yellow / Default
        case 3: return RGB(234, 238, 231);  // neutral ivory
        default: return RGB(104, 178, 255); // cool blue
    }
}

COLORREF LerpColor(COLORREF a, COLORREF b, double t) {
    t = std::max(0.0, std::min(1.0, t));
    const int r = static_cast<int>(GetRValue(a) + (static_cast<int>(GetRValue(b)) - GetRValue(a)) * t + 0.5);
    const int g = static_cast<int>(GetGValue(a) + (static_cast<int>(GetGValue(b)) - GetGValue(a)) * t + 0.5);
    const int bl = static_cast<int>(GetBValue(a) + (static_cast<int>(GetBValue(b)) - GetBValue(a)) * t + 0.5);
    return RGB(std::max(0, std::min(255, r)),
               std::max(0, std::min(255, g)),
               std::max(0, std::min(255, bl)));
}

void BlendPremulPixel(DWORD* pixels, int surfaceWidth, int surfaceHeight,
                      int x, int y, COLORREF color, double srcAlpha) {
    if (!pixels || x < 0 || y < 0 || x >= surfaceWidth || y >= surfaceHeight) return;
    srcAlpha = std::max(0.0, std::min(1.0, srcAlpha));
    if (srcAlpha <= 0.002) return;
    const size_t idx = static_cast<size_t>(y) * surfaceWidth + x;
    const DWORD dst = pixels[idx];
    const double da = ((dst >> 24) & 0xFF) / 255.0;
    const double dr = ((dst >> 16) & 0xFF) / 255.0;
    const double dg = ((dst >> 8) & 0xFF) / 255.0;
    const double db = (dst & 0xFF) / 255.0;
    const double sr = GetRValue(color) / 255.0 * srcAlpha;
    const double sg = GetGValue(color) / 255.0 * srcAlpha;
    const double sb = GetBValue(color) / 255.0 * srcAlpha;
    const double inv = 1.0 - srcAlpha;
    const double oa = srcAlpha + da * inv;
    const double or_ = sr + dr * inv;
    const double og = sg + dg * inv;
    const double ob = sb + db * inv;
    const DWORD outA = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(oa * 255.0 + 0.5))));
    const DWORD outR = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(or_ * 255.0 + 0.5))));
    const DWORD outG = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(og * 255.0 + 0.5))));
    const DWORD outB = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(ob * 255.0 + 0.5))));
    pixels[idx] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
}

double SdfCapsule(double px, double py, double ax, double ay, double bx, double by, double radius) {
    const double pax = px - ax;
    const double pay = py - ay;
    const double bax = bx - ax;
    const double bay = by - ay;
    const double denom = bax * bax + bay * bay;
    const double h = denom <= 0.00001 ? 0.0 : std::max(0.0, std::min(1.0, (pax * bax + pay * bay) / denom));
    const double dx = pax - bax * h;
    const double dy = pay - bay * h;
    return std::sqrt(dx * dx + dy * dy) - radius;
}

COLORREF GetWindowsAccentColor() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"SOFTWARE\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD,
                     nullptr, &value, &size) == ERROR_SUCCESS) {
        // AccentColor is stored as ABGR (0xAABBGGRR).
        return RGB(value & 0xFFu, (value >> 8) & 0xFFu, (value >> 16) & 0xFFu);
    }
    DWORD argb = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
        return RGB((argb >> 16) & 0xFFu, (argb >> 8) & 0xFFu, argb & 0xFFu);
    }
    return RGB(55, 216, 144);
}

bool IsSystemLightTheme();

COLORREF ContinuousBrightnessIconColor(double /*norm*/) {
    // Keep the icon crisp white (dark on Light theme), matching the native Win11 flyout.
    return IsSystemLightTheme() ? RGB(26, 26, 26) : RGB(255, 255, 255);
}

COLORREF ContinuousTemperatureIconColor(double /*norm*/) {
    return IsSystemLightTheme() ? RGB(26, 26, 26) : RGB(255, 255, 255);
}

double SdfFlame(double fx, double fy, double halfWidth, double bottomY, double topY, double sway) {
    // Smooth parametric teardrop flame: rounded bulb at the bottom tapering to a
    // gently curved tip at the top. Coordinates: +fy is downward.
    const double height = std::max(0.5, bottomY - topY);
    const double v = std::max(0.0, std::min(1.0, (bottomY - fy) / height)); // 0=base, 1=tip
    // S-curve horizontal centerline flick for an organic flame silhouette
    const double centerShift = sway * v * v * (1.2 - 0.35 * v);
    const double localX = fx - centerShift;
    // Bulge smoothly near v=0.28 and taper cleanly to a point at v=1.0
    const double widthProfile = std::sin(3.141592653589793 * std::pow(v, 0.72));
    const double targetHalfW = halfWidth * widthProfile * (1.0 - 0.15 * v);
    const double radial = std::fabs(localX) - targetHalfW;
    // Smooth vertical cap distances so the base is rounded and the tip is crisp
    const double capBelow = fy - bottomY;
    const double capAbove = topY - fy;
    const double vert = std::max(capBelow, capAbove);
    if (radial > 0.0 && vert > 0.0) {
        return std::sqrt(radial * radial + vert * vert);
    }
    return std::max(radial, vert);
}

void StepDampedSpring(double* pos, double* vel, double target, double dt,
                      double omega, double zeta) {
    // Sub-stepped damped harmonic oscillator: stable at any frame delta,
    // preserves momentum across rapid key taps for fluid, natural motion.
    dt = std::max(0.001, std::min(0.05, dt));
    const int steps = std::max(1, static_cast<int>(std::ceil(dt / 0.008)));
    const double subDt = dt / static_cast<double>(steps);
    const double stiffness = omega * omega;
    const double damping = 2.0 * zeta * omega;
    for (int i = 0; i < steps; ++i) {
        const double accel = stiffness * (target - *pos) - damping * (*vel);
        *vel += accel * subDt;
        *pos += *vel * subDt;
    }
    if (std::fabs(target - *pos) < 0.0008 && std::fabs(*vel) < 0.004) {
        *pos = target;
        *vel = 0.0;
    }
}

void DrawBrightnessSprite(DWORD* pixels, int cx, int cy) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const ULONGLONG now = GetTickCount64();
    const IconAnimationMode mode = static_cast<IconAnimationMode>(g_iconAnimationMode.load());
    const double currentNorm = std::max(0.0, std::min(1.0, BrightnessRangePercent() / 100.0));
    const int duration = std::max(100, g_iconAnimationDurationMs.load());

    if (mode == IconAnimationMode::None || g_animDisplayBrightnessNorm < 0.0) {
        g_animDisplayBrightnessNorm = currentNorm;
        g_springBrightnessVel = 0.0;
        g_lastBrightnessAnimTick = now;
    } else {
        const double dt = g_lastBrightnessAnimTick
            ? std::max(0.001, std::min(0.05, static_cast<double>(now - g_lastBrightnessAnimTick) / 1000.0))
            : 0.012;
        g_lastBrightnessAnimTick = now;
        const double baseOmega = 4.2 / (static_cast<double>(duration) / 1000.0);
        const double omega = g_draggingBrightness ? (baseOmega * 1.9) : baseOmega;
        const double zeta = g_draggingBrightness ? 0.96 : 0.78;
        StepDampedSpring(&g_animDisplayBrightnessNorm, &g_springBrightnessVel,
                         currentNorm, dt, omega, zeta);
    }

    const double animNorm = std::max(0.0, std::min(1.0, g_animDisplayBrightnessNorm));
    const double velMag = std::min(1.0, std::fabs(g_springBrightnessVel) * 0.55);
    const double pulse = (mode == IconAnimationMode::Pop ? 0.16 : 0.08) * velMag;

    // Redesigned modern solid-core starburst sun:
    // - Crisp filled core disc (slightly larger at higher brightness)
    // - 8 rounded capsule rays that bloom outward (alternating long/short at high brightness)
    // - Velocity-driven rotation & breathing pulse proportional to live spring speed
    // - Soft luminous ambient halo that warms as brightness rises
    const double scale = 1.0 + pulse;
    const double coreRadius = (3.15 + 1.05 * animNorm) * scale;
    const double rayInner = coreRadius + 1.85;
    const double rayHalfWidth = 0.72;
    const double velSpin = std::max(-0.35, std::min(0.35, -g_springBrightnessVel * 0.14));
    const double baseAngle = animNorm * (3.141592653589793 / 3.0) + velSpin;
    const COLORREF color = ContinuousBrightnessIconColor(animNorm);
    const COLORREF highlight = LerpColor(color, RGB(255, 255, 255), 0.32);
    const int radiusPx = 12;

    for (int dy = -radiusPx; dy <= radiusPx; ++dy) {
        const int py = cy + dy;
        if (py < 0 || py >= surfaceHeight) continue;
        for (int dx = -radiusPx; dx <= radiusPx; ++dx) {
            const int px = cx + dx;
            if (px < 0 || px >= surfaceWidth) continue;
            const double fx = static_cast<double>(dx);
            const double fy = static_cast<double>(dy);
            const double rad = std::sqrt(fx * fx + fy * fy);

            // Soft ambient halo glow proportional to brightness
            if (animNorm > 0.25) {
                const double glowRange = 8.5 + 3.0 * animNorm;
                if (rad < glowRange) {
                    const double gt = 1.0 - rad / glowRange;
                    const double glowAlpha = gt * gt * (0.10 + 0.16 * animNorm);
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, color, glowAlpha);
                }
            }

            // Solid core disc SDF
            const double coreDist = rad - coreRadius;
            double bestDist = coreDist;

            // 8 alternating-length rounded rays blooming smoothly outward
            const double rayGrow = std::max(0.0, (animNorm - 0.04) / 0.96);
            for (int r = 0; r < 8; ++r) {
                const bool cardinal = (r % 2 == 0);
                const double lenFactor = cardinal ? 1.0 : (0.68 + 0.22 * rayGrow);
                const double rayLength = (0.35 + 3.85 * rayGrow) * lenFactor * scale;
                const double angle = baseAngle + r * (3.141592653589793 / 4.0);
                const double ca = std::cos(angle);
                const double sa = std::sin(angle);
                const double ax = ca * rayInner;
                const double ay = sa * rayInner;
                const double bx = ca * (rayInner + rayLength);
                const double by = sa * (rayInner + rayLength);
                const double d = SdfCapsule(fx, fy, ax, ay, bx, by, rayHalfWidth);
                if (d < bestDist) bestDist = d;
            }

            const double coverage = std::max(0.0, std::min(1.0, 0.5 - bestDist));
            if (coverage > 0.002) {
                // Subtle top-left specular warmth on the solid core for depth
                COLORREF c = color;
                if (coreDist < 0.6) {
                    const double spec = std::max(0.0, std::min(1.0, (-fx * 0.45 - fy * 0.55) / std::max(1.0, coreRadius) + 0.35));
                    c = LerpColor(color, highlight, spec * 0.55);
                }
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, c, coverage);
            }
        }
    }
}

void DrawTemperatureSprite(DWORD* pixels, int cx, int cy) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const ULONGLONG now = GetTickCount64();
    const IconAnimationMode mode = static_cast<IconAnimationMode>(g_iconAnimationMode.load());
    const double currentNorm = std::max(0.0, std::min(1.0, CurrentTemperaturePercent() / 100.0));
    const int duration = std::max(100, g_iconAnimationDurationMs.load());

    if (mode == IconAnimationMode::None || g_animDisplayTempNorm < 0.0) {
        g_animDisplayTempNorm = currentNorm;
        g_springTempVel = 0.0;
        g_lastTemperatureAnimTick = now;
    } else {
        const double dt = g_lastTemperatureAnimTick
            ? std::max(0.001, std::min(0.05, static_cast<double>(now - g_lastTemperatureAnimTick) / 1000.0))
            : 0.012;
        g_lastTemperatureAnimTick = now;
        const double baseOmega = 4.2 / (static_cast<double>(duration) / 1000.0);
        const double omega = g_draggingTemperature ? (baseOmega * 1.9) : baseOmega;
        const double zeta = g_draggingTemperature ? 0.96 : 0.78;
        StepDampedSpring(&g_animDisplayTempNorm, &g_springTempVel,
                         currentNorm, dt, omega, zeta);
    }

    const double animNorm = std::max(0.0, std::min(1.0, g_animDisplayTempNorm));
    const double warmth = 1.0 - animNorm; // 1.0 = warmest, 0.0 = coolest

    // Redesigned dual-layer organic SDF flame:
    // - Smooth outer teardrop flame that grows fuller/taller at warmer temperatures
    // - Bright glowing inner core flame nested inside for depth and life
    // - Velocity-driven tip sway & gentle height pulse proportional to live spring speed
    const double velMag = std::min(1.0, std::fabs(g_springTempVel) * 0.55);
    const double transWave = (mode != IconAnimationMode::None) ? velMag : 0.0;
    const double pulse = (mode == IconAnimationMode::Pop ? 0.16 : 0.08) * transWave;
    const double sway = 1.35 + std::max(-1.8, std::min(1.8, g_springTempVel * 0.65));

    const double baseWidth = (4.85 + 1.85 * warmth) * (1.0 + pulse * 0.65);
    const double bottomY = 7.4;
    const double topY = bottomY - (12.2 + 3.4 * warmth) * (1.0 + pulse);

    const COLORREF outerColor = ContinuousTemperatureIconColor(animNorm);
    const COLORREF innerColor = g_customIconColorEnabled.load()
        ? LerpColor(outerColor, RGB(255, 255, 255), 0.52)
        : LerpColor(outerColor, RGB(255, 248, 214), 0.62);

    const int radiusPx = 12;
    for (int dy = -radiusPx; dy <= radiusPx; ++dy) {
        const int py = cy + dy;
        if (py < 0 || py >= surfaceHeight) continue;
        for (int dx = -radiusPx; dx <= radiusPx; ++dx) {
            const int px = cx + dx;
            if (px < 0 || px >= surfaceWidth) continue;
            const double fx = static_cast<double>(dx);
            const double fy = static_cast<double>(dy);

            // Soft warm/cool ambient aura behind the flame
            if (g_runtimeTemperatureK.load() != 0) {
                const double dist = std::sqrt(fx * fx + (fy - 1.5) * (fy - 1.5)) / 10.5;
                if (dist < 1.0) {
                    const double aura = (1.0 - dist) * (1.0 - dist) * (0.08 + 0.16 * warmth + 0.08 * transWave);
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, outerColor, aura);
                }
            }

            // Outer flame silhouette
            const double outerDist = SdfFlame(fx, fy, baseWidth, bottomY, topY, sway);
            const double outerCov = std::max(0.0, std::min(1.0, 0.5 - outerDist));
            if (outerCov > 0.002) {
                // Vertical gradient: slightly richer at the base, brighter toward the upper body
                const double v = std::max(0.0, std::min(1.0, (bottomY - fy) / std::max(1.0, bottomY - topY)));
                const COLORREF c = LerpColor(outerColor, innerColor, v * 0.25);
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, c, outerCov);
            }

            // Inner glowing core flame nested cleanly at the lower center
            const double innerW = baseWidth * (0.48 + 0.10 * warmth);
            const double innerBottom = bottomY - 0.9;
            const double innerTop = innerBottom - (bottomY - topY) * (0.50 + 0.08 * warmth);
            const double innerDist = SdfFlame(fx, fy, innerW, innerBottom, innerTop, sway * 0.45);
            const double innerCov = std::max(0.0, std::min(1.0, 0.5 - innerDist));
            if (innerCov > 0.002) {
                const double coreOpacity = (g_runtimeTemperatureK.load() == 0) ? 0.55 : (0.78 + 0.18 * warmth);
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, innerColor, innerCov * coreOpacity);
            }
        }
    }
}

void DrawPanelTrackSDF(DWORD* pixels, int y, double fraction, bool isTemperature) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const int padding = PanelSurfacePadding();
    const double left = static_cast<double>(SliderLeft() + padding);
    const double right = static_cast<double>(SliderRight() + padding);
    const double cy = static_cast<double>(y + padding);
    const double halfH = 2.0; // match native Windows 11 4px flyout rail

    fraction = std::max(0.0, std::min(1.0, fraction));
    const double fillRight = left + fraction * (right - left);

    const COLORREF trackColor = RGB(130, 130, 130);
    const COLORREF fillBase = GetWindowsAccentColor();
    const COLORREF fillTip = fillBase;

    const int minX = std::max(0, static_cast<int>(std::floor(left - halfH - 2)));
    const int maxX = std::min(surfaceWidth - 1, static_cast<int>(std::ceil(right + halfH + 2)));
    const int minY = std::max(0, static_cast<int>(std::floor(cy - halfH - 2)));
    const int maxY = std::min(surfaceHeight - 1, static_cast<int>(std::ceil(cy + halfH + 2)));

    // 1. Draw the anti-aliased background rail
    for (int py = minY; py <= maxY; ++py) {
        const double fy = static_cast<double>(py) + 0.5;
        for (int px = minX; px <= maxX; ++px) {
            const double fx = static_cast<double>(px) + 0.5;
            const double dist = SdfCapsule(fx, fy, left, cy, right, cy, halfH);
            const double cov = std::max(0.0, std::min(1.0, 0.5 - dist));
            if (cov > 0.002) {
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, trackColor, cov);
            }
        }
    }

    // 2. Draw the anti-aliased filled bar with a subtle luminous gradient toward the tip
    if (fraction > 0.001) {
        const int fMaxX = std::min(surfaceWidth - 1, static_cast<int>(std::ceil(fillRight + halfH + 2)));
        const double span = std::max(1.0, fillRight - left);
        for (int py = minY; py <= maxY; ++py) {
            const double fy = static_cast<double>(py) + 0.5;
            for (int px = minX; px <= fMaxX; ++px) {
                const double fx = static_cast<double>(px) + 0.5;
                const double dist = SdfCapsule(fx, fy, left, cy, fillRight, cy, halfH);
                const double cov = std::max(0.0, std::min(1.0, 0.5 - dist));
                if (cov > 0.002) {
                    const double grad = std::max(0.0, std::min(1.0, (fx - left) / span));
                    const COLORREF c = LerpColor(fillBase, fillTip, grad * grad * 0.65);
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, c, cov);
                }
            }
        }
    }
}

bool IsSystemLightTheme() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD,
                     nullptr, &value, &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

void DrawPanelValue(HDC dc, PCWSTR value, int rightEdge, int centerY,
                    bool temperature) {
    // Use the regular Windows system GUI font, not a bold/semibold custom font.
    HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    if (!font) return;
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    int temperatureReadoutState = TemperatureColorStateForCurrentValue();
    COLORREF valueColor = IsSystemLightTheme() ? RGB(26, 26, 26) : RGB(242, 247, 245);
    if (temperature) {
        switch (temperatureReadoutState) {
            case 0: valueColor = RGB(255, 171, 97); break;
            case 1: valueColor = RGB(255, 197, 128); break;
            case 2: valueColor = RGB(250, 226, 142); break;
            case 3: valueColor = RGB(234, 238, 231); break;
            default: valueColor = RGB(128, 190, 255); break;
        }
        if (g_runtimeTemperatureK.load() == 0) valueColor = RGB(242, 247, 245);
    }
    SetTextColor(dc, valueColor);
    SIZE extent{};
    GetTextExtentPoint32W(dc, value, static_cast<int>(wcslen(value)), &extent);
    // Direct, unboxed value text: no pill fill or outline behind the percentage.
    const int padding = PanelSurfacePadding();
    TextOutW(dc, rightEdge + padding - extent.cx,
             centerY + padding - extent.cy / 2 - 1,
             value, static_cast<int>(wcslen(value)));
    SelectObject(dc, oldFont);
}

void FillPanelSurface(HDC dc) {
    if (g_panelAcrylicAvailable) {
        // Deliberately draw no frame: DWM/Translucent Windows supplies the backdrop,
        // and the user's request is for a borderless glass flyout.
        return;
    }

    // Safe fallback when DWM Acrylic is unavailable. Keep it borderless as well.
    HRGN panelRegion = CreateRoundRectRgn(0, 0, PanelWidth(), PanelHeight(), 28, 28);
    if (panelRegion) {
        HBRUSH blackBrush = CreateSolidBrush(RGB(4, 5, 6));
        if (blackBrush) {
            FillRgn(dc, panelRegion, blackBrush);
            DeleteObject(blackBrush);
        }
        DeleteObject(panelRegion);
    }
}

double RoundedRectSignedDistance(double x, double y, double width,
                                 double height, double radius);

void DrawControlPanelPixels(HDC dc, DWORD* pixels) {
    SetBkMode(dc, TRANSPARENT);
    FillPanelSurface(dc);

    // Update icon states before drawing; direct SDF/sprite compositing happens after GDI text.
    UpdateIconTransitionStates();

    const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
    const int bMin = g_brightnessMinPercent.load();
    const int bMax = std::max(bMin + 1, g_brightnessMaxPercent.load());
    const int displayBrightnessPct = (g_animDisplayBrightnessNorm >= 0.0)
        ? (bMin + static_cast<int>(g_animDisplayBrightnessNorm * (bMax - bMin) + 0.5))
        : CurrentBrightnessPercent();
    wchar_t brightnessText[16]{};
    // Match Windows 11 native volume flyout: plain number (e.g. "95") without '%'.
    swprintf(brightnessText, sizeof(brightnessText) / sizeof(brightnessText[0]),
             L"%d", std::max(bMin, std::min(bMax, displayBrightnessPct)));
    DrawPanelValue(dc, brightnessText, PanelWidth() - 16, BrightnessRowY(), false);

    if (!brightnessOnly) {
        const int displayTempPct = (g_animDisplayTempNorm >= 0.0)
            ? static_cast<int>(g_animDisplayTempNorm * 100.0 + 0.5)
            : CurrentTemperaturePercent();
        wchar_t temperatureText[16]{};
        swprintf(temperatureText, sizeof(temperatureText) / sizeof(temperatureText[0]),
                 L"%d", std::max(0, std::min(100, displayTempPct)));
        DrawPanelValue(dc, temperatureText, PanelWidth() - 16, TemperatureRowY(), true);
    }

    // Exact FrostyGlass theme from windows-11-taskbar-styler:
    // TintOpacity=0.15, CornerRadius=10, 1px vertical LinearGradientBrush border
    // (#50808080 at 0.0 -> #50404040 at 0.25 -> #50808080 at 1.0).
    GdiFlush();
    {
        const int surfaceWidth = PanelSurfaceWidth();
        const int surfaceHeight = PanelSurfaceHeight();
        const int pad = PanelSurfacePadding();
        const double w = static_cast<double>(PanelWidth());
        const double h = static_cast<double>(PanelHeight());
        const double radius = 10.0;
        const bool drawCardFill = g_panelTransparentShadowMode || !g_panelAcrylicAvailable;
        const bool lightTheme = IsSystemLightTheme();
        const COLORREF cardBg = lightTheme ? RGB(235, 235, 238) : RGB(24, 24, 28);
        const int minX = std::max(0, pad);
        const int maxX = std::min(surfaceWidth - 1, pad + PanelWidth() - 1);
        const int minY = std::max(0, pad);
        const int maxY = std::min(surfaceHeight - 1, pad + PanelHeight() - 1);
        for (int py = minY; py <= maxY; ++py) {
            const double fy = static_cast<double>(py - pad) + 0.5;
            const double vNorm = std::max(0.0, std::min(1.0, fy / std::max(1.0, h)));
            // Vertical gradient stops from FrostyGlass: 0.0=#808080, 0.25=#404040, 1.0=#808080 at alpha ~0.35
            const double shade = (vNorm <= 0.25)
                ? (150.0 - 70.0 * (vNorm / 0.25))
                : (80.0 + 70.0 * ((vNorm - 0.25) / 0.75));
            const int s = static_cast<int>(shade + 0.5);
            const COLORREF borderColor = RGB(s, s, s);
            const double borderBaseAlpha = 0x60 / 255.0;
            for (int px = minX; px <= maxX; ++px) {
                const size_t idx = static_cast<size_t>(py) * surfaceWidth + px;
                const double fx = static_cast<double>(px - pad) + 0.5;
                // Inset by 0.5px so all 4 edges & corners of the 1px border sit cleanly inside the window region.
                const double dist = RoundedRectSignedDistance(fx - 0.5, fy - 0.5, w - 1.0, h - 1.0, radius);
                if (drawCardFill && (pixels[idx] & 0x00FFFFFFu) == 0) {
                    const double fillCov = std::max(0.0, std::min(1.0, 0.5 - dist));
                    if (fillCov > 0.002) {
                        BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, cardBg, fillCov * 0.72);
                    }
                }
                const double borderCov = std::max(0.0, std::min(1.0, 1.0 - std::fabs(dist)));
                if (borderCov > 0.002 && (pixels[idx] & 0x00FFFFFFu) == 0) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, borderColor, borderCov * borderBaseAlpha);
                }
            }
        }
    }
    // Draw icons FIRST so their live animated progress updates g_animDisplay*Norm,
    // keeping each slider bar 100% synchronized with its sun/flame icon!
    const int pixelOffset = PanelSurfacePadding();
    DrawBrightnessSprite(pixels, kIconTileLeft + kIconTileSize / 2 + pixelOffset,
                         BrightnessRowY() + pixelOffset);
    if (!brightnessOnly) {
        DrawTemperatureSprite(pixels, kIconTileLeft + kIconTileSize / 2 + pixelOffset,
                              TemperatureRowY() + pixelOffset);
    }
    const double brightnessFraction = g_animDisplayBrightnessNorm >= 0.0
        ? g_animDisplayBrightnessNorm
        : (BrightnessRangePercent() / 100.0);
    DrawPanelTrackSDF(pixels, BrightnessRowY(), brightnessFraction, false);
    if (!brightnessOnly) {
        const double tempFraction = g_animDisplayTempNorm >= 0.0
            ? g_animDisplayTempNorm
            : (CurrentTemperaturePercent() / 100.0);
        DrawPanelTrackSDF(pixels, TemperatureRowY(), tempFraction, true);
    }
}

bool IsPixelInsideRoundedRect(int x, int y, int left, int top, int right, int bottom,
                              int radius) {
    if (x < left || x >= right || y < top || y >= bottom) return false;
    radius = std::max(0, std::min(radius,
        std::min((right - left) / 2, (bottom - top) / 2)));
    if (radius == 0) return true;
    const double px = x + 0.5;
    const double py = y + 0.5;
    const double cx = std::max(static_cast<double>(left + radius),
        std::min(px, static_cast<double>(right - radius)));
    const double cy = std::max(static_cast<double>(top + radius),
        std::min(py, static_cast<double>(bottom - radius)));
    const double dx = px - cx;
    const double dy = py - cy;
    return dx * dx + dy * dy <= static_cast<double>(radius * radius);
}

int MaxColorChannel(COLORREF color) {
    return std::max({static_cast<int>(GetRValue(color)),
                     static_cast<int>(GetGValue(color)),
                     static_cast<int>(GetBValue(color))});
}

int MaxPixelChannel(DWORD rgb) {
    return std::max({static_cast<int>((rgb >> 16) & 0xFF),
                     static_cast<int>((rgb >> 8) & 0xFF),
                     static_cast<int>(rgb & 0xFF)});
}

BYTE EstimatePremultipliedAlpha(DWORD rgb, int baseChannel) {
    const int maximum = MaxPixelChannel(rgb);
    if (maximum <= 0) return 1;
    baseChannel = std::max(1, std::min(255, baseChannel));
    return static_cast<BYTE>(std::max(1, std::min(255,
        (maximum * 255 + baseChannel / 2) / baseChannel)));
}

bool IsBrightnessIconPixel(int x, int y) {
    const int cx = kIconTileLeft + kIconTileSize / 2;
    return x >= cx - 14 && x <= cx + 14 &&
           y >= BrightnessRowY() - 14 && y <= BrightnessRowY() + 14;
}

bool IsTemperatureIconPixel(int x, int y) {
    const int cx = kIconTileLeft + kIconTileSize / 2;
    return x >= cx - 14 && x <= cx + 14 &&
           y >= TemperatureRowY() - 14 && y <= TemperatureRowY() + 14;
}

bool IsPanelValuePixel(int x, int y, int rowY) {
    return x >= SliderRight() + 5 && x < PanelWidth() - 3 &&
           y >= rowY - 10 && y <= rowY + 10;
}

bool IsPanelTrackPixel(int x, int y, int rowY) {
    return x >= SliderLeft() - 4 && x <= SliderRight() + 4 &&
           y >= rowY - 4 && y <= rowY + 4;
}

int CurrentBrightnessIconMaxChannelForBlend() {
    int result = MaxColorChannel(BrightnessIconColor(
        std::max(0, std::min(2, g_brightnessIconColorState))));
    const ULONGLONG now = GetTickCount64();
    if (g_brightnessIconTransitionStart &&
        now - g_brightnessIconTransitionStart < static_cast<ULONGLONG>(std::max(100, g_iconAnimationDurationMs.load()))) {
        result = std::max(result, MaxColorChannel(BrightnessIconColor(
            std::max(0, std::min(2, g_previousBrightnessIconColorState)))));
    }
    return result;
}

int CurrentTemperatureIconMaxChannelForBlend() {
    int result = MaxColorChannel(TemperatureIconColor(
        std::max(0, std::min(4, g_temperatureIconColorState))));
    const ULONGLONG now = GetTickCount64();
    if (g_temperatureIconTransitionStart &&
        now - g_temperatureIconTransitionStart < static_cast<ULONGLONG>(std::max(100, g_iconAnimationDurationMs.load()))) {
        result = std::max(result, MaxColorChannel(TemperatureIconColor(
            std::max(0, std::min(4, g_previousTemperatureIconColorState)))));
    }
    return result;
}

BYTE DissolveThresholdForPixel(int x, int y) {
    // Stable 2x2-cell hash: the noise pattern never changes between frames, so
    // pixels reveal progressively instead of sparkling/flickering randomly.
    const uint32_t cx = static_cast<uint32_t>(x / 2);
    const uint32_t cy = static_cast<uint32_t>(y / 2);
    uint32_t v = cx * 0x9E3779B1u ^ cy * 0x85EBCA77u ^ 0xC2B2AE3Du;
    v ^= v >> 16;
    v *= 0x7FEB352Du;
    v ^= v >> 15;
    v *= 0x846CA68Bu;
    v ^= v >> 16;
    return static_cast<BYTE>(v & 0xFFu);
}

double RoundedRectSignedDistance(double x, double y, double width,
                                 double height, double radius) {
    const double dx = std::fabs(x - width * 0.5) - (width * 0.5 - radius);
    const double dy = std::fabs(y - height * 0.5) - (height * 0.5 - radius);
    const double outsideX = std::max(0.0, dx);
    const double outsideY = std::max(0.0, dy);
    const double outside = std::sqrt(outsideX * outsideX + outsideY * outsideY);
    return outside + std::min(std::max(dx, dy), 0.0) - radius;
}

BYTE TransparentPanelShadowAlpha(int logicalX, int logicalY, int revealAlpha) {
    // A real drop shadow lives outside the invisible rounded panel. The padded
    // per-pixel canvas lets it fade out naturally instead of drawing a card fill.
    // Offset the silhouette slightly down/right, then use a quadratic falloff.
    const double px = static_cast<double>(logicalX) + 0.5 - 2.0;
    const double py = static_cast<double>(logicalY) + 0.5 - 4.0;
    const double distance = RoundedRectSignedDistance(
        px, py, static_cast<double>(PanelWidth()),
        static_cast<double>(PanelHeight()), 14.0);
    if (distance < 0.0 || distance >= kPanelShadowBlurRadius) return 0;
    const double t = 1.0 - distance / kPanelShadowBlurRadius;
    const int shadow = static_cast<int>(78.0 * t * t + 0.5);
    return static_cast<BYTE>((shadow * std::max(0, std::min(255, revealAlpha)) + 127) / 255);
}

void ApplyAcrylicContentAlpha(DWORD* pixels, const RECT& windowRect) {
    if (!pixels) return;
    const int revealAlpha = std::max(0, std::min(255, g_panelAnimationAlpha));
    const bool transparentShadow = g_panelTransparentShadowMode;
    const bool drawPanelShadow = transparentShadow && g_panelShadowEnabled;
    const int canvasWidth = PanelSurfaceWidth();
    const int canvasHeight = PanelSurfaceHeight();
    const int padding = PanelSurfacePadding();
    // The native Desktop Acrylic material provides the blur. For Dimmer-owned mode,
    // apply tint as black alpha in the layered control surface, above the blurred host
    // and below all visible control pixels. Keep this at 1 in Follow mode so the
    // separate Translucent Windows mod's own color blend remains authoritative.
    // Rich dark frosted contrast matching the native Windows 11 volume slider screenshot.
    constexpr int kDimmerGlassTintStrengthPercent = 62;
    const int glassTintAlpha = g_panelFollowTranslucentWindows
        ? 1
        : std::max(1, (kDimmerGlassTintStrengthPercent * 0xFF + 50) / 100);
    const int brightnessIconBase = CurrentBrightnessIconMaxChannelForBlend();
    const int temperatureIconBase = CurrentTemperatureIconMaxChannelForBlend();
    // Match DrawPanelValue()'s exact color choice so dark custom icon colors
    // don't corrupt alpha estimation on the Default temperature readout text.
    int temperatureTextBase = MaxColorChannel(RGB(242, 247, 245));
    if (g_runtimeTemperatureK.load() != 0) {
        COLORREF readoutColor = RGB(242, 247, 245);
        switch (TemperatureColorStateForCurrentValue()) {
            case 0: readoutColor = RGB(255, 171, 97); break;
            case 1: readoutColor = RGB(255, 197, 128); break;
            case 2: readoutColor = RGB(250, 226, 142); break;
            case 3: readoutColor = RGB(234, 238, 231); break;
            default: readoutColor = RGB(128, 190, 255); break;
        }
        temperatureTextBase = MaxColorChannel(readoutColor);
    }
    const int brightnessTextBase = MaxColorChannel(RGB(242, 247, 245));

    for (int y = 0; y < canvasHeight; ++y) {
        for (int x = 0; x < canvasWidth; ++x) {
            const size_t i = static_cast<size_t>(y) * canvasWidth + x;
            const int screenX = windowRect.left + x;
            const int screenY = windowRect.top + y;
            if (g_panelAnimating && g_panelRevealClipActive &&
                screenX >= g_panelTaskbarClipRect.left && screenX < g_panelTaskbarClipRect.right &&
                screenY >= g_panelTaskbarClipRect.top && screenY < g_panelTaskbarClipRect.bottom) {
                // Clip cleanly against the taskbar edge during behind-taskbar reveal/hide
                // so the panel never bleeds through translucent or custom-modded taskbars.
                pixels[i] = 0;
                continue;
            }
            const DWORD srcAlphaByte = (pixels[i] >> 24) & 0xFFu;
            const DWORD rgb = pixels[i] & 0x00FFFFFFu;
            const int logicalX = x - padding;
            const int logicalY = y - padding;
            const bool dissolveMode = g_panelAnimationMode.load() ==
                static_cast<int>(PanelAnimationMode::DissolveRise);
            const BYTE dissolveThreshold = dissolveMode
                ? DissolveThresholdForPixel(logicalX, logicalY) : 0;
            if (!transparentShadow && !IsPixelInsideRoundedRect(
                    x, y, 0, 0, PanelWidth(), PanelHeight(), 10)) {
                // Glass mode retains its rounded corners. Transparent-shadow mode
                // instead uses the expanded canvas to render the external shadow.
                pixels[i] = 0;
                continue;
            }

            if (rgb == 0 && srcAlphaByte == 0 && transparentShadow) {
                const BYTE shadowAlpha = drawPanelShadow
                    ? TransparentPanelShadowAlpha(logicalX, logicalY, revealAlpha) : 0;
                pixels[i] = static_cast<DWORD>(shadowAlpha) << 24;
                continue;
            }

            if (!g_panelAcrylicAvailable) {
                pixels[i] = 0xFF000000u | rgb;
                continue;
            }

            if (rgb == 0 && srcAlphaByte == 0) {
                // A stable dissolve mask reveals the Acrylic background in cells. The
                // hidden cells retain the opaque black film until their threshold is met.
                // At full reveal this is the adjustable glass tint; during an opening
                // animation the stronger black film recedes until the selected tint remains.
                int backgroundAlpha = std::max(glassTintAlpha, 255 - revealAlpha);
                if (dissolveMode && revealAlpha < 255 && dissolveThreshold > revealAlpha) {
                    backgroundAlpha = 255;
                }
                pixels[i] = static_cast<DWORD>(backgroundAlpha) << 24;
                continue;
            }

            if (dissolveMode && revealAlpha < 255 && dissolveThreshold > revealAlpha) {
                pixels[i] = 0;
                continue;
            }

            const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
            BYTE alpha = 255;
            if (srcAlphaByte != 0) {
                // Direct SDF sliders and animated sun/flame icons write exact
                // premultiplied alpha into the high byte; no estimation needed.
                alpha = static_cast<BYTE>(srcAlphaByte);
            } else if (IsPanelTrackPixel(logicalX, logicalY, BrightnessRowY()) ||
                       (!brightnessOnly && IsPanelTrackPixel(logicalX, logicalY, TemperatureRowY()))) {
                alpha = 255;
            } else if (IsBrightnessIconPixel(logicalX, logicalY)) {
                alpha = EstimatePremultipliedAlpha(rgb, brightnessIconBase);
            } else if (!brightnessOnly && IsTemperatureIconPixel(logicalX, logicalY)) {
                alpha = EstimatePremultipliedAlpha(rgb, temperatureIconBase);
            } else if (IsPanelValuePixel(logicalX, logicalY, BrightnessRowY())) {
                alpha = EstimatePremultipliedAlpha(rgb, brightnessTextBase);
            } else if (!brightnessOnly && IsPanelValuePixel(logicalX, logicalY, TemperatureRowY())) {
                alpha = EstimatePremultipliedAlpha(rgb, temperatureTextBase);
            }

            // RGB from the DIB is already premultiplied for antialiased text/icons.
            // Scale both RGB and alpha for the panel's fade animation. Keep the pixel
            // premultiplied so layered-window composition doesn't produce bright fringes.
            const int red = static_cast<int>((rgb >> 16) & 0xFF);
            const int green = static_cast<int>((rgb >> 8) & 0xFF);
            const int blue = static_cast<int>(rgb & 0xFF);
            const int scaledRed = (red * revealAlpha + 127) / 255;
            const int scaledGreen = (green * revealAlpha + 127) / 255;
            const int scaledBlue = (blue * revealAlpha + 127) / 255;
            const int scaledAlpha = (static_cast<int>(alpha) * revealAlpha + 127) / 255;
            pixels[i] = (static_cast<DWORD>(scaledAlpha) << 24) |
                        (static_cast<DWORD>(scaledRed) << 16) |
                        (static_cast<DWORD>(scaledGreen) << 8) |
                        static_cast<DWORD>(scaledBlue);
        }
    }
}

// Persistent DIB surface cache for flicker-free, allocation-free animation frames.
HDC g_panelCacheMemDc = nullptr;
HBITMAP g_panelCacheBitmap = nullptr;
HGDIOBJ g_panelCacheOldBitmap = nullptr;
DWORD* g_panelCachePixels = nullptr;
int g_panelCacheWidth = 0;
int g_panelCacheHeight = 0;

void ReleasePanelSurfaceCache() {
    if (g_panelCacheMemDc) {
        if (g_panelCacheOldBitmap) {
            SelectObject(g_panelCacheMemDc, g_panelCacheOldBitmap);
            g_panelCacheOldBitmap = nullptr;
        }
        if (g_panelCacheBitmap) {
            DeleteObject(g_panelCacheBitmap);
            g_panelCacheBitmap = nullptr;
        }
        DeleteDC(g_panelCacheMemDc);
        g_panelCacheMemDc = nullptr;
    }
    g_panelCachePixels = nullptr;
    g_panelCacheWidth = 0;
    g_panelCacheHeight = 0;
}

bool EnsurePanelSurfaceCache(HDC screenDc, int width, int height) {
    if (g_panelCacheMemDc && g_panelCacheBitmap && g_panelCachePixels &&
        g_panelCacheWidth == width && g_panelCacheHeight == height) {
        return true;
    }
    ReleasePanelSurfaceCache();
    HDC memoryDc = CreateCompatibleDC(screenDc);
    if (!memoryDc) return false;

    BITMAPINFO bitmapInfo{};
    bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height; // top-down DIB
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(screenDc, &bitmapInfo, DIB_RGB_COLORS,
                                      &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap) DeleteObject(bitmap);
        DeleteDC(memoryDc);
        return false;
    }

    g_panelCacheMemDc = memoryDc;
    g_panelCacheBitmap = bitmap;
    g_panelCacheOldBitmap = SelectObject(memoryDc, bitmap);
    g_panelCachePixels = static_cast<DWORD*>(bits);
    g_panelCacheWidth = width;
    g_panelCacheHeight = height;
    return true;
}

void PaintControlPanel(HWND hwnd) {
    // Draw into a cached top-down 32-bit DIB and submit a single premultiplied-alpha frame.
    // Reusing the DIB avoids per-frame kernel GDI allocation jitter during animations.
    PAINTSTRUCT ps{};
    BeginPaint(hwnd, &ps);
    EndPaint(hwnd, &ps);

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) {
        Wh_Log(L"Control panel GetDC failed: %lu", GetLastError());
        return;
    }

    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    if (!EnsurePanelSurfaceCache(screenDc, surfaceWidth, surfaceHeight)) {
        ReleaseDC(nullptr, screenDc);
        Wh_Log(L"Control panel EnsurePanelSurfaceCache failed: %lu", GetLastError());
        return;
    }

    const size_t pixelCount = static_cast<size_t>(surfaceWidth) * surfaceHeight;
    DWORD* pixels = g_panelCachePixels;
    ZeroMemory(pixels, pixelCount * sizeof(DWORD));

    RECT windowRect{};
    const bool haveWindowRect = GetWindowRect(hwnd, &windowRect) != FALSE;
    // Drawing helpers offset GDI controls into the expanded transparent canvas;
    // sprite drawing below uses the same offset for direct DIB-pixel composition.
    DrawControlPanelPixels(g_panelCacheMemDc, pixels);
    // Transparent mode emits only a soft shadow and the foreground controls; there
    // is no acrylic tint or card fill behind empty pixels.
    ApplyAcrylicContentAlpha(pixels, windowRect);

    if (haveWindowRect) {
        POINT destination{windowRect.left, windowRect.top};
        POINT source{0, 0};
        SIZE size{surfaceWidth, surfaceHeight};
        const BYTE constantAlpha = g_panelAcrylicAvailable
            ? 255
            : static_cast<BYTE>(std::max(0, std::min(255, g_panelAnimationAlpha)));
        BLENDFUNCTION blend{AC_SRC_OVER, 0, constantAlpha, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(hwnd, screenDc, &destination, &size,
                                 g_panelCacheMemDc, &source, 0, &blend, ULW_ALPHA)) {
            Wh_Log(L"Control panel UpdateLayeredWindow failed: %lu", GetLastError());
        }
    }

    ReleaseDC(nullptr, screenDc);
}
void SetHardwareMonitorBrightness(int percent);

void SetBrightnessFromPanelX(int x) {
    const int brightness = SliderXToValue(x, g_brightnessMinPercent.load(),
                                          g_brightnessMaxPercent.load());
    g_runtimeDimAmount.store(100 - brightness);
    if (g_hardwareBrightnessMode.load(std::memory_order_relaxed)) {
        SetHardwareMonitorBrightness(brightness);
    }
    g_lastPanelInteraction.store(GetTickCount64());
    HWND panelWindow = g_panelWindow.load();
    if (panelWindow) InvalidateRect(panelWindow, nullptr, FALSE);
}

void SetTemperatureFromPanelX(int x) {
    const int temperature = SliderXToValue(x, g_warmthMinKelvin.load(),
                                           g_warmthMaxKelvin.load());
    g_lastNonDefaultTemperatureK.store(temperature);
    g_runtimeTemperatureK.store(temperature);
    g_lastPanelInteraction.store(GetTickCount64());
    HWND panelWindow = g_panelWindow.load();
    if (panelWindow) InvalidateRect(panelWindow, nullptr, FALSE);
}

void BeginPanelHideAnimation(HWND hwnd);
bool GetVirtualScreenRect(RECT* rect);
void ClampPanelPositionToVirtualScreen(int* x, int* y);
void CalculatePanelPosition(const Settings& settings, int* outX, int* outY);
void CalculatePanelHiddenPosition(const Settings& settings, int targetX, int targetY,
                                  int* hiddenX, int* hiddenY);
void SetPanelWindowsPosition(int x, int y, UINT flags, bool updateTarget = true);
void SavePanelPosition(int x, int y);
void ApplyPanelWindowZOrder(bool behindTaskbar);

// DWMWA_SYSTEMBACKDROP_TYPE (38), DWMWA_WINDOW_CORNER_PREFERENCE (33),
// DWMWA_USE_IMMERSIVE_DARK_MODE (20), and DWMSBT_TRANSIENTWINDOW (3). Numeric
// constants keep this source compatible with older MinGW headers bundled by some
// Windhawk installations. On supported Windows 11 builds, the native DWM Desktop
// Acrylic backdrop provides the actual background blur. The layered control surface
// applies a separate black tint to its otherwise-transparent pixels, so tint strength
// remains adjustable without competing with DWM's backdrop renderer.
void ConfigurePanelBackdropEligibility(HWND hwnd, bool followTranslucentWindows) {
    if (!hwnd) return;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR newStyle = style;
    LONG_PTR newExStyle = exStyle;

    if (followTranslucentWindows) {
        // Translucent Windows recognizes a top-level WS_POPUPWINDOW and rejects
        // WS_EX_NOACTIVATE / WS_EX_TRANSPARENT. WM_MOUSEACTIVATE and no-activate
        // position flags still prevent this background host from taking focus.
        newStyle |= static_cast<LONG_PTR>(WS_POPUPWINDOW);
        newExStyle &= ~static_cast<LONG_PTR>(WS_EX_NOACTIVATE | WS_EX_TRANSPARENT);
    } else {
        // Keep Dimmer's own system-backdrop request out of the other mod's
        // per-window override path. The popup remains non-activating through both
        // its style and WM_MOUSEACTIVATE / SWP_NOACTIVATE handling.
        newStyle = (newStyle & ~static_cast<LONG_PTR>(WS_POPUPWINDOW)) |
                   static_cast<LONG_PTR>(WS_POPUP);
        newExStyle |= static_cast<LONG_PTR>(WS_EX_NOACTIVATE);
    }

    bool changed = false;
    if (newStyle != style) {
        SetWindowLongPtrW(hwnd, GWL_STYLE, newStyle);
        changed = true;
    }
    if (newExStyle != exStyle) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, newExStyle);
        changed = true;
    }
    if (changed) {
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

bool ApplyPanelAcrylicBackdrop(HWND hwnd) {
    if (!hwnd) return false;
    const Settings settings = GetSettingsSnapshot();
    ConfigurePanelBackdropEligibility(hwnd, settings.followTranslucentWindowsSettings);

    const DWORD immersiveDarkMode = IsSystemLightTheme() ? 0 : 1;
    const DWORD cornerPreference = 2; // DWMWCP_ROUND
    const DWORD noBorderColor = 0xFFFFFFFEu; // DWMWA_COLOR_NONE
    const HRESULT darkHr = DwmSetWindowAttribute(hwnd, 20, &immersiveDarkMode,
                                                  sizeof(immersiveDarkMode));

    // Extend the full frame into the client area in both modes. This is the
    // glass-compatible drawing surface used by DWM's backdrop path and by the
    // separate Translucent Windows AccentBlurBehind handoff. In WM_ERASEBKGND and
    // WM_PAINT below, explicitly paint black into this glass surface instead of
    // claiming it was erased while drawing nothing.
    const MARGINS glassMargins{-1, -1, -1, -1};
    const HRESULT frameHr = DwmExtendFrameIntoClientArea(hwnd, &glassMargins);
    HRESULT backdropHr = S_OK;
    if (settings.followTranslucentWindowsSettings) {
        // Full handoff: Translucent Windows owns the selected material and ARGB tint.
        // Do not issue a competing system-backdrop or legacy accent-blur request.
        Wh_Log(L"Dimmer backdrop handed to Translucent Windows; material/tint remain externally owned");
    } else {
        // DWMSBT_TRANSIENTWINDOW (3) maps to Desktop Acrylic on Windows 11 build
        // 22621+. The foreground layered control surface stays separate and adds
        // the user-adjustable tint only to its transparent background pixels.
        const DWORD transientBackdrop = 3; // DWMSBT_TRANSIENTWINDOW (Desktop Acrylic)
        backdropHr = DwmSetWindowAttribute(hwnd, 38, &transientBackdrop,
                                           sizeof(transientBackdrop));
        if (FAILED(backdropHr)) {
            Wh_Log(L"Dimmer Desktop Acrylic request failed: HRESULT=%08X; requires Windows 11 build 22621+",
                   static_cast<unsigned>(backdropHr));
        }
    }

    DwmSetWindowAttribute(hwnd, 33, &cornerPreference, sizeof(cornerPreference));
    DwmSetWindowAttribute(hwnd, 34, &noBorderColor, sizeof(noBorderColor));

    Wh_Log(L"Panel backdrop setup: followTranslucent=%d dark=%08X desktopAcrylic=%08X frame=%08X",
           settings.followTranslucentWindowsSettings ? 1 : 0,
           static_cast<unsigned>(darkHr), static_cast<unsigned>(backdropHr),
           static_cast<unsigned>(frameHr));

    // Follow mode is successful when the host exists and is handed off to the
    // eligible Translucent Windows handler. Dimmer-owned mode requires DWM to accept
    // the native Desktop Acrylic system-backdrop request.
    return settings.followTranslucentWindowsSettings || SUCCEEDED(backdropHr);
}

bool RecreatePanelBackdropWindowForMode(const Settings& settings) {
    if (!g_panelBackdropClassAtom) {
        Wh_Log(L"Cannot recreate panel backdrop: backdrop window class is not registered");
        return false;
    }

    RECT rect{0, 0, PanelWidth(), PanelHeight()};
    bool show = false;
    HWND panelWindow = g_panelWindow.load();
    if (panelWindow && IsWindow(panelWindow)) {
        rect.left = g_panelTargetX;
        rect.top = g_panelTargetY;
        rect.right = rect.left + PanelWidth();
        rect.bottom = rect.top + PanelHeight();
        show = IsWindowVisible(panelWindow) != FALSE;
    } else if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
        RECT backdropRect{};
        if (GetWindowRect(g_panelBackdropWindow, &backdropRect)) rect = backdropRect;
        show = IsWindowVisible(g_panelBackdropWindow) != FALSE;
    }

    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
        ShowWindow(g_panelBackdropWindow, SW_HIDE);
        DestroyWindow(g_panelBackdropWindow);
        g_panelBackdropWindow = nullptr;
    }
    g_panelAcrylicAvailable = false;

    DWORD exStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    DWORD style = WS_POPUPWINDOW;
    if (!settings.followTranslucentWindowsSettings) {
        exStyle |= WS_EX_NOACTIVATE;
        style = WS_POPUP;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    HWND backdrop = CreateWindowExW(
        exStyle, kPanelBackdropWindowClassName, L"Dimmer Overlay Backdrop", style,
        rect.left, rect.top, PanelWidth(), PanelHeight(),
        nullptr, nullptr, instance, nullptr);
    if (!backdrop) {
        Wh_Log(L"Backdrop recreation failed: %lu", GetLastError());
        g_panelBackdropFollowMode = !settings.followTranslucentWindowsSettings;
        if (panelWindow && IsWindow(panelWindow)) {
            InvalidateRect(panelWindow, nullptr, FALSE);
            UpdateWindow(panelWindow);
        }
        return false;
    }

    g_panelBackdropWindow = backdrop;
    HRGN region = CreateRoundRectRgn(0, 0, PanelWidth(), PanelHeight(), 20, 20);
    if (region && !SetWindowRgn(backdrop, region, TRUE)) {
        DeleteObject(region);
        Wh_Log(L"Backdrop recreation SetWindowRgn failed: %lu", GetLastError());
    }

    g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(backdrop);
    if (!g_panelAcrylicAvailable) {
        Wh_Log(L"Backdrop recreation could not initialize Dimmer Acrylic");
        DestroyWindow(backdrop);
        g_panelBackdropWindow = nullptr;
        g_panelBackdropFollowMode = !settings.followTranslucentWindowsSettings;
        if (panelWindow && IsWindow(panelWindow)) {
            InvalidateRect(panelWindow, nullptr, FALSE);
            UpdateWindow(panelWindow);
        }
        return false;
    }

    SetWindowPos(backdrop, nullptr, rect.left, rect.top, PanelWidth(), PanelHeight(),
                 SWP_NOZORDER | SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : 0));
    if (show) {
        ApplyPanelWindowZOrder(g_panelAnimating && settings.panelRevealFromTaskbar);
    }
    g_panelBackdropFollowMode = settings.followTranslucentWindowsSettings;
    InvalidateRect(backdrop, nullptr, TRUE);
    UpdateWindow(backdrop);
    if (panelWindow && IsWindow(panelWindow)) {
        InvalidateRect(panelWindow, nullptr, FALSE);
        UpdateWindow(panelWindow);
    }
    Wh_Log(L"Panel backdrop recreated for mode: followTranslucent=%d",
           settings.followTranslucentWindowsSettings ? 1 : 0);
    return true;
}

LRESULT CALLBACK PanelBackdropWindowProc(HWND hwnd, UINT message,
                                          WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCCALCSIZE:
            // WS_POPUPWINDOW is used so Translucent Windows recognizes this top-level
            // host as eligible. Keep the full window as client area so its style bits
            // do not create a visible border around the glass surface.
            return 0;
        case WM_NCPAINT:
            // The DWM frame/backdrop supplies the outer appearance; do not paint a
            // classic non-client frame over the translucent material.
            return 0;
        case WM_ERASEBKGND: {
            // The glass-frame path needs an explicit black client surface. Returning
            // 1 without painting suppresses the class brush and leaves an opaque/
            // undefined backing surface, which can hide the backdrop even when DWM
            // accepts the backdrop attribute. Black is the glass-compatible base.
            RECT clientRect{};
            GetClientRect(hwnd, &clientRect);
            FillRect(reinterpret_cast<HDC>(wParam), &clientRect,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            return 1;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(hwnd, &ps);
            RECT clientRect{};
            GetClientRect(hwnd, &clientRect);
            FillRect(dc, &clientRect,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DWMCOMPOSITIONCHANGED: {
            g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(hwnd);
            InvalidateRect(hwnd, nullptr, TRUE);
            HWND panelWindow = g_panelWindow.load();
            if (panelWindow && IsWindow(panelWindow)) {
                InvalidateRect(panelWindow, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

LRESULT CALLBACK ControlPanelWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT:
            PaintControlPanel(hwnd);
            return 0;
        case WM_ERASEBKGND:
            // No GDI background erase is needed; UpdateLayeredWindow paints the content layer.
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST: {
            if (g_panelTransparentShadowMode) {
                const int screenX = GET_X_LPARAM(lParam);
                const int screenY = GET_Y_LPARAM(lParam);
                RECT rect{};
                if (GetWindowRect(hwnd, &rect)) {
                    // Hit testing must use the active surface padding. When the
                    // software shadow is disabled, PanelSurfacePadding() is zero;
                    // subtracting the fixed shadow padding would shift the hit-test
                    // area and make the sliders unclickable/misaligned.
                    const int padding = PanelSurfacePadding();
                    const int logicalX = screenX - rect.left - padding;
                    const int logicalY = screenY - rect.top - padding;
                    if (logicalX < 0 || logicalY < 0 ||
                        logicalX >= PanelWidth() || logicalY >= PanelHeight()) {
                        return HTTRANSPARENT; // shadow passes clicks through to the app below
                    }
                }
            }
            return HTCLIENT;
        }
        case WM_MOUSEMOVE:
            g_lastPanelInteraction.store(GetTickCount64());
            if (g_draggingPanel) {
                POINT cursor{};
                if (GetCursorPos(&cursor)) {
                    const int newX = g_panelDragStartX + cursor.x - g_panelDragStartCursor.x;
                    const int newY = g_panelDragStartY + cursor.y - g_panelDragStartCursor.y;
                    int clampedX = newX, clampedY = newY;
                    ClampPanelPositionToVirtualScreen(&clampedX, &clampedY);
                    SetPanelWindowsPosition(clampedX, clampedY, 0);
                }
            } else if (g_draggingBrightness) {
                SetBrightnessFromPanelX(GET_X_LPARAM(lParam) - PanelSurfacePadding());
            } else if (g_draggingTemperature) {
                SetTemperatureFromPanelX(GET_X_LPARAM(lParam) - PanelSurfacePadding());
            }
            return 0;
        case WM_LBUTTONDOWN: {
            const int x = GET_X_LPARAM(lParam) - PanelSurfacePadding();
            const int y = GET_Y_LPARAM(lParam) - PanelSurfacePadding();
            g_lastPanelInteraction.store(GetTickCount64());
            // Position is locked to match the native Windows 11 volume flyout.
            const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
            if (!brightnessOnly &&
                x >= kIconTileLeft && x < kIconTileLeft + kIconTileSize &&
                y >= TemperatureRowY() - kIconTileSize / 2 &&
                y < TemperatureRowY() + kIconTileSize / 2) {
                const int currentTemperature = g_runtimeTemperatureK.load();
                if (currentTemperature == 0) {
                    g_runtimeTemperatureK.store(g_lastNonDefaultTemperatureK.load());
                } else {
                    g_lastNonDefaultTemperatureK.store(currentTemperature);
                    g_runtimeTemperatureK.store(0);
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (x >= SliderLeft() - 12 && x <= SliderRight() + 12 && y >= BrightnessRowY() - 14 && y <= BrightnessRowY() + 14) {
                g_draggingBrightness = true;
                SetCapture(hwnd);
                SetBrightnessFromPanelX(x);
                return 0;
            }
            if (!brightnessOnly &&
                x >= SliderLeft() - 12 && x <= SliderRight() + 12 && y >= TemperatureRowY() - 14 && y <= TemperatureRowY() + 14) {
                g_draggingTemperature = true;
                SetCapture(hwnd);
                SetTemperatureFromPanelX(x);
                return 0;
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (g_draggingPanel) {
                g_draggingPanel = false;
                SavePanelPosition(g_panelTargetX, g_panelTargetY);
            }
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            if (GetCapture() == hwnd) ReleaseCapture();
            g_lastPanelInteraction.store(GetTickCount64());
            return 0;
        case WM_CAPTURECHANGED:
            g_draggingPanel = false;
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            return 0;
        case kPanelSettingsChangedMessage: {
            const Settings settings = GetSettingsSnapshot();
            const bool useTransparentShadowPanel = ShouldUseTransparentShadowPanel(settings);
            const int newPadding = (useTransparentShadowPanel && settings.panelShadow) ? kPanelShadowPadding : 0;
            const bool geometryChanged = (g_panelWidth != settings.panelWidth || g_panelHeight != settings.panelHeight);
            const bool shadowChanged = (g_panelSurfacePadding.load(std::memory_order_relaxed) != newPadding);
            const bool modeChanged = (useTransparentShadowPanel != g_panelTransparentShadowMode);

            g_panelShadowEnabled = settings.panelShadow;
            g_panelFollowTranslucentWindows = settings.followTranslucentWindowsSettings;

            if (modeChanged || geometryChanged || shadowChanged) {
                // Read the logical position using the old surface geometry before
                // changing the dimensions or shadow padding.
                if (IsWindowVisible(hwnd)) {
                    RECT logicalRect{};
                    if (GetLogicalPanelRect(hwnd, &logicalRect)) {
                        g_panelTargetX = logicalRect.left;
                        g_panelTargetY = logicalRect.top;
                    }
                } else {
                    CalculatePanelPosition(settings, &g_panelTargetX, &g_panelTargetY);
                }

                g_panelWidth = settings.panelWidth;
                g_panelHeight = settings.panelHeight;
                g_panelTransparentShadowMode = useTransparentShadowPanel;
                g_panelSurfacePadding.store(newPadding, std::memory_order_relaxed);
                ClampPanelPositionToVirtualScreen(&g_panelTargetX, &g_panelTargetY);

                if (g_panelTransparentShadowMode) {
                    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                        ShowWindow(g_panelBackdropWindow, SW_HIDE);
                        DestroyWindow(g_panelBackdropWindow);
                        g_panelBackdropWindow = nullptr;
                    }
                    g_panelAcrylicAvailable = true; // transparent per-pixel rendering, no glass host
                    g_panelBackdropFollowMode = false; // transparent-shadow mode can only be active when Follow is OFF
                    Wh_Log(L"Transparent panel enabled; Follow Translucent Windows is OFF, so no background material window is used");
                } else {
                    // Follow mode always needs its own eligible host so Translucent
                    // Windows can apply its selected material. Own-glass mode uses it too.
                    g_panelAcrylicAvailable = false;
                    RecreatePanelBackdropWindowForMode(settings);
                }
                ApplyControlPanelWindowRegion(hwnd);
                SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, 0, false);
            } else if (!useTransparentShadowPanel) {
                if (settings.followTranslucentWindowsSettings != g_panelBackdropFollowMode) {
                    // Recreate host so Translucent Windows sees the selected mode at creation.
                    RecreatePanelBackdropWindowForMode(settings);
                } else if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                    g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(g_panelBackdropWindow);
                    InvalidateRect(g_panelBackdropWindow, nullptr, TRUE);
                    UpdateWindow(g_panelBackdropWindow);
                }
            } else {
                // The transparent-panel style deliberately ignores glass-only settings; shadow visibility is controlled separately.
                g_panelAcrylicAvailable = true;
            }
            if (IsWindowVisible(hwnd)) {
                if (g_panelAnimating && !g_panelHiding) {
                    // Preserve the current on-screen position as the new animation
                    // origin and retarget smoothly. Without this, placement changes
                    // made during a reveal could be dropped until the next opening.
                    RECT currentRect{};
                    if (GetLogicalPanelRect(hwnd, &currentRect)) {
                        CalculatePanelPosition(settings, &g_panelTargetX, &g_panelTargetY);
                        CalculatePanelHiddenPosition(settings, g_panelTargetX, g_panelTargetY,
                                                     &g_panelHiddenX, &g_panelHiddenY);
                        g_panelStartX = currentRect.left;
                        g_panelStartY = currentRect.top;
                        g_panelAnimationStart = GetTickCount64();
                        g_panelAnimationStartAlpha = g_panelAnimationAlpha;
                        if (settings.panelRevealFromTaskbar) {
                            ApplyPanelWindowZOrder(true);
                        }
                    }
                } else if (!g_panelAnimating) {
                    CalculatePanelPosition(settings, &g_panelTargetX, &g_panelTargetY);
                    SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, 0);
                    ApplyPanelWindowZOrder(false);
                }
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            UpdateWindow(hwnd);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kIconAnimationTimerId) {
                const ULONGLONG now = GetTickCount64();
                const ULONGLONG iconDuration = static_cast<ULONGLONG>(
                    std::max(100, g_iconAnimationDurationMs.load()));
                const double bTarget = std::max(0.0, std::min(1.0, BrightnessRangePercent() / 100.0));
                const double tTarget = std::max(0.0, std::min(1.0, CurrentTemperaturePercent() / 100.0));
                const bool brightnessAnimating =
                    (g_brightnessIconTransitionStart && now - g_brightnessIconTransitionStart < iconDuration) ||
                    (g_animDisplayBrightnessNorm >= 0.0 &&
                     (std::fabs(bTarget - g_animDisplayBrightnessNorm) >= 0.0008 ||
                      std::fabs(g_springBrightnessVel) >= 0.004));
                const bool temperatureAnimating =
                    (g_temperatureIconTransitionStart && now - g_temperatureIconTransitionStart < iconDuration) ||
                    (g_animDisplayTempNorm >= 0.0 &&
                     (std::fabs(tTarget - g_animDisplayTempNorm) >= 0.0008 ||
                      std::fabs(g_springTempVel) >= 0.004));
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);
                if (!brightnessAnimating && !temperatureAnimating) {
                    KillTimer(hwnd, kIconAnimationTimerId);
                    g_brightnessIconTransitionStart = 0;
                    g_temperatureIconTransitionStart = 0;
                }
                return 0;
            }
            if (wParam == kPanelAnimationTimerId) {
                const ULONGLONG elapsed = GetTickCount64() - g_panelAnimationStart;
                const int animationDuration = std::max(100, g_panelAnimationDurationMs.load());
                const double t = std::min(1.0, static_cast<double>(elapsed) /
                                                   static_cast<double>(animationDuration));
                const PanelAnimationMode mode = static_cast<PanelAnimationMode>(g_panelAnimationMode.load());
                // Quintic smoothstep for classic modes; custom spring glide uses a
                // crisp overshoot on open and a snappy cubic ease-in on close.
                double eased = t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
                double alphaEased = eased;
                if (mode == PanelAnimationMode::SpringGlide) {
                    if (g_panelHiding) {
                        eased = t * t * t; // decisive tuck-away
                        alphaEased = std::min(1.0, std::max(0.0, (t - 0.15) / 0.85));
                        alphaEased = alphaEased * alphaEased;
                    } else {
                        // Gentle back-out curve: fast launch, subtle organic settle.
                        constexpr double c1 = 1.08;
                        constexpr double c3 = c1 + 1.0;
                        const double inv = t - 1.0;
                        eased = 1.0 + c3 * inv * inv * inv + c1 * inv * inv;
                        // Fade reaches full opacity quickly so the panel looks crisp in flight.
                        const double at = std::min(1.0, t / 0.60);
                        const double ainv = 1.0 - at;
                        alphaEased = 1.0 - ainv * ainv * ainv;
                    }
                }
                const Settings animationSettings = GetSettingsSnapshot();
                const bool hasMotionStyle = mode == PanelAnimationMode::SpringGlide ||
                                            mode == PanelAnimationMode::DissolveRise ||
                                            mode == PanelAnimationMode::FadeRise ||
                                            mode == PanelAnimationMode::Slide;
                const bool movement = mode != PanelAnimationMode::None &&
                                      (hasMotionStyle || animationSettings.panelRevealFromTaskbar);
                const bool alphaAnimation = mode == PanelAnimationMode::SpringGlide ||
                                            mode == PanelAnimationMode::DissolveRise ||
                                            mode == PanelAnimationMode::FadeRise ||
                                            mode == PanelAnimationMode::Fade;
                const int targetX = (movement && g_panelHiding) ? g_panelHiddenX : g_panelTargetX;
                const int targetY = (movement && g_panelHiding) ? g_panelHiddenY : g_panelTargetY;
                const double positionProgress = movement ? eased : 1.0;
                const double xValue = g_panelStartX + (targetX - g_panelStartX) * positionProgress;
                const double yValue = g_panelStartY + (targetY - g_panelStartY) * positionProgress;
                const int newX = static_cast<int>(xValue >= 0 ? xValue + 0.5 : xValue - 0.5);
                const int newY = static_cast<int>(yValue >= 0 ? yValue + 0.5 : yValue - 0.5);
                const int targetAlpha = (alphaAnimation && g_panelHiding) ? 0 : 255;
                const double alphaValue = g_panelAnimationStartAlpha +
                    (targetAlpha - g_panelAnimationStartAlpha) * (alphaAnimation ? alphaEased : 1.0);
                g_panelAnimationAlpha = std::max(0, std::min(255, static_cast<int>(alphaValue + 0.5)));

                // Use the same geometry-aware helper as drag/reposition operations.
                // It offsets the layered surface by shadow padding and keeps its
                // expanded dimensions stable on every frame, preventing jumps at the
                // beginning/end of reveal and hide animations.
                SetPanelWindowsPosition(newX, newY, SWP_NOACTIVATE, false);
                // Recompose the control layer each frame for a smooth alpha + rise motion.
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);

                if (t >= 1.0) {
                    KillTimer(hwnd, kPanelAnimationTimerId);
                    g_panelAnimating = false;
                    g_panelRevealClipActive = false;
                    if (g_panelHiding) {
                        g_panelAnimationAlpha = 0;
                        ShowWindow(hwnd, SW_HIDE);
                        if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                            ShowWindow(g_panelBackdropWindow, SW_HIDE);
                        }
                        if (g_panelBrightnessOnlyMode.exchange(false, std::memory_order_relaxed)) {
                            ApplyControlPanelWindowRegion(hwnd);
                        }
                        ApplyPanelWindowZOrder(false);
                    } else {
                        g_panelAnimationAlpha = 255;
                        SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY,
                                                SWP_NOACTIVATE);
                        ApplyPanelWindowZOrder(false);
                        InvalidateRect(hwnd, nullptr, FALSE);
                        UpdateWindow(hwnd);
                        g_lastPanelInteraction.store(GetTickCount64());
                    }
                }
                return 0;
            }
            break;
        case kPanelOutsideClickMessage:
            BeginPanelHideAnimation(hwnd);
            return 0;
        case WM_CLOSE:
            BeginPanelHideAnimation(hwnd);
            return 0;
        case WM_NCDESTROY:
            KillTimer(hwnd, kPanelAnimationTimerId);
            KillTimer(hwnd, kIconAnimationTimerId);
            g_draggingPanel = false;
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            g_panelAnimating = false;
            return DefWindowProcW(hwnd, message, wParam, lParam);
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    // A WM_TIMER message with an unrecognized timer ID reaches this fallback.
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void ClampPanelPositionToVirtualScreen(int* x, int* y) {
    if (!x || !y) return;
    RECT screen{};
    if (!GetVirtualScreenRect(&screen)) {
        screen = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }
    const int minX = screen.left;
    const int minY = screen.top;
    const int screenRight = static_cast<int>(screen.right);
    const int screenBottom = static_cast<int>(screen.bottom);
    const int maxX = std::max(minX, screenRight - PanelWidth());
    const int maxY = std::max(minY, screenBottom - PanelHeight());
    *x = std::max(minX, std::min(maxX, *x));
    *y = std::max(minY, std::min(maxY, *y));
}

void CalculatePanelPosition(const Settings& /*settings*/, int* outX, int* outY) {
    if (!outX || !outY) return;
    // Always align both the compact brightness-only OSD and the full brightness +
    // warmth panel identically to the native Windows 11 volume flyout: centered
    // horizontally on Shell_TrayWnd, 12 px above the taskbar.
    RECT screen{};
    if (!GetVirtualScreenRect(&screen)) {
        screen = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }
    RECT work{};
    if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0)) work = screen;
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect{};
    int x = screen.left + ((screen.right - screen.left) - PanelWidth()) / 2;
    int y = work.bottom - PanelHeight() - 12;
    if (taskbar && GetWindowRect(taskbar, &taskbarRect) && !IsRectEmpty(&taskbarRect)) {
        x = taskbarRect.left + ((taskbarRect.right - taskbarRect.left) - PanelWidth()) / 2;
        const bool taskbarAtTop = taskbarRect.top <= screen.top + 32;
        y = taskbarAtTop ? (taskbarRect.bottom + 12) : (taskbarRect.top - PanelHeight() - 12);
    }
    ClampPanelPositionToVirtualScreen(&x, &y);
    *outX = x;
    *outY = y;
}

void CalculatePanelHiddenPosition(const Settings& settings, int targetX, int targetY,
                                  int* hiddenX, int* hiddenY) {
    if (!hiddenX || !hiddenY) return;
    *hiddenX = targetX;
    *hiddenY = targetY + kPanelSlideOffset;
    if (!settings.panelRevealFromTaskbar) return;

    RECT screen{};
    if (!GetVirtualScreenRect(&screen)) {
        screen = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect{};
    if (!taskbar || !GetWindowRect(taskbar, &taskbarRect) || IsRectEmpty(&taskbarRect)) {
        return;
    }

    const int taskbarWidth = taskbarRect.right - taskbarRect.left;
    const int taskbarHeight = taskbarRect.bottom - taskbarRect.top;
    if (taskbarWidth >= taskbarHeight) {
        const bool taskbarAtTop = taskbarRect.top <= screen.top + 32;
        const bool taskbarAtBottom = taskbarRect.bottom >= screen.bottom - 32;
        if (taskbarAtBottom) {
            // The panel is taller than the taskbar. Aligning its top with the
            // taskbar top leaves a strip visible through a translucent taskbar and
            // can equal a remembered panel position, making the reveal look stuck.
            // Start just beyond the virtual-screen edge so the panel is truly
            // concealed, then animate it to the configured target position.
            *hiddenY = std::max(static_cast<int>(screen.bottom),
                                static_cast<int>(taskbarRect.bottom)) + 2;
        } else if (taskbarAtTop) {
            *hiddenY = std::min(static_cast<int>(screen.top),
                                static_cast<int>(taskbarRect.top)) - PanelHeight() - 2;
        } else if (targetY + PanelHeight() <= taskbarRect.top) {
            *hiddenY = taskbarRect.top - PanelHeight() - 2;
        } else {
            *hiddenY = taskbarRect.bottom + 2;
        }
    } else {
        const bool taskbarAtLeft = taskbarRect.left <= screen.left + 32;
        const bool taskbarAtRight = taskbarRect.right >= screen.right - 32;
        if (taskbarAtLeft) {
            *hiddenX = std::min(static_cast<int>(screen.left),
                                static_cast<int>(taskbarRect.left)) - PanelWidth() - 2;
        } else if (taskbarAtRight) {
            *hiddenX = std::max(static_cast<int>(screen.right),
                                static_cast<int>(taskbarRect.right)) + 2;
        } else if (targetX + PanelWidth() <= taskbarRect.left) {
            *hiddenX = taskbarRect.left - PanelWidth() - 2;
        } else {
            *hiddenX = taskbarRect.right + 2;
        }
    }
}

void ApplyPanelWindowZOrder(bool behindTaskbar) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    HWND panelWindow = g_panelWindow.load();
    HWND overlayWindow = g_overlayWindow.load();
    const Settings settings = GetSettingsSnapshot();
    const bool taskbarCanCoverPanel = taskbar &&
        (GetWindowLongPtrW(taskbar, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (behindTaskbar && taskbarCanCoverPanel) {
        // Z order (top to bottom): taskbar -> controls -> backdrop -> dim overlay.
        // Keeping the overlay behind the panel prevents the panel from being dimmed
        // during its reveal/exit slide and avoids a bright pop when the animation ends.
        if (panelWindow && IsWindow(panelWindow)) {
            SetWindowPos(panelWindow, taskbar, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
        HWND lastPanel = (panelWindow && IsWindow(panelWindow)) ? panelWindow : taskbar;
        if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
            SetWindowPos(g_panelBackdropWindow, lastPanel, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            lastPanel = g_panelBackdropWindow;
        }
        if (overlayWindow && IsWindow(overlayWindow) && IsWindowVisible(overlayWindow)) {
            SetWindowPos(overlayWindow, lastPanel, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
        return;
    }

    if (behindTaskbar && !g_loggedBehindTaskbarFallback) {
        Wh_Log(L"Taskbar is not in the topmost band; using edge animation without taskbar occlusion");
        g_loggedBehindTaskbarFallback = true;
    }
    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
        SetWindowPos(g_panelBackdropWindow, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    if (panelWindow && IsWindow(panelWindow)) {
        SetWindowPos(panelWindow, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
    // Keep the dimming overlay behind the taskbar (and its widgets) when DimTaskbar is OFF.
    if (!settings.dimTaskbar && taskbarCanCoverPanel &&
        overlayWindow && IsWindow(overlayWindow) && IsWindowVisible(overlayWindow)) {
        SetWindowPos(overlayWindow, taskbar, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
}

void SetPanelWindowsPosition(int x, int y, UINT flags, bool updateTarget) {
    // Animation staging moves the windows without changing the final target.
    // Keep that distinction so an off-screen behind-taskbar start doesn't
    // overwrite the position the reveal animation must travel toward.
    if (updateTarget) {
        g_panelTargetX = x;
        g_panelTargetY = y;
    }

    HWND panelWindow = g_panelWindow.load();
    const bool hasBackdrop = g_panelBackdropWindow && IsWindow(g_panelBackdropWindow);
    const bool hasPanel = panelWindow && IsWindow(panelWindow);
    if (!hasBackdrop && !hasPanel) return;

    const UINT positionFlags = flags | SWP_NOZORDER | SWP_NOACTIVATE;
    // Batch the backdrop and control surface into one z-order-preserving move so
    // they stay aligned throughout the open/close animation. Their sizes differ in
    // transparent-shadow mode because the control surface includes shadow padding.
    HDWP move = BeginDeferWindowPos(static_cast<int>(hasBackdrop) + static_cast<int>(hasPanel));
    if (move && hasBackdrop) {
        move = DeferWindowPos(move, g_panelBackdropWindow, nullptr,
                              x, y, PanelWidth(), PanelHeight(), positionFlags);
    }
    if (move && hasPanel) {
        const int pad = PanelSurfacePadding();
        move = DeferWindowPos(move, panelWindow, nullptr, x - pad, y - pad,
                              PanelSurfaceWidth(), PanelSurfaceHeight(), positionFlags);
    }
    if (move && EndDeferWindowPos(move)) return;

    // If the deferred transaction cannot be queued, fall back to individual moves.
    if (hasBackdrop) {
        SetWindowPos(g_panelBackdropWindow, nullptr, x, y, PanelWidth(), PanelHeight(),
                     positionFlags);
    }
    if (hasPanel) {
        const int pad = PanelSurfacePadding();
        SetWindowPos(panelWindow, nullptr, x - pad, y - pad,
                     PanelSurfaceWidth(), PanelSurfaceHeight(), positionFlags);
    }
}

void SavePanelPosition(int x, int y) {
    ClampPanelPositionToVirtualScreen(&x, &y);
    const Settings settings = GetSettingsSnapshot();
    if (!settings.rememberPanelPosition) {
        g_hasSavedPanelPosition.store(false);
        Wh_SetIntValue(L"PanelHasSavedPosition", 0);
        return;
    }
    g_savedPanelX.store(x);
    g_savedPanelY.store(y);
    g_hasSavedPanelPosition.store(true);
    Wh_SetIntValue(L"PanelSavedX", x);
    Wh_SetIntValue(L"PanelSavedY", y);
    Wh_SetIntValue(L"PanelHasSavedPosition", 1);
    Wh_SetIntValue(L"PanelStoredPositionMode", static_cast<int>(settings.panelPositionMode));
    Wh_SetIntValue(L"PanelStoredCustomX", settings.panelCustomX);
    Wh_SetIntValue(L"PanelStoredCustomY", settings.panelCustomY);
}

void StartPanelAnimation(HWND hwnd, bool hide) {
    if (!hwnd || !IsWindow(hwnd)) return;
    const Settings settings = GetSettingsSnapshot();
    const PanelAnimationMode mode = settings.panelAnimation;
    const bool hasMotionStyle = mode == PanelAnimationMode::SpringGlide ||
                                mode == PanelAnimationMode::DissolveRise ||
                                mode == PanelAnimationMode::FadeRise ||
                                mode == PanelAnimationMode::Slide;
    // The behind-taskbar option owns the reveal/exit movement independently
    // from the selected visual style (except explicit "No animation").
    const bool movement = mode != PanelAnimationMode::None &&
                          (hasMotionStyle || settings.panelRevealFromTaskbar);
    const bool alphaAnimation = mode == PanelAnimationMode::SpringGlide ||
                                mode == PanelAnimationMode::DissolveRise ||
                                mode == PanelAnimationMode::FadeRise ||
                                mode == PanelAnimationMode::Fade;
    RECT currentRect{};
    const bool wasVisible = IsWindowVisible(hwnd) != FALSE;

    if (!hide || !wasVisible) {
        CalculatePanelPosition(settings, &g_panelTargetX, &g_panelTargetY);
    } else if (GetLogicalPanelRect(hwnd, &currentRect)) {
        // Keep the current logical panel location for the closing trajectory,
        // excluding the transparent shadow padding around the window.
        g_panelTargetX = currentRect.left;
        g_panelTargetY = currentRect.top;
    }
    CalculatePanelHiddenPosition(settings, g_panelTargetX, g_panelTargetY,
                                  &g_panelHiddenX, &g_panelHiddenY);
    if (!settings.panelRevealFromTaskbar && mode == PanelAnimationMode::SpringGlide) {
        // Give SpringGlide a slightly richer glide distance when not emerging from the taskbar.
        g_panelHiddenY = g_panelTargetY + 18;
    }

    // Cache the taskbar rect for per-pixel edge clipping during reveal/hide.
    g_panelRevealClipActive = false;
    if (movement && settings.panelRevealFromTaskbar) {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (taskbar && GetWindowRect(taskbar, &g_panelTaskbarClipRect) &&
            !IsRectEmpty(&g_panelTaskbarClipRect)) {
            g_panelRevealClipActive = true;
        }
    }

    if (g_panelAnimating) KillTimer(hwnd, kPanelAnimationTimerId);

    if (mode == PanelAnimationMode::None) {
        g_panelAnimating = false;
        g_panelHiding = false;
        if (hide) {
            g_panelAnimationAlpha = 0;
            ShowWindow(hwnd, SW_HIDE);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) ShowWindow(g_panelBackdropWindow, SW_HIDE);
            if (g_panelBrightnessOnlyMode.exchange(false, std::memory_order_relaxed)) {
                ApplyControlPanelWindowRegion(hwnd);
            }
            ApplyPanelWindowZOrder(false);
        } else {
            g_panelAnimationAlpha = 255;
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_SHOWWINDOW);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) ShowWindow(g_panelBackdropWindow, SW_SHOWNOACTIVATE);
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            ApplyPanelWindowZOrder(false);
            InvalidateRect(hwnd, nullptr, FALSE);
            UpdateWindow(hwnd);
            g_lastPanelInteraction.store(GetTickCount64());
        }
        return;
    }

    if (wasVisible && GetLogicalPanelRect(hwnd, &currentRect)) {
        g_panelStartX = currentRect.left;
        g_panelStartY = currentRect.top;
    } else if (movement) {
        g_panelStartX = g_panelHiddenX;
        g_panelStartY = g_panelHiddenY;
    } else {
        g_panelStartX = g_panelTargetX;
        g_panelStartY = g_panelTargetY;
    }

    if (hide) {
        if (!wasVisible) return;
        g_panelHiding = true;
        g_panelAnimationStartAlpha = g_panelAnimationAlpha;
        if (movement && settings.panelRevealFromTaskbar) {
            ApplyPanelWindowZOrder(true);
        }
    } else {
        g_panelHiding = false;
        if (!wasVisible) g_panelAnimationAlpha = alphaAnimation ? 0 : 255;
        g_panelAnimationStartAlpha = g_panelAnimationAlpha;
        if (movement && settings.panelRevealFromTaskbar) {
            // Set the Z order before showing so the taskbar can naturally occlude
            // the part of the panel that begins underneath it.
            ApplyPanelWindowZOrder(true);
        }
        const int startX = movement && !wasVisible ? g_panelHiddenX : g_panelStartX;
        const int startY = movement && !wasVisible ? g_panelHiddenY : g_panelStartY;
        const UINT showFlags = SWP_NOACTIVATE | (wasVisible ? 0 : SWP_SHOWWINDOW);
        SetPanelWindowsPosition(startX, startY, showFlags, false);
        if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow) && !IsWindowVisible(g_panelBackdropWindow)) {
            ShowWindow(g_panelBackdropWindow, SW_SHOWNOACTIVATE);
        }
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        InvalidateRect(hwnd, nullptr, FALSE);
        UpdateWindow(hwnd);
    }

    g_panelAnimationStart = GetTickCount64();
    g_panelAnimating = true;
    if (!SetTimer(hwnd, kPanelAnimationTimerId, kPanelAnimationIntervalMs, nullptr)) {
        g_panelAnimating = false;
        if (hide) {
            g_panelAnimationAlpha = 0;
            ShowWindow(hwnd, SW_HIDE);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) ShowWindow(g_panelBackdropWindow, SW_HIDE);
            if (g_panelBrightnessOnlyMode.exchange(false, std::memory_order_relaxed)) {
                ApplyControlPanelWindowRegion(hwnd);
            }
            ApplyPanelWindowZOrder(false);
        } else {
            g_panelHiding = false;
            g_panelAnimationAlpha = 255;
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_SHOWWINDOW);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) ShowWindow(g_panelBackdropWindow, SW_SHOWNOACTIVATE);
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            ApplyPanelWindowZOrder(false);
            InvalidateRect(hwnd, nullptr, FALSE);
            UpdateWindow(hwnd);
            g_lastPanelInteraction.store(GetTickCount64());
        }
    }
}

void BeginPanelHideAnimation(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) || g_panelHiding) return;
    if (GetCapture() == hwnd) ReleaseCapture();
    g_draggingBrightness = false;
    g_draggingTemperature = false;
    StartPanelAnimation(hwnd, true);
}

// Inline Core Audio GUIDs (same technique as m417z's taskbar-volume-control)
// so MinGW toolchains never fail on __uuidof mismatches.
constexpr GUID kXIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
constexpr GUID kXIID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
constexpr GUID kXIID_IAudioEndpointVolume = {
    0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};

UINT g_shellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");

bool PostVolumeAppCommand(SHORT appCommand) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) return false;
    HWND rebar = FindWindowExW(taskbar, nullptr, L"ReBarWindow32", nullptr);
    if (!rebar) return false;
    HWND taskSwitch = FindWindowExW(rebar, nullptr, L"MSTaskSwWClass", nullptr);
    if (!taskSwitch) return false;
    return PostMessageW(taskSwitch, g_shellHookMsg, HSHELL_APPCOMMAND,
                        MAKELPARAM(0, appCommand)) != FALSE;
}

void AdjustSystemVolume(int deltaPercent);

void AdjustSystemVolumeWithWin11Slider(int steps) {
    if (steps == 0) return;
    const bool up = steps > 0;
    const int absSteps = std::abs(steps);
    const int stepPercent = std::max(1, std::min(10, g_volumeScrollStep.load()));
    const int totalDelta = (up ? 1 : -1) * absSteps * stepPercent;
    // Windows' APPCOMMAND_VOLUME_UP/DOWN changes volume by 2% and displays the
    // native Windows 11 volume slider flyout. Apply any extra delta via Core Audio
    // first, then trigger one app command so the slider reflects the final level.
    const int appCmdDelta = up ? 2 : -2;
    const int preAdjust = totalDelta - appCmdDelta;
    if (preAdjust != 0) {
        AdjustSystemVolume(preAdjust);
    }
    const SHORT cmd = up ? APPCOMMAND_VOLUME_UP : APPCOMMAND_VOLUME_DOWN;
    if (!PostVolumeAppCommand(cmd)) {
        // Fallback if MSTaskSwWClass is unavailable (e.g., custom shell).
        if (appCmdDelta != 0) {
            AdjustSystemVolume(appCmdDelta);
        }
    }
}

void AdjustSystemVolumeViaKey(int deltaPercent) {
    const WORD vk = deltaPercent > 0 ? VK_VOLUME_UP : VK_VOLUME_DOWN;
    const int presses = std::max(1, (std::abs(deltaPercent) + 1) / 2);
    for (int i = 0; i < presses; ++i) {
        INPUT inputs[2]{};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wVk = vk;
        inputs[1].type = INPUT_KEYBOARD;
        inputs[1].ki.wVk = vk;
        inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, inputs, sizeof(INPUT));
    }
}

void AdjustSystemVolume(int deltaPercent) {
    if (deltaPercent == 0) return;
    bool ok = false;
    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(
        kXIID_MMDeviceEnumerator, nullptr, CLSCTX_INPROC_SERVER,
        kXIID_IMMDeviceEnumerator, reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) {
        Wh_Log(L"Volume control CoCreateInstance failed: HRESULT=%08X",
               static_cast<unsigned>(hr));
        AdjustSystemVolumeViaKey(deltaPercent);
        return;
    }

    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    if (FAILED(hr) || !device) {
        Wh_Log(L"Volume control GetDefaultAudioEndpoint failed: HRESULT=%08X",
               static_cast<unsigned>(hr));
    } else {
        IAudioEndpointVolume* endpoint = nullptr;
        hr = device->Activate(
            kXIID_IAudioEndpointVolume, CLSCTX_INPROC_SERVER, nullptr,
            reinterpret_cast<void**>(&endpoint));
        if (FAILED(hr) || !endpoint) {
            Wh_Log(L"Volume control Activate(IAudioEndpointVolume) failed: HRESULT=%08X",
                   static_cast<unsigned>(hr));
        } else {
            float current = 0.0f;
            hr = endpoint->GetMasterVolumeLevelScalar(&current);
            if (SUCCEEDED(hr)) {
                const float next = std::max(0.0f, std::min(1.0f,
                    current + static_cast<float>(deltaPercent) / 100.0f));
                hr = endpoint->SetMasterVolumeLevelScalar(next, nullptr);
                if (SUCCEEDED(hr)) {
                    ok = true;
                    if (next < 0.005f) {
                        endpoint->SetMute(TRUE, nullptr);
                    } else if (deltaPercent > 0) {
                        endpoint->SetMute(FALSE, nullptr);
                    }
                    Wh_Log(L"Taskbar scroll adjusted volume: %d%% -> %d%%",
                           static_cast<int>(current * 100.0f + 0.5f),
                           static_cast<int>(next * 100.0f + 0.5f));
                } else {
                    Wh_Log(L"Volume control SetMasterVolumeLevelScalar failed: HRESULT=%08X",
                           static_cast<unsigned>(hr));
                }
            } else {
                Wh_Log(L"Volume control GetMasterVolumeLevelScalar failed: HRESULT=%08X",
                       static_cast<unsigned>(hr));
            }
            endpoint->Release();
        }
        device->Release();
    }
    enumerator->Release();

    if (!ok) {
        AdjustSystemVolumeViaKey(deltaPercent);
    }
}

bool IsTaskbarClassName(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[32]{};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

bool DispatchTaskbarWheel(WPARAM wParam) {
    const bool ctrlHeld = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool wantDim = ctrlHeld && g_taskbarScrollDimming.load(std::memory_order_relaxed);
    const bool wantVol = !ctrlHeld && g_taskbarScrollVolume.load(std::memory_order_relaxed);
    if (!wantDim && !wantVol) return false;

    HWND overlay = g_overlayWindow.load();
    if (!overlay || !IsWindow(overlay)) return false;

    const short wheelDelta = GET_WHEEL_DELTA_WPARAM(wParam);
    if (wheelDelta == 0) return false;

    PostMessageW(overlay, kTaskbarWheelMessage,
                 static_cast<WPARAM>(static_cast<int>(wheelDelta)),
                 ctrlHeld ? 1 : 0);
    return true;
}

// Windows 11 XAML taskbar receives scroll events as WM_POINTERWHEEL on its
// InputSite child window (same hook approach as m417z's taskbar-volume-control).
WNDPROC g_inputSiteWndProcOriginal = nullptr;
bool g_inputSiteProcHooked = false;
HWND g_hookedPrimaryTaskbar = nullptr;
std::vector<HWND> g_hookedSecondaryTaskbars;

LRESULT CALLBACK InputSiteWindowProc_Hook(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_POINTERWHEEL) {
        HWND root = GetAncestor(hwnd, GA_ROOT);
        if (IsTaskbarClassName(root) && DispatchTaskbarWheel(wParam)) {
            return 0;
        }
    }
    return g_inputSiteWndProcOriginal(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TaskbarScrollSubclassProc(HWND hwnd, UINT uMsg, WPARAM wParam,
                                           LPARAM lParam, DWORD_PTR /*dwRefData*/) {
    if (uMsg == WM_MOUSEWHEEL && DispatchTaskbarWheel(wParam)) {
        return 0;
    }
    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

void TryHookTaskbarInputSite(HWND taskbar) {
    if (g_inputSiteProcHooked || !taskbar) return;
    HWND bridge = FindWindowExW(taskbar, nullptr,
                                L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
    if (!bridge) return;
    HWND inputSite = FindWindowExW(bridge, nullptr,
                                   L"Windows.UI.Input.InputSite.WindowClass", nullptr);
    if (!inputSite) return;

    auto wndProc = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(inputSite, GWLP_WNDPROC));
    if (!wndProc) return;

    WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook,
                                   &g_inputSiteWndProcOriginal);
    Wh_ApplyHookOperations();
    g_inputSiteProcHooked = true;
    Wh_Log(L"Hooked taskbar InputSite wndproc %p for WM_POINTERWHEEL", wndProc);
}

ULONGLONG g_lastTaskbarHookRetry = 0;

void InstallTaskbarScrollHooks() {
    HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (primary) {
        DWORD pid = 0;
        GetWindowThreadProcessId(primary, &pid);
        if (pid == GetCurrentProcessId()) {
            if (g_hookedPrimaryTaskbar != primary) {
                g_hookedPrimaryTaskbar = primary;
                WindhawkUtils::SetWindowSubclassFromAnyThread(primary, TaskbarScrollSubclassProc, 0);
                Wh_Log(L"Subclassed primary taskbar %p for scroll control", primary);
            }
            TryHookTaskbarInputSite(primary);
        }
    }
    HWND secondary = nullptr;
    while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(secondary, &pid);
        if (pid == GetCurrentProcessId()) {
            if (std::find(g_hookedSecondaryTaskbars.begin(),
                          g_hookedSecondaryTaskbars.end(), secondary) == g_hookedSecondaryTaskbars.end()) {
                g_hookedSecondaryTaskbars.push_back(secondary);
                WindhawkUtils::SetWindowSubclassFromAnyThread(secondary, TaskbarScrollSubclassProc, 0);
                Wh_Log(L"Subclassed secondary taskbar %p for scroll control", secondary);
            }
            TryHookTaskbarInputSite(secondary);
        }
    }
}

void EnsureTaskbarScrollHooks() {
    const bool primaryValid = g_hookedPrimaryTaskbar && IsWindow(g_hookedPrimaryTaskbar);
    if (primaryValid && g_inputSiteProcHooked) return;

    const ULONGLONG now = GetTickCount64();
    if (g_lastTaskbarHookRetry && now - g_lastTaskbarHookRetry < 1000) return;
    g_lastTaskbarHookRetry = now;

    if (!primaryValid && g_hookedPrimaryTaskbar) {
        g_hookedPrimaryTaskbar = nullptr;
        g_hookedSecondaryTaskbars.clear();
    }
    InstallTaskbarScrollHooks();
}

void UninstallTaskbarScrollHooks() {
    if (g_hookedPrimaryTaskbar) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_hookedPrimaryTaskbar,
                                                         TaskbarScrollSubclassProc);
        g_hookedPrimaryTaskbar = nullptr;
    }
    for (HWND secondary : g_hookedSecondaryTaskbars) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(secondary,
                                                         TaskbarScrollSubclassProc);
    }
    g_hookedSecondaryTaskbars.clear();
}

LRESULT CALLBACK PanelOutsideClickMouseHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION &&
        (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
         wParam == WM_MBUTTONDOWN || wParam == WM_XBUTTONDOWN)) {
        HWND panel = g_panelWindow.load();
        const bool controlCenterOwnsPanel = g_panelControlCenterManaged &&
            g_controlCenterOpen && !g_panelSuppressedForControlCenter;
        if (!controlCenterOwnsPanel && panel && IsWindow(panel) &&
            IsWindowVisible(panel) && !g_panelHiding) {
            const auto* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            RECT panelRect{};
            if (mouse && GetLogicalPanelRect(panel, &panelRect) &&
                !PtInRect(&panelRect, mouse->pt)) {
                // Post to the panel thread so this low-level hook stays quick and
                // the mouse click itself continues to the application underneath.
                PostMessageW(panel, kPanelOutsideClickMessage, 0, 0);
            }
        }
    }
    return CallNextHookEx(g_panelMouseHook, code, wParam, lParam);
}

void ToggleControlPanel() {
    HWND panelWindow = g_panelWindow.load();
    if (!panelWindow || !IsWindow(panelWindow)) {
        Wh_Log(L"Display-control panel is not available");
        return;
    }

    const Settings settings = GetSettingsSnapshot();
    const bool linkedToOpenControlCenter = settings.showPanelWithControlCenter && g_controlCenterOpen;
    if (linkedToOpenControlCenter) {
        // Ctrl+Alt+B is always a manual invocation: auto-hide remains enabled.
        // Do not let the polling synchronizer immediately reclaim the panel.
        g_panelControlCenterManaged = false;
        g_panelSuppressedForControlCenter = true;
        g_panelCloseWhenControlCenterCloses = true;
    } else {
        g_panelControlCenterManaged = false;
        g_panelSuppressedForControlCenter = false;
        g_panelCloseWhenControlCenterCloses = false;
    }

    if (IsWindowVisible(panelWindow)) {
        if (g_panelBrightnessOnlyMode.load(std::memory_order_relaxed) && !g_panelHiding) {
            // Expanding from brightness-only hotkey OSD to the full two-slider panel.
            g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
            ApplyControlPanelWindowRegion(panelWindow);
            CalculatePanelPosition(settings, &g_panelTargetX, &g_panelTargetY);
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_NOACTIVATE);
            InvalidateRect(panelWindow, nullptr, FALSE);
            UpdateWindow(panelWindow);
            g_lastPanelInteraction.store(GetTickCount64());
            return;
        }
        if (g_panelHiding) {
            g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
            ApplyControlPanelWindowRegion(panelWindow);
            StartPanelAnimation(panelWindow, false);
        } else {
            BeginPanelHideAnimation(panelWindow);
        }
        return;
    }

    g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
    ApplyControlPanelWindowRegion(panelWindow);
    StartPanelAnimation(panelWindow, false);
    g_lastPanelInteraction.store(GetTickCount64());
}

void ShowBrightnessOnlyPanel() {
    HWND panelWindow = g_panelWindow.load();
    if (!panelWindow || !IsWindow(panelWindow)) return;

    // If the full two-slider panel is already open and not hiding, keep it full
    // and simply refresh the brightness bar + auto-hide timer.
    if (IsWindowVisible(panelWindow) && !g_panelHiding &&
        !g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)) {
        InvalidateRect(panelWindow, nullptr, FALSE);
        g_lastPanelInteraction.store(GetTickCount64());
        return;
    }

    const bool wasBrightnessOnly = g_panelBrightnessOnlyMode.exchange(true, std::memory_order_relaxed);
    if (!wasBrightnessOnly) {
        ApplyControlPanelWindowRegion(panelWindow);
    }

    if (IsWindowVisible(panelWindow) && !g_panelHiding) {
        InvalidateRect(panelWindow, nullptr, FALSE);
        g_lastPanelInteraction.store(GetTickCount64());
        return;
    }

    g_panelControlCenterManaged = false;
    g_panelSuppressedForControlCenter = false;
    g_panelCloseWhenControlCenterCloses = false;
    StartPanelAnimation(panelWindow, false);
    g_lastPanelInteraction.store(GetTickCount64());
}

void MaintainPanelVisibility() {
    HWND panel = g_panelWindow.load();
    if (g_panelControlCenterManaged && g_controlCenterOpen &&
        !g_panelSuppressedForControlCenter) {
        return; // Control Center owns the panel lifetime; do not auto-hide it.
    }
    if (!panel || !IsWindowVisible(panel) || g_panelAnimating || g_panelHiding ||
        g_draggingPanel || g_draggingBrightness || g_draggingTemperature || GetCapture() == panel) {
        return;
    }

    // Like the native volume flyout, remain open while the cursor is over the
    // panel even if the user pauses without moving the mouse.
    POINT cursor{};
    if (GetCursorPos(&cursor)) {
        HWND atCursor = WindowFromPoint(cursor);
        HWND rootAtCursor = atCursor ? GetAncestor(atCursor, GA_ROOT) : nullptr;
        if (rootAtCursor == panel || rootAtCursor == g_panelBackdropWindow) {
            g_lastPanelInteraction.store(GetTickCount64());
            return;
        }
    }

    if (GetTickCount64() - g_lastPanelInteraction.load() >=
        static_cast<ULONGLONG>(std::max(500, g_panelAutoHideMs.load()))) {
        BeginPanelHideAnimation(panel);
    }
}

std::wstring GetProcessBaseNameForWindow(HWND hwnd) {
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId) || !processId) return L"";
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) return L"";
    wchar_t path[32768]{};
    DWORD pathLength = ARRAYSIZE(path);
    std::wstring baseName;
    if (QueryFullProcessImageNameW(process, 0, path, &pathLength)) {
        std::wstring fullPath(path, pathLength);
        const size_t slash = fullPath.find_last_of(L"\\/");
        baseName = slash == std::wstring::npos ? fullPath : fullPath.substr(slash + 1);
        baseName = LowerSetting(std::move(baseName));
    }
    CloseHandle(process);
    return baseName;
}

bool IsUncloakedVisibleWindow(HWND hwnd) {
    if (!hwnd || !IsWindowVisible(hwnd)) return false;
    BOOL cloaked = FALSE;
    // DWMWA_CLOAKED is 14. Using the numeric value keeps compatibility with the
    // MinGW headers packaged with some Windhawk compiler builds.
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, 14, &cloaked, sizeof(cloaked))) && cloaked) {
        return false;
    }
    return true;
}

bool IsControlCenterWindow(HWND hwnd) {
    if (!IsUncloakedVisibleWindow(hwnd)) return false;

    wchar_t className[128]{};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) return false;

    if (_wcsicmp(className, L"ControlCenterWindow") == 0) {
        const std::wstring processName = GetProcessBaseNameForWindow(hwnd);
        return processName == L"shellhost.exe" || processName == L"shellexperiencehost.exe";
    }

    // On Windows 11 21H2–23H2 Quick Settings is a CoreWindow hosted by
    // ShellExperienceHost. Its title is "Control Center"; Notification Center
    // has a different title and is intentionally not matched here.
    if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") != 0) return false;

    wchar_t title[256]{};
    const int titleLength = GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    if (titleLength <= 0) return false;
    const bool quickSettingsTitle =
        _wcsicmp(title, L"Control Center") == 0 ||
        _wcsicmp(title, L"Control Centre") == 0 ||
        _wcsicmp(title, L"Quick Settings") == 0 ||
        _wcsicmp(title, L"Quick Actions") == 0;
    if (!quickSettingsTitle) return false;

    return GetProcessBaseNameForWindow(hwnd) == L"shellexperiencehost.exe";
}

BOOL CALLBACK FindControlCenterWindowProc(HWND hwnd, LPARAM lParam) {
    if (IsControlCenterWindow(hwnd)) {
        *reinterpret_cast<bool*>(lParam) = true;
        return FALSE;
    }
    return TRUE;
}

bool IsWindowsControlCenterOpen() {
    bool found = false;
    EnumWindows(FindControlCenterWindowProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

void SynchronizeControlCenterPanel() {
    const Settings settings = GetSettingsSnapshot();
    if (!settings.showPanelWithControlCenter &&
        !g_panelControlCenterManaged &&
        !g_panelCloseWhenControlCenterCloses) {
        g_controlCenterOpen = false;
        g_panelSuppressedForControlCenter = false;
        return;
    }

    const bool wasControlCenterOpen = g_controlCenterOpen;
    g_controlCenterOpen = IsWindowsControlCenterOpen();

    const bool shouldLinkPanel = settings.showPanelWithControlCenter && g_controlCenterOpen;
    if (shouldLinkPanel) {
        // If the user pressed the panel hotkey during this Control Center session,
        // honour that manual session: its own auto-hide timer applies and the panel
        // must not immediately reappear after the user dismisses it.
        if (g_panelSuppressedForControlCenter) {
            return;
        }

        HWND panelWindow = g_panelWindow.load();
        if (!g_panelControlCenterManaged) {
            g_panelControlCenterManaged = true;
            g_panelCloseWhenControlCenterCloses = true;
            if (panelWindow && IsWindow(panelWindow) &&
                (!IsWindowVisible(panelWindow) || g_panelHiding)) {
                // Reverse a manual auto-hide animation if Quick Settings opens.
                StartPanelAnimation(panelWindow, false);
            }
        } else if (panelWindow && IsWindow(panelWindow) &&
                   !IsWindowVisible(panelWindow)) {
            StartPanelAnimation(panelWindow, false);
        }
    } else {
        const bool controlCenterSessionEnded = wasControlCenterOpen && !g_controlCenterOpen;
        const bool mustClose = g_panelControlCenterManaged ||
            (controlCenterSessionEnded && g_panelCloseWhenControlCenterCloses);

        g_panelControlCenterManaged = false;
        HWND panelWindow = g_panelWindow.load();
        if (mustClose && panelWindow && IsWindow(panelWindow) && IsWindowVisible(panelWindow)) {
            BeginPanelHideAnimation(panelWindow);
        }

        if (controlCenterSessionEnded) {
            g_panelSuppressedForControlCenter = false;
            g_panelCloseWhenControlCenterCloses = false;
        }
    }
}

bool IsExcludedForegroundProcess(const std::vector<std::wstring>& exclusions) {
    if (exclusions.empty()) {
        return false;
    }

    HWND foregroundWindow = GetForegroundWindow();
    if (!foregroundWindow) {
        return false;
    }

    DWORD processId = 0;
    GetWindowThreadProcessId(foregroundWindow, &processId);
    if (processId == 0) {
        return false;
    }

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }

    static thread_local std::vector<wchar_t> pathBuffer(32768);
    DWORD pathLength = static_cast<DWORD>(pathBuffer.size());
    std::wstring processPath;
    if (QueryFullProcessImageNameW(process, 0, pathBuffer.data(), &pathLength)) {
        processPath.assign(pathBuffer.data(), pathLength);
    }
    CloseHandle(process);

    if (processPath.empty()) {
        return false;
    }

    // QueryFullProcessImageNameW already returns a resolved, canonical-format path.
    for (const auto& excludedPath : exclusions) {
        if (CompareStringOrdinal(processPath.c_str(), -1,
                                 excludedPath.c_str(), -1, TRUE) == CSTR_EQUAL) {
            return true;
        }
    }

    return false;
}

bool GetVirtualScreenRect(RECT* rect) {
    if (!rect) {
        return false;
    }

    rect->left = GetSystemMetrics(SM_XVIRTUALSCREEN);
    rect->top = GetSystemMetrics(SM_YVIRTUALSCREEN);
    rect->right = rect->left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    rect->bottom = rect->top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    return rect->right > rect->left && rect->bottom > rect->top;
}

bool SameRect(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top &&
           a.right == b.right && a.bottom == b.bottom;
}

void SetHardwareMonitorBrightness(int percent) {
    percent = std::max(0, std::min(100, percent));
    POINT pt{0, 0};
    GetCursorPos(&pt);
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    if (!hMon) return;

    DWORD count = 0;
    if (!GetNumberOfPhysicalMonitorsFromHMONITOR(hMon, &count) || count == 0) {
        Wh_Log(L"Hardware brightness: no physical monitors found");
        return;
    }
    std::vector<PHYSICAL_MONITOR> monitors(count);
    if (!GetPhysicalMonitorsFromHMONITOR(hMon, count, monitors.data())) {
        Wh_Log(L"Hardware brightness: GetPhysicalMonitorsFromHMONITOR failed (%lu)", GetLastError());
        return;
    }
    for (const auto& mon : monitors) {
        DWORD minB = 0, curB = 0, maxB = 100;
        if (GetMonitorBrightness(mon.hPhysicalMonitor, &minB, &curB, &maxB) && maxB > minB) {
            const DWORD target = minB + static_cast<DWORD>(
                (static_cast<double>(percent) / 100.0) * (maxB - minB) + 0.5);
            if (!SetMonitorBrightness(mon.hPhysicalMonitor, target)) {
                Wh_Log(L"Hardware brightness: SetMonitorBrightness failed (%lu)", GetLastError());
            }
        } else {
            Wh_Log(L"Hardware brightness: monitor does not support DDC/CI brightness");
        }
    }
    DestroyPhysicalMonitors(count, monitors.data());
}

void AdjustRuntimeDimAmount(int delta) {
    int previous = g_runtimeDimAmount.load();
    const int minDim = 100 - g_brightnessMaxPercent.load();
    const int maxDim = 100 - g_brightnessMinPercent.load();
    for (;;) {
        const int next = std::max(minDim, std::min(maxDim, previous + delta));
        if (g_runtimeDimAmount.compare_exchange_weak(previous, next)) {
            if (g_hardwareBrightnessMode.load(std::memory_order_relaxed)) {
                SetHardwareMonitorBrightness(100 - next);
            }
            Wh_Log(L"Adjusted brightness level: dim=%d%% -> %d%% (hardware=%d)",
                   previous, next, g_hardwareBrightnessMode.load() ? 1 : 0);
            return;
        }
    }
}

bool RegisterDimmerHotkey(HWND hwnd, int id, UINT modifiers, UINT virtualKey,
                          PCWSTR description) {
    if (RegisterHotKey(hwnd, id, modifiers, virtualKey)) {
        Wh_Log(L"Registered global shortcut: %ls", description);
        return true;
    }

    Wh_Log(L"Could not register global shortcut %ls (error %lu)",
           description, GetLastError());
    return false;
}

void UnregisterConfiguredHotkeys(HWND hwnd) {
    for (auto& binding : g_hotkeyBindings) {
        if (binding.registered) {
            UnregisterHotKey(hwnd, binding.id);
            binding.registered = false;
        }
    }
}

void RegisterConfiguredHotkeys(HWND hwnd) {
    UnregisterConfiguredHotkeys(hwnd);
    const Settings settings = GetSettingsSnapshot();
    for (auto& binding : g_hotkeyBindings) {
        const HotkeySpec spec = settings.*(binding.settingMember);
        if (!spec.virtualKey) continue;
        UINT modifiers = spec.modifiers;
        if (!binding.repeat) modifiers |= MOD_NOREPEAT;
        binding.registered = RegisterDimmerHotkey(hwnd, binding.id, modifiers,
                                                   spec.virtualKey, binding.description);
        if (binding.registered) {
            Wh_Log(L"Hotkey source setting: %ls", binding.settingName);
        }
    }
}

LRESULT CALLBACK OverlayWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(hwnd, &paint);
            SetDCBrushColor(dc, static_cast<COLORREF>(g_overlayColor.load()));
            FillRect(dc, &paint.rcPaint, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            EndPaint(hwnd, &paint);
            return 0;
        }

        case WM_ERASEBKGND: {
            RECT clientRect{};
            GetClientRect(hwnd, &clientRect);
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetDCBrushColor(dc, static_cast<COLORREF>(g_overlayColor.load()));
            FillRect(dc, &clientRect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            return 1;
        }

        case WM_NCHITTEST:
            // The layered + transparent extended styles pass pointer input through.
            return HTTRANSPARENT;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_HOTKEY:
            if (wParam == kBrighterHotkeyId) {
                // A thinner black overlay means a brighter-looking screen.
                AdjustRuntimeDimAmount(-kDimStep);
                ShowBrightnessOnlyPanel();
                return 0;
            }
            if (wParam == kDarkerHotkeyId) {
                AdjustRuntimeDimAmount(kDimStep);
                ShowBrightnessOnlyPanel();
                return 0;
            }
            if (wParam == kEmergencyHotkeyId || wParam == kToggleHotkeyId) {
                bool enabled = !g_manualEnabled.load();
                g_manualEnabled.store(enabled);
                Wh_Log(L"Keyboard toggle: overlay %ls", enabled ? L"enabled" : L"disabled");
                return 0;
            }
            if (wParam == kPanelHotkeyId) {
                ToggleControlPanel();
                return 0;
            }
            if (wParam == kDefaultTemperatureHotkeyId) {
                g_runtimeTemperatureK.store(0);
                g_lastPanelInteraction.store(GetTickCount64());
                HWND panelWindow = g_panelWindow.load();
                if (panelWindow && IsWindowVisible(panelWindow)) {
                    InvalidateRect(panelWindow, nullptr, FALSE);
                }
                Wh_Log(L"Color temperature reset to Default via hotkey");
                return 0;
            }
            break;

        case kTaskbarWheelMessage: {
            const int delta = static_cast<int>(static_cast<short>(wParam));
            const bool ctrlHeld = (lParam != 0);
            if (ctrlHeld) {
                g_dimWheelAccum += delta;
                const int steps = g_dimWheelAccum / WHEEL_DELTA;
                if (steps != 0) {
                    g_dimWheelAccum -= steps * WHEEL_DELTA;
                    // Scroll up -> brighter (lower dim opacity), scroll down -> darker.
                    // Match the normal volume scroll step (default 2%) instead of 5%.
                    const int scrollStep = std::max(1, std::min(10, g_volumeScrollStep.load()));
                    AdjustRuntimeDimAmount(-steps * scrollStep);
                    ShowBrightnessOnlyPanel();
                }
            } else {
                g_volumeWheelAccum += delta;
                const int steps = g_volumeWheelAccum / WHEEL_DELTA;
                if (steps != 0) {
                    g_volumeWheelAccum -= steps * WHEEL_DELTA;
                    // Hide LumaBar's slider immediately so it never overlaps the
                    // native Windows 11 volume slider flyout.
                    HWND panelWindow = g_panelWindow.load();
                    if (panelWindow && IsWindowVisible(panelWindow)) {
                        KillTimer(panelWindow, kPanelAnimationTimerId);
                        g_panelAnimating = false;
                        g_panelHiding = false;
                        ShowWindow(panelWindow, SW_HIDE);
                        if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                            ShowWindow(g_panelBackdropWindow, SW_HIDE);
                        }
                        g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
                    }
                    AdjustSystemVolumeWithWin11Slider(steps);
                }
            }
            return 0;
        }

        case kHotkeysChangedMessage:
            RegisterConfiguredHotkeys(hwnd);
            return 0;

        case WM_DISPLAYCHANGE:
            // The worker refreshes the virtual-screen bounds on its next poll.
            return 0;

        default:
            break;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool GetOverlayTargetRect(const Settings& settings, RECT* outRect) {
    if (!outRect) return false;
    if (!GetVirtualScreenRect(outRect)) return false;
    if (settings.dimTaskbar) return true;

    // When DimTaskbar is OFF, physically exclude Shell_TrayWnd from the overlay's
    // bounding rectangle (not just Z-order). This guarantees the overlay never
    // overlaps the taskbar and never matches the full monitor rect, preventing
    // taskbar widgets (like Helios battery mod) from hiding due to fullscreen or
    // occlusion detection.
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect{};
    if (!taskbar || !GetWindowRect(taskbar, &taskbarRect) || IsRectEmpty(&taskbarRect)) {
        return true;
    }

    const int tbW = taskbarRect.right - taskbarRect.left;
    const int tbH = taskbarRect.bottom - taskbarRect.top;
    RECT trimmed = *outRect;
    if (tbW >= tbH) {
        // Horizontal taskbar (bottom or top)
        if (taskbarRect.bottom >= outRect->bottom - 32 && taskbarRect.top > outRect->top) {
            trimmed.bottom = taskbarRect.top;
        } else if (taskbarRect.top <= outRect->top + 32 && taskbarRect.bottom < outRect->bottom) {
            trimmed.top = taskbarRect.bottom;
        }
    } else {
        // Vertical taskbar (left or right)
        if (taskbarRect.right >= outRect->right - 32 && taskbarRect.left > outRect->left) {
            trimmed.right = taskbarRect.left;
        } else if (taskbarRect.left <= outRect->left + 32 && taskbarRect.right < outRect->right) {
            trimmed.left = taskbarRect.right;
        }
    }
    if (trimmed.right > trimmed.left && trimmed.bottom > trimmed.top) {
        *outRect = trimmed;
    }
    return true;
}

bool IsWindowAbove(HWND candidate, HWND reference) {
    if (!candidate || !reference || candidate == reference) return false;
    HWND cur = GetWindow(reference, GW_HWNDPREV);
    for (int i = 0; i < 128 && cur; ++i) {
        if (cur == candidate) return true;
        cur = GetWindow(cur, GW_HWNDPREV);
    }
    return false;
}

bool IsFullscreenForegroundWindow(HWND fg) {
    if (!fg) return false;
    wchar_t cls[64]{};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0) {
        // Ignore the desktop and taskbar themselves.
        if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
            return false;
        }
    }
    RECT fgRect{};
    if (!GetWindowRect(fg, &fgRect) || IsRectEmpty(&fgRect)) return false;
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return false;
    return fgRect.left <= mi.rcMonitor.left + 2 &&
           fgRect.top <= mi.rcMonitor.top + 2 &&
           fgRect.right >= mi.rcMonitor.right - 2 &&
           fgRect.bottom >= mi.rcMonitor.bottom - 2;
}

void UpdateOverlay(HWND hwnd, bool* visible, BYTE* appliedAlpha, COLORREF* appliedColor,
                   RECT* lastRect, bool* haveRect, bool* lastDimTaskbar) {
    Settings settings = GetSettingsSnapshot();
    const int dimAmount = g_hardwareBrightnessMode.load(std::memory_order_relaxed)
        ? 0
        : std::max(0, std::min(95, g_runtimeDimAmount.load()));
    const int temperature = g_runtimeTemperatureK.load();

    const bool manuallyEnabled = g_manualEnabled.load();
    const bool anyEffect = dimAmount > 0 || temperature > 0;
    const bool excluded = settings.enabled && anyEffect &&
                          IsExcludedForegroundProcess(settings.excludedApps);
    const bool shouldBeVisible = settings.enabled && anyEffect &&
                                 manuallyEnabled && !excluded;

    if (!shouldBeVisible) {
        if (*visible) {
            ShowWindow(hwnd, SW_HIDE);
            *visible = false;
        }
        return;
    }

    BYTE alpha = 0;
    COLORREF overlayColor = RGB(0, 0, 0);
    GetCompositeOverlay(dimAmount, temperature, &alpha, &overlayColor);
    if (alpha != *appliedAlpha) {
        if (!SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA)) {
            Wh_Log(L"SetLayeredWindowAttributes failed: %lu", GetLastError());
            if (*visible) {
                ShowWindow(hwnd, SW_HIDE);
                *visible = false;
            }
            return;
        }
        *appliedAlpha = alpha;
    }
    if (overlayColor != *appliedColor) {
        *appliedColor = overlayColor;
        g_overlayColor.store(static_cast<DWORD>(overlayColor));
        InvalidateRect(hwnd, nullptr, TRUE);
    }

    HWND fg = GetForegroundWindow();
    const bool fgIsFullscreen = IsFullscreenForegroundWindow(fg);

    RECT screenRect{};
    if (fgIsFullscreen) {
        // When a borderless/fullscreen game (e.g. Genshin Impact) covers the taskbar,
        // expand over the full virtual screen so the bottom taskbar strip isn't left bright.
        if (!GetVirtualScreenRect(&screenRect)) {
            if (*visible) {
                ShowWindow(hwnd, SW_HIDE);
                *visible = false;
            }
            return;
        }
    } else if (!GetOverlayTargetRect(settings, &screenRect)) {
        if (*visible) {
            ShowWindow(hwnd, SW_HIDE);
            *visible = false;
        }
        return;
    }

    int width = screenRect.right - screenRect.left;
    int height = screenRect.bottom - screenRect.top;
    BOOL positionResult = FALSE;
    const bool dimTaskbarChanged = !lastDimTaskbar || (*lastDimTaskbar != settings.dimTaskbar);
    const bool behindForeground = *visible && fg && IsWindowAbove(fg, hwnd);
    const bool hadToShowOrResize = !*visible || !*haveRect || !SameRect(screenRect, *lastRect) ||
                                   dimTaskbarChanged || behindForeground;

    if (hadToShowOrResize) {
        if (!*visible || !*haveRect || !SameRect(screenRect, *lastRect)) {
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        HWND insertAfter = HWND_TOPMOST;
        if (!settings.dimTaskbar && !fgIsFullscreen && !behindForeground) {
            HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
            if (taskbar && (GetWindowLongPtrW(taskbar, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0) {
                insertAfter = taskbar;
            }
        }
        positionResult = SetWindowPos(hwnd, insertAfter,
                                      screenRect.left, screenRect.top, width, height,
                                      SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
        if (positionResult) {
            *lastRect = screenRect;
            *haveRect = true;
            *visible = true;
            if (lastDimTaskbar) *lastDimTaskbar = settings.dimTaskbar;
        }
    } else {
        // No placement/z-order call is needed on ordinary polls. Repeatedly raising the
        // full-screen overlay then raising the panel above it made the flyout flicker.
        positionResult = TRUE;
    }

    if (!positionResult) {
        Wh_Log(L"SetWindowPos failed: %lu", GetLastError());
        ShowWindow(hwnd, SW_HIDE);
        *visible = false;
        return;
    }

    if (*visible) {
        UpdateWindow(hwnd);
        // Restore z-order only after the full-screen overlay was just shown/resized.
        // Acrylic host first, controls second, so neither is covered by the dim layer.
        HWND panelWindow = g_panelWindow.load();
        if (hadToShowOrResize && panelWindow && IsWindowVisible(panelWindow)) {
            ApplyPanelWindowZOrder(g_panelAnimating && settings.panelRevealFromTaskbar);
        }
    }
}

DWORD WINAPI OverlayThreadProc(void*) {
    OutputDebugStringW(L"[DimmerWH] OverlayThreadProc entered\r\n");
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const bool comInitialized = SUCCEEDED(comHr);
    // This code runs inside the first eligible Explorer process. A named mutex in
    // Wh_ModInit enforces a single overlay even if multiple Explorer processes exist.
    if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
        return 0;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = OverlayWindowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    windowClass.lpszClassName = kWindowClassName;

    ATOM registeredClass = RegisterClassExW(&windowClass);
    if (!registeredClass && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        OutputDebugStringW(L"[DimmerWH] RegisterClassExW failed\r\n");
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        return 0;
    }

    RECT screenRect{};
    if (!GetOverlayTargetRect(GetSettingsSnapshot(), &screenRect)) {
        screenRect = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kWindowClassName, L"Dimmer Overlay", WS_POPUP,
        screenRect.left, screenRect.top,
        std::max(1L, screenRect.right - screenRect.left),
        std::max(1L, screenRect.bottom - screenRect.top),
        nullptr, nullptr, instance, nullptr);

    if (!hwnd) {
        OutputDebugStringW(L"[DimmerWH] CreateWindowExW failed\r\n");
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        if (registeredClass) {
            UnregisterClassW(kWindowClassName, instance);
        }
        return 0;
    }

    g_overlayWindow.store(hwnd);
    OutputDebugStringW(L"[DimmerWH] Overlay window created\r\n");

    // Glass host: a normal non-layered popup lets DWM render native Desktop Acrylic
    // or the selected Translucent Windows material. The layered control surface is kept
    // separate so transparent pixels reveal/tint the material beneath while opaque
    // slider, icon and text pixels remain crisp.
    WNDCLASSEXW backdropClass{};
    backdropClass.cbSize = sizeof(backdropClass);
    backdropClass.lpfnWndProc = PanelBackdropWindowProc;
    backdropClass.hInstance = instance;
    backdropClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    backdropClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    backdropClass.lpszClassName = kPanelBackdropWindowClassName;
    ATOM backdropClassAtom = RegisterClassExW(&backdropClass);
    if (!backdropClassAtom && GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        backdropClassAtom = 1; // keep non-zero flag so recreation can still proceed
    }
    g_panelBackdropClassAtom = backdropClassAtom;
    // Keep this snapshot in the containing scope: it is used below to record
    // the mode that was actually used to initialize the backdrop host.
    const Settings initialPanelSettings = GetSettingsSnapshot();
    g_panelWidth = initialPanelSettings.panelWidth;
    g_panelHeight = initialPanelSettings.panelHeight;
    g_panelTransparentShadowMode = ShouldUseTransparentShadowPanel(initialPanelSettings);
    g_panelShadowEnabled = initialPanelSettings.panelShadow;
    g_panelFollowTranslucentWindows = initialPanelSettings.followTranslucentWindowsSettings;
    g_panelSurfacePadding.store(
        (g_panelTransparentShadowMode && g_panelShadowEnabled) ? kPanelShadowPadding : 0,
        std::memory_order_relaxed);
    if (g_panelTransparentShadowMode) {
        // The requested style is intentionally backdrop-free: the pixels between
        // controls stay alpha-zero, and a software shadow is drawn around the panel.
        // This prevents the old opaque/acrylic host from covering the wallpaper.
        g_panelAcrylicAvailable = true;
        g_panelBackdropFollowMode = initialPanelSettings.followTranslucentWindowsSettings;
        Wh_Log(L"Transparent shadow panel active because Follow Translucent Windows is OFF; skipping the backdrop host");
    } else if (!backdropClassAtom) {
        Wh_Log(L"Acrylic host RegisterClassExW failed: %lu", GetLastError());
    } else {
        // Important for compatibility with Translucent Windows:
        // its IsWindowEligible() rejects WS_EX_NOACTIVATE / WS_EX_TRANSPARENT and
        // otherwise requires WS_POPUPWINDOW or WS_OVERLAPPEDWINDOW. This backdrop
        // host therefore uses WS_POPUPWINDOW without those two extended styles.
        // WM_MOUSEACTIVATE returns MA_NOACTIVATE and all show/position calls use
        // no-activate flags, so it remains a non-activating flyout in practice.
        // The window proc suppresses the non-client frame while preserving the style
        // bits that Translucent Windows checks.
        DWORD backdropExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
        DWORD backdropWindowStyle = WS_POPUPWINDOW;
        if (!initialPanelSettings.followTranslucentWindowsSettings) {
            // Start ineligible so Translucent Windows cannot apply its material
            // during its window-created callback before Dimmer requests Acrylic.
            backdropExStyle |= WS_EX_NOACTIVATE;
            backdropWindowStyle = WS_POPUP;
        }
        g_panelBackdropWindow = CreateWindowExW(
            backdropExStyle,
            kPanelBackdropWindowClassName, L"Dimmer Acrylic Backdrop", backdropWindowStyle,
            0, 0, PanelWidth(), PanelHeight(),
            nullptr, nullptr, instance, nullptr);
        if (!g_panelBackdropWindow) {
            Wh_Log(L"Acrylic host CreateWindowExW failed: %lu", GetLastError());
            // Keep the class registered so a later settings change can retry the host.
        } else {
            HRGN backdropRegion = CreateRoundRectRgn(
                0, 0, PanelWidth(), PanelHeight(), 28, 28);
            if (backdropRegion && !SetWindowRgn(g_panelBackdropWindow, backdropRegion, TRUE)) {
                DeleteObject(backdropRegion);
                Wh_Log(L"Acrylic host SetWindowRgn failed: %lu", GetLastError());
            }
            g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(g_panelBackdropWindow);
            if (!g_panelAcrylicAvailable) {
                Wh_Log(L"System Acrylic unavailable; using solid-black panel fallback");
                DestroyWindow(g_panelBackdropWindow);
                g_panelBackdropWindow = nullptr;
                // Keep the class registered so switching to follow mode can retry.
            } else {
                InvalidateRect(g_panelBackdropWindow, nullptr, TRUE);
                UpdateWindow(g_panelBackdropWindow);
                Wh_Log(L"DWM glass backdrop host created");
            }
        }
    }
    if (!g_panelTransparentShadowMode) {
        if (g_panelBackdropWindow) {
            g_panelBackdropFollowMode = initialPanelSettings.followTranslucentWindowsSettings;
        } else {
            g_panelBackdropFollowMode = !initialPanelSettings.followTranslucentWindowsSettings;
        }
    }

    // The foreground control layer is per-pixel layered. With a backdrop available,
    // empty pixels reveal the blurred host through the selected tint; visible controls
    // remain fully composed. If backdrop initialization fails, this layer falls back to solid black.
    WNDCLASSEXW panelContentClass{};
    panelContentClass.cbSize = sizeof(panelContentClass);
    panelContentClass.lpfnWndProc = ControlPanelWindowProc;
    panelContentClass.hInstance = instance;
    panelContentClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    panelContentClass.hbrBackground = nullptr;
    panelContentClass.lpszClassName = kPanelContentWindowClassName;
    ATOM panelContentClassAtom = RegisterClassExW(&panelContentClass);
    if (!panelContentClassAtom && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Control layer RegisterClassExW failed: %lu", GetLastError());
    } else {
        HWND createdPanel = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
            kPanelContentWindowClassName, L"Dimmer Display Controls", WS_POPUP,
            -PanelSurfacePadding(), -PanelSurfacePadding(),
            PanelSurfaceWidth(), PanelSurfaceHeight(),
            nullptr, nullptr, instance, nullptr);
        g_panelWindow.store(createdPanel);
        if (!createdPanel) {
            Wh_Log(L"Control layer CreateWindowExW failed: %lu", GetLastError());
            UnregisterClassW(kPanelContentWindowClassName, instance);
        } else {
            ApplyControlPanelWindowRegion(createdPanel);
            InvalidateRect(createdPanel, nullptr, FALSE);
            UpdateWindow(createdPanel);
            if (g_panelTransparentShadowMode) {
                Wh_Log(L"Transparent floating display-control panel with software drop shadow created");
            } else if (g_panelAcrylicAvailable) {
                Wh_Log(L"Compact floating display-control panel with glass backdrop created");
            } else {
                Wh_Log(L"Compact black floating display-control panel created (fallback)");
            }
        }
    }

    // Dismiss the flyout on an outside mouse click while allowing the click to
    // reach the window underneath. A low-level hook works even though the panel
    // deliberately does not activate and therefore does not own keyboard focus.
    if (g_panelWindow.load()) {
        HMODULE hookModule = nullptr;
        const auto hookAddress = reinterpret_cast<LPCWSTR>(
            reinterpret_cast<ULONG_PTR>(&PanelOutsideClickMouseHook));
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               hookAddress, &hookModule)) {
            g_panelMouseHook = SetWindowsHookExW(WH_MOUSE_LL,
                                                 PanelOutsideClickMouseHook,
                                                 hookModule, 0);
        }
        if (!g_panelMouseHook) {
            Wh_Log(L"Outside-click hook install failed: %lu", GetLastError());
        }
    }

    // Register the current Windhawk hotkey settings. Changes are rebound live.
    RegisterConfiguredHotkeys(hwnd);

    // Install native taskbar scroll hooks (InputSite WM_POINTERWHEEL for Win11 +
    // taskbar subclass WM_MOUSEWHEEL for Win10/secondary taskbars).
    InstallTaskbarScrollHooks();

    bool visible = false;
    BYTE appliedAlpha = 255;
    COLORREF appliedColor = RGB(0, 0, 0);
    RECT lastRect{};
    bool haveRect = false;
    bool lastDimTaskbar = false;
    UpdateOverlay(hwnd, &visible, &appliedAlpha, &appliedColor, &lastRect, &haveRect, &lastDimTaskbar);
    OutputDebugStringW(visible ? L"[DimmerWH] Overlay initially visible\r\n" : L"[DimmerWH] Overlay initially hidden; inspect settings/foreground exclusion\r\n");
    Wh_Log(L"Dimmer overlay started. Global shortcuts are configurable in Windhawk Settings; Ctrl+drag moves the panel. Control Center integration is configurable.");

    bool keepRunning = true;
    while (keepRunning) {
        // Use a tight 8ms wait while any animation is active so both the full-screen
        // overlay opacity and the control panel stay buttery smooth; drop back to
        // 125ms polling when idle for near-zero CPU usage.
        const bool animatingIcon =
            (g_animDisplayBrightnessNorm >= 0.0 &&
             (std::fabs(BrightnessRangePercent() / 100.0 - g_animDisplayBrightnessNorm) >= 0.0008 ||
              std::fabs(g_springBrightnessVel) >= 0.004)) ||
            (g_animDisplayTempNorm >= 0.0 &&
             (std::fabs(CurrentTemperaturePercent() / 100.0 - g_animDisplayTempNorm) >= 0.0008 ||
              std::fabs(g_springTempVel) >= 0.004));
        const DWORD waitTimeout = (g_panelAnimating || animatingIcon) ? 8 : kPollIntervalMs;
        DWORD waitResult = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE,
                                                     waitTimeout, QS_ALLINPUT);
        if (waitResult == WAIT_OBJECT_0) {
            break;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            MSG message{};
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_QUIT) {
                    keepRunning = false;
                    break;
                }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        } else if (waitResult == WAIT_FAILED) {
            Wh_Log(L"MsgWaitForMultipleObjects failed: %lu", GetLastError());
            break;
        }

        if (keepRunning) {
            EnsureTaskbarScrollHooks();
            UpdateOverlay(hwnd, &visible, &appliedAlpha, &appliedColor, &lastRect, &haveRect, &lastDimTaskbar);
            SynchronizeControlCenterPanel();
            MaintainPanelVisibility();
        }
    }

    ReleasePanelSurfaceCache();

    UninstallTaskbarScrollHooks();

    UnregisterConfiguredHotkeys(hwnd);

    if (g_panelMouseHook) {
        UnhookWindowsHookEx(g_panelMouseHook);
        g_panelMouseHook = nullptr;
    }

    HWND panelToDestroy = g_panelWindow.exchange(nullptr);
    if (panelToDestroy) {
        ShowWindow(panelToDestroy, SW_HIDE);
        DestroyWindow(panelToDestroy);
        UnregisterClassW(kPanelContentWindowClassName, instance);
    }
    if (g_panelBackdropWindow) {
        ShowWindow(g_panelBackdropWindow, SW_HIDE);
        DestroyWindow(g_panelBackdropWindow);
        g_panelBackdropWindow = nullptr;
    }
    if (backdropClassAtom) {
        UnregisterClassW(kPanelBackdropWindowClassName, instance);
        backdropClassAtom = 0;
        g_panelBackdropClassAtom = 0;
    }
    g_panelAcrylicAvailable = false;
    g_overlayWindow.store(nullptr);
    ShowWindow(hwnd, SW_HIDE);
    DestroyWindow(hwnd);
    if (registeredClass) {
        UnregisterClassW(kWindowClassName, instance);
    }

    if (comInitialized) {
        CoUninitialize();
    }

    Wh_Log(L"Dimmer overlay stopped.");
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    // Keep the inline Windhawk API pointer materialized for the linker export.
#if !defined(WH_EDITING) && (defined(__clang__) || defined(__GNUC__))
    // The runtime build gets InternalWhModPtr from Windhawk's internal API
    // header. WH_EDITING intentionally hides that declaration from clangd.
    __asm__ __volatile__("" : : "r"(&InternalWhModPtr) : "memory");
#endif

    OutputDebugStringW(L"[DimmerWH] Wh_ModInit entered\r\n");
    Wh_Log(L"Wh_ModInit entered in Explorer process %lu", GetCurrentProcessId());

    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) || sessionId == 0) {
        OutputDebugStringW(L"[DimmerWH] Not in an interactive session; skipping\r\n");
        return FALSE;
    }

    Wh_Log(L"Interactive session %lu confirmed", sessionId);

    // Windhawk can have several helper processes. Only one should own the overlay.
    SetLastError(ERROR_SUCCESS);
    g_instanceMutex = CreateMutexW(nullptr, FALSE,
        L"Local\\WindhawkDimmerOverlayExclusions_3D872A1E");
    if (!g_instanceMutex) {
        OutputDebugStringW(L"[DimmerWH] CreateMutexW failed\r\n");
        return FALSE;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        OutputDebugStringW(L"[DimmerWH] Another overlay instance already exists; skipping\r\n");
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        OutputDebugStringW(L"[DimmerWH] CreateEventW failed\r\n");
        Wh_Log(L"CreateEventW failed: %lu", GetLastError());
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, OverlayThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        OutputDebugStringW(L"[DimmerWH] CreateThread failed\r\n");
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    OutputDebugStringW(L"[DimmerWH] Overlay worker thread created\r\n");
    Wh_Log(L"Overlay worker thread created successfully");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    // The worker polls the settings snapshot; the next poll applies any changes.
}

void Wh_ModUninit() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_workerThread) {
        // The worker uses only a short timed wait and does not wait on this thread.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }


    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_instanceMutex) {
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
    }
    OutputDebugStringW(L"[DimmerWH] Wh_ModUninit complete\r\n");
}

