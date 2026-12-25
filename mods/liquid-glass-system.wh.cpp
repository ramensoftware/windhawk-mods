// ==WindhawkMod==
// @id              liquid-glass-system
// @name            Liquid Glass System (All-in-One Neutral Glass)
// @name:es         Sistema Liquid Glass (Cristal Neutro Todo-en-Uno)
// @description     Self-contained neutral Liquid Glass for Windows 11 (70% transparent, 30% blur, zero blue tint): Taskbar, Start Menu, Search, Quick Settings, File Explorer, menus, dialogs, and water-bounce borders.
// @description:es  Cristal líquido neutro autónomo para Windows 11 (70% transparente, 30% blur, sin tonos azulados): barra, Inicio, Búsqueda, Configuración rápida, Explorador, menús, diálogos y bordes con física de agua.
// @version         3.1.0
// @author          abderosa7-blip
// @github          https://github.com/abderosa7-blip
// @homepage        https://github.com/abderosa7-blip/liquid-glass-windhawk
// @donateUrl       https://www.paypal.com/donate/?business=6KK84LKXZEK24&no_recurring=0&item_name=Liquid+Glass+System+for+Windhawk&currency_code=USD
// @license         MIT
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @include         rundll32.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -luxtheme -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Liquid Glass System v3.1 (All-in-One Neutral Glass)

A **completely self-contained, zero-dependency** Windhawk mod for Windows 11 (24H2+) that delivers a **neutral crystal Liquid Glass** aesthetic (zero blue/cyan tint, default **70% transparent / 30% blur**) across the entire Windows shell — **without requiring any other Windhawk mod or PDB symbol downloads**.

![Windows 11 Search with Neutral Liquid Glass](https://raw.githubusercontent.com/abderosa7-blip/liquid-glass-windhawk/main/screenshots/search-glass.png)

![Search Options Frosted Glass Menu](https://raw.githubusercontent.com/abderosa7-blip/liquid-glass-windhawk/main/screenshots/search-options-menu.png)

## What is included in this single mod

- **Taskbar (`explorer.exe`)**: neutral frosted taskbar frame, tooltips, hover flyouts, overflow panel, Alt+Tab switcher, Snap picker, Volume/Brightness OSD, and discrete hover bounce on taskbar buttons.
- **Start Menu (`StartMenuExperienceHost.exe`)**: unified neutral glass shell, clean borders, and subtle taskbar-matched tile hover & spring bounce.
- **Windows Search (`SearchHost.exe`)**: neutral glass outer frame plus built-in WebView2 styling (readable frosted `#menuContainer` dropdown, single rounded `Options` tooltip hiding duplicate CSS pseudo-tooltips, zero cursor-corner spotlight, and compact Quick Searches pills).
- **Notification Center, Calendar, Quick Settings & Media (`ShellExperienceHost.exe`, `ShellHost.exe`)**: transparent inner layers, unified glass cards, and bouncy toggle/media buttons.
- **File Explorer & Desktop Context Menus (`explorer.exe`)**: WinUI 3 glass toolbar/tabs/address bar, rounded menu flyouts, neutral acrylic client-area backdrop (`CabinetWClass`, skipping Control Panel), and alpha-aware GDI text rendering so labels stay razor-sharp over translucent glass.
- **Native Menus (`PopupWindowSiteBridge`, `#32768`) & Top-Level System Dialogs (`#32770`)**: neutral rounded glass menus and dark transient dialog chrome with **under-damped spring border animation** (`#FFFFFF` → `#888888`).
- **Full Restore on Unload / Settings Change**: tracks original per-window DWM attributes and per-element XAML properties so disabling the mod or toggling any section cleanly reverts its own changes.
- **Dynamic Inter-Window Ambient Light & Optical Edge Refraction**: 100% GPU `Windows.UI.Composition` D2D1 effect graph (zero CPU scraping) that shifts and samples live windows behind the glass for curved-bezel optical refraction, subtle prism dispersion, and reactive ambient glow while staying neutral over pure black/white.

## Notes & Boundaries

- **Security**: never hooks or modifies `consent.exe` (UAC / Secure Desktop).
- **Compatibility / Conflicts (XAML Diagnostics)**: because this mod uses XAML Diagnostics to style UWP XAML Islands and WinUI 3 without PDB symbol downloads, it **cannot run simultaneously** with other XAML Diagnostics consumers in the same shell processes: *Windows 11 Taskbar Styler*, *Windows 11 Start Menu Styler*, *Windows 11 Notification Center Styler*, *Windows 11 File Explorer Styler*, *UWPSpy*, and *TranslucentTB*. Disable those mods/tools when enabling this mod.
- **Difference from existing mods**: rather than duplicating generic theme frameworks, this mod provides a single zero-PDB neutral Liquid Glass system combining custom GPU dual-radius D2D1 effects (live inter-window ambient light bloom via `Blend(SCREEN)` + dynamic light-gathering caustic borders), built-in Search WebView2 styling with duplicate-tooltip suppression, and under-damped spring physics border animation on top-level dialogs and menus.
- **Other apps**: targets only the listed shell processes. Standard dialogs or classic menus spawned by third-party shell extensions hosted inside `explorer.exe` or `rundll32.exe` may inherit the dialog/menu styling.
- **Acknowledgements**: XAML Diagnostics TAP injection, D2D1 `CompositionEffect` blur brush, and GDI alpha text techniques follow established MIT-licensed Windhawk patterns (notably by `m417z` and the Windhawk community).

## Support

Liquid Glass System is free and open source. If it improved your Windows 11 desktop, you can optionally support future updates via PayPal:

- [Donate via PayPal](https://www.paypal.com/donate/?business=6KK84LKXZEK24&no_recurring=0&item_name=Liquid+Glass+System+for+Windhawk&currency_code=USD)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableTaskbar: true
  $name: Style Taskbar, Tooltips & Volume OSD
  $name:es: Estilizar Barra de tareas, Tooltips y OSD de volumen
- enableStartMenu: true
  $name: Style Start Menu
  $name:es: Estilizar Menú Inicio
- enableSearch: true
  $name: Style Windows Search (incl. WebView2)
  $name:es: Estilizar Búsqueda de Windows (incl. WebView2)
- enableNotificationCenter: true
  $name: Style Notification Center, Quick Settings & Media
  $name:es: Estilizar Centro de notificaciones, Configuración rápida y Multimedia
- enableFileExplorer: true
  $name: Style File Explorer & Desktop Context Menus
  $name:es: Estilizar Explorador de archivos y menús contextuales
- enableMenusAndDialogs: true
  $name: Native menus (#32768 / PopupWindowSiteBridge) & dialogs (#32770)
  $name:es: Menús nativos (#32768 / PopupWindowSiteBridge) y diálogos (#32770)
- enableSpecularPulse: true
  $name: Water-bounce spring border animation
  $name:es: Animación de rebote tipo agua (spring) en bordes
- enableDynamicLightRefraction: true
  $name: Dynamic inter-window ambient light & optical edge refraction
  $name:es: Luz ambiental dinámica y refracción óptica en bordes
- ambientLightStrength: 45
  $name: Ambient backdrop light strength % (0–100)
  $name:es: Intensidad de luz ambiental del fondo % (0–100)
- refractionStrength: 50
  $name: Optical light gathering & caustic rim strength % (0–100)
  $name:es: Intensidad de captación de luz y brillo cáustico en bordes % (0–100)
- blurAmount: 9
  $name: Blur amount (0–60, default 9 ≈ 30%)
  $name:es: Intensidad del desenfoque (0–60, predeterminado 9 ≈ 30%)
- tintOpacityPercent: 30
  $name: Glass tint opacity % (5–90, default 30 = 70% transparent)
  $name:es: Opacidad del tinte % (5–90, predeterminado 30 = 70% transparente)
- springStiffness: 520
  $name: Spring stiffness (80–1500)
  $name:es: Rigidez del resorte (80–1500)
- springDamping: 12
  $name: Spring damping (4–80, lower = more bounce)
  $name:es: Amortiguación del resorte (4–80, menor = más rebote)
- animationDurationMs: 520
  $name: Border animation duration in ms (120–2000)
  $name:es: Duración de la animación del borde en ms (120–2000)
- causticColorHex: "FFFFFF"
  $name: Initial specular highlight color (RRGGBB)
  $name:es: Color especular inicial neutro (RRGGBB)
- settledRimColorHex: "888888"
  $name: Settled neutral border color (RRGGBB)
  $name:es: Color del borde en reposo neutro (RRGGBB)
*/
// ==/WindhawkModSettings==

// ============================================================================
// SECTION 1: HEADERS & COMPATIBILITY DEFINITIONS
// ============================================================================

#include <windows.h>
#undef GetCurrentTime

#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dwmapi.h>
#include <ocidl.h>
#include <unknwn.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <weakreference.h>
#include <windhawk_utils.h>
#include <xamlom.h>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace wf = winrt::Windows::Foundation;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wu = winrt::Windows::UI;
namespace wuc = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;

namespace muc = winrt::Microsoft::UI::Composition;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace muxh = winrt::Microsoft::UI::Xaml::Hosting;
namespace muxi = winrt::Microsoft::UI::Xaml::Input;
namespace muxm = winrt::Microsoft::UI::Xaml::Media;
namespace muxs = winrt::Microsoft::UI::Xaml::Shapes;

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWA_USE_HOSTBACKDROPBRUSH
#define DWMWA_USE_HOSTBACKDROPBRUSH 17
#endif
#ifndef DWMWA_COLOR_DEFAULT
#define DWMWA_COLOR_DEFAULT 0xFFFFFFFFu
#endif
#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFEu
#endif
#ifndef DWMWCP_DEFAULT
#define DWMWCP_DEFAULT 0
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMSBT_AUTO
#define DWMSBT_AUTO 0
#endif
#ifndef DWMSBT_NONE
#define DWMSBT_NONE 1
#endif
#ifndef DWMSBT_TRANSIENTWINDOW
#define DWMSBT_TRANSIENTWINDOW 3
#endif

// ============================================================================
// SECTION 2: GLOBAL STATE, SETTINGS & PROCESS DETECTION
// ============================================================================

enum class HostProcess {
    Other,
    Explorer,
    StartMenu,
    Search,
    ShellExperience,
    ShellHost,
    Rundll32,
};

struct Settings {
    std::atomic<bool> enableTaskbar{true};
    std::atomic<bool> enableStartMenu{true};
    std::atomic<bool> enableSearch{true};
    std::atomic<bool> enableNotificationCenter{true};
    std::atomic<bool> enableFileExplorer{true};
    std::atomic<bool> enableMenusAndDialogs{true};
    std::atomic<bool> enableSpecularPulse{true};
    std::atomic<bool> enableDynamicLightRefraction{true};
    std::atomic<int> ambientLightStrength{45};
    std::atomic<int> refractionStrength{50};
    std::atomic<int> blurAmount{9};
    std::atomic<int> tintOpacityPercent{30};
    std::atomic<int> springStiffness{520};
    std::atomic<int> springDamping{12};
    std::atomic<int> animationDurationMs{520};
    std::atomic<COLORREF> causticColorRef{RGB(0xFF, 0xFF, 0xFF)};
    std::atomic<COLORREF> settledRimColorRef{RGB(0x88, 0x88, 0x88)};
};

static Settings g_settings;
static HostProcess g_process = HostProcess::Other;
static DWORD g_selfPid = 0;
static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_reportCompositionDiagAsDisabled{false};

static int ClampInt(int v, int lo, int hi) {
    return (v < lo) ? lo : (v > hi ? hi : v);
}

static COLORREF ParseHexRGBToColorRef(PCWSTR hex, COLORREF fallback) {
    if (!hex || !hex[0]) return fallback;
    if (hex[0] == L'#') hex++;
    unsigned long val = 0;
    int digits = 0;
    for (int i = 0; i < 6 && hex[i]; i++) {
        wchar_t c = hex[i];
        unsigned long d = 0;
        if (c >= L'0' && c <= L'9') {
            d = static_cast<unsigned long>(c - L'0');
        } else if (c >= L'a' && c <= L'f') {
            d = static_cast<unsigned long>(c - L'a' + 10);
        } else if (c >= L'A' && c <= L'F') {
            d = static_cast<unsigned long>(c - L'A' + 10);
        } else {
            return fallback;
        }
        val = (val << 4) | d;
        digits++;
    }
    if (digits != 6) return fallback;
    return RGB(static_cast<int>((val >> 16) & 0xFF),
               static_cast<int>((val >> 8) & 0xFF),
               static_cast<int>(val & 0xFF));
}

static BYTE GetTintAlpha() {
    int pct = ClampInt(g_settings.tintOpacityPercent.load(), 5, 90);
    return static_cast<BYTE>(ClampInt((pct * 255 + 50) / 100, 13, 230));
}

static DWORD GetAcrylicGradientABGR() {
    DWORD a = GetTintAlpha();
    return (a << 24) | 0x001E1E1Eu;  // Neutral #1E1E1E, zero blue tint
}

static bool IsSystemAppsDarkMode() {
    DWORD val = 0;
    DWORD size = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
            &size) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

static void LoadSettings() {
    g_settings.enableTaskbar.store(Wh_GetIntSetting(L"enableTaskbar") != 0);
    g_settings.enableStartMenu.store(Wh_GetIntSetting(L"enableStartMenu") != 0);
    g_settings.enableSearch.store(Wh_GetIntSetting(L"enableSearch") != 0);
    g_settings.enableNotificationCenter.store(
        Wh_GetIntSetting(L"enableNotificationCenter") != 0);
    g_settings.enableFileExplorer.store(
        Wh_GetIntSetting(L"enableFileExplorer") != 0);
    g_settings.enableMenusAndDialogs.store(
        Wh_GetIntSetting(L"enableMenusAndDialogs") != 0);
    g_settings.enableSpecularPulse.store(
        Wh_GetIntSetting(L"enableSpecularPulse") != 0);
    g_settings.enableDynamicLightRefraction.store(
        Wh_GetIntSetting(L"enableDynamicLightRefraction") != 0);

    int ambient = Wh_GetIntSetting(L"ambientLightStrength");
    if (ambient < 0 || ambient > 100) ambient = 45;
    g_settings.ambientLightStrength.store(ambient);

    int refract = Wh_GetIntSetting(L"refractionStrength");
    if (refract < 0 || refract > 100) refract = 50;
    g_settings.refractionStrength.store(refract);

    int blur = Wh_GetIntSetting(L"blurAmount");
    if (blur < 0 || blur > 60) blur = 9;
    g_settings.blurAmount.store(blur);

    int opacity = Wh_GetIntSetting(L"tintOpacityPercent");
    if (opacity < 5 || opacity > 90) opacity = 30;
    g_settings.tintOpacityPercent.store(opacity);

    int stiff = Wh_GetIntSetting(L"springStiffness");
    if (stiff < 80 || stiff > 1500) stiff = 520;
    g_settings.springStiffness.store(stiff);

    int damp = Wh_GetIntSetting(L"springDamping");
    if (damp < 4 || damp > 80) damp = 12;
    g_settings.springDamping.store(damp);

    int dur = Wh_GetIntSetting(L"animationDurationMs");
    if (dur < 120 || dur > 2000) dur = 520;
    g_settings.animationDurationMs.store(dur);

    auto caustic = WindhawkUtils::StringSetting::make(L"causticColorHex");
    g_settings.causticColorRef.store(
        ParseHexRGBToColorRef(caustic.get(), RGB(0xFF, 0xFF, 0xFF)));

    auto settled = WindhawkUtils::StringSetting::make(L"settledRimColorHex");
    g_settings.settledRimColorRef.store(
        ParseHexRGBToColorRef(settled.get(), RGB(0x88, 0x88, 0x88)));
}

static HostProcess DetectHostProcess() {
    wchar_t path[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return HostProcess::Other;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? (name + 1) : path;
    if (_wcsicmp(name, L"explorer.exe") == 0) return HostProcess::Explorer;
    if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) {
        return HostProcess::StartMenu;
    }
    if (_wcsicmp(name, L"SearchHost.exe") == 0) return HostProcess::Search;
    if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) {
        return HostProcess::ShellExperience;
    }
    if (_wcsicmp(name, L"ShellHost.exe") == 0) return HostProcess::ShellHost;
    if (_wcsicmp(name, L"rundll32.exe") == 0) return HostProcess::Rundll32;
    return HostProcess::Other;
}

static HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                            &module)) {
        return nullptr;
    }
    return module;
}

static HMODULE GetModuleFromAddress(void* address) {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(address), &module)) {
        return nullptr;
    }
    return module;
}

static std::wstring GetModulePathStr(HMODULE module) {
    if (!module) return L"";
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD len = GetModuleFileNameW(module, path.data(),
                                       static_cast<DWORD>(path.size()));
        if (len == 0) return L"";
        if (len == path.size()) {
            path.resize(len * 2);
            continue;
        }
        path.resize(len);
        return path;
    }
}

static bool IsSystemModulePath(PCWSTR path) {
    WCHAR windowsDir[MAX_PATH] = {};
    UINT len = GetSystemWindowsDirectoryW(windowsDir, ARRAYSIZE(windowsDir));
    if (len == 0 || len >= ARRAYSIZE(windowsDir)) return false;
    return _wcsnicmp(path, windowsDir, len) == 0 && path[len] == L'\\';
}

[[clang::noinline]] static bool IsHookCallerFromModule(void* returnAddress,
                                                       PCWSTR moduleName) {
    auto isExpectedModule = [moduleName](const std::wstring& modulePath) {
        if (modulePath.empty()) return false;
        const wchar_t* base = wcsrchr(modulePath.c_str(), L'\\');
        base = base ? (base + 1) : modulePath.c_str();
        return _wcsicmp(base, moduleName) == 0;
    };

    std::wstring callerPath = GetModulePathStr(GetModuleFromAddress(returnAddress));
    if (isExpectedModule(callerPath)) return true;
    if (IsSystemModulePath(callerPath.c_str())) return false;

    void* frames[4] = {};
    WORD count = CaptureStackBackTrace(2, ARRAYSIZE(frames), frames, nullptr);
    for (WORD i = 0; i < count; i++) {
        std::wstring modulePath =
            GetModulePathStr(GetModuleFromAddress(frames[i]));
        if (isExpectedModule(modulePath)) return true;
        if (IsSystemModulePath(modulePath.c_str())) return false;
    }
    return false;
}

// ============================================================================
// SECTION 3: MINIMAL D2D1 COMPOSITION BLUR ENGINE (UWP + WinUI 3)
// ============================================================================

static constexpr GUID kClsidD2D1Composite = {
    0x48fc9f51,
    0xf6ac,
    0x48f1,
    {0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d}};
static constexpr GUID kClsidD2D1Flood = {
    0x61c23c20,
    0xae69,
    0x4d8e,
    {0x94, 0xcf, 0x50, 0x07, 0x8d, 0xf6, 0x38, 0xf2}};
static constexpr GUID kClsidD2D1GaussianBlur = {
    0x1feb6d69,
    0x2fe6,
    0x4ac9,
    {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
static constexpr GUID kClsidD2D1ColorMatrix = {
    0x921f03d6,
    0x641c,
    0x47df,
    {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
static constexpr GUID kClsidD2D1Saturation = {
    0x5cb2d9cf,
    0x327d,
    0x459f,
    {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};
static constexpr GUID kClsidD2D1Blend = {
    0x81c5b77b,
    0x13f8,
    0x4cdd,
    {0xad, 0x20, 0xc8, 0x90, 0x54, 0x7a, 0xc6, 0x5d}};
static constexpr GUID kClsidD2D1ArithmeticComposite = {
    0xfc151437,
    0x049a,
    0x4784,
    {0xa2, 0x4a, 0xf1, 0xc4, 0xda, 0xf2, 0x09, 0x87}};
static constexpr UINT kD2D1SaturationPropSaturation = 0;

namespace ABI::Windows::Graphics::Effects {

typedef interface IGraphicsEffectSource IGraphicsEffectSource;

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
    STDMETHOD(GetEffectId)(_Out_ GUID* id) PURE;
    STDMETHOD(GetNamedPropertyMapping)
    (LPCWSTR name,
     _Out_ UINT* index,
     _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) PURE;
    STDMETHOD(GetPropertyCount)(_Out_ UINT* count) PURE;
    STDMETHOD(GetProperty)
    (UINT index, _Outptr_ winrt::impl::abi_t<wf::IPropertyValue>** value) PURE;
    STDMETHOD(GetSource)
    (UINT index, _Outptr_ IGraphicsEffectSource** source) PURE;
    STDMETHOD(GetSourceCount)(_Out_ UINT* count) PURE;
};

}  // namespace ABI::Windows::Graphics::Effects

namespace awge = ABI::Windows::Graphics::Effects;

template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};

struct GlassCompositeEffect
    : winrt::implements<GlassCompositeEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    winrt::hstring m_name = L"CompositeEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1Composite;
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
            auto pv = wf::PropertyValue::CreateUInt32(static_cast<UINT32>(Mode))
                          .as<wf::IPropertyValue>();
            *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                winrt::detach_abi(pv));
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
        if (index < Sources.size()) {
            winrt::copy_to_abi(Sources[index], *reinterpret_cast<void**>(source));
            return S_OK;
        }
        return E_BOUNDS;
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = static_cast<UINT>(Sources.size());
        return S_OK;
    }
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

struct GlassFloodEffect
    : winrt::implements<GlassFloodEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wu::Color Color{0x4D, 0x1E, 0x1E, 0x1E};
    winrt::hstring m_name = L"FloodEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1Flood;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        if (std::wstring_view(name) == L"Color") {
            *index = D2D1_FLOOD_PROP_COLOR;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4;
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
            auto pv = wf::PropertyValue::CreateSingleArray(
                          {Color.R / 255.0f, Color.G / 255.0f, Color.B / 255.0f,
                           Color.A / 255.0f})
                          .as<wf::IPropertyValue>();
            *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                winrt::detach_abi(pv));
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
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

