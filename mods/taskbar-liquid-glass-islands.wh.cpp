// ==WindhawkMod==
// @id              taskbar-liquid-glass-islands
// @name            Liquid Islands
// @description     Real-time refracting glass islands for the Windows 11 taskbar and system tray.
// @version         2.1.5
// @author          lightshock
// @github          https://github.com/yellowsz13
// @donateUrl       https://ko-fi.com/lightshock
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lwindowsapp -luuid -luser32 -lgdi32 -ldwmapi -ld3d11 -ld2d1 -ldcomp -limm32 -lgdiplus
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Islands

Real-time refracting glass for the native Windows 11 taskbar, with a separate
glass island for the system tray.

![Liquid Islands preview 1](https://raw.githubusercontent.com/yellowsz13/liquid-islands/main/preview1.png)
![Liquid Islands preview 2](https://raw.githubusercontent.com/yellowsz13/liquid-islands/main/preview2.png)

![Liquid Islands demo](https://raw.githubusercontent.com/yellowsz13/liquid-islands/main/preview.gif)

## Features

- Adjustable refraction, lens curvature and chromatic dispersion
- Directional specular highlights, rim lighting and inner shading
- Independent main dock and system tray dimensions
- Per-display capture resources shared by both glass islands
- Configurable render frame rate and cached lighting maps
- Automatic wallpaper reflections for maximized and fullscreen applications
- Optional wallpaper-only reflections for both islands

## Hide the right side

**Hide entire right side** hides the primary tray, clock, date, quick settings
icons, notification area, media controls and the right glass island together.
Windows keeps its native layout space. The hidden tray does not accept mouse
input. Use Win+A for quick settings or Win+N for notifications. Turn this off
to restore the previous layout. The secondary setting works independently
when multiple monitors are enabled. Both options are off by default.

This release removes the experimental flashing background changes from 2.1.4.

## Secondary displays

Use the Secondary settings for all additional Windows taskbars. Clock inset moves
the clock and its glass together. Increasing it can shrink the main lens to avoid
overlap. Glass dimensions use DPI-scaled pixels and leave native app icons in place.
Disable both liquid glass and transparency to restore the native background.
Turn off multiple monitors to remove all secondary customizations.

## Now Playing

The player is optional and off by default. Enable it under **Enable built-in
media controls** to place controls inside the primary tray lens. The glass
and controls share one layout calculation. It accounts for native tray
icons, clock inset and DPI when sizing the lens and switching to compact
controls. An independent overlay would need to coordinate those measurements
with the glass renderer to avoid covering the clock or spilling outside the lens.

If you already use Island Media Controls, Taskbar Fluent Media Player or
another player, leave the built-in controls off. You can still adjust the
tray glass width independently.

To use the built-in player, keep the separate tray island enabled. The default
uses three solid transport icons with the glass of the island behind them.
Select Square or Horizontal in Player layout to try the inline cards.
The tray grows to fit and the main lens may narrow on smaller displays.
When space is tight the card falls back to compact controls or hides.
Use Reserved tray width if native icons are obscured.

Enable hover in settings to preview. Right-click the controls or click a cover to keep the
player open. Click outside or press Escape to close. Drag the progress
bar to seek. The bottom row cycles through available Windows media
sessions. The output button requests the Windows audio selector.
Transport, artwork, shuffle, repeat and seeking depend on the app's
Windows media session. No media is downloaded by this mod.
The clock and date use native text controls and can be adjusted separately.

## Setup

Liquid Islands is standalone. Enable Clear native taskbar background
for transparency. The clock inset moves the entire primary system tray.
Use 0 to restore its native position. The glass has its own right margin.

Preview frame, item and image radii are independent. The image clip is
applied to exposed XAML thumbnail surfaces. Separate system-composited
video surfaces may remain square. Native styling relies on Windows 11
taskbar symbols. The glass continues independently if those are unavailable.

Taskbar control references and host lookup credit
https://github.com/ramensoftware/windows-11-taskbar-styling-guide
https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-show-on-hover.wh.cpp

## Reflections

- **Wallpaper only** keeps the glass effect on both islands and ignores app
  windows, even when they overlap the taskbar. This overrides the next option.
- **Wallpaper reflection for maximized apps** switches to the wallpaper
  for maximized and fullscreen apps. It is enabled by default.
- **Window reflection distance** defaults to 4 px at 100% scaling. The
  wallpaper stays in the glass until a visible application reaches the
  rounded dock or tray. Set 0 for overlap only, or -1 for the old sampling
  behavior. This does not reduce lens power. The two wallpaper overrides
  above still take priority.
- **Reflection softness** controls the fade along a moving window edge.
  The reflected area follows the actual window footprint on each island.
  At the default 4 px reach, contact is subtle. Drag further to reveal more.
  Set softness to 0 for the old all-at-once switch.
- Progressive window reflections use the same lens, dispersion and saturation
  as the wallpaper. A soft mask blends them after refraction. **Window
  reflection blur** adds a minimum blur to the window layer only (default 0).
  If the wallpaper is unavailable, the screen strip temporarily fills the lens.
- For unrestricted live reflections disable both wallpaper options and set
  the distance to -1.

### Wallpaper Engine

Both wallpaper modes use the same refraction, dispersion, blur and lighting
settings as live reflections. Liquid Islands first tries the Wallpaper Engine
renderer and its desktop host. When direct capture is unavailable, it keeps
a clean strip of the visible desktop in memory. Moving a window across
the islands preserves this strip while monitor capture reconnects. This can include desktop
icons and may freeze while the wallpaper is covered.

If you start with a maximized app and no cached frame, the mod mirrors a
visible patch of the transparent taskbar through the lens. This temporary
reflection can repeat details and may include widgets outside the islands.
Both the wallpaper and the progressive window blend track the background.
On each monitor, the mod compares a small exposed sample with the same
area of the renderer. Repeated mismatches use the visible patch instead. During a switch the last usable reflection stays visible until
a replacement is available. If the entire background is hidden, refresh
can be delayed until some wallpaper becomes visible. The mod never loads the
Windows wallpaper file or changes Wallpaper Engine settings.

If no usable area is visible, the mod keeps the highlights while it waits.
Enable Windhawk logging to see which reflection source is active.

## Notes

- Designed for bottom taskbars. Enable Windows taskbars on all displays in extended mode. Each additional screen uses a separate capture session and GPU resources.
- Glass dimensions are scaled with Windows display DPI.
- Live screen reflections sample the strip above the taskbar to avoid
  duplicating icons. Menus and windows in that strip may be reflected.
- The right island has a manually adjustable width. Increase it to include
  additional tray icons or media controls.
- The mod changes the glass geometry and material. Native icon positioning
  and the Windows taskbar work area are controlled separately.

## Adaptive rendering

- **Video power saving** caps the wallpaper layer at 20 FPS by default.
  The lower of this cap and your frame rate limits wins. Turn it off to
  restore the wallpaper rate from 2.0. Live window controls keep their
  own frame limit. These settings do not change video decoding.
- **Reduce video memory** requests one capture buffer per session and
  reduces Direct2D caching. Disable this if your driver drops updates.
- **Visible strip only** is an optional low-memory mode. It skips direct
  wallpaper capture and samples a small visible desktop strip up to 10
  times per second. With covered desktops it mirrors an exposed patch, so
  details can repeat. Live window reflections can still start monitor
  capture. This mode can trade GPU memory for CPU and desktop readbacks.
- Each monitor can stop its screen capture when only wallpaper is needed.
  Static glass reuses its last composition. Small background checks still run
  to catch scene changes, including when the desktop is covered.
- A fullscreen app suspends both capture sessions on its own display.
  A maximized window that leaves the taskbar visible keeps the glass active.
- **Single-pass wallpaper shader** is an optional experiment for full
  wallpaper textures with refraction and zero blur. It uses the system
  shader compiler. Blur, window blends and small patches use Direct2D.
  Leave this off for the original optical rendering.
- **Log glass activity** reports presentations and the nominal BGRA
  payload of each capture pool. These are estimates of requested image
  storage, not measurements of driver VRAM or video decoder usage.
- Disable **Adaptive rendering** to restore the regular capture path.
  If a very small animation is missed, try this setting first.
- Windows capture support, display refresh rates and timer precision can
  affect actual frame rates. The FPS settings are limits, not guarantees.

## Support

If you enjoy Liquid Islands and want to help me keep improving it,
[buy me a coffee on Ko-fi](https://ko-fi.com/lightshock). Thank you! :)

## Credits

Maintained by [lightshock](https://github.com/yellowsz13).

Based on [Taskbar Liquid Glass 0.4.0](https://github.com/AlexVishnevsky/taskbar-liquid-glass)
by AlexVishnevsky, released under the MIT License. The original lens technique
draws on [Island Media Controls](https://github.com/usho-lear/island-media-controls).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- multiMonitor: true
  $name: Enable multiple monitors
  $description: Use a separate glass lens for each Windows taskbar. The music player stays on the primary monitor.
- secondaryGlassOn: true
  $name: Secondary | Enable liquid glass
  $description: Turn off both lenses but keep the secondary clock controls. 
- secondaryDockOn: true
  $name: Secondary | Show main dock glass
  $description: Keep the clock island on its own. 
- secondaryHideRightSide: false
  $name: Secondary | Hide entire right side
  $description: Hide the native tray and right glass on secondary taskbars. Requires multiple monitors.
- secondaryTrayEnabled: true
  $name: Secondary | Show clock island
  $description: Turn off to keep only the main dock. The clock stays visible. 
- secondaryTrayInset: 0
  $name: Secondary | Clock inset
  $description: Positive moves the native clock left. The clock island follows it. Range -100 to 800.
- secondaryClockTime: 17
  $name: Secondary | Time font size
  $description: 0 keeps the Windows size. Range 0 to 26.
- secondaryClockDate: 17
  $name: Secondary | Date font size
  $description: 0 keeps the Windows size. Range 0 to 26.
- secondaryClockBold: true
  $name: Secondary | Bold clock and date
- secondaryWidthPercent: 54
  $name: Secondary | Dock width (%)
  $description: Set fixed width to 0 to use this value. Range 1 to 100.
- secondaryWidthPx: 0
  $name: Secondary | Fixed dock width
  $description: Overrides the percentage when greater than 0. Range 0 to 8000.
- secondaryHeightPx: 89
  $name: Secondary | Dock height
  $description: 0 follows the native taskbar. Only changes the lens. Range 0 to 500.
- secondaryHorizontalOffset: 0
  $name: Secondary | Dock horizontal offset
  $description: Positive moves right. Range -4000 to 4000.
- secondaryVerticalOffset: -5
  $name: Secondary | Dock vertical offset
  $description: Positive moves down. Range -500 to 500.
- secondaryCornerRadius: 100
  $name: Secondary | Dock corner radius
  $description: Range 0 to 500.
- secondaryTrayWidth: 124
  $name: Secondary | Clock island width
  $description: Range 48 to 1200.
- secondaryTrayHeight: 84
  $name: Secondary | Clock island height
  $description: 0 matches the dock. Range 0 to 300.
- secondaryTrayRight: 6
  $name: Secondary | Clock island right margin
  $description: Fine adjustment in addition to the clock inset. Range 0 to 2000.
- secondaryTrayY: -3
  $name: Secondary | Clock island vertical offset
  $description: Range -300 to 300.
- secondaryTrayRadius: 95
  $name: Secondary | Clock island corner radius
  $description: Range 0 to 200.
- secondaryTrayGap: 23
  $name: Secondary | Minimum island gap
  $description: Range 2 to 400.
- secondaryClearNativeBar: true
  $name: Secondary | Transparent Windows taskbar
  $description: Turn off to keep the original Windows background. 
- secondaryBlur: 0
  $name: Secondary | Glass blur
  $description: Range 0 to 60.
- secondarySaturation: 200
  $name: Secondary | Glass saturation (%)
  $description: Range 0 to 300.
- secondaryRefraction: 100
  $name: Secondary | Refraction
  $description: Range -300 to 300.
- clearNativeBar: true
  $name: Clear native taskbar background
  $description: Disable when a different mod already provides transparency.
- clearButtons: true
  $name: Hide the white background behind taskbar icons
  $description: Includes Start and task buttons. Running indicators stay visible.
- roundPreviews: true
  $name: Round taskbar window previews
- previewRadius: 25
  $name: Preview frame corner radius (0 to 64)
- previewImageRadius: 14
  $name: Preview image corner radius (0 to 48)
  $description: Rounds the live preview surface where available. 0 leaves the image unchanged.
- previewItemRadius: 18
  $name: Preview highlight corner radius (0 to 48)
- musicEnabled: false
  $name: Enable built-in media controls
  $description: Disable other tray players first. Requires the separate tray island.
- musicLayout: compact
  $name: Player layout
  $options:
  - compact: Compact
  - square: Square (experimental)
  - horizontal: Horizontal
- musicScale: 85
  $name: Media controls size (%)
  $description: 80 to 140. The right glass island grows with the card.
- musicReserve: 0
  $name: Reserved tray width (DIP)
  $description: 0 detects the native icons. Use 180 to 320 to manually reserve space at the right.
- musicHover: false
  $name: Open player on hover
  $description: Right-click the controls to pin or close the player.
- musicDelay: 320
  $name: Hover delay (ms)
- musicHide: false
  $name: Hide player when no session is available
- clockBold: true
  $name: Bold time and date
- clockTime: 17
  $name: Time font size (0 for system size)
- clockDate: 17
  $name: Date font size (0 for system size)
- trayInset: 85
  $name: Clock and system tray inset
  $description: Positive moves left. 0 keeps the native position. Range -80 to 160.
- refraction: 100
  $name: Refraction (px)
  $description: Maximum displacement at the edge. Negative values reverse direction. 0 disables refraction.
- bezelWidth: 100
  $name: Lens thickness (px)
  $description: Depth of the curved lens area, limited to half its smaller dimension.
- lensCurve: 200
  $name: Lens curvature (%)
  $description: 100 = linear profile, 200 = quadratic profile. Lower values spread refraction further into the lens.
- edgeDirection: 2
  $name: Lens direction (0 to 2)
  $description: 0 = automatic, 1 = outward normal, 2 = inward normal. Negative refraction reverses direction.
- refractionX: 100
  $name: Horizontal refraction (%)
  $description: Relative horizontal intensity, from 0 to 100.
- refractionY: 100
  $name: Vertical refraction (%)
  $description: Relative vertical intensity, from 0 to 100.
- blur: 0
  $name: Blur (px)
  $description: 0 disables blur. Use low values for clear glass.
- dispersion: 3
  $name: Chromatic dispersion (%)
  $description: Separates red and blue refraction. 0 disables the effect and reduces GPU work.
- saturation: 200
  $name: Saturation (%)
  $description: 100 preserves the original colors. 0 gives grayscale, and 200 increases saturation.
- tintColor: "#05090909"
  $name: Tint color (#AARRGGBB)
  $description: AA is hexadecimal opacity. #00000000 disables tint.
- cornerRadius: 100
  $name: Corner radius (px)
  $description: Limited to half the smaller dimension. 100 usually produces a pill shape.
- rimHighlight: 36
  $name: Rim highlight (%)
  $description: Brightness of the thin outer highlight, independent of directional lighting.
- rimWidth: 2
  $name: Rim width (px)
  $description: 0 disables the outer highlight.
- specular: 81
  $name: Specular highlight (%)
  $description: Directional white highlight that follows the curved lens edge.
- lightAngle: 315
  $name: Light direction (degrees)
  $description: 0 = right, 90 = down, 180 = left, 270 = up.
- lightFocus: 4
  $name: Highlight focus (1 to 12)
  $description: Higher values concentrate the highlight along fewer parts of the edge.
- highlightWidth: 6
  $name: Highlight thickness (px)
  $description: Width of the inner reflection.
- secondaryLight: 36
  $name: Opposite highlight (%)
  $description: Secondary highlight on the opposite edge, relative to the primary highlight.
- innerShade: 12
  $name: Inner shading (%)
  $description: Soft darkening opposite the light source.
- shadeWidth: 9
  $name: Shade thickness (px)
  $description: Width of the inner shading.
- widthPercent: 54
  $name: Glass width (%)
  $description: Percentage of available width after margins. Native icons retain their positions.
- widthPx: 0
  $name: Fixed glass width (px)
  $description: 0 uses the percentage. A positive value overrides it.
- heightPx: 89
  $name: Glass height (px)
  $description: 0 uses the available height after margins. Native taskbar height remains unchanged.
- horizontalOffset: 0
  $name: Horizontal offset (px)
  $description: Positive values move right. Negative values move left.
- verticalOffset: -5
  $name: Vertical offset (px)
  $description: Positive values move down. Negative values move up.
- marginLeft: 16
  $name: Left margin (px)
  $description: Fine adjustment of the glass area.
- marginTop: 3
  $name: Top margin (px)
  $description: Fine adjustment of the glass area.
- marginRight: 6
  $name: Right margin (px)
  $description: Fine adjustment of the glass area.
- marginBottom: 3
  $name: Bottom margin (px)
  $description: Fine adjustment of the glass area.
- adaptiveRendering: true
  $name: Adaptive rendering
  $description: Reuse static glass, cap wallpaper updates and release unused monitor capture sessions. Turn off for the original capture path.
- videoEconomy: true
  $name: Video power saving
  $description: In adaptive mode, limit wallpaper updates to 20 FPS and defer busy GPU checks. Does not change wallpaper playback.
- lowVram: true
  $name: Reduce video memory
  $description: Use smaller capture pools and Direct2D caches in adaptive mode. Turn off if your driver has trouble with a single buffer.
- stripOnly: false
  $name: Visible strip only (experimental)
  $description: Skip full wallpaper capture in adaptive mode. Sample an exposed strip at up to 10 FPS. Reflections can repeat when covered.
- performanceLog: false
  $name: Log glass activity
  $description: Write presentation counts and requested capture buffer sizes per display every 10 seconds to the Windhawk log. No pixels are logged.
- wallpaperFps: 30
  $name: Wallpaper frame rate limit (FPS)
  $description: 10 to 60. Applies to animated backgrounds in adaptive mode. The render frame rate limit also applies.
- pauseFullscreen: true
  $name: Pause glass in fullscreen
  $description: Stop both captures on a display covered by a fullscreen app in adaptive mode. Other displays keep running.
- singlePass: false
  $name: Single-pass wallpaper shader (experimental)
  $description: Try one GPU pass per island in adaptive mode with zero blur. Edge smoothing and colors may differ slightly. Off uses Direct2D.
- maxFps: 60
  $name: Render frame rate limit (FPS)
  $description: 15 to 120. 0 removes the additional render limit. Screen capture can run more frequently.
- hideRightSide: false
  $name: Hide entire right side
  $description: Hide the primary tray, clock, date, network, sound, notification icons, media player and right glass together. Turn off to restore your settings.
- trayEnabled: true
  $name: Separate system tray island
  $description: Creates a second lens on the right with a gap between the islands.
- trayWidth: 350
  $name: System tray width (px)
  $description: 48 to 1200. Try 330 to include media controls.
- trayHeight: 84
  $name: System tray height (px)
  $description: 0 matches the main glass height.
- trayRight: 84
  $name: System tray right margin (px)
- trayY: -3
  $name: System tray vertical offset (px)
- trayRadius: 95
  $name: System tray corner radius (px)
- trayGap: 23
  $name: Minimum island gap (px)
- wallpaperOnly: false
  $name: Wallpaper only
  $description: Keep both glass islands on the wallpaper and ignore all app windows. Overrides the maximized app setting. The fallback tracks changes in exposed wallpaper beside the islands.
- wallpaperWhenMaximized: true
  $name: Wallpaper reflection for maximized apps
  $description: Switches both glass islands to the desktop background for maximized or fullscreen windows. Normal windows follow the distance setting.
- reflectionSoftness: 24
  $name: Reflection softness (px)
  $description: 1 to 96 softens the moving reflection boundary. 0 uses the 1.4 switch. Requires a nonnegative window reflection distance.
- windowBlur: 0
  $name: Window reflection blur (px)
  $description: Minimum blur on progressive window reflections only. Set 0 to use the global blur. Range 0 to 24.
- windowReach: 4
  $name: Window reflection distance (px)
  $description: 0 requires overlap, 1 to 100 allows a small gap, -1 restores legacy reflections. Scales with DPI. Wallpaper only overrides this.
- sourceGap: 8
  $name: Capture source gap (px)
  $description: Increase this if native icons extend above the glass.
- extraHeight: 0
  $name: Additional main glass height (px)
  $description: Adds up to 160 px to the selected height. The glass grows upward at the screen edge.
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 AlexVishnevsky

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <dwmapi.h>
#include <gdiplus.h>
#include <imm.h>
#include <objbase.h>
#include <ole2.h>
#include <windows.h>
#include <cstring>
#include <cwctype>
#include <deque>
#include <memory>
#include <optional>

#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <d3d11.h>
#if __has_include(<d3dcompiler.h>)
#include <d3dcompiler.h>
#endif
#include <dcomp.h>
#include <dxgi1_2.h>
#include <inspectable.h>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Metadata.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>
#include <winrt/base.h>

#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>
#undef GetCurrentTime
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#if __has_include(<winrt/Windows.Foundation.Numerics.h>)
#include <winrt/Windows.Foundation.Numerics.h>
#endif
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>

namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;

// Windhawk's Clang/MinGW SDK lacks the WinRT interop headers and ignores
// __declspec(uuid), so the interfaces are declared here with explicit IIDs.
static constexpr GUID kIID_CaptureItemInterop{
    0x3628E81B,
    0x3CAC,
    0x4C60,
    {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kIID_DxgiInterfaceAccess{
    0xA9B3D012,
    0x3DF2,
    0x4EE3,
    {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};
static constexpr GUID kIID_GraphicsCaptureItem{
    0x79C3F95B,
    0x31F7,
    0x4EC2,
    {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};

struct ICaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window,
                                              REFIID riid,
                                              void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor,
                                               REFIID riid,
                                               void** result) = 0;
};

struct IDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};

extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(
    IDXGIDevice* dxgiDevice,
    IInspectable** graphicsDevice);

#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

static const wchar_t kWindowClass[] = L"WindhawkTaskbarLiquidGlassIslands";
static constexpr UINT_PTR kTimerId = 1;
static constexpr UINT kTimerIntervalMs = 20;

struct Settings {
    bool multiMonitor = true, glassOn = true, dockOn = true;
    bool musicEnabled = false, musicHover = false, musicHide = false,
         clockBold = true;
    int musicLayout = 0, musicScale = 85, musicReserve = 0, musicDelay = 320,
        clockTime = 17, clockDate = 17;
    bool clearNativeBar = true, clearButtons = true, roundPreviews = true;
    int previewImageRadius = 14;
    int previewRadius = 25, previewItemRadius = 18, trayInset = 85;
    int refraction = 100;
    int bezelWidth = 100;
    int blur = 0;
    int cornerRadius = 100;
    int marginLeft = 16;
    int marginTop = 3;
    int marginRight = 6;
    int marginBottom = 3;
    int rimHighlight = 36;
    UINT32 tintArgb = 0x05090909;
    int lensCurve = 200, edgeDirection = 2, refractionX = 100,
        refractionY = 100;
    int dispersion = 3, saturation = 200, rimWidth = 2;
    int specular = 81, lightAngle = 315, lightFocus = 4, highlightWidth = 6;
    int secondaryLight = 36, innerShade = 12, shadeWidth = 9;
    int widthPercent = 54, widthPx = 0, heightPx = 89;
    bool adaptiveRendering = true, pauseFullscreen = true;
    bool videoEconomy = true, lowVram = true, stripOnly = false;
    bool performanceLog = false;
    bool singlePass = false;
    int wallpaperFps = 30;
    int horizontalOffset = 0, verticalOffset = -5, maxFps = 60;
    bool hideRightSide = false;
    bool trayEnabled = true;
    bool wallpaperOnly = false;
    bool wallpaperWhenMaximized = true;
    int trayWidth = 350, trayHeight = 84, trayRight = 84, trayY = -3,
        trayRadius = 95;
    int reflectionSoftness = 24;
    int windowBlur = 0;
    int windowReach = 4;
    int trayGap = 23, sourceGap = 8, extraHeight = 0;
};

// Everything the renderer needs to know about where and how to draw. All
// rectangles are in screen pixels.
namespace NowPlaying {
constexpr wchar_t className[] = L"LiquidIslandsPlayer19";
std::atomic<int> measured{0};
bool available = false, active = false;
struct Plan {
    int mode = -1, width = 0, height = 0, reserve = 0;
};
Plan plan(const Settings& o, int dpi, int limit) {
    if (!available || !o.musicEnabled || !o.trayEnabled ||
        (o.musicHide && !active))
        return {};
    auto px = [&](int v) { return MulDiv(v, dpi, 96); };
    int detected = measured.load();
    int reserve =
        px(o.musicReserve
               ? std::max(100, o.musicReserve)
               : std::max(156, (detected ? detected : 198 + o.trayInset) -
                                   o.trayRight + 5));
    for (int m = o.musicLayout;; m = 0) {
        int width = MulDiv(m == 1   ? 124
                           : m == 2 ? 246
                                    : 135,
                           dpi * o.musicScale, 9600);
        int height = MulDiv(m == 1   ? 124
                            : m == 2 ? 94
                                     : 44,
                            dpi * o.musicScale, 9600);
        int room = limit - reserve - px(14);
        if (!m)
            width = std::min(width, room);
        if (width <= room && width >= px(84))
            return {m, width, height, reserve};
        if (!m)
            return {};
    }
}
}  // namespace NowPlaying
struct Layout {
    NowPlaying::Plan player{};
    RECT dock{}, tray{}, source{};
    int trayRadius = 0;
    int Count() const { return tray.right > tray.left ? 2 : 1; }
    Layout Part(int n) const {
        Layout p = *this;
        p.glass = n ? tray : dock;
        if (n)
            p.radius = trayRadius;
        return p;
    }
    RECT glass{};
    RECT monitor{};
    RECT region{};  // Part of the monitor that is copied out of each frame.
    int radius = 0;
    int bezel = 0;
    int refraction = 0;
    float blur = 0.0f, windowBlur = 0.0f;
    float rim = 0.0f;
    UINT32 tintArgb = 0;
    int lensCurve = 145, edgeDirection = 2, refractionX = 100,
        refractionY = 100;
    int dispersion = 10, saturation = 110, rimWidth = 2;
    int specular = 68, lightAngle = 315, lightFocus = 4, highlightWidth = 6;
    int secondaryLight = 36, innerShade = 12, shadeWidth = 9;
    int maxFps = 60;

    bool operator==(Layout const& other) const {
        return EqualRect(&dock, &other.dock) && EqualRect(&tray, &other.tray) &&
               EqualRect(&source, &other.source) &&
               trayRadius == other.trayRadius &&
               EqualRect(&glass, &other.glass) &&
               EqualRect(&monitor, &other.monitor) &&
               EqualRect(&region, &other.region) && radius == other.radius &&
               bezel == other.bezel && refraction == other.refraction &&
               windowBlur == other.windowBlur &&
               blur == other.blur && rim == other.rim &&
               tintArgb == other.tintArgb && lensCurve == other.lensCurve &&
               edgeDirection == other.edgeDirection &&
               refractionX == other.refractionX &&
               refractionY == other.refractionY &&
               dispersion == other.dispersion &&
               saturation == other.saturation && rimWidth == other.rimWidth &&
               specular == other.specular && lightAngle == other.lightAngle &&
               lightFocus == other.lightFocus &&
               highlightWidth == other.highlightWidth &&
               secondaryLight == other.secondaryLight &&
               innerShade == other.innerShade &&
               shadeWidth == other.shadeWidth && maxFps == other.maxFps;
    }
};

std::mutex g_settingsMutex;
Settings g_settings, g_secondary;

// Explorer can terminate without invoking Wh_ModUninit. Only join on unload.
[[clang::no_destroy]] std::optional<std::thread> g_thread;
std::atomic<bool> g_stop{false};
std::atomic<int> g_callbacksInFlight{0};
Settings GetSettings(bool extra = false) {
    std::lock_guard lock(g_settingsMutex);
    return extra ? g_secondary : g_settings;
}

UINT32 ParseColor(PCWSTR text, UINT32 fallback) {
    if (!text) {
        return fallback;
    }
    while (*text == L' ' || *text == L'#') {
        ++text;
    }
    size_t length = wcslen(text);
    wchar_t* end = nullptr;
    unsigned long value = wcstoul(text, &end, 16);
    if (end == text) {
        return fallback;
    }
    if (length <= 6) {
        value |= 0xFF000000;
    }
    return static_cast<UINT32>(value);
}

// Apply only to the in-memory copies. Reloading settings restores the
// original player, clock and island preferences without writing over them.
void applyTrayVisibility(Settings& s) {
    if (!s.hideRightSide)
        return;
    s.trayEnabled = false;
    s.musicEnabled = false;
    s.trayInset = 0;
    s.clockBold = false;
    s.clockTime = s.clockDate = 0;
}

void LoadSettings() {
    Settings settings;
    settings.multiMonitor = Wh_GetIntSetting(L"multiMonitor") != 0;
    auto number = [](PCWSTR key, int lo, int hi) {
        return std::clamp(int(Wh_GetIntSetting(key)), lo, hi);
    };
    settings.musicEnabled = number(L"musicEnabled", 0, 1);
    settings.musicHover = number(L"musicHover", 0, 1);
    settings.musicHide = number(L"musicHide", 0, 1);
    auto playerMode = Wh_GetStringSetting(L"musicLayout");
    if (playerMode) {
        settings.musicLayout = !wcscmp(playerMode, L"square")       ? 1
                               : !wcscmp(playerMode, L"horizontal") ? 2
                                                                    : 0;
        Wh_FreeStringSetting(playerMode);
    }
    settings.musicScale = number(L"musicScale", 80, 140);
    settings.musicReserve = number(L"musicReserve", 0, 650);
    settings.musicDelay = number(L"musicDelay", 0, 2000);
    settings.clockBold = number(L"clockBold", 0, 1);
    settings.clockTime = number(L"clockTime", 0, 26);
    settings.clockDate = number(L"clockDate", 0, 26);
    settings.refraction =
        std::clamp(Wh_GetIntSetting(L"refraction"), -300, 300);
    settings.bezelWidth = std::clamp(Wh_GetIntSetting(L"bezelWidth"), 1, 200);
    settings.blur = std::clamp(Wh_GetIntSetting(L"blur"), 0, 60);
    settings.cornerRadius =
        std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 200);
    settings.marginLeft =
        std::clamp(Wh_GetIntSetting(L"marginLeft"), -200, 4000);
    settings.marginTop = std::clamp(Wh_GetIntSetting(L"marginTop"), -200, 4000);
    settings.marginRight =
        std::clamp(Wh_GetIntSetting(L"marginRight"), -200, 4000);
    settings.marginBottom =
        std::clamp(Wh_GetIntSetting(L"marginBottom"), -200, 4000);
    settings.rimHighlight =
        std::clamp(Wh_GetIntSetting(L"rimHighlight"), 0, 100);
    settings.lensCurve = std::clamp(Wh_GetIntSetting(L"lensCurve"), 35, 400);
    settings.edgeDirection =
        std::clamp(Wh_GetIntSetting(L"edgeDirection"), 0, 2);
    settings.refractionX = std::clamp(Wh_GetIntSetting(L"refractionX"), 0, 100);
    settings.refractionY = std::clamp(Wh_GetIntSetting(L"refractionY"), 0, 100);
    settings.dispersion = std::clamp(Wh_GetIntSetting(L"dispersion"), 0, 45);
    settings.saturation = std::clamp(Wh_GetIntSetting(L"saturation"), 0, 200);
    settings.rimWidth = std::clamp(Wh_GetIntSetting(L"rimWidth"), 0, 20);
    settings.specular = std::clamp(Wh_GetIntSetting(L"specular"), 0, 100);
    settings.lightAngle = std::clamp(Wh_GetIntSetting(L"lightAngle"), 0, 360);
    settings.lightFocus = std::clamp(Wh_GetIntSetting(L"lightFocus"), 1, 12);
    settings.highlightWidth =
        std::clamp(Wh_GetIntSetting(L"highlightWidth"), 1, 80);
    settings.secondaryLight =
        std::clamp(Wh_GetIntSetting(L"secondaryLight"), 0, 100);
    settings.innerShade = std::clamp(Wh_GetIntSetting(L"innerShade"), 0, 100);
    settings.shadeWidth = std::clamp(Wh_GetIntSetting(L"shadeWidth"), 1, 80);
    settings.widthPercent =
        std::clamp(Wh_GetIntSetting(L"widthPercent"), 5, 100);
    settings.widthPx = std::clamp(Wh_GetIntSetting(L"widthPx"), 0, 10000);
    settings.heightPx = std::clamp(Wh_GetIntSetting(L"heightPx"), 0, 300);
    settings.horizontalOffset =
        std::clamp(Wh_GetIntSetting(L"horizontalOffset"), -4000, 4000);
    settings.verticalOffset =
        std::clamp(Wh_GetIntSetting(L"verticalOffset"), -200, 200);
    settings.adaptiveRendering = Wh_GetIntSetting(L"adaptiveRendering") != 0;
    settings.pauseFullscreen = Wh_GetIntSetting(L"pauseFullscreen") != 0;
    settings.videoEconomy = Wh_GetIntSetting(L"videoEconomy") != 0;
    settings.lowVram = Wh_GetIntSetting(L"lowVram") != 0;
    settings.stripOnly = Wh_GetIntSetting(L"stripOnly") != 0;
    settings.performanceLog = Wh_GetIntSetting(L"performanceLog") != 0;
    settings.singlePass = Wh_GetIntSetting(L"singlePass") != 0;
    settings.wallpaperFps =
        std::clamp(Wh_GetIntSetting(L"wallpaperFps"), 10, 60);
    settings.maxFps = std::clamp(Wh_GetIntSetting(L"maxFps"), 0, 120);
    if (settings.maxFps > 0)
        settings.maxFps = std::max(15, settings.maxFps);
    settings.trayEnabled = Wh_GetIntSetting(L"trayEnabled") != 0;
    settings.wallpaperOnly = Wh_GetIntSetting(L"wallpaperOnly") != 0;
    settings.wallpaperWhenMaximized =
        Wh_GetIntSetting(L"wallpaperWhenMaximized") != 0;
    settings.trayWidth = std::clamp(Wh_GetIntSetting(L"trayWidth"), 48, 1200);
    settings.trayHeight = std::clamp(Wh_GetIntSetting(L"trayHeight"), 0, 300);
    settings.clearNativeBar = Wh_GetIntSetting(L"clearNativeBar") != 0;
    settings.clearButtons = Wh_GetIntSetting(L"clearButtons") != 0;
    settings.roundPreviews = Wh_GetIntSetting(L"roundPreviews") != 0;
    settings.previewImageRadius =
        std::clamp(Wh_GetIntSetting(L"previewImageRadius"), 0, 48);
    settings.previewRadius =
        std::clamp(Wh_GetIntSetting(L"previewRadius"), 0, 64);
    settings.previewItemRadius =
        std::clamp(Wh_GetIntSetting(L"previewItemRadius"), 0, 48);
    settings.trayInset = std::clamp(Wh_GetIntSetting(L"trayInset"), -80, 160);
    settings.trayRight = std::clamp(Wh_GetIntSetting(L"trayRight"), 0, 2000);
    settings.trayY = std::clamp(Wh_GetIntSetting(L"trayY"), -300, 300);
    settings.trayRadius = std::clamp(Wh_GetIntSetting(L"trayRadius"), 0, 200);
    settings.trayGap = std::clamp(Wh_GetIntSetting(L"trayGap"), 2, 400);
    settings.windowBlur =
        std::clamp(Wh_GetIntSetting(L"windowBlur"), 0, 24);
    settings.reflectionSoftness =
        std::clamp(Wh_GetIntSetting(L"reflectionSoftness"), 0, 96);
    settings.windowReach =
        std::clamp(Wh_GetIntSetting(L"windowReach"), -1, 100);
    settings.sourceGap = std::clamp(Wh_GetIntSetting(L"sourceGap"), 0, 300);
    settings.extraHeight = std::clamp(Wh_GetIntSetting(L"extraHeight"), 0, 160);
    PCWSTR tint = Wh_GetStringSetting(L"tintColor");
    settings.tintArgb = ParseColor(tint, 0x05090909);
    Wh_FreeStringSetting(tint);

    Settings other = settings;
    other.musicEnabled = false;
    other.roundPreviews = false;
    other.extraHeight = 0;
    other.glassOn = number(L"secondaryGlassOn", 0, 1);
    other.dockOn = number(L"secondaryDockOn", 0, 1);
    other.trayEnabled = number(L"secondaryTrayEnabled", 0, 1);
    other.trayInset = number(L"secondaryTrayInset", -100, 800);
    other.clockTime = number(L"secondaryClockTime", 0, 26);
    other.clockDate = number(L"secondaryClockDate", 0, 26);
    other.clockBold = number(L"secondaryClockBold", 0, 1);
    other.widthPercent = number(L"secondaryWidthPercent", 1, 100);
    other.widthPx = number(L"secondaryWidthPx", 0, 8000);
    other.heightPx = number(L"secondaryHeightPx", 0, 500);
    other.horizontalOffset = number(L"secondaryHorizontalOffset", -4000, 4000);
    other.verticalOffset = number(L"secondaryVerticalOffset", -500, 500);
    other.cornerRadius = number(L"secondaryCornerRadius", 0, 500);
    other.trayWidth = number(L"secondaryTrayWidth", 48, 1200);
    other.trayHeight = number(L"secondaryTrayHeight", 0, 300);
    other.trayRight = number(L"secondaryTrayRight", 0, 2000);
    other.trayY = number(L"secondaryTrayY", -300, 300);
    other.trayRadius = number(L"secondaryTrayRadius", 0, 200);
    other.trayGap = number(L"secondaryTrayGap", 2, 400);
    other.clearNativeBar = number(L"secondaryClearNativeBar", 0, 1);
    other.blur = number(L"secondaryBlur", 0, 60);
    other.saturation = number(L"secondarySaturation", 0, 300);
    other.refraction = number(L"secondaryRefraction", -300, 300);
    other.trayRight = std::max(0, other.trayRight + other.trayInset);
    settings.hideRightSide = Wh_GetIntSetting(L"hideRightSide") != 0;
    other.hideRightSide = Wh_GetIntSetting(L"secondaryHideRightSide") != 0;
    applyTrayVisibility(settings);
    applyTrayVisibility(other);
    other.glassOn = other.glassOn && (other.dockOn || other.trayEnabled);
    std::lock_guard lock(g_settingsMutex);
    g_secondary = other;
    g_settings = settings;
}
std::atomic<ULONGLONG> holdUntil{0};
bool captureHeld() {
    return GetTickCount64() < holdUntil.load();
}
std::atomic<bool> shellOpen{false};
void updateOverlays() {
    const auto now = GetTickCount64();
    static HWND last = nullptr;
    static DWORD lastPid = 0;
    static bool shell = false, snip = false;
    static ULONGLONG began = 0;
    static ULONGLONG next = 0;
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    if (fg)
        GetWindowThreadProcessId(fg, &pid);
    if (fg != last || pid != lastPid || now >= next) {
        bool wasSnipping = snip;
        last = fg;
        lastPid = pid;
        next = now + 350;
        shell = snip = false;
        wchar_t cls[128]{};
        if (fg)
            GetClassNameW(fg, cls, 128);
        shell = !wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") ||
                !wcscmp(cls, L"NotifyIconOverflowWindow");
        if (pid && pid != GetCurrentProcessId()) {
            HANDLE proc =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (proc) {
                wchar_t buf[1024]{};
                DWORD size = 1024;
                if (QueryFullProcessImageNameW(proc, 0, buf, &size)) {
                    auto leaf = wcsrchr(buf, L'\\');
                    auto name = leaf ? leaf + 1 : buf;
                    shell = shell ||
                            !_wcsicmp(name, L"StartMenuExperienceHost.exe") ||
                            !_wcsicmp(name, L"SearchHost.exe") ||
                            !_wcsicmp(name, L"ShellExperienceHost.exe");
                    snip =
                        !_wcsicmp(name, L"ScreenClippingHost.exe") ||
                        (!_wcsicmp(name, L"SnippingTool.exe") &&
                         (GetWindowLongPtrW(fg, GWL_EXSTYLE) & WS_EX_TOPMOST) &&
                         GetTickCount64() < holdUntil.load() + 1500);
                }
                CloseHandle(proc);
            }
        }
        if (snip && !wasSnipping)
            began = now;
        if (wasSnipping && !snip)
            holdUntil = now + 350;
    }
    shellOpen =
        shell ||
        IsWindowVisible(
            FindWindowW(L"TopLevelWindowForOverflowXamlIsland", nullptr)) ||
        IsWindowVisible(FindWindowW(L"NotifyIconOverflowWindow", nullptr));
    if ((GetAsyncKeyState(VK_SNAPSHOT) & 0x8000) ||
        ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) &
         GetAsyncKeyState(VK_SHIFT) & GetAsyncKeyState('S') & 0x8000))
        holdUntil = now + 1200;
    if (snip && now - began < 15000 && holdUntil.load() < now + 250)
        holdUntil = now + 350;
}
bool DesktopOrTaskbarWindow(HWND hwnd, HWND taskbar) {
    if (hwnd == taskbar || hwnd == GetShellWindow() ||
        hwnd == GetDesktopWindow())
        return true;
    wchar_t name[128]{};
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    return wcscmp(name, L"Progman") == 0 || wcscmp(name, L"WorkerW") == 0 ||
           wcscmp(name, L"Shell_TrayWnd") == 0 ||
           wcscmp(name, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(name, NowPlaying::className) == 0 ||
           wcscmp(name, kWindowClass) == 0;
}

bool VisibleBounds(HWND hwnd, HWND taskbar, RECT& bounds) {
    if (!hwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd) ||
        DesktopOrTaskbarWindow(hwnd, taskbar))
        return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked)
        return false;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &bounds,
                                     sizeof(bounds))) &&
        !GetWindowRect(hwnd, &bounds))
        return false;
    return bounds.right > bounds.left && bounds.bottom > bounds.top;
}

bool IsAppWindow(HWND hwnd) {
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    return !(ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
           (!GetWindow(hwnd, GW_OWNER) || (ex & WS_EX_APPWINDOW));
}

bool CoversArea(const RECT& window, const RECT& area, int tolerance) {
    return window.left <= area.left + tolerance &&
           window.top <= area.top + tolerance &&
           window.right >= area.right - tolerance &&
           window.bottom >= area.bottom - tolerance;
}

// Distance to the capsule itself, excluding invisible DWM resize margins.
// A rounded rectangle is its inset rectangle expanded by the corner radius.
bool NearIsland(const RECT& window, const RECT& island, int radius, int reach) {
    if (reach < 0 || island.right <= island.left || island.bottom <= island.top)
        return false;
    if (!reach && (window.bottom <= island.top || window.top >= island.bottom ||
                   window.right <= island.left || window.left >= island.right))
        return false;
    const long dx = std::max({0L, island.left + radius - window.right,
                              window.left - island.right + radius});
    const long dy = std::max({0L, island.top + radius - window.bottom,
                              window.top - island.bottom + radius});
    const double squared = double(dx) * dx + double(dy) * dy;
    const double limit = double(radius) + reach;
    if (!reach && radius)
        return squared < limit * limit;
    return squared <= limit * limit;
}

bool NearGlass(const RECT& bounds, const Layout& layout, int reach) {
    return NearIsland(bounds, layout.dock, layout.radius, reach) ||
           (layout.Count() == 2 &&
            NearIsland(bounds, layout.tray, layout.trayRadius, reach));
}

bool IsTopmost(HWND hwnd) {
    return (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
}
// Optional primary taskbar integration. Symbol names and root lookup reference:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-tray-show-on-hover.wh.cpp
// Uses the native primary taskbar host.
HWND FindTaskbarInThisProcess() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) {
        return nullptr;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(taskbar, &processId);
    return processId == GetCurrentProcessId() ? taskbar : nullptr;
}

namespace IslandShell {
namespace X = winrt::Windows::UI::Xaml;
namespace M = X::Media;
namespace C = X::Controls;
using Tree = M::VisualTreeHelper;
using Element = X::FrameworkElement;
using Object = X::DependencyObject;
using HostFn = void*(WINAPI*)(void*, void*);
using DropFn = void(WINAPI*)(void*);
void* secondarySite = nullptr;
HostFn secondaryHost = nullptr;
void* siteTable = nullptr;
HostFn host = nullptr;
DropFn drop = nullptr;
void* heightMethod = nullptr;
int offset = 0;
UINT signal = 0;
std::atomic<bool> dirty{true}, restoring{false};
std::atomic<int> calls{0};
HWND lastBar = nullptr;
DWORD owner = 0;
ULONGLONG nextScan = 0;
bool ready = false;
bool attempted = false;
HWINEVENTHOOK shellHook = nullptr, hoverHook = nullptr;
std::atomic<bool> previewPending{false}, treePending{false}, forceTree{false};
std::atomic<ULONGLONG> confirmAt{0};

bool resolve(HMODULE dll) {
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &secondarySite,
         nullptr,
         true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &secondaryHost,
         nullptr,
         true},
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &siteTable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &host},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &heightMethod},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &drop}};
    if (!WindhawkUtils::HookSymbols(dll, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks)) ||
        !siteTable || !host || !heightMethod || !drop)
        return false;
