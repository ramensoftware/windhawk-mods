// ==WindhawkMod==
// @id              dynamic-notch
// @name            Dynamic Notch
// @description     Rounded Acrylic Dynamic Notch & Capsule overlay with VSync spring motion, Media, Audio, Calendar, and System Monitor
// @version         1.0.0
// @author          Zizie
// @github          https://github.com/Conk999
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -luser32 -lgdi32 -ldwmapi -lcoremessaging -ld3d11 -ld2d1 -ldwrite -lole32 -loleaut32 -lruntimeobject -lwindowsapp -lshcore -lwinhttp -lwindowscodecs -lshell32 -lpropsys
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Notch

A native Windows 11 Dynamic Notch / Dynamic Island overlay running inside
`explorer.exe` with hardware-accelerated rounded Acrylic Gaussian blur
(`Windows.UI.Composition` + `Direct2D`) and DWM VSync-locked spring physics.

## Features
- **True Rounded Acrylic Glass**: Real desktop Gaussian blur clipped with
  pixel-exact `CompositionGeometricClip` (floating Capsule pill or top-attached
  curved Notch with no boxy blur edges).
- **Acrylic Themes**: **Acrylic Smoke** (dark smoked glass), **Acrylic
  Obsidian**, and **Acrylic Frost** (light frosted glass), with live blur and
  tint opacity settings.
- **VSync Spring Motion**: Locked 1:1 to your monitor refresh rate
  (60/120/144/165/240Hz) with dual-axis spring physics and zero idle CPU usage.
- **Media (SMTC)**: Live now-playing title, artist, album art, timeline
  progress bar, animated compact equalizer, and Prev / Play-Pause / Next
  controls.
- **Audio (Input & Output + Mute / Deafen)**: Switch default Speaker &
  Microphone directly from the notch, drag live volume sliders (or scroll the
  mouse wheel on the compact pill), and toggle **Mute Mic** & Discord-style
  **Deafen**.
- **Calendar & Schedule (ICS / Google Calendar)**: Side-by-side monthly
  calendar and daily agenda with recurring event (`RRULE` + `EXDATE`) support
  and clickable **Join** buttons for Google Meet, Zoom, and Teams links.
- **System Monitor**: Live CPU, RAM, and Battery status plus quick
  **Capsule / Notch** and **Theme** toggles.

## Adding Google Calendar (ICS)
1. Open Google Calendar -> **Settings** -> pick your calendar -> **Integrate
   calendar**.
2. Copy the **Secret address in iCal format**
   (`https://calendar.google.com/calendar/ical/.../basic.ics`).
3. Paste it into **ICS Calendar URLs** in this mod's Windhawk Settings
   (supports multiple URLs, `webcal://`, and local `.ics` file paths).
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
- theme: smoke
  $name: Acrylic theme
  $options:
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
- blurAmount: 26
  $name: Acrylic blur strength (sigma)
  $description: Gaussian blur radius (0 to 60).
- tintOpacity: 58
  $name: Glass tint opacity (%)
  $description: Frosted glass tint opacity (15 to 95).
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
#include <dwmapi.h>
#include <dispatcherqueue.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include <wincodec.h>
#include <shellscalingapi.h>
#include <shellapi.h>
#include <winhttp.h>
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
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <fstream>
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
constexpr GUID kClsidMMDeviceEnumerator = {
    0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
constexpr GUID kIidIMMDeviceEnumerator = {
    0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
constexpr GUID kIidIAudioEndpointVolume = {
    0x5cdf2c82, 0x841e, 0x4546, {0x97, 0x22, 0x0c, 0xf7, 0x40, 0x78, 0x22, 0x9a}};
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
    Smoke = 0,
    Obsidian = 1,
    Frost = 2,
};

enum class AnimationFeel {
    Spring = 0,
    Smooth = 1,
    Snappy = 2,
};

enum class ActiveTab {
    Media = 0,
    Audio = 1,
    Calendar = 2,
    System = 3,
};

struct ThemePalette {
    D2D1_COLOR_F glassTop;
    D2D1_COLOR_F glassBottom;
    D2D1_COLOR_F border;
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
};

ThemePalette GetThemePalette(AcrylicThemeId theme, float tintOpacity) {
    ThemePalette p{};
    float topA = std::clamp(tintOpacity + 0.08f, 0.15f, 0.96f);
    float botA = std::clamp(tintOpacity, 0.15f, 0.94f);

    if (theme == AcrylicThemeId::Frost) {
        p.isLight = true;
        p.glassTop = D2D1::ColorF(0.95f, 0.96f, 0.99f, std::min(0.92f, topA + 0.08f));
        p.glassBottom = D2D1::ColorF(0.88f, 0.90f, 0.95f, std::min(0.88f, botA + 0.05f));
        p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.65f);
        p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.44f);
        p.cardBorder = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.10f);
        p.pillBg = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.07f);
        p.pillHover = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.13f);
        p.pillActive = D2D1::ColorF(0.14f, 0.46f, 0.92f, 0.22f);
        p.textPrimary = D2D1::ColorF(0.08f, 0.10f, 0.14f, 0.96f);
        p.textSecondary = D2D1::ColorF(0.22f, 0.25f, 0.32f, 0.85f);
        p.textMuted = D2D1::ColorF(0.36f, 0.40f, 0.48f, 0.72f);
        p.accent = D2D1::ColorF(0.11f, 0.47f, 0.92f, 1.0f);
        p.accentSoft = D2D1::ColorF(0.11f, 0.47f, 0.92f, 0.20f);
        p.danger = D2D1::ColorF(0.86f, 0.20f, 0.24f, 1.0f);
        p.dangerBg = D2D1::ColorF(0.88f, 0.22f, 0.26f, 0.18f);
        p.sliderTrack = D2D1::ColorF(0.08f, 0.10f, 0.15f, 0.14f);
        return p;
    }

    if (theme == AcrylicThemeId::Obsidian) {
        p.isLight = false;
        p.glassTop = D2D1::ColorF(0.08f, 0.09f, 0.11f, std::min(0.96f, topA + 0.12f));
        p.glassBottom = D2D1::ColorF(0.03f, 0.03f, 0.05f, std::min(0.95f, botA + 0.12f));
        p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f);
        p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.055f);
        p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.09f);
        p.pillBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f);
        p.pillHover = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f);
        p.pillActive = D2D1::ColorF(0.30f, 0.68f, 1.0f, 0.28f);
        p.textPrimary = D2D1::ColorF(0.98f, 0.98f, 1.0f, 0.98f);
        p.textSecondary = D2D1::ColorF(0.80f, 0.83f, 0.90f, 0.84f);
        p.textMuted = D2D1::ColorF(0.60f, 0.64f, 0.72f, 0.70f);
        p.accent = D2D1::ColorF(0.36f, 0.76f, 1.0f, 1.0f);
        p.accentSoft = D2D1::ColorF(0.36f, 0.76f, 1.0f, 0.24f);
        p.danger = D2D1::ColorF(1.0f, 0.36f, 0.38f, 1.0f);
        p.dangerBg = D2D1::ColorF(0.95f, 0.24f, 0.28f, 0.28f);
        p.sliderTrack = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f);
        return p;
    }

    // Default: Acrylic Smoke (Windows 11 Notepad smoked dark glass)
    p.isLight = false;
    p.glassTop = D2D1::ColorF(0.18f, 0.19f, 0.23f, topA);
    p.glassBottom = D2D1::ColorF(0.09f, 0.10f, 0.13f, botA);
    p.border = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.20f);
    p.cardBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.075f);
    p.cardBorder = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
    p.pillBg = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f);
    p.pillHover = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.19f);
    p.pillActive = D2D1::ColorF(0.30f, 0.78f, 0.64f, 0.28f);
    p.textPrimary = D2D1::ColorF(0.97f, 0.98f, 1.0f, 0.97f);
    p.textSecondary = D2D1::ColorF(0.82f, 0.85f, 0.92f, 0.84f);
    p.textMuted = D2D1::ColorF(0.66f, 0.70f, 0.78f, 0.70f);
    p.accent = D2D1::ColorF(0.32f, 0.86f, 0.66f, 1.0f);
    p.accentSoft = D2D1::ColorF(0.32f, 0.86f, 0.66f, 0.24f);
    p.danger = D2D1::ColorF(1.0f, 0.38f, 0.40f, 1.0f);
    p.dangerBg = D2D1::ColorF(0.95f, 0.24f, 0.28f, 0.30f);
    p.sliderTrack = D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.18f);
    return p;
}

