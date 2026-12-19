// ==WindhawkMod==
// @id              dynamic-notch
// @name            Dynamic Notch
// @description     Rounded Acrylic Dynamic Notch & Capsule overlay with VSync spring motion, Media, Audio, Shelf, Calendar, and System Monitor
// @version         1.0.0
// @author          Zizie
// @github          https://github.com/Conk999
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -luser32 -ldwmapi -lcoremessaging -ld3d11 -ld2d1 -ldwrite -lole32 -lwindowsapp -lwinhttp -lwindowscodecs -lshell32 -liphlpapi -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Notch

![Media Tab](https://i.imgur.com/yYu4UhR.png)
![Audio Tab](https://i.imgur.com/FrwW9pS.png)
![Shelf Tab](https://i.imgur.com/hGCaFEr.png)
![Calendar Tab](https://i.imgur.com/1wNEDL7.png)
![System Tab](https://i.imgur.com/ncwjvD9.png)

A native Windows 11 Dynamic Notch / Dynamic Island tool mod running in a
dedicated process with hardware-accelerated rounded Acrylic Gaussian blur
(`Windows.UI.Composition` `HostBackdropBrush` + `CompositionGeometricClip`) and
DWM VSync-locked dual-axis spring physics.

## Features
- **True Rounded Liquid Glass & Acrylic**: Real desktop Gaussian blur + color
  vibrance (`Windows.UI.Composition` `HostBackdropBrush` + `ColorMatrixEffect`
  with active DWM backdrop attributes and zero legacy GDI window regions)
  clipped to the exact Capsule pill or curved Notch silhouette.
- **4 Glass Themes**: **Liquid Glass** (crystal-clear optical glass with
  diagonal refractive rims and top lens sheen), **Acrylic Smoke**, **Acrylic
  Obsidian**, and **Acrylic Frost**.
- **VSync Spring Motion**: Locked 1:1 to your monitor refresh rate
  (60/120/144/165/240Hz) with smooth sliding hover/click tab transitions and
  low idle CPU.
- **Media (SMTC)**: Live now-playing title, artist, album art, clickable
  seekable timeline bar, compact equalizer, and Prev / Play-Pause / Next
  controls.
- **Audio (Input & Output + Mute / Deafen)**: Switch default Speaker &
  Microphone directly from the notch, drag live volume sliders (or scroll the
  mouse wheel on the compact pill), and toggle **Mute Mic** & Discord-style
  **Deafen**.
- **File Shelf & Clipboard History**: Drag & drop files directly onto the notch
  (or click **+ Add**) to pin quick-access files, drag pinned files right back
  out into any app (Explorer, Chrome, Discord, Desktop) or click to copy for
  instant `Ctrl+V`, and browse automatically captured text clipboard history.
- **Calendar & Schedule (ICS / Google Calendar)**: Side-by-side monthly
  calendar and daily agenda with recurring event (`RRULE` + `EXDATE`) support,
  one-click **Paste ICS**, and allowlisted **Join** buttons for Google Meet,
  Zoom, and Microsoft Teams links.
- **System Monitor**: Live CPU, RAM, Battery/Power, and Network download/upload
  rates plus quick **Capsule / Notch**, **Theme**, and **Blur** toggles.

## Adding Google Calendar (ICS)
1. Open Google Calendar -> **Settings** -> pick your calendar -> **Integrate
   calendar**.
2. Copy the **Secret address in iCal format**
   (`https://calendar.google.com/calendar/ical/.../basic.ics`).
3. Click **Paste ICS** inside the Calendar tab (or paste it into **ICS Calendar
   URLs** in this mod's Windhawk Settings).

## Network access
- **Offline by default**: No external server is contacted until you add one or
  more ICS calendar URLs.
- **What is sent/received**: Only an HTTPS `GET` request (with user agent
  `WindhawkDynamicNotch/1.0`, `webcal://` rewritten to `https://`) is sent to
  the host(s) you configure, receiving up to 4 MB of ICS calendar text.
- **When**: At startup, whenever your URL list changes, periodically every
  `calendarSyncMinutes` (default 15 minutes), and when clicking **Sync**.
  Removing all URLs stops all network activity.

## Why a separate mod?
**Dynamic Notch** brings together an optical **Liquid Glass** theme (saturation
boost + diagonal refractive rims + top lens sheen), CoreAudio Input & Output
device switching with Discord-style **Deafen** (restored on unload),
allowlisted 1-click **Join** buttons for Meet/Zoom/Teams from ICS agendas, and
hover-to-switch tabs inside a single VSync-paced spring overlay.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- style: capsule
  $name: Shape style
  $description: Capsule (floating pill) or Notch (top-attached curved notch). Right-click the notch anytime to toggle live.
  $options:
  - capsule: Capsule (Dynamic Island pill)
  - notch: Notch (Top-attached curved notch)
- theme: liquid
  $name: Glass theme
  $options:
  - liquid: Liquid Glass (Crystal refractive glass)
  - smoke: Acrylic Smoke (Dark smoked glass)
  - obsidian: Acrylic Obsidian (Deep dark glass)
  - frost: Acrylic Frost (Light frosted glass)
- compactWidth: 224
  $name: Compact width (px)
- compactHeight: 34
  $name: Compact height (px)
- expandedWidth: 456
  $name: Expanded width (px)
- expandedHeight: 216
  $name: Expanded height (px)
- topOffset: 8
  $name: Top margin in Capsule mode (px)
- blurAmount: 36
  $name: Acrylic blur strength (sigma)
  $description: Gaussian blur radius (0 to 60). 32-40 gives a deep, silky File Explorer-style frosted blur.
- tintOpacity: 36
  $name: Glass tint opacity (%)
  $description: Smoked glass tint opacity (10 to 90). Lower values let more desktop blur shine through.
- animationFeel: spring
  $name: Animation feel
  $options:
  - spring: Dynamic Island Spring (silky with subtle bounce)
  - smooth: Critically Damped Smooth (zero overshoot)
  - snappy: Snappy Fast
- animationSpeed: 100
  $name: Animation speed (%)
  $description: Speed multiplier (50 to 200).
- expandOnHover: true
  $name: Expand on hover
- switchTabOnHover: true
  $name: Switch tabs on hover
  $description: Automatically switch between Media, Audio, Shelf, Calendar, and System when hovering over a tab (clicking still works).
- enableClipboardHistory: true
  $name: Enable clipboard history
  $description: Capture copied text in the Shelf tab (automatically skips password-manager entries marked private).
- hideOnFullscreen: true
  $name: Auto-hide in fullscreen apps
- icsUrls:
  - ""
  $name: ICS Calendar URLs or local .ics paths
  $description: Paste Google Calendar Secret iCal URLs (https://... or webcal://...) or local .ics file paths.
- calendarSyncMinutes: 15
  $name: Calendar auto-sync interval (minutes)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <ole2.h>
#include <dwmapi.h>
#include <dispatcherqueue.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include <wincodec.h>
#include <shellapi.h>
#include <shlobj.h>
#include <commdlg.h>
#include <winhttp.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <propidl.h>
#include <propsys.h>
#include <windows.ui.composition.interop.h>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// ============================================================================
// Missing MinGW Windows SDK COM Interop Interfaces (Standard Official UUIDs)
// ============================================================================

enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN = 0,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT = 1,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX = 2,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY = 3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ = 4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW = 5,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4 = 6,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES = 7,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE = 8,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3 = 9,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4 = 10,
};

struct IGraphicsEffectD2D1Interop : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGraphicsEffectD2D1Interop, 0x2FC57384, 0xA068, 0x44D7, 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77)

struct IGeometrySource2DInterop : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(
        ID2D1Factory* factory,
        ID2D1Geometry** result) = 0;
};
__CRT_UUID_DECL(IGeometrySource2DInterop, 0x0657AF73, 0x53FD, 0x47CF, 0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3)

struct ICompositorDesktopInterop : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(
        HWND hwndTarget,
        BOOL isTopmost,
        void** result) = 0;
};
__CRT_UUID_DECL(ICompositorDesktopInterop, 0x29E691FA, 0x4567, 0x4DCA, 0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07)

struct ICompositionDrawingSurfaceInterop : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(
        const RECT* updateRect,
        REFIID iid,
        void** updateObject,
        POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE sizePixels) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(
        const RECT* scrollRect,
        const RECT* clipRect,
        int offsetX,
        int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};
__CRT_UUID_DECL(ICompositionDrawingSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)

// Undocumented Windows CoreAudio IPolicyConfig for switching default Output/Input endpoints
struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, int64_t*, int64_t*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, int64_t*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR wszDeviceId, ERole eRole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};
__CRT_UUID_DECL(IPolicyConfig, 0xF8679F50, 0x850A, 0x41CF, 0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8)

namespace {

// Inline standard COM CLSIDs/IIDs to avoid any MinGW libdxguid/propsys link issues
constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
constexpr GUID kClsidD2D1ColorMatrix = {
    0x921f03d6, 0x641c, 0x47df, {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
constexpr GUID kClsidMMDeviceEnumerator = {
    0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
constexpr GUID kIidIMMDeviceEnumerator = {
    0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
constexpr GUID kIidIMMNotificationClient = {
    0x7991eec9, 0x7e89, 0x4d85, {0x83, 0x90, 0x6c, 0x70, 0x3c, 0xec, 0x60, 0xc0}};
constexpr GUID kIidIAudioEndpointVolume = {
    0x5cdf2c82, 0x841e, 0x4546, {0x97, 0x22, 0x0c, 0xf7, 0x40, 0x78, 0x22, 0x9a}};
constexpr GUID kIidIAudioEndpointVolumeCallback = {
    0x657804fa, 0xd6ad, 0x4496, {0x8a, 0x60, 0x35, 0x27, 0x52, 0xaf, 0x4f, 0x89}};
constexpr GUID kClsidPolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
constexpr GUID kIidIPolicyConfig = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
constexpr GUID kClsidWicImagingFactory = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
constexpr PROPERTYKEY kPkeyDeviceFriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

// ============================================================================
// WinRT Composition Interop Helpers
// ============================================================================

struct GaussianBlurEffect
    : winrt::implements<
          GaussianBlurEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
          IGraphicsEffectD2D1Interop> {
    winrt::hstring m_name{L"Blur"};
    float m_blurAmount = 26.0f;
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource m_source{nullptr};

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1GaussianBlur;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (_wcsicmp(name, L"BlurAmount") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (_wcsicmp(name, L"Optimization") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (_wcsicmp(name, L"BorderMode") == 0) {
            *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            winrt::Windows::Foundation::IInspectable prop{nullptr};
            switch (index) {
                case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateSingle(m_blurAmount);
                    break;
                case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u);
                    break;
                case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u);  // Hard border
                    break;
                default:
                    return E_INVALIDARG;
            }
            auto pv = prop.as<winrt::Windows::Foundation::IPropertyValue>();
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        auto copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = m_source ? 1 : 0;
        return S_OK;
    }
};

struct ColorMatrixEffect
    : winrt::implements<
          ColorMatrixEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
          IGraphicsEffectD2D1Interop> {
    winrt::hstring m_name{L"Saturation"};
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource m_source{nullptr};
    float m_matrix[20] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1,
        0, 0, 0, 0,
    };

    void SetSaturation(float s) {
        constexpr float kr = 0.2126f, kg = 0.7152f, kb = 0.0722f;
        float inv = 1.0f - s;
        m_matrix[0] = inv * kr + s; m_matrix[1] = inv * kr;     m_matrix[2] = inv * kr;     m_matrix[3] = 0.0f;
        m_matrix[4] = inv * kg;     m_matrix[5] = inv * kg + s; m_matrix[6] = inv * kg;     m_matrix[7] = 0.0f;
        m_matrix[8] = inv * kb;     m_matrix[9] = inv * kb;     m_matrix[10] = inv * kb + s; m_matrix[11] = 0.0f;
    }

    winrt::hstring Name() const { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = kClsidD2D1ColorMatrix;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_POINTER;
        if (_wcsicmp(name, L"ColorMatrix") == 0) {
            *index = 0;  // D2D1_COLORMATRIX_PROP_COLOR_MATRIX
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (_wcsicmp(name, L"AlphaMode") == 0) {
            *index = 1;  // D2D1_COLORMATRIX_PROP_ALPHA_MODE
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (_wcsicmp(name, L"ClampOutput") == 0) {
            *index = 2;  // D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT
            *mapping = GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        try {
            winrt::Windows::Foundation::IInspectable prop{nullptr};
            switch (index) {
                case 0:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateSingleArray(
                        winrt::array_view<const float>(m_matrix, m_matrix + 20));
                    break;
                case 1:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateUInt32(1u);  // Premultiplied
                    break;
                case 2:
                    prop = winrt::Windows::Foundation::PropertyValue::CreateBoolean(false);
                    break;
                default:
                    return E_INVALIDARG;
            }
            auto pv = prop.as<winrt::Windows::Foundation::IPropertyValue>();
            *value = winrt::detach_abi(pv);
            return S_OK;
        } catch (...) {
            return E_FAIL;
        }
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) noexcept override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index != 0 || !m_source) return E_INVALIDARG;
        auto copy = m_source;
        *source = winrt::detach_abi(copy);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = m_source ? 1 : 0;
        return S_OK;
    }
};

struct D2DGeometrySource
    : winrt::implements<
          D2DGeometrySource,
          winrt::Windows::Graphics::IGeometrySource2D,
          IGeometrySource2DInterop> {
    winrt::com_ptr<ID2D1Geometry> m_geometry;

    explicit D2DGeometrySource(winrt::com_ptr<ID2D1Geometry> geom)
        : m_geometry(std::move(geom)) {}

    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) noexcept override {
        if (!value) return E_POINTER;
        *value = m_geometry.get();
        if (*value) (*value)->AddRef();
        return *value ? S_OK : E_FAIL;
    }

    HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(
        ID2D1Factory* /*factory*/,
        ID2D1Geometry** result) noexcept override {
        return GetGeometry(result);
    }
};

// ============================================================================
// Settings, Themes & Shared Data Snapshots
// ============================================================================

enum class NotchStyle {
    Capsule = 0,
    Notch = 1,
};

enum class AcrylicThemeId {
    Liquid = 0,
    Smoke = 1,
    Obsidian = 2,
    Frost = 3,
};

enum class AnimationFeel {
    Spring = 0,
    Smooth = 1,
    Snappy = 2,
};

enum class ActiveTab {
    Media = 0,
    Audio = 1,
    Shelf = 2,
    Calendar = 3,
    System = 4,
};

struct ThemePalette {
    D2D1_COLOR_F glassTop;
    D2D1_COLOR_F glassBottom;
    D2D1_COLOR_F sheenTop;
    D2D1_COLOR_F border;
    D2D1_COLOR_F borderMid;
    D2D1_COLOR_F borderEnd;
    D2D1_COLOR_F cardBg;
    D2D1_COLOR_F cardBorder;
    D2D1_COLOR_F pillBg;
    D2D1_COLOR_F pillHover;
    D2D1_COLOR_F pillActive;
    D2D1_COLOR_F textPrimary;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F textMuted;
    D2D1_COLOR_F accent;
    D2D1_COLOR_F accentSoft;
    D2D1_COLOR_F danger;
    D2D1_COLOR_F dangerBg;
    D2D1_COLOR_F sliderTrack;
    bool isLight = false;
    bool isLiquid = false;
};

ThemePalette GetThemePalette(AcrylicThemeId theme, float tintOpacity) {
    ThemePalette p{};
    float baseA = std::clamp(tintOpacity, 0.10f, 0.90f);

    if (theme == AcrylicThemeId::Liquid) {
        p.isLight = false;
        p.isLiquid = true;
        // Crystal-clear optical Liquid Glass: stays ultra-translucent even if tintOpacity slider was high
        float liqA = std::clamp(baseA * 0.44f, 0.12f, 0.34f);
        p.glassTop = D2D1::ColorF(0.09f, 0.11f, 0.15f, liqA * 0.86f);
        p.glassBottom = D2D1::ColorF(0.04f, 0.05f, 0.08f, liqA * 1.12f);
        p.sheenTop = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f);
        p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.64f);
        p.borderMid = D2D1::ColorF(0.76f, 0.90f, 1.0f, 0.12f);
        p.borderEnd = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.44f);
        p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.075f);
        p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.24f);
        p.pillBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.105f);
        p.pillHover = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.20f);
        p.pillActive = D2D1::ColorF(0.52f, 0.82f, 1.0f, 0.26f);
        p.textPrimary = D2D1::ColorF(0.99f, 0.995f, 1.0f, 0.99f);
        p.textSecondary = D2D1::ColorF(0.86f, 0.90f, 0.96f, 0.88f);
        p.textMuted = D2D1::ColorF(0.72f, 0.77f, 0.86f, 0.76f);
        p.accent = D2D1::ColorF(0.46f, 0.84f, 1.0f, 1.0f);
        p.accentSoft = D2D1::ColorF(0.46f, 0.84f, 1.0f, 0.22f);
        p.danger = D2D1::ColorF(1.0f, 0.40f, 0.44f, 1.0f);
        p.dangerBg = D2D1::ColorF(0.96f, 0.26f, 0.30f, 0.28f);
        p.sliderTrack = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.20f);
        return p;
    }

    if (theme == AcrylicThemeId::Frost) {
        p.isLight = true;
        // Translucent frosted light glass so desktop blur visibly glows through
        float frostA = std::clamp(baseA * 0.78f, 0.18f, 0.62f);
        p.glassTop = D2D1::ColorF(0.96f, 0.97f, 1.0f, frostA);
        p.glassBottom = D2D1::ColorF(0.88f, 0.91f, 0.96f, frostA * 0.92f);
        p.sheenTop = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.22f);
        p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.78f);
        p.borderMid = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.38f);
        p.borderEnd = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.64f);
        p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.30f);
        p.cardBorder = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.12f);
        p.pillBg = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.08f);
        p.pillHover = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.15f);
        p.pillActive = D2D1::ColorF(0.14f, 0.46f, 0.92f, 0.22f);
        p.textPrimary = D2D1::ColorF(0.06f, 0.08f, 0.12f, 0.96f);
        p.textSecondary = D2D1::ColorF(0.18f, 0.22f, 0.28f, 0.88f);
        p.textMuted = D2D1::ColorF(0.30f, 0.35f, 0.44f, 0.78f);
        p.accent = D2D1::ColorF(0.10f, 0.46f, 0.92f, 1.0f);
        p.accentSoft = D2D1::ColorF(0.10f, 0.46f, 0.92f, 0.20f);
        p.danger = D2D1::ColorF(0.86f, 0.18f, 0.22f, 1.0f);
        p.dangerBg = D2D1::ColorF(0.88f, 0.22f, 0.26f, 0.20f);
        p.sliderTrack = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.16f);
        return p;
    }

    if (theme == AcrylicThemeId::Obsidian) {
        p.isLight = false;
        p.glassTop = D2D1::ColorF(0.06f, 0.07f, 0.10f, std::min(0.78f, baseA + 0.08f));
        p.glassBottom = D2D1::ColorF(0.03f, 0.03f, 0.05f, std::min(0.74f, baseA + 0.04f));
        p.sheenTop = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.07f);
        p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.20f);
        p.borderMid = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f);
        p.borderEnd = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f);
        p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.06f);
        p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f);
        p.pillBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f);
        p.pillHover = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f);
        p.pillActive = D2D1::ColorF(0.30f, 0.68f, 1.0f, 0.30f);
        p.textPrimary = D2D1::ColorF(0.98f, 0.99f, 1.0f, 0.98f);
        p.textSecondary = D2D1::ColorF(0.82f, 0.85f, 0.92f, 0.86f);
        p.textMuted = D2D1::ColorF(0.64f, 0.68f, 0.76f, 0.74f);
        p.accent = D2D1::ColorF(0.36f, 0.76f, 1.0f, 1.0f);
        p.accentSoft = D2D1::ColorF(0.36f, 0.76f, 1.0f, 0.25f);
        p.danger = D2D1::ColorF(1.0f, 0.36f, 0.38f, 1.0f);
        p.dangerBg = D2D1::ColorF(0.95f, 0.24f, 0.28f, 0.30f);
        p.sliderTrack = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f);
        return p;
    }

    // Acrylic Smoke (silky neutral dark smoked glass matching Win11 Translucent Explorer)
    p.isLight = false;
    float smokeA = std::clamp(baseA * 0.75f, 0.16f, 0.62f);
    p.glassTop = D2D1::ColorF(0.08f, 0.08f, 0.09f, smokeA);
    p.glassBottom = D2D1::ColorF(0.04f, 0.04f, 0.05f, smokeA * 0.96f);
    p.sheenTop = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f);
    p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.22f);
    p.borderMid = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f);
    p.borderEnd = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f);
    p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.065f);
    p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
    p.pillBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.085f);
    p.pillHover = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.17f);
    p.pillActive = D2D1::ColorF(0.30f, 0.78f, 0.64f, 0.30f);
    p.textPrimary = D2D1::ColorF(0.98f, 0.99f, 1.0f, 0.98f);
    p.textSecondary = D2D1::ColorF(0.84f, 0.86f, 0.90f, 0.86f);
    p.textMuted = D2D1::ColorF(0.68f, 0.70f, 0.76f, 0.74f);
    p.accent = D2D1::ColorF(0.32f, 0.86f, 0.66f, 1.0f);
    p.accentSoft = D2D1::ColorF(0.32f, 0.86f, 0.66f, 0.25f);
    p.danger = D2D1::ColorF(1.0f, 0.38f, 0.40f, 1.0f);
    p.dangerBg = D2D1::ColorF(0.95f, 0.24f, 0.28f, 0.30f);
    p.sliderTrack = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f);
    return p;
}

struct ModSettings {
    NotchStyle style = NotchStyle::Capsule;
    AcrylicThemeId theme = AcrylicThemeId::Liquid;
    AnimationFeel animFeel = AnimationFeel::Spring;
    float animSpeed = 1.0f;
    int compactWidth = 224;
    int compactHeight = 34;
    int expandedWidth = 456;
    int expandedHeight = 216;
    int topOffset = 8;
    float blurAmount = 36.0f;
    float tintOpacity = 0.36f;
    bool expandOnHover = true;
    bool switchTabOnHover = true;
    bool enableClipboardHistory = true;
    bool hideOnFullscreen = true;
    std::vector<std::wstring> icsUrls;
    int calendarSyncMinutes = 15;
};

struct MediaSnapshot {
    bool hasSession = false;
    bool isPlaying = false;
    std::wstring title;
    std::wstring artist;
    std::wstring appName;
    double positionSec = 0.0;
    double durationSec = 0.0;
    ULONGLONG positionTickMs = 0;
    uint32_t artVersion = 0;
    std::vector<uint8_t> artBytes;
};

struct AudioDeviceInfo {
    std::wstring id;
    std::wstring name;
};

struct AudioSnapshot {
    std::vector<AudioDeviceInfo> outputDevices;
    std::vector<AudioDeviceInfo> inputDevices;
    std::wstring defaultOutputId;
    std::wstring defaultOutputName;
    std::wstring defaultInputId;
    std::wstring defaultInputName;
    float outputVolume = 0.5f;
    bool outputMuted = false;
    float inputVolume = 0.8f;
    bool inputMuted = false;
    bool deafened = false;
};

struct CalendarEvent {
    std::wstring title;
    std::wstring meetingUrl;
    int year = 0;
    int month = 0;
    int day = 0;
    int startMin = 0;   // minutes from midnight
    int endMin = 0;
    bool allDay = false;
    int64_t startEpochSec = 0;
    int64_t endEpochSec = 0;
};

struct CalendarSnapshot {
    std::vector<CalendarEvent> events;
    bool syncing = false;
    bool hasUrls = false;
    std::wstring statusText;
    int upcomingIndex = -1;
    int upcomingInMinutes = 9999;
};

struct SystemSnapshot {
    int cpuPercent = 0;
    int ramPercent = 0;
    double ramUsedGb = 0.0;
    double ramTotalGb = 0.0;
    int batteryPercent = -1;  // -1 = no battery / desktop
    bool batteryCharging = false;
    bool onAcPower = true;
    bool energySaver = false;
    double netDownBps = 0.0;
    double netUpBps = 0.0;
};

enum class WorkerCmdType {
    MediaPlayPause,
    MediaPrev,
    MediaNext,
    MediaSeek,
    AudioToggleMute,
    AudioToggleDeafen,
    AudioSetOutputVol,
    AudioSetInputVol,
    AudioAdjustOutputVol,
    AudioCycleOutput,
    AudioCycleInput,
    CalendarSyncNow,
};

struct WorkerCommand {
    WorkerCmdType type;
    float value = 0.0f;
};

constexpr wchar_t kWindowClassName[] = L"WindhawkDynamicNotchAcrylicWnd";
constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_VSYNC = WM_APP + 2;
constexpr UINT WM_APP_DATA_UPDATED = WM_APP + 3;
constexpr UINT_PTR kTimerClock = 2;
constexpr UINT_PTR kTimerCollapseDelay = 3;
constexpr UINT_PTR kTimerEqualizer = 4;

std::mutex g_settingsMutex;
ModSettings g_settings;

std::mutex g_dataMutex;
MediaSnapshot g_mediaData;
AudioSnapshot g_audioData;
CalendarSnapshot g_calendarData;
SystemSnapshot g_systemData;

std::mutex g_cmdMutex;
std::deque<WorkerCommand> g_cmdQueue;
std::atomic<HANDLE> g_workerWakeEvent{nullptr};
std::atomic<HANDLE> g_calWakeEvent{nullptr};
std::atomic<bool> g_calSyncRequested{false};
std::atomic<bool> g_audioDirty{true};
std::atomic<bool> g_mediaDirty{true};
std::atomic<bool> g_notchExpanded{false};

std::mutex g_httpMutex;
HINTERNET g_activeHttpSession = nullptr;

std::atomic<bool> g_stopRequested{false};
std::atomic<HWND> g_hwnd{nullptr};
HANDLE g_uiThread = nullptr;
HANDLE g_workerThread = nullptr;
HANDLE g_calThread = nullptr;

void SignalWorkerWake() {
    if (HANDLE ev = g_workerWakeEvent.load()) {
        SetEvent(ev);
    }
}

void SignalCalendarWake(bool forceNow = false) {
    if (forceNow) {
        g_calSyncRequested.store(true);
    }
    if (HANDLE ev = g_calWakeEvent.load()) {
        SetEvent(ev);
    }
}

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void EnqueueWorkerCommand(WorkerCmdType type, float value = 0.0f) {
    if (type == WorkerCmdType::CalendarSyncNow) {
        SignalCalendarWake(true);
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_cmdMutex);
        // Coalesce consecutive volume drag commands for crisp responsiveness
        if ((type == WorkerCmdType::AudioSetOutputVol || type == WorkerCmdType::AudioSetInputVol) &&
            !g_cmdQueue.empty() && g_cmdQueue.back().type == type) {
            g_cmdQueue.back().value = value;
        } else {
            g_cmdQueue.push_back(WorkerCommand{type, value});
        }
    }
    SignalWorkerWake();
}

void NotifyUiDataUpdated() {
    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_DATA_UPDATED, 0, 0);
    }
}

void LoadModSettings() {
    ModSettings s;
    auto readStr = [](PCWSTR name) -> std::wstring {
        PCWSTR raw = Wh_GetStringSetting(name);
        std::wstring out(raw);
        Wh_FreeStringSetting(raw);
        return out;
    };

    std::wstring styleStr = readStr(L"style");
    s.style = (_wcsicmp(styleStr.c_str(), L"notch") == 0) ? NotchStyle::Notch : NotchStyle::Capsule;

    std::wstring themeStr = readStr(L"theme");
    if (_wcsicmp(themeStr.c_str(), L"smoke") == 0) s.theme = AcrylicThemeId::Smoke;
    else if (_wcsicmp(themeStr.c_str(), L"obsidian") == 0) s.theme = AcrylicThemeId::Obsidian;
    else if (_wcsicmp(themeStr.c_str(), L"frost") == 0) s.theme = AcrylicThemeId::Frost;
    else s.theme = AcrylicThemeId::Liquid;

    std::wstring animStr = readStr(L"animationFeel");
    if (_wcsicmp(animStr.c_str(), L"smooth") == 0) s.animFeel = AnimationFeel::Smooth;
    else if (_wcsicmp(animStr.c_str(), L"snappy") == 0) s.animFeel = AnimationFeel::Snappy;
    else s.animFeel = AnimationFeel::Spring;

    s.animSpeed = static_cast<float>(std::clamp(Wh_GetIntSetting(L"animationSpeed"), 50, 200)) / 100.0f;
    s.compactWidth = std::clamp(Wh_GetIntSetting(L"compactWidth"), 140, 420);
    s.compactHeight = std::clamp(Wh_GetIntSetting(L"compactHeight"), 26, 56);
    s.expandedWidth = std::clamp(Wh_GetIntSetting(L"expandedWidth"), 400, 680);
    s.expandedHeight = std::clamp(Wh_GetIntSetting(L"expandedHeight"), 204, 360);
    s.topOffset = std::clamp(Wh_GetIntSetting(L"topOffset"), 0, 40);
    s.blurAmount = static_cast<float>(std::clamp(Wh_GetIntSetting(L"blurAmount"), 0, 60));
    s.tintOpacity = static_cast<float>(std::clamp(Wh_GetIntSetting(L"tintOpacity"), 10, 90)) / 100.0f;
    s.expandOnHover = Wh_GetIntSetting(L"expandOnHover") != 0;
    s.switchTabOnHover = Wh_GetIntSetting(L"switchTabOnHover") != 0;
    s.enableClipboardHistory = Wh_GetIntSetting(L"enableClipboardHistory") != 0;
    s.hideOnFullscreen = Wh_GetIntSetting(L"hideOnFullscreen") != 0;
    s.calendarSyncMinutes = std::clamp(Wh_GetIntSetting(L"calendarSyncMinutes"), 1, 120);

    for (int i = 0; i < 16; ++i) {
        PCWSTR url = Wh_GetStringSetting(L"icsUrls[%d]", i);
        std::wstring u(url);
        Wh_FreeStringSetting(url);
        if (u.empty()) break;
        while (!u.empty() && iswspace(u.front())) u.erase(u.begin());
        while (!u.empty() && iswspace(u.back())) u.pop_back();
        if (!u.empty()) {
            s.icsUrls.push_back(u);
        }
    }

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
}