#if defined(_M_X64) || defined(__x86_64__)
    auto p = static_cast<const BYTE*>(heightMethod);
    if (p[0] != 0x48 || p[1] != 0x83 || p[2] != 0xec || p[4] != 0x48 ||
        p[5] != 0x83 || p[6] != 0xc1 || p[7] > 0x7f || !p[7] || p[7] % 8)
        return false;
    offset = p[7];
#elif defined(_M_ARM64) || defined(__aarch64__)
    // pacibsp, stp fp/lr, mov fp/sp, ldr Xt, [x0, #imm9]!
    auto p = static_cast<const DWORD*>(heightMethod);
    if (p[0] != 0xD503237F || (p[1] & 0xFFC07FFF) != 0xA9807BFD ||
        p[2] != 0x910003FD || (p[3] & 0xFFF00FE0) != 0xF8400C00)
        return false;
    const unsigned imm = (p[3] >> 12) & 0x1ff;
    if (!imm || imm > 0xff || imm % 8)
        return false;
    offset = static_cast<int>(imm);
#else
    return false;
#endif
    return true;
}
X::XamlRoot rootFor(HWND bar, bool secondary = false) {
    auto site = secondary ? secondarySite : siteTable;
    auto getter = secondary ? secondaryHost : host;
    if (!site || !getter)
        return nullptr;
    HWND band = secondary ? FindWindowExW(bar, nullptr, L"WorkerW", nullptr)
                          : (HWND)GetPropW(bar, L"TaskbandHWND");
    if (!band ||
        GetWindowThreadProcessId(band, nullptr) != GetCurrentThreadId())
        return nullptr;
    auto slots = reinterpret_cast<void**>(GetWindowLongPtrW(band, 0));
    if (!slots)
        return nullptr;
    void* pair[2]{};
    for (int i = 0; i <= 20; ++i) {
        if (slots[i] != site)
            continue;
        getter(slots + i, pair);
        break;
    }
    if (!pair[1])
        return nullptr;
    struct Release {
        void* p;
        ~Release() { drop(p); }
    } release{pair[1]};
    if (!pair[0])
        return nullptr;
    auto obj =
        *reinterpret_cast<::IUnknown**>(static_cast<BYTE*>(pair[0]) + offset);
    Element e{nullptr};
    if (!obj || FAILED(obj->QueryInterface(winrt::guid_of<Element>(),
                                           winrt::put_abi(e))))
        return nullptr;
    return e ? e.XamlRoot() : nullptr;
}
struct Change {
    winrt::weak_ref<Element> ref;
    std::function<void(Element)> undo;
    M::Brush hover{nullptr};
    bool highlighted = false;
};
struct State {
    std::vector<Change> changed;
    ULONGLONG full = 0;
    void reset() {
        for (auto& c : changed)
            try {
                if (auto e = c.ref.get())
                    c.undo(e);
            } catch (...) {
            }
        changed.clear();
        full = 0;
    }
    void prune() {
        for (auto i = changed.begin(); i != changed.end();) {
            try {
                auto e = i->ref.get();
                if (e && e.IsLoaded()) {
                    ++i;
                    continue;
                }
                if (e)
                    i->undo(e);
            } catch (...) {
            }
            i = changed.erase(i);
        }
    }
    template <class F>
    Change& remember(Element e, F fn) {
        changed.push_back({winrt::make_weak(e), fn});
        return changed.back();
    }
};
// Only the taskbar UI thread touches XAML objects.
State* state = nullptr;
M::SolidColorBrush color(BYTE a, BYTE r, BYTE g, BYTE b) {
    return M::SolidColorBrush(winrt::Windows::UI::Color{a, r, g, b});
}
bool isType(const Object& v, PCWSTR name) {
    return v && winrt::get_class_name(v) == name;
}
bool taskPanel(const Object& v) {
    if (!v)
        return false;
    auto t = winrt::get_class_name(v);
    if (t == L"Taskbar.TaskListButtonPanel" ||
        t == L"Taskbar.TaskListLabeledButtonPanel")
        return true;
    auto e = v.try_as<Element>();
    return e && e.Name() == L"IconPanel";
}
bool over(const Object& panel) {
    auto e = panel.try_as<Element>();
    if (!e)
        return false;
    for (auto group : X::VisualStateManager::GetVisualStateGroups(e)) {
        auto st = group.CurrentState();
        if (st && st.Name() == L"PointerOver")
            return true;
    }
    return false;
}
namespace Comp = winrt::Windows::UI::Composition;
using Preview = X::Hosting::ElementCompositionPreview;
struct Cut {
    winrt::weak_ref<Element> node;
    Comp::CompositionRoundedRectangleGeometry geometry{nullptr};
    Comp::CompositionClip applied{nullptr};
    void remove() {
        if (auto e = node.get()) {
            auto v = Preview::GetElementVisual(e);
            if (v.Clip() == applied)
                v.Clip(nullptr);
        }
    }
};
struct PreviewState {
    std::vector<Cut> cuts;
    std::vector<winrt::weak_ref<Element>> items;
    void clear(bool all) {
        for (auto it = cuts.begin(); it != cuts.end();) {
            try {
                auto e = it->node.get();
                if (!all && e && e.IsLoaded()) {
                    ++it;
                    continue;
                }
                it->remove();
            } catch (...) {
            }
            it = cuts.erase(it);
        }
        if (all)
            items.clear();
    }
    void clip(Element e, int radius) {
        float w = float(e.ActualWidth()), h = float(e.ActualHeight());
        if (radius <= 0 || w < 32 || h < 24 || !e.IsLoaded())
            return;
        float r = std::min({float(radius), w * .5f, h * .5f});
        auto v = Preview::GetElementVisual(e);
        for (auto& c : cuts)
            if (c.node.get() == e) {
                if (!v.Clip())
                    v.Clip(c.applied);
                c.geometry.Size({w, h});
                c.geometry.CornerRadius({r, r});
                return;
            }
        // Respect native clipping, including animations managed by Explorer.
        if (v.Clip())
            return;
        auto compositor = v.Compositor();
        auto shape = compositor.CreateRoundedRectangleGeometry();
        shape.Size({w, h});
        shape.CornerRadius({r, r});
        auto mask = compositor.CreateGeometricClip(shape);
        cuts.push_back({winrt::make_weak(e), shape, mask});
        v.Clip(mask);
        Wh_Log(L"Liquid Islands: preview clip %.0fx%.0f r=%.0f", double(w),
               double(h), double(r));
    }
    void image(Element item, const Settings& opt) {
        if (!item.IsLoaded())
            return;
        double w = item.ActualWidth(), h = item.ActualHeight(), score = 0;
        Element best{nullptr};
        std::vector<Object> nodes{item};
        for (size_t i = 0; i < nodes.size() && i < 160; ++i)
            try {
                auto v = nodes[i];
                int count = Tree::GetChildrenCount(v);
                for (int k = 0; k < count && nodes.size() < 160; ++k)
                    nodes.push_back(Tree::GetChild(v, k));
                auto e = v.try_as<Element>();
                if (!e || !i)
                    continue;
                double ew = e.ActualWidth(), eh = e.ActualHeight();
                if (ew < 32 || eh < 24 || ew > w + 1 || eh > h - 12 ||
                    eh < h * .22)
                    continue;
                auto pt = e.TransformToVisual(item).TransformPoint(
                    winrt::Windows::Foundation::Point{0, 0});
                if (pt.Y < 12 || pt.Y + eh > h + 2 || pt.X < -1 ||
                    pt.X + ew > w + 2)
                    continue;
                if (ew * eh > score) {
                    best = e;
                    score = ew * eh;
                }
            } catch (...) {
            }
        if (best)
            clip(best, opt.previewImageRadius);
        clip(item, opt.previewItemRadius);
    }
};
PreviewState* previews = nullptr;
// Template access follows the Taskbar Thumbnail Size mod's x64 convention.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-thumbnail-size.wh.cpp
using ApplyFn = void(WINAPI*)(void*);
ApplyFn originalApply = nullptr;
void WINAPI afterTemplate(void* self) {
    originalApply(self);
    try {
        if (restoring || !self || !GetSettings().roundPreviews)
            return;
        previewPending = true;
        HWND bar = FindTaskbarInThisProcess();
        if (!bar ||
            GetWindowThreadProcessId(bar, nullptr) != GetCurrentThreadId())
            return;
        auto object = static_cast<::IUnknown**>(self)[1];
        Element item{nullptr};
        if (!object ||
            FAILED(object->QueryInterface(winrt::guid_of<Element>(),
                                          winrt::put_abi(item))) ||
            !item)
            return;
        if (!previews)
            previews = new PreviewState;
        for (auto& ref : previews->items)
            if (ref.get() == item)
                return;
        previews->items.push_back(winrt::make_weak(item));
    } catch (...) {
    }
}
bool templateTried = false;
void connectPreview() {
    if (templateTried)
        return;
    auto dll = GetModuleHandleW(L"Taskbar.View.dll");
    if (!dll)
        dll = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (!dll)
        return;
    templateTried = true;
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: void __cdecl winrt::Taskbar::implementation::TaskItemThumbnailView::OnApplyTemplate(void))"},
         &originalApply,
         afterTemplate}};
    if (WindhawkUtils::HookSymbols(dll, hooks, ARRAYSIZE(hooks))) {
        Wh_ApplyHookOperations();
        Wh_Log(L"Liquid Islands: thumbnail template connected");
    } else
        Wh_Log(L"Liquid Islands: using preview tree fallback");
}

// UI thread only. Measure the native buttons after the tray translation.
int extent = 0;
bool scanningTray = false;
void style(Element e, const Settings& opt) {
    if (opt.roundPreviews && previews) {
        if (isType(e, L"Taskbar.TaskItemThumbnailView"))
            previews->image(e, opt);
        if (e.Name() == L"HoverFlyoutBackground" ||
            e.Name() == L"HoverFlyoutBackgroundControl")
            try {
                previews->clip(e, opt.previewRadius);
            } catch (...) {
            }
    }
    auto name = e.Name();
    if (scanningTray && opt.musicEnabled && !opt.musicReserve &&
        (name == L"ControlCenterButton" || name == L"NotifyIcon" ||
         name == L"SystemTrayIcon" ||
         isType(e, L"SystemTray.ChevronIconView") ||
         isType(e, L"SystemTray.NotifyIconView"))) {
        try {
            if (e.IsLoaded() && e.Visibility() == X::Visibility::Visible &&
                e.ActualWidth() > 2) {
                auto root = e.XamlRoot();
                double w = root.Size().Width;
                double x = e.TransformToVisual(root.Content())
                               .TransformPoint({0, 0})
                               .X;
                if (x > 0 && w - x > 30 && w - x < std::min(640., w * .5))
                    extent = std::max(extent, int(std::ceil(w - x)));
            }
        } catch (...) {
        }
    }
    bool timeText = name == L"TimeInnerTextBlock" || name == L"TimeTextBlock";
    bool dateText = name == L"DateInnerTextBlock" || name == L"DateTextBlock";
    if (timeText || dateText) {
        auto t = e.try_as<C::TextBlock>();
        int sz = timeText ? opt.clockTime : opt.clockDate;
        if (!t || (!sz && !opt.clockBold))
            return;
        bool known = false;
        for (auto& change : state->changed)
            if (change.ref.get() == e) {
                known = true;
                break;
            }
        if (!known) {
            auto old = t.FontWeight();
            double size = t.FontSize();
            state->remember(e,
                            [old, size, sz, bold = opt.clockBold](Element v) {
                                auto b = v.as<C::TextBlock>();
                                if (sz && b.FontSize() == sz)
                                    b.FontSize(size);
                                if (bold && b.FontWeight().Weight == 700)
                                    b.FontWeight(old);
                            });
        }
        if (sz && t.FontSize() != sz)
            t.FontSize(sz);
        if (opt.clockBold && t.FontWeight().Weight != 700)
            t.FontWeight(winrt::Windows::UI::Text::FontWeight{700});
        return;
    }
    bool tray = opt.trayInset && isType(e, L"SystemTray.SystemTrayFrame");
    if (!tray && opt.trayInset && name == L"NotificationCenterButton") {
        auto ancestor = Tree::GetParent(e);
        while (ancestor && !isType(ancestor, L"SystemTray.SystemTrayFrame"))
            ancestor = Tree::GetParent(ancestor);
        tray = !ancestor;
    }
    bool plate = opt.clearButtons && name == L"BackgroundElement";
    bool preview = opt.roundPreviews && (name == L"HoverFlyoutBackground" ||
                                         name == L"BackgroundBorder");
    bool fill = name == L"BackgroundFill" || name == L"BackgroundStroke";
    if (!tray && !plate && !preview && !fill)
        return;
    auto p = Tree::GetParent(e);
    if (!p)
        return;
    auto gp = Tree::GetParent(p);
    bool item = preview && name == L"BackgroundBorder";
    if (item && !isType(gp, L"Taskbar.TaskItemThumbnailView")) {
        auto ancestor = gp;
        int depth = 0;
        while (ancestor && depth++ < 4 &&
               !isType(ancestor, L"Taskbar.TaskItemThumbnailView"))
            ancestor = Tree::GetParent(ancestor);
        if (!isType(ancestor, L"Taskbar.TaskItemThumbnailView"))
            return;
    }
    if (plate && (!e.try_as<C::Border>() || (!taskPanel(p) && !taskPanel(gp))))
        return;
    if (fill) {
        if (!e.try_as<X::Shapes::Rectangle>() ||
            !isType(gp, L"Taskbar.TaskbarBackground"))
            return;
        auto bg = gp.try_as<Element>();
        if (!bg)
            return;
        if (bg.Name() == L"HoverFlyoutBackgroundControl") {
            if (!opt.roundPreviews)
                return;
        } else if (!opt.clearNativeBar)
            return;
    }
    for (auto& c : state->changed)
        if (c.ref.get() == e) {
            if (item) {
                auto b = e.as<C::Border>();
                bool hot = over(p);
                if (hot && b.Background() != c.hover)
                    b.Background(c.hover);
                if (!hot && c.highlighted && b.Background() == c.hover) {
                    c.undo(e);
                    double r = opt.previewItemRadius;
                    b.CornerRadius({r, r, r, r});
                }
                c.highlighted = hot;
            } else if ((plate || fill) && e.Opacity() != 0)
                e.Opacity(0);
            return;
        }
    if (tray) {
        auto old = e.RenderTransform();
        M::TranslateTransform shift;
        shift.X(-opt.trayInset);
        state->remember(e, [old, shift](Element v) {
            if (v.RenderTransform() == shift)
                v.RenderTransform(old);
        });
        e.RenderTransform(shift);
    } else if (plate || fill) {
        auto old = e.Opacity();
        state->remember(e, [old](Element v) {
            if (v.Opacity() == 0)
                v.Opacity(old);
        });
        e.Opacity(0);
    } else if (auto b = e.try_as<C::Border>()) {
        auto bg = b.Background();
        auto stroke = b.BorderBrush();
        auto width = b.BorderThickness();
        auto radius = b.CornerRadius();
        double r = item ? opt.previewItemRadius : opt.previewRadius;
        auto& c = state->remember(e, [=](Element v) {
            auto n = v.as<C::Border>();
            n.CornerRadius(radius);
            n.Background(bg);
            if (!item) {
                n.BorderBrush(stroke);
                n.BorderThickness(width);
            }
        });
        b.CornerRadius({r, r, r, r});
        if (item) {
            c.hover = color(12, 255, 255, 255);
            c.highlighted = over(p);
            if (c.highlighted)
                b.Background(c.hover);
        } else {
            b.Background(color(230, 26, 27, 34));
            b.BorderBrush(color(40, 255, 255, 255));
            b.BorderThickness({1, 1, 1, 1});
        }
    }
}
// Only called from the taskbar thread, once per matching container.
// Keep layout stable and leave the child icons and their bindings alone.
bool hideTrayContainer(Element e) {
    auto name = e.Name();
    if (name != L"SystemTrayFrameGrid" && name != L"NotificationCenterButton" &&
        !isType(e, L"SystemTray.SystemTrayFrame"))
        return false;

    for (auto& change : state->changed)
        if (change.ref.get() == e) {
            if (e.IsHitTestVisible())
                e.IsHitTestVisible(false);
            if (e.Opacity() != 0)
                e.Opacity(0);
            return true;
        }

    const double opacity = e.Opacity();
    const bool hit = e.IsHitTestVisible();
    state->remember(e, [opacity, hit](Element v) {
        if (opacity != 0 && v.Opacity() == 0)
            v.Opacity(opacity);
        if (hit && !v.IsHitTestVisible())
            v.IsHitTestVisible(true);
    });
    if (hit)
        e.IsHitTestVisible(false);
    if (opacity != 0)
        e.Opacity(0);
    return true;
}

