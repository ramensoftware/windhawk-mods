// ==WindhawkMod==
// @id              aero-explorer-menus
// @name            Aero Explorer Menus
// @description     Glass for desktop and File Explorer context menus, compatible with File Explorer Styler
// @version         1.0
// @author          Stephen Blake
// @github          https://github.com/stephenrblake
// @homepage        https://github.com/stephenrblake/translucent-win11-context-menus
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwmapi -lpsapi -lole32 -loleaut32 -lruntimeobject -lshlwapi -lcoremessaging
// ==/WindhawkMod==

// GPL-3.0. Modified 2026-12-17 by Stephen Blake.
// Based on Windows 11 File Explorer Styler 1.7.2 by m417z.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-file-explorer-styler.wh.cpp
// ==WindhawkModReadme==
/*
# Aero Explorer Menus

The Windows 11 desktop and File Explorer context menus share one continuous
blur across the command strip and the list. Submenus use the same tint.
Enable **Show menu border** for an outline. Set **DWMBlurGlass config.ini**
to follow its active light and dark colors and blur settings. Turn off
**Follow DWMBlurGlass blur radius** to adjust blur independently.

### Compatibility with File Explorer Styler

[WindowGlass](https://github.com/ramensoftware/windhawk-mods/blob/0be6894bc141a085f00b96fd17ac178ebadb6a3e/mods/windows-11-file-explorer-styler.wh.cpp#L804-L828)
can style the same desktop and Explorer controls. Its WindhawkBlur brush
samples each composition target separately. A continuous blur across two
popup windows needs a separate host backdrop, popup tracking and cleanup
on the owning threads. Keeping this in a separate mod lets users choose
those hooks independently of their theme and leaves XAML Diagnostics free.

The [optional preset](https://github.com/stephenrblake/translucent-win11-context-menus/blob/main/explorer-glass.json)
clears Explorer's toolbar **…** background so the glass shows through.
The mod only customizes this popup when its background is transparent.
With glass active, a second left or right press on **…** closes the menu.
With the stock background, Explorer keeps its own animation and input behavior.
Remove the SecondaryItemsControlShadowWrapper rule if you disable the mod.
Other themes that paint or move the same controls can interfere.

The first menu may use the Windows appearance while Windhawk resolves WinUI
symbols. If no supported hooks are available, the mod leaves menus alone.

### Screenshots

| Desktop | File Explorer |
| :---: | :---: |
| ![Desktop context menu over bamboo wallpaper](https://raw.githubusercontent.com/stephenrblake/translucent-win11-context-menus/cb65bb02ec98b1327823a543a7157136e72da79a/screenshots/desktop.png) | ![Folder menu with a shared background under the command strip and actions](https://raw.githubusercontent.com/stephenrblake/translucent-win11-context-menus/cb65bb02ec98b1327823a543a7157136e72da79a/screenshots/explorer.png) |

These light-mode images are from an earlier build. The outer outline is off by default in 1.0.

Based on Windows 11 File Explorer Styler by m417z, including the Gaussian
blur implementation from TranslucentTB.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showMenuBorder: false
  $name: Show menu border
  $description: Draw a thin outline around desktop and Explorer menus and their submenus. The separator under the command strip stays visible either way.
- dwmBlurGlassConfig: ""
  $name: DWMBlurGlass config.ini
  $description: >-
    Enter the full path to data\config.ini to use the active DWMBlurGlass tint
    and opacity for desktop and Explorer menus, including submenus. Reopen the
    menu after editing the file. Leave blank for the built-in glass tints.
- followDwmBlurRadius: true
  $name: Follow DWMBlurGlass blur radius
  $description: Compensate for the host backdrop in CustomBlur mode or use the global blur amount in AccentBlur mode when its override is enabled. Turn off to use the manual amount. Tint sync is independent.
- menuBlurRadius: 12
  $name: Menu blur radius
  $description: Additional Gaussian blur from 0 to 50 when automatic blur is off or unavailable. Zero keeps the Windows backdrop blur.
*/
// ==/WindhawkModSettings==

#undef GetCurrentTime
#include <windhawk_utils.h>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwchar>
#include <string>
#include <string_view>
#include <memory>
#include <mutex>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <utility>
#include <psapi.h>
#include <shlwapi.h>
#include <initguid.h>
#include <d2d1_1.h>
#include <dwmapi.h>
#include <windows.graphics.effects.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.h>
#include <dispatcherqueue.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>
using namespace winrt::Microsoft::UI::Xaml;
namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = mux::Controls;
namespace wge = winrt::Windows::Graphics::Effects;
namespace awge = ABI::Windows::Graphics::Effects;
static std::atomic_bool unloading{}, hooksReady{};

// Blur background implementation, copied from TranslucentTB.
////////////////////////////////////////////////////////////////////////////////
// clang-format off
template <> inline constexpr winrt::guid winrt::impl::guid_v<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>
};

typedef enum MY_D2D1_GAUSSIANBLUR_OPTIMIZATION
{
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff

} MY_D2D1_GAUSSIANBLUR_OPTIMIZATION;
////////////////////////////////////////////////////////////////////////////////
// windows.graphics.effects.interop.h
#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource                         IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop                    IGraphicsEffectD2D1Interop;


typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING
{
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

//+-----------------------------------------------------------------------------
//
//  Interface:
//      IGraphicsEffectD2D1Interop
//
//  Synopsis:
//      An interface providing a Interop counterpart to IGraphicsEffect
//      and allowing for metadata queries.
//
//------------------------------------------------------------------------------

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown, "2FC57384-A068-44D7-A331-30982FCF7177")
{
    STDMETHOD(GetEffectId)(
        _Out_ GUID * id
        ) PURE;

    STDMETHOD(GetNamedPropertyMapping)(
        LPCWSTR name,
        _Out_ UINT * index,
        _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING * mapping
        ) PURE;

    STDMETHOD(GetPropertyCount)(
        _Out_ UINT * count
        ) PURE;

    STDMETHOD(GetProperty)(
        UINT index,
        _Outptr_ winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue> ** value
        ) PURE;

    STDMETHOD(GetSource)(
        UINT index,
        _Outptr_ IGraphicsEffectSource ** source
        ) PURE;

    STDMETHOD(GetSourceCount)(
        _Out_ UINT * count
        ) PURE;
};


} // namespace Effects
} // namespace Graphics
} // namespace Windows
#ifndef BUILD_WINDOWS
} // namespace ABI
#endif

template <> inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
};

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.h
struct GaussianBlurEffect : winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source;

    float BlurAmount = 3.0f;
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION Optimization = MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
private:
    winrt::hstring m_name = L"GaussianBlurEffect";
};

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.cpp
HRESULT GaussianBlurEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1GaussianBlur;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"BlurAmount")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"Optimization")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"BorderMode")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT GaussianBlurEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
            *value = wf::PropertyValue::CreateSingle(BlurAmount).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Optimization).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)BorderMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT GaussianBlurEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    if (index == 0)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }
    else
    {
        return E_BOUNDS;
    }
}

HRESULT GaussianBlurEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring GaussianBlurEffect::Name()
{
    return m_name;
}

void GaussianBlurEffect::Name(winrt::hstring name)
{
    m_name = name;
}

