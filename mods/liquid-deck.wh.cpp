// ==WindhawkMod==
// @id              liquid-deck
// @name            Liquid Deck
// @description     A Windows 11 top bar and glass control panel with media controls, per-app volume, brightness and a calculator.
// @version         1.11.0
// @author          lightshock
// @github          https://github.com/yellowsz13
// @donateUrl       https://ko-fi.com/lightshock
// @license         GPL-3.0
// @include         windhawk.exe
// @include         explorer.exe
// @architecture    x86
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -lshell32 -lshlwapi -lpropsys -ldwmapi -ld2d1 -ld3d11 -ldxgi -ldwrite -lwindowscodecs -lgdi32 -luser32 -lversion -lshcore -lcomctl32 -lcomdlg32 -lpowrprof -lwlanapi -ldxva2 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Deck

Open the control panel from the top bar to adjust sound, scrub through a
track or change brightness without leaving the current app. The grid button
switches between Liquid Deck and Classic. The opposing arrows switch between
live refraction and blur. These quick switches last until settings reload.

## Getting started

Disable the original menu bar and earlier Control Bar builds before enabling
Liquid Deck. They occupy the same screen edge. The bar runs in a dedicated
Windhawk process. Explorer supplies notification area icons when enabled.

- Drag the music column to seek. Enable brightness to replace this column
  with a brightness slider. The media card still supports seeking when the
  player provides a timeline. Brightness requires a compatible DDC/CI monitor.
- Open the mixer from the media card. Click an app icon to mute it. Reset
  sets app volumes to 100% and preserves mute states and master volume.
- The camera opens Snipping Tool. Live glass uses local screen capture and
  temporarily excludes the panel from capture to avoid visual feedback.
  For reliable screenshots, select the always visible option. It samples
  the background once when the panel opens.
- The theme shortcut changes the Windows theme. The shade covers the
  monitor hosting the panel. Press Escape to go back or dismiss the panel.

## Project and credits

Liquid Deck is a modified version of **macOS 26 Tahoe Menu Bar** by
[Badalemo](https://github.com/Badalemo). The original menu bar was both
the starting code and the inspiration for this project.

[lightshock](https://github.com/yellowsz13) developed this edition around
a shared control grid, glass renderer and input layout. The mixer, calculator
and media controls share one popup so they can switch views without losing
the panel position or capturing one another.

If you enjoy Liquid Deck, you can [support my work on Ko-fi](https://ko-fi.com/lightshock). :)

## License and upstream credits
Licensed under **GPL-3.0**:
- The DXGI Desktop Duplication Liquid Glass refraction engine, PaintCode squircle geometry, blur interop, and `.icns` reader are adapted from **MacOS Style Dock** by **Zach Vaughn** (`GPL-3.0`).
- The dual-process `explorer.exe` tray-mirroring architecture is adapted from **Mac OS 27 Finder Bar** by **Thiago Silva** (`GPL-3.0`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- panelMaterial: liquid
  $name: "Panel effect"
  $options:
  - liquid: "Live Liquid Glass"
  - blur: "Blur with contrast"
  $description: "Use the opposing arrows to switch effects while the panel is open."
- printMode: auto
  $name: "Liquid Glass screenshots"
  $options:
  - auto: "Live with automatic pause for snipping"
  - always: "Always visible in screenshots (sample the background on open)"
- liquidBlur: 0
  $name: "Blur inside Liquid Glass (0 to 16 DIP)"
- liquidBlack: 12
  $name: "Black overlay opacity in Liquid Glass (0 to 85%)"
  $description: "Set to zero to remove extra darkening."

- glassRefraction: lens
  $name: "Refraction shape"
  $options:
  - lens: "Lens"
  - reflection: "Reflection"
  - stretch: "Stretch"
- glassEdgeDepth: 45
  $name: "Glass edge depth (0 to 100)"
- glassEdgeStrength: 45
  $name: "Refraction intensity (0 to 100)"
- tileFps: 30
  $name: "Glass frame rate limit (5 to 60 FPS)"
- liveCapture: auto
  $name: "Glass capture method"
  $description: "Try GDI if refraction stops tracking the background."
  $options:
  - auto: "Automatic"
  - compat: "Compatibility mode (GDI)"
- blurRadius: 16
  $name: "Blur radius (0 to 40 DIP)"
  $description: "Additional blur over the Windows backdrop."
- blurContrast: 32
  $name: "Blur contrast (-100 to 100)"
  $description: "Zero preserves the original contrast."
- blurSaturation: 145
  $name: "Blur saturation (0 to 200%)"
  $description: "100 preserves the original colors."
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
- showBrightness: false
  $name: "Show brightness control"
  $description: "Replaces the music column in Liquid Deck and adds a slider in Classic. Requires DDC/CI."
- dimScreen: true
  $name: "Dim the screen behind the panel"
  $description: "Applies to the panel monitor in both layouts."
- dimOpacity: 60
  $name: "Screen dimming (0 to 85%)"
- centerAnimations: true
  $name: "Animate the panel, controls and taps"
- animationMs: 280
  $name: "Opening duration (150 to 550 ms)"
  $description: "Closing is faster than opening."
- panelStyle: vertical
  $name: "Panel layout"
  $options:
  - classic: "Classic"
  - vertical: "Liquid Deck"
- sliderPosition: center
  $name: "Vertical control position"
  $options:
  - center: "Center"
  - bottom: "Bottom row of shortcuts"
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
- musicPlace: wideBottom
  $name: "Classic player position"
  $options:
  - wideBottom: "Horizontal card at the bottom with large artwork"
  - corner: "Rounded square in the corner"
  - side: "Floating on the left"
  - top: "Above controls"
  - bottom: "Below controls"
- controlShape: pill
  $name: "Control shape"
  $options:
  - pill: "Pills and round shortcuts"
  - rounded: "Custom corner radius"
  - square: "Soft squares"
- musicWidth: 286
  $name: "Floating player width (DIP)"
- mediaRadius: 26
  $name: "Player corner radius (DIP)"
- panelX: 0
  $name: "Horizontal panel offset (DIP)"
- panelY: 6
  $name: "Gap between bar and panel (DIP)"
- iconSize: 17
  $name: "Icon size (DIP)"
- sliderHeight: 9
  $name: "Slider thickness (DIP)"
- statusGap: 4
  $name: "Status icon spacing (DIP)"
- statusInset: 80
  $name: "Right icon inset (DIP)"
  $description: "Moves right-aligned icons toward the center."
- tileRadius: 20
  $name: "Custom radius (4 to 40 DIP)"
- panelWidth: 360
  $name: "Panel width (DIP)"
- mediaHeight: 124
  $name: "Horizontal player height (96 to 200 DIP)"
- tileGap: 8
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

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windhawk_utils.h>

#include <windows.h>
#include <appmodel.h>
#include <commctrl.h>
#include <commdlg.h>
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
#include <unordered_set>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#if __has_include(<winrt/Windows.Media.Control.h>) && __has_include(<winrt/Windows.Storage.Streams.h>)
#define ISLANDS_MEDIA
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Media.Control.h>
#endif
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>

namespace wuc = winrt::Windows::UI::Composition;
namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;

constexpr DWORD kDwmUseHostBackdropBrush = 17;
constexpr DWORD kWdaExcludeFromCapture = 0x00000011;
constexpr UINT kSwitchCenter=WM_APP+108;
constexpr UINT kWmAppSettings = WM_APP + 101;
constexpr UINT kWmAppQuit = WM_APP + 102;
constexpr UINT kWmAppAppBar = WM_APP + 103;
constexpr UINT kWmAppDeferredAction = WM_APP + 105;
constexpr UINT kWmTrackChanged = WM_APP + 107;
constexpr UINT kWmAppGlassFrame = WM_APP + 106;

constexpr UINT_PTR kTimerFullscreenCheck = 4;
constexpr UINT_PTR kTimerGlassMaintenance = 5;
constexpr UINT_PTR kTimerFinderBarStatus = 6;
constexpr UINT_PTR kTimerGdiGlass = 7;

constexpr int kHotkeyFreezeGlass = 1;

// Local WinRT Composition interop interfaces to avoid ABI header clashes.
struct ICompositorDesktopInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND window,
                                                        BOOL isTopmost,
                                                        void** target) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD threadId) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ICompositorDesktopInteropLocal>{
        0x29E691FA,
        0x4567,
        0x4DCA,
        {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};

struct ICompositorInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateCompositionSurfaceForHandle(
        HANDLE swapChain,
        void** result) = 0;
    virtual HRESULT __stdcall CreateCompositionSurfaceForSwapChain(
        ::IUnknown* swapChain,
        void** result) = 0;
    virtual HRESULT __stdcall CreateGraphicsDevice(::IUnknown* renderingDevice,
                                                   void** result) = 0;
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
inline constexpr winrt::guid
    winrt::impl::guid_v<ICompositionGraphicsDeviceInteropLocal>{
        0xA116FF71,
        0xF8BF,
        0x4C8A,
        {0x9C, 0x98, 0x70, 0x77, 0x9A, 0x32, 0xA9, 0xC8}};

struct ICompositionDrawingSurfaceInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall BeginDraw(const RECT* updateRect,
                                        REFIID iid,
                                        void** updateObject,
                                        POINT* updateOffset) = 0;
    virtual HRESULT __stdcall EndDraw() = 0;
    virtual HRESULT __stdcall Resize(SIZE sizePixels) = 0;
    virtual HRESULT __stdcall Scroll(const RECT* scrollRect,
                                     const RECT* clipRect,
                                     int offsetX,
                                     int offsetY) = 0;
    virtual HRESULT __stdcall ResumeDraw() = 0;
    virtual HRESULT __stdcall SuspendDraw() = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ICompositionDrawingSurfaceInteropLocal>{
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
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name, UINT* index, DOCK_EFFECT_PROPERTY_MAPPING* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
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
    virtual HRESULT __stdcall TryGetGeometryUsingFactory(
        ID2D1Factory* factory,
        ID2D1Geometry** value) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<IGeometrySource2DInteropLocal>{
        0x0657AF73,
        0x53FD,
        0x47CF,
        {0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3}};

struct GlassPath
    : winrt::implements<GlassPath,
                        winrt::Windows::Graphics::IGeometrySource2D,
                        IGeometrySource2DInteropLocal> {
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
    HRESULT __stdcall TryGetGeometryUsingFactory(
        ID2D1Factory*,
        ID2D1Geometry** value) noexcept override {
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
enum class ControlShape { Rounded, Pill, Square };

struct PanelLayout {
    float scale = 1, width = 0, height = 0;
    float bodyLeft = 0;
    D2D1_RECT_F music{}, buttons[3]{};
    D2D1_RECT_F actions[6]{}, sliders[2]{}, quick[5]{}, mixer{-1,-1,-1,-1};
    // Airplane, night light, mute, battery saver, layout switch.
    D2D1_RECT_F extra[5]{};
    bool floating = false, corner = false, vertical = false, wide = false;
};

struct DockSettings {
    MusicPlace musicPlace = MusicPlace::Corner;
    ControlShape controlShape = ControlShape::Pill;
    int musicWidth = 286;
    int mediaRadius = 26;
    int panelX = 0;
    int panelY = 6;
    int iconSize = 17;
    int sliderHeight = 9;
    int statusGap = 4;

    bool segmented = true, horizontalMedia = true;
    bool centerBar = false, hideLeftMenus = false;
    bool dimScreen=true, centerAnimations=true;
    int dimOpacity=60, animationMs=280;
    bool showBrightness = false, verticalPanel = true;
    bool printable = false;
    int sliderPosition=0, sliderWidth=100, liquidBlur=0, liquidBlack=12;
    int controlDarkness = 5;
    int verticalCell = 68;
    int volumeButton = 0;  // 0 = mixer, 1 = SndVol, 2 = menu
    int iconSaturation = 220;
    bool compatCapture = false;
    int statusInset = 80;
    TopBackground topBackground = TopBackground::Fade;
    int topShade = 35;
    bool pureBlur = false, embeddedMixer = true;
    int blurRadius = 16, blurContrast = 32, blurSaturation = 145;
    int tileRadius = 20;
    int panelWidth = 360;
    int mediaHeight = 124;
    int tileGap = 8;
    int tileFps = 20;

    AppearanceMode appearance = AppearanceMode::Auto;
    GlassRefraction glassRefraction = GlassRefraction::Lens;
    int glassEdgeDepth = 45;
    int glassEdgeStrength = 45;
    bool enableFinderBar = true;
    int finderBarHeight = 28;
    std::wstring finderBarDesktopName = L"File Explorer";
    bool finderBarReserveSpace = true;
    bool finderBarShowSeconds = false;
    bool finderBarShow24h = false;
    bool finderBarShowBatteryPct = true;
    bool finderBarShowTray = true;
    std::wstring fontFamily;
};

struct DockWindowState {
    HWND hwnd = nullptr;
    wuc::CompositionBackdropBrush hostBackdrop{nullptr};
    HMONITOR monitor = nullptr;
    RECT monitorRect{};
    float scale = 1.0f;
    bool darkMode = true;
    bool modalActive = false;
    bool hasHostBackdrop = true;
    bool fullscreenHidden = false;
    UINT taskbarCreatedMsg = 0;
};

PanelLayout ArrangeControls(float dpi, float maxWidth, float maxHeight,
                            const DockSettings& settings) {
    PanelLayout out;
    if (settings.verticalPanel) {
        // Deck 4 x 6 grid. sliders[0] is seek or brightness, [1] volume.
        const float c = float(settings.verticalCell);
        const float g = std::max(12.f, float(settings.tileGap));
        constexpr float edge = 10.f;
        const float width = 4*c + 3*g + 2*edge;
        const float height = 6*c + 5*g + 2*edge;
        const float s = std::min({dpi, maxWidth / width, maxHeight / height});
        out.vertical = true;
        out.scale = s;
        out.width = std::ceil(width * s);
        out.height = std::ceil(height * s);
        auto cell = [=](int col, int row, int cols, int rows) {
            float x = edge + col*(c+g), y = edge + row*(c+g);
            return D2D1_RECT_F{x*s, y*s, (x + cols*c + (cols-1)*g)*s,
                               (y + rows*c + (rows-1)*g)*s};
        };
        out.quick[4] = cell(1,0,1,1);
        out.actions[5] = cell(0,0,1,1);       // Focus
        out.music = cell(2,0,2,2);
        out.actions[0] = cell(0,1,1,1);       // Wi-Fi
        out.actions[1] = cell(1,1,1,1);       // network
        // Reserve the two columns first, then pack shortcuts into the remaining cells.
        const int col=settings.sliderPosition==2 ? 2 : 1;
        const int row=settings.sliderPosition==1 ? 4 : 2;
        for(int i=0;i<2;++i) {
            auto r=cell(col+i,row,1,2);
            float inset=(r.right-r.left)*(100-settings.sliderWidth)*.005f;
            r.left+=inset;
            r.right-=inset;
            out.sliders[i]=r;
        }
        D2D1_RECT_F* slots[]={&out.extra[0],&out.actions[2],&out.extra[1],&out.extra[2],
            &out.quick[1],&out.extra[3],&out.actions[3],&out.extra[4],
            &out.quick[0],&out.actions[4],&out.quick[2],&out.quick[3]};
        int n=0;
        for(int y=2;y<6;++y) for(int x=0;x<4;++x) {
            if(y>=row && y<row+2 && x>=col && x<col+2) continue;
            *slots[n++]=cell(x,y,1,1);
        }
        const float keyW = (out.music.right - out.music.left - 12*s) / 3;
        for (int i = 0; i < 3; ++i) {
            float x = out.music.left + 6*s + keyW*i;
            out.buttons[i] = {x, out.music.bottom - 36*s, x + keyW,
                              out.music.bottom - 4*s};
        }
        return out;
    }
    float gap = float(settings.tileGap);
    float body = float(settings.panelWidth);
    float player = float(settings.musicWidth);
    float media = settings.horizontalMedia ? float(settings.mediaHeight) : 46.f;
    constexpr float pad = 10.f;
    const int sliderCount = settings.showBrightness ? 2 : 1;
    float controls = 3 * 48.f + sliderCount * 58.f + 48.f + (3 + sliderCount) * gap;
    out.floating = settings.horizontalMedia && settings.segmented &&
                   settings.musicPlace == MusicPlace::Left &&
                   (player + gap + body) * dpi <= maxWidth;
    out.corner = settings.horizontalMedia && settings.musicPlace == MusicPlace::Corner;
    float square = std::clamp((body-2*pad-gap)*.5f,136.f,192.f);
    float stack = std::max(square,3*40.f+2*gap);
    if (out.corner) controls = stack + 48 + sliderCount * 58.f + 48 +
                               (2 + sliderCount) * gap;
    float left = out.floating ? player + gap : 0.f;
    float width = body + left;
    float height = 2 * pad + controls + (out.floating || out.corner ? 0 : media + gap);
    float s = std::min({dpi, maxWidth / width, maxHeight / height});
    out.scale = s;
    out.width = std::ceil(width * s);
    out.height = std::ceil(height * s);
    out.bodyLeft = left * s;
    auto box = [s](float x, float y, float w, float h) {
        return D2D1_RECT_F{x*s, y*s, (x+w)*s, (y+h)*s};
    };
    float x = left + pad;
    float inner = body - 2 * pad;
    out.wide = settings.horizontalMedia && settings.musicPlace == MusicPlace::Horizontal;
    bool below = settings.musicPlace == MusicPlace::Bottom || out.wide;
    float y = pad + (below || out.floating ? 0.f : media + gap);
    float mediaY = pad + (below ? controls + gap : 0.f);
    out.music = out.floating ? box(pad, pad, player - pad, media)
                             : box(x, mediaY, inner, media);
    if (out.corner) out.music = box(x+inner-square,pad,square,square);
    float keyGap = settings.horizontalMedia ? 0.f : gap*s;
    float step = (out.music.right - out.music.left - 2*keyGap) / 3;
    float keyH = (settings.horizontalMedia ? 36.f : media) * s;
    float keyLift = settings.horizontalMedia ? 4*s : 0.f;
    for (int i = 0; i < 3; ++i) {
        float start = out.music.left + (step+keyGap) * i;
        out.buttons[i] = {start, out.music.bottom - keyH,
                          start + step, out.music.bottom - keyLift};
    }
    if (out.wide) {
        const float art = std::min(media-20.f, inner*.39f);
        const float x0 = x + 20 + art;
        const float dx = (inner-32-art)/3;
        const float top = mediaY+37, bottom = mediaY+media-29;
        const float center = (top+bottom)*.5f;
        const float halfHeight = std::min(20.f,(bottom-top)*.5f);
        for (int i=0;i<3;++i) out.buttons[i] = box(x0+i*dx,center-halfHeight,dx,2*halfHeight);
    }
    float half = (inner - gap) * .5f;
    if (out.corner) {
        float row = (stack-2*gap)/3;
        for (int i=0; i<3; ++i)
            out.actions[i] = box(x,pad+i*(row+gap),inner-square-gap,row);
        float third=(inner-2*gap)/3;
        y=pad+stack+gap;
        for (int i=0; i<3; ++i)
            out.actions[i+3]=box(x+i*(third+gap),y,third,48);
        y+=48+gap;
    } else for (int i = 0; i < 3; ++i) {
        out.actions[i] = box(x, y, half, 48);
        out.actions[i + 3] = box(x + half + gap, y, half, 48);
        y += 48 + gap;
    }
    for (int i = 0; i < 2; ++i) {
        if (i == 0 && !settings.showBrightness) {
            out.sliders[i] = {-1, -1, -1, -1};
            continue;
        }
        out.sliders[i] = box(x, y, inner, 58);
        y += 58 + gap;
    }
    gap=std::min(gap,inner/22.f);
    float quickWidth = (inner - 5*gap) / 6;
    for (int i=0;i<6;++i) {
        float size = settings.controlShape == ControlShape::Pill ? std::min(48.f,quickWidth) : quickWidth;
        float height = settings.controlShape == ControlShape::Pill ? size : 48.f;
        auto& slot=i==5 ? out.extra[4] : out.quick[i];
        slot = box(x+(quickWidth+gap)*i+(quickWidth-size)*.5f,
                           y+(48-height)*.5f,size,height);
    }
    return out;
}

POINT PanelPosition(const RECT& screen, int rightEdge, float barHeight,
                    float dpi, const PanelLayout& layout, const DockSettings& settings) {
    int xmin = int(screen.left) + 8;
    int ymin = int(std::ceil(screen.top + barHeight)) + 2;
    int xmax = std::max(xmin, int(screen.right - layout.width) - 8);
    int ymax = std::max(ymin, int(screen.bottom - layout.height) - 8);
    int x = settings.centerBar
                ? int((screen.left + screen.right - int(layout.width)) / 2)
                : rightEdge - int(layout.width);
    x += int(std::lround(settings.panelX * dpi));
    int y = ymin + int(std::lround(settings.panelY * dpi));
    return {std::clamp(x, xmin, xmax), std::clamp(y, ymin, ymax)};
}

DockSettings g_settings;
// The vertical panel never draws a blurred backdrop, only glass controls.
inline bool PanelGlassOnly() {
    return g_settings.segmented || g_settings.verticalPanel;
}
enum class Ico { Moon, Wifi, Bars, Airplane, Bluetooth, Bell, Lock, Battery, Sun, Appearance, Mirror, Camera, Mixer, Activity, Gear, Prev, Next, Play, Pause, Speaker0, Speaker1, Speaker2, Speaker3, SpeakerOff, Note, AirPlay, Reverse };

// Generated vector icons on a 24x24 grid: type, width or radius, point count,
// points. Types: 0 polygon, 1 line, 2 circle. -1 ends an icon.
constexpr float kIcoMoon[] = {
    0, 0, 66, 19.89, 15.14, 19.56, 16.03, 19.14, 16.88, 18.62, 17.67, 18.02,
    18.41, 17.35, 19.07, 16.61, 19.67, 15.81, 20.17, 14.96, 20.59, 14.07,
    20.92, 13.15, 21.14, 12.21, 21.27, 11.26, 21.3, 10.32, 21.22, 9.39,
    21.04, 8.48, 20.77, 7.61, 20.39, 6.78, 19.93, 6.01, 19.38, 5.3, 18.75,
    4.67, 18.04, 4.11, 17.28, 3.64, 16.45, 3.26, 15.59, 2.97, 14.68, 2.79,
    13.75, 2.71, 12.81, 2.72, 11.86, 2.84, 10.92, 3.06, 10, 3.38, 9.11, 3.79,
    8.25, 4.29, 7.45, 4.88, 6.7, 5.54, 6.02, 6.27, 5.42, 7.06, 4.9, 7.91,
    4.47, 8.79, 4.13, 9.71, 3.88, 10.65, 3.74, 10.65, 3.74, 10.2, 4.44, 9.83,
    5.18, 9.54, 5.96, 9.34, 6.76, 9.23, 7.58, 9.2, 8.41, 9.27, 9.23, 9.43,
    10.05, 9.67, 10.84, 10, 11.6, 10.41, 12.32, 10.9, 12.99, 11.45, 13.6,
    12.07, 14.15, 12.75, 14.63, 13.47, 15.03, 14.24, 15.35, 15.03, 15.59,
    15.85, 15.74, 16.67, 15.8, 17.5, 15.77, 18.32, 15.65, 19.12, 15.44,
    19.89, 15.14, -1};
constexpr float kIcoWifi[] = {
    0, 0, 42, 2.81, 9.81, 3.56, 9.11, 4.36, 8.48, 5.21, 7.92, 6.1, 7.42,
    7.03, 6.99, 7.98, 6.64, 8.97, 6.36, 9.97, 6.16, 10.98, 6.04, 12, 6,
    13.02, 6.04, 14.03, 6.16, 15.03, 6.36, 16.02, 6.64, 16.97, 6.99, 17.9,
    7.42, 18.79, 7.92, 19.64, 8.48, 20.44, 9.11, 21.19, 9.81, 18.79, 12.21,
    18.23, 11.7, 17.64, 11.23, 17.02, 10.81, 16.36, 10.45, 15.67, 10.13,
    14.97, 9.87, 14.24, 9.67, 13.5, 9.52, 12.75, 9.43, 12, 9.4, 11.25, 9.43,
    10.5, 9.52, 9.76, 9.67, 9.03, 9.87, 8.33, 10.13, 7.64, 10.45, 6.98,
    10.81, 6.36, 11.23, 5.77, 11.7, 5.21, 12.21, 0, 0, 42, 6.34, 13.34, 6.8,
    12.92, 7.3, 12.53, 7.82, 12.18, 8.37, 11.87, 8.94, 11.61, 9.53, 11.39,
    10.13, 11.22, 10.75, 11.1, 11.37, 11.02, 12, 11, 12.63, 11.02, 13.25,
    11.1, 13.87, 11.22, 14.47, 11.39, 15.06, 11.61, 15.63, 11.87, 16.18,
    12.18, 16.7, 12.53, 17.2, 12.92, 17.66, 13.34, 15.46, 15.54, 15.18,
    15.27, 14.88, 15.04, 14.56, 14.82, 14.22, 14.63, 13.88, 14.47, 13.51,
    14.34, 13.14, 14.24, 12.77, 14.16, 12.38, 14.12, 12, 14.1, 11.62, 14.12,
    11.23, 14.16, 10.86, 14.24, 10.49, 14.34, 10.12, 14.47, 9.78, 14.63,
    9.44, 14.82, 9.12, 15.04, 8.82, 15.27, 8.54, 15.54, 0, 0, 22, 12, 19.6,
    9.6, 16.6, 9.79, 16.41, 10, 16.25, 10.22, 16.1, 10.46, 15.97, 10.7,
    15.86, 10.95, 15.77, 11.21, 15.69, 11.47, 15.64, 11.73, 15.61, 12, 15.6,
    12.27, 15.61, 12.53, 15.64, 12.79, 15.69, 13.05, 15.77, 13.3, 15.86,
    13.54, 15.97, 13.78, 16.1, 14, 16.25, 14.21, 16.41, 14.4, 16.6, -1};
constexpr float kIcoBars[] = {
    0, 0, 24, 5.4, 15, 5.71, 15.05, 5.99, 15.19, 6.21, 15.41, 6.35, 15.69,
    6.4, 16, 6.4, 19, 6.35, 19.31, 6.21, 19.59, 5.99, 19.81, 5.71, 19.95,
    5.4, 20, 4, 20, 3.69, 19.95, 3.41, 19.81, 3.19, 19.59, 3.05, 19.31, 3,
    19, 3, 16, 3.05, 15.69, 3.19, 15.41, 3.41, 15.19, 3.69, 15.05, 4, 15, 0,
    0, 24, 10.4, 12, 10.71, 12.05, 10.99, 12.19, 11.21, 12.41, 11.35, 12.69,
    11.4, 13, 11.4, 19, 11.35, 19.31, 11.21, 19.59, 10.99, 19.81, 10.71,
    19.95, 10.4, 20, 9, 20, 8.69, 19.95, 8.41, 19.81, 8.19, 19.59, 8.05,
    19.31, 8, 19, 8, 13, 8.05, 12.69, 8.19, 12.41, 8.41, 12.19, 8.69, 12.05,
    9, 12, 0, 0, 24, 15.4, 8.5, 15.71, 8.55, 15.99, 8.69, 16.21, 8.91, 16.35,
    9.19, 16.4, 9.5, 16.4, 19, 16.35, 19.31, 16.21, 19.59, 15.99, 19.81,
    15.71, 19.95, 15.4, 20, 14, 20, 13.69, 19.95, 13.41, 19.81, 13.19, 19.59,
    13.05, 19.31, 13, 19, 13, 9.5, 13.05, 9.19, 13.19, 8.91, 13.41, 8.69,
    13.69, 8.55, 14, 8.5, 0, 0, 24, 20.4, 4.5, 20.71, 4.55, 20.99, 4.69,
    21.21, 4.91, 21.35, 5.19, 21.4, 5.5, 21.4, 19, 21.35, 19.31, 21.21,
    19.59, 20.99, 19.81, 20.71, 19.95, 20.4, 20, 19, 20, 18.69, 19.95, 18.41,
    19.81, 18.19, 19.59, 18.05, 19.31, 18, 19, 18, 5.5, 18.05, 5.19, 18.19,
    4.91, 18.41, 4.69, 18.69, 4.55, 19, 4.5, -1};
constexpr float kIcoAirplane[] = {
    0, 0, 20, 22, 12, 21.2, 10.9, 19.6, 10.4, 14.8, 10.4, 10.4, 2.6, 8.4,
    2.6, 10.6, 10.4, 6.2, 10.5, 4.4, 8.2, 2.8, 8.2, 4, 12, 2.8, 15.8, 4.4,
    15.8, 6.2, 13.5, 10.6, 13.6, 8.4, 21.4, 10.4, 21.4, 14.8, 13.6, 19.6,
    13.6, 21.2, 13.1, -1};
constexpr float kIcoBluetooth[] = {
    1, 2, 6, 6.5, 7.5, 17, 16.5, 12, 21, 12, 3, 17, 7.5, 6.5, 16.5, -1};
constexpr float kIcoBell[] = {
    0, 0, 26, 4.5, 17.5, 6.3, 15, 6.3, 10, 6.3, 10, 6.37, 9.11, 6.58, 8.24,
    6.92, 7.41, 7.39, 6.65, 7.97, 5.97, 8.65, 5.39, 9.41, 4.92, 10.24, 4.58,
    11.11, 4.37, 12, 4.3, 12.89, 4.37, 13.76, 4.58, 14.59, 4.92, 15.35, 5.39,
    16.03, 5.97, 16.61, 6.65, 17.08, 7.41, 17.42, 8.24, 17.63, 9.11, 17.7,
    10, 17.7, 15, 19.5, 17.5, 0, 0, 21, 14.4, 19, 14.37, 19.38, 14.28, 19.74,
    14.14, 20.09, 13.94, 20.41, 13.7, 20.7, 13.41, 20.94, 13.09, 21.14,
    12.74, 21.28, 12.38, 21.37, 12, 21.4, 11.62, 21.37, 11.26, 21.28, 10.91,
    21.14, 10.59, 20.94, 10.3, 20.7, 10.06, 20.41, 9.86, 20.09, 9.72, 19.74,
    9.63, 19.38, 9.6, 19, 1, 2, 2, 12, 2.6, 12, 4.4, 1, 2.2, 2, 3.5, 3.5,
    20.5, 20.5, -1};
constexpr float kIcoLock[] = {
    0, 0, 24, 16.4, 10.5, 17.2, 10.63, 17.93, 11, 18.5, 11.57, 18.87, 12.3,
    19, 13.1, 19, 18.4, 18.87, 19.2, 18.5, 19.93, 17.93, 20.5, 17.2, 20.87,
    16.4, 21, 7.6, 21, 6.8, 20.87, 6.07, 20.5, 5.5, 19.93, 5.13, 19.2, 5,
    18.4, 5, 13.1, 5.13, 12.3, 5.5, 11.57, 6.07, 11, 6.8, 10.63, 7.6, 10.5,
    1, 2.2, 24, 8, 11, 8, 7.5, 8, 7.5, 8.05, 6.87, 8.2, 6.26, 8.44, 5.68,
    8.76, 5.15, 9.17, 4.67, 9.65, 4.26, 10.18, 3.94, 10.76, 3.7, 11.37, 3.55,
    12, 3.5, 12.63, 3.55, 13.24, 3.7, 13.82, 3.94, 14.35, 4.26, 14.83, 4.67,
    15.24, 5.15, 15.56, 5.68, 15.8, 6.26, 15.95, 6.87, 16, 7.5, 16, 11, -1};
constexpr float kIcoBattery[] = {
    1, 1.6, 25, 16.5, 7, 17.43, 7.15, 18.26, 7.57, 18.93, 8.24, 19.35, 9.07,
    19.5, 10, 19.5, 14, 19.35, 14.93, 18.93, 15.76, 18.26, 16.43, 17.43,
    16.85, 16.5, 17, 5, 17, 4.07, 16.85, 3.24, 16.43, 2.57, 15.76, 2.15,
    14.93, 2, 14, 2, 10, 2.15, 9.07, 2.57, 8.24, 3.24, 7.57, 4.07, 7.15, 5,
    7, 16.5, 7, 0, 0, 24, 9.8, 9, 10.17, 9.06, 10.51, 9.23, 10.77, 9.49,
    10.94, 9.83, 11, 10.2, 11, 13.8, 10.94, 14.17, 10.77, 14.51, 10.51,
    14.77, 10.17, 14.94, 9.8, 15, 5.2, 15, 4.83, 14.94, 4.49, 14.77, 4.23,
    14.51, 4.06, 14.17, 4, 13.8, 4, 10.2, 4.06, 9.83, 4.23, 9.49, 4.49, 9.23,
    4.83, 9.06, 5.2, 9, 1, 2, 2, 22, 10.6, 22, 13.4, -1};
constexpr float kIcoSun[] = {
    2, 4.6, 1, 12, 12, 1, 2, 2, 19.2, 12, 21.6, 12, 1, 2, 2, 17.09, 17.09,
    18.79, 18.79, 1, 2, 2, 12, 19.2, 12, 21.6, 1, 2, 2, 6.91, 17.09, 5.21,
    18.79, 1, 2, 2, 4.8, 12, 2.4, 12, 1, 2, 2, 6.91, 6.91, 5.21, 5.21, 1, 2,
    2, 12, 4.8, 12, 2.4, 1, 2, 2, 17.09, 6.91, 18.79, 5.21, -1};
constexpr float kIcoAppearance[] = {
    1, 1.8, 42, 20.8, 12, 20.69, 13.38, 20.37, 14.72, 19.84, 16, 19.12,
    17.17, 18.22, 18.22, 17.17, 19.12, 16, 19.84, 14.72, 20.37, 13.38, 20.69,
    12, 20.8, 10.62, 20.69, 9.28, 20.37, 8, 19.84, 6.83, 19.12, 5.78, 18.22,
    4.88, 17.17, 4.16, 16, 3.63, 14.72, 3.31, 13.38, 3.2, 12, 3.31, 10.62,
    3.63, 9.28, 4.16, 8, 4.88, 6.83, 5.78, 5.78, 6.83, 4.88, 8, 4.16, 9.28,
    3.63, 10.62, 3.31, 12, 3.2, 13.38, 3.31, 14.72, 3.63, 16, 4.16, 17.17,
    4.88, 18.22, 5.78, 19.12, 6.83, 19.84, 8, 20.37, 9.28, 20.69, 10.62,
    20.8, 12, 20.8, 12, 0, 0, 21, 12, 18, 11.06, 17.93, 10.15, 17.71, 9.28,
    17.35, 8.47, 16.85, 7.76, 16.24, 7.15, 15.53, 6.65, 14.72, 6.29, 13.85,
    6.07, 12.94, 6, 12, 6.07, 11.06, 6.29, 10.15, 6.65, 9.28, 7.15, 8.47,
    7.76, 7.76, 8.47, 7.15, 9.28, 6.65, 10.15, 6.29, 11.06, 6.07, 12, 6, -1};
constexpr float kIcoMirror[] = {
    1, 1.8, 8, 8, 15.5, 5, 15.5, 3.5, 14, 3.5, 5, 5, 3.5, 15, 3.5, 16.5, 5,
    16.5, 7.5, 1, 1.8, 25, 18.6, 8.5, 19.34, 8.62, 20.01, 8.96, 20.54, 9.49,
    20.88, 10.16, 21, 10.9, 21, 18.1, 20.88, 18.84, 20.54, 19.51, 20.01,
    20.04, 19.34, 20.38, 18.6, 20.5, 10.4, 20.5, 9.66, 20.38, 8.99, 20.04,
    8.46, 19.51, 8.12, 18.84, 8, 18.1, 8, 10.9, 8.12, 10.16, 8.46, 9.49,
    8.99, 8.96, 9.66, 8.62, 10.4, 8.5, 18.6, 8.5, -1};
constexpr float kIcoCamera[] = {
    1, 1.8, 13, 3, 8, 4.5, 6.8, 7.5, 6.8, 9, 4.5, 15, 4.5, 16.5, 6.8, 19.5,
    6.8, 21, 8, 21, 18, 19.5, 19.5, 4.5, 19.5, 3, 18, 3, 8, 1, 1.8, 30, 15.6,
    13, 15.51, 13.8, 15.24, 14.56, 14.81, 15.24, 14.24, 15.81, 13.56, 16.24,
    12.8, 16.51, 12, 16.6, 11.2, 16.51, 10.44, 16.24, 9.76, 15.81, 9.19,
    15.24, 8.76, 14.56, 8.49, 13.8, 8.4, 13, 8.49, 12.2, 8.76, 11.44, 9.19,
    10.76, 9.76, 10.19, 10.44, 9.76, 11.2, 9.49, 12, 9.4, 12.8, 9.49, 13.56,
    9.76, 14.24, 10.19, 14.81, 10.76, 15.24, 11.44, 15.51, 12.2, 15.6, 13,
    15.6, 13, -1};
constexpr float kIcoMixer[] = {
    1, 1.8, 2, 3, 6, 21, 6, 1, 1.8, 2, 3, 12, 21, 12, 1, 1.8, 2, 3, 18, 21,
    18, 2, 2.7, 1, 15, 6, 2, 2.7, 1, 8, 12, 2, 2.7, 1, 13, 18, -1};
constexpr float kIcoActivity[] = {
    1, 1.8, 25, 16.5, 3, 17.89, 3.22, 19.15, 3.86, 20.14, 4.85, 20.78, 6.11,
    21, 7.5, 21, 16.5, 20.78, 17.89, 20.14, 19.15, 19.15, 20.14, 17.89,
    20.78, 16.5, 21, 7.5, 21, 6.11, 20.78, 4.85, 20.14, 3.86, 19.15, 3.22,
    17.89, 3, 16.5, 3, 7.5, 3.22, 6.11, 3.86, 4.85, 4.85, 3.86, 6.11, 3.22,
    7.5, 3, 16.5, 3, 1, 1.8, 6, 5.5, 13, 8.5, 13, 10.5, 7.5, 13.5, 16.5,
    15.5, 11, 18.5, 11, -1};
constexpr float kIcoGear[] = {
    1, 2.6, 34, 18, 12, 17.88, 13.17, 17.54, 14.3, 16.99, 15.33, 16.24,
    16.24, 15.33, 16.99, 14.3, 17.54, 13.17, 17.88, 12, 18, 10.83, 17.88,
    9.7, 17.54, 8.67, 16.99, 7.76, 16.24, 7.01, 15.33, 6.46, 14.3, 6.12,
    13.17, 6, 12, 6.12, 10.83, 6.46, 9.7, 7.01, 8.67, 7.76, 7.76, 8.67, 7.01,
    9.7, 6.46, 10.83, 6.12, 12, 6, 13.17, 6.12, 14.3, 6.46, 15.33, 7.01,
    16.24, 7.76, 16.99, 8.67, 17.54, 9.7, 17.88, 10.83, 18, 12, 18, 12, 2,
    1.8, 1, 12, 12, 1, 3, 2, 19, 12, 21.3, 12, 1, 3, 2, 16.95, 16.95, 18.58,
    18.58, 1, 3, 2, 12, 19, 12, 21.3, 1, 3, 2, 7.05, 16.95, 5.42, 18.58, 1,
    3, 2, 5, 12, 2.7, 12, 1, 3, 2, 7.05, 7.05, 5.42, 5.42, 1, 3, 2, 12, 5,
    12, 2.7, 1, 3, 2, 16.95, 7.05, 18.58, 5.42, -1};
constexpr float kIcoPrev[] = {
    0, 0, 3, 2.5, 12, 11.5, 5.5, 11.5, 18.5, 0, 0, 3, 11.5, 12, 20.5, 5.5,
    20.5, 18.5, -1};
constexpr float kIcoNext[] = {
    0, 0, 3, 21.5, 12, 12.5, 5.5, 12.5, 18.5, 0, 0, 3, 12.5, 12, 3.5, 5.5,
    3.5, 18.5, -1};
constexpr float kIcoPlay[] = {
    0, 0, 3, 6.5, 3.5, 20.5, 12, 6.5, 20.5, -1};
constexpr float kIcoPause[] = {
    0, 0, 24, 8.7, 3.5, 9.1, 3.56, 9.46, 3.75, 9.75, 4.04, 9.94, 4.4, 10,
    4.8, 10, 19.2, 9.94, 19.6, 9.75, 19.96, 9.46, 20.25, 9.1, 20.44, 8.7,
    20.5, 6.8, 20.5, 6.4, 20.44, 6.04, 20.25, 5.75, 19.96, 5.56, 19.6, 5.5,
    19.2, 5.5, 4.8, 5.56, 4.4, 5.75, 4.04, 6.04, 3.75, 6.4, 3.56, 6.8, 3.5,
    0, 0, 24, 17.2, 3.5, 17.6, 3.56, 17.96, 3.75, 18.25, 4.04, 18.44, 4.4,
    18.5, 4.8, 18.5, 19.2, 18.44, 19.6, 18.25, 19.96, 17.96, 20.25, 17.6,
    20.44, 17.2, 20.5, 15.3, 20.5, 14.9, 20.44, 14.54, 20.25, 14.25, 19.96,
    14.06, 19.6, 14, 19.2, 14, 4.8, 14.06, 4.4, 14.25, 4.04, 14.54, 3.75,
    14.9, 3.56, 15.3, 3.5, -1};
constexpr float kIcoSpeaker0[] = {
    0, 0, 6, 2.5, 9, 6.5, 9, 12, 4.5, 12, 19.5, 6.5, 15, 2.5, 15, -1};
constexpr float kIcoSpeaker1[] = {
    0, 0, 6, 2.5, 9, 6.5, 9, 12, 4.5, 12, 19.5, 6.5, 15, 2.5, 15, 1, 1.8, 21,
    14.6, 9.66, 14.77, 9.85, 14.92, 10.06, 15.05, 10.28, 15.17, 10.51, 15.27,
    10.75, 15.35, 10.99, 15.42, 11.24, 15.46, 11.49, 15.49, 11.74, 15.5, 12,
    15.49, 12.26, 15.46, 12.51, 15.42, 12.76, 15.35, 13.01, 15.27, 13.25,
    15.17, 13.49, 15.05, 13.72, 14.92, 13.94, 14.77, 14.15, 14.6, 14.34, -1};
constexpr float kIcoSpeaker2[] = {
    0, 0, 6, 2.5, 9, 6.5, 9, 12, 4.5, 12, 19.5, 6.5, 15, 2.5, 15, 1, 1.8, 21,
    14.6, 9.66, 14.77, 9.85, 14.92, 10.06, 15.05, 10.28, 15.17, 10.51, 15.27,
    10.75, 15.35, 10.99, 15.42, 11.24, 15.46, 11.49, 15.49, 11.74, 15.5, 12,
    15.49, 12.26, 15.46, 12.51, 15.42, 12.76, 15.35, 13.01, 15.27, 13.25,
    15.17, 13.49, 15.05, 13.72, 14.92, 13.94, 14.77, 14.15, 14.6, 14.34, 1,
    1.8, 21, 16.83, 7.65, 17.14, 8.02, 17.41, 8.4, 17.66, 8.81, 17.88, 9.23,
    18.07, 9.67, 18.22, 10.12, 18.34, 10.58, 18.43, 11.05, 18.48, 11.52,
    18.5, 12, 18.48, 12.48, 18.43, 12.95, 18.34, 13.42, 18.22, 13.88, 18.07,
    14.33, 17.88, 14.77, 17.66, 15.19, 17.41, 15.6, 17.14, 15.98, 16.83,
    16.35, -1};
constexpr float kIcoSpeaker3[] = {
    0, 0, 6, 2.5, 9, 6.5, 9, 12, 4.5, 12, 19.5, 6.5, 15, 2.5, 15, 1, 1.8, 21,
    14.6, 9.66, 14.77, 9.85, 14.92, 10.06, 15.05, 10.28, 15.17, 10.51, 15.27,
    10.75, 15.35, 10.99, 15.42, 11.24, 15.46, 11.49, 15.49, 11.74, 15.5, 12,
    15.49, 12.26, 15.46, 12.51, 15.42, 12.76, 15.35, 13.01, 15.27, 13.25,
    15.17, 13.49, 15.05, 13.72, 14.92, 13.94, 14.77, 14.15, 14.6, 14.34, 1,
    1.8, 21, 16.83, 7.65, 17.14, 8.02, 17.41, 8.4, 17.66, 8.81, 17.88, 9.23,
    18.07, 9.67, 18.22, 10.12, 18.34, 10.58, 18.43, 11.05, 18.48, 11.52,
    18.5, 12, 18.48, 12.48, 18.43, 12.95, 18.34, 13.42, 18.22, 13.88, 18.07,
    14.33, 17.88, 14.77, 17.66, 15.19, 17.41, 15.6, 17.14, 15.98, 16.83,
    16.35, 1, 1.8, 21, 19.06, 5.64, 19.51, 6.18, 19.91, 6.74, 20.28, 7.34,
    20.6, 7.96, 20.87, 8.6, 21.09, 9.25, 21.27, 9.93, 21.4, 10.61, 21.47,
    11.3, 21.5, 12, 21.47, 12.7, 21.4, 13.39, 21.27, 14.07, 21.09, 14.75,
    20.87, 15.4, 20.6, 16.04, 20.28, 16.66, 19.91, 17.26, 19.51, 17.82,
    19.06, 18.36, -1};
constexpr float kIcoSpeakerOff[] = {
    0, 0, 6, 2.5, 9, 6.5, 9, 12, 4.5, 12, 19.5, 6.5, 15, 2.5, 15, 1, 2, 2,
    15, 9, 21, 15, 1, 2, 2, 21, 9, 15, 15, -1};
constexpr float kIcoNote[] = {
    2, 3, 1, 6.5, 18, 2, 3, 1, 17, 16, 1, 1.8, 4, 8.7, 18, 8.7, 6, 19.2, 3.5,
    19.2, 16, 1, 2.6, 2, 8.7, 7, 19.2, 4.5, -1};
constexpr float kIcoAirPlay[] = {
    0, 0, 3, 12, 14, 18, 21, 6, 21, 1, 1.7, 41, 5.78, 17.22, 5.09, 16.45,
    4.5, 15.6, 4.01, 14.68, 3.63, 13.72, 3.37, 12.72, 3.23, 11.69, 3.21,
    10.65, 3.31, 9.62, 3.53, 8.61, 3.87, 7.63, 4.32, 6.7, 4.88, 5.83, 5.54,
    5.03, 6.28, 4.31, 7.11, 3.68, 8, 3.16, 8.95, 2.74, 9.95, 2.44, 10.97,
    2.26, 12, 2.2, 13.03, 2.26, 14.05, 2.44, 15.05, 2.74, 16, 3.16, 16.89,
    3.68, 17.72, 4.31, 18.46, 5.03, 19.12, 5.83, 19.68, 6.7, 20.13, 7.63,
    20.47, 8.61, 20.69, 9.62, 20.79, 10.65, 20.77, 11.69, 20.63, 12.72,
    20.37, 13.72, 19.99, 14.68, 19.5, 15.6, 18.91, 16.45, 18.22, 17.22, 1,
    1.7, 31, 8.46, 14.54, 7.95, 13.94, 7.54, 13.27, 7.24, 12.55, 7.06, 11.78,
    7, 11, 7.06, 10.22, 7.24, 9.45, 7.54, 8.73, 7.95, 8.06, 8.46, 7.46, 9.06,
    6.95, 9.73, 6.54, 10.45, 6.24, 11.22, 6.06, 12, 6, 12.78, 6.06, 13.55,
    6.24, 14.27, 6.54, 14.94, 6.95, 15.54, 7.46, 16.05, 8.06, 16.46, 8.73,
    16.76, 9.45, 16.94, 10.22, 17, 11, 16.94, 11.78, 16.76, 12.55, 16.46,
    13.27, 16.05, 13.94, 15.54, 14.54, -1};
// Two opposing return arrows, with rounded bends and tips.
constexpr float kIcoReverse[] = {
    1,2.2f,7, 3,11, 3.2f,9.4f, 4,8, 5,7.3f, 6.2f,6.9f, 8,6.8f, 20,6.8f,
    1,2.2f,3, 16,2.8f, 20,6.8f, 16,10.8f,
    1,2.2f,7, 21,13, 20.8f,14.6f, 20,16, 19,16.7f, 17.8f,17.1f, 16,17.2f, 4,17.2f,
    1,2.2f,3, 8,21.2f, 4,17.2f, 8,13.2f, -1};
constexpr const float* kIconData[] = {
    kIcoMoon,
    kIcoWifi,
    kIcoBars,
    kIcoAirplane,
    kIcoBluetooth,
    kIcoBell,
    kIcoLock,
    kIcoBattery,
    kIcoSun,
    kIcoAppearance,
    kIcoMirror,
    kIcoCamera,
    kIcoMixer,
    kIcoActivity,
    kIcoGear,
    kIcoPrev,
    kIcoNext,
    kIcoPlay,
    kIcoPause,
    kIcoSpeaker0,
    kIcoSpeaker1,
    kIcoSpeaker2,
    kIcoSpeaker3,
    kIcoSpeakerOff,
    kIcoNote,
    kIcoAirPlay,
    kIcoReverse,
};

// Deck accent color, adjusted by the saturation/contrast setting.
inline D2D1_COLOR_F Accent(float r, float g, float b) {
    const float sat = g_settings.iconSaturation / 100.f;
    const float lum = .2126f*r + .7152f*g + .0722f*b;
    const float contrast = std::max(1.f, sat);
    auto channel = [&](float c) {
        c = lum + (c - lum) * sat;
        return std::clamp((c - .5f) * contrast + .5f, 0.f, 1.f);
    };
    return {channel(r), channel(g), channel(b), 1.f};
}
DockWindowState g_dock;
bool g_quitting = false;
UINT g_msgOpenDockSettings = 0;

std::wstring ReadWhStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = raw ? raw : L"";
    if (raw) {
        Wh_FreeStringSetting(raw);
    }
    return out;
}

inline void RequestAnimationFrame() {}
inline void CloseWindowPreviewFlyout() {}
inline bool PointInRectF(const D2D1_RECT_F& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}
void LoadSettings();
void UpdateGlassAppearance();
void OnFinderBarMenuClosed();

double NowSeconds() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / static_cast<double>(freq.QuadPart);
}

inline float Clamp01(float x) {
    return std::clamp(x, 0.0f, 1.0f);
}

inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline float EaseOutCubic(float t) {
    t = Clamp01(t);
    float u = 1.0f - t;
    return 1.0f - u * u * u;
}

inline float EaseInCubic(float t) {
    t = Clamp01(t);
    return t * t * t;
}

inline float EaseInOutCubic(float t) {
    t = Clamp01(t);
    return t < 0.5f ? 4.0f * t * t * t
                    : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) / 2.0f;
}

inline float Smoothstep(float edge0, float edge1, float x) {
    if (edge1 <= edge0) {
        return x >= edge1 ? 1.0f : 0.0f;
    }
    float t = Clamp01((x - edge0) / (edge1 - edge0));
    return t * t * (3.0f - 2.0f * t);
}

bool StepCriticallyDampedSpring(float& value,
                                float& velocity,
                                float target,
                                float omega,
                                float dt) {
    if (dt <= 0.0f) {
        return std::fabs(value - target) > 0.0005f ||
               std::fabs(velocity) > 0.0005f;
    }
    dt = std::min(dt, 0.05f);
    float x = value - target;
    float e = std::exp(-omega * dt);
    float temp = (velocity + omega * x) * dt;
    velocity = (velocity - omega * temp) * e;
    value = target + (x + temp) * e;
    if (std::fabs(value - target) < 0.0005f && std::fabs(velocity) < 0.0005f) {
        value = target;
        velocity = 0.0f;
        return false;
    }
    return true;
}

std::wstring ToLower(std::wstring_view sv) {
    std::wstring out(sv);
    for (wchar_t& ch : out) {
        ch = static_cast<wchar_t>(towlower(ch));
    }
    return out;
}

bool EqualsIgnoreCase(std::wstring_view a, std::wstring_view b) {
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
    if (SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
        dpiX > 0) {
        return static_cast<float>(dpiX) / 96.0f;
    }
    return 1.0f;
}

bool IsSystemDarkMode() {
    if (g_settings.appearance == AppearanceMode::Light) {
        return false;
    }
    if (g_settings.appearance == AppearanceMode::Dark) {
        return true;
    }
    DWORD val = 1;
    DWORD sz = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
            &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return false;
}

winrt::Windows::UI::Color GetAccentColor() {
    DWORD argb = 0xFF0078D4;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
        return winrt::Windows::UI::Color{
            255, static_cast<uint8_t>((argb >> 16) & 0xFF),
            static_cast<uint8_t>((argb >> 8) & 0xFF),
            static_cast<uint8_t>(argb & 0xFF)};
    }
    return winrt::Windows::UI::Color{255, 0, 120, 212};
}

constexpr GUID kGaussianBlurEffectId = {
    0x1feb6d69,
    0x2fe6,
    0x4ac9,
    {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

class GaussianBlurEffect
    : public winrt::implements<GaussianBlurEffect,
                               wge::IGraphicsEffect,
                               wge::IGraphicsEffectSource,
                               IDockGraphicsEffectD2D1Interop> {
public:
    GaussianBlurEffect(float blurAmount,
                       wge::IGraphicsEffectSource const& source)
        : m_blurAmount(blurAmount), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_POINTER;
        }
        *id = kGaussianBlurEffectId;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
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

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index,
                                          void** value) noexcept override {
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

    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
                                        void** source) noexcept override {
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

constexpr GUID kSaturationEffectId = {
    0x5cb2d9cf,
    0x327d,
    0x459f,
    {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};

constexpr GUID kContrastEffectId = {
    0xb648a78a,0x0ed5,0x4f80,{0xa9,0x4a,0x8e,0x82,0x5a,0xca,0x6b,0x77}};

class BackdropColorFilter
    : public winrt::implements<BackdropColorFilter,
                               wge::IGraphicsEffect,
                               wge::IGraphicsEffectSource,
                               IDockGraphicsEffectD2D1Interop> {
public:
    BackdropColorFilter(float amount, wge::IGraphicsEffectSource const& source, bool contrast=false)
        : m_amount(amount), m_contrast(contrast), m_source(source) {}

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) {
            return E_POINTER;
        }
        *id = m_contrast ? kContrastEffectId : kSaturationEffectId;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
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

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index,
                                          void** value) noexcept override {
        if (!value) {
            return E_POINTER;
        }
        try {
            wf::IInspectable pv;
            if (index==0) pv=wf::PropertyValue::CreateSingle(m_amount);
            else if (m_contrast && index==1) pv=wf::PropertyValue::CreateBoolean(true);
            else return E_INVALIDARG;
            *value=winrt::detach_abi(pv.as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
                                        void** source) noexcept override {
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

wuc::CompositionBrush CreateLiquidGlassBackdropBrush(
    wuc::Compositor const& c,
    wuc::CompositionBackdropBrush const& hostBackdrop,
    float blurStdDev,
    float saturation, float contrast=0.f) {
    try {
        wge::IGraphicsEffectSource src =
            wuc::CompositionEffectSourceParameter(L"backdrop");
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
        if (contrast!=0.f) {
            auto adjust=winrt::make<BackdropColorFilter>(
                contrast,sat.as<wge::IGraphicsEffectSource>(),true);
            adjust.Name(L"Contrast");
            top=adjust;
        }
        auto factory = c.CreateEffectFactory(top);
        auto brush = factory.CreateBrush();
        brush.SetSourceParameter(L"backdrop", hostBackdrop);
        return brush;
    } catch (winrt::hresult_error const& e) {
        if (contrast!=0.f)
            return CreateLiquidGlassBackdropBrush(c,hostBackdrop,blurStdDev,saturation);
        Wh_Log(L"LiquidGlass chained effect failed (0x%08X), trying blur only",
               (unsigned)e.code());
    }
    if (blurStdDev > 0.25f) {
        try {
            auto blur = winrt::make<GaussianBlurEffect>(
                blurStdDev, wuc::CompositionEffectSourceParameter(L"backdrop"));
            auto factory = c.CreateEffectFactory(blur);
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop", hostBackdrop);
            return brush;
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"LiquidGlass blur effect failed (0x%08X), using raw backdrop",
                   (unsigned)e.code());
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
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), factory.put_void())) ||
        !factory) {
        return nullptr;
    }
    winrt::com_ptr<IDXGIAdapter1> adapter;
    for (UINT i = 0; SUCCEEDED(factory->EnumAdapters1(i, adapter.put()));
         ++i, adapter = nullptr) {
        winrt::com_ptr<IDXGIOutput> output;
        for (UINT j = 0; SUCCEEDED(adapter->EnumOutputs(j, output.put()));
             ++j, output = nullptr) {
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
    HRESULT hr = D3D11CreateDevice(
        adapter.get(),
        adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr,
        flags, levels, ARRAYSIZE(levels), D3D11_SDK_VERSION,
        g_gfx.d3dDevice.put(), &obtained, g_gfx.d3dContext.put());
    if (FAILED(hr) && adapter) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                               flags, levels, ARRAYSIZE(levels),
                               D3D11_SDK_VERSION, g_gfx.d3dDevice.put(),
                               &obtained, g_gfx.d3dContext.put());
    }
    if (FAILED(hr)) {
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                               levels, ARRAYSIZE(levels), D3D11_SDK_VERSION,
                               g_gfx.d3dDevice.put(), &obtained,
                               g_gfx.d3dContext.put());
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
        hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                               __uuidof(ID2D1Factory1), &opts,
                               g_gfx.d2dFactory.put_void());
        if (FAILED(hr)) {
            Wh_Log(L"D2D1CreateFactory failed: 0x%08X", (unsigned)hr);
            return false;
        }
        g_gfx.d2dMultithread = g_gfx.d2dFactory.try_as<ID2D1Multithread>();
    }

    hr = g_gfx.d2dFactory->CreateDevice(dxgiDevice.get(),
                                        g_gfx.d2dDevice.put());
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
        HRESULT hr = DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(g_gfx.dwriteFactory.put()));
        if (FAILED(hr)) {
            Wh_Log(L"DWriteCreateFactory failed: 0x%08X", (unsigned)hr);
            return false;
        }
    }

    if (!g_gfx.wicFactory) {
        HRESULT hr = CoCreateInstance(
            CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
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
    HRESULT hr = interop->CreateGraphicsDevice(
        g_gfx.d2dDevice.get(), winrt::put_abi(g_gfx.compGraphics));
    if (FAILED(hr) || !g_gfx.compGraphics) {
        Wh_Log(L"CreateGraphicsDevice failed: 0x%08X", (unsigned)hr);
        return false;
    }

    g_gfx.deviceReplacedToken = g_gfx.compGraphics.RenderingDeviceReplaced(
        [](wuc::CompositionGraphicsDevice const& sender,
           wuc::RenderingDeviceReplacedEventArgs const&) {
            if (InitD3DAndD2D()) {
                auto gfxInterop =
                    sender.as<ICompositionGraphicsDeviceInteropLocal>();
                gfxInterop->SetRenderingDevice(g_gfx.d2dDevice.get());
            }
            OnGraphicsDeviceLost();
        });
    return true;
}

template <typename Fn>
bool DrawCompositionSurface(wuc::CompositionDrawingSurface const& surface,
                            Fn&& drawFn) {
    if (!surface) {
        return false;
    }
    auto interop = surface.as<ICompositionDrawingSurfaceInteropLocal>();
    winrt::com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    HRESULT hr = interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext),
                                    dc.put_void(), &offset);
    if (FAILED(hr) || !dc) {
        return false;
    }

    bool ok = false;
    try {
        dc->SetDpi(96.0f, 96.0f);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(offset.x), static_cast<float>(offset.y)));
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        drawFn(dc.get());
        ok = true;
    } catch (...) {
        ok = false;
    }
    HRESULT endHr = interop->EndDraw();
    return ok && SUCCEEDED(endHr);
}

