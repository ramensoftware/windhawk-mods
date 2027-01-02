// ==WindhawkMod==
// @id              lumabar
// @name            LumaBar
// @description     Desktop dimming & color-temperature overlay with taskbar-scroll volume/brightness control and a FrostyGlass floating control panel.
// @version         1.8.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         explorer.exe
// @compilerOptions -Wl,--export-all-symbols -lcomctl32 -luser32 -lgdi32 -ldwmapi -lole32 -ldxva2
// @license         BSD-3-Clause
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# LumaBar

A lightweight desktop dimming and color-temperature overlay for Windows with native
taskbar-scroll system volume and Ctrl+scroll brightness control, plus a FrostyGlass
floating control panel aligned to the Windows 11 volume flyout.

## Features

- **Software dimming or hardware brightness (DDC/CI):**
  - **Overlay mode** (default): adjustable black-overlay opacity from 0% to 95%
    (simulated brightness 5%–100%) for monitors without hardware brightness control.
  - **Hardware mode:** controls real monitor brightness via Windows DDC/CI
    (`SetMonitorBrightness`) with throttled updates so dragging and scrolling stay smooth.
- **Color-temperature tint:** configurable Kelvin range (default 4500–6000 K) with
  one-click flame toggle or configurable reset shortcut to turn tint Off/On.
- **Taskbar-scroll volume control:** scroll over the primary or secondary taskbar
  to adjust system volume and display the native Windows 11 volume slider flyout
  (uses `InputSite` `WM_POINTERWHEEL` on Windows 11 and taskbar subclassing for
  `WM_MOUSEWHEEL`, matching `taskbar-volume-control`).
- **Taskbar Ctrl+scroll brightness:** hold **Ctrl** and scroll over the taskbar
  to adjust brightness and show a compact brightness-only OSD.
- **FrostyGlass floating flyout:**
  - Permanently positioned centered above the taskbar (12 px gap), matching the
    native Windows 11 volume flyout, with automatic DPI scaling.
  - Automatically follows **Windows Light/Dark theme** and **Windows accent color**,
    with monochrome white (dark mode) / charcoal (light mode) procedural vector icons.
  - Interactive Fluent-style hover/drag thumb, click-to-toggle flame icon, and direct
    mouse-wheel scrolling over either slider row.
  - Velocity-driven damped spring physics with smooth rotation/sway icon animations.
  - Automatically hides the panel when scrolling volume so flyouts never overlap.
- **Fullscreen & taskbar-widget friendly:**
  - `Dim taskbar` is OFF by default so the overlay trims around the taskbar and never
    covers or triggers hiding in taskbar widgets (such as battery indicators).
  - Automatically raises back above borderless/fullscreen games (e.g. Genshin Impact)
    when they take focus, and expands across the full virtual screen while fullscreen.
- **Configurable global shortcuts** (defaults):
  - **Ctrl+Alt+Up** / **Ctrl+Alt+Down**: brighter / darker (5-point steps, shows brightness-only OSD).
  - **Ctrl+Alt+End** / **Ctrl+Alt+F11**: toggle display effects / fallback toggle.
  - **Ctrl+Alt+B**: open/close full brightness + warmth panel (or expand from brightness-only OSD).
  - **Ctrl+Alt+Home**: reset color temperature to Off (Default).
- **App exclusions:** exclude apps by exact executable path (dimming hides only while
  an excluded app is foreground).
- **Control Center integration:** optionally opens the panel with Windows Quick Settings
  (`Win+A`) without auto-hiding while Control Center owns it.
- **Startup resilient:** retries taskbar scroll hooking automatically until Explorer
  finishes creating the taskbar and its `InputSite` child window.

## Panel background modes

- **Follow Translucent Windows = ON:** hands off the backdrop host to the separate
  Translucent Windows Windhawk mod.
- **Follow = OFF, Transparent control panel = OFF (default):** uses Windows 11's native
  Desktop Acrylic backdrop with the FrostyGlass gradient border and theme-aware tint.
- **Follow = OFF, Transparent control panel = ON:** no backdrop host is created; draws
  a theme-aware frosted card with an optional soft outer shadow.

## Limitations

- Overlay mode does not reduce monitor backlight power usage.
- DDC/CI hardware mode requires a monitor and graphics driver that expose Monitor
  Configuration API support; updates are throttled for smooth I2C performance.
- Exclusive-fullscreen games, protected video paths, and UAC's secure desktop may
  bypass or appear above the overlay.
- Packaged/UWP apps can report a host process (such as `ApplicationFrameHost.exe`) as
  the foreground process.
- Because Windows does not expose an `APPCOMMAND` to summon its built-in brightness
  flyout, LumaBar renders its own matching FrostyGlass OSD.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Enabled: true
  $name: Enable display effects
  $description: Turns the dimming/tint overlay on or off. Ctrl+Alt+End toggles it temporarily; Ctrl+Alt+F11 is a fallback.
- BrightnessControlMode: overlay
  $name: Brightness control mode
  $description: Choose software overlay dimming (for monitors without hardware brightness control) or actual hardware monitor brightness via DDC/CI (for supported monitors/laptops).
  $options:
    - overlay: Software overlay dimming
    - hardware: Hardware monitor brightness (DDC/CI)
- DimAmount: 35
  $name: Black overlay opacity
  $description: 0 means no dimming; 95 is near-black. Higher values look darker.
  #! $min: 0
  #! $max: 95
  #! $format: slider
- DimTaskbar: false
  $name: Dim taskbar
  $description: When OFF (default), the dimming overlay trims around the taskbar so the taskbar and taskbar widgets (such as battery indicators) remain visible and unaffected. When ON, the overlay also dims the taskbar.
- ExcludedApps: [""]
  $name: Excluded executable paths
  $description: Add one full executable path per list item. Dimming is hidden only while that app is foreground.
- TaskbarScrollVolume: true
  $name: Scroll taskbar to change system volume
  $description: Scroll the mouse wheel over the taskbar to raise or lower Windows system volume and display the native Windows 11 volume slider.
- VolumeScrollStep: 2
  $name: Taskbar volume scroll step (%)
  $description: How much system volume changes per scroll wheel notch.
  #! $min: 1
  #! $max: 10
  #! $format: slider
- TaskbarScrollDimming: true
  $name: Ctrl+Scroll taskbar to change brightness
  $description: Hold Ctrl and scroll the mouse wheel over the taskbar to adjust brightness and show the compact brightness OSD.
- ScrollDimStep: 2
  $name: Brightness scroll step (%)
  $description: How much brightness changes per scroll wheel notch (Ctrl+Scroll over taskbar or scrolling over the panel).
  #! $min: 1
  #! $max: 10
  #! $format: slider
- PanelRevealFromTaskbar: false
  $name: Appear/disappear behind the taskbar
  $description: When enabled, the panel reveals from behind the taskbar and slides back behind it when closing with per-pixel taskbar-edge clipping.
- ShowPanelWithControlCenter: true
  $name: Show panel with Control Center (Win+A)
  $description: Open the panel when Windows Quick Settings opens and close it when Quick Settings closes. While Control Center owns it, auto-hide is paused.
- FollowTranslucentWindowsSettings: false
  $name: Follow Translucent Windows background settings
  $description: When OFF (default), LumaBar uses Windows 11's native Desktop Acrylic backdrop with the FrostyGlass border. Turn ON only if you want the separate Translucent Windows mod to override the panel background.
- TransparentPanel: false
  $name: Transparent control panel (no Acrylic host)
  $description: Used only when Follow Translucent Windows is OFF. Leave OFF (default) for native Desktop Acrylic; turn ON to skip creating the backdrop host and render a frosted card with optional outer shadow.
- PanelShadow: true
  $name: Show outer panel shadow
  $description: Draws a soft floating shadow around the panel when Transparent control panel is enabled.
- PanelAnimation: springGlide
  $name: Panel opening/closing animation
  $options:
    - springGlide: Spring glide (smooth overshoot slide & fade)
    - dissolveRise: Dissolve and rise
    - fadeRise: Fade and rise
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
- IconAnimation: smoothSpring
  $name: Icon & slider motion
  $options:
    - smoothSpring: Smooth spring physics
    - pop: Spring with pop pulse
    - none: Instant change
- IconAnimationDurationMs: 220
  $name: Icon & slider response time (ms)
  #! $min: 100
  #! $max: 600
  #! $format: slider
- BrightnessMinPercent: 5
  $name: Minimum brightness slider value (%)
  $description: Overlay mode cannot go below 5% because the dimming overlay is capped at 95% black.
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
  $description: Global shortcut to reset color temperature to Off (Default). Defaults to Ctrl+Alt+Home.
  #! $format: hotkey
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
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr wchar_t kWindowClassName[] = L"WindhawkDimmerOverlayExclusions_3D872A1E";
constexpr wchar_t kPanelBackdropWindowClassName[] = L"WindhawkDimmerControlPanelBackdrop_3D872A1E";
constexpr wchar_t kPanelContentWindowClassName[] = L"WindhawkDimmerControlPanelContent_3D872A1E";

constexpr double kPi = 3.14159265358979323846;

// Base logical (96 DPI) flyout dimensions matching the native Windows 11 volume OSD.
constexpr int kBasePanelWidth = 208;
constexpr int kBaseSinglePanelHeight = 48;
constexpr int kBaseDualPanelHeight = 84;
constexpr int kBaseShadowPadding = 18;
constexpr int kBaseShadowBlurRadius = 14;
constexpr int kBaseCornerRadius = 10;
constexpr int kBaseTaskbarGap = 12;
constexpr int kBaseSlideOffset = 10;
constexpr int kBaseIconLeft = 10;
constexpr int kBaseIconSize = 24;
constexpr int kBaseSliderLeft = 44;
constexpr int kBaseSliderRightInset = 48;
constexpr int kBaseValueRightInset = 14;

// UI-thread-owned cached DPI and panel surface state.
UINT g_panelDpi = 96;
std::atomic<int> g_panelSurfacePadding{0};
std::atomic<bool> g_panelBrightnessOnlyMode{false};
bool g_panelShadowEnabled = true;
bool g_panelFollowTranslucentWindows = false;
bool g_panelTransparentShadowMode = false;
bool g_panelAcrylicAvailable = false;
bool g_panelBackdropFollowMode = false;
ATOM g_panelBackdropClassAtom = 0;

int ScalePx(int px) {
    return std::max(1, MulDiv(px, static_cast<int>(g_panelDpi), 96));
}

int PanelWidth() { return ScalePx(kBasePanelWidth); }
int PanelHeight() {
    return ScalePx(g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)
                       ? kBaseSinglePanelHeight
                       : kBaseDualPanelHeight);
}
int PanelCornerRadius() { return ScalePx(kBaseCornerRadius); }
int PanelTaskbarGap() { return ScalePx(kBaseTaskbarGap); }
int IconTileLeft() { return ScalePx(kBaseIconLeft); }
int IconTileSize() { return ScalePx(kBaseIconSize); }
int SliderLeft() { return ScalePx(kBaseSliderLeft); }
int SliderRight() { return PanelWidth() - ScalePx(kBaseSliderRightInset); }
int ValueRightEdge() { return PanelWidth() - ScalePx(kBaseValueRightInset); }
int BrightnessRowY() {
    return g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)
        ? PanelHeight() / 2
        : PanelHeight() * 30 / 100;
}
int TemperatureRowY() { return PanelHeight() * 70 / 100; }

int PanelSurfacePadding() { return g_panelSurfacePadding.load(std::memory_order_relaxed); }
int PanelSurfaceWidth() { return PanelWidth() + PanelSurfacePadding() * 2; }
int PanelSurfaceHeight() { return PanelHeight() + PanelSurfacePadding() * 2; }

constexpr UINT kPanelOutsideClickMessage = WM_APP + 0xD21;
constexpr UINT kPanelSettingsChangedMessage = WM_APP + 0xD23;
constexpr UINT kHotkeysChangedMessage = WM_APP + 0xD24;
constexpr UINT kTaskbarWheelMessage = WM_APP + 0xD25;
constexpr UINT_PTR kPanelAnimationTimerId = 0xD20;
constexpr UINT_PTR kIconAnimationTimerId = 0xD22;
constexpr UINT kPanelAnimationIntervalMs = 10;
constexpr UINT kPollIntervalMs = 125;
constexpr ULONGLONG kHardwareBrightnessThrottleMs = 40;
constexpr int kEmergencyHotkeyId = 0xD17;
constexpr int kBrighterHotkeyId = 0xD18;
constexpr int kDarkerHotkeyId = 0xD19;
constexpr int kToggleHotkeyId = 0xD1A;
constexpr int kPanelHotkeyId = 0xD1B;
constexpr int kDefaultTemperatureHotkeyId = 0xD1C;
constexpr int kDimKeyStep = 5;
constexpr int kMaxExcludedApps = 128;

enum class PanelAnimationMode { SpringGlide, DissolveRise, FadeRise, Slide, Fade, None };
enum class IconAnimationMode { SmoothSpring, Pop, None };

struct HotkeySpec {
    UINT modifiers = 0;
    UINT virtualKey = 0;
};

