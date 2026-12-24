// ==WindhawkMod==
// @id              spotlight-search-win11
// @name            Spotlight-Style Windows 11 Search
// @description     Transforms the redesigned Windows 11 Search (SystemComposerControl) into a macOS Spotlight launcher with Normal, Compact, Hyper Glassmorphism, and Compact + Hyper Glassmorphism presets—keeping all native WinUI 3 UI and animations intact.
// @version         1.4.0
// @author          abdel
// @github          https://github.com/abdelrahman151112-byte
// @include         shellhost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotlight-Style Windows 11 Search

Transforms the redesigned Windows 11 Search (`Win + S`, hosted by
`shellhost.exe loadComponent SystemComposerControl`) into a macOS
Spotlight-style launcher at the top-center of the screen while keeping **all**
native WinUI 3 structure, dynamic sizing, and animations completely intact.

## Style Presets

Pick a preset in **Mod Settings → Style preset** (switches live without
restarting):

### 1. Spotlight (Normal)
Native Windows 11 Search look and height, anchored top-center with the search
box above the results list and Bing / zero-query clutter stripped out.

### 2. Spotlight Compact
Cuts the tall composer bar cleanly in half into a single-row Spotlight bar:
- Vertically centers the search text (`Entry`) with symmetric padding.
- Keeps the native **Open** button vertically centered on the right of the same
  single row.
- Auto-raises the slimmer bar slightly so it sits where the Normal bar sits.

### 3. Spotlight Hyper Glassmorphism
Real-time live desktop/video/window glassmorphism powered by
`ContentExternalBackdropLink` + a GPU Direct2D Gaussian blur & vibrancy shader
with **Neutral Smoked Crystal** tint in Dark Mode (bright Icy Crystal Frost in
Light Mode), glowing white specular glass rims, and frosted inner search &
result cards—preserving every native animation. Tune with **Glass blur amount**
and **Glass tint opacity (%)**.

### 4. Spotlight Compact + Hyper Glassmorphism
Combines the slim single-row Compact bar (with centered text + Open button) and
the Hyper Glassmorphism finish.

## Core Features

- **Top-center Spotlight positioning (downward expansion):** Anchors
  `ClippingAnchor` inside `RunUX.SystemComposerControl`'s `RootGrid` to `Top` /
  `Center` so all native WinUI 3 entrance and resize animations expand smoothly
  downward.
- **Reversed layout order (search box on top, results below):** Reorders
  `BackPlate`'s `RowDefinitions` and `Grid.Row` assignments inside
  `RunUX.PaletteComposer` so the search bar sits above the results list with
  zero dead gap when empty.
- **Zero-jitter Bing & empty-query filtering:** Hooks
  `Windows.UI.Palettes.PaletteCatalog` (`OSClient.API.dll`) to strip
  `WebSearch.*` / Bing and `ZeroState.*` providers before rendering.
- **Taskbar untouched:** Never injects into `explorer.exe` or hides the taskbar
  search pill—toggle that natively in Windows Taskbar Settings whenever you
  want.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- stylePreset: normal
  $name: Style preset
  $description: Choose the visual style and height of the Spotlight search bar (switches live)
  $options:
  - normal: Spotlight (Normal)
  - compact: Spotlight Compact (Slim single-row bar with Open button)
  - glass: Spotlight Hyper Glassmorphism
  - compactGlass: Spotlight Compact + Hyper Glassmorphism
- glassBlurAmount: 12
  $name: Glass blur amount (DIPs)
  $description: Live Gaussian blur radius for Hyper Glassmorphism presets (0 = crystal clear, 8-18 = light crisp glass, 24-40 = heavy frost)
- glassOpacity: 22
  $name: Glass tint opacity (%)
  $description: Neutral smoked-crystal (Dark) or icy-frost (Light) tint strength for Hyper Glassmorphism (0 = pure clear blur, 100 = solid; recommended 14-32)
- topMargin: 140
  $name: Top margin (DIPs)
  $description: Distance from the top of the monitor work area to the top of the search bar (Compact presets auto-raise by 24 DIPs to match Normal)
- horizontalShift: 0
  $name: Horizontal shift (DIPs)
  $description: Optional horizontal offset from screen center (positive moves right, negative moves left)
- flipLayout: true
  $name: Search bar on top, results below
  $description: Reverses the internal PaletteComposer layout so the search input box sits above the results list
- removeBingResults: true
  $name: Remove Bing / web search results
  $description: Filters out "Search with Bing" and WebSearch palette providers at the catalog level before rendering
- removeZeroStateRecommendations: true
  $name: Remove empty-query recommendations
  $description: Filters out zero-state recommendations so Win + S opens as a clean search bar
- restartIfLate: true
  $name: Restart search when enabled late
  $description: If enabled while Search is already running, restarts the composer once so Windows reloads the filtered provider list on next Win + S
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <initguid.h>

#include <comdef.h>
#include <d2d1_1.h>
#include <roapi.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <windows.graphics.effects.h>
#include <winrt/base.h>
#include <winstring.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>

#include <winrt/Microsoft.UI.Composition.SystemBackdrops.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

// combaseapi.h only declares these for NTDDI_VERSION >= Windows 8, and
// windows.h is already included by windhawk_api.h before this file.
#if !defined(NTDDI_VERSION) || NTDDI_VERSION < 0x06020000
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI
CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* cookie);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI
CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE cookie);
#endif

// ---------------------------------------------------------------------------
// Direct2D / Win2D Graphics Effect interop + ContentExternalBackdropLink ABI
// for real-time live desktop / video / window glassmorphism in WinUI 3
// ---------------------------------------------------------------------------
template <>
inline constexpr winrt::guid winrt::impl::guid_v<
    winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>};

namespace ABI {
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop IGraphicsEffectD2D1Interop;

typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING {
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop,
                       IUnknown,
                       "2FC57384-A068-44D7-A331-30982FCF7177") {
    STDMETHOD(GetEffectId)(_Out_ GUID * id) PURE;
    STDMETHOD(GetNamedPropertyMapping)
    (LPCWSTR name,
     _Out_ UINT * index,
     _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING * mapping) PURE;
    STDMETHOD(GetPropertyCount)(_Out_ UINT * count) PURE;
    STDMETHOD(GetProperty)
    (UINT index,
     _Outptr_ winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue> *
         *value) PURE;
    STDMETHOD(GetSource)
    (UINT index, _Outptr_ IGraphicsEffectSource * *source) PURE;
    STDMETHOD(GetSourceCount)(_Out_ UINT * count) PURE;
};

}  // namespace Effects
}  // namespace Graphics
}  // namespace Windows
}  // namespace ABI

template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

namespace GlassEffects {

namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;
namespace awge = ABI::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace muc = winrt::Microsoft::UI::Composition;
namespace mux = winrt::Microsoft::UI::Xaml;

enum class BlurOptimization : uint32_t {
    Speed = 0,
    Balanced = 1,
    Quality = 2,
};

struct GaussianBlurEffect
    : winrt::implements<GaussianBlurEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float BlurAmount = 24.0f;
    BlurOptimization Optimization = BlurOptimization::Balanced;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_HARD;
    winrt::hstring m_name = L"GaussianBlurEffect";

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = std::move(name); }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = CLSID_D2D1GaussianBlur;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        std::wstring_view v(name);
        if (v == L"BlurAmount") {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (v == L"Optimization") {
            *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (v == L"BorderMode") {
            *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        switch (index) {
            case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
                *value = wf::PropertyValue::CreateSingle(BlurAmount)
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
                *value = wf::PropertyValue::CreateUInt32(
                             static_cast<uint32_t>(Optimization))
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
                *value = wf::PropertyValue::CreateUInt32(
                             static_cast<uint32_t>(BorderMode))
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            default:
                return E_BOUNDS;
        }
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        awge::IGraphicsEffectSource** source) noexcept override {
        if (!source) return E_INVALIDARG;
        if (index == 0 && Source) {
            winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }
};

struct ColorMatrixEffect
    : winrt::implements<ColorMatrixEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float Matrix[20] = {
        1, 0, 0, 0,  //
        0, 1, 0, 0,  //
        0, 0, 1, 0,  //
        0, 0, 0, 1,  //
        0, 0, 0, 0,
    };
    uint32_t AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
    bool ClampOutput = false;
    winrt::hstring m_name = L"ColorMatrixEffect";

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = std::move(name); }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = CLSID_D2D1ColorMatrix;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        std::wstring_view v(name);
        if (v == L"ColorMatrix") {
            *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (v == L"AlphaMode") {
            *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (v == L"ClampOutput") {
            *index = D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        switch (index) {
            case D2D1_COLORMATRIX_PROP_COLOR_MATRIX:
                *value = wf::PropertyValue::CreateSingleArray(
                             winrt::array_view<const float>(Matrix, Matrix + 20))
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            case D2D1_COLORMATRIX_PROP_ALPHA_MODE:
                *value = wf::PropertyValue::CreateUInt32(AlphaMode)
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT:
                *value = wf::PropertyValue::CreateBoolean(ClampOutput)
                             .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                             .detach();
                return S_OK;
            default:
                return E_BOUNDS;
        }
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        awge::IGraphicsEffectSource** source) noexcept override {
        if (!source) return E_INVALIDARG;
        if (index == 0 && Source) {
            winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }
};

struct FloodEffect
    : winrt::implements<FloodEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    winrt::Windows::UI::Color Color{};
    winrt::hstring m_name = L"FloodEffect";

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = std::move(name); }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = CLSID_D2D1Flood;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        if (std::wstring_view(name) == L"Color") {
            *index = D2D1_FLOOD_PROP_COLOR;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        if (index == D2D1_FLOOD_PROP_COLOR) {
            // D2D1Flood passes RGBA straight through, while D2D1Composite
            // (SOURCE_OVER) expects premultiplied alpha.
            float a = Color.A / 255.0f;
            *value = wf::PropertyValue::CreateSingleArray({
                         (Color.R / 255.0f) * a,
                         (Color.G / 255.0f) * a,
                         (Color.B / 255.0f) * a,
                         a,
                     })
                         .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                         .detach();
            return S_OK;
        }
        return E_BOUNDS;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT,
        awge::IGraphicsEffectSource** source) noexcept override {
        if (!source) return E_INVALIDARG;
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 0;
        return S_OK;
    }
};

struct CompositeEffect
    : winrt::implements<CompositeEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    winrt::hstring m_name = L"CompositeEffect";

    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = std::move(name); }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = CLSID_D2D1Composite;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        if (std::wstring_view(name) == L"Mode") {
            *index = D2D1_COMPOSITE_PROP_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        if (index == D2D1_COMPOSITE_PROP_MODE) {
            *value = wf::PropertyValue::CreateUInt32(static_cast<uint32_t>(Mode))
                         .as<winrt::impl::abi_t<wf::IPropertyValue>>()
                         .detach();
            return S_OK;
        }
        return E_BOUNDS;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        awge::IGraphicsEffectSource** source) noexcept override try {
        if (!source) return E_INVALIDARG;
        winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
        return S_OK;
    } catch (...) {
        return E_BOUNDS;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = static_cast<UINT>(Sources.size());
        return S_OK;
    }
};

// Real-time external desktop backdrop bridge (Microsoft.UI.Content)
constexpr GUID IID_IContentExternalBackdropLinkStatics = {
    0x46CAC6FB,
    0xBB51,
    0x510A,
    {0x95, 0x8D, 0xE0, 0xEB, 0x41, 0x60, 0xF6, 0x78}};
constexpr GUID IID_IContentExternalBackdropLink = {
    0x1054BF83,
    0xB35B,
    0x5FDE,
    {0x8D, 0xD7, 0xAC, 0x3B, 0xB3, 0xE6, 0xCE, 0x27}};