void visit(Object root, const Settings& opt, bool taskbarTree = false) {
    if (!root)
        return;
    std::vector<Object> nodes{root};
    for (size_t i = 0; i < nodes.size() && i < 10000; ++i)
        try {
            auto v = nodes[i];
            if (auto e = v.try_as<Element>()) {
                if (taskbarTree && opt.hideRightSide && hideTrayContainer(e))
                    continue;
                style(e, opt);
            }
            int n = Tree::GetChildrenCount(v);
            for (int j = 0; j < n && nodes.size() < 10000; ++j)
                nodes.push_back(Tree::GetChild(v, j));
        } catch (...) {
        }
}
void onUi(HWND bar) {
    if (owner && owner != GetCurrentThreadId())
        return;
    if (restoring || dirty.exchange(false)) {
        if (previews) {
            previews->clear(restoring.load());
            if (restoring) {
                delete previews;
                previews = nullptr;
            }
        }
        if (state) {
            state->reset();
            delete state;
            state = nullptr;
        }
        if (restoring)
            return;
    }
    auto opt = GetSettings();
    if (!opt.hideRightSide && !opt.multiMonitor && !opt.roundPreviews &&
        !opt.clearButtons &&
        !opt.clearNativeBar && !opt.trayInset && !opt.clockBold &&
        !opt.clockDate && !opt.clockTime && !opt.musicEnabled)
        return;
    auto root = rootFor(bar);
    if (!root)
        return;
    if (!state) {
        state = new State;
        owner = GetCurrentThreadId();
        Wh_Log(L"Liquid Islands: taskbar XAML connected");
    }
    state->prune();
    if (opt.roundPreviews) {
        if (!previews)
            previews = new PreviewState;
        previews->clear(false);
        std::vector<Object> roots;
        for (auto it = previews->items.begin(); it != previews->items.end();) {
            auto e = it->get();
            if (!e) {
                it = previews->items.erase(it);
                continue;
            }
            ++it;
            if (!e.IsLoaded())
                continue;
            try {
                Object top = e;
                for (int depth = 0; depth < 32; ++depth) {
                    auto parent = Tree::GetParent(top);
                    if (!parent || parent == root.Content())
                        break;
                    top = parent;
                }
                if (std::find(roots.begin(), roots.end(), top) == roots.end())
                    roots.push_back(top);
            } catch (...) {
            }
        }
        for (auto& top : roots)
            visit(top, opt);
    }
    auto now = GetTickCount64();
    if (forceTree.exchange(false) || now >= state->full) {
        scanningTray = true;
        extent = 0;
        try {
            visit(root.Content(), opt, true);
        } catch (...) {
        }
        scanningTray = false;
        if (opt.multiMonitor) {
            auto other = GetSettings(true);
            HWND secondary = nullptr;
            while (
                (secondary = FindWindowExW(
                     nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr))) {
                if (GetWindowThreadProcessId(secondary, nullptr) !=
                    GetCurrentThreadId())
                    continue;
                try {
                    if (auto extra = rootFor(secondary, true))
                        visit(extra.Content(), other, true);
                } catch (...) {
                }
            }
        }
        // Ignore transient XAML relayouts while a shell flyout opens.
        static int pending = -1;
        if (!shellOpen && extent == pending)
            NowPlaying::measured = extent;
        if (!shellOpen && pending != extent && opt.musicEnabled)
            confirmAt = now + 250;
        pending = extent;
        state->full = now + 5000;
    }
    if (opt.roundPreviews)
        for (auto popup : Tree::GetOpenPopupsForXamlRoot(root))
            visit(popup.Child(), opt);
}
LRESULT CALLBACK callback(int code, WPARAM w, LPARAM l) {
    ++calls;
    if (code == HC_ACTION) {
        auto msg = reinterpret_cast<const CWPSTRUCT*>(l);
        if (msg->message == signal &&
            msg->wParam == reinterpret_cast<WPARAM>(&signal)) {
            try {
                onUi(msg->hwnd);
            } catch (...) {
            }
        }
    }
    auto result = CallNextHookEx(nullptr, code, w, l);
    --calls;
    return result;
}
void request(HWND bar) {
    if (!bar || !signal)
        return;
    DWORD pid = 0;
    auto tid = GetWindowThreadProcessId(bar, &pid);
    if (!tid || pid != GetCurrentProcessId())
        return;
    auto hook = SetWindowsHookExW(WH_CALLWNDPROC, callback, nullptr, tid);
    if (!hook)
        return;
    DWORD_PTR result = 0;
    SendMessageTimeoutW(bar, signal, reinterpret_cast<WPARAM>(&signal), 0,
                        SMTO_ABORTIFHUNG | SMTO_BLOCK, restoring ? 1000 : 100,
                        &result);
    UnhookWindowsHookEx(hook);
}
// Delivered on the rendering thread. Do not access XAML here.
void CALLBACK shellEvent(HWINEVENTHOOK,
                         DWORD event,
                         HWND hwnd,
                         LONG object,
                         LONG,
                         DWORD,
                         DWORD) {
    if (!hwnd || restoring ||
        (object != OBJID_WINDOW && object != OBJID_CLIENT))
        return;
    WCHAR cls[96]{};
    if (!GetClassNameW(GetAncestor(hwnd, GA_ROOT), cls, ARRAYSIZE(cls)))
        return;
    if (!wcscmp(cls, L"Shell_TrayWnd") ||
        !wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
        if (event == EVENT_OBJECT_REORDER || event == EVENT_OBJECT_SHOW ||
            event == EVENT_OBJECT_HIDE)
            treePending = true;
    } else if (!wcscmp(cls, L"TaskListThumbnailWnd") ||
               !wcscmp(cls, L"XamlExplorerHostIslandWindow")) {
        previewPending = true;
    }
}
void poll(HWND bar) {
    const auto now = GetTickCount64();
    if (!bar || restoring || now < nextScan || (!ready && attempted))
        return;
    nextScan = now + 100;
    if (!ready) {
        auto dll = GetModuleHandleW(L"taskbar.dll");
        if (!dll) {
            nextScan = now + 1000;
            return;
        }
        attempted = true;
        signal = RegisterWindowMessageW(L"LiquidIslands.Native.19");
        ready = signal && resolve(dll);
        if (!ready) {
            Wh_Log(L"Native XAML styling unavailable, keeping glass only");
            return;
        }
        shellHook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_REORDER,
                                    nullptr, shellEvent, GetCurrentProcessId(),
                                    0, WINEVENT_OUTOFCONTEXT);
        hoverHook = SetWinEventHook(
            EVENT_OBJECT_STATECHANGE, EVENT_OBJECT_STATECHANGE, nullptr,
            shellEvent, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    }
    static ULONGLONG fallback = 0, settle = 0, nextTreeEvent = 0;
    static RECT previous{};
    static UINT lastDpi = 0;
    RECT bounds{};
    if (!GetWindowRect(bar, &bounds))
        return;
    UINT dpi = GetDpiForWindow(bar);
    bool changed =
        lastBar != bar || dpi != lastDpi || !EqualRect(&bounds, &previous);
    bool full = changed || dirty.load() || now >= fallback;
    if (now >= nextTreeEvent && treePending.exchange(false))
        full = true;
    if (auto due = confirmAt.load();
        due && now >= due && confirmAt.compare_exchange_strong(due, 0))
        full = true;
    bool preview = previewPending.exchange(false);
    if (preview)
        settle = now + 180;
    else if (settle && now >= settle) {
        settle = 0;
        preview = true;
    }
    if (!full && !preview)
        return;
    if (GetSettings().roundPreviews)
        connectPreview();
    else if (!full)
        return;
    previous = bounds;
    lastDpi = dpi;
    lastBar = bar;
    if (full) {
        forceTree = true;
        fallback = now + 5000;
        nextTreeEvent = now + 1000;
    }
    request(bar);
}
void shutdown() {
    restoring = true;
    if (hoverHook) {
        UnhookWinEvent(hoverHook);
        hoverHook = nullptr;
    }
    if (shellHook) {
        UnhookWinEvent(shellHook);
        shellHook = nullptr;
    }
    if (ready)
        request(lastBar);
    while (calls.load())
        Sleep(1);
}
}  // namespace IslandShell

namespace NowPlaying {
using Time = ULONGLONG;
inline void boostVibrance(double& r,
                          double& g,
                          double& b,
                          double satMul,
                          double brightLift) {
    double lum = 0.299 * r + 0.587 * g + 0.114 * b;
    r = lum + (r - lum) * satMul;
    g = lum + (g - lum) * satMul;
    b = lum + (b - lum) * satMul;
    // Screen-style soft optical lift so bright glass stays luminous without
    // clipping harshly
    r = r + (255.0 - r) * brightLift;
    g = g + (255.0 - g) * brightLift;
    b = b + (255.0 - b) * brightLift;
    r = std::clamp(r, 0.0, 255.0);
    g = std::clamp(g, 0.0, 255.0);
    b = std::clamp(b, 0.0, 255.0);
}

struct MediaState {
    bool canPrev = false, canPlay = false, canNext = false;
    bool shuffle = false, canShuffle = false, canRepeat = false,
         canSeek = false;
    int repeat = 0, count = 0;
    double rate = 1;
    std::wstring app;
    bool hasSession = false;
    bool playing = false;
    std::wstring title = L"Nothing playing";
    std::wstring subtitle;
    std::wstring key;
    double durationSec = 0.0;
    double positionSec = 0.0;
    Time fetchedTick = 0;
    bool hasArt = false;
    int artW = 0, artH = 0;
    uint64_t artVersion = 0;
    std::shared_ptr<std::vector<DWORD>> artPixels;
    double domR = 72.0, domG = 138.0, domB = 220.0;
};

enum class MediaCmd {
    None,
    Prev,
    PlayPause,
    Next,
    Seek,
    Shuffle,
    Repeat,
    Cycle
};

struct MediaBridge {
    std::mutex mtx;
    MediaState state;
    std::deque<std::pair<MediaCmd, int64_t>> commands;
    uint64_t revision = 0;
    void readIfNew(MediaState& value, uint64_t& seen) {
        std::unique_lock<std::mutex> lk(mtx, std::try_to_lock);
        if (!lk.owns_lock())
            return;
        if (revision != seen) {
            value = state;
            seen = revision;
        }
    }
    // Delegates only signal the worker. An in-flight callback keeps its event
    // alive.
    struct Signals {
        HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        std::atomic<bool> metadata{true};
        ~Signals() {
            if (event)
                CloseHandle(event);
        }
    };
    std::shared_ptr<Signals> signals;
    HANDLE wakeEvent = nullptr;
    std::atomic<bool> stop{false};
    std::atomic<bool> tracking{false}, blurArt{false};
    std::thread worker;

    void init() {
        stop = false;
        try {
            signals = std::make_shared<Signals>();
            wakeEvent = signals->event;
            if (!wakeEvent)
                return;
            worker = std::thread([this] { threadMain(); });
        } catch (...) {
            signals.reset();
            wakeEvent = nullptr;
        }
    }
    void shutdown() {
        stop = true;
        if (wakeEvent)
            SetEvent(wakeEvent);
        if (worker.joinable())
            worker.join();
        wakeEvent = nullptr;
        signals.reset();
    }
    void send(MediaCmd cmd, int64_t seekTicks = 0) {
        {
            std::lock_guard<std::mutex> lk(mtx);
            if (commands.size() < 12)
                commands.push_back({cmd, seekTicks});
        }
        if (wakeEvent)
            SetEvent(wakeEvent);
    }

    static bool looksLikeHexOrId(const std::wstring& s) {
        if (s.empty())
            return true;
        if (s.find(L"_crx_") != std::wstring::npos)
            return true;
        int hexCount = 0, alphaNum = 0;
        for (wchar_t ch : s) {
            if (iswxdigit(ch))
                ++hexCount;
            if (iswalnum(ch))
                ++alphaNum;
        }
        if (s.size() >= 8 && alphaNum > 0 &&
            (double(hexCount) / alphaNum) >= 0.80)
            return true;
        if (s.size() >= 14 && s.find(L' ') == std::wstring::npos &&
            s.find_first_of(L"0123456789") != std::wstring::npos) {
            int digits = 0;
            for (wchar_t ch : s)
                if (iswdigit(ch))
                    ++digits;
            if (digits >= 4)
                return true;
        }
        return false;
    }

    static std::wstring friendlyApp(const std::wstring& aumid) {
        if (aumid.empty())
            return L"";
        std::wstring low = aumid;
        for (auto& c : low)
            c = towlower(c);
        struct Map {
            const wchar_t* pat;
            const wchar_t* name;
        };
        static const Map known[] = {
            {L"spotify", L"Spotify"},
            {L"telegram", L"Telegram"},
            {L"whatsapp", L"WhatsApp"},
            {L"discord", L"Discord"},
            {L"soundcloud", L"SoundCloud"},
            {L"youtube", L"YouTube"},
            {L"applemusic", L"Apple Music"},
            {L"apple music", L"Apple Music"},
            {L"netflix", L"Netflix"},
            {L"twitch", L"Twitch"},
            {L"vlc", L"VLC"},
            {L"zunemusic", L"Media Player"},
            {L"mediaplayer", L"Media Player"},
            {L"firefox", L"Firefox"},
            {L"zen", L"Zen Browser"},
            {L"brave", L"Brave"},
            {L"vivaldi", L"Vivaldi"},
            {L"opera", L"Opera"},
            {L"msedge", L"Edge"},
            {L"chrome", L"Chrome"},
        };
        for (const auto& m : known) {
            if (low.find(m.pat) != std::wstring::npos)
                return m.name;
        }
        std::wstring s = aumid;
        auto bang = s.find(L'!');
        if (bang != std::wstring::npos)
            s = s.substr(0, bang);
        if (s.size() > 4 && s.substr(s.size() - 4) == L".exe")
            s.resize(s.size() - 4);
        auto dot = s.rfind(L'.');
        if (dot != std::wstring::npos && dot + 1 < s.size())
            s = s.substr(dot + 1);
        auto exe = s.rfind(L".exe");
        if (exe != std::wstring::npos)
            s = s.substr(0, exe);
        if (looksLikeHexOrId(s))
            return L"";
        if (!s.empty())
            s[0] = towupper(s[0]);
        return s;
    }

    static bool decodeArt(const std::vector<uint8_t>& bytes,
                          int targetSize,
                          std::vector<DWORD>& outPixels,
                          int& outW,
                          int& outH,
                          double& domR,
                          double& domG,
                          double& domB,
                          bool softBlur) {
        if (bytes.empty())
            return false;
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
        if (!hMem)
            return false;
        void* pMem = GlobalLock(hMem);
        if (!pMem) {
            GlobalFree(hMem);
            return false;
        }
        memcpy(pMem, bytes.data(), bytes.size());
        GlobalUnlock(hMem);

        IStream* pStream = nullptr;
        if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &pStream)) || !pStream) {
            GlobalFree(hMem);
            return false;
        }
        bool ok = false;
        {
            Gdiplus::Bitmap src(pStream);
            if (src.GetLastStatus() == Gdiplus::Ok && src.GetWidth() > 0 &&
                src.GetHeight() > 0) {
                int sw = int(src.GetWidth()), sh = int(src.GetHeight());
                int crop = std::min(sw, sh);
                int cx = (sw - crop) / 2, cy = (sh - crop) / 2;
                outW = targetSize;
                outH = targetSize;
                outPixels.assign(size_t(outW) * outH, 0);
                Gdiplus::Bitmap dst(outW, outH, outW * 4, PixelFormat32bppPARGB,
                                    reinterpret_cast<BYTE*>(outPixels.data()));
                Gdiplus::Graphics g(&dst);
                g.SetInterpolationMode(
                    Gdiplus::InterpolationModeHighQualityBicubic);
                g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
                g.DrawImage(&src, Gdiplus::Rect(0, 0, outW, outH), cx, cy, crop,
                            crop, Gdiplus::UnitPixel);
                g.Flush();

                double sr = 0, sg = 0, sb = 0, wsum = 0;
                for (int y = 0; y < outH; y += 2) {
                    for (int x = 0; x < outW; x += 2) {
                        DWORD px = outPixels[size_t(y) * outW + x];
                        double r = (px >> 16) & 255;
                        double gr = (px >> 8) & 255;
                        double b = px & 255;
                        double mx = std::max({r, gr, b});
                        double mn = std::min({r, gr, b});
                        double sat = mx > 1.0 ? (mx - mn) / mx : 0.0;
                        double w = 0.25 + sat * 2.1;
                        sr += r * w;
                        sg += gr * w;
                        sb += b * w;
                        wsum += w;
                    }
                }
                if (wsum > 0) {
                    domR = sr / wsum;
                    domG = sg / wsum;
                    domB = sb / wsum;
                    boostVibrance(domR, domG, domB, 1.38, 0.08);
                }

                if (softBlur) {
                    std::vector<DWORD> tmp(outPixels.size(), 0);
                    int rad = std::max(2, targetSize / 20);
                    for (int pass = 0; pass < 2; ++pass) {
                        for (int y = 0; y < outH; ++y) {
                            for (int x = 0; x < outW; ++x) {
                                int r = 0, gr = 0, b = 0, cnt = 0;
                                for (int k = -rad; k <= rad; ++k) {
                                    int xx = std::clamp(x + k, 0, outW - 1);
                                    DWORD p = outPixels[size_t(y) * outW + xx];
                                    r += (p >> 16) & 255;
                                    gr += (p >> 8) & 255;
                                    b += p & 255;
                                    ++cnt;
                                }
                                tmp[size_t(y) * outW + x] =
                                    0xFF000000u | ((r / cnt) << 16) |
                                    ((gr / cnt) << 8) | (b / cnt);
                            }
                        }
                        for (int y = 0; y < outH; ++y) {
                            for (int x = 0; x < outW; ++x) {
                                int r = 0, gr = 0, b = 0, cnt = 0;
                                for (int k = -rad; k <= rad; ++k) {
                                    int yy = std::clamp(y + k, 0, outH - 1);
                                    DWORD p = tmp[size_t(yy) * outW + x];
                                    r += (p >> 16) & 255;
                                    gr += (p >> 8) & 255;
                                    b += p & 255;
                                    ++cnt;
                                }
                                outPixels[size_t(y) * outW + x] =
                                    0xFF000000u | ((r / cnt) << 16) |
                                    ((gr / cnt) << 8) | (b / cnt);
                            }
                        }
                    }
                }
                ok = true;
            }
        }
        pStream->Release();
        return ok;
    }

    void threadMain() {
        bool winrtOk = false;
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            winrtOk = true;
        } catch (...) {
            try {
                winrtOk =
                    SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
            } catch (...) {
            }
        }
        if (!winrtOk)
            return;

        using Manager = winrt::Windows::Media::Control::
            GlobalSystemMediaTransportControlsSessionManager;
        using Status = winrt::Windows::Media::Control::
            GlobalSystemMediaTransportControlsSessionPlaybackStatus;

        Manager manager{nullptr};
        using Session = winrt::Windows::Media::Control::
            GlobalSystemMediaTransportControlsSession;
        using Repeat = winrt::Windows::Media::MediaPlaybackAutoRepeatMode;
        Session selected{nullptr};
        std::wstring lastKey;
        std::vector<uint8_t> cachedRawBytes;
        int artRetryCount = 0;
        Session watched{nullptr};
        std::optional<winrt::event_token> current, list, media, playback,
            timeline;
        bool managerFallback = false, sessionFallback = false;
        auto changed = [sig = signals](auto const&, auto const&) noexcept {
            SetEvent(sig->event);
        };
        auto metadataChanged = [sig = signals](auto const&,
                                               auto const&) noexcept {
            sig->metadata = true;
            SetEvent(sig->event);
        };
        auto detachSession = [&] {
            if (watched) {
                try {
                    if (media)
                        watched.MediaPropertiesChanged(*media);
                } catch (...) {
                }
                try {
                    if (playback)
                        watched.PlaybackInfoChanged(*playback);
                } catch (...) {
                }
                try {
                    if (timeline)
                        watched.TimelinePropertiesChanged(*timeline);
                } catch (...) {
                }
            }
            media = {};
            playback = {};
            timeline = {};
            watched = nullptr;
            sessionFallback = false;
            signals->metadata = true;
            cachedRawBytes.clear();
            artRetryCount = 0;
        };
        auto detachAll = [&] {
            detachSession();
            if (manager) {
                try {
                    if (current)
                        manager.CurrentSessionChanged(*current);
                } catch (...) {
                }
                try {
                    if (list)
                        manager.SessionsChanged(*list);
                } catch (...) {
                }
            }
            current = {};
            list = {};
            manager = nullptr;
            selected = nullptr;
            managerFallback = false;
        };
        uint64_t artVer = 0;
        bool lastBlurFlag = false;
        Time lastGood = 0;

        while (!stop.load()) {
            MediaCmd cmd = MediaCmd::None;
            int64_t seekTicks = 0;
            {
                std::lock_guard<std::mutex> lk(mtx);
                if (!commands.empty()) {
                    cmd = commands.front().first;
                    seekTicks = commands.front().second;
                    commands.pop_front();
                }
            }

            try {
                if (cmd == MediaCmd::None && !tracking.load()) {
                    detachAll();
                    lastKey.clear();
                    WaitForSingleObject(wakeEvent, INFINITE);
                    continue;
                }
                if (!manager) {
                    manager = Manager::RequestAsync().get();
                    if (manager) {
                        try {
                            current = manager.CurrentSessionChanged(changed);
                            list = manager.SessionsChanged(changed);
                        } catch (...) {
                            managerFallback = true;
                        }
                    }
                }
                if (!manager) {
                    WaitForSingleObject(wakeEvent, 2000);
                    continue;
                }
                auto session = manager.GetCurrentSession();
                auto sessions = manager.GetSessions();
                if (!sessions) {
                    WaitForSingleObject(wakeEvent, 900);
                    continue;
                }
                auto n = sessions.Size();
                if (!session && n)
                    session = sessions.GetAt(0);
                if (!session && lastGood &&
                    GetTickCount64() - lastGood < 1800) {
                    WaitForSingleObject(wakeEvent, 180);
                    continue;
                }
                unsigned index = 0;
                if (selected) {
                    unsigned found = 0;
                    if (sessions.IndexOf(selected, found))
                        session = selected;
                    else
                        selected = nullptr;
                }
                if (cmd == MediaCmd::Cycle && n) {
                    bool known = session && sessions.IndexOf(session, index);
                    selected = sessions.GetAt(known ? (index + 1) % n : 0);
                    session = selected;
                }
                if (session != watched) {
                    detachSession();
                    watched = session;
                    if (watched) {
                        lastKey.clear();
                        try {
                            media =
                                watched.MediaPropertiesChanged(metadataChanged);
                            playback = watched.PlaybackInfoChanged(changed);
                            timeline =
                                watched.TimelinePropertiesChanged(changed);
                        } catch (...) {
                            sessionFallback = true;
                        }
                    }
                }

                if (cmd != MediaCmd::None && session) {
                    switch (cmd) {
                        case MediaCmd::Prev:
                            session.TrySkipPreviousAsync().get();
                            break;
                        case MediaCmd::PlayPause: {
                            auto pb = session.GetPlaybackInfo();
                            if (!pb)
                                break;
                            auto controls = pb.Controls();
                            if (!controls)
                                break;
                            if (controls.IsPlayPauseToggleEnabled())
                                session.TryTogglePlayPauseAsync().get();
                            else if (pb.PlaybackStatus() == Status::Playing &&
                                     controls.IsPauseEnabled())
                                session.TryPauseAsync().get();
                            else if (controls.IsPlayEnabled())
                                session.TryPlayAsync().get();
                            break;
                        }
                        case MediaCmd::Next:
                            session.TrySkipNextAsync().get();
                            break;
                        case MediaCmd::Seek: {
                            auto tl = session.GetTimelineProperties();
                            auto pb = session.GetPlaybackInfo();
                            if (tl && pb && pb.Controls() &&
                                pb.Controls().IsPlaybackPositionEnabled()) {
                                auto start = tl.StartTime().count(),
                                     end = tl.EndTime().count();
                                if (end > start)
                                    session
                                        .TryChangePlaybackPositionAsync(
                                            std::clamp<int64_t>(
                                                start + seekTicks, start, end))
                                        .get();
                            }
                            break;
                        }
                        case MediaCmd::Shuffle: {
                            auto pb = session.GetPlaybackInfo();
                            if (pb && pb.Controls() &&
                                pb.Controls().IsShuffleEnabled()) {
                                auto shuffle = pb.IsShuffleActive();
                                session
                                    .TryChangeShuffleActiveAsync(
                                        !(shuffle && shuffle.Value()))
                                    .get();
                            }
                            break;
                        }
                        case MediaCmd::Repeat: {
                            auto pb = session.GetPlaybackInfo();
                            if (pb && pb.Controls() &&
                                pb.Controls().IsRepeatEnabled()) {
                                auto repeat = pb.AutoRepeatMode();
                                auto mode =
                                    repeat ? repeat.Value() : Repeat::None;
                                session
                                    .TryChangeAutoRepeatModeAsync(
                                        mode == Repeat::None   ? Repeat::List
                                        : mode == Repeat::List ? Repeat::Track
                                                               : Repeat::None)
                                    .get();
                            }
                            break;
                        }
                        default:
                            break;
                    }
                }

                Time now = GetTickCount64();
                {
                    MediaState next;
                    next.fetchedTick = now;
                    next.artVersion = artVer;

                    if (session) {
                        next.hasSession = true;
                        next.count = int(n);
                        auto pb = session.GetPlaybackInfo();
                        next.playing =
                            pb && (pb.PlaybackStatus() == Status::Playing);

                        if (pb)
                            try {
                                auto controls = pb.Controls();
                                if (!controls)
                                    throw winrt::hresult_error(E_NOINTERFACE);
                                next.canPrev = controls.IsPreviousEnabled();
                                next.canNext = controls.IsNextEnabled();
                                next.canPlay =
                                    controls.IsPlayPauseToggleEnabled() ||
                                    (next.playing ? controls.IsPauseEnabled()
                                                  : controls.IsPlayEnabled());
                                next.canShuffle = controls.IsShuffleEnabled();
                                next.canRepeat = controls.IsRepeatEnabled();
                                next.canSeek =
                                    controls.IsPlaybackPositionEnabled();
                                auto sh = pb.IsShuffleActive();
                                next.shuffle = sh && sh.Value();
                                auto rep = pb.AutoRepeatMode();
                                if (rep)
                                    next.repeat =
                                        rep.Value() == Repeat::Track  ? 1
                                        : rep.Value() == Repeat::List ? 2
                                                                      : 0;
                                auto rate = pb.PlaybackRate();
                                if (rate)
                                    next.rate = rate.Value();
                            } catch (...) {
                            }
                        auto tl = session.GetTimelineProperties();
                        int64_t st = tl ? tl.StartTime().count() : 0;
                        int64_t en = tl ? tl.EndTime().count() : 0;
                        int64_t pos = tl ? tl.Position().count() : 0;
                        if (en > st) {
                            next.durationSec = double(en - st) / 10000000.0;
                            double p = double(std::clamp(pos, st, en) - st) /
                                       10000000.0;
                            if (next.playing) {
                                auto lu = tl.LastUpdatedTime();
                                if (lu.time_since_epoch().count() > 0) {
                                    auto diff = std::chrono::duration_cast<
                                                    winrt::Windows::Foundation::
                                                        TimeSpan>(
                                                    winrt::clock::now() - lu)
                                                    .count();
                                    if (diff > 0 && diff < 36000000000LL)
                                        p += next.rate * double(diff) /
                                             10000000.0;
                                }
                            }
                            next.positionSec =
                                std::clamp(p, 0.0, next.durationSec);
                        }

                        if (signals->metadata.exchange(false) ||
                            lastKey.empty()) {
                            auto props =
                                session.TryGetMediaPropertiesAsync().get();

                            std::wstring title =
                                props ? std::wstring(props.Title()) : L"";
                            std::wstring artist =
                                props ? std::wstring(props.Artist()) : L"";
                            std::wstring app = friendlyApp(
                                std::wstring(session.SourceAppUserModelId()));

                            next.app = app;
                            if (looksLikeHexOrId(artist))
                                artist.clear();
                            if (title.empty() && !app.empty()) {
                                title = app;
                                app.clear();
                            }
                            if (title.empty())
                                title = L"Media";
                            next.title = title;
                            next.subtitle = !artist.empty() ? artist : app;
                            if (next.subtitle == next.title)
                                next.subtitle.clear();
                            next.key =
                                title + L"|" + artist + L"|" +
                                std::wstring(session.SourceAppUserModelId());

                            bool keyChanged = (next.key != lastKey);
                            bool curBlur = blurArt.load();
                            bool needFetch =
                                keyChanged ||
                                (artRetryCount < 3 && cachedRawBytes.empty());
                            bool needDecode = (curBlur != lastBlurFlag) &&
                                              !cachedRawBytes.empty();

                            if (keyChanged) {
                                lastKey = next.key;
                                cachedRawBytes.clear();
                                artRetryCount = 0;
                            }

                            if (needFetch && !props)
                                ++artRetryCount;
                            if (needFetch && props)
                                try {
                                    ++artRetryCount;
                                    auto ref = props.Thumbnail();
                                    if (ref) {
                                        auto stream = ref.OpenReadAsync().get();
                                        uint64_t rsz = stream.Size();
                                        if (rsz > 0 &&
                                            rsz <= 8ULL * 1024 * 1024) {
                                            stream.Seek(0);
                                            uint32_t sz = uint32_t(rsz);
                                            winrt::Windows::Storage::Streams::
                                                Buffer buf(sz);
                                            auto readBuf =
                                                stream
                                                    .ReadAsync(
                                                        buf, sz,
                                                        winrt::Windows::
                                                            Storage::Streams::
                                                                InputStreamOptions::
                                                                    ReadAhead)
                                                    .get();
                                            uint32_t len = readBuf.Length();
                                            if (len > 0) {
                                                auto reader =
                                                    winrt::Windows::Storage::
                                                        Streams::DataReader::
                                                            FromBuffer(readBuf);
                                                cachedRawBytes.resize(len);
                                                reader.ReadBytes(
                                                    winrt::array_view<uint8_t>(
                                                        cachedRawBytes.data(),
                                                        cachedRawBytes.data() +
                                                            len));
                                                needDecode = true;
                                            }
                                        }
                                    }
                                }

                                catch (...) {
                                    cachedRawBytes.clear();
                                }
                            if (needDecode && !cachedRawBytes.empty()) {
                                lastBlurFlag = curBlur;
                                next.artPixels =
                                    std::make_shared<std::vector<DWORD>>();
                                if (decodeArt(cachedRawBytes, 336,
                                              *next.artPixels, next.artW,
                                              next.artH, next.domR, next.domG,
                                              next.domB, curBlur)) {
                                    next.hasArt = true;
                                    next.artVersion = ++artVer;
                                }
                            } else if (keyChanged) {
                                next.hasArt = false;
                                next.artVersion = ++artVer;
                            } else {
                                std::lock_guard<std::mutex> lk(mtx);
                                next.hasArt = state.hasArt;
                                next.artW = state.artW;
                                next.artH = state.artH;
                                next.artPixels = state.artPixels;
                                next.domR = state.domR;
                                next.domG = state.domG;
                                next.domB = state.domB;
                            }
                        } else {
                            // Playback and timeline notifications do not
                            // require a metadata request.
                            std::lock_guard<std::mutex> lk(mtx);
                            next.title = state.title;
                            next.subtitle = state.subtitle;
                            next.key = state.key;
                            next.app = state.app;
                            next.hasArt = state.hasArt;
                            next.artW = state.artW;
                            next.artH = state.artH;
                            next.artPixels = state.artPixels;
                            next.domR = state.domR;
                            next.domG = state.domG;
                            next.domB = state.domB;
                        }
                    } else if (!lastKey.empty()) {
                        lastKey.clear();
                        cachedRawBytes.clear();
                        next.artVersion = ++artVer;
                    }

                    {
                        std::lock_guard<std::mutex> lk(mtx);
                        if (next.hasSession)
                            lastGood = GetTickCount64();
                        state = std::move(next);
                        ++revision;
                    }
                }
                {
                    std::lock_guard<std::mutex> lk(mtx);
                    if (!commands.empty())
                        continue;
                }
                // Normally sleep until an event, command, visibility change or
                // shutdown.
                bool retryArt =
                    watched && cachedRawBytes.empty() && artRetryCount < 3;
                DWORD waitMs =
                    retryArt ? 1000
                             : (managerFallback || sessionFallback ? 5000
                                                                   : INFINITE);
                if (WaitForSingleObject(wakeEvent, waitMs) == WAIT_TIMEOUT &&
                    (sessionFallback || retryArt))
                    signals->metadata = true;
            } catch (...) {
                detachAll();
                lastKey.clear();
                cachedRawBytes.clear();
                if (!lastGood || GetTickCount64() - lastGood >= 1800) {
                    std::lock_guard<std::mutex> lk(mtx);
                    state = MediaState{};
                    ++revision;
                }
                if (wakeEvent)
                    WaitForSingleObject(wakeEvent, 1000);
            }
        }
        detachAll();
        winrt::uninit_apartment();
    }
};

std::wstring fmtTime(double sec) {
    int total = std::max(0, int(std::floor(sec)));
    wchar_t buf[32];
    std::swprintf(buf, 32, L"%d:%02d", total / 60, total % 60);
    return buf;
}

struct Surface {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    DWORD* pixels = nullptr;
    int w = 0, h = 0;

    void reset() {
        if (dc && old)
            SelectObject(dc, old);
        if (bmp)
            DeleteObject(bmp);
        if (dc)
            DeleteDC(dc);
        dc = nullptr;
        bmp = nullptr;
        old = nullptr;
        pixels = nullptr;
        w = h = 0;
    }
    bool ensure(int width, int height) {
        if (pixels && w == width && h == height)
            return true;
        reset();
        w = width;
        h = height;
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        dc = CreateCompatibleDC(nullptr);
        if (!dc)
            return false;
        void* data = nullptr;
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &data, nullptr, 0);
        if (!bmp || !data)
            return false;
        old = SelectObject(dc, bmp);
        pixels = static_cast<DWORD*>(data);
        return true;
    }
};

