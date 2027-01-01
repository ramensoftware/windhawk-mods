// ==WindhawkMod==
// @id              liquid-deck
// @name            Liquid Deck
// @description     A Windows 11 top bar with glass controls, notifications and media playback.
// @version         1.17.0
// @author          lightshock
// @github          https://github.com/yellowsz13
// @donateUrl       https://ko-fi.com/lightshock
// @license         GPL-3.0
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -lshell32 -lshlwapi -ldwmapi -ld2d1 -ld3d11 -ldxgi -ldwrite -lwindowscodecs -lgdi32 -luser32 -lversion -lshcore -lpowrprof -lwlanapi -ldxva2 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Deck

**Before enabling Liquid Deck**, disable other top bars, including Mac OS 27 Finder Bar, Top Bar for Windows and macOS 26 Tahoe Menu Bar. They use the same screen edge and can overlap or reserve extra space.

Open the top bar to control audio, brightness and playback or view notifications, photos and the calendar. The grid button changes layouts. The arrows switch between glass and blur.

Choose **Edit Controls** and drag a shortcut onto another, or select two in sequence. Click the dots or right-click a shortcut to replace it with a Windows settings shortcut or a local .exe, remove it, or restore its original action. Use **+** to fill a vacant slot. App paths are saved locally. Apps only launch when you click the shortcut outside edit mode.

Choose **Wide** or **Square** for the Deck player or a Classic player with artwork inside the panel. In Deck, drag the player and vertical sliders independently. Other tiles move to make room. In Classic, drag the wide player or a slider to swap rows, or drop the square player on an adjacent shortcut to switch sides.

While editing, use the move buttons on Notifications and Calendar to swap columns and change the order of Calendar and Photos. Each layout saves its own arrangement.

**Done** saves this layout locally. **Cancel** or Esc discards the changes. **Reset** restores the default arrangement for this layout, then **Done** saves it.

![Liquid Deck layout](https://raw.githubusercontent.com/yellowsz13/liquid-deck/main/preview-deck1.png)
![Classic layout](https://raw.githubusercontent.com/yellowsz13/liquid-deck/main/preview-classic.png)
![Top bar and mixer](https://raw.githubusercontent.com/yellowsz13/liquid-deck/main/preview-bar.png)

Live glass uses Windows Graphics Capture. If session exclusions are unavailable, the glass keeps the opening image. The optional theme switch changes both Windows and app colors until you change them again.

## Credits

Modified by [lightshock](https://github.com/yellowsz13) on December 27, 2026. GPL-3.0.

- Based on **macOS 26 Tahoe Menu Bar** by [Badalemo](https://github.com/Badalemo).
- Tray mirroring from **Mac OS 27 Finder Bar** by Thiago Silva.
- Glass and blur from **MacOS Style Dock** by Zach Vaughn, with PaintCode curves.
- Additional optics from Liquid Islands, [Taskbar Liquid Glass](https://github.com/AlexVishnevsky/taskbar-liquid-glass) by AlexVishnevsky and Island Media Controls.
- Technical references from DevBehindYou (LiquidLens), ybouane (liquidglass) and TomLo-FStack (win-liquid-glass).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- deckDepth: 45
  $name: "Glass depth (1 to 100 DIP)"
- deckPower: 45
  $name: "Glass refraction intensity (0 to 100)"
- liquidBlur: 0
  $name: "Blur inside Liquid (0 to 16 DIP)"
  $description: "Zero disables the extra blur. Use the arrows in the panel to switch temporarily to blur."
- liquidBlack: 12
  $name: "Black overlay opacity in Liquid (0 to 85%)"
  $description: "Set to zero to remove extra darkening."

- glassRefraction: lens
  $name: "Refraction shape"
  $options:
  - lens: "Lens"
  - reflection: "Reflection"
  - stretch: "Stretch"
- centerGlass: 100
  $name: "Center glass (0 to 100%)"
  $description: "How strongly the curved reflection fills each control. Zero restores the clear center."
- secondaryGlass: false
  $name: "Secondary glass rim"
  $description: "Bend the outer strip of each control and notification away from the center. Enable segmented controls for separate rims."
- rimDispersion: false
  $name: "Colored rim refraction"
  $description: "Split colors along the secondary glass rim, especially around corners."
- secondaryWidth: 5
  $name: "Secondary edge width (1 to 24 DIP)"
  $description: "The second curve stays within the outer band. Raise edge depth for more room."
- edgeContrast: 200
  $name: "Edge contrast (100 to 250%)"
  $description: "100 is neutral. Higher values emphasize the secondary curve and separate the rim from the center."
- glassSaturation: 200
  $name: "Refracted color saturation (0 to 300%)"
- specular: 81
  $name: "Reflection strength (0 to 100%)"
- secondaryEdge: 100
  $name: "Secondary edge refraction (0 to 100%)"
  $description: "Adds a narrow second curve to the live glass. Zero keeps only the main bend."
- colorActive: true
  $name: "Colored active buttons"
  $description: "Use colored glass and white icons for active buttons in the Deck grid. Turn off for white buttons with colored icons."
- lightAngle: 315
  $name: "Light angle (0 to 360 degrees)"
- tileFps: 60
  $name: "Glass frame rate limit (5 to 120 FPS)"
  $description: "Target for moving backgrounds. Updates slow down automatically on still backgrounds."
- blurRadius: 16
  $name: "Blur radius (0 to 40 DIP)"
  $description: "Additional blur over the Windows backdrop."
- blurContrast: 32
  $name: "Blur contrast (-100 to 100)"
  $description: "Zero preserves the original contrast."
- blurSaturation: 145
  $name: "Blur saturation (0 to 200%)"
  $description: "100 preserves the original colors."
- leftBoard: true
  $name: "Show left panel"
  $description: "Open notifications, a calendar and photos together with the control panel."
- showPhotos: true
  $name: "Show photos and wallpapers"
  $description: "Hide the photo cards without losing saved pictures."
- showCalendar: true
  $name: "Show calendar on the left panel"
  $description: "The clock calendar stays available."
- showAlertText: true
  $name: "Show notification text"
  $description: "Previews are visible in screenshots and recordings. Turn off to show only the source."
- photoCount: 20
  $name: "Photo tiles (1 to 20)"
  $description: "Select multiple local photos from an empty slot. Right-click to replace a picture or Ctrl+right-click to clear it."
- photoShape1: extraPortrait
  $name: "Photo 1 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape2: extraPortrait
  $name: "Photo 2 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape3: extraPortrait
  $name: "Photo 3 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape4: extraPortrait
  $name: "Photo 4 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape5: extraPortrait
  $name: "Photo 5 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape6: extraPortrait
  $name: "Photo 6 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape7: extraPortrait
  $name: "Photo 7 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape8: extraPortrait
  $name: "Photo 8 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape9: extraPortrait
  $name: "Photo 9 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape10: extraPortrait
  $name: "Photo 10 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape11: extraPortrait
  $name: "Photo 11 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape12: extraPortrait
  $name: "Photo 12 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape13: extraPortrait
  $name: "Photo 13 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape14: extraPortrait
  $name: "Photo 14 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape15: extraPortrait
  $name: "Photo 15 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape16: extraPortrait
  $name: "Photo 16 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape17: extraPortrait
  $name: "Photo 17 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape18: extraPortrait
  $name: "Photo 18 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape19: extraPortrait
  $name: "Photo 19 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- photoShape20: extraPortrait
  $name: "Photo 20 shape"
  $options:
  - extraPortrait: "Extra large portrait"
  - extra: "Extra large square"
  - large: "Large square"
  - square: "Square"
  - portrait: "Portrait"
  - wide: "Landscape"
- popupRadius: 32
  $name: "Tray and calendar corner radius (10 to 54 DIP)"
- topBackground: fade
  $name: "Top bar background"
  $options:
  - fade: "Soft gradient"
  - pill: "Pill behind icons"
  - none: "None"
- topShade: 35
  $name: "Top bar background intensity (0 to 95%)"
  $description: "The gradient fades down from the top and covers the left menus too."
- barPosition: center
  $name: "Status icon position"
  $options:
  - right: "Right"
  - center: "Center with the panel"
- hideLeftMenus: true
  $name: "Hide menus and shortcuts on the left"
- controlDarkness: 5
  $name: "Control shading (%)"
  $description: "Applies to panel controls. Range from 0 to 80."
- iconSaturation: 220
  $name: "Icon saturation and contrast (0 to 300%)"
  $description: "100 is neutral. The default is 220."
- embeddedMixer: true
  $name: "Built-in app volume mixer"
  $description: "Reset sets all apps to 100% without changing master volume or mute states. Refresh reloads the list."
- changeWindowsTheme: false
  $name: "Allow the panel to switch Windows light and dark modes"
  $description: "Changes both apps and system until you change them again, even after uninstall. When off, the tile opens Windows Colors settings."
- centerPlayer: true
  $name: "Center the player between vertical controls"
  $description: "Liquid Deck only. Disable to restore the corner card. The row follows Center or Bottom placement. Right uses the center row."
- showBrightness: true
  $name: "Show brightness control"
  $description: "Replaces the music column in Liquid Deck and adds a slider in Classic. Requires DDC/CI."
- openAtTop: true
  $name: "Open at the top edge"
  $description: "Move to the top of the primary screen. Disabled while dragging or when the bar is hidden."
- edgeHeight: 2
  $name: "Top activation strip (1 to 10 DIP)"
- closeBelow: true
  $name: "Close below the panel"
  $description: "Move past the lower edge to dismiss either layout. Dragging a control delays dismissal."
- passClicks: true
  $name: "Let clicks through the dimmed background"
  $description: "An outside click also acts on the window underneath. Turn this off to dismiss without clicking through the shade."
- dimScreen: false
  $name: "Dim the screen behind the panel"
  $description: "Applies to the panel monitor in both layouts."
- dimOpacity: 60
  $name: "Screen dimming (0 to 85%)"
- centerAnimations: true
  $name: "Animate the panel, controls and taps"
- animationMs: 280
  $name: "Opening duration (150 to 550 ms)"
  $description: "Closing is faster than opening."
- panelStyle: classic
  $name: "Panel layout"
  $options:
  - classic: "Classic"
  - vertical: "Liquid Deck"
- sliderPosition: bottom
  $name: "Vertical control position"
  $options:
  - center: "Center"
  - bottom: "Bottom"
  - right: "Right"
- verticalWidth: 100
  $name: "Vertical control width (75 to 100%)"
- verticalSize: 68
  $name: "Grid button size (62 to 96)"
- volumeButton: mixer
  $name: "Top bar sound button action"
  $options:
  - mixer: "Built-in or Windows mixer"
  - classic: "Classic mixer (SndVol)"
  - menu: "Legacy volume menu"
- segmented: true
  $name: "Apply the effect only to controls"
  $description: "Turn off to fill the entire Classic panel."
- horizontalMedia: true
  $name: "Show player with artwork in Classic"
- musicPlace: corner
  $name: "Classic player position"
  $options:
  - wideBottom: "Horizontal card at the bottom with large artwork"
  - corner: "Rounded square in the corner"
  - side: "Floating on the left"
  - top: "Above controls"
  - bottom: "Below controls"
- controlShape: rounded
  $name: "Classic control shape"
  $options:
  - rounded: "Round shortcuts and rounded cards"
  - square: "Soft squares"
- musicWidth: 286
  $name: "Floating player width (DIP)"
- mediaRadius: 36
  $name: "Player corner radius (DIP)"
- panelX: 0
  $name: "Horizontal panel offset (DIP)"
- panelY: 6
  $name: "Gap between bar and panel (DIP)"
- iconSize: 22
  $name: "Control icon size (12 to 30 DIP)"
- sliderHeight: 6
  $name: "Slider thickness (DIP)"
- statusGap: 4
  $name: "Status icon spacing (DIP)"
- statusInset: 80
  $name: "Right icon inset (DIP)"
  $description: "Moves right-aligned icons toward the center."
- tileRadius: 27
  $name: "Classic card roundness (4 to 40)"
- panelWidth: 360
  $name: "Panel width (DIP)"
- mediaHeight: 124
  $name: "Horizontal player height (96 to 200 DIP)"
- tileGap: 11
  $name: "Control spacing (DIP)"
- finderBarHeight: 28
  $name: "Bar height (22 to 40 DIP)"
  $description: "Sets the height of the top bar."
- appearance: auto
  $name: "Menu theme"
  $description: "Follow Windows or use a fixed menu theme."
  $options:
  - auto: "Automatic"
  - dark: "Dark"
  - light: "Light"
- finderBarDesktopName: "File Explorer"
  $name: "File Explorer label"
  $description: "Shown when File Explorer or the desktop has focus."
- finderBarReserveSpace: true
  $name: "Reserve space at the top"
  $description: "Keep maximized windows below the bar."
- finderBarShowSeconds: false
  $name: "Show seconds"
  $description: "Include seconds in the bar clock."
- finderBarShow24h: false
  $name: "24-hour clock"
  $description: "Use 24-hour time."
- finderBarShowBatteryPct: true
  $name: "Show battery percentage"
  $description: "Display the remaining charge on laptops."
- finderBarShowTray: true
  $name: "Show Windows tray icons"
  $description: "Open the notification area from the top bar."
*/
// ==/WindhawkModSettings==

// MIT License
//
// Copyright (c) 2026 AlexVishnevsky
//
// Copyright (c) 2026 Ashutosh Sharma (DevBehindYou)
//
// Optical model reference: ybouane/liquidglass (MIT)
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windhawk_utils.h>

#include <windows.h>
#include <inspectable.h>
#include <appmodel.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1_3.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dispatcherqueue.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <dxgi1_2.h>
#include <endpointvolume.h>
#include <highlevelmonitorconfigurationapi.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <sstream>
#include <locale>
#include <netlistmgr.h>
#include <ole2.h>
#include <physicalmonitorenumerationapi.h>
#include <powrprof.h>
#include <propkey.h>
#include <propsys.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <wlanapi.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <limits>
#include <cstdio>
#include <cwctype>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#if __has_include(<winrt/Windows.Media.Control.h>) && __has_include(<winrt/Windows.Storage.Streams.h>)
#define ISLANDS_MEDIA
#if __has_include(<winrt/Windows.Devices.Radios.h>)
#include <winrt/Windows.Devices.Radios.h>
#define DECK_RADIO_STATUS
#endif
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#endif
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>
#if __has_include(<winrt/Windows.UI.Notifications.Management.h>) && __has_include(<winrt/Windows.ApplicationModel.h>)
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#define DECK_ALERTS
#endif

namespace wuc = winrt::Windows::UI::Composition;
namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;

constexpr DWORD kDwmUseHostBackdropBrush = 17;
constexpr UINT kSwitchCenter = WM_APP + 108;
constexpr UINT kWmAppSettings = WM_APP + 101;
constexpr UINT kWmAppQuit = WM_APP + 102;
constexpr UINT kWmAppAppBar = WM_APP + 103;
constexpr UINT kWmAppDeferredAction = WM_APP + 105;
constexpr UINT kWmTrackChanged = WM_APP + 107;

constexpr UINT_PTR kTimerFullscreenCheck = 4;
constexpr UINT_PTR kTimerFinderBarStatus = 6;

struct ICompositorDesktopInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND window, BOOL isTopmost, void** target) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD threadId) = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ICompositorDesktopInteropLocal>{
    0x29E691FA,
    0x4567,
    0x4DCA,
    {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};

struct ICompositorInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateCompositionSurfaceForHandle(HANDLE swapChain, void** result) = 0;
    virtual HRESULT __stdcall CreateCompositionSurfaceForSwapChain(::IUnknown* swapChain, void** result) = 0;
    virtual HRESULT __stdcall CreateGraphicsDevice(::IUnknown* renderingDevice, void** result) = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ICompositorInteropLocal>{
    0x25297D5C,
    0x3AD4,
    0x4C9C,
    {0xB5, 0xCF, 0xE3, 0x6A, 0x38, 0x51, 0x23, 0x30}};

struct ICompositionGraphicsDeviceInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall GetRenderingDevice(::IUnknown** value) = 0;
    virtual HRESULT __stdcall SetRenderingDevice(::IUnknown* value) = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ICompositionGraphicsDeviceInteropLocal>{
    0xA116FF71,
    0xF8BF,
    0x4C8A,
    {0x9C, 0x98, 0x70, 0x77, 0x9A, 0x32, 0xA9, 0xC8}};

struct ICompositionDrawingSurfaceInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall BeginDraw(const RECT* updateRect, REFIID iid, void** updateObject, POINT* updateOffset) = 0;
    virtual HRESULT __stdcall EndDraw() = 0;
    virtual HRESULT __stdcall Resize(SIZE sizePixels) = 0;
    virtual HRESULT __stdcall Scroll(const RECT* scrollRect, const RECT* clipRect, int offsetX, int offsetY) = 0;
    virtual HRESULT __stdcall ResumeDraw() = 0;
    virtual HRESULT __stdcall SuspendDraw() = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<ICompositionDrawingSurfaceInteropLocal>{
    0xFD04E6E3,
    0xFE0C,
    0x4C3C,
    {0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE}};

enum DOCK_EFFECT_PROPERTY_MAPPING : int {
    DOCK_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
};

MIDL_INTERFACE("2FC57384-A068-44D7-A331-30982FCF7177")
IDockGraphicsEffectD2D1Interop : public ::IUnknown {
   public:
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID * id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT * index,
                                                              DOCK_EFFECT_PROPERTY_MAPPING * mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT * count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT * count) = 0;
};
__CRT_UUID_DECL(IDockGraphicsEffectD2D1Interop,
                0x2fc57384,
                0xa068,
                0x44d7,
                0xa3,
                0x31,
                0x30,
                0x98,
                0x2f,
                0xcf,
                0x71,
                0x77)

struct IGeometrySource2DInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall GetGeometry(ID2D1Geometry** value) = 0;
    virtual HRESULT __stdcall TryGetGeometryUsingFactory(ID2D1Factory* factory, ID2D1Geometry** value) = 0;
};
template <>
inline constexpr winrt::guid winrt::impl::guid_v<IGeometrySource2DInteropLocal>{
    0x0657AF73,
    0x53FD,
    0x47CF,
    {0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3}};

struct GlassPath
    : winrt::implements<GlassPath, winrt::Windows::Graphics::IGeometrySource2D, IGeometrySource2DInteropLocal> {
    explicit GlassPath(ID2D1Geometry* geometry) {
        m_geometry.copy_from(geometry);
    }
    HRESULT __stdcall GetGeometry(ID2D1Geometry** value) noexcept override {
        if (!value) {
            return E_POINTER;
        }
        m_geometry.copy_to(value);
        return S_OK;
    }
    HRESULT __stdcall TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry** value) noexcept override {
        if (!value) {
            return E_POINTER;
        }
        *value = nullptr;
        return E_NOTIMPL;
    }

   private:
    winrt::com_ptr<ID2D1Geometry> m_geometry;
};

enum class AppearanceMode { Auto = 0, Dark = 1, Light = 2 };
enum class TopBackground { Fade, Pill, None };
enum class GlassRefraction { Lens = 0, Reflection = 1, Stretch = 2 };

enum class MusicPlace { Corner, Left, Top, Bottom, Horizontal };
enum class ControlShape { Rounded, Square };

struct PanelLayout {
    float scale = 1, width = 0, height = 0;
    float bodyLeft = 0;
    bool resizablePlayer = false;
    float contentHeight = 0, rowGap = 0;
    D2D1_RECT_F edit{};
    int row[19]{};
    D2D1_RECT_F music{}, buttons[3]{};
    D2D1_RECT_F actions[6]{}, sliders[2]{}, quick[5]{}, mixer{-1, -1, -1, -1};
    D2D1_RECT_F extra[5]{};
    bool floating = false, corner = false, vertical = false, wide = false;
};

void PositionClassicPlayerKeys(PanelLayout& m, bool artwork) {
    const auto& card = m.music;
    const float s = m.scale, w = card.right - card.left, h = card.bottom - card.top;
    float gap = artwork ? 0.f : m.rowGap;
    float inset = m.corner ? 9 * s : 0.f;
    float x = card.left + inset, step = (w - 2 * gap - 2 * inset) / 3;
    float top = artwork ? card.bottom - 36 * s : card.top;
    float bottom = artwork ? card.bottom - 4 * s : card.bottom;
    if (m.wide) {
        const float art = std::min(h - 20 * s, w * .39f);
        x = card.left + 20 * s + art;
        step = (w - 32 * s - art) / 3;
        float mid = card.top + (h + 8 * s) * .5f, hh = std::min(20 * s, (h - 66 * s) * .5f);
        top = mid - hh;
        bottom = mid + hh;
    }
    for (int i = 0; i < 3; ++i) {
        float left = x + i * (step + gap);
        m.buttons[i] = {left, top, left + step, bottom};
    }
}

struct DockSettings {
    MusicPlace musicPlace = MusicPlace::Corner;
    ControlShape controlShape = ControlShape::Rounded;
    int musicWidth = 286;
    int mediaRadius = 36;
    int panelX = 0;
    int panelY = 6;
    int iconSize = 22;
    int sliderHeight = 6;
    int statusGap = 4;

    bool segmented = true, horizontalMedia = true;
    bool centerBar = true, hideLeftMenus = true;
    bool openAtTop = true, closeBelow = true, passClicks = true;
    int edgeHeight = 2;
    bool dimScreen = false, centerAnimations = true;
    int dimOpacity = 60, animationMs = 280;
    bool changeWindowsTheme = false;
    bool windowsDark = false;
    bool centerPlayer = true;
    bool showBrightness = true, verticalPanel = false;
    int sliderPosition = 1, sliderWidth = 100, liquidBlur = 0, liquidBlack = 12;
    int controlDarkness = 5;
    int verticalCell = 68;
    int volumeButton = 0;  // 0 = mixer, 1 = SndVol, 2 = menu
    int iconSaturation = 220;
    int statusInset = 80;
    TopBackground topBackground = TopBackground::Fade;
    int topShade = 35;
    bool pureBlur = false, embeddedMixer = true;
    int blurRadius = 16, blurContrast = 32, blurSaturation = 145;
    int tileRadius = 27;
    int panelWidth = 360;
    int mediaHeight = 124;
    int tileGap = 11;
    int tileFps = 60;

    AppearanceMode appearance = AppearanceMode::Auto;
    GlassRefraction glassRefraction = GlassRefraction::Lens;
    int glassEdgeDepth = 45, glassEdgeStrength = 45;
    int glassSaturation = 200, specular = 81, centerGlass = 100;
    bool rimDispersion = true;
    bool showPhotos = true;
    bool showCalendar = true;
    bool secondaryGlass = true;
    int edgeContrast = 200;
    int secondaryWidth = 5;
    bool leftBoard = true, showAlertText = true;
    int photoCount = 20, popupRadius = 32;
    int photoShape[20] = {5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5};
    int secondaryEdge = 100;
    bool colorActive = true;
    int lightAngle = 315;
    int finderBarHeight = 28;
    std::wstring finderBarDesktopName = L"File Explorer";
    bool finderBarReserveSpace = true;
    bool finderBarShowSeconds = false;
    bool finderBarShow24h = false;
    bool finderBarShowBatteryPct = true;
    bool finderBarShowTray = true;
};

struct DockWindowState {
    HWND hwnd = nullptr;
    wuc::CompositionBackdropBrush hostBackdrop{nullptr};
    HMONITOR monitor = nullptr;
    RECT monitorRect{};
    float scale = 1.0f;
    bool darkMode = true;
    bool fullscreenHidden = false;
    UINT taskbarCreatedMsg = 0;
};

PanelLayout ArrangeControls(float dpi, float maxWidth, float maxHeight, const DockSettings& settings) {
    PanelLayout out;
    if (settings.verticalPanel) {
        const float c = float(settings.verticalCell);
        const float g = std::max(12.f, float(settings.tileGap));
        constexpr float edge = 10.f;
        const float width = 4 * c + 3 * g + 2 * edge;
        const float content = 6 * c + 5 * g + 2 * edge;
        const float height = content + g + 32;
        const float s = std::min({dpi, maxWidth / width, maxHeight / height});
        out.vertical = true;
        out.contentHeight = content * s;
        out.rowGap = g * s;
        out.edit = {(width * .5f - 78) * s, (content - edge + g) * s, (width * .5f + 78) * s, (height - edge) * s};
        out.scale = s;
        out.width = std::ceil(width * s);
        out.height = std::ceil(height * s);
        auto cell = [=](int col, int row, int cols, int rows) {
            float x = edge + col * (c + g), y = edge + row * (c + g);
            return D2D1_RECT_F{x * s, y * s, (x + cols * c + (cols - 1) * g) * s, (y + rows * c + (rows - 1) * g) * s};
        };
        out.quick[4] = cell(1, 0, 1, 1);
        out.actions[5] = cell(0, 0, 1, 1);  // Focus
        const int row = settings.sliderPosition == 1 ? 4 : 2;
        out.music = settings.centerPlayer ? cell(1, row, 2, 2) : cell(2, 0, 2, 2);
        out.actions[0] = cell(0, 1, 1, 1);  // Wi-Fi
        out.actions[1] = cell(1, 1, 1, 1);  // network
        const int col = settings.sliderPosition == 2 ? 2 : 1;
        for (int i = 0; i < 2; ++i) {
            auto r = cell(settings.centerPlayer ? 3 * i : col + i, row, 1, 2);
            float inset = (r.right - r.left) * (100 - settings.sliderWidth) * .005f;
            r.left += inset;
            r.right -= inset;
            out.sliders[i] = r;
        }
        D2D1_RECT_F* slots[] = {&out.extra[0], &out.actions[2], &out.extra[1],   &out.extra[2],
                                &out.quick[1], &out.extra[3],   &out.actions[3], &out.extra[4],
                                &out.quick[0], &out.actions[4], &out.quick[2],   &out.quick[3]};
        int n = 0;
        for (int y = settings.centerPlayer ? 0 : 2; y < 6; ++y)
            for (int x = 0; x < 4; ++x) {
                if (y < 2 && x < 2)
                    continue;
                if (y >= row && y < row + 2 && (settings.centerPlayer || (x >= col && x < col + 2)))
                    continue;
                *slots[n++] = cell(x, y, 1, 1);
            }
        const float keyW = (out.music.right - out.music.left - 12 * s) / 3;
        for (int i = 0; i < 3; ++i) {
            float x = out.music.left + 6 * s + keyW * i;
            out.buttons[i] = {x, out.music.bottom - 36 * s, x + keyW, out.music.bottom - 4 * s};
        }
        return out;
    }
    const float gap = float(settings.tileGap);
    const float body = float(settings.panelWidth);
    const float player = float(settings.musicWidth);
    const float media = settings.horizontalMedia ? float(settings.mediaHeight) : 48.f;
    constexpr float pad = 10.f;
    const float inner = body - 2 * pad;
    const float unit = (inner - 3 * gap) * .25f;
    const float line = std::clamp(unit * .94f, 54.f, 96.f);
    const float rail = std::clamp(line, 62.f, 74.f);
    const float half = (inner - gap) * .5f;
    out.floating = settings.horizontalMedia && settings.segmented && settings.musicPlace == MusicPlace::Left &&
                   (player + gap + body) * dpi <= maxWidth;
    out.resizablePlayer = settings.horizontalMedia && !out.floating;
    out.corner = settings.horizontalMedia && settings.musicPlace == MusicPlace::Corner;
    out.wide = settings.horizontalMedia && settings.musicPlace == MusicPlace::Horizontal;
    const bool below = settings.musicPlace == MusicPlace::Bottom || out.wide;
    const float left = out.floating ? player + gap : 0.f;
    const float width = body + left;
    const int rails = settings.showBrightness ? 2 : 1;
    // The same area also fits a 96-DIP player and a 52-DIP shortcut row.
    const float first = out.corner ? std::clamp(unit, 74.f, 96.f) : line;
    const float head = out.corner ? 2 * first + gap : first;
    const float controls = head + 3 * (line + gap) + rails * (rail + gap);
    const float content = 2 * pad + controls + (out.corner || out.floating ? 0.f : media + gap);
    const float height = content + gap + 32;
    const float s = std::min({dpi, maxWidth / width, maxHeight / height});
    out.width = std::ceil(width * s);
    out.height = std::ceil(height * s);
    out.bodyLeft = left * s;
    out.contentHeight = content * s;
    out.rowGap = gap * s;
    out.scale = s;
    auto box = [s](float x, float y, float w, float h) { return D2D1_RECT_F{x * s, y * s, (x + w) * s, (y + h) * s}; };
    const float x = left + pad;
    out.edit = box(x + (inner - 156) * .5f, content - pad + gap, 156, 32);
    float y = pad;
    if (!out.corner && !out.floating && !below)
        y += media + gap;
    float mediaY = pad + (below ? controls + gap : 0.f);
    if (out.corner)
        out.music = box(x + half + gap, y, half, head);
    else if (out.floating)
        out.music = box(pad, pad, player - pad, media);
    else
        out.music = box(x, mediaY, inner, media);
    out.actions[0] = box(x, y, half, first);
    out.actions[2] = out.corner ? box(x, y + first + gap, half, first) : box(x + half + gap, y, half, first);
    y += head + gap;
    auto cell = [&](int col) { return box(x + col * (unit + gap), y, unit, line); };
    out.actions[3] = cell(0);
    out.actions[4] = cell(1);
    out.quick[1] = cell(2);
    out.extra[4] = cell(3);
    y += line + gap;
    out.quick[0] = cell(0);
    out.quick[4] = cell(1);
    out.actions[5] = box(x + half + gap, y, half, line);
    y += line + gap;
    out.actions[1] = box(x, y, half, line);
    out.quick[2] = cell(2);
    out.quick[3] = cell(3);
    y += line + gap;
    out.sliders[0] = {-1, -1, -1, -1};
    if (settings.showBrightness) {
        out.sliders[0] = box(x, y, inner, rail);
        y += rail + gap;
    }
    out.sliders[1] = box(x, y, inner, rail);
    PositionClassicPlayerKeys(out, settings.horizontalMedia);
    return out;
}

POINT PanelPosition(const RECT& screen,
                    int rightEdge,
                    float barHeight,
                    float dpi,
                    const PanelLayout& layout,
                    const DockSettings& settings) {
    int xmin = int(screen.left) + 8;
    int ymin = int(std::ceil(screen.top + barHeight)) + 2;
    int xmax = std::max(xmin, int(screen.right - layout.width) - 8);
    int ymax = std::max(ymin, int(screen.bottom - layout.height) - 8);
    int x =
        settings.centerBar ? int((screen.left + screen.right - int(layout.width)) / 2) : rightEdge - int(layout.width);
    x += int(std::lround(settings.panelX * dpi));
    int y = ymin + int(std::lround(settings.panelY * dpi));
    return {std::clamp(x, xmin, xmax), std::clamp(y, ymin, ymax)};
}

// The first twelve IDs are common to both layouts. The four extra tiles only
// exist on the vertical grid. The last three IDs are the player and sliders.
namespace DeckOrder {
constexpr int player = 16, display = 17, sound = 18, count = 19;
constexpr int editButton = 19, cancel = 20, reset = 21, done = 22, resizePlayer = 23;

enum class PlayerShape { Configured, Wide, Square };

struct Order {
    std::array<int, 16> buttons{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    std::array<int, 7> rows{0, 1, 2, 3, 4, 5, 6};
    bool flip = false;
    PlayerShape shape = PlayerShape::Configured;
    std::array<int, 3> cells{-1, -1, -1};
    std::array<std::wstring, 16> links{};
    bool widgetsLeft = false, photosFirst = false;

    std::wstring encode() const {
        std::wstring text = L"1";
        for (int n : buttons)
            text += wchar_t(L'A' + n);
        for (int n : rows)
            text += wchar_t(L'A' + n);
        text += flip ? L'1' : L'0';
        // Keep the original 25-character layout for the default shape.
        if (shape == PlayerShape::Wide)
            text += L'W';
        if (shape == PlayerShape::Square)
            text += L'S';
        if (cells[0] >= 0 || widgetsLeft || photosFirst ||
            std::any_of(links.begin(), links.end(), [](const auto& v) { return !v.empty(); })) {
            text += L'|';
            text += wchar_t(L'0' + widgetsLeft + 2 * photosFirst);
            for (int cell : cells)
                text += wchar_t(L'A' + cell);
            for (const auto& path : links) {
                text += L'|';
                text += path;
            }
        }
        return text;
    }
    static Order decode(std::wstring_view text, bool vertical) {
        Order o;
        auto split = text.find(L'|');
        if (split != std::wstring_view::npos) {
            auto extra = text.substr(split + 1);
            text = text.substr(0, split);
            if (extra.size() < 20 || extra[0] < L'0' || extra[0] > L'3')
                return {};
            o.widgetsLeft = (extra[0] - L'0') & 1;
            o.photosFirst = (extra[0] - L'0') & 2;
            for (int i = 0; i < 3; i++) {
                int n = int(extra[1 + i]) - int(L'A');
                if (n < -1 || n > 23 || (!vertical && n >= 0))
                    return {};
                o.cells[i] = n;
            }
            extra.remove_prefix(4);
            for (auto& value : o.links) {
                if (extra.empty() || extra.front() != L'|')
                    return {};
                extra.remove_prefix(1);
                auto next = extra.find(L'|');
                value = extra.substr(0, next);
                if (value.size() > 1024)
                    return {};
                extra.remove_prefix(value.size());
            }
            if (!extra.empty())
                return {};
        }
        if (text.size() == 26) {
            if (text.back() == L'W')
                o.shape = PlayerShape::Wide;
            else if (text.back() == L'S')
                o.shape = PlayerShape::Square;
            else
                return {};
            text.remove_suffix(1);
        }
        if (text.size() != 25 || text[0] != L'1' || (text[24] != L'1' && text[24] != L'0'))
            return {};
        size_t pos = 1;
        auto read = [&](auto& list, int used) {
            unsigned seen = 0;
            for (int i = 0; i < int(list.size()); ++i) {
                int n = int(text[pos++]) - int(L'A');
                if (n < 0 || n >= int(list.size()) || (seen & (1u << n)))
                    return false;
                if (i < used ? n >= used : n != i)
                    return false;
                seen |= 1u << n;
                list[i] = n;
            }
            return true;
        };
        if (!read(o.buttons, vertical ? 16 : 12) || !read(o.rows, vertical ? 3 : 7))
            return {};
        o.flip = text[24] == L'1';
        return o;
    }
};

D2D1_RECT_F& rect(PanelLayout& m, int id) {
    if (id < 6)
        return m.actions[id];
    if (id < 11)
        return m.quick[id - 6];
    if (id == 11)
        return m.extra[4];
    if (id < 16)
        return m.extra[id - 12];
    if (id == player)
        return m.music;
    return m.sliders[id - display];
}
bool available(const PanelLayout& m, int id) {
    if (id < 0 || id >= count)
        return false;
    if (m.vertical)
        return true;
    if (id >= 12 && id < 16)
        return false;
    if (id == display)
        return m.sliders[0].left >= 0;
    return id != player || !m.floating;
}
void offset(D2D1_RECT_F& r, float x, float y) {
    r.left += x;
    r.right += x;
    r.top += y;
    r.bottom += y;
}

// Reuse the header and player height so switching shape never resizes the
// popup. Rebuild from the original slots before applying the user's row order.
void setPlayerShape(PanelLayout& m, PlayerShape shape) {
    if (!m.resizablePlayer || shape == PlayerShape::Configured)
        return;
    const bool wide = shape == PlayerShape::Wide;
    if (wide ? m.wide : m.corner)
        return;
    auto& first = m.actions[0];
    auto& second = m.actions[2];
    const float s = m.scale, gap = m.rowGap;
    const float x = first.left, y = first.top, right = m.music.right;
    const float half = first.right - x;
    const float playerHeight = m.music.bottom - m.music.top;
    if (m.corner) {
        const float height = std::clamp(playerHeight - gap - 52 * s, 96 * s, 124 * s);
        first.bottom = y + playerHeight - gap - height;
        second = {right - half, y, right, first.bottom};
        m.music = {x, first.bottom + gap, right, y + playerHeight};
    } else if (!wide) {
        const float height = first.bottom - y + gap + playerHeight;
        // Let the artwork grow sideways, keeping room for both shortcut labels.
        const float minLabel = std::min(half, std::max(122 * s, .76f * half));
        const float width = std::clamp(height, half, 2 * half - minLabel);
        first.right = right - width - gap;
        first.bottom = y + (height - gap) * .5f;
        second = {x, first.bottom + gap, first.right, y + height};
        m.music = {right - width, y, right, y + height};
    }
    m.wide = wide;
    m.corner = !wide;
    PositionClassicPlayerKeys(m, true);
}

int gridMask(int cell, int index, bool wide) {
    if (cell < 0 || cell >= 24)
        return 0;
    if (index != 0)
        return cell < 20 ? 17 << cell : 0;
    if (wide)
        return cell % 4 == 0 ? 15 << cell : 0;
    return cell < 20 && cell % 4 != 3 ? 51 << cell : 0;
}

int cellAt(const PanelLayout& m, float x, float y) {
    const float step = (m.contentHeight - 20 * m.scale + m.rowGap) / 6;
    auto index = [&](float p) { return int(std::floor((p - 10 * m.scale + m.rowGap * .5f) / step)); };
    return 4 * std::clamp(index(y), 0, 5) + std::clamp(index(x), 0, 3);
}

// Fix the dropped piece first, then minimize movement of the other two.
void placeGrid(Order& order, PanelLayout& m, int moving, int target, bool wide) {
    int preferred[3];
    for (int i = 0; i < 3; i++) {
        auto r = rect(m, player + i);
        preferred[i] = cellAt(m, r.left + 2 * m.scale, r.top + 2 * m.scale);
    }
    int a = moving - player, b = (a + 1) % 3, c = (a + 2) % 3;
    preferred[a] = target;
    int best = 100000;
    auto cost = [&](int i, int cell) {
        int dx = cell % 4 - preferred[i] % 4, dy = cell / 4 - preferred[i] / 4;
        return dx * dx + dy * dy;
    };
    for (int x = 0; x < 24; x++) {
        int p = gridMask(x, a, wide), primary = cost(a, x) * 100;
        if (!p || primary >= best)
            continue;
        for (int y = 0; y < 24; y++) {
            int q = gridMask(y, b, wide);
            if (!q || (q & p))
                continue;
            for (int z = 0; z < 24; z++) {
                int r = gridMask(z, c, wide);
                if (!r || (r & (p | q)))
                    continue;
                int score = primary + cost(b, y) + cost(c, z);
                if (score >= best)
                    continue;
                best = score;
                order.cells[a] = x;
                order.cells[b] = y;
                order.cells[c] = z;
            }
        }
    }
    order.shape = wide ? PlayerShape::Wide : PlayerShape::Square;
}

void arrangeGrid(PanelLayout& m, const Order& order) {
    if (order.cells[0] < 0)
        return;
    const bool wide = order.shape == PlayerShape::Wide;
    int used = 0;
    for (int i = 0; i < 3; i++) {
        int bits = gridMask(order.cells[i], i, wide);
        if (!bits || (bits & used))
            return;
        used |= bits;
    }
    const float edge = 10 * m.scale, gap = m.rowGap;
    const float step = (m.contentHeight - 2 * edge + gap) / 6;
    auto box = [&](int cell, int w, int h) {
        float x = edge + (cell % 4) * step, y = edge + (cell / 4) * step;
        return D2D1_RECT_F{x, y, x + w * step - gap, y + h * step - gap};
    };
    std::array<int, 16> ids{};
    auto position = [&](int id) {
        auto r = rect(m, id);
        return cellAt(m, r.left, r.top);
    };
    for (int i = 0; i < 16; i++)
        ids[i] = i;
    std::sort(ids.begin(), ids.end(), [&](int a, int b) { return position(a) < position(b); });
    int n = 0;
    for (int i = 0; i < 24; i++)
        if (!(used & (1 << i)))
            rect(m, ids[n++]) = box(i, 1, 1);
    for (int i = 0; i < 2; i++) {
        auto& r = m.sliders[i];
        float inset = (step - gap - (r.right - r.left)) * .5f;
        r = box(order.cells[i + 1], 1, 2);
        r.left += inset;
        r.right -= inset;
    }
    m.wide = wide;
    m.music = box(order.cells[0], wide ? 4 : 2, wide ? 1 : 2);
    auto r = m.music;
    float s = m.scale;
    float x = wide ? r.right - 116 * s : r.left + 6 * s;
    float w = (r.right - x - 6 * s) / 3;
    for (int i = 0; i < 3; i++)
        m.buttons[i] = {x + w * i, wide ? r.top + 5 * s : r.bottom - 36 * s, x + w * (i + 1),
                        r.bottom - (wide ? 19 : 4) * s};
}

PanelLayout apply(const PanelLayout& home, const Order& order) {
    PanelLayout m = home;
    setPlayerShape(m, order.shape);
    // Connectivity, four shortcuts, Focus row, Network row, Display, Sound, player.
    constexpr int band[count] = {0, 3, 0, 1, 1, 2, 2, 1, 3, 3, 2, 1, -1, -1, -1, -1, 6, 4, 5};
    float top[7], bottom[7]{};
    for (float& t : top)
        t = m.height;
    for (int i = 0; i < count; ++i) {
        int row = -1;
        if (available(m, i)) {
            auto r = rect(m, i);
            if (m.vertical)
                row = std::clamp(int((r.top + r.bottom) * 1.5f / m.contentHeight), 0, 2);
            else
                row = (i == player && m.corner) ? 0 : band[i];
            top[row] = std::min(top[row], r.top);
            bottom[row] = std::max(bottom[row], r.bottom);
        }
        m.row[i] = row;
    }
    if (order.flip && m.corner) {
        float left = m.actions[0].left - m.music.left;
        float right = m.music.right - m.actions[0].right;
        for (int i : {0, 2})
            offset(m.actions[i], right, 0);
        offset(m.music, left, 0);
        for (auto& r : m.buttons)
            offset(r, left, 0);
    }
    float shift[7]{};
    float cursor = 10.f * m.scale;
    for (int row : order.rows) {
        if (bottom[row] <= top[row])
            continue;
        shift[row] = cursor - top[row];
        cursor += bottom[row] - top[row] + m.rowGap;
    }
    for (int i = 0; i < count; ++i) {
        if (m.row[i] < 0)
            continue;
        float dy = shift[m.row[i]];
        offset(rect(m, i), 0, dy);
        if (i == player)
            for (auto& r : m.buttons)
                offset(r, 0, dy);
    }
    auto slots = m;
    for (int i = 0; i < (m.vertical ? 16 : 12); ++i) {
        int id = order.buttons[i];
        rect(m, id) = rect(slots, i);
        m.row[id] = slots.row[i];
    }
    if (m.vertical) {
        if (order.flip)
            std::swap(m.sliders[0], m.sliders[1]);
        arrangeGrid(m, order);
    }
    return m;
}

bool exchange(Order& order, const PanelLayout& m, int a, int b) {
    if (a == b || !available(m, a) || !available(m, b))
        return false;
    if (a < player && b < player) {
        auto& v = order.buttons;
        std::iter_swap(std::find(v.begin(), v.end(), a), std::find(v.begin(), v.end(), b));
        return true;
    }
    int from = m.row[a], to = m.row[b];
    if (from < 0 || to < 0)
        return false;
    if (from == to) {
        if ((m.corner && (a == player || b == player)) || (m.vertical && a >= display && b >= display)) {
            order.flip = !order.flip;
            return true;
        }
        return false;
    }
    auto& rows = order.rows;
    std::iter_swap(std::find(rows.begin(), rows.end(), from), std::find(rows.begin(), rows.end(), to));
    return true;
}

struct Editor {
    PanelLayout home;
    Order saved, draft;
    bool active = false, saveError = false, redraw = false;
    int selected = -1, pressed = -1, over = -1;
    float downX = 0, downY = 0, x = 0, y = 0;
    bool dragging = false;

    float tween = 1;
    PanelLayout origin;
    bool modal = false;
    bool advance(float dt) {
        if (tween >= 1.f)
            return false;
        tween = std::min(1.f, tween + dt / 200.f);
        return true;
    }
    PanelLayout frame(PanelLayout target) {
        if (!active)
            return target;
        auto translate = [&](int id, float dx, float dy) {
            offset(rect(target, id), dx, dy);
            if (id == player)
                for (auto& r : target.buttons)
                    offset(r, dx, dy);
        };
        if (tween < 1) {
            const float u = 1 - tween, ease = u * u * (1.18f * u - .18f);
            for (int id = 0; id < count; id++)
                if (available(target, id)) {
                    auto a = rect(origin, id), b = rect(target, id);
                    if (id == player && target.wide != origin.wide)
                        continue;
                    float dx = (a.left + a.right - b.left - b.right) * .5f;
                    float dy = (a.top + a.bottom - b.top - b.bottom) * .5f;
                    float arc = 0;
                    if (id < player) {
                        auto& r = rect(target, id);
                        float dw = (a.right - a.left - b.right + b.left) * .5f * ease;
                        float dh = (a.bottom - a.top - b.bottom + b.top) * .5f * ease;
                        r.left -= dw;
                        r.right += dw;
                        r.top -= dh;
                        r.bottom += dh;
                        b = r;
                        arc = 10.f * target.scale * std::sin(tween * 3.14159265f) /
                              std::max(1.f, std::sqrt(dx * dx + dy * dy));
                    }
                    translate(id, std::clamp(dx * ease - dy * arc, -b.left, std::max(-b.left, target.width - b.right)),
                              std::clamp(dy * ease + dx * arc, -b.top, std::max(-b.top, target.edit.top - b.bottom)));
                }
        }
        if (dragging && available(target, pressed)) {
            auto r = rect(target, pressed);
            float dx = std::clamp(x - downX, -r.left, std::max(-r.left, target.width - r.right));
            float dy = std::clamp(y - downY, -r.top, std::max(-r.top, target.edit.top - r.bottom));
            translate(pressed, dx, dy);
        }
        return target;
    }
    bool canResize() const {
        return home.resizablePlayer || home.vertical;
    }
    int footerCount() const {
        return canResize() ? 4 : 3;
    }
    int footerAction(int i) const {
        if (i == 0)
            return cancel;
        if (i == 1)
            return reset;
        if (i == 2 && canResize())
            return resizePlayer;
        return done;
    }
    const wchar_t* key() const {
        if (home.vertical)
            return L"ControlOrderGrid1";
        if (home.corner)
            return L"ControlOrderCorner1";
        return home.music.top > home.actions[0].top ? L"ControlOrderLower1" : L"ControlOrderUpper1";
    }
    Order defaults() const {
        Order o;
        if (!home.vertical && !home.corner && !home.floating && home.music.top < home.actions[0].top)
            o.rows = {6, 0, 1, 2, 3, 4, 5};
        return o;
    }
    void open(PanelLayout& layout) {
        *this = Editor{};
        home = layout;
        std::vector<wchar_t> value(16512);
        Wh_GetStringValue(key(), value.data(), int(value.size()));
        saved = defaults();
        if (value[0]) {
            auto parsed = Order::decode(value.data(), home.vertical);
            if (parsed.encode() == value.data())
                saved = parsed;
        }
        draft = saved;
        layout = apply(home, draft);
    }
    void clearPointer() {
        pressed = over = -1;
        redraw = false;
        dragging = false;
    }
    void begin() {
        clearPointer();
        selected = -1;
        draft = saved;
        active = true;
        saveError = false;
    }
    void finish(PanelLayout& layout, int action) {
        clearPointer();
        selected = -1;
        saveError = false;
        if (action == resizePlayer && canResize()) {
            if (home.vertical) {
                placeGrid(draft, layout, player, cellAt(layout, layout.music.left, layout.music.top), !layout.wide);
                layout = apply(home, draft);
                return;
            }
            draft.shape = layout.wide ? PlayerShape::Square : PlayerShape::Wide;
            if ((home.corner && draft.shape == PlayerShape::Square) || (home.wide && draft.shape == PlayerShape::Wide))
                draft.shape = PlayerShape::Configured;
            layout = apply(home, draft);
            return;
        }
        if (action == done) {
            if (!Wh_SetStringValue(key(), draft.encode().c_str())) {
                saveError = true;
                return;
            }
            saved = draft;
        }
        draft = action == reset ? defaults() : saved;
        active = action == reset;
        layout = apply(home, draft);
    }
    int hit(PanelLayout& m, float px, float py) const {
        auto r = m.edit;
        if (active) {
            r.left = m.bodyLeft + 10 * m.scale;
            r.right = m.width - 10 * m.scale;
        }
        auto inside = [&](auto box) { return px >= box.left && px <= box.right && py >= box.top && py <= box.bottom; };
        if (inside(r)) {
            if (!active)
                return editButton;
            int n = footerCount();
            return footerAction(std::clamp(int((px - r.left) * n / (r.right - r.left)), 0, n - 1));
        }
        if (active)
            for (int i = 0; i < count; ++i)
                if (available(m, i) && inside(rect(m, i)))
                    return i;
        return -1;
    }
    void press(int id, float px, float py) {
        pressed = over = id;
        downX = x = px;
        downY = y = py;
        dragging = false;
    }
    bool move(PanelLayout& m, float px, float py) {
        int hitId = hit(m, px, py);
        bool changed = hitId != over;
        over = hitId;
        if (pressed >= 0 && pressed < count) {
            float dx = px - downX, dy = py - downY;
            if (dx * dx + dy * dy > 16 * m.scale * m.scale)
                dragging = true;
            x = px;
            y = py;
        }
        return changed || dragging;
    }
    void release(PanelLayout& m, float px, float py) {
        move(m, px, py);
        int from = pressed, to = over;
        bool drag = dragging;
        clearPointer();
        if (m.vertical && drag && from >= player && from < count && px >= 0 && px < m.width && py >= 0 &&
            py < m.contentHeight) {
            const auto src = rect(m, from);
            const float step = (m.contentHeight - 20 * m.scale + m.rowGap) / 6;
            int dest = cellAt(m, src.left + px - downX + .4f * step, src.top + py - downY + .4f * step);
            placeGrid(draft, m, from, dest, m.wide);
            m = apply(home, draft);
            selected = -1;
            saveError = false;
            return;
        }
        if (from < 0 || to < 0 || to >= count)
            return;
        if (!drag && from == to) {
            if (selected < 0 || selected == to) {
                selected = selected == to ? -1 : to;
                return;
            }
            from = selected;
        }
        if (m.vertical && (from >= player || to >= player) && from != to) {
            int piece = from >= player ? from : to;
            auto dest = rect(m, piece == from ? to : from);
            int cell = cellAt(m, dest.left, dest.top);

            placeGrid(draft, m, piece, cell, m.wide);
            m = apply(home, draft);
            selected = -1;
            saveError = false;
        } else if (exchange(draft, m, from, to)) {
            m = apply(home, draft);
            selected = -1;
            saveError = false;
        }
    }
};
Editor editor;
}  // namespace DeckOrder

DockSettings g_settings;
inline bool PanelGlassOnly() {
    return g_settings.segmented || g_settings.verticalPanel;
}
enum class Ico {
    Moon,
    Wifi,
    Bars,
    Airplane,
    Bluetooth,
    Bell,
    Lock,
    Battery,
    Sun,
    Appearance,
    Mirror,
    Camera,
    Mixer,
    Activity,
    Gear,
    Prev,
    Next,
    Play,
    Pause,
    Speaker0,
    Speaker1,
    Speaker2,
    Speaker3,
    SpeakerOff,
    Note,
    AirPlay,
    Reverse,
    Calculator
};

constexpr float kIcoMoon[] = {0,     0,     21,    10,   2.7f,  -3,    0,     10.5f, 2.6f,  10.9f, 3,     10.6f,
                              3.5f,  -3,    0,     7.4f, 10.6f, 13.6f, 17.1f, 20.3f, 15.1f, -3,    0,     21,
                              14.9f, 21.4f, 15.4f, 21,   16.1f, -3,    0,     19.5f, 19.5f, 16.1f, 21.5f, 12.1f,
                              21.5f, -3,    0,     0.7f, 21.5f, -1,    5.2f,  10,    2.7f,  -1};
constexpr float kIcoWifi[] = {0,     0,     10,    1.6f,  8.5f, -3,    0,     7.1f,  3.1f,  16.9f, 3.1f,  22.4f,
                              8.5f,  20.2f, 11,    -3,    0,    15.6f, 6.7f,  8.4f,  6.7f,  3.8f,  11,    0,
                              0,     10,    5.1f,  12.4f, -3,   0,     8.8f,  8.9f,  15.2f, 8.9f,  18.9f, 12.4f,
                              16.6f, 15,    -3,    0,     14,   12.7f, 10,    12.7f, 7.4f,  15,    0,     0,
                              10,    8.8f,  16.5f, -3,    0,    10.5f, 14.9f, 13.5f, 14.9f, 15.2f, 16.5f, 12.5f,
                              19.7f, -3,    0,     12.2f, 20,   11.8f, 20,    11.5f, 19.7f, -1};
constexpr float kIcoBars[] = {
    0,     0,     24,    5.4,   15,    5.71,  15.05, 5.99,  15.19, 6.21,  15.41, 6.35,  15.69, 6.4,   16,    6.4,
    19,    6.35,  19.31, 6.21,  19.59, 5.99,  19.81, 5.71,  19.95, 5.4,   20,    4,     20,    3.69,  19.95, 3.41,
    19.81, 3.19,  19.59, 3.05,  19.31, 3,     19,    3,     16,    3.05,  15.69, 3.19,  15.41, 3.41,  15.19, 3.69,
    15.05, 4,     15,    0,     0,     24,    10.4,  12,    10.71, 12.05, 10.99, 12.19, 11.21, 12.41, 11.35, 12.69,
    11.4,  13,    11.4,  19,    11.35, 19.31, 11.21, 19.59, 10.99, 19.81, 10.71, 19.95, 10.4,  20,    9,     20,
    8.69,  19.95, 8.41,  19.81, 8.19,  19.59, 8.05,  19.31, 8,     19,    8,     13,    8.05,  12.69, 8.19,  12.41,
    8.41,  12.19, 8.69,  12.05, 9,     12,    0,     0,     24,    15.4,  8.5,   15.71, 8.55,  15.99, 8.69,  16.21,
    8.91,  16.35, 9.19,  16.4,  9.5,   16.4,  19,    16.35, 19.31, 16.21, 19.59, 15.99, 19.81, 15.71, 19.95, 15.4,
    20,    14,    20,    13.69, 19.95, 13.41, 19.81, 13.19, 19.59, 13.05, 19.31, 13,    19,    13,    9.5,   13.05,
    9.19,  13.19, 8.91,  13.41, 8.69,  13.69, 8.55,  14,    8.5,   0,     0,     24,    20.4,  4.5,   20.71, 4.55,
    20.99, 4.69,  21.21, 4.91,  21.35, 5.19,  21.4,  5.5,   21.4,  19,    21.35, 19.31, 21.21, 19.59, 20.99, 19.81,
    20.71, 19.95, 20.4,  20,    19,    20,    18.69, 19.95, 18.41, 19.81, 18.19, 19.59, 18.05, 19.31, 18,    19,
    18,    5.5,   18.05, 5.19,  18.19, 4.91,  18.41, 4.69,  18.69, 4.55,  19,    4.5,   -1};
constexpr float kIcoAirplane[] = {
    0,     0,     41,    22.8f, 12,    -3,    0,     22.8f, 10.9f, 21.2f, 10.1f, 19.3f, 10.1f, 15,    10.1f,
    10.2f, 2.8f,  -3,    0,     9.9f,  2.3f,  9.5f,  2.1f,  8.8f,  2.1f,  7.5f,  2.1f,  -3,    0,     7.1f,
    2.1f,  7,     2.4f,  7.2f,  2.9f,  9.7f,  10.1f, 5.5f,  10.5f, 3.3f,  7.8f,  1.6f,  7.8f,  2.6f,  12,
    1.6f,  16.2f, 3.3f,  16.2f, 5.5f,  13.5f, 9.7f,  13.9f, 7.2f,  21.1f, -3,    0,     7,     21.6f, 7.1f,
    21.9f, 7.5f,  21.9f, 8.8f,  21.9f, -3,    0,     9.5f,  21.9f, 9.9f,  21.7f, 10.2f, 21.2f, 15,    13.9f,
    19.3f, 13.9f, -3,    0,     21.2f, 13.9f, 22.8f, 13.1f, 22.8f, 12,    -1};
constexpr float kIcoBluetooth[] = {1,     2.15f, 6,    6.3f,  6.7f, 17.8f, 16.9f, 12,
                                   21.9f, 12,    2.1f, 17.8f, 7.1f, 6.3f,  17.3f, -1};
constexpr float kIcoBell[] = {
    0,     0,     29,    4.7f,  17.8f, -3,    0,     3.3f,  17.8f, 3.2f,  16.8f, 4.1f,  15.8f, -3,    0,     5.4f,  14.2f,
    5.4f,  13,    5.6f,  9.9f,  -3,    0,     5.9f,  6.4f,  7.3f,  4.4f,  10.3f, 3.8f,  -3,    0,     10.4f, 1.5f,  13.6f,
    1.5f,  13.7f, 3.8f,  -3,    0,     16.7f, 4.4f,  18.1f, 6.4f,  18.4f, 9.9f,  -3,    0,     18.6f, 13,    18.6f, 14.2f,
    19.9f, 15.8f, -3,    0,     20.8f, 16.8f, 20.7f, 17.8f, 19.3f, 17.8f, 0,     0,     5,     9.5f,  19.4f, -3,    0,
    9.9f,  22.5f, 14.1f, 22.5f, 14.5f, 19.4f, 1,     1.7f,  2,     3.2f,  3.2f,  20.8f, 20.8f, -1};
constexpr float kIcoLock[] = {
    1,      2.35f,  7,      7.9f,   11.4f,  7.9f,   7.8f,   -3,     0,      7.9f,   1.3f,   16.1f,  1.3f,
    16.1f,  7.8f,   16.1f,  11.4f,  0,      0,      61,     7.6f,   9.6f,   16.4f,  9.6f,   -3,     0,
    18.06f, 9.6f,   19.4f,  10.94f, 19.4f,  12.6f,  19.4f,  18.4f,  -3,     0,      19.4f,  20.06f, 18.06f,
    21.4f,  16.4f,  21.4f,  7.6f,   21.4f,  -3,     0,      5.94f,  21.4f,  4.6f,   20.06f, 4.6f,   18.4f,
    4.6f,   12.6f,  -3,     0,      4.6f,   10.94f, 5.94f,  9.6f,   7.6f,   9.6f,   -2,     0,      13.6f,
    14.5f,  -3,     0,      13.6f,  15.38f, 12.88f, 16.1f,  12,     16.1f,  -3,     0,      11.12f, 16.1f,
    10.4f,  15.38f, 10.4f,  14.5f,  -3,     0,      10.4f,  13.62f, 11.12f, 12.9f,  12,     12.9f,  -3,
    0,      12.88f, 12.9f,  13.6f,  13.62f, 13.6f,  14.5f,  -2,     0,      11.96f, 16.2f,  12.04f, 16.2f,
    -3,     0,      12.43f, 16.2f,  12.74f, 16.51f, 12.74f, 16.9f,  12.74f, 17.85f, -3,     0,      12.74f,
    18.24f, 12.43f, 18.55f, 12.04f, 18.55f, 11.96f, 18.55f, -3,     0,      11.57f, 18.55f, 11.26f, 18.24f,
    11.26f, 17.85f, 11.26f, 16.9f,  -3,     0,      11.26f, 16.51f, 11.57f, 16.2f,  11.96f, 16.2f,  -1};
constexpr float kIcoBattery[] = {
    1,     1.7f,   21,    4.9f,  6.5f,   17.3f,  6.5f,   -3,     0,      19.07f, 6.5f,   20.5f,  7.93f,  20.5f,
    9.7f,  20.5f,  14.3f, -3,    0,      20.5f,  16.07f, 19.07f, 17.5f,  17.3f,  17.5f,  4.9f,   17.5f,  -3,
    0,     3.13f,  17.5f, 1.7f,  16.07f, 1.7f,   14.3f,  1.7f,   9.7f,   -3,     0,      1.7f,   7.93f,  3.13f,
    6.5f,  4.9f,   6.5f,  0,     0,      21,     5.16f,  8.55f,  12.34f, 8.55f,  -3,     0,      13.09f, 8.55f,
    13.7f, 9.16f,  13.7f, 9.91f, 13.7f,  14.09f, -3,     0,      13.7f,  14.84f, 13.09f, 15.45f, 12.34f, 15.45f,
    5.16f, 15.45f, -3,    0,     4.41f,  15.45f, 3.8f,   14.84f, 3.8f,   14.09f, 3.8f,   9.91f,  -3,     0,
    3.8f,  9.16f,  4.41f, 8.55f, 5.16f,  8.55f,  1,      1.65f,  2,      22.5f,  10.5f,  22.5f,  13.5f,  -1};
constexpr float kIcoSun[] = {2, 5.12f,  1,      12,     12,     1, 2.12f, 2, 19.65f, 12,     22.22f, 12,     1, 2.12f,
                             2, 17.41f, 17.41f, 19.23f, 19.23f, 1, 2.12f, 2, 12,     19.65f, 12,     22.22f, 1, 2.12f,
                             2, 6.59f,  17.41f, 4.77f,  19.23f, 1, 2.12f, 2, 4.35f,  12,     1.78f,  12,     1, 2.12f,
                             2, 6.59f,  6.59f,  4.77f,  4.77f,  1, 2.12f, 2, 12,     4.35f,  12,     1.78f,  1, 2.12f,
                             2, 17.41f, 6.59f,  19.23f, 4.77f,  -1};
constexpr float kIcoAppearance[] = {
    0,      0,     35,   21.6f, 12,   -3,    0,     21.6f,  17.3f, 17.3f,  21.6f, 12,    21.6f, -3,    0,
    6.7f,   21.6f, 2.4f, 17.3f, 2.4f, 12,    -3,    0,      2.4f,  6.7f,   6.7f,  2.4f,  12,    2.4f,  -3,
    0,      17.3f, 2.4f, 21.6f, 6.7f, 21.6f, 12,    -2,     0,     19.5f,  12,    -3,    0,     19.5f, 16.14f,
    16.14f, 19.5f, 12,   19.5f, -3,   0,     7.86f, 19.5f,  4.5f,  16.14f, 4.5f,  12,    -3,    0,     4.5f,
    7.86f,  7.86f, 4.5f, 12,    4.5f, -3,    0,     16.14f, 4.5f,  19.5f,  7.86f, 19.5f, 12,    0,     0,
    5,      12,    5.7f, -3,    0,    20.4f, 5.7f,  20.4f,  18.3f, 12,     18.3f, -1};
constexpr float kIcoMirror[] = {1,     1.8,   8,     8,     15.5,  5,     15.5, 3.5,  14,   3.5,   5,     5,     3.5,
                                15,    3.5,   16.5,  5,     16.5,  7.5,   1,    1.8,  25,   18.6,  8.5,   19.34, 8.62,
                                20.01, 8.96,  20.54, 9.49,  20.88, 10.16, 21,   10.9, 21,   18.1,  20.88, 18.84, 20.54,
                                19.51, 20.01, 20.04, 19.34, 20.38, 18.6,  20.5, 10.4, 20.5, 9.66,  20.38, 8.99,  20.04,
                                8.46,  19.51, 8.12,  18.84, 8,     18.1,  8,    10.9, 8.12, 10.16, 8.46,  9.49,  8.99,
                                8.96,  9.66,  8.62,  10.4,  8.5,   18.6,  8.5,  -1};
constexpr float kIcoCamera[] = {
    0,      0,      66,     2,      9.3f,  -3,     0,      2,      7.5f,   3.1f,   6.4f,   5,      6.4f,   6.4f,   6.4f,
    -3,     0,      7.9f,   6.4f,   7.3f,  3.7f,   9.8f,   3.7f,   14.2f,  3.7f,   -3,     0,      16.7f,  3.7f,   16.1f,
    6.4f,   17.6f,  6.4f,   19,     6.4f,  -3,     0,      20.9f,  6.4f,   22,     7.5f,   22,     9.3f,   22,     17.5f,
    -3,     0,      22,     19.3f,  20.8f, 20.4f,  19,     20.4f,  5,      20.4f,  -3,     0,      3.2f,   20.4f,  2,
    19.3f,  2,      17.5f,  -2,     0,     16.65f, 13,     -3,     0,      16.65f, 15.57f, 14.57f, 17.65f, 12,     17.65f,
    -3,     0,      9.43f,  17.65f, 7.35f, 15.57f, 7.35f,  13,     -3,     0,      7.35f,  10.43f, 9.43f,  8.35f,  12,
    8.35f,  -3,     0,      14.57f, 8.35f, 16.65f, 10.43f, 16.65f, 13,     -2,     0,      19.94f, 9.3f,   -3,     0,
    19.94f, 9.87f,  19.47f, 10.34f, 18.9f, 10.34f, -3,     0,      18.33f, 10.34f, 17.86f, 9.87f,  17.86f, 9.3f,   -3,
    0,      17.86f, 8.73f,  18.33f, 8.26f, 18.9f,  8.26f,  -3,     0,      19.47f, 8.26f,  19.94f, 8.73f,  19.94f, 9.3f,
    2,      3.1f,   1,      12,     13,    -1};
constexpr float kIcoMixer[] = {1,  1.8, 2, 3,   6, 21, 6, 1, 1.8, 2, 3, 12, 21, 12,  1, 1.8, 2,  3, 18,
                               21, 18,  2, 2.7, 1, 15, 6, 2, 2.7, 1, 8, 12, 2,  2.7, 1, 13,  18, -1};
constexpr float kIcoActivity[] = {1,      1.9f,   21,     7.9f,  2.65f,  16.1f, 2.65f, -3,    0,      19,    2.65f,
                                  21.35f, 5,      21.35f, 7.9f,  21.35f, 16.1f, -3,    0,     21.35f, 19,    19,
                                  21.35f, 16.1f,  21.35f, 7.9f,  21.35f, -3,    0,     5,     21.35f, 2.65f, 19,
                                  2.65f,  16.1f,  2.65f,  7.9f,  -3,     0,     2.65f, 5,     5,      2.65f, 7.9f,
                                  2.65f,  1,      1.95f,  6,     5.2f,   12.8f, 8.3f,  12.8f, 10.2f,  7,     13.55f,
                                  17,     15.45f, 11.5f,  18.8f, 11.5f,  -1};
constexpr float kIcoGear[] = {
    0,      0,      68,     19.32f, 9.62f,  19.88f, 10.61f, 22.09f, 10.94f, 22.09f, 13.06f, 19.88f, 13.39f, 19.32f,
    14.38f, 19.19f, 15.51f, 20.79f, 17.07f, 19.54f, 18.79f, 17.56f, 17.75f, 16.53f, 18.23f, 15.76f, 19.06f, 16.13f,
    21.27f, 14.11f, 21.93f, 13.11f, 19.92f, 12,     19.7f,  10.89f, 19.92f, 9.89f,  21.93f, 7.87f,  21.27f, 8.24f,
    19.06f, 7.47f,  18.23f, 6.44f,  17.75f, 4.46f,  18.79f, 3.21f,  17.07f, 4.81f,  15.51f, 4.68f,  14.38f, 4.12f,
    13.39f, 1.91f,  13.06f, 1.91f,  10.94f, 4.12f,  10.61f, 4.68f,  9.62f,  4.81f,  8.49f,  3.21f,  6.92f,  4.46f,
    5.21f,  6.44f,  6.25f,  7.47f,  5.77f,  8.24f,  4.94f,  7.87f,  2.73f,  9.89f,  2.07f,  10.89f, 4.08f,  12,
    4.3f,   13.11f, 4.08f,  14.11f, 2.07f,  16.13f, 2.73f,  15.76f, 4.94f,  16.53f, 5.77f,  17.56f, 6.25f,  19.54f,
    5.21f,  20.79f, 6.92f,  19.19f, 8.49f,  -2,     0,      17.36f, 12,     -3,     0,      17.36f, 14.96f, 14.96f,
    17.36f, 12,     17.36f, -3,     0,      9.04f,  17.36f, 6.64f,  14.96f, 6.64f,  12,     -3,     0,      6.64f,
    9.04f,  9.04f,  6.64f,  12,     6.64f,  -3,     0,      14.96f, 6.64f,  17.36f, 9.04f,  17.36f, 12,     0,
    0,      35,     15.92f, 12,     -3,     0,      15.92f, 14.17f, 14.17f, 15.92f, 12,     15.92f, -3,     0,
    9.83f,  15.92f, 8.08f,  14.17f, 8.08f,  12,     -3,     0,      8.08f,  9.83f,  9.83f,  8.08f,  12,     8.08f,
    -3,     0,      14.17f, 8.08f,  15.92f, 9.83f,  15.92f, 12,     -2,     0,      14.3f,  12,     -3,     0,
    14.3f,  13.27f, 13.27f, 14.3f,  12,     14.3f,  -3,     0,      10.73f, 14.3f,  9.7f,   13.27f, 9.7f,   12,
    -3,     0,      9.7f,   10.73f, 10.73f, 9.7f,   12,     9.7f,   -3,     0,      13.27f, 9.7f,   14.3f,  10.73f,
    14.3f,  12,     -1};
constexpr float kIcoPrev[] = {
    0,     0,     15,    22.1f, 6.8f,  -3,    0,     22.1f, 5.4f,  21.3f, 5.1f,  20.2f, 5.9f,  12.4f, 11,    -3,    0,
    11.4f, 11.6f, 11.4f, 12.4f, 12.4f, 13,    20.2f, 18.1f, -3,    0,     21.3f, 18.9f, 22.1f, 18.6f, 22.1f, 17.2f, 0,
    0,     15,    12.2f, 6.8f,  -3,    0,     12.2f, 5.4f,  11.4f, 5.1f,  10.3f, 5.9f,  2.5f,  11,    -3,    0,     1.5f,
    11.6f, 1.5f,  12.4f, 2.5f,  13,    10.3f, 18.1f, -3,    0,     11.4f, 18.9f, 12.2f, 18.6f, 12.2f, 17.2f, -1};
constexpr float kIcoNext[] = {
    0,     0,     15,    1.9f,  6.8f,  -3,    0,     1.9f,  5.4f,  2.7f,  5.1f,  3.8f,  5.9f,  11.6f, 11,    -3,    0,
    12.6f, 11.6f, 12.6f, 12.4f, 11.6f, 13,    3.8f,  18.1f, -3,    0,     2.7f,  18.9f, 1.9f,  18.6f, 1.9f,  17.2f, 0,
    0,     15,    11.8f, 6.8f,  -3,    0,     11.8f, 5.4f,  12.6f, 5.1f,  13.7f, 5.9f,  21.5f, 11,    -3,    0,     22.5f,
    11.6f, 22.5f, 12.4f, 21.5f, 13,    13.7f, 18.1f, -3,    0,     12.6f, 18.9f, 11.8f, 18.6f, 11.8f, 17.2f, -1};
constexpr float kIcoPlay[] = {0,     0,     15,     5.7f, 5.45f, -3,    0,      5.7f,  3.86f,  6.8f,  3.3f,   8.1f,
                              4.1f,  19.8f, 10.85f, -3,   0,     20.9f, 11.5f,  20.9f, 12.5f,  19.8f, 13.15f, 8.1f,
                              19.9f, -3,    0,      6.8f, 20.7f, 5.7f,  20.14f, 5.7f,  18.55f, -1};
constexpr float kIcoPause[] = {0,      0,     21,     6.75f, 4,      9.1f,   4,      -3,    0,      9.87f, 4,      10.5f,
                               4.63f,  10.5f, 5.4f,   10.5f, 18.6f,  -3,     0,      10.5f, 19.37f, 9.87f, 20,     9.1f,
                               20,     6.75f, 20,     -3,    0,      5.98f,  20,     5.35f, 19.37f, 5.35f, 18.6f,  5.35f,
                               5.4f,   -3,    0,      5.35f, 4.63f,  5.98f,  4,      6.75f, 4,      0,     0,      21,
                               14.9f,  4,     17.25f, 4,     -3,     0,      18.02f, 4,     18.65f, 4.63f, 18.65f, 5.4f,
                               18.65f, 18.6f, -3,     0,     18.65f, 19.37f, 18.02f, 20,    17.25f, 20,    14.9f,  20,
                               -3,     0,     14.13f, 20,    13.5f,  19.37f, 13.5f,  18.6f, 13.5f,  5.4f,  -3,     0,
                               13.5f,  4.63f, 14.13f, 4,     14.9f,  4,      -1};
constexpr float kIcoSpeaker0[] = {0,     0,     22,     2.4f,  10,   -3,    0,     2.4f,  8.95f,  3,     8.3f,  4,
                                  8.3f,  6.7f,  8.3f,   11.3f, 4.4f, -3,    0,     12.2f, 3.7f,   12.9f, 4.1f,  12.9f,
                                  5.15f, 12.9f, 18.85f, -3,    0,    12.9f, 19.9f, 12.2f, 20.3f,  11.3f, 19.6f, 6.7f,
                                  15.7f, 4,     15.7f,  -3,    0,    3,     15.7f, 2.4f,  15.05f, 2.4f,  14,    -1};
constexpr float kIcoSpeaker1[] = {0,      0,      22,     2.4f,   10,     -3,    0,      2.4f,  8.95f, 3,     8.3f,
                                  4,      8.3f,   6.7f,   8.3f,   11.3f,  4.4f,  -3,     0,     12.2f, 3.7f,  12.9f,
                                  4.1f,   12.9f,  5.15f,  12.9f,  18.85f, -3,    0,      12.9f, 19.9f, 12.2f, 20.3f,
                                  11.3f,  19.6f,  6.7f,   15.7f,  4,      15.7f, -3,     0,     3,     15.7f, 2.4f,
                                  15.05f, 2.4f,   14,     1,      1.7f,   5,     15.35f, 9.55f, -3,    0,     16.86f,
                                  10.65f, 16.86f, 13.35f, 15.35f, 14.45f, -1};
constexpr float kIcoSpeaker2[] = {
    0,     0,     22,    2.4f,   10,    -3,     0,     2.4f,   8.95f, 3,      8.3f,   4,      8.3f,   6.7f,   8.3f,
    11.3f, 4.4f,  -3,    0,      12.2f, 3.7f,   12.9f, 4.1f,   12.9f, 5.15f,  12.9f,  18.85f, -3,     0,      12.9f,
    19.9f, 12.2f, 20.3f, 11.3f,  19.6f, 6.7f,   15.7f, 4,      15.7f, -3,     0,      3,      15.7f,  2.4f,   15.05f,
    2.4f,  14,    1,     1.7f,   5,     15.35f, 9.55f, -3,     0,     16.86f, 10.65f, 16.86f, 13.35f, 15.35f, 14.45f,
    1,     1.7f,  5,     17.69f, 7.2f,  -3,     0,     20.16f, 9.36f, 20.16f, 14.64f, 17.69f, 16.8f,  -1};
constexpr float kIcoSpeaker3[] = {
    0,     0,      22,    2.4f,   10,    -3,     0,     2.4f,   8.95f,  3,      8.3f,   4,      8.3f,   6.7f,   8.3f,
    11.3f, 4.4f,   -3,    0,      12.2f, 3.7f,   12.9f, 4.1f,   12.9f,  5.15f,  12.9f,  18.85f, -3,     0,      12.9f,
    19.9f, 12.2f,  20.3f, 11.3f,  19.6f, 6.7f,   15.7f, 4,      15.7f,  -3,     0,      3,      15.7f,  2.4f,   15.05f,
    2.4f,  14,     1,     1.7f,   5,     15.35f, 9.55f, -3,     0,      16.86f, 10.65f, 16.86f, 13.35f, 15.35f, 14.45f,
    1,     1.7f,   5,     17.69f, 7.2f,  -3,     0,     20.16f, 9.36f,  20.16f, 14.64f, 17.69f, 16.8f,  1,      1.7f,
    5,     20.03f, 4.85f, -3,     0,     23.46f, 8.07f, 23.46f, 15.93f, 20.03f, 19.15f, -1};
constexpr float kIcoSpeakerOff[] = {
    0,     0,     22,    2.4f,  10,    -3,    0,     2.4f,  8.95f, 3,     8.3f,   4,    8.3f,   6.7f,  8.3f,  11.3f,
    4.4f,  -3,    0,     12.2f, 3.7f,  12.9f, 4.1f,  12.9f, 5.15f, 12.9f, 18.85f, -3,   0,      12.9f, 19.9f, 12.2f,
    20.3f, 11.3f, 19.6f, 6.7f,  15.7f, 4,     15.7f, -3,    0,     3,     15.7f,  2.4f, 15.05f, 2.4f,  14,    1,
    1.9f,  2,     16,    9.3f,  21.4f, 14.7f, 1,     1.9f,  2,     21.4f, 9.3f,   16,   14.7f,  -1};
constexpr float kIcoNote[] = {0,      0,     31,    8,     17.9f,  8,      5.75f, -3,     0,     8,      4.94f,
                              8.5f,   4.33f, 9.23f, 4.24f, 19.2f,  2.51f,  -3,    0,      20,    2.4f,   20.4f,
                              2.9f,   20.4f, 3.6f,  20.4f, 15.6f,  -3,     0,     20.4f,  20.5f, 13.35f, 20.25f,
                              13.35f, 17,    -3,    0,     13.35f, 14.6f,  15.6f, 14,     18.4f, 13.8f,  18.4f,
                              7.32f,  10,    8.8f,  10,    17.9f,  -3,     0,     10,     22.8f, 2.86f,  22.55f,
                              2.86f,  19.3f, -3,    0,     2.86f,  16.94f, 5.35f, 16.15f, 8,     16,     -1};
constexpr float kIcoAirPlay[] = {
    0,     0,     3,     12,    14,    18,    21,    6,     21,    1,     1.7,   41,    5.78,  17.22, 5.09,  16.45,
    4.5,   15.6,  4.01,  14.68, 3.63,  13.72, 3.37,  12.72, 3.23,  11.69, 3.21,  10.65, 3.31,  9.62,  3.53,  8.61,
    3.87,  7.63,  4.32,  6.7,   4.88,  5.83,  5.54,  5.03,  6.28,  4.31,  7.11,  3.68,  8,     3.16,  8.95,  2.74,
    9.95,  2.44,  10.97, 2.26,  12,    2.2,   13.03, 2.26,  14.05, 2.44,  15.05, 2.74,  16,    3.16,  16.89, 3.68,
    17.72, 4.31,  18.46, 5.03,  19.12, 5.83,  19.68, 6.7,   20.13, 7.63,  20.47, 8.61,  20.69, 9.62,  20.79, 10.65,
    20.77, 11.69, 20.63, 12.72, 20.37, 13.72, 19.99, 14.68, 19.5,  15.6,  18.91, 16.45, 18.22, 17.22, 1,     1.7,
    31,    8.46,  14.54, 7.95,  13.94, 7.54,  13.27, 7.24,  12.55, 7.06,  11.78, 7,     11,    7.06,  10.22, 7.24,
    9.45,  7.54,  8.73,  7.95,  8.06,  8.46,  7.46,  9.06,  6.95,  9.73,  6.54,  10.45, 6.24,  11.22, 6.06,  12,
    6,     12.78, 6.06,  13.55, 6.24,  14.27, 6.54,  14.94, 6.95,  15.54, 7.46,  16.05, 8.06,  16.46, 8.73,  16.76,
    9.45,  16.94, 10.22, 17,    11,    16.94, 11.78, 16.76, 12.55, 16.46, 13.27, 16.05, 13.94, 15.54, 14.54, -1};
constexpr float kIcoCalculator[] = {
    0,      0,      205,    7.5f,   1.9f,   16.5f,  1.9f,   -3,     0,      18.43f, 1.9f,   20,     3.47f,  20,
    5.4f,   20,     18.6f,  -3,     0,      20,     20.53f, 18.43f, 22.1f,  16.5f,  22.1f,  7.5f,   22.1f,  -3,
    0,      5.57f,  22.1f,  4,      20.53f, 4,      18.6f,  4,      5.4f,   -3,     0,      4,      3.47f,  5.57f,
    1.9f,   7.5f,   1.9f,   -2,     0,      7.62f,  4.25f,  16.38f, 4.25f,  -3,     0,      17.11f, 4.25f,  17.7f,
    4.84f,  17.7f,  5.57f,  17.7f,  7.33f,  -3,     0,      17.7f,  8.06f,  17.11f, 8.65f,  16.38f, 8.65f,  7.62f,
    8.65f,  -3,     0,      6.89f,  8.65f,  6.3f,   8.06f,  6.3f,   7.33f,  6.3f,   5.57f,  -3,     0,      6.3f,
    4.84f,  6.89f,  4.25f,  7.62f,  4.25f,  -2,     0,      9.23f,  11.5f,  -3,     0,      9.23f,  12.18f, 8.68f,
    12.73f, 8,      12.73f, -3,     0,      7.32f,  12.73f, 6.77f,  12.18f, 6.77f,  11.5f,  -3,     0,      6.77f,
    10.82f, 7.32f,  10.27f, 8,      10.27f, -3,     0,      8.68f,  10.27f, 9.23f,  10.82f, 9.23f,  11.5f,  -2,
    0,      13.23f, 11.5f,  -3,     0,      13.23f, 12.18f, 12.68f, 12.73f, 12,     12.73f, -3,     0,      11.32f,
    12.73f, 10.77f, 12.18f, 10.77f, 11.5f,  -3,     0,      10.77f, 10.82f, 11.32f, 10.27f, 12,     10.27f, -3,
    0,      12.68f, 10.27f, 13.23f, 10.82f, 13.23f, 11.5f,  -2,     0,      17.23f, 11.5f,  -3,     0,      17.23f,
    12.18f, 16.68f, 12.73f, 16,     12.73f, -3,     0,      15.32f, 12.73f, 14.77f, 12.18f, 14.77f, 11.5f,  -3,
    0,      14.77f, 10.82f, 15.32f, 10.27f, 16,     10.27f, -3,     0,      16.68f, 10.27f, 17.23f, 10.82f, 17.23f,
    11.5f,  -2,     0,      9.23f,  15.1f,  -3,     0,      9.23f,  15.78f, 8.68f,  16.33f, 8,      16.33f, -3,
    0,      7.32f,  16.33f, 6.77f,  15.78f, 6.77f,  15.1f,  -3,     0,      6.77f,  14.42f, 7.32f,  13.87f, 8,
    13.87f, -3,     0,      8.68f,  13.87f, 9.23f,  14.42f, 9.23f,  15.1f,  -2,     0,      13.23f, 15.1f,  -3,
    0,      13.23f, 15.78f, 12.68f, 16.33f, 12,     16.33f, -3,     0,      11.32f, 16.33f, 10.77f, 15.78f, 10.77f,
    15.1f,  -3,     0,      10.77f, 14.42f, 11.32f, 13.87f, 12,     13.87f, -3,     0,      12.68f, 13.87f, 13.23f,
    14.42f, 13.23f, 15.1f,  -2,     0,      17.23f, 15.1f,  -3,     0,      17.23f, 15.78f, 16.68f, 16.33f, 16,
    16.33f, -3,     0,      15.32f, 16.33f, 14.77f, 15.78f, 14.77f, 15.1f,  -3,     0,      14.77f, 14.42f, 15.32f,
    13.87f, 16,     13.87f, -3,     0,      16.68f, 13.87f, 17.23f, 14.42f, 17.23f, 15.1f,  -2,     0,      9.23f,
    18.7f,  -3,     0,      9.23f,  19.38f, 8.68f,  19.93f, 8,      19.93f, -3,     0,      7.32f,  19.93f, 6.77f,
    19.38f, 6.77f,  18.7f,  -3,     0,      6.77f,  18.02f, 7.32f,  17.47f, 8,      17.47f, -3,     0,      8.68f,
    17.47f, 9.23f,  18.02f, 9.23f,  18.7f,  -2,     0,      13.23f, 18.7f,  -3,     0,      13.23f, 19.38f, 12.68f,
    19.93f, 12,     19.93f, -3,     0,      11.32f, 19.93f, 10.77f, 19.38f, 10.77f, 18.7f,  -3,     0,      10.77f,
    18.02f, 11.32f, 17.47f, 12,     17.47f, -3,     0,      12.68f, 17.47f, 13.23f, 18.02f, 13.23f, 18.7f,  -2,
    0,      17.23f, 18.7f,  -3,     0,      17.23f, 19.38f, 16.68f, 19.93f, 16,     19.93f, -3,     0,      15.32f,
    19.93f, 14.77f, 19.38f, 14.77f, 18.7f,  -3,     0,      14.77f, 18.02f, 15.32f, 17.47f, 16,     17.47f, -3,
    0,      16.68f, 17.47f, 17.23f, 18.02f, 17.23f, 18.7f,  -1};
constexpr float kIcoReverse[] = {
    1,     2.2f,  7,     3,    11,    3.2f, 9.4f,  4,     8,    5,    7.3f, 6.2f,  6.9f, 8,     6.8f,  20,    6.8f, 1,
    2.2f,  3,     16,    2.8f, 20,    6.8f, 16,    10.8f, 1,    2.2f, 7,    21,    13,   20.8f, 14.6f, 20,    16,   19,
    16.7f, 17.8f, 17.1f, 16,   17.2f, 4,    17.2f, 1,     2.2f, 3,    8,    21.2f, 4,    17.2f, 8,     13.2f, -1};
constexpr const float* kIconData[] = {
    kIcoMoon,     kIcoWifi,     kIcoBars,       kIcoAirplane, kIcoBluetooth, kIcoBell,     kIcoLock,
    kIcoBattery,  kIcoSun,      kIcoAppearance, kIcoMirror,   kIcoCamera,    kIcoMixer,    kIcoActivity,
    kIcoGear,     kIcoPrev,     kIcoNext,       kIcoPlay,     kIcoPause,     kIcoSpeaker0, kIcoSpeaker1,
    kIcoSpeaker2, kIcoSpeaker3, kIcoSpeakerOff, kIcoNote,     kIcoAirPlay,   kIcoReverse,  kIcoCalculator,
};

inline D2D1_COLOR_F Accent(float r, float g, float b) {
    const float sat = g_settings.iconSaturation / 100.f;
    const float lum = .2126f * r + .7152f * g + .0722f * b;
    const float contrast = std::max(1.f, sat);
    auto channel = [&](float c) {
        c = lum + (c - lum) * sat;
        return std::clamp((c - .5f) * contrast + .5f, 0.f, 1.f);
    };
    return {channel(r), channel(g), channel(b), 1.f};
}
DockWindowState g_dock;
std::atomic<bool> g_quitting{false};

std::wstring ReadWhStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = raw ? raw : L"";
    if (raw) {
        Wh_FreeStringSetting(raw);
    }
    return out;
}

inline bool PointInRectF(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}
void LoadSettings();
void UpdateGlassAppearance();
void OnFinderBarMenuClosed();

std::wstring ToLower(std::wstring_view sv) {
    std::wstring out(sv);
    for (wchar_t& ch : out) {
        ch = static_cast<wchar_t>(towlower(ch));
    }
    return out;
}

std::wstring NormalizePath(std::wstring_view p) {
    std::wstring s(p);
    while (!s.empty() && (s.back() == L'\\' || s.back() == L'/')) {
        if (s.size() <= 3 && s.size() >= 2 && s[1] == L':') {
            break;
        }
        s.pop_back();
    }
    for (wchar_t& ch : s) {
        if (ch == L'/') {
            ch = L'\\';
        } else {
            ch = static_cast<wchar_t>(towlower(ch));
        }
    }
    return s;
}

HMONITOR GetPrimaryMonitor() {
    POINT zero{0, 0};
    return MonitorFromPoint(zero, MONITOR_DEFAULTTOPRIMARY);
}

float GetMonitorDpiScale(HMONITOR mon) {
    if (!mon) {
        mon = GetPrimaryMonitor();
    }
    UINT dpiX = 96, dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0) {
        return static_cast<float>(dpiX) / 96.0f;
    }
    return 1.0f;
}

bool IsWindowsAppsDarkMode() {
    DWORD val = 1;
    DWORD sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return false;
}

bool IsSystemDarkMode() {
    if (g_settings.appearance == AppearanceMode::Dark)
        return true;
    if (g_settings.appearance == AppearanceMode::Light)
        return false;
    return IsWindowsAppsDarkMode();
}

winrt::Windows::UI::Color GetAccentColor() {
    DWORD argb = 0xFF0078D4;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
        return winrt::Windows::UI::Color{255, static_cast<uint8_t>((argb >> 16) & 0xFF),
                                         static_cast<uint8_t>((argb >> 8) & 0xFF), static_cast<uint8_t>(argb & 0xFF)};
    }
    return winrt::Windows::UI::Color{255, 0, 120, 212};
}

constexpr GUID kGaussianBlurEffectId = {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

class GaussianBlurEffect : public winrt::implements<GaussianBlurEffect,
                                                    wge::IGraphicsEffect,
                                                    wge::IGraphicsEffectSource,
                                                    IDockGraphicsEffectD2D1Interop> {
   public:
    GaussianBlurEffect(float blurAmount, wge::IGraphicsEffectSource const& source)
        : m_blurAmount(blurAmount), m_source(source) {}

    winrt::hstring Name() const {
        return m_name;
    }
    void Name(winrt::hstring const& name) {
        m_name = name;
    }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_POINTER;
        }
        *id = kGaussianBlurEffectId;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name,
                                                      UINT* index,
                                                      DOCK_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_POINTER;
        }
        if (_wcsicmp(name, L"BlurAmount") == 0) {
            *index = 0;
            *mapping = DOCK_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_POINTER;
        }
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (!value) {
            return E_POINTER;
        }
        try {
            wf::IInspectable v;
            switch (index) {
                case 0:
                    v = wf::PropertyValue::CreateSingle(m_blurAmount);
                    break;
                case 1:
                    v = wf::PropertyValue::CreateUInt32(1);  // balanced
                    break;
                case 2:
                    v = wf::PropertyValue::CreateUInt32(1);  // hard border
                    break;
                default:
                    return E_INVALIDARG;
            }
            *value = winrt::detach_abi(v.as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) noexcept override {
        if (!source) {
            return E_POINTER;
        }
        if (index != 0) {
            return E_INVALIDARG;
        }
        winrt::copy_to_abi(m_source, *source);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_POINTER;
        }
        *count = 1;
        return S_OK;
    }

   private:
    float m_blurAmount = 18.0f;
    wge::IGraphicsEffectSource m_source{nullptr};
    winrt::hstring m_name;
};

constexpr GUID kSaturationEffectId = {0x5cb2d9cf, 0x327d, 0x459f, {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};

constexpr GUID kContrastEffectId = {0xb648a78a, 0x0ed5, 0x4f80, {0xa9, 0x4a, 0x8e, 0x82, 0x5a, 0xca, 0x6b, 0x77}};

class BackdropColorFilter : public winrt::implements<BackdropColorFilter,
                                                     wge::IGraphicsEffect,
                                                     wge::IGraphicsEffectSource,
                                                     IDockGraphicsEffectD2D1Interop> {
   public:
    BackdropColorFilter(float amount, wge::IGraphicsEffectSource const& source, bool contrast = false)
        : m_amount(amount), m_contrast(contrast), m_source(source) {}

    winrt::hstring Name() const {
        return m_name;
    }
    void Name(winrt::hstring const& name) {
        m_name = name;
    }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_POINTER;
        }
        *id = m_contrast ? kContrastEffectId : kSaturationEffectId;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name,
                                                      UINT* index,
                                                      DOCK_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) {
            return E_POINTER;
        }
        if (_wcsicmp(name, m_contrast ? L"Contrast" : L"Saturation") == 0) {
            *index = 0;
            *mapping = DOCK_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) {
            return E_POINTER;
        }
        *count = m_contrast ? 2u : 1u;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (!value) {
            return E_POINTER;
        }
        try {
            wf::IInspectable pv;
            if (index == 0)
                pv = wf::PropertyValue::CreateSingle(m_amount);
            else if (m_contrast && index == 1)
                pv = wf::PropertyValue::CreateBoolean(true);
            else
                return E_INVALIDARG;
            *value = winrt::detach_abi(pv.as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) noexcept override {
        if (!source) {
            return E_POINTER;
        }
        if (index != 0) {
            return E_INVALIDARG;
        }
        winrt::copy_to_abi(m_source, *source);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) {
            return E_POINTER;
        }
        *count = 1;
        return S_OK;
    }

   private:
    float m_amount;
    bool m_contrast;
    wge::IGraphicsEffectSource m_source{nullptr};
    winrt::hstring m_name;
};

wuc::CompositionBrush CreateLiquidGlassBackdropBrush(wuc::Compositor const& c,
                                                     wuc::CompositionBackdropBrush const& hostBackdrop,
                                                     float blurStdDev,
                                                     float saturation,
                                                     float contrast = 0.f) {
    try {
        wge::IGraphicsEffectSource src = wuc::CompositionEffectSourceParameter(L"backdrop");
        wge::IGraphicsEffect top{nullptr};
        if (blurStdDev > 0.25f) {
            auto blur = winrt::make<GaussianBlurEffect>(blurStdDev, src);
            blur.Name(L"Blur");
            top = blur;
            src = blur.as<wge::IGraphicsEffectSource>();
        }
        auto sat = winrt::make<BackdropColorFilter>(saturation, src);
        sat.Name(L"Sat");
        top = sat;
        if (contrast != 0.f) {
            auto adjust = winrt::make<BackdropColorFilter>(contrast, sat.as<wge::IGraphicsEffectSource>(), true);
            adjust.Name(L"Contrast");
            top = adjust;
        }
        auto factory = c.CreateEffectFactory(top);
        auto brush = factory.CreateBrush();
        brush.SetSourceParameter(L"backdrop", hostBackdrop);
        return brush;
    } catch (winrt::hresult_error const& e) {
        if (contrast != 0.f)
            return CreateLiquidGlassBackdropBrush(c, hostBackdrop, blurStdDev, saturation);
        Wh_Log(L"LiquidGlass chained effect failed (0x%08X), trying blur only", (unsigned)e.code());
    }
    if (blurStdDev > 0.25f) {
        try {
            auto blur = winrt::make<GaussianBlurEffect>(blurStdDev, wuc::CompositionEffectSourceParameter(L"backdrop"));
            auto factory = c.CreateEffectFactory(blur);
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop", hostBackdrop);
            return brush;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"LiquidGlass blur effect failed (0x%08X), using raw backdrop", (unsigned)e.code());
        }
    }
    return hostBackdrop;
}

struct GraphicsContext {
    winrt::com_ptr<ID3D11Device> d3dDevice;
    winrt::com_ptr<ID3D11DeviceContext> d3dContext;
    winrt::com_ptr<ID2D1Factory1> d2dFactory;
    winrt::com_ptr<ID2D1Multithread> d2dMultithread;
    winrt::com_ptr<ID2D1Device> d2dDevice;
    winrt::com_ptr<IDWriteFactory> dwriteFactory;
    winrt::com_ptr<IWICImagingFactory> wicFactory;
    wuc::Compositor compositor{nullptr};
    wuc::CompositionGraphicsDevice compGraphics{nullptr};
    winrt::event_token deviceReplacedToken{};

    void Shutdown() {
        if (compGraphics && deviceReplacedToken.value != 0) {
            try {
                compGraphics.RenderingDeviceReplaced(deviceReplacedToken);
            } catch (...) {
            }
            deviceReplacedToken = {};
        }
        compGraphics = nullptr;
        compositor = nullptr;
        wicFactory = nullptr;
        dwriteFactory = nullptr;
        d2dDevice = nullptr;
        d2dMultithread = nullptr;
        d2dFactory = nullptr;
        d3dContext = nullptr;
        d3dDevice = nullptr;
    }
};

GraphicsContext g_gfx;

winrt::com_ptr<IDXGIAdapter1> FindAdapterForMonitor(HMONITOR monitor) {
    winrt::com_ptr<IDXGIFactory1> factory;
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), factory.put_void())) || !factory) {
        return nullptr;
    }
    winrt::com_ptr<IDXGIAdapter1> adapter;
    for (UINT i = 0; SUCCEEDED(factory->EnumAdapters1(i, adapter.put())); ++i, adapter = nullptr) {
        winrt::com_ptr<IDXGIOutput> output;
        for (UINT j = 0; SUCCEEDED(adapter->EnumOutputs(j, output.put())); ++j, output = nullptr) {
            DXGI_OUTPUT_DESC desc{};
            if (SUCCEEDED(output->GetDesc(&desc)) && desc.Monitor == monitor) {
                return adapter;
            }
        }
    }
    return nullptr;
}

bool InitD3DAndD2D() {
    g_gfx.d2dDevice = nullptr;
    g_gfx.d3dContext = nullptr;
    g_gfx.d3dDevice = nullptr;

    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    D3D_FEATURE_LEVEL levels[] = {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
    };
    D3D_FEATURE_LEVEL obtained{};
    auto adapter = FindAdapterForMonitor(GetPrimaryMonitor());
    HRESULT hr = D3D11CreateDevice(adapter.get(), adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                   flags, levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, g_gfx.d3dDevice.put(), &obtained,
                                   g_gfx.d3dContext.put());
    if (FAILED(hr) && adapter) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, ARRAYSIZE(levels),
                               D3D11_SDK_VERSION, g_gfx.d3dDevice.put(), &obtained, g_gfx.d3dContext.put());
    }
    if (FAILED(hr)) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, levels, ARRAYSIZE(levels),
                               D3D11_SDK_VERSION, g_gfx.d3dDevice.put(), &obtained, g_gfx.d3dContext.put());
    }
    if (FAILED(hr)) {
        Wh_Log(L"D3D11CreateDevice failed: 0x%08X", (unsigned)hr);
        return false;
    }

    winrt::com_ptr<IDXGIDevice> dxgiDevice;
    hr = g_gfx.d3dDevice->QueryInterface(IID_PPV_ARGS(dxgiDevice.put()));
    if (FAILED(hr)) {
        Wh_Log(L"QueryInterface IDXGIDevice failed: 0x%08X", (unsigned)hr);
        return false;
    }

    if (!g_gfx.d2dFactory) {
        D2D1_FACTORY_OPTIONS opts{};
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &opts,
                               g_gfx.d2dFactory.put_void());
        if (FAILED(hr)) {
            Wh_Log(L"D2D1CreateFactory failed: 0x%08X", (unsigned)hr);
            return false;
        }
        g_gfx.d2dMultithread = g_gfx.d2dFactory.try_as<ID2D1Multithread>();
    }

    hr = g_gfx.d2dFactory->CreateDevice(dxgiDevice.get(), g_gfx.d2dDevice.put());
    if (FAILED(hr)) {
        Wh_Log(L"CreateDevice ID2D1Device failed: 0x%08X", (unsigned)hr);
        return false;
    }
    return true;
}

void OnGraphicsDeviceLost();

bool InitGraphics(wuc::Compositor const& compositor) {
    g_gfx.compositor = compositor;

    if (!g_gfx.dwriteFactory) {
        HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                         reinterpret_cast<IUnknown**>(g_gfx.dwriteFactory.put()));
        if (FAILED(hr)) {
            Wh_Log(L"DWriteCreateFactory failed: 0x%08X", (unsigned)hr);
            return false;
        }
    }

    if (!g_gfx.wicFactory) {
        HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                      IID_PPV_ARGS(g_gfx.wicFactory.put()));
        if (FAILED(hr)) {
            Wh_Log(L"WICImagingFactory failed: 0x%08X", (unsigned)hr);
            return false;
        }
    }

    if (!InitD3DAndD2D()) {
        return false;
    }

    auto interop = compositor.as<ICompositorInteropLocal>();
    HRESULT hr = interop->CreateGraphicsDevice(g_gfx.d2dDevice.get(), winrt::put_abi(g_gfx.compGraphics));
    if (FAILED(hr) || !g_gfx.compGraphics) {
        Wh_Log(L"CreateGraphicsDevice failed: 0x%08X", (unsigned)hr);
        return false;
    }

    g_gfx.deviceReplacedToken = g_gfx.compGraphics.RenderingDeviceReplaced(
        [](wuc::CompositionGraphicsDevice const& sender, wuc::RenderingDeviceReplacedEventArgs const&) {
            if (InitD3DAndD2D()) {
                auto gfxInterop = sender.as<ICompositionGraphicsDeviceInteropLocal>();
                gfxInterop->SetRenderingDevice(g_gfx.d2dDevice.get());
            }
            OnGraphicsDeviceLost();
        });
    return true;
}

template <typename Fn>
bool DrawCompositionSurface(wuc::CompositionDrawingSurface const& surface, Fn&& drawFn) {
    if (!surface) {
        return false;
    }
    auto interop = surface.as<ICompositionDrawingSurfaceInteropLocal>();
    winrt::com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    HRESULT hr = interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset);
    if (FAILED(hr) || !dc) {
        return false;
    }

    bool ok = false;
    try {
        dc->SetDpi(96.0f, 96.0f);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(static_cast<float>(offset.x), static_cast<float>(offset.y)));
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        drawFn(dc.get());
        ok = true;
    } catch (...) {
        ok = false;
    }
    HRESULT endHr = interop->EndDraw();
    return ok && SUCCEEDED(endHr);
}

wuc::CompositionDrawingSurface CreateDrawingSurface(float widthPx, float heightPx) {
    if (!g_gfx.compGraphics) {
        return nullptr;
    }
    float w = std::max(1.0f, std::ceil(widthPx));
    float h = std::max(1.0f, std::ceil(heightPx));
    return g_gfx.compGraphics.CreateDrawingSurface(
        wf::Size{w, h}, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
        winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
}

constexpr PROPERTYKEY kPkeyAppUserModelId = {
    {0x9f4c2855, 0x9f79, 0x4b39, {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}},
    5};
constexpr GUID kFolderIdAppsFolder = {0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};

constexpr float kAppleCornerReach = 1.52866f;
constexpr float kAppleCorner[16][2] = {
    {kAppleCornerReach, 0.0f}, {1.08849f, 0.0f},     {0.86841f, 0.0f},     {0.66993f, 0.06550f},
    {0.66993f, 0.06550f},      {0.63149f, 0.07491f}, {0.63149f, 0.07491f}, {0.37282f, 0.16906f},
    {0.16906f, 0.37282f},      {0.07491f, 0.63149f}, {0.07491f, 0.63149f}, {0.06550f, 0.66993f},
    {0.06550f, 0.66993f},      {0.0f, 0.86841f},     {0.0f, 1.08849f},     {0.0f, kAppleCornerReach},
};

winrt::com_ptr<ID2D1PathGeometry> BuildContinuousSquirclePath(float x, float y, float w, float h, float radius) {
    winrt::com_ptr<ID2D1PathGeometry> geom;
    if (!g_gfx.d2dFactory || w <= 0.0f || h <= 0.0f || FAILED(g_gfx.d2dFactory->CreatePathGeometry(geom.put()))) {
        return nullptr;
    }
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(geom->Open(sink.put()))) {
        return nullptr;
    }

    float r = std::clamp(radius, 0.0f, std::min(w, h) * 0.5f / kAppleCornerReach);

    struct CornerSpec {
        float cx, cy, inX, inY, outX, outY;
    };
    const CornerSpec corners[4] = {
        {x + w, y, -1, 0, 0, 1},
        {x + w, y + h, 0, -1, -1, 0},
        {x, y + h, 1, 0, 0, -1},
        {x, y, 0, 1, 1, 0},
    };

    std::vector<D2D1_POINT_2F> pts;
    pts.reserve(76);
    for (const auto& c : corners) {
        for (int i = 0; i < 16; ++i) {
            float in = kAppleCorner[i][0];
            float out = kAppleCorner[i][1];
            D2D1_POINT_2F pt =
                D2D1::Point2F(c.cx + (in * c.inX + out * c.outX) * r, c.cy + (in * c.inY + out * c.outY) * r);
            if (i == 0 && !pts.empty()) {
                pts.push_back(pts.back());
                pts.push_back(pt);
            }
            pts.push_back(pt);
        }
    }

    sink->BeginFigure(pts[0], D2D1_FIGURE_BEGIN_FILLED);
    for (size_t i = 1; i + 2 < pts.size(); i += 3) {
        sink->AddBezier(D2D1::BezierSegment(pts[i], pts[i + 1], pts[i + 2]));
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    return geom;
}

wuc::CompositionPath MakeCompositionSquirclePath(float x, float y, float w, float h, float radius) {
    auto d2dPath = BuildContinuousSquirclePath(x, y, w, h, radius);
    if (!d2dPath) {
        return nullptr;
    }
    auto source = winrt::make<GlassPath>(d2dPath.get());
    return wuc::CompositionPath(source);
}

HWND GlassPanelWindow();
HWND centerShade = nullptr;
bool WantOpticalLiquidGlass() {
    return !g_settings.pureBlur && !g_quitting && GlassPanelWindow() != nullptr;
}

struct LiquidCaptureState {
    int width = 0, height = 0;
    HDC memory = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    void* bits = nullptr;
    void clear() {
        if (memory && previous && previous != HGDI_ERROR)
            SelectObject(memory, previous);
        if (memory)
            DeleteDC(memory);
        if (bitmap)
            DeleteObject(bitmap);
        *this = {};
    }
    const UINT32* read(RECT area) {
        const int w = area.right - area.left, h = area.bottom - area.top;
        if (w < 2 || h < 2 || size_t(w) * h > 12000000)
            return nullptr;
        HDC screen = GetDC(nullptr);
        if (!screen)
            return nullptr;
        if (w != width || h != height) {
            clear();
            BITMAPINFO bi{};
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = w;
            bi.bmiHeader.biHeight = -h;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            memory = CreateCompatibleDC(screen);
            bitmap = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (memory && bitmap && bits)
                previous = SelectObject(memory, bitmap);
            if (!previous || previous == HGDI_ERROR) {
                clear();
                ReleaseDC(nullptr, screen);
                return nullptr;
            }
            width = w;
            height = h;
        }
        bool ok = BitBlt(memory, 0, 0, w, h, screen, area.left, area.top, SRCCOPY | CAPTUREBLT) != FALSE;
        if (ok)
            ok = GdiFlush() != FALSE;
        ReleaseDC(nullptr, screen);
        if (!ok) {
            clear();
            return nullptr;
        }
        return static_cast<const UINT32*>(bits);
    }
};
LiquidCaptureState g_liquidCapture;
namespace FirstDeck {
constexpr GUID kClsidD2D1DisplacementMap = {0xedc48364, 0x0417, 0x4111, {0x94, 0x50, 0x43, 0x84, 0x5f, 0xa9, 0xf8, 0x90}};
constexpr GUID kClsidD2D1Crop = {0xe23f7110, 0x0e9a, 0x4324, {0xaf, 0x47, 0x6a, 0x2c, 0x0c, 0x46, 0xf3, 0x5b}};
constexpr GUID kClsidD2D1Border = {0x2a2d49c0, 0x4acf, 0x43c7, {0x8c, 0x6a, 0x7c, 0x4a, 0x27, 0x87, 0x4d, 0x27}};
constexpr GUID kClsidD2D1ColorMatrix = {0x921f03d6, 0x641c, 0x47df, {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
constexpr GUID kClsidD2D12DAffineTransform = {0x6aa97485,
                                              0x6354,
                                              0x4cfc,
                                              {0x90, 0x8c, 0xe4, 0xa7, 0x4f, 0x62, 0xc9, 0x6c}};

struct D2DMultithreadLock {
    ID2D1Multithread* lock = nullptr;
    explicit D2DMultithreadLock(ID2D1Multithread* l) : lock(l) {
        if (lock) {
            lock->Enter();
        }
    }
    ~D2DMultithreadLock() {
        if (lock) {
            lock->Leave();
        }
    }
};

namespace cap = winrt::Windows::Graphics::Capture;
namespace dx = winrt::Windows::Graphics::DirectX;
using WindowId = winrt::Windows::UI::WindowId;

struct DisplaySession : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE SetWindowExclusionList(void*, UINT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWindowExclusionList(void**) = 0;
};
struct ItemInterop : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateForWindow(HWND, REFIID, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateForMonitor(HMONITOR, REFIID, void**) = 0;
};
struct SurfaceAccess : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID, void**) = 0;
};
constexpr GUID displayIid{0xbb91f61b, 0x218a, 0x587d, {0x85, 0x80, 0x27, 0x01, 0xa7, 0x4c, 0x05, 0x25}};
constexpr GUID interopIid{0x3628e81b, 0x3cac, 0x4c60, {0xb7, 0xf4, 0x23, 0xce, 0x0e, 0x0c, 0x33, 0x56}};
constexpr GUID surfaceIid{0xa9b3d012, 0x3df2, 0x4ee3, {0xb8, 0xd1, 0x86, 0x95, 0xf4, 0x57, 0xd3, 0xc1}};

template <class T, class Object>
winrt::com_ptr<T> query(const Object& obj, const GUID& iid) {
    winrt::com_ptr<T> ptr;
    auto* raw = reinterpret_cast<::IUnknown*>(winrt::get_abi(obj));
    winrt::check_hresult(raw->QueryInterface(iid, ptr.put_void()));
    return ptr;
}

struct Session {
    cap::GraphicsCaptureItem item{nullptr};
    cap::Direct3D11CaptureFramePool pool{nullptr};
    cap::GraphicsCaptureSession session{nullptr};
    cap::Direct3D11CaptureFrame held{nullptr};
    winrt::com_ptr<ID3D11Texture2D> desktopTex;
    RECT screenRect{};
    uint64_t frameId = 0;
    bool unavailable = false;
    void close() noexcept {
        desktopTex = nullptr;
        try {
            if (held)
                held.Close();
        } catch (...) {
        }
        held = nullptr;
        try {
            if (session)
                session.Close();
        } catch (...) {
        }
        session = nullptr;
        try {
            if (pool)
                pool.Close();
        } catch (...) {
        }
        pool = nullptr;
        item = nullptr;
    }
    void start(HWND main, HWND side) {
        auto factory = winrt::get_activation_factory<cap::GraphicsCaptureItem>();
        auto interop = query<ItemInterop>(factory, interopIid);
        HMONITOR monitor = GetPrimaryMonitor();
        MONITORINFO mi{sizeof(mi)};
        if (!monitor || !GetMonitorInfoW(monitor, &mi))
            throw winrt::hresult_error(E_FAIL);
        screenRect = mi.rcMonitor;
        winrt::check_hresult(
            interop->CreateForMonitor(monitor, winrt::guid_of<cap::IGraphicsCaptureItem>(), winrt::put_abi(item)));
        using WrapDevice = HRESULT(WINAPI*)(IDXGIDevice*, void**);
        auto wrap = reinterpret_cast<WrapDevice>(
            GetProcAddress(GetModuleHandleW(L"d3d11.dll"), "CreateDirect3D11DeviceFromDXGIDevice"));
        if (!wrap)
            throw winrt::hresult_error(E_NOINTERFACE);
        wf::IInspectable wrapped{nullptr};
        winrt::check_hresult(wrap(g_gfx.d3dDevice.as<IDXGIDevice>().get(), winrt::put_abi(wrapped)));
        auto device = wrapped.as<dx::Direct3D11::IDirect3DDevice>();
        pool = cap::Direct3D11CaptureFramePool::CreateFreeThreaded(device, dx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                                                   3, item.Size());
        session = pool.CreateCaptureSession(item);
        auto display = query<DisplaySession>(session, displayIid);
        auto ids = winrt::single_threaded_vector<WindowId>();
        for (HWND window : {main, side, centerShade}) {
            if (window)
                ids.Append(WindowId{static_cast<uint64_t>(reinterpret_cast<uintptr_t>(window))});
        }
        auto list = ids.as<wf::Collections::IIterable<WindowId>>();
        UINT64 revision = 0;
        winrt::check_hresult(display->SetWindowExclusionList(winrt::get_abi(list), &revision));
        session.IsCursorCaptureEnabled(false);
        try {
            session.IsBorderRequired(false);
        } catch (...) {
        }
        session.StartCapture();
    }
    bool poll(HWND main, HWND side) {
        if (unavailable || !main || !g_gfx.d3dDevice)
            return false;
        try {
            if (!session)
                start(main, side);
            auto latest = pool.TryGetNextFrame();
            if (!latest)
                return desktopTex != nullptr;
            if (auto next = pool.TryGetNextFrame()) {
                latest.Close();
                latest = std::move(next);
            }
            auto sz = latest.ContentSize();
            if (sz.Width != screenRect.right - screenRect.left || sz.Height != screenRect.bottom - screenRect.top) {
                latest.Close();
                throw winrt::hresult_error(E_FAIL);
            }
            auto access = query<SurfaceAccess>(latest.Surface(), surfaceIid);
            winrt::com_ptr<ID3D11Texture2D> tex;
            winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), tex.put_void()));
            desktopTex = nullptr;
            if (held)
                held.Close();
            held = std::move(latest);
            desktopTex = std::move(tex);
            ++frameId;
            return true;
        } catch (...) {
            auto hr = winrt::to_hresult();
            close();
            unavailable = true;
            Wh_Log(L"First Deck session unavailable (0x%08X). Keeping opening glass.", unsigned(hr));
            return false;
        }
    }
};
Session desktopCapture;
void ShutdownLiquidCapture() {
    desktopCapture.close();
    desktopCapture.unavailable = false;
}

struct LiquidGlassPlate {
    wuc::CompositionDrawingSurface surface{nullptr};
    wuc::CompositionSurfaceBrush brush{nullptr};
    wuc::SpriteVisual visual{nullptr};
    SIZE surfaceSize{};

    winrt::com_ptr<ID3D11Texture2D> behindTex;
    winrt::com_ptr<ID2D1Bitmap1> behindBmp;
    winrt::com_ptr<ID2D1Bitmap1> mapBmp, redBmp;
    SIZE mapCap{};
    std::vector<float> mapPixels;
    float mapScale = 1.0f;
    std::array<float, 16> mapKey{};

    ID2D1DeviceContext* fxDc = nullptr;
    winrt::com_ptr<ID2D1Effect> fxCrop;
    winrt::com_ptr<ID2D1Effect> fxBorder;
    winrt::com_ptr<ID2D1Effect> fxMapScale;
    winrt::com_ptr<ID2D1Effect> fxDisp, inputBlur;
    winrt::com_ptr<ID2D1Effect> fxSat;
    winrt::com_ptr<ID2D1Effect> redScale, redDisp, redOnly, cyanOnly, combine;

    std::array<float, 5> lastRect{};
    uint64_t lastFrameId = 0;
    uint32_t lastStyleSig = 0;
    ULONGLONG lastDrawTick = 0;
    bool dirty = true;
    bool active = false;

    void ClearEffects() {
        fxDc = nullptr;
        fxCrop = nullptr;
        fxBorder = nullptr;
        fxMapScale = nullptr;
        fxDisp = nullptr;
        inputBlur = nullptr;
        fxSat = nullptr;
        redScale = nullptr;
        redDisp = nullptr;
        redOnly = nullptr;
        cyanOnly = nullptr;
        combine = nullptr;
    }

    void ResetGpuResources() {
        ClearEffects();
        behindBmp = nullptr;
        behindTex = nullptr;
        mapBmp = nullptr;
        redBmp = nullptr;
        mapCap = {};
        mapKey = {};
        surface = nullptr;
        surfaceSize = {};
        if (brush) {
            brush.Surface(nullptr);
        }
        dirty = true;
        active = false;
    }

    void Shutdown() {
        ResetGpuResources();
        visual = nullptr;
        brush = nullptr;
    }
};

inline LONG RoundUpAlign(LONG val, LONG step) {
    return ((val + step - 1) / step) * step;
}

bool ColoredRim() {
    return g_settings.secondaryGlass && g_settings.rimDispersion && g_settings.secondaryEdge > 0 &&
           g_settings.glassEdgeStrength > 0;
}
float FirstDeckRimCurve(float u) {
    switch (g_settings.glassRefraction) {
        case GlassRefraction::Reflection: {
            constexpr float kTurn = 0.25f;
            return u < kTurn ? (u * u / kTurn) : (2.0f * u - kTurn);
        }
        case GlassRefraction::Stretch:
            return 0.5f * u * u;
        case GlassRefraction::Lens:
        default:
            return 2.0f * u * u;
    }
}

float BuildLiquidGlassMap(std::vector<float>& pixels,
                          int w,
                          int h,
                          float sx,
                          float sy,
                          float sw,
                          float sh,
                          float radius,
                          float scale,
                          float rimDepthMul = 1.0f,
                          float strengthMul = 1.0f,
                          std::vector<float>* redMap = nullptr) {
    float depthPx = static_cast<float>(g_settings.glassEdgeDepth) * scale * rimDepthMul;
    float strength = (static_cast<float>(g_settings.glassEdgeStrength) / 100.0f) * strengthMul;
    float dispScale = std::max(4.0f * depthPx * std::max(strength, 0.2f), 1.0f);

    pixels.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4, 0.5f);
    for (size_t i = 3; i < pixels.size(); i += 4) {
        pixels[i] = 1.0f;
    }

    if (redMap)
        *redMap = pixels;
    float halfW = sw * 0.5f;
    float halfH = sh * 0.5f;
    float cx = sx + halfW;
    float cy = sy + halfH;
    radius = std::clamp(radius, 0.0f, std::min(halfW, halfH));
    float rim = std::min(depthPx, std::min(halfW, halfH) * 0.83f);
    if (rim <= 0.5f || strength <= 0.001f) {
        return dispScale;
    }

    float roundCorner = std::max(radius, rim);

    auto bendPixel = [&](int x, int y) {
        float px = (static_cast<float>(x) + 0.5f) - cx;
        float py = (static_cast<float>(y) + 0.5f) - cy;
        float ax = std::fabs(px);
        float ay = std::fabs(py);

        float qx = ax - (halfW - radius);
        float qy = ay - (halfH - radius);
        float ox = std::max(qx, 0.0f);
        float oy = std::max(qy, 0.0f);
        float depth = radius - std::min(std::max(qx, qy), 0.0f) - std::sqrt(ox * ox + oy * oy);
        if (depth < 0.0f || depth >= rim) {
            return;
        }
        float nx = std::max(ax - (halfW - roundCorner), 0.0f);
        float ny = std::max(ay - (halfH - roundCorner), 0.0f);
        float len = std::sqrt(nx * nx + ny * ny);
        if (len <= 1e-5f) {
            return;
        }
        float u = 1.0f - depth / rim;
        float main = rim * FirstDeckRimCurve(u) * strength * (g_settings.centerGlass * .01f);
        float width = std::min(g_settings.secondaryWidth * scale, rim * .90f);
        float t = std::clamp((depth + .5f * scale) / width, 0.f, 1.f);
        float wave = 4.f * t * (1.f - t);
        float blend = g_settings.secondaryGlass ? wave * wave * g_settings.secondaryEdge * .01f : 0.f;
        float extra = blend * std::min(12.f * scale, width * 1.6f) * (.5f + .005f * (g_settings.edgeContrast - 100));
        float off = main * (1.f - blend) / dispScale / len;
        float outer = std::sqrt(ox * ox + oy * oy);
        float rx = outer > 1e-5f ? ox / outer : float(qx >= qy);
        float ry = outer > 1e-5f ? oy / outer : float(qy > qx);
        float rimShift = extra / dispScale;
        float* p = &pixels[(static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4];
        p[0] = std::clamp(0.5f - std::copysign(nx, px) * off + std::copysign(rx, px) * rimShift, 0.0f, 1.0f);
        p[1] = std::clamp(0.5f - std::copysign(ny, py) * off + std::copysign(ry, py) * rimShift, 0.0f, 1.0f);
        if (redMap) {
            float* red = redMap->data() + (p - pixels.data());
            float split = blend * (1.25f + 1.5f * rx * ry) * scale / dispScale;
            red[0] = std::clamp(p[0] + std::copysign(rx, px) * split, 0.f, 1.f);
            red[1] = std::clamp(p[1] + std::copysign(ry, py) * split, 0.f, 1.f);
        }
    };

    int x0 = std::max(0, static_cast<int>(std::floor(sx)));
    int x1 = std::min(w, static_cast<int>(std::ceil(sx + sw)));
    int y0 = std::max(0, static_cast<int>(std::floor(sy)));
    int y1 = std::min(h, static_cast<int>(std::ceil(sy + sh)));

    float ends = halfW - radius - rim;
    int innerLeft = std::clamp(static_cast<int>(std::floor(cx - ends - 0.5f)) + 1, x0, x1);
    int innerRight = std::clamp(static_cast<int>(std::ceil(cx + ends - 0.5f)), innerLeft, x1);

    for (int y = y0; y < y1; ++y) {
        bool inBandY = std::fabs((static_cast<float>(y) + 0.5f) - cy) >= (halfH - rim);
        for (int x = x0; x < x1; ++x) {
            if (!inBandY && x == innerLeft) {
                x = innerRight;
            }
            if (x >= x1) {
                break;
            }
            bendPixel(x, y);
        }
    }
    return dispScale;
}

template <typename T>
void SetD2DEffectVal(ID2D1Effect* fx, UINT32 prop, const T& val) {
    winrt::check_hresult(
        fx->SetValue(prop, D2D1_PROPERTY_TYPE_UNKNOWN, reinterpret_cast<const BYTE*>(&val), sizeof(val)));
}

winrt::com_ptr<ID2D1Effect> MakeD2DEffect(ID2D1DeviceContext* dc, const GUID& clsid, ID2D1Image* input) {
    winrt::com_ptr<ID2D1Effect> fx;
    winrt::check_hresult(dc->CreateEffect(clsid, fx.put()));
    fx->SetInput(0, input, TRUE);
    return fx;
}

winrt::com_ptr<ID2D1Image> GetD2DEffectOut(ID2D1Effect* fx) {
    winrt::com_ptr<ID2D1Image> img;
    fx->GetOutput(img.put());
    return img;
}

struct LiquidGlassStyleParams {
    float screenX = 0.0f;
    float screenY = 0.0f;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
    float cornerRadiusPx = 0.0f;
    float scale = 1.0f;
    bool darkMode = true;
    float rimDepthMul = 1.0f;
    float strengthMul = 1.0f;
};

void DrawDeckGlassLighting(ID2D1DeviceContext* dc, const LiquidGlassStyleParams& p, ID2D1Geometry* clipGeom) {
    const float w = p.widthPx;
    const float h = p.heightPx;
    const float s = p.scale;
    const bool dark = p.darkMode;
    auto makeGrad = [&](D2D1_POINT_2F a, D2D1_POINT_2F b, const D2D1_GRADIENT_STOP* stops, UINT32 count) {
        winrt::com_ptr<ID2D1GradientStopCollection> coll;
        winrt::com_ptr<ID2D1LinearGradientBrush> br;
        if (SUCCEEDED(dc->CreateGradientStopCollection(stops, count, coll.put()))) {
            dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(a, b), coll.get(), br.put());
        }
        return br;
    };

    auto fillShape = [&](ID2D1Brush* br) {
        if (!br) {
            return;
        }
        if (clipGeom) {
            dc->FillGeometry(clipGeom, br);
        } else {
            dc->FillRectangle(D2D1::RectF(0.0f, 0.0f, w, h), br);
        }
    };

    float light = g_settings.specular * .01f;
    if (g_settings.secondaryGlass && g_settings.secondaryEdge && clipGeom && light > 0) {
        const float angle = g_settings.lightAngle * .01745329252f;
        float x = w * .5f * std::cos(angle), y = h * .5f * std::sin(angle);
        float a = light * g_settings.secondaryEdge * .01f;
        D2D1_GRADIENT_STOP stops[3] = {{0.f, D2D1::ColorF(.86f, .95f, 1.f, .27f * a)},
                                       {.5f, D2D1::ColorF(.5f, .6f, .75f, .025f * a)},
                                       {1.f, D2D1::ColorF(.01f, .02f, .08f, .33f * a)}};
        auto br = makeGrad(D2D1::Point2F(w * .5f + x, h * .5f + y), D2D1::Point2F(w * .5f - x, h * .5f - y), stops, 3);
        if (br)
            dc->DrawGeometry(clipGeom, br.get(), std::min(4.f * s, g_settings.secondaryWidth * s * .6f));
    }
    {
        float sheenH = std::max(2.0f, std::min(h * 0.20f, 15.0f * s));
        D2D1_GRADIENT_STOP sheen[2] = {
            {0.0f, D2D1::ColorF(0.92f, 0.96f, 1.0f, light * (dark ? 0.08f : 0.30f))},
            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
        };
        if (auto br = makeGrad(D2D1::Point2F(0, 0), D2D1::Point2F(0, sheenH), sheen, 2)) {
            fillShape(br.get());
        }
    }

    {
        float bounceH = std::max(2.0f, std::min(h * 0.16f, 12.0f * s));
        D2D1_GRADIENT_STOP bounce[2] = {
            {0.0f, D2D1::ColorF(0.76f, 0.88f, 1.0f, 0.0f)},
            {1.0f, D2D1::ColorF(0.76f, 0.88f, 1.0f, light * (dark ? 0.068f : 0.15f))},
        };
        if (auto br = makeGrad(D2D1::Point2F(0, h - bounceH), D2D1::Point2F(0, h), bounce, 2)) {
            fillShape(br.get());
        }
    }
}

uint32_t ComputeGlassStyleSignature(const LiquidGlassStyleParams& p) {
    uint32_t h = 2166136261u;
    auto mix = [&](uint32_t v) {
        h ^= v;
        h *= 16777619u;
    };
    mix(g_settings.centerGlass);
    mix(g_settings.secondaryGlass);
    mix(g_settings.rimDispersion);
    mix(g_settings.secondaryWidth);
    mix(g_settings.secondaryEdge);
    mix(g_settings.edgeContrast);
    mix(static_cast<uint32_t>(g_settings.glassRefraction));
    mix(static_cast<uint32_t>(g_settings.glassEdgeDepth));
    mix(static_cast<uint32_t>(g_settings.glassEdgeStrength));
    mix(static_cast<uint32_t>(std::lround(p.scale * 100.f)));
    return h;
}

// Frame zero is the panel's pre-show snapshot. Live frame IDs start at one.
struct PlateSource {
    RECT bounds;
    const UINT32* pixels;
    ID3D11Texture2D* texture;
    uint64_t id;
};

bool RenderLiquidGlassPlate(LiquidGlassPlate& plate, const LiquidGlassStyleParams& p, const PlateSource& source) {
    if (!g_gfx.compositor || !g_gfx.compGraphics || !g_gfx.d3dDevice || !g_gfx.d3dContext ||
        (!source.texture && !source.pixels) || p.widthPx < 2.0f || p.heightPx < 2.0f) {
        return false;
    }

    uint32_t styleSig = ComputeGlassStyleSignature(p);
    std::array<float, 5> curRect{p.screenX, p.screenY, p.widthPx, p.heightPx, p.cornerRadiusPx};
    if (!plate.dirty && plate.active && curRect == plate.lastRect && plate.lastFrameId == source.id &&
        plate.lastStyleSig == styleSig) {
        return true;
    }

    const float sigma = g_settings.liquidBlur * p.scale;
    const int pad = 8 + int(std::ceil(sigma * 3));
    LONG left = static_cast<LONG>(std::floor(p.screenX));
    LONG top = static_cast<LONG>(std::floor(p.screenY));
    float fx = p.screenX - static_cast<float>(left);
    float fy = p.screenY - static_cast<float>(top);
    SIZE surfSz{std::max(1L, static_cast<LONG>(std::ceil(p.widthPx))),
                std::max(1L, static_cast<LONG>(std::ceil(p.heightPx)))};
    SIZE areaSz{surfSz.cx + 1 + 2 * pad, surfSz.cy + 1 + 2 * pad};
    RECT around{left - pad, top - pad, left - pad + areaSz.cx, top - pad + areaSz.cy};
    RECT valid{};
    if (!IntersectRect(&valid, &around, &source.bounds)) {
        return false;
    }

    D3D11_TEXTURE2D_DESC deskDesc{}, haveDesc{};
    if (source.texture)
        source.texture->GetDesc(&deskDesc);
    else
        deskDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    if (plate.behindTex) {
        plate.behindTex->GetDesc(&haveDesc);
    }
    if (!plate.behindTex || haveDesc.Format != deskDesc.Format || static_cast<LONG>(haveDesc.Width) < areaSz.cx ||
        static_cast<LONG>(haveDesc.Height) < areaSz.cy) {
        D3D11_TEXTURE2D_DESC td{};
        td.Width = static_cast<UINT>(RoundUpAlign(areaSz.cx, 256));
        td.Height = static_cast<UINT>(RoundUpAlign(areaSz.cy, 64));
        td.MipLevels = 1;
        td.ArraySize = 1;
        td.Format = deskDesc.Format;
        td.SampleDesc.Count = 1;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        plate.behindTex = nullptr;
        plate.behindBmp = nullptr;
        if (FAILED(g_gfx.d3dDevice->CreateTexture2D(&td, nullptr, plate.behindTex.put()))) {
            return false;
        }
    }

    {
        D2DMultithreadLock lock(g_gfx.d2dMultithread.get());
        const UINT sx = UINT(valid.left - source.bounds.left);
        const UINT sy = UINT(valid.top - source.bounds.top);
        const UINT dx = UINT(valid.left - around.left);
        const UINT dy = UINT(valid.top - around.top);
        const UINT width = UINT(valid.right - valid.left);
        const UINT height = UINT(valid.bottom - valid.top);
        if (source.texture) {
            D3D11_BOX box{sx, sy, 0, sx + width, sy + height, 1};
            g_gfx.d3dContext->CopySubresourceRegion(plate.behindTex.get(), 0, dx, dy, 0, source.texture, 0, &box);
        } else {
            // Upload the same native-resolution crop as the live path, including edge padding.
            const UINT stride = UINT(source.bounds.right - source.bounds.left);
            D3D11_BOX box{dx, dy, 0, dx + width, dy + height, 1};
            g_gfx.d3dContext->UpdateSubresource(plate.behindTex.get(), 0, &box, source.pixels + size_t(sy) * stride + sx,
                                                stride * UINT(sizeof(UINT32)), 0);
        }
    }
    OffsetRect(&valid, -around.left, -around.top);

    if (!plate.surface) {
        plate.surface = CreateDrawingSurface(static_cast<float>(surfSz.cx), static_cast<float>(surfSz.cy));
        if (!plate.surface) {
            return false;
        }
        plate.surfaceSize = surfSz;
    } else if (plate.surfaceSize.cx != surfSz.cx || plate.surfaceSize.cy != surfSz.cy) {
        auto interop = plate.surface.as<ICompositionDrawingSurfaceInteropLocal>();
        if (FAILED(interop->Resize(surfSz))) {
            plate.surface = CreateDrawingSurface(static_cast<float>(surfSz.cx), static_cast<float>(surfSz.cy));
            if (!plate.surface) {
                return false;
            }
        }
        plate.surfaceSize = surfSz;
    }
    if (!plate.brush) {
        plate.brush = g_gfx.compositor.CreateSurfaceBrush(plate.surface);
        plate.brush.Stretch(wuc::CompositionStretch::Fill);
    } else {
        plate.brush.Surface(plate.surface);
    }
    if (!plate.visual) {
        plate.visual = g_gfx.compositor.CreateSpriteVisual();
        plate.visual.Brush(plate.brush);
    }
    plate.visual.Size({p.widthPx, p.heightPx});

    auto interop = plate.surface.as<ICompositionDrawingSurfaceInteropLocal>();
    winrt::com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    if (FAILED(interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset)) || !dc) {
        return false;
    }

    bool ok = false;
    try {
        dc->SetDpi(96.0f, 96.0f);
        if (!plate.behindBmp) {
            D2D1_BITMAP_PROPERTIES1 bp{
                {deskDesc.Format, D2D1_ALPHA_MODE_IGNORE}, 96.0f, 96.0f, D2D1_BITMAP_OPTIONS_NONE, nullptr};
            winrt::check_hresult(
                dc->CreateBitmapFromDxgiSurface(plate.behindTex.as<IDXGISurface>().get(), &bp, plate.behindBmp.put()));
        }

        int mapW = std::max(2, static_cast<int>((areaSz.cx + 1) / 2));
        int mapH = std::max(2, static_cast<int>((areaSz.cy + 1) / 2));
        float invScaleX = static_cast<float>(mapW) / static_cast<float>(areaSz.cx);
        float invScaleY = static_cast<float>(mapH) / static_cast<float>(areaSz.cy);

        bool split = ColoredRim();
        std::array<float, 16> mKey{static_cast<float>(mapW),
                                   static_cast<float>(mapH),
                                   (static_cast<float>(pad) + fx) * invScaleX,
                                   (static_cast<float>(pad) + fy) * invScaleY,
                                   p.widthPx * invScaleX,
                                   p.heightPx * invScaleY,
                                   p.cornerRadiusPx * invScaleX,
                                   p.scale * invScaleX,
                                   static_cast<float>(g_settings.glassRefraction),
                                   static_cast<float>(g_settings.glassEdgeDepth) * p.rimDepthMul,
                                   static_cast<float>(g_settings.glassEdgeStrength) * p.strengthMul,
                                   float(g_settings.centerGlass),
                                   float(g_settings.secondaryWidth),
                                   float(g_settings.secondaryGlass ? g_settings.secondaryEdge : 0),
                                   float(g_settings.edgeContrast),
                                   float(split)};

        if (!plate.mapBmp || mKey != plate.mapKey) {
            std::vector<float> redMap;
            plate.mapScale = BuildLiquidGlassMap(plate.mapPixels, mapW, mapH, mKey[2], mKey[3], mKey[4], mKey[5], mKey[6],
                                                 mKey[7], p.rimDepthMul, p.strengthMul, split ? &redMap : nullptr) /
                             std::max(invScaleX, 0.25f);
            if (!plate.mapBmp || plate.mapCap.cx < mapW || plate.mapCap.cy < mapH) {
                plate.mapBmp = nullptr;
                plate.redBmp = nullptr;
                plate.mapCap = {RoundUpAlign(mapW, 128), RoundUpAlign(mapH, 64)};
                D2D1_BITMAP_PROPERTIES1 mp{{DXGI_FORMAT_R32G32B32A32_FLOAT, D2D1_ALPHA_MODE_PREMULTIPLIED},
                                           96.0f,
                                           96.0f,
                                           D2D1_BITMAP_OPTIONS_NONE,
                                           nullptr};
                winrt::check_hresult(dc->CreateBitmap(
                    D2D1::SizeU(static_cast<UINT32>(plate.mapCap.cx), static_cast<UINT32>(plate.mapCap.cy)), nullptr, 0,
                    &mp, plate.mapBmp.put()));
            }
            D2D1_RECT_U dstU{0, 0, static_cast<UINT32>(mapW), static_cast<UINT32>(mapH)};
            winrt::check_hresult(
                plate.mapBmp->CopyFromMemory(&dstU, plate.mapPixels.data(), static_cast<UINT32>(mapW) * 16u));
            if (split) {
                if (!plate.redBmp) {
                    D2D1_BITMAP_PROPERTIES1 mp{};
                    mp.pixelFormat = plate.mapBmp->GetPixelFormat();
                    mp.dpiX = mp.dpiY = 96.f;
                    winrt::check_hresult(
                        dc->CreateBitmap(plate.mapBmp->GetPixelSize(), nullptr, 0, &mp, plate.redBmp.put()));
                }
                winrt::check_hresult(plate.redBmp->CopyFromMemory(&dstU, redMap.data(), UINT32(mapW) * 16u));
            }
            plate.mapKey = mKey;
        }

        if (plate.fxDc != dc.get() || !plate.fxCrop) {
            plate.ClearEffects();
            plate.fxDc = dc.get();
            winrt::check_hresult(dc->CreateEffect(kClsidD2D1Crop, plate.fxCrop.put()));
            winrt::check_hresult(dc->CreateEffect(kClsidD2D1Border, plate.fxBorder.put()));
            winrt::check_hresult(dc->CreateEffect(kClsidD2D12DAffineTransform, plate.fxMapScale.put()));
            winrt::check_hresult(dc->CreateEffect(kClsidD2D1DisplacementMap, plate.fxDisp.put()));
            winrt::check_hresult(dc->CreateEffect(kClsidD2D1ColorMatrix, plate.fxSat.put()));

            SetD2DEffectVal(plate.fxCrop.get(), 1, static_cast<UINT32>(1));
            SetD2DEffectVal(plate.fxMapScale.get(), D2D1_2DAFFINETRANSFORM_PROP_INTERPOLATION_MODE,
                            D2D1_2DAFFINETRANSFORM_INTERPOLATION_MODE_LINEAR);
            SetD2DEffectVal(plate.fxDisp.get(), 1, static_cast<UINT32>(0));
            SetD2DEffectVal(plate.fxDisp.get(), 2, static_cast<UINT32>(1));
        }

        plate.fxCrop->SetInput(0, plate.behindBmp.get(), TRUE);
        D2D1_VECTOR_4F cropRect{static_cast<float>(valid.left), static_cast<float>(valid.top),
                                static_cast<float>(valid.right), static_cast<float>(valid.bottom)};
        SetD2DEffectVal(plate.fxCrop.get(), 0, cropRect);
        plate.fxBorder->SetInputEffect(0, plate.fxCrop.get(), TRUE);
        auto glassImg = GetD2DEffectOut(plate.fxBorder.get());

        if (sigma > 0.f) {
            if (!plate.inputBlur)
                winrt::check_hresult(dc->CreateEffect(kGaussianBlurEffectId, plate.inputBlur.put()));
            plate.inputBlur->SetInput(0, glassImg.get(), TRUE);
            SetD2DEffectVal(plate.inputBlur.get(), 0, sigma);
            SetD2DEffectVal(plate.inputBlur.get(), 2, UINT32(1));
            glassImg = GetD2DEffectOut(plate.inputBlur.get());
        }
        if (g_settings.glassEdgeStrength > 0) {
            plate.fxMapScale->SetInput(0, plate.mapBmp.get(), TRUE);
            D2D1::Matrix3x2F upMat = D2D1::Matrix3x2F::Scale(static_cast<float>(areaSz.cx) / static_cast<float>(mapW),
                                                             static_cast<float>(areaSz.cy) / static_cast<float>(mapH));
            SetD2DEffectVal(plate.fxMapScale.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, upMat);
            plate.fxDisp->SetInput(0, glassImg.get(), TRUE);
            plate.fxDisp->SetInputEffect(1, plate.fxMapScale.get(), TRUE);
            SetD2DEffectVal(plate.fxDisp.get(), 0, plate.mapScale);
            if (split) {
                if (!plate.combine) {
                    constexpr GUID arithmetic = {
                        0xfc151437, 0x049a, 0x4784, {0xa2, 0x4a, 0xf1, 0xc4, 0xda, 0xf2, 0x09, 0x87}};
                    plate.redScale = MakeD2DEffect(dc.get(), kClsidD2D12DAffineTransform, plate.redBmp.get());
                    plate.redDisp = MakeD2DEffect(dc.get(), kClsidD2D1DisplacementMap, glassImg.get());
                    SetD2DEffectVal(plate.redDisp.get(), 1, UINT32(0));
                    SetD2DEffectVal(plate.redDisp.get(), 2, UINT32(1));
                    plate.redDisp->SetInputEffect(1, plate.redScale.get());
                    plate.redOnly =
                        MakeD2DEffect(dc.get(), kClsidD2D1ColorMatrix, GetD2DEffectOut(plate.redDisp.get()).get());
                    plate.cyanOnly =
                        MakeD2DEffect(dc.get(), kClsidD2D1ColorMatrix, GetD2DEffectOut(plate.fxDisp.get()).get());
                    D2D1_MATRIX_5X4_F red{}, cyan{};
                    red.m[0][0] = red.m[3][3] = cyan.m[1][1] = cyan.m[2][2] = cyan.m[3][3] = 1.f;
                    SetD2DEffectVal(plate.redOnly.get(), 0, red);
                    SetD2DEffectVal(plate.cyanOnly.get(), 0, cyan);
                    auto sum = MakeD2DEffect(dc.get(), arithmetic, GetD2DEffectOut(plate.redOnly.get()).get());
                    sum->SetInputEffect(1, plate.cyanOnly.get());
                    SetD2DEffectVal(sum.get(), 0, D2D1_VECTOR_4F{0, 1, 1, 0});
                    SetD2DEffectVal(sum.get(), 1, BOOL(TRUE));
                    plate.combine = std::move(sum);
                }
                plate.redScale->SetInput(0, plate.redBmp.get(), TRUE);
                SetD2DEffectVal(plate.redScale.get(), D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, upMat);
                plate.redDisp->SetInput(0, glassImg.get(), TRUE);
                SetD2DEffectVal(plate.redDisp.get(), 0, plate.mapScale);
            }
            glassImg = GetD2DEffectOut(split ? plate.combine.get() : plate.fxDisp.get());
        }

        {
            plate.fxSat->SetInput(0, glassImg.get(), TRUE);
            float sat = 1.f + (g_settings.glassSaturation - 100) * .002f;
            float gain = p.darkMode ? 1.02f : 1.04f;
            const float lw[3] = {0.2126f, 0.7152f, 0.0722f};
            D2D1_MATRIX_5X4_F cm{};
            for (int r = 0; r < 3; ++r) {
                for (int cIdx = 0; cIdx < 3; ++cIdx) {
                    cm.m[r][cIdx] = ((1.0f - sat) * lw[r] + (r == cIdx ? sat : 0.0f)) * gain;
                }
            }
            cm.m[3][3] = 1.0f;
            cm.m[4][0] = cm.m[4][1] = cm.m[4][2] = p.darkMode ? 0.004f : 0.012f;
            SetD2DEffectVal(plate.fxSat.get(), 0, cm);
            SetD2DEffectVal(plate.fxSat.get(), 2, static_cast<BOOL>(TRUE));
            glassImg = GetD2DEffectOut(plate.fxSat.get());
        }

        dc->SetTransform(D2D1::Matrix3x2F::Translation(static_cast<float>(offset.x), static_cast<float>(offset.y)));
        D2D1_RECT_F bounds = D2D1::RectF(0.0f, 0.0f, static_cast<float>(surfSz.cx), static_cast<float>(surfSz.cy));
        dc->PushAxisAlignedClip(&bounds, D2D1_ANTIALIAS_MODE_ALIASED);
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));

        winrt::com_ptr<ID2D1RoundedRectangleGeometry> squircleClip;
        bool pushedLayer = false;
        if (p.cornerRadiusPx > 0.5f) {
            auto rr = D2D1::RoundedRect(D2D1::RectF(0, 0, p.widthPx, p.heightPx), p.cornerRadiusPx, p.cornerRadiusPx);
            winrt::check_hresult(g_gfx.d2dFactory->CreateRoundedRectangleGeometry(&rr, squircleClip.put()));
            if (squircleClip) {
                dc->PushLayer(D2D1::LayerParameters(bounds, squircleClip.get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                              nullptr);
                pushedLayer = true;
            }
        }

        D2D1_RECT_F srcRect{static_cast<float>(pad) + fx, static_cast<float>(pad) + fy,
                            static_cast<float>(pad) + fx + p.widthPx, static_cast<float>(pad) + fy + p.heightPx};
        dc->DrawImage(glassImg.get(), nullptr, &srcRect, D2D1_INTERPOLATION_MODE_LINEAR, D2D1_COMPOSITE_MODE_SOURCE_COPY);

        DrawDeckGlassLighting(dc.get(), p, squircleClip.get());

        if (pushedLayer) {
            dc->PopLayer();
        }
        dc->PopAxisAlignedClip();
        ok = true;
    } catch (...) {
        plate.ClearEffects();
        static bool reported = false;
        if (!reported)
            Wh_Log(L"Glass effect error 0x%08X", unsigned(winrt::to_hresult()));
        reported = true;
        ok = false;
    }

    HRESULT endHr = interop->EndDraw();
    if (!ok || FAILED(endHr)) {
        return false;
    }
    plate.lastRect = curRect;
    plate.lastFrameId = source.id;
    plate.lastStyleSig = styleSig;
    plate.lastDrawTick = GetTickCount64();
    plate.dirty = false;
    plate.active = true;
    return true;
}

bool ready = false;
void tick(HWND main, HWND side) {
    ready = desktopCapture.poll(main, side);
}

struct Plates {
    wuc::ContainerVisual group{nullptr};
    std::vector<LiquidGlassPlate> items;
    uint64_t presented = 0;
    RECT lastPanel{};
    bool failed = false;
    bool visible() const {
        return group && group.IsVisible();
    }
    void hide() {
        if (visible())
            group.IsVisible(false);
    }
    void reset() {
        if (group && group.Parent())
            group.Parent().Children().Remove(group);
        items.clear();
        group = nullptr;
        failed = false;
    }
    template <class Shapes>
    void place(const Shapes& shapes) {
        if (items.size() != shapes.size())
            return;
        for (size_t i = 0; i < items.size(); ++i) {
            auto rect = shapes[i].rect;
            auto& v = items[i].visual;
            if (v) {
                v.Offset({rect.left, rect.top, 0.f});
                v.Size({rect.right - rect.left, rect.bottom - rect.top});
            }
        }
    }
    template <class Shapes>
    bool draw(wuc::ContainerVisual parent,
              wuc::Visual fg,
              const Shapes& base,
              const Shapes& current,
              RECT panel,
              float scale,
              const PlateSource& source) {
        if (failed || base.size() != current.size())
            return false;
        if (visible() && presented == source.id && EqualRect(&lastPanel, &panel))
            return true;
        try {
            if (!group) {
                group = g_gfx.compositor.CreateContainerVisual();
                group.Size(parent.Size());
                group.IsVisible(false);
                parent.Children().InsertBelow(group, fg);
            }
            if (items.size() != base.size()) {
                group.Children().RemoveAll();
                items.clear();
                items.resize(base.size());
            }
            for (size_t i = 0; i < items.size(); ++i) {
                auto r = base[i].rect;
                LiquidGlassStyleParams p{};
                p.screenX = panel.left + r.left;
                p.screenY = panel.top + r.top;
                p.widthPx = r.right - r.left;
                p.heightPx = r.bottom - r.top;
                p.cornerRadiusPx = base[i].radius;
                p.scale = scale;
                p.strengthMul = 1.464f;
                auto& plate = items[i];
                if (!RenderLiquidGlassPlate(plate, p, source) || !plate.visual) {
                    failed = true;
                    return false;
                }
                if (!plate.visual.Parent())
                    group.Children().InsertAtTop(plate.visual);
            }
            place(current);
            lastPanel = panel;
            presented = source.id;
            if (!visible())
                group.IsVisible(true);
            return true;
        } catch (...) {
            failed = true;
            Wh_Log(L"First Deck GPU unavailable (0x%08X)", unsigned(winrt::to_hresult()));
            return false;
        }
    }
};

}  // namespace FirstDeck
void ShutdownLiquidCapture() {
    FirstDeck::ready = false;
    FirstDeck::ShutdownLiquidCapture();
    g_liquidCapture.clear();
}

std::wstring g_resolvedFontFamily;

const std::wstring& ResolveFontFamily() {
    if (!g_resolvedFontFamily.empty()) {
        return g_resolvedFontFamily;
    }
    g_resolvedFontFamily = L"Segoe UI Variable Text";
    if (!g_gfx.dwriteFactory) {
        return g_resolvedFontFamily;
    }
    winrt::com_ptr<IDWriteFontCollection> coll;
    if (SUCCEEDED(g_gfx.dwriteFactory->GetSystemFontCollection(coll.put()))) {
        UINT32 idx = 0;
        BOOL exists = FALSE;
        for (PCWSTR cand : {L"SF Pro Text", L"Segoe UI Variable Text", L"Segoe UI"}) {
            if (SUCCEEDED(coll->FindFamilyName(cand, &idx, &exists)) && exists) {
                g_resolvedFontFamily = cand;
                break;
            }
        }
    }
    return g_resolvedFontFamily;
}

struct TextSurfaceResult {
    wuc::CompositionDrawingSurface surface{nullptr};
    float widthPx = 0.0f;
    float heightPx = 0.0f;
};

TextSurfaceResult RenderTextSurface(std::wstring_view text,
                                    float sizePx,
                                    DWRITE_FONT_WEIGHT weight,
                                    D2D1_COLOR_F color,
                                    float maxWidthPx = 600.0f) {
    TextSurfaceResult res;
    if (!g_gfx.dwriteFactory || !g_gfx.compGraphics || text.empty()) {
        return res;
    }

    winrt::com_ptr<IDWriteTextFormat> fmt;
    HRESULT hr =
        g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                              DWRITE_FONT_STRETCH_NORMAL, sizePx, L"", fmt.put());
    if (FAILED(hr) || !fmt) {
        return res;
    }
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
    if (SUCCEEDED(g_gfx.dwriteFactory->CreateEllipsisTrimmingSign(fmt.get(), ellipsis.put()))) {
        fmt->SetTrimming(&trim, ellipsis.get());
    }

    winrt::com_ptr<IDWriteTextLayout> layout;
    hr = g_gfx.dwriteFactory->CreateTextLayout(text.data(), static_cast<UINT32>(text.size()), fmt.get(), maxWidthPx,
                                               sizePx * 2.0f, layout.put());
    if (FAILED(hr) || !layout) {
        return res;
    }

    DWRITE_TEXT_METRICS metrics{};
    if (FAILED(layout->GetMetrics(&metrics))) {
        return res;
    }

    res.widthPx = std::ceil(std::min(metrics.widthIncludingTrailingWhitespace, maxWidthPx)) + 2.0f;
    res.heightPx = std::ceil(metrics.height) + 2.0f;
    res.surface = CreateDrawingSurface(res.widthPx, res.heightPx);
    if (!res.surface) {
        return res;
    }

    DrawCompositionSurface(res.surface, [&](ID2D1DeviceContext* dc) {
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        if (SUCCEEDED(dc->CreateSolidColorBrush(color, brush.put()))) {
            dc->DrawTextLayout(D2D1::Point2F(1.0f, 1.0f), layout.get(), brush.get());
        }
    });
    return res;
}

bool IsRecycleBinNonEmpty() {
    SHQUERYRBINFO info{.cbSize = sizeof(info)};
    if (SUCCEEDED(SHQueryRecycleBinW(nullptr, &info))) {
        return info.i64NumItems > 0;
    }
    return false;
}

std::wstring GetExplorerExePath() {
    WCHAR winDir[MAX_PATH]{};
    if (GetWindowsDirectoryW(winDir, ARRAYSIZE(winDir))) {
        return std::wstring(winDir) + L"\\explorer.exe";
    }
    return L"C:\\Windows\\explorer.exe";
}

winrt::com_ptr<IWICBitmapSource> ConvertWicToPbgra(IWICBitmapSource* src) {
    if (!src || !g_gfx.wicFactory) {
        return nullptr;
    }
    winrt::com_ptr<IWICFormatConverter> conv;
    if (FAILED(g_gfx.wicFactory->CreateFormatConverter(conv.put()))) {
        return nullptr;
    }
    if (FAILED(conv->Initialize(src, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0f,
                                WICBitmapPaletteTypeCustom))) {
        return nullptr;
    }
    winrt::com_ptr<IWICBitmapSource> out;
    conv->QueryInterface(IID_PPV_ARGS(out.put()));
    return out;
}

winrt::com_ptr<IWICBitmapSource> LoadWicBitmapFromHBitmap(HBITMAP hbmp) {
    if (!hbmp || !g_gfx.wicFactory) {
        return nullptr;
    }
    winrt::com_ptr<IWICBitmap> wicBmp;
    if (FAILED(g_gfx.wicFactory->CreateBitmapFromHBITMAP(hbmp, nullptr, WICBitmapUseAlpha, wicBmp.put()))) {
        return nullptr;
    }
    UINT w = 0, h = 0;
    if (SUCCEEDED(wicBmp->GetSize(&w, &h)) && w > 0 && h > 0) {
        WICRect rc{0, 0, static_cast<INT>(w), static_cast<INT>(h)};
        winrt::com_ptr<IWICBitmapLock> lock;
        if (SUCCEEDED(wicBmp->Lock(&rc, WICBitmapLockRead, lock.put()))) {
            UINT bufSz = 0;
            BYTE* ptr = nullptr;
            if (SUCCEEDED(lock->GetDataPointer(&bufSz, &ptr)) && ptr) {
                bool anyAlpha = false;
                for (UINT i = 3; i < bufSz; i += 4) {
                    if (ptr[i] != 0) {
                        anyAlpha = true;
                        break;
                    }
                }
                lock = nullptr;
                if (!anyAlpha) {
                    wicBmp = nullptr;
                    if (FAILED(g_gfx.wicFactory->CreateBitmapFromHBITMAP(hbmp, nullptr, WICBitmapIgnoreAlpha,
                                                                         wicBmp.put()))) {
                        return nullptr;
                    }
                }
            }
        }
    }
    return ConvertWicToPbgra(wicBmp.get());
}

winrt::com_ptr<IWICBitmapSource> LoadWicBitmapFromHIcon(HICON hicon) {
    if (!hicon || !g_gfx.wicFactory) {
        return nullptr;
    }
    winrt::com_ptr<IWICBitmap> wicBmp;
    if (FAILED(g_gfx.wicFactory->CreateBitmapFromHICON(hicon, wicBmp.put()))) {
        return nullptr;
    }
    return ConvertWicToPbgra(wicBmp.get());
}

winrt::com_ptr<IWICBitmapSource> LoadShellItemIcon(IShellItem* item, int sizePx = 256) {
    if (!item) {
        return nullptr;
    }
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(factory.put())))) {
        return nullptr;
    }
    HBITMAP hbmp = nullptr;
    HRESULT hr = factory->GetImage(SIZE{sizePx, sizePx}, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbmp);
    if (FAILED(hr) || !hbmp) {
        return nullptr;
    }
    auto res = LoadWicBitmapFromHBitmap(hbmp);
    DeleteObject(hbmp);
    return res;
}

winrt::com_ptr<IWICBitmapSource> LoadIconFromPath(const std::wstring& path, int sizePx = 256) {
    if (path.empty()) {
        return nullptr;
    }
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(item.put())))) {
        if (auto bmp = LoadShellItemIcon(item.get(), sizePx)) {
            return bmp;
        }
    }
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) && sfi.hIcon) {
        auto bmp = LoadWicBitmapFromHIcon(sfi.hIcon);
        DestroyIcon(sfi.hIcon);
        return bmp;
    }
    return nullptr;
}

struct WindowIdentity {
    std::wstring aumid;
    std::wstring exePath;
    std::wstring normPath;
    std::wstring displayName;
    bool isExplorerCabinet = false;
};

struct WindowTrackerState {
    std::unordered_map<HWND, WindowIdentity> identityCache;
};
WindowTrackerState g_tracker;

std::wstring GetFileDescriptionFromPath(const std::wstring& path) {
    if (path.empty()) {
        return {};
    }
    DWORD dummy = 0;
    DWORD sz = GetFileVersionInfoSizeW(path.c_str(), &dummy);
    if (sz > 0) {
        std::vector<BYTE> buf(sz);
        if (GetFileVersionInfoW(path.c_str(), 0, sz, buf.data())) {
            struct LangCp {
                WORD lang;
                WORD cp;
            };
            LangCp* trans = nullptr;
            UINT transLen = 0;
            WCHAR query[128]{};
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", reinterpret_cast<void**>(&trans), &transLen) &&
                trans && transLen >= sizeof(LangCp)) {
                swprintf_s(query, L"\\StringFileInfo\\%04x%04x\\FileDescription", trans[0].lang, trans[0].cp);
                PWSTR desc = nullptr;
                UINT descLen = 0;
                if (VerQueryValueW(buf.data(), query, reinterpret_cast<void**>(&desc), &descLen) && desc && descLen > 1 &&
                    *desc) {
                    return desc;
                }
            }
            PWSTR desc = nullptr;
            UINT descLen = 0;
            if (VerQueryValueW(buf.data(), L"\\StringFileInfo\\040904b0\\FileDescription",
                               reinterpret_cast<void**>(&desc), &descLen) &&
                desc && descLen > 1 && *desc) {
                return desc;
            }
        }
    }
    const wchar_t* fname = PathFindFileNameW(path.c_str());
    std::wstring stem = fname ? fname : path;
    size_t dot = stem.find_last_of(L'.');
    if (dot != std::wstring::npos) {
        stem.resize(dot);
    }
    return stem;
}

std::wstring GetDisplayNameForAumid(const std::wstring& aumid) {
    if (aumid.empty()) {
        return {};
    }
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemInKnownFolder(kFolderIdAppsFolder, 0, aumid.c_str(), IID_PPV_ARGS(item.put())))) {
        PWSTR name = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name) {
            std::wstring out = name;
            CoTaskMemFree(name);
            return out;
        }
    }
    return {};
}

std::wstring GetWindowPropAumid(HWND hwnd) {
    winrt::com_ptr<IPropertyStore> ps;
    if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(ps.put()))) || !ps) {
        return {};
    }
    PROPVARIANT pv{};
    PropVariantInit(&pv);
    std::wstring res;
    if (SUCCEEDED(ps->GetValue(kPkeyAppUserModelId, &pv))) {
        if (pv.vt == VT_LPWSTR && pv.pwszVal) {
            res = pv.pwszVal;
        }
        PropVariantClear(&pv);
    }
    return res;
}

std::wstring GetProcessExePath(DWORD pid) {
    if (!pid) {
        return {};
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return {};
    }
    WCHAR buf[MAX_PATH * 2]{};
    DWORD len = ARRAYSIZE(buf);
    std::wstring res;
    if (QueryFullProcessImageNameW(hProc, 0, buf, &len) && len > 0) {
        res.assign(buf, len);
    }
    CloseHandle(hProc);
    return res;
}

std::wstring GetProcessAumid(DWORD pid) {
    if (!pid) {
        return {};
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return {};
    }
    UINT32 len = 0;
    std::wstring res;
    LONG rc = GetApplicationUserModelId(hProc, &len, nullptr);
    if (rc == ERROR_INSUFFICIENT_BUFFER && len > 1) {
        res.resize(len);
        if (GetApplicationUserModelId(hProc, &len, res.data()) == ERROR_SUCCESS) {
            res.resize(wcslen(res.c_str()));
        } else {
            res.clear();
        }
    }
    CloseHandle(hProc);
    return res;
}

struct CoreWindowChildCtx {
    DWORD framePid;
    DWORD foundPid;
};

BOOL CALLBACK FindCoreWindowChildProc(HWND child, LPARAM lp) {
    auto* c = reinterpret_cast<CoreWindowChildCtx*>(lp);
    WCHAR cls[64]{};
    if (GetClassNameW(child, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(child, &pid);
        if (pid && pid != c->framePid) {
            c->foundPid = pid;
            return FALSE;
        }
    }
    return TRUE;
}

DWORD FindCoreWindowChildPid(HWND frameHwnd, DWORD framePid) {
    CoreWindowChildCtx ctx{framePid, 0};
    EnumChildWindows(frameHwnd, FindCoreWindowChildProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.foundPid;
}

WindowIdentity ResolveWindowIdentity(HWND hwnd) {
    if (auto it = g_tracker.identityCache.find(hwnd); it != g_tracker.identityCache.end()) {
        return it->second;
    }

    WindowIdentity id;
    WCHAR cls[96]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));

    if (_wcsicmp(cls, L"CabinetWClass") == 0) {
        id.isExplorerCabinet = true;
        id.exePath = GetExplorerExePath();
        id.normPath = NormalizePath(id.exePath);
        id.displayName = L"File Explorer";
        g_tracker.identityCache[hwnd] = id;
        return id;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    DWORD targetPid = pid;

    id.aumid = GetWindowPropAumid(hwnd);

    if (_wcsicmp(cls, L"ApplicationFrameWindow") == 0) {
        DWORD childPid = FindCoreWindowChildPid(hwnd, pid);
        if (childPid) {
            targetPid = childPid;
        }
    }

    if (id.aumid.empty() && targetPid) {
        id.aumid = GetProcessAumid(targetPid);
    }
    if (targetPid) {
        id.exePath = GetProcessExePath(targetPid);
        id.normPath = NormalizePath(id.exePath);
    }

    if (!id.aumid.empty()) {
        id.displayName = GetDisplayNameForAumid(id.aumid);
    }
    if (id.displayName.empty() && !id.exePath.empty()) {
        id.displayName = GetFileDescriptionFromPath(id.exePath);
    }
    if (id.displayName.empty()) {
        WCHAR title[128]{};
        if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) > 0) {
            id.displayName = title;
        } else {
            id.displayName = L"Application";
        }
    }

    if (!(_wcsicmp(cls, L"ApplicationFrameWindow") == 0 && id.aumid.empty() && targetPid == pid)) {
        g_tracker.identityCache[hwnd] = id;
    }
    return id;
}

void ShowInFileExplorer(const std::wstring& path) {
    if (path.empty()) {
        return;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        CoTaskMemFree(pidl);
    }
}

void ActivateWindowForce(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }
    if (!SetForegroundWindow(hwnd)) {
        SwitchToThisWindow(hwnd, TRUE);
    }
}

void ShowAllItemWindows(const std::vector<HWND>& hwnds, HWND lastActive) {
    HWND primary = (lastActive && IsWindow(lastActive)) ? lastActive : (hwnds.empty() ? nullptr : hwnds.front());
    for (HWND h : hwnds) {
        if (h != primary && IsWindow(h)) {
            if (IsIconic(h)) {
                ShowWindow(h, SW_RESTORE);
            }
            SetWindowPos(h, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
    if (primary) {
        ActivateWindowForce(primary);
    }
}

std::wstring GetWindowDisplayTitle(HWND hwnd) {
    WCHAR buf[128]{};
    if (IsWindow(hwnd) && GetWindowTextW(hwnd, buf, ARRAYSIZE(buf)) > 0) {
        return buf;
    }
    return L"Window";
}

struct MenuEntry {
    enum class Type { Action, Separator, Submenu };
    Type type = Type::Action;
    std::wstring label;
    bool checked = false;
    bool enabled = true;
    std::function<void()> onClick;
    std::vector<MenuEntry> submenu;
};

struct MenuRowVisual {
    float top = 0.0f;
    float height = 0.0f;
    wuc::SpriteVisual labelNormalVisual{nullptr};
    wuc::SpriteVisual labelHoverVisual{nullptr};
    wuc::SpriteVisual shortcutNormalVisual{nullptr};
    wuc::SpriteVisual shortcutHoverVisual{nullptr};
    wuc::SpriteVisual checkNormalVisual{nullptr};
    wuc::SpriteVisual checkHoverVisual{nullptr};
    wuc::SpriteVisual arrowNormalVisual{nullptr};
    wuc::SpriteVisual arrowHoverVisual{nullptr};
    wuc::SpriteVisual sepVisual{nullptr};
};

struct GlassMenuPopup {
    HWND hwnd = nullptr;
    bool open = false;
    bool isSubmenu = false;
    int hoveredRow = -1;
    int openSubForRow = -1;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
    std::vector<MenuEntry> entries;
    std::vector<MenuRowVisual> rows;

    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};
    wuc::ContainerVisual glassContainer{nullptr};
    wuc::CompositionPathGeometry glassClipGeom{nullptr};
    wuc::SpriteVisual backdropVisual{nullptr};
    wuc::SpriteVisual tintVisual{nullptr};
    wuc::SpriteVisual sheenVisual{nullptr};
    wuc::SpriteVisual hoverVisual{nullptr};
    wuc::ContainerVisual itemsLayer{nullptr};

    void DestroyVisuals() {
        rows.clear();
        entries.clear();
        itemsLayer = nullptr;
        hoverVisual = nullptr;
        sheenVisual = nullptr;
        tintVisual = nullptr;
        backdropVisual = nullptr;
        glassClipGeom = nullptr;
        glassContainer = nullptr;
        root = nullptr;
        target = nullptr;
        hoveredRow = -1;
        openSubForRow = -1;
        open = false;
    }

    void CloseWindow() {
        DestroyVisuals();
        if (hwnd) {
            ShowWindow(hwnd, SW_HIDE);
            DestroyWindow(hwnd);
            hwnd = nullptr;
        }
    }
};

struct MenuManagerState {
    GlassMenuPopup mainPopup;
    GlassMenuPopup subPopup;
    std::function<void()> pendingAction;
};

MenuManagerState g_menus;
constexpr WCHAR kMenuClassName[] = L"LiquidDeckMenuWnd";

void OnFinderBarMenuClosed();

void CloseAllMenus() {
    g_menus.subPopup.CloseWindow();
    g_menus.mainPopup.CloseWindow();
    OnFinderBarMenuClosed();
}

void PostDeferredDockAction(std::function<void()> fn) {
    g_menus.pendingAction = std::move(fn);
    if (g_dock.hwnd) {
        PostMessageW(g_dock.hwnd, kWmAppDeferredAction, 0, 0);
    }
}

void OpenWindhawkUi() {
    WCHAR selfPath[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, selfPath, ARRAYSIZE(selfPath)) > 0) {
        ShellExecuteW(nullptr, L"open", selfPath, nullptr, nullptr, SW_SHOWNORMAL);
    }
}

bool OpenGlassMenuPopup(GlassMenuPopup& popup,
                        std::vector<MenuEntry> entries,
                        POINT anchorScreen,
                        bool alignAbove,
                        bool isSubmenu);

void UpdateMenuHoverState(GlassMenuPopup& popup, int newRow) {
    if (newRow == popup.hoveredRow) {
        return;
    }
    int oldRow = popup.hoveredRow;
    popup.hoveredRow = newRow;

    auto setRowHovered = [&](int idx, bool hov) {
        if (idx < 0 || idx >= static_cast<int>(popup.rows.size())) {
            return;
        }
        auto& r = popup.rows[idx];
        if (r.labelNormalVisual) {
            r.labelNormalVisual.IsVisible(!hov);
        }
        if (r.labelHoverVisual) {
            r.labelHoverVisual.IsVisible(hov);
        }
        if (r.shortcutNormalVisual) {
            r.shortcutNormalVisual.IsVisible(!hov);
        }
        if (r.shortcutHoverVisual) {
            r.shortcutHoverVisual.IsVisible(hov);
        }
        if (r.checkNormalVisual) {
            r.checkNormalVisual.IsVisible(!hov);
        }
        if (r.checkHoverVisual) {
            r.checkHoverVisual.IsVisible(hov);
        }
        if (r.arrowNormalVisual) {
            r.arrowNormalVisual.IsVisible(!hov);
        }
        if (r.arrowHoverVisual) {
            r.arrowHoverVisual.IsVisible(hov);
        }
    };

    setRowHovered(oldRow, false);

    bool validHover = newRow >= 0 && newRow < static_cast<int>(popup.entries.size()) &&
                      popup.entries[newRow].type != MenuEntry::Type::Separator && popup.entries[newRow].enabled;

    if (validHover) {
        setRowHovered(newRow, true);
        if (popup.hoverVisual) {
            const float s = g_dock.scale;
            const float padX = 5.0f * s;
            const auto& rv = popup.rows[newRow];
            popup.hoverVisual.Offset({padX, rv.top, 0.0f});
            popup.hoverVisual.Size({std::max(1.0f, popup.widthPx - padX * 2.0f), rv.height});
            popup.hoverVisual.IsVisible(true);
        }
    } else if (popup.hoverVisual) {
        popup.hoverVisual.IsVisible(false);
    }

    if (!popup.isSubmenu) {
        if (validHover && popup.entries[newRow].type == MenuEntry::Type::Submenu &&
            !popup.entries[newRow].submenu.empty()) {
            if (popup.openSubForRow != newRow) {
                RECT rc{};
                GetWindowRect(popup.hwnd, &rc);
                POINT anchor{rc.right - static_cast<LONG>(4.0f * g_dock.scale),
                             rc.top + static_cast<LONG>(popup.rows[newRow].top) - static_cast<LONG>(6.0f * g_dock.scale)};
                popup.openSubForRow = newRow;
                OpenGlassMenuPopup(g_menus.subPopup, popup.entries[newRow].submenu, anchor, false, true);
            }
        } else if (popup.openSubForRow != -1) {
            popup.openSubForRow = -1;
            g_menus.subPopup.CloseWindow();
        }
    }
}

void ActivateMenuEntry(GlassMenuPopup& popup, int idx) {
    if (idx < 0 || idx >= static_cast<int>(popup.entries.size())) {
        return;
    }
    const auto& e = popup.entries[idx];
    if (!e.enabled || e.type == MenuEntry::Type::Separator) {
        return;
    }
    if (e.type == MenuEntry::Type::Submenu) {
        UpdateMenuHoverState(popup, idx);
        return;
    }
    auto cb = e.onClick;
    CloseAllMenus();
    if (cb) {
        PostDeferredDockAction(std::move(cb));
    }
}

void StepMenuSelection(GlassMenuPopup& popup, int dir) {
    if (popup.entries.empty()) {
        return;
    }
    int n = static_cast<int>(popup.entries.size());
    int cur = popup.hoveredRow;
    for (int step = 0; step < n; ++step) {
        cur = (cur + dir + n) % n;
        if (popup.entries[cur].type != MenuEntry::Type::Separator && popup.entries[cur].enabled) {
            UpdateMenuHoverState(popup, cur);
            return;
        }
    }
}

LRESULT CALLBACK GlassMenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        GlassMenuPopup* popup = (hwnd == g_menus.subPopup.hwnd)
                                    ? &g_menus.subPopup
                                    : ((hwnd == g_menus.mainPopup.hwnd) ? &g_menus.mainPopup : nullptr);

        switch (msg) {
            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE) {
                    HWND next = reinterpret_cast<HWND>(lParam);
                    if (next != g_menus.mainPopup.hwnd && next != g_menus.subPopup.hwnd) {
                        CloseAllMenus();
                    }
                }
                return 0;

            case WM_MOUSEMOVE:
                if (popup) {
                    float ly = static_cast<float>(static_cast<short>(HIWORD(lParam)));
                    int hit = -1;
                    for (size_t i = 0; i < popup->rows.size(); ++i) {
                        if (ly >= popup->rows[i].top && ly < popup->rows[i].top + popup->rows[i].height) {
                            hit = static_cast<int>(i);
                            break;
                        }
                    }
                    UpdateMenuHoverState(*popup, hit);
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                }
                return 0;

            case WM_MOUSELEAVE:
                if (popup) {
                    if (popup->isSubmenu || popup->openSubForRow == -1) {
                        UpdateMenuHoverState(*popup, -1);
                    }
                }
                return 0;

            case WM_LBUTTONUP:
                if (popup) {
                    float ly = static_cast<float>(static_cast<short>(HIWORD(lParam)));
                    for (size_t i = 0; i < popup->rows.size(); ++i) {
                        if (ly >= popup->rows[i].top && ly < popup->rows[i].top + popup->rows[i].height) {
                            ActivateMenuEntry(*popup, static_cast<int>(i));
                            break;
                        }
                    }
                }
                return 0;

            case WM_KEYDOWN:
                if (popup) {
                    GlassMenuPopup& active =
                        (g_menus.subPopup.open && !popup->isSubmenu && g_menus.subPopup.hoveredRow >= 0)
                            ? g_menus.subPopup
                            : *popup;
                    if (wParam == VK_ESCAPE) {
                        CloseAllMenus();
                    } else if (wParam == VK_DOWN) {
                        StepMenuSelection(active, +1);
                    } else if (wParam == VK_UP) {
                        StepMenuSelection(active, -1);
                    } else if (wParam == VK_RIGHT && !active.isSubmenu && g_menus.subPopup.open) {
                        StepMenuSelection(g_menus.subPopup, +1);
                    } else if (wParam == VK_LEFT && g_menus.subPopup.open) {
                        g_menus.mainPopup.openSubForRow = -1;
                        g_menus.subPopup.CloseWindow();
                    } else if (wParam == VK_RETURN) {
                        if (active.hoveredRow >= 0) {
                            ActivateMenuEntry(active, active.hoveredRow);
                        }
                    }
                }
                return 0;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"GlassMenuWndProc WinRT error: 0x%08X", (unsigned)e.code());
    } catch (...) {
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool OpenGlassMenuPopup(GlassMenuPopup& popup,
                        std::vector<MenuEntry> entries,
                        POINT anchorScreen,
                        bool alignAbove,
                        bool isSubmenu) {
    popup.CloseWindow();
    if (entries.empty() || !g_gfx.compositor || !g_dock.hostBackdrop) {
        return false;
    }

    static bool s_classReg = false;
    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OpenGlassMenuPopup), &hSelf);
    if (!s_classReg) {
        WNDCLASSEXW wc{
            .cbSize = sizeof(wc),
            .lpfnWndProc = GlassMenuWndProc,
            .hInstance = hSelf,
            .hCursor = LoadCursorW(nullptr, IDC_ARROW),
            .lpszClassName = kMenuClassName,
        };
        RegisterClassExW(&wc);
        s_classReg = true;
    }

    const float s = g_dock.scale;
    const bool dark = g_dock.darkMode;
    const float padV = 6.0f * s;
    const float rowH = 26.0f * s;
    const float sepH = 9.0f * s;
    const float checkCol = 18.0f * s;
    const float arrowCol = 18.0f * s;
    const float sidePad = 10.0f * s;
    const float fontSize = 13.0f * s;
    const float corner = std::min(22.f, g_settings.popupRadius * .75f) * s;

    auto normalCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.94f) : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.94f);
    auto disabledCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.36f) : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.36f);
    auto shortcutCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.48f) : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.48f);
    auto hoverCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f);
    auto hoverShortcutCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.80f);

    struct BuiltRow {
        TextSurfaceResult labelNorm;
        TextSurfaceResult labelHov;
        TextSurfaceResult shortcutNorm;
        TextSurfaceResult shortcutHov;
        TextSurfaceResult checkNorm;
        TextSurfaceResult checkHov;
        TextSurfaceResult arrowNorm;
        TextSurfaceResult arrowHov;
        float top = 0.0f;
        float height = 0.0f;
    };
    std::vector<BuiltRow> built(entries.size());
    float maxTextW = 120.0f * s;
    float maxShortcutW = 0.0f;
    float y = padV;

    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& e = entries[i];
        built[i].top = y;
        if (e.type == MenuEntry::Type::Separator) {
            built[i].height = sepH;
            y += sepH;
            continue;
        }
        built[i].height = rowH;
        y += rowH;

        std::wstring mainText = e.label;
        std::wstring shortcutText;
        size_t tabPos = e.label.find(L'\t');
        if (tabPos != std::wstring::npos) {
            mainText = e.label.substr(0, tabPos);
            shortcutText = e.label.substr(tabPos + 1);
        }

        D2D1_COLOR_F col = e.enabled ? normalCol : disabledCol;
        built[i].labelNorm = RenderTextSurface(mainText, fontSize, DWRITE_FONT_WEIGHT_NORMAL, col, 260.0f * s);
        maxTextW = std::max(maxTextW, built[i].labelNorm.widthPx);
        if (e.enabled) {
            built[i].labelHov = RenderTextSurface(mainText, fontSize, DWRITE_FONT_WEIGHT_NORMAL, hoverCol, 260.0f * s);
        }
        if (!shortcutText.empty()) {
            D2D1_COLOR_F scol = e.enabled ? shortcutCol : disabledCol;
            built[i].shortcutNorm =
                RenderTextSurface(shortcutText, fontSize * 0.92f, DWRITE_FONT_WEIGHT_NORMAL, scol, 140.0f * s);
            maxShortcutW = std::max(maxShortcutW, built[i].shortcutNorm.widthPx);
            if (e.enabled) {
                built[i].shortcutHov = RenderTextSurface(shortcutText, fontSize * 0.92f, DWRITE_FONT_WEIGHT_NORMAL,
                                                         hoverShortcutCol, 140.0f * s);
            }
        }
        if (e.checked) {
            built[i].checkNorm = RenderTextSurface(L"\u2713", fontSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, col, 24.0f * s);
            if (e.enabled) {
                built[i].checkHov =
                    RenderTextSurface(L"\u2713", fontSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, hoverCol, 24.0f * s);
            }
        }
        if (e.type == MenuEntry::Type::Submenu) {
            built[i].arrowNorm =
                RenderTextSurface(L"\u203A", fontSize * 1.15f, DWRITE_FONT_WEIGHT_MEDIUM, col, 24.0f * s);
            if (e.enabled) {
                built[i].arrowHov =
                    RenderTextSurface(L"\u203A", fontSize * 1.15f, DWRITE_FONT_WEIGHT_MEDIUM, hoverCol, 24.0f * s);
            }
        }
    }
    float totalH = y + padV;
    float shortcutGap = (maxShortcutW > 0.0f) ? (18.0f * s + maxShortcutW) : 0.0f;
    float totalW = std::ceil(sidePad + checkCol + maxTextW + std::max(arrowCol, shortcutGap) + sidePad);
    totalH = std::ceil(totalH);

    const RECT& mr = g_dock.monitorRect;
    int px = anchorScreen.x;
    int py = alignAbove ? (anchorScreen.y - static_cast<int>(totalH)) : anchorScreen.y;
    if (isSubmenu && px + static_cast<int>(totalW) > mr.right - 6) {
        RECT pr{};
        if (g_menus.mainPopup.hwnd && GetWindowRect(g_menus.mainPopup.hwnd, &pr)) {
            px = pr.left - static_cast<int>(totalW) + static_cast<int>(4.0f * s);
        }
    }
    px = std::clamp(px, static_cast<int>(mr.left + 6),
                    std::max(static_cast<int>(mr.left + 6), static_cast<int>(mr.right - totalW - 6)));
    py = std::clamp(py, static_cast<int>(mr.top + 6),
                    std::max(static_cast<int>(mr.top + 6), static_cast<int>(mr.bottom - totalH - 6)));

    DWORD exStyle =
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | (isSubmenu ? WS_EX_NOACTIVATE : 0);
    popup.hwnd = CreateWindowExW(exStyle, kMenuClassName, L"", WS_POPUP, px, py, static_cast<int>(totalW),
                                 static_cast<int>(totalH), nullptr, nullptr, hSelf, nullptr);
    if (!popup.hwnd) {
        return false;
    }
    SetLayeredWindowAttributes(popup.hwnd, 0, 255, LWA_ALPHA);
    const BOOL hostBackdropAttr = TRUE;
    DwmSetWindowAttribute(popup.hwnd, kDwmUseHostBackdropBrush, &hostBackdropAttr, sizeof(hostBackdropAttr));

    auto& c = g_gfx.compositor;
    auto desktopInterop = c.as<ICompositorDesktopInteropLocal>();
    if (FAILED(desktopInterop->CreateDesktopWindowTarget(popup.hwnd, TRUE, winrt::put_abi(popup.target))) ||
        !popup.target) {
        popup.CloseWindow();
        return false;
    }

    popup.isSubmenu = isSubmenu;
    popup.widthPx = totalW;
    popup.heightPx = totalH;
    popup.entries = std::move(entries);
    popup.open = true;

    popup.root = c.CreateContainerVisual();
    popup.target.Root(popup.root);

    popup.glassContainer = c.CreateContainerVisual();
    popup.glassContainer.Size({totalW, totalH});
    popup.glassClipGeom = c.CreatePathGeometry();
    if (auto path = MakeCompositionSquirclePath(0, 0, totalW, totalH, corner)) {
        popup.glassClipGeom.Path(path);
    }
    popup.glassContainer.Clip(c.CreateGeometricClip(popup.glassClipGeom));
    popup.root.Children().InsertAtTop(popup.glassContainer);

    float blurPx = 16.f * s;
    auto backdropBrush = CreateLiquidGlassBackdropBrush(c, g_dock.hostBackdrop, blurPx, dark ? 1.50f : 1.35f);
    popup.backdropVisual = c.CreateSpriteVisual();
    popup.backdropVisual.Size({totalW, totalH});
    popup.backdropVisual.Brush(backdropBrush);
    popup.glassContainer.Children().InsertAtTop(popup.backdropVisual);

    popup.tintVisual = c.CreateSpriteVisual();
    popup.tintVisual.Size({totalW, totalH});
    popup.tintVisual.Brush(c.CreateColorBrush(dark ? winrt::Windows::UI::Color{184, 24, 24, 30}
                                                   : winrt::Windows::UI::Color{198, 248, 248, 252}));
    popup.glassContainer.Children().InsertAtTop(popup.tintVisual);

    auto sheenBrush = c.CreateLinearGradientBrush();
    sheenBrush.MappingMode(wuc::CompositionMappingMode::Absolute);
    sheenBrush.StartPoint({0.0f, 0.0f});
    sheenBrush.EndPoint({0.0f, totalH * 0.55f});
    sheenBrush.ColorStops().Append(c.CreateColorGradientStop(
        0.0f, winrt::Windows::UI::Color{static_cast<uint8_t>(dark ? 0x1E : 0x36), 255, 255, 255}));
    sheenBrush.ColorStops().Append(c.CreateColorGradientStop(1.0f, winrt::Windows::UI::Color{0, 255, 255, 255}));
    popup.sheenVisual = c.CreateSpriteVisual();
    popup.sheenVisual.Size({totalW, totalH});
    popup.sheenVisual.Brush(sheenBrush);
    popup.glassContainer.Children().InsertAtTop(popup.sheenVisual);

    auto acc = GetAccentColor();
    popup.hoverVisual = c.CreateSpriteVisual();
    popup.hoverVisual.Brush(c.CreateColorBrush(winrt::Windows::UI::Color{230, acc.R, acc.G, acc.B}));
    auto hoverClip = c.CreateRoundedRectangleGeometry();
    hoverClip.Size({std::max(1.0f, totalW - 10.0f * s), rowH});
    hoverClip.CornerRadius({6.0f * s, 6.0f * s});
    popup.hoverVisual.Clip(c.CreateGeometricClip(hoverClip));
    popup.hoverVisual.IsVisible(false);
    popup.glassContainer.Children().InsertAtTop(popup.hoverVisual);

    popup.itemsLayer = c.CreateContainerVisual();
    popup.itemsLayer.Size({totalW, totalH});
    popup.glassContainer.Children().InsertAtTop(popup.itemsLayer);

    auto makeTextSprite = [&](const TextSurfaceResult& ts, float x, float yPos, bool visible) -> wuc::SpriteVisual {
        if (!ts.surface) {
            return nullptr;
        }
        auto br = c.CreateSurfaceBrush(ts.surface);
        br.Stretch(wuc::CompositionStretch::Fill);
        auto sp = c.CreateSpriteVisual();
        sp.Brush(br);
        sp.Offset({x, yPos, 0.0f});
        sp.Size({ts.widthPx, ts.heightPx});
        sp.IsVisible(visible);
        popup.itemsLayer.Children().InsertAtTop(sp);
        return sp;
    };

    popup.rows.resize(popup.entries.size());
    for (size_t i = 0; i < popup.entries.size(); ++i) {
        auto& rv = popup.rows[i];
        const auto& b = built[i];
        rv.top = b.top;
        rv.height = b.height;

        if (popup.entries[i].type == MenuEntry::Type::Separator) {
            rv.sepVisual = c.CreateSpriteVisual();
            rv.sepVisual.Brush(c.CreateColorBrush(dark ? winrt::Windows::UI::Color{44, 255, 255, 255}
                                                       : winrt::Windows::UI::Color{36, 0, 0, 0}));
            float lineH = std::max(1.0f, std::round(1.0f * s));
            rv.sepVisual.Offset({sidePad + 2.0f * s, b.top + (b.height - lineH) * 0.5f, 0.0f});
            rv.sepVisual.Size({std::max(1.0f, totalW - (sidePad + 2.0f * s) * 2.0f), lineH});
            popup.itemsLayer.Children().InsertAtTop(rv.sepVisual);
            continue;
        }

        float textY = b.top + (b.height - b.labelNorm.heightPx) * 0.5f;
        rv.labelNormalVisual = makeTextSprite(b.labelNorm, sidePad + checkCol, textY, true);
        rv.labelHoverVisual = makeTextSprite(b.labelHov, sidePad + checkCol, textY, false);

        if (b.checkNorm.surface) {
            float cy = b.top + (b.height - b.checkNorm.heightPx) * 0.5f;
            rv.checkNormalVisual = makeTextSprite(b.checkNorm, sidePad + 2.0f * s, cy, true);
            rv.checkHoverVisual = makeTextSprite(b.checkHov, sidePad + 2.0f * s, cy, false);
        }
        if (b.shortcutNorm.surface) {
            float sy = b.top + (b.height - b.shortcutNorm.heightPx) * 0.5f;
            float sx = totalW - sidePad - b.shortcutNorm.widthPx - 2.0f * s;
            rv.shortcutNormalVisual = makeTextSprite(b.shortcutNorm, sx, sy, true);
            rv.shortcutHoverVisual = makeTextSprite(b.shortcutHov, sx, sy, false);
        }
        if (b.arrowNorm.surface) {
            float ay = b.top + (b.height - b.arrowNorm.heightPx) * 0.5f;
            float ax = totalW - sidePad - b.arrowNorm.widthPx - 2.0f * s;
            rv.arrowNormalVisual = makeTextSprite(b.arrowNorm, ax, ay, true);
            rv.arrowHoverVisual = makeTextSprite(b.arrowHov, ax, ay, false);
        }
    }

    ShowWindow(popup.hwnd, isSubmenu ? SW_SHOWNOACTIVATE : SW_SHOW);
    if (!isSubmenu) {
        SetForegroundWindow(popup.hwnd);
    }
    return true;
}

struct TrayNID32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};

struct TrayIpcMsg {
    DWORD signature;  // 0x34753423
    DWORD message;    // NIM_ADD / NIM_MODIFY / NIM_DELETE / NIM_SETVERSION
    TrayNID32 nid;
};

constexpr WCHAR kTrayClientClassName[] = L"LiquidDeckTrayClient";
constexpr ULONG_PTR kTrayIpcFwd = 0x4D443237;    // 'MD27'
constexpr ULONG_PTR kTrayIpcHello = 0x4D443238;  // 'MD28'

struct MirroredTrayIcon {
    HWND ownerHwnd = nullptr;
    UINT uID = 0;
    GUID guid{};
    bool hasGuid = false;
    UINT callbackMsg = 0;
    HICON hIcon = nullptr;
    std::wstring tip;
    bool hidden = false;
    UINT version = 0;
    DWORD pid = 0;
};

namespace ExplorerTrayHost {
HHOOK g_hook = nullptr;
HWND g_shellTray = nullptr;
HANDLE g_stopEv = nullptr;
HANDLE g_wakeEv = nullptr;
HANDLE g_thread = nullptr;
volatile LONG g_hookBusy = 0;
SRWLOCK g_queueLock = SRWLOCK_INIT;
std::vector<std::vector<BYTE>> g_queue;

LRESULT CALLBACK CallWndProcHook(int code, WPARAM wp, LPARAM lp) {
    InterlockedIncrement(&g_hookBusy);
    if (code == HC_ACTION) {
        auto* cwp = reinterpret_cast<CWPSTRUCT*>(lp);
        if (cwp && cwp->message == WM_COPYDATA && cwp->hwnd == g_shellTray) {
            auto* cds = reinterpret_cast<COPYDATASTRUCT*>(cwp->lParam);
            if (cds && cds->dwData == 1 && cds->lpData && cds->cbData >= 8 &&
                *reinterpret_cast<const DWORD*>(cds->lpData) == 0x34753423u) {
                const BYTE* p = reinterpret_cast<const BYTE*>(cds->lpData);
                DWORD n = std::min<DWORD>(cds->cbData, static_cast<DWORD>(sizeof(TrayIpcMsg)));
                std::vector<BYTE> pkt(p, p + n);
                AcquireSRWLockExclusive(&g_queueLock);
                if (g_queue.size() < 2048) {
                    g_queue.push_back(std::move(pkt));
                }
                ReleaseSRWLockExclusive(&g_queueLock);
                if (g_wakeEv) {
                    SetEvent(g_wakeEv);
                }
            }
        }
    }
    LRESULT r = CallNextHookEx(nullptr, code, wp, lp);
    InterlockedDecrement(&g_hookBusy);
    return r;
}

bool SendToClient(HWND client, ULONG_PTR kind, const void* data, DWORD sz) {
    COPYDATASTRUCT cds{kind, sz, const_cast<void*>(data)};
    DWORD_PTR res = 0;
    return SendMessageTimeoutW(client, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG | SMTO_BLOCK, 800,
                               &res) != 0;
}

DWORD WINAPI HostThreadProc(LPVOID) {
    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&HostThreadProc), &hSelf);

    bool attachedLate = false;
    for (int i = 0; i < 240; ++i) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        DWORD tid = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
        if (tid && pid != GetCurrentProcessId())
            return 0;
        if (tray && tid && pid == GetCurrentProcessId()) {
            g_shellTray = tray;
            g_hook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndProcHook, hSelf, tid);
            attachedLate = (i == 0 && g_hook != nullptr);
            break;
        }
        if (WaitForSingleObject(g_stopEv, 500) == WAIT_OBJECT_0) {
            return 0;
        }
    }
    if (!g_hook) {
        return 0;
    }
    if (attachedLate) {
        if (UINT tbMsg = RegisterWindowMessageW(L"TaskbarCreated")) {
            PostMessageW(HWND_BROADCAST, tbMsg, 0, 0);
        }
    }

    struct CachedTrayIcon {
        bool hasAdd = false;
        bool hasGuid = false;
        TrayIpcMsg addMsg{};
        bool hasVersion = false;
        TrayIpcMsg verMsg{};
    };
    std::vector<CachedTrayIcon> cachedIcons;
    auto findCached = [&](const TrayIpcMsg& tm) -> std::vector<CachedTrayIcon>::iterator {
        bool tmHasGuid = (tm.nid.uFlags & NIF_GUID) != 0;
        return std::find_if(cachedIcons.begin(), cachedIcons.end(), [&](const CachedTrayIcon& e) {
            if (tmHasGuid && e.hasGuid && memcmp(&e.addMsg.nid.guidItem, &tm.nid.guidItem, sizeof(GUID)) == 0) {
                return true;
            }
            return e.addMsg.nid.hWnd == tm.nid.hWnd && e.addMsg.nid.uID == tm.nid.uID;
        });
    };

    HWND lastClient = nullptr;
    HANDLE hs[2] = {g_stopEv, g_wakeEv};
    for (;;) {
        DWORD w = WaitForMultipleObjects(2, hs, FALSE, 2000);
        if (w == WAIT_OBJECT_0) {
            break;
        }
        std::vector<std::vector<BYTE>> batch;
        AcquireSRWLockExclusive(&g_queueLock);
        batch.swap(g_queue);
        ReleaseSRWLockExclusive(&g_queueLock);
        for (const auto& pkt : batch) {
            if (pkt.size() < sizeof(DWORD) * 6) {
                continue;
            }
            TrayIpcMsg tm{};
            memcpy(&tm, pkt.data(), std::min(pkt.size(), sizeof(tm)));
            tm.nid.cbSize = sizeof(TrayNID32);
            auto it = findCached(tm);
            if (tm.message == NIM_DELETE) {
                if (it != cachedIcons.end()) {
                    cachedIcons.erase(it);
                }
            } else if (tm.message == NIM_ADD) {
                CachedTrayIcon entry;
                entry.hasAdd = true;
                entry.hasGuid = (tm.nid.uFlags & NIF_GUID) != 0;
                entry.addMsg = tm;
                entry.addMsg.message = NIM_ADD;
                if (it != cachedIcons.end()) {
                    *it = entry;
                } else {
                    cachedIcons.push_back(entry);
                }
            } else if (tm.message == NIM_MODIFY) {
                if (it == cachedIcons.end()) {
                    CachedTrayIcon entry;
                    entry.hasAdd = true;
                    entry.hasGuid = (tm.nid.uFlags & NIF_GUID) != 0;
                    entry.addMsg = tm;
                    entry.addMsg.message = NIM_ADD;
                    cachedIcons.push_back(entry);
                } else {
                    TrayNID32& d = it->addMsg.nid;
                    const TrayNID32& s = tm.nid;
                    d.uFlags |= s.uFlags;
                    if (s.uFlags & NIF_GUID) {
                        d.guidItem = s.guidItem;
                        it->hasGuid = true;
                    }
                    if (s.uFlags & NIF_MESSAGE) {
                        d.uCallbackMessage = s.uCallbackMessage;
                    }
                    if (s.uFlags & NIF_ICON) {
                        d.hIcon = s.hIcon;
                    }
                    if (s.uFlags & NIF_TIP) {
                        memcpy(d.szTip, s.szTip, sizeof(d.szTip));
                    }
                    if (s.uFlags & NIF_STATE) {
                        d.dwState = (d.dwState & ~s.dwStateMask) | (s.dwState & s.dwStateMask);
                        d.dwStateMask |= s.dwStateMask;
                    }
                }
            } else if (tm.message == NIM_SETVERSION) {
                if (it != cachedIcons.end()) {
                    it->hasVersion = true;
                    it->verMsg = tm;
                }
            }
        }
        HWND client = FindWindowExW(HWND_MESSAGE, nullptr, kTrayClientClassName, nullptr);
        bool replayed = false;
        if (client && client != lastClient) {
            SendToClient(client, kTrayIpcHello, nullptr, 0);
            for (const auto& entry : cachedIcons) {
                if (WaitForSingleObject(g_stopEv, 0) == WAIT_OBJECT_0) {
                    break;
                }
                if (entry.hasAdd) {
                    SendToClient(client, kTrayIpcFwd, &entry.addMsg, sizeof(TrayIpcMsg));
                }
                if (entry.hasVersion) {
                    SendToClient(client, kTrayIpcFwd, &entry.verMsg, sizeof(TrayIpcMsg));
                }
            }
            lastClient = client;
            replayed = true;
        }
        if (!client) {
            lastClient = nullptr;
            continue;
        }
        if (!replayed) {
            for (auto& pkt : batch) {
                if (WaitForSingleObject(g_stopEv, 0) == WAIT_OBJECT_0) {
                    break;
                }
                SendToClient(client, kTrayIpcFwd, pkt.data(), static_cast<DWORD>(pkt.size()));
            }
        }
    }
    return 0;
}

void UnhookSafe() {
    if (g_hook) {
        UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
    }
    while (InterlockedCompareExchange(&g_hookBusy, 0, 0) > 0) {
        Sleep(10);
    }
}

bool IsRunning() {
    return g_thread != nullptr;
}

BOOL Init() {
    if (g_thread != nullptr) {
        return TRUE;
    }
    if (Wh_GetIntSetting(L"finderBarShowTray") == 0) {
        return TRUE;
    }
    g_stopEv = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEv = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEv || !g_wakeEv) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, HostThreadProc, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void Uninit() {
    UnhookSafe();
    if (g_stopEv) {
        SetEvent(g_stopEv);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    UnhookSafe();
    if (g_stopEv) {
        CloseHandle(g_stopEv);
        g_stopEv = nullptr;
    }
    if (g_wakeEv) {
        CloseHandle(g_wakeEv);
        g_wakeEv = nullptr;
    }
    AcquireSRWLockExclusive(&g_queueLock);
    g_queue.clear();
    ReleaseSRWLockExclusive(&g_queueLock);
}
}  // namespace ExplorerTrayHost

struct SystemStatusSnapshot {
    std::wstring clockText;
    bool hasBattery = false;
    int batteryPct = 100;
    bool batteryCharging = false;
    bool batteryAc = true;
    int batteryRemainSec = -1;
    int netKind = 0;  // 0 = offline, 1 = Wi-Fi, 2 = Ethernet
    std::wstring wifiSsid;
    int wifiQuality = 100;
    bool hasAudio = false;
    int volumePct = 50;
    bool muted = false;
    bool hasBrightness = false;
    int brightnessPct = 80;
    int pollCounter = 0;
};

struct SystemComCache {
    HANDLE wlanHandle = nullptr;
    winrt::com_ptr<INetworkListManager> nlm;
    winrt::com_ptr<IMMDeviceEnumerator> mmEnum;

    void Shutdown() {
        mmEnum = nullptr;
        nlm = nullptr;
        if (wlanHandle) {
            WlanCloseHandle(wlanHandle, nullptr);
            wlanHandle = nullptr;
        }
    }
};

SystemComCache g_sysCom;

std::wstring Utf8BytesToWide(const char* s, int len) {
    if (!s || len <= 0) {
        return {};
    }
    int n = MultiByteToWideChar(CP_UTF8, 0, s, len, nullptr, 0);
    if (n <= 0) {
        return {};
    }
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, len, out.data(), n);
    return out;
}

winrt::com_ptr<IAudioEndpointVolume> GetMasterAudioEndpoint() {
    if (!g_sysCom.mmEnum) {
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(g_sysCom.mmEnum.put()));
    }
    if (!g_sysCom.mmEnum) {
        return nullptr;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(g_sysCom.mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, dev.put())) || !dev) {
        return nullptr;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, vol.put_void());
    return vol;
}

void PollAudioStatus(SystemStatusSnapshot& st) {
    auto vol = GetMasterAudioEndpoint();
    if (!vol) {
        return;
    }
    float scalar = 0.0f;
    BOOL mute = FALSE;
    if (SUCCEEDED(vol->GetMasterVolumeLevelScalar(&scalar))) {
        st.hasAudio = true;
        st.volumePct = std::clamp(static_cast<int>(std::lround(scalar * 100.0f)), 0, 100);
    }
    if (SUCCEEDED(vol->GetMute(&mute))) {
        st.muted = (mute != FALSE);
    }
}

void SetSystemVolumePct(int pct) {
    pct = std::clamp(pct, 0, 100);
    if (auto vol = GetMasterAudioEndpoint()) {
        vol->SetMasterVolumeLevelScalar(static_cast<float>(pct) / 100.0f, nullptr);
        if (pct > 0) {
            vol->SetMute(FALSE, nullptr);
        }
    }
}

void ToggleSystemMute() {
    if (auto vol = GetMasterAudioEndpoint()) {
        BOOL mute = FALSE;
        if (SUCCEEDED(vol->GetMute(&mute))) {
            vol->SetMute(!mute, nullptr);
        }
    }
}

void PollNetworkStatus(SystemStatusSnapshot& st) {
    st.netKind = 0;
    st.wifiSsid.clear();
    st.wifiQuality = 0;

    if (!g_sysCom.wlanHandle) {
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &g_sysCom.wlanHandle) != ERROR_SUCCESS) {
            g_sysCom.wlanHandle = nullptr;
        }
    }
    if (g_sysCom.wlanHandle) {
        PWLAN_INTERFACE_INFO_LIST list = nullptr;
        if (WlanEnumInterfaces(g_sysCom.wlanHandle, nullptr, &list) == ERROR_SUCCESS && list) {
            for (DWORD i = 0; i < list->dwNumberOfItems; ++i) {
                PWLAN_CONNECTION_ATTRIBUTES attr = nullptr;
                DWORD sz = 0;
                WLAN_OPCODE_VALUE_TYPE opType{};
                if (WlanQueryInterface(g_sysCom.wlanHandle, &list->InterfaceInfo[i].InterfaceGuid,
                                       wlan_intf_opcode_current_connection, nullptr, &sz, reinterpret_cast<PVOID*>(&attr),
                                       &opType) == ERROR_SUCCESS &&
                    attr) {
                    if (attr->isState == wlan_interface_state_connected) {
                        st.netKind = 1;
                        st.wifiSsid = Utf8BytesToWide(
                            reinterpret_cast<const char*>(attr->wlanAssociationAttributes.dot11Ssid.ucSSID),
                            static_cast<int>(attr->wlanAssociationAttributes.dot11Ssid.uSSIDLength));
                        st.wifiQuality = static_cast<int>(attr->wlanAssociationAttributes.wlanSignalQuality);
                        WlanFreeMemory(attr);
                        break;
                    }
                    WlanFreeMemory(attr);
                }
            }
            WlanFreeMemory(list);
        }
    }

    if (st.netKind == 0) {
        if (!g_sysCom.nlm) {
            CoCreateInstance(__uuidof(NetworkListManager), nullptr, CLSCTX_ALL, IID_PPV_ARGS(g_sysCom.nlm.put()));
        }
        if (g_sysCom.nlm) {
            NLM_CONNECTIVITY conn = NLM_CONNECTIVITY_DISCONNECTED;
            if (SUCCEEDED(g_sysCom.nlm->GetConnectivity(&conn)) && conn != NLM_CONNECTIVITY_DISCONNECTED) {
                st.netKind = 2;
            }
        }
    }
}

bool GetPrimaryMonitorBrightness(int& outPct) {
    HMONITOR mon = GetPrimaryMonitor();
    DWORD count = 0;
    if (!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon, &count) || count == 0) {
        return false;
    }
    std::vector<PHYSICAL_MONITOR> pms(count);
    if (!GetPhysicalMonitorsFromHMONITOR(mon, count, pms.data())) {
        return false;
    }
    DWORD mn = 0, cur = 0, mx = 100;
    bool ok = GetMonitorBrightness(pms[0].hPhysicalMonitor, &mn, &cur, &mx) && mx > mn;
    if (ok) {
        outPct = std::clamp(static_cast<int>(std::lround(static_cast<double>(cur - mn) * 100.0 / (mx - mn))), 0, 100);
    }
    DestroyPhysicalMonitors(count, pms.data());
    return ok;
}

bool SetPrimaryMonitorBrightness(int pct) {
    pct = std::clamp(pct, 0, 100);
    HMONITOR mon = GetPrimaryMonitor();
    DWORD count = 0;
    if (!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon, &count) || count == 0) {
        return false;
    }
    std::vector<PHYSICAL_MONITOR> pms(count);
    if (!GetPhysicalMonitorsFromHMONITOR(mon, count, pms.data())) {
        return false;
    }
    bool ok = false;
    for (DWORD i = 0; i < count; ++i) {
        DWORD mn = 0, cur = 0, mx = 100;
        if (GetMonitorBrightness(pms[i].hPhysicalMonitor, &mn, &cur, &mx) && mx > mn) {
            DWORD val = mn + static_cast<DWORD>(std::lround((mx - mn) * (static_cast<double>(pct) / 100.0)));
            if (SetMonitorBrightness(pms[i].hPhysicalMonitor, val)) {
                ok = true;
            }
        }
    }
    DestroyPhysicalMonitors(count, pms.data());
    return ok;
}

constexpr UINT kBrightnessResult = WM_APP + 121;
struct BrightnessQueue {
    HANDLE wake = nullptr, thread = nullptr;
    std::mutex lock;
    HWND target = nullptr;
    UINT serial = 0;
    int pending = -2;  // -2 idle, -1 read, 0..100 write
    bool stopping = false;
    static DWORD WINAPI run(void* arg) {
        auto& q = *static_cast<BrightnessQueue*>(arg);
        while (WaitForSingleObject(q.wake, INFINITE) == WAIT_OBJECT_0) {
            UINT id;
            HWND hwnd;
            int value;
            {
                std::lock_guard guard(q.lock);
                if (q.stopping)
                    break;
                value = q.pending;
                q.pending = -2;
                id = q.serial;
                hwnd = q.target;
            }
            if (value == -2)
                continue;
            bool ok = false;
            try {
                ok = value < 0 ? GetPrimaryMonitorBrightness(value) : SetPrimaryMonitorBrightness(value);
            } catch (...) {
            }
            if (hwnd)
                PostMessageW(hwnd, kBrightnessResult, id, ok ? value : -1);
        }
        return 0;
    }
    void request(HWND hwnd, int value) {
        if (!hwnd)
            return;
        if (!thread) {
            wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (!wake)
                return;
            thread = CreateThread(nullptr, 0, run, this, 0, nullptr);
            if (!thread) {
                CloseHandle(wake);
                wake = nullptr;
                return;
            }
        }
        std::lock_guard guard(lock);
        if (pending >= 0 && value < 0)
            return;
        target = hwnd;
        ++serial;
        pending = value;
        SetEvent(wake);
    }
    void cancelRead() {
        std::lock_guard guard(lock);
        if (pending < 0) {
            pending = -2;
            ++serial;
        }
    }
    void shutdown() {
        if (!thread)
            return;
        {
            std::lock_guard guard(lock);
            stopping = true;
            ++serial;
        }
        SetEvent(wake);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        CloseHandle(wake);
        thread = wake = nullptr;
        stopping = false;
        pending = -2;
    }
};
BrightnessQueue brightnessQueue;

void ToggleWindowsDarkModeLive() {
    if (!g_settings.changeWindowsTheme)
        return;
    bool newDark = !IsWindowsAppsDarkMode();
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0,
                      KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        DWORD val = newDark ? 0u : 1u;
        RegSetValueExW(hKey, L"AppsUseLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&val), sizeof(val));
        RegSetValueExW(hKey, L"SystemUsesLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&val), sizeof(val));
        RegCloseKey(hKey);
    }
    DWORD_PTR res = 0;
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"ImmersiveColorSet"),
                        SMTO_ABORTIFHUNG, 150, &res);
}

std::wstring FormatMacClockString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    WCHAR dateBuf[64]{};
    WCHAR timeBuf[64]{};
    GetDateFormatEx(L"en-US", 0, &st, L"dddd, MMM d", dateBuf, ARRAYSIZE(dateBuf), nullptr);
    PCWSTR timeFmt = g_settings.finderBarShow24h ? (g_settings.finderBarShowSeconds ? L"HH:mm:ss" : L"HH:mm")
                                                 : (g_settings.finderBarShowSeconds ? L"h:mm:ss tt" : L"h:mm tt");
    GetTimeFormatEx(L"en-US", 0, &st, timeFmt, timeBuf, ARRAYSIZE(timeBuf));
    std::wstring out = dateBuf;
    if (!out.empty()) {
        out += L"  ";
    }
    out += timeBuf;
    return out;
}

constexpr BYTE kModCtrl = 1;
constexpr BYTE kModShift = 2;
constexpr BYTE kModAlt = 4;
constexpr BYTE kModWin = 8;

struct BarKeyCmd {
    PCWSTR label;
    BYTE mods;
    WORD vk;
    BYTE mods2 = 0;
    WORD vk2 = 0;
};

void SendKeyCombo(BYTE mods, WORD vk) {
    std::vector<INPUT> seq;
    auto pushKey = [&](WORD k, bool up) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = k;
        in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
        seq.push_back(in);
    };
    if (mods & kModCtrl)
        pushKey(VK_CONTROL, false);
    if (mods & kModShift)
        pushKey(VK_SHIFT, false);
    if (mods & kModAlt)
        pushKey(VK_MENU, false);
    if (mods & kModWin)
        pushKey(VK_LWIN, false);
    pushKey(vk, false);
    pushKey(vk, true);
    if (mods & kModWin)
        pushKey(VK_LWIN, true);
    if (mods & kModAlt)
        pushKey(VK_MENU, true);
    if (mods & kModShift)
        pushKey(VK_SHIFT, true);
    if (mods & kModCtrl)
        pushKey(VK_CONTROL, true);
    if (!seq.empty()) {
        SendInput(static_cast<UINT>(seq.size()), seq.data(), sizeof(INPUT));
    }
}

void SendShortcutToTarget(HWND target, BYTE mods, WORD vk, BYTE mods2 = 0, WORD vk2 = 0) {
    if (target && IsWindow(target)) {
        if (IsIconic(target)) {
            ShowWindow(target, SW_RESTORE);
        }
        SetForegroundWindow(target);
        Sleep(30);
    }
    SendKeyCombo(mods, vk);
    if (vk2) {
        Sleep(35);
        SendKeyCombo(mods2, vk2);
    }
}

void OpenShellUri(PCWSTR uri) {
    if (uri && *uri) {
        ShellExecuteW(nullptr, L"open", uri, nullptr, nullptr, SW_SHOWNORMAL);
    }
}

void OpenVolumeMixer() {
    bool modern = false;
    if (g_settings.volumeButton != 1) {
        using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
        auto fn = reinterpret_cast<RtlGetVersionFn>(
            reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
        OSVERSIONINFOW version{sizeof(version)};
        modern = fn && fn(&version) == 0 && version.dwBuildNumber >= 22621;
    }
    if (modern) {
        SendKeyCombo(kModWin | kModCtrl, 'V');
    } else {
        OpenShellUri(L"sndvol.exe");
    }
}

void EnablePrivilege(PCWSTR privName) {
    HANDLE tok = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok)) {
        return;
    }
    TOKEN_PRIVILEGES tp{};
    if (LookupPrivilegeValueW(nullptr, privName, &tp.Privileges[0].Luid)) {
        tp.PrivilegeCount = 1;
        tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
        AdjustTokenPrivileges(tok, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    }
    CloseHandle(tok);
}

struct EnumPidWinsCtx {
    DWORD pid = 0;
    std::vector<HWND> out;
};

BOOL CALLBACK EnumWindowsByPidProc(HWND hwnd, LPARAM lp) {
    auto* ctx = reinterpret_cast<EnumPidWinsCtx*>(lp);
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != ctx->pid) {
        return TRUE;
    }
    if (GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) {
        return TRUE;
    }
    WCHAR title[16]{};
    if (GetWindowTextW(hwnd, title, ARRAYSIZE(title)) <= 0) {
        return TRUE;
    }
    ctx->out.push_back(hwnd);
    return TRUE;
}

std::vector<HWND> CollectWindowsForPid(DWORD pid) {
    EnumPidWinsCtx ctx{pid, {}};
    if (pid) {
        EnumWindows(EnumWindowsByPidProc, reinterpret_cast<LPARAM>(&ctx));
    }
    return ctx.out;
}

struct HideOthersCtx {
    DWORD keepPid = 0;
    DWORD selfPid = 0;
};

BOOL CALLBACK HideOtherWindowsProc(HWND hwnd, LPARAM lp) {
    auto* ctx = reinterpret_cast<HideOthersCtx*>(lp);
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid || pid == ctx->keepPid || pid == ctx->selfPid) {
        return TRUE;
    }
    if (GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) {
        return TRUE;
    }
    WCHAR cls[64]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 || _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
        _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        return TRUE;
    }
    ShowWindowAsync(hwnd, SW_MINIMIZE);
    return TRUE;
}

std::wstring CleanWin32MenuLabel(const std::wstring& raw) {
    std::wstring out;
    out.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == L'&') {
            if (i + 1 < raw.size() && raw[i + 1] == L'&') {
                out.push_back(L'&');
                ++i;
            }
            continue;
        }
        out.push_back(raw[i]);
    }
    return out;
}

std::vector<MenuEntry> BuildEntriesFromHMenu(HMENU hMenu, HWND targetHwnd, int depth = 0) {
    std::vector<MenuEntry> out;
    if (!hMenu || depth > 1) {
        return out;
    }
    int count = GetMenuItemCount(hMenu);
    if (count <= 0) {
        return out;
    }
    count = std::min(count, 40);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW mii{};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU | MIIM_STRING;
        WCHAR buf[256]{};
        mii.dwTypeData = buf;
        mii.cch = ARRAYSIZE(buf);
        if (!GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii)) {
            continue;
        }
        if (mii.fType & MFT_SEPARATOR) {
            if (!out.empty() && out.back().type != MenuEntry::Type::Separator) {
                out.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
            }
            continue;
        }
        std::wstring label = CleanWin32MenuLabel(buf);
        if (label.empty()) {
            continue;
        }
        bool enabled = (mii.fState & (MFS_DISABLED | MFS_GRAYED)) == 0;
        bool checked = (mii.fState & MFS_CHECKED) != 0;
        if (mii.hSubMenu && depth < 1) {
            auto sub = BuildEntriesFromHMenu(mii.hSubMenu, targetHwnd, depth + 1);
            if (!sub.empty()) {
                out.push_back({MenuEntry::Type::Submenu, label, checked, enabled, nullptr, std::move(sub)});
            }
        } else {
            UINT cmdId = mii.wID;
            out.push_back({MenuEntry::Type::Action,
                           label,
                           checked,
                           enabled,
                           [targetHwnd, cmdId] {
                               if (IsWindow(targetHwnd)) {
                                   SetForegroundWindow(targetHwnd);
                                   PostMessageW(targetHwnd, WM_COMMAND, cmdId, 0);
                               }
                           },
                           {}});
        }
    }
    while (!out.empty() && out.back().type == MenuEntry::Type::Separator) {
        out.pop_back();
    }
    return out;
}

enum class BarItemId : int {
    Logo = 0,
    ActiveApp = 1,
    GlobalMenuBase = 10,  // 10..25
    Tray = 100,
    Battery = 101,
    Network = 102,
    Volume = 103,
    Search = 104,
    ControlCenter = 105,
    Clock = 106,
};

struct ControlLens {
    D2D1_RECT_F rect{};
    float radius{};
};

struct OpeningLens {
    std::vector<UINT32> image;
    int w = 0, h = 0, step = 1;
    bool dirty = true;
    int texW() const {
        return (w + step - 1) / step;
    }
    int texH() const {
        return (h + step - 1) / step;
    }
    bool empty() const {
        return image.empty();
    }

    void render(const std::vector<ControlLens>& shapes,
                const UINT32* pixels,
                int pitch,
                int rows,
                int left,
                int top,
                float scale) {
        // Cap scratch memory only on unusually large software fallbacks.
        step = size_t(w) * h > 2400000 ? 2 : 1;
        int tw = texW(), th = texH();
        image.assign(size_t(tw) * th, 0);
        float sx = float(tw) / w, sy = float(th) / h;
        std::vector<float> map, redMap;
        bool split = FirstDeck::ColoredRim();
        for (const auto& tile : shapes) {
            auto r = tile.rect;
            int x0 = std::max(0, int(std::floor(r.left * sx)));
            int y0 = std::max(0, int(std::floor(r.top * sy)));
            int x1 = std::min(tw, int(std::ceil(r.right * sx)));
            int y1 = std::min(th, int(std::ceil(r.bottom * sy)));
            if (x0 >= x1 || y0 >= y1)
                continue;
            float hw = (r.right - r.left) * sx * .5f, hh = (r.bottom - r.top) * sy * .5f;
            float rad = std::min({tile.radius * sx, hw, hh});
            float k = FirstDeck::BuildLiquidGlassMap(map, x1 - x0, y1 - y0, r.left * sx - x0, r.top * sy - y0, 2 * hw,
                                                     2 * hh, rad, scale * sx, 1.f, 1.464f, split ? &redMap : nullptr);
            for (int y = y0; y < y1; ++y)
                for (int x = x0; x < x1; ++x) {
                    float qx = std::abs(x + .5f - r.left * sx - hw) - hw + rad;
                    float qy = std::abs(y + .5f - r.top * sy - hh) - hh + rad;
                    float ax = std::max(0.f, qx), ay = std::max(0.f, qy);
                    float depth = rad - std::sqrt(ax * ax + ay * ay) - std::min(0.f, std::max(qx, qy));
                    if (depth <= -.5f)
                        continue;
                    auto uv = map.data() + 4 * ((y - y0) * (x1 - x0) + x - x0);
                    float a = std::clamp(left + (x + .5f + k * (uv[0] - .5f)) / sx - .5f, 0.f, float(pitch - 1));
                    float b = std::clamp(top + (y + .5f + k * (uv[1] - .5f)) / sy - .5f, 0.f, float(rows - 1));
                    int ix = std::min(int(a), pitch - 2), iy = std::min(int(b), rows - 2);
                    int fx = int((a - ix) * 256), fy = int((b - iy) * 256);
                    auto src = pixels + iy * pitch + ix;
                    auto read = [&](int n) {
                        auto row = [&](int off) {
                            return ((src[off] >> n) & 255) * (256 - fx) + ((src[off + 1] >> n) & 255) * fx;
                        };
                        return int((row(0) * (256 - fy) + row(pitch) * fy + 32768) >> 16);
                    };
                    int red = read(16), green = read(8), blue = read(0);
                    if (split) {
                        auto alt = redMap.data() + (uv - map.data());
                        if (alt[0] != uv[0] || alt[1] != uv[1]) {
                            a = std::clamp(left + (x + .5f + k * (alt[0] - .5f)) / sx - .5f, 0.f, float(pitch - 1));
                            b = std::clamp(top + (y + .5f + k * (alt[1] - .5f)) / sy - .5f, 0.f, float(rows - 1));
                            ix = std::min(int(a), pitch - 2);
                            iy = std::min(int(b), rows - 2);
                            fx = int((a - ix) * 256);
                            fy = int((b - iy) * 256);
                            src = pixels + iy * pitch + ix;
                            red = read(16);
                        }
                    }
                    int gray = (54 * red + 183 * green + 19 * blue) / 256;
                    unsigned alpha = unsigned(255 * std::clamp(depth + .5f, 0.f, 1.f) + .5f);
                    auto grade = [&](int c) {
                        int v = c + (c - gray) * (g_settings.glassSaturation - 100) / 500;
                        return (std::clamp(v, 0, 255) * alpha + 127) / 255;
                    };
                    image[y * tw + x] = (alpha << 24) | (grade(red) << 16) | (grade(green) << 8) | grade(blue);
                }
        }
    }
};

struct ControlLensLayer {
    std::vector<ControlLens> shapes, clipped, rest;
    bool stretched = false;
    winrt::com_ptr<ID2D1Bitmap1> sourceBitmap;
    wuc::SpriteVisual frost{nullptr}, cpuVisual{nullptr};
    wuc::CompositionDrawingSurface cpuSurface{nullptr};
    FirstDeck::Plates original;
    OpeningLens lens;
    std::vector<UINT32> backdrop;
    RECT captured{};
    ULONGLONG last = 0;
    bool invalid = true;
    unsigned still = 0;
    void clear() {
        if (cpuVisual && cpuVisual.Parent())
            cpuVisual.Parent().Children().Remove(cpuVisual);
        if (frost && frost.Parent())
            frost.Parent().Children().Remove(frost);
        cpuVisual = nullptr;
        cpuSurface = nullptr;
        frost = nullptr;
        shapes.clear();
        clipped.clear();
        rest.clear();
        sourceBitmap = nullptr;
        stretched = false;
        original.reset();
        lens = OpeningLens{};
        std::vector<UINT32>().swap(backdrop);
        last = 0;
        still = 0;
        invalid = true;
    }
    void drawLive(wuc::ContainerVisual parent,
                  wuc::Visual foreground,
                  RECT panel,
                  float scale,
                  int shade,
                  decltype(g_liquidCapture)* other = nullptr,
                  bool beforeShow = false) {
        if (!parent || !foreground || shapes.empty() || !WantOpticalLiquidGlass())
            return;
        if (beforeShow) {
            RECT area = panel;
            int margin = std::max(int(std::ceil(32.f * scale)), 10 + int(std::ceil(3.f * g_settings.liquidBlur * scale)));
            InflateRect(&area, margin, margin);
            if (!IntersectRect(&captured, &area, &g_dock.monitorRect))
                return;
            auto pixels = (other ? *other : g_liquidCapture).read(captured);
            if (!pixels)
                return;
            backdrop.assign(pixels, pixels + size_t(captured.right - captured.left) * (captured.bottom - captured.top));
            invalid = true;
        }
        const auto& capture = FirstDeck::desktopCapture;
        const bool live = !beforeShow && FirstDeck::ready && capture.desktopTex;
        if (!live && original.visible()) {
            // Keep the last complete frame while capture starts or becomes unavailable.
            still = capture.unavailable ? 60 : 0;
            return;
        }
        if (!rest.empty() &&
            (live || (beforeShow && !backdrop.empty()) || (invalid && !cpuVisual && !backdrop.empty()))) {
            const FirstDeck::PlateSource source =
                live ? FirstDeck::PlateSource{capture.screenRect, nullptr, capture.desktopTex.get(), capture.frameId}
                     : FirstDeck::PlateSource{captured, backdrop.data(), nullptr, 0};
            if (original.draw(parent, foreground, rest, shapes, panel, scale, source)) {
                if (cpuVisual)
                    cpuVisual.IsVisible(false);
                if (frost)
                    frost.IsVisible(false);
                still = 0;
                return;
            }
            if (beforeShow && original.failed)
                original.reset();
        }
        original.hide();
        if (backdrop.empty() || rest.empty())
            return;
        int w = panel.right - panel.left, h = panel.bottom - panel.top;
        if (w < 2 || h < 2)
            return;
        if (lens.w != w || lens.h != h) {
            cpuSurface = nullptr;
            invalid = true;
        }
        if (invalid) {
            lens.w = w;
            lens.h = h;
            lens.render(rest, backdrop.data(), captured.right - captured.left, captured.bottom - captured.top,
                        panel.left - captured.left, panel.top - captured.top, scale);
            sourceBitmap = nullptr;
            invalid = false;
            lens.dirty = true;
        }
        if (!lens.dirty) {
            if (cpuVisual)
                cpuVisual.IsVisible(true);
            still = FirstDeck::desktopCapture.unavailable ? 60 : 0;
            return;
        }
        upload(parent, foreground);
    }
    void upload(wuc::ContainerVisual parent, wuc::Visual foreground, bool newPixels = true) {
        const int w = lens.w, h = lens.h;
        lens.dirty = true;  // retry a failed surface update
        if (!cpuSurface || !cpuVisual) {
            cpuSurface = CreateDrawingSurface(float(w), float(h));
            if (!cpuSurface)
                return;
            auto& comp = g_gfx.compositor;
            if (!cpuVisual) {
                cpuVisual = comp.CreateSpriteVisual();
                parent.Children().InsertBelow(cpuVisual, foreground);
            }
            cpuVisual.Size(parent.Size());
            cpuVisual.Brush(comp.CreateSurfaceBrush(cpuSurface));
        }
        const int tw = lens.texW(), th = lens.texH();
        bool ok = DrawCompositionSurface(cpuSurface, [&](ID2D1DeviceContext* dc) {
            auto props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            if (!sourceBitmap) {
                winrt::check_hresult(dc->CreateBitmap(D2D1::SizeU(UINT(tw), UINT(th)), lens.image.data(), UINT(tw) * 4,
                                                      &props, sourceBitmap.put()));
            } else if (newPixels) {
                winrt::check_hresult(sourceBitmap->CopyFromMemory(nullptr, lens.image.data(), UINT(tw) * 4));
            }
            if (!stretched) {
                D2D1_RECT_F dst{0, 0, float(w), float(h)}, src{0, 0, float(tw), float(th)};
                dc->DrawBitmap(sourceBitmap.get(), &dst, 1.f, D2D1_INTERPOLATION_MODE_LINEAR, &src, nullptr);
            } else {
                for (size_t i = 0; i < rest.size(); ++i) {
                    auto src = rest[i].rect;
                    src.left *= float(tw) / w;
                    src.right *= float(tw) / w;
                    src.top *= float(th) / h;
                    src.bottom *= float(th) / h;
                    dc->DrawBitmap(sourceBitmap.get(), &shapes[i].rect, 1.f, D2D1_INTERPOLATION_MODE_LINEAR, &src,
                                   nullptr);
                }
            }
        });
        if (ok)
            cpuVisual.IsVisible(true);
        else
            sourceBitmap = nullptr;
        lens.dirty = !ok;
    }
    static bool same(const ControlLens& a, const ControlLens& b) {
        return a.radius == b.radius && a.rect.left == b.rect.left && a.rect.top == b.rect.top &&
               a.rect.right == b.rect.right && a.rect.bottom == b.rect.bottom;
    }
    bool matches(const std::vector<ControlLens>& other) const {
        return shapes.size() == other.size() && std::equal(shapes.begin(), shapes.end(), other.begin(), same);
    }

    void updateFrost(wuc::ContainerVisual parent, wuc::Visual foreground) {
        auto& c = g_gfx.compositor;
        if (!frost) {
            frost = c.CreateSpriteVisual();
            frost.Size(parent.Size());
            frost.IsVisible(false);
            bool live = !g_settings.pureBlur;
            frost.Brush(CreateLiquidGlassBackdropBrush(
                c, g_dock.hostBackdrop, (live ? g_settings.liquidBlur : g_settings.blurRadius) * g_dock.scale,
                live ? 1.f : g_settings.blurSaturation * .01f, live ? 0.f : g_settings.blurContrast * .01f));
            parent.Children().InsertBelow(frost, foreground);
        }
        winrt::com_ptr<ID2D1PathGeometry> path;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        winrt::check_hresult(g_gfx.d2dFactory->CreatePathGeometry(path.put()));
        winrt::check_hresult(path->Open(sink.put()));
        sink->SetFillMode(D2D1_FILL_MODE_WINDING);
        for (auto shape : shapes) {
            const auto& r = shape.rect;
            const float l = r.left, t = r.top, b = r.bottom, x = r.right;
            const float rad = std::min({shape.radius, (x - l) * .5f, (b - t) * .5f});
            const float k = .55228475f * rad;
            auto edge = [&](float x1, float y1, float x2, float y2, float x3, float y3) {
                sink->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), D2D1::Point2F(x3, y3)));
            };
            sink->BeginFigure(D2D1::Point2F(l + rad, t), D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(x - rad, t));
            edge(x - rad + k, t, x, t + rad - k, x, t + rad);
            sink->AddLine(D2D1::Point2F(x, b - rad));
            edge(x, b - rad + k, x - rad + k, b, x - rad, b);
            sink->AddLine(D2D1::Point2F(l + rad, b));
            edge(l + rad - k, b, l, b - rad + k, l, b - rad);
            sink->AddLine(D2D1::Point2F(l, t + rad));
            edge(l, t + rad - k, l + rad - k, t, l + rad, t);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        }
        winrt::check_hresult(sink->Close());
        auto geometry = c.CreatePathGeometry();
        geometry.Path(wuc::CompositionPath(winrt::make<GlassPath>(path.get())));
        frost.Clip(c.CreateGeometricClip(geometry));
        frost.IsVisible(true);
    }

    void paint(wuc::ContainerVisual parent, wuc::Visual foreground, int, int, bool force) {
        if (!parent || !foreground || shapes.empty())
            return;
        if (matches(clipped) && (!force || (!invalid && !stretched && matches(rest)))) {
            if (force)
                last = GetTickCount64();
            return;
        }
        still = 0;
        if (force || rest.size() != shapes.size()) {
            if (!matches(rest))
                original.hide();
            if (cpuVisual && !matches(rest))
                cpuVisual.IsVisible(false);
            rest = shapes;
            stretched = false;
            invalid = true;
            last = GetTickCount64();
        } else {
            stretched = !matches(rest);
            if (original.visible())
                original.place(shapes);
            else if (!invalid && !lens.empty() && cpuVisual)
                upload(parent, foreground, false);
        }
        if (g_settings.pureBlur || (g_settings.liquidBlur > 0 && !original.visible())) {
            try {
                updateFrost(parent, foreground);
            } catch (...) {
                if (frost)
                    frost.IsVisible(false);
            }
        }
        clipped = shapes;
    }
};
ControlLensLayer panelLenses;

struct BarSlot {
    int id = 0;
    std::wstring label;
    D2D1_RECT_F rect{};
    bool bold = false;
    bool isRight = false;
    HMENU win32Sub = nullptr;
};

struct FinderBarState {
    HWND hwnd = nullptr;
    HWND topAppBarHwnd = nullptr;
    HWND trayClientHwnd = nullptr;
    bool topAppBarRegistered = false;
    bool hiddenForFullscreen = false;

    float widthPx = 0.0f;
    float heightPx = 0.0f;
    float scale = 1.0f;
    RECT windowRect{};

    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};

    wuc::CompositionDrawingSurface fgSurface{nullptr};
    wuc::CompositionSurfaceBrush fgBrush{nullptr};
    wuc::SpriteVisual fgVisual{nullptr};
    SIZE fgSurfSize{};
    winrt::com_ptr<IDWriteTextFormat> fmtReg;
    winrt::com_ptr<IDWriteTextFormat> fmtBold;
    winrt::com_ptr<IDWriteTextFormat> fmtSmall;
    float cachedFmtScale = 0.0f;

    HWND activeHwnd = nullptr;
    DWORD activePid = 0;
    std::wstring activeExeName;
    std::wstring activeExePath;
    std::wstring activeAppName = L"File Explorer";
    bool isFinderActive = true;

    std::vector<BarSlot> slots;
    int hoveredSlotId = -1;
    int openSlotId = -1;
    bool trackingMouse = false;

    SystemStatusSnapshot status;

    std::vector<MirroredTrayIcon> trayIcons;
    ULONGLONG ignoreTaskbarCreatedUntil = 0;
};

struct ControlCenterState {
    PanelLayout layout;
    HWND hwnd = nullptr;
    bool open = false;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
    int posX = 0;
    int posY = 0;

    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};
    wuc::ContainerVisual glassContainer{nullptr};
    wuc::CompositionPathGeometry clipGeom{nullptr};
    wuc::SpriteVisual fallbackBackdrop{nullptr};
    wuc::SpriteVisual fallbackTint{nullptr};
    wuc::CompositionDrawingSurface uiSurface{nullptr};
    wuc::CompositionSurfaceBrush uiBrush{nullptr};
    wuc::SpriteVisual uiVisual{nullptr};

    float tapX = 0, tapY = 0, tapPhase = 1.f;
    int brightnessPreview = -1;
    float shownLevel[7] = {-1, -1, -1, -1, -1, -1, -1};
    float targetLevel[7] = {};
    float pressure[7] = {};
    int mixerFirst = -1;
    D2D1_RECT_F rcWifi{}, rcNet{}, rcBt{};
    D2D1_RECT_F rcDarkMode{}, rcMaterial{}, rcFocus{};
    D2D1_RECT_F rcBrightTrack{}, rcVolTrack{}, rcVolMuteBtn{};
    D2D1_RECT_F rcPrev{}, rcPlay{}, rcNext{};
    D2D1_RECT_F rcShot{}, rcLock{}, rcTaskMgr{}, rcDesktop{}, rcSettings{};
    int draggingSlider = 0;  // 0 = none, 1 = brightness, 2 = volume, 3 = song
    D2D1_RECT_F rcSeek{-1, -1, -1, -1}, rcMixer{-1, -1, -1, -1};
    D2D1_RECT_F rcCardSeek{-1, -1, -1, -1}, rcAirPlay{-1, -1, -1, -1}, rcExtra[5]{};
    float seekPreview = -1;
    float dragStartY = 0;
    bool dragMoved = false;
    int hoverZone = -1;
};

struct TrayPopupState {
    HWND hwnd = nullptr;
    bool open = false;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};
    wuc::ContainerVisual glassContainer{nullptr};
    wuc::CompositionPathGeometry clipGeom{nullptr};
    wuc::SpriteVisual fallbackBackdrop{nullptr};
    wuc::SpriteVisual fallbackTint{nullptr};
    wuc::CompositionDrawingSurface uiSurface{nullptr};
    wuc::CompositionSurfaceBrush uiBrush{nullptr};
    wuc::SpriteVisual uiVisual{nullptr};
    std::vector<size_t> visibleIdx;
    std::vector<D2D1_RECT_F> cellRects;
    int hoveredCell = -1;
};

struct CalendarPopupState {
    HWND hwnd = nullptr;
    bool open = false;
    int viewYear = 2026;
    int viewMonth = 1;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr};
    wuc::ContainerVisual glassContainer{nullptr};
    wuc::CompositionPathGeometry clipGeom{nullptr};
    wuc::SpriteVisual fallbackBackdrop{nullptr};
    wuc::SpriteVisual fallbackTint{nullptr};
    wuc::CompositionDrawingSurface uiSurface{nullptr};
    wuc::CompositionSurfaceBrush uiBrush{nullptr};
    wuc::SpriteVisual uiVisual{nullptr};
    D2D1_RECT_F rcPrev{}, rcNext{}, rcFooter{};
    int hoverBtn = -1;
};

FinderBarState g_bar;
ControlCenterState g_cc;
HWND GlassPanelWindow() {
    return g_cc.open ? g_cc.hwnd : nullptr;
}
TrayPopupState g_trayPop;
CalendarPopupState g_cal;

constexpr WCHAR kFinderBarClassName[] = L"LiquidDeckFinderBarWnd";
constexpr WCHAR kTopAppBarClassName[] = L"LiquidDeckTopAppBarWnd";
constexpr WCHAR kControlCenterClassName[] = L"LiquidDeckControlCenterWnd";
constexpr WCHAR kTrayPopupClassName[] = L"LiquidDeckTrayPopupWnd";
constexpr WCHAR kCalendarPopupClassName[] = L"LiquidDeckCalendarWnd";

void RenderFinderBar();
void CloseControlCenter();
int DaysInMonth(int, int);
int FirstWeekdayOfMonth(int, int);
void CloseTrayPopup();
void CloseCalendarPopup();
void CloseAllFinderBarPopups() {
    CloseControlCenter();
    CloseTrayPopup();
    CloseCalendarPopup();
}

void OnFinderBarMenuClosed() {
    if (g_bar.openSlotId != -1) {
        g_bar.openSlotId = -1;
        RenderFinderBar();
    }
}

void FinderBarUpdateActiveApp(HWND fg) {
    if (!fg || !IsWindow(fg)) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid == GetCurrentProcessId()) {
        return;  // Ignore our own Dock / Finder Bar / Glass Menu windows!
    }
    WCHAR cls[64]{};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    bool isDesktopOrExplorer = _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
                               _wcsicmp(cls, L"CabinetWClass") == 0 || _wcsicmp(cls, L"ExploreWClass") == 0;

    std::wstring exePath = GetProcessExePath(pid);
    std::wstring exeName;
    if (!exePath.empty()) {
        const wchar_t* fn = PathFindFileNameW(exePath.c_str());
        exeName = ToLower(fn ? fn : exePath);
    }
    if (exeName == L"explorer.exe" &&
        (_wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
         _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0)) {
        return;
    }

    std::wstring appName;
    bool isFinder = isDesktopOrExplorer;
    if (isFinder) {
        appName = g_settings.finderBarDesktopName.empty() ? L"File Explorer" : g_settings.finderBarDesktopName;
    } else {
        auto id = ResolveWindowIdentity(fg);
        appName = id.displayName;
        if (appName.empty() && !exePath.empty()) {
            appName = GetFileDescriptionFromPath(exePath);
        }
        if (appName.empty()) {
            WCHAR title[128]{};
            if (GetWindowTextW(fg, title, ARRAYSIZE(title)) > 0) {
                appName = title;
            } else {
                appName = L"Application";
            }
        }
        if (appName.size() > 26) {
            appName = appName.substr(0, 25) + L"\u2026";
        }
    }

    bool changed = (g_bar.activeHwnd != fg || g_bar.activeAppName != appName || g_bar.isFinderActive != isFinder);
    g_bar.activeHwnd = fg;
    g_bar.activePid = pid;
    g_bar.activeExePath = exePath;
    g_bar.activeExeName = exeName;
    g_bar.activeAppName = appName;
    g_bar.isFinderActive = isFinder;
    if (changed && g_bar.hwnd) {
        RenderFinderBar();
    }
}

bool PollFinderBarStatus(bool forceFull) {
    auto& st = g_bar.status;
    std::wstring prevClock = st.clockText;
    bool prevHasBat = st.hasBattery;
    int prevBatPct = st.batteryPct;
    bool prevBatChg = st.batteryCharging;
    bool prevBatAc = st.batteryAc;
    const auto prevSsid = st.wifiSsid;
    int prevNetKind = st.netKind;
    int prevWifiQ = st.wifiQuality;
    bool prevHasAudio = st.hasAudio;
    int prevVol = st.volumePct;
    bool prevMuted = st.muted;

    st.clockText = FormatMacClockString();

    SYSTEM_POWER_STATUS ps{};
    if (GetSystemPowerStatus(&ps) && ps.BatteryFlag != 128 && ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100) {
        st.hasBattery = true;
        st.batteryPct = ps.BatteryLifePercent;
        st.batteryAc = (ps.ACLineStatus == 1);
        st.batteryCharging = (ps.BatteryFlag & 8) != 0;
        st.batteryRemainSec = (ps.BatteryLifeTime == static_cast<DWORD>(-1)) ? -1 : static_cast<int>(ps.BatteryLifeTime);
    } else {
        st.hasBattery = false;
    }

    if (forceFull || (st.pollCounter % 3) == 0) {
        PollNetworkStatus(st);
    }
    PollAudioStatus(st);
    st.pollCounter++;

    return forceFull || prevClock != st.clockText || prevHasBat != st.hasBattery || prevBatPct != st.batteryPct ||
           prevBatChg != st.batteryCharging || prevBatAc != st.batteryAc || prevNetKind != st.netKind ||
           prevSsid != st.wifiSsid || prevWifiQ != st.wifiQuality || prevHasAudio != st.hasAudio ||
           prevVol != st.volumePct || prevMuted != st.muted;
}

void AppendKeyCmds(std::vector<MenuEntry>& out, const BarKeyCmd* cmds, size_t count, HWND target) {
    for (size_t i = 0; i < count; ++i) {
        if (!cmds[i].label) {
            out.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
            continue;
        }
        auto cmd = cmds[i];
        out.push_back({MenuEntry::Type::Action,
                       cmd.label,
                       false,
                       true,
                       [target, cmd] { SendShortcutToTarget(target, cmd.mods, cmd.vk, cmd.mods2, cmd.vk2); },
                       {}});
    }
}

std::vector<MenuEntry> BuildLogoBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] { m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}}); };
    m.push_back({MenuEntry::Type::Action, L"About This PC", false, true, [] { OpenShellUri(L"ms-settings:about"); }, {}});
    sep();
    m.push_back(
        {MenuEntry::Type::Action, L"System Settings\u2026", false, true, [] { OpenShellUri(L"ms-settings:"); }, {}});
    m.push_back(
        {MenuEntry::Type::Action, L"Microsoft Store\u2026", false, true, [] { OpenShellUri(L"ms-windows-store:"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Windhawk Mod Settings\u2026", false, true, [] { OpenWindhawkUi(); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Force Quit\u2026\tCtrl+Shift+Esc",
                 false,
                 true,
                 [] { OpenShellUri(L"taskmgr.exe"); },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Show Desktop\tWin+D", false, true, [] { SendKeyCombo(kModWin, 'D'); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Sleep",
                 false,
                 true,
                 [] {
                     EnablePrivilege(SE_SHUTDOWN_NAME);
                     SetSuspendState(FALSE, FALSE, FALSE);
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Restart\u2026",
                 false,
                 true,
                 [] {
                     if (MessageBoxW(nullptr, L"Restart Windows now?", L"Restart",
                                     MB_OKCANCEL | MB_ICONQUESTION | MB_TOPMOST) == IDOK) {
                         EnablePrivilege(SE_SHUTDOWN_NAME);
                         ExitWindowsEx(EWX_REBOOT, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Shut Down\u2026",
                 false,
                 true,
                 [] {
                     if (MessageBoxW(nullptr, L"Shut down Windows now?", L"Shut Down",
                                     MB_OKCANCEL | MB_ICONQUESTION | MB_TOPMOST) == IDOK) {
                         EnablePrivilege(SE_SHUTDOWN_NAME);
                         ExitWindowsEx(EWX_SHUTDOWN | EWX_POWEROFF, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
                     }
                 },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Lock Screen\tWin+L", false, true, [] { LockWorkStation(); }, {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Sign Out\u2026",
                 false,
                 true,
                 [] {
                     if (MessageBoxW(nullptr, L"Sign out of Windows now?", L"Sign Out",
                                     MB_OKCANCEL | MB_ICONQUESTION | MB_TOPMOST) == IDOK) {
                         ExitWindowsEx(EWX_LOGOFF, 0);
                     }
                 },
                 {}});
    return m;
}

std::vector<MenuEntry> BuildActiveAppBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] { m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}}); };
    const std::wstring name = g_bar.activeAppName;
    HWND target = g_bar.activeHwnd;
    DWORD pid = g_bar.activePid;
    std::wstring path = g_bar.activeExePath;

    if (g_bar.isFinderActive) {
        m.push_back({MenuEntry::Type::Action,
                     L"New Explorer Window\tCtrl+N",
                     false,
                     true,
                     [] { OpenShellUri(L"explorer.exe"); },
                     {}});
        m.push_back({MenuEntry::Type::Action,
                     L"Empty Trash\u2026",
                     false,
                     IsRecycleBinNonEmpty(),
                     [] { SHEmptyRecycleBinW(nullptr, nullptr, 0); },
                     {}});
        sep();
        m.push_back({MenuEntry::Type::Action,
                     L"Hide Others",
                     false,
                     true,
                     [pid] {
                         HideOthersCtx ctx{pid, GetCurrentProcessId()};
                         EnumWindows(HideOtherWindowsProc, reinterpret_cast<LPARAM>(&ctx));
                     },
                     {}});
        return m;
    }

    m.push_back({MenuEntry::Type::Action,
                 L"Hide " + name,
                 false,
                 true,
                 [pid] {
                     for (HWND h : CollectWindowsForPid(pid)) {
                         ShowWindowAsync(h, SW_MINIMIZE);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Hide Others",
                 false,
                 true,
                 [pid] {
                     HideOthersCtx ctx{pid, GetCurrentProcessId()};
                     EnumWindows(HideOtherWindowsProc, reinterpret_cast<LPARAM>(&ctx));
                 },
                 {}});
    if (!path.empty()) {
        sep();
        m.push_back(
            {MenuEntry::Type::Action, L"Show in File Explorer", false, true, [path] { ShowInFileExplorer(path); }, {}});
    }
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Close Window\tAlt+F4",
                 false,
                 target && IsWindow(target),
                 [target] {
                     if (IsWindow(target)) {
                         PostMessageW(target, WM_CLOSE, 0, 0);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Quit " + name,
                 false,
                 pid != 0,
                 [pid] {
                     for (HWND h : CollectWindowsForPid(pid)) {
                         PostMessageW(h, WM_CLOSE, 0, 0);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Force Quit " + name + L"\u2026",
                 false,
                 pid != 0,
                 [pid] {
                     if (MessageBoxW(nullptr, L"Force this app to quit? Unsaved changes will be lost.", L"Liquid Deck",
                                     MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
                         return;
                     if (HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pid)) {
                         TerminateProcess(h, 1);
                         CloseHandle(h);
                     }
                 },
                 {}});
    return m;
}

std::vector<MenuEntry> BuildFinderGoMenu(HWND target) {
    std::vector<MenuEntry> m;
    auto sep = [&] { m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}}); };
    static const BarKeyCmd kNav[] = {
        {L"Back\tAlt+Left", kModAlt, VK_LEFT},
        {L"Forward\tAlt+Right", kModAlt, VK_RIGHT},
        {L"Enclosing Folder\tAlt+Up", kModAlt, VK_UP},
    };
    AppendKeyCmds(m, kNav, ARRAYSIZE(kNav), target);
    sep();

    auto openKnown = [](REFKNOWNFOLDERID id) {
        PWSTR p = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &p)) && p) {
            OpenShellUri(p);
            CoTaskMemFree(p);
        }
    };
    m.push_back({MenuEntry::Type::Action, L"Home", false, true, [openKnown] { openKnown(FOLDERID_Profile); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Desktop", false, true, [openKnown] { openKnown(FOLDERID_Desktop); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Documents", false, true, [openKnown] { openKnown(FOLDERID_Documents); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Downloads", false, true, [openKnown] { openKnown(FOLDERID_Downloads); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Pictures", false, true, [openKnown] { openKnown(FOLDERID_Pictures); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Music", false, true, [openKnown] { openKnown(FOLDERID_Music); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Videos", false, true, [openKnown] { openKnown(FOLDERID_Videos); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Computer (This PC)",
                 false,
                 true,
                 [] { OpenShellUri(L"shell:MyComputerFolder"); },
                 {}});
    m.push_back(
        {MenuEntry::Type::Action, L"Network", false, true, [] { OpenShellUri(L"shell:NetworkPlacesFolder"); }, {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Trash",
                 false,
                 true,
                 [] { OpenShellUri(L"shell:::{645FF040-5081-101B-9F08-00AA002F954E}"); },
                 {}});

    DWORD drives = GetLogicalDrives();
    std::vector<MenuEntry> driveSub;
    for (int i = 0; i < 26; ++i) {
        if (!(drives & (1u << i))) {
            continue;
        }
        WCHAR root[4] = {static_cast<WCHAR>(L'A' + i), L':', L'\\', 0};
        WCHAR vol[64]{};
        GetVolumeInformationW(root, vol, ARRAYSIZE(vol), nullptr, nullptr, nullptr, nullptr, 0);
        std::wstring label = vol[0] ? (std::wstring(vol) + L" (" + root + L")") : std::wstring(root);
        std::wstring rootStr = root;
        driveSub.push_back(
            {MenuEntry::Type::Action, label, false, true, [rootStr] { OpenShellUri(rootStr.c_str()); }, {}});
    }
    if (!driveSub.empty()) {
        sep();
        m.push_back({MenuEntry::Type::Submenu, L"Drives", false, true, nullptr, std::move(driveSub)});
    }
    return m;
}

std::vector<MenuEntry> BuildWindowBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] { m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}}); };
    HWND target = g_bar.activeHwnd;
    DWORD pid = g_bar.activePid;
    bool valid = target && IsWindow(target) && !g_bar.isFinderActive;
    bool zoomed = valid && IsZoomed(target);

    m.push_back({MenuEntry::Type::Action,
                 L"Minimize",
                 false,
                 valid,
                 [target] {
                     if (IsWindow(target))
                         ShowWindowAsync(target, SW_MINIMIZE);
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 zoomed ? L"Restore" : L"Zoom",
                 false,
                 valid,
                 [target, zoomed] {
                     if (IsWindow(target)) {
                         ShowWindowAsync(target, zoomed ? SW_RESTORE : SW_MAXIMIZE);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Center Window",
                 false,
                 valid,
                 [target] {
                     if (IsWindow(target) && !IsZoomed(target)) {
                         RECT wr{};
                         MONITORINFO mi{.cbSize = sizeof(mi)};
                         if (GetWindowRect(target, &wr) && GetMonitorInfoW(GetPrimaryMonitor(), &mi)) {
                             int w = wr.right - wr.left;
                             int h = wr.bottom - wr.top;
                             int x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - w) / 2;
                             int y = mi.rcWork.top + ((mi.rcWork.bottom - mi.rcWork.top) - h) / 2;
                             SetWindowPos(target, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
                         }
                     }
                 },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Tile Left\tWin+Left",
                 false,
                 valid,
                 [target] { SendShortcutToTarget(target, kModWin, VK_LEFT); },
                 {}});
    m.push_back({MenuEntry::Type::Action,
                 L"Tile Right\tWin+Right",
                 false,
                 valid,
                 [target] { SendShortcutToTarget(target, kModWin, VK_RIGHT); },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action,
                 L"Bring All to Front",
                 false,
                 pid != 0,
                 [pid, target] {
                     auto wins = CollectWindowsForPid(pid);
                     ShowAllItemWindows(wins, target);
                 },
                 {}});
    auto wins = CollectWindowsForPid(pid);
    if (!wins.empty()) {
        sep();
        for (size_t i = 0; i < std::min<size_t>(wins.size(), 16); ++i) {
            HWND w = wins[i];
            m.push_back({MenuEntry::Type::Action,
                         GetWindowDisplayTitle(w),
                         w == target,
                         true,
                         [w] { ActivateWindowForce(w); },
                         {}});
        }
    }
    return m;
}

bool IsBrowserExe(const std::wstring& exe) {
    return exe == L"chrome.exe" || exe == L"msedge.exe" || exe == L"brave.exe" || exe == L"firefox.exe" ||
           exe == L"opera.exe" || exe == L"vivaldi.exe" || exe == L"arc.exe" || exe == L"zen.exe";
}

bool IsCodeEditorExe(const std::wstring& exe) {
    return exe == L"code.exe" || exe == L"cursor.exe" || exe == L"windsurf.exe" || exe == L"antigravity.exe";
}

std::vector<MenuEntry> BuildGlobalMenuByTitle(const std::wstring& title, HMENU win32Sub) {
    HWND target = g_bar.activeHwnd;
    if (win32Sub) {
        auto native = BuildEntriesFromHMenu(win32Sub, target);
        if (!native.empty()) {
            return native;
        }
    }
    if (title == L"Window") {
        return BuildWindowBarMenu();
    }
    if (title == L"Go" && g_bar.isFinderActive) {
        return BuildFinderGoMenu(target);
    }

    std::vector<MenuEntry> m;
    if (g_bar.isFinderActive) {
        if (title == L"File") {
            static const BarKeyCmd k[] = {
                {L"New Explorer Window\tCtrl+N", kModCtrl, 'N'},
                {L"New Tab\tCtrl+T", kModCtrl, 'T'},
                {L"New Folder\tCtrl+Shift+N", kModCtrl | kModShift, 'N'},
                {nullptr, 0, 0},
                {L"Open\tEnter", 0, VK_RETURN},
                {L"Get Info\tAlt+Enter", kModAlt, VK_RETURN},
                {L"Rename\tF2", 0, VK_F2},
                {nullptr, 0, 0},
                {L"Move to Trash\tDelete", 0, VK_DELETE},
                {L"Close Window\tCtrl+W", kModCtrl, 'W'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"Edit") {
            static const BarKeyCmd k[] = {
                {L"Undo\tCtrl+Z", kModCtrl, 'Z'},
                {L"Redo\tCtrl+Y", kModCtrl, 'Y'},
                {nullptr, 0, 0},
                {L"Cut\tCtrl+X", kModCtrl, 'X'},
                {L"Copy\tCtrl+C", kModCtrl, 'C'},
                {L"Paste\tCtrl+V", kModCtrl, 'V'},
                {L"Copy as Path\tCtrl+Shift+C", kModCtrl | kModShift, 'C'},
                {L"Select All\tCtrl+A", kModCtrl, 'A'},
                {nullptr, 0, 0},
                {L"Search Folder\tCtrl+E", kModCtrl, 'E'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"View") {
            static const BarKeyCmd k[] = {
                {L"Extra Large Icons\tCtrl+Shift+1", kModCtrl | kModShift, '1'},
                {L"Large Icons\tCtrl+Shift+2", kModCtrl | kModShift, '2'},
                {L"Medium Icons\tCtrl+Shift+3", kModCtrl | kModShift, '3'},
                {L"Small Icons\tCtrl+Shift+4", kModCtrl | kModShift, '4'},
                {L"List\tCtrl+Shift+5", kModCtrl | kModShift, '5'},
                {L"Details\tCtrl+Shift+6", kModCtrl | kModShift, '6'},
                {nullptr, 0, 0},
                {L"Preview Pane\tAlt+P", kModAlt, 'P'},
                {L"Details Pane\tAlt+Shift+P", kModAlt | kModShift, 'P'},
                {nullptr, 0, 0},
                {L"Refresh\tF5", 0, VK_F5},
                {L"Full Screen\tF11", 0, VK_F11},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
    } else if (IsBrowserExe(g_bar.activeExeName)) {
        if (title == L"File") {
            static const BarKeyCmd k[] = {
                {L"New Tab\tCtrl+T", kModCtrl, 'T'},
                {L"New Window\tCtrl+N", kModCtrl, 'N'},
                {L"New Private Window\tCtrl+Shift+N", kModCtrl | kModShift, 'N'},
                {L"Reopen Closed Tab\tCtrl+Shift+T", kModCtrl | kModShift, 'T'},
                {nullptr, 0, 0},
                {L"Open File\u2026\tCtrl+O", kModCtrl, 'O'},
                {L"Open Location\u2026\tCtrl+L", kModCtrl, 'L'},
                {nullptr, 0, 0},
                {L"Close Tab\tCtrl+W", kModCtrl, 'W'},
                {L"Save Page As\u2026\tCtrl+S", kModCtrl, 'S'},
                {L"Print\u2026\tCtrl+P", kModCtrl, 'P'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"View") {
            static const BarKeyCmd k[] = {
                {L"Bookmarks Bar\tCtrl+Shift+B", kModCtrl | kModShift, 'B'},
                {nullptr, 0, 0},
                {L"Reload Page\tF5", 0, VK_F5},
                {L"Hard Reload\tCtrl+F5", kModCtrl, VK_F5},
                {nullptr, 0, 0},
                {L"Zoom In\tCtrl++", kModCtrl, VK_OEM_PLUS},
                {L"Zoom Out\tCtrl+-", kModCtrl, VK_OEM_MINUS},
                {L"Actual Size\tCtrl+0", kModCtrl, '0'},
                {L"Full Screen\tF11", 0, VK_F11},
                {nullptr, 0, 0},
                {L"Developer Tools\tCtrl+Shift+I", kModCtrl | kModShift, 'I'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"History") {
            static const BarKeyCmd k[] = {
                {L"Back\tAlt+Left", kModAlt, VK_LEFT},
                {L"Forward\tAlt+Right", kModAlt, VK_RIGHT},
                {nullptr, 0, 0},
                {L"Show Full History\tCtrl+H", kModCtrl, 'H'},
                {L"Downloads\tCtrl+J", kModCtrl, 'J'},
                {L"Clear Browsing Data\u2026\tCtrl+Shift+Del", kModCtrl | kModShift, VK_DELETE},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"Bookmarks") {
            static const BarKeyCmd k[] = {
                {L"Bookmark Manager\tCtrl+Shift+O", kModCtrl | kModShift, 'O'},
                {nullptr, 0, 0},
                {L"Bookmark This Tab\u2026\tCtrl+D", kModCtrl, 'D'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
    } else if (IsCodeEditorExe(g_bar.activeExeName)) {
        if (title == L"File") {
            static const BarKeyCmd k[] = {
                {L"New Text File\tCtrl+N", kModCtrl, 'N'},
                {L"New Window\tCtrl+Shift+N", kModCtrl | kModShift, 'N'},
                {nullptr, 0, 0},
                {L"Open File\u2026\tCtrl+O", kModCtrl, 'O'},
                {L"Open Folder\u2026\tCtrl+K O", kModCtrl, 'K', kModCtrl, 'O'},
                {nullptr, 0, 0},
                {L"Save\tCtrl+S", kModCtrl, 'S'},
                {L"Save As\u2026\tCtrl+Shift+S", kModCtrl | kModShift, 'S'},
                {L"Preferences: Settings\tCtrl+,", kModCtrl, VK_OEM_COMMA},
                {nullptr, 0, 0},
                {L"Close Editor\tCtrl+W", kModCtrl, 'W'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
        if (title == L"Terminal") {
            static const BarKeyCmd k[] = {
                {L"New Terminal\tCtrl+Shift+`", kModCtrl | kModShift, VK_OEM_3},
                {L"Toggle Terminal\tCtrl+`", kModCtrl, VK_OEM_3},
                {L"Command Palette\tCtrl+Shift+P", kModCtrl | kModShift, 'P'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
    }

    if (title == L"File") {
        static const BarKeyCmd k[] = {
            {L"New\tCtrl+N", kModCtrl, 'N'},
            {L"Open\u2026\tCtrl+O", kModCtrl, 'O'},
            {nullptr, 0, 0},
            {L"Save\tCtrl+S", kModCtrl, 'S'},
            {L"Save As\u2026\tCtrl+Shift+S", kModCtrl | kModShift, 'S'},
            {L"Print\u2026\tCtrl+P", kModCtrl, 'P'},
            {nullptr, 0, 0},
            {L"Close Window\tAlt+F4", kModAlt, VK_F4},
        };
        AppendKeyCmds(m, k, ARRAYSIZE(k), target);
    } else if (title == L"Edit") {
        static const BarKeyCmd k[] = {
            {L"Undo\tCtrl+Z", kModCtrl, 'Z'},
            {L"Redo\tCtrl+Y", kModCtrl, 'Y'},
            {nullptr, 0, 0},
            {L"Cut\tCtrl+X", kModCtrl, 'X'},
            {L"Copy\tCtrl+C", kModCtrl, 'C'},
            {L"Paste\tCtrl+V", kModCtrl, 'V'},
            {L"Select All\tCtrl+A", kModCtrl, 'A'},
            {nullptr, 0, 0},
            {L"Find\u2026\tCtrl+F", kModCtrl, 'F'},
            {L"Emoji & Symbols\tWin+.", kModWin, VK_OEM_PERIOD},
        };
        AppendKeyCmds(m, k, ARRAYSIZE(k), target);
    } else if (title == L"View") {
        static const BarKeyCmd k[] = {
            {L"Zoom In\tCtrl++", kModCtrl, VK_OEM_PLUS},
            {L"Zoom Out\tCtrl+-", kModCtrl, VK_OEM_MINUS},
            {L"Actual Size\tCtrl+0", kModCtrl, '0'},
            {nullptr, 0, 0},
            {L"Full Screen\tF11", 0, VK_F11},
        };
        AppendKeyCmds(m, k, ARRAYSIZE(k), target);
    } else {
        static const BarKeyCmd k[] = {
            {L"Help\tF1", 0, VK_F1},
        };
        AppendKeyCmds(m, k, ARRAYSIZE(k), target);
        m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        m.push_back({MenuEntry::Type::Action, L"Liquid Deck Settings\u2026", false, true, [] { OpenWindhawkUi(); }, {}});
    }
    return m;
}

void ClearMirroredTrayIcons() {
    for (auto& ti : g_bar.trayIcons) {
        if (ti.hIcon) {
            DestroyIcon(ti.hIcon);
            ti.hIcon = nullptr;
        }
    }
    g_bar.trayIcons.clear();
}

void PruneDeadTrayIcons() {
    for (auto it = g_bar.trayIcons.begin(); it != g_bar.trayIcons.end();) {
        if (!it->ownerHwnd || !IsWindow(it->ownerHwnd)) {
            if (it->hIcon) {
                DestroyIcon(it->hIcon);
            }
            it = g_bar.trayIcons.erase(it);
        } else {
            ++it;
        }
    }
}

namespace Side {
struct Alert {
    std::wstring app, title, body;
    long long when = 0;
    bool operator==(const Alert&) const = default;
};
std::vector<Alert> balloons;
unsigned generation = 0;
bool picking = false;
constexpr UINT photoMessage = WM_APP + 126;
constexpr wchar_t className[] = L"LiquidDeckWidgetBoard";
constexpr UINT_PTR refresh = 78;
void remember(const TrayNID32& nid) {
    if (!g_settings.leftBoard || !(nid.uFlags & NIF_INFO) || !nid.szInfo[0])
        return;
    auto read = [](const auto& value) { return std::wstring(value, std::find(value, value + std::size(value), L'\0')); };
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    Alert a{L"System tray", read(nid.szInfoTitle), read(nid.szInfo),
            (static_cast<long long>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime};
    if (!balloons.empty() && a.title == balloons[0].title && a.body == balloons[0].body &&
        a.when - balloons[0].when < 100000000LL)
        return;
    if (!g_settings.showAlertText) {
        a.title.clear();
        a.body.clear();
    }
    balloons.insert(balloons.begin(), std::move(a));
    if (balloons.size() > 20)
        balloons.pop_back();
    ++generation;
}

enum class Access { Ask, Pending, Ready, Unavailable };
struct Inbox {
    std::vector<Alert> visible, windows;
    unsigned seen = ~0u;
    Access access = Access::Ask;
    ULONGLONG next = 0;
    int page = 0;
#ifdef DECK_ALERTS
    using Listener = winrt::Windows::UI::Notifications::Management::UserNotificationListener;
    using Permission = winrt::Windows::UI::Notifications::Management::UserNotificationListenerAccessStatus;
    using Status = winrt::Windows::Foundation::AsyncStatus;
    using Kind = winrt::Windows::UI::Notifications::NotificationKinds;
    using Notice = winrt::Windows::UI::Notifications::UserNotification;
    using List = winrt::Windows::Foundation::Collections::IVectorView<Notice>;
    Listener listener{nullptr};
    winrt::Windows::Foundation::IAsyncOperation<Permission> prompt{nullptr};
    winrt::Windows::Foundation::IAsyncOperation<List> read{nullptr};

    void collect(const List& notices) {
        std::vector<Alert> fresh;
        if (notices)
            for (auto item : notices)
                try {
                    if (!item)
                        continue;
                    Alert a;
                    a.when = item.CreationTime().time_since_epoch().count();
                    try {
                        auto info = item.AppInfo();
                        if (info) {
                            auto display = info.DisplayInfo();
                            if (display)
                                a.app = display.DisplayName().c_str();
                        }
                    } catch (...) {
                    }
                    if (a.app.empty())
                        a.app = L"Windows";
                    if (g_settings.showAlertText) {
                        auto notification = item.Notification();
                        if (!notification)
                            continue;
                        auto visual = notification.Visual();
                        if (!visual)
                            continue;
                        auto binding = visual.GetBinding(L"ToastGeneric");
                        if (binding)
                            for (auto el : binding.GetTextElements()) {
                                if (!el)
                                    continue;
                                std::wstring value(el.Text().c_str());
                                if (value.empty())
                                    continue;
                                if (a.title.empty())
                                    a.title = value.substr(0, 150);
                                else {
                                    a.body = value.substr(0, 320);
                                    break;
                                }
                            }
                    }
                    fresh.push_back(std::move(a));
                } catch (...) {
                }
        if (fresh != windows) {
            windows = std::move(fresh);
            seen = ~0u;
        }
    }
    void poll(bool connect) {
        const auto now = GetTickCount64();
        if (!connect && !prompt && !read && now < next)
            return;
        try {
            if (!listener)
                listener = Listener::Current();
            if (!listener) {
                access = Access::Unavailable;
                next = now + 15000;
                return;
            }
            if (connect && !prompt && !read && listener.GetAccessStatus() != Permission::Allowed) {
                prompt = listener.RequestAccessAsync();
                access = Access::Pending;
            }
            if (prompt) {
                if (prompt.Status() == Status::Started)
                    return;
                auto done = std::exchange(prompt, nullptr);
                if (done.Status() == Status::Completed)
                    done.GetResults();
            }
            if (listener.GetAccessStatus() != Permission::Allowed) {
                if (!windows.empty()) {
                    windows.clear();
                    seen = ~0u;
                }
                read = nullptr;
                access = listener.GetAccessStatus() == Permission::Denied ? Access::Unavailable : Access::Ask;
                next = now + 5000;
                return;
            }
            access = Access::Ready;
            if (!read)
                read = listener.GetNotificationsAsync(Kind::Toast);
            if (read && read.Status() != Status::Started) {
                auto done = std::exchange(read, nullptr);
                collect(done.GetResults());
                next = now + 3000;
            }
        } catch (...) {
            prompt = nullptr;
            read = nullptr;
            listener = nullptr;
            if (!windows.empty()) {
                windows.clear();
                seen = ~0u;
            }
            access = Access::Unavailable;
            next = now + 15000;
        }
    }
#else
    void poll(bool) {
        access = Access::Unavailable;
    }
#endif
    bool sync(bool connect = false, bool defer = false) {
        auto old = access;
        if (!defer)
            poll(connect);
        if (seen == generation)
            return old != access;
        seen = generation;
        auto merged = windows;
        for (auto& a : balloons) {
            if (std::none_of(merged.begin(), merged.end(),
                             [&](const Alert& b) { return !a.body.empty() && b.body == a.body && b.title == a.title; }))
                merged.push_back(a);
        }
        std::stable_sort(merged.begin(), merged.end(), [](auto& a, auto& b) { return a.when > b.when; });
        if (merged.size() > 40)
            merged.resize(40);
        page = std::min(page, std::max(0, (int(merged.size()) - 1) / 4));
        visible = std::move(merged);
        return true;
    }
};
}  // namespace Side

void ProcessTrayIpcPacket(const BYTE* data, DWORD sz) {
    if (!data || sz < offsetof(TrayIpcMsg, nid) + 24) {
        return;
    }
    TrayIpcMsg msg{};
    memcpy(&msg, data, std::min<size_t>(sz, sizeof(msg)));
    if (msg.signature != 0x34753423u) {
        return;
    }
    HWND owner = reinterpret_cast<HWND>(static_cast<LONG_PTR>(static_cast<LONG>(msg.nid.hWnd)));
    if (!owner || !IsWindow(owner)) {
        return;
    }
    if (msg.message == NIM_ADD || msg.message == NIM_MODIFY)
        Side::remember(msg.nid);
    bool hasGuid = (msg.nid.uFlags & NIF_GUID) != 0;
    auto findIt = std::find_if(g_bar.trayIcons.begin(), g_bar.trayIcons.end(), [&](const MirroredTrayIcon& t) {
        if (hasGuid && t.hasGuid && memcmp(&t.guid, &msg.nid.guidItem, sizeof(GUID)) == 0) {
            return true;
        }
        return t.ownerHwnd == owner && t.uID == msg.nid.uID;
    });

    if (msg.message == NIM_DELETE) {
        if (findIt != g_bar.trayIcons.end()) {
            if (findIt->hIcon) {
                DestroyIcon(findIt->hIcon);
            }
            g_bar.trayIcons.erase(findIt);
            RenderFinderBar();
        }
        return;
    }

    if (msg.message == NIM_ADD || msg.message == NIM_MODIFY || msg.message == NIM_SETVERSION) {
        MirroredTrayIcon* ti = nullptr;
        if (findIt != g_bar.trayIcons.end()) {
            ti = &(*findIt);
        } else if (msg.message == NIM_ADD || msg.message == NIM_MODIFY) {
            MirroredTrayIcon fresh;
            fresh.ownerHwnd = owner;
            fresh.uID = msg.nid.uID;
            GetWindowThreadProcessId(owner, &fresh.pid);
            g_bar.trayIcons.push_back(std::move(fresh));
            ti = &g_bar.trayIcons.back();
        }
        if (!ti) {
            return;
        }
        if (hasGuid) {
            ti->guid = msg.nid.guidItem;
            ti->hasGuid = true;
        }
        if (msg.nid.uFlags & NIF_MESSAGE) {
            ti->callbackMsg = msg.nid.uCallbackMessage;
        }
        if (msg.nid.uFlags & NIF_TIP) {
            WCHAR tipBuf[129]{};
            wcsncpy_s(tipBuf, msg.nid.szTip, 128);
            ti->tip = tipBuf;
        }
        if (msg.nid.uFlags & NIF_STATE) {
            if (msg.nid.dwStateMask & NIS_HIDDEN) {
                ti->hidden = (msg.nid.dwState & NIS_HIDDEN) != 0;
            }
        }
        if (msg.message == NIM_SETVERSION) {
            ti->version = msg.nid.uVersion;
        }
        if ((msg.nid.uFlags & NIF_ICON) && msg.nid.hIcon) {
            HICON raw = reinterpret_cast<HICON>(static_cast<LONG_PTR>(static_cast<LONG>(msg.nid.hIcon)));
            HICON copy = CopyIcon(raw);
            if (copy) {
                if (ti->hIcon) {
                    DestroyIcon(ti->hIcon);
                }
                ti->hIcon = copy;
            }
        }
        RenderFinderBar();
    }
}

void RequestShellTrayIcons() {
    g_bar.ignoreTaskbarCreatedUntil = GetTickCount64() + 4500;
    if (g_dock.taskbarCreatedMsg) {
        PostMessageW(HWND_BROADCAST, g_dock.taskbarCreatedMsg, 0, 0);
    }
}

LRESULT CALLBACK TrayClientWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_COPYDATA) {
        auto* cds = reinterpret_cast<COPYDATASTRUCT*>(lp);
        if (!cds) {
            return FALSE;
        }
        if (cds->dwData == kTrayIpcHello) {
            return TRUE;
        }
        if (cds->dwData == kTrayIpcFwd && cds->lpData && cds->cbData >= 8) {
            ProcessTrayIpcPacket(reinterpret_cast<const BYTE*>(cds->lpData), cds->cbData);
            return TRUE;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void DispatchTrayIconClick(const MirroredTrayIcon& ti, UINT mouseMsg, POINT screenPt) {
    if (!ti.ownerHwnd || !IsWindow(ti.ownerHwnd) || !ti.callbackMsg) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(ti.ownerHwnd, &pid);
    if (pid) {
        AllowSetForegroundWindow(pid);
    }
    if (ti.version >= NOTIFYICON_VERSION_4) {
        WPARAM w = MAKEWPARAM(screenPt.x, screenPt.y);
        LPARAM l = MAKELPARAM(mouseMsg, ti.uID);
        PostMessageW(ti.ownerHwnd, ti.callbackMsg, w, l);
        if (mouseMsg == WM_RBUTTONUP) {
            PostMessageW(ti.ownerHwnd, ti.callbackMsg, w, MAKELPARAM(WM_CONTEXTMENU, ti.uID));
        } else if (mouseMsg == WM_LBUTTONUP) {
            PostMessageW(ti.ownerHwnd, ti.callbackMsg, w, MAKELPARAM(NIN_SELECT, ti.uID));
        }
    } else {
        PostMessageW(ti.ownerHwnd, ti.callbackMsg, ti.uID, mouseMsg);
    }
}

void InitGlassPopupWindowShell(HWND hwnd,
                               float widthPx,
                               float heightPx,
                               float cornerPx,
                               wuc::Desktop::DesktopWindowTarget& target,
                               wuc::ContainerVisual& root,
                               wuc::ContainerVisual& glassContainer,
                               wuc::CompositionPathGeometry& clipGeom,
                               wuc::SpriteVisual& fallbackBackdrop,
                               wuc::SpriteVisual& fallbackTint,
                               wuc::CompositionDrawingSurface& uiSurface,
                               wuc::CompositionSurfaceBrush& uiBrush,
                               wuc::SpriteVisual& uiVisual,
                               bool separateCards = false) {
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    const BOOL hb = TRUE;
    DwmSetWindowAttribute(hwnd, kDwmUseHostBackdropBrush, &hb, sizeof(hb));

    auto& c = g_gfx.compositor;
    auto desk = c.as<ICompositorDesktopInteropLocal>();
    if (FAILED(desk->CreateDesktopWindowTarget(hwnd, TRUE, winrt::put_abi(target))) || !target) {
        return;
    }
    root = c.CreateContainerVisual();
    target.Root(root);

    glassContainer = c.CreateContainerVisual();
    glassContainer.Size({widthPx, heightPx});
    clipGeom = c.CreatePathGeometry();
    if (auto p = MakeCompositionSquirclePath(0, 0, widthPx, heightPx, cornerPx)) {
        clipGeom.Path(p);
    }
    glassContainer.Clip(c.CreateGeometricClip(clipGeom));
    root.Children().InsertAtTop(glassContainer);

    if (hwnd != g_cc.hwnd && !separateCards) {
        const bool dark = g_dock.darkMode;
        fallbackBackdrop = c.CreateSpriteVisual();
        fallbackBackdrop.Size({widthPx, heightPx});
        fallbackBackdrop.Brush(
            CreateLiquidGlassBackdropBrush(c, g_dock.hostBackdrop, 16.f * g_dock.scale, dark ? 1.45f : 1.30f));
        glassContainer.Children().InsertAtTop(fallbackBackdrop);
        fallbackTint = c.CreateSpriteVisual();
        fallbackTint.Size({widthPx, heightPx});
        fallbackTint.Brush(c.CreateColorBrush(dark ? winrt::Windows::UI::Color{176, 20, 21, 27}
                                                   : winrt::Windows::UI::Color{196, 248, 249, 253}));
        glassContainer.Children().InsertAtTop(fallbackTint);
    }

    uiSurface = CreateDrawingSurface(widthPx, heightPx);
    uiBrush = c.CreateSurfaceBrush(uiSurface);
    uiBrush.Stretch(wuc::CompositionStretch::Fill);
    uiVisual = c.CreateSpriteVisual();
    uiVisual.Size({widthPx, heightPx});
    uiVisual.Brush(uiBrush);
    glassContainer.Children().InsertAtTop(uiVisual);
}

struct AlbumArt {
    std::vector<BYTE> pixels;
    static constexpr UINT side = 128;
};

struct TrackInfo {
    std::wstring title, artist;
    std::shared_ptr<AlbumArt> art;
    int bluetooth = -1;
    bool playing = false, seekable = false;
    double position = 0, duration = 0;
    ULONGLONG sampled = 0;

    float progress() const {
        if (duration <= 0)
            return 0;
        double elapsed = playing ? (GetTickCount64() - sampled) / 1000.0 : 0;
        return float(std::clamp((position + elapsed) / duration, 0.0, 1.0));
    }
};

struct MediaFeed {
    HANDLE worker = nullptr;
    HANDLE wake = nullptr;
    std::atomic<bool> active{false}, stop{false};
    std::atomic<double> seekTo{-1};  // seconds; -1 = nothing pending
    std::mutex lock;
    TrackInfo latest;
    HWND owner = nullptr;

#if defined(ISLANDS_MEDIA)
    using Manager = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager;
    using Status = winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus;

    template <typename Operation>
    auto readResult(const Operation& op) {
        ULONGLONG start = GetTickCount64();
        while (op.Status() == wf::AsyncStatus::Started) {
            if (stop.load() || !active.load() || GetTickCount64() - start >= 1800) {
                op.Cancel();
                throw winrt::hresult_error(E_ABORT);
            }
            Sleep(12);
        }
        return op.GetResults();
    }

    std::shared_ptr<AlbumArt> ReadCover(const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& ref) {
        if (!ref)
            return {};
        auto stream = readResult(ref.OpenReadAsync());
        if (!stream || !stream.Size() || stream.Size() > 8 * 1024 * 1024)
            return {};
        UINT size = static_cast<UINT>(stream.Size());
        winrt::Windows::Storage::Streams::DataReader reader(stream.GetInputStreamAt(0));
        if (readResult(reader.LoadAsync(size)) != size)
            return {};
        std::vector<uint8_t> data(size);
        reader.ReadBytes(winrt::array_view<uint8_t>(data.data(), data.data() + size));

        winrt::com_ptr<IWICImagingFactory> factory;
        winrt::com_ptr<IWICStream> bytes;
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::com_ptr<IWICBitmapFrameDecode> image;
        winrt::com_ptr<IWICBitmapScaler> scaler;
        winrt::com_ptr<IWICFormatConverter> convert;
        const UINT n = AlbumArt::side;
        if (FAILED(
                CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(factory.put()))) ||
            FAILED(factory->CreateStream(bytes.put())) || FAILED(bytes->InitializeFromMemory(data.data(), size)) ||
            FAILED(
                factory->CreateDecoderFromStream(bytes.get(), nullptr, WICDecodeMetadataCacheOnDemand, decoder.put())) ||
            FAILED(decoder->GetFrame(0, image.put())) || FAILED(factory->CreateBitmapScaler(scaler.put())) ||
            FAILED(scaler->Initialize(image.get(), n, n, WICBitmapInterpolationModeLinear)) ||
            FAILED(factory->CreateFormatConverter(convert.put())) ||
            FAILED(convert->Initialize(scaler.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                       WICBitmapPaletteTypeCustom)))
            return {};
        auto art = std::make_shared<AlbumArt>();
        art->pixels.resize(n * n * 4);
        if (FAILED(convert->CopyPixels(nullptr, 4 * n, n * n * 4, art->pixels.data())))
            return {};
        return art;
    }

#if defined(DECK_RADIO_STATUS)
    using Radio = winrt::Windows::Devices::Radios::Radio;
    struct BluetoothStatus {
        Radio device{nullptr};
        decltype(Radio::GetRadiosAsync()) pending{nullptr};
        ULONGLONG retryAt = 0;

        int poll() {
            using namespace winrt::Windows::Devices::Radios;
            try {
                if (!device && !pending && GetTickCount64() >= retryAt) {
                    retryAt = GetTickCount64() + 30000;
                    pending = Radio::GetRadiosAsync();
                }
                if (pending && pending.Status() != wf::AsyncStatus::Started) {
                    auto radios = pending.GetResults();
                    pending = nullptr;
                    for (const auto& item : radios) {
                        if (item.Kind() == RadioKind::Bluetooth) {
                            device = item;
                            break;
                        }
                    }
                }
                if (device) {
                    auto state = device.State();
                    if (state == RadioState::On)
                        return 1;
                    if (state == RadioState::Off || state == RadioState::Disabled)
                        return 0;
                }
            } catch (...) {
                device = nullptr;
                pending = nullptr;
            }
            return -1;
        }
    };
#endif

    void run() {
#if defined(DECK_RADIO_STATUS)
        BluetoothStatus radio;
#endif
        Manager manager{nullptr};
        std::wstring key;
        std::shared_ptr<AlbumArt> cached;
        while (!stop.load()) {
            if (!active.load()) {
                manager = nullptr;
                cached.reset();
                key.clear();
                WaitForSingleObject(wake, INFINITE);
                continue;
            }
            TrackInfo next;
#if defined(DECK_RADIO_STATUS)
            next.bluetooth = radio.poll();
#endif
            try {
                if (!manager)
                    manager = readResult(Manager::RequestAsync());
                if (manager) {
                    if (auto session = manager.GetCurrentSession()) {
                        const double wanted = seekTo.exchange(-1);
                        if (wanted >= 0) {
                            try {
                                auto tl = session.GetTimelineProperties();
                                readResult(session.TryChangePlaybackPositionAsync(tl.StartTime().count() +
                                                                                  int64_t(wanted * 1e7)));
                                Sleep(250);
                            } catch (...) {
                            }
                        }
                        auto info = session.GetPlaybackInfo();
                        next.seekable = info && info.Controls() && info.Controls().IsPlaybackPositionEnabled();
                        next.playing = info && info.PlaybackStatus() == Status::Playing;
                        auto properties = readResult(session.TryGetMediaPropertiesAsync());
                        if (properties) {
                            next.title = properties.Title().c_str();
                            next.artist = properties.Artist().c_str();
                            std::wstring id = session.SourceAppUserModelId().c_str();
                            id += L"\n" + next.title + L"\n" + next.artist;
                            if (id != key) {
                                key = id;
                                cached.reset();
                            }
                            try {
                                if (!cached && active.load())
                                    cached = ReadCover(properties.Thumbnail());
                            } catch (...) {
                            }
                            next.art = cached;
                        }
                        try {
                            if (auto timeline = session.GetTimelineProperties()) {
                                auto start = timeline.StartTime().count();
                                next.duration = (timeline.EndTime().count() - start) / 1e7;
                                next.position = (timeline.Position().count() - start) / 1e7;
                                if (next.playing) {
                                    double lag = (winrt::clock::now() - timeline.LastUpdatedTime()).count() / 1e7;
                                    next.position += std::clamp(lag, 0.0, 86400.0);
                                }
                            }
                        } catch (...) {
                        }
                    }
                }
            } catch (...) {
                manager = nullptr;
            }
#if defined(DECK_RADIO_STATUS)
            if (radio.pending)
                next.bluetooth = radio.poll();
#endif
            if (!stop.load() && active.load()) {
                next.sampled = GetTickCount64();
                {
                    std::lock_guard guard(lock);
                    latest = std::move(next);
                }
                PostMessageW(owner, kWmTrackChanged, 0, 0);
            }
            WaitForSingleObject(wake, 2000);
        }
    }

    static DWORD WINAPI ReadThread(void* context) {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            try {
                static_cast<MediaFeed*>(context)->run();
            } catch (...) {
            }
            winrt::uninit_apartment();
        } catch (...) {
        }
        return 0;
    }
#endif

    void setEnabled(bool enabled) {
        active.store(enabled);
#if defined(ISLANDS_MEDIA)
        if (enabled && !worker) {
            owner = g_bar.hwnd;
            if (!wake)
                wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (wake)
                worker = CreateThread(nullptr, 0, ReadThread, this, 0, nullptr);
            return;
        }
#endif
        if (wake)
            SetEvent(wake);
        if (!enabled) {
            std::lock_guard guard(lock);
            latest = {};
        }
    }

    void shutdown() {
        stop.store(true);
        if (wake)
            SetEvent(wake);
        if (worker) {
            WaitForSingleObject(worker, INFINITE);
            CloseHandle(worker);
            worker = nullptr;
        }
        if (wake)
            CloseHandle(wake);
        wake = nullptr;
    }
};

MediaFeed mediaFeed;
constexpr UINT_PTR kCenterMotionTimer = 53, kCenterActionTimer = 54;
constexpr UINT kCenterAction = WM_APP + 119, kDismissCenter = WM_APP + 120;
constexpr WCHAR kCenterShadeClass[] = L"LiquidDeckShade";
struct CenterMotion {
    bool running = false, closing = false, armed = false, pending = false;
    float visible = 1.f, start = 0.f;
    ULONGLONG began = 0, last = 0, tap = 0;
    LPARAM point = 0;
    int shadeAlpha = -1;
    bool pointerPending = false, compositorMotion = false;

    float pointerX = 0, pointerY = 0;
    ULONGLONG brightnessWrite = 0;
};
CenterMotion centerMotion;
bool centerSwitching = false;
ULONGLONG lastDeckClose = 0;
bool RequestCenterFrame() {
    auto& m = centerMotion;
    if (!m.armed && g_cc.open && g_cc.hwnd && g_settings.centerAnimations) {
        m.last = GetTickCount64();
        m.armed = SetTimer(g_cc.hwnd, kCenterMotionTimer, 15, nullptr) != 0;
    }
    return m.armed;
}
TrackInfo shownTrack;

struct Calculation {
    std::wstring expression, result;
};
std::vector<Calculation> calcLog;
struct PocketCalc {
    std::wstring entry = L"0";
    double left = 0;
    wchar_t op = 0;
    bool replace = true, waiting = false, error = false;
    static std::wstring show(double n) {
        std::wostringstream os;
        os.imbue(std::locale::classic());
        os.precision(12);
        os << (n == 0 ? 0.0 : n);
        return os.str();
    }
    double value() const {
        std::wistringstream is(entry);
        is.imbue(std::locale::classic());
        double n = 0;
        is >> n;
        return n;
    }
    void result(double n) {
        error = !std::isfinite(n);
        entry = error ? L"Error" : show(n);
        replace = true;
        waiting = false;
    }
    void press(wchar_t k) {
        bool digit = k >= L'0' && k <= L'9';
        if (k == L'C' || (error && (digit || k == L'.' || k == 8)))
            *this = PocketCalc{};
        if (error || k == L'C')
            return;
        if (digit || k == L'.') {
            if (replace)
                entry = L"0";
            replace = waiting = false;
            if (k == L'.' && entry.find(L'.') != std::wstring::npos)
                return;
            if (digit && (entry == L"0" || entry == L"-0"))
                entry.pop_back();
            if (entry.size() < 14)
                entry += k;
            return;
        }
        if (k == 8) {
            if (waiting)
                return;
            if (replace || entry.size() < 2)
                entry = L"0";
            else
                entry.pop_back();
            if (entry == L"-")
                entry = L"0";
            replace = false;
            return;
        }
        if (k == L'~') {
            if (waiting) {
                entry = L"0";
                waiting = replace = false;
            }
            if (entry.front() == L'-')
                entry.erase(0, 1);
            else
                entry.insert(0, 1, L'-');
            if (entry == L"-0")
                replace = false;
            return;
        }
        double n = value();
        if (k == L'%') {
            if (!waiting)
                result((op == L'+' || op == L'-') ? left * (n / 100) : n / 100);
            return;
        }
        if (k != L'+' && k != L'-' && k != L'*' && k != L'/' && k != L'=')
            return;
        if (op && !waiting) {
            if (op == L'/' && n == 0) {
                entry = L"Error";
                error = true;
                return;
            }
            auto expression = show(left) + L" " + (op == L'*' ? L'×' : op == L'/' ? L'÷' : op) + L" " + show(n);
            n = op == L'+' ? left + n : op == L'-' ? left - n : op == L'*' ? left * n : left / n;
            if (std::isfinite(n)) {
                if (calcLog.size() >= 20)
                    calcLog.pop_back();
                calcLog.insert(calcLog.begin(), Calculation{std::move(expression), show(n)});
            }
        }
        left = n;
        result(n);
        op = k == L'=' ? 0 : k;
        waiting = op != 0;
    }
};
constexpr wchar_t kCalcKeys[] = L"C~%/789*456-123+0.\b=";
constexpr const wchar_t* kCalcNames[] = {L"AC", L"±", L"%", L"÷", L"7", L"8", L"9", L"×", L"4", L"5",
                                         L"6",  L"−", L"1", L"2", L"3", L"+", L"0", L".", L"⌫", L"="};

enum class CenterPage { Home, Mixer, Calculator, History };
struct AppVolume {
    winrt::com_ptr<ID2D1Bitmap> cachedIcon;
    winrt::com_ptr<ISimpleAudioVolume> control;
    winrt::com_ptr<IWICBitmapSource> icon;
    std::wstring label;
    float level = 0;
    BOOL muted = FALSE;
    bool active = false;
    bool read() {
        return control && SUCCEEDED(control->GetMasterVolume(&level)) && SUCCEEDED(control->GetMute(&muted));
    }
};
struct PanelTools {
    struct Font {
        float px;
        bool glyph, bold;
        winrt::com_ptr<IDWriteTextFormat> face;
    };
    std::vector<Font> fonts;
    std::shared_ptr<AlbumArt> coverSource;
    winrt::com_ptr<ID2D1Bitmap1> coverBitmap;
    CenterPage page = CenterPage::Home;
    PocketCalc calc;
    std::vector<AppVolume> apps;
    D2D1_RECT_F back{}, resetVolume{}, refresh{}, prev{}, next{}, keys[20]{}, mute[4]{}, track[4]{};
    D2D1_RECT_F historyBtn{}, historyRow[5]{};
    int historyOffset = 0;
    int first = 0, drag = -1, hover = -1;
    bool failed = false;
    ULONGLONG messageUntil = 0;
    std::wstring message;

    void scan() {
        messageUntil = 0;
        first = 0;
        drag = -1;
        apps.clear();
        failed = true;
        if (!g_sysCom.mmEnum)
            GetMasterAudioEndpoint();
        winrt::com_ptr<IMMDevice> device;
        winrt::com_ptr<IAudioSessionManager2> manager;
        winrt::com_ptr<IAudioSessionEnumerator> sessions;
        int count = 0;
        if (!g_sysCom.mmEnum || FAILED(g_sysCom.mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, device.put())) ||
            !device ||
            FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, manager.put_void())) ||
            !manager || FAILED(manager->GetSessionEnumerator(sessions.put())) || !sessions ||
            FAILED(sessions->GetCount(&count)))
            return;
        failed = false;
        for (int i = 0; i < count; ++i) {
            winrt::com_ptr<IAudioSessionControl> session;
            winrt::com_ptr<IAudioSessionControl2> details;
            AudioSessionState state{};
            AppVolume item;
            if (FAILED(sessions->GetSession(i, session.put())) || !session || FAILED(session->GetState(&state)) ||
                state == AudioSessionStateExpired ||
                FAILED(session->QueryInterface(__uuidof(IAudioSessionControl2), details.put_void())) ||
                FAILED(session->QueryInterface(__uuidof(ISimpleAudioVolume), item.control.put_void())) || !item.read())
                continue;
            item.active = state == AudioSessionStateActive;
            DWORD pid = 0;
            details->GetProcessId(&pid);
            auto path = GetProcessExePath(pid);
            if (details->IsSystemSoundsSession() == S_OK)
                item.label = L"System sounds";
            else if (!path.empty()) {
                item.label = PathFindFileNameW(path.c_str());
                if (item.label.size() > 4 && !_wcsicmp(item.label.c_str() + item.label.size() - 4, L".exe"))
                    item.label.resize(item.label.size() - 4);
                item.icon = LoadIconFromPath(path, 48);
            } else {
                LPWSTR name = nullptr;
                session->GetDisplayName(&name);
                if (name && *name && *name != L'@')
                    item.label = name;
                CoTaskMemFree(name);
            }
            if (item.label.empty())
                item.label = L"App " + std::to_wstring(pid);
            apps.push_back(std::move(item));
        }
        std::stable_sort(apps.begin(), apps.end(), [](const auto& a, const auto& b) { return a.active > b.active; });
    }
    void resetAllVolumes() {
        const int previous = first;
        scan();
        if (!apps.empty())
            first = std::min(previous, 4 * ((int(apps.size()) - 1) / 4));
        int ok = 0;
        for (auto& app : apps) {
            if (SUCCEEDED(app.control->SetMasterVolume(1.f, nullptr)) && app.read() && app.level >= .999f)
                ++ok;
            else
                failed = true;
        }
        if (apps.empty())
            message = failed ? L"Output unavailable" : L"No sessions";
        else if (failed)
            message = std::to_wstring(ok) + L" of " + std::to_wstring(apps.size()) + L" at 100%";
        else
            message = L"Volumes at 100%";
        messageUntil = GetTickCount64() + 2200;
    }
    int visible() const {
        return std::clamp(int(apps.size()) - first, 0, 4);
    }
    void readLevels() {
        for (int i = 0; i < visible(); ++i)
            if (i != drag && !apps[first + i].read())
                failed = true;
    }
    void slide(float x) {
        if (drag < 0 || drag >= visible())
            return;
        messageUntil = 0;
        auto& a = apps[first + drag];
        auto r = track[drag];
        float v = std::clamp((x - r.left) / std::max(1.f, r.right - r.left), 0.f, 1.f);
        if (v == a.level && (!a.muted || v == 0))
            return;
        if (FAILED(a.control->SetMasterVolume(v, nullptr))) {
            failed = true;
            return;
        }
        a.level = v;
        if (v > 0 && a.muted && SUCCEEDED(a.control->SetMute(FALSE, nullptr)))
            a.muted = FALSE;
    }
    int hit(float x, float y) const {
        auto inside = [&](const D2D1_RECT_F& r) { return PointInRectF(r, x, y); };
        if (inside(back))
            return 1;
        if (page == CenterPage::Calculator) {
            if (inside(historyBtn))
                return 6;
            for (int i = 0; i < 20; ++i)
                if (inside(keys[i]))
                    return 10 + i;
        } else if (page == CenterPage::History) {
            if (inside(historyBtn))
                return 7;
            if (historyOffset > 0 && inside(prev))
                return 8;
            if (historyOffset + 5 < int(calcLog.size()) && inside(next))
                return 9;
            for (int i = 0; i < 5 && i + historyOffset < int(calcLog.size()); ++i)
                if (inside(historyRow[i]))
                    return 50 + i;
        } else if (page == CenterPage::Mixer) {
            if (inside(resetVolume))
                return 2;
            if (inside(refresh))
                return 5;
            if (first > 0 && inside(prev))
                return 3;
            if (first + 4 < int(apps.size()) && inside(next))
                return 4;
            for (int i = 0; i < visible(); ++i) {
                if (inside(mute[i]))
                    return 30 + i;
                if (inside(track[i]))
                    return 40 + i;
            }
        }
        return -1;
    }
};
PanelTools centerTools;

namespace Side {
extern IFileOpenDialog* activePicker;
void refreshEdit();
}
namespace DeckOrder {
struct QuickLink {
    PCWSTR label, uri;
    Ico icon;
};
constexpr QuickLink systemLinks[] = {{L"Display", L"ms-settings:display", Ico::Sun},
                                     {L"Sound", L"ms-settings:sound", Ico::Speaker2},
                                     {L"Notifications", L"ms-settings:notifications", Ico::Bell},
                                     {L"Battery", L"ms-settings:batterysaver", Ico::Battery},
                                     {L"Personalization", L"ms-settings:personalization", Ico::Appearance},
                                     {L"Windows Update", L"ms-settings:windowsupdate", Ico::Reverse},
                                     {L"Volume mixer", L"ms-settings:apps-volume", Ico::Mixer}};
const QuickLink* lookup(const std::wstring& path) {
    for (auto& item : systemLinks)
        if (path == item.uri)
            return &item;
    return nullptr;
}
bool executable(const std::wstring& path) {
    if (path.size() < 7 || path.size() > 1024 || path[1] != L':' || path[2] != L'\\' ||
        path.find_first_of(L"|\"/:*?<>", 2) != std::wstring::npos ||
        _wcsicmp(path.c_str() + path.size() - 4, L".exe") != 0)
        return false;
    wchar_t root[] = {path[0], L':', L'\\', 0};
    if (GetDriveTypeW(root) != DRIVE_FIXED)
        return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}
struct LinkIcon {
    std::wstring path, name;
    winrt::com_ptr<IWICBitmapSource> image;
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    void load(const std::wstring& value) {
        if (path == value)
            return;
        path = value;
        image = nullptr;
        bitmap = nullptr;
        name = value.substr(value.find_last_of(L"\\") + 1);
        if (name.size() > 4)
            name.resize(name.size() - 4);
        if (executable(value))
            image = LoadIconFromPath(value, 64);
    }
};
LinkIcon icons[16];
void launch(std::wstring path) {
    if (path == L"-")
        return;
    const auto* item = lookup(path);
    if (!item && !executable(path)) {
        MessageBoxW(g_bar.hwnd, L"Choose an existing app in Edit Controls.", L"Liquid Deck", MB_ICONINFORMATION);
        return;
    }
    if (reinterpret_cast<INT_PTR>(
            ShellExecuteW(nullptr, L"open", item ? item->uri : path.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) <= 32)
        MessageBoxW(g_bar.hwnd, L"Windows could not open this shortcut.", L"Liquid Deck", MB_ICONWARNING);
}
std::wstring chooseApp(HWND owner) {
    winrt::com_ptr<IFileOpenDialog> dlg;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dlg.put()))))
        return {};
    COMDLG_FILTERSPEC filter{L"Applications", L"*.exe"};
    dlg->SetFileTypes(1, &filter);
    dlg->SetTitle(L"Choose a local app for Liquid Deck");
    dlg->SetOptions(FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST | FOS_DONTADDTORECENT);
    Side::activePicker = dlg.get();
    HRESULT result = dlg->Show(owner);
    Side::activePicker = nullptr;
    winrt::com_ptr<IShellItem> item;
    PWSTR raw = nullptr;
    if (g_quitting || FAILED(result) || FAILED(dlg->GetResult(item.put())) ||
        FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &raw)) || !raw)
        return {};
    std::wstring path(raw);
    CoTaskMemFree(raw);
    if (executable(path))
        return path;
    MessageBoxW(owner, L"Choose an .exe file on a local fixed drive.", L"Liquid Deck", MB_ICONINFORMATION);
    return {};
}
void changeShortcut(HWND owner, int id) {
    if (id < 0 || id >= 16 || editor.modal || !editor.active)
        return;
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return;
    const auto old = editor.draft.links[id];
    AppendMenuW(menu, MF_STRING, 1, L"Choose app…");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    for (size_t i = 0; i < std::size(systemLinks); ++i)
        AppendMenuW(menu, MF_STRING | (old == systemLinks[i].uri ? MF_CHECKED : 0), 10 + i, systemLinks[i].label);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    if (old != L"-")
        AppendMenuW(menu, MF_STRING, 2, L"Remove from panel");
    if (!old.empty())
        AppendMenuW(menu, MF_STRING, 3, L"Restore original control");
    POINT pt{};
    GetCursorPos(&pt);
    editor.modal = true;
    Side::picking = true;
    SetForegroundWindow(owner);
    int command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, pt.x, pt.y, 0, owner, nullptr);
    DestroyMenu(menu);
    std::wstring value;
    try {
        if (command == 1 && !g_quitting && g_cc.hwnd == owner)
            value = chooseApp(owner);
        if (command == 2)
            value = L"-";
        if (command >= 10 && command < 10 + int(std::size(systemLinks)))
            value = systemLinks[command - 10].uri;
    } catch (...) {
        Side::activePicker = nullptr;
    }
    Side::picking = false;
    editor.modal = false;
    if (g_cc.hwnd != owner || !editor.active || g_quitting)
        return;
    if (command == 3 || !value.empty())
        editor.draft.links[id] = std::move(value);
    editor.selected = -1;
    editor.clearPointer();
    SetFocus(owner);
}
}  // namespace DeckOrder

void RenderControlCenter() {
    if (!g_cc.open || !g_cc.uiSurface || !g_gfx.dwriteFactory)
        return;
    auto layout = DeckOrder::editor.frame(g_cc.layout);
    const float s = layout.scale;
    const bool dark = true;
    const auto ink = dark ? D2D1::ColorF(1.f, 1.f, 1.f, .98f) : D2D1::ColorF(.05f, .06f, .12f, .97f);
    const auto muted = dark ? D2D1::ColorF(.94f, .96f, 1.f, .80f) : D2D1::ColorF(.08f, .10f, .16f, .72f);
    auto& state = g_cc;
    state.rcWifi = layout.actions[0];
    state.rcNet = layout.actions[1];
    state.rcBt = layout.actions[2];
    state.rcDarkMode = layout.actions[3];
    state.rcMaterial = layout.actions[4];
    state.rcFocus = layout.actions[5];
    state.rcShot = layout.quick[0];
    state.rcLock = layout.quick[1];
    state.rcTaskMgr = layout.quick[2];
    state.rcSettings = layout.quick[3];
    state.rcPrev = layout.buttons[0];
    state.rcPlay = layout.buttons[1];
    state.rcNext = layout.buttons[2];
    state.rcSeek = {-1, -1, -1, -1};
    state.rcBrightTrack = {-1, -1, -1, -1};
    state.rcVolMuteBtn = {-1, -1, -1, -1};
    state.rcMixer = layout.mixer;
    state.rcCardSeek = {-1, -1, -1, -1};
    state.rcAirPlay = {-1, -1, -1, -1};
    for (int i = 0; i < 5; ++i)
        state.rcExtra[i] = (layout.vertical || i == 4) ? layout.extra[i] : D2D1_RECT_F{-1, -1, -1, -1};
    panelLenses.shapes.clear();
    if (!PanelGlassOnly())
        panelLenses.shapes.push_back({{0, 0, layout.width, layout.height}, 18.f * s});

    DrawCompositionSurface(state.uiSurface, [&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        if (FAILED(dc->CreateSolidColorBrush(ink, brush.put())))
            return;
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        auto format = [&](float size, bool glyph, bool bold) {
            winrt::com_ptr<IDWriteTextFormat> f;
            auto& fonts = centerTools.fonts;
            for (const auto& entry : fonts) {
                if (entry.px == size * s && entry.glyph == glyph && entry.bold == bold) {
                    f = entry.face;
                    break;
                }
            }
            if (!f) {
                g_gfx.dwriteFactory->CreateTextFormat(glyph ? L"Segoe MDL2 Assets" : ResolveFontFamily().c_str(), nullptr,
                                                      bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                                                      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size * s,
                                                      L"en-us", f.put());
                if (f && fonts.size() < 20)
                    fonts.push_back({size * s, glyph, bold, f});
            }
            if (f) {
                f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                f->SetTextAlignment(glyph ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
                f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            }
            return f;
        };
        auto title = format(12.5f, false, true);
        auto sub = format(10.8f, false, false);
        auto key = format(16, true, false);
        auto text = [&](const std::wstring& str, IDWriteTextFormat* f, D2D1_RECT_F r, D2D1_COLOR_F color) {
            if (!f || str.empty() || r.right <= r.left || r.bottom <= r.top)
                return;
            brush->SetColor(color);
            dc->DrawText(str.c_str(), UINT32(str.size()), f, r, brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        };
        auto fill = [&](D2D1_RECT_F r, float radius, D2D1_COLOR_F color) {
            if (r.right <= r.left || r.bottom <= r.top)
                return;
            brush->SetColor(color);
            dc->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush.get());
        };
        auto radiusFor = [&](D2D1_RECT_F r, bool player) {
            float w = r.right - r.left, h = r.bottom - r.top;
            float limit = .5f * std::min(w, h);
            if (player) {
                float radius = s * float(g_settings.mediaRadius);
                if (layout.corner)
                    radius = std::max(radius, .49f * limit);
                return std::min(limit, radius);
            }
            if (layout.vertical)
                return limit;
            if (g_settings.controlShape == ControlShape::Square)
                return std::min(12 * s, limit);
            if (centerTools.page == CenterPage::Home) {
                if (w <= 1.6f * h)
                    return limit;
                const float amount = g_settings.tileRadius / 40.f;
                return limit * amount * (2.f - amount);
            }
            return std::min(s * float(g_settings.tileRadius), limit);
        };
        auto tile = [&](D2D1_RECT_F r, int zone, bool player = false) {
            float radius = radiusFor(r, player);
            if (PanelGlassOnly())
                panelLenses.shapes.push_back({r, radius});
            const bool hot = zone > 0 && zone == state.hoverZone;
            float alpha = g_settings.controlDarkness * .01f;
            if (!g_settings.pureBlur)
                alpha = 1.f - (1.f - alpha) * (1.f - g_settings.liquidBlack * .01f);
            fill(r, radius, D2D1::ColorF(0, 0, 0, alpha));
            if (hot)
                fill(r, radius, D2D1::ColorF(1, 1, 1, .12f));
        };
        const auto& status = g_bar.status;
        bool wifi = status.netKind == 1;
        D2D1_COLOR_F white = D2D1::ColorF(1, 1, 1, 1);
        winrt::com_ptr<ID2D1StrokeStyle1> roundStroke;
        {
            D2D1_STROKE_STYLE_PROPERTIES1 sp{};
            sp.startCap = sp.endCap = sp.dashCap = D2D1_CAP_STYLE_ROUND;
            sp.lineJoin = D2D1_LINE_JOIN_ROUND;
            sp.miterLimit = 10.f;
            g_gfx.d2dFactory->CreateStrokeStyle(&sp, nullptr, 0, roundStroke.put());
        }
        auto paintIcon = [&](Ico id, D2D1_RECT_F where, float size, D2D1_COLOR_F color, float dx, float dy) {
            if (state.tapPhase < 1 && PointInRectF(where, state.tapX, state.tapY))
                size *= 1.f - .17f * std::sin(3.14159265f * state.tapPhase);
            const float k = size * s / 24.f;
            const float cx = (where.left + where.right) * .5f + dx;
            const float cy = (where.top + where.bottom) * .5f + dy;
            auto point = [&](const float* p) { return D2D1::Point2F(cx + (p[0] - 12) * k, cy + (p[1] - 12) * k); };
            brush->SetColor(color);
            const float* p = kIconData[int(id)];
            while (*p >= 0) {
                const int type = int(p[0]), count = int(p[2]);
                const float width = p[1];
                p += 3;
                if (type == 2) {
                    dc->FillEllipse(D2D1::Ellipse(point(p), width * k, width * k), brush.get());
                } else {
                    winrt::com_ptr<ID2D1PathGeometry> path;
                    winrt::com_ptr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(path.put())) &&
                        SUCCEEDED(path->Open(sink.put()))) {
                        sink->SetFillMode(D2D1_FILL_MODE_ALTERNATE);
                        sink->BeginFigure(point(p), type == 0 ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
                        for (int i = 1; i < count; ++i) {
                            const float* q = p + 2 * i;
                            if (q[0] == -2.f && i + 1 < count) {
                                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                                sink->BeginFigure(point(q + 2), D2D1_FIGURE_BEGIN_FILLED);
                                ++i;
                            } else if (q[0] == -3.f && i + 3 < count) {
                                sink->AddBezier(D2D1::BezierSegment(point(q + 2), point(q + 4), point(q + 6)));
                                i += 3;
                            } else
                                sink->AddLine(point(q));
                        }
                        sink->EndFigure(type == 0 ? D2D1_FIGURE_END_CLOSED : D2D1_FIGURE_END_OPEN);
                        if (SUCCEEDED(sink->Close())) {
                            if (type == 0)
                                dc->FillGeometry(path.get(), brush.get());
                            else
                                dc->DrawGeometry(path.get(), brush.get(), width * k, roundStroke.get());
                        }
                    }
                }
                p += 2 * count;
            }
        };
        auto vicon = [&](Ico id, D2D1_RECT_F where, float size, D2D1_COLOR_F color) {
            paintIcon(id, where, size, color, 0, 0);
        };
        auto follow = [&](int i, float value, bool held) {
            value = std::clamp(value, 0.f, 1.f);
            state.targetLevel[i] = value;
            float& shown = state.shownLevel[i];
            if (shown < 0.f || std::abs(shown - value) < .001f)
                shown = value;
            if (!g_settings.centerAnimations ||
                ((shown != value || state.pressure[i] != (held ? 1.f : 0.f)) && !RequestCenterFrame())) {
                shown = value;
                state.pressure[i] = held ? 1.f : 0.f;
            }
            return shown;
        };
        auto drawContents = [&] {
            auto& tools = centerTools;
            auto calcShortcut = [&] {
                const auto& r = layout.quick[4];
                tile(r, 24);
                vicon(Ico::Calculator, r, float(g_settings.iconSize) + (layout.vertical ? 9.f : 4.f), white);
            };
            if (tools.page != CenterPage::Home) {
                const float left = layout.bodyLeft + 10 * s, right = layout.width - 10 * s;
                const float top = 10 * s, bottom = layout.height - 10 * s, gap = 7 * s;
                const auto paper = D2D1::ColorF(.025f, .03f, .07f, .29f);
                auto center = format(13, false, true);
                if (center)
                    center->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                auto chip = [&](D2D1_RECT_F r, int id, D2D1_COLOR_F shade) {
                    tile(r, 0);
                    float radius = radiusFor(r, false);
                    fill(r, radius, shade);
                    if (tools.hover == id)
                        fill(r, radius, D2D1::ColorF(1, 1, 1, .16f));
                };
                const bool calc = tools.page == CenterPage::Calculator;
                const float header = calc ? std::min(78 * s, (bottom - top) * .21f) : 42 * s;
                tools.back = {left, top, left + 42 * s, top + 42 * s};
                chip(tools.back, 1, paper);
                text(L"\uE72B", key.get(), tools.back, white);
                if (calc) {
                    tools.historyBtn = {right - 42 * s, top, right, top + 42 * s};
                    chip(tools.historyBtn, 6, paper);
                    text(L"\uE81C", key.get(), tools.historyBtn, white);
                    D2D1_RECT_F display{tools.back.right + gap, top, tools.historyBtn.left - gap, top + header};
                    chip(display, 0, D2D1::ColorF(.025f, .03f, .065f, .54f));
                    auto value = tools.calc.entry;
                    float size = std::min(
                        32.f, (display.right - display.left - 32 * s) / (s * .66f * std::max(1.f, float(value.size()))));
                    auto digits = format(size, false, true);
                    if (digits)
                        digits->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    display.left += 14 * s;
                    display.right -= 16 * s;
                    if (tools.calc.op && !tools.calc.error) {
                        auto history = PocketCalc::show(tools.calc.left);
                        history += L"  ";
                        history += tools.calc.op;
                        text(history, sub.get(), {display.left, top + 2 * s, display.right, top + 18 * s},
                             D2D1::ColorF(.95f, .96f, 1, .78f));
                        display.top += 14 * s;
                    }
                    text(value, digits.get(), display, white);
                    auto digit = format(19, false, true);
                    if (digit)
                        digit->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    float w = (right - left - 3 * gap) / 4, h = (bottom - top - header - 5 * gap) / 5;
                    for (int i = 0; i < 20; ++i) {
                        float x = left + (i % 4) * (w + gap), y = top + header + gap + (i / 4) * (h + gap);
                        auto& r = tools.keys[i];
                        r = {x, y, x + w, y + h};
                        auto tint = i % 4 == 3 ? D2D1::ColorF(.98f, .43f, .055f, .86f)
                                    : i < 3    ? D2D1::ColorF(.28f, .31f, .39f, .63f)
                                               : paper;
                        if (i % 4 == 3 && tools.calc.waiting && tools.calc.op == kCalcKeys[i])
                            tint = D2D1::ColorF(1, .65f, .17f, 1);
                        chip(r, 10 + i, tint);
                        text(kCalcNames[i], digit.get(), r, white);
                    }
                    return;
                }
                if (tools.page == CenterPage::History) {
                    const int start = tools.historyOffset;
                    tools.historyBtn = {right - 64 * s, top, right, top + header};
                    chip(tools.historyBtn, 7, paper);
                    text(L"Clear", center.get(), tools.historyBtn, white);
                    D2D1_RECT_F titleBox{tools.back.right + gap, top, tools.historyBtn.left - gap, top + header};
                    chip(titleBox, 0, paper);
                    text(L"History", center.get(), titleBox, white);
                    const float foot = bottom - 36 * s;
                    tools.prev = {left, foot, left + 46 * s, bottom};
                    tools.next = {right - 46 * s, foot, right, bottom};
                    if (start > 0) {
                        chip(tools.prev, 8, paper);
                        text(L"\uE76B", key.get(), tools.prev, white);
                    }
                    if (start + 5 < int(calcLog.size())) {
                        chip(tools.next, 9, paper);
                        text(L"\uE76C", key.get(), tools.next, white);
                    }
                    D2D1_RECT_F page{tools.prev.right + gap, foot, tools.next.left - gap, bottom};
                    chip(page, 0, paper);
                    text(calcLog.empty()
                             ? L"No calculations"
                             : std::to_wstring(start / 5 + 1) + L" / " + std::to_wstring((calcLog.size() + 4) / 5),
                         center.get(), page, white);
                    float h = (foot - top - header - 6 * gap) / 5;
                    for (int i = 0; i < 5 && start + i < int(calcLog.size()); ++i) {
                        const float y = top + header + gap + i * (h + gap);
                        auto& row = tools.historyRow[i];
                        row = {left, y, right, y + h};
                        chip(row, 50 + i, paper);
                        auto& e = calcLog[start + i];
                        auto str = e.expression + L" = " + e.result;
                        auto face =
                            format(std::min(14.f, (right - left - 24 * s) / (s * .64f * float(str.size()))), false, true);
                        if (face)
                            face->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                        text(str, face.get(), {left + 10 * s, y, right - 10 * s, y + h}, white);
                    }
                    return;
                }
                tools.resetVolume = {right - 42 * s, top, right, top + header};
                chip(tools.resetVolume, 2, paper);
                text(L"\uE72C", key.get(), tools.resetVolume, white);
                D2D1_RECT_F head{tools.back.right + gap, top, tools.resetVolume.left - gap, top + header};
                chip(head, 0, paper);
                std::wstring caption = tools.hover == 2 ? L"Reset to 100%" : L"Volume mixer";
                if (GetTickCount64() < tools.messageUntil)
                    caption = tools.message;
                text(caption, center.get(), head, white);
                const float foot = bottom - 36 * s;
                tools.prev = {left, foot, left + 42 * s, bottom};
                tools.next = {right - 42 * s, foot, right, bottom};
                if (tools.first > 0) {
                    chip(tools.prev, 3, paper);
                    text(L"\uE76B", key.get(), tools.prev, white);
                }
                if (tools.first + 4 < int(tools.apps.size())) {
                    chip(tools.next, 4, paper);
                    text(L"\uE76C", key.get(), tools.next, white);
                }
                tools.refresh = {tools.prev.right + gap, foot, tools.next.left - gap, bottom};
                chip(tools.refresh, 5, paper);
                std::wstring hint = tools.failed ? L"Refresh list" : L"Refresh";
                if (!tools.failed && tools.apps.size() > 4)
                    hint += L"  ·  " + std::to_wstring(tools.first / 4 + 1) + L"/" +
                            std::to_wstring((tools.apps.size() + 3) / 4);
                text(hint, center.get(), tools.refresh, white);
                const float start = top + header + gap;
                const float rowH = std::min(80 * s, (foot - start - 4 * gap) / 4);
                if (!tools.visible()) {
                    D2D1_RECT_F empty{left, start, right, start + rowH};
                    chip(empty, 0, paper);
                    text(tools.failed ? L"Output unavailable" : L"No active audio apps", center.get(), empty, white);
                }
                for (int i = 0; i < tools.visible(); ++i) {
                    auto& a = tools.apps[tools.first + i];
                    const float y = start + i * (rowH + gap), cy = y + rowH * .5f;
                    D2D1_RECT_F row{left, y, right, y + rowH};
                    chip(row, 40 + i, paper);
                    auto& badge = tools.mute[i];
                    badge = {left + 4 * s, y, left + 49 * s, y + rowH};
                    const float cx = left + 26 * s, rad = std::min(14 * s, rowH * .33f);
                    auto& bmp = a.cachedIcon;
                    if (a.icon && !bmp)
                        dc->CreateBitmapFromWicBitmap(a.icon.get(), nullptr, bmp.put());
                    if (bmp) {
                        dc->DrawBitmap(bmp.get(), D2D1::RectF(cx - rad, cy - rad, cx + rad, cy + rad),
                                       a.muted ? .42f : 1.f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    } else
                        vicon(Ico::Note, badge, 20, white);
                    if (a.muted || tools.hover == 30 + i) {
                        fill({cx - 16 * s, cy - 16 * s, cx + 16 * s, cy + 16 * s}, 16 * s, D2D1::ColorF(0, 0, 0, .54f));
                        vicon(a.muted ? Ico::SpeakerOff : Ico::Speaker2, badge, 18, white);
                    }
                    const float tx = badge.right, end = right - 21 * s;
                    text(a.label, title.get(), {tx, y + 3 * s, end - 49 * s, cy}, white);
                    text(a.muted ? L"Muted" : std::to_wstring(int(std::lround(a.level * 100))) + L"%", sub.get(),
                         {end - 40 * s, y + 3 * s, end, cy}, white);
                    tools.track[i] = {tx, cy - 2 * s, end, y + rowH};
                    const float ry = cy + rowH * .18f, h = std::min(rowH * .13f, s * g_settings.sliderHeight * .5f);
                    fill({tx, ry - h, end, ry + h}, h, D2D1::ColorF(.02f, .03f, .07f, .45f));
                    if (state.mixerFirst != tools.first) {
                        state.mixerFirst = tools.first;
                        for (int j = 3; j < 7; ++j) {
                            state.shownLevel[j] = -1;
                            state.pressure[j] = 0;
                        }
                    }
                    float knob = tx + (end - tx) * follow(3 + i, a.level, tools.drag == i);
                    auto levelInk = D2D1::ColorF(1, 1, 1, a.muted ? .40f : .96f);
                    fill({tx, ry - h, knob, ry + h}, std::min(h, (knob - tx) * .5f), levelInk);
                    brush->SetColor(levelInk);
                    float dot = (6.f + 2.f * state.pressure[3 + i]) * s;
                    dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(knob, ry), dot, dot), brush.get());
                }
                return;
            }

            auto timeText = [](double seconds) {
                const int total = int(std::max(0.0, seconds));
                wchar_t out[16];
                swprintf_s(out, ARRAYSIZE(out), L"%d:%02d", total / 60, total % 60);
                return std::wstring(out);
            };
            auto player = [&](D2D1_RECT_F card) {
                tile(card, 0, true);
                const float height = card.bottom - card.top;
                const bool wide = layout.wide;
                const bool compactWide = layout.vertical && wide;
                const bool centeredPlayer = layout.vertical && !wide && g_settings.centerPlayer;
                const bool stacked = layout.corner || centeredPlayer || (!wide && height >= 134 * s);
                const float artSize = layout.corner    ? std::clamp(height - 92 * s, 23 * s, 57 * s)
                                      : centeredPlayer ? std::min(52 * s, height * .33f)
                                      : wide           ? std::min(height - 20 * s, (card.right - card.left) * .39f)
                                      : stacked        ? std::min(56 * s, height - 110 * s)
                                                       : std::clamp(height - 72 * s, 24 * s, 56 * s);
                D2D1_RECT_F cover{card.left + 12 * s, card.top + 10 * s, card.left + 12 * s + artSize,
                                  card.top + 10 * s + artSize};
                if (layout.corner)
                    DeckOrder::offset(cover, 3 * s, 3 * s);
                if (wide) {
                    cover.left = card.left + 10 * s;
                    cover.top = card.top + (height - artSize) * .5f;
                    cover.right = cover.left + artSize;
                    cover.bottom = cover.top + artSize;
                }
                bool drawn = false;
                if (shownTrack.art) {
                    const UINT px = AlbumArt::side;
                    auto props = D2D1::BitmapProperties1(
                        D2D1_BITMAP_OPTIONS_NONE,
                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                    auto& bitmap = centerTools.coverBitmap;
                    if (centerTools.coverSource != shownTrack.art) {
                        bitmap = nullptr;
                        centerTools.coverSource = shownTrack.art;
                    }
                    winrt::com_ptr<ID2D1BitmapBrush> round;
                    ID2D1RenderTarget* target = dc;
                    if (!bitmap)
                        dc->CreateBitmap(D2D1::SizeU(px, px), shownTrack.art->pixels.data(), 4 * px, &props,
                                         bitmap.put());
                    if (bitmap && SUCCEEDED(target->CreateBitmapBrush(bitmap.get(), nullptr, nullptr, round.put()))) {
                        const D2D1_MATRIX_3X2_F place = D2D1::Matrix3x2F::Scale(artSize / px, artSize / px) *
                                                        D2D1::Matrix3x2F::Translation(cover.left, cover.top);
                        round->SetTransform(&place);
                        dc->FillRoundedRectangle(D2D1::RoundedRect(cover, artSize * .23f, artSize * .23f), round.get());
                        drawn = true;
                    }
                }
                if (!drawn) {
                    fill(cover, artSize * .23f, D2D1::ColorF(1, 1, 1, .18f));
                    vicon(Ico::Note, cover, std::min(22.f, artSize / s * .6f), white);
                }
                if (compactWide) {
                    float l = cover.right + 8 * s, edge = layout.buttons[0].left - 2 * s;
                    float cy = card.top + (height - 13 * s) * .5f;
                    text(shownTrack.title.empty() ? L"Nothing playing" : shownTrack.title, title.get(),
                         {l, cy - 16 * s, edge, cy + 2 * s}, ink);
                    text(shownTrack.artist, sub.get(), {l, cy + 1 * s, edge, cy + 16 * s}, muted);
                    const Ico keys[] = {Ico::Prev, shownTrack.playing ? Ico::Pause : Ico::Play, Ico::Next};
                    for (int i = 0; i < 3; i++)
                        vicon(keys[i], layout.buttons[i], 23, white);
                    float y = card.bottom - 14 * s, right = card.right - 21 * s;
                    state.rcCardSeek = {l, y - 6 * s, right, y + 9 * s};
                    float f = follow(2, state.seekPreview >= 0 ? state.seekPreview : shownTrack.progress(),
                                     state.draggingSlider == 4);
                    fill({l, y - 2 * s, right, y + 2 * s}, 2 * s, D2D1::ColorF(1, 1, 1, .28f));
                    fill({l, y - 2 * s, l + f * (right - l), y + 2 * s}, 2 * s, white);
                    return;
                }
                D2D1_RECT_F airplay{card.right - 34 * s, card.top + 10 * s, card.right - 10 * s, card.top + 34 * s};
                if (layout.corner)
                    DeckOrder::offset(airplay, -4 * s, 4 * s);
                state.rcAirPlay = airplay;
                if (state.hoverZone == 8)
                    fill(airplay, 12 * s, D2D1::ColorF(1, 1, 1, .18f));
                vicon(Ico::AirPlay, airplay, 18, white);

                const float tx = stacked ? cover.left : cover.right + 10 * s;
                const float ty = centeredPlayer ? card.top + height * .49f - 5 * s
                                 : wide         ? card.top + 6 * s
                                 : stacked      ? cover.bottom + 3 * s
                                                : (cover.top + cover.bottom) * .5f - 16 * s;
                const float right = ty < airplay.bottom ? card.right - 38 * s : card.right - 12 * s;
                text(shownTrack.title.empty() ? L"Nothing playing" : shownTrack.title, title.get(),
                     {tx, ty, right, ty + 17 * s}, ink);
                if (!centeredPlayer)
                    text(shownTrack.artist, sub.get(), {tx, ty + 16 * s, right, ty + 31 * s}, muted);

                const bool dragging = state.draggingSlider == 3 || state.draggingSlider == 4;
                const float progress = state.seekPreview >= 0 ? state.seekPreview : shownTrack.progress();
                const float cy = card.bottom - (layout.corner ? 42.f : centeredPlayer ? 45.f : wide ? 21.f : 55.f) * s;
                float playback = follow(2, progress, dragging);
                const float half = ((layout.corner ? 1.7f : 2.5f) + 1.5f * state.pressure[2]) * s;
                D2D1_RECT_F rail{wide ? tx : card.left + 14 * s, cy - half, card.right - 14 * s, cy + half};
                if ((!centeredPlayer && !layout.corner) || shownTrack.duration > 0) {
                    fill(rail, half, D2D1::ColorF(1, 1, 1, .28f));
                    const float end = rail.left + (rail.right - rail.left) * playback;
                    D2D1_RECT_F done{rail.left, rail.top, end, rail.bottom};
                    fill(done, std::min(half, (end - rail.left) * .5f), D2D1::ColorF(1, 1, 1, .95f));
                    if (shownTrack.seekable && shownTrack.duration > 0) {
                        const float knob = (4.f + 3.f * state.pressure[2]) * s;
                        brush->SetColor(white);
                        dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(end, cy), knob, knob), brush.get());
                    }
                }
                state.rcCardSeek = {rail.left, cy - (wide ? 8.f : 10.f) * s, rail.right,
                                    cy + (layout.corner    ? 6.f
                                          : centeredPlayer ? 8.f
                                                           : 18.f) *
                                             s};
                if (!layout.corner && !centeredPlayer && shownTrack.duration > 0) {
                    auto small = format(9.5f, false, true);
                    D2D1_RECT_F times{rail.left, cy + 5 * s, rail.right - (wide ? 9 * s : 0.f), cy + 18 * s};
                    text(timeText(progress * shownTrack.duration), small.get(), times, muted);
                    if (small)
                        small->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    text(L"-" + timeText((1 - progress) * shownTrack.duration), small.get(), times, muted);
                }
                const Ico keys[] = {Ico::Prev, shownTrack.playing ? Ico::Pause : Ico::Play, Ico::Next};
                for (int i = 0; i < 3; ++i) {
                    auto r = layout.buttons[i];
                    if (state.hoverZone == 10 + i) {
                        D2D1_RECT_F glow{r.left + 4 * s, r.top, r.right - 4 * s, r.bottom};
                        fill(glow, 14 * s, D2D1::ColorF(1, 1, 1, .15f));
                    }
                    vicon(keys[i], r, i == 1 ? 26.f : 27.f, white);
                }
            };
            const int volumePct = std::clamp(status.volumePct, 0, 100);
            const Ico speaker = status.muted || volumePct == 0 ? Ico::SpeakerOff
                                : volumePct < 34               ? Ico::Speaker1
                                : volumePct < 67               ? Ico::Speaker2
                                                               : Ico::Speaker3;
            auto materialSwitch = [&] {
                auto r = layout.actions[4];
                tile(r, 5);
                vicon(Ico::Reverse, r, float(g_settings.iconSize) + (layout.vertical ? 8.f : 4.f),
                      g_settings.pureBlur ? D2D1::ColorF(.61f, .87f, 1.f, 1.f) : white);
            };
            auto gridSymbol = [&](D2D1_RECT_F r, float size) {
                float gx = (r.left + r.right) * .5f, gy = (r.top + r.bottom) * .5f;
                float unit = size * s * .43f;
                for (int j = -1; j <= 0; ++j)
                    for (int i = -1; i <= 0; ++i) {
                        float x = gx + i * unit, y = gy + j * unit;
                        fill({x + s, y + s, x + unit - s, y + unit - s}, unit * .22f, white);
                    }
            };
            auto custom = [&](int id) {
                auto& edit = DeckOrder::editor;
                const auto& link = edit.draft.links[id];
                if (link.empty())
                    return false;
                auto r = DeckOrder::rect(layout, id);
                const bool empty = link == L"-";
                if (empty && !edit.active)
                    return true;
                tile(r, 0);
                float cy = (r.top + r.bottom) * .5f;
                if (empty) {
                    float cx = (r.right + r.left) * .5f;
                    fill({cx - s, cy - 9 * s, cx + s, cy + 9 * s}, s, white);
                    fill({cx - 9 * s, cy - s, cx + 9 * s, cy + s}, s, white);
                    return true;
                }
                bool label = !layout.vertical && r.right - r.left > (layout.width - layout.bodyLeft - 20 * s) * .31f;
                float cx = label ? r.left + 30 * s : (r.left + r.right) * .5f;
                float d = std::min(17 * s, .32f * (r.bottom - r.top));
                D2D1_RECT_F badge{cx - d, cy - d, cx + d, cy + d};
                const auto* system = DeckOrder::lookup(link);
                auto& app = DeckOrder::icons[id];
                if (system)
                    vicon(system->icon, badge, 26, white);
                else {
                    app.load(link);
                    if (app.image && !app.bitmap)
                        dc->CreateBitmapFromWicBitmap(app.image.get(), nullptr, app.bitmap.put());
                    if (app.bitmap)
                        dc->DrawBitmap(app.bitmap.get(), badge, 1.f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    else
                        vicon(Ico::Gear, badge, 24, white);
                }
                if (label)
                    text(system ? std::wstring(system->label) : app.name, title.get(),
                         {r.left + 54 * s, r.top, r.right - 10 * s, r.bottom}, ink);
                return true;
            };
            if (layout.vertical) {
                if (!custom(11)) {
                    tile(layout.extra[4], 34);
                    gridSymbol(layout.extra[4], float(g_settings.iconSize) + 7.f);
                }
                const float big = float(g_settings.iconSize) + 10;
                const auto blue = Accent(.04f, .52f, 1.f);
                const auto green = Accent(.19f, .82f, .35f);
                const auto red = Accent(1.f, .27f, .23f);
                const auto orange = Accent(1.f, .62f, .04f);
                const auto yellow = Accent(1.f, .80f, 0.f);
                const auto indigo = Accent(.37f, .36f, .90f);
                auto button = [&](D2D1_RECT_F r, int zone, Ico id, bool on, D2D1_COLOR_F accent) {
                    int slot = zone >= 30 ? zone - 18 : zone >= 20 ? zone - 14 : zone - 1;
                    if (custom(slot))
                        return;
                    tile(r, zone);
                    if (on && g_settings.colorActive) {
                        const float radius = (r.right - r.left) * .5f;
                        auto tint =
                            D2D1::ColorF(.08f + accent.r * .74f, .12f + accent.g * .62f, .20f + accent.b * .79f, .70f);
                        fill(r, radius, tint);
                    } else if (on) {
                        fill(r, (r.right - r.left) * .5f, D2D1::ColorF(1, 1, 1, .93f));
                    }
                    vicon(id, r, big, on && !g_settings.colorActive ? accent : white);
                };
                SYSTEM_POWER_STATUS power{};
                const bool saver = GetSystemPowerStatus(&power) && reinterpret_cast<const BYTE*>(&power)[3] == 1;
                button(layout.actions[0], 1, Ico::Wifi, wifi, blue);
                button(layout.actions[1], 2, Ico::Bars, status.netKind != 0, green);
                button(layout.extra[0], 30, Ico::Airplane, false, orange);
                button(layout.actions[2], 3, Ico::Bluetooth, shownTrack.bluetooth == 1, blue);
                button(layout.extra[1], 31, Ico::Sun, false, orange);
                button(layout.extra[2], 32, Ico::Bell, status.muted, red);
                button(layout.quick[1], 21, Ico::Lock, false, red);
                button(layout.extra[3], 33, Ico::Battery, saver, yellow);
                button(layout.actions[3], 4, Ico::Appearance, g_settings.windowsDark, indigo);

                button(layout.quick[0], 20, Ico::Camera, false, blue);
                if (!custom(4))
                    materialSwitch();
                button(layout.quick[2], 22, Ico::Activity, false, blue);
                button(layout.quick[3], 23, Ico::Gear, false, blue);

                button(layout.actions[5], 6, Ico::Moon, false, indigo);
                if (!custom(10))
                    calcShortcut();
                player(layout.music);

                auto slider = [&](int index, D2D1_RECT_F r, float level, Ico id) {
                    level = follow(index, level,
                                   index == 1 ? state.draggingSlider == 2
                                              : (state.draggingSlider == 1 || state.draggingSlider == 3));
                    const float push = state.pressure[index];
                    if (g_settings.centerAnimations && push > 0.f) {
                        const float travel = 1.f - 2.f * level;
                        const float pulse = 4.f * push * (1.f - push);
                        const float growX = (3.1f * push + 1.05f * pulse) * s;
                        const float growY = (3.4f * push + 1.5f * pulse) * s;
                        const float lift = (travel * 3.5f - .45f) * s * push;
                        r.left -= growX;
                        r.right += growX;
                        r.top += lift - growY;
                        r.bottom += lift + growY;
                    }
                    tile(r, 0);
                    float height = r.bottom - r.top;
                    if (push > 0)
                        fill(r, (r.right - r.left) * .5f, D2D1::ColorF(1, 1, 1, .11f * push));
                    float radius = (r.right - r.left) * .5f;
                    if (level > 0) {
                        const float inset =
                            !g_settings.pureBlur && g_settings.glassEdgeDepth && g_settings.glassEdgeStrength
                                ? std::min(2.f * s, radius * .12f)
                                : 0.f;
                        dc->PushAxisAlignedClip(
                            D2D1::RectF(r.left, r.bottom - inset - (height - 2.f * inset) * level, r.right, r.bottom),
                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                        fill({r.left + inset, r.top + inset, r.right - inset, r.bottom - inset}, radius - inset,
                             D2D1::ColorF(1, 1, 1, inset > 0.f ? .80f : .93f));
                        dc->PopAxisAlignedClip();
                    }
                    D2D1_RECT_F where{r.left, r.bottom - height * .30f, r.right, r.bottom - height * .08f};
                    D2D1_COLOR_F tint = (id == Ico::Note || id == Ico::Sun) ? D2D1::ColorF(1.f, .77f, .035f, 1.f)
                                                                            : D2D1::ColorF(.02f, .68f, .97f, 1.f);
                    if (level < .30f && !g_settings.centerPlayer)
                        tint = D2D1::ColorF(.56f, .57f, .60f, 1.f);
                    paintIcon(id, where, big * (1.f + .11f * push), tint, 0, -push * s * (2.f + 2.f * level));
                    return r;
                };
                float song = state.seekPreview >= 0 ? state.seekPreview : shownTrack.progress();
                auto seek = layout.sliders[0];
                const bool bright = g_settings.showBrightness;
                const int pct =
                    state.brightnessPreview >= 0 ? state.brightnessPreview : std::clamp(status.brightnessPct, 0, 100);
                auto activeRail = slider(0, seek, bright ? pct * .01f : song, bright ? Ico::Sun : Ico::Note);
                if (bright)
                    state.rcBrightTrack = seek;
                else
                    state.rcSeek = seek;
                auto centered = format(11, false, true);
                if (centered)
                    centered->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                const std::wstring label =
                    bright ? std::to_wstring(pct) + L"%"
                           : (shownTrack.duration > 0 ? timeText(song * shownTrack.duration) : L"--:--");
                if (!g_settings.centerPlayer)
                    text(label, centered.get(),
                         {activeRail.left, activeRail.top + 10 * s, activeRail.right, activeRail.top + 28 * s},
                         state.shownLevel[0] > .88f ? D2D1::ColorF(.05f, .06f, .12f, 1) : ink);

                auto vol = layout.sliders[1];
                slider(1, vol, status.muted ? 0.f : volumePct / 100.f, speaker);
                state.rcVolTrack = vol;
                return;
            }
            const float icon = float(g_settings.iconSize);
            const auto blue = D2D1::ColorF(.025f, .49f, .96f, 1.f);
            const auto green = D2D1::ColorF(.04f, .64f, .35f, 1.f);
            const auto violet = D2D1::ColorF(.40f, .33f, .93f, 1.f);
            auto badgeText = format(13.5f, false, true);
            auto detailText = format(11.5f, false, false);
            auto shortcut = [&](int id, int zone, Ico symbol, PCWSTR label, const std::wstring& detail,
                                D2D1_COLOR_F accent, bool active = false) {
                if (custom(id))
                    return;
                auto r = DeckOrder::rect(layout, id);
                tile(r, zone);
                float h = r.bottom - r.top, w = r.right - r.left;
                bool compact = w < (layout.width - layout.bodyLeft - 20 * s) * .31f;
                float cy = (r.top + r.bottom) * .5f;
                float d = std::min({h * .62f, 44 * s, w * .315f});
                float pad = std::min(w * .079f, 13 * s);
                D2D1_RECT_F badge{r.left + pad, cy - d * .5f, r.left + pad + d, cy + d * .5f};
                auto where = compact ? r : badge;
                bool connectivity = id < 3;
                if (!compact) {
                    fill(badge, d * .5f,
                         connectivity ? D2D1::ColorF(1, 1, 1, active ? .99f : .88f) : D2D1::ColorF(1, 1, 1, .19f));
                } else if (active && g_settings.colorActive) {
                    fill(r, radiusFor(r, false), D2D1::ColorF(accent.r, accent.g, accent.b, .66f));
                }
                float size =
                    compact ? std::min(icon + 7.f, .56f * std::min(w, h) / s) : std::min(icon + 1.f, d * .64f / s);
                auto color = !compact && connectivity
                                 ? (g_settings.colorActive ? accent : D2D1::ColorF(.14f, .18f, .24f, 1.f))
                                 : white;
                if (id == 11)
                    gridSymbol(where, size);
                else
                    vicon(symbol, where, size, color);
                if (compact)
                    return;
                float tx = badge.right + std::min(10 * s, w * .055f);
                float right = r.right - 7 * s;
                auto labelFace = w < 141 * s ? title : badgeText;
                if (detail.empty())
                    text(label, labelFace.get(), {tx, cy - 14 * s, right, cy + 14 * s}, ink);
                else {
                    text(label, labelFace.get(), {tx, cy - 18 * s, right, cy + 2 * s}, ink);
                    text(detail, detailText.get(), {tx, cy + 1 * s, right, cy + 18 * s}, muted);
                }
            };
            shortcut(0, 1, Ico::Wifi, L"Wi-Fi",
                     wifi ? (status.wifiSsid.empty() ? L"Connected" : status.wifiSsid) : L"Networks", blue, wifi);
            shortcut(1, 2, Ico::Bars, L"Network",
                     status.netKind == 2 ? L"Ethernet"
                     : wifi              ? L"Online"
                                         : L"Offline",
                     green, status.netKind != 0);
            shortcut(2, 3, Ico::Bluetooth, L"Bluetooth",
                     shownTrack.bluetooth == 1   ? L"On"
                     : shownTrack.bluetooth == 0 ? L"Off"
                                                 : L"Settings",
                     blue, shownTrack.bluetooth == 1);
            shortcut(3, 4, Ico::Appearance, L"Theme", g_settings.windowsDark ? L"Dark" : L"Light", violet,
                     g_settings.windowsDark);
            shortcut(4, 5, Ico::Reverse, L"Glass", g_settings.pureBlur ? L"Blur" : L"Liquid", blue);
            shortcut(5, 6, Ico::Moon, L"Focus", L"", violet);
            shortcut(6, 20, Ico::Camera, L"Capture", L"", blue);
            shortcut(7, 21, Ico::Lock, L"Lock", L"", blue);
            shortcut(8, 22, Ico::Activity, L"Task Manager", L"", blue);
            shortcut(9, 23, Ico::Gear, L"Settings", L"", blue);
            shortcut(10, 24, Ico::Calculator, L"Calculator", L"", blue);
            shortcut(11, 34, Ico::Mirror, L"Layout", L"Classic", blue);
            for (int i = g_settings.showBrightness ? 0 : 1; i < 2; ++i) {
                bool sound = i == 1;
                int level =
                    std::clamp(sound ? status.volumePct
                                     : (state.brightnessPreview >= 0 ? state.brightnessPreview : status.brightnessPct),
                               0, 100);
                bool silent = sound && status.muted;
                auto r = layout.sliders[i];
                tile(r, 0);
                text(sound ? L"Sound" : L"Display", title.get(),
                     {r.left + 20 * s, r.top + 5 * s, r.right - 62 * s, r.top + 26 * s}, ink);
                text(silent ? L"Muted" : std::to_wstring(level) + L"%", sub.get(),
                     {r.right - 55 * s, r.top + 5 * s, r.right - 8 * s, r.top + 26 * s}, muted);
                D2D1_RECT_F badge{r.left + 9 * s, r.top + 23 * s, r.left + 39 * s, r.bottom - 5 * s};
                vicon(sound ? speaker : Ico::Sun, badge, sound ? 20.f : 15.f, white);
                if (sound)
                    state.rcVolMuteBtn = badge;
                auto& hit = sound ? state.rcVolTrack : state.rcBrightTrack;
                hit = {r.left + 43 * s, r.top + 23 * s, r.right - 16 * s, r.bottom - 5 * s};
                if (sound) {
                    state.rcMixer = {r.right - 42 * s, hit.top, r.right - 7 * s, hit.bottom};
                    hit.right = state.rcMixer.left - 5 * s;
                    auto circle = state.rcMixer;
                    float cy = (circle.top + circle.bottom) * .5f, cx = (circle.left + circle.right) * .5f;
                    fill({cx - 14 * s, cy - 14 * s, cx + 14 * s, cy + 14 * s}, 14 * s, D2D1::ColorF(1, 1, 1, .20f));
                    vicon(Ico::Mixer, state.rcMixer, 18, white);
                } else {
                    vicon(Ico::Sun, {r.right - 39 * s, hit.top, r.right - 9 * s, hit.bottom}, 22, white);
                    hit.right = r.right - 43 * s;
                }
                float cy = (hit.top + hit.bottom) * .5f;
                const float amount = follow(i, silent ? 0.f : level * .01f, state.draggingSlider == i + 1);
                const float press = state.pressure[i];
                float h = s * g_settings.sliderHeight * .5f * (1.f + .20f * press);
                D2D1_RECT_F rail{hit.left, cy - h, hit.right, cy + h};
                fill(rail, h, D2D1::ColorF(1, 1, 1, .27f));
                float end = rail.left + (rail.right - rail.left) * amount;
                rail.right = end;
                fill(rail, std::min(h, (end - rail.left) * .5f), D2D1::ColorF(1, 1, 1, .93f));
                brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
                const float dot = (5.f + 2.5f * press) * s;
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(end, cy), dot, dot), brush.get());
            }
            if (g_settings.horizontalMedia) {
                player(layout.music);
            } else {
                const Ico transport[] = {Ico::Prev, shownTrack.playing ? Ico::Pause : Ico::Play, Ico::Next};
                for (int i = 0; i < 3; ++i) {
                    tile(layout.buttons[i], 10 + i);
                    vicon(transport[i], layout.buttons[i], 20, white);
                }
            }
        };
        drawContents();
        if (centerTools.page == CenterPage::Home) {
            auto& edit = DeckOrder::editor;
            auto footer = layout.edit;
            if (edit.active) {
                footer.left = layout.bodyLeft + 10 * s;
                footer.right = layout.width - 10 * s;
            }
            tile(footer, DeckOrder::editButton);
            auto face = format(12.f, false, true);
            if (face)
                face->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            fill(footer, 16 * s, D2D1::ColorF(.02f, .04f, .09f, .25f));
            if (!edit.active) {
                text(L"Edit Controls", face.get(), footer, white);
            } else {
                const int n = edit.footerCount();
                float unit = (footer.right - footer.left) / n;
                for (int i = 0; i < n; ++i) {
                    float x = footer.left + unit * i;
                    D2D1_RECT_F btn{x + 2 * s, footer.top + 2 * s, x + unit - 2 * s, footer.bottom - 2 * s};
                    int action = edit.footerAction(i);
                    bool hot = edit.over == action;
                    const wchar_t* label = action == DeckOrder::cancel ? L"Cancel" : L"Reset";
                    if (action == DeckOrder::done) {
                        label = edit.saveError ? L"Retry" : L"Done";
                        fill(btn, 14 * s,
                             edit.saveError ? D2D1::ColorF(.85f, .16f, .10f, 1)
                                            : D2D1::ColorF(.02f, .46f, 1.f, hot ? 1.f : .86f));
                    } else if (action == DeckOrder::resizePlayer) {
                        label = layout.wide ? L"Square" : L"Wide";
                        fill(btn, 14 * s, D2D1::ColorF(.82f, .89f, 1, hot ? .36f : .19f));
                        if (unit >= 78 * s) {
                            float cx = x + unit * .5f - 22 * s, cy = (btn.top + btn.bottom) * .5f;
                            float w = layout.wide ? 6 * s : 8 * s;
                            D2D1_RECT_F shape{cx - w, cy - 6 * s, cx + w, cy + 6 * s};
                            brush->SetColor(white);
                            dc->DrawRoundedRectangle(D2D1::RoundedRect(shape, 3 * s, 3 * s), brush.get(), 1.2f * s);
                            vicon(Ico::Play, shape, 8.f, white);
                            btn.left += 20 * s;
                        }
                    } else if (hot)
                        fill(btn, 14 * s, D2D1::ColorF(1, 1, 1, .18f));
                    text(label, face.get(), btn, white);
                }
                const int held = edit.pressed >= 0 ? edit.pressed : edit.selected;
                for (int id = 0; id < DeckOrder::count; ++id) {
                    if (!DeckOrder::available(layout, id))
                        continue;
                    auto r = DeckOrder::rect(layout, id);
                    float radius =
                        radiusFor(r, id == DeckOrder::player && (layout.vertical || g_settings.horizontalMedia));
                    bool selected = held == id;
                    bool target = edit.over == id && !selected;
                    if (selected || target) {
                        fill(r, radius, D2D1::ColorF(.12f, .55f, 1.f, selected ? .35f : .24f));
                    }
                    brush->SetColor(selected ? D2D1::ColorF(.35f, .80f, 1.f, 1.f)
                                             : D2D1::ColorF(1, 1, 1, target ? .95f : .35f));
                    dc->DrawRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush.get(),
                                             s * (selected ? 2.5f
                                                  : target ? 2.f
                                                           : 1.f));
                }
                const float pop = 1.f + .17f * std::sin(3.14159265f * edit.tween);
                for (int i = 0; i < (layout.vertical ? 16 : 12); i++) {
                    if (edit.draft.links[i] == L"-" || (edit.dragging && edit.pressed == i))
                        continue;
                    auto r = DeckOrder::rect(layout, i);
                    float cx = r.left + 11 * s, cy = r.top + 11 * s, rad = 9 * s * pop;
                    fill({cx - rad, cy - rad, cx + rad, cy + rad}, rad, D2D1::ColorF(.08f, .11f, .18f, .94f));
                    for (int j = -1; j <= 1; j++) {
                        float dx = cx + 4 * s * j, d = 1.15f * s;
                        fill({dx - d, cy - d, dx + d, cy + d}, d, white);
                    }
                }
            }
        }
        if (state.tapPhase < 1.f) {
            const float t = state.tapPhase, fade = 1.f - t;
            const float radius = (6.f + 20.f * (1.f - fade * fade)) * s;
            brush->SetColor(D2D1::ColorF(1, 1, 1, .26f * fade * fade));
            dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(state.tapX, state.tapY), radius, radius), brush.get());
        }
    });
    panelLenses.paint(state.glassContainer, state.uiVisual, state.posX, state.posY, panelLenses.last == 0);
}

namespace Side {
void closeBoard();
void animate(float, float);
wuc::ContainerVisual animationTarget();
void mask(HRGN, const RECT&, float);
bool contains(POINT);
}
struct EdgeTrigger {
    bool latched = false;
    bool enter(int y, int height, bool allowed) {
        if (y < 0 || y >= height + 3) {
            latched = false;
            return false;
        }
        if (y >= height || latched)
            return false;
        latched = true;
        return allowed;
    }
    static bool
    dismiss(bool autoClose, bool passClicks, bool below, bool outside, bool pressed, bool dragging, bool busy) {
        if (dragging || busy)
            return false;
        return (passClicks && pressed && outside) || (autoClose && below && !pressed);
    }
};
EdgeTrigger topEdge;
constexpr UINT_PTR kPanelPointerTimer = 56;
bool PointerButtonDown() {
    return ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) | GetAsyncKeyState(VK_MBUTTON)) & 0x8000) != 0;
}
int ActivationHeight() {
    return std::max(1, int(std::lround(g_bar.scale * g_settings.edgeHeight)));
}

void CloseControlCenter() {
    if (!g_cc.open && !g_cc.hwnd) {
        return;
    }
    g_cc.open = false;
    DeckOrder::editor = {};
    for (auto& icon : DeckOrder::icons)
        icon.bitmap = nullptr;
    Side::closeBoard();
    brightnessQueue.cancelRead();
    if (g_cc.hwnd) {
        KillTimer(g_cc.hwnd, kPanelPointerTimer);
        KillTimer(g_cc.hwnd, kCenterMotionTimer);
        KillTimer(g_cc.hwnd, kCenterActionTimer);
    }
    centerMotion = {};
    g_cc.brightnessPreview = -1;
    g_cc.tapPhase = 1.f;
    if (centerShade) {
        HWND old = centerShade;
        centerShade = nullptr;
        DestroyWindow(old);
    }
    centerTools = PanelTools{};
    mediaFeed.setEnabled(false);
    shownTrack = {};
    g_cc.draggingSlider = 0;
    g_cc.seekPreview = -1;
    mediaFeed.seekTo.store(-1);
    panelLenses.clear();
    g_cc.uiVisual = nullptr;
    g_cc.uiBrush = nullptr;
    g_cc.uiSurface = nullptr;
    g_cc.fallbackTint = nullptr;
    g_cc.fallbackBackdrop = nullptr;
    g_cc.clipGeom = nullptr;
    g_cc.glassContainer = nullptr;
    g_cc.root = nullptr;
    g_cc.target = nullptr;
    if (g_cc.hwnd) {
        ShowWindow(g_cc.hwnd, SW_HIDE);
        DestroyWindow(g_cc.hwnd);
        g_cc.hwnd = nullptr;
        lastDeckClose = GetTickCount64();
        ShutdownLiquidCapture();
    }
    if (g_bar.openSlotId == static_cast<int>(BarItemId::ControlCenter)) {
        g_bar.openSlotId = -1;
        RenderFinderBar();
    }
}

LRESULT CALLBACK CenterShadeProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            if (g_cc.open && hwnd == centerShade)
                PostMessageW(g_cc.hwnd, kDismissCenter, 0, 0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void CreateCenterShade(HINSTANCE module, const RECT& r) {
    if (!g_settings.dimScreen || !g_settings.dimOpacity)
        return;
    WNDCLASSW wc{};
    wc.lpfnWndProc = CenterShadeProc;
    wc.hInstance = module;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName = kCenterShadeClass;
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return;
    const DWORD shadeStyle = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TOPMOST |
                             (g_settings.passClicks ? WS_EX_TRANSPARENT : 0);
    centerShade = CreateWindowExW(shadeStyle, kCenterShadeClass, L"", WS_POPUP, r.left, r.top, r.right - r.left,
                                  r.bottom - r.top, nullptr, nullptr, module, nullptr);
    if (!centerShade)
        return;
    if (!SetLayeredWindowAttributes(centerShade, 0, 0, LWA_ALPHA) ||
        !SetWindowPos(centerShade, g_cc.hwnd, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW)) {
        DestroyWindow(centerShade);
        centerShade = nullptr;
        return;
    }
}

float PanelScale(float k);
void MaskCenterShade(float offsetY) {
    if (!centerShade)
        return;
    if (centerMotion.visible >= 1.f)
        offsetY = 0.f;
    const RECT& r = g_dock.monitorRect;
    const int barBottom = std::max(0, int(g_bar.windowRect.bottom - r.top));
    HRGN mask = CreateRectRgn(0, barBottom, r.right - r.left, r.bottom - r.top);
    if (!mask)
        return;
    const float scale = PanelScale(std::clamp(centerMotion.visible, 0.f, 1.f));
    const float x = g_cc.posX - r.left + (1.f - scale) * g_cc.widthPx * .5f;
    const float y = g_cc.posY - r.top + offsetY;
    for (const auto& lens : panelLenses.shapes) {
        const auto& b = lens.rect;
        int d = int(std::lround(lens.radius * 2 * scale));
        HRGN hole = CreateRoundRectRgn(int(std::ceil(x + b.left * scale)), int(std::ceil(y + b.top * scale)),
                                       int(x + b.right * scale) + 1, int(y + b.bottom * scale) + 1, d, d);
        int result = hole ? CombineRgn(mask, mask, hole, RGN_DIFF) : ERROR;
        if (hole)
            DeleteObject(hole);
        if (result == ERROR) {
            DeleteObject(mask);
            SetWindowRgn(centerShade, nullptr, TRUE);
            return;
        }
    }
    Side::mask(mask, r, offsetY);
    if (!SetWindowRgn(centerShade, mask, TRUE)) {
        DeleteObject(mask);
        SetWindowRgn(centerShade, nullptr, TRUE);
    }
}
float CenterVisibility(float t, float start, bool closing) {
    t = std::clamp(t, 0.f, 1.f);
    if (closing)
        return start * (1.f - t * t * (2.6f - 1.6f * t));
    float u = 1.f - t;
    return 1.f - (1.f - start) * u * u * u * (1.f + 1.65f * t);
}
float CenterOffset(float visible) {
    float u = 1.f - visible;
    return -u * std::min(82.f * g_cc.layout.scale, .20f * g_cc.heightPx);
}
float PanelScale(float k) {
    return 1.f - (1.f - k) * (.082f - .104f * k);
}
void UnprojectPanelPoint(float& x, float& y) {
    const float k = centerMotion.visible, scale = PanelScale(k);
    x = (x - g_cc.widthPx * .5f) / scale + g_cc.widthPx * .5f;
    y = (y - CenterOffset(k)) / scale;
}
void StartDeckTransition() {
    auto& m = centerMotion;
    m.compositorMotion = false;
    if (!m.running || centerShade || !g_cc.glassContainer)
        return;
    try {
        auto& c = g_gfx.compositor;
        auto offset = c.CreateVector3KeyFrameAnimation();
        auto zoom = c.CreateVector3KeyFrameAnimation();
        auto opacity = c.CreateScalarKeyFrameAnimation();
        auto linear = c.CreateLinearEasingFunction();
        wf::TimeSpan duration = std::chrono::milliseconds(int(g_settings.animationMs * (m.closing ? .72f : 1.f)));
        offset.Duration(duration);
        zoom.Duration(duration);
        opacity.Duration(duration);
        for (int i = 0; i <= 16; ++i) {
            float t = float(i) / 16;
            float k = CenterVisibility(t, m.start, m.closing);
            float z = PanelScale(k);
            offset.InsertKeyFrame(t, {0.f, CenterOffset(k), 0.f}, linear);
            zoom.InsertKeyFrame(t, {z, z, 1.f}, linear);
            opacity.InsertKeyFrame(t, k * (2.f - k), linear);
        }
        auto& panel = g_cc.glassContainer;
        panel.StartAnimation(L"Offset", offset);
        panel.StartAnimation(L"Scale", zoom);
        panel.StartAnimation(L"Opacity", opacity);
        auto board = Side::animationTarget();
        if (board) {
            board.StartAnimation(L"Offset", offset);
            board.StartAnimation(L"Opacity", opacity);
        }
        m.compositorMotion = true;
    } catch (...) {
        m.compositorMotion = false;
    }
}
void ApplyCenterMotion() {
    if (centerMotion.running && centerMotion.compositorMotion)
        return;
    const float k = std::clamp(centerMotion.visible, 0.f, 1.f);
    const float y = CenterOffset(k);
    Side::animate(k, y);
    if (g_cc.glassContainer) {
        const float zoom = PanelScale(k);
        g_cc.glassContainer.CenterPoint({g_cc.widthPx * .5f, 0.f, 0.f});
        g_cc.glassContainer.Scale({zoom, zoom, 1.f});
        g_cc.glassContainer.Offset({0.f, y, 0.f});
        g_cc.glassContainer.Opacity(k * (2.f - k));
    }
    if (centerShade) {
        const int alpha = int(std::lround(g_settings.dimOpacity * 2.55f * k));
        if (centerMotion.shadeAlpha != alpha) {
            SetLayeredWindowAttributes(centerShade, 0, BYTE(alpha), LWA_ALPHA);
            centerMotion.shadeAlpha = alpha;
        }
        MaskCenterShade(y);
    }
}
void BeginCenterDismiss() {
    if (!g_cc.open || centerMotion.closing)
        return;
    auto& m = centerMotion;
    KillTimer(g_cc.hwnd, kCenterActionTimer);
    m.pending = false;
    if (!g_settings.centerAnimations || m.visible <= .01f || !RequestCenterFrame()) {
        CloseControlCenter();
        return;
    }
    m.start = m.visible;
    m.running = m.closing = true;
    m.began = GetTickCount64();
    StartDeckTransition();
}
void ApplyControlCenterSlider(int slider, float lx, float ly, bool draw = true);
bool QueueCenterDrag(float x, float y) {
    if (!RequestCenterFrame())
        return false;
    centerMotion.pointerPending = true;
    centerMotion.pointerX = x;
    centerMotion.pointerY = y;
    return true;
}
void TickCenterMotion(HWND hwnd) {
    auto& m = centerMotion;
    if (!g_cc.open || !m.armed)
        return;
    const auto now = GetTickCount64();
    const float dt = std::clamp(float(now - m.last), 1.f, 100.f);
    m.last = now;
    if (m.running) {
        const float duration = g_settings.animationMs * (m.closing ? .72f : 1.f);
        const float t = float(now - m.began) / duration;
        m.visible = CenterVisibility(t, m.start, m.closing);
        if (t >= 1.f) {
            m.running = false;
            panelLenses.last = now;
            if (m.closing) {
                CloseControlCenter();
                return;
            }
        }
        ApplyCenterMotion();
    }
    bool changed = std::exchange(DeckOrder::editor.redraw, false), moving = false;
    const bool editingFrame = DeckOrder::editor.advance(dt);
    if (editingFrame) {
        changed = true;
        moving = DeckOrder::editor.tween < 1.f;
        if (!moving)
            panelLenses.last = 0;
    }
    if (g_cc.tapPhase < 1.f) {
        g_cc.tapPhase = std::min(1.f, float(now - m.tap) / 185.f);
        changed = true;
    }
    if (m.pointerPending && !m.closing) {
        m.pointerPending = false;
        if (centerTools.drag >= 0) {
            centerTools.slide(m.pointerX);
            if (centerTools.drag < centerTools.visible())
                g_cc.targetLevel[3 + centerTools.drag] = centerTools.apps[centerTools.first + centerTools.drag].level;
        } else if (g_cc.draggingSlider) {
            ApplyControlCenterSlider(g_cc.draggingSlider, m.pointerX, m.pointerY, false);
        }
        changed = true;
    }
    if (!m.closing && centerTools.page != CenterPage::Calculator) {
        const int drag = g_cc.draggingSlider;
        const bool mixer = centerTools.page == CenterPage::Mixer;
        const float fast = 1.f - std::exp(-dt / 23.f), slow = 1.f - std::exp(-dt / 48.f);
        for (int i = mixer ? 3 : 0; i < (mixer ? 3 + centerTools.visible() : 3); ++i) {
            auto& level = g_cc.shownLevel[i];
            if (level < 0)
                continue;
            const bool held = mixer    ? centerTools.drag == i - 3
                              : i == 0 ? drag == 1 || drag == 3
                              : i == 1 ? drag == 2
                                       : drag == 3 || drag == 4;
            auto step = [&](float& value, float goal, float blend) {
                if (value == goal)
                    return;
                value += (goal - value) * blend;
                if (std::abs(value - goal) < .001f)
                    value = goal;
                changed = true;
                moving |= value != goal;
            };
            step(level, g_cc.targetLevel[i], held ? fast : slow);
            step(g_cc.pressure[i], held ? 1.f : 0.f, slow);
        }
    }
    if (!m.running && !moving && g_cc.tapPhase >= 1.f) {
        KillTimer(hwnd, kCenterMotionTimer);
        m.armed = false;
    }
    if (changed) {
        RenderControlCenter();
        if ((g_cc.layout.vertical || editingFrame || DeckOrder::editor.dragging) &&
            centerTools.page == CenterPage::Home && !m.running && !m.closing)
            MaskCenterShade(CenterOffset(m.visible));
    }
}
void ApplyControlCenterSlider(int slider, float lx, float ly, bool draw) {
    const D2D1_RECT_F& tr = slider == 1   ? g_cc.rcBrightTrack
                            : slider == 2 ? g_cc.rcVolTrack
                            : slider == 3 ? g_cc.rcSeek
                                          : g_cc.rcCardSeek;
    float level = g_cc.layout.vertical && slider != 4 ? (tr.bottom - ly) / std::max(1.0f, tr.bottom - tr.top)
                                                      : (lx - tr.left) / std::max(1.0f, tr.right - tr.left);
    level = std::clamp(level, 0.0f, 1.0f);
    int pct = static_cast<int>(std::lround(level * 100.0f));
    if (slider == 1) {
        if (!g_settings.showBrightness)
            return;
        const auto now = GetTickCount64();
        const bool preview = g_cc.draggingSlider == 1;
        g_cc.brightnessPreview = preview ? pct : -1;
        if (!preview || !centerMotion.brightnessWrite || now - centerMotion.brightnessWrite >= 120) {
            brightnessQueue.request(g_bar.hwnd, pct);
            centerMotion.brightnessWrite = now;
        }
        if (!preview)
            g_bar.status.brightnessPct = pct;
    } else if (slider == 2) {
        if (g_bar.status.volumePct != pct || (pct > 0 && g_bar.status.muted)) {
            g_bar.status.volumePct = pct;
            g_bar.status.muted = pct == 0;
            SetSystemVolumePct(pct);
            RenderFinderBar();
        }
    } else {
        g_cc.seekPreview = level;  // sent to the player on release
    }
    if (slider <= 2)
        g_cc.targetLevel[slider - 1] = pct * .01f;
    else {
        g_cc.targetLevel[2] = level;
        if (g_cc.layout.vertical && !g_settings.showBrightness)
            g_cc.targetLevel[0] = level;
    }
    if (draw)
        RenderControlCenter();
}

void RebuildCenterGlass();
void ChangeCenterPage(CenterPage page) {
    if (!g_cc.open)
        return;
    auto& t = centerTools;
    if (t.drag >= 0 && GetCapture() == g_cc.hwnd)
        ReleaseCapture();
    g_cc.mixerFirst = -1;
    centerMotion.pointerPending = false;
    t.page = page;
    if (page != CenterPage::Home)
        brightnessQueue.cancelRead();
    else if (g_settings.showBrightness)
        brightnessQueue.request(g_bar.hwnd, -1);
    t.drag = t.hover = g_cc.hoverZone = -1;
    t.apps.clear();
    t.first = 0;
    if (page == CenterPage::Mixer)
        t.scan();
    RebuildCenterGlass();
}

void RebuildCenterGlass() {
    panelLenses.last = 0;
    RenderControlCenter();
    MaskCenterShade(CenterOffset(centerMotion.visible));
}

void CenterToolClick(HWND hwnd, float x, float y) {
    auto& t = centerTools;
    int id = t.hit(x, y);
    if (id == 1) {
        ChangeCenterPage(t.page == CenterPage::History ? CenterPage::Calculator : CenterPage::Home);
        return;
    }
    if (id == 6) {
        t.historyOffset = 0;
        ChangeCenterPage(CenterPage::History);
        return;
    }
    if (id == 7) {
        calcLog.clear();
        t.historyOffset = 0;
        RebuildCenterGlass();
        return;
    }
    if (id == 8 || id == 9) {
        t.historyOffset += (id == 8 ? -5 : 5);
        RebuildCenterGlass();
        return;
    }
    if (id >= 50 && id < 55) {
        int idx = t.historyOffset + id - 50;
        if (idx >= 0 && idx < int(calcLog.size())) {
            t.calc = PocketCalc{};
            t.calc.entry = calcLog[idx].result;
            ChangeCenterPage(CenterPage::Calculator);
        }
        return;
    }
    if (id == 2) {
        t.resetAllVolumes();
        RebuildCenterGlass();
        return;
    }
    if (id == 5) {
        ChangeCenterPage(CenterPage::Mixer);
        return;
    } else if (id == 3 || id == 4) {
        t.first += id == 3 ? -4 : 4;
        t.readLevels();
        t.hover = -1;
        RebuildCenterGlass();
        return;
    } else if (id >= 10 && id < 30)
        t.calc.press(kCalcKeys[id - 10]);
    else if (id >= 30 && id < 34) {
        auto& a = t.apps[t.first + id - 30];
        if (!a.read() || FAILED(a.control->SetMute(!a.muted, nullptr)))
            t.failed = true;
        else
            a.muted = !a.muted;
    } else if (id >= 40 && id < 44) {
        t.drag = id - 40;
        SetCapture(hwnd);
        t.slide(x);
    } else
        return;
    RenderControlCenter();
}
bool IsSnipOverlay(HWND hwnd) {
    if (!hwnd)
        return false;
    wchar_t cls[96]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (!_wcsicmp(cls, L"MicrosoftWindows.Client.CBS!InputApp.SnipWindow") || !_wcsicmp(cls, L"ScreenClippingHost") ||
        !_wcsicmp(cls, L"ScreenClippingHostWindow"))
        return true;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    auto path = GetProcessExePath(pid);
    auto name = PathFindFileNameW(path.c_str());
    if (!_wcsicmp(name, L"ScreenClippingHost.exe") || !_wcsicmp(name, L"ScreenSketch.exe"))
        return true;
    if (_wcsicmp(name, L"SnippingTool.exe"))
        return false;
    RECT r{};
    auto m = g_dock.monitorRect;
    return GetWindowRect(hwnd, &r) && r.left <= m.left && r.top <= m.top && r.right >= m.right && r.bottom >= m.bottom;
}
constexpr UINT_PTR kSnipDismissTimer = 47;

void LiveLensFrame(HWND hwnd) {
    if (!g_cc.open || !WantOpticalLiquidGlass() || !IsWindowVisible(hwnd) || centerMotion.closing)
        return;
    RECT r{};
    if (!GetWindowRect(hwnd, &r))
        return;
    int shade = centerShade ? std::max(0, int(centerMotion.shadeAlpha)) : 0;
    panelLenses.drawLive(g_cc.glassContainer, g_cc.uiVisual, r, g_cc.layout.scale, shade);
}

void WatchPanelPointer(HWND hwnd) {
    if (!g_cc.open || centerMotion.closing || hwnd != g_cc.hwnd)
        return;
    POINT p{};
    RECT bounds{};
    if (!GetCursorPos(&p) || !GetWindowRect(hwnd, &bounds))
        return;
    const auto& monitor = g_dock.monitorRect;
    if (p.y >= monitor.top + ActivationHeight() + 3 || !PtInRect(&monitor, p))
        topEdge.latched = false;
    const bool dragging = GetCapture() == hwnd || g_cc.draggingSlider != 0 || centerTools.drag >= 0;
    if (Side::contains(p) || DeckOrder::editor.modal)
        return;
    const bool outside = !PtInRect(&bounds, p) && !PtInRect(&g_bar.windowRect, p);
    if (EdgeTrigger::dismiss(g_settings.closeBelow && !DeckOrder::editor.active, g_settings.passClicks || !centerShade,
                             p.y >= bounds.bottom, outside, PointerButtonDown(), dragging, centerMotion.pending))
        BeginCenterDismiss();
}

bool HandleOrderInput(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto& edit = DeckOrder::editor;
    if (!g_cc.open || centerMotion.closing || centerTools.page != CenterPage::Home)
        return false;
    auto& layout = g_cc.layout;
    auto rebuild = [&] {
        g_cc.hoverZone = -1;
        g_cc.tapPhase = 1.f;
        RebuildCenterGlass();
    };
    if (edit.modal && (msg == WM_ACTIVATE || msg == kDismissCenter || msg == WM_KEYDOWN || msg == WM_LBUTTONDOWN ||
                       msg == WM_RBUTTONDOWN))
        return true;
    auto settle = [&](PanelLayout from) {
        edit.origin = from;
        edit.tween = edit.active && RequestCenterFrame() ? 0.f : 1.f;
        if (edit.tween < 1)
            RenderControlCenter();
        else
            rebuild();
    };
    auto finish = [&](int action) {
        auto from = edit.frame(layout);
        edit.finish(layout, action);
        if (GetCapture() == hwnd)
            ReleaseCapture();
        Side::refreshEdit();
        settle(from);
    };
    if (edit.active) {
        if (msg == WM_KEYDOWN) {
            if (wp == VK_ESCAPE)
                finish(DeckOrder::cancel);
            else if (wp == VK_RETURN && edit.pressed < 0)
                finish(DeckOrder::done);
            return true;
        }
        if (msg == WM_CAPTURECHANGED || msg == WM_CANCELMODE) {
            if (edit.pressed >= 0) {
                edit.clearPointer();
                if (msg == WM_CANCELMODE && GetCapture() == hwnd)
                    ReleaseCapture();
                RenderControlCenter();
            }
            return msg == WM_CAPTURECHANGED;
        }
        if (msg == WM_RBUTTONDOWN && edit.pressed < 0) {
            float x = float(short(LOWORD(lp))), y = float(short(HIWORD(lp)));
            UnprojectPanelPoint(x, y);
            int id = edit.hit(layout, x, y);
            if (id >= 0 && id < 16) {
                DeckOrder::changeShortcut(hwnd, id);
                if (g_cc.open)
                    rebuild();
            }
            return true;
        }
        if (msg == WM_RBUTTONDOWN || msg == WM_RBUTTONUP || msg == kCenterAction)
            return true;
        if (msg == WM_SETCURSOR && LOWORD(lp) == HTCLIENT) {
            SetCursor(LoadCursorW(nullptr, edit.dragging ? IDC_SIZEALL : IDC_HAND));
            return true;
        }
    }
    if (msg != WM_LBUTTONDOWN && msg != WM_LBUTTONUP && msg != WM_MOUSEMOVE)
        return false;
    float x = float(short(LOWORD(lp))), y = float(short(HIWORD(lp)));
    UnprojectPanelPoint(x, y);
    if (!edit.active) {
        if (msg != WM_LBUTTONDOWN || centerMotion.pending || centerTools.drag >= 0 || g_cc.draggingSlider ||
            edit.hit(layout, x, y) != DeckOrder::editButton)
            return false;
        edit.begin();
        SetFocus(hwnd);
        Side::refreshEdit();
        rebuild();
        settle(layout);
        return true;
    }
    if (msg == WM_MOUSEMOVE) {
        if (edit.move(layout, x, y)) {
            if (edit.dragging && RequestCenterFrame())
                edit.redraw = true;
            else
                RenderControlCenter();
        }
        return true;
    }
    if (msg == WM_LBUTTONDOWN) {
        const int id = edit.hit(layout, x, y);
        if (id >= 0 && id < 16) {
            auto r = DeckOrder::rect(layout, id);
            if (edit.draft.links[id] == L"-" || (x <= r.left + 22 * layout.scale && y <= r.top + 22 * layout.scale)) {
                DeckOrder::changeShortcut(hwnd, id);
                if (g_cc.open)
                    rebuild();
                return true;
            }
        }
        if (id >= DeckOrder::cancel) {
            finish(id);
        } else {
            if (id < 0)
                edit.selected = -1;
            edit.press(id, x, y);
            if (id >= 0)
                SetCapture(hwnd);
            RenderControlCenter();
        }
        return true;
    }
    if (edit.pressed >= 0) {
        auto from = edit.frame(layout);
        edit.release(layout, x, y);
        if (GetCapture() == hwnd)
            ReleaseCapture();
        settle(from);
    }
    return true;
}

LRESULT CALLBACK ControlCenterWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (HandleOrderInput(hwnd, msg, wp, lp))
            return 0;
        switch (msg) {
            case kDismissCenter:
                BeginCenterDismiss();
                return 0;
            case WM_ACTIVATE:
                KillTimer(hwnd, kSnipDismissTimer);
                if (LOWORD(wp) == WA_INACTIVE && g_cc.open && !centerMotion.closing) {
                    HWND next = reinterpret_cast<HWND>(lp);
                    if (next && !IsSnipOverlay(next) && !(GetAsyncKeyState(VK_SNAPSHOT) & 0x8000) &&
                        !(GetAsyncKeyState(VK_LWIN) & 0x8000) && !(GetAsyncKeyState(VK_RWIN) & 0x8000)) {
                        BeginCenterDismiss();
                        return 0;
                    }
                    if (SetTimer(hwnd, kSnipDismissTimer, 320, nullptr))
                        return 0;
                    CloseControlCenter();
                }
                return 0;
            case WM_TIMER:
                if (wp == kPanelPointerTimer) {
                    WatchPanelPointer(hwnd);
                    return 0;
                }
                if (wp == kCenterMotionTimer) {
                    try {
                        TickCenterMotion(hwnd);
                    } catch (...) {
                        CloseControlCenter();
                    }
                    return 0;
                }
                if (wp == kCenterActionTimer) {
                    KillTimer(hwnd, kCenterActionTimer);
                    if (g_cc.open && centerMotion.pending && !centerMotion.closing &&
                        centerTools.page == CenterPage::Home) {
                        centerMotion.pending = false;
                        SendMessageW(hwnd, kCenterAction, 0, centerMotion.point);
                    }
                    return 0;
                }
                if (wp == kSnipDismissTimer) {
                    HWND fg = GetForegroundWindow();
                    if (fg && fg != hwnd && IsSnipOverlay(fg)) {
                        SetTimer(hwnd, kSnipDismissTimer, 420, nullptr);
                        return 0;
                    }
                    KillTimer(hwnd, kSnipDismissTimer);
                    if (fg != hwnd)
                        BeginCenterDismiss();
                    return 0;
                }
                break;
            case WM_KEYDOWN:
                if (wp == VK_ESCAPE) {
                    if (centerTools.page == CenterPage::History)
                        ChangeCenterPage(CenterPage::Calculator);
                    else if (centerTools.page != CenterPage::Home)
                        ChangeCenterPage(CenterPage::Home);
                    else
                        BeginCenterDismiss();
                } else if (wp == VK_DELETE && centerTools.page == CenterPage::Calculator) {
                    centerTools.calc.press(L'C');
                    RenderControlCenter();
                }
                return 0;
            case WM_CHAR:
                if (centerTools.page == CenterPage::Calculator) {
                    wchar_t c = wchar_t(wp);
                    if (c == L'\r')
                        c = L'=';
                    if (c == L',')
                        c = L'.';
                    if (c == L'c')
                        c = L'C';
                    if (c == L'x' || c == L'X')
                        c = L'*';
                    if (c && std::wstring_view(kCalcKeys).find(c) != std::wstring_view::npos) {
                        centerTools.calc.press(c);
                        RenderControlCenter();
                    }
                }
                return 0;
            case WM_MOUSEMOVE: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                UnprojectPanelPoint(lx, ly);
                if (centerTools.page != CenterPage::Home) {
                    int hot = centerTools.hit(lx, ly);
                    if (centerTools.drag >= 0 && QueueCenterDrag(lx, ly))
                        return 0;
                    if (centerTools.drag >= 0)
                        centerTools.slide(lx);
                    if (centerTools.drag >= 0 || hot != centerTools.hover) {
                        centerTools.hover = hot;
                        RenderControlCenter();
                    }
                    return 0;
                }
                if (g_cc.draggingSlider) {
                    if (std::abs(ly - g_cc.dragStartY) > 2 * g_cc.layout.scale)
                        g_cc.dragMoved = true;
                    if ((!g_cc.layout.vertical || g_cc.dragMoved) && !QueueCenterDrag(lx, ly))
                        ApplyControlCenterSlider(g_cc.draggingSlider, lx, ly);
                    return 0;
                }
                int hz = -1;
                if (PointInRectF(g_cc.layout.edit, lx, ly))
                    hz = DeckOrder::editButton;
                else if (PointInRectF(g_cc.rcWifi, lx, ly))
                    hz = 1;
                else if (PointInRectF(g_cc.rcNet, lx, ly))
                    hz = 2;
                else if (PointInRectF(g_cc.rcBt, lx, ly))
                    hz = 3;
                else if (PointInRectF(g_cc.rcDarkMode, lx, ly))
                    hz = 4;
                else if (PointInRectF(g_cc.rcMaterial, lx, ly))
                    hz = 5;
                else if (PointInRectF(g_cc.rcFocus, lx, ly))
                    hz = 6;
                else if (PointInRectF(g_cc.rcMixer, lx, ly))
                    hz = 7;
                else if (PointInRectF(g_cc.rcAirPlay, lx, ly))
                    hz = 8;
                else if (PointInRectF(g_cc.rcPrev, lx, ly))
                    hz = 10;
                else if (PointInRectF(g_cc.rcPlay, lx, ly))
                    hz = 11;
                else if (PointInRectF(g_cc.rcNext, lx, ly))
                    hz = 12;
                else if (PointInRectF(g_cc.rcShot, lx, ly))
                    hz = 20;
                else if (PointInRectF(g_cc.rcLock, lx, ly))
                    hz = 21;
                else if (PointInRectF(g_cc.rcTaskMgr, lx, ly))
                    hz = 22;
                else if (PointInRectF(g_cc.rcSettings, lx, ly))
                    hz = 23;
                else if (PointInRectF(g_cc.layout.quick[4], lx, ly))
                    hz = 24;
                for (int i = 0; i < 5; ++i)
                    if (PointInRectF(g_cc.rcExtra[i], lx, ly))
                        hz = 30 + i;
                if (hz != g_cc.hoverZone) {
                    g_cc.hoverZone = hz;
                    RenderControlCenter();
                }
                return 0;
            }
            case kCenterAction:
            case WM_LBUTTONDOWN: {
                if (!g_cc.open || centerMotion.closing || centerMotion.pending)
                    return 0;
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                if (msg != kCenterAction)
                    UnprojectPanelPoint(lx, ly);
                if (msg == WM_LBUTTONDOWN) {
                    bool inside = false;
                    for (const auto& lens : panelLenses.shapes)
                        if (PointInRectF(lens.rect, lx, ly)) {
                            inside = true;
                            break;
                        }
                    if (!inside) {
                        BeginCenterDismiss();
                        return 0;
                    }
                    if (g_settings.centerAnimations && RequestCenterFrame()) {
                        g_cc.tapPhase = 0;
                        g_cc.tapX = lx;
                        g_cc.tapY = ly;
                        centerMotion.tap = GetTickCount64();
                        auto hit = [&](const auto& r) { return PointInRectF(r, lx, ly); };
                        if (centerTools.page == CenterPage::Home &&
                            (hit(g_cc.rcMaterial) || hit(g_cc.rcExtra[4]) || hit(g_cc.rcWifi) || hit(g_cc.rcNet) ||
                             hit(g_cc.rcBt) || hit(g_cc.rcFocus) || hit(g_cc.rcSettings) || hit(g_cc.rcLock) ||
                             hit(g_cc.rcTaskMgr) || hit(g_cc.rcExtra[0]) || hit(g_cc.rcExtra[1]) ||
                             hit(g_cc.rcExtra[3]))) {
                            centerMotion.point = MAKELPARAM(WORD(lx), WORD(ly));
                            centerMotion.pending = SetTimer(hwnd, kCenterActionTimer, 86, nullptr) != 0;
                            if (centerMotion.pending)
                                return 0;
                        }
                    }
                }
                if (centerTools.page != CenterPage::Home) {
                    CenterToolClick(hwnd, lx, ly);
                    return 0;
                }
                for (int i = 0; i < (g_cc.layout.vertical ? 16 : 12); i++) {
                    const auto& link = DeckOrder::editor.draft.links[i];
                    if (!link.empty() && PointInRectF(DeckOrder::rect(g_cc.layout, i), lx, ly)) {
                        auto path = link;
                        CloseControlCenter();
                        DeckOrder::launch(std::move(path));
                        return 0;
                    }
                }
                if (PointInRectF(g_cc.layout.quick[4], lx, ly)) {
                    ChangeCenterPage(CenterPage::Calculator);
                    return 0;
                }
                if (PointInRectF(g_cc.rcMixer, lx, ly) || PointInRectF(g_cc.rcAirPlay, lx, ly)) {
                    if (g_settings.embeddedMixer)
                        ChangeCenterPage(CenterPage::Mixer);
                    else {
                        CloseControlCenter();
                        OpenVolumeMixer();
                    }
                    return 0;
                }
                if (PointInRectF(g_cc.rcBrightTrack, lx, ly)) {
                    g_cc.draggingSlider = 1;
                    g_cc.dragStartY = ly;
                    g_cc.dragMoved = true;
                    SetCapture(hwnd);
                    ApplyControlCenterSlider(1, lx, ly);
                    return 0;
                }
                if (PointInRectF(g_cc.rcVolMuteBtn, lx, ly)) {
                    ToggleSystemMute();
                    PollAudioStatus(g_bar.status);
                    RenderControlCenter();
                    RenderFinderBar();
                    return 0;
                }
                if (PointInRectF(g_cc.rcVolTrack, lx, ly)) {
                    g_cc.draggingSlider = 2;
                    g_cc.dragStartY = ly;
                    g_cc.dragMoved = false;
                    SetCapture(hwnd);
                    if (!g_cc.layout.vertical ||
                        ly < g_cc.rcVolTrack.bottom - (g_cc.rcVolTrack.bottom - g_cc.rcVolTrack.top) * .30f) {
                        g_cc.dragMoved = true;
                        ApplyControlCenterSlider(2, lx, ly);
                    } else
                        RenderControlCenter();
                    return 0;
                }
                if (PointInRectF(g_cc.rcSeek, lx, ly)) {
                    if (shownTrack.seekable && shownTrack.duration > 0) {
                        g_cc.draggingSlider = 3;
                        g_cc.dragStartY = ly;
                        g_cc.dragMoved = true;
                        SetCapture(hwnd);
                        ApplyControlCenterSlider(3, lx, ly);
                    }
                    return 0;
                }
                if (PointInRectF(g_cc.rcCardSeek, lx, ly)) {
                    if (shownTrack.seekable && shownTrack.duration > 0) {
                        g_cc.draggingSlider = 4;
                        g_cc.dragStartY = ly;
                        g_cc.dragMoved = true;
                        SetCapture(hwnd);
                        ApplyControlCenterSlider(4, lx, ly);
                    }
                    return 0;
                }
                if (PointInRectF(g_cc.rcWifi, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-availablenetworks:");
                } else if (PointInRectF(g_cc.rcNet, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:network");
                } else if (PointInRectF(g_cc.rcBt, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:bluetooth");
                } else if (PointInRectF(g_cc.rcDarkMode, lx, ly)) {
                    if (!g_settings.changeWindowsTheme) {
                        CloseControlCenter();
                        OpenShellUri(L"ms-settings:colors");
                        return 0;
                    }
                    ToggleWindowsDarkModeLive();
                    UpdateGlassAppearance();
                    RenderControlCenter();
                    RenderFinderBar();
                } else if (PointInRectF(g_cc.rcMaterial, lx, ly)) {
                    PostMessageW(g_bar.hwnd, kSwitchCenter, 1, 0);
                } else if (PointInRectF(g_cc.rcFocus, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:quiethours");
                } else if (PointInRectF(g_cc.rcPrev, lx, ly)) {
                    SendKeyCombo(0, VK_MEDIA_PREV_TRACK);
                } else if (PointInRectF(g_cc.rcPlay, lx, ly)) {
                    SendKeyCombo(0, VK_MEDIA_PLAY_PAUSE);
                } else if (PointInRectF(g_cc.rcNext, lx, ly)) {
                    SendKeyCombo(0, VK_MEDIA_NEXT_TRACK);
                } else if (PointInRectF(g_cc.rcShot, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"SnippingTool.exe");
                } else if (PointInRectF(g_cc.rcLock, lx, ly)) {
                    CloseControlCenter();
                    LockWorkStation();
                } else if (PointInRectF(g_cc.rcTaskMgr, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"taskmgr.exe");
                } else if (PointInRectF(g_cc.rcSettings, lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:");
                } else if (PointInRectF(g_cc.rcExtra[0], lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:network-airplanemode");
                } else if (PointInRectF(g_cc.rcExtra[1], lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:nightlight");
                } else if (PointInRectF(g_cc.rcExtra[2], lx, ly)) {
                    ToggleSystemMute();
                    PollAudioStatus(g_bar.status);
                    RenderControlCenter();
                    RenderFinderBar();
                } else if (PointInRectF(g_cc.rcExtra[3], lx, ly)) {
                    CloseControlCenter();
                    OpenShellUri(L"ms-settings:batterysaver");
                } else if (PointInRectF(g_cc.rcExtra[4], lx, ly)) {
                    PostMessageW(g_bar.hwnd, kSwitchCenter, 2, 0);
                }
                if (g_cc.open && mediaFeed.wake)
                    SetEvent(mediaFeed.wake);
                return 0;
            }
            case WM_CAPTURECHANGED:
                centerMotion.pointerPending = false;
                centerTools.drag = -1;
                g_cc.brightnessPreview = -1;
                g_cc.draggingSlider = 0;
                g_cc.seekPreview = -1;
                return 0;
            case WM_LBUTTONUP:
                centerMotion.pointerPending = false;
                if (centerTools.drag >= 0) {
                    float x = float(static_cast<short>(LOWORD(lp))), y = 0;
                    UnprojectPanelPoint(x, y);
                    centerTools.slide(x);
                    centerTools.drag = -1;
                    if (GetCapture() == hwnd)
                        ReleaseCapture();
                    RenderControlCenter();
                    return 0;
                }
                if (g_cc.draggingSlider) {
                    float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                    float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                    UnprojectPanelPoint(lx, ly);
                    const int slider = g_cc.draggingSlider;
                    g_cc.draggingSlider = 0;
                    if (slider == 1 || (slider == 2 && (!g_cc.layout.vertical || g_cc.dragMoved))) {
                        ApplyControlCenterSlider(slider, lx, ly, false);
                    } else if ((slider == 3 || slider == 4) && g_cc.seekPreview >= 0) {
                        ApplyControlCenterSlider(slider, lx, ly, false);
                        const double target = g_cc.seekPreview * shownTrack.duration;
                        shownTrack.position = target;
                        shownTrack.sampled = GetTickCount64();
                        mediaFeed.seekTo.store(target);
                        if (mediaFeed.wake)
                            SetEvent(mediaFeed.wake);
                    } else if (slider == 2 && g_cc.layout.vertical && !g_cc.dragMoved) {
                        const auto& r = g_cc.rcVolTrack;
                        if (ly > r.bottom - (r.bottom - r.top) * .30f) {
                            ToggleSystemMute();
                            PollAudioStatus(g_bar.status);
                            RenderFinderBar();
                        } else {
                            ApplyControlCenterSlider(2, lx, ly, false);
                        }
                    }
                    g_cc.seekPreview = -1;
                    ReleaseCapture();
                    RenderControlCenter();
                }
                return 0;
        }
    } catch (...) {
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

namespace Side {
struct Slot {
    int page = 0, x = 0, y = 0, cols = 1, rows = 1;
};
struct AlbumLayout {
    Slot slots[20]{};
    int pages = 1;
    void pack(int count, const int* shapes) {
        pages = 1;
        int mask = 0;
        for (int i = 0; i < count; ++i) {
            int id = shapes[i], w = (id == 2 || id == 3 || id >= 4) ? 2 : 1, h = (id == 1 || id == 2 || id >= 4) ? 2 : 1;
            for (int cell = 0;; ++cell) {
                if (cell == 4) {
                    mask = 0;
                    cell = 0;
                    ++pages;
                }
                int x = cell % 2, y = cell / 2;
                if (x + w > 2 || y + h > 2)
                    continue;
                int pattern = (w == 2 ? 3 : 1) << cell;
                if (h == 2)
                    pattern |= pattern << 2;
                if (pattern & mask)
                    continue;
                mask |= pattern;
                slots[i] = {pages - 1, x, y, w, h};
                break;
            }
        }
    }
};
struct Placement {
    int x = 0, y = 0, w = 0, h = 0;
    float scale = 0;
};
int albumExpansion(bool vertical = false) {
    int span = 0;
    for (int i = 0; i < g_settings.photoCount; ++i) {
        if (g_settings.photoShape[i] == 4)
            span = std::max(span, 144);
        if (g_settings.photoShape[i] == 5)
            span = std::max(span, vertical ? 216 : 80);
    }
    return span;
}
int boardWidth() {
    return g_settings.showPhotos ? 576 + albumExpansion() : g_settings.showCalendar ? 532 : 302;
}
int boardHeight() {
    return g_settings.showPhotos && g_settings.showCalendar ? 548 + albumExpansion(true) : 548;
}
Placement position(int left, int top, int right, int bottom, int& px, int py, int deckW, float dpi) {
    Placement p;
    const int boardW = boardWidth(), boardH = boardHeight();
    int gap = int(std::ceil(25 * dpi)) + 6;
    int margin = std::max(8, int(12 * dpi));
    int free = right - left - 2 * margin - deckW - gap;
    if (free < boardW * .42f)
        return p;
    float preferred = std::min({dpi, float(free) / boardW, (bottom - top - 10.f) / boardH});
    float available = float(px - left - margin - gap) / boardW;
    p.scale = std::min(preferred, std::max({.42f, .85f * preferred, available}));
    if (p.scale < .42f)
        return {};
    p.w = int(std::ceil(boardW * p.scale));
    p.h = int(std::ceil(boardH * p.scale));
    p.x = left + margin;
    p.y = std::clamp(py, top, bottom - p.h - 4);
    px = std::max(px, p.x + p.w + gap);
    return p;
}

std::wstring photoKey(int i) {
    return L"DeckPhoto" + std::to_wstring(i + 1);
}
bool allowedPicture(const std::wstring& path) {
    if (path.size() < 7 || path[1] != L':' || path[2] != L'\\' || path.find(L':', 2) != std::wstring::npos)
        return false;
    auto pos = path.rfind(L'.');
    if (pos == std::wstring::npos)
        return false;
    for (auto ext : {L".jpg", L".jpeg", L".png", L".bmp", L".webp", L".tif", L".tiff", L".heic"})
        if (!_wcsicmp(path.c_str() + pos, ext))
            return true;
    return false;
}
struct Photo {
    std::wstring path;
    std::vector<BYTE> pixels;
    UINT width = 0, height = 0;
    bool tried = false;
    void decode() {
        if (!allowedPicture(path))
            return;
        winrt::com_ptr<IWICImagingFactory> fac;
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        winrt::com_ptr<IWICBitmapScaler> scaler;
        winrt::com_ptr<IWICFormatConverter> conv;
        UINT w = 0, h = 0;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(fac.put()))) ||
            FAILED(fac->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
                                                  decoder.put())) ||
            FAILED(decoder->GetFrame(0, frame.put())) || FAILED(frame->GetSize(&w, &h)) || !w || !h ||
            uint64_t(w) * h > 120000000)
            return;
        double q = std::min(1., 768. / std::max(w, h));
        width = std::max(1u, UINT(w * q));
        height = std::max(1u, UINT(h * q));
        if (FAILED(fac->CreateBitmapScaler(scaler.put())) ||
            FAILED(scaler->Initialize(frame.get(), width, height, WICBitmapInterpolationModeFant)) ||
            FAILED(fac->CreateFormatConverter(conv.put())) ||
            FAILED(conv->Initialize(scaler.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.,
                                    WICBitmapPaletteTypeCustom)))
            return;
        pixels.resize(size_t(width) * height * 4);
        if (FAILED(conv->CopyPixels(nullptr, width * 4, UINT(pixels.size()), pixels.data())))
            pixels.clear();
    }
};
struct Album {
    Photo cache[20], job;
    int loading = -1;
    HANDLE worker = nullptr;
    int page = 0;
    AlbumLayout layout;
    void trimPages() {
        const int n = g_settings.photoCount;
        int last = -1;
        for (int i = 0; i < n; ++i)
            if (!cache[i].path.empty())
                last = i;
        layout.pages = layout.slots[std::min(n - 1, last + 1)].page + 1;
        page = std::clamp(page, 0, layout.pages - 1);
    }
    void releaseOtherPages() {
        for (int i = 0; i < 20; ++i) {
            if (i < g_settings.photoCount && layout.slots[i].page == page)
                continue;
            std::vector<BYTE>().swap(cache[i].pixels);
            cache[i].tried = false;
        }
    }
    void loadPaths() {
        layout.pack(g_settings.photoCount, g_settings.photoShape);
        page = std::clamp(page, 0, layout.pages - 1);
        for (int i = 0; i < g_settings.photoCount; ++i) {
            wchar_t buf[4096]{};
            Wh_GetStringValue(photoKey(i).c_str(), buf, std::size(buf));
            std::wstring path = allowedPicture(buf) ? buf : L"";
            if (cache[i].path != path) {
                cache[i] = Photo{};
                cache[i].path = path;
            }
        }
        trimPages();
        releaseOtherPages();
    }
    static DWORD WINAPI process(void* ptr) {
        auto& photo = *static_cast<Photo*>(ptr);
        HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (SUCCEEDED(hr)) {
            try {
                photo.decode();
            } catch (...) {
                photo.pixels.clear();
            }
            CoUninitialize();
        }
        return 0;
    }
    bool pump() {
        bool redraw = false;
        if (worker) {
            if (WaitForSingleObject(worker, 0) != WAIT_OBJECT_0)
                return false;
            CloseHandle(worker);
            worker = nullptr;
            if (loading < g_settings.photoCount && layout.slots[loading].page == page &&
                cache[loading].path == job.path) {
                cache[loading] = std::move(job);
                redraw = true;
            } else
                job = Photo{};
            loading = -1;
        }
        for (int i = 0; i < g_settings.photoCount; ++i) {
            auto& a = cache[i];
            if (layout.slots[i].page != page || a.tried || a.path.empty())
                continue;
            a.tried = true;
            loading = i;
            job = Photo{};
            job.path = a.path;
            job.tried = true;
            worker = CreateThread(nullptr, 0, process, &job, 0, nullptr);
            if (!worker) {
                loading = -1;
                redraw = true;
            }
            break;
        }
        return redraw;
    }
    void shutdown() {
        if (worker) {
            WaitForSingleObject(worker, INFINITE);
            CloseHandle(worker);
            worker = nullptr;
        }
        job = Photo{};
        for (auto& p : cache)
            p = Photo{};
    }
};
Album album;
IFileOpenDialog* activePicker = nullptr;
void choose(int i) {
    if (i < 0 || i >= g_settings.photoCount || picking)
        return;
    picking = true;
    try {
        winrt::com_ptr<IFileOpenDialog> dlg;
        if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(dlg.put())))) {
            COMDLG_FILTERSPEC filter{L"Photos", L"*.png;*.jpg;*.jpeg;*.bmp;*.webp;*.tif;*.tiff;*.heic"};
            dlg->SetFileTypes(1, &filter);
            dlg->SetTitle(L"Choose photos for Liquid Deck");
            dlg->SetOptions(FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST | FOS_DONTADDTORECENT |
                            FOS_ALLOWMULTISELECT);
            winrt::com_ptr<IShellItemArray> items;
            activePicker = dlg.get();
            HRESULT result = dlg->Show(g_bar.hwnd);
            activePicker = nullptr;
            DWORD count = 0;
            if (!g_quitting && SUCCEEDED(result) && SUCCEEDED(dlg->GetResults(items.put())) &&
                SUCCEEDED(items->GetCount(&count)) && i < g_settings.photoCount) {
                const int n = g_settings.photoCount;
                int cursor = 0;
                DWORD saved = 0;
                for (DWORD k = 0; k < count && cursor < n; ++k) {
                    winrt::com_ptr<IShellItem> item;
                    PWSTR raw = nullptr;
                    if (FAILED(items->GetItemAt(k, item.put())) ||
                        FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &raw)) || !raw)
                        continue;
                    std::wstring path(raw);
                    CoTaskMemFree(raw);
                    if (!allowedPicture(path))
                        continue;
                    int slot = (i + cursor) % n;
                    if (!Wh_SetStringValue(photoKey(slot).c_str(), path.c_str()))
                        continue;
                    album.cache[slot] = Photo{};
                    album.cache[slot].path = std::move(path);
                    ++saved;
                    do {
                        ++cursor;
                    } while (cursor < n && !album.cache[(i + cursor) % n].path.empty());
                }
                if (saved)
                    album.page = album.layout.slots[i].page;
                if (saved < count)
                    MessageBoxW(g_bar.hwnd,
                                L"Some photos did not fit or could not be added. Check free tiles and file types.",
                                L"Liquid Deck", MB_OK | MB_ICONINFORMATION);
            }
        }
    } catch (...) {
    }
    activePicker = nullptr;
    picking = false;
}
struct Hit {
    D2D1_RECT_F r;
    int id;
};
struct Board {
    TrayPopupState ui;
    ControlLensLayer lens;
    Inbox inbox;
    Placement pos;
    std::vector<Hit> hits;
    std::array<winrt::com_ptr<ID2D1Bitmap1>, 20> bitmaps;
    int year = 0, month = 0, day = 0, hover = -1;
    int hit(float x, float y) const {
        for (auto& h : hits)
            if (PointInRectF(h.r, x, y))
                return h.id;
        return -1;
    }
};
Board board;
LiquidCaptureState capture;
void drawPhoto(ID2D1DeviceContext* dc, int i, D2D1_RECT_F r, float radius) {
    auto& img = album.cache[i];
    auto& bmp = board.bitmaps[i];
    if (img.pixels.empty())
        return;
    if (!bmp) {
        auto props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(dc->CreateBitmap(D2D1::SizeU(img.width, img.height), img.pixels.data(), img.width * 4, &props,
                                    bmp.put())))
            return;
    }
    winrt::com_ptr<ID2D1BitmapBrush> brush;
    if (FAILED(static_cast<ID2D1RenderTarget*>(dc)->CreateBitmapBrush(bmp.get(), nullptr, nullptr, brush.put())))
        return;
    float scale = std::max((r.right - r.left) / img.width, (r.bottom - r.top) / img.height);
    brush->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) *
                        D2D1::Matrix3x2F::Translation((r.left + r.right - img.width * scale) * .5f,
                                                      (r.top + r.bottom - img.height * scale) * .5f));
    dc->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius), brush.get());
}

std::wstring clockText(long long t) {
    FILETIME ft{DWORD(t), DWORD(t >> 32)}, local{};
    SYSTEMTIME st{};
    wchar_t buf[32]{};
    if (FileTimeToLocalFileTime(&ft, &local) && FileTimeToSystemTime(&local, &st))
        GetTimeFormatEx(L"en-US", TIME_NOSECONDS, &st, nullptr, buf, 32);
    return buf;
}

void render(bool force = false) {
    auto& b = board;
    auto& u = b.ui;
    if (!u.open || !u.uiSurface)
        return;
    const float s = b.pos.scale;
    b.hits.clear();
    b.lens.shapes.clear();
    const auto& ed = DeckOrder::editor;
    bool widgets = g_settings.showCalendar || g_settings.showPhotos;
    bool flipped = widgets && ed.draft.widgetsLeft;
    bool reverse = g_settings.showCalendar && g_settings.showPhotos && ed.draft.photosFirst;
    float photoHeight = reverse ? 316.f + albumExpansion(true) : 0.f;
    auto box = [=](float l, float t, float r, float bottom) -> D2D1_RECT_F {
        float dx = flipped ? (l >= 308 ? -300.f : float(boardWidth() - 302)) : 0.f;
        float dy = reverse && l >= 308 ? (t >= 234 ? -226.f : photoHeight) : 0.f;
        return {(l + dx) * s, (t + dy) * s, (r + dx) * s, (bottom + dy) * s};
    };
    DrawCompositionSurface(u.uiSurface, [&](ID2D1DeviceContext* dc) {
        const auto white = D2D1::ColorF(1, 1, 1, .98f);
        const auto soft = D2D1::ColorF(.92f, .95f, 1.f, .82f);
        const auto accent = D2D1::ColorF(.52f, .84f, 1.f, 1.f);
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        if (FAILED(dc->CreateSolidColorBrush(white, br.put())))
            return;
        auto fill = [&](D2D1_RECT_F r, float radius, D2D1_COLOR_F c) {
            br->SetColor(c);
            dc->FillRoundedRectangle(D2D1::RoundedRect(r, radius * s, radius * s), br.get());
        };
        auto label = [&](std::wstring value, D2D1_RECT_F r, float size, D2D1_COLOR_F color, bool bold = false,
                         bool center = false) {
            if (value.empty())
                return;
            for (auto& ch : value)
                if (ch < L' ')
                    ch = L' ';
            winrt::com_ptr<IDWriteTextFormat> face;
            for (auto& entry : centerTools.fonts)
                if (!entry.glyph && entry.px == size * s && entry.bold == bold) {
                    face = entry.face;
                    break;
                }
            if (!face) {
                if (FAILED(g_gfx.dwriteFactory->CreateTextFormat(
                        ResolveFontFamily().c_str(), nullptr,
                        bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                        DWRITE_FONT_STRETCH_NORMAL, size * s, L"en-us", face.put())))
                    return;
                face->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                face->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                centerTools.fonts.push_back({size * s, false, bold, face});
            }
            auto prev = face->GetTextAlignment();
            face->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
            br->SetColor(color);
            dc->DrawText(value.c_str(), UINT32(value.size()), face.get(), r, br.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            face->SetTextAlignment(prev);
        };
        auto card = [&](D2D1_RECT_F r, float radius, int id = 0) {
            b.lens.shapes.push_back({r, radius * s});
            fill(r, radius,
                 D2D1::ColorF(.024f, .04f, .08f, id && b.hover == id ? .30f : (g_settings.pureBlur ? .51f : .39f)));
            if (id)
                b.hits.push_back({r, id});
        };
        auto button = [&](D2D1_RECT_F r, int id, const std::wstring& text, bool arrow = false) {
            b.hits.push_back({r, id});
            fill(r, 12, D2D1::ColorF(.86f, .92f, 1.f, b.hover == id ? .27f : .10f));
            label(text, r, arrow ? 20.f : 12.f, white, true, true);
        };
        auto& inbox = b.inbox;
        card(box(8, 8, 294, 62), 25);
        label(L"Notifications", box(25, 8, 193, 62), 17, white, true);
        if (ed.active && widgets)
            button(box(166, 18, 284, 52), 50, flipped ? L"Move left" : L"Move right");
        else
            button(box(214, 20, 279, 50), 1, L"Open");
        const int count = int(inbox.visible.size());
        for (int i = 0; i < 4; ++i) {
            int index = inbox.page * 4 + i;
            if (index >= count)
                break;
            const auto& item = inbox.visible[index];
            float y = 72.f + 102 * i;
            card(box(8, y, 294, y + 92), 23, 10 + i);
            label(item.app, box(25, y + 7, 197, y + 31), 12, accent, true);
            label(clockText(item.when), box(199, y + 7, 282, y + 31), 11, soft, false, true);
            auto title = g_settings.showAlertText ? (item.title.empty() ? item.body : item.title) : L"Preview hidden";
            if (title.empty())
                title = L"Open in Notification Center";
            label(title, box(25, y + 29, 278, y + 54), 14, white, true);
            if (!item.title.empty() && g_settings.showAlertText)
                label(item.body, box(25, y + 53, 278, y + 78), 12, soft);
        }
        if (!count) {
            card(box(8, 72, 294, 196), 26);
            bool ready = inbox.access == Access::Ready;
            label(ready ? L"No new notifications" : L"Notification previews", box(24, 86, 279, 117), 15, white, true,
                  true);
            label(ready                             ? L"You're all caught up"
                  : inbox.access == Access::Ask     ? L"Connect to show Windows alerts"
                  : inbox.access == Access::Pending ? L"Waiting for Windows"
                                                    : L"Windows access unavailable",
                  box(20, 118, 282, 143), 13, soft, false, true);
            label(ready ? L"New alerts appear here" : L"Open shows Notification Center", box(20, 143, 282, 170), 12, soft,
                  false, true);
        }
        card(box(8, 486, 294, 540), 25);
        if (inbox.access == Access::Ready) {
            label(std::to_wstring(count) + L" recent", box(25, 486, 148, 540), 13, soft, true);
        } else
            button(box(20, 498, 125, 528), 2,
                   inbox.access == Access::Pending ? L"Waiting…"
                   : inbox.access == Access::Ask   ? L"Connect"
                                                   : L"Try again");
        if (count > 4) {
            button(box(140, 498, 176, 528), 3, L"‹", true);
            label(std::to_wstring(inbox.page + 1) + L"/" + std::to_wstring((count + 3) / 4), box(176, 498, 242, 528), 12,
                  white, true, true);
            button(box(242, 498, 278, 528), 4, L"›", true);
        } else if (inbox.access != Access::Ready)
            label(g_settings.finderBarShowTray ? L"Tray alerts" : L"Tray disabled", box(144, 498, 278, 528), 12, soft,
                  false, true);

        if (g_settings.showCalendar) {
            const float cal = 308.f;
            const float col = 28.f;
            card(box(cal, 8, cal + 216, 224), 28);
            SYSTEMTIME now{};
            GetLocalTime(&now);
            b.day = now.wDay;
            wchar_t month[80]{};
            SYSTEMTIME first{};
            first.wYear = WORD(b.year);
            first.wMonth = WORD(b.month);
            first.wDay = 1;
            GetDateFormatEx(L"en-US", 0, &first, L"MMMM yyyy", month, 80, nullptr);
            auto title = box(cal + 11, 15, cal + (ed.active ? 124 : 140), 51);
            label(month, title, 13, white, true);
            b.hits.push_back({title, 5});
            if (ed.active && g_settings.showPhotos) {
                button(box(cal + 128, 19, cal + 207, 49), 51, reverse ? L"Move up" : L"Move down");
            } else {
                button(box(cal + 142, 19, cal + 171, 49), 6, L"‹", true);
                button(box(cal + 176, 19, cal + 205, 49), 7, L"›", true);
            }
            wchar_t start[8]{};
            GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK, start, 8);
            int mondayIndex = std::clamp(int(start[0] - L'0'), 0, 6);
            int offset = (FirstWeekdayOfMonth(b.year, b.month) + 6 - mondayIndex) % 7;
            for (int i = 0; i < 7; ++i) {
                wchar_t name[32]{};
                GetLocaleInfoEx(L"en-US", LOCALE_SABBREVDAYNAME1 + (mondayIndex + i) % 7, name, 32);
                float x = cal + 10 + i * col;
                label(name, box(x, 49, x + col, 70), 11, soft, true, true);
            }
            for (int i = 1; i <= DaysInMonth(b.year, b.month); ++i) {
                int cell = offset + i - 1;
                float x = cal + 10 + (cell % 7) * col, y = 70.f + (cell / 7) * 24.f;
                bool today = i == now.wDay && b.month == now.wMonth && b.year == now.wYear;
                if (today)
                    fill(box(x + (col - 23) * .5f, y, x + (col + 23) * .5f, y + 23), 11.5f,
                         D2D1::ColorF(.06f, .46f, 1.f, .97f));
                label(std::to_wstring(i), box(x, y, x + col, y + 23), 12, white, today, true);
            }
        }
        if (!g_settings.showPhotos)
            return;
        const float extra = float(albumExpansion());
        auto photoBox = [&](float l, float t, float w, float h) {
            float dy = g_settings.showCalendar ? 0.f : 226.f;
            return box(l, t - dy, w, h - dy);
        };
        card(photoBox(308, 234, 568 + extra, 272), 19);
        label(L"Photos", photoBox(325, 234, 418, 272), 14, white, true);
        if (album.layout.pages > 1) {
            button(photoBox(434 + extra, 240, 465 + extra, 266), 8, L"‹", true);
            label(std::to_wstring(album.page + 1) + L"/" + std::to_wstring(album.layout.pages),
                  photoBox(467 + extra, 234, 521 + extra, 272), 12, white, true, true);
            button(photoBox(523 + extra, 240, 554 + extra, 266), 9, L"›", true);
        }
        int usedX = 0, usedY = 0;
        for (int i = 0; i < g_settings.photoCount; ++i) {
            const auto& slot = album.layout.slots[i];
            if (slot.page == album.page) {
                usedX = std::max(usedX, slot.x + slot.cols);
                usedY = std::max(usedY, slot.y + slot.rows);
            }
        }
        for (int i = 0; i < g_settings.photoCount; ++i) {
            Slot slot = album.layout.slots[i];
            if (slot.page != album.page)
                continue;
            float x = 308.f + slot.x * 135 + (2 - usedX) * 67.5f;
            float y = 280.f + slot.y * 135 + (2 - usedY) * 67.5f;
            float w = slot.cols * 135.f - 10, h = slot.rows * 135.f - 10;
            const bool xl = g_settings.photoShape[i] >= 4;
            if (xl) {
                const bool portrait = g_settings.photoShape[i] == 5;
                w = portrait ? 340.f : 404.f;
                h = portrait ? 476.f : 404.f;
                x += (260.f + extra - w) * .5f;
            } else
                x += extra * .5f;
            auto r = photoBox(x, y, x + w, y + h);
            float radius = xl ? 38.f : slot.cols == 2 && slot.rows == 2 ? 30.f : 23.f;
            card(r, radius, 20 + i);
            auto& p = album.cache[i];
            if (!p.pixels.empty()) {
                drawPhoto(dc, i, photoBox(x + 4, y + 4, x + w - 4, y + h - 4), (radius - 4) * s);
                if (b.hover == 20 + i)
                    fill(r, radius, D2D1::ColorF(1, 1, 1, .09f));
            } else {
                float y0 = y + h * .5f;
                label(L"+", photoBox(x, y0 - 35, x + w, y0 + 4), 27, accent, false, true);
                label(p.path.empty()                                     ? L"Add photo"
                      : !p.tried || (album.worker && album.loading == i) ? L"Loading…"
                                                                         : L"Choose again",
                      photoBox(x, y0 + 3, x + w, y0 + 30), 13, white, true, true);
            }
        }
    });
    b.lens.paint(u.glassContainer, u.uiVisual, b.pos.x, b.pos.y, force || !b.lens.last);
}
bool contains(POINT p) {
    RECT r{};
    return board.ui.open && GetWindowRect(board.ui.hwnd, &r) && PtInRect(&r, p);
}
wuc::ContainerVisual animationTarget() {
    if (board.ui.open)
        return board.ui.glassContainer;
    return nullptr;
}
void animate(float k, float y) {
    if (!board.ui.open)
        return;
    auto& c = board.ui.glassContainer;
    c.Opacity(k * (2.f - k));
    c.Offset({0.f, y, 0.f});
}
void mask(HRGN region, const RECT& monitor, float y) {
    if (!board.ui.open)
        return;
    for (auto& shape : board.lens.shapes) {
        float l = float(board.pos.x - monitor.left), t = board.pos.y - monitor.top + y;
        int dia = int(std::round(shape.radius * 2));
        const auto& r = shape.rect;
        auto hole =
            CreateRoundRectRgn(int(l + r.left), int(t + r.top), int(l + r.right) + 1, int(t + r.bottom) + 1, dia, dia);
        if (hole) {
            CombineRgn(region, region, hole, RGN_DIFF);
            DeleteObject(hole);
        }
    }
}
void updateGlass(bool seed = false) {
    auto& b = board;
    if (!b.ui.open || !WantOpticalLiquidGlass() || !g_settings.glassEdgeStrength || !g_settings.glassEdgeDepth)
        return;
    if (!seed && centerMotion.closing)
        return;
    RECT rect{};
    if (GetWindowRect(b.ui.hwnd, &rect))
        b.lens.drawLive(b.ui.glassContainer, b.ui.uiVisual, rect, b.pos.scale,
                        !seed && centerShade ? std::max(0, int(centerMotion.shadeAlpha)) : 0, &capture, seed);
}
void closeBoard() {
    auto& b = board;
    HWND old = b.ui.hwnd;
    if (old) {
        b.ui.open = false;
        KillTimer(old, refresh);
        ShowWindow(old, SW_HIDE);
    }
    try {
        b.lens.clear();
    } catch (...) {
    }
    b = Board{};
    capture.clear();
    if (old)
        DestroyWindow(old);
}
void refreshEdit() {
    if (board.ui.open)
        render(true);
}
void act(int id, bool right) {
    auto& b = board;
    if (DeckOrder::editor.active) {
        auto& order = DeckOrder::editor.draft;
        if (id == 50)
            order.widgetsLeft = !order.widgetsLeft;
        else if (id == 51)
            order.photosFirst = !order.photosFirst;
        else if (id != 8 && id != 9)
            return;
        if (id == 50 || id == 51) {
            b.hover = -1;
            render(true);
            MaskCenterShade(0);
            return;
        }
    }
    if (id < 0) {
        BeginCenterDismiss();
        return;
    }
    if (right && id < 20)
        return;
    if (id == 1 || (id >= 10 && id < 14)) {
        CloseControlCenter();
        SendKeyCombo(kModWin, 'N');
        return;
    }
    bool rebuild = false;
    if (id == 2) {
        if (b.inbox.access == Access::Pending)
            return;
        b.inbox.sync(true);
    } else if (id == 3 || id == 4) {
        b.inbox.page =
            std::clamp(b.inbox.page + (id == 3 ? -1 : 1), 0, std::max(0, (int(b.inbox.visible.size()) - 1) / 4));
        rebuild = true;
    } else if (id == 5) {
        SYSTEMTIME t{};
        GetLocalTime(&t);
        b.year = t.wYear;
        b.month = t.wMonth;
    } else if (id == 6 || id == 7) {
        int value = std::clamp(b.year * 12 + b.month - 1 + (id == 6 ? -1 : 1), 1601 * 12, 9999 * 12 + 11);
        b.year = value / 12;
        b.month = value % 12 + 1;
    } else if (id == 8 || id == 9) {
        album.page = (album.page + album.layout.pages + (id == 8 ? -1 : 1)) % album.layout.pages;
        b.bitmaps = {};
        album.releaseOtherPages();
        album.pump();
        rebuild = true;
    } else if (id >= 20 && id < 20 + g_settings.photoCount) {
        int i = id - 20;
        if (right && (GetKeyState(VK_CONTROL) & 0x8000)) {
            if (Wh_SetStringValue(photoKey(i).c_str(), L"")) {
                album.cache[i] = Photo{};
                b.bitmaps[i] = nullptr;
                album.trimPages();
                if (album.layout.slots[i].page != album.page) {
                    b.bitmaps = {};
                    album.releaseOtherPages();
                    album.pump();
                    rebuild = true;
                }
            }
        } else {
            const auto& picture = album.cache[i];
            auto path = picture.path;
            bool pick = right || picture.pixels.empty();
            if (!right && album.worker && album.loading == i && !path.empty())
                return;
            CloseControlCenter();
            if (pick)
                PostMessageW(g_bar.hwnd, photoMessage, i, 0);
            else if (allowedPicture(path))
                ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            return;
        }
    }
    render(rebuild);
    if (rebuild)
        MaskCenterShade(0);
}
LRESULT CALLBACK proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (msg == WM_MOUSEACTIVATE)
            return MA_NOACTIVATE;
        auto& b = board;
        if (hwnd == b.ui.hwnd && b.ui.open && !centerMotion.closing) {
            if (msg == WM_MOUSEMOVE && centerMotion.running)
                return 0;
            if (msg == WM_TIMER && wp == refresh) {
                if (centerMotion.running)
                    return 0;
                SYSTEMTIME now{};
                GetLocalTime(&now);
                bool changed = b.inbox.sync();
                bool ready = g_settings.showPhotos && album.pump();
                if (changed || ready || (g_settings.showCalendar && now.wDay != b.day)) {
                    render(changed);
                    if (changed)
                        MaskCenterShade(CenterOffset(centerMotion.visible));
                }
                return 0;
            }
            if (msg == WM_MOUSELEAVE) {
                b.hover = -1;
                render();
                return 0;
            }
            if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_MOUSEMOVE) {
                float x = short(LOWORD(lp)), y = short(HIWORD(lp)) - CenterOffset(centerMotion.visible);
                int id = b.hit(x, y);
                if (msg == WM_MOUSEMOVE) {
                    if (id != b.hover) {
                        b.hover = id;
                        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                        TrackMouseEvent(&track);
                        render();
                    }
                    if (id > 0)
                        SetCursor(LoadCursorW(nullptr, IDC_HAND));
                } else
                    act(id, msg == WM_RBUTTONDOWN);
                return 0;
            }
        }
    } catch (...) {
        Wh_Log(L"Widget update failed (0x%08X)", unsigned(winrt::to_hresult()));
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void show(HMODULE module, Placement p) {
    if (!p.w || !p.h || !g_settings.leftBoard)
        return;
    auto& b = board;
    try {
        WNDCLASSW wc{};
        wc.lpfnWndProc = proc;
        wc.hInstance = module;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = className;
        if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return;
        b.pos = p;
        auto& u = b.ui;
        u.hwnd = CreateWindowExW(
            WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, className,
            L"", WS_POPUP, p.x, p.y, p.w, p.h, g_cc.hwnd, nullptr, module, nullptr);
        if (!u.hwnd)
            return;
        InitGlassPopupWindowShell(u.hwnd, float(p.w), float(p.h), 1.f, u.target, u.root, u.glassContainer, u.clipGeom,
                                  u.fallbackBackdrop, u.fallbackTint, u.uiSurface, u.uiBrush, u.uiVisual, true);
        if (!u.uiSurface || !u.glassContainer) {
            closeBoard();
            return;
        }
        SYSTEMTIME now{};
        GetLocalTime(&now);
        b.year = now.wYear;
        b.month = now.wMonth;
        u.open = true;
        if (g_settings.showPhotos) {
            album.loadPaths();
            album.pump();
        }
        b.inbox.sync(false, centerMotion.visible < 1.f);
        render(true);
        updateGlass(true);
        animate(centerMotion.visible, CenterOffset(centerMotion.visible));
        ShowWindow(u.hwnd, SW_SHOWNOACTIVATE);
        SetTimer(u.hwnd, refresh, 200, nullptr);
    } catch (...) {
        Wh_Log(L"Left panel unavailable (0x%08X)", unsigned(winrt::to_hresult()));
        closeBoard();
    }
}
}  // namespace Side

void OpenControlCenterPopup(int rightEdgeScreenX, bool fromEdge = false) {
    CloseAllMenus();
    CloseAllFinderBarPopups();

    const float s = g_dock.scale;
    const RECT& mr = g_dock.monitorRect;
    float deckLimit = std::max(1.f, float(mr.right - mr.left) - 16);
    if (g_settings.leftBoard) {
        float available = float(mr.right - mr.left) - 2 * std::max(8, int(12 * s)) - std::ceil(25 * s) - 8.f;
        if (available >= 460.f)
            deckLimit = std::min(deckLimit, available - std::min(available * .58f, Side::boardWidth() * .72f * s));
    }
    g_cc.layout = ArrangeControls(s, deckLimit, std::max(1.f, float(mr.bottom - mr.top) - std::ceil(g_bar.heightPx) - 12),
                                  g_settings);
    DeckOrder::editor.open(g_cc.layout);
    float w = g_cc.layout.width;
    float h = g_cc.layout.height;
    POINT anchor = PanelPosition(mr, rightEdgeScreenX, g_bar.heightPx, s, g_cc.layout, g_settings);
    int px = anchor.x, py = anchor.y;
    Side::Placement side{};
    if (g_settings.leftBoard)
        side =
            Side::position(mr.left, mr.top + int(std::ceil(g_bar.heightPx)) + 2, mr.right, mr.bottom, px, py, int(w), s);

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OpenControlCenterPopup), &hSelf);
    static bool s_reg = false;
    if (!s_reg) {
        WNDCLASSEXW wc{.cbSize = sizeof(wc),
                       .lpfnWndProc = ControlCenterWndProc,
                       .hInstance = hSelf,
                       .hCursor = LoadCursorW(nullptr, IDC_ARROW),
                       .lpszClassName = kControlCenterClassName};
        RegisterClassExW(&wc);
        s_reg = true;
    }

    g_cc.hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                kControlCenterClassName, L"", WS_POPUP, px, py, static_cast<int>(w), static_cast<int>(h),
                                nullptr, nullptr, hSelf, nullptr);
    if (!g_cc.hwnd) {
        return;
    }
    g_cc.widthPx = w;
    g_cc.heightPx = h;
    g_cc.posX = px;
    g_cc.posY = py;
    g_cc.hoverZone = -1;
    g_cc.open = true;
    if (g_settings.showBrightness)
        brightnessQueue.request(g_bar.hwnd, -1);
    centerMotion = {};
    const bool animate = g_settings.centerAnimations && !centerSwitching;
    centerMotion.visible = animate ? 0.f : 1.f;
    g_cc.tapPhase = 1.f;
    for (int i = 0; i < 7; ++i) {
        g_cc.shownLevel[i] = -1.f;
        g_cc.pressure[i] = g_cc.targetLevel[i] = 0.f;
    }
    g_cc.mixerFirst = -1;
    if (g_cc.layout.floating) {
        const auto& r = g_cc.layout.music;
        HRGN body = CreateRectRgn(int(g_cc.layout.bodyLeft), 0, int(w), int(h));
        HRGN player =
            CreateRectRgn(int(r.left) - 2, int(r.top) - 2, int(std::ceil(r.right)) + 2, int(std::ceil(r.bottom)) + 2);
        if (body && player && CombineRgn(body, body, player, RGN_OR) != ERROR && SetWindowRgn(g_cc.hwnd, body, FALSE))
            body = nullptr;
        if (body)
            DeleteObject(body);
        if (player)
            DeleteObject(player);
    }
    mediaFeed.setEnabled(g_settings.horizontalMedia || g_settings.verticalPanel);

    InitGlassPopupWindowShell(g_cc.hwnd, w, h, PanelGlassOnly() ? 1.f : 18.f * s, g_cc.target, g_cc.root,
                              g_cc.glassContainer, g_cc.clipGeom, g_cc.fallbackBackdrop, g_cc.fallbackTint,
                              g_cc.uiSurface, g_cc.uiBrush, g_cc.uiVisual);
    RenderControlCenter();
    if (WantOpticalLiquidGlass()) {
        if (centerSwitching || GetTickCount64() - lastDeckClose < 50)
            DwmFlush();
        RECT area{};
        if (GetWindowRect(g_cc.hwnd, &area))
            panelLenses.drawLive(g_cc.glassContainer, g_cc.uiVisual, area, g_cc.layout.scale, 0, nullptr, true);
    }
    ApplyCenterMotion();
    ShowWindow(g_cc.hwnd, fromEdge ? SW_SHOWNOACTIVATE : SW_SHOW);
    Side::show(hSelf, side);
    CreateCenterShade(hSelf, mr);
    if (animate && RequestCenterFrame()) {
        centerMotion.began = centerMotion.last = GetTickCount64();
        centerMotion.running = true;
        StartDeckTransition();
    } else
        centerMotion.visible = 1.f;
    ApplyCenterMotion();
    if (!fromEdge)
        SetForegroundWindow(g_cc.hwnd);
    if (g_settings.closeBelow || g_settings.passClicks || !centerShade || g_settings.openAtTop)
        SetTimer(g_cc.hwnd, kPanelPointerTimer, 24, nullptr);
    g_bar.openSlotId = static_cast<int>(BarItemId::ControlCenter);
    RenderFinderBar();
}

void RenderTrayPopup() {
    if (!g_trayPop.open || !g_trayPop.uiSurface) {
        return;
    }
    const float s = g_dock.scale;
    const bool dark = g_dock.darkMode;
    DrawCompositionSurface(g_trayPop.uiSurface, [&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        dc->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 0.14f), br.put());

        if (g_trayPop.visibleIdx.empty()) {
            winrt::com_ptr<IDWriteTextFormat> fmt;
            g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                                  DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f * s,
                                                  L"en-us", fmt.put());
            if (fmt) {
                fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.65f) : D2D1::ColorF(0.1f, 0.1f, 0.12f, 0.65f));
                PCWSTR msg = L"No system tray icons yet";
                dc->DrawText(msg, static_cast<UINT32>(wcslen(msg)), fmt.get(),
                             D2D1::RectF(8 * s, 0, g_trayPop.widthPx - 8 * s, g_trayPop.heightPx), br.get());
            }
            return;
        }

        for (size_t i = 0; i < g_trayPop.visibleIdx.size(); ++i) {
            const auto& r = g_trayPop.cellRects[i];
            if (static_cast<int>(i) == g_trayPop.hoveredCell) {
                br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.16f) : D2D1::ColorF(0, 0, 0, 0.09f));
                dc->FillRoundedRectangle(D2D1::RoundedRect(r, 8 * s, 8 * s), br.get());
            }
            size_t idx = g_trayPop.visibleIdx[i];
            if (idx < g_bar.trayIcons.size() && g_bar.trayIcons[idx].hIcon) {
                if (auto wic = LoadWicBitmapFromHIcon(g_bar.trayIcons[idx].hIcon)) {
                    winrt::com_ptr<ID2D1Bitmap> bmp;
                    if (SUCCEEDED(dc->CreateBitmapFromWicBitmap(wic.get(), nullptr, bmp.put())) && bmp) {
                        float ico = 18.0f * s;
                        float cx = (r.left + r.right) * 0.5f;
                        float cy = (r.top + r.bottom) * 0.5f;
                        dc->DrawBitmap(bmp.get(),
                                       D2D1::RectF(cx - ico * 0.5f, cy - ico * 0.5f, cx + ico * 0.5f, cy + ico * 0.5f),
                                       1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    }
                }
            }
        }
    });
}

void CloseTrayPopup() {
    if (!g_trayPop.open && !g_trayPop.hwnd) {
        return;
    }
    g_trayPop.open = false;
    g_trayPop.uiVisual = nullptr;
    g_trayPop.uiBrush = nullptr;
    g_trayPop.uiSurface = nullptr;
    g_trayPop.fallbackTint = nullptr;
    g_trayPop.fallbackBackdrop = nullptr;
    g_trayPop.clipGeom = nullptr;
    g_trayPop.glassContainer = nullptr;
    g_trayPop.root = nullptr;
    g_trayPop.target = nullptr;
    if (g_trayPop.hwnd) {
        ShowWindow(g_trayPop.hwnd, SW_HIDE);
        DestroyWindow(g_trayPop.hwnd);
        g_trayPop.hwnd = nullptr;
    }
    if (g_bar.openSlotId == static_cast<int>(BarItemId::Tray)) {
        g_bar.openSlotId = -1;
        RenderFinderBar();
    }
}

LRESULT CALLBACK TrayPopupWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        switch (msg) {
            case WM_ACTIVATE:
                if (LOWORD(wp) == WA_INACTIVE) {
                    CloseTrayPopup();
                }
                return 0;
            case WM_KEYDOWN:
                if (wp == VK_ESCAPE) {
                    CloseTrayPopup();
                }
                return 0;
            case WM_MOUSEMOVE: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                int hov = -1;
                for (size_t i = 0; i < g_trayPop.cellRects.size(); ++i) {
                    if (PointInRectF(g_trayPop.cellRects[i], lx, ly)) {
                        hov = static_cast<int>(i);
                        break;
                    }
                }
                if (hov != g_trayPop.hoveredCell) {
                    g_trayPop.hoveredCell = hov;
                    RenderTrayPopup();
                }
                return 0;
            }
            case WM_LBUTTONUP:
            case WM_RBUTTONUP:
            case WM_LBUTTONDBLCLK: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                POINT sp{static_cast<LONG>(lx), static_cast<LONG>(ly)};
                ClientToScreen(hwnd, &sp);
                for (size_t i = 0; i < g_trayPop.cellRects.size(); ++i) {
                    if (PointInRectF(g_trayPop.cellRects[i], lx, ly)) {
                        size_t idx = g_trayPop.visibleIdx[i];
                        if (idx < g_bar.trayIcons.size()) {
                            auto ti = g_bar.trayIcons[idx];
                            CloseTrayPopup();
                            DispatchTrayIconClick(ti, msg, sp);
                        }
                        return 0;
                    }
                }
                return 0;
            }
        }
    } catch (...) {
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void OpenTrayPopup(int centerScreenX) {
    CloseAllMenus();
    CloseAllFinderBarPopups();
    PruneDeadTrayIcons();

    g_trayPop.visibleIdx.clear();
    g_trayPop.cellRects.clear();
    for (size_t i = 0; i < g_bar.trayIcons.size(); ++i) {
        if (!g_bar.trayIcons[i].hidden && g_bar.trayIcons[i].hIcon) {
            g_trayPop.visibleIdx.push_back(i);
        }
    }

    const float s = g_dock.scale;
    const float pad = 14.0f * s;
    const float cell = 34.0f * s;
    const float gap = 4.0f * s;
    int count = static_cast<int>(g_trayPop.visibleIdx.size());
    int cols = count > 0 ? std::min(6, std::max(1, count)) : 1;
    int rows = count > 0 ? ((count + cols - 1) / cols) : 1;
    float w = count > 0 ? std::ceil(pad * 2 + cols * cell + (cols - 1) * gap) : std::ceil(190.0f * s);
    float h = count > 0 ? std::ceil(pad * 2 + rows * cell + (rows - 1) * gap) : std::ceil(44.0f * s);

    for (int i = 0; i < count; ++i) {
        int col = i % cols;
        int row = i / cols;
        float x = pad + col * (cell + gap);
        float y = pad + row * (cell + gap);
        g_trayPop.cellRects.push_back({x, y, x + cell, y + cell});
    }

    const RECT& mr = g_dock.monitorRect;
    int px = std::clamp(centerScreenX - static_cast<int>(w * 0.5f), static_cast<int>(mr.left + 8),
                        static_cast<int>(mr.right - w - 8));
    int py = static_cast<int>(mr.top + g_bar.heightPx + 6.0f * s);

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OpenTrayPopup), &hSelf);
    static bool s_reg = false;
    if (!s_reg) {
        WNDCLASSEXW wc{.cbSize = sizeof(wc),
                       .style = CS_DBLCLKS,
                       .lpfnWndProc = TrayPopupWndProc,
                       .hInstance = hSelf,
                       .hCursor = LoadCursorW(nullptr, IDC_ARROW),
                       .lpszClassName = kTrayPopupClassName};
        RegisterClassExW(&wc);
        s_reg = true;
    }

    g_trayPop.hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                     kTrayPopupClassName, L"", WS_POPUP, px, py, static_cast<int>(w), static_cast<int>(h),
                                     nullptr, nullptr, hSelf, nullptr);
    if (!g_trayPop.hwnd) {
        return;
    }
    g_trayPop.widthPx = w;
    g_trayPop.heightPx = h;
    g_trayPop.hoveredCell = -1;
    g_trayPop.open = true;

    InitGlassPopupWindowShell(g_trayPop.hwnd, w, h, std::min(g_settings.popupRadius * s, .5f * std::min(w, h)),
                              g_trayPop.target, g_trayPop.root, g_trayPop.glassContainer, g_trayPop.clipGeom,
                              g_trayPop.fallbackBackdrop, g_trayPop.fallbackTint, g_trayPop.uiSurface, g_trayPop.uiBrush,
                              g_trayPop.uiVisual);
    RenderTrayPopup();
    ShowWindow(g_trayPop.hwnd, SW_SHOW);
    SetForegroundWindow(g_trayPop.hwnd);
    g_bar.openSlotId = static_cast<int>(BarItemId::Tray);
    RenderFinderBar();
}

int DaysInMonth(int year, int month) {
    static const int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        return 29;
    }
    return kDays[std::clamp(month - 1, 0, 11)];
}

int FirstWeekdayOfMonth(int year, int month) {
    static const int t[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int y = year - (month < 3 ? 1 : 0);
    return (y + y / 4 - y / 100 + y / 400 + t[month - 1] + 1) % 7;
}

void RenderCalendarPopup() {
    if (!g_cal.open || !g_cal.uiSurface || !g_gfx.dwriteFactory) {
        return;
    }
    const float s = g_dock.scale;
    const float W = g_cal.widthPx;
    const float H = g_cal.heightPx;
    const bool dark = g_dock.darkMode;
    auto acc = GetAccentColor();
    D2D1_COLOR_F accCol = D2D1::ColorF(acc.R / 255.0f, acc.G / 255.0f, acc.B / 255.0f, 0.92f);
    D2D1_COLOR_F fg = dark ? D2D1::ColorF(1, 1, 1, 0.94f) : D2D1::ColorF(0.08f, 0.08f, 0.11f, 0.94f);
    D2D1_COLOR_F fgSub = dark ? D2D1::ColorF(1, 1, 1, 0.52f) : D2D1::ColorF(0.08f, 0.08f, 0.11f, 0.52f);

    SYSTEMTIME today{};
    GetLocalTime(&today);

    DrawCompositionSurface(g_cal.uiSurface, [&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        dc->CreateSolidColorBrush(fg, br.put());
        auto makeFmt = [&](float sz, DWRITE_FONT_WEIGHT wt, DWRITE_TEXT_ALIGNMENT al) {
            winrt::com_ptr<IDWriteTextFormat> f;
            g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, wt, DWRITE_FONT_STYLE_NORMAL,
                                                  DWRITE_FONT_STRETCH_NORMAL, sz, L"en-us", f.put());
            if (f) {
                f->SetTextAlignment(al);
                f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
            return f;
        };
        auto fHead = makeFmt(14.0f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING);
        auto fDay = makeFmt(12.0f * s, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_TEXT_ALIGNMENT_CENTER);
        auto fDow = makeFmt(10.5f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER);

        static const PCWSTR kMonths[12] = {L"January", L"February", L"March",     L"April",   L"May",      L"June",
                                           L"July",    L"August",   L"September", L"October", L"November", L"December"};
        std::wstring title =
            std::wstring(kMonths[std::clamp(g_cal.viewMonth - 1, 0, 11)]) + L" " + std::to_wstring(g_cal.viewYear);

        const float pad = 14.0f * s;
        br->SetColor(fg);
        dc->DrawText(title.c_str(), static_cast<UINT32>(title.size()), fHead.get(),
                     D2D1::RectF(pad, pad, W - 70 * s, pad + 26 * s), br.get());

        g_cal.rcPrev = {W - 62 * s, pad, W - 38 * s, pad + 24 * s};
        g_cal.rcNext = {W - 34 * s, pad, W - 10 * s, pad + 24 * s};
        if (g_cal.hoverBtn == 1 || g_cal.hoverBtn == 2) {
            br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.14f) : D2D1::ColorF(0, 0, 0, 0.08f));
            dc->FillRoundedRectangle(D2D1::RoundedRect(g_cal.hoverBtn == 1 ? g_cal.rcPrev : g_cal.rcNext, 6 * s, 6 * s),
                                     br.get());
        }
        br->SetColor(fg);
        dc->DrawText(L"\u2039", 1, fDay.get(), g_cal.rcPrev, br.get());
        dc->DrawText(L"\u203A", 1, fDay.get(), g_cal.rcNext, br.get());

        static const PCWSTR kDow[7] = {L"Su", L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa"};
        float colW = (W - 2.0f * pad) / 7.0f;
        float y = pad + 34.0f * s;
        br->SetColor(fgSub);
        for (int c = 0; c < 7; ++c) {
            dc->DrawText(kDow[c], 2, fDow.get(), D2D1::RectF(pad + c * colW, y, pad + (c + 1) * colW, y + 18 * s),
                         br.get());
        }
        y += 22.0f * s;

        int firstDow = FirstWeekdayOfMonth(g_cal.viewYear, g_cal.viewMonth);
        int days = DaysInMonth(g_cal.viewYear, g_cal.viewMonth);
        float rowH = 29.0f * s;
        for (int d = 1; d <= days; ++d) {
            int slot = firstDow + (d - 1);
            int col = slot % 7;
            int row = slot / 7;
            D2D1_RECT_F rc{pad + col * colW, y + row * rowH, pad + (col + 1) * colW, y + (row + 1) * rowH};
            bool isToday = (g_cal.viewYear == today.wYear && g_cal.viewMonth == today.wMonth && d == today.wDay);
            if (isToday) {
                float cx = (rc.left + rc.right) * 0.5f;
                float cy = (rc.top + rc.bottom) * 0.5f;
                float r = 12.0f * s;
                br->SetColor(accCol);
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), br.get());
                br->SetColor(D2D1::ColorF(1, 1, 1, 0.98f));
            } else {
                br->SetColor(fg);
            }
            std::wstring ds = std::to_wstring(d);
            dc->DrawText(ds.c_str(), static_cast<UINT32>(ds.size()), fDay.get(), rc, br.get());
        }

        g_cal.rcFooter = {pad, H - 36 * s, W - pad, H - 10 * s};
        if (g_cal.hoverBtn == 3) {
            br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.12f) : D2D1::ColorF(0, 0, 0, 0.07f));
            dc->FillRoundedRectangle(D2D1::RoundedRect(g_cal.rcFooter, 8 * s, 8 * s), br.get());
        }
        br->SetColor(fgSub);
        PCWSTR ft = L"Date & Time Settings\u2026";
        dc->DrawText(ft, static_cast<UINT32>(wcslen(ft)), fDay.get(), g_cal.rcFooter, br.get());
    });
}

void CloseCalendarPopup() {
    if (!g_cal.open && !g_cal.hwnd) {
        return;
    }
    g_cal.open = false;
    g_cal.uiVisual = nullptr;
    g_cal.uiBrush = nullptr;
    g_cal.uiSurface = nullptr;
    g_cal.fallbackTint = nullptr;
    g_cal.fallbackBackdrop = nullptr;
    g_cal.clipGeom = nullptr;
    g_cal.glassContainer = nullptr;
    g_cal.root = nullptr;
    g_cal.target = nullptr;
    if (g_cal.hwnd) {
        ShowWindow(g_cal.hwnd, SW_HIDE);
        DestroyWindow(g_cal.hwnd);
        g_cal.hwnd = nullptr;
    }
    if (g_bar.openSlotId == static_cast<int>(BarItemId::Clock)) {
        g_bar.openSlotId = -1;
        RenderFinderBar();
    }
}

LRESULT CALLBACK CalendarPopupWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        switch (msg) {
            case WM_ACTIVATE:
                if (LOWORD(wp) == WA_INACTIVE) {
                    CloseCalendarPopup();
                }
                return 0;
            case WM_KEYDOWN:
                if (wp == VK_ESCAPE) {
                    CloseCalendarPopup();
                }
                return 0;
            case WM_MOUSEMOVE: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                int hb = -1;
                if (PointInRectF(g_cal.rcPrev, lx, ly))
                    hb = 1;
                else if (PointInRectF(g_cal.rcNext, lx, ly))
                    hb = 2;
                else if (PointInRectF(g_cal.rcFooter, lx, ly))
                    hb = 3;
                if (hb != g_cal.hoverBtn) {
                    g_cal.hoverBtn = hb;
                    RenderCalendarPopup();
                }
                return 0;
            }
            case WM_LBUTTONUP: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                if (PointInRectF(g_cal.rcPrev, lx, ly)) {
                    if (--g_cal.viewMonth < 1) {
                        g_cal.viewMonth = 12;
                        --g_cal.viewYear;
                    }
                    RenderCalendarPopup();
                } else if (PointInRectF(g_cal.rcNext, lx, ly)) {
                    if (++g_cal.viewMonth > 12) {
                        g_cal.viewMonth = 1;
                        ++g_cal.viewYear;
                    }
                    RenderCalendarPopup();
                } else if (PointInRectF(g_cal.rcFooter, lx, ly)) {
                    CloseCalendarPopup();
                    OpenShellUri(L"ms-settings:dateandtime");
                }
                return 0;
            }
        }
    } catch (...) {
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void OpenCalendarPopup(int rightEdgeScreenX) {
    CloseAllMenus();
    CloseAllFinderBarPopups();
    SYSTEMTIME st{};
    GetLocalTime(&st);
    g_cal.viewYear = st.wYear;
    g_cal.viewMonth = st.wMonth;

    const float s = g_dock.scale;
    float w = std::ceil(268.0f * s);
    float h = std::ceil(292.0f * s);
    const RECT& mr = g_dock.monitorRect;
    int px = std::clamp(rightEdgeScreenX - static_cast<int>(w), static_cast<int>(mr.left + 8),
                        static_cast<int>(mr.right - w - 8));
    int py = static_cast<int>(mr.top + g_bar.heightPx + 6.0f * s);

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OpenCalendarPopup), &hSelf);
    static bool s_reg = false;
    if (!s_reg) {
        WNDCLASSEXW wc{.cbSize = sizeof(wc),
                       .lpfnWndProc = CalendarPopupWndProc,
                       .hInstance = hSelf,
                       .hCursor = LoadCursorW(nullptr, IDC_ARROW),
                       .lpszClassName = kCalendarPopupClassName};
        RegisterClassExW(&wc);
        s_reg = true;
    }

    g_cal.hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
                                 kCalendarPopupClassName, L"", WS_POPUP, px, py, static_cast<int>(w), static_cast<int>(h),
                                 nullptr, nullptr, hSelf, nullptr);
    if (!g_cal.hwnd) {
        return;
    }
    g_cal.widthPx = w;
    g_cal.heightPx = h;
    g_cal.hoverBtn = -1;
    g_cal.open = true;

    InitGlassPopupWindowShell(g_cal.hwnd, w, h, std::min(g_settings.popupRadius * s, .5f * std::min(w, h)), g_cal.target,
                              g_cal.root, g_cal.glassContainer, g_cal.clipGeom, g_cal.fallbackBackdrop,
                              g_cal.fallbackTint, g_cal.uiSurface, g_cal.uiBrush, g_cal.uiVisual);
    RenderCalendarPopup();
    ShowWindow(g_cal.hwnd, SW_SHOW);
    SetForegroundWindow(g_cal.hwnd);
    g_bar.openSlotId = static_cast<int>(BarItemId::Clock);
    RenderFinderBar();
}

float MeasureBarTextWidth(IDWriteTextFormat* fmt, const std::wstring& txt) {
    if (!fmt || txt.empty() || !g_gfx.dwriteFactory) {
        return 0.0f;
    }
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (FAILED(g_gfx.dwriteFactory->CreateTextLayout(txt.c_str(), static_cast<UINT32>(txt.size()), fmt, 4096.0f, 200.0f,
                                                     layout.put())) ||
        !layout) {
        return 0.0f;
    }
    DWRITE_TEXT_METRICS tm{};
    if (SUCCEEDED(layout->GetMetrics(&tm))) {
        return tm.widthIncludingTrailingWhitespace;
    }
    return 0.0f;
}

void DrawFinderBarVectorIcon(ID2D1DeviceContext* dc,
                             ID2D1SolidColorBrush* br,
                             BarItemId id,
                             const D2D1_RECT_F& r,
                             float s,
                             D2D1_COLOR_F fg,
                             bool dark) {
    float cx = (r.left + r.right) * 0.5f;
    float cy = (r.top + r.bottom) * 0.5f;
    br->SetColor(fg);

    switch (id) {
        case BarItemId::Logo: {
            float rad = 5.4f * s;
            dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - 1.6f * s, cy + 1.2f * s), rad * 0.72f, rad * 0.85f), br);
            dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + 1.6f * s, cy + 1.2f * s), rad * 0.72f, rad * 0.85f), br);
            winrt::com_ptr<ID2D1PathGeometry> leaf;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(leaf.put())) && SUCCEEDED(leaf->Open(sink.put()))) {
                sink->BeginFigure(D2D1::Point2F(cx, cy - 3.0f * s), D2D1_FIGURE_BEGIN_FILLED);
                sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + 0.5f * s, cy - 6.8f * s),
                                                                      D2D1::Point2F(cx + 3.4f * s, cy - 6.8f * s)));
                sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + 3.0f * s, cy - 3.3f * s),
                                                                      D2D1::Point2F(cx, cy - 3.0f * s)));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                dc->FillGeometry(leaf.get(), br);
            }
            break;
        }
        case BarItemId::Tray: {
            float sz = 3.5f * s;
            dc->DrawLine(D2D1::Point2F(cx - sz, cy + sz * 0.4f), D2D1::Point2F(cx, cy - sz * 0.6f), br, 1.5f * s);
            dc->DrawLine(D2D1::Point2F(cx, cy - sz * 0.6f), D2D1::Point2F(cx + sz, cy + sz * 0.4f), br, 1.5f * s);
            break;
        }
        case BarItemId::Battery: {
            float bw = 20.0f * s;
            float bh = 10.5f * s;
            float bx = r.left + 6.0f * s;
            float by = cy - bh * 0.5f;
            D2D1_ROUNDED_RECT body = D2D1::RoundedRect(D2D1::RectF(bx, by, bx + bw, by + bh), 2.8f * s, 2.8f * s);
            br->SetColor(D2D1::ColorF(fg.r, fg.g, fg.b, 0.55f));
            dc->DrawRoundedRectangle(body, br, 1.15f * s);
            dc->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(bx + bw + 1.0f * s, cy - 2.0f * s, bx + bw + 2.6f * s, cy + 2.0f * s),
                                  0.8f * s, 0.8f * s),
                br);
            float frac = std::clamp(g_bar.status.batteryPct / 100.0f, 0.05f, 1.0f);
            D2D1_COLOR_F fillCol = fg;
            if (g_bar.status.batteryCharging) {
                fillCol = D2D1::ColorF(0.20f, 0.84f, 0.42f, 0.96f);
            } else if (g_bar.status.batteryPct <= 20) {
                fillCol = D2D1::ColorF(1.0f, 0.28f, 0.25f, 0.96f);
            }
            br->SetColor(fillCol);
            float padIn = 2.0f * s;
            dc->FillRoundedRectangle(
                D2D1::RoundedRect(
                    D2D1::RectF(bx + padIn, by + padIn, bx + padIn + (bw - 2.0f * padIn) * frac, by + bh - padIn),
                    1.3f * s, 1.3f * s),
                br);
            break;
        }
        case BarItemId::Network: {
            if (g_bar.status.netKind == 2) {
                dc->DrawRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(cx - 5.5f * s, cy - 4.5f * s, cx + 5.5f * s, cy + 4.5f * s), 1.5f * s,
                                      1.5f * s),
                    br, 1.35f * s);
                dc->FillRectangle(D2D1::RectF(cx - 2.2f * s, cy - 1.5f * s, cx + 2.2f * s, cy + 1.5f * s), br);
            } else {
                int bars = (g_bar.status.netKind == 0)
                               ? 0
                               : (g_bar.status.wifiQuality >= 70 ? 3 : (g_bar.status.wifiQuality >= 40 ? 2 : 1));
                float oy = cy + 4.2f * s;
                br->SetColor(bars > 0 ? fg : D2D1::ColorF(fg.r, fg.g, fg.b, 0.35f));
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, oy), 1.4f * s, 1.4f * s), br);
                for (int b = 1; b <= 3; ++b) {
                    float rad = (2.8f + b * 2.5f) * s;
                    br->SetColor(b <= bars ? fg : D2D1::ColorF(fg.r, fg.g, fg.b, 0.28f));
                    winrt::com_ptr<ID2D1PathGeometry> arc;
                    winrt::com_ptr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(arc.put())) && SUCCEEDED(arc->Open(sink.put()))) {
                        float dx = rad * 0.72f;
                        float dy = rad * 0.69f;
                        sink->BeginFigure(D2D1::Point2F(cx - dx, oy - dy), D2D1_FIGURE_BEGIN_HOLLOW);
                        sink->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + dx, oy - dy), D2D1::SizeF(rad, rad), 0.0f,
                                                      D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                        sink->EndFigure(D2D1_FIGURE_END_OPEN);
                        sink->Close();
                        dc->DrawGeometry(arc.get(), br, 1.35f * s);
                    }
                }
            }
            break;
        }
        case BarItemId::Volume: {
            winrt::com_ptr<ID2D1PathGeometry> spk;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(spk.put())) && SUCCEEDED(spk->Open(sink.put()))) {
                float sx = cx - 5.5f * s;
                sink->BeginFigure(D2D1::Point2F(sx, cy - 2.0f * s), D2D1_FIGURE_BEGIN_FILLED);
                sink->AddLine(D2D1::Point2F(sx + 2.8f * s, cy - 2.0f * s));
                sink->AddLine(D2D1::Point2F(sx + 6.0f * s, cy - 4.8f * s));
                sink->AddLine(D2D1::Point2F(sx + 6.0f * s, cy + 4.8f * s));
                sink->AddLine(D2D1::Point2F(sx + 2.8f * s, cy + 2.0f * s));
                sink->AddLine(D2D1::Point2F(sx, cy + 2.0f * s));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                dc->FillGeometry(spk.get(), br);
            }
            if (g_bar.status.muted || g_bar.status.volumePct == 0) {
                br->SetColor(D2D1::ColorF(fg.r, fg.g, fg.b, 0.72f));
                dc->DrawLine(D2D1::Point2F(cx + 2.0f * s, cy - 2.6f * s), D2D1::Point2F(cx + 6.6f * s, cy + 2.6f * s), br,
                             1.35f * s);
                dc->DrawLine(D2D1::Point2F(cx + 6.6f * s, cy - 2.6f * s), D2D1::Point2F(cx + 2.0f * s, cy + 2.6f * s), br,
                             1.35f * s);
            } else {
                int wv = g_bar.status.volumePct >= 66 ? 2 : (g_bar.status.volumePct >= 25 ? 1 : 0);
                for (int i = 0; i <= wv; ++i) {
                    float rx = (2.8f + i * 2.2f) * s;
                    float ry = (2.6f + i * 1.8f) * s;
                    winrt::com_ptr<ID2D1PathGeometry> arc;
                    winrt::com_ptr<ID2D1GeometrySink> asink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(arc.put())) && SUCCEEDED(arc->Open(asink.put()))) {
                        asink->BeginFigure(D2D1::Point2F(cx + 1.2f * s + rx * 0.55f, cy - ry), D2D1_FIGURE_BEGIN_HOLLOW);
                        asink->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + 1.2f * s + rx * 0.55f, cy + ry),
                                                       D2D1::SizeF(rx, ry), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                                       D2D1_ARC_SIZE_SMALL));
                        asink->EndFigure(D2D1_FIGURE_END_OPEN);
                        asink->Close();
                        dc->DrawGeometry(arc.get(), br, 1.25f * s);
                    }
                }
            }
            break;
        }
        case BarItemId::Search: {
            float rad = 4.2f * s;
            dc->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx - 1.2f * s, cy - 1.2f * s), rad, rad), br, 1.45f * s);
            dc->DrawLine(D2D1::Point2F(cx + 2.0f * s, cy + 2.0f * s), D2D1::Point2F(cx + 5.2f * s, cy + 5.2f * s), br,
                         1.55f * s);
            break;
        }
        case BarItemId::ControlCenter: {
            float pw = 13.0f * s;
            float ph = 5.4f * s;
            float pr = ph * 0.5f;
            float x0 = cx - pw * 0.5f;
            D2D1_RECT_F topP{x0, cy - ph - 1.0f * s, x0 + pw, cy - 1.0f * s};
            dc->DrawRoundedRectangle(D2D1::RoundedRect(topP, pr, pr), br, 1.15f * s);
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(topP.left + pr, (topP.top + topP.bottom) * 0.5f), pr * 0.72f, pr * 0.72f),
                br);
            D2D1_RECT_F botP{x0, cy + 1.0f * s, x0 + pw, cy + ph + 1.0f * s};
            dc->FillRoundedRectangle(D2D1::RoundedRect(botP, pr, pr), br);
            br->SetColor(dark ? D2D1::ColorF(0.08f, 0.08f, 0.12f, 0.90f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.92f));
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(botP.right - pr, (botP.top + botP.bottom) * 0.5f), pr * 0.62f, pr * 0.62f),
                br);
            break;
        }
        default:
            break;
    }
}

void RenderFinderBar() {
    if (!g_bar.hwnd || !g_gfx.compositor || !g_gfx.dwriteFactory) {
        return;
    }
    const float s = g_dock.scale;
    const float W = g_bar.widthPx;
    const float H = g_bar.heightPx;
    if (W < 10.0f || H < 10.0f) {
        return;
    }
    const bool dark = true;

    SIZE wantSz{static_cast<LONG>(std::ceil(W)), static_cast<LONG>(std::ceil(H))};
    if (!g_bar.fgSurface || g_bar.fgSurfSize.cx != wantSz.cx || g_bar.fgSurfSize.cy != wantSz.cy) {
        g_bar.fgSurface = CreateDrawingSurface(W, H);
        g_bar.fgSurfSize = wantSz;
        if (g_bar.fgBrush && g_bar.fgSurface) {
            g_bar.fgBrush.Surface(g_bar.fgSurface);
        }
    }
    if (g_bar.fgVisual) {
        g_bar.fgVisual.Size({W, H});
    }
    if (!g_bar.fgSurface) {
        return;
    }

    g_bar.slots.clear();
    if (!g_bar.fmtReg || std::fabs(g_bar.cachedFmtScale - s) > 0.001f) {
        g_bar.fmtReg = nullptr;
        g_bar.fmtBold = nullptr;
        g_bar.fmtSmall = nullptr;
        g_bar.cachedFmtScale = s;
        g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
                                              DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f * s, L"en-us",
                                              g_bar.fmtReg.put());
        g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_BOLD,
                                              DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.2f * s, L"en-us",
                                              g_bar.fmtBold.put());
        g_gfx.dwriteFactory->CreateTextFormat(ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
                                              DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f * s, L"en-us",
                                              g_bar.fmtSmall.put());
        for (auto* f : {g_bar.fmtReg.get(), g_bar.fmtBold.get(), g_bar.fmtSmall.get()}) {
            if (f) {
                f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            }
        }
    }
    auto& fmtReg = g_bar.fmtReg;
    auto& fmtBold = g_bar.fmtBold;
    auto& fmtSmall = g_bar.fmtSmall;

    const float itemPadX = 9.0f * s;
    float lx = 6.0f * s;

    g_bar.slots.push_back(
        {static_cast<int>(BarItemId::Logo), L"", {lx, 2 * s, lx + 30 * s, H - 2 * s}, false, false, nullptr});
    lx += 30 * s + 2 * s;

    float appW = MeasureBarTextWidth(fmtBold.get(), g_bar.activeAppName) + itemPadX * 2;
    g_bar.slots.push_back({static_cast<int>(BarItemId::ActiveApp),
                           g_bar.activeAppName,
                           {lx, 2 * s, lx + appW, H - 2 * s},
                           true,
                           false,
                           nullptr});
    lx += appW;

    bool addedWin32Menus = false;
    if (!g_bar.isFinderActive && g_bar.activeHwnd && IsWindow(g_bar.activeHwnd)) {
        if (HMENU hMenu = GetMenu(g_bar.activeHwnd)) {
            int cnt = std::min(GetMenuItemCount(hMenu), 10);
            for (int i = 0; i < cnt; ++i) {
                MENUITEMINFOW mii{};
                mii.cbSize = sizeof(mii);
                mii.fMask = MIIM_STRING | MIIM_SUBMENU;
                WCHAR buf[64]{};
                mii.dwTypeData = buf;
                mii.cch = ARRAYSIZE(buf);
                if (GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii) && buf[0]) {
                    std::wstring lbl = CleanWin32MenuLabel(buf);
                    float mw = MeasureBarTextWidth(fmtReg.get(), lbl) + itemPadX * 2;
                    if (lx + mw < W * 0.56f) {
                        g_bar.slots.push_back({static_cast<int>(BarItemId::GlobalMenuBase) + i,
                                               lbl,
                                               {lx, 2 * s, lx + mw, H - 2 * s},
                                               false,
                                               false,
                                               mii.hSubMenu});
                        lx += mw;
                        addedWin32Menus = true;
                    }
                }
            }
        }
    }

    if (!addedWin32Menus) {
        std::vector<PCWSTR> names;
        if (g_bar.isFinderActive) {
            names = {L"File", L"Edit", L"View", L"Go", L"Window", L"Help"};
        } else if (IsBrowserExe(g_bar.activeExeName)) {
            names = {L"File", L"Edit", L"View", L"History", L"Bookmarks", L"Window", L"Help"};
        } else if (IsCodeEditorExe(g_bar.activeExeName)) {
            names = {L"File", L"Edit", L"View", L"Terminal", L"Window", L"Help"};
        } else {
            names = {L"File", L"Edit", L"View", L"Window", L"Help"};
        }
        for (size_t i = 0; i < names.size(); ++i) {
            std::wstring lbl = names[i];
            float mw = MeasureBarTextWidth(fmtReg.get(), lbl) + itemPadX * 2;
            if (lx + mw < W * 0.58f) {
                g_bar.slots.push_back({static_cast<int>(BarItemId::GlobalMenuBase) + static_cast<int>(i),
                                       lbl,
                                       {lx, 2 * s, lx + mw, H - 2 * s},
                                       false,
                                       false,
                                       nullptr});
                lx += mw;
            }
        }
    }

    float rx = W - 6.0f * s;
    auto pushRight = [&](BarItemId id, const std::wstring& lbl, float slotW) {
        rx -= slotW;
        g_bar.slots.push_back({static_cast<int>(id), lbl, {rx, 2 * s, rx + slotW, H - 2 * s}, false, true, nullptr});
        rx -= g_settings.statusGap * s;
    };

    float clockW = MeasureBarTextWidth(fmtReg.get(), g_bar.status.clockText) + 16.0f * s;
    pushRight(BarItemId::Clock, g_bar.status.clockText, clockW);
    pushRight(BarItemId::ControlCenter, L"", 28.0f * s);
    pushRight(BarItemId::Search, L"", 26.0f * s);
    pushRight(BarItemId::Volume, L"", 26.0f * s);
    pushRight(BarItemId::Network, L"", 26.0f * s);

    if (g_bar.status.hasBattery) {
        std::wstring pctLbl =
            g_settings.finderBarShowBatteryPct ? (std::to_wstring(g_bar.status.batteryPct) + L"%") : L"";
        float pctW = pctLbl.empty() ? 0.0f : (MeasureBarTextWidth(fmtSmall.get(), pctLbl) + 4 * s);
        pushRight(BarItemId::Battery, pctLbl, 32.0f * s + pctW);
    }

    if (g_settings.finderBarShowTray) {
        pushRight(BarItemId::Tray, L"", 24.0f * s);
    }

    auto& slots = g_bar.slots;
    float groupLeft = W, groupRight = 0;
    for (const auto& slot : slots) {
        if (!slot.isRight)
            continue;
        groupLeft = std::min(groupLeft, slot.rect.left);
        groupRight = std::max(groupRight, slot.rect.right);
    }
    const float centeredLeft = std::round((W - (groupRight - groupLeft)) * .5f);
    const float limit = g_settings.centerBar ? centeredLeft - 6 * s : rx - 3 * s;
    auto outside = [limit](const BarSlot& slot) {
        return !slot.isRight && (g_settings.hideLeftMenus || slot.rect.right > limit);
    };
    slots.erase(std::remove_if(slots.begin(), slots.end(), outside), slots.end());
    lx = 0;
    for (const auto& slot : g_bar.slots) {
        if (!slot.isRight)
            lx = std::max(lx, slot.rect.right);
    }
    float shift = g_settings.centerBar ? groupLeft - centeredLeft
                                       : std::min(g_settings.statusInset * s, std::max(0.f, rx - lx - 4 * s));
    D2D1_RECT_F band{W, 2 * s, 0, H - 2 * s};
    D2D1_RECT_F leftBand{W, 2 * s, 0, H - 2 * s};
    for (auto& slot : g_bar.slots) {
        if (!slot.isRight) {
            leftBand.left = std::min(leftBand.left, slot.rect.left);
            leftBand.right = std::max(leftBand.right, slot.rect.right);
            continue;
        }
        slot.rect.left -= shift;
        slot.rect.right -= shift;
        band.left = std::min(band.left, slot.rect.left);
        band.right = std::max(band.right, slot.rect.right);
        if (slot.id == static_cast<int>(BarItemId::ControlCenter) && g_cc.open) {
            auto mr = g_dock.monitorRect;
            POINT anchor = PanelPosition(mr, g_bar.windowRect.left + int(slot.rect.right), H, s, g_cc.layout, g_settings);
            int x = anchor.x, y = anchor.y;
            if (Side::board.ui.open) {
                const auto& pos = Side::board.pos;
                x = std::max(x, pos.x + pos.w + int(std::ceil(25 * s)) + 6);
            }
            if (x != g_cc.posX || y != g_cc.posY) {
                g_cc.posX = x;
                g_cc.posY = y;
                SetWindowPos(g_cc.hwnd, nullptr, x, y, 0, 0, SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSIZE);
                panelLenses.last = GetTickCount64();
                MaskCenterShade(CenterOffset(std::clamp(centerMotion.visible, 0.f, 1.f)));
            }
        }
    }
    D2D1_COLOR_F fg = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.94f) : D2D1::ColorF(0.06f, 0.06f, 0.09f, 0.94f);
    D2D1_COLOR_F pillBg = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f) : D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.10f);
    DrawCompositionSurface(g_bar.fgSurface, [&](ID2D1DeviceContext* dc) {
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        dc->CreateSolidColorBrush(fg, br.put());

        const float shade = g_settings.topShade * .01f;
        if (g_settings.topBackground == TopBackground::Fade && shade > 0.f) {
            D2D1_GRADIENT_STOP stops[] = {{0.f, D2D1::ColorF(0, 0, 0, shade)},
                                          {.43f, D2D1::ColorF(0, 0, 0, shade * .60f)},
                                          {1.f, D2D1::ColorF(0, 0, 0, 0.f)}};
            winrt::com_ptr<ID2D1GradientStopCollection> collection;
            winrt::com_ptr<ID2D1LinearGradientBrush> fade;
            if (SUCCEEDED(dc->CreateGradientStopCollection(stops, 3, collection.put())) &&
                SUCCEEDED(dc->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0), D2D1::Point2F(0, H)), collection.get(),
                    fade.put())))
                dc->FillRectangle(D2D1::RectF(0, 0, W, H), fade.get());
        } else if (g_settings.topBackground == TopBackground::Pill && shade > 0.f) {
            br->SetColor(D2D1::ColorF(.025f, .03f, .055f, shade));
            for (auto r : {leftBand, band})
                if (r.right > r.left)
                    dc->FillRoundedRectangle(D2D1::RoundedRect(r, (H - 4 * s) * .5f, (H - 4 * s) * .5f), br.get());
        }
        for (const auto& sl : g_bar.slots) {
            const auto itemInk = fg;
            bool active = (sl.id == g_bar.openSlotId || sl.id == g_bar.hoveredSlotId);
            if (active) {
                br->SetColor(pillBg);
                dc->FillRoundedRectangle(D2D1::RoundedRect(sl.rect, 5.5f * s, 5.5f * s), br.get());
            }

            if (sl.id == static_cast<int>(BarItemId::Logo) || sl.id == static_cast<int>(BarItemId::Tray) ||
                sl.id == static_cast<int>(BarItemId::Network) || sl.id == static_cast<int>(BarItemId::Volume) ||
                sl.id == static_cast<int>(BarItemId::Search) || sl.id == static_cast<int>(BarItemId::ControlCenter)) {
                DrawFinderBarVectorIcon(dc, br.get(), static_cast<BarItemId>(sl.id), sl.rect, s, itemInk, dark);
            } else if (sl.id == static_cast<int>(BarItemId::Battery)) {
                DrawFinderBarVectorIcon(dc, br.get(), BarItemId::Battery, sl.rect, s, itemInk, dark);
                if (!sl.label.empty()) {
                    D2D1_RECT_F tr{sl.rect.left + 30.0f * s, sl.rect.top, sl.rect.right - 2.0f * s, sl.rect.bottom};
                    br->SetColor(itemInk);
                    dc->DrawText(sl.label.c_str(), static_cast<UINT32>(sl.label.size()), fmtSmall.get(), tr, br.get());
                }
            } else if (!sl.label.empty()) {
                IDWriteTextFormat* fmt = sl.bold ? fmtBold.get() : fmtReg.get();
                D2D1_RECT_F tr{sl.rect.left + itemPadX, sl.rect.top, sl.rect.right - itemPadX, sl.rect.bottom};
                br->SetColor(itemInk);
                dc->DrawText(sl.label.c_str(), static_cast<UINT32>(sl.label.size()), fmt, tr, br.get());
            }
        }
    });
}

void OpenMenuForFinderBarSlot(const BarSlot& sl) {
    RECT barRc{};
    if (!g_bar.hwnd || !GetWindowRect(g_bar.hwnd, &barRc)) {
        return;
    }
    int anchorY = barRc.bottom + static_cast<int>(4.0f * g_dock.scale);
    int leftX = barRc.left + static_cast<int>(sl.rect.left);
    int rightX = barRc.left + static_cast<int>(sl.rect.right);
    int centerX = (leftX + rightX) / 2;

    if (sl.id == static_cast<int>(BarItemId::ControlCenter)) {
        if (g_cc.open) {
            BeginCenterDismiss();
        } else {
            OpenControlCenterPopup(rightX);
        }
        return;
    }
    if (sl.id == static_cast<int>(BarItemId::Tray)) {
        if (g_trayPop.open) {
            CloseTrayPopup();
        } else {
            OpenTrayPopup(centerX);
        }
        return;
    }
    if (sl.id == static_cast<int>(BarItemId::Clock)) {
        if (g_cal.open) {
            CloseCalendarPopup();
        } else {
            OpenCalendarPopup(rightX);
        }
        return;
    }
    if (sl.id == static_cast<int>(BarItemId::Search)) {
        CloseAllMenus();
        CloseAllFinderBarPopups();
        SendKeyCombo(0, VK_LWIN);  // Start menu
        return;
    }
    if (sl.id == static_cast<int>(BarItemId::Volume) && g_settings.volumeButton != 2) {
        if (g_settings.volumeButton == 0 && g_settings.embeddedMixer) {
            for (auto& slot : g_bar.slots) {
                if (slot.id == static_cast<int>(BarItemId::ControlCenter)) {
                    rightX = barRc.left + int(slot.rect.right);
                    break;
                }
            }
            OpenControlCenterPopup(rightX);
            ChangeCenterPage(CenterPage::Mixer);
            return;
        }
        CloseAllMenus();
        CloseAllFinderBarPopups();
        OpenVolumeMixer();
        return;
    }

    CloseAllFinderBarPopups();
    std::vector<MenuEntry> entries;
    if (sl.id == static_cast<int>(BarItemId::Logo)) {
        entries = BuildLogoBarMenu();
    } else if (sl.id == static_cast<int>(BarItemId::ActiveApp)) {
        entries = BuildActiveAppBarMenu();
    } else if (sl.id >= static_cast<int>(BarItemId::GlobalMenuBase) && sl.id < 90) {
        entries = BuildGlobalMenuByTitle(sl.label, sl.win32Sub);
    } else if (sl.id == static_cast<int>(BarItemId::Battery)) {
        std::wstring stLine =
            L"Battery: " + std::to_wstring(g_bar.status.batteryPct) + L"% (" +
            (g_bar.status.batteryCharging ? L"Charging" : (g_bar.status.batteryAc ? L"Plugged In" : L"On Battery")) +
            L")";
        entries.push_back({MenuEntry::Type::Action, stLine, false, false, nullptr, {}});
        if (g_bar.status.batteryRemainSec > 60 && !g_bar.status.batteryAc) {
            int mins = g_bar.status.batteryRemainSec / 60;
            std::wstring rem = std::to_wstring(mins / 60) + L"h " + std::to_wstring(mins % 60) + L"m remaining";
            entries.push_back({MenuEntry::Type::Action, rem, false, false, nullptr, {}});
        }
        entries.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action,
                           L"Power & Battery Settings\u2026",
                           false,
                           true,
                           [] { OpenShellUri(L"ms-settings:powersleep"); },
                           {}});
    } else if (sl.id == static_cast<int>(BarItemId::Network)) {
        std::wstring netLine =
            g_bar.status.netKind == 1
                ? (L"Wi-Fi: " + (g_bar.status.wifiSsid.empty() ? L"Connected" : g_bar.status.wifiSsid) + L" (" +
                   std::to_wstring(g_bar.status.wifiQuality) + L"%)")
                : (g_bar.status.netKind == 2 ? L"Ethernet: Connected" : L"Offline");
        entries.push_back({MenuEntry::Type::Action, netLine, false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action,
                           L"Available Networks\u2026",
                           false,
                           true,
                           [] { OpenShellUri(L"ms-availablenetworks:"); },
                           {}});
        entries.push_back({MenuEntry::Type::Action,
                           L"Network Settings\u2026",
                           false,
                           true,
                           [] { OpenShellUri(L"ms-settings:network"); },
                           {}});
    } else if (sl.id == static_cast<int>(BarItemId::Volume)) {
        entries.push_back({MenuEntry::Type::Action,
                           g_bar.status.muted ? L"Unmute Sound" : L"Mute Sound",
                           g_bar.status.muted,
                           true,
                           [] {
                               ToggleSystemMute();
                               PollAudioStatus(g_bar.status);
                               RenderFinderBar();
                           },
                           {}});
        entries.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        for (int lv : {100, 75, 50, 25}) {
            entries.push_back({MenuEntry::Type::Action,
                               L"Volume " + std::to_wstring(lv) + L"%",
                               !g_bar.status.muted && std::abs(g_bar.status.volumePct - lv) <= 5,
                               true,
                               [lv] {
                                   SetSystemVolumePct(lv);
                                   PollAudioStatus(g_bar.status);
                                   RenderFinderBar();
                               },
                               {}});
        }
        entries.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action,
                           L"Sound Settings\u2026",
                           false,
                           true,
                           [] { OpenShellUri(L"ms-settings:sound"); },
                           {}});
    }

    if (entries.empty()) {
        return;
    }
    CloseAllMenus();
    g_bar.openSlotId = sl.id;
    RenderFinderBar();
    OpenGlassMenuPopup(g_menus.mainPopup, std::move(entries), POINT{leftX, anchorY}, false, false);
}

int HitTestFinderBarSlot(float lx, float ly) {
    for (const auto& sl : g_bar.slots) {
        if (PointInRectF(sl.rect, lx, ly)) {
            return sl.id;
        }
    }
    return -1;
}

void UpdateTopAppBarReservation();
void ResizeFinderBarForMonitor();
void ResetFinderBarGpuResources();
void CheckBarFullscreenState();
void StopBarWinEventHook();

bool TryOpenAtTop(int y, WPARAM buttons) {
    if (!g_settings.openAtTop || Side::picking)
        return false;
    const int height = ActivationHeight();
    if (y >= height || y < 0 || topEdge.latched) {
        topEdge.enter(y, height, false);
        return false;
    }
    const bool allowed = !g_cc.open && !centerSwitching && !g_bar.hiddenForFullscreen && !g_menus.mainPopup.open &&
                         !g_trayPop.open && !g_cal.open && !g_quitting &&
                         !(buttons & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON | MK_XBUTTON1 | MK_XBUTTON2)) &&
                         !GetCapture() && !PointerButtonDown();
    if (!topEdge.enter(y, height, allowed))
        return false;
    int anchor = g_bar.windowRect.right;
    for (const auto& slot : g_bar.slots) {
        if (slot.id == int(BarItemId::ControlCenter)) {
            anchor = g_bar.windowRect.left + int(slot.rect.right);
            break;
        }
    }
    OpenControlCenterPopup(anchor, true);
    return true;
}

LRESULT CALLBACK FinderBarWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
        if (msg == Side::photoMessage) {
            Side::choose(int(wp));
            return 0;
        }
        if (g_dock.taskbarCreatedMsg && msg == g_dock.taskbarCreatedMsg) {
            if (GetTickCount64() >= g_bar.ignoreTaskbarCreatedUntil) {
                g_bar.topAppBarRegistered = false;
                UpdateTopAppBarReservation();
            }
            return 0;
        }
        switch (msg) {
            case WM_TIMER:
                if (wp == kTimerFinderBarStatus) {
                    CheckBarFullscreenState();
                    if (centerMotion.running)
                        return 0;
                    if (g_bar.hiddenForFullscreen)
                        return 0;
                    bool changed = g_bar.hwnd && PollFinderBarStatus(false);
                    if (g_settings.showBrightness && g_cc.open && !centerMotion.closing &&
                        centerTools.page == CenterPage::Home && g_cc.draggingSlider != 1 &&
                        g_bar.status.pollCounter % 10 == 0)
                        brightnessQueue.request(hwnd, -1);
                    if (changed)
                        RenderFinderBar();
                    if (g_cc.open && centerTools.page == CenterPage::Mixer) {
                        centerTools.readLevels();
                        RenderControlCenter();
                    } else if (g_cc.open && centerTools.page == CenterPage::Home && (changed || shownTrack.playing))
                        RenderControlCenter();
                    return 0;
                }
                if (wp == kTimerFullscreenCheck) {
                    CheckBarFullscreenState();
                    if (!g_bar.hiddenForFullscreen)
                        KillTimer(hwnd, kTimerFullscreenCheck);
                    return 0;
                }
                break;
            case kBrightnessResult:
                if (wp == brightnessQueue.serial && g_settings.showBrightness && g_cc.open &&
                    centerTools.page == CenterPage::Home && g_cc.draggingSlider != 1) {
                    g_bar.status.hasBrightness = lp >= 0 && lp <= 100;
                    if (g_bar.status.hasBrightness)
                        g_bar.status.brightnessPct = int(lp);
                    RenderControlCenter();
                }
                return 0;
            case kWmTrackChanged:
                if (g_cc.open && (g_settings.horizontalMedia || g_settings.verticalPanel)) {
                    {
                        std::lock_guard guard(mediaFeed.lock);
                        shownTrack = mediaFeed.latest;
                    }
                    if (centerTools.page == CenterPage::Home)
                        RenderControlCenter();
                }
                return 0;
            case kWmAppDeferredAction: {
                auto fn = std::move(g_menus.pendingAction);
                g_menus.pendingAction = nullptr;
                if (fn) {
                    fn();
                }
                return 0;
            }
            case kSwitchCenter: {
                if (!g_cc.open)
                    return 0;
                int right = g_cc.posX + int(g_cc.widthPx);
                for (const auto& slot : g_bar.slots)
                    if (slot.id == int(BarItemId::ControlCenter))
                        right = g_bar.windowRect.left + int(slot.rect.right);
                CloseControlCenter();
                if (wp == 1)
                    g_settings.pureBlur = !g_settings.pureBlur;
                else
                    g_settings.verticalPanel = !g_settings.verticalPanel;
                centerSwitching = true;
                try {
                    OpenControlCenterPopup(right);
                } catch (...) {
                    centerSwitching = false;
                    CloseControlCenter();
                    throw;
                }
                centerSwitching = false;
                return 0;
            }
            case kWmAppSettings:
                topEdge.latched = false;
                CloseAllFinderBarPopups();
                ShutdownLiquidCapture();
                LoadSettings();
                ResizeFinderBarForMonitor();
                UpdateTopAppBarReservation();
                PollFinderBarStatus(true);
                RenderFinderBar();
                return 0;
            case WM_SETTINGCHANGE:
                if (lp && _wcsicmp(reinterpret_cast<PCWSTR>(lp), L"ImmersiveColorSet") == 0) {
                    UpdateGlassAppearance();
                    RenderFinderBar();
                    if (g_cc.open)
                        RenderControlCenter();
                } else if (wp == SPI_SETWORKAREA) {
                    ResizeFinderBarForMonitor();
                }
                return 0;
            case WM_DWMCOLORIZATIONCOLORCHANGED:
                UpdateGlassAppearance();
                RenderFinderBar();
                return 0;
            case WM_DISPLAYCHANGE:
            case WM_DPICHANGED:
                CloseAllFinderBarPopups();
                CloseAllMenus();
                ShutdownLiquidCapture();
                ResetFinderBarGpuResources();
                g_dock.monitor = GetPrimaryMonitor();
                {
                    MONITORINFO mi{sizeof(mi)};
                    if (g_dock.monitor && GetMonitorInfoW(g_dock.monitor, &mi)) {
                        g_dock.monitorRect = mi.rcMonitor;
                    }
                }
                g_dock.scale = GetMonitorDpiScale(g_dock.monitor);
                ResizeFinderBarForMonitor();
                UpdateTopAppBarReservation();
                RenderFinderBar();
                return 0;
            case kWmAppQuit:
                g_quitting = true;
                if (Side::activePicker)
                    Side::activePicker->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
                StopBarWinEventHook();
                CloseAllMenus();
                CloseAllFinderBarPopups();
                KillTimer(hwnd, kTimerFinderBarStatus);
                KillTimer(hwnd, kTimerFullscreenCheck);
                DestroyWindow(hwnd);
                return 0;
            case WM_DESTROY:
                g_bar.hwnd = nullptr;
                g_dock.hwnd = nullptr;
                PostQuitMessage(0);
                return 0;
            case WM_MOUSEMOVE: {
                if (!g_bar.trackingMouse) {
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                    g_bar.trackingMouse = true;
                }
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                int hit = HitTestFinderBarSlot(lx, ly);
                if (TryOpenAtTop(int(ly), wp))
                    return 0;
                if (hit != g_bar.hoveredSlotId) {
                    g_bar.hoveredSlotId = hit;
                    RenderFinderBar();
                    if (g_bar.openSlotId != -1 && hit != -1 && hit != g_bar.openSlotId && g_menus.mainPopup.open &&
                        hit < 90) {
                        for (const auto& sl : g_bar.slots) {
                            if (sl.id == hit) {
                                OpenMenuForFinderBarSlot(sl);
                                break;
                            }
                        }
                    }
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                g_bar.trackingMouse = false;
                {
                    POINT p{};
                    if (GetCursorPos(&p) && !PtInRect(&g_bar.windowRect, p))
                        topEdge.latched = false;
                }
                if (g_bar.hoveredSlotId != -1) {
                    g_bar.hoveredSlotId = -1;
                    RenderFinderBar();
                }
                return 0;
            case WM_LBUTTONDOWN: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                int hit = HitTestFinderBarSlot(lx, ly);
                if (hit == -1) {
                    if (int(ly) < ActivationHeight())
                        topEdge.latched = true;
                    if (g_cc.open)
                        BeginCenterDismiss();
                    else {
                        CloseAllMenus();
                        CloseAllFinderBarPopups();
                    }
                    return 0;
                }
                if (g_cc.open && hit == int(BarItemId::ControlCenter)) {
                    if (int(ly) < ActivationHeight())
                        topEdge.latched = true;
                    BeginCenterDismiss();
                    return 0;
                }
                if (hit == g_bar.openSlotId) {
                    CloseAllMenus();
                    CloseAllFinderBarPopups();
                    return 0;
                }
                for (const auto& sl : g_bar.slots) {
                    if (sl.id == hit) {
                        const BarSlot selected = sl;
                        OpenMenuForFinderBarSlot(selected);
                        break;
                    }
                }
                return 0;
            }
            case WM_RBUTTONUP: {
                POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
                ClientToScreen(hwnd, &pt);
                CloseAllFinderBarPopups();
                CloseAllMenus();
                std::vector<MenuEntry> m;
                if (g_settings.changeWindowsTheme)
                    m.push_back({MenuEntry::Type::Action,
                                 IsWindowsAppsDarkMode() ? L"Switch to Light Mode" : L"Switch to Dark Mode",
                                 false,
                                 true,
                                 [] {
                                     ToggleWindowsDarkModeLive();
                                     UpdateGlassAppearance();
                                     RenderFinderBar();
                                 },
                                 {}});
                if (g_settings.finderBarShowTray) {
                    m.push_back({MenuEntry::Type::Action,
                                 L"Refresh Tray Icons",
                                 false,
                                 true,
                                 [] { RequestShellTrayIcons(); },
                                 {}});
                }
                if (!m.empty())
                    m.push_back({MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
                m.push_back(
                    {MenuEntry::Type::Action, L"Liquid Deck Settings\u2026", false, true, [] { OpenWindhawkUi(); }, {}});
                OpenGlassMenuPopup(g_menus.mainPopup, std::move(m), pt, false, false);
                return 0;
            }
            case WM_MOUSEWHEEL: {
                POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
                ScreenToClient(hwnd, &pt);
                int hit = HitTestFinderBarSlot(static_cast<float>(pt.x), static_cast<float>(pt.y));
                if (hit == static_cast<int>(BarItemId::Volume)) {
                    int delta = GET_WHEEL_DELTA_WPARAM(wp) > 0 ? 4 : -4;
                    PollAudioStatus(g_bar.status);
                    SetSystemVolumePct(g_bar.status.volumePct + delta);
                    PollAudioStatus(g_bar.status);
                    RenderFinderBar();
                    return 0;
                }
                break;
            }
        }
    } catch (...) {
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void RemoveTopAppBar() {
    if (g_bar.topAppBarRegistered && g_bar.topAppBarHwnd) {
        APPBARDATA abd{.cbSize = sizeof(abd), .hWnd = g_bar.topAppBarHwnd};
        SHAppBarMessage(ABM_REMOVE, &abd);
        g_bar.topAppBarRegistered = false;
    }
}

void UpdateTopAppBarReservation() {
    bool want = g_settings.finderBarReserveSpace && !g_quitting;
    if (!want || !g_bar.topAppBarHwnd) {
        RemoveTopAppBar();
        return;
    }
    HMONITOR mon = GetPrimaryMonitor();
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return;
    }
    float s = GetMonitorDpiScale(mon);
    int thick = static_cast<int>(std::ceil(static_cast<float>(g_settings.finderBarHeight) * s));
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = g_bar.topAppBarHwnd;
    abd.uCallbackMessage = kWmAppAppBar;
    if (!g_bar.topAppBarRegistered) {
        SHAppBarMessage(ABM_NEW, &abd);
        g_bar.topAppBarRegistered = true;
    }
    abd.uEdge = ABE_TOP;
    abd.rc = mi.rcMonitor;
    abd.rc.bottom = abd.rc.top + thick;
    SHAppBarMessage(ABM_QUERYPOS, &abd);
    abd.rc.bottom = abd.rc.top + thick;
    SHAppBarMessage(ABM_SETPOS, &abd);
}

LRESULT CALLBACK TopAppBarWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == kWmAppAppBar && wp == ABN_POSCHANGED) {
        UpdateTopAppBarReservation();
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void ResizeFinderBarForMonitor() {
    if (!g_bar.hwnd) {
        return;
    }
    HMONITOR mon = GetPrimaryMonitor();
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return;
    }
    g_bar.scale = GetMonitorDpiScale(mon);
    int w = mi.rcMonitor.right - mi.rcMonitor.left;
    int h = static_cast<int>(std::ceil(static_cast<float>(g_settings.finderBarHeight) * g_bar.scale));
    g_bar.widthPx = static_cast<float>(w);
    g_bar.heightPx = static_cast<float>(h);
    g_bar.windowRect = {mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.left + w, mi.rcMonitor.top + h};
    SetWindowPos(g_bar.hwnd, HWND_TOPMOST, mi.rcMonitor.left, mi.rcMonitor.top, w, h,
                 SWP_NOACTIVATE | (g_bar.hiddenForFullscreen ? SWP_HIDEWINDOW : 0));
    UpdateTopAppBarReservation();
    RenderFinderBar();
    if (!g_bar.hiddenForFullscreen && !IsWindowVisible(g_bar.hwnd))
        ShowWindow(g_bar.hwnd, SW_SHOWNOACTIVATE);
}

void SyncFinderBarFullscreenVisibility(bool hidden) {
    if (g_bar.hiddenForFullscreen == hidden) {
        return;
    }
    topEdge.latched = false;
    g_bar.hiddenForFullscreen = hidden;
    if (g_bar.hwnd) {
        if (hidden) {
            CloseAllFinderBarPopups();
            ShowWindow(g_bar.hwnd, SW_HIDE);
            SetTimer(g_bar.hwnd, kTimerFullscreenCheck, 240, nullptr);
        } else {
            SetWindowPos(g_bar.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            RenderFinderBar();
        }
    }
}

void InitFinderBar(HINSTANCE hInst) {
    if (!g_gfx.compositor) {
        return;
    }
    WNDCLASSEXW wcBar{.cbSize = sizeof(wcBar),
                      .lpfnWndProc = FinderBarWndProc,
                      .hInstance = hInst,
                      .hCursor = LoadCursorW(nullptr, IDC_ARROW),
                      .lpszClassName = kFinderBarClassName};
    RegisterClassExW(&wcBar);

    WNDCLASSEXW wcTop{.cbSize = sizeof(wcTop),
                      .lpfnWndProc = TopAppBarWndProc,
                      .hInstance = hInst,
                      .lpszClassName = kTopAppBarClassName};
    RegisterClassExW(&wcTop);

    WNDCLASSEXW wcTray{.cbSize = sizeof(wcTray),
                       .lpfnWndProc = TrayClientWndProc,
                       .hInstance = hInst,
                       .lpszClassName = kTrayClientClassName};
    RegisterClassExW(&wcTray);

    g_bar.trayClientHwnd =
        CreateWindowExW(0, kTrayClientClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);

    g_bar.topAppBarHwnd =
        CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kTopAppBarClassName, L"",
                        WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, hInst, nullptr);
    if (g_bar.topAppBarHwnd) {
        SetLayeredWindowAttributes(g_bar.topAppBarHwnd, 0, 0, LWA_ALPHA);
    }

    g_bar.hwnd =
        CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                        kFinderBarClassName, L"Liquid Deck", WS_POPUP, 0, 0, 100, 28, nullptr, nullptr, hInst, nullptr);
    if (!g_bar.hwnd) {
        return;
    }
    g_dock.hwnd = g_bar.hwnd;
    g_dock.taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    SetLayeredWindowAttributes(g_bar.hwnd, 0, 255, LWA_ALPHA);
    const BOOL hb = TRUE;
    DwmSetWindowAttribute(g_bar.hwnd, kDwmUseHostBackdropBrush, &hb, sizeof(hb));

    auto& c = g_gfx.compositor;
    auto desk = c.as<ICompositorDesktopInteropLocal>();
    if (SUCCEEDED(desk->CreateDesktopWindowTarget(g_bar.hwnd, TRUE, winrt::put_abi(g_bar.target))) && g_bar.target) {
        g_bar.root = c.CreateContainerVisual();
        g_bar.target.Root(g_bar.root);

        g_bar.fgBrush = c.CreateSurfaceBrush();
        g_bar.fgBrush.Stretch(wuc::CompositionStretch::Fill);
        g_bar.fgVisual = c.CreateSpriteVisual();
        g_bar.fgVisual.Brush(g_bar.fgBrush);
        g_bar.root.Children().InsertAtTop(g_bar.fgVisual);
    }

    PollFinderBarStatus(true);
    if (HWND fg = GetForegroundWindow()) {
        FinderBarUpdateActiveApp(fg);
    }
    ResizeFinderBarForMonitor();
    if (g_dock.hwnd) {
        SetTimer(g_dock.hwnd, kTimerFinderBarStatus, 1000, nullptr);
    }
}

void ShutdownFinderBar(HINSTANCE hInst) {
    if (g_dock.hwnd) {
        KillTimer(g_dock.hwnd, kTimerFinderBarStatus);
    }
    CloseAllFinderBarPopups();
    RemoveTopAppBar();
    if (g_bar.topAppBarHwnd) {
        DestroyWindow(g_bar.topAppBarHwnd);
        g_bar.topAppBarHwnd = nullptr;
    }
    if (g_bar.trayClientHwnd) {
        DestroyWindow(g_bar.trayClientHwnd);
        g_bar.trayClientHwnd = nullptr;
    }
    g_bar.fmtReg = nullptr;
    g_bar.fmtBold = nullptr;
    g_bar.fmtSmall = nullptr;
    g_bar.cachedFmtScale = 0.0f;
    g_bar.fgVisual = nullptr;
    g_bar.fgBrush = nullptr;
    g_bar.fgSurface = nullptr;
    g_bar.fgSurfSize = {};
    g_bar.root = nullptr;
    g_bar.target = nullptr;
    if (g_bar.hwnd) {
        DestroyWindow(g_bar.hwnd);
        g_bar.hwnd = nullptr;
    }
    ClearMirroredTrayIcons();
    g_sysCom.Shutdown();
    Side::album.shutdown();
    Side::balloons.clear();
    UnregisterClassW(Side::className, hInst);
    UnregisterClassW(kCenterShadeClass, hInst);
    UnregisterClassW(kControlCenterClassName, hInst);
    UnregisterClassW(kFinderBarClassName, hInst);
    UnregisterClassW(kTopAppBarClassName, hInst);
    UnregisterClassW(kTrayClientClassName, hInst);
}

void ResetFinderBarGpuResources() {
    CloseAllFinderBarPopups();
    g_bar.fgSurface = nullptr;
    g_bar.fgSurfSize = {};
    RenderFinderBar();
}

HWINEVENTHOOK g_barWinHook = nullptr;

void UpdateGlassAppearance() {
    g_settings.windowsDark = IsWindowsAppsDarkMode();
    if (g_settings.appearance == AppearanceMode::Dark) {
        g_dock.darkMode = true;
    } else if (g_settings.appearance == AppearanceMode::Light) {
        g_dock.darkMode = false;
    } else {
        g_dock.darkMode = IsSystemDarkMode();
    }
}

void LoadSettings() {
    DockSettings s;
    auto place = ReadWhStringSetting(L"musicPlace");
    s.pureBlur = false;
    s.blurRadius = std::clamp(Wh_GetIntSetting(L"blurRadius"), 0, 40);
    s.blurContrast = std::clamp(Wh_GetIntSetting(L"blurContrast"), -100, 100);
    s.blurSaturation = std::clamp(Wh_GetIntSetting(L"blurSaturation"), 0, 200);
    auto top = ReadWhStringSetting(L"topBackground");
    s.topBackground = top == L"none" ? TopBackground::None : top == L"pill" ? TopBackground::Pill : TopBackground::Fade;
    s.topShade = std::clamp(Wh_GetIntSetting(L"topShade"), 0, 95);
    if (place == L"wideBottom")
        s.musicPlace = MusicPlace::Horizontal;
    if (place == L"side")
        s.musicPlace = MusicPlace::Left;
    if (place == L"top")
        s.musicPlace = MusicPlace::Top;
    if (place == L"bottom")
        s.musicPlace = MusicPlace::Bottom;
    auto shape = ReadWhStringSetting(L"controlShape");
    if (shape == L"square")
        s.controlShape = ControlShape::Square;
    s.musicWidth = std::clamp(Wh_GetIntSetting(L"musicWidth"), 220, 540);
    s.mediaRadius = std::clamp(Wh_GetIntSetting(L"mediaRadius"), 5, 46);
    s.panelX = std::clamp(Wh_GetIntSetting(L"panelX"), -1600, 1600);
    s.panelY = std::clamp(Wh_GetIntSetting(L"panelY"), 0, 1200);
    s.iconSize = std::clamp(Wh_GetIntSetting(L"iconSize"), 12, 30);
    s.sliderHeight = std::clamp(Wh_GetIntSetting(L"sliderHeight"), 4, 18);
    s.statusGap = std::clamp(Wh_GetIntSetting(L"statusGap"), 0, 14);
    s.segmented = Wh_GetIntSetting(L"segmented") != 0;
    s.centerBar = ReadWhStringSetting(L"barPosition") == L"center";
    s.hideLeftMenus = Wh_GetIntSetting(L"hideLeftMenus") != 0;
    s.controlDarkness = std::clamp(Wh_GetIntSetting(L"controlDarkness"), 0, 80);
    s.openAtTop = Wh_GetIntSetting(L"openAtTop") != 0;
    s.closeBelow = Wh_GetIntSetting(L"closeBelow") != 0;
    s.passClicks = Wh_GetIntSetting(L"passClicks") != 0;
    s.edgeHeight = std::clamp(Wh_GetIntSetting(L"edgeHeight"), 1, 10);
    s.dimScreen = Wh_GetIntSetting(L"dimScreen") != 0;
    s.dimOpacity = std::clamp(Wh_GetIntSetting(L"dimOpacity"), 0, 85);
    s.centerAnimations = Wh_GetIntSetting(L"centerAnimations") != 0;
    s.animationMs = std::clamp(Wh_GetIntSetting(L"animationMs"), 150, 550);
    s.changeWindowsTheme = Wh_GetIntSetting(L"changeWindowsTheme") != 0;
    s.centerPlayer = Wh_GetIntSetting(L"centerPlayer") != 0;
    s.showBrightness = Wh_GetIntSetting(L"showBrightness") != 0;
    s.verticalPanel = ReadWhStringSetting(L"panelStyle") == L"vertical";
    auto position = ReadWhStringSetting(L"sliderPosition");
    s.sliderPosition = position == L"right" ? 2 : position == L"center" ? 0 : 1;
    s.sliderWidth = std::clamp(Wh_GetIntSetting(L"verticalWidth"), 75, 100);
    s.liquidBlack = std::clamp(Wh_GetIntSetting(L"liquidBlack"), 0, 85);
    s.liquidBlur = std::clamp(Wh_GetIntSetting(L"liquidBlur"), 0, 16);
    s.iconSaturation = std::clamp(Wh_GetIntSetting(L"iconSaturation"), 0, 300);
    s.verticalCell = std::clamp(Wh_GetIntSetting(L"verticalSize"), 62, 96);
    auto volume = ReadWhStringSetting(L"volumeButton");
    s.volumeButton = volume == L"classic" ? 1 : volume == L"menu" ? 2 : 0;
    s.horizontalMedia = Wh_GetIntSetting(L"horizontalMedia") != 0;
    s.statusInset = std::clamp(Wh_GetIntSetting(L"statusInset"), 0, 1600);
    s.embeddedMixer = Wh_GetIntSetting(L"embeddedMixer") != 0;
    s.tileRadius = std::clamp(Wh_GetIntSetting(L"tileRadius"), 4, 40);
    s.panelWidth = std::clamp(Wh_GetIntSetting(L"panelWidth"), 280, 600);
    s.mediaHeight = std::clamp(Wh_GetIntSetting(L"mediaHeight"), 96, 200);
    s.tileGap = std::clamp(Wh_GetIntSetting(L"tileGap"), 3, 18);
    s.tileFps = std::clamp(Wh_GetIntSetting(L"tileFps"), 5, 120);

    s.finderBarHeight = std::clamp(Wh_GetIntSetting(L"finderBarHeight"), 22, 40);
    std::wstring app = ReadWhStringSetting(L"appearance");
    if (app == L"dark") {
        s.appearance = AppearanceMode::Dark;
    } else if (app == L"light") {
        s.appearance = AppearanceMode::Light;
    } else {
        s.appearance = AppearanceMode::Auto;
    }

    std::wstring ref = ReadWhStringSetting(L"glassRefraction");
    if (ref == L"reflection") {
        s.glassRefraction = GlassRefraction::Reflection;
    } else if (ref == L"stretch") {
        s.glassRefraction = GlassRefraction::Stretch;
    } else {
        s.glassRefraction = GlassRefraction::Lens;
    }

    s.glassSaturation = std::clamp(Wh_GetIntSetting(L"glassSaturation"), 0, 300);
    s.specular = std::clamp(Wh_GetIntSetting(L"specular"), 0, 100);
    s.centerGlass = std::clamp(Wh_GetIntSetting(L"centerGlass"), 0, 100);
    s.rimDispersion = Wh_GetIntSetting(L"rimDispersion") != 0;
    s.showPhotos = Wh_GetIntSetting(L"showPhotos") != 0;
    s.showCalendar = Wh_GetIntSetting(L"showCalendar") != 0;
    s.secondaryGlass = Wh_GetIntSetting(L"secondaryGlass") != 0;
    s.secondaryWidth = std::clamp(Wh_GetIntSetting(L"secondaryWidth"), 1, 24);
    s.leftBoard = Wh_GetIntSetting(L"leftBoard") != 0;
    s.showAlertText = Wh_GetIntSetting(L"showAlertText") != 0;
    s.photoCount = std::clamp(Wh_GetIntSetting(L"photoCount"), 1, 20);
    s.popupRadius = std::clamp(Wh_GetIntSetting(L"popupRadius"), 10, 54);
    auto shapeId = [](const std::wstring& x) {
        return x == L"portrait" ? 1 : x == L"large" ? 2 : x == L"wide" ? 3 : x == L"square" ? 0 : x == L"extra" ? 4 : 5;
    };
    s.photoShape[0] = shapeId(ReadWhStringSetting(L"photoShape1"));
    s.photoShape[1] = shapeId(ReadWhStringSetting(L"photoShape2"));
    s.photoShape[2] = shapeId(ReadWhStringSetting(L"photoShape3"));
    s.photoShape[3] = shapeId(ReadWhStringSetting(L"photoShape4"));
    s.photoShape[4] = shapeId(ReadWhStringSetting(L"photoShape5"));
    s.photoShape[5] = shapeId(ReadWhStringSetting(L"photoShape6"));
    s.photoShape[6] = shapeId(ReadWhStringSetting(L"photoShape7"));
    s.photoShape[7] = shapeId(ReadWhStringSetting(L"photoShape8"));
    s.photoShape[8] = shapeId(ReadWhStringSetting(L"photoShape9"));
    s.photoShape[9] = shapeId(ReadWhStringSetting(L"photoShape10"));
    s.photoShape[10] = shapeId(ReadWhStringSetting(L"photoShape11"));
    s.photoShape[11] = shapeId(ReadWhStringSetting(L"photoShape12"));
    s.photoShape[12] = shapeId(ReadWhStringSetting(L"photoShape13"));
    s.photoShape[13] = shapeId(ReadWhStringSetting(L"photoShape14"));
    s.photoShape[14] = shapeId(ReadWhStringSetting(L"photoShape15"));
    s.photoShape[15] = shapeId(ReadWhStringSetting(L"photoShape16"));
    s.photoShape[16] = shapeId(ReadWhStringSetting(L"photoShape17"));
    s.photoShape[17] = shapeId(ReadWhStringSetting(L"photoShape18"));
    s.photoShape[18] = shapeId(ReadWhStringSetting(L"photoShape19"));
    s.photoShape[19] = shapeId(ReadWhStringSetting(L"photoShape20"));
    s.edgeContrast = std::clamp(Wh_GetIntSetting(L"edgeContrast"), 100, 250);
    s.secondaryEdge = std::clamp(Wh_GetIntSetting(L"secondaryEdge"), 0, 100);
    s.colorActive = Wh_GetIntSetting(L"colorActive") != 0;
    s.lightAngle = std::clamp(Wh_GetIntSetting(L"lightAngle"), 0, 360);
    s.glassEdgeDepth = std::clamp(Wh_GetIntSetting(L"deckDepth"), 1, 100);
    s.glassEdgeStrength = std::clamp(Wh_GetIntSetting(L"deckPower"), 0, 100);
    s.finderBarDesktopName = ReadWhStringSetting(L"finderBarDesktopName");
    if (s.finderBarDesktopName.empty()) {
        s.finderBarDesktopName = L"File Explorer";
    }
    s.finderBarReserveSpace = Wh_GetIntSetting(L"finderBarReserveSpace") != 0;
    s.finderBarShowSeconds = Wh_GetIntSetting(L"finderBarShowSeconds") != 0;
    s.finderBarShow24h = Wh_GetIntSetting(L"finderBarShow24h") != 0;
    s.finderBarShowBatteryPct = Wh_GetIntSetting(L"finderBarShowBatteryPct") != 0;
    s.finderBarShowTray = Wh_GetIntSetting(L"finderBarShowTray") != 0;

    if (!s.leftBoard || !s.showAlertText) {
        Side::balloons.clear();
        ++Side::generation;
    }
    g_settings = std::move(s);
    UpdateGlassAppearance();
}

void CheckBarFullscreenState() {
    bool fs = false;
    if (!fs) {
        HWND fg = GetForegroundWindow();
        if (fg && IsWindow(fg) && !IsIconic(fg)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(fg, &pid);
            if (pid != GetCurrentProcessId()) {
                WCHAR cls[64]{};
                GetClassNameW(fg, cls, ARRAYSIZE(cls));
                bool isDesktop = _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
                                 _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
                if (!isDesktop) {
                    RECT rc{};
                    if (SUCCEEDED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &rc, sizeof(rc))) ||
                        GetWindowRect(fg, &rc)) {
                        const RECT& mr = g_dock.monitorRect;
                        if (rc.left <= mr.left && rc.top <= mr.top && rc.right >= mr.right && rc.bottom >= mr.bottom) {
                            fs = !IsSnipOverlay(fg);
                        }
                    }
                }
            }
        }
    }
    if (!fs && !g_bar.hiddenForFullscreen && g_bar.hwnd && !IsWindowVisible(g_bar.hwnd)) {
        g_bar.hiddenForFullscreen = true;
    }
    if (fs != g_dock.fullscreenHidden || fs != g_bar.hiddenForFullscreen) {
        g_dock.fullscreenHidden = fs;
        SyncFinderBarFullscreenVisibility(fs);
    }
}

void CALLBACK BarWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG, DWORD, DWORD) {
    if (g_quitting || !g_bar.hwnd) {
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        FinderBarUpdateActiveApp(hwnd);
        SetTimer(g_bar.hwnd, kTimerFullscreenCheck, 120, nullptr);
    } else if (event == EVENT_SYSTEM_MOVESIZEEND || event == EVENT_SYSTEM_MINIMIZESTART ||
               event == EVENT_SYSTEM_MINIMIZEEND) {
        SetTimer(g_bar.hwnd, kTimerFullscreenCheck, 120, nullptr);
    }
}

void StartBarWinEventHook() {
    if (!g_barWinHook) {
        g_barWinHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND, nullptr, BarWinEventProc, 0, 0,
                                       WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    }
}

void StopBarWinEventHook() {
    if (g_barWinHook) {
        UnhookWinEvent(g_barWinHook);
        g_barWinHook = nullptr;
    }
}

void OnGraphicsDeviceLost() {
    ShutdownLiquidCapture();
    ResetFinderBarGpuResources();
    RenderFinderBar();
}

winrt::Windows::System::DispatcherQueueController g_dqController{nullptr};
HANDLE g_uiThread = nullptr;
DWORD g_uiThreadId = 0;

void ShutdownDispatcherQueue() {
    if (!g_dqController) {
        return;
    }
    try {
        auto controller = std::move(g_dqController);
        auto shutdown = controller.ShutdownQueueAsync();
        for (int i = 0; i < 100 && shutdown.Status() == wf::AsyncStatus::Started; ++i) {
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    } catch (...) {
    }
}

namespace DeckFrames {
long long now() {
    using namespace std::chrono;
    return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}
long long nextDue(long long due, long long start, long long end, int fps, unsigned still, int idleMs) {
    const long long period = std::max((1000000000LL + fps - 1) / fps, still > 12 ? idleMs * 1000000LL : 0LL);
    if (!due || start - due >= period)
        due = start;
    return due + ((end - due) / period + 1) * period;
}
void run() {
    constexpr DWORD highResolution = 0x2;  // CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, highResolution, TIMER_MODIFY_STATE | SYNCHRONIZE);
    long long mainDue = 0, sideDue = 0, armed = 0;
    for (;;) {
        MSG msg{};
        unsigned dispatched = 0;
        while (dispatched < 32 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                if (timer)
                    CloseHandle(timer);
                return;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            ++dispatched;
        }
        long long deadline = 0;
        if (g_cc.open && !centerMotion.closing && WantOpticalLiquidGlass() && g_settings.glassEdgeStrength &&
            g_settings.glassEdgeDepth) {
            const int fps = g_settings.tileFps;
            const long long start = now();
            const bool mainReady = start >= mainDue;
            const bool sideReady = Side::board.ui.open && start >= sideDue;
            if (mainReady || sideReady) {
                try {
                    FirstDeck::tick(g_cc.hwnd, Side::board.ui.hwnd);
                } catch (...) {
                    FirstDeck::ready = false;
                }
            }
            if (mainReady) {
                try {
                    LiveLensFrame(g_cc.hwnd);
                } catch (...) {
                    panelLenses.lens.dirty = true;
                }
            }
            if (sideReady) {
                try {
                    Side::updateGlass();
                } catch (...) {
                    Side::board.lens.lens.dirty = true;
                }
            }
            const long long finish = now();
            if (mainReady)
                mainDue = nextDue(mainDue, start, finish, fps, panelLenses.still, 125);
            deadline = mainDue;
            if (Side::board.ui.open) {
                if (sideReady)
                    sideDue = nextDue(sideDue, start, finish, fps, Side::board.lens.still, 150);
                deadline = std::min(deadline, sideDue);
            } else
                sideDue = 0;
        } else
            mainDue = sideDue = 0;
        if (dispatched == 32)
            continue;
        DWORD timeout = INFINITE;
        if (!deadline && armed) {
            CancelWaitableTimer(timer);
            armed = 0;
        }
        if (deadline) {
            const long long remaining = deadline - now();
            if (remaining <= 0)
                continue;
            if (timer && armed != deadline) {
                LARGE_INTEGER due{};
                due.QuadPart = -((remaining + 99) / 100);
                if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE))
                    armed = deadline;
                else {
                    CloseHandle(timer);
                    timer = nullptr;
                    armed = 0;
                }
            }
            if (!timer)
                timeout = DWORD((remaining + 999999) / 1000000);
        }
        DWORD result = MsgWaitForMultipleObjectsEx(armed ? 1 : 0, armed ? &timer : nullptr, timeout, QS_ALLINPUT,
                                                   MWMO_INPUTAVAILABLE);
        if (armed && result == WAIT_OBJECT_0)
            armed = 0;
        if (result == WAIT_FAILED) {
            if (timer)
                CloseHandle(timer);
            timer = nullptr;
            armed = 0;
            Sleep(1);
        }
    }
}
}

DWORD WINAPI UiThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT oleHr = OleInitialize(nullptr);

    HMODULE hCoreMsg = LoadLibraryExW(L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    using CreateDispatcherQueueController_t =
        HRESULT(WINAPI*)(DispatcherQueueOptions, ABI::Windows::System::IDispatcherQueueController**);
    auto createDqc = hCoreMsg ? reinterpret_cast<CreateDispatcherQueueController_t>(
                                    GetProcAddress(hCoreMsg, "CreateDispatcherQueueController"))
                              : nullptr;

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&UiThreadProc), &hSelf);

    bool ok = false;
    try {
        DispatcherQueueOptions opts{
            .dwSize = sizeof(opts),
            .threadType = DQTYPE_THREAD_CURRENT,
            .apartmentType = DQTAT_COM_NONE,
        };
        if (createDqc && SUCCEEDED(createDqc(opts, reinterpret_cast<ABI::Windows::System::IDispatcherQueueController**>(
                                                       winrt::put_abi(g_dqController))))) {
            wuc::Compositor compositor;
            if (InitGraphics(compositor)) {
                g_dock.hostBackdrop = compositor.CreateHostBackdropBrush();
                g_dock.monitor = GetPrimaryMonitor();
                MONITORINFO mi{sizeof(mi)};
                if (g_dock.monitor && GetMonitorInfoW(g_dock.monitor, &mi)) {
                    g_dock.monitorRect = mi.rcMonitor;
                }
                g_dock.scale = GetMonitorDpiScale(g_dock.monitor);
                InitFinderBar(hSelf);
                if (g_bar.hwnd) {
                    StartBarWinEventHook();
                    CheckBarFullscreenState();
                    ok = true;
                }
            }
        }
    } catch (...) {
    }

    if (ok && !g_quitting) {
        DeckFrames::run();
    }

    StopBarWinEventHook();
    CloseAllMenus();
    brightnessQueue.shutdown();
    mediaFeed.shutdown();
    ShutdownFinderBar(hSelf);
    UnregisterClassW(kMenuClassName, hSelf);
    ShutdownLiquidCapture();
    g_dock.hostBackdrop = nullptr;
    g_gfx.Shutdown();
    ShutdownDispatcherQueue();
    if (SUCCEEDED(oleHr)) {
        for (auto& icon : DeckOrder::icons)
            icon = DeckOrder::LinkIcon{};
        OleUninitialize();
    }
    return 0;
}

BOOL WhTool_ModInit() {
    LoadSettings();
    g_quitting = false;
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_uiThreadId);
    return g_uiThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    if (g_bar.hwnd) {
        PostMessageW(g_bar.hwnd, kWmAppSettings, 0, 0);
    }
}

void WhTool_ModUninit() {
    g_quitting = true;
    if (g_bar.hwnd && PostMessageW(g_bar.hwnd, kWmAppQuit, 0, 0)) {
    } else if (g_uiThreadId) {
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

bool g_isExplorerProcess = false;
bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

bool IsCurrentProcessExplorer() {
    WCHAR path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (n == 0 || n >= ARRAYSIZE(path)) {
        return false;
    }
    const wchar_t* fn = PathFindFileNameW(path);
    return fn && _wcsicmp(fn, L"explorer.exe") == 0;
}

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    if (IsCurrentProcessExplorer()) {
        g_isExplorerProcess = true;
        return ExplorerTrayHost::Init();
    }

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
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
        if (wcscmp(argv[i], L"-service") == 0 || wcscmp(argv[i], L"-service-start") == 0 ||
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
        g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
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

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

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
    if (g_isExplorerProcess || !g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
        LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isExplorerProcess) {
        bool wantTray = Wh_GetIntSetting(L"finderBarShowTray") != 0;
        if (wantTray && !ExplorerTrayHost::IsRunning()) {
            ExplorerTrayHost::Init();
        } else if (!wantTray && ExplorerTrayHost::IsRunning()) {
            ExplorerTrayHost::Uninit();
        }
        return;
    }
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorerProcess) {
        ExplorerTrayHost::Uninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