wuc::CompositionDrawingSurface CreateDrawingSurface(float widthPx,
                                                    float heightPx) {
    if (!g_gfx.compGraphics) {
        return nullptr;
    }
    float w = std::max(1.0f, std::ceil(widthPx));
    float h = std::max(1.0f, std::ceil(heightPx));
    return g_gfx.compGraphics.CreateDrawingSurface(
        wf::Size{w, h},
        winrt::Windows::Graphics::DirectX::DirectXPixelFormat::
            B8G8R8A8UIntNormalized,
        winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
}

struct ShadowSurfaceResult {
    wuc::CompositionDrawingSurface surface{nullptr};
    float padPx = 0.0f;
    float cornerPx = 0.0f;
    float widthPx = 0.0f;
    float heightPx = 0.0f;
};

ShadowSurfaceResult BuildShelfShadowSurface(float pillHeightPx,
                                            float cornerRadiusPx,
                                            float scale,
                                            bool darkMode) {
    ShadowSurfaceResult res;
    const float blurStdDev = 12.0f * scale;
    const float pad = std::ceil(blurStdDev * 2.5f + 6.0f * scale);
    const float innerW = std::ceil(cornerRadiusPx * 2.0f + 16.0f * scale);
    const float innerH = std::ceil(pillHeightPx);
    const float totalW = innerW + pad * 2.0f;
    const float totalH = innerH + pad * 2.0f;

    res.padPx = pad;
    res.cornerPx = cornerRadiusPx;
    res.widthPx = totalW;
    res.heightPx = totalH;
    res.surface = CreateDrawingSurface(totalW, totalH);
    if (!res.surface) {
        return res;
    }

    DrawCompositionSurface(res.surface, [&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1BitmapRenderTarget> rt;
        if (FAILED(dc->CreateCompatibleRenderTarget(
                D2D1::SizeF(totalW, totalH), rt.put()))) {
            return;
        }
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        winrt::com_ptr<ID2D1SolidColorBrush> fillBrush;
        rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 1.0f), fillBrush.put());
        D2D1_ROUNDED_RECT rr{
            D2D1::RectF(pad, pad, pad + innerW, pad + innerH),
            cornerRadiusPx,
            cornerRadiusPx,
        };
        rt->FillRoundedRectangle(rr, fillBrush.get());
        rt->EndDraw();

        winrt::com_ptr<ID2D1Bitmap> shapeBmp;
        if (FAILED(rt->GetBitmap(shapeBmp.put()))) {
            return;
        }

        winrt::com_ptr<ID2D1Effect> shadowEffect;
        if (FAILED(dc->CreateEffect(CLSID_D2D1Shadow, shadowEffect.put()))) {
            return;
        }
        shadowEffect->SetInput(0, shapeBmp.get());
        shadowEffect->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION,
                               blurStdDev);
        const float shadowAlpha = darkMode ? 0.52f : 0.32f;
        shadowEffect->SetValue(
            D2D1_SHADOW_PROP_COLOR,
            D2D1::Vector4F(0.0f, 0.0f, 0.0f, shadowAlpha));
        shadowEffect->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION,
                               static_cast<UINT32>(1));

        dc->DrawImage(shadowEffect.get(),
                      D2D1::Point2F(0.0f, 4.0f * scale));
    });
    return res;
}

// Local Shell GUIDs / property keys to keep linkage self-contained.
constexpr PROPERTYKEY kPkeyAppUserModelId = {
    {0x9f4c2855, 0x9f79, 0x4b39, {0xa8, 0xd0, 0xe1, 0xd4, 0x2d, 0xe1, 0xd5, 0xf3}},
    5};
constexpr GUID kFolderIdAppsFolder = {
    0x1e87508d, 0x89c2, 0x42f0, {0x8a, 0x7e, 0x64, 0x5a, 0x0f, 0x50, 0xca, 0x58}};

// Apple continuous-curvature squircle corner Bézier control points (PaintCode).
constexpr float kAppleCornerReach = 1.52866f;
constexpr float kAppleCorner[16][2] = {
    {kAppleCornerReach, 0.0f},
    {1.08849f, 0.0f}, {0.86841f, 0.0f}, {0.66993f, 0.06550f},
    {0.66993f, 0.06550f}, {0.63149f, 0.07491f}, {0.63149f, 0.07491f},
    {0.37282f, 0.16906f}, {0.16906f, 0.37282f}, {0.07491f, 0.63149f},
    {0.07491f, 0.63149f}, {0.06550f, 0.66993f}, {0.06550f, 0.66993f},
    {0.0f, 0.86841f}, {0.0f, 1.08849f}, {0.0f, kAppleCornerReach},
};

winrt::com_ptr<ID2D1PathGeometry> BuildContinuousSquirclePath(float x,
                                                              float y,
                                                              float w,
                                                              float h,
                                                              float radius) {
    winrt::com_ptr<ID2D1PathGeometry> geom;
    if (!g_gfx.d2dFactory || w <= 0.0f || h <= 0.0f ||
        FAILED(g_gfx.d2dFactory->CreatePathGeometry(geom.put()))) {
        return nullptr;
    }
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(geom->Open(sink.put()))) {
        return nullptr;
    }

    float r = std::clamp(radius, 0.0f,
                         std::min(w, h) * 0.5f / kAppleCornerReach);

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
            D2D1_POINT_2F pt = D2D1::Point2F(
                c.cx + (in * c.inX + out * c.outX) * r,
                c.cy + (in * c.inY + out * c.outY) * r);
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

wuc::CompositionPath MakeCompositionSquirclePath(float x,
                                                 float y,
                                                 float w,
                                                 float h,
                                                 float radius) {
    auto d2dPath = BuildContinuousSquirclePath(x, y, w, h, radius);
    if (!d2dPath) {
        return nullptr;
    }
    auto source = winrt::make<GlassPath>(d2dPath.get());
    return wuc::CompositionPath(source);
}

// Apple continuous-curvature squircle for app icons (radius = 22.5% of side).
winrt::com_ptr<ID2D1PathGeometry> BuildSquircle(D2D1_RECT_F rect) {
    float w = rect.right - rect.left;
    float h = rect.bottom - rect.top;
    return BuildContinuousSquirclePath(rect.left, rect.top, w, h,
                                       std::min(w, h) * 0.225f);
}

constexpr GUID kClsidD2D1DisplacementMap = {
    0xedc48364,
    0x0417,
    0x4111,
    {0x94, 0x50, 0x43, 0x84, 0x5f, 0xa9, 0xf8, 0x90}};
constexpr GUID kClsidD2D1Crop = {
    0xe23f7110,
    0x0e9a,
    0x4324,
    {0xaf, 0x47, 0x6a, 0x2c, 0x0c, 0x46, 0xf3, 0x5b}};
constexpr GUID kClsidD2D1Border = {
    0x2a2d49c0,
    0x4acf,
    0x43c7,
    {0x8c, 0x6a, 0x7c, 0x4a, 0x27, 0x87, 0x4d, 0x27}};
constexpr GUID kClsidD2D1ColorMatrix = {
    0x921f03d6,
    0x641c,
    0x47df,
    {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
constexpr GUID kClsidD2D12DAffineTransform = {
    0x6aa97485,
    0x6354,
    0x4cfc,
    {0x90, 0x8c, 0xe4, 0xa7, 0x4f, 0x62, 0xc9, 0x6c}};

extern bool g_quitting;
HWND GetGlassNotifyHwnd();
HWND GlassPanelWindow();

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

struct LiquidCaptureWorker {
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    winrt::com_ptr<IDXGIOutputDuplication> duplication;
    winrt::com_ptr<ID3D11Texture2D> sharedTex;
    winrt::com_ptr<IDXGIKeyedMutex> sharedLock;
    RECT screenRect{};
    std::atomic<bool> stop{false};
    std::atomic<uint64_t> copied{0};
    DWORD intervalMs=33;
    enum State : int { Running = 0, Lost = 1, Failed = 2 };
    std::atomic<int> state{Running};
    std::atomic<HRESULT> error{S_OK};
    std::mutex copyRectMutex;
    RECT pendingCopyRect{};
    bool pendingCopyValid = false;
    bool pendingCopyFull = true;
};

struct LiquidCaptureState {
    HMONITOR monitor = nullptr;
    RECT screenRect{};
    std::shared_ptr<LiquidCaptureWorker> worker;
    HANDLE workerThread = nullptr;
    winrt::com_ptr<ID3D11Texture2D> openedSharedTex;
    winrt::com_ptr<IDXGIKeyedMutex> openedSharedLock;
    uint64_t takenCopies = 0;

    winrt::com_ptr<ID3D11Texture2D> desktopTex;
    uint64_t frameId = 0;

    bool useGdi = false;
    ULONGLONG workerStartMs = 0;
    UINT gdiInterval = 0;
    std::vector<UINT32> gdiPixels, gdiNext;
    int gdiWidth=0, gdiHeight=0;

    bool excludedApplied = false;
    ULONGLONG excludedAtMs = 0;
    ULONGLONG retryAtMs = 0;
    bool unsupported = false;
    bool loggedFail = false;
    bool frozen = false;
    int consecutiveFailures = 0;

    std::atomic<bool> framePosted{false};
    std::atomic<bool> watching{false};

    std::atomic<bool> forceFullCopy{true};

    std::mutex regionsMutex;
    std::vector<RECT> watchedRegions;
    std::vector<RECT> lastUiRegions;
    RECT lastCoveredRect{};
};

LiquidCaptureState g_liquidCapture;

void UpdateLiquidCaptureWatchedRegions(const std::vector<RECT>& regions) {
    auto& prev = g_liquidCapture.lastUiRegions;
    if (prev.size() == regions.size()) {
        bool same = true;
        for (size_t i = 0; i < regions.size(); ++i) {
            if (!EqualRect(&prev[i], &regions[i])) {
                same = false;
                break;
            }
        }
        if (same) {
            return;
        }
    }
    prev = regions;
    RECT newBounds{};
    for (const auto& r : regions) {
        if (r.right > r.left && r.bottom > r.top) {
            if (IsRectEmpty(&newBounds)) {
                newBounds = r;
            } else {
                UnionRect(&newBounds, &newBounds, &r);
            }
        }
    }
    if (!IsRectEmpty(&newBounds)) {
        RECT inter{};
        if (IsRectEmpty(&g_liquidCapture.lastCoveredRect) ||
            !IntersectRect(&inter, &newBounds, &g_liquidCapture.lastCoveredRect) ||
            !EqualRect(&inter, &newBounds)) {
            g_liquidCapture.forceFullCopy.store(true, std::memory_order_release);
        }
        g_liquidCapture.lastCoveredRect = newBounds;
    }
    std::lock_guard<std::mutex> lock(g_liquidCapture.regionsMutex);
    g_liquidCapture.watchedRegions = regions;
}

bool DuplicationChangedNearWatched(IDXGIOutputDuplication* dup,
                                   const RECT& screenRect,
                                   const DXGI_OUTDUPL_FRAME_INFO& info,
                                   std::vector<BYTE>& metaBuf,
                                   std::vector<RECT>& regions) {
    if (!info.TotalMetadataBufferSize) {
        return true;
    }
    {
        std::lock_guard<std::mutex> lock(g_liquidCapture.regionsMutex);
        regions = g_liquidCapture.watchedRegions;
    }
    if (regions.empty()) {
        return true;
    }
    for (auto& r : regions) {
        OffsetRect(&r, -screenRect.left, -screenRect.top);
    }

    metaBuf.resize(info.TotalMetadataBufferSize);
    UINT sz = 0;
    RECT hit{};
    auto* moves = reinterpret_cast<DXGI_OUTDUPL_MOVE_RECT*>(metaBuf.data());
    if (FAILED(dup->GetFrameMoveRects(static_cast<UINT>(metaBuf.size()), moves,
                                      &sz))) {
        return true;
    }
    UINT moveCount = sz / sizeof(DXGI_OUTDUPL_MOVE_RECT);
    for (UINT i = 0; i < moveCount; ++i) {
        for (const auto& r : regions) {
            if (IntersectRect(&hit, &moves[i].DestinationRect, &r)) {
                return true;
            }
        }
    }
    auto* dirty = reinterpret_cast<RECT*>(metaBuf.data());
    if (FAILED(dup->GetFrameDirtyRects(static_cast<UINT>(metaBuf.size()), dirty,
                                       &sz))) {
        return true;
    }
    UINT dirtyCount = sz / sizeof(RECT);
    for (UINT i = 0; i < dirtyCount; ++i) {
        for (const auto& r : regions) {
            if (IntersectRect(&hit, &dirty[i], &r)) {
                return true;
            }
        }
    }
    return false;
}

void PostGlassFrameWake() {
    HWND hwnd = GetGlassNotifyHwnd();
    if (hwnd && !g_liquidCapture.framePosted.exchange(true)) {
        if (!PostMessageW(hwnd, kWmAppGlassFrame, 0, 0)) {
            g_liquidCapture.framePosted = false;
        }
    }
}

DWORD WINAPI LiquidCaptureThreadProc(LPVOID param) {
    auto* holder = static_cast<std::shared_ptr<LiquidCaptureWorker>*>(param);
    auto w = *holder;
    delete holder;

    bool first = true;
    bool missed = false;
    std::vector<BYTE> metaBuf;
    std::vector<RECT> regionsBuf;
    try {
        while (!w->stop.load(std::memory_order_relaxed)) {
            if (!first && !g_liquidCapture.watching.load(std::memory_order_relaxed)) {
                Sleep(25);
                continue;
            }
            DXGI_OUTDUPL_FRAME_INFO info{};
            winrt::com_ptr<IDXGIResource> res;
            HRESULT hr = w->duplication->AcquireNextFrame(45, &info, res.put());
            if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
                continue;
            }
            if (FAILED(hr)) {
                w->state = LiquidCaptureWorker::Lost;
                break;
            }
            bool doFull =
                std::exchange(first, false) ||
                g_liquidCapture.forceFullCopy.exchange(false, std::memory_order_acq_rel);
            bool copiedFrame = false;
            bool lost = false;
            {
                struct FrameGuard {
                    IDXGIOutputDuplication* dup;
                    ~FrameGuard() { dup->ReleaseFrame(); }
                } guard{w->duplication.get()};

                do {
                    bool keep =
                        doFull || std::exchange(missed, false) ||
                        (info.LastPresentTime.QuadPart != 0 &&
                         DuplicationChangedNearWatched(w->duplication.get(),
                                                       w->screenRect, info, metaBuf,
                                                       regionsBuf));
                    if (!keep || w->stop.load(std::memory_order_relaxed)) {
                        break;
                    }
                    auto tex = res.try_as<ID3D11Texture2D>();
                    if (!tex) {
                        break;
                    }
                    D3D11_TEXTURE2D_DESC srcDesc{}, dstDesc{};
                    tex->GetDesc(&srcDesc);
                    w->sharedTex->GetDesc(&dstDesc);
                    if (srcDesc.Format != dstDesc.Format ||
                        srcDesc.Width != dstDesc.Width ||
                        srcDesc.Height != dstDesc.Height) {
                        w->state = LiquidCaptureWorker::Lost;
                        lost = true;
                        break;
                    }

                    RECT copyRc = w->screenRect;
                    bool copyFull = doFull;
                    if (!copyFull) {
                        {
                            std::lock_guard<std::mutex> lock(
                                g_liquidCapture.regionsMutex);
                            regionsBuf = g_liquidCapture.watchedRegions;
                        }
                        RECT bounds{};
                        for (const auto& r : regionsBuf) {
                            if (r.right > r.left && r.bottom > r.top) {
                                if (IsRectEmpty(&bounds)) {
                                    bounds = r;
                                } else {
                                    UnionRect(&bounds, &bounds, &r);
                                }
                            }
                        }
                        if (!IsRectEmpty(&bounds)) {
                            InflateRect(&bounds, 64, 64);
                            RECT clamped{};
                            if (IntersectRect(&clamped, &bounds, &w->screenRect) &&
                                clamped.right > clamped.left &&
                                clamped.bottom > clamped.top) {
                                copyRc = clamped;
                            } else {
                                break;
                            }
                        } else {
                            copyFull = true;
                        }
                    }

                    HRESULT syncHr = w->sharedLock->AcquireSync(0, 50);
                    if (syncHr == static_cast<HRESULT>(WAIT_TIMEOUT)) {
                        missed = true;
                        if (doFull) {
                            g_liquidCapture.forceFullCopy.store(
                                true, std::memory_order_release);
                        }
                        break;
                    }
                    if (syncHr != S_OK) {
                        w->state = LiquidCaptureWorker::Lost;
                        lost = true;
                        break;
                    }
                    if (copyFull) {
                        w->context->CopyResource(w->sharedTex.get(), tex.get());
                    } else {
                        D3D11_BOX box{
                            static_cast<UINT>(std::max<LONG>(0, copyRc.left - w->screenRect.left)),
                            static_cast<UINT>(std::max<LONG>(0, copyRc.top - w->screenRect.top)),
                            0,
                            static_cast<UINT>(std::min<LONG>(dstDesc.Width, copyRc.right - w->screenRect.left)),
                            static_cast<UINT>(std::min<LONG>(dstDesc.Height, copyRc.bottom - w->screenRect.top)),
                            1};
                        if (box.right > box.left && box.bottom > box.top) {
                            w->context->CopySubresourceRegion(
                                w->sharedTex.get(), 0, box.left, box.top, 0,
                                tex.get(), 0, &box);
                        }
                    }
                    w->sharedLock->ReleaseSync(0);

                    {
                        std::lock_guard<std::mutex> lock(w->copyRectMutex);
                        if (copyFull) {
                            w->pendingCopyFull = true;
                            w->pendingCopyRect = w->screenRect;
                            w->pendingCopyValid = true;
                        } else if (!w->pendingCopyFull) {
                            if (!w->pendingCopyValid) {
                                w->pendingCopyRect = copyRc;
                                w->pendingCopyValid = true;
                            } else {
                                UnionRect(&w->pendingCopyRect, &w->pendingCopyRect,
                                          &copyRc);
                            }
                        }
                    }

                    w->copied.fetch_add(1, std::memory_order_release);
                    copiedFrame = true;
                    if (g_liquidCapture.watching.load(std::memory_order_relaxed)) {
                        PostGlassFrameWake();
                    }
                } while (false);
            }
            if (lost) {
                break;
            }
            if (!w->stop.load(std::memory_order_relaxed)) {
                // Limit copies, not just the drawing rate. Check for close while throttled.
                DWORD wait=copiedFrame ? w->intervalMs : 10u;
                while (wait && !w->stop.load(std::memory_order_relaxed)) {
                    DWORD part=std::min<DWORD>(10u,wait);
                    Sleep(part);
                    wait-=part;
                }
            }
        }
    } catch (...) {
        w->error = winrt::to_hresult();
        w->state = LiquidCaptureWorker::Failed;
    }
    if (!w->stop.load(std::memory_order_relaxed)) PostGlassFrameWake();
    w->sharedLock = nullptr;
    w->sharedTex = nullptr;
    w->duplication = nullptr;
    w->context = nullptr;
    w->device = nullptr;
    return 0;
}

void StopLiquidCaptureWorker() {
    auto& c = g_liquidCapture;
    if (c.worker) {
        c.worker->stop.store(true, std::memory_order_release);
    }
    if (c.workerThread) {
        WaitForSingleObject(c.workerThread, 1500);
        CloseHandle(c.workerThread);
        c.workerThread = nullptr;
    }
    c.worker.reset();
    c.openedSharedLock = nullptr;
    c.openedSharedTex = nullptr;
    c.takenCopies = 0;
}

void ShutdownLiquidCapture() {
    g_liquidCapture.watching = false;
    StopLiquidCaptureWorker();
    g_liquidCapture.desktopTex = nullptr;
    g_liquidCapture.frameId = 0;
    g_liquidCapture.excludedApplied = false;
    g_liquidCapture.frozen = false;
    g_liquidCapture.unsupported = false;
    g_liquidCapture.useGdi = false;
    std::vector<UINT32>().swap(g_liquidCapture.gdiPixels);
    std::vector<UINT32>().swap(g_liquidCapture.gdiNext);
    g_liquidCapture.gdiWidth=g_liquidCapture.gdiHeight=0;
    g_liquidCapture.loggedFail = false;
    g_liquidCapture.consecutiveFailures = 0;
    g_liquidCapture.lastCoveredRect = {};
    g_liquidCapture.lastUiRegions.clear();
    g_liquidCapture.framePosted=false;
    g_liquidCapture.forceFullCopy=true;
    g_liquidCapture.retryAtMs=0;
    g_liquidCapture.excludedAtMs=0;
}

bool WantOpticalLiquidGlass() {
    return !g_settings.pureBlur && !g_quitting && GlassPanelWindow()!=nullptr;
}

HWND centerShade=nullptr;
bool SetPanelOpticalCapture(bool enable) {
    auto& c=g_liquidCapture;
    HWND panel=GlassPanelWindow();
    if (!panel) return false;
    const DWORD desired=enable ? kWdaExcludeFromCapture : WDA_NONE;
    DWORD actual=WDA_NONE;
    if (!SetWindowDisplayAffinity(panel,desired) ||
        !GetWindowDisplayAffinity(panel,&actual) || actual!=desired) {
        if (enable) {
            SetWindowDisplayAffinity(panel,WDA_NONE);
            c.excludedApplied=false;
        }
        Wh_Log(L"Cannot switch optical capture, using compositor backdrop");
        return false;
    }
    if (centerShade) SetWindowDisplayAffinity(centerShade,desired);
    c.excludedApplied=enable;
    c.excludedAtMs=GetTickCount64();
    c.retryAtMs=c.excludedAtMs+75;
    c.forceFullCopy.store(true,std::memory_order_release);
    return true;
}

bool StartLiquidCaptureForPrimaryMonitor() {
    auto& c = g_liquidCapture;
    if (!g_gfx.d3dDevice || !g_gfx.d3dContext) {
        return false;
    }
    HMONITOR mon = GetPrimaryMonitor();
    if (!mon) {
        return false;
    }
    c.monitor = mon;

    winrt::com_ptr<IDXGIDevice> dxgiDev;
    if (FAILED(g_gfx.d3dDevice->QueryInterface(IID_PPV_ARGS(dxgiDev.put())))) {
        return false;
    }
    winrt::com_ptr<IDXGIAdapter> adapter;
    if (FAILED(dxgiDev->GetAdapter(adapter.put())) || !adapter) {
        return false;
    }

    winrt::com_ptr<IDXGIOutput> output;
    for (UINT i = 0; SUCCEEDED(adapter->EnumOutputs(i, output.put()));
         ++i, output = nullptr) {
        DXGI_OUTPUT_DESC desc{};
        if (FAILED(output->GetDesc(&desc)) || desc.Monitor != mon) {
            continue;
        }
        auto output1 = output.try_as<IDXGIOutput1>();
        if (!output1) {
            c.unsupported = true;
            return false;
        }

        auto w = std::make_shared<LiquidCaptureWorker>();
        w->intervalMs=1000u/g_settings.tileFps;
        D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        D3D_FEATURE_LEVEL obtained{};
        HRESULT hr = D3D11CreateDevice(
            adapter.get(), D3D_DRIVER_TYPE_UNKNOWN, nullptr, 0, levels,
            ARRAYSIZE(levels), D3D11_SDK_VERSION, w->device.put(), &obtained,
            w->context.put());
        if (FAILED(hr)) {
            return false;
        }

        hr = output1->DuplicateOutput(w->device.get(), w->duplication.put());
        if (FAILED(hr)) {
            if (!std::exchange(c.loggedFail, true)) {
                Wh_Log(L"Liquid Glass DXGI DuplicateOutput failed (0x%08X), "
                       L"using fallback blur",
                       (unsigned)hr);
            }
            return false;
        }

        DXGI_OUTDUPL_DESC dupDesc{};
        w->duplication->GetDesc(&dupDesc);
        if (dupDesc.Rotation != DXGI_MODE_ROTATION_IDENTITY &&
            dupDesc.Rotation != DXGI_MODE_ROTATION_UNSPECIFIED) {
            c.unsupported = true;
            Wh_Log(L"Liquid Glass: rotated display not supported, using blur");
            return false;
        }

        c.screenRect = w->screenRect = desc.DesktopCoordinates;
        LONG monW = c.screenRect.right - c.screenRect.left;
        LONG monH = c.screenRect.bottom - c.screenRect.top;
        if (monW <= 0 || monH <= 0) {
            return false;
        }

        D3D11_TEXTURE2D_DESC td{};
        td.Width = static_cast<UINT>(monW);
        td.Height = static_cast<UINT>(monH);
        td.MipLevels = 1;
        td.ArraySize = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.SampleDesc = {1, 0};
        td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        td.MiscFlags = D3D11_RESOURCE_MISC_SHARED_KEYEDMUTEX;
        if (FAILED(w->device->CreateTexture2D(&td, nullptr,
                                              w->sharedTex.put()))) {
            return false;
        }
        w->sharedLock = w->sharedTex.try_as<IDXGIKeyedMutex>();
        auto sharedRes = w->sharedTex.try_as<IDXGIResource>();
        HANDLE sharedHandle = nullptr;
        if (!w->sharedLock || !sharedRes ||
            FAILED(sharedRes->GetSharedHandle(&sharedHandle)) ||
            !sharedHandle) {
            return false;
        }

        winrt::com_ptr<ID3D11Texture2D> opened;
        if (FAILED(g_gfx.d3dDevice->OpenSharedResource(
                sharedHandle, __uuidof(ID3D11Texture2D), opened.put_void())) ||
            !opened) {
            return false;
        }
        auto openedLock = opened.try_as<IDXGIKeyedMutex>();
        if (!openedLock) {
            return false;
        }

        StopLiquidCaptureWorker();
        auto* arg = new std::shared_ptr<LiquidCaptureWorker>(w);
        HANDLE th = CreateThread(nullptr, 0, LiquidCaptureThreadProc, arg, 0,
                                 nullptr);
        if (!th) {
            delete arg;
            return false;
        }
        c.worker = w;
        c.workerThread = th;
        c.openedSharedTex = opened;
        c.openedSharedLock = openedLock;
        c.takenCopies = 0;
        c.loggedFail = false;
        Wh_Log(L"Liquid Glass DXGI capture active (%ldx%ld)", monW, monH);
        return true;
    }

    c.unsupported = true;
    return false;
}

bool GrabScreen(const RECT& rc, std::vector<UINT32>& out) {
    const int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return false;
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = w;
    info.bmiHeader.biHeight = -h;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits,
                                   nullptr, 0);
    bool ok = false;
    if (mem && bmp && bits) {
        auto old = SelectObject(mem, bmp);
        ok = BitBlt(mem, 0, 0, w, h, screen, rc.left, rc.top, SRCCOPY) != FALSE;
        if (ok) {
            GdiFlush();
            auto* pixels = static_cast<const UINT32*>(bits);
            out.assign(pixels, pixels + size_t(w) * h);
        }
        SelectObject(mem, old);
    }
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return ok;
}