namespace G = Gdiplus;
using Ink = G::Color;
[[clang::no_destroy]] std::optional<MediaBridge> worker;
MediaState song;
uint64_t seen = 0;
ULONG_PTR token = 0;
enum class Action {
    Blank,
    Open,
    Prev,
    Play,
    Next,
    Output,
    Shuffle,
    Repeat,
    Seek,
    Cycle,
    Close
};
struct Box {
    float x, y, w, h;
    bool hit(float a, float b) const {
        return a >= x && b >= y && a < x + w && b < y + h;
    }
    float cx() const { return x + w * .5f; }
    float cy() const { return y + h * .5f; }
};
struct Target {
    Box box;
    Action id;
};
struct Panel {
    HWND hwnd = nullptr;
    Surface surface;
    RECT rect{};
    int mode = -1;
    float w = 0, h = 0;
    bool dirty = true, shown = false;
    Action hot = Action::Blank, pressed = Action::Blank;
    Box track{};
    std::vector<Target> items;
    float fraction = -1;
    float localX(int x) const {
        return x * w / std::max<LONG>(1, rect.right - rect.left);
    }
    float localY(int y) const {
        return y * h / std::max<LONG>(1, rect.bottom - rect.top);
    }
    Action hit(float x, float y) const {
        for (auto& t : items)
            if (t.box.hit(x, y))
                return t.id;
        return Action::Blank;
    }
    float seek(float x) const {
        return std::clamp((x - track.x) / std::max(1.f, track.w), 0.f, 1.f);
    }
    void conceal() {
        if (hwnd && GetCapture() == hwnd)
            ReleaseCapture();
        if (shown)
            ShowWindow(hwnd, SW_HIDE);
        shown = false;
        dirty = true;
        pressed = hot = Action::Blank;
        fraction = -1;
    }
    void place(RECT r, int kind, float width, float height) {
        if (!EqualRect(&r, &rect) || mode != kind) {
            if (hwnd && GetCapture() == hwnd)
                ReleaseCapture();
            dirty = true;
            hot = Action::Blank;
            mode = kind;
            rect = r;
            w = width;
            h = height;
        }
    }
};
Panel mini, popup;
bool expanded = false, pinned = false, blockHover = false;
Time entered = 0, departed = 0, nextProgress = 0;
void closePopup() {
    expanded = pinned = false;
    departed = entered = 0;
    blockHover = true;
    popup.conceal();
}
void hide() {
    closePopup();
    blockHover = false;
    mini.conceal();
    if (worker && worker->tracking.exchange(false) && worker->wakeEvent)
        SetEvent(worker->wakeEvent);
}
void expand(bool pin) {
    pinned = pin;
    expanded = true;
    departed = 0;
    popup.dirty = true;
}
double elapsed() {
    auto now = GetTickCount64();
    double delta = song.playing && now > song.fetchedTick
                       ? (now - song.fetchedTick) * .001 * song.rate
                       : 0.;
    return std::clamp(song.positionSec + delta, 0., song.durationSec);
}
void path(G::GraphicsPath& p, Box b, float radius) {
    float k = std::min({radius * 2.f, b.w, b.h});
    p.AddArc(b.x, b.y, k, k, 180.f, 90.f);
    p.AddArc(b.x + b.w - k, b.y, k, k, 270.f, 90.f);
    p.AddArc(b.x + b.w - k, b.y + b.h - k, k, k, 0.f, 90.f);
    p.AddArc(b.x, b.y + b.h - k, k, k, 90.f, 90.f);
    p.CloseFigure();
}
struct Painter {
    Panel& v;
    G::Graphics& g;
    G::FontFamily family{L"Segoe UI"};
    G::FontFamily icons{L"Segoe MDL2 Assets"};
    Ink white{255, 255, 255, 255}, sub{210, 243, 245, 255},
        blue{255, 137, 213, 255};
    void pill(Box b, float radius, Ink ink) {
        if (b.w <= 0 || b.h <= 0)
            return;
        G::GraphicsPath p;
        path(p, b, radius);
        G::SolidBrush br(ink);
        g.FillPath(&br, &p);
    }
    void text(Box b,
              const std::wstring& str,
              float size,
              Ink ink,
              bool bold = false,
              bool center = false,
              bool glyph = false) {
        G::Font f(glyph ? &icons : &family, size,
                  bold ? G::FontStyleBold : G::FontStyleRegular, G::UnitPixel);
        G::StringFormat fmt;
        fmt.SetFormatFlags(G::StringFormatFlagsNoWrap);
        fmt.SetLineAlignment(G::StringAlignmentCenter);
        fmt.SetAlignment(center ? G::StringAlignmentCenter
                                : G::StringAlignmentNear);
        fmt.SetTrimming(G::StringTrimmingEllipsisCharacter);
        G::SolidBrush br(ink);
        g.DrawString(str.c_str(), -1, &f, G::RectF(b.x, b.y, b.w, b.h), &fmt,
                     &br);
    }
    void glass(Box b, float radius, bool full) {
        G::GraphicsPath p;
        path(p, b, radius);
        Ink top(full ? 249 : 176, BYTE(38 + song.domR * .45),
                BYTE(37 + song.domG * .44), BYTE(50 + song.domB * .5));
        Ink bottom(full ? 252 : 158, 18, 18, 32);
        G::LinearGradientBrush fill(G::PointF(0, 0), G::PointF(b.w * .42f, b.h),
                                    top, bottom);
        g.FillPath(&fill, &p);
        G::LinearGradientBrush shine(G::PointF(0, 0), G::PointF(b.w, b.h),
                                     Ink(133, 255, 255, 255),
                                     Ink(34, 255, 255, 255));
        G::Pen line(&shine, 1.f);
        g.DrawPath(&line, &p);
    }
    void art(Box b, float radius) {
        pill(b, radius, Ink(74, 215, 220, 240));
        if (song.hasArt && song.artPixels && !song.artPixels->empty()) {
            G::Bitmap image(song.artW, song.artH, song.artW * 4,
                            PixelFormat32bppPARGB,
                            reinterpret_cast<BYTE*>(song.artPixels->data()));
            auto save = g.Save();
            G::GraphicsPath p;
            path(p, b, radius);
            g.SetClip(&p, G::CombineModeIntersect);
            g.DrawImage(&image, b.x, b.y, b.w, b.h);
            g.Restore(save);
        } else
            text(b, L"\uE8D6", std::min(58.f, b.w * .49f), sub, false, true,
                 true);
    }
    bool bind(Box b, Action id, bool enabled = true) {
        if (!enabled)
            return false;
        v.items.push_back({b, id});
        if (id != Action::Seek && (id == v.hot || id == v.pressed))
            pill(b, std::min(15.f, b.h * .5f),
                 Ink(id == v.pressed ? 74 : 36, 255, 255, 255));
        return true;
    }
    void triangle(float x, float y, float a, int sign, G::Brush& br) {
        G::PointF vertices[3] = {{x - sign * .48f * a, y - .60f * a},
                                 {x + sign * .58f * a, y},
                                 {x - sign * .48f * a, y + .60f * a}};
        G::GraphicsPath p;
        p.AddPolygon(vertices, 3);
        G::Pen edge(&br, a * .135f);
        edge.SetLineJoin(G::LineJoinRound);
        g.FillPath(&br, &p);
        g.DrawPath(&edge, &p);
    }
    void transport(float x, float y, float gap, float size) {
        for (int i = -1; i <= 1; ++i) {
            Action cmd = i < 0 ? Action::Prev : i ? Action::Next : Action::Play;
            float cx = x + gap * i, hh = std::min(gap, v.mode == 1   ? 30.f
                                                       : v.mode == 2 ? 32.f
                                                                     : 42.f);
            Box btn{cx - gap * .5f, y - hh * .5f, gap, hh};
            // Some media providers report false capability flags during focus
            // changes. Send skip requests to the selected session and let it
            // decide.
            bool enabled = song.hasSession && (i != 0 || song.canPlay);
            bind(btn, cmd, enabled);
            for (int shadow = 1; shadow >= 0; --shadow) {
                float yy = y + shadow * 1.4f;
                Ink col = shadow                     ? Ink(123, 0, 0, 0)
                          : (v.mode == 0 || enabled) ? white
                                                     : Ink(132, 255, 255, 255);
                G::SolidBrush br(col);
                if (i) {
                    for (float dx : {-.46f, .46f})
                        triangle(cx + dx * size, yy, size * .89f, i, br);
                } else if (song.playing) {
                    for (float dx : {-.44f, .1f})
                        pill({cx + size * dx, yy - size * .64f, size * .34f,
                              size * 1.28f},
                             size * .12f, col);
                } else
                    triangle(cx + .06f * size, yy, size * 1.18f, 1, br);
            }
        }
    }
    void output(Box b) {
        pill(b, b.h * .5f, Ink(32, 255, 255, 255));
        bind(b, Action::Output);
        float x = b.cx(), y = b.cy();
        G::Pen pen(white, 1.45f);
        g.DrawRectangle(&pen, x - 7.f, y - 5.3f, 14.f, 9.f);
        g.DrawLine(&pen, x - 9.f, y + 5.f, x + 9.f, y + 5.f);
    }
    void progress(Box b) {
        v.track = b;
        auto pos = elapsed();
        if (v.fraction >= 0)
            pos = v.fraction * song.durationSec;
        float f = song.durationSec > 0 ? float(pos / song.durationSec) : 0;
        bool seekable = song.canSeek && song.durationSec > 0;
        bind({b.x - 4, b.y - 8, b.w + 8, b.h + 16}, Action::Seek, seekable);
        pill(b, 3, Ink(74, 255, 255, 255));
        pill({b.x, b.y, b.w * f, b.h}, 3, white);
        if (v.mode == 3) {
            if (seekable)
                pill({b.x + b.w * f - 5, b.cy() - 5, 10, 10}, 5, white);
            text({16, b.y + 6, 90, 19}, fmtTime(pos), 11, sub);
            text({206, b.y + 6, 96, 19}, L"−" + fmtTime(song.durationSec - pos),
                 11, sub, false, true);
        }
    }
    void draw() {
        v.items.clear();
        if (v.mode == 0) {
            pill({0, 0, v.w, v.h}, 21, Ink(2, 0, 0, 0));
            transport(67.5f, 22, 44, 13);
            return;
        }
        bool big = v.mode == 3;
        glass({1, 1, v.w - 2, v.h - 2}, big ? 30 : 22, big);
        if (v.mode == 1) {
            art({12, 11, 40, 40}, 9);
            output({82, 12, 31, 30});
            text({10, 52, 105, 19}, song.title, 12.2f, white, true);
            text({10, 69, 105, 16}, song.subtitle, 10.6f, sub);
            transport(62, 103, 36, 10.8f);
        } else if (v.mode == 2) {
            art({10, 11, 72, 72}, 15);
            output({207, 8, 30, 28});
            text({91, 6, 114, 19}, song.title, 12.6f, white, true);
            text({91, 23, 114, 16}, song.subtitle, 10.7f, sub);
            progress({92, 46, 139, 3});
            transport(161.5f, 73, 44, 11);
        } else {
            art({16, 16, 274, 274}, 20);
            pill({256, 24, 26, 26}, 13, Ink(164, 12, 13, 24));
            bind({256, 24, 26, 26}, Action::Close);
            text({256, 24, 26, 26}, L"\uE711", 11, white, false, true, true);
            text({16, 299, 274, 26}, song.title, 17, white, true, true);
            text({16, 325, 274, 20}, song.subtitle, 13, sub, false, true);
            progress({18, 360, 270, 5});
            transport(153, 410, 52, 16);
            bind({14, 390, 40, 40}, Action::Shuffle, song.canShuffle);
            text({14, 390, 40, 40}, L"\uE8B1", 17,
                 !song.canShuffle ? Ink(72, 255, 255, 255)
                 : song.shuffle   ? blue
                                  : white,
                 false, true, true);
            bind({252, 390, 40, 40}, Action::Repeat, song.canRepeat);
            text({252, 390, 40, 40}, song.repeat == 1 ? L"\uE8ED" : L"\uE8EE",
                 17,
                 !song.canRepeat ? Ink(72, 255, 255, 255)
                 : song.repeat   ? blue
                                 : white,
                 false, true, true);
            pill({14, 439, 230, 41}, 15, Ink(22, 255, 255, 255));
            bind({14, 439, 230, 41}, Action::Cycle, song.count > 1);
            art({20, 445, 29, 29}, 7);
            text({55, 441, 151, 37},
                 song.app.empty() ? (song.hasSession ? L"Media" : L"No session")
                                  : song.app,
                 12, white, true);
            if (song.count > 1)
                text({201, 441, 37, 37}, L"\uE76C", 13, sub, false, true, true);
            output({251, 439, 41, 41});
        }
        if (!big)
            v.items.push_back({{0, 0, v.w, v.h}, Action::Open});
    }
};
void paint(Panel& p, HWND bar) {
    int w = p.rect.right - p.rect.left, h = p.rect.bottom - p.rect.top;
    if (w < 8 || h < 8 || !p.hwnd)
        return;
    if (p.dirty || !p.shown) {
        auto& s = p.surface;
        if (!s.ensure(w, h))
            return;
        memset(s.pixels, 0, size_t(w) * h * 4);
        {
            G::Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB,
                             reinterpret_cast<BYTE*>(s.pixels));
            G::Graphics g(&bitmap);
            g.ScaleTransform(w / p.w, h / p.h);
            g.SetInterpolationMode(G::InterpolationModeBilinear);
            g.SetSmoothingMode(G::SmoothingModeAntiAlias);
            g.SetTextRenderingHint(G::TextRenderingHintAntiAliasGridFit);
            Painter painter{p, g};
            painter.draw();
        }
        POINT xy{p.rect.left, p.rect.top}, origin{};
        SIZE size{w, h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        if (!UpdateLayeredWindow(p.hwnd, nullptr, &xy, &size, s.dc, &origin, 0,
                                 &blend, ULW_ALPHA))
            return;
        p.dirty = false;
    }
    // Do not fight Explorer for the slot directly adjacent to the bar.
    // Intervening shell windows are normal when Start or overflow is open.
    bool show = !p.shown || !IsWindowVisible(p.hwnd);
    if (!show && (&p == &popup || (!shellOpen && !IsTopmost(bar))))
        return;
    // Explorer can insert an input site covering the tray without changing
    // the ordering of the taskbar HWND. Check the actual player position.
    static Time retryAt = 0;
    static bool previousShell = false;
    if (&p == &mini) {
        if (previousShell != shellOpen) {
            previousShell = shellOpen;
            retryAt = 0;
            p.dirty = true;
        }
        auto stamp = GetTickCount64();
        if (shellOpen && stamp >= retryAt) {
            retryAt = stamp + 300;
            POINT center{(p.rect.left + p.rect.right) / 2,
                         (p.rect.top + p.rect.bottom) / 2};
            if (show || WindowFromPoint(center) != p.hwnd) {
                if (SetWindowPos(p.hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                 SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE |
                                     SWP_NOOWNERZORDER | SWP_SHOWWINDOW)) {
                    p.shown = true;
                    p.dirty = true;
                }
            }
        }
        if (shellOpen && p.shown)
            return;
    }
    static Time checkAt = 0;
    auto now = GetTickCount64();
    if (!show) {
        if (now < checkAt)
            return;
        checkAt = now + 180;
        HWND scan = bar;
        for (int i = 0; i < 256; ++i) {
            scan = GetWindow(scan, GW_HWNDPREV);
            if (!scan || !IsTopmost(scan))
                break;
            if (scan == p.hwnd)
                return;
            if (i == 255)
                return;
        }
    }
    HWND after = HWND_TOPMOST;
    if (&p == &mini) {
        auto above = GetWindow(bar, GW_HWNDPREV);
        if (above && above != p.hwnd && IsTopmost(above))
            after = above;
    }
    UINT flags = SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (show)
        flags |= SWP_SHOWWINDOW;
    if (SetWindowPos(p.hwnd, after, 0, 0, 0, 0, flags))
        p.shown = true;
}
void action(Action a) {
    switch (a) {
        case Action::Open:
            expand(true);
            break;
        case Action::Close:
            closePopup();
            break;
        case Action::Cycle:
            worker->send(MediaCmd::Cycle);
            break;
        case Action::Prev:
            worker->send(MediaCmd::Prev);
            break;
        case Action::Next:
            worker->send(MediaCmd::Next);
            break;
        case Action::Play:
            worker->send(MediaCmd::PlayPause);
            break;
        case Action::Shuffle:
            worker->send(MediaCmd::Shuffle);
            break;
        case Action::Repeat:
            worker->send(MediaCmd::Repeat);
            break;
        case Action::Output: {
            closePopup();
            if ((GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_LWIN) |
                 GetAsyncKeyState(VK_RWIN) | GetAsyncKeyState(VK_MENU) |
                 GetAsyncKeyState(VK_SHIFT)) &
                0x8000)
                break;
            WORD keys[] = {VK_LWIN, VK_LCONTROL, 'V',
                           'V',     VK_LCONTROL, VK_LWIN};
            INPUT inputs[6]{};
            for (int j = 0; j < 6; ++j) {
                inputs[j].type = INPUT_KEYBOARD;
                inputs[j].ki.wVk = keys[j];
                if (j >= 3)
                    inputs[j].ki.dwFlags = KEYEVENTF_KEYUP;
            }
            SendInput(6, inputs, sizeof(INPUT));
            break;
        }
        default:
            break;
    }
}
LRESULT CALLBACK handle(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto p = reinterpret_cast<Panel*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        p = static_cast<Panel*>(
            reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(p));
    }
    if (p)
        try {
            float x = p->localX(short(LOWORD(lp))),
                  y = p->localY(short(HIWORD(lp)));
            switch (msg) {
                case WM_MOUSEACTIVATE:
                    return MA_NOACTIVATE;
                case WM_MOUSEMOVE: {
                    auto hot = p->hit(x, y);
                    if (p->hot != hot) {
                        p->hot = hot;
                        p->dirty = true;
                    }
                    if (p->pressed == Action::Seek) {
                        p->fraction = p->seek(x);
                        p->dirty = true;
                    }
                    return 0;
                }
                case WM_LBUTTONDOWN:
                    p->pressed = p->hit(x, y);
                    if (p->pressed == Action::Seek)
                        p->fraction = p->seek(x);
                    SetCapture(hwnd);
                    p->dirty = true;
                    return 0;
                case WM_LBUTTONUP: {
                    auto id = p->pressed;
                    p->pressed = Action::Blank;
                    p->fraction = -1;
                    p->dirty = true;
                    if (GetCapture() == hwnd)
                        ReleaseCapture();
                    if (id == Action::Seek && song.durationSec > 0)
                        worker->send(
                            MediaCmd::Seek,
                            int64_t(p->seek(x) * song.durationSec * 10000000.));
                    else if (id == p->hit(x, y))
                        action(id);
                    return 0;
                }
                case WM_CAPTURECHANGED:
                    p->pressed = Action::Blank;
                    p->fraction = -1;
                    p->dirty = true;
                    return 0;
                case WM_RBUTTONUP:
                    if (pinned || p == &popup)
                        closePopup();
                    else
                        expand(true);
                    return 0;
                case WM_CLOSE:
                    closePopup();
                    return 0;
            }
        } catch (...) {
            return 0;
        }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void tick(HWND bar, const Layout& layout, const Settings& o) {
    // Shell flyouts can temporarily sit above the tray. Only hide for
    // a foreground application covering the monitor, never for a tray hit.
    bool obscured = false;
    if (!shellOpen && !IsTopmost(bar)) {
        HWND fg = GetForegroundWindow();
        RECT bounds{};
        if (fg && VisibleBounds(fg, bar, bounds) && IsAppWindow(fg) &&
            CoversArea(bounds, layout.monitor, 2)) {
            wchar_t cls[96]{};
            GetClassNameW(fg, cls, 96);
            obscured = wcscmp(cls, L"Windows.UI.Core.CoreWindow") &&
                       wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland");
        }
    }
    if (!available || !o.musicEnabled || layout.Count() != 2 || obscured) {
        if (mini.shown || popup.shown || (worker && worker->tracking))
            hide();
        return;
    }

    if (!worker)
        return;
    if (!worker->tracking.exchange(true) && worker->wakeEvent)
        SetEvent(worker->wakeEvent);
    bool hadSession = song.hasSession, wasPlaying = song.playing,
         couldPlay = song.canPlay;
    auto rev = seen;
    worker->readIfNew(song, seen);
    active = song.hasSession;
    if (rev != seen) {
        static uint64_t lastArt = 0;
        if (lastArt != song.artVersion) {
            lastArt = song.artVersion;
            if (GetCapture() == mini.hwnd || GetCapture() == popup.hwnd)
                ReleaseCapture();
        }
        if (mini.mode != 0 || hadSession != song.hasSession ||
            wasPlaying != song.playing || couldPlay != song.canPlay)
            mini.dirty = true;
        popup.dirty = true;
    }
    auto plan = layout.player;
    if (plan.mode < 0 || (o.musicHide && !active)) {
        mini.conceal();
        closePopup();
        return;
    }
    auto r = layout.tray;
    int x = r.left + (r.right - r.left - plan.reserve - plan.width) / 2;
    int y = r.top + (r.bottom - r.top - plan.height) / 2;
    int mode = plan.mode;
    mini.place({x, y, x + plan.width, y + plan.height}, mode,
               mode == 1   ? 124.f
               : mode == 2 ? 246.f
                           : 135.f,
               mode == 1   ? 124.f
               : mode == 2 ? 94.f
                           : 44.f);
    auto m = layout.monitor;
    double factor =
        std::min({GetDpiForWindow(bar) / 96., (r.top - m.top - 18) / 494.,
                  (m.right - m.left - 20) / 306.});
    if (factor < .45)
        closePopup();
    else {
        int w = int(306 * factor), h = int(494 * factor);
        int left = std::clamp(x + (plan.width - w) / 2, int(m.left + 6),
                              int(m.right - 6 - w));
        int bottom = int(r.top - 8 * factor);
        popup.place({left, bottom - h, left + w, bottom}, 3, 306, 494);
    }
    auto now = GetTickCount64();
    POINT pt{};
    GetCursorPos(&pt);
    bool inside = PtInRect(&mini.rect, pt) && WindowFromPoint(pt) == mini.hwnd;
    bool overPopup = expanded && PtInRect(&popup.rect, pt);
    if (!inside) {
        entered = 0;
        blockHover = false;
        if (mini.hot != Action::Blank) {
            mini.hot = Action::Blank;
            mini.dirty = true;
        }
    }
    if (!overPopup && popup.hot != Action::Blank) {
        popup.hot = Action::Blank;
        popup.dirty = true;
    }
    if (inside && !expanded && o.musicHover && !blockHover && factor >= .45) {
        if (!entered)
            entered = now;
        if (now - entered >= Time(o.musicDelay))
            expand(false);
    }
    if (expanded) {
        if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0)
            closePopup();
        else if (inside || overPopup || GetCapture() == popup.hwnd ||
                 GetCapture() == mini.hwnd)
            departed = 0;
        else if ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) &
                 0x8000)
            closePopup();
        else if (!pinned) {
            if (!departed)
                departed = now;
            if (now - departed > 470)
                closePopup();
        }
    }
    if (song.playing && now >= nextProgress) {
        if (mode == 2)
            mini.dirty = true;
        if (expanded)
            popup.dirty = true;
        nextProgress = now + 250;
    }
    paint(mini, bar);
    if (expanded)
        paint(popup, bar);
}
void init(HINSTANCE inst) {
    worker.emplace();
    G::GdiplusStartupInput info;
    if (G::GdiplusStartup(&token, &info, nullptr) != G::Ok)
        return;
    WNDCLASSW c{};
    c.hInstance = inst;
    c.lpszClassName = className;
    c.lpfnWndProc = handle;
    c.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32649));
    if (!RegisterClassW(&c))
        return;
    for (auto p : {&mini, &popup}) {
        p->hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
            className, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, inst, p);
        if (!p->hwnd)
            return;
    }
    worker->init();
    available = worker->wakeEvent != nullptr;
}
void stop(HINSTANCE inst) {
    hide();
    available = false;
    worker->shutdown();
    for (auto p : {&mini, &popup}) {
        if (p->hwnd)
            DestroyWindow(p->hwnd);
        p->hwnd = nullptr;
        p->surface.reset();
    }
    worker.reset();
    UnregisterClassW(className, inst);
    if (token)
        G::GdiplusShutdown(token);
}

}  // namespace NowPlaying

// All pacing decisions are local to one display. Keep a short grace
// period to avoid reopening capture on every crossing of an island edge.
struct GlassPacing {
    bool adaptive = false;
    int wallpaperRate = 0;
    int liveRate = 0;
    ULONGLONG screenUntil = 0;
    ULONGLONG nextEngine = 0;
    ULONGLONG lastChange = 0;

    bool configure(bool enable, int limit, int wallpaper) {
        int rate = enable && limit ? std::min(limit, wallpaper) : wallpaper;
        if (enable == adaptive && liveRate == limit && wallpaperRate == rate)
            return false;
        adaptive = enable;
        wallpaperRate = rate;
        liveRate = limit;
        nextEngine = lastChange = screenUntil = 0;
        return true;
    }

    void keepScreen(ULONGLONG now) {
        screenUntil = now + 1400;
    }

    bool needScreen(ULONGLONG now, bool wallpaper, bool direct, bool clean,
                    bool cached, bool refresh) {
        if (!adaptive || !wallpaper) {
            keepScreen(now);
            return true;
        }
        if (!direct && clean && (!cached || refresh))
            keepScreen(now);
        return now < screenUntil;
    }

    bool due(ULONGLONG micros) const {
        return !adaptive || micros >= nextEngine;
    }

    void consumed(ULONGLONG micros, bool changed) {
        if (!adaptive)
            return;
        if (changed || !lastChange)
            lastChange = micros;
        // Stop expensive comparisons at video rate on duplicated frames.
        int rate = micros - lastChange >= 1200000 ? 4 : wallpaperRate;
        ULONGLONG step = 1000000 / rate;
        // Carry timer jitter forward without allowing bursts after a pause.
        if (nextEngine && micros - nextEngine < step / 2)
            nextEngine += step;
        else
            nextEngine = micros + step;
    }
};

// Reuse the six rows already read for black-frame rejection. Keep the full
// BGRA values, so the comparison needs no second GPU readback.
struct GlassSamples {
    UINT32 previous[192]{};
    UINT count = 0;
    bool update(const UINT32* data, UINT n) {
        if (n > 192 || !n)
            return true;
        if (n == count && !std::memcmp(previous, data, n * sizeof(UINT32)))
            return false;
        std::copy_n(data, n, previous);
        count = n;
        return true;
    }
};

// One independent capture, swap chain and wallpaper cache per taskbar.
struct Renderer : std::enable_shared_from_this<Renderer> {
    GlassPacing pacing;
    GlassSamples engineSamples, desktopSamples;
    bool compactPool = false;
    bool videoEconomy = false;
    bool stripsOnly = false;
    bool poolFallback = false;
    ULONGLONG pausedAt = 0;
    ULONGLONG nextStrip = 0;
    ULONGLONG lastStripChange = 0;
    ULONGLONG stripSignature = 0;
    ULONGLONG startLog = 0, requestedScreen = 0, requestedVideo = 0;
    std::atomic<unsigned> presents{0};

    static ULONGLONG PoolBytes(int width, int height, int count) {
        if (width <= 0 || height <= 0 || count <= 0)
            return 0;
        return ULONGLONG(width) * height * 4 * count;
    }

    void ReportUsage(bool enabled) {
        if (!enabled) {
            startLog = 0;
            return;
        }
        auto now = GetTickCount64();
        if (startLog && now - startLog < 10000)
            return;
        unsigned drawn = presents.exchange(0);
        if (startLog) {
            Wh_Log(L"Glass activity %p: %u presents in %llu ms, "
                   L"requested BGRA buffers (KiB) screen=%llu wallpaper=%llu",
                   g_hwnd, drawn, now - startLog, requestedScreen / 1024,
                   requestedVideo / 1024);
        }
        startLog = now;
    }
    UINT64 originalD2DBudget = 0;

    int PoolSize() const {
        return compactPool && !poolFallback ? 1 : 2;
    }