struct IContentExternalBackdropLink : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_DispatcherQueue(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_ExternalBackdropBorderMode(INT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    put_ExternalBackdropBorderMode(INT32 value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PlacementVisual(void** value) = 0;
};

struct IContentExternalBackdropLinkStatics : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    Create(void* compositor, IContentExternalBackdropLink** result) = 0;
};

struct DispatcherQueueOptionsRaw {
    DWORD dwSize;
    INT32 threadType;     // 2 = DQTYPE_THREAD_CURRENT
    INT32 apartmentType;  // 0 = DQTAT_COM_NONE
};

[[clang::no_destroy]] static winrt::com_ptr<::IUnknown>
    g_wucDispatcherQueueController;

static void EnsureWindowsDispatcherQueueOnCurrentThread() {
    if (g_wucDispatcherQueueController) {
        return;
    }
    HMODULE mod = LoadLibraryExW(L"CoreMessaging.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod) {
        return;
    }
    using CreateDqc_t = HRESULT(WINAPI*)(DispatcherQueueOptionsRaw, void**);
    auto createDqc = reinterpret_cast<CreateDqc_t>(
        GetProcAddress(mod, "CreateDispatcherQueueController"));
    if (!createDqc) {
        return;
    }
    DispatcherQueueOptionsRaw opts{sizeof(DispatcherQueueOptionsRaw), 2, 0};
    winrt::com_ptr<::IUnknown> ctrl;
    HRESULT hr = createDqc(opts, ctrl.put_void());
    if (SUCCEEDED(hr) && ctrl) {
        g_wucDispatcherQueueController = std::move(ctrl);
        Wh_Log(L"Created Windows.System.DispatcherQueue for live host blur");
    }
}

static wuc::Compositor CreateSystemCompositor() {
    try {
        return wuc::Compositor();
    } catch (...) {
        EnsureWindowsDispatcherQueueOnCurrentThread();
        return wuc::Compositor();
    }
}

// Builds a GPU-compiled Direct2D Windows.UI.Composition effect brush using
// CreateHostBackdropBrush() so DWM blurs live desktop wallpapers, playing
// videos, and open windows behind Search in real time with exact blur radius.
static wuc::CompositionEffectBrush CreateLiveHostGlassBrush(
    wuc::Compositor const& compositor,
    float blurAmount,
    float saturation,
    float brightnessLift,
    winrt::Windows::UI::Color tint) {
    auto backdropBrush = compositor.CreateHostBackdropBrush();

    // 1. Real-time GPU Gaussian blur of live desktop / video / windows
    auto blurEffect = winrt::make_self<GaussianBlurEffect>();
    blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
    blurEffect->BlurAmount = blurAmount;
    blurEffect->BorderMode = D2D1_BORDER_MODE_HARD;
    wge::IGraphicsEffectSource top = *blurEffect;

    // 2. Subtle vibrancy boost so live videos & wallpapers glow smoothly
    constexpr float kLumaR = 0.2126f;
    constexpr float kLumaG = 0.7152f;
    constexpr float kLumaB = 0.0722f;
    float s = std::max(saturation, 0.0f);
    float invS = 1.0f - s;

    auto vibMatrix = winrt::make_self<ColorMatrixEffect>();
    vibMatrix->Source = top;
    auto& m = vibMatrix->Matrix;
    m[0] = invS * kLumaR + s;
    m[1] = invS * kLumaR;
    m[2] = invS * kLumaR;
    m[3] = 0.0f;
    m[4] = invS * kLumaG;
    m[5] = invS * kLumaG + s;
    m[6] = invS * kLumaG;
    m[7] = 0.0f;
    m[8] = invS * kLumaB;
    m[9] = invS * kLumaB;
    m[10] = invS * kLumaB + s;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    m[16] = brightnessLift;
    m[17] = brightnessLift;
    m[18] = brightnessLift;
    m[19] = 0.0f;
    top = *vibMatrix;

    // 3. Neutral smoked-crystal (Dark) or icy-frost (Light) tint
    auto floodEffect = winrt::make_self<FloodEffect>();
    floodEffect->Color = tint;

    auto composite = winrt::make_self<CompositeEffect>();
    composite->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    composite->Sources.push_back(top);
    composite->Sources.push_back(*floodEffect);

    auto factory = compositor.CreateEffectFactory(*composite);
    auto effectBrush = factory.CreateBrush();
    effectBrush.SetSourceParameter(L"backdrop", backdropBrush);
    return effectBrush;
}

}  // namespace GlassEffects

// ---------------------------------------------------------------------------
// Settings & global state
// ---------------------------------------------------------------------------
enum class StylePreset {
    Normal,
    Compact,
    Glass,
    CompactGlass,
};

struct ModSettings {
    StylePreset preset = StylePreset::Normal;
    int glassBlurAmount = 12;
    int glassOpacity = 22;
    int topMargin = 140;
    int horizontalShift = 0;
    bool flipLayout = true;
    bool removeBingResults = true;
    bool removeZeroStateRecommendations = true;
    bool restartIfLate = true;

    bool IsCompact() const {
        return preset == StylePreset::Compact ||
               preset == StylePreset::CompactGlass;
    }

    bool IsGlass() const {
        return preset == StylePreset::Glass ||
               preset == StylePreset::CompactGlass;
    }
};

static ModSettings g_settings;
static std::atomic<bool> g_unloading{false};
static bool g_started = false;
static CO_MTA_USAGE_COOKIE g_mtaCookie = nullptr;

static void LoadSettings() {
    PCWSTR presetStr = Wh_GetStringSetting(L"stylePreset");
    if (wcscmp(presetStr, L"compact") == 0) {
        g_settings.preset = StylePreset::Compact;
    } else if (wcscmp(presetStr, L"glass") == 0) {
        g_settings.preset = StylePreset::Glass;
    } else if (wcscmp(presetStr, L"compactGlass") == 0) {
        g_settings.preset = StylePreset::CompactGlass;
    } else {
        g_settings.preset = StylePreset::Normal;
    }
    Wh_FreeStringSetting(presetStr);

    g_settings.glassBlurAmount =
        std::clamp(Wh_GetIntSetting(L"glassBlurAmount"), 0, 80);
    g_settings.glassOpacity =
        std::clamp(Wh_GetIntSetting(L"glassOpacity"), 0, 100);
    g_settings.topMargin = Wh_GetIntSetting(L"topMargin");
    g_settings.horizontalShift = Wh_GetIntSetting(L"horizontalShift");
    g_settings.flipLayout = Wh_GetIntSetting(L"flipLayout") != 0;
    g_settings.removeBingResults = Wh_GetIntSetting(L"removeBingResults") != 0;
    g_settings.removeZeroStateRecommendations =
        Wh_GetIntSetting(L"removeZeroStateRecommendations") != 0;
    g_settings.restartIfLate = Wh_GetIntSetting(L"restartIfLate") != 0;
}

static bool IsComposerProcess() {
    const wchar_t* cmd = GetCommandLineW();
    return cmd && StrStrIW(cmd, L"SystemComposerControl") != nullptr;
}

static bool ContainsIgnoreCase(std::wstring const& haystack,
                               const wchar_t* needle) {
    return !haystack.empty() &&
           StrStrIW(haystack.c_str(), needle) != nullptr;
}