// clang-format on
// Each flyout has its own activation state. Use the same active-window
// color for the entire menu chain, including the command strip.
static winrt::Windows::UI::Color ReadMenuTint(PCWSTR path, bool dark) {
    using Color = winrt::Windows::UI::Color;
    const Color fallback = dark ? Color{68, 0, 0, 0} : Color{58, 255, 255, 255};
    if (!path || !*path)
        return fallback;

    wchar_t value[64]{};
    const auto length =
        GetPrivateProfileStringW(L"config", dark ? L"activeBlendColorDark" : L"activeBlendColor",
                                 L"", value, ARRAYSIZE(value), path);
    if (!length || length > 10 || std::wcsspn(value, L"0123456789") != length)
        return fallback;

    // DWMBlurGlass stores decimal AABBGGRR, with a Windows COLORREF in the low bytes.
    const auto packed = std::wcstoull(value, nullptr, 10);
    if (packed > UINT32_MAX)
        return fallback;
    Color tint{static_cast<uint8_t>(packed >> 24), GetRValue(packed), GetGValue(packed),
               GetBValue(packed)};
    GetPrivateProfileStringW(L"config", L"useAccentColor", L"false", value, ARRAYSIZE(value), path);
    if (!_wcsicmp(value, L"true") || !wcscmp(value, L"1")) {
        using namespace winrt::Windows::UI::ViewManagement;
        try {
            auto accent = UISettings().GetColorValue(UIColorType::Accent);
            accent.A = tint.A;
            return accent;
        } catch (...) {
            // Keep the configured color if Windows cannot supply the accent.
        }
    }
    return tint;
}

// Read once per surface, never on the layout timer's steady-state path.
static float MenuBlurRadius(PCWSTR path, bool follow, int manual) {
    const float fallback = static_cast<float>(std::clamp(manual, 0, 50));
    if (!follow || !path || !*path)
        return fallback;

    wchar_t value[64]{};
    auto read = [&](PCWSTR key) {
        DWORD n = GetPrivateProfileStringW(L"config", key, L"", value, ARRAYSIZE(value), path);
        return n != 0 && n < ARRAYSIZE(value) - 1;
    };
    if (!read(L"blurMethod"))
        return fallback;

    // CustomBlur has its own Gaussian amount. AccentBlur can use the
    // global override. DWM API materials have no configurable radius.
    const bool customBlur = !wcscmp(value, L"0");
    if (customBlur) {
        if (!read(L"customBlurAmount"))
            return fallback;
    } else if (!wcscmp(value, L"1")) {
        if (!read(L"customAmount") || (_wcsicmp(value, L"true") && wcscmp(value, L"1")) ||
            !read(L"blurAmount"))
            return fallback;
    } else {
        return fallback;
    }

    if (value[std::wcsspn(value, L"0123456789.")] != L'\0')
        return fallback;
    wchar_t* end = nullptr;
    const double amount = std::wcstod(value, &end);
    if (end == value || *end || !std::isfinite(amount) || amount > 50)
        return fallback;
    // HostBackdrop contributes about 30 units before the shared DWM scale.
    // Independent Gaussian stages add in variance. AccentBlur uses its
    // existing global amount directly.
    if (customBlur)
        return static_cast<float>(std::sqrt(std::max(0.0, amount * amount - 900.0)));
    return static_cast<float>(amount);
}

// Explorer's popup XAML island can report a different theme than its owner.
static bool ExplorerUsesDarkTheme(bool fallback = false) {
    DWORD light = 1, size = sizeof(light);
    return RegGetValueW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                        &size) == ERROR_SUCCESS
               ? light == 0
               : fallback;
}

// Some Explorer threads host WinUI 3 without a Windows.System dispatcher.
// Own only the queue we created and share it across that thread's menus.
struct MenuDispatcher {
    winrt::Windows::System::DispatcherQueueController controller{nullptr};
    MenuDispatcher() {
        DispatcherQueueOptions options{sizeof(options), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
        winrt::check_hresult(CreateDispatcherQueueController(
            options, reinterpret_cast<PDISPATCHERQUEUECONTROLLER*>(winrt::put_abi(controller))));
    }
    ~MenuDispatcher() {
        try {
            controller.ShutdownQueueAsync();
        } catch (...) {
        }
    }
};
// Keep the queue alive between menus. Closing it after each popup can race
// the next open because ShutdownQueueAsync drains asynchronously.
static thread_local std::shared_ptr<MenuDispatcher> threadDispatcher;

// One independent desktop composition target per open menu.
struct MenuGlass : std::enable_shared_from_this<MenuGlass> {
    std::wstring configPath;
    FrameworkElement::Loaded_revoker loaded;
    FrameworkElement::Unloaded_revoker unloaded;
    FrameworkElement::SizeChanged_revoker resized;

    std::shared_ptr<MenuDispatcher> dispatcher;
    winrt::Windows::UI::Composition::Compositor compositor{nullptr};
    using Timer = winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer;
    winrt::weak_ref<FrameworkElement> command;
    Timer timer{nullptr};
    Timer::Tick_revoker tick;
    HWND glass{};
    RECT last{};
    HWND under{};
    bool updating{};
    ULONGLONG fastUntil{};
    bool optedOut{};
    wf::IInspectable savedAcrylic{nullptr};
    void RestoreMaterial() noexcept {
        if (!optedOut)
            return;
        try {
            // Restore only our own null override, including on live disable.
            // The original value belongs to this presenter and UI thread.
            if (auto e = command.get()) {
                auto dp =
                    submenu
                        ? muxc::MenuFlyoutPresenter::SystemBackdropProperty()
                        : muxc::Primitives::CommandBarFlyoutCommandBar::SystemBackdropProperty();
                if (!e.ReadLocalValue(dp)) {
                    if (savedAcrylic)
                        e.SetValue(dp, savedAcrylic);
                    else
                        e.ClearValue(dp);
                }
                savedAcrylic = nullptr;
                optedOut = false;
            }
        } catch (...) {
        }
    }
    void PrepareMaterial(FrameworkElement const& e) {
        if (toolbarOverflow)
            return;
        // Flyout preparation can replace our earlier null with a local
        // DesktopAcrylicBackdrop. Recheck the value before popup attachment.
        if (e.IsLoaded())
            return;
        auto dp = submenu ? muxc::MenuFlyoutPresenter::SystemBackdropProperty()
                          : muxc::Primitives::CommandBarFlyoutCommandBar::SystemBackdropProperty();
        auto local = e.ReadLocalValue(dp);
        if (optedOut && !local)
            return;
        if (local != DependencyProperty::UnsetValue()) {
            if (!submenu || !local ||
                winrt::get_class_name(local) != L"Microsoft.UI.Xaml.Media.DesktopAcrylicBackdrop")
                return;
            savedAcrylic = local;
        } else {
            savedAcrylic = nullptr;
        }
        e.SetValue(dp, nullptr);
        optedOut = true;
    }
    bool submenu{};
    bool toolbarOverflow{};
    bool awaitingOverflowTick{};
    UIElement::PointerPressed_revoker togglePressed;
    bool checkedPlacement{};
    ULONGLONG revealBy{};
    ULONGLONG stableSince{};
    RECT provisional{};
    bool hiddenForPlacement{};
    bool inheritedOpacity{};
    double previousOpacity{};