    template <typename Size>
    auto CreatePool(Size size) {
        auto create = [&](int count) {
            return capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
                g_captureDevice,
                directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, count,
                size);
        };
        if (PoolSize() == 1) {
            try {
                return create(1);
            } catch (...) {
                poolFallback = true;
                Wh_Log(L"Using two capture buffers for this display");
            }
        }
        return create(2);
    }

    bool paused = false;
    bool slowDrawTimer = false;
    ULONGLONG lastEngineMotion = 0;
    bool fastGlass = false;
    bool directView = false;
    ULONGLONG lastScreenStart = 0;

    static ULONGLONG Micros() {
        return std::chrono::duration_cast<std::chrono::microseconds>(
                   std::chrono::steady_clock::now().time_since_epoch())
            .count();
    }

    // Older Windhawk SDKs may not project this Windows 11 property.
    template <typename Session>
    static void LimitCapture(Session const& session, int fps) {
        using Span = winrt::Windows::Foundation::TimeSpan;
        if constexpr (requires { session.MinUpdateInterval(Span{}); }) {
            if (fps <= 0)
                return;
            try {
                if (winrt::Windows::Foundation::Metadata::ApiInformation::
                        IsPropertyPresent(
                            L"Windows.Graphics.Capture.GraphicsCaptureSession",
                            L"MinUpdateInterval"))
                    session.MinUpdateInterval(Span{10000000 / fps});
            } catch (...) {
                // The render limiter remains active on unsupported builds.
            }
        }
    }

    RECT secondaryBounds{};
    UINT secondaryDpi = 0;
    ULONGLONG nextBoundsCheck = 0;
    HWND secondary = nullptr;
    ULONGLONG blankSince = 0;
    std::atomic<bool> g_needRestart{false};
    HWND g_hwnd;

    // Guards all the rendering state below.
    std::mutex g_mutex;
    winrt::com_ptr<ID3D11Device> g_d3dDevice;
    winrt::com_ptr<ID3D11DeviceContext> g_d3dContext;
    winrt::com_ptr<IDXGIDevice> g_dxgiDevice;
    winrt::com_ptr<ID2D1Factory1> g_d2dFactory;
    winrt::com_ptr<ID2D1Device> g_d2dDevice;
    winrt::com_ptr<ID2D1DeviceContext> g_d2dContext;
    direct3d11::IDirect3DDevice g_captureDevice{nullptr};
    winrt::com_ptr<IDCompositionDevice> g_dcompDevice;
    winrt::com_ptr<IDCompositionTarget> g_dcompTarget;
    winrt::com_ptr<IDCompositionVisual> g_dcompVisual;
    winrt::com_ptr<IDXGISwapChain1> g_swapChain;
    winrt::com_ptr<ID2D1Bitmap1> g_targetBitmap;
    int g_targetWidth;
    int g_targetHeight;
    winrt::com_ptr<ID3D11Texture2D> g_regionTexture;
    winrt::com_ptr<ID2D1Bitmap1> g_regionBitmap;
    int g_regionWidth;
    int g_regionHeight;
    bool g_regionValid;
    winrt::com_ptr<ID3D11Texture2D> g_desktopTexture;
    bool g_wallpaperActive = false;
    // The source is independent of lens shape, tint and illumination.
    enum class ReflectionSource {
        Waiting,
        Screen,
        Desktop,
        Renderer,
        Host,
        Patch
    };
    ReflectionSource g_source = ReflectionSource::Waiting;
    winrt::com_ptr<ID2D1Bitmap1> g_patchBitmap;
    ULONGLONG g_nextFallback = 0;
    ULONGLONG g_visibleSince = 0;

    void SetSourceLocked(ReflectionSource source) {
        if (g_source == source && source != ReflectionSource::Waiting)
            return;
        g_source = source;
        const wchar_t* name = L"waiting for a visible wallpaper area";
        switch (source) {
            case ReflectionSource::Screen:
                name = L"live window reflections";
                break;
            case ReflectionSource::Desktop:
                name = L"cached desktop strip";
                break;
            case ReflectionSource::Renderer:
                name = L"Wallpaper Engine renderer";
                break;
            case ReflectionSource::Host:
                name = L"Wallpaper Engine desktop host";
                break;
            case ReflectionSource::Patch:
                name = L"mirrored transparent taskbar patch";
                break;
            case ReflectionSource::Waiting:
                break;
        }
        Wh_Log(L"Liquid Islands reflection source = %s", name);
    }
    winrt::com_ptr<ID3D11Texture2D> g_candidate;
    bool g_candidateReady = false;
    ULONGLONG g_candidateTime = 0;
    bool g_cleanDesktop = false;
    ULONGLONG g_cleanSince = 0;
    ULONGLONG g_lastDesktopCopy = 0;
    bool g_cleanRefreshRequested = false;
    winrt::com_ptr<ID2D1Bitmap1> g_lensMap;

    winrt::com_ptr<ID2D1Effect> g_saturationEffect;
    winrt::com_ptr<ID2D1Effect> g_chromaticDisplacement[3];
    winrt::com_ptr<ID2D1Effect> g_chromaticChannel[3];
    winrt::com_ptr<ID2D1Effect> g_chromaticComposite;
    std::chrono::steady_clock::time_point g_lastDraw{};
    std::atomic<bool> g_drawPending{false};
    static constexpr UINT_PTR kDrawTimerId = 2;

    struct Shape {
        winrt::com_ptr<ID2D1Bitmap1> coverage;
        winrt::com_ptr<ID2D1BitmapBrush1> mask;
        unsigned long long revision = 0;
        bool anyCoverage = false;
        winrt::com_ptr<ID2D1RoundedRectangleGeometry> g_clipGeometry;
        winrt::com_ptr<ID2D1LinearGradientBrush> g_rimBrush;
        winrt::com_ptr<ID2D1Bitmap1> g_lightingMap;
        winrt::com_ptr<ID2D1SolidColorBrush> g_tintBrush;
    };
    Shape g_shapes[2];
    bool g_shapeResourcesValid;
    winrt::com_ptr<ID2D1Effect> g_borderEffect;
    winrt::com_ptr<ID2D1Effect> g_blurEffect;
    winrt::com_ptr<ID2D1Effect> g_displacementEffect;
    capture::GraphicsCaptureItem g_captureItem{nullptr};
    capture::Direct3D11CaptureFramePool g_framePool{nullptr};
    capture::GraphicsCaptureSession g_captureSession{nullptr};
    winrt::event_token g_frameArrivedToken;
    bool g_capturing;
    bool g_dirtyRegionsEnabled;
    HMONITOR g_captureMonitor = nullptr;
    Layout g_layout;
    // Protected by g_mutex, in virtual desktop coordinates.
    std::vector<RECT> g_liveStrips;
    int g_softness = 0, g_reach = 0;
    unsigned long long g_revision = 1;
    // Guarded by g_mutex. A callback alone is not proof that a frame
    // made it past the dirty-region and empty-frame checks.
    struct MotionWatch {
        ULONGLONG since = 0;
        ULONGLONG cooldown = 0;
        void request(ULONGLONG now) {
            if (!since)
                since = now;
        }
        bool expired(ULONGLONG now) {
            if (!since || now < since || now - since < 450 || now < cooldown)
                return false;
            since = 0;
            cooldown = now + 4000;
            return true;
        }
    };
    MotionWatch motion;
    winrt::com_ptr<ID2D1Bitmap1> g_wallView;
    winrt::com_ptr<ID3D11Texture2D> g_wallOwner;
    bool g_layoutValid;

    D2D1_COLOR_F ColorFromArgb(UINT32 argb) {
        return D2D1::ColorF(
            ((argb >> 16) & 0xFF) / 255.0f, ((argb >> 8) & 0xFF) / 255.0f,
            (argb & 0xFF) / 255.0f, ((argb >> 24) & 0xFF) / 255.0f);
    }

    bool CreateDevicesLocked() {
        if (g_d3dDevice) {
            return true;
        }

        D3D_FEATURE_LEVEL featureLevels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1,
            D3D_FEATURE_LEVEL_10_0,
        };
        HRESULT hr =
            D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                              D3D11_CREATE_DEVICE_BGRA_SUPPORT, featureLevels,
                              ARRAYSIZE(featureLevels), D3D11_SDK_VERSION,
                              g_d3dDevice.put(), nullptr, g_d3dContext.put());
        if (FAILED(hr)) {
            Wh_Log(L"D3D11CreateDevice failed hr=0x%08X",
                   static_cast<unsigned>(hr));
            return false;
        }

        try {
            g_dxgiDevice = g_d3dDevice.as<IDXGIDevice>();

            D2D1_FACTORY_OPTIONS factoryOptions{};
            winrt::check_hresult(D2D1CreateFactory(
                D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1),
                &factoryOptions, reinterpret_cast<void**>(g_d2dFactory.put())));
            winrt::check_hresult(g_d2dFactory->CreateDevice(g_dxgiDevice.get(),
                                                            g_d2dDevice.put()));
            originalD2DBudget = g_d2dDevice->GetMaximumTextureMemory();
            winrt::check_hresult(g_d2dDevice->CreateDeviceContext(
                D2D1_DEVICE_CONTEXT_OPTIONS_NONE, g_d2dContext.put()));
            g_d2dContext->SetDpi(96.0f, 96.0f);

            winrt::com_ptr<IInspectable> inspectable;
            winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(
                g_dxgiDevice.get(), inspectable.put()));
            g_captureDevice = inspectable.as<direct3d11::IDirect3DDevice>();

            winrt::check_hresult(DCompositionCreateDevice(
                g_dxgiDevice.get(), __uuidof(IDCompositionDevice),
                g_dcompDevice.put_void()));
            winrt::check_hresult(g_dcompDevice->CreateTargetForHwnd(
                g_hwnd, TRUE, g_dcompTarget.put()));
            winrt::check_hresult(
                g_dcompDevice->CreateVisual(g_dcompVisual.put()));
            winrt::check_hresult(g_dcompTarget->SetRoot(g_dcompVisual.get()));

            // Extends the copied region by repeating its edge pixels, so a
            // strong refraction that reaches past the screen edge still finds a
            // colour there instead of transparent black.
            winrt::check_hresult(g_d2dContext->CreateEffect(
                CLSID_D2D1Border, g_borderEffect.put()));
            g_borderEffect->SetValue(D2D1_BORDER_PROP_EDGE_MODE_X,
                                     D2D1_BORDER_EDGE_MODE_CLAMP);
            g_borderEffect->SetValue(D2D1_BORDER_PROP_EDGE_MODE_Y,
                                     D2D1_BORDER_EDGE_MODE_CLAMP);
            winrt::check_hresult(g_d2dContext->CreateEffect(
                CLSID_D2D1GaussianBlur, g_blurEffect.put()));
            winrt::check_hresult(g_d2dContext->CreateEffect(
                CLSID_D2D1DisplacementMap, g_displacementEffect.put()));
            g_displacementEffect->SetValue(
                D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_R);
            g_displacementEffect->SetValue(
                D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT,
                D2D1_CHANNEL_SELECTOR_G);
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"device setup failed hr=0x%08X",
                   static_cast<unsigned>(error.code().value));
            return false;
        }

        return true;
    }

    // Optional color processing. No extra shader/compiler dependencies.
    bool EnsureChromaticEffectsLocked() {
        if (g_chromaticComposite)
            return true;
        try {
            winrt::com_ptr<ID2D1Effect> composite;
            winrt::check_hresult(g_d2dContext->CreateEffect(CLSID_D2D1Composite,
                                                            composite.put()));
            winrt::check_hresult(composite->SetInputCount(3));
            winrt::check_hresult(composite->SetValue(D2D1_COMPOSITE_PROP_MODE,
                                                     D2D1_COMPOSITE_MODE_PLUS));
            for (int i = 0; i < 3; ++i) {
                g_chromaticDisplacement[i] = nullptr;
                g_chromaticChannel[i] = nullptr;
                winrt::check_hresult(g_d2dContext->CreateEffect(
                    CLSID_D2D1DisplacementMap,
                    g_chromaticDisplacement[i].put()));
                auto d = g_chromaticDisplacement[i].get();
                winrt::check_hresult(
                    d->SetValue(D2D1_DISPLACEMENTMAP_PROP_X_CHANNEL_SELECT,
                                D2D1_CHANNEL_SELECTOR_R));
                winrt::check_hresult(
                    d->SetValue(D2D1_DISPLACEMENTMAP_PROP_Y_CHANNEL_SELECT,
                                D2D1_CHANNEL_SELECTOR_G));
                winrt::check_hresult(g_d2dContext->CreateEffect(
                    CLSID_D2D1ColorMatrix, g_chromaticChannel[i].put()));
                // Keep one color channel; source is opaque. PLUS sums channels.
                D2D1_MATRIX_5X4_F matrix{};
                matrix._11 = i == 0 ? 1.0f : 0.0f;
                matrix._22 = i == 1 ? 1.0f : 0.0f;
                matrix._33 = i == 2 ? 1.0f : 0.0f;
                matrix._44 = 1.0f;
                winrt::check_hresult(g_chromaticChannel[i]->SetValue(
                    D2D1_COLORMATRIX_PROP_COLOR_MATRIX, matrix));
                g_chromaticChannel[i]->SetInputEffect(0, d);
                composite->SetInputEffect(i, g_chromaticChannel[i].get());
            }
            g_chromaticComposite = std::move(composite);
            return true;
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"dispersion setup failed hr=0x%08X",
                   static_cast<unsigned>(error.code().value));
            return false;
        }
    }

    // Optional zero-blur wallpaper path. One draw per island uses the same
    // displacement and lighting maps as Direct2D. No external shader files.
#if __has_include(<d3dcompiler.h>)
    struct GlassShader {
        struct Params {
            float offset[4], rect[4], optics[4], tint[4], stroke[4];
        };
        static_assert(sizeof(Params) == 80);
        winrt::com_ptr<ID3D11VertexShader> vs;
        winrt::com_ptr<ID3D11PixelShader> ps;
        winrt::com_ptr<ID3D11SamplerState> sampler;
        winrt::com_ptr<ID3D11Buffer> params;
        winrt::com_ptr<ID3D11ShaderResourceView> lens, lights[2], source;
        winrt::com_ptr<ID3D11RenderTargetView> target;
        ID3D11Texture2D* owner = nullptr;
        bool disabled = false;

        void disable() {
            if (!disabled)
                Wh_Log(L"Single-pass glass unavailable, using Direct2D");
            disabled = true;
        }

        void upload(ID3D11Device* device,
                    int w,
                    int h,
                    const BYTE* pixels,
                    winrt::com_ptr<ID3D11ShaderResourceView>& view) {
            if (disabled)
                return;
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = w;
            desc.Height = h;
            desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.Usage = D3D11_USAGE_IMMUTABLE;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA init{pixels, UINT(w) * 4, 0};
            winrt::com_ptr<ID3D11Texture2D> tex;
            view = nullptr;
            if (FAILED(device->CreateTexture2D(&desc, &init, tex.put())) ||
                FAILED(device->CreateShaderResourceView(tex.get(), nullptr,
                                                        view.put())))
                disable();
        }

        bool compile(ID3D11Device* device) {
            static constexpr char code[] = R"LI(
cbuffer Material : register(b0) {
    float4 crop, box, optics, tint, stroke;
};
Texture2D image : register(t0);
Texture2D field : register(t1);
Texture2D lightMap : register(t2);
SamplerState linearMirror : register(s0);

float4 vertexMain(uint id : SV_VertexID) : SV_Position {
    return float4(id == 1 ? 3.0 : -1.0, id == 2 ? -3.0 : 1.0, 0.0, 1.0);
}

float4 pixelMain(float4 pos : SV_Position) : SV_Target {
    float2 local = pos.xy - box.xy;
    float2 q = abs(local - box.zw * 0.5) - box.zw * 0.5 + optics.x;
    float depth = optics.x - length(max(q, 0.0)) - min(max(q.x, q.y), 0.0);
    float alpha = saturate(depth + 0.5);
    float2 src = pos.xy + crop.xy;
    float2 delta = (field.Load(int3(int2(src), 0)).rg - 0.5) * optics.y;
    float2 center = (src + delta) * crop.zw;
    float2 shift = delta * optics.z * crop.zw;
    float3 c = image.SampleLevel(linearMirror, center, 0).rgb;
    if (optics.z > 0.0) {
        c.r = image.SampleLevel(linearMirror, center - shift, 0).r;
        c.b = image.SampleLevel(linearMirror, center + shift, 0).b;
    }
    float luma = dot(c, float3(0.213, 0.715, 0.072));
    c = saturate(lerp(float3(luma, luma, luma), c, optics.w));
    c = lerp(c, tint.rgb, tint.a);
    if (stroke.z > 0.0) {
        float4 shine = lightMap.Load(int3(int2(local), 0));
        c = shine.rgb + (1.0 - shine.a) * c;
    }
    float v = local.y / box.w;
    float rim = v < 0.5 ? 1.0 - 1.7 * v : 0.15 + 0.8 * (v - 0.5);
    float weight = saturate(stroke.y - depth + 0.5) * stroke.x * rim;
    return float4(lerp(c, float3(1.0, 1.0, 1.0), weight) * alpha, alpha);
}
)LI";
            // Keep the compiler loaded until its blobs have been released.
            struct Compiler {
                HMODULE module = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr,
                                                LOAD_LIBRARY_SEARCH_SYSTEM32);
                ~Compiler() {
                    if (module)
                        FreeLibrary(module);
                }
            } lib;
            if (!lib.module)
                return false;
            auto build = reinterpret_cast<decltype(&D3DCompile)>(
                GetProcAddress(lib.module, "D3DCompile"));
            if (!build)
                return false;
            winrt::com_ptr<ID3DBlob> v, p;
            auto make = [&](const char* entry, const char* profile,
                            ID3DBlob** result) {
                return SUCCEEDED(build(code, sizeof(code) - 1, nullptr, nullptr,
                                       nullptr, entry, profile, 0, 0, result,
                                       nullptr));
            };
            if (!make("vertexMain", "vs_4_0", v.put()) ||
                !make("pixelMain", "ps_4_0", p.put()))
                return false;
            D3D11_BUFFER_DESC cb{};
            cb.ByteWidth = sizeof(Params);
            cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            D3D11_SAMPLER_DESC desc{};
            desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
            desc.AddressU = desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
            desc.AddressV = D3D11_TEXTURE_ADDRESS_MIRROR;
            desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
            desc.MaxAnisotropy = 1;
            return SUCCEEDED(device->CreateVertexShader(
                       v->GetBufferPointer(), v->GetBufferSize(), nullptr,
                       vs.put())) &&
                   SUCCEEDED(device->CreatePixelShader(
                       p->GetBufferPointer(), p->GetBufferSize(), nullptr,
                       ps.put())) &&
                   SUCCEEDED(
                       device->CreateBuffer(&cb, nullptr, params.put())) &&
                   SUCCEEDED(device->CreateSamplerState(&desc, sampler.put()));
        }
    };
    GlassShader shader;

    void ShareMap(ID2D1Bitmap1* bitmap,
                  int width,
                  int height,
                  const BYTE* pixels,
                  winrt::com_ptr<ID3D11ShaderResourceView>& view) {
        if (!fastGlass || shader.disabled)
            return;
        winrt::com_ptr<IDXGISurface> surface;
        if (SUCCEEDED(bitmap->GetSurface(surface.put())) && surface) {
            auto texture = surface.try_as<ID3D11Texture2D>();
            if (texture) {
                D3D11_TEXTURE2D_DESC info{};
                texture->GetDesc(&info);
                if (info.Width == UINT(width) && info.Height == UINT(height) &&
                    (info.BindFlags & D3D11_BIND_SHADER_RESOURCE) &&
                    SUCCEEDED(g_d3dDevice->CreateShaderResourceView(
                        texture.get(), nullptr, view.put())))
                    return;
            }
        }
        shader.upload(g_d3dDevice.get(), width, height, pixels, view);
    }

    bool DrawSinglePass() {
        auto& s = shader;
        auto& l = g_layout;
        if (!fastGlass || s.disabled || !g_wallpaperActive ||
            !g_desktopTexture || !s.lens || l.blur > 0 ||
            g_source == ReflectionSource::Waiting ||
            g_source == ReflectionSource::Patch)
            return false;
        auto dev = g_d3dDevice.get();
        if (!s.vs && !s.compile(dev)) {
            s.disable();
            return false;
        }
        if (!s.target) {
            winrt::com_ptr<ID3D11Texture2D> buffer;
            if (FAILED(g_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D),
                                               buffer.put_void())) ||
                FAILED(dev->CreateRenderTargetView(buffer.get(), nullptr,
                                                   s.target.put()))) {
                s.disable();
                return false;
            }
        }
        if (s.owner != g_desktopTexture.get()) {
            s.source = nullptr;
            if (FAILED(dev->CreateShaderResourceView(
                    g_desktopTexture.get(), nullptr, s.source.put()))) {
                s.disable();
                return false;
            }
            s.owner = g_desktopTexture.get();
        }
        auto ctx = g_d3dContext.get();
        // This device belongs only to the current monitor renderer.
        ctx->ClearState();
        auto target = s.target.get();
        ctx->OMSetRenderTargets(1, &target, nullptr);
        const float clear[4]{};
        ctx->ClearRenderTargetView(target, clear);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(s.vs.get(), nullptr, 0);
        ctx->PSSetShader(s.ps.get(), nullptr, 0);
        auto sampler = s.sampler.get();
        ctx->PSSetSamplers(0, 1, &sampler);
        auto cb = s.params.get();
        ctx->PSSetConstantBuffers(0, 1, &cb);
        auto tint = ColorFromArgb(l.tintArgb);
        for (int i = 0; i < l.Count(); ++i) {
            auto island = l.Part(i);
            auto r = island.glass;
            float x = float(r.left - l.glass.left);
            float y = float(r.top - l.glass.top);
            float w = float(r.right - r.left);
            float h = float(r.bottom - r.top);
            D3D11_VIEWPORT vp{x, y, w, h, 0.f, 1.f};
            ctx->RSSetViewports(1, &vp);
            ID3D11ShaderResourceView* inputs[] = {
                s.source.get(), s.lens.get(), s.lights[i].get()};
            ctx->PSSetShaderResources(0, 3, inputs);
            GlassShader::Params data{
                {float(l.glass.left - l.region.left),
                 float(l.glass.top - l.region.top), 1.f / g_regionWidth,
                 1.f / g_regionHeight},
                {x, y, w, h},
                {float(island.radius), 2.f * std::abs(l.refraction),
                 l.dispersion / 100.f, l.saturation / 100.f},
                {tint.r, tint.g, tint.b, tint.a},
                {l.rimWidth > 0 ? l.rim : 0.f,
                 std::min(float(l.rimWidth), std::min(w, h) * .25f),
                 inputs[2] ? 1.f : 0.f, 0.f}};
            ctx->UpdateSubresource(cb, 0, nullptr, &data, 0, 0);
            ctx->Draw(3, 0);
        }
        ctx->ClearState();
        return true;
    }
#endif

    winrt::com_ptr<ID3D11Texture2D> videoRow;
    capture::Direct3D11CaptureFrame deferred{nullptr};
    bool retryProbe = false;
    ULONGLONG submittedMicros = 0;
    ULONGLONG deferredAt = 0;
    void DropDeferred() {
        if (deferred) {
            try {
                deferred.Close();
            } catch (...) {
            }
            deferred = nullptr;
        }
        retryProbe = false;
    }

    winrt::com_ptr<ID3D11Texture2D> g_checkRow;
    void ReleaseDevicesLocked() {
#if __has_include(<d3dcompiler.h>)
        shader = GlassShader{};
#endif
        videoRow = nullptr;
        g_checkRow = nullptr;
        g_layoutValid = false;
        g_shapeResourcesValid = false;
        g_regionValid = false;
        g_drawPending = false;
        g_lastDraw = {};
        for (auto& item : g_shapes)
            item = Shape{};

        g_saturationEffect = nullptr;
        g_chromaticComposite = nullptr;
        for (int i = 0; i < 3; ++i) {
            g_chromaticChannel[i] = nullptr;
            g_chromaticDisplacement[i] = nullptr;
        }

        g_lensMap = nullptr;
        g_borderEffect = nullptr;
        g_blurEffect = nullptr;
        g_displacementEffect = nullptr;
        g_regionBitmap = nullptr;
        g_regionTexture = nullptr;
        g_regionWidth = g_regionHeight = 0;
        g_wallView = nullptr;
        g_wallOwner = nullptr;
        g_desktopTexture = nullptr;
        g_wallpaperActive = false;
        g_source = ReflectionSource::Waiting;
        g_patchBitmap = nullptr;
        g_nextFallback = g_visibleSince = 0;
        g_candidate = nullptr;
        g_candidateReady = false;
        g_cleanDesktop = false;
        g_cleanSince = g_lastDesktopCopy = 0;
        g_cleanRefreshRequested = false;
        if (g_d2dContext) {
            g_d2dContext->SetTarget(nullptr);
        }
        g_targetBitmap = nullptr;
        g_swapChain = nullptr;
        g_targetWidth = g_targetHeight = 0;
        if (g_dcompTarget) {
            g_dcompTarget->SetRoot(nullptr);
        }
        if (g_dcompDevice) {
            g_dcompDevice->Commit();
        }
        g_dcompVisual = nullptr;
        g_dcompTarget = nullptr;
        g_dcompDevice = nullptr;
        g_captureDevice = nullptr;
        g_d2dContext = nullptr;
        g_d2dDevice = nullptr;
        g_d2dFactory = nullptr;
        g_dxgiDevice = nullptr;
        g_d3dContext = nullptr;
        g_d3dDevice = nullptr;
    }

    bool EnsureSwapChainLocked(int width, int height) {
        if (g_swapChain && g_targetBitmap && g_targetWidth == width &&
            g_targetHeight == height) {
            return true;
        }

#if __has_include(<d3dcompiler.h>)
        shader.target = nullptr;
#endif
        g_d2dContext->SetTarget(nullptr);
        g_targetBitmap = nullptr;

        try {
            if (g_swapChain) {
                winrt::check_hresult(g_swapChain->ResizeBuffers(
                    2, width, height, DXGI_FORMAT_B8G8R8A8_UNORM, 0));
            } else {
                winrt::com_ptr<IDXGIAdapter> adapter;
                winrt::check_hresult(g_dxgiDevice->GetAdapter(adapter.put()));
                winrt::com_ptr<IDXGIFactory2> factory;
                winrt::check_hresult(adapter->GetParent(__uuidof(IDXGIFactory2),
                                                        factory.put_void()));

                DXGI_SWAP_CHAIN_DESC1 desc{};
                desc.Width = width;
                desc.Height = height;
                desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                desc.SampleDesc.Count = 1;
                desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
                desc.BufferCount = 2;
                desc.Scaling = DXGI_SCALING_STRETCH;
                desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
                desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
                winrt::check_hresult(factory->CreateSwapChainForComposition(
                    g_d3dDevice.get(), &desc, nullptr, g_swapChain.put()));
                winrt::check_hresult(
                    g_dcompVisual->SetContent(g_swapChain.get()));
                winrt::check_hresult(g_dcompDevice->Commit());
            }

            winrt::com_ptr<IDXGISurface> backBuffer;
            winrt::check_hresult(g_swapChain->GetBuffer(
                0, __uuidof(IDXGISurface), backBuffer.put_void()));
            D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED));
            winrt::check_hresult(g_d2dContext->CreateBitmapFromDxgiSurface(
                backBuffer.get(), &props, g_targetBitmap.put()));
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"swap chain %dx%d failed hr=0x%08X", width, height,
                   static_cast<unsigned>(error.code().value));
            g_targetBitmap = nullptr;
            g_swapChain = nullptr;
            g_needRestart = true;
            return false;
        }

        g_targetWidth = width;
        g_targetHeight = height;
        return true;
    }

    bool EnsureRegionLocked(int width, int height) {
        if (g_regionTexture && g_regionBitmap && g_regionWidth == width &&
            g_regionHeight == height) {
            return true;
        }

        g_regionBitmap = nullptr;
        g_regionTexture = nullptr;
        g_wallView = nullptr;
        g_wallOwner = nullptr;
        g_desktopTexture = nullptr;
        g_regionValid = false;

        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = width;
        desc.Height = height;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

        try {
            winrt::check_hresult(g_d3dDevice->CreateTexture2D(
                &desc, nullptr, g_regionTexture.put()));
            D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_IGNORE));
            winrt::check_hresult(g_d2dContext->CreateBitmapFromDxgiSurface(
                g_regionTexture.as<IDXGISurface>().get(), &props,
                g_regionBitmap.put()));
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"region texture %dx%d failed hr=0x%08X", width, height,
                   static_cast<unsigned>(error.code().value));
            g_regionBitmap = nullptr;
            g_regionTexture = nullptr;
            return false;
        }

        g_regionWidth = width;
        g_regionHeight = height;
        return true;
    }

    // Builds the RG displacement texture for the lens. It covers the whole
    // copied region and is neutral (128) everywhere except a band along the
    // inside of the glass edge, where it points along the edge normal with a
    // quadratic profile: strongest right at the edge, fading to nothing at the
    // bezel depth.
    bool BuildLensMapLocked() {
        int width = g_regionWidth;
        int height = g_regionHeight;
        std::vector<BYTE> pixels(static_cast<size_t>(width) * height * 4, 128);
        for (int part = 0; part < g_layout.Count(); ++part) {
            const Layout layout = g_layout.Part(part);
            double glassWidth = layout.glass.right - layout.glass.left;
            double glassHeight = layout.glass.bottom - layout.glass.top;
            double originX = layout.glass.left - layout.region.left;
            double originY = layout.glass.top - layout.region.top;
            double centerX = originX + glassWidth * 0.5;
            double centerY = originY + glassHeight * 0.5;
            double halfMin = std::min(glassWidth, glassHeight) * 0.5;
            double bezel =
                std::clamp(static_cast<double>(layout.bezel), 1.0, halfMin);
            // The refraction field uses a corner radius of at least the bezel
            // depth. With a smaller one the edge normal flips abruptly along
            // the corner diagonals and shows up as a mitre crease in the glass.
            double fieldRadius =
                std::clamp(std::max(static_cast<double>(layout.radius), bezel),
                           0.0, halfMin);
            double innerHalfWidth = glassWidth * 0.5 - fieldRadius;
            double innerHalfHeight = glassHeight * 0.5 - fieldRadius;
            // An edge with screen content next to it pulls that content into
            // the rim. An edge flush with the monitor border has nothing beyond
            // it, so it bends the content from inside the glass instead.
            constexpr int kOpenEdgeGap = 8;
            double sign = layout.refraction >= 0 ? 1.0 : -1.0;
            auto edgeDirection = [sign, &layout](int gap) {
                if (layout.edgeDirection == 1)
                    return sign;
                if (layout.edgeDirection == 2)
                    return -sign;
                // Continuous transition avoids abrupt flips when moving the
                // glass.
                return sign *
                       (2.0 * std::clamp(gap / double(kOpenEdgeGap), 0.0, 1.0) -
                        1.0);
            };
            double directionLeft =
                edgeDirection(layout.glass.left - layout.monitor.left);
            double directionTop =
                edgeDirection(layout.glass.top - layout.monitor.top);
            double directionRight =
                edgeDirection(layout.monitor.right - layout.glass.right);
            double directionBottom =
                edgeDirection(layout.monitor.bottom - layout.glass.bottom);

            auto signedDistance = [&](double x, double y) {
                double qx = std::abs(x - centerX) - innerHalfWidth;
                double qy = std::abs(y - centerY) - innerHalfHeight;
                double outsideX = std::max(qx, 0.0);
                double outsideY = std::max(qy, 0.0);
                return std::sqrt(outsideX * outsideX + outsideY * outsideY) +
                       std::min(std::max(qx, qy), 0.0) - fieldRadius;
            };

            for (int y = std::max(0, int(originY));
                 y < std::min(height, int(originY + glassHeight)); ++y) {
                double fy = y + 0.5;
                for (int x = std::max(0, int(originX));
                     x < std::min(width, int(originX + glassWidth)); ++x) {
                    double fx = x + 0.5;
                    double offsetX = 0.0;
                    double offsetY = 0.0;

                    double depth = -signedDistance(fx, fy);
                    if (depth >= -1.5 && depth < bezel) {
                        double gradX = signedDistance(fx + 0.75, fy) -
                                       signedDistance(fx - 0.75, fy);
                        double gradY = signedDistance(fx, fy + 0.75) -
                                       signedDistance(fx, fy - 0.75);
                        double gradLength =
                            std::sqrt(gradX * gradX + gradY * gradY);
                        if (gradLength > 0.0001) {
                            double t =
                                1.0 - std::clamp(depth / bezel, 0.0, 1.0);
                            double amount =
                                std::pow(t, layout.lensCurve / 100.0);
                            // The normal's components fade to zero towards the
                            // middle of the glass, so switching direction per
                            // half leaves no seam.
                            offsetX = (fx < centerX ? directionLeft
                                                    : directionRight) *
                                      gradX / gradLength * amount *
                                      layout.refractionX / 100.0;
                            offsetY = (fy < centerY ? directionTop
                                                    : directionBottom) *
                                      gradY / gradLength * amount *
                                      layout.refractionY / 100.0;
                        }
                    }

                    size_t index = (static_cast<size_t>(y) * width + x) * 4;
                    pixels[index + 0] = 0x80;
                    pixels[index + 1] = static_cast<BYTE>(std::clamp(
                        static_cast<int>(std::lround(128.0 + offsetY * 127.0)),
                        0, 255));
                    pixels[index + 2] = static_cast<BYTE>(std::clamp(
                        static_cast<int>(std::lround(128.0 + offsetX * 127.0)),
                        0, 255));
                    pixels[index + 3] = 0xFF;
                }
            }
        }

        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_IGNORE));
        g_lensMap = nullptr;
        HRESULT hr = g_d2dContext->CreateBitmap(D2D1::SizeU(width, height),
                                                pixels.data(), width * 4,
                                                &props, g_lensMap.put());
        if (FAILED(hr)) {
            Wh_Log(L"lens map failed hr=0x%08X", static_cast<unsigned>(hr));
            return false;
        }
#if __has_include(<d3dcompiler.h>)
        ShareMap(g_lensMap.get(), width, height, pixels.data(), shader.lens);
#endif
        return true;
    }

    // A cached premultiplied BGRA lighting overlay. The normal is computed from
    // the actual rounded rectangle; it follows the capsule instead of painting
    // a generic gradient over the whole taskbar.
    bool BuildLightingMapLocked(const Layout& l, Shape& shape) {
        int w = l.glass.right - l.glass.left, h = l.glass.bottom - l.glass.top;
        double r = l.radius, hw = w * .5, hh = h * .5;
        double angle = l.lightAngle * 3.141592653589793 / 180.0;
        double lx = std::cos(angle), ly = std::sin(angle);
        std::vector<BYTE> pixels(static_cast<size_t>(w) * h * 4, 0);
        for (int y = 0; y < h; ++y) {
            double py = y + .5 - hh;
            for (int x = 0; x < w; ++x) {
                double px = x + .5 - hw;
                double qx = std::abs(px) - (hw - r),
                       qy = std::abs(py) - (hh - r);
                double ox = std::max(qx, 0.0), oy = std::max(qy, 0.0);
                double len = std::hypot(ox, oy);
                double depth = r - len - std::min(std::max(qx, qy), 0.0);
                if (depth < 0 ||
                    depth > std::max(l.highlightWidth, l.shadeWidth))
                    continue;
                double nx = 0, ny = 0;
                if (len > 0.0001) {
                    nx = std::copysign(ox / len, px);
                    ny = std::copysign(oy / len, py);
                } else if (qx > qy)
                    nx = std::copysign(1.0, px);
                else
                    ny = std::copysign(1.0, py);
                double dot = nx * lx + ny * ly;
                double a = std::pow(std::max(dot, 0.0), l.lightFocus);
                double b = std::pow(std::max(-dot, 0.0), l.lightFocus);
                double t = std::max(0.0, 1.0 - depth / l.highlightWidth);
                double v = std::max(0.0, 1.0 - depth / l.shadeWidth);
                double white = l.specular / 100.0 *
                               (a + b * l.secondaryLight / 100.0) * t * t;
                double black =
                    l.innerShade / 100.0 * std::max(-dot, 0.0) * v * v;
                // White over black, both premultiplied.
                double alpha = white + black * (1.0 - white);
                BYTE c = static_cast<BYTE>(
                    std::lround(std::clamp(white, 0.0, 1.0) * 255));
                size_t i = (static_cast<size_t>(y) * w + x) * 4;
                pixels[i] = pixels[i + 1] = pixels[i + 2] = c;
                pixels[i + 3] = static_cast<BYTE>(
                    std::lround(std::clamp(alpha, 0.0, 1.0) * 255));
            }
        }
        auto props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED));

        if (FAILED(g_d2dContext->CreateBitmap(
                D2D1::SizeU(w, h), pixels.data(), w * 4, &props,
                shape.g_lightingMap.put())))
            return false;