// Fallback for PCs where desktop duplication fails: copy only the pixels
// behind our controls with GDI and bump frameId when they change.
void GdiCaptureStep() {
    auto& c = g_liquidCapture;
    // Only sample the window rectangle after confirming capture exclusion.
    DWORD affinity = WDA_NONE;
    HWND panel = GlassPanelWindow();
    if (!panel || !GetWindowDisplayAffinity(panel, &affinity) ||
        affinity != kWdaExcludeFromCapture || !g_gfx.d3dDevice) {
        return;
    }
    RECT r{};
    if (!GetWindowRect(panel,&r)) return;
    int w=r.right-r.left,h=r.bottom-r.top;
    if (w<2 || h<2 || size_t(w)*h>12000000 || !GrabScreen(r,c.gdiNext)) return;
    if (w!=c.gdiWidth || h!=c.gdiHeight || c.gdiNext!=c.gdiPixels) {
        c.gdiWidth=w;
        c.gdiHeight=h;
        c.gdiPixels.swap(c.gdiNext);
        ++c.frameId;
    }
}

bool EnsureLiquidCaptureReady() {
    auto& c = g_liquidCapture;
    if (!WantOpticalLiquidGlass() || c.frozen || !c.excludedApplied) return false;
    const ULONGLONG now=GetTickCount64();
    if (now<c.excludedAtMs+75) return false;
    if (!c.useGdi &&
        (g_settings.compatCapture || c.unsupported ||
         c.consecutiveFailures >= 3 ||
         (c.worker && !c.desktopTex && now > c.workerStartMs + 1500))) {
        StopLiquidCaptureWorker();
        c.useGdi = true;
        c.desktopTex = nullptr;
        Wh_Log(L"Liquid Glass: using the GDI compatibility capture");
    }
    if (c.useGdi) {
        GdiCaptureStep();
        return !c.gdiPixels.empty();
    }
    if (c.worker) {
        int st = c.worker->state.load(std::memory_order_acquire);
        if (st == LiquidCaptureWorker::Lost) {
            StopLiquidCaptureWorker();
            ++c.consecutiveFailures;
            c.retryAtMs = now + 250;
            return false;
        }
        if (st == LiquidCaptureWorker::Failed) {
            StopLiquidCaptureWorker();
            c.consecutiveFailures++;
            c.retryAtMs = now + 2000;
            return false;
        }
        uint64_t copied = c.worker->copied.load(std::memory_order_acquire);
        if (copied != c.takenCopies && c.openedSharedTex &&
            c.openedSharedLock && g_gfx.d3dDevice && g_gfx.d3dContext) {
            D3D11_TEXTURE2D_DESC desc{}, have{};
            c.openedSharedTex->GetDesc(&desc);
            if (c.desktopTex) {
                c.desktopTex->GetDesc(&have);
            }
            winrt::com_ptr<ID3D11Texture2D> target = c.desktopTex;
            bool newTarget =
                (!target || have.Width != desc.Width ||
                 have.Height != desc.Height || have.Format != desc.Format);
            if (newTarget) {
                desc.BindFlags = 0;
                desc.CPUAccessFlags = 0;
                desc.MiscFlags = 0;
                target = nullptr;
                if (FAILED(g_gfx.d3dDevice->CreateTexture2D(&desc, nullptr,
                                                            target.put()))) {
                    return false;
                }
                g_liquidCapture.forceFullCopy.store(true,
                                                    std::memory_order_release);
            }
            {
                D2DMultithreadLock lock(g_gfx.d2dMultithread.get());
                if (c.openedSharedLock->AcquireSync(0, 0) == S_OK) {
                    RECT copyRc{};
                    bool copyFull = true;
                    bool copyValid = false;
                    {
                        std::lock_guard<std::mutex> rlock(
                            c.worker->copyRectMutex);
                        copyFull = c.worker->pendingCopyFull || newTarget;
                        copyRc = c.worker->pendingCopyRect;
                        copyValid = c.worker->pendingCopyValid;
                        c.worker->pendingCopyFull = false;
                        c.worker->pendingCopyValid = false;
                    }
                    if (copyFull || !copyValid || newTarget) {
                        g_gfx.d3dContext->CopyResource(
                            target.get(), c.openedSharedTex.get());
                    } else {
                        D3D11_BOX box{
                            static_cast<UINT>(std::max<LONG>(0, copyRc.left - c.screenRect.left)),
                            static_cast<UINT>(std::max<LONG>(0, copyRc.top - c.screenRect.top)),
                            0,
                            static_cast<UINT>(std::min<LONG>(desc.Width, copyRc.right - c.screenRect.left)),
                            static_cast<UINT>(std::min<LONG>(desc.Height, copyRc.bottom - c.screenRect.top)),
                            1};
                        if (box.right > box.left && box.bottom > box.top) {
                            g_gfx.d3dContext->CopySubresourceRegion(
                                target.get(), 0, box.left, box.top, 0,
                                c.openedSharedTex.get(), 0, &box);
                        }
                    }
                    c.openedSharedLock->ReleaseSync(0);
                    c.desktopTex = target;
                    c.frameId++;
                    c.takenCopies = copied;
                    c.consecutiveFailures = 0;
                }
            }
        }
        return c.desktopTex != nullptr;
    }

    if (now >= c.retryAtMs) {
        if (StartLiquidCaptureForPrimaryMonitor()) {
            c.workerStartMs = now;
        } else {
            c.consecutiveFailures++;
            c.retryAtMs = now + 500;
        }
    }
    return c.desktopTex != nullptr;
}

struct LiquidGlassPlate {
    wuc::CompositionDrawingSurface surface{nullptr};
    wuc::CompositionSurfaceBrush brush{nullptr};
    wuc::SpriteVisual visual{nullptr};
    SIZE surfaceSize{};

    winrt::com_ptr<ID3D11Texture2D> behindTex;
    winrt::com_ptr<ID2D1Bitmap1> behindBmp;
    winrt::com_ptr<ID2D1Bitmap1> mapBmp;
    SIZE mapCap{};
    std::vector<float> mapPixels;
    float mapScale = 1.0f;
    std::array<float, 11> mapKey{};

    // Cached D2D1 effect graph (zero per-frame CreateEffect churn!)
    ID2D1DeviceContext* fxDc = nullptr;
    winrt::com_ptr<ID2D1Effect> fxCrop;
    winrt::com_ptr<ID2D1Effect> fxBorder;
    winrt::com_ptr<ID2D1Effect> fxMapScale;
    winrt::com_ptr<ID2D1Effect> fxDisp, inputBlur;
    winrt::com_ptr<ID2D1Effect> fxSat;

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
        inputBlur=nullptr;
        fxSat = nullptr;
    }

    void ResetGpuResources() {
        ClearEffects();
        behindBmp = nullptr;
        behindTex = nullptr;
        mapBmp = nullptr;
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

float ComputeRimShiftCurve(float u) {
    switch (g_settings.glassRefraction) {
        case GlassRefraction::Reflection: {
            constexpr float kTurn = 0.25f;
            return u < kTurn ? (u * u / kTurn) : (2.0f * u - kTurn);
        }
        case GlassRefraction::Stretch:
            return 0.5f * u * u;
        case GlassRefraction::Lens:
        default:
            // Smooth convex liquid-glass lens curve.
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
                          float strengthMul = 1.0f) {
    float depthPx =
        static_cast<float>(g_settings.glassEdgeDepth) * scale * rimDepthMul;
    float strength =
        (static_cast<float>(g_settings.glassEdgeStrength) / 100.0f) *
        strengthMul;
    float dispScale = std::max(4.0f * depthPx * std::max(strength, 0.2f), 1.0f);

    pixels.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4, 0.5f);
    for (size_t i = 3; i < pixels.size(); i += 4) {
        pixels[i] = 1.0f;
    }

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
        float depth = radius - std::min(std::max(qx, qy), 0.0f) -
                      std::sqrt(ox * ox + oy * oy);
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
        float off = rim * ComputeRimShiftCurve(u) * strength / dispScale / len;
        float* p = &pixels[(static_cast<size_t>(y) * static_cast<size_t>(w) +
                            static_cast<size_t>(x)) *
                           4];
        p[0] = std::clamp(0.5f - std::copysign(nx, px) * off, 0.0f, 1.0f);
        p[1] = std::clamp(0.5f - std::copysign(ny, py) * off, 0.0f, 1.0f);
    };

    int x0 = std::max(0, static_cast<int>(std::floor(sx)));
    int x1 = std::min(w, static_cast<int>(std::ceil(sx + sw)));
    int y0 = std::max(0, static_cast<int>(std::floor(sy)));
    int y1 = std::min(h, static_cast<int>(std::ceil(sy + sh)));

    float ends = halfW - radius - rim;
    int innerLeft =
        std::clamp(static_cast<int>(std::floor(cx - ends - 0.5f)) + 1, x0, x1);
    int innerRight =
        std::clamp(static_cast<int>(std::ceil(cx + ends - 0.5f)), innerLeft, x1);

    for (int y = y0; y < y1; ++y) {
        bool inBandY = std::fabs((static_cast<float>(y) + 0.5f) - cy) >=
                       (halfH - rim);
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
    winrt::check_hresult(fx->SetValue(
        prop, D2D1_PROPERTY_TYPE_UNKNOWN,
        reinterpret_cast<const BYTE*>(&val), sizeof(val)));
}

winrt::com_ptr<ID2D1Effect> MakeD2DEffect(ID2D1DeviceContext* dc,
                                          const GUID& clsid,
                                          ID2D1Image* input) {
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

void DrawDeckGlassLighting(ID2D1DeviceContext* dc,
                              const LiquidGlassStyleParams& p,
                              ID2D1Geometry* clipGeom) {
    const float w = p.widthPx;
    const float h = p.heightPx;
    const float s = p.scale;
    const bool dark = p.darkMode;
    auto makeGrad = [&](D2D1_POINT_2F a, D2D1_POINT_2F b,
                        const D2D1_GRADIENT_STOP* stops, UINT32 count) {
        winrt::com_ptr<ID2D1GradientStopCollection> coll;
        winrt::com_ptr<ID2D1LinearGradientBrush> br;
        if (SUCCEEDED(dc->CreateGradientStopCollection(stops, count,
                                                       coll.put()))) {
            dc->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(a, b), coll.get(),
                br.put());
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

    // Upper highlight
    {
        float sheenH = std::max(2.0f, std::min(h * 0.20f, 15.0f * s));
        D2D1_GRADIENT_STOP sheen[2] = {
            {0.0f, D2D1::ColorF(0.92f, 0.96f, 1.0f, dark ? 0.065f : 0.24f)},
            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
        };
        if (auto br = makeGrad(D2D1::Point2F(0, 0), D2D1::Point2F(0, sheenH),
                               sheen, 2)) {
            fillShape(br.get());
        }
    }

    // Lower reflection
    {
        float bounceH = std::max(2.0f, std::min(h * 0.16f, 12.0f * s));
        D2D1_GRADIENT_STOP bounce[2] = {
            {0.0f, D2D1::ColorF(0.76f, 0.88f, 1.0f, 0.0f)},
            {1.0f, D2D1::ColorF(0.76f, 0.88f, 1.0f, dark ? 0.055f : 0.12f)},
        };
        if (auto br = makeGrad(D2D1::Point2F(0, h - bounceH),
                               D2D1::Point2F(0, h), bounce, 2)) {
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
    mix(static_cast<uint32_t>(g_settings.glassRefraction));
    mix(static_cast<uint32_t>(g_settings.glassEdgeDepth));
    mix(static_cast<uint32_t>(g_settings.glassEdgeStrength));
    mix(static_cast<uint32_t>(std::lround(p.scale*100.f)));
    return h;
}

bool RenderLiquidGlassPlate(LiquidGlassPlate& plate,
                            const LiquidGlassStyleParams& p) {
    if (!g_gfx.compositor || !g_gfx.compGraphics || !g_gfx.d3dDevice ||
        !g_gfx.d3dContext || !g_liquidCapture.desktopTex ||
        p.widthPx < 2.0f || p.heightPx < 2.0f) {
        return false;
    }

    uint32_t styleSig = ComputeGlassStyleSignature(p);
    std::array<float, 5> curRect{p.screenX, p.screenY, p.widthPx, p.heightPx,
                                 p.cornerRadiusPx};
    if (!plate.dirty && plate.active && curRect == plate.lastRect &&
        plate.lastFrameId == g_liquidCapture.frameId &&
        plate.lastStyleSig == styleSig) {
        return true;
    }

    const float sigma=g_settings.liquidBlur*p.scale;
    const int pad=8+int(std::ceil(sigma*3));
    LONG left = static_cast<LONG>(std::floor(p.screenX));
    LONG top = static_cast<LONG>(std::floor(p.screenY));
    float fx = p.screenX - static_cast<float>(left);
    float fy = p.screenY - static_cast<float>(top);
    SIZE surfSz{std::max(1L, static_cast<LONG>(std::ceil(p.widthPx))),
                std::max(1L, static_cast<LONG>(std::ceil(p.heightPx)))};
    SIZE areaSz{surfSz.cx + 1 + 2 * pad, surfSz.cy + 1 + 2 * pad};
    RECT around{left - pad, top - pad, left - pad + areaSz.cx,
                top - pad + areaSz.cy};
    RECT valid{};
    if (!IntersectRect(&valid, &around, &g_liquidCapture.screenRect)) {
        return false;
    }

    D3D11_TEXTURE2D_DESC deskDesc{}, haveDesc{};
    g_liquidCapture.desktopTex->GetDesc(&deskDesc);
    if (plate.behindTex) {
        plate.behindTex->GetDesc(&haveDesc);
    }
    if (!plate.behindTex || haveDesc.Format != deskDesc.Format ||
        static_cast<LONG>(haveDesc.Width) < areaSz.cx ||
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
        if (FAILED(g_gfx.d3dDevice->CreateTexture2D(&td, nullptr,
                                                    plate.behindTex.put()))) {
            return false;
        }
    }

    {
        D2DMultithreadLock lock(g_gfx.d2dMultithread.get());
        D3D11_BOX box{
            static_cast<UINT>(valid.left - g_liquidCapture.screenRect.left),
            static_cast<UINT>(valid.top - g_liquidCapture.screenRect.top),
            0,
            static_cast<UINT>(valid.right - g_liquidCapture.screenRect.left),
            static_cast<UINT>(valid.bottom - g_liquidCapture.screenRect.top),
            1};
        g_gfx.d3dContext->CopySubresourceRegion(
            plate.behindTex.get(), 0,
            static_cast<UINT>(valid.left - around.left),
            static_cast<UINT>(valid.top - around.top), 0,
            g_liquidCapture.desktopTex.get(), 0, &box);
    }
    OffsetRect(&valid, -around.left, -around.top);

    // Ensure CompositionDrawingSurface & SpriteVisual
    if (!plate.surface) {
        plate.surface = CreateDrawingSurface(static_cast<float>(surfSz.cx),
                                             static_cast<float>(surfSz.cy));
        if (!plate.surface) {
            return false;
        }
        plate.surfaceSize = surfSz;
    } else if (plate.surfaceSize.cx != surfSz.cx ||
               plate.surfaceSize.cy != surfSz.cy) {
        auto interop = plate.surface.as<ICompositionDrawingSurfaceInteropLocal>();
        if (FAILED(interop->Resize(surfSz))) {
            plate.surface = CreateDrawingSurface(static_cast<float>(surfSz.cx),
                                                 static_cast<float>(surfSz.cy));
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
    if (FAILED(interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext),
                                  dc.put_void(), &offset)) ||
        !dc) {
        return false;
    }

    bool ok = false;
    try {
        dc->SetDpi(96.0f, 96.0f);
        if (!plate.behindBmp) {
            D2D1_BITMAP_PROPERTIES1 bp{
                {deskDesc.Format, D2D1_ALPHA_MODE_IGNORE},
                96.0f,
                96.0f,
                D2D1_BITMAP_OPTIONS_NONE,
                nullptr};
            winrt::check_hresult(dc->CreateBitmapFromDxgiSurface(
                plate.behindTex.as<IDXGISurface>().get(), &bp,
                plate.behindBmp.put()));
        }

        // Rebuild half-res 32-bit float refraction map only when geometry/settings change
        // (4x less CPU & GPU upload with identical smooth optical lens quality!)
        int mapW = std::max(2, static_cast<int>((areaSz.cx + 1) / 2));
        int mapH = std::max(2, static_cast<int>((areaSz.cy + 1) / 2));
        float invScaleX = static_cast<float>(mapW) / static_cast<float>(areaSz.cx);
        float invScaleY = static_cast<float>(mapH) / static_cast<float>(areaSz.cy);

        std::array<float, 11> mKey{
            static_cast<float>(mapW),
            static_cast<float>(mapH),
            (static_cast<float>(pad) + fx) * invScaleX,
            (static_cast<float>(pad) + fy) * invScaleY,
            p.widthPx * invScaleX,
            p.heightPx * invScaleY,
            p.cornerRadiusPx * invScaleX,
            p.scale * invScaleX,
            static_cast<float>(g_settings.glassRefraction),
            static_cast<float>(g_settings.glassEdgeDepth) * p.rimDepthMul,
            static_cast<float>(g_settings.glassEdgeStrength) * p.strengthMul};

        if (!plate.mapBmp || mKey != plate.mapKey) {
            plate.mapScale = BuildLiquidGlassMap(
                plate.mapPixels, mapW, mapH, mKey[2], mKey[3], mKey[4], mKey[5],
                mKey[6], mKey[7], p.rimDepthMul, p.strengthMul) /
                             std::max(invScaleX, 0.25f);
            if (!plate.mapBmp || plate.mapCap.cx < mapW ||
                plate.mapCap.cy < mapH) {
                plate.mapBmp = nullptr;
                plate.mapCap = {RoundUpAlign(mapW, 128),
                                RoundUpAlign(mapH, 64)};
                D2D1_BITMAP_PROPERTIES1 mp{
                    {DXGI_FORMAT_R32G32B32A32_FLOAT,
                     D2D1_ALPHA_MODE_PREMULTIPLIED},
                    96.0f,
                    96.0f,
                    D2D1_BITMAP_OPTIONS_NONE,
                    nullptr};
                winrt::check_hresult(dc->CreateBitmap(
                    D2D1::SizeU(static_cast<UINT32>(plate.mapCap.cx),
                                static_cast<UINT32>(plate.mapCap.cy)),
                    nullptr, 0, &mp, plate.mapBmp.put()));
            }
            D2D1_RECT_U dstU{0, 0, static_cast<UINT32>(mapW),
                             static_cast<UINT32>(mapH)};
            winrt::check_hresult(plate.mapBmp->CopyFromMemory(
                &dstU, plate.mapPixels.data(),
                static_cast<UINT32>(mapW) * 16u));
            plate.mapKey = mKey;
        }

        // Reuse cached D2D1 effects bound to this DeviceContext (zero per-frame CreateEffect churn!)
        if (plate.fxDc != dc.get() || !plate.fxCrop) {
            plate.ClearEffects();
            plate.fxDc = dc.get();
            winrt::check_hresult(
                dc->CreateEffect(kClsidD2D1Crop, plate.fxCrop.put()));
            winrt::check_hresult(
                dc->CreateEffect(kClsidD2D1Border, plate.fxBorder.put()));
            winrt::check_hresult(dc->CreateEffect(kClsidD2D12DAffineTransform,
                                                  plate.fxMapScale.put()));
            winrt::check_hresult(
                dc->CreateEffect(kClsidD2D1DisplacementMap, plate.fxDisp.put()));
            winrt::check_hresult(
                dc->CreateEffect(kClsidD2D1ColorMatrix, plate.fxSat.put()));

            SetD2DEffectVal(plate.fxCrop.get(), 1, static_cast<UINT32>(1));
            SetD2DEffectVal(plate.fxMapScale.get(),
                            D2D1_2DAFFINETRANSFORM_PROP_INTERPOLATION_MODE,
                            D2D1_2DAFFINETRANSFORM_INTERPOLATION_MODE_LINEAR);
            // Allow Direct2D to choose supported intermediate precision.
            SetD2DEffectVal(plate.fxDisp.get(), 1, static_cast<UINT32>(0));
            SetD2DEffectVal(plate.fxDisp.get(), 2, static_cast<UINT32>(1));
        }

        // 1. Crop valid on-screen pixels + Border clamp
        plate.fxCrop->SetInput(0, plate.behindBmp.get(), TRUE);
        D2D1_VECTOR_4F cropRect{static_cast<float>(valid.left),
                                static_cast<float>(valid.top),
                                static_cast<float>(valid.right),
                                static_cast<float>(valid.bottom)};
        SetD2DEffectVal(plate.fxCrop.get(), 0, cropRect);
        plate.fxBorder->SetInputEffect(0, plate.fxCrop.get(), TRUE);
        auto glassImg = GetD2DEffectOut(plate.fxBorder.get());

        if(sigma>0.f) {
            if(!plate.inputBlur)
                winrt::check_hresult(dc->CreateEffect(kGaussianBlurEffectId,plate.inputBlur.put()));
            plate.inputBlur->SetInput(0,glassImg.get(),TRUE);
            SetD2DEffectVal(plate.inputBlur.get(),0,sigma);
            SetD2DEffectVal(plate.inputBlur.get(),2,UINT32(1));
            glassImg=GetD2DEffectOut(plate.inputBlur.get());
        }
        // 2. Half-res 32-bit float optical refraction scaled smoothly 2x
        if (g_settings.glassEdgeStrength > 0) {
            plate.fxMapScale->SetInput(0, plate.mapBmp.get(), TRUE);
            D2D1::Matrix3x2F upMat = D2D1::Matrix3x2F::Scale(
                static_cast<float>(areaSz.cx) / static_cast<float>(mapW),
                static_cast<float>(areaSz.cy) / static_cast<float>(mapH));
            SetD2DEffectVal(plate.fxMapScale.get(),
                            D2D1_2DAFFINETRANSFORM_PROP_TRANSFORM_MATRIX, upMat);
            plate.fxDisp->SetInput(0, glassImg.get(), TRUE);
            plate.fxDisp->SetInputEffect(1, plate.fxMapScale.get(), TRUE);
            SetD2DEffectVal(plate.fxDisp.get(), 0, plate.mapScale);
            glassImg = GetD2DEffectOut(plate.fxDisp.get());
        }

        // 4. Color vibrancy & light transmission through glass
        {
            plate.fxSat->SetInput(0, glassImg.get(), TRUE);
            float sat = p.darkMode ? 1.20f : 1.14f;
            float gain = p.darkMode ? 1.02f : 1.04f;
            const float lw[3] = {0.2126f, 0.7152f, 0.0722f};
            D2D1_MATRIX_5X4_F cm{};
            for (int r = 0; r < 3; ++r) {
                for (int cIdx = 0; cIdx < 3; ++cIdx) {
                    cm.m[r][cIdx] =
                        ((1.0f - sat) * lw[r] + (r == cIdx ? sat : 0.0f)) *
                        gain;
                }
            }
            cm.m[3][3] = 1.0f;
            cm.m[4][0] = cm.m[4][1] = cm.m[4][2] = p.darkMode ? 0.004f : 0.012f;
            SetD2DEffectVal(plate.fxSat.get(), 0, cm);
            SetD2DEffectVal(plate.fxSat.get(), 2, static_cast<BOOL>(TRUE));
            glassImg = GetD2DEffectOut(plate.fxSat.get());
        }

        dc->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(offset.x), static_cast<float>(offset.y)));
        D2D1_RECT_F bounds =
            D2D1::RectF(0.0f, 0.0f, static_cast<float>(surfSz.cx),
                        static_cast<float>(surfSz.cy));
        dc->PushAxisAlignedClip(&bounds, D2D1_ANTIALIAS_MODE_ALIASED);
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));

        winrt::com_ptr<ID2D1RoundedRectangleGeometry> squircleClip;
        bool pushedLayer = false;
        if (p.cornerRadiusPx > 0.5f) {
            auto rr=D2D1::RoundedRect(D2D1::RectF(0,0,p.widthPx,p.heightPx),
                                      p.cornerRadiusPx,p.cornerRadiusPx);
            winrt::check_hresult(g_gfx.d2dFactory->CreateRoundedRectangleGeometry(&rr,squircleClip.put()));
            if (squircleClip) {
                dc->PushLayer(D2D1::LayerParameters(
                                  bounds, squircleClip.get(),
                                  D2D1_ANTIALIAS_MODE_PER_PRIMITIVE),
                              nullptr);
                pushedLayer = true;
            }
        }

        D2D1_RECT_F srcRect{static_cast<float>(pad) + fx,
                            static_cast<float>(pad) + fy,
                            static_cast<float>(pad) + fx + p.widthPx,
                            static_cast<float>(pad) + fy + p.heightPx};
        dc->DrawImage(glassImg.get(), nullptr, &srcRect,
                      D2D1_INTERPOLATION_MODE_LINEAR,
                      D2D1_COMPOSITE_MODE_SOURCE_COPY);

        DrawDeckGlassLighting(dc.get(), p, squircleClip.get());

        if (pushedLayer) {
            dc->PopLayer();
        }
        dc->PopAxisAlignedClip();
        ok = true;
    } catch (...) {
        plate.ClearEffects();
        static bool reported = false;
        if (!reported) Wh_Log(L"Glass effect error 0x%08X", unsigned(winrt::to_hresult()));
        reported = true;
        ok = false;
    }

    HRESULT endHr = interop->EndDraw();
    if (!ok || FAILED(endHr)) {
        return false;
    }
    plate.lastRect = curRect;
    plate.lastFrameId = g_liquidCapture.frameId;
    plate.lastStyleSig = styleSig;
    plate.lastDrawTick = GetTickCount64();
    plate.dirty = false;
    plate.active = true;
    return true;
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
        for (PCWSTR cand :
             {L"SF Pro Text", L"Segoe UI Variable Text", L"Segoe UI"}) {
            if (SUCCEEDED(coll->FindFamilyName(cand, &idx, &exists)) &&
                exists) {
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
    HRESULT hr = g_gfx.dwriteFactory->CreateTextFormat(
        ResolveFontFamily().c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL, sizePx, L"", fmt.put());
    if (FAILED(hr) || !fmt) {
        return res;
    }
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);

    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
    if (SUCCEEDED(g_gfx.dwriteFactory->CreateEllipsisTrimmingSign(
            fmt.get(), ellipsis.put()))) {
        fmt->SetTrimming(&trim, ellipsis.get());
    }

    winrt::com_ptr<IDWriteTextLayout> layout;
    hr = g_gfx.dwriteFactory->CreateTextLayout(
        text.data(), static_cast<UINT32>(text.size()), fmt.get(), maxWidthPx,
        sizePx * 2.0f, layout.put());
    if (FAILED(hr) || !layout) {
        return res;
    }

    DWRITE_TEXT_METRICS metrics{};
    if (FAILED(layout->GetMetrics(&metrics))) {
        return res;
    }

    res.widthPx = std::ceil(std::min(metrics.widthIncludingTrailingWhitespace,
                                     maxWidthPx)) +
                  2.0f;
    res.heightPx = std::ceil(metrics.height) + 2.0f;
    res.surface = CreateDrawingSurface(res.widthPx, res.heightPx);
    if (!res.surface) {
        return res;
    }

    DrawCompositionSurface(res.surface, [&](ID2D1DeviceContext* dc) {
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        if (SUCCEEDED(dc->CreateSolidColorBrush(color, brush.put()))) {
            dc->DrawTextLayout(D2D1::Point2F(1.0f, 1.0f), layout.get(),
                               brush.get());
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
    if (FAILED(conv->Initialize(src, GUID_WICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0.0f,
                                WICBitmapPaletteTypeCustom))) {
        return nullptr;
    }
    winrt::com_ptr<IWICBitmapSource> out;
    conv->QueryInterface(IID_PPV_ARGS(out.put()));
    return out;
}

uint32_t ReadBigEndian32(const BYTE* p) {
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}

int64_t IconSideRank(uint32_t side) {
    return side <= 1024 ? static_cast<int64_t>(side)
                        : -static_cast<int64_t>(side);
}

// Reads a native Apple .icns file and returns its largest embedded PNG (up to 1024px).
std::vector<BYTE> ExtractBestPngFromIcns(const std::wstring& path) {
    HANDLE hFile = CreateFileW(
        path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return {};
    }
    LARGE_INTEGER sz{};
    char magic[4]{};
    DWORD read = 0;
    if (!GetFileSizeEx(hFile, &sz) || sz.QuadPart < 8 ||
        sz.QuadPart > (64LL << 20) ||
        !ReadFile(hFile, magic, 4, &read, nullptr) || read != 4 ||
        memcmp(magic, "icns", 4) != 0) {
        CloseHandle(hFile);
        return {};
    }
    std::vector<BYTE> raw(static_cast<size_t>(sz.QuadPart));
    memcpy(raw.data(), magic, 4);
    DWORD rem = static_cast<DWORD>(raw.size() - 4);
    if (!ReadFile(hFile, raw.data() + 4, rem, &read, nullptr) || read != rem) {
        CloseHandle(hFile);
        return {};
    }
    CloseHandle(hFile);

    static constexpr BYTE kPngSig[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    size_t end = std::min<size_t>(raw.size(), ReadBigEndian32(&raw[4]));
    size_t bestOff = 0, bestLen = 0;
    int64_t bestRank = std::numeric_limits<int64_t>::min();

    for (size_t at = 8; at + 8 <= end;) {
        size_t len = ReadBigEndian32(&raw[at + 4]);
        if (len < 8 || len > end - at) {
            break;
        }
        size_t dataOff = at + 8;
        size_t dataLen = len - 8;
        at += len;
        if (dataLen < 24 || memcmp(raw.data() + dataOff, kPngSig, 8) != 0) {
            continue;
        }
        uint32_t side = std::max(ReadBigEndian32(&raw[dataOff + 16]),
                                 ReadBigEndian32(&raw[dataOff + 20]));
        if (!side) {
            continue;
        }
        int64_t rank = IconSideRank(side);
        if (rank > bestRank) {
            bestRank = rank;
            bestOff = dataOff;
            bestLen = dataLen;
        }
    }
    if (!bestLen) {
        return {};
    }
    return std::vector<BYTE>(raw.begin() + bestOff,
                             raw.begin() + bestOff + bestLen);
}

winrt::com_ptr<IWICBitmapSource> LoadWicBitmapFromFile(
    const std::wstring& path) {
    if (path.empty() || !g_gfx.wicFactory) {
        return nullptr;
    }
    DWORD attr = GetFileAttributesW(path.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY)) {
        return nullptr;
    }

    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICStream> memStream;
    std::vector<BYTE> icnsPng = ExtractBestPngFromIcns(path);
    if (!icnsPng.empty()) {
        if (FAILED(g_gfx.wicFactory->CreateStream(memStream.put())) ||
            FAILED(memStream->InitializeFromMemory(
                icnsPng.data(), static_cast<DWORD>(icnsPng.size()))) ||
            FAILED(g_gfx.wicFactory->CreateDecoderFromStream(
                memStream.get(), nullptr, WICDecodeMetadataCacheOnLoad,
                decoder.put()))) {
            return nullptr;
        }
    } else {
        if (FAILED(g_gfx.wicFactory->CreateDecoderFromFilename(
                path.c_str(), nullptr, GENERIC_READ,
                WICDecodeMetadataCacheOnLoad, decoder.put()))) {
            return nullptr;
        }
    }

    // Pick best-resolution frame for multi-frame .ico files.
    UINT frameCount = 0;
    UINT chosen = 0;
    if (SUCCEEDED(decoder->GetFrameCount(&frameCount)) && frameCount > 1) {
        int64_t bestRank = std::numeric_limits<int64_t>::min();
        for (UINT i = 0; i < std::min(frameCount, 32u); ++i) {
            winrt::com_ptr<IWICBitmapFrameDecode> cand;
            UINT w = 0, h = 0;
            if (SUCCEEDED(decoder->GetFrame(i, cand.put())) &&
                SUCCEEDED(cand->GetSize(&w, &h)) && w > 0 && h > 0) {
                int64_t rank = IconSideRank(std::max(w, h));
                if (rank > bestRank) {
                    bestRank = rank;
                    chosen = i;
                }
            }
        }
    }

    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(chosen, frame.put()))) {
        return nullptr;
    }
    return ConvertWicToPbgra(frame.get());
}

winrt::com_ptr<IWICBitmapSource> LoadWicBitmapFromHBitmap(HBITMAP hbmp) {
    if (!hbmp || !g_gfx.wicFactory) {
        return nullptr;
    }
    winrt::com_ptr<IWICBitmap> wicBmp;
    if (FAILED(g_gfx.wicFactory->CreateBitmapFromHBITMAP(
            hbmp, nullptr, WICBitmapUseAlpha, wicBmp.put()))) {
        return nullptr;
    }
    // Check if legacy 32-bit DIB has all-zero alpha channel; if so reload ignoring alpha.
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
                    if (FAILED(g_gfx.wicFactory->CreateBitmapFromHBITMAP(
                            hbmp, nullptr, WICBitmapIgnoreAlpha,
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

winrt::com_ptr<IWICBitmapSource> LoadShellItemIcon(IShellItem* item,
                                                   int sizePx = 256) {
    if (!item) {
        return nullptr;
    }
    winrt::com_ptr<IShellItemImageFactory> factory;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(factory.put())))) {
        return nullptr;
    }
    HBITMAP hbmp = nullptr;
    HRESULT hr = factory->GetImage(SIZE{sizePx, sizePx},
                                   SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK,
                                   &hbmp);
    if (FAILED(hr) || !hbmp) {
        return nullptr;
    }
    auto res = LoadWicBitmapFromHBitmap(hbmp);
    DeleteObject(hbmp);
    return res;
}

winrt::com_ptr<IWICBitmapSource> LoadIconFromPath(const std::wstring& path,
                                                  int sizePx = 256) {
    if (path.empty()) {
        return nullptr;
    }
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              IID_PPV_ARGS(item.put())))) {
        if (auto bmp = LoadShellItemIcon(item.get(), sizePx)) {
            return bmp;
        }
    }
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
                       SHGFI_ICON | SHGFI_LARGEICON) &&
        sfi.hIcon) {
        auto bmp = LoadWicBitmapFromHIcon(sfi.hIcon);
        DestroyIcon(sfi.hIcon);
        return bmp;
    }
    return nullptr;
}