    void RevealList() noexcept {
        revealBy = 0;
        stableSince = 0;
        if (!std::exchange(hiddenForPlacement, false))
            return;
        try {
            if (auto e = command.get(); e && e.Opacity() == 0) {
                if (inheritedOpacity)
                    e.ClearValue(UIElement::OpacityProperty());
                else
                    e.Opacity(previousOpacity);
            }
        } catch (...) {
        }
    }

    void BeginPlacement(FrameworkElement const& e) {
        if (!submenu || (checkedPlacement && !toolbarOverflow))
            return;
        checkedPlacement = true;
        // Gate every toolbar overflow opening and the first use of other lists.
        // Desktop submenus keep their separate monitor-edge handling.
        HWND window = GetForegroundWindow();
        wchar_t cls[80]{};
        if (!toolbarOverflow &&
            (!window || GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId() ||
             !GetClassNameW(window, cls, ARRAYSIZE(cls)) || _wcsicmp(cls, L"CabinetWClass")))
            return;
        auto local = e.ReadLocalValue(UIElement::OpacityProperty());
        inheritedOpacity = local == DependencyProperty::UnsetValue();
        if (!inheritedOpacity && !local.try_as<wf::IPropertyValue>())
            return;
        previousOpacity = e.Opacity();
        hiddenForPlacement = true;
        revealBy = GetTickCount64() + 96;
        e.Opacity(0);
    }

    bool StillPositioning(RECT const& r) {
        if (!revealBy)
            return false;
        auto now = GetTickCount64();
        if (now >= revealBy) {
            RevealList();
            return false;
        }
        if (toolbarOverflow)
            return false;  // Already delayed until the first dispatcher tick.
        if (!stableSince || !EqualRect(&provisional, &r)) {
            provisional = r;
            stableSince = now;
        }
        // First attachment can spend two frames at the window origin.
        return now - stableSince < 32;
    }

    muxc::AppBar::Closing_revoker closing;

    struct CloseTransition {
        uint32_t index;
        VisualTransition transition;
    };
    winrt::weak_ref<VisualStateGroup> displayModes;
    std::vector<CloseTransition> removedTransitions;

    void RestoreCloseTransitions() noexcept {
        try {
            if (auto group = displayModes.get()) {
                auto transitions = group.Transitions();
                for (auto it = removedTransitions.rbegin(); it != removedTransitions.rend(); ++it)
                    transitions.InsertAt(std::min(it->index, transitions.Size()), it->transition);
            }
        } catch (...) {
            Wh_Log(L"Overflow template unavailable during restoration");
        }
        removedTransitions.clear();
        displayModes = {};
    }

    void SkipOverflowClose(muxc::Grid const& root) noexcept {
        if (!removedTransitions.empty())
            return;
        try {
            // Only touch the CommandBar template that owns this popup. The
            // presenter also has a LayoutRoot in a different name scope.
            auto popup = root.FindName(L"OverflowPopup").try_as<muxc::Primitives::Popup>();
            if (!popup)
                popup = root.Parent().try_as<muxc::Primitives::Popup>();
            if (!popup || popup.Name() != L"OverflowPopup" || popup.Child() != root)
                return;
            auto layout = popup.Parent().try_as<muxc::Grid>();
            if (!layout)
                layout = root.FindName(L"LayoutRoot").try_as<muxc::Grid>();
            if (!layout || layout.Name() != L"LayoutRoot")
                return;
            // CommandBar normally closes OverflowPopup in OnClosed, after
            // the template has already moved the popup by one animation row.
            // Close that exact XAML popup in Closing, before it can move.
            auto owner = Media::VisualTreeHelper::GetParent(layout).try_as<muxc::CommandBar>();
            if (owner && !closing) {
                // A second left or right press dismisses the open menu.
                // Leave closed-button input and menu items to Explorer.
                auto toggle = layout.FindName(L"MoreButton").try_as<muxc::Button>();
                if (!toggle)
                    toggle = layout.FindName(L"ExpandButton").try_as<muxc::Button>();
                if (toggle && Media::VisualTreeHelper::GetChildrenCount(toggle)) {
                    auto hitArea = Media::VisualTreeHelper::GetChild(toggle, 0).as<UIElement>();
                    togglePressed = hitArea.PointerPressed(winrt::auto_revoke,
                        [bar = winrt::make_weak(owner), target = winrt::make_weak(popup)]
                        (auto&&, mux::Input::PointerRoutedEventArgs const& args) noexcept {
                            try {
                                auto current = bar.get();
                                auto flyout = target.get();
                                if (unloading || !current || !flyout || !current.IsOpen() ||
                                    !flyout.IsOpen() || args.Handled())
                                    return;
                                auto props = args.GetCurrentPoint(nullptr).Properties();
                                if (!props.IsLeftButtonPressed() && !props.IsRightButtonPressed())
                                    return;
                                args.Handled(true);
                                current.IsOpen(false);
                            } catch (...) {
                                Wh_Log(L"Leaving toolbar input to WinUI");
                            }
                        });
                }
                closing = owner.Closing(winrt::auto_revoke,
                    [weak = weak_from_this(), target = winrt::make_weak(popup),
                     content = winrt::make_weak(root)](auto&&, auto&&) noexcept {
                        try {
                            auto self = weak.lock();
                            auto current = target.get();
                            auto child = content.get();
                            if (!self || unloading || !current || !child ||
                                current.Child() != child || !current.IsOpen())
                                return;
                            current.IsOpen(false);
                            if (!current.IsOpen() && self->glass &&
                                GetPropW(self->glass, tag) == self.get())
                                ShowWindow(self->glass, SW_HIDE);
                        } catch (...) {
                            Wh_Log(L"Leaving popup dismissal to CommandBar");
                        }
                    });
            }
            for (auto group : VisualStateManager::GetVisualStateGroups(layout)) {
                if (group.Name() != L"DisplayModeStates")
                    continue;
                auto transitions = group.Transitions();
                removedTransitions.reserve(transitions.Size());
                displayModes = winrt::make_weak(group);
                for (auto i = transitions.Size(); i > 0; --i) {
                    auto t = transitions.GetAt(i - 1);
                    auto from = t.From();
                    auto to = t.To();
                    if ((to == L"CompactClosed" && (from == L"CompactOpenUp" || from == L"CompactOpenDown")) ||
                        (to == L"MinimalClosed" && (from == L"MinimalOpenUp" || from == L"MinimalOpenDown")) ||
                        (to == L"HiddenClosed" && (from == L"HiddenOpenUp" || from == L"HiddenOpenDown"))) {
                        transitions.RemoveAt(i - 1);
                        removedTransitions.push_back({i - 1, t});
                    }
                }
                return;
            }
        } catch (...) {
            RestoreCloseTransitions();
        }
    }
    static constexpr auto tag = L"AeroMenus.SharedOwner";
    struct Pair {
        HWND below{};
        RECT bounds{};
        LONG join{};
    };