struct ModSettings {
    NotchStyle style = NotchStyle::Capsule;
    AcrylicThemeId theme = AcrylicThemeId::Smoke;
    AnimationFeel animFeel = AnimationFeel::Spring;
    float animSpeed = 1.0f;
    int compactWidth = 224;
    int compactHeight = 34;
    int expandedWidth = 456;
    int expandedHeight = 216;
    int topOffset = 8;
    float blurAmount = 26.0f;
    float tintOpacity = 0.58f;
    bool expandOnHover = true;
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
};

enum class WorkerCmdType {
    MediaPlayPause,
    MediaPrev,
    MediaNext,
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

std::mutex g_settingsMutex;
ModSettings g_settings;

std::mutex g_dataMutex;
MediaSnapshot g_mediaData;
AudioSnapshot g_audioData;
CalendarSnapshot g_calendarData;
SystemSnapshot g_systemData;

std::mutex g_cmdMutex;
std::deque<WorkerCommand> g_cmdQueue;
HANDLE g_workerWakeEvent = nullptr;

std::atomic<bool> g_stopRequested{false};
std::atomic<HWND> g_hwnd{nullptr};
HANDLE g_uiThread = nullptr;
HANDLE g_workerThread = nullptr;

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void EnqueueWorkerCommand(WorkerCmdType type, float value = 0.0f) {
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
    if (g_workerWakeEvent) {
        SetEvent(g_workerWakeEvent);
    }
}

void NotifyUiDataUpdated() {
    HWND hwnd = g_hwnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_DATA_UPDATED, 0, 0);
    }
}

void LoadModSettings() {
    ModSettings s;
    auto readStr = [](PCWSTR name) -> std::wstring {
        PCWSTR raw = Wh_GetStringSetting(name);
        std::wstring out = raw ? raw : L"";
        Wh_FreeStringSetting(raw);
        return out;
    };

    std::wstring styleStr = readStr(L"style");
    s.style = (_wcsicmp(styleStr.c_str(), L"notch") == 0) ? NotchStyle::Notch : NotchStyle::Capsule;

    std::wstring themeStr = readStr(L"theme");
    if (_wcsicmp(themeStr.c_str(), L"obsidian") == 0) s.theme = AcrylicThemeId::Obsidian;
    else if (_wcsicmp(themeStr.c_str(), L"frost") == 0) s.theme = AcrylicThemeId::Frost;
    else s.theme = AcrylicThemeId::Smoke;

    std::wstring animStr = readStr(L"animationFeel");
    if (_wcsicmp(animStr.c_str(), L"smooth") == 0) s.animFeel = AnimationFeel::Smooth;
    else if (_wcsicmp(animStr.c_str(), L"snappy") == 0) s.animFeel = AnimationFeel::Snappy;
    else s.animFeel = AnimationFeel::Spring;

    s.animSpeed = static_cast<float>(std::clamp(Wh_GetIntSetting(L"animationSpeed"), 50, 200)) / 100.0f;
    s.compactWidth = std::clamp(Wh_GetIntSetting(L"compactWidth"), 140, 420);
    s.compactHeight = std::clamp(Wh_GetIntSetting(L"compactHeight"), 26, 56);
    s.expandedWidth = std::clamp(Wh_GetIntSetting(L"expandedWidth"), 360, 680);
    s.expandedHeight = std::clamp(Wh_GetIntSetting(L"expandedHeight"), 184, 340);
    s.topOffset = std::clamp(Wh_GetIntSetting(L"topOffset"), 0, 40);
    s.blurAmount = static_cast<float>(std::clamp(Wh_GetIntSetting(L"blurAmount"), 0, 60));
    s.tintOpacity = static_cast<float>(std::clamp(Wh_GetIntSetting(L"tintOpacity"), 15, 95)) / 100.0f;
    s.expandOnHover = Wh_GetIntSetting(L"expandOnHover") != 0;
    s.hideOnFullscreen = Wh_GetIntSetting(L"hideOnFullscreen") != 0;
    s.calendarSyncMinutes = std::clamp(Wh_GetIntSetting(L"calendarSyncMinutes"), 1, 120);

    for (int i = 0; i < 16; ++i) {
        PCWSTR url = Wh_GetStringSetting(L"icsUrls[%d]", i);
        if (!url) break;
        std::wstring u = url;
        Wh_FreeStringSetting(url);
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
// Backend Module 1: CoreAudio Input/Output + Mute & Deafen
// ============================================================================

class AudioController {
public:
    void Poll(AudioSnapshot& out) {
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        HRESULT hr = CoCreateInstance(
            kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
            kIidIMMDeviceEnumerator, enumerator.put_void());
        if (FAILED(hr) || !enumerator) return;

        out.outputDevices = EnumerateDevices(enumerator.get(), eRender);
        out.inputDevices = EnumerateDevices(enumerator.get(), eCapture);

        ReadDefaultEndpoint(enumerator.get(), eRender,
                            out.defaultOutputId, out.defaultOutputName,
                            out.outputVolume, out.outputMuted);
        ReadDefaultEndpoint(enumerator.get(), eCapture,
                            out.defaultInputId, out.defaultInputName,
                            out.inputVolume, out.inputMuted);

        // Keep deafened state coherent with actual Windows mute states
        if (m_deafened && (!out.outputMuted || !out.inputMuted)) {
            m_deafened = false;
        }
        out.deafened = m_deafened;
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
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                    kIidIMMDeviceEnumerator, enumerator.put_void())) || !enumerator) {
            return;
        }
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) return;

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
                                    bool& outMuted) {
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) {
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
        }
    }

    static void SetEndpointMute(EDataFlow flow, bool mute) {
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                    kIidIMMDeviceEnumerator, enumerator.put_void())) || !enumerator) {
            return;
        }
        winrt::com_ptr<IMMDevice> dev;
        if (FAILED(enumerator->GetDefaultAudioEndpoint(flow, eConsole, dev.put())) || !dev) return;

        winrt::com_ptr<IAudioEndpointVolume> vol;
        if (SUCCEEDED(dev->Activate(kIidIAudioEndpointVolume, CLSCTX_ALL, nullptr, vol.put_void())) && vol) {
            vol->SetMute(mute ? TRUE : FALSE, nullptr);
        }
    }

    bool m_deafened = false;
    bool m_preDeafenMicMuted = false;
};