winrt::com_ptr<IWICBitmapSource> LoadIconFromAumid(const std::wstring& aumid,
                                                   int sizePx = 256) {
    if (aumid.empty()) {
        return nullptr;
    }
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemInKnownFolder(kFolderIdAppsFolder, 0,
                                            aumid.c_str(),
                                            IID_PPV_ARGS(item.put())))) {
        return LoadShellItemIcon(item.get(), sizePx);
    }
    return nullptr;
}

winrt::com_ptr<IWICBitmapSource> LoadIconFromWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd) || IsHungAppWindow(hwnd)) {
        return nullptr;
    }
    HICON hicon = nullptr;
    DWORD_PTR result = 0;
    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &result) &&
        result) {
        hicon = reinterpret_cast<HICON>(result);
    }
    if (!hicon &&
        SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &result) &&
        result) {
        hicon = reinterpret_cast<HICON>(result);
    }
    if (!hicon) {
        hicon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    }
    if (!hicon) {
        return nullptr;
    }
    return LoadWicBitmapFromHIcon(hicon);
}

// 8-point alpha test: 4 corners inset 12% + 4 edge midpoints inset 4%.
// >= 7 points with alpha > 200 => full-bleed artwork (clip directly to squircle).

struct WindowIdentity {
    std::wstring aumid;
    std::wstring exePath;
    std::wstring normPath;
    std::wstring displayName;
    bool isExplorerCabinet = false;
};

struct TrackedWindow {
    HWND hwnd = nullptr;
    WindowIdentity id;
    bool minimized = false;
    bool active = false;
};

struct WindowTrackerState {
    winrt::com_ptr<IVirtualDesktopManager> vdm;
    std::unordered_map<HWND, WindowIdentity> identityCache;
    std::vector<HWINEVENTHOOK> hooks;
    UINT shellHookMsg = 0;
    bool shellHookRegistered = false;
    bool dirty = false;
    bool refreshScheduled = false;
    double lastRefreshTime = 0.0;
    HWND foregroundHwnd = nullptr;
};

WindowTrackerState g_tracker;
extern bool g_quitting;

void ScheduleWindowRefresh();
void ScheduleFullscreenCheck();
void OnWindowAttentionFlash(HWND hwnd);
void OnWindowForegroundChanged(HWND hwnd);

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
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                               reinterpret_cast<void**>(&trans), &transLen) &&
                trans && transLen >= sizeof(LangCp)) {
                swprintf_s(query, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                           trans[0].lang, trans[0].cp);
                PWSTR desc = nullptr;
                UINT descLen = 0;
                if (VerQueryValueW(buf.data(), query,
                                   reinterpret_cast<void**>(&desc), &descLen) &&
                    desc && descLen > 1 && *desc) {
                    return desc;
                }
            }
            PWSTR desc = nullptr;
            UINT descLen = 0;
            if (VerQueryValueW(
                    buf.data(), L"\\StringFileInfo\\040904b0\\FileDescription",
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
    if (SUCCEEDED(SHCreateItemInKnownFolder(kFolderIdAppsFolder, 0,
                                            aumid.c_str(),
                                            IID_PPV_ARGS(item.put())))) {
        PWSTR name = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
            name) {
            std::wstring out = name;
            CoTaskMemFree(name);
            return out;
        }
    }
    return {};
}

std::wstring GetWindowPropAumid(HWND hwnd) {
    winrt::com_ptr<IPropertyStore> ps;
    if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(ps.put()))) ||
        !ps) {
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
        if (GetApplicationUserModelId(hProc, &len, res.data()) ==
            ERROR_SUCCESS) {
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
    if (GetClassNameW(child, cls, ARRAYSIZE(cls)) &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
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
    EnumChildWindows(frameHwnd, FindCoreWindowChildProc,
                     reinterpret_cast<LPARAM>(&ctx));
    return ctx.foundPid;
}

WindowIdentity ResolveWindowIdentity(HWND hwnd) {
    if (auto it = g_tracker.identityCache.find(hwnd);
        it != g_tracker.identityCache.end()) {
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

    // Do not cache empty UWP ApplicationFrameWindow before its CoreWindow mounts.
    if (!(_wcsicmp(cls, L"ApplicationFrameWindow") == 0 && id.aumid.empty() &&
          targetPid == pid)) {
        g_tracker.identityCache[hwnd] = id;
    }
    return id;
}

void ShowInFileExplorer(const std::wstring& path) {
    if (path.empty()) {
        return;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) &&
        pidl) {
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
    HWND primary = (lastActive && IsWindow(lastActive))
                       ? lastActive
                       : (hwnds.empty() ? nullptr : hwnds.front());
    for (HWND h : hwnds) {
        if (h != primary && IsWindow(h)) {
            if (IsIconic(h)) {
                ShowWindow(h, SW_RESTORE);
            }
            SetWindowPos(h, HWND_TOP, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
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
    g_dock.modalActive = false;
    OnFinderBarMenuClosed();
    RequestAnimationFrame();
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
        ShellExecuteW(nullptr, L"open", selfPath, nullptr, nullptr,
                      SW_SHOWNORMAL);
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

    bool validHover =
        newRow >= 0 && newRow < static_cast<int>(popup.entries.size()) &&
        popup.entries[newRow].type != MenuEntry::Type::Separator &&
        popup.entries[newRow].enabled;

    if (validHover) {
        setRowHovered(newRow, true);
        if (popup.hoverVisual) {
            const float s = g_dock.scale;
            const float padX = 5.0f * s;
            const auto& rv = popup.rows[newRow];
            popup.hoverVisual.Offset({padX, rv.top, 0.0f});
            popup.hoverVisual.Size(
                {std::max(1.0f, popup.widthPx - padX * 2.0f), rv.height});
            popup.hoverVisual.IsVisible(true);
        }
    } else if (popup.hoverVisual) {
        popup.hoverVisual.IsVisible(false);
    }

    // Open or close submenu when hovering rows on main menu
    if (!popup.isSubmenu) {
        if (validHover &&
            popup.entries[newRow].type == MenuEntry::Type::Submenu &&
            !popup.entries[newRow].submenu.empty()) {
            if (popup.openSubForRow != newRow) {
                RECT rc{};
                GetWindowRect(popup.hwnd, &rc);
                POINT anchor{
                    rc.right - static_cast<LONG>(4.0f * g_dock.scale),
                    rc.top + static_cast<LONG>(popup.rows[newRow].top) -
                        static_cast<LONG>(6.0f * g_dock.scale)};
                popup.openSubForRow = newRow;
                OpenGlassMenuPopup(g_menus.subPopup,
                                   popup.entries[newRow].submenu, anchor, false,
                                   true);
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
        if (popup.entries[cur].type != MenuEntry::Type::Separator &&
            popup.entries[cur].enabled) {
            UpdateMenuHoverState(popup, cur);
            return;
        }
    }
}

LRESULT CALLBACK GlassMenuWndProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    try {
        GlassMenuPopup* popup =
            (hwnd == g_menus.subPopup.hwnd)
                ? &g_menus.subPopup
                : ((hwnd == g_menus.mainPopup.hwnd) ? &g_menus.mainPopup
                                                    : nullptr);

        switch (msg) {
            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE) {
                    HWND next = reinterpret_cast<HWND>(lParam);
                    if (next != g_menus.mainPopup.hwnd &&
                        next != g_menus.subPopup.hwnd) {
                        CloseAllMenus();
                    }
                }
                return 0;

            case WM_MOUSEMOVE:
                if (popup) {
                    float ly =
                        static_cast<float>(static_cast<short>(HIWORD(lParam)));
                    int hit = -1;
                    for (size_t i = 0; i < popup->rows.size(); ++i) {
                        if (ly >= popup->rows[i].top &&
                            ly < popup->rows[i].top + popup->rows[i].height) {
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
                    // Keep parent row highlighted while submenu is open
                    if (popup->isSubmenu || popup->openSubForRow == -1) {
                        UpdateMenuHoverState(*popup, -1);
                    }
                }
                return 0;

            case WM_LBUTTONUP:
                if (popup) {
                    float ly =
                        static_cast<float>(static_cast<short>(HIWORD(lParam)));
                    for (size_t i = 0; i < popup->rows.size(); ++i) {
                        if (ly >= popup->rows[i].top &&
                            ly < popup->rows[i].top + popup->rows[i].height) {
                            ActivateMenuEntry(*popup, static_cast<int>(i));
                            break;
                        }
                    }
                }
                return 0;

            case WM_KEYDOWN:
                if (popup) {
                    GlassMenuPopup& active =
                        (g_menus.subPopup.open && !popup->isSubmenu &&
                         g_menus.subPopup.hoveredRow >= 0)
                            ? g_menus.subPopup
                            : *popup;
                    if (wParam == VK_ESCAPE) {
                        CloseAllMenus();
                    } else if (wParam == VK_DOWN) {
                        StepMenuSelection(active, +1);
                    } else if (wParam == VK_UP) {
                        StepMenuSelection(active, -1);
                    } else if (wParam == VK_RIGHT && !active.isSubmenu &&
                               g_menus.subPopup.open) {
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
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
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
    const float corner = 10.0f * s;

    auto normalCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.94f)
                          : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.94f);
    auto disabledCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.36f)
                            : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.36f);
    auto shortcutCol = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.48f)
                            : D2D1::ColorF(0.08f, 0.08f, 0.10f, 0.48f);
    auto hoverCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f);
    auto hoverShortcutCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.80f);

    // Pre-render text surfaces and compute menu dimensions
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
        built[i].labelNorm = RenderTextSurface(
            mainText, fontSize, DWRITE_FONT_WEIGHT_NORMAL, col, 260.0f * s);
        maxTextW = std::max(maxTextW, built[i].labelNorm.widthPx);
        if (e.enabled) {
            built[i].labelHov = RenderTextSurface(
                mainText, fontSize, DWRITE_FONT_WEIGHT_NORMAL, hoverCol,
                260.0f * s);
        }
        if (!shortcutText.empty()) {
            D2D1_COLOR_F scol = e.enabled ? shortcutCol : disabledCol;
            built[i].shortcutNorm = RenderTextSurface(
                shortcutText, fontSize * 0.92f, DWRITE_FONT_WEIGHT_NORMAL, scol,
                140.0f * s);
            maxShortcutW =
                std::max(maxShortcutW, built[i].shortcutNorm.widthPx);
            if (e.enabled) {
                built[i].shortcutHov = RenderTextSurface(
                    shortcutText, fontSize * 0.92f, DWRITE_FONT_WEIGHT_NORMAL,
                    hoverShortcutCol, 140.0f * s);
            }
        }
        if (e.checked) {
            built[i].checkNorm = RenderTextSurface(
                L"\u2713", fontSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, col,
                24.0f * s);
            if (e.enabled) {
                built[i].checkHov = RenderTextSurface(
                    L"\u2713", fontSize, DWRITE_FONT_WEIGHT_SEMI_BOLD, hoverCol,
                    24.0f * s);
            }
        }
        if (e.type == MenuEntry::Type::Submenu) {
            built[i].arrowNorm = RenderTextSurface(
                L"\u203A", fontSize * 1.15f, DWRITE_FONT_WEIGHT_MEDIUM, col,
                24.0f * s);
            if (e.enabled) {
                built[i].arrowHov = RenderTextSurface(
                    L"\u203A", fontSize * 1.15f, DWRITE_FONT_WEIGHT_MEDIUM,
                    hoverCol, 24.0f * s);
            }
        }
    }
    float totalH = y + padV;
    float shortcutGap = (maxShortcutW > 0.0f) ? (18.0f * s + maxShortcutW) : 0.0f;
    float totalW = std::ceil(sidePad + checkCol + maxTextW +
                             std::max(arrowCol, shortcutGap) + sidePad);
    totalH = std::ceil(totalH);

    // Clamp menu position inside monitor rect
    const RECT& mr = g_dock.monitorRect;
    int px = anchorScreen.x;
    int py = alignAbove ? (anchorScreen.y - static_cast<int>(totalH))
                        : anchorScreen.y;
    if (isSubmenu && px + static_cast<int>(totalW) > mr.right - 6) {
        // Flip submenu to left side of parent menu
        RECT pr{};
        if (g_menus.mainPopup.hwnd && GetWindowRect(g_menus.mainPopup.hwnd, &pr)) {
            px = pr.left - static_cast<int>(totalW) + static_cast<int>(4.0f * s);
        }
    }
    px = std::clamp(px, static_cast<int>(mr.left + 6),
                    std::max(static_cast<int>(mr.left + 6),
                             static_cast<int>(mr.right - totalW - 6)));
    py = std::clamp(py, static_cast<int>(mr.top + 6),
                    std::max(static_cast<int>(mr.top + 6),
                             static_cast<int>(mr.bottom - totalH - 6)));

    DWORD exStyle = WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST |
                    WS_EX_TOOLWINDOW | (isSubmenu ? WS_EX_NOACTIVATE : 0);
    popup.hwnd = CreateWindowExW(exStyle, kMenuClassName, L"", WS_POPUP, px, py,
                                 static_cast<int>(totalW),
                                 static_cast<int>(totalH), nullptr, nullptr,
                                 hSelf, nullptr);
    if (!popup.hwnd) {
        return false;
    }
    SetLayeredWindowAttributes(popup.hwnd, 0, 255, LWA_ALPHA);
    const BOOL hostBackdropAttr = TRUE;
    DwmSetWindowAttribute(popup.hwnd, kDwmUseHostBackdropBrush,
                          &hostBackdropAttr, sizeof(hostBackdropAttr));

    auto& c = g_gfx.compositor;
    auto desktopInterop = c.as<ICompositorDesktopInteropLocal>();
    if (FAILED(desktopInterop->CreateDesktopWindowTarget(
            popup.hwnd, TRUE, winrt::put_abi(popup.target))) ||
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

    // Liquid Glass menu container
    popup.glassContainer = c.CreateContainerVisual();
    popup.glassContainer.Size({totalW, totalH});
    popup.glassClipGeom = c.CreatePathGeometry();
    if (auto path = MakeCompositionSquirclePath(0, 0, totalW, totalH, corner)) {
        popup.glassClipGeom.Path(path);
    }
    popup.glassContainer.Clip(c.CreateGeometricClip(popup.glassClipGeom));
    popup.root.Children().InsertAtTop(popup.glassContainer);

    // Blurred backdrop
    float blurPx = 16.f * s;
    auto backdropBrush = CreateLiquidGlassBackdropBrush(
        c, g_dock.hostBackdrop, blurPx, dark ? 1.50f : 1.35f);
    popup.backdropVisual = c.CreateSpriteVisual();
    popup.backdropVisual.Size({totalW, totalH});
    popup.backdropVisual.Brush(backdropBrush);
    popup.glassContainer.Children().InsertAtTop(popup.backdropVisual);

    // Smoked glass fill (high readability)
    popup.tintVisual = c.CreateSpriteVisual();
    popup.tintVisual.Size({totalW, totalH});
    popup.tintVisual.Brush(c.CreateColorBrush(
        dark ? winrt::Windows::UI::Color{184, 24, 24, 30}
             : winrt::Windows::UI::Color{198, 248, 248, 252}));
    popup.glassContainer.Children().InsertAtTop(popup.tintVisual);

    // Subtle top sheen
    auto sheenBrush = c.CreateLinearGradientBrush();
    sheenBrush.MappingMode(wuc::CompositionMappingMode::Absolute);
    sheenBrush.StartPoint({0.0f, 0.0f});
    sheenBrush.EndPoint({0.0f, totalH * 0.55f});
    sheenBrush.ColorStops().Append(c.CreateColorGradientStop(
        0.0f, winrt::Windows::UI::Color{static_cast<uint8_t>(dark ? 0x1E : 0x36),
                                        255, 255, 255}));
    sheenBrush.ColorStops().Append(
        c.CreateColorGradientStop(1.0f, winrt::Windows::UI::Color{0, 255, 255, 255}));
    popup.sheenVisual = c.CreateSpriteVisual();
    popup.sheenVisual.Size({totalW, totalH});
    popup.sheenVisual.Brush(sheenBrush);
    popup.glassContainer.Children().InsertAtTop(popup.sheenVisual);

    // Hover accent pill
    auto acc = GetAccentColor();
    popup.hoverVisual = c.CreateSpriteVisual();
    popup.hoverVisual.Brush(
        c.CreateColorBrush(winrt::Windows::UI::Color{230, acc.R, acc.G, acc.B}));
    auto hoverClip = c.CreateRoundedRectangleGeometry();
    hoverClip.Size({std::max(1.0f, totalW - 10.0f * s), rowH});
    hoverClip.CornerRadius({6.0f * s, 6.0f * s});
    popup.hoverVisual.Clip(c.CreateGeometricClip(hoverClip));
    popup.hoverVisual.IsVisible(false);
    popup.glassContainer.Children().InsertAtTop(popup.hoverVisual);

    // Row items layer
    popup.itemsLayer = c.CreateContainerVisual();
    popup.itemsLayer.Size({totalW, totalH});
    popup.glassContainer.Children().InsertAtTop(popup.itemsLayer);

    auto makeTextSprite = [&](const TextSurfaceResult& ts, float x, float yPos,
                              bool visible) -> wuc::SpriteVisual {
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
            rv.sepVisual.Brush(c.CreateColorBrush(
                dark ? winrt::Windows::UI::Color{44, 255, 255, 255}
                     : winrt::Windows::UI::Color{36, 0, 0, 0}));
            float lineH = std::max(1.0f, std::round(1.0f * s));
            rv.sepVisual.Offset({sidePad + 2.0f * s,
                                 b.top + (b.height - lineH) * 0.5f, 0.0f});
            rv.sepVisual.Size(
                {std::max(1.0f, totalW - (sidePad + 2.0f * s) * 2.0f), lineH});
            popup.itemsLayer.Children().InsertAtTop(rv.sepVisual);
            continue;
        }

        float textY = b.top + (b.height - b.labelNorm.heightPx) * 0.5f;
        rv.labelNormalVisual =
            makeTextSprite(b.labelNorm, sidePad + checkCol, textY, true);
        rv.labelHoverVisual =
            makeTextSprite(b.labelHov, sidePad + checkCol, textY, false);

        if (b.checkNorm.surface) {
            float cy = b.top + (b.height - b.checkNorm.heightPx) * 0.5f;
            rv.checkNormalVisual =
                makeTextSprite(b.checkNorm, sidePad + 2.0f * s, cy, true);
            rv.checkHoverVisual =
                makeTextSprite(b.checkHov, sidePad + 2.0f * s, cy, false);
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
        g_dock.modalActive = true;
        SetForegroundWindow(popup.hwnd);
        RequestAnimationFrame();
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

// Explorer-side lightweight tray forwarding hook (runs ONLY inside explorer.exe)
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
                DWORD n = std::min<DWORD>(cds->cbData,
                                          static_cast<DWORD>(sizeof(TrayIpcMsg)));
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
    return SendMessageTimeoutW(client, WM_COPYDATA, 0,
                               reinterpret_cast<LPARAM>(&cds),
                               SMTO_ABORTIFHUNG | SMTO_BLOCK, 800, &res) != 0;
}

DWORD WINAPI HostThreadProc(LPVOID) {
    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&HostThreadProc), &hSelf);

    bool attachedLate = false;
    for (int i = 0; i < 240; ++i) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid = 0;
        DWORD tid = tray ? GetWindowThreadProcessId(tray, &pid) : 0;
        if (tray && tid && pid == GetCurrentProcessId()) {
            g_shellTray = tray;
            g_hook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndProcHook, hSelf,
                                       tid);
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
        return std::find_if(cachedIcons.begin(), cachedIcons.end(),
                            [&](const CachedTrayIcon& e) {
                                if (tmHasGuid && e.hasGuid &&
                                    memcmp(&e.addMsg.nid.guidItem,
                                           &tm.nid.guidItem, sizeof(GUID)) == 0) {
                                    return true;
                                }
                                return e.addMsg.nid.hWnd == tm.nid.hWnd &&
                                       e.addMsg.nid.uID == tm.nid.uID;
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
                        d.dwState = (d.dwState & ~s.dwStateMask) |
                                    (s.dwState & s.dwStateMask);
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
        HWND client =
            FindWindowExW(HWND_MESSAGE, nullptr, kTrayClientClassName, nullptr);
        bool replayed = false;
        if (client && client != lastClient) {
            SendToClient(client, kTrayIpcHello, nullptr, 0);
            for (const auto& entry : cachedIcons) {
                if (WaitForSingleObject(g_stopEv, 0) == WAIT_OBJECT_0) {
                    break;
                }
                if (entry.hasAdd) {
                    SendToClient(client, kTrayIpcFwd, &entry.addMsg,
                                 sizeof(TrayIpcMsg));
                }
                if (entry.hasVersion) {
                    SendToClient(client, kTrayIpcFwd, &entry.verMsg,
                                 sizeof(TrayIpcMsg));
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
                SendToClient(client, kTrayIpcFwd, pkt.data(),
                             static_cast<DWORD>(pkt.size()));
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
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                         IID_PPV_ARGS(g_sysCom.mmEnum.put()));
    }
    if (!g_sysCom.mmEnum) {
        return nullptr;
    }
    winrt::com_ptr<IMMDevice> dev;
    if (FAILED(g_sysCom.mmEnum->GetDefaultAudioEndpoint(eRender, eConsole,
                                                        dev.put())) ||
        !dev) {
        return nullptr;
    }
    winrt::com_ptr<IAudioEndpointVolume> vol;
    dev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                  vol.put_void());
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
        st.volumePct =
            std::clamp(static_cast<int>(std::lround(scalar * 100.0f)), 0, 100);
    }
    if (SUCCEEDED(vol->GetMute(&mute))) {
        st.muted = (mute != FALSE);
    }
}

void SetSystemVolumePct(int pct) {
    pct = std::clamp(pct, 0, 100);
    if (auto vol = GetMasterAudioEndpoint()) {
        vol->SetMasterVolumeLevelScalar(static_cast<float>(pct) / 100.0f,
                                        nullptr);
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
        if (WlanOpenHandle(2, nullptr, &ver, &g_sysCom.wlanHandle) !=
            ERROR_SUCCESS) {
            g_sysCom.wlanHandle = nullptr;
        }
    }
    if (g_sysCom.wlanHandle) {
        PWLAN_INTERFACE_INFO_LIST list = nullptr;
        if (WlanEnumInterfaces(g_sysCom.wlanHandle, nullptr, &list) ==
                ERROR_SUCCESS &&
            list) {
            for (DWORD i = 0; i < list->dwNumberOfItems; ++i) {
                PWLAN_CONNECTION_ATTRIBUTES attr = nullptr;
                DWORD sz = 0;
                WLAN_OPCODE_VALUE_TYPE opType{};
                if (WlanQueryInterface(g_sysCom.wlanHandle,
                                       &list->InterfaceInfo[i].InterfaceGuid,
                                       wlan_intf_opcode_current_connection,
                                       nullptr, &sz,
                                       reinterpret_cast<PVOID*>(&attr),
                                       &opType) == ERROR_SUCCESS &&
                    attr) {
                    if (attr->isState == wlan_interface_state_connected) {
                        st.netKind = 1;
                        st.wifiSsid = Utf8BytesToWide(
                            reinterpret_cast<const char*>(
                                attr->wlanAssociationAttributes.dot11Ssid
                                    .ucSSID),
                            static_cast<int>(
                                attr->wlanAssociationAttributes.dot11Ssid
                                    .uSSIDLength));
                        st.wifiQuality = static_cast<int>(
                            attr->wlanAssociationAttributes.wlanSignalQuality);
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
            CoCreateInstance(__uuidof(NetworkListManager), nullptr, CLSCTX_ALL,
                             IID_PPV_ARGS(g_sysCom.nlm.put()));
        }
        if (g_sysCom.nlm) {
            NLM_CONNECTIVITY conn = NLM_CONNECTIVITY_DISCONNECTED;
            if (SUCCEEDED(g_sysCom.nlm->GetConnectivity(&conn)) &&
                conn != NLM_CONNECTIVITY_DISCONNECTED) {
                st.netKind = 2;
            }
        }
    }
}

bool GetPrimaryMonitorBrightness(int& outPct) {
    HMONITOR mon = GetPrimaryMonitor();
    DWORD count = 0;
    if (!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon, &count) ||
        count == 0) {
        return false;
    }
    std::vector<PHYSICAL_MONITOR> pms(count);
    if (!GetPhysicalMonitorsFromHMONITOR(mon, count, pms.data())) {
        return false;
    }
    DWORD mn = 0, cur = 0, mx = 100;
    bool ok = GetMonitorBrightness(pms[0].hPhysicalMonitor, &mn, &cur, &mx) &&
              mx > mn;
    if (ok) {
        outPct = std::clamp(
            static_cast<int>(std::lround(
                static_cast<double>(cur - mn) * 100.0 / (mx - mn))),
            0, 100);
    }
    DestroyPhysicalMonitors(count, pms.data());
    return ok;
}

bool SetPrimaryMonitorBrightness(int pct) {
    pct = std::clamp(pct, 0, 100);
    HMONITOR mon = GetPrimaryMonitor();
    DWORD count = 0;
    if (!mon || !GetNumberOfPhysicalMonitorsFromHMONITOR(mon, &count) ||
        count == 0) {
        return false;
    }
    std::vector<PHYSICAL_MONITOR> pms(count);
    if (!GetPhysicalMonitorsFromHMONITOR(mon, count, pms.data())) {
        return false;
    }
    bool ok = false;
    for (DWORD i = 0; i < count; ++i) {
        DWORD mn = 0, cur = 0, mx = 100;
        if (GetMonitorBrightness(pms[i].hPhysicalMonitor, &mn, &cur, &mx) &&
            mx > mn) {
            DWORD val = mn + static_cast<DWORD>(std::lround(
                                 (mx - mn) * (static_cast<double>(pct) / 100.0)));
            if (SetMonitorBrightness(pms[i].hPhysicalMonitor, val)) {
                ok = true;
            }
        }
    }
    DestroyPhysicalMonitors(count, pms.data());
    return ok;
}

void ToggleWindowsDarkModeLive() {
    bool newDark = !IsSystemDarkMode();
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            0, KEY_SET_VALUE, &hKey) == ERROR_SUCCESS) {
        DWORD val = newDark ? 0u : 1u;
        RegSetValueExW(hKey, L"AppsUseLightTheme", 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&val), sizeof(val));
        RegSetValueExW(hKey, L"SystemUsesLightTheme", 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&val), sizeof(val));
        RegCloseKey(hKey);
    }
    DWORD_PTR res = 0;
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                        reinterpret_cast<LPARAM>(L"ImmersiveColorSet"),
                        SMTO_ABORTIFHUNG, 150, &res);
}

std::wstring FormatMacClockString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    WCHAR dateBuf[64]{};
    WCHAR timeBuf[64]{};
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd MMM d", dateBuf,
                    ARRAYSIZE(dateBuf), nullptr);
    PCWSTR timeFmt =
        g_settings.finderBarShow24h
            ? (g_settings.finderBarShowSeconds ? L"HH:mm:ss" : L"HH:mm")
            : (g_settings.finderBarShowSeconds ? L"h:mm:ss tt" : L"h:mm tt");
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, timeFmt, timeBuf,
                    ARRAYSIZE(timeBuf));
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
    if (mods & kModCtrl) pushKey(VK_CONTROL, false);
    if (mods & kModShift) pushKey(VK_SHIFT, false);
    if (mods & kModAlt) pushKey(VK_MENU, false);
    if (mods & kModWin) pushKey(VK_LWIN, false);
    pushKey(vk, false);
    pushKey(vk, true);
    if (mods & kModWin) pushKey(VK_LWIN, true);
    if (mods & kModAlt) pushKey(VK_MENU, true);
    if (mods & kModShift) pushKey(VK_SHIFT, true);
    if (mods & kModCtrl) pushKey(VK_CONTROL, true);
    if (!seq.empty()) {
        SendInput(static_cast<UINT>(seq.size()), seq.data(), sizeof(INPUT));
    }
}