    // The two popup HWNDs include transparent shadow gutters. Their overlap
    // gives the sum of the two inner gutters, even for an upward-opening menu.
    winrt::weak_ref<FrameworkElement> overflow;
    static FrameworkElement FindList(FrameworkElement const& node, int depth = 0) {
        if (!node || depth > 9)
            return nullptr;
        if (auto p = node.try_as<muxc::Primitives::Popup>()) {
            if (node.Name() == L"OverflowPopup")
                return p.Child().try_as<FrameworkElement>();
            return nullptr;
        }
        if (node.Name() == L"PrimaryItemsRoot")
            return nullptr;
        using Tree = Media::VisualTreeHelper;
        for (int i = 0, n = Tree::GetChildrenCount(node); i < n; i++) {
            auto child = Tree::GetChild(node, i).try_as<FrameworkElement>();
            if (auto list = FindList(child, depth + 1))
                return list;
        }
        return nullptr;
    }
    Pair Locate(FrameworkElement const& bar) {
        if (!bar || !bar.IsLoaded() || !bar.XamlRoot())
            return {};
        double scale = bar.XamlRoot().RasterizationScale();
        LONG width = lround(bar.ActualWidth() * scale);
        LONG height = lround(bar.ActualHeight() * scale);
        if (width < 1 || height < 1)
            return {};
        struct Windows {
            struct Item {
                HWND hwnd;
                RECT rect;
            } items[16];
            int count{};
        } windows{};
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND w, LPARAM p) -> BOOL {
                auto& list = *reinterpret_cast<Windows*>(p);
                wchar_t cls[96]{};
                RECT r{};
                if (IsWindowVisible(w) && GetClassNameW(w, cls, ARRAYSIZE(cls)) &&
                    (!wcscmp(cls, L"Microsoft.UI.Content.PopupWindowSiteBridge") ||
                     !wcscmp(cls, L"Xaml_WindowedPopupClass")) &&
                    GetWindowRect(w, &r) && !IsRectEmpty(&r))
                    list.items[list.count++] = {w, r};
                return list.count < 16;
            },
            reinterpret_cast<LPARAM>(&windows));
        Pair result{};
        // On a desktop without clipboard commands the bar can be only
        // 8 DIPs wide. The overflow popup is the only visible menu.
        bool single = submenu;
        if (!submenu &&
            (bar.ActualWidth() <= 10 ||
             bar.as<muxc::Primitives::CommandBarFlyoutCommandBar>().PrimaryCommands().Size() ==
                 0)) {
            auto list = overflow.get();
            if (!list) {
                list = FindList(bar);
                if (list)
                    overflow = winrt::make_weak(list);
            }
            if (list && list.ActualWidth() > 0 && list.ActualHeight() > 0) {
                width = lround(list.ActualWidth() * scale);
                height = lround(list.ActualHeight() * scale);
                single = true;
            }
        }
        if (single) {
            // The menu list has a single popup. Only accept a unique
            // dimension match, allowing for DPI rounding of the shadow.
            LONG side = static_cast<LONG>(ceil(10 * scale));
            LONG top = static_cast<LONG>(ceil(2 * scale));
            LONG bottom = static_cast<LONG>(ceil(18 * scale));
            if (toolbarOverflow) {
                // CommandBar reserves an extra row below the presenter for
                // animation. Read its measured size rather than assuming 48 DIP.
                auto wrapper = Media::VisualTreeHelper::GetParent(bar);
                auto root = Media::VisualTreeHelper::GetParent(wrapper).try_as<muxc::Grid>();
                if (!root || root.Name() != L"OverflowContentRoot")
                    return {};
                SkipOverflowClose(root);
                for (auto child : root.Children()) {
                    auto row = child.try_as<FrameworkElement>();
                    if (row && row.Name() == L"WindowedPopupPadding") {
                        bottom += lround(row.ActualHeight() * scale);
                        break;
                    }
                }
            }
            for (int i = 0; i < windows.count; i++) {
                auto [hwnd, r] = windows.items[i];
                if (abs(GetDpiForWindow(hwnd) - 96 * scale) > 1)
                    continue;
                r.left += side;
                r.right -= side;
                r.top += top;
                r.bottom -= bottom;
                if (abs(r.right - r.left - width) > 2 || abs(r.bottom - r.top - height) > 2)
                    continue;
                if (result.below)
                    return {};
                result = {hwnd, r, r.top};
            }
            return result;
        }
        for (int i = 0; i < windows.count; i++)
            for (int j = i + 1; j < windows.count; j++) {
                const auto& a = windows.items[i];
                const auto& b = windows.items[j];
                if (abs(a.rect.left - b.rect.left) > 1 || abs(a.rect.right - b.rect.right) > 1 ||
                    GetDpiForWindow(a.hwnd) != GetDpiForWindow(b.hwnd))
                    continue;
                RECT overlap{}, bounds{};
                if (!IntersectRect(&overlap, &a.rect, &b.rect))
                    continue;
                LONG gutter = overlap.bottom - overlap.top;
                LONG w = a.rect.right - a.rect.left - gutter;
                LONG h1 = a.rect.bottom - a.rect.top - gutter;
                LONG h2 = b.rect.bottom - b.rect.top - gutter;
                if (gutter < 0 || gutter > lround(40 * scale) ||
                    std::min({abs(h1 - height), abs(h2 - height), abs(h1 + gutter - height),
                              abs(h2 + gutter - height)}) > lround(5 * scale) ||
                    std::min(abs(w - width), abs(w + gutter - width)) > lround(5 * scale) ||
                    h1 <= 0 || h2 <= 0)
                    continue;
                if (result.below)
                    return {};  // Never guess between multiple flyouts.
                UnionRect(&bounds, &a.rect, &b.rect);
                // WinUI medium shadow reserves 10 DIPs left/right, 2 above,
                // and 18 below. WinUI rounds each inset up independently.
                LONG side = static_cast<LONG>(ceil(10 * scale));
                LONG top = static_cast<LONG>(ceil(2 * scale));
                if (abs(gutter - top - static_cast<LONG>(ceil(18 * scale))) > 1)
                    continue;
                bounds.left += side;
                bounds.right -= side;
                bounds.top += top;
                bounds.bottom -= gutter - top;
                LONG join = overlap.top + top;
                // An empty primary popup can still reserve a full row. Only
                // trim its glass if the measured command bar identifies one
                // unambiguous window. Leave the real popup and its items alone.
                LONG tolerance = lround(5 * scale);
                bool first = std::min(abs(h1 - height), abs(h1 + gutter - height)) <= tolerance;
                bool second = std::min(abs(h2 - height), abs(h2 + gutter - height)) <= tolerance;
                if (first != second) {
                    auto commands =
                        bar.as<muxc::Primitives::CommandBarFlyoutCommandBar>().PrimaryCommands();
                    bool visible = false;
                    for (auto const& item : commands) {
                        if (item.try_as<muxc::AppBarSeparator>())
                            continue;
                        auto element = item.try_as<FrameworkElement>();
                        if (!element || element.Visibility() == Visibility::Visible) {
                            visible = true;
                            break;
                        }
                    }
                    if (!visible) {
                        if (first == (a.rect.top < b.rect.top))
                            bounds.top = join;
                        else
                            bounds.bottom = join;
                    }
                }
                result = {b.hwnd, bounds, join};
            }
        return result;
    }

    void ResetSurface() noexcept {
        RestoreLayers();
        try {
            if (sharedTarget)
                sharedTarget.Root(nullptr);
        } catch (...) {
        }
        sharedTarget = nullptr;
        HWND old = std::exchange(glass, nullptr);
        if (old && GetPropW(old, tag) == this) {
            RemovePropW(old, tag);
            DestroyWindow(old);
        }
        under = nullptr;
    }

    void StopSharing() noexcept {
        togglePressed.revoke();
        closing.revoke();
        RevealList();
        resized.revoke();
        RestoreCloseTransitions();
        try {
            if (timer)
                timer.Stop();
        } catch (...) {
        }
        awaitingOverflowTick = false;
        waitUntil = 0;
        fastUntil = 0;
        overflow = {};
        tick.revoke();
        timer = nullptr;
        ResetSurface();
    }
    ~MenuGlass() {
        RestoreMaterial();
        StopSharing();
    }

    using DesktopTarget = winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget;
    struct DesktopInterop : ::IUnknown {
        virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
    };
    static DesktopTarget MakeSurface(HWND window,
                                     winrt::Windows::UI::Composition::Compositor const& compositor,
                                     winrt::Windows::UI::Color tint,
                                     float radius) {
        namespace comp = winrt::Windows::UI::Composition;
        constexpr GUID iid{
            0x29e691fa, 0x4567, 0x4dca, {0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07}};
        winrt::com_ptr<DesktopInterop> interop;
        winrt::check_hresult(compositor.as<::IUnknown>()->QueryInterface(iid, interop.put_void()));
        BOOL enabled = TRUE;
        winrt::check_hresult(DwmSetWindowAttribute(window, DWMWA_USE_HOSTBACKDROPBRUSH, &enabled, sizeof(enabled)));
        DesktopTarget target{nullptr};
        winrt::check_hresult(
            interop->CreateDesktopWindowTarget(window, FALSE, winrt::put_abi(target)));
        auto blur = winrt::make_self<GaussianBlurEffect>();
        blur->Source = comp::CompositionEffectSourceParameter(L"Desktop");
        blur->BlurAmount = radius;
        blur->BorderMode = D2D1_BORDER_MODE_HARD;
        auto effect = compositor.CreateEffectFactory(*blur).CreateBrush();
        effect.SetSourceParameter(L"Desktop", compositor.CreateHostBackdropBrush());
        auto root = compositor.CreateSpriteVisual();
        root.RelativeSizeAdjustment({1.f, 1.f});
        root.Brush(effect);
        auto overlay = compositor.CreateSpriteVisual();
        overlay.RelativeSizeAdjustment({1.f, 1.f});
        overlay.Brush(compositor.CreateColorBrush(tint));
        root.Children().InsertAtTop(overlay);
        target.Root(root);
        return target;
    }

    static void PaintEdge(DesktopTarget const& target,
                          RECT bounds,
                          LONG join,
                          float scale,
                          bool dark) {
        namespace comp = winrt::Windows::UI::Composition;
        auto root = target.Root().as<comp::SpriteVisual>();
        auto compositor = root.Compositor();
        auto overlay = root.Children().First().Current().as<comp::SpriteVisual>();
        float w = static_cast<float>(bounds.right - bounds.left);
        float h = static_cast<float>(bounds.bottom - bounds.top);
        using Color = winrt::Windows::UI::Color;
        overlay.Children().RemoveAll();
        const bool showBorder = Wh_GetIntSetting(L"showMenuBorder") != 0;
        if (showBorder) {
            auto outline = compositor.CreateRoundedRectangleGeometry();
            outline.Offset({0.5f, 0.5f});
            outline.Size({w - 1, h - 1});
            float radius = 8.f * scale - 0.5f;
            outline.CornerRadius({radius, radius});
            auto stroke = compositor.CreateSpriteShape(outline);
            stroke.StrokeBrush(
                compositor.CreateColorBrush(dark ? Color{54, 255, 255, 255} : Color{44, 0, 0, 0}));
            stroke.StrokeThickness(1.f);
            auto frame = compositor.CreateShapeVisual();
            frame.Size({w, h});
            frame.Shapes().Append(stroke);
            overlay.Children().InsertAtTop(frame);
        }
        if (join > bounds.top && join < bounds.bottom) {
            const float inset = showBorder ? 1.f : 0.f;
            auto line = compositor.CreateSpriteVisual();
            line.Size({w - 2.f * inset, 1.f});
            line.Offset({inset, static_cast<float>(join - bounds.top - 1), 0.f});
            line.Brush(
                compositor.CreateColorBrush(dark ? Color{38, 255, 255, 255} : Color{28, 0, 0, 0}));
            overlay.Children().InsertAtTop(line);
        }
    }

    DesktopTarget sharedTarget{nullptr};
    LONG lastJoin{};

    ULONGLONG waitUntil{};
    bool WaitForFlip(RECT const& bounds);
    void SyncSurface() noexcept {
        if (updating || unloading)
            return;
        updating = true;
        struct Guard {
            bool& flag;
            ~Guard() {
                flag = false;
            }
        } reset{updating};
        try {
            auto bar = command.get();
            if (!bar || !bar.IsLoaded()) {
                StopSharing();
                return;
            }
            // Track opening and edge flips closely, then reduce polling to
            // 12.5 Hz. Unloaded still removes the surface immediately.
            if (fastUntil && GetTickCount64() >= fastUntil) {
                fastUntil = 0;
                timer.Interval(std::chrono::milliseconds(80));
            }
            if (revealBy && GetTickCount64() >= revealBy)
                RevealList();
            auto pair = Locate(bar);
            if (!pair.below) {
                if (glass)
                    ResetSurface();
                return;
            }
            // The cached overflow HWND initially sits one animation row
            // above its final position. Do not expose that provisional frame.
            if ((toolbarOverflow && awaitingOverflowTick) || StillPositioning(pair.bounds))
                return;
            if (submenu && !glass && WaitForFlip(pair.bounds))
                return;
            if (glass && GetPropW(glass, tag) != this)
                ResetSurface();
            if (glass && under == pair.below && lastJoin == pair.join &&
                EqualRect(&last, &pair.bounds) && IsWindowVisible(glass) &&
                (!toolbarOverflow || GetWindow(under, GW_HWNDNEXT) == glass)) {
                return;
            }
            if (!glass) {
                // A stock, non-activating window has no mod WndProc to outlive
                // the DLL. It stays behind the two real, interactive popups.
                constexpr DWORD ex = WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT |
                                     WS_EX_NOREDIRECTIONBITMAP;
                glass = CreateWindowExW(ex, L"STATIC", L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                        GetModuleHandleW(nullptr), nullptr);
                if (!glass)
                    return;
                if (!SetPropW(glass, tag, this)) {
                    DestroyWindow(std::exchange(glass, nullptr));
                    return;
                }
                auto corner = DWMWCP_ROUND;
                DWORD noBorder = DWMWA_COLOR_NONE;
                BOOL dark = ExplorerUsesDarkTheme();
                DwmSetWindowAttribute(glass, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
                DwmSetWindowAttribute(glass, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
                DwmSetWindowAttribute(glass, DWMWA_BORDER_COLOR, &noBorder, sizeof(noBorder));

                if (!compositor) {
                    dispatcher = threadDispatcher;
                    if (!dispatcher &&
                        !winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
                        dispatcher = std::make_shared<MenuDispatcher>();
                        threadDispatcher = dispatcher;
                    }
                    try {
                        compositor = winrt::Windows::UI::Composition::Compositor();
                    } catch (winrt::hresult_access_denied const&) {
                        auto current = winrt::Windows::UI::Xaml::Window::Current();
                        if (!current)
                            throw;
                        compositor = current.Compositor();
                    }
                }
                const auto path = configPath.c_str();
                const float radius = MenuBlurRadius(path, Wh_GetIntSetting(L"followDwmBlurRadius"),
                                                    Wh_GetIntSetting(L"menuBlurRadius"));
                sharedTarget = MakeSurface(glass, compositor, ReadMenuTint(path, dark), radius);
            }
            // Composition setup can span a layout pass on a cold open.
            if ((toolbarOverflow || revealBy) && !IsWindowVisible(glass)) {
                auto current = Locate(bar);
                if (!current.below || current.below != pair.below || !timer)
                    return;
                if (StillPositioning(current.bounds))
                    return;
                pair = current;
            }
            auto r = pair.bounds;
            PaintEdge(sharedTarget, r, pair.join,
                      static_cast<float>(GetDpiForWindow(pair.below)) / 96.f,
                      ExplorerUsesDarkTheme());
            if (!SetWindowPos(glass, pair.below, r.left, r.top, r.right - r.left, r.bottom - r.top,
                              SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER)) {
                ResetSurface();
                return;
            }
            if (!toolbarOverflow && layers.empty())
                ClearLayers(bar);
            under = pair.below;
            last = r;
            lastJoin = pair.join;
            RevealList();
        } catch (...) {
            Wh_Log(L"Menu glass unavailable: %08X", winrt::to_hresult());
            StopSharing();
        }
    }
    static bool HasClearOverflowBackground(FrameworkElement const& presenter) {
        // Check the actual WindowGlass target on each open. The preset may
        // be absent or another theme may have replaced its transparent fill.
        using Tree = Media::VisualTreeHelper;
        if (!presenter || !presenter.IsLoaded())
            return false;
        for (int i = 0, count = Tree::GetChildrenCount(presenter); i < count; ++i) {
            auto grid = Tree::GetChild(presenter, i).try_as<muxc::Grid>();
            if (!grid || grid.Name() != L"LayoutRoot")
                continue;
            auto brush = grid.Background();
            if (!brush || brush.Opacity() == 0)
                return true;
            auto solid = brush.try_as<Media::SolidColorBrush>();
            return solid && solid.Color().A == 0;
        }
        return false;
    }

    void StartSharing() noexcept {
        try {
            if (unloading || timer)
                return;
            // Gate before hiding the presenter, changing transitions, taking
            // input or creating the backdrop. Cached presenters re-enter here.
            if (toolbarOverflow && !HasClearOverflowBackground(command.get()))
                return;
            auto queue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::GetForCurrentThread();
            if (!queue)
                return;
            timer = queue.CreateTimer();
            fastUntil = GetTickCount64() + 250;
            timer.Interval(std::chrono::milliseconds(16));
            awaitingOverflowTick = toolbarOverflow;
            tick = timer.Tick(winrt::auto_revoke, [weak = weak_from_this()](auto&&, auto&&) {
                if (auto self = weak.lock()) {
                    self->awaitingOverflowTick = false;
                    self->SyncSurface();
                }
            });
            // SizeChanged is local to this presenter. The timer also catches
            // window moves and edge flips without observing tree-wide layout.
            if (auto presenter = command.get()) {
                auto update = [weak = weak_from_this()](auto&&, auto&&) {
                    if (auto self = weak.lock(); self && self->timer)
                        self->SyncSurface();
                };
                resized = presenter.SizeChanged(winrt::auto_revoke, update);
            }
            timer.Start();
            if (auto presenter = command.get())
                BeginPlacement(presenter);
            SyncSurface();
        } catch (...) {
            StopSharing();
        }
    }
    void Attach(FrameworkElement const& e, bool list) {
        configPath = WindhawkUtils::StringSetting::make(L"dwmBlurGlassConfig").get();
        command = winrt::make_weak(e);
        submenu = list;
        loaded = e.Loaded(winrt::auto_revoke, [weak = weak_from_this()](auto&&, auto&&) {
            if (auto self = weak.lock())
                self->StartSharing();
        });
        unloaded = e.Unloaded(winrt::auto_revoke, [weak = weak_from_this()](auto&&, auto&&) {
            if (auto self = weak.lock()) {
                self->StopSharing();
                // A right-click can reopen a cached command bar in the same
                // dispatcher turn. Reconcile after any stale Unloaded event.
                if (self->toolbarOverflow && !unloading) {
                    try {
                        if (auto queue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::GetForCurrentThread())
                            queue.TryEnqueue([weak]() noexcept {
                                try {
                                    if (auto item = weak.lock(); item && !unloading && !item->timer) {
                                        if (auto e = item->command.get(); e && e.IsLoaded())
                                            item->StartSharing();
                                    }
                                } catch (...) {
                                }
                            });
                    } catch (...) {
                    }
                }
                // Cached flyouts can predate a reload. If we first saw the
                // presenter after loading, prepare it between openings.
                if (self->submenu && !self->toolbarOverflow && !self->optedOut && !unloading) {
                    try {
                        if (auto element = self->command.get())
                            self->PrepareMaterial(element);
                    } catch (...) {
                        Wh_Log(L"Could not prepare cached menu material");
                    }
                }
            }
        });
        PrepareMaterial(e);
        if (e.IsLoaded())
            StartSharing();
    }

    // Restore exactly the chrome we cleared if a popup closes or loses
    // its size match. Leave any subsequent theme brush changes intact.
    struct Layer {
        winrt::weak_ref<FrameworkElement> node;
        Media::Brush previous, clear;
        Media::Brush previousBorder;
    };
    std::vector<Layer> layers;
    void RestoreLayers() noexcept {
        for (auto& entry : std::exchange(layers, {}))
            try {
                auto node = entry.node.get();
                if (!node)
                    continue;
                auto restore = [&](auto const& element) {
                    if (element.Background() == entry.clear)
                        element.Background(entry.previous);
                    if (element.BorderBrush() == entry.clear)
                        element.BorderBrush(entry.previousBorder);
                };
                if (auto grid = node.try_as<muxc::Grid>())
                    restore(grid);
                else if (auto border = node.try_as<muxc::Border>())
                    restore(border);
            } catch (...) {
            }
    }
    void ClearLayers(FrameworkElement const& node, int depth = 0);
};
using MenuBar = muxc::Primitives::CommandBarFlyoutCommandBar;
using MenuList = muxc::MenuFlyoutPresenter;

static thread_local std::vector<std::shared_ptr<MenuGlass>> menus;
// WinUI first measures a submenu on its preferred side. Near the monitor
// edge it can move left on a later layout pass. Do not paint a detached
// glass rectangle at the provisional location. Never move the real menu.
bool MenuGlass::WaitForFlip(RECT const& r) {
    const auto now = GetTickCount64();
    if (waitUntil && now >= waitUntil)
        return false;
    for (const auto& parent : menus) {
        if (parent.get() == this || parent->submenu || !parent->glass ||
            !IsWindowVisible(parent->glass))
            continue;
        RECT base = parent->last;
        if (r.bottom <= base.top || r.top >= base.bottom)
            continue;
        MONITORINFO info{sizeof(info)};
        if (!GetMonitorInfoW(MonitorFromRect(&base, MONITOR_DEFAULTTONEAREST), &info))
            continue;
        LONG width = r.right - r.left;
        if (base.right + width <= info.rcWork.right || base.left - width < info.rcWork.left)
            continue;
        if (r.left < base.left && r.right <= base.left + 16) {
            return false;
        }
        if (!waitUntil) {
            waitUntil = now + 80;
        }
        return true;
    }
    return false;
}
static std::mutex threadsMutex;
using MenuQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue;
static std::unordered_map<DWORD, winrt::weak_ref<MenuQueue>> menuQueues;

// Walk just the chrome of an identified flyout. Never walk the folder tree,
// touch item templates, or follow a popup belonging to the toolbar.
void MenuGlass::ClearLayers(FrameworkElement const& node, int depth) {
    if (!node || depth > 9)
        return;
    // Removing a one-DIP border can move the list by two DIPs. That
    // invalidates the popup match, restores the border and repeats forever.
    // Hide only the paint so WinUI keeps the same measured menu geometry.
    auto clearChrome = [&](auto const& element) {
        auto clear = Media::SolidColorBrush({0, 0, 0, 0});
        layers.push_back(
            {winrt::make_weak(node), element.Background(), clear, element.BorderBrush()});
        element.Background(clear);
        element.BorderBrush(clear);
    };
    auto name = node.Name();
    if (node.try_as<muxc::AppBarButton>() || node.try_as<muxc::MenuFlyoutItem>())
        return;
    if (auto popup = node.try_as<muxc::Primitives::Popup>()) {
        if (!submenu && name == L"OverflowPopup") {
            if (auto child = popup.Child())
                ClearLayers(child.try_as<FrameworkElement>(), depth + 1);
        }
        return;
    }
    if (auto grid = node.try_as<muxc::Grid>()) {
        if (name == L"ContentRoot" || name == L"PrimaryItemsRoot" ||
            name == L"OverflowContentRoot" || name == L"LayoutRoot") {
            clearChrome(grid);
        }
        if (name == L"PrimaryItemsRoot")
            return;
    }
    if (submenu && depth == 1) {
        if (auto border = node.try_as<muxc::Border>()) {
            clearChrome(border);
        }
        return;
    }
    using Tree = Media::VisualTreeHelper;
    for (int i = 0, n = Tree::GetChildrenCount(node); i < n; i++) {
        if (auto child = Tree::GetChild(node, i).try_as<FrameworkElement>())
            ClearLayers(child, depth + 1);
    }
}
static bool IsExplorerThread() {
    bool found = false;
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND w, LPARAM data) -> BOOL {
            wchar_t cls[80]{};
            GetClassNameW(w, cls, ARRAYSIZE(cls));
            if (!_wcsicmp(cls, L"CabinetWClass") ||
                !_wcsicmp(cls, L"XamlExplorerHostIslandWindow_WASDK")) {
                *reinterpret_cast<bool*>(data) = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

static void ObservePresenter(void* raw, bool toolbar = false) noexcept {
    static thread_local bool busy = false;
    if (!raw || busy || unloading || !hooksReady)
        return;
    busy = true;
    struct Reset {
        bool& value;
        ~Reset() {
            value = false;
        }
    } reset{busy};
    try {
        wf::IInspectable obj{nullptr};
        winrt::copy_from_abi(obj, raw);
        // CommandBarFlyout::CreatePresenter hosts the actual command bar in
        // FlyoutPresenter.Content. MenuFlyoutPresenter is already the control.
        // Never change the wrapper or another kind of flyout content.
        if (auto wrapper = obj.try_as<muxc::FlyoutPresenter>()) {
            auto content = wrapper.Content();
            if (!content || !content.try_as<MenuBar>())
                return;
            obj = content;
        }
        auto bar = obj.try_as<MenuBar>();
        auto list = obj.try_as<MenuList>();
        // The toolbar overflow popup is a Grid, not a MenuFlyoutPresenter.
        // Match the same shadow wrapper as File Explorer Styler's WindowGlass.
        if (toolbar) {
            auto presenter = obj.try_as<FrameworkElement>();
            if (!presenter || presenter.Name() != L"SecondaryItemsControl")
                return;
            auto wrapper = Media::VisualTreeHelper::GetParent(presenter).try_as<muxc::Grid>();
            if (!wrapper || wrapper.Name() != L"SecondaryItemsControlShadowWrapper")
                return;
        } else if (!bar && !list)
            return;
        if (!IsExplorerThread() ||
            !winrt::Windows::UI::ViewManagement::UISettings().AdvancedEffectsEnabled() ||
            winrt::Windows::UI::ViewManagement::AccessibilitySettings().HighContrast())
            return;
        auto e = obj.as<FrameworkElement>();
        std::erase_if(menus, [](auto& item) { return !item->command.get(); });
        for (auto& item : menus)
            if (item->command.get() == e) {
                item->PrepareMaterial(e);
                if (e.IsLoaded())
                    item->StartSharing();
                return;
            }
        auto shared = std::make_shared<MenuGlass>();
        {
            std::lock_guard guard(threadsMutex);
            auto queue = MenuQueue::GetForCurrentThread();
            if (!queue || unloading)
                return;
            menuQueues.insert_or_assign(GetCurrentThreadId(), winrt::make_weak(queue));
        }
        shared->toolbarOverflow = toolbar;
        shared->Attach(e, !!list || toolbar);
        menus.push_back(shared);
    } catch (...) {
        auto hr = winrt::to_hresult();
        Wh_Log(L"Leaving unsupported menu native: %08X", hr);
    }
}

// Only the documented WinRT arguments cross this boundary. The private
// DirectUI receiver is opaque and is passed straight to the original method.
using PresenterFn = HRESULT(WINAPI*)(void*, void*);
using LoadedFn = HRESULT(WINAPI*)(void*, void*, void*);
static PresenterFn prepareOriginal, childOriginal;
static LoadedFn loadedOriginal, overflowLoadedOriginal;
static HRESULT WINAPI OverflowLoaded(void* self, void* sender, void* args) {
    HRESULT hr = overflowLoadedOriginal(self, sender, args);
    if (SUCCEEDED(hr))
        ObservePresenter(sender, true);
    return hr;
}
static HRESULT WINAPI Prepare(void* self, void* presenter) {
    if (presenter)
        ObservePresenter(presenter);
    HRESULT hr = prepareOriginal(self, presenter);
    if (SUCCEEDED(hr))
        ObservePresenter(presenter);
    return hr;
}
static HRESULT WINAPI Child(void* self, void* child) {
    // put_Child may load the presenter synchronously. The post-call
    // observation alone misses the first open of View and Filter.
    if (child)
        ObservePresenter(child);
    HRESULT hr = childOriginal(self, child);
    if (SUCCEEDED(hr))
        ObservePresenter(child);
    return hr;
}
static HRESULT WINAPI Loaded(void* self, void* sender, void* args) {
    HRESULT hr = loadedOriginal(self, sender, args);
    if (SUCCEEDED(hr))
        ObservePresenter(sender);
    return hr;
}

// WinUI 2 and 3 can both be named Microsoft.UI.Xaml.dll in Explorer.
// Resolve only the Windows App Runtime version, off the shell UI thread.
static bool InstallHooks(HMODULE module) {
    // Microsoft.UI.Xaml.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"?OnSecondaryItemsControlLoaded@CommandBar@DirectUI@@AEAAJPEAUIInspectable@@PEAUIRoutedEventArgs@Xaml@UI@Microsoft@ABI@@@Z"},
         &overflowLoadedOriginal,
         OverflowLoaded,
         true},
        {{L"?PreparePresenter@FlyoutBase@DirectUI@@AEAAJPEAUIControl@Controls@Xaml@UI@Microsoft@ABI@@@Z"},
         &prepareOriginal,
         Prepare,
         true},
        {{L"?put_Child@PopupGenerated@DirectUI@@UEAAJPEAUIUIElement@Xaml@UI@Microsoft@ABI@@@Z"},
         &childOriginal,
         Child,
         true},
        {{L"?OnPresenterLoaded@FlyoutBase@DirectUI@@AEAAJPEAUIInspectable@@PEAUIRoutedEventArgs@Xaml@UI@Microsoft@ABI@@@Z"},
         &loadedOriginal,
         Loaded,
         true},
    };
    // The hook signatures above are decorated MSVC names. Keep the default cache.
    WH_HOOK_SYMBOLS_OPTIONS options{sizeof(options), nullptr, TRUE, nullptr};
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks), &options) ||
        (!prepareOriginal && !childOriginal && !loadedOriginal) || unloading)
        return false;
    if (!Wh_ApplyHookOperations() || unloading)
        return false;
    hooksReady = true;
    return true;
}