// ---------------------------------------------------------------------------
// Cross-thread helper (runs a callback synchronously on the XAML UI thread)
// ---------------------------------------------------------------------------
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    static const UINT runFromWindowThreadMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Param {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadMsg) {
                    auto* p = reinterpret_cast<Param*>(cwp->lParam);
                    p->proc(p->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    Param param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// ---------------------------------------------------------------------------
// Part 1: PaletteCatalog filtering (strips Bing / WebSearch & ZeroState)
// ---------------------------------------------------------------------------
namespace CatalogFilter {

constexpr GUID IID_IPaletteCatalogStatics = {
    0x084D2066,
    0x3184,
    0x50F3,
    {0xA0, 0xFF, 0x98, 0x04, 0xFF, 0x4C, 0x00, 0x02}};
constexpr GUID IID_IPaletteCatalogPrivate = {
    0xDCAA0CAE,
    0x03E9,
    0x40B2,
    {0x94, 0x96, 0x67, 0x6C, 0xD0, 0x56, 0x82, 0x78}};

struct IPaletteKinds : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Values(UINT32* size,
                                                 HSTRING** values) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPrimaryKind(HSTRING* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsOfKind(HSTRING kindSpec,
                                               boolean* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsOfKinds(UINT32 size,
                                                HSTRING* kindSpecs,
                                                INT32 selector,
                                                boolean* result) = 0;
};

struct IPaletteExtensionDefinition : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE CreateExtension(void* host,
                                                      void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ItemFactory(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PackageFamilyName(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ApplicationId(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Icon(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Description(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AcceptedKindSpecs(UINT32* size,
                                                            HSTRING** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Publisher(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Kinds(IPaletteKinds** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_ContainedKinds(IPaletteKinds** value) = 0;
};

struct IHandler2Ptr : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(void* a, void* b) = 0;
};

static std::wstring TakeHString(HSTRING h) {
    if (!h) {
        return {};
    }
    UINT32 len = 0;
    const wchar_t* buf = WindowsGetStringRawBuffer(h, &len);
    std::wstring out(buf ? buf : L"", len);
    WindowsDeleteString(h);
    return out;
}

static std::wstring BorrowHString(HSTRING h) {
    if (!h) {
        return {};
    }
    UINT32 len = 0;
    const wchar_t* buf = WindowsGetStringRawBuffer(h, &len);
    return std::wstring(buf ? buf : L"", len);
}

static std::vector<std::wstring> ReadKinds(IPaletteKinds* kinds) {
    std::vector<std::wstring> out;
    if (!kinds) {
        return out;
    }
    UINT32 count = 0;
    HSTRING* vals = nullptr;
    if (SUCCEEDED(kinds->get_Values(&count, &vals)) && vals) {
        out.reserve(count);
        for (UINT32 i = 0; i < count; i++) {
            out.push_back(TakeHString(vals[i]));
        }
        CoTaskMemFree(vals);
    }
    return out;
}

static std::mutex g_blockedIdsLock;
static std::set<std::wstring> g_blockedBingIds;

static void RecordBlockedBingId(std::wstring const& extId) {
    if (extId.empty()) {
        return;
    }
    std::lock_guard lock(g_blockedIdsLock);
    g_blockedBingIds.insert(extId);
}

static bool IsKnownBlockedBingId(std::wstring const& extId) {
    if (extId.empty()) {
        return false;
    }
    if (ContainsIgnoreCase(extId, L"Bing") ||
        ContainsIgnoreCase(extId, L"WebSearch")) {
        return true;
    }
    std::lock_guard lock(g_blockedIdsLock);
    return g_blockedBingIds.count(extId) > 0;
}

struct DefInfo {
    std::wstring extId;
    std::wstring displayName;
    std::wstring pkgFamily;
    std::vector<std::wstring> kinds;
    std::vector<std::wstring> containedKinds;
    bool isBingOrWeb = false;
    bool isPureZeroState = false;
};

static DefInfo InspectDefinition(IPaletteExtensionDefinition* def) {
    DefInfo info;
    if (!def) {
        return info;
    }

    HSTRING h = nullptr;
    if (SUCCEEDED(def->get_ExtensionId(&h))) {
        info.extId = TakeHString(h);
    }
    h = nullptr;
    if (SUCCEEDED(def->get_DisplayName(&h))) {
        info.displayName = TakeHString(h);
    }
    h = nullptr;
    if (SUCCEEDED(def->get_PackageFamilyName(&h))) {
        info.pkgFamily = TakeHString(h);
    }

    winrt::com_ptr<IPaletteKinds> kinds;
    if (SUCCEEDED(def->get_Kinds(kinds.put())) && kinds) {
        info.kinds = ReadKinds(kinds.get());
    }
    winrt::com_ptr<IPaletteKinds> contained;
    if (SUCCEEDED(def->get_ContainedKinds(contained.put())) && contained) {
        info.containedKinds = ReadKinds(contained.get());
    }

    if (_wcsnicmp(info.extId.c_str(), L"Windhawk.", 9) == 0) {
        return info;
    }

    if (ContainsIgnoreCase(info.extId, L"Bing") ||
        ContainsIgnoreCase(info.extId, L"WebSearch") ||
        ContainsIgnoreCase(info.displayName, L"Bing") ||
        ContainsIgnoreCase(info.displayName, L"WebSearch") ||
        ContainsIgnoreCase(info.displayName, L"Web Search") ||
        ContainsIgnoreCase(info.pkgFamily, L"Bing") ||
        ContainsIgnoreCase(info.pkgFamily, L"WebSearch")) {
        info.isBingOrWeb = true;
    }

    bool hasZeroState = false;
    bool hasQueryResult = false;
    for (auto const& k : info.kinds) {
        if (ContainsIgnoreCase(k, L"WebSearch")) {
            info.isBingOrWeb = true;
        }
        if (ContainsIgnoreCase(k, L"ZeroState")) {
            hasZeroState = true;
        }
        if (ContainsIgnoreCase(k, L"QueryResult")) {
            hasQueryResult = true;
        }
    }
    for (auto const& ck : info.containedKinds) {
        if (ContainsIgnoreCase(ck, L"WebLink") ||
            ContainsIgnoreCase(ck, L"WebSearch")) {
            info.isBingOrWeb = true;
        }
    }

    info.isPureZeroState = hasZeroState && !hasQueryResult;

    if (info.isBingOrWeb) {
        RecordBlockedBingId(info.extId);
    }

    return info;
}

using GetPalette_t = HRESULT(STDMETHODCALLTYPE*)(void*, HSTRING, void**);
using GetPalettes_t = HRESULT(STDMETHODCALLTYPE*)(void*, UINT32*, void***);
using AddChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, ::IUnknown*, INT64*);
using RemoveChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, INT64);
using OpenDefault_t = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
using GetOrdered_t = void(STDMETHODCALLTYPE*)(void*, HSTRING, UINT32*, void***);
using IsEnabled_t = BOOL(STDMETHODCALLTYPE*)(void*, HSTRING);

static GetPalette_t o_GetPalette = nullptr;
static GetPalettes_t o_GetPalettes = nullptr;
static AddChanged_t o_AddChanged = nullptr;
static RemoveChanged_t o_RemoveChanged = nullptr;
static GetOrdered_t o_GetOrdered = nullptr;
static IsEnabled_t o_IsEnabled = nullptr;
static IsEnabled_t o_IsUserDisabled = nullptr;

static void* g_catalogVt = nullptr;
static void* g_privateVt = nullptr;

static inline bool IsVtable(void* self, void* vt) {
    return vt && self && *reinterpret_cast<void**>(self) == vt;
}

struct ChangedSub {
    winrt::com_ptr<::IUnknown> catalog;
    winrt::com_ptr<::IUnknown> handler;
    INT64 token;
};

static std::mutex g_subsLock;
[[clang::no_destroy]] static std::vector<ChangedSub> g_subs;

static void ClearDefinitionsArray(UINT32* n, void*** arr) {
    if (!n || !arr) {
        return;
    }
    if (*arr) {
        for (UINT32 i = 0; i < *n; i++) {
            if ((*arr)[i]) {
                reinterpret_cast<::IUnknown*>((*arr)[i])->Release();
            }
        }
        CoTaskMemFree(*arr);
        *arr = nullptr;
    }
    *n = 0;
}

static void FilterDefinitionsArray(UINT32* n,
                                   void*** arr,
                                   const wchar_t* callerTag) {
    if (!n || !arr || !*arr || *n == 0) {
        return;
    }

    UINT32 originalCount = *n;
    UINT32 kept = 0;

    for (UINT32 i = 0; i < originalCount; i++) {
        auto* def =
            reinterpret_cast<IPaletteExtensionDefinition*>((*arr)[i]);
        if (!def) {
            continue;
        }

        DefInfo info = InspectDefinition(def);
        bool drop =
            (g_settings.removeBingResults && info.isBingOrWeb) ||
            (g_settings.removeZeroStateRecommendations && info.isPureZeroState);

        if (drop) {
            Wh_Log(L"[%s] Filtered provider: id='%s' name='%s' (bing=%d zero=%d)",
                   callerTag, info.extId.c_str(), info.displayName.c_str(),
                   info.isBingOrWeb ? 1 : 0, info.isPureZeroState ? 1 : 0);
            def->Release();
        } else {
            (*arr)[kept++] = (*arr)[i];
        }
    }

    if (kept == 0) {
        CoTaskMemFree(*arr);
        *arr = nullptr;
        *n = 0;
    } else {
        *n = kept;
    }
}

static HRESULT STDMETHODCALLTYPE h_GetPalettes(void* self,
                                               UINT32* n,
                                               void*** arr) {
    HRESULT hr = o_GetPalettes(self, n, arr);
    if (SUCCEEDED(hr) && !g_unloading && IsVtable(self, g_catalogVt)) {
        FilterDefinitionsArray(n, arr, L"GetPalettes");
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE h_GetPalette(void* self,
                                              HSTRING id,
                                              void** result) {
    if (!g_unloading && g_settings.removeBingResults &&
        IsVtable(self, g_catalogVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        if (result) {
            *result = nullptr;
        }
        return S_OK;
    }
    return o_GetPalette(self, id, result);
}

static HRESULT STDMETHODCALLTYPE h_AddChanged(void* self,
                                              ::IUnknown* handler,
                                              INT64* token) {
    HRESULT hr = o_AddChanged(self, handler, token);
    if (SUCCEEDED(hr) && handler && !g_unloading &&
        IsVtable(self, g_catalogVt)) {
        ChangedSub sub;
        sub.catalog.copy_from(reinterpret_cast<::IUnknown*>(self));
        sub.handler.copy_from(handler);
        sub.token = token ? *token : 0;
        std::lock_guard lock(g_subsLock);
        g_subs.push_back(std::move(sub));
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE h_RemoveChanged(void* self, INT64 token) {
    if (IsVtable(self, g_catalogVt)) {
        std::lock_guard lock(g_subsLock);
        std::erase_if(g_subs, [&](ChangedSub const& s) {
            return s.catalog.get() == self && s.token == token;
        });
    }
    return o_RemoveChanged(self, token);
}

static void STDMETHODCALLTYPE h_GetOrdered(void* self,
                                           HSTRING kind,
                                           UINT32* n,
                                           void*** arr) {
    o_GetOrdered(self, kind, n, arr);
    if (g_unloading || !IsVtable(self, g_privateVt)) {
        return;
    }

    std::wstring kindStr = BorrowHString(kind);
    if (g_settings.removeZeroStateRecommendations &&
        ContainsIgnoreCase(kindStr, L"ZeroState")) {
        ClearDefinitionsArray(n, arr);
        return;
    }

    if (g_settings.removeBingResults &&
        ContainsIgnoreCase(kindStr, L"WebSearch")) {
        ClearDefinitionsArray(n, arr);
        return;
    }

    FilterDefinitionsArray(n, arr, kindStr.c_str());
}

static BOOL STDMETHODCALLTYPE h_IsEnabled(void* self, HSTRING id) {
    if (!g_unloading && g_settings.removeBingResults &&
        IsVtable(self, g_privateVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        return FALSE;
    }
    return o_IsEnabled(self, id);
}

static BOOL STDMETHODCALLTYPE h_IsUserDisabled(void* self, HSTRING id) {
    if (!g_unloading && g_settings.removeBingResults &&
        IsVtable(self, g_privateVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        return TRUE;
    }
    return o_IsUserDisabled(self, id);
}

template <class F>
static bool HookSlot(void* target, F hook, F* orig, const wchar_t* name) {
    if (!target ||
        !Wh_SetFunctionHook(target, reinterpret_cast<void*>(hook),
                            reinterpret_cast<void**>(orig))) {
        Wh_Log(L"Failed to hook PaletteCatalog::%s", name);
        return false;
    }
    return true;
}

static bool SetCatalogHooks() {
    HMODULE mod = LoadLibraryExW(L"OSClient.API.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod) {
        Wh_Log(L"OSClient.API.dll not found; catalog filtering skipped");
        return false;
    }

    using DGAF = HRESULT(WINAPI*)(HSTRING, ::IUnknown**);
    auto dgaf =
        reinterpret_cast<DGAF>(GetProcAddress(mod, "DllGetActivationFactory"));
    if (!dgaf) {
        return false;
    }

    winrt::hstring cls = L"Windows.UI.Palettes.PaletteCatalog";
    winrt::com_ptr<::IUnknown> factory;
    HRESULT hr = dgaf(static_cast<HSTRING>(winrt::get_abi(cls)), factory.put());
    winrt::com_ptr<::IInspectable> statics;
    if (FAILED(hr) || !factory ||
        FAILED(factory->QueryInterface(IID_IPaletteCatalogStatics,
                                       statics.put_void())) ||
        !statics) {
        Wh_Log(L"PaletteCatalog statics unavailable (0x%08lX)", hr);
        return false;
    }

    void** svt = *reinterpret_cast<void***>(statics.get());
    winrt::com_ptr<::IUnknown> catalog;
    winrt::com_ptr<::IUnknown> priv;
    hr = reinterpret_cast<OpenDefault_t>(svt[10])(statics.get(),
                                                  catalog.put_void());
    if (FAILED(hr) || !catalog) {
        Wh_Log(L"PaletteCatalog.OpenDefault failed (0x%08lX)", hr);
        return false;
    }
    if (FAILED(catalog->QueryInterface(IID_IPaletteCatalogPrivate,
                                       priv.put_void())) ||
        !priv) {
        Wh_Log(L"IPaletteCatalogPrivate unavailable");
        return false;
    }

    void** cvt = *reinterpret_cast<void***>(catalog.get());
    void** pvt = *reinterpret_cast<void***>(priv.get());
    g_catalogVt = cvt;
    g_privateVt = pvt;

    bool ok =
        HookSlot(cvt[6], h_GetPalette, &o_GetPalette, L"GetPalette") &&
        HookSlot(cvt[7], h_GetPalettes, &o_GetPalettes, L"GetPalettes") &&
        HookSlot(cvt[8], h_AddChanged, &o_AddChanged, L"add_Changed") &&
        HookSlot(cvt[9], h_RemoveChanged, &o_RemoveChanged,
                 L"remove_Changed") &&
        HookSlot(pvt[7], h_GetOrdered, &o_GetOrdered,
                 L"GetOrderedSourceDefinitions") &&
        HookSlot(pvt[8], h_IsEnabled, &o_IsEnabled, L"IsEnabled") &&
        HookSlot(pvt[9], h_IsUserDisabled, &o_IsUserDisabled,
                 L"IsUserDisabled");

    if (ok) {
        Wh_Log(L"PaletteCatalog hooks installed");
    }
    return ok;
}

static void RaiseCatalogChanged() {
    std::vector<ChangedSub> subs;
    {
        std::lock_guard lock(g_subsLock);
        subs = g_subs;
    }
    for (auto const& sub : subs) {
        try {
            reinterpret_cast<IHandler2Ptr*>(sub.handler.get())
                ->Invoke(sub.catalog.get(), nullptr);
        } catch (...) {
        }
    }
}

static bool HasSubscribers() {
    std::lock_guard lock(g_subsLock);
    return !g_subs.empty();
}

static void ClearSubscribers() {
    std::lock_guard lock(g_subsLock);
    std::vector<ChangedSub>().swap(g_subs);
}

}  // namespace CatalogFilter

// ---------------------------------------------------------------------------
// Part 3: Spotlight positioning, layout flip, Compact & Hyper Glassmorphism
// ---------------------------------------------------------------------------
namespace SpotlightUI {

namespace mux = winrt::Microsoft::UI::Xaml;

static std::atomic<HWND> g_searchWnd{nullptr};
static winrt::event_token g_gettingFocusToken{};
static winrt::event_token g_gotFocusToken{};
static bool g_inApplyStyle = false;

static winrt::weak_ref<mux::FrameworkElement> g_rootGridWeakRef;
static winrt::weak_ref<mux::FrameworkElement> g_clippingAnchorWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_acrylicAnchorWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_backPlateWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_composerWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_composerCommandBarWeakRef;
static winrt::weak_ref<mux::Controls::Control> g_entryWeakRef;
static winrt::weak_ref<mux::Controls::Control> g_resultsListWeakRef;

static int64_t g_rootGridMarginToken = 0;
static int64_t g_horizontalAlignmentToken = 0;
static int64_t g_verticalAlignmentToken = 0;
static int64_t g_marginToken = 0;
static int64_t g_composerMarginToken = 0;
static int64_t g_composerCommandBarMarginToken = 0;
static int64_t g_resultsListMarginToken = 0;
static int64_t g_backPlateBgToken = 0;
static int64_t g_backPlateBorderToken = 0;
static int64_t g_composerBgToken = 0;
static int64_t g_composerBorderToken = 0;
static winrt::event_token g_backPlateLayoutUpdatedToken{};
static winrt::event_token g_backPlateThemeChangedToken{};

// Saved original positioning & layout values
static std::optional<mux::HorizontalAlignment> g_origHorizontalAlignment;
static std::optional<mux::VerticalAlignment> g_origVerticalAlignment;
static std::optional<mux::Thickness> g_origClippingMargin;
static std::optional<mux::Thickness> g_origComposerMargin;
static std::optional<mux::Thickness> g_origComposerCommandBarMargin;
static std::optional<mux::Thickness> g_origResultsListMargin;

// Saved original Compact-affected values
static std::optional<double> g_origCmdBarRowMinHeight;
static std::optional<mux::GridLength> g_origCmdBarRowHeight;
static std::optional<mux::HorizontalAlignment> g_origCmdBarHorizAlign;
static std::optional<mux::VerticalAlignment> g_origCmdBarVertAlign;
static std::optional<mux::Thickness> g_origCmdBarPadding;
static std::vector<mux::Visibility> g_origCmdBarChildVis;
static std::vector<mux::VerticalAlignment> g_origCmdBarChildVertAlign;
static std::optional<double> g_origComposerMinHeight;
static std::optional<mux::Thickness> g_origComposerPadding;
static std::optional<double> g_origEntryMinHeight;
static std::optional<mux::Thickness> g_origEntryPadding;
static std::optional<mux::Thickness> g_origEntryMargin;
static std::optional<mux::VerticalAlignment> g_origEntryVertAlign;
static std::optional<mux::VerticalAlignment> g_origEntryVertContentAlign;
static bool g_compactApplied = false;

// Saved original Glassmorphism-affected values (preserves TemplateBindings &
// Style setters cleanly via ReadLocalValue / ClearValue)
struct SavedDepProp {
    bool saved = false;
    bool wasUnset = true;
    winrt::Windows::Foundation::IInspectable localValue{nullptr};

    void Save(mux::DependencyObject const& obj,
              mux::DependencyProperty const& prop) {
        if (saved || !obj) {
            return;
        }
        auto val = obj.ReadLocalValue(prop);
        if (val == mux::DependencyProperty::UnsetValue()) {
            wasUnset = true;
            localValue = nullptr;
        } else {
            wasUnset = false;
            localValue = val;
        }
        saved = true;
    }

    void Restore(mux::DependencyObject const& obj,
                 mux::DependencyProperty const& prop) {
        if (!saved || !obj) {
            return;
        }
        if (wasUnset) {
            obj.ClearValue(prop);
        } else {
            obj.SetValue(prop, localValue);
        }
    }

    void Reset() {
        saved = false;
        wasUnset = true;
        localValue = nullptr;
    }
};

static bool g_origGlassSaved = false;
static bool g_glassApplied = false;
static int g_appliedGlassBlur = -1;
static int g_appliedGlassOpacity = -1;
static bool g_appliedGlassIsLight = false;
static winrt::weak_ref<mux::Controls::Border> g_glassHostBorderWeakRef;
[[clang::no_destroy]] static winrt::com_ptr<
    GlassEffects::IContentExternalBackdropLink>
    g_externalBackdropLink;
[[clang::no_destroy]] static winrt::Windows::UI::Composition::Compositor
    g_wucCompositor{nullptr};
[[clang::no_destroy]] static winrt::Windows::UI::Composition::
    CompositionEffectBrush g_activeEffectBrush{nullptr};
[[clang::no_destroy]] static winrt::Microsoft::UI::Composition::
    SystemBackdrops::DesktopAcrylicController g_fallbackAcrylicCtrl{nullptr};
[[clang::no_destroy]] static SavedDepProp g_savedAcrylicAnchorBg;
[[clang::no_destroy]] static SavedDepProp g_savedBackPlateBg;
[[clang::no_destroy]] static SavedDepProp g_savedBackPlateBorderBrush;
[[clang::no_destroy]] static SavedDepProp g_savedBackPlateBorderThickness;
[[clang::no_destroy]] static SavedDepProp g_savedComposerBg;
[[clang::no_destroy]] static SavedDepProp g_savedComposerBorderBrush;
[[clang::no_destroy]] static SavedDepProp g_savedComposerBorderThickness;
[[clang::no_destroy]] static SavedDepProp g_savedEntryBg;
[[clang::no_destroy]] static SavedDepProp g_savedResultsListBg;
[[clang::no_destroy]] static std::map<std::wstring,
                                      winrt::Windows::Foundation::IInspectable>
    g_origBackPlateResources;
static std::set<std::wstring> g_insertedBackPlateResourceKeys;

// Original 5 RowDefinition objects of BackPlate
static std::vector<winrt::weak_ref<mux::Controls::RowDefinition>> g_origRowDefs;
static bool g_rowsCurrentlyFlipped = false;
static uint32_t g_lastBackPlateChildCount = 0;

static bool IsSearchWindow(HWND hWnd) {
    DWORD processId = 0;
    if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR className[64];
    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 &&
           _wcsicmp(className, L"ShellUXFrameWindowClass") == 0;
}

static HWND FindSearchWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (!IsSearchWindow(hWnd)) {
                return TRUE;
            }
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

static mux::FrameworkElement FindDirectChildByName(
    mux::DependencyObject const& parent,
    PCWSTR name) {
    int count = mux::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = mux::Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<mux::FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

static mux::FrameworkElement FindDescendantByName(
    mux::DependencyObject const& root,
    PCWSTR name,
    int maxDepth = 16) {
    if (!root || maxDepth <= 0) {
        return nullptr;
    }

    int count = mux::Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = mux::Media::VisualTreeHelper::GetChild(root, i);
        if (!child) {
            continue;
        }
        if (auto fe = child.try_as<mux::FrameworkElement>()) {
            if (fe.Name() == name) {
                return fe;
            }
        }
        if (auto found = FindDescendantByName(child, name, maxDepth - 1)) {
            return found;
        }
    }
    return nullptr;
}

static uint8_t ClampByte(double v) {
    if (v <= 0.0) {
        return 0;
    }
    if (v >= 255.0) {
        return 255;
    }
    return static_cast<uint8_t>(std::lround(v));
}

static winrt::Windows::UI::Color MakeColor(uint8_t a,
                                           uint8_t r,
                                           uint8_t g,
                                           uint8_t b) {
    return winrt::Windows::UI::Color{a, r, g, b};
}

static mux::Media::SolidColorBrush MakeSolidBrush(uint8_t a,
                                                  uint8_t r,
                                                  uint8_t g,
                                                  uint8_t b) {
    return mux::Media::SolidColorBrush(MakeColor(a, r, g, b));
}

static mux::Media::LinearGradientBrush MakeGlassGradient(
    winrt::Windows::UI::Color topLeft,
    winrt::Windows::UI::Color mid,
    winrt::Windows::UI::Color bottomRight,
    float endX = 1.0f,
    float endY = 1.0f) {
    mux::Media::LinearGradientBrush brush;
    brush.StartPoint(winrt::Windows::Foundation::Point{0.0f, 0.0f});
    brush.EndPoint(winrt::Windows::Foundation::Point{endX, endY});

    auto stops = brush.GradientStops();
    mux::Media::GradientStop s0;
    s0.Color(topLeft);
    s0.Offset(0.0);
    stops.Append(s0);

    mux::Media::GradientStop s1;
    s1.Color(mid);
    s1.Offset(0.48);
    stops.Append(s1);

    mux::Media::GradientStop s2;
    s2.Color(bottomRight);
    s2.Offset(1.0);
    stops.Append(s2);

    return brush;
}

static void ApplyBackPlateRowOrder(mux::Controls::Grid const& backPlate,
                                   bool wantFlipped) {
    if (!backPlate) {
        return;
    }

    auto rowDefs = backPlate.RowDefinitions();
    if (g_origRowDefs.empty()) {
        if (rowDefs.Size() != 5) {
            return;
        }
        g_origRowDefs.reserve(5);
        for (uint32_t i = 0; i < 5; i++) {
            g_origRowDefs.emplace_back(rowDefs.GetAt(i));
        }
        g_rowsCurrentlyFlipped = false;
    }

    if (g_rowsCurrentlyFlipped == wantFlipped) {
        return;
    }

    std::vector<mux::Controls::RowDefinition> orig;
    orig.reserve(5);
    for (auto const& weak : g_origRowDefs) {
        auto rd = weak.get();
        if (!rd) {
            return;
        }
        orig.push_back(std::move(rd));
    }

    rowDefs.Clear();
    if (wantFlipped) {
        rowDefs.Append(orig[3]);
        rowDefs.Append(orig[4]);
        rowDefs.Append(orig[0]);
        rowDefs.Append(orig[2]);
        rowDefs.Append(orig[1]);
    } else {
        for (uint32_t i = 0; i < 5; i++) {
            rowDefs.Append(orig[i]);
        }
    }

    g_rowsCurrentlyFlipped = wantFlipped;
}

static void SyncBackPlateChildRows(mux::Controls::Grid const& backPlate,
                                   bool wantFlipped) {
    if (!backPlate || g_origRowDefs.size() != 5) {
        return;
    }

    auto children = backPlate.Children();
    g_lastBackPlateChildCount = children.Size();

    for (uint32_t i = 0; i < children.Size(); i++) {
        auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
        if (!fe) {
            continue;
        }

        winrt::hstring name = fe.Name();
        int targetRow = -1;

        if (name == L"ComposerTipControl" || name == L"ComposerStatusControl") {
            targetRow = wantFlipped ? 0 : 3;
        } else if (name == L"Composer" || name == L"ComposerCommandBar") {
            targetRow = wantFlipped ? 1 : 4;
        } else if (name == L"NavigationBar") {
            targetRow = wantFlipped ? 2 : 0;
        } else if (name == L"StatusBannerArea") {
            targetRow = wantFlipped ? 3 : 2;
        } else if (name == L"ResultsHeightPresenter" ||
                   name == L"CategoryEmptyState") {
            targetRow = wantFlipped ? 4 : 1;
        }

        if (targetRow >= 0 && mux::Controls::Grid::GetRow(fe) != targetRow) {
            mux::Controls::Grid::SetRow(fe, targetRow);
        }
    }
}

static void ApplyLayoutFlip(bool restore) {
    auto backPlate = g_backPlateWeakRef.get();
    if (!backPlate) {
        return;
    }

    bool wantFlipped = !restore && g_settings.flipLayout;

    ApplyBackPlateRowOrder(backPlate, wantFlipped);
    SyncBackPlateChildRows(backPlate, wantFlipped);

    auto composer = g_composerWeakRef.get();
    auto composerCommandBar = g_composerCommandBarWeakRef.get();
    auto resultsList = g_resultsListWeakRef.get();

    if (composer) {
        if (!g_origComposerMargin) {
            g_origComposerMargin = composer.Margin();
        }
        if (wantFlipped) {
            auto origC = *g_origComposerMargin;
            composer.Margin(mux::Thickness{origC.Left, 0.0, origC.Right, 0.0});
        } else if (g_origComposerMargin) {
            composer.Margin(*g_origComposerMargin);
            if (restore) {
                g_origComposerMargin.reset();
            }
        }
    }

    if (composerCommandBar) {
        if (!g_origComposerCommandBarMargin) {
            g_origComposerCommandBarMargin = composerCommandBar.Margin();
        }
        if (wantFlipped) {
            auto origB = *g_origComposerCommandBarMargin;
            composerCommandBar.Margin(
                mux::Thickness{origB.Left, 0.0, origB.Right, 0.0});
        } else if (g_origComposerCommandBarMargin) {
            composerCommandBar.Margin(*g_origComposerCommandBarMargin);
            if (restore) {
                g_origComposerCommandBarMargin.reset();
            }
        }
    }

    if (resultsList) {
        if (!g_origResultsListMargin) {
            g_origResultsListMargin = resultsList.Margin();
        }
        if (wantFlipped) {
            auto origR = *g_origResultsListMargin;
            double composerTop =
                g_origComposerMargin ? g_origComposerMargin->Top : 4.0;
            resultsList.Margin(mux::Thickness{
                origR.Left,
                origR.Bottom + composerTop,
                origR.Right,
                origR.Top,
            });
        } else if (g_origResultsListMargin) {
            resultsList.Margin(*g_origResultsListMargin);
            if (restore) {
                g_origResultsListMargin.reset();
            }
        }
    }
}

// Compact mode: cuts Composer cleanly in half to a single sleek row (~48 DIPs)
// with vertically centered search text AND the Open button vertically centered
// on the right side of the same row.
static void ApplyCompactMode(bool restore) {
    auto composer = g_composerWeakRef.get();
    auto composerCommandBar = g_composerCommandBarWeakRef.get();
    auto entry = g_entryWeakRef.get();

    bool wantCompact = !restore && g_settings.IsCompact();

    if (!wantCompact && !g_compactApplied) {
        return;
    }

    if (composer) {
        auto cRows = composer.RowDefinitions();
        if (cRows.Size() >= 3) {
            auto cmdRow = cRows.GetAt(2);
            if (!g_origCmdBarRowMinHeight) {
                g_origCmdBarRowMinHeight = cmdRow.MinHeight();
                g_origCmdBarRowHeight = cmdRow.Height();
            }
            if (wantCompact) {
                cmdRow.MinHeight(0.0);
                cmdRow.Height(mux::GridLength{0.0, mux::GridUnitType::Pixel});
            } else {
                cmdRow.MinHeight(*g_origCmdBarRowMinHeight);
                cmdRow.Height(*g_origCmdBarRowHeight);
                if (restore) {
                    g_origCmdBarRowMinHeight.reset();
                    g_origCmdBarRowHeight.reset();
                }
            }
        }

        if (!g_origComposerPadding) {
            g_origComposerPadding = composer.Padding();
            g_origComposerMinHeight = composer.MinHeight();
        }
        if (wantCompact) {
            auto p = *g_origComposerPadding;
            composer.Padding(mux::Thickness{p.Left, 4.0, p.Right, 4.0});
            composer.MinHeight(46.0);
        } else {
            composer.Padding(*g_origComposerPadding);
            composer.MinHeight(*g_origComposerMinHeight);
            if (restore) {
                g_origComposerPadding.reset();
                g_origComposerMinHeight.reset();
            }
        }
    }

    if (entry) {
        if (!g_origEntryPadding) {
            g_origEntryMinHeight = entry.MinHeight();
            g_origEntryPadding = entry.Padding();
            g_origEntryMargin = entry.Margin();
            g_origEntryVertAlign = entry.VerticalAlignment();
            g_origEntryVertContentAlign = entry.VerticalContentAlignment();
        }
        if (wantCompact) {
            // Native EntryTextBoxPadding is (12, 12, 12, 0) with Margin
            // (0, 0, 0, -2), which pushes text to the bottom when Row 2 is
            // collapsed. Symmetric (12, 6, 86, 6) centers the text cleanly
            // while reserving space on the right for the Open button.
            auto origP = *g_origEntryPadding;
            entry.MinHeight(36.0);
            entry.Padding(mux::Thickness{
                origP.Left,
                6.0,
                std::max(origP.Right, 86.0),
                6.0,
            });
            entry.Margin(mux::Thickness{0.0, 0.0, 0.0, 0.0});
            entry.VerticalAlignment(mux::VerticalAlignment::Center);
            entry.VerticalContentAlignment(mux::VerticalAlignment::Center);
        } else {
            entry.MinHeight(*g_origEntryMinHeight);
            entry.Padding(*g_origEntryPadding);
            entry.Margin(*g_origEntryMargin);
            entry.VerticalAlignment(*g_origEntryVertAlign);
            entry.VerticalContentAlignment(*g_origEntryVertContentAlign);
            if (restore) {
                g_origEntryMinHeight.reset();
                g_origEntryPadding.reset();
                g_origEntryMargin.reset();
                g_origEntryVertAlign.reset();
                g_origEntryVertContentAlign.reset();
            }
        }
    }

    if (composerCommandBar) {
        if (!g_origCmdBarHorizAlign) {
            g_origCmdBarHorizAlign = composerCommandBar.HorizontalAlignment();
            g_origCmdBarVertAlign = composerCommandBar.VerticalAlignment();
            g_origCmdBarPadding = composerCommandBar.Padding();

            auto children = composerCommandBar.Children();
            g_origCmdBarChildVis.clear();
            g_origCmdBarChildVertAlign.clear();
            for (uint32_t i = 0; i < children.Size(); i++) {
                auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
                g_origCmdBarChildVis.push_back(
                    fe ? fe.Visibility() : mux::Visibility::Visible);
                g_origCmdBarChildVertAlign.push_back(
                    fe ? fe.VerticalAlignment()
                       : mux::VerticalAlignment::Bottom);
            }
        }

        if (wantCompact) {
            // Keep ComposerCommandBar VISIBLE so the Open button stays right
            // there! Anchor it Right + Center so it sits vertically centered
            // next to the text without intercepting clicks over Entry.
            auto origP = *g_origCmdBarPadding;
            composerCommandBar.HorizontalAlignment(
                mux::HorizontalAlignment::Right);
            composerCommandBar.VerticalAlignment(
                mux::VerticalAlignment::Center);
            composerCommandBar.Padding(
                mux::Thickness{0.0, 0.0, origP.Right, 0.0});

            auto children = composerCommandBar.Children();
            for (uint32_t i = 0; i < children.Size(); i++) {
                auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
                if (!fe) {
                    continue;
                }
                // Children 0 & 1 are left-aligned Leading/Context commands;
                // Child 2 is the right-aligned StackPanel holding Open.
                if (fe.HorizontalAlignment() ==
                    mux::HorizontalAlignment::Left) {
                    fe.Visibility(mux::Visibility::Collapsed);
                } else {
                    fe.VerticalAlignment(mux::VerticalAlignment::Center);
                }
            }
        } else {
            composerCommandBar.HorizontalAlignment(*g_origCmdBarHorizAlign);
            composerCommandBar.VerticalAlignment(*g_origCmdBarVertAlign);
            composerCommandBar.Padding(*g_origCmdBarPadding);

            auto children = composerCommandBar.Children();
            for (uint32_t i = 0;
                 i < children.Size() && i < g_origCmdBarChildVis.size(); i++) {
                if (auto fe =
                        children.GetAt(i).try_as<mux::FrameworkElement>()) {
                    fe.Visibility(g_origCmdBarChildVis[i]);
                    fe.VerticalAlignment(g_origCmdBarChildVertAlign[i]);
                }
            }
            if (restore) {
                g_origCmdBarHorizAlign.reset();
                g_origCmdBarVertAlign.reset();
                g_origCmdBarPadding.reset();
                g_origCmdBarChildVis.clear();
                g_origCmdBarChildVertAlign.clear();
            }
        }
    }

    g_compactApplied = wantCompact;
}

static void SetBackPlateResource(mux::Controls::Grid const& backPlate,
                                 const wchar_t* keyName,
                                 mux::Media::Brush const& brush) {
    auto res = backPlate.Resources();
    auto key = winrt::box_value(winrt::hstring(keyName));
    std::wstring k(keyName);
    if (g_origBackPlateResources.find(k) == g_origBackPlateResources.end() &&
        g_insertedBackPlateResourceKeys.find(k) ==
            g_insertedBackPlateResourceKeys.end()) {
        if (res.HasKey(key)) {
            g_origBackPlateResources[k] = res.Lookup(key);
        } else {
            g_insertedBackPlateResourceKeys.insert(k);
        }
    }
    res.Insert(key, brush);
}

static void RestoreBackPlateResources(mux::Controls::Grid const& backPlate) {
    if (!backPlate) {
        return;
    }
    auto res = backPlate.Resources();
    for (auto const& [k, v] : g_origBackPlateResources) {
        res.Insert(winrt::box_value(winrt::hstring(k)), v);
    }
    for (auto const& k : g_insertedBackPlateResourceKeys) {
        auto key = winrt::box_value(winrt::hstring(k));
        if (res.HasKey(key)) {
            res.Remove(key);
        }
    }
    g_origBackPlateResources.clear();
    g_insertedBackPlateResourceKeys.clear();
}

static void ResetSavedGlassProps() {
    g_origGlassSaved = false;
    g_savedAcrylicAnchorBg.Reset();
    g_savedBackPlateBg.Reset();
    g_savedBackPlateBorderBrush.Reset();
    g_savedBackPlateBorderThickness.Reset();
    g_savedComposerBg.Reset();
    g_savedComposerBorderBrush.Reset();
    g_savedComposerBorderThickness.Reset();
    g_savedEntryBg.Reset();
    g_savedResultsListBg.Reset();
    g_origBackPlateResources.clear();
    g_insertedBackPlateResourceKeys.clear();
}

static void ReleaseActiveGlassBrush() {
    // 1. Disconnect PlacementVisual from XAML before closing the link to avoid
    //    any WinUI 3 disposal issues.
    if (auto border = g_glassHostBorderWeakRef.get()) {
        try {
            mux::Hosting::ElementCompositionPreview::SetElementChildVisual(
                border, nullptr);
        } catch (...) {
        }
        if (auto acrylicAnchor = g_acrylicAnchorWeakRef.get()) {
            try {
                auto borderElem = border.as<mux::UIElement>();
                auto children = acrylicAnchor.Children();
                for (uint32_t i = 0; i < children.Size(); i++) {
                    if (children.GetAt(i) == borderElem) {
                        children.RemoveAt(i);
                        break;
                    }
                }
            } catch (...) {
            }
        }
    }
    g_glassHostBorderWeakRef = nullptr;

    // 2. Close fallback DesktopAcrylicController if it was used
    if (g_fallbackAcrylicCtrl) {
        try {
            g_fallbackAcrylicCtrl.RemoveAllSystemBackdropTargets();
            g_fallbackAcrylicCtrl.as<winrt::Windows::Foundation::IClosable>()
                .Close();
        } catch (...) {
        }
        g_fallbackAcrylicCtrl = nullptr;
    }

    // 3. Clear SystemBackdrop and close ContentExternalBackdropLink
    if (g_externalBackdropLink) {
        try {
            winrt::Windows::Foundation::IInspectable insp{nullptr};
            winrt::copy_from_abi(insp, g_externalBackdropLink.get());
            if (auto target =
                    insp.try_as<winrt::Microsoft::UI::Composition::
                                    ICompositionSupportsSystemBackdrop>()) {
                target.SystemBackdrop(nullptr);
            }
            if (auto closable =
                    insp.try_as<winrt::Windows::Foundation::IClosable>()) {
                closable.Close();
            }
        } catch (...) {
        }
        g_externalBackdropLink = nullptr;
    }

    // 4. Close the active Windows.UI.Composition effect brush
    if (g_activeEffectBrush) {
        try {
            g_activeEffectBrush.Close();
        } catch (...) {
        }
        g_activeEffectBrush = nullptr;
    }

    g_appliedGlassBlur = -1;
    g_appliedGlassOpacity = -1;
}

static bool UpdateExternalGlassBackdrop(
    mux::Controls::Grid const& acrylicAnchor,
    mux::Controls::Grid const& backPlate,
    float blurAmount,
    float saturation,
    float lift,
    bool isLight,
    double opacityFactor,
    winrt::Windows::UI::Color crystalTint) {
    if (!acrylicAnchor || !backPlate) {
        return false;
    }

    try {
        auto border = g_glassHostBorderWeakRef.get();
        if (!border) {
            mux::Controls::Border hostBorder;
            hostBorder.IsHitTestVisible(false);
            hostBorder.HorizontalAlignment(mux::HorizontalAlignment::Stretch);
            hostBorder.VerticalAlignment(mux::VerticalAlignment::Stretch);
            hostBorder.Background(MakeSolidBrush(0, 0, 0, 0));
            acrylicAnchor.Children().InsertAt(0, hostBorder);
            g_glassHostBorderWeakRef = hostBorder;
            border = hostBorder;
        }

        auto hostVisual =
            mux::Hosting::ElementCompositionPreview::GetElementVisual(border);
        auto liftedCompositor = hostVisual.Compositor();

        if (!g_externalBackdropLink) {
            auto factory = winrt::get_activation_factory<
                winrt::Windows::Foundation::IInspectable>(
                L"Microsoft.UI.Content.ContentExternalBackdropLink");
            winrt::com_ptr<GlassEffects::IContentExternalBackdropLinkStatics>
                statics;
            HRESULT hr =
                reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                    ->QueryInterface(
                        GlassEffects::IID_IContentExternalBackdropLinkStatics,
                        statics.put_void());
            if (FAILED(hr) || !statics) {
                Wh_Log(L"IContentExternalBackdropLinkStatics failed (0x%08lX)",
                       hr);
                return false;
            }

            winrt::com_ptr<GlassEffects::IContentExternalBackdropLink> link;
            hr = statics->Create(winrt::get_abi(liftedCompositor), link.put());
            if (FAILED(hr) || !link) {
                Wh_Log(L"ContentExternalBackdropLink::Create failed (0x%08lX)",
                       hr);
                return false;
            }

            // Hard border mode keeps rounded corners crisp with zero dark bleed
            link->put_ExternalBackdropBorderMode(1);

            void* rawVis = nullptr;
            hr = link->get_PlacementVisual(&rawVis);
            if (FAILED(hr) || !rawVis) {
                Wh_Log(L"get_PlacementVisual failed (0x%08lX)", hr);
                return false;
            }

            winrt::Microsoft::UI::Composition::Visual placementVisual{
                rawVis, winrt::take_ownership_from_abi};
            placementVisual.RelativeSizeAdjustment(
                winrt::Windows::Foundation::Numerics::float2{1.0f, 1.0f});

            // Clip the external backdrop visual to BackPlate's exact rounded
            // corners and track live resize animations on the GPU thread.
            double cr = backPlate.CornerRadius().TopLeft;
            if (cr <= 0.0) {
                cr = acrylicAnchor.CornerRadius().TopLeft;
            }
            if (cr <= 0.0) {
                cr = 24.0;
            }
            auto geom = liftedCompositor.CreateRoundedRectangleGeometry();
            geom.CornerRadius(winrt::Windows::Foundation::Numerics::float2{
                static_cast<float>(cr), static_cast<float>(cr)});
            auto sizeAnim =
                liftedCompositor.CreateExpressionAnimation(L"host.Size");
            sizeAnim.SetReferenceParameter(L"host", hostVisual);
            geom.StartAnimation(L"Size", sizeAnim);
            placementVisual.Clip(liftedCompositor.CreateGeometricClip(geom));

            mux::Hosting::ElementCompositionPreview::SetElementChildVisual(
                border, placementVisual);
            g_externalBackdropLink = std::move(link);
            Wh_Log(L"Attached real-time ContentExternalBackdropLink (cr=%.1f)",
                   cr);
        }

        winrt::Windows::Foundation::IInspectable linkInsp{nullptr};
        winrt::copy_from_abi(linkInsp, g_externalBackdropLink.get());
        auto backdropTarget =
            linkInsp.try_as<winrt::Microsoft::UI::Composition::
                                ICompositionSupportsSystemBackdrop>();
        if (!backdropTarget) {
            Wh_Log(L"ICompositionSupportsSystemBackdrop unavailable on link");
            return false;
        }

        // Primary path: Windows.UI.Composition::Compositor +
        // CreateHostBackdropBrush() gives real-time DWM desktop/video/window
        // blur with our EXACT customizable Gaussian blur radius & tint!
        try {
            if (!g_wucCompositor) {
                g_wucCompositor = GlassEffects::CreateSystemCompositor();
            }

            auto newBrush = GlassEffects::CreateLiveHostGlassBrush(
                g_wucCompositor, blurAmount, saturation, lift, crystalTint);

            if (g_fallbackAcrylicCtrl) {
                g_fallbackAcrylicCtrl.RemoveAllSystemBackdropTargets();
                g_fallbackAcrylicCtrl
                    .as<winrt::Windows::Foundation::IClosable>()
                    .Close();
                g_fallbackAcrylicCtrl = nullptr;
            }

            backdropTarget.SystemBackdrop(newBrush);

            if (g_activeEffectBrush) {
                try {
                    g_activeEffectBrush.Close();
                } catch (...) {
                }
            }
            g_activeEffectBrush = std::move(newBrush);
            Wh_Log(L"Applied live HostBackdrop Gaussian blur (radius=%.1f)",
                   blurAmount);
            return true;
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Live HostBackdrop brush failed (0x%08lX); using "
                   L"DesktopAcrylicController Thin fallback",
                   hr);
        }

        // Automatic fallback: dedicated DesktopAcrylicController (Thin)
        // attached ONLY to our ContentExternalBackdropLink.
        namespace sb = winrt::Microsoft::UI::Composition::SystemBackdrops;
        if (sb::DesktopAcrylicController::IsSupported()) {
            if (!g_fallbackAcrylicCtrl) {
                g_fallbackAcrylicCtrl = sb::DesktopAcrylicController();
                g_fallbackAcrylicCtrl.AddSystemBackdropTarget(backdropTarget);
            }
            g_fallbackAcrylicCtrl.Kind(sb::DesktopAcrylicKind::Thin);
            auto tintRgb = isLight ? MakeColor(255, 245, 248, 255)
                                   : MakeColor(255, 20, 22, 28);
            g_fallbackAcrylicCtrl.TintColor(tintRgb);
            g_fallbackAcrylicCtrl.FallbackColor(tintRgb);
            g_fallbackAcrylicCtrl.TintOpacity(
                static_cast<float>(std::clamp(opacityFactor, 0.0, 1.0)));
            g_fallbackAcrylicCtrl.LuminosityOpacity(
                isLight ? 0.14f : 0.06f);

            sb::SystemBackdropConfiguration cfg;
            cfg.IsInputActive(true);
            cfg.Theme(isLight ? sb::SystemBackdropTheme::Light
                              : sb::SystemBackdropTheme::Dark);
            g_fallbackAcrylicCtrl.SetSystemBackdropConfiguration(cfg);
            return true;
        }

        return false;
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"UpdateExternalGlassBackdrop error 0x%08lX", hr);
        return false;
    }
}

// Hyper Glassmorphism: real-time desktop/video/window blur via
// ContentExternalBackdropLink + Windows.UI.Composition HostBackdropBrush +
// Direct2D Gaussian blur + vibrancy boost + Neutral Smoked Crystal (Dark) /
// Icy Crystal Frost (Light) + specular rims.
// Completely untouched in Normal and Compact presets!
static void ApplyGlassmorphism(bool restore) {
    auto backPlate = g_backPlateWeakRef.get();
    auto acrylicAnchor = g_acrylicAnchorWeakRef.get();
    auto composer = g_composerWeakRef.get();
    auto entry = g_entryWeakRef.get();
    auto resultsList = g_resultsListWeakRef.get();
    if (!backPlate) {
        if (restore) {
            ReleaseActiveGlassBrush();
            ResetSavedGlassProps();
            g_glassApplied = false;
        }
        return;
    }

    bool wantGlass = !restore && g_settings.IsGlass();

    if (!wantGlass) {
        if (g_glassApplied && g_origGlassSaved) {
            g_savedBackPlateBg.Restore(
                backPlate, mux::Controls::Panel::BackgroundProperty());
            g_savedBackPlateBorderBrush.Restore(
                backPlate, mux::Controls::Grid::BorderBrushProperty());
            g_savedBackPlateBorderThickness.Restore(
                backPlate, mux::Controls::Grid::BorderThicknessProperty());
            if (acrylicAnchor) {
                g_savedAcrylicAnchorBg.Restore(
                    acrylicAnchor, mux::Controls::Panel::BackgroundProperty());
            }
            if (composer) {
                g_savedComposerBg.Restore(
                    composer, mux::Controls::Panel::BackgroundProperty());
                g_savedComposerBorderBrush.Restore(
                    composer, mux::Controls::Grid::BorderBrushProperty());
                g_savedComposerBorderThickness.Restore(
                    composer, mux::Controls::Grid::BorderThicknessProperty());
            }
            if (entry) {
                g_savedEntryBg.Restore(
                    entry, mux::Controls::Control::BackgroundProperty());
            }
            if (resultsList) {
                g_savedResultsListBg.Restore(
                    resultsList, mux::Controls::Control::BackgroundProperty());
            }
            RestoreBackPlateResources(backPlate);
            ReleaseActiveGlassBrush();
            g_glassApplied = false;
        }
        if (restore) {
            ReleaseActiveGlassBrush();
            ResetSavedGlassProps();
        }
        return;
    }

    if (!g_origGlassSaved) {
        if (acrylicAnchor) {
            g_savedAcrylicAnchorBg.Save(
                acrylicAnchor, mux::Controls::Panel::BackgroundProperty());
        }
        g_savedBackPlateBg.Save(backPlate,
                                mux::Controls::Panel::BackgroundProperty());
        g_savedBackPlateBorderBrush.Save(
            backPlate, mux::Controls::Grid::BorderBrushProperty());
        g_savedBackPlateBorderThickness.Save(
            backPlate, mux::Controls::Grid::BorderThicknessProperty());
        if (composer) {
            g_savedComposerBg.Save(composer,
                                   mux::Controls::Panel::BackgroundProperty());
            g_savedComposerBorderBrush.Save(
                composer, mux::Controls::Grid::BorderBrushProperty());
            g_savedComposerBorderThickness.Save(
                composer, mux::Controls::Grid::BorderThicknessProperty());
        }
        if (entry) {
            g_savedEntryBg.Save(entry,
                                mux::Controls::Control::BackgroundProperty());
        }
        if (resultsList) {
            g_savedResultsListBg.Save(
                resultsList, mux::Controls::Control::BackgroundProperty());
        }
        g_origGlassSaved = true;
    }

    if (acrylicAnchor) {
        acrylicAnchor.Background(MakeSolidBrush(0, 0, 0, 0));
    }

    bool isLight = backPlate.ActualTheme() == mux::ElementTheme::Light;
    float blurAmount = static_cast<float>(g_settings.glassBlurAmount);
    double opacityFactor =
        std::clamp(g_settings.glassOpacity, 0, 100) / 100.0;

    // Dark Mode: Neutral Smoked Crystal (clear enough for live videos &
    // wallpapers to blur vividly through while keeping white text crisp).
    // Light Mode: Bright Icy Crystal Frost.
    winrt::Windows::UI::Color crystalTint =
        isLight ? MakeColor(ClampByte(opacityFactor * 255.0 * 1.10 + 14.0), 245,
                            248, 255)
                : MakeColor(ClampByte(opacityFactor * 255.0 * 1.00 + 6.0), 18,
                            20, 26);

    float saturation = isLight ? 1.20f : 1.28f;
    float lift = isLight ? 0.02f : 0.0f;

    bool needsBackdropRefresh = !g_externalBackdropLink ||
                                g_appliedGlassBlur !=
                                    g_settings.glassBlurAmount ||
                                g_appliedGlassOpacity !=
                                    g_settings.glassOpacity ||
                                g_appliedGlassIsLight != isLight;

    if (needsBackdropRefresh) {
        if (UpdateExternalGlassBackdrop(acrylicAnchor, backPlate, blurAmount,
                                        saturation, lift, isLight,
                                        opacityFactor, crystalTint)) {
            g_appliedGlassBlur = g_settings.glassBlurAmount;
            g_appliedGlassOpacity = g_settings.glassOpacity;
            g_appliedGlassIsLight = isLight;
        }
    }

    // Ultra-sheer diagonal glass reflection sheen on BackPlate so 100% of the
    // live blurred video/desktop behind it shines right through.
    backPlate.Background(MakeGlassGradient(
        MakeColor(isLight ? 44 : 24, 255, 255, 255),
        MakeColor(isLight ? 8 : 0, 255, 255, 255),
        MakeColor(isLight ? 28 : 12, 255, 255, 255)));

    // Crisp luminous specular glass rim around BackPlate
    backPlate.BorderBrush(MakeGlassGradient(
        MakeColor(isLight ? 225 : 165, 255, 255, 255),
        MakeColor(isLight ? 100 : 48, 240, 244, 255),
        MakeColor(isLight ? 185 : 118, 255, 255, 255)));
    backPlate.BorderThickness(mux::Thickness{1.35, 1.35, 1.35, 1.35});

    if (composer) {
        // Sheer smoked-crystal inner pill for the search input
        composer.Background(MakeGlassGradient(
            MakeColor(isLight ? 92 : 30, 255, 255, 255),
            MakeColor(isLight ? 52 : 12, 240, 244, 255),
            MakeColor(isLight ? 72 : 22, 255, 255, 255), 0.0f, 1.0f));
        composer.BorderBrush(MakeGlassGradient(
            MakeColor(isLight ? 195 : 102, 255, 255, 255),
            MakeColor(isLight ? 85 : 38, 255, 255, 255),
            MakeColor(isLight ? 150 : 72, 255, 255, 255)));
        composer.BorderThickness(mux::Thickness{1.05, 1.05, 1.05, 1.05});
    }

    if (entry) {
        entry.Background(MakeSolidBrush(0, 0, 0, 0));
    }

    if (resultsList) {
        resultsList.Background(MakeSolidBrush(0, 0, 0, 0));
    }

    // Sheer frosted glass result cards with crisp translucent rim borders
    uint8_t hoverBgA = isLight ? 80 : 32;
    uint8_t pressBgA = isLight ? 56 : 20;
    uint8_t selBgA = isLight ? 112 : 48;
    uint8_t selHoverBgA = isLight ? 136 : 60;
    uint8_t hoverBdA = isLight ? 130 : 68;
    uint8_t selBdA = isLight ? 175 : 98;

    SetBackPlateResource(backPlate, L"ComposerListViewItemBackground",
                         MakeSolidBrush(0, 0, 0, 0));
    SetBackPlateResource(backPlate,
                         L"ComposerListViewItemBackgroundPointerOver",
                         MakeSolidBrush(hoverBgA, 255, 255, 255));
    SetBackPlateResource(backPlate, L"ComposerListViewItemBackgroundPressed",
                         MakeSolidBrush(pressBgA, 255, 255, 255));
    SetBackPlateResource(backPlate, L"ComposerListViewItemBackgroundSelected",
                         MakeSolidBrush(selBgA, 255, 255, 255));
    SetBackPlateResource(backPlate,
                         L"ComposerListViewItemBackgroundSelectedPointerOver",
                         MakeSolidBrush(selHoverBgA, 255, 255, 255));
    SetBackPlateResource(backPlate,
                         L"ComposerListViewItemBackgroundSelectedPressed",
                         MakeSolidBrush(hoverBgA, 255, 255, 255));
    SetBackPlateResource(backPlate, L"ComposerListViewItemBorderBrush",
                         MakeSolidBrush(0, 0, 0, 0));
    SetBackPlateResource(backPlate,
                         L"ComposerListViewItemBorderBrushPointerOver",
                         MakeSolidBrush(hoverBdA, 255, 255, 255));
    SetBackPlateResource(backPlate, L"ComposerListViewItemBorderBrushSelected",
                         MakeSolidBrush(selBdA, 255, 255, 255));
    SetBackPlateResource(backPlate,
                         L"ComposerListViewItemBorderBrushSelectedPointerOver",
                         MakeSolidBrush(145, 255, 255, 255));

    g_glassApplied = true;
}

static void ApplySpotlightPosition(mux::FrameworkElement const& rootGrid,
                                   mux::FrameworkElement const& clippingAnchor,
                                   bool restore) {
    if (restore) {
        if (g_origHorizontalAlignment) {
            clippingAnchor.HorizontalAlignment(*g_origHorizontalAlignment);
            g_origHorizontalAlignment.reset();
        }
        if (g_origVerticalAlignment) {
            clippingAnchor.VerticalAlignment(*g_origVerticalAlignment);
            g_origVerticalAlignment.reset();
        }
        if (g_origClippingMargin) {
            clippingAnchor.Margin(*g_origClippingMargin);
            g_origClippingMargin.reset();
        }
        return;
    }

    if (!g_origHorizontalAlignment) {
        g_origHorizontalAlignment = clippingAnchor.HorizontalAlignment();
    }
    if (!g_origVerticalAlignment) {
        g_origVerticalAlignment = clippingAnchor.VerticalAlignment();
    }
    if (!g_origClippingMargin) {
        g_origClippingMargin = clippingAnchor.Margin();
    }

    HWND hWnd = g_searchWnd.load();
    if (!hWnd || !IsWindow(hWnd)) {
        return;
    }

    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return;
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
    double scale = dpiX / 96.0;

    RECT windowRect{};
    if (!GetWindowRect(hWnd, &windowRect)) {
        return;
    }

    mux::Thickness rootMargin = rootGrid.Margin();
    double rootWidth = (windowRect.right - windowRect.left) / scale -
                       rootMargin.Left - rootMargin.Right;

    double workLeft =
        (monitorInfo.rcWork.left - windowRect.left) / scale - rootMargin.Left;
    double workTop =
        (monitorInfo.rcWork.top - windowRect.top) / scale - rootMargin.Top;
    double workRight =
        (monitorInfo.rcWork.right - windowRect.left) / scale - rootMargin.Left;

    mux::Thickness padding{};
    if (auto grid = clippingAnchor.try_as<mux::Controls::Grid>()) {
        padding = grid.Padding();
    }

    double shiftX = static_cast<double>(g_settings.horizontalShift);
    double topMargin = static_cast<double>(g_settings.topMargin);

    // Raise the slimmer Compact bar by 24 DIPs so it visually aligns cleanly
    // where the full-height Normal bar sits.
    constexpr double kCompactTopRaise = 24.0;
    if (g_settings.IsCompact()) {
        topMargin = std::max(0.0, topMargin - kCompactTopRaise);
    }

    mux::Thickness margin{};
    margin.Left = workLeft - padding.Left + shiftX;
    margin.Right = rootWidth - workRight - padding.Right - shiftX;
    margin.Top = workTop + topMargin - padding.Top;
    margin.Bottom = 0.0;

    clippingAnchor.HorizontalAlignment(mux::HorizontalAlignment::Center);
    clippingAnchor.VerticalAlignment(mux::VerticalAlignment::Top);
    clippingAnchor.Margin(margin);
}

static void ApplyAll(bool restore = false) {
    auto rootGrid = g_rootGridWeakRef.get();
    auto clippingAnchor = g_clippingAnchorWeakRef.get();
    if (!rootGrid || !clippingAnchor) {
        return;
    }

    g_inApplyStyle = true;
    try {
        ApplySpotlightPosition(rootGrid, clippingAnchor, restore);
        ApplyLayoutFlip(restore);
        ApplyCompactMode(restore);
        ApplyGlassmorphism(restore);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"ApplyAll error 0x%08lX", hr);
    }
    g_inApplyStyle = false;
}

static void OnPropertyChanged(mux::DependencyObject const&,
                              mux::DependencyProperty const&) {
    if (!g_inApplyStyle && !g_unloading) {
        ApplyAll(false);
    }
}

static void UninitElements() {
    if (auto rootGrid = g_rootGridWeakRef.get()) {
        if (g_rootGridMarginToken) {
            rootGrid.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_rootGridMarginToken);
        }
    }
    if (auto clippingAnchor = g_clippingAnchorWeakRef.get()) {
        if (g_horizontalAlignmentToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::HorizontalAlignmentProperty(),
                g_horizontalAlignmentToken);
        }
        if (g_verticalAlignmentToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::VerticalAlignmentProperty(),
                g_verticalAlignmentToken);
        }
        if (g_marginToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_marginToken);
        }
    }
    if (auto composer = g_composerWeakRef.get()) {
        if (g_composerMarginToken) {
            composer.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_composerMarginToken);
        }
        if (g_composerBgToken) {
            composer.UnregisterPropertyChangedCallback(
                mux::Controls::Panel::BackgroundProperty(), g_composerBgToken);
        }
        if (g_composerBorderToken) {
            composer.UnregisterPropertyChangedCallback(
                mux::Controls::Grid::BorderBrushProperty(),
                g_composerBorderToken);
        }
    }
    if (auto composerCommandBar = g_composerCommandBarWeakRef.get()) {
        if (g_composerCommandBarMarginToken) {
            composerCommandBar.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(),
                g_composerCommandBarMarginToken);
        }
    }
    if (auto resultsList = g_resultsListWeakRef.get()) {
        if (g_resultsListMarginToken) {
            resultsList.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(),
                g_resultsListMarginToken);
        }
    }
    if (auto backPlate = g_backPlateWeakRef.get()) {
        if (g_backPlateBgToken) {
            backPlate.UnregisterPropertyChangedCallback(
                mux::Controls::Panel::BackgroundProperty(), g_backPlateBgToken);
        }
        if (g_backPlateBorderToken) {
            backPlate.UnregisterPropertyChangedCallback(
                mux::Controls::Grid::BorderBrushProperty(),
                g_backPlateBorderToken);
        }
        if (g_backPlateLayoutUpdatedToken) {
            backPlate.LayoutUpdated(g_backPlateLayoutUpdatedToken);
        }
        if (g_backPlateThemeChangedToken) {
            backPlate.ActualThemeChanged(g_backPlateThemeChangedToken);
        }
    }

    g_rootGridMarginToken = 0;
    g_horizontalAlignmentToken = 0;
    g_verticalAlignmentToken = 0;
    g_marginToken = 0;
    g_composerMarginToken = 0;
    g_composerCommandBarMarginToken = 0;
    g_resultsListMarginToken = 0;
    g_backPlateBgToken = 0;
    g_backPlateBorderToken = 0;
    g_composerBgToken = 0;
    g_composerBorderToken = 0;
    g_backPlateLayoutUpdatedToken = {};
    g_backPlateThemeChangedToken = {};
}

static void InitElements(mux::FrameworkElement const& rootGrid,
                         mux::FrameworkElement const& clippingAnchor) {
    UninitElements();

    g_rootGridWeakRef = rootGrid;
    g_clippingAnchorWeakRef = clippingAnchor;
    g_origHorizontalAlignment.reset();
    g_origVerticalAlignment.reset();
    g_origClippingMargin.reset();
    g_origComposerMargin.reset();
    g_origComposerCommandBarMargin.reset();
    g_origResultsListMargin.reset();
    g_origCmdBarRowMinHeight.reset();
    g_origCmdBarRowHeight.reset();
    g_origCmdBarHorizAlign.reset();
    g_origCmdBarVertAlign.reset();
    g_origCmdBarPadding.reset();
    g_origCmdBarChildVis.clear();
    g_origCmdBarChildVertAlign.clear();
    g_origComposerMinHeight.reset();
    g_origComposerPadding.reset();
    g_origEntryMinHeight.reset();
    g_origEntryPadding.reset();
    g_origEntryMargin.reset();
    g_origEntryVertAlign.reset();
    g_origEntryVertContentAlign.reset();
    g_compactApplied = false;
    ReleaseActiveGlassBrush();
    ResetSavedGlassProps();
    g_glassApplied = false;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
    g_lastBackPlateChildCount = 0;

    auto acrylicAnchorFe =
        FindDirectChildByName(clippingAnchor, L"AcrylicAnchor");
    auto acrylicAnchor =
        acrylicAnchorFe ? acrylicAnchorFe.try_as<mux::Controls::Grid>()
                        : nullptr;
    g_acrylicAnchorWeakRef = acrylicAnchor;

    auto backPlateFe = FindDescendantByName(clippingAnchor, L"BackPlate");
    auto backPlate =
        backPlateFe ? backPlateFe.try_as<mux::Controls::Grid>() : nullptr;
    g_backPlateWeakRef = backPlate;

    auto composerFe =
        backPlate ? FindDirectChildByName(backPlate, L"Composer") : nullptr;
    auto composer =
        composerFe ? composerFe.try_as<mux::Controls::Grid>() : nullptr;
    auto composerCommandBarFe =
        backPlate ? FindDirectChildByName(backPlate, L"ComposerCommandBar")
                  : nullptr;
    auto composerCommandBar =
        composerCommandBarFe
            ? composerCommandBarFe.try_as<mux::Controls::Grid>()
            : nullptr;
    auto entryFe =
        composer ? FindDirectChildByName(composer, L"Entry") : nullptr;
    auto entry =
        entryFe ? entryFe.try_as<mux::Controls::Control>() : nullptr;
    auto resultsListFe =
        backPlate ? FindDescendantByName(backPlate, L"ResultsList", 8)
                  : nullptr;
    auto resultsList = resultsListFe
                           ? resultsListFe.try_as<mux::Controls::Control>()
                           : nullptr;

    g_composerWeakRef = composer;
    g_composerCommandBarWeakRef = composerCommandBar;
    g_entryWeakRef = entry;
    g_resultsListWeakRef = resultsList;

    Wh_Log(L"Bound elements: AcrylicAnchor=%d BackPlate=%d Composer=%d "
           L"CommandBar=%d Entry=%d ResultsList=%d",
           acrylicAnchor ? 1 : 0, backPlate ? 1 : 0, composer ? 1 : 0,
           composerCommandBar ? 1 : 0, entry ? 1 : 0, resultsList ? 1 : 0);

    g_rootGridMarginToken = rootGrid.RegisterPropertyChangedCallback(
        mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    g_horizontalAlignmentToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::HorizontalAlignmentProperty(),
        OnPropertyChanged);
    g_verticalAlignmentToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::VerticalAlignmentProperty(), OnPropertyChanged);
    g_marginToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::MarginProperty(), OnPropertyChanged);

    if (composer) {
        g_composerMarginToken = composer.RegisterPropertyChangedCallback(
            mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
        g_composerBgToken = composer.RegisterPropertyChangedCallback(
            mux::Controls::Panel::BackgroundProperty(), OnPropertyChanged);
        g_composerBorderToken = composer.RegisterPropertyChangedCallback(
            mux::Controls::Grid::BorderBrushProperty(), OnPropertyChanged);
    }
    if (composerCommandBar) {
        g_composerCommandBarMarginToken =
            composerCommandBar.RegisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    }
    if (resultsList) {
        g_resultsListMarginToken = resultsList.RegisterPropertyChangedCallback(
            mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    }
    if (backPlate) {
        g_backPlateBgToken = backPlate.RegisterPropertyChangedCallback(
            mux::Controls::Panel::BackgroundProperty(), OnPropertyChanged);
        g_backPlateBorderToken = backPlate.RegisterPropertyChangedCallback(
            mux::Controls::Grid::BorderBrushProperty(), OnPropertyChanged);

        g_backPlateThemeChangedToken = backPlate.ActualThemeChanged(
            [](mux::FrameworkElement const&,
               winrt::Windows::Foundation::IInspectable const&) {
                if (!g_inApplyStyle && !g_unloading && g_settings.IsGlass()) {
                    ApplyAll(false);
                }
            });

        g_backPlateLayoutUpdatedToken = backPlate.LayoutUpdated(
            [](winrt::Windows::Foundation::IInspectable const&,
               winrt::Windows::Foundation::IInspectable const&) {
                if (g_inApplyStyle || g_unloading || !g_settings.flipLayout) {
                    return;
                }
                if (auto bp = g_backPlateWeakRef.get()) {
                    if (bp.Children().Size() != g_lastBackPlateChildCount) {
                        g_inApplyStyle = true;
                        try {
                            SyncBackPlateChildRows(bp, true);
                        } catch (...) {
                        }
                        g_inApplyStyle = false;
                    }
                }
            });
    }
}

static void OnFocusChanged(mux::DependencyObject const& newFocusedElement) {
    if (g_unloading) {
        return;
    }

    if (g_clippingAnchorWeakRef.get() && g_backPlateWeakRef.get()) {
        return;
    }

    auto element = newFocusedElement.try_as<mux::UIElement>();
    if (!element) {
        return;
    }

    auto xamlRoot = element.XamlRoot();
    if (!xamlRoot) {
        return;
    }

    auto content = xamlRoot.Content().try_as<mux::FrameworkElement>();
    if (!content ||
        winrt::get_class_name(content) != L"RunUX.SystemComposerControl") {
        return;
    }

    auto rootGrid = FindDirectChildByName(content, L"RootGrid");
    auto clippingAnchor =
        rootGrid ? FindDirectChildByName(rootGrid, L"ClippingAnchor") : nullptr;
    if (!clippingAnchor) {
        return;
    }

    InitElements(rootGrid, clippingAnchor);
    ApplyAll(false);
}

static bool TrackSearchWindow(HWND hWnd) {
    HWND current = g_searchWnd.load();
    if (hWnd == current) {
        return true;
    }

    if (current && IsWindow(current)) {
        return false;
    }

    g_rootGridWeakRef = nullptr;
    g_clippingAnchorWeakRef = nullptr;
    g_acrylicAnchorWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
    g_composerWeakRef = nullptr;
    g_composerCommandBarWeakRef = nullptr;
    g_entryWeakRef = nullptr;
    g_resultsListWeakRef = nullptr;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
    g_searchWnd = hWnd;

    g_gettingFocusToken = mux::Input::FocusManager::GettingFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::GettingFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"GettingFocus error 0x%08lX", hr);
            }
        });

    g_gotFocusToken = mux::Input::FocusManager::GotFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::FocusManagerGotFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"GotFocus error 0x%08lX", hr);
            }
        });

    return true;
}

