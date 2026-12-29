// ==WindhawkMod==
// @id              overhaulded-alt-tab
// @name            OverhauldedWin Alt+Tab
// @description     Replaces the boring Windows Alt+Tab with a modern and elegant window switcher.
// @version         1.4.0
// @author          IMiloDev
// @github          https://github.com/IMiloDev
// @homepage        https://github.com/IMiloDev/OverhauldedWin
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lshell32 -lgdi32 -ladvapi32 -lole32 -loleaut32 -lruntimeobject -lcoremessaging
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Overhaulded Task Switcher  

A modern, fluid and highly visual replacement for the native Windows Alt+Tab experience.
  
Built from scratch in native C++ as a project to explore Windows APIs, graphics, animation systems and desktop customization. You can also see the original [GITHUB REPOSITORY](https://github.com/IMiloDev/OverhauldedWin) to send me issues.

## Screenshot 
![OverhauldedWin Task Switcher](https://raw.githubusercontent.com/IMiloDev/OverhauldedWin/main/assets/icons/task_switcher.png)

Overhaulded also aims to remain visually distinct from other Windows task-switcher projects while exploring its own interaction and visual language.

## Design

Overhaulded focuses on a dark, minimal interface inspired by modern desktop UI design while keeping the selector feeling native to Windows.

The visual system uses a Black Obsidian surface with:

- Rounded cards
- Subtle downward shadows
- Content-based illumination
- Soft depth separation
- Smooth transitions
- A fixed central visualizer

The central visualizer remains fixed while the cards move through the carousel, creating the impression of navigating through a physical stack of windows rather than moving the entire interface. An optional adaptive Grid layout presents all open windows in a centered arrangement while reusing the same card rendering, per-window icon-derived colors, DWM previews and background materials.

## Smooth Animations

### Open / Close

![OverhauldedWin Open Animation](https://raw.githubusercontent.com/IMiloDev/OverhauldedWin/main/assets/icons/open.webp)

### Navigation

![OverhauldedWin](https://raw.githubusercontent.com/IMiloDev/OverhauldedWin/main/assets/icons/desplacement.webp)

### Window Close

![OverhauldedWin](https://raw.githubusercontent.com/IMiloDev/OverhauldedWin/main/assets/icons/close_window.webp)

---


## Controls

| Shortcut                                     | Action                        |
| -------------------------------------------- | ----------------------------- |
| `Alt + Tab`                                  | Move to the next window       |
| `Alt + Shift + Tab`                          | Move to the previous window   |
| `AltGr + Tab`                                | Move to the next window       |
| `Alt + Tab` + release `Alt`                  | Activate the selected window  |
| `Alt + Tab` + arrows                         | Navigate through the selector |
| `AltGr + Tab` + arrows                       | Navigate through the selector |

## What's New in 1.3.3

- **Frosted Glass:** New live desktop backdrop with GPU-accelerated Gaussian blur.
- **Customizable backgrounds:** Adjust blur intensity, tint, opacity and corner radius.
- **Three background modes:** Frosted Glass, Transparent - DWM and None.
- **Improved window activation:** Better handling of minimized and elevated applications.
- **Refined animations:** Smoother window expansion and better synchronization with DWM transitions.
- **Multi-monitor improvements:** More accurate positioning and DPI-aware scaling.
- **Animation settings:** Independent controls for card navigation and selector transitions.


## Compatibility

Overhaulded is currently designed specifically *for Windows 11.*

The project is still under active development, so behavior may vary depending on:

- Display scaling
- Multiple-monitor configurations
- Windows configuration
- Application window types
- Other Alt+Tab/task-switcher modifications

Running multiple applications that replace the native Windows task switcher at the same time may cause conflicts.

## License

This project is licensed under the [MIT License](https://github.com/IMiloDev/OverhauldedWin/blob/main/LICENSE).

---

THANKS FOR EVERYONE.

![OverhauldedWin Task Switcher](https://raw.githubusercontent.com/IMiloDev/OverhauldedWin/main/assets/icons/preview.gif)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Layout:
    - Style: "Carousel"
      $name: Selector style
      $description: Choose between the original Carousel and the adaptive Grid.
      $options:
      - "Carousel": Carousel
      - "Grid": Grid
  $name: Layout
- Grid:
    - CardWidth: 340
      $name: Card width
      $description: Preferred width of each Grid card in logical pixels.
    - CardHeight: 205
      $name: Card height
      $description: Preferred height of each Grid card in logical pixels.
    - Gap: 18
      $name: Card spacing
      $description: Space between Grid cards in logical pixels.
  $name: Grid
  #! $showIf:
  #!   Layout.Style: Grid
- Appearance:
    - Theme: "System"
      $name: Theme
      $description: Select the card color theme. System follows the Windows app theme.
      $options:
      - "System": System 
      - "Dark": Dark
      - "Light": Light
    - Scale: "100"
      $name: Scale
      $description: Overall task switcher scale.
      $options:
      - "50": 50%
      - "75": 75%
      - "90": 90%
      - "100": 100% 
      - "110": 110%
      - "125": 125%
    - Cards:
        - Normal:
            - Color: "#050507"
              $name: Card color
              $description: Base color of unselected cards in Dark mode.
          $name: Normal card appearance
        - Selected:
            - Color: "#090A0B"
              $name: Selected card color
              $description: Base color of the selected card in Dark mode.
          $name: Selected card appearance
        - ExpandSelectedWindow: true
          $name: Expand selected window
          $description: Animate the selected card toward the selected window when confirmed.
      $name: Card appearance
  $name: Appearance
- Animation:
    - Style: "Cinematic"
      $name: Background and selector animation style
      $description: Select the style for opening and closing the selector/background. Card navigation is configured separately under Card navigation.
      $options:
      - "Linear": Linear
      - "Bouncy": Bouncy
      - "RCT": RCT (horizontal line reveal)
      - "Cinematic": Cinematic (depth and controlled overshoot)
    - Speed: "100"
      $name: Animation speed
      $description: Relative speed of animations.
      $options:
      - "75": 75%
      - "100": 100% 
      - "125": 125%
      - "150": 150%
    - PerformanceMode: "smooth"
      $name: Performance mode
      $description: Controls the animation update frequency.
      $options:
      - "smooth": Smooth
      - "balanced": Balanced
    - CardNavigation:
        - MotionStyle: "Smooth"
          $name: Motion style
          $description: Controls card-to-card navigation independently from the background opening and closing animation.
          $options:
          - "Smooth": Smooth (no overshoot)
          - "Linear": Linear
          - "Bouncy": Bouncy
        - MotionSpeed: "100"
          $name: Motion speed
          $description: Controls horizontal drag sensitivity and card navigation duration. Higher values move faster.
          $options:
          - "75": 75% 
          - "100": 100%
          - "125": 125%
          - "150": 150%
          - "175": 175%
          - "200": 200% 
      $name: Card navigation
      #! $showIf:
      #!   Layout.Style: Carousel
  $name: Animation
- Background:
    - Mode: "frosted"
      $name: Background mode
      $description: Select the surface rendered behind the cards.
      $options:
      - "frosted": Frosted Glass
      - "dwm": Transparent - DWM
      - "none": None
    - FrostedGlass:
        - BlurAmount: 10
          $name: Blur amount
          $description: Gaussian blur standard deviation in logical pixels (0-60).
        - TintColor: "#141A22"
          $name: Tint color
          $description: Color blended over the live backdrop.
        - TintOpacity: 35
          $name: Tint opacity
          $description: Tint opacity (0-100).
        - CornerRadius: 28
          $name: Corner radius
          $description: Independent outer surface corner radius (0-64).
      $name: Frosted Glass settings
      #! $showIf:
      #!   Mode: frosted
    - Dwm:
        - BackgroundColor: "#141A22"
          $name: Background color
          $description: Tint of the single transparent surface behind the cards.
        - Opacity: 20
          $name: Opacity
          $description: Transparency of the background surface (0-100).
      $name: Transparent DWM settings
      #! $showIf:
      #!   Mode: dwm
  $name: Background
- Behavior:
    - MonitorFilter: "All"
      $name: Windows shown
      $description: Choose which windows appear in the switcher. With a monitor filter the switcher also opens on that monitor. If that monitor has no windows, all windows are shown.
      $options:
      - "All": All monitors 
      - "Cursor": Only the monitor where the mouse cursor is
      - "Foreground": Only the monitor of the active window
  $name: Behavior
*/
// ==/WindhawkModSettings==

/*
Third-party notice for the Composition effect interop and backdrop-host pattern:
Portions adapted from Island Command Center by Matt Pincoski.
Copyright (c) 2026 Matt Pincoski. Licensed under the MIT License.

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

#include <windows.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <utility>
#include <new>
#include <optional>
#include <cwchar>
#include <cstring>
#include <cstdint>
#include <tlhelp32.h>
#include <windhawk_utils.h>
#include <dispatcherqueue.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>


namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wucd = winrt::Windows::UI::Composition::Desktop;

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
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown,
                       "2FC57384-A068-44D7-A331-30982FCF7177")
{
    STDMETHOD(GetEffectId)(GUID* id) PURE;
    STDMETHOD(GetNamedPropertyMapping)(LPCWSTR name, UINT* index,
                                       GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) PURE;
    STDMETHOD(GetPropertyCount)(UINT* count) PURE;
    STDMETHOD(GetProperty)(UINT index,
        winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) PURE;
    STDMETHOD(GetSource)(UINT index, IGraphicsEffectSource** source) PURE;
    STDMETHOD(GetSourceCount)(UINT* count) PURE;
};
#undef INTERFACE

} // namespace Effects
} // namespace Graphics
} // namespace Windows
} // namespace ABI

namespace awge = ABI::Windows::Graphics::Effects;

template <>
inline constexpr winrt::guid winrt::impl::guid_v<awge::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

template <>
inline constexpr winrt::guid winrt::impl::guid_v<
    winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>};

namespace ABI {
namespace Windows {
namespace UI {
namespace Composition {

#undef INTERFACE
#define INTERFACE ICompositorDesktopInterop
DECLARE_INTERFACE_IID_(ICompositorDesktopInterop, IUnknown,
                       "29E691FA-4567-4DCA-B319-D0F207EB6807")
{
    STDMETHOD(CreateDesktopWindowTarget)(HWND hwndTarget, BOOL isTopmost,
                                         void** result) PURE;
    STDMETHOD(EnsureOnThread)(DWORD threadId) PURE;
};
#undef INTERFACE

} // namespace Composition
} // namespace UI
} // namespace Windows
} // namespace ABI

template <>
inline constexpr winrt::guid winrt::impl::guid_v<
    ABI::Windows::UI::Composition::ICompositorDesktopInterop>{
    0x29E691FA, 0x4567, 0x4DCA, {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};

namespace ABI {
namespace Windows {
namespace UI {
namespace Composition {

#undef INTERFACE
#define INTERFACE ICompositorInterop
DECLARE_INTERFACE_IID_(ICompositorInterop, IUnknown,
                       "25297D5C-3AD4-4C9C-B5CF-E36A38512330")
{
    STDMETHOD(CreateCompositionSurfaceForHandle)(HANDLE handle, void** result) PURE;
    STDMETHOD(CreateCompositionSurfaceForSwapChain)(IUnknown* swapChain,
                                                    void** result) PURE;
    STDMETHOD(CreateGraphicsDevice)(IUnknown* device, void** result) PURE;
};
#undef INTERFACE

} // namespace Composition
} // namespace UI
} // namespace Windows
} // namespace ABI

template <>
inline constexpr winrt::guid winrt::impl::guid_v<
    ABI::Windows::UI::Composition::ICompositorInterop>{
    0x25297D5C, 0x3AD4, 0x4C9C, {0xB5, 0xCF, 0xE3, 0x6A, 0x38, 0x51, 0x23, 0x30}};

static const GUID kGaussianBlurEffectClsid = {
    0x1feb6d69, 0x2fe6, 0x4ac9, { 0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5 }
};

namespace overhaulded_frosted {
using PropAbi = winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>;

struct GaussianBlurEffect : winrt::implements<
    GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource,
    awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float BlurAmount = 22.0f;
    uint32_t Optimization = 1u;
    uint32_t BorderMode = D2D1_BORDER_MODE_HARD;

    winrt::hstring Name() { return name_; }
    void Name(winrt::hstring value) { name_ = value; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kGaussianBlurEffectClsid;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name, UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!name || !index || !mapping) return E_INVALIDARG;
        if (wcscmp(name, L"BlurAmount") == 0)
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
        else if (wcscmp(name, L"Optimization") == 0)
            *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
        else if (wcscmp(name, L"BorderMode") == 0)
            *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
        else
            return E_INVALIDARG;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 3;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, PropAbi** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        using winrt::Windows::Foundation::PropertyValue;
        switch (index) {
            case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
                *value = PropertyValue::CreateSingle(BlurAmount).as<PropAbi>().detach();
                break;
            case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
                *value = PropertyValue::CreateUInt32(Optimization).as<PropAbi>().detach();
                break;
            case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
                *value = PropertyValue::CreateUInt32(BorderMode).as<PropAbi>().detach();
                break;
            default:
                return E_BOUNDS;
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSource(UINT index,
        awge::IGraphicsEffectSource** source) noexcept override {
        if (!source) return E_INVALIDARG;
        if (index != 0 || !Source) return E_BOUNDS;
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }

private:
    winrt::hstring name_ = L"OverhauldedGaussianBlur";
};
} // namespace overhaulded_frosted

typedef DWORD (WINAPI* GetFileVersionInfoSizeWFn)(LPCWSTR, LPDWORD);
typedef BOOL (WINAPI* GetFileVersionInfoWFn)(LPCWSTR, DWORD, DWORD, LPVOID);
typedef BOOL (WINAPI* VerQueryValueWFn)(LPCVOID, LPCWSTR, LPVOID*, PUINT);

// SETTINGS

static const wchar_t kWindowClassName[] = L"OverhauldedAltTabSelector";

static const int kSelectorWidth = 1220;
static const int kSelectorHeight = 430;
static const int kMaxCarouselSlots = 32;
static const int kCarouselMaxCards = 7;
static const int kMaxGridCards = kMaxCarouselSlots;
enum class SelectorLayoutStyle { Carousel, Grid };
static SelectorLayoutStyle g_selectorLayoutStyle = SelectorLayoutStyle::Carousel;
static int g_gridCardWidth = 340;
static int g_gridCardHeight = 205;
static int g_gridGap = 18;
static bool IsGridLayout()
{
    return g_selectorLayoutStyle == SelectorLayoutStyle::Grid;
}
enum class MonitorFilterMode { All, Cursor, Foreground };
static MonitorFilterMode g_monitorFilterMode = MonitorFilterMode::All;
static int g_uiScalePercent = 100;
static int g_animationSpeedPercent = 100;
static COLORREF g_textNormalColor = RGB(230, 230, 230);
static COLORREF g_textSelectedColor = RGB(255, 255, 255);
static COLORREF g_counterTextColor = RGB(190, 190, 190);

enum class BaseBackgroundMode
{
    None,
    Dwm,
    Frosted
};

struct ShadowSprite
{
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    int size = 0;
    int margin = 0;
    int radius = 0;
};
static ShadowSprite g_shadowSprite;
typedef BOOL (WINAPI* AlphaBlendProc)(HDC, int, int, int, int, HDC, int, int,
                                      int, int, BLENDFUNCTION);
static HMODULE g_msimg32Module = nullptr;
static AlphaBlendProc g_pAlphaBlend = nullptr;
static BaseBackgroundMode g_baseBackgroundMode = BaseBackgroundMode::Frosted;
static float g_frostedBlurAmount = 10.0f;
static COLORREF g_frostedTintColor = RGB(20, 26, 34);
static float g_frostedTintOpacity = 0.35f;
static int g_frostedCornerRadius = 28;

static bool IsFrostedBackgroundActive()
{
    return g_baseBackgroundMode == BaseBackgroundMode::Frosted;
}


static bool IsBackgroundSpotlightAllowed()
{
    return g_baseBackgroundMode == BaseBackgroundMode::Dwm ||
           g_baseBackgroundMode == BaseBackgroundMode::Frosted;
}

static COLORREF g_dwmBackgroundColor = RGB(20, 26, 34);
static float g_dwmBackgroundOpacity = 0.20f;
static COLORREF g_dwmConfiguredBackgroundColor = RGB(20, 26, 34);
static float g_dwmConfiguredBackgroundOpacity = 0.20f;

static const float kSpotlightRadiusDip = 116.0f;
static ID2D1RadialGradientBrush* g_ambientShadowBrush = nullptr;
static ID2D1RadialGradientBrush* g_backgroundSpotlightBrush = nullptr;
static COLORREF g_backgroundSpotlightBrushColor = CLR_INVALID;
static POINT g_backgroundSpotlightPoint = {};
static bool g_backgroundSpotlightActive = false;

static const int kCounterWidth = 140;
static const int kCounterHeight = 28;
static const int kCounterTop = 378;
static const float kCardSurfaceOpacity = 0.75f;
enum class AppearanceTheme { System, Dark, Light };
static AppearanceTheme g_appearanceTheme = AppearanceTheme::System;
static bool g_lightThemeActive = false;
static COLORREF g_cardConfiguredNormalColor = RGB(5, 5, 7);
static COLORREF g_cardConfiguredSelectedColor = RGB(9, 10, 11);
static COLORREF g_cardNormalColor = RGB(5, 5, 7);
static COLORREF g_cardSelectedColor = RGB(9, 10, 11);
static const UINT_PTR kActivityTimerId = 77;
static const UINT_PTR kTabRepeatTimerId = 89;
static const UINT_PTR kSelectorMotionTimerId = 90;
static const UINT_PTR kWindowListRefreshTimerId = 92;
static const float kNavigationDuration = 170.0f;
static const float kBouncyNavigationDuration = 200.0f;
static const int kDefaultAnimationFps = 120;
enum class AnimationStyle { Linear, Bouncy, Rct, Cinematic };
static AnimationStyle g_animationStyle = AnimationStyle::Linear;
enum class CardMotionStyle { Smooth, Linear, Bouncy };
static CardMotionStyle g_cardMotionStyle = CardMotionStyle::Smooth;
static int g_cardMotionSpeedPercent = 100;
static bool g_expandSelectedWindow = true;
static int g_animationFps = kDefaultAnimationFps;
// Effective frame rate actually served by the pump. Starts at the configured
// target and steps down under sustained load (120 -> 60 -> 40) so a busy GPU
// (e.g. an HD video on older hardware) yields steady frames instead of
// judder; it recovers upward once frames fit the budget again.
static int g_effectiveFps = kDefaultAnimationFps;
// The adaptive pump never serves below 60 fps (or below the configured
// target when that is lower): on old hardware a steady 60 is the goal,
// not a slide to 40 with uneven frames.
static const int kMinEffectiveFps = 60;
// Set while paints overrun even a 60 fps budget; painters then shed
// optional work (gradient surfaces, layered shadows) until paints recover.
static bool g_perfDegraded = false;
static double g_perfDegradedUntilMs = 0.0;
static double g_paintCostEmaMs = 2.0; // typical paint cost, learned per frame
static double g_frameWorkEmaMs = 3.0; // typical total RunFrame cost (motion+thumbs+paint)
static int g_overBudgetStreak = 0;
static int g_underBudgetStreak = 0;

static int GetCarouselCenterSlot();
static int GetCarouselSlotCount();
static void RequestFrame();
static bool PerfDegraded();
static int GetSelectorCornerRadiusPx(int width, int height);
static float AnimationDuration(float baseMs)
{
    return baseMs * 100.0f / static_cast<float>(g_animationSpeedPercent);
}
static float CardNavigationDuration()
{
    const float baseDuration = g_cardMotionStyle == CardMotionStyle::Bouncy
        ? kBouncyNavigationDuration : kNavigationDuration;
    return baseDuration * 100.0f /
        static_cast<float>(g_animationSpeedPercent) *
        100.0f / static_cast<float>(g_cardMotionSpeedPercent);
}
static void ApplyVisualStylePalette();
static bool ReadWindowsAppsLightTheme();

static void LoadTaskSwitcherSettings()
{
    auto read = [](PCWSTR key) {
        auto setting = WindhawkUtils::StringSetting::make(key);
        return std::wstring(setting.get());
    };
    auto readNumber = [](PCWSTR key, int low, int high) {
        const int value = Wh_GetIntSetting(key);
        return std::max(low, std::min(high, value));
    };

    std::wstring layoutStyle = read(L"Layout.Style");
    g_selectorLayoutStyle = layoutStyle == L"Grid"
        ? SelectorLayoutStyle::Grid : SelectorLayoutStyle::Carousel;

    g_gridCardWidth = readNumber(L"Grid.CardWidth", 180, 560);
    g_gridCardHeight = readNumber(L"Grid.CardHeight", 110, 360);
    g_gridGap = readNumber(L"Grid.Gap", 4, 64);

    std::wstring appearanceTheme = read(L"Appearance.Theme");
    g_appearanceTheme = appearanceTheme == L"Dark" ? AppearanceTheme::Dark
        : appearanceTheme == L"Light" ? AppearanceTheme::Light
        : AppearanceTheme::System;
    g_lightThemeActive = g_appearanceTheme == AppearanceTheme::Light ||
        (g_appearanceTheme == AppearanceTheme::System &&
         ReadWindowsAppsLightTheme());

    std::wstring monitorFilter = read(L"Behavior.MonitorFilter");
    g_monitorFilterMode = monitorFilter == L"Cursor" ? MonitorFilterMode::Cursor
        : monitorFilter == L"Foreground" ? MonitorFilterMode::Foreground
        : MonitorFilterMode::All;

    std::wstring scale = read(L"Appearance.Scale");
    g_uiScalePercent = 100;
    if (!scale.empty())
    {
        wchar_t* end = nullptr;
        long parsed = wcstol(scale.c_str(), &end, 10);
        if (end != scale.c_str())
            g_uiScalePercent = static_cast<int>(std::max(50L, std::min(125L, parsed)));
    }

    std::wstring speed = read(L"Animation.Speed");
    g_animationSpeedPercent = (speed == L"75" ? 75 : speed == L"125" ? 125 : speed == L"150" ? 150 : 100);
    std::wstring mode = read(L"Animation.PerformanceMode");
    g_animationFps = mode == L"balanced" ? 90 : kDefaultAnimationFps;
    g_effectiveFps = g_animationFps;

    std::wstring style = read(L"Animation.Style");
    g_animationStyle = style == L"Bouncy" ? AnimationStyle::Bouncy
                     : style == L"RCT" ? AnimationStyle::Rct
                     : style == L"Cinematic" ? AnimationStyle::Cinematic
                     : AnimationStyle::Linear;

    std::wstring cardMotion = read(L"Animation.CardNavigation.MotionStyle");
    g_cardMotionStyle = cardMotion == L"Linear" ? CardMotionStyle::Linear
                      : cardMotion == L"Bouncy" ? CardMotionStyle::Bouncy
                      : CardMotionStyle::Smooth;
    const int cardSpeed = _wtoi(read(L"Animation.CardNavigation.MotionSpeed").c_str());

    g_cardMotionSpeedPercent =
        (cardSpeed == 75 || cardSpeed == 100 ||
         cardSpeed == 125 || cardSpeed == 150 ||
         cardSpeed == 175 || cardSpeed == 200)
            ? cardSpeed
            : 100;
    g_expandSelectedWindow =
        Wh_GetIntSetting(L"Appearance.Cards.ExpandSelectedWindow") != 0;

    std::wstring background = read(L"Background.Mode");
    Wh_Log(L"[FS] Background read = '%s'", background.c_str());
    g_baseBackgroundMode = background == L"none" ? BaseBackgroundMode::None
        : background == L"dwm" ? BaseBackgroundMode::Dwm
        : BaseBackgroundMode::Frosted;

    auto parseColor = [](const std::wstring& raw, COLORREF fallback) {
        size_t first = raw.find_first_not_of(L" \t");
        if (first == std::wstring::npos)
            return fallback;
        size_t last = raw.find_last_not_of(L" \t");
        std::wstring value = raw.substr(first, last - first + 1);
        if (!value.empty() && value[0] == L'#')
            value.erase(0, 1);
        if (value.size() != 6)
            return fallback;
        unsigned long rgb = 0;
        for (wchar_t ch : value)
        {
            unsigned long digit;
            if (ch >= L'0' && ch <= L'9') digit = ch - L'0';
            else if (ch >= L'a' && ch <= L'f') digit = ch - L'a' + 10;
            else if (ch >= L'A' && ch <= L'F') digit = ch - L'A' + 10;
            else return fallback;
            rgb = rgb * 16 + digit;
        }
        return RGB((rgb >> 16) & 0xff, (rgb >> 8) & 0xff, rgb & 0xff);
    };

    g_cardConfiguredNormalColor = parseColor(
        read(L"Appearance.Cards.Normal.Color"), RGB(5, 5, 7));
    g_cardConfiguredSelectedColor = parseColor(
        read(L"Appearance.Cards.Selected.Color"), RGB(9, 10, 11));
    g_dwmConfiguredBackgroundColor = parseColor(
        read(L"Background.Dwm.BackgroundColor"), RGB(20, 26, 34));
    g_dwmConfiguredBackgroundOpacity = static_cast<float>(
        readNumber(L"Background.Dwm.Opacity", 0, 100)) / 100.0f;

    g_frostedBlurAmount = static_cast<float>(
        readNumber(L"Background.FrostedGlass.BlurAmount", 0, 60));
    g_frostedTintColor = parseColor(
        read(L"Background.FrostedGlass.TintColor"), RGB(20, 26, 34));
    g_frostedTintOpacity = static_cast<float>(
        readNumber(L"Background.FrostedGlass.TintOpacity", 0, 100)) / 100.0f;
    g_frostedCornerRadius = readNumber(
        L"Background.FrostedGlass.CornerRadius", 0, 64);

    ApplyVisualStylePalette();

}


// ANIMATION CLOCK AND CURVES
static LONGLONG g_qpcFrequency = 0;
static double QpcNowMs()
{
    if (g_qpcFrequency == 0)
    {
        LARGE_INTEGER frequency = {};
        QueryPerformanceFrequency(&frequency);
        g_qpcFrequency = frequency.QuadPart > 0 ? frequency.QuadPart : 1;
    }
    LARGE_INTEGER counter = {};
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) * 1000.0 /
           static_cast<double>(g_qpcFrequency);
}

static double g_frameTimeMs = 0.0;
static bool g_inFrame = false;
// Animation time is always real QPC time. The vblank sample computed by the
// pump is used only to schedule the next wake; freezing animation progress
// at that theoretical vblank made every motion jump whenever the UI thread
// woke late (busy CPU/GPU), which reads as judder even at a high fps count.
// g_inFrame/g_frameTimeMs are kept for the call sites that snapshot a frame
// timestamp, but they no longer feed ElapsedFraction.
static double FrameClockNow()
{
    (void)g_inFrame;
    (void)g_frameTimeMs;
    return QpcNowMs();
}

static float Clamp01(float v)
{
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}
static float EaseSmooth(float t)
{
    t = Clamp01(t);
    return t * t * (3.0f - 2.0f * t);
}
static float EaseOutCubic(float t)
{
    float u = 1.0f - Clamp01(t);
    return 1.0f - u * u * u;
}
static float EaseOutBack(float t, float overshoot = 1.15f)
{
    t = Clamp01(t);
    const float c1 = overshoot;
    const float c3 = c1 + 1.0f;
    const float u = t - 1.0f;
    return 1.0f + c3 * u * u * u + c1 * u * u;
}
static float EaseInCubic(float t)
{
    t = Clamp01(t);
    return t * t * t;
}
static float ElapsedFraction(double startMs, float durationMs)
{
    double elapsed = FrameClockNow() - startMs;
    if (elapsed < 0.0)
        elapsed = 0.0;
    return durationMs > 0.0f
        ? Clamp01(static_cast<float>(elapsed / durationMs)) : 1.0f;
}

static const UINT kTabRepeatInitialDelayMs = 325;
static const UINT kTabRepeatIntervalMs = 125;
static const ULONGLONG kSelectorFailsafeMs = 8000;
static const float kReferenceScreenWidth = 1366.0f;
static const float kReferenceScreenHeight = 768.0f;
static const float kMinimumUiScale = 0.55f;

struct UIScaleState
{
    float value = 1.0f;
    float dpiScale = 1.0f;
    int screenWidth = 1366;
    int screenHeight = 768;
};
static UIScaleState g_uiScale;
static int g_runtimeSelectorWidth = kSelectorWidth;
static int g_runtimeSelectorHeight = kSelectorHeight;
static float g_sceneScaleX = 1.0f;
static float g_sceneScaleY = 1.0f;
static float g_sceneOpacity = 1.0f;
static POINT g_selectionExpansionSceneOffset = {};
static bool g_selectionExpansionActive = false;
static bool g_selectionExpansionFinishPending = false;
static bool g_selectionActivationRequested = false;
static ULONGLONG g_selectionActivationRequestTick = 0;
static ULONGLONG g_selectionTargetReadyTick = 0;
static const ULONGLONG kSelectionActivationWaitMaxMs = 900;
static float g_selectionExpansionDurationMs = 300.0f;
static HWND g_selectionExpansionTarget = nullptr;
static RECT g_selectionExpansionStartRect = {};
static RECT g_selectionExpansionRect = {};
static RECT g_selectionExpansionDestinationRect = {};
static RECT g_selectionExpansionWorkRect = {};
static double g_selectionExpansionStart = 0.0;
static float g_selectionExpansionProgress = 0.0f;
static float g_scenePresence = 1.0f;
static float g_closeStartPresence = 1.0f;
static float g_carouselSpread = 1.0f;
static float g_cardSnapScale = 1.0f;
static int g_staticPreviousSelected = -1;
// Grid selection frame (closes on one card, opens on the next).
static int g_frameSlot = -1;          // slot the frame is heading to
static bool g_frameAnimating = false;
static double g_frameStartMs = 0.0;
static D2D1_RECT_F g_frameFrom = {};
static D2D1_RECT_F g_frameDrawn = {}; // last rect on screen
static float g_frameStartSides = 1.0f;
static float g_frameSides = 1.0f;     // 0 = only the travelling edges, 1 = closed
// Straight moves (same row or column): the frame retracts its sides, stretches
// towards the next card (leading edge first) and closes again on arrival.
// Diagonal moves close on the old card and open on the new one instead.
static bool g_frameTravel = false;
static float g_frameTravelSign = 1.0f; // +1 right/down, -1 left/up
static bool g_frameTravelVertical = false;
static POINT g_hoverMousePt = {};     // hover selects only if the mouse moved
// Paint timing, logged when the selector closes.
struct FrameStats
{
    int frames = 0, slow = 0;
    double totalMs = 0.0, maxMs = 0.0;
    double presentMs = 0.0; // part of totalMs spent in Present
    double endDrawMs = 0.0; // GPU flush and copy back to the bitmap
};
static FrameStats g_frameStats;
static double g_staticSelectionStartTime = 0.0;
static bool g_staticSelectionAnimating = false;
static float g_staticScaleFrom[3] = { 1.0f, 1.0f, 1.0f };
static constexpr float kSelectedCardSizeBoost = 1.08f;
static constexpr float kStaticSelectedScale = 1.075f * kSelectedCardSizeBoost;
// Overhaulded center card: 7% smaller than the shared selected boost.
static constexpr float kCarouselSelectedScale = kSelectedCardSizeBoost * 0.93f;
static constexpr float kStaticSelectionDurationMs = 190.0f;

static int ScaleLayoutPx(float value)
{
    return static_cast<int>(roundf(value * g_uiScale.value));
}

static float DpiPx(float value)
{
    return value * g_uiScale.dpiScale;
}

struct GridMetrics
{
    int columns;
    int rows;
    float cardWidth;
    float cardHeight;
    float panelWidth;
    float panelHeight;
};
static GridMetrics ComputeGridMetrics();

static void UpdateUIScaleForWorkArea(const RECT& work, float dpiScale)
{
    dpiScale = std::max(0.5f, std::min(8.0f, dpiScale));
    g_uiScale.screenWidth = std::max(1, static_cast<int>(work.right - work.left));
    g_uiScale.screenHeight = std::max(1, static_cast<int>(work.bottom - work.top));
    g_uiScale.dpiScale = dpiScale;
    float dipWidth = static_cast<float>(g_uiScale.screenWidth) / dpiScale;
    float dipHeight = static_cast<float>(g_uiScale.screenHeight) / dpiScale;
    float scaleX = dipWidth / kReferenceScreenWidth;
    float scaleY = dipHeight / kReferenceScreenHeight;
    float fit = std::max(kMinimumUiScale, std::min(1.0f, std::min(scaleX, scaleY)));
    const float userScale = static_cast<float>(g_uiScalePercent) / 100.0f;
    // The Carousel is 1220 wide by design; draw it at 89% so it leaves some
    // screen around it. The Grid sizes itself from its cards.
    const float layoutScale = IsGridLayout() ? 1.0f : 0.89f;
    g_uiScale.value = fit * dpiScale * userScale * layoutScale;
    g_runtimeSelectorWidth = ScaleLayoutPx(static_cast<float>(kSelectorWidth));
    g_runtimeSelectorHeight = ScaleLayoutPx(
        static_cast<float>(kSelectorHeight));
    if (IsGridLayout())
    {
        const GridMetrics metrics = ComputeGridMetrics();
        g_runtimeSelectorWidth = ScaleLayoutPx(metrics.panelWidth);
        g_runtimeSelectorHeight = ScaleLayoutPx(metrics.panelHeight);
    }
}

static void GetSceneScale(float& scaleX, float& scaleY)
{
    scaleX = g_sceneScaleX;
    scaleY = g_sceneScaleY;
}

static D2D1::Matrix3x2F GetSceneTransform()
{
    float sx = 1.0f, sy = 1.0f;
    GetSceneScale(sx, sy);
    D2D1::Matrix3x2F transform = D2D1::Matrix3x2F::Scale(
        D2D1::SizeF(sx, sy),
        D2D1::Point2F(static_cast<float>(g_runtimeSelectorWidth) * 0.5f,
                      static_cast<float>(g_runtimeSelectorHeight) * 0.5f));
    transform.dx += static_cast<float>(g_selectionExpansionSceneOffset.x);
    transform.dy += static_cast<float>(g_selectionExpansionSceneOffset.y);
    return transform;
}

static RECT TransformSceneRect(const RECT& source)
{
    float sx = 1.0f, sy = 1.0f;
    GetSceneScale(sx, sy);
    float cx = static_cast<float>(g_runtimeSelectorWidth) * 0.5f;
    float cy = static_cast<float>(g_runtimeSelectorHeight) * 0.5f;
    RECT result = {};
    result.left = static_cast<int>(roundf(cx + (source.left - cx) * sx));
    result.right = static_cast<int>(roundf(cx + (source.right - cx) * sx));
    result.top = static_cast<int>(roundf(cy + (source.top - cy) * sy));
    result.bottom = static_cast<int>(roundf(cy + (source.bottom - cy) * sy));
    return result;
}

typedef HRESULT (WINAPI* DwmGetCompositionTimingInfoFn)(HWND, DWM_TIMING_INFO*);
typedef HRESULT (WINAPI* DwmRegisterThumbnailFn)(HWND, HWND, HTHUMBNAIL*);
typedef HRESULT (WINAPI* DwmUnregisterThumbnailFn)(HTHUMBNAIL);
typedef HRESULT (WINAPI* DwmQueryThumbnailSourceSizeFn)(HTHUMBNAIL, PSIZE);
typedef HRESULT (WINAPI* DwmUpdateThumbnailPropertiesFn)(
    HTHUMBNAIL, const DWM_THUMBNAIL_PROPERTIES*);
typedef HRESULT (WINAPI* DwmSetWindowAttributeFn)(HWND, DWORD,
                                                   const void*, DWORD);
typedef HRESULT (WINAPI* DwmGetWindowAttributeFn)(HWND, DWORD,
                                                   void*, DWORD);

static const DWORD kDwmWaExtendedFrameBounds = 9;
static const DWORD kDwmTransitionsForcedDisabled = 3;
static const DWORD kDwmWindowCornerPreference = 33;
static const DWORD kDwmBorderColor = 34;
static const DWORD kDwmColorNone = 0xFFFFFFFE;
static const DWORD kDwmCornerPreferenceDoNotRound = 1;
static const DWORD kDwmNcRenderingPolicy = 2;
static const DWORD kDwmNcRenderingPolicyUseWindowStyle = 0;
static const DWORD kDwmUseImmersiveDarkMode = 20;
static const DWORD kDwmWaSystemBackdropType = 38;
static const DWORD kDwmSbtNone = 1;

static const DWORD kDwmTnpRectDestination = 0x00000001;
static const DWORD kDwmTnpRectSource = 0x00000002;
static const DWORD kDwmTnpOpacity = 0x00000004;
static const DWORD kDwmTnpVisible = 0x00000008;

struct CardStyleConfig
{
    bool glowEnabled = true;
    int glowIntensity = 1;
    COLORREF borderColor = RGB(14, 17, 21);
    COLORREF selectedBorderColor = RGB(34, 39, 46);
    COLORREF cardBackground = RGB(5, 6, 7);
    COLORREF selectedCardBackground = RGB(10, 10, 11);
    int cornerRadius = 12;
    int selectedCornerRadius = 14;
};

static CardStyleConfig g_cardStyle;

static bool ReadWindowsAppsLightTheme()
{
    DWORD value = 0;
    DWORD size = sizeof(value);
    const LONG result = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return result == ERROR_SUCCESS && value != 0;
}

static void ApplyVisualStylePalette()
{
    if (g_lightThemeActive)
    {
        g_cardNormalColor = RGB(216, 220, 227);
        g_cardSelectedColor = RGB(231, 234, 240);
        g_textNormalColor = RGB(48, 51, 58);
        g_textSelectedColor = RGB(25, 28, 34);
        g_cardStyle.borderColor = RGB(190, 196, 205);
        g_cardStyle.selectedBorderColor = RGB(158, 167, 180);
        g_dwmBackgroundColor = RGB(92, 104, 120);
        g_dwmBackgroundOpacity = 0.16f;
    }
    else
    {
        g_cardNormalColor = g_cardConfiguredNormalColor;
        g_cardSelectedColor = g_cardConfiguredSelectedColor;
        g_textNormalColor = RGB(208, 210, 218);
        g_textSelectedColor = RGB(246, 247, 250);
        g_cardStyle.borderColor = RGB(14, 17, 21);
        g_cardStyle.selectedBorderColor = RGB(34, 39, 46);
        g_dwmBackgroundColor = g_dwmConfiguredBackgroundColor;
        g_dwmBackgroundOpacity = g_dwmConfiguredBackgroundOpacity;
    }

    g_counterTextColor = g_lightThemeActive
        ? RGB(82, 88, 98) : RGB(186, 188, 196);
    g_cardStyle.glowEnabled = true;
    g_cardStyle.glowIntensity = 1;
    g_cardStyle.cardBackground = g_cardNormalColor;
    g_cardStyle.selectedCardBackground = g_cardSelectedColor;
    g_cardStyle.cornerRadius = 12;
    g_cardStyle.selectedCornerRadius = 14;
}


// STATE

enum class SelectorState
{
    Idle,
    SelectorActive,
    Confirming,
    Canceling
};
enum class SelectorAnimationState
{
    None,
    Opening,
    SelectionChange,
    CardExit,
    SelectionExpansion,
    Open,
    Closing
};

enum class ModifierSession
{
    None,
    LeftAlt,
    RightAlt,
    ControlAlt
};

struct MediaAccent
{
    COLORREF color = RGB(0, 0, 0);
    float strength = 0.0f;
    bool valid = false;
};

struct AppGroup
{
    DWORD processId;
    std::wstring appName;
    std::wstring processPath;
    std::wstring windowTitle;
    std::vector<HWND> windows;
    HWND representativeWindow;
    ULONGLONG lastActivated;
    HICON icon;
    ID2D1Bitmap* iconBitmap;
    ID2D1LinearGradientBrush* surfaceBrushNormal;
    ID2D1LinearGradientBrush* surfaceBrushSelected;
    bool ownIcon;
    MediaAccent mediaAccent;
};

struct UserWindowInfo
{
    HWND hwnd;
    DWORD processId;
    DWORD threadId;
    FILETIME processCreationTime;
    std::wstring windowClass;
    std::wstring processPath;
    std::wstring appName;
    std::wstring windowTitle;
    ULONGLONG lastActivated;
};

// THREAD ARCHITECTURE

static HMODULE g_hModule = nullptr;


static const WCHAR kFrostedHostWindowClass[] = L"OverhauldedFrostedBackdropHost";
static bool g_frostedHostClassRegistered = false;

static LRESULT CALLBACK FrostedHostWndProc(HWND hwnd, UINT message,
                                            WPARAM wParam, LPARAM lParam)
{
    if (message == WM_NCHITTEST)
        return HTTRANSPARENT;
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static bool IsUiThreadCommand(const MSG& msg);
static void ReleaseUiThreadCommand(const MSG& msg);

// Visible panel inside the window (smaller than it while the Grid resizes).
static D2D1_RECT_F GetPanelRect();

class FrostedBackdropHost
{
public:
    bool Prepare(HWND selector, float blurAmount, bool blurVisible)
    {
        if (!selector || !IsWindow(selector) || !EnsureInit(selector))
            return false;

        blurAmount = std::max(0.0f, std::min(60.0f, blurAmount));
        if (blurVisible && std::fabs(blurAmount - builtBlur_) > 0.01f)
            RebuildBrush(blurAmount);
        try { visual_.IsVisible(blurVisible && builtBlur_ >= 0.0f); }
        catch (...) {}

        return IsReady();
    }

    bool IsReady() const
    {
        return !failed_ && host_ && compositor_ && target_ && visual_;
    }

    void SyncGeometry(HWND selector, int radius)
    {
        if (!IsReady() || !selector || !IsWindow(selector))
            return;

        RECT wr = {};
        if (!GetWindowRect(selector, &wr))
            return;

        const int width = std::max(1L, wr.right - wr.left);
        const int height = std::max(1L, wr.bottom - wr.top);
        radius = std::max(0, std::min(radius, std::min(width, height) / 2));
        const float pixelToDip = 1.0f / std::max(0.5f, g_uiScale.dpiScale);

        try
        {
            const D2D1_RECT_F panel = GetPanelRect();
            clip_.Left(panel.left * pixelToDip);
            clip_.Top(panel.top * pixelToDip);
            clip_.Right(panel.right * pixelToDip);
            clip_.Bottom(panel.bottom * pixelToDip);
            const winrt::Windows::Foundation::Numerics::float2 r{
                static_cast<float>(radius) * pixelToDip,
                static_cast<float>(radius) * pixelToDip};
            clip_.TopLeftRadius(r);
            clip_.TopRightRadius(r);
            clip_.BottomLeftRadius(r);
            clip_.BottomRightRadius(r);

            // Keep the backdrop visual in the same animated scene transform
            // as the Direct2D-rendered selector content.
            float scaleX = 1.0f;
            float scaleY = 1.0f;
            GetSceneScale(scaleX, scaleY);
            root_.CenterPoint({
                static_cast<float>(width) * pixelToDip * 0.5f,
                static_cast<float>(height) * pixelToDip * 0.5f,
                0.0f});
            root_.Scale({scaleX, scaleY, 1.0f});
            root_.Offset({
                static_cast<float>(g_selectionExpansionSceneOffset.x) * pixelToDip,
                static_cast<float>(g_selectionExpansionSceneOffset.y) * pixelToDip,
                0.0f});
            root_.Opacity(opacity_);
        }
        catch (...)
        {

            return;
        }

        const bool moved = memcmp(&wr, &lastRect_, sizeof(RECT)) != 0;
        if (moved || !shown_ || GetWindow(selector, GW_HWNDNEXT) != host_)
        {
            if (SetWindowPos(host_, selector, wr.left, wr.top, width, height,
                             SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW))
            {
                lastRect_ = wr;
                shown_ = true;
            }
        }
    }

    void SetOpacity(float opacity)
    {
        opacity_ = std::max(0.0f, std::min(1.0f, opacity));
        if (root_)
        {
            try { root_.Opacity(opacity_); }
            catch (...) {}
        }
    }

    HWND HostWindow() const { return host_; }

    // Shows the cards' swap chain on top of the blur, in the same tree.
    bool SetContent(IUnknown* swapChain)
    {
        if (!content_)
            return false;
        try
        {
            if (!swapChain)
            {
                content_.Brush(nullptr);
                return true;
            }
            auto interop = compositor_.as<
                ABI::Windows::UI::Composition::ICompositorInterop>();
            wuc::ICompositionSurface surface{nullptr};
            if (FAILED(interop->CreateCompositionSurfaceForSwapChain(
                    swapChain, reinterpret_cast<void**>(winrt::put_abi(surface)))))
                return false;
            auto brush = compositor_.CreateSurfaceBrush(surface);
            brush.Stretch(wuc::CompositionStretch::Fill);
            content_.Brush(brush);
            return true;
        }
        catch (...) { return false; }
    }

    // Hides the backdrop and the selector in the same window update.
    void HideWith(HWND selector)
    {
        const UINT flags = SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE |
                           SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
        HDWP batch = BeginDeferWindowPos(2);
        if (batch)
            batch = DeferWindowPos(batch, selector, nullptr, 0, 0, 0, 0, flags);
        if (batch && host_ && shown_)
            batch = DeferWindowPos(batch, host_, nullptr, 0, 0, 0, 0, flags);
        if (!batch || !EndDeferWindowPos(batch))
        {
            ShowWindow(selector, SW_HIDE);
            Hide();
        }
        shown_ = false;
    }

    void Hide()
    {
        if (host_ && shown_)
        {
            ShowWindow(host_, SW_HIDE);
            shown_ = false;
        }
    }

    void Shutdown()
    {
        shuttingDown_ = true;
        Teardown();
        shuttingDown_ = false;
        if (g_frostedHostClassRegistered)
        {
            UnregisterClassW(kFrostedHostWindowClass, g_hModule);
            g_frostedHostClassRegistered = false;
        }
    }

private:
    bool EnsureInit(HWND selector)
    {
        if (compositor_ && host_ && target_ && visual_)
            return true;

        if (!g_frostedHostClassRegistered)
        {
            WNDCLASSEXW wc = {};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = FrostedHostWndProc;
            wc.hInstance = g_hModule;
            wc.lpszClassName = kFrostedHostWindowClass;
            if (!RegisterClassExW(&wc))
            {
                Wh_Log(L"Frosted host RegisterClassExW failed: %lu", GetLastError());
                return false;
            }
            g_frostedHostClassRegistered = true;
        }

        RECT wr = {};
        GetWindowRect(selector, &wr);
        host_ = CreateWindowExW(
            WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT,
            kFrostedHostWindowClass, L"Overhaulded Frosted Glass", WS_POPUP,
            wr.left, wr.top, std::max(1L, wr.right - wr.left),
            std::max(1L, wr.bottom - wr.top), nullptr, nullptr, g_hModule, nullptr);
        if (!host_)
        {
            Wh_Log(L"Frosted host CreateWindowExW failed: %lu", GetLastError());
            return false;
        }
        SetLayeredWindowAttributes(host_, 0, 255, LWA_ALPHA);

        try
        {
            DispatcherQueueOptions options = {
                sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE};
            HRESULT hr = CreateDispatcherQueueController(
                options,
                reinterpret_cast<PDISPATCHERQUEUECONTROLLER*>(winrt::put_abi(controller_)));
            if (FAILED(hr))
            {
                auto existingQueue =
                    winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
                if (!existingQueue)
                {
                    Wh_Log(L"Frosted host has no DispatcherQueue (CreateDispatcherQueueController 0x%08X)",
                           static_cast<unsigned>(hr));
                    Teardown();
                    return false;
                }
            }

            compositor_ = wuc::Compositor();
            auto interop = compositor_.as<
                ABI::Windows::UI::Composition::ICompositorDesktopInterop>();
            hr = interop->CreateDesktopWindowTarget(
                host_, TRUE, reinterpret_cast<void**>(winrt::put_abi(target_)));
            if (FAILED(hr))
            {
                Wh_Log(L"Frosted host CreateDesktopWindowTarget failed: 0x%08X",
                       static_cast<unsigned>(hr));
                Teardown();
                return false;
            }

            visual_ = compositor_.CreateSpriteVisual();
            visual_.RelativeSizeAdjustment({1.0f, 1.0f});
            clip_ = compositor_.CreateRectangleClip();
            root_ = compositor_.CreateContainerVisual();
            root_.RelativeSizeAdjustment({1.0f, 1.0f});
            root_.Clip(clip_);
            content_ = compositor_.CreateSpriteVisual();
            content_.RelativeSizeAdjustment({1.0f, 1.0f});
            root_.Children().InsertAtBottom(visual_);
            root_.Children().InsertAtTop(content_);
            target_.Root(root_);
        }
        catch (const winrt::hresult_error& e)
        {
            Wh_Log(L"Frosted composition setup failed: 0x%08X",
                   static_cast<unsigned>(e.code()));
            Teardown();
            return false;
        }
        catch (...)
        {
            Wh_Log(L"Frosted composition setup failed with an unknown exception");
            Teardown();
            return false;
        }

        builtBlur_ = -1.0f;
        failed_ = false;
        return true;
    }

    void RebuildBrush(float blurAmount)
    {
        try
        {
            // A companion composition window is used so the backdrop samples live windows,
            // including video surfaces, rather than a cached screen image.
            auto backdrop = compositor_.CreateBackdropBrush();
            if (blurAmount < 0.5f)
            {
                visual_.Brush(backdrop);
            }
            else
            {
                wge::IGraphicsEffectSource source =
                    wuc::CompositionEffectSourceParameter(L"backdrop");
                auto blur = winrt::make_self<overhaulded_frosted::GaussianBlurEffect>();
                blur->Source = source;
                blur->BlurAmount = blurAmount;
                source = *blur;

                auto factory = compositor_.CreateEffectFactory(
                    source.as<wge::IGraphicsEffect>());
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"backdrop", backdrop);
                visual_.Brush(brush);
            }

            builtBlur_ = blurAmount;
            failed_ = false;
        }
        catch (const winrt::hresult_error& e)
        {
            Wh_Log(L"Frosted backdrop brush creation failed: 0x%08X",
                   static_cast<unsigned>(e.code()));
            builtBlur_ = -1.0f;
        }
        catch (...)
        {
            Wh_Log(L"Frosted backdrop brush creation failed with an unknown exception");
            builtBlur_ = -1.0f;
        }
    }

    void Teardown()
    {
        failed_ = true;
        Hide();
        try { if (visual_) visual_.Brush(nullptr); } catch (...) {}
        clip_ = nullptr;
        try { if (content_) content_.Brush(nullptr); } catch (...) {}
        content_ = nullptr;
        root_ = nullptr;
        visual_ = nullptr;
        try { if (target_) target_.Root(nullptr); } catch (...) {}
        target_ = nullptr;
        compositor_ = nullptr;

        // Thread commands (WM_UI_*) that arrive while waiting are kept in order
        // and handed back afterwards. Running them here would re-enter the code
        // that called into this host (CreateSelector -> Prepare -> EnsureInit).
        std::vector<MSG> deferred;
        if (controller_)
        {
            try
            {
                auto action = controller_.ShutdownQueueAsync();
                const ULONGLONG deadline = GetTickCount64() + 1500;
                bool quitSeen = false;
                while (!quitSeen &&
                       action.Status() == winrt::Windows::Foundation::AsyncStatus::Started &&
                       GetTickCount64() < deadline)
                {
                    MSG msg = {};
                    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                    {
                        if (msg.message == WM_QUIT)
                        {
                            // Hand WM_QUIT back to the UI thread's main loop.
                            PostQuitMessage(static_cast<int>(msg.wParam));
                            quitSeen = true;
                            break;
                        }
                        if (IsUiThreadCommand(msg))
                        {
                            deferred.push_back(msg);
                            continue;
                        }
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                    if (!quitSeen)
                        Sleep(5);
                }
            }
            catch (...) {}
            controller_ = nullptr;
        }

        // Re-queue the deferred commands for the main loop. While shutting
        // down nothing will run them, so release their payloads instead.
        for (const MSG& m : deferred)
        {
            const bool reposted = !shuttingDown_ &&
                PostThreadMessageW(GetCurrentThreadId(), m.message, m.wParam, m.lParam);
            if (!reposted)
                ReleaseUiThreadCommand(m);
        }

        if (host_)
        {
            DestroyWindow(host_);
            host_ = nullptr;
        }
        shown_ = false;
        lastRect_ = {};
        builtBlur_ = -1.0f;
        failed_ = false;
    }

    HWND host_ = nullptr;
    bool failed_ = false;
    bool shuttingDown_ = false;
    bool shown_ = false;
    float opacity_ = 1.0f;
    float builtBlur_ = -1.0f;
    RECT lastRect_ = {};
    winrt::Windows::System::DispatcherQueueController controller_{nullptr};
    wuc::Compositor compositor_{nullptr};
    wucd::DesktopWindowTarget target_{nullptr};
    wuc::SpriteVisual visual_{nullptr};
    wuc::ContainerVisual root_{nullptr};
    wuc::SpriteVisual content_{nullptr};
    wuc::RectangleClip clip_{nullptr};
};

// Holds thread-bound Composition objects, so it must never be destroyed by
// static destructors at process exit. It is created in
// InitializeUiThreadState and released in ShutdownPersistentSelector.
[[clang::no_destroy]] static std::optional<FrostedBackdropHost> g_frostedBackdrop;

static HANDLE g_inputThread = nullptr;
static HANDLE g_uiThread = nullptr;
static HANDLE g_inputReadyEvent = nullptr;
static HANDLE g_uiReadyEvent = nullptr;
static DWORD g_inputThreadId = 0;
static volatile DWORD g_uiThreadId = 0;
static volatile LONG g_inputInitOk = 0;
static volatile LONG g_uiInitOk = 0;
static volatile LONG g_shutdownRequested = 0;
// MMCSS scheduling boost for the UI thread while the selector is open, so
// the frame pump is not preempted mid-paint by a busy system (e.g. HD video
// decode on older hardware). Registered on the UI thread itself, released
// when the session closes; the previous priority is always restored.
static HANDLE g_mmcssHandle = nullptr;
static int g_mmcssPrevPriority = 0;
static bool g_mmcssActive = false;
typedef HANDLE(WINAPI* AvSetMmThreadCharacteristicsFn)(LPCWSTR, LPDWORD);
typedef BOOL(WINAPI* AvRevertMmThreadCharacteristicsFn)(HANDLE);
static AvSetMmThreadCharacteristicsFn g_pAvSetMmThreadCharacteristics = nullptr;
static AvRevertMmThreadCharacteristicsFn g_pAvRevertMmThreadCharacteristics = nullptr;
static bool g_mmcssResolved = false;

static HHOOK g_mouseHook = nullptr;
static HWND volatile g_inputControlWnd = nullptr;

static volatile LONG g_nextSessionId = 0;
static volatile LONG g_sessionActive = 0;
static volatile LONG g_uiSelectorOpen = 0;
static volatile LONG g_selectionTransitionActive = 0;
static volatile LONG64 g_lastMousePt = 0;
static volatile LONG g_mouseMovePending = 0;

static const UINT WM_UI_OPEN = WM_APP + 1;
static const UINT WM_UI_NAVIGATE = WM_APP + 4;
static const UINT WM_UI_CONFIRM = WM_APP + 5;
static const UINT WM_UI_CANCEL = WM_APP + 6;
static const UINT WM_UI_MOUSE_MOVE = WM_APP + 7;
static const UINT WM_UI_MOUSE_BUTTON = WM_APP + 8;
static const UINT WM_UI_MOUSE_WHEEL = WM_APP + 9;
static const UINT WM_UI_SETTINGS = WM_APP + 10;
static const UINT WM_IN_MOUSEHOOK = WM_APP + 20;
static const UINT WM_IN_ACTIVATE = WM_APP + 21;

static bool IsUiThreadCommand(const MSG& msg)
{
    return msg.hwnd == nullptr &&
           msg.message >= WM_UI_OPEN && msg.message <= WM_UI_SETTINGS;
}

// Frees the payload of a thread command that will not be handled.
static void ReleaseUiThreadCommand(const MSG& msg)
{
    if (msg.message == WM_UI_MOUSE_BUTTON)
        delete reinterpret_cast<POINT*>(msg.lParam);
}

static const LPARAM kUiOpenShift = 1;
static const LPARAM kUiOpenFromHotkey = 2;

static const WCHAR kInputControlClass[] = L"OverhauldedAltTabInput";
static const WCHAR kInputControlTitleIdle[] = L"Overhaulded Alt+Tab";
static const WCHAR kInputControlTitleReady[] = L"Overhaulded Alt+Tab (ready)";
static const WCHAR kHotkeyMessageName[] = L"OverhauldedAltTab_Hotkey";
static const WPARAM kHotkeyFlagBackwards = 1;
static const WPARAM kHotkeyFlagCtrl = 2;
static UINT g_hotkeyMessage = 0;
static void InitHotkeyMessage();
static const UINT_PTR kModifierReleasePollTimerId = 1;
static const UINT kModifierReleasePollMs = 30;
static const int kModifierReleaseTicks = 5;
static const UINT_PTR kActivationRetryTimerId = 2;
static const UINT kActivationRetryMs = 50;
static const int kMaxActivationRetries = 20;
static const ULONGLONG kActivationRestoreWaitMaxMs = 3000;
static const ULONGLONG kActivationRestoreTransitionHoldMs = 500;
static bool g_modifierReleasePolling = false;
static int g_modifierReleaseCount = 0;
static HWND g_inputActivationTarget = nullptr;
static int g_inputActivationRetryCount = 0;
static BOOL g_inputActivationLastSetForegroundResult = FALSE;
static bool g_inputActivationRestorePending = false;
static ULONGLONG g_inputActivationRestoreStartTick = 0;
static ULONGLONG g_inputActivationRestoredTick = 0;
static BOOL g_inputActivationLastRestoreRequestResult = FALSE;
static DWORD g_inputActivationLastRestoreError = ERROR_SUCCESS;
static HWND g_restoreTransitionTarget = nullptr;
static BOOL g_restoreTransitionPreviousValue = FALSE;
static bool g_restoreTransitionOverrideActive = false;

static bool g_classesRegistered = false;
static LONG g_uiSessionId = 0;
static bool g_uiTabDown = false;
static HWINEVENTHOOK g_winEventHook = nullptr;
static HWND g_foregroundRetryWindow = nullptr;
static UINT_PTR g_foregroundRetryTimer = 0;
static HMODULE g_shcoreApi = nullptr;
typedef HRESULT (WINAPI* GetDpiForMonitorFn)(HMONITOR, int, UINT*, UINT*);
static GetDpiForMonitorFn g_getDpiForMonitor = nullptr;

struct ThumbnailSlot
{
    HTHUMBNAIL thumbnail;
    HWND source;
    int sourceWidth = 0;
    int sourceHeight = 0;
    RECT lastDestination = {};
    RECT lastSource = {};
    BYTE lastOpacity = 0;
    BOOL lastVisible = FALSE;
    bool hasProperties = false;
};

static ThumbnailSlot g_thumbnailSlots[kMaxCarouselSlots] = {};
// Frame-budgeted thumbnail work: registering a DWM thumbnail or querying its
// source size is an IPC to DWM and must not happen for every slot inside a
// 120 fps frame. Registrations are spread over frames (a few per frame) and
// property updates already no-op when unchanged, so steady-state frames do
// no thumbnail IPC at all. All of this stays on the UI/window thread, which
// owns the selector HWND the thumbnails are registered against.
static int g_thumbnailRegisterBudget = 0;
static int g_thumbnailSlotCursor = 0;
// Last time DWM thumbnail properties were pushed; during a Carousel slide
// destinations change every frame, so pushes are throttled to the display
// refresh (see UpdateThumbnailSlots) instead of every 120 fps frame.
static double g_lastThumbnailPropsMs = 0.0;
static double g_cachedRefreshPeriodMs = 16.666;
static double g_refreshPeriodNextCheckMs = 0.0;
static HMODULE g_dwmApi = nullptr;
static DwmRegisterThumbnailFn g_dwmRegisterThumbnail = nullptr;
static DwmUnregisterThumbnailFn g_dwmUnregisterThumbnail = nullptr;
static DwmQueryThumbnailSourceSizeFn g_dwmQueryThumbnailSourceSize = nullptr;
static DwmUpdateThumbnailPropertiesFn g_dwmUpdateThumbnailProperties = nullptr;
static DwmSetWindowAttributeFn g_dwmSetWindowAttribute = nullptr;
static DwmGetWindowAttributeFn g_dwmGetWindowAttribute = nullptr;
static DwmGetCompositionTimingInfoFn g_dwmGetCompositionTimingInfo = nullptr;
static bool g_dwmTimingResolved = false;
static bool g_dwmGlassEnabled = false;

static float g_animOffset = 0.0f;
static float g_animStartOffset = 0.0f;
static double g_animStartTime = 0.0;
static bool g_animActive = false;

static int g_hoveredSlot = -1;
static bool g_hoveredCloseButton = false;
static bool g_mousePressActive = false;
static bool g_mouseDragging = false;
static int g_mousePressedSlot = -1;
static POINT g_mousePressScreenPoint = {};
static float g_mousePressAnimOffset = 0.0f;
static int g_mousePressSelected = 0;
static bool g_tabRepeatStarted = false;
static bool g_cleanupInProgress = false;
static bool g_selectorOpening = false;
static ULONGLONG g_lastSelectorActivity = 0;
static SelectorAnimationState g_selectorAnimation = SelectorAnimationState::None;
static double g_selectorAnimationStart = 0.0;
static HWND g_pendingActivationTarget = nullptr;
static HWND g_selectorOriginWindow = nullptr;
static bool g_selectorFocusTaken = false;
static bool g_cardExitActive = false;
static int g_cardExitSlot = -1;
static HWND g_cardExitTarget = nullptr;
static UserWindowInfo g_cardExitIdentity = {};
static bool g_cardExitShouldCloseTarget = false;
static float g_cardExitDirection = 1.0f;
static double g_cardExitStart = 0.0;
static float g_cardExitProgress = 0.0f;
// Grid card removal: fade in place, then the remaining cards slide smoothly
// to their new cells (the layout transition) and the panel resizes with them.
static bool g_cardExitGridFade = false;
static bool g_panelTransitionActive = false;
static double g_panelTransitionStart = 0.0;
static int g_panelTransitionFromW = 0;
static int g_panelTransitionFromH = 0;
// While resizing, the window keeps the larger of both sizes and the panel is
// animated inside it, centred: target size and its margin in that window.
static int g_panelTransitionToW = 0;
static int g_panelTransitionToH = 0;
static int g_panelInsetX = 0;
static int g_panelInsetY = 0;

// DIRECT2D AND DIRECTWRITE

typedef HRESULT (WINAPI* D2D1CreateFactoryFn)(
    D2D1_FACTORY_TYPE factoryType,
    REFIID riid,
    const D2D1_FACTORY_OPTIONS* pFactoryOptions,
    void** ppIFactory
);

typedef HRESULT (WINAPI* DWriteCreateFactoryFn)(
    DWRITE_FACTORY_TYPE factoryType,
    REFIID iid,
    IUnknown** factory
);

static const IID kIidD2D1Factory = {
    0x06152247, 0x6f50, 0x465a, { 0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07 }
};

static const IID kIidDWriteFactory = {
    0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 }
};

static HMODULE g_d2dApi = nullptr;
static HMODULE g_dwriteApi = nullptr;

static ID2D1Factory* g_d2dFactory = nullptr;
// DirectComposition presentation: D2D draws straight into a swap chain that
// DWM composites, with no copy back to system memory.
static HWND g_selector = nullptr;
static ID3D11Device* g_d3dDevice = nullptr;
static ID2D1Device* g_d2dDevice = nullptr;
static ID2D1DeviceContext* g_d2dContext = nullptr;
static IDXGISwapChain1* g_swapChain = nullptr;
static ID2D1Bitmap1* g_swapTarget = nullptr;
static HWND g_dcompHwnd = nullptr;
static int g_swapWidth = 0;
static int g_swapHeight = 0;
static HMODULE g_d3d11Api = nullptr;
static ID2D1RenderTarget* g_d2dRenderTarget = nullptr;
static ID2D1SolidColorBrush* g_d2dBrush = nullptr;
static ID2D1RadialGradientBrush* g_closeAccentBrush = nullptr;
static ID2D1PathGeometry* g_closeButtonGeometry = nullptr;
static ID2D1Layer* g_sceneLayer = nullptr;
static ID2D1Layer* g_cardExitLayer = nullptr;
static ID2D1Layer* g_closeLayer = nullptr;
// One shadow sprite per corner radius and scale (see GetShadowBitmap).
struct ShadowBitmap
{
    float pad = 0.0f, radius = 0.0f;
    ID2D1Bitmap* bitmap = nullptr;
};
static ShadowBitmap g_shadowBitmaps[8];
static int g_shadowBitmapNext = 0;
static ID2D1RoundedRectangleGeometry* g_cardMaskGeometry = nullptr;
static D2D1_ROUNDED_RECT g_cardMaskKey = {};
static RECT g_closeButtonGeometryRect = {};

static IDWriteFactory* g_dwriteFactory = nullptr;
static IDWriteTextFormat* g_dwriteSelectedFormat = nullptr;
static IDWriteTextFormat* g_dwriteNormalFormat = nullptr;
// Header formats rebuilt at the card's visual scale (index 0 = normal, 1 = selected).
static IDWriteTextFormat* g_dwriteScaledHeaderFormat[2] = { nullptr, nullptr };
static int g_dwriteScaledHeaderPx[2] = { 0, 0 };
static IDWriteTextFormat* g_dwriteCounterFormat = nullptr;
static IDWriteTextFormat* g_dwriteCloseFormat = nullptr;
static float g_dwriteFormatsScale = 0.0f;
static float g_gdiFontsScale = 0.0f;

static HFONT g_nameFont = nullptr;
static HFONT g_selectedNameFont = nullptr;
// GDI header fonts rebuilt at the card's visual scale (index 0 = normal, 1 = selected).
static HFONT g_scaledHeaderFont[2] = { nullptr, nullptr };
static int g_scaledHeaderFontPx[2] = { 0, 0 };
static HFONT g_secondaryFont = nullptr;

static std::vector<AppGroup> g_groups;


struct LayoutTransitionEntry
{
    HWND hwnd = nullptr;
    RECT from = {};
    double start = 0.0;
};
static std::vector<LayoutTransitionEntry> g_layoutTransitions;
static bool g_layoutTransitionActive = false;
static const float kLayoutTransitionDurationMs = 280.0f;
static std::vector<UserWindowInfo> g_userWindows;
struct PendingCloseWindow
{
    HWND hwnd;
    DWORD processId;
    DWORD threadId;
    FILETIME processCreationTime;
    std::wstring windowClass;
};
static std::vector<PendingCloseWindow> g_pendingCloseWindows;
static std::vector<std::pair<DWORD, size_t>> g_groupWindowCursors;
static int g_selected = 0;
static SelectorState g_state = SelectorState::Idle;


static const float kGridMargin = 24.0f;
static const float kGridCounterSpace = 22.0f;

// Single source of truth for the Grid: the cards and the window size use it.
static GridMetrics ComputeGridMetrics()
{
    GridMetrics m = {};
    const int count = std::max(1,
        std::min(static_cast<int>(g_groups.size()), kMaxGridCards));
    int columns = count;
    if (count >= 17)
        columns = 6;
    else if (count >= 9)
        columns = 5;
    else if (count >= 7)
        columns = 4;
    else if (count >= 5)
        columns = 3;
    m.columns = std::max(1, std::min(columns, count));
    m.rows = (count + m.columns - 1) / m.columns;

    const float scale = std::max(0.01f, g_uiScale.value);
    const float gap = static_cast<float>(g_gridGap);
    // Leave desktop visible around the panel, as the native switcher does.
    const float maxWidth = g_uiScale.screenWidth / scale * 0.85f;
    const float maxHeight = g_uiScale.screenHeight / scale * 0.70f;
    // Narrow the card to its 16:9 preview so no empty bands are left at the sides.
    // 10 = side padding, 8 = gap between header and preview.
    const float header = std::min(34.0f, g_gridCardHeight * 0.23f);
    const float previewHeight = g_gridCardHeight - header - 8.0f - 10.0f * 2.0f;
    const float baseWidth = std::min(static_cast<float>(g_gridCardWidth),
        previewHeight * 16.0f / 9.0f + 10.0f * 2.0f);
    const float cellWidth =
        (maxWidth - kGridMargin * 2.0f - gap * (m.columns - 1)) / m.columns;
    const float cellHeight =
        (maxHeight - kGridMargin * 2.0f - kGridCounterSpace - gap * (m.rows - 1)) / m.rows;
    // Shrink both sides together so the cards keep their proportions.
    const float fit = std::max(0.01f, std::min(1.0f, std::min(
        cellWidth / baseWidth, cellHeight / g_gridCardHeight)));
    m.cardWidth = baseWidth * fit;
    m.cardHeight = g_gridCardHeight * fit;
    m.panelWidth = m.columns * m.cardWidth + (m.columns - 1) * gap + kGridMargin * 2.0f;
    m.panelHeight = m.rows * m.cardHeight + (m.rows - 1) * gap + kGridMargin * 2.0f + kGridCounterSpace;
    return m;
}

static bool IsCompactAutomaticMode()
{
    return IsGridLayout() || (g_groups.size() >= 2 && g_groups.size() <= 3);
}

// Holding Tab repeats through the windows. Pace the repeat by the selection
// animation that is actually running, so each step finishes before the next
// one starts instead of interrupting it mid-flight.
static UINT TabRepeatIntervalMs()
{
    float duration = 0.0f;
    if (IsGridLayout())
        duration = AnimationDuration(280.0f); // selection frame travel
    else if (IsCompactAutomaticMode())
        duration = kStaticSelectionDurationMs; // compact card scale
    else
        duration = CardNavigationDuration(); // carousel slide
    // A small breath between steps; never slower than the old 125 ms floor
    // for fast settings, never faster than ~3 steps per second.
    const float interval = std::max(125.0f, std::min(320.0f, duration * 1.12f));
    return static_cast<UINT>(interval);
}

static int GetCarouselCenterSlot()
{
    if (IsGridLayout())
        return std::max(0, std::min(GetCarouselSlotCount() - 1, g_selected));
    return IsCompactAutomaticMode()
        ? (GetCarouselSlotCount() - 1) / 2
        : GetCarouselSlotCount() / 2;
}
static int GetCarouselSlotCount()
{
    const int count = static_cast<int>(g_groups.size());
    if (IsGridLayout())
        return std::min(count, kMaxGridCards);
    // Carousel always shows a 5-card window (centre, +-1, +-2) regardless
    // of how many windows exist. Showing 7 at once squeezed every preview
    // together (overlapping cards, touching thumbnails); windows beyond
    // the visible five simply slide in as the selection moves.
    return count >= 4 ? 5 : count;
}
static int GetSelectedSlot()
{
    return IsCompactAutomaticMode() ? g_selected : GetCarouselCenterSlot();
}
static bool IsSlotSelected(int slot)
{
    if (IsCompactAutomaticMode())
        return slot == g_selected;
    return fabsf(static_cast<float>(slot - GetCarouselCenterSlot()) + g_animOffset) < 0.5f;
}
static float GetSlotSelectionDistance(int slot)
{
    if (IsCompactAutomaticMode())
        return slot == g_selected ? 0.0f : 1.0f;
    return fabsf(static_cast<float>(slot - GetCarouselCenterSlot()) + g_animOffset);
}
static bool IsSingleCardMode()
{
    return g_groups.size() == 1;
}


static bool LoadDwmFunctions();
static void BeginUiThreadBoost();
static void EndUiThreadBoost();
static HICON GetApplicationIcon(HWND hwnd, const std::wstring& processPath, bool* outOwnIcon);
static void ReleaseGroupResources();
static void CancelSelection();
static void ConfirmSelection();
static void CleanupKeyboardState();
static void EmergencyCloseSelector();
static void StartSelectorClose(HWND target);
static void StartSelectionExpansion(HWND target);
static void UpdateSelectionExpansion();
static bool IsSelectionExpansionActive();
static void UpdateSelectorMotion();
static void UpdateCarouselAnimation(HWND hwnd);
static float GetCardExitProgress();
static float GetCardExitOpacity();
static float GetCardExitOffsetY();
static void DestroySelector();
static bool InitializePersistentSelector();
static void HideSelectorForSession();
static void ActivateWindow(HWND target);
static HWND FocusRestoreTarget();
static HWND GetNextGroupWindow(AppGroup& group);
static void StartSlide(int steps);
static void SelectNextSmooth(int steps = 1);
static void SelectPreviousSmooth(int steps = 1);
static void SelectNext();
static void SelectPrevious();
static void StopCarouselAnimation();
static void UpdateSelectorControls();
static void UpdateThumbnailSlots();
static bool QueryVBlank(double& vblankMs, double& periodMs);
static void RequestFrame();
static void InvalidateSelectorForFrame();
static void ArmFramePump();
static void DisarmFramePump();
static void RunFrame();
static void ReleaseD2DDeviceResources();
static void ApplyScenePresence(float presence);
struct CardSlotGeometry
{
    float left;
    float top;
    float right;
    float bottom;
    float cornerRadius;
    float headerHeight;
    float padding;
};

static CardSlotGeometry GetCanonicalSlotKeyframe(int slot)
{
    CardSlotGeometry g = {};

    if (slot <= -1)
    {
        g.left = -170.0f;
        g.top = 160.0f;
        g.right = -60.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 0)
    {
        // Partial card at the left edge.
        g.left = -80.0f;
        g.top = 160.0f;
        g.right = 45.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 1)
    {
        g.left = 50.0f;
        g.top = 160.0f;
        g.right = 150.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 2)
    {
        g.left = 165.0f;
        g.top = 125.0f;
        g.right = 400.0f;
        g.bottom = 315.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 28.0f;
        g.padding = 8.0f;
    }
    else if (slot == 3)
    {
        g.left = 410.0f;
        g.top = 55.0f;
        g.right = 810.0f;
        g.bottom = 355.0f;
        g.cornerRadius = 14.0f;
        g.headerHeight = 34.0f;
        g.padding = 10.0f;
    }
    else if (slot == 4)
    {
        g.left = 820.0f;
        g.top = 125.0f;
        g.right = 1055.0f;
        g.bottom = 315.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 28.0f;
        g.padding = 8.0f;
    }
    else if (slot == 5)
    {
        g.left = 1070.0f;
        g.top = 160.0f;
        g.right = 1170.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 6)
    {
        // Partial card at the right edge.
        g.left = 1175.0f;
        g.top = 160.0f;
        g.right = 1300.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else
    {
        g.left = 1335.0f;
        g.top = 160.0f;
        g.right = 1445.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    return g;
}

static CardSlotGeometry GetFiveCardSlotKeyframe(int slot)
{
    CardSlotGeometry g = {};
    if (slot <= -1)
    {
        g.left = -115.0f;
        g.top = 160.0f;
        g.right = -5.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 0)
    {
        g.left = 15.0f;
        g.top = 160.0f;
        g.right = 125.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else if (slot == 1)
    {
        g.left = 135.0f;
        g.top = 125.0f;
        g.right = 375.0f;
        g.bottom = 315.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 28.0f;
        g.padding = 8.0f;
    }
    else if (slot == 2)
    {
        g.left = 390.0f;
        g.top = 55.0f;
        g.right = 830.0f;
        g.bottom = 355.0f;
        g.cornerRadius = 14.0f;
        g.headerHeight = 34.0f;
        g.padding = 10.0f;
    }
    else if (slot == 3)
    {
        g.left = 845.0f;
        g.top = 125.0f;
        g.right = 1085.0f;
        g.bottom = 315.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 28.0f;
        g.padding = 8.0f;
    }
    else if (slot == 4)
    {
        g.left = 1095.0f;
        g.top = 160.0f;
        g.right = 1205.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 12.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    else
    {
        g.left = 1225.0f;
        g.top = 160.0f;
        g.right = 1335.0f;
        g.bottom = 280.0f;
        g.cornerRadius = 10.0f;
        g.headerHeight = 24.0f;
        g.padding = 6.0f;
    }
    return g;
}

static CardSlotGeometry GetSlotKeyframe(int slot)
{
    CardSlotGeometry g = {};
    const int carouselSlots = GetCarouselSlotCount();
    if (carouselSlots == 5)
    {
        g = GetFiveCardSlotKeyframe(slot);
    }
    else
    {
        const int relative = slot - GetCarouselCenterSlot();
        const int canonical = std::max(-3, std::min(3, relative)) + 3;
        g = GetCanonicalSlotKeyframe(canonical);
    }
    return g;
}

static void ApplyLayoutTransitionToGeometry(float virtualSlot, CardSlotGeometry& geometry);

static inline float LerpFloat(float a, float b, float t)
{
    return a + (b - a) * t;
}

static CardSlotGeometry GetInterpolatedSlotGeometry(float virtualSlot)
{
    if (IsGridLayout())
    {
        const int count = std::max(1, GetCarouselSlotCount());
        const int slot = std::max(0, std::min(count - 1,
            static_cast<int>(roundf(virtualSlot))));
        const float scale = std::max(0.01f, g_uiScale.value);
        const GridMetrics metrics = ComputeGridMetrics();
        const int columns = metrics.columns;
        const float gap = static_cast<float>(g_gridGap);
        const float cardWidth = metrics.cardWidth;
        const float cardHeight = metrics.cardHeight;
        const float startX = kGridMargin;
        const float startY = kGridMargin;
        const int column = slot % columns;
        const int row = slot / columns;
        const int rowStart = row * columns;
        const int rowCount = std::min(columns, count - rowStart);
        const float rowOffset = (columns - rowCount) * (cardWidth + gap) * 0.5f;
        CardSlotGeometry grid = {};
        grid.left = (startX + rowOffset + column * (cardWidth + gap)) * scale;
        grid.top = (startY + row * (cardHeight + gap)) * scale;
        grid.right = grid.left + cardWidth * scale;
        grid.bottom = grid.top + cardHeight * scale;
        grid.cornerRadius = 14.0f * scale;
        grid.headerHeight = std::min(34.0f, cardHeight * 0.23f) * scale;
        grid.padding = 10.0f * scale;
        grid.left += g_panelInsetX;
        grid.right += g_panelInsetX;
        grid.top += g_panelInsetY;
        grid.bottom += g_panelInsetY;
        ApplyLayoutTransitionToGeometry(virtualSlot, grid);
        return grid;
    }

    if (IsCompactAutomaticMode())
    {
        const int slot = std::max(0, std::min(
            static_cast<int>(g_groups.size()) - 1,
            static_cast<int>(roundf(virtualSlot))));
        const int count = static_cast<int>(g_groups.size());
        const float cardWidth = count == 2 ? 340.0f : 320.0f;
        const float cardHeight = count == 2 ? 240.0f : 225.0f;
        const float gap = count == 2 ? 36.0f : 28.0f;
        const float totalWidth = count * cardWidth + (count - 1) * gap;
        const float startX = (1220.0f - totalWidth) * 0.5f;
        const float left = startX + slot * (cardWidth + gap);
        CardSlotGeometry compact = {};
        compact.left = left;
        compact.top = count == 2 ? 85.0f : 95.0f;
        compact.right = left + cardWidth;
        compact.bottom = compact.top + cardHeight;
        compact.cornerRadius = 14.0f;
        compact.headerHeight = 32.0f;
        compact.padding = 10.0f;
        compact.left *= g_uiScale.value;
        compact.top *= g_uiScale.value;
        compact.right *= g_uiScale.value;
        compact.bottom *= g_uiScale.value;
        compact.cornerRadius *= g_uiScale.value;
        compact.headerHeight *= g_uiScale.value;
        compact.padding *= g_uiScale.value;
        if (g_carouselSpread != 1.0f)
        {
            const float spreadCenterX = static_cast<float>(g_runtimeSelectorWidth) * 0.5f;
            const float shift = ((compact.left + compact.right) * 0.5f - spreadCenterX) *
                                (g_carouselSpread - 1.0f);
            compact.left += shift;
            compact.right += shift;
        }
        ApplyLayoutTransitionToGeometry(virtualSlot, compact);
        return compact;
    }

    int k0 = static_cast<int>(floorf(virtualSlot));
    int k1 = k0 + 1;
    float f = virtualSlot - static_cast<float>(k0);

    CardSlotGeometry g0 = GetSlotKeyframe(k0);
    CardSlotGeometry g1 = GetSlotKeyframe(k1);

    CardSlotGeometry res = {};
    res.left = LerpFloat(g0.left, g1.left, f);
    res.top = LerpFloat(g0.top, g1.top, f);
    res.right = LerpFloat(g0.right, g1.right, f);
    res.bottom = LerpFloat(g0.bottom, g1.bottom, f);
    res.cornerRadius = LerpFloat(g0.cornerRadius, g1.cornerRadius, f);
    res.headerHeight = LerpFloat(g0.headerHeight, g1.headerHeight, f);
    res.padding = LerpFloat(g0.padding, g1.padding, f);
    res.left *= g_uiScale.value;
    res.top *= g_uiScale.value;
    res.right *= g_uiScale.value;
    res.bottom *= g_uiScale.value;
    res.cornerRadius *= g_uiScale.value;
    res.headerHeight *= g_uiScale.value;
    res.padding *= g_uiScale.value;

    if (g_carouselSpread != 1.0f)
    {
        const float spreadCenterX = static_cast<float>(g_runtimeSelectorWidth) * 0.5f;
        const float shift = ((res.left + res.right) * 0.5f - spreadCenterX) *
                            (g_carouselSpread - 1.0f);
        res.left += shift;
        res.right += shift;
    }

    ApplyLayoutTransitionToGeometry(virtualSlot, res);
    return res;
}

static RECT GetSlotCardRect(int slot);
static RECT GetSlotHeaderRect(int slot);
static RECT GetSlotPreviewRect(int slot);

static RECT GetCounterRect();
static RECT GetCloseButtonRect(int slot);
static RECT GetCloseHoverButtonRect(int slot);
static ID2D1PathGeometry* CreateCloseButtonGeometry(const RECT& rect);
static int GetSlotAtPoint(POINT ptClient);
static int ResolveGroupIndex(int slot);
static void UpdateHoveredSlot(POINT ptClient);
static void CloseWindowForSlot(int slot);
static ID2D1RadialGradientBrush* EnsureBackgroundSpotlightBrush()
{
    if (!g_d2dRenderTarget)
        return nullptr;

    if (g_backgroundSpotlightBrush &&
        g_backgroundSpotlightBrushColor == g_dwmBackgroundColor)
        return g_backgroundSpotlightBrush;

    if (g_backgroundSpotlightBrush)
    {
        g_backgroundSpotlightBrush->Release();
        g_backgroundSpotlightBrush = nullptr;
    }

    const float r = GetRValue(g_dwmBackgroundColor) / 255.0f;
    const float g = GetGValue(g_dwmBackgroundColor) / 255.0f;
    const float b = GetBValue(g_dwmBackgroundColor) / 255.0f;

    const float brightR = std::min(1.0f, r * 1.65f + 0.035f);
    const float brightG = std::min(1.0f, g * 1.65f + 0.035f);
    const float brightB = std::min(1.0f, b * 1.65f + 0.035f);

    D2D1_GRADIENT_STOP stops[3] = {};
    stops[0].position = 0.0f;
    stops[0].color = D2D1::ColorF(brightR, brightG, brightB, 0.34f);
    stops[1].position = 0.42f;
    stops[1].color = D2D1::ColorF(brightR, brightG, brightB, 0.13f);
    stops[2].position = 1.0f;
    stops[2].color = D2D1::ColorF(brightR, brightG, brightB, 0.0f);

    ID2D1GradientStopCollection* collection = nullptr;
    if (FAILED(g_d2dRenderTarget->CreateGradientStopCollection(
            stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &collection)) ||
        !collection)
        return nullptr;

    D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES props = {};
    props.center = D2D1::Point2F(0.0f, 0.0f);
    props.gradientOriginOffset = D2D1::Point2F(0.0f, 0.0f);
    props.radiusX = DpiPx(kSpotlightRadiusDip);
    props.radiusY = DpiPx(kSpotlightRadiusDip);

    HRESULT hr = g_d2dRenderTarget->CreateRadialGradientBrush(
        &props, nullptr, collection, &g_backgroundSpotlightBrush);
    collection->Release();
    if (FAILED(hr) || !g_backgroundSpotlightBrush)
        return nullptr;

    g_backgroundSpotlightBrushColor = g_dwmBackgroundColor;
    return g_backgroundSpotlightBrush;
}

static ID2D1RadialGradientBrush* EnsureCloseAccentBrush();
static ID2D1RadialGradientBrush* EnsureBackgroundSpotlightBrush();

static void PaintSelectorScene(HWND hwnd, HDC hdc);
static void UpdateSelectorSurfaceTransform();
static void ApplySelectorRoundedRegion(HWND hwnd);

static MediaAccent ExtractMediaAccentFromImage(HICON icon);
static D2D1_COLOR_F AddMediaAccent(const D2D1_COLOR_F& base,
                                   const MediaAccent& accent, float influence);
static void UiEndSession();
static void LeaveActiveState(SelectorState newState);


static ModifierSession g_sessionModifier = ModifierSession::None;
static LONG g_inputSessionId = 0;
static bool g_altLeftDown = false;
static bool g_altRightDown = false;
static bool g_ctrlLeftDown = false;
static bool g_ctrlRightDown = false;
static bool g_altGrActive = false;
static bool g_altMenuMaskPending = false;

// STATE UTILITIES

static bool PostUiCommand(UINT message, WPARAM wParam, LPARAM lParam)
{
    if (InterlockedCompareExchange(&g_shutdownRequested, 0, 0) != 0)
        return false;
    DWORD threadId = g_uiThreadId;
    if (!threadId)
        return false;
    return PostThreadMessageW(threadId, message, wParam, lParam) != FALSE;
}

static void PostInputControl(UINT message, WPARAM wParam)
{
    if (InterlockedCompareExchange(&g_shutdownRequested, 0, 0) != 0)
        return;
    HWND control = g_inputControlWnd;
    if (control)
        PostMessageW(control, message, wParam, 0);
}

static void UiSetInteractive(bool on)
{
    LONG next = on ? 1 : 0;
    LONG previous = InterlockedExchange(&g_uiSelectorOpen, next);
    if (previous != next)
        PostInputControl(WM_IN_MOUSEHOOK, static_cast<WPARAM>(next));
}

static void UiEndSession()
{
    UiSetInteractive(false);
    LONG id = g_uiSessionId;
    if (id != 0)
        InterlockedCompareExchange(&g_sessionActive, 0, id);
}

static void LeaveActiveState(SelectorState newState)
{
    g_state = newState;
    UiEndSession();
}

static bool IsSelectorActuallyActive()
{
    return g_state == SelectorState::SelectorActive &&
           g_selector != nullptr && IsWindow(g_selector) != FALSE;
}

static bool IsSelectorActive()
{
    return IsSelectorActuallyActive();
}

static void MarkSelectorActivity()
{
    g_lastSelectorActivity = GetTickCount64();
}

static bool IsAltGrPhysicallyDown();
static void InputResetKeyboardState()
{
    g_altLeftDown = (GetAsyncKeyState(VK_LMENU) & 0x8000) != 0;
    g_altRightDown = (GetAsyncKeyState(VK_RMENU) & 0x8000) != 0;
    g_ctrlLeftDown = (GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0;
    g_ctrlRightDown = (GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0;
    g_altGrActive = IsAltGrPhysicallyDown();
    g_altMenuMaskPending = false;
    g_sessionModifier = ModifierSession::None;
    g_inputSessionId = 0;
}

static bool IsAltGrPhysicallyDown()
{
    return g_altRightDown && (g_ctrlLeftDown || g_ctrlRightDown);
}

static void ClearSelectorKeyboardSession()
{
    g_sessionModifier = ModifierSession::None;
    g_inputSessionId = 0;
    g_altGrActive = IsAltGrPhysicallyDown();
}

static void CleanupKeyboardState()
{
    if (g_cleanupInProgress)
        return;

    g_cleanupInProgress = true;
    g_uiTabDown = false;
    g_tabRepeatStarted = false;
    g_lastSelectorActivity = 0;
    g_cleanupInProgress = false;
}

// WINDOW ENUMERATION AND FILTERS

static bool IsShellWindow(HWND hwnd)
{
    if (hwnd == GetShellWindow())
        return true;
    if (hwnd == FindWindowW(L"Progman", nullptr))
        return true;
    if (hwnd == FindWindowW(L"WorkerW", nullptr))
        return true;
    if (hwnd == FindWindowW(L"Shell_TrayWnd", nullptr))
        return true;
    if (hwnd == FindWindowW(L"Shell_SecondaryTrayWnd", nullptr))
        return true;
    return false;
}

static std::wstring BaseNameWithoutExtension(const std::wstring& path)
{
    size_t slash = path.find_last_of(L"\\/");
    std::wstring name = slash == std::wstring::npos ? path : path.substr(slash + 1);
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos)
        name.resize(dot);
    return name.empty() ? L"Application" : name;
}

static std::wstring GetNativeSystemPathForApi(const std::wstring& path)
{
#if defined(_WIN64)
    return path;
#else
    BOOL wow64 = FALSE;
    if (!IsWow64Process(GetCurrentProcess(), &wow64) || !wow64)
        return path;

    wchar_t windowsDirectory[MAX_PATH + 1] = {};
    const UINT length = GetWindowsDirectoryW(windowsDirectory, ARRAYSIZE(windowsDirectory));
    if (!length || length >= ARRAYSIZE(windowsDirectory))
        return path;

    std::wstring systemPrefix(windowsDirectory, length);
    if (!systemPrefix.empty() && systemPrefix.back() != L'\\')
        systemPrefix.push_back(L'\\');
    systemPrefix += L"System32\\";
    if (path.size() < systemPrefix.size() ||
        _wcsnicmp(path.c_str(), systemPrefix.c_str(), systemPrefix.size()) != 0)
        return path;

    std::wstring nativePrefix(windowsDirectory, length);
    if (!nativePrefix.empty() && nativePrefix.back() != L'\\')
        nativePrefix.push_back(L'\\');
    nativePrefix += L"Sysnative\\";
    return nativePrefix + path.substr(systemPrefix.size());
#endif
}

static std::wstring LowerAscii(std::wstring value)
{
    for (size_t i = 0; i < value.size(); ++i)
    {
        if (value[i] >= L'A' && value[i] <= L'Z')
            value[i] = static_cast<wchar_t>(value[i] + (L'a' - L'A'));
    }
    return value;
}

static bool ContainsInsensitive(const std::wstring& value, const wchar_t* fragment)
{
    return LowerAscii(value).find(LowerAscii(fragment)) != std::wstring::npos;
}

static std::wstring TrimDisplayName(const std::wstring& value)
{
    size_t first = 0;
    while (first < value.size() && (value[first] == L' ' || value[first] == L'\t' ||
                                    value[first] == L'\r' || value[first] == L'\n'))
        ++first;
    size_t last = value.size();
    while (last > first && (value[last - 1] == L' ' || value[last - 1] == L'\t' ||
                            value[last - 1] == L'\r' || value[last - 1] == L'\n'))
        --last;
    return value.substr(first, last - first);
}

static std::wstring GetFileDescription(const std::wstring& path)
{
    if (path.empty())
        return std::wstring();

    HMODULE version = LoadLibraryExW(L"version.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!version)
        return std::wstring();
    GetFileVersionInfoSizeWFn getSize = reinterpret_cast<GetFileVersionInfoSizeWFn>(
        GetProcAddress(version, "GetFileVersionInfoSizeW"));
    GetFileVersionInfoWFn getInfo = reinterpret_cast<GetFileVersionInfoWFn>(
        GetProcAddress(version, "GetFileVersionInfoW"));
    VerQueryValueWFn query = reinterpret_cast<VerQueryValueWFn>(
        GetProcAddress(version, "VerQueryValueW"));
    if (!getSize || !getInfo || !query)
    {
        FreeLibrary(version);
        return std::wstring();
    }

    const std::wstring apiPath = GetNativeSystemPathForApi(path);
    DWORD handle = 0;
    DWORD size = getSize(apiPath.c_str(), &handle);
    if (size == 0 || size > 1024 * 1024)
    {
        FreeLibrary(version);
        return std::wstring();
    }
    std::vector<BYTE> data(size);
    std::wstring description;
    if (getInfo(apiPath.c_str(), 0, size, data.data()))
    {
        struct Translation { WORD language; WORD codePage; };
        Translation* translations = nullptr;
        UINT translationBytes = 0;
        if (query(data.data(), L"\\VarFileInfo\\Translation",
                  reinterpret_cast<LPVOID*>(&translations), &translationBytes) &&
            translationBytes >= sizeof(Translation))
        {
            const UINT count = translationBytes / sizeof(Translation);
            for (UINT i = 0; i < count && description.empty(); ++i)
            {
                wchar_t subBlock[128] = {};
                wsprintfW(subBlock, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                          translations[i].language, translations[i].codePage);
                LPWSTR value = nullptr;
                UINT valueChars = 0;
                if (query(data.data(), subBlock, reinterpret_cast<LPVOID*>(&value), &valueChars) &&
                    value && valueChars > 0)
                    description.assign(value, valueChars > 0 && value[valueChars - 1] == L'\0' ? valueChars - 1 : valueChars);
            }
        }
        if (description.empty())
        {
            LPWSTR value = nullptr;
            UINT valueChars = 0;
            if (query(data.data(), L"\\StringFileInfo\\040904b0\\FileDescription",
                      reinterpret_cast<LPVOID*>(&value), &valueChars) &&
                value && valueChars > 0)
                description.assign(value, valueChars > 0 && value[valueChars - 1] == L'\0' ? valueChars - 1 : valueChars);
        }
    }
    FreeLibrary(version);
    return TrimDisplayName(description);
}

static std::wstring GetHumanApplicationName(const std::wstring& path)
{
    static constexpr size_t kMaxCachedApplicationNames = 256;
    static std::vector<std::pair<std::wstring, std::wstring>> nameCache;
    for (size_t i = 0; i < nameCache.size(); ++i)
    {
        if (nameCache[i].first == path)
            return nameCache[i].second;
    }

    std::wstring description = GetFileDescription(path);
    std::wstring result = description.empty() ? BaseNameWithoutExtension(path) : description;
    if (nameCache.size() >= kMaxCachedApplicationNames)
        nameCache.erase(nameCache.begin());
    nameCache.push_back(std::make_pair(path, result));
    return result;
}

static bool GetProcessDetails(DWORD processId, std::wstring* path, std::wstring* appName)
{
    if (path)
        path->clear();
    if (appName)
        appName->clear();

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process)
        return false;

    std::wstring fullPath(32768, L'\0');
    DWORD length = static_cast<DWORD>(fullPath.size());
    BOOL ok = QueryFullProcessImageNameW(process, 0, &fullPath[0], &length);
    CloseHandle(process);
    if (!ok || length == 0)
        return false;
    fullPath.resize(length);
    if (path)
        *path = fullPath;
    if (appName)
        *appName = GetHumanApplicationName(fullPath);
    return true;
}

enum class WindowClassification
{
    RealApplication,
    AuxiliaryWindow,
    SystemWindow,
    Unknown
};

static bool IsFullscreenApplicationWindow(HWND hwnd)
{
    RECT windowRect = {};
    if (!GetWindowRect(hwnd, &windowRect))
        return false;

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!monitor)
        return false;

    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfoW(monitor, &monitorInfo))
        return false;

    const LONG tolerance = 4;
    const RECT* candidates[] = { &monitorInfo.rcMonitor, &monitorInfo.rcWork };
    for (size_t i = 0; i < ARRAYSIZE(candidates); ++i)
    {
        const RECT& bounds = *candidates[i];
        if (windowRect.left <= bounds.left + tolerance &&
            windowRect.top <= bounds.top + tolerance &&
            windowRect.right >= bounds.right - tolerance &&
            windowRect.bottom >= bounds.bottom - tolerance)
            return true;
    }
    return false;
}

static WindowClassification ClassifyApplicationWindow(
    HWND hwnd, DWORD processId, const std::wstring& processPath,
    const std::wstring& appName, const std::wstring& windowClass,
    bool isCodeProcess)
{
    (void)processId;

    std::wstring name = LowerAscii(appName);
    std::wstring executableName = LowerAscii(BaseNameWithoutExtension(processPath));
    std::wstring cls = LowerAscii(windowClass);

    if (isCodeProcess)
    {
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        bool hasNormalFrame = (style & (WS_CAPTION | WS_THICKFRAME |
                                        WS_MINIMIZEBOX | WS_MAXIMIZEBOX |
                                        WS_SYSMENU)) != 0;
        bool hasApplicationStyle = (exStyle & WS_EX_APPWINDOW) != 0;

        if (!GetWindow(hwnd, GW_OWNER) && (hasNormalFrame || hasApplicationStyle))
            return WindowClassification::RealApplication;
    }

    if (name == L"textinputhost" || executableName == L"textinputhost" ||
        name == L"spotifyxboxgamebarweb" || executableName == L"spotifyxboxgamebarweb" ||
        name == L"searchhost" || executableName == L"searchhost" ||
        name == L"startmenuexperiencehost" || executableName == L"startmenuexperiencehost" ||
        name == L"shellexperiencehost" || executableName == L"shellexperiencehost" ||
        name == L"runtimebroker" || executableName == L"runtimebroker" ||
        name == L"lockapp" || executableName == L"lockapp" ||
        name == L"xboxgamebar" || executableName == L"xboxgamebar" ||
        name == L"gamebar" || executableName == L"gamebar")
        return WindowClassification::SystemWindow;

    if (cls == L"windows.ui.core.corewindow" ||
        cls == L"inputhost" || cls == L"textservicesframework")
        return WindowClassification::AuxiliaryWindow;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_NOACTIVATE) != 0)
        return WindowClassification::AuxiliaryWindow;

    bool hasApplicationStyle = (exStyle & WS_EX_APPWINDOW) != 0;
    bool hasNormalFrame = (style & (WS_CAPTION | WS_THICKFRAME |
                                    WS_MINIMIZEBOX | WS_MAXIMIZEBOX |
                                    WS_SYSMENU)) != 0;
    bool isPopup = (style & WS_POPUP) != 0;

    if (name == L"systeminfo" && !hasApplicationStyle && !hasNormalFrame)
        return WindowClassification::AuxiliaryWindow;
    if (!hasApplicationStyle && !hasNormalFrame &&
        IsFullscreenApplicationWindow(hwnd))
        return WindowClassification::RealApplication;
    if (!hasApplicationStyle && !hasNormalFrame && isPopup)
        return WindowClassification::AuxiliaryWindow;

    if (!GetWindow(hwnd, GW_OWNER) && (hasApplicationStyle || hasNormalFrame))
        return WindowClassification::RealApplication;

    return WindowClassification::Unknown;
}

static bool IsConsoleOrWindhawkViewerWindow(HWND hwnd, DWORD processId,
                                            const std::wstring& processPath,
                                            const std::wstring& appName,
                                            const std::wstring& windowClass)
{
    if (processId == GetCurrentProcessId())
        return false;

    std::wstring name = LowerAscii(appName);
    std::wstring executableName = LowerAscii(BaseNameWithoutExtension(processPath));
    std::wstring cls = LowerAscii(windowClass);

    if (cls == L"consolewindowclass" || cls == L"cascadia_hosting_window_class")
        return true;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool hasNormalFrame = (style & (WS_CAPTION | WS_THICKFRAME |
                                    WS_MINIMIZEBOX | WS_MAXIMIZEBOX |
                                    WS_SYSMENU)) != 0;
    bool hasApplicationStyle = (exStyle & WS_EX_APPWINDOW) != 0;
    if (!hasNormalFrame && !hasApplicationStyle)
        return false;

    if (name == L"cmd" || executableName == L"cmd" ||
        name == L"powershell" || executableName == L"powershell" ||
        name == L"pwsh" || executableName == L"pwsh" ||
        name == L"openconsole" || executableName == L"openconsole" ||
        name == L"windowsterminal" || executableName == L"windowsterminal" ||
        name == L"wt" || executableName == L"wt")
        return true;

    if ((name == L"windhawk" || executableName == L"windhawk") && cls == L"chrome_widgetwin_1")
        return true;

    return false;
}

static bool IsRealUserApplicationWindow(HWND hwnd, DWORD* processId,
                                        std::wstring* processPath,
                                        std::wstring* appName)
{
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd))
        return false;
    if (LoadDwmFunctions() && g_dwmGetWindowAttribute)
    {
        constexpr DWORD kDwmWaCloaked = 14;
        BOOL cloaked = FALSE;
        if (SUCCEEDED(g_dwmGetWindowAttribute(hwnd, kDwmWaCloaked,
                                               &cloaked, sizeof(cloaked))) &&
            cloaked)
            return false;
    }
    if (hwnd == g_selector || IsShellWindow(hwnd))
        return false;
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_NOACTIVATE) != 0)
        return false;

    const bool ownedOrToolWindow =
        GetWindow(hwnd, GW_OWNER) != nullptr ||
        (exStyle & WS_EX_TOOLWINDOW) != 0;

    wchar_t title[512] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title) - 1);
    if (title[0] == L'\0')
        return false;

    wchar_t windowClass[256] = {};
    GetClassNameW(hwnd, windowClass, ARRAYSIZE(windowClass) - 1);

    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hwnd, &pid) || pid == 0)
        return false;

    if (ownedOrToolWindow)
    {
        std::wstring allowPath;
        std::wstring allowName;
        GetProcessDetails(pid, &allowPath, &allowName);
        if (!IsConsoleOrWindhawkViewerWindow(hwnd, pid, allowPath, allowName, windowClass))
            return false;

        if (allowName.empty())
            allowName = title;
        if (processId)
            *processId = pid;
        if (processPath)
            *processPath = allowPath;
        if (appName)
            *appName = allowName;
        return true;
    }

    std::wstring path;
    std::wstring name;
    GetProcessDetails(pid, &path, &name);

    std::wstring lowerTitle = LowerAscii(title);
    std::wstring lowerClass = LowerAscii(windowClass);

    bool isCode = (LowerAscii(name) == L"code" ||
                   LowerAscii(name) == L"code - insiders" ||
                   LowerAscii(name) == L"vscodium" ||
                   ContainsInsensitive(path, L"code.exe") ||
                   ContainsInsensitive(path, L"vscodium.exe") ||
                   lowerTitle.find(L"visual studio code") != std::wstring::npos ||
                   lowerTitle.find(L"vscodium") != std::wstring::npos ||
                   (lowerClass == L"chrome_widgetwin_1" && lowerTitle.find(L"code") != std::wstring::npos));

    if (name.empty())
    {
        name = isCode ? L"Visual Studio Code" : title;
    }
    else if (isCode && name == L"Code")
    {
        name = L"Visual Studio Code";
    }

    WindowClassification classification = ClassifyApplicationWindow(
        hwnd, pid, path, name, windowClass, isCode);
    if (classification != WindowClassification::RealApplication)
        return false;

    std::wstring displayName = name;
    if (LowerAscii(BaseNameWithoutExtension(path)) == L"applicationframehost")
    {
        std::wstring titleName = TrimDisplayName(title);
        if (!titleName.empty())
            displayName = titleName;
    }

    if (processId)
        *processId = pid;
    if (processPath)
        *processPath = path;
    if (appName)
        *appName = displayName;
    return true;
}

static bool IsWindowPendingClose(HWND hwnd);
static void MarkWindowPendingClose(HWND hwnd);
static void UnmarkWindowPendingClose(HWND hwnd);

static bool CaptureWindowIdentity(HWND hwnd, DWORD* processId, DWORD* threadId,
                                  FILETIME* processCreationTime,
                                  std::wstring* windowClass)
{
    if (!hwnd || !IsWindow(hwnd))
        return false;

    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid || !pid)
        return false;

    wchar_t className[256] = {};
    int classLength = GetClassNameW(hwnd, className, ARRAYSIZE(className));
    if (classLength <= 0)
        return false;

    FILETIME creation = {};
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (process)
    {
        FILETIME exitTime = {}, kernelTime = {}, userTime = {};
        if (!GetProcessTimes(process, &creation, &exitTime, &kernelTime, &userTime))
            creation = {};
        CloseHandle(process);
    }

    if (processId) *processId = pid;
    if (threadId) *threadId = tid;
    if (processCreationTime) *processCreationTime = creation;
    if (windowClass) *windowClass = std::wstring(className, classLength);
    return true;
}

static bool SameProcessCreationTime(const FILETIME& a, const FILETIME& b)
{
    const bool aKnown = a.dwLowDateTime || a.dwHighDateTime;
    const bool bKnown = b.dwLowDateTime || b.dwHighDateTime;
    return !aKnown || !bKnown ||
           (a.dwLowDateTime == b.dwLowDateTime &&
            a.dwHighDateTime == b.dwHighDateTime);
}

static bool IsUserWindowIdentityCurrent(const UserWindowInfo& item)
{
    DWORD pid = 0, tid = 0;
    FILETIME creation = {};
    std::wstring windowClass;
    if (!CaptureWindowIdentity(item.hwnd, &pid, &tid, &creation, &windowClass))
        return false;

    return pid == item.processId && tid == item.threadId &&
           windowClass == item.windowClass &&
           SameProcessCreationTime(item.processCreationTime, creation);
}

static bool RegisterUserWindow(HWND hwnd, bool activity)
{
    if (!hwnd || IsWindowPendingClose(hwnd))
        return false;
    // Cheap rejection before CaptureWindowIdentity opens the process.
    if (!IsWindowVisible(hwnd))
        return false;

    DWORD processId = 0, threadId = 0;
    FILETIME processCreationTime = {};
    std::wstring windowClass;
    if (!CaptureWindowIdentity(hwnd, &processId, &threadId,
                               &processCreationTime, &windowClass))
        return false;

    std::wstring processPath;
    std::wstring appName;
    if (!IsRealUserApplicationWindow(hwnd, nullptr, &processPath, &appName))
        return false;

    constexpr int kMaxWindowTitleChars = 1024;
    const int reportedTitleLength = GetWindowTextLengthW(hwnd);
    const int titleLength = std::max(0, std::min(reportedTitleLength,
                                                  kMaxWindowTitleChars));
    std::wstring windowTitle(static_cast<size_t>(titleLength) + 1, L'\0');
    int copiedTitle = GetWindowTextW(hwnd, windowTitle.data(),
                                     static_cast<int>(windowTitle.size()));
    if (copiedTitle > 0)
        windowTitle.resize(static_cast<size_t>(copiedTitle));
    else
        windowTitle.clear();

    ULONGLONG now = GetTickCount64();
    for (size_t i = 0; i < g_userWindows.size(); ++i)
    {
        UserWindowInfo& item = g_userWindows[i];
        if (item.hwnd == hwnd)
        {
            const bool sameIdentity =
                item.processId == processId && item.threadId == threadId &&
                item.windowClass == windowClass &&
                SameProcessCreationTime(item.processCreationTime, processCreationTime);
            if (!sameIdentity)
            {
                item = {};
                item.hwnd = hwnd;
                item.processId = processId;
                item.threadId = threadId;
                item.processCreationTime = processCreationTime;
                item.windowClass = windowClass;
                item.processPath = processPath;
                item.appName = appName;
                item.windowTitle = windowTitle;
                item.lastActivated = activity ? now : 0;
                return true;
            }

            item.windowTitle = windowTitle;
            item.appName = appName;
            item.processPath = processPath;
            if (activity)
                item.lastActivated = now;
            return true;
        }
    }

    UserWindowInfo item = {};
    item.hwnd = hwnd;
    item.processId = processId;
    item.threadId = threadId;
    item.processCreationTime = processCreationTime;
    item.windowClass = windowClass;
    item.processPath = processPath;
    item.appName = appName;
    item.windowTitle = windowTitle;
    item.lastActivated = activity ? now : 0;
    g_userWindows.push_back(item);
    return true;
}

static bool IsWindowPendingClose(HWND hwnd)
{
    for (size_t i = 0; i < g_pendingCloseWindows.size();)
    {
        PendingCloseWindow& pending = g_pendingCloseWindows[i];
        if (pending.hwnd != hwnd)
        {
            ++i;
            continue;
        }

        UserWindowInfo identity = {};
        identity.hwnd = pending.hwnd;
        identity.processId = pending.processId;
        identity.threadId = pending.threadId;
        identity.processCreationTime = pending.processCreationTime;
        identity.windowClass = pending.windowClass;
        if (IsUserWindowIdentityCurrent(identity))
            return true;

        g_pendingCloseWindows.erase(g_pendingCloseWindows.begin() + i);
    }
    return false;
}

static void MarkWindowPendingClose(const UserWindowInfo& identity)
{
    if (!identity.hwnd || IsWindowPendingClose(identity.hwnd) ||
        !IsUserWindowIdentityCurrent(identity))
        return;

    PendingCloseWindow pending = {};
    pending.hwnd = identity.hwnd;
    pending.processId = identity.processId;
    pending.threadId = identity.threadId;
    pending.processCreationTime = identity.processCreationTime;
    pending.windowClass = identity.windowClass;
    g_pendingCloseWindows.push_back(std::move(pending));
}

static void UnmarkWindowPendingClose(HWND hwnd)
{
    std::erase_if(g_pendingCloseWindows,
                  [hwnd](const PendingCloseWindow& item) { return item.hwnd == hwnd; });
}

static void PrunePendingCloseWindows()
{
    for (size_t i = 0; i < g_pendingCloseWindows.size();)
    {
        UserWindowInfo identity = {};
        identity.hwnd = g_pendingCloseWindows[i].hwnd;
        identity.processId = g_pendingCloseWindows[i].processId;
        identity.threadId = g_pendingCloseWindows[i].threadId;
        identity.processCreationTime = g_pendingCloseWindows[i].processCreationTime;
        identity.windowClass = g_pendingCloseWindows[i].windowClass;
        if (!IsUserWindowIdentityCurrent(identity))
        {
            g_pendingCloseWindows.erase(g_pendingCloseWindows.begin() + i);
            continue;
        }
        ++i;
    }
}

static void PruneUserWindowRegistry()
{
    PrunePendingCloseWindows();
    for (size_t i = 0; i < g_userWindows.size();)
    {
        HWND hwnd = g_userWindows[i].hwnd;
        if (!hwnd || hwnd == g_selector ||
            !IsUserWindowIdentityCurrent(g_userWindows[i]) ||
            IsWindowPendingClose(hwnd))
        {
            g_userWindows.erase(g_userWindows.begin() + i);
            continue;
        }
        ++i;
    }
}

static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM)
{
    RegisterUserWindow(hwnd, false);
    return TRUE;
}

static void CALLBACK ForegroundRetryProc(HWND, UINT, UINT_PTR id, DWORD)
{
    KillTimer(nullptr, id);
    g_foregroundRetryTimer = 0;
    HWND target = g_foregroundRetryWindow;
    g_foregroundRetryWindow = nullptr;
    if (target && IsWindow(target) && GetForegroundWindow() == target)
        RegisterUserWindow(target, true);
}

static void CALLBACK ForegroundWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                            LONG idObject, LONG, DWORD, DWORD)
{
    if (event != EVENT_SYSTEM_FOREGROUND || !hwnd || idObject != OBJID_WINDOW)
        return;
    if (InterlockedCompareExchange(&g_shutdownRequested, 0, 0) != 0)
        return;

    UnmarkWindowPendingClose(hwnd);
    if (RegisterUserWindow(hwnd, true))
        return;

    g_foregroundRetryWindow = hwnd;
    if (!g_foregroundRetryTimer)
        g_foregroundRetryTimer = SetTimer(nullptr, 0, 250, ForegroundRetryProc);
}

static HMONITOR g_filterMonitor = nullptr;

static HMONITOR GetWindowMonitorForFilter(HWND hwnd)
{
    if (!hwnd || !IsWindow(hwnd))
        return nullptr;
    if (IsIconic(hwnd))
    {
        WINDOWPLACEMENT placement = {};
        placement.length = sizeof(placement);
        if (GetWindowPlacement(hwnd, &placement))
            return MonitorFromRect(&placement.rcNormalPosition,
                                   MONITOR_DEFAULTTONEAREST);
    }
    return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
}

static HMONITOR ResolveFilterMonitor(HWND originWindow)
{
    switch (g_monitorFilterMode)
    {
    case MonitorFilterMode::Cursor:
    {
        POINT cursor = {};
        if (GetCursorPos(&cursor))
            return MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
        break;
    }
    case MonitorFilterMode::Foreground:
        if (originWindow && IsWindow(originWindow))
            return MonitorFromWindow(originWindow, MONITOR_DEFAULTTONEAREST);
        break;
    default:
        break;
    }
    return nullptr;
}

// Single predicate for "should this window appear in the switcher", used by
// both RefreshWindowList and PollSelectorWindowList so the two never disagree
// about windows that the monitor filter hides.
static bool ShouldListWindow(HWND hwnd)
{
    return IsRealUserApplicationWindow(hwnd, nullptr, nullptr, nullptr) &&
           (!g_filterMonitor ||
            GetWindowMonitorForFilter(hwnd) == g_filterMonitor);
}

#ifndef CHILDID_SELF
#define CHILDID_SELF 0
#endif

// Event-driven window list tracking (installed only while the switcher is
// open). The callback marks the list dirty; PollSelectorWindowList rescans
// only when the flag is set.
static HWINEVENTHOOK g_windowListEventHook = nullptr;
static HWINEVENTHOOK g_windowListCloakHook = nullptr;
static volatile LONG g_windowListDirty = 1;

static void CALLBACK WindowListWinEventProc(HWINEVENTHOOK, DWORD, HWND hwnd,
                                            LONG idObject, LONG idChild,
                                            DWORD, DWORD)
{
    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
        return;
    InterlockedExchange(&g_windowListDirty, 1);
}

static void InstallWindowListEventHooks()
{
    if (g_windowListEventHook)
        return;
    // EVENT_OBJECT_DESTROY..EVENT_OBJECT_HIDE also covers EVENT_OBJECT_SHOW.
    // The range is contiguous, so one hook is enough for show/hide/destroy;
    // cloak changes need a second hook.
    g_windowListEventHook = SetWinEventHook(
        EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr,
        WindowListWinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_windowListEventHook)
    {
        Wh_Log(L"SetWinEventHook (window list) failed: %lu", GetLastError());
        return;
    }
    g_windowListCloakHook = SetWinEventHook(
        EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
        WindowListWinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_windowListCloakHook)
        Wh_Log(L"SetWinEventHook (cloak) failed: %lu", GetLastError());
}

static void RemoveWindowListEventHooks()
{
    if (g_windowListEventHook)
    {
        UnhookWinEvent(g_windowListEventHook);
        g_windowListEventHook = nullptr;
    }
    if (g_windowListCloakHook)
    {
        UnhookWinEvent(g_windowListCloakHook);
        g_windowListCloakHook = nullptr;
    }
}

static void RefreshWindowList(bool fallbackToAllIfEmpty = false)
{
    ReleaseGroupResources();
    PruneUserWindowRegistry();
    RegisterUserWindow(GetForegroundWindow(), true);
    EnumWindows(EnumWindowsProc, 0);

    g_groups.clear();
    HWND foreground = GetForegroundWindow();

    if (g_filterMonitor && fallbackToAllIfEmpty)
    {
        bool anyOnMonitor = false;
        for (size_t i = 0; i < g_userWindows.size() && !anyOnMonitor; ++i)
        {
            anyOnMonitor = ShouldListWindow(g_userWindows[i].hwnd);
        }
        if (!anyOnMonitor)
            g_filterMonitor = nullptr;
    }

    for (size_t i = 0; i < g_userWindows.size(); ++i)
    {
        UserWindowInfo& item = g_userWindows[i];
        if (!ShouldListWindow(item.hwnd))
            continue;

        bool duplicate = false;
        for (size_t j = 0; j < g_groups.size(); ++j)
        {
            if (g_groups[j].representativeWindow == item.hwnd)
            {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
            continue;

        AppGroup group = {};
        group.processId = item.processId;
        group.processPath = item.processPath;
        group.appName = item.appName;
        group.windowTitle = item.windowTitle;
        group.representativeWindow = item.hwnd;
        group.lastActivated = item.lastActivated;
        group.icon = GetApplicationIcon(item.hwnd, item.processPath, &group.ownIcon);
        group.iconBitmap = nullptr;
        group.windows.push_back(item.hwnd);
        g_groups.push_back(group);
    }

    size_t sortBegin = 0;
    for (size_t i = 0; i < g_groups.size(); ++i)
    {
        if (g_groups[i].representativeWindow == foreground)
        {
            if (i != 0)
            {
                AppGroup first = g_groups[0];
                g_groups[0] = g_groups[i];
                g_groups[i] = first;
            }
            sortBegin = 1;
            break;
        }
    }

    if (g_groups.size() > sortBegin + 1)
    {
        std::stable_sort(g_groups.begin() + sortBegin, g_groups.end(),
                         [](const AppGroup& a, const AppGroup& b)
                         {
                             return a.lastActivated > b.lastActivated;
                         });
    }

    g_selected = 0;
    for (size_t i = 0; i < g_groups.size(); ++i)
        g_groups[i].mediaAccent = ExtractMediaAccentFromImage(g_groups[i].icon);
}

static const std::wstring& MakeSlotText(const AppGroup& group)
{
    return group.windowTitle.empty() ? group.appName : group.windowTitle;
}

static const std::wstring& MakeSlotDisplayText(const AppGroup& group)
{
    return MakeSlotText(group);
}

static const std::wstring& MakeCounterText()
{
    static std::wstring cached = L"0 / 0";
    static int cachedSelected = -1;
    static int cachedCount = -1;
    const int count = static_cast<int>(g_groups.size());
    if (cachedSelected != g_selected || cachedCount != count)
    {
        cachedSelected = g_selected;
        cachedCount = count;
        if (count <= 0)
            cached = L"0 / 0";
        else
        {
            wchar_t buffer[64] = {};
            wsprintfW(buffer, L"%d / %d", g_selected + 1, count);
            cached = buffer;
        }
    }
    return cached;
}

// PER-MONITOR DPI

static float GetMonitorDpiScale(HMONITOR monitor)
{
    if (!g_shcoreApi)
        g_shcoreApi = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_shcoreApi && !g_getDpiForMonitor)
        g_getDpiForMonitor = reinterpret_cast<GetDpiForMonitorFn>(
            GetProcAddress(g_shcoreApi, "GetDpiForMonitor"));

    UINT dpiX = 96, dpiY = 96;
    const int kMdtEffectiveDpi = 0;
    if (monitor && g_getDpiForMonitor &&
        SUCCEEDED(g_getDpiForMonitor(monitor, kMdtEffectiveDpi, &dpiX, &dpiY)) &&
        dpiX > 0)
        return static_cast<float>(dpiX) / 96.0f;
    return 1.0f;
}

static void UpdateSelectorLayoutForMonitor()
{
    HMONITOR monitor = g_filterMonitor;
    if (!monitor && g_selector && IsWindow(g_selector))
        monitor = MonitorFromWindow(g_selector, MONITOR_DEFAULTTONEAREST);
    if (!monitor && g_selectorOriginWindow && IsWindow(g_selectorOriginWindow))
        monitor = MonitorFromWindow(g_selectorOriginWindow, MONITOR_DEFAULTTONEAREST);
    if (!monitor)
        return;

    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfoW(monitor, &monitorInfo))
        return;

    UpdateUIScaleForWorkArea(monitorInfo.rcWork, GetMonitorDpiScale(monitor));
    if (g_selector && IsWindow(g_selector))
    {
        const RECT& work = monitorInfo.rcWork;
        g_panelInsetX = 0;
        g_panelInsetY = 0;
        if (g_panelTransitionActive && g_panelTransitionFromW > 0 &&
            g_panelTransitionFromH > 0)
        {
            g_panelTransitionToW = g_runtimeSelectorWidth;
            g_panelTransitionToH = g_runtimeSelectorHeight;
            g_runtimeSelectorWidth =
                std::max(g_runtimeSelectorWidth, g_panelTransitionFromW);
            g_runtimeSelectorHeight =
                std::max(g_runtimeSelectorHeight, g_panelTransitionFromH);
            g_panelInsetX = (g_runtimeSelectorWidth - g_panelTransitionToW) / 2;
            g_panelInsetY = (g_runtimeSelectorHeight - g_panelTransitionToH) / 2;
        }
        const int panelW = g_runtimeSelectorWidth;
        const int panelH = g_runtimeSelectorHeight;
        const int x = work.left + ((work.right - work.left) - panelW) / 2;
        const int y = work.top + ((work.bottom - work.top) - panelH) / 2;
        SetWindowPos(g_selector, HWND_TOPMOST, x, y, panelW, panelH,
                     SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOSENDCHANGING);
    }
}

static D2D1_RECT_F GetPanelRect()
{
    const float canvasW = static_cast<float>(g_runtimeSelectorWidth);
    const float canvasH = static_cast<float>(g_runtimeSelectorHeight);
    float width = canvasW - g_panelInsetX * 2.0f;
    float height = canvasH - g_panelInsetY * 2.0f;
    if (g_panelTransitionActive && g_panelTransitionFromW > 0 &&
        g_panelTransitionFromH > 0)
    {
        // Same curve and duration as the cards, so they move as one.
        const float progress = EaseOutCubic(ElapsedFraction(
            g_panelTransitionStart, AnimationDuration(kLayoutTransitionDurationMs)));
        width = LerpFloat(static_cast<float>(g_panelTransitionFromW),
                          static_cast<float>(g_panelTransitionToW), progress);
        height = LerpFloat(static_cast<float>(g_panelTransitionFromH),
                           static_cast<float>(g_panelTransitionToH), progress);
    }
    const float left = (canvasW - width) * 0.5f;
    const float top = (canvasH - height) * 0.5f;
    return D2D1::RectF(left, top, left + width, top + height);
}

// Call before the window list is relaid out; the old size is the start.
static void BeginPanelTransition(int fromW, int fromH)
{
    if (!IsGridLayout() || fromW <= 0 || fromH <= 0 || g_groups.empty())
        return;
    g_panelTransitionFromW = fromW;
    g_panelTransitionFromH = fromH;
    g_panelTransitionStart = FrameClockNow();
    g_panelTransitionActive = true;
}

static void UpdateUIScaleForMonitor(HMONITOR monitor)
{
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (monitor && GetMonitorInfoW(monitor, &info))
        UpdateUIScaleForWorkArea(info.rcWork, GetMonitorDpiScale(monitor));
}

static void SetThreadPerMonitorAwareV2()
{
    typedef HANDLE (WINAPI* SetThreadDpiAwarenessContextFn)(HANDLE);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32)
        return;
    SetThreadDpiAwarenessContextFn pSetThreadDpiAwarenessContext =
        reinterpret_cast<SetThreadDpiAwarenessContextFn>(
            GetProcAddress(user32, "SetThreadDpiAwarenessContext"));
    if (!pSetThreadDpiAwarenessContext)
        return;
#ifdef DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
    HANDLE context = reinterpret_cast<HANDLE>(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
#else
    HANDLE context = reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4));
#endif
    pSetThreadDpiAwarenessContext(context);
}

// DWM AND BACKGROUND EFFECTS

static void UnloadDwmFunctions();

static bool LoadDwmFunctions()
{
    if (g_dwmRegisterThumbnail && g_dwmUnregisterThumbnail &&
        g_dwmUpdateThumbnailProperties && g_dwmGetWindowAttribute)
        return true;

    if (g_dwmApi)
        UnloadDwmFunctions();
    g_dwmRegisterThumbnail = nullptr;
    g_dwmUnregisterThumbnail = nullptr;
    g_dwmQueryThumbnailSourceSize = nullptr;
    g_dwmUpdateThumbnailProperties = nullptr;
    g_dwmSetWindowAttribute = nullptr;
    g_dwmGetWindowAttribute = nullptr;
    g_dwmApi = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_dwmApi)
        return false;

    g_dwmRegisterThumbnail = reinterpret_cast<DwmRegisterThumbnailFn>(
        GetProcAddress(g_dwmApi, "DwmRegisterThumbnail"));
    g_dwmUnregisterThumbnail = reinterpret_cast<DwmUnregisterThumbnailFn>(
        GetProcAddress(g_dwmApi, "DwmUnregisterThumbnail"));
    g_dwmQueryThumbnailSourceSize = reinterpret_cast<DwmQueryThumbnailSourceSizeFn>(
        GetProcAddress(g_dwmApi, "DwmQueryThumbnailSourceSize"));
    g_dwmUpdateThumbnailProperties = reinterpret_cast<DwmUpdateThumbnailPropertiesFn>(
        GetProcAddress(g_dwmApi, "DwmUpdateThumbnailProperties"));
    g_dwmSetWindowAttribute = reinterpret_cast<DwmSetWindowAttributeFn>(
        GetProcAddress(g_dwmApi, "DwmSetWindowAttribute"));
    g_dwmGetWindowAttribute = reinterpret_cast<DwmGetWindowAttributeFn>(
        GetProcAddress(g_dwmApi, "DwmGetWindowAttribute"));

    if (!g_dwmRegisterThumbnail || !g_dwmUnregisterThumbnail ||
        !g_dwmUpdateThumbnailProperties || !g_dwmGetWindowAttribute)
    {
        UnloadDwmFunctions();
        return false;
    }
    return true;
}

static void UnloadDwmFunctions()
{
    g_dwmRegisterThumbnail = nullptr;
    g_dwmUnregisterThumbnail = nullptr;
    g_dwmQueryThumbnailSourceSize = nullptr;
    g_dwmUpdateThumbnailProperties = nullptr;
    g_dwmSetWindowAttribute = nullptr;
    g_dwmGetWindowAttribute = nullptr;
    g_dwmGetCompositionTimingInfo = nullptr;
    g_dwmTimingResolved = false;
    g_dwmGlassEnabled = false;
    if (g_dwmApi)
    {
        FreeLibrary(g_dwmApi);
        g_dwmApi = nullptr;
    }
}

static void RemoveNativeSelectorFrame(HWND hwnd)
{
    if (!hwnd)
        return;
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    style &= ~(static_cast<LONG_PTR>(WS_CAPTION | WS_THICKFRAME | WS_BORDER |
                                     WS_DLGFRAME | WS_SYSMENU | WS_MINIMIZEBOX |
                                     WS_MAXIMIZEBOX));
    style |= WS_POPUP;
    SetWindowLongPtrW(hwnd, GWL_STYLE, style);

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    exStyle &= ~(static_cast<LONG_PTR>(WS_EX_WINDOWEDGE | WS_EX_DLGMODALFRAME |
                                       WS_EX_CLIENTEDGE | WS_EX_STATICEDGE |
                                       WS_EX_APPWINDOW));
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                 SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

static void ApplySelectorVisuals(HWND hwnd)
{
    if (!hwnd)
        return;

    g_dwmGlassEnabled = false;
    if (!LoadDwmFunctions() || !g_dwmSetWindowAttribute)
        return;

    // Transparency comes from the composition surface; no glass frame needed.
    MARGINS margins = { 0, 0, 0, 0 };
    typedef HRESULT (WINAPI* DwmExtendFrameIntoClientAreaFn)(HWND, const MARGINS*);
    DwmExtendFrameIntoClientAreaFn pDwmExtendFrameIntoClientArea =
        reinterpret_cast<DwmExtendFrameIntoClientAreaFn>(
            GetProcAddress(g_dwmApi, "DwmExtendFrameIntoClientArea"));
    if (pDwmExtendFrameIntoClientArea)
    {
        HRESULT frameResult = pDwmExtendFrameIntoClientArea(hwnd, &margins);
        g_dwmGlassEnabled = SUCCEEDED(frameResult);
    }

    // A DWM show/hide fade on only one of the two layers would desync them.
    BOOL noTransitions = TRUE;
    g_dwmSetWindowAttribute(hwnd, kDwmTransitionsForcedDisabled,
                            &noTransitions, sizeof(noTransitions));
    if (g_frostedBackdrop && g_frostedBackdrop->HostWindow())
        g_dwmSetWindowAttribute(g_frostedBackdrop->HostWindow(),
                                kDwmTransitionsForcedDisabled,
                                &noTransitions, sizeof(noTransitions));

    DWORD backdrop = kDwmSbtNone;
    g_dwmSetWindowAttribute(hwnd, kDwmWaSystemBackdropType,
                            &backdrop, sizeof(backdrop));

    BOOL useDarkMode = FALSE;
    g_dwmSetWindowAttribute(hwnd, kDwmUseImmersiveDarkMode,
                            &useDarkMode, sizeof(useDarkMode));
    DWORD borderColor = kDwmColorNone;
    g_dwmSetWindowAttribute(hwnd, kDwmBorderColor,
                            &borderColor, sizeof(borderColor));
    DWORD ncPolicy = kDwmNcRenderingPolicyUseWindowStyle;
    g_dwmSetWindowAttribute(hwnd, kDwmNcRenderingPolicy,
                            &ncPolicy, sizeof(ncPolicy));
    DWORD preference = kDwmCornerPreferenceDoNotRound;
    g_dwmSetWindowAttribute(hwnd, kDwmWindowCornerPreference,
                            &preference, sizeof(preference));
}

static HICON GetApplicationIcon(HWND hwnd, const std::wstring& processPath, bool* outOwnIcon)
{
    if (outOwnIcon)
        *outOwnIcon = false;

    if (!hwnd || !IsWindow(hwnd))
        return LoadIconW(nullptr, MAKEINTRESOURCEW(32512));

    ULONG_PTR result = 0;
    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 15, &result) && result)
        return reinterpret_cast<HICON>(result);

    HICON icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    if (icon)
        return icon;

    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 15, &result) && result)
        return reinterpret_cast<HICON>(result);

    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL, 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 15, &result) && result)
        return reinterpret_cast<HICON>(result);

    icon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
    if (icon)
        return icon;

    if (!processPath.empty())
    {
        HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
        if (!shell32)
            shell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (shell32)
        {
            typedef UINT (WINAPI* ExtractIconExWFn)(LPCWSTR, int, HICON*, HICON*, UINT);
            ExtractIconExWFn pExtractIconExW = reinterpret_cast<ExtractIconExWFn>(
                GetProcAddress(shell32, "ExtractIconExW"));
            if (pExtractIconExW)
            {
                HICON hLarge = nullptr;
                const std::wstring apiPath = GetNativeSystemPathForApi(processPath);
                if (pExtractIconExW(apiPath.c_str(), 0, &hLarge, nullptr, 1) > 0 && hLarge)
                {
                    if (outOwnIcon)
                        *outOwnIcon = true;
                    return hLarge;
                }
            }
        }
    }

    return LoadIconW(nullptr, MAKEINTRESOURCEW(32512));
}


static const IID kIidD2D1Factory1 = {
    0xbb12d362, 0xdaee, 0x4b9a, { 0xaa, 0x1d, 0x14, 0xba, 0x40, 0x1c, 0xfa, 0x1f }
};
static const IID kIidDxgiDevice = {
    0x54ec77fa, 0x1377, 0x44e6, { 0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c }
};

template <typename T> static void ReleaseComObject(T*& object)
{
    if (object) { object->Release(); object = nullptr; }
}

typedef HRESULT (WINAPI* D3D11CreateDeviceFn)(
    IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT,
    UINT, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);

static void ReleaseShadowSprite()
{
    if (g_shadowSprite.dc && g_shadowSprite.oldBitmap)
        SelectObject(g_shadowSprite.dc, g_shadowSprite.oldBitmap);
    if (g_shadowSprite.dc)
        DeleteDC(g_shadowSprite.dc);
    if (g_shadowSprite.bitmap)
        DeleteObject(g_shadowSprite.bitmap);
    g_shadowSprite = ShadowSprite();
}

// DIRECT2D AND DIRECTWRITE MANAGEMENT

static void ReleaseDWriteFormats()
{
    if (g_dwriteCounterFormat) { g_dwriteCounterFormat->Release(); g_dwriteCounterFormat = nullptr; }
    if (g_dwriteCloseFormat) { g_dwriteCloseFormat->Release(); g_dwriteCloseFormat = nullptr; }
    if (g_dwriteNormalFormat) { g_dwriteNormalFormat->Release(); g_dwriteNormalFormat = nullptr; }
    if (g_dwriteSelectedFormat) { g_dwriteSelectedFormat->Release(); g_dwriteSelectedFormat = nullptr; }
    for (int i = 0; i < 2; ++i)
    {
        if (g_dwriteScaledHeaderFormat[i]) { g_dwriteScaledHeaderFormat[i]->Release(); g_dwriteScaledHeaderFormat[i] = nullptr; }
        g_dwriteScaledHeaderPx[i] = 0;
    }
    g_dwriteFormatsScale = 0.0f;
}

// Releases everything tied to the window (swap chain and composition tree).
static void ReleaseCompositionSurface()
{
    if (g_d2dContext)
        g_d2dContext->SetTarget(nullptr);
    ReleaseComObject(g_swapTarget);
    if (g_frostedBackdrop)
        g_frostedBackdrop->SetContent(nullptr);
    ReleaseComObject(g_swapChain);
    g_dcompHwnd = nullptr;
    g_swapWidth = 0;
    g_swapHeight = 0;
}

static void ReleaseCompositionDevice()
{
    ReleaseCompositionSurface();
    ReleaseComObject(g_d2dContext);
    ReleaseComObject(g_d2dDevice);
    ReleaseComObject(g_d3dDevice);
}

static bool EnsureCompositionDevice()
{
    if (g_d2dContext)
        return true;
    if (!g_d2dFactory)
        return false;
    ReleaseCompositionDevice();

    if (!g_d3d11Api)
        g_d3d11Api = LoadLibraryExW(L"d3d11.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    D3D11CreateDeviceFn createD3D = g_d3d11Api ? reinterpret_cast<D3D11CreateDeviceFn>(
        GetProcAddress(g_d3d11Api, "D3D11CreateDevice")) : nullptr;
    if (!createD3D)
        return false;

    const UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    HRESULT hr = createD3D(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
                           nullptr, 0, D3D11_SDK_VERSION, &g_d3dDevice, nullptr, nullptr);
    if (FAILED(hr))
        hr = createD3D(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags,
                       nullptr, 0, D3D11_SDK_VERSION, &g_d3dDevice, nullptr, nullptr);

    IDXGIDevice* dxgiDevice = nullptr;
    if (SUCCEEDED(hr))
        hr = g_d3dDevice->QueryInterface(IID_PPV_ARGS(&dxgiDevice));
    // The factory is created as ID2D1Factory1 in LoadD2DAndDWrite.
    if (SUCCEEDED(hr))
        hr = static_cast<ID2D1Factory1*>(g_d2dFactory)->CreateDevice(dxgiDevice, &g_d2dDevice);
    if (SUCCEEDED(hr))
        hr = g_d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE,
                                              &g_d2dContext);
    ReleaseComObject(dxgiDevice);
    if (FAILED(hr))
    {
        Wh_Log(L"[DComp] device creation failed: 0x%08X", static_cast<unsigned>(hr));
        ReleaseCompositionDevice();
        return false;
    }

    g_d2dContext->SetDpi(96.0f, 96.0f);
    // ClearType needs an opaque background; this surface is transparent.
    g_d2dContext->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    return true;
}

static bool EnsureCompositionSurface(HWND hwnd)
{
    if (!EnsureCompositionDevice())
        return false;
    RECT rc = {};
    if (!GetClientRect(hwnd, &rc) || rc.right <= 0 || rc.bottom <= 0)
        return false;
    const int width = rc.right;
    const int height = rc.bottom;
    if (g_swapTarget && g_dcompHwnd == hwnd &&
        width == g_swapWidth && height == g_swapHeight)
        return true;

    HRESULT hr = S_OK;
    g_d2dContext->SetTarget(nullptr);
    ReleaseComObject(g_swapTarget);
    if (g_swapChain && g_dcompHwnd == hwnd)
    {
        hr = g_swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);
    }
    else
    {
        ReleaseCompositionSurface();
        IDXGIDevice* dxgiDevice = nullptr;
        IDXGIAdapter* adapter = nullptr;
        IDXGIFactory2* factory = nullptr;
        hr = g_d3dDevice->QueryInterface(IID_PPV_ARGS(&dxgiDevice));
        if (SUCCEEDED(hr))
            hr = dxgiDevice->GetAdapter(&adapter);
        if (SUCCEEDED(hr))
            hr = adapter->GetParent(IID_PPV_ARGS(&factory));
        if (SUCCEEDED(hr))
        {
            DXGI_SWAP_CHAIN_DESC1 desc = {};
            desc.Width = width;
            desc.Height = height;
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            desc.BufferCount = 2;
            desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
            hr = factory->CreateSwapChainForComposition(g_d3dDevice, &desc,
                                                        nullptr, &g_swapChain);
        }
        ReleaseComObject(factory);
        ReleaseComObject(adapter);
        ReleaseComObject(dxgiDevice);
        // The cards live in the backdrop window, below this one, so the DWM
        // thumbnails of the selector window always stay on top of them.
        if (SUCCEEDED(hr) && (!g_frostedBackdrop ||
                              !g_frostedBackdrop->SetContent(g_swapChain)))
            hr = E_FAIL;
    }

    IDXGISurface* surface = nullptr;
    if (SUCCEEDED(hr))
        hr = g_swapChain->GetBuffer(0, IID_PPV_ARGS(&surface));
    if (SUCCEEDED(hr))
    {
        const D2D1_BITMAP_PROPERTIES1 properties = D2D1::BitmapProperties1(
            static_cast<D2D1_BITMAP_OPTIONS>(D2D1_BITMAP_OPTIONS_TARGET |
                                             D2D1_BITMAP_OPTIONS_CANNOT_DRAW),
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f);
        hr = g_d2dContext->CreateBitmapFromDxgiSurface(surface, &properties,
                                                       &g_swapTarget);
    }
    ReleaseComObject(surface);
    if (FAILED(hr))
    {
        Wh_Log(L"[DComp] surface creation failed: 0x%08X", static_cast<unsigned>(hr));
        ReleaseCompositionSurface();
        return false;
    }
    g_d2dContext->SetTarget(g_swapTarget);
    g_dcompHwnd = hwnd;
    g_swapWidth = width;
    g_swapHeight = height;
    return true;
}

// Leaves an empty frame behind, so reopening never flashes the previous one.
static void ClearCompositionSurface()
{
    if (!g_d2dContext || !g_swapTarget || !g_swapChain)
        return;
    g_d2dContext->BeginDraw();
    g_d2dContext->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
    if (SUCCEEDED(g_d2dContext->EndDraw()))
        g_swapChain->Present(0, 0);
}

static bool LoadD2DAndDWrite()
{
    if (g_d2dFactory && g_d2dRenderTarget && g_dwriteFactory &&
        g_dwriteFormatsScale == g_uiScale.value)
    {
        if (!g_d2dBrush)
            g_d2dRenderTarget->CreateSolidColorBrush(
                D2D1::ColorF(D2D1::ColorF::White), &g_d2dBrush);
        return g_d2dBrush != nullptr;
    }

    if (!g_d2dApi)
        g_d2dApi = LoadLibraryExW(L"d2d1.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_dwriteApi)
        g_dwriteApi = LoadLibraryExW(L"dwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

    if (g_d2dApi && !g_d2dFactory)
    {
        D2D1CreateFactoryFn pD2D1CreateFactory = reinterpret_cast<D2D1CreateFactoryFn>(
            GetProcAddress(g_d2dApi, "D2D1CreateFactory"));
        if (pD2D1CreateFactory)
        {
            D2D1_FACTORY_OPTIONS options = { D2D1_DEBUG_LEVEL_NONE };
            pD2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, kIidD2D1Factory1, &options,
                               reinterpret_cast<void**>(&g_d2dFactory));
        }
    }

    if (g_d2dFactory && !g_d2dRenderTarget && EnsureCompositionDevice())
    {
        g_d2dRenderTarget = g_d2dContext;
        g_d2dRenderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::White), &g_d2dBrush);
    }

    if (g_dwriteApi && !g_dwriteFactory)
    {
        DWriteCreateFactoryFn pDWriteCreateFactory = reinterpret_cast<DWriteCreateFactoryFn>(
            GetProcAddress(g_dwriteApi, "DWriteCreateFactory"));
        if (pDWriteCreateFactory)
        {
            pDWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, kIidDWriteFactory,
                                 reinterpret_cast<IUnknown**>(&g_dwriteFactory));
        }
    }

    if (g_dwriteFactory && (!g_dwriteSelectedFormat ||
                            g_dwriteFormatsScale != g_uiScale.value))
    {
        ReleaseDWriteFormats();

        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr,
            DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            std::max(10.0f, 16.0f * g_uiScale.value), L"", &g_dwriteSelectedFormat);

        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr,
            DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            std::max(9.0f, 13.0f * g_uiScale.value), L"", &g_dwriteNormalFormat);

        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr,
            DWRITE_FONT_WEIGHT_MEDIUM, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            std::max(9.0f, 13.0f * g_uiScale.value), L"", &g_dwriteCounterFormat);

        g_dwriteFactory->CreateTextFormat(
            L"Segoe UI Variable Text", nullptr,
            DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            std::max(11.0f, 18.0f * g_uiScale.value), L"", &g_dwriteCloseFormat);

        if (g_dwriteSelectedFormat)
        {
            g_dwriteSelectedFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_dwriteSelectedFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (g_dwriteNormalFormat)
        {
            g_dwriteNormalFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_dwriteNormalFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        IDWriteInlineObject* ellipsisSign = nullptr;
        IDWriteTextFormat* trimmingFormat = g_dwriteNormalFormat
            ? g_dwriteNormalFormat : g_dwriteSelectedFormat;
        if (trimmingFormat &&
            SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(
                trimmingFormat, &ellipsisSign)) &&
            ellipsisSign)
        {
            const DWRITE_TRIMMING trimming = {
                DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
            if (g_dwriteSelectedFormat)
                g_dwriteSelectedFormat->SetTrimming(&trimming, ellipsisSign);
            if (g_dwriteNormalFormat)
                g_dwriteNormalFormat->SetTrimming(&trimming, ellipsisSign);
            ellipsisSign->Release();
        }
        if (g_dwriteCounterFormat)
        {
            g_dwriteCounterFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_dwriteCounterFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            g_dwriteCounterFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        if (g_dwriteCloseFormat)
        {
            g_dwriteCloseFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            g_dwriteCloseFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            g_dwriteCloseFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        g_dwriteFormatsScale = g_uiScale.value;
    }

    return (g_d2dFactory != nullptr && g_d2dRenderTarget != nullptr);
}

static ID2D1Bitmap* CreateD2DBitmapFromHIcon(ID2D1RenderTarget* renderTarget, HICON hIcon)
{
    if (!renderTarget || !hIcon)
        return nullptr;

    ICONINFO iconInfo = {};
    if (!GetIconInfo(hIcon, &iconInfo))
        return nullptr;

    HDC screenDC = GetDC(nullptr);
    if (!screenDC)
    {
        if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
        if (iconInfo.hbmMask)  DeleteObject(iconInfo.hbmMask);
        return nullptr;
    }

    BITMAP bm = {};
    if (!GetObjectW(iconInfo.hbmColor ? iconInfo.hbmColor : iconInfo.hbmMask,
                    sizeof(BITMAP), &bm))
    {
        ReleaseDC(nullptr, screenDC);
        if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
        if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
        return nullptr;
    }

    int width  = bm.bmWidth;
    int height = iconInfo.hbmColor ? bm.bmHeight : (bm.bmHeight / 2);

    if (width <= 0 || height <= 0 || width > 1024 || height > 1024)
    {
        ReleaseDC(nullptr, screenDC);
        if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
        if (iconInfo.hbmMask)  DeleteObject(iconInfo.hbmMask);
        return nullptr;
    }

    std::vector<DWORD> pixels(static_cast<size_t>(width * height), 0);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = -height;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    bool hasAlpha = false;

    if (iconInfo.hbmColor)
    {
        if (GetDIBits(screenDC, iconInfo.hbmColor, 0,
                      static_cast<UINT>(height), pixels.data(), &bmi,
                      DIB_RGB_COLORS) != height)
        {
            ReleaseDC(nullptr, screenDC);
            if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
            if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
            return nullptr;
        }

        for (int i = 0; i < width * height; ++i)
        {
            if ((pixels[i] & 0xFF000000) != 0)
            {
                hasAlpha = true;
                break;
            }
        }
    }

    if (hasAlpha)
    {
        for (int i = 0; i < width * height; ++i)
        {
            DWORD c = pixels[i];
            BYTE  a = static_cast<BYTE>((c >> 24) & 0xFF);
            if (a == 0)
            {
                pixels[i] = 0;
            }
            else
            {
                BYTE r = static_cast<BYTE>((c >> 16) & 0xFF);
                BYTE g = static_cast<BYTE>((c >>  8) & 0xFF);
                BYTE b = static_cast<BYTE>( c        & 0xFF);

                r = static_cast<BYTE>((static_cast<UINT>(r) * a + 127) / 255);
                g = static_cast<BYTE>((static_cast<UINT>(g) * a + 127) / 255);
                b = static_cast<BYTE>((static_cast<UINT>(b) * a + 127) / 255);

                pixels[i] = (static_cast<DWORD>(a) << 24) |
                            (static_cast<DWORD>(r) << 16) |
                            (static_cast<DWORD>(g) <<  8) |
                             static_cast<DWORD>(b);
            }
        }
    }
    else if (iconInfo.hbmMask)
    {
        std::vector<DWORD> maskPixels(static_cast<size_t>(width * height), 0);
        if (GetDIBits(screenDC, iconInfo.hbmMask, 0,
                      static_cast<UINT>(height), maskPixels.data(), &bmi,
                      DIB_RGB_COLORS) != height)
        {
            ReleaseDC(nullptr, screenDC);
            if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
            if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
            return nullptr;
        }

        for (int i = 0; i < width * height; ++i)
        {
            bool isTransparent = (maskPixels[i] & 0x00FFFFFF) != 0;
            if (isTransparent)
            {
                pixels[i] = 0;
            }
            else
            {
                DWORD c = pixels[i];
                pixels[i] = 0xFF000000 | (c & 0x00FFFFFF);
            }
        }
    }

    ReleaseDC(nullptr, screenDC);
    if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
    if (iconInfo.hbmMask)  DeleteObject(iconInfo.hbmMask);

    D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f
    );

    ID2D1Bitmap* pBitmap = nullptr;
    HRESULT hr = renderTarget->CreateBitmap(
        D2D1::SizeU(static_cast<UINT32>(width), static_cast<UINT32>(height)),
        pixels.data(),
        static_cast<UINT32>(width * sizeof(DWORD)),
        &props,
        &pBitmap
    );

    return SUCCEEDED(hr) ? pBitmap : nullptr;
}

static void ReleaseGroupResources()
{
    for (size_t i = 0; i < g_groups.size(); ++i)
    {
        if (g_groups[i].iconBitmap)
        {
            g_groups[i].iconBitmap->Release();
            g_groups[i].iconBitmap = nullptr;
        }
        if (g_groups[i].surfaceBrushNormal)
        {
            g_groups[i].surfaceBrushNormal->Release();
            g_groups[i].surfaceBrushNormal = nullptr;
        }
        if (g_groups[i].surfaceBrushSelected)
        {
            g_groups[i].surfaceBrushSelected->Release();
            g_groups[i].surfaceBrushSelected = nullptr;
        }
        if (g_groups[i].ownIcon && g_groups[i].icon)
        {
            DestroyIcon(g_groups[i].icon);
            g_groups[i].icon = nullptr;
        }
    }
}

static void ReleaseCachedD2DObjects()
{
    if (g_sceneLayer) { g_sceneLayer->Release(); g_sceneLayer = nullptr; }
    if (g_cardExitLayer) { g_cardExitLayer->Release(); g_cardExitLayer = nullptr; }
    if (g_closeLayer) { g_closeLayer->Release(); g_closeLayer = nullptr; }
    for (ShadowBitmap& entry : g_shadowBitmaps)
    {
        if (entry.bitmap) entry.bitmap->Release();
        entry = ShadowBitmap{};
    }
    if (g_cardMaskGeometry) { g_cardMaskGeometry->Release(); g_cardMaskGeometry = nullptr; }
    g_cardMaskKey = D2D1_ROUNDED_RECT();
}

static void UnloadD2DAndDWrite()
{
    ReleaseGroupResources();
    ReleaseCachedD2DObjects();

    ReleaseDWriteFormats();
    if (g_dwriteFactory) { g_dwriteFactory->Release(); g_dwriteFactory = nullptr; }

    if (g_closeAccentBrush) { g_closeAccentBrush->Release(); g_closeAccentBrush = nullptr; }
    if (g_backgroundSpotlightBrush) { g_backgroundSpotlightBrush->Release(); g_backgroundSpotlightBrush = nullptr; }
    if (g_ambientShadowBrush) { g_ambientShadowBrush->Release(); g_ambientShadowBrush = nullptr; }
    g_backgroundSpotlightBrushColor = CLR_INVALID;
    if (g_closeButtonGeometry) { g_closeButtonGeometry->Release(); g_closeButtonGeometry = nullptr; }
    g_closeButtonGeometryRect = {};
    if (g_d2dBrush) { g_d2dBrush->Release(); g_d2dBrush = nullptr; }
    g_d2dRenderTarget = nullptr;
    ReleaseCompositionDevice();
    if (g_d2dFactory) { g_d2dFactory->Release(); g_d2dFactory = nullptr; }

    if (g_dwriteApi) { FreeLibrary(g_dwriteApi); g_dwriteApi = nullptr; }
    if (g_d2dApi) { FreeLibrary(g_d2dApi); g_d2dApi = nullptr; }
    if (g_d3d11Api) { FreeLibrary(g_d3d11Api); g_d3d11Api = nullptr; }
}

static void ReleaseD2DDeviceResources()
{
    for (size_t i = 0; i < g_groups.size(); ++i)
    {
        if (g_groups[i].iconBitmap)
        {
            g_groups[i].iconBitmap->Release();
            g_groups[i].iconBitmap = nullptr;
        }
        if (g_groups[i].surfaceBrushNormal)
        {
            g_groups[i].surfaceBrushNormal->Release();
            g_groups[i].surfaceBrushNormal = nullptr;
        }
        if (g_groups[i].surfaceBrushSelected)
        {
            g_groups[i].surfaceBrushSelected->Release();
            g_groups[i].surfaceBrushSelected = nullptr;
        }
    }
    ReleaseCachedD2DObjects();
    if (g_closeAccentBrush) { g_closeAccentBrush->Release(); g_closeAccentBrush = nullptr; }
    if (g_backgroundSpotlightBrush) { g_backgroundSpotlightBrush->Release(); g_backgroundSpotlightBrush = nullptr; }
    if (g_ambientShadowBrush) { g_ambientShadowBrush->Release(); g_ambientShadowBrush = nullptr; }
    g_backgroundSpotlightBrushColor = CLR_INVALID;
    if (g_d2dBrush) { g_d2dBrush->Release(); g_d2dBrush = nullptr; }
    ReleaseCompositionDevice();
    g_d2dRenderTarget = nullptr;
    RequestFrame();
}

static MediaAccent ExtractMediaAccentFromImage(HICON icon)
{
    MediaAccent result;
    if (!icon)
        return result;

    ICONINFO iconInfo = {};
    if (!GetIconInfo(icon, &iconInfo) || !iconInfo.hbmColor)
    {
        if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
        return result;
    }

    BITMAP bitmap = {};
    if (!GetObjectW(iconInfo.hbmColor, sizeof(bitmap), &bitmap) ||
        bitmap.bmWidth <= 0 || bitmap.bmHeight <= 0)
    {
        DeleteObject(iconInfo.hbmColor);
        if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
        return result;
    }

    const int width = std::min(static_cast<int>(bitmap.bmWidth), 128);
    const int height = std::min(static_cast<int>(bitmap.bmHeight), 128);
    std::vector<DWORD> pixels(static_cast<size_t>(width) * height, 0);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    HDC screenDC = GetDC(nullptr);
    if (screenDC && GetDIBits(screenDC, iconInfo.hbmColor, 0,
                                static_cast<UINT>(height), pixels.data(),
                                &bmi, DIB_RGB_COLORS) != 0)
    {
        double weightedR = 0.0, weightedG = 0.0, weightedB = 0.0;
        double totalWeight = 0.0;
        for (DWORD pixel : pixels)
        {
            int r = static_cast<int>((pixel >> 16) & 0xFF);
            int g = static_cast<int>((pixel >> 8) & 0xFF);
            int b = static_cast<int>(pixel & 0xFF);
            int maximum = std::max(r, std::max(g, b));
            int minimum = std::min(r, std::min(g, b));
            if (maximum < 28)
                continue;

            double saturation = static_cast<double>(maximum - minimum) / 255.0;
            double brightness = static_cast<double>(maximum) / 255.0;
            double weight = 0.25 + saturation * 0.75;
            weight *= 0.35 + brightness * 0.65;
            weightedR += r * weight;
            weightedG += g * weight;
            weightedB += b * weight;
            totalWeight += weight;
        }

        if (totalWeight > 0.0)
        {
            int r = static_cast<int>(weightedR / totalWeight);
            int g = static_cast<int>(weightedG / totalWeight);
            int b = static_cast<int>(weightedB / totalWeight);
            int maximum = std::max(r, std::max(g, b));
            int minimum = std::min(r, std::min(g, b));
            if (maximum > 0 && maximum - minimum >= 8)
            {
                const float scale = 0.78f;
                result.color = RGB(static_cast<BYTE>(r * scale),
                                   static_cast<BYTE>(g * scale),
                                   static_cast<BYTE>(b * scale));
                result.strength = 1.0f;
                result.valid = true;
            }
            else
            {
                BYTE level = static_cast<BYTE>(std::max(12, std::min(24, maximum)));
                result.color = RGB(level, static_cast<BYTE>(level + 2),
                                   static_cast<BYTE>(level + 5));
                result.strength = 0.75f;
                result.valid = true;
            }
        }
        else
        {
            result.color = RGB(12, 14, 18);
            result.strength = 0.65f;
            result.valid = true;
        }
    }

    if (screenDC)
        ReleaseDC(nullptr, screenDC);
    DeleteObject(iconInfo.hbmColor);
    if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
    return result;
}

static D2D1_COLOR_F AddMediaAccent(const D2D1_COLOR_F& base,
                                   const MediaAccent& accent, float influence)
{
    if (!accent.valid || influence <= 0.0f)
        return base;

    const float ar = static_cast<float>(GetRValue(accent.color)) / 255.0f;
    const float ag = static_cast<float>(GetGValue(accent.color)) / 255.0f;
    const float ab = static_cast<float>(GetBValue(accent.color)) / 255.0f;
    if (g_lightThemeActive)
    {
        const float amount = std::min(0.34f, influence);
        return D2D1::ColorF(
            base.r * (1.0f - amount) + ar * amount,
            base.g * (1.0f - amount) + ag * amount,
            base.b * (1.0f - amount) + ab * amount, base.a);
    }

    return D2D1::ColorF(
        std::min(1.0f, base.r + ar * influence),
        std::min(1.0f, base.g + ag * influence),
        std::min(1.0f, base.b + ab * influence), base.a);
}

static HFONT CreateModernFont(const wchar_t* preferredFace, const wchar_t* fallbackFace, LONG height, LONG weight)
{
    LOGFONTW font = {};
    font.lfHeight = height;
    font.lfWeight = weight;
    font.lfCharSet = DEFAULT_CHARSET;
    font.lfOutPrecision = OUT_TT_PRECIS;
    font.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    font.lfQuality = 6;
    font.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;

    if (preferredFace && preferredFace[0] != L'\0')
    {
        lstrcpynW(font.lfFaceName, preferredFace, LF_FACESIZE);
        HFONT hFont = CreateFontIndirectW(&font);
        if (hFont)
        {
            HDC screenDC = GetDC(nullptr);
            if (screenDC)
            {
                HGDIOBJ old = SelectObject(screenDC, hFont);
                wchar_t actualFace[LF_FACESIZE] = {};
                GetTextFaceW(screenDC, LF_FACESIZE, actualFace);
                SelectObject(screenDC, old);
                ReleaseDC(nullptr, screenDC);

                if (_wcsicmp(actualFace, preferredFace) == 0)
                    return hFont;
            }
            DeleteObject(hFont);
        }
    }

    lstrcpynW(font.lfFaceName, (fallbackFace && fallbackFace[0] != L'\0') ? fallbackFace : L"Segoe UI", LF_FACESIZE);
    return CreateFontIndirectW(&font);
}

static void ReleaseUiFontObjects()
{
    if (g_nameFont)
        DeleteObject(reinterpret_cast<HGDIOBJ>(g_nameFont));
    if (g_selectedNameFont)
        DeleteObject(reinterpret_cast<HGDIOBJ>(g_selectedNameFont));
    if (g_secondaryFont)
        DeleteObject(reinterpret_cast<HGDIOBJ>(g_secondaryFont));
    for (int i = 0; i < 2; ++i)
    {
        if (g_scaledHeaderFont[i])
            DeleteObject(reinterpret_cast<HGDIOBJ>(g_scaledHeaderFont[i]));
        g_scaledHeaderFont[i] = nullptr;
        g_scaledHeaderFontPx[i] = 0;
    }
    g_nameFont = nullptr;
    g_selectedNameFont = nullptr;
    g_secondaryFont = nullptr;
    g_gdiFontsScale = 0.0f;
}

static void CreateUiFonts()
{
    if (g_nameFont || g_selectedNameFont || g_secondaryFont)
    {
        if (g_gdiFontsScale == g_uiScale.value)
            return;
        ReleaseUiFontObjects();
    }

    g_selectedNameFont = CreateModernFont(L"Segoe UI Variable Text", L"Segoe UI",
                                          -std::max(10, ScaleLayoutPx(16.0f)), FW_SEMIBOLD);
    g_nameFont = CreateModernFont(L"Segoe UI Variable Text", L"Segoe UI",
                                  -std::max(9, ScaleLayoutPx(13.0f)), 500);
    g_secondaryFont = CreateModernFont(L"Segoe UI Variable Text", L"Segoe UI",
                                       -std::max(9, ScaleLayoutPx(13.0f)), 500);
    g_gdiFontsScale = g_uiScale.value;
}

static void DestroyUiFonts()
{
    ReleaseUiFontObjects();
}

static RECT ContainedRect(const RECT& area, int sourceWidth, int sourceHeight)
{
    RECT result = area;
    if (sourceWidth <= 0 || sourceHeight <= 0)
        return result;

    int areaWidth = area.right - area.left;
    int areaHeight = area.bottom - area.top;
    if (areaWidth <= 0 || areaHeight <= 0)
        return result;

    long long widthByHeight = static_cast<long long>(areaHeight) * sourceWidth / sourceHeight;
    long long heightByWidth = static_cast<long long>(areaWidth) * sourceHeight / sourceWidth;
    int width = widthByHeight <= areaWidth ? static_cast<int>(widthByHeight) : areaWidth;
    int height = widthByHeight <= areaWidth ? areaHeight : static_cast<int>(heightByWidth);
    result.left = area.left + (areaWidth - width) / 2;
    result.top = area.top + (areaHeight - height) / 2;
    result.right = result.left + width;
    result.bottom = result.top + height;
    return result;
}


// CAROUSEL GEOMETRY AND PATH

static RECT ScaleRectAroundCenter(const RECT& rect, float scale)
{
    if (fabsf(scale - 1.0f) < 0.0001f)
        return rect;
    float cx = (static_cast<float>(rect.left) + static_cast<float>(rect.right)) * 0.5f;
    float cy = (static_cast<float>(rect.top) + static_cast<float>(rect.bottom)) * 0.5f;
    RECT result = {};
    result.left = static_cast<LONG>(roundf(cx + (rect.left - cx) * scale));
    result.right = static_cast<LONG>(roundf(cx + (rect.right - cx) * scale));
    result.top = static_cast<LONG>(roundf(cy + (rect.top - cy) * scale));
    result.bottom = static_cast<LONG>(roundf(cy + (rect.bottom - cy) * scale));
    return result;
}

static RECT ScaleRectAroundPoint(const RECT& rect, float scale,
                                 float pivotX, float pivotY)
{
    if (fabsf(scale - 1.0f) < 0.0001f)
        return rect;
    RECT result = {};
    result.left = static_cast<LONG>(roundf(pivotX + (rect.left - pivotX) * scale));
    result.right = static_cast<LONG>(roundf(pivotX + (rect.right - pivotX) * scale));
    result.top = static_cast<LONG>(roundf(pivotY + (rect.top - pivotY) * scale));
    result.bottom = static_cast<LONG>(roundf(pivotY + (rect.bottom - pivotY) * scale));
    return result;
}

static float GetSlotVisualScale(int slot)
{
    if (IsGridLayout())
        return 1.0f;
    if (!IsCompactAutomaticMode())
        return slot == GetCarouselCenterSlot()
            ? g_cardSnapScale * kCarouselSelectedScale : 1.0f;
    const float targetScale = slot == g_selected ? kStaticSelectedScale : 1.0f;
    if (!g_staticSelectionAnimating || slot < 0 || slot >= 3)
        return targetScale;
    const float progress = EaseSmooth(ElapsedFraction(
        g_staticSelectionStartTime, kStaticSelectionDurationMs));
    return LerpFloat(g_staticScaleFrom[slot], targetScale, progress);
}

static RECT GetSlotCardRect(int slot)
{
    CardSlotGeometry g = GetInterpolatedSlotGeometry(static_cast<float>(slot) +
        ((IsGridLayout() || IsCompactAutomaticMode()) ? 0.0f : g_animOffset));
    RECT rc = {};
    rc.left = static_cast<int>(roundf(g.left));
    rc.top = static_cast<int>(roundf(g.top));
    rc.right = static_cast<int>(roundf(g.right));
    rc.bottom = static_cast<int>(roundf(g.bottom));
    const float visualScale = GetSlotVisualScale(slot);
    if (fabsf(visualScale - 1.0f) > 0.0001f)
        rc = ScaleRectAroundCenter(rc, visualScale);
    if (g_cardExitActive && slot == g_cardExitSlot && !g_cardExitGridFade)
    {
        int offset = static_cast<int>(roundf(GetCardExitOffsetY()));
        rc.top += offset;
        rc.bottom += offset;
    }
    return rc;
}

static RECT GetSlotHeaderRect(int slot)
{
    CardSlotGeometry g = GetInterpolatedSlotGeometry(static_cast<float>(slot) +
        ((IsGridLayout() || IsCompactAutomaticMode()) ? 0.0f : g_animOffset));
    int pad = static_cast<int>(roundf(g.padding));
    RECT header = {};
    header.left = static_cast<int>(roundf(g.left)) + pad;
    header.right = static_cast<int>(roundf(g.right)) - pad;
    header.top = static_cast<int>(roundf(g.top)) + pad;
    header.bottom = header.top + static_cast<int>(roundf(g.headerHeight));

    // The header follows the exact visual scale of its card in every layout.
    // GetSlotVisualScale() is 1.0 for non-selected carousel cards, so only the
    // scaled card gets transformed.
    const float visualScale = GetSlotVisualScale(slot);
    if (fabsf(visualScale - 1.0f) > 0.0001f)
    {
        float pivotX, pivotY;
        if (IsCompactAutomaticMode())
        {
            RECT card = GetSlotCardRect(slot);
            pivotX = (static_cast<float>(card.left) + card.right) * 0.5f;
            pivotY = (static_cast<float>(card.top) + card.bottom) * 0.5f;
        }
        else
        {
            // Same pivot GetSlotCardRect() uses (center of the unscaled card).
            // The exit offset is applied once below, never through the pivot.
            pivotX = (roundf(g.left) + roundf(g.right)) * 0.5f;
            pivotY = (roundf(g.top) + roundf(g.bottom)) * 0.5f;
        }
        header = ScaleRectAroundPoint(header, visualScale, pivotX, pivotY);
    }
    if (g_cardExitActive && slot == g_cardExitSlot && !g_cardExitGridFade)
    {
        int offset = static_cast<int>(roundf(GetCardExitOffsetY()));
        header.top += offset;
        header.bottom += offset;
    }
    return header;
}

// Single source of truth for the contents of a slot header. Both the Direct2D
// and the GDI painters consume this layout, so they always match.
struct SlotHeaderLayout
{
    RECT icon;
    RECT text;
    int fontPx; // 0 = use the stock (unscaled) format/font
};

static SlotHeaderLayout ComputeSlotHeaderLayout(int slot, bool selected, float distFromCenter)
{
    const RECT rc = GetSlotHeaderRect(slot);
    const int iconBase = ScaleLayoutPx(static_cast<float>(IsGridLayout() ? 20 : (selected ? 20 : (distFromCenter < 1.5f ? 18 : 16))));
    const int paddingBase = ScaleLayoutPx(static_cast<float>(IsGridLayout() ? 10 : (selected ? 10 : (distFromCenter < 1.5f ? 8 : 6))));
    const int gapBase = ScaleLayoutPx(8.0f);

    SlotHeaderLayout layout = {};

    if (IsCompactAutomaticMode())
    {
        // Compact automatic selection uses a shared header layout.
        const int iconX = rc.left + paddingBase;
        const int iconY = rc.top + (rc.bottom - rc.top - iconBase) / 2;
        layout.icon = { iconX, iconY, iconX + iconBase, iconY + iconBase };
        layout.text = rc;
        layout.text.left = iconX + iconBase + gapBase;
        layout.text.right = rc.right - gapBase;
        layout.fontPx = 0;
        return layout;
    }

    // Carousel: rc is already scaled with the card, so every metric inside it
    // is multiplied by the same factor exactly once. Nothing is re-scaled
    // around the card pivot afterwards.
    const float scale = GetSlotVisualScale(slot);
    auto scaled = [scale](int value) {
        return static_cast<int>(roundf(static_cast<float>(value) * scale));
    };
    const int iconSize = scaled(iconBase);
    const int iconX = rc.left + scaled(paddingBase);
    const int iconY = rc.top + (rc.bottom - rc.top - iconSize) / 2;
    layout.icon = { iconX, iconY, iconX + iconSize, iconY + iconSize };

    layout.text = rc; // same top/bottom as the icon's reference => shared vertical center
    layout.text.left = layout.icon.right + scaled(gapBase);
    layout.text.right = rc.right - scaled(gapBase);

    const int baseFontPx = selected ? std::max(10, ScaleLayoutPx(16.0f))
                                    : std::max(9, ScaleLayoutPx(13.0f));
    const int fontPx = std::max(1, scaled(baseFontPx));
    layout.fontPx = (fontPx == baseFontPx) ? 0 : fontPx;
    return layout;
}

static RECT GetSlotPreviewRect(int slot)
{
    CardSlotGeometry g = GetInterpolatedSlotGeometry(static_cast<float>(slot) +
        ((IsGridLayout() || IsCompactAutomaticMode()) ? 0.0f : g_animOffset));
    int pad = static_cast<int>(roundf(g.padding));
    int hHeight = static_cast<int>(roundf(g.headerHeight));
    float dist = GetSlotSelectionDistance(slot);
    int gap = ScaleLayoutPx(static_cast<float>((IsGridLayout() || dist < 0.5f) ? 8 : (dist < 1.5f ? 6 : 4)));

    RECT preview = {};
    preview.left = static_cast<int>(roundf(g.left)) + pad;
    preview.right = static_cast<int>(roundf(g.right)) - pad;
    preview.top = static_cast<int>(roundf(g.top)) + pad + hHeight + gap;
    preview.bottom = static_cast<int>(roundf(g.bottom)) - pad;
    if (IsCompactAutomaticMode())
    {
        const float visualScale = GetSlotVisualScale(slot);
        if (fabsf(visualScale - 1.0f) > 0.0001f)
        {
            RECT card = GetSlotCardRect(slot);
            const float pivotX = (static_cast<float>(card.left) + card.right) * 0.5f;
            const float pivotY = (static_cast<float>(card.top) + card.bottom) * 0.5f;
            preview = ScaleRectAroundPoint(preview, visualScale, pivotX, pivotY);
        }
    }
    else if (slot == GetCarouselCenterSlot())
    {
        preview = ScaleRectAroundCenter(preview, GetSlotVisualScale(slot));
    }
    if (!IsGridLayout() && !IsCompactAutomaticMode())
    {
        // With 7 slots the centre preview sits only ~2 px from its
        // neighbours, and the centre card's visual/snap scale pushes it
        // into them: the DWM thumbnails then overlap the adjacent cards.
        // Clamp every preview to its own band between the neighbouring
        // previews (evaluated at the same animation phase, centre scale
        // included) so a thumbnail can never spill into the next card.
        const float virtualSlot = static_cast<float>(slot) + g_animOffset;
        auto neighborPreview = [&](int neighborSlot, RECT& out) {
            CardSlotGeometry ng = GetInterpolatedSlotGeometry(
                virtualSlot + static_cast<float>(neighborSlot - slot));
            const int npad = static_cast<int>(roundf(ng.padding));
            const float ndist = GetSlotSelectionDistance(neighborSlot);
            const int ngap = ScaleLayoutPx(static_cast<float>(
                ndist < 0.5f ? 8 : (ndist < 1.5f ? 6 : 4)));
            out.left = static_cast<int>(roundf(ng.left)) + npad;
            out.right = static_cast<int>(roundf(ng.right)) - npad;
            out.top = static_cast<int>(roundf(ng.top)) + npad +
                      static_cast<int>(roundf(ng.headerHeight)) + ngap;
            out.bottom = static_cast<int>(roundf(ng.bottom)) - npad;
            if (neighborSlot == GetCarouselCenterSlot())
                out = ScaleRectAroundCenter(out, GetSlotVisualScale(neighborSlot));
        };
        // Keep a visible gap between neighbouring previews: inset this
        // preview when the neighbour's band encroaches, instead of merely
        // stopping at its edge (which still left previews touching).
        const int minGap = ScaleLayoutPx(10.0f);
        RECT leftNeighbor = {}, rightNeighbor = {};
        neighborPreview(slot - 1, leftNeighbor);
        neighborPreview(slot + 1, rightNeighbor);
        preview.left = std::max(preview.left, leftNeighbor.right + minGap);
        preview.right = std::min(preview.right, rightNeighbor.left - minGap);
        if (preview.left > preview.right)
        {
            const LONG mid = (preview.left + preview.right) / 2;
            preview.left = preview.right = mid;
        }
    }
    if (g_cardExitActive && slot == g_cardExitSlot && !g_cardExitGridFade)
    {
        int offset = static_cast<int>(roundf(GetCardExitOffsetY()));
        preview.top += offset;
        preview.bottom += offset;
    }
    return preview;
}

static RECT GetCounterRect()
{
    RECT rc = {};
    int width = ScaleLayoutPx(static_cast<float>(kCounterWidth));
    int height = ScaleLayoutPx(static_cast<float>(kCounterHeight));
    rc.left = (g_runtimeSelectorWidth - width) / 2;
    rc.top = IsGridLayout()
        ? static_cast<int>(GetPanelRect().bottom) - height - ScaleLayoutPx(8.0f)
        : ScaleLayoutPx(static_cast<float>(kCounterTop));
    rc.right = rc.left + width;
    rc.bottom = rc.top + height;
    return rc;
}

static RECT GetCloseButtonRect(int slot)
{
    RECT card = GetSlotCardRect(slot);
    const int hitSize = ScaleLayoutPx(28.0f);
    RECT rc = {};
    rc.right = card.right - static_cast<int>(roundf(DpiPx(5.0f)));
    rc.left = rc.right - hitSize;
    rc.top = card.top + ScaleLayoutPx(3.0f);
    rc.bottom = rc.top + hitSize;
    return rc;
}

static RECT GetCloseHoverButtonRect(int slot)
{
    RECT rc = GetCloseButtonRect(slot);
    int buttonOffsetY = ScaleLayoutPx(3.0f);
    rc.top += buttonOffsetY;
    rc.bottom += buttonOffsetY;
    return rc;
}

static ID2D1PathGeometry* BuildCloseButtonGeometry(const RECT& rect)
{
    if (!g_d2dFactory)
        return nullptr;

    ID2D1PathGeometry* geometry = nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (FAILED(g_d2dFactory->CreatePathGeometry(&geometry)) || !geometry ||
        FAILED(geometry->Open(&sink)) || !sink)
    {
        if (geometry) geometry->Release();
        return nullptr;
    }

    float left = static_cast<float>(rect.left);
    float top = static_cast<float>(rect.top);
    float right = static_cast<float>(rect.right);
    float bottom = static_cast<float>(rect.bottom);
    float r = static_cast<float>(ScaleLayoutPx(6.0f));
    float topRightX = static_cast<float>(ScaleLayoutPx(12.0f));
    float topRightY = static_cast<float>(ScaleLayoutPx(6.0f));

    sink->BeginFigure(D2D1::Point2F(left + r, top), D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine(D2D1::Point2F(right - topRightX, top));
    sink->AddArc(D2D1::ArcSegment(
        D2D1::Point2F(right, top + topRightY),
        D2D1::SizeF(topRightX, topRightY), 0.0f,
        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    sink->AddLine(D2D1::Point2F(right, bottom - r));
    sink->AddArc(D2D1::ArcSegment(
        D2D1::Point2F(right - r, bottom), D2D1::SizeF(r, r), 0.0f,
        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    sink->AddLine(D2D1::Point2F(left + r, bottom));
    sink->AddArc(D2D1::ArcSegment(
        D2D1::Point2F(left, bottom - r), D2D1::SizeF(r, r), 0.0f,
        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    sink->AddLine(D2D1::Point2F(left, top + r));
    sink->AddArc(D2D1::ArcSegment(
        D2D1::Point2F(left + r, top), D2D1::SizeF(r, r), 0.0f,
        D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    sink->Release();
    return geometry;
}

static ID2D1PathGeometry* CreateCloseButtonGeometry(const RECT& rect)
{
    if (g_closeButtonGeometry &&
        std::memcmp(&g_closeButtonGeometryRect, &rect, sizeof(RECT)) == 0)
        return g_closeButtonGeometry;
    if (g_closeButtonGeometry)
    {
        g_closeButtonGeometry->Release();
        g_closeButtonGeometry = nullptr;
    }
    g_closeButtonGeometry = BuildCloseButtonGeometry(rect);
    if (g_closeButtonGeometry)
        g_closeButtonGeometryRect = rect;
    return g_closeButtonGeometry;
}

static int ResolveGroupIndex(int slot)
{
    int count = static_cast<int>(g_groups.size());
    if (count <= 0)
        return -1;

    if (IsGridLayout() || IsCompactAutomaticMode())
        return slot >= 0 && slot < count ? slot : -1;

    if (IsSingleCardMode())
        return slot == GetCarouselCenterSlot() ? g_selected : -1;

    if (slot < 0 || slot >= GetCarouselSlotCount())
        return -1;

    int index = g_selected + (slot - GetCarouselCenterSlot());
    while (index < 0)
        index += count;
    while (index >= count)
        index -= count;
    return index;
}

static void ApplyLayoutTransitionToGeometry(float virtualSlot, CardSlotGeometry& geometry)
{
    if (!g_layoutTransitionActive || g_animActive ||
        fabsf(virtualSlot - roundf(virtualSlot)) > 0.001f)
        return;

    const int slot = static_cast<int>(roundf(virtualSlot));
    const int groupIndex = ResolveGroupIndex(slot);
    if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()))
        return;

    const HWND hwnd = g_groups[groupIndex].representativeWindow;
    for (const LayoutTransitionEntry& entry : g_layoutTransitions)
    {
        if (entry.hwnd != hwnd)
            continue;

        const float progress = EaseOutCubic(ElapsedFraction(
            entry.start, AnimationDuration(kLayoutTransitionDurationMs)));
        geometry.left = LerpFloat(static_cast<float>(entry.from.left), geometry.left, progress);
        geometry.top = LerpFloat(static_cast<float>(entry.from.top), geometry.top, progress);
        geometry.right = LerpFloat(static_cast<float>(entry.from.right), geometry.right, progress);
        geometry.bottom = LerpFloat(static_cast<float>(entry.from.bottom), geometry.bottom, progress);
        return;
    }
}

struct LayoutSnapshotEntry
{
    HWND hwnd = nullptr;
    RECT rect = {};
};

static std::vector<LayoutSnapshotEntry> CaptureVisibleLayout()
{
    std::vector<LayoutSnapshotEntry> snapshot;
    if (g_animActive || g_staticSelectionAnimating)
        return snapshot;
    // In Grid the exiting card fades in place, so its cell belongs to the
    // snapshot the remaining cards slide away from.
    const bool includeExit = IsGridLayout() && g_cardExitGridFade && g_cardExitActive;

    for (int slot = 0; slot < GetCarouselSlotCount(); ++slot)
    {
        const int groupIndex = ResolveGroupIndex(slot);
        if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()))
            continue;
        if (!includeExit && g_cardExitActive && slot == g_cardExitSlot)
            continue;

        CardSlotGeometry geometry = GetInterpolatedSlotGeometry(static_cast<float>(slot));
        LayoutSnapshotEntry entry = {};
        entry.hwnd = g_groups[groupIndex].representativeWindow;
        entry.rect.left = static_cast<LONG>(roundf(geometry.left));
        entry.rect.top = static_cast<LONG>(roundf(geometry.top));
        entry.rect.right = static_cast<LONG>(roundf(geometry.right));
        entry.rect.bottom = static_cast<LONG>(roundf(geometry.bottom));
        snapshot.push_back(entry);
    }
    return snapshot;
}

static void ShiftSnapshot(std::vector<LayoutSnapshotEntry>& snapshot,
                          int oldW, int oldH)
{
    if (!IsGridLayout() || oldW <= 0 || oldH <= 0)
        return;
    for (LayoutSnapshotEntry& entry : snapshot)
        OffsetRect(&entry.rect, (g_runtimeSelectorWidth - oldW) / 2,
                   (g_runtimeSelectorHeight - oldH) / 2);
}

static void StartLayoutTransition(const std::vector<LayoutSnapshotEntry>& snapshot)
{
    g_layoutTransitions.clear();
    g_layoutTransitionActive = false;
    if (snapshot.empty() || g_groups.empty())
        return;

    const double start = FrameClockNow();
    for (int slot = 0; slot < GetCarouselSlotCount(); ++slot)
    {
        const int groupIndex = ResolveGroupIndex(slot);
        if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()))
            continue;

        const HWND hwnd = g_groups[groupIndex].representativeWindow;
        auto previous = std::find_if(snapshot.begin(), snapshot.end(),
            [hwnd](const LayoutSnapshotEntry& item) { return item.hwnd == hwnd; });
        if (previous == snapshot.end())
            continue;

        const CardSlotGeometry target = GetInterpolatedSlotGeometry(static_cast<float>(slot));
        RECT targetRect = {
            static_cast<LONG>(roundf(target.left)),
            static_cast<LONG>(roundf(target.top)),
            static_cast<LONG>(roundf(target.right)),
            static_cast<LONG>(roundf(target.bottom))
        };
        if (std::memcmp(&previous->rect, &targetRect, sizeof(RECT)) == 0)
            continue;

        LayoutTransitionEntry transition = {};
        transition.hwnd = hwnd;
        transition.from = previous->rect;
        transition.start = start;
        g_layoutTransitions.push_back(transition);
    }

    g_layoutTransitionActive = !g_layoutTransitions.empty();
}

static void UpdateHoveredSlot(POINT ptClient)
{
    int next = GetSlotAtPoint(ptClient);
    bool nextClose = false;
    if (next >= 0)
    {
        RECT closeRect = GetCloseHoverButtonRect(next);
        nextClose = PtInRect(&closeRect, ptClient) != FALSE;
    }
    if (next == g_hoveredSlot && nextClose == g_hoveredCloseButton)
        return;
    g_hoveredSlot = next;
    g_hoveredCloseButton = nextClose;
    RequestFrame();
}


static int GetSlotAtPoint(POINT ptClient)
{
    const int selectedSlot = GetSelectedSlot();
    if (selectedSlot >= 0 && selectedSlot < GetCarouselSlotCount())
    {
        RECT rcSelected = GetSlotCardRect(selectedSlot);
        if (PtInRect(&rcSelected, ptClient))
            return selectedSlot;
    }

    for (int i = 0; i < GetCarouselSlotCount(); ++i)
    {
        int slot = i;
        if (ResolveGroupIndex(slot) < 0)
            continue;
        RECT rc = GetSlotCardRect(slot);
        if (PtInRect(&rc, ptClient))
            return slot;
    }
    return -1;
}

static void StartCardExitForSlot(int slot, HWND target, bool closeTarget)
{
    if (!IsSelectorActive() || g_cardExitActive || slot < 0 || !target)
        return;

    UserWindowInfo targetIdentity = {};
    if (closeTarget)
    {
        targetIdentity.hwnd = target;
        if (!CaptureWindowIdentity(target, &targetIdentity.processId,
                &targetIdentity.threadId, &targetIdentity.processCreationTime,
                &targetIdentity.windowClass))
            return;
    }

    g_hoveredSlot = -1;
    g_hoveredCloseButton = false;
    g_cardExitActive = true;
    g_cardExitSlot = slot;
    g_cardExitTarget = target;
    g_cardExitIdentity = std::move(targetIdentity);
    g_cardExitShouldCloseTarget = closeTarget;
    g_cardExitStart = FrameClockNow();
    g_cardExitProgress = 0.0f;
    g_cardExitDirection = (static_cast<ULONGLONG>(g_cardExitStart) & 1ULL) ? 1.0f : -1.0f;
    g_cardExitGridFade = IsGridLayout();
    if (g_cardExitGridFade)
    {
        g_panelTransitionFromW = g_runtimeSelectorWidth;
        g_panelTransitionFromH = g_runtimeSelectorHeight;
    }
    g_selectorAnimation = SelectorAnimationState::CardExit;
    g_selectorAnimationStart = g_cardExitStart;
    ApplyScenePresence(1.0f);
    UpdateSelectorControls();
}

static void CloseWindowForSlot(int slot)
{
    if (!IsSelectorActive())
        return;

    int groupIndex = ResolveGroupIndex(slot);
    if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()))
        return;

    HWND target = g_groups[groupIndex].representativeWindow;
    if (!target || !IsWindow(target))
        return;

    StartCardExitForSlot(slot, target, true);
}

static void PollSelectorWindowList()
{
    if (!IsSelectorActive() || g_cleanupInProgress || g_cardExitActive ||
        g_layoutTransitionActive || g_animActive || g_staticSelectionAnimating ||
        g_selectorAnimation == SelectorAnimationState::Closing ||
        g_selectorAnimation == SelectorAnimationState::SelectionExpansion)
        return;

    // With the event hooks active, rescan only when a window was shown,
    // hidden, destroyed or (un)cloaked. If the hooks failed to install, fall
    // back to scanning on every tick.
    if (g_windowListEventHook)
    {
        if (!InterlockedCompareExchange(&g_windowListDirty, 0, 1))
            return;
    }

    EnumWindows(EnumWindowsProc, 0);
    PruneUserWindowRegistry();

    for (int groupIndex = 0; groupIndex < static_cast<int>(g_groups.size()); ++groupIndex)
    {
        HWND hwnd = g_groups[groupIndex].representativeWindow;
        if (IsWindow(hwnd) && IsWindowVisible(hwnd) && !IsWindowPendingClose(hwnd))
            continue;

        // Work is deferred to a later tick; keep the flag set so it isn't lost.
        if (g_selectorAnimation != SelectorAnimationState::Open)
        {
            InterlockedExchange(&g_windowListDirty, 1);
            return;
        }

        for (int slot = 0; slot < GetCarouselSlotCount(); ++slot)
        {
            if (ResolveGroupIndex(slot) == groupIndex)
            {
                StartCardExitForSlot(slot, hwnd, false);
                InterlockedExchange(&g_windowListDirty, 1);
                return;
            }
        }

        HWND selectedWindow = g_selected >= 0 && g_selected < static_cast<int>(g_groups.size())
            ? g_groups[g_selected].representativeWindow : nullptr;
        std::vector<LayoutSnapshotEntry> layoutSnapshot = CaptureVisibleLayout();
        const int oldW = g_runtimeSelectorWidth, oldH = g_runtimeSelectorHeight;
        RefreshWindowList();
        BeginPanelTransition(oldW, oldH);
        UpdateSelectorLayoutForMonitor();
        ShiftSnapshot(layoutSnapshot, oldW, oldH);
        for (int i = 0; i < static_cast<int>(g_groups.size()); ++i)
        {
            if (g_groups[i].representativeWindow == selectedWindow)
            {
                g_selected = i;
                break;
            }
        }

        StartLayoutTransition(layoutSnapshot);
        UpdateSelectorControls();
        UpdateThumbnailSlots();
        RequestFrame();
        return;
    }

    bool hasNewWindow = false;
    for (const UserWindowInfo& item : g_userWindows)
    {
        if (!ShouldListWindow(item.hwnd))
            continue;

        bool listed = false;
        for (const AppGroup& group : g_groups)
        {
            if (group.representativeWindow == item.hwnd)
            {
                listed = true;
                break;
            }
        }
        if (!listed)
        {
            hasNewWindow = true;
            break;
        }
    }

    if (!hasNewWindow)
        return;

    HWND selectedWindow = g_selected >= 0 && g_selected < static_cast<int>(g_groups.size())
        ? g_groups[g_selected].representativeWindow : nullptr;
    std::vector<LayoutSnapshotEntry> layoutSnapshot = CaptureVisibleLayout();
    const int oldW = g_runtimeSelectorWidth, oldH = g_runtimeSelectorHeight;
    RefreshWindowList();
    BeginPanelTransition(oldW, oldH);
    UpdateSelectorLayoutForMonitor();
    ShiftSnapshot(layoutSnapshot, oldW, oldH);
    for (int i = 0; i < static_cast<int>(g_groups.size()); ++i)
    {
        if (g_groups[i].representativeWindow == selectedWindow)
        {
            g_selected = i;
            break;
        }
    }

    StartLayoutTransition(layoutSnapshot);
    UpdateSelectorControls();
    UpdateThumbnailSlots();
    RequestFrame();
}

static void DrawCardGlowAndBorderGDI(HDC hdc, const RECT& rect, int radius,
                                     bool selected)
{
    COLORREF bgCol = selected ? g_cardStyle.selectedCardBackground : g_cardStyle.cardBackground;
    COLORREF borderCol = selected ? g_cardStyle.selectedBorderColor : g_cardStyle.borderColor;

    HBRUSH bgBrush = CreateSolidBrush(bgCol);
    HPEN borderPen = CreatePen(PS_SOLID, selected ? 2 : 1, borderCol);

    if (bgBrush && borderPen)
    {
        HGDIOBJ oldBrush = SelectObject(hdc, bgBrush);
        if (oldBrush && oldBrush != HGDI_ERROR)
        {
            HGDIOBJ oldPen = SelectObject(hdc, borderPen);
            if (oldPen && oldPen != HGDI_ERROR)
            {
                RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, radius, radius);
                SelectObject(hdc, oldPen);
            }
            SelectObject(hdc, oldBrush);
        }
    }
    if (bgBrush)
        DeleteObject(bgBrush);
    if (borderPen)
        DeleteObject(borderPen);
}

static void PaintBottomShadowGDI(HDC hdc, const RECT& objectRect, int radius)
{
    if (!hdc)
        return;
    const COLORREF colors[] = { RGB(10, 10, 13), RGB(16, 16, 20), RGB(23, 23, 28) };
    for (int i = 0; i < 3; ++i)
    {
        int spread = ScaleLayoutPx(static_cast<float>(1 + i * 2));
        int offset = ScaleLayoutPx(static_cast<float>(1 + i * 2));
        int depth = ScaleLayoutPx(static_cast<float>(3 + i * 2));
        RECT shadow = { objectRect.left - spread,
                        objectRect.bottom - 1 + offset,
                        objectRect.right + spread,
                        objectRect.bottom + offset + depth };
        HBRUSH brush = CreateSolidBrush(colors[i]);
        if (!brush)
            continue;
        HGDIOBJ oldBrush = SelectObject(hdc, brush);
        if (!oldBrush || oldBrush == HGDI_ERROR)
        {
            DeleteObject(brush);
            continue;
        }
        HGDIOBJ nullPen = GetStockObject(NULL_PEN);
        HGDIOBJ oldPen = nullPen ? SelectObject(hdc, nullPen) : nullptr;
        if (oldPen && oldPen != HGDI_ERROR)
        {
            RoundRect(hdc, shadow.left, shadow.top, shadow.right, shadow.bottom,
                        radius + spread, radius + spread);
            SelectObject(hdc, oldPen);
        }
        SelectObject(hdc, oldBrush);
        DeleteObject(brush);
    }
}

// SOFT CARD SHADOWS

static float ShadowSigmaPx() { return static_cast<float>(ScaleLayoutPx(11.0f)); }
static float ShadowOffsetPx() { return static_cast<float>(ScaleLayoutPx(7.0f)); }
static float ShadowProfile(float distance, float sigma, float strength)
{
    return strength * 0.5f *
           static_cast<float>(std::erfc(distance / (sigma * 1.41421356f)));
}

static bool EnsureAlphaBlend()
{
    if (g_pAlphaBlend)
        return true;
    if (!g_msimg32Module)
        g_msimg32Module = LoadLibraryExW(L"msimg32.dll", nullptr,
                                         LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_msimg32Module)
        return false;
    g_pAlphaBlend = reinterpret_cast<AlphaBlendProc>(
        GetProcAddress(g_msimg32Module, "AlphaBlend"));
    return g_pAlphaBlend != nullptr;
}

static bool EnsureShadowSprite(HDC ref, int radius, int margin)
{
    if (g_shadowSprite.dc && g_shadowSprite.radius == radius &&
        g_shadowSprite.margin == margin)
        return true;
    ReleaseShadowSprite();

    const int size = 2 * (margin + radius) + 2;
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(ref, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits)
    {
        if (bitmap) DeleteObject(bitmap);
        return false;
    }
    HDC dc = CreateCompatibleDC(ref);
    if (!dc)
    {
        DeleteObject(bitmap);
        return false;
    }

    const float sigma = std::max(1.0f, static_cast<float>(margin) / 3.0f);
    const float center = static_cast<float>(size) * 0.5f;
    const float r = static_cast<float>(radius);
    DWORD* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            const float qx = fabsf(static_cast<float>(x) + 0.5f - center) - 1.0f;
            const float qy = fabsf(static_cast<float>(y) + 0.5f - center) - 1.0f;
            const float ox = std::max(qx, 0.0f);
            const float oy = std::max(qy, 0.0f);
            const float sd = sqrtf(ox * ox + oy * oy) +
                             std::min(std::max(qx, qy), 0.0f) - r;
            const float a = std::max(0.0f, std::min(1.0f, ShadowProfile(sd, sigma, 1.0f)));
            pixels[y * size + x] = static_cast<DWORD>(a * 255.0f + 0.5f) << 24;
        }
    }

    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    if (!oldBitmap || oldBitmap == HGDI_ERROR)
    {
        DeleteDC(dc);
        DeleteObject(bitmap);
        return false;
    }

    g_shadowSprite.dc = dc;
    g_shadowSprite.bitmap = bitmap;
    g_shadowSprite.oldBitmap = oldBitmap;
    g_shadowSprite.size = size;
    g_shadowSprite.margin = margin;
    g_shadowSprite.radius = radius;
    return true;
}

static void PaintCardShadowGDI(HDC hdc, const RECT& cardRect, int radius,
                               float strength)
{
    if (!hdc || strength <= 0.0f)
        return;
    const int margin = std::max(6, static_cast<int>(ShadowSigmaPx() * 3.0f));
    const int offsetY = static_cast<int>(ShadowOffsetPx());
    const int corner = margin + radius;

    const RECT outer = {
        cardRect.left - margin, cardRect.top + offsetY - margin,
        cardRect.right + margin, cardRect.bottom + offsetY + margin
    };
    const int w = outer.right - outer.left;
    const int h = outer.bottom - outer.top;
    if (!EnsureAlphaBlend() || w <= 2 * corner + 1 || h <= 2 * corner + 1 ||
        !EnsureShadowSprite(hdc, radius, margin))
    {
        PaintBottomShadowGDI(hdc, cardRect, radius);
        return;
    }

    const int s = g_shadowSprite.size;
    const int mid = s - 2 * corner;
    BLENDFUNCTION blend = {};
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = static_cast<BYTE>(
        std::max(0.0f, std::min(1.0f, strength)) * 255.0f + 0.5f);
    blend.AlphaFormat = AC_SRC_ALPHA;
    HDC src = g_shadowSprite.dc;
    auto blit = [&](int dx, int dy, int dw, int dh, int sx, int sy, int sw, int sh) {
        if (dw > 0 && dh > 0)
            g_pAlphaBlend(hdc, dx, dy, dw, dh, src, sx, sy, sw, sh, blend);
    };
    blit(outer.left, outer.top, corner, corner, 0, 0, corner, corner);
    blit(outer.right - corner, outer.top, corner, corner, s - corner, 0, corner, corner);
    blit(outer.left, outer.bottom - corner, corner, corner, 0, s - corner, corner, corner);
    blit(outer.right - corner, outer.bottom - corner, corner, corner,
         s - corner, s - corner, corner, corner);
    blit(outer.left + corner, outer.top, w - 2 * corner, corner,
         corner, 0, mid, corner);
    blit(outer.left + corner, outer.bottom - corner, w - 2 * corner, corner,
         corner, s - corner, mid, corner);
    blit(outer.left, outer.top + corner, corner, h - 2 * corner,
         0, corner, corner, mid);
    blit(outer.right - corner, outer.top + corner, corner, h - 2 * corner,
         s - corner, corner, corner, mid);
    blit(outer.left + corner, outer.top + corner, w - 2 * corner, h - 2 * corner,
         corner, corner, mid, mid);
}

static ID2D1Layer* AcquireD2DLayer(ID2D1Layer*& slot);

// Soft shadow sprite: a smooth Gaussian falloff computed per pixel around a
// minimal rounded card. It is drawn as a nine-slice, so one bitmap serves every
// card size and nothing is rebuilt while cards move or resize.
static float ShadowReachPx()
{
    return ceilf(2.6f * ShadowSigmaPx() + ShadowOffsetPx() + 2.0f);
}

static int ShadowCornerPx(float radius)
{
    return static_cast<int>(ceilf(ShadowReachPx() + radius + ShadowOffsetPx())) + 2;
}

// Signed distance from a point to a rounded rectangle (negative inside).
static float RoundedRectDistance(float x, float y, float left, float top,
                                 float right, float bottom, float radius)
{
    const float qx = fabsf(x - (left + right) * 0.5f) - (right - left) * 0.5f + radius;
    const float qy = fabsf(y - (top + bottom) * 0.5f) - (bottom - top) * 0.5f + radius;
    const float ox = std::max(qx, 0.0f);
    const float oy = std::max(qy, 0.0f);
    return sqrtf(ox * ox + oy * oy) + std::min(std::max(qx, qy), 0.0f) - radius;
}

static ID2D1Bitmap* GetShadowBitmap(float radius)
{
    const float pad = ShadowReachPx();
    for (const ShadowBitmap& entry : g_shadowBitmaps)
    {
        if (entry.bitmap && entry.pad == pad && entry.radius == radius)
            return entry.bitmap;
    }

    const int size = 2 * ShadowCornerPx(radius) + 2;
    const float sigma = ShadowSigmaPx();
    const float offsetY = ShadowOffsetPx();
    const float edge = static_cast<float>(size) - pad;
    std::vector<UINT32> pixels(static_cast<size_t>(size) * size, 0);
    for (int y = 0; y < size; ++y)
    {
        for (int x = 0; x < size; ++x)
        {
            const float px = x + 0.5f, py = y + 0.5f;
            // Nothing under the card: it is translucent.
            const float inCard = RoundedRectDistance(px, py, pad, pad, edge, edge, radius);
            const float outside = Clamp01(inCard + 0.5f);
            if (outside <= 0.0f)
                continue;
            const float d = RoundedRectDistance(px, py, pad, pad + offsetY,
                                                edge, edge + offsetY, radius);
            // Half-step noise hides the 8-bit bands in the long tail.
            const float noise = ((x * 7 + y * 13) % 16) / 16.0f - 0.5f;
            const float value = ShadowProfile(d, sigma, 1.0f) * outside * 255.0f + noise;
            const int alpha = std::max(0, std::min(255, static_cast<int>(value + 0.5f)));
            pixels[static_cast<size_t>(y) * size + x] = static_cast<UINT32>(alpha) << 24;
        }
    }

    ID2D1Bitmap* bitmap = nullptr;
    if (FAILED(g_d2dRenderTarget->CreateBitmap(
            D2D1::SizeU(size, size), pixels.data(), size * sizeof(UINT32),
            D2D1::BitmapProperties(D2D1::PixelFormat(
                DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
            &bitmap)))
        return nullptr;

    ShadowBitmap& slot = g_shadowBitmaps[g_shadowBitmapNext];
    g_shadowBitmapNext = (g_shadowBitmapNext + 1) % 8;
    if (slot.bitmap) slot.bitmap->Release();
    slot = ShadowBitmap{ pad, radius, bitmap };
    return bitmap;
}

static void PaintCardShadowD2D(const RECT& cardRect, float radius, float strength)
{
    if (!g_d2dRenderTarget || strength <= 0.0f)
        return;
    ID2D1Bitmap* bitmap = GetShadowBitmap(radius);
    if (!bitmap)
        return;

    const float pad = ShadowReachPx();
    const float corner = static_cast<float>(ShadowCornerPx(radius));
    const float size = corner * 2.0f + 2.0f;
    const float left = cardRect.left - pad, top = cardRect.top - pad;
    const float right = cardRect.right + pad, bottom = cardRect.bottom + pad;
    const float cx = std::min(corner, (right - left) * 0.5f);
    const float cy = std::min(corner, (bottom - top) * 0.5f);
    const float dx[4] = { left, left + cx, right - cx, right };
    const float dy[4] = { top, top + cy, bottom - cy, bottom };
    const float sx[4] = { 0.0f, cx, size - cx, size };
    const float sy[4] = { 0.0f, cy, size - cy, size };

    // Aliased edges keep the slices from showing seams where they meet.
    const D2D1_ANTIALIAS_MODE previous = g_d2dRenderTarget->GetAntialiasMode();
    g_d2dRenderTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);
    for (int row = 0; row < 3; ++row)
    {
        for (int column = 0; column < 3; ++column)
        {
            if (row == 1 && column == 1)
                continue;
            const D2D1_RECT_F dest = D2D1::RectF(dx[column], dy[row],
                                                 dx[column + 1], dy[row + 1]);
            const D2D1_RECT_F source = D2D1::RectF(sx[column], sy[row],
                                                   sx[column + 1], sy[row + 1]);
            g_d2dRenderTarget->DrawBitmap(bitmap, &dest, std::min(1.0f, strength),
                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &source);
        }
    }
    g_d2dRenderTarget->SetAntialiasMode(previous);
}

static void UnregisterThumbnailSlot(int slot)
{
    if (slot < 0 || slot >= kMaxCarouselSlots)
        return;
    if (g_thumbnailSlots[slot].thumbnail && g_dwmUnregisterThumbnail)
        g_dwmUnregisterThumbnail(g_thumbnailSlots[slot].thumbnail);
    g_thumbnailSlots[slot].thumbnail = nullptr;
    g_thumbnailSlots[slot].source = nullptr;
    g_thumbnailSlots[slot].sourceWidth = 0;
    g_thumbnailSlots[slot].sourceHeight = 0;
    g_thumbnailSlots[slot].lastDestination = {};
    g_thumbnailSlots[slot].lastSource = {};
    g_thumbnailSlots[slot].lastOpacity = 0;
    g_thumbnailSlots[slot].lastVisible = FALSE;
    g_thumbnailSlots[slot].hasProperties = false;
}

static void UnregisterAllThumbnails()
{
    for (int i = 0; i < kMaxCarouselSlots; ++i)
        UnregisterThumbnailSlot(i);
}

static void UpdateThumbnailProperties(int slot, const RECT& area, HWND source)
{
    if (slot < 0 || slot >= kMaxCarouselSlots ||
        !g_thumbnailSlots[slot].thumbnail || !source ||
        !g_dwmUpdateThumbnailProperties)
        return;

    ThumbnailSlot& slotState = g_thumbnailSlots[slot];
    int sourceWidth = slotState.sourceWidth;
    int sourceHeight = slotState.sourceHeight;
    if (slotState.source != source || sourceWidth <= 0 || sourceHeight <= 0)
    {
        sourceWidth = 0;
        sourceHeight = 0;
    }

    if (sourceWidth <= 0 || sourceHeight <= 0)
    {
    if (IsIconic(source))
    {
        WINDOWPLACEMENT wp = {};
        wp.length = sizeof(WINDOWPLACEMENT);
        if (GetWindowPlacement(source, &wp))
        {
            sourceWidth = wp.rcNormalPosition.right - wp.rcNormalPosition.left;
            sourceHeight = wp.rcNormalPosition.bottom - wp.rcNormalPosition.top;
        }
    }

    if (sourceWidth <= 0 || sourceHeight <= 0)
    {
        RECT sourceRect = {};
        GetClientRect(source, &sourceRect);
        sourceWidth = sourceRect.right - sourceRect.left;
        sourceHeight = sourceRect.bottom - sourceRect.top;
    }

    if (sourceWidth <= 0 || sourceHeight <= 0)
    {
        RECT windowRect = {};
        GetWindowRect(source, &windowRect);
        sourceWidth = windowRect.right - windowRect.left;
        sourceHeight = windowRect.bottom - windowRect.top;
    }

    if (sourceWidth <= 0 || sourceHeight <= 0)
    {
        sourceWidth = 1600;
        sourceHeight = 1000;
    }
    }
    slotState.sourceWidth = sourceWidth;
    slotState.sourceHeight = sourceHeight;

    DWM_THUMBNAIL_PROPERTIES properties = {};
    properties.dwFlags = kDwmTnpRectDestination | kDwmTnpOpacity |
                         kDwmTnpVisible;
    RECT destination = g_selectionExpansionActive
        ? area : ContainedRect(area, sourceWidth, sourceHeight);
    RECT viewport = { 0, 0, g_runtimeSelectorWidth, g_runtimeSelectorHeight };
    if (g_selectionExpansionActive &&
        g_selector && IsWindow(g_selector))
        GetClientRect(g_selector, &viewport);
    RECT clipped = {
        std::max(destination.left, viewport.left),
        std::max(destination.top, viewport.top),
        std::min(destination.right, viewport.right),
        std::min(destination.bottom, viewport.bottom)
    };
    bool visible = clipped.left < clipped.right && clipped.top < clipped.bottom;
    properties.rcDestination = clipped;
    if (!visible)
        properties.rcDestination = RECT{ 0, 0, 0, 0 };
    else
    {
        int destinationWidth = destination.right - destination.left;
        int destinationHeight = destination.bottom - destination.top;
        RECT sourceClip = {
            static_cast<LONG>((static_cast<long long>(clipped.left - destination.left) * sourceWidth) /
                              destinationWidth),
            static_cast<LONG>((static_cast<long long>(clipped.top - destination.top) * sourceHeight) /
                              destinationHeight),
            static_cast<LONG>((static_cast<long long>(clipped.right - destination.left) * sourceWidth) /
                              destinationWidth),
            static_cast<LONG>((static_cast<long long>(clipped.bottom - destination.top) * sourceHeight) /
                              destinationHeight)
        };
        sourceClip.left = std::max<LONG>(0, std::min<LONG>(sourceWidth, sourceClip.left));
        sourceClip.top = std::max<LONG>(0, std::min<LONG>(sourceHeight, sourceClip.top));
        sourceClip.right = std::max<LONG>(sourceClip.left + 1,
                                          std::min<LONG>(sourceWidth, sourceClip.right));
        sourceClip.bottom = std::max<LONG>(sourceClip.top + 1,
                                           std::min<LONG>(sourceHeight, sourceClip.bottom));
        properties.dwFlags |= kDwmTnpRectSource;
        properties.rcSource = sourceClip;
    }
    properties.fVisible = visible ? TRUE : FALSE;
    float thumbnailOpacity = g_sceneOpacity;
    if (g_cardExitActive && slot == g_cardExitSlot)
        thumbnailOpacity *= GetCardExitOpacity();
    properties.opacity = static_cast<BYTE>(std::max(0, std::min(255,
        static_cast<int>(roundf(thumbnailOpacity * 255.0f)))));

    bool unchanged = slotState.hasProperties &&
        slotState.lastVisible == properties.fVisible &&
        slotState.lastOpacity == properties.opacity &&
        std::memcmp(&slotState.lastDestination, &properties.rcDestination, sizeof(RECT)) == 0 &&
        std::memcmp(&slotState.lastSource, &properties.rcSource, sizeof(RECT)) == 0;
    if (unchanged)
        return;
    const HRESULT updateResult =
        g_dwmUpdateThumbnailProperties(slotState.thumbnail, &properties);
    if (FAILED(updateResult))
    {
        slotState.hasProperties = false;
        return;
    }
    slotState.lastDestination = properties.rcDestination;
    slotState.lastSource = properties.rcSource;
    slotState.lastOpacity = properties.opacity;
    slotState.lastVisible = properties.fVisible;
    slotState.hasProperties = true;
}

static double GetCachedRefreshPeriodMs()
{
    const double now = QpcNowMs();
    if (now >= g_refreshPeriodNextCheckMs)
    {
        double vblank = 0.0, period = 0.0;
        if (QueryVBlank(vblank, period))
            g_cachedRefreshPeriodMs = period;
        g_refreshPeriodNextCheckMs = now + 1000.0;
    }
    return g_cachedRefreshPeriodMs;
}

// When the Carousel moves, the same windows change slot. Move their live DWM
// thumbnails along instead of registering them again, which left a gap with
// only the icon showing. Returns true if any thumbnail changed slot.
static bool ReassignThumbnails(int slotCount)
{
    ThumbnailSlot previous[kMaxCarouselSlots];
    HWND wanted[kMaxCarouselSlots] = {};
    for (int i = 0; i < kMaxCarouselSlots; ++i)
    {
        previous[i] = g_thumbnailSlots[i];
        g_thumbnailSlots[i] = ThumbnailSlot{};
    }

    bool changed = false;
    // First keep the ones already in place, then move the rest.
    for (int slot = 0; slot < slotCount; ++slot)
    {
        const int index = ResolveGroupIndex(slot);
        wanted[slot] = index >= 0 ? g_groups[index].representativeWindow : nullptr;
        if (wanted[slot] && previous[slot].thumbnail &&
            previous[slot].source == wanted[slot])
        {
            g_thumbnailSlots[slot] = previous[slot];
            previous[slot] = ThumbnailSlot{};
        }
    }
    for (int slot = 0; slot < slotCount; ++slot)
    {
        if (!wanted[slot] || g_thumbnailSlots[slot].thumbnail)
            continue;
        for (int from = 0; from < kMaxCarouselSlots; ++from)
        {
            if (previous[from].thumbnail && previous[from].source == wanted[slot])
            {
                g_thumbnailSlots[slot] = previous[from];
                previous[from] = ThumbnailSlot{};
                changed = true;
                break;
            }
        }
    }
    // Windows that left the visible range.
    for (int i = 0; i < kMaxCarouselSlots; ++i)
    {
        if (previous[i].thumbnail && g_dwmUnregisterThumbnail)
        {
            g_dwmUnregisterThumbnail(previous[i].thumbnail);
            changed = true;
        }
    }
    return changed;
}

static void UpdateThumbnailSlots()
{
    if (!g_selector || !LoadDwmFunctions())
        return;

    int count = static_cast<int>(g_groups.size());
    if (count <= 0)
    {
        UnregisterAllThumbnails();
        g_thumbnailSlotCursor = 0;
        return;
    }

    const int slotCount = GetCarouselSlotCount();
    // Registration (DWM IPC) is budgeted per call, selected first, then
    // round-robin from a rotating cursor. Budget is generous enough to
    // repopulate a full carousel in ~2 frames; the important invariant is
    // below: a slot whose source window changed is unregistered IMMEDIATELY,
    // even if its re-registration is deferred. Leaving the old thumbnail
    // alive made DWM keep drawing the previous window at the old slot rect
    // (stale, overlapping previews in Carousel).
    // Property updates for already-registered slots run every frame but
    // no-op without IPC when destination/source/opacity are unchanged.
    bool slotsChanged = ReassignThumbnails(slotCount);
    int registersLeft = 4;
    const int selectedSlot = GetSelectedSlot();
    // Pass 0 visits only the selected slot; pass 1 sweeps round-robin from
    // the cursor. This guarantees the selected card registers first and
    // that deferred slots are not starved by the priority pass.
    for (int pass = 0; pass < 2 && registersLeft > 0; ++pass)
    {
        const int passCount = (pass == 0) ? 1 : slotCount;
        for (int drawIndex = 0; drawIndex < passCount && registersLeft > 0;
             ++drawIndex)
        {
            const int slot = (pass == 0)
                ? selectedSlot
                : (g_thumbnailSlotCursor + drawIndex) % slotCount;
            if (slot < 0 || slot >= slotCount)
                continue;
            int index = ResolveGroupIndex(slot);
            HWND source = (index >= 0) ? g_groups[index].representativeWindow : nullptr;
            if (!source || !IsWindow(source))
            {
                UnregisterThumbnailSlot(slot);
                continue;
            }
            if (g_thumbnailSlots[slot].source == source &&
                g_thumbnailSlots[slot].thumbnail)
                continue;

            UnregisterThumbnailSlot(slot);
            HTHUMBNAIL thumbnail = nullptr;
            if (SUCCEEDED(g_dwmRegisterThumbnail(g_selector, source, &thumbnail)))
            {
                g_thumbnailSlots[slot].thumbnail = thumbnail;
                g_thumbnailSlots[slot].source = source;
                if (g_dwmQueryThumbnailSourceSize)
                {
                    SIZE thumbnailSize = {};
                    if (SUCCEEDED(g_dwmQueryThumbnailSourceSize(
                            thumbnail, &thumbnailSize)) &&
                        thumbnailSize.cx > 0 && thumbnailSize.cy > 0)
                    {
                        g_thumbnailSlots[slot].sourceWidth = thumbnailSize.cx;
                        g_thumbnailSlots[slot].sourceHeight = thumbnailSize.cy;
                    }
                }
                --registersLeft;
                slotsChanged = true;
                if (pass == 1)
                    g_thumbnailSlotCursor = (slot + 1) % slotCount;
            }
        }
    }

    // While the Carousel slides, every destination changes each frame.
    // Pushing 7 DWM property updates at 120 fps onto a 60 Hz compositor
    // wastes IPC and makes DWM drop/coalesce updates irregularly, which
    // reads as judder. Throttle pushes to the refresh period; stale-slot
    // cleanup above still runs every call, and the final position is
    // pushed immediately once the slide ends (g_animActive goes false).
    const bool carouselAnimating = g_animActive && !IsGridLayout() &&
        !IsCompactAutomaticMode();
    const double propsNow = QpcNowMs();
    bool updateProperties = true;
    // A moved or new thumbnail must be placed now, or it shows on the wrong card.
    if (carouselAnimating && !slotsChanged && g_lastThumbnailPropsMs > 0.0)
    {
        const double interval = GetCachedRefreshPeriodMs() * 0.92;
        if (propsNow - g_lastThumbnailPropsMs < interval)
            updateProperties = false;
    }
    if (updateProperties)
        g_lastThumbnailPropsMs = propsNow;

    for (int slot = 0; slot < slotCount; ++slot)
    {
        int index = ResolveGroupIndex(slot);
        HWND source = (index >= 0) ? g_groups[index].representativeWindow : nullptr;
        if (!source || !IsWindow(source))
        {
            UnregisterThumbnailSlot(slot);
            continue;
        }
        if (!g_thumbnailSlots[slot].thumbnail ||
            g_thumbnailSlots[slot].source != source)
        {
            // Deferred re-registration must not leave a stale thumbnail
            // drawing the previous window: drop it now, register next frame.
            UnregisterThumbnailSlot(slot);
            continue;
        }
        if (!updateProperties)
            continue;

        RECT area = TransformSceneRect(GetSlotPreviewRect(slot));
        if (g_selectionExpansionActive)
        {
            if (slot == GetSelectedSlot())
                area = g_selectionExpansionRect;
            else
                area = RECT{ 0, 0, 0, 0 };
        }
        UpdateThumbnailProperties(slot, area, source);
    }

    for (int slot = slotCount; slot < kMaxCarouselSlots; ++slot)
        UnregisterThumbnailSlot(slot);
}

static void StopCarouselAnimation()
{
    g_staticSelectionAnimating = false;
    g_staticPreviousSelected = -1;
    g_animActive = false;
    g_animOffset = 0.0f;
    g_animStartOffset = 0.0f;
    g_animStartTime = 0.0;
    if (g_selector && IsWindow(g_selector))
    {
            KillTimer(g_selector, kTabRepeatTimerId);
        DisarmFramePump();
    }
    g_tabRepeatStarted = false;
    g_selectorAnimation = SelectorAnimationState::None;
    g_sceneScaleX = 1.0f;
    g_sceneScaleY = 1.0f;
    g_sceneOpacity = 1.0f;
    g_scenePresence = 1.0f;
    g_carouselSpread = 1.0f;
    g_cardSnapScale = 1.0f;
    g_cardExitActive = false;
    g_cardExitSlot = -1;
    g_cardExitTarget = nullptr;
    g_cardExitIdentity = {};
    g_cardExitShouldCloseTarget = false;
    g_cardExitGridFade = false;
    g_panelTransitionActive = false;
    g_panelTransitionFromW = 0;
    g_panelTransitionFromH = 0;
    g_layoutTransitions.clear();
    g_layoutTransitionActive = false;
}

static void StartSelectorClose(HWND target)
{
    if (!g_selector || !IsWindow(g_selector) ||
        g_selectorAnimation == SelectorAnimationState::Closing)
    {
        return;
    }
    g_cardExitActive = false;
    g_cardExitSlot = -1;
    g_cardExitTarget = nullptr;
    g_cardExitIdentity = {};
    g_cardExitShouldCloseTarget = false;
    g_cardExitGridFade = false;
    g_panelTransitionActive = false;
    g_panelTransitionFromW = 0;
    g_panelTransitionFromH = 0;
    g_pendingActivationTarget = target;
    g_closeStartPresence = g_scenePresence;
    g_selectorAnimation = SelectorAnimationState::Closing;
    g_selectorAnimationStart = FrameClockNow();
    RequestFrame();
}

static void ApplyScenePresence(float presence)
{
    if (g_animationStyle == AnimationStyle::Rct)
    {
        presence = Clamp01(presence);
        g_scenePresence = presence;
        const float c = 1.0f - presence;
        const float vertical = std::min(1.0f, c / 0.72f);
        const float horizontal = std::max(0.0f, (c - 0.72f) / 0.28f);
        g_sceneScaleY = 1.0f - 0.97f * vertical * vertical * vertical;
        g_sceneScaleX = 1.0f - 0.92f * horizontal * horizontal;
        g_sceneOpacity = presence;
        g_frostedBackdrop->SetOpacity(g_sceneOpacity);
        g_carouselSpread = 1.0f;
        return;
    }

    const bool bouncy = g_animationStyle == AnimationStyle::Bouncy;
    const bool cinematic = g_animationStyle == AnimationStyle::Cinematic;
    presence = (bouncy || cinematic) ? std::max(0.0f, presence) : Clamp01(presence);
    g_scenePresence = presence;
    const float startScale = bouncy ? 0.88f : (cinematic ? 0.86f : 0.92f);
    const float scale = startScale + (1.0f - startScale) * presence;
    g_sceneScaleX = scale;
    g_sceneScaleY = scale;
    g_sceneOpacity = cinematic
        ? EaseSmooth(std::min(1.0f, presence) / 0.38f)
        : EaseSmooth(std::min(1.0f, presence) / 0.45f);
    g_frostedBackdrop->SetOpacity(g_sceneOpacity);
    g_carouselSpread = 1.0f;
}

static float SpringResponseRaw(float t)
{
    const float zeta = 0.48f, omega = 32.0f, v0 = 14.0f, span = 0.30f;
    const float wd = omega * sqrtf(1.0f - zeta * zeta);
    const float tau = std::max(0.0f, t) * span;
    const float e = expf(-zeta * omega * tau) *
                    (cosf(wd * tau) + ((zeta * omega - v0) / wd) * sinf(wd * tau));
    return 1.0f - e;
}

static float SpringOvershoot(float t)
{
    if (t <= 0.0f)
        return 0.0f;
    if (t >= 1.0f)
        return 1.0f;
    const float endpoint = SpringResponseRaw(1.0f);
    return endpoint > 0.0f ? SpringResponseRaw(t) / endpoint : t;
}

static float OpenDurationMs()
{

    switch (g_animationStyle)
    {
    case AnimationStyle::Bouncy: return 380.0f;
    case AnimationStyle::Rct: return 320.0f;
    case AnimationStyle::Cinematic: return 260.0f;
    default: return 200.0f;
    }
}

static float CloseDurationMs()
{
    if (g_animationStyle == AnimationStyle::Rct) return 320.0f;
    if (g_animationStyle == AnimationStyle::Cinematic) return 220.0f;
    return 150.0f;
}

static float OpenPresenceAt(float t)
{
    switch (g_animationStyle)
    {
    case AnimationStyle::Bouncy: return SpringOvershoot(t);
    case AnimationStyle::Rct: return t;
    case AnimationStyle::Cinematic: return EaseOutBack(t, 1.15f);
    default: return EaseOutCubic(t);
    }
}

static float CloseRemainingAt(float t)
{
    if (g_animationStyle == AnimationStyle::Rct)
        return 1.0f - t;
    if (g_animationStyle == AnimationStyle::Linear)
        return 1.0f - EaseInCubic(t);
    if (g_animationStyle == AnimationStyle::Cinematic)
        return 1.0f - EaseInCubic(t);
    return 1.0f - EaseOutCubic(t);
}

static float GetCardExitProgress()
{
    return g_cardExitActive ? g_cardExitProgress : 0.0f;
}

static float GetCardExitOpacity()
{
    float t = GetCardExitProgress();
    if (IsGridLayout() && g_cardExitGridFade)
        return 1.0f - EaseSmooth(t); // gradual fade in place, no flight
    float fadeT = std::min(1.0f, t / 0.72f);
    float eased = fadeT * fadeT * (3.0f - 2.0f * fadeT);
    return 1.0f - eased;
}

static float GetCardExitOffsetY()
{
    if (!g_cardExitActive)
        return 0.0f;
    float t = GetCardExitProgress();
    return g_cardExitDirection * ScaleLayoutPx(250.0f) * t * t * t;
}

static bool IsSelectionExpansionActive()
{
    return g_selectionExpansionActive &&
           g_selectorAnimation == SelectorAnimationState::SelectionExpansion;
}
static RECT LerpRect(const RECT& a, const RECT& b, float t)
{
    RECT result = {};
    result.left = static_cast<LONG>(roundf(a.left + (b.left - a.left) * t));
    result.top = static_cast<LONG>(roundf(a.top + (b.top - a.top) * t));
    result.right = static_cast<LONG>(roundf(a.right + (b.right - a.right) * t));
    result.bottom = static_cast<LONG>(roundf(a.bottom + (b.bottom - a.bottom) * t));
    return result;
}

static float CalculateSelectionExpansionDurationMs()
{
    return 200.0f;
}

static void HideSelectorAndActivateWindow(HWND target, bool setPendingTarget)
{
    if (setPendingTarget)
        g_pendingActivationTarget = target;
    g_cleanupInProgress = true;
    DestroySelector();
    g_state = SelectorState::Idle;
    g_cleanupInProgress = false;
    CleanupKeyboardState();
    ActivateWindow(target);
}

static void StartSelectionExpansion(HWND target)
{
    if (!target || !IsWindow(target) || !g_selector ||
        !IsWindow(g_selector) || g_selectionExpansionActive)
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }

    // Minimized windows have no live frame to expand into; activate directly.
    if (IsIconic(target))
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }
    HMONITOR monitor = MonitorFromWindow(target, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo))
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }
    RECT selectorRect = {};
    if (!GetWindowRect(g_selector, &selectorRect))
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }
    POINT selectorClientOrigin = { 0, 0 };
    if (!ClientToScreen(g_selector, &selectorClientOrigin))
    {
        selectorClientOrigin.x = selectorRect.left;
        selectorClientOrigin.y = selectorRect.top;
    }
    const int selectedSlot = GetSelectedSlot();
    const RECT preview = TransformSceneRect(GetSlotPreviewRect(selectedSlot));
    RECT targetWindowRect = {};
    if (!GetWindowRect(target, &targetWindowRect))
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }
    if (!IsIconic(target) && LoadDwmFunctions() && g_dwmGetWindowAttribute)
    {
        RECT visibleFrame = {};
        if (SUCCEEDED(g_dwmGetWindowAttribute(
                target, kDwmWaExtendedFrameBounds,
                &visibleFrame, sizeof(visibleFrame))) &&
            visibleFrame.left < visibleFrame.right &&
            visibleFrame.top < visibleFrame.bottom)
        {
            targetWindowRect = visibleFrame;
        }
    }
    RECT expansionSourceRect = preview;
    if (selectedSlot >= 0 && selectedSlot < kMaxCarouselSlots)
    {
        const ThumbnailSlot& previewThumbnail = g_thumbnailSlots[selectedSlot];
        if (previewThumbnail.sourceWidth > 0 && previewThumbnail.sourceHeight > 0)
        {
            expansionSourceRect = ContainedRect(
                preview, previewThumbnail.sourceWidth, previewThumbnail.sourceHeight);
        }
    }
    RECT work = monitorInfo.rcWork;
    const int workWidth = work.right - work.left;
    const int workHeight = work.bottom - work.top;
    if (workWidth <= 0 || workHeight <= 0 ||
        expansionSourceRect.right <= expansionSourceRect.left ||
        expansionSourceRect.bottom <= expansionSourceRect.top)
    {
        HideSelectorAndActivateWindow(target, true);
        return;
    }
    g_selectionExpansionActive = true;
    g_selectionExpansionFinishPending = false;
    g_selectionActivationRequested = false;
    g_selectionActivationRequestTick = 0;
    g_selectionTargetReadyTick = 0;
    g_selectionExpansionTarget = target;
    g_selectionExpansionWorkRect = work;
    g_selectionExpansionSceneOffset = POINT{
        selectorClientOrigin.x - work.left, selectorClientOrigin.y - work.top };
    g_selectionExpansionStartRect = RECT{
        selectorClientOrigin.x + expansionSourceRect.left - work.left,
        selectorClientOrigin.y + expansionSourceRect.top - work.top,
        selectorClientOrigin.x + expansionSourceRect.right - work.left,
        selectorClientOrigin.y + expansionSourceRect.bottom - work.top };
    g_selectionExpansionDestinationRect = RECT{
        targetWindowRect.left - work.left,
        targetWindowRect.top - work.top,
        targetWindowRect.right - work.left,
        targetWindowRect.bottom - work.top };
    g_selectionExpansionRect = g_selectionExpansionStartRect;
    g_selectionExpansionProgress = 0.0f;
    g_pendingActivationTarget = target;
    InterlockedExchange(&g_selectionTransitionActive, 1);
    g_uiTabDown = false;
    g_tabRepeatStarted = false;
    KillTimer(g_selector, kTabRepeatTimerId);
    ClearCompositionSurface();
    g_frostedBackdrop->Hide();
    // Keep DWM glass enabled so the selector remains transparent during expansion.
    g_backgroundSpotlightActive = false;
    UiSetInteractive(false);
    g_selectorAnimation = SelectorAnimationState::SelectionExpansion;
    SetWindowPos(g_selector, HWND_TOPMOST, work.left, work.top,
                 workWidth, workHeight, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    RECT clientAfterResize = {};
    POINT clientAfterOrigin = { 0, 0 };
    if (GetClientRect(g_selector, &clientAfterResize) &&
        ClientToScreen(g_selector, &clientAfterOrigin))
    {
        g_selectionExpansionWorkRect = RECT{
            0, 0, clientAfterResize.right, clientAfterResize.bottom };
        g_selectionExpansionSceneOffset = POINT{
            selectorClientOrigin.x - clientAfterOrigin.x,
            selectorClientOrigin.y - clientAfterOrigin.y };
        g_selectionExpansionStartRect = RECT{
            selectorClientOrigin.x + expansionSourceRect.left - clientAfterOrigin.x,
            selectorClientOrigin.y + expansionSourceRect.top - clientAfterOrigin.y,
            selectorClientOrigin.x + expansionSourceRect.right - clientAfterOrigin.x,
            selectorClientOrigin.y + expansionSourceRect.bottom - clientAfterOrigin.y };
        g_selectionExpansionDestinationRect = RECT{
            targetWindowRect.left - clientAfterOrigin.x,
            targetWindowRect.top - clientAfterOrigin.y,
            targetWindowRect.right - clientAfterOrigin.x,
            targetWindowRect.bottom - clientAfterOrigin.y };
        g_selectionExpansionRect = g_selectionExpansionStartRect;
    }

    g_selectionExpansionDurationMs = CalculateSelectionExpansionDurationMs();
    g_selectionExpansionStart = FrameClockNow();
    UpdateSelectorSurfaceTransform();
    UpdateThumbnailSlots();
    RequestFrame();
}
static void UpdateSelectionExpansion()
{
    if (!IsSelectionExpansionActive())
        return;
    if (!g_selectionExpansionFinishPending)
    {
        const float raw = ElapsedFraction(g_selectionExpansionStart,
                                           g_selectionExpansionDurationMs);
        const float eased = raw * raw * (3.0f - 2.0f * raw);
        g_selectionExpansionProgress = eased;
        g_selectionExpansionRect = LerpRect(g_selectionExpansionStartRect,
                                             g_selectionExpansionDestinationRect,
                                             eased);
        UpdateThumbnailSlots();
        if (raw >= 1.0f)
        {
            g_selectionExpansionFinishPending = true;
        }
    }
    else
    {
        HWND target = g_selectionExpansionTarget;
        if (!g_selectionActivationRequested)
        {

            g_selectionActivationRequested = true;
            ActivateWindow(target);
        }
        if (!g_selectionActivationRequestTick)
            g_selectionActivationRequestTick = GetTickCount64();

        const ULONGLONG now = GetTickCount64();
        const ULONGLONG activationWaitMs =
            now - g_selectionActivationRequestTick;
        const bool targetReady = target && IsWindow(target) &&
            !IsIconic(target) && GetForegroundWindow() == target;
        if (targetReady)
        {
            if (!g_selectionTargetReadyTick)
            {
    
                g_selectionTargetReadyTick = now;
            }
        }
        else
        {
            g_selectionTargetReadyTick = 0;
        }
        const ULONGLONG settleMs = 20;
        const bool targetFrameSettled = targetReady &&
            g_selectionTargetReadyTick &&
            now - g_selectionTargetReadyTick >= settleMs;
        const bool activationTimedOut =
            activationWaitMs >= kSelectionActivationWaitMaxMs;
        if (!targetFrameSettled && !activationTimedOut)
        {
            UpdateThumbnailSlots();
            UpdateSelectorSurfaceTransform();
            UpdateSelectorControls();
            return;
        }
        g_selectionExpansionActive = false;
        g_selectionActivationRequested = false;
        g_selectionActivationRequestTick = 0;
        g_selectionTargetReadyTick = 0;
        InterlockedExchange(&g_selectionTransitionActive, 0);
        g_selectionExpansionTarget = nullptr;
        g_pendingActivationTarget = nullptr;
        g_selectorAnimation = SelectorAnimationState::None;
        g_cleanupInProgress = true;
        DestroySelector();
        g_state = SelectorState::Idle;
        g_cleanupInProgress = false;
        CleanupKeyboardState();
        return;
    }
    UpdateSelectorSurfaceTransform();
    UpdateSelectorControls();
}

static void UpdateSelectorMotion()
{
    if (!g_selector || !IsWindow(g_selector))
        return;
    if (g_layoutTransitionActive)
    {
        bool anyActive = false;
        for (const LayoutTransitionEntry& entry : g_layoutTransitions)
        {
            if (ElapsedFraction(entry.start, AnimationDuration(kLayoutTransitionDurationMs)) < 1.0f)
            {
                anyActive = true;
                break;
            }
        }
        if (!anyActive)
        {
            g_layoutTransitions.clear();
            g_layoutTransitionActive = false;
        }
    }
    if (g_panelTransitionActive &&
        ElapsedFraction(g_panelTransitionStart,
                        AnimationDuration(kLayoutTransitionDurationMs)) >= 1.0f)
    {
        g_panelTransitionActive = false;
        g_panelTransitionFromW = 0;
        g_panelTransitionFromH = 0;
        UpdateSelectorLayoutForMonitor(); // settle at the exact new size
        InvalidateRect(g_selector, nullptr, FALSE);
        UpdateSelectorControls();
    }
    if (g_selectorAnimation == SelectorAnimationState::Open && !g_animActive &&
        !g_layoutTransitionActive && !g_panelTransitionActive)
        return;
    if (g_selectorAnimation == SelectorAnimationState::SelectionExpansion)
    {
        UpdateSelectionExpansion();
        return;
    }
    if (g_selectorAnimation == SelectorAnimationState::CardExit)
    {
        g_cardExitProgress = ElapsedFraction(g_cardExitStart, AnimationDuration(360.0f));
        if (g_cardExitProgress >= 1.0f)
        {
            HWND target = g_cardExitTarget;
            const bool closeTarget = g_cardExitShouldCloseTarget;
            UserWindowInfo targetIdentity = std::move(g_cardExitIdentity);
            g_cardExitIdentity = {};
            g_cardExitActive = false;
            g_cardExitProgress = 0.0f;
            g_cardExitSlot = -1;
            g_cardExitTarget = nullptr;
            g_cardExitShouldCloseTarget = false;
            g_selectorAnimation = SelectorAnimationState::Open;
            const bool targetIdentityCurrent = closeTarget && target &&
                targetIdentity.hwnd == target &&
                IsUserWindowIdentityCurrent(targetIdentity);
            if (targetIdentityCurrent && PostMessageW(target, WM_CLOSE, 0, 0))
                MarkWindowPendingClose(targetIdentity);
            for (size_t i = 0; i < g_userWindows.size(); ++i)
            {
                const UserWindowInfo& item = g_userWindows[i];
                if (item.hwnd == target && item.processId == targetIdentity.processId &&
                    item.threadId == targetIdentity.threadId &&
                    item.windowClass == targetIdentity.windowClass &&
                    SameProcessCreationTime(item.processCreationTime,
                                            targetIdentity.processCreationTime))
                {
                    g_userWindows.erase(g_userWindows.begin() + i);
                    break;
                }
            }
            // Grid: capture the layout (including the faded card's cell)
            // before the list changes, so the rest can slide from there.
            std::vector<LayoutSnapshotEntry> layoutSnapshot =
                CaptureVisibleLayout();
            const bool wasGridFade = IsGridLayout() && g_cardExitGridFade;
            const int panelOldW = g_panelTransitionFromW;
            const int panelOldH = g_panelTransitionFromH;
            g_cardExitGridFade = false;
            RefreshWindowList();
            if (wasGridFade)
                BeginPanelTransition(panelOldW, panelOldH);
            UpdateSelectorLayoutForMonitor();
            if (wasGridFade)
                ShiftSnapshot(layoutSnapshot, panelOldW, panelOldH);
            if (g_groups.empty())
            {
                LeaveActiveState(SelectorState::Canceling);
                StartSelectorClose(nullptr);
                return;
            }
            if (g_selected >= static_cast<int>(g_groups.size()))
                g_selected = static_cast<int>(g_groups.size()) - 1;

            g_hoveredSlot = -1;
            g_hoveredCloseButton = false;
            StartLayoutTransition(layoutSnapshot);
            UpdateSelectorControls();
            return;
        }
        UpdateSelectorControls();
        return;
    }
    if (g_selectorAnimation == SelectorAnimationState::Opening)
    {
        const float t = ElapsedFraction(g_selectorAnimationStart,
                                        AnimationDuration(OpenDurationMs()));
        ApplyScenePresence(OpenPresenceAt(t));
        if (t >= 1.0f)
        {
            ApplyScenePresence(1.0f);
            g_selectorAnimation = SelectorAnimationState::Open;
        }
    }
    else if (g_selectorAnimation == SelectorAnimationState::SelectionChange)
    {
        ApplyScenePresence(1.0f);
        if (ElapsedFraction(g_selectorAnimationStart,
                            CardNavigationDuration()) >= 1.0f)
            g_selectorAnimation = SelectorAnimationState::Open;
    }
    else if (g_selectorAnimation == SelectorAnimationState::Closing)
    {
        const float t = ElapsedFraction(g_selectorAnimationStart,
                                        AnimationDuration(CloseDurationMs()));
        ApplyScenePresence(g_closeStartPresence * CloseRemainingAt(t));
        if (t >= 1.0f)
        {
            HWND target = g_pendingActivationTarget;
            g_pendingActivationTarget = nullptr;
            g_sceneScaleX = 1.0f;
            g_sceneScaleY = 1.0f;
            g_selectorAnimation = SelectorAnimationState::None;

            HWND foregroundBeforeRestore = GetForegroundWindow();
            if (target && IsWindow(target) && foregroundBeforeRestore != target)
                SetForegroundWindow(target);
            const HWND foregroundAfterRestore = GetForegroundWindow();
            const bool restoredBeforeHide = target && IsWindow(target) &&
                foregroundAfterRestore == target;

            g_cleanupInProgress = true;
            DestroySelector();

            g_state = SelectorState::Idle;
            g_cleanupInProgress = false;
            CleanupKeyboardState();
            if (!restoredBeforeHide || GetForegroundWindow() != target)
                ActivateWindow(target);
            return;
        }
    }
    UpdateSelectorSurfaceTransform();
    UpdateSelectorControls();
}

static void UpdateSelectorControls()
{
    if (!g_selector || !IsWindow(g_selector))
        return;

    CreateUiFonts();
    RequestFrame();
}

// FRAME PUMP
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

static HANDLE g_frameTimer = nullptr;
static bool g_framePumpArmed = false;
static bool g_frameDirty = false;
static double g_lastSampleMs = 0.0;
static double g_lastWakeMs = 0.0;
// Cached vblank phase: DwmGetCompositionTimingInfo is an IPC and was being
// issued every frame just to schedule the next wake.
static double g_vblankBaseMs = 0.0;
static double g_vblankPeriodMs = 0.0;
static double g_vblankNextCheckMs = 0.0;

static bool InitFramePump()
{
    if (g_frameTimer)
        return true;
    g_frameTimer = CreateWaitableTimerExW(nullptr, nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!g_frameTimer)
        g_frameTimer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
    QpcNowMs();
    return g_frameTimer != nullptr;
}

static void ShutdownFramePump()
{
    DisarmFramePump();
    if (g_frameTimer)
    {
        CloseHandle(g_frameTimer);
        g_frameTimer = nullptr;
    }
}

static bool QueryVBlank(double& vblankMs, double& periodMs)
{
    // Sample DWM timing at most once a second and extrapolate the vblank
    // phase in between. Querying on every frame cost an IPC per frame and
    // let its latency jitter the wake schedule on busy systems.
    const double now = QpcNowMs();
    if (now >= g_vblankNextCheckMs || g_vblankPeriodMs <= 0.0)
    {
        g_vblankNextCheckMs = now + 1000.0;
        if (!g_dwmTimingResolved)
        {
            g_dwmTimingResolved = true;
            if (LoadDwmFunctions() && g_dwmApi)
                g_dwmGetCompositionTimingInfo =
                    reinterpret_cast<DwmGetCompositionTimingInfoFn>(
                        GetProcAddress(g_dwmApi, "DwmGetCompositionTimingInfo"));
        }
        if (g_dwmGetCompositionTimingInfo)
        {
            DWM_TIMING_INFO info = {};
            info.cbSize = sizeof(info);
            if (SUCCEEDED(g_dwmGetCompositionTimingInfo(nullptr, &info)) &&
                info.qpcVBlank != 0)
            {
                const double toMs = 1000.0 / static_cast<double>(
                    g_qpcFrequency > 0 ? g_qpcFrequency : 1);
                const double period =
                    static_cast<double>(info.qpcRefreshPeriod) * toMs;
                if (period > 3.0 && period < 40.0)
                {
                    g_vblankPeriodMs = period;
                    g_vblankBaseMs = static_cast<double>(info.qpcVBlank) * toMs;
                }
            }
        }
    }
    if (g_vblankPeriodMs <= 0.0)
        return false;
    periodMs = g_vblankPeriodMs;
    const double periods = floor((now - g_vblankBaseMs) / periodMs);
    vblankMs = g_vblankBaseMs + periods * periodMs;
    return true;
}

static int EffectiveFps()
{
    return std::max(1, g_effectiveFps);
}

static bool SceneIsAnimating();

static bool PerfDegraded()
{
    // Only while something moves, so a resting frame is always full quality.
    return g_perfDegraded && QpcNowMs() < g_perfDegradedUntilMs &&
           SceneIsAnimating();
}

// Feed one measured paint duration into the load estimate. Three consecutive
// over-budget paints step the served rate down (never below 40, never above
// the configured target); forty consecutive comfortable paints step it back
// up. The paint-cost EMA also drives how early the pump wakes before vblank.
static void NotePaintDuration(double paintMs)
{
    if (!(paintMs >= 0.0) || paintMs > 1000.0)
        return;
    // Learn typical cost quickly at first, then smooth out spikes.
    const double alpha = g_frameStats.frames < 8 ? 0.35 : 0.12;
    g_paintCostEmaMs = g_paintCostEmaMs * (1.0 - alpha) + paintMs * alpha;

    // Even a 60 fps budget is being overrun: shed optional paint work
    // for a short window instead of dropping the frame rate further.
    if (paintMs > 1000.0 / 60.0)
    {
        g_perfDegraded = true;
        g_perfDegradedUntilMs = QpcNowMs() + 1500.0;
    }

    const double budgetMs = 1000.0 / static_cast<double>(EffectiveFps());
    if (paintMs > budgetMs)
    {
        ++g_overBudgetStreak;
        g_underBudgetStreak = 0;
    }
    else
    {
        ++g_underBudgetStreak;
        g_overBudgetStreak = 0;
    }

    const int floorFps = std::min(g_animationFps, kMinEffectiveFps);
    if (g_overBudgetStreak >= 3 && g_effectiveFps > floorFps)
    {
        g_effectiveFps = std::max(floorFps, g_effectiveFps / 2);
        g_overBudgetStreak = 0;
        g_underBudgetStreak = 0;
    }
    else if (g_underBudgetStreak >= 24 && g_effectiveFps < g_animationFps)
    {
        // Step back up one rung at a time toward the configured target.
        const int doubled = g_effectiveFps * 2;
        g_effectiveFps = std::min(g_animationFps, std::max(g_effectiveFps + 1, doubled));
        g_underBudgetStreak = 0;
    }
}

// Learn the total cost of a RunFrame (motion, thumbnails, controls, paint).
// The wake lead in NextSampleTimeMs uses this, not paint alone: waking only
// one paint-duration early still delivered frames after the vblank whenever
// thumbnail IPC or motion pushed the total past the lead.
static void NoteFrameWorkDuration(double workMs)
{
    if (!(workMs >= 0.0) || workMs > 1000.0)
        return;
    const double alpha = g_frameStats.frames < 8 ? 0.35 : 0.12;
    g_frameWorkEmaMs = g_frameWorkEmaMs * (1.0 - alpha) + workMs * alpha;
}

static double NextSampleTimeMs(double now, double* wakeMs)
{
    double vblank = 0.0, period = 0.0;
    if (QueryVBlank(vblank, period))
    {
        const double refreshHz = 1000.0 / period;
        const int step = std::max(1, static_cast<int>(
            floor(refreshHz / static_cast<double>(EffectiveFps()) + 0.5)));
        const double minimum = std::max(now + 1.0,
            g_lastSampleMs + (static_cast<double>(step) - 0.5) * period);
        const double sample = vblank + ceil((minimum - vblank) / period) * period;
        if (wakeMs)
        {
            // Wake early enough to finish the whole frame before the target
            // vblank. Lead time follows the learned total frame work
            // (motion + thumbnails + paint), clamped to [1, 8] ms and never
            // more than half the refresh period. Waking by paint cost alone
            // delivered late whenever thumbnail IPC pushed the total past
            // the lead, which showed as judder under video playback.
            const double workMs = std::max(g_frameWorkEmaMs, g_paintCostEmaMs);
            double leadMs = std::max(1.0, std::min(12.0, workMs + 1.0));
            leadMs = std::min(leadMs, period * 0.75);
            *wakeMs = std::max(now, sample - leadMs);
        }
        return sample;
    }
    const double interval = 1000.0 / static_cast<double>(EffectiveFps());
    if (wakeMs)
        *wakeMs = std::max(now, g_lastWakeMs + interval);
    return now;
}

static void InvalidateSelectorForFrame()
{
    InvalidateRect(g_selector, nullptr, FALSE);
}

static void ArmFramePump()
{
    if (g_framePumpArmed || !g_selector)
        return;
    const double now = QpcNowMs();
    double wake = now;
    NextSampleTimeMs(now, &wake);
    const double delay = std::max(0.0, wake - now);
    g_framePumpArmed = true;
    if (g_frameTimer)
    {
        LARGE_INTEGER due = {};
        due.QuadPart = -static_cast<LONGLONG>(delay * 10000.0);
        if (SetWaitableTimer(g_frameTimer, &due, 0, nullptr, nullptr, FALSE))
            return;
    }
    if (!SetTimer(g_selector, kSelectorMotionTimerId,
                  std::max<UINT>(1, static_cast<UINT>(delay)), nullptr))
        Wh_Log(L"SetTimer selector motion failed: %lu", GetLastError());
}

static void DisarmFramePump()
{
    g_framePumpArmed = false;
    g_frameDirty = false;
    if (g_frameTimer)
        CancelWaitableTimer(g_frameTimer);
    if (g_selector && IsWindow(g_selector))
        KillTimer(g_selector, kSelectorMotionTimerId);
}

static void RequestFrame()
{
    if (!g_selector || !IsWindowVisible(g_selector))
        return;
    g_frameDirty = true;
    if (!g_inFrame && !g_framePumpArmed)
        ArmFramePump();
}

static bool SceneIsAnimating()
{
    return g_panelTransitionActive || g_animActive || g_staticSelectionAnimating || g_layoutTransitionActive ||
           g_frameAnimating ||
           g_selectorAnimation == SelectorAnimationState::Opening ||
           g_selectorAnimation == SelectorAnimationState::SelectionChange ||
           g_selectorAnimation == SelectorAnimationState::CardExit ||
           g_selectorAnimation == SelectorAnimationState::SelectionExpansion ||
           g_selectorAnimation == SelectorAnimationState::Closing;
}

// While opening or closing, the compositor scales and fades the drawn panel,
// so there is nothing to draw again unless the content itself changed.
static bool OnlyScenePresenceChanged()
{
    static int lastSelected = -1, lastHovered = -1, lastCount = -1;
    static bool lastClose = false;
    const int count = static_cast<int>(g_groups.size());
    const bool same = lastSelected == g_selected && lastHovered == g_hoveredSlot &&
        lastClose == g_hoveredCloseButton && lastCount == count;
    lastSelected = g_selected;
    lastHovered = g_hoveredSlot;
    lastClose = g_hoveredCloseButton;
    lastCount = count;
    return same && !g_animActive && !g_staticSelectionAnimating &&
        !g_layoutTransitionActive && !g_frameAnimating && !g_cardExitActive &&
        (g_selectorAnimation == SelectorAnimationState::Opening ||
         g_selectorAnimation == SelectorAnimationState::Closing);
}

static void RunFrame()
{
    if (!g_framePumpArmed)
        return;
    g_framePumpArmed = false;
    if (!g_selector || !IsWindow(g_selector) || !IsWindowVisible(g_selector))
    {
        g_frameDirty = false;
        return;
    }

    const double frameStartMs = QpcNowMs();
    const double now = frameStartMs;
    g_lastWakeMs = now;
    // The vblank sample only schedules the *next* wake (via g_lastSampleMs
    // inside NextSampleTimeMs). Animation progress below reads real QPC
    // time through FrameClockNow(), never this theoretical sample.
    g_frameTimeMs = NextSampleTimeMs(now, nullptr);
    g_lastSampleMs = g_frameTimeMs;

    g_inFrame = true;
    UpdateSelectorMotion();
    if (g_selector && IsWindow(g_selector))
        UpdateCarouselAnimation(g_selector);
    g_inFrame = false;

    if (!g_selector || !IsWindow(g_selector) || !IsWindowVisible(g_selector))
    {
        g_frameDirty = false;
        return;
    }

    if (g_frameDirty)
    {
        g_frameDirty = false;
        UpdateThumbnailSlots();
        if (!OnlyScenePresenceChanged())
        {
            InvalidateSelectorForFrame();
            UpdateWindow(g_selector);
        }
    }

    NoteFrameWorkDuration(QpcNowMs() - frameStartMs);

    if (IsSelectionExpansionActive())
    {
        g_frostedBackdrop->Hide();
    }
    else if (g_frostedBackdrop->IsReady())
    {
        g_frostedBackdrop->SetOpacity(g_sceneOpacity);
        g_frostedBackdrop->SyncGeometry(
            g_selector,
            GetSelectorCornerRadiusPx(g_runtimeSelectorWidth,
                                      g_runtimeSelectorHeight));
    }

    if (SceneIsAnimating() || g_frameDirty)
        ArmFramePump();
}

static void EnsureIconBitmap(int groupIndex)
{
    if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()))
        return;
    if (!g_d2dRenderTarget)
        return;
    if (g_groups[groupIndex].icon && !g_groups[groupIndex].iconBitmap)
        g_groups[groupIndex].iconBitmap = CreateD2DBitmapFromHIcon(
            g_d2dRenderTarget, g_groups[groupIndex].icon);
}

static ID2D1LinearGradientBrush* EnsureSurfaceGradientBrush(int groupIndex,
                                                            bool selected)
{
    if (groupIndex < 0 || groupIndex >= static_cast<int>(g_groups.size()) ||
        !g_d2dRenderTarget)
        return nullptr;

    AppGroup& group = g_groups[groupIndex];
    ID2D1LinearGradientBrush*& brush = selected
        ? group.surfaceBrushSelected : group.surfaceBrushNormal;
    if (brush)
        return brush;

    COLORREF cardColor = selected ? g_cardSelectedColor : g_cardNormalColor;
    D2D1_COLOR_F base = D2D1::ColorF(
        GetRValue(cardColor) / 255.0f,
        GetGValue(cardColor) / 255.0f,
        GetBValue(cardColor) / 255.0f,
        kCardSurfaceOpacity);
    D2D1_COLOR_F edge = base;
    D2D1_COLOR_F soft =
        AddMediaAccent(base, group.mediaAccent, selected ? 0.145f : 0.115f);
    D2D1_COLOR_F center =
        AddMediaAccent(base, group.mediaAccent, selected ? 0.300f : 0.235f);

    D2D1_GRADIENT_STOP stops[5] = {};
    stops[0].position = 0.0f;
    stops[0].color = edge;
    stops[1].position = 0.22f;
    stops[1].color = soft;
    stops[2].position = 0.50f;
    stops[2].color = center;
    stops[3].position = 0.78f;
    stops[3].color = soft;
    stops[4].position = 1.0f;
    stops[4].color = edge;

    ID2D1GradientStopCollection* stopCollection = nullptr;
    HRESULT hr = g_d2dRenderTarget->CreateGradientStopCollection(
        stops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &stopCollection);
    if (FAILED(hr) || !stopCollection)
        return nullptr;

    D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES properties = {};
    properties.startPoint = D2D1::Point2F(0.0f, 0.5f);
    properties.endPoint = D2D1::Point2F(1.0f, 0.5f);
    hr = g_d2dRenderTarget->CreateLinearGradientBrush(
        properties, stopCollection, &brush);
    stopCollection->Release();
    return SUCCEEDED(hr) ? brush : nullptr;
}

static ID2D1RadialGradientBrush* EnsureCloseAccentBrush()
{
    if (g_closeAccentBrush || !g_d2dRenderTarget)
        return g_closeAccentBrush;

    D2D1_GRADIENT_STOP stops[3] = {};
    stops[0].position = 0.0f;
    stops[0].color = D2D1::ColorF(0.48f, 0.055f, 0.065f, 0.42f);
    stops[1].position = 0.38f;
    stops[1].color = D2D1::ColorF(0.30f, 0.030f, 0.040f, 0.20f);
    stops[2].position = 1.0f;
    stops[2].color = D2D1::ColorF(0.18f, 0.015f, 0.020f, 0.0f);

    ID2D1GradientStopCollection* stopCollection = nullptr;
    HRESULT hr = g_d2dRenderTarget->CreateGradientStopCollection(
        stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &stopCollection);
    if (FAILED(hr) || !stopCollection)
        return nullptr;

    D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES properties = {};
    properties.center = D2D1::Point2F(0.5f, 0.5f);
    properties.gradientOriginOffset = D2D1::Point2F(0.0f, 0.0f);
    properties.radiusX = 1.0f;
    properties.radiusY = 1.0f;
    hr = g_d2dRenderTarget->CreateRadialGradientBrush(
        properties, stopCollection, &g_closeAccentBrush);
    stopCollection->Release();
    return SUCCEEDED(hr) ? g_closeAccentBrush : nullptr;
}

// Text format for the header at an exact pixel size; falls back to the stock
// format when fontPx is 0 (unscaled cards and compact automatic selection).
static IDWriteTextFormat* GetHeaderTextFormatD2D(bool selected, int fontPx)
{
    IDWriteTextFormat* stock = selected ? g_dwriteSelectedFormat : g_dwriteNormalFormat;
    if (fontPx <= 0 || !g_dwriteFactory)
        return stock;
    const int i = selected ? 1 : 0;
    if (g_dwriteScaledHeaderFormat[i] && g_dwriteScaledHeaderPx[i] == fontPx)
        return g_dwriteScaledHeaderFormat[i];

    IDWriteTextFormat* format = nullptr;
    const HRESULT hr = g_dwriteFactory->CreateTextFormat(
        L"Segoe UI Variable Text", nullptr,
        selected ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_MEDIUM,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
        static_cast<float>(fontPx), L"", &format);
    if (FAILED(hr) || !format)
        return stock;

    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    IDWriteInlineObject* ellipsisSign = nullptr;
    if (SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(format, &ellipsisSign)) &&
        ellipsisSign)
    {
        const DWRITE_TRIMMING trimming = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
        format->SetTrimming(&trimming, ellipsisSign);
        ellipsisSign->Release();
    }

    if (g_dwriteScaledHeaderFormat[i])
        g_dwriteScaledHeaderFormat[i]->Release();
    g_dwriteScaledHeaderFormat[i] = format;
    g_dwriteScaledHeaderPx[i] = fontPx;
    return format;
}

static void PaintSlotHeaderD2D(int slot, int groupIndex, bool selected, float distFromCenter)
{
    AppGroup& group = g_groups[groupIndex];
    const std::wstring& text = MakeSlotDisplayText(group);
    const SlotHeaderLayout layout = ComputeSlotHeaderLayout(slot, selected, distFromCenter);

    EnsureIconBitmap(groupIndex);
    if (group.iconBitmap)
    {
        D2D1_RECT_F iconDest = D2D1::RectF(
            static_cast<float>(layout.icon.left),
            static_cast<float>(layout.icon.top),
            static_cast<float>(layout.icon.right),
            static_cast<float>(layout.icon.bottom));
        g_d2dRenderTarget->DrawBitmap(
            group.iconBitmap, &iconDest, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }

    IDWriteTextFormat* format = GetHeaderTextFormatD2D(selected && !IsGridLayout(), layout.fontPx);
    if (format)
    {
        D2D1_RECT_F textRectD2D = D2D1::RectF(
            static_cast<float>(layout.text.left), static_cast<float>(layout.text.top),
            static_cast<float>(layout.text.right), static_cast<float>(layout.text.bottom));
        D2D1_COLOR_F textColor = selected
            ? D2D1::ColorF(GetRValue(g_textSelectedColor) / 255.0f,
                           GetGValue(g_textSelectedColor) / 255.0f,
                           GetBValue(g_textSelectedColor) / 255.0f, 1.0f)
            : D2D1::ColorF(GetRValue(g_textNormalColor) / 255.0f,
                           GetGValue(g_textNormalColor) / 255.0f,
                           GetBValue(g_textNormalColor) / 255.0f, 1.0f);
        g_d2dBrush->SetColor(textColor);
        g_d2dRenderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.length()),
                                      format, &textRectD2D, g_d2dBrush);
    }
}

static void PaintSelectionFrameD2D()
{
    // While a Grid card fades out and the rest slide into place, the frame
    // would hover over the gap; hide it until the reflow settles.
    if (IsGridLayout() && ((g_cardExitActive && g_cardExitGridFade) ||
        g_layoutTransitionActive || g_panelTransitionActive))
        return;
    const int slot = g_selected;
    if (slot < 0 || slot >= GetCarouselSlotCount())
        return;

    const RECT card = GetSlotCardRect(slot);
    const float margin = static_cast<float>(ScaleLayoutPx(5.0f));
    const float radius = static_cast<float>(g_cardStyle.selectedCornerRadius) *
                         g_uiScale.value + margin;
    const D2D1_RECT_F target = D2D1::RectF(
        card.left - margin, card.top - margin,
        card.right + margin, card.bottom + margin);

    if (slot != g_frameSlot)
    {
        if (g_frameSlot >= 0)
        {
            // Start from what is on screen, so quick Tab presses don't jump.
            g_frameFrom = g_frameDrawn;
            g_frameStartSides = g_frameSides;
            g_frameStartMs = FrameClockNow();
            g_frameAnimating = true;
            const RECT previousCard = GetSlotCardRect(g_frameSlot);
            const bool sameRow = card.top == previousCard.top;
            const bool sameColumn = card.left == previousCard.left;
            g_frameTravel = sameRow || sameColumn;
            g_frameTravelVertical = !sameRow && sameColumn;
            g_frameTravelSign = slot < g_frameSlot ? -1.0f : 1.0f;
        }
        g_frameSlot = slot;
    }

    D2D1_RECT_F r = target;
    float sides = 1.0f;
    float alpha = 1.0f;
    if (g_frameAnimating)
    {
        const float p = ElapsedFraction(g_frameStartMs, AnimationDuration(280.0f));
        if (g_frameTravel)
        {
            // 1) Sides retract towards the top/bottom edges.
            // 2) Top/bottom edges stretch to the next card: the leading edge
            //    arrives first, the trailing edge catches up after.
            // 3) Sides grow back out of the top/bottom edges on arrival.
            const float retract = Clamp01(p / 0.22f);
            const float stretch = Clamp01((p - 0.14f) / 0.56f);
            const float grow = Clamp01((p - 0.68f) / 0.32f);
            const float lead = EaseOutCubic(stretch);
            const float trail = EaseOutCubic(
                Clamp01((stretch - 0.28f) / 0.72f));
            const bool forward = g_frameTravelSign > 0.0f;
            const float nearSide = forward ? trail : lead;
            const float farSide = forward ? lead : trail;
            const D2D1_RECT_F& from = g_frameFrom;
            if (g_frameTravelVertical)
            {
                r.top = LerpFloat(from.top, target.top, nearSide);
                r.bottom = LerpFloat(from.bottom, target.bottom, farSide);
                r.left = LerpFloat(from.left, target.left, lead);
                r.right = LerpFloat(from.right, target.right, lead);
            }
            else
            {
                r.left = LerpFloat(from.left, target.left, nearSide);
                r.right = LerpFloat(from.right, target.right, farSide);
                r.top = LerpFloat(from.top, target.top, lead);
                r.bottom = LerpFloat(from.bottom, target.bottom, lead);
            }
            sides = p < 0.68f
                ? g_frameStartSides * (1.0f - retract)
                : EaseOutCubic(grow);
        }
        else
        {
            // First half closes at the old card, second half opens at the new one.
            const bool leaving = p < 0.45f;
            const float q = Clamp01((p - 0.45f) / 0.55f);
            r = leaving ? g_frameFrom : target;
            const float width = leaving
                ? 1.0f - 0.8f * EaseInCubic(Clamp01(p / 0.45f))
                : 0.2f + 0.8f * EaseOutCubic(Clamp01(q / 0.65f));
            const float centerX = (r.left + r.right) * 0.5f;
            const float half = (r.right - r.left) * 0.5f * width;
            r.left = centerX - half;
            r.right = centerX + half;
            alpha = leaving ? 1.0f - Clamp01(p / 0.45f) : Clamp01(q / 0.4f);
            // Old sides retract, then new ones grow out of the top and bottom edges.
            sides = p < 0.65f
                ? g_frameStartSides * (1.0f - Clamp01(p / 0.20f))
                : EaseOutCubic(Clamp01((p - 0.65f) / 0.35f));
        }
        if (p >= 1.0f)
        {
            g_frameAnimating = false;
            g_frameTravel = false;
            sides = 1.0f;
            r = target;
            alpha = 1.0f;
        }
        else
        {
            RequestFrame();
        }
    }
    g_frameDrawn = r;
    g_frameSides = sides;

    g_d2dBrush->SetColor(D2D1::ColorF(0.38f, 0.66f, 0.90f, 0.95f * alpha));
    const float stroke = DpiPx(2.0f);
    const D2D1_ROUNDED_RECT shape = D2D1::RoundedRect(r, radius, radius);
    if (sides >= 1.0f)
    {
        g_d2dRenderTarget->DrawRoundedRectangle(&shape, g_d2dBrush, stroke);
        return;
    }

    // Open frame: clip the outline to two bands, one per travelling edge
    // (top/bottom, or left/right when moving vertically).
    const bool vertical = g_frameAnimating && g_frameTravel && g_frameTravelVertical;
    const float length = vertical ? r.right - r.left : r.bottom - r.top;
    const float corner = std::min(radius, length * 0.5f);
    const float depth = corner + (length * 0.5f - corner) * sides;
    for (int edge = 0; edge < 2; ++edge)
    {
        D2D1_RECT_F clip = D2D1::RectF(r.left - stroke, r.top - stroke,
                                       r.right + stroke, r.bottom + stroke);
        if (vertical)
        {
            if (edge == 0) clip.right = r.left + depth;
            else clip.left = r.right - depth;
        }
        else
        {
            if (edge == 0) clip.bottom = r.top + depth;
            else clip.top = r.bottom - depth;
        }
        g_d2dRenderTarget->PushAxisAlignedClip(clip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        g_d2dRenderTarget->DrawRoundedRectangle(&shape, g_d2dBrush, stroke);
        g_d2dRenderTarget->PopAxisAlignedClip();
    }
}

static void PaintCounterD2D()
{
    RECT rc = GetCounterRect();
    const std::wstring& text = MakeCounterText();


    if (g_dwriteCounterFormat)
    {
        D2D1_RECT_F textRectD2D = D2D1::RectF(
            static_cast<float>(rc.left), static_cast<float>(rc.top),
            static_cast<float>(rc.right), static_cast<float>(rc.bottom));
        g_d2dBrush->SetColor(D2D1::ColorF(
            GetRValue(g_counterTextColor) / 255.0f,
            GetGValue(g_counterTextColor) / 255.0f,
            GetBValue(g_counterTextColor) / 255.0f, 1.0f));
        g_d2dRenderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.length()),
                                      g_dwriteCounterFormat, &textRectD2D, g_d2dBrush);
    }
}

// GDI font for the header at an exact pixel size; falls back to the stock font
// when fontPx is 0 (unscaled cards and compact automatic selection).
static HFONT GetHeaderFontGDI(bool selected, int fontPx)
{
    HFONT stock = selected ? g_selectedNameFont : g_nameFont;
    if (fontPx <= 0)
        return stock;
    const int i = selected ? 1 : 0;
    if (g_scaledHeaderFont[i] && g_scaledHeaderFontPx[i] == fontPx)
        return g_scaledHeaderFont[i];

    HFONT font = CreateModernFont(L"Segoe UI Variable Text", L"Segoe UI",
                                  -fontPx, selected ? FW_SEMIBOLD : 500);
    if (!font)
        return stock;
    if (g_scaledHeaderFont[i])
        DeleteObject(reinterpret_cast<HGDIOBJ>(g_scaledHeaderFont[i]));
    g_scaledHeaderFont[i] = font;
    g_scaledHeaderFontPx[i] = fontPx;
    return font;
}

static void PaintSlotHeaderGDI(HDC hdc, int slot, int groupIndex, bool selected, float distFromCenter)
{
    AppGroup& group = g_groups[groupIndex];
    const std::wstring& text = MakeSlotDisplayText(group);
    const SlotHeaderLayout layout = ComputeSlotHeaderLayout(slot, selected, distFromCenter);

    RECT textRect = layout.text;
    HFONT font = GetHeaderFontGDI(selected, layout.fontPx);
    COLORREF textColor = selected ? g_textSelectedColor : g_textNormalColor;
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, textColor);
    HGDIOBJ oldFont = font ? SelectObject(hdc, font) : nullptr;
    DrawTextW(hdc, text.c_str(), -1, &textRect,
              DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if (oldFont && oldFont != HGDI_ERROR) SelectObject(hdc, oldFont);

    if (group.icon)
    {
        DrawIconEx(hdc, layout.icon.left, layout.icon.top, group.icon,
                   layout.icon.right - layout.icon.left, layout.icon.bottom - layout.icon.top,
                   0, nullptr, DI_NORMAL);
    }
}

static void PaintCounterGDI(HDC hdc)
{
    RECT rc = GetCounterRect();
    const std::wstring& text = MakeCounterText();

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, g_counterTextColor);
    HGDIOBJ oldFont = g_secondaryFont ? SelectObject(hdc, g_secondaryFont) : nullptr;
    DrawTextW(hdc, text.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    if (oldFont && oldFont != HGDI_ERROR) SelectObject(hdc, oldFont);
}

static int GetSelectorCornerRadiusPx(int width, int height)
{
    if (width <= 0 || height <= 0)
        return 0;
    const int radius = IsFrostedBackgroundActive()
        ? (g_frostedCornerRadius == 0
            ? 0 : std::max(ScaleLayoutPx(static_cast<float>(g_frostedCornerRadius)), 1))
        : std::max(ScaleLayoutPx(27.0f), 16);
    return std::min(radius, std::min(width, height) / 2);
}


static ID2D1RadialGradientBrush* EnsureAmbientShadowBrush()
{
    if (g_ambientShadowBrush)
        return g_ambientShadowBrush;
    if (!g_d2dRenderTarget)
        return nullptr;

    D2D1_GRADIENT_STOP stops[4] = {};
    stops[0].position = 0.00f; stops[0].color = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.24f);
    stops[1].position = 0.45f; stops[1].color = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.14f);
    stops[2].position = 0.78f; stops[2].color = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.04f);
    stops[3].position = 1.00f; stops[3].color = D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);

    ID2D1GradientStopCollection* collection = nullptr;
    if (FAILED(g_d2dRenderTarget->CreateGradientStopCollection(
            stops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &collection)) ||
        !collection)
        return nullptr;

    D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES props = {};
    props.center = D2D1::Point2F(0.0f, 0.0f);
    props.gradientOriginOffset = D2D1::Point2F(0.0f, 0.0f);
    props.radiusX = 1.0f;
    props.radiusY = 1.0f;
    HRESULT hr = g_d2dRenderTarget->CreateRadialGradientBrush(
        &props, nullptr, collection, &g_ambientShadowBrush);
    collection->Release();
    return SUCCEEDED(hr) ? g_ambientShadowBrush : nullptr;
}

static ID2D1Layer* AcquireD2DLayer(ID2D1Layer*& slot)
{
    if (!slot && g_d2dRenderTarget)
        g_d2dRenderTarget->CreateLayer(nullptr, &slot);
    return slot;
}

static ID2D1RoundedRectangleGeometry* GetCachedCardMask(const D2D1_ROUNDED_RECT& rect)
{
    if (!g_d2dFactory)
        return nullptr;
    if (g_cardMaskGeometry &&
        std::memcmp(&g_cardMaskKey, &rect, sizeof(rect)) == 0)
        return g_cardMaskGeometry;
    if (g_cardMaskGeometry)
    {
        g_cardMaskGeometry->Release();
        g_cardMaskGeometry = nullptr;
    }
    if (SUCCEEDED(g_d2dFactory->CreateRoundedRectangleGeometry(&rect, &g_cardMaskGeometry)) &&
        g_cardMaskGeometry)
        g_cardMaskKey = rect;
    return g_cardMaskGeometry;
}

static void PaintSelectorSceneImpl(HWND hwnd, HDC hdc);

static void PaintSelectorScene(HWND hwnd, HDC hdc)
{
    // Paints are frequent, so log a failure once until a paint succeeds.
    static bool failureLogged = false;
    if (!LoadD2DAndDWrite() || !g_d2dBrush || !EnsureCompositionSurface(hwnd))
    {
        if (!failureLogged)
        {
            Wh_Log(L"[DComp] surface unavailable; skipping paint");
            failureLogged = true;
        }
        // A removed GPU device (driver reset) is rebuilt on the next paint.
        if (g_d3dDevice && FAILED(g_d3dDevice->GetDeviceRemovedReason()))
            ReleaseD2DDeviceResources();
        return;
    }
    failureLogged = false;
    PaintSelectorSceneImpl(hwnd, hdc);
}

static void PaintSelectorSceneImpl(HWND hwnd, HDC hdc)
{
    RECT clientRect = {};
    GetClientRect(hwnd, &clientRect);

    int count = static_cast<int>(g_groups.size());
    if (count <= 0)
        return;

    const bool frostedMode = IsFrostedBackgroundActive();
    {
        g_d2dRenderTarget->BeginDraw();
        g_d2dRenderTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        g_d2dRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
        g_d2dRenderTarget->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
        if (g_selectionExpansionActive)
        {
            const HRESULT drawResult = g_d2dRenderTarget->EndDraw();
            if (drawResult == static_cast<HRESULT>(0x8899000C))
                ReleaseD2DDeviceResources();
            else
                g_swapChain->Present(0, 0);
            return;
        }
        RECT sceneRect = { 0, 0, g_runtimeSelectorWidth, g_runtimeSelectorHeight };
        D2D1_RECT_F sceneClip = D2D1::RectF(0.0f, 0.0f,
            static_cast<float>(sceneRect.right),
            static_cast<float>(sceneRect.bottom));
        g_d2dRenderTarget->PushAxisAlignedClip(
            sceneClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        if (g_baseBackgroundMode != BaseBackgroundMode::None)
        {
            const D2D1_RECT_F panel = GetPanelRect();
            const float radius = static_cast<float>(
                frostedMode ? GetSelectorCornerRadiusPx(
                    g_runtimeSelectorWidth, g_runtimeSelectorHeight)
                : ScaleLayoutPx(27.0f));
                D2D1_ROUNDED_RECT backgroundSurface = D2D1::RoundedRect(
                D2D1::RectF(panel.left + DpiPx(0.75f), panel.top,
                            panel.right - DpiPx(0.75f), panel.bottom),
                radius, radius);

            const COLORREF surfaceColor = frostedMode
                ? g_frostedTintColor : g_dwmBackgroundColor;
            const float surfaceOpacity = frostedMode
                ? g_frostedTintOpacity : g_dwmBackgroundOpacity;
            float r = GetRValue(surfaceColor) / 255.0f;
            float g = GetGValue(surfaceColor) / 255.0f;
            float b = GetBValue(surfaceColor) / 255.0f;
            g_d2dBrush->SetColor(D2D1::ColorF(
                r, g, b, surfaceOpacity));
            g_d2dRenderTarget->FillRoundedRectangle(
                &backgroundSurface, g_d2dBrush);
            if (IsGridLayout())
            {
                g_d2dBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f));
                g_d2dRenderTarget->DrawRoundedRectangle(
                    &backgroundSurface, g_d2dBrush, DpiPx(1.5f));
            }
        }

    for (int slot = 0; slot < GetCarouselSlotCount(); ++slot)
        {
            if (ResolveGroupIndex(slot) < 0)
                continue;
            const bool shadowSelected = IsSlotSelected(slot);
            const RECT shadowCard = GetSlotCardRect(slot);
            const float shadowRadius = shadowSelected
                ? static_cast<float>(g_cardStyle.selectedCornerRadius) * g_uiScale.value
                : static_cast<float>(g_cardStyle.cornerRadius) * g_uiScale.value;
            float shadowStrength = shadowSelected ? 0.68f : 0.52f;
            if (g_cardExitActive && slot == g_cardExitSlot)
                shadowStrength *= GetCardExitOpacity();
            PaintCardShadowD2D(shadowCard, shadowRadius, shadowStrength);
        }

    for (int drawIndex = 0; drawIndex < GetCarouselSlotCount(); ++drawIndex)
        {
            const int slot = drawIndex;
            int index = ResolveGroupIndex(slot);
            if (index < 0)
                continue;

            ID2D1Layer* cardExitLayer = nullptr;
            if (g_cardExitActive && slot == g_cardExitSlot && g_d2dRenderTarget)
            {
                float opacity = GetCardExitOpacity();
                cardExitLayer = AcquireD2DLayer(g_cardExitLayer);
                if (cardExitLayer)
                {
                    D2D1_LAYER_PARAMETERS layerParameters = D2D1::LayerParameters(
                        D2D1::InfiniteRect(), nullptr,
                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                        D2D1::Matrix3x2F::Identity(), opacity, nullptr,
                        D2D1_LAYER_OPTIONS_NONE);
                    g_d2dRenderTarget->PushLayer(&layerParameters, cardExitLayer);
                }
            }

            float distFromCenter = GetSlotSelectionDistance(slot);
            bool selected = IsSlotSelected(slot);
            RECT cardRect = GetSlotCardRect(slot);
            float radius = selected ? static_cast<float>(g_cardStyle.selectedCornerRadius) * g_uiScale.value
                                    : static_cast<float>(g_cardStyle.cornerRadius) * g_uiScale.value;
            COLORREF cardColor = selected ? g_cardSelectedColor : g_cardNormalColor;
            D2D1_COLOR_F bgCol = D2D1::ColorF(
                GetRValue(cardColor) / 255.0f,
                GetGValue(cardColor) / 255.0f,
                GetBValue(cardColor) / 255.0f,
                kCardSurfaceOpacity);
            D2D1_ROUNDED_RECT cr = D2D1::RoundedRect(
                D2D1::RectF(static_cast<float>(cardRect.left) + 0.5f, static_cast<float>(cardRect.top) + 0.5f,
                            static_cast<float>(cardRect.right) - 0.5f, static_cast<float>(cardRect.bottom) - 0.5f),
                radius, radius);
            // The app colour is never shed: the brush is cached and cheap, and
            // a plain fill would stay on screen until the next repaint.
            ID2D1LinearGradientBrush* surfaceBrush =
                EnsureSurfaceGradientBrush(index, selected);
            if (surfaceBrush)
            {
                float cardHeight = static_cast<float>(cardRect.bottom - cardRect.top);
                surfaceBrush->SetStartPoint(D2D1::Point2F(
                    static_cast<float>(cardRect.left),
                    static_cast<float>(cardRect.top) + cardHeight * 0.50f));
                surfaceBrush->SetEndPoint(D2D1::Point2F(
                    static_cast<float>(cardRect.right),
                    static_cast<float>(cardRect.top) + cardHeight * 0.50f));
                g_d2dRenderTarget->FillRoundedRectangle(&cr, surfaceBrush);
            }
            else
            {
                g_d2dBrush->SetColor(bgCol);
                g_d2dRenderTarget->FillRoundedRectangle(&cr, g_d2dBrush);
            }

            COLORREF borderColor = selected ? g_cardStyle.selectedBorderColor
                                              : g_cardStyle.borderColor;
            D2D1_COLOR_F borderCol = D2D1::ColorF(
                GetRValue(borderColor) / 255.0f,
                GetGValue(borderColor) / 255.0f,
                GetBValue(borderColor) / 255.0f,
                selected ? 0.98f : 0.88f);
            g_d2dBrush->SetColor(borderCol);
            g_d2dRenderTarget->DrawRoundedRectangle(&cr, g_d2dBrush,
                                                      DpiPx(selected ? 2.0f : 1.25f));

            RECT prevRect = GetSlotPreviewRect(slot);
            D2D1_ROUNDED_RECT pr = D2D1::RoundedRect(
                D2D1::RectF(static_cast<float>(prevRect.left) + 0.5f, static_cast<float>(prevRect.top) + 0.5f,
                            static_cast<float>(prevRect.right) - 0.5f, static_cast<float>(prevRect.bottom) - 0.5f),
                DpiPx(6.0f), DpiPx(6.0f));
            D2D1_COLOR_F prevBorder = g_lightThemeActive
                ? (selected
                    ? D2D1::ColorF(0.70f, 0.73f, 0.78f, 0.82f)
                    : D2D1::ColorF(0.82f, 0.84f, 0.87f, 0.72f))
                : (selected
                    ? D2D1::ColorF(0.080f, 0.085f, 0.095f, 0.60f)
                    : D2D1::ColorF(0.035f, 0.040f, 0.050f, 0.50f));
            g_d2dBrush->SetColor(prevBorder);
            g_d2dRenderTarget->DrawRoundedRectangle(&pr, g_d2dBrush, DpiPx(1.0f));

            if (g_groups[index].representativeWindow &&
                IsIconic(g_groups[index].representativeWindow) &&
                g_groups[index].icon)
            {
                EnsureIconBitmap(index);
                int relative = IsCompactAutomaticMode()
                    ? slot - g_selected : slot - GetCarouselCenterSlot();
                int iconSize = ScaleLayoutPx(static_cast<float>(selected ? 56 : (abs(relative) == 1 ? 40 : 28)));
                int cx = prevRect.left + (prevRect.right - prevRect.left - iconSize) / 2;
                int cy = prevRect.top + (prevRect.bottom - prevRect.top - iconSize) / 2;
                if (g_groups[index].iconBitmap)
                {
                    D2D1_RECT_F iconDest = D2D1::RectF(
                        static_cast<float>(cx),
                        static_cast<float>(cy),
                        static_cast<float>(cx + iconSize),
                        static_cast<float>(cy + iconSize));
                    g_d2dRenderTarget->DrawBitmap(
                        g_groups[index].iconBitmap, &iconDest, 1.0f,
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                }
            }

            PaintSlotHeaderD2D(slot, index, selected, distFromCenter);

            if (g_hoveredSlot == slot)
            {
                const float hoverOffset = DpiPx(3.0f);
                D2D1_ROUNDED_RECT hoverRect = D2D1::RoundedRect(
                    D2D1::RectF(static_cast<float>(cardRect.left) - hoverOffset,
                                static_cast<float>(cardRect.top) - hoverOffset,
                                static_cast<float>(cardRect.right) + hoverOffset,
                                static_cast<float>(cardRect.bottom) + hoverOffset),
                    radius + DpiPx(2.0f), radius + DpiPx(2.0f));
                const COLORREF hoverColor = RGB(110, 116, 130);
                g_d2dBrush->SetColor(D2D1::ColorF(
                    GetRValue(hoverColor) / 255.0f, GetGValue(hoverColor) / 255.0f,
                    GetBValue(hoverColor) / 255.0f, 0.42f));
                if (!(IsGridLayout() && selected))
                    g_d2dRenderTarget->DrawRoundedRectangle(&hoverRect, g_d2dBrush, DpiPx(1.25f));

                if (g_hoveredCloseButton)
                {
                    RECT closeRect = GetCloseHoverButtonRect(slot);
                    ID2D1RadialGradientBrush* closeBrush = EnsureCloseAccentBrush();
                    ID2D1RoundedRectangleGeometry* cardMask = GetCachedCardMask(cr);
                    ID2D1Layer* closeLayer =
                        cardMask ? AcquireD2DLayer(g_closeLayer) : nullptr;
                    if (cardMask && closeLayer)
                    {
                        g_d2dRenderTarget->PushLayer(
                            D2D1::LayerParameters(D2D1::InfiniteRect(), cardMask), closeLayer);
                    }
                    if (closeBrush)
                    {
                        closeBrush->SetCenter(D2D1::Point2F(
                            static_cast<float>(closeRect.left + closeRect.right) * 0.5f,
                            static_cast<float>(closeRect.top + closeRect.bottom) * 0.5f));
                        float glowRadiusX = static_cast<float>(ScaleLayoutPx(58.0f));
                        float glowRadiusY = static_cast<float>(ScaleLayoutPx(52.0f));
                        closeBrush->SetRadiusX(glowRadiusX);
                        closeBrush->SetRadiusY(glowRadiusY);
                        D2D1_ELLIPSE glowEllipse = D2D1::Ellipse(
                            D2D1::Point2F(
                                static_cast<float>(closeRect.left + closeRect.right) * 0.5f,
                                static_cast<float>(closeRect.top + closeRect.bottom) * 0.5f),
                            glowRadiusX, glowRadiusY);
                        g_d2dRenderTarget->FillEllipse(&glowEllipse, closeBrush);
                    }
                    if (closeLayer)
                    {
                        g_d2dRenderTarget->PopLayer();
                    }

                    int buttonPad = ScaleLayoutPx(2.0f);
                    RECT buttonRect = {
                        closeRect.left - buttonPad, closeRect.top - buttonPad,
                        closeRect.right + buttonPad, closeRect.bottom + buttonPad
                    };
                    ID2D1PathGeometry* closeGeometry =
                        CreateCloseButtonGeometry(buttonRect);
                    if (closeGeometry)
                    {
                        g_d2dBrush->SetColor(D2D1::ColorF(0.035f, 0.018f, 0.022f, 0.75f));
                        g_d2dRenderTarget->FillGeometry(closeGeometry, g_d2dBrush);
                        g_d2dBrush->SetColor(D2D1::ColorF(0.45f, 0.10f, 0.12f, 0.62f));
                        g_d2dRenderTarget->DrawGeometry(closeGeometry, g_d2dBrush, DpiPx(1.0f));
                    }
                }

                if (g_dwriteCloseFormat)
                {
                    RECT closeRect = GetCloseHoverButtonRect(slot);
                    D2D1_RECT_F closeTextRect = D2D1::RectF(
                        static_cast<float>(closeRect.left), static_cast<float>(closeRect.top),
                        static_cast<float>(closeRect.right), static_cast<float>(closeRect.bottom));
                    g_d2dBrush->SetColor(g_hoveredCloseButton
                        ? D2D1::ColorF(0.86f, 0.38f, 0.40f, 1.0f)
                        : D2D1::ColorF(0.62f, 0.24f, 0.25f, 0.92f));
                    const wchar_t closeGlyph[] = L"\x00D7";
                    g_d2dRenderTarget->DrawText(closeGlyph, 1, g_dwriteCloseFormat,
                                                  &closeTextRect, g_d2dBrush);
                }
            }
            if (cardExitLayer)
            {
                g_d2dRenderTarget->PopLayer();
            }
        }

        if (IsGridLayout())
            PaintSelectionFrameD2D();
        PaintCounterD2D();
        g_d2dRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
        g_d2dRenderTarget->PopAxisAlignedClip();
        const double endDrawStart = QpcNowMs();
        const HRESULT drawResult = g_d2dRenderTarget->EndDraw();
        g_frameStats.endDrawMs += QpcNowMs() - endDrawStart;
        if (drawResult == static_cast<HRESULT>(0x8899000C))
        {
            ReleaseD2DDeviceResources();
            return;
        }
        const double presentStart = QpcNowMs();
        const HRESULT presented = g_swapChain->Present(0, 0);
        g_frameStats.presentMs += QpcNowMs() - presentStart;
        if (presented == DXGI_ERROR_DEVICE_REMOVED ||
            presented == DXGI_ERROR_DEVICE_RESET)
            ReleaseD2DDeviceResources();
    }
}

static void UiHandleSettingsChanged();

static LRESULT CALLBACK SelectorWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        UpdateSelectorControls();
        return 0;

    case WM_SETTINGCHANGE:
    case WM_THEMECHANGED:
        if (g_appearanceTheme == AppearanceTheme::System)
        {
            const bool lightTheme = ReadWindowsAppsLightTheme();
            if (lightTheme != g_lightThemeActive)
            {
                g_lightThemeActive = lightTheme;
                ApplyVisualStylePalette();
                g_backgroundSpotlightBrushColor = CLR_INVALID;
                for (auto& group : g_groups)
                {
                    if (group.surfaceBrushNormal)
                    {
                        group.surfaceBrushNormal->Release();
                        group.surfaceBrushNormal = nullptr;
                    }
                    if (group.surfaceBrushSelected)
                    {
                        group.surfaceBrushSelected->Release();
                        group.surfaceBrushSelected = nullptr;
                    }
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                RequestFrame();
            }
        }
        return 0;

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    {
        if (!IsSelectorActuallyActive() || g_cleanupInProgress)
            break;

        MarkSelectorActivity();
        switch (wParam)
        {
        case VK_TAB:
            if (!g_uiTabDown)
            {
                const bool shiftDown =
                    (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
                if (shiftDown) SelectPrevious();
                else SelectNext();
                g_uiTabDown = true;
                g_tabRepeatStarted = false;
                SetTimer(hwnd, kTabRepeatTimerId, kTabRepeatInitialDelayMs, nullptr);
            }
            return 0;
        case VK_LEFT:
            if (IsGridLayout()) StartSlide(-1);
            else SelectPrevious();
            return 0;
        case VK_RIGHT:
            if (IsGridLayout()) StartSlide(1);
            else SelectNext();
            return 0;
        case VK_UP:
            if (IsGridLayout())
            {
                const int count = GetCarouselSlotCount();
                const int columns = ComputeGridMetrics().columns;
                StartSlide(-std::max(1, columns));
            }
            return 0;
        case VK_DOWN:
            if (IsGridLayout())
            {
                const int count = GetCarouselSlotCount();
                const int columns = ComputeGridMetrics().columns;
                StartSlide(std::max(1, columns));
            }
            return 0;
        case VK_RETURN:
            ConfirmSelection();
            return 0;
        case VK_ESCAPE:
            CancelSelection();
            return 0;
        default:
            return 0;
        }
    }

    case WM_KEYUP:
    case WM_SYSKEYUP:
    {
        if (!IsSelectorActuallyActive())
            break;
        MarkSelectorActivity();
        if (wParam == VK_TAB)
        {
            g_uiTabDown = false;
            g_tabRepeatStarted = false;
            KillTimer(hwnd, kTabRepeatTimerId);
        }
        return 0;
    }

    case WM_CHAR:
    case WM_SYSCHAR:
    case WM_DEADCHAR:
    case WM_SYSDEADCHAR:
        if (IsSelectorActuallyActive())
            return 0;
        break;

    case WM_TIMER:
    {
        if (wParam == kTabRepeatTimerId)
        {
            if (!IsSelectorActive() || !g_uiTabDown)
            {
                KillTimer(hwnd, kTabRepeatTimerId);
                g_tabRepeatStarted = false;
                return 0;
            }
            bool shiftDown = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
            if (!g_tabRepeatStarted)
                g_tabRepeatStarted = true;
            if (shiftDown) SelectPrevious();
            else SelectNext();
            SetTimer(hwnd, kTabRepeatTimerId, TabRepeatIntervalMs(), nullptr);
            return 0;
        }

        if (wParam == kWindowListRefreshTimerId)
        {
            PollSelectorWindowList();
            return 0;
        }

        if (wParam == kActivityTimerId)
        {
            if (g_state == SelectorState::SelectorActive)
            {
                ULONGLONG now = GetTickCount64();
                bool invalidWindow = !g_selector || !IsWindow(g_selector);
                bool modifiersDown =
                    (GetAsyncKeyState(VK_LMENU) & 0x8000) != 0 ||
                    (GetAsyncKeyState(VK_RMENU) & 0x8000) != 0 ||
                    (GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0 ||
                    (GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0;
                bool staleWithoutPhysicalSession =
                    g_lastSelectorActivity != 0 &&
                    now - g_lastSelectorActivity > kSelectorFailsafeMs &&
                    !g_uiTabDown && !modifiersDown;
                if (invalidWindow || staleWithoutPhysicalSession)
                    EmergencyCloseSelector();
            }
            return 0;
        }

        if (wParam == kSelectorMotionTimerId)
        {
            KillTimer(hwnd, kSelectorMotionTimerId);
            RunFrame();
            return 0;
        }

        break;
    }

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        const double paintStart = QpcNowMs();
        PaintSelectorScene(hwnd, hdc);
        EndPaint(hwnd, &ps);
        const double paintMs = QpcNowMs() - paintStart;
        ++g_frameStats.frames;
        g_frameStats.totalMs += paintMs;
        g_frameStats.maxMs = std::max(g_frameStats.maxMs, paintMs);
        if (paintMs > 1000.0 / static_cast<double>(EffectiveFps()))
            ++g_frameStats.slow;
        NotePaintDuration(paintMs);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_COMMAND:
        return 0;

    case WM_DPICHANGED:
    {
        RECT suggestedRect = {};
        if (lParam)
            suggestedRect = *reinterpret_cast<const RECT*>(lParam);

        HMONITOR monitor = suggestedRect.right > suggestedRect.left &&
                           suggestedRect.bottom > suggestedRect.top
            ? MonitorFromRect(&suggestedRect, MONITOR_DEFAULTTONEAREST)
            : MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO monitorInfo = {};
        monitorInfo.cbSize = sizeof(monitorInfo);
        if (monitor && GetMonitorInfoW(monitor, &monitorInfo))
        {
            UINT dpi = HIWORD(wParam);
            const float dpiScale = dpi ? static_cast<float>(dpi) / 96.0f
                                       : GetMonitorDpiScale(monitor);
            UpdateUIScaleForWorkArea(monitorInfo.rcWork, dpiScale);

            RECT targetRect = suggestedRect;
            {
                const LONG width = static_cast<LONG>(g_runtimeSelectorWidth);
                const LONG height = static_cast<LONG>(g_runtimeSelectorHeight);
                const LONG maxLeft = std::max<LONG>(
                    monitorInfo.rcWork.left, monitorInfo.rcWork.right - width);
                const LONG maxTop = std::max<LONG>(
                    monitorInfo.rcWork.top, monitorInfo.rcWork.bottom - height);
                targetRect.left = std::max(monitorInfo.rcWork.left,
                    std::min<LONG>(suggestedRect.left, maxLeft));
                targetRect.top = std::max(monitorInfo.rcWork.top,
                    std::min<LONG>(suggestedRect.top, maxTop));
                targetRect.right = targetRect.left + width;
                targetRect.bottom = targetRect.top + height;
            }
            SetWindowPos(hwnd, nullptr, targetRect.left, targetRect.top,
                         targetRect.right - targetRect.left,
                         targetRect.bottom - targetRect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            CreateUiFonts();
            ApplySelectorRoundedRegion(hwnd);
            UpdateThumbnailSlots();
            UpdateSelectorControls();
            RequestFrame();
        }
        else if (suggestedRect.right > suggestedRect.left &&
                 suggestedRect.bottom > suggestedRect.top)
        {
            SetWindowPos(hwnd, nullptr, suggestedRect.left, suggestedRect.top,
                         suggestedRect.right - suggestedRect.left,
                         suggestedRect.bottom - suggestedRect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        }
        return 0;
    }

    case WM_SIZE:
        UpdateThumbnailSlots();
        return 0;

    case WM_CLOSE:
        return 0;

    case WM_DESTROY:
        StopCarouselAnimation();
        KillTimer(hwnd, kActivityTimerId);
        KillTimer(hwnd, kWindowListRefreshTimerId);
        UnregisterAllThumbnails();
        if (g_selector == hwnd)
            g_selector = nullptr;
        ReleaseCompositionSurface();
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static bool RegisterSelectorClasses()
{
    if (g_classesRegistered)
        return true;

    WNDCLASSW wc = {};
    wc.lpfnWndProc = SelectorWndProc;
    wc.hInstance = g_hModule;
    wc.lpszClassName = kWindowClassName;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = nullptr;
    if (!RegisterClassW(&wc))
    {
        Wh_Log(L"RegisterClassW failed: %lu", GetLastError());
        return false;
    }

    g_classesRegistered = true;
    return true;
}

static void UnregisterSelectorClasses()
{
    if (!g_classesRegistered)
        return;
    UnregisterClassW(kWindowClassName, g_hModule);
    g_classesRegistered = false;
}

static HWND g_selectorRegionAppliedWindow = nullptr;
static HWND g_selectorRegionClearedWindow = nullptr;
static int g_selectorRegionAppliedWidth = 0;
static int g_selectorRegionAppliedHeight = 0;
static int g_selectorRegionAppliedRadius = 0;

static void UpdateSelectorSurfaceTransform()
{
    if (!g_selector || !IsWindow(g_selector))
        return;
    if (g_selectionExpansionActive)
    {
        if (g_selectorRegionClearedWindow != g_selector &&
            SetWindowRgn(g_selector, nullptr, TRUE))
        {
            g_selectorRegionClearedWindow = g_selector;
            g_selectorRegionAppliedWindow = nullptr;
            g_selectorRegionAppliedWidth = 0;
            g_selectorRegionAppliedHeight = 0;
            g_selectorRegionAppliedRadius = 0;
        }
        return;
    }

    ApplySelectorRoundedRegion(g_selector);
}

static void ApplySelectorRoundedRegion(HWND hwnd)
{
    if (!hwnd || !IsWindow(hwnd))
        return;

    RECT rc = {};
    GetClientRect(hwnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 0 || height <= 0)
        return;

    int radius = GetSelectorCornerRadiusPx(width, height);
    if (g_selectorRegionAppliedWindow == hwnd &&
        g_selectorRegionAppliedWidth == width &&
        g_selectorRegionAppliedHeight == height &&
        g_selectorRegionAppliedRadius == radius)
        return;

    HRGN region = CreateRoundRectRgn(0, 0, width + 1, height + 1,
                                       radius * 2, radius * 2);
    if (!region)
        return;
    if (SetWindowRgn(hwnd, region, TRUE))
    {
        g_selectorRegionClearedWindow = nullptr;
        g_selectorRegionAppliedWindow = hwnd;
        g_selectorRegionAppliedWidth = width;
        g_selectorRegionAppliedHeight = height;
        g_selectorRegionAppliedRadius = radius;
    }
    else
        DeleteObject(region);
}

static bool InitializePersistentSelector()
{
    if (g_selector && IsWindow(g_selector))
        return true;

    if (g_selectorAnimation == SelectorAnimationState::Closing)
        g_selectorAnimation = SelectorAnimationState::None;

    if (!RegisterSelectorClasses())
        return false;

    HWND selector = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_NOREDIRECTIONBITMAP,
        kWindowClassName, L"",
        WS_POPUP,
        0, 0, 1, 1,
        nullptr, nullptr, g_hModule, nullptr);

    if (!selector)
    {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        return false;
    }

    g_selector = selector;
    RemoveNativeSelectorFrame(g_selector);
    ApplySelectorVisuals(g_selector);


    LoadD2DAndDWrite();
    CreateUiFonts();
    UpdateSelectorControls();
    ShowWindow(g_selector, SW_HIDE);
    return true;
}

static bool CreateSelector(bool shiftHeld)
{
    if (g_state != SelectorState::SelectorActive || g_cleanupInProgress)
        return false;

    if (!g_selector || !IsWindow(g_selector))
        return false;

    g_selectorOpening = true;
    GetCursorPos(&g_hoverMousePt);
    g_selectorOriginWindow = GetForegroundWindow();
    MarkSelectorActivity();

    g_pendingCloseWindows.clear();
    g_filterMonitor = ResolveFilterMonitor(g_selectorOriginWindow);
    InstallWindowListEventHooks();
    InterlockedExchange(&g_windowListDirty, 0);
    RefreshWindowList(true);
    if (g_groups.empty())
    {
        g_selectorOpening = false;
        return false;
    }

    HMONITOR monitor = g_filterMonitor
        ? g_filterMonitor
        : MonitorFromWindow(g_selectorOriginWindow, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo = {};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo))
    {
        g_selectorOpening = false;
        return false;
    }

    const RECT& work = monitorInfo.rcWork;
    UpdateUIScaleForWorkArea(work, GetMonitorDpiScale(monitor));
    UpdateSelectorLayoutForMonitor();
    LoadD2DAndDWrite();
    CreateUiFonts();
    int x = work.left + ((work.right - work.left) - g_runtimeSelectorWidth) / 2;
    int y = work.top + ((work.bottom - work.top) - g_runtimeSelectorHeight) / 2;

    StopCarouselAnimation();

    SetWindowPos(g_selector, HWND_TOPMOST, x, y,
                 g_runtimeSelectorWidth, g_runtimeSelectorHeight,
                 SWP_NOACTIVATE | SWP_HIDEWINDOW);
    const bool frostedBackdropReady = g_frostedBackdrop->Prepare(
        g_selector, g_frostedBlurAmount, IsFrostedBackgroundActive());
    if (!frostedBackdropReady)
        Wh_Log(L"Composition host preparation failed; the cards cannot be shown");
    ApplySelectorRoundedRegion(g_selector);
    ApplySelectorVisuals(g_selector);
    if (g_groups.size() > 1)
    {
        const bool originListed =
            g_groups[0].representativeWindow == g_selectorOriginWindow;
        if (g_filterMonitor && !originListed)
            g_selected = shiftHeld ? static_cast<int>(g_groups.size()) - 1 : 0;
        else
            g_selected = shiftHeld ? static_cast<int>(g_groups.size()) - 1 : 1;
    }
    else
        g_selected = 0;
    g_animOffset = 0.0f;
    g_animStartOffset = 0.0f;
    g_animActive = false;
    ApplyScenePresence(0.0f);
    g_cardSnapScale = 1.0f;
    g_selectorAnimation = SelectorAnimationState::Opening;
    g_selectorAnimationStart = FrameClockNow();
    UpdateSelectorSurfaceTransform();

    CreateUiFonts();
    UpdateThumbnailSlots();

    INPUT input;
    ZeroMemory(&input, sizeof(INPUT));
    SendInput(1, &input, sizeof(INPUT));

    if (frostedBackdropReady)
    {
        g_frostedBackdrop->SetOpacity(g_sceneOpacity);
        g_frostedBackdrop->SyncGeometry(
            g_selector,
            GetSelectorCornerRadiusPx(g_runtimeSelectorWidth,
                                      g_runtimeSelectorHeight));
    }
    ShowWindow(g_selector, SW_SHOWNOACTIVATE);
    InvalidateRect(g_selector, nullptr, FALSE);
    UpdateWindow(g_selector);
    UpdateSelectorSurfaceTransform();

    g_selectorOpening = false;
    BeginUiThreadBoost();
    ArmFramePump();
    if (!SetTimer(g_selector, kActivityTimerId, 250, nullptr))
        Wh_Log(L"SetTimer activity failed: %lu", GetLastError());
    if (!SetTimer(g_selector, kWindowListRefreshTimerId, 100, nullptr))
        Wh_Log(L"SetTimer window refresh failed: %lu", GetLastError());
    return true;
}

static void HideSelectorForSession()
{
    if (!g_selector || !IsWindow(g_selector))
        return;
    EndUiThreadBoost();
    InterlockedExchange(&g_selectionTransitionActive, 0);
    KillTimer(g_selector, kTabRepeatTimerId);
    DisarmFramePump();
    KillTimer(g_selector, kActivityTimerId);
    KillTimer(g_selector, kWindowListRefreshTimerId);
    RemoveWindowListEventHooks();
    g_layoutTransitions.clear();
    g_layoutTransitionActive = false;
    g_tabRepeatStarted = false;
    g_uiTabDown = false;
    g_backgroundSpotlightActive = false;
    if (g_frameStats.frames > 0)
    {
        Wh_Log(L"[PERF] windows=%d layout=%s frames=%d avg=%.2fms enddraw=%.2fms present=%.2fms max=%.2fms slow=%d (budget %.2fms)",
               static_cast<int>(g_groups.size()),
               IsGridLayout() ? L"Grid" : L"Carousel",
               g_frameStats.frames,
               g_frameStats.totalMs / g_frameStats.frames,
               g_frameStats.endDrawMs / g_frameStats.frames,
               g_frameStats.presentMs / g_frameStats.frames, g_frameStats.maxMs,
               g_frameStats.slow, 1000.0 / static_cast<double>(EffectiveFps()));
        g_frameStats = FrameStats{};
        g_effectiveFps = g_animationFps;
        g_overBudgetStreak = 0;
        g_underBudgetStreak = 0;
    }
    g_frameSlot = -1;
    g_frameAnimating = false;
    g_frameTravel = false;
    g_frostedBackdrop->HideWith(g_selector);

    UnregisterAllThumbnails();
    ClearCompositionSurface();
    if (g_selectorFocusTaken)
    {
        SetWindowLongPtrW(g_selector, GWL_EXSTYLE,
                          GetWindowLongPtrW(g_selector, GWL_EXSTYLE) | WS_EX_NOACTIVATE);
        g_selectorFocusTaken = false;
    }
    UiSetInteractive(false);
    g_selectorAnimation = SelectorAnimationState::None;
    g_sceneScaleX = 1.0f;
    g_sceneScaleY = 1.0f;
    g_sceneOpacity = 1.0f;
    g_scenePresence = 1.0f;
    g_carouselSpread = 1.0f;
    g_cardSnapScale = 1.0f;
    g_staticSelectionAnimating = false;
    g_staticPreviousSelected = -1;
    g_animActive = false;
    g_animOffset = 0.0f;
    g_animStartOffset = 0.0f;
    g_cardExitActive = false;
    g_cardExitSlot = -1;
    g_cardExitTarget = nullptr;
    g_cardExitIdentity = {};
    g_cardExitShouldCloseTarget = false;
    g_cardExitGridFade = false;
    g_panelTransitionActive = false;
    g_panelTransitionFromW = 0;
    g_panelTransitionFromH = 0;
    g_selectionExpansionActive = false;
    g_selectionExpansionFinishPending = false;
    g_selectionActivationRequested = false;
    g_selectionActivationRequestTick = 0;
    g_selectionTargetReadyTick = 0;
    g_selectionExpansionTarget = nullptr;
    g_selectionExpansionDestinationRect = {};
    g_selectionExpansionSceneOffset = {};
    g_selectionExpansionProgress = 0.0f;
    g_hoveredSlot = -1;
    g_hoveredCloseButton = false;
    g_selectorOpening = false;
    g_lastSelectorActivity = 0;
    g_pendingActivationTarget = nullptr;
    g_selectorOriginWindow = nullptr;
}

static void DestroySelector()
{
    ReleaseCapture();
    HideSelectorForSession();
}

static void ShutdownPersistentSelector()
{

    if (g_selector && IsWindow(g_selector))
    {
            KillTimer(g_selector, kTabRepeatTimerId);
        DisarmFramePump();
        KillTimer(g_selector, kActivityTimerId);
        KillTimer(g_selector, kWindowListRefreshTimerId);
        RemoveWindowListEventHooks();
        UnregisterAllThumbnails();
        HWND selector = g_selector;
        g_selector = nullptr;
        DestroyWindow(selector);
    }

    if (g_frostedBackdrop)
    {
        g_frostedBackdrop->Shutdown();
        g_frostedBackdrop.reset();
    }
    ReleaseGroupResources();
    UnloadD2DAndDWrite();
    UnloadDwmFunctions();
    DestroyUiFonts();
    g_groups.clear();
    g_selected = 0;
    g_hoveredSlot = -1;
    g_hoveredCloseButton = false;
    g_tabRepeatStarted = false;
    g_uiTabDown = false;
    g_selectorOpening = false;
    g_lastSelectorActivity = 0;
    g_pendingActivationTarget = nullptr;
    g_selectorOriginWindow = nullptr;
}

static void EmergencyCloseSelector()
{
    if (g_cleanupInProgress)
        return;

    g_cleanupInProgress = true;
    LeaveActiveState(SelectorState::Canceling);
    if (g_selector && IsWindow(g_selector))
        KillTimer(g_selector, kTabRepeatTimerId);
    HWND restoreFocus = FocusRestoreTarget();
    DestroySelector();
    g_state = SelectorState::Idle;
    g_cleanupInProgress = false;
    CleanupKeyboardState();
    if (restoreFocus)
        ActivateWindow(restoreFocus);
}

static void UpdateCarouselAnimation(HWND)
{
    if (IsCompactAutomaticMode())
    {
        g_animActive = false;
        g_animOffset = 0.0f;
        g_animStartOffset = 0.0f;
        if (g_staticSelectionAnimating &&
            ElapsedFraction(g_staticSelectionStartTime,
                            kStaticSelectionDurationMs) >= 1.0f)
        {
            g_staticSelectionAnimating = false;
            g_staticPreviousSelected = -1;
        }
        if (g_staticSelectionAnimating)
            UpdateSelectorControls();
        return;
    }
    if (g_staticSelectionAnimating)
    {
        g_staticSelectionAnimating = false;
        g_staticPreviousSelected = -1;
    }
    if (!g_animActive)
        return;
    const float progress = ElapsedFraction(g_animStartTime,
                                           CardNavigationDuration());
    const float eased = g_cardMotionStyle == CardMotionStyle::Bouncy
        ? SpringOvershoot(progress)
        : g_cardMotionStyle == CardMotionStyle::Linear
            ? progress : EaseSmooth(progress);
    g_animOffset = g_animStartOffset * (1.0f - eased);

    const float remaining = fabsf(g_animOffset);
    const float bump = Clamp01(1.0f - remaining / 0.34f);
    const float scaleAccent = g_cardMotionStyle == CardMotionStyle::Bouncy ? 0.045f
                            : g_cardMotionStyle == CardMotionStyle::Smooth ? 0.025f : 0.0f;
    g_cardSnapScale = 1.0f + scaleAccent * sinf(bump * 3.14159265358979323846f);

    if (progress >= 1.0f)
    {
        g_animActive = false;
        g_animOffset = 0.0f;
        g_animStartOffset = 0.0f;
        g_cardSnapScale = 1.0f;
    }
    UpdateSelectorControls();
}

static void StartSlide(int steps)
{
    if (steps == 0 || g_groups.empty())
        return;

    if (IsSingleCardMode())
        return;
    if (g_selectorAnimation == SelectorAnimationState::Open)
    {
        g_selectorAnimation = SelectorAnimationState::SelectionChange;
        g_selectorAnimationStart = FrameClockNow();
    }

    const int count = static_cast<int>(g_groups.size());
    const int previousSelected = g_selected;
    if (IsCompactAutomaticMode())
    {
        for (int slot = 0; slot < count && slot < 3; ++slot)
            g_staticScaleFrom[slot] = GetSlotVisualScale(slot);
    }
    g_selected = (g_selected + steps) % count;
    while (g_selected < 0)
        g_selected += count;

    if (IsCompactAutomaticMode())
    {
        g_staticPreviousSelected = previousSelected;
        g_staticSelectionStartTime = FrameClockNow();
        g_staticSelectionAnimating = previousSelected != g_selected;
        g_animActive = false;
        g_animOffset = 0.0f;
        g_animStartOffset = 0.0f;
        g_cardSnapScale = 1.0f;
        UpdateSelectorControls();
        RequestFrame();
        return;
    }

    g_animStartOffset = g_animOffset + static_cast<float>(steps);
    if (g_animStartOffset > 2.0f) g_animStartOffset = 2.0f;
    if (g_animStartOffset < -2.0f) g_animStartOffset = -2.0f;

    g_animOffset = g_animStartOffset;
    g_animStartTime = FrameClockNow();
    g_animActive = true;

    UpdateSelectorControls();
}


static void SelectNextSmooth(int steps)
{
    StartSlide(steps);
}

static void SelectPreviousSmooth(int steps)
{
    StartSlide(-steps);
}

static void SelectNext()
{
    SelectNextSmooth(1);
}

static void SelectPrevious()
{
    SelectPreviousSmooth(1);
}

static HWND GetNextGroupWindow(AppGroup& group)
{
    if (group.windows.empty())
        return nullptr;

    size_t cursor = group.windows.size();
    for (size_t i = 0; i < g_groupWindowCursors.size(); ++i)
    {
        if (g_groupWindowCursors[i].first == group.processId)
        {
            cursor = g_groupWindowCursors[i].second % group.windows.size();
            break;
        }
    }

    if (cursor == group.windows.size())
    {
        for (size_t i = 0; i < group.windows.size(); ++i)
        {
            if (group.windows[i] == group.representativeWindow)
            {
                cursor = i;
                break;
            }
        }
        if (cursor == group.windows.size())
            cursor = 0;
    }

    HWND target = nullptr;
    for (size_t attempt = 0; attempt < group.windows.size(); ++attempt)
    {
        size_t index = (cursor + attempt) % group.windows.size();
        if (group.windows[index] && IsWindow(group.windows[index]))
        {
            target = group.windows[index];
            cursor = (index + 1) % group.windows.size();
            break;
        }
    }

    bool stored = false;
    for (size_t i = 0; i < g_groupWindowCursors.size(); ++i)
    {
        if (g_groupWindowCursors[i].first == group.processId)
        {
            g_groupWindowCursors[i].second = cursor;
            stored = true;
            break;
        }
    }
    if (!stored)
        g_groupWindowCursors.push_back({ group.processId, cursor });
    return target;
}

static void ActivateWindow(HWND target)
{
    const bool valid = target && IsWindow(target);
    const DWORD inputThreadId = g_inputThreadId;
    if (!valid)
        return;

    if (inputThreadId)
    {
        SetLastError(ERROR_SUCCESS);
        const BOOL posted = PostThreadMessageW(
            inputThreadId, WM_IN_ACTIVATE, reinterpret_cast<WPARAM>(target), 0);
        if (!posted)
            Wh_Log(L"PostThreadMessage(WM_IN_ACTIVATE) failed: %lu", GetLastError());
    }

}

static bool BeginRestoreWithoutDwmTransition(HWND target)
{
    if (g_restoreTransitionOverrideActive &&
        g_restoreTransitionTarget == target)
        return true;

    if (g_restoreTransitionOverrideActive)
    {
        if (g_restoreTransitionTarget && IsWindow(g_restoreTransitionTarget) &&
            LoadDwmFunctions() && g_dwmSetWindowAttribute)
        {
            g_dwmSetWindowAttribute(g_restoreTransitionTarget,
                kDwmTransitionsForcedDisabled,
                &g_restoreTransitionPreviousValue,
                sizeof(g_restoreTransitionPreviousValue));
        }
        g_restoreTransitionTarget = nullptr;
        g_restoreTransitionOverrideActive = false;
    }

    if (!LoadDwmFunctions() || !g_dwmSetWindowAttribute ||
        !g_dwmGetWindowAttribute)
        return false;

    BOOL previousValue = FALSE;
    if (FAILED(g_dwmGetWindowAttribute(target, kDwmTransitionsForcedDisabled,
                                       &previousValue, sizeof(previousValue))))
        return false;

    BOOL disabled = TRUE;
    if (FAILED(g_dwmSetWindowAttribute(target,
            kDwmTransitionsForcedDisabled,
            &disabled, sizeof(disabled))))
        return false;

    g_restoreTransitionTarget = target;
    g_restoreTransitionPreviousValue = previousValue;
    g_restoreTransitionOverrideActive = true;
    return true;
}

static void EndRestoreWithoutDwmTransition(HWND target)
{
    if (!g_restoreTransitionOverrideActive ||
        (target && g_restoreTransitionTarget != target))
        return;

    HWND restoreTarget = g_restoreTransitionTarget;
    if (restoreTarget && IsWindow(restoreTarget) &&
        LoadDwmFunctions() && g_dwmSetWindowAttribute)
    {
        g_dwmSetWindowAttribute(restoreTarget,
            kDwmTransitionsForcedDisabled,
            &g_restoreTransitionPreviousValue,
            sizeof(g_restoreTransitionPreviousValue));
    }

    g_restoreTransitionTarget = nullptr;
    g_restoreTransitionPreviousValue = FALSE;
    g_restoreTransitionOverrideActive = false;
    g_inputActivationRestoredTick = 0;
}

static void RequestWindowRestoreOnInputThread(HWND target)
{
    if (!target || !IsWindow(target) || !IsIconic(target))
        return;

    BeginRestoreWithoutDwmTransition(target);

    WINDOWPLACEMENT placement = {};
    placement.length = sizeof(placement);
    bool restoreRequested = false;
    DWORD restoreError = ERROR_SUCCESS;

    SetLastError(ERROR_SUCCESS);
    if (GetWindowPlacement(target, &placement))
    {
        // Post the restore request to the target window's thread so a hung
        // elevated application cannot block the input thread.
        placement.flags |= WPF_ASYNCWINDOWPLACEMENT;
        if (placement.flags & WPF_RESTORETOMAXIMIZED)
        {
            placement.flags &= ~WPF_RESTORETOMAXIMIZED;
            placement.showCmd = SW_SHOWMAXIMIZED;
        }
        else
        {
            placement.showCmd = SW_SHOWNORMAL;
        }

        SetLastError(ERROR_SUCCESS);
        restoreRequested = SetWindowPlacement(target, &placement) != FALSE;
        if (!restoreRequested)
            restoreError = GetLastError();
    }
    else
    {
        restoreError = GetLastError();
    }

    if (!restoreRequested)
    {
        SetLastError(ERROR_SUCCESS);
        restoreRequested = ShowWindowAsync(target, SW_RESTORE) != FALSE;
        if (!restoreRequested)
            restoreError = GetLastError();
        else
            restoreError = ERROR_SUCCESS;
    }

    // UIPI can block the posted restore requests above when this process
    // has lower integrity than the target. Fall back to the Alt+Tab-style
    // window-switching path exposed by User32.
    if (!restoreRequested && restoreError == ERROR_ACCESS_DENIED)
    {
        SetLastError(ERROR_SUCCESS);
        // Use the Alt+Tab switching path so Windows restores and activates
        // elevated minimized windows despite the UIPI-blocked restore messages.
        SwitchToThisWindow(target, TRUE);
        restoreRequested = true;
        restoreError = ERROR_SUCCESS;
    }

    g_inputActivationRestorePending = true;
    g_inputActivationRestoreStartTick = GetTickCount64();
    g_inputActivationLastRestoreRequestResult = restoreRequested ? TRUE : FALSE;
    g_inputActivationLastRestoreError = restoreError;
}

static bool TryActivateWindowOnInputThread(HWND target)
{
    if (!target || !IsWindow(target))
    {
        EndRestoreWithoutDwmTransition(nullptr);
        return false;
    }

    // Do not attempt foreground activation until the asynchronous restore
    // has actually changed the target out of its minimized state.
    if (IsIconic(target))
    {
        Wh_Log(L"Activation deferred because target %p is still minimized", target);
        return false;
    }

    SetLastError(ERROR_SUCCESS);
    g_inputActivationLastSetForegroundResult = SetForegroundWindow(target);
    if (!g_inputActivationLastSetForegroundResult)
        Wh_Log(L"SetForegroundWindow failed for target %p: %lu",
               target, GetLastError());
    if (GetForegroundWindow() == target)
        return true;

    SetWindowPos(target, HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                     SWP_ASYNCWINDOWPOS);
    SetLastError(ERROR_SUCCESS);
    g_inputActivationLastSetForegroundResult = SetForegroundWindow(target);
    const HWND foregroundAfter = GetForegroundWindow();
    if (foregroundAfter != target)
        Wh_Log(L"Activation attempt did not reach target=%p foreground=%p set=%d",
               target, foregroundAfter, g_inputActivationLastSetForegroundResult);
    return foregroundAfter == target;
}

static void ActivateWindowOnInputThread(HWND control, HWND target)
{
    if (g_inputActivationTarget && g_inputActivationTarget != target)
        EndRestoreWithoutDwmTransition(g_inputActivationTarget);

    g_inputActivationTarget = nullptr;
    g_inputActivationRetryCount = 0;
    g_inputActivationRestorePending = false;
    g_inputActivationRestoreStartTick = 0;
    g_inputActivationRestoredTick = 0;
    g_inputActivationLastRestoreRequestResult = FALSE;
    g_inputActivationLastRestoreError = ERROR_SUCCESS;

    if (!target || !IsWindow(target))
    {
        EndRestoreWithoutDwmTransition(nullptr);
        KillTimer(control, kActivationRetryTimerId);
        return;
    }

    g_inputActivationTarget = target;

    if (IsIconic(target))
    {
        Wh_Log(L"Requesting restore for minimized target %p", target);
        RequestWindowRestoreOnInputThread(target);
        if (!g_inputActivationLastRestoreRequestResult)
            Wh_Log(L"Restore request failed for target %p: %lu",
                   target, g_inputActivationLastRestoreError);
        if (!SetTimer(control, kActivationRetryTimerId,
                      kActivationRetryMs, nullptr))
        {
            Wh_Log(L"SetTimer activation retry failed: %lu", GetLastError());
            EndRestoreWithoutDwmTransition(target);
            g_inputActivationTarget = nullptr;
            g_inputActivationRestorePending = false;
            g_inputActivationRestoreStartTick = 0;
            g_inputActivationRestoredTick = 0;
        }
        return;
    }

    if (TryActivateWindowOnInputThread(target))
    {
        g_inputActivationTarget = nullptr;
        g_inputActivationRetryCount = 0;
        KillTimer(control, kActivationRetryTimerId);
        return;
    }

    if (!SetTimer(control, kActivationRetryTimerId, kActivationRetryMs, nullptr))
        Wh_Log(L"SetTimer activation retry failed: %lu", GetLastError());
}

static void InputRetryActivation(HWND control)
{
    HWND target = g_inputActivationTarget;
    if (!target || !IsWindow(target))
    {
        EndRestoreWithoutDwmTransition(nullptr);
        g_inputActivationTarget = nullptr;
        g_inputActivationRetryCount = 0;
        g_inputActivationRestorePending = false;
        g_inputActivationRestoreStartTick = 0;
        g_inputActivationRestoredTick = 0;
        KillTimer(control, kActivationRetryTimerId);
        return;
    }

    if (g_inputActivationRestorePending && IsIconic(target))
    {
        const ULONGLONG restoreWaitMs =
            GetTickCount64() - g_inputActivationRestoreStartTick;
        if (restoreWaitMs < kActivationRestoreWaitMaxMs)
            return;

        Wh_Log(L"Target %p remained minimized after %llu ms; abandoning restore",
               target, GetTickCount64() - g_inputActivationRestoreStartTick);
        EndRestoreWithoutDwmTransition(target);
        g_inputActivationTarget = nullptr;
        g_inputActivationRetryCount = 0;
        g_inputActivationRestorePending = false;
        g_inputActivationRestoreStartTick = 0;
        g_inputActivationRestoredTick = 0;
        KillTimer(control, kActivationRetryTimerId);
        return;
    }

    if (g_inputActivationRestorePending)
    {
        g_inputActivationRestorePending = false;
        g_inputActivationRestoreStartTick = 0;
        g_inputActivationRestoredTick = 0;
    }

    if (TryActivateWindowOnInputThread(target))
    {
        if (g_restoreTransitionOverrideActive &&
            g_restoreTransitionTarget == target)
        {
            const ULONGLONG now = GetTickCount64();
            if (!g_inputActivationRestoredTick)
            {
                g_inputActivationRestoredTick = now;
                return;
            }
            if (now - g_inputActivationRestoredTick <
                kActivationRestoreTransitionHoldMs)
                return;
            EndRestoreWithoutDwmTransition(target);
        }

        g_inputActivationTarget = nullptr;
        g_inputActivationRetryCount = 0;
        g_inputActivationRestorePending = false;
        g_inputActivationRestoreStartTick = 0;
        g_inputActivationRestoredTick = 0;
        KillTimer(control, kActivationRetryTimerId);
        return;
    }

    ++g_inputActivationRetryCount;
    if (g_inputActivationRetryCount >= kMaxActivationRetries)
    {
        Wh_Log(L"Foreground failed target=%p current=%p set=%d restore=%d error=%lu after %d retries",
               target, GetForegroundWindow(),
               g_inputActivationLastSetForegroundResult,
               g_inputActivationLastRestoreRequestResult,
               g_inputActivationLastRestoreError, kMaxActivationRetries);
        EndRestoreWithoutDwmTransition(target);
        g_inputActivationTarget = nullptr;
        g_inputActivationRetryCount = 0;
        g_inputActivationRestorePending = false;
        g_inputActivationRestoreStartTick = 0;
        g_inputActivationRestoredTick = 0;
        KillTimer(control, kActivationRetryTimerId);
    }
}

static void ConfirmSelection()
{
    if (!IsSelectorActuallyActive() || g_cleanupInProgress)
        return;

    LeaveActiveState(SelectorState::Confirming);
    HWND target = nullptr;
    if (g_selected >= 0 && g_selected < static_cast<int>(g_groups.size()))
    {
        AppGroup& group = g_groups[g_selected];
        target = GetNextGroupWindow(group);
    }

    if (target && target == g_selectorOriginWindow)
    {
        LeaveActiveState(SelectorState::Canceling);
        StartSelectorClose(FocusRestoreTarget());
        return;
    }

    if (!target || !IsWindow(target))
    {
        HideSelectorAndActivateWindow(target, false);
        return;
    }
    if (!g_expandSelectedWindow)
    {
        HideSelectorAndActivateWindow(target, false);
        return;
    }
    StartSelectionExpansion(target);
}

static void CancelSelection()
{
    if (IsSelectionExpansionActive())
    {
        HWND restore = FocusRestoreTarget();
        g_selectionExpansionActive = false;
        InterlockedExchange(&g_selectionTransitionActive, 0);
        g_selectionExpansionTarget = nullptr;
        g_pendingActivationTarget = nullptr;
        g_cleanupInProgress = true;
        DestroySelector();
        g_state = SelectorState::Idle;
        g_cleanupInProgress = false;
        CleanupKeyboardState();
        ActivateWindow(restore);
        return;
    }
    if ((!IsSelectorActuallyActive() && !g_selector) || g_cleanupInProgress)
        return;

    LeaveActiveState(SelectorState::Canceling);
    const HWND restoreTarget = FocusRestoreTarget();
    StartSelectorClose(restoreTarget);
}

// UI THREAD COMMANDS

static bool UiCommandMatchesSession(WPARAM sessionId)
{
    return static_cast<LONG>(sessionId) == g_uiSessionId && IsSelectorActive();
}

static void UiTakeForeground()
{
    if (!g_selector || !IsWindow(g_selector))
        return;
    const HWND foregroundBefore = GetForegroundWindow();
    LONG_PTR exStyle = GetWindowLongPtrW(g_selector, GWL_EXSTYLE);
    SetWindowLongPtrW(g_selector, GWL_EXSTYLE, exStyle & ~WS_EX_NOACTIVATE);
    SetLastError(ERROR_SUCCESS);
    const BOOL setForegroundResult = SetForegroundWindow(g_selector);
    g_selectorFocusTaken = setForegroundResult != FALSE;
    Wh_Log(L"Selector foreground request previous=%p result=%d current=%p",
           foregroundBefore, setForegroundResult, GetForegroundWindow());
    if (!g_selectorFocusTaken)
    {
        SetWindowLongPtrW(g_selector, GWL_EXSTYLE, exStyle | WS_EX_NOACTIVATE);
        Wh_Log(L"Selector could not take the foreground");
    }
}

static HWND FocusRestoreTarget()
{
    const bool originValid = g_selectorOriginWindow &&
        IsWindow(g_selectorOriginWindow);
    const HWND result = g_selectorFocusTaken && originValid
        ? g_selectorOriginWindow : nullptr;
    return result;
}

static void UiOpen(LONG sessionId, bool shiftHeld, bool fromHotkey)
{
    if (InterlockedCompareExchange(&g_selectionTransitionActive, 0, 0) != 0)
        return;
    g_uiSessionId = sessionId;
    g_uiTabDown = false;
    g_state = SelectorState::SelectorActive;

    if (!CreateSelector(shiftHeld))
    {
        g_state = SelectorState::Idle;
        UiEndSession();
        return;
    }
    UiSetInteractive(true);
    if (fromHotkey)
    {
        UiTakeForeground();
        return;
    }
    g_uiTabDown = true;
    g_tabRepeatStarted = false;
    SetTimer(g_selector, kTabRepeatTimerId, kTabRepeatInitialDelayMs, nullptr);
}

static float GetCarouselDragSlotSpacing();

static void UiHandleMouseMove()
{
    InterlockedExchange(&g_mouseMovePending, 0);
    LONG64 packed = InterlockedCompareExchange64(&g_lastMousePt, 0, 0);
    POINT pt = {};
    pt.x = static_cast<LONG>(static_cast<ULONG>(static_cast<ULONG64>(packed) & 0xFFFFFFFFULL));
    pt.y = static_cast<LONG>(static_cast<ULONG>((static_cast<ULONG64>(packed) >> 32) & 0xFFFFFFFFULL));

    if (!IsSelectorActive() || !g_selector || !IsWindow(g_selector))
        return;
    ScreenToClient(g_selector, &pt);
    RECT selectorClientRect = {};
    const bool pointerInsideSelector =
        GetClientRect(g_selector, &selectorClientRect) &&
        PtInRect(&selectorClientRect, pt) != FALSE;
    g_backgroundSpotlightPoint = pt;
    if (g_mousePressActive && (GetAsyncKeyState(VK_LBUTTON) & 0x8000))
    {
        POINT screenPt = {};
        screenPt.x = static_cast<LONG>(static_cast<ULONG>(static_cast<ULONG64>(packed) & 0xFFFFFFFFULL));
        screenPt.y = static_cast<LONG>(static_cast<ULONG>((static_cast<ULONG64>(packed) >> 32) & 0xFFFFFFFFULL));
        const int dx = screenPt.x - g_mousePressScreenPoint.x;
        if (g_groups.size() >= 4 && !IsCompactAutomaticMode() &&
            (g_mouseDragging || std::abs(dx) >= 7))
        {
            g_mouseDragging = true;
            const float spacing = GetCarouselDragSlotSpacing();
            const float maxOffset = std::max(1.0f, static_cast<float>(g_groups.size() - 1));
            g_animOffset = std::max(-maxOffset, std::min(maxOffset,
                g_mousePressAnimOffset + static_cast<float>(dx) / spacing *
                    (static_cast<float>(g_cardMotionSpeedPercent) / 100.0f)));
            g_animStartOffset = g_animOffset;
            g_cardSnapScale = 1.0f;
            UpdateSelectorControls();
            RequestFrame();
        }
    }
    RECT clientRect = { 0, 0, g_runtimeSelectorWidth, g_runtimeSelectorHeight };
    g_backgroundSpotlightActive = PtInRect(&clientRect, pt) &&
                                   IsBackgroundSpotlightAllowed();
    UpdateHoveredSlot(pt);
    const POINT mouseScreen = {
        static_cast<LONG>(static_cast<ULONG>(static_cast<ULONG64>(packed) & 0xFFFFFFFFULL)),
        static_cast<LONG>(static_cast<ULONG>((static_cast<ULONG64>(packed) >> 32) & 0xFFFFFFFFULL))
    };
    if (mouseScreen.x != g_hoverMousePt.x || mouseScreen.y != g_hoverMousePt.y)
    {
        g_hoverMousePt = mouseScreen;
        if (IsGridLayout() && g_hoveredSlot >= 0 && g_hoveredSlot != g_selected &&
            !g_mousePressActive && !g_cardExitActive &&
            g_selectorAnimation != SelectorAnimationState::Closing &&
            g_selectorAnimation != SelectorAnimationState::SelectionExpansion)
        {
            StartSlide(g_hoveredSlot - g_selected);
        }
    }
    if (g_backgroundSpotlightActive)
        RequestFrame();
    if (pointerInsideSelector)
        MarkSelectorActivity();
}

static float GetCarouselDragSlotSpacing()
{
    const int center = GetCarouselCenterSlot();
    if (center > 0)
    {
        RECT a = GetSlotCardRect(center - 1);
        RECT b = GetSlotCardRect(center);
        const float spacing = static_cast<float>(
            ((b.left + b.right) - (a.left + a.right)) / 2.0);
        if (spacing > 24.0f)
            return spacing;
    }
    if (center + 1 < GetCarouselSlotCount())
    {
        RECT a = GetSlotCardRect(center);
        RECT b = GetSlotCardRect(center + 1);
        const float spacing = static_cast<float>(
            ((b.left + b.right) - (a.left + a.right)) / 2.0);
        if (spacing > 24.0f)
            return spacing;
    }
    return 300.0f;
}

static void FinishMouseCarouselDrag()
{
    if (!g_mousePressActive)
        return;

    const bool dragged = g_mouseDragging;
    const int pressedSlot = g_mousePressedSlot;
    g_mousePressActive = false;
    g_mouseDragging = false;
    g_mousePressedSlot = -1;

    if (dragged)
    {
        const int count = static_cast<int>(g_groups.size());
        if (count < 4 || IsCompactAutomaticMode())
        {
            g_animOffset = 0.0f;
            g_animActive = false;
            g_cardSnapScale = 1.0f;
        }
        else
        {
            int steps = static_cast<int>(roundf(-g_animOffset));
            steps = std::max(-(count - 1), std::min(count - 1, steps));
            g_selected = (g_mousePressSelected + steps) % count;
            if (g_selected < 0)
                g_selected += count;

            g_animStartOffset = g_animOffset + static_cast<float>(steps);
            g_animOffset = g_animStartOffset;
            g_animStartTime = FrameClockNow();
            g_animActive = fabsf(g_animStartOffset) > 0.015f;
            if (!g_animActive)
            {
                g_animOffset = 0.0f;
                g_animStartOffset = 0.0f;
                g_cardSnapScale = 1.0f;
            }
            UpdateSelectorControls();
        }
        RequestFrame();
        return;
    }

    if (pressedSlot < 0)
        return;
    if (pressedSlot == GetSelectedSlot())
        ConfirmSelection();
    else
        StartSlide(pressedSlot - GetSelectedSlot());
}

static void UiHandleMouseButton(UINT message, POINT screenPt)
{
    if (!IsSelectorActive() || !g_selector || !IsWindow(g_selector))
        return;
    MarkSelectorActivity();

    POINT scenePt = screenPt;
    ScreenToClient(g_selector, &scenePt);

    if (message == WM_LBUTTONUP)
    {
        FinishMouseCarouselDrag();
        return;
    }
    if (message != WM_LBUTTONDOWN)
    {
        // Any other mouse button dismisses the switcher instead of allowing
        // the click to fall through to the underlying application.
        CancelSelection();
        return;
    }

    int clickedSlot = GetSlotAtPoint(scenePt);
    bool onCloseButton = false;
    if (clickedSlot < 0 && g_hoveredSlot >= 0 && g_hoveredCloseButton)
    {
        RECT hoveredClose = GetCloseHoverButtonRect(g_hoveredSlot);
        if (PtInRect(&hoveredClose, scenePt))
        {
            clickedSlot = g_hoveredSlot;
            onCloseButton = true;
        }
    }
    if (clickedSlot < 0)
    {
        g_mousePressActive = false;
        g_mouseDragging = false;
        g_mousePressedSlot = -1;
        g_hoveredSlot = -1;
        g_hoveredCloseButton = false;
        CancelSelection();
        return;
    }

    RECT closeRect = GetCloseHoverButtonRect(clickedSlot);
    if (onCloseButton ||
        (g_hoveredSlot == clickedSlot && g_hoveredCloseButton &&
         PtInRect(&closeRect, scenePt)))
    {
        CloseWindowForSlot(clickedSlot);
        return;
    }

    g_mousePressActive = true;
    g_mouseDragging = false;
    g_mousePressedSlot = clickedSlot;
    g_mousePressScreenPoint = screenPt;
    g_mousePressSelected = g_selected;
    g_mousePressAnimOffset = g_animOffset;
    g_animActive = false;
}

static void UiHandleSettingsChanged()
{
    LoadTaskSwitcherSettings();
    g_selected = g_groups.empty() ? 0 : std::max(0, std::min(
        static_cast<int>(g_groups.size()) - 1, g_selected));
    UpdateSelectorLayoutForMonitor();

    for (auto& group : g_groups)
    {
        if (group.surfaceBrushNormal)
        {
            group.surfaceBrushNormal->Release();
            group.surfaceBrushNormal = nullptr;
        }
        if (group.surfaceBrushSelected)
        {
            group.surfaceBrushSelected->Release();
            group.surfaceBrushSelected = nullptr;
        }
    }
    if (g_selector && IsWindow(g_selector))
    {
        if (IsSelectorActive() && !IsSelectionExpansionActive())
        {
            if (g_frostedBackdrop->Prepare(g_selector, g_frostedBlurAmount,
                                           IsFrostedBackgroundActive()))
            {
                g_frostedBackdrop->SetOpacity(g_sceneOpacity);
                g_frostedBackdrop->SyncGeometry(
                    g_selector,
                    GetSelectorCornerRadiusPx(g_runtimeSelectorWidth,
                                              g_runtimeSelectorHeight));
            }
        }
        else
        {
            g_frostedBackdrop->Hide();
        }
        UnregisterAllThumbnails();
        g_staticSelectionAnimating = false;
        g_staticPreviousSelected = -1;
        g_animActive = false;
        g_animOffset = 0.0f;
        ApplySelectorVisuals(g_selector);
        UpdateSelectorSurfaceTransform();
        UpdateSelectorControls();
        InvalidateRect(g_selector, nullptr, FALSE);
        RequestFrame();
    }
}

static void HandleUiCommand(const MSG& msg)
{
    switch (msg.message)
    {
    case WM_UI_OPEN:
        UiOpen(static_cast<LONG>(msg.wParam), (msg.lParam & kUiOpenShift) != 0,
               (msg.lParam & kUiOpenFromHotkey) != 0);
        break;

    case WM_UI_NAVIGATE:
        if (!UiCommandMatchesSession(msg.wParam))
            break;
        MarkSelectorActivity();
        if (msg.lParam < 0) SelectPrevious();
        else SelectNext();
        break;

    case WM_UI_CONFIRM:
        if (static_cast<LONG>(msg.wParam) == g_uiSessionId)
            ConfirmSelection();
        break;

    case WM_UI_CANCEL:
        if (static_cast<LONG>(msg.wParam) == g_uiSessionId)
            CancelSelection();
        break;

    case WM_UI_MOUSE_MOVE:
        UiHandleMouseMove();
        break;

    case WM_UI_MOUSE_BUTTON:
    {
        POINT* postedPoint = reinterpret_cast<POINT*>(msg.lParam);
        if (postedPoint)
        {
            const POINT pt = *postedPoint;
            delete postedPoint;
            UiHandleMouseButton(static_cast<UINT>(msg.wParam), pt);
        }
        break;
    }

    case WM_UI_MOUSE_WHEEL:
    {
        if (!IsSelectorActive())
            break;
        MarkSelectorActivity();
        short delta = static_cast<short>(LOWORD(msg.wParam));
        if (delta > 0)
            SelectNextSmooth(1);
        else if (delta < 0)
            SelectPreviousSmooth(1);
        break;
    }

    case WM_UI_SETTINGS:
        UiHandleSettingsChanged();
        break;
    }
}


static bool InputSessionActive()
{
    return g_inputSessionId != 0 &&
           InterlockedCompareExchange(&g_sessionActive, 0, 0) == g_inputSessionId;
}

static void SyncInputSession()
{
    if (g_inputSessionId != 0 && !InputSessionActive())
        ClearSelectorKeyboardSession();
}

static void InputEndSession(UINT command)
{
    LONG id = g_inputSessionId;
    if (id == 0)
        return;
    InterlockedCompareExchange(&g_sessionActive, 0, id);
    if (g_modifierReleasePolling)
    {
        g_modifierReleasePolling = false;
        if (g_inputControlWnd)
            KillTimer(g_inputControlWnd, kModifierReleasePollTimerId);
    }
    ClearSelectorKeyboardSession();
    PostUiCommand(command, static_cast<WPARAM>(id), 0);
}

static bool SessionModifierReleased()
{
    if (g_sessionModifier == ModifierSession::LeftAlt)
        return !g_altLeftDown;

    if (g_sessionModifier == ModifierSession::RightAlt)
        return !g_altRightDown;

    if (g_sessionModifier == ModifierSession::ControlAlt)
        return !g_altLeftDown && !g_altRightDown &&
               !g_ctrlLeftDown && !g_ctrlRightDown;

    return false;
}

static void SendAltMenuMaskIfNeeded()
{
    if (!g_altMenuMaskPending)
        return;

    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = 0xE8;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 0xE8;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
    g_altMenuMaskPending = false;
}

static void OnModifierReleased()
{
    if (InputSessionActive() && SessionModifierReleased())
        InputEndSession(WM_UI_CONFIRM);
    g_altGrActive = IsAltGrPhysicallyDown();
}

static bool StartInputSession(bool leftAlt, bool rightAlt, bool ctrlHeld,
                              bool shift, bool fromHotkey)
{
    const bool controlAltHeld = ctrlHeld;
    LONG id = InterlockedIncrement(&g_nextSessionId);
    if (id == 0)
        id = InterlockedIncrement(&g_nextSessionId);

    g_inputSessionId = id;
    InterlockedExchange(&g_sessionActive, id);
    const bool altGrSession = rightAlt && ctrlHeld && !leftAlt;
    g_sessionModifier = altGrSession
        ? ModifierSession::RightAlt
        : (controlAltHeld ? ModifierSession::ControlAlt
                          : (leftAlt ? ModifierSession::LeftAlt
                                     : ModifierSession::RightAlt));
    g_altGrActive = rightAlt && ctrlHeld;

    const bool posted = PostUiCommand(
        WM_UI_OPEN, static_cast<WPARAM>(id),
        (shift ? kUiOpenShift : 0) | (fromHotkey ? kUiOpenFromHotkey : 0));
    if (posted)
    {
        g_altMenuMaskPending = !g_altGrActive;
        if (g_inputControlWnd)
        {
            g_modifierReleasePolling = true;
            g_modifierReleaseCount = 0;
            if (!SetTimer(g_inputControlWnd, kModifierReleasePollTimerId,
                          kModifierReleasePollMs, nullptr))
            {
                Wh_Log(L"SetTimer for modifier-release polling failed: %lu",
                       GetLastError());
                g_modifierReleasePolling = false;
            }
        }
        return true;
    }

    InterlockedCompareExchange(&g_sessionActive, 0, id);
    ClearSelectorKeyboardSession();
    return false;
}

static LRESULT CALLBACK MouseHook(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode != HC_ACTION || !lParam ||
        InterlockedCompareExchange(&g_uiSelectorOpen, 0, 0) == 0)
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);

    const MSLLHOOKSTRUCT* mouse = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);

    if (wParam == WM_MOUSEMOVE)
    {
        LONG64 packed = static_cast<LONG64>(
            (static_cast<ULONG64>(static_cast<ULONG>(mouse->pt.y)) << 32) |
            static_cast<ULONG64>(static_cast<ULONG>(mouse->pt.x)));
        InterlockedExchange64(&g_lastMousePt, packed);
        if (InterlockedExchange(&g_mouseMovePending, 1) == 0)
        {
            if (!PostUiCommand(WM_UI_MOUSE_MOVE, 0, 0))
                InterlockedExchange(&g_mouseMovePending, 0);
        }
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN ||
        wParam == WM_MBUTTONDOWN || wParam == WM_NCLBUTTONDOWN ||
        wParam == WM_NCRBUTTONDOWN || wParam == WM_NCMBUTTONDOWN)
    {
        POINT* point = new (std::nothrow) POINT(mouse->pt);
        if (!point || !PostUiCommand(
                WM_UI_MOUSE_BUTTON, wParam,
                reinterpret_cast<LPARAM>(point)))
        {
            delete point;
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }
        return 1;
    }

    if (wParam == WM_LBUTTONUP)
    {
        POINT* point = new (std::nothrow) POINT(mouse->pt);
        if (!point || !PostUiCommand(
                WM_UI_MOUSE_BUTTON, WM_LBUTTONUP,
                reinterpret_cast<LPARAM>(point)))
        {
            delete point;
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        }
        return 1;
    }

    if (wParam == WM_RBUTTONUP || wParam == WM_MBUTTONUP ||
        wParam == WM_NCLBUTTONUP || wParam == WM_NCRBUTTONUP ||
        wParam == WM_NCMBUTTONUP)
    {
        return 1;
    }

    if (wParam == WM_MOUSEWHEEL)
    {
        short delta = static_cast<short>(HIWORD(mouse->mouseData));
        if (!PostUiCommand(WM_UI_MOUSE_WHEEL,
                           static_cast<WPARAM>(static_cast<USHORT>(delta)), 0))
            return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
        return 1;
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}


static void InputSyncModifiersFromSystem()
{
    g_altLeftDown = (GetAsyncKeyState(VK_LMENU) & 0x8000) != 0;
    g_altRightDown = (GetAsyncKeyState(VK_RMENU) & 0x8000) != 0;
    g_ctrlLeftDown = (GetAsyncKeyState(VK_LCONTROL) & 0x8000) != 0;
    g_ctrlRightDown = (GetAsyncKeyState(VK_RCONTROL) & 0x8000) != 0;
    g_altGrActive = IsAltGrPhysicallyDown();
}

static void InputHandleForwardedHotkey(WPARAM flags)
{
    if (InterlockedCompareExchange(&g_shutdownRequested, 0, 0) != 0)
        return;
    if (InterlockedCompareExchange(&g_selectionTransitionActive, 0, 0) != 0)
        return;

    SyncInputSession();
    const bool shift = (flags & kHotkeyFlagBackwards) != 0;

    if (InputSessionActive())
    {
        PostUiCommand(WM_UI_NAVIGATE, static_cast<WPARAM>(g_inputSessionId),
                      static_cast<LPARAM>(shift ? -1 : 1));
        return;
    }

    InputSyncModifiersFromSystem();
    bool leftAlt = g_altLeftDown;
    const bool rightAlt = g_altRightDown;
    if (!leftAlt && !rightAlt)
    {
        g_altLeftDown = true;
        leftAlt = true;
    }
    const bool ctrlHeld = g_ctrlLeftDown || g_ctrlRightDown ||
                          (flags & kHotkeyFlagCtrl) != 0;

    if (!StartInputSession(leftAlt, rightAlt, ctrlHeld, shift, true))
        return;

}

static void InputPollModifierRelease(HWND control)
{
    if (!g_modifierReleasePolling || !InputSessionActive())
    {
        g_modifierReleasePolling = false;
        KillTimer(control, kModifierReleasePollTimerId);
        SyncInputSession();
        return;
    }

    InputSyncModifiersFromSystem();
    if (!SessionModifierReleased())
    {
        g_modifierReleaseCount = 0;
        return;
    }
    if (++g_modifierReleaseCount < kModifierReleaseTicks)
        return;

    g_modifierReleasePolling = false;
    KillTimer(control, kModifierReleasePollTimerId);
    SendAltMenuMaskIfNeeded();
    OnModifierReleased();
}

static LRESULT CALLBACK InputControlProc(HWND hwnd, UINT message, WPARAM wParam,
                                         LPARAM lParam)
{
    if (g_hotkeyMessage != 0 && message == g_hotkeyMessage)
    {
        InputHandleForwardedHotkey(wParam);
        return 0;
    }
    if (message == WM_TIMER && wParam == kModifierReleasePollTimerId)
    {
        InputPollModifierRelease(hwnd);
        return 0;
    }
    if (message == WM_TIMER && wParam == kActivationRetryTimerId)
    {
        InputRetryActivation(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// THREADS

static DWORD WINAPI InputThreadProc(LPVOID)
{
    SetThreadPerMonitorAwareV2();

    MSG message = {};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    InputResetKeyboardState();

    bool ok = false;
    WNDCLASSEXW controlClass = {};
    controlClass.cbSize = sizeof(controlClass);
    controlClass.lpfnWndProc = InputControlProc;
    controlClass.hInstance = g_hModule;
    controlClass.lpszClassName = kInputControlClass;
    const bool controlClassRegistered = RegisterClassExW(&controlClass) != 0;
    if (!controlClassRegistered)
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
    HWND control = controlClassRegistered
        ? CreateWindowExW(0, kInputControlClass, kInputControlTitleIdle, 0,
                          0, 0, 0, 0, HWND_MESSAGE, nullptr, g_hModule, nullptr)
        : nullptr;
    if (control && g_hotkeyMessage != 0)
    {
        ChangeWindowMessageFilterEx(control, g_hotkeyMessage, MSGFLT_ALLOW,
                                    nullptr);
    }
    if (!control)
    {
        if (controlClassRegistered)
        {
            Wh_Log(L"Input control window creation failed: %lu", GetLastError());
            UnregisterClassW(kInputControlClass, g_hModule);
        }
    }
    else
    {
        g_inputControlWnd = control;
        ok = true;
    }
    if (ok && control)
        SetWindowTextW(control, kInputControlTitleReady);

    InterlockedExchange(&g_inputInitOk, ok ? 1 : 0);
    SetEvent(g_inputReadyEvent);

    if (ok)
    {
        while (GetMessageW(&message, nullptr, 0, 0) > 0)
        {
            if (message.message == WM_IN_ACTIVATE)
            {
                const HWND target = reinterpret_cast<HWND>(message.wParam);
    
                ActivateWindowOnInputThread(control, target);
    
                continue;
            }
            if (message.message == WM_IN_MOUSEHOOK)
            {
                if (message.wParam != 0)
                {
                    if (!g_mouseHook)
                    {
                        SetLastError(ERROR_SUCCESS);
                        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook,
                                                        g_hModule, 0);
                        if (!g_mouseHook && GetLastError() == ERROR_MOD_NOT_FOUND)
                        {
                            SetLastError(ERROR_SUCCESS);
                            g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook,
                                                            nullptr, 0);
                        }
                        if (!g_mouseHook)
                            Wh_Log(L"SetWindowsHookEx(WH_MOUSE_LL) failed: %lu",
                                   GetLastError());
                    }
                }
                else if (g_mouseHook)
                {
                    UnhookWindowsHookEx(g_mouseHook);
                    g_mouseHook = nullptr;
                }
                continue;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    EndRestoreWithoutDwmTransition(nullptr);
    if (control)
        SetWindowTextW(control, kInputControlTitleIdle);
    g_modifierReleasePolling = false;
    if (g_mouseHook)
    {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    g_inputControlWnd = nullptr;
    if (control)
        DestroyWindow(control);
    if (controlClassRegistered)
        UnregisterClassW(kInputControlClass, g_hModule);
    return 0;
}

static void ResolveMmcssFunctions()
{
    if (g_mmcssResolved)
        return;
    g_mmcssResolved = true;
    HMODULE avrt = GetModuleHandleW(L"avrt.dll");
    if (!avrt)
        avrt = LoadLibraryW(L"avrt.dll");
    if (!avrt)
        return;
    g_pAvSetMmThreadCharacteristics =
        reinterpret_cast<AvSetMmThreadCharacteristicsFn>(
            GetProcAddress(avrt, "AvSetMmThreadCharacteristicsW"));
    g_pAvRevertMmThreadCharacteristics =
        reinterpret_cast<AvRevertMmThreadCharacteristicsFn>(
            GetProcAddress(avrt, "AvRevertMmThreadCharacteristics"));
}

static void BeginUiThreadBoost()
{
    if (g_mmcssActive)
        return;
    ResolveMmcssFunctions();
    if (!g_pAvSetMmThreadCharacteristics ||
        !g_pAvRevertMmThreadCharacteristics)
        return;
    DWORD taskIndex = 0;
    HANDLE handle = g_pAvSetMmThreadCharacteristics(L"Pro Audio", &taskIndex);
    if (!handle)
        return;
    g_mmcssHandle = handle;
    g_mmcssPrevPriority = GetThreadPriority(GetCurrentThread());
    g_mmcssActive = true;
}

static void EndUiThreadBoost()
{
    if (!g_mmcssActive)
        return;
    if (g_pAvRevertMmThreadCharacteristics && g_mmcssHandle)
        g_pAvRevertMmThreadCharacteristics(g_mmcssHandle);
    g_mmcssHandle = nullptr;
    // Restore the priority the thread had before MMCSS raised it.
    SetThreadPriority(GetCurrentThread(), g_mmcssPrevPriority);
    g_mmcssActive = false;
}

static bool InitializeUiThreadState()
{
    g_frostedBackdrop.emplace();
    LoadTaskSwitcherSettings();
    if (!RegisterSelectorClasses())
        return false;

    POINT origin = { 0, 0 };
    UpdateUIScaleForMonitor(MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY));

    InitFramePump();
    if (!InitializePersistentSelector())
        return false;

    RegisterUserWindow(GetForegroundWindow(), true);

    g_winEventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                     nullptr, ForegroundWinEventProc, 0, 0,
                                     WINEVENT_OUTOFCONTEXT);
    if (!g_winEventHook)
        Wh_Log(L"SetWinEventHook failed: %lu", GetLastError());
    return true;
}

static void ShutdownUiThreadState()
{
    if (g_winEventHook)
    {
        UnhookWinEvent(g_winEventHook);
        g_winEventHook = nullptr;
    }
    if (g_foregroundRetryTimer)
    {
        KillTimer(nullptr, g_foregroundRetryTimer);
        g_foregroundRetryTimer = 0;
    }
    g_foregroundRetryWindow = nullptr;

    if (g_selector || g_state != SelectorState::Idle)
        EmergencyCloseSelector();
    else
        CleanupKeyboardState();

    EndUiThreadBoost();
    ShutdownPersistentSelector();
    ShutdownFramePump();
    UnregisterSelectorClasses();

    g_userWindows.clear();
    g_groups.clear();
    g_selected = 0;
    g_state = SelectorState::Idle;

    g_getDpiForMonitor = nullptr;
    if (g_shcoreApi)
    {
        FreeLibrary(g_shcoreApi);
        g_shcoreApi = nullptr;
    }
}

static DWORD WINAPI UiThreadProc(LPVOID)
{
    g_uiThreadId = GetCurrentThreadId();
    SetThreadPerMonitorAwareV2();

    MSG message = {};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    bool ok = InitializeUiThreadState();
    InterlockedExchange(&g_uiInitOk, ok ? 1 : 0);
    SetEvent(g_uiReadyEvent);

    if (ok)
    {
        bool running = true;
        while (running)
        {
            const DWORD handleCount = g_frameTimer ? 1 : 0;
            const DWORD wait = MsgWaitForMultipleObjectsEx(
                handleCount, handleCount ? &g_frameTimer : nullptr,
                INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            if (wait == WAIT_FAILED)
                break;
            if (handleCount && wait == WAIT_OBJECT_0)
                RunFrame();
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
            {
                if (message.message == WM_QUIT)
                {
                    running = false;
                    break;
                }
                if (IsUiThreadCommand(message))
                {
                    HandleUiCommand(message);
                    continue;
                }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
    }

    ShutdownUiThreadState();
    return 0;
}

static const DWORD kWorkerStartTimeoutMs = 15000;
static const DWORD kWorkerStopTimeoutMs = 5000;

static bool StartWorkerThread(LPTHREAD_START_ROUTINE proc, HANDLE* outThread,
                              DWORD* outThreadId, HANDLE* outEvent,
                              volatile LONG* okFlag)
{
    HANDLE readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent)
    {
        Wh_Log(L"CreateEvent for worker thread failed: %lu", GetLastError());
        return false;
    }
    *outEvent = readyEvent;

    DWORD threadId = 0;
    HANDLE thread = CreateThread(nullptr, 0, proc, nullptr, 0, &threadId);
    if (!thread)
    {
        Wh_Log(L"CreateThread for worker failed: %lu", GetLastError());
        CloseHandle(readyEvent);
        *outEvent = nullptr;
        return false;
    }

    HANDLE waits[2] = { readyEvent, thread };
    DWORD result = WaitForMultipleObjects(2, waits, FALSE, kWorkerStartTimeoutMs);
    if (result == WAIT_TIMEOUT)
    {
        Wh_Log(L"Worker thread %lu did not become ready in time", threadId);
        InterlockedExchange(&g_shutdownRequested, 1);
        const ULONGLONG stopDeadline = GetTickCount64() + kWorkerStopTimeoutMs;
        while (WaitForSingleObject(thread, 0) == WAIT_TIMEOUT &&
               GetTickCount64() < stopDeadline)
        {
            if (PostThreadMessageW(threadId, WM_QUIT, 0, 0))
                break;
            Sleep(10);
        }
        const DWORD stopResult =
            WaitForSingleObject(thread, kWorkerStopTimeoutMs);
        *outEvent = nullptr;
        if (stopResult == WAIT_OBJECT_0)
        {
            CloseHandle(thread);
            CloseHandle(readyEvent);
        }
        if (stopResult != WAIT_OBJECT_0)
            Wh_Log(L"Worker thread %lu did not stop after startup timeout", threadId);
        // If the worker is still stuck in initialization, the caller treats
        // startup failure as fatal and exits this isolated tool-mod process.
        // Keep the ready-event handle alive until that process exit so the
        // worker cannot signal a closed handle while unwinding.
        return false;
    }
    bool ok = (result == WAIT_OBJECT_0) &&
              InterlockedCompareExchange(okFlag, 0, 0) == 1;
    if (!ok)
    {
        Wh_Log(L"Worker thread %lu failed during initialization", threadId);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        CloseHandle(readyEvent);
        *outEvent = nullptr;
        return false;
    }

    *outThread = thread;
    *outThreadId = threadId;
    return true;
}

// TOOL MOD

BOOL WhTool_ModInit()
{

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&SelectorWndProc), &g_hModule);
    if (!g_hModule)
    {
        Wh_Log(L"Tool mod could not resolve its module handle: %lu", GetLastError());
        return FALSE;
    }

    InterlockedExchange(&g_shutdownRequested, 0);
    InterlockedExchange(&g_sessionActive, 0);
    InterlockedExchange(&g_uiSelectorOpen, 0);
    InterlockedExchange(&g_mouseMovePending, 0);
    g_state = SelectorState::Idle;
    InitHotkeyMessage();

    DWORD uiThreadId = 0;
    if (!StartWorkerThread(UiThreadProc, &g_uiThread, &uiThreadId,
                           &g_uiReadyEvent, &g_uiInitOk))
    {
        Wh_Log(L"UI worker thread startup failed");
        return FALSE;
    }
    g_uiThreadId = uiThreadId;

    if (!StartWorkerThread(InputThreadProc, &g_inputThread, &g_inputThreadId,
                           &g_inputReadyEvent, &g_inputInitOk))
    {
        Wh_Log(L"Input worker thread startup failed");
        InterlockedExchange(&g_shutdownRequested, 1);
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_uiThread, kWorkerStopTimeoutMs) != WAIT_TIMEOUT)
        {
            CloseHandle(g_uiThread);
            CloseHandle(g_uiReadyEvent);
        }
        g_uiThread = nullptr;
        g_uiReadyEvent = nullptr;
        g_uiThreadId = 0;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged()
{
    PostUiCommand(WM_UI_SETTINGS, 0, 0);
}

void WhTool_ModUninit()
{
    InterlockedExchange(&g_shutdownRequested, 1);

    bool threadTimedOut = false;
    if (g_inputThread)
    {
        PostThreadMessageW(g_inputThreadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_inputThread, kWorkerStopTimeoutMs) == WAIT_TIMEOUT)
        {
            Wh_Log(L"Input thread did not stop in time");
            threadTimedOut = true;
        }
        else
            CloseHandle(g_inputThread);
        g_inputThread = nullptr;
    }

    if (g_uiThread)
    {
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_uiThread, kWorkerStopTimeoutMs) == WAIT_TIMEOUT)
        {
            Wh_Log(L"UI thread did not stop in time");
            threadTimedOut = true;
        }
        else
            CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    if (threadTimedOut)
        return;

    if (g_inputReadyEvent)
    {
        CloseHandle(g_inputReadyEvent);
        g_inputReadyEvent = nullptr;
    }
    if (g_uiReadyEvent)
    {
        CloseHandle(g_uiReadyEvent);
        g_uiReadyEvent = nullptr;
    }
    g_inputThreadId = 0;
    g_uiThreadId = 0;
}

// //////////////////////////////////////////////////////////////////////////////

static const WCHAR kAltTabThreadName[] = L"Immersive Shell";
static const DWORD kFindAltTabThreadIntervalMs = 2000;
static const DWORD kFindAltTabThreadMaxIntervalMs = 60000;
static const DWORD kWaitForTaskbarIntervalMs = 1000;

static HHOOK g_messageHook = nullptr;
static HANDLE g_messageHookThread = nullptr;
static volatile LONG g_messageHookCalls = 0;
static HANDLE g_explorerStopEvent = nullptr;
static HANDLE g_explorerThread = nullptr;
static bool g_isExplorer = false;

static void InitHotkeyMessage()
{
    if (!g_hotkeyMessage)
        g_hotkeyMessage = RegisterWindowMessageW(kHotkeyMessageName);
}
static DWORD g_trustedControlPid = 0;

static bool IsControlOwnerTrusted(DWORD processId)
{
    DWORD ownerSession = 0;
    DWORD currentSession = 0;
    if (!ProcessIdToSessionId(processId, &ownerSession) ||
        !ProcessIdToSessionId(GetCurrentProcessId(), &currentSession) ||
        ownerSession != currentSession)
        return false;

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process)
        return false;

    WCHAR path[MAX_PATH * 2] = {};
    DWORD length = ARRAYSIZE(path);
    const BOOL ok = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);

    if (!ok || length == 0)
        return false;

    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;

    return _wcsicmp(name, L"windhawk.exe") == 0 ||
        _wcsicmp(name, L"windhawk-mod.exe") == 0;
}

static bool ForwardHotkey(WPARAM flags)
{
    if (!g_hotkeyMessage)
        return false;

    HWND control = FindWindowExW(HWND_MESSAGE, nullptr, kInputControlClass,
                                 kInputControlTitleReady);
    if (!control)
        return false;

    DWORD processId = 0;
    GetWindowThreadProcessId(control, &processId);
    if (!processId || IsHungAppWindow(control))
        return false;
    if (processId != g_trustedControlPid)
    {
        if (!IsControlOwnerTrusted(processId))
            return false;
        g_trustedControlPid = processId;
    }
    if (!AllowSetForegroundWindow(processId))
        Wh_Log(L"Explorer could not grant foreground permission to process %lu",
               processId);

    return PostMessageW(control, g_hotkeyMessage, flags, 0) != FALSE;
}

static LRESULT CALLBACK GetMessageProc(int code, WPARAM wParam, LPARAM lParam)
{
    InterlockedIncrement(&g_messageHookCalls);

    MSG* msg = reinterpret_cast<MSG*>(lParam);
    if (code == HC_ACTION && wParam == PM_REMOVE && msg &&
        msg->message == WM_HOTKEY && HIWORD(msg->lParam) == VK_TAB)
    {
        const UINT modifiers = LOWORD(msg->lParam);
        if ((modifiers & MOD_ALT) != 0 && (modifiers & MOD_WIN) == 0)
        {
            WPARAM flags = 0;
            if (modifiers & MOD_SHIFT)
                flags |= kHotkeyFlagBackwards;
            if (modifiers & MOD_CONTROL)
                flags |= kHotkeyFlagCtrl;
            if (ForwardHotkey(flags))
            {
                msg->message = WM_NULL;
            }
        }
    }

    const LRESULT result = CallNextHookEx(nullptr, code, wParam, lParam);
    InterlockedDecrement(&g_messageHookCalls);
    return result;
}

static DWORD FindAltTabThread()
{
    DWORD found = 0;
    const DWORD processId = GetCurrentProcessId();
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return found;

    THREADENTRY32 entry = {};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Thread32First(snapshot, &entry); more && !found;
         more = Thread32Next(snapshot, &entry))
    {
        if (entry.th32OwnerProcessID != processId)
            continue;
        HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE,
                                   entry.th32ThreadID);
        if (!thread)
            continue;
        PWSTR name = nullptr;
        if (SUCCEEDED(GetThreadDescription(thread, &name)) && name &&
            wcscmp(name, kAltTabThreadName) == 0)
        {
            found = entry.th32ThreadID;
        }
        if (name)
            LocalFree(name);
        CloseHandle(thread);
    }

    CloseHandle(snapshot);
    return found;
}

static bool HookAltTabThread()
{
    const DWORD threadId = FindAltTabThread();
    if (!threadId)
        return false;
    HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, threadId);
    if (!thread)
        return false;
    HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageProc, nullptr, threadId);
    if (!hook)
    {
        Wh_Log(L"SetWindowsHookEx(WH_GETMESSAGE) failed: %lu", GetLastError());
        CloseHandle(thread);
        return false;
    }
    Wh_Log(L"Hooked explorer thread %lu (%s)", threadId, kAltTabThreadName);
    g_messageHook = hook;
    g_messageHookThread = thread;
    return true;
}

static void UnhookAltTabThread()
{
    if (g_messageHook)
    {
        UnhookWindowsHookEx(g_messageHook);
        g_messageHook = nullptr;
    }
    if (g_messageHookThread)
    {
        CloseHandle(g_messageHookThread);
        g_messageHookThread = nullptr;
    }

    while (InterlockedCompareExchange(&g_messageHookCalls, 0, 0) > 0)
        Sleep(1);
}

static DWORD WINAPI ExplorerThreadProc(LPVOID)
{
    for (;;)
    {
        if (HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr))
        {
            DWORD processId = 0;
            GetWindowThreadProcessId(taskbar, &processId);
            if (processId != GetCurrentProcessId())
            {
                Wh_Log(L"Not the shell process, nothing to do");
                return 0;
            }
            break;
        }
        if (WaitForSingleObject(g_explorerStopEvent, kWaitForTaskbarIntervalMs) != WAIT_TIMEOUT)
            return 0;
    }

    DWORD interval = kFindAltTabThreadIntervalMs;
    bool loggedMissing = false;
    for (;;)
    {
        if (!g_messageHook)
        {
            if (!HookAltTabThread() && !loggedMissing)
            {
                Wh_Log(L"Explorer thread \"%s\" not found yet", kAltTabThreadName);
                loggedMissing = true;
            }
        }
        else
        {
            loggedMissing = false;
        }

        const HANDLE events[] = { g_explorerStopEvent, g_messageHookThread };
        const DWORD result = WaitForMultipleObjects(
            g_messageHook ? 2 : 1, events, FALSE,
            g_messageHook ? INFINITE : interval);
        if (result == WAIT_TIMEOUT)
        {
            interval = std::min(interval * 2, kFindAltTabThreadMaxIntervalMs);
        }
        else if (result == WAIT_OBJECT_0 + 1)
        {
            UnhookAltTabThread();
            loggedMissing = false;
            interval = kFindAltTabThreadIntervalMs;
        }
        else
        {
            break;
        }
    }

    UnhookAltTabThread();
    return 0;
}

static void StopExplorerPart()
{
    if (g_explorerThread)
    {
        SetEvent(g_explorerStopEvent);
        WaitForSingleObject(g_explorerThread, INFINITE);
        CloseHandle(g_explorerThread);
        g_explorerThread = nullptr;
    }
    if (g_explorerStopEvent)
    {
        CloseHandle(g_explorerStopEvent);
        g_explorerStopEvent = nullptr;
    }
}

static void StartExplorerPart()
{
    if (g_explorerThread)
        return;

    g_explorerStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_explorerStopEvent)
    {
        Wh_Log(L"CreateEvent for Explorer monitor failed: %lu", GetLastError());
        return;
    }
    g_explorerThread = CreateThread(nullptr, 0, ExplorerThreadProc, nullptr, 0, nullptr);
    if (!g_explorerThread)
    {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        StopExplorerPart();
    }
}

static bool IsExplorerProcess()
{
    WCHAR path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path))
        return false;
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"explorer.exe") == 0;
}

static BOOL ExplorerModInit()
{
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&SelectorWndProc),
                            &g_hModule) || !g_hModule)
    {
        Wh_Log(L"Explorer could not resolve the mod module handle: %lu",
               GetLastError());
        return FALSE;
    }
    InitHotkeyMessage();
    StartExplorerPart();
    return TRUE;
}

static void ExplorerModUninit()
{
    StopExplorerPart();
}

// //////////////////////////////////////////////////////////////////////////////

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    if (IsExplorerProcess()) {
        g_isExplorer = true;
        return ExplorerModInit();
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
    if (g_isExplorer) {
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        ExplorerModUninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