// ============================================================================
// String & Date Utilities
// ============================================================================

std::wstring Utf8ToWide(std::string const& utf8) {
    if (utf8.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    if (len <= 0) return L"";
    std::wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), out.data(), len);
    return out;
}

std::string WideToUtf8(std::wstring const& wide) {
    if (wide.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()),
                                  nullptr, 0, nullptr, nullptr);
    if (len <= 0) return "";
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()),
                        out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring GetModDataDir() {
    wchar_t storagePath[1024]{};
    if (Wh_GetModStoragePath(storagePath, ARRAYSIZE(storagePath)) > 0 && storagePath[0] != L'\0') {
        CreateDirectoryW(storagePath, nullptr);
        return storagePath;
    }
    return L"";
}

std::vector<std::wstring> LoadLinesFromDataFile(const wchar_t* fileName) {
    std::vector<std::wstring> out;
    std::wstring dir = GetModDataDir();
    if (dir.empty()) return out;
    std::wstring path = dir + L"\\" + fileName;
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return out;
    LARGE_INTEGER sz{};
    std::string raw;
    if (GetFileSizeEx(hFile, &sz) && sz.QuadPart > 0 && sz.QuadPart < 2 * 1024 * 1024) {
        raw.resize(static_cast<size_t>(sz.QuadPart));
        DWORD read = 0;
        if (ReadFile(hFile, raw.data(), static_cast<DWORD>(raw.size()), &read, nullptr)) {
            raw.resize(read);
        } else {
            raw.clear();
        }
    }
    CloseHandle(hFile);
    std::stringstream ss(raw);
    std::string line;
    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) out.push_back(Utf8ToWide(line));
    }
    return out;
}

void SaveLinesToDataFile(const wchar_t* fileName, std::vector<std::wstring> const& lines) {
    std::wstring dir = GetModDataDir();
    if (dir.empty()) return;
    std::wstring path = dir + L"\\" + fileName;
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                               nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return;
    std::string data;
    for (auto const& l : lines) {
        data += WideToUtf8(l);
        data += "\r\n";
    }
    DWORD written = 0;
    if (!data.empty()) {
        WriteFile(hFile, data.data(), static_cast<DWORD>(data.size()), &written, nullptr);
    }
    CloseHandle(hFile);
}

std::wstring PrettifyAppName(std::wstring const& raw) {
    if (raw.empty()) return L"Media";
    std::wstring lower = raw;
    for (auto& ch : lower) ch = towlower(ch);
    if (lower.find(L"spotify") != std::wstring::npos) return L"Spotify";
    if (lower.find(L"chrome") != std::wstring::npos) return L"Chrome";
    if (lower.find(L"msedge") != std::wstring::npos || lower.find(L"edge") != std::wstring::npos) return L"Edge";
    if (lower.find(L"firefox") != std::wstring::npos) return L"Firefox";
    if (lower.find(L"brave") != std::wstring::npos) return L"Brave";
    if (lower.find(L"applemusic") != std::wstring::npos) return L"Apple Music";
    if (lower.find(L"vlc") != std::wstring::npos) return L"VLC";
    if (lower.find(L"zune") != std::wstring::npos || lower.find(L"media") != std::wstring::npos) return L"Media Player";
    size_t pos = raw.find_last_of(L"\\/.!");
    std::wstring shortName = (pos != std::wstring::npos && pos + 1 < raw.size()) ? raw.substr(pos + 1) : raw;
    if (shortName.size() > 16) shortName.resize(16);
    return shortName;
}

int DaysInMonth(int year, int month) {
    static constexpr int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) return 30;
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return leap ? 29 : 28;
    }
    return kDays[month - 1];
}

// Returns 0 = Monday .. 6 = Sunday (ISO weekday)
int DayOfWeekMon0(int year, int month, int day) {
    // Sakamoto's algorithm -> 0 = Sun..6 = Sat
    static constexpr int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int y = year;
    if (month < 3) y -= 1;
    int sun0 = (y + y / 4 - y / 100 + y / 400 + t[month - 1] + day) % 7;
    return (sun0 + 6) % 7;
}

int64_t LocalSystemTimeToEpochSec(SYSTEMTIME const& st) {
    std::tm tmVal{};
    tmVal.tm_year = st.wYear - 1900;
    tmVal.tm_mon = st.wMonth - 1;
    tmVal.tm_mday = st.wDay;
    tmVal.tm_hour = st.wHour;
    tmVal.tm_min = st.wMinute;
    tmVal.tm_sec = st.wSecond;
    tmVal.tm_isdst = -1;
    return static_cast<int64_t>(_mktime64(&tmVal));
}

SYSTEMTIME EpochSecToLocalSystemTime(int64_t epochSec) {
    __time64_t t = static_cast<__time64_t>(epochSec);
    std::tm tmVal{};
    _localtime64_s(&tmVal, &t);
    SYSTEMTIME st{};
    st.wYear = static_cast<WORD>(tmVal.tm_year + 1900);
    st.wMonth = static_cast<WORD>(tmVal.tm_mon + 1);
    st.wDay = static_cast<WORD>(tmVal.tm_mday);
    st.wHour = static_cast<WORD>(tmVal.tm_hour);
    st.wMinute = static_cast<WORD>(tmVal.tm_min);
    st.wSecond = static_cast<WORD>(tmVal.tm_sec);
    return st;
}

// ============================================================================
// Backend Module 1: Event-Driven CoreAudio Input/Output + Mute & Deafen
// ============================================================================

class AudioChangeListener final : public IMMNotificationClient, public IAudioEndpointVolumeCallback {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == kIidIMMNotificationClient) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        if (riid == kIidIAudioEndpointVolumeCallback) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_refCount));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = static_cast<ULONG>(InterlockedDecrement(&m_refCount));
        if (ref == 0) delete this;
        return ref;
    }

    // IMMNotificationClient
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override {
        FlagDirty();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override {
        FlagDirty();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        FlagDirty();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole, LPCWSTR) override {
        FlagDirty();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }

    // IAudioEndpointVolumeCallback
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        FlagDirty();
        return S_OK;
    }

private:
    static void FlagDirty() {
        g_audioDirty.store(true);
        SignalWorkerWake();
    }
    LONG m_refCount = 1;
};

class AudioController {
public:
    void Poll(AudioSnapshot& out) {
        if (!EnsureEnumerator()) return;

        out.outputDevices = EnumerateDevices(m_enumerator.get(), eRender);
        out.inputDevices = EnumerateDevices(m_enumerator.get(), eCapture);

        ReadDefaultEndpoint(m_enumerator.get(), eRender,
                            out.defaultOutputId, out.defaultOutputName,
                            out.outputVolume, out.outputMuted,
                            m_outVolSub, m_outSubId, m_listener);
        ReadDefaultEndpoint(m_enumerator.get(), eCapture,
                            out.defaultInputId, out.defaultInputName,
                            out.inputVolume, out.inputMuted,
                            m_inVolSub, m_inSubId, m_listener);

        // Keep deafened state coherent with actual Windows mute states
        if (m_deafened && (!out.outputMuted || !out.inputMuted)) {
            m_deafened = false;
        }
        out.deafened = m_deafened;
    }

    void RestoreOnUninit() {
        if (m_deafened) {
            m_deafened = false;
            SetEndpointMute(eRender, false);
            SetEndpointMute(eCapture, m_preDeafenMicMuted);
        }
        if (m_outVolSub && m_listener) {
            m_outVolSub->UnregisterControlChangeNotify(m_listener);
        }
        m_outVolSub = nullptr;
        m_outSubId.clear();

        if (m_inVolSub && m_listener) {
            m_inVolSub->UnregisterControlChangeNotify(m_listener);
        }
        m_inVolSub = nullptr;
        m_inSubId.clear();

        if (m_enumerator && m_listener) {
            m_enumerator->UnregisterEndpointNotificationCallback(m_listener);
        }
        if (m_listener) {
            m_listener->Release();
            m_listener = nullptr;
        }
        m_enumerator = nullptr;
    }

    void ToggleMute(AudioSnapshot& snap) {
        if (m_deafened) {
            // Unmuting while deafened exits deafen and unmutes both
            m_deafened = false;
            SetEndpointMute(eRender, false);
            SetEndpointMute(eCapture, false);
        } else {
            SetEndpointMute(eCapture, !snap.inputMuted);
        }
        Poll(snap);
    }

    void ToggleDeafen(AudioSnapshot& snap) {
        if (!m_deafened) {
            m_preDeafenMicMuted = snap.inputMuted;
            m_deafened = true;
            SetEndpointMute(eRender, true);
            SetEndpointMute(eCapture, true);
        } else {
            m_deafened = false;
            SetEndpointMute(eRender, false);
            SetEndpointMute(eCapture, m_preDeafenMicMuted);
        }
        Poll(snap);
    }

    void SetVolume(EDataFlow flow, float level, AudioSnapshot& snap) {
        level = std::clamp(level, 0.0f, 1.0f);
        if (!EnsureEnumerator()) return;
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(m_enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) return;

        winrt::com_ptr<IAudioEndpointVolume> vol;
        if (FAILED(dev->Activate(kIidIAudioEndpointVolume, CLSCTX_ALL, nullptr, vol.put_void())) || !vol) return;

        vol->SetMasterVolumeLevelScalar(level, nullptr);
        if (flow == eRender && level > 0.005f && snap.outputMuted) {
            vol->SetMute(FALSE, nullptr);
            if (m_deafened) {
                m_deafened = false;
                SetEndpointMute(eCapture, m_preDeafenMicMuted);
            }
        }
        Poll(snap);
    }

    void CycleDevice(EDataFlow flow, AudioSnapshot& snap) {
        Poll(snap);
        auto const& list = (flow == eRender) ? snap.outputDevices : snap.inputDevices;
        std::wstring const& currentId = (flow == eRender) ? snap.defaultOutputId : snap.defaultInputId;
        if (list.size() < 2) return;

        size_t nextIdx = 0;
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].id == currentId) {
                nextIdx = (i + 1) % list.size();
                break;
            }
        }

        winrt::com_ptr<IPolicyConfig> policy;
        HRESULT hr = CoCreateInstance(
            kClsidPolicyConfigClient, nullptr, CLSCTX_ALL,
            kIidIPolicyConfig, policy.put_void());
        if (SUCCEEDED(hr) && policy) {
            PCWSTR id = list[nextIdx].id.c_str();
            policy->SetDefaultEndpoint(id, eConsole);
            policy->SetDefaultEndpoint(id, eMultimedia);
            policy->SetDefaultEndpoint(id, eCommunications);
        }
        Poll(snap);
    }

private:
    static std::wstring GetDeviceFriendlyName(IMMDevice* dev) {
        winrt::com_ptr<IPropertyStore> store;
        if (FAILED(dev->OpenPropertyStore(STGM_READ, store.put())) || !store) return L"Audio Device";
        PROPVARIANT pv{};
        PropVariantInit(&pv);
        std::wstring name = L"Audio Device";
        if (SUCCEEDED(store->GetValue(kPkeyDeviceFriendlyName, &pv))) {
            if (pv.vt == VT_LPWSTR && pv.pwszVal) {
                name = pv.pwszVal;
            }
        }
        PropVariantClear(&pv);
        return name;
    }

    static std::vector<AudioDeviceInfo> EnumerateDevices(IMMDeviceEnumerator* enumerator, EDataFlow flow) {
        std::vector<AudioDeviceInfo> result;
        winrt::com_ptr<IMMDeviceCollection> col;
        if (FAILED(enumerator->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, col.put())) || !col) {
            return result;
        }
        UINT count = 0;
        col->GetCount(&count);
        for (UINT i = 0; i < count; ++i) {
            winrt::com_ptr<IMMDevice> dev;
            if (FAILED(col->Item(i, dev.put())) || !dev) continue;
            LPWSTR rawId = nullptr;
            if (SUCCEEDED(dev->GetId(&rawId)) && rawId) {
                AudioDeviceInfo info;
                info.id = rawId;
                CoTaskMemFree(rawId);
                info.name = GetDeviceFriendlyName(dev.get());
                result.push_back(std::move(info));
            }
        }
        return result;
    }

    static void ReadDefaultEndpoint(IMMDeviceEnumerator* enumerator,
                                    EDataFlow flow,
                                    std::wstring& outId,
                                    std::wstring& outName,
                                    float& outVol,
                                    bool& outMuted,
                                    winrt::com_ptr<IAudioEndpointVolume>& subVol,
                                    std::wstring& subId,
                                    AudioChangeListener* listener) {
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) {
            if (subVol && listener) subVol->UnregisterControlChangeNotify(listener);
            subVol = nullptr;
            subId.clear();
            outId.clear();
            outName = (flow == eRender) ? L"No Speaker" : L"No Microphone";
            outVol = 0.0f;
            outMuted = true;
            return;
        }
        LPWSTR rawId = nullptr;
        if (SUCCEEDED(dev->GetId(&rawId)) && rawId) {
            outId = rawId;
            CoTaskMemFree(rawId);
        }
        outName = GetDeviceFriendlyName(dev.get());

        winrt::com_ptr<IAudioEndpointVolume> vol;
        if (SUCCEEDED(dev->Activate(kIidIAudioEndpointVolume, CLSCTX_ALL, nullptr, vol.put_void())) && vol) {
            float scalar = 0.0f;
            BOOL muted = FALSE;
            if (SUCCEEDED(vol->GetMasterVolumeLevelScalar(&scalar))) outVol = scalar;
            if (SUCCEEDED(vol->GetMute(&muted))) outMuted = (muted != FALSE);

            if (listener && outId != subId) {
                if (subVol) subVol->UnregisterControlChangeNotify(listener);
                subVol = vol;
                subId = outId;
                subVol->RegisterControlChangeNotify(listener);
            }
        }
    }

    void SetEndpointMute(EDataFlow flow, bool mute) {
        if (!EnsureEnumerator()) return;
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(m_enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) return;

        winrt::com_ptr<IAudioEndpointVolume> vol;
        if (SUCCEEDED(dev->Activate(kIidIAudioEndpointVolume, CLSCTX_ALL, nullptr, vol.put_void())) && vol) {
            vol->SetMute(mute ? TRUE : FALSE, nullptr);
        }
    }

    bool EnsureEnumerator() {
        if (m_enumerator) return true;
        HRESULT hr = CoCreateInstance(
            kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
            kIidIMMDeviceEnumerator, m_enumerator.put_void());
        if (SUCCEEDED(hr) && m_enumerator) {
            if (!m_listener) m_listener = new AudioChangeListener();
            m_enumerator->RegisterEndpointNotificationCallback(m_listener);
            return true;
        }
        return false;
    }

    winrt::com_ptr<IMMDeviceEnumerator> m_enumerator;
    winrt::com_ptr<IAudioEndpointVolume> m_outVolSub;
    winrt::com_ptr<IAudioEndpointVolume> m_inVolSub;
    std::wstring m_outSubId;
    std::wstring m_inSubId;
    AudioChangeListener* m_listener = nullptr;
    bool m_deafened = false;
    bool m_preDeafenMicMuted = false;
};

// ============================================================================
// Backend Module 2: SMTC Media Controller (WinRT MTA with Stoppable Timeouts)
// ============================================================================

template <typename TAsync>
bool WaitForWinRtAsync(TAsync const& op, int timeoutMs) {
    int waited = 0;
    while (waited < timeoutMs) {
        if (g_stopRequested.load()) {
            try { op.Cancel(); } catch (...) {}
            return false;
        }
        auto status = op.wait_for(std::chrono::milliseconds(50));
        if (status == winrt::Windows::Foundation::AsyncStatus::Completed) {
            return true;
        }
        if (status != winrt::Windows::Foundation::AsyncStatus::Started) {
            return false;
        }
        waited += 50;
    }
    try { op.Cancel(); } catch (...) {}
    return false;
}

class MediaController {
public:
    void Poll(MediaSnapshot& out) {
        if (g_stopRequested.load()) return;
        try {
            if (!m_manager) {
                auto req = winrt::Windows::Media::Control::
                    GlobalSystemMediaTransportControlsSessionManager::RequestAsync();
                if (!WaitForWinRtAsync(req, 1500)) return;
                m_manager = req.GetResults();
                if (m_manager) {
                    auto onMgrChanged = [](auto&&, auto&&) {
                        g_mediaDirty.store(true);
                        SignalWorkerWake();
                    };
                    m_sessionsToken = m_manager.SessionsChanged(onMgrChanged);
                    m_curSessionToken = m_manager.CurrentSessionChanged(onMgrChanged);
                }
            }
            if (!m_manager) {
                out.hasSession = false;
                out.isPlaying = false;
                return;
            }

            auto session = PickActiveSession();
            AttachSessionEvents(session);
            if (!session) {
                out.hasSession = false;
                out.isPlaying = false;
                out.title.clear();
                out.artist.clear();
                out.appName.clear();
                m_lastTrackKey.clear();
                return;
            }

            auto pbInfo = session.GetPlaybackInfo();
            bool playing = (pbInfo.PlaybackStatus() ==
                winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing);

            auto propsOp = session.TryGetMediaPropertiesAsync();
            if (!WaitForWinRtAsync(propsOp, 1000)) return;
            auto props = propsOp.GetResults();

            std::wstring title = props ? std::wstring(props.Title().c_str()) : L"";
            std::wstring artist = props ? std::wstring(props.Artist().c_str()) : L"";
            std::wstring appName = PrettifyAppName(std::wstring(session.SourceAppUserModelId().c_str()));

            auto tl = session.GetTimelineProperties();
            double endSec = static_cast<double>(tl.EndTime().count()) / 10000000.0;
            double posSec = static_cast<double>(tl.Position().count()) / 10000000.0;
            if (endSec < 0.0) endSec = 0.0;
            if (posSec < 0.0) posSec = 0.0;
            if (endSec > 0.0 && posSec > endSec) posSec = endSec;

            out.hasSession = !title.empty() || playing;
            out.isPlaying = playing;
            out.title = title;
            out.artist = artist;
            out.appName = appName;
            out.durationSec = endSec;
            out.positionSec = posSec;
            out.positionTickMs = GetTickCount64();

            std::wstring trackKey = appName + L"|" + title + L"|" + artist;
            if (trackKey != m_lastTrackKey) {
                m_lastTrackKey = trackKey;
                out.artBytes.clear();
                if (props && props.Thumbnail()) {
                    LoadThumbnailBytes(props.Thumbnail(), out.artBytes);
                }
                out.artVersion = ++m_artVersion;
            }
        } catch (...) {
            Shutdown();
        }
    }

    void Shutdown() {
        DetachSessionEvents();
        if (m_manager) {
            try {
                if (m_sessionsToken.value) m_manager.SessionsChanged(m_sessionsToken);
                if (m_curSessionToken.value) m_manager.CurrentSessionChanged(m_curSessionToken);
            } catch (...) {}
        }
        m_sessionsToken = {};
        m_curSessionToken = {};
        m_manager = nullptr;
    }

    void ExecuteCommand(WorkerCmdType cmd, float value = 0.0f) {
        if (g_stopRequested.load()) return;
        try {
            if (!m_manager) {
                auto req = winrt::Windows::Media::Control::
                    GlobalSystemMediaTransportControlsSessionManager::RequestAsync();
                if (!WaitForWinRtAsync(req, 1200)) return;
                m_manager = req.GetResults();
            }
            auto session = PickActiveSession();
            if (!session) return;
            if (cmd == WorkerCmdType::MediaPlayPause) {
                auto op = session.TryTogglePlayPauseAsync();
                WaitForWinRtAsync(op, 800);
            } else if (cmd == WorkerCmdType::MediaPrev) {
                auto op = session.TrySkipPreviousAsync();
                WaitForWinRtAsync(op, 800);
            } else if (cmd == WorkerCmdType::MediaNext) {
                auto op = session.TrySkipNextAsync();
                WaitForWinRtAsync(op, 800);
            } else if (cmd == WorkerCmdType::MediaSeek) {
                auto tl = session.GetTimelineProperties();
                int64_t endTicks = tl.EndTime().count();
                if (endTicks > 0) {
                    int64_t targetTicks = static_cast<int64_t>(
                        static_cast<double>(endTicks) * std::clamp(value, 0.0f, 1.0f));
                    auto op = session.TryChangePlaybackPositionAsync(targetTicks);
                    WaitForWinRtAsync(op, 800);
                }
            }
        } catch (...) {
        }
    }

private:
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession PickActiveSession() {
        if (!m_manager) return nullptr;
        auto cur = m_manager.GetCurrentSession();
        if (cur) {
            auto st = cur.GetPlaybackInfo().PlaybackStatus();
            if (st == winrt::Windows::Media::Control::
                          GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing) {
                return cur;
            }
        }
        auto sessions = m_manager.GetSessions();
        for (uint32_t i = 0; i < sessions.Size(); ++i) {
            auto s = sessions.GetAt(i);
            if (s.GetPlaybackInfo().PlaybackStatus() ==
                winrt::Windows::Media::Control::
                    GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing) {
                return s;
            }
        }
        return cur;
    }

    static void LoadThumbnailBytes(
        winrt::Windows::Storage::Streams::IRandomAccessStreamReference const& thumbRef,
        std::vector<uint8_t>& outBytes) {
        try {
            auto openOp = thumbRef.OpenReadAsync();
            if (!WaitForWinRtAsync(openOp, 1000)) return;
            auto stream = openOp.GetResults();
            if (!stream) return;
            uint64_t sz = stream.Size();
            if (sz == 0 || sz > 4 * 1024 * 1024) return;
            winrt::Windows::Storage::Streams::DataReader reader(stream);
            auto loadOp = reader.LoadAsync(static_cast<uint32_t>(sz));
            if (!WaitForWinRtAsync(loadOp, 1000)) return;
            uint32_t loaded = loadOp.GetResults();
            if (loaded == 0) return;
            outBytes.resize(loaded);
            reader.ReadBytes(outBytes);
            reader.DetachStream();
        } catch (...) {
            outBytes.clear();
        }
    }

    void DetachSessionEvents() {
        if (m_watchedSession) {
            try {
                if (m_propToken.value) m_watchedSession.MediaPropertiesChanged(m_propToken);
                if (m_pbToken.value) m_watchedSession.PlaybackInfoChanged(m_pbToken);
                if (m_tlToken.value) m_watchedSession.TimelinePropertiesChanged(m_tlToken);
            } catch (...) {}
        }
        m_propToken = {};
        m_pbToken = {};
        m_tlToken = {};
        m_watchedSession = nullptr;
    }

    void AttachSessionEvents(
        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession const& session) {
        if (winrt::get_abi(session) == winrt::get_abi(m_watchedSession)) return;
        DetachSessionEvents();
        if (!session) return;
        try {
            auto onChanged = [](auto&&, auto&&) {
                g_mediaDirty.store(true);
                SignalWorkerWake();
            };
            m_propToken = session.MediaPropertiesChanged(onChanged);
            m_pbToken = session.PlaybackInfoChanged(onChanged);
            m_tlToken = session.TimelinePropertiesChanged(onChanged);
            m_watchedSession = session;
        } catch (...) {
            DetachSessionEvents();
        }
    }

    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager m_manager{nullptr};
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSession m_watchedSession{nullptr};
    winrt::event_token m_sessionsToken{};
    winrt::event_token m_curSessionToken{};
    winrt::event_token m_propToken{};
    winrt::event_token m_pbToken{};
    winrt::event_token m_tlToken{};
    std::wstring m_lastTrackKey;
    uint32_t m_artVersion = 0;
};

// ============================================================================
// Backend Module 3: Calendar ICS Fetcher & RFC 5545 Parser (RRULE + Meet Link)
// ============================================================================

namespace Ics {

std::string UnescapeText(std::string const& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char next = s[i + 1];
            if (next == 'n' || next == 'N') { out.push_back(' '); ++i; }
            else if (next == ',' || next == ';' || next == '\\') { out.push_back(next); ++i; }
            else out.push_back(s[i]);
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

bool IsAllowedMeetingUrl(std::wstring const& url) {
    if (_wcsnicmp(url.c_str(), L"https://", 8) != 0) return false;
    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t host[256]{};
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    if (!WinHttpCrackUrl(url.c_str(), static_cast<DWORD>(url.size()), 0, &uc)) {
        return false;
    }
    if (uc.nScheme != INTERNET_SCHEME_HTTPS) return false;
    std::wstring h = host;
    for (auto& c : h) c = towlower(c);
    if (h == L"meet.google.com" || h == L"teams.microsoft.com" || h == L"zoom.us") {
        return true;
    }
    constexpr wchar_t kZoomSuffix[] = L".zoom.us";
    if (h.size() > 8 && h.compare(h.size() - 8, 8, kZoomSuffix) == 0) {
        return true;
    }
    return false;
}

std::wstring ExtractMeetingLink(std::string const& text) {
    static const char* kPatterns[] = {
        "https://meet.google.com/",
        "https://teams.microsoft.com/",
        "https://zoom.us/j/",
        "zoom.us/j/",
    };
    for (const char* pat : kPatterns) {
        size_t pos = text.find(pat);
        if (pos == std::string::npos) continue;
        size_t start = pos;
        bool prependHttps = false;
        if (strncmp(pat, "https://", 8) != 0) {
            size_t httpPos = text.rfind("https://", pos);
            if (httpPos != std::string::npos && pos - httpPos < 40) {
                start = httpPos;
            } else {
                prependHttps = true;
            }
        }
        size_t end = start;
        while (end < text.size()) {
            unsigned char c = static_cast<unsigned char>(text[end]);
            if (c <= 32 || c == '"' || c == '\'' || c == '<' || c == '>' || c == ')' || c == ']') break;
            ++end;
        }
        if (end > start + 10) {
            std::wstring candidate = (prependHttps ? L"https://" : L"") +
                                     Utf8ToWide(text.substr(start, end - start));
            if (IsAllowedMeetingUrl(candidate)) {
                return candidate;
            }
        }
    }
    return L"";
}

bool ParseIcsDateTime(std::string const& val, bool& outAllDay, int64_t& outEpochSec, SYSTEMTIME& outLocalSt) {
    // Handles YYYYMMDD or YYYYMMDDTHHMMSS[Z]
    if (val.size() < 8) return false;
    auto parseInt = [&](size_t off, size_t len) -> int {
        int v = 0;
        for (size_t i = 0; i < len && off + i < val.size(); ++i) {
            char c = val[off + i];
            if (c < '0' || c > '9') return -1;
            v = v * 10 + (c - '0');
        }
        return v;
    };

    int year = parseInt(0, 4);
    int month = parseInt(4, 2);
    int day = parseInt(6, 2);
    if (year < 1970 || month < 1 || month > 12 || day < 1 || day > 31) return false;

    SYSTEMTIME st{};
    st.wYear = static_cast<WORD>(year);
    st.wMonth = static_cast<WORD>(month);
    st.wDay = static_cast<WORD>(day);

    if (val.size() >= 15 && (val[8] == 'T' || val[8] == 't')) {
        outAllDay = false;
        int hh = parseInt(9, 2);
        int mm = parseInt(11, 2);
        int ss = parseInt(13, 2);
        if (hh < 0 || mm < 0 || ss < 0) return false;
        st.wHour = static_cast<WORD>(hh);
        st.wMinute = static_cast<WORD>(mm);
        st.wSecond = static_cast<WORD>(ss);

        bool isUtc = (!val.empty() && (val.back() == 'Z' || val.back() == 'z'));
        if (isUtc) {
            SYSTEMTIME localSt{};
            if (SystemTimeToTzSpecificLocalTime(nullptr, &st, &localSt)) {
                outLocalSt = localSt;
            } else {
                outLocalSt = st;
            }
        } else {
            outLocalSt = st;
        }
    } else {
        outAllDay = true;
        outLocalSt = st;
    }

    outEpochSec = LocalSystemTimeToEpochSec(outLocalSt);
    return true;
}

int WeekdayCodeToMon0(std::string const& code) {
    if (code == "MO") return 0;
    if (code == "TU") return 1;
    if (code == "WE") return 2;
    if (code == "TH") return 3;
    if (code == "FR") return 4;
    if (code == "SA") return 5;
    if (code == "SU") return 6;
    return -1;
}

std::string DownloadHttps(std::wstring const& rawUrl) {
    if (g_stopRequested.load()) return "";
    std::wstring url = rawUrl;
    if (_wcsnicmp(url.c_str(), L"webcal://", 9) == 0) {
        url = L"https://" + url.substr(9);
    }
    if (_wcsnicmp(url.c_str(), L"https://", 8) != 0) {
        return "";  // HTTPS only
    }

    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t host[256]{};
    wchar_t path[2048]{};
    uc.lpszHostName = host;
    uc.dwHostNameLength = ARRAYSIZE(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = ARRAYSIZE(path);
    if (!WinHttpCrackUrl(url.c_str(), static_cast<DWORD>(url.size()), 0, &uc)) {
        return "";
    }
    if (uc.nScheme != INTERNET_SCHEME_HTTPS) return "";

    HINTERNET hSession = WinHttpOpen(
        L"WindhawkDynamicNotch/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return "";

    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_stopRequested.load()) {
            WinHttpCloseHandle(hSession);
            return "";
        }
        g_activeHttpSession = hSession;
    }

    WinHttpSetTimeouts(hSession, 3000, 3000, 3000, 4000);
    HINTERNET hConnect = WinHttpConnect(hSession, host, uc.nPort, 0);
    std::string body;
    if (hConnect) {
        HINTERNET hRequest = WinHttpOpenRequest(
            hConnect, L"GET", path, nullptr, WINHTTP_NO_REFERER,
            WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (hRequest) {
            // Default WinHTTP redirect policy allows HTTPS->HTTPS and refuses HTTPS->HTTP downgrades
            if (!g_stopRequested.load() &&
                WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                                   WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
                WinHttpReceiveResponse(hRequest, nullptr)) {
                DWORD statusCode = 0;
                DWORD sz = sizeof(statusCode);
                WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                    WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &sz, WINHTTP_NO_HEADER_INDEX);
                if (statusCode >= 200 && statusCode < 300) {
                    DWORD avail = 0;
                    while (!g_stopRequested.load() &&
                           WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0 &&
                           body.size() < 4 * 1024 * 1024) {
                        size_t oldSz = body.size();
                        body.resize(oldSz + avail);
                        DWORD read = 0;
                        if (!WinHttpReadData(hRequest, body.data() + oldSz, avail, &read)) break;
                        body.resize(oldSz + read);
                    }
                }
            }
            WinHttpCloseHandle(hRequest);
        }
        WinHttpCloseHandle(hConnect);
    }

    HINTERNET toClose = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_activeHttpSession == hSession) {
            toClose = g_activeHttpSession;
            g_activeHttpSession = nullptr;
        }
    }
    if (toClose) WinHttpCloseHandle(toClose);
    return g_stopRequested.load() ? "" : body;
}