static void Uninit() {
    if (g_gettingFocusToken) {
        mux::Input::FocusManager::GettingFocus(g_gettingFocusToken);
        g_gettingFocusToken = {};
    }
    if (g_gotFocusToken) {
        mux::Input::FocusManager::GotFocus(g_gotFocusToken);
        g_gotFocusToken = {};
    }

    UninitElements();
    ApplyAll(/*restore=*/true);

    g_rootGridWeakRef = nullptr;
    g_clippingAnchorWeakRef = nullptr;
    g_acrylicAnchorWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
    g_composerWeakRef = nullptr;
    g_composerCommandBarWeakRef = nullptr;
    g_entryWeakRef = nullptr;
    g_resultsListWeakRef = nullptr;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
}

using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t ShowWindow_Original = nullptr;
static BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading && nCmdShow != SW_HIDE && IsSearchWindow(hWnd) &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        try {
            if (TrackSearchWindow(hWnd)) {
                ApplyAll(false);
                if (g_unloading) {
                    Uninit();
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"ShowWindow_Hook error 0x%08lX", hr);
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

using DestroyWindow_t = decltype(&DestroyWindow);
static DestroyWindow_t DestroyWindow_Original = nullptr;
static BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    if (hWnd && hWnd == g_searchWnd.load() &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        try {
            Uninit();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"DestroyWindow_Hook error 0x%08lX", hr);
        }
        g_searchWnd = nullptr;
    }
    return DestroyWindow_Original(hWnd);
}

}  // namespace SpotlightUI

