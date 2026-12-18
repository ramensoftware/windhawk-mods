// ==WindhawkMod==
// @id              halo-island
// @name            HaloIsland
// @description     A GPU Liquid Glass Dynamic Island for Windows 11 with modular dashboards, VelunaMusic companion bridge, and taskbar dock.
// @version         1.0.0
// @author          Silo
// @github          https://github.com/siloneedsleep
// @include         windhawk.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -ld3d11 -ldcomp -ldwmapi -ldxgi -lgdi32 -lole32 -loleaut32 -lshell32 -luuid -luser32 -lshcore -ld2d1 -ldwrite -lruntimeobject -lwindowsapp -lwindowscodecs -lsetupapi -lwinhttp -lpdh -lwinmm
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# HaloIsland

**HaloIsland** brings a GPU-accelerated **Liquid Glass Dynamic Island** to Windows 11, combining real-time `Windows.Graphics.Capture` refraction, G2 continuous superellipse geometry, 15+ modular desktop dashboards, taskbar docking, and a native **VelunaMusic** companion bridge inside an isolated Windhawk tool process.

## What Makes HaloIsland Distinct
- **Real GPU Liquid Glass & Motion Physics**: Captures the live desktop behind the pill via `Windows.Graphics.Capture` (polled synchronously on the render thread), applies 16-bit float Gaussian blur, aligned 3-channel RGB chromatic edge refraction, dithered anti-banding, Fresnel specular rim lighting, pointer-reactive highlights, G2 continuous corners, velocity-coupled elastic spring deformation, a triple-helix Comet progress scrubber, and momentum-driven vinyl artwork (`DiscMotion`).
- **Modular Multi-Tab Desktop Hub**: Hosts media transport & multi-source switching, 24-band WASAPI FFT audio visualizers (`Bars`, `Orb`, `Plasma`, `Led`), synced karaoke lyrics with disk caching and Bluetooth latency profiles, monthly calendar, weather, hardware monitor (CPU, GPU, RAM, Disk, Network) + compact game overlay, drag-and-drop File Tray shelf, Quick Lookup, Pomodoro focus timer, toast notifications, clipboard previews, Bluetooth battery alerts, volume/brightness/battery/Caps Lock HUDs, Do Not Disturb, and mic/camera privacy indicators.
- **Native VelunaMusic Companion Bridge**: Connects lazily over local Named Pipe `\\.\pipe\veluna_halo_v1` (verified via SQOS, same-session/same-user SID, and `VelunaMusic.exe` server identity) when [VelunaMusic](https://github.com/siloneedsleep/VelunaMusic) is running—unlocking zero-network synced karaoke lyrics, tactile **Like**, **Shuffle**, **Repeat**, and **Up Next** queue controls directly on the island, instant album-accent & custom avatar sync, and **Minimize-to-Island** handoff. Automatically sleeps at 0% CPU and falls back to standard Windows SMTC + LRCLIB when VelunaMusic is closed.
- **Dedicated Tool-Mod Process Isolation**: Runs exclusively in a dedicated `windhawk.exe` tool-mod process—never injecting into `explorer.exe` or other applications. If you also want window minimize/restore/close animations, install `windows-animations` separately with zero conflicts.
- **Bilingual Interface (`English` & `Tiếng Việt`)**: Automatically matches your Windows UI language or lets you choose English (`en`) or Vietnamese (`vi`) explicitly.

## Network & Privacy Disclosure
HaloIsland contacts external services only for optional online features, each of which can be disabled in Settings:
- **Weather (`https://wttr.in`)**: Sends `GET /?format=j1` (or `/<city>?format=j1`) 3 seconds after startup and every 15 minutes thereafter. When `Modules.WeatherCity` is empty, `wttr.in` infers approximate city from your IP address. Disable via **Modules -> Weather**.
- **Synced Lyrics (`https://lrclib.net`)**: Sends the active track title and artist to `/api/get` and `/api/search` when a track changes and is not already cached locally (skipped whenever VelunaMusic provides lyrics over local IPC). Disable via **Modules -> Synced lyrics**.
- **Quick Lookup (`https://api.dictionaryapi.dev`, `https://en.wikipedia.org`, `https://en.wiktionary.org`)**: Sends only the word/phrase you explicitly type or select when pressing the Quick Lookup hotkey (`Ctrl+Alt+Space`). Disable via **Modules -> Quick Lookup**.

## Permissions & Notes
- **Screen Capture Exclusion**: While GPU Liquid Glass is enabled, the HUD window sets `WDA_EXCLUDEFROMCAPTURE` so `Windows.Graphics.Capture` does not capture the island itself in a feedback loop. As a result, the island is hidden from screenshots and screen recordings.
- **Transparency Effects**: Keep Windows *Settings -> Personalization -> Colors -> Transparency effects* enabled for DWM Acrylic fallback and glass depth.
- **Toast Notifications**: To mirror Windows toast notifications on the island, enable *Settings -> Privacy & security -> Notifications -> Notification access* if prompted by Windows.
- **Click-Through Safety**: The HUD window toggles `WS_EX_TRANSPARENT` dynamically outside the visible pill bounds and supports `Ctrl` hover click-through so underlying titlebars and close (`X`) buttons remain accessible at all times.

## Credits & Acknowledgments
HaloIsland builds upon open-source concepts and MIT-licensed Windhawk mod foundations from:
- **Himanshu (`devcode90`)** — modular Dynamic Island state architecture, SMTC/LRCLIB/WASAPI workers, and desktop utility modules (*Dynamic Island for Windows*).
- **usho** — DirectComposition / WGC Liquid Glass refraction shaders, G2 superellipse corner math, Comet scrubber dynamics, and `DiscMotion` physics (*Island Media Controls*).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Appearance:
  - Position: top-center
    $name: Island position
    $description: Screen edge or taskbar anchor position for the island.
    $options:
    - top-center: Top center
    - top-left: Top left
    - top-right: Top right
    - bottom-center: Bottom center
    - bottom-left: Bottom left
    - bottom-right: Bottom right
    - taskbar-dock: Docked to taskbar
  - SizeScale: "1.0"
    $name: Island scale
    $description: Overall size multiplier for the island.
    $options:
    - "0.75": 75%
    - "0.85": 85%
    - "1.0": 100% (default)
    - "1.15": 115%
    - "1.3": 130%
    - "1.5": 150%
  - TargetMonitor: primary
    $name: Target monitor
    $description: Choose which display hosts HaloIsland.
    $options:
    - primary: Primary monitor
    - follow: Follow cursor
    - "1": Monitor 1
    - "2": Monitor 2
    - "3": Monitor 3
  - AutoDpiScale: true
    $name: Automatic DPI scaling
    $description: Automatically scale the island to match the target monitor DPI.
  - ShapeStyle: pill
    $name: Island shape
    $description: Outer silhouette style of the island.
    $options:
    - pill: G2 Floating Pill (default)
    - w11: Windows 11 Flyout
    - notch: Top Edge Notch
  - OffsetX: 0
    $name: Horizontal offset (px)
    $description: Shift the island left (negative) or right (positive).
  - OffsetY: 0
    $name: Vertical offset (px)
    $description: Shift the island up (negative) or down (positive).
  - SeparateExpandedOffsetY: false
    $name: Separate vertical offset when expanded
    $description: Use an independent vertical offset while the island is expanded.
  - OffsetYExpanded: 0
    $name: Expanded vertical offset (px)
    $description: Applied when Separate vertical offset when expanded is enabled.
  - BorderMergedMode: false
    $name: Flush screen-edge merge
    $description: Dock flush against the top screen border without an air gap.
  - FontFamily: ""
    $name: Custom font family
    $description: Leave empty to use Segoe UI Variable Display.
- Themes:
  - ThemePreset: obsidian
    $name: Color theme preset
    $description: Select a built-in palette or choose Custom to use the hex colors below.
    $options:
    - obsidian: Obsidian (default)
    - graphite: Graphite
    - slate: Slate
    - nord: Nord
    - evergreen: Evergreen
    - espresso: Espresso
    - plum: Plum
    - porcelain: Porcelain (light)
    - custom: Custom
  - LiquidGlass: true
    $name: Liquid Glass optics (WGC + GPU)
    $description: Enable live Windows.Graphics.Capture blur and RGB chromatic edge refraction on the GPU.
  - BackdropMaterial: acrylic
    $name: Fallback DWM backdrop
    $description: Used when Liquid Glass WGC capture is disabled or unavailable.
    $options:
    - none: Solid (no blur)
    - blur: DWM Blur
    - acrylic: DWM Acrylic
  - BackdropTint: 55
    $name: Backdrop tint strength (%)
    $description: Tint intensity over the translucent glass backdrop (0-100).
  - BackdropFillOpacity: 45
    $name: Surface fill opacity (%)
    $description: Base fill opacity of the island glass layer (0-100).
  - PillOpacity: 96
    $name: Overall island opacity (%)
    $description: Master opacity of the island shell (35-100).
  - TintIntensity: 72
    $name: Album color wash intensity (%)
    $description: Strength of the dynamic color wash extracted from album artwork (0-100).
  - AccentMode: auto
    $name: Accent color source
    $description: Source for active icons, visualizers, and progress highlights.
    $options:
    - auto: Automatic from artwork
    - system: Windows accent color
    - custom: Custom hex color
  - CustomAccentHex: "#4CC9F0"
    $name: Custom accent hex
    $description: Hex color used when Accent color source is set to Custom.
  - MaterialDepth: true
    $name: Surface depth sheen
    $description: Render subtle top-down specular depth shading across the glass surface.
  - DropShadow: true
    $name: Soft ambient shadow
    $description: Render a multi-pass soft drop shadow beneath the island.
  - AccentBloom: 100
    $name: Accent glow bloom (%)
    $description: Intensity multiplier for ambient accent lighting (0-200).
  - TextScale: 100
    $name: Typography scale (%)
    $description: Scale text independently from the island geometry (70-160).
  - ContourBorder: default
    $name: Fresnel rim border
    $description: Outer specular rim style around the island contour.
    $options:
    - default: Default Fresnel rim
    - auto: Tint with active accent
    - borderless: Borderless
  - PillBgColor: "#08080A"
    $name: Custom background hex
    $description: Background hex color when using the Custom theme preset.
  - TextPrimaryColor: "#FFFFFF"
    $name: Custom primary text hex
    $description: Primary text hex color when using the Custom theme preset.
  - TextSecondaryColor: "#9B9BA5"
    $name: Custom secondary text hex
    $description: Secondary text hex color when using the Custom theme preset.
  - ContourBorderHex: "#1E1E22"
    $name: Custom border hex
    $description: Rim border hex color when using the Custom theme preset.
  - ClockAccentGlow: true
    $name: Idle clock glow
    $description: Render a subtle ambient glow behind the idle clock pill.
- Behavior:
  - AlwaysOnTop: true
    $name: Always on top
    $description: Keep the island above standard desktop windows.
  - ExpandOnHover: true
    $name: Expand on mouse hover
    $description: Automatically expand the active dashboard when hovering the pill.
  - AutoHideIdleSeconds: "0"
    $name: Auto-hide after inactivity
    $description: Hide the island after idle seconds (0 = always visible, -1 = event-only mode).
    $options:
    - "0": Always visible
    - "5": After 5 seconds
    - "10": After 10 seconds
    - "30": After 30 seconds
    - "-1": Event-only (hide when idle)
  - UnhideOnHover: true
    $name: Wake on anchor edge hover
    $description: Reveal the hidden island when moving the cursor to its anchor edge.
  - AutoHideFullscreen: true
    $name: Auto-hide in fullscreen apps
    $description: Hide the island and pause WGC capture while a fullscreen app or game is active.
  - AnimationStyle: default
    $name: Spring physics profile
    $description: Elasticity profile used for island morphing transitions.
    $options:
    - smooth: Smooth (critically damped)
    - default: Balanced (default)
    - bouncy: Bouncy
    - snappy: Snappy
  - AnimationSpeed: "1.0"
    $name: Animation speed multiplier
    $description: Speed factor for all spring morphing animations.
    $options:
    - "0.75": Slow (75%)
    - "1.0": Normal (100%)
    - "1.25": Fast (125%)
    - "1.5": Very fast (150%)
  - TargetFps: "0"
    $name: Target frame rate
    $description: Match the monitor refresh rate automatically or cap to a fixed FPS.
    $options:
    - "0": Automatic (match display Hz)
    - "60": 60 FPS
    - "120": 120 FPS
    - "144": 144 FPS
- Modules:
  - Language: auto
    $name: Interface language
    $description: Display language for HUD labels and context menus.
    $options:
    - auto: Automatic (follow Windows)
    - en: English
    - vi: Vietnamese (Tiếng Việt)
  - VelunaIntegration: true
    $name: VelunaMusic ecosystem bridge
    $description: Connect lazily to VelunaMusic via local Named Pipe for zero-latency synced lyrics, Like/Shuffle/Repeat controls, Up Next queue, custom avatar sync, and Minimize-to-Island handoff. Falls back to SMTC when closed.
  - Media: true
    $name: Media controller (SMTC)
    $description: Display now-playing artwork, transport controls, and multi-source switcher.
  - MediaAutoExpand: false
    $name: Auto-expand on track change
    $description: Briefly expand the media dashboard when a new track starts playing.
  - MediaExpandBlocklist: ""
    $name: Auto-expand keyword blocklist
    $description: Comma-separated keywords (e.g. tiktok, shorts) excluded from track-change auto-expand.
  - ExpandedMediaAnim: true
    $name: Expanded track-change transitions
    $description: Animate title slide and album artwork flip when tracks change.
  - PillCoverAnim: true
    $name: Spinning vinyl artwork (DiscMotion)
    $description: Spin the collapsed circular album cover with angular momentum on play, pause, and skip.
  - ProgressStyle: slim
    $name: Media scrubber style
    $description: Visual style for the expanded media timeline scrubber.
    $options:
    - slim: Liquid Glass Comet (default)
    - wavy: Smooth wave
    - squiggle: Squiggle wave
    - bar: Clean bar
  - SpectrumStyle: bars
    $name: Audio spectrum visualizer
    $description: Real-time 24-band WASAPI loopback visualizer style.
    $options:
    - bars: Spectrum bars
    - orb: Radial orb
    - plasma: Dual plasma wave
    - led: Peak-hold LED matrix
  - Lyrics: true
    $name: Synced lyrics (VelunaMusic / LRCLIB)
    $description: Enable live synced lyrics tab and automatic LRCLIB fallback lookup.
  - LyricsVisualizer: true
    $name: Lyrics background visualizer
    $description: Render audio-reactive ambient glow behind the lyrics view.
  - KaraokeLyrics: true
    $name: Karaoke word sweep
    $description: Animate a smooth progressive highlight across the active lyric line.
  - KaraokeLetterGlow: true
    $name: Karaoke active line glow
    $description: Add subtle accent bloom around the currently sung line.
  - LyricsNeighborLinesVisible: true
    $name: Show neighboring lyric lines
    $description: Display previous and upcoming lines dimmed around the current line.
  - LyricsOffsetMs: 0
    $name: Lyrics timing offset - Speakers (ms)
    $description: Fine-tune lyric timing when outputting to wired speakers or headphones.
  - LyricsOffsetBluetoothMs: 0
    $name: Lyrics timing offset - Bluetooth (ms)
    $description: Fine-tune lyric timing when outputting to Bluetooth audio devices.
  - LyricsCache: true
    $name: Disk cache for LRCLIB lyrics
    $description: Cache fetched .lrc files locally for instant subsequent playback.
  - LyricsCacheMaxMB: "25"
    $name: Lyrics disk cache limit (MB)
    $description: Maximum disk space used for cached lyrics (0 = disable disk cache).
  - MediaTabLyrics: false
    $name: Immersive lyrics toggle in media tab
    $description: Show a quick button in the media card to morph into inline immersive lyrics.
  - Clipboard: true
    $name: Clipboard toast preview
    $description: Briefly preview copied text or images on the island.
  - StatusCountdownProgress: false
    $name: Transient alert countdown bar
    $description: Show a slim remaining-time progress bar on temporary alert pills.
  - Volume: true
    $name: Volume HUD
    $description: Display an animated volume pill when system audio level changes.
  - Brightness: true
    $name: Brightness HUD
    $description: Display a brightness pill when panel brightness changes.
  - Battery: true
    $name: Battery & charging alerts
    $description: Notify when power is plugged in or battery drops to low thresholds.
  - Progress: true
    $name: Task progress ring
    $description: Display progress percentage indicators when active.
  - CapsLock: true
    $name: Caps Lock / Num Lock indicator
    $description: Show a compact state pill when toggling Caps Lock or Num Lock.
  - Timer: true
    $name: Pomodoro focus timer
    $description: Enable 25/50-minute focus and 5-minute break timers from the context menu.
  - QuickLookup: true
    $name: Quick Lookup (Dictionary & Wikipedia)
    $description: Open an inline lookup search card via keyboard shortcut.
  - BluetoothIndicator: true
    $name: Bluetooth connection alerts
    $description: Show a pill when Bluetooth headphones, mice, or keyboards connect or disconnect.
  - BluetoothShowBattery: true
    $name: Show Bluetooth battery level
    $description: Read and display Bluetooth device battery percentage when reported.
  - DoNotDisturbIndicator: true
    $name: Do Not Disturb indicator
    $description: Show an alert when Windows Focus / Quiet Hours state changes.
  - NotificationRespectDnD: true
    $name: Suppress toast mirroring during Do Not Disturb
    $description: Silence island notification popups while Windows Do Not Disturb is active.
  - Weather: true
    $name: Weather dashboard (wttr.in)
    $description: Show live temperature in the idle strip and an expanded forecast tab.
  - WeatherCity: ""
    $name: Weather city
    $description: Leave empty for automatic IP location or enter a city name (e.g. London, Hanoi).
  - WeatherFahrenheit: false
    $name: Use Fahrenheit (F)
    $description: Display weather temperatures in Fahrenheit instead of Celsius.
  - HardwareMonitor: true
    $name: Hardware Monitor tab (CPU/GPU/RAM/Net)
    $description: Enable the real-time system telemetry dashboard tab.
  - GameOverlay: false
    $name: Compact performance HUD
    $description: Replace the idle strip with a live FPS, CPU, GPU, RAM, and Disk strip.
  - ShowMetricText: true
    $name: Show metric labels
    $description: Display metric names alongside numeric values in the performance HUD.
  - GameOverlayShowFps: true
    $name: Show FPS in performance HUD
  - GameOverlayShowCpu: true
    $name: Show CPU in performance HUD
  - GameOverlayShowGpu: true
    $name: Show GPU in performance HUD
  - GameOverlayShowRam: true
    $name: Show RAM in performance HUD
  - GameOverlayShowDisk: true
    $name: Show Disk in performance HUD
  - GameOverlayCompact: false
    $name: Ultra-compact performance HUD layout
  - FileTrayModule: true
    $name: Drag-and-drop File Tray shelf
    $description: Drop or paste files and snippets onto the island to stage and drag them into other apps.
  - FileTrayMaxItems: 10
    $name: Maximum File Tray items
    $description: Maximum number of staged items kept in the tray (1-25).
  - FileTrayPersist: true
    $name: Persist File Tray across restarts
    $description: Restore staged File Tray paths when Explorer restarts.
  - CalendarAccent: accent
    $name: Monthly calendar highlight color
    $options:
    - accent: Active island accent
    - red: Classic red
    - system: Windows accent color
  - ShowSeconds: false
    $name: Show seconds on clock
  - ClockFormat: system
    $name: Clock time format
    $options:
    - system: Follow Windows locale
    - 24h: 24-hour
    - 12h: 12-hour (AM/PM)
  - DateFormat: ""
    $name: Custom date format pattern
    $description: Leave empty for locale default or specify a Win32 date pattern (e.g. dd/MM/yyyy).
  - DateFirst: false
    $name: Show date before time
  - FirstDayOfWeek: system
    $name: Calendar first day of week
    $options:
    - system: Follow Windows locale
    - monday: Monday
    - sunday: Sunday
  - MediaPillClock: false
    $name: Show clock inside collapsed media pill
- Indicators:
  - PrivacyDots: true
    $name: Microphone & camera privacy dots
    $description: Display active privacy indicator dots when an app uses the mic or webcam.
  - PrivacyDotsMic: true
    $name: Show microphone activity dot
  - PrivacyDotsCam: true
    $name: Show camera activity dot
  - PrivacyDotsMicHex: "#FF9500"
    $name: Microphone dot hex color
  - PrivacyDotsCamHex: "#34C759"
    $name: Camera dot hex color
- Shortcuts:
  - HideShowEnabled: true
    $name: Enable show/hide island hotkey
  - HideShowModifiers: ctrl_alt
    $name: Show/hide hotkey modifiers
    $options:
    - ctrl_alt: Ctrl + Alt
    - ctrl_shift: Ctrl + Shift
    - alt_shift: Alt + Shift
    - win_alt: Win + Alt
    - ctrl_alt_shift: Ctrl + Alt + Shift
  - HideShowKey: D
    $name: Show/hide hotkey key
  - LookupModifiers: ctrl_alt
    $name: Quick Lookup hotkey modifiers
    $options:
    - ctrl_alt: Ctrl + Alt
    - ctrl_shift: Ctrl + Shift
    - alt_shift: Alt + Shift
    - win_alt: Win + Alt
    - ctrl_alt_shift: Ctrl + Alt + Shift
  - LookupKey: Space
    $name: Quick Lookup hotkey key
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
#include <windowsx.h>
#include <tlhelp32.h>
#include <inspectable.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dxgi1_2.h>
#include <dxgi1_3.h>
#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <shellapi.h>
#include <ole2.h>
#include <shlobj.h>
#include <shcore.h>
#include <sddl.h>
#include <setupapi.h>
#include <devpropdef.h>
#include <dbt.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <mmsystem.h>
#include <objbase.h>
#include <wrl/client.h>
#include <uiautomation.h>
#include <winhttp.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <windhawk_utils.h>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <exception>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Metadata.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

#if __has_include(<winrt/Windows.UI.Notifications.Management.h>) && \
    __has_include(<winrt/Windows.UI.Notifications.h>)
#define DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER 1
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#else
#define DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER 0
#endif

#if __has_include(<winrt/Windows.Devices.Enumeration.h>) && \
    __has_include(<winrt/Windows.Devices.Bluetooth.h>) && \
    __has_include(<winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>)
#define DYNAMIC_ISLAND_HAS_BLUETOOTH_WATCHER 1
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#else
#define DYNAMIC_ISLAND_HAS_BLUETOOTH_WATCHER 0
#endif

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

static constexpr PCWSTR kPropHaloSelfHudWindow = L"HaloIsland.SelfHudWindowV1";

static constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60,
    {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3,
    {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};
static constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2,
    {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};

struct HaloIGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window, REFIID riid, void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor, REFIID riid, void** result) = 0;
};

struct HaloIDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};

extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(
    IDXGIDevice* dxgiDevice,
    IInspectable** graphicsDevice);

static bool HaloIsNonInteractiveSessionProcess() {
    DWORD sessionId = 0;
    return !ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) || sessionId == 0;
}

static bool HaloIsNonWindowHostingHelperProcess() {
    std::wstring command = GetCommandLineW();
    std::transform(command.begin(), command.end(), command.begin(), towlower);
    static constexpr const wchar_t* kMarkers[] = {
        L"--type=renderer", L"--type=gpu-process", L"--type=utility",
        L"--type=crashpad-handler", L"--type=plugin", L"--type=ppapi",
        L"--type=zygote", L"--type=nacl-loader", L"--type=nacl-broker",
        L"--node-ipc", L"--headless", L"--embedded-browser-webview=1",
        L"--embedded-browser-edgeview=1",
    };
    return std::any_of(std::begin(kMarkers), std::end(kMarkers), [&](const wchar_t* m) {
        return command.find(m) != std::wstring::npos;
    });
}

static bool HaloIsExplorerExe() {
    wchar_t path[MAX_PATH] = {};
    const DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (len == 0 || len >= ARRAYSIZE(path)) return false;
    const wchar_t* slash = wcsrchr(path, L'\\');
    const wchar_t* exe = slash ? slash + 1 : path;
    return _wcsicmp(exe, L"explorer.exe") == 0;
}

static bool HaloIsShellExplorerProcess() {
    if (!HaloIsExplorerExe()) return false;
    const DWORD currentPid = GetCurrentProcessId();
    DWORD shellPid = 0;
    DWORD trayPid = 0;
    if (HWND shellWnd = GetShellWindow()) GetWindowThreadProcessId(shellWnd, &shellPid);
    if (HWND trayWnd = FindWindowW(L"Shell_TrayWnd", nullptr)) GetWindowThreadProcessId(trayWnd, &trayPid);
    return (shellPid == currentPid) || (trayPid == currentPid);
}

using Microsoft::WRL::ComPtr;
using namespace std::chrono_literals;

namespace HaloIslandHud {

constexpr wchar_t kWindowClass[] = L"Windhawk.HaloIsland";
constexpr UINT WM_APP_LAYOUT_CHANGED = WM_APP + 0x442;
constexpr UINT WM_APP_NEW_EVENT = WM_APP + 0x443;
constexpr UINT WM_APP_MOUSE_WAKE = WM_APP + 0x446;


constexpr UINT WM_APP_APPLY_HOTKEY = WM_APP + 0x447;
constexpr UINT WM_APP_APPLY_BACKDROP = WM_APP + 0x448;
constexpr int ID_HIDE_SHOW_HOTKEY = 1;
constexpr int ID_LOOKUP_HOTKEY = 2;
constexpr float kRenderPadX = 28.0f;
constexpr float kRenderPadY = 22.0f;
constexpr UINT kClipboardImageThumbMaxDim = 160;


namespace MediaLayout {
    constexpr float kExpandedWidth = 380.0f;
    constexpr float kExpandedHeight = 184.0f;


    constexpr float kSideLyricsWidth = 220.0f;

    constexpr float kScrubberY = 114.0f;
    constexpr float kScrubMargin = 24.0f;
    constexpr float kScrubBarLeftInset = 48.0f;
    constexpr float kScrubBarRightInset = 48.0f;

    constexpr float kScrubHitHalfHeight = 14.0f;
    constexpr float kScrubHitPadX = 6.0f;


    constexpr float kScrubInsetLeft = kScrubMargin + kScrubBarLeftInset;
    constexpr float kScrubInsetRight = kScrubMargin + kScrubBarRightInset;


    constexpr float kControlsY = 148.0f;
    constexpr float kControlSpacing = 64.0f;
    constexpr float kNavButtonRadius = 16.0f;
    constexpr float kPlayButtonRadius = 22.0f;


    constexpr float kControlHitPad = 6.0f;


    constexpr float kArtInsetX = 24.0f;
    constexpr float kArtInsetY = 20.0f;
    constexpr float kArtSize = 64.0f;


    constexpr float kExpandedMinHeight = 60.0f;


    constexpr float kDockLeft = 20.0f;
    constexpr float kDockHeight = 30.0f;
    constexpr float kDockSlot = 26.0f;
    constexpr float kDockGap = 2.0f;
    constexpr float kDockPad = 2.0f;
    constexpr float kDockIcon = 16.0f;
    constexpr float kDockHitMin = 28.0f;
    constexpr int kDockMaxSlots = 3;
    constexpr double kDockSlideSec = 0.30;


    constexpr float kSwitchShift = 14.0f;
    constexpr double kSwitchOutSec = 0.17;
    constexpr double kSwitchInSec = 0.24;
    constexpr double kSwitchHoldTimeoutSec = 1.5;

    constexpr float DockWidth(int slots) {
        return slots <= 0 ? 0.0f
                          : kDockPad * 2.0f + slots * kDockSlot + (slots - 1) * kDockGap;
    }
    constexpr float DockSlotLeft(int slot) {
        return kDockLeft + kDockPad + slot * (kDockSlot + kDockGap);
    }
}


namespace ImmersiveLayout {


    constexpr float kBtnInsetRight = 24.0f;
    constexpr float kBtnRadius = 14.0f;
    constexpr float kBtnHitPad = 6.0f;


    constexpr float kArtLeft = 38.0f;
    constexpr float kArtTop = 12.0f;
    constexpr float kArtSize = 26.0f;
    constexpr float kHeaderTextLeft = kArtLeft + kArtSize + 10.0f;
    constexpr float kHeaderRightPad = 38.0f;


    constexpr float kLyricsTop = 42.0f;
    constexpr float kLyricsBottom = 112.0f;
    constexpr float kPadX = 34.0f;
    constexpr float kLinePitch = 25.0f;
    constexpr float kOuterPitch = 14.0f;


    constexpr float kPlayerScale = 0.90f;
    constexpr float kPlayerPivotY = 176.0f;

    constexpr double kFadeSec = 0.32;
    constexpr float kSpringStiffness = 190.0f;
    constexpr float kSpringDamping = 26.0f;
}
std::atomic<bool> g_immersiveLyrics{false};
std::atomic<bool> g_hoveredLyricsBtn{false};
std::atomic<float> g_immersiveMixPub{0.0f};


namespace FileTrayLayout {
    constexpr float kPadX = 26.0f;
    constexpr float kListTop = 46.0f;
    constexpr float kListBottomInset = 16.0f;
    constexpr float kRowHeight = 30.0f;
    constexpr float kRowGap = 6.0f;

    constexpr float kRemoveBtnSize = 18.0f;
    constexpr float kRemoveBtnMargin = 7.0f;
    constexpr float kClearBtnSize = 24.0f;
    constexpr float kClearBtnTop = 16.0f;
    constexpr float kPasteBtnGap = 4.0f;

    constexpr int VisibleRowCapacity(float contentHeight) {
        const float span = contentHeight - kListBottomInset - kListTop + kRowGap;
        const int capacity = static_cast<int>(span / (kRowHeight + kRowGap));
        return capacity < 1 ? 1 : capacity;
    }
}


namespace IdleStripLayout {
    constexpr float kPadX = 14.0f;
    constexpr float kSlotGap = 9.0f;
    constexpr float kDividerWidth = 1.0f;
    constexpr float kDividerInsetY = 9.0f;


    constexpr float kPrivacyReserve = 18.0f;

    constexpr float kHeight = 36.0f;


    constexpr float kMinWidth = 72.0f;
    constexpr float kMaxWidth = 280.0f;


    constexpr float kWidthQuantum = 2.0f;
}


namespace MediaPillLayout {
    constexpr float kBaseWidth = 150.0f;
    constexpr float kClockPadLeft = 14.0f;
    constexpr float kSlotGap = 9.0f;
    constexpr float kDividerWidth = 1.0f;
    constexpr float kDividerInsetY = 10.0f;
    constexpr float kWidthQuantum = 2.0f;
}


namespace GameOverlayLayout {
    struct Metrics {
        float padX;
        float padY;
        float cardW;
        float gap;
        float fpsW;
        float fpsGap;
        float radius;
        float height;
    };


    constexpr Metrics For(bool compact) {
        return compact ? Metrics{10.0f,  9.0f, 62.0f, 6.0f, 74.0f, 7.0f,  9.0f, 56.0f}
                       : Metrics{12.0f, 11.0f, 74.0f, 7.0f, 88.0f, 8.0f, 10.0f, 68.0f};
    }

    constexpr float kMinWidth = 140.0f;

    constexpr float Width(bool compact, bool showFps, int metricCount) {
        const Metrics m = For(compact);
        float w = m.padX * 2.0f;
        if (showFps) {
            w += m.fpsW + m.fpsGap;
        }
        if (metricCount > 0) {
            w += static_cast<float>(metricCount) * m.cardW +
                 static_cast<float>(metricCount - 1) * m.gap;
        }
        return w < kMinWidth ? kMinWidth : w;
    }
}


std::atomic<unsigned> g_mediaHitSeq{0};
std::atomic<float> g_mediaHitLeft{0.0f};
std::atomic<float> g_mediaHitTop{0.0f};
std::atomic<float> g_mediaHitRight{0.0f};
std::atomic<float> g_mediaHitBottom{0.0f};
std::atomic<float> g_mediaHitScale{1.0f};
std::atomic<float> g_mediaHitTrim{0.0f};
std::atomic<unsigned long long> g_mediaHitStamp{0};

struct MediaContentPoint {
    bool valid = false;
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};


enum class IslandKind {
    Idle,
    Media,
    Progress,
    Clipboard,
    Notification,
    Volume,
    Brightness,
    BatteryLow,
    CapsLock,
    Device,
    Bluetooth,
    Timer,
    DoNotDisturb,
    Split,
    Lookup,
};

enum class BluetoothDeviceCategory {
    Headphones,
    Speaker,
    Mouse,
    Keyboard,
    Phone,
    Generic,
};

enum class Position {
    TopCenter,
    TopLeft,
    TopRight,
    BottomCenter,
    BottomLeft,
    BottomRight,
    TaskbarDock,
};


constexpr bool IsBottomPosition(Position position) {
    return position == Position::BottomCenter ||
           position == Position::BottomLeft ||
           position == Position::BottomRight ||
           position == Position::TaskbarDock;
}

enum class AccentMode {
    Auto,
    System,
    Custom,
};

enum class AnimationStyle {
    Smooth,
    Default,
    Bouncy,
    Snappy,
};

enum class ProgressStyle {
    Slim,
    Wavy,
    Squiggle,
    Bar,
};

enum class SpectrumStyle {
    Bars,
    Orb,
    Plasma,
    Led,
};

constexpr int kSpectrumBands = 24;

enum class CalendarAccentMode {
    Red,
    Accent,
    System,
};


enum class ThemePreset {
    Obsidian,
    Graphite,
    Slate,
    Nord,
    Evergreen,
    Espresso,
    Plum,
    Porcelain,
    Custom,
};


struct ThemePalette {
    const wchar_t* id;
    const wchar_t* label;
    const wchar_t* bg;
    const wchar_t* fg;
    const wchar_t* sec;
    const wchar_t* border;
};

static constexpr ThemePalette kThemePalettes[] = {
    {L"obsidian",  L"Obsidian (default)", L"#08080A", L"#FFFFFF", L"#9B9BA5", L"#1E1E22"},
    {L"graphite",  L"Graphite",           L"#1C1C1E", L"#FFFFFF", L"#A8A8AE", L"#323236"},
    {L"slate",     L"Slate",              L"#111721", L"#E9EEF6", L"#92A2B8", L"#232C3A"},
    {L"nord",      L"Nord",               L"#2E3440", L"#ECEFF4", L"#A7B0C0", L"#3B4252"},
    {L"evergreen", L"Evergreen",          L"#0C1512", L"#E4F1EA", L"#8CAE9D", L"#1A2A23"},
    {L"espresso",  L"Espresso",           L"#1A1512", L"#F6EEE7", L"#B7A395", L"#2E2420"},
    {L"plum",      L"Plum",               L"#16111C", L"#F1EAF6", L"#AC9BB9", L"#281F33"},
    {L"porcelain", L"Porcelain (light)",  L"#F5F6F8", L"#14161A", L"#5B6270", L"#D8DBE1"},
};


static constexpr int kCustomThemeIndex = static_cast<int>(ARRAYSIZE(kThemePalettes));


static constexpr const wchar_t* kThemeValueName = L"ColorThemeV2";
static constexpr const wchar_t* kLegacyThemeValueName = L"ColorTheme";


static constexpr UINT kThemeMenuIdBase = 20;


inline int ThemeIndexFromId(std::wstring_view id) {
    auto iequals = [](std::wstring_view a, std::wstring_view b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i) {
            if (towlower(a[i]) != towlower(b[i])) return false;
        }
        return true;
    };

    for (int i = 0; i < kCustomThemeIndex; ++i) {
        if (iequals(id, kThemePalettes[i].id)) return i;
    }
    if (iequals(id, L"custom")) return kCustomThemeIndex;

    if (iequals(id, L"oled-black")) return 0;
    if (iequals(id, L"fluent") ||
        iequals(id, L"mica") ||
        iequals(id, L"dark-gray")) return 1;
    if (iequals(id, L"midnight-blue")) return 2;
    if (iequals(id, L"deep-purple")) return 6;
    return -1;
}


enum class BackdropMaterial {
    None,
    Blur,
    Acrylic,
};

enum class ContourBorderMode {
    Default,
    Auto,
    Borderless,
};

struct Settings {
    Position position = Position::TopCenter;
    int targetMonitor = 0;
    int offsetX = 0;
    int offsetY = 0;
    bool separateExpandedOffsetY = false;
    int offsetYExpanded = 0;
    float sizeScale = 1.0f;
    float baseSizeScale = 1.0f;
    std::wstring fontFamily;
    AccentMode accentMode = AccentMode::Auto;
    D2D1_COLOR_F customAccent = D2D1::ColorF(0x4cc9f0);
    int targetFps = 0;
    AnimationStyle animationStyle = AnimationStyle::Default;
    ProgressStyle progressStyle = ProgressStyle::Slim;
    SpectrumStyle spectrumStyle = SpectrumStyle::Bars;
    bool expandedMediaAnim = false;
    bool pillCoverAnim = false;
    float animationSpeed = 1.0f;
    bool media = true;
    bool mediaAutoExpand = false;
    bool clipboard = true;
    bool statusCountdownProgress = false;
    bool battery = true;
    bool progress = true;
    bool volume = true;
    bool brightness = true;
    CalendarAccentMode calendarAccent = CalendarAccentMode::Accent;
    bool privacyDots = true;
    bool privacyDotsMic = true;
    bool privacyDotsCam = true;
    bool privacyDotsPulse = true;


    bool capsLock = true;
    bool timerEnabled = true;
    bool hideShowHotkeyEnabled = true;
    UINT hideShowModifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
    UINT hideShowVk = 'D';


    bool quickLookup = false;
    UINT lookupModifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
    UINT lookupVk = VK_SPACE;
    bool bluetoothIndicator = true;
    bool bluetoothShowBattery = true;
    D2D1_COLOR_F privacyDotsMicHex = D2D1::ColorF(1.0f, 0.584f, 0.0f, 1.0f);
    D2D1_COLOR_F privacyDotsCamHex = D2D1::ColorF(0.133f, 0.776f, 0.239f, 1.0f);
    float tintOpacity = 0.72f;
    float pillOpacity = 0.96f;
    bool gameOverlay = false;
    bool showMetricText = true;
    bool weather = true;
    std::wstring weatherCity;
    bool weatherFahrenheit = false;
    bool lyrics = false;
    bool lyricsVisualizer = true;
    bool karaokeLyrics = true;
    bool karaokeLetterGlow = true;
    bool lyricsNeighborLinesVisible = false;
    int lyricsOffsetMs = 0;
    int lyricsOffsetBtMs = 0;
    bool collapsedLyrics = false;
    bool lyricsPinnedFirst = false;
    bool lyricsCache = true;
    int lyricsCacheMaxMB = 25;
    bool mediaTabLyrics = false;
    int autoHideIdleSeconds = 0;
    bool autoHideFullscreen = true;
    bool borderMergedMode = false;
    bool unhideOnHover = true;
    bool alwaysOnTop = true;
    bool expandOnHover = true;
    bool autoDpiScale = true;
    bool w11Style = false;
    bool notchStyle = false;

    ThemePreset themePreset = ThemePreset::Obsidian;
    D2D1_COLOR_F pillBgColor = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f);
    D2D1_COLOR_F textPrimaryColor = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
    D2D1_COLOR_F textSecondaryColor = D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f);
    ContourBorderMode contourBorderMode = ContourBorderMode::Default;
    bool contourBorderEnabled = true;
    D2D1_COLOR_F contourBorderColor = D2D1::ColorF(0.200f, 0.200f, 0.220f, 1.0f);
    bool clockAccentGlow = true;
    bool privacyDotsEnabled = true;
    bool privacyDotPulsing = true;
    D2D1_COLOR_F micDotColor = D2D1::ColorF(1.0f, 0.584f, 0.0f, 1.0f);
    D2D1_COLOR_F camDotColor = D2D1::ColorF(0.204f, 0.780f, 0.349f, 1.0f);
    bool hardwareMonitorModule = true;
    bool doNotDisturbIndicator = true;
    bool notificationRespectDnD = true;


    bool materialDepth = true;
    bool dropShadow = true;
    float accentBloom = 1.0f;
    float textScale = 1.0f;
    bool liquidGlass = true;
    BackdropMaterial backdropMaterial = BackdropMaterial::Acrylic;
    float backdropTint = 0.55f;
    float backdropFillAlpha = 0.45f;


    bool showSeconds = false;
    bool use24HourClock = false;
    bool clockFollowSystem = true;
    std::wstring dateFormat;
    bool mediaPillClock = false;
    bool dateFirst = false;
    int firstDayOfWeek = -1;


    std::wstring language = L"auto";
    bool velunaIntegration = true;


    bool fileTrayModule = false;
    int fileTrayMaxItems = 10;
    bool fileTrayPersist = true;


    std::vector<std::wstring> mediaExpandBlocklist;


    bool gameOverlayShowFps = true;
    bool gameOverlayShowCpu = true;
    bool gameOverlayShowGpu = true;
    bool gameOverlayShowRam = true;
    bool gameOverlayShowDisk = true;
    bool gameOverlayCompact = false;
};

struct BitmapPixels {
    std::vector<uint8_t> bgra;
    UINT width = 0;
    UINT height = 0;
    uint64_t generation = 0;
    D2D1_COLOR_F sampledAccent = D2D1::ColorF(0x4cc9f0);
};


class PixelsRef {
   public:
    PixelsRef() = default;
    explicit PixelsRef(BitmapPixels&& p)
        : p_(std::make_shared<const BitmapPixels>(std::move(p))) {}

    explicit operator bool() const { return p_ && !p_->bgra.empty(); }
    const BitmapPixels* operator->() const { return p_ ? p_.get() : &Empty(); }
    const BitmapPixels& operator*() const { return *operator->(); }

   private:
    static const BitmapPixels& Empty() {
        static const BitmapPixels e{};
        return e;
    }
    std::shared_ptr<const BitmapPixels> p_;
};

struct MediaSnapshot {
    bool available = false;
    bool playing = false;
    std::wstring title;
    std::wstring artist;
    std::wstring albumTitle;
    std::wstring sourceAppUserModelId;
    std::wstring sourceName;
    std::wstring sourceBadge;
    PixelsRef art;
    PixelsRef lowDetailWash;
    PixelsRef sourceIcon;
    uint64_t artGeneration = 0;
    uint64_t sourceIconGeneration = 0;
    double artChangedAt = 0.0;
    double titleChangedAt = 0.0;
    int64_t positionTicks = 0;
    int64_t endTicks = 0;
    int64_t lastUpdatedTicks = 0;
};


struct MediaSourceInfo {
    std::wstring aumid;
    std::wstring name;
    std::wstring badge;
    bool playing = false;
    PixelsRef icon;
};

struct ClipboardSnapshot {
    bool active = false;
    bool image = false;
    std::wstring text;
    std::wstring appName;
    PixelsRef appIcon;
    PixelsRef imagePreview;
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
    PixelsRef icon;
    double expiresAt = 0.0;
};

struct VolumeSnapshot {
    bool active = false;
    int percent = 0;
    bool muted = false;
    std::wstring deviceName;
    double expiresAt = 0.0;
    float displayPercent = 0.0f;
};

struct BrightnessSnapshot {
    bool active = false;
    int percent = 0;
    double expiresAt = 0.0;
};

struct CapsLockSnapshot {
    bool active = false;
    bool capsOn = false;
    bool numOn = false;
    bool isNumEvent = false;
    double expiresAt = 0.0;
};

struct TimerSnapshot {
    bool active = false;
    bool running = false;
    bool isBreak = false;
    int totalSeconds = 0;
    double endsAt = 0.0;
    double remainingAtPause = 0.0;
    bool justFinished = false;
    double finishedExpiresAt = 0.0;
};

enum class DeviceEventType {
    Connected,
    Disconnected,
};

struct DeviceSnapshot {
    bool active = false;
    DeviceEventType eventType = DeviceEventType::Connected;
    std::wstring deviceName;
    bool isBluetoothLike = false;
    double expiresAt = 0.0;
};

struct BluetoothDeviceSnapshot {
    bool active = false;
    bool connected = true;
    std::wstring deviceName;
    int batteryPercent = -1;
    BluetoothDeviceCategory category = BluetoothDeviceCategory::Generic;
    double expiresAt = 0.0;
};

struct SystemSnapshot {
    int volumePercent = 0;
    bool volumeMuted = false;
    int cpuPercent = 0;
    int memoryPercent = 0;
    float memoryUsedGB = 0.0f;
    float memoryTotalGB = 0.0f;
    int diskFreePercent = 0;
    int renderFps = 0;
    int gpuPercent = -1;
    float netUpMbps = 0.0f;
    float netDownMbps = 0.0f;
    bool charging = false;
    bool micActive = false;
    bool cameraActive = false;
    std::wstring foregroundTitle;
    std::wstring micApp;
    std::wstring cameraApp;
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

struct DoNotDisturbSnapshot {
    bool active = false;
    bool enabled = false;
    double expiresAt = 0.0;
};


struct FileTrayItem {
    std::wstring path;
    std::wstring name;
    uint64_t sizeBytes = 0;
    bool isDirectory = false;
    bool isText = false;
    std::wstring text;
    PixelsRef icon;
};

struct LyricsLine {
    int64_t timeMs = -1;
    std::wstring text;
};


class LyricsLines {
   public:
    LyricsLines() = default;
    explicit LyricsLines(std::vector<LyricsLine>&& v)
        : p_(std::make_shared<const std::vector<LyricsLine>>(std::move(v))) {}

    bool empty() const { return !p_ || p_->empty(); }
    size_t size() const { return p_ ? p_->size() : 0; }
    const LyricsLine& operator[](size_t i) const { return (*p_)[i]; }
    const std::vector<LyricsLine>& vec() const {
        static const std::vector<LyricsLine> none;
        return p_ ? *p_ : none;
    }

   private:
    std::shared_ptr<const std::vector<LyricsLine>> p_;
};

struct LyricsSnapshot {
    bool hasData = false;
    bool synced = false;
    bool notFound = false;
    bool fetching = false;
    std::wstring matchedTitle;
    std::wstring matchedArtist;
    LyricsLines lines;
};


enum class LookupStatus {
    Search,
    Loading,
    Found,
    NoResult,
    NoText,
};

struct LookupSnapshot {
    bool active = false;
    LookupStatus status = LookupStatus::Loading;
    std::wstring query;
    std::wstring title;
    std::wstring subtitle;
    std::wstring body;
    std::wstring example;
    std::wstring source;
    double expiresAt = 0.0;
};


struct LookupRecent {
    std::wstring query;
    std::wstring title;
    std::wstring detail;
    std::wstring source;
};

namespace LookupLayout {
    constexpr float kWidth = 380.0f;
    constexpr float kPadX = 16.0f;
    constexpr float kPadTop = 12.0f;
    constexpr float kPadBottom = 12.0f;
    constexpr float kTitleH = 20.0f;
    constexpr float kSubtitleH = 15.0f;
    constexpr float kCardGap = 6.0f;
    constexpr float kCardPad = 9.0f;
    constexpr float kExampleGap = 5.0f;
    constexpr float kSimpleHeight = 54.0f;
    constexpr float kMaxHeight = 300.0f;
    constexpr int kMaxBodyLines = 4;
    constexpr int kMaxExampleLines = 2;


    constexpr float kFieldTop = kPadTop;
    constexpr float kFieldH = 36.0f;
    constexpr float kFieldGap = 10.0f;
    constexpr float kBelowField = kFieldTop + kFieldH + kFieldGap;
    constexpr float kSectionH = 18.0f;
    constexpr float kRowH = 32.0f;
    constexpr float kRowGap = 3.0f;
    constexpr float kStatusH = 30.0f;
    constexpr int kMaxRows = 4;
    constexpr double kCaretPeriod = 1.0;
    constexpr double kCaretOn = 0.55;

    constexpr float RowsTop(bool header) { return kBelowField + (header ? kSectionH : 0.0f); }
    constexpr float SearchHeight(int rows, bool header) {
        return rows <= 0 ? kBelowField + kStatusH + kPadBottom
                         : RowsTop(header) + rows * kRowH + (rows - 1) * kRowGap + kPadBottom;
    }
    constexpr float StatusHeight() { return kBelowField + kStatusH + kPadBottom; }
}


struct LookupUiState {
    bool open = false;
    std::wstring text;
    size_t caret = 0;
    bool selectAll = false;
    int selected = 0;
    double caretResetAt = 0.0;
    std::wstring clipboardQuery;
    HWND prevForeground = nullptr;
};
LookupUiState g_lookupUi;

struct VelunaQueueItem {
    int index = 0;
    std::wstring id;
    std::wstring title;
    std::wstring artist;
};

struct VelunaBridgeSnapshot {
    bool connected = false;
    std::wstring avatarPath;
    PixelsRef avatarIcon;
    std::wstring trackId;
    std::wstring title;
    std::wstring artist;
    std::wstring album;
    std::wstring repeatMode = L"off";
    std::wstring accentHex;
    std::wstring artworkPath;
    PixelsRef artwork;
    PixelsRef lowDetailWash;
    uint64_t artGeneration = 0;
    int64_t durationMs = 0;
    int64_t positionMs = 0;
    ULONGLONG positionTick64 = 0;
    bool playing = false;
    bool liked = false;
    bool shuffle = false;
    bool minimized = false;
    bool hasLyric = false;
    bool lyricSynced = false;
    std::wstring lyricCurrent;
    std::wstring lyricNext;
    int64_t lyricStartMs = 0;
    int64_t lyricEndMs = 0;
    std::vector<VelunaQueueItem> upNext;
};

struct SharedState {
    MediaSnapshot media;
    VelunaBridgeSnapshot veluna;
    std::vector<MediaSourceInfo> mediaSources;
    ClipboardSnapshot clipboard;
    NotificationSnapshot notification;
    VolumeSnapshot volume;
    BrightnessSnapshot brightness;
    CapsLockSnapshot capsLock;
    TimerSnapshot timer;
    DeviceSnapshot device;
    BluetoothDeviceSnapshot bluetoothDevice;
    DoNotDisturbSnapshot doNotDisturb;
    BatterySnapshot battery;
    ProgressSnapshot progress;
    SystemSnapshot system;
    WeatherSnapshot weather;
    LyricsSnapshot lyrics;
    LookupSnapshot lookup;
    std::vector<LookupRecent> lookupRecent;
    std::array<float, 48> waveform{};
    size_t waveformWrite = 0;
    std::array<float, kSpectrumBands> bands{};
    bool muted = false;
    std::vector<FileTrayItem> fileTrayItems;
};

struct SpringValue {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;

    void Reset(float v) {
        value = target = v;
        velocity = 0.0f;
    }

    void Step(float totalDt, float stiffness, float damping) {
        const float kFixedDt = 0.0005f;
        while (totalDt > 0.0f) {
            float dt = std::min(totalDt, kFixedDt);
            const float displacement = value - target;
            const float acceleration = -stiffness * displacement - damping * velocity;
            velocity += acceleration * dt;
            value += velocity * dt;
            totalDt -= dt;
        }

        if (std::fabs(value - target) < 0.01f && std::fabs(velocity) < 0.01f) {
            value = target;
            velocity = 0.0f;
        }
    }
};

Settings g_settings;


std::mutex g_settingsMutex;


Settings GetSettingsCopy() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

std::mutex g_stateMutex;
SharedState g_state;
std::atomic<uint64_t> g_artGenerationCounter = 0;

HWND g_hwnd = nullptr;
HANDLE g_stopEvent = nullptr;
HANDLE g_settingsChangedEvent = nullptr;
HANDLE g_renderThread = nullptr;
HANDLE g_mediaThread = nullptr;
HANDLE g_audioThread = nullptr;
HANDLE g_weatherThread = nullptr;
HANDLE g_lyricsThread = nullptr;
HANDLE g_notificationThread = nullptr;
HANDLE g_bluetoothThread = nullptr;
HANDLE g_velunaThread = nullptr;
std::atomic<bool> g_running = false;
std::atomic<int> g_idleTab = 0;
std::atomic<bool> g_uiVietnamese{false};
std::atomic<bool> g_velunaQueueOpen{false};
std::atomic<int> g_hoveredVelunaBtn{-1};
std::atomic<int> g_hoveredVelunaQueueRow{-1};


std::atomic<bool> g_lyricsTabAvailable{false};


std::atomic<bool> g_defaultOutputIsBluetooth{false};
std::atomic<int> g_lyricsEffectiveOffsetMs{0};
std::atomic<int> g_lyricsEffectiveOffsetBtMs{0};


std::atomic<bool> g_volumeEndpointStale{true};
std::atomic<bool> g_layoutDirty = true;
std::atomic<bool> g_clickExpanded = false;
std::atomic<int> g_pressedMediaButton = -1;
std::atomic<int> g_hoveredMediaButton = -1;
std::atomic<unsigned> g_skipTriggerPrev{0};
std::atomic<unsigned> g_skipTriggerNext{0};


std::mutex g_mediaSourceMutex;
std::wstring g_preferredMediaSource;
std::wstring g_switchTarget;
std::wstring g_dockOverrideAumid;
std::atomic<unsigned> g_dockOverrideRev{0};
std::atomic<int> g_switchDir{1};
std::atomic<unsigned> g_switchSeq{0};
std::atomic<double> g_userSourceSwitchAt{-100.0};
HANDLE g_mediaRefreshEvent = nullptr;
std::atomic<int> g_hoveredSourceSlot{-1};
std::atomic<int> g_pressedSourceSlot{-1};
std::atomic<int> g_hoveredFileTrayRow = -1;
std::atomic<int> g_hoveredFileTrayAction = -1;
std::atomic<bool> g_trayDragOver{false};
std::atomic<bool> g_trayInternalDrag{false};
std::atomic<int> g_tabEdgeBump{0};
std::atomic<double> g_tabLastPaintAt{0.0};
std::atomic<bool> g_tabAnimating{false};
bool g_oleInitialized = false;
std::atomic<bool> g_scrubbing = false;
std::atomic<float> g_scrubDragFraction = 0.0f;
std::atomic<double> g_lastLiveSeekTime = 0.0;
std::atomic<bool> g_audioCaptureNeeded = false;
std::atomic<bool> g_spectrumBandsNeeded = false;
std::atomic<bool> g_manuallyHidden = false;
UINT g_registeredHotkeyModifiers = 0;
UINT g_registeredHotkeyVk = 0;
bool g_hotkeyRegistered = false;


std::atomic<bool> g_autoHiddenParked = false;
std::atomic<bool> g_fullscreenOverrideVisible = false;
std::atomic<bool> g_isFullscreen = false;
std::atomic<double> g_hotkeyUnhideUntil = 0.0;
FILETIME g_prevIdleTime = {};
FILETIME g_prevKernelTime = {};
FILETIME g_prevUserTime = {};
UINT g_shellHookMessage = 0;
UINT g_taskbarCreatedMessage = 0;
bool g_brightnessInitialized = false;
int g_lastBrightness = -1;
BYTE g_brightnessPowerSource = 255;
std::atomic<double> g_lastNudgeTime = 0.0;
std::atomic<double> g_lastLyricsViewTime = 0.0;

std::mutex g_bluetoothBatteryCacheMutex;
std::unordered_map<std::wstring, int> g_bluetoothBatteryCache;
std::atomic<uint64_t> g_bluetoothConnectGeneration = 0;
std::atomic<bool> g_isDnDActive = false;
void* g_wnfDndSubscription = nullptr;

std::atomic<bool> g_gameOverlayPinned{false};
std::atomic<bool> g_pinnedExpanded{false};
std::atomic<int> g_pillOpacityOverride{-1};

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


constexpr double kLyricsBaseLookaheadSec = 0.49;
constexpr int kLyricsOffsetLimitMs = 3000;


void PublishLyricsOffsets(int settingMs, int settingBtMs) {
    g_lyricsEffectiveOffsetMs.store(
        ClampInt(settingMs + Wh_GetIntValue(L"LyricsNudgeMs", 0),
                 -kLyricsOffsetLimitMs, kLyricsOffsetLimitMs),
        std::memory_order_relaxed);
    g_lyricsEffectiveOffsetBtMs.store(
        ClampInt(settingBtMs + Wh_GetIntValue(L"LyricsNudgeBtMs", 0),
                 -kLyricsOffsetLimitMs, kLyricsOffsetLimitMs),
        std::memory_order_relaxed);
}


double LyricsLookaheadSec() {
    const int offsetMs = g_defaultOutputIsBluetooth.load(std::memory_order_relaxed)
                             ? g_lyricsEffectiveOffsetBtMs.load(std::memory_order_relaxed)
                             : g_lyricsEffectiveOffsetMs.load(std::memory_order_relaxed);
    return kLyricsBaseLookaheadSec + static_cast<double>(offsetMs) / 1000.0;
}


float SmoothStep01(float t) {
    t = Clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}


int ActiveMediaSourceIndex(const SharedState& state) {
    for (size_t i = 0; i < state.mediaSources.size(); ++i) {
        if (state.mediaSources[i].aumid == state.media.sourceAppUserModelId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::wstring GetPreferredMediaSource() {
    std::lock_guard lock(g_mediaSourceMutex);
    return g_preferredMediaSource;
}


void RequestMediaSource(const std::wstring& aumid) {
    {
        std::lock_guard lock(g_mediaSourceMutex);


        g_dockOverrideAumid = aumid;
        g_dockOverrideRev.fetch_add(1);
    }
    g_userSourceSwitchAt.store(NowSeconds());
    if (g_mediaRefreshEvent) {
        SetEvent(g_mediaRefreshEvent);
    }
    g_layoutDirty = true;
}


void LockMediaSource(const std::wstring& aumid) {
    {
        std::lock_guard lock(g_mediaSourceMutex);
        g_preferredMediaSource.assign(aumid);
        g_dockOverrideAumid.clear();
        g_dockOverrideRev.fetch_add(1);
    }
    g_userSourceSwitchAt.store(NowSeconds());
    if (g_mediaRefreshEvent) {
        SetEvent(g_mediaRefreshEvent);
    }
    g_layoutDirty = true;
}


void RequestMediaSourceSwitch(const std::wstring& aumid) {
    int direction = 1;
    bool sameAsActive = false;
    {
        std::lock_guard lock(g_stateMutex);
        const int active = ActiveMediaSourceIndex(g_state);
        int target = -1;
        for (size_t i = 0; i < g_state.mediaSources.size(); ++i) {
            if (g_state.mediaSources[i].aumid == aumid) {
                target = static_cast<int>(i);
                break;
            }
        }
        sameAsActive = (target >= 0 && target == active);
        if (target >= 0 && active >= 0) {
            direction = target >= active ? 1 : -1;
        }
    }

    if (sameAsActive || !GetSettingsCopy().expandedMediaAnim) {
        RequestMediaSource(aumid);
        return;
    }
    {
        std::lock_guard lock(g_mediaSourceMutex);
        g_switchTarget = aumid;
    }
    g_switchDir.store(direction);
    g_switchSeq.fetch_add(1);
    g_layoutDirty = true;
}


std::wstring FormatWithName(const wchar_t* format, const std::wstring& name) {
    std::wstring out = format;
    const size_t pos = out.find(L"%s");
    if (pos != std::wstring::npos) {
        out.replace(pos, 2, name);
    }
    return out;
}


int ActiveTabCount(const Settings& settings) {
    int count = 2;
    if (settings.weather) ++count;
    if (settings.hardwareMonitorModule) ++count;
    if (settings.fileTrayModule) ++count;
    if (settings.lyrics && g_lyricsTabAvailable.load(std::memory_order_relaxed)) ++count;
    return count;
}

int NormalizedTabIndex(const Settings& settings) {
    const int total = std::max(1, ActiveTabCount(settings));
    const int raw = g_idleTab.load(std::memory_order_relaxed);
    return ((raw % total) + total) % total;
}


int MediaTabIndex(const Settings& settings) {
    return (settings.lyricsPinnedFirst && settings.lyrics &&
            g_lyricsTabAvailable.load(std::memory_order_relaxed)) ? 1 : 0;
}

int HardwareMonitorTabIndex(const Settings& settings) {
    if (!settings.hardwareMonitorModule) {
        return -1;
    }
    return 2 + (settings.weather ? 1 : 0) + MediaTabIndex(settings);
}

int FileTrayTabIndex(const Settings& settings) {
    if (!settings.fileTrayModule) {
        return -1;
    }
    return 2 + (settings.weather ? 1 : 0) + (settings.hardwareMonitorModule ? 1 : 0) +
           MediaTabIndex(settings);
}


void StepIdleTab(int direction) {
    const Settings settings = GetSettingsCopy();
    const int count = std::max(1, ActiveTabCount(settings));
    const int next = NormalizedTabIndex(settings) + direction;
    if (next < 0 || next >= count) {
        return;
    }
    g_idleTab = next;
    g_layoutDirty = true;
}


bool IsVietnameseUi() {
    return g_uiVietnamese.load(std::memory_order_relaxed);
}

std::wstring FormatIslandTime(const SYSTEMTIME& local, bool followSystem, bool use24Hour,
                              bool showSeconds) {
    wchar_t buffer[64] = {};
    const wchar_t* locName = IsVietnameseUi() ? L"vi-VN" : LOCALE_NAME_USER_DEFAULT;
    if (followSystem) {
        const DWORD flags = showSeconds ? 0 : TIME_NOSECONDS;
        if (GetTimeFormatEx(locName, flags, &local, nullptr, buffer, ARRAYSIZE(buffer)) > 0) {
            return buffer;
        }
        return L"--:--";
    }
    const wchar_t* pattern = use24Hour ? (showSeconds ? L"HH:mm:ss" : L"HH:mm")
                                       : (showSeconds ? L"h:mm:ss tt" : L"h:mm tt");
    if (GetTimeFormatEx(locName, 0, &local, pattern, buffer, ARRAYSIZE(buffer)) > 0) {
        return buffer;
    }
    return L"--:--";
}

std::wstring FormatIslandDate(const SYSTEMTIME& local, const std::wstring& customFormat,
                              const wchar_t* fallbackPattern) {
    wchar_t buffer[128] = {};
    const wchar_t* locName = IsVietnameseUi() ? L"vi-VN" : LOCALE_NAME_USER_DEFAULT;
    if (!customFormat.empty()) {
        if (GetDateFormatEx(locName, 0, &local, customFormat.c_str(), buffer, ARRAYSIZE(buffer), nullptr) > 0) {
            return buffer;
        }
    }
    if (GetDateFormatEx(locName, 0, &local, fallbackPattern, buffer, ARRAYSIZE(buffer), nullptr) > 0) {
        return buffer;
    }
    return std::wstring();
}

const wchar_t* Loc(const wchar_t* key) {
    if (!key) return L"";
    if (!IsVietnameseUi()) return key;
    struct Row { const wchar_t* en; const wchar_t* vi; };
    static constexpr Row kVi[] = {
        {L"Media", L"Nhạc"},
        {L"Calendar", L"Lịch"},
        {L"Weather", L"Thời tiết"},
        {L"Hardware Monitor", L"Giám sát phần cứng"},
        {L"File Tray", L"Khay tệp"},
        {L"Bluetooth", L"Bluetooth"},
        {L"Copied", L"Đã sao chép"},
        {L"Volume", L"Âm lượng"},
        {L"Brightness", L"Độ sáng"},
        {L"Muted", L"Đã tắt tiếng"},
        {L"Low Battery", L"Pin yếu"},
        {L"Charging", L"Đang sạc"},
        {L"Connected", L"Đã kết nối"},
        {L"Disconnected", L"Đã ngắt kết nối"},
        {L"Do Not Disturb", L"Không làm phiền"},
        {L"On", L"Bật"},
        {L"Off", L"Tắt"},
        {L"Caps Lock", L"Caps Lock"},
        {L"Num Lock", L"Num Lock"},
        {L"Clipboard", L"Bộ nhớ tạm"},
        {L"Lyrics", L"Lời bài hát"},
        {L"Fetching lyrics...", L"Đang tải lời bài hát..."},
        {L"No lyrics found", L"Không tìm thấy lời"},
        {L"No lyrics found for this track.", L"Không tìm thấy lời cho bài hát này."},
        {L"No synced lyrics", L"Chưa có lời đồng bộ"},
        {L"Drag files here", L"Kéo thả tệp vào đây"},
        {L"Feels Like", L"Cảm giác như"},
        {L"Humidity", L"Độ ẩm"},
        {L"Wind", L"Gió"},
        {L"Loading...", L"Đang tải..."},
        {L"Locating...", L"Đang định vị..."},
        {L"Auto", L"Tự động"},
        {L"Media source", L"Nguồn phát"},
        {L"Unknown", L"Không rõ"},
        {L"Clear", L"Xóa"},
        {L"Recent", L"Gần đây"},
        {L"Look up", L"Tra cứu"},
        {L"Looking up...", L"Đang tra cứu..."},
        {L"No result found", L"Không tìm thấy kết quả"},
        {L"Search a word or phrase", L"Tìm từ hoặc cụm từ"},
        {L"Type a word or phrase, then press Enter", L"Nhập từ hoặc cụm từ rồi nhấn Enter"},
        {L"Playing from %s", L"Đang phát từ %s"},
        {L"Paused on %s", L"Đã tạm dừng tại %s"},
        {L"Show Island", L"Hiện đảo nổi"},
        {L"Hide Island", L"Ẩn đảo nổi"},
        {L"Dismiss", L"Đóng"},
        {L"Focus Timer", L"Đồng hồ tập trung"},
        {L"Break Timer", L"Nghỉ giải lao"},
        {L"Start 25 min Focus", L"Bắt đầu tập trung 25 phút"},
        {L"Start 50 min Focus", L"Bắt đầu tập trung 50 phút"},
        {L"Start 5 min Break", L"Bắt đầu nghỉ 5 phút"},
        {L"Pause Timer", L"Tạm dừng đồng hồ"},
        {L"Resume Timer", L"Tiếp tục đồng hồ"},
        {L"Stop Timer", L"Dừng đồng hồ"},
        {L"Paste from clipboard", L"Dán từ bộ nhớ tạm"},
        {L"Clear tray", L"Xóa khay tệp"},
        {L"Pin expanded", L"Ghim mở rộng"},
        {L"Hide game overlay", L"Ẩn lớp phủ hiệu năng"},
        {L"Show game overlay", L"Hiện lớp phủ hiệu năng"},
        {L"G2 Pill", L"Viên thuốc G2"},
        {L"Windows 11 Flyout", L"Bảng nổi Windows 11"},
        {L"Top Notch", L"Tai thỏ cạnh trên"},
        {L"Top Notch (unavailable at bottom)", L"Tai thỏ cạnh trên (không khả dụng ở đáy)"},
        {L"Shape style", L"Kiểu hình dạng"},
        {L"Expand on click", L"Mở rộng khi bấm"},
        {L"Expand on hover", L"Mở rộng khi rê chuột"},
        {L"Show lyrics on collapsed island", L"Hiện lời bài hát khi thu gọn"},
        {L"Pin lyrics as first tab", L"Ghim lời bài hát làm thẻ đầu"},
        {L"Show lyrics in media tab", L"Hiện nút lời trong thẻ nhạc"},
        {L"Clear lyrics cache", L"Xóa bộ đệm lời bài hát"},
        {L"Lyrics sync", L"Đồng bộ lời bài hát"},
        {L"Speakers", L"Loa"},
        {L"Earlier +10 ms", L"Sớm hơn +10 ms"},
        {L"Earlier +50 ms", L"Sớm hơn +50 ms"},
        {L"Earlier +250 ms", L"Sớm hơn +250 ms"},
        {L"Later -10 ms", L"Trễ hơn -10 ms"},
        {L"Later -50 ms", L"Trễ hơn -50 ms"},
        {L"Later -250 ms", L"Trễ hơn -250 ms"},
        {L"Reset this profile", L"Đặt lại cấu hình này"},
        {L"100% (opaque)", L"100% (đục hoàn toàn)"},
        {L"Theme default", L"Mặc định chủ đề"},
        {L"Transparency", L"Độ trong suốt"},
        {L"Custom Colors", L"Màu tùy chỉnh"},
        {L"Theme", L"Giao diện"},
        {L"Open Windhawk settings", L"Mở cài đặt Windhawk"},
        {L"Obsidian (default)", L"Đá núi lửa (mặc định)"},
        {L"Graphite", L"Than chì"},
        {L"Slate", L"Đá phiến"},
        {L"Nord", L"Bắc Âu (Nord)"},
        {L"Evergreen", L"Xanh thường xuân"},
        {L"Espresso", L"Cà phê espresso"},
        {L"Plum", L"Mận tím"},
        {L"Porcelain (light)", L"Sứ (sáng)"},
        {L"Up Next", L"Tiếp theo"},
        {L"Queue empty", L"Danh sách phát trống"},
    };
    for (const Row& r : kVi) {
        if (wcscmp(key, r.en) == 0) return r.vi;
    }
    return key;
}

namespace VelunaUiLayout {
    constexpr float kBarTop = 178.0f;
    constexpr float kBarHeight = 26.0f;
    constexpr float kExtraBaseHeight = 32.0f;
    constexpr float kQueueHeaderH = 18.0f;
    constexpr float kQueueRowH = 22.0f;
    constexpr float kQueuePadBottom = 10.0f;
    constexpr float kBtnW = 72.0f;
    constexpr float kBtnH = 22.0f;
    constexpr float kBtnGap = 8.0f;

    constexpr float ExtraHeight(bool connected, bool queueOpen, int queueCount) {
        if (!connected) return 0.0f;
        float h = kExtraBaseHeight;
        if (queueOpen) {
            const int rows = queueCount <= 0 ? 1 : (queueCount > 5 ? 5 : queueCount);
            h += kQueueHeaderH + rows * kQueueRowH + kQueuePadBottom;
        }
        return h;
    }
}

int VelunaControlHitTest(const MediaContentPoint& pt, bool connected) {
    if (!connected || !pt.valid || pt.height <= MediaLayout::kExpandedMinHeight + 20.0f) {
        return -1;
    }
    if (g_immersiveMixPub.load(std::memory_order_relaxed) > 0.5f) {
        return -1;
    }
    const float totalW = 4.0f * VelunaUiLayout::kBtnW + 3.0f * VelunaUiLayout::kBtnGap;
    const float startX = (pt.width - totalW) * 0.5f;
    const float top = VelunaUiLayout::kBarTop;
    const float bottom = top + VelunaUiLayout::kBtnH;
    if (pt.y < top - 3.0f || pt.y > bottom + 3.0f) {
        return -1;
    }
    for (int i = 0; i < 4; ++i) {
        const float left = startX + i * (VelunaUiLayout::kBtnW + VelunaUiLayout::kBtnGap);
        if (pt.x >= left - 2.0f && pt.x <= left + VelunaUiLayout::kBtnW + 2.0f) {
            return i;
        }
    }
    return -1;
}

int VelunaQueueRowHitTest(const MediaContentPoint& pt, bool connected, bool queueOpen, int count) {
    if (!connected || !queueOpen || count <= 0 || !pt.valid) {
        return -1;
    }
    if (g_immersiveMixPub.load(std::memory_order_relaxed) > 0.5f) {
        return -1;
    }
    const float listTop = VelunaUiLayout::kBarTop + VelunaUiLayout::kBarHeight + VelunaUiLayout::kQueueHeaderH;
    if (pt.x < 18.0f || pt.x > pt.width - 18.0f || pt.y < listTop) {
        return -1;
    }
    const int idx = static_cast<int>((pt.y - listTop) / VelunaUiLayout::kQueueRowH);
    const int maxRows = count > 5 ? 5 : count;
    if (idx < 0 || idx >= maxRows) {
        return -1;
    }
    return idx;
}


MediaContentPoint MediaContentFromClient(int clientX, int clientY) {
    MediaContentPoint out;


    float left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f, scale = 1.0f;
    float trim = 0.0f;
    unsigned long long stamp = 0;
    for (int attempt = 0; attempt < 8; ++attempt) {
        const unsigned before = g_mediaHitSeq.load(std::memory_order_relaxed);
        if (before & 1u) {
            continue;
        }
        std::atomic_thread_fence(std::memory_order_acquire);

        left = g_mediaHitLeft.load(std::memory_order_relaxed);
        top = g_mediaHitTop.load(std::memory_order_relaxed);
        right = g_mediaHitRight.load(std::memory_order_relaxed);
        bottom = g_mediaHitBottom.load(std::memory_order_relaxed);
        scale = g_mediaHitScale.load(std::memory_order_relaxed);
        trim = g_mediaHitTrim.load(std::memory_order_relaxed);
        stamp = g_mediaHitStamp.load(std::memory_order_relaxed);

        std::atomic_thread_fence(std::memory_order_acquire);
        if (g_mediaHitSeq.load(std::memory_order_relaxed) == before) {
            break;
        }
        stamp = 0;
    }

    if (stamp == 0 || GetTickCount64() - stamp > 500) {
        return out;
    }

    if (scale < 0.05f) {
        scale = 1.0f;
    }

    const float width = right - left - std::max(0.0f, trim);
    const float height = bottom - top;
    if (width <= 1.0f || height <= 1.0f) {
        return out;
    }


    const float centerX = (left + right) * 0.5f;
    const float centerY = (top + bottom) * 0.5f;
    const float contentX = (static_cast<float>(clientX) - centerX) / scale + centerX;
    const float contentY = (static_cast<float>(clientY) - centerY) / scale + centerY;

    out.valid = true;
    out.x = contentX - left;
    out.y = contentY - top;
    out.width = width;
    out.height = height;
    return out;
}


MediaContentPoint MediaPlayerZonePoint(const MediaContentPoint& pt) {
    const float mix = g_immersiveMixPub.load(std::memory_order_relaxed);
    if (!pt.valid || mix <= 0.001f) {
        return pt;
    }
    const float s = 1.0f + (ImmersiveLayout::kPlayerScale - 1.0f) * mix;
    const float cx = pt.width * 0.5f;
    MediaContentPoint out = pt;
    out.x = cx + (pt.x - cx) / s;
    out.y = ImmersiveLayout::kPlayerPivotY + (pt.y - ImmersiveLayout::kPlayerPivotY) / s;
    return out;
}


int MediaTransportHitTest(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = MediaPlayerZonePoint(rawPt);
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1;
    }

    const float centerX = pt.width * 0.5f;
    const float dy = pt.y - MediaLayout::kControlsY;

    struct Target {
        float offsetX;
        float radius;
        int command;
    };
    const Target targets[] = {
        {-MediaLayout::kControlSpacing, MediaLayout::kNavButtonRadius, 0},
        {0.0f, MediaLayout::kPlayButtonRadius, 1},
        {MediaLayout::kControlSpacing, MediaLayout::kNavButtonRadius, 2},
    };

    for (const Target& t : targets) {
        const float reach = t.radius + MediaLayout::kControlHitPad;
        if (std::fabs(dy) <= reach && std::fabs(pt.x - (centerX + t.offsetX)) <= reach) {
            return t.command;
        }
    }
    return -1;
}


float MediaScrubFractionFromContent(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = MediaPlayerZonePoint(rawPt);
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1.0f;
    }

    const float barLeft = MediaLayout::kScrubInsetLeft;
    const float barRight = pt.width - MediaLayout::kScrubInsetRight;
    if (barRight - barLeft <= 1.0f) {
        return -1.0f;
    }

    if (std::fabs(pt.y - MediaLayout::kScrubberY) > MediaLayout::kScrubHitHalfHeight ||
        pt.x < barLeft - MediaLayout::kScrubHitPadX ||
        pt.x > barRight + MediaLayout::kScrubHitPadX) {
        return -1.0f;
    }

    return Clamp((Clamp(pt.x, barLeft, barRight) - barLeft) / (barRight - barLeft), 0.0f, 1.0f);
}


float MediaScrubFractionUnbounded(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = MediaPlayerZonePoint(rawPt);
    if (!pt.valid) {
        return -1.0f;
    }
    const float barLeft = MediaLayout::kScrubInsetLeft;
    const float barRight = pt.width - MediaLayout::kScrubInsetRight;
    if (barRight - barLeft <= 1.0f) {
        return -1.0f;
    }
    return Clamp((Clamp(pt.x, barLeft, barRight) - barLeft) / (barRight - barLeft), 0.0f, 1.0f);
}


int FileTrayRowAtContentPoint(const MediaContentPoint& pt, int itemCount) {
    if (!pt.valid || itemCount <= 0 || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1;
    }
    if (pt.x < FileTrayLayout::kPadX || pt.x > pt.width - FileTrayLayout::kPadX) {
        return -1;
    }

    const float listBottom = pt.height - FileTrayLayout::kListBottomInset;
    if (pt.y < FileTrayLayout::kListTop || pt.y > listBottom) {
        return -1;
    }

    const float stride = FileTrayLayout::kRowHeight + FileTrayLayout::kRowGap;
    const int index = static_cast<int>((pt.y - FileTrayLayout::kListTop) / stride);

    const float rowTop = FileTrayLayout::kListTop + index * stride;
    if (pt.y > rowTop + FileTrayLayout::kRowHeight) {
        return -1;
    }

    const int capacity = FileTrayLayout::VisibleRowCapacity(pt.height);
    if (index < 0 || index >= capacity || index >= itemCount) {
        return -1;
    }
    return index;
}


bool FileTrayClearHitTest(const MediaContentPoint& pt) {
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    constexpr float kSlop = 3.0f;
    const float right = pt.width - FileTrayLayout::kPadX;
    const float left = right - FileTrayLayout::kClearBtnSize;
    const float top = FileTrayLayout::kClearBtnTop;
    const float bottom = top + FileTrayLayout::kClearBtnSize;
    return pt.x >= left - kSlop && pt.x <= right + kSlop &&
           pt.y >= top - kSlop && pt.y <= bottom + kSlop;
}


bool FileTrayPasteHitTest(const MediaContentPoint& pt) {
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    constexpr float kSlop = 3.0f;
    const float right = pt.width - FileTrayLayout::kPadX - FileTrayLayout::kClearBtnSize -
                        FileTrayLayout::kPasteBtnGap;
    const float left = right - FileTrayLayout::kClearBtnSize;
    const float top = FileTrayLayout::kClearBtnTop;
    const float bottom = top + FileTrayLayout::kClearBtnSize;
    return pt.x >= left - kSlop && pt.x <= right + kSlop &&
           pt.y >= top - kSlop && pt.y <= bottom + kSlop;
}


bool FileTrayRemoveHitTest(const MediaContentPoint& pt, int row) {
    if (!pt.valid || row < 0 || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    constexpr float kSlop = 3.0f;
    const float half = FileTrayLayout::kRemoveBtnSize * 0.5f + kSlop;
    const float centerX = pt.width - FileTrayLayout::kPadX - FileTrayLayout::kRemoveBtnMargin -
                          FileTrayLayout::kRemoveBtnSize * 0.5f;
    const float centerY = FileTrayLayout::kListTop +
                          static_cast<float>(row) * (FileTrayLayout::kRowHeight + FileTrayLayout::kRowGap) +
                          FileTrayLayout::kRowHeight * 0.5f;
    return std::fabs(pt.x - centerX) <= half && std::fabs(pt.y - centerY) <= half;
}


bool MediaArtHitTest(const MediaContentPoint& pt) {
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    if (g_immersiveMixPub.load(std::memory_order_relaxed) > 0.5f) {
        return pt.x >= ImmersiveLayout::kArtLeft &&
               pt.x <= ImmersiveLayout::kArtLeft + ImmersiveLayout::kArtSize &&
               pt.y >= ImmersiveLayout::kArtTop &&
               pt.y <= ImmersiveLayout::kArtTop + ImmersiveLayout::kArtSize;
    }
    return pt.x >= MediaLayout::kArtInsetX &&
           pt.x <= MediaLayout::kArtInsetX + MediaLayout::kArtSize &&
           pt.y >= MediaLayout::kArtInsetY &&
           pt.y <= MediaLayout::kArtInsetY + MediaLayout::kArtSize;
}


bool MediaLyricsButtonHitTest(const MediaContentPoint& rawPt) {
    const MediaContentPoint pt = MediaPlayerZonePoint(rawPt);
    if (!pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return false;
    }
    const float cx = pt.width - ImmersiveLayout::kBtnInsetRight - ImmersiveLayout::kBtnRadius;
    const float reach = ImmersiveLayout::kBtnRadius + ImmersiveLayout::kBtnHitPad;
    return std::fabs(pt.x - cx) <= reach &&
           std::fabs(pt.y - MediaLayout::kControlsY) <= reach;
}


struct DockSlots {
    int count = 0;
    int sourceIndex[3] = {-1, -1, -1};
    int overflow = 0;
};


DockSlots ComputeDockSlots(int sourceCount, int activeIndex) {
    DockSlots d;
    if (sourceCount < 2) return d;
    if (sourceCount <= MediaLayout::kDockMaxSlots) {
        d.count = sourceCount;
        for (int i = 0; i < sourceCount; ++i) d.sourceIndex[i] = i;
    } else {
        d.count = 3;
        d.sourceIndex[0] = 0;
        d.sourceIndex[1] = activeIndex >= 2 ? activeIndex : 1;
        d.sourceIndex[2] = -1;
        d.overflow = sourceCount - 2;
    }
    return d;
}


int MediaSourceDockHitTest(const MediaContentPoint& rawPt, int slotCount) {
    const MediaContentPoint pt = MediaPlayerZonePoint(rawPt);
    if (slotCount < 2 || !pt.valid || pt.height <= MediaLayout::kExpandedMinHeight) {
        return -1;
    }
    const float halfH = std::max(MediaLayout::kDockHitMin, MediaLayout::kDockHeight) * 0.5f;
    if (std::fabs(pt.y - MediaLayout::kControlsY) > halfH) return -1;

    const float left = MediaLayout::kDockLeft;
    const float right = left + MediaLayout::DockWidth(slotCount);
    if (pt.x < left || pt.x > right) return -1;

    const float stride = MediaLayout::kDockSlot + MediaLayout::kDockGap;
    const float origin = left + MediaLayout::kDockPad - MediaLayout::kDockGap * 0.5f;
    const int index = static_cast<int>(std::floor((pt.x - origin) / stride));
    return ClampInt(index, 0, slotCount - 1);
}

struct DockHit {
    int slot = -1;
    bool overflow = false;
    bool isActive = false;
    std::wstring aumid;
};

DockHit ResolveSourceDockHit(const MediaContentPoint& pt) {
    DockHit hit;
    std::lock_guard lock(g_stateMutex);
    const int count = static_cast<int>(g_state.mediaSources.size());
    const int active = ActiveMediaSourceIndex(g_state);
    const DockSlots slots = ComputeDockSlots(count, active);
    const int slot = MediaSourceDockHitTest(pt, slots.count);
    if (slot < 0) return hit;

    hit.slot = slot;
    const int idx = slots.sourceIndex[slot];
    if (idx < 0) {
        hit.overflow = true;
        return hit;
    }
    hit.aumid = g_state.mediaSources[idx].aumid;
    hit.isActive = (idx == active);
    return hit;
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

std::wstring GetStringSettingWithFallback(PCWSTR primary, PCWSTR fallback, PCWSTR fallback2 = nullptr) {
    std::wstring result = GetStringSettingCopy(primary);
    if (!result.empty()) {
        return result;
    }
    result = GetStringSettingCopy(fallback);
    if (!result.empty()) {
        return result;
    }
    if (fallback2) {
        return GetStringSettingCopy(fallback2);
    }
    return L"";
}


D2D1_COLOR_F ColorFromHex(std::wstring text, D2D1_COLOR_F fallback) {


    const size_t firstChar = text.find_first_not_of(L" \t\r\n");
    if (firstChar == std::wstring::npos) {
        return fallback;
    }
    text = text.substr(firstChar, text.find_last_not_of(L" \t\r\n") - firstChar + 1);

    if (!text.empty() && text[0] == L'#') {
        text.erase(text.begin());
    }


    const size_t digits = text.size();
    if (digits != 3 && digits != 4 && digits != 6 && digits != 8) {
        return fallback;
    }
    if (text.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos) {
        return fallback;
    }

    auto nibble = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return c - L'a' + 10;
        return c - L'A' + 10;
    };

    int r = 0, g = 0, b = 0, a = 255;
    if (digits == 3 || digits == 4) {

        r = nibble(text[0]) * 17;
        g = nibble(text[1]) * 17;
        b = nibble(text[2]) * 17;
        if (digits == 4) {
            a = nibble(text[3]) * 17;
        }
    } else {
        r = nibble(text[0]) * 16 + nibble(text[1]);
        g = nibble(text[2]) * 16 + nibble(text[3]);
        b = nibble(text[4]) * 16 + nibble(text[5]);
        if (digits == 8) {
            a = nibble(text[6]) * 16 + nibble(text[7]);
        }
    }

    return D2D1::ColorF(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
}

static float HueToRgb(float p, float q, float t) {
    if (t < 0.0f) t += 1.0f;
    if (t > 1.0f) t -= 1.0f;
    if (t < 1.0f / 6.0f) return p + (q - p) * 6.0f * t;
    if (t < 1.0f / 2.0f) return q;
    if (t < 2.0f / 3.0f) return p + (q - p) * (2.0f / 3.0f - t) * 6.0f;
    return p;
}

D2D1_COLOR_F HslToRgb(float h, float s, float l, float a = 1.0f) {
    h = std::fmod(h, 360.0f);
    if (h < 0.0f) h += 360.0f;
    s = Clamp(s, 0.0f, 1.0f);
    l = Clamp(l, 0.0f, 1.0f);

    if (s <= 1e-5f) {
        return D2D1::ColorF(l, l, l, a);
    }

    const float q = (l < 0.5f) ? (l * (1.0f + s)) : (l + s - l * s);
    const float p = 2.0f * l - q;
    const float hNorm = h / 360.0f;

    const float r = Clamp(HueToRgb(p, q, hNorm + 1.0f / 3.0f), 0.0f, 1.0f);
    const float g = Clamp(HueToRgb(p, q, hNorm), 0.0f, 1.0f);
    const float b = Clamp(HueToRgb(p, q, hNorm - 1.0f / 3.0f), 0.0f, 1.0f);

    return D2D1::ColorF(r, g, b, a);
}

void RgbToHsl(float r, float g, float b, float& h, float& s, float& l) {
    r = Clamp(r, 0.0f, 1.0f);
    g = Clamp(g, 0.0f, 1.0f);
    b = Clamp(b, 0.0f, 1.0f);

    const float maxVal = std::max({r, g, b});
    const float minVal = std::min({r, g, b});
    const float delta = maxVal - minVal;

    l = (maxVal + minVal) * 0.5f;

    if (delta <= 1e-5f) {
        h = 0.0f;
        s = 0.0f;
        return;
    }

    s = (l > 0.5f) ? (delta / (2.0f - maxVal - minVal)) : (delta / (maxVal + minVal));

    if (maxVal == r) {
        h = ((g - b) / delta) + (g < b ? 6.0f : 0.0f);
    } else if (maxVal == g) {
        h = ((b - r) / delta) + 2.0f;
    } else {
        h = ((r - g) / delta) + 4.0f;
    }
    h *= 60.0f;
    if (h < 0.0f) h += 360.0f;
    if (h >= 360.0f) h -= 360.0f;
}

double RelativeLuminance(D2D1_COLOR_F c) {
    auto toLinear = [](float channel) -> double {
        const double v = Clamp(channel, 0.0f, 1.0f);
        return (v <= 0.04045) ? (v / 12.92) : std::pow((v + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * toLinear(c.r) + 0.7152 * toLinear(c.g) + 0.0722 * toLinear(c.b);
}


D2D1_COLOR_F EnsureContrastAgainstBackground(D2D1_COLOR_F candidate, D2D1_COLOR_F bgColor) {
    float h = 0.0f, s = 0.0f, l = 0.0f;
    RgbToHsl(candidate.r, candidate.g, candidate.b, h, s, l);

    if (s > 0.01f) {
        s = std::max(s, 0.35f);
    }

    const double bgLum = RelativeLuminance(bgColor);
    const bool onDark = bgLum < 0.45;


    l = onDark ? std::min(l, 0.85f) : std::max(l, 0.15f);

    const float step = onDark ? 0.02f : -0.02f;
    const float limit = onDark ? 0.95f : 0.06f;

    candidate = HslToRgb(h, s, l, candidate.a);
    auto contrastOf = [&](const D2D1_COLOR_F& c) {
        const double lum = RelativeLuminance(c);
        return (std::max(bgLum, lum) + 0.05) / (std::min(bgLum, lum) + 0.05);
    };

    double contrast = contrastOf(candidate);

    while (contrast < 3.0 && (onDark ? (l < limit) : (l > limit))) {
        l += step;
        candidate = HslToRgb(h, s, l, candidate.a);
        contrast = contrastOf(candidate);
    }

    return candidate;
}


bool IsForegroundFullscreen(HWND targetHwnd) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == targetHwnd || fg == GetDesktopWindow() || fg == GetShellWindow()) {
        return false;
    }

    if (!IsWindowVisible(fg)) return false;

    wchar_t className[256] = {};
    GetClassNameW(fg, className, 256);
    if (wcscmp(className, L"WorkerW") == 0 || wcscmp(className, L"Progman") == 0 ||
        wcscmp(className, L"Shell_TrayWnd") == 0) {
        return false;
    }

    RECT clientRect = {};
    if (!GetClientRect(fg, &clientRect)) return false;
    POINT pt = {0, 0};
    ClientToScreen(fg, &pt);
    clientRect.left += pt.x;
    clientRect.right += pt.x;
    clientRect.top += pt.y;
    clientRect.bottom += pt.y;

    HMONITOR hMon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(MONITORINFO) };
    if (GetMonitorInfoW(hMon, &mi)) {
        if (clientRect.left <= mi.rcMonitor.left &&
            clientRect.top <= mi.rcMonitor.top &&
            clientRect.right >= mi.rcMonitor.right &&
            clientRect.bottom >= mi.rcMonitor.bottom) {
            return true;
        }
    }

    return false;
}

struct MonitorEnumData {
    std::vector<HMONITOR> monitors;
};

inline BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM dwData) {
    auto* data = reinterpret_cast<MonitorEnumData*>(dwData);
    data->monitors.push_back(hMonitor);
    return TRUE;
}

inline HMONITOR GetAnchorMonitorFor(int targetMonitor) {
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

inline HMONITOR GetAnchorMonitor() {
    return GetAnchorMonitorFor(g_settings.targetMonitor);
}


inline float GetMonitorDpiScale(HMONITOR monitor) {
    if (!monitor) {
        POINT pt = {0, 0};
        monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(GetModuleHandleW(L"shcore.dll"), "GetDpiForMonitor"));
    if (pGetDpiForMonitor && monitor) {
        pGetDpiForMonitor(monitor, 0 , &dpiX, &dpiY);
    }
    return static_cast<float>(dpiX) / 96.0f;
}


int GetMonitorRefreshRate(HWND hwnd) {
    HMONITOR monitor = nullptr;
    if (hwnd) {
        monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    } else {
        POINT pt = {0, 0};
        monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(monitor, &mi)) {
        DEVMODEW dm = {};
        dm.dmSize = sizeof(dm);
        if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
            if (dm.dmDisplayFrequency > 1) {
                return static_cast<int>(dm.dmDisplayFrequency);
            }
        }
    }
    HDC hdc = GetDC(nullptr);
    int rate = GetDeviceCaps(hdc, VREFRESH);
    ReleaseDC(nullptr, hdc);
    return (rate > 1) ? rate : 60;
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

void ApplyHideShowHotkey();
void ApplyBackdropMaterial(HWND);
void NotifyKeyboardThreadSettingChanged();

void ApplyLookupHotkey();

void LoadSettings() {
    Settings next;

    const std::wstring position = GetStringSettingCopy(L"Appearance.Position");
    if (EqualsNoCase(position, L"top-left")) {
        next.position = Position::TopLeft;
    } else if (EqualsNoCase(position, L"top-right")) {
        next.position = Position::TopRight;
    } else if (EqualsNoCase(position, L"bottom-center")) {
        next.position = Position::BottomCenter;
    } else if (EqualsNoCase(position, L"bottom-left")) {
        next.position = Position::BottomLeft;
    } else if (EqualsNoCase(position, L"bottom-right")) {
        next.position = Position::BottomRight;
    } else if (EqualsNoCase(position, L"taskbar-dock")) {
        next.position = Position::TaskbarDock;
    }

    const std::wstring scale = GetStringSettingCopy(L"Appearance.SizeScale");
    if (!scale.empty()) {
        wchar_t* end;
        float parsedScale = wcstof(scale.c_str(), &end);
        if (end != scale.c_str() && parsedScale > 0.1f && parsedScale < 10.0f) {
            next.sizeScale = parsedScale;
        }
    }
    next.baseSizeScale = next.sizeScale;

    std::wstring mon = GetStringSettingCopy(L"Appearance.TargetMonitor");
    if (mon == L"primary") next.targetMonitor = 0;
    else if (mon == L"follow") next.targetMonitor = -1;
    else next.targetMonitor = _wtoi(mon.c_str());


    next.autoDpiScale = (Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0);
    HMONITOR anchorMon = GetAnchorMonitorFor(next.targetMonitor);
    const float dpi = next.autoDpiScale ? GetMonitorDpiScale(anchorMon) : 1.0f;
    next.sizeScale = next.baseSizeScale * dpi;

    std::wstring fontSetting = GetStringSettingWithFallback(L"Themes.FontFamily", L"Appearance.FontFamily");
    size_t firstChar = fontSetting.find_first_not_of(L" \t\r\n\"'");
    if (firstChar != std::wstring::npos) {
        size_t lastChar = fontSetting.find_last_not_of(L" \t\r\n\"'");
        next.fontFamily = fontSetting.substr(firstChar, lastChar - firstChar + 1);
    } else {
        next.fontFamily.clear();
    }

    const std::wstring accentMode = GetStringSettingWithFallback(L"Themes.AccentMode", L"Themes.AccentColorMode");
    if (EqualsNoCase(accentMode, L"system")) {
        next.accentMode = AccentMode::System;
    } else if (EqualsNoCase(accentMode, L"custom")) {
        next.accentMode = AccentMode::Custom;
    }

    next.customAccent = ColorFromHex(GetStringSettingCopy(L"Themes.CustomAccentHex"), next.customAccent);

    const std::wstring calAccent = GetStringSettingWithFallback(L"Modules.CalendarAccent", L"Themes.CalendarAccent", L"CalendarWeather.CalendarAccent");
    if (EqualsNoCase(calAccent, L"system")) {
        next.calendarAccent = CalendarAccentMode::System;
    } else if (EqualsNoCase(calAccent, L"red")) {
        next.calendarAccent = CalendarAccentMode::Red;
    } else {
        next.calendarAccent = CalendarAccentMode::Accent;
    }

    const std::wstring fpsStr = GetStringSettingWithFallback(L"Behavior.TargetFps", L"Animations.TargetFPS", L"Appearance.TargetFPS");
    if (EqualsNoCase(fpsStr, L"auto") || fpsStr.empty()) {
        next.targetFps = 0;
    } else {
        next.targetFps = _wtoi(fpsStr.c_str());
        if (next.targetFps < 0) next.targetFps = 0;
    }

    const std::wstring styleStr = GetStringSettingWithFallback(L"Behavior.AnimationStyle", L"Animations.AnimationStyle", L"Appearance.AnimationStyle");
    if (EqualsNoCase(styleStr, L"smooth")) {
        next.animationStyle = AnimationStyle::Smooth;
    } else if (EqualsNoCase(styleStr, L"bouncy")) {
        next.animationStyle = AnimationStyle::Bouncy;
    } else if (EqualsNoCase(styleStr, L"snappy")) {
        next.animationStyle = AnimationStyle::Snappy;
    } else {
        next.animationStyle = AnimationStyle::Default;
    }

    const std::wstring progressStr = GetStringSettingWithFallback(L"Modules.ProgressStyle", L"Appearance.ProgressStyle");
    if (EqualsNoCase(progressStr, L"wavy")) {
        next.progressStyle = ProgressStyle::Wavy;
    } else if (EqualsNoCase(progressStr, L"squiggle")) {
        next.progressStyle = ProgressStyle::Squiggle;
    } else if (EqualsNoCase(progressStr, L"bar")) {
        next.progressStyle = ProgressStyle::Bar;
    } else {
        next.progressStyle = ProgressStyle::Slim;
    }

    const std::wstring spectrumStr = GetStringSettingWithFallback(L"Modules.SpectrumStyle", L"Appearance.SpectrumStyle");
    if (EqualsNoCase(spectrumStr, L"orb")) {
        next.spectrumStyle = SpectrumStyle::Orb;
    } else if (EqualsNoCase(spectrumStr, L"plasma")) {
        next.spectrumStyle = SpectrumStyle::Plasma;
    } else if (EqualsNoCase(spectrumStr, L"led")) {
        next.spectrumStyle = SpectrumStyle::Led;
    } else {
        next.spectrumStyle = SpectrumStyle::Bars;
    }
    g_spectrumBandsNeeded.store(next.spectrumStyle == SpectrumStyle::Orb ||
                                    next.spectrumStyle == SpectrumStyle::Plasma,
                                std::memory_order_relaxed);
    next.expandedMediaAnim = (Wh_GetIntSetting(L"Modules.ExpandedMediaAnim") != 0) ||
                             (Wh_GetIntSetting(L"Animations.ExpandedMediaTransitions") != 0);
    next.pillCoverAnim = (Wh_GetIntSetting(L"Modules.PillCoverAnim") != 0) ||
                         (Wh_GetIntSetting(L"Animations.PillCoverSpin") != 0);

    const std::wstring speed = GetStringSettingWithFallback(L"Behavior.AnimationSpeed", L"Animations.AnimationSpeed", L"Appearance.AnimationSpeed");
    if (EqualsNoCase(speed, L"very-slow")) {
        next.animationSpeed = 0.5f;
    } else if (EqualsNoCase(speed, L"slow")) {
        next.animationSpeed = 0.75f;
    } else if (EqualsNoCase(speed, L"fast")) {
        next.animationSpeed = 1.35f;
    } else if (EqualsNoCase(speed, L"very-fast")) {
        next.animationSpeed = 1.65f;
    } else if (EqualsNoCase(speed, L"ultra-fast")) {
        next.animationSpeed = 2.0f;
    } else if (!speed.empty()) {
        wchar_t* endPtr = nullptr;
        const float parsedSpeed = wcstof(speed.c_str(), &endPtr);
        next.animationSpeed = (endPtr != speed.c_str() && parsedSpeed >= 0.3f && parsedSpeed <= 3.0f)
                                  ? parsedSpeed
                                  : 1.0f;
    } else {
        next.animationSpeed = 1.0f;
    }

    next.media = Wh_GetIntSetting(L"Modules.Media") != 0;
    next.mediaAutoExpand = Wh_GetIntSetting(L"Modules.MediaAutoExpand") != 0;
    next.volume = Wh_GetIntSetting(L"Modules.Volume") != 0;
    if (!next.volume) {
        std::lock_guard lock(g_stateMutex);
        g_state.volume.active = false;
    }
    next.brightness = Wh_GetIntSetting(L"Modules.Brightness") != 0;
    if (!next.brightness) {
        std::lock_guard lock(g_stateMutex);
        g_state.brightness.active = false;
        g_brightnessInitialized = false;
    }
    next.clipboard = Wh_GetIntSetting(L"Modules.Clipboard") != 0;
    next.statusCountdownProgress = Wh_GetIntSetting(L"Modules.StatusCountdownProgress") != 0;

    next.battery = Wh_GetIntSetting(L"Modules.Battery") != 0;
    next.progress = Wh_GetIntSetting(L"Modules.Progress") != 0;
    next.capsLock = Wh_GetIntSetting(L"Modules.CapsLock") != 0;
    next.timerEnabled = (Wh_GetIntSetting(L"Modules.Timer") != 0) ||
                        (Wh_GetIntSetting(L"Modules.TimerModule") != 0);

    next.hideShowHotkeyEnabled = (Wh_GetIntSetting(L"Shortcuts.HideShowEnabled") != 0) ||
                                 (Wh_GetIntSetting(L"Shortcuts.HideShowHotkeyEnabled") != 0);

    const std::wstring hotkeyModStr = GetStringSettingCopy(L"Shortcuts.HideShowModifiers");
    if (EqualsNoCase(hotkeyModStr, L"ctrl_shift")) {
        next.hideShowModifiers = MOD_CONTROL | MOD_SHIFT;
    } else if (EqualsNoCase(hotkeyModStr, L"alt_shift")) {
        next.hideShowModifiers = MOD_ALT | MOD_SHIFT;
    } else if (EqualsNoCase(hotkeyModStr, L"win_alt")) {
        next.hideShowModifiers = MOD_WIN | MOD_ALT;
    } else if (EqualsNoCase(hotkeyModStr, L"ctrl_alt_shift")) {
        next.hideShowModifiers = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    } else {
        next.hideShowModifiers = MOD_CONTROL | MOD_ALT;
    }
    next.hideShowModifiers |= MOD_NOREPEAT;


    const std::wstring hotkeyKeyStr = GetStringSettingCopy(L"Shortcuts.HideShowKey");
    next.hideShowVk = 'D';
    if (hotkeyKeyStr.size() == 1) {
        const wchar_t ch = towupper(hotkeyKeyStr[0]);
        if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
            next.hideShowVk = static_cast<UINT>(ch);
        }
    }


    next.quickLookup = Wh_GetIntSetting(L"Modules.QuickLookup") != 0;

    const std::wstring lookupModStr = GetStringSettingCopy(L"Shortcuts.LookupModifiers");
    if (EqualsNoCase(lookupModStr, L"ctrl_shift")) {
        next.lookupModifiers = MOD_CONTROL | MOD_SHIFT;
    } else if (EqualsNoCase(lookupModStr, L"alt_shift")) {
        next.lookupModifiers = MOD_ALT | MOD_SHIFT;
    } else if (EqualsNoCase(lookupModStr, L"win_alt")) {
        next.lookupModifiers = MOD_WIN | MOD_ALT;
    } else if (EqualsNoCase(lookupModStr, L"ctrl_alt_shift")) {
        next.lookupModifiers = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    } else {
        next.lookupModifiers = MOD_CONTROL | MOD_ALT;
    }
    next.lookupModifiers |= MOD_NOREPEAT;


    next.lookupVk = VK_SPACE;
    {
        std::wstring keyStr = GetStringSettingCopy(L"Shortcuts.LookupKey");
        const size_t keyFirst = keyStr.find_first_not_of(L" \t\r\n\"'");
        if (keyFirst != std::wstring::npos) {
            keyStr = keyStr.substr(keyFirst, keyStr.find_last_not_of(L" \t\r\n\"'") - keyFirst + 1);
        } else {
            keyStr.clear();
        }
        if (keyStr.size() == 1) {
            const wchar_t ch = towupper(keyStr[0]);
            if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
                next.lookupVk = static_cast<UINT>(ch);
            }
        }
    }

    next.bluetoothIndicator = Wh_GetIntSetting(L"Modules.BluetoothIndicator") != 0;
    next.bluetoothShowBattery = Wh_GetIntSetting(L"Modules.BluetoothShowBattery") != 0;
    next.doNotDisturbIndicator = Wh_GetIntSetting(L"Modules.DoNotDisturbIndicator") != 0;
    next.notificationRespectDnD = Wh_GetIntSetting(L"Modules.NotificationRespectDnD") != 0;


    {
        const std::wstring backdrop = GetStringSettingCopy(L"Themes.BackdropMaterial");
        if (EqualsNoCase(backdrop, L"acrylic")) {
            next.backdropMaterial = BackdropMaterial::Acrylic;
        } else if (EqualsNoCase(backdrop, L"blur")) {
            next.backdropMaterial = BackdropMaterial::Blur;
        } else {
            next.backdropMaterial = BackdropMaterial::None;
        }
    }
    next.liquidGlass = Wh_GetIntSetting(L"Themes.LiquidGlass") != 0;
    next.backdropTint = Clamp(Wh_GetIntSetting(L"Themes.BackdropTint") / 100.0f, 0.0f, 1.0f);
    next.backdropFillAlpha = Clamp(Wh_GetIntSetting(L"Themes.BackdropFillOpacity") / 100.0f, 0.0f, 1.0f);

    next.materialDepth = Wh_GetIntSetting(L"Themes.MaterialDepth") != 0;
    next.dropShadow = Wh_GetIntSetting(L"Themes.DropShadow") != 0;
    next.accentBloom = Clamp(Wh_GetIntSetting(L"Themes.AccentBloom") / 100.0f, 0.0f, 2.0f);
    next.textScale = Clamp(Wh_GetIntSetting(L"Themes.TextScale") / 100.0f, 0.7f, 1.6f);


    next.showSeconds = Wh_GetIntSetting(L"Modules.ShowSeconds") != 0;
    const std::wstring clockMode = GetStringSettingCopy(L"Modules.ClockFormat");
    next.clockFollowSystem = clockMode.empty() || EqualsNoCase(clockMode, L"system");
    next.use24HourClock = EqualsNoCase(clockMode, L"24h");
    next.dateFormat = GetStringSettingCopy(L"Modules.DateFormat");
    next.dateFirst = Wh_GetIntSetting(L"Modules.DateFirst") != 0;
    const std::wstring firstDay = GetStringSettingCopy(L"Modules.FirstDayOfWeek");
    if (EqualsNoCase(firstDay, L"monday")) {
        next.firstDayOfWeek = 1;
    } else if (EqualsNoCase(firstDay, L"sunday")) {
        next.firstDayOfWeek = 0;
    } else {
        next.firstDayOfWeek = -1;
    }
    next.mediaPillClock = Wh_GetIntSetting(L"Modules.MediaPillClock") != 0;


    const std::wstring langSetting = GetStringSettingCopy(L"Modules.Language");
    if (EqualsNoCase(langSetting, L"vi")) {
        next.language = L"vi";
        g_uiVietnamese.store(true, std::memory_order_relaxed);
    } else if (EqualsNoCase(langSetting, L"en")) {
        next.language = L"en";
        g_uiVietnamese.store(false, std::memory_order_relaxed);
    } else {
        next.language = L"auto";
        const LANGID uiLang = GetUserDefaultUILanguage();
        g_uiVietnamese.store((uiLang & 0x3FF) == LANG_VIETNAMESE, std::memory_order_relaxed);
    }
    next.velunaIntegration = Wh_GetIntSetting(L"Modules.VelunaIntegration") != 0;


    next.fileTrayModule = Wh_GetIntSetting(L"Modules.FileTrayModule") != 0;
    next.fileTrayMaxItems = ClampInt(Wh_GetIntSetting(L"Modules.FileTrayMaxItems"), 1, 25);
    next.fileTrayPersist = Wh_GetIntSetting(L"Modules.FileTrayPersist") != 0;


    next.mediaExpandBlocklist.clear();
    {
        const std::wstring raw = GetStringSettingCopy(L"Modules.MediaExpandBlocklist");
        size_t start = 0;
        while (start <= raw.size()) {
            const size_t comma = raw.find(L',', start);
            const size_t end = (comma == std::wstring::npos) ? raw.size() : comma;
            std::wstring token = raw.substr(start, end - start);
            const size_t a = token.find_first_not_of(L" \t\r\n");
            if (a != std::wstring::npos) {
                const size_t b = token.find_last_not_of(L" \t\r\n");
                std::wstring entry = token.substr(a, b - a + 1);


                std::transform(entry.begin(), entry.end(), entry.begin(),
                               [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });
                next.mediaExpandBlocklist.push_back(std::move(entry));
            }
            if (comma == std::wstring::npos) {
                break;
            }
            start = comma + 1;
        }
    }


    next.gameOverlayShowFps = Wh_GetIntSetting(L"Modules.GameOverlayShowFps") != 0;
    next.gameOverlayShowCpu = Wh_GetIntSetting(L"Modules.GameOverlayShowCpu") != 0;
    next.gameOverlayShowGpu = Wh_GetIntSetting(L"Modules.GameOverlayShowGpu") != 0;
    next.gameOverlayShowRam = Wh_GetIntSetting(L"Modules.GameOverlayShowRam") != 0;
    next.gameOverlayShowDisk = Wh_GetIntSetting(L"Modules.GameOverlayShowDisk") != 0;
    next.gameOverlayCompact = Wh_GetIntSetting(L"Modules.GameOverlayCompact") != 0;
    next.tintOpacity = Clamp(Wh_GetIntSetting(L"Themes.TintIntensity") / 100.0f, 0.0f, 1.0f);
    const int settingOpacity = Wh_GetIntSetting(L"Themes.PillOpacity");
    const int localOpacity = Wh_GetIntValue(L"PillOpacityOverride", -1);
    g_pillOpacityOverride.store(localOpacity);
    g_gameOverlayPinned.store(Wh_GetIntValue(L"GameOverlayPinned", 0) != 0);
    g_pinnedExpanded.store(Wh_GetIntValue(L"PinnedExpanded", 0) != 0);
    next.pillOpacity = Clamp((localOpacity >= 0 ? localOpacity : settingOpacity) / 100.0f,
                             0.35f, 1.0f);
    next.gameOverlay = Wh_GetIntSetting(L"Modules.GameOverlay") != 0;
    next.showMetricText = Wh_GetIntSetting(L"Modules.ShowMetricText") != 0;
    next.weather = Wh_GetIntSetting(L"Modules.Weather") != 0;
    next.weatherCity = GetStringSettingWithFallback(L"Modules.WeatherCity", L"Weather.WeatherCity", L"CalendarWeather.WeatherCity");
    next.weatherFahrenheit = Wh_GetIntSetting(L"Modules.WeatherFahrenheit") != 0;
    next.lyrics = Wh_GetIntSetting(L"Modules.Lyrics") != 0;
    next.lyricsVisualizer = Wh_GetIntSetting(L"Modules.LyricsVisualizer") != 0;
    next.karaokeLyrics = Wh_GetIntSetting(L"Modules.KaraokeLyrics") != 0;
    next.karaokeLetterGlow = Wh_GetIntSetting(L"Modules.KaraokeLetterGlow") != 0;
    next.lyricsNeighborLinesVisible = Wh_GetIntSetting(L"Modules.LyricsNeighborLinesVisible") != 0;
    next.lyricsOffsetMs = ClampInt(Wh_GetIntSetting(L"Modules.LyricsOffsetMs"),
                                   -kLyricsOffsetLimitMs, kLyricsOffsetLimitMs);
    next.lyricsOffsetBtMs = ClampInt(Wh_GetIntSetting(L"Modules.LyricsOffsetBluetoothMs"),
                                     -kLyricsOffsetLimitMs, kLyricsOffsetLimitMs);
    PublishLyricsOffsets(next.lyricsOffsetMs, next.lyricsOffsetBtMs);
    next.lyricsCache = Wh_GetIntSetting(L"Modules.LyricsCache") != 0;
    {
        const std::wstring capStr = GetStringSettingCopy(L"Modules.LyricsCacheMaxMB");
        int capMb = 25;
        if (capStr == L"0") {
            capMb = 0;
        } else if (!capStr.empty()) {
            const int parsed = _wtoi(capStr.c_str());
            if (parsed > 0) capMb = ClampInt(parsed, 1, 1024);
        }
        next.lyricsCacheMaxMB = capMb;
    }
    const std::wstring hideSec = GetStringSettingWithFallback(L"Behavior.AutoHideIdleSeconds", L"Appearance.AutoHideIdleSeconds");
    next.autoHideIdleSeconds = hideSec.empty() ? 0 : _wtoi(hideSec.c_str());
    next.unhideOnHover = Wh_GetIntSetting(L"Behavior.UnhideOnHover") != 0;
    next.alwaysOnTop = Wh_GetIntSetting(L"Behavior.AlwaysOnTop") != 0;
    const int localExpandOnHover = Wh_GetIntValue(L"ExpandOnHoverOverride", -1);
    next.expandOnHover = localExpandOnHover >= 0 ? (localExpandOnHover != 0) : (Wh_GetIntSetting(L"Behavior.ExpandOnHover") != 0);

    next.collapsedLyrics = Wh_GetIntValue(L"CollapsedLyrics", 0) != 0;
    next.lyricsPinnedFirst = Wh_GetIntValue(L"LyricsPinnedFirst", 0) != 0;
    {

        const int mediaTabLyricsSetting = Wh_GetIntSetting(L"Modules.MediaTabLyrics") != 0 ? 1 : 0;
        int mediaTabLyricsOverride = Wh_GetIntValue(L"MediaTabLyricsOverride", -1);
        if (mediaTabLyricsOverride >= 0 &&
            Wh_GetIntValue(L"MediaTabLyricsOverrideBase", -1) != mediaTabLyricsSetting) {
            Wh_SetIntValue(L"MediaTabLyricsOverride", -1);
            mediaTabLyricsOverride = -1;
        }
        next.mediaTabLyrics = mediaTabLyricsOverride >= 0 ? (mediaTabLyricsOverride != 0)
                                                          : (mediaTabLyricsSetting != 0);
    }
    next.autoDpiScale = Wh_GetIntSetting(L"Appearance.AutoDpiScale") != 0;
    next.offsetX = Wh_GetIntSetting(L"Appearance.OffsetX");
    next.offsetY = Wh_GetIntSetting(L"Appearance.OffsetY");
    next.separateExpandedOffsetY = Wh_GetIntSetting(L"Appearance.SeparateExpandedOffsetY") != 0;
    next.offsetYExpanded = Wh_GetIntSetting(L"Appearance.OffsetYExpanded");


    std::wstring shapeStr = GetStringSettingCopy(L"Appearance.ShapeStyle");
    static std::wstring s_lastConfiguredShape = L"";
    if (!shapeStr.empty() && shapeStr != s_lastConfiguredShape) {
        s_lastConfiguredShape = shapeStr;
        Wh_SetIntValue(L"W11StyleOverride", -1);
        Wh_SetIntValue(L"NotchStyleOverride", -1);
    }
    bool baseW11 = EqualsNoCase(shapeStr, L"w11");
    bool baseNotch = EqualsNoCase(shapeStr, L"notch");

    const int localW11Style = Wh_GetIntValue(L"W11StyleOverride", -1);
    next.w11Style = localW11Style >= 0 ? (localW11Style != 0) : baseW11;

    const int localNotchStyle = Wh_GetIntValue(L"NotchStyleOverride", -1);
    next.notchStyle = localNotchStyle >= 0 ? (localNotchStyle != 0) : baseNotch;


    if (IsBottomPosition(next.position)) {
        next.notchStyle = false;
    }


    auto resolveColor = [](const wchar_t* settingKey,
                           std::initializer_list<const wchar_t*> defaultHexes,
                           D2D1_COLOR_F presetColor) -> D2D1_COLOR_F {
        const std::wstring value = GetStringSettingCopy(settingKey);
        if (value.empty()) {
            return presetColor;
        }


        const D2D1_COLOR_F sentinel = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
        const D2D1_COLOR_F parsed = ColorFromHex(value, sentinel);
        if (parsed.r == sentinel.r && parsed.g == sentinel.g &&
            parsed.b == sentinel.b && parsed.a == sentinel.a) {

            return presetColor;
        }

        for (const wchar_t* defaultHex : defaultHexes) {
            const D2D1_COLOR_F defaults = ColorFromHex(defaultHex, sentinel);
            if (parsed.r == defaults.r && parsed.g == defaults.g &&
                parsed.b == defaults.b && parsed.a == defaults.a) {
                return presetColor;
            }
        }
        return parsed;
    };

    auto applyPreset = [&](Settings& target, int idx) {
        const ThemePalette& p = kThemePalettes[idx];
        target.pillBgColor = resolveColor(
            L"Themes.PillBgColor", {kThemePalettes[0].bg, L"#0D0D0F"},
            ColorFromHex(p.bg, D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f)));
        target.textPrimaryColor = resolveColor(
            L"Themes.TextPrimaryColor", {L"#FFFFFF", L"#F7F7F7"},
            ColorFromHex(p.fg, D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)));
        target.textSecondaryColor = resolveColor(
            L"Themes.TextSecondaryColor", {kThemePalettes[0].sec, L"#B0B0B8", L"#888888"},
            ColorFromHex(p.sec, D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f)));
        target.contourBorderColor = resolveColor(
            L"Themes.ContourBorderHex", {kThemePalettes[0].border, L"#333338"},
            ColorFromHex(p.border, D2D1::ColorF(0.118f, 0.118f, 0.133f, 1.0f)));
    };

    std::wstring themePresetStr = GetStringSettingCopy(L"Themes.ThemePreset");


    if (Wh_GetIntValue(kThemeValueName, -1) < 0) {
        const int legacy = Wh_GetIntValue(kLegacyThemeValueName, -1);
        if (legacy >= 0) {
            int migrated;
            switch (legacy) {
                case 0:  migrated = 0; break;
                case 1:  migrated = 1; break;
                case 2:  migrated = 2; break;
                case 3:  migrated = 6; break;
                case 4:  migrated = 1; break;
                default: migrated = kCustomThemeIndex; break;
            }
            Wh_SetIntValue(kThemeValueName, migrated);
        }
    }

    static std::wstring s_lastConfiguredPreset = L"";
    if (!themePresetStr.empty() && themePresetStr != s_lastConfiguredPreset) {
        s_lastConfiguredPreset = themePresetStr;
        const int fromSettings = ThemeIndexFromId(themePresetStr);
        if (fromSettings >= 0) {
            Wh_SetIntValue(kThemeValueName, fromSettings);
        }
    }

    const int theme = Wh_GetIntValue(kThemeValueName, -1);
    if (theme >= 0 && theme < kCustomThemeIndex) {
        next.themePreset = static_cast<ThemePreset>(theme);
        applyPreset(next, theme);
    } else if (theme >= kCustomThemeIndex || EqualsNoCase(themePresetStr, L"custom")) {

        next.themePreset = ThemePreset::Custom;
        next.pillBgColor = ColorFromHex(GetStringSettingCopy(L"Themes.PillBgColor"),
                                        D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f));
        next.textPrimaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextPrimaryColor"),
                                             D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f));
        next.textSecondaryColor = ColorFromHex(GetStringSettingCopy(L"Themes.TextSecondaryColor"),
                                               D2D1::ColorF(0.608f, 0.608f, 0.647f, 1.0f));
        next.contourBorderColor = ColorFromHex(GetStringSettingCopy(L"Themes.ContourBorderHex"),
                                               D2D1::ColorF(0.118f, 0.118f, 0.133f, 1.0f));
    } else {
        const int fromSettings = ThemeIndexFromId(themePresetStr);
        const int presetIdx = (fromSettings >= 0 && fromSettings < kCustomThemeIndex) ? fromSettings : 0;
        next.themePreset = static_cast<ThemePreset>(presetIdx);
        applyPreset(next, presetIdx);
    }


    if (next.themePreset == ThemePreset::Graphite && localOpacity < 0) {
        next.pillOpacity = 0.88f;
    }

    next.borderMergedMode = Wh_GetIntSetting(L"Appearance.BorderMergedMode") != 0;
    next.autoHideFullscreen = Wh_GetIntSetting(L"Behavior.AutoHideFullscreen") != 0;
    next.hardwareMonitorModule = (Wh_GetIntSetting(L"Modules.HardwareMonitor") != 0) ||
                                 (Wh_GetIntSetting(L"Modules.HardwareMonitorModule") != 0);
    const std::wstring borderModeStr = GetStringSettingWithFallback(L"Themes.ContourBorder", L"Themes.ContourBorderMode");
    if (EqualsNoCase(borderModeStr, L"borderless")) {
        next.contourBorderMode = ContourBorderMode::Borderless;
        next.contourBorderEnabled = false;
    } else if (EqualsNoCase(borderModeStr, L"auto")) {
        next.contourBorderMode = ContourBorderMode::Auto;
        next.contourBorderEnabled = true;
    } else if (EqualsNoCase(borderModeStr, L"default")) {
        next.contourBorderMode = ContourBorderMode::Default;
        next.contourBorderEnabled = true;
    } else {
        next.contourBorderEnabled = true;
        next.contourBorderMode = next.contourBorderEnabled ? ContourBorderMode::Default : ContourBorderMode::Borderless;
    }
    next.clockAccentGlow = Wh_GetIntSetting(L"Themes.ClockAccentGlow") != 0;
    bool settingsChangedWhileHidden = (g_autoHiddenParked.load() || g_manuallyHidden.load());
    bool unhideRequested = (next.autoHideIdleSeconds == 0) ||
                           (next.unhideOnHover && !g_settings.unhideOnHover);
    if (unhideRequested || (settingsChangedWhileHidden && next.autoHideIdleSeconds == 0)) {
        g_autoHiddenParked = false;
        g_manuallyHidden = false;
        Wh_SetIntValue(L"ManuallyHidden", 0);
        g_hotkeyUnhideUntil.store(NowSeconds() + (next.autoHideIdleSeconds > 0 ? next.autoHideIdleSeconds : 6.0));
        if (g_hwnd) {
            ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
            PostMessageW(g_hwnd, WM_APP_NEW_EVENT, 0, 0);
        }
    } else if (settingsChangedWhileHidden && next.unhideOnHover) {
        g_autoHiddenParked = false;
        g_manuallyHidden = false;
        Wh_SetIntValue(L"ManuallyHidden", 0);
        g_hotkeyUnhideUntil.store(NowSeconds() + (next.autoHideIdleSeconds > 0 ? next.autoHideIdleSeconds : 6.0));
        if (g_hwnd) {
            ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
            PostMessageW(g_hwnd, WM_APP_NEW_EVENT, 0, 0);
        }
    }


    next.privacyDots = Wh_GetIntSetting(L"Indicators.PrivacyDots") != 0;
    next.privacyDotsMic = Wh_GetIntSetting(L"Indicators.PrivacyDotsMic") != 0;
    next.privacyDotsCam = Wh_GetIntSetting(L"Indicators.PrivacyDotsCam") != 0;
    next.privacyDotsPulse = true;

    std::wstring micHexStr = GetStringSettingWithFallback(L"Indicators.PrivacyDotsMicHex", L"Indicators.MicDotHex", L"Modules.PrivacyDotsMicHex");
    next.privacyDotsMicHex = ColorFromHex(micHexStr, D2D1::ColorF(1.0f, 0.584f, 0.0f, 1.0f));

    std::wstring camHexStr = GetStringSettingWithFallback(L"Indicators.PrivacyDotsCamHex", L"Indicators.CamDotHex", L"Modules.PrivacyDotsCamHex");
    next.privacyDotsCamHex = ColorFromHex(camHexStr, D2D1::ColorF(0.204f, 0.780f, 0.349f, 1.0f));


    next.privacyDotsEnabled = next.privacyDots;
    next.privacyDotPulsing = next.privacyDotsPulse;
    next.micDotColor = next.privacyDotsMicHex;
    next.camDotColor = next.privacyDotsCamHex;

    g_pinnedExpanded.store(false);
    Wh_SetIntValue(L"PinnedExpanded", 0);


    bool cityChanged = false;
    bool hotkeySettingChanged = false;
    bool backdropChanged = false;
    bool capsLockChanged = false;
    {
        std::lock_guard lock(g_settingsMutex);
        cityChanged = next.weatherCity != g_settings.weatherCity;
        capsLockChanged = next.capsLock != g_settings.capsLock;
        hotkeySettingChanged =
            next.hideShowHotkeyEnabled != g_settings.hideShowHotkeyEnabled ||
            next.hideShowModifiers != g_settings.hideShowModifiers ||
            next.hideShowVk != g_settings.hideShowVk ||
            next.quickLookup != g_settings.quickLookup ||
            next.lookupModifiers != g_settings.lookupModifiers ||
            next.lookupVk != g_settings.lookupVk;
        backdropChanged =
            next.backdropMaterial != g_settings.backdropMaterial ||
            std::fabs(next.backdropTint - g_settings.backdropTint) > 0.001f ||
            std::fabs(next.backdropFillAlpha - g_settings.backdropFillAlpha) > 0.001f ||
            next.alwaysOnTop != g_settings.alwaysOnTop;
        g_settings = std::move(next);
    }
    g_layoutDirty = true;
    if (cityChanged && g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }


    if (capsLockChanged) {
        NotifyKeyboardThreadSettingChanged();
    }


    if (hotkeySettingChanged) {
        if (g_hwnd) {
            PostMessageW(g_hwnd, WM_APP_APPLY_HOTKEY, 0, 0);
        }
    }


    if (backdropChanged && g_hwnd) {
        PostMessageW(g_hwnd, WM_APP_APPLY_BACKDROP, 0, 0);
    }
}

void EnableBlurBehind(HWND hwnd) {
    DWM_BLURBEHIND blur = {};
    blur.dwFlags = DWM_BB_ENABLE;
    blur.fEnable = FALSE;
    DwmEnableBlurBehindWindow(hwnd, &blur);
}


namespace Backdrop {


bool ScreenClipUiActive() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) return false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return false;
    wchar_t path[MAX_PATH] = {};
    DWORD n = MAX_PATH;
    bool hit = false;
    if (QueryFullProcessImageNameW(h, 0, path, &n)) {
        const wchar_t* name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        hit = _wcsicmp(name, L"SnippingTool.exe") == 0 ||
              _wcsicmp(name, L"ScreenClippingHost.exe") == 0;
    }
    CloseHandle(h);
    return hit;
}


bool ClipUiActiveCached() {
    static std::atomic<ULONGLONG> lastCheck{0};
    static std::atomic<bool> last{false};
    const ULONGLONG now = GetTickCount64();
    if (now - lastCheck.load() >= 100) {
        last.store(ScreenClipUiActive());
        lastCheck.store(now);
    }
    return last.load();
}

}


namespace DwmBackdrop {

struct AccentPolicy {
    int accentState;
    int accentFlags;
    DWORD gradientColor;
    DWORD animationId;
};

struct CompositionAttribData {
    int attrib;
    PVOID data;
    SIZE_T size;
};

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, CompositionAttribData*);

constexpr int kAccentDisabled = 0;
constexpr int kAccentEnableBlurBehind = 3;
constexpr int kAccentEnableAcrylicBlurBehind = 4;
constexpr int kWcaAccentPolicy = 19;
constexpr int kWcaTransitionsForcedisabled = 3;
constexpr int kMaxPills = 2;
constexpr wchar_t kClassName[] = L"DynamicIslandBackdrop";

struct Slot {
    HWND hwnd = nullptr;
    int x = 0, y = 0, w = 0, h = 0;
    int radius = -1;
    int lift = -1;
    bool visible = false;
    bool topMost = false;
    int accentState = -1;
    DWORD accentColor = 0;
};

Slot g_slots[kMaxPills];
SetWindowCompositionAttribute_t g_setWca = nullptr;
bool g_resolved = false;
bool g_supported = false;
bool g_classRegistered = false;


struct SyncFingerprint {
    HWND island = nullptr;
    POINT origin = {0, 0};
    int count = 0;
    int material = -1;
    DWORD color = 0;
    int state = -1;
    bool notch = false;
    int x[kMaxPills] = {};
    int y[kMaxPills] = {};
    int w[kMaxPills] = {};
    int h[kMaxPills] = {};
    int radius[kMaxPills] = {};
    int lift[kMaxPills] = {};
};
SyncFingerprint g_lastSync = {};

bool WindowsBuildAtLeast(DWORD build) {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE nt = GetModuleHandleW(L"ntdll.dll");
    auto fn = nt ? reinterpret_cast<RtlGetVersion_t>(GetProcAddress(nt, "RtlGetVersion")) : nullptr;
    if (!fn) return false;
    OSVERSIONINFOW vi = {};
    vi.dwOSVersionInfoSize = sizeof(vi);
    return fn(&vi) == 0 && vi.dwBuildNumber >= build;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_ERASEBKGND:
            return 1;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void Resolve() {
    if (g_resolved) return;
    g_resolved = true;
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    g_setWca = user32 ? reinterpret_cast<SetWindowCompositionAttribute_t>(
                            GetProcAddress(user32, "SetWindowCompositionAttribute"))
                      : nullptr;
    g_supported = g_setWca && WindowsBuildAtLeast(17134);
}


bool Available() {
    Resolve();
    return g_supported;
}

DWORD ColorToAccentAbgr(const D2D1_COLOR_F& tint, float tintAlpha) {
    auto to8 = [](float v) {
        return static_cast<DWORD>(std::clamp(static_cast<int>(std::lround(v * 255.0f)), 0, 255));
    };
    DWORD alpha = to8(tintAlpha);
    if (alpha == 0) alpha = 1;
    return (alpha << 24) | (to8(tint.b) << 16) | (to8(tint.g) << 8) | to8(tint.r);
}

void DisableTransitions(HWND hwnd) {
    BOOL disable = TRUE;
    CompositionAttribData data = {kWcaTransitionsForcedisabled, &disable, sizeof(disable)};
    g_setWca(hwnd, &data);
}

void ApplyAccent(Slot& s, int state, DWORD color) {
    if (!s.hwnd || !g_setWca) return;
    if (s.accentState == state && s.accentColor == color) return;
    AccentPolicy policy = {};
    policy.accentState = state;
    policy.accentFlags = 0x10;
    policy.gradientColor = color;
    CompositionAttribData data = {kWcaAccentPolicy, &policy, sizeof(policy)};
    g_setWca(s.hwnd, &data);
    s.accentState = state;
    s.accentColor = color;
}

void ClearAccent(Slot& s) {
    if (!s.hwnd || !g_setWca) {
        s.accentState = -1;
        s.accentColor = 0;
        return;
    }
    if (s.accentState == kAccentDisabled) return;
    AccentPolicy policy = {};
    policy.accentState = kAccentDisabled;
    CompositionAttribData data = {kWcaAccentPolicy, &policy, sizeof(policy)};
    g_setWca(s.hwnd, &data);
    s.accentState = kAccentDisabled;
    s.accentColor = 0;
}

HINSTANCE GetModModuleHandle() {
    HMODULE hMod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&GetModModuleHandle), &hMod) && hMod) {
        return hMod;
    }
    return GetModuleHandleW(nullptr);
}

HWND CreateBackdropWindow(HWND owner) {
    HINSTANCE inst = GetModModuleHandle();
    if (!g_classRegistered) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = WndProc;
        wc.hInstance = inst;
        wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        wc.lpszClassName = kClassName;
        if (!RegisterClassExW(&wc)) {
            return nullptr;
        }
        g_classRegistered = true;
    }


    DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
    if (g_settings.alwaysOnTop) exStyle |= WS_EX_TOPMOST;
    HWND hwnd = CreateWindowExW(exStyle, kClassName, L"", WS_POPUP, 0, 0, 16, 16, nullptr, nullptr,
                                inst, nullptr);
    if (!hwnd) return nullptr;
    DisableTransitions(hwnd);
    return hwnd;
}

void HideSlot(Slot& s) {
    if (s.hwnd && s.visible) {
        ClearAccent(s);
        ShowWindow(s.hwnd, SW_HIDE);
    }
    s.visible = false;

    s.accentState = -1;
}

void HideAll() {
    for (Slot& s : g_slots) HideSlot(s);
    g_lastSync = {};
}

void DestroyAll() {
    for (Slot& s : g_slots) {
        if (s.hwnd && IsWindow(s.hwnd)) {
            DestroyWindow(s.hwnd);
        }
        s = Slot{};
    }
    g_lastSync = {};
    if (g_classRegistered) {
        UnregisterClassW(kClassName, GetModModuleHandle());
        g_classRegistered = false;
    }
}


void UpdateRegion(Slot& s, int w, int h, int radius, int lift) {
    if (s.radius == radius && s.lift == lift && s.w == w && s.h == h) return;
    const int diameter = radius * 2;
    HRGN region = CreateRoundRectRgn(0, -lift, w + 1, h + 1, diameter, diameter);
    if (region && SetWindowRgn(s.hwnd, region, FALSE) == 0) {
        DeleteObject(region);
    }
    s.radius = radius;
    s.lift = lift;
}

void EnsureTopMost(Slot& s, bool wantTopMost) {
    if (!s.hwnd || s.topMost == wantTopMost) return;


    SetWindowPos(s.hwnd, wantTopMost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    s.topMost = wantTopMost;
}


void EnsureBehind(HWND island) {
    if (!island) return;
    HWND prev = island;
    for (Slot& s : g_slots) {
        if (s.hwnd && s.visible) {
            SetWindowPos(s.hwnd, prev, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            prev = s.hwnd;
        }
    }
}


void PlaceSlot(Slot& s, HWND prev, int x, int y, int w, int h, int radius, int lift,
               bool wantTopMost) {
    EnsureTopMost(s, wantTopMost);
    UpdateRegion(s, w, h, radius, lift);
    const bool moved = x != s.x || y != s.y || w != s.w || h != s.h;
    const bool stacked = GetWindow(prev, GW_HWNDNEXT) == s.hwnd;
    if (moved || !stacked || !s.visible) {
        UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;
        if (stacked) flags |= SWP_NOZORDER;
        if (!s.visible) flags |= SWP_SHOWWINDOW;
        SetWindowPos(s.hwnd, prev, x, y, w, h, flags);
    }
    s.x = x;
    s.y = y;
    s.w = w;
    s.h = h;
    s.visible = true;
}


void Sync(HWND island, POINT origin, const D2D1_RECT_F* rects, const float* radii, int count,
          bool notch, BackdropMaterial material, const D2D1_COLOR_F& tint, float tintAlpha) {
    if (material == BackdropMaterial::None || count <= 0 || !island || !IsWindowVisible(island) ||
        !Available() || Backdrop::ClipUiActiveCached()) {
        HideAll();
        return;
    }
    count = std::min(count, kMaxPills);

    int state = kAccentEnableBlurBehind;
    DWORD color = ColorToAccentAbgr(tint, tintAlpha * 0.22f);
    if (material == BackdropMaterial::Acrylic) {
        state = kAccentEnableAcrylicBlurBehind;
        color = ColorToAccentAbgr(tint, tintAlpha);
    }


    struct Geom {
        int x, y, w, h, radius, lift;
        bool valid;
    } geom[kMaxPills] = {};
    for (int i = 0; i < count; ++i) {
        const D2D1_RECT_F& r = rects[i];

        constexpr int inset = 3;
        const int x = static_cast<int>(std::lround(origin.x + r.left)) + inset;
        const int y = static_cast<int>(std::lround(origin.y + r.top)) + (notch ? 0 : inset);
        const int right = static_cast<int>(std::lround(origin.x + r.right)) - inset;
        const int bottom = static_cast<int>(std::lround(origin.y + r.bottom)) - inset;
        const int w = right - x;
        const int h = bottom - y;
        if (w < 4 || h < 4) {
            geom[i].valid = false;
            continue;
        }
        int radius = static_cast<int>(std::lround(radii[i])) - inset;
        radius = std::clamp(radius, 0, std::min(w, h) / 2);
        geom[i] = {x, y, w, h, radius, notch ? radius : 0, true};
    }

    const bool wantTopMost = g_settings.alwaysOnTop;
    bool unchanged = g_lastSync.island == island && g_lastSync.origin.x == origin.x &&
                     g_lastSync.origin.y == origin.y && g_lastSync.count == count &&
                     g_lastSync.material == static_cast<int>(material) &&
                     g_lastSync.color == color && g_lastSync.state == state &&
                     g_lastSync.notch == notch;
    if (unchanged && count > 0 && g_slots[0].hwnd && g_slots[0].visible) {

        if (GetWindow(island, GW_HWNDNEXT) != g_slots[0].hwnd) {
            unchanged = false;
        }
    }
    if (unchanged) {
        for (int i = 0; i < count; ++i) {
            if (!geom[i].valid) {
                if (g_slots[i].visible) {
                    unchanged = false;
                    break;
                }
                continue;
            }
            if (g_lastSync.x[i] != geom[i].x || g_lastSync.y[i] != geom[i].y ||
                g_lastSync.w[i] != geom[i].w || g_lastSync.h[i] != geom[i].h ||
                g_lastSync.radius[i] != geom[i].radius || g_lastSync.lift[i] != geom[i].lift ||
                !g_slots[i].visible || g_slots[i].topMost != wantTopMost) {
                unchanged = false;
                break;
            }
        }
    }
    if (unchanged) {

        for (int i = 0; i < count; ++i) {
            if (geom[i].valid && g_slots[i].hwnd) {
                ApplyAccent(g_slots[i], state, color);
            }
        }
        return;
    }

    HWND prev = island;
    for (int i = 0; i < count; ++i) {
        Slot& s = g_slots[i];
        if (!geom[i].valid) {
            HideSlot(s);
            continue;
        }
        if (!s.hwnd) {
            s.hwnd = CreateBackdropWindow(island);
            s.topMost = wantTopMost;
            if (!s.hwnd) continue;
        }
        ApplyAccent(s, state, color);
        PlaceSlot(s, prev, geom[i].x, geom[i].y, geom[i].w, geom[i].h, geom[i].radius,
                  geom[i].lift, wantTopMost);
        prev = s.hwnd;
    }
    for (int i = count; i < kMaxPills; ++i) HideSlot(g_slots[i]);

    g_lastSync.island = island;
    g_lastSync.origin = origin;
    g_lastSync.count = count;
    g_lastSync.material = static_cast<int>(material);
    g_lastSync.color = color;
    g_lastSync.state = state;
    g_lastSync.notch = notch;
    for (int i = 0; i < kMaxPills; ++i) {
        if (i < count && geom[i].valid) {
            g_lastSync.x[i] = geom[i].x;
            g_lastSync.y[i] = geom[i].y;
            g_lastSync.w[i] = geom[i].w;
            g_lastSync.h[i] = geom[i].h;
            g_lastSync.radius[i] = geom[i].radius;
            g_lastSync.lift[i] = geom[i].lift;
        } else {
            g_lastSync.x[i] = g_lastSync.y[i] = g_lastSync.w[i] = g_lastSync.h[i] = 0;
            g_lastSync.radius[i] = g_lastSync.lift[i] = 0;
        }
    }
}

}


void ApplyBackdropMaterial(HWND) {
    if (g_settings.backdropMaterial == BackdropMaterial::None) {
        DwmBackdrop::HideAll();
    }
    g_layoutDirty = true;
}


void ApplyHideShowHotkey() {


    ApplyLookupHotkey();
    if (!g_hwnd) {
        return;
    }

    if (g_hotkeyRegistered) {
        UnregisterHotKey(g_hwnd, ID_HIDE_SHOW_HOTKEY);
        g_hotkeyRegistered = false;
    }

    if (g_settings.hideShowHotkeyEnabled) {
        if (RegisterHotKey(g_hwnd, ID_HIDE_SHOW_HOTKEY, g_settings.hideShowModifiers,
                           g_settings.hideShowVk)) {
            g_registeredHotkeyModifiers = g_settings.hideShowModifiers;
            g_registeredHotkeyVk = g_settings.hideShowVk;
            g_hotkeyRegistered = true;
        } else {
            Wh_Log(L"Failed to register hide/show hotkey (error %lu).", GetLastError());
        }
    }
}


RECT GetAnchorWorkRect(HMONITOR* outMonitor = nullptr) {
    HMONITOR selectedMonitor = GetAnchorMonitor();
    if (outMonitor) {
        *outMonitor = selectedMonitor;
    }
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(selectedMonitor, &mi);
    return mi.rcWork;
}


int ResolveOffsetY(float windowHeight) {
    if (!g_settings.separateExpandedOffsetY) {
        return g_settings.offsetY;
    }

    const float scale = std::max(0.05f, g_settings.sizeScale);
    const float pillHeight = std::max(0.0f, windowHeight - kRenderPadY * 2.0f) / scale;


    constexpr float kCollapsedHeight = 44.0f;
    const float span = MediaLayout::kExpandedHeight - kCollapsedHeight;
    const float t = (span <= 1.0f) ? 0.0f
                                   : Clamp((pillHeight - kCollapsedHeight) / span, 0.0f, 1.0f);

    const float collapsed = static_cast<float>(g_settings.offsetY);
    const float expanded = static_cast<float>(g_settings.offsetYExpanded);
    return static_cast<int>(std::lround(collapsed + (expanded - collapsed) * t));
}


POINT ComputeOverlayOrigin(int height, float pillWidth, float* subX) {
    RECT work = GetAnchorWorkRect();
    const bool flushTop = g_settings.notchStyle || g_settings.borderMergedMode;
    const float workW = static_cast<float>(work.right - work.left);

    float pillLeft = work.left + (workW - pillWidth) * 0.5f;
    int y = flushTop ? work.top : (work.top + 8);

    switch (g_settings.position) {
        case Position::TopLeft:
            pillLeft = work.left + 16.0f;
            break;
        case Position::TopRight:
            pillLeft = work.right - pillWidth - 16.0f;
            break;
        case Position::BottomCenter:
            y = work.bottom - height - 40;
            break;
        case Position::BottomLeft:
            pillLeft = work.left + 16.0f;
            y = work.bottom - height - 40;
            break;
        case Position::BottomRight:
            pillLeft = work.right - pillWidth - 16.0f;
            y = work.bottom - height - 40;
            break;
        case Position::TopCenter:
        default:
            break;
    }

    pillLeft += static_cast<float>(g_settings.offsetX);
    const float windowLeft = pillLeft - kRenderPadX;
    const float windowLeftFloor = std::floor(windowLeft);
    if (subX) {
        *subX = windowLeft - windowLeftFloor;
    }

    y += ResolveOffsetY(static_cast<float>(height));
    return POINT{static_cast<LONG>(windowLeftFloor), static_cast<LONG>(y)};
}


constexpr float kStageContentWidth = 880.0f;
constexpr float kStageContentHeight = 320.0f;


constexpr bool kUseDirtyRect = true;

struct StageLayout {
    POINT origin = {0, 0};
    int width = 0;
    int height = 0;
    float pillLeft = 0.0f;
    float pillTop = 0.0f;
};


struct PillClientRect {
    float left = 0.0f, top = 0.0f, right = 0.0f, bottom = 0.0f;
    bool valid = false;
};
PillClientRect g_pillClientRect;


inline bool UsesFixedStage(const Settings&) {
    return true;
}

StageLayout ComputeStageLayout(const Settings& settings, float pillW, float pillH) {
    StageLayout s;
    const bool flushTop = settings.notchStyle || settings.borderMergedMode;
    pillW = std::max(pillW, 0.0f);

    if (!UsesFixedStage(settings)) {

        s.height = std::max(1, static_cast<int>(std::ceil(pillH + kRenderPadY * 2.0f)));
        float subX = 0.0f;
        s.origin = ComputeOverlayOrigin(s.height, pillW, &subX);
        s.width = std::max(1, static_cast<int>(std::ceil(pillW + subX + kRenderPadX * 2.0f)));
        s.pillLeft = kRenderPadX + subX;
        s.pillTop = flushTop ? 0.0f : kRenderPadY;
        return s;
    }

    const RECT work = GetAnchorWorkRect();
    const int workW = work.right - work.left;
    s.width = static_cast<int>(std::ceil(kStageContentWidth * settings.sizeScale + kRenderPadX * 2.0f));
    s.height = static_cast<int>(std::ceil(kStageContentHeight * settings.sizeScale + kRenderPadY * 2.0f));


    switch (settings.position) {
        case Position::TopLeft:
        case Position::BottomLeft:
            s.origin.x = work.left + 16 - static_cast<int>(kRenderPadX);
            s.pillLeft = kRenderPadX;
            break;
        case Position::TopRight:
        case Position::BottomRight:
            s.origin.x = work.right - 16 + static_cast<int>(kRenderPadX) - s.width;
            s.pillLeft = static_cast<float>(s.width) - kRenderPadX - pillW;
            break;
        default:
            s.origin.x = work.left + (workW - s.width) / 2;
            s.pillLeft = (static_cast<float>(s.width) - pillW) * 0.5f;
            break;
    }
    s.origin.x += settings.offsetX;


    const int offsetY = ResolveOffsetY(pillH + kRenderPadY * 2.0f);
    if (settings.position == Position::TaskbarDock) {
        RECT trayRect = {};
        int dockBottom = work.bottom - 6;
        if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr); tray && GetWindowRect(tray, &trayRect)) {
            HMONITOR mon = GetAnchorMonitorFor(settings.targetMonitor);
            MONITORINFO mi = {sizeof(mi)};
            if (GetMonitorInfoW(mon, &mi)) {
                if (trayRect.top >= mi.rcMonitor.top + (mi.rcMonitor.bottom - mi.rcMonitor.top) / 2) {
                    dockBottom = trayRect.top - 6;
                }
            }
        }
        s.origin.y = dockBottom - s.height + offsetY;
        s.pillTop = static_cast<float>(s.height) - kRenderPadY - pillH;
    } else if (IsBottomPosition(settings.position)) {
        s.origin.y = work.bottom - s.height - 40 + offsetY;
        s.pillTop = static_cast<float>(s.height) - kRenderPadY - pillH;
    } else {
        s.origin.y = (flushTop ? work.top : work.top + 8) + offsetY;
        s.pillTop = flushTop ? 0.0f : kRenderPadY;
    }
    return s;
}


void ApplyOverlayZOrder(HWND hwnd, int width, int height) {
    HWND zOrder = g_settings.alwaysOnTop ? HWND_TOPMOST : HWND_NOTOPMOST;


    const bool yieldToClipUi = Backdrop::ClipUiActiveCached();
    SetWindowPos(hwnd, yieldToClipUi ? nullptr : zOrder, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     (yieldToClipUi ? SWP_NOZORDER : SWP_SHOWWINDOW));
    if (!yieldToClipUi) {
        DwmBackdrop::EnsureBehind(hwnd);
    }
}


bool IsShellOwnedWindow(HWND hwnd) {
    wchar_t className[128] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) <= 0) {

        return true;
    }

    static const wchar_t* const kShellClasses[] = {
        L"Windows.UI.Core.CoreWindow",
        L"Xaml_WindowedPopupClass",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"TopLevelWindowForOverflowXamlIsland",
        L"MultitaskingViewFrame",
        L"ForegroundStaging",
        L"#32768",
        L"tooltips_class32",
        L"NarratorHelperWindow",
    };

    for (const wchar_t* candidate : kShellClasses) {
        if (_wcsicmp(className, candidate) == 0) {
            return true;
        }
    }
    return false;
}


void EnsureTopmost(HWND hwnd, const RECT* pillScreenRect = nullptr) {
    if (!g_settings.alwaysOnTop || !IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return;
    }
    if (Backdrop::ClipUiActiveCached()) {
        return;
    }


    if ((GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
        return;
    }

    RECT islandRect = {};
    if (pillScreenRect && !IsRectEmpty(pillScreenRect)) {
        islandRect = *pillScreenRect;
    } else if (!GetWindowRect(hwnd, &islandRect)) {
        return;
    }

    const long islandArea = std::max(1L, (islandRect.right - islandRect.left) *
                                             (islandRect.bottom - islandRect.top));

    const long minOverlapArea = std::max(256L, islandArea / 8);

    bool covered = false;
    for (HWND above = GetWindow(hwnd, GW_HWNDPREV); above != nullptr;
         above = GetWindow(above, GW_HWNDPREV)) {
        if (above == hwnd) {
            continue;
        }


        if ((GetWindowLongW(above, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
            break;
        }
        if (!IsWindowVisible(above) || IsIconic(above) || IsShellOwnedWindow(above)) {
            continue;
        }

        RECT otherRect = {};
        RECT intersection = {};
        if (GetWindowRect(above, &otherRect) &&
            IntersectRect(&intersection, &islandRect, &otherRect)) {
            const long overlap = (intersection.right - intersection.left) *
                                 (intersection.bottom - intersection.top);
            if (overlap >= minOverlapArea) {
                covered = true;
                break;
            }
        }
    }

    if (covered) {
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        DwmBackdrop::EnsureBehind(hwnd);
    }
}

RECT GetIslandDockRect() {
    RECT work = GetAnchorWorkRect();
    const float scale = g_settings.sizeScale;
    const int dockWidth = static_cast<int>(std::max(280.0f, 340.0f * scale));
    const int dockHeight = static_cast<int>(std::max(48.0f, 56.0f * scale));
    const bool flushTop = g_settings.notchStyle || g_settings.borderMergedMode;

    int x = work.left + (work.right - work.left - dockWidth) / 2;
    int y = flushTop ? work.top : (work.top + 8);

    switch (g_settings.position) {
        case Position::TopLeft:
            x = work.left + 16;
            y = flushTop ? work.top : (work.top + 8);
            break;
        case Position::TopRight:
            x = work.right - dockWidth - 16;
            y = flushTop ? work.top : (work.top + 8);
            break;
        case Position::BottomCenter:
            x = work.left + (work.right - work.left - dockWidth) / 2;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::BottomLeft:
            x = work.left + 16;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::BottomRight:
            x = work.right - dockWidth - 16;
            y = work.bottom - dockHeight - 40;
            break;
        case Position::TopCenter:
        default:
            break;
    }

    x += g_settings.offsetX;


    y += g_settings.offsetY;

    RECT r;
    r.left = x;
    r.right = x + dockWidth;
    if (IsBottomPosition(g_settings.position)) {
        r.top = y;
        r.bottom = std::max(static_cast<int>(work.bottom), y + dockHeight + 20);
    } else {
        r.top = std::min(y, static_cast<int>(work.top));
        r.bottom = y + dockHeight;
    }
    return r;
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
        uint32_t satSum = 0;
    };

    std::array<Bucket, 16 * 16 * 16> buckets{};
    for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
        const uint8_t alpha = pixels.bgra[i + 3];
        const uint8_t blue  = pixels.bgra[i + 0];
        const uint8_t green = pixels.bgra[i + 1];
        const uint8_t red   = pixels.bgra[i + 2];
        if (alpha < 32) {
            continue;
        }

        const int maxc = std::max({red, green, blue});
        const int minc = std::min({red, green, blue});
        const int luminance = (54 * red + 183 * green + 19 * blue) / 256;
        const int saturation = maxc - minc;


        if (luminance < 36 || luminance > 220 || saturation < 28) {
            continue;
        }

        const size_t bucketIndex = ((red >> 4) << 8) | ((green >> 4) << 4) | (blue >> 4);
        Bucket& bucket = buckets[bucketIndex];
        const uint32_t weight = 1 + static_cast<uint32_t>(saturation / 32);
        bucket.count  += weight;
        bucket.r      += red   * weight;
        bucket.g      += green * weight;
        bucket.b      += blue  * weight;
        bucket.satSum += static_cast<uint32_t>(saturation) * weight;
    }


    struct Candidate { const Bucket* b = nullptr; size_t idx = 0; };
    Candidate top[3];
    for (size_t i = 0; i < buckets.size(); ++i) {
        const Bucket& bk = buckets[i];
        if (bk.count == 0) continue;
        for (int s = 0; s < 3; ++s) {
            if (!top[s].b || bk.count > top[s].b->count) {
                for (int t = 2; t > s; --t) top[t] = top[t - 1];
                top[s] = {&bk, i};
                break;
            }
        }
    }


    const Bucket* best = nullptr;
    size_t bestIdx = 0;
    float bestVibrancy = -1.0f;
    for (int s = 0; s < 3; ++s) {
        if (!top[s].b) break;
        const float vibrancy = static_cast<float>(top[s].b->satSum) /
                               static_cast<float>(top[s].b->count);
        if (vibrancy > bestVibrancy) {
            bestVibrancy = vibrancy;
            best = top[s].b;
            bestIdx = top[s].idx;
        }
    }

    if (best && best->count > 0) {


        uint64_t poolCount = 0;
        double poolR = 0, poolG = 0, poolB = 0;

        const int bi = static_cast<int>((bestIdx >> 8) & 0xF);
        const int gi = static_cast<int>((bestIdx >> 4) & 0xF);
        const int bli = static_cast<int>( bestIdx       & 0xF);

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dg = -1; dg <= 1; ++dg) {
                for (int db = -1; db <= 1; ++db) {
                    const int ni = bi + dr, nj = gi + dg, nk = bli + db;
                    if (ni < 0 || ni > 15 || nj < 0 || nj > 15 || nk < 0 || nk > 15) continue;
                    const size_t nIdx = (static_cast<size_t>(ni) << 8) |
                                        (static_cast<size_t>(nj) << 4) |
                                         static_cast<size_t>(nk);
                    const Bucket& nb = buckets[nIdx];
                    if (nb.count == 0) continue;
                    poolCount += nb.count;
                    poolR += nb.r;
                    poolG += nb.g;
                    poolB += nb.b;
                }
            }
        }

        if (poolCount > 0) {
            const float invC = 1.0f / static_cast<float>(poolCount);
            const float rawR = static_cast<float>(poolR * invC) / 255.0f;
            const float rawG = static_cast<float>(poolG * invC) / 255.0f;
            const float rawB = static_cast<float>(poolB * invC) / 255.0f;

            D2D1_COLOR_F bgColor = g_settings.pillBgColor;
            if (bgColor.a <= 0.0f) {
                bgColor = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f);
            }

            pixels.sampledAccent = EnsureContrastAgainstBackground(
                D2D1::ColorF(rawR, rawG, rawB, 1.0f),
                bgColor);
        }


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


    HGDIOBJ old = SelectObject(dc, bitmap);
    RECT fill = {0, 0, static_cast<LONG>(size), static_cast<LONG>(size)};

    FillRect(dc, &fill, reinterpret_cast<HBRUSH>(GetStockObject(NULL_BRUSH)));

    ZeroMemory(bits, static_cast<size_t>(size) * size * 4);
    DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);

    BitmapPixels pixels;
    pixels.width = size;
    pixels.height = size;
    pixels.bgra.resize(static_cast<size_t>(size) * size * 4);
    memcpy(pixels.bgra.data(), bits, pixels.bgra.size());


    bool hasAlpha = false;
    for (size_t i = 3; i < pixels.bgra.size(); i += 4) {
        if (pixels.bgra[i] != 0) {
            hasAlpha = true;
            break;
        }
    }
    if (!hasAlpha) {

        for (size_t i = 0; i + 3 < pixels.bgra.size(); i += 4) {
            const bool black = pixels.bgra[i] < 4 && pixels.bgra[i + 1] < 4 && pixels.bgra[i + 2] < 4;
            pixels.bgra[i + 3] = black ? 0 : 255;
        }
    } else {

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

PixelsRef IconToPixelsRef(HICON icon, UINT size) {
    BitmapPixels px;
    return IconToPixels(icon, size, &px) ? PixelsRef(std::move(px)) : PixelsRef();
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

    const std::wstring stem = StripExtension(base);
    return sourceLower.find(base) != std::wstring::npos ||
           (stem.size() >= 4 && sourceLower.find(stem) != std::wstring::npos) ||
           (base.find(L"chrome") != std::wstring::npos && sourceLower.find(L"chrome") != std::wstring::npos) ||
           (base.find(L"msedge") != std::wstring::npos && sourceLower.find(L"edge") != std::wstring::npos) ||
           (base.find(L"vlc") != std::wstring::npos && sourceLower.find(L"vlc") != std::wstring::npos);
}


bool MediaExpandBlocked(const MediaSnapshot& media) {
    {


        std::lock_guard lock(g_settingsMutex);
        if (g_settings.mediaExpandBlocklist.empty()) {
            return false;
        }
    }

    const std::wstring haystack = ToLowerCopy(
        media.sourceName + L"\n" + media.sourceAppUserModelId + L"\n" + media.title);

    std::lock_guard lock(g_settingsMutex);
    for (const std::wstring& needle : g_settings.mediaExpandBlocklist) {
        if (!needle.empty() && haystack.find(needle) != std::wstring::npos) {
            return true;
        }
    }
    return false;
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
    PixelsRef pixels;
    uint64_t lastUsed = 0;
};

std::mutex g_iconCacheMutex;
std::unordered_map<DWORD, IconCacheEntry> g_iconCacheByPid;
uint64_t g_iconCacheClock = 0;

PixelsRef GetCachedProcessIconPixels(DWORD pid, UINT size) {
    std::wstring exePath;
    ProcessImageNameForPid(pid, &exePath);

    {
        std::lock_guard lock(g_iconCacheMutex);
        auto it = g_iconCacheByPid.find(pid);
        if (it != g_iconCacheByPid.end() && it->second.exePath == exePath &&
            it->second.pixels->width == size) {
            it->second.lastUsed = ++g_iconCacheClock;
            return it->second.pixels;
        }
    }

    PixelsRef pixels;
    HICON icon = getProcessIcon(pid);
    if (icon) {
        pixels = IconToPixelsRef(icon, size);
        DestroyIcon(icon);
    }

    if (pixels) {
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

PixelsRef GetWindowIconPixels(HWND hwnd, UINT size) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    PixelsRef pixels = GetCachedProcessIconPixels(pid, size);
    if (pixels) {
        return pixels;
    }

    HICON icon = getWindowIcon(hwnd);
    if (icon) {
        pixels = IconToPixelsRef(icon, size);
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

PixelsRef FindMediaSourceIcon(const std::wstring& sourceAppUserModelId) {
    PixelsRef pixels;
    if (IsBrowserMediaSource(sourceAppUserModelId)) {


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


    wchar_t title[128] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    std::wstring titleLower = ToLowerCopy(title);
    if (!titleLower.empty() && titleLower.find(*d->targetName) != std::wstring::npos) {
        d->bestHwnd = hwnd;
        return FALSE;
    }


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
            return FALSE;
        }
    }

    return TRUE;
}

PixelsRef FindAppIconByName(const std::wstring& appName, UINT size) {
    PixelsRef pixels;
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


    const bool wasParked = g_autoHiddenParked.exchange(false, std::memory_order_relaxed);
    const double now = NowSeconds();
    const double previous = g_lastNudgeTime.load();
    if (!wasParked && now - previous < 0.45) {
        return;
    }
    g_lastNudgeTime = now;
    HWND hwnd = g_hwnd;
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
    }
}


winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession SelectActiveMediaSession(
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager const& manager,
    const std::wstring& preferredAumid) {
    using PlaybackStatus =
        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    auto sessionIsPlaying = [](auto const& candidate) -> bool {
        if (!candidate) {
            return false;
        }
        try {
            return candidate.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing;
        } catch (...) {
            return false;
        }
    };

    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession current = nullptr;
    try {
        current = manager.GetCurrentSession();
    } catch (...) {
    }


    if (!preferredAumid.empty()) {
        try {
            for (auto const& candidate : manager.GetSessions()) {
                if (preferredAumid == candidate.SourceAppUserModelId().c_str()) {
                    return candidate;
                }
            }
        } catch (...) {
        }
    }

    if (sessionIsPlaying(current)) {
        return current;
    }

    try {
        for (auto const& candidate : manager.GetSessions()) {
            if (sessionIsPlaying(candidate)) {
                return candidate;
            }
        }
    } catch (...) {
    }

    return current;
}


std::wstring MediaSourceDisplayName(const std::wstring& aumid) {
    std::wstring name = FriendlyMediaSourceName(aumid);
    if (name.find(L'\\') != std::wstring::npos || name.find(L'/') != std::wstring::npos ||
        name.find(L':') != std::wstring::npos) {
        name = StripExtension(BaseNameFromPath(aumid));
        if (!name.empty()) {
            name[0] = static_cast<wchar_t>(towupper(name[0]));
        }
    }
    return name.empty() ? std::wstring(L"Media") : name;
}

static PixelsRef GenerateLowDetailAlbumWash(const BitmapPixels& src);

struct MediaSourceTracker {

    std::unordered_map<std::wstring, bool> wasPlaying;
    std::unordered_map<std::wstring, uint64_t> startedSeq;
    uint64_t seqCounter = 0;
    std::wstring dockOverride;
    uint64_t dockOverrideBaseSeq = 0;
    unsigned dockOverrideRevSeen = 0;
    std::vector<std::wstring> order;
    std::unordered_map<std::wstring, PixelsRef> icons;
    std::unordered_map<std::wstring, int> iconRetry;
};

bool CollectMediaSources(
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager const& manager,
    MediaSourceTracker& tracker, std::vector<MediaSourceInfo>* out) {
    using PlaybackStatus =
        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    std::vector<std::pair<std::wstring, bool>> live;
    try {
        for (auto const& session : manager.GetSessions()) {
            std::wstring aumid = session.SourceAppUserModelId().c_str();
            if (aumid.empty()) continue;
            bool playing = false;
            try {
                playing = session.GetPlaybackInfo().PlaybackStatus() == PlaybackStatus::Playing;
            } catch (...) {
            }
            auto it = std::find_if(live.begin(), live.end(),
                                   [&](const auto& e) { return e.first == aumid; });
            if (it != live.end()) {
                it->second = it->second || playing;
            } else {
                live.emplace_back(std::move(aumid), playing);
            }
        }
    } catch (...) {
        return false;
    }


    {
        std::wstring currentAumid;
        try {
            auto current = manager.GetCurrentSession();
            if (current) {
                currentAumid = current.SourceAppUserModelId().c_str();
            }
        } catch (...) {
        }


        for (auto it = tracker.wasPlaying.begin(); it != tracker.wasPlaying.end();) {
            const std::wstring& id = it->first;
            const bool stillLive = std::any_of(live.begin(), live.end(),
                                               [&](const auto& e) { return e.first == id; });
            if (stillLive) {
                ++it;
            } else {
                tracker.startedSeq.erase(id);
                it = tracker.wasPlaying.erase(it);
            }
        }

        std::vector<std::wstring> started;
        for (const auto& e : live) {
            bool& was = tracker.wasPlaying[e.first];
            if (e.second && !was) {
                started.push_back(e.first);
            }
            was = e.second;
        }

        std::stable_sort(started.begin(), started.end(),
                         [&](const std::wstring& a, const std::wstring& b) {
                             return a != currentAumid && b == currentAumid;
                         });
        for (const std::wstring& id : started) {
            tracker.startedSeq[id] = ++tracker.seqCounter;
        }
    }


    tracker.order.erase(
        std::remove_if(tracker.order.begin(), tracker.order.end(),
                       [&](const std::wstring& id) {
                           return std::none_of(live.begin(), live.end(),
                                               [&](const auto& e) { return e.first == id; });
                       }),
        tracker.order.end());
    for (const auto& e : live) {
        if (std::find(tracker.order.begin(), tracker.order.end(), e.first) == tracker.order.end()) {
            tracker.order.push_back(e.first);
        }
    }
    for (auto it = tracker.icons.begin(); it != tracker.icons.end();) {
        if (std::find(tracker.order.begin(), tracker.order.end(), it->first) == tracker.order.end()) {
            tracker.iconRetry.erase(it->first);
            it = tracker.icons.erase(it);
        } else {
            ++it;
        }
    }

    out->clear();
    for (const std::wstring& id : tracker.order) {
        MediaSourceInfo info;
        info.aumid = id;
        info.name = MediaSourceDisplayName(id);
        info.badge = MediaSourceBadge(info.name);
        for (const auto& e : live) {
            if (e.first == id) info.playing = e.second;
        }

        PixelsRef& icon = tracker.icons[id];
        if (!icon) {
            int& wait = tracker.iconRetry[id];
            if (wait <= 0) {
                icon = FindMediaSourceIcon(id);
                wait = 8;
            } else {
                --wait;
            }
        }
        info.icon = icon;
        out->push_back(std::move(info));
    }
    return true;
}


std::wstring ChooseMediaSourceAumid(MediaSourceTracker& tracker, const std::wstring& lockedAumid) {
    auto exists = [&](const std::wstring& id) {
        return std::find(tracker.order.begin(), tracker.order.end(), id) != tracker.order.end();
    };
    auto seqOf = [&](const std::wstring& id) -> uint64_t {
        auto it = tracker.startedSeq.find(id);
        return it == tracker.startedSeq.end() ? 0 : it->second;
    };


    const unsigned rev = g_dockOverrideRev.load();
    if (rev != tracker.dockOverrideRevSeen) {
        tracker.dockOverrideRevSeen = rev;
        {
            std::lock_guard lock(g_mediaSourceMutex);
            tracker.dockOverride = g_dockOverrideAumid;
        }
        tracker.dockOverrideBaseSeq = tracker.seqCounter;
    }

    if (!tracker.dockOverride.empty()) {
        bool somethingNewStarted = false;
        for (const std::wstring& id : tracker.order) {
            if (seqOf(id) > tracker.dockOverrideBaseSeq) {
                somethingNewStarted = true;
                break;
            }
        }
        if (!exists(tracker.dockOverride) || somethingNewStarted) {
            tracker.dockOverride.clear();
        } else {
            return tracker.dockOverride;
        }
    }

    if (!lockedAumid.empty() && exists(lockedAumid)) {
        return lockedAumid;
    }


    std::wstring best;
    bool bestPlaying = false;
    uint64_t bestSeq = 0;
    for (const std::wstring& id : tracker.order) {
        const auto pit = tracker.wasPlaying.find(id);
        const bool playing = pit != tracker.wasPlaying.end() && pit->second;
        const uint64_t seq = seqOf(id);
        if (best.empty() || (playing && !bestPlaying) || (playing == bestPlaying && seq > bestSeq)) {
            best = id;
            bestPlaying = playing;
            bestSeq = seq;
        }
    }
    if (!bestPlaying && bestSeq == 0) {
        return std::wstring();
    }
    return best;
}

namespace HaloVelunaBridge {
bool IsActiveLocked(const SharedState& state);
bool IsActiveForControls();
bool SendCommand(const std::string& jsonLine);
bool SendSeekMs(int64_t posMs);
bool SendPlayQueueItem(int index);
void SignalShutdown();
DWORD WINAPI ThreadProc(void*);
}

DWORD WINAPI MediaThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    using PlaybackStatus = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    Manager manager{nullptr};
    bool loggedUnavailable = false;
    int64_t pendingSeekBaseline = -1;
    MediaSourceTracker sourceTracker;
    ULONGLONG pendingSeekBaselineTickCount = 0;

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MediaSnapshot next;
        std::vector<MediaSourceInfo> newSources;
        bool gotSources = false;

        try {
            if (!manager) {
                manager = Manager::RequestAsync().get();
            }

            if (manager) {
                gotSources = CollectMediaSources(manager, sourceTracker, &newSources);
                const std::wstring chosenAumid = gotSources
                    ? ChooseMediaSourceAumid(sourceTracker, GetPreferredMediaSource())
                    : GetPreferredMediaSource();
                auto session = SelectActiveMediaSession(manager, chosenAumid);
                if (session) {
                    auto properties = session.TryGetMediaPropertiesAsync().get();
                    auto playback = session.GetPlaybackInfo();
                    auto timeline = session.GetTimelineProperties();

                    next.available = true;
                    next.playing = playback.PlaybackStatus() == PlaybackStatus::Playing;
                    next.title = properties.Title().c_str();
                    next.artist = properties.Artist().c_str();
                    next.albumTitle = properties.AlbumTitle().c_str();

                    if (timeline) {
                        const int64_t rawPos = timeline.Position().count();
                        int64_t np = rawPos;
                        int64_t ne = timeline.EndTime().count();
                        bool npP = (playback.PlaybackStatus() == PlaybackStatus::Playing);
                        if (npP) {

                            try {
                                const auto lastUpdated = timeline.LastUpdatedTime();
                                const int64_t ageTicks = (winrt::clock::now() - lastUpdated).count();
                                if (ageTicks > 0 && ageTicks < 10 * 10000000LL) {
                                    np = rawPos + ageTicks;
                                }
                            } catch (...) {
                            }
                        }

                        std::lock_guard lock(g_stateMutex);


                        constexpr int64_t kJitterToleranceTicks = 15000000LL;
                        constexpr int64_t kConfirmToleranceTicks = 5000000LL;
                        const bool sameTrackPlaying =
                            npP && g_state.media.playing && ne == g_state.media.endTicks;

                        if (sameTrackPlaying) {
                            const int64_t predictedNow = g_state.media.positionTicks +
                                (static_cast<int64_t>(GetTickCount64()) - g_state.media.lastUpdatedTicks) * 10000;

                            if (np < predictedNow - kJitterToleranceTicks) {
                                const ULONGLONG nowTicks64 = GetTickCount64();
                                bool confirmed = false;
                                if (pendingSeekBaseline >= 0) {
                                    const int64_t expectedIfRealSeek = pendingSeekBaseline +
                                        (static_cast<int64_t>(nowTicks64) -
                                         static_cast<int64_t>(pendingSeekBaselineTickCount)) * 10000;
                                    const int64_t diff = np - expectedIfRealSeek;
                                    if ((diff < 0 ? -diff : diff) < kConfirmToleranceTicks) {
                                        confirmed = true;
                                    }
                                }

                                if (confirmed) {
                                    pendingSeekBaseline = -1;
                                } else {
                                    pendingSeekBaseline = np;
                                    pendingSeekBaselineTickCount = nowTicks64;
                                    np = predictedNow;
                                }
                            } else {
                                pendingSeekBaseline = -1;
                            }
                        } else {
                            pendingSeekBaseline = -1;
                        }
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
                    }

                    next.sourceAppUserModelId = session.SourceAppUserModelId().c_str();
                    next.sourceName = MediaSourceDisplayName(next.sourceAppUserModelId);


                    if (next.title.empty() && next.sourceName == L"VLC") {
                        const std::wstring marker = L"VLC media player";
                        HWND hwnd = nullptr;
                        while ((hwnd = FindWindowExW(nullptr, hwnd, nullptr, nullptr)) != nullptr) {
                            if (!IsWindowVisible(hwnd)) {
                                continue;
                            }

                            wchar_t windowTitle[512];
                            if (GetWindowTextW(hwnd, windowTitle, ARRAYSIZE(windowTitle)) <= 0) {
                                continue;
                            }

                            std::wstring caption(windowTitle);
                            while (!caption.empty() && caption.back() == L' ') {
                                caption.pop_back();
                            }
                            if (caption.size() <= marker.size() ||
                                caption.compare(caption.size() - marker.size(),
                                                marker.size(), marker) != 0) {
                                continue;
                            }

                            std::wstring image;
                            if (!ProcessImageNameForWindow(hwnd, &image) ||
                                ToLowerCopy(BaseNameFromPath(image)).find(L"vlc") == std::wstring::npos) {
                                continue;
                            }


                            std::wstring candidate = caption.substr(0, caption.size() - marker.size());
                            while (!candidate.empty() &&
                                   (candidate.back() == L' ' || candidate.back() == L'-')) {
                                candidate.pop_back();
                            }
                            if (!candidate.empty()) {
                                next.title = candidate;
                                break;
                            }
                        }
                    }

                    std::wstring prevSourceAppUserModelId;
                    bool hasPrevIcon = false;
                    PixelsRef prevIcon;
                    uint64_t prevIconGeneration = 0;
                    std::wstring prevBadge;

                    std::wstring prevTitle;
                    std::wstring prevArtist;
                    PixelsRef prevArt;
                    uint64_t prevArtGeneration = 0;
                    double prevArtChangedAt = 0.0;
                    double prevTitleChangedAt = 0.0;

                    bool prevPlaying = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        prevSourceAppUserModelId = g_state.media.sourceAppUserModelId;
                        hasPrevIcon = static_cast<bool>(g_state.media.sourceIcon);
                        prevIcon = g_state.media.sourceIcon;
                        prevIconGeneration = g_state.media.sourceIconGeneration;
                        prevBadge = g_state.media.sourceBadge;

                        prevTitle = g_state.media.title;
                        prevArtist = g_state.media.artist;
                        prevArt = g_state.media.art;
                        prevArtGeneration = g_state.media.artGeneration;
                        prevArtChangedAt = g_state.media.artChangedAt;
                        prevTitleChangedAt = g_state.media.titleChangedAt;
                        prevPlaying = g_state.media.playing;
                    }

                    if (next.sourceAppUserModelId == prevSourceAppUserModelId) {
                        next.sourceBadge = prevBadge;
                        next.sourceIcon = prevIcon;
                        next.sourceIconGeneration = prevIconGeneration;

                        if (!hasPrevIcon) {
                            next.sourceIcon = FindMediaSourceIcon(next.sourceAppUserModelId);
                            next.sourceIconGeneration = next.sourceIcon->generation;
                        }
                    } else {
                        next.sourceBadge = MediaSourceBadge(next.sourceName);
                        if (IsBrowserMediaSource(next.sourceAppUserModelId)) {
                            next.sourceBadge = FindBrowserMediaSiteBadge(next.sourceAppUserModelId);
                        }
                        next.sourceIcon = FindMediaSourceIcon(next.sourceAppUserModelId);
                        next.sourceIconGeneration = next.sourceIcon->generation;
                    }


                    const bool sourceChanged = (next.sourceAppUserModelId != prevSourceAppUserModelId);
                    const bool metadataChanged = (sourceChanged || next.title != prevTitle || next.artist != prevArtist || (!prevPlaying && next.playing));
                    next.titleChangedAt = (metadataChanged && !next.title.empty() && next.playing) ? NowSeconds() : prevTitleChangedAt;
                    constexpr double kArtSettleSeconds = 3.0;
                    const bool artSettled = !metadataChanged &&
                        (NowSeconds() - prevTitleChangedAt) > kArtSettleSeconds;

                    if (artSettled && prevArt) {
                        next.art = prevArt;
                        next.artGeneration = prevArtGeneration;
                        next.artChangedAt = prevArtChangedAt;
                    } else if (auto thumbnail = properties.Thumbnail()) {
                        std::vector<uint8_t> bytes = ReadWinRtStreamBytes(thumbnail);
                        if (!bytes.empty()) {
                            BitmapPixels decoded;
                            if (DecodeImageBytesToPixels(bytes, &decoded)) {
                                next.lowDetailWash = GenerateLowDetailAlbumWash(decoded);
                                next.art = PixelsRef(std::move(decoded));
                                next.artGeneration = next.art->generation;
                                next.artChangedAt = NowSeconds();
                            }
                        }
                    }


                    if (!next.art && prevArt && !metadataChanged) {
                        next.art = prevArt;
                        next.artGeneration = prevArtGeneration;
                        next.artChangedAt = prevArtChangedAt;
                    }
                }
            }
        } catch (...) {
            if (!loggedUnavailable) {
                Wh_Log(L"WinRT media session unavailable; media module will fall back to idle.");
                loggedUnavailable = true;
            }
        }

        bool trackJustChanged = false;
        {
            std::lock_guard lock(g_stateMutex);


            const bool userSourceSwitch =
                !g_state.media.sourceAppUserModelId.empty() &&
                next.sourceAppUserModelId != g_state.media.sourceAppUserModelId &&
                NowSeconds() - g_userSourceSwitchAt.load() < 4.0;
            if (userSourceSwitch) {
                next.titleChangedAt = g_state.media.titleChangedAt;
            }

            const bool isDifferentTrack = !userSourceSwitch && (!next.title.empty() && next.playing) &&
                (next.title != g_state.media.title || next.artist != g_state.media.artist || (!g_state.media.playing && next.playing));

            if (isDifferentTrack) {
                next.titleChangedAt = NowSeconds();
                trackJustChanged = true;
                g_idleTab = 0;
            }

            if (g_state.media.art &&
                next.title == g_state.media.title && next.artist == g_state.media.artist &&
                next.positionTicks >= g_state.media.positionTicks) {
                next.art = g_state.media.art;
                next.artGeneration = g_state.media.artGeneration;
                next.artChangedAt = g_state.media.artChangedAt;
            }
            if (!next.sourceIcon &&
                next.sourceAppUserModelId == g_state.media.sourceAppUserModelId) {
                next.sourceIcon = g_state.media.sourceIcon;
                next.sourceIconGeneration = g_state.media.sourceIconGeneration;
            }

            const bool velunaOwns = HaloVelunaBridge::IsActiveLocked(g_state);
            if (!velunaOwns) {
                g_state.media = std::move(next);
            } else {
                if (g_state.veluna.avatarIcon) {
                    for (auto& src : newSources) {
                        if (ToLowerCopy(src.aumid).find(L"veluna") != std::wstring::npos ||
                            ToLowerCopy(src.name).find(L"veluna") != std::wstring::npos) {
                            src.icon = g_state.veluna.avatarIcon;
                        }
                    }
                }
            }
            if (gotSources) {
                g_state.mediaSources = std::move(newSources);
            }
        }

        if (trackJustChanged) {
            g_layoutDirty = true;
            if (g_settings.mediaAutoExpand) {
                TriggerNudge();
            }
        }

        HANDLE mediaWaits[2] = {g_stopEvent, g_mediaRefreshEvent};
        WaitForMultipleObjects(g_mediaRefreshEvent ? 2 : 1, mediaWaits, FALSE, 1500);
    }

    winrt::uninit_apartment();
    return 0;
}

typedef LONG NTSTATUS;
typedef NTSTATUS (NTAPI *PWNF_USER_CALLBACK)(
    ULONG64 StateName,
    ULONG ChangeStamp,
    void* TypeId,
    void* CallbackContext,
    const void* Buffer,
    ULONG BufferSize
);

typedef NTSTATUS(NTAPI* PFN_RtlSubscribeWnfStateChangeNotification)(
    void** Subscription,
    ULONG64 StateName,
    ULONG ChangeStamp,
    PWNF_USER_CALLBACK Callback,
    void* CallbackContext,
    const void* TypeId,
    ULONG SerializationGroup,
    ULONG Unknown
);

typedef NTSTATUS(NTAPI* PFN_RtlUnsubscribeWnfStateChangeNotification)(
    void* Subscription
);

typedef NTSTATUS(NTAPI* PFN_NtQueryWnfStateData)(
    const ULONG64* StateName,
    const void* TypeId,
    const void* ExplicitScope,
    ULONG* ChangeStamp,
    void* Buffer,
    ULONG* BufferSize
);

constexpr ULONG64 kWnfQuietHoursActiveProfileChanged = 0xD83063EA3BF1C75ULL;

NTSTATUS NTAPI WnfDndCallback(
    ULONG64 stateName,
    ULONG changeStamp,
    void* typeId,
    void* callbackContext,
    const void* buffer,
    ULONG bufferSize
) {
    if (stateName != kWnfQuietHoursActiveProfileChanged) return 0;
    int val = 0;
    if (buffer && bufferSize >= sizeof(int)) {
        val = *reinterpret_cast<const int*>(buffer);
    }
    const bool active = (val != 0);
    static std::atomic<bool> s_firstWnf = true;
    if (s_firstWnf.exchange(false)) {
        g_isDnDActive.store(active);
        return 0;
    }

    const bool prev = g_isDnDActive.exchange(active);
    if (prev != active && g_settings.doNotDisturbIndicator) {
        {
            std::lock_guard lock(g_stateMutex);
            g_state.doNotDisturb.active = true;
            g_state.doNotDisturb.enabled = active;
            g_state.doNotDisturb.expiresAt = NowSeconds() + 3.0;
        }
        TriggerNudge();
    }
    return 0;
}

void SubscribeDndNotification() {
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (!hNtdll) return;

    auto pfnQuery = reinterpret_cast<PFN_NtQueryWnfStateData>(
        GetProcAddress(hNtdll, "NtQueryWnfStateData"));
    if (pfnQuery) {
        ULONG stamp = 0;
        ULONG size = sizeof(int);
        int val = 0;
        ULONG64 stateName = kWnfQuietHoursActiveProfileChanged;
        if (pfnQuery(&stateName, nullptr, nullptr, &stamp, &val, &size) == 0 && size >= sizeof(int)) {
            g_isDnDActive.store(val != 0);
        }
    }

    auto pfnSubscribe = reinterpret_cast<PFN_RtlSubscribeWnfStateChangeNotification>(
        GetProcAddress(hNtdll, "RtlSubscribeWnfStateChangeNotification"));
    if (!pfnSubscribe) return;

    pfnSubscribe(&g_wnfDndSubscription, kWnfQuietHoursActiveProfileChanged, 0,
                 WnfDndCallback, nullptr, nullptr, 0, 0);
}

void UnsubscribeDndNotification() {
    if (!g_wnfDndSubscription) return;
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");
    if (hNtdll) {
        auto pfnUnsubscribe = reinterpret_cast<PFN_RtlUnsubscribeWnfStateChangeNotification>(
            GetProcAddress(hNtdll, "RtlUnsubscribeWnfStateChangeNotification"));
        if (pfnUnsubscribe) {
            pfnUnsubscribe(g_wnfDndSubscription);
        }
    }
    g_wnfDndSubscription = nullptr;
}

#if DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER
DWORD WINAPI NotificationThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using winrt::Windows::UI::Notifications::KnownNotificationBindings;
    using winrt::Windows::UI::Notifications::NotificationKinds;
    using winrt::Windows::UI::Notifications::Management::UserNotificationListener;
    using winrt::Windows::UI::Notifications::Management::UserNotificationListenerAccessStatus;

    std::set<uint32_t> seenIds;
    bool firstPoll = true;
    bool accessLogged = false;


    FILETIME creationTime, exitTime, kernelTime, userTime;
    if (GetProcessTimes(GetCurrentProcess(), &creationTime, &exitTime, &kernelTime, &userTime)) {
        ULARGE_INTEGER ct;
        ct.LowPart = creationTime.dwLowDateTime;
        ct.HighPart = creationTime.dwHighDateTime;

        FILETIME systemTime;
        GetSystemTimeAsFileTime(&systemTime);
        ULARGE_INTEGER st;
        st.LowPart = systemTime.dwLowDateTime;
        st.HighPart = systemTime.dwHighDateTime;

        uint64_t msSinceProcessStart = (st.QuadPart - ct.QuadPart) / 10000;
        if (msSinceProcessStart < 30000) {
            DWORD waitTime = 30000 - (DWORD)msSinceProcessStart;
            Wh_Log(L"Process started recently. Delaying UserNotificationListener init by %d ms to let UWP subsystem load...", waitTime);
            WaitForSingleObject(g_stopEvent, waitTime);
        }
    }

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        try {
            auto listener = UserNotificationListener::Current();
            auto access = listener.RequestAccessAsync().get();
            if (access != UserNotificationListenerAccessStatus::Allowed) {
                if (!accessLogged) {
                    if (access == UserNotificationListenerAccessStatus::Denied) {


                        Wh_Log(L"Notification listener permission DENIED by Windows. "
                               L"Enable Settings > Privacy & security > Notifications > "
                               L"\"Let apps access your notifications\", then restart the mod. "
                               L"Retrying meanwhile...");
                    } else {
                        Wh_Log(L"Notification listener permission not granted or UWP subsystem not ready on boot (status: %d); retrying connection loop...", (int)access);
                    }
                    accessLogged = true;
                }
                WaitForSingleObject(g_stopEvent, 3000);
                continue;
            }

            if (accessLogged) {
                Wh_Log(L"WinRT UserNotificationListener successfully connected.");
                accessLogged = false;
            }

            while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
                try {
                    auto notifications = listener.GetNotificationsAsync(NotificationKinds::Toast).get();
                    std::set<uint32_t> currentIds;

                    for (uint32_t i = 0; i < notifications.Size(); ++i) {
                        currentIds.insert(notifications.GetAt(i).Id());
                    }

                    if (firstPoll) {
                        seenIds = std::move(currentIds);
                        firstPoll = false;
                        WaitForSingleObject(g_stopEvent, 1000);
                        continue;
                    }

                    for (uint32_t i = 0; i < notifications.Size(); ++i) {
                        try {
                            auto userNotification = notifications.GetAt(i);
                            const uint32_t id = userNotification.Id();

                            if (seenIds.count(id)) {
                                continue;
                            }


                            seenIds.insert(id);

                            if (g_settings.notificationRespectDnD && g_isDnDActive.load()) {
                                continue;
                            }

                            NotificationSnapshot snapshot;
                            snapshot.active = true;
                            snapshot.expiresAt = NowSeconds() + 4.0;
                            auto appInfo = userNotification.AppInfo();
                            auto displayInfo = appInfo.DisplayInfo();
                            snapshot.app = displayInfo.DisplayName().c_str();


                            const std::wstring lowerApp = ToLowerCopy(snapshot.app);
                            if (lowerApp.find(L"powershell") != std::wstring::npos ||
                                lowerApp.find(L"pwsh") != std::wstring::npos ||
                                lowerApp.find(L"cmd.exe") != std::wstring::npos) {
                                continue;
                            }
                            try {
                                auto logo = displayInfo.GetLogo({32.0f, 32.0f});
                                std::vector<uint8_t> logoBytes = ReadWinRtStreamBytes(logo);
                                if (!logoBytes.empty()) {
                                    BitmapPixels decoded;
                                    if (DecodeImageBytesToPixels(logoBytes, &decoded)) {
                                        snapshot.icon = PixelsRef(std::move(decoded));
                                    }
                                }
                            } catch (...) {
                            }

                            if (!snapshot.icon && !snapshot.app.empty()) {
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
                        } catch (const winrt::hresult_error& nex) {
                            if (nex.to_abi() == static_cast<int32_t>(0x80004001) || nex.to_abi() == static_cast<int32_t>(0x80040154)) {

                            } else {
                                Wh_Log(L"Failed to parse a notification (0x%08X); skipping.", nex.to_abi());
                            }
                        } catch (...) {
                            Wh_Log(L"Failed to parse a notification; skipping.");
                        }
                    }

                    seenIds = std::move(currentIds);
                } catch (const winrt::hresult_error& ex) {
                    const HRESULT hr = ex.to_abi();
                    if (hr == static_cast<HRESULT>(0x80004001) || hr == static_cast<HRESULT>(0x80040154)) {
                        if (!accessLogged) {
                            Wh_Log(L"Notification listener UWP subsystem not fully ready (0x%08X). Retrying in background...", hr);
                            accessLogged = true;
                        }
                    } else {
                        Wh_Log(L"NotificationThreadProc inner loop WinRT error: %s (0x%08X); reconnecting...", ex.message().c_str(), hr);
                    }
                    WaitForSingleObject(g_stopEvent, 3000);
                    break;
                } catch (...) {
                    Wh_Log(L"NotificationThreadProc inner loop unknown exception; reconnecting...");
                    WaitForSingleObject(g_stopEvent, 3000);
                    break;
                }

                WaitForSingleObject(g_stopEvent, 1000);
            }
        } catch (const winrt::hresult_error& ex) {
            if (!accessLogged) {
                Wh_Log(L"NotificationThreadProc connection error: %s (0x%08X). Retrying in 3s...", ex.message().c_str(), ex.to_abi());
                accessLogged = true;
            }
            WaitForSingleObject(g_stopEvent, 3000);
        } catch (...) {
            if (!accessLogged) {
                Wh_Log(L"NotificationThreadProc unknown connection exception. Retrying in 3s...");
                accessLogged = true;
            }
            WaitForSingleObject(g_stopEvent, 3000);
        }
    }

    winrt::uninit_apartment();
    return 0;
}
#endif

#if DYNAMIC_ISLAND_HAS_BLUETOOTH_WATCHER

BluetoothDeviceCategory ClassifyBluetoothDevice(
    const winrt::Windows::Devices::Enumeration::DeviceInformation& info) {


    std::wstring name = ToLowerCopy(std::wstring(info.Name().c_str()));

    if (name.find(L"headphone") != std::wstring::npos ||
        name.find(L"headset") != std::wstring::npos ||
        name.find(L"earbud") != std::wstring::npos ||
        name.find(L"buds") != std::wstring::npos ||
        name.find(L"airpods") != std::wstring::npos) {
        return BluetoothDeviceCategory::Headphones;
    }
    if (name.find(L"speaker") != std::wstring::npos ||
        name.find(L"soundbar") != std::wstring::npos ||
        name.find(L"boombox") != std::wstring::npos) {
        return BluetoothDeviceCategory::Speaker;
    }
    if (name.find(L"mouse") != std::wstring::npos) {
        return BluetoothDeviceCategory::Mouse;
    }
    if (name.find(L"keyboard") != std::wstring::npos) {
        return BluetoothDeviceCategory::Keyboard;
    }
    if (name.find(L"iphone") != std::wstring::npos ||
        name.find(L"phone") != std::wstring::npos ||
        name.find(L"galaxy") != std::wstring::npos ||
        name.find(L"pixel") != std::wstring::npos) {
        return BluetoothDeviceCategory::Phone;
    }


    try {
        using winrt::Windows::Devices::Bluetooth::BluetoothDevice;
        using winrt::Windows::Devices::Bluetooth::BluetoothMajorClass;
        auto device = BluetoothDevice::FromIdAsync(info.Id()).get();
        if (device) {
            switch (device.ClassOfDevice().MajorClass()) {
                case BluetoothMajorClass::Phone:
                    return BluetoothDeviceCategory::Phone;
                case BluetoothMajorClass::AudioVideo:
                    return BluetoothDeviceCategory::Headphones;
                case BluetoothMajorClass::Peripheral:
                    return BluetoothDeviceCategory::Mouse;
                default:
                    break;
            }
        }
    } catch (...) {


    }

    return BluetoothDeviceCategory::Generic;
}


int TryReadBluetoothBatteryPercentBLE(winrt::hstring const& deviceId) {
    using namespace winrt::Windows::Devices::Bluetooth;
    using namespace winrt::Windows::Devices::Bluetooth::GenericAttributeProfile;

    try {
        auto bleDevice = BluetoothLEDevice::FromIdAsync(deviceId).get();
        if (!bleDevice) {
            return -1;
        }

        auto servicesResult = bleDevice.GetGattServicesForUuidAsync(
            GattServiceUuids::Battery(), BluetoothCacheMode::Uncached).get();
        if (servicesResult.Status() != GattCommunicationStatus::Success ||
            servicesResult.Services().Size() == 0) {
            return -1;
        }

        auto service = servicesResult.Services().GetAt(0);
        auto charsResult = service.GetCharacteristicsForUuidAsync(
            GattCharacteristicUuids::BatteryLevel(), BluetoothCacheMode::Uncached).get();
        if (charsResult.Status() != GattCommunicationStatus::Success ||
            charsResult.Characteristics().Size() == 0) {
            return -1;
        }

        auto characteristic = charsResult.Characteristics().GetAt(0);
        auto readResult = characteristic.ReadValueAsync(BluetoothCacheMode::Uncached).get();
        if (readResult.Status() != GattCommunicationStatus::Success) {
            return -1;
        }

        auto buffer = readResult.Value();
        if (buffer.Length() < 1) {
            return -1;
        }

        auto reader = winrt::Windows::Storage::Streams::DataReader::FromBuffer(buffer);
        uint8_t raw = reader.ReadByte();
        return ClampInt(static_cast<int>(raw), 0, 100);
    } catch (...) {
        return -1;
    }
}


static const GUID kGuidDevClassBluetooth = {
    0xe0cbf06c, 0xcd8b, 0x4647, {0xbb, 0x8a, 0x26, 0x3b, 0x43, 0xf0, 0xf9, 0x74}};

static const DEVPROPKEY PKEY_Bluetooth_Battery = {
    {0x104ea319, 0x6ee2, 0x4701, {0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5}}, 2};

int TryReadClassicBluetoothBatteryPercent(uint64_t address) {
    if (!address) {
        Wh_Log(L"BT battery: no address to search for.");
        return -1;
    }

    wchar_t addrHex[16] = {};
    swprintf_s(addrHex, L"%012llX", static_cast<unsigned long long>(address));
    const std::wstring addrLower = ToLowerCopy(addrHex);
    Wh_Log(L"BT battery: searching devnodes for address %s", addrLower.c_str());


    HDEVINFO deviceInfoSet = SetupDiGetClassDevsExW(
        nullptr, L"BTHENUM", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT,
        nullptr, nullptr, nullptr);

    if (deviceInfoSet == INVALID_HANDLE_VALUE) {
        Wh_Log(L"BT battery: SetupDiGetClassDevsExW(BTHENUM) failed (0x%lx), falling back to class GUID.", GetLastError());
        deviceInfoSet = SetupDiGetClassDevsW(&kGuidDevClassBluetooth, nullptr, nullptr, DIGCF_PRESENT);
        if (deviceInfoSet == INVALID_HANDLE_VALUE) {
            Wh_Log(L"BT battery: fallback enumeration also failed.");
            return -1;
        }
    }

    int result = -1;
    int matchedCount = 0;
    SP_DEVINFO_DATA devInfoData = {};
    devInfoData.cbSize = sizeof(devInfoData);

    for (DWORD i = 0; SetupDiEnumDeviceInfo(deviceInfoSet, i, &devInfoData); ++i) {
        wchar_t instanceId[512] = {};
        if (!SetupDiGetDeviceInstanceIdW(deviceInfoSet, &devInfoData, instanceId,
                                         ARRAYSIZE(instanceId), nullptr)) {
            continue;
        }

        if (ToLowerCopy(instanceId).find(addrLower) == std::wstring::npos) {
            continue;
        }

        ++matchedCount;
        Wh_Log(L"BT battery: matched devnode %s", instanceId);

        DEVPROPTYPE propType = 0;
        BYTE battery = 0;
        DWORD required = 0;
        if (SetupDiGetDevicePropertyW(deviceInfoSet, &devInfoData, &PKEY_Bluetooth_Battery,
                                      &propType, &battery, sizeof(battery), &required, 0)) {
            Wh_Log(L"BT battery: property present on this devnode, type=%lu value=%u", propType, battery);
            if (propType == DEVPROP_TYPE_BYTE && battery != 0xFF) {
                result = ClampInt(static_cast<int>(battery), 0, 100);
                break;
            }
        } else {
            Wh_Log(L"BT battery: PKEY_Bluetooth_Battery not set on this devnode yet (error 0x%lx).", GetLastError());
        }
    }

    if (matchedCount == 0) {
        Wh_Log(L"BT battery: no devnode instance ID contained address %s.", addrLower.c_str());
    }

    SetupDiDestroyDeviceInfoList(deviceInfoSet);
    return result;
}

int TryReadBluetoothBatteryPercent(winrt::hstring const& deviceId) {
    int result = -1;


    try {
        using winrt::Windows::Devices::Bluetooth::BluetoothDevice;
        auto classicDevice = BluetoothDevice::FromIdAsync(deviceId).get();
        if (classicDevice) {
            result = TryReadClassicBluetoothBatteryPercent(classicDevice.BluetoothAddress());
        }
    } catch (...) {

    }

    if (result < 0) {

        result = TryReadBluetoothBatteryPercentBLE(deviceId);
    }

    if (result >= 0) {


        std::lock_guard lock(g_bluetoothBatteryCacheMutex);
        g_bluetoothBatteryCache[std::wstring(deviceId.c_str())] = result;
    }

    return result;
}


int GetLastKnownBluetoothBatteryPercent(const std::wstring& deviceId) {
    std::lock_guard lock(g_bluetoothBatteryCacheMutex);
    auto it = g_bluetoothBatteryCache.find(deviceId);
    return it != g_bluetoothBatteryCache.end() ? it->second : -1;
}


struct BluetoothTrackedDevice {
    std::wstring name;
    BluetoothDeviceCategory category;
};

void HandleBluetoothConnected(
    const winrt::Windows::Devices::Enumeration::DeviceInformation& info,
    std::unordered_map<std::wstring, BluetoothTrackedDevice>& cache,
    std::mutex& cacheMutex) {
    std::wstring name = info.Name().c_str();
    if (name.empty()) {
        return;
    }


    g_volumeEndpointStale = true;
    if (HWND recheckHwnd = g_hwnd) {
        PostMessageW(recheckHwnd, WM_NULL, 0, 0);
    }

    BluetoothDeviceCategory category = ClassifyBluetoothDevice(info);
    {
        std::lock_guard lock(cacheMutex);
        cache[std::wstring(info.Id().c_str())] = BluetoothTrackedDevice{name, category};
    }

    if (!g_settings.bluetoothIndicator) {
        return;
    }

    Wh_Log(L"Bluetooth: connected - %s", name.c_str());

    const uint64_t myGeneration = ++g_bluetoothConnectGeneration;
    const std::wstring deviceId = info.Id().c_str();

    BluetoothDeviceSnapshot snapshot;
    snapshot.active = true;
    snapshot.connected = true;
    snapshot.deviceName = name;
    snapshot.category = category;
    snapshot.expiresAt = NowSeconds() + 4.0;
    snapshot.batteryPercent = g_settings.bluetoothShowBattery
        ? TryReadBluetoothBatteryPercent(info.Id())
        : -1;

    {
        std::lock_guard lock(g_stateMutex);
        g_state.bluetoothDevice = std::move(snapshot);
    }
    TriggerNudge();


    if (g_settings.bluetoothShowBattery && snapshot.batteryPercent < 0) {
        std::thread([deviceId, myGeneration]() {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            for (int attempt = 0; attempt < 6; ++attempt) {
                Sleep(1500);
                if (g_bluetoothConnectGeneration.load() != myGeneration) {
                    break;
                }

                int battery = TryReadBluetoothBatteryPercent(winrt::hstring(deviceId));
                if (battery >= 0) {
                    std::lock_guard lock(g_stateMutex);
                    if (g_bluetoothConnectGeneration.load() == myGeneration &&
                        g_state.bluetoothDevice.connected) {
                        g_state.bluetoothDevice.batteryPercent = battery;
                        Wh_Log(L"Bluetooth: battery arrived late (%d%%) on retry %d.", battery, attempt + 1);
                    }
                    TriggerNudge();
                    break;
                }
            }
            winrt::uninit_apartment();
        }).detach();
    }
}

void HandleBluetoothDisconnected(
    winrt::hstring const& id,
    std::unordered_map<std::wstring, BluetoothTrackedDevice>& cache,
    std::mutex& cacheMutex) {
    ++g_bluetoothConnectGeneration;


    g_volumeEndpointStale = true;
    if (HWND recheckHwnd = g_hwnd) {
        PostMessageW(recheckHwnd, WM_NULL, 0, 0);
    }

    if (!g_settings.bluetoothIndicator) {
        return;
    }

    std::wstring name;
    BluetoothDeviceCategory category = BluetoothDeviceCategory::Generic;
    {
        std::lock_guard lock(cacheMutex);
        auto it = cache.find(std::wstring(id.c_str()));
        if (it != cache.end()) {
            name = it->second.name;
            category = it->second.category;
        }
    }
    if (name.empty()) {
        name = L"Bluetooth Device";
    }

    Wh_Log(L"Bluetooth: disconnected - %s", name.c_str());

    BluetoothDeviceSnapshot snapshot;
    snapshot.active = true;
    snapshot.connected = false;
    snapshot.deviceName = name;
    snapshot.category = category;
    snapshot.batteryPercent = GetLastKnownBluetoothBatteryPercent(std::wstring(id.c_str()));
    snapshot.expiresAt = NowSeconds() + 4.0;

    {
        std::lock_guard lock(g_stateMutex);
        g_state.bluetoothDevice = std::move(snapshot);
    }
    TriggerNudge();
}

DWORD WINAPI BluetoothThreadProc(void*) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using winrt::Windows::Devices::Enumeration::DeviceInformation;
    using winrt::Windows::Devices::Enumeration::DeviceInformationUpdate;
    using winrt::Windows::Devices::Enumeration::DeviceWatcher;
    using winrt::Windows::Devices::Bluetooth::BluetoothDevice;
    using winrt::Windows::Devices::Bluetooth::BluetoothLEDevice;
    using winrt::Windows::Devices::Bluetooth::BluetoothConnectionStatus;

    std::unordered_map<std::wstring, BluetoothTrackedDevice> deviceCache;
    std::mutex cacheMutex;
    std::vector<DeviceWatcher> watchers;


    auto startWatcher = [&](winrt::hstring const& selector, const wchar_t* label) {
        try {
            DeviceWatcher watcher = DeviceInformation::CreateWatcher(selector);
            auto enumDone = std::make_shared<std::atomic<bool>>(false);

            watcher.EnumerationCompleted(
                [enumDone](DeviceWatcher const&, winrt::Windows::Foundation::IInspectable const&) {
                    *enumDone = true;
                });

            watcher.Added([&deviceCache, &cacheMutex, enumDone](
                              DeviceWatcher const&, DeviceInformation const& info) {


                if (!*enumDone) {
                    std::wstring name = info.Name().c_str();
                    if (!name.empty()) {
                        std::lock_guard lock(cacheMutex);
                        deviceCache[std::wstring(info.Id().c_str())] =
                            BluetoothTrackedDevice{name, ClassifyBluetoothDevice(info)};
                    }
                    return;
                }
                HandleBluetoothConnected(info, deviceCache, cacheMutex);
            });

            watcher.Removed([&deviceCache, &cacheMutex](
                                DeviceWatcher const&, DeviceInformationUpdate const& update) {
                HandleBluetoothDisconnected(update.Id(), deviceCache, cacheMutex);
            });

            watcher.Start();
            watchers.push_back(watcher);
            Wh_Log(L"Bluetooth: %s watcher started.", label);
        } catch (...) {
            Wh_Log(L"Bluetooth: failed to start %s watcher.", label);
        }
    };

    startWatcher(
        BluetoothDevice::GetDeviceSelectorFromConnectionStatus(BluetoothConnectionStatus::Connected),
        L"classic");
    startWatcher(
        BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(BluetoothConnectionStatus::Connected),
        L"BLE");


    while (WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT) {
    }

    for (auto& watcher : watchers) {
        try {
            watcher.Stop();
        } catch (...) {
        }
    }

    winrt::uninit_apartment();
    return 0;
}

#else

DWORD WINAPI BluetoothThreadProc(void*) {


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
    }

    const double rms = samples ? std::sqrt(sum / samples) : 0.0;
    return Clamp(static_cast<float>(rms * 4.0), 0.0f, 1.0f);
}


struct SpectrumAnalyzer {
    static constexpr size_t kWindow = 1024;
    static constexpr size_t kHop = 512;

    static constexpr int kLog2Window = 10;

    float ring[kWindow]{};
    float window[kWindow]{};
    float twCos[kWindow / 2]{};
    float twSin[kWindow / 2]{};
    uint16_t bitRev[kWindow]{};
    int   binLo[kSpectrumBands]{};
    int   binHi[kSpectrumBands]{};
    float smooth[kSpectrumBands]{};
    float agc = 0.04f;
    float sampleRate = 0.0f;
    size_t write = 0;
    size_t sinceHop = 0;
    bool windowReady = false;

    void Configure(float rate) {
        if (rate < 8000.0f) rate = 48000.0f;
        if (!windowReady) {
            for (size_t i = 0; i < kWindow; ++i) {
                window[i] = 0.5f - 0.5f * std::cos(6.2831853f * i / (kWindow - 1));
            }
            for (size_t i = 0; i < kWindow / 2; ++i) {
                const float a = -6.2831853f * static_cast<float>(i) / static_cast<float>(kWindow);
                twCos[i] = std::cos(a);
                twSin[i] = std::sin(a);
            }
            for (size_t i = 0; i < kWindow; ++i) {
                size_t r = 0;
                for (int bit = 0; bit < kLog2Window; ++bit) {
                    if (i & (static_cast<size_t>(1) << bit)) {
                        r |= static_cast<size_t>(1) << (kLog2Window - 1 - bit);
                    }
                }
                bitRev[i] = static_cast<uint16_t>(r);
            }
            windowReady = true;
        }
        if (rate == sampleRate) return;
        sampleRate = rate;
        const float fMin = 50.0f;
        const float fMax = std::min(14000.0f, rate * 0.45f);
        const float ratio = std::pow(fMax / fMin, 1.0f / (kSpectrumBands - 1));
        const float halfStep = std::sqrt(ratio);
        const float binHz = rate / kWindow;
        const int nyquistBin = static_cast<int>(kWindow / 2) - 1;
        for (int b = 0; b < kSpectrumBands; ++b) {
            const float fc = fMin * std::pow(ratio, static_cast<float>(b));
            const float lo = fc / halfStep, hi = fc * halfStep;
            const int centre = static_cast<int>(std::lround(fc / binHz));
            int b0 = std::min(static_cast<int>(std::floor(lo / binHz)), centre);
            int b1 = std::max(static_cast<int>(std::ceil(hi / binHz)), centre + 1);
            b0 = std::clamp(b0, 1, nyquistBin);
            b1 = std::clamp(b1, b0 + 1, nyquistBin + 1);
            binLo[b] = b0;
            binHi[b] = b1;
        }
    }


    void Fft(float* re, float* im) const {
        for (size_t i = 0; i < kWindow; ++i) {
            const size_t j = bitRev[i];
            if (j > i) {
                std::swap(re[i], re[j]);
                std::swap(im[i], im[j]);
            }
        }
        for (size_t len = 2; len <= kWindow; len <<= 1) {
            const size_t half = len >> 1, step = kWindow / len;
            for (size_t i = 0; i < kWindow; i += len) {
                for (size_t k = 0; k < half; ++k) {
                    const float wr = twCos[k * step], wi = twSin[k * step];
                    const size_t a = i + k, b = a + half;
                    const float tr = re[b] * wr - im[b] * wi;
                    const float ti = re[b] * wi + im[b] * wr;
                    re[b] = re[a] - tr;
                    im[b] = im[a] - ti;
                    re[a] += tr;
                    im[a] += ti;
                }
            }
        }
    }

    void Analyze() {
        float re[kWindow];
        float im[kWindow];
        for (size_t i = 0; i < kWindow; ++i) {
            re[i] = ring[(write + i) % kWindow] * window[i];
            im[i] = 0.0f;
        }
        Fft(re, im);
        float peak = 0.0f;
        float raw[kSpectrumBands];
        for (int b = 0; b < kSpectrumBands; ++b) {
            float sum = 0.0f, mx = 0.0f;
            for (int k = binLo[b]; k < binHi[b]; ++k) {
                const float p = re[k] * re[k] + im[k] * im[k];
                sum += p;
                mx = std::max(mx, p);
            }


            const float power = 0.5f * (sum / static_cast<float>(binHi[b] - binLo[b])) + 0.5f * mx;

            float amp = std::sqrt(power) * (4.0f / kWindow);

            const float tilt = 1.0f + 2.2f * static_cast<float>(b) / (kSpectrumBands - 1);
            amp *= tilt;
            raw[b] = amp;
            peak = std::max(peak, amp);
        }
        agc = std::max(peak, agc * 0.9985f);
        const float norm = 1.0f / std::max(agc, 0.02f);
        for (int b = 0; b < kSpectrumBands; ++b) {
            float v = std::sqrt(Clamp(raw[b] * norm, 0.0f, 1.0f));

            v *= Clamp(peak * 40.0f, 0.0f, 1.0f);
            smooth[b] += (v > smooth[b] ? 0.65f : 0.14f) * (v - smooth[b]);
        }
    }

    void Decay() {
        for (int b = 0; b < kSpectrumBands; ++b) smooth[b] *= 0.88f;
    }


    bool Feed(BYTE* data, UINT32 frames, WAVEFORMATEX* format) {
        if (!data || !frames || !format || !format->nChannels) { Decay(); return true; }
        const bool isFloat =
            format->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ||
            (format->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
             format->cbSize >= sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX) &&
             IsEqualGUID(reinterpret_cast<WAVEFORMATEXTENSIBLE*>(format)->SubFormat,
                         kSubTypeIeeeFloat));
        const bool is16 = format->wBitsPerSample == 16;
        if (!isFloat && !is16) { Decay(); return true; }

        Configure(static_cast<float>(format->nSamplesPerSec));
        const UINT32 ch = format->nChannels;
        bool produced = false;
        for (UINT32 f = 0; f < frames; ++f) {
            float mono = 0.0f;
            if (isFloat) {
                const float* p = reinterpret_cast<const float*>(data) + static_cast<size_t>(f) * ch;
                for (UINT32 c = 0; c < ch; ++c) mono += p[c];
            } else {
                const int16_t* p = reinterpret_cast<const int16_t*>(data) + static_cast<size_t>(f) * ch;
                for (UINT32 c = 0; c < ch; ++c) mono += p[c] / 32768.0f;
            }
            ring[write] = mono / ch;
            write = (write + 1) % kWindow;
            if (++sinceHop >= kHop) {
                sinceHop = 0;
                Analyze();
                produced = true;
            }
        }
        return produced;
    }
};

SpectrumAnalyzer g_spectrumAnalyzer;

void PublishSpectrumBands() {
    std::lock_guard lock(g_stateMutex);
    for (int b = 0; b < kSpectrumBands; ++b) {
        g_state.bands[b] = g_spectrumAnalyzer.smooth[b];
    }
}

void DecayAndPublishSpectrum() {
    if (!g_spectrumBandsNeeded.load(std::memory_order_relaxed)) {
        return;
    }
    g_spectrumAnalyzer.Decay();
    std::lock_guard lock(g_stateMutex);
    for (int b = 0; b < kSpectrumBands; ++b) {
        g_state.bands[b] = g_spectrumAnalyzer.smooth[b];
    }
}

void PushWaveformSample(float amplitude) {
    std::lock_guard lock(g_stateMutex);

    float lastVal = 0.0f;
    if (g_state.waveformWrite > 0) {
        lastVal = g_state.waveform[(g_state.waveformWrite - 1) % g_state.waveform.size()];
    }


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
    if (g_spectrumBandsNeeded.load(std::memory_order_relaxed) &&
        g_spectrumAnalyzer.Feed(data, frames, format)) {
        PublishSpectrumBands();
    }
    if (!data || !frames || !format || !format->nChannels) {
        PushWaveformSample(0.0f);
        return;
    }

    constexpr UINT32 chunkFrames = 64;
    const UINT32 channels = format->nChannels;
    const bool isFloat =
        format->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ||
        (format->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
         format->cbSize >= sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX) &&
         IsEqualGUID(reinterpret_cast<WAVEFORMATEXTENSIBLE*>(format)->SubFormat,
                     kSubTypeIeeeFloat));
    const bool is16 = format->wBitsPerSample == 16;

    if (!isFloat && !is16) {
        PushWaveformSample(SampleAudioAmplitude(data, frames, format));
        return;
    }

    for (UINT32 frame = 0; frame < frames; frame += chunkFrames) {
        const UINT32 chunk = std::min(chunkFrames, frames - frame);
        double sum = 0.0;
        const size_t samples = static_cast<size_t>(chunk) * channels;
        const size_t start = static_cast<size_t>(frame) * channels;

        if (isFloat) {
            auto* f = reinterpret_cast<float*>(data);
            for (size_t i = 0; i < samples; ++i) {
                const double v = f[start + i];
                sum += v * v;
            }
        } else {
            auto* s = reinterpret_cast<int16_t*>(data);
            for (size_t i = 0; i < samples; ++i) {
                const double v = s[start + i] / 32768.0;
                sum += v * v;
            }
        }

        PushWaveformSample(Clamp(static_cast<float>(std::sqrt(sum / samples) * 4.0), 0.0f, 1.0f));
    }
}


std::string HttpGet(const wchar_t* host, const wchar_t* path, bool https = true) {
    std::string response;
    HINTERNET hSession = WinHttpOpen(L"HaloIsland/" WH_MOD_VERSION L" (https://github.com/siloneedsleep)", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        Wh_Log(L"Weather HttpGet: WinHttpOpen failed with error %lu", GetLastError());
        return response;
    }
    WinHttpSetTimeouts(hSession, 5000, 5000, 5000, 8000);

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


struct HttpResult {
    bool ok = false;
    DWORD status = 0;
    std::string body;


    bool IsDefinitive() const {
        return ok && ((status == 200 && !body.empty()) || status == 404);
    }
};

HttpResult HttpGetEx(const wchar_t* host, const wchar_t* path, bool https, const wchar_t* userAgent) {
    HttpResult result;
    HINTERNET hSession = WinHttpOpen(userAgent, WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                     WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        return result;
    }


    WinHttpSetTimeouts(hSession, 8000, 8000, 10000, 15000);

    HINTERNET hConnect = WinHttpConnect(hSession, host,
                                        https ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path, nullptr, WINHTTP_NO_REFERER,
                                                WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                https ? WINHTTP_FLAG_SECURE : 0);
        if (hRequest) {
            if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                   WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hRequest, nullptr)) {
                DWORD status = 0;
                DWORD statusSize = sizeof(status);
                if (WinHttpQueryHeaders(hRequest,
                                        WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                        WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize,
                                        WINHTTP_NO_HEADER_INDEX)) {
                    bool readOk = true;
                    for (;;) {
                        DWORD size = 0;
                        if (!WinHttpQueryDataAvailable(hRequest, &size)) {
                            readOk = false;
                            break;
                        }
                        if (size == 0) {
                            break;
                        }
                        std::vector<char> buffer(size);
                        DWORD downloaded = 0;
                        if (!WinHttpReadData(hRequest, buffer.data(), size, &downloaded)) {
                            readOk = false;
                            break;
                        }
                        result.body.append(buffer.data(), downloaded);
                        if (result.body.size() > 4u * 1024u * 1024u) {
                            readOk = false;
                            break;
                        }
                    }
                    if (readOk) {
                        result.ok = true;
                        result.status = status;
                    }
                }
            }
            WinHttpCloseHandle(hRequest);
        }
        WinHttpCloseHandle(hConnect);
    }
    WinHttpCloseHandle(hSession);
    return result;
}


std::wstring PercentEncodeUtf8(const std::wstring& text) {


    auto looksPreEncoded = [](const std::wstring& value) {
        const size_t pos = value.find(L'%');
        if (pos == std::wstring::npos || pos + 2 >= value.size()) {
            return false;
        }
        return iswxdigit(value[pos + 1]) && iswxdigit(value[pos + 2]);
    };
    if (looksPreEncoded(text)) {
        return text;
    }

    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (bytes <= 1) {
        return std::wstring();
    }

    std::string utf8(static_cast<size_t>(bytes - 1), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, utf8.data(), bytes, nullptr, nullptr);

    static constexpr wchar_t kHexDigits[] = L"0123456789ABCDEF";
    std::wstring out;
    out.reserve(utf8.size() * 3);
    for (const unsigned char c : utf8) {
        const bool unreserved = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                                (c >= '0' && c <= '9') ||
                                c == '-' || c == '_' || c == '.' || c == '~';
        if (unreserved) {
            out.push_back(static_cast<wchar_t>(c));
        } else {
            out.push_back(L'%');
            out.push_back(kHexDigits[(c >> 4) & 0x0f]);
            out.push_back(kHexDigits[c & 0x0f]);
        }
    }
    return out;
}

DWORD WINAPI WeatherThreadProc(void*) {

    WaitForSingleObject(g_stopEvent, 3000);

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        std::wstring cityOverride;
        bool isFahrenheit = false;
        bool weatherEnabled = true;
        {


            std::lock_guard lock(g_settingsMutex);
            weatherEnabled = g_settings.weather;
            cityOverride = g_settings.weatherCity;
            isFahrenheit = g_settings.weatherFahrenheit;
        }

        if (!weatherEnabled) {
            WaitForSingleObject(g_stopEvent, 2000);
            continue;
        }

        std::wstring url = L"/?format=j1";
        if (!cityOverride.empty()) {
            const std::wstring encodedCity = PercentEncodeUtf8(cityOverride);
            if (!encodedCity.empty()) {
                url = L"/" + encodedCity + L"?format=j1";
            }
        }

        Wh_Log(L"Weather: Requesting weather from wttr.in/host: wttr.in, path: %s", url.c_str());
        std::string wRes = HttpGet(L"wttr.in", url.c_str(), true);

        bool weatherCommitted = false;

        if (!wRes.empty()) {
            Wh_Log(L"Weather: Received response from wttr.in (size: %zu bytes)", wRes.size());
            float temp = 0.0f;
            int code = 0;
            std::wstring desc = L"";
            std::wstring windSpeed = L"";
            std::wstring windDir = L"";
            std::wstring humidity = L"";
            std::wstring feelsLike = L"";
            std::wstring cityLabel = L"Local Weather";

            const char* areaStr = strstr(wRes.c_str(), "\"areaName\":");
            if (areaStr) {
                const char* valStr = strstr(areaStr, "\"value\":");
                if (valStr) {
                    valStr += 8;
                    while (*valStr == ' ' || *valStr == '\"') valStr++;
                    const char* end = strchr(valStr, '\"');
                    if (end) {
                        std::string cityA(valStr, end - valStr);
                        int wchars_num = MultiByteToWideChar(CP_UTF8, 0, cityA.c_str(), -1, NULL, 0);
                        if (wchars_num > 0) {
                            std::vector<wchar_t> wstr(wchars_num);
                            MultiByteToWideChar(CP_UTF8, 0, cityA.c_str(), -1, &wstr[0], wchars_num);
                            cityLabel = wstr.data();
                        }
                    }
                }
            }

            const char* currentStr = strstr(wRes.c_str(), "\"current_condition\":");
            if (currentStr) {
                auto ParseStringField = [&](const char* key, std::wstring& out) {
                    const char* kStr = strstr(currentStr, key);
                    if (kStr) {
                        kStr += strlen(key);
                        while (*kStr == ' ' || *kStr == '\"' || *kStr == ':') kStr++;
                        const char* end = strchr(kStr, '\"');
                        if (end) {
                            std::string valA(kStr, end - kStr);
                            int wchars_num = MultiByteToWideChar(CP_UTF8, 0, valA.c_str(), -1, NULL, 0);
                            if (wchars_num > 0) {
                                std::vector<wchar_t> wstr(wchars_num);
                                MultiByteToWideChar(CP_UTF8, 0, valA.c_str(), -1, &wstr[0], wchars_num);
                                out = wstr.data();
                            }
                        }
                    }
                };

                const char* tempStr = strstr(currentStr, isFahrenheit ? "\"temp_F\":" : "\"temp_C\":");
                if (tempStr) {
                    tempStr += 9;
                    while (*tempStr == ' ' || *tempStr == '\"') tempStr++;
                    sscanf(tempStr, "%f", &temp);
                }
                const char* codeStr = strstr(currentStr, "\"weatherCode\":");
                if (codeStr) {
                    codeStr += 14;
                    while (*codeStr == ' ' || *codeStr == '\"') codeStr++;
                    sscanf(codeStr, "%d", &code);
                }

                const char* descStr = strstr(currentStr, "\"weatherDesc\":");
                if (descStr) {
                    const char* valStr = strstr(descStr, "\"value\":");
                    if (valStr) {
                        valStr += 8;
                        while (*valStr == ' ' || *valStr == '\"') valStr++;
                        const char* end = strchr(valStr, '\"');
                        if (end) {
                            std::string valA(valStr, end - valStr);
                            int wchars_num = MultiByteToWideChar(CP_UTF8, 0, valA.c_str(), -1, NULL, 0);
                            if (wchars_num > 0) {
                                std::vector<wchar_t> wstr(wchars_num);
                                MultiByteToWideChar(CP_UTF8, 0, valA.c_str(), -1, &wstr[0], wchars_num);
                                desc = wstr.data();
                                while(!desc.empty() && desc.back() == L' ') desc.pop_back();
                            }
                        }
                    }
                }

                ParseStringField(isFahrenheit ? "\"windspeedMiles\"" : "\"windspeedKmph\"", windSpeed);
                ParseStringField("\"winddir16Point\"", windDir);
                ParseStringField("\"humidity\"", humidity);
                ParseStringField(isFahrenheit ? "\"FeelsLikeF\"" : "\"FeelsLikeC\"", feelsLike);


                weatherCommitted = (code != 0) || !desc.empty();

                std::wstring finalCity = cityOverride.empty() ? cityLabel : cityOverride;
                if (weatherCommitted) {
                    Wh_Log(L"Weather parsed success: city=%s, temp=%.1f, feelsLike=%s, humidity=%s%%, desc=%s",
                           finalCity.c_str(), temp, feelsLike.c_str(), humidity.c_str(), desc.c_str());
                } else {
                    Wh_Log(L"Weather: response had no usable reading, keeping previous data.");
                }
            } else {
                Wh_Log(L"Weather: Failed to find \"current_condition\" in response.");
            }

            if (weatherCommitted) {
                std::lock_guard lock(g_stateMutex);
                g_state.weather.hasData = true;
                g_state.weather.temperature = temp;
                g_state.weather.weatherCode = code;
                if (!cityOverride.empty()) g_state.weather.city = cityOverride;
                else g_state.weather.city = cityLabel;
                g_state.weather.weatherDesc = desc;
                g_state.weather.windSpeed = windSpeed;
                g_state.weather.windDir = windDir;
                g_state.weather.humidity = humidity;
                g_state.weather.feelsLike = feelsLike;
                g_state.weather.lastUpdated = NowSeconds();
            }
        } else {
            Wh_Log(L"Weather: HttpGet returned empty response.");
        }


        static const DWORD kBackoffMs[] = {60 * 1000, 2 * 60 * 1000, 5 * 60 * 1000, 15 * 60 * 1000};
        static size_t backoffIndex = 0;

        DWORD waitMs;
        if (weatherCommitted) {
            backoffIndex = 0;
            waitMs = 15 * 60 * 1000;
        } else {
            waitMs = kBackoffMs[backoffIndex];
            if (backoffIndex + 1 < ARRAYSIZE(kBackoffMs)) {
                ++backoffIndex;
            }
        }

        HANDLE events[] = {g_stopEvent, g_settingsChangedEvent};
        DWORD waitResult = WaitForMultipleObjects(2, events, FALSE, waitMs);
        if (waitResult == WAIT_OBJECT_0) {
            break;
        }
        if (waitResult == WAIT_OBJECT_0 + 1) {

            backoffIndex = 0;
        }
    }
    return 0;
}


constexpr wchar_t kLyricsUserAgent[] =
    L"HaloIsland/" WH_MOD_VERSION L" (https://github.com/siloneedsleep)";

bool IsUrlSafeChar(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
           c == '-' || c == '_' || c == '.' || c == '~';
}

std::string UrlEncodeComponent(const std::wstring& value) {
    int len = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string utf8;
    if (len > 0) {
        utf8.resize(len - 1);
        WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, utf8.data(), len, nullptr, nullptr);
    }

    std::string out;
    const char* hex = "0123456789ABCDEF";
    for (unsigned char c : utf8) {
        if (IsUrlSafeChar(c)) {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

std::wstring AsciiToWide(const std::string& s) {
    std::wstring w;
    w.reserve(s.size());
    for (char c : s) {
        w.push_back(static_cast<wchar_t>(static_cast<unsigned char>(c)));
    }
    return w;
}


std::wstring JsonStringUnescape(const std::string& raw) {
    std::string out;
    out.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); ++i) {
        char c = raw[i];
        if (c == '\\' && i + 1 < raw.size()) {
            char next = raw[i + 1];
            switch (next) {
                case 'n': out.push_back('\n'); ++i; break;
                case 'r': out.push_back('\r'); ++i; break;
                case 't': out.push_back('\t'); ++i; break;
                case '"': out.push_back('"'); ++i; break;
                case '\\': out.push_back('\\'); ++i; break;
                case '/': out.push_back('/'); ++i; break;
                case 'u': {
                    if (i + 5 < raw.size()) {
                        std::string hexNarrow = raw.substr(i + 2, 4);
                        std::wstring hexWide = AsciiToWide(hexNarrow);
                        wchar_t code = static_cast<wchar_t>(wcstoul(hexWide.c_str(), nullptr, 16));
                        char utf8buf[4] = {};
                        int outLen = WideCharToMultiByte(CP_UTF8, 0, &code, 1, utf8buf,
                                                         sizeof(utf8buf), nullptr, nullptr);
                        if (outLen > 0) {
                            out.append(utf8buf, outLen);
                        }
                        i += 5;
                    }
                    break;
                }
                default:
                    out.push_back(next);
                    ++i;
                    break;
            }
        } else {
            out.push_back(c);
        }
    }

    int wlen = MultiByteToWideChar(CP_UTF8, 0, out.c_str(), -1, nullptr, 0);
    std::wstring wout;
    if (wlen > 0) {
        wout.resize(wlen - 1);
        MultiByteToWideChar(CP_UTF8, 0, out.c_str(), -1, wout.data(), wlen);
    }
    return wout;
}


bool ExtractJsonStringField(const std::string& json, const char* fieldKey, std::string* outRaw) {
    const std::string key = std::string("\"") + fieldKey + "\":\"";
    size_t pos = json.find(key);
    if (pos == std::string::npos) {
        return false;
    }
    pos += key.size();

    std::string result;
    bool escaped = false;
    for (size_t i = pos; i < json.size(); ++i) {
        char c = json[i];
        if (escaped) {
            result.push_back(c);
            escaped = false;
            continue;
        }
        if (c == '\\') {
            result.push_back(c);
            escaped = true;
            continue;
        }
        if (c == '"') {
            *outRaw = result;
            return true;
        }
        result.push_back(c);
    }
    return false;
}


std::vector<std::string> SplitJsonObjectArray(const std::string& json) {
    std::vector<std::string> objects;
    int depth = 0;
    bool inString = false;
    bool escaped = false;
    size_t objectStart = std::string::npos;

    for (size_t i = 0; i < json.size(); ++i) {
        char c = json[i];
        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                inString = false;
            }
            continue;
        }

        if (c == '"') {
            inString = true;
        } else if (c == '{') {
            if (depth == 0) {
                objectStart = i;
            }
            ++depth;
        } else if (c == '}') {
            --depth;
            if (depth == 0 && objectStart != std::string::npos) {
                objects.push_back(json.substr(objectStart, i - objectStart + 1));
                objectStart = std::string::npos;
            }
        }
    }

    return objects;
}

std::vector<LyricsLine> ParseSyncedLyrics(const std::wstring& text) {
    std::vector<LyricsLine> lines;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);

        if (line.size() >= 3 && line[0] == L'[') {
            const size_t closeBracket = line.find(L']');
            if (closeBracket != std::wstring::npos) {
                int minutes = 0, seconds = 0, hundredths = 0;
                const std::wstring ts = line.substr(1, closeBracket - 1);
                if (swscanf_s(ts.c_str(), L"%d:%d.%d", &minutes, &seconds, &hundredths) >= 2) {
                    std::wstring lyricText = line.substr(closeBracket + 1);
                    while (!lyricText.empty() && lyricText.front() == L' ') {
                        lyricText.erase(lyricText.begin());
                    }
                    LyricsLine ll;
                    ll.timeMs = static_cast<int64_t>(minutes) * 60000 +
                               static_cast<int64_t>(seconds) * 1000 +
                               static_cast<int64_t>(hundredths) * 10;
                    ll.text = std::move(lyricText);
                    lines.push_back(std::move(ll));
                }
            }
        }

        if (end == text.size()) break;
        start = end + 1;
    }
    return lines;
}

std::vector<LyricsLine> ParsePlainLyrics(const std::wstring& text) {
    std::vector<LyricsLine> lines;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);
        if (!line.empty()) {
            LyricsLine ll;
            ll.timeMs = -1;
            ll.text = std::move(line);
            lines.push_back(std::move(ll));
        }
        if (end == text.size()) break;
        start = end + 1;
    }
    return lines;
}


std::atomic<bool> g_lyricsCacheClearRequested{false};
std::atomic<bool> g_lyricsCacheCountsValid{false};
std::atomic<int> g_lyricsCacheFileCount{0};
std::atomic<uint64_t> g_lyricsCacheBytes{0};

namespace LyricsCache {

constexpr int64_t kFoundTtlSec = 90LL * 24 * 3600;
constexpr int64_t kNotFoundTtlSec = 3LL * 24 * 3600;
constexpr size_t kMemoryCapacity = 30;
constexpr int kLooseDurationToleranceSec = 3;
constexpr uint64_t kMaxEntryBytes = 1024 * 1024;
constexpr double kCleanupMinIntervalSec = 60.0;

enum class Status { Found, NotFound };

struct Keys {
    std::wstring loose;
    std::wstring full;
    int durationSec = 0;
    uint64_t looseHash = 0;
    uint64_t fullHash = 0;
};

struct Entry {
    Status status = Status::Found;
    bool synced = false;
    int64_t savedAt = 0;
    int durationSec = 0;
    std::wstring looseKey;
    std::wstring fullKey;
    uint64_t looseHash = 0;
    uint64_t fullHash = 0;
    std::vector<LyricsLine> lines;
};


std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return std::string();
    const int len = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                                        nullptr, 0, nullptr, nullptr);
    if (len <= 0) return std::string();
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                        out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    const int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (len <= 0) return std::wstring();
    std::wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), len);
    return out;
}

int64_t UnixNow() {
    FILETIME ft = {};
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u = {};
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    return static_cast<int64_t>(u.QuadPart / 10000000ULL) - 11644473600LL;
}

uint64_t Fnv1a64(const std::string& bytes) {
    uint64_t h = 14695981039346656037ULL;
    for (unsigned char c : bytes) {
        h ^= c;
        h *= 1099511628211ULL;
    }
    return h;
}

uint64_t HashKey(const std::wstring& key) {
    return Fnv1a64(WideToUtf8(key));
}

bool EndsWith(const std::wstring& s, const wchar_t* suffix) {
    const size_t n = wcslen(suffix);
    return s.size() >= n && _wcsicmp(s.c_str() + s.size() - n, suffix) == 0;
}


std::wstring NormalizePart(const std::wstring& in) {
    std::wstring out;
    out.reserve(in.size());
    bool pendingSpace = false;
    for (wchar_t ch : in) {
        if (iswspace(ch) || ch == L'|') {
            pendingSpace = !out.empty();
            continue;
        }
        if (pendingSpace) {
            out.push_back(L' ');
            pendingSpace = false;
        }
        out.push_back(static_cast<wchar_t>(towlower(ch)));
    }
    return out;
}

Keys BuildKeys(const std::wstring& title, const std::wstring& artist,
               const std::wstring& album, int64_t endTicks) {
    Keys k;
    k.durationSec = endTicks > 0 ? static_cast<int>(static_cast<double>(endTicks) / 10000000.0 + 0.5) : 0;
    k.loose = NormalizePart(artist) + L"|" + NormalizePart(title);
    k.full = k.loose + L"|" + NormalizePart(album) + L"|" + std::to_wstring(k.durationSec);
    k.looseHash = HashKey(k.loose);
    k.fullHash = HashKey(k.full);
    return k;
}

std::wstring FileNameFor(uint64_t looseHash, uint64_t fullHash) {
    wchar_t name[48] = {};
    swprintf_s(name, L"%016llx-%016llx.lrc", static_cast<unsigned long long>(looseHash),
               static_cast<unsigned long long>(fullHash));
    return name;
}

bool DurationCompatible(int a, int b) {
    if (a <= 0 || b <= 0) return true;
    return std::abs(a - b) <= kLooseDurationToleranceSec;
}

bool EntryExpired(const Entry& e, int64_t nowUnix) {
    if (e.savedAt <= 0 || e.savedAt > nowUnix + 86400) return true;
    return (nowUnix - e.savedAt) > (e.status == Status::Found ? kFoundTtlSec : kNotFoundTtlSec);
}

void CountersAdjust(int dCount, int64_t dBytes) {

    int c = g_lyricsCacheFileCount.load(std::memory_order_relaxed) + dCount;
    if (c < 0) c = 0;
    g_lyricsCacheFileCount.store(c, std::memory_order_relaxed);
    int64_t b = static_cast<int64_t>(g_lyricsCacheBytes.load(std::memory_order_relaxed)) + dBytes;
    if (b < 0) b = 0;
    g_lyricsCacheBytes.store(static_cast<uint64_t>(b), std::memory_order_relaxed);
}


const std::wstring& CacheDir(bool create) {
    static std::wstring dir;
    static bool resolved = false;
    if (!resolved) {
        resolved = true;
        wchar_t storagePath[MAX_PATH] = {};
        if (Wh_GetModStoragePath(storagePath, ARRAYSIZE(storagePath))) {
            dir = std::wstring(storagePath) + L"\\lyrics";
        }
    }
    if (create && !dir.empty()) {


        const std::wstring parent = dir.substr(0, dir.find_last_of(L'\\'));
        CreateDirectoryW(parent.c_str(), nullptr);
        CreateDirectoryW(dir.c_str(), nullptr);
    }
    return dir;
}


std::vector<Entry>& Memory() {
    static std::vector<Entry> mem;
    return mem;
}

void PutMemory(Entry e) {
    auto& mem = Memory();
    mem.erase(std::remove_if(mem.begin(), mem.end(),
                             [&](const Entry& other) { return other.fullKey == e.fullKey; }),
              mem.end());
    mem.push_back(std::move(e));
    while (mem.size() > kMemoryCapacity) {
        mem.erase(mem.begin());
    }
}


const Entry* FindInMemory(const Keys& k, int64_t nowUnix) {
    auto& mem = Memory();
    int exactIdx = -1;
    int looseIdx = -1;
    int looseScore = 1 << 30;
    for (int i = static_cast<int>(mem.size()) - 1; i >= 0; --i) {
        const Entry& e = mem[static_cast<size_t>(i)];
        if (EntryExpired(e, nowUnix)) continue;
        if (e.fullKey == k.full) {
            exactIdx = i;
            break;
        }
        if (e.looseKey == k.loose && DurationCompatible(e.durationSec, k.durationSec)) {
            const int delta = (e.durationSec > 0 && k.durationSec > 0) ? std::abs(e.durationSec - k.durationSec) : 0;
            const int score = delta + (e.status == Status::NotFound ? 1000 : 0);
            if (score < looseScore) {
                looseScore = score;
                looseIdx = i;
            }
        }
    }
    const int idx = exactIdx >= 0 ? exactIdx : looseIdx;
    if (idx < 0) return nullptr;
    std::rotate(mem.begin() + idx, mem.begin() + idx + 1, mem.end());
    return &mem.back();
}


void TouchFile(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), FILE_WRITE_ATTRIBUTES,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    FILETIME ft = {};
    GetSystemTimeAsFileTime(&ft);
    SetFileTime(h, nullptr, nullptr, &ft);
    CloseHandle(h);
}


bool WriteFileAtomic(const std::wstring& finalPath, const std::string& data) {
    const std::wstring tmp = finalPath + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const BOOL wrote = WriteFile(h, data.data(), static_cast<DWORD>(data.size()), &written, nullptr);
    CloseHandle(h);
    if (!wrote || written != data.size()) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    if (!MoveFileExW(tmp.c_str(), finalPath.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

std::wstring SingleLine(std::wstring s) {
    s.erase(std::remove(s.begin(), s.end(), L'\r'), s.end());
    std::replace(s.begin(), s.end(), L'\n', L' ');
    return s;
}


std::string SerializeEntry(const Entry& e, const std::wstring& title, const std::wstring& artist) {
    std::string out;
    out += "DIWLC 1\n";
    out += "saved=" + std::to_string(e.savedAt) + "\n";
    out += (e.status == Status::Found) ? "status=found\n" : "status=notfound\n";
    out += e.synced ? "synced=1\n" : "synced=0\n";
    out += "dur=" + std::to_string(e.durationSec) + "\n";
    out += "lkey=" + WideToUtf8(e.looseKey) + "\n";
    out += "fkey=" + WideToUtf8(e.fullKey) + "\n";
    out += "title=" + WideToUtf8(SingleLine(title)) + "\n";
    out += "artist=" + WideToUtf8(SingleLine(artist)) + "\n";
    out += "---\n";

    if (e.status == Status::Found) {
        std::wstring body;
        for (const LyricsLine& line : e.lines) {
            if (e.synced) {
                body += std::to_wstring(line.timeMs);
                body += L'\t';
            }
            body += SingleLine(line.text);
            body += L'\n';
        }
        out += WideToUtf8(body);
    }
    return out;
}


bool ParseEntry(const std::string& data, Entry* out) {
    size_t pos = 0;
    auto nextLine = [&](std::string* line) -> bool {
        if (pos >= data.size()) return false;
        const size_t end = data.find('\n', pos);
        if (end == std::string::npos) {
            *line = data.substr(pos);
            pos = data.size();
        } else {
            *line = data.substr(pos, end - pos);
            pos = end + 1;
        }
        return true;
    };

    std::string line;
    if (!nextLine(&line) || line != "DIWLC 1") return false;

    Entry e;
    bool haveSaved = false, haveStatus = false, haveLoose = false, haveFull = false, headerEnded = false;
    while (nextLine(&line)) {
        if (line == "---") {
            headerEnded = true;
            break;
        }
        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = line.substr(0, eq);
        const std::string val = line.substr(eq + 1);
        if (key == "saved") {
            e.savedAt = static_cast<int64_t>(strtoll(val.c_str(), nullptr, 10));
            haveSaved = e.savedAt > 0;
        } else if (key == "status") {
            if (val == "found") { e.status = Status::Found; haveStatus = true; }
            else if (val == "notfound") { e.status = Status::NotFound; haveStatus = true; }
        } else if (key == "synced") {
            e.synced = (val == "1");
        } else if (key == "dur") {
            e.durationSec = static_cast<int>(strtol(val.c_str(), nullptr, 10));
        } else if (key == "lkey") {
            e.looseKey = Utf8ToWide(val);
            haveLoose = !e.looseKey.empty();
        } else if (key == "fkey") {
            e.fullKey = Utf8ToWide(val);
            haveFull = !e.fullKey.empty();
        }
    }
    if (!headerEnded || !haveSaved || !haveStatus || !haveLoose || !haveFull) return false;

    if (e.status == Status::Found) {
        const std::wstring body = Utf8ToWide(data.substr(pos));
        size_t start = 0;
        while (start < body.size()) {
            size_t end = body.find(L'\n', start);
            if (end == std::wstring::npos) end = body.size();
            const std::wstring row = body.substr(start, end - start);
            start = end + 1;
            if (row.empty()) continue;

            LyricsLine ll;
            if (e.synced) {
                const size_t tab = row.find(L'\t');
                if (tab == std::wstring::npos || tab == 0) return false;
                ll.timeMs = static_cast<int64_t>(wcstoll(row.c_str(), nullptr, 10));
                ll.text = row.substr(tab + 1);
            } else {
                ll.timeMs = -1;
                ll.text = row;
            }
            e.lines.push_back(std::move(ll));
        }
        if (e.lines.empty()) return false;
    }

    e.looseHash = HashKey(e.looseKey);
    e.fullHash = HashKey(e.fullKey);
    *out = std::move(e);
    return true;
}

enum class LoadResult { Ok, Missing, Invalid, Expired };

LoadResult LoadEntry(const std::wstring& path, int64_t nowUnix, Entry* out, uint64_t* sizeOut) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return LoadResult::Missing;

    LARGE_INTEGER size = {};
    std::string data;
    bool readOk = GetFileSizeEx(h, &size) && size.QuadPart > 0 &&
                  static_cast<uint64_t>(size.QuadPart) <= kMaxEntryBytes;
    if (readOk) {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        readOk = ReadFile(h, data.data(), static_cast<DWORD>(size.QuadPart), &got, nullptr) &&
                 got == static_cast<DWORD>(size.QuadPart);
    }
    CloseHandle(h);
    if (sizeOut) *sizeOut = size.QuadPart > 0 ? static_cast<uint64_t>(size.QuadPart) : 0;

    Entry e;
    if (!readOk || !ParseEntry(data, &e)) return LoadResult::Invalid;
    if (e.status != Status::Found) return LoadResult::Invalid;
    if (EntryExpired(e, nowUnix)) return LoadResult::Expired;
    *out = std::move(e);
    return LoadResult::Ok;
}

void RemoveEntryFile(const std::wstring& path, uint64_t knownSize) {
    if (DeleteFileW(path.c_str())) {
        CountersAdjust(-1, -static_cast<int64_t>(knownSize));
    }
}


bool LookupDisk(const Keys& k, int64_t nowUnix, Entry* out) {
    const std::wstring& dir = CacheDir(false);
    if (dir.empty()) return false;


    const std::wstring exactName = FileNameFor(k.looseHash, k.fullHash);
    {
        const std::wstring path = dir + L"\\" + exactName;
        Entry e;
        uint64_t size = 0;
        const LoadResult r = LoadEntry(path, nowUnix, &e, &size);
        if (r == LoadResult::Ok && e.fullKey == k.full) {
            TouchFile(path);
            *out = std::move(e);
            return true;
        }
        if (r == LoadResult::Invalid || r == LoadResult::Expired) {
            RemoveEntryFile(path, size);
        }
    }


    wchar_t pattern[40] = {};
    swprintf_s(pattern, L"%016llx-*.lrc", static_cast<unsigned long long>(k.looseHash));
    std::vector<std::wstring> candidates;
    WIN32_FIND_DATAW fd = {};
    HANDLE find = FindFirstFileW((dir + L"\\" + pattern).c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            if (_wcsicmp(fd.cFileName, exactName.c_str()) == 0) continue;
            if (candidates.size() < 16) candidates.push_back(dir + L"\\" + fd.cFileName);
        } while (FindNextFileW(find, &fd));
        FindClose(find);
    }

    bool haveBest = false;
    int bestScore = 1 << 30;
    Entry best;
    std::wstring bestPath;
    for (const std::wstring& path : candidates) {
        Entry e;
        uint64_t size = 0;
        const LoadResult r = LoadEntry(path, nowUnix, &e, &size);
        if (r == LoadResult::Invalid || r == LoadResult::Expired) {
            RemoveEntryFile(path, size);
            continue;
        }
        if (r != LoadResult::Ok) continue;
        if (e.looseKey != k.loose || !DurationCompatible(e.durationSec, k.durationSec)) continue;

        const int delta = (e.durationSec > 0 && k.durationSec > 0) ? std::abs(e.durationSec - k.durationSec) : 0;
        const int score = delta + (e.status == Status::NotFound ? 1000 : 0);
        if (score < bestScore) {
            bestScore = score;
            best = std::move(e);
            bestPath = path;
            haveBest = true;
        }
    }
    if (!haveBest) return false;
    TouchFile(bestPath);
    *out = std::move(best);
    return true;
}


bool g_cleanupDue = false;
bool g_scannedOnce = false;
double g_lastCleanup = -1e9;
uint64_t g_lastCap = 0;

void WriteEntryToDisk(const Entry& e, const std::wstring& title, const std::wstring& artist) {
    const std::wstring& dir = CacheDir(true);
    if (dir.empty()) return;

    const std::wstring path = dir + L"\\" + FileNameFor(e.looseHash, e.fullHash);
    const std::string data = SerializeEntry(e, title, artist);

    WIN32_FILE_ATTRIBUTE_DATA old = {};
    const bool hadOld = GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &old) != 0;
    const uint64_t oldSize = hadOld ? ((static_cast<uint64_t>(old.nFileSizeHigh) << 32) | old.nFileSizeLow) : 0;

    if (!WriteFileAtomic(path, data)) {
        Wh_Log(L"Lyrics cache: could not write %s (error %lu).", path.c_str(), GetLastError());
        return;
    }
    if (hadOld) {
        CountersAdjust(0, static_cast<int64_t>(data.size()) - static_cast<int64_t>(oldSize));
    } else {
        CountersAdjust(1, static_cast<int64_t>(data.size()));
    }
    g_cleanupDue = true;
}


bool PeekHeader(const std::wstring& path, int64_t* savedAt, bool* found) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    char buf[256];
    DWORD got = 0;
    const BOOL ok = ReadFile(h, buf, sizeof(buf) - 1, &got, nullptr);
    CloseHandle(h);
    if (!ok || got < 24) return false;
    buf[got] = '\0';

    static const char kMagicLine[] = "DIWLC 1\n";
    if (strncmp(buf, kMagicLine, sizeof(kMagicLine) - 1) != 0) return false;
    const char* p = buf + sizeof(kMagicLine) - 1;
    if (strncmp(p, "saved=", 6) != 0) return false;
    *savedAt = static_cast<int64_t>(strtoll(p + 6, nullptr, 10));
    const char* nl = strchr(p, '\n');
    if (!nl) return false;
    p = nl + 1;
    if (strncmp(p, "status=found", 12) == 0) {
        *found = true;
    } else if (strncmp(p, "status=notfound", 15) == 0) {
        *found = false;
    } else {
        return false;
    }
    return *savedAt > 0;
}


void CleanupPass(uint64_t capBytes) {
    struct FileInfo {
        std::wstring path;
        uint64_t size;
        ULONGLONG lastWrite;
    };
    std::vector<FileInfo> files;
    uint64_t totalBytes = 0;
    const int64_t nowUnix = UnixNow();
    const std::wstring& dir = CacheDir(false);

    if (!dir.empty()) {
        WIN32_FIND_DATAW fd = {};
        HANDLE find = FindFirstFileW((dir + L"\\*").c_str(), &fd);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                const std::wstring name = fd.cFileName;
                const std::wstring path = dir + L"\\" + name;
                if (EndsWith(name, L".tmp")) {
                    DeleteFileW(path.c_str());
                    continue;
                }
                if (!EndsWith(name, L".lrc")) continue;

                int64_t savedAt = 0;
                bool found = false;
                bool drop = !PeekHeader(path, &savedAt, &found);
                if (!drop) {

                    drop = !found || savedAt > nowUnix + 86400 || (nowUnix - savedAt) > kFoundTtlSec;
                }
                if (drop) {
                    DeleteFileW(path.c_str());
                    continue;
                }

                ULARGE_INTEGER lw = {};
                lw.LowPart = fd.ftLastWriteTime.dwLowDateTime;
                lw.HighPart = fd.ftLastWriteTime.dwHighDateTime;
                const uint64_t size = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
                files.push_back(FileInfo{path, size, lw.QuadPart});
                totalBytes += size;
            } while (FindNextFileW(find, &fd));
            FindClose(find);
        }
    }

    size_t remaining = files.size();
    if (capBytes > 0 && totalBytes > capBytes) {
        std::sort(files.begin(), files.end(),
                  [](const FileInfo& a, const FileInfo& b) { return a.lastWrite < b.lastWrite; });
        const uint64_t target = capBytes - capBytes / 10;
        for (size_t i = 0; i < files.size() && totalBytes > target; ++i) {
            if (DeleteFileW(files[i].path.c_str())) {
                totalBytes -= files[i].size;
                --remaining;
            }
        }
    }

    g_lyricsCacheFileCount.store(static_cast<int>(remaining), std::memory_order_relaxed);
    g_lyricsCacheBytes.store(totalBytes, std::memory_order_relaxed);
    g_lyricsCacheCountsValid.store(true, std::memory_order_relaxed);
}

void MaybeCleanup(bool diskOn, uint64_t capBytes) noexcept {
    if (!diskOn) return;
    try {
        const double now = NowSeconds();
        const bool capChanged = g_scannedOnce && capBytes != g_lastCap;
        const bool due = g_cleanupDue && (now - g_lastCleanup) >= kCleanupMinIntervalSec;
        if (!g_scannedOnce || capChanged || due) {
            CleanupPass(capBytes);
            g_scannedOnce = true;
            g_cleanupDue = false;
            g_lastCleanup = now;
            g_lastCap = capBytes;
        }
    } catch (...) {
    }
}


void ClearAll() noexcept {
    try {
        Memory().clear();
        const std::wstring& dir = CacheDir(false);
        if (!dir.empty()) {
            WIN32_FIND_DATAW fd = {};
            HANDLE find = FindFirstFileW((dir + L"\\*").c_str(), &fd);
            if (find != INVALID_HANDLE_VALUE) {
                do {
                    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                    const std::wstring name = fd.cFileName;
                    if (EndsWith(name, L".lrc") || EndsWith(name, L".tmp")) {
                        DeleteFileW((dir + L"\\" + name).c_str());
                    }
                } while (FindNextFileW(find, &fd));
                FindClose(find);
            }
        }
        g_lyricsCacheFileCount.store(0, std::memory_order_relaxed);
        g_lyricsCacheBytes.store(0, std::memory_order_relaxed);
        g_scannedOnce = false;
        g_cleanupDue = false;
        Wh_Log(L"Lyrics cache cleared.");
    } catch (...) {
    }
}


class IterationGuard {
   public:
    IterationGuard(bool diskOn, uint64_t capBytes) : diskOn_(diskOn), capBytes_(capBytes) {
        if (g_lyricsCacheClearRequested.exchange(false)) {
            ClearAll();
        }
    }
    ~IterationGuard() { MaybeCleanup(diskOn_, capBytes_); }
    IterationGuard(const IterationGuard&) = delete;
    IterationGuard& operator=(const IterationGuard&) = delete;

   private:
    bool diskOn_;
    uint64_t capBytes_;
};


void FillSnapshot(const Entry& e, const std::wstring& title, const std::wstring& artist,
                  LyricsSnapshot* out) {
    *out = LyricsSnapshot{};
    out->matchedTitle = title;
    out->matchedArtist = artist;
    if (e.status == Status::Found) {
        out->hasData = true;
        out->synced = e.synced;
        out->lines = LyricsLines(std::vector<LyricsLine>(e.lines));
    } else {
        out->notFound = true;
    }
}


bool Lookup(const Keys& k, bool diskOn, const std::wstring& title, const std::wstring& artist,
            LyricsSnapshot* out) {
    const int64_t nowUnix = UnixNow();

    if (const Entry* m = FindInMemory(k, nowUnix)) {
        FillSnapshot(*m, title, artist, out);
        if (diskOn) {

            const std::wstring& dir = CacheDir(false);
            if (!dir.empty()) TouchFile(dir + L"\\" + FileNameFor(m->looseHash, m->fullHash));
        }
        return true;
    }

    if (!diskOn) return false;
    Entry e;
    if (!LookupDisk(k, nowUnix, &e)) return false;
    FillSnapshot(e, title, artist, out);
    PutMemory(std::move(e));
    return true;
}


void Store(const Keys& k, Status status, const LyricsSnapshot& snap, bool diskOn) {


    if (status != Status::Found) return;

    Entry e;
    e.status = status;
    e.synced = (status == Status::Found) && snap.synced;
    e.savedAt = UnixNow();
    e.durationSec = k.durationSec;
    e.looseKey = k.loose;
    e.fullKey = k.full;
    e.looseHash = k.looseHash;
    e.fullHash = k.fullHash;
    if (status == Status::Found) e.lines = snap.lines.vec();

    if (diskOn) WriteEntryToDisk(e, snap.matchedTitle, snap.matchedArtist);
    PutMemory(std::move(e));
}

}


std::wstring TrimLyricsText(const std::wstring& s) {
    const size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return std::wstring();
    const size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool HasLyricsNoiseWord(const std::wstring& text) {
    static const wchar_t* const kNoise[] = {
        L"feat", L"ft.", L"featuring", L"with ", L"remaster", L"version", L"edit", L"mix",
        L"live", L"from ", L"official", L"video", L"audio", L"lyric", L"explicit", L"deluxe",
        L"bonus", L"mono", L"stereo", L"single", L"radio", L"soundtrack", L"anniversary"};
    const std::wstring lower = ToLowerCopy(text);
    for (const wchar_t* w : kNoise) {
        if (lower.find(w) != std::wstring::npos) return true;
    }
    return false;
}


std::wstring CleanLyricsTitle(std::wstring title) {
    for (size_t i = 0; i < title.size();) {
        const wchar_t open = title[i];
        if (open == L'(' || open == L'[') {
            const wchar_t close = (open == L'(') ? L')' : L']';
            const size_t end = title.find(close, i + 1);
            if (end != std::wstring::npos && HasLyricsNoiseWord(title.substr(i + 1, end - i - 1))) {
                size_t from = i;
                while (from > 0 && title[from - 1] == L' ') --from;
                title.erase(from, end - from + 1);
                i = from;
                continue;
            }
        }
        ++i;
    }
    const size_t bar = title.find(L" | ");
    if (bar != std::wstring::npos && bar > 0) title.resize(bar);
    for (;;) {
        const size_t dash = title.rfind(L" - ");
        if (dash == std::wstring::npos || dash == 0) break;
        if (!HasLyricsNoiseWord(title.substr(dash + 3))) break;
        title.resize(dash);
    }
    return TrimLyricsText(title);
}


std::wstring PrimaryLyricsArtist(std::wstring artist) {
    artist = TrimLyricsText(artist);
    auto endsWith = [](const std::wstring& lower, const wchar_t* suffix) {
        const size_t n = wcslen(suffix);
        return lower.size() > n && lower.compare(lower.size() - n, n, suffix) == 0;
    };
    std::wstring lower = ToLowerCopy(artist);
    if (endsWith(lower, L" - topic")) artist.resize(artist.size() - 8);
    else if (endsWith(lower, L"vevo")) artist.resize(artist.size() - 4);
    lower = ToLowerCopy(artist);

    static const wchar_t* const kSeps[] = {L",", L";", L"/", L" feat", L" ft.", L" ft ",
                                           L" featuring ", L" x ", L" \u00d7 "};
    size_t cut = std::wstring::npos;
    for (const wchar_t* sep : kSeps) {
        const size_t pos = lower.find(sep);
        if (pos != std::wstring::npos && pos > 0) cut = std::min(cut, pos);
    }
    if (cut != std::wstring::npos) artist.resize(cut);
    return TrimLyricsText(artist);
}

std::wstring NormalizeLyricsMatch(const std::wstring& in) {
    std::wstring out;
    bool space = false;
    for (wchar_t c : in) {
        if (iswalnum(c)) {
            if (space && !out.empty()) out.push_back(L' ');
            space = false;
            out.push_back(static_cast<wchar_t>(towlower(c)));
        } else {
            space = true;
        }
    }
    return out;
}


int LyricsTextMatch(const std::wstring& a, const std::wstring& b) {
    const std::wstring na = NormalizeLyricsMatch(a);
    const std::wstring nb = NormalizeLyricsMatch(b);
    if (na.empty() || nb.empty()) return 0;
    if (na == nb) return 2;
    if (na.find(nb) != std::wstring::npos || nb.find(na) != std::wstring::npos) return 1;
    return 0;
}

bool ExtractJsonNumberField(const std::string& json, const char* key, double* out) {
    const std::string k = std::string("\"") + key + "\":";
    size_t pos = json.find(k);
    if (pos == std::string::npos) return false;
    pos += k.size();
    while (pos < json.size() && json[pos] == ' ') ++pos;
    if (pos >= json.size() || (json[pos] != '-' && (json[pos] < '0' || json[pos] > '9'))) return false;
    *out = strtod(json.c_str() + pos, nullptr);
    return true;
}

struct LyricsPick {
    bool found = false;
    bool synced = false;
    int score = -1;
    std::vector<LyricsLine> lines;
};


void ConsiderLyricsBody(const std::string& body, const std::wstring& wantTitle,
                        const std::wstring& wantArtist, int wantDurationSec, bool trusted,
                        LyricsPick* best) {
    if (body.empty()) return;

    std::vector<std::string> candidates;
    const size_t first = body.find_first_not_of(" \t\r\n");
    if (first != std::string::npos && body[first] == '[') {
        candidates = SplitJsonObjectArray(body);
    } else {
        candidates.push_back(body);
    }

    for (const std::string& c : candidates) {
        if (c.find("\"instrumental\":true") != std::string::npos) continue;

        std::string syncedRaw, plainRaw, nameRaw, artistRaw;
        const bool hasSynced = ExtractJsonStringField(c, "syncedLyrics", &syncedRaw) && !syncedRaw.empty();
        const bool hasPlain = ExtractJsonStringField(c, "plainLyrics", &plainRaw) && !plainRaw.empty();
        if (!hasSynced && !hasPlain) continue;

        std::vector<LyricsLine> lines;
        bool synced = false;
        if (hasSynced) {
            lines = ParseSyncedLyrics(JsonStringUnescape(syncedRaw));
            synced = !lines.empty();
        }
        if (!synced && hasPlain) {
            lines = ParsePlainLyrics(JsonStringUnescape(plainRaw));
        }
        if (lines.empty()) continue;

        ExtractJsonStringField(c, "trackName", &nameRaw);
        ExtractJsonStringField(c, "artistName", &artistRaw);
        const std::wstring candTitle = JsonStringUnescape(nameRaw);
        const std::wstring candArtist = JsonStringUnescape(artistRaw);

        int durDiff = -1;
        double candDur = 0.0;
        if (wantDurationSec > 0 && ExtractJsonNumberField(c, "duration", &candDur) && candDur > 0.0) {
            durDiff = std::abs(static_cast<int>(candDur + 0.5) - wantDurationSec);
        }

        int score = 0;
        if (!trusted) {
            const int titleMatch = LyricsTextMatch(candTitle, wantTitle);
            if (titleMatch == 0) continue;
            if (durDiff > 10) continue;
            const int artistMatch = wantArtist.empty() ? 1 : LyricsTextMatch(candArtist, wantArtist);
            if (artistMatch == 0 && !(durDiff >= 0 && durDiff <= 3)) continue;
            score += titleMatch * 30 + artistMatch * 20;
        }
        if (durDiff >= 0) score += durDiff <= 2 ? 40 : (durDiff <= 5 ? 25 : 5);
        if (synced) score += 20;

        if (!best->found || score > best->score) {
            best->found = true;
            best->synced = synced;
            best->score = score;
            best->lines = std::move(lines);
        }
    }
}


bool FetchLyricsFromLrclib(const std::wstring& title, const std::wstring& artist,
                           const std::wstring& album, int durationSec,
                           LyricsPick* pick, bool* definitive) {
    *definitive = true;

    const std::wstring cleanTitle = CleanLyricsTitle(title);
    const std::wstring mainArtist = PrimaryLyricsArtist(artist);
    const std::wstring searchTitle = cleanTitle.empty() ? title : cleanTitle;
    const std::wstring searchArtist = mainArtist.empty() ? artist : mainArtist;

    auto enc = [](const std::wstring& s) { return AsciiToWide(UrlEncodeComponent(s)); };


    auto request = [&](const std::wstring& path) -> HttpResult {
        HttpResult r = HttpGetEx(L"lrclib.net", path.c_str(), true, kLyricsUserAgent);
        if (!r.IsDefinitive()) {
            if (WaitForSingleObject(g_stopEvent, 400) != WAIT_TIMEOUT) return r;
            r = HttpGetEx(L"lrclib.net", path.c_str(), true, kLyricsUserAgent);
        }
        return r;
    };
    auto handle = [&](const HttpResult& r, bool trusted) -> bool {
        if (!r.IsDefinitive()) {
            *definitive = false;
            return false;
        }
        if (r.status == 200) {
            ConsiderLyricsBody(r.body, searchTitle, searchArtist, durationSec, trusted, pick);
        }
        return true;
    };
    auto haveSynced = [&]() { return pick->found && pick->synced; };


    {
        std::wstring path = L"/api/get?track_name=" + enc(title) + L"&artist_name=" + enc(artist);
        if (!album.empty()) path += L"&album_name=" + enc(album);
        if (durationSec > 0) path += L"&duration=" + std::to_wstring(durationSec);
        if (!handle(request(path), true)) return pick->found;
    }


    if (!haveSynced() && (searchTitle != title || searchArtist != artist)) {
        std::wstring path = L"/api/get?track_name=" + enc(searchTitle) + L"&artist_name=" + enc(searchArtist);
        if (durationSec > 0) path += L"&duration=" + std::to_wstring(durationSec);
        if (!handle(request(path), true)) return pick->found;
    }


    if (!haveSynced()) {
        const std::wstring path = L"/api/search?q=" + enc(searchTitle + L" " + searchArtist);
        if (!handle(request(path), false)) return pick->found;
    }


    if (!haveSynced()) {
        const std::wstring path = L"/api/search?track_name=" + enc(searchTitle);
        if (!handle(request(path), false)) return pick->found;
    }

    return pick->found;
}

DWORD WINAPI LyricsThreadProc(void*) {
    WaitForSingleObject(g_stopEvent, 4000);

    std::wstring lastTitle;
    std::wstring lastArtist;
    double retryAtSec = 0.0;
    int failCount = 0;

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        bool lyricsEnabled = true;
        bool diskCacheOn = false;
        uint64_t diskCapBytes = 0;
        {
            std::lock_guard lock(g_settingsMutex);
            lyricsEnabled = (g_settings.lyrics || g_settings.collapsedLyrics ||
                             g_settings.mediaTabLyrics) && g_settings.media;
            diskCacheOn = g_settings.lyricsCache && g_settings.lyricsCacheMaxMB > 0;
            diskCapBytes = static_cast<uint64_t>(std::max(0, g_settings.lyricsCacheMaxMB)) * 1024ull * 1024ull;
        }
        LyricsCache::IterationGuard cacheGuard(diskCacheOn, diskCapBytes);
        const bool lyricsViewVisible =
            (NowSeconds() - g_lastLyricsViewTime.load(std::memory_order_relaxed)) < 3.0;
        if (!lyricsEnabled || !lyricsViewVisible) {
            WaitForSingleObject(g_stopEvent, 1000);
            continue;
        }

        bool available = false;
        bool velunaDirectLyrics = false;
        std::wstring title, artist, album;
        int64_t endTicks = 0;
        auto readMedia = [&]() {
            std::lock_guard lock(g_stateMutex);
            available = g_state.media.available;
            title = g_state.media.title;
            artist = g_state.media.artist;
            album = g_state.media.albumTitle;
            endTicks = g_state.media.endTicks;
            velunaDirectLyrics = HaloVelunaBridge::IsActiveLocked(g_state) && g_state.veluna.hasLyric;
        };
        readMedia();

        if (velunaDirectLyrics) {
            lastTitle = title;
            lastArtist = artist;
            WaitForSingleObject(g_stopEvent, 1000);
            continue;
        }

        if (!available || title.empty()) {
            if (!lastTitle.empty()) {
                lastTitle.clear();
                lastArtist.clear();
                retryAtSec = 0.0;
                failCount = 0;
                std::lock_guard lock(g_stateMutex);
                g_state.lyrics = LyricsSnapshot{};
            }
            WaitForSingleObject(g_stopEvent, 1000);
            continue;
        }

        const bool sameTrack = (title == lastTitle && artist == lastArtist);
        if (sameTrack) {

            if (retryAtSec <= 0.0 || NowSeconds() < retryAtSec) {
                WaitForSingleObject(g_stopEvent, 1000);
                continue;
            }
        } else {
            failCount = 0;

            if (WaitForSingleObject(g_stopEvent, 1500) != WAIT_TIMEOUT) break;
            readMedia();
            if (!available || title.empty()) continue;
        }
        retryAtSec = 0.0;
        lastTitle = title;
        lastArtist = artist;

        const LyricsCache::Keys cacheKeys = LyricsCache::BuildKeys(title, artist, album, endTicks);
        {
            LyricsSnapshot cached;
            if (LyricsCache::Lookup(cacheKeys, diskCacheOn, title, artist, &cached)) {
                Wh_Log(L"Lyrics: cache hit for %s - %s", artist.c_str(), title.c_str());
                std::lock_guard lock(g_stateMutex);
                if (g_state.media.title == title && g_state.media.artist == artist) {
                    g_state.lyrics = std::move(cached);
                }
                continue;
            }
        }

        if (!sameTrack) {
            std::lock_guard lock(g_stateMutex);
            g_state.lyrics = LyricsSnapshot{};
            g_state.lyrics.fetching = true;
            g_state.lyrics.matchedTitle = title;
            g_state.lyrics.matchedArtist = artist;
        }

        const int durationSec = endTicks > 0 ? static_cast<int>(endTicks / 10000000.0 + 0.5) : 0;
        Wh_Log(L"Lyrics: requesting %s - %s (attempt %d)", artist.c_str(), title.c_str(), failCount + 1);

        LyricsPick pick;
        bool definitive = true;
        FetchLyricsFromLrclib(title, artist, album, durationSec, &pick, &definitive);

        LyricsSnapshot snap;
        snap.matchedTitle = title;
        snap.matchedArtist = artist;

        if (pick.found) {
            snap.hasData = true;
            snap.synced = pick.synced;
            snap.lines = LyricsLines(std::move(pick.lines));
            failCount = 0;
            LyricsCache::Store(cacheKeys, LyricsCache::Status::Found, snap, diskCacheOn);
        } else if (definitive) {
            snap.notFound = true;
            failCount = 0;
            Wh_Log(L"Lyrics: genuinely no lyrics for %s - %s", artist.c_str(), title.c_str());
        } else {

            ++failCount;
            static const double kBackoff[] = {4.0, 10.0, 30.0, 60.0};
            retryAtSec = NowSeconds() + kBackoff[std::min<size_t>(failCount - 1, 3)];
            snap.fetching = (failCount < 3);
            snap.notFound = (failCount >= 3);
            Wh_Log(L"Lyrics: request FAILED for %s - %s (fail #%d), retrying later.",
                   artist.c_str(), title.c_str(), failCount);
        }

        {
            std::lock_guard lock(g_stateMutex);
            if (g_state.media.title == title && g_state.media.artist == artist) {
                g_state.lyrics = std::move(snap);
            }
        }
        WaitForSingleObject(g_stopEvent, 500);
    }
    return 0;
}

namespace HaloVelunaBridge {

constexpr wchar_t kPipeName[] = L"\\\\.\\pipe\\veluna_halo_v1";
constexpr size_t kMaxLineBytes = 262144;

std::mutex g_pipeMutex;
HANDLE g_pipeHandle = INVALID_HANDLE_VALUE;

bool IsVelunaSourceId(const std::wstring& aumid) {
    const std::wstring low = ToLowerCopy(aumid);
    return low.find(L"veluna") != std::wstring::npos;
}

bool IsActiveLocked(const SharedState& state) {
    if (!state.veluna.connected) return false;
    if (state.veluna.trackId.empty() && state.veluna.title.empty()) return false;
    const std::wstring pref = GetPreferredMediaSource();
    if (!pref.empty() && !IsVelunaSourceId(pref)) return false;
    if (!state.media.sourceAppUserModelId.empty() &&
        !IsVelunaSourceId(state.media.sourceAppUserModelId) &&
        state.media.playing && !state.veluna.playing) {
        return false;
    }
    return true;
}

bool IsActiveForControls() {
    std::lock_guard lock(g_stateMutex);
    return IsActiveLocked(g_state);
}

void ClosePipeHandleLocked() {
    if (g_pipeHandle != INVALID_HANDLE_VALUE) {
        CancelIoEx(g_pipeHandle, nullptr);
        CloseHandle(g_pipeHandle);
        g_pipeHandle = INVALID_HANDLE_VALUE;
    }
}

void SignalShutdown() {
    std::lock_guard lock(g_pipeMutex);
    ClosePipeHandleLocked();
}

bool SendCommand(const std::string& jsonLine) {
    HANDLE pipe = INVALID_HANDLE_VALUE;
    std::lock_guard lock(g_pipeMutex);
    pipe = g_pipeHandle;
    if (pipe == INVALID_HANDLE_VALUE) {
        return false;
    }
    std::string payload = jsonLine;
    if (payload.empty() || payload.back() != '\n') {
        payload.push_back('\n');
    }
    OVERLAPPED ov{};
    ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ov.hEvent) {
        return false;
    }
    DWORD written = 0;
    BOOL ok = WriteFile(pipe, payload.data(), static_cast<DWORD>(payload.size()), &written, &ov);
    if (!ok) {
        const DWORD err = GetLastError();
        if (err == ERROR_IO_PENDING) {
            HANDLE waits[2] = {ov.hEvent, g_stopEvent};
            const DWORD wr = WaitForMultipleObjects(g_stopEvent ? 2 : 1, waits, FALSE, 150);
            if (wr == WAIT_OBJECT_0) {
                ok = GetOverlappedResult(pipe, &ov, &written, FALSE);
            } else {
                CancelIoEx(pipe, &ov);
                ok = FALSE;
            }
        }
    }
    CloseHandle(ov.hEvent);
    return ok != FALSE;
}

bool SendSeekMs(int64_t posMs) {
    if (posMs < 0) posMs = 0;
    return SendCommand("{\"cmd\":\"seek_ms\",\"position_ms\":" + std::to_string(posMs) + "}");
}

bool SendPlayQueueItem(int index) {
    if (index < 0) return false;
    return SendCommand("{\"cmd\":\"play_queue_item\",\"index\":" + std::to_string(index) + "}");
}

bool IsAllowedVelunaAssetPath(const std::wstring& path) {
    if (path.empty() || path.find(L"..") != std::wstring::npos) return false;
    wchar_t fullPath[MAX_PATH * 2] = {};
    DWORD fullLen = GetFullPathNameW(path.c_str(), ARRAYSIZE(fullPath), fullPath, nullptr);
    if (fullLen == 0 || fullLen >= ARRAYSIZE(fullPath)) return false;
    std::wstring norm(fullPath, fullLen);
    std::transform(norm.begin(), norm.end(), norm.begin(), [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });

    const wchar_t* envVars[2] = {L"LOCALAPPDATA", L"APPDATA"};
    for (const wchar_t* var : envVars) {
        wchar_t baseBuf[MAX_PATH] = {};
        DWORD baseLen = GetEnvironmentVariableW(var, baseBuf, ARRAYSIZE(baseBuf));
        if (baseLen == 0 || baseLen >= ARRAYSIZE(baseBuf)) continue;
        std::wstring prefix(baseBuf, baseLen);
        if (!prefix.empty() && prefix.back() != L'\\') prefix.push_back(L'\\');
        prefix += L"velunamusic\\";
        std::transform(prefix.begin(), prefix.end(), prefix.begin(), [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });
        if (norm.size() > prefix.size() && norm.compare(0, prefix.size(), prefix) == 0) {
            return true;
        }
    }
    return false;
}

bool VerifyPipeServerProcess(HANDLE pipe) {
    using GetNamedPipeServerProcessIdFn = BOOL(WINAPI*)(HANDLE, PULONG);
    static auto pGetNamedPipeServerProcessId = reinterpret_cast<GetNamedPipeServerProcessIdFn>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetNamedPipeServerProcessId"));
    ULONG serverPid = 0;
    if (!pGetNamedPipeServerProcessId || !pGetNamedPipeServerProcessId(pipe, &serverPid) || serverPid == 0) {
        return false;
    }
    DWORD selfSession = 0, serverSession = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &selfSession) ||
        !ProcessIdToSessionId(serverPid, &serverSession) ||
        selfSession != serverSession) {
        return false;
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, serverPid);
    if (!hProc) return false;

    bool ok = false;
    wchar_t imgBuf[MAX_PATH * 2] = {};
    DWORD imgLen = ARRAYSIZE(imgBuf);
    if (QueryFullProcessImageNameW(hProc, 0, imgBuf, &imgLen) && imgLen > 0) {
        const wchar_t* leaf = wcsrchr(imgBuf, L'\\');
        leaf = leaf ? leaf + 1 : imgBuf;
        if (_wcsicmp(leaf, L"VelunaMusic.exe") == 0) {
            HANDLE hSelfTok = nullptr, hSrvTok = nullptr;
            if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hSelfTok) &&
                OpenProcessToken(hProc, TOKEN_QUERY, &hSrvTok)) {
                DWORD szSelf = 0, szSrv = 0;
                GetTokenInformation(hSelfTok, TokenUser, nullptr, 0, &szSelf);
                GetTokenInformation(hSrvTok, TokenUser, nullptr, 0, &szSrv);
                if (szSelf > 0 && szSrv > 0) {
                    std::vector<BYTE> bSelf(szSelf), bSrv(szSrv);
                    if (GetTokenInformation(hSelfTok, TokenUser, bSelf.data(), szSelf, &szSelf) &&
                        GetTokenInformation(hSrvTok, TokenUser, bSrv.data(), szSrv, &szSrv)) {
                        const auto* uSelf = reinterpret_cast<const TOKEN_USER*>(bSelf.data());
                        const auto* uSrv = reinterpret_cast<const TOKEN_USER*>(bSrv.data());
                        if (uSelf->User.Sid && uSrv->User.Sid && EqualSid(uSelf->User.Sid, uSrv->User.Sid)) {
                            ok = true;
                        }
                    }
                }
            }
            if (hSrvTok) CloseHandle(hSrvTok);
            if (hSelfTok) CloseHandle(hSelfTok);
        }
    }
    CloseHandle(hProc);
    return ok;
}

bool DecodeImageFileToPixels(const std::wstring& path, BitmapPixels* outPixels) {
    if (!outPixels || !IsAllowedVelunaAssetPath(path)) return false;
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(hFile, &sz) || sz.QuadPart <= 0 || sz.QuadPart > 8LL * 1024 * 1024) {
        CloseHandle(hFile);
        return false;
    }
    std::vector<uint8_t> bytes(static_cast<size_t>(sz.QuadPart));
    DWORD totalRead = 0;
    while (totalRead < bytes.size()) {
        DWORD chunk = 0;
        if (!ReadFile(hFile, bytes.data() + totalRead,
                      static_cast<DWORD>(bytes.size() - totalRead), &chunk, nullptr) ||
            chunk == 0) {
            break;
        }
        totalRead += chunk;
    }
    CloseHandle(hFile);
    if (totalRead == 0) return false;
    bytes.resize(totalRead);
    return DecodeImageBytesToPixels(bytes, outPixels);
}

bool FindJsonFieldValuePos(const std::string& json, const char* key, size_t* valuePos) {
    if (!key || !valuePos) return false;
    const std::string needle = std::string("\"") + key + "\"";
    size_t pos = 0;
    while (pos < json.size()) {
        pos = json.find(needle, pos);
        if (pos == std::string::npos) return false;
        size_t i = pos + needle.size();
        while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' || json[i] == '\n')) ++i;
        if (i < json.size() && json[i] == ':') {
            ++i;
            while (i < json.size() && (json[i] == ' ' || json[i] == '\t' || json[i] == '\r' || json[i] == '\n')) ++i;
            *valuePos = i;
            return i < json.size();
        }
        pos += needle.size();
    }
    return false;
}

bool JsonGetString(const std::string& json, const char* key, std::wstring* out) {
    size_t i = 0;
    if (!FindJsonFieldValuePos(json, key, &i) || i >= json.size() || json[i] != '"') {
        return false;
    }
    ++i;
    std::string raw;
    bool escaped = false;
    for (; i < json.size(); ++i) {
        const char c = json[i];
        if (escaped) {
            raw.push_back(c);
            escaped = false;
            continue;
        }
        if (c == '\\') {
            raw.push_back(c);
            escaped = true;
            continue;
        }
        if (c == '"') {
            *out = JsonStringUnescape(raw);
            return true;
        }
        raw.push_back(c);
    }
    return false;
}

bool JsonGetInt64(const std::string& json, const char* key, int64_t* out) {
    size_t i = 0;
    if (!FindJsonFieldValuePos(json, key, &i) || i >= json.size()) return false;
    if (!(json[i] == '-' || (json[i] >= '0' && json[i] <= '9'))) return false;
    char* endPtr = nullptr;
    const long long val = strtoll(json.c_str() + i, &endPtr, 10);
    if (endPtr == json.c_str() + i) return false;
    *out = static_cast<int64_t>(val);
    return true;
}

bool JsonGetBool(const std::string& json, const char* key, bool* out) {
    size_t i = 0;
    if (!FindJsonFieldValuePos(json, key, &i) || i >= json.size()) return false;
    if (json.compare(i, 4, "true") == 0) {
        *out = true;
        return true;
    }
    if (json.compare(i, 5, "false") == 0) {
        *out = false;
        return true;
    }
    return false;
}

bool JsonGetArraySlice(const std::string& json, const char* key, std::string* outSlice) {
    size_t i = 0;
    if (!FindJsonFieldValuePos(json, key, &i) || i >= json.size() || json[i] != '[') return false;
    const size_t start = i;
    int depth = 0;
    bool inStr = false;
    bool escaped = false;
    for (; i < json.size(); ++i) {
        const char c = json[i];
        if (inStr) {
            if (escaped) escaped = false;
            else if (c == '\\') escaped = true;
            else if (c == '"') inStr = false;
            continue;
        }
        if (c == '"') inStr = true;
        else if (c == '[') ++depth;
        else if (c == ']') {
            --depth;
            if (depth == 0) {
                *outSlice = json.substr(start, i - start + 1);
                return true;
            }
        }
    }
    return false;
}

void HandleMessage(const std::string& line,
                   std::wstring& cachedAvatarPath,
                   PixelsRef& cachedAvatarIcon,
                   std::wstring& cachedArtPath,
                   PixelsRef& cachedArt,
                   PixelsRef& cachedWash,
                   std::wstring& cachedAccentHex) {
    std::wstring msgType;
    if (!JsonGetString(line, "type", &msgType)) return;

    if (msgType == L"hello") {
        std::wstring avatarPath;
        JsonGetString(line, "avatar_path", &avatarPath);
        if (!avatarPath.empty() && avatarPath != cachedAvatarPath) {
            BitmapPixels px;
            if (DecodeImageFileToPixels(avatarPath, &px)) {
                cachedAvatarPath = avatarPath;
                cachedAvatarIcon = PixelsRef(std::move(px));
            }
        } else if (avatarPath.empty()) {
            cachedAvatarPath.clear();
            cachedAvatarIcon = PixelsRef();
        }
        {
            std::lock_guard lock(g_stateMutex);
            g_state.veluna.connected = true;
            g_state.veluna.avatarPath = cachedAvatarPath;
            g_state.veluna.avatarIcon = cachedAvatarIcon;
            if (cachedAvatarIcon && IsVelunaSourceId(g_state.media.sourceAppUserModelId)) {
                g_state.media.sourceIcon = cachedAvatarIcon;
                g_state.media.sourceIconGeneration = cachedAvatarIcon->generation;
            }
        }
        g_layoutDirty = true;
        return;
    }

    if (msgType == L"track_state") {
        std::wstring id, title, artist, album, repeatMode = L"off", accentHex, artworkPath;
        int64_t durMs = 0, posMs = 0;
        bool playing = false, liked = false, shuffle = false;
        JsonGetString(line, "id", &id);
        JsonGetString(line, "title", &title);
        JsonGetString(line, "artist", &artist);
        JsonGetString(line, "album", &album);
        JsonGetString(line, "repeat", &repeatMode);
        JsonGetString(line, "accent_hex", &accentHex);
        JsonGetString(line, "artwork_path", &artworkPath);
        JsonGetInt64(line, "duration_ms", &durMs);
        JsonGetInt64(line, "position_ms", &posMs);
        JsonGetBool(line, "playing", &playing);
        JsonGetBool(line, "liked", &liked);
        JsonGetBool(line, "shuffle", &shuffle);

        if (!artworkPath.empty() && (artworkPath != cachedArtPath || accentHex != cachedAccentHex)) {
            BitmapPixels px;
            if (DecodeImageFileToPixels(artworkPath, &px)) {
                if (!accentHex.empty()) {
                    const D2D1_COLOR_F sentinel = D2D1::ColorF(0, 0, 0, 0);
                    const D2D1_COLOR_F parsed = ColorFromHex(accentHex, sentinel);
                    if (parsed.a > 0.0f) {
                        px.sampledAccent = parsed;
                    }
                }
                cachedWash = GenerateLowDetailAlbumWash(px);
                cachedArt = PixelsRef(std::move(px));
                cachedArtPath = artworkPath;
                cachedAccentHex = accentHex;
            }
        } else if (artworkPath.empty() && !accentHex.empty() && accentHex != cachedAccentHex) {
            cachedAccentHex = accentHex;
        }

        const Settings s = GetSettingsCopy();
        bool trackChanged = false;
        {
            std::lock_guard lock(g_stateMutex);
            const bool diffTrack = (!title.empty() &&
                                    (id != g_state.veluna.trackId || title != g_state.veluna.title));
            g_state.veluna.connected = true;
            g_state.veluna.trackId = id;
            g_state.veluna.title = title;
            g_state.veluna.artist = artist;
            g_state.veluna.album = album;
            g_state.veluna.repeatMode = repeatMode;
            g_state.veluna.accentHex = accentHex;
            g_state.veluna.artworkPath = artworkPath;
            g_state.veluna.durationMs = durMs;
            g_state.veluna.positionMs = posMs;
            g_state.veluna.positionTick64 = GetTickCount64();
            g_state.veluna.playing = playing;
            g_state.veluna.liked = liked;
            g_state.veluna.shuffle = shuffle;
            if (cachedArt) {
                g_state.veluna.artwork = cachedArt;
                g_state.veluna.lowDetailWash = cachedWash;
                g_state.veluna.artGeneration = cachedArt->generation;
            }
            if (diffTrack) {
                g_state.veluna.hasLyric = false;
                g_state.veluna.lyricCurrent.clear();
                g_state.veluna.lyricNext.clear();
            }

            if (IsActiveLocked(g_state)) {
                const bool mediaDiff = (!title.empty() && playing) &&
                    (title != g_state.media.title || artist != g_state.media.artist ||
                     (!g_state.media.playing && playing));
                g_state.media.available = true;
                g_state.media.playing = playing;
                g_state.media.title = title;
                g_state.media.artist = artist;
                g_state.media.albumTitle = album;
                g_state.media.sourceAppUserModelId = L"VelunaMusic";
                g_state.media.sourceName = L"VelunaMusic";
                g_state.media.sourceBadge = L"VM";
                if (g_state.veluna.avatarIcon) {
                    g_state.media.sourceIcon = g_state.veluna.avatarIcon;
                    g_state.media.sourceIconGeneration = g_state.veluna.avatarIcon->generation;
                }
                if (cachedArt) {
                    if (g_state.media.artGeneration != cachedArt->generation) {
                        g_state.media.artChangedAt = NowSeconds();
                    }
                    g_state.media.art = cachedArt;
                    g_state.media.lowDetailWash = cachedWash;
                    g_state.media.artGeneration = cachedArt->generation;
                }
                g_state.media.positionTicks = posMs * 10000LL;
                g_state.media.endTicks = durMs * 10000LL;
                g_state.media.lastUpdatedTicks = static_cast<int64_t>(GetTickCount64());
                if (mediaDiff) {
                    g_state.media.titleChangedAt = NowSeconds();
                    trackChanged = true;
                    g_idleTab = 0;
                }
            }
        }
        g_layoutDirty = true;
        if (trackChanged && s.mediaAutoExpand) {
            TriggerNudge();
        }
        return;
    }

    if (msgType == L"lyric_line") {
        std::wstring current, nextLine;
        int64_t startMs = 0, endMs = 0;
        bool synced = false;
        JsonGetString(line, "current", &current);
        JsonGetString(line, "next", &nextLine);
        JsonGetInt64(line, "line_start_ms", &startMs);
        JsonGetInt64(line, "line_end_ms", &endMs);
        JsonGetBool(line, "synced", &synced);

        std::lock_guard lock(g_stateMutex);
        g_state.veluna.hasLyric = !current.empty();
        g_state.veluna.lyricSynced = synced;
        g_state.veluna.lyricCurrent = current;
        g_state.veluna.lyricNext = nextLine;
        g_state.veluna.lyricStartMs = startMs;
        g_state.veluna.lyricEndMs = endMs;

        if (IsActiveLocked(g_state) && !current.empty()) {
            std::vector<LyricsLine> lines;
            if (startMs > 0) {
                lines.push_back(LyricsLine{0, L""});
            }
            lines.push_back(LyricsLine{startMs, current});
            if (!nextLine.empty()) {
                const int64_t nextTs = endMs > startMs ? endMs : (startMs + 4000);
                lines.push_back(LyricsLine{nextTs, nextLine});
            }
            LyricsSnapshot snap;
            snap.hasData = true;
            snap.synced = synced;
            snap.notFound = false;
            snap.fetching = false;
            snap.matchedTitle = g_state.veluna.title;
            snap.matchedArtist = g_state.veluna.artist;
            snap.lines = LyricsLines(std::move(lines));
            g_state.lyrics = std::move(snap);
            g_layoutDirty = true;
        }
        return;
    }

    if (msgType == L"queue_update") {
        std::string arrSlice;
        std::vector<VelunaQueueItem> parsedItems;
        if (JsonGetArraySlice(line, "items", &arrSlice)) {
            const std::vector<std::string> objs = SplitJsonObjectArray(arrSlice);
            for (const std::string& obj : objs) {
                if (parsedItems.size() >= 5) break;
                VelunaQueueItem item;
                int64_t idx = static_cast<int64_t>(parsedItems.size());
                JsonGetInt64(obj, "index", &idx);
                item.index = static_cast<int>(idx);
                JsonGetString(obj, "id", &item.id);
                JsonGetString(obj, "title", &item.title);
                JsonGetString(obj, "artist", &item.artist);
                if (!item.title.empty()) {
                    parsedItems.push_back(std::move(item));
                }
            }
        }
        {
            std::lock_guard lock(g_stateMutex);
            g_state.veluna.upNext = std::move(parsedItems);
        }
        g_layoutDirty = true;
        return;
    }

    if (msgType == L"window_state") {
        bool minimized = false;
        if (!JsonGetBool(line, "minimized", &minimized)) return;
        bool shouldHandoff = false;
        {
            std::lock_guard lock(g_stateMutex);
            const bool prevMin = g_state.veluna.minimized;
            g_state.veluna.minimized = minimized;
            if (!prevMin && minimized && IsActiveLocked(g_state)) {
                shouldHandoff = true;
            }
        }
        if (shouldHandoff) {
            g_skipTriggerNext.fetch_add(1);
            g_layoutDirty = true;
            TriggerNudge();
        }
        return;
    }

    if (msgType == L"crossfade_trigger") {
        int64_t dir = 1;
        JsonGetInt64(line, "direction", &dir);
        if (dir < 0) {
            g_skipTriggerPrev.fetch_add(1);
        } else {
            g_skipTriggerNext.fetch_add(1);
        }
        g_layoutDirty = true;
        return;
    }
}

void ClearDisconnectedState() {
    bool wasConnected = false;
    {
        std::lock_guard lock(g_stateMutex);
        wasConnected = g_state.veluna.connected;
        g_state.veluna = VelunaBridgeSnapshot{};
    }
    g_velunaQueueOpen.store(false, std::memory_order_relaxed);
    g_hoveredVelunaBtn.store(-1, std::memory_order_relaxed);
    g_hoveredVelunaQueueRow.store(-1, std::memory_order_relaxed);
    if (wasConnected) {
        if (g_mediaRefreshEvent) {
            SetEvent(g_mediaRefreshEvent);
        }
        g_layoutDirty = true;
    }
}

DWORD WINAPI ThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const Settings s = GetSettingsCopy();
        if (!s.velunaIntegration || !s.media) {
            ClearDisconnectedState();
            WaitForSingleObject(g_stopEvent, 1500);
            continue;
        }

        HANDLE pipe = CreateFileW(
            kPipeName,
            GENERIC_READ | GENERIC_WRITE,
            0,
            nullptr,
            OPEN_EXISTING,
            FILE_FLAG_OVERLAPPED | SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION,
            nullptr);
        if (pipe == INVALID_HANDLE_VALUE) {
            ClearDisconnectedState();
            WaitForSingleObject(g_stopEvent, 2000);
            continue;
        }
        if (!VerifyPipeServerProcess(pipe)) {
            CloseHandle(pipe);
            ClearDisconnectedState();
            WaitForSingleObject(g_stopEvent, 2000);
            continue;
        }

        {
            std::lock_guard lock(g_pipeMutex);
            ClosePipeHandleLocked();
            g_pipeHandle = pipe;
        }
        {
            std::lock_guard lock(g_stateMutex);
            g_state.veluna.connected = true;
        }

        HANDLE readEv = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        std::string buffer;
        buffer.reserve(4096);
        std::wstring cachedAvatarPath, cachedArtPath, cachedAccentHex;
        PixelsRef cachedAvatarIcon, cachedArt, cachedWash;
        char chunk[4096];

        while (readEv && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
            const Settings liveS = GetSettingsCopy();
            if (!liveS.velunaIntegration || !liveS.media) {
                break;
            }
            ResetEvent(readEv);
            OVERLAPPED ov{};
            ov.hEvent = readEv;
            DWORD bytesRead = 0;
            BOOL ok = ReadFile(pipe, chunk, sizeof(chunk), &bytesRead, &ov);
            if (!ok) {
                const DWORD err = GetLastError();
                if (err == ERROR_IO_PENDING) {
                    HANDLE waits[3] = {g_stopEvent, g_settingsChangedEvent, readEv};
                    const DWORD wr = WaitForMultipleObjects(3, waits, FALSE, INFINITE);
                    if (wr == WAIT_OBJECT_0 + 1) {
                        const Settings checkS = GetSettingsCopy();
                        if (!checkS.velunaIntegration || !checkS.media) {
                            CancelIoEx(pipe, &ov);
                            break;
                        }
                        HANDLE waits2[2] = {g_stopEvent, readEv};
                        const DWORD wr2 = WaitForMultipleObjects(2, waits2, FALSE, INFINITE);
                        if (wr2 != WAIT_OBJECT_0 + 1) {
                            CancelIoEx(pipe, &ov);
                            break;
                        }
                    } else if (wr != WAIT_OBJECT_0 + 2) {
                        CancelIoEx(pipe, &ov);
                        break;
                    }
                    if (!GetOverlappedResult(pipe, &ov, &bytesRead, FALSE)) {
                        break;
                    }
                } else {
                    break;
                }
            }
            if (bytesRead == 0) {
                break;
            }
            buffer.append(chunk, bytesRead);
            if (buffer.size() > kMaxLineBytes * 2) {
                buffer.clear();
                continue;
            }
            size_t nl = std::string::npos;
            while ((nl = buffer.find('\n')) != std::string::npos) {
                std::string line = buffer.substr(0, nl);
                buffer.erase(0, nl + 1);
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                if (!line.empty() && line.size() <= kMaxLineBytes) {
                    HandleMessage(line, cachedAvatarPath, cachedAvatarIcon,
                                  cachedArtPath, cachedArt, cachedWash, cachedAccentHex);
                }
            }
        }

        if (readEv) CloseHandle(readEv);
        {
            std::lock_guard lock(g_pipeMutex);
            ClosePipeHandleLocked();
        }
        ClearDisconnectedState();
        WaitForSingleObject(g_stopEvent, 1000);
    }

    if (SUCCEEDED(hrCo)) {
        CoUninitialize();
    }
    return 0;
}

}
DWORD WINAPI AudioThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {


        if (!g_audioCaptureNeeded.load(std::memory_order_relaxed)) {
            WaitForSingleObject(g_stopEvent, 250);
            continue;
        }

        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioClient> client;
        ComPtr<IAudioCaptureClient> capture;
        WAVEFORMATEX* mixFormat = nullptr;

        HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                      CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
        if (SUCCEEDED(hr)) {
            hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        }
        if (SUCCEEDED(hr)) {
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
            WaitForSingleObject(g_stopEvent, 2500);
            continue;
        }


        double lastPacketTime = NowSeconds();
        double nextWatchdogCheck = lastPacketTime + 1.0;

        while (WaitForSingleObject(g_stopEvent, 16) == WAIT_TIMEOUT) {
            if (!g_audioCaptureNeeded.load(std::memory_order_relaxed)) {
                break;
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

                lastPacketTime = NowSeconds();

                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    amplitude = std::max(amplitude, SampleAudioAmplitude(data, frames, mixFormat));
                    PushAudioChunks(data, frames, mixFormat);
                } else {
                    PushWaveformSample(0.0f);
                    DecayAndPublishSpectrum();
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
                    DecayAndPublishSpectrum();
                }
            } else {
                PushWaveformSample(0.0f);
                DecayAndPublishSpectrum();
            }


            const double now = NowSeconds();
            if (now >= nextWatchdogCheck) {
                nextWatchdogCheck = now + 1.0;
                bool mediaPlayingNow = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaPlayingNow = g_state.media.playing;
                }
                if (mediaPlayingNow && (now - lastPacketTime) > 5.0) {
                    Wh_Log(L"Audio loopback capture appears stalled while media is playing; reconnecting...");
                    break;
                }
            }
        }

        client->Stop();
        if (mixFormat) {
            CoTaskMemFree(mixFormat);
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

static PDH_HQUERY g_netQuery = NULL;
static PDH_HCOUNTER g_netUpCounter = NULL;
static PDH_HCOUNTER g_netDownCounter = NULL;

static void InitNetQuery() {
    if (g_netQuery == NULL) {
        if (PdhOpenQueryW(NULL, 0, &g_netQuery) == ERROR_SUCCESS) {
            PdhAddEnglishCounterW(g_netQuery, L"\\Network Interface(*)\\Bytes Sent/sec", 0, &g_netUpCounter);
            PdhAddEnglishCounterW(g_netQuery, L"\\Network Interface(*)\\Bytes Received/sec", 0, &g_netDownCounter);
            PdhCollectQueryData(g_netQuery);
        }
    }
}

static void GetNetworkUsage(float& outUpMbps, float& outDownMbps) {
    outUpMbps = 0.0f;
    outDownMbps = 0.0f;
    InitNetQuery();
    if (!g_netQuery || !g_netUpCounter || !g_netDownCounter) return;

    PdhCollectQueryData(g_netQuery);

    auto getSum = [](PDH_HCOUNTER counter) -> double {
        DWORD bufferSize = 0;
        DWORD itemCount = 0;
        PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, NULL);
        if (bufferSize > 0) {
            std::vector<BYTE> buffer(bufferSize);
            PDH_FMT_COUNTERVALUE_ITEM_W* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
            if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items) == ERROR_SUCCESS) {
                double total = 0;
                for (DWORD i = 0; i < itemCount; i++) {
                    if (items[i].szName) {
                        if (wcsstr(items[i].szName, L"Loopback") == nullptr) {
                            total += items[i].FmtValue.doubleValue;
                        }
                    }
                }
                return total;
            }
        }
        return 0.0;
    };


    outUpMbps = static_cast<float>(getSum(g_netUpCounter) * 8.0 / 1000000.0);
    outDownMbps = static_cast<float>(getSum(g_netDownCounter) * 8.0 / 1000000.0);
}


void ApplyVolumeReading(float level, bool muted, bool canSurface) {
    const int percent = ClampInt(static_cast<int>(level * 100.0f + 0.5f), 0, 100);

    bool flyoutEnabled = false;
    {
        std::lock_guard settingsLock(g_settingsMutex);
        flyoutEnabled = g_settings.volume;
    }

    bool surfaced = false;
    {
        std::lock_guard lock(g_stateMutex);
        const bool changed = percent != g_state.system.volumePercent ||
                             muted != g_state.system.volumeMuted;
        g_state.system.volumePercent = percent;
        g_state.system.volumeMuted = muted;
        g_state.muted = muted;

        if (canSurface && changed && flyoutEnabled) {
            surfaced = !g_state.volume.active;
            g_state.volume.active = true;
            g_state.volume.percent = percent;
            g_state.volume.muted = muted;
            g_state.volume.deviceName = L"System audio";
            g_state.volume.expiresAt = NowSeconds() + 1.8;
        }
    }


    if (surfaced) {
        TriggerNudge();
    }
}


class VolumeNotifyClient final : public IAudioEndpointVolumeCallback, public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG refs = InterlockedDecrement(&refs_);
        if (refs == 0) {
            delete this;
        }
        return refs;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) {
            return E_POINTER;
        }
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
        } else if (riid == __uuidof(IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
        } else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) override {
        if (data) {
            ApplyVolumeReading(data->fMasterVolume, data->bMuted != FALSE, true);
        }
        return S_OK;
    }


    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole) {
            g_volumeEndpointStale = true;
            if (HWND hwnd = g_hwnd) {
                PostMessageW(hwnd, WM_NULL, 0, 0);
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }

private:
    LONG refs_ = 1;
};


[[clang::no_destroy]] ComPtr<IMMDeviceEnumerator> g_volumeEnumerator;
[[clang::no_destroy]] ComPtr<IAudioEndpointVolume> g_endpointVolume;
VolumeNotifyClient* g_volumeNotifyClient = nullptr;


void UpdateDefaultOutputBluetoothFlag(IMMDevice* device) {

    static const PROPERTYKEY kPkeyEnumeratorName = {
        {0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 24};

    bool isBluetooth = false;
    bool readFailed = false;
    if (device) {
        readFailed = true;
        ComPtr<IPropertyStore> store;
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store)) && store) {
            PROPVARIANT value;
            PropVariantInit(&value);
            if (SUCCEEDED(store->GetValue(kPkeyEnumeratorName, &value))) {
                readFailed = false;
                isBluetooth = value.vt == VT_LPWSTR && value.pwszVal &&
                              _wcsnicmp(value.pwszVal, L"BTH", 3) == 0;
            }
            PropVariantClear(&value);
        }
    }

    if (readFailed) {
        static bool s_loggedReadFailure = false;
        if (!s_loggedReadFailure) {
            s_loggedReadFailure = true;
            Wh_Log(L"Lyrics sync: could not read the output's enumerator name; treating it as non-Bluetooth.");
        }
    }

    static bool s_logged = false;
    const bool changed = g_defaultOutputIsBluetooth.exchange(isBluetooth, std::memory_order_relaxed) != isBluetooth;
    if (changed || !s_logged) {
        s_logged = true;
        Wh_Log(L"Lyrics sync: default audio output is %s.", isBluetooth ? L"Bluetooth" : L"not Bluetooth");
    }
    if (changed) {
        g_layoutDirty = true;
    }
}

void BindVolumeEndpoint() {
    if (!g_volumeEndpointStale.exchange(false)) {
        return;
    }

    if (!g_volumeNotifyClient) {
        g_volumeNotifyClient = new VolumeNotifyClient();
    }
    if (!g_volumeEnumerator) {
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                    IID_PPV_ARGS(&g_volumeEnumerator)))) {
            g_volumeEnumerator.Reset();
            return;
        }
        g_volumeEnumerator->RegisterEndpointNotificationCallback(g_volumeNotifyClient);
    }

    if (g_endpointVolume) {
        g_endpointVolume->UnregisterControlChangeNotify(g_volumeNotifyClient);
        g_endpointVolume.Reset();
    }

    ComPtr<IMMDevice> device;
    HRESULT hr = g_volumeEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    UpdateDefaultOutputBluetoothFlag(SUCCEEDED(hr) ? device.Get() : nullptr);
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(g_endpointVolume.GetAddressOf()));
    }
    if (SUCCEEDED(hr)) {
        hr = g_endpointVolume->RegisterControlChangeNotify(g_volumeNotifyClient);
    }

    float level = 0.0f;
    BOOL muted = FALSE;
    if (SUCCEEDED(hr) && SUCCEEDED(g_endpointVolume->GetMasterVolumeLevelScalar(&level)) &&
        SUCCEEDED(g_endpointVolume->GetMute(&muted))) {

        ApplyVolumeReading(level, muted != FALSE, false);
    } else if (g_endpointVolume) {
        g_endpointVolume->UnregisterControlChangeNotify(g_volumeNotifyClient);
        g_endpointVolume.Reset();
    }
}

void UnbindVolumeEndpoint() {
    if (g_volumeNotifyClient) {
        if (g_endpointVolume) {
            g_endpointVolume->UnregisterControlChangeNotify(g_volumeNotifyClient);
        }
        if (g_volumeEnumerator) {
            g_volumeEnumerator->UnregisterEndpointNotificationCallback(g_volumeNotifyClient);
        }
    }
    g_endpointVolume.Reset();
    g_volumeEnumerator.Reset();
    if (g_volumeNotifyClient) {
        g_volumeNotifyClient->Release();
        g_volumeNotifyClient = nullptr;
    }
    g_volumeEndpointStale = true;
}

void UpdateSystemSnapshot(bool includeGpuStats, bool includeNetStats) {
    SystemSnapshot next;
    {
        std::lock_guard lock(g_stateMutex);
        next = g_state.system;
        next.charging = g_state.system.charging;
    }


    if (includeGpuStats) {
        next.gpuPercent = GetGpuUsage();
    }
    if (includeNetStats) {
        GetNetworkUsage(next.netUpMbps, next.netDownMbps);
    }

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        next.memoryPercent = static_cast<int>(memory.dwMemoryLoad);
        next.memoryTotalGB = static_cast<float>(memory.ullTotalPhys) / (1024.0f * 1024.0f * 1024.0f);
        next.memoryUsedGB = next.memoryTotalGB - static_cast<float>(memory.ullAvailPhys) / (1024.0f * 1024.0f * 1024.0f);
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

    std::lock_guard lock(g_stateMutex);

    next.volumePercent = g_state.system.volumePercent;
    next.volumeMuted = g_state.system.volumeMuted;
    g_state.system = next;
    g_state.muted = next.volumeMuted;
}


int ReadPanelBrightness(bool onAc) {
    constexpr DWORD kIoctlQueryDisplayBrightness = 0x230498;
    struct DisplayBrightness {
        UCHAR policy;
        UCHAR acBrightness;
        UCHAR dcBrightness;
    };

    static double s_retryAt = 0.0;
    const double now = NowSeconds();
    if (now < s_retryAt) {
        return -1;
    }

    HANDLE lcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                             nullptr, OPEN_EXISTING, 0, nullptr);
    if (lcd == INVALID_HANDLE_VALUE) {
        lcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                          OPEN_EXISTING, 0, nullptr);
    }
    if (lcd == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Brightness: cannot open the LCD device (error %lu), retrying in 30s", GetLastError());
        s_retryAt = now + 30.0;
        return -1;
    }

    DisplayBrightness db = {};
    DWORD returned = 0;
    const bool ok = DeviceIoControl(lcd, kIoctlQueryDisplayBrightness, nullptr, 0, &db, sizeof(db),
                                    &returned, nullptr) && returned >= sizeof(db);
    const DWORD error = ok ? 0 : GetLastError();
    CloseHandle(lcd);
    if (!ok) {
        Wh_Log(L"Brightness: query failed (error %lu, %lu bytes), retrying in 30s", error, returned);
        s_retryAt = now + 30.0;
        return -1;
    }

    static bool s_loggedFirst = false;
    if (!s_loggedFirst) {
        s_loggedFirst = true;
        Wh_Log(L"Brightness: policy=%d ac=%d dc=%d", db.policy, db.acBrightness, db.dcBrightness);
    }


    const bool hasAc = (db.policy & 1) != 0;
    const bool hasDc = (db.policy & 2) != 0;
    int level = onAc ? db.acBrightness : db.dcBrightness;
    if (onAc && !hasAc && hasDc) {
        level = db.dcBrightness;
    } else if (!onAc && !hasDc && hasAc) {
        level = db.acBrightness;
    }
    return ClampInt(level, 0, 100);
}

void UpdateBrightnessSnapshot() {
    SYSTEM_POWER_STATUS power = {};
    GetSystemPowerStatus(&power);
    const int level = ReadPanelBrightness(power.ACLineStatus != 0);
    if (level < 0) {
        return;
    }

    std::lock_guard lock(g_stateMutex);


    const bool changed = g_brightnessInitialized && level != g_lastBrightness &&
                         power.ACLineStatus == g_brightnessPowerSource;
    if (changed && g_settings.brightness) {
        g_state.brightness.active = true;
        g_state.brightness.percent = level;
        g_state.brightness.expiresAt = NowSeconds() + 1.8;
        TriggerNudge();
    }
    g_lastBrightness = level;
    g_brightnessPowerSource = power.ACLineStatus;
    g_brightnessInitialized = true;
}


std::wstring CleanActiveAppName(const std::wstring& raw) {
    std::wstring name;
    size_t hashPos = raw.rfind(L'#');
    if (hashPos != std::wstring::npos) {
        name = raw.substr(hashPos + 1);
        if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) {
            name.resize(name.size() - 4);
        }
    } else {
        size_t underPos = raw.find(L'_');
        name = (underPos != std::wstring::npos) ? raw.substr(0, underPos) : raw;
        if (name.rfind(L"Microsoft.", 0) == 0) name = name.substr(10);
        if (name.rfind(L"Windows.", 0) == 0) name = name.substr(8);
        else if (name.rfind(L"Windows", 0) == 0 && name.size() > 7) name = name.substr(7);
    }
    std::wstring lower = ToLowerCopy(name);
    if (lower == L"msedge") return L"Microsoft Edge";
    if (lower == L"chrome") return L"Google Chrome";
    if (lower == L"brave") return L"Brave";
    if (lower == L"firefox") return L"Firefox";
    if (lower == L"discord") return L"Discord";
    if (lower == L"zoom") return L"Zoom";
    if (lower == L"obs64" || lower == L"obs32" || lower == L"obs") return L"OBS Studio";
    if (lower == L"teams") return L"Microsoft Teams";
    if (lower == L"skype") return L"Skype";
    if (lower == L"audacity") return L"Audacity";
    if (lower == L"fl64" || lower == L"fl") return L"FL Studio";
    if (lower == L"ciscocollabhost") return L"Webex";
    return name;
}


bool ReadRegQword(HKEY key, const wchar_t* name, uint64_t* out) {
    DWORD type = 0;
    uint64_t value = 0;
    DWORD dataSize = sizeof(value);
    if (RegQueryValueExW(key, name, nullptr, &type,
                         reinterpret_cast<LPBYTE>(&value), &dataSize) != ERROR_SUCCESS) {
        return false;
    }
    if (type != REG_QWORD || dataSize != sizeof(value)) {
        return false;
    }
    *out = value;
    return true;
}


bool ConsentStoreEntryInUse(HKEY key) {
    uint64_t stopTime = 0;
    if (!ReadRegQword(key, L"LastUsedTimeStop", &stopTime) || stopTime != 0) {
        return false;
    }

    uint64_t startTime = 0;
    if (ReadRegQword(key, L"LastUsedTimeStart", &startTime)) {
        return startTime != 0;
    }


    static std::atomic<bool> loggedMissingStart{false};
    if (!loggedMissingStart.exchange(true)) {
        Wh_Log(L"Privacy indicator: a ConsentStore entry has LastUsedTimeStop=0 but no "
               L"readable REG_QWORD LastUsedTimeStart; treating it as not in use.");
    }
    return false;
}

bool IsDeviceActiveViaRegistry(const wchar_t* capability, std::wstring* outAppName = nullptr) {
    bool isActive = false;
    std::wstring basePath = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\";
    basePath += capability;

    auto CheckSubkeys = [&](HKEY hKeyParent) -> bool {
        constexpr REGSAM kSam = KEY_READ | KEY_WOW64_64KEY;
        DWORD index = 0;
        wchar_t subKeyName[256];
        DWORD nameLen = ARRAYSIZE(subKeyName);
        while (RegEnumKeyExW(hKeyParent, index, subKeyName, &nameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
            HKEY hSub;
            if (RegOpenKeyExW(hKeyParent, subKeyName, 0, kSam, &hSub) == ERROR_SUCCESS) {
                if (_wcsicmp(subKeyName, L"NonPackaged") == 0) {
                    DWORD npIndex = 0;
                    wchar_t npSubKeyName[256];
                    DWORD npNameLen = ARRAYSIZE(npSubKeyName);
                    while (RegEnumKeyExW(hSub, npIndex, npSubKeyName, &npNameLen, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
                        HKEY hNpSub;
                        if (RegOpenKeyExW(hSub, npSubKeyName, 0, kSam, &hNpSub) == ERROR_SUCCESS) {
                            if (ConsentStoreEntryInUse(hNpSub)) {
                                if (outAppName && outAppName->empty()) {
                                    *outAppName = CleanActiveAppName(npSubKeyName);
                                }
                                RegCloseKey(hNpSub);
                                RegCloseKey(hSub);
                                return true;
                            }
                            RegCloseKey(hNpSub);
                        }
                        npIndex++;
                        npNameLen = ARRAYSIZE(npSubKeyName);
                    }
                } else {
                    if (ConsentStoreEntryInUse(hSub)) {
                        if (outAppName && outAppName->empty()) {
                            *outAppName = CleanActiveAppName(subKeyName);
                        }
                        RegCloseKey(hSub);
                        return true;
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
    if (RegOpenKeyExW(HKEY_CURRENT_USER, basePath.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS) {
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

bool IsMicrophoneActive(std::wstring* outAppName = nullptr) {
    return IsDeviceActiveViaRegistry(L"microphone", outAppName);
}

bool IsCameraActive(std::wstring* outAppName = nullptr) {
    return IsDeviceActiveViaRegistry(L"webcam", outAppName);
}

void UpdateProgressSnapshot() {
    const int progress = Wh_GetIntValue(L"ProgressPercent", -1);
    std::lock_guard lock(g_stateMutex);
    g_state.progress.active = progress >= 0 && progress <= 100;
    g_state.progress.percent = ClampInt(progress, 0, 100);
}

void UpdatePrivacyIndicators() {
    std::wstring micApp;
    std::wstring camApp;
    const bool mic = (g_settings.privacyDots && g_settings.privacyDotsMic) ? IsMicrophoneActive(&micApp) : false;
    const bool cam = (g_settings.privacyDots && g_settings.privacyDotsCam) ? IsCameraActive(&camApp) : false;
    std::lock_guard lock(g_stateMutex);
    g_state.system.micActive = mic;
    g_state.system.cameraActive = cam;
    g_state.system.micApp = micApp;
    g_state.system.cameraApp = camApp;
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


bool ReadClipboardImagePixels(HWND hwnd, BitmapPixels* outPixels, UINT maxDim) {
    if (!outPixels || !OpenClipboard(hwnd)) {
        return false;
    }

    HBITMAP sourceBitmap = static_cast<HBITMAP>(GetClipboardData(CF_BITMAP));
    if (!sourceBitmap) {
        CloseClipboard();
        return false;
    }

    BITMAP bm = {};
    if (!GetObject(sourceBitmap, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        CloseClipboard();
        return false;
    }

    UINT srcW = static_cast<UINT>(bm.bmWidth);
    UINT srcH = static_cast<UINT>(bm.bmHeight);
    UINT dstW = srcW;
    UINT dstH = srcH;
    if (srcW > maxDim || srcH > maxDim) {
        const float scale = static_cast<float>(maxDim) / static_cast<float>(std::max(srcW, srcH));
        dstW = std::max<UINT>(1, static_cast<UINT>(srcW * scale));
        dstH = std::max<UINT>(1, static_cast<UINT>(srcH * scale));
    }

    HDC screen = GetDC(nullptr);
    HDC srcDc = CreateCompatibleDC(screen);
    HDC dstDc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);
    if (!srcDc || !dstDc) {
        if (srcDc) DeleteDC(srcDc);
        if (dstDc) DeleteDC(dstDc);
        CloseClipboard();
        return false;
    }


    HGDIOBJ oldSrc = SelectObject(srcDc, sourceBitmap);

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = static_cast<LONG>(dstW);
    bi.bmiHeader.biHeight = -static_cast<LONG>(dstH);
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(dstDc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) {
        SelectObject(srcDc, oldSrc);
        DeleteDC(srcDc);
        DeleteDC(dstDc);
        CloseClipboard();
        return false;
    }

    HGDIOBJ oldDst = SelectObject(dstDc, dib);
    SetStretchBltMode(dstDc, HALFTONE);
    SetBrushOrgEx(dstDc, 0, 0, nullptr);
    StretchBlt(dstDc, 0, 0, static_cast<int>(dstW), static_cast<int>(dstH),
               srcDc, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);

    BitmapPixels pixels;
    pixels.width = dstW;
    pixels.height = dstH;
    pixels.bgra.resize(static_cast<size_t>(dstW) * dstH * 4);
    memcpy(pixels.bgra.data(), bits, pixels.bgra.size());


    for (size_t i = 3; i < pixels.bgra.size(); i += 4) {
        pixels.bgra[i] = 255;
    }

    pixels.generation = ++g_artGenerationCounter;
    *outPixels = std::move(pixels);

    SelectObject(dstDc, oldDst);
    DeleteObject(dib);
    SelectObject(srcDc, oldSrc);
    DeleteDC(srcDc);
    DeleteDC(dstDc);
    CloseClipboard();
    return true;
}

bool IsLikelyToastWindow(HWND hwnd, const wchar_t* className, const wchar_t* title) {
    if (hwnd == g_hwnd || !hwnd) {
        return false;
    }

    if (GetWindow(hwnd, GW_OWNER)) {
        return false;
    }

    std::wstring image;
    if (ProcessImageNameForWindow(hwnd, &image)) {
        const std::wstring base = ToLowerCopy(BaseNameFromPath(image));
        if (base == L"powershell.exe" || base == L"pwsh.exe" || base == L"conhost.exe" || base == L"cmd.exe") {
            return false;
        }
    }

    const std::wstring cls = ToLowerCopy(className ? className : L"");
    const std::wstring text = ToLowerCopy(title ? title : L"");


    if (cls.find(L"notification") != std::wstring::npos ||
        cls.find(L"toast") != std::wstring::npos ||
        cls.find(L"windows.ui.notifications") != std::wstring::npos) {
        return true;
    }


    if (cls.find(L"xaml_windowedpopupclass") != std::wstring::npos ||
        cls.find(L"windows.ui.core.corewindow") != std::wstring::npos) {

        std::wstring image;
        if (ProcessImageNameForWindow(hwnd, &image)) {
            const std::wstring base = ToLowerCopy(BaseNameFromPath(image));
            if (base == L"explorer.exe" || base == L"sihost.exe" || base == L"shellexperiencehost.exe") {

                if (text != L"start" && text != L"action center" && text != L"search" && text != L"task view") {
                    return true;
                }
            }
        }
    }

    return false;
}

void CaptureShellNotification(HWND hwnd) {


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


    std::thread([hwnd]() {
        try {
            Sleep(400);
            if (!IsWindow(hwnd)) return;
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
                                PixelsRef resolvedIcon;
                                if (!appName.empty() && appName != L"Notification") {
                                    resolvedIcon = FindAppIconByName(appName, 64);
                                }
                                std::lock_guard lock(g_stateMutex);
                                if (g_state.notification.active) {
                                    if (!appName.empty()) {
                                        g_state.notification.app = appName;
                                        if (resolvedIcon) {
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
        } catch (...) {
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
    } else {
        BitmapPixels imagePixels;
        if (ReadClipboardImagePixels(hwnd, &imagePixels, kClipboardImageThumbMaxDim)) {
            clip.text = L"Image copied";
            clip.image = true;
            clip.active = true;
            clip.imagePreview = PixelsRef(std::move(imagePixels));
        }
    }

    if (clip.active) {
        {
            std::lock_guard lock(g_stateMutex);
            g_state.clipboard = std::move(clip);
        }
    }
}


enum class LookupRowKind { Typed, Clipboard, Recent };

struct LookupRow {
    LookupRowKind kind = LookupRowKind::Recent;
    std::wstring query;
    std::wstring label;
    std::wstring detail;
};

std::wstring LookupTypedQuery(const LookupUiState& ui) {
    const size_t a = ui.text.find_first_not_of(L" \t");
    if (a == std::wstring::npos) {
        return std::wstring();
    }
    const size_t b = ui.text.find_last_not_of(L" \t");
    return ui.text.substr(a, b - a + 1);
}

std::vector<LookupRow> BuildLookupRows(const std::vector<LookupRecent>& recents,
                                       const LookupUiState& ui) {
    std::vector<LookupRow> rows;
    const size_t cap = static_cast<size_t>(LookupLayout::kMaxRows);
    const std::wstring typed = LookupTypedQuery(ui);

    if (typed.empty()) {
        const std::wstring clipKey = ToLowerCopy(ui.clipboardQuery);
        if (!ui.clipboardQuery.empty()) {
            rows.push_back({LookupRowKind::Clipboard, ui.clipboardQuery, ui.clipboardQuery,
                            Loc(L"Clipboard")});
        }
        for (const LookupRecent& r : recents) {
            if (rows.size() >= cap) break;
            if (!clipKey.empty() && ToLowerCopy(r.query) == clipKey) continue;
            rows.push_back({LookupRowKind::Recent, r.query,
                            r.title.empty() ? r.query : r.title, r.detail});
        }
        return rows;
    }

    rows.push_back({LookupRowKind::Typed, typed, typed, std::wstring()});
    const std::wstring needle = ToLowerCopy(typed);
    for (const LookupRecent& r : recents) {
        if (rows.size() >= cap) break;
        const std::wstring q = ToLowerCopy(r.query);
        if (q == needle) continue;
        if (q.find(needle) == std::wstring::npos &&
            ToLowerCopy(r.title).find(needle) == std::wstring::npos) {
            continue;
        }
        rows.push_back({LookupRowKind::Recent, r.query,
                        r.title.empty() ? r.query : r.title, r.detail});
    }
    return rows;
}


inline bool LookupHasHeader(const LookupUiState& ui, const std::vector<LookupRow>& rows) {
    return !rows.empty() && LookupTypedQuery(ui).empty();
}

inline bool LookupHasRecentRows(const std::vector<LookupRow>& rows) {
    return std::any_of(rows.begin(), rows.end(),
                       [](const LookupRow& r) { return r.kind == LookupRowKind::Recent; });
}

inline bool LookupCaretVisible(double now, double resetAt) {
    return std::fmod(std::max(0.0, now - resetAt), LookupLayout::kCaretPeriod) <
           LookupLayout::kCaretOn;
}

inline bool LookupFieldHitTest(const MediaContentPoint& pt) {
    return pt.valid && pt.x >= LookupLayout::kPadX && pt.x <= pt.width - LookupLayout::kPadX &&
           pt.y >= LookupLayout::kFieldTop &&
           pt.y <= LookupLayout::kFieldTop + LookupLayout::kFieldH;
}

inline bool LookupClearHitTest(const MediaContentPoint& pt) {
    return pt.valid && pt.x >= pt.width - LookupLayout::kPadX - 64.0f &&
           pt.x <= pt.width - LookupLayout::kPadX &&
           pt.y >= LookupLayout::kBelowField - 3.0f &&
           pt.y <= LookupLayout::kBelowField + LookupLayout::kSectionH + 3.0f;
}

int LookupRowAtContentPoint(const MediaContentPoint& pt, int rowCount, bool header) {
    if (!pt.valid || rowCount <= 0) return -1;
    if (pt.x < LookupLayout::kPadX || pt.x > pt.width - LookupLayout::kPadX) return -1;
    const float y = pt.y - LookupLayout::RowsTop(header);
    if (y < 0.0f) return -1;
    const float stride = LookupLayout::kRowH + LookupLayout::kRowGap;
    const int index = static_cast<int>(y / stride);
    if (index >= rowCount) return -1;
    if (y - static_cast<float>(index) * stride > LookupLayout::kRowH) return -1;
    return index;
}


constexpr wchar_t kLookupUserAgent[] =
    L"HaloIsland/" WH_MOD_VERSION L" (https://github.com/siloneedsleep) QuickLookup";


std::atomic<uint64_t> g_lookupRequestSeq{0};
bool g_lookupHotkeyRegistered = false;

namespace QuickLookup {

constexpr double kPanelIdleSeconds = 25.0;
constexpr double kResultSeconds = kPanelIdleSeconds;
constexpr double kMessageSeconds = kPanelIdleSeconds;
constexpr size_t kRecentCapacity = 12;
constexpr double kLoadingTimeoutSeconds = 30.0;
constexpr size_t kMaxQueryChars = 80;
constexpr size_t kMaxBodyChars = 360;
constexpr size_t kMaxExtractSentences = 3;
constexpr size_t kMaxExtractChars = 320;
constexpr size_t kCacheCapacity = 40;

struct Result {
    std::wstring title;
    std::wstring subtitle;
    std::wstring body;
    std::wstring example;
    std::wstring source;
};


enum class Outcome { Found, NotFound, Failed };


std::wstring CollapseWhitespace(const std::wstring& in, size_t maxChars = std::wstring::npos) {
    std::wstring out;
    bool pendingSpace = false;
    for (wchar_t ch : in) {
        if (iswspace(ch) || ch == 0x00A0 || ch == L'\0') {
            pendingSpace = !out.empty();
            continue;
        }
        if (pendingSpace) {
            out.push_back(L' ');
            pendingSpace = false;
        }
        out.push_back(ch);
        if (out.size() > maxChars) {
            break;
        }
    }
    return out;
}

bool IsEdgePunct(wchar_t c) {
    return c != 0 && wcschr(L".,;:!?\"'()[]{}<>\u201c\u201d\u2018\u2019\u00ab\u00bb", c) != nullptr;
}


std::wstring NormalizeQuery(const std::wstring& raw) {
    std::wstring text = CollapseWhitespace(raw, kMaxQueryChars);
    if (text.size() > kMaxQueryChars) {
        return text;
    }

    while (!text.empty() && (IsEdgePunct(text.front()) || text.front() == L' ')) {
        text.erase(text.begin());
    }
    while (!text.empty() && (IsEdgePunct(text.back()) || text.back() == L' ')) {
        text.pop_back();
    }
    return text;
}


std::wstring ClipToChars(std::wstring text, size_t maxChars) {
    if (text.size() <= maxChars) {
        return text;
    }
    text.resize(maxChars);
    const size_t space = text.find_last_of(L' ');
    if (space != std::wstring::npos && space > maxChars / 2) {
        text.resize(space);
    }
    while (!text.empty() && (iswspace(text.back()) || text.back() == L',' ||
                             text.back() == L';' || text.back() == L':' || text.back() == L'-')) {
        text.pop_back();
    }
    if (!text.empty() && IS_HIGH_SURROGATE(text.back())) {
        text.pop_back();
    }
    text += L"\u2026";
    return text;
}

std::wstring TitleCase(std::wstring text) {
    bool wordStart = true;
    for (wchar_t& c : text) {
        if (c == L' ') {
            wordStart = true;
        } else {
            if (wordStart) {
                c = static_cast<wchar_t>(towupper(c));
            }
            wordStart = false;
        }
    }
    return text;
}

bool IsSentenceCloser(wchar_t c) {
    return c == L'"' || c == L'\'' || c == L')' || c == L'\u201d' || c == L'\u2019';
}


bool IsSentenceEnd(const std::wstring& t, size_t i) {
    const wchar_t c = t[i];
    if (c != L'.' && c != L'!' && c != L'?') {
        return false;
    }
    size_t j = i + 1;
    while (j < t.size() && IsSentenceCloser(t[j])) {
        ++j;
    }
    if (j >= t.size()) {
        return true;
    }
    if (!iswspace(t[j])) {
        return false;
    }
    while (j < t.size() && iswspace(t[j])) {
        ++j;
    }
    if (j >= t.size()) {
        return true;
    }
    if (!(iswupper(t[j]) || iswdigit(t[j]) || t[j] == L'"' || t[j] == L'\u201c' || t[j] == L'(')) {
        return false;
    }
    if (c != L'.') {
        return true;
    }

    size_t s = i;
    while (s > 0 && iswalpha(t[s - 1])) {
        --s;
    }
    const std::wstring word = ToLowerCopy(t.substr(s, i - s));
    if (word.size() == 1) {
        return false;
    }
    static const wchar_t* const kAbbrev[] = {
        L"mr", L"mrs", L"ms", L"dr", L"prof", L"st", L"jr", L"sr", L"vs", L"inc", L"ltd",
        L"co", L"no", L"ca", L"approx", L"mt", L"gen", L"col", L"lt", L"sgt", L"rev", L"fig", L"vol"};
    for (const wchar_t* abbrev : kAbbrev) {
        if (word == abbrev) {
            return false;
        }
    }
    return true;
}


std::wstring FirstSentences(const std::wstring& text, size_t maxSentences, size_t maxChars) {
    size_t sentences = 0;
    size_t acceptedEnd = 0;
    for (size_t i = 0; i < text.size() && sentences < maxSentences; ++i) {
        if (!IsSentenceEnd(text, i)) {
            continue;
        }
        size_t end = i + 1;
        while (end < text.size() && IsSentenceCloser(text[end])) {
            ++end;
        }
        if (sentences > 0 && end > maxChars) {
            break;
        }
        acceptedEnd = end;
        ++sentences;
        i = end - 1;
    }
    if (acceptedEnd == 0) {
        acceptedEnd = text.size();
    }
    std::wstring out = text.substr(0, acceptedEnd);
    while (!out.empty() && iswspace(out.back())) {
        out.pop_back();
    }
    return ClipToChars(out, maxChars);
}


std::string BalancedObjectAt(const std::string& json, size_t open) {
    int depth = 0;
    bool inString = false;
    bool escaped = false;
    for (size_t i = open; i < json.size(); ++i) {
        const char c = json[i];
        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                inString = false;
            }
            continue;
        }
        if (c == '"') {
            inString = true;
        } else if (c == '{') {
            ++depth;
        } else if (c == '}') {
            if (--depth == 0) {
                return json.substr(open, i - open + 1);
            }
        }
    }
    return std::string();
}


struct CacheEntry {
    std::wstring key;
    bool found = false;
    Result result;
};

std::mutex g_cacheMutex;

std::vector<CacheEntry>& Cache() {
    static std::vector<CacheEntry> cache;
    return cache;
}

bool CacheLookup(const std::wstring& key, bool* found, Result* out) {
    std::lock_guard lock(g_cacheMutex);
    auto& cache = Cache();
    for (size_t i = cache.size(); i-- > 0;) {
        if (cache[i].key == key) {
            *found = cache[i].found;
            *out = cache[i].result;
            std::rotate(cache.begin() + static_cast<std::ptrdiff_t>(i),
                        cache.begin() + static_cast<std::ptrdiff_t>(i) + 1, cache.end());
            return true;
        }
    }
    return false;
}

void CacheStore(const std::wstring& key, bool found, const Result& result) {
    std::lock_guard lock(g_cacheMutex);
    auto& cache = Cache();
    cache.erase(std::remove_if(cache.begin(), cache.end(),
                               [&](const CacheEntry& e) { return e.key == key; }),
                cache.end());
    CacheEntry entry;
    entry.key = key;
    entry.found = found;
    entry.result = result;
    cache.push_back(std::move(entry));
    while (cache.size() > kCacheCapacity) {
        cache.erase(cache.begin());
    }
}


Outcome LookupDictionary(const std::wstring& word, Result* out) {
    const std::wstring path =
        L"/api/v2/entries/en/" + AsciiToWide(UrlEncodeComponent(ToLowerCopy(word)));
    const HttpResult res = HttpGetEx(L"api.dictionaryapi.dev", path.c_str(), true, kLookupUserAgent);
    if (!res.IsDefinitive()) {
        return Outcome::Failed;
    }
    if (res.status != 200) {
        return Outcome::NotFound;
    }

    const std::vector<std::string> entries = SplitJsonObjectArray(res.body);
    if (entries.empty()) {
        return Outcome::NotFound;
    }
    const std::string& entry = entries.front();

    std::string wordRaw, phoneticRaw;
    ExtractJsonStringField(entry, "word", &wordRaw);
    if (!ExtractJsonStringField(entry, "phonetic", &phoneticRaw) || phoneticRaw.empty()) {
        phoneticRaw.clear();
        ExtractJsonStringField(entry, "text", &phoneticRaw);
    }


    const size_t meaningsPos = entry.find("\"meanings\":[");
    if (meaningsPos == std::string::npos) {
        return Outcome::NotFound;
    }
    std::string posRaw;
    const size_t posKey = entry.find("\"partOfSpeech\":\"", meaningsPos);
    if (posKey != std::string::npos) {
        ExtractJsonStringField(entry.substr(posKey), "partOfSpeech", &posRaw);
    }
    const size_t defKey =
        entry.find("\"definition\":\"", posKey != std::string::npos ? posKey : meaningsPos);
    if (defKey == std::string::npos) {
        return Outcome::NotFound;
    }


    const size_t defOpen = entry.rfind('{', defKey);
    const std::string defObject = defOpen != std::string::npos ? BalancedObjectAt(entry, defOpen)
                                                               : entry.substr(defKey);
    std::string defRaw, exampleRaw;
    ExtractJsonStringField(defObject, "definition", &defRaw);
    ExtractJsonStringField(defObject, "example", &exampleRaw);

    const std::wstring definition = CollapseWhitespace(JsonStringUnescape(defRaw));
    if (definition.empty()) {
        return Outcome::NotFound;
    }

    Result r;
    r.title = CollapseWhitespace(JsonStringUnescape(wordRaw));
    if (r.title.empty()) {
        r.title = word;
    }
    r.subtitle = CollapseWhitespace(JsonStringUnescape(phoneticRaw));
    const std::wstring pos = CollapseWhitespace(JsonStringUnescape(posRaw));
    if (!pos.empty()) {
        if (!r.subtitle.empty()) {
            r.subtitle += L"  \u00b7  ";
        }
        r.subtitle += pos;
    }
    r.body = ClipToChars(definition, kMaxBodyChars);
    const std::wstring example = CollapseWhitespace(JsonStringUnescape(exampleRaw));
    if (!example.empty()) {
        r.example = L"\u201c" + ClipToChars(example, 200) + L"\u201d";
    }
    r.source = L"Dictionary";
    *out = std::move(r);
    return Outcome::Found;
}


Outcome LookupWikipedia(const std::wstring& query, Result* out) {
    const std::wstring candidates[2] = {query, TitleCase(query)};
    Outcome outcome = Outcome::NotFound;

    for (int i = 0; i < 2; ++i) {
        if (i == 1 && candidates[1] == candidates[0]) {
            break;
        }
        std::wstring title = candidates[i];
        std::replace(title.begin(), title.end(), L' ', L'_');
        const std::wstring path =
            L"/api/rest_v1/page/summary/" + AsciiToWide(UrlEncodeComponent(title));

        const HttpResult res = HttpGetEx(L"en.wikipedia.org", path.c_str(), true, kLookupUserAgent);
        if (!res.IsDefinitive()) {
            return Outcome::Failed;
        }
        if (res.status != 200) {
            continue;
        }

        std::string extractRaw, titleRaw, descRaw;
        if (!ExtractJsonStringField(res.body, "extract", &extractRaw) || extractRaw.empty()) {
            continue;
        }
        ExtractJsonStringField(res.body, "title", &titleRaw);
        ExtractJsonStringField(res.body, "description", &descRaw);

        const std::wstring extract = CollapseWhitespace(JsonStringUnescape(extractRaw));
        if (extract.empty()) {
            continue;
        }

        Result r;
        r.title = CollapseWhitespace(JsonStringUnescape(titleRaw));
        if (r.title.empty()) {
            r.title = query;
        }
        r.subtitle = CollapseWhitespace(JsonStringUnescape(descRaw));
        r.body = FirstSentences(extract, kMaxExtractSentences, kMaxExtractChars);
        r.source = L"Wikipedia";
        *out = std::move(r);
        return Outcome::Found;
    }
    return outcome;
}


std::wstring StripHtml(const std::wstring& in) {
    std::wstring noTags;
    noTags.reserve(in.size());
    bool inTag = false;
    for (wchar_t c : in) {
        if (c == L'<') {
            inTag = true;
            continue;
        }
        if (c == L'>' && inTag) {
            inTag = false;
            continue;
        }
        if (!inTag) {
            noTags.push_back(c);
        }
    }

    std::wstring decoded;
    decoded.reserve(noTags.size());
    for (size_t i = 0; i < noTags.size(); ++i) {
        if (noTags[i] == L'&') {
            const size_t semi = noTags.find(L';', i);
            if (semi != std::wstring::npos && semi - i <= 9) {
                const std::wstring ent = noTags.substr(i + 1, semi - i - 1);
                wchar_t rep = 0;
                if (ent == L"amp") rep = L'&';
                else if (ent == L"lt") rep = L'<';
                else if (ent == L"gt") rep = L'>';
                else if (ent == L"quot") rep = L'"';
                else if (ent == L"apos") rep = L'\'';
                else if (ent == L"nbsp") rep = L' ';
                else if (ent.size() > 1 && ent[0] == L'#') {
                    const unsigned long code =
                        (ent[1] == L'x' || ent[1] == L'X')
                            ? wcstoul(ent.c_str() + 2, nullptr, 16)
                            : wcstoul(ent.c_str() + 1, nullptr, 10);
                    if (code > 0 && code < 0x10000 && !(code >= 0xD800 && code <= 0xDFFF)) {
                        rep = static_cast<wchar_t>(code);
                    }
                }
                if (rep) {
                    decoded.push_back(rep);
                    i = semi;
                    continue;
                }
            }
        }
        decoded.push_back(noTags[i]);
    }
    return CollapseWhitespace(decoded);
}


bool ParseWiktionaryEnglish(const std::string& body, const std::wstring& title, Result* out) {
    const size_t enKey = body.find("\"en\":[");
    if (enKey == std::string::npos) {
        return false;
    }

    auto skipSeparators = [](const std::string& s, size_t p) {
        while (p < s.size() && (s[p] == ' ' || s[p] == ',' || s[p] == '\n' ||
                                s[p] == '\r' || s[p] == '\t')) {
            ++p;
        }
        return p;
    };

    std::vector<std::wstring> partsOfSpeech;
    std::vector<std::wstring> definitions;
    std::wstring example;

    size_t p = enKey + 6;
    while (p < body.size()) {
        p = skipSeparators(body, p);
        if (p >= body.size() || body[p] != '{') {
            break;
        }
        const std::string block = BalancedObjectAt(body, p);
        if (block.empty()) {
            break;
        }
        p += block.size();

        std::string posRaw;
        ExtractJsonStringField(block, "partOfSpeech", &posRaw);
        const std::wstring pos = ToLowerCopy(CollapseWhitespace(JsonStringUnescape(posRaw)));
        if (!pos.empty() && partsOfSpeech.size() < 3 &&
            std::find(partsOfSpeech.begin(), partsOfSpeech.end(), pos) == partsOfSpeech.end()) {
            partsOfSpeech.push_back(pos);
        }


        if (!definitions.empty()) {
            continue;
        }
        const size_t defsKey = block.find("\"definitions\":[");
        if (defsKey == std::string::npos) {
            continue;
        }
        size_t q = defsKey + 15;
        while (q < block.size() && definitions.size() < 3) {
            q = skipSeparators(block, q);
            if (q >= block.size() || block[q] != '{') {
                break;
            }
            const std::string defObj = BalancedObjectAt(block, q);
            if (defObj.empty()) {
                break;
            }
            q += defObj.size();

            std::string defRaw;
            if (!ExtractJsonStringField(defObj, "definition", &defRaw)) {
                continue;
            }
            const std::wstring text = StripHtml(JsonStringUnescape(defRaw));
            if (text.empty()) {
                continue;
            }
            definitions.push_back(text);


            if (definitions.size() == 1) {
                std::string exRaw;
                if (ExtractJsonStringField(defObj, "example", &exRaw)) {
                    example = StripHtml(JsonStringUnescape(exRaw));
                }
            }
        }
    }

    if (definitions.empty()) {
        return false;
    }

    Result r;
    r.title = title;
    for (size_t i = 0; i < partsOfSpeech.size(); ++i) {
        if (i > 0) {
            r.subtitle += L"  \u00b7  ";
        }
        r.subtitle += partsOfSpeech[i];
    }

    std::wstring bodyText;
    for (size_t i = 0; i < definitions.size(); ++i) {
        if (i > 0) {
            bodyText += L"\n";
        }
        if (definitions.size() > 1) {
            bodyText += std::to_wstring(i + 1) + L". ";
        }
        bodyText += ClipToChars(definitions[i], 170);
    }
    r.body = ClipToChars(bodyText, kMaxBodyChars);

    if (!example.empty()) {
        r.example = L"\u201c" + ClipToChars(example, 200) + L"\u201d";
    }
    r.source = L"Wiktionary";
    *out = std::move(r);
    return true;
}


Outcome LookupWiktionary(const std::wstring& word, Result* out) {
    const std::wstring lower = ToLowerCopy(word);
    const std::wstring candidates[2] = {lower, word};

    for (int i = 0; i < 2; ++i) {
        if (i == 1 && candidates[1] == candidates[0]) {
            break;
        }
        const std::wstring path = L"/api/rest_v1/page/definition/" +
                                  AsciiToWide(UrlEncodeComponent(candidates[i]));
        const HttpResult res = HttpGetEx(L"en.wiktionary.org", path.c_str(), true, kLookupUserAgent);
        if (!res.IsDefinitive()) {
            return Outcome::Failed;
        }
        if (res.status != 200) {
            continue;
        }
        if (ParseWiktionaryEnglish(res.body, candidates[i], out)) {
            return Outcome::Found;
        }
    }
    return Outcome::NotFound;
}


Outcome LookupText(const std::wstring& query, Result* out) {
    const bool singleWord = query.find(L' ') == std::wstring::npos;

    bool anyFailed = false;
    auto attempt = [&](Outcome outcome) -> bool {
        if (outcome == Outcome::Found) return true;
        if (outcome == Outcome::Failed) anyFailed = true;
        return false;
    };

    if (singleWord) {
        if (attempt(LookupWiktionary(query, out))) return Outcome::Found;
        if (attempt(LookupDictionary(query, out))) return Outcome::Found;
        if (attempt(LookupWikipedia(query, out))) return Outcome::Found;
    } else {
        if (attempt(LookupWikipedia(query, out))) return Outcome::Found;
        if (attempt(LookupWiktionary(query, out))) return Outcome::Found;
    }


    return anyFailed ? Outcome::Failed : Outcome::NotFound;
}


void FillSnapshot(LookupSnapshot& lk, const std::wstring& query, bool found, const Result* r,
                  double now) {
    lk = LookupSnapshot{};
    lk.active = true;
    lk.query = query;
    if (found && r) {
        lk.status = LookupStatus::Found;
        lk.title = r->title;
        lk.subtitle = r->subtitle;
        lk.body = r->body;
        lk.example = r->example;
        lk.source = r->source;
        lk.expiresAt = now + kResultSeconds;
    } else {
        lk.status = LookupStatus::NoResult;
        lk.expiresAt = now + kMessageSeconds;
    }
}


void PushRecentLocked(SharedState& st, const std::wstring& query, const Result& r) {
    LookupRecent entry;
    entry.query = query;
    entry.title = r.title;
    entry.source = r.source;

    std::wstring detail = r.body;
    std::replace(detail.begin(), detail.end(), L'\n', L' ');
    if (detail.rfind(L"1. ", 0) == 0) {
        detail.erase(0, 3);
    }
    entry.detail = ClipToChars(CollapseWhitespace(detail), 60);

    auto& list = st.lookupRecent;
    const std::wstring key = ToLowerCopy(query);
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&](const LookupRecent& e) { return ToLowerCopy(e.query) == key; }),
               list.end());
    list.insert(list.begin(), std::move(entry));
    if (list.size() > kRecentCapacity) {
        list.erase(list.begin() + static_cast<std::ptrdiff_t>(kRecentCapacity), list.end());
    }
}


void ApplyResult(uint64_t id, const std::wstring& query, bool found, const Result& r) {
    if (!g_running.load()) {
        return;
    }
    const double now = NowSeconds();
    {
        std::lock_guard lock(g_stateMutex);
        LookupSnapshot& lk = g_state.lookup;
        if (g_lookupRequestSeq.load() != id || !lk.active || now >= lk.expiresAt) {
            return;
        }
        FillSnapshot(lk, query, found, &r, now);
        if (found) {
            PushRecentLocked(g_state, query, r);
        }
    }
    g_layoutDirty = true;
}

}

uint64_t PublishNewLookup(const LookupSnapshot& snap, bool nudge = true) {
    uint64_t id;
    {
        std::lock_guard lock(g_stateMutex);
        g_state.lookup = snap;
        id = ++g_lookupRequestSeq;
    }
    g_layoutDirty = true;
    if (nudge) {
        TriggerNudge();
    }
    return id;
}


void TouchLookupPanel() {
    std::lock_guard lock(g_stateMutex);
    if (g_state.lookup.active) {
        g_state.lookup.expiresAt =
            std::max(g_state.lookup.expiresAt, NowSeconds() + QuickLookup::kPanelIdleSeconds);
    }
}

std::vector<LookupRow> CurrentLookupRows(LookupStatus* status) {
    std::lock_guard lock(g_stateMutex);
    if (status) *status = g_state.lookup.status;
    return BuildLookupRows(g_state.lookupRecent, g_lookupUi);
}

void ForceForeground(HWND hwnd) {
    INPUT input{};
    SendInput(1, &input, sizeof(INPUT));
    SetForegroundWindow(hwnd);
    BringWindowToTop(hwnd);
    DwmBackdrop::EnsureBehind(hwnd);
    SetFocus(hwnd);
}


void BeginLookupSession(HWND hwnd) {
    HWND previous = GetForegroundWindow();
    g_lookupUi.prevForeground = (previous && previous != hwnd) ? previous : nullptr;

    const LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_NOACTIVATE) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex & ~static_cast<LONG_PTR>(WS_EX_NOACTIVATE));
    }
    if (!IsWindowVisible(hwnd)) {
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    }
    ForceForeground(hwnd);
}

void EndLookupSession(HWND hwnd) {
    if (!g_lookupUi.open) return;
    HWND previous = g_lookupUi.prevForeground;
    const bool hadFocus = GetForegroundWindow() == hwnd;
    g_lookupUi = LookupUiState{};

    const LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex | WS_EX_NOACTIVATE);
    if (hadFocus && previous && IsWindow(previous) && IsWindowVisible(previous)) {
        SetForegroundWindow(previous);
    }
}

void CloseLookupPanel(HWND hwnd) {
    {
        std::lock_guard lock(g_stateMutex);
        g_state.lookup.active = false;
        ++g_lookupRequestSeq;
    }
    g_layoutDirty = true;
    EndLookupSession(hwnd);
}


void SubmitLookup(const std::wstring& rawText) {
    const std::wstring query = QuickLookup::NormalizeQuery(rawText);
    if (query.empty() || query.size() > QuickLookup::kMaxQueryChars) {
        return;
    }

    const double now = NowSeconds();
    LookupUiState& ui = g_lookupUi;
    ui.text = query;
    ui.caret = query.size();
    ui.selectAll = false;
    ui.selected = 0;
    ui.caretResetAt = now;

    LookupSnapshot snap;
    snap.active = true;
    snap.query = query;

    const std::wstring key = ToLowerCopy(query);
    bool cachedFound = false;
    QuickLookup::Result cached;
    if (QuickLookup::CacheLookup(key, &cachedFound, &cached)) {
        QuickLookup::FillSnapshot(snap, query, cachedFound, &cached, now);
        if (cachedFound) {
            std::lock_guard lock(g_stateMutex);
            QuickLookup::PushRecentLocked(g_state, query, cached);
        }
        PublishNewLookup(snap, false);
        return;
    }

    snap.status = LookupStatus::Loading;
    snap.expiresAt = now + QuickLookup::kLoadingTimeoutSeconds;
    const uint64_t id = PublishNewLookup(snap, false);


    Wh_Log(L"Quick Lookup: request started.");
    std::thread([id, query, key]() {
        try {
            QuickLookup::Result result;
            const QuickLookup::Outcome outcome = QuickLookup::LookupText(query, &result);
            if (outcome != QuickLookup::Outcome::Failed) {
                QuickLookup::CacheStore(key, outcome == QuickLookup::Outcome::Found, result);
            }
            QuickLookup::ApplyResult(id, query, outcome == QuickLookup::Outcome::Found, result);
            Wh_Log(L"Quick Lookup: finished (outcome %d).", static_cast<int>(outcome));
        } catch (...) {
            Wh_Log(L"Quick Lookup: lookup threw an exception.");
        }
    }).detach();
}

void SubmitLookupSelection() {
    LookupStatus status = LookupStatus::Search;
    const std::vector<LookupRow> rows = CurrentLookupRows(&status);
    if (status == LookupStatus::Search && !rows.empty()) {
        const int idx = ClampInt(g_lookupUi.selected, 0, static_cast<int>(rows.size()) - 1);
        SubmitLookup(rows[static_cast<size_t>(idx)].query);
    } else {
        SubmitLookup(g_lookupUi.text);
    }
}


void LookupUiEdited() {
    LookupUiState& ui = g_lookupUi;
    const double now = NowSeconds();
    ui.selected = 0;
    ui.selectAll = false;
    ui.caretResetAt = now;

    bool leaveResult = false;
    {
        std::lock_guard lock(g_stateMutex);
        leaveResult = g_state.lookup.active && g_state.lookup.status != LookupStatus::Search;
    }
    if (leaveResult) {
        LookupSnapshot snap;
        snap.active = true;
        snap.status = LookupStatus::Search;
        snap.expiresAt = now + QuickLookup::kPanelIdleSeconds;
        PublishNewLookup(snap, false);
    } else {
        TouchLookupPanel();
    }
    g_layoutDirty = true;
}

void InsertIntoLookupField(const std::wstring& raw) {
    LookupUiState& ui = g_lookupUi;
    std::wstring s;
    s.reserve(raw.size());
    for (wchar_t c : raw) {
        s.push_back((c < 0x20 || c == 0x7F) ? L' ' : c);
    }
    if (s.empty()) return;

    if (ui.selectAll) {
        ui.text.clear();
        ui.caret = 0;
        ui.selectAll = false;
    }
    ui.caret = std::min(ui.caret, ui.text.size());

    const size_t maxChars = QuickLookup::kMaxQueryChars;
    const size_t room = maxChars > ui.text.size() ? maxChars - ui.text.size() : 0;
    if (room == 0) return;
    if (s.size() > room) {
        s.resize(room);
        if (!s.empty() && IS_HIGH_SURROGATE(s.back())) s.pop_back();
    }
    ui.text.insert(ui.caret, s);
    ui.caret += s.size();
    LookupUiEdited();
}

size_t LookupStepBack(const std::wstring& t, size_t i) {
    if (i == 0) return 0;
    --i;
    if (i > 0 && IS_LOW_SURROGATE(t[i]) && IS_HIGH_SURROGATE(t[i - 1])) --i;
    return i;
}

size_t LookupStepForward(const std::wstring& t, size_t i) {
    if (i >= t.size()) return t.size();
    return (IS_HIGH_SURROGATE(t[i]) && i + 1 < t.size()) ? i + 2 : i + 1;
}

size_t LookupPrevWord(const std::wstring& t, size_t i) {
    while (i > 0 && iswspace(t[i - 1])) --i;
    while (i > 0 && !iswspace(t[i - 1])) --i;
    return i;
}

size_t LookupNextWord(const std::wstring& t, size_t i) {
    while (i < t.size() && !iswspace(t[i])) ++i;
    while (i < t.size() && iswspace(t[i])) ++i;
    return i;
}


void StartQuickLookup(HWND hwnd) {
    bool enabled = false;
    {
        std::lock_guard lock(g_settingsMutex);
        enabled = g_settings.quickLookup;
    }

    if (!enabled || g_manuallyHidden.load()) {
        return;
    }


    if (g_lookupUi.open) {
        CloseLookupPanel(hwnd);
        return;
    }


    std::wstring clip = QuickLookup::NormalizeQuery(ReadClipboardText(hwnd));
    if (clip.size() > QuickLookup::kMaxQueryChars) {
        clip.clear();
    }

    const double now = NowSeconds();
    g_lookupUi = LookupUiState{};
    g_lookupUi.open = true;
    g_lookupUi.clipboardQuery = clip;
    g_lookupUi.caretResetAt = now;

    LookupSnapshot snap;
    snap.active = true;
    snap.status = LookupStatus::Search;
    snap.expiresAt = now + QuickLookup::kPanelIdleSeconds;
    PublishNewLookup(snap);

    BeginLookupSession(hwnd);
}


bool HandleLookupKeyDown(HWND hwnd, WPARAM vk) {
    LookupUiState& ui = g_lookupUi;
    if (!ui.open) return false;
    const bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    bool moved = false;

    switch (vk) {
        case VK_ESCAPE:
            CloseLookupPanel(hwnd);
            return true;
        case VK_RETURN:
            SubmitLookupSelection();
            return true;
        case VK_UP:
        case VK_DOWN: {
            LookupStatus status = LookupStatus::Search;
            const std::vector<LookupRow> rows = CurrentLookupRows(&status);
            if (status == LookupStatus::Search && !rows.empty()) {
                const int n = static_cast<int>(rows.size());
                ui.selected = (ClampInt(ui.selected, 0, n - 1) + (vk == VK_DOWN ? 1 : n - 1)) % n;
            }
            moved = true;
            break;
        }
        case VK_LEFT:
            ui.caret = ui.selectAll ? 0 : (ctrl ? LookupPrevWord(ui.text, ui.caret)
                                                : LookupStepBack(ui.text, ui.caret));
            ui.selectAll = false;
            moved = true;
            break;
        case VK_RIGHT:
            ui.caret = ui.selectAll ? ui.text.size() : (ctrl ? LookupNextWord(ui.text, ui.caret)
                                                             : LookupStepForward(ui.text, ui.caret));
            ui.selectAll = false;
            moved = true;
            break;
        case VK_HOME:
            ui.caret = 0;
            ui.selectAll = false;
            moved = true;
            break;
        case VK_END:
            ui.caret = ui.text.size();
            ui.selectAll = false;
            moved = true;
            break;
        case VK_BACK:
            if (ui.selectAll) {
                ui.text.clear();
                ui.caret = 0;
            } else if (ui.caret > 0) {
                const size_t from = ctrl ? LookupPrevWord(ui.text, ui.caret)
                                         : LookupStepBack(ui.text, ui.caret);
                ui.text.erase(from, ui.caret - from);
                ui.caret = from;
            } else {
                return true;
            }
            LookupUiEdited();
            return true;
        case VK_DELETE:
            if (ui.selectAll) {
                ui.text.clear();
                ui.caret = 0;
            } else if (ui.caret < ui.text.size()) {
                const size_t to = LookupStepForward(ui.text, ui.caret);
                ui.text.erase(ui.caret, to - ui.caret);
            } else {
                return true;
            }
            LookupUiEdited();
            return true;
        case 'A':
            if (!ctrl) return false;
            ui.selectAll = !ui.text.empty();
            moved = true;
            break;
        case 'V':
            if (!ctrl) return false;
            InsertIntoLookupField(QuickLookup::CollapseWhitespace(
                ReadClipboardText(hwnd), QuickLookup::kMaxQueryChars));
            return true;
        default:
            return false;
    }

    if (moved) {
        ui.caretResetAt = NowSeconds();
        TouchLookupPanel();
        g_layoutDirty = true;
    }
    return true;
}

bool HandleLookupChar(wchar_t ch) {
    if (!g_lookupUi.open) return false;
    if (ch < 0x20 || ch == 0x7F) return true;
    InsertIntoLookupField(std::wstring(1, ch));
    return true;
}


bool HandleLookupClick(int x, int y) {
    LookupUiState& ui = g_lookupUi;
    if (!ui.open) return false;

    LookupStatus status = LookupStatus::Search;
    const std::vector<LookupRow> rows = CurrentLookupRows(&status);
    const MediaContentPoint pt = MediaContentFromClient(x, y);
    TouchLookupPanel();
    if (!pt.valid) return true;

    if (status == LookupStatus::Search) {
        const bool header = LookupHasHeader(ui, rows);
        if (header && LookupHasRecentRows(rows) && LookupClearHitTest(pt)) {
            {
                std::lock_guard lock(g_stateMutex);
                g_state.lookupRecent.clear();
            }
            ui.selected = 0;
            g_layoutDirty = true;
            return true;
        }
        const int row = LookupRowAtContentPoint(pt, static_cast<int>(rows.size()), header);
        if (row >= 0) {
            SubmitLookup(rows[static_cast<size_t>(row)].query);
            return true;
        }
    }
    if (LookupFieldHitTest(pt)) {
        ui.caret = ui.text.size();
        ui.selectAll = false;
        ui.caretResetAt = NowSeconds();
        g_layoutDirty = true;
    }
    return true;
}

void HandleLookupMouseMove(int x, int y) {
    LookupUiState& ui = g_lookupUi;
    LookupStatus status = LookupStatus::Search;
    const std::vector<LookupRow> rows = CurrentLookupRows(&status);
    TouchLookupPanel();
    if (status != LookupStatus::Search) return;

    const int row = LookupRowAtContentPoint(MediaContentFromClient(x, y),
                                            static_cast<int>(rows.size()),
                                            LookupHasHeader(ui, rows));
    if (row >= 0 && row != ui.selected) {
        ui.selected = row;
        g_layoutDirty = true;
    }
}

LPCWSTR LookupCursorAt(int x, int y) {
    LookupStatus status = LookupStatus::Search;
    const std::vector<LookupRow> rows = CurrentLookupRows(&status);
    const MediaContentPoint pt = MediaContentFromClient(x, y);
    if (status == LookupStatus::Search) {
        const bool header = LookupHasHeader(g_lookupUi, rows);
        if ((header && LookupHasRecentRows(rows) && LookupClearHitTest(pt)) ||
            LookupRowAtContentPoint(pt, static_cast<int>(rows.size()), header) >= 0) {
            return IDC_HAND;
        }
    }
    return LookupFieldHitTest(pt) ? IDC_IBEAM : IDC_ARROW;
}


void ApplyLookupHotkey() {
    HWND hwnd = g_hwnd;
    if (!hwnd) {
        return;
    }
    if (g_lookupHotkeyRegistered) {
        UnregisterHotKey(hwnd, ID_LOOKUP_HOTKEY);
        g_lookupHotkeyRegistered = false;
    }

    const Settings settings = GetSettingsCopy();
    if (!settings.quickLookup) {
        return;
    }
    if (RegisterHotKey(hwnd, ID_LOOKUP_HOTKEY, settings.lookupModifiers, settings.lookupVk)) {
        g_lookupHotkeyRegistered = true;
    } else {
        Wh_Log(L"Failed to register Quick Lookup hotkey (error %lu).", GetLastError());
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
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

void OpenRelevantApp();


void ToggleEndpointMute();
void SeekMediaToTicks(int64_t targetTicks);
void PasteIntoFileTray(HWND hwnd);
void SaveFileTray();
void LoadFileTray();

void HandleStatusClickAtPoint(HWND hwnd, LPARAM lParam) {
    return;
}

void StartFocusTimer(int minutes, bool isBreak) {
    {
        std::lock_guard lock(g_stateMutex);
        g_state.timer.active = true;
        g_state.timer.running = true;
        g_state.timer.isBreak = isBreak;
        g_state.timer.totalSeconds = minutes * 60;
        g_state.timer.endsAt = NowSeconds() + minutes * 60;
        g_state.timer.remainingAtPause = 0.0;
        g_state.timer.justFinished = false;
    }
    TriggerNudge();
}

void ToggleTimerPause() {
    {
        std::lock_guard lock(g_stateMutex);
        if (!g_state.timer.active) {
            return;
        }
        const double now = NowSeconds();
        if (g_state.timer.running) {
            g_state.timer.remainingAtPause = std::max(0.0, g_state.timer.endsAt - now);
            g_state.timer.running = false;
        } else {
            g_state.timer.endsAt = now + g_state.timer.remainingAtPause;
            g_state.timer.running = true;
        }
    }
    TriggerNudge();
}

void StopFocusTimer() {
    {
        std::lock_guard lock(g_stateMutex);
        g_state.timer.active = false;
        g_state.timer.running = false;
        g_state.timer.justFinished = false;
    }
    TriggerNudge();
}

void ToggleEndpointMute() {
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
    if (SUCCEEDED(hr)) {
        BOOL muted = FALSE;
        volume->GetMute(&muted);
        volume->SetMute(!muted, nullptr);
        std::lock_guard lock(g_stateMutex);
        g_state.muted = !muted;
    }
}


void SeekMediaToTicks(int64_t targetTicks) {
    if (HaloVelunaBridge::IsActiveForControls()) {
        if (HaloVelunaBridge::SendSeekMs(targetTicks / 10000LL)) {
            return;
        }
    }
    std::thread([targetTicks]() {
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
                    session.TryChangePlaybackPositionAsync(targetTicks).get();
                }
            }
        } catch (...) {}
    }).detach();
}


winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession ResolveMediaSession() {
    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    auto manager = Manager::RequestAsync().get();
    if (!manager) {
        return nullptr;
    }

    std::wstring currentAumid;
    {
        std::lock_guard lock(g_stateMutex);
        currentAumid = g_state.media.sourceAppUserModelId;
    }

    if (!currentAumid.empty()) {
        for (auto const& s : manager.GetSessions()) {
            if (s.SourceAppUserModelId().c_str() == currentAumid) {
                return s;
            }
        }
    }
    return manager.GetCurrentSession();
}


void SendMediaTransportCommand(int cmd) {
    if (HaloVelunaBridge::IsActiveForControls()) {
        const char* jsonCmd = nullptr;
        if (cmd == 0) jsonCmd = "{\"cmd\":\"prev\"}";
        else if (cmd == 1) jsonCmd = "{\"cmd\":\"play_pause\"}";
        else if (cmd == 2) jsonCmd = "{\"cmd\":\"next\"}";
        if (jsonCmd && HaloVelunaBridge::SendCommand(jsonCmd)) {
            return;
        }
    }
    std::thread([cmd]() {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);

        bool sessionAttempted = false;
        bool reportedSuccess = false;
        try {
            auto session = ResolveMediaSession();
            if (session) {
                sessionAttempted = true;
                if (cmd == 0) {
                    reportedSuccess = session.TrySkipPreviousAsync().get();
                } else if (cmd == 1) {
                    reportedSuccess = session.TryTogglePlayPauseAsync().get();
                } else if (cmd == 2) {
                    reportedSuccess = session.TrySkipNextAsync().get();
                }
            }
        } catch (...) {
            sessionAttempted = false;
        }

        if (sessionAttempted) {
            if (!reportedSuccess) {


                Wh_Log(L"Media transport command %d was refused by the session.", cmd);
            }
            return;
        }

        BYTE vk = 0;
        if (cmd == 0) {
            vk = VK_MEDIA_PREV_TRACK;
        } else if (cmd == 1) {
            vk = VK_MEDIA_PLAY_PAUSE;
        } else if (cmd == 2) {
            vk = VK_MEDIA_NEXT_TRACK;
        }
        if (vk != 0) {
            keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY, 0);
            keybd_event(vk, 0, KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP, 0);
        }
    }).detach();
}

struct WindowSearch {
    std::wstring targetTitle;
    std::wstring targetApp;
    HWND foundHwnd = nullptr;
    HWND fallbackHwnd = nullptr;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    auto* search = reinterpret_cast<WindowSearch*>(lParam);

    wchar_t title[512];
    if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) > 0) {
        std::wstring wTitle(title);

        auto it = std::search(
            wTitle.begin(), wTitle.end(),
            search->targetTitle.begin(), search->targetTitle.end(),
            [](wchar_t ch1, wchar_t ch2) { return towlower(ch1) == towlower(ch2); }
        );

        if (it != wTitle.end()) {
            search->foundHwnd = hwnd;
            return FALSE;
        }
    }


    if (!search->fallbackHwnd && !search->targetApp.empty()) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != 0) {
            std::wstring exePath;
            if (ProcessImageNameForPid(pid, &exePath)) {
                std::wstring targetLower = ToLowerCopy(search->targetApp);
                std::wstring exeLower = ToLowerCopy(exePath);


                if (targetLower.size() >= 2 && targetLower.front() == L'"' && targetLower.back() == L'"') {
                    targetLower = targetLower.substr(1, targetLower.size() - 2);
                }

                if (exeLower == targetLower) {
                    search->fallbackHwnd = hwnd;
                } else {
                    std::wstring exeName = exeLower;
                    size_t slashPos = exeName.find_last_of(L"\\/");
                    if (slashPos != std::wstring::npos) {
                        exeName = exeName.substr(slashPos + 1);
                    }
                    if (exeName == targetLower || exeName == targetLower + L".exe") {
                        search->fallbackHwnd = hwnd;
                    }
                }
            }
        }
    }

    return TRUE;
}

void OpenRelevantApp() {
    if (HaloVelunaBridge::IsActiveForControls()) {
        if (HaloVelunaBridge::SendCommand("{\"cmd\":\"focus_window\"}")) {
            return;
        }
    }
    std::wstring title;
    std::wstring app;
    {
        std::lock_guard lock(g_stateMutex);
        title = g_state.media.title;
        app = g_state.media.sourceAppUserModelId;
    }


    if (!title.empty() || !app.empty()) {
        WindowSearch search;
        search.targetTitle = title;
        search.targetApp = app;
        EnumWindows(EnumWindowsProc, reinterpret_cast<LPARAM>(&search));

        HWND hwndToFocus = search.foundHwnd ? search.foundHwnd : search.fallbackHwnd;

        if (hwndToFocus) {
            if (IsIconic(hwndToFocus)) {
                ShowWindow(hwndToFocus, SW_RESTORE);
            }
            SetForegroundWindow(hwndToFocus);
            return;
        }
    }


    if (!app.empty()) {
        std::wstring executePath = app;


        if (executePath.size() >= 2 && executePath.front() == L'"' && executePath.back() == L'"') {
            executePath = executePath.substr(1, executePath.size() - 2);
        }

        bool isFilePath = (executePath.find(L":\\") != std::wstring::npos ||
                           (executePath.size() >= 4 && executePath.substr(executePath.size() - 4) == L".exe"));

        if (isFilePath) {
            if (GetFileAttributesW(executePath.c_str()) == INVALID_FILE_ATTRIBUTES) {

                size_t x86Pos = executePath.find(L" (x86)");
                if (x86Pos != std::wstring::npos) {
                    std::wstring altPath = executePath;
                    altPath.erase(x86Pos, 6);
                    if (GetFileAttributesW(altPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                        executePath = altPath;
                    }
                }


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
    g_state.brightness.active = false;
    g_state.progress.active = false;
    g_state.capsLock.active = false;
    g_state.device.active = false;
    g_state.bluetoothDevice.active = false;
    g_state.battery.active = false;
    Wh_SetIntValue(L"ProgressPercent", -1);
}


static constexpr UINT kMediaSourceMenuIdBase = 100;


static constexpr UINT kShapeMenuIdBase = 50;


static constexpr UINT kLyricsSyncMenuIdBase = 60;


void AdjustLyricsNudge(int deltaMs) {
    const bool bt = g_defaultOutputIsBluetooth.load(std::memory_order_relaxed);
    const wchar_t* key = bt ? L"LyricsNudgeBtMs" : L"LyricsNudgeMs";
    const Settings s = GetSettingsCopy();
    const int setting = bt ? s.lyricsOffsetBtMs : s.lyricsOffsetMs;

    const int nudge = ClampInt(Wh_GetIntValue(key, 0) + deltaMs,
                               -kLyricsOffsetLimitMs - setting, kLyricsOffsetLimitMs - setting);
    Wh_SetIntValue(key, nudge);
    PublishLyricsOffsets(s.lyricsOffsetMs, s.lyricsOffsetBtMs);
    g_layoutDirty = true;
}

void ResetLyricsNudge() {
    const bool bt = g_defaultOutputIsBluetooth.load(std::memory_order_relaxed);
    Wh_SetIntValue(bt ? L"LyricsNudgeBtMs" : L"LyricsNudgeMs", 0);
    const Settings s = GetSettingsCopy();
    PublishLyricsOffsets(s.lyricsOffsetMs, s.lyricsOffsetBtMs);
    g_layoutDirty = true;
}

struct MediaSourceMenuItem {
    std::wstring aumid;
    std::wstring name;
};


std::vector<MediaSourceMenuItem> AppendMediaSourceItems(HMENU menu) {
    std::vector<MediaSourceMenuItem> items;
    std::wstring active;
    {
        std::lock_guard lock(g_stateMutex);
        active = g_state.media.sourceAppUserModelId;
        for (const MediaSourceInfo& source : g_state.mediaSources) {
            items.push_back(MediaSourceMenuItem{source.aumid, source.name});
        }
    }

    const bool autoMode = GetPreferredMediaSource().empty();
    AppendMenuW(menu, MF_STRING | (autoMode ? MF_CHECKED : 0), kMediaSourceMenuIdBase, Loc(L"Auto"));
    if (!items.empty()) {
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    }
    for (size_t i = 0; i < items.size(); ++i) {
        AppendMenuW(menu, MF_STRING | (items[i].aumid == active ? MF_CHECKED : 0),
                    kMediaSourceMenuIdBase + 1 + static_cast<UINT>(i), items[i].name.c_str());
    }
    return items;
}

void ApplyMediaSourceMenuCommand(UINT cmd, const std::vector<MediaSourceMenuItem>& items) {
    if (cmd < kMediaSourceMenuIdBase) return;
    if (cmd == kMediaSourceMenuIdBase) {
        LockMediaSource(L"");
        return;
    }
    const size_t index = cmd - kMediaSourceMenuIdBase - 1;
    if (index < items.size()) {
        LockMediaSource(items[index].aumid);
    }
}

void ShowMediaSourcePopup(HWND hwnd, POINT screenPoint) {
    HMENU menu = CreatePopupMenu();
    const std::vector<MediaSourceMenuItem> items = AppendMediaSourceItems(menu);
    SetForegroundWindow(hwnd);
    DwmBackdrop::EnsureBehind(hwnd);
    const UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    screenPoint.x, screenPoint.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DwmBackdrop::EnsureBehind(hwnd);
    g_layoutDirty = true;
    ApplyMediaSourceMenuCommand(cmd, items);
}

void ShowContextMenu(HWND hwnd, POINT screenPoint) {
    bool timerActive = false;
    bool timerRunning = false;
    {
        std::lock_guard lock(g_stateMutex);
        timerActive = g_state.timer.active;
        timerRunning = g_state.timer.running;
    }

    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING, 40, g_manuallyHidden.load() ? Loc(L"Show Island") : Loc(L"Hide Island"));
    AppendMenuW(menu, MF_STRING, 1, Loc(L"Dismiss"));

    HMENU timerMenu = CreatePopupMenu();
    AppendMenuW(timerMenu, MF_STRING, 30, Loc(L"Start 25 min Focus"));
    AppendMenuW(timerMenu, MF_STRING, 31, Loc(L"Start 50 min Focus"));
    AppendMenuW(timerMenu, MF_STRING, 32, Loc(L"Start 5 min Break"));
    if (timerActive) {
        AppendMenuW(timerMenu, MF_STRING, 33, timerRunning ? Loc(L"Pause Timer") : Loc(L"Resume Timer"));
        AppendMenuW(timerMenu, MF_STRING, 34, Loc(L"Stop Timer"));
    }
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(timerMenu), Loc(L"Focus Timer"));

    std::vector<MediaSourceMenuItem> mediaSourceItems;
    {
        HMENU sourceMenu = CreatePopupMenu();
        mediaSourceItems = AppendMediaSourceItems(sourceMenu);
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(sourceMenu), Loc(L"Media source"));
    }
    if (g_settings.fileTrayModule) {
        size_t trayCount = 0;
        {
            std::lock_guard lock(g_stateMutex);
            trayCount = g_state.fileTrayItems.size();
        }
        HMENU trayMenu = CreatePopupMenu();
        AppendMenuW(trayMenu, MF_STRING, 42, Loc(L"Paste from clipboard"));
        const std::wstring clearLabel = trayCount == 0
            ? std::wstring(Loc(L"Clear tray"))
            : std::wstring(Loc(L"Clear tray")) + L" (" + std::to_wstring(trayCount) + L")";
        AppendMenuW(trayMenu, MF_STRING | (trayCount == 0 ? (MF_GRAYED | MF_DISABLED) : 0), 41,
                    clearLabel.c_str());
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(trayMenu), Loc(L"File Tray"));
    }
    AppendMenuW(menu, MF_STRING, 2, Loc(L"Pin expanded"));
    AppendMenuW(menu, MF_STRING, 3, g_gameOverlayPinned.load() ? Loc(L"Hide game overlay") : Loc(L"Show game overlay"));
    {


        const int currentShape = g_settings.notchStyle ? 2 : (g_settings.w11Style ? 1 : 0);
        HMENU shapeMenu = CreatePopupMenu();
        AppendMenuW(shapeMenu, MF_STRING, kShapeMenuIdBase, Loc(L"G2 Pill"));
        AppendMenuW(shapeMenu, MF_STRING, kShapeMenuIdBase + 1, Loc(L"Windows 11 Flyout"));
        if (IsBottomPosition(g_settings.position)) {
            AppendMenuW(shapeMenu, MF_STRING | MF_GRAYED | MF_DISABLED, kShapeMenuIdBase + 2,
                        Loc(L"Top Notch (unavailable at bottom)"));
        } else {
            AppendMenuW(shapeMenu, MF_STRING, kShapeMenuIdBase + 2, Loc(L"Top Notch"));
        }
        CheckMenuRadioItem(shapeMenu, kShapeMenuIdBase, kShapeMenuIdBase + 2,
                           kShapeMenuIdBase + static_cast<UINT>(currentShape), MF_BYCOMMAND);
        AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(shapeMenu), Loc(L"Shape style"));
    }
    const int activeExpandOnHover = Wh_GetIntValue(L"ExpandOnHoverOverride", -1) >= 0
                          ? Wh_GetIntValue(L"ExpandOnHoverOverride", 0)
                          : (Wh_GetIntSetting(L"Behavior.ExpandOnHover") != 0);
    AppendMenuW(menu, MF_STRING, 11, activeExpandOnHover ? Loc(L"Expand on click") : Loc(L"Expand on hover"));
    AppendMenuW(menu, MF_STRING | (Wh_GetIntValue(L"CollapsedLyrics", 0) ? MF_CHECKED : 0), 13,
                Loc(L"Show lyrics on collapsed island"));
    AppendMenuW(menu,
                MF_STRING | (Wh_GetIntValue(L"LyricsPinnedFirst", 0) ? MF_CHECKED : 0) |
                    (g_settings.lyrics ? 0 : (MF_GRAYED | MF_DISABLED)),
                14, Loc(L"Pin lyrics as first tab"));
    AppendMenuW(menu,
                MF_STRING | (g_settings.mediaTabLyrics ? MF_CHECKED : 0),
                15, Loc(L"Show lyrics in media tab"));
    {
        bool cacheOn = false;
        {
            std::lock_guard lock(g_settingsMutex);
            cacheOn = g_settings.lyricsCache && g_settings.lyricsCacheMaxMB > 0;
        }

        std::wstring cacheLabel = Loc(L"Clear lyrics cache");
        if (g_lyricsCacheCountsValid.load(std::memory_order_relaxed)) {
            const int songs = g_lyricsCacheFileCount.load(std::memory_order_relaxed);
            const uint64_t bytes = g_lyricsCacheBytes.load(std::memory_order_relaxed);
            wchar_t detail[64] = {};
            if (bytes >= 1048576ull) {
                swprintf_s(detail, L" (%d songs, %.1f MB)", songs, static_cast<double>(bytes) / 1048576.0);
            } else {
                swprintf_s(detail, L" (%d songs, %llu KB)", songs,
                           static_cast<unsigned long long>((bytes + 1023ull) / 1024ull));
            }
            cacheLabel += detail;
        }
        AppendMenuW(menu, MF_STRING | (cacheOn ? 0 : (MF_GRAYED | MF_DISABLED)), 43, cacheLabel.c_str());

        {

            const bool bt = g_defaultOutputIsBluetooth.load(std::memory_order_relaxed);
            const int effective = bt ? g_lyricsEffectiveOffsetBtMs.load(std::memory_order_relaxed)
                                     : g_lyricsEffectiveOffsetMs.load(std::memory_order_relaxed);
            wchar_t header[96] = {};
            swprintf_s(header, L"%s: %+d ms", bt ? Loc(L"Bluetooth") : Loc(L"Speakers"), effective);

            HMENU lyricsSyncMenu = CreatePopupMenu();
            AppendMenuW(lyricsSyncMenu, MF_STRING | MF_GRAYED | MF_DISABLED, kLyricsSyncMenuIdBase, header);
            AppendMenuW(lyricsSyncMenu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 1, Loc(L"Earlier +10 ms"));
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 2, Loc(L"Earlier +50 ms"));
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 3, Loc(L"Earlier +250 ms"));
            AppendMenuW(lyricsSyncMenu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 4, Loc(L"Later -10 ms"));
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 5, Loc(L"Later -50 ms"));
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 6, Loc(L"Later -250 ms"));
            AppendMenuW(lyricsSyncMenu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(lyricsSyncMenu, MF_STRING, kLyricsSyncMenuIdBase + 7, Loc(L"Reset this profile"));
            AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(lyricsSyncMenu), Loc(L"Lyrics sync"));
        }
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    const int activeOpacity = g_pillOpacityOverride.load();
    HMENU opacityMenu = CreatePopupMenu();
    AppendMenuW(opacityMenu, MF_STRING | (activeOpacity == 100 ? MF_CHECKED : 0), 4, Loc(L"100% (opaque)"));
    AppendMenuW(opacityMenu, MF_STRING | (activeOpacity == 85 ? MF_CHECKED : 0), 5, L"85%");
    AppendMenuW(opacityMenu, MF_STRING | (activeOpacity == 70 ? MF_CHECKED : 0), 6, L"70%");
    AppendMenuW(opacityMenu, MF_STRING | (activeOpacity == 55 ? MF_CHECKED : 0), 7, L"55%");
    AppendMenuW(opacityMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(opacityMenu, MF_STRING | (activeOpacity < 0 ? MF_CHECKED : 0), 8, Loc(L"Theme default"));
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(opacityMenu), Loc(L"Transparency"));


    const int activeTheme = Wh_GetIntValue(kThemeValueName, static_cast<int>(g_settings.themePreset));
    HMENU themeMenu = CreatePopupMenu();
    for (int i = 0; i < kCustomThemeIndex; ++i) {
        AppendMenuW(themeMenu, MF_STRING | (activeTheme == i ? MF_CHECKED : 0),
                    kThemeMenuIdBase + static_cast<UINT>(i), Loc(kThemePalettes[i].label));
    }
    AppendMenuW(themeMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(themeMenu, MF_STRING | (activeTheme >= kCustomThemeIndex ? MF_CHECKED : 0),
                kThemeMenuIdBase + static_cast<UINT>(kCustomThemeIndex), Loc(L"Custom Colors"));
    AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(themeMenu), Loc(L"Theme"));
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 9, Loc(L"Open Windhawk settings"));

    SetForegroundWindow(hwnd);
    DwmBackdrop::EnsureBehind(hwnd);
    const UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                   screenPoint.x, screenPoint.y, 0, hwnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DwmBackdrop::EnsureBehind(hwnd);
    g_layoutDirty = true;


    if (cmd >= kThemeMenuIdBase &&
        cmd <= kThemeMenuIdBase + static_cast<UINT>(kCustomThemeIndex)) {
        Wh_SetIntValue(kThemeValueName, static_cast<int>(cmd - kThemeMenuIdBase));
        LoadSettings();
        return;
    }

    if (cmd >= kMediaSourceMenuIdBase) {
        ApplyMediaSourceMenuCommand(cmd, mediaSourceItems);
        return;
    }

    switch (cmd) {
        case 1:
            DismissTransientState();
            g_clickExpanded = false;
            g_layoutDirty = true;
            TriggerNudge();
            break;
        case 2: {
            const bool nextVal = !g_pinnedExpanded.load();
            g_pinnedExpanded.store(nextVal);
            Wh_SetIntValue(L"PinnedExpanded", nextVal ? 1 : 0);
            break;
        }
        case 3: {
            const bool nextVal = !g_gameOverlayPinned.load();
            g_gameOverlayPinned.store(nextVal);
            Wh_SetIntValue(L"GameOverlayPinned", nextVal ? 1 : 0);
            break;
        }
        case 4:
            g_pillOpacityOverride.store(100);
            Wh_SetIntValue(L"PillOpacityOverride", 100);
            LoadSettings();
            break;
        case 5:
            g_pillOpacityOverride.store(85);
            Wh_SetIntValue(L"PillOpacityOverride", 85);
            LoadSettings();
            break;
        case 6:
            g_pillOpacityOverride.store(70);
            Wh_SetIntValue(L"PillOpacityOverride", 70);
            LoadSettings();
            break;
        case 7:
            g_pillOpacityOverride.store(55);
            Wh_SetIntValue(L"PillOpacityOverride", 55);
            LoadSettings();
            break;
        case 8:
            g_pillOpacityOverride.store(-1);
            Wh_SetIntValue(L"PillOpacityOverride", -1);
            LoadSettings();
            break;
        case 9: {


            wchar_t windhawkPath[MAX_PATH] = {};
            const DWORD pathLen =
                GetModuleFileNameW(nullptr, windhawkPath, ARRAYSIZE(windhawkPath));
            if (pathLen == 0 || pathLen >= ARRAYSIZE(windhawkPath)) {
                Wh_Log(L"Could not resolve the Windhawk directory (GetModuleFileNameW: %lu).",
                       pathLen);
                break;
            }

            wchar_t* lastSlash = wcsrchr(windhawkPath, L'\\');
            if (!lastSlash) {
                Wh_Log(L"Unexpected module path with no directory separator.");
                break;
            }
            *(lastSlash + 1) = L'\0';

            if (wcscat_s(windhawkPath, ARRAYSIZE(windhawkPath), L"windhawk.exe") != 0) {
                Wh_Log(L"Windhawk directory path is too long to append the executable name.");
                break;
            }

            HINSTANCE result = ShellExecuteW(nullptr, L"open",
                                             windhawkPath,
                                             nullptr,
                                             nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<INT_PTR>(result) <= 32) {
                Wh_Log(L"Failed to open Windhawk settings (%s).", windhawkPath);
            }
            break;
        }
        case kShapeMenuIdBase:
        case kShapeMenuIdBase + 1:
        case kShapeMenuIdBase + 2: {
            const bool wantW11 = (cmd == kShapeMenuIdBase + 1);
            const bool wantNotch = (cmd == kShapeMenuIdBase + 2);
            if (wantNotch && IsBottomPosition(g_settings.position)) {
                break;
            }

            Wh_SetIntValue(L"W11StyleOverride", wantW11 ? 1 : 0);
            Wh_SetIntValue(L"NotchStyleOverride", wantNotch ? 1 : 0);
            LoadSettings();
            g_layoutDirty = true;
            TriggerNudge();
            break;
        }
        case 11: {
            const int activeExpandOnHover = Wh_GetIntValue(L"ExpandOnHoverOverride", -1) >= 0
                                  ? Wh_GetIntValue(L"ExpandOnHoverOverride", 0)
                                  : (Wh_GetIntSetting(L"Behavior.ExpandOnHover") != 0);
            Wh_SetIntValue(L"ExpandOnHoverOverride", activeExpandOnHover ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            break;
        }
        case 13: {
            Wh_SetIntValue(L"CollapsedLyrics", Wh_GetIntValue(L"CollapsedLyrics", 0) ? 0 : 1);
            LoadSettings();
            g_layoutDirty = true;
            TriggerNudge();
            break;
        }
        case 14: {
            Wh_SetIntValue(L"LyricsPinnedFirst", Wh_GetIntValue(L"LyricsPinnedFirst", 0) ? 0 : 1);
            LoadSettings();
            g_idleTab = 0;
            g_layoutDirty = true;
            TriggerNudge();
            break;
        }
        case 15: {
            const int mediaTabLyricsSetting = Wh_GetIntSetting(L"Modules.MediaTabLyrics") != 0 ? 1 : 0;
            Wh_SetIntValue(L"MediaTabLyricsOverride", GetSettingsCopy().mediaTabLyrics ? 0 : 1);
            Wh_SetIntValue(L"MediaTabLyricsOverrideBase", mediaTabLyricsSetting);
            LoadSettings();
            g_layoutDirty = true;
            TriggerNudge();
            break;
        }
        case 30:
            StartFocusTimer(25, false);
            break;
        case 31:
            StartFocusTimer(50, false);
            break;
        case 32:
            StartFocusTimer(5, true);
            break;
        case 33:
            ToggleTimerPause();
            break;
        case 34:
            StopFocusTimer();
            break;
        case 40: {


            const bool nowHidden = !g_manuallyHidden.load();
            g_manuallyHidden = nowHidden;
            Wh_SetIntValue(L"ManuallyHidden", nowHidden ? 1 : 0);
            if (nowHidden) {
                g_hotkeyUnhideUntil.store(0.0);
            }
            g_layoutDirty = true;
            break;
        }
        case kLyricsSyncMenuIdBase + 1:
        case kLyricsSyncMenuIdBase + 2:
        case kLyricsSyncMenuIdBase + 3:
        case kLyricsSyncMenuIdBase + 4:
        case kLyricsSyncMenuIdBase + 5:
        case kLyricsSyncMenuIdBase + 6: {
            static const int kLyricsSteps[] = {10, 50, 250, -10, -50, -250};
            AdjustLyricsNudge(kLyricsSteps[cmd - kLyricsSyncMenuIdBase - 1]);
            break;
        }
        case kLyricsSyncMenuIdBase + 7:
            ResetLyricsNudge();
            break;
        case 43:


            g_lyricsCacheClearRequested.store(true);
            break;
        case 42:
            PasteIntoFileTray(hwnd);
            break;
        case 41: {


            {
                std::lock_guard lock(g_stateMutex);
                g_state.fileTrayItems.clear();
            }
            SaveFileTray();
            g_hoveredFileTrayRow = -1;
            g_layoutDirty = true;
            break;
        }
    }
}


enum class WeatherVisual {
    Clear,
    PartlyCloudy,
    Cloudy,
    Fog,
    Storm,
    Rain,
    Snow,
    Unknown,
};


WeatherVisual WeatherVisualFromCode(int code) {
    switch (code) {
        case 113:
            return WeatherVisual::Clear;
        case 116:
            return WeatherVisual::PartlyCloudy;
        case 119: case 122:
            return WeatherVisual::Cloudy;
        case 143: case 248: case 260:
            return WeatherVisual::Fog;
        case 200: case 386: case 389: case 392: case 395:
            return WeatherVisual::Storm;
        case 176: case 263: case 266: case 281: case 284: case 293: case 296:
        case 299: case 302: case 305: case 308: case 311: case 314: case 353:
        case 356: case 359:
            return WeatherVisual::Rain;
        case 179: case 182: case 185: case 227: case 230: case 317: case 320:
        case 323: case 326: case 329: case 332: case 335: case 338: case 350:
        case 362: case 365: case 368: case 371:
            return WeatherVisual::Snow;
        default:
            return WeatherVisual::Unknown;
    }
}


struct KaraokeLayoutCache {
    struct ClusterInfo {
        UINT32 textStart = 0;
        UINT32 textLength = 0;
        bool isWhitespace = true;
        D2D1_RECT_F rect{};
    };

    std::wstring text;
    IDWriteTextFormat* format = nullptr;
    float layoutWidth = 0.0f;
    float layoutHeight = 0.0f;
    ComPtr<IDWriteTextLayout> layout;
    std::vector<ClusterInfo> clusters;
    bool valid = false;
};

struct MarqueeLayoutCache {
    std::wstring text;
    IDWriteTextFormat* format = nullptr;
    float wrapWidth = 0.0f;
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS metrics{};
};


struct IdleStripMetrics {
    float clockWidth = 0.0f;
    float weatherWidth = 0.0f;
    bool hasWeather = false;
    bool hasPrivacy = false;
    float totalWidth = IdleStripLayout::kMinWidth;
};


struct TitleGlyph {
    wchar_t ch0 = 0;
    wchar_t ch1 = 0;
    float x = 0.0f;
    float sx = 0.0f;
    bool  eligible = true;
    float w = 0.0f;
    float h = 0.0f;
    float seed = 0.0f;
    int match = -1;
    ComPtr<IDWriteTextLayout> layout;
};


struct TitleScroll {
    bool scrolls = false;
    float width = 0.0f;
    float cycle = 0.0f;
    float offset0 = 0.0f;
};


struct SwapTextState {
    std::wstring shown;
    std::wstring prev;
    double start = -1.0;
    double lastDrawn = -1.0;
    MarqueeLayoutCache prevCache;
};

struct MediaPillMetrics {
    float clockWidth = 0.0f;
    float sectionWidth = 0.0f;
    float totalWidth = MediaPillLayout::kBaseWidth;
};


std::wstring WidestDigitForm(std::wstring text) {
    for (wchar_t& c : text) {
        if (c >= L'0' && c <= L'9') {
            c = L'0';
        }
    }
    return text;
}


constexpr float kCollapsedLyricsWidth = 320.0f;


bool CollapsedLyricsActive(const SharedState& state, const Settings& settings) {


    return settings.collapsedLyrics && settings.media && state.media.available;
}


struct CollapsedLyricLine {
    std::wstring text;
    ComPtr<IDWriteTextLayout> layout;
    float width = 0.0f;
    float height = 0.0f;
    bool isTitle = false;
};


static constexpr double kContinuousCornerMid = 0.80;
static constexpr double kContinuousCornerInner = 2.0 * kContinuousCornerMid - 1.0;
static constexpr double kContinuousCornerOuter = 4.0 * kContinuousCornerMid - 3.0;

static ComPtr<ID2D1PathGeometry> CreateG2RoundedRectGeometry(ID2D1Factory* factory, D2D1_RECT_F rect, float radius) {
    if (!factory) return nullptr;
    const float w = rect.right - rect.left;
    const float h = rect.bottom - rect.top;
    if (w <= 0.5f || h <= 0.5f) return nullptr;
    const float r = std::clamp(radius, 0.0f, std::min(w, h) * 0.5f);
    ComPtr<ID2D1PathGeometry> path;
    if (FAILED(factory->CreatePathGeometry(&path)) || !path) return nullptr;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(path->Open(&sink)) || !sink) return nullptr;

    const float kMid = static_cast<float>(kContinuousCornerMid);
    const float kIn = static_cast<float>(kContinuousCornerInner);
    const float kOut = static_cast<float>(kContinuousCornerOuter);
    const float L = rect.left, T = rect.top, R = rect.right, B = rect.bottom;

    sink->BeginFigure(D2D1::Point2F(L + r, T), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine(D2D1::Point2F(R - r, T));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(R - r * (1.0f - kOut), T),
        D2D1::Point2F(R - r * (1.0f - kIn), T),
        D2D1::Point2F(R - r * (1.0f - kMid), T + r * (1.0f - kMid))));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(R, T + r * (1.0f - kIn)),
        D2D1::Point2F(R, T + r * (1.0f - kOut)),
        D2D1::Point2F(R, T + r)));
    sink->AddLine(D2D1::Point2F(R, B - r));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(R, B - r * (1.0f - kOut)),
        D2D1::Point2F(R, B - r * (1.0f - kIn)),
        D2D1::Point2F(R - r * (1.0f - kMid), B - r * (1.0f - kMid))));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(R - r * (1.0f - kIn), B),
        D2D1::Point2F(R - r * (1.0f - kOut), B),
        D2D1::Point2F(R - r, B)));
    sink->AddLine(D2D1::Point2F(L + r, B));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(L + r * (1.0f - kOut), B),
        D2D1::Point2F(L + r * (1.0f - kIn), B),
        D2D1::Point2F(L + r * (1.0f - kMid), B - r * (1.0f - kMid))));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(L, B - r * (1.0f - kIn)),
        D2D1::Point2F(L, B - r * (1.0f - kOut)),
        D2D1::Point2F(L, B - r)));
    sink->AddLine(D2D1::Point2F(L, T + r));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(L, T + r * (1.0f - kOut)),
        D2D1::Point2F(L, T + r * (1.0f - kIn)),
        D2D1::Point2F(L + r * (1.0f - kMid), T + r * (1.0f - kMid))));
    sink->AddBezier(D2D1::BezierSegment(
        D2D1::Point2F(L + r * (1.0f - kIn), T),
        D2D1::Point2F(L + r * (1.0f - kOut), T),
        D2D1::Point2F(L + r, T)));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    if (FAILED(sink->Close())) return nullptr;
    return path;
}

struct PopupProgressMotion {
    double value = 0.0;
    double velocity = 0.0;
    bool valid = false;

    void Reset(double target) {
        value = std::clamp(target, 0.0, 1.0);
        velocity = 0.0;
        valid = true;
    }

    void Step(double target, double dt) {
        target = std::clamp(target, 0.0, 1.0);
        if (!valid) {
            Reset(target);
            return;
        }
        dt = std::clamp(dt, 0.0, 0.05);
        constexpr double omega = 42.0;
        const double offset = value - target;
        const double c = velocity + omega * offset;
        const double decay = std::exp(-omega * dt);
        const double next = target + (offset + c * dt) * decay;
        velocity = (velocity - omega * c * dt) * decay;
        const double bounded = std::clamp(next, std::min(value, target), std::max(value, target));
        if (bounded != next) velocity = 0.0;
        value = bounded;
        if (std::abs(value - target) < 0.00001 && std::abs(velocity) < 0.0005) {
            Reset(target);
        }
    }
};

struct PopupCometSpeedMotion {
    double aperture = 1.0;
    bool settling = false;

    void Step(double velocity, double dt) {
        const double speed = std::max(0.0, std::abs(velocity) - 0.08) / 1.8;
        const double target = 1.0 - 0.84 * speed / (1.0 + speed);
        const double tau = target < aperture ? 0.035 : 0.120;
        const double blend = 1.0 - std::exp(-std::clamp(dt, 0.0, 0.05) / tau);
        aperture += (target - aperture) * blend;
        if (std::abs(aperture - target) < 0.0001) aperture = target;
        settling = std::abs(aperture - target) > 0.005;
    }
};

struct DiscMotion {
    double angle = 0.0, velocity = 0.0, elapsed = 0.0, from = 0.0, fromVelocity = 0.0, home = 0.0, duration = 0.0;
    int phase = 0;
    int direction = 1;
    bool playing = false, manual = false, peak = false;
    static constexpr double speed = 36.0, ramp = 0.18;

    void Segment(int next, double seconds) {
        phase = next;
        elapsed = 0.0;
        from = angle;
        fromVelocity = velocity;
        duration = seconds;
    }

    void Prepare(bool track = false, int navigation = 1) {
        direction = (track && navigation < 0) ? -1 : 1;
        manual = track;
        peak = false;
        Segment(3, track ? 0.20 : 0.24);
        home = angle - direction * (track ? 14.0 : 32.0);
    }

    void Target(bool value) {
        if (value == playing) return;
        playing = value;
        if (value) {
            manual = false;
            peak = false;
            Segment(4, 0.08);
        } else {
            manual = false;
            peak = false;
            Segment(2, 0.85);
        }
    }

    void Step(double dt) {
        dt = std::max(0.0, dt);
        while (dt > 1e-9 && phase != 0) {
            const double step = (phase == 1) ? dt : std::min(dt, std::max(0.0, duration - elapsed));
            elapsed += step;
            dt -= step;
            if (phase == 1) {
                angle = from + speed * elapsed;
                velocity = speed;
                return;
            }
            const double t = std::clamp(elapsed / std::max(1e-6, duration), 0.0, 1.0);
            if (phase == 3) {
                auto spring = [&](double time) {
                    const double omega = 8.0 / duration;
                    const double decay = 0.72 * omega;
                    const double freq = omega * std::sqrt(1.0 - 0.72 * 0.72);
                    const double a = from - home;
                    const double b = (fromVelocity + decay * a) / freq;
                    const double c = std::cos(freq * time);
                    const double sn = std::sin(freq * time);
                    const double e = std::exp(-decay * time);
                    const double val = a * c + b * sn;
                    return std::array<double, 2>{e * val, e * (-decay * val + freq * (-a * sn + b * c))};
                };
                const auto cur = spring(elapsed);
                const auto end = spring(duration);
                angle = home + cur[0] - end[0] * (3.0 * t * t - 2.0 * t * t * t) - end[1] * duration * (t * t * t - t * t);
                velocity = cur[1] - end[0] * (6.0 * t - 6.0 * t * t) / duration - end[1] * (3.0 * t * t - 2.0 * t);
            } else if (phase == 5) {
                const double target = playing ? speed : 0.0;
                const double k = 8.0 / duration;
                const double end = 9.0 * std::exp(-8.0);
                const double decay = std::exp(-k * elapsed);
                const double q = ((1.0 + k * elapsed) * decay - end) / (1.0 - end);
                const double integral = ((2.0 - (2.0 + k * elapsed) * decay) / k - end * elapsed) / (1.0 - end);
                angle = from + target * elapsed + (fromVelocity - target) * integral;
                velocity = target + (fromVelocity - target) * q;
            } else {
                const double target = (phase == 2) ? 0.0 : (phase == 4) ? (manual ? 720.0 * direction : speed) : (playing ? speed : 0.0);
                const double integral = t * t * t - 0.5 * t * t * t * t;
                angle = from + fromVelocity * elapsed + (target - fromVelocity) * duration * integral;
                velocity = fromVelocity + (target - fromVelocity) * (3.0 * t * t - 2.0 * t * t * t);
            }
            if (t < 1.0) return;
            if (phase == 2) { velocity = 0.0; phase = 0; }
            else if (phase == 3) { velocity = 0.0; Segment(4, manual ? 0.18 : ramp); }
            else if (phase == 4) { if (manual) { peak = true; Segment(5, 0.55); return; } else Segment(1, 0.0); }
            else { manual = false; if (playing) Segment(1, 0.0); else { velocity = 0.0; phase = 0; } }
        }
    }
};

static PixelsRef GenerateLowDetailAlbumWash(const BitmapPixels& src) {
    if (src.bgra.empty() || src.width == 0 || src.height == 0) return PixelsRef{};
    constexpr UINT kW = 24, kH = 24;
    BitmapPixels out;
    out.width = kW;
    out.height = kH;
    out.generation = src.generation;
    out.sampledAccent = src.sampledAccent;
    out.bgra.resize(kW * kH * 4, 0);
    for (UINT y = 0; y < kH; ++y) {
        const UINT sy = std::min(src.height - 1, (y * src.height) / kH);
        for (UINT x = 0; x < kW; ++x) {
            const UINT sx = std::min(src.width - 1, (x * src.width) / kW);
            const size_t si = (static_cast<size_t>(sy) * src.width + sx) * 4;
            const size_t di = (static_cast<size_t>(y) * kW + x) * 4;
            out.bgra[di + 0] = src.bgra[si + 0];
            out.bgra[di + 1] = src.bgra[si + 1];
            out.bgra[di + 2] = src.bgra[si + 2];
            out.bgra[di + 3] = 255;
        }
    }
    return PixelsRef(std::move(out));
}

class WgcLiquidGlass {
   public:
    bool Initialize(ID3D11Device* d3dDevice, ID3D11DeviceContext* d3dCtx, ID2D1DeviceContext* d2dCtx) {
        if (!d3dDevice || !d3dCtx || !d2dCtx) return false;
        d3dDevice_ = d3dDevice;
        d3dCtx_ = d3dCtx;
        d2dCtx_ = d2dCtx;
        ComPtr<IDXGIDevice> dxgiDev;
        if (FAILED(d3dDevice->QueryInterface(IID_PPV_ARGS(&dxgiDev))) || !dxgiDev) return false;
        winrt::com_ptr<IInspectable> inspectable;
        if (FAILED(CreateDirect3D11DeviceFromDXGIDevice(dxgiDev.Get(), inspectable.put())) || !inspectable) return false;
        graphicsDevice_ = inspectable.as<winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice>();
        return static_cast<bool>(graphicsDevice_);
    }

    void EnsureRunning(HMONITOR monitor) {
        if (!graphicsDevice_ || !monitor) return;
        if (running_ && monitor_ == monitor) return;
        Stop();
        monitor_ = monitor;
        MONITORINFO mi = {sizeof(mi)};
        if (GetMonitorInfoW(monitor, &mi)) {
            monitorRect_ = mi.rcMonitor;
        }
        try {
            if (winrt::Windows::Foundation::Metadata::ApiInformation::IsMethodPresent(
                    L"Windows.Graphics.Capture.GraphicsCaptureAccess", L"RequestAccessAsync")) {
                winrt::Windows::Graphics::Capture::GraphicsCaptureAccess::RequestAccessAsync(
                    winrt::Windows::Graphics::Capture::GraphicsCaptureAccessKind::Borderless);
            }
        } catch (...) {}

        try {
            auto factory = winrt::get_activation_factory<winrt::Windows::Graphics::Capture::GraphicsCaptureItem>();
            winrt::com_ptr<HaloIGraphicsCaptureItemInterop> interop;
            if (FAILED(reinterpret_cast<IUnknown*>(winrt::get_abi(factory))->QueryInterface(
                    kIID_IGraphicsCaptureItemInterop, interop.put_void())) || !interop) {
                return;
            }
            void* rawItem = nullptr;
            if (FAILED(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &rawItem)) || !rawItem) {
                return;
            }
            item_ = winrt::Windows::Graphics::Capture::GraphicsCaptureItem{rawItem, winrt::take_ownership_from_abi};
            const auto sz = item_.Size();
            if (sz.Width <= 0 || sz.Height <= 0) {
                Stop();
                return;
            }
            framePool_ = winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
                graphicsDevice_,
                winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                2, sz);
            session_ = framePool_.CreateCaptureSession(item_);
            try {
                if (winrt::Windows::Foundation::Metadata::ApiInformation::IsPropertyPresent(
                        L"Windows.Graphics.Capture.GraphicsCaptureSession", L"IsCursorCaptureEnabled")) {
                    session_.IsCursorCaptureEnabled(false);
                }
                if (winrt::Windows::Foundation::Metadata::ApiInformation::IsPropertyPresent(
                        L"Windows.Graphics.Capture.GraphicsCaptureSession", L"IsBorderRequired")) {
                    session_.IsBorderRequired(false);
                }
                if (winrt::Windows::Foundation::Metadata::ApiInformation::IsPropertyPresent(
                        L"Windows.Graphics.Capture.GraphicsCaptureSession", L"DirtyRegionMode")) {
                    session_.DirtyRegionMode(
                        winrt::Windows::Graphics::Capture::GraphicsCaptureDirtyRegionMode::ReportAndRender);
                }
            } catch (...) {}

            stopping_.store(false, std::memory_order_release);
            session_.StartCapture();
            running_ = true;
        } catch (...) {
            Stop();
        }
    }

    void PollLatestFrame() {
        if (!running_ || !framePool_ || !d3dDevice_ || !d3dCtx_) return;
        try {
            winrt::Windows::Graphics::Capture::Direct3D11CaptureFrame latest{nullptr};
            while (auto next = framePool_.TryGetNextFrame()) {
                latest = std::move(next);
            }
            if (!latest) return;
            auto surface = latest.Surface();
            winrt::com_ptr<HaloIDirect3DDxgiInterfaceAccess> access;
            if (SUCCEEDED(reinterpret_cast<IUnknown*>(winrt::get_abi(surface))->QueryInterface(
                    kIID_IDirect3DDxgiInterfaceAccess, access.put_void())) && access) {
                ComPtr<ID3D11Texture2D> srcTex;
                if (SUCCEEDED(access->GetInterface(IID_PPV_ARGS(&srcTex))) && srcTex) {
                    D3D11_TEXTURE2D_DESC desc = {};
                    srcTex->GetDesc(&desc);
                    if (!copyTex_ || copyW_ != desc.Width || copyH_ != desc.Height) {
                        D3D11_TEXTURE2D_DESC copyDesc = desc;
                        copyDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
                        copyDesc.MiscFlags = 0;
                        copyDesc.Usage = D3D11_USAGE_DEFAULT;
                        copyDesc.CPUAccessFlags = 0;
                        copyTex_.Reset();
                        if (SUCCEEDED(d3dDevice_->CreateTexture2D(&copyDesc, nullptr, &copyTex_))) {
                            copyW_ = desc.Width;
                            copyH_ = desc.Height;
                        }
                    }
                    if (copyTex_) {
                        d3dCtx_->CopyResource(copyTex_.Get(), srcTex.Get());
                        hasFrame_.store(true, std::memory_order_release);
                    }
                }
            }
        } catch (...) {}
    }

    void Stop() {
        stopping_.store(true, std::memory_order_release);
        if (session_) {
            try { session_.Close(); } catch (...) {}
            session_ = nullptr;
        }
        if (framePool_) {
            try { framePool_.Close(); } catch (...) {}
            framePool_ = nullptr;
        }
        item_ = nullptr;
        copyTex_.Reset();
        copyW_ = 0;
        copyH_ = 0;
        hasFrame_.store(false, std::memory_order_release);
        running_ = false;
        monitor_ = nullptr;
    }

    void Shutdown() {
        Stop();
        blurEffect_.Reset();
        shiftEffect_.Reset();
        cropEffect_.Reset();
        ditherBorder_.Reset();
        ditherEffect_.Reset();
        lensComposite_.Reset();
        for (auto& e : lensDisp_) e.Reset();
        for (auto& e : lensChan_) e.Reset();
        for (auto& b : lensMaps_) b.Reset();
        lensW_ = lensH_ = lensR_ = 0;
        graphicsDevice_ = nullptr;
        d2dCtx_ = nullptr;
        d3dCtx_ = nullptr;
        d3dDevice_ = nullptr;
    }

    bool DrawGlassBackdrop(ID2D1DeviceContext* ctx, D2D1_RECT_F localRect, POINT stageOrigin,
                           float radius, bool morphing, ID2D1Geometry* clipMask) {
        if (!running_ || !ctx || !clipMask) return false;
        PollLatestFrame();
        if (!hasFrame_.load(std::memory_order_acquire)) return false;
        const int w = static_cast<int>(std::ceil(localRect.right - localRect.left));
        const int h = static_cast<int>(std::ceil(localRect.bottom - localRect.top));
        if (w <= 4 || h <= 4) return false;

        ComPtr<ID3D11Texture2D> tex = copyTex_;
        const UINT texW = copyW_;
        const UINT texH = copyH_;
        if (!tex || texW == 0 || texH == 0) return false;

        ComPtr<IDXGISurface> surf;
        if (FAILED(tex.As(&surf)) || !surf) return false;
        const D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        ComPtr<ID2D1Bitmap1> desktopBmp;
        if (FAILED(ctx->CreateBitmapFromDxgiSurface(surf.Get(), &bp, &desktopBmp)) || !desktopBmp) return false;

        const float sx = static_cast<float>(stageOrigin.x - monitorRect_.left) + localRect.left;
        const float sy = static_cast<float>(stageOrigin.y - monitorRect_.top) + localRect.top;
        const float pad = 24.0f;
        const float cl = std::clamp(sx - pad, 0.0f, static_cast<float>(texW - 1));
        const float ct = std::clamp(sy - pad, 0.0f, static_cast<float>(texH - 1));
        const float cr = std::clamp(sx + static_cast<float>(w) + pad, cl + 1.0f, static_cast<float>(texW));
        const float cb = std::clamp(sy + static_cast<float>(h) + pad, ct + 1.0f, static_cast<float>(texH));

        if (!cropEffect_ && FAILED(ctx->CreateEffect(CLSID_D2D1Crop, &cropEffect_))) return false;
        if (!blurEffect_ && FAILED(ctx->CreateEffect(CLSID_D2D1GaussianBlur, &blurEffect_))) return false;
        if (!shiftEffect_ && FAILED(ctx->CreateEffect(CLSID_D2D12DAffineTransform, &shiftEffect_))) return false;
        const bool fp16 = ctx->IsBufferPrecisionSupported(D2D1_BUFFER_PRECISION_16BPC_FLOAT) != FALSE;
        cropEffect_->SetInput(0, desktopBmp.Get());
        cropEffect_->SetValue(D2D1_CROP_PROP_RECT, D2D1::Vector4F(cl, ct, cr, cb));
        blurEffect_->SetInputEffect(0, cropEffect_.Get());
        blurEffect_->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, 16.0f);
        blurEffect_->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        blurEffect_->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION,
                              morphing ? static_cast<UINT32>(1) : static_cast<UINT32>(2));
        if (fp16) {
            blurEffect_->SetValue(D2D1_PROPERTY_PRECISION, D2D1_BUFFER_PRECISION_16BPC_FLOAT);
        }

        shiftEffect_->SetInputEffect(0, blurEffect_.Get());
        shiftEffect_->SetValue(D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, D2D1::Matrix3x2F::Translation(-sx, -sy));
        shiftEffect_->SetValue(D2D1_2DAFFINETRANSFORM_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        if (fp16) {
            shiftEffect_->SetValue(D2D1_PROPERTY_PRECISION, D2D1_BUFFER_PRECISION_16BPC_FLOAT);
        }

        ComPtr<ID2D1Image> blurOut;
        shiftEffect_->GetOutput(&blurOut);
        if (!blurOut) return false;

        ComPtr<ID2D1Image> finalImg = blurOut;
        if (EnsureLensMaps(ctx, w, h, static_cast<int>(std::lround(radius))) && EnsureLensEffects(ctx)) {
            const float lensScale = std::clamp(std::min(static_cast<float>(w), static_cast<float>(h)) * 0.14f, 6.0f, 18.0f);
            for (int c = 0; c < 3; ++c) {
                lensDisp_[c]->SetInput(0, blurOut.Get());
                lensDisp_[c]->SetInput(1, lensMaps_[c].Get());
                lensDisp_[c]->SetValue(D2D1_DISPLACEMENTMAP_PROP_SCALE, lensScale);
            }
            ComPtr<ID2D1Image> lensOut;
            lensComposite_->GetOutput(&lensOut);
            if (lensOut) finalImg = lensOut;
        }

        if (EnsureDither(ctx, fp16)) {
            ditherEffect_->SetInput(0, finalImg.Get());
            ComPtr<ID2D1Image> dithOut;
            ditherEffect_->GetOutput(&dithOut);
            if (dithOut) finalImg = dithOut;
        }

        ctx->PushLayer(D2D1::LayerParameters1(localRect, clipMask, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                              D2D1::IdentityMatrix(), 1.0f, nullptr, D2D1_LAYER_OPTIONS1_NONE),
                       nullptr);
        const D2D1_POINT_2F dstPt = D2D1::Point2F(localRect.left, localRect.top);
        const D2D1_RECT_F srcRc = D2D1::RectF(0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h));
        ctx->DrawImage(finalImg.Get(), &dstPt, &srcRc, D2D1_INTERPOLATION_MODE_LINEAR, D2D1_COMPOSITE_MODE_SOURCE_OVER);
        ctx->PopLayer();
        return true;
    }

   private:
    bool EnsureDither(ID2D1DeviceContext* ctx, bool fp16) {
        if (ditherEffect_) return true;
        std::array<BYTE, 64 * 64 * 4> noise{};
        for (int y = 0; y < 64; ++y) {
            for (int x = 0; x < 64; ++x) {
                const float n = std::fmod(52.9829189f * std::fmod(0.06711056f * x + 0.00583715f * y, 1.0f), 1.0f);
                const BYTE v = static_cast<BYTE>(std::clamp(n, 0.0f, 1.0f) * 255.0f);
                const size_t i = static_cast<size_t>((y * 64 + x) * 4);
                noise[i] = noise[i + 1] = noise[i + 2] = v;
                noise[i + 3] = 255;
            }
        }
        const auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
        ComPtr<ID2D1Bitmap1> bmp;
        if (FAILED(ctx->CreateBitmap(D2D1::SizeU(64, 64), noise.data(), 64 * 4, &bp, &bmp))) return false;
        if (FAILED(ctx->CreateEffect(CLSID_D2D1Border, &ditherBorder_))) return false;
        if (FAILED(ctx->CreateEffect(CLSID_D2D1ArithmeticComposite, &ditherEffect_))) return false;
        ditherBorder_->SetInput(0, bmp.Get());
        ditherBorder_->SetValue(D2D1_BORDER_PROP_EDGE_MODE_X, D2D1_BORDER_EDGE_MODE_WRAP);
        ditherBorder_->SetValue(D2D1_BORDER_PROP_EDGE_MODE_Y, D2D1_BORDER_EDGE_MODE_WRAP);
        ditherEffect_->SetInputEffect(1, ditherBorder_.Get());
        ditherEffect_->SetValue(D2D1_ARITHMETICCOMPOSITE_PROP_COEFFICIENTS, D2D1::Vector4F(0.0f, 1.0f, 2.0f / 255.0f, -1.0f / 255.0f));
        ditherEffect_->SetValue(D2D1_ARITHMETICCOMPOSITE_PROP_CLAMP_OUTPUT, TRUE);
        if (fp16) ditherEffect_->SetValue(D2D1_PROPERTY_PRECISION, D2D1_BUFFER_PRECISION_16BPC_FLOAT);
        return true;
    }

    bool EnsureLensEffects(ID2D1DeviceContext* ctx) {
        if (lensComposite_) return true;
        if (FAILED(ctx->CreateEffect(CLSID_D2D1Composite, &lensComposite_))) return false;
        lensComposite_->SetInputCount(3);
        lensComposite_->SetValue(D2D1_COMPOSITE_PROP_MODE, D2D1_COMPOSITE_MODE_PLUS);
        for (int c = 0; c < 3; ++c) {
            if (FAILED(ctx->CreateEffect(CLSID_D2D1DisplacementMap, &lensDisp_[c]))) return false;
            lensDisp_[c]->SetValue(D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT, D2D1_CHANNEL_SELECTOR_R);
            lensDisp_[c]->SetValue(D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT, D2D1_CHANNEL_SELECTOR_G);
            if (FAILED(ctx->CreateEffect(CLSID_D2D1ColorMatrix, &lensChan_[c]))) return false;
            D2D1_MATRIX_5X4_F m = {};
            if (c == 0) m._11 = 1.0f;
            if (c == 1) m._22 = 1.0f;
            if (c == 2) m._33 = 1.0f;
            m._44 = (c == 0) ? 1.0f : 0.0f;
            m._54 = 0.0f;
            lensChan_[c]->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX, m);
            lensChan_[c]->SetValue(D2D1_COLORMATRIX_PROP_ALPHA_MODE, D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED);
            lensChan_[c]->SetInputEffect(0, lensDisp_[c].Get());
            lensComposite_->SetInputEffect(c, lensChan_[c].Get());
        }
        return true;
    }

    bool EnsureLensMaps(ID2D1DeviceContext* ctx, int w, int h, int r) {
        r = std::clamp(r, 1, std::max(1, std::min(w, h) / 2));
        if (lensMaps_[0] && lensW_ == w && lensH_ == h && lensR_ == r) return true;
        const size_t count = static_cast<size_t>(w) * static_cast<size_t>(h);
        std::array<std::vector<std::array<float, 4>>, 3> maps;
        for (auto& m : maps) m.resize(count);
        const double minD = static_cast<double>(std::min(w, h));
        const double rimBand = std::clamp(minD * 0.08, 4.0, 16.0);
        const double scale = std::clamp(minD * 0.14, 6.0, 18.0);
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                const double px = x + 0.5, py = y + 0.5;
                const double dx = std::min(px, static_cast<double>(w) - px);
                const double dy = std::min(py, static_cast<double>(h) - py);
                const double dist = std::min(dx, dy);
                double nx = (px < w * 0.5) ? -1.0 : 1.0;
                double ny = (py < h * 0.5) ? -1.0 : 1.0;
                if (dx < dy) ny = 0.0; else nx = 0.0;
                const double t = std::clamp(dist / rimBand, 0.0, 1.0);
                const double s = 1.0 - (t * t * t * (t * (t * 6.0 - 15.0) + 10.0));
                const double amp = scale * 0.35 * s;
                const double chroma = 0.55 * s;
                const size_t i = static_cast<size_t>(y) * w + x;
                for (int c = 0; c < 3; ++c) {
                    const double disp = 1.0 - c;
                    const double ox = (-0.25 * nx + 0.65 * ny) * amp + nx * chroma * disp;
                    const double oy = (-0.25 * ny - 0.65 * nx) * amp + ny * chroma * disp;
                    maps[c][i] = {static_cast<float>(0.5 + ox / scale), static_cast<float>(0.5 + oy / scale), 0.5f, 1.0f};
                }
            }
        }
        const auto bp = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_R32G32B32A32_FLOAT, D2D1_ALPHA_MODE_IGNORE));
        for (int c = 0; c < 3; ++c) {
            lensMaps_[c].Reset();
            if (FAILED(ctx->CreateBitmap(D2D1::SizeU(w, h), maps[c].data(), static_cast<UINT32>(w * 16), &bp, &lensMaps_[c]))) {
                return false;
            }
        }
        lensW_ = w;
        lensH_ = h;
        lensR_ = r;
        return true;
    }

    ID3D11Device* d3dDevice_ = nullptr;
    ID3D11DeviceContext* d3dCtx_ = nullptr;
    ID2D1DeviceContext* d2dCtx_ = nullptr;
    winrt::Windows::Graphics::DirectX::Direct3D11::IDirect3DDevice graphicsDevice_{nullptr};
    winrt::Windows::Graphics::Capture::GraphicsCaptureItem item_{nullptr};
    winrt::Windows::Graphics::Capture::Direct3D11CaptureFramePool framePool_{nullptr};
    winrt::Windows::Graphics::Capture::GraphicsCaptureSession session_{nullptr};
    winrt::event_token frameToken_{};
    std::atomic<bool> stopping_{false};
    std::atomic<int> inFlight_{0};
    std::atomic<bool> hasFrame_{false};
    bool running_ = false;
    HMONITOR monitor_ = nullptr;
    RECT monitorRect_ = {};
    std::mutex texMutex_;
    ComPtr<ID3D11Texture2D> copyTex_;
    UINT copyW_ = 0, copyH_ = 0;
    ComPtr<ID2D1Effect> cropEffect_;
    ComPtr<ID2D1Effect> blurEffect_;
    ComPtr<ID2D1Effect> shiftEffect_;
    ComPtr<ID2D1Effect> ditherBorder_;
    ComPtr<ID2D1Effect> ditherEffect_;
    ComPtr<ID2D1Effect> lensComposite_;
    std::array<ComPtr<ID2D1Effect>, 3> lensDisp_;
    std::array<ComPtr<ID2D1Effect>, 3> lensChan_;
    std::array<ComPtr<ID2D1Bitmap1>, 3> lensMaps_;
    int lensW_ = 0, lensH_ = 0, lensR_ = 0;
};

class Renderer {
   public:
    void PauseWgcCapture() {
        wgcGlass_.Stop();
    }

    void SetSpringVelocity(float vx, float vy) {
        lastSpringVelX_ = vx;
        lastSpringVelY_ = vy;
    }

    bool IsGpuDcompActive() const {
        return useGpuDcomp_;
    }

    void ShutdownGpu() {
        wgcGlass_.Shutdown();
        swapTargetBitmap_.Reset();
        if (dcompVisual_) dcompVisual_->SetContent(nullptr);
        if (dcompTarget_) dcompTarget_->SetRoot(nullptr);
        if (dcompDevice_) dcompDevice_->Commit();
        dcompVisual_.Reset();
        dcompTarget_.Reset();
        dcompDevice_.Reset();
        swapChain_.Reset();
        d2dContext_.Reset();
        d2dDevice_.Reset();
        d2dFactory1_.Reset();
        dxgiDevice_.Reset();
        d3dContext_.Reset();
        d3dDevice_.Reset();
        useGpuDcomp_ = false;
    }

    bool RecreateGpuSwapChain(int w, int h) {
        if (!useGpuDcomp_ || !dxgiDevice_ || !d2dContext_ || !dcompVisual_ || w <= 0 || h <= 0) return false;
        d2dContext_->SetTarget(nullptr);
        swapTargetBitmap_.Reset();
        if (!swapChain_) {
            ComPtr<IDXGIAdapter> adapter;
            ComPtr<IDXGIFactory2> factory;
            if (FAILED(dxgiDevice_->GetAdapter(&adapter)) || !adapter) return false;
            if (FAILED(adapter->GetParent(IID_PPV_ARGS(&factory))) || !factory) return false;
            DXGI_SWAP_CHAIN_DESC1 desc = {};
            desc.Width = static_cast<UINT>(w);
            desc.Height = static_cast<UINT>(h);
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            desc.BufferCount = 2;
            desc.Scaling = DXGI_SCALING_STRETCH;
            desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
            if (FAILED(factory->CreateSwapChainForComposition(d3dDevice_.Get(), &desc, nullptr, &swapChain_))) {
                return false;
            }
            dcompVisual_->SetContent(swapChain_.Get());
            dcompDevice_->Commit();
        } else {
            if (FAILED(swapChain_->ResizeBuffers(2, static_cast<UINT>(w), static_cast<UINT>(h), DXGI_FORMAT_B8G8R8A8_UNORM, 0))) {
                return false;
            }
        }
        ComPtr<IDXGISurface> backBuf;
        if (FAILED(swapChain_->GetBuffer(0, IID_PPV_ARGS(&backBuf))) || !backBuf) return false;
        const auto props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(d2dContext_->CreateBitmapFromDxgiSurface(backBuf.Get(), &props, &swapTargetBitmap_))) return false;
        d2dContext_->SetTarget(swapTargetBitmap_.Get());
        bitmapWidth_ = w;
        bitmapHeight_ = h;
        return true;
    }

    bool TryInitGpuDcomp(HWND hwnd) {
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        D3D_FEATURE_LEVEL chosen{};
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                       levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, &d3dDevice_, &chosen, &d3dContext_);
        if (FAILED(hr)) return false;
        if (FAILED(d3dDevice_.As(&dxgiDevice_)) || !dxgiDevice_) return false;
        D2D1_FACTORY_OPTIONS opts = {};
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &opts,
                                     reinterpret_cast<void**>(d2dFactory1_.GetAddressOf())))) return false;
        d2dFactory1_.As(&d2dFactory_);
        if (FAILED(d2dFactory1_->CreateDevice(dxgiDevice_.Get(), &d2dDevice_))) return false;
        if (FAILED(d2dDevice_->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &d2dContext_))) return false;
        if (FAILED(DCompositionCreateDevice(dxgiDevice_.Get(), __uuidof(IDCompositionDevice),
                                            reinterpret_cast<void**>(dcompDevice_.GetAddressOf())))) return false;
        if (FAILED(dcompDevice_->CreateTargetForHwnd(hwnd, TRUE, &dcompTarget_))) return false;
        if (FAILED(dcompDevice_->CreateVisual(&dcompVisual_))) return false;
        if (FAILED(dcompTarget_->SetRoot(dcompVisual_.Get()))) return false;
        d2dContext_.As(&target_);
        useGpuDcomp_ = true;
        if (!RecreateGpuSwapChain(520, 140)) {
            ShutdownGpu();
            return false;
        }
        wgcGlass_.Initialize(d3dDevice_.Get(), d3dContext_.Get(), d2dContext_.Get());
        return true;
    }

    bool Initialize(HWND hwnd, bool allowGpuDcomp = true) {
        hwnd_ = hwnd;
        HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                         reinterpret_cast<IUnknown**>(dwriteFactory_.GetAddressOf()));
        if (FAILED(hr)) return false;

        if (allowGpuDcomp && TryInitGpuDcomp(hwnd)) {
            const Settings initialSettings = GetSettingsCopy();
            EnsureTextFormats(initialSettings.sizeScale, initialSettings.fontFamily, initialSettings.textScale);
            return true;
        }

        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                               reinterpret_cast<void**>(d2dFactory_.GetAddressOf()));
        if (FAILED(hr)) return false;

        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0.0f, 0.0f, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE);
        hr = d2dFactory_->CreateDCRenderTarget(&props, &dcTarget_);
        if (FAILED(hr)) return false;
        dcTarget_.As(&target_);

        const Settings initialSettings = GetSettingsCopy();
        EnsureTextFormats(initialSettings.sizeScale, initialSettings.fontFamily, initialSettings.textScale);
        return CreateBackingBitmap(520, 140);
    }

    bool Render(const SharedState& state, const Settings& settings, const Activity& primary,
                const std::optional<Activity>& secondary, float width, float height,
                float nudge, bool hover, bool pinned, double now) {
        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);

        width = std::max(width, 0.0f);
        if (UsesFixedStage(settings)) {

            width = std::min(width, kStageContentWidth * settings.sizeScale);
            height = std::min(height, kStageContentHeight * settings.sizeScale);
        }

        const StageLayout stage = ComputeStageLayout(settings, width, height);
        const int pixelWidth = stage.width;
        const int pixelHeight = stage.height;

        const bool flushTop = settings.notchStyle || settings.borderMergedMode;
        const float top = stage.pillTop + (flushTop ? std::max(0.0f, nudge) : nudge);
        const float left = stage.pillLeft;

        const BYTE alpha = static_cast<BYTE>(Clamp(settings.pillOpacity, 0.35f, 1.0f) * 255.0f);
        const bool sizeChanged = pixelWidth != bitmapWidth_ || pixelHeight != bitmapHeight_;
        const bool moved = stage.origin.x != lastOrigin_.x || stage.origin.y != lastOrigin_.y;


        const bool fullPaint = !kUseDirtyRect || !stageValid_ || sizeChanged || moved ||
                               alpha != lastAlpha_ || (now - lastFullPaint_) > 1.0;

        stageOrigin_ = stage.origin;
        if (useGpuDcomp_) {
            if (settings.liquidGlass) {
                wgcGlass_.EnsureRunning(GetAnchorMonitorFor(settings.targetMonitor));
            } else {
                wgcGlass_.Stop();
            }
        }
        if (sizeChanged) {
            if (useGpuDcomp_) {
                if (!RecreateGpuSwapChain(pixelWidth, pixelHeight)) return false;
            } else if (!CreateBackingBitmap(pixelWidth, pixelHeight)) {
                return false;
            }
        } else if (g_layoutDirty.exchange(false)) {
            upkeepPending_ = true;
        }
        if (upkeepPending_) {
            if (now - lastUpkeepAt_ > 0.25) {
                upkeepPending_ = false;
                lastUpkeepAt_ = now;
                ApplyOverlayZOrder(hwnd_, pixelWidth, pixelHeight);
            } else {
                g_layoutDirty = true;
            }
        }


        RECT bounds;
        bounds.left = std::max(0, static_cast<int>(std::floor(left - kRenderPadX - 4.0f)));
        bounds.top = std::max(0, static_cast<int>(std::floor(top - kRenderPadY - 12.0f)));
        bounds.right = std::min(pixelWidth, static_cast<int>(std::ceil(left + width + kRenderPadX + 4.0f)));
        bounds.bottom = std::min(pixelHeight, static_cast<int>(std::ceil(top + height + kRenderPadY + 12.0f)));

        RECT dirty = {0, 0, pixelWidth, pixelHeight};
        if (!fullPaint) {
            UnionRect(&dirty, &lastBounds_, &bounds);
        }

        if (IsRectEmpty(&dirty)) {
            dirty = RECT{0, 0, pixelWidth, pixelHeight};
        }


        HRESULT hr = S_OK;
        if (!useGpuDcomp_) {
            RECT rc = dirty;
            hr = dcTarget_->BindDC(memDc_, &rc);
            if (FAILED(hr)) return false;
        }
        pillCount_ = 0;
        glassDrawnThisFrame_ = false;
        target_->BeginDraw();
        if (!useGpuDcomp_) {
            target_->SetTransform(D2D1::Matrix3x2F::Translation(-static_cast<float>(dirty.left),
                                                                -static_cast<float>(dirty.top)));
            target_->PushAxisAlignedClip(
                D2D1::RectF(static_cast<float>(dirty.left), static_cast<float>(dirty.top),
                            static_cast<float>(dirty.right), static_cast<float>(dirty.bottom)),
                D2D1_ANTIALIAS_MODE_ALIASED);
        } else {
            target_->SetTransform(D2D1::Matrix3x2F::Identity());
        }
        target_->Clear(D2D1::ColorF(0, 0.0f));
        BeginFrameResources();

        EnsureBrushes(settings, state, now);
        settingsOpacity_ = settings.pillOpacity;

        const bool gameMetricsPresent = primary.kind == IslandKind::Idle &&
            (settings.gameOverlay || g_gameOverlayPinned.load());

        islandHiding_ = primary.width < 1.0f && primary.height < 1.0f && !secondary;

        const float hoverScale = (settings.expandOnHover && ((hover && !gameMetricsPresent) || pinned)) ? 1.025f : 1.0f;
        const float scale = hoverScale;
        hoverScale_ = scale;


        if (width >= 2.0f && height >= 2.0f) {
            if (secondary) {
                const float gap = 12.0f * settings.sizeScale;
                const float maxH = std::max(primary.height, secondary->height);


                const bool hangFromTop = settings.notchStyle || settings.borderMergedMode;
                const float pTop = hangFromTop ? top : top + (maxH - primary.height) * 0.5f;
                const float sTop = hangFromTop ? top : top + (maxH - secondary->height) * 0.5f;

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

        if (!useGpuDcomp_) {
            target_->PopAxisAlignedClip();
        }
        hr = target_->EndDraw();
        if (FAILED(hr)) {
            stageValid_ = false;
            return false;
        }

        bool presented = false;
        if (useGpuDcomp_) {
            if (sizeChanged || moved || !stageValid_) {
                SetWindowPos(hwnd_, nullptr, stage.origin.x, stage.origin.y, pixelWidth, pixelHeight,
                             SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            }
            if (lastDcompRgnCount_ >= 0) {
                SetWindowRgn(hwnd_, nullptr, FALSE);
                lastDcompRgnCount_ = -1;
            }
            presented = SUCCEEDED(swapChain_->Present(0, 0));
            if (presented && dcompDevice_) {
                dcompDevice_->Commit();
            }
        } else {
            POINT src = {0, 0};
            SIZE size = {bitmapWidth_, bitmapHeight_};
            POINT dst = stage.origin;
            BLENDFUNCTION blend = {};
            blend.BlendOp = AC_SRC_OVER;
            blend.SourceConstantAlpha = alpha;
            blend.AlphaFormat = AC_SRC_ALPHA;
            UPDATELAYEREDWINDOWINFO info = {};
            info.cbSize = sizeof(info);
            info.pptDst = &dst;
            info.psize = &size;
            info.hdcSrc = memDc_;
            info.pptSrc = &src;
            info.pblend = &blend;
            info.dwFlags = ULW_ALPHA;
            info.prcDirty = fullPaint ? nullptr : &dirty;
            presented = UpdateLayeredWindowIndirect(hwnd_, &info) != FALSE;
        }
        if (presented) {
            stageValid_ = true;
            lastOrigin_ = stage.origin;
            lastBounds_ = bounds;
            lastAlpha_ = alpha;
            if (fullPaint) lastFullPaint_ = now;
            g_pillClientRect = PillClientRect{left, top, left + width, top + height, true};
        } else {
            stageValid_ = false;
        }

        if (presented) {
            if (glassDrawnThisFrame_) {
                DwmBackdrop::HideAll();
            } else {
                DwmBackdrop::Sync(hwnd_, stage.origin, pillRects_, pillRadii_, pillCount_,
                                  settings.notchStyle, settings.backdropMaterial, pillBgColor_,
                                  settings.backdropTint);
            }
        }
        return presented;
    }

    void Shutdown() {
        ReleaseCachedResources();
        marqueeTitleCache_.layout.Reset();
        marqueeArtistCache_.layout.Reset();
        marqueeAlbumCache_.layout.Reset();
        marqueeClipboardCache_.layout.Reset();
        marqueeNotificationCache_.layout.Reset();
        scratchColorBrush_.Reset();
        lyricsActiveTextFormat_.Reset();
        lyricsActiveFitTextFormat_.Reset();
        karaokeCache_.layout.Reset();

        artBitmap_.Reset();
        notificationIconBitmap_.Reset();
        mediaSourceIconBitmap_.Reset();
        clipboardIconBitmap_.Reset();
        clipboardImageBitmap_.Reset();
        accentBrush_.Reset();
        redBrush_.Reset();
        textBrush_.Reset();
        mutedBrush_.Reset();
        tintBrush_.Reset();
        shadowBrush_.Reset();
        micDotBrush_.Reset();
        micGlowBrush_.Reset();
        camDotBrush_.Reset();
        camGlowBrush_.Reset();
        weatherDescFormat_.Reset();
        micGlowBrush_.Reset();
        camDotBrush_.Reset();
        camGlowBrush_.Reset();
        target_.Reset();
        textFormat_.Reset();
        smallTextFormat_.Reset();
        boldTextFormat_.Reset();
        hugeTextFormat_.Reset();
        clockFormat_.Reset();
        iconFormat_.Reset();
        mediaPlayIconFormat_.Reset();
        mediaNavIconFormat_.Reset();
        idleTextFormat_.Reset();
        calDayLargeFormat_.Reset();
        calGridFormat_.Reset();
        dwriteFactory_.Reset();
        skipTriFull_.Reset();
        skipTriNotch_.Reset();
        titleOld_.clear();
        titleNew_.clear();
        titleAnimActive_ = false;
        roundJoinStyle_.Reset();
        artFlipOld_.Reset();
        pillArtOld_.Reset();
        pillArtLast_.Reset();
        pillArtStart_ = -1.0;
        pillArtInit_ = false;
        swapArtist_.prevCache.layout.Reset();
        swapAlbum_.prevCache.layout.Reset();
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


    IdleStripMetrics MeasureIdleStrip(const SharedState& state, const Settings& settings,
                                      double now) {


        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);

        IdleStripMetrics metrics;
        IDWriteTextFormat* fmt = idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring clock = FormatIslandTime(local, settings.clockFollowSystem,
                                                    settings.use24HourClock, settings.showSeconds);
        metrics.clockWidth =
            MeasureTextWidthCached(WidestDigitForm(clock), fmt, idleClockWidthCache_);

        metrics.hasWeather = settings.weather;
        if (metrics.hasWeather) {


            const bool hasData = state.weather.hasData && (now - state.weather.lastUpdated < 3600.0);
            wchar_t label[32] = {};
            if (hasData) {
                std::wstring icon = L"\U0001F321\uFE0F";
                std::wstring desc = state.weather.weatherDesc;
                GetWeatherIconAndText(state.weather.weatherCode, icon, desc);
                swprintf_s(label, L"%s %.0f\x00B0", icon.c_str(), state.weather.temperature);
            } else {
                wcscpy_s(label, ARRAYSIZE(label), L"\U0001F321\uFE0F --\x00B0");
            }
            metrics.weatherWidth =
                MeasureTextWidthCached(WidestDigitForm(label), fmt, idleWeatherWidthCache_);
        }

        metrics.hasPrivacy =
            (state.system.micActive && settings.privacyDots && settings.privacyDotsMic) ||
            (state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam);

        float total = IdleStripLayout::kPadX * 2.0f + metrics.clockWidth;
        if (metrics.hasWeather) {
            total += IdleStripLayout::kSlotGap * 2.0f + IdleStripLayout::kDividerWidth +
                     metrics.weatherWidth;
        }
        if (metrics.hasPrivacy) {
            total += IdleStripLayout::kPrivacyReserve;
        }

        total = std::ceil(total / IdleStripLayout::kWidthQuantum) * IdleStripLayout::kWidthQuantum;
        metrics.totalWidth = Clamp(total, IdleStripLayout::kMinWidth, IdleStripLayout::kMaxWidth);
        return metrics;
    }


    MediaPillMetrics MeasureMediaPill(const SharedState& state, const Settings& settings) {
        (void)state;
        MediaPillMetrics metrics;
        if (!settings.mediaPillClock) {
            return metrics;
        }

        EnsureTextFormats(settings.sizeScale, settings.fontFamily, settings.textScale);
        IDWriteTextFormat* fmt = idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring clock = FormatIslandTime(local, settings.clockFollowSystem,
                                                    settings.use24HourClock, settings.showSeconds);
        metrics.clockWidth =
            MeasureTextWidthCached(WidestDigitForm(clock), fmt, idleClockWidthCache_);

        float section = MediaPillLayout::kClockPadLeft + metrics.clockWidth +
                        MediaPillLayout::kSlotGap + MediaPillLayout::kDividerWidth;
        section = std::ceil(section / MediaPillLayout::kWidthQuantum) * MediaPillLayout::kWidthQuantum;
        metrics.sectionWidth = section;
        metrics.totalWidth = MediaPillLayout::kBaseWidth + section;
        return metrics;
    }

   private:


    struct TextWidthCache {
        std::wstring key;
        float width = 0.0f;
        bool valid = false;
    };
    TextWidthCache idleClockWidthCache_;
    TextWidthCache idleWeatherWidthCache_;

    float MeasureTextWidthCached(const std::wstring& text, IDWriteTextFormat* fmt,
                                 TextWidthCache& cache) {
        if (cache.valid && cache.key == text) {
            return cache.width;
        }

        float width = 0.0f;
        if (fmt && dwriteFactory_ && !text.empty()) {
            ComPtr<IDWriteTextLayout> layout;


            if (SUCCEEDED(dwriteFactory_->CreateTextLayout(
                    text.c_str(), static_cast<UINT32>(text.size()), fmt,
                    4096.0f, IdleStripLayout::kHeight, &layout)) &&
                layout) {
                DWRITE_TEXT_METRICS tm = {};
                if (SUCCEEDED(layout->GetMetrics(&tm))) {
                    width = std::max(tm.width, tm.widthIncludingTrailingWhitespace);
                }
            }
        }

        cache.key = text;
        cache.width = width;
        cache.valid = true;
        return width;
    }

    bool CreateBackingBitmap(int width, int height) {
        const int logicalW = width;
        const int logicalH = height;


        if (dib_ && width <= bitmapCapW_ && height <= bitmapCapH_) {
            bitmapWidth_ = width;
            bitmapHeight_ = height;
            return true;
        }


        width = ((width + 63) / 64) * 64 + 64;
        height = ((height + 31) / 32) * 32 + 32;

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
        bitmapCapW_ = width;
        bitmapCapH_ = height;
        bitmapWidth_ = logicalW;
        bitmapHeight_ = logicalH;
        return true;
    }

    float lastFontScale_ = 0.0f;
    float lastTextScale_ = 0.0f;
    std::wstring lastFontFamily_;


    void EnsureTextFormats(float scale, const std::wstring& fontFamily, float textScale) {
        if (std::abs(scale - lastFontScale_) < 0.001f && fontFamily == lastFontFamily_ &&
            std::abs(textScale - lastTextScale_) < 0.001f) {
            return;
        }
        lastTextScale_ = textScale;
        const float ts = Clamp(textScale, 0.7f, 1.6f);


        idleClockWidthCache_.valid = false;
        idleWeatherWidthCache_.valid = false;

        textFormat_ = nullptr;
        smallTextFormat_ = nullptr;
        clockFormat_ = nullptr;
        boldTextFormat_ = nullptr;
        hugeTextFormat_ = nullptr;
        iconFormat_ = nullptr;
        mediaPlayIconFormat_ = nullptr;
        mediaNavIconFormat_ = nullptr;
        idleTextFormat_ = nullptr;
        calDayLargeFormat_ = nullptr;
        calGridFormat_ = nullptr;
        timeDashboardFormat_ = nullptr;
        dateDashboardFormat_ = nullptr;

        const wchar_t* defaultDisplay = L"Segoe UI Variable Display";
        const wchar_t* defaultSmall = L"Segoe UI Variable Small";
        const wchar_t* mainFamily = fontFamily.empty() ? defaultDisplay : fontFamily.c_str();
        const wchar_t* smallFamily = fontFamily.empty() ? defaultSmall : fontFamily.c_str();

        auto createFormat = [&](const wchar_t* family, const wchar_t* fallback,
                                DWRITE_FONT_WEIGHT weight, DWRITE_FONT_STYLE style,
                                DWRITE_FONT_STRETCH stretch, float size,
                                ComPtr<IDWriteTextFormat>& out) {
            HRESULT hr = dwriteFactory_->CreateTextFormat(
                family, nullptr, weight, style, stretch, size, L"", &out);
            if (FAILED(hr) || !out) {
                if (fallback && wcscmp(family, fallback) != 0) {
                    hr = dwriteFactory_->CreateTextFormat(
                        fallback, nullptr, weight, style, stretch, size, L"", &out);
                }
                if (FAILED(hr) || !out) {
                    dwriteFactory_->CreateTextFormat(
                        L"Segoe UI", nullptr, weight, style, stretch, size, L"", &out);
                }
            }
        };

        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 13.5f * ts, textFormat_);
        createFormat(smallFamily, defaultSmall,
                     DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 11.0f * ts, smallTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 18.0f * ts, clockFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 12.0f * ts, boldTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 42.0f * ts, hugeTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 13.0f * ts, idleTextFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 63.0f * ts, calDayLargeFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 14.4f * ts, calGridFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 56.0f * ts, timeDashboardFormat_);
        createFormat(mainFamily, defaultDisplay,
                     DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                     DWRITE_FONT_STRETCH_NORMAL, 16.0f * ts, dateDashboardFormat_);

        usingFluentIcons_ = false;
        ComPtr<IDWriteFontCollection> sysFonts;
        if (dwriteFactory_ && SUCCEEDED(dwriteFactory_->GetSystemFontCollection(&sysFonts, FALSE)) && sysFonts) {
            UINT32 fontIdx = 0;
            BOOL fontFound = FALSE;
            if (SUCCEEDED(sysFonts->FindFamilyName(L"Segoe Fluent Icons", &fontIdx, &fontFound)) && fontFound) {
                usingFluentIcons_ = true;
            }
        }

        const wchar_t* iconFontFamily = usingFluentIcons_ ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";

        HRESULT hrIcon = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 16.0f, L"", &iconFormat_);
        if (FAILED(hrIcon) || !iconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 16.0f, L"", &iconFormat_);
        }

        HRESULT hrPlay = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 18.0f, L"", &mediaPlayIconFormat_);
        if (FAILED(hrPlay) || !mediaPlayIconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 18.0f, L"", &mediaPlayIconFormat_);
        }

        HRESULT hrNav = dwriteFactory_->CreateTextFormat(
            iconFontFamily, nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"", &mediaNavIconFormat_);
        if (FAILED(hrNav) || !mediaNavIconFormat_) {
            dwriteFactory_->CreateTextFormat(
                L"Segoe MDL2 Assets", nullptr,
                DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"", &mediaNavIconFormat_);
        }

        if (textFormat_) {
            textFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (smallTextFormat_) {
            smallTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (boldTextFormat_) {
            boldTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);


            boldTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (hugeTextFormat_) {
            hugeTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            hugeTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            hugeTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (clockFormat_) {
            clockFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            clockFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            clockFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (idleTextFormat_) {
            idleTextFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            idleTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            idleTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (calDayLargeFormat_) {
            calDayLargeFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            calDayLargeFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            calDayLargeFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (calGridFormat_) {
            calGridFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            calGridFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            calGridFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (timeDashboardFormat_) {
            timeDashboardFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            timeDashboardFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            timeDashboardFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (dateDashboardFormat_) {
            dateDashboardFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            dateDashboardFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            dateDashboardFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (iconFormat_) {
            iconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        if (mediaPlayIconFormat_) {
            mediaPlayIconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            mediaPlayIconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            mediaPlayIconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (mediaNavIconFormat_) {
            mediaNavIconFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            mediaNavIconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            mediaNavIconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        if (fontFamily != lastFontFamily_) {
            marqueeTitleCache_.layout.Reset();
            marqueeArtistCache_.layout.Reset();
            marqueeAlbumCache_.layout.Reset();
            marqueeClipboardCache_.layout.Reset();
            marqueeNotificationCache_.layout.Reset();
            weatherDescFormat_.Reset();
            weatherDescFormatSize_ = -1.0f;
        }


        lyricsActiveTextFormat_.Reset();
        lyricsActiveTextFormatSize_ = -1.0f;
        lyricsActiveFitTextFormat_.Reset();
        lyricsActiveFitTextFormatSize_ = -1.0f;
        karaokeCache_.layout.Reset();
        karaokeCache_.valid = false;


        collapsedLyricCur_ = CollapsedLyricLine{};
        collapsedLyricPrev_ = CollapsedLyricLine{};
        collapsedLyricIdx_ = -2;

        lastFontScale_ = scale;
        lastFontFamily_ = fontFamily;
    }

    void EnsureBrushes(const Settings& settings, const SharedState& state, double now) {
        D2D1_COLOR_F targetAccent = settings.customAccent;
        if (settings.accentMode == AccentMode::System) {
            targetAccent = GetSystemAccentColor();
        } else if (settings.accentMode == AccentMode::Auto && state.media.art) {

            targetAccent = state.media.art->sampledAccent;
        } else {


            targetAccent = EnsureContrastAgainstBackground(targetAccent, settings.pillBgColor);
        }


        if (lastAccentTime_ < 0.0) {
            currentAccent_ = targetAccent;
            lastAccentTime_ = now;
        } else {
            const double dt = std::max(0.0, std::min(now - lastAccentTime_, 0.1));
            lastAccentTime_ = now;

            const float k = 1.0f - static_cast<float>(std::exp(-dt / 0.18));
            currentAccent_.r += (targetAccent.r - currentAccent_.r) * k;
            currentAccent_.g += (targetAccent.g - currentAccent_.g) * k;
            currentAccent_.b += (targetAccent.b - currentAccent_.b) * k;
            currentAccent_.a = 1.0f;
        }

        const D2D1_COLOR_F accent = currentAccent_;

        if (!accentBrush_) target_->CreateSolidColorBrush(accent, &accentBrush_);
        else accentBrush_->SetColor(accent);

        if (!redBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.27f, 0.27f, 1.0f), &redBrush_);


        D2D1_COLOR_F primary = settings.textPrimaryColor;
        primary.a = 0.98f;
        if (!textBrush_) target_->CreateSolidColorBrush(primary, &textBrush_);
        else textBrush_->SetColor(primary);

        D2D1_COLOR_F secondary = settings.textSecondaryColor;
        secondary.a = 0.90f;
        if (!mutedBrush_) target_->CreateSolidColorBrush(secondary, &mutedBrush_);
        else mutedBrush_->SetColor(secondary);


        pillBgColor_ = settings.pillBgColor;

        D2D1_COLOR_F tintColor = D2D1::ColorF(0.010f, 0.010f, 0.012f, settings.tintOpacity);
        if (!tintBrush_) target_->CreateSolidColorBrush(tintColor, &tintBrush_);
        else tintBrush_->SetColor(tintColor);

        if (!shadowBrush_) target_->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0.70f), &shadowBrush_);

        BuildMaterialTokens(settings);
    }


    struct MaterialTokens {
        D2D1_COLOR_F base{};
        D2D1_COLOR_F raised{};
        D2D1_COLOR_F raisedStrong{};
        D2D1_COLOR_F hairline{};
        D2D1_COLOR_F stroke{};
        D2D1_COLOR_F shadow{};
        D2D1_COLOR_F textPrimary{};
        D2D1_COLOR_F textSecondary{};
        D2D1_COLOR_F textTertiary{};
        D2D1_COLOR_F accent{};
        D2D1_COLOR_F accentSoft{};
        bool onDark = true;
        float opacity = 1.0f;
    };

    static D2D1_COLOR_F MixColor(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
        return D2D1::ColorF(a.r + (b.r - a.r) * t,
                            a.g + (b.g - a.g) * t,
                            a.b + (b.b - a.b) * t,
                            a.a + (b.a - a.a) * t);
    }

    static D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float alpha) {
        c.a = Clamp(alpha, 0.0f, 1.0f);
        return c;
    }


    struct LinearGradientSlot { ComPtr<ID2D1LinearGradientBrush> brush; uint64_t key = 0; };
    struct RadialGradientSlot { ComPtr<ID2D1RadialGradientBrush> brush; uint64_t key = 0; };

    struct ShapeKey {
        float l = 0, t = 0, r = 0, b = 0, radius = 0;
        bool notch = false;
        bool operator==(const ShapeKey& o) const {
            return l == o.l && t == o.t && r == o.r && b == o.b &&
                   radius == o.radius && notch == o.notch;
        }
    };
    struct ShapeEntry {
        ShapeKey key;
        ComPtr<ID2D1Geometry> geom;
        uint64_t lastUsed = 0;
    };
    static constexpr size_t kShapeCacheSize = 32;

    static uint32_t PackColor8(const D2D1_COLOR_F& c) {
        auto q = [](float v) { return static_cast<uint32_t>(Clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); };
        return (q(c.a) << 24) | (q(c.r) << 16) | (q(c.g) << 8) | q(c.b);
    }

    static uint64_t HashStops(const D2D1_GRADIENT_STOP* s, UINT32 n) {
        uint64_t h = 1469598103934665603ull;
        for (UINT32 i = 0; i < n; ++i) {
            h = (h ^ PackColor8(s[i].color)) * 1099511628211ull;
            h = (h ^ static_cast<uint64_t>(s[i].position * 1000.0f + 0.5f)) * 1099511628211ull;
        }
        return h;
    }


    void BeginFrameResources() {
        brushPoolUsed_ = 0;
        layerPoolUsed_ = 0;
    }


    ID2D1SolidColorBrush* AcquireBrush(const D2D1_COLOR_F& color) {
        if (brushPoolUsed_ >= brushPool_.size()) {
            ComPtr<ID2D1SolidColorBrush> b;
            if (FAILED(target_->CreateSolidColorBrush(color, &b)) || !b) {
                return nullptr;
            }
            brushPool_.push_back(std::move(b));
        }
        ID2D1SolidColorBrush* brush = brushPool_[brushPoolUsed_++].Get();
        brush->SetColor(color);
        brush->SetOpacity(1.0f);
        return brush;
    }


    ID2D1Layer* AcquireLayer() {
        if (layerPoolUsed_ >= layerPool_.size()) {
            ComPtr<ID2D1Layer> l;
            if (FAILED(target_->CreateLayer(&l)) || !l) {
                return nullptr;
            }
            layerPool_.push_back(std::move(l));
        }
        return layerPool_[layerPoolUsed_++].Get();
    }

    void SetPersistentBrush(ComPtr<ID2D1SolidColorBrush>& brush, const D2D1_COLOR_F& c) {
        if (!brush) {
            target_->CreateSolidColorBrush(c, &brush);
        } else {
            brush->SetColor(c);
        }
    }


    ID2D1LinearGradientBrush* UseLinearGradient(LinearGradientSlot& slot,
                                                const D2D1_GRADIENT_STOP* stops, UINT32 count,
                                                D2D1_POINT_2F start, D2D1_POINT_2F end) {
        const uint64_t key = HashStops(stops, count);
        if (!slot.brush || slot.key != key) {
            slot.brush.Reset();
            ComPtr<ID2D1GradientStopCollection> coll;
            if (FAILED(target_->CreateGradientStopCollection(stops, count, D2D1_GAMMA_2_2,
                                                             D2D1_EXTEND_MODE_CLAMP, &coll)) || !coll) {
                return nullptr;
            }
            if (FAILED(target_->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(start, end), coll.Get(), &slot.brush)) ||
                !slot.brush) {
                slot.brush.Reset();
                return nullptr;
            }
            slot.key = key;
        }
        slot.brush->SetStartPoint(start);
        slot.brush->SetEndPoint(end);
        return slot.brush.Get();
    }

    ID2D1RadialGradientBrush* UseRadialGradient(RadialGradientSlot& slot,
                                                const D2D1_GRADIENT_STOP* stops, UINT32 count,
                                                D2D1_POINT_2F center, float rx, float ry) {
        const uint64_t key = HashStops(stops, count);
        if (!slot.brush || slot.key != key) {
            slot.brush.Reset();
            ComPtr<ID2D1GradientStopCollection> coll;
            if (FAILED(target_->CreateGradientStopCollection(stops, count, D2D1_GAMMA_2_2,
                                                             D2D1_EXTEND_MODE_CLAMP, &coll)) || !coll) {
                return nullptr;
            }
            if (FAILED(target_->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(center, D2D1::Point2F(0, 0), rx, ry),
                    coll.Get(), &slot.brush)) ||
                !slot.brush) {
                slot.brush.Reset();
                return nullptr;
            }
            slot.key = key;
        }
        slot.brush->SetCenter(center);
        slot.brush->SetGradientOriginOffset(D2D1::Point2F(0, 0));
        slot.brush->SetRadiusX(rx);
        slot.brush->SetRadiusY(ry);
        return slot.brush.Get();
    }


    ComPtr<ID2D1Geometry> GetShapeGeometry(D2D1_RECT_F rect, float radius, bool notch) {
        const ShapeKey key{rect.left, rect.top, rect.right, rect.bottom, radius, notch};
        ShapeEntry* victim = &shapeCache_[0];
        for (ShapeEntry& e : shapeCache_) {
            if (e.geom && e.key == key) {
                e.lastUsed = ++shapeClock_;
                return e.geom;
            }
            if (e.lastUsed < victim->lastUsed) {
                victim = &e;
            }
        }

        ComPtr<ID2D1Geometry> geom;
        if (notch) {
            ComPtr<ID2D1PathGeometry> path = CreateNotchGeometry(rect, radius);
            if (path) path.As(&geom);
        }
        if (!geom) {
            ComPtr<ID2D1PathGeometry> g2 = CreateG2RoundedRectGeometry(d2dFactory_.Get(), rect, radius);
            if (g2) {
                g2.As(&geom);
            } else {
                ComPtr<ID2D1RoundedRectangleGeometry> rr;
                if (SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(
                        D2D1::RoundedRect(rect, radius, radius), &rr)) && rr) {
                    rr.As(&geom);
                }
            }
        }
        if (!geom) return nullptr;

        victim->key = key;
        victim->geom = geom;
        victim->lastUsed = ++shapeClock_;
        return geom;
    }

    void ReleaseCachedResources() {
        brushPool_.clear();
        layerPool_.clear();
        brushPoolUsed_ = 0;
        layerPoolUsed_ = 0;
        raisedBrush_.Reset();
        raisedStrongBrush_.Reset();
        depthGrad_ = LinearGradientSlot{};
        trackGrad_ = LinearGradientSlot{};
        bloomGrad_ = RadialGradientSlot{};
        swapGroupLayer_.Reset();
        for (ShapeEntry& e : shapeCache_) e = ShapeEntry{};
    }

    void BuildMaterialTokens(const Settings& settings) {
        MaterialTokens t;
        t.opacity = settingsOpacity_;
        t.base = pillBgColor_;


        const bool onDark = RelativeLuminance(t.base) < 0.45;
        t.onDark = onDark;

        const D2D1_COLOR_F white = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
        const D2D1_COLOR_F black = D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f);
        const D2D1_COLOR_F lift = onDark ? white : black;


        t.raised = WithAlpha(lift, onDark ? 0.085f : 0.062f);
        t.raisedStrong = WithAlpha(lift, onDark ? 0.150f : 0.105f);
        t.hairline = WithAlpha(lift, onDark ? 0.100f : 0.085f);
        t.shadow = WithAlpha(black, 0.55f);

        t.stroke = settings.contourBorderColor;
        t.accent = currentAccent_;
        t.accentSoft = WithAlpha(currentAccent_, 0.18f);

        t.textPrimary = WithAlpha(settings.textPrimaryColor, 0.98f);
        t.textSecondary = WithAlpha(settings.textSecondaryColor, 0.88f);


        t.textTertiary = WithAlpha(MixColor(settings.textSecondaryColor, t.base, 0.35f), 0.72f);

        material_ = t;
        SetPersistentBrush(raisedBrush_, t.raised);
        SetPersistentBrush(raisedStrongBrush_, t.raisedStrong);
    }

    void DrawPill(const SharedState& state, const Settings& settings, const Activity& activity,
                  D2D1_RECT_F rect, float scale, double now) {
        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float jellyDeform = Clamp((lastSpringVelX_ - lastSpringVelY_) / 6500.0f, -0.045f, 0.045f);
        const float sxJelly = 1.0f + jellyDeform;
        const float syJelly = 1.0f - jellyDeform * 0.62f;
        const float w = (rect.right - rect.left) * scale * sxJelly;
        const float h = (rect.bottom - rect.top) * scale * syJelly;
        rect = D2D1::RectF(cx - w * 0.5f, cy - h * 0.5f, cx + w * 0.5f, cy + h * 0.5f);

        float radius = settings.w11Style ? 8.0f * settings.sizeScale : (rect.bottom - rect.top) * 0.5f;
        if (settings.notchStyle) {
            radius = 16.0f * settings.sizeScale;
        } else if (!settings.w11Style) {
            radius = std::min(radius, 44.0f * settings.sizeScale);
        }
        if (pillCount_ < DwmBackdrop::kMaxPills) {
            pillRects_[pillCount_] = rect;
            pillRadii_[pillCount_] = radius;
            ++pillCount_;
        }
        DrawSoftShadow(rect, radius);

        bool glassDrawn = false;
        if (useGpuDcomp_ && settings.liquidGlass && d2dContext_) {
            const bool isMorphing = (std::fabs(lastSpringVelX_) > 4.0f || std::fabs(lastSpringVelY_) > 4.0f);
            ComPtr<ID2D1Geometry> glassMask = GetShapeGeometry(rect, radius, settings.notchStyle);
            if (glassMask) {
                glassDrawn = wgcGlass_.DrawGlassBackdrop(d2dContext_.Get(), rect, stageOrigin_, radius, isMorphing, glassMask.Get());
                if (glassDrawn) {
                    glassDrawnThisFrame_ = true;
                }
            }
        }
        DrawPillSurface(rect, radius, activity.kind, settings);
        if (glassDrawn || settings.liquidGlass) {
            const D2D1_GRADIENT_STOP fresnelStops[2] = {
                {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, material_.onDark ? 0.28f : 0.42f)},
                {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, material_.onDark ? 0.04f : 0.08f)},
            };
            ComPtr<ID2D1GradientStopCollection> fStops;
            ComPtr<ID2D1LinearGradientBrush> fBrush;
            if (SUCCEEDED(target_->CreateGradientStopCollection(fresnelStops, 2, &fStops)) && fStops &&
                SUCCEEDED(target_->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(D2D1::Point2F(rect.left, rect.top), D2D1::Point2F(rect.right, rect.bottom)),
                    fStops.Get(), &fBrush)) && fBrush) {
                DrawIslandShape(rect, radius, settings.w11Style, settings.notchStyle, fBrush.Get(), 1.15f);
            }
            POINT ptCur = {};
            if (GetCursorPos(&ptCur) && ScreenToClient(hwnd_, &ptCur)) {
                const float px = static_cast<float>(ptCur.x);
                const float py = static_cast<float>(ptCur.y);
                if (px >= rect.left - 80.0f && px <= rect.right + 80.0f &&
                    py >= rect.top - 80.0f && py <= rect.bottom + 80.0f) {
                    const D2D1_GRADIENT_STOP ptrStops[2] = {
                        {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, material_.onDark ? 0.14f : 0.20f)},
                        {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                    };
                    ComPtr<ID2D1GradientStopCollection> pStops;
                    ComPtr<ID2D1RadialGradientBrush> pBrush;
                    if (SUCCEEDED(target_->CreateGradientStopCollection(ptrStops, 2, &pStops)) && pStops &&
                        SUCCEEDED(target_->CreateRadialGradientBrush(
                            D2D1::RadialGradientBrushProperties(D2D1::Point2F(px, py), D2D1::Point2F(0, 0), 160.0f, 160.0f),
                            pStops.Get(), &pBrush)) && pBrush) {
                        FillIslandShape(rect, radius, settings.w11Style, settings.notchStyle, pBrush.Get());
                    }
                }
            }
        }

        if (activity.kind == IslandKind::Progress) {
            DrawProgressRing(rect, state.progress.percent);
        }

        if (activity.kind == IslandKind::BatteryLow) {
            const float pulse = 0.5f + 0.5f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 2.1));
            redBrush_->SetOpacity(0.45f + 0.45f * pulse);
            DrawIslandShape(rect, radius, settings.w11Style, settings.notchStyle, redBrush_.Get(), 2.0f);
            redBrush_->SetOpacity(1.0f);
        }


        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        D2D1_POINT_2F pillCenter = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        target_->SetTransform(D2D1::Matrix3x2F::Scale(settings.sizeScale, settings.sizeScale, pillCenter) * oldTransform);

        float invScale = 1.0f / settings.sizeScale;
        float unW = (rect.right - rect.left) * invScale;
        float unH = (rect.bottom - rect.top) * invScale;
        D2D1_RECT_F unscaledRect = D2D1::RectF(pillCenter.x - unW * 0.5f, pillCenter.y - unH * 0.5f, pillCenter.x + unW * 0.5f, pillCenter.y + unH * 0.5f);

        switch (activity.kind) {
            case IslandKind::Media:
                DrawMedia(state, unscaledRect, settings, now);
                break;
            case IslandKind::Clipboard:
                DrawClipboard(state, unscaledRect);
                break;
            case IslandKind::Notification:
                DrawNotification(state, unscaledRect);
                break;
            case IslandKind::Volume:
                DrawVolume(state, unscaledRect);
                break;
            case IslandKind::Brightness:
                DrawBrightness(state, unscaledRect);
                break;
            case IslandKind::CapsLock:
                DrawCapsLock(state, unscaledRect);
                break;
            case IslandKind::Device:
                DrawDevice(state, unscaledRect);
                break;
            case IslandKind::Bluetooth:
                DrawBluetoothDevice(state, unscaledRect);
                break;
            case IslandKind::Timer:
                DrawTimer(state, unscaledRect);
                break;
            case IslandKind::BatteryLow:
                DrawBattery(state, unscaledRect);
                break;
            case IslandKind::Progress:
                DrawProgress(state, unscaledRect);
                break;
            case IslandKind::DoNotDisturb:
                DrawDoNotDisturb(state, unscaledRect);
                break;
            case IslandKind::Lookup:
                DrawLookup(state, unscaledRect, settings, now);
                break;
            case IslandKind::Idle:
            default:
                DrawIdleDashboard(state, unscaledRect, settings, now);
                break;
        }


        DrawPrivacyDots(state, settings, unscaledRect, now);

        target_->SetTransform(oldTransform);
    }


    void DrawSoftShadow(D2D1_RECT_F rect, float radius) {

        if (!g_settings.dropShadow || g_settings.backdropMaterial != BackdropMaterial::None) {
            return;
        }

        const float spread = Clamp(14.0f * g_settings.sizeScale, 6.0f, kRenderPadY - 4.0f);
        const float yOffset = spread * 0.35f;
        constexpr int kSteps = 7;

        ID2D1SolidColorBrush* brush = AcquireBrush(material_.shadow);
        if (!brush) {
            return;
        }

        for (int i = kSteps; i >= 1; --i) {
            const float t = static_cast<float>(i) / static_cast<float>(kSteps);
            const float grow = spread * t;

            const float alpha = material_.shadow.a * (1.0f - t) * (1.0f - t) * 0.55f * settingsOpacity_;
            if (alpha <= 0.002f) {
                continue;
            }
            brush->SetOpacity(alpha);

            const D2D1_RECT_F shadowRect = D2D1::RectF(
                rect.left - grow, rect.top - grow * 0.55f + yOffset,
                rect.right + grow, rect.bottom + grow + yOffset);
            FillIslandShape(shadowRect, radius + grow, g_settings.w11Style,
                            g_settings.notchStyle, brush);
        }
        brush->SetOpacity(1.0f);
    }


    void FillSurfaceDepth(D2D1_RECT_F rect, float radius, bool strong) {
        const float h = rect.bottom - rect.top;
        if (h <= 2.0f) {
            return;
        }


        const float botA = (strong ? 0.085f : 0.060f) *
                           (material_.onDark ? 1.0f : 0.55f) * settingsOpacity_;


        static const D2D1_GRADIENT_STOP kStops[3] = {
            {0.0f,  D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f)},
            {0.45f, D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.25f)},
            {1.0f,  D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f)},
        };
        ID2D1LinearGradientBrush* brush = UseLinearGradient(
            depthGrad_, kStops, 3,
            D2D1::Point2F(rect.left, rect.top), D2D1::Point2F(rect.left, rect.bottom));
        if (!brush) {
            return;
        }
        brush->SetOpacity(Clamp(botA, 0.0f, 1.0f));
        FillIslandShape(rect, radius, g_settings.w11Style, g_settings.notchStyle, brush);
    }


    void FillAccentBloom(D2D1_RECT_F rect, float radius, float strength) {
        if (strength <= 0.01f) {
            return;
        }

        const float w = rect.right - rect.left;
        const float h = rect.bottom - rect.top;
        if (w <= 2.0f || h <= 2.0f) {
            return;
        }


        const D2D1_COLOR_F a = material_.accent;
        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, D2D1::ColorF(a.r, a.g, a.b, 1.0f)},
            {1.0f, D2D1::ColorF(a.r, a.g, a.b, 0.0f)},
        };
        const D2D1_POINT_2F center = D2D1::Point2F((rect.left + rect.right) * 0.5f, rect.top);
        ID2D1RadialGradientBrush* brush =
            UseRadialGradient(bloomGrad_, stops, 2, center, w * 0.75f, h * 1.15f);
        if (!brush) {
            return;
        }
        brush->SetOpacity(Clamp(strength * settingsOpacity_, 0.0f, 1.0f));
        FillIslandShape(rect, radius, g_settings.w11Style, g_settings.notchStyle, brush);
    }


    void DrawCard(D2D1_RECT_F rect, float radius, bool active = false) {
        ID2D1SolidColorBrush* fill = active ? raisedStrongBrush_.Get() : raisedBrush_.Get();
        if (!fill) return;
        if (ComPtr<ID2D1Geometry> g = GetShapeGeometry(rect, radius, false)) {
            target_->FillGeometry(g.Get(), fill);
        } else {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), fill);
        }
    }


    void DrawAccentTrack(D2D1_RECT_F track, float progress, float radius) {
        if (raisedStrongBrush_) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(track, radius, radius), raisedStrongBrush_.Get());
        }

        const float span = (track.right - track.left) * Clamp(progress, 0.0f, 1.0f);
        if (span <= 0.5f) {
            return;
        }

        const D2D1_RECT_F fillRect = D2D1::RectF(track.left, track.top, track.left + span, track.bottom);

        const D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, WithAlpha(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.30f), 0.95f)},
            {1.0f, WithAlpha(material_.accent, 1.0f)},
        };
        if (ID2D1LinearGradientBrush* grad = UseLinearGradient(
                trackGrad_, stops, 2,
                D2D1::Point2F(fillRect.left, fillRect.top),
                D2D1::Point2F(fillRect.right, fillRect.top))) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, radius, radius), grad);
        }
    }

    void DrawPrivacyDots(const SharedState& state, const Settings& settings, D2D1_RECT_F rect, double now) {
        UNREFERENCED_PARAMETER(now);
        const float height = rect.bottom - rect.top;
        if (height > 55.0f) return;

        const bool mic = state.system.micActive && settings.privacyDots && settings.privacyDotsMic;
        const bool cam = state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam;
        if (!mic && !cam) return;

        const float dotR   = 4.0f;
        const float margin = 16.0f;
        const float dotY   = rect.top + (rect.bottom - rect.top) * 0.5f;

        const float x = rect.right - margin - dotR;

        if (cam) {
            D2D1_COLOR_F camColor = settings.privacyDotsCamHex;
            camColor.a = settingsOpacity_;
            if (!camDotBrush_) target_->CreateSolidColorBrush(camColor, &camDotBrush_);
            else camDotBrush_->SetColor(camColor);

            if (camDotBrush_) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR), camDotBrush_.Get());
            }
        } else if (mic) {
            D2D1_COLOR_F micColor = settings.privacyDotsMicHex;
            micColor.a = settingsOpacity_;
            if (!micDotBrush_) target_->CreateSolidColorBrush(micColor, &micDotBrush_);
            else micDotBrush_->SetColor(micColor);

            if (micDotBrush_) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, dotY), dotR, dotR), micDotBrush_.Get());
            }
        }
    }

    ComPtr<ID2D1PathGeometry> CreateNotchGeometry(D2D1_RECT_F rect, float radius) {
        ComPtr<ID2D1PathGeometry> geom;
        if (FAILED(d2dFactory_->CreatePathGeometry(&geom))) return nullptr;

        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geom->Open(&sink))) return nullptr;

        float r = std::min({radius, (rect.right - rect.left) * 0.5f, (rect.bottom - rect.top) * 0.5f});
        if (r < 0.0f) r = 0.0f;

        sink->BeginFigure(D2D1::Point2F(rect.left, rect.top), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(D2D1::Point2F(rect.right, rect.top));
        sink->AddLine(D2D1::Point2F(rect.right, rect.bottom - r));
        if (r > 0.0f) {
            sink->AddArc(D2D1::ArcSegment(
                D2D1::Point2F(rect.right - r, rect.bottom),
                D2D1::SizeF(r, r), 0.0f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
            sink->AddLine(D2D1::Point2F(rect.left + r, rect.bottom));
            sink->AddArc(D2D1::ArcSegment(
                D2D1::Point2F(rect.left, rect.bottom - r),
                D2D1::SizeF(r, r), 0.0f,
                D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
        } else {
            sink->AddLine(D2D1::Point2F(rect.left, rect.bottom));
        }
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();

        return geom;
    }

    ComPtr<ID2D1Geometry> CreateIslandMaskGeometry(D2D1_RECT_F rect, float radius, bool notchStyle) {
        return GetShapeGeometry(rect, radius, notchStyle);
    }

    void FillIslandShape(D2D1_RECT_F rect, float radius, bool w11Style, bool notchStyle, ID2D1Brush* brush) {
        if (!brush) return;
        if (notchStyle || !w11Style) {
            ComPtr<ID2D1Geometry> geom = GetShapeGeometry(rect, radius, notchStyle);
            if (geom) {
                target_->FillGeometry(geom.Get(), brush);
                return;
            }
        }
        target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), brush);
    }

    void DrawIslandShape(D2D1_RECT_F rect, float radius, bool w11Style, bool notchStyle, ID2D1Brush* brush, float strokeWidth) {
        if (!brush) return;
        if (notchStyle || !w11Style) {
            ComPtr<ID2D1Geometry> geom = GetShapeGeometry(rect, radius, notchStyle);
            if (geom) {
                target_->DrawGeometry(geom.Get(), brush, strokeWidth);
                return;
            }
        }
        target_->DrawRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), brush, strokeWidth);
    }


    void DrawPillSurface(D2D1_RECT_F rect, float radius, IslandKind kind, const Settings& settings) {


        if (tintBrush_ && settings.backdropMaterial == BackdropMaterial::None) {
            FillIslandShape(rect, radius, settings.w11Style, settings.notchStyle, tintBrush_.Get());
        }


        D2D1_COLOR_F bg = pillBgColor_;
        bg.a = Clamp(bg.a * settingsOpacity_, 0.0f, 1.0f);
        if (settings.backdropMaterial != BackdropMaterial::None) {

            bg.a = std::min(bg.a, settings.backdropFillAlpha);
        }
        if (ID2D1SolidColorBrush* fillBrush = AcquireBrush(bg)) {
            FillIslandShape(rect, radius, settings.w11Style, settings.notchStyle, fillBrush);
        }

        if (settings.materialDepth) {
            FillSurfaceDepth(rect, radius, kind == IslandKind::Media || kind == IslandKind::Idle);


            const float bloom = (kind == IslandKind::Media) ? 0.115f
                                : (kind == IslandKind::Idle) ? 0.055f
                                                             : 0.075f;
            FillAccentBloom(rect, radius, bloom * settings.accentBloom);
        }

        if (settings.contourBorderMode != ContourBorderMode::Borderless && settings.contourBorderEnabled) {
            D2D1_COLOR_F borderColor = settings.contourBorderColor;
            float strokeWidth = settings.w11Style ? 1.0f : 0.8f;

            if (settings.contourBorderMode == ContourBorderMode::Auto) {
                if (currentAccent_.a > 0.0f) {
                    borderColor = currentAccent_;
                    borderColor.a = std::min(1.0f, (kind == IslandKind::Idle ? 0.35f : 0.60f) * settingsOpacity_);
                    strokeWidth = 1.0f;
                } else {
                    borderColor.a = std::min(1.0f, borderColor.a * settingsOpacity_);
                }
            } else {
                borderColor.a = std::min(1.0f, borderColor.a * settingsOpacity_);
            }

            if (ID2D1SolidColorBrush* border = AcquireBrush(borderColor)) {
                D2D1_RECT_F borderRect = D2D1::RectF(rect.left + 0.5f, rect.top + 0.5f,
                                                     rect.right - 0.5f, rect.bottom - 0.5f);
                DrawIslandShape(borderRect, radius, settings.w11Style, settings.notchStyle, border, strokeWidth);
            }
        }
    }


    static void GetWeatherIconAndText(int code, std::wstring& icon, std::wstring& text) {
        switch (code) {
            case 113: icon = L"☀️"; break;
            case 116: icon = L"⛅"; break;
            case 119: case 122: icon = L"☁️"; break;
            case 143: case 248: case 260: icon = L"🌫️"; break;
            case 200: case 386: case 389: case 392: case 395: icon = L"⛈️"; break;
            case 176: case 263: case 266: case 281: case 284: case 293: case 296: case 299: case 302: case 305: case 308: case 311: case 314: case 353: case 356: case 359: icon = L"🌧️"; break;
            case 179: case 182: case 185: case 227: case 230: case 317: case 320: case 323: case 326: case 329: case 332: case 335: case 338: case 350: case 362: case 365: case 368: case 371: icon = L"❄️"; break;
            default: icon = L"🌡️"; break;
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


    void DrawCalendarDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now, float scale, SYSTEMTIME& local) {
        (void)state;
        (void)now;


        const D2D1_RECT_F hero = D2D1::RectF(rect.left + 22.0f * scale, rect.top + 16.0f * scale,
                                             rect.left + 115.0f * scale, rect.bottom - 20.0f * scale);
        DrawCard(hero, 12.0f * scale);


        D2D1_COLOR_F accentColor = (settings.calendarAccent == CalendarAccentMode::System)
            ? GetSystemAccentColor()
            : material_.accent;
        accentColor.a = 0.95f * settingsOpacity_;

        ComPtr<ID2D1SolidColorBrush> accent;
        target_->CreateSolidColorBrush(accentColor, &accent);

        if (calendarCachedDate_.wYear != local.wYear || calendarCachedDate_.wMonth != local.wMonth ||
            calendarCachedDate_.wDay != local.wDay ||
            calendarCachedFirstDaySetting_ != settings.firstDayOfWeek) {
            wchar_t monthNameBuf[32] = {};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &local, L"MMMM", monthNameBuf, ARRAYSIZE(monthNameBuf), nullptr);


            calendarCachedMonthName_ = monthNameBuf;

            wchar_t weekdayNameBuf[32] = {};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &local, L"dddd", weekdayNameBuf, ARRAYSIZE(weekdayNameBuf), nullptr);
            calendarCachedWeekdayName_ = weekdayNameBuf;

            calendarCachedFirstDay_ = settings.firstDayOfWeek;
            if (calendarCachedFirstDay_ < 0) {
                DWORD localeFirstDay = 0;
                calendarCachedFirstDay_ =
                    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK | LOCALE_RETURN_NUMBER,
                                    reinterpret_cast<LPWSTR>(&localeFirstDay),
                                    sizeof(localeFirstDay) / sizeof(wchar_t)) > 0
                        ? static_cast<int>((localeFirstDay + 1) % 7)
                        : 0;
            }


            static const wchar_t* const kFallbackInitials[] = {L"S", L"M", L"T", L"W", L"T", L"F", L"S"};
            for (int weekday = 0; weekday < 7; ++weekday) {
                wchar_t initialBuf[16] = {};

                const CALTYPE calType = CAL_SSHORTESTDAYNAME1 + static_cast<CALTYPE>((weekday + 6) % 7);
                calendarCachedInitials_[weekday] =
                    GetCalendarInfoEx(LOCALE_NAME_USER_DEFAULT, CAL_GREGORIAN, nullptr, calType,
                                      initialBuf, ARRAYSIZE(initialBuf), nullptr) > 0
                        ? initialBuf
                        : kFallbackInitials[weekday];
            }
            calendarCachedFirstDaySetting_ = settings.firstDayOfWeek;

            calendarCachedDate_ = local;
        }


        if (boldTextFormat_) {
            target_->DrawTextW(calendarCachedMonthName_.c_str(),
                               static_cast<UINT32>(calendarCachedMonthName_.size()),
                               boldTextFormat_.Get(),
                               D2D1::RectF(hero.left + 3.0f * scale, hero.top + 6.0f * scale,
                                           hero.right - 3.0f * scale, hero.top + 22.0f * scale),
                               accent.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }

        wchar_t yearStr[16] = {};
        swprintf_s(yearStr, L"%d", local.wYear);
        mutedBrush_->SetOpacity(0.62f);
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(yearStr, static_cast<UINT32>(wcslen(yearStr)), smallTextFormat_.Get(),
                               D2D1::RectF(hero.left, hero.top + 21.0f * scale,
                                           hero.right, hero.top + 36.0f * scale),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        wchar_t dayStr[16] = {};
        swprintf_s(dayStr, L"%d", local.wDay);
        textBrush_->SetOpacity(0.97f);
        target_->DrawTextW(dayStr, static_cast<UINT32>(wcslen(dayStr)),
                           calDayLargeFormat_ ? calDayLargeFormat_.Get() : hugeTextFormat_.Get(),
                           D2D1::RectF(hero.left, hero.top + 34.0f * scale,
                                       hero.right, hero.bottom - 26.0f * scale),
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);

        mutedBrush_->SetOpacity(0.70f);
        if (boldTextFormat_) {
            target_->DrawTextW(calendarCachedWeekdayName_.c_str(),
                               static_cast<UINT32>(calendarCachedWeekdayName_.size()),
                               boldTextFormat_.Get(),
                               D2D1::RectF(hero.left + 4.0f * scale, hero.bottom - 24.0f * scale,
                                           hero.right - 4.0f * scale, hero.bottom - 6.0f * scale),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }


        const float gridStart = rect.left + 134.0f * scale;
        const float gridTop = rect.top + 16.0f * scale;
        const float colW = 28.0f * scale;
        const float headerH = 18.0f * scale;
        const int firstDay = calendarCachedFirstDay_;

        const int startDayIdx = (GetDayOfWeek(local.wYear, local.wMonth, 1) - firstDay + 7) % 7;
        const int monthDays = GetDaysInMonth(local.wYear, local.wMonth);
        const int rowCount = (startDayIdx + monthDays + 6) / 7;


        const float datesTop = gridTop + headerH + 7.0f * scale;
        const float gridBottom = rect.bottom - 14.0f * scale;
        const float rowH = (gridBottom - datesTop) / static_cast<float>(rowCount > 0 ? rowCount : 1);

        IDWriteTextFormat* gridFmt = calGridFormat_ ? calGridFormat_.Get() : boldTextFormat_.Get();


        mutedBrush_->SetOpacity(0.55f);
        for (int i = 0; i < 7; ++i) {
            const D2D1_RECT_F cell = D2D1::RectF(gridStart + i * colW, gridTop,
                                                 gridStart + (i + 1) * colW, gridTop + headerH);
            const std::wstring& initial = calendarCachedInitials_[(firstDay + i) % 7];
            target_->DrawTextW(initial.c_str(), static_cast<UINT32>(initial.size()), gridFmt, cell,
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        }


        const float hrY = gridTop + headerH + 3.0f * scale;
        ComPtr<ID2D1SolidColorBrush> hrBrush;
        if (SUCCEEDED(target_->CreateSolidColorBrush(
                WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_), &hrBrush)) && hrBrush) {
            target_->DrawLine(D2D1::Point2F(gridStart + 2.0f * scale, hrY),
                              D2D1::Point2F(gridStart + 7.0f * colW - 2.0f * scale, hrY),
                              hrBrush.Get(), 1.0f * scale);
        }


        const float markerR = std::min(colW, rowH) * 0.5f - 1.5f * scale;

        int row = 0;
        int col = startDayIdx;
        for (int d = 1; d <= monthDays; ++d) {
            const D2D1_RECT_F cell = D2D1::RectF(gridStart + col * colW, datesTop + row * rowH,
                                                 gridStart + (col + 1) * colW, datesTop + (row + 1) * rowH);
            const std::wstring dayText = std::to_wstring(d);
            const int weekday = (firstDay + col) % 7;

            if (d == local.wDay) {
                target_->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(cell.left + colW * 0.5f, cell.top + rowH * 0.5f),
                                  markerR, markerR),
                    accent.Get());


                textBrush_->SetOpacity(1.0f);
                target_->DrawTextW(dayText.c_str(), static_cast<UINT32>(dayText.size()), gridFmt,
                                   cell, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            } else if (weekday == 0 || weekday == 6) {


                mutedBrush_->SetOpacity(0.62f);
                target_->DrawTextW(dayText.c_str(), static_cast<UINT32>(dayText.size()), gridFmt,
                                   cell, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            } else {
                textBrush_->SetOpacity(0.88f);
                target_->DrawTextW(dayText.c_str(), static_cast<UINT32>(dayText.size()), gridFmt,
                                   cell, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }

            if (++col > 6) { col = 0; ++row; }
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    std::wstring WindDirToArrow(const std::wstring& dir) {
        if (dir == L"N") return L"\x2193";
        if (dir == L"NNE" || dir == L"NE" || dir == L"ENE") return L"\x2199";
        if (dir == L"E") return L"\x2190";
        if (dir == L"ESE" || dir == L"SE" || dir == L"SSE") return L"\x2196";
        if (dir == L"S") return L"\x2191";
        if (dir == L"SSW" || dir == L"SW" || dir == L"WSW") return L"\x2197";
        if (dir == L"W") return L"\x2192";
        if (dir == L"WNW" || dir == L"NW" || dir == L"NNW") return L"\x2198";
        return dir;
    }


    void DrawCloudShape(D2D1_POINT_2F c, float s, ID2D1Brush* brush) {
        const D2D1_RECT_F base = D2D1::RectF(c.x - 0.44f * s, c.y + 0.02f * s,
                                             c.x + 0.44f * s, c.y + 0.21f * s);
        target_->FillRoundedRectangle(D2D1::RoundedRect(base, 0.10f * s, 0.10f * s), brush);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.24f * s, c.y + 0.02f * s), 0.18f * s, 0.18f * s), brush);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.01f * s, c.y - 0.10f * s), 0.24f * s, 0.24f * s), brush);
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x + 0.25f * s, c.y + 0.03f * s), 0.17f * s, 0.17f * s), brush);
    }

    void DrawSunShape(D2D1_POINT_2F c, float s, ID2D1Brush* brush, float coreRadius = 0.26f) {
        target_->FillEllipse(D2D1::Ellipse(c, coreRadius * s, coreRadius * s), brush);

        const float inner = (coreRadius + 0.09f) * s;
        const float outer = (coreRadius + 0.21f) * s;
        for (int i = 0; i < 8; ++i) {
            const float a = static_cast<float>(i) * 3.14159265f / 4.0f;
            const float ca = std::cos(a);
            const float sa = std::sin(a);
            target_->DrawLine(D2D1::Point2F(c.x + ca * inner, c.y + sa * inner),
                              D2D1::Point2F(c.x + ca * outer, c.y + sa * outer),
                              brush, std::max(1.2f, 0.055f * s));
        }
    }

    void DrawLightningShape(D2D1_POINT_2F c, float s, ID2D1Brush* brush) {
        ComPtr<ID2D1PathGeometry> bolt;
        if (FAILED(d2dFactory_->CreatePathGeometry(&bolt)) || !bolt) {
            return;
        }
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(bolt->Open(&sink)) || !sink) {
            return;
        }
        sink->BeginFigure(D2D1::Point2F(c.x + 0.07f * s, c.y + 0.16f * s), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(D2D1::Point2F(c.x - 0.11f * s, c.y + 0.44f * s));
        sink->AddLine(D2D1::Point2F(c.x + 0.00f * s, c.y + 0.44f * s));
        sink->AddLine(D2D1::Point2F(c.x - 0.06f * s, c.y + 0.66f * s));
        sink->AddLine(D2D1::Point2F(c.x + 0.15f * s, c.y + 0.36f * s));
        sink->AddLine(D2D1::Point2F(c.x + 0.03f * s, c.y + 0.36f * s));
        sink->AddLine(D2D1::Point2F(c.x + 0.12f * s, c.y + 0.16f * s));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        target_->FillGeometry(bolt.Get(), brush);
    }

    void DrawWeatherIcon(D2D1_POINT_2F center, float size, WeatherVisual visual,
                         ID2D1Brush* strong, ID2D1Brush* soft) {
        const float s = size;
        const float stroke = std::max(1.3f, 0.06f * s);

        switch (visual) {
            case WeatherVisual::Clear:
                DrawSunShape(center, s, strong, 0.28f);
                break;

            case WeatherVisual::PartlyCloudy: {

                DrawSunShape(D2D1::Point2F(center.x - 0.20f * s, center.y - 0.20f * s), s * 0.62f, soft, 0.30f);
                DrawCloudShape(D2D1::Point2F(center.x + 0.05f * s, center.y + 0.06f * s), s * 0.92f, strong);
                break;
            }

            case WeatherVisual::Cloudy:
                DrawCloudShape(D2D1::Point2F(center.x, center.y - 0.06f * s), s, soft);
                DrawCloudShape(D2D1::Point2F(center.x + 0.04f * s, center.y + 0.06f * s), s * 0.86f, strong);
                break;

            case WeatherVisual::Fog: {
                DrawCloudShape(D2D1::Point2F(center.x, center.y - 0.16f * s), s * 0.92f, strong);
                for (int i = 0; i < 3; ++i) {
                    const float y = center.y + (0.24f + 0.15f * static_cast<float>(i)) * s;
                    const float half = (0.34f - 0.05f * static_cast<float>(i)) * s;
                    target_->DrawLine(D2D1::Point2F(center.x - half, y),
                                      D2D1::Point2F(center.x + half, y), soft, stroke);
                }
                break;
            }

            case WeatherVisual::Storm:
                DrawCloudShape(D2D1::Point2F(center.x, center.y - 0.20f * s), s * 0.92f, soft);
                DrawLightningShape(center, s, strong);
                break;

            case WeatherVisual::Rain: {
                DrawCloudShape(D2D1::Point2F(center.x, center.y - 0.18f * s), s * 0.92f, strong);
                for (int i = 0; i < 3; ++i) {
                    const float x = center.x + (-0.22f + 0.22f * static_cast<float>(i)) * s;
                    const float y = center.y + 0.24f * s;
                    target_->DrawLine(D2D1::Point2F(x + 0.05f * s, y),
                                      D2D1::Point2F(x - 0.03f * s, y + 0.26f * s), soft, stroke);
                }
                break;
            }

            case WeatherVisual::Snow: {
                DrawCloudShape(D2D1::Point2F(center.x, center.y - 0.18f * s), s * 0.92f, strong);
                for (int i = 0; i < 3; ++i) {
                    const D2D1_POINT_2F f = D2D1::Point2F(
                        center.x + (-0.22f + 0.22f * static_cast<float>(i)) * s,
                        center.y + (0.34f + (i == 1 ? 0.06f : 0.0f)) * s);
                    const float r = 0.075f * s;
                    for (int k = 0; k < 3; ++k) {
                        const float a = static_cast<float>(k) * 3.14159265f / 3.0f;
                        target_->DrawLine(D2D1::Point2F(f.x - std::cos(a) * r, f.y - std::sin(a) * r),
                                          D2D1::Point2F(f.x + std::cos(a) * r, f.y + std::sin(a) * r),
                                          soft, std::max(1.0f, 0.035f * s));
                    }
                }
                break;
            }

            case WeatherVisual::Unknown:
            default: {

                const float stemW = 0.11f * s;
                const D2D1_RECT_F stem = D2D1::RectF(center.x - stemW, center.y - 0.40f * s,
                                                     center.x + stemW, center.y + 0.18f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(stem, stemW, stemW), soft);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(center.x, center.y + 0.26f * s), 0.19f * s, 0.19f * s), strong);
                const D2D1_RECT_F mercury = D2D1::RectF(center.x - stemW * 0.55f, center.y - 0.12f * s,
                                                        center.x + stemW * 0.55f, center.y + 0.20f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(mercury, stemW * 0.55f, stemW * 0.55f), strong);
                break;
            }
        }
    }


    void DrawMetricGlyph(D2D1_POINT_2F c, float s, int kind, ID2D1Brush* brush) {
        const float stroke = std::max(1.1f, 0.11f * s);

        if (kind == 9) {
            const float r = 0.40f * s;
            target_->DrawEllipse(D2D1::Ellipse(c, r, r), brush, stroke);
            for (int i = 0; i < 5; ++i) {
                const float a = -3.14159265f * 0.8f + static_cast<float>(i) * 3.14159265f * 0.4f;
                const float ca = std::cos(a);
                const float sa = std::sin(a);
                target_->DrawLine(D2D1::Point2F(c.x + ca * r, c.y + sa * r),
                                  D2D1::Point2F(c.x + ca * (r - 0.10f * s), c.y + sa * (r - 0.10f * s)),
                                  brush, stroke * 0.7f);
            }
            target_->FillEllipse(D2D1::Ellipse(c, 0.075f * s, 0.075f * s), brush);
            const float na = -3.14159265f * 0.25f;
            target_->DrawLine(c, D2D1::Point2F(c.x + std::cos(na) * r * 0.82f,
                                               c.y + std::sin(na) * r * 0.82f),
                              brush, stroke);
            return;
        }


        auto drawArrow = [&](float dir) {
            target_->DrawLine(D2D1::Point2F(c.x, c.y - 0.38f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.34f * s * dir), brush, stroke);
            target_->DrawLine(D2D1::Point2F(c.x - 0.24f * s, c.y + 0.10f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.36f * s * dir), brush, stroke);
            target_->DrawLine(D2D1::Point2F(c.x + 0.24f * s, c.y + 0.10f * s * dir),
                              D2D1::Point2F(c.x, c.y + 0.36f * s * dir), brush, stroke);
        };

        switch (kind) {
            case 3: {
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.28f * s, c.y - 0.28f * s,
                                                     c.x + 0.28f * s, c.y + 0.28f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.07f * s, 0.07f * s), brush, stroke);
                const D2D1_RECT_F core = D2D1::RectF(c.x - 0.11f * s, c.y - 0.11f * s,
                                                     c.x + 0.11f * s, c.y + 0.11f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(core, 0.03f * s, 0.03f * s), brush);
                for (int i = -1; i <= 1; ++i) {
                    const float o = static_cast<float>(i) * 0.15f * s;
                    target_->DrawLine(D2D1::Point2F(c.x + o, c.y - 0.28f * s), D2D1::Point2F(c.x + o, c.y - 0.42f * s), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x + o, c.y + 0.28f * s), D2D1::Point2F(c.x + o, c.y + 0.42f * s), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x - 0.28f * s, c.y + o), D2D1::Point2F(c.x - 0.42f * s, c.y + o), brush, stroke * 0.8f);
                    target_->DrawLine(D2D1::Point2F(c.x + 0.28f * s, c.y + o), D2D1::Point2F(c.x + 0.42f * s, c.y + o), brush, stroke * 0.8f);
                }
                break;
            }
            case 4: {
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.42f * s, c.y - 0.26f * s,
                                                     c.x + 0.42f * s, c.y + 0.22f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.06f * s, 0.06f * s), brush, stroke);
                for (int i = -2; i <= 2; ++i) {
                    const float x = c.x + static_cast<float>(i) * 0.16f * s;
                    target_->DrawLine(D2D1::Point2F(x, c.y - 0.10f * s), D2D1::Point2F(x, c.y + 0.06f * s), brush, stroke * 0.85f);
                }
                target_->DrawLine(D2D1::Point2F(c.x - 0.20f * s, c.y + 0.34f * s),
                                  D2D1::Point2F(c.x + 0.20f * s, c.y + 0.34f * s), brush, stroke);
                break;
            }
            case 5: {
                const D2D1_RECT_F body = D2D1::RectF(c.x - 0.44f * s, c.y - 0.24f * s,
                                                     c.x + 0.44f * s, c.y + 0.26f * s);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(body, 0.06f * s, 0.06f * s), brush, stroke);
                target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.14f * s, c.y + 0.01f * s), 0.15f * s, 0.15f * s), brush, stroke * 0.9f);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x - 0.14f * s, c.y + 0.01f * s), 0.045f * s, 0.045f * s), brush);
                target_->DrawLine(D2D1::Point2F(c.x + 0.16f * s, c.y - 0.10f * s), D2D1::Point2F(c.x + 0.32f * s, c.y - 0.10f * s), brush, stroke * 0.8f);
                target_->DrawLine(D2D1::Point2F(c.x + 0.16f * s, c.y + 0.04f * s), D2D1::Point2F(c.x + 0.32f * s, c.y + 0.04f * s), brush, stroke * 0.8f);
                break;
            }
            case 6:
                drawArrow(-1.0f);
                break;
            case 7:
                drawArrow(1.0f);
                break;
            case 8: {
                for (int i = 0; i < 3; ++i) {
                    const float y = c.y - 0.22f * s + static_cast<float>(i) * 0.22f * s;
                    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(c.x, y), 0.36f * s, 0.12f * s), brush, stroke * 0.9f);
                }
                break;
            }
            default:
                break;
        }
        if (kind >= 3) {
            return;
        }

        switch (kind) {
            case 0: {
                const float lens[3] = {0.46f, 0.30f, 0.38f};
                for (int i = 0; i < 3; ++i) {
                    const float y = c.y + (-0.22f + 0.22f * static_cast<float>(i)) * s;
                    target_->DrawLine(D2D1::Point2F(c.x - 0.44f * s, y),
                                      D2D1::Point2F(c.x - 0.44f * s + lens[i] * s * 1.9f, y),
                                      brush, stroke);
                }
                break;
            }
            case 1: {
                const float w = 0.13f * s;
                const D2D1_RECT_F stem = D2D1::RectF(c.x - w, c.y - 0.42f * s, c.x + w, c.y + 0.12f * s);
                target_->FillRoundedRectangle(D2D1::RoundedRect(stem, w, w), brush);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(c.x, c.y + 0.24f * s), 0.22f * s, 0.22f * s), brush);
                break;
            }
            case 2:
            default: {
                ComPtr<ID2D1PathGeometry> drop;
                if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&drop)) && drop) {
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(drop->Open(&sink)) && sink) {
                        sink->BeginFigure(D2D1::Point2F(c.x, c.y - 0.44f * s), D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddBezier(D2D1::BezierSegment(
                            D2D1::Point2F(c.x + 0.34f * s, c.y - 0.02f * s),
                            D2D1::Point2F(c.x + 0.30f * s, c.y + 0.36f * s),
                            D2D1::Point2F(c.x, c.y + 0.38f * s)));
                        sink->AddBezier(D2D1::BezierSegment(
                            D2D1::Point2F(c.x - 0.30f * s, c.y + 0.36f * s),
                            D2D1::Point2F(c.x - 0.34f * s, c.y - 0.02f * s),
                            D2D1::Point2F(c.x, c.y - 0.44f * s)));
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sink->Close();
                        target_->FillGeometry(drop.Get(), brush);
                    }
                }
                break;
            }
        }
    }

    void DrawWeatherDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now, float scale, bool hasWeather, const std::wstring& wIcon, const std::wstring& wText) {
        wchar_t wTemp[32] = {};
        if (hasWeather) swprintf_s(wTemp, L"%.0f\x00B0", state.weather.temperature);
        else wcscpy_s(wTemp, L"--\x00B0");

        std::wstring city = hasWeather ? state.weather.city : std::wstring(Loc(L"Locating..."));
        std::wstring desc = wText;


        const float heroLeft = rect.left + 26.0f * scale;
        const float heroRight = rect.left + 188.0f * scale;
        const float dividerX = rect.left + 200.0f * scale;
        const float metricLeft = rect.left + 214.0f * scale;
        const float metricRight = rect.right - 22.0f * scale;


        ComPtr<ID2D1SolidColorBrush> iconStrong;
        ComPtr<ID2D1SolidColorBrush> iconSoft;
        target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.95f * settingsOpacity_), &iconStrong);
        target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.42f * settingsOpacity_), &iconSoft);


        textBrush_->SetOpacity(0.55f);
        if (smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            target_->DrawTextW(city.c_str(), static_cast<UINT32>(city.length()), smallTextFormat_.Get(),
                               D2D1::RectF(heroLeft, rect.top + 26.0f * scale, heroRight, rect.top + 44.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }


        const float readingCenterY = rect.top + 82.0f * scale;
        if (hasWeather && iconStrong && iconSoft) {
            DrawWeatherIcon(D2D1::Point2F(heroLeft + 22.0f * scale, readingCenterY), 44.0f * scale,
                            WeatherVisualFromCode(state.weather.weatherCode),
                            iconStrong.Get(), iconSoft.Get());
        } else if (iconStrong && iconSoft) {
            DrawWeatherIcon(D2D1::Point2F(heroLeft + 22.0f * scale, readingCenterY), 44.0f * scale,
                            WeatherVisual::Unknown, iconStrong.Get(), iconSoft.Get());
        }

        textBrush_->SetOpacity(0.98f);
        if (hugeTextFormat_) {
            hugeTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            target_->DrawTextW(wTemp, static_cast<UINT32>(wcslen(wTemp)), hugeTextFormat_.Get(),
                               D2D1::RectF(heroLeft + 52.0f * scale, readingCenterY - 32.0f * scale,
                                           heroRight, readingCenterY + 32.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            hugeTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        const float descTop = rect.top + 120.0f * scale;
        const float descBottom = rect.top + 162.0f * scale;


        const size_t descLength = desc.length();
        float descFontSize = 13.5f;
        if (descLength > 58) descFontSize = 9.8f;
        else if (descLength > 44) descFontSize = 10.5f;
        else if (descLength > 32) descFontSize = 11.5f;
        else if (descLength > 22) descFontSize = 12.5f;
        descFontSize *= scale;

        if (std::fabs(weatherDescFormatSize_ - descFontSize) > 0.01f || !weatherDescFormat_) {
            weatherDescFormat_.Reset();
            if (dwriteFactory_) {
                bool created = false;
                if (!settings.fontFamily.empty()) {
                    HRESULT hr = dwriteFactory_->CreateTextFormat(
                        settings.fontFamily.c_str(), nullptr,
                        DWRITE_FONT_WEIGHT_SEMI_BOLD,
                        DWRITE_FONT_STYLE_NORMAL,
                        DWRITE_FONT_STRETCH_NORMAL,
                        descFontSize, L"", &weatherDescFormat_);
                    if (SUCCEEDED(hr)) created = true;
                }
                if (!created) {
                    HRESULT hr = dwriteFactory_->CreateTextFormat(
                        L"Segoe UI Variable Display", nullptr,
                        DWRITE_FONT_WEIGHT_SEMI_BOLD,
                        DWRITE_FONT_STYLE_NORMAL,
                        DWRITE_FONT_STRETCH_NORMAL,
                        descFontSize, L"", &weatherDescFormat_);
                    if (FAILED(hr)) {
                        dwriteFactory_->CreateTextFormat(
                            L"Segoe UI", nullptr,
                            DWRITE_FONT_WEIGHT_SEMI_BOLD,
                            DWRITE_FONT_STYLE_NORMAL,
                            DWRITE_FONT_STRETCH_NORMAL,
                            descFontSize, L"", &weatherDescFormat_);
                    }
                }
            }
            if (weatherDescFormat_) {
                weatherDescFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);


                weatherDescFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                weatherDescFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
            weatherDescFormatSize_ = descFontSize;
        }

        textBrush_->SetOpacity(0.82f);
        target_->DrawTextW(desc.c_str(), static_cast<UINT32>(desc.length()),
                           weatherDescFormat_ ? weatherDescFormat_.Get() : textFormat_.Get(),
                           D2D1::RectF(heroLeft, descTop, heroRight, descBottom),
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        textBrush_->SetOpacity(0.96f);


        ComPtr<ID2D1SolidColorBrush> divider;
        target_->CreateSolidColorBrush(WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_), &divider);
        target_->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(dividerX, rect.top + 34.0f * scale,
                                          dividerX + 1.0f * scale, rect.bottom - 34.0f * scale),
                              0.5f * scale, 0.5f * scale), divider.Get());


        struct Metric {
            int glyph;
            const wchar_t* label;
            std::wstring value;
        };

        const std::wstring windUnit = settings.weatherFahrenheit ? L" mph" : L" km/h";
        const Metric metrics[3] = {
            {0, Loc(L"Wind"),
             hasWeather ? state.weather.windSpeed + windUnit + L" " + WindDirToArrow(state.weather.windDir)
                        : std::wstring(L"--")},
            {1, Loc(L"Feels Like"),
             hasWeather ? state.weather.feelsLike + L"\x00B0" : std::wstring(L"--")},
            {2, Loc(L"Humidity"),
             hasWeather ? state.weather.humidity + L"%" : std::wstring(L"--")},
        };

        const float cardH = 40.0f * scale;
        const float cardGap = 7.0f * scale;
        const float stackH = cardH * 3.0f + cardGap * 2.0f;
        float cardTop = (rect.top + rect.bottom) * 0.5f - stackH * 0.5f;

        for (const Metric& m : metrics) {
            const D2D1_RECT_F card = D2D1::RectF(metricLeft, cardTop, metricRight, cardTop + cardH);
            DrawCard(card, 10.0f * scale);

            if (iconSoft) {
                DrawMetricGlyph(D2D1::Point2F(card.left + 17.0f * scale, card.top + 14.0f * scale),
                                14.0f * scale, m.glyph, iconSoft.Get());
            }

            const float textLeft = card.left + 30.0f * scale;
            if (smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                mutedBrush_->SetOpacity(0.62f);
                target_->DrawTextW(m.label, static_cast<UINT32>(wcslen(m.label)), smallTextFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 4.0f * scale,
                                               card.right - 8.0f * scale, card.top + 20.0f * scale),
                                   mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            if (textFormat_) {
                textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                textBrush_->SetOpacity(0.95f);
                target_->DrawTextW(m.value.c_str(), static_cast<UINT32>(m.value.size()), textFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 19.0f * scale,
                                               card.right - 8.0f * scale, card.bottom - 3.0f * scale),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            cardTop += cardH + cardGap;
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    void DrawTrayBinButton(D2D1_RECT_F box, bool enabled, bool hovered) {
        const float s = box.right - box.left;
        const D2D1_POINT_2F c = D2D1::Point2F((box.left + box.right) * 0.5f,
                                              (box.top + box.bottom) * 0.5f);
        const D2D1_COLOR_F danger = D2D1::ColorF(1.0f, 0.38f, 0.36f, 1.0f);

        if (enabled && hovered) {
            ComPtr<ID2D1SolidColorBrush> bg;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(danger, 0.20f * settingsOpacity_), &bg)) && bg) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(box, s * 0.32f, s * 0.32f), bg.Get());
            }
        }

        D2D1_COLOR_F ink = enabled ? (hovered ? danger : material_.textSecondary)
                                   : WithAlpha(material_.textSecondary, 0.35f);
        ink.a *= settingsOpacity_;
        ComPtr<ID2D1SolidColorBrush> brush;
        if (FAILED(target_->CreateSolidColorBrush(ink, &brush)) || !brush) {
            return;
        }

        ComPtr<ID2D1StrokeStyle> round;
        d2dFactory_->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
            nullptr, 0, &round);

        const float stroke = std::max(1.2f, 0.075f * s);


        target_->DrawLine(D2D1::Point2F(c.x - 0.31f * s, c.y - 0.17f * s),
                          D2D1::Point2F(c.x + 0.31f * s, c.y - 0.17f * s),
                          brush.Get(), stroke, round.Get());
        target_->DrawRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(c.x - 0.11f * s, c.y - 0.30f * s,
                                          c.x + 0.11f * s, c.y - 0.17f * s),
                              0.04f * s, 0.04f * s),
            brush.Get(), stroke, round.Get());


        ComPtr<ID2D1PathGeometry> body;
        if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&body)) && body) {
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(body->Open(&sink)) && sink) {
                sink->BeginFigure(D2D1::Point2F(c.x - 0.23f * s, c.y - 0.07f * s), D2D1_FIGURE_BEGIN_HOLLOW);
                sink->AddLine(D2D1::Point2F(c.x - 0.18f * s, c.y + 0.30f * s));
                sink->AddLine(D2D1::Point2F(c.x + 0.18f * s, c.y + 0.30f * s));
                sink->AddLine(D2D1::Point2F(c.x + 0.23f * s, c.y - 0.07f * s));
                sink->EndFigure(D2D1_FIGURE_END_OPEN);
                sink->Close();
                target_->DrawGeometry(body.Get(), brush.Get(), stroke, round.Get());
            }
        }


        for (int i = -1; i <= 1; i += 2) {
            const float x = c.x + static_cast<float>(i) * 0.08f * s;
            target_->DrawLine(D2D1::Point2F(x, c.y + 0.03f * s), D2D1::Point2F(x, c.y + 0.20f * s),
                              brush.Get(), stroke * 0.85f, round.Get());
        }
    }


    void DrawTrayPasteButton(D2D1_RECT_F box, bool hovered) {
        const float s = box.right - box.left;
        const D2D1_POINT_2F c = D2D1::Point2F((box.left + box.right) * 0.5f,
                                              (box.top + box.bottom) * 0.5f);

        if (hovered) {
            ComPtr<ID2D1SolidColorBrush> bg;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.accent, 0.20f * settingsOpacity_), &bg)) && bg) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(box, s * 0.32f, s * 0.32f), bg.Get());
            }
        }

        D2D1_COLOR_F ink = hovered ? material_.accent : material_.textSecondary;
        ink.a *= settingsOpacity_;
        ComPtr<ID2D1SolidColorBrush> brush;
        if (FAILED(target_->CreateSolidColorBrush(ink, &brush)) || !brush) {
            return;
        }

        ComPtr<ID2D1StrokeStyle> round;
        d2dFactory_->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
            nullptr, 0, &round);

        const float stroke = std::max(1.2f, 0.075f * s);


        target_->DrawRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(c.x - 0.25f * s, c.y - 0.24f * s,
                                          c.x + 0.25f * s, c.y + 0.31f * s),
                              0.07f * s, 0.07f * s),
            brush.Get(), stroke, round.Get());


        target_->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(c.x - 0.11f * s, c.y - 0.32f * s,
                                          c.x + 0.11f * s, c.y - 0.15f * s),
                              0.05f * s, 0.05f * s),
            brush.Get());


        target_->DrawLine(D2D1::Point2F(c.x - 0.12f * s, c.y + 0.00f * s),
                          D2D1::Point2F(c.x + 0.12f * s, c.y + 0.00f * s),
                          brush.Get(), stroke * 0.85f, round.Get());
        target_->DrawLine(D2D1::Point2F(c.x - 0.12f * s, c.y + 0.14f * s),
                          D2D1::Point2F(c.x + 0.05f * s, c.y + 0.14f * s),
                          brush.Get(), stroke * 0.85f, round.Get());
    }


    void DrawTrayRemoveButton(D2D1_POINT_2F c, float size, bool hovered, bool rowHovered) {
        const D2D1_COLOR_F danger = D2D1::ColorF(1.0f, 0.38f, 0.36f, 1.0f);

        if (hovered) {
            ComPtr<ID2D1SolidColorBrush> bg;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(danger, 0.22f * settingsOpacity_), &bg)) && bg) {
                target_->FillEllipse(D2D1::Ellipse(c, size * 0.5f, size * 0.5f), bg.Get());
            }
        }

        D2D1_COLOR_F ink = hovered ? danger
                                   : WithAlpha(material_.textSecondary, rowHovered ? 0.85f : 0.55f);
        ink.a *= settingsOpacity_;
        ComPtr<ID2D1SolidColorBrush> brush;
        if (FAILED(target_->CreateSolidColorBrush(ink, &brush)) || !brush) {
            return;
        }

        ComPtr<ID2D1StrokeStyle> round;
        d2dFactory_->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
            nullptr, 0, &round);

        const float r = size * 0.22f;
        const float stroke = std::max(1.2f, size * 0.085f);
        target_->DrawLine(D2D1::Point2F(c.x - r, c.y - r), D2D1::Point2F(c.x + r, c.y + r),
                          brush.Get(), stroke, round.Get());
        target_->DrawLine(D2D1::Point2F(c.x - r, c.y + r), D2D1::Point2F(c.x + r, c.y - r),
                          brush.Get(), stroke, round.Get());
    }


    void DrawFileTrayDashboard(const SharedState& state, D2D1_RECT_F rect,
                               const Settings& settings, float scale) {
        const float padX = FileTrayLayout::kPadX * scale;


        const D2D1_RECT_F headerRect = D2D1::RectF(rect.left + padX, rect.top + 18.0f * scale,
                                                   rect.right - padX, rect.top + 38.0f * scale);
        textBrush_->SetOpacity(0.96f);
        if (boldTextFormat_) {
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            const wchar_t* title = Loc(L"File Tray");
            target_->DrawTextW(title, static_cast<UINT32>(wcslen(title)), boldTextFormat_.Get(),
                               headerRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        const size_t total = state.fileTrayItems.size();

        const float clearSize = FileTrayLayout::kClearBtnSize * scale;
        const float clearTop = rect.top + FileTrayLayout::kClearBtnTop * scale;
        const D2D1_RECT_F clearBox = D2D1::RectF(rect.right - padX - clearSize, clearTop,
                                                 rect.right - padX, clearTop + clearSize);
        const float pasteGap = FileTrayLayout::kPasteBtnGap * scale;
        const D2D1_RECT_F pasteBox = D2D1::RectF(clearBox.left - pasteGap - clearSize, clearTop,
                                                 clearBox.left - pasteGap, clearTop + clearSize);

        if (total > 0 && smallTextFormat_) {
            wchar_t countBuf[48] = {};
            swprintf_s(countBuf, L"%zu %s", total,
                       Loc(total == 1 ? L"item" : L"items"));
            const D2D1_RECT_F countRect = D2D1::RectF(headerRect.left, headerRect.top,
                                                      pasteBox.left - 8.0f * scale, headerRect.bottom);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            mutedBrush_->SetOpacity(0.75f);
            target_->DrawTextW(countBuf, static_cast<UINT32>(wcslen(countBuf)),
                               smallTextFormat_.Get(), countRect, mutedBrush_.Get(),
                               D2D1_DRAW_TEXT_OPTIONS_NONE);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }

        DrawTrayPasteButton(pasteBox, g_hoveredFileTrayAction.load(std::memory_order_relaxed) == -3);
        DrawTrayBinButton(clearBox, total > 0,
                          g_hoveredFileTrayAction.load(std::memory_order_relaxed) == -2);

        const float listTop = rect.top + FileTrayLayout::kListTop * scale;
        const float listBottom = rect.bottom - FileTrayLayout::kListBottomInset * scale;

        if (state.fileTrayItems.empty()) {


            const D2D1_RECT_F dropRect = D2D1::RectF(rect.left + padX, listTop,
                                                      rect.right - padX, listBottom);
            ComPtr<ID2D1SolidColorBrush> dash;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.hairline, material_.hairline.a * 1.6f), &dash)) && dash) {
                ComPtr<ID2D1StrokeStyle> dashStyle;
                D2D1_STROKE_STYLE_PROPERTIES props = D2D1::StrokeStyleProperties();
                props.dashStyle = D2D1_DASH_STYLE_DASH;
                props.dashCap = D2D1_CAP_STYLE_ROUND;
                d2dFactory_->CreateStrokeStyle(props, nullptr, 0, &dashStyle);
                target_->DrawRoundedRectangle(D2D1::RoundedRect(dropRect, 12.0f * scale, 12.0f * scale),
                                              dash.Get(), 1.4f, dashStyle.Get());
            }

            if (textFormat_) {
                textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                const wchar_t* hint = Loc(L"Drag files here");
                mutedBrush_->SetOpacity(0.80f);
                target_->DrawTextW(hint, static_cast<UINT32>(wcslen(hint)), textFormat_.Get(),
                                   dropRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            mutedBrush_->SetOpacity(0.75f);
            return;
        }

        const float rowH = FileTrayLayout::kRowHeight * scale;
        const float rowGap = FileTrayLayout::kRowGap * scale;
        const int capacity = FileTrayLayout::VisibleRowCapacity((rect.bottom - rect.top) / scale);


        int drawn = 0;
        for (auto it = state.fileTrayItems.rbegin();
             it != state.fileTrayItems.rend() && drawn < capacity; ++it, ++drawn) {
            const FileTrayItem& item = *it;
            const float rowTop = listTop + drawn * (rowH + rowGap);
            const D2D1_RECT_F row = D2D1::RectF(rect.left + padX, rowTop, rect.right - padX, rowTop + rowH);

            const bool hovered = (g_hoveredFileTrayRow.load(std::memory_order_relaxed) == drawn);
            DrawCard(row, 9.0f * scale, hovered);


            const D2D1_RECT_F iconRect = D2D1::RectF(row.left + 8.0f * scale, row.top + 6.0f * scale,
                                                      row.left + 26.0f * scale, row.bottom - 6.0f * scale);
            if (item.icon) {
                DrawBitmapPixels(*item.icon, iconRect, fileTrayIconBitmap_, fileTrayIconGeneration_, 0.98f);
            } else if (iconFormat_) {
                const wchar_t* glyph = item.isText ? L"\uE8D2"
                                                   : (item.isDirectory ? L"\uE8B7" : L"\uE7C3");
                accentBrush_->SetOpacity(0.85f);
                target_->DrawTextW(glyph, 1, iconFormat_.Get(), iconRect, accentBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_NONE);
                accentBrush_->SetOpacity(1.0f);
            }

            wchar_t sizeBuf[40] = {};
            if (item.isText) {
                swprintf_s(sizeBuf, L"%zu ch", item.text.size());
            } else if (item.isDirectory) {
                wcscpy_s(sizeBuf, L"—");
            } else if (item.sizeBytes >= 1073741824ull) {
                swprintf_s(sizeBuf, L"%.1f GB", static_cast<double>(item.sizeBytes) / 1073741824.0);
            } else if (item.sizeBytes >= 1048576ull) {
                swprintf_s(sizeBuf, L"%.1f MB", static_cast<double>(item.sizeBytes) / 1048576.0);
            } else if (item.sizeBytes >= 1024ull) {
                swprintf_s(sizeBuf, L"%.0f KB", static_cast<double>(item.sizeBytes) / 1024.0);
            } else {
                swprintf_s(sizeBuf, L"%llu B", static_cast<unsigned long long>(item.sizeBytes));
            }

            const float removeSize = FileTrayLayout::kRemoveBtnSize * scale;
            const float removeMargin = FileTrayLayout::kRemoveBtnMargin * scale;
            const float removeSpace = removeSize + removeMargin + 4.0f * scale;
            const bool removeHovered =
                (g_hoveredFileTrayAction.load(std::memory_order_relaxed) == drawn);
            DrawTrayRemoveButton(D2D1::Point2F(row.right - removeMargin - removeSize * 0.5f,
                                               (row.top + row.bottom) * 0.5f),
                                 removeSize, removeHovered, hovered);

            const float sizeW = 66.0f * scale;
            const D2D1_RECT_F nameRect = D2D1::RectF(row.left + 32.0f * scale, row.top,
                                                      row.right - removeSpace - sizeW - 4.0f * scale, row.bottom);
            if (smallTextFormat_) {
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                textBrush_->SetOpacity(0.94f);
                target_->DrawTextW(item.name.c_str(), static_cast<UINT32>(item.name.size()),
                                   smallTextFormat_.Get(), nameRect, textBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);

                const D2D1_RECT_F sizeRect = D2D1::RectF(row.right - removeSpace - sizeW, row.top,
                                                          row.right - removeSpace, row.bottom);
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                mutedBrush_->SetOpacity(0.70f);
                target_->DrawTextW(sizeBuf, static_cast<UINT32>(wcslen(sizeBuf)),
                                   smallTextFormat_.Get(), sizeRect, mutedBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_NONE);
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        }


        if (static_cast<int>(total) > capacity && smallTextFormat_) {
            wchar_t moreBuf[32] = {};
            swprintf_s(moreBuf, L"+%d", static_cast<int>(total) - capacity);
            const D2D1_RECT_F moreRect = D2D1::RectF(rect.left + padX, listBottom - 12.0f * scale,
                                                      rect.right - padX, listBottom);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            mutedBrush_->SetOpacity(0.65f);
            target_->DrawTextW(moreBuf, static_cast<UINT32>(wcslen(moreBuf)), smallTextFormat_.Get(),
                               moreRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    D2D1_COLOR_F LoadStateColor(float fraction) const {
        if (fraction >= 0.90f) {
            return D2D1::ColorF(1.0f, 0.35f, 0.32f, 1.0f);
        }
        if (fraction >= 0.75f) {
            return D2D1::ColorF(1.0f, 0.69f, 0.13f, 1.0f);
        }
        return material_.accent;
    }

    void DrawHardwareMonitorDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, float scale) {
        (void)settings;

        const float padX = 24.0f * scale;


        textBrush_->SetOpacity(0.96f);
        const wchar_t* hwTitle = Loc(L"Hardware Monitor");
        if (boldTextFormat_) {
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            target_->DrawTextW(hwTitle, static_cast<UINT32>(wcslen(hwTitle)), boldTextFormat_.Get(),
                               D2D1::RectF(rect.left + padX, rect.top + 16.0f * scale,
                                           rect.right - padX, rect.top + 32.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        wchar_t cpuBuf[32], ramBuf[40], gpuBuf[32], upBuf[32], downBuf[32], diskBuf[32];
        swprintf_s(cpuBuf, L"%d%%", state.system.cpuPercent);
        swprintf_s(ramBuf, L"%.1f / %.1f GB", state.system.memoryUsedGB, state.system.memoryTotalGB);
        if (state.system.gpuPercent >= 0) {
            swprintf_s(gpuBuf, L"%d%%", state.system.gpuPercent);
        } else {
            wcscpy_s(gpuBuf, L"--");
        }
        swprintf_s(upBuf, L"%.1f Mbps", state.system.netUpMbps);
        swprintf_s(downBuf, L"%.1f Mbps", state.system.netDownMbps);
        const int diskUsed = 100 - state.system.diskFreePercent;
        swprintf_s(diskBuf, L"%d%%", diskUsed);

        const float ramFraction = (state.system.memoryTotalGB > 0.01f)
            ? Clamp(state.system.memoryUsedGB / state.system.memoryTotalGB, 0.0f, 1.0f)
            : -1.0f;

        struct HwMetric {
            int glyph;
            const wchar_t* label;
            const wchar_t* value;
            float fraction;
        };


        const HwMetric metrics[6] = {
            {3, L"CPU",      cpuBuf,  Clamp(state.system.cpuPercent / 100.0f, 0.0f, 1.0f)},
            {6, L"NET UP",   upBuf,   -1.0f},
            {4, L"RAM",      ramBuf,  ramFraction},
            {7, L"NET DOWN", downBuf, -1.0f},
            {5, L"GPU",      gpuBuf,  state.system.gpuPercent >= 0
                                          ? Clamp(state.system.gpuPercent / 100.0f, 0.0f, 1.0f)
                                          : -1.0f},
            {8, L"DISK",     diskBuf, Clamp(diskUsed / 100.0f, 0.0f, 1.0f)},
        };


        const float colGap = 9.0f * scale;
        const float colW = (rect.right - rect.left - padX * 2.0f - colGap) * 0.5f;
        const float rowH = 38.0f * scale;
        const float rowGap = 6.0f * scale;
        const float gridTop = rect.top + 38.0f * scale;

        for (int i = 0; i < 6; ++i) {
            const HwMetric& m = metrics[i];
            const int col = i % 2;
            const int row = i / 2;

            const float cardLeft = rect.left + padX + static_cast<float>(col) * (colW + colGap);
            const float cardTop = gridTop + static_cast<float>(row) * (rowH + rowGap);
            const D2D1_RECT_F card = D2D1::RectF(cardLeft, cardTop, cardLeft + colW, cardTop + rowH);

            DrawCard(card, 9.0f * scale);

            const bool hasBar = m.fraction >= 0.0f;
            const D2D1_COLOR_F tint = hasBar ? LoadStateColor(m.fraction) : material_.accent;

            if (ID2D1SolidColorBrush* glyphBrush = AcquireBrush(WithAlpha(tint, 0.85f * settingsOpacity_))) {
                DrawMetricGlyph(D2D1::Point2F(card.left + 16.0f * scale, card.top + 15.0f * scale),
                                15.0f * scale, m.glyph, glyphBrush);
            }

            const float textLeft = card.left + 30.0f * scale;
            const float textRight = card.right - 9.0f * scale;


            if (smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                mutedBrush_->SetOpacity(0.60f);
                target_->DrawTextW(m.label, static_cast<UINT32>(wcslen(m.label)), smallTextFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 2.0f * scale,
                                               textRight, card.top + 15.0f * scale),
                                   mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            if (textFormat_) {
                textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                textBrush_->SetOpacity(0.95f);


                const float valueBottom = hasBar ? card.top + 30.0f * scale : card.bottom - 4.0f * scale;
                target_->DrawTextW(m.value, static_cast<UINT32>(wcslen(m.value)), textFormat_.Get(),
                                   D2D1::RectF(textLeft, card.top + 15.0f * scale, textRight, valueBottom),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            if (hasBar) {
                const D2D1_RECT_F track = D2D1::RectF(textLeft, card.bottom - 6.0f * scale,
                                                      textRight, card.bottom - 3.5f * scale);
                ComPtr<ID2D1SolidColorBrush> trackBrush;
                if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
                    target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.25f * scale, 1.25f * scale), trackBrush.Get());
                }

                const float span = (track.right - track.left) * m.fraction;
                if (span > 0.5f) {
                    if (ID2D1SolidColorBrush* fillBrush = AcquireBrush(WithAlpha(tint, 0.95f))) {
                        target_->FillRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(track.left, track.top, track.left + span, track.bottom),
                                              1.25f * scale, 1.25f * scale),
                            fillBrush);
                    }
                }
            }
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    void DrawKaraokeLetterPop(const wchar_t* text, UINT32 textLength, IDWriteTextFormat* format,
                              D2D1_RECT_F lineRect, float wipeX, float baseOpacity,
                              float unsungOpacity, bool glowEnabled, float glowStrength = 1.0f) {
        if (!text || textLength == 0 || !format || baseOpacity <= 0.01f) {
            return;
        }

        const float layoutWidth = lineRect.right - lineRect.left;
        const float layoutHeight = lineRect.bottom - lineRect.top;
        if (layoutWidth <= 0.0f || layoutHeight <= 0.0f) {
            return;
        }

        const std::wstring textView(text, textLength);
        if (karaokeCache_.text != textView || karaokeCache_.format != format ||
            std::fabs(karaokeCache_.layoutWidth - layoutWidth) > 0.5f ||
            std::fabs(karaokeCache_.layoutHeight - layoutHeight) > 0.5f ||
            !karaokeCache_.layout) {
            karaokeCache_.layout.Reset();
            karaokeCache_.clusters.clear();
            karaokeCache_.valid = false;
            karaokeCache_.text = textView;
            karaokeCache_.format = format;
            karaokeCache_.layoutWidth = layoutWidth;
            karaokeCache_.layoutHeight = layoutHeight;

            dwriteFactory_->CreateTextLayout(text, textLength, format, layoutWidth, layoutHeight,
                                             &karaokeCache_.layout);
            if (karaokeCache_.layout) {


                UINT32 clusterCount = 0;
                karaokeCache_.layout->GetClusterMetrics(nullptr, 0, &clusterCount);
                if (clusterCount > 0) {
                    std::vector<DWRITE_CLUSTER_METRICS> rawClusters(clusterCount);
                    if (SUCCEEDED(karaokeCache_.layout->GetClusterMetrics(rawClusters.data(), clusterCount,
                                                                          &clusterCount))) {
                        karaokeCache_.clusters.reserve(clusterCount);
                        UINT32 clusterStart = 0;
                        for (UINT32 c = 0; c < clusterCount; ++c) {
                            const UINT32 clusterLength = rawClusters[c].length;
                            const UINT32 i = clusterStart;
                            clusterStart += clusterLength;

                            KaraokeLayoutCache::ClusterInfo info;
                            info.textStart = i;
                            info.textLength = clusterLength;
                            info.isWhitespace = rawClusters[c].isWhitespace || clusterLength == 0;

                            if (!info.isWhitespace) {
                                DWRITE_HIT_TEST_METRICS hit{};
                                UINT32 hitCount = 0;
                                if (SUCCEEDED(karaokeCache_.layout->HitTestTextRange(
                                        i, clusterLength, 0.0f, 0.0f, &hit, 1, &hitCount)) &&
                                    hitCount > 0 && hit.width > 0.0f) {
                                    info.rect = D2D1::RectF(hit.left, hit.top, hit.left + hit.width,
                                                            hit.top + hit.height);
                                } else {
                                    info.isWhitespace = true;
                                }
                            }

                            karaokeCache_.clusters.push_back(info);
                        }
                        karaokeCache_.valid = true;
                    }
                }
            }
        }

        if (!karaokeCache_.valid) {

            mutedBrush_->SetOpacity(baseOpacity * unsungOpacity);
            target_->DrawTextW(text, textLength, format, lineRect, mutedBrush_.Get(),
                               D2D1_DRAW_TEXT_OPTIONS_CLIP);
            if (wipeX > lineRect.left) {
                D2D1_RECT_F sungClip = D2D1::RectF(lineRect.left, lineRect.top,
                                                   std::min(wipeX, lineRect.right), lineRect.bottom);
                target_->PushAxisAlignedClip(sungClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                textBrush_->SetOpacity(baseOpacity);
                target_->DrawTextW(text, textLength, format, lineRect, textBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
                target_->PopAxisAlignedClip();
            }
            return;
        }

        constexpr float kWaveTrailWidth = 150.0f;
        constexpr float kWaveLeadWidth = 46.0f;
        constexpr int kGlowStampCount = 4;
        constexpr float kGlowRadius = 0.85f;
        constexpr float kGlowAlpha = 0.075f;

        for (const auto& cluster : karaokeCache_.clusters) {
            if (cluster.isWhitespace) {
                continue;
            }

            const D2D1_RECT_F hitRect = D2D1::RectF(
                cluster.rect.left + lineRect.left, cluster.rect.top + lineRect.top,
                cluster.rect.right + lineRect.left, cluster.rect.bottom + lineRect.top);

            const float charCenterX = (hitRect.left + hitRect.right) * 0.5f;
            const float distFromWipe = charCenterX - wipeX;

            float pop;
            if (distFromWipe <= 0.0f) {
                const float t = Clamp(-distFromWipe / kWaveTrailWidth, 0.0f, 1.0f);
                pop = 0.5f * (1.0f + std::cos(t * 3.14159265f));
            } else {
                const float t = Clamp(distFromWipe / kWaveLeadWidth, 0.0f, 1.0f);
                pop = 0.5f * (1.0f + std::cos(t * 3.14159265f));
            }

            const bool sung = distFromWipe <= 0.0f;
            D2D1_RECT_F charRect = D2D1::RectF(hitRect.left, lineRect.top, lineRect.right, lineRect.bottom);
            const wchar_t* clusterText = text + cluster.textStart;

            if (glowEnabled && glowStrength > 0.01f && pop > 0.02f) {
                const float alpha = kGlowAlpha * pop * baseOpacity * glowStrength;
                if (alpha > 0.003f) {
                    textBrush_->SetOpacity(alpha);
                    for (int s = 0; s < kGlowStampCount; ++s) {
                        const float a = (2.0f * 3.14159265f * s) / kGlowStampCount;
                        const float ox = std::cos(a) * kGlowRadius;
                        const float oy = std::sin(a) * kGlowRadius;
                        D2D1_RECT_F stampRect = D2D1::RectF(
                            charRect.left + ox, charRect.top + oy,
                            charRect.right + ox, charRect.bottom + oy);
                        target_->DrawTextW(clusterText, cluster.textLength, format, stampRect,
                                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    }
                    textBrush_->SetOpacity(baseOpacity);
                }
            }

            if (sung) {
                textBrush_->SetOpacity(baseOpacity);
                target_->DrawTextW(clusterText, cluster.textLength, format, charRect, textBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                mutedBrush_->SetOpacity(baseOpacity * unsungOpacity);
                target_->DrawTextW(clusterText, cluster.textLength, format, charRect, mutedBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
    }

    void DrawLyricsDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                             float scale) {
        const double now = NowSeconds();


        {
            const bool lyricsFresh = lyricsLastDrawn_ >= 0.0 && (now - lyricsLastDrawn_) < 0.25;
            lyricsLastDrawn_ = now;
            g_lastLyricsViewTime.store(now, std::memory_order_relaxed);
            if (!lyricsFresh) {
                lyricsScrollAnimStartTime_ = -1.0;
                lyricsWaveformFadeTime_ = -1.0;
            }
        }


        {
            const bool fxRecent = lyricsFxLast_ >= 0.0 && (now - lyricsFxLast_) < 0.25;
            const float fxDt = fxRecent ? Clamp(static_cast<float>(now - lyricsFxLast_), 0.001f, 0.05f) : 0.0f;
            lyricsFxLast_ = now;
            if (!islandSettled_) {
                lyricsFxMix_ = 0.0f;
            } else if (!fxRecent) {
                lyricsFxMix_ = 1.0f;
            } else {
                lyricsFxMix_ = std::min(1.0f, lyricsFxMix_ + fxDt / 0.30f);
            }
            if (!islandSettled_ || lyricsFxMix_ < 1.0f) {
                g_layoutDirty = true;
            }
        }


        textBrush_->SetOpacity(0.96f);
        if (boldTextFormat_) {
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            const wchar_t* title = Loc(L"Lyrics");
            target_->DrawTextW(title, static_cast<UINT32>(wcslen(title)), boldTextFormat_.Get(),
                               D2D1::RectF(rect.left + 26.0f * scale, rect.top + 14.0f * scale,
                                           rect.right - 96.0f * scale, rect.top + 36.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            boldTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        {
            const float waveformTarget = (state.media.playing && settings.lyricsVisualizer) ? 1.0f : 0.0f;
            if (lyricsWaveformFadeTime_ < 0.0) {
                lyricsWaveformAlpha_ = waveformTarget;
            } else {
                const float dt = Clamp(static_cast<float>(now - lyricsWaveformFadeTime_), 0.0f, 0.25f);
                const float t = 1.0f - std::exp(-8.0f * dt);
                lyricsWaveformAlpha_ += (waveformTarget - lyricsWaveformAlpha_) * t;
            }
            lyricsWaveformFadeTime_ = now;

            if (lyricsWaveformAlpha_ > 0.01f) {
                const D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 24.0f * scale - 56.0f * scale,
                                                         rect.top + 17.0f * scale,
                                                         rect.right - 24.0f * scale,
                                                         rect.top + 35.0f * scale);
                ID2D1Layer* waveFadeLayer = AcquireLayer();
                if (waveFadeLayer) {
                    target_->PushLayer(D2D1::LayerParameters(waveRect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                              D2D1::IdentityMatrix(), lyricsWaveformAlpha_, nullptr,
                                                              D2D1_LAYER_OPTIONS_NONE),
                                       waveFadeLayer);
                    DrawSpectrum(state, waveRect, settings, now);
                    target_->PopLayer();
                }
            }
        }

        const D2D1_RECT_F bodyRect = D2D1::RectF(rect.left + 24.0f * scale, rect.top + 44.0f * scale,
                                                 rect.right - 24.0f * scale, rect.bottom - 14.0f * scale);

        if (textFormat_) {
            textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        if (state.lyrics.fetching) {
            const float pulse = 0.55f + 0.25f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 0.6));
            mutedBrush_->SetOpacity(pulse);
            const wchar_t* msg = Loc(L"Fetching lyrics...");
            target_->DrawTextW(msg, static_cast<UINT32>(wcslen(msg)), textFormat_.Get(), bodyRect,
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            mutedBrush_->SetOpacity(0.75f);
            return;
        }

        if (!state.lyrics.hasData || state.lyrics.lines.empty()) {
            mutedBrush_->SetOpacity(0.55f);
            const wchar_t* msg = Loc(L"No lyrics found for this track.");
            target_->DrawTextW(msg, static_cast<UINT32>(wcslen(msg)), textFormat_.Get(), bodyRect,
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            mutedBrush_->SetOpacity(0.75f);
            return;
        }

        if (state.lyrics.synced) {
            double currentPositionSec = state.media.positionTicks / 10000000.0;
            if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                currentPositionSec += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
            }


            const double kLyricsLookaheadSec = LyricsLookaheadSec();
            if (state.media.playing) {
                currentPositionSec += kLyricsLookaheadSec;
            }
            const int64_t posMs = std::max<int64_t>(0, static_cast<int64_t>(currentPositionSec * 1000.0));

            int currentIndex = 0;
            for (size_t i = 0; i < state.lyrics.lines.size(); ++i) {
                if (state.lyrics.lines[i].timeMs <= posMs) {
                    currentIndex = static_cast<int>(i);
                } else {
                    break;
                }
            }


            constexpr float kScrollAnimDurationSec = 0.55f;
            constexpr float kHighlightFadeDurationSec = 0.65f;
            const std::wstring trackKey = state.lyrics.matchedArtist + L"|" + state.lyrics.matchedTitle;


            if (trackKey != lyricsScrollTrackKey_ || lyricsScrollAnimStartTime_ < 0.0 ||
                lyricsFxMix_ <= 0.0f) {
                lyricsScrollPos_ = static_cast<float>(currentIndex);
                lyricsScrollAnimStartPos_ = lyricsScrollPos_;
                lyricsScrollAnimTargetPos_ = lyricsScrollPos_;
                lyricsScrollAnimStartTime_ = now;
                lyricsScrollTrackKey_ = trackKey;
                lyricsHighlightIndex_ = currentIndex;
                lyricsHighlightPrevIndex_ = currentIndex;
                lyricsHighlightFadeStartTime_ = now - kHighlightFadeDurationSec;
            } else {
                if (static_cast<float>(currentIndex) != lyricsScrollAnimTargetPos_) {
                    lyricsScrollAnimStartPos_ = lyricsScrollPos_;
                    lyricsScrollAnimTargetPos_ = static_cast<float>(currentIndex);
                    lyricsScrollAnimStartTime_ = now;

                    lyricsHighlightPrevIndex_ = lyricsHighlightIndex_;
                    lyricsHighlightIndex_ = currentIndex;
                    lyricsHighlightFadeStartTime_ = now;
                }

                const float elapsed = static_cast<float>(now - lyricsScrollAnimStartTime_);
                const float t = Clamp(elapsed / kScrollAnimDurationSec, 0.0f, 1.0f);
                lyricsScrollPos_ = lyricsScrollAnimStartPos_ +
                    (lyricsScrollAnimTargetPos_ - lyricsScrollAnimStartPos_) * SmoothStep01(t);
            }

            constexpr int kContextLines = 2;
            const float lineHeight = 42.0f * scale;
            const float centerY = (bodyRect.top + bodyRect.bottom) * 0.5f;
            const int baseIndex = static_cast<int>(std::floor(lyricsScrollPos_));


            constexpr float kLyricsActiveFontSize = 19.5f;
            const float activeFontSize = kLyricsActiveFontSize * scale * settings.textScale;
            const wchar_t* activeFamily =
                settings.fontFamily.empty() ? L"Segoe UI Variable Display" : settings.fontFamily.c_str();

            auto makeActiveFormat = [&](float size, ComPtr<IDWriteTextFormat>& out) {
                out.Reset();
                if (!dwriteFactory_) {
                    return;
                }
                HRESULT hr = dwriteFactory_->CreateTextFormat(
                    activeFamily, nullptr, DWRITE_FONT_WEIGHT_BLACK, DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL, size, L"", &out);
                if (FAILED(hr) || !out) {
                    out.Reset();
                    dwriteFactory_->CreateTextFormat(
                        L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BLACK, DWRITE_FONT_STYLE_NORMAL,
                        DWRITE_FONT_STRETCH_NORMAL, size, L"", &out);
                }
                if (out) {
                    out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                    out->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
                karaokeCache_.layout.Reset();
            };

            if (std::fabs(lyricsActiveTextFormatSize_ - activeFontSize) > 0.01f || !lyricsActiveTextFormat_) {
                makeActiveFormat(activeFontSize, lyricsActiveTextFormat_);
                lyricsActiveTextFormatSize_ = activeFontSize;
            }
            IDWriteTextFormat* activeFormat =
                lyricsActiveTextFormat_ ? lyricsActiveTextFormat_.Get() : boldTextFormat_.Get();

            const float kMaxNeighborOpacity = settings.lyricsNeighborLinesVisible ? 0.55f : 0.22f;
            const bool instantHighlightSwitch = settings.lyricsNeighborLinesVisible;
            constexpr float kKaraokeUnsungOpacity = 0.6f;
            constexpr float kKaraokeGlowTrailWidth = 46.0f;
            constexpr float kKaraokeGlowLeadWidth = 6.0f;
            constexpr float kKaraokeGlowPeakAlpha = 0.30f;

            constexpr float kFocusFalloffLines = 2.2f;
            auto EdgeFade = [&](float distanceFromCenter) -> float {
                const float t = 1.0f - Clamp(std::fabs(distanceFromCenter) / kFocusFalloffLines, 0.0f, 1.0f);
                return SmoothStep01(t);
            };

            for (int offset = -kContextLines; offset <= kContextLines; ++offset) {
                const int idx = baseIndex + offset;
                if (idx < 0 || idx >= static_cast<int>(state.lyrics.lines.size())) continue;

                const float distance = static_cast<float>(idx) - lyricsScrollPos_;
                const float y = centerY + distance * lineHeight;

                const float edgeFade = EdgeFade(distance);
                if (edgeFade <= 0.01f) continue;

                D2D1_RECT_F lineRect = D2D1::RectF(
                    bodyRect.left, y - lineHeight * 0.5f,
                    bodyRect.right, y + lineHeight * 0.5f);

                const std::wstring& line = state.lyrics.lines[idx].text;
                const wchar_t* toDraw = line.empty() ? L"\u266A" : line.c_str();
                const UINT32 toDrawLen = static_cast<UINT32>(line.empty() ? 1 : line.size());

                float activeBlend = 0.0f;
                float glowPulse = 0.0f;
                float karaokeProgress = -1.0f;
                if (idx == lyricsHighlightIndex_) {
                    const double sinceBecameActive = now - lyricsHighlightFadeStartTime_;
                    const float fadeT = Clamp(static_cast<float>(sinceBecameActive) / kHighlightFadeDurationSec, 0.0f, 1.0f);
                    activeBlend = instantHighlightSwitch ? 1.0f : SmoothStep01(fadeT);

                    constexpr float kGlowHoldSec = 0.15f;
                    constexpr float kGlowDecaySec = 0.85f;
                    if (sinceBecameActive < kHighlightFadeDurationSec) {
                        glowPulse = fadeT;
                    } else {
                        const double afterHold = sinceBecameActive - kHighlightFadeDurationSec - kGlowHoldSec;
                        if (afterHold < 0.0) {
                            glowPulse = 1.0f;
                        } else {
                            glowPulse = 1.0f - SmoothStep01(Clamp(static_cast<float>(afterHold / kGlowDecaySec), 0.0f, 1.0f));
                        }
                    }

                    if (settings.karaokeLyrics) {
                        const int64_t lineStartMs = state.lyrics.lines[idx].timeMs;
                        int64_t lineEndMs = lineStartMs + 4000;
                        if (idx + 1 < static_cast<int>(state.lyrics.lines.size())) {
                            lineEndMs = state.lyrics.lines[idx + 1].timeMs;
                        } else if (state.media.endTicks > 0) {
                            lineEndMs = state.media.endTicks / 10000;
                        }
                        const int64_t span = lineEndMs - lineStartMs;
                        karaokeProgress = span > 0
                            ? Clamp(static_cast<float>(posMs - lineStartMs) / static_cast<float>(span), 0.0f, 1.0f)
                            : 1.0f;
                    }
                } else if (idx == lyricsHighlightPrevIndex_) {
                    if (instantHighlightSwitch) {
                        activeBlend = 0.0f;
                        glowPulse = 0.0f;
                    } else {
                        const float fadeT = Clamp(static_cast<float>(now - lyricsHighlightFadeStartTime_) / kHighlightFadeDurationSec, 0.0f, 1.0f);
                        activeBlend = std::pow(1.0f - SmoothStep01(fadeT), 1.4f);
                        glowPulse = 1.0f - SmoothStep01(fadeT);
                    }
                }


                if (activeBlend > 0.01f) {
                    D2D1_RECT_F activeLineRect = D2D1::RectF(
                        lineRect.left, y - lineHeight * 0.66f,
                        lineRect.right, y + lineHeight * 0.66f);

                    const float availableWidth = activeLineRect.right - activeLineRect.left;
                    IDWriteTextFormat* drawFormat = activeFormat;

                    ComPtr<IDWriteTextLayout> measureLayout;
                    dwriteFactory_->CreateTextLayout(toDraw, toDrawLen, activeFormat,
                                                     availableWidth, lineHeight, &measureLayout);
                    float textWidth = availableWidth;
                    if (measureLayout) {
                        DWRITE_TEXT_METRICS metrics{};
                        measureLayout->GetMetrics(&metrics);
                        textWidth = metrics.widthIncludingTrailingWhitespace;
                    }


                    if (textWidth > availableWidth && textWidth > 0.0f) {
                        const float fitFontSize = std::max(
                            9.0f, kLyricsActiveFontSize * scale * settings.textScale *
                                      (availableWidth / textWidth) * 0.96f);
                        if (std::fabs(lyricsActiveFitTextFormatSize_ - fitFontSize) > 0.1f ||
                            !lyricsActiveFitTextFormat_) {
                            makeActiveFormat(fitFontSize, lyricsActiveFitTextFormat_);
                            lyricsActiveFitTextFormatSize_ = fitFontSize;
                        }
                        if (lyricsActiveFitTextFormat_) {
                            drawFormat = lyricsActiveFitTextFormat_.Get();
                        }
                    }

                    if (karaokeProgress >= 0.0f) {
                        const float renderedTextWidth =
                            (drawFormat == lyricsActiveFitTextFormat_.Get())
                                ? availableWidth * 0.96f
                                : std::min(textWidth, availableWidth);
                        const float wipeX = activeLineRect.left + karaokeProgress * renderedTextWidth;

                        if (settings.karaokeLetterGlow) {
                            DrawKaraokeLetterPop(toDraw, toDrawLen, drawFormat, activeLineRect,
                                                 wipeX, activeBlend * edgeFade, kKaraokeUnsungOpacity,
                                                 settings.karaokeLetterGlow, lyricsFxMix_);
                        } else {
                            mutedBrush_->SetOpacity(activeBlend * edgeFade * kKaraokeUnsungOpacity);
                            target_->DrawTextW(toDraw, toDrawLen, drawFormat, activeLineRect,
                                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

                            if (wipeX > activeLineRect.left) {
                                D2D1_RECT_F sungClip = D2D1::RectF(
                                    activeLineRect.left, activeLineRect.top,
                                    std::min(wipeX, activeLineRect.right), activeLineRect.bottom);
                                target_->PushAxisAlignedClip(sungClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                                textBrush_->SetOpacity(activeBlend * edgeFade);
                                target_->DrawTextW(toDraw, toDrawLen, drawFormat, activeLineRect,
                                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                                target_->PopAxisAlignedClip();
                            }
                        }


                        if (karaokeProgress < 1.0f && lyricsFxMix_ > 0.01f) {
                            const float trailWidth = kKaraokeGlowTrailWidth * scale;
                            const float leadWidth = kKaraokeGlowLeadWidth * scale;
                            const float peakAlpha = kKaraokeGlowPeakAlpha * activeBlend * edgeFade * lyricsFxMix_;
                            const float peakOffset = trailWidth / (trailWidth + leadWidth);
                            D2D1_GRADIENT_STOP glowStops[3] = {
                                {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                                {peakOffset, D2D1::ColorF(1.0f, 1.0f, 1.0f, peakAlpha)},
                                {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                            };
                            ComPtr<ID2D1GradientStopCollection> glowStopCollection;
                            target_->CreateGradientStopCollection(glowStops, 3, &glowStopCollection);
                            if (glowStopCollection) {
                                ComPtr<ID2D1LinearGradientBrush> glowBrush;
                                target_->CreateLinearGradientBrush(
                                    D2D1::LinearGradientBrushProperties(
                                        D2D1::Point2F(wipeX - trailWidth, y),
                                        D2D1::Point2F(wipeX + leadWidth, y)),
                                    glowStopCollection.Get(), &glowBrush);
                                if (glowBrush) {
                                    target_->DrawTextW(toDraw, toDrawLen, drawFormat, activeLineRect,
                                                       glowBrush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                                }
                            }
                        }
                    } else {

                        const float glowStrength = glowPulse * edgeFade * lyricsFxMix_;
                        if (glowStrength > 0.02f) {
                            constexpr int kGlowStampCount = 8;
                            constexpr float kGlowRadiusInner = 0.9f;
                            constexpr float kGlowRadiusOuter = 2.0f;
                            constexpr float kGlowRadiusBloom = 4.2f;
                            const float innerAlpha = 0.05f * glowStrength;
                            const float outerAlpha = 0.028f * glowStrength;
                            const float bloomAlpha = 0.016f * glowStrength;

                            for (int ring = 0; ring < 3; ++ring) {
                                const float radius = (ring == 0 ? kGlowRadiusInner
                                                       : ring == 1 ? kGlowRadiusOuter
                                                                   : kGlowRadiusBloom) * scale;
                                const float alpha = (ring == 0 ? innerAlpha
                                                      : ring == 1 ? outerAlpha
                                                                  : bloomAlpha);
                                if (alpha <= 0.002f) continue;

                                textBrush_->SetOpacity(alpha);
                                for (int i = 0; i < kGlowStampCount; ++i) {
                                    const float a = (2.0f * 3.14159265f * i) / kGlowStampCount;
                                    const float ox = std::cos(a) * radius;
                                    const float oy = std::sin(a) * radius;
                                    D2D1_RECT_F stampRect = D2D1::RectF(
                                        activeLineRect.left + ox, activeLineRect.top + oy,
                                        activeLineRect.right + ox, activeLineRect.bottom + oy);
                                    target_->DrawTextW(toDraw, toDrawLen, drawFormat, stampRect,
                                                       textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                                }
                            }
                        }

                        textBrush_->SetOpacity(activeBlend * edgeFade);
                        target_->DrawTextW(toDraw, toDrawLen, drawFormat, activeLineRect,
                                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    }
                }


                const float dimOpacity = kMaxNeighborOpacity * (1.0f - activeBlend) * edgeFade;
                if (dimOpacity > 0.01f) {
                    mutedBrush_->SetOpacity(dimOpacity);
                    target_->DrawTextW(toDraw, toDrawLen, textFormat_.Get(), lineRect,
                                       mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
            }

            textBrush_->SetOpacity(0.96f);
            mutedBrush_->SetOpacity(0.75f);
        } else {

            const float lineHeight = 19.0f * scale;
            const size_t maxLines = std::min<size_t>(
                state.lyrics.lines.size(),
                static_cast<size_t>((bodyRect.bottom - bodyRect.top) / lineHeight));

            textBrush_->SetOpacity(0.82f);
            for (size_t i = 0; i < maxLines; ++i) {
                D2D1_RECT_F lineRect = D2D1::RectF(
                    bodyRect.left, bodyRect.top + i * lineHeight,
                    bodyRect.right, bodyRect.top + (i + 1) * lineHeight);
                const std::wstring& line = state.lyrics.lines[i].text;
                target_->DrawTextW(line.c_str(), static_cast<UINT32>(line.size()), textFormat_.Get(),
                                   lineRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
            textBrush_->SetOpacity(0.96f);
        }
    }

    void DrawTimeDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now, float scale, SYSTEMTIME& local) {
        (void)now;

        const float cx = (rect.left + rect.right) * 0.5f;
        const float cy = (rect.top + rect.bottom) * 0.5f;

        if (settings.clockAccentGlow) {
            D2D1_COLOR_F accentColor = accentBrush_ ? accentBrush_->GetColor() : D2D1::ColorF(0x4cc9f0);
            D2D1_GRADIENT_STOP stops[2] = {
                {0.0f, D2D1::ColorF(accentColor.r, accentColor.g, accentColor.b, 0.24f)},
                {1.0f, D2D1::ColorF(accentColor.r, accentColor.g, accentColor.b, 0.0f)},
            };
            ComPtr<ID2D1GradientStopCollection> glowStops;
            target_->CreateGradientStopCollection(stops, 2, &glowStops);

            if (glowStops) {
                const D2D1_POINT_2F glowCenter = D2D1::Point2F(cx, cy - 8.0f * scale);
                ComPtr<ID2D1RadialGradientBrush> glowBrush;
                target_->CreateRadialGradientBrush(
                    D2D1::RadialGradientBrushProperties(glowCenter, D2D1::Point2F(0, 0),
                                                         150.0f * scale, 70.0f * scale),
                    glowStops.Get(), &glowBrush);
                if (glowBrush) {
                    target_->FillEllipse(D2D1::Ellipse(glowCenter, 150.0f * scale, 70.0f * scale), glowBrush.Get());
                }
            }
        }


        const std::wstring timeText = FormatIslandTime(local, settings.clockFollowSystem,
                                                       settings.use24HourClock, settings.showSeconds);
        const std::wstring dateText = FormatIslandDate(local, settings.dateFormat, L"dddd, MMMM d");

        IDWriteTextFormat* bigFmt = timeDashboardFormat_ ? timeDashboardFormat_.Get() : hugeTextFormat_.Get();
        IDWriteTextFormat* smallFmt = dateDashboardFormat_ ? dateDashboardFormat_.Get() : boldTextFormat_.Get();

        const std::wstring& headline = settings.dateFirst ? dateText : timeText;
        const std::wstring& subline = settings.dateFirst ? timeText : dateText;
        IDWriteTextFormat* headlineFmt = settings.dateFirst ? smallFmt : bigFmt;
        IDWriteTextFormat* sublineFmt = settings.dateFirst ? bigFmt : smallFmt;

        if (settings.dateFirst) {

            const D2D1_RECT_F headRect = D2D1::RectF(rect.left, cy - 46.0f * scale, rect.right, cy - 22.0f * scale);
            textBrush_->SetOpacity(0.92f);
            target_->DrawTextW(headline.c_str(), static_cast<UINT32>(headline.size()), headlineFmt,
                               headRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);

            const D2D1_RECT_F subRect = D2D1::RectF(rect.left, cy - 20.0f * scale, rect.right, cy + 44.0f * scale);
            textBrush_->SetOpacity(0.98f);
            target_->DrawTextW(subline.c_str(), static_cast<UINT32>(subline.size()), sublineFmt,
                               subRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        } else {
            const D2D1_RECT_F headRect = D2D1::RectF(rect.left, cy - 44.0f * scale, rect.right, cy + 20.0f * scale);
            textBrush_->SetOpacity(0.98f);
            target_->DrawTextW(headline.c_str(), static_cast<UINT32>(headline.size()), headlineFmt,
                               headRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);

            const D2D1_RECT_F subRect = D2D1::RectF(rect.left, cy + 22.0f * scale, rect.right, cy + 46.0f * scale);
            mutedBrush_->SetOpacity(0.85f);
            target_->DrawTextW(subline.c_str(), static_cast<UINT32>(subline.size()), sublineFmt,
                               subRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
        textBrush_->SetOpacity(0.98f);

        const bool micActive = state.system.micActive && settings.privacyDots && settings.privacyDotsMic;
        const bool camActive = state.system.cameraActive && settings.privacyDots && settings.privacyDotsCam;

        if (camActive || micActive) {
            std::wstring label;
            D2D1_COLOR_F dotColor;

            if (camActive && micActive) {
                dotColor = settings.privacyDotsCamHex;
                if (!state.system.cameraApp.empty() && !state.system.micApp.empty() && state.system.cameraApp == state.system.micApp) {
                    label = state.system.cameraApp + L" is using camera & microphone";
                } else if (!state.system.cameraApp.empty() && !state.system.micApp.empty()) {
                    label = state.system.cameraApp + L" & " + state.system.micApp + L" using camera & mic";
                } else if (!state.system.cameraApp.empty()) {
                    label = state.system.cameraApp + L" is using camera & microphone";
                } else if (!state.system.micApp.empty()) {
                    label = state.system.micApp + L" is using camera & microphone";
                } else {
                    label = L"Camera & microphone in use";
                }
            } else if (camActive) {
                dotColor = settings.privacyDotsCamHex;
                if (!state.system.cameraApp.empty()) {
                    label = state.system.cameraApp + L" is using your camera";
                } else {
                    label = L"Camera in use";
                }
            } else {
                dotColor = settings.privacyDotsMicHex;
                if (!state.system.micApp.empty()) {
                    label = state.system.micApp + L" is using your microphone";
                } else {
                    label = L"Microphone in use";
                }
            }

            IDWriteTextFormat* fmt = smallTextFormat_ ? smallTextFormat_.Get() : textFormat_.Get();
            if (fmt && dwriteFactory_) {
                ComPtr<IDWriteTextLayout> textLayout;
                HRESULT hr = dwriteFactory_->CreateTextLayout(
                    label.c_str(), static_cast<UINT32>(label.size()),
                    fmt, 500.0f, 30.0f, &textLayout);

                if (SUCCEEDED(hr) && textLayout) {
                    DWRITE_TEXT_METRICS tm = {};
                    textLayout->GetMetrics(&tm);

                    const float pillH = 22.0f * scale;
                    const float pillW = tm.width + 28.0f * scale;
                    const float pillX = cx - pillW * 0.5f;
                    const float pillY = rect.bottom - 18.0f * scale - pillH;

                    ComPtr<ID2D1SolidColorBrush> badgeBg;
                    target_->CreateSolidColorBrush(WithAlpha(material_.raised, material_.raised.a * settingsOpacity_), &badgeBg);
                    if (badgeBg) {
                        target_->FillRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(pillX, pillY, pillX + pillW, pillY + pillH), pillH * 0.5f, pillH * 0.5f),
                            badgeBg.Get());
                    }

                    ComPtr<ID2D1SolidColorBrush> dotBrush;
                    dotColor.a = settingsOpacity_;
                    target_->CreateSolidColorBrush(dotColor, &dotBrush);
                    if (dotBrush) {
                        const float badgeDotR = 3.5f * scale;
                        target_->FillEllipse(
                            D2D1::Ellipse(D2D1::Point2F(pillX + 10.0f * scale, pillY + pillH * 0.5f), badgeDotR, badgeDotR),
                            dotBrush.Get());
                    }

                    mutedBrush_->SetOpacity(0.90f);
                    target_->DrawTextLayout(
                        D2D1::Point2F(pillX + 18.0f * scale, pillY + (pillH - tm.height) * 0.5f),
                        textLayout.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                    mutedBrush_->SetOpacity(0.75f);
                }
            }
        }

        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }

    void DrawIdleDashboard(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                           double now) {
        if (settings.gameOverlay || g_gameOverlayPinned.load()) {
            DrawGameOverlay(state, rect, 1.0f);
            return;
        }
        if (!clockFormat_) return;


        PublishContentGeometry(rect);

        const float dashHeight = rect.bottom - rect.top;
        const float dashRadius = ContentIslandRadius(dashHeight);
        ComPtr<ID2D1Geometry> dashMask = CreateIslandMaskGeometry(rect, dashRadius, g_settings.notchStyle);
        ID2D1Layer* dashLayer = AcquireLayer();
        const bool haveDashMask = dashMask && dashLayer;
        if (haveDashMask) {
            target_->PushLayer(D2D1::LayerParameters(rect, dashMask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE), dashLayer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        SYSTEMTIME local = {};
        GetLocalTime(&local);
        const std::wstring collapsedTime = FormatIslandTime(local, settings.clockFollowSystem,
                                                            settings.use24HourClock,
                                                            settings.showSeconds);
        const wchar_t* timeBuf = collapsedTime.c_str();

        const float scale = 1.0f;
        const float width = rect.right - rect.left;

        bool hasWeather = state.weather.hasData && (now - state.weather.lastUpdated < 3600.0);
        std::wstring wIcon = L"🌡️";
        std::wstring wText = Loc(L"Loading...");
        if (hasWeather) {
            wText = state.weather.weatherDesc;
            GetWeatherIconAndText(state.weather.weatherCode, wIcon, wText);
        }


        (void)width;
        auto SmoothFade = [](float t) {
            t = Clamp(t, 0.0f, 1.0f);
            return t * t * (3.0f - 2.0f * t);
        };


        const float collapsedAlpha = SmoothFade((70.0f - dashHeight) / 30.0f);
        const float expandedAlpha = SmoothFade((dashHeight - 56.0f) / 64.0f);

        ID2D1Layer* dashFadeLayer = AcquireLayer();

        if (collapsedAlpha > 0.01f) {
            if (dashFadeLayer) {
                target_->PushLayer(D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                          D2D1::IdentityMatrix(), collapsedAlpha, nullptr,
                                                          D2D1_LAYER_OPTIONS_NONE),
                                   dashFadeLayer);
            }


            const IdleStripMetrics idleMetrics = MeasureIdleStrip(state, settings, now);
            IDWriteTextFormat* idleFmt =
                idleTextFormat_ ? idleTextFormat_.Get() : smallTextFormat_.Get();


            const float privacyReserve =
                idleMetrics.hasPrivacy ? IdleStripLayout::kPrivacyReserve * scale : 0.0f;
            const float innerLeft = rect.left + IdleStripLayout::kPadX * scale;
            const float innerRight =
                rect.right - IdleStripLayout::kPadX * scale - privacyReserve;

            float blockWidth = idleMetrics.clockWidth;
            if (idleMetrics.hasWeather) {
                blockWidth += (IdleStripLayout::kSlotGap * 2.0f +
                               IdleStripLayout::kDividerWidth) * scale +
                              idleMetrics.weatherWidth;
            }


            const float slack = std::max(0.0f, (innerRight - innerLeft) - blockWidth);
            float slotX = innerLeft + slack * 0.5f;


            textBrush_->SetOpacity(0.96f);
            const D2D1_RECT_F timeRect =
                D2D1::RectF(slotX, rect.top, slotX + idleMetrics.clockWidth, rect.bottom);
            target_->DrawTextW(timeBuf, static_cast<UINT32>(wcslen(timeBuf)), idleFmt,
                               timeRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            slotX += idleMetrics.clockWidth;

            if (idleMetrics.hasWeather) {
                slotX += IdleStripLayout::kSlotGap * scale;

                ComPtr<ID2D1SolidColorBrush> divider;
                target_->CreateSolidColorBrush(
                    WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_),
                    &divider);
                if (divider) {
                    const float divW = IdleStripLayout::kDividerWidth * scale;
                    const float divTop = rect.top + IdleStripLayout::kDividerInsetY * scale;
                    const float divBottom = rect.bottom - IdleStripLayout::kDividerInsetY * scale;
                    target_->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(slotX, divTop, slotX + divW, divBottom),
                                          divW * 0.5f, divW * 0.5f), divider.Get());
                }
                slotX += (IdleStripLayout::kDividerWidth + IdleStripLayout::kSlotGap) * scale;

                wchar_t weatherLabel[32] = {};
                if (hasWeather) swprintf_s(weatherLabel, L"%s %.0f\x00B0", wIcon.c_str(), state.weather.temperature);
                else wcscpy_s(weatherLabel, ARRAYSIZE(weatherLabel), L"\U0001F321\uFE0F --\x00B0");

                const D2D1_RECT_F wRect =
                    D2D1::RectF(slotX, rect.top, slotX + idleMetrics.weatherWidth, rect.bottom);
                target_->DrawTextW(weatherLabel, static_cast<UINT32>(wcslen(weatherLabel)), idleFmt,
                                   wRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            }
            textBrush_->SetOpacity(1.0f);

            if (dashFadeLayer) {
                target_->PopLayer();
            }
        }

        if (expandedAlpha > 0.01f) {
            if (dashFadeLayer) {
                target_->PushLayer(D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                          D2D1::IdentityMatrix(), expandedAlpha, nullptr,
                                                          D2D1_LAYER_OPTIONS_NONE),
                                   dashFadeLayer);
            }


            std::vector<int> activeTabs;
            activeTabs.push_back(3);
            activeTabs.push_back(0);
            if (settings.weather) activeTabs.push_back(1);
            if (settings.hardwareMonitorModule) activeTabs.push_back(2);
            if (settings.fileTrayModule) activeTabs.push_back(4);

            int maxTabs = static_cast<int>(activeTabs.size());
            int tabIdx = NormalizedTabIndex(settings);
            if (tabIdx >= maxTabs) tabIdx = maxTabs - 1;


            const float fullW = std::max(MediaLayout::kExpandedWidth, rect.right - rect.left);
            const float fullH = std::max(MediaLayout::kExpandedHeight, rect.bottom - rect.top);
            const float fullCx = (rect.left + rect.right) * 0.5f;
            const D2D1_RECT_F fullRect = D2D1::RectF(fullCx - fullW * 0.5f, rect.top,
                                                     fullCx + fullW * 0.5f, rect.top + fullH);

            DrawTabTransition(1, tabIdx, activeTabs, fullRect, now, [&](int activeTabId) {
                if (activeTabId == 3) DrawTimeDashboard(state, fullRect, settings, now, scale, local);
                else if (activeTabId == 0) DrawCalendarDashboard(state, fullRect, settings, now, scale, local);
                else if (activeTabId == 1) DrawWeatherDashboard(state, fullRect, settings, now, scale, hasWeather, wIcon, wText);
                else if (activeTabId == 2) DrawHardwareMonitorDashboard(state, fullRect, settings, scale);
                else if (activeTabId == 4) DrawFileTrayDashboard(state, fullRect, settings, scale);
            });

            DrawTabPagination(fullRect, maxTabs);

            if (dashFadeLayer) {
                target_->PopLayer();
            }
        }

        if (expandedAlpha <= 0.01f && !g_trayDragOver.load(std::memory_order_relaxed)) {
            g_idleTab = 0;
            ResetTabTransition();
        }

        if (haveDashMask) target_->PopLayer(); else target_->PopAxisAlignedClip();
    }

    void DrawGameOverlay(const SharedState& state, D2D1_RECT_F rect, float unused_scale) {
        (void)unused_scale;
        const float scale = 1.0f;
        const bool compact = g_settings.gameOverlayCompact;
        const GameOverlayLayout::Metrics m = GameOverlayLayout::For(compact);

        const float cardTop = rect.top + m.padY;
        const float cardBottom = rect.bottom - m.padY;
        float cursorX = rect.left + m.padX;


        if (g_settings.gameOverlayShowFps) {
            const D2D1_RECT_F fpsCard = D2D1::RectF(cursorX, cardTop, cursorX + m.fpsW, cardBottom);
            DrawCard(fpsCard, m.radius);

            ComPtr<ID2D1SolidColorBrush> fpsIcon;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.accent, 0.90f * settingsOpacity_), &fpsIcon)) && fpsIcon) {
                DrawMetricGlyph(D2D1::Point2F(fpsCard.left + 15.0f * scale, fpsCard.top + 15.0f * scale),
                                15.0f * scale, 9, fpsIcon.Get());
            }

            const float textLeft = fpsCard.left + 28.0f * scale;
            const float textRight = fpsCard.right - 9.0f * scale;

            if (g_settings.showMetricText && smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                mutedBrush_->SetOpacity(0.58f);
                target_->DrawTextW(L"FPS", 3, smallTextFormat_.Get(),
                                   D2D1::RectF(textLeft, fpsCard.top + 2.0f * scale,
                                               textRight, fpsCard.top + 16.0f * scale),
                                   mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            wchar_t fpsValue[16] = {};
            swprintf_s(fpsValue, L"%d", state.system.renderFps);
            IDWriteTextFormat* fpsFmt = clockFormat_ ? clockFormat_.Get() : textFormat_.Get();
            if (fpsFmt) {


                fpsFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                textBrush_->SetOpacity(0.97f);


                const float top = g_settings.showMetricText ? fpsCard.top + 16.0f * scale : cardTop;
                target_->DrawTextW(fpsValue, static_cast<UINT32>(wcslen(fpsValue)), fpsFmt,
                                   D2D1::RectF(textLeft, top,
                                               textRight, cardBottom - 3.0f * scale),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                fpsFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            cursorX = fpsCard.right + m.fpsGap;
        }


        struct GameCard {
            const wchar_t* label;
            int percent;
            int glyph;
            bool enabled;
        };
        const GameCard cards[] = {
            {L"CPU", state.system.cpuPercent,              3, g_settings.gameOverlayShowCpu},
            {L"RAM", state.system.memoryPercent,           4, g_settings.gameOverlayShowRam},
            {L"GPU", state.system.gpuPercent,              5, g_settings.gameOverlayShowGpu},
            {L"DISK", 100 - state.system.diskFreePercent,  8, g_settings.gameOverlayShowDisk},
        };

        for (const GameCard& card : cards) {
            if (!card.enabled) {
                continue;
            }
            if (cursorX + m.cardW > rect.right - m.padX + 0.5f) {
                break;
            }
            DrawGameMetricCard(D2D1::RectF(cursorX, cardTop, cursorX + m.cardW, cardBottom),
                               card.label, card.percent, card.glyph, m.radius);
            cursorX += m.cardW + m.gap;
        }

        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawGameMetricCard(D2D1_RECT_F rect, const wchar_t* label, int percent, int glyph, float radius) {
        const float scale = 1.0f;


        const bool known = percent >= 0;
        const float pct = known ? Clamp(percent / 100.0f, 0.0f, 1.0f) : 0.0f;
        const D2D1_COLOR_F tint = known ? LoadStateColor(pct) : material_.accent;


        DrawCard(rect, radius);

        ComPtr<ID2D1SolidColorBrush> glyphBrush;
        if (SUCCEEDED(target_->CreateSolidColorBrush(
                WithAlpha(tint, 0.85f * settingsOpacity_), &glyphBrush)) && glyphBrush) {
            DrawMetricGlyph(D2D1::Point2F(rect.left + 15.0f * scale, rect.top + 15.0f * scale),
                            14.0f * scale, glyph, glyphBrush.Get());
        }

        const float textLeft = rect.left + 28.0f * scale;
        const float textRight = rect.right - 8.0f * scale;


        if (g_settings.showMetricText && smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            mutedBrush_->SetOpacity(0.58f);
            target_->DrawTextW(label, static_cast<UINT32>(wcslen(label)), smallTextFormat_.Get(),
                               D2D1::RectF(textLeft, rect.top + 2.0f * scale,
                                           textRight, rect.top + 16.0f * scale),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        wchar_t value[16] = {};
        if (known) {
            swprintf_s(value, L"%d%%", percent);
        } else {
            wcscpy_s(value, ARRAYSIZE(value), L"--");
        }

        if (textFormat_) {
            textFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            textBrush_->SetOpacity(0.95f);


            const float valueTop = g_settings.showMetricText ? rect.top + 17.0f * scale
                                                             : rect.top + 4.0f * scale;
            target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                               D2D1::RectF(textLeft, valueTop,
                                           textRight, rect.bottom - 8.0f * scale),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            textFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }


        const D2D1_RECT_F track = D2D1::RectF(rect.left + 13.0f * scale, rect.bottom - 7.0f * scale,
                                              rect.right - 13.0f * scale, rect.bottom - 4.5f * scale);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.25f * scale, 1.25f * scale), trackBrush.Get());
        }
        const float span = (track.right - track.left) * pct;
        if (span > 0.5f) {
            ComPtr<ID2D1SolidColorBrush> fillBrush;
            if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(tint, 0.95f), &fillBrush)) && fillBrush) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(track.left, track.top, track.left + span, track.bottom),
                                      1.25f * scale, 1.25f * scale),
                    fillBrush.Get());
            }
        }

        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }


    void ResetTabTransition() {
        tabInit_ = false;
        tabAnimating_ = false;
        g_tabAnimating.store(false, std::memory_order_relaxed);
        g_tabEdgeBump.store(0, std::memory_order_relaxed);
    }

    template <typename DrawFn>
    void DrawTabTransition(int context, int tabIdx, const std::vector<int>& tabIds,
                           D2D1_RECT_F rect, double now, DrawFn&& drawTab) {
        const int count = static_cast<int>(tabIds.size());
        if (count <= 0) {
            ResetTabTransition();
            return;
        }
        tabIdx = ClampInt(tabIdx, 0, count - 1);


        constexpr float kStiffness = 250.0f;
        constexpr float kDamping = 31.0f;
        constexpr float kTravelPx = 34.0f;
        constexpr float kMinScale = 0.965f;
        constexpr float kFadePower = 1.4f;

        float dt = static_cast<float>(now - tabLastDrawn_);
        tabLastDrawn_ = now;


        dt = tabAnimating_ ? Clamp(dt, 0.001f, 0.05f) : (1.0f / 120.0f);


        if (!tabInit_ || context != tabContext_ || count != tabCount_) {
            tabInit_ = true;
            tabContext_ = context;
            tabCount_ = count;
            tabPos_ = static_cast<float>(tabIdx);
            tabTarget_ = tabPos_;
            tabVel_ = 0.0f;
            tabDir_ = 1.0f;
            tabAnimating_ = false;
        }
        const float newTarget = static_cast<float>(tabIdx);
        if (newTarget != tabTarget_) {
            tabDir_ = newTarget > tabTarget_ ? 1.0f : -1.0f;
            tabTarget_ = newTarget;
        }


        g_tabEdgeBump.store(0, std::memory_order_relaxed);

        if (tabPos_ != tabTarget_ || tabVel_ != 0.0f) {
            float remaining = dt;
            while (remaining > 0.0f) {
                const float h = std::min(remaining, 0.004f);
                tabVel_ += (-kStiffness * (tabPos_ - tabTarget_) - kDamping * tabVel_) * h;
                tabPos_ += tabVel_ * h;


                const float maxTabPos = static_cast<float>(count - 1);
                if (tabPos_ < 0.0f) {
                    tabPos_ = 0.0f;
                    if (tabVel_ < 0.0f) tabVel_ = 0.0f;
                } else if (tabPos_ > maxTabPos) {
                    tabPos_ = maxTabPos;
                    if (tabVel_ > 0.0f) tabVel_ = 0.0f;
                }
                remaining -= h;
            }
            if (std::fabs(tabPos_ - tabTarget_) < 0.0008f && std::fabs(tabVel_) < 0.02f) {
                tabPos_ = tabTarget_;
                tabVel_ = 0.0f;
            }
        }

        const bool moving = (tabPos_ != tabTarget_ || tabVel_ != 0.0f);
        tabAnimating_ = moving;
        g_tabAnimating.store(moving, std::memory_order_relaxed);

        if (!moving) {
            drawTab(tabIds[tabIdx]);
            return;
        }
        g_tabLastPaintAt.store(now, std::memory_order_relaxed);

        const D2D1_POINT_2F center =
            D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);

        if (!tabLayer_) {
            target_->CreateLayer(&tabLayer_);
        }


        auto drawLayer = [&](int index) {
            if (index < 0 || index >= count) {
                return;
            }
            const float d = static_cast<float>(index) - tabPos_;
            const float ad = Clamp(std::fabs(d), 0.0f, 1.0f);
            const float eased = SmoothStep01(ad);

            const float alpha = std::pow(1.0f - eased, kFadePower);
            if (alpha <= 0.004f) {
                return;
            }

            const float scale = 1.0f - (1.0f - kMinScale) * eased;
            const float dy = d * kTravelPx;

            target_->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, center) *
                                  D2D1::Matrix3x2F::Translation(0.0f, dy) * oldTransform);
            if (alpha < 0.995f && tabLayer_) {
                target_->PushLayer(
                    D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                          D2D1::IdentityMatrix(), alpha, nullptr,
                                          D2D1_LAYER_OPTIONS_NONE),
                    tabLayer_.Get());
                drawTab(tabIds[index]);
                target_->PopLayer();
            } else {
                drawTab(tabIds[index]);
            }
            target_->SetTransform(oldTransform);
        };


        const int lo = static_cast<int>(std::floor(tabPos_));
        if ((tabPos_ - static_cast<float>(lo)) < 0.5f) {
            drawLayer(lo + 1);
            drawLayer(lo);
        } else {
            drawLayer(lo);
            drawLayer(lo + 1);
        }
    }


    void DrawTabPagination(D2D1_RECT_F rect, int tabCount) {
        if (tabCount <= 1) {
            return;
        }
        ID2D1SolidColorBrush* dotBrush = AcquireBrush(WithAlpha(material_.textPrimary, 1.0f));
        if (!dotBrush) {
            return;
        }

        const float dotX = rect.right - 10.0f;
        const float spacing = 9.0f;
        const float r = 2.5f;
        const float startY = (rect.top + rect.bottom) * 0.5f - spacing * (tabCount - 1) * 0.5f;


        for (int i = 0; i < tabCount; ++i) {
            const float under = SmoothStep01(Clamp(1.0f - std::fabs(tabPos_ - static_cast<float>(i)), 0.0f, 1.0f));
            dotBrush->SetOpacity(0.22f * (1.0f - under) * settingsOpacity_);
            target_->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(dotX, startY + spacing * static_cast<float>(i)), r, r),
                dotBrush);
        }


        const float pos = Clamp(tabPos_, -0.3f, static_cast<float>(tabCount) - 0.7f);
        const float stretch = Clamp(std::fabs(tabVel_) * 0.55f, 0.0f, 3.5f);
        const float halfH = r + 2.2f + stretch;
        const float cy = startY + spacing * pos;
        dotBrush->SetOpacity(0.90f * settingsOpacity_);
        target_->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(dotX - r, cy - halfH, dotX + r, cy + halfH), r, r),
            dotBrush);
    }


    void PublishContentGeometry(D2D1_RECT_F rect, float rightTrim = 0.0f) {
        const unsigned seq = g_mediaHitSeq.load(std::memory_order_relaxed);
        g_mediaHitSeq.store(seq + 1, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);

        g_mediaHitLeft.store(rect.left, std::memory_order_relaxed);
        g_mediaHitTop.store(rect.top, std::memory_order_relaxed);
        g_mediaHitRight.store(rect.right, std::memory_order_relaxed);
        g_mediaHitBottom.store(rect.bottom, std::memory_order_relaxed);
        g_mediaHitScale.store(g_settings.sizeScale, std::memory_order_relaxed);
        g_mediaHitTrim.store(rightTrim, std::memory_order_relaxed);
        g_mediaHitStamp.store(GetTickCount64(), std::memory_order_relaxed);

        std::atomic_thread_fence(std::memory_order_release);
        g_mediaHitSeq.store(seq + 2, std::memory_order_relaxed);
    }


    float ContentIslandRadius(float contentHeight) const {
        if (g_settings.notchStyle) {
            return 16.0f;
        }
        if (g_settings.w11Style) {
            return 8.0f;
        }
        return std::min(contentHeight * 0.5f, 44.0f);
    }


    void DrawMedia(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                   double now) {
        const float height = rect.bottom - rect.top;


        {
            const float curW = rect.right - rect.left;
            if (std::fabs(curW - islandSizeLastW_) > 0.25f ||
                std::fabs(height - islandSizeLastH_) > 0.25f) {
                islandSizeLastW_ = curW;
                islandSizeLastH_ = height;
                islandSizeMovedAt_ = now;
            }
            islandSettled_ = (now - islandSizeMovedAt_) > 0.15;
        }

        expandedAnim_ = settings.expandedMediaAnim;
        pillCoverAnim_ = settings.pillCoverAnim;


        const bool sideLyricsOn = false;

        const float immersiveMix = UpdateImmersiveMix(settings, height, now);
        g_immersiveMixPub.store(immersiveMix, std::memory_order_relaxed);
        const float sideLyricsExtra =
            sideLyricsOn ? std::max(0.0f, (rect.right - rect.left) - MediaLayout::kExpandedWidth)
                         : 0.0f;

        PublishContentGeometry(rect, sideLyricsExtra);

        const float radius = ContentIslandRadius(height);
        ComPtr<ID2D1Geometry> mask = CreateIslandMaskGeometry(rect, radius, settings.notchStyle);
        ID2D1Layer* layer = AcquireLayer();

        float expandedAlpha = std::clamp((height - MediaLayout::kExpandedMinHeight) / 60.0f, 0.0f, 1.0f);
        float collapsedAlpha = std::clamp((80.0f - height) / 30.0f, 0.0f, 1.0f);


        constexpr float kCollapsedPillHeight = 44.0f;
        constexpr float kArtMorphEndHeight = 120.0f;
        constexpr float kCollapsedArtPad = 6.0f;
        constexpr float kCollapsedArtSize = kCollapsedPillHeight - kCollapsedArtPad * 2.0f;

        const float artMorphRaw = Clamp((height - kCollapsedPillHeight) /
                                        (kArtMorphEndHeight - kCollapsedPillHeight), 0.0f, 1.0f);


        constexpr float kArtExpandSec = 0.26f;


        const bool artOnMediaTab = NormalizedTabIndex(settings) == MediaTabIndex(settings);
        const bool freshMorph = artMorphLast_ >= 0.0 && (now - artMorphLast_) < 0.25;
        const float dtMorph = freshMorph ? Clamp(static_cast<float>(now - artMorphLast_), 0.001f, 0.05f) : 0.0f;
        artMorphLast_ = now;

        if (!freshMorph || artMorphRaw <= artMorphLin_ || !artOnMediaTab) {
            artMorphLin_ = artMorphRaw;
        } else {
            artMorphLin_ = std::min(artMorphRaw, artMorphLin_ + dtMorph / kArtExpandSec);
            g_layoutDirty = true;
        }
        const float artMorph = SmoothStep01(artMorphLin_);


        if (artMorph >= 1.0f) {
            if (!freshMorph) {
                artBadgeAlpha_ = 1.0f;
            } else if (artBadgeAlpha_ < 1.0f) {
                artBadgeAlpha_ = std::min(1.0f, artBadgeAlpha_ + dtMorph / 0.20f);
                g_layoutDirty = true;
            }
        } else {
            artBadgeAlpha_ = 0.0f;
        }
        float pillClockSection = 0.0f;
        if (settings.mediaPillClock && idleTextFormat_) {
            pillClockSection = MeasureMediaPill(state, settings).sectionWidth;
        }
        const D2D1_RECT_F collapsedArtRect = D2D1::RectF(
            rect.left + pillClockSection + kCollapsedArtPad, rect.top + kCollapsedArtPad,
            rect.left + pillClockSection + kCollapsedArtPad + kCollapsedArtSize,
            rect.top + kCollapsedArtPad + kCollapsedArtSize);
        auto lerpF = [](float a, float b, float t) { return a + (b - a) * t; };
        const D2D1_RECT_F normalArtRect = D2D1::RectF(
            rect.left + MediaLayout::kArtInsetX, rect.top + MediaLayout::kArtInsetY,
            rect.left + MediaLayout::kArtInsetX + MediaLayout::kArtSize,
            rect.top + MediaLayout::kArtInsetY + MediaLayout::kArtSize);
        const D2D1_RECT_F immersiveArtRect = D2D1::RectF(
            rect.left + ImmersiveLayout::kArtLeft, rect.top + ImmersiveLayout::kArtTop,
            rect.left + ImmersiveLayout::kArtLeft + ImmersiveLayout::kArtSize,
            rect.top + ImmersiveLayout::kArtTop + ImmersiveLayout::kArtSize);

        const D2D1_RECT_F expandedArtRect = D2D1::RectF(
            lerpF(normalArtRect.left, immersiveArtRect.left, immersiveMix),
            lerpF(normalArtRect.top, immersiveArtRect.top, immersiveMix),
            lerpF(normalArtRect.right, immersiveArtRect.right, immersiveMix),
            lerpF(normalArtRect.bottom, immersiveArtRect.bottom, immersiveMix));
        const float expandedArtRadius =
            lerpF(16.0f, ImmersiveLayout::kArtSize * 0.5f, immersiveMix);
        const D2D1_RECT_F morphArtRect = D2D1::RectF(
            lerpF(collapsedArtRect.left, expandedArtRect.left, artMorph),
            lerpF(collapsedArtRect.top, expandedArtRect.top, artMorph),
            lerpF(collapsedArtRect.right, expandedArtRect.right, artMorph),
            lerpF(collapsedArtRect.bottom, expandedArtRect.bottom, artMorph));
        const float morphArtRadius = lerpF(kCollapsedArtSize * 0.5f, expandedArtRadius, artMorph);


        if (expandedAlpha > 0.01f && mask && layer) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), expandedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer);


            std::vector<int> activeTabs;

            const bool lyricsFirst = settings.lyricsPinnedFirst && settings.lyrics;
            if (lyricsFirst) activeTabs.push_back(5);
            activeTabs.push_back(0);
            activeTabs.push_back(1);
            if (settings.weather) activeTabs.push_back(2);
            if (settings.hardwareMonitorModule) activeTabs.push_back(3);
            if (settings.fileTrayModule) activeTabs.push_back(4);
            if (settings.lyrics && !lyricsFirst) activeTabs.push_back(5);


            int maxTabs = static_cast<int>(activeTabs.size());
            int tabIdx = NormalizedTabIndex(settings);
            if (tabIdx >= maxTabs) tabIdx = maxTabs - 1;

            auto drawTabContent = [&](int activeTabId) {
            if (activeTabId == 0) {


                const D2D1_RECT_F fullIslandRect = rect;
                const D2D1_RECT_F rect = D2D1::RectF(fullIslandRect.left, fullIslandRect.top,
                                                     fullIslandRect.right - sideLyricsExtra,
                                                     fullIslandRect.bottom);

                float swapAlpha = 1.0f, swapDx = 0.0f;
                UpdateSourceSwap(state, now, &swapAlpha, &swapDx);


                const bool contentGrouped = BeginSwapGroup(swapAlpha, swapDx);
                if (swapAlpha > 0.003f) {

                const float artSize = MediaLayout::kArtSize;
                D2D1_RECT_F artRect = D2D1::RectF(rect.left + MediaLayout::kArtInsetX,
                                                  rect.top + MediaLayout::kArtInsetY,
                                                  rect.left + MediaLayout::kArtInsetX + artSize,
                                                  rect.top + MediaLayout::kArtInsetY + artSize);


                if (artMorph >= 1.0f) {
                    DrawAlbumArtFlip(state.media, expandedArtRect, now, expandedArtRadius,
                                     immersiveMix < 0.01f);
                }


                const bool normalFaded = BeginImmersiveFade(1.0f - immersiveMix);
                if (immersiveMix < 0.999f) {

                const float waveW = 32.0f;
                const float waveH = 20.0f;
                D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 24.0f - waveW,
                                                   rect.top + 20.0f + (artSize - waveH) * 0.5f,
                                                   rect.right - 24.0f,
                                                   rect.top + 20.0f + (artSize + waveH) * 0.5f);

                const float textLeft = artRect.right + 18.0f;
                const float textRight = waveRect.left - 16.0f;


                D2D1_RECT_F titleRect = D2D1::RectF(textLeft, rect.top + 34.0f, textRight, rect.top + 54.0f);
                const std::wstring titleText =
                    state.media.title.empty() ? std::wstring(Loc(L"Unknown")) : state.media.title;
                if (!DrawTitleTransition(titleText, titleRect, textBrush_.Get(), now, !state.media.title.empty())) {
                    DrawMarqueeText(titleText, titleRect, textFormat_.Get(), textBrush_.Get(), now, 42.0f,
                                    marqueeTitleCache_);
                }


                D2D1_RECT_F artistRect = D2D1::RectF(textLeft, rect.top + 54.0f, textRight, rect.top + 74.0f);
                mutedBrush_->SetOpacity(0.80f);
                DrawSwapMarquee(swapArtist_, state.media.artist, artistRect, smallTextFormat_.Get(),
                                mutedBrush_.Get(), now, 30.0f, marqueeArtistCache_, 0.06f);
                mutedBrush_->SetOpacity(0.75f);

                if (!state.media.albumTitle.empty()) {
                    D2D1_RECT_F albumRect = D2D1::RectF(textLeft, rect.top + 68.0f, textRight, rect.top + 84.0f);
                    mutedBrush_->SetOpacity(0.70f);
                    DrawSwapMarquee(swapAlbum_, state.media.albumTitle, albumRect, smallTextFormat_.Get(),
                                    mutedBrush_.Get(), now, 28.0f, marqueeAlbumCache_, 0.12f);
                    mutedBrush_->SetOpacity(0.75f);
                }

                if (state.media.playing) {
                    DrawSpectrum(state, waveRect, settings, now);
                } else {
                    const float gap = 2.5f;
                    const float availableW = waveRect.right - waveRect.left;
                    const int count = 7;
                    const float barWidth = (availableW - gap * (count - 1)) / count;
                    const float centerY = (waveRect.top + waveRect.bottom) * 0.5f;
                    mutedBrush_->SetOpacity(0.5f);
                    for (int i = 0; i < count; ++i) {
                        const float dotX = waveRect.left + i * (barWidth + gap) + barWidth * 0.5f;
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, centerY), 1.2f, 1.2f), mutedBrush_.Get());
                    }
                }


                const float srcLineTop = rect.top + (state.media.albumTitle.empty() ? 70.0f : 85.0f);
                DrawSourceLine(state.media, D2D1::RectF(textLeft, srcLineTop, textRight, srcLineTop + 14.0f), now);
                }
                EndImmersiveFade(normalFaded);
                DrawImmersiveLyricsView(state, rect, settings, now, immersiveMix);
                }
                EndSwapGroup(contentGrouped);


                D2D1_MATRIX_3X2_F playerZoneOldTransform;
                target_->GetTransform(&playerZoneOldTransform);
                if (immersiveMix > 0.001f) {
                    const float ps = 1.0f + (ImmersiveLayout::kPlayerScale - 1.0f) * immersiveMix;
                    target_->SetTransform(
                        D2D1::Matrix3x2F::Scale(
                            ps, ps,
                            D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                          rect.top + ImmersiveLayout::kPlayerPivotY)) *
                        playerZoneOldTransform);
                }


                const bool timelineGrouped = BeginSwapGroup(swapAlpha, 0.0f);


                const float scrubberY = rect.top + MediaLayout::kScrubberY;
                double currentPosition = state.media.positionTicks / 10000000.0;
                double duration = state.media.endTicks / 10000000.0;
                if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                    currentPosition += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
                }
                currentPosition = std::max(0.0, std::min(currentPosition, duration));

                const bool isDraggingThisBar = g_scrubbing.load(std::memory_order_relaxed);
                float progress;
                if (isDraggingThisBar) {
                    progress = Clamp(g_scrubDragFraction.load(std::memory_order_relaxed), 0.0f, 1.0f);
                    currentPosition = duration * progress;
                } else {
                    progress = duration > 0.0 ? static_cast<float>(currentPosition / duration) : 0.0f;
                }

                auto FormatTime = [](double seconds) -> std::wstring {
                    if (seconds <= 0.0 || _isnan(seconds)) return L"0:00";
                    int m = static_cast<int>(seconds) / 60;
                    int s = static_cast<int>(seconds) % 60;
                    wchar_t buf[16];
                    swprintf_s(buf, L"%d:%02d", m, s);
                    return buf;
                };

                std::wstring elapsedStr = FormatTime(currentPosition);
                std::wstring remainStr = L"-" + FormatTime(duration - currentPosition);

                const float scrubLeft = rect.left + MediaLayout::kScrubMargin;
                const float scrubRight = rect.right - MediaLayout::kScrubMargin;

                const float barLeft = scrubLeft + MediaLayout::kScrubBarLeftInset;
                const float barRight = scrubRight - MediaLayout::kScrubBarRightInset;
                const float timeGap = 8.0f;

                D2D1_RECT_F elRect = D2D1::RectF(scrubLeft, scrubberY - 10.0f, barLeft - timeGap, scrubberY + 10.0f);
                D2D1_RECT_F remRect = D2D1::RectF(barRight + timeGap, scrubberY - 10.0f, scrubRight, scrubberY + 10.0f);

                mutedBrush_->SetOpacity(0.8f);
                if (smallTextFormat_) {
                    smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    target_->DrawTextW(elapsedStr.c_str(), static_cast<UINT32>(elapsedStr.size()), smallTextFormat_.Get(), elRect, mutedBrush_.Get());

                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                    target_->DrawTextW(remainStr.c_str(), static_cast<UINT32>(remainStr.size()), smallTextFormat_.Get(), remRect, mutedBrush_.Get());

                    smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                    smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
                }


                if (settings.progressStyle != ProgressStyle::Slim) {
                    DrawStyledProgress(settings.progressStyle, barLeft, barRight, scrubberY, progress,
                                       isDraggingThisBar, state.media.playing, now);
                } else {
                    const uint64_t trackKey = state.media.artGeneration ^ std::hash<std::wstring>{}(state.media.title);
                    const double dtComet = (lastCometTime_ > 0.0) ? std::clamp(now - lastCometTime_, 0.001, 0.05) : 0.016;
                    lastCometTime_ = now;
                    if (trackKey != lastCometTrackKey_) {
                        lastCometTrackKey_ = trackKey;
                        cometMotion_.Reset(progress);
                    } else if (isDraggingThisBar) {
                        cometMotion_.Reset(progress);
                    } else {
                        cometMotion_.Step(progress, dtComet);
                    }
                    cometSpeed_.Step(cometMotion_.velocity, dtComet);
                    const float smoothProg = static_cast<float>(cometMotion_.value);
                    const float barHalf = isDraggingThisBar ? 3.5f : 2.6f;
                    const D2D1_RECT_F trackRect = D2D1::RectF(barLeft, scrubberY - barHalf, barRight, scrubberY + barHalf);
                    if (raisedStrongBrush_) {
                        target_->FillRoundedRectangle(D2D1::RoundedRect(trackRect, barHalf, barHalf), raisedStrongBrush_.Get());
                    }
                    const float span = (barRight - barLeft) * Clamp(smoothProg, 0.0f, 1.0f);
                    const float headX = barLeft + span;
                    lastCometHeadX_ = headX;
                    lastCometHeadY_ = scrubberY;
                    const D2D1_COLOR_F accent = (currentAccent_.a > 0.0f) ? currentAccent_ : D2D1::ColorF(0x4cc9f0);
                    if (span > 1.0f) {
                        const D2D1_RECT_F fillRect = D2D1::RectF(barLeft, scrubberY - barHalf, headX, scrubberY + barHalf);
                        const D2D1_GRADIENT_STOP cStops[3] = {
                            {0.0f, WithAlpha(accent, 0.55f)},
                            {0.72f, WithAlpha(MixColor(accent, D2D1::ColorF(1, 1, 1, 1), 0.35f), 0.95f)},
                            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f)},
                        };
                        ComPtr<ID2D1GradientStopCollection> sc;
                        ComPtr<ID2D1LinearGradientBrush> lb;
                        if (SUCCEEDED(target_->CreateGradientStopCollection(cStops, 3, &sc)) && sc &&
                            SUCCEEDED(target_->CreateLinearGradientBrush(
                                D2D1::LinearGradientBrushProperties(D2D1::Point2F(barLeft, scrubberY), D2D1::Point2F(headX, scrubberY)),
                                sc.Get(), &lb)) && lb) {
                            target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, barHalf, barHalf), lb.Get());
                        }
                        if (state.media.playing && span > 14.0f) {
                            const float wakeLen = std::min(span, 64.0f);
                            const float wakeStart = headX - wakeLen;
                            for (int strand = 0; strand < 3; ++strand) {
                                const float phase = static_cast<float>(now * 4.8) + static_cast<float>(strand) * 2.0943951f;
                                ComPtr<ID2D1PathGeometry> helix;
                                ComPtr<ID2D1GeometrySink> hs;
                                if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&helix)) && helix &&
                                    SUCCEEDED(helix->Open(&hs)) && hs) {
                                    constexpr int kSegs = 14;
                                    for (int s = 0; s <= kSegs; ++s) {
                                        const float u = static_cast<float>(s) / static_cast<float>(kSegs);
                                        const float x = wakeStart + wakeLen * u;
                                        const float y = scrubberY + std::sin(phase + u * 6.2831853f) * (barHalf * 0.95f) * u;
                                        if (s == 0) hs->BeginFigure(D2D1::Point2F(x, y), D2D1_FIGURE_BEGIN_HOLLOW);
                                        else hs->AddLine(D2D1::Point2F(x, y));
                                    }
                                    hs->EndFigure(D2D1_FIGURE_END_OPEN);
                                    if (SUCCEEDED(hs->Close())) {
                                        const float depthAlpha = 0.25f + 0.35f * (0.5f + 0.5f * std::cos(phase));
                                        if (ID2D1SolidColorBrush* fb = AcquireBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, depthAlpha))) {
                                            target_->DrawGeometry(helix.Get(), fb, 0.9f);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    const float haloR = (isDraggingThisBar ? 16.0f : 11.5f) * static_cast<float>(cometSpeed_.aperture);
                    const D2D1_GRADIENT_STOP hStops[2] = {
                        {0.0f, WithAlpha(MixColor(accent, D2D1::ColorF(1, 1, 1, 1), 0.55f), 0.72f)},
                        {1.0f, WithAlpha(accent, 0.0f)},
                    };
                    ComPtr<ID2D1GradientStopCollection> hsc;
                    ComPtr<ID2D1RadialGradientBrush> hrb;
                    if (SUCCEEDED(target_->CreateGradientStopCollection(hStops, 2, &hsc)) && hsc &&
                        SUCCEEDED(target_->CreateRadialGradientBrush(
                            D2D1::RadialGradientBrushProperties(D2D1::Point2F(headX, scrubberY), D2D1::Point2F(0, 0), haloR, haloR),
                            hsc.Get(), &hrb)) && hrb) {
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(headX, scrubberY), haloR, haloR), hrb.Get());
                    }
                    const float coreR = isDraggingThisBar ? 5.2f : 3.6f;
                    if (ID2D1SolidColorBrush* core = AcquireBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f))) {
                        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(headX, scrubberY), coreR, coreR), core);
                    }
                }

                EndSwapGroup(timelineGrouped);


                const float cy = rect.top + MediaLayout::kControlsY;
                const float cx = (rect.left + rect.right) * 0.5f;
                if (lastCometHeadX_ > 0.0f) {
                    const D2D1_POINT_2F ctrlPts[3] = {
                        D2D1::Point2F(cx - MediaLayout::kControlSpacing, cy),
                        D2D1::Point2F(cx, cy),
                        D2D1::Point2F(cx + MediaLayout::kControlSpacing, cy),
                    };
                    const D2D1_COLOR_F incColor = (currentAccent_.a > 0.0f) ? currentAccent_ : D2D1::ColorF(0x4cc9f0);
                    for (const D2D1_POINT_2F& pt : ctrlPts) {
                        const float dist = std::hypot(pt.x - lastCometHeadX_, pt.y - lastCometHeadY_);
                        const float intensity = Clamp(1.0f - dist / 140.0f, 0.0f, 1.0f);
                        if (intensity > 0.05f) {
                            const D2D1_GRADIENT_STOP iStops[2] = {
                                {0.0f, WithAlpha(MixColor(incColor, D2D1::ColorF(1, 1, 1, 1), 0.45f), 0.24f * intensity)},
                                {1.0f, WithAlpha(incColor, 0.0f)},
                            };
                            ComPtr<ID2D1GradientStopCollection> isc;
                            ComPtr<ID2D1RadialGradientBrush> irb;
                            if (SUCCEEDED(target_->CreateGradientStopCollection(iStops, 2, &isc)) && isc &&
                                SUCCEEDED(target_->CreateRadialGradientBrush(
                                    D2D1::RadialGradientBrushProperties(pt, D2D1::Point2F(0, 0), 26.0f, 26.0f),
                                    isc.Get(), &irb)) && irb) {
                                target_->FillEllipse(D2D1::Ellipse(pt, 26.0f, 26.0f), irb.Get());
                            }
                        }
                    }
                }
                DrawMediaControls(state.media.playing,
                                  D2D1::Point2F(cx - MediaLayout::kControlSpacing, cy),
                                  D2D1::Point2F(cx, cy),
                                  D2D1::Point2F(cx + MediaLayout::kControlSpacing, cy),
                                  now);
                DrawSourceDock(state, rect, now);
                if (settings.mediaTabLyrics) {
                    DrawImmersiveLyricsButton(rect, immersiveMix);
                }
                if (state.veluna.connected && immersiveMix < 0.5f &&
                    (rect.bottom - rect.top) >= MediaLayout::kExpandedHeight + 18.0f) {
                    DrawVelunaBarAndQueue(state, rect);
                }
                target_->SetTransform(playerZoneOldTransform);
                if (sideLyricsExtra > 1.0f) {
                    DrawMediaSideLyrics(state,
                                        D2D1::RectF(rect.right, fullIslandRect.top,
                                                    fullIslandRect.right, fullIslandRect.bottom),
                                        settings, now);
                }
            } else if (activeTabId == 1) {
                SYSTEMTIME local = {}; GetLocalTime(&local);
                DrawCalendarDashboard(state, rect, settings, now, 1.0f, local);
            } else if (activeTabId == 2) {
                bool hasWeather = state.weather.hasData && (now - state.weather.lastUpdated < 3600.0);
                std::wstring wIcon = L"🌡️"; std::wstring wText = Loc(L"Loading...");
                if (hasWeather) {
                    wText = state.weather.weatherDesc;
                    GetWeatherIconAndText(state.weather.weatherCode, wIcon, wText);
                }
                DrawWeatherDashboard(state, rect, settings, now, 1.0f, hasWeather, wIcon, wText);
            } else if (activeTabId == 3) {
                DrawHardwareMonitorDashboard(state, rect, settings, 1.0f);
            } else if (activeTabId == 4) {
                DrawFileTrayDashboard(state, rect, settings, 1.0f);
            } else if (activeTabId == 5) {


                const float lyricsW = MediaLayout::kExpandedWidth * hoverScale_;
                const float lyricsH = MediaLayout::kExpandedHeight * hoverScale_;
                const float lyricsCx = (rect.left + rect.right) * 0.5f;
                DrawLyricsDashboard(state,
                                    D2D1::RectF(lyricsCx - lyricsW * 0.5f, rect.top,
                                                lyricsCx + lyricsW * 0.5f, rect.top + lyricsH),
                                    settings, 1.0f);
            }
            };

            DrawTabTransition(0, tabIdx, activeTabs, rect, now, drawTabContent);
            DrawTabPagination(rect, maxTabs);

            target_->PopLayer();
        }


        if (collapsedAlpha > 0.01f && mask && layer && !g_trayDragOver.load(std::memory_order_relaxed)) {
            g_idleTab = 0;
            ResetTabTransition();
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), collapsedAlpha, nullptr, D2D1_LAYER_OPTIONS_NONE), layer);;

            const float cy = (rect.top + rect.bottom) * 0.5f;


            MediaPillMetrics pillMetrics;
            if (settings.mediaPillClock && idleTextFormat_) {
                pillMetrics = MeasureMediaPill(state, settings);
            }
            const float clockSection = pillMetrics.sectionWidth;


            const D2D1_RECT_F artRect = collapsedArtRect;

            float shiftX = 0.0f;
            if (state.system.micActive || state.system.cameraActive) {
                shiftX = 22.0f;
            }

            D2D1_RECT_F waveRect = D2D1::RectF(rect.right - 42.0f - shiftX, cy - 10.0f,
                                               rect.right - 14.0f - shiftX, cy + 10.0f);
            if (state.media.playing) {
                DrawSpectrum(state, waveRect, settings, now);
            } else {
                const float gap = 2.5f;
                const float availableW = waveRect.right - waveRect.left;
                const int count = std::max(1, static_cast<int>((availableW + gap) / (2.0f + gap)));
                const float barWidth = (availableW - gap * (count - 1)) / count;
                mutedBrush_->SetOpacity(0.5f);
                for (int i = 0; i < count; ++i) {
                    const float dotX = waveRect.left + i * (barWidth + gap) + barWidth * 0.5f;
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, cy), 1.2f, 1.2f), mutedBrush_.Get());
                }
            }


            if (CollapsedLyricsActive(state, settings)) {
                const float lyricsAlpha =
                    SmoothStep01(((rect.right - rect.left) - 175.0f) / 60.0f);
                if (lyricsAlpha > 0.01f) {
                    const float textLeft = artRect.right + 10.0f;
                    const float textRight = waveRect.left - 10.0f;
                    DrawCollapsedLyrics(state,
                                        D2D1::RectF(textLeft, rect.top + 4.0f, textRight, rect.bottom - 4.0f),
                                        now, lyricsAlpha);
                }
            }


            if (clockSection > 0.0f) {
                SYSTEMTIME local = {};
                GetLocalTime(&local);
                const std::wstring clockText = FormatIslandTime(local, settings.clockFollowSystem,
                                                                settings.use24HourClock,
                                                                settings.showSeconds);
                const float clockLeft = rect.left + MediaPillLayout::kClockPadLeft;
                textBrush_->SetOpacity(0.96f);
                target_->DrawTextW(clockText.c_str(), static_cast<UINT32>(clockText.size()),
                                   idleTextFormat_.Get(),
                                   D2D1::RectF(clockLeft, rect.top, clockLeft + pillMetrics.clockWidth, rect.bottom),
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                textBrush_->SetOpacity(1.0f);

                ComPtr<ID2D1SolidColorBrush> divider;
                target_->CreateSolidColorBrush(
                    WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_), &divider);
                if (divider) {
                    const float divX = clockLeft + pillMetrics.clockWidth + MediaPillLayout::kSlotGap;
                    const float divW = MediaPillLayout::kDividerWidth;
                    target_->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(divX, rect.top + MediaPillLayout::kDividerInsetY,
                                                      divX + divW, rect.bottom - MediaPillLayout::kDividerInsetY),
                                          divW * 0.5f, divW * 0.5f),
                        divider.Get());
                }
            }

            target_->PopLayer();
        }


        {
            const bool trayDrag = g_trayDragOver.load(std::memory_order_relaxed);
            const bool onMediaTab = NormalizedTabIndex(settings) == MediaTabIndex(settings);
            const float targetAlpha = trayDrag ? 0.0f : (onMediaTab ? 1.0f : collapsedAlpha);

            const bool recent = artOuterLast_ >= 0.0 && (now - artOuterLast_) < 0.25;
            const float dtArt = recent ? Clamp(static_cast<float>(now - artOuterLast_), 0.001f, 0.05f) : 0.016f;
            artOuterLast_ = now;


            if (!recent || artMorph >= 1.0f || !onMediaTab) {
                artOuterAlpha_ = targetAlpha;
            } else {
                artOuterAlpha_ += (targetAlpha - artOuterAlpha_) * (1.0f - std::exp(-dtArt / 0.06f));
            }


            float hideS = 1.0f;
            if (islandHiding_) {
                const float needW = pillClockSection + kCollapsedArtPad * 2.0f + kCollapsedArtSize;
                const float curW = rect.right - rect.left;
                hideS = SmoothStep01(std::min(height / kCollapsedPillHeight, curW / needW));
            }


            const D2D1_RECT_F artBaseRect = onMediaTab ? morphArtRect : collapsedArtRect;
            const float artBaseRadius = onMediaTab ? morphArtRadius : kCollapsedArtSize * 0.5f;

            D2D1_RECT_F artDrawRect = artBaseRect;
            float artDrawRadius = artBaseRadius;
            if (hideS < 1.0f) {
                const float pcx = (rect.left + rect.right) * 0.5f;
                const float pcy = (rect.top + rect.bottom) * 0.5f;
                const float acx = (artBaseRect.left + artBaseRect.right) * 0.5f;
                const float acy = (artBaseRect.top + artBaseRect.bottom) * 0.5f;
                const float ncx = pcx + (acx - pcx) * hideS;
                const float ncy = pcy + (acy - pcy) * hideS;
                const float hw = (artBaseRect.right - artBaseRect.left) * 0.5f * hideS;
                const float hh = (artBaseRect.bottom - artBaseRect.top) * 0.5f * hideS;
                artDrawRect = D2D1::RectF(ncx - hw, ncy - hh, ncx + hw, ncy + hh);
                artDrawRadius = artBaseRadius * hideS;
            }
            const float artAlphaEff = artOuterAlpha_ * hideS;

            if (artMorph < 1.0f && artAlphaEff > 0.01f) {
                ID2D1Layer* artLayer = (artAlphaEff < 0.99f) ? AcquireLayer() : nullptr;
                if (artLayer) {
                    target_->PushLayer(
                        D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                              D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(),
                                              Clamp(artAlphaEff, 0.0f, 1.0f), nullptr,
                                              D2D1_LAYER_OPTIONS_NONE),
                        artLayer);
                }
                D2D1_MATRIX_3X2_F discOldXf;
                bool discRotated = false;
                if (settings.pillCoverAnim && artMorph < 0.6f) {
                    const uint64_t discKey = state.media.artGeneration ^ std::hash<std::wstring>{}(state.media.title);
                    const double dtDisc = (lastDiscTime_ > 0.0) ? std::clamp(now - lastDiscTime_, 0.001, 0.05) : 0.016;
                    lastDiscTime_ = now;
                    if (lastDiscTrackKey_ != 0 && discKey != lastDiscTrackKey_) {
                        discMotion_.Prepare(true, 1);
                    }
                    lastDiscTrackKey_ = discKey;
                    discMotion_.Target(state.media.playing);
                    discMotion_.Step(dtDisc);
                    const float deg = static_cast<float>(std::fmod(discMotion_.angle, 360.0)) * (1.0f - artMorph);
                    if (std::fabs(deg) > 0.05f) {
                        target_->GetTransform(&discOldXf);
                        const D2D1_POINT_2F ac = D2D1::Point2F((artDrawRect.left + artDrawRect.right) * 0.5f,
                                                               (artDrawRect.top + artDrawRect.bottom) * 0.5f);
                        target_->SetTransform(D2D1::Matrix3x2F::Rotation(deg, ac) * discOldXf);
                        discRotated = true;
                    }
                }
                DrawAlbumArtDrop(state.media, artDrawRect, now, artDrawRadius);
                if (discRotated) {
                    target_->SetTransform(discOldXf);
                }
                if (artLayer) {
                    target_->PopLayer();
                }
            }
        }
    }


    float UpdateImmersiveMix(const Settings& settings, float height, double now) {

        if (!settings.mediaTabLyrics) {
            if (g_immersiveLyrics.load(std::memory_order_relaxed)) {
                g_immersiveLyrics.store(false, std::memory_order_relaxed);
            }
            immersiveMixLin_ = 0.0f;
            immersiveMixLast_ = -1.0;
            return 0.0f;
        }

        const float target = g_immersiveLyrics.load(std::memory_order_relaxed) ? 1.0f : 0.0f;


        if (height < 52.0f) {
            immersiveMixLin_ = target;
            immersiveMixLast_ = -1.0;
            return SmoothStep01(target);
        }

        const bool fresh = immersiveMixLast_ >= 0.0 && (now - immersiveMixLast_) < 0.25;
        if (!fresh) {
            immersiveMixLin_ = target;
        } else {
            const float dt = Clamp(static_cast<float>(now - immersiveMixLast_), 0.001f, 0.05f);
            const float step = dt / static_cast<float>(ImmersiveLayout::kFadeSec);
            if (target > immersiveMixLin_) {
                immersiveMixLin_ = std::min(target, immersiveMixLin_ + step);
            } else {
                immersiveMixLin_ = std::max(target, immersiveMixLin_ - step);
            }
            if (immersiveMixLin_ != target) {
                g_layoutDirty = true;
            }
        }
        immersiveMixLast_ = now;
        return SmoothStep01(immersiveMixLin_);
    }

    bool BeginImmersiveFade(float alpha) {
        if (alpha >= 0.999f) return false;
        ID2D1Layer* layer = AcquireLayer();
        if (!layer) return false;
        target_->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                  D2D1::IdentityMatrix(), Clamp(alpha, 0.0f, 1.0f),
                                                  nullptr, D2D1_LAYER_OPTIONS_NONE),
                           layer);
        return true;
    }

    void EndImmersiveFade(bool began) {
        if (began) target_->PopLayer();
    }


    void DrawImmersiveLyricsButton(D2D1_RECT_F rect, float mix) {
        if (!EnsureRoundJoinStyle()) return;
        const float r = ImmersiveLayout::kBtnRadius;
        const D2D1_POINT_2F c = D2D1::Point2F(rect.right - ImmersiveLayout::kBtnInsetRight - r,
                                              rect.top + MediaLayout::kControlsY);
        const bool hovered = g_hoveredLyricsBtn.load(std::memory_order_relaxed);

        const D2D1_COLOR_F restBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, hovered ? 0.09f : 0.040f);
        const D2D1_COLOR_F onBg = D2D1::ColorF(currentAccent_.r, currentAccent_.g, currentAccent_.b,
                                               hovered ? 0.32f : 0.24f);
        if (ID2D1SolidColorBrush* bg = AcquireBrush(MixColor(restBg, onBg, mix))) {
            target_->FillEllipse(D2D1::Ellipse(c, r, r), bg);
        }

        const float restOpacity = hovered ? 0.92f : 0.62f;
        const float opacity = Clamp(restOpacity + (1.0f - restOpacity) * mix, 0.0f, 1.0f);
        const float sw = 1.4f;
        ID2D1StrokeStyle* st = roundJoinStyle_.Get();
        const D2D1_RECT_F body = D2D1::RectF(c.x - 7.0f, c.y - 7.2f, c.x + 7.0f, c.y + 3.8f);
        const D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(body, 3.0f, 3.0f);

        if (mix > 0.01f) {
            accentBrush_->SetOpacity(0.30f * mix);
            target_->FillRoundedRectangle(rr, accentBrush_.Get());
        }
        accentBrush_->SetOpacity(opacity);
        target_->DrawRoundedRectangle(rr, accentBrush_.Get(), sw, st);

        target_->DrawLine(D2D1::Point2F(c.x - 4.5f, body.bottom), D2D1::Point2F(c.x - 4.5f, c.y + 7.2f),
                          accentBrush_.Get(), sw, st);
        target_->DrawLine(D2D1::Point2F(c.x - 4.5f, c.y + 7.2f), D2D1::Point2F(c.x - 0.8f, body.bottom),
                          accentBrush_.Get(), sw, st);

        target_->DrawLine(D2D1::Point2F(c.x - 3.8f, c.y - 3.4f), D2D1::Point2F(c.x + 3.8f, c.y - 3.4f),
                          accentBrush_.Get(), 1.2f, st);
        target_->DrawLine(D2D1::Point2F(c.x - 3.8f, c.y - 0.2f), D2D1::Point2F(c.x + 1.4f, c.y - 0.2f),
                          accentBrush_.Get(), 1.2f, st);
        accentBrush_->SetOpacity(1.0f);
    }

    void EnsureImmersiveFormat(const Settings& settings) {
        const float ts = Clamp(settings.textScale, 0.7f, 1.6f);
        if (immFormat_ && std::fabs(immFmtScale_ - ts) < 0.001f && immFmtFamily_ == settings.fontFamily) {
            return;
        }
        immFormat_.Reset();
        immCache_.clear();
        const wchar_t* family =
            settings.fontFamily.empty() ? L"Segoe UI Variable Display" : settings.fontFamily.c_str();
        HRESULT hr = dwriteFactory_->CreateTextFormat(
            family, nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, 15.0f * ts, L"", &immFormat_);
        if (FAILED(hr) || !immFormat_) {
            immFormat_.Reset();
            dwriteFactory_->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 15.0f * ts, L"", &immFormat_);
        }
        if (immFormat_) {
            immFormat_->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            immFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
        immFmtScale_ = ts;
        immFmtFamily_ = settings.fontFamily;
    }

    void DrawImmersiveLyricsView(const SharedState& state, D2D1_RECT_F rect, const Settings& settings,
                                 double now, float mix) {
        if (mix <= 0.003f || !textFormat_ || !smallTextFormat_ || !dwriteFactory_) {
            return;
        }

        const float width = rect.right - rect.left;
        const float cx = (rect.left + rect.right) * 0.5f;
        const float zoneTop = rect.top + ImmersiveLayout::kLyricsTop;
        const float zoneBottom = rect.top + ImmersiveLayout::kLyricsBottom;
        const float cy = (zoneTop + zoneBottom) * 0.5f;
        const float availW = width - ImmersiveLayout::kPadX * 2.0f;

        const bool fresh = immLastDrawn_ >= 0.0 && (now - immLastDrawn_) < 0.25;
        const float dt = fresh ? Clamp(static_cast<float>(now - immLastDrawn_), 0.001f, 0.05f) : 0.016f;
        immLastDrawn_ = now;
        g_lastLyricsViewTime.store(now, std::memory_order_relaxed);

        ID2D1Layer* fadeLayer = AcquireLayer();
        if (fadeLayer) {
            target_->PushLayer(D2D1::LayerParameters(rect, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), Clamp(mix, 0.0f, 1.0f),
                                                      nullptr, D2D1_LAYER_OPTIONS_NONE),
                               fadeLayer);
        }


        {
            float level = 0.0f;
            if (state.media.playing) {
                const size_t n = state.waveform.size();
                level = Clamp(state.waveform[(state.waveformWrite + n - 1) % n], 0.0f, 1.0f);
            }
            immGlow_ += (level - immGlow_) * (1.0f - std::exp(-dt / 0.12f));

            const D2D1_COLOR_F a = material_.accent;
            const D2D1_GRADIENT_STOP stops[2] = {
                {0.0f, D2D1::ColorF(a.r, a.g, a.b, 1.0f)},
                {1.0f, D2D1::ColorF(a.r, a.g, a.b, 0.0f)},
            };
            const D2D1_POINT_2F gc = D2D1::Point2F(cx, cy + 6.0f);
            const float rx = width * 0.46f;
            const float ry = 66.0f;
            if (ID2D1RadialGradientBrush* glow = UseRadialGradient(bloomGrad_, stops, 2, gc, rx, ry)) {
                const float strength = (0.10f + 0.10f * immGlow_) * Clamp(settings.accentBloom, 0.0f, 2.0f);
                glow->SetOpacity(Clamp(strength, 0.0f, 0.8f) * settingsOpacity_);
                target_->FillEllipse(D2D1::Ellipse(gc, rx, ry), glow);
            }
        }


        {
            const float textLeft = rect.left + ImmersiveLayout::kHeaderTextLeft;
            const float textRight = rect.right - ImmersiveLayout::kHeaderRightPad;
            const float midY = rect.top + ImmersiveLayout::kArtTop + ImmersiveLayout::kArtSize * 0.5f;
            std::wstring head = state.media.title.empty() ? std::wstring(Loc(L"Unknown")) : state.media.title;
            if (!state.media.artist.empty()) {
                head += L"  \u00b7  " + state.media.artist;
            }
            textBrush_->SetOpacity(0.70f);
            DrawMarqueeText(head, D2D1::RectF(textLeft, midY - 8.0f, textRight, midY + 8.0f),
                            smallTextFormat_.Get(), textBrush_.Get(), now, 30.0f,
                            marqueeImmersiveCache_);
        }


        target_->PushAxisAlignedClip(D2D1::RectF(rect.left + 18.0f, zoneTop, rect.right - 18.0f, zoneBottom),
                                     D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        const auto& lines = state.lyrics.lines;
        const bool usable =
            state.lyrics.hasData && state.lyrics.synced && !lines.empty() &&
            state.lyrics.matchedTitle == state.media.title &&
            state.lyrics.matchedArtist == state.media.artist;

        if (!usable) {
            immCache_.clear();
            immTrackKey_.clear();
            const wchar_t* msg = state.lyrics.fetching ? Loc(L"Fetching lyrics...")
                                 : (state.lyrics.hasData ? Loc(L"No synced lyrics")
                                                         : Loc(L"No lyrics found"));
            const float opacity = state.lyrics.fetching
                ? 0.50f + 0.25f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 0.6))
                : 0.60f;
            DWRITE_TEXT_METRICS tm{};
            if (auto layout = MakeLineLayout(msg, textFormat_.Get(), availW, &tm, true)) {
                mutedBrush_->SetOpacity(opacity);
                target_->DrawTextLayout(D2D1::Point2F(cx - tm.width * 0.5f, cy - tm.height * 0.5f),
                                        layout.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        } else {
            EnsureImmersiveFormat(settings);


            double posSec = state.media.positionTicks / 10000000.0;
            if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                posSec += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
            }
            if (state.media.playing) {
                posSec += LyricsLookaheadSec();
            }
            const int64_t posMs = std::max<int64_t>(0, static_cast<int64_t>(posSec * 1000.0));

            int lo = 0;
            int hi = static_cast<int>(lines.size());
            while (lo < hi) {
                const int mid = (lo + hi) / 2;
                if (lines[mid].timeMs <= posMs) lo = mid + 1; else hi = mid;
            }
            const int idx = lo - 1;


            const std::wstring trackKey = state.lyrics.matchedArtist + L"|" + state.lyrics.matchedTitle;
            if (!fresh || trackKey != immTrackKey_) {
                immTrackKey_ = trackKey;
                immCache_.clear();
                immScroll_ = static_cast<float>(idx);
                immVel_ = 0.0f;
            }
            const float target = static_cast<float>(idx);
            if (std::fabs(immScroll_ - target) > 8.0f) {
                immScroll_ = target;
                immVel_ = 0.0f;
            }
            float remaining = dt;
            while (remaining > 0.0f) {
                const float h = std::min(remaining, 0.004f);
                immVel_ += (-ImmersiveLayout::kSpringStiffness * (immScroll_ - target) -
                            ImmersiveLayout::kSpringDamping * immVel_) * h;
                immScroll_ += immVel_ * h;
                remaining -= h;
            }
            if (std::fabs(immScroll_ - target) < 0.0015f && std::fabs(immVel_) < 0.01f) {
                immScroll_ = target;
                immVel_ = 0.0f;
            }

            auto lineFor = [&](int i) -> CollapsedLyricLine& {
                auto it = immCache_.find(i);
                if (it == immCache_.end()) {
                    if (immCache_.size() > 16) immCache_.clear();
                    CollapsedLyricLine built;
                    const std::wstring text =
                        (i >= 0 && i < static_cast<int>(lines.size()) && !lines[i].text.empty())
                            ? lines[i].text : std::wstring(L"\u266A");
                    BuildCollapsedLyricLine(built, text, immFormat_.Get());
                    it = immCache_.emplace(i, std::move(built)).first;
                }
                return it->second;
            };

            const float neighbour = settings.lyricsNeighborLinesVisible ? 0.62f : 0.40f;
            auto alphaFor = [&](float ad) {
                if (ad <= 1.0f) return 1.0f + (neighbour - 1.0f) * SmoothStep01(ad);


                return neighbour * (1.0f - SmoothStep01((ad - 1.0f) / 0.45f));
            };
            auto offsetFor = [&](float d) {
                const float ad = std::fabs(d);
                const float y = ad <= 1.0f
                    ? ImmersiveLayout::kLinePitch * ad
                    : ImmersiveLayout::kLinePitch + ImmersiveLayout::kOuterPitch * (ad - 1.0f);
                return d < 0.0f ? -y : y;
            };

            const D2D1_COLOR_F tc = textBrush_->GetColor();
            const D2D1_GRADIENT_STOP wipeStops[2] = {
                {0.0f, D2D1::ColorF(tc.r, tc.g, tc.b, 1.0f)},
                {1.0f, D2D1::ColorF(tc.r, tc.g, tc.b, 0.0f)},
            };

            D2D1_MATRIX_3X2_F oldTransform;
            target_->GetTransform(&oldTransform);

            const int first = static_cast<int>(std::floor(immScroll_)) - 3;
            for (int i = first; i <= first + 7; ++i) {
                if (i < -1 || i >= static_cast<int>(lines.size())) continue;
                const float d = static_cast<float>(i) - immScroll_;
                const float ad = std::fabs(d);
                if (ad > 1.6f) continue;
                const float alpha = alphaFor(ad);
                if (alpha <= 0.01f) continue;

                CollapsedLyricLine& L = lineFor(i);
                if (!L.layout || L.width <= 0.0f) continue;

                const float focus = 1.0f - SmoothStep01(Clamp(ad, 0.0f, 1.0f));
                float s = 0.80f + 0.28f * focus;
                if (L.width * s > availW) {
                    s = std::max(availW / L.width, s * 0.62f);
                }
                const float yc = cy + offsetFor(d);
                const D2D1_POINT_2F origin = D2D1::Point2F(cx - L.width * 0.5f, yc - L.height * 0.5f);

                target_->SetTransform(D2D1::Matrix3x2F::Scale(s, s, D2D1::Point2F(cx, yc)) * oldTransform);

                if (settings.karaokeLyrics && i == idx && idx >= 0) {

                    mutedBrush_->SetOpacity(alpha * (0.62f + 0.38f * (1.0f - focus)));
                    target_->DrawTextLayout(origin, L.layout.Get(), mutedBrush_.Get(),
                                            D2D1_DRAW_TEXT_OPTIONS_NONE);

                    int64_t startMs = lines[i].timeMs;
                    int64_t endMs = startMs + 4000;
                    if (i + 1 < static_cast<int>(lines.size())) {
                        endMs = lines[i + 1].timeMs;
                    } else if (state.media.endTicks > 0) {
                        endMs = state.media.endTicks / 10000;
                    }
                    const int64_t span = endMs - startMs;
                    const float p = span > 0
                        ? Clamp(static_cast<float>(posMs - startMs) / static_cast<float>(span), 0.0f, 1.0f)
                        : 1.0f;
                    const float wipeX = origin.x - 8.0f + (L.width + 16.0f) * p;
                    if (focus > 0.01f) {
                        if (ID2D1LinearGradientBrush* wipe = UseLinearGradient(
                                immKaraokeGrad_, wipeStops, 2,
                                D2D1::Point2F(wipeX - 8.0f, yc), D2D1::Point2F(wipeX + 8.0f, yc))) {
                            wipe->SetOpacity(alpha * focus);
                            target_->DrawTextLayout(origin, L.layout.Get(), wipe,
                                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
                        }
                    }
                } else {
                    if (focus < 0.999f) {
                        mutedBrush_->SetOpacity(alpha * (1.0f - focus));
                        target_->DrawTextLayout(origin, L.layout.Get(), mutedBrush_.Get(),
                                                D2D1_DRAW_TEXT_OPTIONS_NONE);
                    }
                    if (focus > 0.001f) {
                        textBrush_->SetOpacity(alpha * focus);
                        target_->DrawTextLayout(origin, L.layout.Get(), textBrush_.Get(),
                                                D2D1_DRAW_TEXT_OPTIONS_NONE);
                    }
                }
            }
            target_->SetTransform(oldTransform);
        }

        target_->PopAxisAlignedClip();
        if (fadeLayer) {
            target_->PopLayer();
        }
        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    void BuildSideLyricLine(CollapsedLyricLine& out, const std::wstring& text, float width,
                            float maxHeight, const Settings& settings) {
        out.text = text;
        out.layout.Reset();
        out.width = 0.0f;
        out.height = 0.0f;
        out.isTitle = false;
        if (!dwriteFactory_ || text.empty()) {
            return;
        }

        const wchar_t* family =
            settings.fontFamily.empty() ? L"Segoe UI Variable Display" : settings.fontFamily.c_str();
        const float ts = Clamp(settings.textScale, 0.7f, 1.6f);
        const float minSize = 10.0f * ts;
        float size = 16.0f * ts;

        for (int attempt = 0; attempt < 8; ++attempt) {
            ComPtr<IDWriteTextFormat> fmt;
            HRESULT hr = dwriteFactory_->CreateTextFormat(
                family, nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, size, L"", &fmt);
            if (FAILED(hr) || !fmt) {
                fmt.Reset();
                hr = dwriteFactory_->CreateTextFormat(
                    L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL, size, L"", &fmt);
                if (FAILED(hr) || !fmt) {
                    return;
                }
            }
            fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
            fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

            ComPtr<IDWriteTextLayout> layout;
            if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                        fmt.Get(), width, 4096.0f, &layout)) ||
                !layout) {
                return;
            }
            DWRITE_TEXT_METRICS tm{};
            layout->GetMetrics(&tm);
            out.layout = layout;
            out.width = tm.width;
            out.height = tm.height;

            if (tm.height <= maxHeight || size <= minSize) {
                break;
            }
            size = std::max(minSize, size - 1.5f * ts);
        }
    }


    void DrawMediaSideLyrics(const SharedState& state, D2D1_RECT_F area, const Settings& settings,
                             double now) {
        const float areaW = area.right - area.left;
        if (areaW < 8.0f || !textFormat_ || !smallTextFormat_ || !dwriteFactory_) {
            return;
        }


        const float reveal = SmoothStep01((areaW - 6.0f) / (MediaLayout::kSideLyricsWidth * 0.55f));
        if (reveal <= 0.01f) {
            return;
        }

        constexpr float kPadX = 18.0f;
        constexpr float kSlidePx = 12.0f;
        constexpr double kAnimSec = 0.30;
        const float textLeft = area.left + kPadX;
        const float textW = MediaLayout::kSideLyricsWidth - kPadX * 2.0f;

        const bool fresh = sideLyricLastDrawn_ >= 0.0 && (now - sideLyricLastDrawn_) < 0.25;
        sideLyricLastDrawn_ = now;

        ID2D1Layer* fadeLayer = AcquireLayer();
        if (fadeLayer) {
            target_->PushLayer(D2D1::LayerParameters(area, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), reveal, nullptr,
                                                      D2D1_LAYER_OPTIONS_NONE),
                               fadeLayer);
        } else {
            target_->PushAxisAlignedClip(area, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }


        if (ID2D1SolidColorBrush* divider =
                AcquireBrush(WithAlpha(material_.hairline, material_.hairline.a * settingsOpacity_))) {
            target_->FillRectangle(
                D2D1::RectF(area.left, area.top + 24.0f, area.left + 1.0f, area.bottom - 24.0f),
                divider);
        }

        const auto& lines = state.lyrics.lines;
        const bool usable =
            state.lyrics.hasData && state.lyrics.synced && !lines.empty() &&
            state.lyrics.matchedTitle == state.media.title &&
            state.lyrics.matchedArtist == state.media.artist;

        if (!usable) {
            sideLyricIdx_ = -2;
            sideLyricCur_ = CollapsedLyricLine{};
            sideLyricPrev_ = CollapsedLyricLine{};

            const wchar_t* msg =
                state.lyrics.fetching ? Loc(L"Fetching lyrics...") : Loc(L"No lyrics found");
            float opacity = 0.60f;
            if (state.lyrics.fetching) {
                opacity = 0.50f + 0.25f * std::sin(static_cast<float>(now * 2.0 * 3.14159265 * 0.6));
            }
            DWRITE_TEXT_METRICS tm{};
            if (auto layout = MakeLineLayout(msg, textFormat_.Get(), textW, &tm, true)) {
                mutedBrush_->SetOpacity(opacity);
                target_->DrawTextLayout(
                    D2D1::Point2F(textLeft, (area.top + area.bottom) * 0.5f - tm.height * 0.5f),
                    layout.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        } else {

            double posSec = state.media.positionTicks / 10000000.0;
            if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                posSec += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
            }
            if (state.media.playing) {
                posSec += LyricsLookaheadSec();
                            }
                            const int64_t posMs = std::max<int64_t>(0, static_cast<int64_t>(posSec * 1000.0));

            int lo = 0;
            int hi = static_cast<int>(lines.size());
            while (lo < hi) {
                const int mid = (lo + hi) / 2;
                if (lines[mid].timeMs <= posMs) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            const int idx = lo - 1;

            const float midTop = area.top + 46.0f;
            const float midH = std::max(20.0f, (area.bottom - 46.0f) - midTop);

            const bool styleChanged = std::fabs(sideLyricScale_ - settings.textScale) > 0.001f ||
                                      sideLyricFamily_ != settings.fontFamily;
            const bool trackChanged = state.media.title != sideLyricTitle_ ||
                                      state.media.artist != sideLyricArtist_;

            if (idx != sideLyricIdx_ || styleChanged || trackChanged || !sideLyricCur_.layout) {
                if (styleChanged || trackChanged || !fresh || sideLyricIdx_ == -2) {
                    sideLyricPrev_ = CollapsedLyricLine{};
                    sideLyricAnimStart_ = now - 10.0;
                } else {
                    sideLyricPrev_ = std::move(sideLyricCur_);
                    sideLyricAnimStart_ = now;
                }
                sideLyricIdx_ = idx;
                sideLyricTitle_ = state.media.title;
                sideLyricArtist_ = state.media.artist;
                sideLyricScale_ = settings.textScale;
                sideLyricFamily_ = settings.fontFamily;

                const std::wstring text = (idx >= 0 && !lines[idx].text.empty())
                                              ? lines[idx].text
                                              : std::wstring(L"\u266A");
                BuildSideLyricLine(sideLyricCur_, text, textW, midH, settings);
            }


            const float t = Clamp(static_cast<float>((now - sideLyricAnimStart_) / kAnimSec), 0.0f, 1.0f);
            if (t < 1.0f) {
                g_layoutDirty = true;
            }
            const float inv = 1.0f - t;
            const float e = 1.0f - inv * inv * inv;

            auto drawDim = [&](int lineIdx, float centerY) {
                if (lineIdx < 0 || lineIdx >= static_cast<int>(lines.size())) {
                    return;
                }
                const std::wstring& s = lines[lineIdx].text;
                if (s.empty()) {
                    return;
                }
                DWRITE_TEXT_METRICS tm{};
                if (auto layout = MakeLineLayout(s, smallTextFormat_.Get(), textW, &tm, true)) {
                    mutedBrush_->SetOpacity(0.50f * e);
                    target_->DrawTextLayout(D2D1::Point2F(textLeft, centerY - tm.height * 0.5f),
                                            layout.Get(), mutedBrush_.Get(),
                                            D2D1_DRAW_TEXT_OPTIONS_NONE);
                }
            };
            drawDim(idx - 1, area.top + 26.0f);
            drawDim(idx + 1, area.bottom - 26.0f);

            target_->PushAxisAlignedClip(
                D2D1::RectF(area.left, area.top + 40.0f, area.right, area.bottom - 40.0f),
                D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);


            if (t < 1.0f && sideLyricPrev_.layout) {
                const CollapsedLyricLine& p = sideLyricPrev_;
                const float y = midTop + std::max(0.0f, (midH - p.height) * 0.5f) - e * kSlidePx;
                textBrush_->SetOpacity(0.90f * (1.0f - Clamp(t * 1.6f, 0.0f, 1.0f)));
                target_->DrawTextLayout(D2D1::Point2F(textLeft, y), p.layout.Get(), textBrush_.Get(),
                                        D2D1_DRAW_TEXT_OPTIONS_NONE);
            }

            if (sideLyricCur_.layout) {
                const CollapsedLyricLine& c = sideLyricCur_;
                const float y = midTop + std::max(0.0f, (midH - c.height) * 0.5f) + (1.0f - e) * kSlidePx;
                textBrush_->SetOpacity(0.97f * e);
                target_->DrawTextLayout(D2D1::Point2F(textLeft, y), c.layout.Get(), textBrush_.Get(),
                                        D2D1_DRAW_TEXT_OPTIONS_NONE);
            }

            target_->PopAxisAlignedClip();
        }

        if (fadeLayer) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }


    void BuildCollapsedLyricLine(CollapsedLyricLine& out, const std::wstring& text,
                                 IDWriteTextFormat* fmt) {
        out.text = text;
        out.layout.Reset();
        out.width = 0.0f;
        out.height = 0.0f;
        if (SUCCEEDED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                       fmt, 4096.0f, 40.0f, &out.layout)) &&
            out.layout) {


            out.layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            out.layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            DWRITE_TEXT_METRICS tm{};
            out.layout->GetMetrics(&tm);
            out.width = tm.widthIncludingTrailingWhitespace;
            out.height = tm.height;
        }
    }


    void DrawCollapsedLyrics(const SharedState& state, D2D1_RECT_F area, double now, float alpha) {
        g_lastLyricsViewTime.store(now, std::memory_order_relaxed);
        IDWriteTextFormat* fmt = textFormat_.Get();
        if (!fmt || !dwriteFactory_ || alpha <= 0.01f) {
            return;
        }
        const float availW = area.right - area.left;
        if (availW < 40.0f) {
            return;
        }

        const auto& lines = state.lyrics.lines;


        const bool lyricsUsable =
            state.lyrics.hasData && state.lyrics.synced && !lines.empty() &&
            state.lyrics.matchedTitle == state.media.title &&
            state.lyrics.matchedArtist == state.media.artist;

        int idx = -1;
        int64_t posMs = 0;
        if (lyricsUsable) {

            double posSec = state.media.positionTicks / 10000000.0;
            if (state.media.playing && state.media.lastUpdatedTicks > 0) {
                posSec += (GetTickCount64() - state.media.lastUpdatedTicks) / 1000.0;
            }
            if (state.media.playing) {
                posSec += LyricsLookaheadSec();
                            }
                            posMs = std::max<int64_t>(0, static_cast<int64_t>(posSec * 1000.0));


            int lo = 0;
            int hi = static_cast<int>(lines.size());
            while (lo < hi) {
                const int mid = (lo + hi) / 2;
                if (lines[mid].timeMs <= posMs) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            idx = lo - 1;
        }


        constexpr int kTitleKey = -3;
        const bool showTitle = !lyricsUsable;
        const int showIdx = showTitle ? kTitleKey : idx;

        std::wstring fallback = state.media.title;
        if (fallback.empty()) fallback = state.media.sourceName;
        if (fallback.empty()) fallback = Loc(L"Media");


        const bool trackChanged = state.media.title != collapsedLyricTitle_ ||
                                  state.media.artist != collapsedLyricArtist_;
        const bool fallbackTextChanged = showTitle && collapsedLyricCur_.text != fallback;
        if (trackChanged || showIdx != collapsedLyricIdx_ || fallbackTextChanged) {
            if (trackChanged || collapsedLyricIdx_ == -2) {

                collapsedLyricPrev_ = CollapsedLyricLine{};
                collapsedLyricAnimStart_ = now - 10.0;
            } else {
                collapsedLyricPrev_ = std::move(collapsedLyricCur_);
                collapsedLyricAnimStart_ = now;
            }
            collapsedLyricTitle_ = state.media.title;
            collapsedLyricArtist_ = state.media.artist;
            collapsedLyricIdx_ = showIdx;

            const std::wstring text = showTitle
                ? fallback
                : ((idx >= 0 && !lines[idx].text.empty()) ? lines[idx].text
                                                          : std::wstring(L"\u266A"));
            BuildCollapsedLyricLine(collapsedLyricCur_, text, fmt);
            collapsedLyricCur_.isTitle = showTitle;
        }
        if (!collapsedLyricCur_.layout) {
            return;
        }


        constexpr double kAnimSec = 0.30;
        constexpr float kSlidePx = 13.0f;
        const float t = Clamp(static_cast<float>((now - collapsedLyricAnimStart_) / kAnimSec), 0.0f, 1.0f);
        const float inv = 1.0f - t;
        const float e = 1.0f - inv * inv * inv;

        const float cy = (area.top + area.bottom) * 0.5f;
        target_->PushAxisAlignedClip(area, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);


        if (t < 1.0f && collapsedLyricPrev_.layout) {
            const CollapsedLyricLine& p = collapsedLyricPrev_;
            float x = area.left;
            if (p.width <= availW) {
                x = area.left + (availW - p.width) * 0.5f;
            } else if (!p.isTitle) {
                x = area.left - (p.width - availW);
            }
            const float y = cy - p.height * 0.5f - e * kSlidePx;
            textBrush_->SetOpacity(alpha * (1.0f - Clamp(t * 1.6f, 0.0f, 1.0f)) * 0.9f);
            target_->DrawTextLayout(D2D1::Point2F(x, y), p.layout.Get(), textBrush_.Get(),
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
        }


        {
            const CollapsedLyricLine& c = collapsedLyricCur_;
            float x = area.left + (availW - c.width) * 0.5f;
            const float overflow = c.width - availW;
            float titleCycle = 0.0f;
            if (overflow > 0.0f) {
                if (c.isTitle) {

                    titleCycle = c.width + 38.0f;
                    x = area.left - std::fmod(static_cast<float>(now) * 30.0f, titleCycle);
                } else if (showIdx >= 0) {

                    const int64_t startMs = lines[showIdx].timeMs;
                    int64_t endMs = startMs + 4000;
                    if (showIdx + 1 < static_cast<int>(lines.size())) {
                        endMs = lines[showIdx + 1].timeMs;
                    } else if (state.media.endTicks > 0) {
                        endMs = state.media.endTicks / 10000;
                    }
                    const int64_t span = endMs - startMs;
                    const float prog = span > 0
                        ? Clamp(static_cast<float>(posMs - startMs) / static_cast<float>(span), 0.0f, 1.0f)
                        : 1.0f;
                    x = area.left - overflow * SmoothStep01((prog - 0.12f) / 0.70f);
                }
            }
            const float y = cy - c.height * 0.5f + (1.0f - e) * kSlidePx;
            textBrush_->SetOpacity(alpha * e * (c.isTitle ? 0.90f : 0.97f));
            target_->DrawTextLayout(D2D1::Point2F(x, y), c.layout.Get(), textBrush_.Get(),
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
            if (titleCycle > 0.0f) {
                target_->DrawTextLayout(D2D1::Point2F(x + titleCycle, y), c.layout.Get(),
                                        textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        }

        target_->PopAxisAlignedClip();
        textBrush_->SetOpacity(0.96f);
    }


    enum { kSwapNone = 0, kSwapOut, kSwapHold, kSwapIn };


    void UpdateSourceSwap(const SharedState& state, double now, float* alpha, float* dx) {
        *alpha = 1.0f;
        *dx = 0.0f;


        if (swapPhase_ != kSwapNone && swapLastUpdate_ >= 0.0 && now - swapLastUpdate_ > 0.5) {
            if (swapPhase_ == kSwapOut) RequestMediaSource(swapTarget_);
            swapPhase_ = kSwapNone;
        }
        swapLastUpdate_ = now;

        if (!expandedAnim_ && swapPhase_ != kSwapNone) {
            if (swapPhase_ == kSwapOut) RequestMediaSource(swapTarget_);
            swapPhase_ = kSwapNone;
        }


        const unsigned seq = g_switchSeq.load();
        if (seq != swapSeenSeq_ && swapPhase_ != kSwapIn) {
            swapSeenSeq_ = seq;
            {
                std::lock_guard lock(g_mediaSourceMutex);
                swapTarget_ = g_switchTarget;
            }
            swapDir_ = g_switchDir.load() >= 0 ? 1.0f : -1.0f;
            if (!expandedAnim_) {
                RequestMediaSource(swapTarget_);
            } else if (swapPhase_ == kSwapNone) {
                swapPhase_ = kSwapOut;
                swapStart_ = now;
            } else if (swapPhase_ == kSwapHold) {
                RequestMediaSource(swapTarget_);
                swapStart_ = now;
            }
        }

        switch (swapPhase_) {
            case kSwapOut: {
                const float t = Clamp(static_cast<float>((now - swapStart_) / MediaLayout::kSwitchOutSec), 0.0f, 1.0f);
                const float e = t * t;
                *alpha = 1.0f - e;
                *dx = -swapDir_ * MediaLayout::kSwitchShift * e;
                if (t >= 1.0f) {
                    RequestMediaSource(swapTarget_);
                    swapPhase_ = kSwapHold;
                    swapStart_ = now;
                    *alpha = 0.0f;
                }
                break;
            }
            case kSwapHold:
                *alpha = 0.0f;
                *dx = -swapDir_ * MediaLayout::kSwitchShift;
                if (state.media.sourceAppUserModelId == swapTarget_ ||
                    now - swapStart_ > MediaLayout::kSwitchHoldTimeoutSec) {
                    CancelMediaChangeAnims();
                    swapPhase_ = kSwapIn;
                    swapStart_ = now;
                }
                break;
            case kSwapIn: {
                const float t = Clamp(static_cast<float>((now - swapStart_) / MediaLayout::kSwitchInSec), 0.0f, 1.0f);
                const float inv = 1.0f - t;
                const float e = 1.0f - inv * inv * inv;
                *alpha = e;
                *dx = swapDir_ * MediaLayout::kSwitchShift * (1.0f - e);
                if (t >= 1.0f) {
                    swapPhase_ = kSwapNone;
                    *alpha = 1.0f;
                    *dx = 0.0f;
                }
                break;
            }
            default:
                break;
        }
        if (swapPhase_ != kSwapNone) g_layoutDirty = true;
    }


    void CancelMediaChangeAnims() {
        titleAnimActive_ = false;
        titleOld_.clear();
        titleNew_.clear();
        titleLastDrawn_ = -1.0;
        artFlipStart_ = -1.0;
        artFlipOld_.Reset();
        artFlipLastDrawn_ = -1.0;
        swapArtist_.start = -1.0;
        swapArtist_.lastDrawn = -1.0;
        swapAlbum_.start = -1.0;
        swapAlbum_.lastDrawn = -1.0;
        specStart_ = -1.0;
        specLastDrawn_ = -1.0;
    }


    bool BeginSwapGroup(float alpha, float dx) {
        if (alpha >= 0.999f && std::fabs(dx) < 0.01f) return false;
        if (!swapGroupLayer_ &&
            (FAILED(target_->CreateLayer(&swapGroupLayer_)) || !swapGroupLayer_)) return false;
        target_->GetTransform(&swapGroupOldTransform_);
        target_->SetTransform(D2D1::Matrix3x2F::Translation(dx, 0.0f) * swapGroupOldTransform_);
        target_->PushLayer(
            D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                  D2D1::IdentityMatrix(), Clamp(alpha, 0.0f, 1.0f), nullptr,
                                  D2D1_LAYER_OPTIONS_NONE),
            swapGroupLayer_.Get());
        return true;
    }

    void EndSwapGroup(bool began) {
        if (!began) return;
        target_->PopLayer();
        target_->SetTransform(swapGroupOldTransform_);
        swapGroupLayer_.Reset();
    }


    void DrawVelunaBarAndQueue(const SharedState& state, D2D1_RECT_F rect) {
        if (!smallTextFormat_) return;
        const float w = rect.right - rect.left;
        const float totalW = 4.0f * VelunaUiLayout::kBtnW + 3.0f * VelunaUiLayout::kBtnGap;
        const float startX = rect.left + (w - totalW) * 0.5f;
        const float top = rect.top + VelunaUiLayout::kBarTop;
        const int hovBtn = g_hoveredVelunaBtn.load(std::memory_order_relaxed);
        const bool qOpen = g_velunaQueueOpen.load(std::memory_order_relaxed);

        const wchar_t* repLabel = L"\u21BA Off";
        bool repActive = false;
        if (EqualsNoCase(state.veluna.repeatMode, L"all")) {
            repLabel = L"\u21BA All";
            repActive = true;
        } else if (EqualsNoCase(state.veluna.repeatMode, L"one")) {
            repLabel = L"\u21BA 1";
            repActive = true;
        }

        const wchar_t* labels[4] = {
            L"\u21C4 Mix",
            state.veluna.liked ? L"\u2665 Liked" : L"\u2661 Like",
            repLabel,
            qOpen ? L"\u2261 Queue \u25B4" : L"\u2261 Queue"
        };
        const bool activeFlags[4] = {
            state.veluna.shuffle,
            state.veluna.liked,
            repActive,
            qOpen
        };

        smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        for (int i = 0; i < 4; ++i) {
            const float left = startX + i * (VelunaUiLayout::kBtnW + VelunaUiLayout::kBtnGap);
            const D2D1_RECT_F btn = D2D1::RectF(left, top, left + VelunaUiLayout::kBtnW, top + VelunaUiLayout::kBtnH);
            const bool isHov = (hovBtn == i);
            const bool isOn = activeFlags[i];
            D2D1_COLOR_F bgCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, isHov ? 0.14f : 0.06f);
            if (isOn) {
                if (i == 1) {
                    bgCol = D2D1::ColorF(0.96f, 0.28f, 0.44f, isHov ? 0.34f : 0.24f);
                } else {
                    bgCol = D2D1::ColorF(currentAccent_.r, currentAccent_.g, currentAccent_.b, isHov ? 0.30f : 0.20f);
                }
            }
            if (ID2D1SolidColorBrush* bg = AcquireBrush(bgCol)) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(btn, 7.0f, 7.0f), bg);
            }
            if (isOn || isHov) {
                const D2D1_COLOR_F rim = (i == 1 && isOn)
                    ? D2D1::ColorF(0.98f, 0.42f, 0.56f, 0.65f)
                    : (isOn ? WithAlpha(currentAccent_, 0.65f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f));
                if (ID2D1SolidColorBrush* br = AcquireBrush(rim)) {
                    target_->DrawRoundedRectangle(D2D1::RoundedRect(btn, 7.0f, 7.0f), br, 1.0f);
                }
            }
            ID2D1SolidColorBrush* fg = isOn ? ((i == 1) ? AcquireBrush(D2D1::ColorF(1.0f, 0.55f, 0.66f, 0.98f)) : accentBrush_.Get())
                                            : textBrush_.Get();
            if (fg) {
                fg->SetOpacity(isOn ? 0.98f : (isHov ? 0.95f : 0.72f));
                target_->DrawTextW(labels[i], static_cast<UINT32>(wcslen(labels[i])),
                                   smallTextFormat_.Get(), btn, fg, D2D1_DRAW_TEXT_OPTIONS_CLIP);
                fg->SetOpacity(1.0f);
            }
        }
        smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

        if (!qOpen) return;

        const float qTop = top + VelunaUiLayout::kBarHeight;
        if (qTop + VelunaUiLayout::kQueueHeaderH > rect.bottom) return;

        if (ID2D1SolidColorBrush* div = AcquireBrush(WithAlpha(material_.hairline, 0.45f))) {
            target_->FillRectangle(D2D1::RectF(rect.left + 20.0f, qTop - 2.0f, rect.right - 20.0f, qTop - 1.0f), div);
        }

        const wchar_t* hdr = Loc(L"Up Next");
        mutedBrush_->SetOpacity(0.65f);
        target_->DrawTextW(hdr, static_cast<UINT32>(wcslen(hdr)), smallTextFormat_.Get(),
                           D2D1::RectF(rect.left + 22.0f, qTop + 1.0f, rect.right - 22.0f, qTop + VelunaUiLayout::kQueueHeaderH),
                           mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

        const float listTop = qTop + VelunaUiLayout::kQueueHeaderH;
        const int count = static_cast<int>(state.veluna.upNext.size());
        if (count == 0) {
            const wchar_t* emptyMsg = Loc(L"Queue empty");
            mutedBrush_->SetOpacity(0.50f);
            target_->DrawTextW(emptyMsg, static_cast<UINT32>(wcslen(emptyMsg)), smallTextFormat_.Get(),
                               D2D1::RectF(rect.left + 22.0f, listTop + 2.0f, rect.right - 22.0f, listTop + VelunaUiLayout::kQueueRowH),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            mutedBrush_->SetOpacity(0.75f);
            return;
        }

        const int hovRow = g_hoveredVelunaQueueRow.load(std::memory_order_relaxed);
        const int maxRows = count > 5 ? 5 : count;
        smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        for (int i = 0; i < maxRows; ++i) {
            const float rowTop = listTop + i * VelunaUiLayout::kQueueRowH;
            if (rowTop + VelunaUiLayout::kQueueRowH > rect.bottom) break;
            const D2D1_RECT_F rowRect = D2D1::RectF(rect.left + 18.0f, rowTop, rect.right - 18.0f, rowTop + VelunaUiLayout::kQueueRowH - 2.0f);
            if (hovRow == i) {
                if (ID2D1SolidColorBrush* rbg = AcquireBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f))) {
                    target_->FillRoundedRectangle(D2D1::RoundedRect(rowRect, 6.0f, 6.0f), rbg);
                }
            }
            const VelunaQueueItem& item = state.veluna.upNext[static_cast<size_t>(i)];
            std::wstring rowText = std::to_wstring(i + 1) + L". " + item.title;
            if (!item.artist.empty()) {
                rowText += L" \u00b7 " + item.artist;
            }
            textBrush_->SetOpacity(hovRow == i ? 0.98f : 0.80f);
            target_->DrawTextW(rowText.c_str(), static_cast<UINT32>(rowText.size()),
                               smallTextFormat_.Get(),
                               D2D1::RectF(rowRect.left + 8.0f, rowRect.top, rowRect.right - 8.0f, rowRect.bottom),
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }

    void DrawSourceLine(const MediaSnapshot& media, D2D1_RECT_F area, double now) {
        if (media.sourceName.empty() || !smallTextFormat_) return;
        const std::wstring text =
            FormatWithName(Loc(media.playing ? L"Playing from %s" : L"Paused on %s"), media.sourceName);
        if (!scratchColorBrush_) {
            target_->CreateSolidColorBrush(material_.textTertiary, &scratchColorBrush_);
        } else {
            scratchColorBrush_->SetColor(material_.textTertiary);
        }
        if (!scratchColorBrush_) return;
        DrawMarqueeText(text, area, smallTextFormat_.Get(), scratchColorBrush_.Get(), now, 26.0f,
                        marqueeSourceCache_);
    }


    void DrawSourceDock(const SharedState& state, D2D1_RECT_F rect, double now) {
        const int sourceCount = static_cast<int>(state.mediaSources.size());
        if (sourceCount < 2) {
            dockInit_ = false;
            return;
        }

        const int liveIdx = ActiveMediaSourceIndex(state);
        const DockSlots slots = ComputeDockSlots(sourceCount, liveIdx);
        if (slots.count < 2) return;


        int shownIdx = liveIdx;
        if (swapPhase_ != kSwapNone && !swapTarget_.empty()) {
            for (int i = 0; i < sourceCount; ++i) {
                if (state.mediaSources[i].aumid == swapTarget_) {
                    shownIdx = i;
                    break;
                }
            }
        }
        auto slotOf = [&](int sourceIdx) {
            for (int s = 0; s < slots.count; ++s) {
                if (slots.sourceIndex[s] == sourceIdx) return s;
            }
            return -1;
        };
        int targetSlot = slotOf(shownIdx);
        if (targetSlot < 0) targetSlot = slotOf(liveIdx);
        if (targetSlot < 0) targetSlot = 0;


        const bool fresh = dockInit_ && dockLastDrawn_ >= 0.0 && (now - dockLastDrawn_) < 0.25 &&
                           dockSlotCount_ == slots.count;
        const float dt = fresh ? Clamp(static_cast<float>(now - dockLastDrawn_), 0.001f, 0.05f) : 0.016f;
        dockLastDrawn_ = now;

        if (!fresh) {
            dockInit_ = true;
            dockSlotCount_ = slots.count;
            dockIndPos_ = dockIndFrom_ = dockIndTarget_ = static_cast<float>(targetSlot);
            dockIndStart_ = -1.0;
            for (int i = 0; i < MediaLayout::kDockMaxSlots; ++i) {
                dockHover_[i] = 0.0f;
                dockPress_[i] = 0.0f;
            }
        } else if (static_cast<float>(targetSlot) != dockIndTarget_) {
            dockIndFrom_ = dockIndPos_;
            dockIndTarget_ = static_cast<float>(targetSlot);
            dockIndStart_ = now;
        }
        if (dockIndStart_ >= 0.0) {
            const float p = Clamp(static_cast<float>((now - dockIndStart_) / MediaLayout::kDockSlideSec), 0.0f, 1.0f);
            dockIndPos_ = dockIndFrom_ + (dockIndTarget_ - dockIndFrom_) * SkipEaseInOut(p);
            if (p >= 1.0f) {
                dockIndPos_ = dockIndTarget_;
                dockIndStart_ = -1.0;
            }
            g_layoutDirty = true;
        }

        const int hovered = g_hoveredSourceSlot.load(std::memory_order_relaxed);
        const int pressed = g_pressedSourceSlot.load(std::memory_order_relaxed);
        bool moving = false;
        for (int i = 0; i < slots.count; ++i) {
            const float hoverTarget = (i == hovered) ? 1.0f : 0.0f;
            dockHover_[i] += (hoverTarget - dockHover_[i]) * (1.0f - std::exp(-dt / 0.09f));
            if (std::fabs(hoverTarget - dockHover_[i]) < 0.004f) dockHover_[i] = hoverTarget; else moving = true;

            const float pressTarget = (i == pressed) ? 1.0f : 0.0f;
            const float tau = pressTarget > dockPress_[i] ? 0.025f : 0.075f;
            dockPress_[i] += (pressTarget - dockPress_[i]) * (1.0f - std::exp(-dt / tau));
            if (std::fabs(pressTarget - dockPress_[i]) < 0.004f) dockPress_[i] = pressTarget; else moving = true;
        }
        if (moving) g_layoutDirty = true;


        const float cy = rect.top + MediaLayout::kControlsY;
        const float x0 = rect.left + MediaLayout::kDockLeft;
        const D2D1_RECT_F pill = D2D1::RectF(x0, cy - MediaLayout::kDockHeight * 0.5f,
                                             x0 + MediaLayout::DockWidth(slots.count),
                                             cy + MediaLayout::kDockHeight * 0.5f);
        DrawCard(pill, MediaLayout::kDockHeight * 0.5f);


        const D2D1_COLOR_F pillBg = MixColor(WithAlpha(material_.base, 1.0f),
                                             WithAlpha(material_.raised, 1.0f), material_.raised.a);


        const float stride = MediaLayout::kDockSlot + MediaLayout::kDockGap;
        const float indCx = rect.left + MediaLayout::DockSlotLeft(0) + dockIndPos_ * stride +
                            MediaLayout::kDockSlot * 0.5f;
        const float indR = MediaLayout::kDockSlot * 0.5f;
        ComPtr<ID2D1SolidColorBrush> indFill;
        if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &indFill)) && indFill) {
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(indCx, cy), indR, indR), indFill.Get());
        }
        accentBrush_->SetOpacity(1.0f);
        target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(indCx, cy), indR - 0.75f, indR - 0.75f),
                             accentBrush_.Get(), 1.5f);

        for (int i = 0; i < slots.count; ++i) {
            const D2D1_POINT_2F c = D2D1::Point2F(
                rect.left + MediaLayout::DockSlotLeft(i) + MediaLayout::kDockSlot * 0.5f, cy);
            const float active = Clamp(1.0f - std::fabs(dockIndPos_ - static_cast<float>(i)), 0.0f, 1.0f);
            const float lit = std::max(active, dockHover_[i]);
            const float opacity = 0.5f + 0.5f * lit;
            const float s = 1.0f - 0.10f * Clamp(dockPress_[i], 0.0f, 1.0f);
            const D2D1_RECT_F slotRect = D2D1::RectF(c.x - 13.0f, c.y - 13.0f, c.x + 13.0f, c.y + 13.0f);

            D2D1_MATRIX_3X2_F oldTransform;
            target_->GetTransform(&oldTransform);
            target_->SetTransform(D2D1::Matrix3x2F::Scale(s, s, c) * oldTransform);

            const int srcIdx = slots.sourceIndex[i];
            if (srcIdx < 0) {
                wchar_t more[16] = {};
                swprintf_s(more, L"+%d", slots.overflow);
                if (boldTextFormat_) {
                    mutedBrush_->SetOpacity(0.55f + 0.45f * lit);
                    target_->DrawTextW(more, static_cast<UINT32>(wcslen(more)), boldTextFormat_.Get(),
                                       slotRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    mutedBrush_->SetOpacity(0.75f);
                }
            } else {
                const MediaSourceInfo& src = state.mediaSources[srcIdx];
                if (src.icon) {
                    DrawCircularBitmapPixels(*src.icon, c, MediaLayout::kDockIcon * 0.5f,
                                             dockIconBitmap_[i], dockIconGen_[i], opacity);
                } else if (boldTextFormat_ && !src.badge.empty()) {
                    textBrush_->SetOpacity(opacity);
                    target_->DrawTextW(src.badge.c_str(), static_cast<UINT32>(src.badge.size()),
                                       boldTextFormat_.Get(), slotRect, textBrush_.Get(),
                                       D2D1_DRAW_TEXT_OPTIONS_CLIP);
                    textBrush_->SetOpacity(0.96f);
                }

                if (src.playing) {
                    const D2D1_POINT_2F d = D2D1::Point2F(c.x + 9.5f, c.y + 9.5f);
                    ComPtr<ID2D1SolidColorBrush> ring, dot;
                    if (SUCCEEDED(target_->CreateSolidColorBrush(pillBg, &ring)) && ring) {
                        target_->FillEllipse(D2D1::Ellipse(d, 5.0f, 5.0f), ring.Get());
                    }
                    if (SUCCEEDED(target_->CreateSolidColorBrush(D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f), &dot)) && dot) {
                        target_->FillEllipse(D2D1::Ellipse(d, 3.5f, 3.5f), dot.Get());
                    }
                }
            }
            target_->SetTransform(oldTransform);
        }
    }

    void UpdateMediaButtonAnimations(double now, bool playing) {
        float dt = 0.016f;
        if (lastMediaBtnTime_ > 0.0) {
            dt = static_cast<float>(std::max(0.001, std::min(now - lastMediaBtnTime_, 0.05)));
        }
        lastMediaBtnTime_ = now;

        const int pressedCmd = g_pressedMediaButton.load();
        bool isStillAnimating = false;

        for (int i = 0; i < 3; ++i) {
            const float target = (pressedCmd == i) ? 1.0f : 0.0f;
            const float tau = (target > mediaBtnPress_[i]) ? 0.025f : 0.075f;
            const float k = 1.0f - std::exp(-dt / tau);
            mediaBtnPress_[i] += (target - mediaBtnPress_[i]) * k;

            if (std::abs(mediaBtnPress_[i] - target) < 0.002f) {
                mediaBtnPress_[i] = target;
            } else {
                isStillAnimating = true;
            }
        }


        {
            constexpr double kMorphDuration = 0.34;
            const bool recentlyDrawn = playMorphLastDrawn_ >= 0.0 && (now - playMorphLastDrawn_) < 0.25;
            playMorphLastDrawn_ = now;
            const float target = playing ? 0.0f : 1.0f;
            if (!playMorphInit_ || !recentlyDrawn || !expandedAnim_) {
                playMorphInit_ = true;
                playMorph_ = playMorphFrom_ = playMorphTarget_ = target;
                playMorphStart_ = -1.0;
            } else if (target != playMorphTarget_) {
                playMorphFrom_ = playMorph_;
                playMorphTarget_ = target;
                playMorphStart_ = now;
            }
            if (playMorphStart_ >= 0.0) {
                const float p = static_cast<float>((now - playMorphStart_) / kMorphDuration);
                if (p >= 1.0f) {
                    playMorph_ = playMorphTarget_;
                    playMorphStart_ = -1.0;
                } else {
                    playMorph_ = playMorphFrom_ + (playMorphTarget_ - playMorphFrom_) * SkipEaseInOut(p);
                    isStillAnimating = true;
                }
            }
        }


        constexpr double kSkipDuration = 0.46;
        const unsigned trig[2] = {g_skipTriggerPrev.load(), g_skipTriggerNext.load()};
        for (int i = 0; i < 2; ++i) {
            if (trig[i] != skipSeenTrigger_[i]) {
                skipSeenTrigger_[i] = trig[i];
                lastSkipClickAt_ = now;
                lastSkipDir_ = (i == 0) ? -1.0f : 1.0f;


                if (expandedAnim_ && (skipAnimStart_[i] < 0.0 || (now - skipAnimStart_[i]) / kSkipDuration >= 0.5)) {
                    skipAnimStart_[i] = now;
                }
            }
            if (skipAnimStart_[i] >= 0.0) {
                const double p = (now - skipAnimStart_[i]) / kSkipDuration;
                if (p >= 1.0) {
                    skipAnimStart_[i] = -1.0;
                    skipProgress_[i] = -1.0f;
                } else {
                    skipProgress_[i] = static_cast<float>(p);
                    isStillAnimating = true;
                }
            } else {
                skipProgress_[i] = -1.0f;
            }
        }

        if (isStillAnimating) {
            g_layoutDirty = true;
        }
    }


    static constexpr float kSkipTriW = 0.626f;
    static constexpr float kSkipPitch = 0.451f;

    HRESULT BuildRoundedTriangle(float x0, float w, float H, ComPtr<ID2D1PathGeometry>& out) {
        const D2D1_POINT_2F v[3] = {
            D2D1::Point2F(x0, -0.5f * H), D2D1::Point2F(x0, 0.5f * H), D2D1::Point2F(x0 + w, 0.0f)};
        const float d[3] = {0.11f * H, 0.11f * H, 0.14f * H};
        D2D1_POINT_2F a[3], b[3];
        for (int i = 0; i < 3; ++i) {
            const D2D1_POINT_2F p = v[(i + 2) % 3], n = v[(i + 1) % 3];
            float px = p.x - v[i].x, py = p.y - v[i].y;
            float nx = n.x - v[i].x, ny = n.y - v[i].y;
            const float pl = std::sqrt(px * px + py * py), nl = std::sqrt(nx * nx + ny * ny);
            a[i] = D2D1::Point2F(v[i].x + px / pl * d[i], v[i].y + py / pl * d[i]);
            b[i] = D2D1::Point2F(v[i].x + nx / nl * d[i], v[i].y + ny / nl * d[i]);
        }
        ComPtr<ID2D1PathGeometry> geom;
        HRESULT hr = d2dFactory_->CreatePathGeometry(&geom);
        if (FAILED(hr) || !geom) return FAILED(hr) ? hr : E_FAIL;
        ComPtr<ID2D1GeometrySink> sink;
        hr = geom->Open(&sink);
        if (FAILED(hr) || !sink) return FAILED(hr) ? hr : E_FAIL;
        sink->BeginFigure(b[0], D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine(a[1]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[1], b[1]));
        sink->AddLine(a[2]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[2], b[2]));
        sink->AddLine(a[0]);
        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(v[0], b[0]));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        hr = sink->Close();
        if (FAILED(hr)) return hr;
        out = geom;
        return S_OK;
    }

    bool EnsureSkipGeometry() {
        if (skipTriFull_ && skipTriNotch_) return true;
        if (!d2dFactory_) return false;
        const float H = MediaLayout::kNavButtonRadius * 0.78f;
        const float w = kSkipTriW * H, pitch = kSkipPitch * H;

        ComPtr<ID2D1PathGeometry> full, back, front;
        if (FAILED(BuildRoundedTriangle(0.0f, w, H, full))) return false;
        if (FAILED(BuildRoundedTriangle(0.0f, w, H, back))) return false;
        if (FAILED(BuildRoundedTriangle(pitch, w, H, front))) return false;


        ComPtr<ID2D1TransformedGeometry> grown;
        if (FAILED(d2dFactory_->CreateTransformedGeometry(
                front.Get(), D2D1::Matrix3x2F::Scale(1.16f, 1.16f, D2D1::Point2F(pitch + w / 3.0f, 0.0f)),
                &grown)) || !grown) return false;

        ComPtr<ID2D1PathGeometry> notch;
        if (FAILED(d2dFactory_->CreatePathGeometry(&notch)) || !notch) return false;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(notch->Open(&sink)) || !sink) return false;
        if (FAILED(back->CombineWithGeometry(grown.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, 0.05f, sink.Get()))) {
            return false;
        }
        if (FAILED(sink->Close())) return false;

        skipTriFull_ = full;
        skipTriNotch_ = notch;
        return true;
    }

    static float SkipSmooth(float x) {
        x = Clamp(x, 0.0f, 1.0f);
        return x * x * (3.0f - 2.0f * x);
    }
    static float SkipEaseInOut(float x) {
        x = Clamp(x, 0.0f, 1.0f);
        return x < 0.5f ? 4.0f * x * x * x : 1.0f - std::pow(-2.0f * x + 2.0f, 3.0f) / 2.0f;
    }


    void DrawSkipIcon(D2D1_POINT_2F center, bool forward, float p, float opacity, float press) {
        if (!EnsureSkipGeometry()) return;

        const float H = MediaLayout::kNavButtonRadius * 0.78f;
        const float w = kSkipTriW * H, pitch = kSkipPitch * H;
        const float pairLeft = -0.5f * (pitch + w);

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        const float sf = 1.0f - 0.13f * press;
        const D2D1_MATRIX_3X2_F base =
            D2D1::Matrix3x2F::Scale(forward ? 1.0f : -1.0f, 1.0f) *
            D2D1::Matrix3x2F::Translation(center.x, center.y) *
            D2D1::Matrix3x2F::Scale(sf, sf, center) * oldTransform;

        auto fill = [&](ID2D1Geometry* g, float x, float scale, float alpha) {
            if (alpha <= 0.003f) return;
            const D2D1_MATRIX_3X2_F m =
                D2D1::Matrix3x2F::Scale(scale, scale, D2D1::Point2F(w / 3.0f, 0.0f)) *
                D2D1::Matrix3x2F::Translation(x, 0.0f) * base;
            target_->SetTransform(m);
            accentBrush_->SetOpacity(Clamp(opacity * alpha, 0.0f, 1.0f));
            target_->FillGeometry(g, accentBrush_.Get());
        };

        if (p < 0.0f) {
            fill(skipTriNotch_.Get(), pairLeft, 1.0f, 1.0f);
            fill(skipTriFull_.Get(), pairLeft + pitch, 1.0f, 1.0f);
        } else {
            const float e = SkipEaseInOut(p);


            const float bFade = 1.0f - SkipSmooth(p / 0.75f);
            fill(skipTriFull_.Get(), pairLeft + pitch + pitch * 1.15f * e, 1.0f - 0.2f * e, bFade);


            const float s = SkipSmooth((p - 0.1f) / 0.8f);
            fill(skipTriNotch_.Get(), pairLeft + pitch * e, 1.0f, 1.0f - s);
            fill(skipTriFull_.Get(), pairLeft + pitch * e, 1.0f, s);


            const float cIn = SkipSmooth((p - 0.3f) / 0.7f);
            fill(skipTriNotch_.Get(), pairLeft - pitch * 0.45f * (1.0f - cIn), 0.7f + 0.3f * cIn, cIn);
        }

        target_->SetTransform(oldTransform);
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawMediaControls(bool playing, D2D1_POINT_2F prev, D2D1_POINT_2F play, D2D1_POINT_2F next, double now) {
        UpdateMediaButtonAnimations(now, playing);
        DrawMediaButton(prev, MediaLayout::kNavButtonRadius, 0, false);
        DrawMediaButton(play, MediaLayout::kPlayButtonRadius, playing ? 1 : 2, true);
        DrawMediaButton(next, MediaLayout::kNavButtonRadius, 3, false);
    }

    void DrawMediaButton(D2D1_POINT_2F center, float radius, int kind, bool primary) {
        int buttonCmd = (kind == 0) ? 0 : ((kind == 1 || kind == 2) ? 1 : 2);
        bool isHovered = (g_hoveredMediaButton.load() == buttonCmd);
        const float press = (buttonCmd >= 0 && buttonCmd < 3) ? mediaBtnPress_[buttonCmd] : 0.0f;

        const float r = radius * (1.0f - 0.13f * press);

        const D2D1_COLOR_F restingBg = D2D1::ColorF(
            1.0f, 1.0f, 1.0f,
            primary ? (isHovered ? 0.16f : 0.080f) : (isHovered ? 0.09f : 0.040f)
        );
        const D2D1_COLOR_F pressedBg = D2D1::ColorF(
            currentAccent_.r, currentAccent_.g, currentAccent_.b,
            primary ? 0.28f : 0.18f
        );

        const D2D1_COLOR_F currentBg = D2D1::ColorF(
            restingBg.r + (pressedBg.r - restingBg.r) * press,
            restingBg.g + (pressedBg.g - restingBg.g) * press,
            restingBg.b + (pressedBg.b - restingBg.b) * press,
            restingBg.a + (pressedBg.a - restingBg.a) * press
        );

        if (ID2D1SolidColorBrush* bg = AcquireBrush(currentBg)) {
            target_->FillEllipse(D2D1::Ellipse(center, r, r), bg);
        }

        const float baseOpacity = primary ? (isHovered ? 1.0f : 0.88f) : (isHovered ? 0.92f : 0.62f);
        const float iconOpacity = Clamp(baseOpacity + (1.0f - baseOpacity) * press, 0.0f, 1.0f);
        accentBrush_->SetOpacity(iconOpacity);

        if (kind == 0 || kind == 3) {
            DrawSkipIcon(center, kind == 3, skipProgress_[kind == 3 ? 1 : 0], iconOpacity, press);
            accentBrush_->SetOpacity(1.0f);
            return;
        }

        if (kind == 1 || kind == 2) {
            DrawPlayPauseIcon(center, iconOpacity, press);
            accentBrush_->SetOpacity(1.0f);
            return;
        }

        const wchar_t* glyph = nullptr;
        IDWriteTextFormat* fmt = nullptr;
        if (usingFluentIcons_) {
            if (kind == 0) {
                glyph = L"\uF8AC";
                fmt = mediaNavIconFormat_.Get();
            } else if (kind == 1) {
                glyph = L"\uF8AE";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 2) {
                glyph = L"\uF5B0";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 3) {
                glyph = L"\uF8AD";
                fmt = mediaNavIconFormat_.Get();
            }
        } else {
            if (kind == 0) {
                glyph = L"\uE100";
                fmt = mediaNavIconFormat_.Get();
            } else if (kind == 1) {
                glyph = L"\uE103";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 2) {
                glyph = L"\uE102";
                fmt = mediaPlayIconFormat_.Get();
            } else if (kind == 3) {
                glyph = L"\uE101";
                fmt = mediaNavIconFormat_.Get();
            }
        }

        if (glyph && fmt) {
            const float offsetX = (kind == 2) ? 1.0f : 0.0f;
            D2D1_RECT_F glyphRect = D2D1::RectF(
                center.x - radius + offsetX,
                center.y - radius,
                center.x + radius + offsetX,
                center.y + radius
            );

            if (press > 0.001f) {
                D2D1_MATRIX_3X2_F oldTransform;
                target_->GetTransform(&oldTransform);
                const float scaleFactor = 1.0f - 0.13f * press;
                target_->SetTransform(D2D1::Matrix3x2F::Scale(scaleFactor, scaleFactor, center) * oldTransform);
                target_->DrawTextW(glyph, 1, fmt, glyphRect, accentBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                target_->SetTransform(oldTransform);
            } else {
                target_->DrawTextW(glyph, 1, fmt, glyphRect, accentBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        }

        accentBrush_->SetOpacity(1.0f);
    }


    static constexpr float kPlayPauseCorner = 1.5f;

    struct PlayPauseShapes {
        D2D1_POINT_2F pause[8];
        D2D1_POINT_2F play[8];
    };

    static const PlayPauseShapes& GetPlayPauseShapes() {
        static const PlayPauseShapes shapes = [] {
            PlayPauseShapes s = {};
            const float rr = kPlayPauseCorner;
            const float bx0 = 2.1f, bx1 = 6.5f, by = 7.5f;

            s.pause[0] = D2D1::Point2F(-bx1 + rr, -by + rr);
            s.pause[1] = D2D1::Point2F(-bx0 - rr, -by + rr);
            s.pause[2] = D2D1::Point2F(-bx0 - rr,  by - rr);
            s.pause[3] = D2D1::Point2F(-bx1 + rr,  by - rr);
            s.pause[4] = D2D1::Point2F( bx0 + rr, -by + rr);
            s.pause[5] = D2D1::Point2F( bx1 - rr, -by + rr);
            s.pause[6] = D2D1::Point2F( bx1 - rr,  by - rr);
            s.pause[7] = D2D1::Point2F( bx0 + rr,  by - rr);


            const D2D1_POINT_2F A = D2D1::Point2F(-5.5f, -7.5f);
            const D2D1_POINT_2F B = D2D1::Point2F(-5.5f,  7.5f);
            const D2D1_POINT_2F C = D2D1::Point2F( 7.5f,  0.0f);
            const D2D1_POINT_2F T = D2D1::Point2F( 1.0f, -3.75f);
            const D2D1_POINT_2F U = D2D1::Point2F( 1.0f,  3.75f);
            const float la = std::hypot(B.x - C.x, B.y - C.y);
            const float lb = std::hypot(C.x - A.x, C.y - A.y);
            const float lc = std::hypot(A.x - B.x, A.y - B.y);
            const float per = la + lb + lc;
            const float ix = (la * A.x + lb * B.x + lc * C.x) / per;
            const float iy = (la * A.y + lb * B.y + lc * C.y) / per;
            const float area = 0.5f * std::fabs((B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x));
            const float inr = 2.0f * area / per;
            const float k = (inr - rr) / inr;
            auto shrink = [&](D2D1_POINT_2F p) {
                return D2D1::Point2F(ix + k * (p.x - ix), iy + k * (p.y - iy));
            };
            s.play[0] = shrink(A); s.play[1] = shrink(T); s.play[2] = shrink(U); s.play[3] = shrink(B);
            s.play[4] = shrink(T); s.play[5] = shrink(C); s.play[6] = shrink(C); s.play[7] = shrink(U);
            return s;
        }();
        return shapes;
    }

    bool EnsureRoundJoinStyle() {
        if (roundJoinStyle_) return true;
        if (!d2dFactory_) return false;
        return SUCCEEDED(d2dFactory_->CreateStrokeStyle(
                   D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                               D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10.0f,
                                               D2D1_DASH_STYLE_SOLID, 0.0f),
                   nullptr, 0, &roundJoinStyle_)) && roundJoinStyle_;
    }

    void DrawPlayPauseIcon(D2D1_POINT_2F center, float opacity, float press) {
        if (!d2dFactory_) return;
        EnsureRoundJoinStyle();
        const PlayPauseShapes& sh = GetPlayPauseShapes();
        const float m = Clamp(playMorph_, 0.0f, 1.0f);

        D2D1_POINT_2F p[8];
        for (int i = 0; i < 8; ++i) {
            p[i] = D2D1::Point2F(sh.pause[i].x + (sh.play[i].x - sh.pause[i].x) * m,
                                 sh.pause[i].y + (sh.play[i].y - sh.pause[i].y) * m);
        }

        ComPtr<ID2D1PathGeometry> quad[2];
        for (int q = 0; q < 2; ++q) {
            if (FAILED(d2dFactory_->CreatePathGeometry(&quad[q])) || !quad[q]) return;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(quad[q]->Open(&sink)) || !sink) return;
            sink->BeginFigure(p[q * 4], D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(p[q * 4 + 1]);
            sink->AddLine(p[q * 4 + 2]);
            sink->AddLine(p[q * 4 + 3]);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            if (FAILED(sink->Close())) return;
        }

        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);


        ComPtr<ID2D1Layer> layer;
        const bool layered = SUCCEEDED(target_->CreateLayer(nullptr, &layer)) && layer;
        if (layered) {
            target_->PushLayer(
                D2D1::LayerParameters(D2D1::RectF(center.x - 18.0f, center.y - 18.0f,
                                                  center.x + 18.0f, center.y + 18.0f),
                                      nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                      D2D1::IdentityMatrix(), opacity, nullptr, D2D1_LAYER_OPTIONS_NONE),
                layer.Get());
        }
        accentBrush_->SetOpacity(layered ? 1.0f : opacity);

        const float sf = 1.0f - 0.13f * press;
        target_->SetTransform(D2D1::Matrix3x2F::Translation(center.x, center.y) *
                              D2D1::Matrix3x2F::Scale(sf, sf, center) * oldTransform);
        for (int q = 0; q < 2; ++q) {
            target_->FillGeometry(quad[q].Get(), accentBrush_.Get());
            target_->DrawGeometry(quad[q].Get(), accentBrush_.Get(), kPlayPauseCorner * 2.0f,
                                  roundJoinStyle_.Get());
        }
        target_->SetTransform(oldTransform);
        if (layered) target_->PopLayer();
        accentBrush_->SetOpacity(1.0f);
    }


    static bool TitleNeedsShaping(wchar_t c) {
        return (c >= 0x0300 && c <= 0x036F) || (c >= 0x0590 && c <= 0x0DFF) ||
               (c >= 0x0E00 && c <= 0x0EFF) || c == 0x200D;
    }


    static float TitleScrollOffset(const TitleScroll& sc, double now) {
        return sc.scrolls ? std::fmod(static_cast<float>(now) * 42.0f, sc.cycle) : 0.0f;
    }


    bool BuildTitleGlyphs(const std::wstring& text, float wrapHeight, float available, double now,
                          bool allLayouts, std::vector<TitleGlyph>& out, TitleScroll& scroll) {
        out.clear();
        scroll = TitleScroll{};
        if (!dwriteFactory_ || !textFormat_ || text.empty() || text.size() > 120) return false;

        ComPtr<IDWriteTextLayout> full;
        if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                    textFormat_.Get(), 2000.0f, wrapHeight, &full)) || !full) {
            return false;
        }
        DWRITE_TEXT_METRICS tm = {};
        full->GetMetrics(&tm);
        scroll.width = tm.widthIncludingTrailingWhitespace;
        scroll.scrolls = scroll.width > available;
        scroll.cycle = scroll.width + 38.0f;
        scroll.offset0 = TitleScrollOffset(scroll, now);

        for (UINT32 i = 0; i < text.size();) {
            const wchar_t c = text[i];
            if (TitleNeedsShaping(c)) return false;
            const UINT32 len = (IS_HIGH_SURROGATE(c) && i + 1 < text.size() && IS_LOW_SURROGATE(text[i + 1])) ? 2 : 1;
            if (c != L' ' && c != L'\t' && c != 0x00A0 && c != 0x3000) {
                TitleGlyph g;
                g.ch0 = c;
                g.ch1 = (len == 2) ? text[i + 1] : 0;
                float px = 0.0f, py = 0.0f;
                DWRITE_HIT_TEST_METRICS htm = {};
                if (FAILED(full->HitTestTextPosition(i, FALSE, &px, &py, &htm))) return false;
                g.x = px;
                g.sx = px - scroll.offset0;
                g.eligible = (g.sx + htm.width > 0.0f) && (g.sx < available);
                if (allLayouts || g.eligible) {
                    if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str() + i, len, textFormat_.Get(),
                                                                2000.0f, wrapHeight, &g.layout)) || !g.layout) {
                        return false;
                    }
                    DWRITE_TEXT_METRICS gm = {};
                    g.layout->GetMetrics(&gm);
                    g.w = gm.widthIncludingTrailingWhitespace;
                    g.h = gm.height;
                    const float hv = std::sin(static_cast<float>(i) * 12.9898f + static_cast<float>(c) * 78.233f) * 43758.5453f;
                    g.seed = hv - std::floor(hv);
                    out.push_back(std::move(g));
                }
            }
            i += len;
        }
        return !out.empty();
    }


    static void MatchTitleGlyphs(std::vector<TitleGlyph>& a, std::vector<TitleGlyph>& b) {
        const size_t n = a.size(), m = b.size();
        std::vector<int> dp((n + 1) * (m + 1), 0);
        auto at = [&](size_t i, size_t j) -> int& { return dp[i * (m + 1) + j]; };
        auto same = [&](size_t i, size_t j) {
            return a[i].eligible && b[j].eligible && a[i].ch0 == b[j].ch0 && a[i].ch1 == b[j].ch1;
        };
        auto pairScore = [&](size_t i, size_t j) {
            return 1000 - static_cast<int>(std::min(std::fabs(a[i].sx - b[j].sx), 900.0f));
        };
        for (size_t i = 1; i <= n; ++i) {
            for (size_t j = 1; j <= m; ++j) {
                int best = std::max(at(i - 1, j), at(i, j - 1));
                if (same(i - 1, j - 1)) best = std::max(best, at(i - 1, j - 1) + pairScore(i - 1, j - 1));
                at(i, j) = best;
            }
        }
        size_t i = n, j = m;
        while (i > 0 && j > 0) {
            if (same(i - 1, j - 1) && at(i, j) == at(i - 1, j - 1) + pairScore(i - 1, j - 1)) {
                a[i - 1].match = static_cast<int>(j - 1);
                b[j - 1].match = static_cast<int>(i - 1);
                --i; --j;
            } else if (at(i - 1, j) >= at(i, j - 1)) {
                --i;
            } else {
                --j;
            }
        }
    }

    void StartTitleTransition(const std::wstring& oldText, const std::wstring& newText,
                              D2D1_RECT_F rect, double now) {
        const float h = rect.bottom - rect.top;
        const float avail = rect.right - rect.left;
        if (!BuildTitleGlyphs(oldText, h, avail, now, false, titleOld_, titleOldScroll_) ||
            !BuildTitleGlyphs(newText, h, avail, now, true, titleNew_, titleNewScroll_)) {
            titleOld_.clear();
            titleNew_.clear();
            return;
        }
        MatchTitleGlyphs(titleOld_, titleNew_);
        titleAvail_ = avail;
        titleAnimStart_ = now;
        titleAnimDur_ = 1.0f;
        titleAnimActive_ = true;
    }


    void DrawSmokeGlyph(const TitleGlyph& g, D2D1_POINT_2F origin, float t, float amp,
                        ID2D1Brush* brush, float baseOpacity) {
        if (t >= 0.999f || !g.layout) return;
        if (t <= 0.0f) {
            brush->SetOpacity(baseOpacity);
            target_->DrawTextLayout(origin, g.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
            return;
        }
        D2D1_MATRIX_3X2_F oldT;
        target_->GetTransform(&oldT);

        const float seed = g.seed;
        const float rise = 16.0f * amp * std::pow(t, 1.15f);
        const float sway = std::sin(t * (4.5f + 3.0f * seed) + seed * 6.2832f) * 4.5f * amp * std::sqrt(t);
        const float angle = (seed - 0.5f) * 50.0f * t * amp;
        const float sx = 1.0f + 0.55f * t * amp;
        const float sy = 1.0f + 1.40f * t * amp;
        const float alpha = std::pow(1.0f - t, 1.6f) * baseOpacity;
        const float soft = SkipSmooth(t / 0.25f);
        const float spread = t * 3.2f * amp;
        const D2D1_POINT_2F pivot = D2D1::Point2F(origin.x + g.w * 0.5f, origin.y + g.h * 0.82f);

        for (int k = 0; k < 4; ++k) {
            const float dx = (k == 1) ? -spread * 0.9f : (k == 3 ? spread * 0.9f : 0.0f);
            const float dy = -static_cast<float>(k) * spread * 0.7f;
            const float a = (k == 0) ? alpha * (1.0f - 0.55f * soft) : alpha * 0.28f * soft;
            if (a <= 0.003f) continue;
            brush->SetOpacity(Clamp(a, 0.0f, 1.0f));
            target_->SetTransform(
                D2D1::Matrix3x2F::Scale(sx, sy, pivot) *
                D2D1::Matrix3x2F::Rotation(angle * (1.0f + 0.25f * static_cast<float>(k)), pivot) *
                D2D1::Matrix3x2F::Translation(sway + dx, -rise + dy) * oldT);
            target_->DrawTextLayout(origin, g.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
        target_->SetTransform(oldT);
        brush->SetOpacity(baseOpacity);
    }


    bool DrawTitleTransition(const std::wstring& text, D2D1_RECT_F rect, ID2D1Brush* brush,
                             double now, bool realTitle) {


        const bool recentlyDrawn = titleLastDrawn_ >= 0.0 && (now - titleLastDrawn_) < 0.25;
        titleLastDrawn_ = now;

        if (text != titleShown_) {
            const std::wstring oldText = titleShown_;
            const bool oldWasReal = !titleShownPlaceholder_;
            titleShown_ = text;
            titleShownPlaceholder_ = !realTitle;
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
            if (expandedAnim_ && recentlyDrawn && realTitle && oldWasReal && !oldText.empty()) {
                StartTitleTransition(oldText, text, rect, now);
            }
        } else if (titleAnimActive_ && (!recentlyDrawn || !expandedAnim_)) {
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
        }

        if (!titleAnimActive_) return false;

        const float time = static_cast<float>(now - titleAnimStart_);
        if (time >= titleAnimDur_) {
            titleAnimActive_ = false;
            titleOld_.clear();
            titleNew_.clear();
            return false;
        }

        const float baseOpacity = brush->GetOpacity();
        const float avail = std::max(titleAvail_, 1.0f);
        const float newOffset = TitleScrollOffset(titleNewScroll_, now);
        target_->PushAxisAlignedClip(
            D2D1::RectF(rect.left - 4.0f, rect.top - 20.0f, rect.right + 4.0f, rect.bottom + 6.0f),
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);


        const float oldSpan = std::max(std::min(titleOldScroll_.width, avail), 1.0f);
        for (const TitleGlyph& g : titleOld_) {
            if (g.match >= 0 || !g.eligible) continue;
            const float f = Clamp(g.sx / oldSpan, 0.0f, 1.0f);
            const float t = Clamp((time - 0.22f * f) / 0.60f, 0.0f, 1.0f);
            DrawSmokeGlyph(g, D2D1::Point2F(rect.left + g.sx, rect.top), t, 1.0f, brush, baseOpacity);
        }


        brush->SetOpacity(baseOpacity);
        for (const TitleGlyph& g : titleOld_) {
            if (g.match < 0) continue;
            const TitleGlyph& n = titleNew_[static_cast<size_t>(g.match)];
            const float e = SkipEaseInOut((time - 0.04f) / 0.55f);
            const float targetX = n.x - newOffset;
            const float x = g.sx + (targetX - g.sx) * e;
            const float lift = -1.5f * std::sin(3.14159265f * e);
            target_->DrawTextLayout(D2D1::Point2F(rect.left + x, rect.top + lift), g.layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
        }


        const float newSpan = std::max(std::min(titleNewScroll_.width, avail), 1.0f);
        for (const TitleGlyph& g : titleNew_) {
            if (g.match >= 0) continue;
            const float xs = g.x - newOffset;
            const float f = Clamp(xs / newSpan, 0.0f, 1.0f);
            const float u = Clamp((time - 0.28f - 0.20f * f) / 0.50f, 0.0f, 1.0f);
            if (xs + g.w > 0.0f && xs < avail) {
                DrawSmokeGlyph(g, D2D1::Point2F(rect.left + xs, rect.top), 1.0f - u, 0.45f, brush, baseOpacity);
            }
            if (titleNewScroll_.scrolls) {
                const float xs2 = xs + titleNewScroll_.cycle;
                if (xs2 + g.w > 0.0f && xs2 < avail) {
                    DrawSmokeGlyph(g, D2D1::Point2F(rect.left + xs2, rect.top), 1.0f - u, 0.45f, brush, baseOpacity);
                }
            }
        }

        brush->SetOpacity(baseOpacity);
        target_->PopAxisAlignedClip();
        g_layoutDirty = true;
        return true;
    }


    void DrawStyledProgress(ProgressStyle style, float barLeft, float barRight, float cy,
                            float progress, bool dragging, bool playing, double now) {
        const float width = barRight - barLeft;
        if (width <= 8.0f) return;
        progress = Clamp(progress, 0.0f, 1.0f);
        const float thumbX = barLeft + width * progress;

        ComPtr<ID2D1SolidColorBrush> accent, track;
        if (FAILED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 1.0f), &accent)) || !accent) return;
        if (FAILED(target_->CreateSolidColorBrush(material_.raisedStrong, &track)) || !track) return;
        EnsureRoundJoinStyle();


        {
            const bool fresh = progressLastTime_ >= 0.0 && (now - progressLastTime_) < 0.25;
            const float target = playing ? 1.0f : 0.0f;
            if (!fresh) {
                progressAmp_ = target;
            } else {
                const float dt = static_cast<float>(now - progressLastTime_);
                progressAmp_ += (target - progressAmp_) * (1.0f - std::exp(-dt / 0.16f));
                if (std::fabs(target - progressAmp_) < 0.004f) {
                    progressAmp_ = target;
                } else {
                    g_layoutDirty = true;
                }
            }
            progressLastTime_ = now;
        }
        const float amp = progressAmp_;

        auto drawEndDot = [&](float x) {
            ComPtr<ID2D1SolidColorBrush> dot;
            if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.9f), &dot)) && dot) {
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, cy), 1.7f, 1.7f), dot.Get());
            }
        };

        if (style == ProgressStyle::Bar) {

            const float half = dragging ? 4.5f : 4.0f;
            const float gap = dragging ? 5.0f : 4.0f;
            const float fillRight = thumbX - gap;
            const float trackLeft = thumbX + gap;
            if (fillRight - barLeft > 1.0f) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(barLeft, cy - half, fillRight, cy + half), half, half),
                    accent.Get());
            }
            if (barRight - trackLeft > 1.0f) {
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(trackLeft, cy - half, barRight, cy + half), half, half),
                    track.Get());
                drawEndDot(barRight - half);
            }
            const float tw = dragging ? 4.0f : 3.0f;
            const float th = dragging ? 24.0f : 20.0f;
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(thumbX - tw * 0.5f, cy - th * 0.5f, thumbX + tw * 0.5f, cy + th * 0.5f),
                                  tw * 0.5f, tw * 0.5f),
                accent.Get());
            return;
        }


        const bool wavy = (style == ProgressStyle::Wavy);
        const float A = (wavy ? 3.2f : 1.8f) * amp;
        const float lambda = wavy ? 26.0f : 15.0f;
        const double freq = wavy ? 0.9 : 0.45;
        const float strokeW = wavy ? 3.4f : 3.0f;
        const float k = 6.2831853f / lambda;
        const float phase = static_cast<float>(std::fmod(now * freq, 1.0) * 6.2831853);
        const float endTaper = wavy ? 16.0f : 10.0f;

        if (thumbX - barLeft > 1.5f) {
            std::vector<D2D1_POINT_2F> pts;
            pts.reserve(static_cast<size_t>((thumbX - barLeft) / 1.25f) + 3);
            for (float x = barLeft;; x += 1.25f) {
                const float xx = std::min(x, thumbX);
                const float taper = std::min(SkipSmooth((xx - barLeft) / 10.0f),
                                             SkipSmooth((thumbX - xx) / endTaper));
                pts.push_back(D2D1::Point2F(xx, cy + A * taper * std::sin(k * (xx - barLeft) - phase)));
                if (x >= thumbX) break;
            }
            ComPtr<ID2D1PathGeometry> path;
            if (SUCCEEDED(d2dFactory_->CreatePathGeometry(&path)) && path) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(path->Open(&sink)) && sink) {
                    sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
                    if (pts.size() > 1) sink->AddLines(pts.data() + 1, static_cast<UINT32>(pts.size() - 1));
                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    if (SUCCEEDED(sink->Close())) {
                        target_->DrawGeometry(path.Get(), accent.Get(), strokeW, roundJoinStyle_.Get());
                    }
                }
            }
        }

        const float thumbR = dragging ? 7.0f : 5.5f;
        const float trackStart = thumbX + (wavy ? thumbR + 3.0f : 4.0f);
        if (barRight - trackStart > 2.0f) {
            const float tw = wavy ? 2.2f : 2.8f;
            target_->DrawLine(D2D1::Point2F(trackStart, cy), D2D1::Point2F(barRight - 2.0f, cy),
                              track.Get(), tw, roundJoinStyle_.Get());
            if (wavy) drawEndDot(barRight - 1.7f);
        }

        if (wavy) {
            if (dragging) {
                ComPtr<ID2D1SolidColorBrush> halo;
                if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.22f), &halo)) && halo) {
                    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR * 2.0f, thumbR * 2.0f),
                                         halo.Get());
                }
            }
            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR, thumbR), accent.Get());
        } else {
            const float tw = dragging ? 4.0f : 3.0f;
            const float th = dragging ? 22.0f : 18.0f;
            target_->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(thumbX - tw * 0.5f, cy - th * 0.5f, thumbX + tw * 0.5f, cy + th * 0.5f),
                                  tw * 0.5f, tw * 0.5f),
                accent.Get());
        }
    }


    void DrawSwapMarquee(SwapTextState& st, const std::wstring& text, D2D1_RECT_F rect,
                         IDWriteTextFormat* format, ID2D1Brush* brush, double now, float speed,
                         MarqueeLayoutCache& cache, float delay) {
        constexpr float kDur = 0.38f;
        const bool recentlyDrawn = st.lastDrawn >= 0.0 && (now - st.lastDrawn) < 0.25;
        st.lastDrawn = now;

        if (text != st.shown) {
            if (recentlyDrawn && expandedAnim_) {
                st.prev = st.shown;
                st.start = now;
            } else {
                st.prev.clear();
                st.start = -1.0;
            }
            st.shown = text;
        } else if (st.start >= 0.0 && !recentlyDrawn) {
            st.start = -1.0;
        }

        const float elapsed = st.start >= 0.0 ? static_cast<float>(now - st.start) : -1.0f;
        if (elapsed < 0.0f || elapsed >= delay + kDur) {
            st.start = -1.0;
            DrawMarqueeText(text, rect, format, brush, now, speed, cache);
            return;
        }

        const float u = Clamp((elapsed - delay) / kDur, 0.0f, 1.0f);
        const float e = SkipEaseInOut(u);
        const float base = brush->GetOpacity();
        const float dy = 5.0f;
        D2D1_RECT_F up = rect;
        up.top -= dy * e;
        up.bottom -= dy * e;
        D2D1_RECT_F down = rect;
        down.top += dy * (1.0f - e);
        down.bottom += dy * (1.0f - e);

        brush->SetOpacity(base * (1.0f - SkipSmooth(u * 1.4f)));
        DrawMarqueeText(st.prev, up, format, brush, now, speed, st.prevCache);
        brush->SetOpacity(base * SkipSmooth((u - 0.25f) / 0.75f));
        DrawMarqueeText(text, down, format, brush, now, speed, cache);
        brush->SetOpacity(base);
        g_layoutDirty = true;
    }


    uint64_t ArtContentHash(const MediaSnapshot& media) {
        if (!media.art) return 0;
        if (artHashValue_ != 0 && artHashGen_ == media.art->generation) return artHashValue_;
        uint64_t h = 1469598103934665603ull;
        h = (h ^ static_cast<uint64_t>(media.art->width)) * 1099511628211ull;
        h = (h ^ static_cast<uint64_t>(media.art->height)) * 1099511628211ull;
        const std::vector<uint8_t>& v = media.art->bgra;
        for (size_t i = 0; i < v.size(); i += 61) {
            h = (h ^ v[i]) * 1099511628211ull;
        }
        if (h == 0) h = 1;
        artHashGen_ = media.art->generation;
        artHashValue_ = h;
        return h;
    }

    void DrawArtFace(ID2D1Bitmap* bitmap, D2D1_RECT_F rect, float radius) {
        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        HRESULT hrMask = d2dFactory_->CreateRoundedRectangleGeometry(D2D1::RoundedRect(rect, radius, radius), &mask);
        ComPtr<ID2D1Layer> layer;
        HRESULT hrLayer = target_->CreateLayer(nullptr, &layer);
        const bool roundedClip = SUCCEEDED(hrMask) && SUCCEEDED(hrLayer) && mask && layer;
        if (roundedClip) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer.Get());
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }
        if (bitmap) {
            target_->DrawBitmap(bitmap, rect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
        }
        if (roundedClip) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
    }

    void DrawAlbumArtFlip(const MediaSnapshot& media, D2D1_RECT_F rect, double now,
                          float radius, bool drawBadge) {
        constexpr double kFlipDuration = 0.62;
        const bool recentlyDrawn = artFlipLastDrawn_ >= 0.0 && (now - artFlipLastDrawn_) < 0.25;
        artFlipLastDrawn_ = now;

        const uint64_t hash = ArtContentHash(media);
        if (!artFlipInit_ || !recentlyDrawn) {
            artFlipInit_ = true;
            artFlipHash_ = hash;
            artFlipStart_ = -1.0;
            artFlipOld_.Reset();
        } else if (hash != artFlipHash_) {

            if (expandedAnim_ && artFlipStart_ < 0.0 && hash != 0) {
                artFlipOld_ = artBitmap_;
                artFlipStart_ = now;
            }
            artFlipHash_ = hash;
        }

        float p = -1.0f;
        if (artFlipStart_ >= 0.0) {
            p = static_cast<float>((now - artFlipStart_) / kFlipDuration);
            if (p >= 1.0f) {
                artFlipStart_ = -1.0;
                artFlipOld_.Reset();
                p = -1.0f;
            }
        }
        if (p < 0.0f) {
            DrawAlbumArt(media, rect, now, radius, drawBadge);
            return;
        }

        g_layoutDirty = true;
        const float q = SkipEaseInOut(p);
        const float c = std::fabs(std::cos(3.14159265f * q));
        if (c < 0.02f) return;

        const D2D1_POINT_2F center = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                                   (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F oldTransform;
        target_->GetTransform(&oldTransform);
        target_->SetTransform(D2D1::Matrix3x2F::Scale(c, 1.0f - 0.05f * (1.0f - c), center) * oldTransform);

        if (q < 0.5f) {
            DrawArtFace(artFlipOld_.Get(), rect, radius);
        } else {
            DrawAlbumArt(media, rect, now, radius, drawBadge);
        }


        ComPtr<ID2D1SolidColorBrush> shade;
        if (SUCCEEDED(target_->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.35f * (1.0f - c)), &shade)) && shade) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), shade.Get());
        }
        target_->SetTransform(oldTransform);
    }


    void EnsureArtBitmap(const MediaSnapshot& media) {
        if (!media.art) return;
        const BitmapPixels& art = *media.art;
        if (artGeneration_ != art.generation || !artBitmap_) {
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            target_->CreateBitmap(D2D1::SizeU(art.width, art.height),
                                  art.bgra.data(), art.width * 4,
                                  &props, &artBitmap_);
            artGeneration_ = art.generation;
        }
    }


    void DrawArtDisc(ID2D1Bitmap* bitmap, D2D1_RECT_F rect, float radius,
                     float scale, float angle, float lag, float alpha) {
        if (alpha <= 0.004f || scale <= 0.02f) return;
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                              (rect.top + rect.bottom) * 0.5f);
        D2D1_MATRIX_3X2_F base;
        target_->GetTransform(&base);
        const D2D1_MATRIX_3X2_F scaled = D2D1::Matrix3x2F::Scale(scale, scale, c) * base;
        target_->SetTransform(scaled);

        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        ComPtr<ID2D1Layer> layer;
        const bool clipped =
            SUCCEEDED(d2dFactory_->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect(rect, radius, radius), &mask)) &&
            SUCCEEDED(target_->CreateLayer(nullptr, &layer)) && mask && layer;
        if (clipped) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                     D2D1::IdentityMatrix(), Clamp(alpha, 0.0f, 1.0f)),
                               layer.Get());
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        const float speed = std::min(std::fabs(lag) / 16.0f, 1.0f);
        const int ghosts = (bitmap && speed > 0.05f) ? 3 : 0;
        for (int k = 0; k <= ghosts; ++k) {
            const float a = (k == 0) ? 1.0f : 0.30f * speed * (1.0f - 0.30f * static_cast<float>(k - 1));
            target_->SetTransform(
                D2D1::Matrix3x2F::Rotation(angle - lag * static_cast<float>(k), c) * scaled);
            if (bitmap) {
                target_->DrawBitmap(bitmap, rect, a, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            } else {
                accentBrush_->SetOpacity(0.24f);
                target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
                accentBrush_->SetOpacity(1.0f);
            }
        }

        if (clipped) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
        target_->SetTransform(base);
    }


    void DrawArtLandingFx(D2D1_RECT_F rect, float radius, float ringP, float sheenP, float dir) {
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f,
                                              (rect.top + rect.bottom) * 0.5f);
        const float r0 = std::min(rect.right - rect.left, rect.bottom - rect.top) * 0.5f;

        if (sheenP > 0.0f && sheenP < 1.0f) {
            const float e = SkipEaseInOut(sheenP);
            const float pos = (e * 2.0f - 1.0f) * 1.3f * r0;
            const float half = 0.55f * r0;
            const float dx = 0.82f * dir, dy = -0.57f;
            const float peak = 0.34f * std::sin(3.14159265f * sheenP);
            D2D1_GRADIENT_STOP stops[3] = {
                {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                {0.5f, D2D1::ColorF(1.0f, 1.0f, 1.0f, peak)},
                {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
            };
            ComPtr<ID2D1GradientStopCollection> coll;
            ComPtr<ID2D1LinearGradientBrush> glint;
            if (SUCCEEDED(target_->CreateGradientStopCollection(stops, 3, &coll)) && coll &&
                SUCCEEDED(target_->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(c.x + dx * (pos - half), c.y + dy * (pos - half)),
                        D2D1::Point2F(c.x + dx * (pos + half), c.y + dy * (pos + half))),
                    coll.Get(), &glint)) && glint) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), glint.Get());
            }
        }

        for (int i = 0; i < 2; ++i) {
            const float p = (ringP - 0.16f * static_cast<float>(i)) / (1.0f - 0.16f * static_cast<float>(i));
            if (p <= 0.0f || p >= 1.0f) continue;
            const float e = 1.0f - (1.0f - p) * (1.0f - p) * (1.0f - p);
            const float a = (i == 0 ? 0.60f : 0.28f) * (1.0f - p) * (1.0f - p);
            const float rr = r0 + 0.8f + 4.2f * e;
            accentBrush_->SetOpacity(a);
            target_->DrawEllipse(D2D1::Ellipse(c, rr, rr), accentBrush_.Get(), 0.6f + 1.4f * (1.0f - p));
        }
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawAlbumArtDrop(const MediaSnapshot& media, D2D1_RECT_F rect, double now, float radius) {
        constexpr double kFullDur = 0.95;
        constexpr double kPulseDur = 0.55;
        constexpr double kTitleWait = 0.9;
        const bool recentlyDrawn = pillArtLastDrawn_ >= 0.0 && (now - pillArtLastDrawn_) < 0.25;
        pillArtLastDrawn_ = now;

        const uint64_t hash = ArtContentHash(media);
        if (!pillArtInit_ || !recentlyDrawn || !pillCoverAnim_) {

            pillArtInit_ = true;
            pillArtHash_ = hash;
            pillTitle_ = media.title;
            pillArtStart_ = -1.0;
            pillTitlePendingAt_ = -1.0;
            pillArtOld_.Reset();
            pillArtLast_.Reset();
        } else {
            float dir = 1.0f;
            if (lastSkipClickAt_ >= 0.0 && (now - lastSkipClickAt_) < 6.0) dir = lastSkipDir_;

            if (hash != pillArtHash_) {


                if (pillArtStart_ < 0.0 && hash != 0) {
                    pillArtOld_ = pillArtLast_;
                    pillArtStart_ = now;
                    pillArtPulse_ = false;
                    pillArtDir_ = dir;
                    pillArtFullAt_ = now;
                    pillTitlePendingAt_ = -1.0;
                }
                pillArtHash_ = hash;
            }

            if (media.title != pillTitle_) {
                const bool hadTitle = !pillTitle_.empty();
                pillTitle_ = media.title;


                if (hadTitle && !media.title.empty() && pillArtStart_ < 0.0 &&
                    (now - pillArtFullAt_) > 1.6) {
                    pillTitlePendingAt_ = now;
                }
            }
            if (pillTitlePendingAt_ >= 0.0) {
                if (pillArtStart_ >= 0.0) {
                    pillTitlePendingAt_ = -1.0;
                } else if (now - pillTitlePendingAt_ >= kTitleWait) {

                    pillTitlePendingAt_ = -1.0;
                    pillArtOld_.Reset();
                    pillArtStart_ = now;
                    pillArtPulse_ = true;
                    pillArtDir_ = dir;
                } else {
                    g_layoutDirty = true;
                }
            }
        }

        EnsureArtBitmap(media);
        ID2D1Bitmap* fresh = !media.art ? nullptr : artBitmap_.Get();

        float p = -1.0f;
        if (pillArtStart_ >= 0.0) {
            p = static_cast<float>((now - pillArtStart_) / (pillArtPulse_ ? kPulseDur : kFullDur));
            if (p >= 1.0f) {
                pillArtStart_ = -1.0;
                pillArtOld_.Reset();
                p = -1.0f;
            }
        }

        if (p < 0.0f) {
            DrawAlbumArt(media, rect, now, radius, false);
        } else {
            g_layoutDirty = true;
            const float dir = pillArtDir_;

            if (!pillArtPulse_) {

                if (pillArtOld_) {
                    const float u = Clamp(p / 0.40f, 0.0f, 1.0f);
                    if (u < 1.0f) {
                        const float up = std::max(u - 0.058f, 0.0f);
                        const float k = u * u * u, kp = up * up * up;
                        DrawArtDisc(pillArtOld_.Get(), rect, radius,
                                    1.0f - 0.26f * k,
                                    dir * 150.0f * k,
                                    dir * 150.0f * (k - kp),
                                    1.0f - SkipSmooth(u / 0.9f));
                    }
                }

                if (p > 0.14f) {
                    const float u = Clamp((p - 0.14f) / 0.86f, 0.0f, 1.0f);
                    const float up = std::max(u - 0.027f, 0.0f);
                    const float settle = 1.0f - SkipSmooth((u - 0.8f) / 0.2f);
                    const float scale = 1.0f + 0.30f * std::exp(-5.2f * u) * std::cos(7.5f * u) * settle;
                    const float angle = -dir * 220.0f * std::pow(1.0f - u, 3.0f);
                    const float anglePrev = -dir * 220.0f * std::pow(1.0f - up, 3.0f);
                    DrawArtDisc(fresh, rect, radius, scale, angle, angle - anglePrev,
                                SkipSmooth(u / 0.28f));
                }
                DrawArtLandingFx(rect, radius, (p - 0.32f) / 0.60f, (p - 0.34f) / 0.46f, dir);
            } else {

                auto wob = [](float x) { return std::exp(-5.5f * x) * std::sin(11.0f * x); };
                const float w = wob(p);
                const float wp = wob(std::max(p - 0.04f, 0.0f));
                DrawArtDisc(fresh, rect, radius, 1.0f - 0.20f * w, dir * 18.0f * w,
                            dir * 18.0f * (w - wp), 1.0f);
                DrawArtLandingFx(rect, radius, (p - 0.08f) / 0.62f, (p - 0.12f) / 0.55f, dir);
            }
        }

        if (fresh) {
            pillArtLast_ = artBitmap_;
        } else {
            pillArtLast_.Reset();
        }
    }


    float SpecBandRange(const SharedState& state, float from, float to) const {

        int a = std::clamp(static_cast<int>(std::floor(from)), 0, kSpectrumBands - 1);
        int b = std::clamp(static_cast<int>(std::ceil(to)), a + 1, kSpectrumBands);
        float sum = 0.0f;
        for (int i = a; i < b; ++i) sum += state.bands[static_cast<size_t>(i)];
        return sum / static_cast<float>(b - a);
    }

    void DrawSpectrum(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now) {
        constexpr double kSpecDur = 1.15;
        const bool recentlyDrawn = specLastDrawn_ >= 0.0 && (now - specLastDrawn_) < 0.25;
        float dt = recentlyDrawn ? static_cast<float>(now - specLastDrawn_) : 0.016f;
        dt = Clamp(dt, 0.001f, 0.05f);
        specLastDrawn_ = now;

        const size_t key = std::hash<std::wstring>{}(state.media.title) * 31u +
                           std::hash<std::wstring>{}(state.media.artist);
        if (!specInit_ || !recentlyDrawn) {
            specInit_ = true;
            specKey_ = key;
            specStart_ = -1.0;
            if (!recentlyDrawn) {
                std::fill(std::begin(specPeak_), std::end(specPeak_), 0.0f);
                std::fill(std::begin(specPeakVel_), std::end(specPeakVel_), 0.0f);
                specBassSlow_ = 0.0f;
                specKick_ = 0.0f;
            }
        } else if (key != specKey_ && !state.media.title.empty()) {
            const bool running = specStart_ >= 0.0 && (now - specStart_) < 0.35;
            specKey_ = key;

            if (!running) {
                specStart_ = now;
                specDir_ = 1.0f;
                if (lastSkipClickAt_ >= 0.0 && (now - lastSkipClickAt_) < 6.0) specDir_ = lastSkipDir_;

                for (float& v : specPeakVel_) v = 0.0f;
                for (int i = 0; i < kSpectrumBands; ++i) specPeak_[i] *= 0.6f;
            }
        }

        specT_ = -1.0f;
        if (specStart_ >= 0.0) {
            const float t = static_cast<float>((now - specStart_) / kSpecDur);
            if (t >= 1.0f) {
                specStart_ = -1.0;
            } else {
                specT_ = t;
                g_layoutDirty = true;
            }
        }


        const float bass = SpecBandRange(state, 0.0f, 4.0f);
        specBassSlow_ += (bass - specBassSlow_) * (1.0f - std::exp(-dt / 0.45f));
        const float beat = std::max(0.0f, bass - specBassSlow_ - 0.04f);
        specKick_ = std::max(specKick_ * std::exp(-dt / 0.18f), Clamp(beat * 3.2f, 0.0f, 1.0f));
        specBass_ += (bass - specBass_) * (1.0f - std::exp(-dt / 0.07f));
        specPhase_ += dt * (1.6f + 5.0f * specBass_ + 8.0f * specKick_);

        switch (settings.spectrumStyle) {
            case SpectrumStyle::Orb:    DrawSpectrumOrb(state, rect); break;
            case SpectrumStyle::Plasma: DrawSpectrumPlasma(state, rect); break;
            case SpectrumStyle::Led:    DrawSpectrumLed(state, rect, dt); break;
            default:                    DrawWaveform(state, rect); break;
        }
    }


    void DrawSpectrumOrb(const SharedState& state, D2D1_RECT_F rect) {
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const D2D1_POINT_2F c = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
        const float R = std::min(w, h) * 0.5f + 1.0f;
        const float r0 = R * 0.40f;

        const int kSpokes = R < 14.0f ? 16 : 24;
        const int half = kSpokes / 2;
        constexpr float kTwoPi = 6.28318531f;

        const float t = specT_;


        float lenScale = 1.0f, coreScale = 1.0f, ringShrink = 0.0f, spin = 0.0f;
        float burstAlpha = 0.0f, burstR = 0.0f;
        if (t >= 0.0f) {
            if (t < 0.28f) {
                const float u = SkipSmooth(t / 0.28f);
                lenScale = 1.0f - u;
                coreScale = 1.0f - 0.35f * u;
                ringShrink = 0.30f * u;
            } else {
                const float u = Clamp((t - 0.28f) / 0.72f, 0.0f, 1.0f);
                const float spring = 1.0f - std::exp(-6.0f * u) * std::cos(10.0f * u);
                lenScale = spring;
                coreScale = 1.0f + 0.55f * std::exp(-7.0f * u) * std::cos(6.0f * u);
                ringShrink = 0.30f * std::exp(-9.0f * u);
                spin += specDir_ * 4.2f * std::pow(1.0f - u, 3.0f);
                burstR = r0 + (R + 3.0f - r0) * SkipEaseInOut(u / 0.8f);
                burstAlpha = 0.75f * (1.0f - Clamp(u / 0.85f, 0.0f, 1.0f)) * (1.0f - Clamp(u / 0.85f, 0.0f, 1.0f));
            }
        }

        const float baseR = r0 * (1.0f - ringShrink);
        const float bassPulse = 0.18f * specBass_ + 0.22f * specKick_;

        EnsureRoundJoinStyle();
        const float strokeW = Clamp(kTwoPi * (baseR + 1.0f) / static_cast<float>(kSpokes) * 0.62f, 1.0f, R * 0.16f);


        accentBrush_->SetOpacity(0.25f + 0.35f * specBass_ + 0.25f * specKick_);
        const float shellR = baseR * (0.90f + 0.18f * bassPulse);
        target_->DrawEllipse(D2D1::Ellipse(c, shellR, shellR), accentBrush_.Get(), 0.8f);

        for (int k = 0; k < kSpokes; ++k) {
            const int m = k < half ? k : kSpokes - 1 - k;
            const float lo = static_cast<float>(m) * kSpectrumBands / half;
            float v = SpecBandRange(state, lo, lo + static_cast<float>(kSpectrumBands) / half);
            v = Clamp(v * 1.1f, 0.04f, 1.0f);

            float ls = lenScale;
            if (t >= 0.28f) {
                const float u = Clamp((t - 0.28f - 0.012f * m) / 0.72f, 0.0f, 1.0f);
                ls = 1.0f - std::exp(-6.0f * u) * std::cos(10.0f * u);
            }
            const float len = (R - baseR - 1.5f) * (0.10f + 0.90f * v) * Clamp(ls, 0.0f, 1.45f);

            const float a = spin + 1.5707963f + kTwoPi * (static_cast<float>(k) + 0.5f) / kSpokes;
            const float ca = std::cos(a), sa = std::sin(a);
            const float l = std::max(len, 0.6f);
            const D2D1_POINT_2F p0 = D2D1::Point2F(c.x + ca * (baseR + 1.0f), c.y + sa * (baseR + 1.0f));
            const D2D1_POINT_2F p1 = D2D1::Point2F(c.x + ca * (baseR + 1.0f + l), c.y + sa * (baseR + 1.0f + l));

            accentBrush_->SetOpacity(0.10f + 0.14f * v);
            target_->DrawLine(p0, p1, accentBrush_.Get(), strokeW * 2.0f, roundJoinStyle_.Get());
            accentBrush_->SetOpacity(0.45f + 0.55f * v);
            target_->DrawLine(p0, p1, accentBrush_.Get(), strokeW, roundJoinStyle_.Get());
        }


        accentBrush_->SetOpacity(0.95f);
        const float coreR = std::max(0.8f, baseR * 0.58f * coreScale * (1.0f + bassPulse));
        target_->FillEllipse(D2D1::Ellipse(c, coreR, coreR), accentBrush_.Get());
        ComPtr<ID2D1SolidColorBrush> hot;
        if (SUCCEEDED(target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.65f), &hot)) && hot) {
            hot->SetOpacity(0.55f + 0.35f * specKick_);
            target_->FillEllipse(D2D1::Ellipse(c, coreR * 0.45f, coreR * 0.45f), hot.Get());
        }

        if (burstAlpha > 0.01f) {
            accentBrush_->SetOpacity(burstAlpha);
            target_->DrawEllipse(D2D1::Ellipse(c, burstR, burstR), accentBrush_.Get(), 0.8f + 1.4f * burstAlpha);
        }
        accentBrush_->SetOpacity(1.0f);
    }


    void DrawSpectrumPlasma(const SharedState& state, D2D1_RECT_F rect) {
        constexpr int kPts = 34;
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float maxA = h * 0.46f;
        const float t = specT_;
        const float dir = specDir_;

        EnsureRoundJoinStyle();
        ComPtr<ID2D1SolidColorBrush> hot;
        target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.6f), &hot);


        const float front = t < 0.15f ? -0.4f : -0.4f + 1.9f * SkipEaseInOut((t - 0.15f) / 0.78f);

        for (int strand = 0; strand < 2; ++strand) {
            D2D1_POINT_2F pts[kPts];
            for (int i = 0; i < kPts; ++i) {
                const float xn = static_cast<float>(i) / (kPts - 1);
                const float xd = dir >= 0.0f ? xn : 1.0f - xn;

                float env = std::pow(std::max(0.0f, std::sin(3.14159265f * xn)), 0.7f);
                float band = SpecBandRange(state, xn * (kSpectrumBands - 1), xn * (kSpectrumBands - 1) + 1.5f);
                band = Clamp(0.10f + 0.95f * band + 0.25f * specKick_, 0.0f, 1.25f);

                float ignite = 1.0f, boost = 0.0f;
                if (t >= 0.0f) {
                    if (t < 0.15f) {
                        ignite = 1.0f - SkipSmooth(t / 0.15f);
                    } else {
                        ignite = SkipSmooth((front - xd) / 0.22f + 0.15f);
                        const float g = (xd - front) / 0.16f;
                        boost = 0.95f * std::exp(-g * g);
                    }
                }
                const float ph = specPhase_ + (strand ? 3.14159265f : 0.0f);
                const float wave = std::sin(xn * (7.0f + 4.0f * band) - ph) * 0.65f +
                                   std::sin(xn * 13.0f + ph * 0.6f) * 0.35f;
                const float A = maxA * env * (band * ignite + boost * env);
                pts[i] = D2D1::Point2F(rect.left + xn * w, cy + wave * A * (strand ? -1.0f : 1.0f));
            }
            ComPtr<ID2D1PathGeometry> path;
            if (FAILED(d2dFactory_->CreatePathGeometry(&path)) || !path) continue;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(path->Open(&sink)) || !sink) continue;
            sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddLines(pts + 1, kPts - 1);
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            if (FAILED(sink->Close())) continue;


            accentBrush_->SetOpacity(strand ? 0.16f : 0.22f);
            target_->DrawGeometry(path.Get(), accentBrush_.Get(), 4.2f, roundJoinStyle_.Get());
            accentBrush_->SetOpacity(strand ? 0.62f : 0.95f);
            target_->DrawGeometry(path.Get(), accentBrush_.Get(), strand ? 1.1f : 1.6f, roundJoinStyle_.Get());
            if (hot && !strand) {
                hot->SetOpacity(0.35f + 0.4f * specKick_);
                target_->DrawGeometry(path.Get(), hot.Get(), 0.6f, roundJoinStyle_.Get());
            }
        }


        if (t >= 0.15f && hot) {
            const float xd = Clamp(front, 0.0f, 1.0f);
            const float xn = dir >= 0.0f ? xd : 1.0f - xd;
            const float a = 1.0f - Clamp((t - 0.80f) / 0.2f, 0.0f, 1.0f);
            if (front > -0.1f && front < 1.15f) {
                hot->SetOpacity(0.85f * a);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + xn * w, cy), 2.2f, 2.2f), hot.Get());
                accentBrush_->SetOpacity(0.28f * a);
                target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(rect.left + xn * w, cy), 5.5f, 5.5f), accentBrush_.Get());
            }
        }
        accentBrush_->SetOpacity(1.0f);
    }


    void DrawSpectrumLed(const SharedState& state, D2D1_RECT_F rect, float dt) {
        const float w = rect.right - rect.left, h = rect.bottom - rect.top;
        const float colGap = 1.8f, colW = 2.6f;
        const int cols = std::clamp(static_cast<int>((w + colGap) / (colW + colGap)), 3, 14);
        const float cw = (w - colGap * (cols - 1)) / cols;
        const int rows = std::clamp(static_cast<int>(h / 3.6f), 4, 8);
        const float cellGap = 1.0f;
        const float ch = (h - cellGap * (rows - 1)) / rows;
        const float t = specT_;
        const float dir = specDir_;

        ComPtr<ID2D1SolidColorBrush> hot;
        target_->CreateSolidColorBrush(MixColor(material_.accent, D2D1::ColorF(1, 1, 1, 1), 0.7f), &hot);


        const float travel = static_cast<float>(cols) + 4.0f;
        const float scan = t < 0.0f ? -10.0f : -1.5f + travel * SkipEaseInOut(t / 0.82f);

        for (int c = 0; c < cols; ++c) {
            const int slot = dir >= 0.0f ? c : cols - 1 - c;


            const size_t wfSize = state.waveform.size();
            const size_t wfOffset = static_cast<size_t>(cols - c) * 3;
            const size_t wfSrc = (state.waveformWrite + wfSize * 2 - wfOffset) % wfSize;
            float v = Clamp(state.waveform[wfSrc], 0.03f, 1.0f);


            float& pk = specPeak_[c];
            float& pv = specPeakVel_[c];
            if (v >= pk) { pk = v; pv = 0.0f; }
            else { pv += 2.4f * dt; pk = std::max(v, pk - pv * dt); }

            float colAlpha = 1.0f, flash = 0.0f;
            if (t >= 0.0f) {
                const float d = scan - static_cast<float>(slot);
                if (d < 0.0f) {
                    colAlpha = 0.35f;
                } else {
                    flash = Clamp(1.0f - d / 3.2f, 0.0f, 1.0f);
                    colAlpha = 0.35f + 0.65f * SkipSmooth(d / 1.2f);
                    if (d < 1.6f) { pk = std::min(pk, 0.0f + v); }
                }
            }

            const float x = rect.left + c * (cw + colGap);
            const int lit = static_cast<int>(std::round(v * rows));
            const int cap = std::clamp(static_cast<int>(std::round(pk * rows)) - 1, 0, rows - 1);
            for (int r = 0; r < rows; ++r) {
                const float yb = rect.bottom - r * (ch + cellGap);
                D2D1_RECT_F cell = D2D1::RectF(x, yb - ch, x + cw, yb);
                const float rr = std::min(cw, ch) * 0.35f;
                const float topness = rows > 1 ? static_cast<float>(r) / (rows - 1) : 0.0f;
                if (flash > 0.0f) {

                    ID2D1SolidColorBrush* b = (hot && flash > 0.7f && r >= rows / 2) ? hot.Get() : accentBrush_.Get();
                    b->SetOpacity(Clamp(0.25f + 0.75f * flash, 0.0f, 1.0f) * (0.6f + 0.4f * (1.0f - topness)));
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), b);
                } else if (r < lit) {
                    accentBrush_->SetOpacity((0.50f + 0.45f * topness) * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), accentBrush_.Get());
                } else if (r == cap && cap >= lit && pk > 0.05f && hot) {
                    hot->SetOpacity(0.9f * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), hot.Get());
                } else {
                    accentBrush_->SetOpacity(0.09f * colAlpha);
                    target_->FillRoundedRectangle(D2D1::RoundedRect(cell, rr, rr), accentBrush_.Get());
                }
            }
        }
        accentBrush_->SetOpacity(1.0f);
    }


    void DrawLevelBanner(D2D1_RECT_F rect, const wchar_t* glyph, const std::wstring& label,
                         const wchar_t* value, float pct, bool drained) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), raisedStrongBrush_.Get());

        textBrush_->SetOpacity(0.95f);

        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 14;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 13.0f, rect.right - 58, cy + 3.0f);
        mutedBrush_->SetOpacity(0.50f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        D2D1_RECT_F valueRect = D2D1::RectF(rect.right - 58, cy - 13.0f, rect.right - 14, cy + 3.0f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), smallTextFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);

        D2D1_RECT_F track = D2D1::RectF(tx, cy + 7.0f, rect.right - 14, cy + 12.0f);
        if (drained) {
            ComPtr<ID2D1SolidColorBrush> trackBrush;
            if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(track, 2.5f, 2.5f), trackBrush.Get());
            }
            D2D1_RECT_F fill = D2D1::RectF(track.left, track.top,
                                           track.left + (track.right - track.left) * pct,
                                           track.bottom);
            ComPtr<ID2D1SolidColorBrush> dim;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.textSecondary, 0.35f), &dim)) && dim) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 2.5f, 2.5f), dim.Get());
            }
        } else {
            DrawAccentTrack(track, pct, 2.5f);
        }
        accentBrush_->SetOpacity(1.0f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawBrightness(const SharedState& state, D2D1_RECT_F rect) {
        wchar_t value[32] = {};
        swprintf_s(value, L"%d%%", state.brightness.percent);
        DrawLevelBanner(rect, L"\uE706", Loc(L"Brightness"), value,
                        Clamp(state.brightness.percent / 100.0f, 0.0f, 1.0f), false);
    }

    void DrawAlbumArt(const MediaSnapshot& media, D2D1_RECT_F rect, double now, float radius = 9.0f, bool drawBadge = true) {
        ComPtr<ID2D1Geometry> mask = GetShapeGeometry(rect, radius, false);
        ID2D1Layer* layer = AcquireLayer();
        const bool roundedClip = mask && layer;
        if (roundedClip) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get()), layer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        if (media.art) {
            EnsureArtBitmap(media);

            D2D1_RECT_F dst = D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom);
            target_->DrawBitmap(artBitmap_.Get(), dst, 1.0f,
                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else {
            accentBrush_->SetOpacity(0.24f);
            target_->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius), accentBrush_.Get());
            accentBrush_->SetOpacity(1.0f);
            if (media.sourceIcon) {
                D2D1_RECT_F iconRect = D2D1::RectF(rect.left + 11, rect.top + 11,
                                                  rect.right - 11, rect.bottom - 11);
                DrawBitmapPixels(*media.sourceIcon, iconRect, mediaSourceIconBitmap_,
                                 mediaSourceIconGeneration_, 0.95f);
            } else {
                target_->DrawTextW(media.sourceBadge.empty() ? L"\u25b6" : media.sourceBadge.c_str(),
                                   static_cast<UINT32>(media.sourceBadge.empty() ? 1 : media.sourceBadge.size()),
                                   textFormat_.Get(), rect, textBrush_.Get());
            }
        }

        if (drawBadge && media.sourceIcon && artBadgeAlpha_ > 0.01f) {
            D2D1_RECT_F badge = D2D1::RectF(rect.right - 24, rect.bottom - 22,
                                           rect.right - 3, rect.bottom - 3);
            DrawCircularBitmapPixels(*media.sourceIcon,
                                     D2D1::Point2F((badge.left + badge.right) * 0.5f,
                                                   (badge.top + badge.bottom) * 0.5f),
                                     9.5f, mediaSourceIconBitmap_,
                                     mediaSourceIconGeneration_, 0.98f * artBadgeAlpha_);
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


    void DrawRoundedBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F badge,
                                 float cornerRadius,
                                 ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                 float opacity = 1.0f) {
        if (pixels.bgra.empty()) return;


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


    void DrawCoverFitBitmapPixels(const BitmapPixels& pixels, D2D1_RECT_F badge,
                                  float cornerRadius,
                                  ComPtr<ID2D1Bitmap>& cache, uint64_t& cachedGeneration,
                                  float opacity = 1.0f) {
        if (pixels.bgra.empty() || !pixels.width || !pixels.height) return;

        const float pad = 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(badge.left + pad, badge.top + pad,
                                           badge.right - pad, badge.bottom - pad);
        const float innerR = std::max(0.0f, cornerRadius - pad);
        const float boxW = iconRect.right - iconRect.left;
        const float boxH = iconRect.bottom - iconRect.top;
        if (boxW <= 0.0f || boxH <= 0.0f) return;

        const float srcAspect = static_cast<float>(pixels.width) / static_cast<float>(pixels.height);
        const float boxAspect = boxW / boxH;
        float drawW = boxW;
        float drawH = boxH;
        if (srcAspect > boxAspect) {
            drawH = boxH;
            drawW = boxH * srcAspect;
        } else {
            drawW = boxW;
            drawH = boxW / srcAspect;
        }
        const float cx = (iconRect.left + iconRect.right) * 0.5f;
        const float cy = (iconRect.top + iconRect.bottom) * 0.5f;
        D2D1_RECT_F drawRect = D2D1::RectF(cx - drawW * 0.5f, cy - drawH * 0.5f,
                                           cx + drawW * 0.5f, cy + drawH * 0.5f);

        ComPtr<ID2D1RoundedRectangleGeometry> mask;
        d2dFactory_->CreateRoundedRectangleGeometry(
            D2D1::RoundedRect(iconRect, innerR, innerR), &mask);
        ComPtr<ID2D1Layer> layer;
        target_->CreateLayer(nullptr, &layer);

        if (mask && layer) {
            target_->PushLayer(
                D2D1::LayerParameters(iconRect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                layer.Get());
            DrawBitmapPixels(pixels, drawRect, cache, cachedGeneration, opacity);
            target_->PopLayer();
        } else {
            DrawBitmapPixels(pixels, drawRect, cache, cachedGeneration, opacity);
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
        target_->CreateSolidColorBrush(material_.hairline, &border);
        if (border) {
            target_->DrawEllipse(D2D1::Ellipse(center, radius, radius), border.Get(), 1.0f);
        }
    }

    void DrawMarqueeText(const std::wstring& text, D2D1_RECT_F rect, IDWriteTextFormat* format,
                         ID2D1Brush* brush, double now, float speed, MarqueeLayoutCache& cache) {
        if (!format || !brush || text.empty()) {
            return;
        }

        const float wrapHeight = rect.bottom - rect.top;


        if (cache.text != text || cache.format != format ||
            std::fabs(cache.wrapWidth - wrapHeight) > 0.01f || !cache.layout) {
            cache.layout.Reset();
            dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                             format, 2000.0f, wrapHeight, &cache.layout);
            cache.text = text;
            cache.format = format;
            cache.wrapWidth = wrapHeight;
            cache.metrics = {};
            if (cache.layout) {
                cache.layout->GetMetrics(&cache.metrics);
            }
        }

        if (!cache.layout) {
            return;
        }

        const float available = rect.right - rect.left;

        D2D1_RECT_F clipRect = rect;
        clipRect.top -= 10.0f;
        clipRect.bottom += 10.0f;
        target_->PushAxisAlignedClip(clipRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        if (cache.metrics.widthIncludingTrailingWhitespace <= available) {
            target_->DrawTextLayout(D2D1::Point2F(rect.left, rect.top), cache.layout.Get(), brush,
                                    D2D1_DRAW_TEXT_OPTIONS_NONE);
        } else {
            const float cycle = cache.metrics.widthIncludingTrailingWhitespace + 38.0f;
            const float offset = std::fmod(static_cast<float>(now) * speed, cycle);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset, rect.top), cache.layout.Get(),
                                    brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
            target_->DrawTextLayout(D2D1::Point2F(rect.left - offset + cycle, rect.top),
                                    cache.layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
        target_->PopAxisAlignedClip();
    }

    void DrawWaveform(const SharedState& state, D2D1_RECT_F rect) {
        const float gap = 2.5f;
        const float minBarWidth = 2.0f;
        const float availableW = rect.right - rect.left;
        size_t count = std::max<size_t>(1, static_cast<size_t>((availableW + gap) / (minBarWidth + gap)));
        count = std::min<size_t>(count, 32);

        const float barWidth = (availableW - gap * (count - 1)) / count;
        const float centerY = (rect.top + rect.bottom) * 0.5f;
        const float maxH = (rect.bottom - rect.top) * 0.86f;


        const size_t step = 4;

        const float t = specT_;
        for (size_t i = 0; i < count; ++i) {
            const size_t offset = (count - i) * step;
            const size_t source = (state.waveformWrite + state.waveform.size() - offset) %
                                  state.waveform.size();
            const float amp = Clamp(state.waveform[source], 0.03f, 1.0f);
            float h = std::max(3.0f, amp * maxH);
            float glow = 0.0f;


            if (t >= 0.0f && count > 1) {
                float f = static_cast<float>(i) / static_cast<float>(count - 1);
                if (specDir_ < 0.0f) f = 1.0f - f;
                const float u = (t - 0.34f * f) / 0.66f;
                float scale = 1.0f;
                if (u < 0.0f) {
                    scale = 1.0f;
                } else if (u < 0.22f) {
                    scale = 1.0f - SkipSmooth(u / 0.22f);
                } else {
                    const float v = Clamp((u - 0.22f) / 0.78f, 0.0f, 1.0f);
                    scale = 1.0f - std::exp(-5.5f * v) * std::cos(9.5f * v);
                    glow = std::exp(-6.0f * v);
                }
                h = std::max(2.0f, h * Clamp(scale, 0.0f, 1.5f));
            }

            const float x = rect.left + i * (barWidth + gap);
            D2D1_RECT_F bar = D2D1::RectF(x, centerY - h * 0.5f, x + barWidth, centerY + h * 0.5f);
            accentBrush_->SetOpacity(Clamp(0.45f + 0.5f * amp + 0.35f * glow, 0.0f, 1.0f));
            target_->FillRoundedRectangle(D2D1::RoundedRect(bar, barWidth * 0.5f, barWidth * 0.5f),
                                         accentBrush_.Get());
        }
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawCountdownProgress(float left, float right, float bottom, float progress) {
        if (!g_settings.statusCountdownProgress) return;
        const float h = 2.5f;
        D2D1_RECT_F track = D2D1::RectF(left, bottom - h, right, bottom);
        ComPtr<ID2D1SolidColorBrush> trackBrush;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.08f), &trackBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(track, 1.25f, 1.25f), trackBrush.Get());
        D2D1_RECT_F fill = D2D1::RectF(track.left, track.top,
                                       track.left + (track.right - track.left) * Clamp(progress, 0.0f, 1.0f),
                                       track.bottom);
        accentBrush_->SetOpacity(0.70f);
        target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 1.25f, 1.25f), accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);
    }

    void DrawClipboard(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 40.0f || rect.right - rect.left < 100.0f) return;
        const double now = NowSeconds();
        const float ttl = 2.5f;
        const float remaining = Clamp(static_cast<float>(state.clipboard.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;

        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14.0f, cy - badgeSz * 0.5f,
                                        rect.left + 14.0f + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        if (state.clipboard.image && state.clipboard.imagePreview) {
            DrawCoverFitBitmapPixels(*state.clipboard.imagePreview,
                                     badge, br,
                                     clipboardImageBitmap_,
                                     clipboardImageGeneration_, 1.0f);
        } else if (state.clipboard.appIcon) {
            DrawRoundedBitmapPixels(*state.clipboard.appIcon,
                                    badge, br,
                                    clipboardIconBitmap_,
                                    clipboardIconGeneration_, 0.96f);
        } else {
            const wchar_t* glyph = state.clipboard.image
                ? (usingFluentIcons_ ? L"\uE91B" : L"\uE114")
                : (usingFluentIcons_ ? L"\uF0E3" : L"\uE8C8");
            textBrush_->SetOpacity(0.95f);

            if (iconFormat_) {
                iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                target_->DrawTextW(glyph,
                                   static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }

            textBrush_->SetOpacity(0.90f);
        }

        const float tx = badge.right + 14.0f;
        const bool showBar = g_settings.statusCountdownProgress;
        D2D1_RECT_F titleRect = showBar
            ? D2D1::RectF(tx, cy - 18.0f, rect.right - 14.0f, cy - 2.0f)
            : D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        mutedBrush_->SetOpacity(0.48f);
        const std::wstring clipTitle =
            state.clipboard.appName.empty()
                ? (state.clipboard.image ? std::wstring(L"Image copied") : std::wstring(L"Clipboard"))
                : state.clipboard.appName + L"  \u00b7  Clipboard";
        target_->DrawTextW(clipTitle.c_str(), static_cast<UINT32>(clipTitle.size()),
                           smallTextFormat_.Get(), titleRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        D2D1_RECT_F textRect = showBar
            ? D2D1::RectF(tx, cy - 2.0f, rect.right - 14.0f, cy + 15.0f)
            : D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        DrawMarqueeText(state.clipboard.text.empty() ? std::wstring(Loc(L"Copied")) : state.clipboard.text,
                        textRect, textFormat_.Get(), textBrush_.Get(), now, 34.0f, marqueeClipboardCache_);

        DrawCountdownProgress(tx, rect.right - 14.0f, rect.bottom - 6.0f, progress);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawNotification(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 48.0f || rect.right - rect.left < 120.0f) return;
        const double now = NowSeconds();
        const float ttl = 4.0f;
        const float remaining = Clamp(static_cast<float>(state.notification.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;

        const float cy = (rect.top + rect.bottom) * 0.5f;

        const float iconSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - iconSz * 0.5f,
                                        rect.left + 14 + iconSz, cy + iconSz * 0.5f);
        const float br = iconSz * 0.35f;


        ComPtr<ID2D1SolidColorBrush> plateBrush;
        target_->CreateSolidColorBrush(material_.raisedStrong, &plateBrush);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), plateBrush.Get());

        if (state.notification.icon) {
            DrawRoundedBitmapPixels(*state.notification.icon, badge, br,
                                    notificationIconBitmap_, notificationIconGeneration_, 1.0f);


            ComPtr<ID2D1SolidColorBrush> badgeColor;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f), &badgeColor);

            const float dotR = iconSz * 0.13f;
            const float dotX = badge.right - dotR * 0.5f;
            const float dotY = badge.top + dotR * 0.5f;

            target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, dotY), dotR, dotR), badgeColor.Get());

            ComPtr<ID2D1SolidColorBrush> badgeBorder;
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.95f), &badgeBorder);
            target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(dotX, dotY), dotR, dotR), badgeBorder.Get(), 0.9f);
        } else {
            const wchar_t* glyph = usingFluentIcons_ ? L"\uEA8F" : L"\uE7E7";
            textBrush_->SetOpacity(0.95f);
            if (iconFormat_) {
                iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                target_->DrawTextW(glyph,
                                   static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                                   textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
            textBrush_->SetOpacity(0.90f);
        }

        const float tx = badge.right + 14.0f;
        const bool showBar = g_settings.statusCountdownProgress;
        D2D1_RECT_F appRect = showBar
            ? D2D1::RectF(tx, cy - 18.0f, rect.right - 14.0f, cy - 2.0f)
            : D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        mutedBrush_->SetOpacity(0.75f);
        target_->DrawTextW(state.notification.app.c_str(),
                           static_cast<UINT32>(state.notification.app.size()),
                           smallTextFormat_.Get(), appRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        D2D1_RECT_F titleRect = showBar
            ? D2D1::RectF(tx, cy - 2.0f, rect.right - 14.0f, cy + 15.0f)
            : D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        textBrush_->SetOpacity(0.95f);
        DrawMarqueeText(state.notification.title.empty() ? L"Notification" : state.notification.title,
                        titleRect, textFormat_.Get(), textBrush_.Get(), now, 28.0f, marqueeNotificationCache_);
        textBrush_->SetOpacity(0.90f);

        DrawCountdownProgress(tx, rect.right - 14.0f, rect.bottom - 6.0f, progress);
        mutedBrush_->SetOpacity(0.50f);
    }

    void DrawVolume(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const bool muted = state.volume.muted || state.volume.percent == 0;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const wchar_t* glyph = muted ? L"\uE74F" : (usingFluentIcons_ ? L"\uE767" : L"\uE993");
        textBrush_->SetOpacity(0.95f);

        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);

            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        const float tx = badge.right + 14;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 13.0f, rect.right - 58, cy + 3.0f);
        mutedBrush_->SetOpacity(0.50f);
        const std::wstring deviceLabel =
            state.volume.deviceName.empty() ? std::wstring(Loc(L"Volume")) : state.volume.deviceName;
        target_->DrawTextW(deviceLabel.c_str(), static_cast<UINT32>(deviceLabel.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        wchar_t value[32] = {};
        if (muted) {
            wcscpy_s(value, ARRAYSIZE(value), Loc(L"Muted"));
        } else {
            swprintf_s(value, L"%d%%", state.volume.percent);
        }
        D2D1_RECT_F valueRect = D2D1::RectF(rect.right - 58, cy - 13.0f, rect.right - 14, cy + 3.0f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), smallTextFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);

        D2D1_RECT_F track = D2D1::RectF(tx, cy + 7.0f, rect.right - 14, cy + 12.0f);

        const float pct = Clamp(state.volume.displayPercent / 100.0f, 0.0f, 1.0f);
        if (muted) {

            ComPtr<ID2D1SolidColorBrush> trackBrush;
            if (SUCCEEDED(target_->CreateSolidColorBrush(material_.raisedStrong, &trackBrush)) && trackBrush) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(track, 2.5f, 2.5f), trackBrush.Get());
            }
            D2D1_RECT_F fill = D2D1::RectF(track.left, track.top,
                                           track.left + (track.right - track.left) * pct,
                                           track.bottom);
            ComPtr<ID2D1SolidColorBrush> dim;
            if (SUCCEEDED(target_->CreateSolidColorBrush(
                    WithAlpha(material_.textSecondary, 0.35f), &dim)) && dim) {
                target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 2.5f, 2.5f), dim.Get());
            }
        } else {
            DrawAccentTrack(track, pct, 2.5f);
        }
        accentBrush_->SetOpacity(1.0f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawTimer(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const double now = NowSeconds();
        double remaining = state.timer.justFinished
            ? 0.0
            : (state.timer.running ? std::max(0.0, state.timer.endsAt - now)
                                    : state.timer.remainingAtPause);
        const int totalSec = state.timer.totalSeconds > 0 ? state.timer.totalSeconds : 1;
        const float progress = state.timer.justFinished
            ? 1.0f
            : Clamp(1.0f - static_cast<float>(remaining / totalSec), 0.0f, 1.0f);

        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const float ringR = badgeSz * 0.30f;
        D2D1_POINT_2F ringCenter = D2D1::Point2F((badge.left + badge.right) * 0.5f,
                                                  (badge.top + badge.bottom) * 0.5f);
        ComPtr<ID2D1SolidColorBrush> ringTrack;
        target_->CreateSolidColorBrush(material_.raisedStrong, &ringTrack);
        target_->DrawEllipse(D2D1::Ellipse(ringCenter, ringR, ringR), ringTrack.Get(), 2.0f);

        ComPtr<ID2D1PathGeometry> geometry;
        d2dFactory_->CreatePathGeometry(&geometry);
        ComPtr<ID2D1GeometrySink> sink;
        geometry->Open(&sink);
        const float start = -3.14159265f * 0.5f;
        const float sweep = 2.0f * 3.14159265f * progress;
        const int segments = std::max(2, static_cast<int>(40 * progress));
        auto pointAt = [&](float a) {
            return D2D1::Point2F(ringCenter.x + std::cos(a) * ringR,
                                  ringCenter.y + std::sin(a) * ringR);
        };
        sink->BeginFigure(pointAt(start), D2D1_FIGURE_BEGIN_HOLLOW);
        for (int i = 1; i <= segments; ++i) {
            sink->AddLine(pointAt(start + sweep * i / segments));
        }
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();

        ComPtr<ID2D1SolidColorBrush> ringFg;
        D2D1_COLOR_F fgColor = state.timer.isBreak
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f, 0.58f, 0.0f, 1.0f);
        if (state.timer.justFinished) {
            fgColor = D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f);
        }
        target_->CreateSolidColorBrush(fgColor, &ringFg);
        target_->DrawGeometry(geometry.Get(), ringFg.Get(), 2.4f);

        if (state.timer.active && !state.timer.running) {
            ComPtr<ID2D1SolidColorBrush> pauseBrush;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.9f), &pauseBrush);
            const float h = ringR * 0.7f;
            target_->FillRectangle(
                D2D1::RectF(ringCenter.x - 2.6f, ringCenter.y - h * 0.5f,
                            ringCenter.x - 0.8f, ringCenter.y + h * 0.5f), pauseBrush.Get());
            target_->FillRectangle(
                D2D1::RectF(ringCenter.x + 0.8f, ringCenter.y - h * 0.5f,
                            ringCenter.x + 2.6f, ringCenter.y + h * 0.5f), pauseBrush.Get());
        }

        const float tx = badge.right + 14;
        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = state.timer.justFinished
            ? (state.timer.isBreak ? L"Break Complete" : L"Focus Complete")
            : (state.timer.isBreak ? Loc(L"Break Timer") : Loc(L"Focus Timer"));
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        wchar_t value[32] = {};
        int rem = static_cast<int>(std::ceil(remaining));
        swprintf_s(value, L"%d:%02d", rem / 60, rem % 60);
        D2D1_RECT_F valueRect = D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawCapsLock(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 110.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const wchar_t* glyph = nullptr;
        std::wstring label;
        bool isOn = false;

        if (state.capsLock.isNumEvent) {
            glyph = L"1";
            label = Loc(L"Num Lock");
            isOn = state.capsLock.numOn;
        } else {
            glyph = L"A";
            label = Loc(L"Caps Lock");
            isOn = state.capsLock.capsOn;
        }


        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), clockFormat_.Get(), badge,
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);


        ComPtr<ID2D1SolidColorBrush> ledBrush;
        D2D1_COLOR_F ledColor = isOn
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f,  1.0f,  1.0f,  0.22f);
        target_->CreateSolidColorBrush(ledColor, &ledBrush);

        const float ledR = 2.2f;
        D2D1_POINT_2F ledCenter = D2D1::Point2F(badge.right - 5.5f, badge.top + 5.5f);
        target_->FillEllipse(D2D1::Ellipse(ledCenter, ledR, ledR), ledBrush.Get());


        const float tx = badge.right + 14.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 9.0f, rect.right - 46.0f, cy + 11.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           textFormat_.Get(), labelRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);


        std::wstring status = isOn ? Loc(L"On") : Loc(L"Off");
        D2D1_RECT_F statusRect = D2D1::RectF(rect.right - 44.0f, cy - 9.0f, rect.right - 14.0f, cy + 11.0f);
        if (isOn) {
            textBrush_->SetOpacity(0.95f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            mutedBrush_->SetOpacity(0.75f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }

    void DrawDevice(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 100.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const bool connected = (state.device.eventType == DeviceEventType::Connected);


        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const wchar_t* glyph = usingFluentIcons_ ? L"\uECF0" : L"\uE88E";
        textBrush_->SetOpacity(0.95f);
        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }
        textBrush_->SetOpacity(0.90f);

        ComPtr<ID2D1SolidColorBrush> dotBrush;
        D2D1_COLOR_F dotColor = connected
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f,  0.27f, 0.22f, 1.0f);
        target_->CreateSolidColorBrush(dotColor, &dotBrush);

        D2D1_POINT_2F dotCenter = D2D1::Point2F(badge.right - 4.5f, badge.bottom - 4.5f);
        target_->FillEllipse(D2D1::Ellipse(dotCenter, 4.5f, 4.5f), dotBrush.Get());

        const float tx = badge.right + 14.0f;
        const bool showBar = g_settings.statusCountdownProgress;
        const double now = NowSeconds();
        const float ttl = 3.0f;
        const float remaining = Clamp(static_cast<float>(state.device.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;

        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = connected ? L"Device Connected" : L"Device Removed";
        D2D1_RECT_F labelRect = showBar
            ? D2D1::RectF(tx, cy - 18.0f, rect.right - 14.0f, cy - 2.0f)
            : D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        textBrush_->SetOpacity(0.95f);
        const std::wstring& name = state.device.deviceName.empty()
            ? (state.device.isBluetoothLike ? std::wstring(L"Bluetooth") : std::wstring(L"USB Device"))
            : state.device.deviceName;
        D2D1_RECT_F nameRect = showBar
            ? D2D1::RectF(tx, cy - 2.0f, rect.right - 14.0f, cy + 15.0f)
            : D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        target_->DrawTextW(name.c_str(), static_cast<UINT32>(name.size()),
                           textFormat_.Get(), nameRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);

        DrawCountdownProgress(tx, rect.right - 14.0f, rect.bottom - 6.0f, progress);
        mutedBrush_->SetOpacity(0.58f);
    }

    void DrawDoNotDisturb(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 110.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14.0f, cy - badgeSz * 0.5f,
                                        rect.left + 14.0f + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        const bool isOn = state.doNotDisturb.enabled;
        const wchar_t* glyph = isOn ? L"\uE7ED" : L"\uEA8F";
        textBrush_->SetOpacity(0.95f);
        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }

        ComPtr<ID2D1SolidColorBrush> ledBrush;
        D2D1_COLOR_F ledColor = isOn
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f,  1.0f,  1.0f,  0.22f);
        target_->CreateSolidColorBrush(ledColor, &ledBrush);

        const float ledR = 2.2f;
        D2D1_POINT_2F ledCenter = D2D1::Point2F(badge.right - 5.5f, badge.top + 5.5f);
        target_->FillEllipse(D2D1::Ellipse(ledCenter, ledR, ledR), ledBrush.Get());

        const float tx = badge.right + 14.0f;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 9.0f, rect.right - 46.0f, cy + 11.0f);
        textBrush_->SetOpacity(0.95f);
        std::wstring label = Loc(L"Do Not Disturb");
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           textFormat_.Get(), labelRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        std::wstring status = isOn ? Loc(L"On") : Loc(L"Off");
        D2D1_RECT_F statusRect = D2D1::RectF(rect.right - 44.0f, cy - 9.0f, rect.right - 14.0f, cy + 11.0f);
        if (isOn) {
            textBrush_->SetOpacity(0.95f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        } else {
            mutedBrush_->SetOpacity(0.75f);
            target_->DrawTextW(status.c_str(), static_cast<UINT32>(status.size()), textFormat_.Get(),
                               statusRect, mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }

        const double now = NowSeconds();
        const float ttl = 3.0f;
        const float remaining = Clamp(static_cast<float>(state.doNotDisturb.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;
        DrawCountdownProgress(tx, rect.right - 14.0f, rect.bottom - 4.0f, progress);
        mutedBrush_->SetOpacity(0.58f);
        textBrush_->SetOpacity(0.90f);
    }

    void DrawBluetoothCategoryIcon(D2D1_RECT_F badge, BluetoothDeviceCategory category) {
        const wchar_t* glyph = L"\uE702";
        switch (category) {
            case BluetoothDeviceCategory::Headphones:
                glyph = L"\uE7F6";
                break;
            case BluetoothDeviceCategory::Speaker:
                glyph = L"\uE7F5";
                break;
            case BluetoothDeviceCategory::Mouse:
                glyph = L"\uE962";
                break;
            case BluetoothDeviceCategory::Keyboard:
                glyph = L"\uE92E";
                break;
            case BluetoothDeviceCategory::Phone:
                glyph = L"\uE8EA";
                break;
            case BluetoothDeviceCategory::Generic:
            default:
                glyph = L"\uE702";
                break;
        }

        textBrush_->SetOpacity(0.95f);
        if (iconFormat_) {
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            target_->DrawTextW(glyph, static_cast<UINT32>(wcslen(glyph)), iconFormat_.Get(), badge,
                               textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            iconFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            iconFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        }
        textBrush_->SetOpacity(0.90f);
    }

    void DrawBluetoothDevice(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const double now = NowSeconds();
        const float ttl = 4.0f;
        const float remaining = Clamp(static_cast<float>(state.bluetoothDevice.expiresAt - now), 0.0f, ttl);
        const float progress = remaining / ttl;

        const bool connected = state.bluetoothDevice.connected;
        const int battery = state.bluetoothDevice.batteryPercent;
        const bool hasBattery = g_settings.bluetoothShowBattery && battery >= 0;

        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());

        DrawBluetoothCategoryIcon(badge, state.bluetoothDevice.category);

        ComPtr<ID2D1SolidColorBrush> dotBrush;
        D2D1_COLOR_F dotColor = connected
            ? D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f)
            : D2D1::ColorF(1.0f, 0.27f, 0.22f, 1.0f);
        target_->CreateSolidColorBrush(dotColor, &dotBrush);
        D2D1_POINT_2F dotCenter = D2D1::Point2F(badge.right - 4.5f, badge.bottom - 4.5f);
        target_->FillEllipse(D2D1::Ellipse(dotCenter, 4.5f, 4.5f), dotBrush.Get());

        const float tx = badge.right + 14.0f;
        const bool showBar = g_settings.statusCountdownProgress;
        const float rightEdge = hasBattery ? rect.right - 62.0f : rect.right - 14.0f;

        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = std::wstring(Loc(L"Bluetooth")) + L" " + (connected ? Loc(L"Connected") : Loc(L"Disconnected"));
        D2D1_RECT_F labelRect = showBar
            ? D2D1::RectF(tx, cy - 18.0f, rightEdge, cy - 2.0f)
            : D2D1::RectF(tx, cy - 16.0f, rightEdge, cy - 1.0f);
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        textBrush_->SetOpacity(0.95f);
        const std::wstring& name = state.bluetoothDevice.deviceName.empty()
            ? std::wstring(L"Bluetooth Device")
            : state.bluetoothDevice.deviceName;
        D2D1_RECT_F nameRect = showBar
            ? D2D1::RectF(tx, cy - 2.0f, rightEdge, cy + 15.0f)
            : D2D1::RectF(tx, cy - 1.0f, rightEdge, cy + 16.0f);
        target_->DrawTextW(name.c_str(), static_cast<UINT32>(name.size()),
                           textFormat_.Get(), nameRect, textBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        if (hasBattery) {
            const float colCenter = rect.right - 31.0f;
            const float bw = 16.0f;
            const float bh = 8.5f;
            const float nubW = 1.6f;
            const float totalW = bw + nubW;
            const float batLeft = colCenter - totalW * 0.5f;
            const float batY = showBar ? cy - 10.0f : cy - 9.0f;

            D2D1_RECT_F batRect = D2D1::RectF(batLeft, batY - bh * 0.5f,
                                              batLeft + bw, batY + bh * 0.5f);
            ComPtr<ID2D1SolidColorBrush> batBorder;
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.75f), &batBorder);
            target_->DrawRoundedRectangle(D2D1::RoundedRect(batRect, 1.5f, 1.5f), batBorder.Get(), 1.2f);
            D2D1_RECT_F nub = D2D1::RectF(batRect.right, batY - 2.0f, batRect.right + nubW, batY + 2.0f);
            target_->FillRectangle(nub, batBorder.Get());

            const float pct = Clamp(battery / 100.0f, 0.0f, 1.0f);
            D2D1_RECT_F fill = D2D1::RectF(batRect.left + 1.5f, batRect.top + 1.5f,
                                           batRect.left + 1.5f + (bw - 3.0f) * pct, batRect.bottom - 1.5f);
            ComPtr<ID2D1SolidColorBrush> fillBrush;
            D2D1_COLOR_F fillColor = battery <= 20 ? D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f)
                                                    : D2D1::ColorF(1, 1, 1, 0.92f);
            target_->CreateSolidColorBrush(fillColor, &fillBrush);
            target_->FillRoundedRectangle(D2D1::RoundedRect(fill, 0.8f, 0.8f), fillBrush.Get());

            wchar_t pctBuf[16] = {};
            swprintf_s(pctBuf, L"%d%%", battery);
            D2D1_RECT_F pctRect = showBar
                ? D2D1::RectF(colCenter - 25.0f, cy - 2.0f, colCenter + 25.0f, cy + 14.0f)
                : D2D1::RectF(colCenter - 25.0f, cy - 1.0f, colCenter + 25.0f, cy + 15.0f);
            textBrush_->SetOpacity(0.85f);
            if (smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                target_->DrawTextW(pctBuf, static_cast<UINT32>(wcslen(pctBuf)), smallTextFormat_.Get(),
                                   pctRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        }

        DrawCountdownProgress(tx, rect.right - 14.0f, rect.bottom - 6.0f, progress);
        mutedBrush_->SetOpacity(0.58f);
        textBrush_->SetOpacity(0.90f);
    }


   public:


    float MeasureLookupCard(const SharedState& state, const Settings& settings) {
        const LookupSnapshot& lk = state.lookup;
        if (lk.status == LookupStatus::Search) {
            const std::vector<LookupRow> rows = BuildLookupRows(state.lookupRecent, g_lookupUi);
            return LookupLayout::SearchHeight(static_cast<int>(rows.size()),
                                              LookupHasHeader(g_lookupUi, rows));
        }
        if (lk.status == LookupStatus::Found) {
            const float card = LookupCardHeight(lk, EnsureLookupFit(lk, settings), LookupGrow(settings));
            return Clamp(card + LookupLayout::kFieldH + LookupLayout::kFieldGap,
                         LookupLayout::kSimpleHeight, LookupLayout::kMaxHeight);
        }
        return LookupLayout::StatusHeight();
    }

   private:

    struct LookupFit {
        std::wstring key;
        std::wstring body;
        std::wstring example;
        float bodyH = 0.0f;
        float exampleH = 0.0f;
        bool valid = false;
    };


    float LookupGrow(const Settings& settings) const {
        return std::max(1.0f, Clamp(settings.textScale, 0.7f, 1.6f));
    }

    float LookupCardHeight(const LookupSnapshot& lk, const LookupFit& fit, float grow) const {
        float inner = fit.bodyH;
        if (!fit.example.empty()) {
            inner += LookupLayout::kExampleGap + fit.exampleH;
        }
        const float h = LookupLayout::kPadTop + LookupLayout::kTitleH * grow +
                        (lk.subtitle.empty() ? 2.0f : LookupLayout::kSubtitleH * grow) +
                        LookupLayout::kCardGap + inner + LookupLayout::kCardPad * 2.0f +
                        LookupLayout::kPadBottom;
        return Clamp(h, LookupLayout::kSimpleHeight, LookupLayout::kMaxHeight);
    }

    void EnsureLookupFormats(const Settings& settings) {
        const float ts = Clamp(settings.textScale, 0.7f, 1.6f);
        if (lookupBodyFormat_ && lookupExampleFormat_ &&
            std::fabs(lookupFormatScale_ - ts) < 0.001f && lookupFormatFamily_ == settings.fontFamily) {
            return;
        }
        lookupBodyFormat_.Reset();
        lookupExampleFormat_.Reset();
        lookupFit_.valid = false;

        const wchar_t* family =
            settings.fontFamily.empty() ? L"Segoe UI Variable Small" : settings.fontFamily.c_str();
        auto make = [&](DWRITE_FONT_STYLE style, float size, ComPtr<IDWriteTextFormat>& out) {
            HRESULT hr = dwriteFactory_->CreateTextFormat(
                family, nullptr, DWRITE_FONT_WEIGHT_NORMAL, style, DWRITE_FONT_STRETCH_NORMAL,
                size, L"", &out);
            if (FAILED(hr) || !out) {
                out.Reset();
                dwriteFactory_->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                                 style, DWRITE_FONT_STRETCH_NORMAL, size, L"", &out);
            }
            if (out) {
                out->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
                out->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        };
        make(DWRITE_FONT_STYLE_NORMAL, 12.0f * ts, lookupBodyFormat_);
        make(DWRITE_FONT_STYLE_ITALIC, 11.5f * ts, lookupExampleFormat_);
        lookupFormatScale_ = ts;
        lookupFormatFamily_ = settings.fontFamily;
    }


    std::wstring FitTextToLines(const std::wstring& text, IDWriteTextFormat* fmt, float width,
                                int maxLines, float* outHeight) {
        *outHeight = 0.0f;
        if (text.empty() || !fmt || !dwriteFactory_) {
            return text;
        }

        auto measure = [&](const std::wstring& s, UINT32* lines, float* height) -> bool {
            ComPtr<IDWriteTextLayout> layout;
            if (FAILED(dwriteFactory_->CreateTextLayout(s.c_str(), static_cast<UINT32>(s.size()),
                                                        fmt, width, 4096.0f, &layout)) || !layout) {
                return false;
            }
            DWRITE_TEXT_METRICS tm = {};
            if (FAILED(layout->GetMetrics(&tm))) {
                return false;
            }
            *lines = tm.lineCount;
            *height = tm.height;
            return true;
        };

        UINT32 lineCount = 0;
        float height = 0.0f;
        if (!measure(text, &lineCount, &height)) {
            return text;
        }
        if (static_cast<int>(lineCount) <= maxLines) {
            *outHeight = height;
            return text;
        }
        const float oneLine = lineCount > 0 ? height / static_cast<float>(lineCount) : 0.0f;


        size_t keep = text.size();
        {
            ComPtr<IDWriteTextLayout> layout;
            if (SUCCEEDED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                           fmt, width, 4096.0f, &layout)) && layout) {
                UINT32 n = 0;
                layout->GetLineMetrics(nullptr, 0, &n);
                std::vector<DWRITE_LINE_METRICS> lines(n);
                if (n > 0 && SUCCEEDED(layout->GetLineMetrics(lines.data(), n, &n))) {
                    size_t total = 0;
                    for (UINT32 i = 0; i < n && i < static_cast<UINT32>(maxLines); ++i) {
                        total += lines[i].length;
                    }
                    keep = std::min(total, text.size());
                }
            }
        }

        std::wstring cut = text.substr(0, keep);
        for (int attempt = 0; attempt < 60 && !cut.empty(); ++attempt) {
            while (!cut.empty() && (iswspace(cut.back()) || cut.back() == L',' || cut.back() == L';')) {
                cut.pop_back();
            }
            const std::wstring candidate = cut + L"\u2026";
            UINT32 lines = 0;
            float h = 0.0f;
            if (measure(candidate, &lines, &h) && static_cast<int>(lines) <= maxLines) {
                *outHeight = h;
                return candidate;
            }
            if (cut.empty()) {
                break;
            }
            cut.pop_back();
            if (!cut.empty() && IS_HIGH_SURROGATE(cut.back())) {
                cut.pop_back();
            }
        }
        *outHeight = oneLine;
        return L"\u2026";
    }


    const LookupFit& EnsureLookupFit(const LookupSnapshot& lk, const Settings& settings) {
        EnsureLookupFormats(settings);
        const std::wstring key = lk.body + L"\x1F" + lk.example;
        if (lookupFit_.valid && lookupFit_.key == key) {
            return lookupFit_;
        }
        const float textW = LookupLayout::kWidth - LookupLayout::kPadX * 2.0f -
                            LookupLayout::kCardPad * 2.0f;
        LookupFit fit;
        fit.key = key;
        fit.body = FitTextToLines(lk.body, lookupBodyFormat_.Get(), textW,
                                  LookupLayout::kMaxBodyLines, &fit.bodyH);
        fit.example = FitTextToLines(lk.example, lookupExampleFormat_.Get(), textW,
                                     LookupLayout::kMaxExampleLines, &fit.exampleH);
        fit.valid = true;
        lookupFit_ = std::move(fit);
        return lookupFit_;
    }


    ComPtr<IDWriteTextLayout> MakeLineLayout(const std::wstring& text, IDWriteTextFormat* fmt,
                                             float maxWidth, DWRITE_TEXT_METRICS* metrics,
                                             bool ellipsis = false) {
        ComPtr<IDWriteTextLayout> layout;
        if (!fmt || !dwriteFactory_) return layout;
        if (FAILED(dwriteFactory_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                    fmt, std::max(1.0f, maxWidth), 200.0f,
                                                    &layout)) || !layout) {
            layout.Reset();
            return layout;
        }
        layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        if (ellipsis) {
            ComPtr<IDWriteInlineObject> sign;
            if (SUCCEEDED(dwriteFactory_->CreateEllipsisTrimmingSign(layout.Get(), &sign)) && sign) {
                DWRITE_TRIMMING trimming = {DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                layout->SetTrimming(&trimming, sign.Get());
            }
        }
        if (metrics) layout->GetMetrics(metrics);
        return layout;
    }

    ID2D1StrokeStyle* RoundStroke() {
        if (!roundStroke_ && d2dFactory_) {
            d2dFactory_->CreateStrokeStyle(
                D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                            D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
                nullptr, 0, &roundStroke_);
        }
        return roundStroke_.Get();
    }


    void DrawLookupGlyph(D2D1_POINT_2F c, float s, int kind, ID2D1Brush* brush) {
        ID2D1StrokeStyle* round = RoundStroke();
        const float stroke = std::max(1.3f, 0.10f * s);
        auto P = [](float x, float y) { return D2D1::Point2F(x, y); };

        switch (kind) {
            case 0: {
                const float r = 0.30f * s;
                const D2D1_POINT_2F lens = P(c.x - 0.08f * s, c.y - 0.08f * s);
                target_->DrawEllipse(D2D1::Ellipse(lens, r, r), brush, stroke, round);
                target_->DrawLine(P(lens.x + r * 0.72f, lens.y + r * 0.72f),
                                  P(c.x + 0.40f * s, c.y + 0.40f * s), brush, stroke, round);
                break;
            }
            case 1: {
                const float r = 0.40f * s;
                target_->DrawEllipse(D2D1::Ellipse(c, r, r), brush, stroke, round);
                target_->DrawLine(P(c.x, c.y - 0.22f * s), c, brush, stroke, round);
                target_->DrawLine(c, P(c.x + 0.17f * s, c.y + 0.10f * s), brush, stroke, round);
                break;
            }
            case 2: {
                target_->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(c.x - 0.30f * s, c.y - 0.28f * s,
                                                  c.x + 0.30f * s, c.y + 0.40f * s),
                                      0.08f * s, 0.08f * s),
                    brush, stroke, round);
                target_->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(c.x - 0.13f * s, c.y - 0.40f * s,
                                                  c.x + 0.13f * s, c.y - 0.20f * s),
                                      0.05f * s, 0.05f * s),
                    brush);
                target_->DrawLine(P(c.x - 0.14f * s, c.y + 0.06f * s), P(c.x + 0.14f * s, c.y + 0.06f * s), brush, stroke * 0.85f, round);
                target_->DrawLine(P(c.x - 0.14f * s, c.y + 0.22f * s), P(c.x + 0.05f * s, c.y + 0.22f * s), brush, stroke * 0.85f, round);
                break;
            }
            default: {
                const D2D1_POINT_2F tip = P(c.x - 0.36f * s, c.y + 0.08f * s);
                target_->DrawLine(P(c.x + 0.34f * s, c.y - 0.28f * s), P(c.x + 0.34f * s, c.y + 0.08f * s), brush, stroke, round);
                target_->DrawLine(P(c.x + 0.34f * s, c.y + 0.08f * s), tip, brush, stroke, round);
                target_->DrawLine(tip, P(c.x - 0.14f * s, c.y - 0.12f * s), brush, stroke, round);
                target_->DrawLine(tip, P(c.x - 0.14f * s, c.y + 0.28f * s), brush, stroke, round);
                break;
            }
        }
    }


    void DrawLookupField(D2D1_RECT_F rect, double now) {
        const LookupUiState& ui = g_lookupUi;
        const D2D1_RECT_F field = D2D1::RectF(
            rect.left + LookupLayout::kPadX, rect.top + LookupLayout::kFieldTop,
            rect.right - LookupLayout::kPadX,
            rect.top + LookupLayout::kFieldTop + LookupLayout::kFieldH);
        DrawCard(field, 12.0f, true);
        const float midY = (field.top + field.bottom) * 0.5f;

        accentBrush_->SetOpacity(0.95f);
        DrawLookupGlyph(D2D1::Point2F(field.left + 19.0f, midY), 16.0f, 0, accentBrush_.Get());
        accentBrush_->SetOpacity(1.0f);


        const D2D1_RECT_F chip = D2D1::RectF(field.right - 44.0f, midY - 10.0f,
                                             field.right - 12.0f, midY + 10.0f);
        ComPtr<ID2D1SolidColorBrush> chipFill;
        if (SUCCEEDED(target_->CreateSolidColorBrush(material_.hairline, &chipFill)) && chipFill) {
            target_->FillRoundedRectangle(D2D1::RoundedRect(chip, 6.0f, 6.0f), chipFill.Get());
        }
        mutedBrush_->SetOpacity(0.75f);
        if (ui.text.empty()) {
            if (smallTextFormat_) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                target_->DrawTextW(L"Esc", 3, smallTextFormat_.Get(), chip, mutedBrush_.Get(),
                                   D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        } else {
            DrawLookupGlyph(D2D1::Point2F((chip.left + chip.right) * 0.5f, midY), 12.0f, 3,
                            mutedBrush_.Get());
        }

        const float areaLeft = field.left + 38.0f;
        const float areaRight = chip.left - 10.0f;
        const float areaW = std::max(8.0f, areaRight - areaLeft);
        float caretX = 0.0f;
        float scroll = 0.0f;

        target_->PushAxisAlignedClip(D2D1::RectF(areaLeft, field.top, areaRight, field.bottom),
                                     D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        DWRITE_TEXT_METRICS tm{};
        if (ui.text.empty()) {
            auto hint = MakeLineLayout(Loc(L"Search a word or phrase"), textFormat_.Get(), 4096.0f, &tm);
            if (hint) {
                mutedBrush_->SetOpacity(0.50f);
                target_->DrawTextLayout(D2D1::Point2F(areaLeft + 6.0f, midY - tm.height * 0.5f),
                                        hint.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
        } else if (auto layout = MakeLineLayout(ui.text, textFormat_.Get(), 4096.0f, &tm)) {
            const UINT32 caretIdx = static_cast<UINT32>(std::min(ui.caret, ui.text.size()));
            float caretY = 0.0f;
            DWRITE_HIT_TEST_METRICS hm{};
            layout->HitTestTextPosition(caretIdx, FALSE, &caretX, &caretY, &hm);
            if (caretX > areaW - 6.0f) scroll = caretX - (areaW - 6.0f);

            const float ox = areaLeft - scroll;
            if (ui.selectAll) {
                ComPtr<ID2D1SolidColorBrush> sel;
                if (SUCCEEDED(target_->CreateSolidColorBrush(WithAlpha(material_.accent, 0.32f), &sel)) && sel) {
                    target_->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(ox - 2.0f, midY - 10.0f,
                                                      ox + tm.widthIncludingTrailingWhitespace + 2.0f,
                                                      midY + 10.0f), 4.0f, 4.0f),
                        sel.Get());
                }
            }
            textBrush_->SetOpacity(0.98f);
            target_->DrawTextLayout(D2D1::Point2F(ox, midY - tm.height * 0.5f), layout.Get(),
                                    textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        }

        if (!ui.selectAll && LookupCaretVisible(now, ui.caretResetAt)) {
            const float cx = areaLeft + 1.0f + caretX - scroll;
            accentBrush_->SetOpacity(0.95f);
            target_->DrawLine(D2D1::Point2F(cx, midY - 9.0f), D2D1::Point2F(cx, midY + 9.0f),
                              accentBrush_.Get(), 1.6f, RoundStroke());
            accentBrush_->SetOpacity(1.0f);
        }
        target_->PopAxisAlignedClip();
        mutedBrush_->SetOpacity(0.75f);
    }


    void DrawLookupRows(D2D1_RECT_F rect, const std::vector<LookupRow>& rows, bool header) {
        const LookupUiState& ui = g_lookupUi;
        const float left = rect.left + LookupLayout::kPadX;
        const float right = rect.right - LookupLayout::kPadX;
        float y = rect.top + LookupLayout::kBelowField;

        if (rows.empty()) {
            DWRITE_TEXT_METRICS tm{};
            auto hint = MakeLineLayout(Loc(L"Type a word or phrase, then press Enter"),
                                       smallTextFormat_.Get(), right - left - 8.0f, &tm, true);
            if (hint) {
                mutedBrush_->SetOpacity(0.60f);
                target_->DrawTextLayout(D2D1::Point2F(left + 4.0f, y + (LookupLayout::kStatusH - tm.height) * 0.5f),
                                        hint.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }
            mutedBrush_->SetOpacity(0.75f);
            return;
        }

        if (header && smallTextFormat_) {
            const D2D1_RECT_F band = D2D1::RectF(left + 4.0f, y, right - 4.0f, y + LookupLayout::kSectionH);
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            mutedBrush_->SetOpacity(0.55f);
            const wchar_t* title = Loc(L"Recent");
            target_->DrawTextW(title, static_cast<UINT32>(wcslen(title)), smallTextFormat_.Get(), band,
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            if (LookupHasRecentRows(rows)) {
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                const wchar_t* clear = Loc(L"Clear");
                target_->DrawTextW(clear, static_cast<UINT32>(wcslen(clear)), smallTextFormat_.Get(), band,
                                   mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
                smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
            smallTextFormat_->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            y += LookupLayout::kSectionH;
        }

        for (size_t i = 0; i < rows.size(); ++i) {
            const LookupRow& row = rows[i];
            const D2D1_RECT_F rr = D2D1::RectF(left, y, right, y + LookupLayout::kRowH);
            const bool selected = static_cast<int>(i) == ui.selected;
            const float midY = y + LookupLayout::kRowH * 0.5f;
            if (selected) {
                DrawCard(rr, 10.0f, false);
            }

            const int glyph = row.kind == LookupRowKind::Typed ? 0
                              : row.kind == LookupRowKind::Clipboard ? 2 : 1;
            ID2D1SolidColorBrush* glyphBrush = (row.kind == LookupRowKind::Recent) ? mutedBrush_.Get()
                                                                                    : accentBrush_.Get();
            glyphBrush->SetOpacity(row.kind == LookupRowKind::Recent ? 0.70f : 0.92f);
            DrawLookupGlyph(D2D1::Point2F(rr.left + 17.0f, midY), 14.0f, glyph, glyphBrush);
            glyphBrush->SetOpacity(row.kind == LookupRowKind::Recent ? 0.75f : 1.0f);

            const float x0 = rr.left + 34.0f;
            const float x1 = rr.right - (selected ? 34.0f : 10.0f);
            const float areaW = std::max(10.0f, x1 - x0);

            const std::wstring label = row.kind == LookupRowKind::Typed
                ? std::wstring(Loc(L"Look up")) + L" \u201c" + row.label + L"\u201d"
                : row.label;

            DWRITE_TEXT_METRICS lm{};
            MakeLineLayout(label, textFormat_.Get(), 4096.0f, &lm);
            const float labelW = std::min(lm.widthIncludingTrailingWhitespace,
                                          areaW * (row.detail.empty() ? 1.0f : 0.62f));
            if (auto labelLayout = MakeLineLayout(label, textFormat_.Get(), labelW + 0.5f, &lm, true)) {
                textBrush_->SetOpacity(0.96f);
                target_->DrawTextLayout(D2D1::Point2F(x0, midY - lm.height * 0.5f), labelLayout.Get(),
                                        textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
            }

            if (!row.detail.empty()) {
                const float dx = x0 + labelW + 10.0f;
                const float dw = x1 - dx;
                if (dw > 40.0f) {
                    DWRITE_TEXT_METRICS dm{};
                    if (auto detail = MakeLineLayout(row.detail, smallTextFormat_.Get(), dw, &dm, true)) {
                        ID2D1SolidColorBrush* b = (row.kind == LookupRowKind::Clipboard) ? accentBrush_.Get()
                                                                                          : mutedBrush_.Get();
                        b->SetOpacity(row.kind == LookupRowKind::Clipboard ? 0.85f : 0.62f);
                        target_->DrawTextLayout(D2D1::Point2F(dx, midY - dm.height * 0.5f), detail.Get(), b,
                                                D2D1_DRAW_TEXT_OPTIONS_NONE);
                        b->SetOpacity(b == accentBrush_.Get() ? 1.0f : 0.75f);
                    }
                }
            }

            if (selected) {
                mutedBrush_->SetOpacity(0.80f);
                DrawLookupGlyph(D2D1::Point2F(rr.right - 17.0f, midY), 12.0f, 3, mutedBrush_.Get());
                mutedBrush_->SetOpacity(0.75f);
            }
            y += LookupLayout::kRowH + LookupLayout::kRowGap;
        }
        textBrush_->SetOpacity(0.96f);
    }


    void DrawLookupStatus(D2D1_RECT_F rect, const LookupSnapshot& lk) {
        const float left = rect.left + LookupLayout::kPadX + 4.0f;
        const float right = rect.right - LookupLayout::kPadX - 4.0f;
        const float y = rect.top + LookupLayout::kBelowField;
        const wchar_t* msg = lk.status == LookupStatus::Loading ? Loc(L"Looking up...")
                                                                : Loc(L"No result found");
        DWRITE_TEXT_METRICS tm{};
        if (auto layout = MakeLineLayout(msg, textFormat_.Get(), right - left, &tm, true)) {
            mutedBrush_->SetOpacity(0.75f);
            target_->DrawTextLayout(D2D1::Point2F(left, y + (LookupLayout::kStatusH - tm.height) * 0.5f),
                                    layout.Get(), mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
        }
    }


    void DrawLookupResult(const SharedState& state, D2D1_RECT_F rect, const Settings& settings) {
        const LookupSnapshot& lk = state.lookup;
        const LookupFit& fit = EnsureLookupFit(lk, settings);
        const float grow = LookupGrow(settings);
        const float titleH = LookupLayout::kTitleH * grow;
        const float left = rect.left + LookupLayout::kPadX;
        const float right = rect.right - LookupLayout::kPadX;
        float y = rect.top + LookupLayout::kBelowField;

        constexpr float kTagW = 74.0f;
        textBrush_->SetOpacity(0.97f);
        target_->DrawTextW(lk.title.c_str(), static_cast<UINT32>(lk.title.size()),
                           textFormat_.Get(), D2D1::RectF(left, y, right - kTagW - 6.0f, y + titleH),
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if (!lk.source.empty() && smallTextFormat_) {
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            accentBrush_->SetOpacity(0.90f);
            target_->DrawTextW(lk.source.c_str(), static_cast<UINT32>(lk.source.size()),
                               smallTextFormat_.Get(),
                               D2D1::RectF(right - kTagW, y + 3.0f, right, y + titleH),
                               accentBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            accentBrush_->SetOpacity(1.0f);
            smallTextFormat_->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
        y += titleH;

        if (!lk.subtitle.empty()) {
            const float subH = LookupLayout::kSubtitleH * grow;
            mutedBrush_->SetOpacity(0.78f);
            target_->DrawTextW(lk.subtitle.c_str(), static_cast<UINT32>(lk.subtitle.size()),
                               smallTextFormat_.Get(), D2D1::RectF(left, y - 2.0f, right, y + subH - 2.0f),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            y += subH;
        } else {
            y += 2.0f;
        }
        y += LookupLayout::kCardGap;

        float inner = fit.bodyH;
        if (!fit.example.empty()) {
            inner += LookupLayout::kExampleGap + fit.exampleH;
        }
        const float pad = LookupLayout::kCardPad;
        const D2D1_RECT_F card = D2D1::RectF(left, y, right, y + inner + pad * 2.0f);
        DrawCard(card, 10.0f);

        float ty = card.top + pad;
        textBrush_->SetOpacity(0.92f);
        target_->DrawTextW(fit.body.c_str(), static_cast<UINT32>(fit.body.size()),
                           lookupBodyFormat_.Get(),
                           D2D1::RectF(card.left + pad, ty, card.right - pad, ty + fit.bodyH + 2.0f),
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        ty += fit.bodyH;

        if (!fit.example.empty()) {
            ty += LookupLayout::kExampleGap;
            mutedBrush_->SetOpacity(0.70f);
            target_->DrawTextW(fit.example.c_str(), static_cast<UINT32>(fit.example.size()),
                               lookupExampleFormat_.Get(),
                               D2D1::RectF(card.left + pad, ty, card.right - pad, ty + fit.exampleH + 2.0f),
                               mutedBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }

    void DrawLookup(const SharedState& state, D2D1_RECT_F rect, const Settings& settings, double now) {
        const LookupSnapshot& lk = state.lookup;
        const float h = rect.bottom - rect.top;
        const float w = rect.right - rect.left;
        if (h < 24.0f || w < 100.0f) return;


        PublishContentGeometry(rect);

        const float need = MeasureLookupCard(state, settings);
        const float alpha = SmoothStep01((h - need * 0.55f) / (need * 0.45f));
        if (alpha <= 0.01f) return;

        ComPtr<ID2D1Geometry> mask =
            CreateIslandMaskGeometry(rect, ContentIslandRadius(h), settings.notchStyle);
        ID2D1Layer* layer = AcquireLayer();
        const bool masked = mask && layer;
        if (masked) {
            target_->PushLayer(D2D1::LayerParameters(rect, mask.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                      D2D1::IdentityMatrix(), alpha, nullptr,
                                                      D2D1_LAYER_OPTIONS_NONE),
                               layer);
        } else {
            target_->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        }

        DrawLookupField(rect, now);

        if (lk.status == LookupStatus::Search) {
            const std::vector<LookupRow> rows = BuildLookupRows(state.lookupRecent, g_lookupUi);
            DrawLookupRows(rect, rows, LookupHasHeader(g_lookupUi, rows));
        } else if (lk.status == LookupStatus::Found) {
            DrawLookupResult(state, rect, settings);
        } else {
            DrawLookupStatus(rect, lk);
        }

        if (masked) {
            target_->PopLayer();
        } else {
            target_->PopAxisAlignedClip();
        }
        textBrush_->SetOpacity(0.96f);
        mutedBrush_->SetOpacity(0.75f);
    }

    ComPtr<ID2D1StrokeStyle> roundStroke_;
    ComPtr<IDWriteTextFormat> lookupBodyFormat_;
    ComPtr<IDWriteTextFormat> lookupExampleFormat_;
    float lookupFormatScale_ = -1.0f;
    std::wstring lookupFormatFamily_;
    LookupFit lookupFit_;

    void DrawBattery(const SharedState& state, D2D1_RECT_F rect) {
        if (rect.bottom - rect.top < 24.0f || rect.right - rect.left < 140.0f) return;
        const float cy = (rect.top + rect.bottom) * 0.5f;
        const float badgeSz = (rect.bottom - rect.top) - 16.0f;
        D2D1_RECT_F badge = D2D1::RectF(rect.left + 14, cy - badgeSz * 0.5f,
                                        rect.left + 14 + badgeSz, cy + badgeSz * 0.5f);
        const float br = badgeSz * 0.35f;

        ComPtr<ID2D1SolidColorBrush> badgeBg;
        target_->CreateSolidColorBrush(material_.raisedStrong, &badgeBg);
        target_->FillRoundedRectangle(D2D1::RoundedRect(badge, br, br), badgeBg.Get());


        const float bx = badge.left + badgeSz * 0.25f;
        const float by = cy - badgeSz * 0.22f;
        const float bw = badgeSz * 0.45f;
        const float bh = badgeSz * 0.44f;
        D2D1_RECT_F batRect = D2D1::RectF(bx, by, bx + bw, by + bh);

        ComPtr<ID2D1SolidColorBrush> batBorder;
        target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.85f), &batBorder);
        target_->DrawRoundedRectangle(D2D1::RoundedRect(batRect, 2, 2), batBorder.Get(), 1.5f);


        D2D1_RECT_F nubRect = D2D1::RectF(batRect.right, cy - 3, batRect.right + 2.5f, cy + 3);
        target_->FillRectangle(nubRect, batBorder.Get());


        const float pct = Clamp(state.battery.percent / 100.0f, 0.0f, 1.0f);
        D2D1_RECT_F fillRect = D2D1::RectF(batRect.left + 2, batRect.top + 2,
                                           batRect.left + 2 + (bw - 4) * pct, batRect.bottom - 2);

        ComPtr<ID2D1SolidColorBrush> batFill;
        if (state.battery.low) {
            target_->CreateSolidColorBrush(D2D1::ColorF(1.0f, 0.23f, 0.18f, 1.0f), &batFill);
        } else if (state.battery.charging) {
            target_->CreateSolidColorBrush(D2D1::ColorF(0.19f, 0.83f, 0.38f, 1.0f), &batFill);
        } else {
            target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.95f), &batFill);
        }
        target_->FillRoundedRectangle(D2D1::RoundedRect(fillRect, 1, 1), batFill.Get());


        const float tx = badge.right + 14;
        D2D1_RECT_F labelRect = D2D1::RectF(tx, cy - 16.0f, rect.right - 14.0f, cy - 1.0f);
        mutedBrush_->SetOpacity(0.50f);
        std::wstring label = state.battery.charging ? L"Power Connected" : L"Battery Alert";
        target_->DrawTextW(label.c_str(), static_cast<UINT32>(label.size()),
                           smallTextFormat_.Get(), labelRect, mutedBrush_.Get(),
                           D2D1_DRAW_TEXT_OPTIONS_CLIP);

        wchar_t value[128] = {};
        if (state.battery.secondsRemaining != BATTERY_LIFE_UNKNOWN && !state.battery.charging) {
            const DWORD minutes = state.battery.secondsRemaining / 60;
            swprintf_s(value, ARRAYSIZE(value), L"%d%% \u2022 %luh %02lum left",
                       state.battery.percent, minutes / 60, minutes % 60);
        } else {
            swprintf_s(value, ARRAYSIZE(value), L"%d%%", state.battery.percent);
        }

        D2D1_RECT_F valueRect = D2D1::RectF(tx, cy - 1.0f, rect.right - 14.0f, cy + 16.0f);
        textBrush_->SetOpacity(0.95f);
        target_->DrawTextW(value, static_cast<UINT32>(wcslen(value)), textFormat_.Get(),
                           valueRect, textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        textBrush_->SetOpacity(0.90f);
    }

    void DrawProgress(const SharedState& state, D2D1_RECT_F rect) {
        wchar_t buffer[64] = {};
        swprintf_s(buffer, L"Progress %d%%", state.progress.percent);
        IDWriteTextFormat* fmt = idleTextFormat_ ? idleTextFormat_.Get() : textFormat_.Get();
        target_->DrawTextW(buffer, static_cast<UINT32>(wcslen(buffer)), fmt,
                           rect,
                           textBrush_.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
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
    int bitmapCapW_ = 0;
    int bitmapCapH_ = 0;


    POINT lastOrigin_ = {0, 0};
    RECT lastBounds_ = {0, 0, 0, 0};
    BYTE lastAlpha_ = 0;
    bool stageValid_ = false;
    double lastFullPaint_ = -1e9;


    D2D1_RECT_F pillRects_[DwmBackdrop::kMaxPills] = {};
    float pillRadii_[DwmBackdrop::kMaxPills] = {};
    int pillCount_ = 0;
    RECT lastDcompRgnRects_[DwmBackdrop::kMaxPills] = {};
    int lastDcompRgnRadii_[DwmBackdrop::kMaxPills] = {};
    int lastDcompRgnCount_ = -1;

    ComPtr<ID3D11Device> d3dDevice_;
    ComPtr<ID3D11DeviceContext> d3dContext_;
    ComPtr<IDXGIDevice> dxgiDevice_;
    ComPtr<IDCompositionDevice> dcompDevice_;
    ComPtr<IDCompositionTarget> dcompTarget_;
    ComPtr<IDCompositionVisual> dcompVisual_;
    ComPtr<IDXGISwapChain1> swapChain_;
    ComPtr<ID2D1Factory1> d2dFactory1_;
    ComPtr<ID2D1Device> d2dDevice_;
    ComPtr<ID2D1DeviceContext> d2dContext_;
    ComPtr<ID2D1Bitmap1> swapTargetBitmap_;
    ComPtr<ID2D1Factory> d2dFactory_;
    ComPtr<ID2D1DCRenderTarget> dcTarget_;
    ComPtr<ID2D1RenderTarget> target_;
    ComPtr<IDWriteFactory> dwriteFactory_;
    WgcLiquidGlass wgcGlass_;
    bool useGpuDcomp_ = false;
    bool glassDrawnThisFrame_ = false;
    PopupProgressMotion cometMotion_;
    PopupCometSpeedMotion cometSpeed_;
    DiscMotion discMotion_;
    double lastCometTime_ = -1.0;
    double lastDiscTime_ = -1.0;
    uint64_t lastCometTrackKey_ = 0;
    uint64_t lastDiscTrackKey_ = 0;
    float lastCometHeadX_ = -1.0f;
    float lastCometHeadY_ = -1.0f;
    float lastSpringVelX_ = 0.0f;
    float lastSpringVelY_ = 0.0f;
    POINT stageOrigin_ = {};
    ComPtr<IDWriteTextFormat> textFormat_;
    ComPtr<IDWriteTextFormat> smallTextFormat_;
    ComPtr<IDWriteTextFormat> boldTextFormat_;
    ComPtr<IDWriteTextFormat> hugeTextFormat_;
    ComPtr<IDWriteTextFormat> clockFormat_;
    ComPtr<IDWriteTextFormat> iconFormat_;
    ComPtr<IDWriteTextFormat> mediaPlayIconFormat_;
    ComPtr<IDWriteTextFormat> mediaNavIconFormat_;
    bool usingFluentIcons_ = true;
    ComPtr<IDWriteTextFormat> idleTextFormat_;
    ComPtr<IDWriteTextFormat> calDayLargeFormat_;
    ComPtr<IDWriteTextFormat> calGridFormat_;
    ComPtr<IDWriteTextFormat> timeDashboardFormat_;
    ComPtr<IDWriteTextFormat> dateDashboardFormat_;
    ComPtr<ID2D1SolidColorBrush> accentBrush_;
    ComPtr<ID2D1SolidColorBrush> redBrush_;
    ComPtr<ID2D1SolidColorBrush> textBrush_;
    ComPtr<ID2D1SolidColorBrush> mutedBrush_;
    ComPtr<ID2D1SolidColorBrush> tintBrush_;
    ComPtr<ID2D1SolidColorBrush> shadowBrush_;
    ComPtr<ID2D1SolidColorBrush> micDotBrush_;
    ComPtr<ID2D1SolidColorBrush> micGlowBrush_;
    ComPtr<ID2D1SolidColorBrush> camDotBrush_;
    ComPtr<ID2D1SolidColorBrush> camGlowBrush_;
    ComPtr<ID2D1SolidColorBrush> scratchColorBrush_;
    MarqueeLayoutCache marqueeTitleCache_;
    MarqueeLayoutCache marqueeArtistCache_;
    MarqueeLayoutCache marqueeAlbumCache_;
    MarqueeLayoutCache marqueeClipboardCache_;
    MarqueeLayoutCache marqueeNotificationCache_;
    ComPtr<ID2D1Bitmap> artBitmap_;
    ComPtr<ID2D1Bitmap> notificationIconBitmap_;
    ComPtr<ID2D1Bitmap> mediaSourceIconBitmap_;
    ComPtr<ID2D1Bitmap> clipboardIconBitmap_;
    ComPtr<ID2D1Bitmap> clipboardImageBitmap_;
    uint64_t artGeneration_ = 0;
    SYSTEMTIME calendarCachedDate_{};
    std::wstring calendarCachedMonthName_;
    std::wstring calendarCachedWeekdayName_;
    std::array<std::wstring, 7> calendarCachedInitials_;
    int calendarCachedFirstDay_ = 0;
    int calendarCachedFirstDaySetting_ = -2;
    ComPtr<IDWriteTextFormat> weatherDescFormat_;
    float weatherDescFormatSize_ = -1.0f;
    uint64_t notificationIconGeneration_ = 0;
    uint64_t mediaSourceIconGeneration_ = 0;
    uint64_t clipboardIconGeneration_ = 0;
    uint64_t clipboardImageGeneration_ = 0;
    ComPtr<ID2D1Bitmap> fileTrayIconBitmap_;
    uint64_t fileTrayIconGeneration_ = 0;


    KaraokeLayoutCache karaokeCache_;


    CollapsedLyricLine collapsedLyricCur_;
    CollapsedLyricLine collapsedLyricPrev_;
    int collapsedLyricIdx_ = -2;
    std::wstring collapsedLyricTitle_;
    std::wstring collapsedLyricArtist_;
    double collapsedLyricAnimStart_ = -10.0;


    CollapsedLyricLine sideLyricCur_;
    CollapsedLyricLine sideLyricPrev_;
    int sideLyricIdx_ = -2;
    std::wstring sideLyricTitle_;
    std::wstring sideLyricArtist_;
    std::wstring sideLyricFamily_;
    float sideLyricScale_ = -1.0f;
    double sideLyricAnimStart_ = -10.0;
    double sideLyricLastDrawn_ = -1.0;


    float immersiveMixLin_ = 0.0f;
    double immersiveMixLast_ = -1.0;
    double immLastDrawn_ = -1.0;
    float immScroll_ = 0.0f;
    float immVel_ = 0.0f;
    float immGlow_ = 0.0f;
    std::wstring immTrackKey_;
    std::unordered_map<int, CollapsedLyricLine> immCache_;
    ComPtr<IDWriteTextFormat> immFormat_;
    float immFmtScale_ = -1.0f;
    std::wstring immFmtFamily_;
    MarqueeLayoutCache marqueeImmersiveCache_;
    LinearGradientSlot immKaraokeGrad_;
    float lyricsScrollPos_ = 0.0f;
    float lyricsScrollAnimStartPos_ = 0.0f;
    float lyricsScrollAnimTargetPos_ = 0.0f;
    double lyricsScrollAnimStartTime_ = -1.0;
    std::wstring lyricsScrollTrackKey_;
    int lyricsHighlightIndex_ = -1;
    int lyricsHighlightPrevIndex_ = -1;
    double lyricsHighlightFadeStartTime_ = -1.0;
    ComPtr<IDWriteTextFormat> lyricsActiveTextFormat_;
    float lyricsActiveTextFormatSize_ = -1.0f;
    ComPtr<IDWriteTextFormat> lyricsActiveFitTextFormat_;
    float lyricsActiveFitTextFormatSize_ = -1.0f;
    float lyricsWaveformAlpha_ = 0.0f;
    double lyricsWaveformFadeTime_ = -1.0;
    double lyricsLastDrawn_ = -1.0;
    float  hoverScale_ = 1.0f;
    float  islandSizeLastW_ = 0.0f;
    float  islandSizeLastH_ = 0.0f;
    double islandSizeMovedAt_ = -1e9;
    bool   islandSettled_ = true;
    float  lyricsFxMix_ = 1.0f;
    double lyricsFxLast_ = -1.0;
    float settingsOpacity_ = 0.96f;
    D2D1_COLOR_F pillBgColor_ = D2D1::ColorF(0.031f, 0.031f, 0.039f, 1.0f);

    MaterialTokens material_{};


    D2D1_COLOR_F currentAccent_ = D2D1::ColorF(0x4cc9f0);
    double       lastAccentTime_ = -1.0;
    float        mediaBtnPress_[3] = {0.0f, 0.0f, 0.0f};
    double       lastMediaBtnTime_ = -1.0;
    ComPtr<ID2D1PathGeometry> skipTriFull_;
    ComPtr<ID2D1PathGeometry> skipTriNotch_;
    unsigned     skipSeenTrigger_[2] = {0, 0};
    double       skipAnimStart_[2] = {-1.0, -1.0};
    float        skipProgress_[2] = {-1.0f, -1.0f};
    double       lastSkipClickAt_ = -1.0;
    float        lastSkipDir_ = 1.0f;
    float        playMorph_ = 0.0f;
    float        playMorphFrom_ = 0.0f;
    float        playMorphTarget_ = 0.0f;
    double       playMorphStart_ = -1.0;
    double       playMorphLastDrawn_ = -1.0;
    bool         playMorphInit_ = false;
    ComPtr<ID2D1StrokeStyle> roundJoinStyle_;
    std::vector<TitleGlyph> titleOld_;
    std::vector<TitleGlyph> titleNew_;
    std::wstring titleShown_;
    bool         titleShownPlaceholder_ = false;
    bool         titleAnimActive_ = false;
    double       titleAnimStart_ = 0.0;
    double       titleLastDrawn_ = -1.0;
    float        titleAnimDur_ = 1.0f;
    float        titleAvail_ = 0.0f;
    TitleScroll  titleOldScroll_;
    TitleScroll  titleNewScroll_;
    SwapTextState swapArtist_;
    SwapTextState swapAlbum_;
    ComPtr<ID2D1Bitmap> artFlipOld_;
    double       artFlipStart_ = -1.0;
    double       artFlipLastDrawn_ = -1.0;
    uint64_t     artFlipHash_ = 0;
    uint64_t     artHashGen_ = 0;
    uint64_t     artHashValue_ = 0;
    bool         artFlipInit_ = false;
    ComPtr<ID2D1Bitmap> pillArtOld_;
    ComPtr<ID2D1Bitmap> pillArtLast_;
    double       pillArtStart_ = -1.0;
    double       pillArtLastDrawn_ = -1.0;
    double       pillArtFullAt_ = -1.0;
    double       artOuterLast_ = -1.0;
    float        artOuterAlpha_ = 1.0f;
    bool         upkeepPending_ = false;
    double       lastUpkeepAt_ = -1e9;
    bool         islandHiding_ = false;
    float        artMorphLin_ = 0.0f;
    double       artMorphLast_ = -1.0;
    float        artBadgeAlpha_ = 1.0f;
    double       pillTitlePendingAt_ = -1.0;
    uint64_t     pillArtHash_ = 0;
    std::wstring pillTitle_;
    float        pillArtDir_ = 1.0f;
    bool         pillArtPulse_ = false;
    bool         pillArtInit_ = false;
    bool         expandedAnim_ = false;
    bool         pillCoverAnim_ = false;
    bool         specInit_ = false;
    double       specLastDrawn_ = -1.0;
    double       specStart_ = -1.0;
    size_t       specKey_ = 0;
    float        specT_ = -1.0f;
    float        specDir_ = 1.0f;
    float        specPhase_ = 0.0f;
    float        specBass_ = 0.0f;
    float        specBassSlow_ = 0.0f;
    float        specKick_ = 0.0f;
    float        specPeak_[kSpectrumBands] = {};
    float        specPeakVel_[kSpectrumBands] = {};
    float        progressAmp_ = 1.0f;
    double       progressLastTime_ = -1.0;


    int          swapPhase_ = 0;
    double       swapStart_ = 0.0;
    double       swapLastUpdate_ = -1.0;
    float        swapDir_ = 1.0f;
    unsigned     swapSeenSeq_ = 0;
    std::wstring swapTarget_;
    ComPtr<ID2D1Layer> swapGroupLayer_;
    D2D1_MATRIX_3X2_F swapGroupOldTransform_ = D2D1::Matrix3x2F::Identity();
    bool         dockInit_ = false;
    int          dockSlotCount_ = 0;
    double       dockLastDrawn_ = -1.0;
    float        dockIndPos_ = 0.0f;
    float        dockIndFrom_ = 0.0f;
    float        dockIndTarget_ = 0.0f;
    double       dockIndStart_ = -1.0;
    float        dockHover_[MediaLayout::kDockMaxSlots] = {};
    float        dockPress_[MediaLayout::kDockMaxSlots] = {};
    ComPtr<ID2D1Bitmap> dockIconBitmap_[MediaLayout::kDockMaxSlots];
    uint64_t     dockIconGen_[MediaLayout::kDockMaxSlots] = {};
    MarqueeLayoutCache marqueeSourceCache_;


    int          tabContext_ = -1;
    int          tabCount_ = 0;
    bool         tabInit_ = false;
    bool         tabAnimating_ = false;
    float        tabPos_ = 0.0f;
    float        tabTarget_ = 0.0f;
    float        tabVel_ = 0.0f;
    float        tabDir_ = 1.0f;
    double       tabLastDrawn_ = -1.0;
    ComPtr<ID2D1Layer> tabLayer_;


    std::vector<ComPtr<ID2D1SolidColorBrush>> brushPool_;
    size_t brushPoolUsed_ = 0;
    std::vector<ComPtr<ID2D1Layer>> layerPool_;
    size_t layerPoolUsed_ = 0;
    ComPtr<ID2D1SolidColorBrush> raisedBrush_;
    ComPtr<ID2D1SolidColorBrush> raisedStrongBrush_;
    LinearGradientSlot depthGrad_;
    LinearGradientSlot trackGrad_;
    RadialGradientSlot bloomGrad_;
    ShapeEntry shapeCache_[kShapeCacheSize];
    uint64_t shapeClock_ = 0;
};

Activity ActivityForKind(IslandKind kind, const Settings& settings, const SharedState& state) {
    Activity activity;
    activity.kind = kind;

    switch (kind) {
        case IslandKind::Media:
            activity.width = 150.0f;
            activity.height = 44.0f;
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
        case IslandKind::Brightness:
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
        case IslandKind::Bluetooth:
            activity.width = 280.0f;
            activity.height = 54.0f;
            break;
        case IslandKind::Timer:
            activity.width = 260.0f;
            activity.height = 54.0f;
            break;
        case IslandKind::DoNotDisturb:
            activity.width = 220.0f;
            activity.height = 42.0f;
            break;
        case IslandKind::Lookup:


            activity.width = LookupLayout::kWidth;
            activity.height = 42.0f;
            break;
        case IslandKind::Idle:
        default:
            if (settings.autoHideIdleSeconds == -1 && !state.system.micActive && !state.system.cameraActive) {
                activity.width = 0.0f;
                activity.height = 0.0f;
            } else {


                activity.width = settings.weather ? 170.0f : 96.0f;
                activity.height = IdleStripLayout::kHeight;
            }
            break;
    }

    activity.width *= settings.sizeScale;
    activity.height *= settings.sizeScale;
    return activity;
}

std::vector<IslandKind> ChooseActivities(const SharedState& state, const Settings& settings, double now) {
    std::vector<IslandKind> activities;

    if (settings.quickLookup && state.lookup.active && now < state.lookup.expiresAt) {
        activities.push_back(IslandKind::Lookup);
    }

    if (state.clipboard.active && now < state.clipboard.expiresAt) {
        activities.push_back(IslandKind::Clipboard);
    }


    if (settings.capsLock && state.capsLock.active && now < state.capsLock.expiresAt) {
        activities.push_back(IslandKind::CapsLock);
    }
    if (state.device.active && now < state.device.expiresAt) {
        activities.push_back(IslandKind::Device);
    }
    if (settings.bluetoothIndicator && state.bluetoothDevice.active &&
        now < state.bluetoothDevice.expiresAt) {
        activities.push_back(IslandKind::Bluetooth);
    }
    if (settings.doNotDisturbIndicator && state.doNotDisturb.active &&
        now < state.doNotDisturb.expiresAt) {
        activities.push_back(IslandKind::DoNotDisturb);
    }
    if (settings.volume && state.volume.active && now < state.volume.expiresAt) {
        activities.push_back(IslandKind::Volume);
    }
    if (settings.brightness && state.brightness.active && now < state.brightness.expiresAt) {
        activities.push_back(IslandKind::Brightness);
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
    if (settings.timerEnabled &&
        ((state.timer.justFinished && now < state.timer.finishedExpiresAt) ||
         state.timer.active)) {
        activities.push_back(IslandKind::Timer);
    }
    if (settings.media && state.media.available) {
        activities.push_back(IslandKind::Media);
    }

    if (activities.empty()) {
        activities.push_back(IslandKind::Idle);
    }

    return activities;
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
                const bool capsOn = (GetKeyState(VK_CAPITAL) & 0x0001) != 0;
                const bool numOn = (GetKeyState(VK_NUMLOCK) & 0x0001) != 0;
                if (HWND hwnd = g_hwnd) {
                    const LPARAM state = (capsOn ? 1 : 0) | (numOn ? 2 : 0);
                    PostMessageW(hwnd, WM_APP_CAPSLOCK, kbd->vkCode, state);
                }
            }
        }
    }
    return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}


static bool CapsLockHookWanted() {
    return g_settings.capsLock;
}


void NotifyKeyboardThreadSettingChanged() {
    if (g_keyboardThreadId != 0) {
        PostThreadMessageW(g_keyboardThreadId, WM_NULL, 0, 0);
    }
}

DWORD WINAPI KeyboardThreadProc(void*) {


    while (!g_hwnd && WaitForSingleObject(g_stopEvent, 10) == WAIT_TIMEOUT) {
    }

    bool quit = false;
    while (!quit && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const bool wanted = CapsLockHookWanted();
        if (wanted && !g_keyboardHook) {
            g_keyboardHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
        } else if (!wanted && g_keyboardHook) {
            UnhookWindowsHookEx(g_keyboardHook);
            g_keyboardHook = nullptr;
        }


        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) {
            break;
        }


        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1000, QS_ALLINPUT);
    }

    if (g_keyboardHook) {
        UnhookWindowsHookEx(g_keyboardHook);
        g_keyboardHook = nullptr;
    }
    return 0;
}


HHOOK g_mouseHook = nullptr;
HANDLE g_mouseThread = nullptr;
DWORD g_mouseThreadId = 0;


inline void NotifyMouseThreadParkedChanged() {
    if (g_mouseThreadId != 0) {
        PostThreadMessageW(g_mouseThreadId, WM_NULL, 0, 0);
    }
}
std::atomic<int64_t> g_lastMouseWakeCheckMs = 0;

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_MOUSEMOVE &&
        g_settings.unhideOnHover &&
        g_autoHiddenParked.load(std::memory_order_relaxed)) {
        const int64_t nowMs = static_cast<int64_t>(GetTickCount64());
        const int64_t last = g_lastMouseWakeCheckMs.load(std::memory_order_relaxed);
        if (nowMs - last >= 60) {
            g_lastMouseWakeCheckMs.store(nowMs, std::memory_order_relaxed);
            auto* info = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
            HWND hwnd = g_hwnd;
            RECT dockRect = GetIslandDockRect();
            if (hwnd && PtInRect(&dockRect, info->pt)) {
                g_autoHiddenParked = false;
                PostMessageW(hwnd, WM_APP_MOUSE_WAKE, 0, 0);
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}


static bool MouseWakeHookWanted() {
    return g_settings.unhideOnHover &&
           g_autoHiddenParked.load(std::memory_order_relaxed);
}

DWORD WINAPI MouseThreadProc(void*) {
    while (!g_hwnd && WaitForSingleObject(g_stopEvent, 10) == WAIT_TIMEOUT) {
    }

    bool quit = false;
    while (!quit && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        const bool wanted = MouseWakeHookWanted();
        if (wanted && !g_mouseHook) {
            g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);
        } else if (!wanted && g_mouseHook) {
            UnhookWindowsHookEx(g_mouseHook);
            g_mouseHook = nullptr;
        }


        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) {
            break;
        }


        MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1000, QS_ALLINPUT);
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}


namespace FileTrayStore {

std::mutex g_ioMutex;

inline std::wstring GetCurrentUserSid() {
    HANDLE hToken = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        DWORD len = 0;
        GetTokenInformation(hToken, TokenUser, nullptr, 0, &len);
        if (len > 0) {
            std::vector<BYTE> buffer(len);
            if (GetTokenInformation(hToken, TokenUser, buffer.data(), len, &len)) {
                auto* tokenUser = reinterpret_cast<TOKEN_USER*>(buffer.data());
                LPWSTR sidString = nullptr;
                if (ConvertSidToStringSidW(tokenUser->User.Sid, &sidString)) {
                    std::wstring result = sidString;
                    LocalFree(sidString);
                    CloseHandle(hToken);
                    return result;
                }
            }
        }
        CloseHandle(hToken);
    }
    wchar_t userBuf[256] = {};
    DWORD un = ARRAYSIZE(userBuf);
    if (GetUserNameW(userBuf, &un) && un > 0) {
        return userBuf;
    }
    return L"default";
}

bool ResolvePaths(std::wstring* dir, std::wstring* file) {
    wchar_t storagePath[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(storagePath, ARRAYSIZE(storagePath))) {
        return false;
    }
    const std::wstring userKey = GetCurrentUserSid();
    *dir = std::wstring(storagePath) + L"\\filetray\\" + userKey;
    *file = *dir + L"\\items.dat";
    return true;
}

std::string Escape(const std::wstring& value) {
    std::string out;
    for (const char c : LyricsCache::WideToUtf8(value)) {
        switch (c) {
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out.push_back(c); break;
        }
    }
    return out;
}

std::wstring Unescape(const std::string& value) {
    std::string out;
    out.reserve(value.size());
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '\\' && i + 1 < value.size()) {
            const char next = value[++i];
            switch (next) {
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                default: out.push_back(next); break;
            }
        } else {
            out.push_back(value[i]);
        }
    }
    return LyricsCache::Utf8ToWide(out);
}

}


void SaveFileTray() {
    bool persist = true;
    {
        std::lock_guard lock(g_settingsMutex);
        persist = g_settings.fileTrayPersist;
    }

    struct Row {
        bool isText;
        std::wstring name;
        std::wstring value;
    };
    std::vector<Row> rows;
    {
        std::lock_guard lock(g_stateMutex);
        rows.reserve(g_state.fileTrayItems.size());
        for (const FileTrayItem& item : g_state.fileTrayItems) {
            rows.push_back(Row{item.isText, item.name, item.isText ? item.text : item.path});
        }
    }

    std::lock_guard io(FileTrayStore::g_ioMutex);
    std::wstring dir, file;
    if (!FileTrayStore::ResolvePaths(&dir, &file)) {
        return;
    }

    if (!persist || rows.empty()) {
        DeleteFileW(file.c_str());
        return;
    }

    SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);

    std::string data = "DIWFT 1\n";
    for (const Row& row : rows) {
        if (row.isText) {
            data += "T\t" + FileTrayStore::Escape(row.name) + "\t" +
                    FileTrayStore::Escape(row.value) + "\n";
        } else {
            data += "F\t" + FileTrayStore::Escape(row.value) + "\n";
        }
    }

    if (!LyricsCache::WriteFileAtomic(file, data)) {
        Wh_Log(L"File Tray: could not save %s (error %lu).", file.c_str(), GetLastError());
    }
}


void LoadFileTray() {
    bool persist = true;
    int maxItems = 10;
    {
        std::lock_guard lock(g_settingsMutex);
        persist = g_settings.fileTrayPersist;
        maxItems = std::max(1, g_settings.fileTrayMaxItems);
    }

    std::lock_guard io(FileTrayStore::g_ioMutex);
    std::wstring dir, file;
    if (!FileTrayStore::ResolvePaths(&dir, &file)) {
        return;
    }
    if (!persist) {
        DeleteFileW(file.c_str());
        return;
    }

    HANDLE h = CreateFileW(file.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return;
    }

    constexpr LONGLONG kMaxBytes = 16ll * 1024 * 1024;
    std::string data;
    LARGE_INTEGER size = {};
    bool readOk = GetFileSizeEx(h, &size) && size.QuadPart > 0 && size.QuadPart <= kMaxBytes;
    if (readOk) {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        readOk = ReadFile(h, data.data(), static_cast<DWORD>(size.QuadPart), &got, nullptr) &&
                 got == static_cast<DWORD>(size.QuadPart);
    }
    CloseHandle(h);

    static const char kHeader[] = "DIWFT 1\n";
    if (!readOk || data.compare(0, sizeof(kHeader) - 1, kHeader) != 0) {
        Wh_Log(L"File Tray: saved list is unreadable; starting empty.");
        return;
    }

    std::vector<FileTrayItem> loaded;
    size_t pos = sizeof(kHeader) - 1;
    while (pos < data.size()) {
        size_t end = data.find('\n', pos);
        if (end == std::string::npos) end = data.size();
        const std::string line = data.substr(pos, end - pos);
        pos = end + 1;

        if (line.size() < 3 || line[1] != '\t') {
            continue;
        }

        FileTrayItem item;
        if (line[0] == 'T') {
            const std::string rest = line.substr(2);
            const size_t tab = rest.find('\t');
            if (tab == std::string::npos) continue;
            item.isText = true;
            item.name = FileTrayStore::Unescape(rest.substr(0, tab));
            item.text = FileTrayStore::Unescape(rest.substr(tab + 1));
            if (item.text.empty()) continue;
            if (item.name.empty()) item.name = L"Text";
        } else if (line[0] == 'F') {
            item.path = FileTrayStore::Unescape(line.substr(2));
            if (item.path.empty()) continue;
            item.name = BaseNameFromPath(item.path);
            if (item.name.empty()) item.name = item.path;

            WIN32_FILE_ATTRIBUTE_DATA attr = {};
            const bool exists =
                GetFileAttributesExW(item.path.c_str(), GetFileExInfoStandard, &attr) != 0;
            if (exists) {
                item.isDirectory = (attr.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                item.sizeBytes =
                    (static_cast<uint64_t>(attr.nFileSizeHigh) << 32) | attr.nFileSizeLow;
            }


            SHFILEINFOW info = {};
            UINT flags = SHGFI_ICON | SHGFI_LARGEICON;
            if (!exists) flags |= SHGFI_USEFILEATTRIBUTES;
            if (SHGetFileInfoW(item.path.c_str(), exists ? 0 : FILE_ATTRIBUTE_NORMAL, &info,
                               sizeof(info), flags) &&
                info.hIcon) {
                item.icon = IconToPixelsRef(info.hIcon, 32);
                DestroyIcon(info.hIcon);
            }
        } else {
            continue;
        }
        loaded.push_back(std::move(item));
    }

    if (loaded.empty()) {
        return;
    }

    std::lock_guard lock(g_stateMutex);
    auto& items = g_state.fileTrayItems;

    items.insert(items.begin(), std::make_move_iterator(loaded.begin()),
                 std::make_move_iterator(loaded.end()));
    while (items.size() > static_cast<size_t>(maxItems)) {
        items.erase(items.begin());
    }
    Wh_Log(L"File Tray: restored %zu item(s).", items.size());
}

bool TrayModuleEnabled() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings.fileTrayModule;
}

void AddPathsToFileTrayCore(const std::vector<std::wstring>& paths) {
    int maxItems = 10;
    {
        std::lock_guard lock(g_settingsMutex);
        maxItems = std::max(1, g_settings.fileTrayMaxItems);
    }

    std::vector<FileTrayItem> added;
    added.reserve(paths.size());
    for (const std::wstring& path : paths) {
        FileTrayItem item;
        item.path = path;
        item.name = BaseNameFromPath(path);
        if (item.name.empty()) {
            item.name = path;
        }

        WIN32_FILE_ATTRIBUTE_DATA attr = {};
        if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attr)) {
            item.isDirectory = (attr.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            item.sizeBytes = (static_cast<uint64_t>(attr.nFileSizeHigh) << 32) | attr.nFileSizeLow;
        }

        SHFILEINFOW info = {};
        if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info), SHGFI_ICON | SHGFI_LARGEICON) && info.hIcon) {
            item.icon = IconToPixelsRef(info.hIcon, 32);
            DestroyIcon(info.hIcon);
        }
        added.push_back(std::move(item));
    }

    if (added.empty()) {
        return;
    }

    std::lock_guard lock(g_stateMutex);
    for (auto& item : added) {

        auto existing = std::find_if(g_state.fileTrayItems.begin(), g_state.fileTrayItems.end(),
                                     [&](const FileTrayItem& other) {
                                         return _wcsicmp(other.path.c_str(), item.path.c_str()) == 0;
                                     });
        if (existing != g_state.fileTrayItems.end()) {
            g_state.fileTrayItems.erase(existing);
        }
        g_state.fileTrayItems.push_back(std::move(item));
    }
    while (g_state.fileTrayItems.size() > static_cast<size_t>(maxItems)) {
        g_state.fileTrayItems.erase(g_state.fileTrayItems.begin());
    }
}


void AddPathsToFileTray(const std::vector<std::wstring>& paths) {
    AddPathsToFileTrayCore(paths);
    SaveFileTray();
}

void RemoveFileTrayItemByPath(const std::wstring& path) {
    {
        std::lock_guard lock(g_stateMutex);
        auto& items = g_state.fileTrayItems;
        items.erase(std::remove_if(items.begin(), items.end(),
                                   [&](const FileTrayItem& item) {
                                       return _wcsicmp(item.path.c_str(), path.c_str()) == 0;
                                   }),
                    items.end());
    }
    SaveFileTray();
}

bool ExtractDropPaths(IDataObject* data, std::vector<std::wstring>* out) {
    if (!data || !out) {
        return false;
    }
    FORMATETC fmt = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM medium = {};
    if (FAILED(data->GetData(&fmt, &medium))) {
        return false;
    }


    HDROP drop = reinterpret_cast<HDROP>(medium.hGlobal);
    const UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < count; ++i) {
        const UINT len = DragQueryFileW(drop, i, nullptr, 0);
        if (len == 0) {
            continue;
        }
        std::wstring path(len, L'\0');
        DragQueryFileW(drop, i, path.data(), len + 1);
        out->push_back(std::move(path));
    }
    ReleaseStgMedium(&medium);
    return !out->empty();
}

void AddTextToFileTray(const std::wstring& rawText) {
    std::wstring text = rawText;
    while (!text.empty() && iswspace(text.back())) {
        text.pop_back();
    }
    if (text.empty()) {
        return;
    }
    constexpr size_t kMaxChars = 100000;
    if (text.size() > kMaxChars) {
        text.resize(kMaxChars);
    }


    constexpr size_t kPreviewChars = 60;
    std::wstring preview;
    bool lastSpace = true;
    bool truncated = false;
    for (wchar_t ch : text) {
        if (ch == L'\r' || ch == L'\n' || ch == L'\t') {
            ch = L' ';
        }
        if (ch == L' ') {
            if (lastSpace) continue;
            lastSpace = true;
        } else {
            lastSpace = false;
        }
        if (preview.size() >= kPreviewChars) {
            truncated = true;
            break;
        }
        preview.push_back(ch);
    }
    while (!preview.empty() && preview.back() == L' ') {
        preview.pop_back();
    }
    if (truncated) {
        preview += L"...";
    }

    int maxItems = 10;
    {
        std::lock_guard lock(g_settingsMutex);
        maxItems = std::max(1, g_settings.fileTrayMaxItems);
    }

    FileTrayItem item;
    item.isText = true;
    item.text = std::move(text);
    item.name = preview.empty() ? std::wstring(L"Text") : preview;

    std::lock_guard lock(g_stateMutex);
    auto& items = g_state.fileTrayItems;

    items.erase(std::remove_if(items.begin(), items.end(),
                               [&](const FileTrayItem& other) {
                                   return other.isText && other.text == item.text;
                               }),
                items.end());
    items.push_back(std::move(item));
    while (items.size() > static_cast<size_t>(maxItems)) {
        items.erase(items.begin());
    }
}

void CopyTextToClipboard(HWND hwnd, const std::wstring& text) {
    if (text.empty() || !OpenClipboard(hwnd)) {
        return;
    }
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (mem) {
        void* dst = GlobalLock(mem);
        if (dst) {
            memcpy(dst, text.c_str(), bytes);
            GlobalUnlock(mem);
            if (!SetClipboardData(CF_UNICODETEXT, mem)) {
                GlobalFree(mem);
            }
        } else {
            GlobalFree(mem);
        }
    }
    CloseClipboard();
}


void PasteIntoFileTray(HWND hwnd) {
    std::vector<std::wstring> paths;
    if (OpenClipboard(hwnd)) {
        HANDLE data = GetClipboardData(CF_HDROP);
        if (data) {
            HDROP drop = reinterpret_cast<HDROP>(data);
            const UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
            for (UINT i = 0; i < count; ++i) {
                const UINT len = DragQueryFileW(drop, i, nullptr, 0);
                if (len == 0) {
                    continue;
                }
                std::wstring path(len, L'\0');
                DragQueryFileW(drop, i, path.data(), len + 1);
                paths.push_back(std::move(path));
            }
        }
        CloseClipboard();
    }

    if (!paths.empty()) {
        AddPathsToFileTray(paths);
    } else {
        AddTextToFileTray(ReadClipboardText(hwnd));
        SaveFileTray();
    }

    const int tab = FileTrayTabIndex(GetSettingsCopy());
    if (tab >= 0) {
        g_idleTab = tab;
    }
    g_clickExpanded = true;
    g_layoutDirty = true;
    TriggerNudge();
}

DWORD PickTrayDropEffect(DWORD allowed) {

    if (allowed & DROPEFFECT_COPY) return DROPEFFECT_COPY;
    if (allowed & DROPEFFECT_LINK) return DROPEFFECT_LINK;
    return DROPEFFECT_NONE;
}


class TrayDropTarget final : public IDropTarget {
   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, __uuidof(IUnknown)) || IsEqualIID(riid, __uuidof(IDropTarget))) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return static_cast<ULONG>(++refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG r = --refs_;
        if (r == 0) delete this;
        return static_cast<ULONG>(r);
    }

    STDMETHODIMP DragEnter(IDataObject* data, DWORD, POINTL, DWORD* effect) override {
        accept_ = false;
        if (!g_trayInternalDrag.load() && TrayModuleEnabled() && data) {
            FORMATETC fmt = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
            accept_ = (data->QueryGetData(&fmt) == S_OK);
        }

        if (accept_) {
            tab_ = FileTrayTabIndex(GetSettingsCopy());
            if (tab_ >= 0) {
                g_idleTab = tab_;
            }
            g_trayDragOver = true;
            g_clickExpanded = true;
            g_layoutDirty = true;
            TriggerNudge();
        }
        if (effect) {
            *effect = accept_ ? PickTrayDropEffect(*effect) : DROPEFFECT_NONE;
        }
        return S_OK;
    }

    STDMETHODIMP DragOver(DWORD, POINTL, DWORD* effect) override {
        if (accept_ && tab_ >= 0) {
            g_idleTab = tab_;
        }
        if (effect) {
            *effect = accept_ ? PickTrayDropEffect(*effect) : DROPEFFECT_NONE;
        }
        return S_OK;
    }

    STDMETHODIMP DragLeave() override {
        accept_ = false;
        g_trayDragOver = false;
        g_layoutDirty = true;
        return S_OK;
    }

    STDMETHODIMP Drop(IDataObject* data, DWORD, POINTL, DWORD* effect) override {
        std::vector<std::wstring> paths;
        const bool ok = accept_ && ExtractDropPaths(data, &paths);
        accept_ = false;

        if (ok) {
            AddPathsToFileTray(paths);
            const int tab = FileTrayTabIndex(GetSettingsCopy());
            if (tab >= 0) {
                g_idleTab = tab;
            }
            g_clickExpanded = true;
            g_layoutDirty = true;
            TriggerNudge();
            if (effect) *effect = PickTrayDropEffect(*effect);
        } else if (effect) {
            *effect = DROPEFFECT_NONE;
        }
        g_trayDragOver = false;
        return S_OK;
    }

   private:
    std::atomic<LONG> refs_{1};
    bool accept_ = false;
    int tab_ = -1;
};

class TrayDropSource final : public IDropSource {
   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, __uuidof(IUnknown)) || IsEqualIID(riid, __uuidof(IDropSource))) {
            *ppv = static_cast<IDropSource*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return static_cast<ULONG>(++refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG r = --refs_;
        if (r == 0) delete this;
        return static_cast<ULONG>(r);
    }
    STDMETHODIMP QueryContinueDrag(BOOL escPressed, DWORD keyState) override {
        if (escPressed) return DRAGDROP_S_CANCEL;
        if (!(keyState & MK_LBUTTON)) return DRAGDROP_S_DROP;
        return S_OK;
    }
    STDMETHODIMP GiveFeedback(DWORD) override { return DRAGDROP_S_USEDEFAULTCURSORS; }

   private:
    std::atomic<LONG> refs_{1};
};


bool CreateFileDataObject(const std::wstring& path, IDataObject** out) {
    *out = nullptr;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) || !pidl) {
        return false;
    }

    ComPtr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    HRESULT hr = SHBindToParent(pidl, IID_PPV_ARGS(&parent), &child);
    if (SUCCEEDED(hr)) {
        hr = parent->GetUIObjectOf(nullptr, 1, &child, __uuidof(IDataObject), nullptr,
                                   reinterpret_cast<void**>(out));
    }
    CoTaskMemFree(pidl);
    return SUCCEEDED(hr) && *out != nullptr;
}


void StartFileTrayDrag(const std::wstring& path) {
    ComPtr<IDataObject> dataObject;
    if (!CreateFileDataObject(path, dataObject.GetAddressOf())) {
        return;
    }

    ComPtr<IDropSource> source;
    source.Attach(new TrayDropSource());

    constexpr DWORD kOkEffects = DROPEFFECT_COPY | DROPEFFECT_LINK;
    DWORD effect = DROPEFFECT_NONE;


    using SHDoDragDrop_t = HRESULT(WINAPI*)(HWND, IDataObject*, IDropSource*, DWORD, DWORD*);
    static const auto pSHDoDragDrop = reinterpret_cast<SHDoDragDrop_t>(
        GetProcAddress(GetModuleHandleW(L"shell32.dll"), "SHDoDragDrop"));

    g_trayInternalDrag = true;
    if (pSHDoDragDrop) {
        pSHDoDragDrop(nullptr, dataObject.Get(), source.Get(), kOkEffects, &effect);
    } else {
        DoDragDrop(dataObject.Get(), source.Get(), kOkEffects, &effect);
    }
    g_trayInternalDrag = false;

    g_hoveredFileTrayRow = -1;
    g_hoveredFileTrayAction = -1;
    g_layoutDirty = true;


    if (effect != DROPEFFECT_NONE && GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        RemoveFileTrayItemByPath(path);
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static POINT s_touchStart = {0, 0};
    static ULONGLONG s_touchStartTime = 0;
    static bool s_trayPressActive = false;
    static POINT s_trayPressPt = {0, 0};
    static std::wstring s_trayPressPath;
    switch (msg) {
        case WM_CREATE:
            AddClipboardFormatListener(hwnd);
            if (g_shellHookMessage == 0) g_shellHookMessage = RegisterWindowMessageW(L"SHELLHOOK");
            if (g_taskbarCreatedMessage == 0) g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
            RegisterShellHookWindow(hwnd);


            {
                g_oleInitialized = SUCCEEDED(OleInitialize(nullptr));
                ComPtr<IDropTarget> dropTarget;
                dropTarget.Attach(new TrayDropTarget());
                const HRESULT dropHr = RegisterDragDrop(hwnd, dropTarget.Get());
                if (FAILED(dropHr)) {
                    Wh_Log(L"RegisterDragDrop failed (0x%08X).", static_cast<unsigned>(dropHr));
                }
            }
            return 0;

        case WM_DROPFILES: {
            HDROP drop = reinterpret_cast<HDROP>(wParam);
            if (!g_settings.fileTrayModule) {
                DragFinish(drop);
                return 0;
            }

            const UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
            std::vector<FileTrayItem> added;
            added.reserve(count);

            for (UINT i = 0; i < count; ++i) {
                wchar_t path[MAX_PATH] = {};
                if (DragQueryFileW(drop, i, path, ARRAYSIZE(path)) == 0) {
                    continue;
                }

                FileTrayItem item;
                item.path = path;


                item.name = BaseNameFromPath(path);
                if (item.name.empty()) {
                    item.name = path;
                }

                WIN32_FILE_ATTRIBUTE_DATA attr = {};
                if (GetFileAttributesExW(path, GetFileExInfoStandard, &attr)) {
                    item.isDirectory = (attr.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                    item.sizeBytes = (static_cast<uint64_t>(attr.nFileSizeHigh) << 32) | attr.nFileSizeLow;
                }


                SHFILEINFOW info = {};
                if (SHGetFileInfoW(path, 0, &info, sizeof(info), SHGFI_ICON | SHGFI_SMALLICON) && info.hIcon) {
                    item.icon = IconToPixelsRef(info.hIcon, 32);
                    DestroyIcon(info.hIcon);
                }

                added.push_back(std::move(item));
            }
            DragFinish(drop);

            if (!added.empty()) {
                std::lock_guard lock(g_stateMutex);
                for (auto& item : added) {


                    auto existing = std::find_if(g_state.fileTrayItems.begin(), g_state.fileTrayItems.end(),
                                                 [&](const FileTrayItem& other) {
                                                     return _wcsicmp(other.path.c_str(), item.path.c_str()) == 0;
                                                 });
                    if (existing != g_state.fileTrayItems.end()) {
                        g_state.fileTrayItems.erase(existing);
                    }
                    g_state.fileTrayItems.push_back(std::move(item));
                }

                const size_t cap = static_cast<size_t>(std::max(1, g_settings.fileTrayMaxItems));
                while (g_state.fileTrayItems.size() > cap) {
                    g_state.fileTrayItems.erase(g_state.fileTrayItems.begin());
                }
            }


            const int trayTab = FileTrayTabIndex(g_settings);
            if (trayTab >= 0) {
                g_idleTab = trayTab;
            }
            g_layoutDirty = true;
            return 0;
        }

        case WM_DESTROY:
            RevokeDragDrop(hwnd);
            if (g_oleInitialized) {
                OleUninitialize();
                g_oleInitialized = false;
            }
            RemoveClipboardFormatListener(hwnd);
            DeregisterShellHookWindow(hwnd);
            return 0;


        case WM_APP_APPLY_HOTKEY:
            ApplyHideShowHotkey();
            return 0;

        case WM_APP_APPLY_BACKDROP:
            ApplyBackdropMaterial(hwnd);
            return 0;

        case WM_APP_MOUSE_WAKE:


            return 0;

        case WM_APP_CAPSLOCK: {
            if (!g_settings.capsLock) return 0;
            bool isNum = (wParam == VK_NUMLOCK);
            bool capsOn = (lParam & 1) != 0;
            bool numOn = (lParam & 2) != 0;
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

        case WM_POWERBROADCAST: {
            if (wParam == PBT_APMRESUMESUSPEND || wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMECRITICAL) {
                if (g_settingsChangedEvent) {
                    SetEvent(g_settingsChangedEvent);
                }
                {
                    std::lock_guard lock(g_stateMutex);
                    g_state.weather.lastUpdated = 0.0;
                }
                TriggerNudge();
            }
            return TRUE;
        }

        case WM_CLIPBOARDUPDATE:
            if (g_settings.clipboard) {
                CaptureClipboard(hwnd);
            }
            return 0;


        case WM_NCHITTEST: {
            POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
            ScreenToClient(hwnd, &pt);


            if (g_pillClientRect.valid) {
                const PillClientRect& r = g_pillClientRect;
                if (pt.x < r.left || pt.x > r.right || pt.y < r.top || pt.y > r.bottom) {
                    return HTTRANSPARENT;
                }
                return HTCLIENT;
            }

            RECT clientRect = {};
            GetClientRect(hwnd, &clientRect);

            const int minX = static_cast<int>(kRenderPadX);
            const int maxX = clientRect.right - static_cast<int>(kRenderPadX);
            const int minY = (g_settings.notchStyle || g_settings.borderMergedMode) ? 0 : static_cast<int>(kRenderPadY);
            const int maxY = clientRect.bottom - static_cast<int>(kRenderPadY);

            if (maxX > minX && maxY > minY) {
                if (pt.x < minX || pt.x > maxX || pt.y < minY || pt.y > maxY) {
                    return HTTRANSPARENT;
                }
            }
            return HTCLIENT;
        }

        case WM_KEYDOWN:
            if (HandleLookupKeyDown(hwnd, wParam)) return 0;
            break;

        case WM_CHAR:
            if (HandleLookupChar(static_cast<wchar_t>(wParam))) return 0;
            break;

        case WM_KILLFOCUS:

            if (g_lookupUi.open) {
                CloseLookupPanel(hwnd);
            }
            return 0;

        case WM_APP_LAYOUT_CHANGED:
            g_layoutDirty = true;
            return 0;

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                if (g_lookupUi.open) {
                    POINT cp;
                    GetCursorPos(&cp);
                    ScreenToClient(hwnd, &cp);
                    SetCursor(LoadCursorW(nullptr, LookupCursorAt(cp.x, cp.y)));
                    return TRUE;
                }
                if (g_scrubbing.load()) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }

                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);

                bool mediaActive = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = g_settings.media && g_state.media.available;
                }

                const int currentTab = NormalizedTabIndex(g_settings);
                if (mediaActive && currentTab == MediaTabIndex(g_settings)) {
                    const MediaContentPoint cp = MediaContentFromClient(pt.x, pt.y);
                    const bool velunaOn = HaloVelunaBridge::IsActiveForControls();
                    const bool hoverClickable = MediaArtHitTest(cp) ||
                                               MediaTransportHitTest(cp) != -1 ||
                                               MediaScrubFractionFromContent(cp) >= 0.0f ||
                                               g_hoveredSourceSlot.load(std::memory_order_relaxed) >= 0 ||
                                               (g_settings.mediaTabLyrics && MediaLyricsButtonHitTest(cp)) ||
                                               (velunaOn && (g_hoveredVelunaBtn.load(std::memory_order_relaxed) >= 0 ||
                                                             g_hoveredVelunaQueueRow.load(std::memory_order_relaxed) >= 0));
                    if (hoverClickable) {
                        SetCursor(LoadCursorW(nullptr, IDC_HAND));
                        return TRUE;
                    }
                }


                if (g_settings.fileTrayModule && currentTab == FileTrayTabIndex(g_settings) &&
                    (g_hoveredFileTrayRow.load(std::memory_order_relaxed) >= 0 ||
                     g_hoveredFileTrayAction.load(std::memory_order_relaxed) != -1)) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }
            }
            break;

        case WM_LBUTTONDOWN:
            {
                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);

                s_touchStart.x = xPos;
                s_touchStart.y = yPos;
                s_touchStartTime = GetTickCount64();

                if (g_lookupUi.open) {
                    s_trayPressActive = false;
                    return 0;
                }


                s_trayPressActive = false;
                if (g_settings.fileTrayModule &&
                    NormalizedTabIndex(g_settings) == FileTrayTabIndex(g_settings)) {
                    const MediaContentPoint tcp = MediaContentFromClient(xPos, yPos);
                    std::lock_guard lock(g_stateMutex);
                    const int count = static_cast<int>(g_state.fileTrayItems.size());
                    const int row = FileTrayRowAtContentPoint(tcp, count);
                    if (row >= 0 && !FileTrayRemoveHitTest(tcp, row)) {
                        s_trayPressActive = true;
                        s_trayPressPt.x = xPos;
                        s_trayPressPt.y = yPos;
                        s_trayPressPath =
                            g_state.fileTrayItems[static_cast<size_t>(count - 1 - row)].path;
                    }
                }

                bool mediaActive = false;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = g_settings.media && g_state.media.available;
                }

                const int currentTab = NormalizedTabIndex(g_settings);
                if (mediaActive && currentTab == MediaTabIndex(g_settings)) {
                    const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);


                    {
                        const DockHit dock = ResolveSourceDockHit(cp);
                        if (dock.slot >= 0) {
                            g_pressedSourceSlot = dock.slot;
                            g_layoutDirty = true;
                            return 0;
                        }
                    }

                    const int cmd = MediaTransportHitTest(cp);
                    if (cmd != -1) {
                        g_pressedMediaButton = cmd;
                        SetCapture(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }

                    const float fraction = MediaScrubFractionFromContent(cp);
                    if (fraction >= 0.0f) {
                        g_scrubDragFraction.store(fraction, std::memory_order_relaxed);
                        g_scrubbing = true;
                        g_lastLiveSeekTime = 0.0;
                        SetCapture(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }
                }
            }
            break;

        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT tme = {};
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            TrackMouseEvent(&tme);

            const int xPos = GET_X_LPARAM(lParam);
            const int yPos = GET_Y_LPARAM(lParam);

            if (g_lookupUi.open) {
                HandleLookupMouseMove(xPos, yPos);
                return 0;
            }

            if (g_scrubbing.load()) {
                const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);
                const float fraction = MediaScrubFractionUnbounded(cp);
                if (fraction < 0.0f) {
                    return 0;
                }
                g_scrubDragFraction.store(fraction, std::memory_order_relaxed);
                g_layoutDirty = true;

                const double now = NowSeconds();
                if (now - g_lastLiveSeekTime.load(std::memory_order_relaxed) >= 0.15) {
                    g_lastLiveSeekTime.store(now, std::memory_order_relaxed);
                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        SeekMediaToTicks(static_cast<int64_t>(fraction * endTicks));
                    }
                }
                return 0;
            }

            int hovered = -1;
            bool mediaActive = false;
            {
                std::lock_guard lock(g_stateMutex);
                mediaActive = g_settings.media && g_state.media.available;
            }
            const int currentTab = NormalizedTabIndex(g_settings);

            int hoveredSlot = -1;
            if (mediaActive && currentTab == MediaTabIndex(g_settings)) {
                const MediaContentPoint mediaPt = MediaContentFromClient(xPos, yPos);
                hoveredSlot = ResolveSourceDockHit(mediaPt).slot;

                hovered = hoveredSlot >= 0 ? -1 : MediaTransportHitTest(mediaPt);
            }

            if (g_hoveredMediaButton.exchange(hovered) != hovered) {
                g_layoutDirty = true;
            }
            if (g_hoveredSourceSlot.exchange(hoveredSlot) != hoveredSlot) {
                g_layoutDirty = true;
            }
            {
                bool onLyricsBtn = false;
                int hovVBtn = -1;
                int hovVRow = -1;
                if (mediaActive && currentTab == MediaTabIndex(g_settings)) {
                    const MediaContentPoint vpt = MediaContentFromClient(xPos, yPos);
                    if (g_settings.mediaTabLyrics) {
                        onLyricsBtn = MediaLyricsButtonHitTest(vpt);
                    }
                    bool velunaOn = false;
                    int qCount = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        velunaOn = HaloVelunaBridge::IsActiveLocked(g_state);
                        qCount = static_cast<int>(g_state.veluna.upNext.size());
                    }
                    if (velunaOn) {
                        hovVBtn = VelunaControlHitTest(vpt, true);
                        hovVRow = VelunaQueueRowHitTest(vpt, true, g_velunaQueueOpen.load(std::memory_order_relaxed), qCount);
                    }
                }
                if (g_hoveredLyricsBtn.exchange(onLyricsBtn) != onLyricsBtn) {
                    g_layoutDirty = true;
                }
                if (g_hoveredVelunaBtn.exchange(hovVBtn) != hovVBtn) {
                    g_layoutDirty = true;
                }
                if (g_hoveredVelunaQueueRow.exchange(hovVRow) != hovVRow) {
                    g_layoutDirty = true;
                }
            }


            int hoveredRow = -1;
            int hoveredAction = -1;
            if (g_settings.fileTrayModule && currentTab == FileTrayTabIndex(g_settings)) {
                size_t trayCount = 0;
                {
                    std::lock_guard lock(g_stateMutex);
                    trayCount = g_state.fileTrayItems.size();
                }
                const MediaContentPoint trayPt = MediaContentFromClient(xPos, yPos);
                hoveredRow = FileTrayRowAtContentPoint(trayPt, static_cast<int>(trayCount));
                if (trayCount > 0 && FileTrayClearHitTest(trayPt)) {
                    hoveredAction = -2;
                } else if (FileTrayPasteHitTest(trayPt)) {
                    hoveredAction = -3;
                } else if (hoveredRow >= 0 && FileTrayRemoveHitTest(trayPt, hoveredRow)) {
                    hoveredAction = hoveredRow;
                }
            }
            bool trayHoverChanged = false;
            if (g_hoveredFileTrayRow.exchange(hoveredRow) != hoveredRow) {
                trayHoverChanged = true;
            }
            if (g_hoveredFileTrayAction.exchange(hoveredAction) != hoveredAction) {
                trayHoverChanged = true;
            }
            if (trayHoverChanged) {
                g_layoutDirty = true;
            }


            if (s_trayPressActive) {
                if (!(wParam & MK_LBUTTON)) {
                    s_trayPressActive = false;
                } else if (abs(xPos - s_trayPressPt.x) >= GetSystemMetrics(SM_CXDRAG) ||
                           abs(yPos - s_trayPressPt.y) >= GetSystemMetrics(SM_CYDRAG)) {
                    s_trayPressActive = false;
                    const std::wstring dragPath = s_trayPressPath;
                    StartFileTrayDrag(dragPath);
                    return 0;
                }
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (g_hoveredSourceSlot.exchange(-1) != -1 || g_pressedSourceSlot.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            if (g_hoveredMediaButton.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            if (g_hoveredLyricsBtn.exchange(false)) {
                g_layoutDirty = true;
            }
            if (g_hoveredVelunaBtn.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            if (g_hoveredVelunaQueueRow.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            s_trayPressActive = false;
            if (g_hoveredFileTrayRow.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            if (g_hoveredFileTrayAction.exchange(-1) != -1) {
                g_layoutDirty = true;
            }
            return 0;

        case WM_CAPTURECHANGED:
            if (reinterpret_cast<HWND>(lParam) != hwnd) {
                if (g_scrubbing.exchange(false)) {
                    g_layoutDirty = true;
                }
                if (g_pressedMediaButton.exchange(-1) != -1) {
                    g_layoutDirty = true;
                }
                if (g_hoveredMediaButton.exchange(-1) != -1) {
                    g_layoutDirty = true;
                }
            }
            return 0;

        case WM_LBUTTONUP:
            {
                if (g_scrubbing.load()) {
                    g_scrubbing = false;
                    ReleaseCapture();

                    const float finalFraction = Clamp(g_scrubDragFraction.load(std::memory_order_relaxed), 0.0f, 1.0f);
                    int64_t endTicks = 0;
                    {
                        std::lock_guard lock(g_stateMutex);
                        endTicks = g_state.media.endTicks;
                    }
                    if (endTicks > 0) {
                        const int64_t targetTicks = static_cast<int64_t>(finalFraction * endTicks);
                        SeekMediaToTicks(targetTicks);
                        std::lock_guard lock(g_stateMutex);
                        g_state.media.positionTicks = targetTicks;
                        g_state.media.lastUpdatedTicks = GetTickCount64();
                    }
                    g_layoutDirty = true;
                    return 0;
                }

                if (g_pressedMediaButton.load() != -1) {
                    g_pressedMediaButton = -1;
                    ReleaseCapture();
                    g_layoutDirty = true;
                }
                if (g_pressedSourceSlot.exchange(-1) != -1) {
                    g_layoutDirty = true;
                }

                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);

                ULONGLONG now = GetTickCount64();
                if (s_touchStartTime > 0 && (now - s_touchStartTime) < 500) {
                    const int dx = xPos - s_touchStart.x;
                    const int dy = yPos - s_touchStart.y;
                    const int travel = abs(dy) > abs(dx) ? dy : dx;
                    if (abs(travel) > 40) {

                        if (ActiveTabCount(GetSettingsCopy()) > 1) {
                            StepIdleTab(travel > 0 ? -1 : 1);
                        }
                        s_touchStartTime = 0;
                        return 0;
                    }
                }
                s_touchStartTime = 0;

                bool mediaActive = false;
                if (HandleLookupClick(xPos, yPos)) {
                    return 0;
                }
                std::vector<IslandKind> kinds;
                {
                    std::lock_guard lock(g_stateMutex);
                    mediaActive = g_settings.media && g_state.media.available;
                    kinds = ChooseActivities(g_state, g_settings, NowSeconds());
                }


                const bool onSecondarySplit = (kinds.size() > 1 && g_pillClientRect.valid &&
                                               xPos > (g_pillClientRect.left + (g_pillClientRect.right - g_pillClientRect.left) * 0.5f));
                if (!kinds.empty() && !onSecondarySplit &&
                    (kinds[0] == IslandKind::Notification || kinds[0] == IslandKind::Clipboard)) {
                    {
                        std::lock_guard lock(g_stateMutex);
                        if (kinds[0] == IslandKind::Notification) {
                            g_state.notification.active = false;
                            g_state.notification.expiresAt = 0.0;
                        } else if (kinds[0] == IslandKind::Clipboard) {
                            g_state.clipboard.active = false;
                            g_state.clipboard.expiresAt = 0.0;
                        }
                    }
                    g_clickExpanded = false;
                    g_layoutDirty = true;
                    TriggerNudge();
                    return 0;
                }
                const bool gameMetricsPresent =
                    !kinds.empty() && kinds[0] == IslandKind::Idle &&
                    (g_settings.gameOverlay || g_gameOverlayPinned.load());

                bool expanded = g_pinnedExpanded.load() || g_clickExpanded.load();
                if (!gameMetricsPresent && !g_settings.expandOnHover && !expanded) {
                    g_clickExpanded = true;
                    g_layoutDirty = true;
                    return 0;
                }

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);
                const float height = static_cast<float>(clientRect.bottom - clientRect.top);

                const int currentTab = NormalizedTabIndex(g_settings);

                const MediaContentPoint cp = MediaContentFromClient(xPos, yPos);


                if (g_settings.fileTrayModule && currentTab == FileTrayTabIndex(g_settings)) {
                    const bool wasPressed = s_trayPressActive;
                    s_trayPressActive = false;

                    if (FileTrayPasteHitTest(cp)) {
                        PasteIntoFileTray(hwnd);
                        g_layoutDirty = true;
                        return 0;
                    }

                    std::wstring toOpen;
                    std::wstring toCopy;
                    bool changed = false;
                    {
                        std::lock_guard lock(g_stateMutex);
                        const int count = static_cast<int>(g_state.fileTrayItems.size());
                        if (count > 0 && FileTrayClearHitTest(cp)) {
                            g_state.fileTrayItems.clear();
                            changed = true;
                        } else {
                            const int row = FileTrayRowAtContentPoint(cp, count);
                            if (row >= 0) {

                                const size_t index = static_cast<size_t>(count - 1 - row);
                                if (FileTrayRemoveHitTest(cp, row)) {
                                    g_state.fileTrayItems.erase(
                                        g_state.fileTrayItems.begin() + static_cast<std::ptrdiff_t>(index));
                                    changed = true;
                                } else if (wasPressed) {
                                    const FileTrayItem& clicked = g_state.fileTrayItems[index];
                                    if (clicked.isText) {
                                        toCopy = clicked.text;
                                    } else {
                                        toOpen = clicked.path;
                                    }
                                }
                            }
                        }
                    }
                    if (changed) {
                        SaveFileTray();
                        g_hoveredFileTrayRow = -1;
                        g_hoveredFileTrayAction = -1;
                        g_layoutDirty = true;
                        return 0;
                    }
                    if (!toCopy.empty()) {
                        CopyTextToClipboard(hwnd, toCopy);
                        return 0;
                    }
                    if (!toOpen.empty()) {
                        SHELLEXECUTEINFOW sei = {sizeof(sei)};
                        sei.fMask = SEE_MASK_FLAG_NO_UI;
                        sei.lpFile = toOpen.c_str();
                        sei.nShow = SW_SHOWNORMAL;
                        ShellExecuteExW(&sei);
                        return 0;
                    }


                    return 0;
                }

                if (mediaActive && currentTab == MediaTabIndex(g_settings)) {

                    {
                        const DockHit dock = ResolveSourceDockHit(cp);
                        if (dock.slot >= 0) {
                            if (dock.overflow) {
                                POINT sp = {xPos, yPos};
                                ClientToScreen(hwnd, &sp);
                                ShowMediaSourcePopup(hwnd, sp);
                            } else if (!dock.isActive) {
                                RequestMediaSourceSwitch(dock.aumid);
                            }
                            g_layoutDirty = true;
                            return 0;
                        }
                    }

                    if (g_settings.mediaTabLyrics && MediaLyricsButtonHitTest(cp)) {
                        g_immersiveLyrics.store(!g_immersiveLyrics.load());
                        g_layoutDirty = true;
                        return 0;
                    }

                    {
                        bool velunaOn = false;
                        int qCount = 0;
                        int targetQueueIndex = -1;
                        {
                            std::lock_guard lock(g_stateMutex);
                            velunaOn = HaloVelunaBridge::IsActiveLocked(g_state);
                            qCount = static_cast<int>(g_state.veluna.upNext.size());
                            const int qRow = VelunaQueueRowHitTest(
                                cp, velunaOn, g_velunaQueueOpen.load(std::memory_order_relaxed), qCount);
                            if (qRow >= 0 && qRow < qCount) {
                                targetQueueIndex = g_state.veluna.upNext[static_cast<size_t>(qRow)].index;
                            }
                        }
                        if (velunaOn) {
                            const int vBtn = VelunaControlHitTest(cp, true);
                            if (vBtn == 0) {
                                HaloVelunaBridge::SendCommand("{\"cmd\":\"toggle_shuffle\"}");
                                g_layoutDirty = true;
                                return 0;
                            } else if (vBtn == 1) {
                                HaloVelunaBridge::SendCommand("{\"cmd\":\"toggle_like\"}");
                                g_layoutDirty = true;
                                return 0;
                            } else if (vBtn == 2) {
                                HaloVelunaBridge::SendCommand("{\"cmd\":\"cycle_repeat\"}");
                                g_layoutDirty = true;
                                return 0;
                            } else if (vBtn == 3) {
                                g_velunaQueueOpen.store(!g_velunaQueueOpen.load(std::memory_order_relaxed),
                                                        std::memory_order_relaxed);
                                g_layoutDirty = true;
                                return 0;
                            }
                            if (targetQueueIndex >= 0) {
                                HaloVelunaBridge::SendPlayQueueItem(targetQueueIndex);
                                g_layoutDirty = true;
                                return 0;
                            }
                        }
                    }

                    const int cmd = MediaTransportHitTest(cp);
                    if (cmd != -1) {
                        if (cmd == 0) g_skipTriggerPrev.fetch_add(1);
                        else if (cmd == 2) g_skipTriggerNext.fetch_add(1);
                        g_layoutDirty = true;
                        SendMediaTransportCommand(cmd);
                        return 0;
                    }


                    if (MediaScrubFractionFromContent(cp) >= 0.0f) {
                        return 0;
                    }
                }

                if (height > 50.0f) {
                    if (mediaActive) {
                        if (currentTab == MediaTabIndex(g_settings)) {
                            OpenRelevantApp();
                        }
                    } else if (kinds.empty() || kinds[0] != IslandKind::Idle) {
                        HandleStatusClickAtPoint(hwnd, lParam);
                    }
                } else {
                    if (mediaActive) {
                        OpenRelevantApp();
                    } else {
                        HandleStatusClickAtPoint(hwnd, lParam);
                    }
                }
            }
            return 0;

        case WM_MBUTTONUP:
            ToggleEndpointMute();
            return 0;

        case WM_LBUTTONDBLCLK: {
            const bool nextVal = !g_pinnedExpanded.load();
            g_pinnedExpanded.store(nextVal);
            Wh_SetIntValue(L"PinnedExpanded", nextVal ? 1 : 0);
            return 0;
        }

        case WM_MOUSEWHEEL: {


            static int s_wheelAccum = 0;
            static ULONGLONG s_lastWheelEvent = 0;
            static ULONGLONG s_lastWheelStep = 0;

            const ULONGLONG wheelNow = GetTickCount64();
            const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (delta == 0) return 0;


            if (wheelNow - s_lastWheelEvent > 220 ||
                (s_wheelAccum != 0 && ((delta > 0) != (s_wheelAccum > 0)))) {
                s_wheelAccum = 0;
            }
            s_lastWheelEvent = wheelNow;
            s_wheelAccum += delta;

            if (abs(s_wheelAccum) < WHEEL_DELTA) return 0;


            const bool precise = abs(delta) < WHEEL_DELTA;
            const ULONGLONG cooldown = precise ? 200 : 85;
            if (wheelNow - s_lastWheelStep < cooldown) {
                s_wheelAccum = s_wheelAccum > 0 ? WHEEL_DELTA : -WHEEL_DELTA;
                return 0;
            }
            s_lastWheelStep = wheelNow;
            StepIdleTab(s_wheelAccum > 0 ? -1 : 1);
            s_wheelAccum = 0;
            return 0;
        }

        case WM_RBUTTONUP: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hwnd, &pt);
            ShowContextMenu(hwnd, pt);
            return 0;
        }

        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE: {
            g_layoutDirty = true;
            PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
            return 0;
        }

        case WM_HOTKEY: {
            if (wParam == ID_LOOKUP_HOTKEY) {
                StartQuickLookup(hwnd);
                return 0;
            }
            if (wParam == ID_HIDE_SHOW_HOTKEY) {
                if (g_isFullscreen.load(std::memory_order_relaxed)) {
                    g_fullscreenOverrideVisible = !g_fullscreenOverrideVisible.load();
                    g_autoHiddenParked = false;
                    g_layoutDirty = true;
                    if (g_fullscreenOverrideVisible.load()) {
                        g_manuallyHidden = false;
                        Wh_SetIntValue(L"ManuallyHidden", 0);
                        g_hotkeyUnhideUntil.store(NowSeconds() + (g_settings.autoHideIdleSeconds > 0 ? g_settings.autoHideIdleSeconds : 6.0));
                        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    }
                } else {
                    bool isCurrentlyHidden = g_manuallyHidden.load() || g_autoHiddenParked.load();
                    if (hwnd && !IsWindowVisible(hwnd)) {
                        isCurrentlyHidden = true;
                    }
                    if (isCurrentlyHidden) {

                        g_manuallyHidden = false;
                        Wh_SetIntValue(L"ManuallyHidden", 0);
                        g_autoHiddenParked = false;
                        g_fullscreenOverrideVisible = true;
                        g_hotkeyUnhideUntil.store(NowSeconds() + (g_settings.autoHideIdleSeconds > 0 ? g_settings.autoHideIdleSeconds : 6.0));
                        g_layoutDirty = true;
                        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    } else {

                        g_manuallyHidden = true;
                        Wh_SetIntValue(L"ManuallyHidden", 1);
                        g_hotkeyUnhideUntil.store(0.0);
                        g_fullscreenOverrideVisible = false;
                        g_layoutDirty = true;
                        PostMessageW(hwnd, WM_APP_NEW_EVENT, 0, 0);
                    }
                }
            }
            return 0;
        }
    }

    if (msg == g_shellHookMessage && g_shellHookMessage != 0) {
        if (wParam == HSHELL_WINDOWCREATED) {
            CaptureShellNotification(reinterpret_cast<HWND>(lParam));
        }
        return 0;
    }

    if (msg == g_taskbarCreatedMessage && g_taskbarCreatedMessage != 0) {
        Wh_Log(L"TaskbarCreated received; re-registering shell hook window.");
        DeregisterShellHookWindow(hwnd);
        RegisterShellHookWindow(hwnd);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI RenderThreadProc(void*) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = DwmBackdrop::GetModModuleHandle();
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"Failed to register HaloIsland overlay window class (error %lu).", GetLastError());
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kWindowClass, L"HaloIsland", WS_POPUP, 0, 0, 520, 140,
        nullptr, nullptr, wc.hInstance, nullptr);
    bool createdWithDcomp = (hwnd != nullptr);
    if (!hwnd) {
        hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
            kWindowClass, L"HaloIsland", WS_POPUP, 0, 0, 520, 140,
            nullptr, nullptr, wc.hInstance, nullptr);
    }

    if (!hwnd) {
        Wh_Log(L"Failed to create Dynamic Island overlay window.");
        if (SUCCEEDED(hrCo)) {
            CoUninitialize();
        }
        return 0;
    }

    g_hwnd = hwnd;
    SetPropW(hwnd, kPropHaloSelfHudWindow, reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(1));
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    if (g_shellHookMessage == 0) g_shellHookMessage = RegisterWindowMessageW(L"SHELLHOOK");
    if (g_taskbarCreatedMessage == 0) g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    using ChangeWindowMessageFilterEx_t = BOOL(WINAPI*)(HWND, UINT, DWORD, PVOID);
    static auto pChangeWindowMessageFilterEx = reinterpret_cast<ChangeWindowMessageFilterEx_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "ChangeWindowMessageFilterEx"));
    if (pChangeWindowMessageFilterEx) {
        if (g_shellHookMessage) pChangeWindowMessageFilterEx(hwnd, g_shellHookMessage, 1 , nullptr);
        if (g_taskbarCreatedMessage) pChangeWindowMessageFilterEx(hwnd, g_taskbarCreatedMessage, 1 , nullptr);
    } else {
        using ChangeWindowMessageFilter_t = BOOL(WINAPI*)(UINT, DWORD);
        static auto pChangeWindowMessageFilter = reinterpret_cast<ChangeWindowMessageFilter_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "ChangeWindowMessageFilter"));
        if (pChangeWindowMessageFilter) {
            if (g_shellHookMessage) pChangeWindowMessageFilter(g_shellHookMessage, 1 );
            if (g_taskbarCreatedMessage) pChangeWindowMessageFilter(g_taskbarCreatedMessage, 1 );
        }
    }
    EnableBlurBehind(hwnd);
    ApplyBackdropMaterial(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    ApplyHideShowHotkey();

    if (g_settings.autoHideIdleSeconds == 0) {
        g_manuallyHidden = false;
        Wh_SetIntValue(L"ManuallyHidden", 0);
    } else {
        g_manuallyHidden = Wh_GetIntValue(L"ManuallyHidden", 0) != 0;
    }
    if (g_manuallyHidden.load()) {
        ShowWindow(hwnd, SW_HIDE);
    }

    Renderer renderer;
    if (!renderer.Initialize(hwnd, createdWithDcomp)) {
        if (createdWithDcomp) {
            DestroyWindow(hwnd);
            hwnd = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kWindowClass, L"HaloIsland", WS_POPUP, 0, 0, 520, 140,
                nullptr, nullptr, wc.hInstance, nullptr);
            if (!hwnd || !renderer.Initialize(hwnd, false)) {
                if (hwnd) DestroyWindow(hwnd);
                g_hwnd = nullptr;
                if (SUCCEEDED(hrCo)) CoUninitialize();
                return 0;
            }
            g_hwnd = hwnd;
            SetPropW(hwnd, kPropHaloSelfHudWindow, reinterpret_cast<HANDLE>(1));
            SetPropW(hwnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(1));
            SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            ApplyHideShowHotkey();
        } else {
            DestroyWindow(hwnd);
            g_hwnd = nullptr;
            if (SUCCEEDED(hrCo)) CoUninitialize();
            return 0;
        }
    }


    LoadFileTray();


    bool highResTimer = false;


    constexpr double kHighResTimerHoldSec = 0.5;
    double lastAnimatingAt = -1.0;

    auto setHighResTimer = [&](bool want) {
        if (want == highResTimer) {
            return;
        }
        if (want) {
            if (timeBeginPeriod(1) == TIMERR_NOERROR) {
                highResTimer = true;
            }
        } else {
            timeEndPeriod(1);
            highResTimer = false;
        }
    };

    SpringValue widthSpring;
    SpringValue heightSpring;
    SpringValue nudgeSpring;
    SpringValue volumeBarSpring;
    widthSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 120.0f) * g_settings.sizeScale);
    heightSpring.Reset((g_settings.autoHideIdleSeconds == -1 ? 0.0f : 36.0f) * g_settings.sizeScale);
    nudgeSpring.Reset(0.0f);

    IslandKind previousPrimary = IslandKind::Idle;
    auto previousFrame = std::chrono::steady_clock::now();
    auto nextFrameTarget = previousFrame;
    double nextBatteryPoll = 0.0;
    double nextProgressPoll = 0.0;
    double nextSystemPoll = 0.0;
    double nextBrightnessPoll = 0.0;
    double nextPrivacyPoll = 0.0;
    bool wasManuallyHidden = false;
    bool wasAutoHiddenParked = false;
    bool parkedForFullscreen = false;

    static double lastInteractionTime = NowSeconds();
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        MSG message = {};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_APP_NEW_EVENT) {
                nudgeSpring.value = -6.0f;
                nudgeSpring.velocity = 0.0f;
                nudgeSpring.target = 0.0f;
                lastInteractionTime = NowSeconds();
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        BindVolumeEndpoint();

        bool justUnhidden = false;

        if (g_manuallyHidden.load()) {


            g_autoHiddenParked = false;
            wasAutoHiddenParked = false;

            if (!wasManuallyHidden) {


                ShowWindow(hwnd, SW_HIDE);
                DwmBackdrop::HideAll();
                renderer.PauseWgcCapture();
                g_audioCaptureNeeded.store(false, std::memory_order_relaxed);
                wasManuallyHidden = true;
            }
            previousFrame = std::chrono::steady_clock::now();


            setHighResTimer(false);
            MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
            nextFrameTarget = std::chrono::steady_clock::now();
            continue;
        }


        {
            static bool prevParkedForHook = false;
            const bool parkedNow = g_autoHiddenParked.load(std::memory_order_relaxed);
            if (parkedNow != prevParkedForHook) {
                prevParkedForHook = parkedNow;
                NotifyMouseThreadParkedChanged();
            }
        }

        if (g_autoHiddenParked.load()) {
            if (g_settings.autoHideIdleSeconds == 0 && !parkedForFullscreen) {
                g_autoHiddenParked = false;
            } else {
                previousFrame = std::chrono::steady_clock::now();

                setHighResTimer(false);
                if (parkedForFullscreen) {
                    MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, 1500, QS_ALLINPUT);
                    const bool stillFullscreen =
                        g_settings.autoHideFullscreen && IsForegroundFullscreen(hwnd);
                    g_isFullscreen.store(stillFullscreen, std::memory_order_relaxed);
                    if (!stillFullscreen) {
                        g_fullscreenOverrideVisible = false;
                        g_autoHiddenParked = false;
                    } else if (g_fullscreenOverrideVisible.load()) {
                        g_autoHiddenParked = false;
                    }
                } else {
                    MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, INFINITE, QS_ALLINPUT);
                }
                nextFrameTarget = std::chrono::steady_clock::now();
                continue;
            }
        }

        if (wasManuallyHidden) {


            wasManuallyHidden = false;
            justUnhidden = true;
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            lastInteractionTime = NowSeconds();
            g_layoutDirty = true;
            previousFrame = std::chrono::steady_clock::now();
            nextFrameTarget = previousFrame;
        }

        if (wasAutoHiddenParked && !g_autoHiddenParked.load()) {


            wasAutoHiddenParked = false;
            justUnhidden = true;
            ShowWindow(hwnd, SW_SHOWNOACTIVATE);
            lastInteractionTime = NowSeconds();
            g_layoutDirty = true;
            previousFrame = std::chrono::steady_clock::now();
            nextFrameTarget = previousFrame;
        }

        const double now = NowSeconds();


        const bool tabBusy = g_tabAnimating.load(std::memory_order_relaxed) &&
                             (now - g_tabLastPaintAt.load(std::memory_order_relaxed)) < 0.25;

        const bool springBusy =
            std::fabs(widthSpring.value - widthSpring.target) > 0.5f ||
            std::fabs(heightSpring.value - heightSpring.target) > 0.5f ||
            std::fabs(widthSpring.velocity) > 0.5f ||
            std::fabs(heightSpring.velocity) > 0.5f;
        const bool pollBusy = tabBusy || springBusy;
        if (now >= nextBatteryPoll) {
            UpdateBatterySnapshot();
            nextBatteryPoll = now + 15.0;
        }
        if (now >= nextProgressPoll) {
            UpdateProgressSnapshot();
            nextProgressPoll = now + 0.25;
        }
        if (!pollBusy && now >= nextPrivacyPoll) {
            UpdatePrivacyIndicators();
            nextPrivacyPoll = now + 2.0;
        }

        bool timerJustCompleted = false;
        SharedState snapshot;
        {
            std::lock_guard lock(g_stateMutex);
            snapshot = g_state;
            if (g_state.timer.active && g_state.timer.running && now >= g_state.timer.endsAt) {
                g_state.timer.active = false;
                g_state.timer.running = false;
                g_state.timer.justFinished = true;
                g_state.timer.finishedExpiresAt = now + 6.0;
                timerJustCompleted = true;
            }
            if (g_state.timer.justFinished && now >= g_state.timer.finishedExpiresAt) {
                g_state.timer.justFinished = false;
            }
            snapshot.timer = g_state.timer;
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
            if (g_state.brightness.active && now >= g_state.brightness.expiresAt) {
                g_state.brightness.active = false;
                snapshot.brightness.active = false;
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
            if (timerJustCompleted) {
                TriggerNudge();
        }


        if (g_lookupUi.open &&
            (!g_settings.quickLookup || !snapshot.lookup.active || now >= snapshot.lookup.expiresAt)) {
            CloseLookupPanel(hwnd);
        }

        const std::vector<IslandKind> kinds = ChooseActivities(snapshot, g_settings, now);
        g_lyricsTabAvailable.store(
            g_settings.lyrics && g_settings.media && snapshot.media.available,
            std::memory_order_relaxed);
        Activity primary = ActivityForKind(kinds[0], g_settings, snapshot);
        std::optional<Activity> secondary;
        if (kinds.size() >= 2) {
            secondary = ActivityForKind(kinds[1], g_settings, snapshot);
        }

        const bool pinned = g_pinnedExpanded.load();

        if (primary.kind != previousPrimary) {
            if (primary.kind != IslandKind::Idle) {
                nudgeSpring.value = -6.0f;
                nudgeSpring.velocity = 0.0f;
                nudgeSpring.target = 0.0f;
            }
            lastInteractionTime = now;
        }
        previousPrimary = primary.kind;

        POINT cursor = {};
        GetCursorPos(&cursor);


        const bool flushTopNow = g_settings.notchStyle || g_settings.borderMergedMode;
        const StageLayout hoverStage =
            ComputeStageLayout(g_settings, widthSpring.value, heightSpring.value);
        const float hoverTop = hoverStage.pillTop +
            (flushTopNow ? std::max(0.0f, nudgeSpring.value) : nudgeSpring.value);
        RECT pillRect = {
            hoverStage.origin.x + static_cast<int>(std::lround(hoverStage.pillLeft)),
            hoverStage.origin.y + static_cast<int>(std::lround(hoverTop)),
            hoverStage.origin.x + static_cast<int>(std::lround(hoverStage.pillLeft + widthSpring.value)),
            hoverStage.origin.y + static_cast<int>(std::lround(hoverTop + heightSpring.value))
        };

        bool hover = false;
        if (widthSpring.value > 1.0f && heightSpring.value > 1.0f) {
            hover = PtInRect(&pillRect, cursor) != FALSE;
        } else if (g_settings.unhideOnHover) {
            RECT dockRect = GetIslandDockRect();
            hover = PtInRect(&dockRect, cursor) != FALSE;
        }


        if (g_trayDragOver.load(std::memory_order_relaxed)) {
            hover = true;
        }

        bool needsRender = false;

        if (!hover && g_clickExpanded.load()) {
            g_clickExpanded = false;
            needsRender = true;
        }
        if (!hover && g_hoveredMediaButton.load() != -1) {
            g_hoveredMediaButton = -1;
            needsRender = true;
        }


        const bool recentTrackChange = g_settings.mediaAutoExpand &&
                                       !MediaExpandBlocked(snapshot.media) &&
                                       primary.kind == IslandKind::Media &&
                                       snapshot.media.playing &&
                                       !snapshot.media.title.empty() &&
                                       (now - snapshot.media.titleChangedAt < 5.0);

        bool isTransientAlert = (primary.kind == IslandKind::Clipboard ||
                                 primary.kind == IslandKind::Notification ||
                                 primary.kind == IslandKind::Volume ||
                                 primary.kind == IslandKind::Brightness ||
                                 primary.kind == IslandKind::BatteryLow ||
                                 primary.kind == IslandKind::CapsLock ||
                                 primary.kind == IslandKind::Device ||
                                 primary.kind == IslandKind::Bluetooth ||
                                 primary.kind == IslandKind::DoNotDisturb ||
                                 primary.kind == IslandKind::Lookup ||
                                 recentTrackChange);

        const bool unhideGraceActive = (now < g_hotkeyUnhideUntil.load());
        const bool hoverUnhides = g_settings.unhideOnHover && hover;

        bool currentlyHidden = false;
        if (!unhideGraceActive) {
            if (g_settings.autoHideIdleSeconds == -1 && !isTransientAlert && !pinned) {
                currentlyHidden = true;
            } else if (g_settings.autoHideIdleSeconds > 0) {
                currentlyHidden = (now - lastInteractionTime > g_settings.autoHideIdleSeconds);
            }
        }

        bool isHoverExpanded = g_settings.expandOnHover ? hover : (hover && g_clickExpanded.load());
        const bool gameMetricsPresent = primary.kind == IslandKind::Idle &&
            (g_settings.gameOverlay || g_gameOverlayPinned.load());
        if (gameMetricsPresent) {
            isHoverExpanded = false;
        }

        if (currentlyHidden && !g_settings.unhideOnHover) {
            isHoverExpanded = false;
        } else if (isHoverExpanded || hoverUnhides || pinned || isTransientAlert || unhideGraceActive) {
            lastInteractionTime = now;
        }

        bool isHidden = false;
        if (!unhideGraceActive) {
            if (g_settings.autoHideIdleSeconds == -1 && !isTransientAlert && !isHoverExpanded && !hoverUnhides && !pinned) {
                isHidden = true;
            } else if (g_settings.autoHideIdleSeconds > 0) {
                if (hoverUnhides) {
                    isHidden = false;
                } else {
                    isHidden = (now - lastInteractionTime > g_settings.autoHideIdleSeconds);
                }
            }
        }

        static bool isFullscreen = false;
        static double lastFullscreenCheck = -1.0;
        if (now - lastFullscreenCheck > 0.5) {
            const bool newFullscreen = g_settings.autoHideFullscreen && IsForegroundFullscreen(hwnd);
            if (isFullscreen && !newFullscreen) {


                g_fullscreenOverrideVisible = false;
            }
            isFullscreen = newFullscreen;
            g_isFullscreen.store(isFullscreen, std::memory_order_relaxed);
            lastFullscreenCheck = now;
        }


        static double lastTopmostCheck = 0.0;
        if (!isFullscreen && !g_manuallyHidden.load() && !g_autoHiddenParked.load() &&
            now - lastTopmostCheck > 1.0) {
            EnsureTopmost(hwnd, &pillRect);
            lastTopmostCheck = now;
        }

        const bool micIndicatorActive = snapshot.system.micActive && g_settings.privacyDots && g_settings.privacyDotsMic;
        const bool camIndicatorActive = snapshot.system.cameraActive && g_settings.privacyDots && g_settings.privacyDotsCam;
        const bool privacyActive = micIndicatorActive || camIndicatorActive;


        const int metricTabIdx = NormalizedTabIndex(g_settings);
        const bool onHardwareMonitorTab = (metricTabIdx == HardwareMonitorTabIndex(g_settings));
        const bool hwMonitorVisible = (primary.kind == IslandKind::Idle || primary.kind == IslandKind::Media) &&
            !isFullscreen && !gameMetricsPresent && (pinned || isHoverExpanded) && onHardwareMonitorTab;
        const bool gameOverlayVisible = gameMetricsPresent && !isFullscreen;
        const bool systemMetricsVisible = hwMonitorVisible || gameOverlayVisible;

        if (g_settings.brightness && !pollBusy && now >= nextBrightnessPoll) {
            UpdateBrightnessSnapshot();
            nextBrightnessPoll = now + 0.25;
        }

        if (!pollBusy && now >= nextSystemPoll) {
            const bool needGpuStats = gameOverlayVisible || hwMonitorVisible;
            const bool needNetStats = hwMonitorVisible;

            UpdateSystemSnapshot(needGpuStats, needNetStats);
            if (!g_endpointVolume) {
                g_volumeEndpointStale = true;
            }
            nextSystemPoll = now + 1.0;
        }

        if (primary.kind == IslandKind::Idle) {
            if (!isFullscreen && (pinned || isHoverExpanded)) {
                primary.width = MediaLayout::kExpandedWidth * g_settings.sizeScale;
                primary.height = MediaLayout::kExpandedHeight * g_settings.sizeScale;
            } else if (primary.width > 0.0f) {


                primary.width =
                    renderer.MeasureIdleStrip(snapshot, g_settings, now).totalWidth *
                    g_settings.sizeScale;
            }
        }
        if (!isFullscreen && primary.kind == IslandKind::Idle &&
            (g_settings.gameOverlay || g_gameOverlayPinned.load())) {


            const int metricCount = (g_settings.gameOverlayShowCpu ? 1 : 0) +
                                    (g_settings.gameOverlayShowRam ? 1 : 0) +
                                    (g_settings.gameOverlayShowGpu ? 1 : 0) +
                                    (g_settings.gameOverlayShowDisk ? 1 : 0);

            const bool compact = g_settings.gameOverlayCompact;
            primary.width = GameOverlayLayout::Width(compact, g_settings.gameOverlayShowFps,
                                                     metricCount) * g_settings.sizeScale;
            primary.height = GameOverlayLayout::For(compact).height * g_settings.sizeScale;
        }
        if (primary.kind == IslandKind::Media) {
            if (!isFullscreen && (isHoverExpanded || pinned || recentTrackChange)) {
                primary.width = MediaLayout::kExpandedWidth * g_settings.sizeScale;
                const bool velunaExpanded = snapshot.veluna.connected &&
                                            NormalizedTabIndex(g_settings) == MediaTabIndex(g_settings) &&
                                            !g_immersiveLyrics.load(std::memory_order_relaxed);
                const float velunaExtra = VelunaUiLayout::ExtraHeight(
                    velunaExpanded,
                    g_velunaQueueOpen.load(std::memory_order_relaxed),
                    static_cast<int>(snapshot.veluna.upNext.size()));
                primary.height = (MediaLayout::kExpandedHeight + velunaExtra) * g_settings.sizeScale;

            } else {

                const float clockSection = g_settings.mediaPillClock
                    ? renderer.MeasureMediaPill(snapshot, g_settings).sectionWidth
                    : 0.0f;
                if (CollapsedLyricsActive(snapshot, g_settings)) {

                    primary.width = (kCollapsedLyricsWidth + clockSection) * g_settings.sizeScale;
                } else if (g_settings.mediaPillClock) {
                    primary.width = (MediaPillLayout::kBaseWidth + clockSection) * g_settings.sizeScale;
                }
            }
        }

        if (primary.kind == IslandKind::Lookup) {
            secondary.reset();
            if (primary.width > 1.0f) {

                const Settings lookupSettings = GetSettingsCopy();
                primary.height = renderer.MeasureLookupCard(snapshot, lookupSettings) *
                                 lookupSettings.sizeScale;
            }
        }

        const bool fullscreenSuppressed =
            isFullscreen && !g_fullscreenOverrideVisible.load(std::memory_order_relaxed);
        if ((isHidden || fullscreenSuppressed) && !privacyActive && !pinned && !isHoverExpanded && !isTransientAlert) {
            primary.width = 0.0f;
            primary.height = 0.0f;
            secondary.reset();
        }

        const bool mediaWaveformVisible =
            g_settings.media && snapshot.media.playing &&
            ((primary.kind == IslandKind::Media && primary.width > 1.0f && primary.height > 1.0f) ||
             (secondary && secondary->kind == IslandKind::Media && secondary->width > 1.0f && secondary->height > 1.0f));
        g_audioCaptureNeeded.store(mediaWaveformVisible, std::memory_order_relaxed);

        float targetWidth = primary.width;
        float targetHeight = primary.height;
        if (secondary) {
            targetWidth = primary.width + secondary->width + 12.0f * g_settings.sizeScale;
            targetHeight = std::max(primary.height, secondary->height);
        }

        widthSpring.target = targetWidth;
        heightSpring.target = targetHeight;

        if (justUnhidden || (unhideGraceActive && widthSpring.value < 0.5f && targetWidth > 1.0f)) {
            widthSpring.Reset(targetWidth);
            heightSpring.Reset(targetHeight);
            nudgeSpring.Reset(0.0f);
        }

        const auto currentFrame = std::chrono::steady_clock::now();
        float dt = std::chrono::duration<float>(currentFrame - previousFrame).count();
        previousFrame = currentFrame;
        dt = Clamp(dt, 0.001f, 0.050f);

        float styleStiffnessMult = 1.0f;
        float styleDampingMult = 1.0f;
        if (g_settings.animationStyle == AnimationStyle::Smooth) {
            styleStiffnessMult = 1.0f;
            styleDampingMult = 1.35f;
        } else if (g_settings.animationStyle == AnimationStyle::Bouncy) {
            styleStiffnessMult = 1.1f;
            styleDampingMult = 0.70f;
        } else if (g_settings.animationStyle == AnimationStyle::Snappy) {
            styleStiffnessMult = 1.5f;
            styleDampingMult = 1.25f;
        }

        const float speed = g_settings.animationSpeed;
        float widthStiffness = 280.0f * styleStiffnessMult;
        float widthDamping = 24.0f * styleDampingMult;
        if (targetWidth > widthSpring.value) {
            widthStiffness = 380.0f * styleStiffnessMult;
            widthDamping = 26.0f * styleDampingMult;
        } else if (targetWidth < widthSpring.value) {
            widthStiffness = 200.0f * styleStiffnessMult;
            widthDamping = 28.0f * styleDampingMult;
        }

        float heightStiffness = 280.0f * styleStiffnessMult;
        float heightDamping = 24.0f * styleDampingMult;
        if (targetHeight > heightSpring.value) {
            heightStiffness = 380.0f * styleStiffnessMult;
            heightDamping = 26.0f * styleDampingMult;
        } else if (targetHeight < heightSpring.value) {
            heightStiffness = 200.0f * styleStiffnessMult;
            heightDamping = 28.0f * styleDampingMult;
        }

        widthSpring.Step(dt * speed, widthStiffness, widthDamping);
        if (widthSpring.value < 0.0f) {
            widthSpring.value = 0.0f;
            widthSpring.velocity = 0.0f;
        }

        heightSpring.Step(dt * speed, heightStiffness, heightDamping);
        if (heightSpring.value < 0.0f) {
            heightSpring.value = 0.0f;
            heightSpring.velocity = 0.0f;
        }

        nudgeSpring.Step(dt * speed, 280.0f * styleStiffnessMult, 24.0f * styleDampingMult);


        if (snapshot.volume.active) {
            volumeBarSpring.target = static_cast<float>(snapshot.volume.percent);
        } else {
            volumeBarSpring.Reset(static_cast<float>(snapshot.system.volumePercent));
        }

        volumeBarSpring.Step(dt * speed, 520.0f, 46.0f);
        snapshot.volume.displayPercent = volumeBarSpring.value;

        {
            std::lock_guard lock(g_stateMutex);
            g_state.system.renderFps = ClampInt(static_cast<int>(1.0f / std::max(dt, 0.001f) + 0.5f), 0, 1000);
        }

        const bool cursorOnPill = hover ||
                                  g_scrubbing.load(std::memory_order_relaxed) ||
                                  g_trayDragOver.load(std::memory_order_relaxed) ||
                                  ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 && PtInRect(&pillRect, cursor));


        const bool ctrlHeld = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        const bool ctrlHoverCT = hover && ctrlHeld && !g_lookupUi.open;

        SetClickThrough(hwnd, !cursorOnPill || ctrlHoverCT);


        if (std::abs(widthSpring.velocity) > 0.01f || std::abs(widthSpring.target - widthSpring.value) > 0.01f ||
            std::abs(heightSpring.velocity) > 0.01f || std::abs(heightSpring.target - heightSpring.value) > 0.01f ||
            std::abs(nudgeSpring.velocity) > 0.01f || std::abs(nudgeSpring.target - nudgeSpring.value) > 0.01f ||
            std::abs(volumeBarSpring.velocity) > 0.01f || std::abs(volumeBarSpring.target - volumeBarSpring.value) > 0.01f) {
            needsRender = true;
        }


        {
            HMONITOR currentAnchor = nullptr;
            GetAnchorWorkRect(&currentAnchor);
            const float currentDpi = GetMonitorDpiScale(currentAnchor);
            static HMONITOR s_lastAnchorMon = nullptr;
            static float s_lastDpi = 0.0f;
            if (currentAnchor != s_lastAnchorMon || currentDpi != s_lastDpi) {
                s_lastAnchorMon = currentAnchor;
                s_lastDpi = currentDpi;
                std::lock_guard lock(g_settingsMutex);
                if (g_settings.autoDpiScale) {
                    g_settings.sizeScale = g_settings.baseSizeScale * currentDpi;
                } else {
                    g_settings.sizeScale = g_settings.baseSizeScale;
                }
                g_layoutDirty = true;
            }
        }


        if (g_lookupUi.open && primary.kind == IslandKind::Lookup) {
            static double s_lastLookupPaint = 0.0;
            if (now - s_lastLookupPaint >= 0.2) {
                s_lastLookupPaint = now;
                needsRender = true;
            }
        }


        if (g_tabAnimating.load(std::memory_order_relaxed)) {
            if (tabBusy) {
                needsRender = true;
            } else {


                g_tabAnimating.store(false, std::memory_order_relaxed);
            }
        }


        if (g_layoutDirty.load()) {
            needsRender = true;
        }


        static bool prevHover = false;
        static bool prevPinned = false;
        if (hover != prevHover || pinned != prevPinned) {
            needsRender = true;
            prevHover = hover;
            prevPinned = pinned;
        }


        const bool mediaShown = primary.kind == IslandKind::Media ||
                                (secondary && secondary->kind == IslandKind::Media);
        const bool mediaAnimating =
            mediaShown && (snapshot.media.playing || isHoverExpanded || pinned);


        const auto isTransientPill = [](IslandKind kind) {
            return kind == IslandKind::BatteryLow || kind == IslandKind::Clipboard ||
                   kind == IslandKind::Notification;
        };
        const auto hasCountdownBar = [](IslandKind kind) {
            return kind == IslandKind::Device || kind == IslandKind::Bluetooth ||
                   kind == IslandKind::DoNotDisturb;
        };
        const bool countdownBarsOn = g_settings.statusCountdownProgress;

        const bool continuousAnimation =
            mediaAnimating || isTransientPill(primary.kind) ||
            (secondary && isTransientPill(secondary->kind)) ||
            (countdownBarsOn && (hasCountdownBar(primary.kind) ||
                                 (secondary && hasCountdownBar(secondary->kind))));
        if (continuousAnimation) {
            needsRender = true;
        }


        if (snapshot.system.micActive || snapshot.system.cameraActive) {
            needsRender = true;
        }


        static SYSTEMTIME prevTime = {};
        const bool clockOnScreen =
            primary.kind == IslandKind::Idle ||
            (primary.kind == IslandKind::Media && g_settings.mediaPillClock);
        if (clockOnScreen && !isHidden) {
            SYSTEMTIME local = {};
            GetLocalTime(&local);
            if (local.wMinute != prevTime.wMinute) {
                needsRender = true;
                prevTime = local;
            }
        }


        int shownSecond = -1;
        const bool timerShown = primary.kind == IslandKind::Timer ||
                               (secondary && secondary->kind == IslandKind::Timer);
        if (timerShown && snapshot.timer.running) {
            shownSecond = static_cast<int>(std::ceil(snapshot.timer.endsAt - now));
        } else if (clockOnScreen && g_settings.showSeconds && !isHidden) {
            SYSTEMTIME st = {};
            GetLocalTime(&st);
            shownSecond = st.wSecond;
        }
        static int s_prevShownSecond = -1;
        if (shownSecond != s_prevShownSecond) {
            s_prevShownSecond = shownSecond;
            needsRender = true;
        }


        static uint64_t prevArtGen = 0;
        static uint64_t prevSrcIconGen = 0;
        static uint64_t prevNotifIconGen = 0;
        static uint64_t prevClipIconGen = 0;
        static int prevCpu = -1;
        static int prevRam = -1;
        static int prevDisk = -1;
        static int prevVol = -1;
        static int prevBright = -1;
        static bool prevMuted = false;
        static int prevBat = -1;
        static bool prevCharging = false;
        static int prevProg = -1;
        static std::wstring prevMediaTitle;
        static bool prevPlaying = false;


        const bool systemMetricsChanged =
            systemMetricsVisible && (snapshot.system.cpuPercent != prevCpu ||
                                     snapshot.system.memoryPercent != prevRam ||
                                     snapshot.system.diskFreePercent != prevDisk);

        if (snapshot.media.artGeneration != prevArtGen ||
            snapshot.media.sourceIconGeneration != prevSrcIconGen ||
            snapshot.media.title != prevMediaTitle ||


            snapshot.media.playing != prevPlaying ||
            snapshot.notification.icon->generation != prevNotifIconGen ||
            snapshot.clipboard.appIcon->generation != prevClipIconGen ||
            systemMetricsChanged ||
            snapshot.system.volumePercent != prevVol ||
            snapshot.system.volumeMuted != prevMuted ||
            snapshot.brightness.percent != prevBright ||
            snapshot.battery.percent != prevBat ||
            snapshot.battery.charging != prevCharging ||
            snapshot.progress.percent != prevProg) {
            needsRender = true;
            prevArtGen = snapshot.media.artGeneration;
            prevSrcIconGen = snapshot.media.sourceIconGeneration;
            prevMediaTitle = snapshot.media.title;
            prevPlaying = snapshot.media.playing;
            prevNotifIconGen = snapshot.notification.icon->generation;
            prevClipIconGen = snapshot.clipboard.appIcon->generation;
            prevCpu = snapshot.system.cpuPercent;
            prevRam = snapshot.system.memoryPercent;
            prevDisk = snapshot.system.diskFreePercent;
            prevVol = snapshot.system.volumePercent;
            prevMuted = snapshot.system.volumeMuted;
            prevBright = snapshot.brightness.percent;
            prevBat = snapshot.battery.percent;
            prevCharging = snapshot.battery.charging;
            prevProg = snapshot.progress.percent;
        }


        static bool prevCtrlHoverCT = false;
        if (ctrlHoverCT != prevCtrlHoverCT) {
            needsRender = true;
            prevCtrlHoverCT = ctrlHoverCT;
        }

        if (needsRender) {


            Settings renderSettings = GetSettingsCopy();
            if (ctrlHoverCT) {
                renderSettings.pillOpacity = Clamp(renderSettings.pillOpacity * 0.35f, 0.15f, 0.45f);
            } else if (renderSettings.themePreset == ThemePreset::Graphite && g_pillOpacityOverride.load() < 0) {
                const bool isExpanded = isHoverExpanded || pinned || isTransientAlert || (widthSpring.value > 260.0f);
                renderSettings.pillOpacity = isExpanded ? 0.98f : 0.88f;
            }

            if (renderSettings.backdropMaterial != BackdropMaterial::None &&
                !DwmBackdrop::Available()) {
                renderSettings.backdropMaterial = BackdropMaterial::None;
            }
            renderer.Render(snapshot, renderSettings, primary, secondary,
                            widthSpring.value, heightSpring.value, nudgeSpring.value,
                            hover, pinned, now);
        }


        const bool wantsAutoHiddenPark =
            !g_manuallyHidden.load() && !pinned && !isHoverExpanded && !isTransientAlert &&
            !privacyActive && (isHidden || fullscreenSuppressed) &&
            widthSpring.value < 0.5f && heightSpring.value < 0.5f &&
            std::fabs(widthSpring.velocity) < 0.5f && std::fabs(heightSpring.velocity) < 0.5f;

        if (wantsAutoHiddenPark) {
            parkedForFullscreen = fullscreenSuppressed;
            wasAutoHiddenParked = true;
            g_autoHiddenParked = true;
            ShowWindow(hwnd, SW_HIDE);
            DwmBackdrop::HideAll();
            g_audioCaptureNeeded.store(false, std::memory_order_relaxed);
            setHighResTimer(false);
            continue;
        }

        int targetFps = g_settings.targetFps;
        if (targetFps <= 0) {
            static int s_cachedRate = 60;
            static double s_rateCheckedAt = -1e9;
            if (now - s_rateCheckedAt > 2.0) {
                s_cachedRate = GetMonitorRefreshRate(hwnd);
                s_rateCheckedAt = now;
            }
            targetFps = s_cachedRate;
        }
        targetFps = ClampInt(targetFps, 30, 1000);
        double targetFrameMs = 1000.0 / static_cast<double>(targetFps);


        const bool springsAnimating =
            std::fabs(widthSpring.value - widthSpring.target) > 0.5f ||
            std::fabs(heightSpring.value - heightSpring.target) > 0.5f ||
            std::fabs(widthSpring.velocity) > 0.5f ||
            std::fabs(heightSpring.velocity) > 0.5f ||
            std::fabs(nudgeSpring.value) > 0.5f ||
            std::fabs(nudgeSpring.velocity) > 0.5f ||
            std::fabs(volumeBarSpring.value - volumeBarSpring.target) > 0.5f ||
            std::fabs(volumeBarSpring.velocity) > 0.5f ||
            g_tabAnimating.load(std::memory_order_relaxed);

        if (continuousAnimation && !springsAnimating) {
            constexpr double kContinuousFrameMs = 1000.0 / 60.0;
            targetFrameMs = std::max(targetFrameMs, kContinuousFrameMs);
        }


        if (continuousAnimation || springsAnimating) {
            lastAnimatingAt = now;
        }
        setHighResTimer(lastAnimatingAt >= 0.0 && now - lastAnimatingAt < kHighResTimerHoldSec);

        if (!needsRender) {


            WaitForSingleObject(g_stopEvent, 16);
            nextFrameTarget = std::chrono::steady_clock::now();
        } else if (springsAnimating && g_settings.targetFps <= 0 && SUCCEEDED(DwmFlush())) {


            nextFrameTarget = std::chrono::steady_clock::now();
        } else {

            nextFrameTarget += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::duration<double, std::milli>(targetFrameMs));

            auto nowTime = std::chrono::steady_clock::now();
            if (nowTime < nextFrameTarget) {
                double remainingMs = std::chrono::duration<double, std::milli>(nextFrameTarget - nowTime).count();
                if (remainingMs >= 1.5) {

                    WaitForSingleObject(g_stopEvent, static_cast<DWORD>(remainingMs - 0.5));
                }


                if (springsAnimating && targetFrameMs < 10.0) {
                    while (std::chrono::steady_clock::now() < nextFrameTarget &&
                           WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
                        std::this_thread::yield();
                    }
                }
            } else {

                nextFrameTarget = nowTime;
            }
        }
    }


    setHighResTimer(false);

    UnbindVolumeEndpoint();
    DwmBackdrop::DestroyAll();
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
    g_mediaRefreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_settingsChangedEvent) {
        return false;
    }

    g_running = true;
    g_renderThread = CreateThread(nullptr, 0, RenderThreadProc, nullptr, 0, nullptr);
    if (!g_renderThread) {
        return false;
    }

    g_mediaThread = CreateThread(nullptr, 0, MediaThreadProc, nullptr, 0, nullptr);
    g_audioThread = CreateThread(nullptr, 0, AudioThreadProc, nullptr, 0, nullptr);
    g_weatherThread = CreateThread(nullptr, 0, WeatherThreadProc, nullptr, 0, nullptr);
    g_lyricsThread = CreateThread(nullptr, 0, LyricsThreadProc, nullptr, 0, nullptr);
    g_keyboardThread = CreateThread(nullptr, 0, KeyboardThreadProc, nullptr, 0, &g_keyboardThreadId);
    g_mouseThread = CreateThread(nullptr, 0, MouseThreadProc, nullptr, 0, &g_mouseThreadId);
#if DYNAMIC_ISLAND_HAS_USER_NOTIFICATION_LISTENER
    g_notificationThread = CreateThread(nullptr, 0, NotificationThreadProc, nullptr, 0, nullptr);
#endif
    g_bluetoothThread = CreateThread(nullptr, 0, BluetoothThreadProc, nullptr, 0, nullptr);
    g_velunaThread = CreateThread(nullptr, 0, HaloVelunaBridge::ThreadProc, nullptr, 0, nullptr);
    SubscribeDndNotification();

    return true;
}

void StopThreads() {
    UnsubscribeDndNotification();
    if (g_keyboardThreadId != 0) {
        PostThreadMessageW(g_keyboardThreadId, WM_QUIT, 0, 0);
    }
    if (g_mouseThreadId != 0) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
    }
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    HaloVelunaBridge::SignalShutdown();

    HANDLE handles[] = {g_renderThread, g_mediaThread, g_audioThread, g_weatherThread, g_lyricsThread, g_notificationThread, g_keyboardThread, g_mouseThread, g_bluetoothThread, g_velunaThread};
    for (HANDLE handle : handles) {
        if (handle) {
            WaitForSingleObject(handle, 3000);
            CloseHandle(handle);
        }
    }

    g_renderThread = nullptr;
    g_mediaThread = nullptr;
    g_audioThread = nullptr;
    g_weatherThread = nullptr;
    g_lyricsThread = nullptr;
    g_notificationThread = nullptr;
    g_keyboardThread = nullptr;
    g_keyboardThreadId = 0;
    g_mouseThread = nullptr;
    g_mouseThreadId = 0;
    g_bluetoothThread = nullptr;
    g_velunaThread = nullptr;

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_settingsChangedEvent) {
        CloseHandle(g_settingsChangedEvent);
        g_settingsChangedEvent = nullptr;
    }
    if (g_mediaRefreshEvent) {
        CloseHandle(g_mediaRefreshEvent);
        g_mediaRefreshEvent = nullptr;
    }

    g_running = false;
}


bool Init() {
    LoadSettings();
    if (!StartThreads()) {
        StopThreads();
        return false;
    }
    g_layoutDirty = true;
    Wh_Log(L"HaloIsland HUD initialized.");
    return true;
}

void SettingsChanged() {
    LoadSettings();
}

void Uninit() {
    if (g_hwnd) {
        PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    }
    StopThreads();
    Wh_Log(L"HaloIsland HUD stopped.");
}
}



BOOL WhTool_ModInit() {
    return HaloIslandHud::Init() ? TRUE : FALSE;
}

void WhTool_ModSettingsChanged() {
    HaloIslandHud::SettingsChanged();
}

void WhTool_ModUninit() {
    HaloIslandHud::Uninit();
}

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