std::string ReadLocalFile(std::wstring const& path) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return "";
    LARGE_INTEGER size{};
    std::string out;
    if (GetFileSizeEx(hFile, &size) && size.QuadPart > 0 && size.QuadPart < 4 * 1024 * 1024) {
        out.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(hFile, out.data(), static_cast<DWORD>(out.size()), &read, nullptr)) {
            out.clear();
        } else {
            out.resize(read);
        }
    }
    CloseHandle(hFile);
    return out;
}

void ParseIcsContent(std::string const& content,
                     int64_t windowStartSec,
                     int64_t windowEndSec,
                     std::vector<CalendarEvent>& outEvents) {
    // 1. Unfold RFC 5545 folded lines
    std::vector<std::string> lines;
    std::string current;
    for (size_t i = 0; i < content.size(); ++i) {
        char c = content[i];
        if (c == '\r') continue;
        if (c == '\n') {
            if (i + 1 < content.size() && (content[i + 1] == ' ' || content[i + 1] == '\t')) {
                ++i;  // unfold continuation
                continue;
            }
            lines.push_back(std::move(current));
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    if (!current.empty()) lines.push_back(std::move(current));

    bool inEvent = false;
    std::string summary, dtStart, dtEnd, rrule, status, desc, loc, urlField;
    std::set<int64_t> exDatesDayKeys;  // YYYYMMDD keys for EXDATE

    auto resetEvent = [&]() {
        summary.clear(); dtStart.clear(); dtEnd.clear(); rrule.clear();
        status.clear(); desc.clear(); loc.clear(); urlField.clear();
        exDatesDayKeys.clear();
    };

    auto flushEvent = [&]() {
        if (dtStart.empty() || summary.empty()) return;
        if (status == "CANCELLED") return;

        bool allDay = false;
        int64_t startSec = 0;
        SYSTEMTIME startSt{};
        if (!ParseIcsDateTime(dtStart, allDay, startSec, startSt)) return;

        int64_t durSec = allDay ? 86400 : 3600;
        if (!dtEnd.empty()) {
            bool endAllDay = false;
            int64_t endSec = 0;
            SYSTEMTIME endSt{};
            if (ParseIcsDateTime(dtEnd, endAllDay, endSec, endSt) && endSec > startSec) {
                durSec = endSec - startSec;
            }
        }

        std::wstring titleW = Utf8ToWide(UnescapeText(summary));
        std::wstring meetUrl = ExtractMeetingLink(urlField + " " + loc + " " + UnescapeText(desc));

        auto emitInstance = [&](int64_t instStartSec) {
            if (instStartSec + durSec < windowStartSec || instStartSec > windowEndSec) return;
            SYSTEMTIME st = EpochSecToLocalSystemTime(instStartSec);
            int64_t dayKey = static_cast<int64_t>(st.wYear) * 10000 + st.wMonth * 100 + st.wDay;
            if (exDatesDayKeys.count(dayKey)) return;

            SYSTEMTIME et = EpochSecToLocalSystemTime(instStartSec + durSec);
            CalendarEvent ev;
            ev.title = titleW;
            ev.meetingUrl = meetUrl;
            ev.year = st.wYear;
            ev.month = st.wMonth;
            ev.day = st.wDay;
            ev.allDay = allDay;
            ev.startMin = st.wHour * 60 + st.wMinute;
            ev.endMin = allDay ? 1440 : (et.wHour * 60 + et.wMinute);
            if (!allDay && ev.endMin <= ev.startMin) ev.endMin = std::min(1440, ev.startMin + 60);
            ev.startEpochSec = instStartSec;
            ev.endEpochSec = instStartSec + durSec;
            outEvents.push_back(std::move(ev));
        };

        if (rrule.empty()) {
            emitInstance(startSec);
            return;
        }

        // Parse simple RRULE: FREQ=DAILY|WEEKLY|MONTHLY, INTERVAL, COUNT, UNTIL, BYDAY
        std::string freq;
        int interval = 1;
        int maxCount = 260;
        int64_t untilSec = windowEndSec;
        std::vector<int> byDays;

        std::stringstream ss(rrule);
        std::string token;
        while (std::getline(ss, token, ';')) {
            size_t eq = token.find('=');
            if (eq == std::string::npos) continue;
            std::string k = token.substr(0, eq);
            std::string v = token.substr(eq + 1);
            if (k == "FREQ") freq = v;
            else if (k == "INTERVAL") interval = std::max(1, atoi(v.c_str()));
            else if (k == "COUNT") maxCount = std::clamp(atoi(v.c_str()), 1, 500);
            else if (k == "UNTIL") {
                bool ad = false; int64_t uSec = 0; SYSTEMTIME uSt{};
                if (ParseIcsDateTime(v, ad, uSec, uSt)) {
                    untilSec = std::min(untilSec, uSec + (ad ? 86399 : 0));
                }
            } else if (k == "BYDAY") {
                std::stringstream dss(v);
                std::string dtok;
                while (std::getline(dss, dtok, ',')) {
                    if (dtok.size() >= 2) {
                        int wd = WeekdayCodeToMon0(dtok.substr(dtok.size() - 2));
                        if (wd >= 0) byDays.push_back(wd);
                    }
                }
            }
        }

        int emitted = 0;
        bool hasExplicitCount = (rrule.find("COUNT=") != std::string::npos);
        if (freq == "DAILY") {
            int64_t step = static_cast<int64_t>(interval) * 86400;
            int64_t cur = startSec;
            if (!hasExplicitCount && cur + durSec < windowStartSec) {
                int64_t skip = (windowStartSec - durSec - cur) / step;
                if (skip > 0) cur += skip * step;
            }
            for (; cur <= untilSec && (!hasExplicitCount || emitted < maxCount) && emitted < 400; cur += step) {
                emitInstance(cur);
                ++emitted;
            }
        } else if (freq == "WEEKLY") {
            if (byDays.empty()) {
                byDays.push_back(DayOfWeekMon0(startSt.wYear, startSt.wMonth, startSt.wDay));
            }
            std::sort(byDays.begin(), byDays.end());
            int startWd = DayOfWeekMon0(startSt.wYear, startSt.wMonth, startSt.wDay);
            int64_t weekMonSec = startSec - static_cast<int64_t>(startWd) * 86400;
            int64_t weekStep = static_cast<int64_t>(interval) * 7 * 86400;
            int64_t baseWeek = weekMonSec;
            if (!hasExplicitCount && baseWeek + 7 * 86400 + durSec < windowStartSec) {
                int64_t skip = (windowStartSec - durSec - baseWeek - 7 * 86400) / weekStep;
                if (skip > 0) baseWeek += skip * weekStep;
            }
            for (int w = 0; w < 260 && (!hasExplicitCount || emitted < maxCount); ++w, baseWeek += weekStep) {
                if (baseWeek > untilSec + 7 * 86400) break;
                for (int wd : byDays) {
                    int64_t cand = baseWeek + static_cast<int64_t>(wd) * 86400;
                    if (cand < startSec) continue;
                    if (cand > untilSec || (hasExplicitCount && emitted >= maxCount)) break;
                    emitInstance(cand);
                    ++emitted;
                }
            }
        } else if (freq == "MONTHLY") {
            int startTotalM = startSt.wYear * 12 + (startSt.wMonth - 1);
            SYSTEMTIME winSt = EpochSecToLocalSystemTime(windowStartSec);
            int winTotalM = winSt.wYear * 12 + (winSt.wMonth - 1);
            int m = 0;
            if (!hasExplicitCount && winTotalM > startTotalM + interval) {
                m = ((winTotalM - startTotalM) / interval) * interval;
            }
            for (; m < 600 && (!hasExplicitCount || emitted < maxCount); m += interval) {
                int totalM = startTotalM + m;
                int y = totalM / 12;
                int mo = (totalM % 12) + 1;
                int d = std::min<int>(startSt.wDay, DaysInMonth(y, mo));
                SYSTEMTIME st = startSt;
                st.wYear = static_cast<WORD>(y);
                st.wMonth = static_cast<WORD>(mo);
                st.wDay = static_cast<WORD>(d);
                int64_t cand = LocalSystemTimeToEpochSec(st);
                if (cand > untilSec) break;
                emitInstance(cand);
                ++emitted;
            }
        } else if (freq == "YEARLY") {
            SYSTEMTIME winSt = EpochSecToLocalSystemTime(windowStartSec);
            int yOff = 0;
            if (!hasExplicitCount && winSt.wYear > startSt.wYear + interval) {
                yOff = ((winSt.wYear - startSt.wYear) / interval) * interval;
            }
            for (; yOff < 200 && (!hasExplicitCount || emitted < maxCount); yOff += interval) {
                int y = startSt.wYear + yOff;
                int d = std::min<int>(startSt.wDay, DaysInMonth(y, startSt.wMonth));
                SYSTEMTIME st = startSt;
                st.wYear = static_cast<WORD>(y);
                st.wDay = static_cast<WORD>(d);
                int64_t cand = LocalSystemTimeToEpochSec(st);
                if (cand > untilSec) break;
                emitInstance(cand);
                ++emitted;
            }
        } else {
            emitInstance(startSec);
        }
    };

    for (auto const& line : lines) {
        if (line == "BEGIN:VEVENT") {
            inEvent = true;
            resetEvent();
            continue;
        }
        if (line == "END:VEVENT") {
            if (inEvent) flushEvent();
            inEvent = false;
            continue;
        }
        if (!inEvent) continue;

        size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        std::string keyPart = line.substr(0, colon);
        std::string val = line.substr(colon + 1);
        size_t semi = keyPart.find(';');
        std::string key = (semi == std::string::npos) ? keyPart : keyPart.substr(0, semi);

        if (key == "SUMMARY") summary = val;
        else if (key == "DTSTART") dtStart = val;
        else if (key == "DTEND") dtEnd = val;
        else if (key == "RRULE") rrule = val;
        else if (key == "STATUS") status = val;
        else if (key == "DESCRIPTION") desc = val;
        else if (key == "LOCATION") loc = val;
        else if (key == "URL") urlField = val;
        else if (key == "EXDATE") {
            std::stringstream ess(val);
            std::string ex;
            while (std::getline(ess, ex, ',')) {
                bool ad = false; int64_t exSec = 0; SYSTEMTIME exSt{};
                if (ParseIcsDateTime(ex, ad, exSec, exSt)) {
                    exDatesDayKeys.insert(static_cast<int64_t>(exSt.wYear) * 10000 + exSt.wMonth * 100 + exSt.wDay);
                }
            }
        }
    }
}

void UpdateUpcomingIndex(CalendarSnapshot& snap) {
    SYSTEMTIME nowSt{};
    GetLocalTime(&nowSt);
    int64_t nowSec = LocalSystemTimeToEpochSec(nowSt);
    snap.upcomingIndex = -1;
    snap.upcomingInMinutes = 9999;

    for (size_t i = 0; i < snap.events.size(); ++i) {
        auto const& ev = snap.events[i];
        if (ev.allDay) continue;
        if (ev.endEpochSec <= nowSec) continue;
        int diffMin = static_cast<int>((ev.startEpochSec - nowSec) / 60);
        if (diffMin <= 60 && diffMin < snap.upcomingInMinutes) {
            snap.upcomingInMinutes = diffMin;
            snap.upcomingIndex = static_cast<int>(i);
        }
    }
}

void SyncCalendars(std::vector<std::wstring> const& urls, CalendarSnapshot& out) {
    out.hasUrls = !urls.empty();
    out.events.clear();
    if (urls.empty()) {
        out.statusText = L"No ICS URL";
        out.upcomingIndex = -1;
        return;
    }

    SYSTEMTIME nowSt{};
    GetLocalTime(&nowSt);
    int64_t nowSec = LocalSystemTimeToEpochSec(nowSt);
    int64_t winStart = nowSec - 45LL * 86400;
    int64_t winEnd = nowSec + 90LL * 86400;

    int okCount = 0;
    for (auto const& u : urls) {
        if (g_stopRequested.load()) return;
        std::string raw;
        if (_wcsnicmp(u.c_str(), L"https://", 8) == 0 ||
            _wcsnicmp(u.c_str(), L"webcal://", 9) == 0) {
            raw = DownloadHttps(u);
        } else if (_wcsnicmp(u.c_str(), L"http://", 7) != 0) {
            raw = ReadLocalFile(u);
        }
        if (!raw.empty()) {
            ParseIcsContent(raw, winStart, winEnd, out.events);
            ++okCount;
        }
    }

    std::sort(out.events.begin(), out.events.end(), [](CalendarEvent const& a, CalendarEvent const& b) {
        if (a.startEpochSec != b.startEpochSec) return a.startEpochSec < b.startEpochSec;
        return a.title < b.title;
    });

    UpdateUpcomingIndex(out);

    wchar_t buf[64];
    if (okCount == 0) {
        swprintf_s(buf, L"Sync failed");
    } else {
        swprintf_s(buf, L"%zu events", out.events.size());
    }
    out.statusText = buf;
}

}  // namespace Ics

// ============================================================================
// Backend Module 4: System Metrics (CPU, RAM, Battery)
// ============================================================================

class SystemMonitor {
public:
    void Poll(SystemSnapshot& out) {
        // CPU %
        FILETIME idle{}, kernel{}, user{};
        if (GetSystemTimes(&idle, &kernel, &user)) {
            uint64_t i = FileTimeToU64(idle);
            uint64_t k = FileTimeToU64(kernel);
            uint64_t u = FileTimeToU64(user);
            if (m_hasPrevCpu) {
                uint64_t di = i - m_prevIdle;
                uint64_t dt = (k - m_prevKernel) + (u - m_prevUser);
                if (dt > 0) {
                    int pct = static_cast<int>(std::round(100.0 * static_cast<double>(dt - di) / static_cast<double>(dt)));
                    out.cpuPercent = std::clamp(pct, 0, 100);
                }
            }
            m_prevIdle = i;
            m_prevKernel = k;
            m_prevUser = u;
            m_hasPrevCpu = true;
        }

        // RAM
        MEMORYSTATUSEX ms{};
        ms.dwLength = sizeof(ms);
        if (GlobalMemoryStatusEx(&ms)) {
            out.ramPercent = static_cast<int>(ms.dwMemoryLoad);
            out.ramTotalGb = static_cast<double>(ms.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
            out.ramUsedGb = static_cast<double>(ms.ullTotalPhys - ms.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);
        }

        // Battery & Windows 11 Energy Saver state (which pauses DWM HostBackdrop blur)
        SYSTEM_POWER_STATUS sps{};
        bool saver = false;
        if (GetSystemPowerStatus(&sps)) {
            out.onAcPower = (sps.ACLineStatus == 1);
            saver = (sps.SystemStatusFlag != 0);
            if (sps.BatteryFlag == 128 || sps.BatteryLifePercent == 255) {
                out.batteryPercent = -1;
                out.batteryCharging = false;
            } else {
                out.batteryPercent = static_cast<int>(sps.BatteryLifePercent);
                out.batteryCharging = ((sps.BatteryFlag & 8) != 0);
            }
        }
        DWORD regSaver = 0;
        DWORD regSz = sizeof(regSaver);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Power",
                         L"EnergySaverState", RRF_RT_REG_DWORD, nullptr, &regSaver, &regSz) == ERROR_SUCCESS) {
            if (regSaver >= 2) saver = true;
        }
        out.energySaver = saver;

        // Live Network Throughput (Down / Up bytes/sec)
        PMIB_IF_TABLE2 table = nullptr;
        if (GetIfTable2(&table) == NO_ERROR && table) {
            uint64_t totalIn = 0;
            uint64_t totalOut = 0;
            for (ULONG i = 0; i < table->NumEntries; ++i) {
                auto const& row = table->Table[i];
                if (row.OperStatus != IfOperStatusUp) continue;
                if (row.Type == IF_TYPE_SOFTWARE_LOOPBACK || row.Type == IF_TYPE_TUNNEL) continue;
                if (row.InterfaceAndOperStatusFlags.FilterInterface) continue;
                totalIn += row.InOctets;
                totalOut += row.OutOctets;
            }
            FreeMibTable(table);
            ULONGLONG nowMs = GetTickCount64();
            if (m_hasPrevNet && nowMs > m_prevNetMs && totalIn >= m_prevInBytes && totalOut >= m_prevOutBytes) {
                double sec = static_cast<double>(nowMs - m_prevNetMs) / 1000.0;
                out.netDownBps = static_cast<double>(totalIn - m_prevInBytes) / sec;
                out.netUpBps = static_cast<double>(totalOut - m_prevOutBytes) / sec;
            }
            m_prevInBytes = totalIn;
            m_prevOutBytes = totalOut;
            m_prevNetMs = nowMs;
            m_hasPrevNet = true;
        }
    }

private:
    static uint64_t FileTimeToU64(FILETIME const& ft) {
        return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    }
    bool m_hasPrevCpu = false;
    uint64_t m_prevIdle = 0;
    uint64_t m_prevKernel = 0;
    uint64_t m_prevUser = 0;
    bool m_hasPrevNet = false;
    uint64_t m_prevInBytes = 0;
    uint64_t m_prevOutBytes = 0;
    ULONGLONG m_prevNetMs = 0;
};

// ============================================================================
// Background Threads: Dedicated Calendar Sync + Event-Driven Audio/Media/System
// ============================================================================

DWORD WINAPI CalendarSyncProc(LPVOID) {
    CalendarSnapshot localCal{};
    ULONGLONG lastCalSync = 0;
    bool initialSynced = false;
    std::vector<std::wstring> lastIcsUrls;

    while (!g_stopRequested.load()) {
        bool forceNow = g_calSyncRequested.exchange(false);
        ULONGLONG now = GetTickCount64();

        ModSettings s = GetSettingsSnapshot();
        std::vector<std::wstring> mergedUrls = s.icsUrls;
        for (auto const& extra : LoadLinesFromDataFile(L"ics_urls.txt")) {
            if (std::find(mergedUrls.begin(), mergedUrls.end(), extra) == mergedUrls.end()) {
                mergedUrls.push_back(extra);
            }
        }
        if (mergedUrls != lastIcsUrls) {
            lastIcsUrls = mergedUrls;
            forceNow = true;
        }

        ULONGLONG syncIntervalMs = static_cast<ULONGLONG>(std::max(1, s.calendarSyncMinutes)) * 60000ULL;
        bool updated = false;
        if (!g_stopRequested.load() &&
            (forceNow || !initialSynced || (now - lastCalSync >= syncIntervalMs))) {
            initialSynced = true;
            lastCalSync = now;
            {
                std::lock_guard<std::mutex> lock(g_dataMutex);
                g_calendarData.syncing = true;
                g_calendarData.hasUrls = !mergedUrls.empty();
                g_calendarData.statusText = mergedUrls.empty() ? L"No ICS URL set" : L"Syncing...";
            }
            NotifyUiDataUpdated();

            Ics::SyncCalendars(mergedUrls, localCal);
            localCal.syncing = false;
            updated = true;
        } else {
            int prevIdx = localCal.upcomingIndex;
            int prevMin = localCal.upcomingInMinutes;
            Ics::UpdateUpcomingIndex(localCal);
            if (localCal.upcomingIndex != prevIdx || localCal.upcomingInMinutes != prevMin) {
                updated = true;
            }
        }

        if (updated && !g_stopRequested.load()) {
            {
                std::lock_guard<std::mutex> lock(g_dataMutex);
                g_calendarData = localCal;
            }
            NotifyUiDataUpdated();
        }

        if (HANDLE ev = g_calWakeEvent.load()) {
            WaitForSingleObject(ev, 30000);
        } else {
            Sleep(1000);
        }
    }
    return 0;
}