// ---------------------------------------------------------------------------
// Late-load restart timer
// ---------------------------------------------------------------------------
static TP_CALLBACK_ENVIRON g_tpEnv{};
static PTP_CLEANUP_GROUP g_tpGroup = nullptr;

static VOID CALLBACK LateLoadCheck(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    if (!g_unloading && !CatalogFilter::HasSubscribers()) {
        Wh_Log(L"Enabled after composer initialized; restarting shellhost.exe "
               L"so Windows reloads filtered providers on next Win + S");
        TerminateProcess(GetCurrentProcess(), 0);
    }
}

static void ScheduleLateLoadRestart() {
    g_tpGroup = CreateThreadpoolCleanupGroup();
    if (!g_tpGroup) {
        return;
    }
    InitializeThreadpoolEnvironment(&g_tpEnv);
    SetThreadpoolCallbackCleanupGroup(&g_tpEnv, g_tpGroup, nullptr);

    PTP_TIMER timer = CreateThreadpoolTimer(LateLoadCheck, nullptr, &g_tpEnv);
    if (timer) {
        LARGE_INTEGER due;
        due.QuadPart = -10000LL * 1500;  // 1500 ms
        FILETIME ft{due.LowPart, static_cast<DWORD>(due.HighPart)};
        SetThreadpoolTimer(timer, &ft, 0, 0);
    }
}