#if __has_include(<d3dcompiler.h>)
        ShareMap(shape.g_lightingMap.get(), w, h, pixels.data(),
                 shader.lights[&shape - g_shapes]);
#endif
        return true;
    }

    bool EnsureShapeResourcesLocked() {
        if (g_shapeResourcesValid) {
            return true;
        }

#if __has_include(<d3dcompiler.h>)
        shader.lens = nullptr;
        shader.lights[0] = nullptr;
        shader.lights[1] = nullptr;
#endif
        if (g_layout.Count() == 1)
            g_shapes[1] = Shape{};
        g_lensMap = nullptr;
        if (g_layout.refraction && !BuildLensMapLocked()) {
            g_needRestart = true;
            g_drawPending = false;
            return false;
        }
        for (int part = 0; part < g_layout.Count(); ++part) {
            Shape& shape = g_shapes[part];
            shape = Shape{};
            const Layout layout = g_layout.Part(part);
            float width = float(layout.glass.right - layout.glass.left);
            float height = float(layout.glass.bottom - layout.glass.top);
            float radius = float(layout.radius);
            HRESULT hr = g_d2dFactory->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect(D2D1::RectF(0.0f, 0.0f, width, height),
                                  radius, radius),
                shape.g_clipGeometry.put());
            if (FAILED(hr)) {
                return false;
            }

            if ((layout.tintArgb >> 24) != 0) {
                g_d2dContext->CreateSolidColorBrush(
                    ColorFromArgb(layout.tintArgb), shape.g_tintBrush.put());
            }

            if (layout.rim > 0.0f && layout.rimWidth > 0) {
                D2D1_GRADIENT_STOP stops[] = {
                    {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, layout.rim)},
                    {0.5f, D2D1::ColorF(1.0f, 1.0f, 1.0f, layout.rim * 0.15f)},
                    {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, layout.rim * 0.55f)},
                };
                winrt::com_ptr<ID2D1GradientStopCollection> collection;
                if (SUCCEEDED(g_d2dContext->CreateGradientStopCollection(
                        stops, ARRAYSIZE(stops), collection.put()))) {
                    g_d2dContext->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            D2D1::Point2F(0.0f, 0.0f),
                            D2D1::Point2F(0.0f, height)),
                        collection.get(), shape.g_rimBrush.put());
                }
            }

            if ((layout.specular > 0 || layout.innerShade > 0) &&
                !BuildLightingMapLocked(layout, shape)) {
                Wh_Log(L"lighting bitmap failed; using basic rim");
            }
        }
        g_shapeResourcesValid = true;
        return true;
    }

    // Build in destination coordinates, after displacement. A source-space
    // crop alone cannot reproduce a moving edge because capture is above the
    // bar.
    bool CoveragePixels(const RECT& island,
                        const std::vector<RECT>& windows,
                        int reach,
                        int feather,
                        std::vector<UINT32>& pixels) {
        const int w = island.right - island.left,
                  h = island.bottom - island.top;
        pixels.assign(size_t(w) * h, 0);
        bool any = false;
        for (const RECT& window : windows) {
            const int left = window.left - island.left - reach;
            const int right = window.right - island.left + reach;
            const int top = window.top - island.top - reach;
            const int bottom = window.bottom - island.top + reach;
            for (int y = std::max(0, top); y < std::min(h, bottom); ++y) {
                int dy = std::min(y - top, bottom - 1 - y);
                for (int x = std::max(0, left); x < std::min(w, right); ++x) {
                    int d = std::min(dy, std::min(x - left, right - 1 - x));
                    float t = std::min(1.f, (d + .5f) / std::max(1, feather));
                    UINT32 a = UINT32(255.f * t * t * (3.f - 2.f * t) + .5f);
                    auto& p = pixels[size_t(y) * w + x];
                    p = std::max(p, UINT32(a << 24));
                    any |= a != 0;
                }
            }
        }
        return any;
    }

    bool PrepareCoverage(Shape& shape, const RECT& rect) {
        if (shape.revision == g_revision)
            return shape.anyCoverage;
        std::vector<UINT32> pixels;
        bool any =
            CoveragePixels(rect, g_liveStrips, g_reach, g_softness, pixels);
        if (any) {
            UINT w = rect.right - rect.left, h = rect.bottom - rect.top;
            if (!shape.coverage) {
                auto props = D2D1::BitmapProperties1(
                    D2D1_BITMAP_OPTIONS_NONE,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_PREMULTIPLIED));
                if (FAILED(g_d2dContext->CreateBitmap(
                        D2D1::SizeU(w, h), pixels.data(), 4 * w, &props,
                        shape.coverage.put())))
                    return false;
            } else if (FAILED(shape.coverage->CopyFromMemory(
                           nullptr, pixels.data(), 4 * w)))
                return false;
            if (!shape.mask &&
                FAILED(g_d2dContext->CreateBitmapBrush(
                    shape.coverage.get(), nullptr, nullptr, shape.mask.put())))
                return false;
        }
        shape.revision = g_revision;
        shape.anyCoverage = any;
        return any;
    }

    ID2D1Bitmap1* WallpaperView() {
        if (!g_desktopTexture)
            return g_patchBitmap.get();
        if (g_wallOwner.get() != g_desktopTexture.get() || !g_wallView) {
            g_wallView = nullptr;
            g_wallOwner = nullptr;
            auto props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_IGNORE));
            auto surface = g_desktopTexture.try_as<IDXGISurface>();
            if (!surface || FAILED(g_d2dContext->CreateBitmapFromDxgiSurface(
                                surface.get(), &props, g_wallView.put())))
                return g_patchBitmap.get();
            g_wallOwner = g_desktopTexture;
        }
        return g_wallView.get();
    }

    void PresentLocked() {
        g_lastDraw = std::chrono::steady_clock::now();
        g_drawPending = false;
        HRESULT hr = g_swapChain->Present(0, 0);
        if (hr == S_OK)
            presents.fetch_add(1, std::memory_order_relaxed);
        if (FAILED(hr)) {
            Wh_Log(L"Present failed hr=0x%08X", static_cast<unsigned>(hr));
            g_needRestart = true;
        }
    }

    void DrawLocked() {
        if (!g_layoutValid || !g_regionValid || !g_targetBitmap ||
            !g_regionBitmap || !EnsureShapeResourcesLocked()) {
            return;
        }

        const Layout& layout = g_layout;
#if __has_include(<d3dcompiler.h>)
        if (DrawSinglePass()) {
            PresentLocked();
            return;
        }
#endif
        const bool patch = g_source == ReflectionSource::Patch && g_patchBitmap;
        const bool progressive = g_source == ReflectionSource::Screen &&
                                 g_softness > 0 && g_reach >= 0 &&
                                 !g_liveStrips.empty();
        auto wallpaper = progressive ? WallpaperView() : nullptr;
        const bool blend = progressive && wallpaper;
        auto baseImage = patch ? g_patchBitmap.get() : g_regionBitmap.get();
        if (directView && g_wallpaperActive && !patch &&
            g_source != ReflectionSource::Waiting) {
            if (auto view = WallpaperView())
                baseImage = view;
            else if (g_desktopTexture)
                g_d3dContext->CopyResource(g_regionTexture.get(),
                                           g_desktopTexture.get());
        }
        // The two passes share the full optical chain. Only the input
        // and optional pre-blur change. Mirror instead of stretching the
        // last scanline into the lower rim of the glass.
        float liveBlur = progressive ? std::max(layout.blur, layout.windowBlur)
                                     : layout.blur;
        bool filtering = liveBlur > 0.f;
        auto selectInput = [&](ID2D1Bitmap1* bitmap, float blur) {
            g_borderEffect->SetValue(
                D2D1_BORDER_PROP_EDGE_MODE_X,
                bitmap == g_patchBitmap.get() ? D2D1_BORDER_EDGE_MODE_MIRROR
                                              : D2D1_BORDER_EDGE_MODE_CLAMP);
            g_borderEffect->SetValue(
                D2D1_BORDER_PROP_EDGE_MODE_Y,
                (g_wallpaperActive || progressive) ? D2D1_BORDER_EDGE_MODE_MIRROR
                                                  : D2D1_BORDER_EDGE_MODE_CLAMP);
            g_borderEffect->SetInput(0, bitmap);
            if (filtering)
                g_blurEffect->SetValue(
                    D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, blur);
        };
        ID2D1Effect* base = g_borderEffect.get();
        if (filtering) {
            g_blurEffect->SetInputEffect(0, base);
            base = g_blurEffect.get();
        }
        if (!blend)
            selectInput(baseImage, liveBlur);
        ID2D1Effect* output = base;
        if (layout.refraction != 0 && g_lensMap) {
            float scale =
                2.0f * static_cast<float>(std::abs(layout.refraction));
            if (layout.dispersion > 0 && EnsureChromaticEffectsLocked()) {
                float spread = layout.dispersion / 100.0f;
                for (int i = 0; i < 3; ++i) {
                    auto effect = g_chromaticDisplacement[i].get();
                    effect->SetInputEffect(0, base);
                    effect->SetInput(1, g_lensMap.get());
                    effect->SetValue(D2D1_DISPLACEMENTMAP_PROP_SCALE,
                                     scale * (1.0f + (i - 1) * spread));
                }
                output = g_chromaticComposite.get();
            } else {
                g_displacementEffect->SetInputEffect(0, base);
                g_displacementEffect->SetInput(1, g_lensMap.get());
                g_displacementEffect->SetValue(D2D1_DISPLACEMENTMAP_PROP_SCALE,
                                               scale);
                output = g_displacementEffect.get();
            }
        }
        if (layout.saturation != 100) {
            if (!g_saturationEffect)
                g_d2dContext->CreateEffect(CLSID_D2D1Saturation,
                                           g_saturationEffect.put());
            if (g_saturationEffect) {
                g_saturationEffect->SetInputEffect(0, output);
                g_saturationEffect->SetValue(0u, layout.saturation / 100.0f);
                output = g_saturationEffect.get();
            }
        }

        bool visibleMask[2]{};
        if (blend)
            for (int i = 0; i < layout.Count(); ++i)
                visibleMask[i] =
                    PrepareCoverage(g_shapes[i], layout.Part(i).glass);
        g_d2dContext->SetTarget(g_targetBitmap.get());
        g_d2dContext->BeginDraw();
        g_d2dContext->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        for (int part = 0; part < layout.Count(); ++part) {
            const Shape& shape = g_shapes[part];
            const Layout lens = layout.Part(part);
            float width = float(lens.glass.right - lens.glass.left);
            float height = float(lens.glass.bottom - lens.glass.top);
            float radius = float(lens.radius);
            float sx = float(lens.glass.left - layout.region.left);
            float sy = float(lens.glass.top - layout.region.top);
            auto offset = D2D1::Point2F(0, 0);
            auto sourceRect = D2D1::RectF(sx, sy, sx + width, sy + height);
            g_d2dContext->SetTransform(D2D1::Matrix3x2F::Translation(
                float(lens.glass.left - layout.glass.left),
                float(lens.glass.top - layout.glass.top)));
            g_d2dContext->PushLayer(
                D2D1::LayerParameters1(
                    D2D1::InfiniteRect(), shape.g_clipGeometry.get(),
                    D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(),
                    1.0f, nullptr, D2D1_LAYER_OPTIONS1_NONE),
                nullptr);
            auto drawLens = [&]() {
                g_d2dContext->DrawImage(output, &offset, &sourceRect,
                                        D2D1_INTERPOLATION_MODE_LINEAR,
                                        D2D1_COMPOSITE_MODE_SOURCE_OVER);
            };
            if (blend) {
                selectInput(wallpaper, layout.blur);
                drawLens();
                if (visibleMask[part]) {
                    selectInput(g_regionBitmap.get(), liveBlur);
                    g_d2dContext->PushLayer(
                        D2D1::LayerParameters1(
                            D2D1::RectF(0, 0, width, height), nullptr,
                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                            D2D1::IdentityMatrix(), 0.78f, shape.mask.get(),
                            D2D1_LAYER_OPTIONS1_NONE),
                        nullptr);
                    drawLens();
                    g_d2dContext->PopLayer();
                }
            } else if (g_source != ReflectionSource::Waiting)
                drawLens();
            if (shape.g_tintBrush) {
                g_d2dContext->FillRectangle(
                    D2D1::RectF(0.0f, 0.0f, width, height),
                    shape.g_tintBrush.get());
            }
            if (shape.g_lightingMap) {
                D2D1_RECT_F dest = D2D1::RectF(0, 0, width, height);
                g_d2dContext->DrawBitmap(shape.g_lightingMap.get(), &dest, 1.0f,
                                         D2D1_INTERPOLATION_MODE_LINEAR,
                                         nullptr, nullptr);
            }
            if (shape.g_rimBrush) {
                float stroke = std::min(static_cast<float>(layout.rimWidth),
                                        std::min(width, height) * 0.25f);
                float inset = stroke * 0.5f;
                g_d2dContext->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(inset, inset, width - inset,
                                                  height - inset),
                                      std::max(0.0f, radius - inset),
                                      std::max(0.0f, radius - inset)),
                    shape.g_rimBrush.get(), stroke);
            }
            g_d2dContext->PopLayer();
        }
        g_d2dContext->SetTransform(D2D1::IdentityMatrix());
        HRESULT hr = g_d2dContext->EndDraw();
        g_d2dContext->SetTarget(nullptr);
        if (FAILED(hr)) {
            Wh_Log(L"EndDraw failed hr=0x%08X", static_cast<unsigned>(hr));
            g_needRestart = true;
            return;
        }

        PresentLocked();
    }

    bool FrameTouchesRegionLocked(
        capture::Direct3D11CaptureFrame const& frame) {
        if (!g_dirtyRegionsEnabled) {
            return true;
        }

        try {
            if (frame.DirtyRegionMode() !=
                capture::GraphicsCaptureDirtyRegionMode::ReportOnly) {
                return true;
            }

            RECT region = g_layout.source;
            OffsetRect(&region, -g_layout.monitor.left, -g_layout.monitor.top);
            for (auto const& dirty : frame.DirtyRegions()) {
                RECT dirtyRect{dirty.X, dirty.Y, dirty.X + dirty.Width,
                               dirty.Y + dirty.Height};
                RECT intersection;
                if (IntersectRect(&intersection, &region, &dirtyRect)) {
                    return true;
                }
            }
            return false;
        } catch (...) {
            return true;
        }
    }

    // Classify the visible desktop without hiding, moving or modifying any
    // window.
    struct SceneState {
        RECT monitor;
        RECT work;
        RECT source;
        HWND taskbar;
        HWND firstApp = nullptr;
        bool clean = true;
        const Layout* layout = nullptr;
        int reach = -1;
        std::vector<RECT> strips;
    };

    static BOOL CALLBACK ObserveWindow(HWND hwnd, LPARAM param) {
        auto& scene = *reinterpret_cast<SceneState*>(param);
        RECT bounds{}, overlap{};
        if (!VisibleBounds(hwnd, scene.taskbar, bounds))
            return TRUE;
        // Click-through shell decorations may cover the whole desktop even when
        // no app is visible. They should not permanently block the desktop
        // cache.
        auto ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if ((ex & WS_EX_TRANSPARENT) && (ex & WS_EX_NOACTIVATE) &&
            !IsAppWindow(hwnd))
            return TRUE;
        if (IntersectRect(&overlap, &bounds, &scene.source)) {
            scene.clean = false;
            if (IsAppWindow(hwnd)) {
                if (!scene.firstApp)
                    scene.firstApp = hwnd;
                if (scene.layout &&
                    NearGlass(bounds, *scene.layout, scene.reach))
                    scene.strips.push_back(bounds);
            }
        }
        return scene.firstApp && !scene.layout ? FALSE : TRUE;
    }

    SceneState ReadScene(const Layout& layout,
                         HWND taskbar,
                         HMONITOR monitor,
                         int reach = -1) {
        SceneState scene{layout.monitor, layout.monitor, layout.source,
                         taskbar};
        if (reach >= 0) {
            auto dpi = GetDpiForWindow(taskbar);
            scene.reach = MulDiv(reach, dpi ? dpi : 96, 96);
            scene.layout = &layout;
        }
        MONITORINFO info{sizeof(info)};
        if (GetMonitorInfoW(monitor, &info))
            scene.work = info.rcWork;
        EnumWindows(ObserveWindow, reinterpret_cast<LPARAM>(&scene));
        return scene;
    }

    bool WantsWallpaper(const SceneState& scene, HMONITOR monitor) {
        HWND foreground = GetForegroundWindow();
        if (foreground)
            foreground = GetAncestor(foreground, GA_ROOT);
        RECT bounds{};
        HWND app = nullptr;
        // Prefer the active application; while interacting with the taskbar,
        // use the highest visible app in the sampling strip instead.
        if (VisibleBounds(foreground, scene.taskbar, bounds) &&
            IsAppWindow(foreground) &&
            MonitorFromWindow(foreground, MONITOR_DEFAULTTONULL) == monitor) {
            app = foreground;
        } else if (scene.firstApp &&
                   VisibleBounds(scene.firstApp, scene.taskbar, bounds) &&
                   MonitorFromWindow(scene.firstApp, MONITOR_DEFAULTTONULL) ==
                       monitor) {
            app = scene.firstApp;
        }
        if (!app)
            return false;
        return IsZoomed(app) || CoversArea(bounds, scene.monitor, 8) ||
               CoversArea(bounds, scene.work, 8);
    }

    bool UseWallpaper(const Settings& settings, bool maximized) {
        return settings.wallpaperOnly ||
               (settings.wallpaperWhenMaximized && maximized);
    }

    // When the renderer is unavailable, sample only desktop surfaces or the
    // exposed part of the transparent taskbar. Never sample either island.
    bool DesktopPoint(POINT point, HWND taskbar, bool allowBar) {
        HWND hit = WindowFromPoint(point);
        HWND root = hit ? GetAncestor(hit, GA_ROOT) : nullptr;
        if (!root || root == g_hwnd)
            return false;
        if (root == taskbar)
            return allowBar;
        if (root == GetDesktopWindow() || root == GetShellWindow())
            return true;
        wchar_t name[64]{};
        GetClassNameW(root, name, ARRAYSIZE(name));
        return !wcscmp(name, L"Progman") || !wcscmp(name, L"WorkerW");
    }

    bool ExposedArea(const RECT& area, HWND taskbar, bool allowBar) {
        const int w = area.right - area.left, h = area.bottom - area.top;
        if (w <= 0 || h <= 0)
            return false;
        int nx = std::clamp(w / 80 + 2, 3, 36);
        int ny = std::clamp(h / 60 + 2, 3, 9);
        for (int y = 0; y < ny; ++y) {
            for (int x = 0; x < nx; ++x) {
                POINT pt{area.left + (w - 1) * x / (nx - 1),
                         area.top + (h - 1) * y / (ny - 1)};
                if (!DesktopPoint(pt, taskbar, allowBar))
                    return false;
            }
        }
        return true;
    }

    // Reserve room for Widgets and the clock, plus a guard band around the
    // lenses. Only take pixels inside the visible, bottom-aligned taskbar.
    bool ExposedTaskbarPatch(const Layout& layout,
                             RECT taskbar,
                             int dpi,
                             RECT& patch) {
        RECT bar{};
        if (!IntersectRect(&bar, &taskbar, &layout.monitor) ||
            bar.bottom < layout.monitor.bottom - 2)
            return false;
        const int guard = std::max(4, MulDiv(10, dpi, 96));
        const int inset = std::max(2, MulDiv(4, dpi, 96));
        const int reserve = MulDiv(110, dpi, 96);
        const int clock = MulDiv(230, dpi, 96);
        if (bar.bottom - bar.top < 2 * inset + 8)
            return false;
        long best = 0;
        auto tryGap = [&](long a, long b) {
            a = std::max<long>(a, bar.left + reserve);
            b = std::min<long>(b, bar.right - guard);
            if (b - a < 24 || b - a <= best)
                return;
            RECT r{a, bar.top + inset, b, bar.bottom - inset};
            RECT overlap{};
            if (IntersectRect(&overlap, &r, &layout.dock) ||
                (layout.Count() > 1 &&
                 IntersectRect(&overlap, &r, &layout.tray)))
                return;
            patch = r;
            best = b - a;
        };
        tryGap(bar.left, layout.dock.left - guard);
        tryGap(layout.dock.right + guard, layout.Count() > 1
                                              ? layout.tray.left - guard
                                              : bar.right - clock);
        if (!best && layout.dock.left - bar.left > 2 * guard + 24) {
            // On narrow screens, a shallow strip at the bottom of the left gap
            // avoids the centerline of the Widgets button.
            long left = std::max<long>(bar.left + guard,
                                       layout.dock.left - 2 * reserve);
            long right =
                std::min<long>(bar.right - guard, layout.dock.left - guard);
            long bottom = bar.bottom - 2;
            long top = std::max<long>(bar.top + inset,
                                      bottom - std::max<int>(8, inset * 2));
            RECT r{left, top, right, bottom}, overlap{};
            if (right - left >= 24 && top < bottom &&
                !IntersectRect(&overlap, &r, &layout.dock) &&
                (layout.Count() == 1 ||
                 !IntersectRect(&overlap, &r, &layout.tray))) {
                patch = r;
                return true;
            }
        }
        return best > 0;
    }

    // A second, independent path for a static desktop or a paused wallpaper.
    // Only the requested rectangle is read, never persisted to disk.
    struct VisiblePixels {
        int w = 0, h = 0;
        bool complete = false;
        std::vector<UINT32> bgra;
        RECT area{};
    };

    // A small sample outside the lenses can signal a scene change even
    // with a maximized app and no Windows wallpaper notification.
    struct BackgroundProbe {
        UINT32 rgb[48]{};
        int width = 0, height = 0;
        bool pending = false, refresh = false;
        RECT baselineArea{};

        // A different visible gap tells us nothing about a wallpaper change.
        // A partial sample is a startup fallback, never a reason by itself
        // to evict a full static reflection.
        static bool allowSample(bool haveFull, bool fullSample, bool notified,
                                bool confirmed, bool live, bool animated) {
            if (fullSample || !haveFull || notified)
                return true;
            return !live && animated && confirmed;
        }
        // Store one exposed rectangle per monitor. Only the renderer thread
        // examines this data. No readback is needed on ordinary frames.
        VisiblePixels reference;
        bool verify = false, rejected = false;
        unsigned misses = 0;
        ULONGLONG sampled = 0;
        static constexpr UINT span = 16;
        static constexpr UINT rows = 6;

        bool ready(ULONGLONG now) const {
            return verify && now - sampled <= 600 && reference.w >= 16 &&
                   reference.h >= 2 && !reference.complete;
        }

        int startX(unsigned i) const {
            return (reference.w - int(span)) * (1 + 2 * int(i % 3)) / 6;
        }
        int startY(unsigned i) const {
            return (reference.h - 1) * (1 + 2 * int(i / 3)) / 4;
        }

        // Compare average colors, ignoring isolated widgets and small
        // differences due to animation, color conversion or frame timing.
        bool compare(const UINT32* data) {
            verify = false;
            unsigned mismatches = 0;
            for (unsigned i = 0; i < rows; ++i) {
                auto ref = reference.bgra.data() +
                           startY(i) * reference.w + startX(i);
                int distance = 0;
                for (int shift : {0, 8, 16}) {
                    int sum = 0;
                    for (unsigned j = 0; j < span; ++j) {
                        sum += int((data[i * span + j] >> shift) & 255);
                        sum -= int((ref[j] >> shift) & 255);
                    }
                    distance += std::abs(sum);
                }
                if (distance > 105 * int(span))
                    ++mismatches;
            }
            bool wasRejected = rejected;
            if (mismatches >= 5) {
                if (misses < 2)
                    ++misses;
                if (misses >= 2)
                    rejected = true;
            } else {
                misses = 0;
                if (mismatches <= 2)
                    rejected = false;
            }
            return wasRejected != rejected;
        }
        ULONGLONG next = 0, forced = 0;

        bool changed(const VisiblePixels& pixels) {
            if (pixels.w <= 0 || pixels.h <= 0 || pixels.complete)
                return false;
            const RECT& r = pixels.area;
            bool baseline = width != pixels.w || height != pixels.h ||
                            r.left != baselineArea.left ||
                            r.top != baselineArea.top ||
                            r.right != baselineArea.right ||
                            r.bottom != baselineArea.bottom;
            if (baseline) {
                baselineArea = r;
                pending = false;
                misses = 0;
            }
            UINT32 sample[48]{};
            int different = 0;
            for (int i = 0; i < 48; ++i) {
                int x = (2 * (i % 12) + 1) * pixels.w / 24;
                int y = (2 * (i / 12) + 1) * pixels.h / 8;
                sample[i] = pixels.bgra[y * pixels.w + x];
                for (int shift : {0, 8, 16}) {
                    int a = (sample[i] >> shift) & 255;
                    int b = (rgb[i] >> shift) & 255;
                    if (std::abs(a - b) >= 12) {
                        ++different;
                        break;
                    }
                }
            }
            // Confirm a broad change twice to ignore brief overlays.
            if (!baseline && different >= 8 && !pending) {
                pending = true;
                return false;
            }
            pending = false;
            if (!baseline && different < 8)
                return false;
            width = pixels.w;
            height = pixels.h;
            std::copy_n(sample, 48, rgb);
            return !baseline;
        }
    };
    BackgroundProbe background;
    ULONGLONG nextRendererScan = 0;

    bool ReadVisiblePixels(const RECT& rect, VisiblePixels& out) {
        const int w = rect.right - rect.left, h = rect.bottom - rect.top;
        if (w <= 0 || h <= 0 || static_cast<size_t>(w) * h > 16777216)
            return false;
        out.bgra.resize(static_cast<size_t>(w) * h);
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        HDC screen = GetDC(nullptr);
        if (!screen)
            return false;
        HDC memory = CreateCompatibleDC(screen);
        void* bits = nullptr;
        HBITMAP bmp = memory ? CreateDIBSection(screen, &info, DIB_RGB_COLORS,
                                                &bits, nullptr, 0)
                             : nullptr;
        HGDIOBJ old = (bmp && bits) ? SelectObject(memory, bmp) : nullptr;
        bool usable = false;
        if (old && old != HGDI_ERROR) {
            if (BitBlt(memory, 0, 0, w, h, screen, rect.left, rect.top,
                       SRCCOPY | CAPTUREBLT) &&
                GdiFlush()) {
                auto src = static_cast<const UINT32*>(bits);
                // Ignore GDI's undefined alpha. Reject an entirely black
                // surface.
                for (size_t i = 0; i < out.bgra.size(); ++i) {
                    UINT32 value = src[i];
                    out.bgra[i] = value | 0xff000000u;
                    usable |= (value & 0x00fcfcfcu) != 0;
                }
            }
            SelectObject(memory, old);
        }
        if (bmp)
            DeleteObject(bmp);
        if (memory)
            DeleteDC(memory);
        ReleaseDC(nullptr, screen);
        if (usable) {
            out.area = rect;
            out.w = w;
            out.h = h;
        }
        return usable;
    }

    bool CollectVisibleBackground(const Layout& layout,
                                  HWND taskbar,
                                  bool allowFull,
                                  bool allowPatch,
                                  VisiblePixels& out) {
        if (allowFull && ExposedArea(layout.source, taskbar, false) &&
            ReadVisiblePixels(layout.source, out) &&
            ExposedArea(layout.source, taskbar, false)) {
            out.complete = true;
            return true;
        }
        if (!allowPatch)
            return false;
        RECT bar{}, patch{};
        UINT dpi = GetDpiForWindow(taskbar);
        if (!GetWindowRect(taskbar, &bar))
            return false;
        RECT previous{};
        if (IsWindowVisible(g_hwnd) && GetWindowRect(g_hwnd, &previous) &&
            !EqualRect(&previous, &layout.glass))
            return false;
        // Prefer uncovered desktop beside the glass, above the tray.
        // This stays clear of clock text and taskbar button highlights.
        int edge = std::min<int>(layout.dock.left, layout.glass.left) - 12;
        int bottom = std::min<int>(bar.top, layout.glass.bottom) - 3;
        RECT side{std::max<int>(layout.monitor.left + 8, edge - 160),
                  bottom - 32, edge, bottom};
        if (side.right - side.left >= 24 && side.top >= layout.monitor.top &&
            ExposedArea(side, taskbar, false) &&
            ReadVisiblePixels(side, out) && ExposedArea(side, taskbar, false))
            return true;
        if (!ExposedTaskbarPatch(layout, bar, dpi ? dpi : 96, patch))
            return false;
        return ExposedArea(patch, taskbar, true) &&
               ReadVisiblePixels(patch, out) &&
               ExposedArea(patch, taskbar, true);
    }

    static ULONGLONG StripSignature(const VisiblePixels& pixels) {
        // Sample a fixed grid without allocating another CPU image.
        if (pixels.w <= 0 || pixels.h <= 0)
            return 0;
        ULONGLONG value = (ULONGLONG(pixels.w) << 32) | UINT(pixels.h);
        for (int y = 0; y < 12; ++y) {
            int row = (y * 2 + 1) * pixels.h / 24;
            for (int x = 0; x < 64; ++x) {
                int col = (x * 2 + 1) * pixels.w / 128;
                UINT32 pixel = pixels.bgra[size_t(row) * pixels.w + col];
                value = value * 16777619u + (pixel & 0xffffffu);
            }
        }
        return (value << 1) | (pixels.complete ? 1ull : 0ull);
    }

    bool InstallVisibleBackgroundLocked(const VisiblePixels& pixels,
                                        bool replace) {
        if (pixels.w <= 0 || pixels.h <= 0 || !g_regionTexture ||
            (g_desktopTexture && !replace))
            return false;
        const UINT pitch = static_cast<UINT>(pixels.w) * 4;
        if (pixels.complete) {
            if (pixels.w != g_regionWidth || pixels.h != g_regionHeight)
                return false;
            if (stripsOnly && g_desktopTexture) {
                g_d3dContext->UpdateSubresource(g_desktopTexture.get(), 0,
                                                nullptr, pixels.bgra.data(),
                                                pitch, 0);
                g_lastDesktopCopy = GetTickCount64();
                return true;
            }
            D3D11_TEXTURE2D_DESC desc{};
            g_regionTexture->GetDesc(&desc);
            D3D11_SUBRESOURCE_DATA data{pixels.bgra.data(), pitch, 0};
            winrt::com_ptr<ID3D11Texture2D> fresh;
            if (FAILED(g_d3dDevice->CreateTexture2D(&desc, &data, fresh.put())))
                return false;
            g_desktopTexture = std::move(fresh);
            g_candidateReady = false;
            g_lastDesktopCopy = GetTickCount64();
            g_patchBitmap = nullptr;
            return true;
        }
        auto size = D2D1::SizeU(pixels.w, pixels.h);
        if (g_patchBitmap &&
            g_patchBitmap->GetPixelSize().width == size.width &&
            g_patchBitmap->GetPixelSize().height == size.height)
            return SUCCEEDED(g_patchBitmap->CopyFromMemory(
                nullptr, pixels.bgra.data(), pitch));
        auto props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_IGNORE));
        winrt::com_ptr<ID2D1Bitmap1> patch;
        if (FAILED(g_d2dContext->CreateBitmap(size, pixels.bgra.data(), pitch,
                                              &props, patch.put())))
            return false;
        // Commit only after D2D accepted the replacement.
        ForgetShaderSource();
        g_desktopTexture = nullptr;
        g_wallOwner = nullptr;
        g_wallView = nullptr;
        g_candidateReady = false;
        g_lastDesktopCopy = 0;
        g_patchBitmap = std::move(patch);
        return true;
    }

    // Stage a clean monitor strip. The window thread checks for occlusion again
    // on the following tick before promoting it to the wallpaper cache.
    void StageDesktopLocked(ID3D11Texture2D* frame, const D3D11_BOX& box) {
        const ULONGLONG now = GetTickCount64();
        if (!g_cleanDesktop || g_candidateReady || now - g_cleanSince < 250)
            return;
        // Check at copy time too, in case an app crossed the strip between
        // ticks.
        auto scene = ReadScene(
            g_layout, secondary ? secondary : FindTaskbarInThisProcess(),
            g_captureMonitor);
        if (!scene.clean || WantsWallpaper(scene, g_captureMonitor)) {
            g_cleanDesktop = false;
            return;
        }
        if (!g_candidate) {
            D3D11_TEXTURE2D_DESC desc{};
            g_regionTexture->GetDesc(&desc);
            if (FAILED(g_d3dDevice->CreateTexture2D(&desc, nullptr,
                                                    g_candidate.put())))
                return;
        }
        g_d3dContext->CopySubresourceRegion(g_candidate.get(), 0, 0, 0, 0,
                                            frame, 0, &box);
        g_candidateTime = now;
        g_candidateReady = true;
    }

    // The optional shader keeps its own reference to the source texture.
    void ForgetShaderSource() {
#if __has_include(<d3dcompiler.h>)
        shader.source = nullptr;
        shader.owner = nullptr;
#endif
    }

    void ResetDesktopLocked() {
        DropDeferred();
        ForgetShaderSource();
        g_patchBitmap = nullptr;
        g_nextFallback = 0;
        g_visibleSince = 0;
        g_wallView = nullptr;
        g_wallOwner = nullptr;
        g_desktopTexture = nullptr;
        g_candidate = nullptr;
        g_candidateReady = false;
        g_cleanSince = GetTickCount64();
        g_lastDesktopCopy = 0;
        g_cleanRefreshRequested = false;
    }

    ReflectionSource ChooseWallpaperSource(bool full, bool patch) {
        if (full)
            return ReflectionSource::Desktop;
        if (patch)
            return ReflectionSource::Patch;
        return ReflectionSource::Waiting;
    }

    void PaintWallpaperLocked() {
        auto source =
            ChooseWallpaperSource(!!g_desktopTexture, !!g_patchBitmap);
        if (source == ReflectionSource::Desktop && !directView) {
            g_d3dContext->CopyResource(g_regionTexture.get(),
                                       g_desktopTexture.get());
        }
        SetSourceLocked(source);
        g_regionValid = true;
        DrawLocked();
    }

    bool CanDrawNowLocked() {
        if (g_layout.maxFps == 0 ||
            g_lastDraw == std::chrono::steady_clock::time_point{})
            return true;
        return std::chrono::steady_clock::now() - g_lastDraw >=
               std::chrono::microseconds(1000000 / g_layout.maxFps);
    }

    void FlushPendingDraw() {
        if (g_stop || !g_drawPending.load())
            return;
        std::lock_guard lock(g_mutex);
        if (!captureHeld() && g_drawPending && g_layoutValid && g_regionValid &&
            CanDrawNowLocked())
            DrawLocked();
    }

    void RenderFrameLocked(capture::Direct3D11CaptureFrame const& frame) {
        if (!g_layoutValid || !g_regionTexture) {
            return;
        }
        if (g_wallpaperActive && (!g_cleanDesktop || g_candidateReady ||
                                  GetTickCount64() - g_cleanSince < 250))
            return;
        if (g_regionValid && !motion.since &&
            !(g_cleanDesktop &&
              (!g_desktopTexture || g_lastDesktopCopy < g_cleanSince)) &&
            !FrameTouchesRegionLocked(frame))
            return;

        auto surface = frame.Surface();
        winrt::com_ptr<IDxgiInterfaceAccess> access;
        winrt::check_hresult(
            reinterpret_cast<::IUnknown*>(winrt::get_abi(surface))
                ->QueryInterface(kIID_DxgiInterfaceAccess, access.put_void()));
        winrt::com_ptr<ID3D11Texture2D> frameTexture;
        winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                  frameTexture.put_void()));

        D3D11_TEXTURE2D_DESC desc{};
        frameTexture->GetDesc(&desc);
        RECT region = g_layout.source;
        OffsetRect(&region, -g_layout.monitor.left, -g_layout.monitor.top);
        if (region.left < 0 || region.top < 0 ||
            region.right > static_cast<LONG>(desc.Width) ||
            region.bottom > static_cast<LONG>(desc.Height)) {
            // The monitor mode changed under us; the timer restarts the
            // capture.
            g_needRestart = true;
            return;
        }

        D3D11_BOX box{static_cast<UINT>(region.left),
                      static_cast<UINT>(region.top),
                      0,
                      static_cast<UINT>(region.right),
                      static_cast<UINT>(region.bottom),
                      1};
        if (captureHeld())
            return;
        // Reject transient empty monitor frames before they overwrite the live
        // lens. A sustained black scene may be intentional, so allow it after a
        // grace period.
        if (!g_wallpaperActive) {
            if (UsableWallpaperFrameLocked(frameTexture.get(), box))
                blankSince = 0;
            else {
                auto now = GetTickCount64();
                if (!blankSince)
                    blankSince = now;
                if (now - blankSince < 950 || captureHeld())
                    return;
            }
        }
        StageDesktopLocked(frameTexture.get(), box);
        if (g_wallpaperActive)
            return;
        motion.since = 0;
        SetSourceLocked(ReflectionSource::Screen);
        // A hard cut before displacement would refract the cut itself.
        // Only the legacy path still needs pre-composited strips.
        if (g_desktopTexture && !g_liveStrips.empty() && g_softness <= 0) {
            g_d3dContext->CopyResource(g_regionTexture.get(),
                                       g_desktopTexture.get());
            for (const auto& strip : g_liveStrips) {
                RECT src{};
                if (!IntersectRect(&src, &strip, &g_layout.source))
                    continue;
                UINT x = UINT(src.left - g_layout.source.left),
                     y = UINT(src.top - g_layout.source.top);
                D3D11_BOX part{box.left + x,
                               box.top + y,
                               0,
                               box.left + x + UINT(src.right - src.left),
                               box.top + y + UINT(src.bottom - src.top),
                               1};
                g_d3dContext->CopySubresourceRegion(g_regionTexture.get(), 0, x,
                                                    y, 0, frameTexture.get(), 0,
                                                    &part);
            }
        } else {
            g_d3dContext->CopySubresourceRegion(g_regionTexture.get(), 0, 0, 0,
                                                0, frameTexture.get(), 0, &box);
        }
        g_regionValid = true;
        g_drawPending = true;
        if (CanDrawNowLocked())
            DrawLocked();
    }

    void OnFrameArrived(capture::Direct3D11CaptureFramePool const& sender,
                        winrt::Windows::Foundation::IInspectable const&) {
        g_callbacksInFlight.fetch_add(1);
        try {
            auto frame = sender.TryGetNextFrame();
            if (frame) {
                {
                    std::lock_guard lock(g_mutex);
                    if (!captureHeld() && g_capturing &&
                        sender == g_framePool) {
                        screenWatch.frame(GetTickCount64());
                        RenderFrameLocked(frame);
                    }
                }
                frame.Close();
            }
        } catch (...) {
        }
        g_callbacksInFlight.fetch_sub(1);
    }

    bool StartCaptureLocked(HMONITOR monitor) {
        try {
            auto factory =
                winrt::get_activation_factory<capture::GraphicsCaptureItem>();
            winrt::com_ptr<ICaptureItemInterop> interop;
            winrt::check_hresult(
                reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                    ->QueryInterface(kIID_CaptureItemInterop,
                                     interop.put_void()));
            void* rawItem = nullptr;
            winrt::check_hresult(interop->CreateForMonitor(
                monitor, kIID_GraphicsCaptureItem, &rawItem));
            g_captureItem = capture::GraphicsCaptureItem{
                rawItem, winrt::take_ownership_from_abi};

            auto captureSize = g_captureItem.Size();
            g_framePool = CreatePool(captureSize);
            g_frameArrivedToken = g_framePool.FrameArrived(
                [weak = weak_from_this()](auto const& sender,
                                          auto const& args) {
                    if (auto self = weak.lock())
                        self->OnFrameArrived(sender, args);
                });
            g_captureSession = g_framePool.CreateCaptureSession(g_captureItem);

            g_dirtyRegionsEnabled = false;
            try {
                if (winrt::Windows::Foundation::Metadata::ApiInformation::
                        IsPropertyPresent(
                            L"Windows.Graphics.Capture.GraphicsCaptureSession",
                            L"DirtyRegionMode")) {
                    // Lets frames that changed nothing under the taskbar be
                    // skipped without touching the GPU.
                    g_captureSession.DirtyRegionMode(
                        capture::GraphicsCaptureDirtyRegionMode::ReportOnly);
                    g_dirtyRegionsEnabled = true;
                }
            } catch (...) {
            }
            try {
                g_captureSession.IsBorderRequired(false);
            } catch (...) {
            }
            try {
                g_captureSession.IsCursorCaptureEnabled(false);
            } catch (...) {
            }

            g_regionValid = false;
            g_capturing = true;
            g_captureMonitor = monitor;
            if (pacing.adaptive)
                LimitCapture(g_captureSession, pacing.liveRate);
            g_captureSession.StartCapture();
            requestedScreen = PoolBytes(captureSize.Width, captureSize.Height,
                                        PoolSize());
            Wh_Log(L"capture started monitor=%p dirtyRegions=%d", monitor,
                   g_dirtyRegionsEnabled);
            return true;
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"capture start failed hr=0x%08X",
                   static_cast<unsigned>(error.code().value));
        } catch (...) {
            Wh_Log(L"capture start failed");
        }

        if (compactPool)
            poolFallback = true;
        g_capturing = false;
        g_captureSession = nullptr;
        g_framePool = nullptr;
        g_captureItem = nullptr;
        return false;
    }

    // The optional wallpaper session is polled on the window thread. It does
    // not register callbacks and cannot feed back the taskbar or an
    // application.
    struct EngineCapture {
        HWND renderer = nullptr;
        HWND target = nullptr;
        RECT bounds{};
        RECT windowBounds{};
        ULONGLONG nextProbe = 0;
        ULONGLONG started = 0;
        bool hasFrame = false;
        capture::GraphicsCaptureItem item{nullptr};
        capture::Direct3D11CaptureFramePool pool{nullptr};
        capture::GraphicsCaptureSession session{nullptr};
    };
    EngineCapture g_engine;
    // Quiet desktops are normal. Arm one recovery after a focus change
    // or a sustained stream, not a permanent restart timer.
    struct FrameWatch {
        ULONGLONG last = 0, retryAfter = 0;
        unsigned burst = 0;
        bool armed = false;
        void frame(ULONGLONG now) {
            if (!last || now - last > 650)
                burst = 0;
            last = now;
            if (burst < 12 && ++burst == 12)
                armed = true;
        }
        bool recover(ULONGLONG now) {
            if (!armed)
                return false;
            if (now < retryAfter || now - last < 1800)
                return false;
            armed = false;
            burst = 0;
            retryAfter = now + 8000;
            return true;
        }
    };
    FrameWatch engineWatch, screenWatch;
    HWND previousFocus = nullptr;
    bool retriedPool = false;
    ULONGLONG invalidSince = 0;

    void CloseEngine() {
        DropDeferred();
        try {
            if (g_engine.session)
                g_engine.session.Close();
        } catch (...) {
        }
        try {
            if (g_engine.pool)
                g_engine.pool.Close();
        } catch (...) {
        }
        requestedVideo = 0;
        g_engine = EngineCapture{};
    }

    static bool IsEngineProcess(HWND window) {
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if (!pid || pid == GetCurrentProcessId())
            return false;
        HANDLE process =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process)
            return false;
        wchar_t path[1024]{};
        DWORD size = ARRAYSIZE(path);
        BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
        CloseHandle(process);
        if (!ok)
            return false;
        const wchar_t* name = wcsrchr(path, L'\\');
        name = name ? name + 1 : path;
        return !_wcsicmp(name, L"wallpaper32.exe") ||
               !_wcsicmp(name, L"wallpaper.exe") ||
               !_wcsicmp(name, L"wallpaper64.exe") ||
               !_wcsicmp(name, L"webwallpaper32.exe") ||
               !_wcsicmp(name, L"webwallpaper64.exe");
    }

    struct EngineSearch {
        RECT monitor;
        HWND renderer = nullptr;
    };

    static BOOL CALLBACK FindEngineChild(HWND hwnd, LPARAM arg) {
        auto& search = *reinterpret_cast<EngineSearch*>(arg);
        RECT rect{};
        if (IsWindowVisible(hwnd) && GetWindowRect(hwnd, &rect) &&
            CoversArea(rect, search.monitor, 8) && IsEngineProcess(hwnd)) {
            search.renderer = hwnd;
            return FALSE;
        }
        return TRUE;
    }

    static bool ShellHost(HWND hwnd, bool allowProgman) {
        wchar_t name[64]{};
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != GetCurrentProcessId() ||
            !GetClassNameW(hwnd, name, ARRAYSIZE(name)))
            return false;
        return !wcscmp(name, L"WorkerW") ||
               (allowProgman && !wcscmp(name, L"Progman"));
    }

    static BOOL CALLBACK FindEngineHost(HWND hwnd, LPARAM arg) {
        auto& search = *reinterpret_cast<EngineSearch*>(arg);
        if (ShellHost(hwnd, true))
            EnumChildWindows(hwnd, FindEngineChild, arg);
        return !search.renderer;
    }

    bool OpenEngine(HWND renderer, HWND target, const Layout& layout) {
        RECT window{};
        if (!GetWindowRect(target, &window))
            return false;
        try {
            auto factory =
                winrt::get_activation_factory<capture::GraphicsCaptureItem>();
            winrt::com_ptr<ICaptureItemInterop> interop;
            winrt::check_hresult(
                reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                    ->QueryInterface(kIID_CaptureItemInterop,
                                     interop.put_void()));
            void* raw = nullptr;
            winrt::check_hresult(interop->CreateForWindow(
                target, kIID_GraphicsCaptureItem, &raw));
            g_engine.item = capture::GraphicsCaptureItem{
                raw, winrt::take_ownership_from_abi};
            auto size = g_engine.item.Size();
            auto matches = [&](const RECT& r) {
                return size.Width == r.right - r.left &&
                       size.Height == r.bottom - r.top &&
                       CoversArea(r, layout.region, 0);
            };
            RECT bounds = window;
            // Capture pixels and window coordinates can disagree on mixed DPI
            // displays. Only accept a physical rectangle that matches the
            // frame.
            if (!matches(bounds)) {
                RECT physical{};
                if (SUCCEEDED(DwmGetWindowAttribute(
                        target, DWMWA_EXTENDED_FRAME_BOUNDS, &physical,
                        sizeof(physical))) &&
                    matches(physical))
                    bounds = physical;
                else if (matches(layout.monitor) &&
                         MonitorFromWindow(target, MONITOR_DEFAULTTONULL) ==
                             g_captureMonitor)
                    bounds = layout.monitor;
            }
            if (!matches(bounds)) {
                CloseEngine();
                return false;
            }
            g_engine.pool = CreatePool(size);
            g_engine.session =
                g_engine.pool.CreateCaptureSession(g_engine.item);
            try {
                g_engine.session.IsCursorCaptureEnabled(false);
            } catch (...) {
            }
            try {
                g_engine.session.IsBorderRequired(false);
            } catch (...) {
            }
            g_engine.renderer = renderer;
            g_engine.target = target;
            g_engine.bounds = bounds;
            g_engine.windowBounds = window;
            g_engine.started = GetTickCount64();
            if (pacing.adaptive)
                LimitCapture(g_engine.session, pacing.wallpaperRate);
            pacing.nextEngine = pacing.lastChange = 0;
            lastEngineMotion = GetTickCount64();
            g_engine.session.StartCapture();
            requestedVideo = PoolBytes(size.Width, size.Height, PoolSize());
            return true;
        } catch (...) {
            CloseEngine();
            if (PoolSize() == 1) {
                poolFallback = true;
                return OpenEngine(renderer, target, layout);
            }
            return false;
        }
    }

    // Raised desktop builds can parent the renderer directly to Progman.
    // Only accept the actual ancestor of the verified wallpaper renderer.
    bool OpenEngineHost(HWND renderer, const Layout& layout) {
        HWND root = GetAncestor(renderer, GA_ROOT);
        return root && root != renderer && ShellHost(root, true) &&
               IsChild(root, renderer) && IsEngineProcess(renderer) &&
               OpenEngine(renderer, root, layout);
    }

    void CheckRenderer(const Layout& layout, ULONGLONG now) {
        if (!g_engine.pool || now < nextRendererScan)
            return;
        nextRendererScan = now + 2000;
        EngineSearch current{layout.monitor};
        EnumWindows(FindEngineHost, reinterpret_cast<LPARAM>(&current));
        if (current.renderer && current.renderer != g_engine.renderer) {
            Wh_Log(L"Wallpaper renderer changed");
            CloseEngine();
            engineWatch = {};
        }
    }

    void ManageEngine(const Layout& layout) {
        const auto now = GetTickCount64();
        CheckRenderer(layout, now);
        if (g_engine.pool) {
            RECT latest{};
            HWND root = GetAncestor(g_engine.renderer, GA_ROOT);
            if (!IsWindowVisible(g_engine.renderer) || !ShellHost(root, true) ||
                (g_engine.target != g_engine.renderer &&
                 root != g_engine.target) ||
                !GetWindowRect(g_engine.target, &latest) ||
                !EqualRect(&latest, &g_engine.windowBounds)) {
                CloseEngine();
            } else if (background.rejected && g_engine.hasFrame &&
                       g_engine.target == g_engine.renderer) {
                HWND renderer = g_engine.renderer;
                CloseEngine();
                if (OpenEngineHost(renderer, layout))
                    return;
                g_engine.nextProbe = now + 3000;
            } else if (g_engine.hasFrame && engineWatch.recover(now)) {
                Wh_Log(L"Reopening stalled wallpaper capture");
                // An idle static scene is legitimate. Do not permanently
                // promote its pool just because focus changed.
                // Keep the cached texture and swap chain until a new frame
                // arrives.
                CloseEngine();
            } else if (!g_engine.hasFrame &&
                       now - g_engine.started >
                           (background.rejected ? 2400u : 700u)) {
                HWND renderer = g_engine.renderer;
                bool direct = g_engine.target == renderer;
                if (PoolSize() == 1 && !background.rejected) {
                    poolFallback = true;
                    CloseEngine();
                    if (direct ? OpenEngine(renderer, renderer, layout)
                               : OpenEngineHost(renderer, layout))
                        return;
                }
                CloseEngine();
                if (direct && OpenEngineHost(renderer, layout))
                    return;
                g_engine.nextProbe = now + 10000;
            } else {
                return;
            }
        }
        if (now < g_engine.nextProbe)
            return;
        EngineSearch search{layout.monitor};
        EnumWindows(FindEngineHost, reinterpret_cast<LPARAM>(&search));
        if (!search.renderer) {
            g_engine.nextProbe = now + 3000;
            return;
        }
        if (!OpenEngine(search.renderer, search.renderer, layout) &&
            !OpenEngineHost(search.renderer, layout))
            g_engine.nextProbe = now + 10000;
    }

    bool HasImage(const BYTE* pixels, UINT count) {
        for (UINT i = 0; i < count; ++i, pixels += 4)
            if (pixels[0] > 4 || pixels[1] > 4 || pixels[2] > 4)
                return true;
        return false;
    }

    // Probe six locations to avoid rejecting a valid dark wallpaper solely
    // because the center of the scene is black. One readback covers all probes.
    bool UsableWallpaperFrameLocked(
        ID3D11Texture2D* texture,
        const D3D11_BOX& box,
        const D3D11_TEXTURE2D_DESC* engine = nullptr,
        GlassSamples* samples = nullptr,
        bool* changed = nullptr) {
        constexpr UINT segment = 32;
        if (box.right <= box.left || box.bottom <= box.top)
            return false;
        const UINT width = (std::min)(segment, box.right - box.left);
        auto& probeRow = engine ? videoRow : g_checkRow;
        const bool retry = engine && retryProbe;
        if (!probeRow) {
            D3D11_TEXTURE2D_DESC d{};
            d.Width = segment * 6 +
                      BackgroundProbe::rows * BackgroundProbe::span;
            d.Height = d.MipLevels = d.ArraySize = d.SampleDesc.Count = 1;
            d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            d.Usage = D3D11_USAGE_STAGING;
            d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            if (FAILED(g_d3dDevice->CreateTexture2D(&d, nullptr,
                                                    probeRow.put())))
                return false;
        }
        if (!retry) {
            for (UINT i = 0; i < 6; ++i) {
                const UINT x = box.left + (box.right - box.left - width) *
                                              (1 + 2 * (i % 3)) / 6;
                const UINT y =
                    box.top + (box.bottom - box.top - 1) * (1 + 2 * (i / 3)) / 4;
                D3D11_BOX line{x, y, 0, x + width, y + 1, 1};
                g_d3dContext->CopySubresourceRegion(probeRow.get(), 0, i * width,
                                                    0, 0, texture, 0, &line);
            }
        }
        const auto now = GetTickCount64();
        D3D11_BOX sample{};
        bool verify = engine && !retry && background.ready(now) &&
                      WallpaperCrop(background.reference.area, g_engine.bounds,
                                    engine->Width, engine->Height, sample);
        if (verify) {
            for (UINT i = 0; i < BackgroundProbe::rows; ++i) {
                UINT x = sample.left + background.startX(i);
                UINT y = sample.top + background.startY(i);
                D3D11_BOX line{x, y, 0, x + BackgroundProbe::span, y + 1, 1};
                g_d3dContext->CopySubresourceRegion(
                    probeRow.get(), 0, segment * 6 + i * BackgroundProbe::span,
                    0, 0, texture, 0, &line);
            }
        }
        D3D11_MAPPED_SUBRESOURCE map{};
        // Bind the result to this exact frame. A delayed read must never
        // approve a different frame or overwrite the last good wallpaper.
        const bool defer = engine && videoEconomy && !verify && !retry &&
                           g_engine.hasFrame && !background.rejected &&
                           !slowDrawTimer;
        HRESULT hr = g_d3dContext->Map(
            probeRow.get(), 0, D3D11_MAP_READ,
            defer ? D3D11_MAP_FLAG_DO_NOT_WAIT : 0, &map);
        if (engine)
            retryProbe = defer && hr == DXGI_ERROR_WAS_STILL_DRAWING;
        if (FAILED(hr))
            return false;
        bool ok = HasImage(static_cast<const BYTE*>(map.pData), width * 6);
        bool switched = false;
        if (ok && verify) {
            auto row = static_cast<const UINT32*>(map.pData);
            switched = background.compare(row + segment * 6);
            if (background.misses == 1)
                background.next = now + 300;
        }
        if (ok && samples && changed && !(engine && background.rejected))
            *changed = samples->update(static_cast<const UINT32*>(map.pData),
                                       width * 6);
        g_d3dContext->Unmap(probeRow.get(), 0);
        if (switched) {
            Wh_Log(L"Wallpaper check: %s",
                   background.rejected ? L"using visible patch"
                                       : L"renderer matches again");
            if (background.rejected) {
                background.refresh = true;
                background.next = 0;
            }
        }
        return ok && !(engine && background.rejected);
    }

    bool WallpaperCrop(RECT region,
                       const RECT& bounds,
                       int width,
                       int height,
                       D3D11_BOX& box) {
        if (width != bounds.right - bounds.left ||
            height != bounds.bottom - bounds.top ||
            region.right <= region.left || region.bottom <= region.top ||
            !CoversArea(bounds, region, 0))
            return false;
        OffsetRect(&region, -bounds.left, -bounds.top);
        box = {static_cast<UINT>(region.left),
               static_cast<UINT>(region.top),
               0,
               static_cast<UINT>(region.right),
               static_cast<UINT>(region.bottom),
               1};
        return true;
    }

    // Never paint the wallpaper directly over the live window layer.
    // Its mask blends the two textures during DrawLocked.
    void BackgroundChangedLocked() {
        if (g_wallpaperActive)
            g_regionValid = false;
        else if (g_regionValid && g_source == ReflectionSource::Screen)
            g_drawPending = true;
    }

    ULONGLONG nextBlendFrame = 0;

    void PollEngine() {
        if (!g_engine.pool || g_stop || !IsWindow(g_engine.renderer))
            return;
        const auto micros = Micros();
        if (captureHeld() || g_needRestart) {
            DropDeferred();
            return;
        }
        if (!deferred && !pacing.due(micros))
            return;
        try {
            bool retry = bool(deferred);
            auto frame = retry ? std::move(deferred)
                               : g_engine.pool.TryGetNextFrame();
            deferred = nullptr;
            if (frame && !retry && pacing.adaptive && PoolSize() > 1) {
                if (auto newer = g_engine.pool.TryGetNextFrame()) {
                    frame.Close();
                    frame = std::move(newer);
                }
            }
            if (!frame)
                return;
            {
                std::lock_guard lock(g_mutex);
                auto now = GetTickCount64();
                bool due = pacing.adaptive ||
                           (g_wallpaperActive ? CanDrawNowLocked()
                                              : now >= nextBlendFrame);
                if (!captureHeld() && g_layoutValid && g_regionTexture &&
                    (!retry || now - deferredAt < 250) &&
                    (!g_engine.hasFrame || due) &&
                    (!background.rejected || background.ready(now))) {
                    auto size = frame.ContentSize();
                    D3D11_BOX box{};
                    if (WallpaperCrop(g_layout.region, g_engine.bounds,
                                      size.Width, size.Height, box)) {
                        auto surface = frame.Surface();
                        winrt::com_ptr<IDxgiInterfaceAccess> access;
                        winrt::check_hresult(
                            reinterpret_cast<::IUnknown*>(
                                winrt::get_abi(surface))
                                ->QueryInterface(kIID_DxgiInterfaceAccess,
                                                 access.put_void()));
                        winrt::com_ptr<ID3D11Texture2D> texture;
                        winrt::check_hresult(access->GetInterface(
                            __uuidof(ID3D11Texture2D), texture.put_void()));
                        D3D11_TEXTURE2D_DESC desc{};
                        texture->GetDesc(&desc);
                        bool changed = true;
                        if (box.right <= desc.Width &&
                            box.bottom <= desc.Height &&
                            UsableWallpaperFrameLocked(
                                texture.get(), box, &desc,
                                pacing.adaptive ? &engineSamples : nullptr,
                                &changed)) {
                            bool fresh = changed || !g_engine.hasFrame ||
                                         !g_desktopTexture ||
                                         background.refresh || !g_regionValid;
                            pacing.consumed(retry ? submittedMicros : micros,
                                            fresh);
                            if (!fresh)
                                engineWatch.frame(now);
                            if (fresh && !g_desktopTexture) {
                                D3D11_TEXTURE2D_DESC cacheDesc{};
                                g_regionTexture->GetDesc(&cacheDesc);
                                g_d3dDevice->CreateTexture2D(
                                    &cacheDesc, nullptr,
                                    g_desktopTexture.put());
                            }
                            if (fresh && g_desktopTexture) {
                                lastEngineMotion = now;
                                g_d3dContext->CopySubresourceRegion(
                                    g_desktopTexture.get(), 0, 0, 0, 0,
                                    texture.get(), 0, &box);
                                g_patchBitmap = nullptr;
                                g_candidateReady = false;
                                if (compactPool)
                                    g_candidate = nullptr;
                                g_engine.hasFrame = true;
                                background.refresh = false;
                                engineWatch.frame(now);
                                if (g_wallpaperActive) {
                                    if (!directView)
                                        g_d3dContext->CopyResource(
                                            g_regionTexture.get(),
                                            g_desktopTexture.get());
                                    SetSourceLocked(
                                        g_engine.renderer == g_engine.target
                                            ? ReflectionSource::Renderer
                                            : ReflectionSource::Host);
                                    g_regionValid = true;
                                    DrawLocked();
                                } else {
                                    int fps = g_layout.maxFps;
                                    nextBlendFrame =
                                        now + 1000 / (fps ? fps : 60);
                                    BackgroundChangedLocked();
                                }
                            }
                        }
                    }
                }
            }
            if (retryProbe && !retry) {
                deferredAt = GetTickCount64();
                submittedMicros = micros;
                deferred = std::move(frame);
            } else {
                retryProbe = false;
                frame.Close();
            }
        } catch (...) {
            CloseEngine();
            g_engine.nextProbe = GetTickCount64() + 5000;
        }
    }

    void StopCapture() {
        CloseEngine();
        StopMonitor(true);
    }

    void StopMonitor(bool detach) {
        requestedScreen = 0;
        capture::GraphicsCaptureSession session{nullptr};
        capture::Direct3D11CaptureFramePool framePool{nullptr};
        winrt::event_token token{};
        {
            std::lock_guard lock(g_mutex);
            g_capturing = false;
            if (detach)
                g_captureMonitor = nullptr;
            session = std::move(g_captureSession);
            framePool = std::move(g_framePool);
            token = g_frameArrivedToken;
            g_captureSession = nullptr;
            g_framePool = nullptr;
            g_captureItem = nullptr;
        }

        // Closed outside the lock: a frame callback may be waiting on it.
        try {
            if (framePool) {
                framePool.FrameArrived(token);
            }
            if (session) {
                session.Close();
            }
            if (framePool) {
                framePool.Close();
            }
        } catch (...) {
        }
    }

    // ---------------------------------------------------------------------------
    // Window thread.

    bool ComputeLayout(HWND taskbar, Settings const& settings, Layout& layout) {
        RECT windowRect;
        if (!GetWindowRect(taskbar, &windowRect)) {
            return false;
        }
        HMONITOR monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
        MONITORINFO monitorInfo{sizeof(monitorInfo)};
        if (!GetMonitorInfoW(monitor, &monitorInfo)) {
            return false;
        }

        UINT dpi = GetDpiForWindow(taskbar);
        if (!dpi) {
            dpi = 96;
        }
        auto scale = [dpi](int value) { return MulDiv(value, dpi, 96); };

        layout.monitor = monitorInfo.rcMonitor;
        layout.glass = {windowRect.left + scale(settings.marginLeft),
                        windowRect.top + scale(settings.marginTop),
                        windowRect.right - scale(settings.marginRight),
                        windowRect.bottom - scale(settings.marginBottom)};
        RECT nativeVisible;
        if (!IntersectRect(&nativeVisible, &windowRect, &layout.monitor) ||
            nativeVisible.bottom - nativeVisible.top < 8 ||
            nativeVisible.right - nativeVisible.left < 8)
            return false;
        int availableW = layout.glass.right - layout.glass.left;
        int availableH = layout.glass.bottom - layout.glass.top;
        if (availableW < 8 || availableH < 8)
            return false;
        int monitorW = layout.monitor.right - layout.monitor.left;
        int monitorH = layout.monitor.bottom - layout.monitor.top;
        int width =
            std::clamp(settings.widthPx > 0
                           ? scale(settings.widthPx)
                           : MulDiv(availableW, settings.widthPercent, 100),
                       8, monitorW);
        int height = std::clamp(
            (settings.heightPx > 0 ? scale(settings.heightPx) : availableH) +
                scale(settings.extraHeight),
            8, monitorH);
        int left = layout.glass.left + (availableW - width) / 2 +
                   scale(settings.horizontalOffset);
        int top = layout.glass.top + (availableH - height) / 2 +
                  scale(settings.verticalOffset);
        if (EqualRect(&nativeVisible, &windowRect)) {
            left = std::clamp(left, static_cast<int>(layout.monitor.left),
                              static_cast<int>(layout.monitor.right) - width);
            top = std::clamp(top, static_cast<int>(layout.monitor.top),
                             static_cast<int>(layout.monitor.bottom) - height);
        }
        // Keep the main lens centered whenever the right island fits.
        if (settings.trayEnabled && monitorW >= 120) {
            int gap = std::clamp(scale(settings.trayGap), 2, monitorW / 8);
            int tw = std::clamp(scale(settings.trayWidth), 24, monitorW / 3);
            int th = settings.trayHeight
                         ? std::clamp(scale(settings.trayHeight), 8, monitorH)
                         : height;
            layout.player =
                NowPlaying::plan(settings, dpi, monitorW * 43 / 100);
            auto mp = layout.player;
            if (mp.mode >= 0) {
                tw = std::max(tw, mp.width + mp.reserve + scale(14));
                th = std::min(monitorH, std::max(th, mp.height + scale(12)));
            }
            int tr = layout.monitor.right -
                     std::min(scale(settings.trayRight), monitorW / 6);
            int tx = tr - tw;
            int ty = std::clamp(
                static_cast<int>(windowRect.top) +
                    (static_cast<int>(windowRect.bottom - windowRect.top) -
                     th) /
                        2 +
                    scale(settings.trayY),
                static_cast<int>(layout.monitor.top),
                static_cast<int>(layout.monitor.bottom) - th);
            int limit = tx - gap;
            int start = static_cast<int>(layout.monitor.left);
            int center = left + width / 2;
            if (center > start + 4 &&
                center <= limit - std::max(8, width / 5)) {
                width = std::min(width, 2 * (limit - center));
                left = center - width / 2;
            }
            width = std::min(width, limit - start);
            left = std::clamp(left, start, limit - width);
            layout.tray = {tx, ty, tr, ty + th};
            layout.trayRadius =
                std::clamp(scale(settings.trayRadius), 0, std::min(tw, th) / 2);
            if (mp.mode > 0)
                layout.trayRadius = std::min(layout.trayRadius, scale(34));
        }
        layout.dock = {left, top, left + width, top + height};
        if (!settings.dockOn) {
            if (layout.Count() != 2)
                return false;
            layout.dock = layout.tray;
            layout.tray = {};
        }
        layout.glass = layout.dock;
        if (layout.Count() == 2)
            UnionRect(&layout.glass, &layout.dock, &layout.tray);

        // An auto-hidden taskbar slides off the screen; nothing to draw then.
        RECT visible;
        if (!IntersectRect(&visible, &layout.glass, &layout.monitor) ||
            visible.bottom - visible.top < 8 ||
            visible.right - visible.left < 8) {
            return false;
        }

        layout.radius = std::clamp(scale(settings.cornerRadius), 0,
                                   std::min(width, height) / 2);
        if (!settings.dockOn)
            layout.radius = layout.trayRadius;
        layout.bezel = std::max(1, scale(settings.bezelWidth));
        layout.refraction = scale(settings.refraction);
        layout.windowBlur = float(scale(settings.windowBlur));
        layout.blur = static_cast<float>(scale(settings.blur));
        layout.rim = settings.rimHighlight / 100.0f;
        layout.tintArgb = settings.tintArgb;
        layout.lensCurve = settings.lensCurve;
        layout.edgeDirection = settings.edgeDirection;
        layout.refractionX = settings.refractionX;
        layout.refractionY = settings.refractionY;
        layout.dispersion = settings.dispersion;
        layout.saturation = settings.saturation;
        layout.rimWidth = scale(settings.rimWidth);
        layout.specular = settings.specular;
        layout.lightAngle = settings.lightAngle;
        layout.lightFocus = settings.lightFocus;
        layout.highlightWidth = std::max(1, scale(settings.highlightWidth));
        layout.secondaryLight = settings.secondaryLight;
        layout.innerShade = settings.innerShade;
        layout.shadeWidth = std::max(1, scale(settings.shadeWidth));
        layout.maxFps = settings.maxFps;

        // Both optical passes need padding for their largest blur kernel.
        int pad =
            static_cast<int>(std::ceil(
                std::max(layout.blur, layout.windowBlur) * 3.0f)) +
            static_cast<int>(std::ceil(std::abs(layout.refraction) *
                                       (1.0 + layout.dispersion / 100.0))) +
            2;
        RECT padded = layout.glass;
        InflateRect(&padded, pad, pad);
        if (!IntersectRect(&layout.region, &padded, &layout.monitor))
            return false;
        // Separate logical lens coordinates from the physical capture
        // rectangle. Never feed the visible overlay or the taskbar back into
        // the renderer.
        int end = std::min(windowRect.top, layout.glass.top) -
                  scale(settings.sourceGap);
        int room = end - layout.monitor.top;
        if (room < layout.glass.bottom - layout.glass.top)
            return false;
        layout.region.bottom =
            std::min(layout.region.bottom, layout.glass.bottom + scale(6));
        layout.region.top =
            std::max(layout.region.top, layout.region.bottom - room);
        layout.source = layout.region;
        OffsetRect(&layout.source, 0, end - layout.source.bottom);
        return true;
    }

    // True if the glass sits under the taskbar with nothing visible in between
    // that could cover it.
    bool IsGlassBelowTaskbar(HWND taskbar, RECT const& glass) {
        if (IsTopmost(taskbar) != IsTopmost(g_hwnd)) {
            return false;
        }
        for (HWND hwnd = GetWindow(taskbar, GW_HWNDNEXT); hwnd;
             hwnd = GetWindow(hwnd, GW_HWNDNEXT)) {
            if (hwnd == g_hwnd) {
                return true;
            }
            if (!IsWindowVisible(hwnd) ||
                GetWindow(hwnd, GW_OWNER) == taskbar) {
                continue;
            }
            RECT rect;
            RECT intersection;
            if (GetWindowRect(hwnd, &rect) &&
                IntersectRect(&intersection, &rect, &glass)) {
                return false;
            }
        }
        // Not found below the taskbar at all: the glass is above it.
        return false;
    }

    void PlaceGlassBelowTaskbar(HWND taskbar, RECT const& glass) {
        constexpr UINT kFlags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;

        // Inserting after the taskbar does not reliably carry a window across
        // the topmost boundary, so the band is switched explicitly first. The
        // glass is hidden meanwhile: HWND_TOPMOST briefly puts it over the
        // taskbar.
        bool taskbarTopmost = IsTopmost(taskbar);
        if (taskbarTopmost != IsTopmost(g_hwnd)) {
            ShowWindow(g_hwnd, SW_HIDE);
            SetWindowPos(g_hwnd, taskbarTopmost ? HWND_TOPMOST : HWND_NOTOPMOST,
                         0, 0, 0, 0, kFlags | SWP_NOMOVE | SWP_NOSIZE);
        }

        SetWindowPos(g_hwnd, taskbar, glass.left, glass.top,
                     glass.right - glass.left, glass.bottom - glass.top,
                     kFlags);
        if (!IsWindowVisible(g_hwnd)) {
            ShowWindow(g_hwnd, SW_SHOWNA);
        }
    }

    bool Covered(HWND bar, const SceneState& scene, const Layout& layout) {
        // Use the first visible app over the sampling strip on this display.
        // A maximized window normally ends at rcWork, above the taskbar.
        auto app = scene.firstApp;
        RECT bounds{};
        if (!app || !VisibleBounds(app, bar, bounds) ||
            !CoversArea(bounds, layout.monitor, 2))
            return false;
        wchar_t cls[96]{};
        GetClassNameW(app, cls, ARRAYSIZE(cls));
        if (!wcscmp(cls, L"Windows.UI.Core.CoreWindow") ||
            !wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland"))
            return false;
        if (!IsTopmost(bar) || IsTopmost(app))
            return true;
        // An ordinary maximized window on an auto-hide desktop may fill
        // rcWork. Keep the glass available when the taskbar is revealed.
        return scene.work.bottom < layout.monitor.bottom - 2 &&
               GetForegroundWindow() == app;
    }

    void PauseDisplay() {
        if (paused) {
            if (compactPool && pausedAt &&
                GetTickCount64() - pausedAt >= 5000) {
                std::lock_guard lock(g_mutex);
                ReleaseDevicesLocked();
                pausedAt = 0;
            }
            return;
        }
        pausedAt = GetTickCount64();
        paused = true;
        if (!secondary)
            NowPlaying::hide();
        ShowWindow(g_hwnd, SW_HIDE);
        KillTimer(g_hwnd, kDrawTimerId);
        SetTimer(g_hwnd, kTimerId, 120, nullptr);
        StopCapture();
        std::lock_guard lock(g_mutex);
        g_drawPending = false;
        g_layoutValid = g_regionValid = false;
        g_cleanDesktop = g_candidateReady = false;
        engineWatch = {};
        screenWatch = {};
        Wh_Log(L"Glass paused on covered or hidden display");
    }

    void Tick() {
        if (g_stop) {
            if (!secondary)
                DestroyWindow(g_hwnd);
            return;
        }

        Settings settings = GetSettings(secondary != nullptr);
        ReportUsage(settings.performanceLog);
        if (!secondary)
            updateOverlays();
        HWND taskbar = secondary ? secondary : FindTaskbarInThisProcess();
        if (secondary && settings.multiMonitor &&
            GetTickCount64() >= nextBoundsCheck) {
            nextBoundsCheck = GetTickCount64() + 500;
            RECT r{};
            UINT dpi = GetDpiForWindow(secondary);
            if (GetWindowRect(secondary, &r) &&
                (dpi != secondaryDpi || !EqualRect(&r, &secondaryBounds))) {
                secondaryBounds = r;
                secondaryDpi = dpi;
                IslandShell::treePending = true;
            }
        }
        if (secondary && (!settings.multiMonitor || !settings.glassOn)) {
            PauseDisplay();
            return;
        }
        if (!secondary)
            if (settings.hideRightSide || settings.multiMonitor ||
                settings.clearNativeBar ||
                settings.clearButtons || settings.roundPreviews ||
                settings.trayInset || settings.clockTime ||
                settings.clockDate || settings.clockBold ||
                settings.musicEnabled || IslandShell::dirty)
                IslandShell::poll(taskbar);

        if (captureHeld() && IsWindowVisible(g_hwnd) && !g_needRestart) {
            if (!secondary && !settings.musicEnabled)
                NowPlaying::hide();
            return;
        }
        if (g_needRestart.exchange(false)) {
            StopCapture();
            std::lock_guard lock(g_mutex);
            ReleaseDevicesLocked();
        }

        Layout layout;
        HMONITOR monitor = nullptr;
        bool show = taskbar && IsWindowVisible(taskbar) &&
                    ComputeLayout(taskbar, settings, layout);
        if (show) {
            monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
        }

        if (!show) {
            if (!secondary && shellOpen && taskbar &&
                IsWindowVisible(taskbar) && NowPlaying::mini.shown)
                return;
            if (settings.adaptiveRendering || paused) {
                PauseDisplay();
                return;
            }
            if (!secondary)
                NowPlaying::hide();
            CloseEngine();
            if (IsWindowVisible(g_hwnd)) {
                ShowWindow(g_hwnd, SW_HIDE);
            }
            std::lock_guard lock(g_mutex);
            g_layoutValid = false;
            g_visibleSince = 0;
            g_cleanDesktop = false;
            g_candidateReady = false;
            return;
        }

        SceneState scene =
            ReadScene(layout, taskbar, monitor, settings.windowReach);
        if (settings.adaptiveRendering && settings.pauseFullscreen &&
            Covered(taskbar, scene, layout)) {
            PauseDisplay();
            return;
        }
        if (paused) {
            paused = false;
            slowDrawTimer = false;
            SetTimer(g_hwnd, kTimerId, kTimerIntervalMs, nullptr);
            SetTimer(g_hwnd, kDrawTimerId, 10, nullptr);
            Wh_Log(L"Glass resumed");
        }
        bool compact = settings.adaptiveRendering && settings.lowVram;
        bool eco = settings.adaptiveRendering && settings.videoEconomy;
        bool strip = settings.adaptiveRendering && settings.stripOnly;
        int fps = eco ? std::min(settings.wallpaperFps, 20)
                      : settings.wallpaperFps;
        bool policyChanged =
            pacing.configure(settings.adaptiveRendering, settings.maxFps, fps);
        if (compact != compactPool || eco != videoEconomy ||
            strip != stripsOnly) {
            policyChanged = true;
            poolFallback = false;
        }
        compactPool = compact;
        videoEconomy = eco;
        stripsOnly = strip;
        if (!secondary)
            NowPlaying::tick(taskbar, layout, settings);
        bool restartCapture;
        bool sameDisplay;
        {
            std::lock_guard lock(g_mutex);
            if (!CreateDevicesLocked()) {
                ReleaseDevicesLocked();
                return;
            }
            if (policyChanged || g_captureMonitor != monitor) {
                constexpr UINT64 budget = 16ull * 1024 * 1024;
                g_d2dDevice->SetMaximumTextureMemory(
                    compactPool ? std::min(originalD2DBudget, budget)
                                : originalD2DBudget);
            }
            sameDisplay = g_captureMonitor == monitor && g_regionTexture &&
                          EqualRect(&g_layout.monitor, &layout.monitor);
            restartCapture = policyChanged || !sameDisplay;
        }
        if (restartCapture) {
            StopCapture();
        }

        const bool maximized = WantsWallpaper(scene, monitor);
        const bool proximity = settings.windowReach >= 0;
        const bool useWallpaper = UseWallpaper(settings, maximized) ||
                                  (proximity && scene.strips.empty());
        // Near an island, Screen still needs fresh wallpaper below its mask.
        const bool track = useWallpaper ||
                           (proximity && settings.reflectionSoftness > 0);
        if (restartCapture) {
            background = {};
            desktopSamples.count = engineSamples.count = 0;
            nextBlendFrame = 0;
            stripSignature = nextStrip = lastStripChange = 0;
            pacing.keepScreen(GetTickCount64());
        }
        if ((!track || stripsOnly) && (g_engine.pool || g_engine.nextProbe))
            CloseEngine();
        VisiblePixels fallback;
        bool needFallback = false;
        bool allowFull = false;
        const ULONGLONG now = GetTickCount64();
        const bool forced = background.forced && now >= background.forced;
        if (forced) {
            background.forced = 0;
            background.refresh = true;
            CloseEngine();
            engineWatch = {};
        }
        const bool check = track && now >= background.next;
        bool replace = background.refresh;
        const bool liveContact = !scene.strips.empty();
        bool confirmed = false;
        if (liveContact) {
            background.pending = false;
            background.verify = false;
            background.misses = 0;
        }
        if (check || forced)
            background.next = now + 800;
        {
            std::lock_guard lock(g_mutex);
            const bool noImage = !g_desktopTexture || restartCapture ||
                                 !EqualRect(&g_layout.source, &layout.source) ||
                                 !EqualRect(&g_layout.monitor, &layout.monitor);
            needFallback =
                (proximity || useWallpaper ||
                 settings.wallpaperWhenMaximized) &&
                ((noImage && (now >= g_nextFallback ||
                              useWallpaper != g_wallpaperActive)) ||
                 check || forced);
            if (stripsOnly) {
                needFallback = track && (forced || now >= nextStrip ||
                                         useWallpaper != g_wallpaperActive ||
                                         !EqualRect(&g_layout.source,
                                                    &layout.source));
                if (needFallback) {
                    bool idle = lastStripChange &&
                                now - lastStripChange >= 1200;
                    nextStrip = now + (idle ? 400 : 100);
                }
            }
            if (!noImage && !stripsOnly)
                g_visibleSince = 0;
            if (needFallback) {
                g_nextFallback =
                    now + (pacing.adaptive && g_patchBitmap && !scene.clean
                               ? 800
                               : 180);
                // Tool windows and inactive shell surfaces can be reported as
                // maximized. Desktop hit tests independently confirm
                // visibility.
                HWND focused = GetForegroundWindow();
                bool onDesktop =
                    focused && (focused == GetShellWindow() ||
                                ShellHost(GetAncestor(focused, GA_ROOT), true));
                allowFull = stripsOnly
                                ? scene.clean && !maximized
                                : (noImage || forced) &&
                                      (onDesktop ||
                                       (!maximized && !scene.firstApp));
                if (!allowFull)
                    g_visibleSince = 0;
            }
        }
        if (needFallback) {
            // Window hit testing can involve other threads. Do it without
            // holding the rendering lock, then recheck before committing
            // pixels.
            if (allowFull && ExposedArea(layout.source, taskbar, false)) {
                if (!g_visibleSince)
                    g_visibleSince = now;
                allowFull = forced || now - g_visibleSince >= 300;
            } else {
                g_visibleSince = 0;
                allowFull = false;
            }
            if (!CollectVisibleBackground(layout, taskbar, allowFull,
                                          track, fallback))
                fallback = VisiblePixels{};
            if (captureHeld())
                fallback = {};
            if (stripsOnly)
                replace = true;
            if (fallback.w && !fallback.complete && (check || forced) &&
                !liveContact) {
                confirmed = background.changed(fallback);
                if (background.pending)
                    background.next = now + 300;
                background.reference = fallback;
                background.sampled = now;
                background.verify = !stripsOnly;
                if (confirmed) {
                    Wh_Log(L"Wallpaper check: visible background changed");
                    background.refresh = true;
                    replace = true;
                    if (!g_engine.pool)
                        g_engine.nextProbe = 0;
                }
            }
        }
        bool moved;
        bool recreateFramePool = false;
        bool reopenMonitor = false;
        bool startedMonitor = false;
        bool cached;
        {
            std::lock_guard lock(g_mutex);
            cached = g_desktopTexture && g_layoutValid &&
                     EqualRect(&g_layout.source, &layout.source);
        }
        bool direct = g_engine.hasFrame && !background.rejected;
        bool needScreen = pacing.needScreen(
            now, useWallpaper, direct, scene.clean && !maximized, cached,
            background.refresh || forced);
        if (stripsOnly)
            needScreen = !useWallpaper;
        if (!needScreen && g_framePool) {
            StopMonitor(false);
            if (compactPool) {
                std::lock_guard lock(g_mutex);
                g_candidate = nullptr;
                g_candidateReady = false;
                // The monitor session has been idle through the grace period.
                // Drop its window masks before trimming the Direct2D cache.
                for (auto& shape : g_shapes) {
                    shape.mask = nullptr;
                    shape.coverage = nullptr;
                    shape.anyCoverage = false;
                    shape.revision = 0;
                }
                g_checkRow = nullptr;
                g_d2dDevice->ClearResources(1000);
            }
            Wh_Log(L"Idle monitor capture released");
        }
        {
            std::lock_guard lock(g_mutex);
            bool fast = pacing.adaptive && settings.singlePass &&
                        layout.blur == 0 && layout.refraction != 0;
            if (fast != fastGlass) {
                fastGlass = fast;
                g_shapeResourcesValid = false;
                g_drawPending = g_regionValid;
#if __has_include(<d3dcompiler.h>)
                if (!fast)
                    shader = GlassShader{};
#endif
            }
            directView = pacing.adaptive;
            g_captureMonitor = monitor;
            if (needScreen && !g_capturing &&
                (restartCapture || now - lastScreenStart >= 750)) {
                lastScreenStart = now;
                if (StartCaptureLocked(monitor)) {
                    startedMonitor = true;
                    screenWatch = {};
                    invalidSince = 0;
                    retriedPool = false;
                } else if (!useWallpaper) {
                    return;
                }
            }

            if (!g_capturing && !useWallpaper)
                return;
            HWND focus = GetForegroundWindow();
            if (focus != previousFocus) {
                previousFocus = focus;
                engineWatch.armed = true;
                screenWatch.armed = true;
                if (!g_engine.pool)
                    g_engine.nextProbe = 0;
            }
            bool sourceChanged = useWallpaper != g_wallpaperActive;
            g_wallpaperActive = useWallpaper;
            if (!proximity || useWallpaper)
                scene.strips.clear();
            int softness = MulDiv(settings.reflectionSoftness,
                                  GetDpiForWindow(taskbar), 96);
            if (g_softness != softness || g_reach != scene.reach ||
                !std::equal(scene.strips.begin(), scene.strips.end(),
                            g_liveStrips.begin(), g_liveStrips.end(),
                            [](const RECT& a, const RECT& b) {
                                return !!EqualRect(&a, &b);
                            })) {
                g_liveStrips.swap(scene.strips);
                screenWatch.armed = true;
                g_softness = softness;
                g_reach = scene.reach;
                ++g_revision;
                if (!useWallpaper)
                    motion.request(now);
                if (!useWallpaper && !sourceChanged && g_regionValid)
                    g_drawPending = true;
            }
            if (useWallpaper)
                motion.since = 0;
            else if (sourceChanged || startedMonitor)
                motion.request(now);
            const bool isClean = !stripsOnly &&
                                 (proximity || settings.wallpaperOnly ||
                                  settings.wallpaperWhenMaximized) &&
                                 scene.clean && !maximized &&
                                 (!g_engine.hasFrame || background.rejected);
            if (isClean != g_cleanDesktop) {
                if (isClean && !g_cleanDesktop && !g_capturing)
                    pacing.keepScreen(now);
                g_cleanDesktop = isClean;
                g_candidateReady = false;
                g_cleanSince = GetTickCount64();
                g_cleanRefreshRequested = false;
            }
            moved = !g_layoutValid || !(g_layout == layout);
            bool regionMoved = false;
            if (moved) {
                regionMoved = !g_regionTexture ||
                              !EqualRect(&g_layout.monitor, &layout.monitor) ||
                              !EqualRect(&g_layout.region, &layout.region) ||
                              !EqualRect(&g_layout.source, &layout.source);
                g_layout = layout;
                g_layoutValid = true;
                g_shapeResourcesValid = false;
                if (!EnsureSwapChainLocked(
                        layout.glass.right - layout.glass.left,
                        layout.glass.bottom - layout.glass.top) ||
                    !EnsureRegionLocked(
                        layout.region.right - layout.region.left,
                        layout.region.bottom - layout.region.top)) {
                    g_layoutValid = false;
                    return;
                }

                if (regionMoved)
                    g_regionValid = false;
            }
            if (regionMoved || (restartCapture && !sameDisplay)) {
                ResetDesktopLocked();
                g_engine.hasFrame = false;
            } else if (restartCapture) {
                g_candidateReady = false;
                g_regionValid = false;
                g_engine.hasFrame = false;
            }
            if (sourceChanged) {
                g_regionValid = false;
                g_drawPending = false;
                g_nextFallback = 0;
            }
            ULONGLONG stamp = 0;
            if (stripsOnly && fallback.w) {
                stamp = StripSignature(fallback);
                if (stamp == stripSignature && !regionMoved &&
                    (g_desktopTexture || g_patchBitmap) && !forced)
                    fallback.w = 0;
            }
            bool stale = background.rejected || !g_engine.hasFrame ||
                         now - engineWatch.last > 700;
            // A quiet engine is normal on a still image. Keeping the
            // complete texture also keeps both islands in the same space.
            bool allowed = BackgroundProbe::allowSample(
                !!g_desktopTexture, fallback.complete, forced, confirmed,
                liveContact, stripsOnly || !!g_engine.pool);
            if (fallback.w && stale && allowed &&
                (!pacing.adaptive || !g_patchBitmap || replace ||
                 fallback.complete || !g_regionValid)) {
                bool installed =
                    InstallVisibleBackgroundLocked(fallback, replace);
                if (installed) {
                    if (stripsOnly) {
                        stripSignature = stamp;
                        lastStripChange = now;
                    }
                    background.refresh = false;
                    BackgroundChangedLocked();
                }
            }
            if (g_cleanDesktop && g_candidateReady &&
                GetTickCount64() - g_candidateTime >= 40) {
                g_candidateReady = false;
                D3D11_BOX strip{0,
                                0,
                                0,
                                static_cast<UINT>(g_regionWidth),
                                static_cast<UINT>(g_regionHeight),
                                1};
                bool changed = true;
                if ((!g_engine.hasFrame || background.rejected) &&
                    UsableWallpaperFrameLocked(
                        g_candidate.get(), strip, nullptr,
                        pacing.adaptive ? &desktopSamples : nullptr,
                        &changed) &&
                    (changed || !g_desktopTexture || background.refresh ||
                     g_lastDesktopCopy < g_cleanSince)) {
                    pacing.keepScreen(now);
                    std::swap(g_desktopTexture, g_candidate);
                    g_patchBitmap = nullptr;
                    g_lastDesktopCopy = GetTickCount64();
                    background.refresh = false;
                    if (g_wallpaperActive)
                        g_regionValid = false;
                }
            }
            if (g_cleanDesktop && !g_cleanRefreshRequested &&
                GetTickCount64() - g_cleanSince >= 300) {
                g_cleanRefreshRequested = true;
                if (!g_candidateReady && g_lastDesktopCopy < g_cleanSince &&
                    !restartCapture && g_framePool)
                    recreateFramePool = true;
            }

            if (g_wallpaperActive && !g_regionValid) {
                PaintWallpaperLocked();
            } else if (!g_wallpaperActive && !g_regionValid &&
                       (moved || sourceChanged) && !restartCapture &&
                       !startedMonitor && g_framePool) {
                recreateFramePool = true;
            } else if (moved && g_regionValid) {
                DrawLocked();
            }
            if (useWallpaper || g_regionValid || restartCapture ||
                sourceChanged || regionMoved) {
                invalidSince = 0;
                retriedPool = false;
            }
            if (!useWallpaper && g_framePool && !restartCapture) {
                const auto tick = GetTickCount64();
                if (!g_regionValid && !invalidSince)
                    invalidSince = tick;
                bool missing = invalidSince && tick - invalidSince >= 1800;
                if (motion.expired(tick)) {
                    Wh_Log(L"Window moved without a usable frame, retrying capture");
                    poolFallback = true;
                    recreateFramePool = false;
                    reopenMonitor = true;
                } else if (!recreateFramePool &&
                    (missing ? tick >= screenWatch.retryAfter
                             : (g_regionValid && screenWatch.recover(tick)))) {
                    if (missing && retriedPool) {
                        poolFallback = true;
                        Wh_Log(L"Screen pool still empty, reopening session");
                        reopenMonitor = true;
                    } else {
                        recreateFramePool = true;
                        retriedPool = missing;
                        Wh_Log(L"Refreshing stalled screen capture pool");
                    }
                    screenWatch.retryAfter = tick + 4000;
                }
            }
        }

        if (track && !stripsOnly)
            ManageEngine(layout);

        // A static wallpaper needs occasional checks, not a 10 ms render
        // timer. Keep the fast timer for live windows and pending draws.
        bool idle = pacing.adaptive && useWallpaper && !g_framePool &&
                    !g_drawPending.load() &&
                    (!g_engine.pool ||
                     (now > lastEngineMotion &&
                      now - lastEngineMotion > 1200));
        if (idle != slowDrawTimer &&
            SetTimer(g_hwnd, kDrawTimerId, idle ? 80 : 10, nullptr))
            slowDrawTimer = idle;

        if (recreateFramePool) {
            // The copied pixels belong to the old position. Recreating the pool
            // makes the capture deliver a full fresh frame even if nothing on
            // screen is changing. Done outside the lock: a frame callback may
            // be waiting on it. Only this thread ever replaces the pool.
            try {
                auto size = g_captureItem.Size();
                g_framePool.Recreate(
                    g_captureDevice,
                    directx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                    PoolSize(), size);
                requestedScreen = PoolBytes(size.Width, size.Height, PoolSize());
            } catch (...) {
                reopenMonitor = true;
            }
        }
        // Recover a stalled monitor independently. A device reset would
        // erase the only clean wallpaper while a window covers the strip.
        if (reopenMonitor) {
            StopMonitor(false);
            lastScreenStart = 0;
            pacing.keepScreen(now);
        }

        if (moved || !IsWindowVisible(g_hwnd) ||
            !IsGlassBelowTaskbar(taskbar, layout.glass)) {
            PlaceGlassBelowTaskbar(taskbar, layout.glass);
        }
    }

    LRESULT process(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
            case WM_NCHITTEST:
                return HTTRANSPARENT;

            case WM_TIMER:
                try {
                    if (wParam == kTimerId) {
                        Tick();
                    } else if (wParam == kDrawTimerId) {
                        if (!paused) {
                            PollEngine();
                            FlushPendingDraw();
                        }
                    }
                } catch (...) {
                    Wh_Log(L"Glass timer failed; scheduling renderer reset");
                    g_needRestart = true;
                }
                return 0;

            case WM_SETTINGCHANGE:
                if (wParam == SPI_SETDESKWALLPAPER) {
                    // Windows can broadcast before the transition finishes.
                    // Defer capture work to Tick, outside the broadcast.
                    background.forced = GetTickCount64() + 850;
                }
                return DefWindowProcW(hwnd, message, wParam, lParam);

            case WM_DISPLAYCHANGE:
                IslandShell::treePending = true;
                g_needRestart = true;
                return 0;

            case WM_DESTROY:
                if (!secondary)
                    PostQuitMessage(0);
                return 0;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    void shutdown() {
        StopCapture();
        if (g_hwnd && IsWindow(g_hwnd))
            DestroyWindow(g_hwnd);
        g_hwnd = nullptr;
        std::lock_guard lock(g_mutex);
        ReleaseDevicesLocked();
    }
};
LRESULT CALLBACK WndProc(HWND w, UINT msg, WPARAM a, LPARAM b) {
    auto r = reinterpret_cast<Renderer*>(GetWindowLongPtrW(w, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        r = static_cast<Renderer*>(
            reinterpret_cast<CREATESTRUCTW*>(b)->lpCreateParams);
        SetWindowLongPtrW(w, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(r));
    }
    return r ? r->process(w, msg, a, b) : DefWindowProcW(w, msg, a, b);
}
using Screen = std::shared_ptr<Renderer>;
Screen createScreen(HINSTANCE instance, HWND bar) {
    auto r = std::make_shared<Renderer>();
    r->secondary = bar;
    r->g_hwnd =
        CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                            WS_EX_TRANSPARENT | WS_EX_NOREDIRECTIONBITMAP,
                        kWindowClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                        nullptr, instance, r.get());
    if (!r->g_hwnd)
        return {};
    SetTimer(r->g_hwnd, kTimerId, kTimerIntervalMs, nullptr);
    SetTimer(r->g_hwnd, Renderer::kDrawTimerId, 10, nullptr);
    return r;
}
void syncScreens(HINSTANCE instance, std::vector<Screen>& extras) {
    std::vector<HWND> bars;
    auto extra = GetSettings(true);
    if (extra.multiMonitor && extra.glassOn) {
        HWND bar = nullptr;
        while ((bar = FindWindowExW(nullptr, bar, L"Shell_SecondaryTrayWnd",
                                    nullptr))) {
            DWORD pid = 0;
            GetWindowThreadProcessId(bar, &pid);
            if (pid == GetCurrentProcessId())
                bars.push_back(bar);
        }
    }
    for (auto it = extras.begin(); it != extras.end();) {
        if (std::find(bars.begin(), bars.end(), (*it)->secondary) ==
            bars.end()) {
            (*it)->shutdown();
            it = extras.erase(it);
        } else
            ++it;
    }
    for (auto bar : bars) {
        if (std::any_of(extras.begin(), extras.end(),
                        [bar](auto& r) { return r->secondary == bar; }))
            continue;
        if (auto screen = createScreen(instance, bar))
            extras.push_back(screen);
    }
}

// Monitor captures get a yellow border unless the process has asked for
// borderless capture access.
void RequestBorderlessCapture() {
    try {
        auto operation = capture::GraphicsCaptureAccess::RequestAccessAsync(
            capture::GraphicsCaptureAccessKind::Borderless);
        if (operation.wait_for(std::chrono::seconds(5)) ==
            winrt::Windows::Foundation::AsyncStatus::Completed) {
            auto status = operation.GetResults();
            Wh_Log(L"borderless capture access status=%d",
                   static_cast<int>(status));
        } else {
            operation.Cancel();
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"borderless capture access failed hr=0x%08X",
               static_cast<unsigned>(error.code().value));
    } catch (...) {
    }
}

void ThreadMain() {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }

    RequestBorderlessCapture();

    // Windows gives every window an owned IME helper window. It keeps its own
    // topmost state, and once that disagrees with the glass window the pair
    // can no longer be reordered and the glass gets stuck under other windows.
    ImmDisableIME(GetCurrentThreadId());

    HINSTANCE instance = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WndProc), &instance);

    WNDCLASSEXW windowClass{sizeof(windowClass)};
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kWindowClass;
    RegisterClassExW(&windowClass);

    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    std::vector<Screen> extras;
    if (auto primary = createScreen(instance, nullptr)) {
        NowPlaying::init(instance);
        ULONGLONG due = 0;
        MSG message{};
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            if (!g_stop && GetTickCount64() >= due) {
                due = GetTickCount64() + 700;
                syncScreens(instance, extras);
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        for (auto& screen : extras)
            screen->shutdown();
        extras.clear();
        primary->shutdown();
        while (g_callbacksInFlight.load())
            Sleep(1);
        NowPlaying::stop(instance);
    }
    IslandShell::shutdown();
    UnregisterClassW(kWindowClass, instance);

    try {
        winrt::uninit_apartment();
    } catch (...) {
    }
}

BOOL Wh_ModInit() {
    LoadSettings();
    try {
        g_thread.emplace(ThreadMain);
    } catch (...) {
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    IslandShell::dirty = true;
}

void Wh_ModUninit() {
    g_stop = true;
    if (g_thread && g_thread->joinable())
        g_thread->join();
    g_thread.reset();
}