struct GlassGaussianBlurEffect
    : winrt::implements<GlassGaussianBlurEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float BlurAmount = 9.0f;
    UINT32 Optimization = 1;  // D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
    winrt::hstring m_name = L"BlurEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1GaussianBlur;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        std::wstring_view sv(name);
        if (sv == L"BlurAmount") {
            *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (sv == L"Optimization") {
            *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (sv == L"BorderMode") {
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
            case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION: {
                auto pv = wf::PropertyValue::CreateSingle(BlurAmount)
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
            case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION: {
                auto pv = wf::PropertyValue::CreateUInt32(Optimization)
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
            case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE: {
                auto pv = wf::PropertyValue::CreateUInt32(
                              static_cast<UINT32>(BorderMode))
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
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
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

// Whitelisted Composition D2D1 effects for dynamic ambient light & caustic rim.
struct GlassColorMatrixEffect
    : winrt::implements<GlassColorMatrixEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float Matrix[20] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
    };
    UINT32 AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
    bool ClampOutput = true;
    winrt::hstring m_name = L"ColorMatrixEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1ColorMatrix;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        std::wstring_view sv(name);
        if (sv == L"ColorMatrix") {
            *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (sv == L"AlphaMode") {
            *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE;
            return S_OK;
        }
        if (sv == L"ClampOutput") {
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
            case D2D1_COLORMATRIX_PROP_COLOR_MATRIX: {
                auto pv = wf::PropertyValue::CreateSingleArray(
                              winrt::array_view<const float>(Matrix, Matrix + 20))
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
            case D2D1_COLORMATRIX_PROP_ALPHA_MODE: {
                auto pv = wf::PropertyValue::CreateUInt32(AlphaMode)
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
            case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT: {
                auto pv = wf::PropertyValue::CreateBoolean(ClampOutput)
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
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
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

struct GlassSaturationEffect
    : winrt::implements<GlassSaturationEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source{nullptr};
    float Saturation = 1.0f;
    winrt::hstring m_name = L"SaturationEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1Saturation;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        if (std::wstring_view(name) == L"Saturation") {
            *index = kD2D1SaturationPropSaturation;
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
        if (index == kD2D1SaturationPropSaturation) {
            auto pv = wf::PropertyValue::CreateSingle(Saturation)
                          .as<wf::IPropertyValue>();
            *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                winrt::detach_abi(pv));
            return S_OK;
        }
        return E_BOUNDS;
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
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

struct GlassBlendEffect
    : winrt::implements<GlassBlendEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Background{nullptr};
    wge::IGraphicsEffectSource Foreground{nullptr};
    D2D1_BLEND_MODE Mode = D2D1_BLEND_MODE_SCREEN;
    winrt::hstring m_name = L"BlendEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1Blend;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        if (std::wstring_view(name) == L"Mode") {
            *index = D2D1_BLEND_PROP_MODE;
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
        if (index == D2D1_BLEND_PROP_MODE) {
            auto pv = wf::PropertyValue::CreateUInt32(static_cast<UINT32>(Mode))
                          .as<wf::IPropertyValue>();
            *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                winrt::detach_abi(pv));
            return S_OK;
        }
        return E_BOUNDS;
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE GetSource(
        UINT index,
        awge::IGraphicsEffectSource** source) noexcept override {
        if (!source) return E_INVALIDARG;
        if (index == 0 && Background) {
            winrt::copy_to_abi(Background, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        if (index == 1 && Foreground) {
            winrt::copy_to_abi(Foreground, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        return E_BOUNDS;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 2;
        return S_OK;
    }
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

struct GlassArithmeticCompositeEffect
    : winrt::implements<GlassArithmeticCompositeEffect,
                        wge::IGraphicsEffect,
                        wge::IGraphicsEffectSource,
                        awge::IGraphicsEffectD2D1Interop> {
    wge::IGraphicsEffectSource Source1{nullptr};
    wge::IGraphicsEffectSource Source2{nullptr};
    float Coeffs[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    bool ClampOutput = true;
    winrt::hstring m_name = L"ArithmeticCompositeEffect";

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_INVALIDARG;
        *id = kClsidD2D1ArithmeticComposite;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(
        LPCWSTR name,
        UINT* index,
        awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override {
        if (!index || !mapping) return E_INVALIDARG;
        std::wstring_view sv(name);
        if (sv == L"Coefficients") {
            *index = D2D1_ARITHMETICCOMPOSITE_PROP_COEFFICIENTS;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        if (sv == L"ClampOutput") {
            *index = D2D1_ARITHMETICCOMPOSITE_PROP_CLAMP_OUTPUT;
            *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;
            return S_OK;
        }
        return E_INVALIDARG;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 2;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(
        UINT index,
        winrt::impl::abi_t<wf::IPropertyValue>** value) noexcept override try {
        if (!value) return E_INVALIDARG;
        switch (index) {
            case D2D1_ARITHMETICCOMPOSITE_PROP_COEFFICIENTS: {
                auto pv = wf::PropertyValue::CreateSingleArray(
                              {Coeffs[0], Coeffs[1], Coeffs[2], Coeffs[3]})
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
            case D2D1_ARITHMETICCOMPOSITE_PROP_CLAMP_OUTPUT: {
                auto pv = wf::PropertyValue::CreateBoolean(ClampOutput)
                              .as<wf::IPropertyValue>();
                *value = reinterpret_cast<winrt::impl::abi_t<wf::IPropertyValue>*>(
                    winrt::detach_abi(pv));
                return S_OK;
            }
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
        if (index == 0 && Source1) {
            winrt::copy_to_abi(Source1, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        if (index == 1 && Source2) {
            winrt::copy_to_abi(Source2, *reinterpret_cast<void**>(source));
            return S_OK;
        }
        return E_BOUNDS;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_INVALIDARG;
        *count = 2;
        return S_OK;
    }
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring name) { m_name = name; }
};

// Strict-tree graph builder verified against dwmcore (unique node Names, two
// separate CompositionEffectSourceParameters when running dual blur radii).
static wge::IGraphicsEffect BuildLiquidGlassBodyEffect(
    wge::IGraphicsEffectSource backdrop1,
    wge::IGraphicsEffectSource backdrop2,
    float blurAmount,
    wu::Color tint,
    bool dynamicEnabled,
    float ambientNorm) {
    if (!dynamicEnabled || ambientNorm <= 0.001f) {
        auto blur = winrt::make_self<GlassGaussianBlurEffect>();
        blur->Name(L"BaseBlur");
        blur->Source = backdrop1;
        blur->BlurAmount = blurAmount;

        auto flood = winrt::make_self<GlassFloodEffect>();
        flood->Name(L"BaseTint");
        flood->Color = tint;

        auto comp = winrt::make_self<GlassCompositeEffect>();
        comp->Name(L"BaseComp");
        comp->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
        comp->Sources.push_back(*blur);
        comp->Sources.push_back(*flood);
        return *comp;
    }

    // Core branch (backdrop1): frosted backdrop + subtle vibrancy + neutral tint
    auto coreBlur = winrt::make_self<GlassGaussianBlurEffect>();
    coreBlur->Name(L"CoreBlur");
    coreBlur->Source = backdrop1;
    coreBlur->BlurAmount = blurAmount;

    auto coreSat = winrt::make_self<GlassSaturationEffect>();
    coreSat->Name(L"CoreSat");
    coreSat->Source = *coreBlur;
    coreSat->Saturation = 1.0f + 0.45f * ambientNorm;

    auto flood = winrt::make_self<GlassFloodEffect>();
    flood->Name(L"CoreTint");
    flood->Color = tint;

    auto coreComp = winrt::make_self<GlassCompositeEffect>();
    coreComp->Name(L"CoreComp");
    coreComp->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    coreComp->Sources.push_back(*coreSat);
    coreComp->Sources.push_back(*flood);

    // Wide ambient bloom branch (backdrop2): gathers reactive light from
    // windows/content behind the glass while cutting dark floors to stay crystal.
    auto ambBlur = winrt::make_self<GlassGaussianBlurEffect>();
    ambBlur->Name(L"AmbBlur");
    ambBlur->Source = backdrop2;
    ambBlur->BlurAmount = std::max(blurAmount * 3.2f, 28.0f);

    auto ambSat = winrt::make_self<GlassSaturationEffect>();
    ambSat->Name(L"AmbSat");
    ambSat->Source = *ambBlur;
    ambSat->Saturation = 1.80f;

    auto ambMatrix = winrt::make_self<GlassColorMatrixEffect>();
    ambMatrix->Name(L"AmbMatrix");
    ambMatrix->Source = *ambSat;
    ambMatrix->ClampOutput = true;
    const float diag = 0.42f * ambientNorm;
    const float bias = -0.06f * ambientNorm;
    ambMatrix->Matrix[0] = diag;
    ambMatrix->Matrix[5] = diag;
    ambMatrix->Matrix[10] = diag;
    ambMatrix->Matrix[15] = 1.0f;
    ambMatrix->Matrix[16] = bias;
    ambMatrix->Matrix[17] = bias;
    ambMatrix->Matrix[18] = bias;

    auto screenBlend = winrt::make_self<GlassBlendEffect>();
    screenBlend->Name(L"BodyScreen");
    screenBlend->Mode = D2D1_BLEND_MODE_SCREEN;
    screenBlend->Background = *coreComp;
    screenBlend->Foreground = *ambMatrix;
    return *screenBlend;
}

static wge::IGraphicsEffect BuildLiquidGlassRimEffect(
    wge::IGraphicsEffectSource backdrop1,
    wge::IGraphicsEffectSource backdrop2,
    float gatherRadius,
    float refNorm,
    bool dualRadius) {
    if (dualRadius) {
        auto crispBlur = winrt::make_self<GlassGaussianBlurEffect>();
        crispBlur->Name(L"RimCrispBlur");
        crispBlur->Source = backdrop1;
        crispBlur->BlurAmount = 1.2f;

        auto crispSat = winrt::make_self<GlassSaturationEffect>();
        crispSat->Name(L"RimCrispSat");
        crispSat->Source = *crispBlur;
        crispSat->Saturation = 1.65f;

        auto wideBlur = winrt::make_self<GlassGaussianBlurEffect>();
        wideBlur->Name(L"RimWideBlur");
        wideBlur->Source = backdrop2;
        wideBlur->BlurAmount = gatherRadius;

        auto wideSat = winrt::make_self<GlassSaturationEffect>();
        wideSat->Name(L"RimWideSat");
        wideSat->Source = *wideBlur;
        wideSat->Saturation = 1.90f;

        auto rimArith = winrt::make_self<GlassArithmeticCompositeEffect>();
        rimArith->Name(L"RimArith");
        rimArith->Source1 = *crispSat;
        rimArith->Source2 = *wideSat;
        rimArith->Coeffs[0] = 0.0f;
        rimArith->Coeffs[1] = 0.55f * refNorm;
        rimArith->Coeffs[2] = 0.80f * refNorm;
        rimArith->Coeffs[3] = 0.08f;
        rimArith->ClampOutput = true;
        return *rimArith;
    }

    auto wideBlur = winrt::make_self<GlassGaussianBlurEffect>();
    wideBlur->Name(L"RimFallbackBlur");
    wideBlur->Source = backdrop1;
    wideBlur->BlurAmount = gatherRadius;

    auto wideSat = winrt::make_self<GlassSaturationEffect>();
    wideSat->Name(L"RimFallbackSat");
    wideSat->Source = *wideBlur;
    wideSat->Saturation = 1.75f;

    auto cm = winrt::make_self<GlassColorMatrixEffect>();
    cm->Name(L"RimFallbackCM");
    cm->Source = *wideSat;
    cm->ClampOutput = true;
    const float diag = 1.25f * refNorm;
    cm->Matrix[0] = diag;
    cm->Matrix[5] = diag;
    cm->Matrix[10] = diag;
    cm->Matrix[15] = 1.0f;
    cm->Matrix[16] = 0.08f;
    cm->Matrix[17] = 0.08f;
    cm->Matrix[18] = 0.08f;
    return *cm;
}

// UWP blur brush implementing ISolidColorBrush so ActionCenter toast views do
// not crash when casting ToastBackgroundBorder.Background to ISolidColorBrush.
class UwpGlassBlurBrush
    : public wuxm::XamlCompositionBrushBaseT<UwpGlassBlurBrush,
                                             wuxm::ISolidColorBrush> {
public:
    UwpGlassBlurBrush(wux::UIElement const& element,
                      float blurAmount,
                      wu::Color tint)
        : m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element)
                           .Compositor()),
          m_blurAmount(blurAmount),
          m_tint(tint) {}

    wu::Color Color() const { return m_tint; }
    void Color(wu::Color const&) {}

    void OnConnected() {
        if (CompositionBrush()) return;
        const bool dyn = g_settings.enableDynamicLightRefraction.load();
        const float ambNorm =
            ClampInt(g_settings.ambientLightStrength.load(), 0, 100) / 100.0f;
        try {
            auto backdrop = m_compositor.CreateBackdropBrush();
            auto effect = BuildLiquidGlassBodyEffect(
                wuc::CompositionEffectSourceParameter(L"backdrop1"),
                wuc::CompositionEffectSourceParameter(L"backdrop2"),
                m_blurAmount, m_tint, dyn, ambNorm);
            auto factory = m_compositor.CreateEffectFactory(effect);
            auto status = factory.LoadStatus();
            if (status != wuc::CompositionEffectFactoryLoadStatus::Success &&
                status != wuc::CompositionEffectFactoryLoadStatus::Pending) {
                throw winrt::hresult_error(factory.ExtendedError());
            }
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop1", backdrop);
            if (dyn && ambNorm > 0.001f) {
                brush.SetSourceParameter(L"backdrop2", backdrop);
            }
            CompositionBrush(brush);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"UwpGlassBody Tier1 fallback: 0x%08X",
                   static_cast<uint32_t>(e.code().value));
            try {
                auto backdrop = m_compositor.CreateBackdropBrush();
                auto effect = BuildLiquidGlassBodyEffect(
                    wuc::CompositionEffectSourceParameter(L"backdrop1"),
                    nullptr, m_blurAmount, m_tint, false, 0.0f);
                auto factory = m_compositor.CreateEffectFactory(effect);
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"backdrop1", backdrop);
                CompositionBrush(brush);
            } catch (...) {
                CompositionBrush(m_compositor.CreateColorBrush(m_tint));
            }
        } catch (...) {
            CompositionBrush(m_compositor.CreateColorBrush(m_tint));
        }
    }

    void OnDisconnected() {
        if (auto brush = CompositionBrush()) {
            brush.Close();
            CompositionBrush(nullptr);
        }
    }

private:
    wuc::Compositor m_compositor;
    float m_blurAmount;
    wu::Color m_tint;
};

// UWP live dual-radius caustic rim brush (light-gathering bezel around windows).
// Implements ISolidColorBrush defensively for XAML control templates.
class UwpGlassRefractiveRimBrush
    : public wuxm::XamlCompositionBrushBaseT<UwpGlassRefractiveRimBrush,
                                             wuxm::ISolidColorBrush> {
public:
    UwpGlassRefractiveRimBrush(wux::UIElement const& element,
                               float gatherRadius,
                               float refNorm)
        : m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element)
                           .Compositor()),
          m_gatherRadius(gatherRadius),
          m_refNorm(refNorm) {}

    wu::Color Color() const { return {0x22, 0xFF, 0xFF, 0xFF}; }
    void Color(wu::Color const&) {}

    void OnConnected() {
        if (CompositionBrush()) return;
        try {
            auto backdrop = m_compositor.CreateBackdropBrush();
            auto effect = BuildLiquidGlassRimEffect(
                wuc::CompositionEffectSourceParameter(L"backdrop1"),
                wuc::CompositionEffectSourceParameter(L"backdrop2"),
                m_gatherRadius, m_refNorm, true);
            auto factory = m_compositor.CreateEffectFactory(effect);
            auto status = factory.LoadStatus();
            if (status != wuc::CompositionEffectFactoryLoadStatus::Success &&
                status != wuc::CompositionEffectFactoryLoadStatus::Pending) {
                throw winrt::hresult_error(factory.ExtendedError());
            }
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop1", backdrop);
            brush.SetSourceParameter(L"backdrop2", backdrop);
            CompositionBrush(brush);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"UwpGlassRim Tier1 fallback: 0x%08X",
                   static_cast<uint32_t>(e.code().value));
            try {
                auto backdrop = m_compositor.CreateBackdropBrush();
                auto effect = BuildLiquidGlassRimEffect(
                    wuc::CompositionEffectSourceParameter(L"backdrop1"),
                    nullptr, m_gatherRadius, m_refNorm, false);
                auto factory = m_compositor.CreateEffectFactory(effect);
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"backdrop1", backdrop);
                CompositionBrush(brush);
            } catch (winrt::hresult_error const& e2) {
                Wh_Log(L"UwpGlassRim Tier2 fallback: 0x%08X",
                       static_cast<uint32_t>(e2.code().value));
                CompositionBrush(
                    m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
            } catch (...) {
                CompositionBrush(
                    m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
            }
        } catch (...) {
            CompositionBrush(
                m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
        }
    }

    void OnDisconnected() {
        if (auto brush = CompositionBrush()) {
            brush.Close();
            CompositionBrush(nullptr);
        }
    }

private:
    wuc::Compositor m_compositor;
    float m_gatherRadius;
    float m_refNorm;
};

// WinUI 3 blur brush for File Explorer (Microsoft.UI.Xaml).
class WinUi3GlassBlurBrush
    : public muxm::XamlCompositionBrushBaseT<WinUi3GlassBlurBrush> {
public:
    WinUi3GlassBlurBrush(mux::UIElement const& element,
                         float blurAmount,
                         wu::Color tint)
        : m_compositor(muxh::ElementCompositionPreview::GetElementVisual(element)
                           .Compositor()),
          m_blurAmount(blurAmount),
          m_tint(tint) {}

    void OnConnected() {
        if (CompositionBrush()) return;
        const bool dyn = g_settings.enableDynamicLightRefraction.load();
        const float ambNorm =
            ClampInt(g_settings.ambientLightStrength.load(), 0, 100) / 100.0f;
        try {
            auto backdrop = m_compositor.CreateBackdropBrush();
            auto effect = BuildLiquidGlassBodyEffect(
                muc::CompositionEffectSourceParameter(L"backdrop1"),
                muc::CompositionEffectSourceParameter(L"backdrop2"),
                m_blurAmount, m_tint, dyn, ambNorm);
            auto factory = m_compositor.CreateEffectFactory(effect);
            auto status = factory.LoadStatus();
            if (status != muc::CompositionEffectFactoryLoadStatus::Success &&
                status != muc::CompositionEffectFactoryLoadStatus::Pending) {
                throw winrt::hresult_error(factory.ExtendedError());
            }
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop1", backdrop);
            if (dyn && ambNorm > 0.001f) {
                brush.SetSourceParameter(L"backdrop2", backdrop);
            }
            CompositionBrush(brush);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"WinUi3GlassBody Tier1 fallback: 0x%08X",
                   static_cast<uint32_t>(e.code().value));
            try {
                auto backdrop = m_compositor.CreateBackdropBrush();
                auto effect = BuildLiquidGlassBodyEffect(
                    muc::CompositionEffectSourceParameter(L"backdrop1"),
                    nullptr, m_blurAmount, m_tint, false, 0.0f);
                auto factory = m_compositor.CreateEffectFactory(effect);
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"backdrop1", backdrop);
                CompositionBrush(brush);
            } catch (...) {
                CompositionBrush(m_compositor.CreateColorBrush(m_tint));
            }
        } catch (...) {
            CompositionBrush(m_compositor.CreateColorBrush(m_tint));
        }
    }

    void OnDisconnected() {
        if (auto brush = CompositionBrush()) {
            brush.Close();
            CompositionBrush(nullptr);
        }
    }

private:
    muc::Compositor m_compositor;
    float m_blurAmount;
    wu::Color m_tint;
};

// WinUI 3 live dual-radius caustic rim brush for File Explorer chrome and flyouts.
class WinUi3GlassRefractiveRimBrush
    : public muxm::XamlCompositionBrushBaseT<WinUi3GlassRefractiveRimBrush> {
public:
    WinUi3GlassRefractiveRimBrush(mux::UIElement const& element,
                                  float gatherRadius,
                                  float refNorm)
        : m_compositor(muxh::ElementCompositionPreview::GetElementVisual(element)
                           .Compositor()),
          m_gatherRadius(gatherRadius),
          m_refNorm(refNorm) {}

    void OnConnected() {
        if (CompositionBrush()) return;
        try {
            auto backdrop = m_compositor.CreateBackdropBrush();
            auto effect = BuildLiquidGlassRimEffect(
                muc::CompositionEffectSourceParameter(L"backdrop1"),
                muc::CompositionEffectSourceParameter(L"backdrop2"),
                m_gatherRadius, m_refNorm, true);
            auto factory = m_compositor.CreateEffectFactory(effect);
            auto status = factory.LoadStatus();
            if (status != muc::CompositionEffectFactoryLoadStatus::Success &&
                status != muc::CompositionEffectFactoryLoadStatus::Pending) {
                throw winrt::hresult_error(factory.ExtendedError());
            }
            auto brush = factory.CreateBrush();
            brush.SetSourceParameter(L"backdrop1", backdrop);
            brush.SetSourceParameter(L"backdrop2", backdrop);
            CompositionBrush(brush);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"WinUi3GlassRim Tier1 fallback: 0x%08X",
                   static_cast<uint32_t>(e.code().value));
            try {
                auto backdrop = m_compositor.CreateBackdropBrush();
                auto effect = BuildLiquidGlassRimEffect(
                    muc::CompositionEffectSourceParameter(L"backdrop1"),
                    nullptr, m_gatherRadius, m_refNorm, false);
                auto factory = m_compositor.CreateEffectFactory(effect);
                auto brush = factory.CreateBrush();
                brush.SetSourceParameter(L"backdrop1", backdrop);
                CompositionBrush(brush);
            } catch (winrt::hresult_error const& e2) {
                Wh_Log(L"WinUi3GlassRim Tier2 fallback: 0x%08X",
                       static_cast<uint32_t>(e2.code().value));
                CompositionBrush(
                    m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
            } catch (...) {
                CompositionBrush(
                    m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
            }
        } catch (...) {
            CompositionBrush(
                m_compositor.CreateColorBrush({0x22, 0xFF, 0xFF, 0xFF}));
        }
    }

    void OnDisconnected() {
        if (auto brush = CompositionBrush()) {
            brush.Close();
            CompositionBrush(nullptr);
        }
    }

private:
    muc::Compositor m_compositor;
    float m_gatherRadius;
    float m_refNorm;
};

static wuxm::Brush MakeUwpRimBrush(wux::UIElement const& element,
                                   bool topEdgeOnly = false) {
    const int refPct = ClampInt(g_settings.refractionStrength.load(), 0, 100);
    if (element && g_settings.enableDynamicLightRefraction.load() && refPct > 0) {
        const float t = refPct / 100.0f;
        const float effRef = 0.65f + 0.70f * t;
        const float gatherRadius =
            topEdgeOnly ? (10.0f + 16.0f * t) : (8.0f + 12.0f * t);
        return winrt::make<UwpGlassRefractiveRimBrush>(element, gatherRadius,
                                                       effRef);
    }

    wuxm::LinearGradientBrush b;
    b.StartPoint({0.0f, 0.0f});
    b.EndPoint({1.0f, 1.0f});
    auto stops = b.GradientStops();
    auto addStop = [&](double offset, BYTE a) {
        wuxm::GradientStop s;
        s.Offset(offset);
        s.Color({a, 0xFF, 0xFF, 0xFF});
        stops.Append(s);
    };
    addStop(0.0, 0x6E);
    addStop(0.30, 0x1C);
    addStop(0.55, 0x10);
    addStop(0.82, 0x20);
    addStop(1.0, 0x58);
    return b;
}

static wuxm::SolidColorBrush MakeUwpSolid(wu::Color c) {
    return wuxm::SolidColorBrush(c);
}

static muxm::Brush MakeWinUi3RimBrush(mux::UIElement const& element) {
    const int refPct = ClampInt(g_settings.refractionStrength.load(), 0, 100);
    if (element && g_settings.enableDynamicLightRefraction.load() && refPct > 0) {
        const float t = refPct / 100.0f;
        const float effRef = 0.65f + 0.70f * t;
        const float gatherRadius = 8.0f + 12.0f * t;
        return winrt::make<WinUi3GlassRefractiveRimBrush>(element, gatherRadius,
                                                          effRef);
    }

    muxm::LinearGradientBrush b;
    b.StartPoint({0.0f, 0.0f});
    b.EndPoint({1.0f, 1.0f});
    auto stops = b.GradientStops();
    auto addStop = [&](double offset, BYTE a) {
        muxm::GradientStop s;
        s.Offset(offset);
        s.Color({a, 0xFF, 0xFF, 0xFF});
        stops.Append(s);
    };
    addStop(0.0, 0x6E);
    addStop(0.30, 0x1C);
    addStop(0.55, 0x10);
    addStop(0.82, 0x20);
    addStop(1.0, 0x58);
    return b;
}

static muxm::SolidColorBrush MakeWinUi3Solid(wu::Color c) {
    return muxm::SolidColorBrush(c);
}

// ============================================================================
// SECTION 4: SEARCH HOST WEBVIEW2 INJECTION (CSS + JS)
// ============================================================================

constexpr winrt::guid kIidWebView2StandaloneIWebView2{
    0x59C47E46,
    0xCC96,
    0x525F,
    {0xA1, 0x7C, 0x2C, 0x21, 0x3F, 0x98, 0x84, 0x47}};

constexpr winrt::guid kIidICoreWebView2NavigationCompletedEventArgs{
    0x4865E238,
    0x036A,
    0x5664,
    {0x95, 0xA3, 0x44, 0x7E, 0xC4, 0x4C, 0xF4, 0x98}};

struct IWebView2StandaloneIWebView2 : ::IInspectable {
    virtual int32_t __stdcall get_CoreWebView2(void**) noexcept = 0;
    virtual int32_t __stdcall get_CoreWebView2Controller(void**) noexcept = 0;
    virtual int32_t __stdcall EnsureCoreWebView2Async(void**) noexcept = 0;
    virtual int32_t __stdcall ExecuteScriptAsync(void*, void**) noexcept = 0;
    virtual int32_t __stdcall get_Source(void**) noexcept = 0;
    virtual int32_t __stdcall put_Source(void*) noexcept = 0;
    virtual int32_t __stdcall get_CanGoForward(bool*) noexcept = 0;
    virtual int32_t __stdcall put_CanGoForward(bool) noexcept = 0;
    virtual int32_t __stdcall get_CanGoBack(bool*) noexcept = 0;
    virtual int32_t __stdcall put_CanGoBack(bool) noexcept = 0;
    virtual int32_t __stdcall Reload() noexcept = 0;
    virtual int32_t __stdcall GoForward() noexcept = 0;
    virtual int32_t __stdcall GoBack() noexcept = 0;
    virtual int32_t __stdcall NavigateToString(void*) noexcept = 0;
    virtual int32_t __stdcall Close() noexcept = 0;
    virtual int32_t __stdcall add_NavigationCompleted(
        void*,
        winrt::event_token*) noexcept = 0;
    virtual int32_t __stdcall remove_NavigationCompleted(
        winrt::event_token) noexcept = 0;
    virtual int32_t __stdcall add_WebMessageReceived(
        void*,
        winrt::event_token*) noexcept = 0;
    virtual int32_t __stdcall remove_WebMessageReceived(
        winrt::event_token) noexcept = 0;
    virtual int32_t __stdcall add_NavigationStarting(
        void*,
        winrt::event_token*) noexcept = 0;
    virtual int32_t __stdcall remove_NavigationStarting(
        winrt::event_token) noexcept = 0;
    virtual int32_t __stdcall add_CoreProcessFailed(
        void*,
        winrt::event_token*) noexcept = 0;
    virtual int32_t __stdcall remove_CoreProcessFailed(
        winrt::event_token) noexcept = 0;
    virtual int32_t __stdcall add_CoreWebView2Initialized(
        void*,
        winrt::event_token*) noexcept = 0;
    virtual int32_t __stdcall remove_CoreWebView2Initialized(
        winrt::event_token) noexcept = 0;
};

struct ICoreWebView2NavCompletedArgs : ::IInspectable {
    virtual int32_t __stdcall get_IsSuccess(bool*) noexcept = 0;
    virtual int32_t __stdcall get_WebErrorStatus(int32_t*) noexcept = 0;
    virtual int32_t __stdcall get_NavigationId(uint64_t*) noexcept = 0;
};

static std::wstring BuildSearchApplyJs() {
    float alpha = ClampInt(g_settings.tintOpacityPercent.load(), 5, 90) / 100.0f;
    int blurPx = ClampInt(g_settings.blurAmount.load(), 0, 60);
    wchar_t alphaBuf[32] = {};
    swprintf_s(alphaBuf, L"%.2f", alpha);
    std::wstring blurStr = std::to_wstring(blurPx) + L"px";

    std::wstring js = LR"JS(
(() => {
  const STYLE_ID = 'lg-search-style-v3';
  document.getElementById('lg-specular-overlay')?.remove();
  document.getElementById(STYLE_ID)?.remove();
  document.querySelectorAll('.lg-ripple').forEach(el => el.remove());

  const TIP_HIDE_SEL = '.MouseHoverTooltip::before, .MouseHoverTooltip::after, .scopes-list .itemTooltip .scope-tile.focusable::before, .scopes-list .itemTooltip .scope-tile.focusable::after, .scopes-list .singlePaneTooltip .scope-tile.focusable::before, .scopes-list .singlePaneTooltip .scope-tile.focusable::after, [role="tooltip"]:not(#lg-tooltip), .tooltip:not(#lg-tooltip), .b_tooltip:not(#lg-tooltip), .toolTipBubble:not(#lg-tooltip)';

  const st = document.createElement('style');
  st.id = STYLE_ID;
  st.textContent = `
html, body, #root, .mainContainer, .mainPage, .rootGrid, #qfContainer, #qfTop, .zeroInput, .leftPane, .rightPane, .topResults, .groupContainer, #suggestionGroup, .leftPaneZIsuggestions, .previewPane, #qfPreviewPane, .suggDetailsContainer {
  background: transparent !important; background-color: transparent !important; box-shadow: none !important;
}
* {
  transition: transform 0.36s cubic-bezier(0.22, 1.4, 0.36, 1), background-color 0.20s ease, box-shadow 0.24s ease, border-color 0.22s ease !important;
  scrollbar-width: none !important;
}
.suggsList, .groupContainer:nth-of-type(2) .suggsList, div[data-region="QuickActionList"] .suggsList, div[data-region="TrendingWebSearches"] .suggsList {
  background: rgba(30, 30, 30, __ALPHA__) !important;
  border: 1px solid rgba(255, 255, 255, 0.26) !important;
  border-radius: 20px !important;
  backdrop-filter: blur(__BLUR__) saturate(1.42) brightness(1.04) !important;
  box-shadow: inset 0 1px 0 rgba(255,255,255,0.48), inset 0 -10px 20px -14px rgba(255,255,255,0.16) !important;
  overflow: hidden !important;
  padding: 8px !important;
  box-sizing: border-box !important;
}
div[data-region="TopApps"] .suggestion, .quickSearch, div[data-region="QuickActionList"] .suggestion, .scope-tile__button {
  background: rgba(30, 30, 30, __ALPHA__) !important;
  border: 1px solid rgba(255, 255, 255, 0.24) !important;
  border-radius: 16px !important;
  backdrop-filter: blur(__BLUR__) saturate(1.42) brightness(1.04) !important;
  box-shadow: inset 0 1px 0 rgba(255,255,255,0.42) !important;
  box-sizing: border-box !important;
  width: auto !important;
}
.leftPane .suggestion, .leftPaneZIsuggestions .suggestion {
  background: transparent !important;
  border: 1px solid transparent !important;
  border-radius: 14px !important;
  box-sizing: border-box !important;
  margin: 2px 0 !important;
  width: 100% !important;
  max-width: 100% !important;
}
.leftPane .suggestion:hover, .leftPaneZIsuggestions .suggestion:hover {
  background: rgba(255, 255, 255, 0.09) !important;
  border: 1px solid rgba(255, 255, 255, 0.34) !important;
  transform: scale(1.008) !important;
  box-shadow: 0 4px 12px rgba(0,0,0,0.18), inset 0 1px 0 rgba(255,255,255,0.42) !important;
}
div[data-region="TopApps"] .suggestion:hover, .quickSearch:hover, div[data-region="QuickActionList"] .suggestion:hover {
  background: rgba(255, 255, 255, 0.10) !important;
  border-color: rgba(255, 255, 255, 0.36) !important;
  transform: scale(1.02) !important;
  box-shadow: 0 4px 14px rgba(0,0,0,0.20), inset 0 1px 0 rgba(255,255,255,0.45) !important;
}
.suggestion:active, div[data-region="TopApps"] .suggestion:active { transform: scale(0.96) !important; }
.groupTitle, .groupHeader { color: rgba(248, 248, 248, 0.94) !important; background: transparent !important; }
.suggContainer { background: transparent !important; border: none !important; box-shadow: none !important; margin: 0 !important; padding: 0 !important; box-sizing: border-box !important; max-width: 100% !important; }
#menuContainer, .darkTheme #menuContainer {
  background: rgba(24, 24, 24, 0.72) !important;
  background-color: rgba(24, 24, 24, 0.72) !important;
  backdrop-filter: blur(26px) saturate(1.35) !important;
  -webkit-backdrop-filter: blur(26px) saturate(1.35) !important;
  border: 1px solid rgba(255, 255, 255, 0.24) !important;
  border-radius: 16px !important;
  box-shadow: 0 14px 36px rgba(0,0,0,0.52), inset 0 1px 0 rgba(255,255,255,0.34) !important;
  overflow: hidden !important;
}
.contextMenu, ul.contextMenu, #root.darkTheme:not(.fileExplorer) .contextMenu, .darkTheme ul.contextMenu, [role="menu"] {
  background: transparent !important; background-color: transparent !important;
  backdrop-filter: none !important; -webkit-backdrop-filter: none !important;
  border: none !important; border-radius: 16px !important; box-shadow: none !important; animation: none !important;
}
ul.contextMenu::before, .contextMenu::before, .darkTheme .contextMenu::before, .contextMenu::after, .darkTheme .contextMenu::after { display: none !important; background: transparent !important; }
.contextMenu .menuItem, ul.contextMenu li, [role="menuitem"] { background: transparent !important; border-radius: 10px !important; transition: transform 0.30s cubic-bezier(0.22, 1.4, 0.36, 1), background-color 0.18s ease !important; }
.contextMenu .menuItem:hover, ul.contextMenu li:hover, [role="menuitem"]:hover { background: rgba(255, 255, 255, 0.10) !important; transform: scale(1.02) !important; box-shadow: inset 0 1px 0 rgba(255,255,255,0.38) !important; }
${TIP_HIDE_SEL} { display: none !important; content: none !important; opacity: 0 !important; visibility: hidden !important; pointer-events: none !important; }
@keyframes lgSheen { 0% { transform: translateX(-120%) skewX(-18deg); opacity: 0; } 25% { opacity: 0.36; } 100% { transform: translateX(160%) skewX(-18deg); opacity: 0; } }
@keyframes lgEnter { 0% { opacity: 0; transform: translateY(10px) scale(0.975); } 65% { opacity: 1; transform: translateY(-2px) scale(1.008); } 100% { opacity: 1; transform: none; } }
#qfContainer, .mainContainer { animation: lgEnter 0.44s cubic-bezier(0.22, 1.4, 0.36, 1) 1; }
#lg-sheen-bar { position: fixed; top: 0; left: 0; width: 38%; height: 100%; pointer-events: none; z-index: 9998; background: linear-gradient(90deg, transparent, rgba(255,255,255,0.07), rgba(255,255,255,0.09), transparent); animation: lgSheen 0.85s cubic-bezier(0.22, 1, 0.36, 1) 1 forwards; }
#lg-tooltip { position: fixed; display: none; max-width: 280px; padding: 5px 10px; font-size: 12px; line-height: 1.35; color: rgba(255, 255, 255, 0.96); background: rgba(24, 24, 24, 0.76); backdrop-filter: blur(18px) saturate(1.3); -webkit-backdrop-filter: blur(18px) saturate(1.3); border: 1px solid rgba(255, 255, 255, 0.28); border-radius: 10px; box-shadow: 0 6px 20px rgba(0,0,0,0.34), inset 0 1px 0 rgba(255,255,255,0.36); pointer-events: none; z-index: 10001; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
@media (prefers-reduced-motion: reduce) { #lg-sheen-bar, #qfContainer, .mainContainer { animation: none !important; opacity: 1 !important; transform: none !important; } }
`;
  (document.head || document.documentElement).appendChild(st);

  if (window.__lgSearchV3) return;
  window.__lgSearchV3 = true;

  const isMenuOpen = () => !!document.querySelector('#menuContainer.show');
  const addLayers = () => {
    if (!document.body) return;
    document.getElementById('lg-specular-overlay')?.remove();
    if (!document.getElementById('lg-sheen-bar')) {
      const sh = document.createElement('div');
      sh.id = 'lg-sheen-bar';
      document.body.appendChild(sh);
    }
    if (!document.getElementById('lg-tooltip')) {
      const tt = document.createElement('div');
      tt.id = 'lg-tooltip';
      document.body.appendChild(tt);
    }
  };
  addLayers();

  const stripTitleOnNode = (el) => {
    if (!el || el.nodeType !== 1 || el.id === 'lg-tooltip') return;
    for (const attr of ['title', 'data-tooltip']) {
      if (el.hasAttribute(attr)) {
        const val = el.getAttribute(attr);
        if (val && val.trim()) {
          if (!el.hasAttribute('data-lg-tip')) el.setAttribute('data-lg-tip', val);
          if (!el.hasAttribute('aria-label')) el.setAttribute('aria-label', val);
        }
        el.removeAttribute(attr);
      }
    }
  };
  const stripAllTitles = (root) => {
    if (!root || root.nodeType !== 1) return;
    stripTitleOnNode(root);
    root.querySelectorAll?.('[title], [data-tooltip]').forEach(stripTitleOnNode);
  };

  let tipTimer = null;
  let tipTarget = null;
  const hideTip = () => {
    if (tipTimer) { clearTimeout(tipTimer); tipTimer = null; }
    tipTarget = null;
    const tt = document.getElementById('lg-tooltip');
    if (tt) tt.style.display = 'none';
  };
  const positionTip = (tt, x, y) => {
    const pad = 10;
    const w = tt.offsetWidth || 120;
    const h = tt.offsetHeight || 28;
    let left = x + 12;
    let top = y + 18;
    if (left + w + pad > window.innerWidth) left = Math.max(pad, window.innerWidth - w - pad);
    if (top + h + pad > window.innerHeight) top = Math.max(pad, y - h - 10);
    tt.style.left = left + 'px';
    tt.style.top = top + 'px';
  };
  const resolveTipHolder = (el) => {
    let cur = el;
    while (cur && cur !== document.body && cur.nodeType === 1) {
      stripTitleOnNode(cur);
      if (cur.hasAttribute('data-lg-tip')) return cur;
      cur = cur.parentElement;
    }
    return null;
  };
  stripAllTitles(document.documentElement);

  const observer = new MutationObserver((mutations) => {
    for (const m of mutations) {
      if (m.type === 'attributes') {
        if (m.attributeName === 'title' || m.attributeName === 'data-tooltip') {
          stripTitleOnNode(m.target);
        } else if (m.attributeName === 'class' && m.target.id === 'menuContainer' && m.target.classList.contains('show')) {
          hideTip();
        }
      } else if (m.type === 'childList') {
        m.addedNodes.forEach(n => { if (n.nodeType === 1) stripAllTitles(n); });
      }
    }
    if (isMenuOpen()) hideTip();
  });
  window.__lgSearchObserver = observer;
  const startObs = () => {
    addLayers();
    stripAllTitles(document.documentElement);
    if (document.body) {
      observer.observe(document.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['title', 'data-tooltip', 'class'] });
    }
  };
  if (document.body) startObs();
  else document.addEventListener('DOMContentLoaded', startObs, { once: true });

  const onMove = (e) => {
    if (isMenuOpen()) { hideTip(); return; }
    const tt = document.getElementById('lg-tooltip');
    if (tt && tt.style.display === 'block') positionTip(tt, e.clientX, e.clientY);
  };
  const onOver = (e) => {
    if (isMenuOpen()) { hideTip(); return; }
    const holder = resolveTipHolder(e.target);
    if (!holder) { hideTip(); return; }
    if (holder === tipTarget) return;
    hideTip();
    tipTarget = holder;
    const text = holder.getAttribute('data-lg-tip');
    if (!text) return;
    const mx = e.clientX, my = e.clientY;
    tipTimer = setTimeout(() => {
      if (isMenuOpen()) { hideTip(); return; }
      const tt = document.getElementById('lg-tooltip');
      if (!tt || tipTarget !== holder) return;
      tt.textContent = text;
      tt.style.display = 'block';
      positionTip(tt, mx, my);
    }, 360);
  };
  const onOut = (e) => {
    if (tipTarget && (!e.relatedTarget || !tipTarget.contains(e.relatedTarget))) hideTip();
  };
  const onVis = () => {
    if (document.hidden) { hideTip(); return; }
    document.getElementById('lg-specular-overlay')?.remove();
    stripAllTitles(document.documentElement);
    const sh = document.getElementById('lg-sheen-bar');
    if (sh) { sh.style.animation = 'none'; void sh.offsetWidth; sh.style.animation = 'lgSheen 0.85s cubic-bezier(0.22, 1, 0.36, 1) 1 forwards'; }
    const root = document.querySelector('#qfContainer, .mainContainer');
    if (root) { root.style.animation = 'none'; void root.offsetWidth; root.style.animation = 'lgEnter 0.44s cubic-bezier(0.22, 1.4, 0.36, 1) 1'; }
  };
  document.addEventListener('pointermove', onMove, { passive: true });
  document.addEventListener('pointerover', onOver, { passive: true });
  document.addEventListener('pointerout', onOut, { passive: true });
  document.addEventListener('pointerdown', hideTip, { passive: true });
  document.addEventListener('click', hideTip, { passive: true });
  window.addEventListener('blur', hideTip, { passive: true });
  document.addEventListener('visibilitychange', onVis);
  window.__lgCleanupV3 = () => {
    hideTip();
    observer.disconnect();
    document.removeEventListener('pointermove', onMove);
    document.removeEventListener('pointerover', onOver);
    document.removeEventListener('pointerout', onOut);
    document.removeEventListener('pointerdown', hideTip);
    document.removeEventListener('click', hideTip);
    window.removeEventListener('blur', hideTip);
    document.removeEventListener('visibilitychange', onVis);
    document.getElementById('lg-search-style-v3')?.remove();
    document.getElementById('lg-sheen-bar')?.remove();
    document.getElementById('lg-tooltip')?.remove();
    document.querySelectorAll('[data-lg-tip]').forEach(el => {
      if (!el.hasAttribute('title')) el.setAttribute('title', el.getAttribute('data-lg-tip'));
      el.removeAttribute('data-lg-tip');
    });
    window.__lgSearchV3 = false;
  };
})();
)JS";

    auto replaceAll = [](std::wstring& s, std::wstring_view from,
                         std::wstring_view to) {
        size_t pos = 0;
        while ((pos = s.find(from, pos)) != std::wstring::npos) {
            s.replace(pos, from.size(), to);
            pos += to.size();
        }
    };
    replaceAll(js, L"__ALPHA__", alphaBuf);
    replaceAll(js, L"__BLUR__", blurStr);
    return js;
}

static bool ApplyWebView2Js(IWebView2StandaloneIWebView2* webView) {
    try {
        void* sourcePtr = nullptr;
        if (FAILED(webView->get_Source(&sourcePtr)) || !sourcePtr) return false;
        wf::Uri source{sourcePtr, winrt::take_ownership_from_abi};
        auto uri = source.AbsoluteCanonicalUri();
        if (uri != L"https://www.bing.com/WS/Init" &&
            uri != L"https://searchapp.bundleassets.example/desktop/2.html") {
            return false;
        }
        std::wstring js = BuildSearchApplyJs();
        winrt::hstring jsHstr(js);
        void* opPtr = nullptr;
        if (SUCCEEDED(webView->ExecuteScriptAsync(*reinterpret_cast<void**>(&jsHstr),
                                                  &opPtr)) &&
            opPtr) {
            wf::IAsyncOperation<winrt::hstring> op{opPtr,
                                                   winrt::take_ownership_from_abi};
        }
        return true;
    } catch (...) {
        return false;
    }
}

static void ClearWebView2Js(IWebView2StandaloneIWebView2* webView) {
    try {
        winrt::hstring jsHstr(
            L"(() => { if (window.__lgCleanupV3) window.__lgCleanupV3(); "
            L"document.getElementById('lg-search-style-v3')?.remove(); })();");
        void* opPtr = nullptr;
        if (SUCCEEDED(webView->ExecuteScriptAsync(*reinterpret_cast<void**>(&jsHstr),
                                                  &opPtr)) &&
            opPtr) {
            wf::IAsyncOperation<winrt::hstring> op{opPtr,
                                                   winrt::take_ownership_from_abi};
        }
    } catch (...) {
    }
}

// ============================================================================
// SECTION 5: SHARED XAML DIAGNOSTICS INTERFACES & THREAD HELPERS
// ============================================================================

static constexpr GUID kIidIXamlDiagnosticsTestHooks = {
    0x735941a2,
    0x3ee3,
    0x495a,
    {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE
    UnregisterInstance(InstanceHandle handle) = 0;
};

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

static HWND FindThreadWindow(DWORD threadId) {
    struct CTX {
        DWORD tid;
        HWND found;
    } ctx{threadId, nullptr};

    EnumThreadWindows(
        threadId,
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<CTX*>(lp);
            c->found = hwnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    if (ctx.found) return ctx.found;

    // Fallback for XAML threads that only own child windows (e.g., islands).
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<CTX*>(lp);
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hwnd, &pid) || pid != g_selfPid) {
                return TRUE;
            }
            EnumChildWindows(
                hwnd,
                [](HWND child, LPARAM clp) -> BOOL {
                    auto* cc = reinterpret_cast<CTX*>(clp);
                    if (GetWindowThreadProcessId(child, nullptr) == cc->tid) {
                        cc->found = child;
                        return FALSE;
                    }
                    return TRUE;
                },
                lp);
            return c->found ? FALSE : TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    static const UINT kMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (tid == 0) return false;
    if (tid == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == kMsg) {
                    auto* p = reinterpret_cast<PARAM*>(cwp->lParam);
                    p->proc(p->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;

    PARAM param{proc, procParam};
    SendMessageW(hWnd, kMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

struct PendingPostMsg {
    RunFromWindowThreadProc_t proc;
    PVOID procParam;
    HHOOK hook;
};

static std::mutex g_postMutex;
[[clang::no_destroy]] static std::optional<std::vector<PendingPostMsg*>>
    g_pendingPosts;
static std::atomic<int> g_inPostCallback{0};

static bool RunFromWindowThreadViaPostMessage(HWND hWnd,
                                              RunFromWindowThreadProc_t proc,
                                              PVOID procParam) {
    if (g_unloading.load()) return false;
    static const UINT kMsg = RegisterWindowMessageW(
        L"Windhawk_RunFromWindowThreadViaPostMessage_" WH_MOD_ID);

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (tid == 0) return false;

    HHOOK hook = SetWindowsHookExW(
        WH_GETMESSAGE,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION && wParam == PM_REMOVE) {
                auto* msg = reinterpret_cast<MSG*>(lParam);
                if (msg->message == kMsg) {
                    struct Guard {
                        Guard() { g_inPostCallback.fetch_add(1); }
                        ~Guard() { g_inPostCallback.fetch_sub(1); }
                    } guard;
                    auto* p = reinterpret_cast<PendingPostMsg*>(msg->lParam);
                    msg->lParam = 0;
                    if (p) {
                        bool claimed = false;
                        {
                            std::lock_guard<std::mutex> lock(g_postMutex);
                            if (g_pendingPosts) {
                                auto it = std::find(g_pendingPosts->begin(),
                                                    g_pendingPosts->end(), p);
                                if (it != g_pendingPosts->end()) {
                                    g_pendingPosts->erase(it);
                                    claimed = true;
                                }
                            }
                        }
                        if (claimed) {
                            if (!g_unloading.load()) {
                                p->proc(p->procParam);
                            }
                            UnhookWindowsHookEx(p->hook);
                            delete p;
                        }
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;

    auto* param = new PendingPostMsg{proc, procParam, hook};
    {
        std::lock_guard<std::mutex> lock(g_postMutex);
        if (!g_pendingPosts) g_pendingPosts.emplace();
        g_pendingPosts->push_back(param);
    }
    if (!PostMessageW(hWnd, kMsg, 0, reinterpret_cast<LPARAM>(param))) {
        std::lock_guard<std::mutex> lock(g_postMutex);
        if (g_pendingPosts) {
            auto it = std::find(g_pendingPosts->begin(),
                                g_pendingPosts->end(), param);
            if (it != g_pendingPosts->end()) g_pendingPosts->erase(it);
        }
        UnhookWindowsHookEx(hook);
        delete param;
        return false;
    }
    return true;
}

static void CancelAllPendingPostMessages() {
    std::vector<PendingPostMsg*> pending;
    {
        std::lock_guard<std::mutex> lock(g_postMutex);
        if (g_pendingPosts) {
            pending.swap(*g_pendingPosts);
            g_pendingPosts.reset();
        }
    }
    for (auto* p : pending) {
        if (p->hook) UnhookWindowsHookEx(p->hook);
        delete p;
    }
    for (int i = 0; i < 500 && g_inPostCallback.load() > 0; i++) {
        Sleep(10);
    }
}

static bool IsProcessEnabledForUwp() {
    switch (g_process) {
        case HostProcess::Explorer:
            return g_settings.enableTaskbar.load();
        case HostProcess::StartMenu:
            return g_settings.enableStartMenu.load();
        case HostProcess::Search:
            return g_settings.enableSearch.load();
        case HostProcess::ShellExperience:
        case HostProcess::ShellHost:
            return g_settings.enableNotificationCenter.load();
        default:
            return false;
    }
}

// ============================================================================
// SECTION 6: UWP XAML STYLER (Taskbar, Start, Search, Notification Center)
// ============================================================================

struct UwpSavedState {
    winrt::weak_ref<wux::FrameworkElement> weakEl;
    DWORD threadId = 0;
    bool hasBg = false;
    wf::IInspectable origBg{nullptr};
    wux::DependencyProperty bgProp{nullptr};
    int64_t bgChangedTok = 0;
    bool hasFill = false;
    wf::IInspectable origFill{nullptr};
    int64_t fillChangedTok = 0;
    bool hasBorderBrush = false;
    wf::IInspectable origBorderBrush{nullptr};
    bool hasBorderThickness = false;
    wf::IInspectable origBorderThickness{nullptr};
    bool hasCornerRadius = false;
    wf::IInspectable origCornerRadius{nullptr};
    bool hasVisibility = false;
    wux::Visibility origVisibility = wux::Visibility::Visible;
    bool hasTransform = false;
    wuxm::Transform origTransform{nullptr};
    wf::Point origOrigin{};
    bool hasEvents = false;
    winrt::event_token enteredTok{};
    winrt::event_token exitedTok{};
    winrt::event_token pressedTok{};
    winrt::event_token releasedTok{};
    bool isWebView2 = false;
    winrt::event_token navTok{};
};

static std::mutex g_uwpMutex;
[[clang::no_destroy]] static std::optional<
    std::unordered_map<InstanceHandle, UwpSavedState>>
    g_uwpSaved;
static std::atomic<bool> g_uwpActive{false};
static thread_local bool g_uwpPropModifying = false;

static std::unordered_map<InstanceHandle, UwpSavedState>& EnsureUwpSaved() {
    if (!g_uwpSaved) g_uwpSaved.emplace();
    return *g_uwpSaved;
}

static wf::IInspectable ReadUwpLocalOrWorkaround(
    wux::FrameworkElement const& fe,
    wux::DependencyProperty const& dp) {
    if (dp == wuxc::Panel::BackgroundProperty()) {
        std::wstring_view name(fe.Name());
        if (name == L"CalendarCenterGrid" || name == L"ControlCenterRegion") {
            return fe.GetValue(dp);
        }
    }
    return fe.ReadLocalValue(dp);
}

static void AttachUwpBgLock(UwpSavedState& st,
                            wux::FrameworkElement const& fe,
                            wux::DependencyProperty const& dp,
                            wuxm::Brush const& desiredBrush) {
    if (st.bgChangedTok != 0 && st.bgProp) {
        try {
            fe.UnregisterPropertyChangedCallback(st.bgProp, st.bgChangedTok);
        } catch (...) {
        }
        st.bgChangedTok = 0;
    }
    st.bgProp = dp;
    st.bgChangedTok = fe.RegisterPropertyChangedCallback(
        dp, [desiredBrush](wux::DependencyObject const& sender,
                           wux::DependencyProperty const& prop) {
            if (g_uwpPropModifying || g_unloading.load()) return;
            try {
                auto cur = sender.GetValue(prop);
                if (cur && winrt::get_abi(cur) == winrt::get_abi(desiredBrush)) {
                    return;
                }
                g_uwpPropModifying = true;
                sender.SetValue(prop, desiredBrush);
            } catch (...) {
            }
            g_uwpPropModifying = false;
        });
}

static UwpSavedState& GetOrSaveUwp(InstanceHandle handle,
                                   wux::FrameworkElement const& fe);

static void SetUwpShapeFillGlass(InstanceHandle handle,
                                 wux::FrameworkElement const& fe) {
    auto shape = fe.try_as<wuxs::Shape>();
    if (!shape) return;
    float blur = static_cast<float>(ClampInt(g_settings.blurAmount.load(), 0, 60));
    wu::Color tint{GetTintAlpha(), 0x1E, 0x1E, 0x1E};
    wuxm::Brush bgBrush = winrt::make<UwpGlassBlurBrush>(fe, blur, tint);

    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, fe);
    if (!st.hasFill) {
        st.origFill = shape.ReadLocalValue(wuxs::Shape::FillProperty());
        st.hasFill = true;
    }
    g_uwpPropModifying = true;
    shape.Fill(bgBrush);
    g_uwpPropModifying = false;
    if (st.fillChangedTok != 0) {
        try {
            fe.UnregisterPropertyChangedCallback(wuxs::Shape::FillProperty(),
                                                 st.fillChangedTok);
        } catch (...) {
        }
        st.fillChangedTok = 0;
    }
    st.fillChangedTok = fe.RegisterPropertyChangedCallback(
        wuxs::Shape::FillProperty(),
        [bgBrush](wux::DependencyObject const& sender,
                  wux::DependencyProperty const& prop) {
            if (g_uwpPropModifying || g_unloading.load()) return;
            try {
                auto cur = sender.GetValue(prop);
                if (cur && winrt::get_abi(cur) == winrt::get_abi(bgBrush)) {
                    return;
                }
                g_uwpPropModifying = true;
                sender.SetValue(prop, bgBrush);
            } catch (...) {
            }
            g_uwpPropModifying = false;
        });
}

static void SetUwpTopRimOnly(InstanceHandle handle,
                             wux::FrameworkElement const& fe) {
    auto grid = fe.try_as<wuxc::Grid>();
    if (!grid) return;
    auto rimBrush = MakeUwpRimBrush(fe, true);
    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, fe);
    if (!st.hasBorderBrush) {
        st.origBorderBrush = grid.ReadLocalValue(wuxc::Grid::BorderBrushProperty());
        st.hasBorderBrush = true;
    }
    if (!st.hasBorderThickness) {
        st.origBorderThickness =
            grid.ReadLocalValue(wuxc::Grid::BorderThicknessProperty());
        st.hasBorderThickness = true;
    }
    grid.BorderBrush(rimBrush);
    grid.BorderThickness({0.0, 1.0, 0.0, 0.0});
}

static std::wstring GetUwpParentClass(wux::DependencyObject const& obj,
                                      int levelsUp = 1) {
    wux::DependencyObject cur = obj;
    for (int i = 0; i < levelsUp && cur; i++) {
        cur = wuxm::VisualTreeHelper::GetParent(cur);
    }
    return cur ? std::wstring(winrt::get_class_name(cur)) : std::wstring();
}

static std::wstring GetUwpAncestorName(wux::DependencyObject const& obj,
                                       int levelsUp = 1) {
    wux::DependencyObject cur = obj;
    for (int i = 0; i < levelsUp && cur; i++) {
        cur = wuxm::VisualTreeHelper::GetParent(cur);
    }
    if (auto fe = cur.try_as<wux::FrameworkElement>()) {
        return std::wstring(fe.Name());
    }
    return std::wstring();
}

static bool HasUwpAncestorClassOrName(wux::DependencyObject const& obj,
                                      std::wstring_view clsSubstr,
                                      std::wstring_view nameMatch = L"",
                                      int maxDepth = 8) {
    wux::DependencyObject cur = wuxm::VisualTreeHelper::GetParent(obj);
    for (int i = 0; i < maxDepth && cur; i++) {
        auto clsName = winrt::get_class_name(cur);
        bool clsOk = clsSubstr.empty() ||
                     std::wstring_view(clsName).find(clsSubstr) !=
                         std::wstring_view::npos;
        if (clsOk) {
            if (nameMatch.empty()) return true;
            if (auto fe = cur.try_as<wux::FrameworkElement>()) {
                if (std::wstring_view(fe.Name()) == nameMatch) return true;
            }
        }
        cur = wuxm::VisualTreeHelper::GetParent(cur);
    }
    return false;
}

static wux::FrameworkElement FindUwpDescendantByName(
    wux::DependencyObject const& root,
    std::wstring_view targetName,
    int maxDepth = 4) {
    if (!root || maxDepth <= 0) return nullptr;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(root, i);
        if (!child) continue;
        if (auto fe = child.try_as<wux::FrameworkElement>()) {
            if (std::wstring_view(fe.Name()) == targetName) return fe;
        }
        if (auto found = FindUwpDescendantByName(child, targetName, maxDepth - 1)) {
            return found;
        }
    }
    return nullptr;
}

static UwpSavedState& GetOrSaveUwp(InstanceHandle handle,
                                   wux::FrameworkElement const& fe) {
    auto& st = EnsureUwpSaved()[handle];
    if (!st.weakEl.get()) {
        st.weakEl = winrt::make_weak(fe);
    }
    if (st.threadId == 0) {
        st.threadId = GetCurrentThreadId();
    }
    return st;
}

static void SetUwpGlassCard(InstanceHandle handle,
                            wux::FrameworkElement const& fe,
                            double cornerRadius,
                            double borderThickness) {
    float blur = static_cast<float>(ClampInt(g_settings.blurAmount.load(), 0, 60));
    wu::Color tint{GetTintAlpha(), 0x1E, 0x1E, 0x1E};
    auto bgBrush = winrt::make<UwpGlassBlurBrush>(fe, blur, tint);
    const bool dynRim = g_settings.enableDynamicLightRefraction.load() &&
                        g_settings.refractionStrength.load() > 0;
    const double effBt = dynRim ? std::max(borderThickness, 1.3) : borderThickness;
    auto rimBrush = MakeUwpRimBrush(fe, false);
    wux::Thickness bt{effBt, effBt, effBt, effBt};
    wux::CornerRadius cr{cornerRadius, cornerRadius, cornerRadius, cornerRadius};

    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, fe);

    if (auto panel = fe.try_as<wuxc::Panel>()) {
        if (!st.hasBg) {
            st.origBg =
                ReadUwpLocalOrWorkaround(fe, wuxc::Panel::BackgroundProperty());
            st.hasBg = true;
        }
        g_uwpPropModifying = true;
        panel.Background(bgBrush);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Panel::BackgroundProperty(), bgBrush);
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                panel.ReadLocalValue(wuxc::Grid::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness =
                panel.ReadLocalValue(wuxc::Grid::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                panel.ReadLocalValue(wuxc::Grid::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        if (auto grid = fe.try_as<wuxc::Grid>()) {
            grid.BorderBrush(rimBrush);
            grid.BorderThickness(bt);
            grid.CornerRadius(cr);
        }
    } else if (auto border = fe.try_as<wuxc::Border>()) {
        if (!st.hasBg) {
            st.origBg = border.ReadLocalValue(wuxc::Border::BackgroundProperty());
            st.hasBg = true;
        }
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                border.ReadLocalValue(wuxc::Border::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness =
                border.ReadLocalValue(wuxc::Border::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                border.ReadLocalValue(wuxc::Border::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        g_uwpPropModifying = true;
        border.Background(bgBrush);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Border::BackgroundProperty(), bgBrush);
        border.BorderBrush(rimBrush);
        border.BorderThickness(bt);
        border.CornerRadius(cr);
    } else if (auto cp = fe.try_as<wuxc::ContentPresenter>()) {
        if (!st.hasBg) {
            st.origBg =
                cp.ReadLocalValue(wuxc::ContentPresenter::BackgroundProperty());
            st.hasBg = true;
        }
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                cp.ReadLocalValue(wuxc::ContentPresenter::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness = cp.ReadLocalValue(
                wuxc::ContentPresenter::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                cp.ReadLocalValue(wuxc::ContentPresenter::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        g_uwpPropModifying = true;
        cp.Background(bgBrush);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::ContentPresenter::BackgroundProperty(),
                        bgBrush);
        cp.BorderBrush(rimBrush);
        cp.BorderThickness(bt);
        cp.CornerRadius(cr);
    } else if (auto ctrl = fe.try_as<wuxc::Control>()) {
        if (!st.hasBg) {
            st.origBg = ctrl.ReadLocalValue(wuxc::Control::BackgroundProperty());
            st.hasBg = true;
        }
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                ctrl.ReadLocalValue(wuxc::Control::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness =
                ctrl.ReadLocalValue(wuxc::Control::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                ctrl.ReadLocalValue(wuxc::Control::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        g_uwpPropModifying = true;
        ctrl.Background(bgBrush);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Control::BackgroundProperty(), bgBrush);
        ctrl.BorderBrush(rimBrush);
        ctrl.BorderThickness(bt);
        ctrl.CornerRadius(cr);
    }
}

static void SetUwpTransparentBg(InstanceHandle handle,
                                wux::FrameworkElement const& fe) {
    auto transparent = MakeUwpSolid({0, 0, 0, 0});
    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, fe);
    if (auto panel = fe.try_as<wuxc::Panel>()) {
        if (!st.hasBg) {
            st.origBg =
                ReadUwpLocalOrWorkaround(fe, wuxc::Panel::BackgroundProperty());
            st.hasBg = true;
        }
        g_uwpPropModifying = true;
        panel.Background(transparent);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Panel::BackgroundProperty(), transparent);
    } else if (auto border = fe.try_as<wuxc::Border>()) {
        if (!st.hasBg) {
            st.origBg = border.ReadLocalValue(wuxc::Border::BackgroundProperty());
            st.hasBg = true;
        }
        g_uwpPropModifying = true;
        border.Background(transparent);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Border::BackgroundProperty(), transparent);
    } else if (auto cp = fe.try_as<wuxc::ContentPresenter>()) {
        if (!st.hasBg) {
            st.origBg =
                cp.ReadLocalValue(wuxc::ContentPresenter::BackgroundProperty());
            st.hasBg = true;
        }
        g_uwpPropModifying = true;
        cp.Background(transparent);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::ContentPresenter::BackgroundProperty(),
                        transparent);
    } else if (auto ctrl = fe.try_as<wuxc::Control>()) {
        if (!st.hasBg) {
            st.origBg = ctrl.ReadLocalValue(wuxc::Control::BackgroundProperty());
            st.hasBg = true;
        }
        g_uwpPropModifying = true;
        ctrl.Background(transparent);
        g_uwpPropModifying = false;
        AttachUwpBgLock(st, fe, wuxc::Control::BackgroundProperty(), transparent);
    }
}

static void CollapseUwpElement(InstanceHandle handle,
                               wux::FrameworkElement const& fe) {
    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, fe);
    if (!st.hasVisibility) {
        st.origVisibility = fe.Visibility();
        st.hasVisibility = true;
    }
    fe.Visibility(wux::Visibility::Collapsed);
}

static void AttachUwpHoverBounce(InstanceHandle handle,
                                 wux::FrameworkElement const& trigger,
                                 wuxc::Border const& visualBorder,
                                 double hoverScale,
                                 double pressScale,
                                 double cornerRadius) {
    std::lock_guard<std::mutex> lock(g_uwpMutex);
    auto& st = GetOrSaveUwp(handle, trigger);
    if (st.hasEvents) return;

    st.origTransform = trigger.RenderTransform();
    st.origOrigin = trigger.RenderTransformOrigin();
    st.hasTransform = true;
    trigger.RenderTransformOrigin({0.5f, 0.5f});

    wuxm::ScaleTransform scaleTf;
    scaleTf.ScaleX(1.0);
    scaleTf.ScaleY(1.0);
    trigger.RenderTransform(scaleTf);

    auto weakBorder =
        visualBorder ? winrt::make_weak(visualBorder) : winrt::weak_ref<wuxc::Border>{nullptr};
    if (visualBorder) {
        visualBorder.CornerRadius(
            {cornerRadius, cornerRadius, cornerRadius, cornerRadius});
        visualBorder.BorderThickness({1.0, 1.0, 1.0, 1.0});
        visualBorder.BorderBrush(MakeUwpSolid({0, 0, 0, 0}));
    }

    auto hoverBg = MakeUwpSolid({0x14, 0xFF, 0xFF, 0xFF});
    auto hoverRim = MakeUwpSolid({0x3A, 0xFF, 0xFF, 0xFF});
    auto clearBrush = MakeUwpSolid({0, 0, 0, 0});

    st.enteredTok = trigger.PointerEntered(
        [scaleTf, weakBorder, hoverBg, hoverRim, hoverScale](
            wf::IInspectable const&, wuxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            scaleTf.ScaleX(hoverScale);
            scaleTf.ScaleY(hoverScale);
            if (auto b = weakBorder.get()) {
                b.Background(hoverBg);
                b.BorderBrush(hoverRim);
            }
        });
    st.exitedTok = trigger.PointerExited(
        [scaleTf, weakBorder, clearBrush](wf::IInspectable const&,
                                          wuxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            scaleTf.ScaleX(1.0);
            scaleTf.ScaleY(1.0);
            if (auto b = weakBorder.get()) {
                b.Background(clearBrush);
                b.BorderBrush(clearBrush);
            }
        });
    st.pressedTok = trigger.PointerPressed(
        [scaleTf, pressScale](wf::IInspectable const&,
                              wuxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            scaleTf.ScaleX(pressScale);
            scaleTf.ScaleY(pressScale);
        });
    st.releasedTok = trigger.PointerReleased(
        [scaleTf, hoverScale](wf::IInspectable const&,
                              wuxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            scaleTf.ScaleX(hoverScale);
            scaleTf.ScaleY(hoverScale);
        });
    st.hasEvents = true;
}

static void ApplyUwpStyling(InstanceHandle handle,
                            wux::FrameworkElement const& fe,
                            std::wstring_view elemType) {
    if (!IsProcessEnabledForUwp() || g_unloading.load()) return;

    std::wstring name(fe.Name());
    std::wstring parentCls = GetUwpParentClass(fe, 1);

    // Shared ToolTip, MenuFlyoutPresenter & FlyoutPresenter across all UWP shell hosts
    if (name == L"LayoutRoot" &&
        parentCls.find(L"ToolTip") != std::wstring::npos) {
        SetUwpGlassCard(handle, fe, 14.0, 1.0);
        return;
    }
    if (elemType.find(L"Border") != std::wstring_view::npos &&
        parentCls.find(L"MenuFlyoutPresenter") != std::wstring::npos) {
        SetUwpGlassCard(handle, fe, 14.0, 1.0);
        return;
    }
    if (elemType.find(L"FlyoutPresenter") != std::wstring_view::npos &&
        elemType.find(L"MenuFlyoutPresenter") == std::wstring_view::npos) {
        SetUwpGlassCard(handle, fe, 16.0, 1.0);
        return;
    }

    if (g_process == HostProcess::Explorer && g_settings.enableTaskbar.load()) {
        if (name == L"RootGrid" &&
            parentCls.find(L"TaskbarFrame") != std::wstring::npos) {
            SetUwpTopRimOnly(handle, fe);
            return;
        }
        if (name == L"BackgroundFill" &&
            HasUwpAncestorClassOrName(fe, L"TaskbarBackground", L"", 4)) {
            SetUwpShapeFillGlass(handle, fe);
            return;
        }
        if (name == L"BackgroundStroke" &&
            HasUwpAncestorClassOrName(fe, L"TaskbarBackground", L"", 4)) {
            CollapseUwpElement(handle, fe);
            return;
        }
        if (name == L"OverflowFlyoutBackgroundBorder" ||
            (elemType.find(L"Border") != std::wstring_view::npos &&
             GetUwpAncestorName(fe, 1) == L"OverflowRootGrid")) {
            SetUwpGlassCard(handle, fe, 16.0, 1.0);
            return;
        }
        if (name == L"OverflowRootGrid" ||
            name == L"VolumeConfirmator" ||
            name == L"BrightnessConfirmator") {
            SetUwpTransparentBg(handle, fe);
            return;
        }
        if (name == L"ConfirmatorMainGrid") {
            SetUwpGlassCard(handle, fe, 16.0, 1.2);
            return;
        }
        if (elemType.find(L"Grid") != std::wstring_view::npos &&
            HasUwpAncestorClassOrName(fe, L"InputSwitcher", L"", 5)) {
            if (parentCls.find(L"ContentPresenter") != std::wstring::npos) {
                SetUwpGlassCard(handle, fe, 16.0, 1.0);
                return;
            }
            if (parentCls.find(L"Grid") != std::wstring::npos) {
                SetUwpTransparentBg(handle, fe);
                return;
            }
        }
        if (name == L"HoverFlyoutBackground" ||
            name == L"VirtualDesktopSwitcherBackground" ||
            name == L"VirtualDesktopBarBackground" ||
            name == L"SnapBarBorder" || name == L"SnapPickerBorder" ||
            elemType.find(L"SwitchItemList") != std::wstring_view::npos) {
            SetUwpGlassCard(handle, fe, 16.0, 1.0);
            return;
        }
        if (name == L"BackgroundDimmingLayer" ||
            (name == L"BackgroundElement" &&
             GetUwpAncestorName(fe, 1) == L"ModalRootGrid")) {
            SetUwpTransparentBg(handle, fe);
            return;
        }
        if (elemType.find(L"TaskListButtonPanel") != std::wstring_view::npos ||
            elemType.find(L"TaskListLabeledButtonPanel") !=
                std::wstring_view::npos) {
            auto bg = FindUwpDescendantByName(fe, L"BackgroundElement", 3)
                          .try_as<wuxc::Border>();
            AttachUwpHoverBounce(handle, fe, bg, 1.08, 0.90, 10.0);
            return;
        }
    } else if (g_process == HostProcess::StartMenu &&
               g_settings.enableStartMenu.load()) {
        if (name == L"AcrylicBorder" || name == L"AppBorder" ||
            name == L"AccentAppBorder") {
            SetUwpGlassCard(handle, fe, 18.0, 1.2);
            return;
        }
        if (name == L"BorderElement" ||
            (elemType.find(L"Border") != std::wstring_view::npos &&
             HasUwpAncestorClassOrName(fe, L"FolderModal", L"", 3))) {
            SetUwpGlassCard(handle, fe, 14.0, 1.0);
            return;
        }
        if (name == L"AcrylicOverlay" || name == L"LayerBorder" ||
            name == L"AccentLayerBorder") {
            CollapseUwpElement(handle, fe);
            return;
        }
        if (name == L"ContentBorder" &&
            elemType.find(L"Border") != std::wstring_view::npos) {
            auto bg = FindUwpDescendantByName(fe, L"BackgroundBorder", 3)
                          .try_as<wuxc::Border>();
            AttachUwpHoverBounce(handle, fe, bg, 1.03, 0.95, 12.0);
            return;
        }
        if (name == L"ShowAllAppsButton") {
            SetUwpGlassCard(handle, fe, 12.0, 1.0);
            AttachUwpHoverBounce(handle, fe, nullptr, 1.03, 0.95, 12.0);
            return;
        }
        if (elemType.find(L"NavigationPaneButton") != std::wstring_view::npos ||
            elemType.find(L"AppListViewItem") != std::wstring_view::npos) {
            auto bg = FindUwpDescendantByName(fe, L"BackgroundBorder", 3)
                          .try_as<wuxc::Border>();
            AttachUwpHoverBounce(handle, fe, bg, 1.03, 0.95, 12.0);
            return;
        }
    } else if (g_process == HostProcess::Search &&
               g_settings.enableSearch.load()) {
        if (name == L"TaskbarSearchBackground" || name == L"AcrylicBorder" ||
            name == L"AppBorder" || name == L"AccentAppBorder") {
            SetUwpGlassCard(handle, fe, 18.0, 1.2);
            return;
        }
        if (name == L"BorderElement") {
            SetUwpGlassCard(handle, fe, 14.0, 1.0);
            return;
        }
        if (name == L"AcrylicOverlay" || name == L"LayerBorder" ||
            name == L"AccentLayerBorder") {
            CollapseUwpElement(handle, fe);
            return;
        }
        if (name == L"WebViewGrid" ||
            (name == L"RootGrid" &&
             parentCls.find(L"TaskbarSearchPage") != std::wstring::npos)) {
            SetUwpTransparentBg(handle, fe);
            return;
        }
        if (winrt::get_class_name(fe) == L"WebView2Standalone.Controls.WebView2") {
            std::lock_guard<std::mutex> lock(g_uwpMutex);
            auto& st = GetOrSaveUwp(handle, fe);
            if (!st.isWebView2) {
                winrt::com_ptr<IWebView2StandaloneIWebView2> wv;
                if (SUCCEEDED(
                        reinterpret_cast<IUnknown*>(winrt::get_abi(fe))
                            ->QueryInterface(kIidWebView2StandaloneIWebView2,
                                             wv.put_void())) &&
                    wv) {
                    st.isWebView2 = true;
                    ApplyWebView2Js(wv.get());
                    wf::TypedEventHandler<wf::IInspectable, wf::IInspectable>
                        handler = [](wf::IInspectable const& sender,
                                     wf::IInspectable const& args) {
                            if (g_unloading.load()) return;
                            winrt::com_ptr<ICoreWebView2NavCompletedArgs> nav;
                            if (FAILED(
                                    reinterpret_cast<IUnknown*>(
                                        winrt::get_abi(args))
                                        ->QueryInterface(
                                            kIidICoreWebView2NavigationCompletedEventArgs,
                                            nav.put_void())) ||
                                !nav) {
                                return;
                            }
                            bool ok = false;
                            if (FAILED(nav->get_IsSuccess(&ok)) || !ok) return;
                            winrt::com_ptr<IWebView2StandaloneIWebView2> wv2;
                            if (SUCCEEDED(
                                    reinterpret_cast<IUnknown*>(
                                        winrt::get_abi(sender))
                                        ->QueryInterface(
                                            kIidWebView2StandaloneIWebView2,
                                            wv2.put_void())) &&
                                wv2) {
                                ApplyWebView2Js(wv2.get());
                            }
                        };
                    wv->add_NavigationCompleted(*reinterpret_cast<void**>(&handler),
                                                &st.navTok);
                }
            }
            return;
        }
    } else if ((g_process == HostProcess::ShellExperience ||
                g_process == HostProcess::ShellHost) &&
               g_settings.enableNotificationCenter.load()) {
        // Force desktop acrylic blur on Quick Settings / Notification Center CoreWindow
        // so glass panels remain translucent regardless of Energy Saver or theme state.
        if (name == L"NotificationCenterGrid" ||
            name == L"CalendarCenterGrid" ||
            name == L"ControlCenterRegion" ||
            name == L"MediaTransportControlsRegion" ||
            name == L"JumpListRestyledAcrylic" ||
            name == L"JumpListAcrylic" ||
            name == L"ToastBackgroundBorder" ||
            name == L"ToastBackgroundBorder2") {
            SetUwpGlassCard(handle, fe, 18.0, 1.2);
            return;
        }
        if (name == L"MediaTransportControlsRoot" ||
            name == L"PageContent" || name == L"FullScreenPageRoot" ||
            name == L"PageHeader" || name == L"CalendarControlScrollViewer" ||
            name == L"CalendarHeaderMinimizedOverlay" ||
            name == L"FocusGrid" || name == L"ListContent" ||
            name == L"NotificationCenterTopBanner" ||
            name == L"NotificationListView" ||
            elemType.find(L"FlexibleToastView") != std::wstring_view::npos ||
            (elemType.find(L"Border") != std::wstring_view::npos &&
             (GetUwpAncestorName(fe, 1) == L"L1Grid" ||
              HasUwpAncestorClassOrName(fe, L"", L"PageContent", 3)))) {
            SetUwpTransparentBg(handle, fe);
            return;
        }
        if (name == L"ToggleButton" &&
            elemType.find(L"PaginatedToggleButton") != std::wstring_view::npos) {
            AttachUwpHoverBounce(handle, fe, nullptr, 1.04, 0.93, 12.0);
            return;
        }
        if (elemType.find(L"Button") != std::wstring_view::npos &&
            HasUwpAncestorClassOrName(fe, L"MediaTransportControls", L"", 5)) {
            AttachUwpHoverBounce(handle, fe, nullptr, 1.08, 0.91, 10.0);
            return;
        }
    }
}

static void RestoreUwpElement(UwpSavedState const& st) {
    auto fe = st.weakEl.get();
    if (!fe) return;
    try {
        if (st.bgChangedTok != 0 && st.bgProp) {
            fe.UnregisterPropertyChangedCallback(st.bgProp, st.bgChangedTok);
        }
        if (st.fillChangedTok != 0) {
            fe.UnregisterPropertyChangedCallback(wuxs::Shape::FillProperty(),
                                                 st.fillChangedTok);
        }
        if (st.hasFill) {
            g_uwpPropModifying = true;
            if (!st.origFill ||
                st.origFill == wux::DependencyProperty::UnsetValue()) {
                fe.ClearValue(wuxs::Shape::FillProperty());
            } else {
                fe.SetValue(wuxs::Shape::FillProperty(), st.origFill);
            }
            g_uwpPropModifying = false;
        }
        if (st.isWebView2) {
            winrt::com_ptr<IWebView2StandaloneIWebView2> wv;
            if (SUCCEEDED(
                    reinterpret_cast<IUnknown*>(winrt::get_abi(fe))
                        ->QueryInterface(kIidWebView2StandaloneIWebView2,
                                         wv.put_void())) &&
                wv) {
                ClearWebView2Js(wv.get());
                wv->remove_NavigationCompleted(st.navTok);
            }
        }
        if (st.hasEvents) {
            fe.PointerEntered(st.enteredTok);
            fe.PointerExited(st.exitedTok);
            fe.PointerPressed(st.pressedTok);
            fe.PointerReleased(st.releasedTok);
        }
        if (st.hasTransform) {
            fe.RenderTransform(st.origTransform);
            fe.RenderTransformOrigin(st.origOrigin);
        }
        if (st.hasVisibility) fe.Visibility(st.origVisibility);

        auto restoreProp = [&](wux::DependencyProperty const& dp,
                               wf::IInspectable const& val) {
            g_uwpPropModifying = true;
            if (!val || val == wux::DependencyProperty::UnsetValue()) {
                fe.ClearValue(dp);
            } else {
                fe.SetValue(dp, val);
            }
            g_uwpPropModifying = false;
        };
        if (auto p = fe.try_as<wuxc::Panel>()) {
            if (st.hasBg) restoreProp(wuxc::Panel::BackgroundProperty(), st.origBg);
            if (auto g = fe.try_as<wuxc::Grid>()) {
                if (st.hasBorderBrush) {
                    restoreProp(wuxc::Grid::BorderBrushProperty(),
                                st.origBorderBrush);
                }
                if (st.hasBorderThickness) {
                    restoreProp(wuxc::Grid::BorderThicknessProperty(),
                                st.origBorderThickness);
                }
                if (st.hasCornerRadius) {
                    restoreProp(wuxc::Grid::CornerRadiusProperty(),
                                st.origCornerRadius);
                }
            }
        } else if (auto b = fe.try_as<wuxc::Border>()) {
            if (st.hasBg) restoreProp(wuxc::Border::BackgroundProperty(), st.origBg);
            if (st.hasBorderBrush) {
                restoreProp(wuxc::Border::BorderBrushProperty(),
                            st.origBorderBrush);
            }
            if (st.hasBorderThickness) {
                restoreProp(wuxc::Border::BorderThicknessProperty(),
                            st.origBorderThickness);
            }
            if (st.hasCornerRadius) {
                restoreProp(wuxc::Border::CornerRadiusProperty(),
                            st.origCornerRadius);
            }
        } else if (auto cp = fe.try_as<wuxc::ContentPresenter>()) {
            if (st.hasBg) {
                restoreProp(wuxc::ContentPresenter::BackgroundProperty(), st.origBg);
            }
            if (st.hasBorderBrush) {
                restoreProp(wuxc::ContentPresenter::BorderBrushProperty(),
                            st.origBorderBrush);
            }
            if (st.hasBorderThickness) {
                restoreProp(wuxc::ContentPresenter::BorderThicknessProperty(),
                            st.origBorderThickness);
            }
            if (st.hasCornerRadius) {
                restoreProp(wuxc::ContentPresenter::CornerRadiusProperty(),
                            st.origCornerRadius);
            }
        } else if (auto ctrl = fe.try_as<wuxc::Control>()) {
            if (st.hasBg) {
                restoreProp(wuxc::Control::BackgroundProperty(), st.origBg);
            }
            if (st.hasBorderBrush) {
                restoreProp(wuxc::Control::BorderBrushProperty(),
                            st.origBorderBrush);
            }
            if (st.hasBorderThickness) {
                restoreProp(wuxc::Control::BorderThicknessProperty(),
                            st.origBorderThickness);
            }
            if (st.hasCornerRadius) {
                restoreProp(wuxc::Control::CornerRadiusProperty(),
                            st.origCornerRadius);
            }
        }
    } catch (...) {
    }
}

static void WINAPI RestoreUwpForCurrentThread(PVOID) {
    const DWORD tid = GetCurrentThreadId();
    std::vector<UwpSavedState> mine;
    {
        std::lock_guard<std::mutex> lock(g_uwpMutex);
        if (!g_uwpSaved) return;
        for (auto it = g_uwpSaved->begin(); it != g_uwpSaved->end();) {
            if (it->second.threadId == tid) {
                mine.push_back(std::move(it->second));
                it = g_uwpSaved->erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto& st : mine) {
        RestoreUwpElement(st);
    }
    // `mine` releases all strong XAML references on this UI thread.
}

static void RestoreAllUwpElements(bool resetMap) {
    std::vector<DWORD> tids;
    {
        std::lock_guard<std::mutex> lock(g_uwpMutex);
        if (g_uwpSaved) {
            for (const auto& [handle, st] : *g_uwpSaved) {
                if (st.threadId != 0 &&
                    std::find(tids.begin(), tids.end(), st.threadId) ==
                        tids.end()) {
                    tids.push_back(st.threadId);
                }
            }
        }
    }
    for (DWORD tid : tids) {
        if (HWND hwnd = FindThreadWindow(tid)) {
            RunFromWindowThread(hwnd, RestoreUwpForCurrentThread, nullptr);
        }
    }
    if (resetMap) {
        std::lock_guard<std::mutex> lock(g_uwpMutex);
        if (g_uwpSaved && g_uwpSaved->empty()) {
            g_uwpSaved.reset();
        }
    }
}

class UwpTreeWatcher
    : public winrt::implements<UwpTreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
public:
    explicit UwpTreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_diag(site.as<IXamlDiagnostics>()) {
        m_diag->QueryInterface(kIidIXamlDiagnosticsTestHooks,
                               m_hooks.put_void());
        AddRef();
        HANDLE th = CreateThread(
            nullptr, 0,
            [](LPVOID p) -> DWORD {
                auto* self = reinterpret_cast<UwpTreeWatcher*>(p);
                if (!self->m_unadvised.load() && !g_unloading.load()) {
                    g_reportCompositionDiagAsDisabled.store(true);
                    self->m_diag.as<IVisualTreeService3>()
                        ->AdviseVisualTreeChange(self);
                    g_reportCompositionDiagAsDisabled.store(false);
                }
                self->Release();
                return 0;
            },
            this, 0, nullptr);
        if (th) {
            m_adviseThread.store(th);
        } else {
            Release();
        }
    }

    ~UwpTreeWatcher() {
        if (HANDLE th = m_adviseThread.exchange(nullptr)) {
            CloseHandle(th);
        }
    }

    void UnadviseAndWait() {
        m_unadvised.store(true);
        if (HANDLE th = m_adviseThread.exchange(nullptr)) {
            if (GetThreadId(th) != GetCurrentThreadId()) {
                WaitForSingleObject(th, 5000);
            }
            CloseHandle(th);
        }
        try {
            m_diag.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
        } catch (...) {
        }
        for (int i = 0; i < 200 && m_inCallback.load() > 0; i++) {
            Sleep(10);
        }
    }

    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation,
                                                 VisualElement element,
                                                 VisualMutationType type) override {
        struct Guard {
            std::atomic<int>& counter;
            explicit Guard(std::atomic<int>& c) : counter(c) {
                counter.fetch_add(1);
            }
            ~Guard() { counter.fetch_sub(1); }
        } guard(m_inCallback);
        try {
            if (!m_unadvised.load() && !g_unloading.load() &&
                g_uwpActive.load()) {
                if (type == Add) {
                    wf::IInspectable obj;
                    if (SUCCEEDED(m_diag->GetIInspectableFromHandle(
                            element.Handle,
                            reinterpret_cast<::IInspectable**>(
                                winrt::put_abi(obj)))) &&
                        obj) {
                        if (auto fe = obj.try_as<wux::FrameworkElement>()) {
                            ApplyUwpStyling(element.Handle, fe,
                                            element.Type ? element.Type : L"");
                        }
                    }
                } else if (type == Remove) {
                    std::optional<UwpSavedState> removed;
                    {
                        std::lock_guard<std::mutex> lock(g_uwpMutex);
                        if (g_uwpSaved) {
                            auto it = g_uwpSaved->find(element.Handle);
                            if (it != g_uwpSaved->end()) {
                                removed.emplace(std::move(it->second));
                                g_uwpSaved->erase(it);
                            }
                        }
                    }
                    if (removed) {
                        RestoreUwpElement(*removed);
                    }
                }
            }
            if (m_hooks) {
                if (type == Add) {
                    m_hooks->UnregisterInstance(element.Handle);
                    m_hooks->UnregisterInstance(relation.Parent);
                } else if (type == Remove) {
                    m_hooks->UnregisterInstance(element.Handle);
                }
            }
        } catch (...) {
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle,
                                                    VisualElementState,
                                                    LPCWSTR) noexcept override {
        return S_OK;
    }

private:
    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_hooks;
    std::atomic<HANDLE> m_adviseThread{nullptr};
    std::atomic<int> m_inCallback{0};
    std::atomic<bool> m_unadvised{false};
};

// {6A1E7E41-3E0D-4B52-9A61-3B44B1A9D301}
static constexpr CLSID kClsidUwpTAP = {
    0x6a1e7e41,
    0x3e0d,
    0x4b52,
    {0x9a, 0x61, 0x3b, 0x44, 0xb1, 0xa9, 0xd3, 0x01}};

[[clang::no_destroy]] static winrt::com_ptr<UwpTreeWatcher> g_uwpWatcher;
static SRWLOCK g_uwpWatcherLock = SRWLOCK_INIT;

class UwpTAP : public winrt::implements<UwpTAP, IObjectWithSite, winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override {
        winrt::com_ptr<UwpTreeWatcher> prev;
        {
            AcquireSRWLockExclusive(&g_uwpWatcherLock);
            std::swap(g_uwpWatcher, prev);
            ReleaseSRWLockExclusive(&g_uwpWatcherLock);
        }
        if (prev) prev->UnadviseAndWait();

        m_site.copy_from(pUnkSite);
        if (m_site) {
            FreeLibrary(GetCurrentModuleHandle());
            auto next = winrt::make_self<UwpTreeWatcher>(m_site);
            AcquireSRWLockExclusive(&g_uwpWatcherLock);
            g_uwpWatcher = std::move(next);
            ReleaseSRWLockExclusive(&g_uwpWatcherLock);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) noexcept override {
        return m_site.as(riid, ppv);
    }

private:
    winrt::com_ptr<IUnknown> m_site;
};

// ============================================================================
// SECTION 7: WINUI 3 XAML STYLER (File Explorer & Desktop Context Menus)
// ============================================================================

struct WinUi3SavedState {
    winrt::weak_ref<mux::FrameworkElement> weakEl;
    DWORD threadId = 0;
    bool hasBg = false;
    wf::IInspectable origBg{nullptr};
    mux::DependencyProperty bgProp{nullptr};
    int64_t bgChangedTok = 0;
    bool hasBorderBrush = false;
    wf::IInspectable origBorderBrush{nullptr};
    bool hasBorderThickness = false;
    wf::IInspectable origBorderThickness{nullptr};
    bool hasCornerRadius = false;
    wf::IInspectable origCornerRadius{nullptr};
    bool hasVisibility = false;
    mux::Visibility origVisibility = mux::Visibility::Visible;
    bool hasTransform = false;
    muxm::Transform origTransform{nullptr};
    wf::Point origOrigin{};
    bool hasEvents = false;
    winrt::event_token enteredTok{};
    winrt::event_token exitedTok{};
    winrt::event_token pressedTok{};
    winrt::event_token releasedTok{};
};

static std::mutex g_wu3Mutex;
[[clang::no_destroy]] static std::optional<
    std::unordered_map<InstanceHandle, WinUi3SavedState>>
    g_wu3Saved;
static std::atomic<bool> g_wu3Active{false};
static thread_local bool g_wu3PropModifying = false;

static std::unordered_map<InstanceHandle, WinUi3SavedState>& EnsureWu3Saved() {
    if (!g_wu3Saved) g_wu3Saved.emplace();
    return *g_wu3Saved;
}

static void AttachWu3BgLock(WinUi3SavedState& st,
                            mux::FrameworkElement const& fe,
                            mux::DependencyProperty const& dp,
                            muxm::Brush const& desiredBrush) {
    if (st.bgChangedTok != 0 && st.bgProp) {
        try {
            fe.UnregisterPropertyChangedCallback(st.bgProp, st.bgChangedTok);
        } catch (...) {
        }
        st.bgChangedTok = 0;
    }
    st.bgProp = dp;
    st.bgChangedTok = fe.RegisterPropertyChangedCallback(
        dp, [desiredBrush](mux::DependencyObject const& sender,
                           mux::DependencyProperty const& prop) {
            if (g_wu3PropModifying || g_unloading.load()) return;
            try {
                auto cur = sender.GetValue(prop);
                if (cur && winrt::get_abi(cur) == winrt::get_abi(desiredBrush)) {
                    return;
                }
                g_wu3PropModifying = true;
                sender.SetValue(prop, desiredBrush);
            } catch (...) {
            }
            g_wu3PropModifying = false;
        });
}

static std::wstring GetWu3ParentClass(mux::DependencyObject const& obj) {
    auto cur = muxm::VisualTreeHelper::GetParent(obj);
    return cur ? std::wstring(winrt::get_class_name(cur)) : std::wstring();
}

static bool HasWu3Ancestor(mux::DependencyObject const& obj,
                           std::wstring_view clsSubstr,
                           std::wstring_view nameMatch = L"",
                           int maxDepth = 6) {
    auto cur = muxm::VisualTreeHelper::GetParent(obj);
    for (int i = 0; i < maxDepth && cur; i++) {
        bool clsOk = clsSubstr.empty() ||
                     std::wstring_view(winrt::get_class_name(cur))
                             .find(clsSubstr) != std::wstring_view::npos;
        if (clsOk) {
            if (nameMatch.empty()) return true;
            if (auto fe = cur.try_as<mux::FrameworkElement>()) {
                if (std::wstring_view(fe.Name()) == nameMatch) return true;
            }
        }
        cur = muxm::VisualTreeHelper::GetParent(cur);
    }
    return false;
}

static WinUi3SavedState& GetOrSaveWu3(InstanceHandle handle,
                                      mux::FrameworkElement const& fe) {
    auto& st = EnsureWu3Saved()[handle];
    if (!st.weakEl.get()) st.weakEl = winrt::make_weak(fe);
    if (st.threadId == 0) st.threadId = GetCurrentThreadId();
    return st;
}

static void SetWu3Glass(InstanceHandle handle,
                        mux::FrameworkElement const& fe,
                        double cornerRadius,
                        double borderThickness,
                        bool transparentBgOnly = false) {
    float blur = static_cast<float>(ClampInt(g_settings.blurAmount.load(), 0, 60));
    BYTE alpha = transparentBgOnly ? 0 : ClampInt(GetTintAlpha(), 15, 110);
    wu::Color tint{alpha, 0x1E, 0x1E, 0x1E};
    muxm::Brush bgBrush = transparentBgOnly
                              ? muxm::Brush(MakeWinUi3Solid({0, 0, 0, 0}))
                              : muxm::Brush(winrt::make<WinUi3GlassBlurBrush>(
                                    fe, blur, tint));
    const bool dynRim = g_settings.enableDynamicLightRefraction.load() &&
                        g_settings.refractionStrength.load() > 0;
    const double effBt = dynRim ? std::max(borderThickness, 1.3) : borderThickness;
    auto rimBrush = MakeWinUi3RimBrush(fe);
    mux::Thickness bt{effBt, effBt, effBt, effBt};
    mux::CornerRadius cr{cornerRadius, cornerRadius, cornerRadius, cornerRadius};

    std::lock_guard<std::mutex> lock(g_wu3Mutex);
    auto& st = GetOrSaveWu3(handle, fe);

    if (auto p = fe.try_as<muxc::Panel>()) {
        if (!st.hasBg) {
            st.origBg = p.ReadLocalValue(muxc::Panel::BackgroundProperty());
            st.hasBg = true;
        }
        g_wu3PropModifying = true;
        p.Background(bgBrush);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Panel::BackgroundProperty(), bgBrush);
        if (auto g = fe.try_as<muxc::Grid>()) {
            if (!st.hasBorderBrush) {
                st.origBorderBrush =
                    g.ReadLocalValue(muxc::Grid::BorderBrushProperty());
                st.hasBorderBrush = true;
            }
            if (!st.hasBorderThickness) {
                st.origBorderThickness =
                    g.ReadLocalValue(muxc::Grid::BorderThicknessProperty());
                st.hasBorderThickness = true;
            }
            if (!st.hasCornerRadius) {
                st.origCornerRadius =
                    g.ReadLocalValue(muxc::Grid::CornerRadiusProperty());
                st.hasCornerRadius = true;
            }
            g.BorderBrush(rimBrush);
            g.BorderThickness(bt);
            g.CornerRadius(cr);
        }
    } else if (auto b = fe.try_as<muxc::Border>()) {
        if (!st.hasBg) {
            st.origBg = b.ReadLocalValue(muxc::Border::BackgroundProperty());
            st.hasBg = true;
        }
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                b.ReadLocalValue(muxc::Border::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness =
                b.ReadLocalValue(muxc::Border::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                b.ReadLocalValue(muxc::Border::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        g_wu3PropModifying = true;
        b.Background(bgBrush);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Border::BackgroundProperty(), bgBrush);
        b.BorderBrush(rimBrush);
        b.BorderThickness(bt);
        b.CornerRadius(cr);
    } else if (auto ctrl = fe.try_as<muxc::Control>()) {
        if (!st.hasBg) {
            st.origBg = ctrl.ReadLocalValue(muxc::Control::BackgroundProperty());
            st.hasBg = true;
        }
        if (!st.hasBorderBrush) {
            st.origBorderBrush =
                ctrl.ReadLocalValue(muxc::Control::BorderBrushProperty());
            st.hasBorderBrush = true;
        }
        if (!st.hasBorderThickness) {
            st.origBorderThickness =
                ctrl.ReadLocalValue(muxc::Control::BorderThicknessProperty());
            st.hasBorderThickness = true;
        }
        if (!st.hasCornerRadius) {
            st.origCornerRadius =
                ctrl.ReadLocalValue(muxc::Control::CornerRadiusProperty());
            st.hasCornerRadius = true;
        }
        g_wu3PropModifying = true;
        ctrl.Background(bgBrush);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Control::BackgroundProperty(), bgBrush);
        ctrl.BorderBrush(rimBrush);
        ctrl.BorderThickness(bt);
        ctrl.CornerRadius(cr);
    }
}

static void SetWu3Transparent(InstanceHandle handle,
                              mux::FrameworkElement const& fe) {
    auto clear = MakeWinUi3Solid({0, 0, 0, 0});
    std::lock_guard<std::mutex> lock(g_wu3Mutex);
    auto& st = GetOrSaveWu3(handle, fe);
    if (auto p = fe.try_as<muxc::Panel>()) {
        if (!st.hasBg) {
            st.origBg = p.ReadLocalValue(muxc::Panel::BackgroundProperty());
            st.hasBg = true;
        }
        g_wu3PropModifying = true;
        p.Background(clear);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Panel::BackgroundProperty(), clear);
    } else if (auto b = fe.try_as<muxc::Border>()) {
        if (!st.hasBg) {
            st.origBg = b.ReadLocalValue(muxc::Border::BackgroundProperty());
            st.hasBg = true;
        }
        g_wu3PropModifying = true;
        b.Background(clear);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Border::BackgroundProperty(), clear);
    } else if (auto ctrl = fe.try_as<muxc::Control>()) {
        if (!st.hasBg) {
            st.origBg = ctrl.ReadLocalValue(muxc::Control::BackgroundProperty());
            st.hasBg = true;
        }
        g_wu3PropModifying = true;
        ctrl.Background(clear);
        g_wu3PropModifying = false;
        AttachWu3BgLock(st, fe, muxc::Control::BackgroundProperty(), clear);
    }
}

static void CollapseWu3(InstanceHandle handle,
                        mux::FrameworkElement const& fe) {
    std::lock_guard<std::mutex> lock(g_wu3Mutex);
    auto& st = GetOrSaveWu3(handle, fe);
    if (!st.hasVisibility) {
        st.origVisibility = fe.Visibility();
        st.hasVisibility = true;
    }
    fe.Visibility(mux::Visibility::Collapsed);
}

static void AttachWu3MenuHover(InstanceHandle handle,
                               mux::FrameworkElement const& fe,
                               double cornerRadius) {
    std::lock_guard<std::mutex> lock(g_wu3Mutex);
    auto& st = GetOrSaveWu3(handle, fe);
    if (st.hasEvents) return;

    auto ctrl = fe.try_as<muxc::Control>();
    if (!ctrl) return;
    if (!st.hasCornerRadius) {
        st.origCornerRadius = ctrl.ReadLocalValue(muxc::Control::CornerRadiusProperty());
        st.hasCornerRadius = true;
    }
    ctrl.CornerRadius({cornerRadius, cornerRadius, cornerRadius, cornerRadius});

    st.origTransform = fe.RenderTransform();
    st.origOrigin = fe.RenderTransformOrigin();
    st.hasTransform = true;
    fe.RenderTransformOrigin({0.5f, 0.5f});
    muxm::ScaleTransform tf;
    tf.ScaleX(1.0);
    tf.ScaleY(1.0);
    fe.RenderTransform(tf);

    auto weakCtrl = winrt::make_weak(ctrl);
    auto hoverBg = MakeWinUi3Solid({0x16, 0xFF, 0xFF, 0xFF});
    auto clearBg = MakeWinUi3Solid({0, 0, 0, 0});

    st.enteredTok = fe.PointerEntered(
        [tf, weakCtrl, hoverBg](wf::IInspectable const&,
                                muxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            tf.ScaleX(1.02);
            tf.ScaleY(1.02);
            if (auto c = weakCtrl.get()) c.Background(hoverBg);
        });
    st.exitedTok = fe.PointerExited(
        [tf, weakCtrl, clearBg](wf::IInspectable const&,
                                muxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            tf.ScaleX(1.0);
            tf.ScaleY(1.0);
            if (auto c = weakCtrl.get()) c.Background(clearBg);
        });
    st.pressedTok = fe.PointerPressed(
        [tf](wf::IInspectable const&, muxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            tf.ScaleX(0.96);
            tf.ScaleY(0.96);
        });
    st.releasedTok = fe.PointerReleased(
        [tf](wf::IInspectable const&, muxi::PointerRoutedEventArgs const&) {
            if (g_unloading.load()) return;
            tf.ScaleX(1.02);
            tf.ScaleY(1.02);
        });
    st.hasEvents = true;
}

static void ApplyWu3Styling(InstanceHandle handle,
                            mux::FrameworkElement const& fe,
                            std::wstring_view elemType) {
    if (!g_settings.enableFileExplorer.load() || g_unloading.load()) return;
    std::wstring name(fe.Name());
    std::wstring parentCls = GetWu3ParentClass(fe);

    // Desktop & File Explorer modern context menu flyouts
    if (elemType.find(L"Border") != std::wstring_view::npos &&
        parentCls.find(L"MenuFlyoutPresenter") != std::wstring::npos) {
        SetWu3Glass(handle, fe, 14.0, 1.0, /*transparentBgOnly=*/false);
        return;
    }
    if (elemType.find(L"MenuFlyoutItem") != std::wstring_view::npos ||
        elemType.find(L"ToggleMenuFlyoutItem") != std::wstring_view::npos ||
        elemType.find(L"MenuFlyoutSubItem") != std::wstring_view::npos) {
        AttachWu3MenuHover(handle, fe, 10.0);
        return;
    }

    // File Explorer content & command containers made transparent so the
    // window acrylic shows uniformly without double-darkening.
    if (name == L"DetailsViewControlRootGrid" || name == L"HomeViewRootGrid" ||
        name == L"CommandBarControlRootGrid" || name == L"RootContainer" ||
        name == L"ContentRoot" || name == L"DetailsViewThumbnail" ||
        (elemType.find(L"Grid") != std::wstring_view::npos &&
         (parentCls.find(L"GalleryViewControl") != std::wstring_view::npos ||
          parentCls.find(L"CommandBarControl_Wave1") !=
              std::wstring_view::npos))) {
        SetWu3Transparent(handle, fe);
        return;
    }
    if (name == L"LayoutRoot" &&
        parentCls.find(L"TabViewItem") != std::wstring::npos) {
        SetWu3Glass(handle, fe, 12.0, 1.0);
        return;
    }
    if (name == L"PART_LayoutRoot" ||
        (name == L"BorderElement" &&
         HasWu3Ancestor(fe, L"AutoSuggestBox", L"FileExplorerSearchBox", 5))) {
        SetWu3Glass(handle, fe, 14.0, 1.0);
        return;
    }
    if (elemType.find(L"AppBarButton") != std::wstring_view::npos ||
        elemType.find(L"AppBarToggleButton") != std::wstring_view::npos) {
        SetWu3Glass(handle, fe, 12.0, 1.0);
        return;
    }
    if (name == L"FileExplorerCommandBar" ||
        name == L"FileExplorerSecondaryCommandBar" ||
        name == L"NavigationBarControlGrid" || name == L"GalleryRootGrid" ||
        name == L"TabContainer") {
        SetWu3Transparent(handle, fe);
        return;
    }
    if (name == L"LeftBottomBorderLine" || name == L"RightBottomBorderLine" ||
        (elemType.find(L"Canvas") != std::wstring_view::npos &&
         HasWu3Ancestor(fe, L"TabViewItem", L"", 3))) {
        CollapseWu3(handle, fe);
        return;
    }
}

static void RestoreWu3Element(WinUi3SavedState const& st) {
    auto fe = st.weakEl.get();
    if (!fe) return;
    try {
        if (st.bgChangedTok != 0 && st.bgProp) {
            fe.UnregisterPropertyChangedCallback(st.bgProp, st.bgChangedTok);
        }
        if (st.hasEvents) {
            fe.PointerEntered(st.enteredTok);
            fe.PointerExited(st.exitedTok);
            fe.PointerPressed(st.pressedTok);
            fe.PointerReleased(st.releasedTok);
        }
        if (st.hasTransform) {
            fe.RenderTransform(st.origTransform);
            fe.RenderTransformOrigin(st.origOrigin);
        }
        if (st.hasVisibility) fe.Visibility(st.origVisibility);
        auto restoreProp = [&](mux::DependencyProperty const& dp,
                               wf::IInspectable const& val) {
            g_wu3PropModifying = true;
            if (!val || val == mux::DependencyProperty::UnsetValue()) {
                fe.ClearValue(dp);
            } else {
                fe.SetValue(dp, val);
            }
            g_wu3PropModifying = false;
        };
        if (auto p = fe.try_as<muxc::Panel>()) {
            if (st.hasBg) {
                restoreProp(muxc::Panel::BackgroundProperty(), st.origBg);
            }
            if (auto g = fe.try_as<muxc::Grid>()) {
                if (st.hasBorderBrush) {
                    restoreProp(muxc::Grid::BorderBrushProperty(),
                                st.origBorderBrush);
                }
                if (st.hasBorderThickness) {
                    restoreProp(muxc::Grid::BorderThicknessProperty(),
                                st.origBorderThickness);
                }
                if (st.hasCornerRadius) {
                    restoreProp(muxc::Grid::CornerRadiusProperty(),
                                st.origCornerRadius);
                }
            }
        } else if (auto b = fe.try_as<muxc::Border>()) {
            if (st.hasBg) {
                restoreProp(muxc::Border::BackgroundProperty(), st.origBg);
            }
            if (st.hasBorderBrush) {
                restoreProp(muxc::Border::BorderBrushProperty(),
                            st.origBorderBrush);
            }
            if (st.hasBorderThickness) {
                restoreProp(muxc::Border::BorderThicknessProperty(),
                            st.origBorderThickness);
            }
            if (st.hasCornerRadius) {
                restoreProp(muxc::Border::CornerRadiusProperty(),
                            st.origCornerRadius);
            }
        } else if (auto ctrl = fe.try_as<muxc::Control>()) {
            if (st.hasBg) {
                restoreProp(muxc::Control::BackgroundProperty(), st.origBg);
            }
            if (st.hasBorderBrush) {
                restoreProp(muxc::Control::BorderBrushProperty(),
                            st.origBorderBrush);
            }
            if (st.hasBorderThickness) {
                restoreProp(muxc::Control::BorderThicknessProperty(),
                            st.origBorderThickness);
            }
            if (st.hasCornerRadius) {
                restoreProp(muxc::Control::CornerRadiusProperty(),
                            st.origCornerRadius);
            }
        }
    } catch (...) {
        g_wu3PropModifying = false;
    }
}

static void WINAPI RestoreWu3ForCurrentThread(PVOID) {
    const DWORD tid = GetCurrentThreadId();
    std::vector<WinUi3SavedState> mine;
    {
        std::lock_guard<std::mutex> lock(g_wu3Mutex);
        if (!g_wu3Saved) return;
        for (auto it = g_wu3Saved->begin(); it != g_wu3Saved->end();) {
            if (it->second.threadId == tid) {
                mine.push_back(std::move(it->second));
                it = g_wu3Saved->erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto& st : mine) {
        RestoreWu3Element(st);
    }
    // `mine` releases all strong XAML references on this UI thread.
}

static void RestoreAllWu3Elements(bool resetMap) {
    std::vector<DWORD> tids;
    {
        std::lock_guard<std::mutex> lock(g_wu3Mutex);
        if (g_wu3Saved) {
            for (const auto& [handle, st] : *g_wu3Saved) {
                if (st.threadId != 0 &&
                    std::find(tids.begin(), tids.end(), st.threadId) ==
                        tids.end()) {
                    tids.push_back(st.threadId);
                }
            }
        }
    }
    for (DWORD tid : tids) {
        if (HWND hwnd = FindThreadWindow(tid)) {
            RunFromWindowThread(hwnd, RestoreWu3ForCurrentThread, nullptr);
        }
    }
    if (resetMap) {
        std::lock_guard<std::mutex> lock(g_wu3Mutex);
        if (g_wu3Saved && g_wu3Saved->empty()) {
            g_wu3Saved.reset();
        }
    }
}

class WinUi3TreeWatcher
    : public winrt::implements<WinUi3TreeWatcher,
                               IVisualTreeServiceCallback2,
                               winrt::non_agile> {
public:
    explicit WinUi3TreeWatcher(winrt::com_ptr<IUnknown> site)
        : m_diag(site.as<IXamlDiagnostics>()) {
        m_diag->QueryInterface(kIidIXamlDiagnosticsTestHooks,
                               m_hooks.put_void());
        AddRef();
        HANDLE th = CreateThread(
            nullptr, 0,
            [](LPVOID p) -> DWORD {
                auto* self = reinterpret_cast<WinUi3TreeWatcher*>(p);
                if (!self->m_unadvised.load() && !g_unloading.load()) {
                    self->m_diag.as<IVisualTreeService3>()
                        ->AdviseVisualTreeChange(self);
                }
                self->Release();
                return 0;
            },
            this, 0, nullptr);
        if (th) {
            m_adviseThread.store(th);
        } else {
            Release();
        }
    }

    ~WinUi3TreeWatcher() {
        if (HANDLE th = m_adviseThread.exchange(nullptr)) {
            CloseHandle(th);
        }
    }

    void UnadviseAndWait() {
        m_unadvised.store(true);
        if (HANDLE th = m_adviseThread.exchange(nullptr)) {
            if (GetThreadId(th) != GetCurrentThreadId()) {
                WaitForSingleObject(th, 5000);
            }
            CloseHandle(th);
        }
        try {
            m_diag.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
        } catch (...) {
        }
        for (int i = 0; i < 200 && m_inCallback.load() > 0; i++) {
            Sleep(10);
        }
    }

    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation,
                                                 VisualElement element,
                                                 VisualMutationType type) override {
        struct Guard {
            std::atomic<int>& counter;
            explicit Guard(std::atomic<int>& c) : counter(c) {
                counter.fetch_add(1);
            }
            ~Guard() { counter.fetch_sub(1); }
        } guard(m_inCallback);
        try {
            if (!m_unadvised.load() && !g_unloading.load() &&
                g_wu3Active.load()) {
                if (type == Add) {
                    wf::IInspectable obj;
                    if (SUCCEEDED(m_diag->GetIInspectableFromHandle(
                            element.Handle,
                            reinterpret_cast<::IInspectable**>(
                                winrt::put_abi(obj)))) &&
                        obj) {
                        if (auto fe = obj.try_as<mux::FrameworkElement>()) {
                            ApplyWu3Styling(element.Handle, fe,
                                            element.Type ? element.Type : L"");
                        }
                    }
                } else if (type == Remove) {
                    std::optional<WinUi3SavedState> removed;
                    {
                        std::lock_guard<std::mutex> lock(g_wu3Mutex);
                        if (g_wu3Saved) {
                            auto it = g_wu3Saved->find(element.Handle);
                            if (it != g_wu3Saved->end()) {
                                removed.emplace(std::move(it->second));
                                g_wu3Saved->erase(it);
                            }
                        }
                    }
                    if (removed) {
                        RestoreWu3Element(*removed);
                    }
                }
            }
            if (m_hooks) {
                if (type == Add) {
                    m_hooks->UnregisterInstance(element.Handle);
                    m_hooks->UnregisterInstance(relation.Parent);
                } else if (type == Remove) {
                    m_hooks->UnregisterInstance(element.Handle);
                }
            }
        } catch (...) {
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle,
                                                    VisualElementState,
                                                    LPCWSTR) noexcept override {
        return S_OK;
    }

private:
    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_hooks;
    std::atomic<HANDLE> m_adviseThread{nullptr};
    std::atomic<int> m_inCallback{0};
    std::atomic<bool> m_unadvised{false};
};

// {B82F5E19-4C7A-4D28-8F03-7C91E2A4B502}
static constexpr CLSID kClsidWu3TAP = {
    0xb82f5e19,
    0x4c7a,
    0x4d28,
    {0x8f, 0x03, 0x7c, 0x91, 0xe2, 0xa4, 0xb5, 0x02}};

[[clang::no_destroy]] static winrt::com_ptr<WinUi3TreeWatcher> g_wu3Watcher;
static SRWLOCK g_wu3WatcherLock = SRWLOCK_INIT;

class WinUi3TAP
    : public winrt::implements<WinUi3TAP, IObjectWithSite, winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* pUnkSite) override {
        winrt::com_ptr<WinUi3TreeWatcher> prev;
        {
            AcquireSRWLockExclusive(&g_wu3WatcherLock);
            std::swap(g_wu3Watcher, prev);
            ReleaseSRWLockExclusive(&g_wu3WatcherLock);
        }
        if (prev) prev->UnadviseAndWait();

        m_site.copy_from(pUnkSite);
        if (m_site) {
            FreeLibrary(GetCurrentModuleHandle());
            auto next = winrt::make_self<WinUi3TreeWatcher>(m_site);
            AcquireSRWLockExclusive(&g_wu3WatcherLock);
            g_wu3Watcher = std::move(next);
            ReleaseSRWLockExclusive(&g_wu3WatcherLock);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) noexcept override {
        return m_site.as(riid, ppv);
    }

private:
    winrt::com_ptr<IUnknown> m_site;
};

template <class T>
struct SimpleFactory
    : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter,
                                             REFIID riid,
                                             void** ppvObject) override try {
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        *ppvObject = nullptr;
        return winrt::make<T>().as(riid, ppvObject);
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) _Use_decl_annotations_ STDAPI
    DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try {
    if (rclsid == kClsidUwpTAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<UwpTAP>>().as(riid, ppv);
    }
    if (rclsid == kClsidWu3TAP) {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<WinUi3TAP>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX =
    decltype(&InitializeXamlDiagnosticsEx);

static std::atomic<bool> g_uwpTapInjected{false};
static std::atomic<bool> g_wu3TapInjected{false};

static HRESULT InjectUwpTapOnce() noexcept {
    bool expected = false;
    if (!g_uwpTapInjected.compare_exchange_strong(expected, true)) return S_OK;

    HMODULE self = GetCurrentModuleHandle();
    WCHAR path[MAX_PATH] = {};
    if (!self || !GetModuleFileNameW(self, path, MAX_PATH)) {
        g_uwpTapInjected.store(false);
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HMODULE wux = LoadLibraryExW(L"Windows.UI.Xaml.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!wux) {
        g_uwpTapInjected.store(false);
        return E_FAIL;
    }
    auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        g_uwpTapInjected.store(false);
        return E_FAIL;
    }

    HRESULT hr = E_FAIL;
    for (int i = 0; i < 10000; i++) {
        WCHAR conn[64];
        wsprintfW(conn, L"VisualDiagConnection%d", i + 1);
        hr = ixde(conn, GetCurrentProcessId(), L"", path, kClsidUwpTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) break;
    }
    if (FAILED(hr)) g_uwpTapInjected.store(false);
    return hr;
}

static HRESULT InjectWu3TapOnce() noexcept {
    bool expected = false;
    if (!g_wu3TapInjected.compare_exchange_strong(expected, true)) return S_OK;

    HMODULE self = GetCurrentModuleHandle();
    WCHAR path[MAX_PATH] = {};
    if (!self || !GetModuleFileNameW(self, path, MAX_PATH)) {
        g_wu3TapInjected.store(false);
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HMODULE fwk = GetModuleHandleW(L"Microsoft.Internal.FrameworkUdk.dll");
    if (!fwk) {
        g_wu3TapInjected.store(false);
        return E_FAIL;
    }
    auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(fwk, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        g_wu3TapInjected.store(false);
        return E_FAIL;
    }

    HRESULT hr = E_FAIL;
    for (int i = 0; i < 10000; i++) {
        WCHAR conn[64];
        wsprintfW(conn, L"WinUIVisualDiagConnection%d", i + 1);
        hr = ixde(conn, GetCurrentProcessId(), L"", path, kClsidWu3TAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) break;
    }
    if (FAILED(hr)) g_wu3TapInjected.store(false);
    return hr;
}

// ============================================================================
// SECTION 8: FILE EXPLORER ACRYLIC + GDI ALPHA TEXT + NATIVE MENUS/DIALOGS
// ============================================================================

struct ACCENT_POLICY {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;  // 0xAABBGGRR
    int AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
static constexpr DWORD kWcaAccentPolicy = 19;
static constexpr int kAccentDisabled = 0;
static constexpr int kAccentAcrylicBlurBehind = 4;

static SetWindowCompositionAttribute_t g_pSWCA = nullptr;

static void ApplyAccentAcrylic(HWND hwnd, bool enable, bool zeroFlags = false) {
    if (!g_pSWCA) return;
    ACCENT_POLICY policy = {};
    if (enable) {
        policy.AccentState = kAccentAcrylicBlurBehind;
        policy.AccentFlags = zeroFlags ? 0 : 2;
        policy.GradientColor = GetAcrylicGradientABGR();
    } else {
        policy.AccentState = kAccentDisabled;
    }
    WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                        sizeof(policy)};
    g_pSWCA(hwnd, &data);
}

static bool IsRealFileExplorerWindow(HWND hwnd) {
    if (!hwnd) return false;
    WCHAR cls[64] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return false;
    if (_wcsicmp(cls, L"CabinetWClass") != 0) return false;
    // Skip legacy Control Panel frames hosting WorkerW.
    return FindWindowExW(hwnd, nullptr, L"WorkerW", nullptr) == nullptr;
}

static bool IsFileExplorerPart(HWND hwnd) {
    return IsRealFileExplorerWindow(GetAncestor(hwnd, GA_ROOT));
}

// --- GDI / uxtheme hooks for crisp alpha text on translucent File Explorer ---
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
static DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
static DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original =
    nullptr;

static thread_local HWND g_feEntireWndForThread = nullptr;
static thread_local bool g_drawingTextWithGlow = false;
static thread_local bool g_paintingDirectUIBorder = false;

struct DCWnd {
    HWND hwnd;
    bool isFe;
};
static thread_local DCWnd g_paintingWnds[8];
static thread_local size_t g_paintingCount = 0;

struct DoubleBufferDC {
    HDC hdc;
    DCWnd wnd;
};
static thread_local DoubleBufferDC g_doubleBufferDCs[8];
static thread_local size_t g_doubleBufferCount = 0;

static constexpr struct {
    PCWSTR themeClass;
    int partId;
} kDarkBgParts[] = {
    {L"DarkMode::ItemsView", 0},
    {L"DarkMode::ExplorerNavPane", 0},
    {L"DarkMode::ExplorerStatusBar", 0},
    {L"DarkMode::ReadingPane", 1},
    {L"DarkMode::ProperTree", 2},
};
static thread_local COLORREF g_darkBgColors[ARRAYSIZE(kDarkBgParts)];
static thread_local size_t g_darkBgCount = 0;

static BYTE g_lightTextAlphaLut[256];
static BYTE g_darkTextAlphaLut[256];
static HBRUSH g_alphaBrush = nullptr;

static void InitGdiResources() {
    for (int i = 0; i < 256; i++) {
        float a = i / 255.0f;
        float gamma = 1.2f + 0.3f * a;
        g_lightTextAlphaLut[i] =
            static_cast<BYTE>(std::powf(a, 1.0f / gamma) * 255.0f + 0.5f);
        g_darkTextAlphaLut[i] = static_cast<BYTE>(i * 0xE4 / 255);
    }
    struct {
        BITMAPINFOHEADER header;
        DWORD bits[1];
    } dib = {{sizeof(BITMAPINFOHEADER), 1, 1, 1, 32, BI_RGB, 0, 0, 0, 0, 0},
             {0xFF000000}};
    g_alphaBrush = CreateDIBPatternBrushPt(&dib, DIB_RGB_COLORS);
}

static void LoadDarkBgColorsForThread() {
    size_t count = 0;
    for (const auto& [cls, partId] : kDarkBgParts) {
        HTHEME hTheme = OpenThemeData(nullptr, cls);
        if (!hTheme) continue;
        COLORREF col = 0;
        if (SUCCEEDED(GetThemeColor(hTheme, partId, 0, TMT_FILLCOLOR, &col))) {
            g_darkBgColors[count++] = col;
        }
        CloseThemeData(hTheme);
    }
    g_darkBgCount = count;
}

static const DCWnd* GetMemoryDCWnd(HDC hdc) {
    for (size_t i = 0; i < g_doubleBufferCount; i++) {
        if (g_doubleBufferDCs[i].hdc == hdc) return &g_doubleBufferDCs[i].wnd;
    }
    return g_paintingCount ? &g_paintingWnds[g_paintingCount - 1] : nullptr;
}

static void PopPaintingWnd(HWND hwnd) {
    for (size_t i = g_paintingCount; i > 0; i--) {
        if (g_paintingWnds[i - 1].hwnd == hwnd) {
            g_paintingCount = i - 1;
            return;
        }
    }
}

static HWND GetEntireWindowEffectDCWnd(HDC hdc) {
    if (!g_feEntireWndForThread || g_drawingTextWithGlow ||
        !g_settings.enableFileExplorer.load()) {
        return nullptr;
    }
    if (HWND hwnd = WindowFromDC(hdc)) {
        return IsFileExplorerPart(hwnd) ? hwnd : nullptr;
    }
    if (const DCWnd* dw = GetMemoryDCWnd(hdc)) {
        return dw->isFe ? dw->hwnd : nullptr;
    }
    return nullptr;
}

static bool IsOpaqueFill(HWND hwnd) {
    if (g_paintingDirectUIBorder) return true;
    WCHAR cls[16] = {};
    return GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
           _wcsicmp(cls, L"Edit") == 0;
}

static bool IsWindowBgColor(COLORREF color) {
    for (size_t i = 0; i < g_darkBgCount; i++) {
        if (g_darkBgColors[i] == color) return true;
    }
    return color == GetSysColor(COLOR_WINDOW);
}

static bool IsWindowBgBrush(HDC hdc, HBRUSH hbr) {
    if (hbr == reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1)) return true;
    COLORREF color = 0;
    if (hbr == GetStockObject(DC_BRUSH)) {
        color = GetDCBrushColor(hdc);
    } else {
        LOGBRUSH lb = {};
        if (GetObjectW(hbr, sizeof(lb), &lb) != sizeof(lb) ||
            lb.lbStyle != BS_SOLID) {
            return false;
        }
        color = lb.lbColor;
    }
    return IsWindowBgColor(color);
}

using PatBlt_t = decltype(&PatBlt);
static PatBlt_t PatBlt_Original = nullptr;
using FillRect_t = decltype(&FillRect);
static FillRect_t FillRect_Original = nullptr;
using BeginPaint_t = decltype(&BeginPaint);
static BeginPaint_t BeginPaint_Original = nullptr;
using EndPaint_t = decltype(&EndPaint);
static EndPaint_t EndPaint_Original = nullptr;
using CreateCompatibleDC_t = decltype(&CreateCompatibleDC);
static CreateCompatibleDC_t CreateCompatibleDC_Original = nullptr;
using DeleteDC_t = decltype(&DeleteDC);
static DeleteDC_t DeleteDC_Original = nullptr;
using ExtTextOutW_t = decltype(&ExtTextOutW);
static ExtTextOutW_t ExtTextOutW_Original = nullptr;
using DrawTextWithGlow_t = HRESULT(WINAPI*)(HDC,
                                            LPWSTR,
                                            UINT,
                                            RECT*,
                                            DWORD,
                                            COLORREF,
                                            COLORREF,
                                            UINT,
                                            UINT,
                                            BOOL,
                                            DTT_CALLBACK_PROC,
                                            LPARAM);
static DrawTextWithGlow_t DrawTextWithGlow_Original = nullptr;
using Element_PaintBorder_t = void(WINAPI*)(void*,
                                            HDC,
                                            void*,
                                            RECT*,
                                            const RECT&);
static Element_PaintBorder_t Element_PaintBorder_Original = nullptr;

static void MakeOpaqueAlpha(HDC hdc, int x, int y, int w, int h) {
    if (!g_alphaBrush || !PatBlt_Original) return;
    HGDIOBJ prev = SelectObject(hdc, g_alphaBrush);
    if (!prev) return;
    PatBlt_Original(hdc, x, y, w, h, 0x00FA0089);
    SelectObject(hdc, prev);
}

static void ApplyExplorerWindowAcrylic(HWND hwnd, bool enable) {
    if (!DwmExtendFrameIntoClientArea_Original ||
        !DwmSetWindowAttribute_Original) {
        return;
    }
    if (enable) {
        g_feEntireWndForThread = hwnd;
        LoadDarkBgColorsForThread();
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
        int backdrop = DWMSBT_AUTO;
        DwmSetWindowAttribute_Original(hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                                       &backdrop, sizeof(backdrop));
        // Without a full blur region, the extended frame draws opaque over accent blur.
        HRGN hRgn = CreateRectRgn(0, 0, -1, -1);
        DWM_BLURBEHIND bb = {DWM_BB_ENABLE | DWM_BB_BLURREGION, TRUE, hRgn,
                             FALSE};
        DwmEnableBlurBehindWindow(hwnd, &bb);
        if (hRgn) DeleteObject(hRgn);
        ApplyAccentAcrylic(hwnd, true, /*zeroFlags=*/true);
    } else {
        g_feEntireWndForThread = nullptr;
        DWM_BLURBEHIND bb = {DWM_BB_ENABLE, FALSE, nullptr, FALSE};
        DwmEnableBlurBehindWindow(hwnd, &bb);
        ApplyAccentAcrylic(hwnd, false, /*zeroFlags=*/true);
        int backdrop = DWMSBT_AUTO;
        DwmSetWindowAttribute_Original(hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                                       &backdrop, sizeof(backdrop));
        BOOL useHost = TRUE;
        DwmSetWindowAttribute_Original(hwnd, DWMWA_USE_HOSTBACKDROPBRUSH,
                                       &useHost, sizeof(useHost));
    }
}

static void TriggerWindowCompositionUpdate(HWND hwnd) {
    WINDOWPOS wp = {};
    wp.hwnd = hwnd;
    wp.flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
    SendMessageW(hwnd, WM_WINDOWPOSCHANGED, 0, reinterpret_cast<LPARAM>(&wp));
    SendMessageW(hwnd, WM_DWMCOMPOSITIONCHANGED, 0, 0);
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
static GetThemeClass_t g_pGetThemeClass = nullptr;
using DrawThemeBackground_t = decltype(&DrawThemeBackground);
static DrawThemeBackground_t DrawThemeBackground_Original = nullptr;
using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
static DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original = nullptr;

static bool PaintTransparentThemePart(HTHEME hTheme,
                                      HDC hdc,
                                      int iPartId,
                                      int iStateId,
                                      LPCRECT pRect,
                                      LPCRECT pClipRect) {
    if (!g_pGetThemeClass || !pRect || !GetEntireWindowEffectDCWnd(hdc)) {
        return false;
    }
    WCHAR cls[64] = {};
    if (FAILED(g_pGetThemeClass(hTheme, cls, ARRAYSIZE(cls)))) return false;

    bool clearBlack = false;
    if (_wcsicmp(cls, L"PreviewPane") == 0) {
        clearBlack = (iPartId == 3 || iPartId == 4);
    } else if (_wcsicmp(cls, L"ScrollBar") == 0) {
        clearBlack = (iPartId == SBP_LOWERTRACKHORZ ||
                      iPartId == SBP_UPPERTRACKHORZ ||
                      iPartId == SBP_LOWERTRACKVERT ||
                      iPartId == SBP_UPPERTRACKVERT);
    } else if (_wcsicmp(cls, L"Header") == 0) {
        clearBlack = (iPartId == 0 ||
                      (iPartId == HP_HEADERITEM && iStateId % 3 == 1));
    }
    if (!clearBlack) return false;

    int savedDC = 0;
    if (pClipRect) {
        savedDC = SaveDC(hdc);
        IntersectClipRect(hdc, pClipRect->left, pClipRect->top,
                          pClipRect->right, pClipRect->bottom);
    }
    auto fillFn = FillRect_Original ? FillRect_Original : &FillRect;
    fillFn(hdc, pRect, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    if (savedDC) RestoreDC(hdc, savedDC);
    return true;
}

static HRESULT WINAPI DrawThemeBackground_Hook(HTHEME hTheme,
                                               HDC hdc,
                                               int iPartId,
                                               int iStateId,
                                               LPCRECT pRect,
                                               LPCRECT pClipRect) {
    if (PaintTransparentThemePart(hTheme, hdc, iPartId, iStateId, pRect,
                                  pClipRect)) {
        return S_OK;
    }
    return DrawThemeBackground_Original(hTheme, hdc, iPartId, iStateId, pRect,
                                        pClipRect);
}

static HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME hTheme,
                                                 HDC hdc,
                                                 int iPartId,
                                                 int iStateId,
                                                 LPCRECT pRect,
                                                 const DTBGOPTS* pOptions) {
    LPCRECT pClipRect = (pOptions && (pOptions->dwFlags & DTBG_CLIPRECT))
                            ? &pOptions->rcClip
                            : nullptr;
    if (PaintTransparentThemePart(hTheme, hdc, iPartId, iStateId, pRect,
                                  pClipRect)) {
        return S_OK;
    }
    return DrawThemeBackgroundEx_Original(hTheme, hdc, iPartId, iStateId, pRect,
                                          pOptions);
}

static HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                                 DWORD attr,
                                                 LPCVOID pv,
                                                 DWORD cb) {
    if (g_settings.enableFileExplorer.load() &&
        (attr == DWMWA_SYSTEMBACKDROP_TYPE ||
         attr == DWMWA_USE_HOSTBACKDROPBRUSH) &&
        IsRealFileExplorerWindow(hwnd)) {
        int backdrop = DWMSBT_AUTO;
        return DwmSetWindowAttribute_Original(hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                                              &backdrop, sizeof(backdrop));
    }
    return DwmSetWindowAttribute_Original(hwnd, attr, pv, cb);
}

static HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hwnd,
                                                        const MARGINS* mar) {
    if (g_settings.enableFileExplorer.load() && IsRealFileExplorerWindow(hwnd)) {
        MARGINS full = {-1, -1, -1, -1};
        return DwmExtendFrameIntoClientArea_Original(hwnd, &full);
    }
    return DwmExtendFrameIntoClientArea_Original(hwnd, mar);
}

static HDC WINAPI BeginPaint_Hook(HWND hwnd, LPPAINTSTRUCT ps) {
    bool pushed = false;
    if (g_feEntireWndForThread && g_paintingCount < ARRAYSIZE(g_paintingWnds)) {
        g_paintingWnds[g_paintingCount++] = {hwnd, IsFileExplorerPart(hwnd)};
        pushed = true;
    }
    HDC hdc = BeginPaint_Original(hwnd, ps);
    if (!hdc && pushed) PopPaintingWnd(hwnd);
    return hdc;
}

static BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    PopPaintingWnd(hwnd);
    return EndPaint_Original(hwnd, ps);
}

static HDC WINAPI CreateCompatibleDC_Hook(HDC hdc) {
    HDC memDC = CreateCompatibleDC_Original(hdc);
    if (!memDC || !hdc || !g_feEntireWndForThread ||
        g_doubleBufferCount >= ARRAYSIZE(g_doubleBufferDCs)) {
        return memDC;
    }
    HWND hwnd = WindowFromDC(hdc);
    if (!hwnd || !IsHookCallerFromModule(__builtin_return_address(0),
                                         L"comctl32.dll")) {
        return memDC;
    }
    g_doubleBufferDCs[g_doubleBufferCount++] = {
        memDC, {hwnd, IsFileExplorerPart(hwnd)}};
    return memDC;
}

static BOOL WINAPI DeleteDC_Hook(HDC hdc) {
    for (size_t i = 0; i < g_doubleBufferCount; i++) {
        if (g_doubleBufferDCs[i].hdc == hdc) {
            g_doubleBufferDCs[i] = g_doubleBufferDCs[--g_doubleBufferCount];
            break;
        }
    }
    return DeleteDC_Original(hdc);
}

static int WINAPI FillRect_Hook(HDC hdc, const RECT* lprc, HBRUSH hbr) {
    HWND hwnd = GetEntireWindowEffectDCWnd(hdc);
    if (hwnd && lprc) {
        if (IsOpaqueFill(hwnd)) {
            int res = FillRect_Original(hdc, lprc, hbr);
            if (res) {
                MakeOpaqueAlpha(hdc, lprc->left, lprc->top,
                                lprc->right - lprc->left,
                                lprc->bottom - lprc->top);
            }
            return res;
        }
        if (IsWindowBgBrush(hdc, hbr)) {
            hbr = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        }
    }
    return FillRect_Original(hdc, lprc, hbr);
}

static BOOL WINAPI PatBlt_Hook(HDC hdc, int x, int y, int w, int h, DWORD rop) {
    HWND hwnd = (rop == PATCOPY) ? GetEntireWindowEffectDCWnd(hdc) : nullptr;
    if (!hwnd) return PatBlt_Original(hdc, x, y, w, h, rop);
    if (IsOpaqueFill(hwnd)) {
        BOOL res = PatBlt_Original(hdc, x, y, w, h, rop);
        if (res) MakeOpaqueAlpha(hdc, x, y, w, h);
        return res;
    }
    if (IsWindowBgBrush(hdc,
                        static_cast<HBRUSH>(GetCurrentObject(hdc, OBJ_BRUSH)))) {
        HGDIOBJ prev = SelectObject(hdc, GetStockObject(BLACK_BRUSH));
        BOOL res = PatBlt_Original(hdc, x, y, w, h, rop);
        SelectObject(hdc, prev);
        return res;
    }
    return PatBlt_Original(hdc, x, y, w, h, rop);
}

static bool CalcExtTextOutRect(HDC hdc,
                               int x,
                               int y,
                               UINT options,
                               const RECT* lprect,
                               LPCWSTR str,
                               UINT c,
                               const INT* lpDx,
                               RECT* out) {
    SIZE sz = {};
    BOOL ok = (options & ETO_GLYPH_INDEX)
                  ? GetTextExtentPointI(hdc, (WORD*)str, c, &sz)
                  : GetTextExtentPoint32W(hdc, str, c, &sz);
    if (!ok) return false;
    if (lpDx) {
        int dx = 0, dy = 0;
        UINT stride = (options & ETO_PDY) ? 2 : 1;
        for (UINT i = 0; i < c; i++) {
            dx += lpDx[i * stride];
            if (options & ETO_PDY) dy += lpDx[i * stride + 1];
        }
        sz.cx = std::max(sz.cx, static_cast<LONG>(dx));
        sz.cy += std::abs(dy);
    }
    UINT align = GetTextAlign(hdc);
    switch (align & (TA_BOTTOM | TA_BASELINE)) {
        case TA_BASELINE: {
            TEXTMETRICW tm = {};
            if (GetTextMetricsW(hdc, &tm)) y -= tm.tmAscent;
            break;
        }
        case TA_BOTTOM:
            y -= sz.cy;
            break;
    }
    switch (align & (TA_RIGHT | TA_CENTER)) {
        case TA_CENTER:
            x -= sz.cx / 2;
            break;
        case TA_RIGHT:
            x -= sz.cx;
            break;
    }
    SetRect(out, x, y, x + sz.cx, y + sz.cy);
    if (lprect) {
        if (options & ETO_CLIPPED) IntersectRect(out, out, lprect);
        if (options & ETO_OPAQUE) UnionRect(out, out, lprect);
    }
    return !IsRectEmpty(out);
}

static BOOL WINAPI ExtTextOutW_Hook(HDC hdc,
                                    int x,
                                    int y,
                                    UINT options,
                                    const RECT* lprect,
                                    LPCWSTR str,
                                    UINT c,
                                    const INT* lpDx) {
    HWND hwnd = GetEntireWindowEffectDCWnd(hdc);
    if (!hwnd || !str || !c || !options ||
        (GetTextAlign(hdc) & TA_UPDATECP)) {
        return ExtTextOutW_Original(hdc, x, y, options, lprect, str, c, lpDx);
    }
    if ((options & (ETO_OPAQUE | ETO_CLIPPED)) &&
        (!lprect || IsRectEmpty(lprect))) {
        return ExtTextOutW_Original(hdc, x, y, options, lprect, str, c, lpDx);
    }
    bool windowBk = (options & ETO_OPAQUE) &&
                    IsWindowBgColor(GetBkColor(hdc)) && !IsOpaqueFill(hwnd);
    COLORREF prevBk = windowBk ? SetBkColor(hdc, RGB(0, 0, 0)) : 0;

    RECT textRect = {};
    BOOL result = FALSE;
    if (!CalcExtTextOutRect(hdc, x, y, options, lprect, str, c, lpDx,
                            &textRect)) {
        result = ExtTextOutW_Original(hdc, x, y, options, lprect, str, c, lpDx);
    } else {
        if (options & ETO_OPAQUE) {
            COLORREF bk = GetBkColor(hdc);
            if (bk == GetSysColor(COLOR_HIGHLIGHT)) {
                BP_PAINTPARAMS p = {sizeof(p), 0, nullptr, nullptr};
                HDC m = nullptr;
                if (HPAINTBUFFER hb =
                        BeginBufferedPaint(hdc, lprect, BPBF_TOPDOWNDIB, &p, &m)) {
                    FillRect_Original(m, lprect, GetSysColorBrush(COLOR_HIGHLIGHT));
                    BufferedPaintMakeOpaque(hb, lprect);
                    EndBufferedPaint(hb, TRUE);
                }
            } else {
                HBRUSH br = CreateSolidBrush(bk);
                FillRect(hdc, lprect, br);
                DeleteObject(br);
            }
        }
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        BP_PAINTPARAMS params = {sizeof(params), 0, nullptr, nullptr};
        params.dwFlags = BPPF_ERASE | BPPF_NOCLIP;
        params.pBlendFunction = &blend;
        HDC memDC = nullptr;
        HPAINTBUFFER hpb =
            BeginBufferedPaint(hdc, &textRect, BPBF_TOPDOWNDIB, &params, &memDC);
        if (!hpb) {
            result =
                ExtTextOutW_Original(hdc, x, y, options, lprect, str, c, lpDx);
        } else {
            HGDIOBJ prevFont = SelectObject(memDC, GetCurrentObject(hdc, OBJ_FONT));
            SetTextAlign(memDC, GetTextAlign(hdc));
            SetLayout(memDC, GetLayout(hdc));
            SetBkMode(memDC, TRANSPARENT);
            SetTextColor(memDC, RGB(255, 255, 255));
            result = ExtTextOutW_Original(memDC, x, y, options & ~ETO_OPAQUE,
                                          lprect, str, c, lpDx);
            SelectObject(memDC, prevFont);

            RGBQUAD* pixels = nullptr;
            int rowWidth = 0;
            if (SUCCEEDED(GetBufferedPaintBits(hpb, &pixels, &rowWidth))) {
                COLORREF tc = GetTextColor(hdc);
                BYTE tr = GetRValue(tc), tg = GetGValue(tc), tb = GetBValue(tc);
                bool darkText = tr * 299 + tg * 587 + tb * 114 < 128000;
                const BYTE* lut =
                    darkText ? g_darkTextAlphaLut : g_lightTextAlphaLut;
                int w = textRect.right - textRect.left;
                int h = textRect.bottom - textRect.top;
                for (int row = 0; row < h; row++) {
                    RGBQUAD* rp = pixels + row * rowWidth;
                    for (int col = 0; col < w; col++) {
                        RGBQUAD& px = rp[col];
                        if (!(px.rgbBlue | px.rgbGreen | px.rgbRed)) continue;
                        BYTE luma =
                            (px.rgbBlue + (px.rgbGreen << 1) + px.rgbRed) >> 2;
                        BYTE alpha = lut[luma];
                        px.rgbBlue = static_cast<BYTE>((tb * alpha) >> 8);
                        px.rgbGreen = static_cast<BYTE>((tg * alpha) >> 8);
                        px.rgbRed = static_cast<BYTE>((tr * alpha) >> 8);
                        px.rgbReserved = alpha;
                    }
                }
                EndBufferedPaint(hpb, TRUE);
            } else {
                EndBufferedPaint(hpb, FALSE);
                result = ExtTextOutW_Original(hdc, x, y, options, lprect, str, c,
                                              lpDx);
            }
        }
    }

    if (windowBk) SetBkColor(hdc, prevBk);
    return result;
}

static HRESULT WINAPI DrawTextWithGlow_Hook(HDC hdcMem,
                                            LPWSTR pszText,
                                            UINT cch,
                                            RECT* pRect,
                                            DWORD dwFlags,
                                            COLORREF crText,
                                            COLORREF crGlow,
                                            UINT nGlowRadius,
                                            UINT nGlowIntensity,
                                            BOOL fPreMultiply,
                                            DTT_CALLBACK_PROC pfnCb,
                                            LPARAM lParam) {
    if (nGlowRadius > 0 || !GetEntireWindowEffectDCWnd(hdcMem)) {
        bool prev = g_drawingTextWithGlow;
        g_drawingTextWithGlow = true;
        HRESULT hr = DrawTextWithGlow_Original(
            hdcMem, pszText, cch, pRect, dwFlags, crText, crGlow, nGlowRadius,
            nGlowIntensity, fPreMultiply, pfnCb, lParam);
        g_drawingTextWithGlow = prev;
        return hr;
    }
    if ((pRect->right == pRect->left || pRect->bottom == pRect->top) &&
        !(dwFlags & DT_CALCRECT)) {
        return S_OK;
    }
    COLORREF prevTc = SetTextColor(hdcMem, crText);
    COLORREF prevBk = SetBkColor(hdcMem, RGB(0, 0, 0));
    HRESULT hr =
        pfnCb ? pfnCb(hdcMem, pszText, cch, pRect, dwFlags, lParam)
              : (DrawTextW(hdcMem, pszText, cch, pRect,
                           dwFlags & ~DT_MODIFYSTRING)
                     ? S_OK
                     : E_FAIL);
    SetTextColor(hdcMem, prevTc);
    SetBkColor(hdcMem, prevBk);
    return hr;
}

static void WINAPI Element_PaintBorder_Hook(void* pThis,
                                            HDC hdc,
                                            void* pvBorder,
                                            RECT* prcBounds,
                                            const RECT& rcThickness) {
    bool prev = g_paintingDirectUIBorder;
    g_paintingDirectUIBorder = true;
    Element_PaintBorder_Original(pThis, hdc, pvBorder, prcBounds, rcThickness);
    g_paintingDirectUIBorder = prev;
}

// --- Native Menu / Dialog Glass + Under-Damped Spring Border Worker ---

struct TrackedWindow {
    HWND hwnd = nullptr;
    bool setDark = false;
    BOOL origDark = FALSE;
    bool setCorner = false;
    DWORD origCorner = DWMWCP_DEFAULT;
    bool setBackdrop = false;
    DWORD origBackdrop = DWMSBT_AUTO;
    bool setBorder = false;
    DWORD origBorder = DWMWA_COLOR_DEFAULT;
    bool setAcrylic = false;
    bool setFeAcrylic = false;
};

struct ActiveAnim {
    HWND hwnd = nullptr;
    ULONGLONG startTick = 0;
    DWORD durationMs = 520;
    bool active = false;
};

static constexpr int kMaxAnims = 24;
static constexpr int kMaxTracked = 128;

static TrackedWindow g_tracked[kMaxTracked] = {};
static int g_trackedCount = 0;
static ActiveAnim g_anims[kMaxAnims] = {};

static HANDLE g_stopEvent = nullptr;
static HANDLE g_wakeEvent = nullptr;
static HANDLE g_workerThread = nullptr;

static COLORREF LerpColorRef(COLORREF a, COLORREF b, double t) {
    t = std::clamp(t, 0.0, 1.0);
    int r = static_cast<int>(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5);
    int g = static_cast<int>(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5);
    int bl = static_cast<int>(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5);
    return RGB(ClampInt(r, 0, 255), ClampInt(g, 0, 255), ClampInt(bl, 0, 255));
}

static double EvalSpring(double tSec, double stiffness, double damping) {
    if (tSec <= 0.0) return 0.0;
    double w0 = std::sqrt(stiffness);
    double zeta = damping / (2.0 * w0);
    if (zeta < 0.999) {
        double wd = w0 * std::sqrt(1.0 - zeta * zeta);
        double env = std::exp(-zeta * w0 * tSec);
        return 1.0 -
               env * (std::cos(wd * tSec) +
                      ((zeta * w0) / wd) * std::sin(wd * tSec));
    }
    double env = std::exp(-w0 * tSec);
    return 1.0 - env * (1.0 + w0 * tSec);
}

static TrackedWindow* FindOrTrackWindow(HWND hwnd) {
    for (int i = 0; i < g_trackedCount; i++) {
        if (g_tracked[i].hwnd == hwnd) return &g_tracked[i];
    }
    if (g_trackedCount >= kMaxTracked) {
        int w = 0;
        for (int i = 0; i < g_trackedCount; i++) {
            if (IsWindow(g_tracked[i].hwnd)) g_tracked[w++] = g_tracked[i];
        }
        g_trackedCount = w;
    }
    if (g_trackedCount < kMaxTracked) {
        g_tracked[g_trackedCount] = {};
        g_tracked[g_trackedCount].hwnd = hwnd;
        return &g_tracked[g_trackedCount++];
    }
    return nullptr;
}

static void SetDwmAttrTracked(TrackedWindow* tw, DWORD attr, DWORD value) {
    if (!tw) return;
    if (attr == DWMWA_USE_IMMERSIVE_DARK_MODE && !tw->setDark) {
        BOOL prev = FALSE;
        if (SUCCEEDED(DwmGetWindowAttribute(tw->hwnd, attr, &prev, sizeof(prev)))) {
            tw->origDark = prev;
        } else {
            tw->origDark = IsSystemAppsDarkMode() ? TRUE : FALSE;
        }
        tw->setDark = true;
    } else if (attr == DWMWA_WINDOW_CORNER_PREFERENCE && !tw->setCorner) {
        DWORD prev = DWMWCP_DEFAULT;
        if (SUCCEEDED(DwmGetWindowAttribute(tw->hwnd, attr, &prev, sizeof(prev)))) {
            tw->origCorner = prev;
        }
        tw->setCorner = true;
    } else if (attr == DWMWA_SYSTEMBACKDROP_TYPE && !tw->setBackdrop) {
        DWORD prev = DWMSBT_AUTO;
        if (SUCCEEDED(DwmGetWindowAttribute(tw->hwnd, attr, &prev, sizeof(prev)))) {
            tw->origBackdrop = prev;
        }
        tw->setBackdrop = true;
    } else if (attr == DWMWA_BORDER_COLOR && !tw->setBorder) {
        DWORD prev = DWMWA_COLOR_DEFAULT;
        if (SUCCEEDED(DwmGetWindowAttribute(tw->hwnd, attr, &prev, sizeof(prev)))) {
            tw->origBorder = prev;
        }
        tw->setBorder = true;
    }
    auto fn = DwmSetWindowAttribute_Original ? DwmSetWindowAttribute_Original
                                             : &DwmSetWindowAttribute;
    fn(tw->hwnd, attr, &value, sizeof(value));
}

static void SchedulePulse(HWND hwnd) {
    if (!g_settings.enableSpecularPulse.load()) return;
    int slot = -1;
    for (int i = 0; i < kMaxAnims; i++) {
        if (g_anims[i].active && g_anims[i].hwnd == hwnd) {
            slot = i;
            break;
        }
        if (!g_anims[i].active && slot < 0) slot = i;
    }
    if (slot >= 0) {
        g_anims[slot] = {hwnd, GetTickCount64(),
                         static_cast<DWORD>(g_settings.animationDurationMs.load()),
                         true};
    }
    if (g_wakeEvent) SetEvent(g_wakeEvent);
}

static void RestoreAllTrackedWindows() {
    auto fn = DwmSetWindowAttribute_Original ? DwmSetWindowAttribute_Original
                                             : &DwmSetWindowAttribute;
    for (int i = 0; i < g_trackedCount; i++) {
        TrackedWindow& tw = g_tracked[i];
        if (!IsWindow(tw.hwnd)) continue;
        if (tw.setFeAcrylic) {
            RunFromWindowThread(
                tw.hwnd,
                [](PVOID p) {
                    HWND h = reinterpret_cast<HWND>(p);
                    ApplyExplorerWindowAcrylic(h, false);
                    TriggerWindowCompositionUpdate(h);
                },
                tw.hwnd);
        }
        if (tw.setAcrylic) ApplyAccentAcrylic(tw.hwnd, false);
        if (tw.setBorder) fn(tw.hwnd, DWMWA_BORDER_COLOR, &tw.origBorder, sizeof(DWORD));
        if (tw.setBackdrop) {
            fn(tw.hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &tw.origBackdrop, sizeof(DWORD));
        }
        if (tw.setCorner) {
            fn(tw.hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &tw.origCorner, sizeof(DWORD));
        }
        if (tw.setDark) {
            fn(tw.hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &tw.origDark, sizeof(BOOL));
        }
    }
    g_trackedCount = 0;
    for (int i = 0; i < kMaxAnims; i++) g_anims[i].active = false;
}

static void TryAttachExplorerUwpTap(HWND hwnd);

static void ProcessTopLevelWindow(HWND hwnd, bool pulse) {
    if (!hwnd || !IsWindow(hwnd) || g_unloading.load()) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != g_selfPid) return;
    // Skip child windows (e.g., embedded #32770 property sheet pages).
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) return;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return;

    WCHAR cls[128] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return;

    RECT rc = {};
    if (!GetWindowRect(hwnd, &rc)) return;
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w < 30 || h < 20) return;

    bool sysDark = IsSystemAppsDarkMode();
    COLORREF rim = g_settings.settledRimColorRef.load();

    // Ensure ShellHost / ShellExperienceHost UWP TAP attaches cleanly without
    // modifying the CoreWindow/ControlCenterWindow DWM backdrop (avoids boxes
    // in the gap between floating cards).
    if (g_process == HostProcess::ShellHost &&
        g_settings.enableNotificationCenter.load() &&
        !g_uwpTapInjected.load() &&
        _wcsicmp(cls, L"ControlCenterWindow") == 0) {
        RunFromWindowThreadViaPostMessage(
            hwnd,
            [](PVOID) {
                if (g_unloading.load() || g_uwpTapInjected.load()) return;
                g_uwpActive.store(true);
                InjectUwpTapOnce();
            },
            nullptr);
        return;
    }
    if (g_process == HostProcess::ShellExperience &&
        g_settings.enableNotificationCenter.load() &&
        !g_uwpTapInjected.load() &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        g_uwpActive.store(true);
        InjectUwpTapOnce();
        return;
    }

    // Safety net: attach Explorer UWP TAP if DesktopWindowContentBridge or
    // XAML host windows appeared after Wh_ModAfterInit.
    if (g_process == HostProcess::Explorer && g_settings.enableTaskbar.load() &&
        !g_uwpTapInjected.load()) {
        if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
            if (HWND bridge = FindWindowExW(
                    hwnd, nullptr,
                    L"Windows.UI.Composition.DesktopWindowContentBridge",
                    nullptr)) {
                TryAttachExplorerUwpTap(bridge);
            }
        } else if (_wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
                   _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
                   _wcsicmp(cls, L"Shell_InputSwitchTopLevelWindow") == 0) {
            TryAttachExplorerUwpTap(hwnd);
        }
    }

    // 1. Modern desktop context menus & submenus (PopupWindowSiteBridge)
    if (g_process == HostProcess::Explorer &&
        g_settings.enableMenusAndDialogs.load() &&
        _wcsicmp(cls, L"Microsoft.UI.Content.PopupWindowSiteBridge") == 0) {
        if (auto* tw = FindOrTrackWindow(hwnd)) {
            SetDwmAttrTracked(tw, DWMWA_WINDOW_CORNER_PREFERENCE, DWMWCP_ROUND);
            SetDwmAttrTracked(tw, DWMWA_BORDER_COLOR, DWMWA_COLOR_NONE);
            ApplyAccentAcrylic(hwnd, true);
            tw->setAcrylic = true;
        }
        return;
    }

    // 2. Classic Win32 context menus & sub-submenus (#32768)
    if (g_settings.enableMenusAndDialogs.load() &&
        _wcsicmp(cls, L"#32768") == 0) {
        if (auto* tw = FindOrTrackWindow(hwnd)) {
            if (sysDark) SetDwmAttrTracked(tw, DWMWA_USE_IMMERSIVE_DARK_MODE, 1);
            SetDwmAttrTracked(tw, DWMWA_WINDOW_CORNER_PREFERENCE, DWMWCP_ROUND);
            SetDwmAttrTracked(tw, DWMWA_BORDER_COLOR, rim);
            ApplyAccentAcrylic(hwnd, true);
            tw->setAcrylic = true;
            if (pulse) SchedulePulse(hwnd);
        }
        return;
    }

    // 3. Top-level system dialogs (#32770: Run, Properties, confirmations)
    if ((g_process == HostProcess::Explorer ||
         g_process == HostProcess::Rundll32) &&
        g_settings.enableMenusAndDialogs.load() &&
        _wcsicmp(cls, L"#32770") == 0 && w >= 120 && h >= 60) {
        if (auto* tw = FindOrTrackWindow(hwnd)) {
            if (sysDark) SetDwmAttrTracked(tw, DWMWA_USE_IMMERSIVE_DARK_MODE, 1);
            SetDwmAttrTracked(tw, DWMWA_WINDOW_CORNER_PREFERENCE, DWMWCP_ROUND);
            SetDwmAttrTracked(tw, DWMWA_SYSTEMBACKDROP_TYPE,
                              DWMSBT_TRANSIENTWINDOW);
            SetDwmAttrTracked(tw, DWMWA_BORDER_COLOR, rim);
            if (pulse) SchedulePulse(hwnd);
        }
        return;
    }

    // 4. File Explorer (CabinetWClass, excluding legacy Control Panel)
    if (g_process == HostProcess::Explorer &&
        g_settings.enableFileExplorer.load() && w >= 160 && h >= 80 &&
        IsRealFileExplorerWindow(hwnd)) {
        if (auto* tw = FindOrTrackWindow(hwnd)) {
            if (sysDark) SetDwmAttrTracked(tw, DWMWA_USE_IMMERSIVE_DARK_MODE, 1);
            SetDwmAttrTracked(tw, DWMWA_WINDOW_CORNER_PREFERENCE, DWMWCP_ROUND);
            SetDwmAttrTracked(tw, DWMWA_BORDER_COLOR, rim);
            if (!tw->setFeAcrylic) {
                RunFromWindowThread(
                    hwnd,
                    [](PVOID p) {
                        HWND h = reinterpret_cast<HWND>(p);
                        ApplyExplorerWindowAcrylic(h, true);
                        TriggerWindowCompositionUpdate(h);
                    },
                    hwnd);
                tw->setFeAcrylic = true;
            }
            if (!g_wu3TapInjected.load()) {
                g_wu3Active.store(true);
                InjectWu3TapOnce();
            }
            if (pulse) SchedulePulse(hwnd);
        }
    }
}

static void CALLBACK WinEventProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG,
                                  DWORD,
                                  DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd) return;
    if (event == EVENT_OBJECT_SHOW || event == EVENT_SYSTEM_FOREGROUND) {
        ProcessTopLevelWindow(hwnd, true);
    }
}

static BOOL CALLBACK EnumTopLevelProc(HWND hwnd, LPARAM lParam) {
    bool pulse = lParam != 0;
    ProcessTopLevelWindow(hwnd, pulse);
    return TRUE;
}

static std::atomic<bool> g_reapplyRequested{false};

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    HWINEVENTHOOK hShow =
        SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, g_selfPid, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hFg =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, g_selfPid, 0,
                        WINEVENT_OUTOFCONTEXT);

    EnumWindows(EnumTopLevelProc, 0);

    HANDLE waits[2] = {g_stopEvent, g_wakeEvent};
    auto setBorderFn = DwmSetWindowAttribute_Original
                           ? DwmSetWindowAttribute_Original
                           : &DwmSetWindowAttribute;

    for (;;) {
        bool hasActive = false;
        for (int i = 0; i < kMaxAnims; i++) {
            if (g_anims[i].active) {
                hasActive = true;
                break;
            }
        }

        DWORD timeout = hasActive ? 16 : INFINITE;
        DWORD wr =
            MsgWaitForMultipleObjects(2, waits, FALSE, timeout, QS_ALLINPUT);
        if (wr == WAIT_OBJECT_0) break;

        if (wr == WAIT_OBJECT_0 + 2) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }

        if (g_reapplyRequested.exchange(false)) {
            RestoreAllTrackedWindows();
            if (!g_unloading.load()) EnumWindows(EnumTopLevelProc, 0);
        }

        ULONGLONG now = GetTickCount64();
        double stiffness = static_cast<double>(g_settings.springStiffness.load());
        double damping = static_cast<double>(g_settings.springDamping.load());
        COLORREF causticCol = g_settings.causticColorRef.load();
        COLORREF settledCol = g_settings.settledRimColorRef.load();
        COLORREF pureWhite = RGB(0xFF, 0xFF, 0xFF);

        for (int i = 0; i < kMaxAnims; i++) {
            if (!g_anims[i].active) continue;
            HWND hwnd = g_anims[i].hwnd;
            if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
                g_anims[i].active = false;
                continue;
            }
            double elapsedMs = static_cast<double>(now - g_anims[i].startTick);
            double durMs = static_cast<double>(
                g_anims[i].durationMs > 0 ? g_anims[i].durationMs : 520);
            if (elapsedMs >= durMs) {
                setBorderFn(hwnd, DWMWA_BORDER_COLOR, &settledCol,
                            sizeof(settledCol));
                g_anims[i].active = false;
                continue;
            }
            double tSec = (elapsedMs / durMs) * 0.72;
            double s = EvalSpring(tSec, stiffness, damping);
            double crest = std::clamp(std::fabs(s - 1.0) * 1.65, 0.0, 1.0);
            double settleT = elapsedMs / durMs;
            COLORREF base = LerpColorRef(causticCol, settledCol, settleT);
            COLORREF col =
                LerpColorRef(base, pureWhite, crest * (1.0 - settleT * 0.45));
            setBorderFn(hwnd, DWMWA_BORDER_COLOR, &col, sizeof(col));
        }
    }

    if (hShow) UnhookWinEvent(hShow);
    if (hFg) UnhookWinEvent(hFg);
    RestoreAllTrackedWindows();
    return 0;
}

// ============================================================================
// SECTION 9: WINDOW CREATION / REGISTRY HOOKS & WINDHAWK LIFECYCLE
// ============================================================================

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
static RegOpenKeyExW_t RegOpenKeyExW_Original = nullptr;
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
static RegQueryValueExW_t RegQueryValueExW_Original = nullptr;

static LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                         LPCWSTR lpSubKey,
                                         DWORD ulOptions,
                                         REGSAM samDesired,
                                         PHKEY phkResult) {
    LSTATUS res =
        RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions, samDesired, phkResult);
    if (res == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled.load() ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return res;
    }
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

static LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                            LPCWSTR lpValueName,
                                            LPDWORD lpReserved,
                                            LPDWORD lpType,
                                            LPBYTE lpData,
                                            LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled.load() || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
    }
    if (lpType) *lpType = REG_DWORD;
    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) *lpcbData = sizeof(DWORD);
        return ERROR_MORE_DATA;
    }
    if (lpData) *reinterpret_cast<DWORD*>(lpData) = 1;
    if (lpcbData) *lpcbData = sizeof(DWORD);
    return ERROR_SUCCESS;
}

static void TryAttachExplorerUwpTap(HWND hwnd) {
    if (g_unloading.load() || g_uwpTapInjected.load()) return;
    g_uwpActive.store(true);
    HRESULT hr = InjectUwpTapOnce();
    if (FAILED(hr) && hwnd && !g_uwpTapInjected.load()) {
        RunFromWindowThreadViaPostMessage(
            hwnd,
            [](PVOID) {
                if (g_unloading.load() || g_uwpTapInjected.load()) return;
                g_uwpActive.store(true);
                InjectUwpTapOnce();
            },
            nullptr);
    }
}

static void OnShellWindowCreated(HWND hwnd, HWND parent) {
    if (!hwnd || g_unloading.load()) return;
    WCHAR cls[96] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return;

    if (g_process == HostProcess::Explorer) {
        if (g_settings.enableTaskbar.load()) {
            if (parent &&
                _wcsicmp(cls,
                         L"Windows.UI.Composition.DesktopWindowContentBridge") ==
                    0) {
                WCHAR pcls[96] = {};
                if (GetClassNameW(parent, pcls, ARRAYSIZE(pcls)) &&
                    (_wcsicmp(pcls, L"Shell_TrayWnd") == 0 ||
                     _wcsicmp(pcls, L"Shell_SecondaryTrayWnd") == 0 ||
                     _wcsicmp(pcls, L"TopLevelWindowForOverflowXamlIsland") ==
                         0)) {
                    TryAttachExplorerUwpTap(hwnd);
                }
            } else if (_wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
                       _wcsicmp(cls, L"Shell_InputSwitchTopLevelWindow") == 0 ||
                       _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") ==
                           0) {
                TryAttachExplorerUwpTap(hwnd);
            }
        }
        if (_wcsicmp(cls, L"XamlExplorerHostIslandWindow_WASDK") == 0 &&
            g_settings.enableFileExplorer.load() && !g_wu3TapInjected.load()) {
            g_wu3Active.store(true);
            InjectWu3TapOnce();
        }
    } else if ((g_process == HostProcess::StartMenu ||
                g_process == HostProcess::Search) &&
               _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 &&
               IsProcessEnabledForUwp() && !g_uwpTapInjected.load()) {
        g_uwpActive.store(true);
        InjectUwpTapOnce();
    } else if (g_process == HostProcess::ShellExperience &&
               _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 &&
               IsProcessEnabledForUwp() && !g_uwpTapInjected.load()) {
        RunFromWindowThreadViaPostMessage(
            hwnd,
            [](PVOID) {
                if (g_unloading.load() || g_uwpTapInjected.load()) return;
                g_uwpActive.store(true);
                InjectUwpTapOnce();
            },
            nullptr);
    } else if (g_process == HostProcess::ShellHost &&
               _wcsicmp(cls, L"ControlCenterWindow") == 0 &&
               IsProcessEnabledForUwp() && !g_uwpTapInjected.load()) {
        RunFromWindowThreadViaPostMessage(
            hwnd,
            [](PVOID) {
                if (g_unloading.load() || g_uwpTapInjected.load()) return;
                g_uwpActive.store(true);
                InjectUwpTapOnce();
            },
            nullptr);
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD,
                                           LPCWSTR,
                                           LPCWSTR,
                                           DWORD,
                                           int,
                                           int,
                                           int,
                                           int,
                                           HWND,
                                           HMENU,
                                           HINSTANCE,
                                           PVOID,
                                           DWORD);
static CreateWindowInBand_t CreateWindowInBand_Original = nullptr;
using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD,
                                             LPCWSTR,
                                             LPCWSTR,
                                             DWORD,
                                             int,
                                             int,
                                             int,
                                             int,
                                             HWND,
                                             HMENU,
                                             HINSTANCE,
                                             PVOID,
                                             DWORD,
                                             DWORD);
static CreateWindowInBandEx_t CreateWindowInBandEx_Original = nullptr;
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original = nullptr;

static HWND WINAPI CreateWindowExW_Hook(DWORD ex,
                                        LPCWSTR cls,
                                        LPCWSTR title,
                                        DWORD style,
                                        int x,
                                        int y,
                                        int w,
                                        int h,
                                        HWND parent,
                                        HMENU menu,
                                        HINSTANCE inst,
                                        LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(ex, cls, title, style, x, y, w, h,
                                         parent, menu, inst, param);
    if (hwnd) OnShellWindowCreated(hwnd, parent);
    return hwnd;
}

static HWND WINAPI CreateWindowInBand_Hook(DWORD ex,
                                           LPCWSTR cls,
                                           LPCWSTR title,
                                           DWORD style,
                                           int x,
                                           int y,
                                           int w,
                                           int h,
                                           HWND parent,
                                           HMENU menu,
                                           HINSTANCE inst,
                                           PVOID param,
                                           DWORD band) {
    HWND hwnd = CreateWindowInBand_Original(ex, cls, title, style, x, y, w, h,
                                            parent, menu, inst, param, band);
    if (hwnd) OnShellWindowCreated(hwnd, parent);
    return hwnd;
}

static HWND WINAPI CreateWindowInBandEx_Hook(DWORD ex,
                                             LPCWSTR cls,
                                             LPCWSTR title,
                                             DWORD style,
                                             int x,
                                             int y,
                                             int w,
                                             int h,
                                             HWND parent,
                                             HMENU menu,
                                             HINSTANCE inst,
                                             PVOID param,
                                             DWORD band,
                                             DWORD typeFlags) {
    HWND hwnd = CreateWindowInBandEx_Original(ex, cls, title, style, x, y, w, h,
                                              parent, menu, inst, param, band,
                                              typeFlags);
    if (hwnd) OnShellWindowCreated(hwnd, parent);
    return hwnd;
}

static std::vector<HWND> FindProcessWindowsByClass(PCWSTR targetClass) {
    struct CTX {
        PCWSTR cls;
        std::vector<HWND> out;
    } ctx{targetClass, {}};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<CTX*>(lp);
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hwnd, &pid) || pid != g_selfPid) {
                return TRUE;
            }
            WCHAR cls[64] = {};
            if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, c->cls) == 0) {
                c->out.push_back(hwnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.out;
}

static void AttachExistingXamlTrees() {
    if (g_process == HostProcess::Explorer) {
        if (g_settings.enableTaskbar.load()) {
            HWND target = nullptr;
            auto trays = FindProcessWindowsByClass(L"Shell_TrayWnd");
            for (HWND tray : trays) {
                if (HWND bridge = FindWindowExW(
                        tray, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge",
                        nullptr)) {
                    target = bridge;
                    break;
                }
            }
            if (!target) {
                auto xhs = FindProcessWindowsByClass(
                    L"XamlExplorerHostIslandWindow");
                if (!xhs.empty()) target = xhs[0];
            }
            if (!target) {
                auto ovs = FindProcessWindowsByClass(
                    L"TopLevelWindowForOverflowXamlIsland");
                if (!ovs.empty()) target = ovs[0];
            }
            if (!target) {
                auto sws = FindProcessWindowsByClass(
                    L"Shell_InputSwitchTopLevelWindow");
                if (!sws.empty()) target = sws[0];
            }
            if (target) TryAttachExplorerUwpTap(target);
        }
        if (g_settings.enableFileExplorer.load()) {
            auto cabs = FindProcessWindowsByClass(L"CabinetWClass");
            auto islands = FindProcessWindowsByClass(
                L"XamlExplorerHostIslandWindow_WASDK");
            for (HWND hwnd : cabs) {
                if (IsRealFileExplorerWindow(hwnd)) {
                    RunFromWindowThread(
                        hwnd,
                        [](PVOID p) {
                            HWND h = reinterpret_cast<HWND>(p);
                            ApplyExplorerWindowAcrylic(h, true);
                            TriggerWindowCompositionUpdate(h);
                        },
                        hwnd);
                }
            }
            if (!cabs.empty() || !islands.empty()) {
                g_wu3Active.store(true);
                InjectWu3TapOnce();
            }
        }
    } else if ((g_process == HostProcess::StartMenu ||
                g_process == HostProcess::Search ||
                g_process == HostProcess::ShellExperience) &&
               IsProcessEnabledForUwp()) {
        if (!FindProcessWindowsByClass(L"Windows.UI.Core.CoreWindow").empty()) {
            g_uwpActive.store(true);
            InjectUwpTapOnce();
        }
    } else if (g_process == HostProcess::ShellHost &&
               IsProcessEnabledForUwp() && !g_uwpTapInjected.load()) {
        auto ctrls = FindProcessWindowsByClass(L"ControlCenterWindow");
        if (!ctrls.empty()) {
            RunFromWindowThreadViaPostMessage(
                ctrls[0],
                [](PVOID) {
                    if (g_unloading.load() || g_uwpTapInjected.load()) return;
                    g_uwpActive.store(true);
                    InjectUwpTapOnce();
                },
                nullptr);
        }
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L"Liquid Glass System v3.1.0 init");
    g_selfPid = GetCurrentProcessId();
    g_process = DetectHostProcess();
    g_unloading.store(false);
    LoadSettings();

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        g_pSWCA = reinterpret_cast<SetWindowCompositionAttribute_t>(
            GetProcAddress(user32, "SetWindowCompositionAttribute"));
    }

    // Skip XAML-only registry & window-creation hooks in rundll32.exe.
    if (g_process != HostProcess::Rundll32) {
        if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
            if (auto pOpen = reinterpret_cast<RegOpenKeyExW_t>(
                    GetProcAddress(kb, "RegOpenKeyExW"))) {
                WindhawkUtils::SetFunctionHook(pOpen, RegOpenKeyExW_Hook,
                                               &RegOpenKeyExW_Original);
            }
            if (auto pQuery = reinterpret_cast<RegQueryValueExW_t>(
                    GetProcAddress(kb, "RegQueryValueExW"))) {
                WindhawkUtils::SetFunctionHook(pQuery, RegQueryValueExW_Hook,
                                               &RegQueryValueExW_Original);
            }
        }

        if (user32) {
            if (auto pCwe = reinterpret_cast<CreateWindowExW_t>(
                    GetProcAddress(user32, "CreateWindowExW"))) {
                WindhawkUtils::SetFunctionHook(pCwe, CreateWindowExW_Hook,
                                               &CreateWindowExW_Original);
            }
            if (auto pCib = reinterpret_cast<CreateWindowInBand_t>(
                    GetProcAddress(user32, "CreateWindowInBand"))) {
                WindhawkUtils::SetFunctionHook(pCib, CreateWindowInBand_Hook,
                                               &CreateWindowInBand_Original);
            }
            if (auto pCibEx = reinterpret_cast<CreateWindowInBandEx_t>(
                    GetProcAddress(user32, "CreateWindowInBandEx"))) {
                WindhawkUtils::SetFunctionHook(pCibEx,
                                               CreateWindowInBandEx_Hook,
                                               &CreateWindowInBandEx_Original);
            }
        }
    }

    if (g_process == HostProcess::Explorer) {
        InitGdiResources();
        WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                       DwmSetWindowAttribute_Hook,
                                       &DwmSetWindowAttribute_Original);
        WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea,
                                       DwmExtendFrameIntoClientArea_Hook,
                                       &DwmExtendFrameIntoClientArea_Original);
        WindhawkUtils::SetFunctionHook(BeginPaint, BeginPaint_Hook,
                                       &BeginPaint_Original);
        WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook,
                                       &EndPaint_Original);
        WindhawkUtils::SetFunctionHook(CreateCompatibleDC,
                                       CreateCompatibleDC_Hook,
                                       &CreateCompatibleDC_Original);
        WindhawkUtils::SetFunctionHook(DeleteDC, DeleteDC_Hook,
                                       &DeleteDC_Original);
        WindhawkUtils::SetFunctionHook(FillRect, FillRect_Hook,
                                       &FillRect_Original);
        WindhawkUtils::SetFunctionHook(PatBlt, PatBlt_Hook, &PatBlt_Original);
        WindhawkUtils::SetFunctionHook(ExtTextOutW, ExtTextOutW_Hook,
                                       &ExtTextOutW_Original);
        WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                       DrawThemeBackground_Hook,
                                       &DrawThemeBackground_Original);
        WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx,
                                       DrawThemeBackgroundEx_Hook,
                                       &DrawThemeBackgroundEx_Original);

        if (HMODULE ux = GetModuleHandleW(L"uxtheme.dll")) {
            g_pGetThemeClass = reinterpret_cast<GetThemeClass_t>(
                GetProcAddress(ux, MAKEINTRESOURCEA(74)));
            if (auto pGlow = reinterpret_cast<DrawTextWithGlow_t>(
                    GetProcAddress(ux, MAKEINTRESOURCEA(126)))) {
                WindhawkUtils::SetFunctionHook(pGlow, DrawTextWithGlow_Hook,
                                               &DrawTextWithGlow_Original);
            }
        }
        if (HMODULE dui = LoadLibraryExW(L"dui70.dll", nullptr,
                                         LOAD_LIBRARY_SEARCH_SYSTEM32)) {
            if (auto pPb = reinterpret_cast<Element_PaintBorder_t>(
                    GetProcAddress(dui,
                                   "?PaintBorder@Element@DirectUI@@QEAAXPEAUHDC__"
                                   "@@PEAVValue@2@PEAUtagRECT@@AEBU5@@Z"))) {
                WindhawkUtils::SetFunctionHook(pPb, Element_PaintBorder_Hook,
                                               &Element_PaintBorder_Original);
            }
        }
    }

    if (g_process == HostProcess::Explorer ||
        g_process == HostProcess::Rundll32 ||
        g_process == HostProcess::ShellHost ||
        g_process == HostProcess::ShellExperience) {
        g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (g_stopEvent && g_wakeEvent) {
            g_workerThread =
                CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"Liquid Glass System v3.1.0 after init");
    AttachExistingXamlTrees();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Liquid Glass System v3.1.0 settings changed");
    LoadSettings();

    // Pause styling, tear down watchers & wait for callbacks before restoring.
    g_uwpActive.store(false);
    g_wu3Active.store(false);

    {
        winrt::com_ptr<UwpTreeWatcher> w;
        AcquireSRWLockExclusive(&g_uwpWatcherLock);
        std::swap(g_uwpWatcher, w);
        ReleaseSRWLockExclusive(&g_uwpWatcherLock);
        if (w) {
            w->UnadviseAndWait();
            g_uwpTapInjected.store(false);
        }
    }
    {
        winrt::com_ptr<WinUi3TreeWatcher> w;
        AcquireSRWLockExclusive(&g_wu3WatcherLock);
        std::swap(g_wu3Watcher, w);
        ReleaseSRWLockExclusive(&g_wu3WatcherLock);
        if (w) {
            w->UnadviseAndWait();
            g_wu3TapInjected.store(false);
        }
    }

    RestoreAllUwpElements(false);
    RestoreAllWu3Elements(false);

    if (g_wakeEvent) {
        g_reapplyRequested.store(true);
        SetEvent(g_wakeEvent);
    }

    g_uwpActive.store(IsProcessEnabledForUwp());
    g_wu3Active.store(g_process == HostProcess::Explorer &&
                      g_settings.enableFileExplorer.load());
    AttachExistingXamlTrees();
}