static void CloseLateLoadPool() {
    if (!g_tpGroup) {
        return;
    }
    CloseThreadpoolCleanupGroupMembers(g_tpGroup, TRUE, nullptr);
    CloseThreadpoolCleanupGroup(g_tpGroup);
    DestroyThreadpoolEnvironment(&g_tpEnv);
    g_tpGroup = nullptr;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_Log(L">");
    g_unloading = false;
    LoadSettings();

    if (!IsComposerProcess()) {
        Wh_Log(L"Not the SystemComposerControl shellhost process; skipping");
        return FALSE;
    }

    if (FAILED(CoIncrementMTAUsage(&g_mtaCookie))) {
        g_mtaCookie = nullptr;
    }

    bool lateLoad = GetModuleHandleW(L"RunUX.AOT.dll") != nullptr;

    CatalogFilter::SetCatalogHooks();

    WindhawkUtils::SetFunctionHook(ShowWindow, SpotlightUI::ShowWindow_Hook,
                                   &SpotlightUI::ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(DestroyWindow,
                                   SpotlightUI::DestroyWindow_Hook,
                                   &SpotlightUI::DestroyWindow_Original);

    if (lateLoad && g_settings.restartIfLate &&
        (g_settings.removeBingResults ||
         g_settings.removeZeroStateRecommendations)) {
        ScheduleLateLoadRestart();
    }

    g_started = true;
    Wh_Log(L"Spotlight-Style Windows 11 Search v1.4.0 initialized (pid %lu, "
           L"late=%d)",
           GetCurrentProcessId(), lateLoad ? 1 : 0);
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    HWND hSearchWnd = SpotlightUI::FindSearchWindow();
    if (hSearchWnd) {
        RunFromWindowThread(
            hSearchWnd,
            [](PVOID param) {
                try {
                    SpotlightUI::TrackSearchWindow(
                        reinterpret_cast<HWND>(param));
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"AfterInit attach error 0x%08lX", hr);
                }
            },
            hSearchWnd);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    g_unloading = true;
    CloseLateLoadPool();

    CatalogFilter::RaiseCatalogChanged();

    HWND hSearchWnd = SpotlightUI::g_searchWnd.load();
    if (hSearchWnd && IsWindow(hSearchWnd)) {
        RunFromWindowThread(
            hSearchWnd, [](PVOID) { SpotlightUI::Uninit(); }, nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    CloseLateLoadPool();
    CatalogFilter::ClearSubscribers();

    if (g_mtaCookie) {
        CoDecrementMTAUsage(g_mtaCookie);
        g_mtaCookie = nullptr;
    }
    g_started = false;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    if (!g_started || g_unloading) {
        return;
    }

    bool prevBing = g_settings.removeBingResults;
    bool prevZero = g_settings.removeZeroStateRecommendations;
    LoadSettings();

    if (prevBing != g_settings.removeBingResults ||
        prevZero != g_settings.removeZeroStateRecommendations) {
        CatalogFilter::RaiseCatalogChanged();
    }

    HWND hSearchWnd = SpotlightUI::g_searchWnd.load();
    if (hSearchWnd && IsWindow(hSearchWnd)) {
        RunFromWindowThread(
            hSearchWnd, [](PVOID) { SpotlightUI::ApplyAll(false); }, nullptr);
    }
}