DWORD WINAPI BackendWorkerProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    AudioController audio;
    MediaController media;
    SystemMonitor sysMon;

    AudioSnapshot localAudio{};
    MediaSnapshot localMedia{};
    SystemSnapshot localSys{};

    ULONGLONG lastAudioPoll = 0;
    ULONGLONG lastMediaPoll = 0;
    ULONGLONG lastSysPoll = 0;

    while (!g_stopRequested.load()) {
        // 1. Drain any pending UI commands immediately (never blocked by calendar sync)
        std::deque<WorkerCommand> cmds;
        {
            std::lock_guard<std::mutex> lock(g_cmdMutex);
            cmds.swap(g_cmdQueue);
        }

        bool updated = false;

        for (auto const& c : cmds) {
            switch (c.type) {
                case WorkerCmdType::MediaPlayPause:
                case WorkerCmdType::MediaPrev:
                case WorkerCmdType::MediaNext:
                case WorkerCmdType::MediaSeek:
                    media.ExecuteCommand(c.type, c.value);
                    Sleep(50);
                    media.Poll(localMedia);
                    lastMediaPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioToggleMute:
                    audio.ToggleMute(localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioToggleDeafen:
                    audio.ToggleDeafen(localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioSetOutputVol:
                    audio.SetVolume(eRender, c.value, localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioSetInputVol:
                    audio.SetVolume(eCapture, c.value, localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioAdjustOutputVol:
                    audio.Poll(localAudio);
                    audio.SetVolume(eRender, localAudio.outputVolume + c.value, localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioCycleOutput:
                    audio.CycleDevice(eRender, localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::AudioCycleInput:
                    audio.CycleDevice(eCapture, localAudio);
                    lastAudioPoll = GetTickCount64();
                    updated = true;
                    break;
                case WorkerCmdType::CalendarSyncNow:
                    SignalCalendarWake(true);
                    break;
            }
        }

        ULONGLONG now = GetTickCount64();
        bool expanded = g_notchExpanded.load();

        auto audioChanged = [](AudioSnapshot const& a, AudioSnapshot const& b) {
            return a.defaultOutputId != b.defaultOutputId ||
                   a.defaultInputId != b.defaultInputId ||
                   a.outputMuted != b.outputMuted ||
                   a.inputMuted != b.inputMuted ||
                   a.deafened != b.deafened ||
                   a.outputDevices.size() != b.outputDevices.size() ||
                   a.inputDevices.size() != b.inputDevices.size() ||
                   std::fabs(a.outputVolume - b.outputVolume) > 0.004f ||
                   std::fabs(a.inputVolume - b.inputVolume) > 0.004f;
        };
        auto mediaChanged = [](MediaSnapshot const& a, MediaSnapshot const& b) {
            return a.hasSession != b.hasSession ||
                   a.isPlaying != b.isPlaying ||
                   a.title != b.title ||
                   a.artist != b.artist ||
                   a.appName != b.appName ||
                   a.artVersion != b.artVersion ||
                   std::fabs(a.durationSec - b.durationSec) > 0.5 ||
                   (a.isPlaying && std::fabs(a.positionSec - b.positionSec) > 0.9);
        };
        auto sysChanged = [](SystemSnapshot const& a, SystemSnapshot const& b) {
            return a.cpuPercent != b.cpuPercent ||
                   a.ramPercent != b.ramPercent ||
                   a.batteryPercent != b.batteryPercent ||
                   a.batteryCharging != b.batteryCharging ||
                   a.onAcPower != b.onAcPower ||
                   a.energySaver != b.energySaver ||
                   std::fabs(a.netDownBps - b.netDownBps) > 512.0 ||
                   std::fabs(a.netUpBps - b.netUpBps) > 512.0;
        };

        // Event-driven CoreAudio refresh (only on callback dirty flag or 30s safety fallback)
        if (g_audioDirty.exchange(false) || lastAudioPoll == 0 || (now - lastAudioPoll >= 30000)) {
            AudioSnapshot nextAudio = localAudio;
            audio.Poll(nextAudio);
            lastAudioPoll = now;
            if (audioChanged(localAudio, nextAudio)) {
                localAudio = std::move(nextAudio);
                updated = true;
            }
        }

        // Event-driven SMTC refresh (only on callback dirty flag or 15s timeline sync)
        if (g_mediaDirty.exchange(false) || lastMediaPoll == 0 || (now - lastMediaPoll >= 15000)) {
            MediaSnapshot nextMedia = localMedia;
            media.Poll(nextMedia);
            lastMediaPoll = now;
            if (mediaChanged(localMedia, nextMedia)) {
                localMedia = std::move(nextMedia);
                updated = true;
            }
        }

        // System stats: 1.5s live updates when expanded, quiet 20s battery/saver check when compact
        ULONGLONG sysInterval = expanded ? 1500ULL : 20000ULL;
        if (lastSysPoll == 0 || (now - lastSysPoll >= sysInterval)) {
            SystemSnapshot nextSys = localSys;
            sysMon.Poll(nextSys);
            lastSysPoll = now;
            if (sysChanged(localSys, nextSys)) {
                localSys = nextSys;
                updated = true;
            }
        }

        if (updated && !g_stopRequested.load()) {
            {
                std::lock_guard<std::mutex> lock(g_dataMutex);
                g_audioData = localAudio;
                g_mediaData = localMedia;
                g_systemData = localSys;
            }
            NotifyUiDataUpdated();
        }

        if (HANDLE ev = g_workerWakeEvent.load()) {
            WaitForSingleObject(ev, expanded ? 1500 : 5000);
        } else {
            Sleep(500);
        }
    }

    media.Shutdown();
    audio.RestoreOnUninit();
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

// ============================================================================
// Dynamic Notch Overlay Window & Multi-Tab Acrylic Renderer
// ============================================================================

class NotchOverlay {
public:
    bool Init(HINSTANCE hInst) {
        QueryPerformanceFrequency(&m_qpcFreq);
        m_settings = GetSettingsSnapshot();
        m_activeStyle = m_settings.style;
        m_activeTheme = m_settings.theme;
        m_activeBlur = m_settings.blurAmount;
        m_shelfFiles = LoadLinesFromDataFile(L"shelf.txt");
        m_hasPastedIcs = !LoadLinesFromDataFile(L"ics_urls.txt").empty();

        SYSTEMTIME st{};
        GetLocalTime(&st);
        m_calViewYear = st.wYear;
        m_calViewMonth = st.wMonth;
        m_calSelYear = st.wYear;
        m_calSelMonth = st.wMonth;
        m_calSelDay = st.wDay;
        RefreshClockStrings();

        if (!CreateDispatcher()) return false;
        if (!CreateOverlayWindow(hInst)) return false;
        if (!InitD3DAndD2D()) return false;
        if (!InitComposition()) return false;
        if (!StartVsyncThread()) return false;

        DragAcceptFiles(m_hwnd, TRUE);

        m_dropTarget = new NotchDropTarget(this);
        if (FAILED(RegisterDragDrop(m_hwnd, m_dropTarget))) {
            m_dropTarget->Release();
            m_dropTarget = nullptr;
        }

        if (m_settings.enableClipboardHistory) {
            AddClipboardFormatListener(m_hwnd);
            m_clipListenerActive = true;
            CaptureClipboardText();
        }

        UpdateWindowGeometry(true);
        RenderFrame();

        ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
        ConfigureWindowBackdrop();
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        SetTimer(m_hwnd, kTimerClock, 1000, nullptr);
        return true;
    }

    void Shutdown() {
        StopVsyncThread();
        if (m_hwnd) {
            if (m_dropTarget) {
                RevokeDragDrop(m_hwnd);
                m_dropTarget->Detach();
                m_dropTarget->Release();
                m_dropTarget = nullptr;
            }
            if (m_clipListenerActive) {
                RemoveClipboardFormatListener(m_hwnd);
                m_clipListenerActive = false;
            }
            KillTimer(m_hwnd, kTimerClock);
            KillTimer(m_hwnd, kTimerCollapseDelay);
            KillTimer(m_hwnd, kTimerEqualizer);
        }

        m_artBitmap = nullptr;
        m_wicFactory = nullptr;

        m_surfaceBrush = nullptr;
        m_drawingSurface = nullptr;
        m_compGraphics = nullptr;
        m_blurBrush = nullptr;
        m_backdropBrush = nullptr;
        m_overlayVisual = nullptr;
        m_backdropVisual = nullptr;
        m_roundedGeom = nullptr;
        m_pathGeom = nullptr;
        m_clip = nullptr;
        m_rootVisual = nullptr;
        m_target = nullptr;
        m_compositor = nullptr;

        m_fmtCompact = nullptr;
        m_fmtSmall = nullptr;
        m_fmtSmallBold = nullptr;
        m_fmtBodyBold = nullptr;
        m_fmtTitle = nullptr;
        m_fmtCalDay = nullptr;
        m_dwriteFactory = nullptr;
        m_d2dDevice = nullptr;
        m_d2dFactory = nullptr;
        m_d3dDevice = nullptr;

        if (m_hwnd) {
            DestroyWindow(m_hwnd);
            m_hwnd = nullptr;
            g_hwnd.store(nullptr);
        }
        m_dqController = nullptr;
    }

    void RunMessageLoop() {
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    void ReloadSettings() {
        ModSettings next = GetSettingsSnapshot();
        bool styleChanged = (next.style != m_settings.style);
        bool themeChanged = (next.theme != m_settings.theme);
        bool blurChanged = (std::fabs(next.blurAmount - m_settings.blurAmount) > 0.1f);
        m_settings = next;
        if (styleChanged) m_activeStyle = next.style;
        if (themeChanged) {
            m_activeTheme = next.theme;
            ConfigureWindowBackdrop();
        }
        if (blurChanged || themeChanged) {
            m_activeBlur = next.blurAmount;
            RebuildBlurBrush();
        }
        if (m_hwnd) {
            if (m_settings.enableClipboardHistory && !m_clipListenerActive) {
                AddClipboardFormatListener(m_hwnd);
                m_clipListenerActive = true;
            } else if (!m_settings.enableClipboardHistory && m_clipListenerActive) {
                RemoveClipboardFormatListener(m_hwnd);
                m_clipListenerActive = false;
                m_clipHistory.clear();
                m_clipScroll = 0;
            }
        }
        UpdateWindowGeometry(true);
        RenderFrame();
    }

private:
    static float Lerp(float a, float b, float t) { return a + (b - a) * t; }

    struct HitRegion {
        int id = 0;
        D2D1_RECT_F rect{};
        std::wstring payload;
        int extraA = 0;
        int extraB = 0;
        int extraC = 0;
    };

    enum HitId {
        kHitNone = 0,
        kHitTabMedia = 1,
        kHitTabAudio = 2,
        kHitTabShelf = 3,
        kHitTabCalendar = 4,
        kHitTabSystem = 5,
        kHitHeaderMute = 10,
        kHitHeaderDeafen = 11,
        kHitHeaderPin = 12,
        kHitMediaPrev = 20,
        kHitMediaPlayPause = 21,
        kHitMediaNext = 22,
        kHitMediaSeek = 23,
        kHitAudioOutSlider = 30,
        kHitAudioInSlider = 31,
        kHitAudioOutSwitch = 32,
        kHitAudioInSwitch = 33,
        kHitAudioMuteBtn = 34,
        kHitAudioDeafenBtn = 35,
        kHitCalPrevMonth = 40,
        kHitCalNextMonth = 41,
        kHitCalToday = 42,
        kHitCalSync = 43,
        kHitCalDay = 44,
        kHitCalJoin = 45,
        kHitCalPasteIcs = 46,
        kHitCalClearIcs = 47,
        kHitSysToggleStyle = 50,
        kHitSysCycleTheme = 51,
        kHitSysCycleBlur = 52,
        kHitShelfAdd = 60,
        kHitShelfClear = 61,
        kHitShelfItem = 62,
        kHitShelfOpen = 63,
        kHitShelfDel = 64,
        kHitClipClear = 65,
        kHitClipItem = 66,
    };

    bool StartVsyncThread() {
        m_vsyncStop.store(false);
        m_animActive.store(false);
        m_vsyncPosted.store(false);
        m_vsyncWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);  // auto-reset prevents race
        if (!m_vsyncWakeEvent) return false;

        m_vsyncThread = CreateThread(nullptr, 0, VsyncThreadProc, this, 0, nullptr);
        if (!m_vsyncThread) {
            CloseHandle(m_vsyncWakeEvent);
            m_vsyncWakeEvent = nullptr;
            return false;
        }
        return true;
    }

    void StopVsyncThread() {
        m_vsyncStop.store(true);
        m_animActive.store(false);
        if (m_vsyncWakeEvent) SetEvent(m_vsyncWakeEvent);
        if (m_vsyncThread) {
            WaitForSingleObject(m_vsyncThread, INFINITE);
            CloseHandle(m_vsyncThread);
            m_vsyncThread = nullptr;
        }
        if (m_vsyncWakeEvent) {
            CloseHandle(m_vsyncWakeEvent);
            m_vsyncWakeEvent = nullptr;
        }
    }

    static DWORD WINAPI VsyncThreadProc(LPVOID param) {
        auto* self = reinterpret_cast<NotchOverlay*>(param);
        while (!self->m_vsyncStop.load()) {
            if (!self->m_animActive.load()) {
                WaitForSingleObject(self->m_vsyncWakeEvent, INFINITE);
                if (self->m_vsyncStop.load()) break;
                if (!self->m_animActive.load()) continue;
            }
            if (FAILED(DwmFlush())) Sleep(8);
            if (self->m_vsyncStop.load()) break;
            if (!self->m_animActive.load()) continue;

            if (!self->m_vsyncPosted.exchange(true)) {
                if (self->m_hwnd) {
                    PostMessageW(self->m_hwnd, WM_APP_VSYNC, 0, 0);
                } else {
                    self->m_vsyncPosted.store(false);
                }
            }
        }
        return 0;
    }

    void RefreshClockStrings() {
        SYSTEMTIME st{};
        GetLocalTime(&st);
        swprintf_s(m_cachedTime, L"%02u:%02u", st.wHour, st.wMinute);
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd, dd MMM",
                        m_cachedDate, ARRAYSIZE(m_cachedDate), nullptr);
    }

    bool CreateDispatcher() {
        DispatcherQueueOptions opts{};
        opts.dwSize = sizeof(opts);
        opts.threadType = DQTYPE_THREAD_CURRENT;
        opts.apartmentType = DQTAT_COM_NONE;

        ABI::Windows::System::IDispatcherQueueController* rawCtrl = nullptr;
        HRESULT hr = CreateDispatcherQueueController(opts, &rawCtrl);
        if (FAILED(hr) || !rawCtrl) return false;
        winrt::attach_abi(m_dqController, rawCtrl);
        return true;
    }

    void ConfigureWindowBackdrop() {
        if (!m_hwnd) return;

        MARGINS margins{-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(m_hwnd, &margins);

        BOOL dark = (m_activeTheme != AcrylicThemeId::Frost) ? TRUE : FALSE;
        DwmSetWindowAttribute(m_hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark, sizeof(dark));

        COLORREF noBorder = 0xFFFFFFFE;  // DWMWA_COLOR_NONE
        DwmSetWindowAttribute(m_hwnd, 34 /* DWMWA_BORDER_COLOR */, &noBorder, sizeof(noBorder));

        BOOL useHostBackdrop = TRUE;
        DwmSetWindowAttribute(m_hwnd, 17 /* DWMWA_USE_HOSTBACKDROPBRUSH */,
                              &useHostBackdrop, sizeof(useHostBackdrop));

        // Critical for WS_EX_NOACTIVATE + Win32 WS_POPUP overlays on Windows 11:
        // 1) WCA_FORCE_ACTIVEWINDOW_APPEARANCE (15) prevents DWM from turning off HostBackdrop
        //    blur when another app holds foreground focus.
        // 2) WCA_ACCENT_POLICY (19) with ACCENT_ENABLE_HOSTBACKDROP (5) instructs DWM to feed
        //    live desktop + background window pixels into Compositor::CreateHostBackdropBrush().
        struct AccentPolicy {
            int state;
            int flags;
            DWORD gradientColor;
            int animationId;
        };
        struct WinCompAttrData {
            DWORD attrib;
            PVOID pvData;
            SIZE_T cbData;
        };
        using SetWcaFn = BOOL(WINAPI*)(HWND, WinCompAttrData*);
        static auto setWca = reinterpret_cast<SetWcaFn>(reinterpret_cast<void*>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute")));
        if (setWca) {
            BOOL forceActive = TRUE;
            WinCompAttrData activeData{15 /* WCA_FORCE_ACTIVEWINDOW_APPEARANCE */,
                                       &forceActive, sizeof(forceActive)};
            setWca(m_hwnd, &activeData);

            AccentPolicy ap{5 /* ACCENT_ENABLE_HOSTBACKDROP */, 0, 0, 0};
            WinCompAttrData accentData{19 /* WCA_ACCENT_POLICY */, &ap, sizeof(ap)};
            setWca(m_hwnd, &accentData);
        }
    }

    bool CreateOverlayWindow(HINSTANCE hInst) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = StaticWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kWindowClassName;
        if (!RegisterClassExW(&wc)) {
            return false;
        }

        DWORD exStyle = WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST |
                        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
        m_hwnd = CreateWindowExW(
            exStyle, kWindowClassName, L"Dynamic Notch Liquid Glass", WS_POPUP,
            0, 0, 260, 44, nullptr, nullptr, hInst, this);
        if (!m_hwnd) return false;

        ConfigureWindowBackdrop();

        g_hwnd.store(m_hwnd);
        return true;
    }

    bool InitD3DAndD2D() {
        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0,
        };
        HRESULT hr = D3D11CreateDevice(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
            levels, ARRAYSIZE(levels), D3D11_SDK_VERSION,
            m_d3dDevice.put(), nullptr, nullptr);
        if (FAILED(hr)) {
            hr = D3D11CreateDevice(
                nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                levels, ARRAYSIZE(levels), D3D11_SDK_VERSION,
                m_d3dDevice.put(), nullptr, nullptr);
        }
        if (FAILED(hr)) return false;

        D2D1_FACTORY_OPTIONS fOpts{};
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                     __uuidof(ID2D1Factory1), &fOpts, m_d2dFactory.put_void()))) {
            return false;
        }
        winrt::com_ptr<IDXGIDevice> dxgiDevice;
        if (FAILED(m_d3dDevice->QueryInterface(__uuidof(IDXGIDevice), dxgiDevice.put_void()))) return false;
        if (FAILED(m_d2dFactory->CreateDevice(dxgiDevice.get(), m_d2dDevice.put()))) return false;
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(m_dwriteFactory.put())))) {
            return false;
        }

        CoCreateInstance(kClsidWicImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         __uuidof(IWICImagingFactory), m_wicFactory.put_void());
        return true;
    }

    void RecreateTextFormats() {
        auto makeFmt = [&](const wchar_t* family, float sizeDip, DWRITE_FONT_WEIGHT weight,
                           DWRITE_TEXT_ALIGNMENT align, winrt::com_ptr<IDWriteTextFormat>& out) {
            out = nullptr;
            m_dwriteFactory->CreateTextFormat(
                family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, sizeDip * m_scale, L"en-us", out.put());
            if (!out) {
                m_dwriteFactory->CreateTextFormat(
                    L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL, sizeDip * m_scale, L"en-us", out.put());
            }
            if (out) {
                out->SetTextAlignment(align);
                out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                winrt::com_ptr<IDWriteInlineObject> ellipsis;
                if (SUCCEEDED(m_dwriteFactory->CreateEllipsisTrimmingSign(out.get(), ellipsis.put()))) {
                    out->SetTrimming(&trim, ellipsis.get());
                }
            }
        };

        makeFmt(L"Segoe UI Variable Text", 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtCompact);
        makeFmt(L"Segoe UI Variable Text", 10.5f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtSmall);
        makeFmt(L"Segoe UI Variable Text", 10.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_CENTER, m_fmtSmallBold);
        makeFmt(L"Segoe UI Variable Text", 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtBodyBold);
        makeFmt(L"Segoe UI Variable Display", 17.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtTitle);
        makeFmt(L"Segoe UI Variable Text", 10.0f, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_CENTER, m_fmtCalDay);
    }

    bool InitComposition() {
        try {
            m_compositor = winrt::Windows::UI::Composition::Compositor();
            auto desktopInterop = m_compositor.as<ICompositorDesktopInterop>();
            void* rawTarget = nullptr;
            if (FAILED(desktopInterop->CreateDesktopWindowTarget(m_hwnd, TRUE, &rawTarget)) || !rawTarget) {
                return false;
            }
            winrt::attach_abi(m_target, rawTarget);

            auto compInterop = m_compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
            ABI::Windows::UI::Composition::ICompositionGraphicsDevice* rawGraphics = nullptr;
            if (FAILED(compInterop->CreateGraphicsDevice(m_d2dDevice.get(), &rawGraphics)) || !rawGraphics) {
                return false;
            }
            winrt::attach_abi(m_compGraphics, rawGraphics);

            m_rootVisual = m_compositor.CreateContainerVisual();
            m_backdropVisual = m_compositor.CreateSpriteVisual();
            m_overlayVisual = m_compositor.CreateSpriteVisual();

            m_roundedGeom = m_compositor.CreateRoundedRectangleGeometry();
            m_pathGeom = m_compositor.CreatePathGeometry();
            m_clip = m_compositor.CreateGeometricClip();
            m_rootVisual.Clip(m_clip);

            m_backdropBrush = m_compositor.CreateHostBackdropBrush();
            RebuildBlurBrush();

            m_rootVisual.Children().InsertAtBottom(m_backdropVisual);
            m_rootVisual.Children().InsertAtTop(m_overlayVisual);
            m_target.Root(m_rootVisual);
            return true;
        } catch (...) {
            return false;
        }
    }

    void RebuildBlurBrush() {
        try {
            if (!m_compositor || !m_backdropBrush) return;
            if (m_activeBlur <= 0.5f) {
                m_blurBrush = nullptr;
                m_backdropVisual.Brush(m_backdropBrush);
                return;
            }
            auto blurEffect = winrt::make_self<GaussianBlurEffect>();
            blurEffect->m_blurAmount = m_activeBlur;
            blurEffect->m_source = winrt::Windows::UI::Composition::CompositionEffectSourceParameter(L"Backdrop");

            // Optical vibrance boost so blurred colors behind Liquid Glass glow vividly
            auto satEffect = winrt::make_self<ColorMatrixEffect>();
            satEffect->m_source = *blurEffect;
            satEffect->SetSaturation(m_activeTheme == AcrylicThemeId::Liquid ? 1.42f : 1.18f);

            auto factory = m_compositor.CreateEffectFactory(*satEffect);
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"Backdrop", m_backdropBrush);
            m_blurBrush = brush;
            m_backdropVisual.Brush(m_blurBrush);
        } catch (...) {
            try {
                auto blurEffect = winrt::make_self<GaussianBlurEffect>();
                blurEffect->m_blurAmount = m_activeBlur;
                blurEffect->m_source = winrt::Windows::UI::Composition::CompositionEffectSourceParameter(L"Backdrop");
                auto factory = m_compositor.CreateEffectFactory(*blurEffect);
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"Backdrop", m_backdropBrush);
                m_blurBrush = brush;
                m_backdropVisual.Brush(m_blurBrush);
            } catch (...) {
                m_backdropVisual.Brush(m_backdropBrush);
            }
        }
    }

    void EnsureDrawingSurface(int widthPx, int heightPx) {
        if (widthPx <= 0 || heightPx <= 0 || !m_compGraphics) return;
        if (m_drawingSurface && m_surfaceW == widthPx && m_surfaceH == heightPx) return;
        if (!m_drawingSurface) {
            m_drawingSurface = m_compGraphics.CreateDrawingSurface(
                {static_cast<float>(widthPx), static_cast<float>(heightPx)},
                winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
            m_surfaceBrush = m_compositor.CreateSurfaceBrush(m_drawingSurface);
            m_surfaceBrush.Stretch(winrt::Windows::UI::Composition::CompositionStretch::Fill);
            m_overlayVisual.Brush(m_surfaceBrush);
        } else {
            auto interop = m_drawingSurface.as<ICompositionDrawingSurfaceInterop>();
            interop->Resize(SIZE{widthPx, heightPx});
        }
        m_surfaceW = widthPx;
        m_surfaceH = heightPx;
    }

    void UpdateWindowGeometry(bool forcePosition) {
        HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(mon, &mi);

        UINT dpi = GetDpiForWindow(m_hwnd);
        if (dpi == 0) dpi = 96;
        float nextScale = static_cast<float>(dpi) / 96.0f;
        bool dpiChanged = (std::fabs(nextScale - m_scale) > 0.001f);
        m_scale = nextScale;
        if (dpiChanged || !m_fmtCompact) RecreateTextFormats();

        int maxBodyW = std::max(m_settings.compactWidth, m_settings.expandedWidth);
        int maxBodyH = std::max(m_settings.compactHeight, m_settings.expandedHeight);
        int nextWinW = static_cast<int>(std::ceil((maxBodyW + 120) * m_scale));
        int nextWinH = static_cast<int>(std::ceil((maxBodyH + m_settings.topOffset + 64) * m_scale));

        int monW = mi.rcMonitor.right - mi.rcMonitor.left;
        int x = mi.rcMonitor.left + (monW - nextWinW) / 2;
        int y = mi.rcMonitor.top;

        if (forcePosition || nextWinW != m_winW || nextWinH != m_winH || x != m_winX || y != m_winY) {
            m_winW = nextWinW;
            m_winH = nextWinH;
            m_winX = x;
            m_winY = y;
            EnsureDrawingSurface(m_winW, m_winH);
            if (m_rootVisual) {
                winrt::Windows::Foundation::Numerics::float2 sz{
                    static_cast<float>(m_winW), static_cast<float>(m_winH)};
                m_rootVisual.Size(sz);
                m_backdropVisual.Size(sz);
                m_overlayVisual.Size(sz);
            }
            m_lastViewport = RECT{0, 0, 0, 0};
            SyncWindowViewport(ComputeCurrentMetrics(), true);
        }
    }

    struct ShapeMetrics {
        float left = 0.0f;
        float top = 0.0f;
        float width = 0.0f;
        float height = 0.0f;
        float radius = 0.0f;
        float ear = 0.0f;
        bool isNotch = false;
    };

    ShapeMetrics ComputeCurrentMetrics() const {
        float tw = m_widthPos;
        float th = m_heightPos;
        float tClamped = std::clamp(th, 0.0f, 1.0f);

        // Give slightly wider compact pill when media is playing
        float baseCompactW = static_cast<float>(m_settings.compactWidth);
        if (m_uiMedia.isPlaying) {
            baseCompactW = std::max(baseCompactW, 252.0f);
        }

        ShapeMetrics m{};
        m.isNotch = (m_activeStyle == NotchStyle::Notch);
        float rawW = Lerp(baseCompactW, static_cast<float>(m_settings.expandedWidth), tw) * m_scale;
        float rawH = Lerp(static_cast<float>(m_settings.compactHeight),
                          static_cast<float>(m_settings.expandedHeight), th) * m_scale;
        m.width = std::clamp(rawW, 64.0f * m_scale, static_cast<float>(m_winW) - 36.0f * m_scale);
        m.height = std::clamp(rawH, 22.0f * m_scale, static_cast<float>(m_winH) - 12.0f * m_scale);
        m.left = (static_cast<float>(m_winW) - m.width) * 0.5f;

        if (m.isNotch) {
            m.top = 0.0f;
            m.ear = Lerp(12.0f, 16.0f, tClamped) * m_scale;
            m.radius = Lerp(15.0f, 24.0f, tClamped) * m_scale;
        } else {
            m.top = static_cast<float>(m_settings.topOffset) * m_scale;
            m.ear = 0.0f;
            float pillRadius = m.height * 0.5f;
            float expandedRadius = std::min(24.0f * m_scale, pillRadius);
            m.radius = Lerp(pillRadius, expandedRadius, tClamped);
        }
        return m;
    }

    winrt::com_ptr<ID2D1PathGeometry> BuildNotchPathGeometry(ShapeMetrics const& m, float inset) const {
        winrt::com_ptr<ID2D1PathGeometry> path;
        if (FAILED(m_d2dFactory->CreatePathGeometry(path.put()))) return nullptr;
        winrt::com_ptr<ID2D1GeometrySink> sink;
        if (FAILED(path->Open(sink.put()))) return nullptr;

        float l = m.left + inset;
        float r = m.left + m.width - inset;
        float h = std::max(4.0f, m.height - inset);
        float ear = std::max(2.0f, m.ear);
        float br = std::min(m.radius, std::min((r - l) * 0.45f, std::max(2.0f, h - ear)));
        constexpr float k = 0.55228475f;

        sink->BeginFigure(D2D1::Point2F(l - ear, 0.0f), D2D1_FIGURE_BEGIN_FILLED);
        sink->AddBezier(D2D1::BezierSegment(
            D2D1::Point2F(l - ear * (1.0f - k), 0.0f),
            D2D1::Point2F(l, ear * (1.0f - k)),
            D2D1::Point2F(l, ear)));
        sink->AddLine(D2D1::Point2F(l, h - br));
        sink->AddBezier(D2D1::BezierSegment(
            D2D1::Point2F(l, h - br * (1.0f - k)),
            D2D1::Point2F(l + br * (1.0f - k), h),
            D2D1::Point2F(l + br, h)));
        sink->AddLine(D2D1::Point2F(r - br, h));
        sink->AddBezier(D2D1::BezierSegment(
            D2D1::Point2F(r - br * (1.0f - k), h),
            D2D1::Point2F(r, h - br * (1.0f - k)),
            D2D1::Point2F(r, h - br)));
        sink->AddLine(D2D1::Point2F(r, ear));
        sink->AddBezier(D2D1::BezierSegment(
            D2D1::Point2F(r, ear * (1.0f - k)),
            D2D1::Point2F(r + ear * (1.0f - k), 0.0f),
            D2D1::Point2F(r + ear, 0.0f)));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        return path;
    }

    void SyncWindowViewport(ShapeMetrics const& m, bool force = false) {
        if (!m_hwnd || m_winW <= 0 || m_winH <= 0) return;
        // Resize HWND tightly to the active shape bounds (ZERO SetWindowRgn!) so:
        // 1) DWM HostBackdropBrush stays 100% hardware-accelerated without GDI region conflicts,
        // 2) Clicks outside the active pill/notch natively pass through to windows underneath.
        float earPad = m.isNotch ? m.ear : 0.0f;
        int vl = std::max(0, static_cast<int>(std::floor(m.left - earPad - 1.0f)));
        int vt = std::max(0, static_cast<int>(std::floor(m.top)));
        int vr = std::min(m_winW, static_cast<int>(std::ceil(m.left + m.width + earPad + 1.0f)));
        int vb = std::min(m_winH, static_cast<int>(std::ceil(m.top + m.height + 1.0f)));
        if (vr <= vl) vr = vl + 1;
        if (vb <= vt) vb = vt + 1;

        if (!force && vl == m_lastViewport.left && vt == m_lastViewport.top &&
            vr == m_lastViewport.right && vb == m_lastViewport.bottom) {
            return;
        }
        m_lastViewport = RECT{vl, vt, vr, vb};
        m_viewLeft = vl;
        m_viewTop = vt;

        if (m_rootVisual) {
            m_rootVisual.Offset({-static_cast<float>(vl), -static_cast<float>(vt), 0.0f});
        }
        SetWindowPos(m_hwnd, HWND_TOPMOST,
                     m_winX + vl, m_winY + vt, vr - vl, vb - vt,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOCOPYBITS);
    }

    class NotchDropTarget final : public IDropTarget {
    public:
        explicit NotchDropTarget(NotchOverlay* owner) : m_owner(owner) {}
        void Detach() { m_owner = nullptr; }

        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IDropTarget)) {
                *ppv = static_cast<IDropTarget*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_refCount));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG ref = static_cast<ULONG>(InterlockedDecrement(&m_refCount));
            if (ref == 0) delete this;
            return ref;
        }

        HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* pDataObj, DWORD /*grfKeyState*/,
                                            POINTL /*pt*/, DWORD* pdwEffect) override {
            bool isSelfDrag = (m_owner && m_owner->m_draggingOutFile);
            m_accepts = !isSelfDrag && HasFileDrop(pDataObj);
            if (pdwEffect) *pdwEffect = m_accepts ? DROPEFFECT_COPY : DROPEFFECT_NONE;
            if (m_accepts && m_owner) {
                m_owner->OnFileDragEnter();
            }
            return S_OK;
        }

        HRESULT STDMETHODCALLTYPE DragOver(DWORD /*grfKeyState*/, POINTL /*pt*/,
                                           DWORD* pdwEffect) override {
            if (pdwEffect) *pdwEffect = m_accepts ? DROPEFFECT_COPY : DROPEFFECT_NONE;
            return S_OK;
        }

        HRESULT STDMETHODCALLTYPE DragLeave() override {
            m_accepts = false;
            if (m_owner) {
                m_owner->OnFileDragLeave();
            }
            return S_OK;
        }

        HRESULT STDMETHODCALLTYPE Drop(IDataObject* pDataObj, DWORD /*grfKeyState*/,
                                       POINTL /*pt*/, DWORD* pdwEffect) override {
            m_accepts = false;
            std::vector<std::wstring> paths;
            if (pDataObj) {
                FORMATETC fmt{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
                STGMEDIUM stg{};
                if (SUCCEEDED(pDataObj->GetData(&fmt, &stg)) && stg.tymed == TYMED_HGLOBAL && stg.hGlobal) {
                    HDROP hDrop = reinterpret_cast<HDROP>(GlobalLock(stg.hGlobal));
                    if (hDrop) {
                        UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
                        for (UINT i = 0; i < count && i < 16; ++i) {
                            wchar_t buf[MAX_PATH]{};
                            if (DragQueryFileW(hDrop, i, buf, ARRAYSIZE(buf)) > 0) {
                                paths.emplace_back(buf);
                            }
                        }
                        GlobalUnlock(stg.hGlobal);
                    }
                    ReleaseStgMedium(&stg);
                }
            }
            if (pdwEffect) *pdwEffect = paths.empty() ? DROPEFFECT_NONE : DROPEFFECT_COPY;
            if (m_owner) {
                m_owner->OnFileDrop(paths);
            }
            return S_OK;
        }

    private:
        static bool HasFileDrop(IDataObject* pDataObj) {
            if (!pDataObj) return false;
            FORMATETC fmt{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
            return SUCCEEDED(pDataObj->QueryGetData(&fmt));
        }

        LONG m_refCount = 1;
        NotchOverlay* m_owner = nullptr;
        bool m_accepts = false;
    };

    class NotchDropSource final : public IDropSource {
    public:
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IDropSource)) {
                *ppv = static_cast<IDropSource*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_refCount));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG ref = static_cast<ULONG>(InterlockedDecrement(&m_refCount));
            if (ref == 0) delete this;
            return ref;
        }
        HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL fEscapePressed, DWORD grfKeyState) override {
            if (fEscapePressed || g_stopRequested.load()) return DRAGDROP_S_CANCEL;
            if (!(grfKeyState & MK_LBUTTON)) return DRAGDROP_S_DROP;
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD /*dwEffect*/) override {
            return DRAGDROP_S_USEDEFAULTCURSORS;
        }

    private:
        LONG m_refCount = 1;
    };

    void StartFileDragOut(std::wstring const& path) {
        if (path.empty()) return;
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) || !pidl) {
            ShowToast(L"File not found on disk");
            return;
        }

        winrt::com_ptr<IShellFolder> parentFolder;
        PCUITEMID_CHILD childPidl = nullptr;
        winrt::com_ptr<IDataObject> dataObj;
        if (SUCCEEDED(SHBindToParent(pidl, __uuidof(IShellFolder), parentFolder.put_void(), &childPidl)) &&
            parentFolder && childPidl) {
            parentFolder->GetUIObjectOf(
                m_hwnd, 1, &childPidl, __uuidof(IDataObject), nullptr, dataObj.put_void());
        }
        CoTaskMemFree(pidl);

        if (!dataObj) return;

        if (GetCapture() == m_hwnd) {
            ReleaseCapture();
        }

        auto* dropSource = new NotchDropSource();
        m_draggingOutFile = true;
        DWORD dwEffect = DROPEFFECT_NONE;
        DoDragDrop(dataObj.get(), dropSource, DROPEFFECT_COPY | DROPEFFECT_LINK, &dwEffect);
        m_draggingOutFile = false;
        dropSource->Release();

        if (dwEffect != DROPEFFECT_NONE) {
            ShowToast(L"Dropped file!");
        }

        // Collapse gracefully if cursor ended up outside the notch after drag-out
        if (!m_pinned) {
            POINT pt{};
            if (GetCursorPos(&pt)) {
                ScreenToClient(m_hwnd, &pt);
                if (!PointInShape(pt.x, pt.y)) {
                    m_trackingMouse = false;
                    SetTimer(m_hwnd, kTimerCollapseDelay, 320, nullptr);
                }
            }
        }
    }

    void OnFileDragEnter() {
        m_dragHoverFiles = true;
        KillTimer(m_hwnd, kTimerCollapseDelay);
        SetTargetExpanded(true);
        SwitchTab(ActiveTab::Shelf);
        RenderFrame();
    }

    void OnFileDragLeave() {
        m_dragHoverFiles = false;
        if (!m_pinned) {
            SetTimer(m_hwnd, kTimerCollapseDelay, 320, nullptr);
        }
        RenderFrame();
    }

    void OnFileDrop(std::vector<std::wstring> const& paths) {
        m_dragHoverFiles = false;
        for (auto const& p : paths) {
            AddShelfFilePath(p);
        }
        if (!paths.empty()) {
            m_pinned = true;
            SetTargetExpanded(true);
            SwitchTab(ActiveTab::Shelf);
            ShowToast(L"Saved " + std::to_wstring(paths.size()) +
                      (paths.size() == 1 ? L" file to Shelf!" : L" files to Shelf!"));
        } else {
            RenderFrame();
        }
    }

    void ApplyGeometricClip(ShapeMetrics const& m, ID2D1PathGeometry* notchPath) {
        SyncWindowViewport(m, false);
        if (!m_clip) return;
        if (m.isNotch && notchPath) {
            winrt::com_ptr<ID2D1Geometry> geom;
            geom.copy_from(notchPath);
            auto source = winrt::make<D2DGeometrySource>(std::move(geom));
            winrt::Windows::UI::Composition::CompositionPath compPath(source);
            m_pathGeom.Path(compPath);
            m_clip.Geometry(m_pathGeom);
        } else {
            m_roundedGeom.Offset({m.left, m.top});
            m_roundedGeom.Size({m.width, m.height});
            m_roundedGeom.CornerRadius({m.radius, m.radius});
            m_clip.Geometry(m_roundedGeom);
        }
    }

    void UpdateArtBitmapIfNeeded(ID2D1DeviceContext* dc) {
        if (m_decodedArtVersion == m_uiMedia.artVersion) return;
        m_decodedArtVersion = m_uiMedia.artVersion;
        m_artBitmap = nullptr;

        if (m_uiMedia.artBytes.empty() || !m_wicFactory) return;

        winrt::com_ptr<IWICStream> stream;
        if (FAILED(m_wicFactory->CreateStream(stream.put()))) return;
        if (FAILED(stream->InitializeFromMemory(
                const_cast<BYTE*>(m_uiMedia.artBytes.data()),
                static_cast<DWORD>(m_uiMedia.artBytes.size())))) {
            return;
        }
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        if (FAILED(m_wicFactory->CreateDecoderFromStream(
                stream.get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.put()))) {
            return;
        }
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        if (FAILED(decoder->GetFrame(0, frame.put()))) return;

        winrt::com_ptr<IWICFormatConverter> converter;
        if (FAILED(m_wicFactory->CreateFormatConverter(converter.put()))) return;
        if (FAILED(converter->Initialize(
                frame.get(), GUID_WICPixelFormat32bppPBGRA,
                WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeMedianCut))) {
            return;
        }
        dc->CreateBitmapFromWicBitmap(converter.get(), nullptr, m_artBitmap.put());
    }

    static D2D1_COLOR_F WithAlpha(D2D1_COLOR_F c, float mult) {
        c.a *= std::clamp(mult, 0.0f, 1.0f);
        return c;
    }

    void DrawRoundedBox(ID2D1DeviceContext* dc,
                        D2D1_RECT_F const& r,
                        float radius,
                        D2D1_COLOR_F fill,
                        D2D1_COLOR_F border,
                        float borderWidth = 1.0f) {
        D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(r, radius, radius);
        if (fill.a > 0.002f) {
            winrt::com_ptr<ID2D1SolidColorBrush> b;
            dc->CreateSolidColorBrush(fill, b.put());
            if (b) dc->FillRoundedRectangle(rr, b.get());
        }
        if (border.a > 0.002f && borderWidth > 0.0f) {
            if (m_activeTheme == AcrylicThemeId::Liquid) {
                // Optical Liquid Glass diagonal refractive rim (#FFFFFF top-left & bottom-right catch-lights)
                D2D1_GRADIENT_STOP rimStops[3] = {
                    {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, std::min(0.82f, border.a * 1.95f))},
                    {0.55f, D2D1::ColorF(border.r, border.g, border.b, border.a * 0.36f)},
                    {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, std::min(0.68f, border.a * 1.45f))},
                };
                winrt::com_ptr<ID2D1GradientStopCollection> sc;
                dc->CreateGradientStopCollection(rimStops, 3, sc.put());
                winrt::com_ptr<ID2D1LinearGradientBrush> gb;
                if (sc) {
                    dc->CreateLinearGradientBrush(
                        D2D1::LinearGradientBrushProperties(
                            D2D1::Point2F(r.left, r.top),
                            D2D1::Point2F(r.right, r.bottom)),
                        sc.get(), gb.put());
                }
                if (gb) dc->DrawRoundedRectangle(rr, gb.get(), borderWidth * m_scale);
            } else {
                winrt::com_ptr<ID2D1SolidColorBrush> b;
                dc->CreateSolidColorBrush(border, b.put());
                if (b) dc->DrawRoundedRectangle(rr, b.get(), borderWidth * m_scale);
            }
        }
    }

    void DrawLabel(ID2D1DeviceContext* dc,
                   std::wstring const& text,
                   IDWriteTextFormat* fmt,
                   D2D1_RECT_F const& rect,
                   D2D1_COLOR_F color,
                   DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
        if (!fmt || text.empty() || color.a <= 0.004f) return;
        winrt::com_ptr<ID2D1SolidColorBrush> b;
        dc->CreateSolidColorBrush(color, b.put());
        if (!b) return;
        fmt->SetTextAlignment(align);
        dc->DrawTextW(text.c_str(), static_cast<UINT32>(text.size()), fmt, rect, b.get());
    }

    void AddHit(int id, D2D1_RECT_F const& r, std::wstring payload = L"", int a = 0, int b = 0, int c = 0) {
        m_hits.push_back(HitRegion{id, r, std::move(payload), a, b, c});
    }

    void SyncUiDataFromGlobals() {
        std::lock_guard<std::mutex> lock(g_dataMutex);
        m_uiMedia = g_mediaData;
        m_uiAudio = g_audioData;
        m_uiCalendar = g_calendarData;
        m_uiSystem = g_systemData;
    }

    void UpdateEqualizerTimer() {
        bool wantEq = !m_hiddenForFullscreen && m_uiMedia.isPlaying && (m_widthPos < 0.35f);
        if (wantEq != m_eqTimerRunning && m_hwnd) {
            m_eqTimerRunning = wantEq;
            if (wantEq) {
                SetTimer(m_hwnd, kTimerEqualizer, 65, nullptr);  // ~15fps low-CPU equalizer
            } else {
                KillTimer(m_hwnd, kTimerEqualizer);
            }
        }
    }

    void HandleDeviceLost() {
        m_artBitmap = nullptr;
        m_decodedArtVersion = 0;
        m_surfaceBrush = nullptr;
        m_drawingSurface = nullptr;
        m_surfaceW = m_surfaceH = 0;
        m_compGraphics = nullptr;
        m_blurBrush = nullptr;
        m_backdropBrush = nullptr;
        m_overlayVisual = nullptr;
        m_backdropVisual = nullptr;
        m_roundedGeom = nullptr;
        m_pathGeom = nullptr;
        m_clip = nullptr;
        m_rootVisual = nullptr;
        m_target = nullptr;
        m_compositor = nullptr;
        m_d2dDevice = nullptr;
        m_d3dDevice = nullptr;

        if (InitD3DAndD2D() && InitComposition()) {
            m_winW = m_winH = 0;
            UpdateWindowGeometry(true);
        }
    }

    void RenderFrame() {
        if (!m_drawingSurface || !m_d2dFactory) return;

        ThemePalette pal = GetThemePalette(m_activeTheme, m_settings.tintOpacity);
        ShapeMetrics m = ComputeCurrentMetrics();

        winrt::com_ptr<ID2D1PathGeometry> notchClipPath;
        winrt::com_ptr<ID2D1PathGeometry> notchStrokePath;
        if (m.isNotch) {
            notchClipPath = BuildNotchPathGeometry(m, 0.0f);
            notchStrokePath = BuildNotchPathGeometry(m, 0.6f * m_scale);
        }

        ApplyGeometricClip(m, notchClipPath.get());

        auto interop = m_drawingSurface.as<ICompositionDrawingSurfaceInterop>();
        winrt::com_ptr<ID2D1DeviceContext> dc;
        POINT offset{};
        HRESULT hrBegin = interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset);
        if (hrBegin == DXGI_ERROR_DEVICE_REMOVED || hrBegin == DXGI_ERROR_DEVICE_RESET ||
            hrBegin == D2DERR_RECREATE_TARGET) {
            HandleDeviceLost();
            return;
        }
        if (FAILED(hrBegin) || !dc) {
            return;
        }

        UpdateArtBitmapIfNeeded(dc.get());

        dc->SetDpi(96.0f, 96.0f);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(offset.x), static_cast<float>(offset.y)));
        dc->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        dc->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

        // Base glass tint + curved optical top sheen + diagonal refractive rim
        D2D1_GRADIENT_STOP stops[2] = {
            {0.0f, pal.glassTop},
            {1.0f, pal.glassBottom},
        };
        winrt::com_ptr<ID2D1GradientStopCollection> stopCollection;
        dc->CreateGradientStopCollection(stops, 2, stopCollection.put());

        winrt::com_ptr<ID2D1LinearGradientBrush> fillBrush;
        if (stopCollection) {
            dc->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0.0f, m.top),
                    D2D1::Point2F(0.0f, m.top + m.height)),
                stopCollection.get(), fillBrush.put());
        }

        // Top curved lens specular highlight fade (signature Liquid Glass optical depth)
        D2D1_GRADIENT_STOP sheenStops[2] = {
            {0.0f, pal.sheenTop},
            {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
        };
        winrt::com_ptr<ID2D1GradientStopCollection> sheenCollection;
        dc->CreateGradientStopCollection(sheenStops, 2, sheenCollection.put());
        winrt::com_ptr<ID2D1LinearGradientBrush> sheenBrush;
        if (sheenCollection) {
            dc->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(0.0f, m.top),
                    D2D1::Point2F(0.0f, m.top + m.height * 0.42f)),
                sheenCollection.get(), sheenBrush.put());
        }

        // 3-stop diagonal refractive crystal rim brush (top-left & bottom-right catch-lights)
        D2D1_GRADIENT_STOP borderStops[3] = {
            {0.0f, pal.border},
            {0.52f, pal.borderMid},
            {1.0f, pal.borderEnd},
        };
        winrt::com_ptr<ID2D1GradientStopCollection> borderCollection;
        dc->CreateGradientStopCollection(borderStops, 3, borderCollection.put());
        winrt::com_ptr<ID2D1LinearGradientBrush> borderBrush;
        if (borderCollection) {
            dc->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(
                    D2D1::Point2F(m.left, m.top),
                    D2D1::Point2F(m.left + m.width, m.top + m.height)),
                borderCollection.get(), borderBrush.put());
        }

        float rimW = (pal.isLiquid ? 1.15f : 1.0f) * m_scale;
        if (m.isNotch && notchClipPath) {
            if (fillBrush) dc->FillGeometry(notchClipPath.get(), fillBrush.get());
            if (sheenBrush) dc->FillGeometry(notchClipPath.get(), sheenBrush.get());
            if (borderBrush && notchStrokePath) {
                dc->DrawGeometry(notchStrokePath.get(), borderBrush.get(), rimW);
            }
        } else {
            D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(
                D2D1::RectF(m.left, m.top, m.left + m.width, m.top + m.height),
                m.radius, m.radius);
            if (fillBrush) dc->FillRoundedRectangle(rr, fillBrush.get());
            if (sheenBrush) dc->FillRoundedRectangle(rr, sheenBrush.get());

            float inset = 0.6f * m_scale;
            D2D1_ROUNDED_RECT rrBorder = D2D1::RoundedRect(
                D2D1::RectF(m.left + inset, m.top + inset,
                            m.left + m.width - inset, m.top + m.height - inset),
                std::max(1.0f, m.radius - inset),
                std::max(1.0f, m.radius - inset));
            if (borderBrush) dc->DrawRoundedRectangle(rrBorder, borderBrush.get(), rimW);
        }

        m_hits.clear();
        float t = std::clamp(std::min(m_widthPos, m_heightPos), 0.0f, 1.0f);
        float compactAlpha = std::clamp(1.0f - t * 2.5f, 0.0f, 1.0f);
        float expandedAlpha = std::clamp((t - 0.36f) / 0.64f, 0.0f, 1.0f);

        if (compactAlpha > 0.02f) {
            DrawCompactView(dc.get(), m, pal, compactAlpha);
        }
        if (expandedAlpha > 0.02f) {
            DrawExpandedView(dc.get(), m, pal, expandedAlpha);
        }

        interop->EndDraw();
    }

    void DrawCompactView(ID2D1DeviceContext* dc, ShapeMetrics const& m, ThemePalette const& pal, float alpha) {
        float cy = m.top + m.height * 0.5f;
        ULONGLONG now = GetTickCount64();
        bool showVolHud = (now < m_volHudUntilMs);

        if (showVolHud) {
            // Inline volume HUD while scrolling mouse wheel on compact pill
            wchar_t vBuf[32];
            int pct = static_cast<int>(std::round(m_uiAudio.outputVolume * 100.0f));
            swprintf_s(vBuf, L"%ls %d%%", m_uiAudio.outputMuted ? L"Muted" : L"Vol", pct);
            DrawLabel(dc, vBuf, m_fmtSmallBold.get(),
                      D2D1::RectF(m.left + 14.0f * m_scale, m.top, m.left + 84.0f * m_scale, m.top + m.height),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            float barL = m.left + 88.0f * m_scale;
            float barR = m.left + m.width - 16.0f * m_scale;
            float barH = 5.0f * m_scale;
            if (barR > barL + 20.0f * m_scale) {
                D2D1_RECT_F tr = D2D1::RectF(barL, cy - barH * 0.5f, barR, cy + barH * 0.5f);
                DrawRoundedBox(dc, tr, barH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
                float fillW = std::max(barH, (barR - barL) * std::clamp(m_uiAudio.outputVolume, 0.0f, 1.0f));
                D2D1_RECT_F fr = D2D1::RectF(barL, cy - barH * 0.5f, barL + fillW, cy + barH * 0.5f);
                D2D1_COLOR_F fc = m_uiAudio.outputMuted ? pal.danger : pal.accent;
                DrawRoundedBox(dc, fr, barH * 0.5f, WithAlpha(fc, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
            }
            return;
        }

        // Right-aligned live clock
        D2D1_RECT_F clockRect = D2D1::RectF(
            m.left + m.width - 54.0f * m_scale, m.top,
            m.left + m.width - 14.0f * m_scale, m.top + m.height);
        DrawLabel(dc, m_cachedTime, m_fmtCompact.get(), clockRect,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

        float contentRight = m.left + m.width - 58.0f * m_scale;

        if (m_uiMedia.isPlaying && !m_uiMedia.title.empty()) {
            // Left: mini rounded Album Art or music dot
            float artSize = std::min(m.height - 10.0f * m_scale, 22.0f * m_scale);
            float artX = m.left + 12.0f * m_scale;
            D2D1_RECT_F artR = D2D1::RectF(artX, cy - artSize * 0.5f, artX + artSize, cy + artSize * 0.5f);

            if (m_artBitmap) {
                winrt::com_ptr<ID2D1RoundedRectangleGeometry> clipG;
                m_d2dFactory->CreateRoundedRectangleGeometry(
                    D2D1::RoundedRect(artR, 5.0f * m_scale, 5.0f * m_scale), clipG.put());
                if (clipG) {
                    dc->PushLayer(D2D1::LayerParameters(artR, clipG.get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                        D2D1::IdentityMatrix(), alpha), nullptr);
                    dc->DrawBitmap(m_artBitmap.get(), artR, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    dc->PopLayer();
                }
            } else {
                DrawRoundedBox(dc, artR, 5.0f * m_scale, WithAlpha(pal.accentSoft, alpha),
                               WithAlpha(pal.accent, 0.5f * alpha), 1.0f);
            }

            // 4-bar live equalizer right before clock
            float eqW = 16.0f * m_scale;
            float eqX = contentRight - eqW - 4.0f * m_scale;
            winrt::com_ptr<ID2D1SolidColorBrush> eqBrush;
            dc->CreateSolidColorBrush(WithAlpha(pal.accent, alpha), eqBrush.put());
            if (eqBrush) {
                float phase = static_cast<float>(now % 100000ULL) * 0.008f;
                for (int i = 0; i < 4; ++i) {
                    float wave = 0.35f + 0.65f * std::fabs(std::sin(phase + i * 1.15f));
                    float bh = std::max(3.5f * m_scale, wave * 13.0f * m_scale);
                    float bx = eqX + i * 4.0f * m_scale;
                    D2D1_ROUNDED_RECT bar = D2D1::RoundedRect(
                        D2D1::RectF(bx, cy - bh * 0.5f, bx + 2.4f * m_scale, cy + bh * 0.5f),
                        1.2f * m_scale, 1.2f * m_scale);
                    dc->FillRoundedRectangle(bar, eqBrush.get());
                }
            }

            // Track title
            D2D1_RECT_F titleRect = D2D1::RectF(
                artR.right + 8.0f * m_scale, m.top,
                eqX - 6.0f * m_scale, m.top + m.height);
            DrawLabel(dc, m_uiMedia.title, m_fmtSmall.get(), titleRect,
                      WithAlpha(pal.textPrimary, 0.92f * alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            return;
        }

        // Status dot (red if deafened/muted, amber if meeting soon, accent if normal)
        D2D1_COLOR_F dotColor = pal.accent;
        std::wstring statusLabel = m.isNotch ? L"Notch" : L"Capsule";
        if (m_uiAudio.deafened) {
            dotColor = pal.danger;
            statusLabel = L"Deafened";
        } else if (m_uiAudio.inputMuted) {
            dotColor = pal.danger;
            statusLabel = L"Mic Muted";
        } else if (m_uiCalendar.upcomingIndex >= 0 &&
                   m_uiCalendar.upcomingIndex < static_cast<int>(m_uiCalendar.events.size())) {
            auto const& ev = m_uiCalendar.events[static_cast<size_t>(m_uiCalendar.upcomingIndex)];
            dotColor = D2D1::ColorF(1.0f, 0.72f, 0.24f, 1.0f);
            statusLabel = (m_uiCalendar.upcomingInMinutes <= 0)
                ? (L"Now: " + ev.title)
                : (std::to_wstring(m_uiCalendar.upcomingInMinutes) + L"m: " + ev.title);
        }

        winrt::com_ptr<ID2D1SolidColorBrush> dotBrush;
        dc->CreateSolidColorBrush(WithAlpha(dotColor, alpha), dotBrush.put());
        if (dotBrush) {
            dc->FillEllipse(D2D1::Ellipse(
                D2D1::Point2F(m.left + 18.0f * m_scale, cy), 3.6f * m_scale, 3.6f * m_scale),
                dotBrush.get());
        }

        DrawLabel(dc, statusLabel, m_fmtSmall.get(),
                  D2D1::RectF(m.left + 29.0f * m_scale, m.top, contentRight, m.top + m.height),
                  WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
    }

    void DrawExpandedView(ID2D1DeviceContext* dc, ShapeMetrics const& m, ThemePalette const& pal, float alpha) {
        float padX = 14.0f * m_scale;
        float padTop = 11.0f * m_scale;
        float headerH = 25.0f * m_scale;
        float gap = 3.5f * m_scale;
        float centerGap = 8.0f * m_scale;
        float availW = std::max(100.0f * m_scale, m.width - padX * 2.0f);

        // 5 Responsive Tabs + Spring-Animated Sliding Active Pill Indicator
        struct TabDef { ActiveTab tab; int hitId; const wchar_t* label; const wchar_t* shortLabel; float w; };
        TabDef tabs[] = {
            {ActiveTab::Media, kHitTabMedia, L"Media", L"Media", 46.0f},
            {ActiveTab::Audio, kHitTabAudio, L"Audio", L"Audio", 44.0f},
            {ActiveTab::Shelf, kHitTabShelf, L"Shelf", L"Shelf", 44.0f},
            {ActiveTab::Calendar, kHitTabCalendar, L"Calendar", L"Cal", 58.0f},
            {ActiveTab::System, kHitTabSystem, L"System", L"Sys", 48.0f},
        };

        float pinWBase = m_pinned ? 42.0f : 32.0f;
        float deafWBase = 36.0f;
        float micWBase = 32.0f;

        float tabsWBase = 46.0f + 44.0f + 44.0f + 58.0f + 48.0f;
        float quickWBase = pinWBase + deafWBase + micWBase;
        float fixedGaps = 6.0f * gap + centerGap;
        float totalDesired = (tabsWBase + quickWBase) * m_scale + fixedGaps;

        float fitScale = 1.0f;
        bool useCompactLabels = false;
        if (availW < totalDesired) {
            float pillSpaceAvail = std::max(80.0f * m_scale, availW - fixedGaps);
            fitScale = std::clamp(pillSpaceAvail / ((tabsWBase + quickWBase) * m_scale), 0.62f, 1.0f);
            useCompactLabels = (fitScale < 0.90f);
        }

        // Precompute tab rects + target for sliding spring indicator
        D2D1_RECT_F tabRects[5]{};
        float x = m.left + padX;
        float y = m.top + padTop;
        int activeIdx = static_cast<int>(m_activeTab);
        for (int i = 0; i < 5; ++i) {
            float w = tabs[i].w * m_scale * fitScale;
            tabRects[i] = D2D1::RectF(x, y, x + w, y + headerH);
            x += w + gap;
        }

        float targetPillX = tabRects[activeIdx].left - m.left;
        float targetPillW = tabRects[activeIdx].right - tabRects[activeIdx].left;
        if (!m_tabPillInit) {
            m_tabPillX = targetPillX;
            m_tabPillW = targetPillW;
            m_tabPillInit = true;
        }
        m_tabPillTargetX = targetPillX;
        m_tabPillTargetW = targetPillW;

        // Draw background pills for inactive tabs
        for (int i = 0; i < 5; ++i) {
            bool hovered = (m_hoverHitId == tabs[i].hitId);
            DrawRoundedBox(dc, tabRects[i], headerH * 0.5f,
                           WithAlpha(hovered ? pal.pillHover : pal.pillBg, alpha),
                           WithAlpha(pal.cardBorder, 0.7f * alpha), 1.0f);
            AddHit(tabs[i].hitId, tabRects[i]);
        }

        // Draw gliding spring active tab pill indicator!
        D2D1_RECT_F activePillR = D2D1::RectF(
            m.left + m_tabPillX, y,
            m.left + m_tabPillX + m_tabPillW, y + headerH);
        DrawRoundedBox(dc, activePillR, headerH * 0.5f,
                       WithAlpha(pal.pillActive, alpha),
                       WithAlpha(pal.accent, 0.55f * alpha), 1.0f);

        // Draw tab labels crisp on top of gliding pill
        for (int i = 0; i < 5; ++i) {
            bool active = (i == activeIdx);
            DrawLabel(dc, useCompactLabels ? tabs[i].shortLabel : tabs[i].label, m_fmtSmallBold.get(),
                      tabRects[i], WithAlpha(active ? pal.textPrimary : pal.textSecondary, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Right-side Quick Pills: Pin, Deafen, Mic Mute (right-to-left)
        float rx = m.left + m.width - padX;
        auto drawQuickPill = [&](int hitId, const wchar_t* txt, float wDip, bool active, bool isDanger) {
            float w = wDip * m_scale * fitScale;
            D2D1_RECT_F r = D2D1::RectF(rx - w, y, rx, y + headerH);
            bool hovered = (m_hoverHitId == hitId);
            D2D1_COLOR_F bg = active
                ? (isDanger ? pal.dangerBg : pal.pillActive)
                : (hovered ? pal.pillHover : pal.pillBg);
            D2D1_COLOR_F bd = active
                ? (isDanger ? WithAlpha(pal.danger, 0.55f) : WithAlpha(pal.accent, 0.50f))
                : pal.cardBorder;
            D2D1_COLOR_F fg = active
                ? (isDanger ? pal.danger : pal.textPrimary)
                : pal.textSecondary;
            DrawRoundedBox(dc, r, headerH * 0.5f, WithAlpha(bg, alpha), WithAlpha(bd, alpha), 1.0f);
            DrawLabel(dc, txt, m_fmtSmallBold.get(), r, WithAlpha(fg, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(hitId, r);
            rx -= (w + gap);
        };

        drawQuickPill(kHitHeaderPin, (m_pinned && !useCompactLabels) ? L"Pinned" : L"Pin", pinWBase, m_pinned, false);
        drawQuickPill(kHitHeaderDeafen, L"Deaf", deafWBase, m_uiAudio.deafened, true);
        drawQuickPill(kHitHeaderMute, L"Mic", micWBase, m_uiAudio.inputMuted || m_uiAudio.deafened, true);

        // Body content rect with smooth directional slide + fade on tab switch
        D2D1_RECT_F body = D2D1::RectF(
            m.left + padX,
            y + headerH + 9.0f * m_scale,
            m.left + m.width - padX,
            m.top + m.height - 13.0f * m_scale);

        float tt = std::clamp(m_tabTrans, 0.0f, 1.0f);
        float ease = 1.0f - (1.0f - tt) * (1.0f - tt) * (1.0f - tt);
        float slideDx = (1.0f - ease) * 16.0f * m_scale * static_cast<float>(m_tabSlideDir);
        float contentAlpha = alpha * (0.20f + 0.80f * ease);

        D2D1_RECT_F shiftedBody = D2D1::RectF(
            body.left + slideDx, body.top, body.right + slideDx, body.bottom);

        dc->PushAxisAlignedClip(body, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        switch (m_activeTab) {
            case ActiveTab::Media:
                DrawMediaTab(dc, shiftedBody, pal, contentAlpha);
                break;
            case ActiveTab::Audio:
                DrawAudioTab(dc, shiftedBody, pal, contentAlpha);
                break;
            case ActiveTab::Shelf:
                DrawShelfTab(dc, shiftedBody, pal, contentAlpha);
                break;
            case ActiveTab::Calendar:
                DrawCalendarTab(dc, shiftedBody, pal, contentAlpha);
                break;
            case ActiveTab::System:
                DrawSystemTab(dc, shiftedBody, pal, contentAlpha);
                break;
        }
        dc->PopAxisAlignedClip();

        // Optional toast pill at bottom-center when user copies / pastes / syncs
        if (GetTickCount64() < m_toastUntilMs && !m_toastText.empty()) {
            float tw = 164.0f * m_scale;
            float th = 22.0f * m_scale;
            float cx = (body.left + body.right) * 0.5f;
            D2D1_RECT_F tr = D2D1::RectF(cx - tw * 0.5f, body.bottom - th - 4.0f * m_scale,
                                         cx + tw * 0.5f, body.bottom - 4.0f * m_scale);
            DrawRoundedBox(dc, tr, th * 0.5f,
                           WithAlpha(pal.isLight ? D2D1::ColorF(0.10f, 0.12f, 0.16f, 0.90f)
                                                 : D2D1::ColorF(0.08f, 0.12f, 0.16f, 0.92f), alpha),
                           WithAlpha(pal.accent, 0.70f * alpha), 1.0f);
            DrawLabel(dc, m_toastText, m_fmtSmallBold.get(), tr,
                      D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    void DrawMediaTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        // Glass container card
        DrawRoundedBox(dc, body, 14.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);

        float pad = 12.0f * m_scale;
        float artSz = std::min(body.bottom - body.top - pad * 2.0f, 88.0f * m_scale);
        float artY = body.top + (body.bottom - body.top - artSz) * 0.5f;
        D2D1_RECT_F artR = D2D1::RectF(body.left + pad, artY, body.left + pad + artSz, artY + artSz);

        if (m_uiMedia.hasSession && m_artBitmap) {
            winrt::com_ptr<ID2D1RoundedRectangleGeometry> clipG;
            m_d2dFactory->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect(artR, 12.0f * m_scale, 12.0f * m_scale), clipG.put());
            if (clipG) {
                dc->PushLayer(D2D1::LayerParameters(artR, clipG.get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                    D2D1::IdentityMatrix(), alpha), nullptr);
                dc->DrawBitmap(m_artBitmap.get(), artR, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                dc->PopLayer();
            }
            DrawRoundedBox(dc, artR, 12.0f * m_scale, D2D1::ColorF(0, 0, 0, 0),
                           WithAlpha(pal.border, 0.7f * alpha), 1.0f);
        } else {
            DrawRoundedBox(dc, artR, 12.0f * m_scale, WithAlpha(pal.accentSoft, alpha),
                           WithAlpha(pal.accent, 0.35f * alpha), 1.0f);
            DrawLabel(dc, L"♪", m_fmtTitle.get(), artR,
                      WithAlpha(pal.accent, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        float infoL = artR.right + 14.0f * m_scale;
        float infoR = body.right - pad;

        // Clock on top-right of card
        DrawLabel(dc, m_cachedTime, m_fmtSmallBold.get(),
                  D2D1::RectF(infoR - 48.0f * m_scale, body.top + 10.0f * m_scale,
                              infoR, body.top + 28.0f * m_scale),
                  WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

        std::wstring title = m_uiMedia.hasSession && !m_uiMedia.title.empty()
            ? m_uiMedia.title : L"Nothing Playing";
        std::wstring subtitle = m_uiMedia.hasSession
            ? (m_uiMedia.artist.empty() ? m_uiMedia.appName
                                        : (m_uiMedia.artist + L"  •  " + m_uiMedia.appName))
            : (std::wstring(m_cachedDate) + L"  •  Play music in Spotify / Browser");

        DrawLabel(dc, title, m_fmtBodyBold.get(),
                  D2D1::RectF(infoL, body.top + 10.0f * m_scale,
                              infoR - 50.0f * m_scale, body.top + 32.0f * m_scale),
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

        DrawLabel(dc, subtitle, m_fmtSmall.get(),
                  D2D1::RectF(infoL, body.top + 31.0f * m_scale,
                              infoR, body.top + 49.0f * m_scale),
                  WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

        // Progress bar
        double pos = m_uiMedia.positionSec;
        if (m_uiMedia.isPlaying && m_uiMedia.positionTickMs > 0) {
            pos += static_cast<double>(GetTickCount64() - m_uiMedia.positionTickMs) / 1000.0;
        }
        double dur = m_uiMedia.durationSec;
        if (dur > 0.0 && pos > dur) pos = dur;
        float ratio = (dur > 1.0) ? static_cast<float>(std::clamp(pos / dur, 0.0, 1.0)) : 0.0f;

        float barY = body.top + 60.0f * m_scale;
        float barH = 5.0f * m_scale;
        D2D1_RECT_F trackR = D2D1::RectF(infoL, barY, infoR, barY + barH);
        m_mediaSeekRect = trackR;
        if (dur > 1.0) {
            AddHit(kHitMediaSeek, D2D1::RectF(infoL, barY - 7.0f * m_scale, infoR, barY + barH + 7.0f * m_scale));
        }
        DrawRoundedBox(dc, trackR, barH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        if (ratio > 0.005f) {
            float fw = std::max(barH, (infoR - infoL) * ratio);
            DrawRoundedBox(dc, D2D1::RectF(infoL, barY, infoL + fw, barY + barH),
                           barH * 0.5f, WithAlpha(pal.accent, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        }

        // Format mm:ss timestamps safely (clamped against live-stream INT64_MAX durations)
        auto fmtSec = [](double sec) -> std::wstring {
            int s = static_cast<int>(std::clamp(sec, 0.0, 359999.0));
            wchar_t b[16];
            swprintf_s(b, L"%d:%02d", s / 60, s % 60);
            return b;
        };
        if (dur > 1.0) {
            DrawLabel(dc, fmtSec(pos), m_fmtSmall.get(),
                      D2D1::RectF(infoL, barY + 6.0f * m_scale, infoL + 48.0f * m_scale, barY + 22.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            DrawLabel(dc, fmtSec(dur), m_fmtSmall.get(),
                      D2D1::RectF(infoR - 48.0f * m_scale, barY + 6.0f * m_scale, infoR, barY + 22.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
        }

        // Sleek Minimal Vector Transport Controls (Prev / Play-Pause / Next)
        float playD = 32.0f * m_scale;
        float sideD = 28.0f * m_scale;
        float btnCy = body.bottom - pad - playD * 0.5f + 2.0f * m_scale;
        float center = (infoL + infoR) * 0.5f;
        float gap = 14.0f * m_scale;

        D2D1_RECT_F playR = D2D1::RectF(center - playD * 0.5f, btnCy - playD * 0.5f,
                                        center + playD * 0.5f, btnCy + playD * 0.5f);
        D2D1_RECT_F prevR = D2D1::RectF(playR.left - gap - sideD, btnCy - sideD * 0.5f,
                                        playR.left - gap, btnCy + sideD * 0.5f);
        D2D1_RECT_F nextR = D2D1::RectF(playR.right + gap, btnCy - sideD * 0.5f,
                                        playR.right + gap + sideD, btnCy + sideD * 0.5f);

        winrt::com_ptr<ID2D1StrokeStyle> roundStroke;
        if (m_d2dFactory) {
            D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
                D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                D2D1_LINE_JOIN_ROUND, 2.0f);
            m_d2dFactory->CreateStrokeStyle(ssp, nullptr, 0, roundStroke.put());
        }

        auto drawFilledTri = [&](D2D1_POINT_2F p0, D2D1_POINT_2F p1, D2D1_POINT_2F p2,
                                 ID2D1Brush* br, float roundW) {
            winrt::com_ptr<ID2D1PathGeometry> tri;
            if (FAILED(m_d2dFactory->CreatePathGeometry(tri.put()))) return;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(tri->Open(sink.put()))) {
                sink->BeginFigure(p0, D2D1_FIGURE_BEGIN_FILLED);
                sink->AddLine(p1);
                sink->AddLine(p2);
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                dc->FillGeometry(tri.get(), br);
                if (roundStroke && roundW > 0.0f) {
                    dc->DrawGeometry(tri.get(), br, roundW, roundStroke.get());
                }
            }
        };

        auto drawTransportBtn = [&](int id, D2D1_RECT_F const& r, bool primary) {
            bool hov = (m_hoverHitId == id);
            float rad = (r.bottom - r.top) * 0.5f;
            if (primary) {
                D2D1_COLOR_F bg = hov
                    ? WithAlpha(pal.accent, 0.36f)
                    : (pal.isLiquid ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f) : pal.pillActive);
                D2D1_COLOR_F bd = pal.isLiquid
                    ? D2D1::ColorF(1.0f, 1.0f, 1.0f, hov ? 0.44f : 0.28f)
                    : WithAlpha(pal.accent, hov ? 0.70f : 0.45f);
                DrawRoundedBox(dc, r, rad, WithAlpha(bg, alpha), WithAlpha(bd, alpha), 1.0f);
            } else if (hov) {
                // Ghost minimal circle on hover only — ultra clean at rest
                DrawRoundedBox(dc, r, rad, WithAlpha(pal.pillHover, alpha),
                               WithAlpha(pal.cardBorder, 0.7f * alpha), 1.0f);
            }

            winrt::com_ptr<ID2D1SolidColorBrush> iconBr;
            D2D1_COLOR_F iconCol = (primary || hov) ? pal.textPrimary : pal.textSecondary;
            dc->CreateSolidColorBrush(WithAlpha(iconCol, alpha), iconBr.put());
            if (iconBr) {
                float cx = (r.left + r.right) * 0.5f;
                float cy = (r.top + r.bottom) * 0.5f;
                float s = m_scale;
                if (id == kHitMediaPlayPause) {
                    if (m_uiMedia.isPlaying) {
                        // Crisp double rounded capsule Pause bars
                        float bw = 2.8f * s;
                        float bh = 10.8f * s;
                        float bgap = 3.6f * s;
                        dc->FillRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(cx - bgap * 0.5f - bw, cy - bh * 0.5f,
                                                          cx - bgap * 0.5f, cy + bh * 0.5f),
                                              bw * 0.5f, bw * 0.5f),
                            iconBr.get());
                        dc->FillRoundedRectangle(
                            D2D1::RoundedRect(D2D1::RectF(cx + bgap * 0.5f, cy - bh * 0.5f,
                                                          cx + bgap * 0.5f + bw, cy + bh * 0.5f),
                                              bw * 0.5f, bw * 0.5f),
                            iconBr.get());
                    } else {
                        // Optically centered sleek rounded-join Play triangle
                        float ox = cx + 1.1f * s;
                        drawFilledTri(
                            D2D1::Point2F(ox - 4.0f * s, cy - 5.2f * s),
                            D2D1::Point2F(ox - 4.0f * s, cy + 5.2f * s),
                            D2D1::Point2F(ox + 5.0f * s, cy),
                            iconBr.get(), 1.5f * s);
                    }
                } else if (id == kHitMediaPrev) {
                    // Minimal skip-back: crisp rounded bar + sleek triangle
                    float bw = 1.9f * s, bh = 9.4f * s;
                    dc->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(cx - 5.0f * s, cy - bh * 0.5f,
                                                      cx - 5.0f * s + bw, cy + bh * 0.5f),
                                          bw * 0.5f, bw * 0.5f),
                        iconBr.get());
                    drawFilledTri(
                        D2D1::Point2F(cx + 4.4f * s, cy - 4.4f * s),
                        D2D1::Point2F(cx + 4.4f * s, cy + 4.4f * s),
                        D2D1::Point2F(cx - 2.2f * s, cy),
                        iconBr.get(), 1.2f * s);
                } else if (id == kHitMediaNext) {
                    // Minimal skip-forward: sleek triangle + crisp rounded bar
                    float bw = 1.9f * s, bh = 9.4f * s;
                    drawFilledTri(
                        D2D1::Point2F(cx - 4.4f * s, cy - 4.4f * s),
                        D2D1::Point2F(cx - 4.4f * s, cy + 4.4f * s),
                        D2D1::Point2F(cx + 2.2f * s, cy),
                        iconBr.get(), 1.2f * s);
                    dc->FillRoundedRectangle(
                        D2D1::RoundedRect(D2D1::RectF(cx + 5.0f * s - bw, cy - bh * 0.5f,
                                                      cx + 5.0f * s, cy + bh * 0.5f),
                                          bw * 0.5f, bw * 0.5f),
                        iconBr.get());
                }
            }
            AddHit(id, r);
        };

        drawTransportBtn(kHitMediaPrev, prevR, false);
        drawTransportBtn(kHitMediaPlayPause, playR, true);
        drawTransportBtn(kHitMediaNext, nextR, false);
    }

    void DrawAudioTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        float gap = 7.0f * m_scale;
        float bottomBtnH = 28.0f * m_scale;
        float cardsH = (body.bottom - body.top) - bottomBtnH - gap * 2.0f;
        float cardH = cardsH * 0.5f;

        auto drawDeviceCard = [&](float topY, const wchar_t* roleLabel, std::wstring const& devName,
                                  float vol, bool muted, int switchHitId, int sliderHitId,
                                  size_t devCount, D2D1_RECT_F& outSliderRect) {
            D2D1_RECT_F card = D2D1::RectF(body.left, topY, body.right, topY + cardH);
            DrawRoundedBox(dc, card, 12.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);

            float px = 11.0f * m_scale;
            float topRowY = card.top + 4.5f * m_scale;
            float topRowH = 17.5f * m_scale;

            // Switch device button on right (cleanly above slider row — zero overlap)
            float swW = (devCount > 1 ? 68.0f : 52.0f) * m_scale;
            D2D1_RECT_F swR = D2D1::RectF(card.right - px - swW, topRowY, card.right - px, topRowY + topRowH);
            bool swHov = (m_hoverHitId == switchHitId);
            DrawRoundedBox(dc, swR, topRowH * 0.5f,
                           WithAlpha(swHov ? pal.pillHover : pal.pillBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);
            wchar_t swLbl[32];
            if (devCount > 1) swprintf_s(swLbl, L"Switch (%zu)", devCount);
            else swprintf_s(swLbl, L"Default");
            DrawLabel(dc, swLbl, m_fmtCalDay.get(), swR,
                      WithAlpha(devCount > 1 ? pal.textPrimary : pal.textMuted, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);
            if (devCount > 1) AddHit(switchHitId, swR);

            // Role + Device friendly name
            std::wstring title = std::wstring(roleLabel) + L": " + devName;
            DrawLabel(dc, title, m_fmtSmall.get(),
                      D2D1::RectF(card.left + px, topRowY, swR.left - 8.0f * m_scale, topRowY + topRowH),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            // Draggable volume slider cleanly positioned in lower half of card
            float slY = std::max(topRowY + topRowH + 10.0f * m_scale, card.bottom - 11.5f * m_scale);
            float slH = 5.5f * m_scale;
            float pctW = 38.0f * m_scale;
            D2D1_RECT_F track = D2D1::RectF(card.left + px, slY - slH * 0.5f,
                                            card.right - px - pctW - 6.0f * m_scale, slY + slH * 0.5f);
            outSliderRect = track;
            D2D1_RECT_F hitTrack = D2D1::RectF(track.left - 4.0f * m_scale, slY - 9.0f * m_scale,
                                               track.right + 4.0f * m_scale, slY + 9.0f * m_scale);
            AddHit(sliderHitId, hitTrack);

            DrawRoundedBox(dc, track, slH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
            float clampedVol = std::clamp(vol, 0.0f, 1.0f);
            float fillW = std::max(slH, (track.right - track.left) * clampedVol);
            D2D1_COLOR_F fillColor = muted ? pal.danger : pal.accent;
            DrawRoundedBox(dc, D2D1::RectF(track.left, track.top, track.left + fillW, track.bottom),
                           slH * 0.5f, WithAlpha(fillColor, alpha), D2D1::ColorF(0, 0, 0, 0), 0);

            // Slider thumb circle
            winrt::com_ptr<ID2D1SolidColorBrush> thumbB;
            dc->CreateSolidColorBrush(WithAlpha(pal.textPrimary, alpha), thumbB.put());
            if (thumbB) {
                float tx = track.left + (track.right - track.left) * clampedVol;
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(tx, slY), 4.8f * m_scale, 4.8f * m_scale),
                                thumbB.get());
            }

            wchar_t pctBuf[16];
            if (muted) swprintf_s(pctBuf, L"MUTE");
            else swprintf_s(pctBuf, L"%d%%", static_cast<int>(std::round(clampedVol * 100.0f)));
            DrawLabel(dc, pctBuf, m_fmtCalDay.get(),
                      D2D1::RectF(track.right + 4.0f * m_scale, slY - 8.0f * m_scale,
                                  card.right - px, slY + 8.0f * m_scale),
                      WithAlpha(muted ? pal.danger : pal.textSecondary, alpha),
                      DWRITE_TEXT_ALIGNMENT_TRAILING);
        };

        drawDeviceCard(body.top, L"Output", m_uiAudio.defaultOutputName,
                       m_uiAudio.outputVolume, m_uiAudio.outputMuted,
                       kHitAudioOutSwitch, kHitAudioOutSlider,
                       m_uiAudio.outputDevices.size(), m_outSliderRect);

        drawDeviceCard(body.top + cardH + gap, L"Input", m_uiAudio.defaultInputName,
                       m_uiAudio.inputVolume, m_uiAudio.inputMuted,
                       kHitAudioInSwitch, kHitAudioInSlider,
                       m_uiAudio.inputDevices.size(), m_inSliderRect);

        // Bottom row: Mute Mic + Deafen buttons
        float btnY = body.bottom - bottomBtnH;
        float halfW = (body.right - body.left - gap) * 0.5f;
        D2D1_RECT_F muteR = D2D1::RectF(body.left, btnY, body.left + halfW, body.bottom);
        D2D1_RECT_F deafR = D2D1::RectF(muteR.right + gap, btnY, body.right, body.bottom);

        bool micMuted = m_uiAudio.inputMuted || m_uiAudio.deafened;
        bool muteHov = (m_hoverHitId == kHitAudioMuteBtn);
        DrawRoundedBox(dc, muteR, bottomBtnH * 0.5f,
                       WithAlpha(micMuted ? pal.dangerBg : (muteHov ? pal.pillHover : pal.pillBg), alpha),
                       WithAlpha(micMuted ? WithAlpha(pal.danger, 0.6f) : pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, micMuted ? L"Mic Muted (Click to Unmute)" : L"Mute Microphone",
                  m_fmtSmallBold.get(), muteR,
                  WithAlpha(micMuted ? pal.danger : pal.textPrimary, alpha),
                  DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitAudioMuteBtn, muteR);

        bool deaf = m_uiAudio.deafened;
        bool deafHov = (m_hoverHitId == kHitAudioDeafenBtn);
        DrawRoundedBox(dc, deafR, bottomBtnH * 0.5f,
                       WithAlpha(deaf ? pal.dangerBg : (deafHov ? pal.pillHover : pal.pillBg), alpha),
                       WithAlpha(deaf ? WithAlpha(pal.danger, 0.65f) : pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, deaf ? L"Deafened (Click to Restore)" : L"Deafen Audio",
                  m_fmtSmallBold.get(), deafR,
                  WithAlpha(deaf ? pal.danger : pal.textPrimary, alpha),
                  DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitAudioDeafenBtn, deafR);
    }

    static std::wstring FileBaseName(std::wstring const& path) {
        size_t pos = path.find_last_of(L"\\/");
        return (pos != std::wstring::npos && pos + 1 < path.size()) ? path.substr(pos + 1) : path;
    }

    static std::wstring FileExtBadge(std::wstring const& path) {
        std::wstring base = FileBaseName(path);
        size_t dot = base.find_last_of(L'.');
        if (dot == std::wstring::npos || dot + 1 >= base.size()) return L"FILE";
        std::wstring ext = base.substr(dot + 1);
        for (auto& ch : ext) ch = towupper(ch);
        if (ext.size() > 4) ext.resize(4);
        return ext;
    }

    void DrawShelfTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        float gap = 8.0f * m_scale;
        float leftW = (body.right - body.left - gap) * 0.50f;
        D2D1_RECT_F shelfCard = D2D1::RectF(body.left, body.top, body.left + leftW, body.bottom);
        D2D1_RECT_F clipCard = D2D1::RectF(shelfCard.right + gap, body.top, body.right, body.bottom);

        DrawRoundedBox(dc, shelfCard, 12.0f * m_scale,
                       WithAlpha(m_dragHoverFiles ? pal.accentSoft : pal.cardBg, alpha),
                       WithAlpha(m_dragHoverFiles ? pal.accent : pal.cardBorder, alpha),
                       m_dragHoverFiles ? 1.8f : 1.0f);
        DrawRoundedBox(dc, clipCard, 12.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);

        if (m_dragHoverFiles) {
            DrawLabel(dc, L"Drop files here to save", m_fmtBodyBold.get(),
                      D2D1::RectF(shelfCard.left + 8.0f * m_scale, shelfCard.top + 42.0f * m_scale,
                                  shelfCard.right - 8.0f * m_scale, shelfCard.top + 68.0f * m_scale),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawLabel(dc, L"Release to pin into File Shelf", m_fmtSmall.get(),
                      D2D1::RectF(shelfCard.left + 8.0f * m_scale, shelfCard.top + 68.0f * m_scale,
                                  shelfCard.right - 8.0f * m_scale, shelfCard.top + 88.0f * m_scale),
                      WithAlpha(pal.accent, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // --- LEFT: File Shelf (Drag in/out or + Add, click to Copy File) ---
        float pad = 8.0f * m_scale;
        float hdrY = shelfCard.top + 5.0f * m_scale;
        float hdrH = 18.0f * m_scale;
        float listY = hdrY + hdrH + 5.0f * m_scale;

        if (!m_dragHoverFiles) {
            D2D1_RECT_F clrShelfR = D2D1::RectF(shelfCard.right - pad - 34.0f * m_scale, hdrY,
                                                shelfCard.right - pad, hdrY + hdrH);
            D2D1_RECT_F addShelfR = D2D1::RectF(clrShelfR.left - 4.0f * m_scale - 38.0f * m_scale, hdrY,
                                                clrShelfR.left - 4.0f * m_scale, hdrY + hdrH);

            DrawRoundedBox(dc, addShelfR, hdrH * 0.5f,
                           WithAlpha(m_hoverHitId == kHitShelfAdd ? pal.pillHover : pal.pillActive, alpha),
                           WithAlpha(pal.accent, 0.45f * alpha), 1.0f);
            DrawLabel(dc, L"+ Add", m_fmtCalDay.get(), addShelfR,
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(kHitShelfAdd, addShelfR);

            DrawRoundedBox(dc, clrShelfR, hdrH * 0.5f,
                           WithAlpha(m_hoverHitId == kHitShelfClear ? pal.pillHover : pal.pillBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);
            DrawLabel(dc, L"Clear", m_fmtCalDay.get(), clrShelfR,
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(kHitShelfClear, clrShelfR);

            wchar_t shelfHdr[32];
            swprintf_s(shelfHdr, L"Files (%zu)", m_shelfFiles.size());
            DrawLabel(dc, shelfHdr, m_fmtSmallBold.get(),
                      D2D1::RectF(shelfCard.left + pad, hdrY, addShelfR.left - 4.0f * m_scale, hdrY + hdrH),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            if (m_shelfFiles.empty()) {
                DrawLabel(dc, L"Drag files onto notch", m_fmtSmallBold.get(),
                          D2D1::RectF(shelfCard.left + pad, listY + 18.0f * m_scale,
                                      shelfCard.right - pad, listY + 36.0f * m_scale),
                          WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                DrawLabel(dc, L"or click + Add to pin", m_fmtSmall.get(),
                          D2D1::RectF(shelfCard.left + pad, listY + 36.0f * m_scale,
                                      shelfCard.right - pad, listY + 52.0f * m_scale),
                          WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            } else {
                float rowH = 26.0f * m_scale;
                float rowGap = 3.5f * m_scale;
                int total = static_cast<int>(m_shelfFiles.size());
                m_shelfScroll = std::clamp(m_shelfScroll, 0, std::max(0, total - 3));
                for (int row = 0; row < 4; ++row) {
                    int idx = m_shelfScroll + row;
                    if (idx >= total) break;
                    float ry = listY + row * (rowH + rowGap);
                    if (ry + rowH > shelfCard.bottom - 4.0f * m_scale) break;

                    D2D1_RECT_F rr = D2D1::RectF(shelfCard.left + pad, ry, shelfCard.right - pad, ry + rowH);
                    DrawRoundedBox(dc, rr, 7.0f * m_scale, WithAlpha(pal.pillBg, alpha),
                                   WithAlpha(pal.cardBorder, 0.7f * alpha), 1.0f);

                    float bw = 30.0f * m_scale;
                    D2D1_RECT_F br = D2D1::RectF(rr.left + 4.0f * m_scale, rr.top + 4.0f * m_scale,
                                                 rr.left + 4.0f * m_scale + bw, rr.bottom - 4.0f * m_scale);
                    DrawRoundedBox(dc, br, 5.0f * m_scale, WithAlpha(pal.accentSoft, alpha),
                                   WithAlpha(pal.accent, 0.35f * alpha), 1.0f);
                    DrawLabel(dc, FileExtBadge(m_shelfFiles[static_cast<size_t>(idx)]), m_fmtCalDay.get(),
                              br, WithAlpha(pal.accent, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

                    float delW = 16.0f * m_scale;
                    float openW = 18.0f * m_scale;
                    D2D1_RECT_F delR = D2D1::RectF(rr.right - 3.0f * m_scale - delW, rr.top + 4.0f * m_scale,
                                                   rr.right - 3.0f * m_scale, rr.bottom - 4.0f * m_scale);
                    D2D1_RECT_F openR = D2D1::RectF(delR.left - 2.0f * m_scale - openW, rr.top + 4.0f * m_scale,
                                                    delR.left - 2.0f * m_scale, rr.bottom - 4.0f * m_scale);
                    D2D1_RECT_F dragCopyArea = D2D1::RectF(rr.left, rr.top, openR.left, rr.bottom);

                    AddHit(kHitShelfItem, dragCopyArea, m_shelfFiles[static_cast<size_t>(idx)], idx);
                    AddHit(kHitShelfOpen, openR, m_shelfFiles[static_cast<size_t>(idx)], idx);
                    AddHit(kHitShelfDel, delR, L"", idx);

                    DrawLabel(dc, FileBaseName(m_shelfFiles[static_cast<size_t>(idx)]), m_fmtSmall.get(),
                              D2D1::RectF(br.right + 5.0f * m_scale, rr.top, openR.left - 3.0f * m_scale, rr.bottom),
                              WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
                    DrawLabel(dc, L"↗", m_fmtCalDay.get(), openR, WithAlpha(pal.textSecondary, alpha),
                              DWRITE_TEXT_ALIGNMENT_CENTER);
                    DrawLabel(dc, L"×", m_fmtCalDay.get(), delR, WithAlpha(pal.danger, 0.85f * alpha),
                              DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            }
        }

        // --- RIGHT: Clipboard History (auto-captured, click to copy back) ---
        D2D1_RECT_F clrClipR = D2D1::RectF(clipCard.right - pad - 36.0f * m_scale, hdrY,
                                           clipCard.right - pad, hdrY + hdrH);
        DrawRoundedBox(dc, clrClipR, hdrH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitClipClear ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, L"Clear", m_fmtCalDay.get(), clrClipR,
                  WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitClipClear, clrClipR);

        wchar_t clipHdr[32];
        swprintf_s(clipHdr, L"Clipboard (%zu)", m_clipHistory.size());
        DrawLabel(dc, clipHdr, m_fmtSmallBold.get(),
                  D2D1::RectF(clipCard.left + pad, hdrY, clrClipR.left - 4.0f * m_scale, hdrY + hdrH),
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

        if (m_clipHistory.empty()) {
            DrawLabel(dc, L"Copy any text (Ctrl+C)", m_fmtSmallBold.get(),
                      D2D1::RectF(clipCard.left + pad, listY + 18.0f * m_scale,
                                  clipCard.right - pad, listY + 36.0f * m_scale),
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawLabel(dc, L"History appears here", m_fmtSmall.get(),
                      D2D1::RectF(clipCard.left + pad, listY + 36.0f * m_scale,
                                  clipCard.right - pad, listY + 52.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            float rowH = 26.0f * m_scale;
            float rowGap = 3.5f * m_scale;
            int total = static_cast<int>(m_clipHistory.size());
            m_clipScroll = std::clamp(m_clipScroll, 0, std::max(0, total - 3));
            for (int row = 0; row < 4; ++row) {
                int idx = m_clipScroll + row;
                if (idx >= total) break;
                float ry = listY + row * (rowH + rowGap);
                if (ry + rowH > clipCard.bottom - 4.0f * m_scale) break;

                D2D1_RECT_F rr = D2D1::RectF(clipCard.left + pad, ry, clipCard.right - pad, ry + rowH);
                DrawRoundedBox(dc, rr, 7.0f * m_scale, WithAlpha(pal.pillBg, alpha),
                               WithAlpha(pal.cardBorder, 0.7f * alpha), 1.0f);

                // Clean single-line preview
                std::wstring preview = m_clipHistory[static_cast<size_t>(idx)];
                for (auto& ch : preview) {
                    if (ch == L'\r' || ch == L'\n' || ch == L'\t') ch = L' ';
                }
                if (preview.size() > 64) preview.resize(64);

                DrawLabel(dc, preview, m_fmtSmall.get(),
                          D2D1::RectF(rr.left + 7.0f * m_scale, rr.top, rr.right - 7.0f * m_scale, rr.bottom),
                          WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
                AddHit(kHitClipItem, rr, m_clipHistory[static_cast<size_t>(idx)], idx);
            }
        }
    }

    void DrawCalendarTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        float gap = 8.0f * m_scale;
        float leftW = (body.right - body.left - gap) * 0.48f;
        D2D1_RECT_F calCard = D2D1::RectF(body.left, body.top, body.left + leftW, body.bottom);
        D2D1_RECT_F agendaCard = D2D1::RectF(calCard.right + gap, body.top, body.right, body.bottom);

        DrawRoundedBox(dc, calCard, 12.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawRoundedBox(dc, agendaCard, 12.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);

        // --- LEFT: Monthly Calendar Grid ---
        static constexpr const wchar_t* kMonths[] = {
            L"", L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun",
            L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"
        };
        float cPad = 8.0f * m_scale;
        float hdrY = calCard.top + 5.0f * m_scale;
        float hdrH = 18.0f * m_scale;

        D2D1_RECT_F prevMR = D2D1::RectF(calCard.left + cPad, hdrY, calCard.left + cPad + 18.0f * m_scale, hdrY + hdrH);
        D2D1_RECT_F nextMR = D2D1::RectF(calCard.right - cPad - 18.0f * m_scale, hdrY, calCard.right - cPad, hdrY + hdrH);
        D2D1_RECT_F monthTitleR = D2D1::RectF(prevMR.right + 2.0f * m_scale, hdrY, nextMR.left - 2.0f * m_scale, hdrY + hdrH);

        DrawRoundedBox(dc, prevMR, 6.0f * m_scale,
                       WithAlpha(m_hoverHitId == kHitCalPrevMonth ? pal.pillHover : pal.pillBg, alpha),
                       D2D1::ColorF(0, 0, 0, 0), 0);
        DrawLabel(dc, L"‹", m_fmtSmallBold.get(), prevMR, WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalPrevMonth, prevMR);

        DrawRoundedBox(dc, nextMR, 6.0f * m_scale,
                       WithAlpha(m_hoverHitId == kHitCalNextMonth ? pal.pillHover : pal.pillBg, alpha),
                       D2D1::ColorF(0, 0, 0, 0), 0);
        DrawLabel(dc, L"›", m_fmtSmallBold.get(), nextMR, WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalNextMonth, nextMR);

        wchar_t mTitle[32];
        swprintf_s(mTitle, L"%ls %d", kMonths[std::clamp(m_calViewMonth, 1, 12)], m_calViewYear);
        DrawLabel(dc, mTitle, m_fmtSmallBold.get(), monthTitleR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalToday, monthTitleR);

        // Weekday headers
        static constexpr const wchar_t* kWdays[] = {L"M", L"T", L"W", L"T", L"F", L"S", L"S"};
        float gridL = calCard.left + cPad;
        float gridW = (calCard.right - calCard.left) - cPad * 2.0f;
        float cellW = gridW / 7.0f;
        float wdY = hdrY + hdrH + 2.0f * m_scale;
        float wdH = 14.0f * m_scale;
        for (int c = 0; c < 7; ++c) {
            D2D1_RECT_F wr = D2D1::RectF(gridL + c * cellW, wdY, gridL + (c + 1) * cellW, wdY + wdH);
            DrawLabel(dc, kWdays[c], m_fmtCalDay.get(), wr, WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Precompute which days in viewed month have events
        bool hasEventDay[32]{};
        for (auto const& ev : m_uiCalendar.events) {
            if (ev.year == m_calViewYear && ev.month == m_calViewMonth && ev.day >= 1 && ev.day <= 31) {
                hasEventDay[ev.day] = true;
            }
        }

        SYSTEMTIME today{};
        GetLocalTime(&today);

        int firstWd = DayOfWeekMon0(m_calViewYear, m_calViewMonth, 1);
        int numDays = DaysInMonth(m_calViewYear, m_calViewMonth);
        float gridTop = wdY + wdH + 1.0f * m_scale;
        float cellH = (calCard.bottom - 5.0f * m_scale - gridTop) / 6.0f;

        winrt::com_ptr<ID2D1SolidColorBrush> dotB;
        dc->CreateSolidColorBrush(WithAlpha(pal.accent, alpha), dotB.put());

        for (int d = 1; d <= numDays; ++d) {
            int idx = firstWd + (d - 1);
            int row = idx / 7;
            int col = idx % 7;
            if (row >= 6) break;

            D2D1_RECT_F cr = D2D1::RectF(
                gridL + col * cellW + 1.0f * m_scale,
                gridTop + row * cellH + 0.5f * m_scale,
                gridL + (col + 1) * cellW - 1.0f * m_scale,
                gridTop + (row + 1) * cellH - 0.5f * m_scale);

            bool isToday = (m_calViewYear == today.wYear && m_calViewMonth == today.wMonth && d == today.wDay);
            bool isSel = (m_calViewYear == m_calSelYear && m_calViewMonth == m_calSelMonth && d == m_calSelDay);

            if (isToday) {
                DrawRoundedBox(dc, cr, 6.0f * m_scale, WithAlpha(pal.accentSoft, alpha),
                               WithAlpha(pal.accent, 0.75f * alpha), 1.0f);
            } else if (isSel) {
                DrawRoundedBox(dc, cr, 6.0f * m_scale, WithAlpha(pal.pillHover, alpha),
                               WithAlpha(pal.textPrimary, 0.45f * alpha), 1.0f);
            }

            wchar_t dBuf[8];
            swprintf_s(dBuf, L"%d", d);
            DrawLabel(dc, dBuf, m_fmtCalDay.get(), cr,
                      WithAlpha((isToday || isSel) ? pal.textPrimary : pal.textSecondary, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);

            if (hasEventDay[d] && dotB) {
                dc->FillEllipse(D2D1::Ellipse(
                    D2D1::Point2F((cr.left + cr.right) * 0.5f, cr.bottom - 2.2f * m_scale),
                    1.6f * m_scale, 1.6f * m_scale), dotB.get());
            }

            AddHit(kHitCalDay, cr, L"", m_calViewYear, m_calViewMonth, d);
        }

        // --- RIGHT: Selected Date Schedule / Agenda ---
        float aPad = 8.0f * m_scale;
        float aHdrY = agendaCard.top + 5.0f * m_scale;
        float aHdrH = 18.0f * m_scale;

        D2D1_RECT_F syncR = D2D1::RectF(agendaCard.right - aPad - 38.0f * m_scale, aHdrY,
                                        agendaCard.right - aPad, aHdrY + aHdrH);
        D2D1_RECT_F pasteR = D2D1::RectF(syncR.left - 4.0f * m_scale - 52.0f * m_scale, aHdrY,
                                         syncR.left - 4.0f * m_scale, aHdrY + aHdrH);

        DrawRoundedBox(dc, pasteR, aHdrH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitCalPasteIcs ? pal.pillHover : pal.pillActive, alpha),
                       WithAlpha(pal.accent, 0.45f * alpha), 1.0f);
        DrawLabel(dc, L"Paste ICS", m_fmtCalDay.get(), pasteR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalPasteIcs, pasteR);

        DrawRoundedBox(dc, syncR, aHdrH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitCalSync ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, m_uiCalendar.syncing ? L"..." : L"Sync", m_fmtCalDay.get(), syncR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalSync, syncR);

        float hdrRight = pasteR.left - 4.0f * m_scale;
        if (m_hasPastedIcs) {
            D2D1_RECT_F clrIcsR = D2D1::RectF(pasteR.left - 4.0f * m_scale - 18.0f * m_scale, aHdrY,
                                              pasteR.left - 4.0f * m_scale, aHdrY + aHdrH);
            DrawRoundedBox(dc, clrIcsR, aHdrH * 0.5f,
                           WithAlpha(m_hoverHitId == kHitCalClearIcs ? pal.dangerBg : pal.pillBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);
            DrawLabel(dc, L"×", m_fmtCalDay.get(), clrIcsR,
                      WithAlpha(pal.danger, 0.9f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(kHitCalClearIcs, clrIcsR);
            hdrRight = clrIcsR.left - 4.0f * m_scale;
        }

        wchar_t selHdr[48];
        swprintf_s(selHdr, L"%d %ls", m_calSelDay, kMonths[std::clamp(m_calSelMonth, 1, 12)]);
        DrawLabel(dc, selHdr, m_fmtSmallBold.get(),
                  D2D1::RectF(agendaCard.left + aPad, aHdrY, hdrRight, aHdrY + aHdrH),
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

        // Collect events for selected day
        std::vector<CalendarEvent const*> dayEvents;
        for (auto const& ev : m_uiCalendar.events) {
            if (ev.year == m_calSelYear && ev.month == m_calSelMonth && ev.day == m_calSelDay) {
                dayEvents.push_back(&ev);
            }
        }

        float listY = aHdrY + aHdrH + 6.0f * m_scale;
        if (!m_uiCalendar.hasUrls) {
            DrawLabel(dc, L"Copy Google Calendar ICS URL", m_fmtSmallBold.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 14.0f * m_scale,
                                  agendaCard.right - aPad, listY + 32.0f * m_scale),
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawLabel(dc, L"then click Paste ICS above", m_fmtSmall.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 32.0f * m_scale,
                                  agendaCard.right - aPad, listY + 48.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            if (!m_uiCalendar.statusText.empty()) {
                DrawLabel(dc, m_uiCalendar.statusText, m_fmtCalDay.get(),
                          D2D1::RectF(agendaCard.left + aPad, listY + 54.0f * m_scale,
                                      agendaCard.right - aPad, listY + 70.0f * m_scale),
                          WithAlpha(pal.accent, 0.9f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        } else if (dayEvents.empty()) {
            DrawLabel(dc, L"No events on this day", m_fmtSmall.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 18.0f * m_scale,
                                  agendaCard.right - aPad, listY + 36.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            if (!m_uiCalendar.statusText.empty()) {
                DrawLabel(dc, m_uiCalendar.statusText, m_fmtCalDay.get(),
                          D2D1::RectF(agendaCard.left + aPad, listY + 38.0f * m_scale,
                                      agendaCard.right - aPad, listY + 54.0f * m_scale),
                          WithAlpha(pal.accent, 0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        } else {
            float rowH = 30.0f * m_scale;
            float rowGap = 4.0f * m_scale;
            int totalEv = static_cast<int>(dayEvents.size());
            m_calScroll = std::clamp(m_calScroll, 0, std::max(0, totalEv - 3));
            for (int row = 0; row < 3; ++row) {
                int idx = m_calScroll + row;
                if (idx >= totalEv) break;
                auto const* ev = dayEvents[static_cast<size_t>(idx)];
                float ry = listY + row * (rowH + rowGap);
                if (ry + rowH > agendaCard.bottom - 4.0f * m_scale) break;

                D2D1_RECT_F er = D2D1::RectF(agendaCard.left + aPad, ry, agendaCard.right - aPad, ry + rowH);
                DrawRoundedBox(dc, er, 8.0f * m_scale, WithAlpha(pal.pillBg, alpha),
                               WithAlpha(pal.cardBorder, 0.7f * alpha), 1.0f);

                // Left accent stripe
                DrawRoundedBox(dc, D2D1::RectF(er.left + 4.0f * m_scale, er.top + 5.0f * m_scale,
                                               er.left + 6.8f * m_scale, er.bottom - 5.0f * m_scale),
                               1.4f * m_scale, WithAlpha(pal.accent, alpha), D2D1::ColorF(0, 0, 0, 0), 0);

                float textR = er.right - 6.0f * m_scale;
                if (!ev->meetingUrl.empty()) {
                    float jw = 34.0f * m_scale;
                    D2D1_RECT_F jr = D2D1::RectF(er.right - 5.0f * m_scale - jw, er.top + 6.0f * m_scale,
                                                 er.right - 5.0f * m_scale, er.bottom - 6.0f * m_scale);
                    DrawRoundedBox(dc, jr, (jr.bottom - jr.top) * 0.5f,
                                   WithAlpha(pal.pillActive, alpha),
                                   WithAlpha(pal.accent, 0.5f * alpha), 1.0f);
                    DrawLabel(dc, L"Join", m_fmtCalDay.get(), jr,
                              WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                    AddHit(kHitCalJoin, jr, ev->meetingUrl);
                    textR = jr.left - 4.0f * m_scale;
                }

                wchar_t timeStr[32];
                if (ev->allDay) {
                    swprintf_s(timeStr, L"All day");
                } else {
                    swprintf_s(timeStr, L"%02d:%02d - %02d:%02d",
                               ev->startMin / 60, ev->startMin % 60,
                               ev->endMin / 60, ev->endMin % 60);
                }

                DrawLabel(dc, ev->title, m_fmtSmallBold.get(),
                          D2D1::RectF(er.left + 11.0f * m_scale, er.top + 2.0f * m_scale,
                                      textR, er.top + 16.0f * m_scale),
                          WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
                DrawLabel(dc, timeStr, m_fmtCalDay.get(),
                          D2D1::RectF(er.left + 11.0f * m_scale, er.top + 15.0f * m_scale,
                                      textR, er.bottom - 2.0f * m_scale),
                          WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        }
    }

    static std::wstring FormatRate(double bps) {
        wchar_t buf[32];
        if (bps >= 1024.0 * 1024.0) {
            swprintf_s(buf, L"%.1fM", bps / (1024.0 * 1024.0));
        } else if (bps >= 1024.0) {
            swprintf_s(buf, L"%.0fK", bps / 1024.0);
        } else {
            swprintf_s(buf, L"%.0fB", bps);
        }
        return buf;
    }

    void DrawSystemTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        float gap = 6.0f * m_scale;
        float ctrlH = 28.0f * m_scale;
        float tileH = (body.bottom - body.top) - ctrlH - gap;
        float tileW = (body.right - body.left - gap * 3.0f) / 4.0f;

        auto drawMetricTile = [&](int idx, const wchar_t* label, std::wstring const& bigVal,
                                  std::wstring const& subVal, float ratio, D2D1_COLOR_F barColor) {
            float lx = body.left + idx * (tileW + gap);
            D2D1_RECT_F r = D2D1::RectF(lx, body.top, lx + tileW, body.top + tileH);
            DrawRoundedBox(dc, r, 11.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);

            float px = 8.0f * m_scale;
            DrawLabel(dc, label, m_fmtCalDay.get(),
                      D2D1::RectF(r.left + px, r.top + 6.0f * m_scale, r.right - px, r.top + 20.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            DrawLabel(dc, bigVal, m_fmtTitle.get(),
                      D2D1::RectF(r.left + px, r.top + 22.0f * m_scale, r.right - px, r.top + 48.0f * m_scale),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            DrawLabel(dc, subVal, m_fmtCalDay.get(),
                      D2D1::RectF(r.left + px, r.top + 50.0f * m_scale, r.right - px, r.top + 66.0f * m_scale),
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            float barY = r.bottom - 12.0f * m_scale;
            float barH = 4.0f * m_scale;
            D2D1_RECT_F tr = D2D1::RectF(r.left + px, barY, r.right - px, barY + barH);
            DrawRoundedBox(dc, tr, barH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
            float fw = std::max(barH, (tr.right - tr.left) * std::clamp(ratio, 0.0f, 1.0f));
            DrawRoundedBox(dc, D2D1::RectF(tr.left, tr.top, tr.left + fw, tr.bottom),
                           barH * 0.5f, WithAlpha(barColor, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        };

        wchar_t cpuVal[16], ramVal[16], ramSub[32], batVal[16], batSub[32];
        swprintf_s(cpuVal, L"%d%%", m_uiSystem.cpuPercent);
        swprintf_s(ramVal, L"%d%%", m_uiSystem.ramPercent);
        swprintf_s(ramSub, L"%.1f/%.0fG", m_uiSystem.ramUsedGb, m_uiSystem.ramTotalGb);
        if (m_uiSystem.batteryPercent >= 0) {
            swprintf_s(batVal, L"%d%%", m_uiSystem.batteryPercent);
            if (m_uiSystem.energySaver) swprintf_s(batSub, L"Saver (No Blur)");
            else if (m_uiSystem.batteryCharging) swprintf_s(batSub, L"Charging");
            else if (m_uiSystem.onAcPower) swprintf_s(batSub, L"Plugged");
            else swprintf_s(batSub, L"Battery");
        } else {
            swprintf_s(batVal, L"AC");
            swprintf_s(batSub, m_uiSystem.energySaver ? L"Saver (No Blur)" : L"Desktop");
        }

        std::wstring netVal = L"↓" + FormatRate(m_uiSystem.netDownBps);
        std::wstring netSub = L"↑ " + FormatRate(m_uiSystem.netUpBps) + L"/s";
        float netRatio = static_cast<float>(std::clamp(m_uiSystem.netDownBps / (10.0 * 1024.0 * 1024.0), 0.05, 1.0));

        drawMetricTile(0, L"CPU", cpuVal, L"Usage",
                       m_uiSystem.cpuPercent / 100.0f,
                       m_uiSystem.cpuPercent > 80 ? pal.danger : pal.accent);
        drawMetricTile(1, L"RAM", ramVal, ramSub,
                       m_uiSystem.ramPercent / 100.0f,
                       m_uiSystem.ramPercent > 85 ? pal.danger : D2D1::ColorF(0.36f, 0.72f, 1.0f, 1.0f));
        drawMetricTile(2, L"Power", batVal, batSub,
                       m_uiSystem.batteryPercent >= 0 ? (m_uiSystem.batteryPercent / 100.0f) : 1.0f,
                       (m_uiSystem.batteryPercent >= 0 && m_uiSystem.batteryPercent < 20)
                           ? pal.danger : D2D1::ColorF(0.32f, 0.86f, 0.56f, 1.0f));
        drawMetricTile(3, L"Network", netVal, netSub,
                       netRatio, D2D1::ColorF(0.66f, 0.52f, 1.0f, 1.0f));

        // Bottom controls: Shape + Theme + Live Blur + Clock (responsive)
        float cy = body.bottom - ctrlH;
        float bodyW = body.right - body.left;
        float clockW = std::min(74.0f * m_scale, bodyW * 0.22f);
        float btnW = std::max(60.0f * m_scale, (bodyW - clockW - gap * 3.0f) / 3.0f);
        D2D1_RECT_F styleR = D2D1::RectF(body.left, cy, body.left + btnW, body.bottom);
        D2D1_RECT_F themeR = D2D1::RectF(styleR.right + gap, cy, styleR.right + gap + btnW, body.bottom);
        D2D1_RECT_F blurR = D2D1::RectF(themeR.right + gap, cy, themeR.right + gap + btnW, body.bottom);
        D2D1_RECT_F clockR = D2D1::RectF(blurR.right + gap, cy, body.right, body.bottom);

        DrawRoundedBox(dc, styleR, ctrlH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitSysToggleStyle ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, m_activeStyle == NotchStyle::Notch ? L"Notch ↻" : L"Capsule ↻",
                  m_fmtCalDay.get(), styleR, WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitSysToggleStyle, styleR);

        const wchar_t* themeName = (m_activeTheme == AcrylicThemeId::Liquid) ? L"Liquid ↻"
                                 : (m_activeTheme == AcrylicThemeId::Frost) ? L"Frost ↻"
                                 : (m_activeTheme == AcrylicThemeId::Obsidian) ? L"Obsidian ↻"
                                 : L"Smoke ↻";
        DrawRoundedBox(dc, themeR, ctrlH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitSysCycleTheme ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, themeName, m_fmtCalDay.get(), themeR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitSysCycleTheme, themeR);

        wchar_t blurLbl[24];
        if (m_activeBlur <= 0.5f) swprintf_s(blurLbl, L"Blur: Off");
        else swprintf_s(blurLbl, L"Blur: %.0f", m_activeBlur);
        DrawRoundedBox(dc, blurR, ctrlH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitSysCycleBlur ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, blurLbl, m_fmtCalDay.get(), blurR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitSysCycleBlur, blurR);

        DrawLabel(dc, m_cachedTime, m_fmtSmallBold.get(), clockR,
                  WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    D2D1_POINT_2F ClientToCanvas(int clientX, int clientY) const {
        return D2D1::Point2F(static_cast<float>(clientX + m_viewLeft),
                             static_cast<float>(clientY + m_viewTop));
    }

    bool PointInShape(int clientX, int clientY) const {
        ShapeMetrics m = ComputeCurrentMetrics();
        D2D1_POINT_2F pt = ClientToCanvas(clientX, clientY);
        float padLeft = m.isNotch ? m.ear : 0.0f;
        return pt.x >= (m.left - padLeft) && pt.x <= (m.left + m.width + padLeft) &&
               pt.y >= m.top && pt.y <= (m.top + m.height);
    }

    HitRegion const* FindHit(float x, float y) const {
        for (auto it = m_hits.rbegin(); it != m_hits.rend(); ++it) {
            auto const& r = it->rect;
            if (x >= r.left && x <= r.right && y >= r.top && y <= r.bottom) {
                return &(*it);
            }
        }
        return nullptr;
    }

    void SetTargetExpanded(bool expanded) {
        g_notchExpanded.store(expanded);
        if (expanded) SignalWorkerWake();
        float nextTarget = expanded ? 1.0f : 0.0f;
        if (std::fabs(nextTarget - m_targetExpand) > 0.001f ||
            std::fabs(m_widthPos - nextTarget) > 0.001f ||
            std::fabs(m_heightPos - nextTarget) > 0.001f) {
            m_targetExpand = nextTarget;
            StartAnimLoop();
        }
    }

    void TriggerShapePulse() {
        m_widthVel += (m_targetExpand > 0.5f) ? 1.35f : 1.85f;
        m_heightVel += (m_targetExpand > 0.5f) ? 0.9f : 1.2f;
        StartAnimLoop();
    }

    void StartAnimLoop() {
        if (!m_animActive.load(std::memory_order_acquire) && m_hwnd && m_vsyncWakeEvent) {
            QueryPerformanceCounter(&m_lastQpc);
            m_animActive.store(true, std::memory_order_release);
            SetEvent(m_vsyncWakeEvent);
        }
    }

    static void StepSpring(float& pos, float& vel, float target, float stiffness, float damping, float dt) {
        constexpr float kMaxStep = 0.002f;
        float remaining = dt;
        while (remaining > 0.0f) {
            float step = std::min(remaining, kMaxStep);
            float accel = stiffness * (target - pos) - damping * vel;
            vel += accel * step;
            pos += vel * step;
            remaining -= step;
        }
    }

    void ShowToast(std::wstring const& msg, ULONGLONG durationMs = 1500) {
        m_toastText = msg;
        m_toastUntilMs = GetTickCount64() + durationMs;
        RenderFrame();
    }

    void SwitchTab(ActiveTab next) {
        if (next == m_activeTab) return;
        m_tabSlideDir = (static_cast<int>(next) > static_cast<int>(m_activeTab)) ? 1 : -1;
        m_activeTab = next;
        m_tabTrans = 0.0f;
        StartAnimLoop();
        RenderFrame();
    }

    bool CopyTextToClipboard(std::wstring const& text) {
        if (!OpenClipboard(m_hwnd)) return false;
        EmptyClipboard();
        size_t bytes = (text.size() + 1) * sizeof(wchar_t);
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (hMem) {
            void* ptr = GlobalLock(hMem);
            if (ptr) {
                memcpy(ptr, text.c_str(), bytes);
                GlobalUnlock(hMem);
                m_ignoreNextClipboard = true;
                SetClipboardData(CF_UNICODETEXT, hMem);
            } else {
                GlobalFree(hMem);
            }
        }
        CloseClipboard();
        return true;
    }

    bool CopyFileToClipboard(std::wstring const& path) {
        if (path.empty() || !OpenClipboard(m_hwnd)) return false;
        EmptyClipboard();
        size_t pathBytes = (path.size() + 2) * sizeof(wchar_t);  // double null-terminated
        size_t totalBytes = sizeof(DROPFILES) + pathBytes;
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, totalBytes);
        if (hMem) {
            auto* df = reinterpret_cast<DROPFILES*>(GlobalLock(hMem));
            if (df) {
                df->pFiles = sizeof(DROPFILES);
                df->fWide = TRUE;
                wchar_t* dst = reinterpret_cast<wchar_t*>(reinterpret_cast<BYTE*>(df) + sizeof(DROPFILES));
                memcpy(dst, path.c_str(), path.size() * sizeof(wchar_t));
                dst[path.size()] = L'\0';
                dst[path.size() + 1] = L'\0';
                GlobalUnlock(hMem);
                m_ignoreNextClipboard = true;
                SetClipboardData(CF_HDROP, hMem);
            } else {
                GlobalFree(hMem);
            }
        }
        CloseClipboard();
        return true;
    }

    std::wstring ReadClipboardText(bool respectPrivacy = false) {
        std::wstring result;
        if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) return result;
        if (!OpenClipboard(m_hwnd)) return result;

        if (respectPrivacy) {
            static const UINT kExclude =
                RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
            static const UINT kViewerIgnore =
                RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
            static const UINT kCanInclude =
                RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
            if (IsClipboardFormatAvailable(kExclude) || IsClipboardFormatAvailable(kViewerIgnore)) {
                CloseClipboard();
                return result;
            }
            if (HANDLE hInc = GetClipboardData(kCanInclude)) {
                auto* p = static_cast<const DWORD*>(GlobalLock(hInc));
                bool allowed = !p || *p != 0;
                GlobalUnlock(hInc);
                if (!allowed) {
                    CloseClipboard();
                    return result;
                }
            }
        }

        HANDLE hData = GetClipboardData(CF_UNICODETEXT);
        if (hData) {
            const wchar_t* txt = reinterpret_cast<const wchar_t*>(GlobalLock(hData));
            if (txt) {
                size_t len = wcsnlen(txt, 16384);
                result.assign(txt, len);
                GlobalUnlock(hData);
            }
        }
        CloseClipboard();
        return result;
    }

    void CaptureClipboardText() {
        if (!m_settings.enableClipboardHistory) return;
        if (m_ignoreNextClipboard) {
            m_ignoreNextClipboard = false;
            return;
        }
        std::wstring txt = ReadClipboardText(true);
        while (!txt.empty() && iswspace(txt.front())) txt.erase(txt.begin());
        while (!txt.empty() && iswspace(txt.back())) txt.pop_back();
        if (txt.empty() || txt.size() > 8192) return;

        auto it = std::find(m_clipHistory.begin(), m_clipHistory.end(), txt);
        if (it != m_clipHistory.end()) {
            m_clipHistory.erase(it);
        }
        m_clipHistory.insert(m_clipHistory.begin(), std::move(txt));
        if (m_clipHistory.size() > 14) {
            m_clipHistory.resize(14);
        }
        m_clipScroll = 0;
    }

    void AddShelfFilePath(std::wstring const& path) {
        if (path.empty()) return;
        if (std::find(m_shelfFiles.begin(), m_shelfFiles.end(), path) == m_shelfFiles.end()) {
            m_shelfFiles.insert(m_shelfFiles.begin(), path);
            if (m_shelfFiles.size() > 24) m_shelfFiles.resize(24);
            SaveLinesToDataFile(L"shelf.txt", m_shelfFiles);
            m_shelfScroll = 0;
        }
    }

    void HandleAddShelfButton() {
        // First check if user currently has files copied on the clipboard (CF_HDROP)
        bool addedFromClip = false;
        if (IsClipboardFormatAvailable(CF_HDROP) && OpenClipboard(m_hwnd)) {
            HDROP hDrop = reinterpret_cast<HDROP>(GetClipboardData(CF_HDROP));
            if (hDrop) {
                UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
                for (UINT i = 0; i < count && i < 10; ++i) {
                    wchar_t buf[MAX_PATH]{};
                    if (DragQueryFileW(hDrop, i, buf, ARRAYSIZE(buf)) > 0) {
                        AddShelfFilePath(buf);
                        addedFromClip = true;
                    }
                }
            }
            CloseClipboard();
        }
        if (addedFromClip) {
            ShowToast(L"Pinned from clipboard!");
            return;
        }

        // Otherwise open standard file picker
        wchar_t fileBuf[MAX_PATH]{};
        OPENFILENAMEW ofn{};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = m_hwnd;
        ofn.lpstrFilter = L"All Files\0*.*\0";
        ofn.lpstrFile = fileBuf;
        ofn.nMaxFile = ARRAYSIZE(fileBuf);
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
        if (GetOpenFileNameW(&ofn) && fileBuf[0] != L'\0') {
            AddShelfFilePath(fileBuf);
            ShowToast(L"File pinned to Shelf!");
        }
    }

    void HandlePasteIcsFromClipboard() {
        std::wstring url = ReadClipboardText(false);
        while (!url.empty() && iswspace(url.front())) url.erase(url.begin());
        while (!url.empty() && iswspace(url.back())) url.pop_back();

        // Accept only webcal:// URLs or https:// URLs whose path ends in .ics
        bool isWebcal = (_wcsnicmp(url.c_str(), L"webcal://", 9) == 0);
        bool isHttpsIcs = false;
        if (_wcsnicmp(url.c_str(), L"https://", 8) == 0) {
            std::wstring pathPart = url;
            size_t q = pathPart.find_first_of(L"?#");
            if (q != std::wstring::npos) pathPart.resize(q);
            if (pathPart.size() > 12 && _wcsicmp(pathPart.c_str() + pathPart.size() - 4, L".ics") == 0) {
                isHttpsIcs = true;
            }
        }

        if (!isWebcal && !isHttpsIcs) {
            ShowToast(L"Copy a webcal:// or .ics URL", 2000);
            return;
        }

        auto urls = LoadLinesFromDataFile(L"ics_urls.txt");
        if (std::find(urls.begin(), urls.end(), url) == urls.end()) {
            urls.push_back(url);
            SaveLinesToDataFile(L"ics_urls.txt", urls);
        }
        m_hasPastedIcs = !urls.empty();
        ShowToast(L"ICS URL saved, syncing...", 2000);
        EnqueueWorkerCommand(WorkerCmdType::CalendarSyncNow);
    }

    void StepAnimation() {
        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        float dt = (m_qpcFreq.QuadPart > 0)
            ? static_cast<float>(now.QuadPart - m_lastQpc.QuadPart) / static_cast<float>(m_qpcFreq.QuadPart)
            : 0.016f;
        m_lastQpc = now;
        dt = std::clamp(dt, 0.001f, 0.04f) * m_settings.animSpeed;

        bool expanding = (m_targetExpand > 0.5f);
        float wStiff = 340.0f, wDamp = 24.5f;
        float hStiff = 280.0f, hDamp = 22.8f;

        switch (m_settings.animFeel) {
            case AnimationFeel::Spring:
                if (expanding) {
                    wStiff = 340.0f; wDamp = 24.5f;
                    hStiff = 280.0f; hDamp = 22.8f;
                } else {
                    wStiff = 370.0f; wDamp = 32.5f;
                    hStiff = 430.0f; hDamp = 35.0f;
                }
                break;
            case AnimationFeel::Smooth:
                wStiff = expanding ? 290.0f : 330.0f;
                wDamp = 2.0f * std::sqrt(wStiff);
                hStiff = expanding ? 250.0f : 370.0f;
                hDamp = 2.0f * std::sqrt(hStiff);
                break;
            case AnimationFeel::Snappy:
                wStiff = expanding ? 560.0f : 620.0f;
                wDamp = expanding ? 36.0f : 44.0f;
                hStiff = expanding ? 500.0f : 660.0f;
                hDamp = expanding ? 34.0f : 46.0f;
                break;
        }

        StepSpring(m_widthPos, m_widthVel, m_targetExpand, wStiff, wDamp, dt);
        StepSpring(m_heightPos, m_heightVel, m_targetExpand, hStiff, hDamp, dt);

        // Smooth sliding tab pill spring + directional content transition
        if (m_tabPillInit) {
            StepSpring(m_tabPillX, m_tabPillVelX, m_tabPillTargetX, 460.0f, 34.0f, dt);
            StepSpring(m_tabPillW, m_tabPillVelW, m_tabPillTargetW, 460.0f, 34.0f, dt);
        }
        if (m_tabTrans < 1.0f) {
            m_tabTrans = std::min(1.0f, m_tabTrans + dt * 5.2f);
        }

        bool sizeSettled =
            std::fabs(m_widthPos - m_targetExpand) < 0.0008f &&
            std::fabs(m_heightPos - m_targetExpand) < 0.0008f &&
            std::fabs(m_widthVel) < 0.002f &&
            std::fabs(m_heightVel) < 0.002f;

        bool tabSettled =
            (m_tabTrans >= 0.999f) &&
            (!m_tabPillInit ||
             (std::fabs(m_tabPillX - m_tabPillTargetX) < 0.25f &&
              std::fabs(m_tabPillW - m_tabPillTargetW) < 0.25f &&
              std::fabs(m_tabPillVelX) < 0.5f &&
              std::fabs(m_tabPillVelW) < 0.5f));

        if (sizeSettled) {
            m_widthPos = m_targetExpand;
            m_heightPos = m_targetExpand;
            m_widthVel = 0.0f;
            m_heightVel = 0.0f;
        }
        if (tabSettled && m_tabPillInit) {
            m_tabPillX = m_tabPillTargetX;
            m_tabPillW = m_tabPillTargetW;
            m_tabPillVelX = 0.0f;
            m_tabPillVelW = 0.0f;
            m_tabTrans = 1.0f;
        }

        if (sizeSettled && tabSettled) {
            m_animActive.store(false);
            UpdateEqualizerTimer();
        }

        RenderFrame();
    }

    void ApplySliderDrag(float mouseX) {
        if (m_draggingSlider == kHitAudioOutSlider && m_outSliderRect.right > m_outSliderRect.left) {
            float ratio = std::clamp((mouseX - m_outSliderRect.left) /
                                     (m_outSliderRect.right - m_outSliderRect.left), 0.0f, 1.0f);
            m_uiAudio.outputVolume = ratio;
            EnqueueWorkerCommand(WorkerCmdType::AudioSetOutputVol, ratio);
            RenderFrame();
        } else if (m_draggingSlider == kHitAudioInSlider && m_inSliderRect.right > m_inSliderRect.left) {
            float ratio = std::clamp((mouseX - m_inSliderRect.left) /
                                     (m_inSliderRect.right - m_inSliderRect.left), 0.0f, 1.0f);
            m_uiAudio.inputVolume = ratio;
            EnqueueWorkerCommand(WorkerCmdType::AudioSetInputVol, ratio);
            RenderFrame();
        }
    }

    void CheckFullscreenHide() {
        if (!m_settings.hideOnFullscreen) {
            if (m_hiddenForFullscreen) {
                m_hiddenForFullscreen = false;
                ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
            }
            return;
        }

        HWND fg = GetForegroundWindow();
        bool isFullscreen = false;
        if (fg && fg != m_hwnd && fg != GetDesktopWindow() && fg != GetShellWindow()) {
            wchar_t cls[64]{};
            GetClassNameW(fg, cls, ARRAYSIZE(cls));
            if (_wcsicmp(cls, L"Progman") != 0 && _wcsicmp(cls, L"WorkerW") != 0 &&
                _wcsicmp(cls, L"Shell_TrayWnd") != 0) {
                HMONITOR fgMon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
                HMONITOR primaryMon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
                if (fgMon == primaryMon) {
                    RECT rcWnd{};
                    MONITORINFO mi{};
                    mi.cbSize = sizeof(mi);
                    if (GetWindowRect(fg, &rcWnd) && GetMonitorInfoW(primaryMon, &mi)) {
                        if (rcWnd.left <= mi.rcMonitor.left &&
                            rcWnd.top <= mi.rcMonitor.top &&
                            rcWnd.right >= mi.rcMonitor.right &&
                            rcWnd.bottom >= mi.rcMonitor.bottom) {
                            isFullscreen = true;
                        }
                    }
                }
            }
        }

        if (isFullscreen != m_hiddenForFullscreen) {
            m_hiddenForFullscreen = isFullscreen;
            ShowWindow(m_hwnd, isFullscreen ? SW_HIDE : SW_SHOWNOACTIVATE);
            if (!isFullscreen) {
                ConfigureWindowBackdrop();
                SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            UpdateEqualizerTimer();
        }
    }

    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_NCHITTEST: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(m_hwnd, &pt);
                return PointInShape(pt.x, pt.y) ? HTCLIENT : HTTRANSPARENT;
            }

            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;

            case WM_MOUSEMOVE: {
                if (!m_trackingMouse) {
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, m_hwnd, 0};
                    TrackMouseEvent(&tme);
                    m_trackingMouse = true;
                }
                KillTimer(m_hwnd, kTimerCollapseDelay);

                D2D1_POINT_2F cPt = ClientToCanvas(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                float x = cPt.x;
                float y = cPt.y;

                if (m_draggingSlider != 0) {
                    ApplySliderDrag(x);
                    return 0;
                }

                if (m_pendingDragActive && (wParam & MK_LBUTTON)) {
                    float dx = x - m_pendingDragX;
                    float dy = y - m_pendingDragY;
                    if (dx * dx + dy * dy >= 25.0f) {
                        std::wstring dragPath = m_pendingDragPath;
                        m_pendingDragActive = false;
                        m_pendingDragPath.clear();
                        StartFileDragOut(dragPath);
                        return 0;
                    }
                }

                if (m_settings.expandOnHover) {
                    SetTargetExpanded(true);
                }

                HitRegion const* hit = FindHit(x, y);
                int nextHover = hit ? hit->id : kHitNone;
                if (nextHover != m_hoverHitId) {
                    m_hoverHitId = nextHover;
                    // Switch tabs smoothly on hover while keeping click working too
                    if (m_settings.switchTabOnHover && m_widthPos > 0.55f) {
                        if (nextHover == kHitTabMedia) SwitchTab(ActiveTab::Media);
                        else if (nextHover == kHitTabAudio) SwitchTab(ActiveTab::Audio);
                        else if (nextHover == kHitTabShelf) SwitchTab(ActiveTab::Shelf);
                        else if (nextHover == kHitTabCalendar) SwitchTab(ActiveTab::Calendar);
                        else if (nextHover == kHitTabSystem) SwitchTab(ActiveTab::System);
                    }
                    if (!m_animActive.load()) RenderFrame();
                }
                return 0;
            }

            case WM_MOUSELEAVE: {
                m_trackingMouse = false;
                if (m_hoverHitId != kHitNone) {
                    m_hoverHitId = kHitNone;
                    if (!m_animActive.load(std::memory_order_acquire)) RenderFrame();
                }
                if (!m_pinned && m_draggingSlider == 0 && !m_pendingDragActive && !m_draggingOutFile) {
                    SetTimer(m_hwnd, kTimerCollapseDelay, 280, nullptr);
                }
                return 0;
            }

            case WM_CAPTURECHANGED: {
                if (m_pendingDragActive) {
                    m_pendingDragActive = false;
                    m_pendingDragPath.clear();
                }
                if (m_draggingSlider != 0) {
                    m_draggingSlider = 0;
                }
                return 0;
            }

            case WM_LBUTTONDOWN: {
                D2D1_POINT_2F cPt = ClientToCanvas(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                float x = cPt.x;
                float y = cPt.y;
                HitRegion const* hit = FindHit(x, y);
                if (hit && (hit->id == kHitAudioOutSlider || hit->id == kHitAudioInSlider)) {
                    m_draggingSlider = hit->id;
                    SetCapture(m_hwnd);
                    ApplySliderDrag(x);
                    return 0;
                }
                if (hit && hit->id == kHitShelfItem && !hit->payload.empty()) {
                    m_pendingDragActive = true;
                    m_pendingDragX = x;
                    m_pendingDragY = y;
                    m_pendingDragPath = hit->payload;
                    SetCapture(m_hwnd);
                    return 0;
                }
                return 0;
            }

            case WM_LBUTTONUP: {
                bool hadPendingDrag = m_pendingDragActive;
                m_pendingDragActive = false;
                m_pendingDragPath.clear();
                if (hadPendingDrag && GetCapture() == m_hwnd) {
                    ReleaseCapture();
                }
                if (m_draggingSlider != 0) {
                    m_draggingSlider = 0;
                    ReleaseCapture();
                    return 0;
                }

                D2D1_POINT_2F cPt = ClientToCanvas(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
                float x = cPt.x;
                float y = cPt.y;
                HitRegion const* hit = FindHit(x, y);

                if (hit) {
                    switch (hit->id) {
                        case kHitTabMedia: SwitchTab(ActiveTab::Media); return 0;
                        case kHitTabAudio: SwitchTab(ActiveTab::Audio); return 0;
                        case kHitTabShelf: SwitchTab(ActiveTab::Shelf); return 0;
                        case kHitTabCalendar: SwitchTab(ActiveTab::Calendar); return 0;
                        case kHitTabSystem: SwitchTab(ActiveTab::System); return 0;

                        case kHitHeaderMute:
                        case kHitAudioMuteBtn:
                            EnqueueWorkerCommand(WorkerCmdType::AudioToggleMute);
                            return 0;
                        case kHitHeaderDeafen:
                        case kHitAudioDeafenBtn:
                            EnqueueWorkerCommand(WorkerCmdType::AudioToggleDeafen);
                            return 0;
                        case kHitHeaderPin:
                            m_pinned = !m_pinned;
                            if (!m_pinned && !m_trackingMouse) SetTargetExpanded(false);
                            RenderFrame();
                            return 0;

                        case kHitMediaPrev:
                            EnqueueWorkerCommand(WorkerCmdType::MediaPrev);
                            return 0;
                        case kHitMediaPlayPause:
                            EnqueueWorkerCommand(WorkerCmdType::MediaPlayPause);
                            return 0;
                        case kHitMediaNext:
                            EnqueueWorkerCommand(WorkerCmdType::MediaNext);
                            return 0;
                        case kHitMediaSeek:
                            if (m_mediaSeekRect.right > m_mediaSeekRect.left) {
                                float ratio = std::clamp((x - m_mediaSeekRect.left) /
                                    (m_mediaSeekRect.right - m_mediaSeekRect.left), 0.0f, 1.0f);
                                EnqueueWorkerCommand(WorkerCmdType::MediaSeek, ratio);
                            }
                            return 0;

                        case kHitAudioOutSwitch:
                            EnqueueWorkerCommand(WorkerCmdType::AudioCycleOutput);
                            ShowToast(L"Switched speaker");
                            return 0;
                        case kHitAudioInSwitch:
                            EnqueueWorkerCommand(WorkerCmdType::AudioCycleInput);
                            ShowToast(L"Switched microphone");
                            return 0;

                        case kHitShelfAdd:
                            HandleAddShelfButton();
                            return 0;
                        case kHitShelfClear:
                            m_shelfFiles.clear();
                            SaveLinesToDataFile(L"shelf.txt", m_shelfFiles);
                            m_shelfScroll = 0;
                            ShowToast(L"File shelf cleared");
                            return 0;
                        case kHitShelfItem:
                            if (CopyFileToClipboard(hit->payload)) {
                                ShowToast(L"File copied! Press Ctrl+V");
                            }
                            return 0;
                        case kHitShelfOpen:
                            if (!hit->payload.empty()) {
                                ShellExecuteW(nullptr, L"open", hit->payload.c_str(),
                                              nullptr, nullptr, SW_SHOWNORMAL);
                            }
                            return 0;
                        case kHitShelfDel:
                            if (hit->extraA >= 0 && hit->extraA < static_cast<int>(m_shelfFiles.size())) {
                                m_shelfFiles.erase(m_shelfFiles.begin() + hit->extraA);
                                SaveLinesToDataFile(L"shelf.txt", m_shelfFiles);
                                RenderFrame();
                            }
                            return 0;
                        case kHitClipClear:
                            m_clipHistory.clear();
                            m_clipScroll = 0;
                            ShowToast(L"Clipboard cleared");
                            return 0;
                        case kHitClipItem:
                            if (CopyTextToClipboard(hit->payload)) {
                                ShowToast(L"Copied to clipboard!");
                            }
                            return 0;

                        case kHitCalPrevMonth:
                            if (--m_calViewMonth < 1) { m_calViewMonth = 12; --m_calViewYear; }
                            RenderFrame();
                            return 0;
                        case kHitCalNextMonth:
                            if (++m_calViewMonth > 12) { m_calViewMonth = 1; ++m_calViewYear; }
                            RenderFrame();
                            return 0;
                        case kHitCalToday: {
                            SYSTEMTIME st{};
                            GetLocalTime(&st);
                            m_calViewYear = m_calSelYear = st.wYear;
                            m_calViewMonth = m_calSelMonth = st.wMonth;
                            m_calSelDay = st.wDay;
                            m_calScroll = 0;
                            RenderFrame();
                            return 0;
                        }
                        case kHitCalPasteIcs:
                            HandlePasteIcsFromClipboard();
                            return 0;
                        case kHitCalClearIcs:
                            SaveLinesToDataFile(L"ics_urls.txt", {});
                            m_hasPastedIcs = false;
                            ShowToast(L"Cleared pasted ICS URLs", 1800);
                            EnqueueWorkerCommand(WorkerCmdType::CalendarSyncNow);
                            return 0;
                        case kHitCalSync:
                            ShowToast(m_uiCalendar.hasUrls ? L"Syncing calendar..." : L"No URL — click Paste ICS", 1800);
                            EnqueueWorkerCommand(WorkerCmdType::CalendarSyncNow);
                            return 0;
                        case kHitCalDay:
                            m_calSelYear = hit->extraA;
                            m_calSelMonth = hit->extraB;
                            m_calSelDay = hit->extraC;
                            m_calScroll = 0;
                            RenderFrame();
                            return 0;
                        case kHitCalJoin:
                            if (Ics::IsAllowedMeetingUrl(hit->payload)) {
                                ShellExecuteW(nullptr, L"open", hit->payload.c_str(),
                                              nullptr, nullptr, SW_SHOWNORMAL);
                            }
                            return 0;

                        case kHitSysToggleStyle:
                            m_activeStyle = (m_activeStyle == NotchStyle::Notch)
                                ? NotchStyle::Capsule : NotchStyle::Notch;
                            TriggerShapePulse();
                            RenderFrame();
                            return 0;
                        case kHitSysCycleTheme:
                            if (m_activeTheme == AcrylicThemeId::Liquid) m_activeTheme = AcrylicThemeId::Smoke;
                            else if (m_activeTheme == AcrylicThemeId::Smoke) m_activeTheme = AcrylicThemeId::Obsidian;
                            else if (m_activeTheme == AcrylicThemeId::Obsidian) m_activeTheme = AcrylicThemeId::Frost;
                            else m_activeTheme = AcrylicThemeId::Liquid;
                            ConfigureWindowBackdrop();
                            RebuildBlurBrush();
                            ShowToast(m_activeTheme == AcrylicThemeId::Liquid ? L"Theme: Liquid Glass"
                                    : m_activeTheme == AcrylicThemeId::Smoke ? L"Theme: Acrylic Smoke"
                                    : m_activeTheme == AcrylicThemeId::Obsidian ? L"Theme: Obsidian"
                                    : L"Theme: Acrylic Frost", 1300);
                            return 0;
                        case kHitSysCycleBlur:
                            if (m_activeBlur < 1.0f) m_activeBlur = 18.0f;
                            else if (m_activeBlur < 24.0f) m_activeBlur = 28.0f;
                            else if (m_activeBlur < 34.0f) m_activeBlur = 36.0f;
                            else if (m_activeBlur < 44.0f) m_activeBlur = 48.0f;
                            else m_activeBlur = 0.0f;
                            RebuildBlurBrush();
                            RenderFrame();
                            return 0;
                    }
                }

                // Background click toggles expand/pin
                if (m_targetExpand < 0.5f) {
                    m_pinned = true;
                    SetTargetExpanded(true);
                } else {
                    m_pinned = false;
                    SetTargetExpanded(false);
                }
                return 0;
            }

            case WM_RBUTTONUP: {
                m_activeStyle = (m_activeStyle == NotchStyle::Notch)
                    ? NotchStyle::Capsule : NotchStyle::Notch;
                TriggerShapePulse();
                RenderFrame();
                return 0;
            }

            case WM_DROPFILES: {
                HDROP hDrop = reinterpret_cast<HDROP>(wParam);
                UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
                UINT added = 0;
                for (UINT i = 0; i < count && i < 12; ++i) {
                    wchar_t pathBuf[MAX_PATH]{};
                    if (DragQueryFileW(hDrop, i, pathBuf, ARRAYSIZE(pathBuf)) > 0) {
                        AddShelfFilePath(pathBuf);
                        ++added;
                    }
                }
                DragFinish(hDrop);
                if (added > 0) {
                    m_pinned = true;
                    SetTargetExpanded(true);
                    SwitchTab(ActiveTab::Shelf);
                    ShowToast(L"Dropped to File Shelf!");
                }
                return 0;
            }

            case WM_CLIPBOARDUPDATE: {
                CaptureClipboardText();
                if (m_activeTab == ActiveTab::Shelf && m_targetExpand > 0.5f &&
                    !m_animActive.load(std::memory_order_acquire)) {
                    RenderFrame();
                }
                return 0;
            }

            case WM_MOUSEWHEEL: {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                int dir = (delta > 0) ? -1 : 1;
                if (m_targetExpand > 0.5f && m_activeTab == ActiveTab::Shelf) {
                    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ScreenToClient(m_hwnd, &pt);
                    D2D1_POINT_2F cPt = ClientToCanvas(pt.x, pt.y);
                    if (cPt.x < m_winW * 0.5f) m_shelfScroll = std::max(0, m_shelfScroll + dir);
                    else m_clipScroll = std::max(0, m_clipScroll + dir);
                    RenderFrame();
                    return 0;
                }
                if (m_targetExpand > 0.5f && m_activeTab == ActiveTab::Calendar) {
                    m_calScroll = std::max(0, m_calScroll + dir);
                    RenderFrame();
                    return 0;
                }
                float step = (delta > 0) ? 0.04f : -0.04f;
                m_uiAudio.outputVolume = std::clamp(m_uiAudio.outputVolume + step, 0.0f, 1.0f);
                m_volHudUntilMs = GetTickCount64() + 1400;
                EnqueueWorkerCommand(WorkerCmdType::AudioAdjustOutputVol, step);
                RenderFrame();
                return 0;
            }

            case WM_APP_VSYNC: {
                m_vsyncPosted.store(false);
                if (m_animActive.load()) {
                    StepAnimation();
                }
                return 0;
            }

            case WM_APP_DATA_UPDATED: {
                SyncUiDataFromGlobals();
                UpdateEqualizerTimer();
                if (!m_animActive.load() && !m_hiddenForFullscreen) {
                    RenderFrame();
                }
                return 0;
            }

            case WM_TIMER: {
                if (wParam == kTimerEqualizer) {
                    if (!m_hiddenForFullscreen && !m_animActive.load() &&
                        m_uiMedia.isPlaying && m_widthPos < 0.35f) {
                        RenderFrame();
                    } else {
                        UpdateEqualizerTimer();
                    }
                } else if (wParam == kTimerClock) {
                    RefreshClockStrings();
                    CheckFullscreenHide();
                    if (!m_hiddenForFullscreen && !m_animActive.load()) {
                        RenderFrame();
                    }
                } else if (wParam == kTimerCollapseDelay) {
                    KillTimer(m_hwnd, kTimerCollapseDelay);
                    if (!m_trackingMouse && !m_pinned && m_draggingSlider == 0) {
                        SetTargetExpanded(false);
                    }
                }
                return 0;
            }

            case WM_DWMCOMPOSITIONCHANGED:
            case WM_SETTINGCHANGE: {
                ConfigureWindowBackdrop();
                RenderFrame();
                return 0;
            }

            case WM_DISPLAYCHANGE:
            case WM_DPICHANGED: {
                UpdateWindowGeometry(true);
                RenderFrame();
                return 0;
            }

            case WM_APP_RELOAD_SETTINGS: {
                ReloadSettings();
                SignalWorkerWake();
                SignalCalendarWake();
                return 0;
            }

            case WM_CLOSE: {
                PostQuitMessage(0);
                return 0;
            }
        }
        return DefWindowProcW(m_hwnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        NotchOverlay* self = nullptr;
        if (msg == WM_NCCREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            self = reinterpret_cast<NotchOverlay*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
            self->m_hwnd = hwnd;
        } else {
            self = reinterpret_cast<NotchOverlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        }
        return self ? self->HandleMessage(msg, wParam, lParam)
                    : DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    ModSettings m_settings{};
    NotchStyle m_activeStyle = NotchStyle::Capsule;
    AcrylicThemeId m_activeTheme = AcrylicThemeId::Liquid;
    ActiveTab m_activeTab = ActiveTab::Media;
    float m_activeBlur = 36.0f;

    HWND m_hwnd = nullptr;
    float m_scale = 1.0f;
    int m_winX = 0, m_winY = 0, m_winW = 0, m_winH = 0;
    int m_viewLeft = 0, m_viewTop = 0;
    int m_surfaceW = 0, m_surfaceH = 0;
    RECT m_lastViewport{};

    float m_widthPos = 0.0f, m_widthVel = 0.0f;
    float m_heightPos = 0.0f, m_heightVel = 0.0f;
    float m_targetExpand = 0.0f;
    bool m_tabPillInit = false;
    float m_tabPillX = 0.0f, m_tabPillVelX = 0.0f, m_tabPillTargetX = 0.0f;
    float m_tabPillW = 0.0f, m_tabPillVelW = 0.0f, m_tabPillTargetW = 0.0f;
    float m_tabTrans = 1.0f;
    int m_tabSlideDir = 1;
    LARGE_INTEGER m_qpcFreq{};
    LARGE_INTEGER m_lastQpc{};

    HANDLE m_vsyncThread = nullptr;
    HANDLE m_vsyncWakeEvent = nullptr;
    std::atomic<bool> m_vsyncStop{false};
    std::atomic<bool> m_animActive{false};
    std::atomic<bool> m_vsyncPosted{false};

    bool m_trackingMouse = false;
    bool m_pinned = false;
    bool m_hiddenForFullscreen = false;
    bool m_eqTimerRunning = false;
    bool m_dragHoverFiles = false;
    bool m_draggingOutFile = false;
    bool m_pendingDragActive = false;
    float m_pendingDragX = 0.0f;
    float m_pendingDragY = 0.0f;
    std::wstring m_pendingDragPath;
    NotchDropTarget* m_dropTarget = nullptr;
    int m_hoverHitId = kHitNone;
    int m_draggingSlider = 0;
    ULONGLONG m_volHudUntilMs = 0;
    std::wstring m_toastText;
    ULONGLONG m_toastUntilMs = 0;

    int m_calViewYear = 2026, m_calViewMonth = 1;
    int m_calSelYear = 2026, m_calSelMonth = 1, m_calSelDay = 1;
    int m_calScroll = 0;
    int m_shelfScroll = 0;
    int m_clipScroll = 0;
    bool m_ignoreNextClipboard = false;
    bool m_clipListenerActive = false;
    bool m_hasPastedIcs = false;
    std::vector<std::wstring> m_shelfFiles;
    std::vector<std::wstring> m_clipHistory;

    D2D1_RECT_F m_outSliderRect{};
    D2D1_RECT_F m_inSliderRect{};
    D2D1_RECT_F m_mediaSeekRect{};
    std::vector<HitRegion> m_hits;

    wchar_t m_cachedTime[16]{};
    wchar_t m_cachedDate[64]{};

    MediaSnapshot m_uiMedia{};
    AudioSnapshot m_uiAudio{};
    CalendarSnapshot m_uiCalendar{};
    SystemSnapshot m_uiSystem{};

    uint32_t m_decodedArtVersion = 0;
    winrt::com_ptr<IWICImagingFactory> m_wicFactory;
    winrt::com_ptr<ID2D1Bitmap> m_artBitmap;

    winrt::Windows::Foundation::IUnknown m_dqController{nullptr};
    winrt::Windows::UI::Composition::Compositor m_compositor{nullptr};
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget m_target{nullptr};
    winrt::Windows::UI::Composition::ContainerVisual m_rootVisual{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual m_backdropVisual{nullptr};
    winrt::Windows::UI::Composition::SpriteVisual m_overlayVisual{nullptr};
    winrt::Windows::UI::Composition::CompositionBackdropBrush m_backdropBrush{nullptr};
    winrt::Windows::UI::Composition::CompositionEffectBrush m_blurBrush{nullptr};
    winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry m_roundedGeom{nullptr};
    winrt::Windows::UI::Composition::CompositionPathGeometry m_pathGeom{nullptr};
    winrt::Windows::UI::Composition::CompositionGeometricClip m_clip{nullptr};
    winrt::Windows::UI::Composition::CompositionGraphicsDevice m_compGraphics{nullptr};
    winrt::Windows::UI::Composition::CompositionDrawingSurface m_drawingSurface{nullptr};
    winrt::Windows::UI::Composition::CompositionSurfaceBrush m_surfaceBrush{nullptr};

    winrt::com_ptr<ID3D11Device> m_d3dDevice;
    winrt::com_ptr<ID2D1Factory1> m_d2dFactory;
    winrt::com_ptr<ID2D1Device> m_d2dDevice;
    winrt::com_ptr<IDWriteFactory> m_dwriteFactory;
    winrt::com_ptr<IDWriteTextFormat> m_fmtCompact;
    winrt::com_ptr<IDWriteTextFormat> m_fmtSmall;
    winrt::com_ptr<IDWriteTextFormat> m_fmtSmallBold;
    winrt::com_ptr<IDWriteTextFormat> m_fmtBodyBold;
    winrt::com_ptr<IDWriteTextFormat> m_fmtTitle;
    winrt::com_ptr<IDWriteTextFormat> m_fmtCalDay;
};

void AbortActiveHttpRequest() {
    HINTERNET toClose = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        toClose = g_activeHttpSession;
        g_activeHttpSession = nullptr;
    }
    if (toClose) {
        WinHttpCloseHandle(toClose);
    }
}

DWORD WINAPI OverlayThreadProc(LPVOID param) {
    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(param);

    // OleInitialize (STA + OLE Drag & Drop for RegisterDragDrop)
    HRESULT hrOle = OleInitialize(nullptr);
    if (FAILED(hrOle) && hrOle != RPC_E_CHANGED_MODE) return 1;

    // Auto-reset events prevent lost-wakeup races
    HANDLE workerEv = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    HANDLE calEv = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    g_workerWakeEvent.store(workerEv);
    g_calWakeEvent.store(calEv);

    g_workerThread = CreateThread(nullptr, 0, BackendWorkerProc, nullptr, 0, nullptr);
    g_calThread = CreateThread(nullptr, 0, CalendarSyncProc, nullptr, 0, nullptr);

    {
        NotchOverlay overlay;
        if (overlay.Init(hInst) && !g_stopRequested.load()) {
            Wh_Log(L"Dynamic Notch v%s ready!", WH_MOD_VERSION);
            overlay.RunMessageLoop();
        }
        overlay.Shutdown();
    }

    g_stopRequested.store(true);
    AbortActiveHttpRequest();
    SignalWorkerWake();
    SignalCalendarWake();

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_calThread) {
        WaitForSingleObject(g_calThread, INFINITE);
        CloseHandle(g_calThread);
        g_calThread = nullptr;
    }

    g_workerWakeEvent.store(nullptr);
    g_calWakeEvent.store(nullptr);
    if (workerEv) CloseHandle(workerEv);
    if (calEv) CloseHandle(calEv);

    UnregisterClassW(kWindowClassName, hInst);
    if (SUCCEEDED(hrOle)) OleUninitialize();
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    Wh_Log(L"Dynamic Notch v%s: Init", WH_MOD_VERSION);
    g_stopRequested.store(false);
    g_audioDirty.store(true);
    g_mediaDirty.store(true);
    g_notchExpanded.store(false);
    LoadModSettings();

    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&WhTool_ModInit),
        &hMod);

    g_uiThread = CreateThread(nullptr, 0, OverlayThreadProc, hMod, 0, nullptr);
    if (!g_uiThread) return FALSE;
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Dynamic Notch: SettingsChanged");
    LoadModSettings();
    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"Dynamic Notch: Uninit");
    g_stopRequested.store(true);
    AbortActiveHttpRequest();

    HWND hwnd = g_hwnd.load();
    if (hwnd) {
        HWND popup = GetLastActivePopup(hwnd);
        if (popup && popup != hwnd) {
            PostMessageW(popup, WM_CLOSE, 0, 0);
        }
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    SignalWorkerWake();
    SignalCalendarWake();
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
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