void Wh_ModUninit() {
    Wh_Log(L"Liquid Glass System v3.1.0 uninit");
    g_unloading.store(true);
    g_uwpActive.store(false);
    g_wu3Active.store(false);

    // 1. Stop worker thread first so it cannot post new TAP messages.
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }

    // 2. Unhook any pending WH_GETMESSAGE callbacks and wait out in-flight ones.
    CancelAllPendingPostMessages();

    // 3. Unadvise watchers, wait for advise threads and in-flight tree callbacks.
    {
        winrt::com_ptr<UwpTreeWatcher> w;
        AcquireSRWLockExclusive(&g_uwpWatcherLock);
        std::swap(g_uwpWatcher, w);
        ReleaseSRWLockExclusive(&g_uwpWatcherLock);
        if (w) w->UnadviseAndWait();
    }
    {
        winrt::com_ptr<WinUi3TreeWatcher> w;
        AcquireSRWLockExclusive(&g_wu3WatcherLock);
        std::swap(g_wu3Watcher, w);
        ReleaseSRWLockExclusive(&g_wu3WatcherLock);
        if (w) w->UnadviseAndWait();
    }

    // 4. Restore and release all XAML objects on their own UI threads.
    RestoreAllUwpElements(true);
    RestoreAllWu3Elements(true);

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }
    if (g_alphaBrush) {
        DeleteObject(g_alphaBrush);
        g_alphaBrush = nullptr;
    }
}