void SendShortcutToTarget(HWND target, BYTE mods, WORD vk, BYTE mods2 = 0,
                          WORD vk2 = 0) {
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
        // Win+Ctrl+V only exists on Windows 11 22H2 and newer.
        using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
        auto fn = reinterpret_cast<RtlGetVersionFn>(reinterpret_cast<void*>(
            GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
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
    if (!OpenProcessToken(GetCurrentProcess(),
                          TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok)) {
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
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
        _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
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

std::vector<MenuEntry> BuildEntriesFromHMenu(HMENU hMenu, HWND targetHwnd,
                                             int depth = 0) {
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
        mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU |
                    MIIM_STRING;
        WCHAR buf[256]{};
        mii.dwTypeData = buf;
        mii.cch = ARRAYSIZE(buf);
        if (!GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii)) {
            continue;
        }
        if (mii.fType & MFT_SEPARATOR) {
            if (!out.empty() && out.back().type != MenuEntry::Type::Separator) {
                out.push_back({MenuEntry::Type::Separator, L"", false, false,
                               nullptr, {}});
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
                out.push_back({MenuEntry::Type::Submenu, label, checked,
                               enabled, nullptr, std::move(sub)});
            }
        } else {
            UINT cmdId = mii.wID;
            out.push_back({MenuEntry::Type::Action, label, checked, enabled,
                           [targetHwnd, cmdId] {
                               if (IsWindow(targetHwnd)) {
                                   SetForegroundWindow(targetHwnd);
                                   PostMessageW(targetHwnd, WM_COMMAND, cmdId,
                                                0);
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

// GDI mode never needs a full-monitor texture or a Direct2D displacement effect.
// Cache the source coordinate and edge coverage for every output pixel.
struct SoftwareLens {
    int width=0, height=0;
    std::vector<UINT32> lookup, image;

    bool prepare(const std::vector<ControlLens>& shapes,int w,int h,float scale) {
        if (w<2 || h<2 || size_t(w)*h>12000000) return false;
        width=w;
        height=h;
        lookup.assign(size_t(w)*h,0u);
        image.assign(lookup.size(),0u);
        for (const auto& shape:shapes) {
            const auto r=shape.rect;
            float hw=(r.right-r.left)*.5f,hh=(r.bottom-r.top)*.5f;
            float rad=std::min({shape.radius,hw,hh});
            float band=std::min(std::min(hw,hh)*.83f,scale*g_settings.glassEdgeDepth);
            for (int y=std::max(0,int(r.top)); y<std::min(h,int(std::ceil(r.bottom))); ++y) {
                for (int x=std::max(0,int(r.left)); x<std::min(w,int(std::ceil(r.right))); ++x) {
                    float dx=x+.5f-r.left-hw,dy=y+.5f-r.top-hh;
                    float qx=std::abs(dx)-hw+rad,qy=std::abs(dy)-hh+rad;
                    float ox=std::max(0.f,qx),oy=std::max(0.f,qy);
                    float len=std::sqrt(ox*ox+oy*oy);
                    float depth=rad-len-std::min(0.f,std::max(qx,qy));
                    if (depth<=-.5f) continue;
                    UINT32 alpha=UINT32(255*std::clamp(depth+.5f,0.f,1.f)+.5f);
                    float u=band>0 ? std::clamp(1.f-depth/band,0.f,1.f) : 0.f;
                    float amount=band*ComputeRimShiftCurve(u)*g_settings.glassEdgeStrength*.01464f;
                    float nx=len>0 ? ox/len : float(qx>qy);
                    float ny=len>0 ? oy/len : float(qy>=qx);
                    int sx=std::clamp(int(std::lround(x-std::copysign(nx*amount,dx))),0,w-1);
                    int sy=std::clamp(int(std::lround(y-std::copysign(ny*amount,dy))),0,h-1);
                    lookup[size_t(y)*w+x]=(alpha<<24)|UINT32(sy*w+sx);
                }
            }
        }
        return true;
    }

    std::vector<UINT32> scratch,soft;
    bool apply(const std::vector<UINT32>& src,int radius) {
        if(!radius) return sample(src);
        if(src.size()!=lookup.size() || src.empty()) return false;
        scratch.resize(src.size()); soft.resize(src.size());
        auto pass=[&](const auto& from,auto& to,int lines,int length,int step,int pitch) {
            const int count=radius*2+1;
            for(int y=0;y<lines;++y) {
                int r=0,g=0,b=0;
                auto add=[&](int x,int sign) {
                    UINT32 p=from[y*pitch+std::clamp(x,0,length-1)*step];
                    r+=int((p>>16)&255)*sign; g+=int((p>>8)&255)*sign; b+=int(p&255)*sign;
                };
                for(int i=-radius;i<=radius;++i) add(i,1);
                for(int x=0;x<length;++x) {
                    to[y*pitch+x*step]=UINT32((r/count)<<16 | (g/count)<<8 | b/count);
                    add(x-radius,-1); add(x+radius+1,1);
                }
            }
        };
        pass(src,scratch,height,width,1,width);
        pass(scratch,soft,width,height,width,1);
        return sample(soft);
    }

    bool sample(const std::vector<UINT32>& pixels) {
        if (lookup.empty() || pixels.size()!=lookup.size()) return false;
        for (size_t i=0;i<lookup.size();++i) {
            UINT32 addr=lookup[i],a=addr>>24;
            if (!a) continue;
            UINT32 rgb=pixels[addr&0xffffffu];
            if (a==255) image[i]=rgb|0xff000000u;
            else {
                auto chan=[&](int n){return (((rgb>>n)&255u)*a+127u)/255u;};
                image[i]=(a<<24)|(chan(16)<<16)|(chan(8)<<8)|chan(0);
            }
        }
        return true;
    }
};

// One compositor backdrop per panel. The clip contains one figure per tile.
// Sliders, track progress and hover changes don't rebuild the mask.
struct ControlLensLayer {
    std::vector<ControlLens> shapes, clipped;
    std::vector<LiquidGlassPlate> plates;
    wuc::SpriteVisual frost{nullptr};
    wuc::ContainerVisual layer{nullptr};
    ULONGLONG last=0;
    uint64_t rendered=0;
    unsigned failedFrames=0;
    SoftwareLens software;
    wuc::CompositionDrawingSurface cpuSurface{nullptr};
    wuc::SpriteVisual cpuVisual{nullptr};

    void clear() {
        if (cpuVisual) {
            if (auto parent=cpuVisual.Parent()) parent.Children().Remove(cpuVisual);
            cpuVisual=nullptr;
        }
        cpuSurface=nullptr;
        software=SoftwareLens{};
        failedFrames=0;
        if (frost) {
            if (auto parent=frost.Parent()) parent.Children().Remove(frost);
            frost=nullptr;
        }
        if (layer) {
            layer.Children().RemoveAll();
            if (auto parent=layer.Parent()) parent.Children().Remove(layer);
            layer=nullptr;
        }
        plates.clear();
        shapes.clear();
        clipped.clear();
        last=rendered=0;
    }

    bool drawSoftware(wuc::ContainerVisual parent,wuc::Visual foreground) {
        auto& c=g_liquidCapture;
        if (c.gdiPixels.empty()) return false;
        if (software.lookup.empty() || software.width!=c.gdiWidth || software.height!=c.gdiHeight) {
            if (!software.prepare(shapes,c.gdiWidth,c.gdiHeight,g_dock.scale)) return false;
        }
        if (!software.apply(c.gdiPixels,int(std::lround(g_settings.liquidBlur*g_dock.scale)))) return false;
        if (!cpuSurface) {
            cpuSurface=CreateDrawingSurface(float(c.gdiWidth),float(c.gdiHeight));
            if (!cpuSurface) return false;
        }
        if (!cpuVisual) {
            auto& comp=g_gfx.compositor;
            auto v=comp.CreateSpriteVisual();
            v.Brush(comp.CreateSurfaceBrush(cpuSurface));
            v.Size(parent.Size());
            v.IsVisible(false);
            parent.Children().InsertBelow(v,foreground);
            cpuVisual=v;
        }
        bool ok=DrawCompositionSurface(cpuSurface,[&](ID2D1DeviceContext* dc) {
            auto props=D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
            winrt::com_ptr<ID2D1Bitmap1> bitmap;
            winrt::check_hresult(dc->CreateBitmap(
                D2D1::SizeU(UINT(c.gdiWidth),UINT(c.gdiHeight)),software.image.data(),
                UINT(c.gdiWidth)*4,&props,bitmap.put()));
            dc->DrawBitmap(bitmap.get(),nullptr,1.f,D2D1_INTERPOLATION_MODE_LINEAR,
                           nullptr,nullptr);
        });
        if (ok) {
            if (layer && !plates.empty()) {
                layer.Children().RemoveAll();
                layer.IsVisible(false);
                plates.clear();
            }
            if (frost) frost.IsVisible(false);
            cpuVisual.IsVisible(true);
        }
        return ok;
    }

    bool sameShape() const {
        if (shapes.size()!=clipped.size()) return false;
        for (size_t i=0;i<shapes.size();++i) {
            auto a=shapes[i], b=clipped[i];
            if (a.radius!=b.radius || a.rect.left!=b.rect.left || a.rect.top!=b.rect.top ||
                a.rect.right!=b.rect.right || a.rect.bottom!=b.rect.bottom) return false;
        }
        return true;
    }

    void updateFrost(wuc::ContainerVisual parent,wuc::Visual foreground) {
        auto& c=g_gfx.compositor;
        if (!frost) {
            frost=c.CreateSpriteVisual();
            frost.Size(parent.Size());
            frost.IsVisible(false);
            frost.Brush(CreateLiquidGlassBackdropBrush(
                c,g_dock.hostBackdrop,g_settings.blurRadius*g_dock.scale,
                g_settings.blurSaturation*.01f,g_settings.blurContrast*.01f));
            parent.Children().InsertBelow(frost,foreground);
        }
        winrt::com_ptr<ID2D1PathGeometry> path;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        winrt::check_hresult(g_gfx.d2dFactory->CreatePathGeometry(path.put()));
        winrt::check_hresult(path->Open(sink.put()));
        sink->SetFillMode(D2D1_FILL_MODE_WINDING);
        for (auto shape:shapes) {
            const auto& r=shape.rect;
            const float l=r.left,t=r.top,b=r.bottom,x=r.right;
            const float rad=std::min({shape.radius,(x-l)*.5f,(b-t)*.5f});
            const float k=.55228475f*rad;
            auto edge=[&](float x1,float y1,float x2,float y2,float x3,float y3) {
                sink->AddBezier(D2D1::BezierSegment(D2D1::Point2F(x1,y1),
                    D2D1::Point2F(x2,y2),D2D1::Point2F(x3,y3)));
            };
            sink->BeginFigure(D2D1::Point2F(l+rad,t),D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine(D2D1::Point2F(x-rad,t));
            edge(x-rad+k,t,x,t+rad-k,x,t+rad);
            sink->AddLine(D2D1::Point2F(x,b-rad));
            edge(x,b-rad+k,x-rad+k,b,x-rad,b);
            sink->AddLine(D2D1::Point2F(l+rad,b));
            edge(l+rad-k,b,l,b-rad+k,l,b-rad);
            sink->AddLine(D2D1::Point2F(l,t+rad));
            edge(l,t+rad-k,l+rad-k,t,l+rad,t);
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        }
        winrt::check_hresult(sink->Close());
        auto geometry=c.CreatePathGeometry();
        geometry.Path(wuc::CompositionPath(winrt::make<GlassPath>(path.get())));
        frost.Clip(c.CreateGeometricClip(geometry));
        frost.IsVisible(true);
    }

    void paint(wuc::ContainerVisual parent,wuc::Visual foreground,
               int screenX,int screenY,bool force) {
        if (!parent || !foreground || shapes.empty()) return;
        const bool changed=!sameShape();
        if (changed) {
            if (layer) layer.IsVisible(false);
            if (cpuVisual) cpuVisual.IsVisible(false);
            software.lookup.clear();
            try {
                updateFrost(parent,foreground);
            } catch (...) {
                if (frost) frost.IsVisible(false);
                Wh_Log(L"Panel blur unavailable (0x%08X)",unsigned(winrt::to_hresult()));
            }
            clipped=shapes;
            rendered=0;
        }
        if (!WantOpticalLiquidGlass() || !g_liquidCapture.frameId) return;
        if (!changed && !force && rendered==g_liquidCapture.frameId) return;
        const auto now=GetTickCount64();
        if (!changed && !force && now-last<1000u/g_settings.tileFps) return;
        last=now;
        if (g_liquidCapture.useGdi) {
            if (drawSoftware(parent,foreground)) rendered=g_liquidCapture.frameId;
            return;
        }
        if (!g_liquidCapture.desktopTex) return;

        if (!layer) {
            layer=g_gfx.compositor.CreateContainerVisual();
            parent.Children().InsertBelow(layer,foreground);
        }
        while (plates.size()>shapes.size()) {
            auto& p=plates.back();
            if (p.visual && p.visual.Parent()) layer.Children().Remove(p.visual);
            plates.pop_back();
        }
        plates.resize(shapes.size());
        bool complete=true;
        for (size_t i=0;i<shapes.size();++i) {
            auto r=shapes[i].rect;
            LiquidGlassStyleParams p{};
            p.screenX=screenX+r.left;
            p.screenY=screenY+r.top;
            p.widthPx=r.right-r.left;
            p.heightPx=r.bottom-r.top;
            p.cornerRadiusPx=shapes[i].radius;
            p.scale=g_dock.scale;
            p.strengthMul=1.464f;
            auto& plate=plates[i];
            bool ready=RenderLiquidGlassPlate(plate,p);
            if (!ready || !plate.visual) {
                if (plate.visual) plate.visual.IsVisible(false);
                complete=false;
                continue;
            }
            plate.visual.IsVisible(true);
            plate.visual.Offset({r.left,r.top,0.f});
            if (!plate.visual.Parent()) layer.Children().InsertAtTop(plate.visual);
        }
        if (frost) frost.IsVisible(!complete);
        layer.IsVisible(true);
        rendered=complete ? g_liquidCapture.frameId : 0;
        if (complete) failedFrames=0;
        else if (++failedFrames>=3) g_liquidCapture.unsupported=true;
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
    bool glassMaintenanceTimerActive = false;

    wuc::CompositionDrawingSurface fgSurface{nullptr};
    wuc::CompositionSurfaceBrush fgBrush{nullptr};
    wuc::SpriteVisual fgVisual{nullptr};
    SIZE fgSurfSize{};
    winrt::com_ptr<IDWriteTextFormat> fmtReg;
    winrt::com_ptr<IDWriteTextFormat> fmtBold;
    winrt::com_ptr<IDWriteTextFormat> fmtSmall;
    float cachedFmtScale = 0.0f;

    // Active foreground app info
    HWND activeHwnd = nullptr;
    DWORD activePid = 0;
    std::wstring activeExeName;
    std::wstring activeExePath;
    std::wstring activeAppName = L"File Explorer";
    bool isFinderActive = true;

    // Bar layout & interaction
    std::vector<BarSlot> slots;
    int hoveredSlotId = -1;
    int openSlotId = -1;
    bool trackingMouse = false;

    // System status
    SystemStatusSnapshot status;

    // Mirrored tray icons from explorer.exe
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

    // Hit rects inside Control Center
    float tapX=0, tapY=0, tapPhase=1.f;
    int brightnessPreview=-1;
    // Brightness/seek, volume, player, four mixer rows.
    float shownLevel[7]={-1,-1,-1,-1,-1,-1,-1};
    float targetLevel[7]={};
    float pressure[7]={};
    int mixerFirst=-1;
    D2D1_RECT_F rcWifi{}, rcNet{}, rcBt{};
    D2D1_RECT_F rcDarkMode{}, rcMaterial{}, rcFocus{};
    D2D1_RECT_F rcBrightTrack{}, rcVolTrack{}, rcVolMuteBtn{};
    D2D1_RECT_F rcPrev{}, rcPlay{}, rcNext{};
    D2D1_RECT_F rcShot{}, rcLock{}, rcTaskMgr{}, rcDesktop{}, rcSettings{};
    int draggingSlider = 0;  // 0 = none, 1 = brightness, 2 = volume, 3 = song
    D2D1_RECT_F rcSeek{-1,-1,-1,-1}, rcMixer{-1,-1,-1,-1};
    D2D1_RECT_F rcCardSeek{-1,-1,-1,-1}, rcAirPlay{-1,-1,-1,-1}, rcExtra[5]{};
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
HWND GlassPanelWindow() { return g_cc.open ? g_cc.hwnd : nullptr; }
TrayPopupState g_trayPop;
CalendarPopupState g_cal;

constexpr WCHAR kFinderBarClassName[] = L"LiquidDeckFinderBarWnd";
constexpr WCHAR kTopAppBarClassName[] = L"LiquidDeckTopAppBarWnd";
constexpr WCHAR kControlCenterClassName[] = L"LiquidDeckControlCenterWnd";
constexpr WCHAR kTrayPopupClassName[] = L"LiquidDeckTrayPopupWnd";
constexpr WCHAR kCalendarPopupClassName[] = L"LiquidDeckCalendarWnd";

void RenderFinderBar();
void CloseControlCenter();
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
    bool isDesktopOrExplorer =
        _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
        _wcsicmp(cls, L"CabinetWClass") == 0 ||
        _wcsicmp(cls, L"ExploreWClass") == 0;

    std::wstring exePath = GetProcessExePath(pid);
    std::wstring exeName;
    if (!exePath.empty()) {
        const wchar_t* fn = PathFindFileNameW(exePath.c_str());
        exeName = ToLower(fn ? fn : exePath);
    }
    if (exeName == L"explorer.exe" &&
        (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
         _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
         _wcsicmp(cls, L"NotifyIconOverflowWindow") == 0)) {
        return;
    }

    std::wstring appName;
    bool isFinder = isDesktopOrExplorer;
    if (isFinder) {
        appName = g_settings.finderBarDesktopName.empty()
                      ? L"File Explorer"
                      : g_settings.finderBarDesktopName;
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

    bool changed = (g_bar.activeHwnd != fg || g_bar.activeAppName != appName ||
                    g_bar.isFinderActive != isFinder);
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
    int prevNetKind = st.netKind;
    int prevWifiQ = st.wifiQuality;
    bool prevHasAudio = st.hasAudio;
    int prevVol = st.volumePct;
    bool prevMuted = st.muted;

    st.clockText = FormatMacClockString();

    SYSTEM_POWER_STATUS ps{};
    if (GetSystemPowerStatus(&ps) && ps.BatteryFlag != 128 &&
        ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100) {
        st.hasBattery = true;
        st.batteryPct = ps.BatteryLifePercent;
        st.batteryAc = (ps.ACLineStatus == 1);
        st.batteryCharging = (ps.BatteryFlag & 8) != 0;
        st.batteryRemainSec =
            (ps.BatteryLifeTime == static_cast<DWORD>(-1))
                ? -1
                : static_cast<int>(ps.BatteryLifeTime);
    } else {
        st.hasBattery = false;
    }

    if (forceFull || (st.pollCounter % 3) == 0) {
        PollNetworkStatus(st);
    }
    PollAudioStatus(st);
    if (forceFull || (st.pollCounter % 10) == 0) {
        int b = st.brightnessPct;
        if (GetPrimaryMonitorBrightness(b)) {
            st.hasBrightness = true;
            st.brightnessPct = b;
        }
    }
    st.pollCounter++;

    return forceFull || prevClock != st.clockText ||
           prevHasBat != st.hasBattery || prevBatPct != st.batteryPct ||
           prevBatChg != st.batteryCharging || prevBatAc != st.batteryAc ||
           prevNetKind != st.netKind || prevWifiQ != st.wifiQuality ||
           prevHasAudio != st.hasAudio || prevVol != st.volumePct ||
           prevMuted != st.muted;
}

void AppendKeyCmds(std::vector<MenuEntry>& out, const BarKeyCmd* cmds,
                   size_t count, HWND target) {
    for (size_t i = 0; i < count; ++i) {
        if (!cmds[i].label) {
            out.push_back({MenuEntry::Type::Separator, L"", false, false,
                           nullptr, {}});
            continue;
        }
        auto cmd = cmds[i];
        out.push_back({MenuEntry::Type::Action, cmd.label, false, true,
                       [target, cmd] {
                           SendShortcutToTarget(target, cmd.mods, cmd.vk,
                                                cmd.mods2, cmd.vk2);
                       },
                       {}});
    }
}

std::vector<MenuEntry> BuildLogoBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] {
        m.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
    };
    m.push_back({MenuEntry::Type::Action, L"About This PC", false, true,
                 [] { OpenShellUri(L"ms-settings:about"); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"System Settings\u2026", false, true,
                 [] { OpenShellUri(L"ms-settings:"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Microsoft Store\u2026", false, true,
                 [] { OpenShellUri(L"ms-windows-store:"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Desktop & Dock Settings\u2026",
                 false, true,
                 [] {
                     if (HWND dw = FindWindowW(L"WindhawkMacOS27DockWnd", nullptr)) {
                         PostMessageW(dw, g_msgOpenDockSettings, 0, 0);
                     } else {
                         OpenWindhawkUi();
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Windhawk Mod Settings\u2026",
                 false, true, [] { OpenWindhawkUi(); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Force Quit\u2026\tCtrl+Shift+Esc",
                 false, true, [] { OpenShellUri(L"taskmgr.exe"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Show Desktop\tWin+D", false, true,
                 [] { SendKeyCombo(kModWin, 'D'); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Sleep", false, true,
                 [] {
                     EnablePrivilege(SE_SHUTDOWN_NAME);
                     SetSuspendState(FALSE, FALSE, FALSE);
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Restart\u2026", false, true,
                 [] {
                     if (MessageBoxW(nullptr, L"Restart Windows now?",
                                     L"Restart",
                                     MB_OKCANCEL | MB_ICONQUESTION |
                                         MB_TOPMOST) == IDOK) {
                         EnablePrivilege(SE_SHUTDOWN_NAME);
                         ExitWindowsEx(EWX_REBOOT,
                                       SHTDN_REASON_MAJOR_OTHER |
                                           SHTDN_REASON_FLAG_PLANNED);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Shut Down\u2026", false, true,
                 [] {
                     if (MessageBoxW(nullptr, L"Shut down Windows now?",
                                     L"Shut Down",
                                     MB_OKCANCEL | MB_ICONQUESTION |
                                         MB_TOPMOST) == IDOK) {
                         EnablePrivilege(SE_SHUTDOWN_NAME);
                         ExitWindowsEx(EWX_SHUTDOWN | EWX_POWEROFF,
                                       SHTDN_REASON_MAJOR_OTHER |
                                           SHTDN_REASON_FLAG_PLANNED);
                     }
                 },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Lock Screen\tWin+L", false, true,
                 [] { LockWorkStation(); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Sign Out\u2026", false, true,
                 [] {
                     if (MessageBoxW(nullptr, L"Sign out of Windows now?",
                                     L"Sign Out",
                                     MB_OKCANCEL | MB_ICONQUESTION |
                                         MB_TOPMOST) == IDOK) {
                         ExitWindowsEx(EWX_LOGOFF, 0);
                     }
                 },
                 {}});
    return m;
}

std::vector<MenuEntry> BuildActiveAppBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] {
        m.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
    };
    const std::wstring name = g_bar.activeAppName;
    HWND target = g_bar.activeHwnd;
    DWORD pid = g_bar.activePid;
    std::wstring path = g_bar.activeExePath;

    if (g_bar.isFinderActive) {
        m.push_back({MenuEntry::Type::Action, L"New Explorer Window\tCtrl+N",
                     false, true, [] { OpenShellUri(L"explorer.exe"); }, {}});
        m.push_back({MenuEntry::Type::Action, L"Empty Trash\u2026", false,
                     IsRecycleBinNonEmpty(),
                     [] { SHEmptyRecycleBinW(nullptr, nullptr, 0); }, {}});
        sep();
        m.push_back({MenuEntry::Type::Action, L"Hide Others", false, true,
                     [pid] {
                         HideOthersCtx ctx{pid, GetCurrentProcessId()};
                         EnumWindows(HideOtherWindowsProc,
                                     reinterpret_cast<LPARAM>(&ctx));
                     },
                     {}});
        return m;
    }

    m.push_back({MenuEntry::Type::Action, L"Hide " + name, false, true,
                 [pid] {
                     for (HWND h : CollectWindowsForPid(pid)) {
                         ShowWindowAsync(h, SW_MINIMIZE);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Hide Others", false, true,
                 [pid] {
                     HideOthersCtx ctx{pid, GetCurrentProcessId()};
                     EnumWindows(HideOtherWindowsProc,
                                 reinterpret_cast<LPARAM>(&ctx));
                 },
                 {}});
    if (!path.empty()) {
        sep();
        m.push_back({MenuEntry::Type::Action, L"Show in File Explorer", false,
                     true, [path] { ShowInFileExplorer(path); }, {}});
    }
    sep();
    m.push_back({MenuEntry::Type::Action, L"Close Window\tAlt+F4", false,
                 target && IsWindow(target),
                 [target] {
                     if (IsWindow(target)) {
                         PostMessageW(target, WM_CLOSE, 0, 0);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Quit " + name, false, pid != 0,
                 [pid] {
                     for (HWND h : CollectWindowsForPid(pid)) {
                         PostMessageW(h, WM_CLOSE, 0, 0);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Force Quit " + name + L"\u2026",
                 false, pid != 0,
                 [pid] {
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
    auto sep = [&] {
        m.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
    };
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
    m.push_back({MenuEntry::Type::Action, L"Home", false, true,
                 [openKnown] { openKnown(FOLDERID_Profile); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Desktop", false, true,
                 [openKnown] { openKnown(FOLDERID_Desktop); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Documents", false, true,
                 [openKnown] { openKnown(FOLDERID_Documents); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Downloads", false, true,
                 [openKnown] { openKnown(FOLDERID_Downloads); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Pictures", false, true,
                 [openKnown] { openKnown(FOLDERID_Pictures); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Music", false, true,
                 [openKnown] { openKnown(FOLDERID_Music); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Videos", false, true,
                 [openKnown] { openKnown(FOLDERID_Videos); }, {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Computer (This PC)", false, true,
                 [] { OpenShellUri(L"shell:MyComputerFolder"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Network", false, true,
                 [] { OpenShellUri(L"shell:NetworkPlacesFolder"); }, {}});
    m.push_back({MenuEntry::Type::Action, L"Trash", false, true,
                 [] {
                     OpenShellUri(
                         L"shell:::{645FF040-5081-101B-9F08-00AA002F954E}");
                 },
                 {}});

    DWORD drives = GetLogicalDrives();
    std::vector<MenuEntry> driveSub;
    for (int i = 0; i < 26; ++i) {
        if (!(drives & (1u << i))) {
            continue;
        }
        WCHAR root[4] = {static_cast<WCHAR>(L'A' + i), L':', L'\\', 0};
        WCHAR vol[64]{};
        GetVolumeInformationW(root, vol, ARRAYSIZE(vol), nullptr, nullptr,
                              nullptr, nullptr, 0);
        std::wstring label = vol[0] ? (std::wstring(vol) + L" (" + root + L")")
                                    : std::wstring(root);
        std::wstring rootStr = root;
        driveSub.push_back({MenuEntry::Type::Action, label, false, true,
                            [rootStr] { OpenShellUri(rootStr.c_str()); }, {}});
    }
    if (!driveSub.empty()) {
        sep();
        m.push_back({MenuEntry::Type::Submenu, L"Drives", false, true, nullptr,
                     std::move(driveSub)});
    }
    return m;
}

std::vector<MenuEntry> BuildWindowBarMenu() {
    std::vector<MenuEntry> m;
    auto sep = [&] {
        m.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
    };
    HWND target = g_bar.activeHwnd;
    DWORD pid = g_bar.activePid;
    bool valid = target && IsWindow(target) && !g_bar.isFinderActive;
    bool zoomed = valid && IsZoomed(target);

    m.push_back({MenuEntry::Type::Action, L"Minimize", false, valid,
                 [target] {
                     if (IsWindow(target)) ShowWindowAsync(target, SW_MINIMIZE);
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, zoomed ? L"Restore" : L"Zoom", false,
                 valid,
                 [target, zoomed] {
                     if (IsWindow(target)) {
                         ShowWindowAsync(target,
                                         zoomed ? SW_RESTORE : SW_MAXIMIZE);
                     }
                 },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Center Window", false, valid,
                 [target] {
                     if (IsWindow(target) && !IsZoomed(target)) {
                         RECT wr{};
                         MONITORINFO mi{.cbSize = sizeof(mi)};
                         if (GetWindowRect(target, &wr) &&
                             GetMonitorInfoW(GetPrimaryMonitor(), &mi)) {
                             int w = wr.right - wr.left;
                             int h = wr.bottom - wr.top;
                             int x = mi.rcWork.left +
                                     ((mi.rcWork.right - mi.rcWork.left) - w) /
                                         2;
                             int y = mi.rcWork.top +
                                     ((mi.rcWork.bottom - mi.rcWork.top) - h) /
                                         2;
                             SetWindowPos(target, nullptr, x, y, 0, 0,
                                          SWP_NOSIZE | SWP_NOZORDER);
                         }
                     }
                 },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Tile Left\tWin+Left", false, valid,
                 [target] { SendShortcutToTarget(target, kModWin, VK_LEFT); },
                 {}});
    m.push_back({MenuEntry::Type::Action, L"Tile Right\tWin+Right", false,
                 valid,
                 [target] { SendShortcutToTarget(target, kModWin, VK_RIGHT); },
                 {}});
    sep();
    m.push_back({MenuEntry::Type::Action, L"Bring All to Front", false,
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
            m.push_back({MenuEntry::Type::Action, GetWindowDisplayTitle(w),
                         w == target, true, [w] { ActivateWindowForce(w); },
                         {}});
        }
    }
    return m;
}

bool IsBrowserExe(const std::wstring& exe) {
    return exe == L"chrome.exe" || exe == L"msedge.exe" ||
           exe == L"brave.exe" || exe == L"firefox.exe" ||
           exe == L"opera.exe" || exe == L"vivaldi.exe" ||
           exe == L"arc.exe" || exe == L"zen.exe";
}

bool IsCodeEditorExe(const std::wstring& exe) {
    return exe == L"code.exe" || exe == L"cursor.exe" ||
           exe == L"windsurf.exe" || exe == L"antigravity.exe";
}

std::vector<MenuEntry> BuildGlobalMenuByTitle(const std::wstring& title,
                                              HMENU win32Sub) {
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
                {L"New Private Window\tCtrl+Shift+N", kModCtrl | kModShift,
                 'N'},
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
                {L"Clear Browsing Data\u2026\tCtrl+Shift+Del",
                 kModCtrl | kModShift, VK_DELETE},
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
                {L"New Terminal\tCtrl+Shift+`", kModCtrl | kModShift,
                 VK_OEM_3},
                {L"Toggle Terminal\tCtrl+`", kModCtrl, VK_OEM_3},
                {L"Command Palette\tCtrl+Shift+P", kModCtrl | kModShift, 'P'},
            };
            AppendKeyCmds(m, k, ARRAYSIZE(k), target);
            return m;
        }
    }

    // Universal fallback menus (File / Edit / View / Help)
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
        m.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        m.push_back({MenuEntry::Type::Action, L"Liquid Deck Settings\u2026",
                     false, true, [] { OpenWindhawkUi(); }, {}});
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

void ProcessTrayIpcPacket(const BYTE* data, DWORD sz) {
    if (!data || sz < offsetof(TrayIpcMsg, nid) + 24) {
        return;
    }
    TrayIpcMsg msg{};
    memcpy(&msg, data, std::min<size_t>(sz, sizeof(msg)));
    if (msg.signature != 0x34753423u) {
        return;
    }
    HWND owner =
        reinterpret_cast<HWND>(static_cast<LONG_PTR>(static_cast<LONG>(
            msg.nid.hWnd)));
    if (!owner || !IsWindow(owner)) {
        return;
    }
    bool hasGuid = (msg.nid.uFlags & NIF_GUID) != 0;
    auto findIt = std::find_if(
        g_bar.trayIcons.begin(), g_bar.trayIcons.end(),
        [&](const MirroredTrayIcon& t) {
            if (hasGuid && t.hasGuid &&
                memcmp(&t.guid, &msg.nid.guidItem, sizeof(GUID)) == 0) {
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

    if (msg.message == NIM_ADD || msg.message == NIM_MODIFY ||
        msg.message == NIM_SETVERSION) {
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
            HICON raw = reinterpret_cast<HICON>(
                static_cast<LONG_PTR>(static_cast<LONG>(msg.nid.hIcon)));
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
            ProcessTrayIpcPacket(
                reinterpret_cast<const BYTE*>(cds->lpData), cds->cbData);
            return TRUE;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void DispatchTrayIconClick(const MirroredTrayIcon& ti, UINT mouseMsg,
                           POINT screenPt) {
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
            PostMessageW(ti.ownerHwnd, ti.callbackMsg, w,
                         MAKELPARAM(WM_CONTEXTMENU, ti.uID));
        } else if (mouseMsg == WM_LBUTTONUP) {
            PostMessageW(ti.ownerHwnd, ti.callbackMsg, w,
                         MAKELPARAM(NIN_SELECT, ti.uID));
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
                               wuc::SpriteVisual& uiVisual) {
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    const BOOL hb = TRUE;
    DwmSetWindowAttribute(hwnd, kDwmUseHostBackdropBrush, &hb, sizeof(hb));

    auto& c = g_gfx.compositor;
    auto desk = c.as<ICompositorDesktopInteropLocal>();
    if (FAILED(desk->CreateDesktopWindowTarget(hwnd, TRUE,
                                               winrt::put_abi(target))) ||
        !target) {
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

    if (hwnd!=g_cc.hwnd) {
        const bool dark=g_dock.darkMode;
        fallbackBackdrop=c.CreateSpriteVisual();
        fallbackBackdrop.Size({widthPx,heightPx});
        fallbackBackdrop.Brush(CreateLiquidGlassBackdropBrush(
            c,g_dock.hostBackdrop,16.f*g_dock.scale,dark ? 1.45f : 1.30f));
        glassContainer.Children().InsertAtTop(fallbackBackdrop);
        fallbackTint=c.CreateSpriteVisual();
        fallbackTint.Size({widthPx,heightPx});
        fallbackTint.Brush(c.CreateColorBrush(
            dark ? winrt::Windows::UI::Color{176,20,21,27}
                 : winrt::Windows::UI::Color{196,248,249,253}));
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

// Only the UI thread owns the presentation state and drawing resources.
struct AlbumArt {
    std::vector<BYTE> pixels;
    static constexpr UINT side = 128;
};

struct TrackInfo {
    std::wstring title, artist;
    std::shared_ptr<AlbumArt> art;
    bool playing = false, seekable = false;
    double position = 0, duration = 0;
    ULONGLONG sampled = 0;

    float progress() const {
        if (duration <= 0) return 0;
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

    // This worker belongs to the tool process. Bound waits on unresponsive
    // media apps so that unloading never needs to wait for a track change.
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

    std::shared_ptr<AlbumArt> ReadCover(
        const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& ref) {
        if (!ref) return {};
        auto stream = readResult(ref.OpenReadAsync());
        if (!stream || !stream.Size() || stream.Size() > 8 * 1024 * 1024) return {};
        UINT size = static_cast<UINT>(stream.Size());
        winrt::Windows::Storage::Streams::DataReader reader(stream.GetInputStreamAt(0));
        if (readResult(reader.LoadAsync(size)) != size) return {};
        std::vector<uint8_t> data(size);
        reader.ReadBytes(winrt::array_view<uint8_t>(data.data(), data.data()+size));

        winrt::com_ptr<IWICImagingFactory> factory;
        winrt::com_ptr<IWICStream> bytes;
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::com_ptr<IWICBitmapFrameDecode> image;
        winrt::com_ptr<IWICBitmapScaler> scaler;
        winrt::com_ptr<IWICFormatConverter> convert;
        const UINT n = AlbumArt::side;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                    CLSCTX_INPROC_SERVER, IID_PPV_ARGS(factory.put()))) ||
            FAILED(factory->CreateStream(bytes.put())) ||
            FAILED(bytes->InitializeFromMemory(data.data(),size)) ||
            FAILED(factory->CreateDecoderFromStream(bytes.get(),nullptr,
                       WICDecodeMetadataCacheOnDemand,decoder.put())) ||
            FAILED(decoder->GetFrame(0,image.put())) ||
            FAILED(factory->CreateBitmapScaler(scaler.put())) ||
            FAILED(scaler->Initialize(image.get(),n,n,WICBitmapInterpolationModeLinear)) ||
            FAILED(factory->CreateFormatConverter(convert.put())) ||
            FAILED(convert->Initialize(scaler.get(),GUID_WICPixelFormat32bppPBGRA,
                       WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)))
            return {};
        auto art = std::make_shared<AlbumArt>();
        art->pixels.resize(n*n*4);
        if (FAILED(convert->CopyPixels(nullptr,4*n,n*n*4,art->pixels.data()))) return {};
        return art;
    }

    void run() {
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
            try {
                if (!manager) manager = readResult(Manager::RequestAsync());
                if (manager) {
                    if (auto session = manager.GetCurrentSession()) {
                        const double wanted = seekTo.exchange(-1);
                        if (wanted >= 0) {
                            try {
                                auto tl = session.GetTimelineProperties();
                                readResult(session.TryChangePlaybackPositionAsync(
                                    tl.StartTime().count() + int64_t(wanted * 1e7)));
                                Sleep(250);
                            } catch (...) {}
                        }
                        auto info = session.GetPlaybackInfo();
                        next.seekable = info && info.Controls() &&
                                        info.Controls().IsPlaybackPositionEnabled();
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
                            } catch (...) {}
                            next.art = cached;
                        }
                        try {
                            if (auto timeline = session.GetTimelineProperties()) {
                                auto start = timeline.StartTime().count();
                                next.duration = (timeline.EndTime().count()-start)/1e7;
                                next.position = (timeline.Position().count()-start)/1e7;
                                if (next.playing) {
                                    double lag = (winrt::clock::now()-timeline.LastUpdatedTime()).count()/1e7;
                                    next.position += std::clamp(lag,0.0,86400.0);
                                }
                            }
                        } catch (...) {}
                    }
                }
            } catch (...) { manager = nullptr; }
            if (!stop.load() && active.load()) {
                next.sampled = GetTickCount64();
                {
                    std::lock_guard guard(lock);
                    latest = std::move(next);
                }
                PostMessageW(owner,kWmTrackChanged,0,0);
            }
            WaitForSingleObject(wake, 2000);
        }
    }

    static DWORD WINAPI ReadThread(void* context) {
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            try { static_cast<MediaFeed*>(context)->run(); } catch (...) {}
            winrt::uninit_apartment();
        } catch (...) {}
        return 0;
    }
#endif

    void setEnabled(bool enabled) {
        active.store(enabled);
#if defined(ISLANDS_MEDIA)
        if (enabled && !worker) {
            owner = g_bar.hwnd;
            if (!wake) wake = CreateEventW(nullptr,FALSE,FALSE,nullptr);
            if (wake) worker = CreateThread(nullptr,0,ReadThread,this,0,nullptr);
            return;
        }
#endif
        if (wake) SetEvent(wake);
        if (!enabled) {
            std::lock_guard guard(lock);
            latest = {};
        }
    }

    void shutdown() {
        stop.store(true);
        if (wake) SetEvent(wake);
        if (worker) {
            WaitForSingleObject(worker, INFINITE);
            CloseHandle(worker);
            worker = nullptr;
        }
        if (wake) CloseHandle(wake);
        wake = nullptr;
    }
};

MediaFeed mediaFeed;
constexpr UINT_PTR kCenterMotionTimer=53,kCenterActionTimer=54;
constexpr UINT kCenterAction=WM_APP+119,kDismissCenter=WM_APP+120;
constexpr WCHAR kCenterShadeClass[]=L"LiquidDeckShade";
struct CenterMotion {
    bool running=false, closing=false, armed=false, pending=false;
    float visible=1.f, start=0.f;
    ULONGLONG began=0,last=0,tap=0;
    LPARAM point=0;
    int shadeAlpha=-1;
    bool pointerPending=false;
    float pointerX=0,pointerY=0;
    ULONGLONG brightnessWrite=0;
};
CenterMotion centerMotion;
bool centerSwitching=false;
bool RequestCenterFrame() {
    auto& m=centerMotion;
    if (!m.armed && g_cc.open && g_cc.hwnd && g_settings.centerAnimations) {
        m.last=GetTickCount64();
        m.armed=SetTimer(g_cc.hwnd,kCenterMotionTimer,15,nullptr)!=0;
    }
    return m.armed;
}
TrackInfo shownTrack;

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
        double n=0;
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
        if (k==L'C' || (error && (digit || k==L'.' || k==8))) *this = PocketCalc{};
        if (error || k==L'C') return;
        if (digit || k==L'.') {
            if (replace) entry=L"0";
            replace=waiting=false;
            if (k==L'.' && entry.find(L'.')!=std::wstring::npos) return;
            if (digit && (entry==L"0" || entry==L"-0")) entry.pop_back();
            if (entry.size()<14) entry+=k;
            return;
        }
        if (k==8) {
            if (waiting) return;
            if (replace || entry.size()<2) entry=L"0";
            else entry.pop_back();
            if (entry==L"-") entry=L"0";
            replace=false;
            return;
        }
        if (k==L'~') {
            if (waiting) { entry=L"0"; waiting=replace=false; }
            if (entry.front()==L'-') entry.erase(0,1);
            else entry.insert(0,1,L'-');
            if (entry==L"-0") replace=false;
            return;
        }
        double n=value();
        if (k==L'%') {
            if (!waiting) result((op==L'+' || op==L'-') ? left*(n/100) : n/100);
            return;
        }
        if (k!=L'+' && k!=L'-' && k!=L'*' && k!=L'/' && k!=L'=') return;
        if (op && !waiting) {
            if (op==L'/' && n==0) {
                entry=L"Error"; error=true; return;
            }
            n = op==L'+' ? left+n : op==L'-' ? left-n : op==L'*' ? left*n : left/n;
        }
        left=n;
        result(n);
        op = k==L'=' ? 0 : k;
        waiting = op!=0;
    }
};
constexpr wchar_t kCalcKeys[] = L"C~%/789*456-123+0.\b=";
constexpr const wchar_t* kCalcNames[] = {
    L"AC", L"±", L"%", L"÷", L"7", L"8", L"9", L"×",
    L"4", L"5", L"6", L"−", L"1", L"2", L"3", L"+",
    L"0", L".", L"⌫", L"="
};

enum class CenterPage { Home, Mixer, Calculator };
struct AppVolume {
    winrt::com_ptr<ID2D1Bitmap> cachedIcon;
    winrt::com_ptr<ISimpleAudioVolume> control;
    winrt::com_ptr<IWICBitmapSource> icon;
    std::wstring label;
    float level=0;
    BOOL muted=FALSE;
    bool active=false;
    bool read() {
        return control && SUCCEEDED(control->GetMasterVolume(&level)) &&
               SUCCEEDED(control->GetMute(&muted));
    }
};
struct PanelTools {
    // Device resources are local to this popup and released on close.
    struct Font {
        float px;
        bool glyph,bold;
        winrt::com_ptr<IDWriteTextFormat> face;
    };
    std::vector<Font> fonts;
    std::shared_ptr<AlbumArt> coverSource;
    winrt::com_ptr<ID2D1Bitmap1> coverBitmap;
    CenterPage page = CenterPage::Home;
    PocketCalc calc;
    std::vector<AppVolume> apps;
    D2D1_RECT_F back{}, resetVolume{}, refresh{}, prev{}, next{}, keys[20]{}, mute[4]{}, track[4]{};
    int first=0, drag=-1, hover=-1;
    bool failed=false;
    ULONGLONG messageUntil=0;
    std::wstring message;

    void scan() {
        messageUntil=0;
        first=0;
        drag=-1;
        apps.clear();
        failed=true;
        if (!g_sysCom.mmEnum) GetMasterAudioEndpoint();
        winrt::com_ptr<IMMDevice> device;
        winrt::com_ptr<IAudioSessionManager2> manager;
        winrt::com_ptr<IAudioSessionEnumerator> sessions;
        int count=0;
        if (!g_sysCom.mmEnum ||
            FAILED(g_sysCom.mmEnum->GetDefaultAudioEndpoint(eRender,eConsole,device.put())) ||
            !device || FAILED(device->Activate(__uuidof(IAudioSessionManager2),CLSCTX_ALL,
                                               nullptr,manager.put_void())) ||
            !manager || FAILED(manager->GetSessionEnumerator(sessions.put())) ||
            !sessions || FAILED(sessions->GetCount(&count))) return;
        failed=false;
        for (int i=0;i<count;++i) {
            winrt::com_ptr<IAudioSessionControl> session;
            winrt::com_ptr<IAudioSessionControl2> details;
            AudioSessionState state{};
            AppVolume item;
            if (FAILED(sessions->GetSession(i,session.put())) || !session ||
                FAILED(session->GetState(&state)) || state==AudioSessionStateExpired ||
                FAILED(session->QueryInterface(__uuidof(IAudioSessionControl2),details.put_void())) ||
                FAILED(session->QueryInterface(__uuidof(ISimpleAudioVolume),item.control.put_void())) ||
                !item.read()) continue;
            item.active=state==AudioSessionStateActive;
            DWORD pid=0;
            details->GetProcessId(&pid);
            auto path=GetProcessExePath(pid);
            if (details->IsSystemSoundsSession()==S_OK) item.label=L"System sounds";
            else if (!path.empty()) {
                item.label=PathFindFileNameW(path.c_str());
                if (item.label.size()>4 && !_wcsicmp(item.label.c_str()+item.label.size()-4,L".exe"))
                    item.label.resize(item.label.size()-4);
                item.icon=LoadIconFromPath(path,48);
            } else {
                LPWSTR name=nullptr;
                session->GetDisplayName(&name);
                if (name && *name && *name!=L'@') item.label=name;
                CoTaskMemFree(name);
            }
            if (item.label.empty()) item.label=L"App "+std::to_wstring(pid);
            apps.push_back(std::move(item));
        }
        std::stable_sort(apps.begin(),apps.end(),[](const auto& a,const auto& b){
            return a.active>b.active;
        });
    }
    void resetAllVolumes() {
        const int previous=first;
        scan();
        if (!apps.empty()) first=std::min(previous,4*((int(apps.size())-1)/4));
        int ok=0;
        for (auto& app:apps) {
            // ISimpleAudioVolume is scoped to a session, never to the device.
            if (SUCCEEDED(app.control->SetMasterVolume(1.f,nullptr)) &&
                app.read() && app.level>=.999f) ++ok;
            else failed=true;
        }
        if (apps.empty()) message=failed ? L"Output unavailable" : L"No sessions";
        else if (failed) message=std::to_wstring(ok)+L" of "+
            std::to_wstring(apps.size())+L" at 100%";
        else message=L"Volumes at 100%";
        messageUntil=GetTickCount64()+2200;
    }
    int visible() const { return std::clamp(int(apps.size())-first,0,4); }
    void readLevels() {
        for (int i=0;i<visible();++i)
            if (i!=drag && !apps[first+i].read()) failed=true;
    }
    void slide(float x) {
        if (drag<0 || drag>=visible()) return;
        messageUntil=0;
        auto& a=apps[first+drag];
        auto r=track[drag];
        float v=std::clamp((x-r.left)/std::max(1.f,r.right-r.left),0.f,1.f);
        if (v==a.level && (!a.muted || v==0)) return;
        if (FAILED(a.control->SetMasterVolume(v,nullptr))) { failed=true; return; }
        a.level=v;
        if (v>0 && a.muted && SUCCEEDED(a.control->SetMute(FALSE,nullptr))) a.muted=FALSE;
    }
    int hit(float x,float y) const {
        auto inside=[&](const D2D1_RECT_F& r){return PointInRectF(r,x,y);};
        if (inside(back)) return 1;
        if (page==CenterPage::Calculator) {
            for(int i=0;i<20;++i) if(inside(keys[i])) return 10+i;
        } else if (page==CenterPage::Mixer) {
            if (inside(resetVolume)) return 2;
            if (inside(refresh)) return 5;
            if (first>0 && inside(prev)) return 3;
            if (first+4<int(apps.size()) && inside(next)) return 4;
            for(int i=0;i<visible();++i) {
                if(inside(mute[i])) return 30+i;
                if(inside(track[i])) return 40+i;
            }
        }
        return -1;
    }
};
PanelTools centerTools;

void RenderControlCenter() {
    if (!g_cc.open || !g_cc.uiSurface || !g_gfx.dwriteFactory) return;
    const auto& layout = g_cc.layout;
    const float s = layout.scale;
    const bool dark = true;
    const auto ink = dark ? D2D1::ColorF(1.f,1.f,1.f,.98f)
                          : D2D1::ColorF(.05f,.06f,.12f,.97f);
    const auto muted = dark ? D2D1::ColorF(.94f,.96f,1.f,.80f)
                            : D2D1::ColorF(.08f,.10f,.16f,.72f);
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
    state.rcSeek = {-1,-1,-1,-1};
    state.rcBrightTrack = {-1,-1,-1,-1};
    state.rcVolMuteBtn = {-1,-1,-1,-1};
    state.rcMixer = layout.mixer;
    state.rcCardSeek = {-1,-1,-1,-1};
    state.rcAirPlay = {-1,-1,-1,-1};
    for (int i = 0; i < 5; ++i)
        state.rcExtra[i] = (layout.vertical || i==4) ? layout.extra[i]
                                           : D2D1_RECT_F{-1,-1,-1,-1};
    panelLenses.shapes.clear();
    if (!PanelGlassOnly())
        panelLenses.shapes.push_back({{0,0,layout.width,layout.height},18.f*s});

    DrawCompositionSurface(state.uiSurface,[&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1SolidColorBrush> brush;
        if (FAILED(dc->CreateSolidColorBrush(ink,brush.put()))) return;
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        auto format = [&](float size, bool glyph, bool bold) {
            winrt::com_ptr<IDWriteTextFormat> f;
            auto& fonts=centerTools.fonts;
            for (const auto& entry:fonts) {
                if (entry.px==size*s && entry.glyph==glyph && entry.bold==bold) {
                    f=entry.face;
                    break;
                }
            }
            if (!f) {
            g_gfx.dwriteFactory->CreateTextFormat(
                glyph ? L"Segoe MDL2 Assets" : ResolveFontFamily().c_str(),
                nullptr, bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,
                size*s,L"en-us",f.put());
            if (f && fonts.size()<20) fonts.push_back({size*s,glyph,bold,f});
            }
            if (f) {
                f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                f->SetTextAlignment(glyph ? DWRITE_TEXT_ALIGNMENT_CENTER :
                                            DWRITE_TEXT_ALIGNMENT_LEADING);
                f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            }
            return f;
        };
        auto title = format(12.5f,false,true);
        auto sub = format(10.8f,false,false);
        auto icon = format(float(g_settings.iconSize)+2,true,false);
        auto key = format(16,true,false);
        auto text = [&](const std::wstring& str, IDWriteTextFormat* f,
                        D2D1_RECT_F r, D2D1_COLOR_F color) {
            if (!f || str.empty() || r.right <= r.left || r.bottom <= r.top) return;
            brush->SetColor(color);
            dc->DrawText(str.c_str(),UINT32(str.size()),f,r,brush.get(),
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
        };
        auto fill = [&](D2D1_RECT_F r, float radius, D2D1_COLOR_F color) {
            if (r.right <= r.left || r.bottom <= r.top) return;
            brush->SetColor(color);
            dc->FillRoundedRectangle(D2D1::RoundedRect(r,radius,radius),brush.get());
        };
        auto tile = [&](D2D1_RECT_F r, int zone, bool player = false) {
            float limit = .5f * std::min(r.right-r.left,r.bottom-r.top);
            float radius = std::min(limit, s*float(player ? g_settings.mediaRadius :
                                                            g_settings.tileRadius));
            if (!player && (layout.vertical ||
                            g_settings.controlShape == ControlShape::Pill))
                radius = limit;
            else if (!player && g_settings.controlShape == ControlShape::Square)
                radius = std::min(5*s,limit);
            if (PanelGlassOnly()) panelLenses.shapes.push_back({r,radius});
            const bool hot = zone>0 && zone==state.hoverZone;
            float sheen = g_settings.pureBlur ? 0.f : .045f;
            fill(r,radius,D2D1::ColorF(1,1,1,hot ? .19f : sheen));
            float alpha=g_settings.controlDarkness*.01f;
            if (!g_settings.pureBlur) alpha=1.f-(1.f-alpha)*(1.f-g_settings.liquidBlack*.01f);
            fill(r,radius,D2D1::ColorF(0,0,0,alpha));
        };
        const auto& status = g_bar.status;
        bool wifi = status.netKind == 1;
        D2D1_COLOR_F white = D2D1::ColorF(1,1,1,1);
        winrt::com_ptr<ID2D1StrokeStyle1> roundStroke;
        {
            D2D1_STROKE_STYLE_PROPERTIES1 sp{};
            sp.startCap = sp.endCap = sp.dashCap = D2D1_CAP_STYLE_ROUND;
            sp.lineJoin = D2D1_LINE_JOIN_ROUND;
            sp.miterLimit = 10.f;
            g_gfx.d2dFactory->CreateStrokeStyle(&sp,nullptr,0,roundStroke.put());
        }
        // Draws a vector icon centered in `where`, `size` DIP wide.
        auto paintIcon = [&](Ico id, D2D1_RECT_F where, float size,
                             D2D1_COLOR_F color, float dx, float dy) {
            if (state.tapPhase<1 && PointInRectF(where,state.tapX,state.tapY))
                size*=1.f-.17f*std::sin(3.14159265f*state.tapPhase);
            const float k = size*s/24.f;
            const float cx = (where.left+where.right)*.5f + dx;
            const float cy = (where.top+where.bottom)*.5f + dy;
            auto point = [&](const float* p) {
                return D2D1::Point2F(cx+(p[0]-12)*k, cy+(p[1]-12)*k);
            };
            brush->SetColor(color);
            const float* p = kIconData[int(id)];
            while (*p >= 0) {
                const int type = int(p[0]), count = int(p[2]);
                const float width = p[1];
                p += 3;
                if (type == 2) {
                    dc->FillEllipse(D2D1::Ellipse(point(p),width*k,width*k),
                                    brush.get());
                } else {
                    winrt::com_ptr<ID2D1PathGeometry> path;
                    winrt::com_ptr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(path.put())) &&
                        SUCCEEDED(path->Open(sink.put()))) {
                        sink->SetFillMode(D2D1_FILL_MODE_WINDING);
                        sink->BeginFigure(point(p), type == 0
                            ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
                        for (int i = 1; i < count; ++i) sink->AddLine(point(p+2*i));
                        sink->EndFigure(type == 0 ? D2D1_FIGURE_END_CLOSED
                                                  : D2D1_FIGURE_END_OPEN);
                        if (SUCCEEDED(sink->Close())) {
                            if (type == 0) dc->FillGeometry(path.get(),brush.get());
                            else dc->DrawGeometry(path.get(),brush.get(),width*k,
                                                  roundStroke.get());
                        }
                    }
                }
                p += 2*count;
            }
        };
        auto vicon = [&](Ico id, D2D1_RECT_F where, float size, D2D1_COLOR_F color) {
            paintIcon(id,where,size,color,0,0);
        };
        auto follow=[&](int i,float value,bool held) {
            value=std::clamp(value,0.f,1.f);
            state.targetLevel[i]=value;
            float& shown=state.shownLevel[i];
            if (shown<0.f || std::abs(shown-value)<.001f) shown=value;
            if (!g_settings.centerAnimations ||
                ((shown!=value || state.pressure[i]!=(held?1.f:0.f)) && !RequestCenterFrame())) {
                shown=value;
                state.pressure[i]=held?1.f:0.f;
            }
            return shown;
        };
        auto drawContents=[&] {
        auto& tools=centerTools;
        auto calcShortcut=[&] {
            const auto& r=layout.quick[4];
            tile(r,24);
            // Segoe MDL2 Calculator
            text(L"\uE8EF",icon.get(),r,ink);
        };
        if (tools.page!=CenterPage::Home) {
            const float left=layout.bodyLeft+10*s, right=layout.width-10*s;
            const float top=10*s, bottom=layout.height-10*s, gap=7*s;
            const auto paper=D2D1::ColorF(.025f,.03f,.07f,.29f);
            auto center=format(13,false,true);
            if (center) center->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            auto chip=[&](D2D1_RECT_F r,int id,D2D1_COLOR_F shade) {
                tile(r,0);
                float radius=.5f*std::min(r.right-r.left,r.bottom-r.top);
                if (!layout.vertical && g_settings.controlShape!=ControlShape::Pill)
                    radius=std::min(radius,s*(g_settings.controlShape==ControlShape::Square ?
                                            5.f : float(g_settings.tileRadius)));
                fill(r,radius,shade);
                if (tools.hover==id) fill(r,radius,D2D1::ColorF(1,1,1,.16f));
            };
            const bool calc=tools.page==CenterPage::Calculator;
            const float header=calc ? std::min(78*s,(bottom-top)*.21f) : 42*s;
            tools.back={left,top,left+42*s,top+42*s};
            chip(tools.back,1,paper);
            text(L"\uE72B",key.get(),tools.back,white);
            if (calc) {
                D2D1_RECT_F display{tools.back.right+gap,top,right,top+header};
                chip(display,0,D2D1::ColorF(.025f,.03f,.065f,.54f));
                auto value=tools.calc.entry;
                std::replace(value.begin(),value.end(),L'.',L',');
                float size=std::min(32.f,(display.right-display.left-32*s)/
                                  (s*.66f*std::max(1.f,float(value.size()))));
                auto digits=format(size,false,true);
                if (digits) digits->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                display.left+=14*s; display.right-=16*s;
                if (tools.calc.op && !tools.calc.error) {
                    auto history=PocketCalc::show(tools.calc.left);
                    std::replace(history.begin(),history.end(),L'.',L',');
                    history+=L"  "; history+=tools.calc.op;
                    text(history,sub.get(),{display.left,top+2*s,display.right,top+18*s},
                         D2D1::ColorF(.95f,.96f,1,.78f));
                    display.top+=14*s;
                }
                text(value,digits.get(),display,white);
                auto digit=format(19,false,true);
                if (digit) digit->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                float w=(right-left-3*gap)/4, h=(bottom-top-header-5*gap)/5;
                for (int i=0;i<20;++i) {
                    float x=left+(i%4)*(w+gap),y=top+header+gap+(i/4)*(h+gap);
                    auto& r=tools.keys[i];
                    r={x,y,x+w,y+h};
                    auto tint=i%4==3 ? D2D1::ColorF(.98f,.43f,.055f,.86f) :
                              i<3 ? D2D1::ColorF(.28f,.31f,.39f,.63f) : paper;
                    if (i%4==3 && tools.calc.waiting && tools.calc.op==kCalcKeys[i])
                        tint=D2D1::ColorF(1,.65f,.17f,1);
                    chip(r,10+i,tint);
                    text(kCalcNames[i],digit.get(),r,white);
                }
                return;
            }
            tools.resetVolume={right-42*s,top,right,top+header};
            chip(tools.resetVolume,2,paper);
            text(L"\uE72C",key.get(),tools.resetVolume,white);
            D2D1_RECT_F head{tools.back.right+gap,top,tools.resetVolume.left-gap,top+header};
            chip(head,0,paper);
            std::wstring caption=tools.hover==2 ? L"Reset to 100%" : L"Volume mixer";
            if (GetTickCount64()<tools.messageUntil) caption=tools.message;
            text(caption,center.get(),head,white);
            const float foot=bottom-36*s;
            tools.prev={left,foot,left+42*s,bottom};
            tools.next={right-42*s,foot,right,bottom};
            if (tools.first>0) {
                chip(tools.prev,3,paper);
                text(L"\uE76B",key.get(),tools.prev,white);
            }
            if (tools.first+4<int(tools.apps.size())) {
                chip(tools.next,4,paper);
                text(L"\uE76C",key.get(),tools.next,white);
            }
            tools.refresh={tools.prev.right+gap,foot,tools.next.left-gap,bottom};
            chip(tools.refresh,5,paper);
            std::wstring hint=tools.failed ? L"Refresh list" : L"Refresh";
            if (!tools.failed && tools.apps.size()>4)
                hint+=L"  ·  "+std::to_wstring(tools.first/4+1)+L"/"+std::to_wstring((tools.apps.size()+3)/4);
            text(hint,center.get(),tools.refresh,white);
            const float start=top+header+gap;
            const float rowH=std::min(80*s,(foot-start-4*gap)/4);
            if (!tools.visible()) {
                D2D1_RECT_F empty{left,start,right,start+rowH};
                chip(empty,0,paper);
                text(tools.failed ? L"Output unavailable" : L"No active audio apps",
                     center.get(),empty,white);
            }
            for(int i=0;i<tools.visible();++i) {
                auto& a=tools.apps[tools.first+i];
                const float y=start+i*(rowH+gap), cy=y+rowH*.5f;
                D2D1_RECT_F row{left,y,right,y+rowH};
                chip(row,40+i,paper);
                auto& badge=tools.mute[i];
                badge={left+4*s,y,left+49*s,y+rowH};
                const float cx=left+26*s, rad=std::min(14*s,rowH*.33f);
                auto& bmp=a.cachedIcon;
                if (a.icon && !bmp) dc->CreateBitmapFromWicBitmap(a.icon.get(),nullptr,bmp.put());
                if (bmp) {
                    dc->DrawBitmap(bmp.get(),D2D1::RectF(cx-rad,cy-rad,cx+rad,cy+rad),
                                   a.muted ? .42f : 1.f,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                } else vicon(Ico::Note,badge,20,white);
                if(a.muted || tools.hover==30+i) {
                    fill({cx-16*s,cy-16*s,cx+16*s,cy+16*s},16*s,D2D1::ColorF(0,0,0,.54f));
                    vicon(a.muted ? Ico::SpeakerOff : Ico::Speaker2,badge,18,white);
                }
                const float tx=badge.right, end=right-21*s;
                text(a.label,title.get(),{tx,y+3*s,end-49*s,cy},white);
                text(a.muted ? L"Muted" : std::to_wstring(int(std::lround(a.level*100)))+L"%",
                    sub.get(),{end-40*s,y+3*s,end,cy},white);
                tools.track[i]={tx,cy-2*s,end,y+rowH};
                const float ry=cy+rowH*.18f, h=std::min(rowH*.13f,s*g_settings.sliderHeight*.5f);
                fill({tx,ry-h,end,ry+h},h,D2D1::ColorF(.02f,.03f,.07f,.45f));
                if (state.mixerFirst!=tools.first) {
                    state.mixerFirst=tools.first;
                    for(int j=3;j<7;++j) { state.shownLevel[j]=-1; state.pressure[j]=0; }
                }
                float knob=tx+(end-tx)*follow(3+i,a.level,tools.drag==i);
                auto levelInk=D2D1::ColorF(1,1,1,a.muted?.40f:.96f);
                fill({tx,ry-h,knob,ry+h},std::min(h,(knob-tx)*.5f),levelInk);
                brush->SetColor(levelInk);
                float dot=(6.f+2.f*state.pressure[3+i])*s;
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(knob,ry),dot,dot),brush.get());
            }
            return;
        }

        auto timeText = [](double seconds) {
            const int total = int(std::max(0.0,seconds));
            wchar_t out[16];
            swprintf_s(out,ARRAYSIZE(out),L"%d:%02d",total/60,total%60);
            return std::wstring(out);
        };
        // The compact player: cover, AirPlay, title, scrubber and keys.
        auto player = [&](D2D1_RECT_F card) {
            tile(card,0,true);
            const float height = card.bottom-card.top;
            const bool wide=layout.wide;
            const bool stacked = !wide && height >= 134*s;
            const float artSize = wide ? std::min(height-20*s,(card.right-card.left)*.39f) : stacked
                ? std::min(56*s,height-110*s)
                : std::clamp(height-72*s,24*s,56*s);
            D2D1_RECT_F cover{card.left+12*s,card.top+10*s,
                              card.left+12*s+artSize,card.top+10*s+artSize};
            if (wide) {
                cover.left=card.left+10*s;
                cover.top=card.top+(height-artSize)*.5f;
                cover.right=cover.left+artSize;
                cover.bottom=cover.top+artSize;
            }
            bool drawn = false;
            if (shownTrack.art) {
                const UINT px = AlbumArt::side;
                auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_PREMULTIPLIED));
                auto& bitmap=centerTools.coverBitmap;
                if (centerTools.coverSource!=shownTrack.art) {
                    bitmap=nullptr;
                    centerTools.coverSource=shownTrack.art;
                }
                winrt::com_ptr<ID2D1BitmapBrush> round;
                ID2D1RenderTarget* target = dc;
                if (!bitmap) dc->CreateBitmap(D2D1::SizeU(px,px),
                        shownTrack.art->pixels.data(),4*px,&props,bitmap.put());
                if (bitmap &&
                    SUCCEEDED(target->CreateBitmapBrush(bitmap.get(),nullptr,nullptr,
                                                        round.put()))) {
                    const D2D1_MATRIX_3X2_F place =
                        D2D1::Matrix3x2F::Scale(artSize/px,artSize/px) *
                        D2D1::Matrix3x2F::Translation(cover.left,cover.top);
                    round->SetTransform(&place);
                    dc->FillRoundedRectangle(
                        D2D1::RoundedRect(cover,8*s,8*s),round.get());
                    drawn = true;
                }
            }
            if (!drawn) {
                fill(cover,8*s,D2D1::ColorF(1,1,1,.14f));
                vicon(Ico::Note,cover,std::min(22.f,artSize/s*.6f),white);
            }
            D2D1_RECT_F airplay{card.right-34*s,card.top+10*s,
                                card.right-10*s,card.top+34*s};
            state.rcAirPlay = airplay;
            if (state.hoverZone == 8)
                fill(airplay,12*s,D2D1::ColorF(1,1,1,.18f));
            vicon(Ico::AirPlay,airplay,18,white);

            const float tx = stacked ? cover.left : cover.right+10*s;
            const float ty = wide ? card.top+6*s : stacked ? cover.bottom+3*s
                                     : (cover.top+cover.bottom)*.5f-16*s;
            const float right = ty < airplay.bottom ? card.right-38*s
                                                    : card.right-12*s;
            text(shownTrack.title.empty() ? L"Nothing playing" : shownTrack.title,
                 title.get(),{tx,ty,right,ty+17*s},ink);
            text(shownTrack.artist,sub.get(),{tx,ty+16*s,right,ty+31*s},muted);

            const bool dragging = state.draggingSlider == 3 ||
                                  state.draggingSlider == 4;
            const float progress = state.seekPreview >= 0 ? state.seekPreview
                                                           : shownTrack.progress();
            const float cy = card.bottom-(wide?21.f:55.f)*s;
            float playback=follow(2,progress,dragging);
            const float half = (2.5f+1.5f*state.pressure[2])*s;
            D2D1_RECT_F rail{wide?tx:card.left+14*s,cy-half,card.right-14*s,cy+half};
            fill(rail,half,D2D1::ColorF(1,1,1,.28f));
            const float end = rail.left+(rail.right-rail.left)*playback;
            D2D1_RECT_F done{rail.left,rail.top,end,rail.bottom};
            fill(done,std::min(half,(end-rail.left)*.5f),D2D1::ColorF(1,1,1,.95f));
            if (shownTrack.seekable && shownTrack.duration > 0) {
                const float knob = (4.f+3.f*state.pressure[2])*s;
                brush->SetColor(white);
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(end,cy),knob,knob),
                                brush.get());
            }
            state.rcCardSeek = {rail.left,cy-(wide?8.f:10.f)*s,
                                rail.right,cy+18*s};
            if (shownTrack.duration > 0) {
                auto small = format(9.5f,false,true);
                D2D1_RECT_F times{rail.left,cy+5*s,rail.right,cy+18*s};
                text(timeText(progress*shownTrack.duration),small.get(),times,muted);
                if (small) small->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                text(L"-"+timeText((1-progress)*shownTrack.duration),small.get(),
                     times,muted);
            }
            const Ico keys[] = {Ico::Prev,
                                shownTrack.playing ? Ico::Pause : Ico::Play,
                                Ico::Next};
            for (int i = 0; i < 3; ++i) {
                auto r = layout.buttons[i];
                if (state.hoverZone == 10+i) {
                    D2D1_RECT_F glow{r.left+4*s,r.top,r.right-4*s,r.bottom};
                    fill(glow,14*s,D2D1::ColorF(1,1,1,.15f));
                }
                vicon(keys[i],r,i == 1 ? 24.f : 26.f,white);
            }
        };
        const int volumePct = std::clamp(status.volumePct,0,100);
        const Ico speaker = status.muted || volumePct == 0 ? Ico::SpeakerOff
                            : volumePct < 34 ? Ico::Speaker1
                            : volumePct < 67 ? Ico::Speaker2 : Ico::Speaker3;
        // A four-panel grid is the same layout switch in both modes.
        auto materialSwitch=[&] {
            auto r=layout.actions[4];
            tile(r,5);
            vicon(Ico::Reverse,r,float(g_settings.iconSize)+(layout.vertical?8.f:4.f),
                  g_settings.pureBlur ? D2D1::ColorF(.61f,.87f,1.f,1.f) : white);
        };
        const auto grid=layout.extra[4];
        tile(grid,34);
        const float gx=(grid.left+grid.right)*.5f, gy=(grid.top+grid.bottom)*.5f;
        const float unit=std::min(10*s,(grid.right-grid.left)*.27f);
        for (int j=-1;j<=0;++j) for(int i=-1;i<=0;++i) {
            float x=gx+i*unit,y=gy+j*unit;
            fill({x+s,y+s,x+unit-s,y+unit-s},2*s,white);
        }
        if (layout.vertical) {
            const float big = float(g_settings.iconSize)+9;
            const auto blue = Accent(.04f,.52f,1.f);
            const auto green = Accent(.19f,.82f,.35f);
            const auto red = Accent(1.f,.27f,.23f);
            const auto orange = Accent(1.f,.62f,.04f);
            const auto yellow = Accent(1.f,.80f,0.f);
            const auto indigo = Accent(.37f,.36f,.90f);
            // Active buttons turn white with a colored icon, on the grid.
            auto button = [&](D2D1_RECT_F r, int zone, Ico id, bool on,
                              D2D1_COLOR_F accent) {
                tile(r,zone);
                if (on) fill(r,(r.right-r.left)*.5f,D2D1::ColorF(1,1,1,.93f));
                vicon(id,r,big,on ? accent : white);
            };
            SYSTEM_POWER_STATUS power{};
            // Fourth byte is SystemStatusFlag: 1 while battery saver is on.
            const bool saver = GetSystemPowerStatus(&power) &&
                               reinterpret_cast<const BYTE*>(&power)[3] == 1;
            button(layout.actions[0],1,Ico::Wifi,wifi,blue);
            button(layout.actions[1],2,Ico::Bars,status.netKind != 0,green);
            button(layout.extra[0],30,Ico::Airplane,false,orange);
            button(layout.actions[2],3,Ico::Bluetooth,false,blue);
            button(layout.extra[1],31,Ico::Sun,false,orange);
            button(layout.extra[2],32,Ico::Bell,status.muted,red);
            button(layout.quick[1],21,Ico::Lock,false,red);
            button(layout.extra[3],33,Ico::Battery,saver,yellow);
            button(layout.actions[3],4,Ico::Appearance,g_dock.darkMode,indigo);

            button(layout.quick[0],20,Ico::Camera,false,blue);
            materialSwitch();
            button(layout.quick[2],22,Ico::Activity,false,blue);
            button(layout.quick[3],23,Ico::Gear,false,blue);

            button(layout.actions[5],6,Ico::Moon,false,indigo);
            calcShortcut();
            player(layout.music);

            // Vertical sliders, filled from the bottom.
            auto slider = [&](int index,D2D1_RECT_F r, float level, Ico id) {
                level=follow(index,level,index==1 ? state.draggingSlider==2 :
                         (state.draggingSlider==1 || state.draggingSlider==3));
                const float push=state.pressure[index];
                tile(r,0);
                float height = r.bottom-r.top;
                // Keep the glass silhouette and input bounds fixed while the
                // fill and symbol respond to finger pressure.
                if (push>0) fill(r,(r.right-r.left)*.5f,D2D1::ColorF(1,1,1,.11f*push));
                float radius = (r.right-r.left)*.5f;
                if (level > 0) {
                    dc->PushAxisAlignedClip(
                        D2D1::RectF(r.left,r.bottom-height*level,r.right,r.bottom),
                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    fill(r,radius,D2D1::ColorF(1,1,1,.93f));
                    dc->PopAxisAlignedClip();
                }
                D2D1_RECT_F where{r.left,r.bottom-height*.30f,r.right,
                                  r.bottom-height*.08f};
                D2D1_COLOR_F tint=(id==Ico::Note || id==Ico::Sun) ? D2D1::ColorF(1.f,.77f,.035f,1.f)
                                                     : D2D1::ColorF(.02f,.68f,.97f,1.f);
                if(level<.30f) tint=D2D1::ColorF(.56f,.57f,.60f,1.f);
                paintIcon(id,where,big*(1.f+.11f*push),tint,0,-push*s*(3.f+4.f*level));
            };
            float song = state.seekPreview >= 0 ? state.seekPreview
                                                : shownTrack.progress();
            auto seek = layout.sliders[0];
            const bool bright=g_settings.showBrightness;
            const int pct=state.brightnessPreview>=0 ? state.brightnessPreview :
                          std::clamp(status.brightnessPct,0,100);
            slider(0,seek,bright ? pct*.01f : song,bright ? Ico::Sun : Ico::Note);
            if (bright) state.rcBrightTrack=seek;
            else state.rcSeek=seek;
            auto centered = format(11,false,true);
            if (centered) centered->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            const std::wstring label=bright ? std::to_wstring(pct)+L"%" :
                (shownTrack.duration>0 ? timeText(song*shownTrack.duration) : L"--:--");
            text(label,centered.get(),{seek.left,seek.top+10*s,seek.right,seek.top+28*s},
                 state.shownLevel[0]>.88f ? D2D1::ColorF(.05f,.06f,.12f,1) : ink);

            auto vol = layout.sliders[1];
            slider(1,vol,status.muted ? 0.f : volumePct/100.f,speaker);
            state.rcVolTrack = vol;
            return;
        }
        auto row = [&](int index, Ico symbol, PCWSTR label,
                       const std::wstring& detail, bool on,
                       D2D1_COLOR_F accent) {
            auto r = layout.actions[index];
            tile(r,index+1);
            float cy = (r.top+r.bottom)*.5f;
            D2D1_RECT_F badge{r.left+7*s,cy-16*s,r.left+39*s,cy+16*s};
            if (layout.corner && index>=3) {
                vicon(symbol,{r.left,r.top+2*s,r.right,cy+6*s},
                      float(g_settings.iconSize),on ? accent : white);
                auto labelFmt=format(10,false,true);
                if (labelFmt) {
                    labelFmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    text(label,labelFmt.get(),{r.left,cy+4*s,r.right,r.bottom-2*s},ink);
                }
                return;
            }
            if (on) {
                fill(badge,16*s,accent);
            } else {
                fill(badge,16*s,D2D1::ColorF(1,1,1,.20f));
                fill(badge,16*s,D2D1::ColorF(0,0,0,g_settings.controlDarkness/100.f));
            }
            vicon(symbol,badge,float(g_settings.iconSize),white);
            text(label,title.get(),{r.left+45*s,cy-17*s,r.right-6*s,cy+1*s},ink);
            text(detail,sub.get(),{r.left+45*s,cy,r.right-6*s,cy+16*s},muted);
        };
        const auto blue = Accent(.04f,.52f,1.f);
        row(0,Ico::Wifi,L"Wi-Fi",wifi ? (status.wifiSsid.empty() ?
            L"Connected" : status.wifiSsid) : L"Networks",wifi,blue);
        row(1,Ico::Bars,L"Network",status.netKind == 2 ? L"Ethernet" :
            (wifi ? L"Online" : L"Offline"),status.netKind != 0,
            Accent(.19f,.82f,.35f));
        row(2,Ico::Bluetooth,L"Bluetooth",L"Settings",false,blue);
        row(3,Ico::Appearance,L"Theme",g_dock.darkMode ? L"Dark" : L"Light",
            g_dock.darkMode,Accent(.37f,.36f,.90f));
        materialSwitch();
        row(5,Ico::Moon,L"Focus",L"Settings",false,blue);

        for (int i = g_settings.showBrightness ? 0 : 1; i < 2; ++i) {
            bool sound = i == 1;
            int level = std::clamp(sound ? status.volumePct :
                (state.brightnessPreview>=0 ? state.brightnessPreview : status.brightnessPct),0,100);
            bool silent = sound && status.muted;
            auto r = layout.sliders[i];
            tile(r,0);
            text(sound ? L"Sound" : L"Display",title.get(),
                 {r.left+16*s,r.top+4*s,r.right-62*s,r.top+25*s},ink);
            text(silent ? L"Muted" : std::to_wstring(level)+L"%",sub.get(),
                 {r.right-53*s,r.top+4*s,r.right-6*s,r.top+25*s},muted);
            D2D1_RECT_F badge{r.left+9*s,r.top+23*s,r.left+39*s,r.bottom-5*s};
            vicon(sound ? speaker : Ico::Sun,badge,18,white);
            if (sound) state.rcVolMuteBtn = badge;
            auto& hit = sound ? state.rcVolTrack : state.rcBrightTrack;
            hit = {r.left+43*s,r.top+23*s,r.right-16*s,r.bottom-5*s};
            if (sound) {
                state.rcMixer={r.right-42*s,hit.top,r.right-7*s,hit.bottom};
                hit.right=state.rcMixer.left-5*s;
                vicon(Ico::Mixer,state.rcMixer,18,white);
            }
            float cy = (hit.top+hit.bottom)*.5f;
            const float amount=follow(i,silent ? 0.f : level*.01f,state.draggingSlider==i+1);
            const float press=state.pressure[i];
            float h = s*g_settings.sliderHeight*.5f*(1.f+.20f*press);
            D2D1_RECT_F rail{hit.left,cy-h,hit.right,cy+h};
            fill(rail,h,D2D1::ColorF(.02f,.03f,.07f,.45f));
            float end = rail.left+(rail.right-rail.left)*amount;
            rail.right = end;
            fill(rail,std::min(h,(end-rail.left)*.5f),D2D1::ColorF(1,1,1,.93f));
            brush->SetColor(D2D1::ColorF(1,1,1,1));
            const float dot=(6.f+2.f*press)*s;
            dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(end,cy),dot,dot),brush.get());
        }
        const Ico shortcuts[] = {Ico::Camera,Ico::Lock,Ico::Activity,Ico::Gear};
        for (int i = 0; i < 4; ++i) {
            tile(layout.quick[i],20+i);
            vicon(shortcuts[i],layout.quick[i],float(g_settings.iconSize)+2,white);
        }

        calcShortcut();
        if (g_settings.horizontalMedia) {
            player(layout.music);
        } else {
            const Ico transport[] = {Ico::Prev,
                                     shownTrack.playing ? Ico::Pause : Ico::Play,
                                     Ico::Next};
            for (int i = 0; i < 3; ++i) {
                tile(layout.buttons[i],10+i);
                vicon(transport[i],layout.buttons[i],20,white);
            }
        }
        };
        drawContents();
        if (state.tapPhase<1.f) {
            const float t=state.tapPhase, fade=1.f-t;
            const float radius=(6.f+20.f*(1.f-fade*fade))*s;
            brush->SetColor(D2D1::ColorF(1,1,1,.26f*fade*fade));
            dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(state.tapX,state.tapY),
                                         radius,radius),brush.get());
        }
    });
    panelLenses.paint(state.glassContainer,state.uiVisual,state.posX,state.posY,
                      panelLenses.last==0);
}

void CloseControlCenter() {
    if (!g_cc.open && !g_cc.hwnd) {
        return;
    }
    g_cc.open = false;
    if (g_cc.hwnd) {
        KillTimer(g_cc.hwnd,kCenterMotionTimer);
        KillTimer(g_cc.hwnd,kCenterActionTimer);
    }
    centerMotion={};
    g_cc.brightnessPreview=-1;
    g_cc.tapPhase=1.f;
    if (centerShade) {
        HWND old=centerShade;
        centerShade=nullptr;
        DestroyWindow(old);
    }
    g_liquidCapture.watching=false;
    centerTools=PanelTools{};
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
        if (g_bar.hwnd) {
            KillTimer(g_bar.hwnd,kTimerGdiGlass);
            KillTimer(g_bar.hwnd,kTimerGlassMaintenance);
            g_liquidCapture.gdiInterval=0;
            g_bar.glassMaintenanceTimerActive=false;
        }
        UnregisterHotKey(g_cc.hwnd,kHotkeyFreezeGlass);
        ShowWindow(g_cc.hwnd, SW_HIDE);
        DestroyWindow(g_cc.hwnd);
        g_cc.hwnd = nullptr;
        ShutdownLiquidCapture();
        if (g_bar.hwnd && !g_quitting)
            PostMessageW(g_bar.hwnd, kWmAppGlassFrame, 0, 0);
    }
    if (g_bar.openSlotId == static_cast<int>(BarItemId::ControlCenter)) {
        g_bar.openSlotId = -1;
        RenderFinderBar();
    }
}

// The scrim is separate from the glass and never takes focus. It also
// catches outside clicks without forwarding them into the underlying app.
LRESULT CALLBACK CenterShadeProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
            if (g_cc.open && hwnd==centerShade) PostMessageW(g_cc.hwnd,kDismissCenter,0,0);
            return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
void CreateCenterShade(HINSTANCE module,const RECT& r) {
    if (!g_settings.dimScreen || !g_settings.dimOpacity) return;
    WNDCLASSW wc{};
    wc.lpfnWndProc=CenterShadeProc;
    wc.hInstance=module;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    wc.hbrBackground=reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.lpszClassName=kCenterShadeClass;
    if (!RegisterClassW(&wc) && GetLastError()!=ERROR_CLASS_ALREADY_EXISTS) return;
    centerShade=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_LAYERED|WS_EX_TOPMOST,
        kCenterShadeClass,L"",WS_POPUP,r.left,r.top,r.right-r.left,r.bottom-r.top,
        nullptr,nullptr,module,nullptr);
    if (!centerShade) return;
    if (!SetLayeredWindowAttributes(centerShade,0,0,LWA_ALPHA) ||
        !SetWindowPos(centerShade,g_cc.hwnd,0,0,0,0,
                      SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW)) {
        DestroyWindow(centerShade);
        centerShade=nullptr;
        return;
    }
    if (g_liquidCapture.excludedApplied)
        SetWindowDisplayAffinity(centerShade,kWdaExcludeFromCapture);
}

// Keep native backdrop sampling bright. Update the cutouts only on geometry
// changes, including the short entrance/exit, never on ordinary media frames.
void MaskCenterShade(float offsetY) {
    if (!centerShade || !g_settings.pureBlur) return;
    const RECT& r=g_dock.monitorRect;
    HRGN mask=CreateRectRgn(0,0,r.right-r.left,r.bottom-r.top);
    if (!mask) return;
    const int x=g_cc.posX-r.left,y=g_cc.posY-r.top+int(std::lround(offsetY));
    for (const auto& lens:panelLenses.shapes) {
        const auto& b=lens.rect;
        int d=int(std::lround(lens.radius*2));
        HRGN hole=CreateRoundRectRgn(x+int(std::ceil(b.left)),y+int(std::ceil(b.top)),
            x+int(b.right)+1,y+int(b.bottom)+1,d,d);
        if (hole) {
            CombineRgn(mask,mask,hole,RGN_DIFF);
            DeleteObject(hole);
        }
    }
    if (!SetWindowRgn(centerShade,mask,TRUE)) DeleteObject(mask);
}
float CenterVisibility(float t,float start,bool closing) {
    t=std::clamp(t,0.f,1.f);
    if (closing) return start*(1.f-t*t*(3.f-2.f*t));
    float u=1.f-t;
    return 1.f-(1.f-start)*u*u*u;
}
float CenterOffset(float visible) {
    return -(1.f-visible)*std::min(74.f*g_cc.layout.scale,.18f*g_cc.heightPx);
}
void ApplyCenterMotion() {
    const float k=std::clamp(centerMotion.visible,0.f,1.f);
    const float y=CenterOffset(k);
    if (g_cc.glassContainer) {
        g_cc.glassContainer.Offset({0.f,y,0.f});
        g_cc.glassContainer.Opacity(k);
    }
    if (centerShade) {
        const int alpha=int(std::lround(g_settings.dimOpacity*2.55f*k));
        if (centerMotion.shadeAlpha!=alpha) {
            SetLayeredWindowAttributes(centerShade,0,BYTE(alpha),LWA_ALPHA);
            centerMotion.shadeAlpha=alpha;
        }
        MaskCenterShade(y);
    }
}
void BeginCenterDismiss() {
    if (!g_cc.open || centerMotion.closing) return;
    auto& m=centerMotion;
    KillTimer(g_cc.hwnd,kCenterActionTimer);
    m.pending=false;
    if (!g_settings.centerAnimations || m.visible<=.01f || !RequestCenterFrame()) {
        CloseControlCenter();
        return;
    }
    m.start=m.visible;
    m.running=m.closing=true;
    m.began=GetTickCount64();
}
void ApplyControlCenterSlider(int slider,float lx,float ly,bool draw=true);
bool QueueCenterDrag(float x,float y) {
    if (!RequestCenterFrame()) return false;
    centerMotion.pointerPending=true;
    centerMotion.pointerX=x;
    centerMotion.pointerY=y;
    return true;
}
void TickCenterMotion(HWND hwnd) {
    auto& m=centerMotion;
    if (!g_cc.open || !m.armed) return;
    const auto now=GetTickCount64();
    const float dt=std::clamp(float(now-m.last),1.f,100.f);
    m.last=now;
    if (m.running) {
        const float duration=g_settings.animationMs*(m.closing?.67f:1.f);
        const float t=float(now-m.began)/duration;
        m.visible=CenterVisibility(t,m.start,m.closing);
        if (t>=1.f) {
            m.running=false;
            if (m.closing) { CloseControlCenter(); return; }
        }
        ApplyCenterMotion();
    }
    bool changed=false, moving=false;
    if (g_cc.tapPhase<1.f) {
        g_cc.tapPhase=std::min(1.f,float(now-m.tap)/185.f);
        changed=true;
    }
    if (m.pointerPending && !m.closing) {
        m.pointerPending=false;
        if (centerTools.drag>=0) {
            centerTools.slide(m.pointerX);
            if (centerTools.drag<centerTools.visible())
                g_cc.targetLevel[3+centerTools.drag]=centerTools.apps[centerTools.first+centerTools.drag].level;
        } else if (g_cc.draggingSlider) {
            ApplyControlCenterSlider(g_cc.draggingSlider,m.pointerX,m.pointerY,false);
        }
        changed=true;
    }
    if (!m.closing && centerTools.page!=CenterPage::Calculator) {
        const int drag=g_cc.draggingSlider;
        const bool mixer=centerTools.page==CenterPage::Mixer;
        const float fast=1.f-std::exp(-dt/23.f), slow=1.f-std::exp(-dt/48.f);
        for (int i=mixer?3:0;i<(mixer?3+centerTools.visible():3);++i) {
            auto& level=g_cc.shownLevel[i];
            if (level<0) continue;
            const bool held=mixer ? centerTools.drag==i-3 :
                i==0 ? drag==1 || drag==3 : i==1 ? drag==2 : drag==3 || drag==4;
            auto step=[&](float& value,float goal,float blend) {
                if (value==goal) return;
                value+=(goal-value)*blend;
                if (std::abs(value-goal)<.001f) value=goal;
                changed=true;
                moving|=value!=goal;
            };
            step(level,g_cc.targetLevel[i],held?fast:slow);
            step(g_cc.pressure[i],held?1.f:0.f,slow);
        }
    }
    if (!m.running && !moving && g_cc.tapPhase>=1.f) {
        KillTimer(hwnd,kCenterMotionTimer);
        m.armed=false;
    }
    if (changed) RenderControlCenter();
}
void ApplyControlCenterSlider(int slider, float lx, float ly,bool draw) {
    const D2D1_RECT_F& tr = slider == 1 ? g_cc.rcBrightTrack
                            : slider == 2 ? g_cc.rcVolTrack
                            : slider == 3 ? g_cc.rcSeek : g_cc.rcCardSeek;
    // The scrubber inside the music card (4) is always horizontal.
    float level = g_cc.layout.vertical && slider != 4
                      ? (tr.bottom - ly) / std::max(1.0f, tr.bottom - tr.top)
                      : (lx - tr.left) / std::max(1.0f, tr.right - tr.left);
    level = std::clamp(level, 0.0f, 1.0f);
    int pct = static_cast<int>(std::lround(level * 100.0f));
    if (slider == 1) {
        // DDC/CI is synchronous. Keep the visual tracking the pointer between
        // monitor writes, and always commit the final position on release.
        const auto now=GetTickCount64();
        const bool preview=g_cc.draggingSlider==1;
        g_cc.brightnessPreview=preview ? pct : -1;
        if (g_bar.status.brightnessPct!=pct &&
            (!preview || !centerMotion.brightnessWrite ||
             now-centerMotion.brightnessWrite>=120)) {
            if (SetPrimaryMonitorBrightness(pct)) g_bar.status.brightnessPct=pct;
            centerMotion.brightnessWrite=GetTickCount64();
        }
    } else if (slider == 2) {
        if (g_bar.status.volumePct!=pct || (pct>0 && g_bar.status.muted)) {
            g_bar.status.volumePct=pct;
            g_bar.status.muted=pct==0;
            SetSystemVolumePct(pct);
            RenderFinderBar();
        }
    } else {
        g_cc.seekPreview = level;  // sent to the player on release
    }
    if (slider<=2) g_cc.targetLevel[slider-1]=pct*.01f;
    else {
        g_cc.targetLevel[2]=level;
        if (g_cc.layout.vertical && !g_settings.showBrightness) g_cc.targetLevel[0]=level;
    }
    if (draw) RenderControlCenter();
}

void ToggleCenterCapturePause() {
    if (!WantOpticalLiquidGlass() || g_settings.printable) return;
    auto& c=g_liquidCapture;
    bool pause=!c.frozen;
    c.watching=false;
    StopLiquidCaptureWorker();
    if (!SetPanelOpticalCapture(!pause)) {
        if (c.excludedApplied) c.watching=true;
        PostMessageW(g_bar.hwnd,kWmAppGlassFrame,0,0);
        return;
    }
    c.frozen=pause;
    if (!pause) {
        c.desktopTex=nullptr;
        c.gdiPixels.clear();
        c.consecutiveFailures=0;
    }
    RenderControlCenter();
    PostMessageW(g_bar.hwnd,kWmAppGlassFrame,0,0);
}

void RebuildCenterGlass();
// Keep the same popup and the original backdrop while switching pages.
void ChangeCenterPage(CenterPage page) {
    if (!g_cc.open) return;
    auto& t=centerTools;
    if (t.drag>=0 && GetCapture()==g_cc.hwnd) ReleaseCapture();
    g_cc.mixerFirst=-1;
    centerMotion.pointerPending=false;
    t.page=page;
    t.drag=t.hover=g_cc.hoverZone=-1;
    t.apps.clear();
    t.first=0;
    if (page==CenterPage::Mixer) t.scan();
    RebuildCenterGlass();
}

void RebuildCenterGlass() {
    panelLenses.last=0;
    RenderControlCenter();
    MaskCenterShade(CenterOffset(centerMotion.visible));
    if (WantOpticalLiquidGlass()) PostMessageW(g_bar.hwnd,kWmAppGlassFrame,0,0);
}

void CenterToolClick(HWND hwnd,float x,float y) {
    auto& t=centerTools;
    int id=t.hit(x,y);
    if (id==1) { ChangeCenterPage(CenterPage::Home); return; }
    if (id==2) {
        t.resetAllVolumes();
        RebuildCenterGlass();
        return;
    }
    if (id==5) { ChangeCenterPage(CenterPage::Mixer); return; }
    else if (id==3 || id==4) {
        t.first+=id==3 ? -4 : 4;
        t.readLevels();
        t.hover=-1;
        RebuildCenterGlass();
        return;
    } else if (id>=10 && id<30) t.calc.press(kCalcKeys[id-10]);
    else if (id>=30 && id<34) {
        auto& a=t.apps[t.first+id-30];
        if (!a.read() || FAILED(a.control->SetMute(!a.muted,nullptr))) t.failed=true;
        else a.muted=!a.muted;
    } else if (id>=40 && id<44) {
        t.drag=id-40;
        SetCapture(hwnd);
        t.slide(x);
    } else return;
    RenderControlCenter();
}
bool IsSnipOverlay(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[96]{};
    GetClassNameW(hwnd,cls,ARRAYSIZE(cls));
    if (!_wcsicmp(cls,L"MicrosoftWindows.Client.CBS!InputApp.SnipWindow") ||
        !_wcsicmp(cls,L"ScreenClippingHost") || !_wcsicmp(cls,L"ScreenClippingHostWindow"))
        return true;
    DWORD pid=0;
    GetWindowThreadProcessId(hwnd,&pid);
    auto path=GetProcessExePath(pid);
    auto name=PathFindFileNameW(path.c_str());
    if (!_wcsicmp(name,L"ScreenClippingHost.exe") || !_wcsicmp(name,L"ScreenSketch.exe"))
        return true;
    if (_wcsicmp(name,L"SnippingTool.exe")) return false;
    RECT r{};
    auto m=g_dock.monitorRect;
    return GetWindowRect(hwnd,&r) && r.left<=m.left && r.top<=m.top &&
           r.right>=m.right && r.bottom>=m.bottom;
}
constexpr UINT_PTR kSnipDismissTimer=47,kAutoPrint=48;
ULONGLONG resumeGlassAt=0;
void PrepareCenterPrint() {
    if (!WantOpticalLiquidGlass() || g_settings.printable) return;
    if (!g_liquidCapture.frozen) {
        // Release capture exclusion before waiting for the GPU thread.
        if (!SetPanelOpticalCapture(false)) return;
        g_liquidCapture.frozen=true;
        g_liquidCapture.watching=false;
        StopLiquidCaptureWorker();
    }
    resumeGlassAt=GetTickCount64()+1400;
}

LRESULT CALLBACK ControlCenterWndProc(HWND hwnd, UINT msg, WPARAM wp,
                                      LPARAM lp) {
    try {
        switch (msg) {
            case WM_HOTKEY:
                if (wp==kHotkeyFreezeGlass) {
                    resumeGlassAt=0;
                    ToggleCenterCapturePause();
                }
                return 0;
            case kDismissCenter:
                BeginCenterDismiss();
                return 0;
            case WM_ACTIVATE:
                KillTimer(hwnd,kSnipDismissTimer);
                if (LOWORD(wp)==WA_INACTIVE && g_cc.open && !centerMotion.closing) {
                    HWND next=reinterpret_cast<HWND>(lp);
                    if (next && !resumeGlassAt && !IsSnipOverlay(next) &&
                        !(GetAsyncKeyState(VK_SNAPSHOT)&0x8000) &&
                        !(GetAsyncKeyState(VK_LWIN)&0x8000) &&
                        !(GetAsyncKeyState(VK_RWIN)&0x8000)) {
                        BeginCenterDismiss();
                        return 0;
                    }
                    // The snipping overlay can briefly take focus before its window is visible.
                    if (!g_liquidCapture.frozen) PrepareCenterPrint();
                    if (SetTimer(hwnd,kSnipDismissTimer,320,nullptr)) return 0;
                    CloseControlCenter();
                }
                return 0;
            case WM_TIMER:
                if (wp==kCenterMotionTimer) {
                    try { TickCenterMotion(hwnd); }
                    catch (...) { CloseControlCenter(); }
                    return 0;
                }
                if (wp==kCenterActionTimer) {
                    KillTimer(hwnd,kCenterActionTimer);
                    if (g_cc.open && centerMotion.pending && !centerMotion.closing &&
                        centerTools.page==CenterPage::Home) {
                        centerMotion.pending=false;
                        SendMessageW(hwnd,kCenterAction,0,centerMotion.point);
                    }
                    return 0;
                }
                if (wp==kAutoPrint) {
                    bool chord=((GetAsyncKeyState(VK_LWIN)|GetAsyncKeyState(VK_RWIN))&0x8000)
                               && (GetAsyncKeyState(VK_SHIFT)&0x8000);
                    if ((chord || (GetAsyncKeyState(VK_SNAPSHOT)&0x8000)) &&
                        (!g_liquidCapture.frozen || resumeGlassAt)) PrepareCenterPrint();
                    if (resumeGlassAt && GetTickCount64()>=resumeGlassAt &&
                        GetForegroundWindow()==hwnd) {
                        resumeGlassAt=0;
                        if (g_liquidCapture.frozen) ToggleCenterCapturePause();
                    }
                    return 0;
                }
                if (wp==kSnipDismissTimer) {
                    HWND fg=GetForegroundWindow();
                    if (fg && fg!=hwnd && IsSnipOverlay(fg)) {
                        SetTimer(hwnd,kSnipDismissTimer,420,nullptr);
                        return 0;
                    }
                    KillTimer(hwnd,kSnipDismissTimer);
                    if (fg!=hwnd) BeginCenterDismiss();
                    return 0;
                }
                break;
            case WM_KEYDOWN:
                if (wp==VK_ESCAPE) {
                    if (centerTools.page!=CenterPage::Home) ChangeCenterPage(CenterPage::Home);
                    else BeginCenterDismiss();
                } else if (wp==VK_DELETE && centerTools.page==CenterPage::Calculator) {
                    centerTools.calc.press(L'C');
                    RenderControlCenter();
                }
                return 0;
            case WM_CHAR:
                if (centerTools.page==CenterPage::Calculator) {
                    wchar_t c=wchar_t(wp);
                    if (c==L'\r') c=L'=';
                    if (c==L',') c=L'.';
                    if (c==L'c') c=L'C';
                    if (c==L'x' || c==L'X') c=L'*';
                    if (c && std::wstring_view(kCalcKeys).find(c)!=std::wstring_view::npos) {
                        centerTools.calc.press(c);
                        RenderControlCenter();
                    }
                }
                return 0;
            case WM_MOUSEMOVE: {
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                ly-=CenterOffset(centerMotion.visible);
                if (centerTools.page!=CenterPage::Home) {
                    int hot=centerTools.hit(lx,ly);
                    if (centerTools.drag>=0 && QueueCenterDrag(lx,ly)) return 0;
                    if (centerTools.drag>=0) centerTools.slide(lx);
                    if (centerTools.drag>=0 || hot!=centerTools.hover) {
                        centerTools.hover=hot;
                        RenderControlCenter();
                    }
                    return 0;
                }
                if (g_cc.draggingSlider) {
                    // Ignore jitter, so a tap on the volume icon stays a tap.
                    if (std::abs(ly - g_cc.dragStartY) > 4 * g_cc.layout.scale)
                        g_cc.dragMoved = true;
                    if ((!g_cc.layout.vertical || g_cc.dragMoved) && !QueueCenterDrag(lx,ly))
                        ApplyControlCenterSlider(g_cc.draggingSlider, lx, ly);
                    return 0;
                }
                int hz = -1;
                if (PointInRectF(g_cc.rcWifi, lx, ly)) hz = 1;
                else if (PointInRectF(g_cc.rcNet, lx, ly)) hz = 2;
                else if (PointInRectF(g_cc.rcBt, lx, ly)) hz = 3;
                else if (PointInRectF(g_cc.rcDarkMode, lx, ly)) hz = 4;
                else if (PointInRectF(g_cc.rcMaterial, lx, ly)) hz = 5;
                else if (PointInRectF(g_cc.rcFocus, lx, ly)) hz = 6;
                else if (PointInRectF(g_cc.rcMixer, lx, ly)) hz = 7;
                else if (PointInRectF(g_cc.rcAirPlay, lx, ly)) hz = 8;
                else if (PointInRectF(g_cc.rcPrev, lx, ly)) hz = 10;
                else if (PointInRectF(g_cc.rcPlay, lx, ly)) hz = 11;
                else if (PointInRectF(g_cc.rcNext, lx, ly)) hz = 12;
                else if (PointInRectF(g_cc.rcShot, lx, ly)) hz = 20;
                else if (PointInRectF(g_cc.rcLock, lx, ly)) hz = 21;
                else if (PointInRectF(g_cc.rcTaskMgr, lx, ly)) hz = 22;
                else if (PointInRectF(g_cc.rcSettings, lx, ly)) hz = 23;
                else if (PointInRectF(g_cc.layout.quick[4], lx, ly)) hz=24;
                for (int i = 0; i < 5; ++i)
                    if (PointInRectF(g_cc.rcExtra[i], lx, ly)) hz = 30+i;
                if (hz != g_cc.hoverZone) {
                    g_cc.hoverZone = hz;
                    RenderControlCenter();
                }
                return 0;
            }
            case kCenterAction:
            case WM_LBUTTONDOWN: {
                if (!g_cc.open || centerMotion.closing || centerMotion.pending) return 0;
                float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                // Map hits into the same space as the translated composition visual.
                if (msg!=kCenterAction) ly-=CenterOffset(centerMotion.visible);
                if (msg==WM_LBUTTONDOWN) {
                    bool inside=false;
                    for (const auto& lens:panelLenses.shapes)
                        if (PointInRectF(lens.rect,lx,ly)) { inside=true; break; }
                    if (!inside) { BeginCenterDismiss(); return 0; }
                    if (g_settings.centerAnimations && RequestCenterFrame()) {
                        g_cc.tapPhase=0;
                        g_cc.tapX=lx;
                        g_cc.tapY=ly;
                        centerMotion.tap=GetTickCount64();
                        // Only delay commands that replace or close this window.
                        // Media, sliders, calculator and mixer stay synchronous.
                        auto hit=[&](const auto& r){return PointInRectF(r,lx,ly);};
                        if (centerTools.page==CenterPage::Home &&
                            (hit(g_cc.rcMaterial)||hit(g_cc.rcExtra[4])||
                             hit(g_cc.rcWifi)||hit(g_cc.rcNet)||hit(g_cc.rcBt)||
                             hit(g_cc.rcFocus)||hit(g_cc.rcSettings)||hit(g_cc.rcLock)||
                             hit(g_cc.rcTaskMgr)||hit(g_cc.rcExtra[0])||
                             hit(g_cc.rcExtra[1])||hit(g_cc.rcExtra[3]))) {
                            centerMotion.point=MAKELPARAM(WORD(lx),WORD(ly));
                            centerMotion.pending=SetTimer(hwnd,kCenterActionTimer,86,nullptr)!=0;
                            if (centerMotion.pending) return 0;
                        }
                    }
                }
                if (centerTools.page!=CenterPage::Home) {
                    CenterToolClick(hwnd,lx,ly);
                    return 0;
                }
                if (PointInRectF(g_cc.layout.quick[4],lx,ly)) {
                    ChangeCenterPage(CenterPage::Calculator);
                    return 0;
                }
                if (PointInRectF(g_cc.rcMixer,lx,ly) || PointInRectF(g_cc.rcAirPlay,lx,ly)) {
                    if (g_settings.embeddedMixer) ChangeCenterPage(CenterPage::Mixer);
                    else { CloseControlCenter(); OpenVolumeMixer(); }
                    return 0;
                }
                if (PointInRectF(g_cc.rcBrightTrack, lx, ly)) {
                    g_cc.draggingSlider = 1;
                    g_cc.dragStartY=ly;
                    g_cc.dragMoved=true;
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
                    if (!g_cc.layout.vertical) ApplyControlCenterSlider(2, lx, ly);
                    else RenderControlCenter();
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
                    ToggleWindowsDarkModeLive();
                    UpdateGlassAppearance();
                    RenderControlCenter();
                    RenderFinderBar();
                } else if (PointInRectF(g_cc.rcMaterial, lx, ly)) {
                    PostMessageW(g_bar.hwnd,kSwitchCenter,1,0);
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
                    PostMessageW(g_bar.hwnd,kSwitchCenter,2,0);
                }
                if (g_cc.open && mediaFeed.wake)
                    SetEvent(mediaFeed.wake);
                return 0;
            }
            case WM_CAPTURECHANGED:
                centerMotion.pointerPending=false;
                centerTools.drag=-1;
                g_cc.brightnessPreview=-1;
                g_cc.draggingSlider = 0;
                g_cc.seekPreview = -1;
                return 0;
            case WM_LBUTTONUP:
                centerMotion.pointerPending=false;
                if (centerTools.drag>=0) {
                    centerTools.slide(float(static_cast<short>(LOWORD(lp))));
                    centerTools.drag=-1;
                    if (GetCapture()==hwnd) ReleaseCapture();
                    RenderControlCenter();
                    return 0;
                }
                if (g_cc.draggingSlider) {
                    float lx = static_cast<float>(static_cast<short>(LOWORD(lp)));
                    float ly = static_cast<float>(static_cast<short>(HIWORD(lp)));
                    ly-=CenterOffset(centerMotion.visible);
                    const int slider = g_cc.draggingSlider;
                    g_cc.draggingSlider = 0;
                    if (slider==1 || (slider==2 && (!g_cc.layout.vertical || g_cc.dragMoved))) {
                        ApplyControlCenterSlider(slider,lx,ly,false);
                    } else if ((slider == 3 || slider == 4) && g_cc.seekPreview >= 0) {
                        ApplyControlCenterSlider(slider,lx,ly,false);
                        const double target = g_cc.seekPreview * shownTrack.duration;
                        shownTrack.position = target;
                        shownTrack.sampled = GetTickCount64();
                        mediaFeed.seekTo.store(target);
                        if (mediaFeed.wake) SetEvent(mediaFeed.wake);
                    } else if (slider == 2 && g_cc.layout.vertical &&
                               !g_cc.dragMoved) {
                        const auto& r = g_cc.rcVolTrack;
                        if (ly > r.bottom - (r.bottom - r.top) * .30f) {
                            ToggleSystemMute();
                            PollAudioStatus(g_bar.status);
                            RenderFinderBar();
                        } else {
                            ApplyControlCenterSlider(2, lx, ly,false);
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

void OpenControlCenterPopup(int rightEdgeScreenX) {
    CloseAllMenus();
    CloseAllFinderBarPopups();
    PollFinderBarStatus(true);

    const float s = g_dock.scale;
    const RECT& mr = g_dock.monitorRect;
    g_cc.layout = ArrangeControls(s, std::max(1.f,float(mr.right-mr.left)-16),
        std::max(1.f,float(mr.bottom-mr.top)-std::ceil(g_bar.heightPx)-12),
        g_settings);
    float w = g_cc.layout.width;
    float h = g_cc.layout.height;
    POINT anchor = PanelPosition(mr,rightEdgeScreenX,g_bar.heightPx,s,
                                 g_cc.layout,g_settings);
    int px = anchor.x, py = anchor.y;

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OpenControlCenterPopup),
                       &hSelf);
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

    g_cc.hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST |
            WS_EX_TOOLWINDOW,
        kControlCenterClassName, L"", WS_POPUP, px, py, static_cast<int>(w),
        static_cast<int>(h), nullptr, nullptr, hSelf, nullptr);
    if (!g_cc.hwnd) {
        return;
    }
    g_cc.widthPx = w;
    g_cc.heightPx = h;
    g_cc.posX = px;
    g_cc.posY = py;
    g_cc.hoverZone = -1;
    g_cc.open = true;
    centerMotion={};
    const bool animate=g_settings.centerAnimations && !centerSwitching;
    centerMotion.visible=animate ? 0.f : 1.f;
    g_cc.tapPhase=1.f;
    for (int i=0;i<7;++i) {
        g_cc.shownLevel[i]=(animate && i<2 && g_cc.layout.vertical) ? 0.f : -1.f;
        g_cc.pressure[i]=g_cc.targetLevel[i]=0.f;
    }
    g_cc.mixerFirst=-1;
    if (g_cc.layout.floating) {
        // Keep the desktop under the empty part of the flyout clickable.
        const auto& r = g_cc.layout.music;
        HRGN body = CreateRectRgn(int(g_cc.layout.bodyLeft),0,int(w),int(h));
        HRGN player = CreateRectRgn(int(r.left)-2,int(r.top)-2,
                                    int(std::ceil(r.right))+2,int(std::ceil(r.bottom))+2);
        if (body && player && CombineRgn(body,body,player,RGN_OR) != ERROR &&
            SetWindowRgn(g_cc.hwnd,body,FALSE)) body = nullptr;
        if (body) DeleteObject(body);
        if (player) DeleteObject(player);
    }
    mediaFeed.setEnabled(g_settings.horizontalMedia || g_settings.verticalPanel);

    InitGlassPopupWindowShell(g_cc.hwnd, w, h, PanelGlassOnly() ? 1.f : 18.f * s,
                              g_cc.target,
                              g_cc.root, g_cc.glassContainer, g_cc.clipGeom,
                              g_cc.fallbackBackdrop, g_cc.fallbackTint,
                              g_cc.uiSurface, g_cc.uiBrush,
                              g_cc.uiVisual);
    resumeGlassAt=0;
    if (WantOpticalLiquidGlass() && g_settings.printable) {
        auto& c=g_liquidCapture;
        c.frozen=true;
        c.useGdi=true;
        if (GrabScreen(RECT{px,py,px+int(w),py+int(h)},c.gdiPixels)) {
            c.gdiWidth=int(w); c.gdiHeight=int(h);
            ++c.frameId;
        }
    }
    RenderControlCenter();
    if (WantOpticalLiquidGlass() && !g_settings.printable) {
        SetPanelOpticalCapture(true);
        SetTimer(g_cc.hwnd,kAutoPrint,16,nullptr);
        RegisterHotKey(g_cc.hwnd,kHotkeyFreezeGlass,
                       MOD_WIN|MOD_CONTROL|MOD_SHIFT|MOD_NOREPEAT,'M');
    }
    ApplyCenterMotion();
    ShowWindow(g_cc.hwnd, SW_SHOW);
    CreateCenterShade(hSelf,mr);
    if (animate && RequestCenterFrame()) {
        centerMotion.began=centerMotion.last=GetTickCount64();
        centerMotion.running=true;
    } else centerMotion.visible=1.f;
    ApplyCenterMotion();
    if (WantOpticalLiquidGlass() && !g_settings.printable && !g_liquidCapture.excludedApplied)
        SetPanelOpticalCapture(true);
    PostMessageW(g_bar.hwnd, kWmAppGlassFrame, 0, 0);
    SetForegroundWindow(g_cc.hwnd);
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
            g_gfx.dwriteFactory->CreateTextFormat(
                ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f * s,
                L"en-us", fmt.put());
            if (fmt) {
                fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.65f)
                                  : D2D1::ColorF(0.1f, 0.1f, 0.12f, 0.65f));
                PCWSTR msg = L"No system tray icons yet";
                dc->DrawText(msg, static_cast<UINT32>(wcslen(msg)), fmt.get(),
                             D2D1::RectF(8 * s, 0, g_trayPop.widthPx - 8 * s,
                                         g_trayPop.heightPx),
                             br.get());
            }
            return;
        }

        for (size_t i = 0; i < g_trayPop.visibleIdx.size(); ++i) {
            const auto& r = g_trayPop.cellRects[i];
            if (static_cast<int>(i) == g_trayPop.hoveredCell) {
                br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.16f)
                                  : D2D1::ColorF(0, 0, 0, 0.09f));
                dc->FillRoundedRectangle(D2D1::RoundedRect(r, 8 * s, 8 * s),
                                         br.get());
            }
            size_t idx = g_trayPop.visibleIdx[i];
            if (idx < g_bar.trayIcons.size() && g_bar.trayIcons[idx].hIcon) {
                if (auto wic = LoadWicBitmapFromHIcon(
                        g_bar.trayIcons[idx].hIcon)) {
                    winrt::com_ptr<ID2D1Bitmap> bmp;
                    if (SUCCEEDED(dc->CreateBitmapFromWicBitmap(
                            wic.get(), nullptr, bmp.put())) &&
                        bmp) {
                        float ico = 18.0f * s;
                        float cx = (r.left + r.right) * 0.5f;
                        float cy = (r.top + r.bottom) * 0.5f;
                        dc->DrawBitmap(bmp.get(),
                                       D2D1::RectF(cx - ico * 0.5f,
                                                   cy - ico * 0.5f,
                                                   cx + ico * 0.5f,
                                                   cy + ico * 0.5f),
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
    const float pad = 10.0f * s;
    const float cell = 34.0f * s;
    const float gap = 4.0f * s;
    int count = static_cast<int>(g_trayPop.visibleIdx.size());
    int cols = count > 0 ? std::min(6, std::max(1, count)) : 1;
    int rows = count > 0 ? ((count + cols - 1) / cols) : 1;
    float w = count > 0 ? std::ceil(pad * 2 + cols * cell + (cols - 1) * gap)
                        : std::ceil(190.0f * s);
    float h = count > 0 ? std::ceil(pad * 2 + rows * cell + (rows - 1) * gap)
                        : std::ceil(44.0f * s);

    for (int i = 0; i < count; ++i) {
        int col = i % cols;
        int row = i / cols;
        float x = pad + col * (cell + gap);
        float y = pad + row * (cell + gap);
        g_trayPop.cellRects.push_back({x, y, x + cell, y + cell});
    }

    const RECT& mr = g_dock.monitorRect;
    int px = std::clamp(centerScreenX - static_cast<int>(w * 0.5f),
                        static_cast<int>(mr.left + 8),
                        static_cast<int>(mr.right - w - 8));
    int py = static_cast<int>(mr.top + g_bar.heightPx + 6.0f * s);

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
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

    g_trayPop.hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST |
            WS_EX_TOOLWINDOW,
        kTrayPopupClassName, L"", WS_POPUP, px, py, static_cast<int>(w),
        static_cast<int>(h), nullptr, nullptr, hSelf, nullptr);
    if (!g_trayPop.hwnd) {
        return;
    }
    g_trayPop.widthPx = w;
    g_trayPop.heightPx = h;
    g_trayPop.hoveredCell = -1;
    g_trayPop.open = true;

    InitGlassPopupWindowShell(g_trayPop.hwnd, w, h, 14.0f * s,
                              g_trayPop.target,
                              g_trayPop.root, g_trayPop.glassContainer,
                              g_trayPop.clipGeom, g_trayPop.fallbackBackdrop,
                              g_trayPop.fallbackTint,
                              g_trayPop.uiSurface, g_trayPop.uiBrush,
                              g_trayPop.uiVisual);
    RenderTrayPopup();
    ShowWindow(g_trayPop.hwnd, SW_SHOW);
    SetForegroundWindow(g_trayPop.hwnd);
    g_bar.openSlotId = static_cast<int>(BarItemId::Tray);
    RenderFinderBar();
}

int DaysInMonth(int year, int month) {
    static const int kDays[12] = {31, 28, 31, 30, 31, 30,
                                  31, 31, 30, 31, 30, 31};
    if (month == 2 &&
        ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        return 29;
    }
    return kDays[std::clamp(month - 1, 0, 11)];
}

int FirstWeekdayOfMonth(int year, int month) {
    // Sakamoto's algorithm (0 = Sun .. 6 = Sat)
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
    D2D1_COLOR_F accCol =
        D2D1::ColorF(acc.R / 255.0f, acc.G / 255.0f, acc.B / 255.0f, 0.92f);
    D2D1_COLOR_F fg = dark ? D2D1::ColorF(1, 1, 1, 0.94f)
                           : D2D1::ColorF(0.08f, 0.08f, 0.11f, 0.94f);
    D2D1_COLOR_F fgSub = dark ? D2D1::ColorF(1, 1, 1, 0.52f)
                              : D2D1::ColorF(0.08f, 0.08f, 0.11f, 0.52f);

    SYSTEMTIME today{};
    GetLocalTime(&today);

    DrawCompositionSurface(g_cal.uiSurface, [&](ID2D1DeviceContext* dc) {
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        dc->CreateSolidColorBrush(fg, br.put());
        auto makeFmt = [&](float sz, DWRITE_FONT_WEIGHT wt,
                           DWRITE_TEXT_ALIGNMENT al) {
            winrt::com_ptr<IDWriteTextFormat> f;
            g_gfx.dwriteFactory->CreateTextFormat(
                ResolveFontFamily().c_str(), nullptr, wt,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, sz,
                L"en-us", f.put());
            if (f) {
                f->SetTextAlignment(al);
                f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
            return f;
        };
        auto fHead = makeFmt(14.0f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                             DWRITE_TEXT_ALIGNMENT_LEADING);
        auto fDay = makeFmt(12.0f * s, DWRITE_FONT_WEIGHT_NORMAL,
                            DWRITE_TEXT_ALIGNMENT_CENTER);
        auto fDow = makeFmt(10.5f * s, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                            DWRITE_TEXT_ALIGNMENT_CENTER);

        static const PCWSTR kMonths[12] = {
            L"January", L"February", L"March",     L"April",
            L"May",     L"June",     L"July",      L"August",
            L"September", L"October", L"November", L"December"};
        std::wstring title =
            std::wstring(kMonths[std::clamp(g_cal.viewMonth - 1, 0, 11)]) +
            L" " + std::to_wstring(g_cal.viewYear);

        const float pad = 14.0f * s;
        br->SetColor(fg);
        dc->DrawText(title.c_str(), static_cast<UINT32>(title.size()),
                     fHead.get(), D2D1::RectF(pad, pad, W - 70 * s, pad + 26 * s),
                     br.get());

        g_cal.rcPrev = {W - 62 * s, pad, W - 38 * s, pad + 24 * s};
        g_cal.rcNext = {W - 34 * s, pad, W - 10 * s, pad + 24 * s};
        if (g_cal.hoverBtn == 1 || g_cal.hoverBtn == 2) {
            br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.14f)
                              : D2D1::ColorF(0, 0, 0, 0.08f));
            dc->FillRoundedRectangle(
                D2D1::RoundedRect(
                    g_cal.hoverBtn == 1 ? g_cal.rcPrev : g_cal.rcNext, 6 * s,
                    6 * s),
                br.get());
        }
        br->SetColor(fg);
        dc->DrawText(L"\u2039", 1, fDay.get(), g_cal.rcPrev, br.get());
        dc->DrawText(L"\u203A", 1, fDay.get(), g_cal.rcNext, br.get());

        static const PCWSTR kDow[7] = {L"Su", L"Mo", L"Tu", L"We",
                                       L"Th", L"Fr", L"Sa"};
        float colW = (W - 2.0f * pad) / 7.0f;
        float y = pad + 34.0f * s;
        br->SetColor(fgSub);
        for (int c = 0; c < 7; ++c) {
            dc->DrawText(kDow[c], 2, fDow.get(),
                         D2D1::RectF(pad + c * colW, y, pad + (c + 1) * colW,
                                     y + 18 * s),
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
            D2D1_RECT_F rc{pad + col * colW, y + row * rowH,
                           pad + (col + 1) * colW, y + (row + 1) * rowH};
            bool isToday = (g_cal.viewYear == today.wYear &&
                            g_cal.viewMonth == today.wMonth &&
                            d == today.wDay);
            if (isToday) {
                float cx = (rc.left + rc.right) * 0.5f;
                float cy = (rc.top + rc.bottom) * 0.5f;
                float r = 12.0f * s;
                br->SetColor(accCol);
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r),
                                br.get());
                br->SetColor(D2D1::ColorF(1, 1, 1, 0.98f));
            } else {
                br->SetColor(fg);
            }
            std::wstring ds = std::to_wstring(d);
            dc->DrawText(ds.c_str(), static_cast<UINT32>(ds.size()), fDay.get(),
                         rc, br.get());
        }

        // Footer link
        g_cal.rcFooter = {pad, H - 36 * s, W - pad, H - 10 * s};
        if (g_cal.hoverBtn == 3) {
            br->SetColor(dark ? D2D1::ColorF(1, 1, 1, 0.12f)
                              : D2D1::ColorF(0, 0, 0, 0.07f));
            dc->FillRoundedRectangle(
                D2D1::RoundedRect(g_cal.rcFooter, 8 * s, 8 * s), br.get());
        }
        br->SetColor(fgSub);
        PCWSTR ft = L"Date & Time Settings\u2026";
        dc->DrawText(ft, static_cast<UINT32>(wcslen(ft)), fDay.get(),
                     g_cal.rcFooter, br.get());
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

LRESULT CALLBACK CalendarPopupWndProc(HWND hwnd, UINT msg, WPARAM wp,
                                      LPARAM lp) {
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
                if (PointInRectF(g_cal.rcPrev, lx, ly)) hb = 1;
                else if (PointInRectF(g_cal.rcNext, lx, ly)) hb = 2;
                else if (PointInRectF(g_cal.rcFooter, lx, ly)) hb = 3;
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
    int px = std::clamp(rightEdgeScreenX - static_cast<int>(w),
                        static_cast<int>(mr.left + 8),
                        static_cast<int>(mr.right - w - 8));
    int py = static_cast<int>(mr.top + g_bar.heightPx + 6.0f * s);

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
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

    g_cal.hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST |
            WS_EX_TOOLWINDOW,
        kCalendarPopupClassName, L"", WS_POPUP, px, py, static_cast<int>(w),
        static_cast<int>(h), nullptr, nullptr, hSelf, nullptr);
    if (!g_cal.hwnd) {
        return;
    }
    g_cal.widthPx = w;
    g_cal.heightPx = h;
    g_cal.hoverBtn = -1;
    g_cal.open = true;

    InitGlassPopupWindowShell(g_cal.hwnd, w, h, 16.0f * s,
                              g_cal.target,
                              g_cal.root, g_cal.glassContainer, g_cal.clipGeom,
                              g_cal.fallbackBackdrop, g_cal.fallbackTint,
                              g_cal.uiSurface, g_cal.uiBrush,
                              g_cal.uiVisual);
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
    if (FAILED(g_gfx.dwriteFactory->CreateTextLayout(
            txt.c_str(), static_cast<UINT32>(txt.size()), fmt, 4096.0f, 200.0f,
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
            // Crisp geometric Apple-inspired dual-facet emblem (pure vector, zero copyright assets)
            float rad = 5.4f * s;
            // Subtle diamond-circle emblem with top leaf accent
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx - 1.6f * s, cy + 1.2f * s),
                              rad * 0.72f, rad * 0.85f),
                br);
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx + 1.6f * s, cy + 1.2f * s),
                              rad * 0.72f, rad * 0.85f),
                br);
            // Leaf accent
            winrt::com_ptr<ID2D1PathGeometry> leaf;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(leaf.put())) &&
                SUCCEEDED(leaf->Open(sink.put()))) {
                sink->BeginFigure(D2D1::Point2F(cx, cy - 3.0f * s),
                                  D2D1_FIGURE_BEGIN_FILLED);
                sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                    D2D1::Point2F(cx + 0.5f * s, cy - 6.8f * s),
                    D2D1::Point2F(cx + 3.4f * s, cy - 6.8f * s)));
                sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                    D2D1::Point2F(cx + 3.0f * s, cy - 3.3f * s),
                    D2D1::Point2F(cx, cy - 3.0f * s)));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                dc->FillGeometry(leaf.get(), br);
            }
            break;
        }
        case BarItemId::Tray: {
            // Crisp chevron '^' / '<'
            float sz = 3.5f * s;
            dc->DrawLine(D2D1::Point2F(cx - sz, cy + sz * 0.4f),
                         D2D1::Point2F(cx, cy - sz * 0.6f), br, 1.5f * s);
            dc->DrawLine(D2D1::Point2F(cx, cy - sz * 0.6f),
                         D2D1::Point2F(cx + sz, cy + sz * 0.4f), br, 1.5f * s);
            break;
        }
        case BarItemId::Battery: {
            float bw = 20.0f * s;
            float bh = 10.5f * s;
            float bx = r.left + 6.0f * s;
            float by = cy - bh * 0.5f;
            D2D1_ROUNDED_RECT body =
                D2D1::RoundedRect(D2D1::RectF(bx, by, bx + bw, by + bh),
                                  2.8f * s, 2.8f * s);
            br->SetColor(D2D1::ColorF(fg.r, fg.g, fg.b, 0.55f));
            dc->DrawRoundedRectangle(body, br, 1.15f * s);
            // Terminal nub
            dc->FillRoundedRectangle(
                D2D1::RoundedRect(
                    D2D1::RectF(bx + bw + 1.0f * s, cy - 2.0f * s,
                                bx + bw + 2.6f * s, cy + 2.0f * s),
                    0.8f * s, 0.8f * s),
                br);
            // Fill bar
            float frac =
                std::clamp(g_bar.status.batteryPct / 100.0f, 0.05f, 1.0f);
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
                    D2D1::RectF(bx + padIn, by + padIn,
                                bx + padIn + (bw - 2.0f * padIn) * frac,
                                by + bh - padIn),
                    1.3f * s, 1.3f * s),
                br);
            break;
        }
        case BarItemId::Network: {
            if (g_bar.status.netKind == 2) {
                // Ethernet icon
                dc->DrawRoundedRectangle(
                    D2D1::RoundedRect(
                        D2D1::RectF(cx - 5.5f * s, cy - 4.5f * s, cx + 5.5f * s,
                                    cy + 4.5f * s),
                        1.5f * s, 1.5f * s),
                    br, 1.35f * s);
                dc->FillRectangle(
                    D2D1::RectF(cx - 2.2f * s, cy - 1.5f * s, cx + 2.2f * s,
                                cy + 1.5f * s),
                    br);
            } else {
                // Wi-Fi 3 concentric arcs + dot
                int bars =
                    (g_bar.status.netKind == 0)
                        ? 0
                        : (g_bar.status.wifiQuality >= 70
                               ? 3
                               : (g_bar.status.wifiQuality >= 40 ? 2 : 1));
                float oy = cy + 4.2f * s;
                br->SetColor(bars > 0 ? fg
                                      : D2D1::ColorF(fg.r, fg.g, fg.b, 0.35f));
                dc->FillEllipse(
                    D2D1::Ellipse(D2D1::Point2F(cx, oy), 1.4f * s, 1.4f * s),
                    br);
                for (int b = 1; b <= 3; ++b) {
                    float rad = (2.8f + b * 2.5f) * s;
                    br->SetColor(b <= bars
                                     ? fg
                                     : D2D1::ColorF(fg.r, fg.g, fg.b, 0.28f));
                    winrt::com_ptr<ID2D1PathGeometry> arc;
                    winrt::com_ptr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(
                            arc.put())) &&
                        SUCCEEDED(arc->Open(sink.put()))) {
                        float dx = rad * 0.72f;
                        float dy = rad * 0.69f;
                        sink->BeginFigure(D2D1::Point2F(cx - dx, oy - dy),
                                          D2D1_FIGURE_BEGIN_HOLLOW);
                        sink->AddArc(D2D1::ArcSegment(
                            D2D1::Point2F(cx + dx, oy - dy),
                            D2D1::SizeF(rad, rad), 0.0f,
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
            // Crisp Apple speaker polygon + wave arcs or mute slash
            winrt::com_ptr<ID2D1PathGeometry> spk;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(spk.put())) &&
                SUCCEEDED(spk->Open(sink.put()))) {
                float sx = cx - 5.5f * s;
                sink->BeginFigure(D2D1::Point2F(sx, cy - 2.0f * s),
                                  D2D1_FIGURE_BEGIN_FILLED);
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
                dc->DrawLine(D2D1::Point2F(cx + 2.0f * s, cy - 2.6f * s),
                             D2D1::Point2F(cx + 6.6f * s, cy + 2.6f * s), br,
                             1.35f * s);
                dc->DrawLine(D2D1::Point2F(cx + 6.6f * s, cy - 2.6f * s),
                             D2D1::Point2F(cx + 2.0f * s, cy + 2.6f * s), br,
                             1.35f * s);
            } else {
                int wv = g_bar.status.volumePct >= 66
                             ? 2
                             : (g_bar.status.volumePct >= 25 ? 1 : 0);
                for (int i = 0; i <= wv; ++i) {
                    float rx = (2.8f + i * 2.2f) * s;
                    float ry = (2.6f + i * 1.8f) * s;
                    winrt::com_ptr<ID2D1PathGeometry> arc;
                    winrt::com_ptr<ID2D1GeometrySink> asink;
                    if (SUCCEEDED(g_gfx.d2dFactory->CreatePathGeometry(
                            arc.put())) &&
                        SUCCEEDED(arc->Open(asink.put()))) {
                        asink->BeginFigure(
                            D2D1::Point2F(cx + 1.2f * s + rx * 0.55f, cy - ry),
                            D2D1_FIGURE_BEGIN_HOLLOW);
                        asink->AddArc(D2D1::ArcSegment(
                            D2D1::Point2F(cx + 1.2f * s + rx * 0.55f, cy + ry),
                            D2D1::SizeF(rx, ry), 0.0f,
                            D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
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
            dc->DrawEllipse(
                D2D1::Ellipse(D2D1::Point2F(cx - 1.2f * s, cy - 1.2f * s), rad,
                              rad),
                br, 1.45f * s);
            dc->DrawLine(D2D1::Point2F(cx + 2.0f * s, cy + 2.0f * s),
                         D2D1::Point2F(cx + 5.2f * s, cy + 5.2f * s), br,
                         1.55f * s);
            break;
        }
        case BarItemId::ControlCenter: {
            // Dual toggle pills
            float pw = 13.0f * s;
            float ph = 5.4f * s;
            float pr = ph * 0.5f;
            float x0 = cx - pw * 0.5f;
            // Top pill (outlined, knob on left)
            D2D1_RECT_F topP{x0, cy - ph - 1.0f * s, x0 + pw, cy - 1.0f * s};
            dc->DrawRoundedRectangle(D2D1::RoundedRect(topP, pr, pr), br,
                                     1.15f * s);
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(topP.left + pr,
                                            (topP.top + topP.bottom) * 0.5f),
                              pr * 0.72f, pr * 0.72f),
                br);
            // Bottom pill (filled, contrasting knob on right)
            D2D1_RECT_F botP{x0, cy + 1.0f * s, x0 + pw, cy + ph + 1.0f * s};
            dc->FillRoundedRectangle(D2D1::RoundedRect(botP, pr, pr), br);
            br->SetColor(dark ? D2D1::ColorF(0.08f, 0.08f, 0.12f, 0.90f)
                              : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.92f));
            dc->FillEllipse(
                D2D1::Ellipse(D2D1::Point2F(botP.right - pr,
                                            (botP.top + botP.bottom) * 0.5f),
                              pr * 0.62f, pr * 0.62f),
                br);
            break;
        }
        default:
            break;
    }
}

void RenderFinderBar() {
    if (!g_bar.hwnd || !g_settings.enableFinderBar || !g_gfx.compositor ||
        !g_gfx.dwriteFactory) {
        return;
    }
    const float s = g_dock.scale;
    const float W = g_bar.widthPx;
    const float H = g_bar.heightPx;
    if (W < 10.0f || H < 10.0f) {
        return;
    }
    const bool dark = true;

    // Ensure foreground DrawingSurface matches bar size
    SIZE wantSz{static_cast<LONG>(std::ceil(W)),
                static_cast<LONG>(std::ceil(H))};
    if (!g_bar.fgSurface || g_bar.fgSurfSize.cx != wantSz.cx ||
        g_bar.fgSurfSize.cy != wantSz.cy) {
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

    // 3. Build left & right BarSlots (reusing cached DirectWrite TextFormats)
    g_bar.slots.clear();
    if (!g_bar.fmtReg || std::fabs(g_bar.cachedFmtScale - s) > 0.001f) {
        g_bar.fmtReg = nullptr;
        g_bar.fmtBold = nullptr;
        g_bar.fmtSmall = nullptr;
        g_bar.cachedFmtScale = s;
        g_gfx.dwriteFactory->CreateTextFormat(
            ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.0f * s,
            L"en-us", g_bar.fmtReg.put());
        g_gfx.dwriteFactory->CreateTextFormat(
            ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13.2f * s,
            L"en-us", g_bar.fmtBold.put());
        g_gfx.dwriteFactory->CreateTextFormat(
            ResolveFontFamily().c_str(), nullptr, DWRITE_FONT_WEIGHT_MEDIUM,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f * s,
            L"en-us", g_bar.fmtSmall.put());
        for (auto* f : {g_bar.fmtReg.get(), g_bar.fmtBold.get(),
                        g_bar.fmtSmall.get()}) {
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

    // Logo
    g_bar.slots.push_back(
        {static_cast<int>(BarItemId::Logo), L"", {lx, 2 * s, lx + 30 * s, H - 2 * s},
         false, false, nullptr});
    lx += 30 * s + 2 * s;

    // Active app name (bold)
    float appW =
        MeasureBarTextWidth(fmtBold.get(), g_bar.activeAppName) + itemPadX * 2;
    g_bar.slots.push_back({static_cast<int>(BarItemId::ActiveApp),
                           g_bar.activeAppName,
                           {lx, 2 * s, lx + appW, H - 2 * s}, true, false,
                           nullptr});
    lx += appW;

    // Global menus: real Win32 HMENU if present, else per-app top menus
    bool addedWin32Menus = false;
    if (!g_bar.isFinderActive && g_bar.activeHwnd &&
        IsWindow(g_bar.activeHwnd)) {
        if (HMENU hMenu = GetMenu(g_bar.activeHwnd)) {
            int cnt = std::min(GetMenuItemCount(hMenu), 10);
            for (int i = 0; i < cnt; ++i) {
                MENUITEMINFOW mii{};
                mii.cbSize = sizeof(mii);
                mii.fMask = MIIM_STRING | MIIM_SUBMENU;
                WCHAR buf[64]{};
                mii.dwTypeData = buf;
                mii.cch = ARRAYSIZE(buf);
                if (GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &mii) &&
                    buf[0]) {
                    std::wstring lbl = CleanWin32MenuLabel(buf);
                    float mw = MeasureBarTextWidth(fmtReg.get(), lbl) +
                               itemPadX * 2;
                    if (lx + mw < W * 0.56f) {
                        g_bar.slots.push_back(
                            {static_cast<int>(BarItemId::GlobalMenuBase) + i,
                             lbl, {lx, 2 * s, lx + mw, H - 2 * s}, false, false,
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
            names = {L"File", L"Edit", L"View", L"History", L"Bookmarks",
                     L"Window", L"Help"};
        } else if (IsCodeEditorExe(g_bar.activeExeName)) {
            names = {L"File", L"Edit", L"View", L"Terminal", L"Window", L"Help"};
        } else {
            names = {L"File", L"Edit", L"View", L"Window", L"Help"};
        }
        for (size_t i = 0; i < names.size(); ++i) {
            std::wstring lbl = names[i];
            float mw = MeasureBarTextWidth(fmtReg.get(), lbl) + itemPadX * 2;
            if (lx + mw < W * 0.58f) {
                g_bar.slots.push_back(
                    {static_cast<int>(BarItemId::GlobalMenuBase) +
                         static_cast<int>(i),
                     lbl, {lx, 2 * s, lx + mw, H - 2 * s}, false, false,
                     nullptr});
                lx += mw;
            }
        }
    }

    // Right side items (laid out right-to-left)
    float rx = W - 6.0f * s;
    auto pushRight = [&](BarItemId id, const std::wstring& lbl, float slotW) {
        rx -= slotW;
        g_bar.slots.push_back({static_cast<int>(id), lbl,
                               {rx, 2 * s, rx + slotW, H - 2 * s}, false, true,
                               nullptr});
        rx -= g_settings.statusGap * s;
    };

    float clockW =
        MeasureBarTextWidth(fmtReg.get(), g_bar.status.clockText) + 16.0f * s;
    pushRight(BarItemId::Clock, g_bar.status.clockText, clockW);
    pushRight(BarItemId::ControlCenter, L"", 28.0f * s);
    pushRight(BarItemId::Search, L"", 26.0f * s);
    pushRight(BarItemId::Volume, L"", 26.0f * s);
    pushRight(BarItemId::Network, L"", 26.0f * s);

    if (g_bar.status.hasBattery) {
        std::wstring pctLbl =
            g_settings.finderBarShowBatteryPct
                ? (std::to_wstring(g_bar.status.batteryPct) + L"%")
                : L"";
        float pctW =
            pctLbl.empty() ? 0.0f : (MeasureBarTextWidth(fmtSmall.get(), pctLbl) + 4 * s);
        pushRight(BarItemId::Battery, pctLbl, 32.0f * s + pctW);
    }

    if (g_settings.finderBarShowTray) {
        pushRight(BarItemId::Tray, L"", 24.0f * s);
    }

    // Make room for the status group before computing the available inset.
    auto& slots = g_bar.slots;
    float groupLeft = W, groupRight = 0;
    for (const auto& slot : slots) {
        if (!slot.isRight) continue;
        groupLeft = std::min(groupLeft, slot.rect.left);
        groupRight = std::max(groupRight, slot.rect.right);
    }
    const float centeredLeft = std::round((W - (groupRight - groupLeft)) * .5f);
    const float limit = g_settings.centerBar ? centeredLeft - 6*s : rx - 3*s;
    auto outside = [limit](const BarSlot& slot) {
        return !slot.isRight &&
               (g_settings.hideLeftMenus || slot.rect.right > limit);
    };
    slots.erase(std::remove_if(slots.begin(), slots.end(), outside), slots.end());
    lx = 0;
    for (const auto& slot : g_bar.slots) {
        if (!slot.isRight) lx = std::max(lx,slot.rect.right);
    }
    float shift = g_settings.centerBar
        ? groupLeft - centeredLeft
        : std::min(g_settings.statusInset*s, std::max(0.f,rx-lx-4*s));
    D2D1_RECT_F band{W,2*s,0,H-2*s};
    D2D1_RECT_F leftBand{W,2*s,0,H-2*s};
    for (auto& slot : g_bar.slots) {
        if (!slot.isRight) {
            leftBand.left=std::min(leftBand.left,slot.rect.left);
            leftBand.right=std::max(leftBand.right,slot.rect.right);
            continue;
        }
        slot.rect.left -= shift;
        slot.rect.right -= shift;
        band.left = std::min(band.left,slot.rect.left);
        band.right = std::max(band.right,slot.rect.right);
        if (slot.id == static_cast<int>(BarItemId::ControlCenter) && g_cc.open) {
            auto mr = g_dock.monitorRect;
            POINT anchor = PanelPosition(mr, g_bar.windowRect.left + int(slot.rect.right),
                                         H,s,g_cc.layout,g_settings);
            int x = anchor.x, y = anchor.y;
            if (x != g_cc.posX || y != g_cc.posY) {
                g_liquidCapture.forceFullCopy = true;
                g_cc.posX=x;
                g_cc.posY=y;
                SetWindowPos(g_cc.hwnd,nullptr,x,y,0,0,SWP_NOACTIVATE|SWP_NOZORDER|SWP_NOSIZE);
                MaskCenterShade(CenterOffset(centerMotion.visible));
                if (WantOpticalLiquidGlass()) PostMessageW(g_bar.hwnd,kWmAppGlassFrame,0,0);
            }
        }
    }
    // Paint foreground surface
    D2D1_COLOR_F fg = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.94f)
                           : D2D1::ColorF(0.06f, 0.06f, 0.09f, 0.94f);
    D2D1_COLOR_F pillBg = dark ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f)
                               : D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.10f);
    DrawCompositionSurface(g_bar.fgSurface, [&](ID2D1DeviceContext* dc) {
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        winrt::com_ptr<ID2D1SolidColorBrush> br;
        dc->CreateSolidColorBrush(fg, br.put());

        // A single fade spans both groups and reaches zero at the bottom edge.
        const float shade = g_settings.topShade*.01f;
        if (g_settings.topBackground==TopBackground::Fade && shade>0.f) {
            D2D1_GRADIENT_STOP stops[] = {
                {0.f,D2D1::ColorF(0,0,0,shade)},
                {.43f,D2D1::ColorF(0,0,0,shade*.60f)},
                {1.f,D2D1::ColorF(0,0,0,0.f)}};
            winrt::com_ptr<ID2D1GradientStopCollection> collection;
            winrt::com_ptr<ID2D1LinearGradientBrush> fade;
            if (SUCCEEDED(dc->CreateGradientStopCollection(stops,3,collection.put())) &&
                SUCCEEDED(dc->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(0,0),D2D1::Point2F(0,H)),collection.get(),fade.put())))
                dc->FillRectangle(D2D1::RectF(0,0,W,H),fade.get());
        } else if (g_settings.topBackground==TopBackground::Pill && shade>0.f) {
            br->SetColor(D2D1::ColorF(.025f,.03f,.055f,shade));
            for (auto r:{leftBand,band}) if (r.right>r.left)
                dc->FillRoundedRectangle(D2D1::RoundedRect(r,(H-4*s)*.5f,(H-4*s)*.5f),br.get());
        }
        for (const auto& sl : g_bar.slots) {
            const auto itemInk=fg;
            bool active =
                (sl.id == g_bar.openSlotId || sl.id == g_bar.hoveredSlotId);
            if (active) {
                br->SetColor(pillBg);
                dc->FillRoundedRectangle(
                    D2D1::RoundedRect(sl.rect, 5.5f * s, 5.5f * s), br.get());
            }

            if (sl.id == static_cast<int>(BarItemId::Logo) ||
                sl.id == static_cast<int>(BarItemId::Tray) ||
                sl.id == static_cast<int>(BarItemId::Network) ||
                sl.id == static_cast<int>(BarItemId::Volume) ||
                sl.id == static_cast<int>(BarItemId::Search) ||
                sl.id == static_cast<int>(BarItemId::ControlCenter)) {
                DrawFinderBarVectorIcon(dc, br.get(),
                                        static_cast<BarItemId>(sl.id), sl.rect,
                                        s, itemInk, dark);
            } else if (sl.id == static_cast<int>(BarItemId::Battery)) {
                DrawFinderBarVectorIcon(dc, br.get(), BarItemId::Battery,
                                        sl.rect, s, itemInk, dark);
                if (!sl.label.empty()) {
                    D2D1_RECT_F tr{sl.rect.left + 30.0f * s, sl.rect.top,
                                   sl.rect.right - 2.0f * s, sl.rect.bottom};
                    br->SetColor(itemInk);
                    dc->DrawText(sl.label.c_str(),
                                 static_cast<UINT32>(sl.label.size()),
                                 fmtSmall.get(), tr, br.get());
                }
            } else if (!sl.label.empty()) {
                IDWriteTextFormat* fmt = sl.bold ? fmtBold.get() : fmtReg.get();
                D2D1_RECT_F tr{sl.rect.left + itemPadX, sl.rect.top,
                               sl.rect.right - itemPadX, sl.rect.bottom};
                br->SetColor(itemInk);
                dc->DrawText(sl.label.c_str(),
                             static_cast<UINT32>(sl.label.size()), fmt, tr,
                             br.get());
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
    if (sl.id == static_cast<int>(BarItemId::Volume) &&
        g_settings.volumeButton != 2) {
        if (g_settings.volumeButton==0 && g_settings.embeddedMixer) {
            for (auto& slot:g_bar.slots) {
                if (slot.id==static_cast<int>(BarItemId::ControlCenter)) {
                    rightX=barRc.left+int(slot.rect.right);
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
    } else if (sl.id >= static_cast<int>(BarItemId::GlobalMenuBase) &&
               sl.id < 90) {
        entries = BuildGlobalMenuByTitle(sl.label, sl.win32Sub);
    } else if (sl.id == static_cast<int>(BarItemId::Battery)) {
        std::wstring stLine =
            L"Battery: " + std::to_wstring(g_bar.status.batteryPct) + L"% (" +
            (g_bar.status.batteryCharging
                 ? L"Charging"
                 : (g_bar.status.batteryAc ? L"Plugged In" : L"On Battery")) +
            L")";
        entries.push_back(
            {MenuEntry::Type::Action, stLine, false, false, nullptr, {}});
        if (g_bar.status.batteryRemainSec > 60 && !g_bar.status.batteryAc) {
            int mins = g_bar.status.batteryRemainSec / 60;
            std::wstring rem = std::to_wstring(mins / 60) + L"h " +
                               std::to_wstring(mins % 60) + L"m remaining";
            entries.push_back(
                {MenuEntry::Type::Action, rem, false, false, nullptr, {}});
        }
        entries.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action, L"Power & Battery Settings\u2026",
                           false, true,
                           [] { OpenShellUri(L"ms-settings:powersleep"); }, {}});
    } else if (sl.id == static_cast<int>(BarItemId::Network)) {
        std::wstring netLine =
            g_bar.status.netKind == 1
                ? (L"Wi-Fi: " + (g_bar.status.wifiSsid.empty()
                                     ? L"Connected"
                                     : g_bar.status.wifiSsid) +
                   L" (" + std::to_wstring(g_bar.status.wifiQuality) + L"%)")
                : (g_bar.status.netKind == 2 ? L"Ethernet: Connected"
                                             : L"Offline");
        entries.push_back(
            {MenuEntry::Type::Action, netLine, false, false, nullptr, {}});
        entries.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action, L"Available Networks\u2026",
                           false, true,
                           [] { OpenShellUri(L"ms-availablenetworks:"); }, {}});
        entries.push_back({MenuEntry::Type::Action, L"Network Settings\u2026",
                           false, true,
                           [] { OpenShellUri(L"ms-settings:network"); }, {}});
    } else if (sl.id == static_cast<int>(BarItemId::Volume)) {
        entries.push_back({MenuEntry::Type::Action,
                           g_bar.status.muted ? L"Unmute Sound" : L"Mute Sound",
                           g_bar.status.muted, true,
                           [] {
                               ToggleSystemMute();
                               PollAudioStatus(g_bar.status);
                               RenderFinderBar();
                           },
                           {}});
        entries.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        for (int lv : {100, 75, 50, 25}) {
            entries.push_back(
                {MenuEntry::Type::Action,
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
        entries.push_back(
            {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
        entries.push_back({MenuEntry::Type::Action, L"Sound Settings\u2026",
                           false, true,
                           [] { OpenShellUri(L"ms-settings:sound"); }, {}});
    }

    if (entries.empty()) {
        return;
    }
    CloseAllMenus();
    g_bar.openSlotId = sl.id;
    RenderFinderBar();
    OpenGlassMenuPopup(g_menus.mainPopup, std::move(entries),
                       POINT{leftX, anchorY}, false, false);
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
void SetBarGlassMaintenanceTimer(bool on);
void RefreshBarOpticalGlassPlates();
void CheckBarFullscreenState();
void StopBarWinEventHook();

LRESULT CALLBACK FinderBarWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    try {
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
                    if (g_bar.hiddenForFullscreen) return 0;
                    if (WantOpticalLiquidGlass() && !g_liquidCapture.frozen && !g_liquidCapture.useGdi)
                        RefreshBarOpticalGlassPlates();
                    bool changed = g_bar.hwnd && PollFinderBarStatus(false);
                    if (changed) RenderFinderBar();
                    if (g_cc.open && centerTools.page==CenterPage::Mixer) {
                        centerTools.readLevels();
                        RenderControlCenter();
                    } else if (g_cc.open && centerTools.page==CenterPage::Home && (changed || shownTrack.playing))
                        RenderControlCenter();
                    return 0;
                }
                if (wp == kTimerGlassMaintenance || wp == kTimerGdiGlass) {
                    RefreshBarOpticalGlassPlates();
                    return 0;
                }
                if (wp == kTimerFullscreenCheck) {
                    CheckBarFullscreenState();
                    if (!g_bar.hiddenForFullscreen) KillTimer(hwnd,kTimerFullscreenCheck);
                    return 0;
                }
                break;
            case kWmTrackChanged:
                if (g_cc.open && (g_settings.horizontalMedia ||
                                  g_settings.verticalPanel)) {
                    {
                        std::lock_guard guard(mediaFeed.lock);
                        shownTrack = mediaFeed.latest;
                    }
                    if (centerTools.page==CenterPage::Home) RenderControlCenter();
                }
                return 0;
            case kWmAppGlassFrame:
                g_liquidCapture.framePosted.store(false,
                                                  std::memory_order_release);
                RefreshBarOpticalGlassPlates();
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
                if (!g_cc.open) return 0;
                int right=g_cc.posX+int(g_cc.widthPx);
                for(const auto& slot:g_bar.slots)
                    if(slot.id==int(BarItemId::ControlCenter))
                        right=g_bar.windowRect.left+int(slot.rect.right);
                CloseControlCenter();
                if(wp==1) g_settings.pureBlur=!g_settings.pureBlur;
                else g_settings.verticalPanel=!g_settings.verticalPanel;
                centerSwitching=true;
                try { OpenControlCenterPopup(right); }
                catch (...) { centerSwitching=false; CloseControlCenter(); throw; }
                centerSwitching=false;
                return 0;
            }
            case kWmAppSettings:
                CloseAllFinderBarPopups();
                ShutdownLiquidCapture();
                LoadSettings();
                g_liquidCapture.consecutiveFailures = 0;
                g_liquidCapture.unsupported = false;
                g_liquidCapture.useGdi = false;
                ResizeFinderBarForMonitor();
                UpdateTopAppBarReservation();
                PollFinderBarStatus(true);
                RenderFinderBar();
                SetBarGlassMaintenanceTimer(WantOpticalLiquidGlass());
                return 0;
            case WM_SETTINGCHANGE:
                if (lp && _wcsicmp(reinterpret_cast<PCWSTR>(lp),
                                   L"ImmersiveColorSet") == 0) {
                    UpdateGlassAppearance();
                    RenderFinderBar();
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
                SetBarGlassMaintenanceTimer(WantOpticalLiquidGlass());
                return 0;
            case kWmAppQuit:
                g_quitting = true;
                StopBarWinEventHook();
                CloseAllMenus();
                CloseAllFinderBarPopups();
                KillTimer(hwnd, kTimerFinderBarStatus);
                SetBarGlassMaintenanceTimer(false);
                g_bar.glassMaintenanceTimerActive = false;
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
                if (hit != g_bar.hoveredSlotId) {
                    g_bar.hoveredSlotId = hit;
                    RenderFinderBar();
                    // top menu hover-scrubbing while a bar menu is open
                    if (g_bar.openSlotId != -1 && hit != -1 &&
                        hit != g_bar.openSlotId && g_menus.mainPopup.open &&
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
                    CloseAllMenus();
                    CloseAllFinderBarPopups();
                    return 0;
                }
                if (g_cc.open && (hit==-1 || hit==g_bar.openSlotId)) {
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
                        OpenMenuForFinderBarSlot(sl);
                        break;
                    }
                }
                return 0;
            }
            case WM_RBUTTONUP: {
                POINT pt{static_cast<short>(LOWORD(lp)),
                         static_cast<short>(HIWORD(lp))};
                ClientToScreen(hwnd, &pt);
                CloseAllFinderBarPopups();
                CloseAllMenus();
                std::vector<MenuEntry> m;
                m.push_back({MenuEntry::Type::Action,
                             g_dock.darkMode ? L"Switch to Light Mode"
                                             : L"Switch to Dark Mode",
                             false, true,
                             [] {
                                 ToggleWindowsDarkModeLive();
                                 UpdateGlassAppearance();
                                 RenderFinderBar();
                             },
                             {}});
                if (g_settings.finderBarShowTray) {
                    m.push_back({MenuEntry::Type::Action, L"Refresh Tray Icons",
                                 false, true, [] { RequestShellTrayIcons(); }, {}});
                }
                m.push_back(
                    {MenuEntry::Type::Separator, L"", false, false, nullptr, {}});
                m.push_back({MenuEntry::Type::Action,
                             L"Liquid Deck Settings\u2026", false, true,
                             [] { OpenWindhawkUi(); }, {}});
                OpenGlassMenuPopup(g_menus.mainPopup, std::move(m), pt, false,
                                   false);
                return 0;
            }
            case WM_MOUSEWHEEL: {
                POINT pt{static_cast<short>(LOWORD(lp)),
                         static_cast<short>(HIWORD(lp))};
                ScreenToClient(hwnd, &pt);
                int hit = HitTestFinderBarSlot(static_cast<float>(pt.x),
                                               static_cast<float>(pt.y));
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
    bool want = g_settings.enableFinderBar &&
                g_settings.finderBarReserveSpace && !g_quitting;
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
    int thick = static_cast<int>(
        std::ceil(static_cast<float>(g_settings.finderBarHeight) * s));
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = g_bar.topAppBarHwnd;
    abd.uCallbackMessage = kWmAppAppBar;
    if (!g_bar.topAppBarRegistered) {
        // FALSE also means the appbar is already registered, e.g. after a
        // TaskbarCreated that wasn't an actual Explorer restart.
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
    if (!g_settings.enableFinderBar) {
        ShowWindow(g_bar.hwnd, SW_HIDE);
        RemoveTopAppBar();
        return;
    }
    HMONITOR mon = GetPrimaryMonitor();
    MONITORINFO mi{.cbSize = sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) {
        return;
    }
    g_bar.scale = GetMonitorDpiScale(mon);
    int w = mi.rcMonitor.right - mi.rcMonitor.left;
    int h = static_cast<int>(
        std::ceil(static_cast<float>(g_settings.finderBarHeight) * g_bar.scale));
    g_bar.widthPx = static_cast<float>(w);
    g_bar.heightPx = static_cast<float>(h);
    g_bar.windowRect = {mi.rcMonitor.left, mi.rcMonitor.top,
                        mi.rcMonitor.left + w, mi.rcMonitor.top + h};
    SetWindowPos(g_bar.hwnd, HWND_TOPMOST, mi.rcMonitor.left, mi.rcMonitor.top,
                 w, h,
                 SWP_NOACTIVATE |
                     (g_bar.hiddenForFullscreen ? SWP_HIDEWINDOW : 0));
    UpdateTopAppBarReservation();
    RenderFinderBar();
    if (!g_bar.hiddenForFullscreen && !IsWindowVisible(g_bar.hwnd))
        ShowWindow(g_bar.hwnd,SW_SHOWNOACTIVATE);
}

void SyncFinderBarFullscreenVisibility(bool hidden) {
    if (g_bar.hiddenForFullscreen == hidden) {
        return;
    }
    g_bar.hiddenForFullscreen = hidden;
    if (g_bar.hwnd && g_settings.enableFinderBar) {
        if (hidden) {
            CloseAllFinderBarPopups();
            ShowWindow(g_bar.hwnd, SW_HIDE);
            g_liquidCapture.watching = false;
            SetBarGlassMaintenanceTimer(false);
            SetTimer(g_bar.hwnd,kTimerFullscreenCheck,240,nullptr);
        } else {
            g_liquidCapture.consecutiveFailures = 0;
            g_liquidCapture.unsupported = false;
            g_liquidCapture.useGdi = false;
            g_liquidCapture.forceFullCopy = true;
            SetWindowPos(g_bar.hwnd,HWND_TOPMOST,0,0,0,0,
                         SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_SHOWWINDOW);
            PostMessageW(g_bar.hwnd,kWmAppGlassFrame,0,0);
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

    g_bar.trayClientHwnd = CreateWindowExW(
        0, kTrayClientClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr,
        hInst, nullptr);

    g_bar.topAppBarHwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kTopAppBarClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, hInst,
        nullptr);
    if (g_bar.topAppBarHwnd) {
        SetLayeredWindowAttributes(g_bar.topAppBarHwnd, 0, 0, LWA_ALPHA);
    }

    g_bar.hwnd = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TOPMOST |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kFinderBarClassName, L"Liquid Deck", WS_POPUP, 0, 0, 100, 28,
        nullptr, nullptr, hInst, nullptr);
    if (!g_bar.hwnd) {
        return;
    }
    g_dock.hwnd = g_bar.hwnd;
    g_dock.taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
    g_msgOpenDockSettings =
        RegisterWindowMessageW(L"WindhawkMacOSTahoe_OpenDockSettings");
    SetBarGlassMaintenanceTimer(WantOpticalLiquidGlass());
    SetLayeredWindowAttributes(g_bar.hwnd, 0, 255, LWA_ALPHA);
    const BOOL hb = TRUE;
    DwmSetWindowAttribute(g_bar.hwnd, kDwmUseHostBackdropBrush, &hb,
                          sizeof(hb));

    auto& c = g_gfx.compositor;
    auto desk = c.as<ICompositorDesktopInteropLocal>();
    if (SUCCEEDED(desk->CreateDesktopWindowTarget(
            g_bar.hwnd, TRUE, winrt::put_abi(g_bar.target))) &&
        g_bar.target) {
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
    UnregisterClassW(kCenterShadeClass,hInst);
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
    s.pureBlur = ReadWhStringSetting(L"panelMaterial") == L"blur";
    s.blurRadius = std::clamp(Wh_GetIntSetting(L"blurRadius"), 0, 40);
    s.blurContrast = std::clamp(Wh_GetIntSetting(L"blurContrast"), -100, 100);
    s.blurSaturation = std::clamp(Wh_GetIntSetting(L"blurSaturation"), 0, 200);
    auto top = ReadWhStringSetting(L"topBackground");
    s.topBackground = top==L"none" ? TopBackground::None :
                      top==L"pill" ? TopBackground::Pill : TopBackground::Fade;
    s.topShade = std::clamp(Wh_GetIntSetting(L"topShade"), 0, 95);
    if (place == L"wideBottom") s.musicPlace = MusicPlace::Horizontal;
    if (place == L"side") s.musicPlace = MusicPlace::Left;
    if (place == L"top") s.musicPlace = MusicPlace::Top;
    if (place == L"bottom") s.musicPlace = MusicPlace::Bottom;
    auto shape = ReadWhStringSetting(L"controlShape");
    if (shape == L"rounded") s.controlShape = ControlShape::Rounded;
    if (shape == L"square") s.controlShape = ControlShape::Square;
    s.musicWidth = std::clamp(Wh_GetIntSetting(L"musicWidth"), 220, 540);
    s.mediaRadius = std::clamp(Wh_GetIntSetting(L"mediaRadius"), 5, 46);
    s.panelX = std::clamp(Wh_GetIntSetting(L"panelX"), -1600, 1600);
    s.panelY = std::clamp(Wh_GetIntSetting(L"panelY"), 0, 1200);
    s.iconSize = std::clamp(Wh_GetIntSetting(L"iconSize"), 12, 23);
    s.sliderHeight = std::clamp(Wh_GetIntSetting(L"sliderHeight"), 4, 18);
    s.statusGap = std::clamp(Wh_GetIntSetting(L"statusGap"), 0, 14);
    s.segmented = Wh_GetIntSetting(L"segmented") != 0;
    s.centerBar = ReadWhStringSetting(L"barPosition") == L"center";
    s.hideLeftMenus = Wh_GetIntSetting(L"hideLeftMenus") != 0;
    s.controlDarkness = std::clamp(Wh_GetIntSetting(L"controlDarkness"), 0, 80);
    s.dimScreen=Wh_GetIntSetting(L"dimScreen")!=0;
    s.dimOpacity=std::clamp(Wh_GetIntSetting(L"dimOpacity"),0,85);
    s.centerAnimations=Wh_GetIntSetting(L"centerAnimations")!=0;
    s.animationMs=std::clamp(Wh_GetIntSetting(L"animationMs"),150,550);
    s.showBrightness = Wh_GetIntSetting(L"showBrightness") != 0;
    s.verticalPanel = ReadWhStringSetting(L"panelStyle") != L"classic";
    auto position=ReadWhStringSetting(L"sliderPosition");
    s.sliderPosition=position==L"right"?2:position==L"bottom"?1:0;
    s.sliderWidth=std::clamp(Wh_GetIntSetting(L"verticalWidth"),75,100);
    s.printable=ReadWhStringSetting(L"printMode")==L"always";
    s.liquidBlack=std::clamp(Wh_GetIntSetting(L"liquidBlack"),0,85);
    s.liquidBlur=std::clamp(Wh_GetIntSetting(L"liquidBlur"),0,16);
    s.iconSaturation = std::clamp(Wh_GetIntSetting(L"iconSaturation"), 0, 300);
    s.compatCapture = ReadWhStringSetting(L"liveCapture") == L"compat";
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
    s.tileFps = std::clamp(Wh_GetIntSetting(L"tileFps"), 5, 60);

    s.finderBarHeight =
        std::clamp(Wh_GetIntSetting(L"finderBarHeight"), 22, 40);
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

    s.glassEdgeDepth = std::clamp(Wh_GetIntSetting(L"glassEdgeDepth"), 0, 100);
    s.glassEdgeStrength =
        std::clamp(Wh_GetIntSetting(L"glassEdgeStrength"), 0, 100);
    s.finderBarDesktopName = ReadWhStringSetting(L"finderBarDesktopName");
    if (s.finderBarDesktopName.empty()) {
        s.finderBarDesktopName = L"File Explorer";
    }
    s.finderBarReserveSpace =
        Wh_GetIntSetting(L"finderBarReserveSpace") != 0;
    s.finderBarShowSeconds = Wh_GetIntSetting(L"finderBarShowSeconds") != 0;
    s.finderBarShow24h = Wh_GetIntSetting(L"finderBarShow24h") != 0;
    s.finderBarShowBatteryPct =
        Wh_GetIntSetting(L"finderBarShowBatteryPct") != 0;
    s.finderBarShowTray = Wh_GetIntSetting(L"finderBarShowTray") != 0;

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
                bool isDesktop =
                    _wcsicmp(cls, L"Progman") == 0 ||
                    _wcsicmp(cls, L"WorkerW") == 0 ||
                    _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
                    _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
                if (!isDesktop) {
                    RECT rc{};
                    if (SUCCEEDED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS,
                                                         &rc,sizeof(rc))) ||
                        GetWindowRect(fg, &rc)) {
                        const RECT& mr = g_dock.monitorRect;
                        if (rc.left <= mr.left && rc.top <= mr.top &&
                            rc.right >= mr.right && rc.bottom >= mr.bottom) {
                            fs = !IsSnipOverlay(fg);
                        }
                    }
                }
            }
        }
    }
    if (!fs && !g_bar.hiddenForFullscreen && g_settings.enableFinderBar &&
        g_bar.hwnd && !IsWindowVisible(g_bar.hwnd)) {
        g_bar.hiddenForFullscreen = true;
    }
    if (fs != g_dock.fullscreenHidden || fs != g_bar.hiddenForFullscreen) {
        g_dock.fullscreenHidden = fs;
        SyncFinderBarFullscreenVisibility(fs);
    }
}

void CALLBACK BarWinEventProc(HWINEVENTHOOK,
                              DWORD event,
                              HWND hwnd,
                              LONG,
                              LONG,
                              DWORD,
                              DWORD) {
    if (g_quitting || !g_bar.hwnd) {
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        FinderBarUpdateActiveApp(hwnd);
        SetTimer(g_bar.hwnd, kTimerFullscreenCheck, 120, nullptr);
    } else if (event == EVENT_SYSTEM_MOVESIZEEND ||
               event == EVENT_SYSTEM_MINIMIZESTART ||
               event == EVENT_SYSTEM_MINIMIZEEND) {
        SetTimer(g_bar.hwnd, kTimerFullscreenCheck, 120, nullptr);
    }
}

void StartBarWinEventHook() {
    if (!g_barWinHook) {
        g_barWinHook = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND, nullptr,
            BarWinEventProc, 0, 0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    }
}

void StopBarWinEventHook() {
    if (g_barWinHook) {
        UnhookWinEvent(g_barWinHook);
        g_barWinHook = nullptr;
    }
}

void SetBarGlassMaintenanceTimer(bool on) {
    if (!g_bar.hwnd || on == g_bar.glassMaintenanceTimerActive) {
        return;
    }
    g_bar.glassMaintenanceTimerActive = on;
    if (on) {
        SetTimer(g_bar.hwnd, kTimerGlassMaintenance, 85, nullptr);
    } else {
        KillTimer(g_bar.hwnd, kTimerGlassMaintenance);
    }
}

// The GDI capture has no frame events, so it is polled. 0 stops the timer.
void SetGdiGlassTimer(UINT ms) {
    if (!g_bar.hwnd || ms == g_liquidCapture.gdiInterval) return;
    g_liquidCapture.gdiInterval = ms;
    if (ms) SetTimer(g_bar.hwnd, kTimerGdiGlass, ms, nullptr);
    else KillTimer(g_bar.hwnd, kTimerGdiGlass);
}

void RefreshBarOpticalGlassPlates() {
    auto& c=g_liquidCapture;
    const bool want=WantOpticalLiquidGlass() && !g_bar.hiddenForFullscreen &&
                    !c.frozen && c.excludedApplied && IsWindowVisible(g_cc.hwnd);
    c.watching.store(want,std::memory_order_relaxed);
    if (!want) {
        SetBarGlassMaintenanceTimer(false);
        SetGdiGlassTimer(0);
        return;
    }
    RECT rc{};
    if (!GetWindowRect(g_cc.hwnd,&rc)) return;
    InflateRect(&rc,12,12);
    UpdateLiquidCaptureWatchedRegions({rc});
    bool ready=EnsureLiquidCaptureReady();
    SetGdiGlassTimer(c.useGdi ? 1000u/g_settings.tileFps : 0);
    if (ready) {
        panelLenses.paint(g_cc.glassContainer,g_cc.uiVisual,g_cc.posX,g_cc.posY,false);
    }
    // Consume a final frame even if it arrived during the FPS throttle.
    const bool pending = !ready || panelLenses.rendered!=c.frameId ||
        (c.worker && c.worker->copied.load(std::memory_order_acquire)!=c.takenCopies);
    SetBarGlassMaintenanceTimer(!c.useGdi && pending);
}

HWND GetGlassNotifyHwnd() {
    return g_bar.hwnd;
}

void OnGraphicsDeviceLost() {
    ShutdownLiquidCapture();
    ResetFinderBarGpuResources();
    RenderFinderBar();
    SetBarGlassMaintenanceTimer(WantOpticalLiquidGlass());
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
        for (int i = 0;
             i < 100 && shutdown.Status() == wf::AsyncStatus::Started; ++i) {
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

DWORD WINAPI UiThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT oleHr = OleInitialize(nullptr);

    HMODULE hCoreMsg = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    using CreateDispatcherQueueController_t = HRESULT(WINAPI*)(
        DispatcherQueueOptions,
        ABI::Windows::System::IDispatcherQueueController**);
    auto createDqc = hCoreMsg
                         ? reinterpret_cast<CreateDispatcherQueueController_t>(
                               GetProcAddress(hCoreMsg,
                                              "CreateDispatcherQueueController"))
                         : nullptr;

    HMODULE hSelf = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&UiThreadProc), &hSelf);

    bool ok = false;
    try {
        DispatcherQueueOptions opts{
            .dwSize = sizeof(opts),
            .threadType = DQTYPE_THREAD_CURRENT,
            .apartmentType = DQTAT_COM_NONE,
        };
        if (createDqc &&
            SUCCEEDED(createDqc(
                opts,
                reinterpret_cast<
                    ABI::Windows::System::IDispatcherQueueController**>(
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

    if (ok) {
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    StopBarWinEventHook();
    CloseAllMenus();
    mediaFeed.shutdown();
    ShutdownFinderBar(hSelf);
    UnregisterClassW(kMenuClassName, hSelf);
    ShutdownLiquidCapture();
    g_dock.hostBackdrop = nullptr;
    g_gfx.Shutdown();
    ShutdownDispatcherQueue();
    if (SUCCEEDED(oleHr)) {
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
    if (g_bar.hwnd) {
        PostMessageW(g_bar.hwnd, kWmAppQuit, 0, 0);
    } else if (g_uiThreadId) {
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 5000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions (plus explorer.exe tray-mirror dispatch).
// Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
////////////////////////////////////////////////////////////////////////////////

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
    if (g_isExplorerProcess || !g_isToolModProcessLauncher) {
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