struct Settings {
    bool enabled = true;
    bool hardwareBrightness = false;
    bool dimTaskbar = false;
    bool taskbarScrollVolume = true;
    bool taskbarScrollDimming = true;
    int volumeScrollStep = 2;
    int scrollDimStep = 2;
    int dimAmount = 35;
    std::vector<std::wstring> excludedApps;
    bool panelRevealFromTaskbar = false;
    bool showPanelWithControlCenter = true;
    bool followTranslucentWindowsSettings = false;
    bool transparentPanel = false;
    bool panelShadow = true;
    PanelAnimationMode panelAnimation = PanelAnimationMode::SpringGlide;
    int panelAnimationDurationMs = 320;
    int panelAutoHideMs = 2500;
    IconAnimationMode iconAnimation = IconAnimationMode::SmoothSpring;
    int iconAnimationDurationMs = 220;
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
std::atomic<HWND> g_panelWindow{nullptr};
HWND g_panelBackdropWindow = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;
HANDLE g_instanceMutex = nullptr;
HHOOK g_panelMouseHook = nullptr;

std::atomic<bool> g_manualEnabled{true};
std::atomic<bool> g_hardwareBrightnessMode{false};
std::atomic<bool> g_taskbarScrollVolume{true};
std::atomic<bool> g_taskbarScrollDimming{true};
std::atomic<int> g_volumeScrollStep{2};
std::atomic<int> g_scrollDimStep{2};
std::atomic<int> g_runtimeDimAmount{35};
std::atomic<int> g_configuredDimAmount{-1};
std::atomic<int> g_brightnessMinPercent{5};
std::atomic<int> g_brightnessMaxPercent{100};
std::atomic<int> g_warmthMinKelvin{4500};
std::atomic<int> g_warmthMaxKelvin{6000};
std::atomic<int> g_panelAnimationMode{static_cast<int>(PanelAnimationMode::SpringGlide)};
std::atomic<int> g_panelAnimationDurationMs{320};
std::atomic<int> g_panelAutoHideMs{2500};
std::atomic<int> g_iconAnimationMode{static_cast<int>(IconAnimationMode::SmoothSpring)};
std::atomic<int> g_iconAnimationDurationMs{220};
// 0 means Default/Off (no tint).
std::atomic<int> g_runtimeTemperatureK{0};
std::atomic<int> g_lastNonDefaultTemperatureK{5000};
std::atomic<DWORD> g_overlayColor{RGB(0, 0, 0)};
std::atomic<ULONGLONG> g_lastPanelInteraction{0};
std::atomic<bool> g_unloading{false};

// Pending throttled DDC/CI brightness update (-1 = none pending).
std::atomic<int> g_pendingHwBrightness{-1};
ULONGLONG g_lastHwBrightnessApply = 0;
bool g_loggedDdcCiUnsupported = false;

// UI-thread wheel accumulators.
int g_volumeWheelAccum = 0;
int g_dimWheelAccum = 0;
int g_panelWheelAccum = 0;

// UI-thread interaction & hover state.
bool g_draggingBrightness = false;
bool g_draggingTemperature = false;
bool g_trackingMouseLeave = false;
bool g_hoverBrightnessRow = false;
bool g_hoverTemperatureRow = false;
bool g_hoverFlameIcon = false;

// UI-thread panel animation state.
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
ULONGLONG g_panelAnimationStart = 0;
int g_panelAnimationAlpha = 255;
int g_panelAnimationStartAlpha = 255;

// UI-thread Control Center link state.
bool g_controlCenterOpen = false;
bool g_panelControlCenterManaged = false;
bool g_panelSuppressedForControlCenter = false;
bool g_panelCloseWhenControlCenterCloses = false;
bool g_loggedBehindTaskbarFallback = false;

// UI-thread damped spring animation state.
int g_lastBrightnessPercentForAnim = -1;
int g_lastTemperaturePercentForAnim = -1;
bool g_lastTemperatureActiveForAnim = false;
double g_animDisplayBrightnessNorm = -1.0;
double g_animDisplayTempNorm = -1.0;
double g_springBrightnessVel = 0.0;
double g_springTempVel = 0.0;
double g_brightnessThumbAnim = 0.0;
double g_brightnessThumbVel = 0.0;
double g_tempThumbAnim = 0.0;
double g_tempThumbVel = 0.0;
double g_flameHoverAnim = 0.0;
double g_flameHoverVel = 0.0;
ULONGLONG g_lastSpringTick = 0;

// Cached theme / accent values (refreshed on paint and WM_SETTINGCHANGE/WM_DWMCOLORIZATIONCOLORCHANGED).
bool g_cachedLightTheme = false;
COLORREF g_cachedAccentColor = RGB(55, 216, 144);
ULONGLONG g_lastThemeCacheTick = 0;

// Persistent GDI resources (reused across frames for zero-allocation smoothness).
HDC g_panelCacheMemDc = nullptr;
HBITMAP g_panelCacheBitmap = nullptr;
HGDIOBJ g_panelCacheOldBitmap = nullptr;
DWORD* g_panelCachePixels = nullptr;
int g_panelCacheWidth = 0;
int g_panelCacheHeight = 0;
HFONT g_panelCacheFont = nullptr;
UINT g_panelCacheFontDpi = 0;

// Cached Core Audio device enumerator (worker thread only).
IMMDeviceEnumerator* g_deviceEnumerator = nullptr;

// Inline Core Audio GUIDs (same technique as m417z's taskbar-volume-control)
// so MinGW toolchains never fail on __uuidof mismatches.
constexpr GUID kXIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
constexpr GUID kXIID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
constexpr GUID kXIID_IAudioEndpointVolume = {
    0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};

UINT g_shellHookMsg = RegisterWindowMessageW(L"SHELLHOOK");

struct ScopedCom {
    bool initialized = false;
    ScopedCom() {
        const HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        initialized = SUCCEEDED(hr);
    }
    ~ScopedCom() {
        if (initialized) {
            CoUninitialize();
        }
    }
    ScopedCom(const ScopedCom&) = delete;
    ScopedCom& operator=(const ScopedCom&) = delete;
};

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

// Forward declarations.
Settings GetSettingsSnapshot();
bool GetVirtualScreenRect(RECT* rect);
void ClampPanelPositionToVirtualScreen(int* x, int* y);
void CalculatePanelPosition(int* outX, int* outY);
void CalculatePanelHiddenPosition(const Settings& settings, int targetX, int targetY,
                                  int* hiddenX, int* hiddenY);
void SetPanelWindowsPosition(int x, int y, UINT flags, bool updateTarget = true);
void ApplyPanelWindowZOrder(bool behindTaskbar);
void BeginPanelHideAnimation(HWND hwnd);
void StartPanelAnimation(HWND hwnd, bool hide);
void ShowBrightnessOnlyPanel();
void ToggleControlPanel();
bool ApplyPanelAcrylicBackdrop(HWND hwnd);
void ApplyPanelRegions();
void AdjustRuntimeDimAmount(int delta);
void ReleasePanelSurfaceCache();

UINT QueryTaskbarDpi() {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static GetDpiForWindow_t pGetDpiForWindow = []() -> GetDpiForWindow_t {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetDpiForWindow_t>(
                            GetProcAddress(user32, "GetDpiForWindow"))
                      : nullptr;
    }();
    if (pGetDpiForWindow) {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (taskbar) {
            const UINT dpi = pGetDpiForWindow(taskbar);
            if (dpi >= 72 && dpi <= 480) return dpi;
        }
    }
    HDC dc = GetDC(nullptr);
    if (dc) {
        const int dpi = GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(nullptr, dc);
        if (dpi >= 72 && dpi <= 480) return static_cast<UINT>(dpi);
    }
    return 96;
}

void RefreshThemeCache(bool force = false) {
    const ULONGLONG now = GetTickCount64();
    if (!force && g_lastThemeCacheTick && now - g_lastThemeCacheTick < 2000) return;
    g_lastThemeCacheTick = now;

    DWORD lightValue = 0;
    DWORD lightSize = sizeof(lightValue);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD,
                     nullptr, &lightValue, &lightSize) == ERROR_SUCCESS) {
        g_cachedLightTheme = (lightValue != 0);
    } else {
        g_cachedLightTheme = false;
    }

    DWORD accentValue = 0;
    DWORD accentSize = sizeof(accentValue);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"SOFTWARE\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD,
                     nullptr, &accentValue, &accentSize) == ERROR_SUCCESS) {
        // AccentColor is stored as ABGR (0xAABBGGRR).
        g_cachedAccentColor = RGB(accentValue & 0xFFu,
                                  (accentValue >> 8) & 0xFFu,
                                  (accentValue >> 16) & 0xFFu);
    } else {
        DWORD argb = 0;
        BOOL opaque = FALSE;
        if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
            g_cachedAccentColor = RGB((argb >> 16) & 0xFFu,
                                      (argb >> 8) & 0xFFu,
                                      argb & 0xFFu);
        }
    }
}

bool IsSystemLightTheme() {
    RefreshThemeCache(false);
    return g_cachedLightTheme;
}

COLORREF GetWindowsAccentColor() {
    RefreshThemeCache(false);
    return g_cachedAccentColor;
}

std::wstring Trim(std::wstring value) {
    size_t first = 0;
    while (first < value.size() && iswspace(value[first])) ++first;
    size_t last = value.size();
    while (last > first && iswspace(value[last - 1])) --last;
    return value.substr(first, last - first);
}

std::wstring ExpandEnvironment(std::wstring value) {
    if (value.empty()) return value;
    DWORD needed = ExpandEnvironmentStringsW(value.c_str(), nullptr, 0);
    if (needed == 0 || needed > 32768) return value;
    std::vector<wchar_t> buffer(needed);
    DWORD written = ExpandEnvironmentStringsW(value.c_str(), buffer.data(), needed);
    if (written == 0 || written > needed) return value;
    return std::wstring(buffer.data());
}

std::wstring NormalizePath(std::wstring path) {
    path = Trim(std::move(path));
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"') {
        path = path.substr(1, path.size() - 2);
    }
    path = Trim(std::move(path));
    if (path.empty()) return path;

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
    if (v == L"pop") return IconAnimationMode::Pop;
    if (v == L"none") return IconAnimationMode::None;
    // Map legacy "matchAppear" / "crossFade" cleanly to SmoothSpring.
    return IconAnimationMode::SmoothSpring;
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

bool ShouldUseTransparentShadowPanel(const Settings& settings) {
    return settings.transparentPanel && !settings.followTranslucentWindowsSettings;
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

void ApplyPanelRegions() {
    HWND panelWindow = g_panelWindow.load();
    const int w = PanelWidth();
    const int h = PanelHeight();
    const int diam = PanelCornerRadius() * 2;
    if (panelWindow && IsWindow(panelWindow)) {
        const int sw = PanelSurfaceWidth();
        const int sh = PanelSurfaceHeight();
        // In transparent-shadow mode, keep the full padded rect so the soft outer
        // shadow isn't clipped; per-pixel SDF alpha draws the crisp rounded card.
        HRGN region = g_panelTransparentShadowMode
            ? CreateRectRgn(0, 0, sw, sh)
            : CreateRoundRectRgn(0, 0, sw + 1, sh + 1, diam, diam);
        if (region && !SetWindowRgn(panelWindow, region, TRUE)) {
            DeleteObject(region);
        }
    }
    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
        HRGN bRegion = CreateRoundRectRgn(0, 0, w + 1, h + 1, diam, diam);
        if (bRegion && !SetWindowRgn(g_panelBackdropWindow, bRegion, TRUE)) {
            DeleteObject(bRegion);
        }
    }
}