// ============================================================================
// Backend Module 2: SMTC Media Controller (WinRT MTA)
// ============================================================================

class MediaController {
public:
    void Poll(MediaSnapshot& out) {
        try {
            if (!m_manager) {
                m_manager = winrt::Windows::Media::Control::
                    GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            }
            if (!m_manager) {
                out.hasSession = false;
                out.isPlaying = false;
                return;
            }

            auto session = PickActiveSession();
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

            auto props = session.TryGetMediaPropertiesAsync().get();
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
            m_manager = nullptr;
        }
    }

    void ExecuteCommand(WorkerCmdType cmd) {
        try {
            if (!m_manager) {
                m_manager = winrt::Windows::Media::Control::
                    GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
            }
            auto session = PickActiveSession();
            if (!session) return;
            if (cmd == WorkerCmdType::MediaPlayPause) {
                session.TryTogglePlayPauseAsync().get();
            } else if (cmd == WorkerCmdType::MediaPrev) {
                session.TrySkipPreviousAsync().get();
            } else if (cmd == WorkerCmdType::MediaNext) {
                session.TrySkipNextAsync().get();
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
        // Check if another session is actively playing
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
            auto stream = thumbRef.OpenReadAsync().get();
            if (!stream) return;
            uint64_t sz = stream.Size();
            if (sz == 0 || sz > 4 * 1024 * 1024) return;
            winrt::Windows::Storage::Streams::DataReader reader(stream);
            uint32_t loaded = reader.LoadAsync(static_cast<uint32_t>(sz)).get();
            if (loaded == 0) return;
            outBytes.resize(loaded);
            reader.ReadBytes(outBytes);
            reader.DetachStream();
        } catch (...) {
            outBytes.clear();
        }
    }

    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager m_manager{nullptr};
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
        // Walk back to https:// if matched zoom.us/j/
        size_t start = pos;
        if (strncmp(pat, "https://", 8) != 0) {
            size_t httpPos = text.rfind("https://", pos);
            if (httpPos != std::string::npos && pos - httpPos < 40) {
                start = httpPos;
            }
        }
        size_t end = start;
        while (end < text.size()) {
            unsigned char c = static_cast<unsigned char>(text[end]);
            if (c <= 32 || c == '"' || c == '\'' || c == '<' || c == '>' || c == ')' || c == ']') break;
            ++end;
        }
        if (end > start + 10) {
            return Utf8ToWide(text.substr(start, end - start));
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
    std::wstring url = rawUrl;
    if (_wcsnicmp(url.c_str(), L"webcal://", 9) == 0) {
        url = L"https://" + url.substr(9);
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

    HINTERNET hSession = WinHttpOpen(
        L"WindhawkDynamicNotch/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return "";

    WinHttpSetTimeouts(hSession, 6000, 6000, 6000, 10000);
    HINTERNET hConnect = WinHttpConnect(hSession, host, uc.nPort, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return "";
    }

    DWORD flags = (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect, L"GET", path, nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    std::string body;
    if (hRequest) {
        if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                               WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
            WinHttpReceiveResponse(hRequest, nullptr)) {
            DWORD statusCode = 0;
            DWORD sz = sizeof(statusCode);
            WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &sz, WINHTTP_NO_HEADER_INDEX);
            if (statusCode >= 200 && statusCode < 300) {
                DWORD avail = 0;
                while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0 && body.size() < 4 * 1024 * 1024) {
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
    WinHttpCloseHandle(hSession);
    return body;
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
        if (freq == "DAILY") {
            int64_t step = static_cast<int64_t>(interval) * 86400;
            for (int64_t cur = startSec; cur <= untilSec && emitted < maxCount; cur += step) {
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
            for (int w = 0; w < 260 && emitted < maxCount; w += interval) {
                int64_t baseWeek = weekMonSec + static_cast<int64_t>(w) * 7 * 86400;
                if (baseWeek > untilSec + 7 * 86400) break;
                for (int wd : byDays) {
                    int64_t cand = baseWeek + static_cast<int64_t>(wd) * 86400;
                    if (cand < startSec) continue;
                    if (cand > untilSec || emitted >= maxCount) break;
                    emitInstance(cand);
                    ++emitted;
                }
            }
        } else if (freq == "MONTHLY") {
            for (int m = 0; m < 60 && emitted < maxCount; m += interval) {
                int totalM = (startSt.wYear * 12 + (startSt.wMonth - 1)) + m;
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
        std::string raw;
        if (_wcsnicmp(u.c_str(), L"http://", 7) == 0 ||
            _wcsnicmp(u.c_str(), L"https://", 8) == 0 ||
            _wcsnicmp(u.c_str(), L"webcal://", 9) == 0) {
            raw = DownloadHttps(u);
        } else {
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

        // Battery
        SYSTEM_POWER_STATUS sps{};
        if (GetSystemPowerStatus(&sps)) {
            out.onAcPower = (sps.ACLineStatus == 1);
            if (sps.BatteryFlag == 128 || sps.BatteryLifePercent == 255) {
                out.batteryPercent = -1;
                out.batteryCharging = false;
            } else {
                out.batteryPercent = static_cast<int>(sps.BatteryLifePercent);
                out.batteryCharging = ((sps.BatteryFlag & 8) != 0);
            }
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
};

// ============================================================================
// Background MTA Worker Thread (SMTC + CoreAudio + Calendar ICS + System)
// ============================================================================

DWORD WINAPI BackendWorkerProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    AudioController audio;
    MediaController media;
    SystemMonitor sysMon;

    AudioSnapshot localAudio{};
    MediaSnapshot localMedia{};
    CalendarSnapshot localCal{};
    SystemSnapshot localSys{};

    ULONGLONG lastAudioPoll = 0;
    ULONGLONG lastMediaPoll = 0;
    ULONGLONG lastSysPoll = 0;
    ULONGLONG lastCalSync = 0;
    bool initialCalSynced = false;
    std::vector<std::wstring> lastIcsUrls;

    while (!g_stopRequested.load(std::memory_order_acquire)) {
        // 1. Drain any pending UI commands immediately
        std::deque<WorkerCommand> cmds;
        {
            std::lock_guard<std::mutex> lock(g_cmdMutex);
            cmds.swap(g_cmdQueue);
        }

        bool needCalSyncNow = false;
        bool updated = false;

        for (auto const& c : cmds) {
            switch (c.type) {
                case WorkerCmdType::MediaPlayPause:
                case WorkerCmdType::MediaPrev:
                case WorkerCmdType::MediaNext:
                    media.ExecuteCommand(c.type);
                    Sleep(60);
                    media.Poll(localMedia);
                    updated = true;
                    break;
                case WorkerCmdType::AudioToggleMute:
                    audio.ToggleMute(localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioToggleDeafen:
                    audio.ToggleDeafen(localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioSetOutputVol:
                    audio.SetVolume(eRender, c.value, localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioSetInputVol:
                    audio.SetVolume(eCapture, c.value, localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioAdjustOutputVol:
                    audio.Poll(localAudio);
                    audio.SetVolume(eRender, localAudio.outputVolume + c.value, localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioCycleOutput:
                    audio.CycleDevice(eRender, localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::AudioCycleInput:
                    audio.CycleDevice(eCapture, localAudio);
                    updated = true;
                    break;
                case WorkerCmdType::CalendarSyncNow:
                    needCalSyncNow = true;
                    break;
            }
        }

        ULONGLONG now = GetTickCount64();

        if (now - lastAudioPoll >= 1000 || lastAudioPoll == 0) {
            audio.Poll(localAudio);
            lastAudioPoll = now;
            updated = true;
        }
        if (now - lastMediaPoll >= 850 || lastMediaPoll == 0) {
            media.Poll(localMedia);
            lastMediaPoll = now;
            updated = true;
        }
        if (now - lastSysPoll >= 1500 || lastSysPoll == 0) {
            sysMon.Poll(localSys);
            lastSysPoll = now;
            updated = true;
        }

        ModSettings s = GetSettingsSnapshot();
        if (s.icsUrls != lastIcsUrls) {
            lastIcsUrls = s.icsUrls;
            needCalSyncNow = true;
        }
        ULONGLONG syncIntervalMs = static_cast<ULONGLONG>(std::max(1, s.calendarSyncMinutes)) * 60000ULL;
        if (needCalSyncNow || !initialCalSynced || (now - lastCalSync >= syncIntervalMs)) {
            initialCalSynced = true;
            lastCalSync = now;
            if (!s.icsUrls.empty()) {
                {
                    std::lock_guard<std::mutex> lock(g_dataMutex);
                    g_calendarData.syncing = true;
                    g_calendarData.hasUrls = true;
                }
                NotifyUiDataUpdated();
            }
            Ics::SyncCalendars(s.icsUrls, localCal);
            localCal.syncing = false;
            updated = true;
        } else {
            Ics::UpdateUpcomingIndex(localCal);
        }

        if (updated) {
            {
                std::lock_guard<std::mutex> lock(g_dataMutex);
                g_audioData = localAudio;
                g_mediaData = localMedia;
                g_calendarData = localCal;
                g_systemData = localSys;
            }
            NotifyUiDataUpdated();
        }

        WaitForSingleObject(g_workerWakeEvent, 450);
        ResetEvent(g_workerWakeEvent);
    }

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

        UpdateWindowGeometry(true);
        RenderFrame();

        ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        SetTimer(m_hwnd, kTimerClock, 1000, nullptr);
        return true;
    }

    void Shutdown() {
        StopVsyncThread();
        if (m_hwnd) {
            KillTimer(m_hwnd, kTimerClock);
            KillTimer(m_hwnd, kTimerCollapseDelay);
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
        m_fmtBody = nullptr;
        m_fmtBodyBold = nullptr;
        m_fmtTitle = nullptr;
        m_fmtCalDay = nullptr;
        m_fmtIcon = nullptr;
        m_dwriteFactory = nullptr;
        m_d2dDevice = nullptr;
        m_d2dFactory = nullptr;
        m_d3dContext = nullptr;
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
        if (themeChanged) m_activeTheme = next.theme;
        if (blurChanged) RebuildBlurBrush();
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
        kHitTabCalendar = 3,
        kHitTabSystem = 4,
        kHitHeaderMute = 10,
        kHitHeaderDeafen = 11,
        kHitHeaderPin = 12,
        kHitMediaPrev = 20,
        kHitMediaPlayPause = 21,
        kHitMediaNext = 22,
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
        kHitSysToggleStyle = 50,
        kHitSysCycleTheme = 51,
    };

    bool StartVsyncThread() {
        m_vsyncStop.store(false, std::memory_order_release);
        m_animActive.store(false, std::memory_order_release);
        m_vsyncPosted.store(false, std::memory_order_release);
        m_vsyncWakeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!m_vsyncWakeEvent) return false;

        m_vsyncThread = CreateThread(nullptr, 0, VsyncThreadProc, this, 0, nullptr);
        if (!m_vsyncThread) {
            CloseHandle(m_vsyncWakeEvent);
            m_vsyncWakeEvent = nullptr;
            return false;
        }
        SetThreadPriority(m_vsyncThread, THREAD_PRIORITY_ABOVE_NORMAL);
        return true;
    }

    void StopVsyncThread() {
        m_vsyncStop.store(true, std::memory_order_release);
        m_animActive.store(false, std::memory_order_release);
        if (m_vsyncWakeEvent) SetEvent(m_vsyncWakeEvent);
        if (m_vsyncThread) {
            WaitForSingleObject(m_vsyncThread, 2000);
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
        while (!self->m_vsyncStop.load(std::memory_order_acquire)) {
            WaitForSingleObject(self->m_vsyncWakeEvent, INFINITE);
            if (self->m_vsyncStop.load(std::memory_order_acquire)) break;
            if (!self->m_animActive.load(std::memory_order_acquire)) {
                ResetEvent(self->m_vsyncWakeEvent);
                continue;
            }
            if (FAILED(DwmFlush())) Sleep(8);
            if (self->m_vsyncStop.load(std::memory_order_acquire)) break;
            if (!self->m_animActive.load(std::memory_order_acquire)) continue;

            if (!self->m_vsyncPosted.exchange(true, std::memory_order_acq_rel)) {
                if (self->m_hwnd) {
                    PostMessageW(self->m_hwnd, WM_APP_VSYNC, 0, 0);
                } else {
                    self->m_vsyncPosted.store(false, std::memory_order_release);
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

    bool CreateOverlayWindow(HINSTANCE hInst) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = StaticWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kWindowClassName;
        RegisterClassExW(&wc);

        DWORD exStyle = WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST |
                        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
        m_hwnd = CreateWindowExW(
            exStyle, kWindowClassName, L"Dynamic Notch Acrylic", WS_POPUP,
            0, 0, 560, 280, nullptr, nullptr, hInst, this);
        if (!m_hwnd) return false;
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
            m_d3dDevice.put(), nullptr, m_d3dContext.put());
        if (FAILED(hr)) {
            hr = D3D11CreateDevice(
                nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                levels, ARRAYSIZE(levels), D3D11_SDK_VERSION,
                m_d3dDevice.put(), nullptr, m_d3dContext.put());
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
        makeFmt(L"Segoe UI Variable Text", 12.0f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtBody);
        makeFmt(L"Segoe UI Variable Text", 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtBodyBold);
        makeFmt(L"Segoe UI Variable Display", 17.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_ALIGNMENT_LEADING, m_fmtTitle);
        makeFmt(L"Segoe UI Variable Text", 10.0f, DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_TEXT_ALIGNMENT_CENTER, m_fmtCalDay);
        makeFmt(L"Segoe Fluent Icons", 13.0f, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_TEXT_ALIGNMENT_CENTER, m_fmtIcon);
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
            if (m_settings.blurAmount <= 0.5f) {
                m_blurBrush = nullptr;
                m_backdropVisual.Brush(m_backdropBrush);
                return;
            }
            auto blurEffect = winrt::make_self<GaussianBlurEffect>();
            blurEffect->m_blurAmount = m_settings.blurAmount;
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
            SetWindowPos(m_hwnd, HWND_TOPMOST, m_winX, m_winY, m_winW, m_winH,
                         SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            EnsureDrawingSurface(m_winW, m_winH);
            if (m_rootVisual) {
                winrt::Windows::Foundation::Numerics::float2 sz{
                    static_cast<float>(m_winW), static_cast<float>(m_winH)};
                m_rootVisual.Size(sz);
                m_backdropVisual.Size(sz);
                m_overlayVisual.Size(sz);
            }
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

    void ApplyGeometricClip(ShapeMetrics const& m, ID2D1PathGeometry* notchPath) {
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
            winrt::com_ptr<ID2D1SolidColorBrush> b;
            dc->CreateSolidColorBrush(border, b.put());
            if (b) dc->DrawRoundedRectangle(rr, b.get(), borderWidth * m_scale);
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

    bool NeedsContinuousVisualAnim() const {
        // Animate compact equalizer gently when media is playing & notch is compact and visible
        return !m_hiddenForFullscreen && m_uiMedia.isPlaying && (m_widthPos < 0.35f);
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
        if (FAILED(interop->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset)) || !dc) {
            return;
        }

        UpdateArtBitmapIfNeeded(dc.get());

        dc->SetDpi(96.0f, 96.0f);
        dc->SetTransform(D2D1::Matrix3x2F::Translation(
            static_cast<float>(offset.x), static_cast<float>(offset.y)));
        dc->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        dc->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

        // Smoked Acrylic gradient tint + subtle top specular glass sheen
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

        winrt::com_ptr<ID2D1SolidColorBrush> borderBrush;
        dc->CreateSolidColorBrush(pal.border, borderBrush.put());

        if (m.isNotch && notchClipPath) {
            if (fillBrush) dc->FillGeometry(notchClipPath.get(), fillBrush.get());
            if (borderBrush && notchStrokePath) {
                dc->DrawGeometry(notchStrokePath.get(), borderBrush.get(), 1.0f * m_scale);
            }
        } else {
            D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(
                D2D1::RectF(m.left, m.top, m.left + m.width, m.top + m.height),
                m.radius, m.radius);
            if (fillBrush) dc->FillRoundedRectangle(rr, fillBrush.get());

            float inset = 0.6f * m_scale;
            D2D1_ROUNDED_RECT rrBorder = D2D1::RoundedRect(
                D2D1::RectF(m.left + inset, m.top + inset,
                            m.left + m.width - inset, m.top + m.height - inset),
                std::max(1.0f, m.radius - inset),
                std::max(1.0f, m.radius - inset));
            if (borderBrush) dc->DrawRoundedRectangle(rrBorder, borderBrush.get(), 1.0f * m_scale);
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
            wchar_t mbuf[96];
            if (m_uiCalendar.upcomingInMinutes <= 0) {
                swprintf_s(mbuf, L"Now: %ls", ev.title.c_str());
            } else {
                swprintf_s(mbuf, L"%dm: %ls", m_uiCalendar.upcomingInMinutes, ev.title.c_str());
            }
            statusLabel = mbuf;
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
        float padTop = 12.0f * m_scale;
        float headerH = 26.0f * m_scale;
        float gap = 4.0f * m_scale;
        float centerGap = 10.0f * m_scale;
        float availW = std::max(100.0f * m_scale, m.width - padX * 2.0f);

        // Responsive header bar: auto-scales pill widths so tabs & quick controls NEVER overlap
        struct TabDef { ActiveTab tab; int hitId; const wchar_t* label; const wchar_t* shortLabel; float w; };
        TabDef tabs[] = {
            {ActiveTab::Media, kHitTabMedia, L"Media", L"Media", 50.0f},
            {ActiveTab::Audio, kHitTabAudio, L"Audio", L"Audio", 48.0f},
            {ActiveTab::Calendar, kHitTabCalendar, L"Calendar", L"Cal", 62.0f},
            {ActiveTab::System, kHitTabSystem, L"System", L"Sys", 52.0f},
        };

        float pinWBase = m_pinned ? 44.0f : 34.0f;
        float deafWBase = 38.0f;
        float micWBase = 34.0f;

        float tabsDesired = (50.0f + 48.0f + 62.0f + 52.0f) * m_scale + 3.0f * gap;
        float quickDesired = (pinWBase + deafWBase + micWBase) * m_scale + 2.0f * gap;
        float totalDesired = tabsDesired + quickDesired + centerGap;

        float fitScale = 1.0f;
        bool useCompactLabels = false;
        if (availW < totalDesired) {
            float fixedGaps = 5.0f * gap + centerGap;
            float pillSpaceAvail = std::max(80.0f * m_scale, availW - fixedGaps);
            float pillSpaceWanted = (50.0f + 48.0f + 62.0f + 52.0f + pinWBase + deafWBase + micWBase) * m_scale;
            fitScale = std::clamp(pillSpaceAvail / pillSpaceWanted, 0.65f, 1.0f);
            useCompactLabels = (fitScale < 0.88f);
        }

        float x = m.left + padX;
        float y = m.top + padTop;
        for (auto const& td : tabs) {
            float w = td.w * m_scale * fitScale;
            D2D1_RECT_F r = D2D1::RectF(x, y, x + w, y + headerH);
            bool active = (m_activeTab == td.tab);
            bool hovered = (m_hoverHitId == td.hitId);
            D2D1_COLOR_F bg = active ? pal.pillActive : (hovered ? pal.pillHover : pal.pillBg);
            D2D1_COLOR_F bd = active ? WithAlpha(pal.accent, 0.45f) : pal.cardBorder;
            DrawRoundedBox(dc, r, headerH * 0.5f, WithAlpha(bg, alpha), WithAlpha(bd, alpha), 1.0f);
            DrawLabel(dc, useCompactLabels ? td.shortLabel : td.label, m_fmtSmallBold.get(), r,
                      WithAlpha(active ? pal.textPrimary : pal.textSecondary, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(td.hitId, r);
            x += w + gap;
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

        // Body content rect
        D2D1_RECT_F body = D2D1::RectF(
            m.left + padX,
            y + headerH + 10.0f * m_scale,
            m.left + m.width - padX,
            m.top + m.height - 14.0f * m_scale);

        switch (m_activeTab) {
            case ActiveTab::Media:
                DrawMediaTab(dc, body, pal, alpha);
                break;
            case ActiveTab::Audio:
                DrawAudioTab(dc, body, pal, alpha);
                break;
            case ActiveTab::Calendar:
                DrawCalendarTab(dc, body, pal, alpha);
                break;
            case ActiveTab::System:
                DrawSystemTab(dc, body, pal, alpha);
                break;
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
        float barH = 4.5f * m_scale;
        D2D1_RECT_F trackR = D2D1::RectF(infoL, barY, infoR, barY + barH);
        DrawRoundedBox(dc, trackR, barH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        if (ratio > 0.005f) {
            float fw = std::max(barH, (infoR - infoL) * ratio);
            DrawRoundedBox(dc, D2D1::RectF(infoL, barY, infoL + fw, barY + barH),
                           barH * 0.5f, WithAlpha(pal.accent, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        }

        // Format mm:ss timestamps
        auto fmtSec = [](double sec) -> std::wstring {
            int s = std::max(0, static_cast<int>(sec));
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

        // Transport Controls: Prev / Play-Pause / Next
        float btnH = 30.0f * m_scale;
        float btnY = body.bottom - pad - btnH;
        float center = (infoL + infoR) * 0.5f;
        float mainW = 68.0f * m_scale;
        float sideW = 46.0f * m_scale;
        float gap = 10.0f * m_scale;

        D2D1_RECT_F playR = D2D1::RectF(center - mainW * 0.5f, btnY, center + mainW * 0.5f, btnY + btnH);
        D2D1_RECT_F prevR = D2D1::RectF(playR.left - gap - sideW, btnY, playR.left - gap, btnY + btnH);
        D2D1_RECT_F nextR = D2D1::RectF(playR.right + gap, btnY, playR.right + gap + sideW, btnY + btnH);

        auto drawTransport = [&](int id, D2D1_RECT_F const& r, const wchar_t* label, bool primary) {
            bool hov = (m_hoverHitId == id);
            D2D1_COLOR_F bg = primary
                ? (hov ? WithAlpha(pal.accent, 0.42f) : pal.pillActive)
                : (hov ? pal.pillHover : pal.pillBg);
            D2D1_COLOR_F bd = primary ? WithAlpha(pal.accent, 0.55f) : pal.cardBorder;
            DrawRoundedBox(dc, r, btnH * 0.5f, WithAlpha(bg, alpha), WithAlpha(bd, alpha), 1.0f);
            DrawLabel(dc, label, m_fmtBodyBold.get(), r, WithAlpha(pal.textPrimary, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);
            AddHit(id, r);
        };

        drawTransport(kHitMediaPrev, prevR, L"⏮", false);
        drawTransport(kHitMediaPlayPause, playR, m_uiMedia.isPlaying ? L"⏸" : L"▶", true);
        drawTransport(kHitMediaNext, nextR, L"⏭", false);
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
            float topRowY = card.top + 6.0f * m_scale;
            float topRowH = 20.0f * m_scale;

            // Switch device button on right
            float swW = 66.0f * m_scale;
            D2D1_RECT_F swR = D2D1::RectF(card.right - px - swW, topRowY, card.right - px, topRowY + topRowH);
            bool swHov = (m_hoverHitId == switchHitId);
            DrawRoundedBox(dc, swR, topRowH * 0.5f,
                           WithAlpha(swHov ? pal.pillHover : pal.pillBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);
            wchar_t swLbl[32];
            swprintf_s(swLbl, devCount > 1 ? L"Switch ↻" : L"Default");
            DrawLabel(dc, swLbl, m_fmtSmallBold.get(), swR,
                      WithAlpha(devCount > 1 ? pal.textPrimary : pal.textMuted, alpha),
                      DWRITE_TEXT_ALIGNMENT_CENTER);
            if (devCount > 1) AddHit(switchHitId, swR);

            // Role + Device friendly name
            std::wstring title = std::wstring(roleLabel) + L": " + devName;
            DrawLabel(dc, title, m_fmtSmall.get(),
                      D2D1::RectF(card.left + px, topRowY, swR.left - 8.0f * m_scale, topRowY + topRowH),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            // Draggable volume slider
            float slY = card.bottom - 14.0f * m_scale;
            float slH = 6.0f * m_scale;
            float pctW = 36.0f * m_scale;
            D2D1_RECT_F track = D2D1::RectF(card.left + px, slY - slH * 0.5f,
                                            card.right - px - pctW - 6.0f * m_scale, slY + slH * 0.5f);
            outSliderRect = track;
            D2D1_RECT_F hitTrack = D2D1::RectF(track.left - 4.0f * m_scale, slY - 11.0f * m_scale,
                                               track.right + 4.0f * m_scale, slY + 11.0f * m_scale);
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
                dc->FillEllipse(D2D1::Ellipse(D2D1::Point2F(tx, slY), 5.2f * m_scale, 5.2f * m_scale),
                                thumbB.get());
            }

            wchar_t pctBuf[16];
            if (muted) swprintf_s(pctBuf, L"MUTE");
            else swprintf_s(pctBuf, L"%d%%", static_cast<int>(std::round(clampedVol * 100.0f)));
            DrawLabel(dc, pctBuf, m_fmtSmallBold.get(),
                      D2D1::RectF(track.right + 4.0f * m_scale, slY - 9.0f * m_scale,
                                  card.right - px, slY + 9.0f * m_scale),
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

        // --- RIGHT: Selected Date Jadwal / Agenda ---
        float aPad = 9.0f * m_scale;
        float aHdrY = agendaCard.top + 5.0f * m_scale;
        float aHdrH = 18.0f * m_scale;

        D2D1_RECT_F syncR = D2D1::RectF(agendaCard.right - aPad - 44.0f * m_scale, aHdrY,
                                        agendaCard.right - aPad, aHdrY + aHdrH);
        DrawRoundedBox(dc, syncR, aHdrH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitCalSync ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, m_uiCalendar.syncing ? L"..." : L"Sync", m_fmtSmallBold.get(), syncR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitCalSync, syncR);

        wchar_t selHdr[48];
        swprintf_s(selHdr, L"Schedule • %d %ls", m_calSelDay, kMonths[std::clamp(m_calSelMonth, 1, 12)]);
        DrawLabel(dc, selHdr, m_fmtSmallBold.get(),
                  D2D1::RectF(agendaCard.left + aPad, aHdrY, syncR.left - 4.0f * m_scale, aHdrY + aHdrH),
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
            DrawLabel(dc, L"Add Google Calendar ICS URL", m_fmtSmallBold.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 18.0f * m_scale,
                                  agendaCard.right - aPad, listY + 36.0f * m_scale),
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawLabel(dc, L"in Windhawk Mod Settings", m_fmtSmall.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 36.0f * m_scale,
                                  agendaCard.right - aPad, listY + 54.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else if (dayEvents.empty()) {
            DrawLabel(dc, L"No events scheduled", m_fmtSmall.get(),
                      D2D1::RectF(agendaCard.left + aPad, listY + 24.0f * m_scale,
                                  agendaCard.right - aPad, listY + 46.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            float rowH = 31.0f * m_scale;
            float rowGap = 4.0f * m_scale;
            int maxRows = std::min<int>(static_cast<int>(dayEvents.size()), 3);
            for (int i = 0; i < maxRows; ++i) {
                auto const* ev = dayEvents[static_cast<size_t>(i)];
                float ry = listY + i * (rowH + rowGap);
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

    void DrawSystemTab(ID2D1DeviceContext* dc, D2D1_RECT_F const& body, ThemePalette const& pal, float alpha) {
        float gap = 8.0f * m_scale;
        float ctrlH = 30.0f * m_scale;
        float tileH = (body.bottom - body.top) - ctrlH - gap;
        float tileW = (body.right - body.left - gap * 2.0f) / 3.0f;

        auto drawMetricTile = [&](int idx, const wchar_t* label, std::wstring const& bigVal,
                                  std::wstring const& subVal, float ratio, D2D1_COLOR_F barColor) {
            float lx = body.left + idx * (tileW + gap);
            D2D1_RECT_F r = D2D1::RectF(lx, body.top, lx + tileW, body.top + tileH);
            DrawRoundedBox(dc, r, 12.0f * m_scale, WithAlpha(pal.cardBg, alpha),
                           WithAlpha(pal.cardBorder, alpha), 1.0f);

            float px = 10.0f * m_scale;
            DrawLabel(dc, label, m_fmtSmall.get(),
                      D2D1::RectF(r.left + px, r.top + 8.0f * m_scale, r.right - px, r.top + 24.0f * m_scale),
                      WithAlpha(pal.textMuted, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            DrawLabel(dc, bigVal, m_fmtTitle.get(),
                      D2D1::RectF(r.left + px, r.top + 26.0f * m_scale, r.right - px, r.top + 54.0f * m_scale),
                      WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);
            DrawLabel(dc, subVal, m_fmtSmall.get(),
                      D2D1::RectF(r.left + px, r.top + 56.0f * m_scale, r.right - px, r.top + 72.0f * m_scale),
                      WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_LEADING);

            float barY = r.bottom - 14.0f * m_scale;
            float barH = 4.5f * m_scale;
            D2D1_RECT_F tr = D2D1::RectF(r.left + px, barY, r.right - px, barY + barH);
            DrawRoundedBox(dc, tr, barH * 0.5f, WithAlpha(pal.sliderTrack, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
            float fw = std::max(barH, (tr.right - tr.left) * std::clamp(ratio, 0.0f, 1.0f));
            DrawRoundedBox(dc, D2D1::RectF(tr.left, tr.top, tr.left + fw, tr.bottom),
                           barH * 0.5f, WithAlpha(barColor, alpha), D2D1::ColorF(0, 0, 0, 0), 0);
        };

        wchar_t cpuVal[16], ramVal[16], ramSub[32], batVal[16], batSub[32];
        swprintf_s(cpuVal, L"%d%%", m_uiSystem.cpuPercent);
        swprintf_s(ramVal, L"%d%%", m_uiSystem.ramPercent);
        swprintf_s(ramSub, L"%.1f / %.0f GB", m_uiSystem.ramUsedGb, m_uiSystem.ramTotalGb);
        if (m_uiSystem.batteryPercent >= 0) {
            swprintf_s(batVal, L"%d%%", m_uiSystem.batteryPercent);
            swprintf_s(batSub, m_uiSystem.batteryCharging ? L"Charging"
                               : (m_uiSystem.onAcPower ? L"Plugged in" : L"On battery"));
        } else {
            swprintf_s(batVal, L"AC");
            swprintf_s(batSub, L"Desktop Power");
        }

        drawMetricTile(0, L"CPU", cpuVal, L"Processor",
                       m_uiSystem.cpuPercent / 100.0f,
                       m_uiSystem.cpuPercent > 80 ? pal.danger : pal.accent);
        drawMetricTile(1, L"Memory", ramVal, ramSub,
                       m_uiSystem.ramPercent / 100.0f,
                       m_uiSystem.ramPercent > 85 ? pal.danger : D2D1::ColorF(0.36f, 0.72f, 1.0f, 1.0f));
        drawMetricTile(2, L"Power", batVal, batSub,
                       m_uiSystem.batteryPercent >= 0 ? (m_uiSystem.batteryPercent / 100.0f) : 1.0f,
                       (m_uiSystem.batteryPercent >= 0 && m_uiSystem.batteryPercent < 20)
                           ? pal.danger : D2D1::ColorF(0.32f, 0.86f, 0.56f, 1.0f));

        // Bottom controls: Style toggle + Theme cycle + Clock (responsive widths)
        float cy = body.bottom - ctrlH;
        float bodyW = body.right - body.left;
        float clockW = std::min(126.0f * m_scale, bodyW * 0.30f);
        float btnW = std::max(72.0f * m_scale, (bodyW - clockW - gap * 2.0f) * 0.5f);
        D2D1_RECT_F styleR = D2D1::RectF(body.left, cy, body.left + btnW, body.bottom);
        D2D1_RECT_F themeR = D2D1::RectF(styleR.right + gap, cy, styleR.right + gap + btnW, body.bottom);
        D2D1_RECT_F clockR = D2D1::RectF(themeR.right + gap, cy, body.right, body.bottom);

        DrawRoundedBox(dc, styleR, ctrlH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitSysToggleStyle ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, m_activeStyle == NotchStyle::Notch ? L"Notch ↻" : L"Capsule ↻",
                  m_fmtSmallBold.get(), styleR, WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitSysToggleStyle, styleR);

        const wchar_t* themeName = (m_activeTheme == AcrylicThemeId::Frost) ? L"Frost ↻"
                                 : (m_activeTheme == AcrylicThemeId::Obsidian) ? L"Obsidian ↻"
                                 : L"Smoke ↻";
        DrawRoundedBox(dc, themeR, ctrlH * 0.5f,
                       WithAlpha(m_hoverHitId == kHitSysCycleTheme ? pal.pillHover : pal.pillBg, alpha),
                       WithAlpha(pal.cardBorder, alpha), 1.0f);
        DrawLabel(dc, themeName, m_fmtSmallBold.get(), themeR,
                  WithAlpha(pal.textPrimary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        AddHit(kHitSysCycleTheme, themeR);

        DrawLabel(dc, std::wstring(m_cachedTime) + L" • " + m_cachedDate, m_fmtSmall.get(), clockR,
                  WithAlpha(pal.textSecondary, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    bool PointInShape(int clientX, int clientY) const {
        ShapeMetrics m = ComputeCurrentMetrics();
        float x = static_cast<float>(clientX);
        float y = static_cast<float>(clientY);
        float padLeft = m.isNotch ? m.ear : 0.0f;
        return x >= (m.left - padLeft) && x <= (m.left + m.width + padLeft) &&
               y >= m.top && y <= (m.top + m.height);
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

        bool springSettled =
            std::fabs(m_widthPos - m_targetExpand) < 0.0008f &&
            std::fabs(m_heightPos - m_targetExpand) < 0.0008f &&
            std::fabs(m_widthVel) < 0.002f &&
            std::fabs(m_heightVel) < 0.002f;

        if (springSettled) {
            m_widthPos = m_targetExpand;
            m_heightPos = m_targetExpand;
            m_widthVel = 0.0f;
            m_heightVel = 0.0f;
            if (!NeedsContinuousVisualAnim()) {
                m_animActive.store(false, std::memory_order_release);
            }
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
            if (!isFullscreen && NeedsContinuousVisualAnim()) StartAnimLoop();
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

                float x = static_cast<float>(GET_X_LPARAM(lParam));
                float y = static_cast<float>(GET_Y_LPARAM(lParam));

                if (m_draggingSlider != 0) {
                    ApplySliderDrag(x);
                    return 0;
                }

                if (m_settings.expandOnHover) {
                    SetTargetExpanded(true);
                }

                HitRegion const* hit = FindHit(x, y);
                int nextHover = hit ? hit->id : kHitNone;
                if (nextHover != m_hoverHitId) {
                    m_hoverHitId = nextHover;
                    if (!m_animActive.load(std::memory_order_acquire)) RenderFrame();
                }
                return 0;
            }

            case WM_MOUSELEAVE: {
                m_trackingMouse = false;
                if (m_hoverHitId != kHitNone) {
                    m_hoverHitId = kHitNone;
                    if (!m_animActive.load(std::memory_order_acquire)) RenderFrame();
                }
                if (!m_pinned && m_draggingSlider == 0) {
                    SetTimer(m_hwnd, kTimerCollapseDelay, 280, nullptr);
                }
                return 0;
            }

            case WM_LBUTTONDOWN: {
                float x = static_cast<float>(GET_X_LPARAM(lParam));
                float y = static_cast<float>(GET_Y_LPARAM(lParam));
                HitRegion const* hit = FindHit(x, y);
                if (hit && (hit->id == kHitAudioOutSlider || hit->id == kHitAudioInSlider)) {
                    m_draggingSlider = hit->id;
                    SetCapture(m_hwnd);
                    ApplySliderDrag(x);
                    return 0;
                }
                return 0;
            }

            case WM_LBUTTONUP: {
                if (m_draggingSlider != 0) {
                    m_draggingSlider = 0;
                    ReleaseCapture();
                    return 0;
                }

                float x = static_cast<float>(GET_X_LPARAM(lParam));
                float y = static_cast<float>(GET_Y_LPARAM(lParam));
                HitRegion const* hit = FindHit(x, y);

                if (hit) {
                    switch (hit->id) {
                        case kHitTabMedia: m_activeTab = ActiveTab::Media; RenderFrame(); return 0;
                        case kHitTabAudio: m_activeTab = ActiveTab::Audio; RenderFrame(); return 0;
                        case kHitTabCalendar: m_activeTab = ActiveTab::Calendar; RenderFrame(); return 0;
                        case kHitTabSystem: m_activeTab = ActiveTab::System; RenderFrame(); return 0;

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

                        case kHitAudioOutSwitch:
                            EnqueueWorkerCommand(WorkerCmdType::AudioCycleOutput);
                            return 0;
                        case kHitAudioInSwitch:
                            EnqueueWorkerCommand(WorkerCmdType::AudioCycleInput);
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
                            RenderFrame();
                            return 0;
                        }
                        case kHitCalSync:
                            EnqueueWorkerCommand(WorkerCmdType::CalendarSyncNow);
                            return 0;
                        case kHitCalDay:
                            m_calSelYear = hit->extraA;
                            m_calSelMonth = hit->extraB;
                            m_calSelDay = hit->extraC;
                            RenderFrame();
                            return 0;
                        case kHitCalJoin:
                            if (!hit->payload.empty()) {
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
                            if (m_activeTheme == AcrylicThemeId::Smoke) m_activeTheme = AcrylicThemeId::Obsidian;
                            else if (m_activeTheme == AcrylicThemeId::Obsidian) m_activeTheme = AcrylicThemeId::Frost;
                            else m_activeTheme = AcrylicThemeId::Smoke;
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

            case WM_MOUSEWHEEL: {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                float step = (delta > 0) ? 0.04f : -0.04f;
                m_uiAudio.outputVolume = std::clamp(m_uiAudio.outputVolume + step, 0.0f, 1.0f);
                m_volHudUntilMs = GetTickCount64() + 1400;
                EnqueueWorkerCommand(WorkerCmdType::AudioAdjustOutputVol, step);
                RenderFrame();
                return 0;
            }

            case WM_APP_VSYNC: {
                m_vsyncPosted.store(false, std::memory_order_release);
                if (m_animActive.load(std::memory_order_acquire)) {
                    StepAnimation();
                }
                return 0;
            }

            case WM_APP_DATA_UPDATED: {
                SyncUiDataFromGlobals();
                if (NeedsContinuousVisualAnim()) {
                    StartAnimLoop();
                } else if (!m_animActive.load(std::memory_order_acquire) && !m_hiddenForFullscreen) {
                    RenderFrame();
                }
                return 0;
            }

            case WM_TIMER: {
                if (wParam == kTimerClock) {
                    RefreshClockStrings();
                    CheckFullscreenHide();
                    if (!m_hiddenForFullscreen && !m_animActive.load(std::memory_order_acquire)) {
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

            case WM_DISPLAYCHANGE:
            case WM_DPICHANGED: {
                UpdateWindowGeometry(true);
                RenderFrame();
                return 0;
            }

            case WM_APP_RELOAD_SETTINGS: {
                ReloadSettings();
                if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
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
    AcrylicThemeId m_activeTheme = AcrylicThemeId::Smoke;
    ActiveTab m_activeTab = ActiveTab::Media;

    HWND m_hwnd = nullptr;
    float m_scale = 1.0f;
    int m_winX = 0, m_winY = 0, m_winW = 0, m_winH = 0;
    int m_surfaceW = 0, m_surfaceH = 0;

    float m_widthPos = 0.0f, m_widthVel = 0.0f;
    float m_heightPos = 0.0f, m_heightVel = 0.0f;
    float m_targetExpand = 0.0f;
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
    int m_hoverHitId = kHitNone;
    int m_draggingSlider = 0;
    ULONGLONG m_volHudUntilMs = 0;

    int m_calViewYear = 2026, m_calViewMonth = 1;
    int m_calSelYear = 2026, m_calSelMonth = 1, m_calSelDay = 1;

    D2D1_RECT_F m_outSliderRect{};
    D2D1_RECT_F m_inSliderRect{};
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
    winrt::com_ptr<ID3D11DeviceContext> m_d3dContext;
    winrt::com_ptr<ID2D1Factory1> m_d2dFactory;
    winrt::com_ptr<ID2D1Device> m_d2dDevice;
    winrt::com_ptr<IDWriteFactory> m_dwriteFactory;
    winrt::com_ptr<IDWriteTextFormat> m_fmtCompact;
    winrt::com_ptr<IDWriteTextFormat> m_fmtSmall;
    winrt::com_ptr<IDWriteTextFormat> m_fmtSmallBold;
    winrt::com_ptr<IDWriteTextFormat> m_fmtBody;
    winrt::com_ptr<IDWriteTextFormat> m_fmtBodyBold;
    winrt::com_ptr<IDWriteTextFormat> m_fmtTitle;
    winrt::com_ptr<IDWriteTextFormat> m_fmtCalDay;
    winrt::com_ptr<IDWriteTextFormat> m_fmtIcon;
};

bool IsMainShellExplorerProcess() {
    DWORD currentPid = GetCurrentProcessId();
    for (int attempt = 0; attempt < 25 && !g_stopRequested.load(); ++attempt) {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (taskbar) {
            DWORD taskbarPid = 0;
            GetWindowThreadProcessId(taskbar, &taskbarPid);
            return taskbarPid == currentPid;
        }
        Sleep(200);
    }
    return false;
}

DWORD WINAPI OverlayThreadProc(LPVOID param) {
    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(param);

    if (!IsMainShellExplorerProcess()) {
        Wh_Log(L"Skipping non-shell explorer.exe process");
        return 0;
    }

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hrCo) && hrCo != RPC_E_CHANGED_MODE) return 1;

    g_workerWakeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workerThread = CreateThread(nullptr, 0, BackendWorkerProc, nullptr, 0, nullptr);

    {
        NotchOverlay overlay;
        if (overlay.Init(hInst)) {
            Wh_Log(L"Dynamic Notch (Acrylic Island) v1.0.0 ready!");
            overlay.RunMessageLoop();
        }
        overlay.Shutdown();
    }

    g_stopRequested.store(true, std::memory_order_release);
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    if (g_workerWakeEvent) {
        CloseHandle(g_workerWakeEvent);
        g_workerWakeEvent = nullptr;
    }

    UnregisterClassW(kWindowClassName, hInst);
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Dynamic Notch (Acrylic Island): Init");
    g_stopRequested.store(false, std::memory_order_release);
    LoadModSettings();

    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&Wh_ModInit),
        &hMod);

    g_uiThread = CreateThread(nullptr, 0, OverlayThreadProc, hMod, 0, nullptr);
    if (!g_uiThread) return FALSE;
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Dynamic Notch (Acrylic Island): Uninit");
    g_stopRequested.store(true, std::memory_order_release);

    HWND hwnd = g_hwnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_CLOSE, 0, 0);
    }
    if (g_workerWakeEvent) {
        SetEvent(g_workerWakeEvent);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 4000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Dynamic Notch (Acrylic Island): SettingsChanged");
    LoadModSettings();
    HWND hwnd = g_hwnd.load(std::memory_order_acquire);
    if (hwnd) {
        PostMessageW(hwnd, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}