// Register before scanning so an indirect dependency load cannot fall
// between the initial enumeration and the wait. Resolve all functions up front.
static HANDLE stopEvent, loadedEvent, worker;
static void* loaderCookie;
struct LoaderString {
    USHORT length, capacity;
    const wchar_t* data;
};
struct LoaderEntry {
    ULONG flags;
    const LoaderString* fullName;
    const LoaderString* baseName;
    void* base;
    ULONG size;
};
using LoadCallback = void(NTAPI*)(ULONG, const LoaderEntry*, void*);
using RegisterLoader = LONG(NTAPI*)(ULONG, LoadCallback, void*, void**);
static LONG(NTAPI* unregisterLoader)(void*);
static LONG(NTAPI* signalEvent)(HANDLE, LONG*);

// Called under the loader lock. Only inspect the counted basename and
// signal via ntdll. The worker validates the runtime path outside the lock.
static void NTAPI OnDllChange(ULONG reason, const LoaderEntry* entry, void* event) {
    if (reason != 1 || !entry || !entry->baseName)
        return;
    static constexpr wchar_t name[] = L"microsoft.ui.xaml.dll";
    auto base = entry->baseName;
    if (!base->data || base->length != sizeof(name) - sizeof(wchar_t))
        return;
    for (size_t i = 0; i < ARRAYSIZE(name) - 1; ++i) {
        wchar_t c = base->data[i];
        if (c >= L'A' && c <= L'Z')
            c += L'a' - L'A';
        if (c != name[i])
            return;
    }
    signalEvent(event, nullptr);
}