void LoadSettings() {
    Settings updated;
    updated.enabled = Wh_GetIntSetting(L"Enabled") != 0;
    updated.hardwareBrightness =
        LowerSetting(ReadStringSetting(L"BrightnessControlMode", L"overlay")) == L"hardware";
    updated.dimTaskbar = Wh_GetIntSetting(L"DimTaskbar") != 0;
    updated.dimAmount = std::max(0, std::min(95, Wh_GetIntSetting(L"DimAmount")));

    updated.taskbarScrollVolume = Wh_GetIntSetting(L"TaskbarScrollVolume") != 0;
    updated.taskbarScrollDimming = Wh_GetIntSetting(L"TaskbarScrollDimming") != 0;
    int loadedVolStep = Wh_GetIntSetting(L"VolumeScrollStep");
    if (loadedVolStep <= 0) loadedVolStep = 2;
    updated.volumeScrollStep = std::max(1, std::min(10, loadedVolStep));
    int loadedDimStep = Wh_GetIntSetting(L"ScrollDimStep");
    if (loadedDimStep <= 0) loadedDimStep = 2;
    updated.scrollDimStep = std::max(1, std::min(10, loadedDimStep));

    updated.panelRevealFromTaskbar = Wh_GetIntSetting(L"PanelRevealFromTaskbar") != 0;
    updated.showPanelWithControlCenter = Wh_GetIntSetting(L"ShowPanelWithControlCenter") != 0;
    updated.followTranslucentWindowsSettings = Wh_GetIntSetting(L"FollowTranslucentWindowsSettings") != 0;
    updated.transparentPanel = Wh_GetIntSetting(L"TransparentPanel") != 0;
    updated.panelShadow = Wh_GetIntSetting(L"PanelShadow") != 0;
    updated.panelAnimation = ParsePanelAnimation(
        ReadStringSetting(L"PanelAnimation", L"springGlide"));
    updated.panelAnimationDurationMs = Wh_GetIntSetting(L"PanelAnimationDurationMs");
    if (updated.panelAnimationDurationMs <= 0) updated.panelAnimationDurationMs = 320;
    updated.panelAnimationDurationMs = std::max(100, std::min(1000, updated.panelAnimationDurationMs));
    updated.panelAutoHideMs = Wh_GetIntSetting(L"PanelAutoHideMs");
    if (updated.panelAutoHideMs <= 0) updated.panelAutoHideMs = 2500;
    updated.panelAutoHideMs = std::max(500, std::min(15000, updated.panelAutoHideMs));
    updated.iconAnimation = ParseIconAnimation(
        ReadStringSetting(L"IconAnimation", L"smoothSpring"));
    updated.iconAnimationDurationMs = Wh_GetIntSetting(L"IconAnimationDurationMs");
    if (updated.iconAnimationDurationMs <= 0) updated.iconAnimationDurationMs = 220;
    updated.iconAnimationDurationMs = std::max(100, std::min(600, updated.iconAnimationDurationMs));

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

    const int loadedEnabled = updated.enabled ? 1 : 0;
    const int loadedDimAmount = updated.dimAmount;
    const int loadedExclusionCount = static_cast<int>(updated.excludedApps.size());

    const int previousConfiguredAmount = g_configuredDimAmount.exchange(loadedDimAmount);
    if (previousConfiguredAmount < 0 || previousConfiguredAmount != loadedDimAmount) {
        g_runtimeDimAmount.store(loadedDimAmount);
    }

    g_hardwareBrightnessMode.store(updated.hardwareBrightness);
    g_taskbarScrollVolume.store(updated.taskbarScrollVolume);
    g_taskbarScrollDimming.store(updated.taskbarScrollDimming);
    g_volumeScrollStep.store(updated.volumeScrollStep);
    g_scrollDimStep.store(updated.scrollDimStep);
    g_brightnessMinPercent.store(updated.brightnessMinPercent);
    g_brightnessMaxPercent.store(updated.brightnessMaxPercent);
    g_warmthMinKelvin.store(updated.warmthMinKelvin);
    g_warmthMaxKelvin.store(updated.warmthMaxKelvin);
    g_panelAnimationMode.store(static_cast<int>(updated.panelAnimation));
    g_panelAnimationDurationMs.store(updated.panelAnimationDurationMs);
    g_panelAutoHideMs.store(updated.panelAutoHideMs);
    g_iconAnimationMode.store(static_cast<int>(updated.iconAnimation));
    g_iconAnimationDurationMs.store(updated.iconAnimationDurationMs);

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
    Wh_Log(L"[LumaBar] Settings loaded: enabled=%d dimAmount=%d hardware=%d exclusions=%d pid=%lu",
           loadedEnabled, loadedDimAmount, g_hardwareBrightnessMode.load() ? 1 : 0,
           loadedExclusionCount, GetCurrentProcessId());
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
    *outColor = RGB(channel(GetRValue(tintColor)),
                    channel(GetGValue(tintColor)),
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
    const int minValue = g_warmthMinKelvin.load();
    const int maxValue = std::max(minValue + 1, g_warmthMaxKelvin.load());
    const int temperature = CurrentTemperatureSliderValue();
    return std::max(0, std::min(100,
        ((temperature - minValue) * 100 + (maxValue - minValue) / 2) /
        (maxValue - minValue)));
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

// ---------- Vector SDF drawing & spring animation ----------

double RoundedRectSignedDistance(double x, double y, double width,
                                 double height, double radius) {
    const double dx = std::fabs(x - width * 0.5) - (width * 0.5 - radius);
    const double dy = std::fabs(y - height * 0.5) - (height * 0.5 - radius);
    const double outsideX = std::max(0.0, dx);
    const double outsideY = std::max(0.0, dy);
    return std::sqrt(outsideX * outsideX + outsideY * outsideY) +
           std::min(std::max(dx, dy), 0.0) - radius;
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

double SdfFlame(double fx, double fy, double halfWidth, double bottomY, double topY, double sway) {
    const double height = std::max(0.5, bottomY - topY);
    const double v = std::max(0.0, std::min(1.0, (bottomY - fy) / height));
    const double centerShift = sway * v * v * (1.2 - 0.35 * v);
    const double localX = fx - centerShift;
    const double widthProfile = std::sin(kPi * std::pow(v, 0.72));
    const double targetHalfW = halfWidth * widthProfile * (1.0 - 0.15 * v);
    const double radial = std::fabs(localX) - targetHalfW;
    const double capBelow = fy - bottomY;
    const double capAbove = topY - fy;
    const double vert = std::max(capBelow, capAbove);
    if (radial > 0.0 && vert > 0.0) {
        return std::sqrt(radial * radial + vert * vert);
    }
    return std::max(radial, vert);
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

void StepDampedSpring(double* pos, double* vel, double target, double dt,
                      double omega, double zeta) {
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

bool AreSpringsAnimating() {
    if (static_cast<IconAnimationMode>(g_iconAnimationMode.load()) == IconAnimationMode::None) {
        return false;
    }
    const double bTarget = std::max(0.0, std::min(1.0, BrightnessRangePercent() / 100.0));
    const double tTarget = std::max(0.0, std::min(1.0, CurrentTemperaturePercent() / 100.0));
    const double bThumbTarget = (g_hoverBrightnessRow || g_draggingBrightness) ? 1.0 : 0.0;
    const double tThumbTarget = (g_hoverTemperatureRow || g_draggingTemperature) ? 1.0 : 0.0;
    const double flameHoverTarget = g_hoverFlameIcon ? 1.0 : 0.0;

    auto active = [](double cur, double tgt, double vel) {
        return std::fabs(tgt - cur) >= 0.001 || std::fabs(vel) >= 0.005;
    };
    return (g_animDisplayBrightnessNorm >= 0.0 && active(g_animDisplayBrightnessNorm, bTarget, g_springBrightnessVel)) ||
           (g_animDisplayTempNorm >= 0.0 && active(g_animDisplayTempNorm, tTarget, g_springTempVel)) ||
           active(g_brightnessThumbAnim, bThumbTarget, g_brightnessThumbVel) ||
           active(g_tempThumbAnim, tThumbTarget, g_tempThumbVel) ||
           active(g_flameHoverAnim, flameHoverTarget, g_flameHoverVel);
}

void KickIconAnimationTimer() {
    HWND panelWindow = g_panelWindow.load();
    if (!panelWindow || !IsWindow(panelWindow)) return;
    if (static_cast<IconAnimationMode>(g_iconAnimationMode.load()) == IconAnimationMode::None) {
        InvalidateRect(panelWindow, nullptr, FALSE);
        return;
    }
    if (IsWindowVisible(panelWindow) && !g_panelHiding) {
        SetTimer(panelWindow, kIconAnimationTimerId, kPanelAnimationIntervalMs, nullptr);
    }
}

void StepAllPanelSprings() {
    const ULONGLONG now = GetTickCount64();
    const IconAnimationMode mode = static_cast<IconAnimationMode>(g_iconAnimationMode.load());
    const int duration = std::max(100, g_iconAnimationDurationMs.load());
    const double bTarget = std::max(0.0, std::min(1.0, BrightnessRangePercent() / 100.0));
    const double tTarget = std::max(0.0, std::min(1.0, CurrentTemperaturePercent() / 100.0));
    const bool tempActive = g_runtimeTemperatureK.load() != 0;
    const double bThumbTarget = (g_hoverBrightnessRow || g_draggingBrightness) ? 1.0 : 0.0;
    const double tThumbTarget = (g_hoverTemperatureRow || g_draggingTemperature) ? 1.0 : 0.0;
    const double flameHoverTarget = g_hoverFlameIcon ? 1.0 : 0.0;

    if (mode == IconAnimationMode::None || g_animDisplayBrightnessNorm < 0.0 || g_animDisplayTempNorm < 0.0) {
        g_animDisplayBrightnessNorm = bTarget;
        g_animDisplayTempNorm = tTarget;
        g_springBrightnessVel = 0.0;
        g_springTempVel = 0.0;
        g_brightnessThumbAnim = bThumbTarget;
        g_brightnessThumbVel = 0.0;
        g_tempThumbAnim = tThumbTarget;
        g_tempThumbVel = 0.0;
        g_flameHoverAnim = flameHoverTarget;
        g_flameHoverVel = 0.0;
        g_lastSpringTick = now;
    } else {
        const double dt = g_lastSpringTick
            ? std::max(0.001, std::min(0.05, static_cast<double>(now - g_lastSpringTick) / 1000.0))
            : 0.012;
        g_lastSpringTick = now;

        const double baseOmega = 4.2 / (static_cast<double>(duration) / 1000.0);
        StepDampedSpring(&g_animDisplayBrightnessNorm, &g_springBrightnessVel, bTarget, dt,
                         g_draggingBrightness ? baseOmega * 1.9 : baseOmega,
                         g_draggingBrightness ? 0.96 : 0.78);
        StepDampedSpring(&g_animDisplayTempNorm, &g_springTempVel, tTarget, dt,
                         g_draggingTemperature ? baseOmega * 1.9 : baseOmega,
                         g_draggingTemperature ? 0.96 : 0.78);
        // Snappy Fluent hover thumb & flame highlight springs.
        StepDampedSpring(&g_brightnessThumbAnim, &g_brightnessThumbVel, bThumbTarget, dt, 26.0, 0.80);
        StepDampedSpring(&g_tempThumbAnim, &g_tempThumbVel, tThumbTarget, dt, 26.0, 0.80);
        StepDampedSpring(&g_flameHoverAnim, &g_flameHoverVel, flameHoverTarget, dt, 28.0, 0.85);
    }

    const int bPct = BrightnessRangePercent();
    const int tPct = CurrentTemperaturePercent();
    bool changed = false;
    if (bPct != g_lastBrightnessPercentForAnim) {
        g_lastBrightnessPercentForAnim = bPct;
        changed = true;
    }
    if (tPct != g_lastTemperaturePercentForAnim || tempActive != g_lastTemperatureActiveForAnim) {
        g_lastTemperaturePercentForAnim = tPct;
        g_lastTemperatureActiveForAnim = tempActive;
        changed = true;
    }
    if (changed) KickIconAnimationTimer();
}

COLORREF GetPanelIconColor(bool lightTheme) {
    return lightTheme ? RGB(26, 26, 28) : RGB(255, 255, 255);
}

COLORREF GetPanelValueColor(bool lightTheme, bool isTempOff) {
    if (isTempOff) {
        return lightTheme ? RGB(106, 106, 114) : RGB(172, 174, 180);
    }
    return lightTheme ? RGB(26, 26, 28) : RGB(246, 248, 250);
}

void DrawSunIcon(DWORD* pixels, int cx, int cy, bool lightTheme) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const double dpiScale = static_cast<double>(g_panelDpi) / 96.0;
    const IconAnimationMode mode = static_cast<IconAnimationMode>(g_iconAnimationMode.load());
    const double animNorm = std::max(0.0, std::min(1.0, g_animDisplayBrightnessNorm));
    const double velMag = std::min(1.0, std::fabs(g_springBrightnessVel) * 0.55);
    const double pulse = (mode == IconAnimationMode::Pop ? 0.16 : 0.08) * velMag;
    const double scale = (1.0 + pulse) * dpiScale;

    // Balanced monochrome vector sun matching Windows 11's speaker icon optical weight.
    const double coreRadius = (2.75 + 0.70 * animNorm) * scale;
    const double rayInner = coreRadius + 1.55 * dpiScale;
    const double rayHalfWidth = 0.62 * dpiScale;
    const double velSpin = std::max(-0.35, std::min(0.35, -g_springBrightnessVel * 0.14));
    const double baseAngle = animNorm * (kPi / 3.0) + velSpin;
    const double rayGrow = std::max(0.0, (animNorm - 0.04) / 0.96);
    const COLORREF color = GetPanelIconColor(lightTheme);
    const int radiusPx = static_cast<int>(std::ceil(10.5 * dpiScale));

    for (int dy = -radiusPx; dy <= radiusPx; ++dy) {
        const int py = cy + dy;
        if (py < 0 || py >= surfaceHeight) continue;
        for (int dx = -radiusPx; dx <= radiusPx; ++dx) {
            const int px = cx + dx;
            if (px < 0 || px >= surfaceWidth) continue;
            const double fx = static_cast<double>(dx);
            const double fy = static_cast<double>(dy);
            const double rad = std::sqrt(fx * fx + fy * fy);

            // Subtle crisp ambient halo at high brightness.
            if (animNorm > 0.35 && !lightTheme) {
                const double glowRange = (7.2 + 2.2 * animNorm) * dpiScale;
                if (rad < glowRange) {
                    const double gt = 1.0 - rad / glowRange;
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py,
                                     color, gt * gt * 0.10 * animNorm);
                }
            }

            double bestDist = rad - coreRadius;
            for (int r = 0; r < 8; ++r) {
                const bool cardinal = (r % 2 == 0);
                const double lenFactor = cardinal ? 1.0 : (0.68 + 0.22 * rayGrow);
                const double rayLength = (0.30 + 2.75 * rayGrow) * lenFactor * scale;
                const double angle = baseAngle + r * (kPi / 4.0);
                const double ca = std::cos(angle);
                const double sa = std::sin(angle);
                const double d = SdfCapsule(fx, fy,
                                            ca * rayInner, sa * rayInner,
                                            ca * (rayInner + rayLength), sa * (rayInner + rayLength),
                                            rayHalfWidth);
                if (d < bestDist) bestDist = d;
            }
            const double coverage = std::max(0.0, std::min(1.0, 0.5 - bestDist));
            if (coverage > 0.002) {
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, color, coverage);
            }
        }
    }
}

void DrawFlameIcon(DWORD* pixels, int cx, int cy, bool lightTheme) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const double dpiScale = static_cast<double>(g_panelDpi) / 96.0;
    const IconAnimationMode mode = static_cast<IconAnimationMode>(g_iconAnimationMode.load());
    const bool active = g_runtimeTemperatureK.load() != 0;
    const double animNorm = std::max(0.0, std::min(1.0, g_animDisplayTempNorm));
    const double warmth = 1.0 - animNorm;
    const double velMag = std::min(1.0, std::fabs(g_springTempVel) * 0.55);
    const double transWave = (mode != IconAnimationMode::None) ? velMag : 0.0;
    const double pulse = (mode == IconAnimationMode::Pop ? 0.16 : 0.08) * transWave;
    const double sway = (1.10 + std::max(-1.6, std::min(1.6, g_springTempVel * 0.55))) * dpiScale;

    const double baseWidth = (4.15 + 1.15 * warmth) * (1.0 + pulse * 0.6) * dpiScale;
    const double bottomY = 6.2 * dpiScale;
    const double topY = bottomY - (10.8 + 2.4 * warmth) * (1.0 + pulse) * dpiScale;
    const double stroke = 0.68 * dpiScale;
    const COLORREF color = GetPanelIconColor(lightTheme);
    const int radiusPx = static_cast<int>(std::ceil(11.0 * dpiScale));

    // Subtle circular hover pill so users discover click-to-toggle warmth.
    if (g_flameHoverAnim > 0.01) {
        const COLORREF hoverColor = lightTheme ? RGB(0, 0, 0) : RGB(255, 255, 255);
        const double hoverR = 11.0 * dpiScale;
        const double hoverAlpha = (lightTheme ? 0.08 : 0.12) * g_flameHoverAnim;
        for (int dy = -radiusPx; dy <= radiusPx; ++dy) {
            for (int dx = -radiusPx; dx <= radiusPx; ++dx) {
                const double d = std::sqrt(static_cast<double>(dx * dx + dy * dy)) - hoverR;
                const double cov = std::max(0.0, std::min(1.0, 0.5 - d));
                if (cov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, cx + dx, cy + dy,
                                     hoverColor, cov * hoverAlpha);
                }
            }
        }
    }

    for (int dy = -radiusPx; dy <= radiusPx; ++dy) {
        const int py = cy + dy;
        if (py < 0 || py >= surfaceHeight) continue;
        for (int dx = -radiusPx; dx <= radiusPx; ++dx) {
            const int px = cx + dx;
            if (px < 0 || px >= surfaceWidth) continue;
            const double fx = static_cast<double>(dx);
            const double fy = static_cast<double>(dy);

            const double outerDist = SdfFlame(fx, fy, baseWidth, bottomY, topY, sway);
            if (!active) {
                // Clean minimalist hollow outline flame when warmth tint is Off.
                const double outlineDist = std::fabs(outerDist + stroke * 0.5) - stroke;
                const double cov = std::max(0.0, std::min(1.0, 0.5 - outlineDist)) * 0.72;
                if (cov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, color, cov);
                }
            } else {
                // Crisp solid flame with a sleek negative-space inner core cutout when Active.
                if (!lightTheme) {
                    const double dist = std::sqrt(fx * fx + (fy - dpiScale) * (fy - dpiScale)) / (9.0 * dpiScale);
                    if (dist < 1.0) {
                        const double aura = (1.0 - dist) * (1.0 - dist) * (0.07 + 0.09 * warmth);
                        BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, color, aura);
                    }
                }
                const double innerW = baseWidth * 0.44;
                const double innerBottom = bottomY - 1.15 * dpiScale;
                const double innerTop = innerBottom - (bottomY - topY) * 0.46;
                const double innerDist = SdfFlame(fx, fy, innerW, innerBottom, innerTop, sway * 0.42);
                const double outerCov = std::max(0.0, std::min(1.0, 0.5 - outerDist));
                const double innerCov = std::max(0.0, std::min(1.0, 0.5 - innerDist));
                const double cov = outerCov * (1.0 - innerCov * 0.62);
                if (cov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, color, cov);
                }
            }
        }
    }
}

void DrawSliderTrack(DWORD* pixels, int y, double fraction, double thumbAnim,
                     bool activeFill, bool lightTheme) {
    if (!pixels) return;
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const int padding = PanelSurfacePadding();
    const double dpiScale = static_cast<double>(g_panelDpi) / 96.0;
    const double left = static_cast<double>(SliderLeft() + padding);
    const double right = static_cast<double>(SliderRight() + padding);
    const double cy = static_cast<double>(y + padding);
    const double halfH = 2.0 * dpiScale; // crisp Windows 11 4 DIP rail

    fraction = std::max(0.0, std::min(1.0, fraction));
    const double fillRight = left + fraction * (right - left);

    const COLORREF trackColor = lightTheme ? RGB(158, 160, 168) : RGB(130, 130, 134);
    const COLORREF fillColor = activeFill
        ? GetWindowsAccentColor()
        : (lightTheme ? RGB(126, 128, 136) : RGB(170, 172, 178));
    const double fillOpacity = activeFill ? 1.0 : 0.42;

    const double thumbOuterR = (4.0 + 3.0 * thumbAnim) * dpiScale;
    const int padMargin = static_cast<int>(std::ceil(std::max(halfH, thumbOuterR) + 2.0));
    const int minX = std::max(0, static_cast<int>(std::floor(left)) - padMargin);
    const int maxX = std::min(surfaceWidth - 1, static_cast<int>(std::ceil(right)) + padMargin);
    const int minY = std::max(0, static_cast<int>(std::floor(cy)) - padMargin);
    const int maxY = std::min(surfaceHeight - 1, static_cast<int>(std::ceil(cy)) + padMargin);

    // 1. Background rail.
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

    // 2. Active accent fill (or muted translucent fill when warmth is Off).
    if (fraction > 0.001) {
        const int fMaxX = std::min(surfaceWidth - 1, static_cast<int>(std::ceil(fillRight + halfH + 2.0)));
        for (int py = minY; py <= maxY; ++py) {
            const double fy = static_cast<double>(py) + 0.5;
            for (int px = minX; px <= fMaxX; ++px) {
                const double fx = static_cast<double>(px) + 0.5;
                const double dist = SdfCapsule(fx, fy, left, cy, fillRight, cy, halfH);
                const double cov = std::max(0.0, std::min(1.0, 0.5 - dist));
                if (cov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py,
                                     fillColor, cov * fillOpacity);
                }
            }
        }
    }

    // 3. Interactive Fluent pill thumb that blooms in cleanly on hover or drag.
    if (thumbAnim > 0.01) {
        const COLORREF ringColor = lightTheme ? RGB(252, 252, 254) : RGB(68, 68, 72);
        const COLORREF borderColor = lightTheme ? RGB(190, 192, 200) : RGB(92, 92, 98);
        const double innerR = (2.6 + 1.2 * thumbAnim) * dpiScale;
        const int tMinX = std::max(0, static_cast<int>(std::floor(fillRight - thumbOuterR - 2.0)));
        const int tMaxX = std::min(surfaceWidth - 1, static_cast<int>(std::ceil(fillRight + thumbOuterR + 2.0)));
        const int tMinY = std::max(0, static_cast<int>(std::floor(cy - thumbOuterR - 2.0)));
        const int tMaxY = std::min(surfaceHeight - 1, static_cast<int>(std::ceil(cy + thumbOuterR + 2.0)));
        for (int py = tMinY; py <= tMaxY; ++py) {
            const double fy = static_cast<double>(py) + 0.5;
            for (int px = tMinX; px <= tMaxX; ++px) {
                const double fx = static_cast<double>(px) + 0.5;
                const double rad = std::sqrt((fx - fillRight) * (fx - fillRight) + (fy - cy) * (fy - cy));
                const double outerCov = std::max(0.0, std::min(1.0, 0.5 - (rad - thumbOuterR)));
                if (outerCov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py,
                                     ringColor, outerCov * thumbAnim);
                    const double edgeCov = std::max(0.0, std::min(1.0, 1.0 - std::fabs(rad - thumbOuterR + 0.4)));
                    if (edgeCov > 0.002) {
                        BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py,
                                         borderColor, edgeCov * 0.65 * thumbAnim);
                    }
                    const double innerCov = std::max(0.0, std::min(1.0, 0.5 - (rad - innerR)));
                    if (innerCov > 0.002) {
                        BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py,
                                         fillColor, innerCov * thumbAnim);
                    }
                }
            }
        }
    }
}

HFONT GetPanelValueFont() {
    if (g_panelCacheFont && g_panelCacheFontDpi == g_panelDpi) {
        return g_panelCacheFont;
    }
    if (g_panelCacheFont) {
        DeleteObject(g_panelCacheFont);
        g_panelCacheFont = nullptr;
    }
    const int height = -MulDiv(13, static_cast<int>(g_panelDpi), 96);
    // Grayscale ANTIALIASED_QUALITY avoids ClearType RGB fringes over translucent Acrylic.
    HFONT font = CreateFontW(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS,
                             L"Segoe UI Variable Text");
    if (!font) {
        font = CreateFontW(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS,
                           L"Segoe UI");
    }
    g_panelCacheFont = font;
    g_panelCacheFontDpi = g_panelDpi;
    return font;
}

void DrawPanelValue(HDC dc, PCWSTR value, int rightEdge, int centerY, COLORREF color) {
    HFONT font = GetPanelValueFont();
    if (!font) font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    if (!font) return;
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    const int len = static_cast<int>(wcslen(value));
    SIZE extent{};
    GetTextExtentPoint32W(dc, value, len, &extent);
    const int pad = PanelSurfacePadding();
    TextOutW(dc, rightEdge + pad - extent.cx, centerY + pad - extent.cy / 2, value, len);
    SelectObject(dc, oldFont);
}

BYTE DissolveThresholdForPixel(int x, int y) {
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

BYTE TransparentPanelShadowAlpha(int logicalX, int logicalY, int revealAlpha) {
    const double blurRadius = static_cast<double>(ScalePx(kBaseShadowBlurRadius));
    const double px = static_cast<double>(logicalX) + 0.5 - 2.0;
    const double py = static_cast<double>(logicalY) + 0.5 - 4.0;
    const double distance = RoundedRectSignedDistance(
        px, py, static_cast<double>(PanelWidth()),
        static_cast<double>(PanelHeight()),
        static_cast<double>(PanelCornerRadius()));
    if (distance < 0.0 || distance >= blurRadius) return 0;
    const double t = 1.0 - distance / blurRadius;
    const int shadow = static_cast<int>(78.0 * t * t + 0.5);
    return static_cast<BYTE>((shadow * std::max(0, std::min(255, revealAlpha)) + 127) / 255);
}

void DrawFrostyGlassBorder(DWORD* pixels, bool lightTheme, bool drawCardFill) {
    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    const int pad = PanelSurfacePadding();
    const double w = static_cast<double>(PanelWidth());
    const double h = static_cast<double>(PanelHeight());
    const double radius = static_cast<double>(PanelCornerRadius());
    const COLORREF cardBg = lightTheme ? RGB(246, 246, 249) : RGB(22, 22, 26);
    const double cardAlpha = lightTheme ? 0.78 : 0.74;

    const int minX = std::max(0, pad);
    const int maxX = std::min(surfaceWidth - 1, pad + PanelWidth() - 1);
    const int minY = std::max(0, pad);
    const int maxY = std::min(surfaceHeight - 1, pad + PanelHeight() - 1);

    for (int py = minY; py <= maxY; ++py) {
        const double fy = static_cast<double>(py - pad) + 0.5;
        const double vNorm = std::max(0.0, std::min(1.0, fy / std::max(1.0, h)));
        // FrostyGlass signature vertical gradient border (top highlight -> softer mid -> bottom edge).
        COLORREF borderColor;
        double borderAlpha;
        if (lightTheme) {
            const double shade = (vNorm <= 0.25)
                ? (255.0 - 55.0 * (vNorm / 0.25))
                : (200.0 + 18.0 * ((vNorm - 0.25) / 0.75));
            const int s = static_cast<int>(shade + 0.5);
            borderColor = RGB(s, s, std::min(255, s + 4));
            borderAlpha = (vNorm <= 0.25) ? 0.52 : 0.36;
        } else {
            const double shade = (vNorm <= 0.25)
                ? (156.0 - 74.0 * (vNorm / 0.25))
                : (82.0 + 70.0 * ((vNorm - 0.25) / 0.75));
            const int s = static_cast<int>(shade + 0.5);
            borderColor = RGB(s, s, std::min(255, s + 4));
            borderAlpha = 0x62 / 255.0;
        }

        for (int px = minX; px <= maxX; ++px) {
            const size_t idx = static_cast<size_t>(py) * surfaceWidth + px;
            if ((pixels[idx] & 0x00FFFFFFu) != 0) continue; // preserve already-drawn text
            const double fx = static_cast<double>(px - pad) + 0.5;
            const double dist = RoundedRectSignedDistance(fx - 0.5, fy - 0.5, w - 1.0, h - 1.0, radius);
            if (drawCardFill) {
                const double fillCov = std::max(0.0, std::min(1.0, 0.5 - dist));
                if (fillCov > 0.002) {
                    BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, cardBg, fillCov * cardAlpha);
                }
            }
            const double borderCov = std::max(0.0, std::min(1.0, 1.0 - std::fabs(dist)));
            if (borderCov > 0.002) {
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, borderColor, borderCov * borderAlpha);
            }
        }
    }
}

void DrawControlPanelPixels(HDC dc, DWORD* pixels) {
    RefreshThemeCache(false);
    const bool lightTheme = IsSystemLightTheme();
    const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
    const bool tempActive = g_runtimeTemperatureK.load() != 0;

    // Advance spring physics before composing text, icons, and sliders together.
    StepAllPanelSprings();

    const int bMin = g_brightnessMinPercent.load();
    const int bMax = std::max(bMin + 1, g_brightnessMaxPercent.load());
    const int displayBrightnessPct = std::max(bMin, std::min(bMax,
        bMin + static_cast<int>(g_animDisplayBrightnessNorm * (bMax - bMin) + 0.5)));

    wchar_t brightnessText[16]{};
    swprintf(brightnessText, ARRAYSIZE(brightnessText), L"%d", displayBrightnessPct);
    DrawPanelValue(dc, brightnessText, ValueRightEdge(), BrightnessRowY(),
                   GetPanelValueColor(lightTheme, false));

    if (!brightnessOnly) {
        wchar_t temperatureText[16]{};
        if (!tempActive) {
            wcscpy(temperatureText, L"Off");
        } else {
            const int displayTempPct = std::max(0, std::min(100,
                static_cast<int>(g_animDisplayTempNorm * 100.0 + 0.5)));
            swprintf(temperatureText, ARRAYSIZE(temperatureText), L"%d", displayTempPct);
        }
        DrawPanelValue(dc, temperatureText, ValueRightEdge(), TemperatureRowY(),
                       GetPanelValueColor(lightTheme, !tempActive));
    }

    // Flush GDI text writes into the DIB before compositing SDF card/border, icons, and sliders.
    GdiFlush();

    // Exact Light/Dark-aware text alpha conversion right after GDI draws grayscale text,
    // using the exact text color luminance so Light mode dark text stays 100% opaque!
    {
        const int surfaceWidth = PanelSurfaceWidth();
        const int surfaceHeight = PanelSurfaceHeight();
        const int pad = PanelSurfacePadding();
        const int textStartX = SliderRight() + 2;
        const COLORREF bTextCol = GetPanelValueColor(lightTheme, false);
        const COLORREF tTextCol = GetPanelValueColor(lightTheme, !tempActive);
        for (int py = 0; py < surfaceHeight; ++py) {
            const int logicalY = py - pad;
            const bool inBrightRow = std::abs(logicalY - BrightnessRowY()) <= ScalePx(12);
            const bool inTempRow = !brightnessOnly && std::abs(logicalY - TemperatureRowY()) <= ScalePx(12);
            if (!inBrightRow && !inTempRow) continue;
            for (int px = std::max(0, pad + textStartX); px < std::min(surfaceWidth, pad + PanelWidth()); ++px) {
                const size_t idx = static_cast<size_t>(py) * surfaceWidth + px;
                const DWORD raw = pixels[idx];
                if ((raw & 0x00FFFFFFu) == 0 || (raw >> 24) != 0) continue;
                // GDI drew grayscale-antialiased text onto black (0,0,0), so pixel RGB = color * cov.
                const COLORREF refCol = inTempRow ? tTextCol : bTextCol;
                const int refMax = std::max(1, static_cast<int>(std::max({
                    GetRValue(refCol), GetGValue(refCol), GetBValue(refCol)})));
                const int pixMax = static_cast<int>(std::max({
                    (raw >> 16) & 0xFFu, (raw >> 8) & 0xFFu, raw & 0xFFu}));
                const double cov = std::max(0.0, std::min(1.0, static_cast<double>(pixMax) / refMax));
                pixels[idx] = 0;
                BlendPremulPixel(pixels, surfaceWidth, surfaceHeight, px, py, refCol, cov);
            }
        }
    }

    // Draw FrostyGlass rim border (and card fill when no Acrylic backdrop host is active).
    DrawFrostyGlassBorder(pixels, lightTheme, g_panelTransparentShadowMode || !g_panelAcrylicAvailable);

    const int iconCx = IconTileLeft() + IconTileSize() / 2 + PanelSurfacePadding();
    DrawSunIcon(pixels, iconCx, BrightnessRowY() + PanelSurfacePadding(), lightTheme);
    DrawSliderTrack(pixels, BrightnessRowY(), g_animDisplayBrightnessNorm,
                    g_brightnessThumbAnim, true, lightTheme);

    if (!brightnessOnly) {
        DrawFlameIcon(pixels, iconCx, TemperatureRowY() + PanelSurfacePadding(), lightTheme);
        DrawSliderTrack(pixels, TemperatureRowY(), g_animDisplayTempNorm,
                        g_tempThumbAnim, tempActive, lightTheme);
    }
}