static void StopWatchingLoads() {
    if (loaderCookie && unregisterLoader(loaderCookie) >= 0)
        loaderCookie = nullptr;
}

static HMODULE FindWinUI() {
    HMODULE modules[2048];
    DWORD bytes = 0;
    if (!EnumProcessModules(GetCurrentProcess(), modules, sizeof(modules), &bytes))
        return nullptr;
    for (size_t i = 0; i < std::min<size_t>(bytes / sizeof(HMODULE), ARRAYSIZE(modules)); i++) {
        wchar_t path[MAX_PATH];
        DWORD length = GetModuleFileNameW(modules[i], path, ARRAYSIZE(path));
        if (!length || length >= ARRAYSIZE(path) ||
            _wcsicmp(PathFindFileNameW(path), L"Microsoft.UI.Xaml.dll") ||
            !StrStrIW(path, L"Microsoft.WindowsAppRuntime"))
            continue;
        HMODULE module{};
        if (GetModuleHandleExW(0, path, &module))
            return module;
    }
    return nullptr;
}

static DWORD WINAPI WaitForWinUI(void*) {
    HANDLE events[]{stopEvent, loadedEvent};
    while (WaitForMultipleObjects(2, events, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
        if (auto module = FindWinUI()) {
            StopWatchingLoads();
            const bool installed = !unloading && InstallHooks(module);
            FreeLibrary(module);
            if (!installed)
                Wh_Log(L"WinUI symbols unavailable; menus unchanged");
            break;
        }
    }
    return 0;
}

BOOL Wh_ModInit() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    // Start signaled to cover modules loaded before our hook became active.
    loadedEvent = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto registerLoader = reinterpret_cast<RegisterLoader>(
        GetProcAddress(ntdll, "LdrRegisterDllNotification"));
    unregisterLoader = reinterpret_cast<decltype(unregisterLoader)>(
        GetProcAddress(ntdll, "LdrUnregisterDllNotification"));
    signalEvent = reinterpret_cast<decltype(signalEvent)>(GetProcAddress(ntdll, "NtSetEvent"));
    if (!stopEvent || !loadedEvent || !registerLoader || !unregisterLoader || !signalEvent ||
        registerLoader(0, OnDllChange, loadedEvent, &loaderCookie) < 0) {
        if (stopEvent)
            CloseHandle(stopEvent);
        if (loadedEvent)
            CloseHandle(loadedEvent);
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit() {
    worker = CreateThread(nullptr, 0, WaitForWinUI, nullptr, 0, nullptr);
    if (!worker) {
        StopWatchingLoads();
        Wh_Log(L"Could not start symbol lookup, keeping native menus");
    }
}
void Wh_ModBeforeUninit() {
    unloading = true;
    hooksReady = false;
    SetEvent(stopEvent);
    if (worker) {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
    // The worker can also unregister after discovery. Join it first.
    StopWatchingLoads();
    CloseHandle(loadedEvent);
    CloseHandle(stopEvent);
}
static void ReleaseThreadMenus() noexcept {
    decltype(menus){}.swap(menus);
    threadDispatcher.reset();
}

void Wh_ModUninit() {
    decltype(menuQueues) queues;
    {
        std::lock_guard guard(threadsMutex);
        queues.swap(menuQueues);
    }

    // Post every cleanup before waiting. The dispatcher may cancel a queued
    // handler on shutdown, so use the lifetime of the WinRT delegates as the
    // completion barrier. Do not hold a queue or the registry lock while waiting.
    for (auto& [id, weak] : queues) {
        try {
            auto queue = weak.get();
            if (!queue)
                continue;
            if (!queue.TryEnqueue(
                           winrt::Microsoft::UI::Dispatching::DispatcherQueuePriority::High,
                           []() noexcept { ReleaseThreadMenus(); })) {
                Wh_Log(L"Menu dispatcher %lu is shutting down", id);
            }
        } catch (...) {
            Wh_Log(L"Menu dispatcher %lu unavailable during shutdown", id);
        }
    }
    queues.clear();
    // Includes queued cleanup, outstanding timer callbacks and effect objects.
    // Never unload callback code or permanently pin an old copy in Explorer.
    const auto start = GetTickCount64();
    bool logged = false;
    while (auto remaining = static_cast<unsigned>(winrt::get_module_lock())) {
        if (!logged && GetTickCount64() - start >= 2000) {
            Wh_Log(L"Still waiting for menu cleanup after 2 seconds (%u WinRT references)",
                   remaining);
            logged = true;
        }
        Sleep(10);
    }
}