void ApplyAcrylicContentAlpha(DWORD* pixels, const RECT& windowRect) {
    if (!pixels) return;
    const int revealAlpha = std::max(0, std::min(255, g_panelAnimationAlpha));
    const bool transparentShadow = g_panelTransparentShadowMode;
    const bool drawPanelShadow = transparentShadow && g_panelShadowEnabled;
    const bool lightTheme = IsSystemLightTheme();
    const int canvasWidth = PanelSurfaceWidth();
    const int canvasHeight = PanelSurfaceHeight();
    const int padding = PanelSurfacePadding();
    const bool dissolveMode = g_panelAnimationMode.load() ==
        static_cast<int>(PanelAnimationMode::DissolveRise);
    const double cornerR = static_cast<double>(PanelCornerRadius());

    // Theme-aware tint over the native DWM Desktop Acrylic blur host.
    // Dark theme uses deep charcoal at 62% opacity (matching the native Win11 volume OSD);
    // Light theme uses airy white-grey at 72% opacity for crisp readability.
    const double baseTintAlpha = g_panelFollowTranslucentWindows
        ? (1.0 / 255.0)
        : (lightTheme ? 0.72 : 0.62);
    const int tintR = lightTheme ? 244 : 20;
    const int tintG = lightTheme ? 244 : 20;
    const int tintB = lightTheme ? 248 : 24;

    for (int y = 0; y < canvasHeight; ++y) {
        for (int x = 0; x < canvasWidth; ++x) {
            const size_t i = static_cast<size_t>(y) * canvasWidth + x;
            const int screenX = windowRect.left + x;
            const int screenY = windowRect.top + y;
            if (g_panelAnimating && g_panelRevealClipActive &&
                screenX >= g_panelTaskbarClipRect.left && screenX < g_panelTaskbarClipRect.right &&
                screenY >= g_panelTaskbarClipRect.top && screenY < g_panelTaskbarClipRect.bottom) {
                pixels[i] = 0;
                continue;
            }

            const DWORD srcAlphaByte = (pixels[i] >> 24) & 0xFFu;
            const DWORD rgb = pixels[i] & 0x00FFFFFFu;
            const int logicalX = x - padding;
            const int logicalY = y - padding;

            double cornerCov = 1.0;
            if (!transparentShadow) {
                const double dist = RoundedRectSignedDistance(
                    static_cast<double>(x) + 0.5, static_cast<double>(y) + 0.5,
                    static_cast<double>(PanelWidth()), static_cast<double>(PanelHeight()), cornerR);
                cornerCov = std::max(0.0, std::min(1.0, 0.5 - dist));
                if (cornerCov <= 0.002) {
                    pixels[i] = 0;
                    continue;
                }
            }

            const BYTE dissolveThreshold = dissolveMode
                ? DissolveThresholdForPixel(logicalX, logicalY) : 0;

            if (rgb == 0 && srcAlphaByte == 0 && transparentShadow) {
                const BYTE shadowAlpha = drawPanelShadow
                    ? TransparentPanelShadowAlpha(logicalX, logicalY, revealAlpha) : 0;
                pixels[i] = static_cast<DWORD>(shadowAlpha) << 24;
                continue;
            }

            if (dissolveMode && revealAlpha < 255 && dissolveThreshold > revealAlpha) {
                if (g_panelAcrylicAvailable && rgb == 0 && srcAlphaByte == 0 && !transparentShadow) {
                    const DWORD a = static_cast<DWORD>(255.0 * cornerCov + 0.5);
                    pixels[i] = a << 24;
                } else {
                    pixels[i] = 0;
                }
                continue;
            }

            const double revealFrac = (revealAlpha / 255.0) * cornerCov;

            if (srcAlphaByte == 0 && rgb == 0) {
                // Empty Acrylic interior pixel: smoothly fade tint alpha with revealFrac
                // (never turn into solid black at alpha=0 during hide animations).
                const double bgA = baseTintAlpha * revealFrac;
                const DWORD outA = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(bgA * 255.0 + 0.5))));
                const DWORD outR = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(tintR * bgA + 0.5))));
                const DWORD outG = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(tintG * bgA + 0.5))));
                const DWORD outB = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(tintB * bgA + 0.5))));
                pixels[i] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
                continue;
            }

            // Composite translucent foreground elements (border/glow/hover/text/track/icons)
            // cleanly over the theme-aware Acrylic tint when using the backdrop host.
            double fa = (srcAlphaByte ? static_cast<double>(srcAlphaByte) : 255.0) / 255.0;
            double fr = ((rgb >> 16) & 0xFFu) / 255.0;
            double fg = ((rgb >> 8) & 0xFFu) / 255.0;
            double fb = (rgb & 0xFFu) / 255.0;
            if (!transparentShadow && g_panelAcrylicAvailable) {
                const double inv = 1.0 - fa;
                fr = fr + (tintR / 255.0) * baseTintAlpha * inv;
                fg = fg + (tintG / 255.0) * baseTintAlpha * inv;
                fb = fb + (tintB / 255.0) * baseTintAlpha * inv;
                fa = fa + baseTintAlpha * inv;
            }
            const DWORD outA = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(fa * revealFrac * 255.0 + 0.5))));
            const DWORD outR = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(fr * revealFrac * 255.0 + 0.5))));
            const DWORD outG = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(fg * revealFrac * 255.0 + 0.5))));
            const DWORD outB = static_cast<DWORD>(std::max(0, std::min(255, static_cast<int>(fb * revealFrac * 255.0 + 0.5))));
            pixels[i] = (outA << 24) | (outR << 16) | (outG << 8) | outB;
        }
    }
}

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
    if (g_panelCacheFont) {
        DeleteObject(g_panelCacheFont);
        g_panelCacheFont = nullptr;
        g_panelCacheFontDpi = 0;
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
    bitmapInfo.bmiHeader.biHeight = -height;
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
    PAINTSTRUCT ps{};
    BeginPaint(hwnd, &ps);
    EndPaint(hwnd, &ps);

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return;

    const int surfaceWidth = PanelSurfaceWidth();
    const int surfaceHeight = PanelSurfaceHeight();
    if (!EnsurePanelSurfaceCache(screenDc, surfaceWidth, surfaceHeight)) {
        ReleaseDC(nullptr, screenDc);
        return;
    }

    ZeroMemory(g_panelCachePixels, static_cast<size_t>(surfaceWidth) * surfaceHeight * sizeof(DWORD));
    RECT windowRect{};
    const bool haveWindowRect = GetWindowRect(hwnd, &windowRect) != FALSE;

    DrawControlPanelPixels(g_panelCacheMemDc, g_panelCachePixels);
    ApplyAcrylicContentAlpha(g_panelCachePixels, windowRect);

    if (haveWindowRect) {
        POINT destination{windowRect.left, windowRect.top};
        POINT source{0, 0};
        SIZE size{surfaceWidth, surfaceHeight};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(hwnd, screenDc, &destination, &size,
                                 g_panelCacheMemDc, &source, 0, &blend, ULW_ALPHA)) {
            Wh_Log(L"[LumaBar] UpdateLayeredWindow failed: %lu", GetLastError());
        }
    }
    ReleaseDC(nullptr, screenDc);
}

// ---------- Hardware brightness (throttled DDC/CI) ----------

void QueueHardwareMonitorBrightness(int percent) {
    g_pendingHwBrightness.store(std::max(0, std::min(100, percent)), std::memory_order_relaxed);
}

void FlushPendingHardwareBrightness() {
    if (!g_hardwareBrightnessMode.load(std::memory_order_relaxed)) {
        g_pendingHwBrightness.store(-1, std::memory_order_relaxed);
        return;
    }
    const int targetPercent = g_pendingHwBrightness.load(std::memory_order_relaxed);
    if (targetPercent < 0) return;

    const ULONGLONG now = GetTickCount64();
    if (g_lastHwBrightnessApply && now - g_lastHwBrightnessApply < kHardwareBrightnessThrottleMs) {
        return;
    }
    if (g_pendingHwBrightness.exchange(-1, std::memory_order_relaxed) < 0) return;
    g_lastHwBrightnessApply = now;

    POINT pt{0, 0};
    GetCursorPos(&pt);
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    if (!hMon) return;

    DWORD count = 0;
    if (!GetNumberOfPhysicalMonitorsFromHMONITOR(hMon, &count) || count == 0) {
        if (!g_loggedDdcCiUnsupported) {
            Wh_Log(L"[LumaBar] Hardware brightness: no physical monitors found");
            g_loggedDdcCiUnsupported = true;
        }
        return;
    }
    std::vector<PHYSICAL_MONITOR> monitors(count);
    if (!GetPhysicalMonitorsFromHMONITOR(hMon, count, monitors.data())) {
        if (!g_loggedDdcCiUnsupported) {
            Wh_Log(L"[LumaBar] Hardware brightness: GetPhysicalMonitorsFromHMONITOR failed (%lu)", GetLastError());
            g_loggedDdcCiUnsupported = true;
        }
        return;
    }
    bool anySupported = false;
    for (const auto& mon : monitors) {
        DWORD minB = 0, curB = 0, maxB = 100;
        if (GetMonitorBrightness(mon.hPhysicalMonitor, &minB, &curB, &maxB) && maxB > minB) {
            anySupported = true;
            const DWORD target = minB + static_cast<DWORD>(
                (static_cast<double>(targetPercent) / 100.0) * (maxB - minB) + 0.5);
            if (!SetMonitorBrightness(mon.hPhysicalMonitor, target)) {
                Wh_Log(L"[LumaBar] Hardware brightness: SetMonitorBrightness failed (%lu)", GetLastError());
            }
        }
    }
    if (!anySupported && !g_loggedDdcCiUnsupported) {
        Wh_Log(L"[LumaBar] Hardware brightness: monitor does not support DDC/CI brightness");
        g_loggedDdcCiUnsupported = true;
    } else if (anySupported) {
        g_loggedDdcCiUnsupported = false;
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
                QueueHardwareMonitorBrightness(100 - next);
            }
            return;
        }
    }
}

void AdjustRuntimeTemperature(int deltaPercent) {
    const int minK = g_warmthMinKelvin.load();
    const int maxK = std::max(minK + 1, g_warmthMaxKelvin.load());
    const int currentPct = CurrentTemperaturePercent();
    const int nextPct = std::max(0, std::min(100, currentPct + deltaPercent));
    const int nextK = minK + static_cast<int>((static_cast<double>(nextPct) / 100.0) * (maxK - minK) + 0.5);
    g_lastNonDefaultTemperatureK.store(nextK);
    g_runtimeTemperatureK.store(nextK);
    g_lastPanelInteraction.store(GetTickCount64());
    KickIconAnimationTimer();
}

void SetBrightnessFromPanelX(int x) {
    const int brightness = SliderXToValue(x, g_brightnessMinPercent.load(),
                                          g_brightnessMaxPercent.load());
    g_runtimeDimAmount.store(100 - brightness);
    if (g_hardwareBrightnessMode.load(std::memory_order_relaxed)) {
        QueueHardwareMonitorBrightness(brightness);
    }
    g_lastPanelInteraction.store(GetTickCount64());
    KickIconAnimationTimer();
    HWND panelWindow = g_panelWindow.load();
    if (panelWindow) InvalidateRect(panelWindow, nullptr, FALSE);
}

void SetTemperatureFromPanelX(int x) {
    const int temperature = SliderXToValue(x, g_warmthMinKelvin.load(),
                                           g_warmthMaxKelvin.load());
    g_lastNonDefaultTemperatureK.store(temperature);
    g_runtimeTemperatureK.store(temperature);
    g_lastPanelInteraction.store(GetTickCount64());
    KickIconAnimationTimer();
    HWND panelWindow = g_panelWindow.load();
    if (panelWindow) InvalidateRect(panelWindow, nullptr, FALSE);
}

// ---------- Backdrop host & control panel window procs ----------

void ConfigurePanelBackdropEligibility(HWND hwnd, bool followTranslucentWindows) {
    if (!hwnd) return;
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    LONG_PTR newStyle = style;
    LONG_PTR newExStyle = exStyle;

    if (followTranslucentWindows) {
        newStyle |= static_cast<LONG_PTR>(WS_POPUPWINDOW);
        newExStyle &= ~static_cast<LONG_PTR>(WS_EX_NOACTIVATE | WS_EX_TRANSPARENT);
    } else {
        newStyle = (newStyle & ~static_cast<LONG_PTR>(WS_POPUPWINDOW)) |
                   static_cast<LONG_PTR>(WS_POPUP);
        newExStyle |= static_cast<LONG_PTR>(WS_EX_NOACTIVATE);
    }

    if (newStyle != style || newExStyle != exStyle) {
        SetWindowLongPtrW(hwnd, GWL_STYLE, newStyle);
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, newExStyle);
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
    DwmSetWindowAttribute(hwnd, 20, &immersiveDarkMode, sizeof(immersiveDarkMode));

    const MARGINS glassMargins{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(hwnd, &glassMargins);
    HRESULT backdropHr = S_OK;
    if (!settings.followTranslucentWindowsSettings) {
        const DWORD transientBackdrop = 3; // DWMSBT_TRANSIENTWINDOW (Desktop Acrylic)
        backdropHr = DwmSetWindowAttribute(hwnd, 38, &transientBackdrop, sizeof(transientBackdrop));
        if (FAILED(backdropHr)) {
            Wh_Log(L"[LumaBar] Desktop Acrylic unavailable: HRESULT=%08X (requires Win11 22621+)",
                   static_cast<unsigned>(backdropHr));
        }
    }
    DwmSetWindowAttribute(hwnd, 33, &cornerPreference, sizeof(cornerPreference));
    DwmSetWindowAttribute(hwnd, 34, &noBorderColor, sizeof(noBorderColor));
    return settings.followTranslucentWindowsSettings || SUCCEEDED(backdropHr);
}

bool RecreatePanelBackdropWindowForMode(const Settings& settings) {
    if (!g_panelBackdropClassAtom) return false;

    RECT rect{g_panelTargetX, g_panelTargetY,
              g_panelTargetX + PanelWidth(), g_panelTargetY + PanelHeight()};
    HWND panelWindow = g_panelWindow.load();
    const bool show = panelWindow && IsWindow(panelWindow) && IsWindowVisible(panelWindow);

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

    HWND backdrop = CreateWindowExW(
        exStyle, kPanelBackdropWindowClassName, L"LumaBar Backdrop", style,
        rect.left, rect.top, PanelWidth(), PanelHeight(),
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!backdrop) {
        Wh_Log(L"[LumaBar] Backdrop recreation failed: %lu", GetLastError());
        g_panelBackdropFollowMode = !settings.followTranslucentWindowsSettings;
        return false;
    }

    g_panelBackdropWindow = backdrop;
    ApplyPanelRegions();

    g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(backdrop);
    if (!g_panelAcrylicAvailable) {
        DestroyWindow(backdrop);
        g_panelBackdropWindow = nullptr;
        g_panelBackdropFollowMode = !settings.followTranslucentWindowsSettings;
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
    return true;
}

LRESULT CALLBACK PanelBackdropWindowProc(HWND hwnd, UINT message,
                                         WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCCALCSIZE:
        case WM_NCPAINT:
            return 0;
        case WM_ERASEBKGND: {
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
            FillRect(dc, &clientRect, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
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

void UpdatePanelHoverState(HWND hwnd, int logicalX, int logicalY) {
    const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
    const int iconLeft = IconTileLeft();
    const int iconSize = IconTileSize();
    const int rowHitPad = ScalePx(15);
    const int sliderHitPad = ScalePx(10);

    const bool newHoverB = logicalX >= SliderLeft() - sliderHitPad &&
                           logicalX <= SliderRight() + sliderHitPad &&
                           logicalY >= BrightnessRowY() - rowHitPad &&
                           logicalY <= BrightnessRowY() + rowHitPad;
    const bool newHoverT = !brightnessOnly &&
                           logicalX >= SliderLeft() - sliderHitPad &&
                           logicalX <= SliderRight() + sliderHitPad &&
                           logicalY >= TemperatureRowY() - rowHitPad &&
                           logicalY <= TemperatureRowY() + rowHitPad;
    const bool newHoverFlame = !brightnessOnly &&
                               logicalX >= iconLeft - ScalePx(2) &&
                               logicalX < iconLeft + iconSize + ScalePx(2) &&
                               logicalY >= TemperatureRowY() - iconSize / 2 &&
                               logicalY < TemperatureRowY() + iconSize / 2;

    if (newHoverB != g_hoverBrightnessRow ||
        newHoverT != g_hoverTemperatureRow ||
        newHoverFlame != g_hoverFlameIcon) {
        g_hoverBrightnessRow = newHoverB;
        g_hoverTemperatureRow = newHoverT;
        g_hoverFlameIcon = newHoverFlame;
        KickIconAnimationTimer();
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

void HidePanelImmediately(HWND panelWindow) {
    if (!panelWindow || !IsWindow(panelWindow)) return;
    if (GetCapture() == panelWindow) ReleaseCapture();
    KillTimer(panelWindow, kPanelAnimationTimerId);
    KillTimer(panelWindow, kIconAnimationTimerId);
    g_draggingBrightness = false;
    g_draggingTemperature = false;
    g_hoverBrightnessRow = false;
    g_hoverTemperatureRow = false;
    g_hoverFlameIcon = false;
    g_panelAnimating = false;
    g_panelHiding = false;
    g_panelRevealClipActive = false;
    g_panelAnimationAlpha = 0;
    ShowWindow(panelWindow, SW_HIDE);
    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
        ShowWindow(g_panelBackdropWindow, SW_HIDE);
    }
    if (g_panelBrightnessOnlyMode.exchange(false, std::memory_order_relaxed)) {
        ApplyPanelRegions();
    }
    ApplyPanelWindowZOrder(false);
}

LRESULT CALLBACK ControlPanelWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT:
            PaintControlPanel(hwnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST: {
            if (g_panelTransparentShadowMode) {
                const int screenX = GET_X_LPARAM(lParam);
                const int screenY = GET_Y_LPARAM(lParam);
                RECT rect{};
                if (GetWindowRect(hwnd, &rect)) {
                    const int pad = PanelSurfacePadding();
                    const int logicalX = screenX - rect.left - pad;
                    const int logicalY = screenY - rect.top - pad;
                    if (logicalX < 0 || logicalY < 0 ||
                        logicalX >= PanelWidth() || logicalY >= PanelHeight()) {
                        return HTTRANSPARENT;
                    }
                }
            }
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            if (!g_trackingMouseLeave) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                if (TrackMouseEvent(&tme)) g_trackingMouseLeave = true;
            }
            const int x = GET_X_LPARAM(lParam) - PanelSurfacePadding();
            const int y = GET_Y_LPARAM(lParam) - PanelSurfacePadding();
            g_lastPanelInteraction.store(GetTickCount64());
            UpdatePanelHoverState(hwnd, x, y);
            if (g_draggingBrightness) {
                SetBrightnessFromPanelX(x);
            } else if (g_draggingTemperature) {
                SetTemperatureFromPanelX(x);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_trackingMouseLeave = false;
            if (g_hoverBrightnessRow || g_hoverTemperatureRow || g_hoverFlameIcon) {
                g_hoverBrightnessRow = false;
                g_hoverTemperatureRow = false;
                g_hoverFlameIcon = false;
                KickIconAnimationTimer();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            // Direct scrolling over either slider row on the floating panel.
            const short delta = GET_WHEEL_DELTA_WPARAM(wParam);
            g_panelWheelAccum += delta;
            const int steps = g_panelWheelAccum / WHEEL_DELTA;
            if (steps != 0) {
                g_panelWheelAccum -= steps * WHEEL_DELTA;
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                const int logicalY = pt.y - PanelSurfacePadding();
                const int step = std::max(1, std::min(10, g_scrollDimStep.load()));
                const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
                if (!brightnessOnly && logicalY >= PanelHeight() / 2) {
                    AdjustRuntimeTemperature(steps * step);
                } else {
                    AdjustRuntimeDimAmount(-steps * step);
                    KickIconAnimationTimer();
                }
                g_lastPanelInteraction.store(GetTickCount64());
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            const int x = GET_X_LPARAM(lParam) - PanelSurfacePadding();
            const int y = GET_Y_LPARAM(lParam) - PanelSurfacePadding();
            g_lastPanelInteraction.store(GetTickCount64());
            const bool brightnessOnly = g_panelBrightnessOnlyMode.load(std::memory_order_relaxed);
            const int iconLeft = IconTileLeft();
            const int iconSize = IconTileSize();
            const int sliderHitPad = ScalePx(12);
            const int rowHitPad = ScalePx(16);

            if (!brightnessOnly &&
                x >= iconLeft - ScalePx(2) && x < iconLeft + iconSize + ScalePx(2) &&
                y >= TemperatureRowY() - iconSize / 2 &&
                y < TemperatureRowY() + iconSize / 2) {
                const int currentTemp = g_runtimeTemperatureK.load();
                if (currentTemp == 0) {
                    g_runtimeTemperatureK.store(g_lastNonDefaultTemperatureK.load());
                } else {
                    g_lastNonDefaultTemperatureK.store(currentTemp);
                    g_runtimeTemperatureK.store(0);
                }
                KickIconAnimationTimer();
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (x >= SliderLeft() - sliderHitPad && x <= SliderRight() + sliderHitPad &&
                y >= BrightnessRowY() - rowHitPad && y <= BrightnessRowY() + rowHitPad) {
                g_draggingBrightness = true;
                g_hoverBrightnessRow = true;
                SetCapture(hwnd);
                SetBrightnessFromPanelX(x);
                return 0;
            }
            if (!brightnessOnly &&
                x >= SliderLeft() - sliderHitPad && x <= SliderRight() + sliderHitPad &&
                y >= TemperatureRowY() - rowHitPad && y <= TemperatureRowY() + rowHitPad) {
                g_draggingTemperature = true;
                g_hoverTemperatureRow = true;
                SetCapture(hwnd);
                SetTemperatureFromPanelX(x);
                return 0;
            }
            return 0;
        }
        case WM_LBUTTONUP:
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            if (GetCapture() == hwnd) ReleaseCapture();
            KickIconAnimationTimer();
            g_lastPanelInteraction.store(GetTickCount64());
            return 0;
        case WM_CAPTURECHANGED:
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            KickIconAnimationTimer();
            return 0;
        case WM_SETTINGCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            RefreshThemeCache(true);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(g_panelBackdropWindow);
                InvalidateRect(g_panelBackdropWindow, nullptr, TRUE);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case kPanelSettingsChangedMessage: {
            const Settings settings = GetSettingsSnapshot();
            RefreshThemeCache(true);
            const UINT newDpi = QueryTaskbarDpi();
            const bool dpiChanged = (newDpi != g_panelDpi);
            g_panelDpi = newDpi;

            const bool useTransparentShadowPanel = ShouldUseTransparentShadowPanel(settings);
            const int newPadding = (useTransparentShadowPanel && settings.panelShadow)
                ? ScalePx(kBaseShadowPadding) : 0;
            const bool shadowChanged = (g_panelSurfacePadding.load(std::memory_order_relaxed) != newPadding);
            const bool modeChanged = (useTransparentShadowPanel != g_panelTransparentShadowMode);

            g_panelShadowEnabled = settings.panelShadow;
            g_panelFollowTranslucentWindows = settings.followTranslucentWindowsSettings;

            if (modeChanged || shadowChanged || dpiChanged) {
                g_panelTransparentShadowMode = useTransparentShadowPanel;
                g_panelSurfacePadding.store(newPadding, std::memory_order_relaxed);
                CalculatePanelPosition(&g_panelTargetX, &g_panelTargetY);

                if (g_panelTransparentShadowMode) {
                    if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                        ShowWindow(g_panelBackdropWindow, SW_HIDE);
                        DestroyWindow(g_panelBackdropWindow);
                        g_panelBackdropWindow = nullptr;
                    }
                    g_panelAcrylicAvailable = true;
                    g_panelBackdropFollowMode = false;
                } else {
                    g_panelAcrylicAvailable = false;
                    RecreatePanelBackdropWindowForMode(settings);
                }
                ApplyPanelRegions();
                SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, 0, false);
            } else if (!useTransparentShadowPanel) {
                if (settings.followTranslucentWindowsSettings != g_panelBackdropFollowMode) {
                    RecreatePanelBackdropWindowForMode(settings);
                } else if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                    g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(g_panelBackdropWindow);
                    InvalidateRect(g_panelBackdropWindow, nullptr, TRUE);
                }
            }
            if (IsWindowVisible(hwnd) && !g_panelAnimating) {
                CalculatePanelPosition(&g_panelTargetX, &g_panelTargetY);
                SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, 0);
                ApplyPanelWindowZOrder(false);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            UpdateWindow(hwnd);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kIconAnimationTimerId) {
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);
                if (!AreSpringsAnimating()) {
                    KillTimer(hwnd, kIconAnimationTimerId);
                }
                return 0;
            }
            if (wParam == kPanelAnimationTimerId) {
                const ULONGLONG elapsed = GetTickCount64() - g_panelAnimationStart;
                const int animationDuration = std::max(100, g_panelAnimationDurationMs.load());
                const double t = std::min(1.0, static_cast<double>(elapsed) /
                                               static_cast<double>(animationDuration));
                const PanelAnimationMode mode = static_cast<PanelAnimationMode>(g_panelAnimationMode.load());
                double eased = t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
                double alphaEased = eased;
                if (mode == PanelAnimationMode::SpringGlide) {
                    if (g_panelHiding) {
                        eased = t * t * t;
                        alphaEased = std::min(1.0, std::max(0.0, (t - 0.15) / 0.85));
                        alphaEased *= alphaEased;
                    } else {
                        constexpr double c1 = 1.08;
                        constexpr double c3 = c1 + 1.0;
                        const double inv = t - 1.0;
                        eased = 1.0 + c3 * inv * inv * inv + c1 * inv * inv;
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
                const double posP = movement ? eased : 1.0;
                const double xVal = g_panelStartX + (targetX - g_panelStartX) * posP;
                const double yVal = g_panelStartY + (targetY - g_panelStartY) * posP;
                const int newX = static_cast<int>(xVal >= 0 ? xVal + 0.5 : xVal - 0.5);
                const int newY = static_cast<int>(yVal >= 0 ? yVal + 0.5 : yVal - 0.5);
                const int targetAlpha = (alphaAnimation && g_panelHiding) ? 0 : 255;
                const double alphaVal = g_panelAnimationStartAlpha +
                    (targetAlpha - g_panelAnimationStartAlpha) * (alphaAnimation ? alphaEased : 1.0);
                g_panelAnimationAlpha = std::max(0, std::min(255, static_cast<int>(alphaVal + 0.5)));

                SetPanelWindowsPosition(newX, newY, SWP_NOACTIVATE, false);
                InvalidateRect(hwnd, nullptr, FALSE);
                UpdateWindow(hwnd);

                if (t >= 1.0) {
                    KillTimer(hwnd, kPanelAnimationTimerId);
                    g_panelAnimating = false;
                    g_panelRevealClipActive = false;
                    if (g_panelHiding) {
                        HidePanelImmediately(hwnd);
                    } else {
                        g_panelAnimationAlpha = 255;
                        SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_NOACTIVATE);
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
        case WM_CLOSE:
            BeginPanelHideAnimation(hwnd);
            return 0;
        case WM_NCDESTROY:
            KillTimer(hwnd, kPanelAnimationTimerId);
            KillTimer(hwnd, kIconAnimationTimerId);
            g_draggingBrightness = false;
            g_draggingTemperature = false;
            g_panelAnimating = false;
            g_panelRevealClipActive = false;
            g_trackingMouseLeave = false;
            return DefWindowProcW(hwnd, message, wParam, lParam);
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// ---------- Panel placement, animation, and z-order ----------

void ClampPanelPositionToVirtualScreen(int* x, int* y) {
    if (!x || !y) return;
    RECT screen{};
    if (!GetVirtualScreenRect(&screen)) {
        screen = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }
    const int minX = screen.left;
    const int minY = screen.top;
    const int maxX = std::max(minX, static_cast<int>(screen.right) - PanelWidth());
    const int maxY = std::max(minY, static_cast<int>(screen.bottom) - PanelHeight());
    *x = std::max(minX, std::min(maxX, *x));
    *y = std::max(minY, std::min(maxY, *y));
}

void CalculatePanelPosition(int* outX, int* outY) {
    if (!outX || !outY) return;
    g_panelDpi = QueryTaskbarDpi();
    RECT screen{};
    if (!GetVirtualScreenRect(&screen)) {
        screen = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }
    RECT work{};
    if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0)) work = screen;
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect{};
    const int gap = PanelTaskbarGap();
    int x = screen.left + ((screen.right - screen.left) - PanelWidth()) / 2;
    int y = work.bottom - PanelHeight() - gap;
    if (taskbar && GetWindowRect(taskbar, &taskbarRect) && !IsRectEmpty(&taskbarRect)) {
        x = taskbarRect.left + ((taskbarRect.right - taskbarRect.left) - PanelWidth()) / 2;
        const bool taskbarAtTop = taskbarRect.top <= screen.top + 32;
        y = taskbarAtTop ? (taskbarRect.bottom + gap) : (taskbarRect.top - PanelHeight() - gap);
    }
    ClampPanelPositionToVirtualScreen(&x, &y);
    *outX = x;
    *outY = y;
}

void CalculatePanelHiddenPosition(const Settings& settings, int targetX, int targetY,
                                  int* hiddenX, int* hiddenY) {
    if (!hiddenX || !hiddenY) return;
    *hiddenX = targetX;
    *hiddenY = targetY + ScalePx(kBaseSlideOffset);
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

    const int tbW = taskbarRect.right - taskbarRect.left;
    const int tbH = taskbarRect.bottom - taskbarRect.top;
    if (tbW >= tbH) {
        const bool taskbarAtTop = taskbarRect.top <= screen.top + 32;
        const bool taskbarAtBottom = taskbarRect.bottom >= screen.bottom - 32;
        if (taskbarAtBottom) {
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
        Wh_Log(L"[LumaBar] Taskbar is not topmost; using edge reveal without taskbar occlusion");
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
    if (!settings.dimTaskbar && taskbarCanCoverPanel &&
        overlayWindow && IsWindow(overlayWindow) && IsWindowVisible(overlayWindow)) {
        SetWindowPos(overlayWindow, taskbar, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    }
}

void SetPanelWindowsPosition(int x, int y, UINT flags, bool updateTarget) {
    if (updateTarget) {
        g_panelTargetX = x;
        g_panelTargetY = y;
    }
    HWND panelWindow = g_panelWindow.load();
    const bool hasBackdrop = g_panelBackdropWindow && IsWindow(g_panelBackdropWindow);
    const bool hasPanel = panelWindow && IsWindow(panelWindow);
    if (!hasBackdrop && !hasPanel) return;

    const UINT positionFlags = flags | SWP_NOZORDER | SWP_NOACTIVATE;
    const int pad = PanelSurfacePadding();
    HDWP move = BeginDeferWindowPos(static_cast<int>(hasBackdrop) + static_cast<int>(hasPanel));
    if (move && hasBackdrop) {
        move = DeferWindowPos(move, g_panelBackdropWindow, nullptr,
                              x, y, PanelWidth(), PanelHeight(), positionFlags);
    }
    if (move && hasPanel) {
        move = DeferWindowPos(move, panelWindow, nullptr, x - pad, y - pad,
                              PanelSurfaceWidth(), PanelSurfaceHeight(), positionFlags);
    }
    if (move && EndDeferWindowPos(move)) return;

    if (hasBackdrop) {
        SetWindowPos(g_panelBackdropWindow, nullptr, x, y, PanelWidth(), PanelHeight(), positionFlags);
    }
    if (hasPanel) {
        SetWindowPos(panelWindow, nullptr, x - pad, y - pad,
                     PanelSurfaceWidth(), PanelSurfaceHeight(), positionFlags);
    }
}

void StartPanelAnimation(HWND hwnd, bool hide) {
    if (!hwnd || !IsWindow(hwnd)) return;
    const Settings settings = GetSettingsSnapshot();
    const PanelAnimationMode mode = settings.panelAnimation;
    const bool hasMotionStyle = mode == PanelAnimationMode::SpringGlide ||
                                mode == PanelAnimationMode::DissolveRise ||
                                mode == PanelAnimationMode::FadeRise ||
                                mode == PanelAnimationMode::Slide;
    const bool movement = mode != PanelAnimationMode::None &&
                          (hasMotionStyle || settings.panelRevealFromTaskbar);
    const bool alphaAnimation = mode == PanelAnimationMode::SpringGlide ||
                                mode == PanelAnimationMode::DissolveRise ||
                                mode == PanelAnimationMode::FadeRise ||
                                mode == PanelAnimationMode::Fade;
    RECT currentRect{};
    const bool wasVisible = IsWindowVisible(hwnd) != FALSE;

    if (!hide || !wasVisible) {
        CalculatePanelPosition(&g_panelTargetX, &g_panelTargetY);
    } else if (GetLogicalPanelRect(hwnd, &currentRect)) {
        g_panelTargetX = currentRect.left;
        g_panelTargetY = currentRect.top;
    }
    CalculatePanelHiddenPosition(settings, g_panelTargetX, g_panelTargetY,
                                 &g_panelHiddenX, &g_panelHiddenY);
    if (!settings.panelRevealFromTaskbar && mode == PanelAnimationMode::SpringGlide) {
        g_panelHiddenY = g_panelTargetY + ScalePx(18);
    }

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
            HidePanelImmediately(hwnd);
        } else {
            g_panelAnimationAlpha = 255;
            ApplyPanelRegions();
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_SHOWWINDOW);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                ShowWindow(g_panelBackdropWindow, SW_SHOWNOACTIVATE);
            }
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
        ApplyPanelRegions();
        if (movement && settings.panelRevealFromTaskbar) {
            ApplyPanelWindowZOrder(true);
        }
        const int startX = movement && !wasVisible ? g_panelHiddenX : g_panelStartX;
        const int startY = movement && !wasVisible ? g_panelHiddenY : g_panelStartY;
        const UINT showFlags = SWP_NOACTIVATE | (wasVisible ? 0 : SWP_SHOWWINDOW);
        SetPanelWindowsPosition(startX, startY, showFlags, false);
        if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow) &&
            !IsWindowVisible(g_panelBackdropWindow)) {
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
            HidePanelImmediately(hwnd);
        } else {
            g_panelHiding = false;
            g_panelAnimationAlpha = 255;
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_SHOWWINDOW);
            if (g_panelBackdropWindow && IsWindow(g_panelBackdropWindow)) {
                ShowWindow(g_panelBackdropWindow, SW_SHOWNOACTIVATE);
            }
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

// ---------- Core Audio & native taskbar scroll hooks ----------

void EnsureDeviceEnumerator() {
    if (g_deviceEnumerator) return;
    HRESULT hr = CoCreateInstance(
        kXIID_MMDeviceEnumerator, nullptr, CLSCTX_INPROC_SERVER,
        kXIID_IMMDeviceEnumerator, reinterpret_cast<void**>(&g_deviceEnumerator));
    if (FAILED(hr)) {
        g_deviceEnumerator = nullptr;
        Wh_Log(L"[LumaBar] Volume control CoCreateInstance failed: HRESULT=%08X",
               static_cast<unsigned>(hr));
    }
}

void ReleaseDeviceEnumerator() {
    if (g_deviceEnumerator) {
        g_deviceEnumerator->Release();
        g_deviceEnumerator = nullptr;
    }
}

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

bool GetSystemVolumeScalar(float* outLevel) {
    if (!outLevel) return false;
    EnsureDeviceEnumerator();
    if (!g_deviceEnumerator) return false;
    IMMDevice* device = nullptr;
    if (FAILED(g_deviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device)) || !device) {
        return false;
    }
    IAudioEndpointVolume* endpoint = nullptr;
    bool ok = false;
    if (SUCCEEDED(device->Activate(kXIID_IAudioEndpointVolume, CLSCTX_INPROC_SERVER,
                                   nullptr, reinterpret_cast<void**>(&endpoint))) && endpoint) {
        ok = SUCCEEDED(endpoint->GetMasterVolumeLevelScalar(outLevel));
        endpoint->Release();
    }
    device->Release();
    return ok;
}

void AdjustSystemVolume(int deltaPercent) {
    if (deltaPercent == 0) return;
    bool ok = false;
    EnsureDeviceEnumerator();
    if (g_deviceEnumerator) {
        IMMDevice* device = nullptr;
        if (SUCCEEDED(g_deviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device)) && device) {
            IAudioEndpointVolume* endpoint = nullptr;
            if (SUCCEEDED(device->Activate(kXIID_IAudioEndpointVolume, CLSCTX_INPROC_SERVER,
                                           nullptr, reinterpret_cast<void**>(&endpoint))) && endpoint) {
                float current = 0.0f;
                if (SUCCEEDED(endpoint->GetMasterVolumeLevelScalar(&current))) {
                    const float next = std::max(0.0f, std::min(1.0f,
                        current + static_cast<float>(deltaPercent) / 100.0f));
                    if (SUCCEEDED(endpoint->SetMasterVolumeLevelScalar(next, nullptr))) {
                        ok = true;
                        if (next < 0.005f) {
                            endpoint->SetMute(TRUE, nullptr);
                        } else if (deltaPercent > 0) {
                            endpoint->SetMute(FALSE, nullptr);
                        }
                    }
                }
                endpoint->Release();
            }
            device->Release();
        }
    }
    if (!ok) {
        AdjustSystemVolumeViaKey(deltaPercent);
    }
}

void AdjustSystemVolumeWithWin11Slider(int steps) {
    if (steps == 0) return;
    const bool up = steps > 0;
    const int absSteps = std::abs(steps);
    const int stepPercent = std::max(1, std::min(10, g_volumeScrollStep.load()));
    const int totalDelta = (up ? 1 : -1) * absSteps * stepPercent;
    const int appCmdDelta = up ? 2 : -2;

    // Avoid 0%->2% or 100%->98% overshoot when user configures a 1% volume step.
    float curScalar = 0.5f;
    if (std::abs(totalDelta) == 1 && GetSystemVolumeScalar(&curScalar)) {
        const int curPct = static_cast<int>(curScalar * 100.0f + 0.5f);
        if ((up && curPct <= 0) || (!up && curPct >= 100)) {
            AdjustSystemVolume(totalDelta);
            return;
        }
    }

    const int preAdjust = totalDelta - appCmdDelta;
    if (preAdjust != 0) {
        AdjustSystemVolume(preAdjust);
    }
    const SHORT cmd = up ? APPCOMMAND_VOLUME_UP : APPCOMMAND_VOLUME_DOWN;
    if (!PostVolumeAppCommand(cmd)) {
        AdjustSystemVolume(appCmdDelta);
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
    if (g_unloading.load(std::memory_order_acquire)) return false;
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
ULONGLONG g_lastTaskbarHookRetry = 0;

LRESULT CALLBACK InputSiteWindowProc_Hook(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_POINTERWHEEL && !g_unloading.load(std::memory_order_acquire)) {
        HWND root = GetAncestor(hwnd, GA_ROOT);
        if (IsTaskbarClassName(root) && DispatchTaskbarWheel(wParam)) {
            return 0;
        }
    }
    if (g_inputSiteWndProcOriginal) {
        return g_inputSiteWndProcOriginal(hwnd, uMsg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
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
    Wh_Log(L"[LumaBar] Hooked taskbar InputSite wndproc %p for WM_POINTERWHEEL", wndProc);
}

void InstallTaskbarScrollHooks() {
    HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (primary) {
        DWORD pid = 0;
        GetWindowThreadProcessId(primary, &pid);
        if (pid == GetCurrentProcessId()) {
            if (g_hookedPrimaryTaskbar != primary) {
                g_hookedPrimaryTaskbar = primary;
                WindhawkUtils::SetWindowSubclassFromAnyThread(primary, TaskbarScrollSubclassProc, 0);
                Wh_Log(L"[LumaBar] Subclassed primary taskbar %p for scroll control", primary);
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
                Wh_Log(L"[LumaBar] Subclassed secondary taskbar %p for scroll control", secondary);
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

// ---------- Mouse outside-click dismissal, visibility, and Control Center ----------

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
                PostMessageW(panel, kPanelOutsideClickMessage, 0, 0);
            }
        }
    }
    return CallNextHookEx(g_panelMouseHook, code, wParam, lParam);
}

void ToggleControlPanel() {
    HWND panelWindow = g_panelWindow.load();
    if (!panelWindow || !IsWindow(panelWindow)) return;

    const Settings settings = GetSettingsSnapshot();
    if (settings.showPanelWithControlCenter && g_controlCenterOpen) {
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
            g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
            CalculatePanelPosition(&g_panelTargetX, &g_panelTargetY);
            ApplyPanelRegions();
            SetPanelWindowsPosition(g_panelTargetX, g_panelTargetY, SWP_NOACTIVATE);
            InvalidateRect(panelWindow, nullptr, FALSE);
            UpdateWindow(panelWindow);
            g_lastPanelInteraction.store(GetTickCount64());
            return;
        }
        if (g_panelHiding) {
            g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
            ApplyPanelRegions();
            StartPanelAnimation(panelWindow, false);
        } else {
            BeginPanelHideAnimation(panelWindow);
        }
        return;
    }

    g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
    ApplyPanelRegions();
    StartPanelAnimation(panelWindow, false);
    g_lastPanelInteraction.store(GetTickCount64());
}

void ShowBrightnessOnlyPanel() {
    HWND panelWindow = g_panelWindow.load();
    if (!panelWindow || !IsWindow(panelWindow)) return;

    if (IsWindowVisible(panelWindow) && !g_panelHiding &&
        !g_panelBrightnessOnlyMode.load(std::memory_order_relaxed)) {
        KickIconAnimationTimer();
        InvalidateRect(panelWindow, nullptr, FALSE);
        g_lastPanelInteraction.store(GetTickCount64());
        return;
    }

    const bool wasBrightnessOnly = g_panelBrightnessOnlyMode.exchange(true, std::memory_order_relaxed);
    if (!wasBrightnessOnly) {
        ApplyPanelRegions();
    }
    if (IsWindowVisible(panelWindow) && !g_panelHiding) {
        KickIconAnimationTimer();
        InvalidateRect(panelWindow, nullptr, FALSE);
        g_lastPanelInteraction.store(GetTickCount64());
        return;
    }

    g_panelControlCenterManaged = false;
    g_panelSuppressedForControlCenter = false;
    g_panelCloseWhenControlCenterCloses = false;
    StartPanelAnimation(panelWindow, false);
    KickIconAnimationTimer();
    g_lastPanelInteraction.store(GetTickCount64());
}

void MaintainPanelVisibility() {
    HWND panel = g_panelWindow.load();
    if (g_panelControlCenterManaged && g_controlCenterOpen &&
        !g_panelSuppressedForControlCenter) {
        return;
    }
    if (!panel || !IsWindowVisible(panel) || g_panelAnimating || g_panelHiding ||
        g_draggingBrightness || g_draggingTemperature || GetCapture() == panel) {
        return;
    }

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
    static thread_local std::vector<wchar_t> pathBuffer(32768);
    DWORD pathLength = static_cast<DWORD>(pathBuffer.size());
    std::wstring baseName;
    if (QueryFullProcessImageNameW(process, 0, pathBuffer.data(), &pathLength)) {
        std::wstring fullPath(pathBuffer.data(), pathLength);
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
    if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") != 0) return false;

    wchar_t title[256]{};
    if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) <= 0) return false;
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
        if (g_panelSuppressedForControlCenter) return;
        HWND panelWindow = g_panelWindow.load();
        if (!g_panelControlCenterManaged) {
            g_panelControlCenterManaged = true;
            g_panelCloseWhenControlCenterCloses = true;
            g_panelBrightnessOnlyMode.store(false, std::memory_order_relaxed);
            if (panelWindow && IsWindow(panelWindow) &&
                (!IsWindowVisible(panelWindow) || g_panelHiding)) {
                StartPanelAnimation(panelWindow, false);
            }
        } else if (panelWindow && IsWindow(panelWindow) && !IsWindowVisible(panelWindow)) {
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

// ---------- Overlay window, exclusions, hotkeys, and main worker ----------

bool IsExcludedForegroundProcess(const std::vector<std::wstring>& exclusions) {
    if (exclusions.empty()) return false;
    HWND foregroundWindow = GetForegroundWindow();
    if (!foregroundWindow) return false;
    DWORD processId = 0;
    GetWindowThreadProcessId(foregroundWindow, &processId);
    if (processId == 0) return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) return false;
    static thread_local std::vector<wchar_t> pathBuffer(32768);
    DWORD pathLength = static_cast<DWORD>(pathBuffer.size());
    std::wstring processPath;
    if (QueryFullProcessImageNameW(process, 0, pathBuffer.data(), &pathLength)) {
        processPath.assign(pathBuffer.data(), pathLength);
    }
    CloseHandle(process);
    if (processPath.empty()) return false;

    for (const auto& excludedPath : exclusions) {
        if (CompareStringOrdinal(processPath.c_str(), -1,
                                 excludedPath.c_str(), -1, TRUE) == CSTR_EQUAL) {
            return true;
        }
    }
    return false;
}

bool GetVirtualScreenRect(RECT* rect) {
    if (!rect) return false;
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

bool RegisterDimmerHotkey(HWND hwnd, int id, UINT modifiers, UINT virtualKey,
                          PCWSTR description) {
    if (RegisterHotKey(hwnd, id, modifiers, virtualKey)) {
        Wh_Log(L"[LumaBar] Registered global shortcut: %ls", description);
        return true;
    }
    Wh_Log(L"[LumaBar] Could not register global shortcut %ls (error %lu)",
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
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_HOTKEY:
            if (wParam == kBrighterHotkeyId) {
                AdjustRuntimeDimAmount(-kDimKeyStep);
                ShowBrightnessOnlyPanel();
                return 0;
            }
            if (wParam == kDarkerHotkeyId) {
                AdjustRuntimeDimAmount(kDimKeyStep);
                ShowBrightnessOnlyPanel();
                return 0;
            }
            if (wParam == kEmergencyHotkeyId || wParam == kToggleHotkeyId) {
                const bool enabled = !g_manualEnabled.load();
                g_manualEnabled.store(enabled);
                Wh_Log(L"[LumaBar] Display effects %ls via hotkey", enabled ? L"enabled" : L"disabled");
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
                    KickIconAnimationTimer();
                    InvalidateRect(panelWindow, nullptr, FALSE);
                }
                Wh_Log(L"[LumaBar] Color temperature reset to Off via hotkey");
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
                    const int scrollStep = std::max(1, std::min(10, g_scrollDimStep.load()));
                    AdjustRuntimeDimAmount(-steps * scrollStep);
                    ShowBrightnessOnlyPanel();
                }
            } else {
                g_volumeWheelAccum += delta;
                const int steps = g_volumeWheelAccum / WHEEL_DELTA;
                if (steps != 0) {
                    g_volumeWheelAccum -= steps * WHEEL_DELTA;
                    HWND panelWindow = g_panelWindow.load();
                    if (panelWindow && IsWindowVisible(panelWindow)) {
                        HidePanelImmediately(panelWindow);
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
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool GetOverlayTargetRect(const Settings& settings, RECT* outRect) {
    if (!outRect || !GetVirtualScreenRect(outRect)) return false;
    if (settings.dimTaskbar) return true;

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT taskbarRect{};
    if (!taskbar || !GetWindowRect(taskbar, &taskbarRect) || IsRectEmpty(&taskbarRect)) {
        return true;
    }

    const int tbW = taskbarRect.right - taskbarRect.left;
    const int tbH = taskbarRect.bottom - taskbarRect.top;
    RECT trimmed = *outRect;
    if (tbW >= tbH) {
        if (taskbarRect.bottom >= outRect->bottom - 32 && taskbarRect.top > outRect->top) {
            trimmed.bottom = taskbarRect.top;
        } else if (taskbarRect.top <= outRect->top + 32 && taskbarRect.bottom < outRect->bottom) {
            trimmed.top = taskbarRect.bottom;
        }
    } else {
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

bool IsSystemShellForeground(HWND fg) {
    if (!fg) return true;
    if (fg == g_overlayWindow.load() || fg == g_panelWindow.load() || fg == g_panelBackdropWindow) {
        return true;
    }
    wchar_t cls[64]{};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0) {
        if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"ControlCenterWindow") == 0 ||
            _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
            return true;
        }
    }
    return false;
}

bool IsFullscreenForegroundWindow(HWND fg) {
    if (IsSystemShellForeground(fg)) return false;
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
    const Settings settings = GetSettingsSnapshot();
    const int dimAmount = g_hardwareBrightnessMode.load(std::memory_order_relaxed)
        ? 0
        : std::max(0, std::min(95, g_runtimeDimAmount.load()));
    const int temperature = g_runtimeTemperatureK.load();
    const bool anyEffect = dimAmount > 0 || temperature > 0;
    const bool excluded = settings.enabled && anyEffect &&
                          IsExcludedForegroundProcess(settings.excludedApps);
    const bool shouldBeVisible = settings.enabled && anyEffect &&
                                 g_manualEnabled.load() && !excluded;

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
            Wh_Log(L"[LumaBar] SetLayeredWindowAttributes failed: %lu", GetLastError());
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
    const bool gotRect = fgIsFullscreen
        ? GetVirtualScreenRect(&screenRect)
        : GetOverlayTargetRect(settings, &screenRect);
    if (!gotRect) {
        if (*visible) {
            ShowWindow(hwnd, SW_HIDE);
            *visible = false;
        }
        return;
    }

    const int width = screenRect.right - screenRect.left;
    const int height = screenRect.bottom - screenRect.top;
    const bool dimTaskbarChanged = !lastDimTaskbar || (*lastDimTaskbar != settings.dimTaskbar);
    const bool behindForeground = *visible && fg && !IsSystemShellForeground(fg) && IsWindowAbove(fg, hwnd);
    const bool hadToShowOrResize = !*visible || !*haveRect || !SameRect(screenRect, *lastRect) ||
                                   dimTaskbarChanged || behindForeground;

    BOOL positionResult = TRUE;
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
    }

    if (!positionResult) {
        Wh_Log(L"[LumaBar] SetWindowPos failed: %lu", GetLastError());
        ShowWindow(hwnd, SW_HIDE);
        *visible = false;
        return;
    }

    if (*visible) {
        UpdateWindow(hwnd);
        HWND panelWindow = g_panelWindow.load();
        if (hadToShowOrResize && panelWindow && IsWindowVisible(panelWindow)) {
            ApplyPanelWindowZOrder(g_panelAnimating && settings.panelRevealFromTaskbar);
        }
    }
}

DWORD WINAPI OverlayThreadProc(void*) {
    ScopedCom com;
    if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) {
        return 0;
    }

    HINSTANCE instance = GetModuleHandleW(nullptr);
    HCURSOR arrowCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = OverlayWindowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = arrowCursor;
    windowClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    windowClass.lpszClassName = kWindowClassName;

    ATOM registeredClass = RegisterClassExW(&windowClass);
    if (!registeredClass && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"[LumaBar] Overlay RegisterClassExW failed: %lu", GetLastError());
        return 0;
    }

    RECT screenRect{};
    if (!GetOverlayTargetRect(GetSettingsSnapshot(), &screenRect)) {
        screenRect = {0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kWindowClassName, L"LumaBar Overlay", WS_POPUP,
        screenRect.left, screenRect.top,
        std::max(1L, screenRect.right - screenRect.left),
        std::max(1L, screenRect.bottom - screenRect.top),
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) {
        Wh_Log(L"[LumaBar] Overlay CreateWindowExW failed: %lu", GetLastError());
        if (registeredClass) UnregisterClassW(kWindowClassName, instance);
        return 0;
    }
    g_overlayWindow.store(hwnd);

    WNDCLASSEXW backdropClass{};
    backdropClass.cbSize = sizeof(backdropClass);
    backdropClass.lpfnWndProc = PanelBackdropWindowProc;
    backdropClass.hInstance = instance;
    backdropClass.hCursor = arrowCursor;
    backdropClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    backdropClass.lpszClassName = kPanelBackdropWindowClassName;
    ATOM backdropClassAtom = RegisterClassExW(&backdropClass);
    if (!backdropClassAtom && GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        backdropClassAtom = 1;
    }
    g_panelBackdropClassAtom = backdropClassAtom;

    const Settings initialSettings = GetSettingsSnapshot();
    RefreshThemeCache(true);
    g_panelDpi = QueryTaskbarDpi();
    g_panelTransparentShadowMode = ShouldUseTransparentShadowPanel(initialSettings);
    g_panelShadowEnabled = initialSettings.panelShadow;
    g_panelFollowTranslucentWindows = initialSettings.followTranslucentWindowsSettings;
    g_panelSurfacePadding.store(
        (g_panelTransparentShadowMode && g_panelShadowEnabled) ? ScalePx(kBaseShadowPadding) : 0,
        std::memory_order_relaxed);

    if (g_panelTransparentShadowMode) {
        g_panelAcrylicAvailable = true;
        g_panelBackdropFollowMode = false;
    } else if (backdropClassAtom) {
        DWORD backdropExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
        DWORD backdropWindowStyle = WS_POPUPWINDOW;
        if (!initialSettings.followTranslucentWindowsSettings) {
            backdropExStyle |= WS_EX_NOACTIVATE;
            backdropWindowStyle = WS_POPUP;
        }
        g_panelBackdropWindow = CreateWindowExW(
            backdropExStyle, kPanelBackdropWindowClassName, L"LumaBar Backdrop",
            backdropWindowStyle, 0, 0, PanelWidth(), PanelHeight(),
            nullptr, nullptr, instance, nullptr);
        if (g_panelBackdropWindow) {
            ApplyPanelRegions();
            g_panelAcrylicAvailable = ApplyPanelAcrylicBackdrop(g_panelBackdropWindow);
            if (!g_panelAcrylicAvailable) {
                DestroyWindow(g_panelBackdropWindow);
                g_panelBackdropWindow = nullptr;
            } else {
                InvalidateRect(g_panelBackdropWindow, nullptr, TRUE);
                UpdateWindow(g_panelBackdropWindow);
            }
        }
        g_panelBackdropFollowMode = g_panelBackdropWindow
            ? initialSettings.followTranslucentWindowsSettings
            : !initialSettings.followTranslucentWindowsSettings;
    }

    WNDCLASSEXW panelContentClass{};
    panelContentClass.cbSize = sizeof(panelContentClass);
    panelContentClass.lpfnWndProc = ControlPanelWindowProc;
    panelContentClass.hInstance = instance;
    panelContentClass.hCursor = arrowCursor;
    panelContentClass.hbrBackground = nullptr;
    panelContentClass.lpszClassName = kPanelContentWindowClassName;
    ATOM panelContentClassAtom = RegisterClassExW(&panelContentClass);
    if (panelContentClassAtom || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        HWND createdPanel = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
            kPanelContentWindowClassName, L"LumaBar Controls", WS_POPUP,
            -PanelSurfacePadding(), -PanelSurfacePadding(),
            PanelSurfaceWidth(), PanelSurfaceHeight(),
            nullptr, nullptr, instance, nullptr);
        g_panelWindow.store(createdPanel);
        if (!createdPanel) {
            Wh_Log(L"[LumaBar] Control panel CreateWindowExW failed: %lu", GetLastError());
            UnregisterClassW(kPanelContentWindowClassName, instance);
        } else {
            ApplyPanelRegions();
            InvalidateRect(createdPanel, nullptr, FALSE);
            UpdateWindow(createdPanel);
        }
    } else {
        Wh_Log(L"[LumaBar] Control panel RegisterClassExW failed: %lu", GetLastError());
    }

    if (g_panelWindow.load()) {
        HMODULE hookModule = nullptr;
        const auto hookAddress = reinterpret_cast<LPCWSTR>(
            reinterpret_cast<ULONG_PTR>(&PanelOutsideClickMouseHook));
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               hookAddress, &hookModule)) {
            g_panelMouseHook = SetWindowsHookExW(WH_MOUSE_LL, PanelOutsideClickMouseHook,
                                                 hookModule, 0);
        }
        if (!g_panelMouseHook) {
            Wh_Log(L"[LumaBar] Outside-click hook install failed: %lu", GetLastError());
        }
    }

    RegisterConfiguredHotkeys(hwnd);
    InstallTaskbarScrollHooks();

    bool visible = false;
    BYTE appliedAlpha = 255;
    COLORREF appliedColor = RGB(0, 0, 0);
    RECT lastRect{};
    bool haveRect = false;
    bool lastDimTaskbar = false;
    UpdateOverlay(hwnd, &visible, &appliedAlpha, &appliedColor, &lastRect, &haveRect, &lastDimTaskbar);
    Wh_Log(L"[LumaBar] Started (pid=%lu, dpi=%u, acrylic=%d)",
           GetCurrentProcessId(), g_panelDpi, g_panelAcrylicAvailable ? 1 : 0);

    bool keepRunning = true;
    while (keepRunning) {
        const bool pendingHw = g_pendingHwBrightness.load(std::memory_order_relaxed) >= 0;
        const DWORD waitTimeout = (g_panelAnimating || AreSpringsAnimating() || pendingHw)
            ? 8 : kPollIntervalMs;
        const DWORD waitResult = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE,
                                                           waitTimeout, QS_ALLINPUT);
        if (waitResult == WAIT_OBJECT_0) break;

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
            Wh_Log(L"[LumaBar] MsgWaitForMultipleObjects failed: %lu", GetLastError());
            break;
        }

        if (keepRunning) {
            EnsureTaskbarScrollHooks();
            FlushPendingHardwareBrightness();
            UpdateOverlay(hwnd, &visible, &appliedAlpha, &appliedColor, &lastRect, &haveRect, &lastDimTaskbar);
            SynchronizeControlCenterPanel();
            MaintainPanelVisibility();
        }
    }

    g_unloading.store(true, std::memory_order_release);
    ReleaseDeviceEnumerator();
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
        g_panelBackdropClassAtom = 0;
    }
    g_panelAcrylicAvailable = false;
    g_overlayWindow.store(nullptr);
    ShowWindow(hwnd, SW_HIDE);
    DestroyWindow(hwnd);
    if (registeredClass) UnregisterClassW(kWindowClassName, instance);

    Wh_Log(L"[LumaBar] Stopped.");
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
#if !defined(WH_EDITING) && (defined(__clang__) || defined(__GNUC__))
    __asm__ __volatile__("" : : "r"(&InternalWhModPtr) : "memory");
#endif

    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) || sessionId == 0) {
        return FALSE;
    }

    SetLastError(ERROR_SUCCESS);
    g_instanceMutex = CreateMutexW(nullptr, FALSE,
        L"Local\\WindhawkDimmerOverlayExclusions_3D872A1E");
    if (!g_instanceMutex) return FALSE;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    g_unloading.store(false, std::memory_order_release);
    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, OverlayThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_instanceMutex);
        g_instanceMutex = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    g_unloading.store(true, std::memory_order_release);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) {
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
}
