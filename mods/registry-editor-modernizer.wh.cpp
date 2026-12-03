// ==WindhawkMod==
// @id              registry-editor-modernizer
// @name            Registry Editor Modernizer
// @name:pt         Modernizador do Editor de Registro
// @description     Gives Registry Editor modern controls, Mica, and Fluent icons
// @description:pt  Moderniza a interface do Editor de Registro do Windows
// @version         1.0
// @author          crazyboyybs
// @github          https://github.com/crazyboyybs
// @include         regedit.exe
// @compilerOptions -ldwmapi -lgdi32 -lcomctl32 -ld2d1 -ldwrite -luxtheme -lmsimg32 -lole32 -lshell32 -lshlwapi -luuid -lgdiplus
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Registry Editor Modernizer

Modernizes the main Registry Editor window in the style of WinUI 3: the key
tree, values, scrollbars, address bar and menu bar. It follows Windows' light
or dark mode and can use Mica and Fluent icons.

| ![Registry Editor with Mica, dark mode](https://raw.githubusercontent.com/crazyboyybs/assets/main/Modernizer/Novas%20Imagens/Editor%20de%20Registro%20Mica%20Modo%20Escuro.png) | ![Registry Editor with Mica, light mode](https://raw.githubusercontent.com/crazyboyybs/assets/main/Modernizer/Novas%20Imagens/Editor%20de%20Registro%20Mica%20Modo%20Claro.png) |
|:---:|:---:|
| Mica, dark mode | Mica, light mode |

It does not require Win32 Modernizer. When both are installed, Win32 Modernizer
leaves the main window to this mod and keeps styling the dialogs Registry Editor
opens (Find, Export, the About dialog and the Open/Save dialogs).

Mica requires Windows 11 22H2 or newer. Reopen Registry Editor after changing
the icon option to refresh icons it already loaded.

### Recommended mods
For a complete modern, WinUI-style experience these mods are recommended,
though none of them is required:
- **[Win32 Modernizer](https://windhawk.net/mods/win32-ui-modernizer)** by crazyboyybs
- **[Task Manager Modernizer](https://windhawk.net/mods/task-manager-modernizer)** by crazyboyybs
- **[Smooth Scroll for Win32](https://windhawk.net/mods/smooth-scroll-win32)** by crazyboyybs
- **[WinUI Context Menu Animation](https://windhawk.net/mods/winui-context-menu-animation)** by crazyboyybs
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Background: solid
  $name: Background
  $name:pt: Fundo
  $options:
  - solid: Solid
  - mica: Mica
- GlyphIcons: false
  $name: Fluent icons
  $name:pt: Icones Fluent
- NeutralSelection: false
  $name: Neutral selection colors
  $name:pt: Cores de selecao neutras
- AccentGradients: false
  $name: Accent gradient fills
  $name:pt: Preenchimentos com gradiente de destaque
- FocusIndicator: modern
  $name: Focus indicator in the values list
  $name:pt: Indicador de foco na lista de valores
  $options:
  - modern: Rounded outline
  - hidden: Hidden
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <vsstyle.h>
#include <d2d1_1.h>
#include <dwrite_3.h>
#include <wincodec.h>
#include <gdiplus.h>
#include <wrl.h>
#include <shlwapi.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwctype>
#include <cfloat>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#ifndef RBS_BANDBORDERS
#define RBS_BANDBORDERS 0x0400
#endif

struct Settings {
    bool RegeditSection = true;
    std::atomic_bool RgMicaBackdrop{false};
    std::atomic_bool RgGlyphIcons{false};
    std::atomic_bool NeutralSelection{false};
    std::atomic_bool AccentGradients{false};
    bool CustomAccentColorSet = false;
    COLORREF CustomAccentColor = 0;
};
static Settings g_settings;
static std::atomic_bool g_darkModeActive{false};
static std::atomic_bool g_darkModeExcluded{false};
static std::atomic_bool g_systemDark{false};
static constexpr wchar_t kOwnerProp[] = L"RegistryEditorModernizer.Owner";
static constexpr wchar_t kCustomDrawProp[] = L"RegistryEditorModernizer.CustomDraw";
static constexpr wchar_t kRenameProp[] = L"RegistryEditorModernizer.Rename";
static decltype(&DrawTextW) DrawTextW_orig;
static decltype(&DrawFocusRect) RgDrawFocusRect_orig;
static decltype(&DrawThemeBackground) DrawThemeBackground_orig;
static decltype(&DrawThemeText) DrawThemeText_orig;
static decltype(&DrawThemeTextEx) DrawThemeTextEx_orig;
static auto FillRect_orig = FillRect;
static auto DwmSetWindowAttribute_orig = DwmSetWindowAttribute;
static auto DwmExtendFrameIntoClientArea_orig = DwmExtendFrameIntoClientArea;
static BOOL (WINAPI* g_cbdAllowDark)(HWND, BOOL);
static thread_local HWND t_rgListPaintHwnd;
static thread_local RECT t_rgListTextRow;
static thread_local HWND t_rgListFocusUpdate;
static thread_local bool g_rgRenameInNativePrint;
static thread_local HWND t_rgScrollbarOwner;

class RgScrollbarOwnerScope {
public:
    explicit RgScrollbarOwnerScope(HWND owner)
        : previous(std::exchange(t_rgScrollbarOwner, owner)) {}
    ~RgScrollbarOwnerScope() { t_rgScrollbarOwner = previous; }
private:
    HWND previous;
};

static bool IsSystemDarkMode();
static bool IsCurrentProcessRegedit();
static void RgUpdateEnvironment();
static void RgObserveWindow(HWND hwnd);
static bool RgIsDarkMode();
static bool RgIsRenameEdit(HWND hwnd);
static bool RgMicaActive();
static void RgRefreshWindowThemes(bool dark);
static void RgSetAppMode(int mode);
static void RgRestoreAppMode();
static bool IsHwndDarkMode(HWND) { return RgIsDarkMode(); }
static bool ShellTextRasterUsable(HDC hdc, LONG width, LONG height);
static HBRUSH GetCachedSolidBrush(COLORREF color);
static UINT DpiForPaintHdc(HDC hdc)
{
    HWND hwnd = hdc ? WindowFromDC(hdc) : nullptr;
    if (!hwnd)
        hwnd = t_rgListPaintHwnd;
    const UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 0;
    const int dcDpi = hdc && !dpi ? GetDeviceCaps(hdc, LOGPIXELSX) : 0;
    return dpi ? dpi : dcDpi > 0 ? static_cast<UINT>(dcDpi) : USER_DEFAULT_SCREEN_DPI;
}

struct FPUGuard {
    unsigned int prev;
    FPUGuard()  { _controlfp_s(&prev, 0, 0); }
    ~FPUGuard() { _controlfp_s(nullptr, prev, _MCW_EM | _MCW_PC | _MCW_RC | _MCW_DN); }
};

namespace WinUI {
inline constexpr float OverlayCornerRadius = 8.f;
inline constexpr float ControlCornerRadius = 4.f;
// controls/dev/CommonStyles/CheckBox_themeresources.xaml
inline constexpr float CheckBoxSize = 20.f;
}
inline constexpr float ModernizerCornerRadius = 5.f;

static ID2D1Factory1* g_d2dFactory = nullptr;

static std::atomic<int> g_animEnabled = -1;

static bool SysAnimationsEnabled() {
    if (g_animEnabled == -1) {
        BOOL enabled = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
        g_animEnabled = enabled;
    }
    return g_animEnabled != 0;
}

static bool SysHighContrastEnabled()
{
    HIGHCONTRASTW hc = {sizeof(hc)};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
}

static std::atomic<bool> g_roundedSelectionHighContrast{false};

static DOUBLE g_recipCyclesPerSecond = 0.0;

static DOUBLE TimerGetSeconds()
{
    LARGE_INTEGER T1;
    QueryPerformanceCounter(&T1);
    return static_cast<DOUBLE>(T1.QuadPart) * g_recipCyclesPerSecond;
}

static bool ReadSystemDarkModeFromRegistry()
{
    DWORD appsUseLightTheme = 1;
    DWORD size = sizeof(appsUseLightTheme);
    if (RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr,
            &appsUseLightTheme, &size) != ERROR_SUCCESS) {
        return false;
    }
    return appsUseLightTheme == 0;
}

static bool ReadAccentPalette(BYTE* palette, DWORD paletteSize)
{
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD size = paletteSize;
        bool ok = (RegQueryValueExW(hKey, L"AccentPalette", nullptr, nullptr,
                                    palette, &size) == ERROR_SUCCESS);
        RegCloseKey(hKey);
        return ok;
    }
    return false;
}

static void GenerateCustomPalette(COLORREF base, BYTE* palette)
{
    const BYTE bR = GetRValue(base), bG = GetGValue(base), bB = GetBValue(base);
    auto lerp = [](BYTE a, BYTE b, float t) -> BYTE {
        return (BYTE)(a + (b - a) * t);
    };
    auto set = [&](int off, BYTE tR, BYTE tG, BYTE tB, float t) {
        palette[off] = lerp(bR, tR, t);
        palette[off+1] = lerp(bG, tG, t);
        palette[off+2] = lerp(bB, tB, t);
        palette[off+3] = 0;
    };
    set(0,  255,255,255, 0.60f); // Light3
    set(4,  255,255,255, 0.40f); // Light2
    set(8,  255,255,255, 0.20f); // Light1
    palette[12] = bR; palette[13] = bG; palette[14] = bB; palette[15] = 0; // Base
    set(16, 0,0,0, 0.20f);      // Dark1
    set(20, 0,0,0, 0.40f);      // Dark2
    set(24, 0,0,0, 0.60f);      // Dark3
    palette[28] = palette[29] = palette[30] = palette[31] = 0;
}

static std::mutex               g_accentPaletteMutex;
static std::atomic<bool>        g_accentPaletteDirty{ true };
static std::atomic<bool>        g_accentPaletteValid{ false };
static std::atomic<COLORREF>    g_accentPaletteColors[8] = {};

static void AccentPaletteInvalidate()
{
    g_accentPaletteDirty.store(true, std::memory_order_release);
}

static void AccentPaletteRefresh()
{
    std::lock_guard<std::mutex> lk(g_accentPaletteMutex);
    if (!g_accentPaletteDirty.load(std::memory_order_relaxed)) return;
    BYTE palette[32] = {};
    bool valid = true;
    if (g_settings.CustomAccentColorSet)
        GenerateCustomPalette(g_settings.CustomAccentColor, palette);
    else
        valid = ReadAccentPalette(palette, sizeof(palette));
    if (valid) {
        for (int i = 0; i < 8; i++) {
            g_accentPaletteColors[i].store(
                RGB(palette[i * 4], palette[i * 4 + 1], palette[i * 4 + 2]),
                std::memory_order_relaxed);
        }
    }
    g_accentPaletteValid.store(valid, std::memory_order_relaxed);
    g_accentPaletteDirty.store(false, std::memory_order_release);
}

static COLORREF GetAccentFromPalette(int offset)
{
    if (g_accentPaletteDirty.load(std::memory_order_acquire))
        AccentPaletteRefresh();
    if (g_accentPaletteValid.load(std::memory_order_acquire) &&
        offset >= 0 && offset < 32 && (offset & 3) == 0) {
        return g_accentPaletteColors[offset / 4].load(
            std::memory_order_relaxed);
    }
    DWORD color = 0; BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque)))
        return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    return GetSysColor(COLOR_HOTLIGHT);
}

static COLORREF GetAccentFillDefault(bool dark)
{
    return GetAccentFromPalette(dark ? 4 : 16);
}

static std::atomic<bool>     g_accentCacheDirty{ true };

namespace WinUI {
struct Color {
    COLORREF rgb;
    BYTE alpha;

    constexpr operator COLORREF() const noexcept { return rgb; }
};

#define WINUI_THEME_COLORS(X) \
    X(TextFillColorPrimary,                       RGB(0xFF, 0xFF, 0xFF), 0xFF,  RGB(0x00, 0x00, 0x00), 0xE4) \
    X(TextFillColorSecondary,                     RGB(0xFF, 0xFF, 0xFF), 0xC5,  RGB(0x00, 0x00, 0x00), 0x9E) \
    X(TextFillColorTertiary,                      RGB(0xFF, 0xFF, 0xFF), 0x87,  RGB(0x00, 0x00, 0x00), 0x72) \
    X(TextFillColorDisabled,                      RGB(0xFF, 0xFF, 0xFF), 0x5D,  RGB(0x00, 0x00, 0x00), 0x5C) \
    X(TextFillColorInverse,                       RGB(0x00, 0x00, 0x00), 0xE4,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(AccentTextFillColorDisabled,                RGB(0xFF, 0xFF, 0xFF), 0x5D,  RGB(0x00, 0x00, 0x00), 0x5C) \
    X(TextOnAccentFillColorSelectedText,          RGB(0xFF, 0xFF, 0xFF), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(TextOnAccentFillColorPrimary,               RGB(0x00, 0x00, 0x00), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(TextOnAccentFillColorSecondary,             RGB(0x00, 0x00, 0x00), 0x80,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(TextOnAccentFillColorDisabled,              RGB(0xFF, 0xFF, 0xFF), 0x87,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(ControlFillColorDefault,                    RGB(0xFF, 0xFF, 0xFF), 0x0F,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(ControlFillColorSecondary,                  RGB(0xFF, 0xFF, 0xFF), 0x15,  RGB(0xF9, 0xF9, 0xF9), 0x80) \
    X(ControlFillColorTertiary,                   RGB(0xFF, 0xFF, 0xFF), 0x08,  RGB(0xF9, 0xF9, 0xF9), 0x4D) \
    X(ControlFillColorQuarternary,                RGB(0xFF, 0xFF, 0xFF), 0x0F,  RGB(0xF3, 0xF3, 0xF3), 0xC2) \
    X(ControlFillColorDisabled,                   RGB(0xFF, 0xFF, 0xFF), 0x0B,  RGB(0xF9, 0xF9, 0xF9), 0x4D) \
    X(ControlFillColorTransparent,                RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(ControlFillColorInputActive,                RGB(0x1E, 0x1E, 0x1E), 0xB3,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(ControlStrongFillColorDefault,              RGB(0xFF, 0xFF, 0xFF), 0x8B,  RGB(0x00, 0x00, 0x00), 0x72) \
    X(ControlStrongFillColorDisabled,             RGB(0xFF, 0xFF, 0xFF), 0x3F,  RGB(0x00, 0x00, 0x00), 0x51) \
    X(ControlSolidFillColorDefault,               RGB(0x45, 0x45, 0x45), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(SubtleFillColorTransparent,                 RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(SubtleFillColorSecondary,                   RGB(0xFF, 0xFF, 0xFF), 0x0F,  RGB(0x00, 0x00, 0x00), 0x09) \
    X(SubtleFillColorTertiary,                    RGB(0xFF, 0xFF, 0xFF), 0x0A,  RGB(0x00, 0x00, 0x00), 0x06) \
    X(SubtleFillColorDisabled,                    RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(ControlAltFillColorTransparent,             RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(ControlAltFillColorSecondary,               RGB(0x00, 0x00, 0x00), 0x19,  RGB(0x00, 0x00, 0x00), 0x06) \
    X(ControlAltFillColorTertiary,                RGB(0xFF, 0xFF, 0xFF), 0x0B,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(ControlAltFillColorQuarternary,             RGB(0xFF, 0xFF, 0xFF), 0x12,  RGB(0x00, 0x00, 0x00), 0x18) \
    X(ControlAltFillColorDisabled,                RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(ControlOnImageFillColorDefault,             RGB(0x1C, 0x1C, 0x1C), 0xB3,  RGB(0xFF, 0xFF, 0xFF), 0xC9) \
    X(ControlOnImageFillColorSecondary,           RGB(0x1A, 0x1A, 0x1A), 0xFF,  RGB(0xF3, 0xF3, 0xF3), 0xFF) \
    X(ControlOnImageFillColorTertiary,            RGB(0x13, 0x13, 0x13), 0xFF,  RGB(0xEB, 0xEB, 0xEB), 0xFF) \
    X(ControlOnImageFillColorDisabled,            RGB(0x1E, 0x1E, 0x1E), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(AccentFillColorDisabled,                    RGB(0xFF, 0xFF, 0xFF), 0x28,  RGB(0x00, 0x00, 0x00), 0x37) \
    X(ControlStrokeColorDefault,                  RGB(0xFF, 0xFF, 0xFF), 0x12,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(ControlStrokeColorSecondary,                RGB(0xFF, 0xFF, 0xFF), 0x18,  RGB(0x00, 0x00, 0x00), 0x29) \
    X(ControlStrokeColorOnAccentDefault,          RGB(0xFF, 0xFF, 0xFF), 0x14,  RGB(0xFF, 0xFF, 0xFF), 0x14) \
    X(ControlStrokeColorOnAccentSecondary,        RGB(0x00, 0x00, 0x00), 0x23,  RGB(0x00, 0x00, 0x00), 0x66) \
    X(ControlStrokeColorOnAccentTertiary,         RGB(0x00, 0x00, 0x00), 0x37,  RGB(0x00, 0x00, 0x00), 0x37) \
    X(ControlStrokeColorOnAccentDisabled,         RGB(0x00, 0x00, 0x00), 0x33,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(ControlStrokeColorForStrongFillWhenOnImage, RGB(0x00, 0x00, 0x00), 0x6B,  RGB(0xFF, 0xFF, 0xFF), 0x59) \
    X(CardStrokeColorDefault,                     RGB(0x00, 0x00, 0x00), 0x19,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(CardStrokeColorDefaultSolid,                RGB(0x1C, 0x1C, 0x1C), 0xFF,  RGB(0xEB, 0xEB, 0xEB), 0xFF) \
    X(ControlStrongStrokeColorDefault,            RGB(0xFF, 0xFF, 0xFF), 0x8B,  RGB(0x00, 0x00, 0x00), 0x72) \
    X(ControlStrongStrokeColorDisabled,           RGB(0xFF, 0xFF, 0xFF), 0x28,  RGB(0x00, 0x00, 0x00), 0x37) \
    X(SurfaceStrokeColorDefault,                  RGB(0x75, 0x75, 0x75), 0x66,  RGB(0x75, 0x75, 0x75), 0x66) \
    X(SurfaceStrokeColorFlyout,                   RGB(0x00, 0x00, 0x00), 0x33,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(SurfaceStrokeColorInverse,                  RGB(0x00, 0x00, 0x00), 0x0F,  RGB(0xFF, 0xFF, 0xFF), 0x15) \
    X(DividerStrokeColorDefault,                  RGB(0xFF, 0xFF, 0xFF), 0x15,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(FocusStrokeColorOuter,                      RGB(0xFF, 0xFF, 0xFF), 0xFF,  RGB(0x00, 0x00, 0x00), 0xE4) \
    X(FocusStrokeColorInner,                      RGB(0x00, 0x00, 0x00), 0xB3,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(CardBackgroundFillColorDefault,             RGB(0xFF, 0xFF, 0xFF), 0x0D,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(CardBackgroundFillColorSecondary,           RGB(0xFF, 0xFF, 0xFF), 0x08,  RGB(0xF6, 0xF6, 0xF6), 0x80) \
    X(CardBackgroundFillColorTertiary,            RGB(0xFF, 0xFF, 0xFF), 0x12,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(SmokeFillColorDefault,                      RGB(0x00, 0x00, 0x00), 0x4D,  RGB(0x00, 0x00, 0x00), 0x4D) \
    X(LayerFillColorDefault,                      RGB(0x3A, 0x3A, 0x3A), 0x4C,  RGB(0xFF, 0xFF, 0xFF), 0x80) \
    X(LayerFillColorAlt,                          RGB(0xFF, 0xFF, 0xFF), 0x0D,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(LayerOnAcrylicFillColorDefault,             RGB(0xFF, 0xFF, 0xFF), 0x09,  RGB(0xFF, 0xFF, 0xFF), 0x40) \
    X(LayerOnAccentAcrylicFillColorDefault,       RGB(0xFF, 0xFF, 0xFF), 0x09,  RGB(0xFF, 0xFF, 0xFF), 0x40) \
    X(LayerOnMicaBaseAltFillColorDefault,         RGB(0x3A, 0x3A, 0x3A), 0x73,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(LayerOnMicaBaseAltFillColorSecondary,       RGB(0xFF, 0xFF, 0xFF), 0x0F,  RGB(0x00, 0x00, 0x00), 0x0A) \
    X(LayerOnMicaBaseAltFillColorTertiary,        RGB(0x2C, 0x2C, 0x2C), 0xFF,  RGB(0xF9, 0xF9, 0xF9), 0xFF) \
    X(LayerOnMicaBaseAltFillColorTransparent,     RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0x00, 0x00, 0x00), 0x00) \
    X(SolidBackgroundFillColorBase,               RGB(0x20, 0x20, 0x20), 0xFF,  RGB(0xF3, 0xF3, 0xF3), 0xFF) \
    X(SolidBackgroundFillColorSecondary,          RGB(0x1C, 0x1C, 0x1C), 0xFF,  RGB(0xEE, 0xEE, 0xEE), 0xFF) \
    X(SolidBackgroundFillColorTertiary,           RGB(0x28, 0x28, 0x28), 0xFF,  RGB(0xF9, 0xF9, 0xF9), 0xFF) \
    X(SolidBackgroundFillColorQuarternary,        RGB(0x2C, 0x2C, 0x2C), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(SolidBackgroundFillColorQuinary,            RGB(0x33, 0x33, 0x33), 0xFF,  RGB(0xFD, 0xFD, 0xFD), 0xFF) \
    X(SolidBackgroundFillColorSenary,             RGB(0x37, 0x37, 0x37), 0xFF,  RGB(0xFF, 0xFF, 0xFF), 0xFF) \
    X(SolidBackgroundFillColorTransparent,        RGB(0x20, 0x20, 0x20), 0x00,  RGB(0xF3, 0xF3, 0xF3), 0x00) \
    X(SolidBackgroundFillColorBaseAlt,            RGB(0x0A, 0x0A, 0x0A), 0xFF,  RGB(0xDA, 0xDA, 0xDA), 0xFF) \
    X(SystemFillColorSuccess,                     RGB(0x6C, 0xCB, 0x5F), 0xFF,  RGB(0x0F, 0x7B, 0x0F), 0xFF) \
    X(SystemFillColorCaution,                     RGB(0xFC, 0xE1, 0x00), 0xFF,  RGB(0x9D, 0x5D, 0x00), 0xFF) \
    X(SystemFillColorCritical,                    RGB(0xFF, 0x99, 0xA4), 0xFF,  RGB(0xC4, 0x2B, 0x1C), 0xFF) \
    X(SystemFillColorNeutral,                     RGB(0xFF, 0xFF, 0xFF), 0x8B,  RGB(0x00, 0x00, 0x00), 0x72) \
    X(SystemFillColorSolidNeutral,                RGB(0x9D, 0x9D, 0x9D), 0xFF,  RGB(0x8A, 0x8A, 0x8A), 0xFF) \
    X(SystemFillColorAttentionBackground,         RGB(0xFF, 0xFF, 0xFF), 0x08,  RGB(0xF6, 0xF6, 0xF6), 0x80) \
    X(SystemFillColorSuccessBackground,           RGB(0x39, 0x3D, 0x1B), 0xFF,  RGB(0xDF, 0xF6, 0xDD), 0xFF) \
    X(SystemFillColorCautionBackground,           RGB(0x43, 0x35, 0x19), 0xFF,  RGB(0xFF, 0xF4, 0xCE), 0xFF) \
    X(SystemFillColorCriticalBackground,          RGB(0x44, 0x27, 0x26), 0xFF,  RGB(0xFD, 0xE7, 0xE9), 0xFF) \
    X(SystemFillColorNeutralBackground,           RGB(0xFF, 0xFF, 0xFF), 0x08,  RGB(0x00, 0x00, 0x00), 0x06) \
    X(SystemFillColorSolidAttentionBackground,    RGB(0x2E, 0x2E, 0x2E), 0xFF,  RGB(0xF7, 0xF7, 0xF7), 0xFF) \
    X(SystemFillColorSolidNeutralBackground,      RGB(0x2E, 0x2E, 0x2E), 0xFF,  RGB(0xF3, 0xF3, 0xF3), 0xFF)

// A token carrying both theme variants: `WinUI::TextFillColorPrimary(dark)`.
struct ThemeColor {
    Color dark;
    Color light;

    constexpr const Color& operator()(bool isDark) const noexcept {
        return isDark ? dark : light;
    }
};

#define X(name, darkRgb, darkAlpha, lightRgb, lightAlpha) \
    inline constexpr ThemeColor name{{darkRgb, darkAlpha}, {lightRgb, lightAlpha}};
WINUI_THEME_COLORS(X)
#undef X

// Single-theme views of the same table, for code that is dark- or
// light-only by construction.
namespace Dark {
#define X(name, darkRgb, darkAlpha, lightRgb, lightAlpha) \
    inline constexpr Color name = WinUI::name.dark;
WINUI_THEME_COLORS(X)
#undef X
}  // namespace Dark

namespace Light {
#define X(name, darkRgb, darkAlpha, lightRgb, lightAlpha) \
    inline constexpr Color name = WinUI::name.light;
WINUI_THEME_COLORS(X)
#undef X
}  // namespace Light

// A translucent token flattened over an opaque one, the way XAML composes
// it on a solid surface (per channel, rounded).
constexpr COLORREF FlattenOver(Color fg, COLORREF bg)
{
    const auto mix = [](int f, int b, int a) constexpr {
        return (f * a + b * (0xFF - a) + 0x7F) / 0xFF;
    };
    return RGB(mix(GetRValue(fg.rgb), GetRValue(bg), fg.alpha),
               mix(GetGValue(fg.rgb), GetGValue(bg), fg.alpha),
               mix(GetBValue(fg.rgb), GetBValue(bg), fg.alpha));
}

}  // namespace WinUI

static constexpr COLORREF Win32MainDark = WinUI::Dark::SolidBackgroundFillColorBase;

static WinUI::Color NavigationItemFillColor(bool dark, bool neutral,
    COLORREF accent, bool selected, bool hot, bool pressed)
{
    WinUI::Color fill = WinUI::SubtleFillColorTransparent(dark);
    if (selected || hot || pressed) {
        const bool tertiary = selected ? (hot && !pressed) : pressed;
        fill = tertiary ? WinUI::SubtleFillColorTertiary(dark)
                        : WinUI::SubtleFillColorSecondary(dark);
    }
    if (!neutral)
        fill.rgb = accent;
    return fill;
}

static WinUI::Color NavigationItemForegroundColor(bool dark, bool neutral,
    COLORREF base, bool pressed)
{
    WinUI::Color foreground = pressed ? WinUI::TextFillColorSecondary(dark)
                                     : WinUI::TextFillColorPrimary(dark);
    if (!neutral)
        foreground.rgb = base;
    return foreground;
}

static bool IsClassName(HWND hwnd, LPCWSTR className);

static void BlendPremultipliedPixels(HDC hdc, const RECT& rect, DWORD bgra);

static std::atomic<bool> g_gdipUnloading{false};

struct RoundedHdcGdipRuntime {
    ULONG_PTR token = 0;
    bool startupAttempted = false;
    bool ready = false;
};
static RoundedHdcGdipRuntime g_roundedHdcGdip;

static std::shared_mutex g_roundedHdcGdipMutex;
static bool RoundedHdcEnsureGdipLocked();

class RoundedHdcGdipDrawLock {
public:
    RoundedHdcGdipDrawLock() : lock_(g_roundedHdcGdipMutex)
    {
        ready_ = g_roundedHdcGdip.ready;
        if (!ready_) {
            lock_.unlock();
            {
                std::unique_lock<std::shared_mutex> startup(g_roundedHdcGdipMutex);
                RoundedHdcEnsureGdipLocked();
            }
            lock_.lock();
            ready_ = g_roundedHdcGdip.ready;
        }
    }
    explicit operator bool() const { return ready_; }

private:
    std::shared_lock<std::shared_mutex> lock_;
    bool ready_ = false;
};
static bool RoundedHdcAddPath(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& bounds, float radius,
    bool roundTopLeft, bool roundTopRight,
    bool roundBottomRight, bool roundBottomLeft);



static Gdiplus::Color GdipColor(COLORREF c, BYTE alpha = 255)
{
    return Gdiplus::Color(alpha, GetRValue(c), GetGValue(c), GetBValue(c));
}

template <typename Draw>
static bool PaintAlphaSceneGdip(HDC hdc, LPCRECT pRect, Draw&& draw)
{
    if (!hdc || !pRect)
        return false;
    const int w = pRect->right - pRect->left;
    const int h = pRect->bottom - pRect->top;
    if (w <= 0 || h <= 0)
        return false;
    RoundedHdcGdipDrawLock gdipLock;
    if (!gdipLock)
        return false;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return false;
    }
    bool drawn = false;
    {
        Gdiplus::Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&bitmap);
        if (bitmap.GetLastStatus() == Gdiplus::Ok &&
            graphics.GetLastStatus() == Gdiplus::Ok &&
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) == Gdiplus::Ok &&
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) == Gdiplus::Ok) {
            draw(graphics);
            graphics.Flush(Gdiplus::FlushIntentionSync);
            drawn = true;
        }
    }
    if (drawn) {
        if (HDC mem = CreateCompatibleDC(hdc)) {
            HGDIOBJ old = SelectObject(mem, dib);
            const BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
            drawn = AlphaBlend(hdc, pRect->left, pRect->top, w, h, mem, 0, 0, w, h, bf) != FALSE;
            SelectObject(mem, old);
            DeleteDC(mem);
        } else {
            drawn = false;
        }
    }
    DeleteObject(dib);
    return drawn;
}

static bool RepairOpaqueHdcAlpha(
    HDC hdc, const RECT& rect, HRGN outputClip = nullptr,
    bool replaceOutputClip = false)
{
    if (!hdc)
        return false;
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return false;

    BITMAPINFO bitmapInfo = {};
    bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(
        hdc, &bitmapInfo, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        return false;
    }

    bool repaired = false;
    if (HDC memoryDc = CreateCompatibleDC(hdc)) {
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        if (previous && previous != HGDI_ERROR &&
            BitBlt(memoryDc, 0, 0, width, height,
                hdc, rect.left, rect.top, SRCCOPY) &&
            GdiFlush()) {
            DWORD* pixels = static_cast<DWORD*>(bits);
            const size_t pixelCount =
                static_cast<size_t>(width) * height;
            for (size_t i = 0; i < pixelCount; ++i)
                pixels[i] |= 0xFF000000u;
            int savedDc = 0;
            bool clipReady = true;
            if (outputClip) {
                savedDc = SaveDC(hdc);
                clipReady = savedDc > 0 &&
                    (replaceOutputClip
                            ? SelectClipRgn(hdc, outputClip)
                            : ExtSelectClipRgn(
                                  hdc, outputClip, RGN_AND)) != ERROR;
            }
            if (clipReady) {
                repaired = BitBlt(
                    hdc, rect.left, rect.top, width, height,
                    memoryDc, 0, 0, SRCCOPY) != FALSE;
            }
            if (savedDc > 0)
                RestoreDC(hdc, savedDc);
        }
        if (previous && previous != HGDI_ERROR)
            SelectObject(memoryDc, previous);
        DeleteDC(memoryDc);
    }
    DeleteObject(bitmap);
    return repaired;
}

static ID2D1Factory1* EnsureD2DFactory()
{
    // g_d2dFactory is normally already set by Wh_ModInit's eager, single-
    // threaded creation, so this fast path is the common case and needs no
    // lock. The lock only guards the fallback path for the (unexpected)
    // case where that eager creation failed -- without it, two threads
    // racing here for the first time could both call D2D1CreateFactory and
    // clobber each other's write to this raw pointer.
    if (g_d2dFactory) return g_d2dFactory;
    static std::mutex s_factoryMutex;
    std::lock_guard<std::mutex> lk(s_factoryMutex);
    if (!g_d2dFactory)
    {
        FPUGuard fpu; // D2D1CreateFactory may change FPU control word
        D2D1_FACTORY_OPTIONS options = {};
        // MULTI_THREADED required: pill animation thread uses D2D from background thread
        D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, options, &g_d2dFactory);
    }
    return g_d2dFactory;
}

static bool RgMicaActive()
{
    return g_settings.RegeditSection && g_settings.RgMicaBackdrop &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

static void RgPaintScrollbarHeaderBand(HWND owner, HDC dc, const RECT& part);

struct RoundedSelectionTileKey
{
    UINT slot = 0;
    UINT dpi = 0;
    uint64_t variant = 0;

    bool operator==(const RoundedSelectionTileKey& other) const
    {
        return slot == other.slot && dpi == other.dpi &&
            variant == other.variant;
    }
};

struct RoundedSelectionTileKeyHash
{
    size_t operator()(const RoundedSelectionTileKey& key) const
    {
        size_t h = std::hash<uint64_t>{}(key.variant);
        h ^= std::hash<UINT>{}(key.slot) + 0x9e3779b9u + (h << 6) + (h >> 2);
        h ^= std::hash<UINT>{}(key.dpi) + 0x9e3779b9u + (h << 6) + (h >> 2);
        return h;
    }
};

struct RoundedSelectionTile
{
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    int size = 0;
    int margin = 0;
    uint64_t lastUse = 0;

    RoundedSelectionTile() = default;
    RoundedSelectionTile(const RoundedSelectionTile&) = delete;
    RoundedSelectionTile& operator=(const RoundedSelectionTile&) = delete;

    RoundedSelectionTile(RoundedSelectionTile&& other) noexcept
    {
        *this = std::move(other);
    }

    RoundedSelectionTile& operator=(RoundedSelectionTile&& other) noexcept
    {
        if (this != &other) {
            Reset();
            dc = std::exchange(other.dc, nullptr);
            bitmap = std::exchange(other.bitmap, nullptr);
            size = std::exchange(other.size, 0);
            margin = std::exchange(other.margin, 0);
            lastUse = std::exchange(other.lastUse, 0);
        }
        return *this;
    }

    ~RoundedSelectionTile()
    {
        Reset();
    }

    void Reset()
    {
        if (dc) { DeleteDC(dc); dc = nullptr; }
        if (bitmap) { DeleteObject(bitmap); bitmap = nullptr; }
        size = 0;
        margin = 0;
        lastUse = 0;
    }
};

struct BlendScaleColumn { int xa, xb, wx; };

static const CLSID kClsidWicImagingFactory = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID kWicPixelFormat32bppPBGRA = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

struct ShellTextRaster {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    BYTE* pixels = nullptr;
    UINT width = 0, height = 0;

    Microsoft::WRL::ComPtr<IWICImagingFactory> wic;
    Microsoft::WRL::ComPtr<IWICBitmap> wicBitmap;
    Microsoft::WRL::ComPtr<ID2D1RenderTarget> target;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    Microsoft::WRL::ComPtr<IDWriteGdiInterop> editInterop;
    std::vector<float> editAdvances;
    std::vector<DWRITE_GLYPH_OFFSET> editOffsets;
    UINT targetWidth = 0, targetHeight = 0;
    // A thread without COM can't create the WIC factory; it isn't retried.
    HRESULT wicError = S_OK;

    void Reset()
    {
        ResetTarget();
        wic.Reset();
        editInterop.Reset();
        editAdvances.clear();
        editOffsets.clear();
        wicError = S_OK;
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        dc = nullptr;
        bitmap = nullptr;
        pixels = nullptr;
        width = height = 0;
    }
    void ResetTarget()
    {
        brush.Reset();
        target.Reset();
        wicBitmap.Reset();
        targetWidth = targetHeight = 0;
    }
    // Grows both sides to the largest label seen, so one thread alternating
    // between wide and tall labels doesn't recreate its surfaces on every
    // draw. Beyond 1 MB it keeps just the requested size.
    static void GrowSize(UINT currentWidth, UINT currentHeight,
        UINT requestedWidth, UINT requestedHeight, UINT* nextWidth,
        UINT* nextHeight)
    {
        UINT grownWidth = std::max(currentWidth, requestedWidth);
        UINT grownHeight = std::max(currentHeight, requestedHeight);
        if (static_cast<size_t>(grownWidth) * grownHeight * 4 > 1024 * 1024) {
            grownWidth = requestedWidth;
            grownHeight = requestedHeight;
        }
        *nextWidth = grownWidth;
        *nextHeight = grownHeight;
    }
    HRESULT EnsureTarget(ID2D1Factory1* factory, UINT requestedWidth,
        UINT requestedHeight)
    {
        if (target && targetWidth >= requestedWidth &&
            targetHeight >= requestedHeight)
            return S_OK;
        if (!factory) return E_POINTER;
        HRESULT hr = S_OK;
        if (!wic) {
            if (FAILED(wicError)) return wicError;
            hr = CoCreateInstance(kClsidWicImagingFactory, nullptr,
                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
            if (FAILED(hr)) {
                wicError = hr;
                return hr;
            }
        }
        UINT nextWidth = 0, nextHeight = 0;
        GrowSize(std::max(targetWidth, 64u), std::max(targetHeight, 32u),
            requestedWidth, requestedHeight, &nextWidth, &nextHeight);
        ResetTarget();
        hr = wic->CreateBitmap(nextWidth, nextHeight, kWicPixelFormat32bppPBGRA,
            WICBitmapCacheOnDemand, &wicBitmap);
        const auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
        if (SUCCEEDED(hr))
            hr = factory->CreateWicBitmapRenderTarget(wicBitmap.Get(),
                &properties, &target);
        if (SUCCEEDED(hr))
            hr = target->CreateSolidColorBrush(
                D2D1::ColorF(D2D1::ColorF::Black), &brush);
        if (FAILED(hr)) {
            ResetTarget();
            return hr;
        }
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        targetWidth = nextWidth;
        targetHeight = nextHeight;
        return S_OK;
    }
    HRESULT EnsureDib(UINT requestedWidth, UINT requestedHeight)
    {
        if (dc && width >= requestedWidth && height >= requestedHeight)
            return S_OK;
        UINT nextWidth = 0, nextHeight = 0;
        GrowSize(width, height, requestedWidth, requestedHeight,
            &nextWidth, &nextHeight);
        HDC nextDc = CreateCompatibleDC(nullptr);
        if (!nextDc) return E_OUTOFMEMORY;
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = nextWidth;
        info.bmiHeader.biHeight = -static_cast<LONG>(nextHeight);
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* nextPixels = nullptr;
        HBITMAP nextBitmap = CreateDIBSection(nextDc, &info, DIB_RGB_COLORS,
            &nextPixels, nullptr, 0);
        HGDIOBJ old = nextBitmap ? SelectObject(nextDc, nextBitmap) : nullptr;
        if (!nextBitmap || !nextPixels || !old || old == HGDI_ERROR) {
            DeleteDC(nextDc);
            if (nextBitmap) DeleteObject(nextBitmap);
            return E_OUTOFMEMORY;
        }
        SetLayout(nextDc, LAYOUT_BITMAPORIENTATIONPRESERVED);
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        dc = nextDc;
        bitmap = nextBitmap;
        pixels = static_cast<BYTE*>(nextPixels);
        width = nextWidth;
        height = nextHeight;
        return S_OK;
    }
    ~ShellTextRaster() { Reset(); }
};

struct BackgroundSampleBuffer {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    RGBQUAD* bits = nullptr;
    LONG width = 0;

    BackgroundSampleBuffer() = default;
    BackgroundSampleBuffer(const BackgroundSampleBuffer&) = delete;
    BackgroundSampleBuffer& operator=(const BackgroundSampleBuffer&) = delete;
    ~BackgroundSampleBuffer() { Reset(); }

    void Reset()
    {
        if (dc) {
            SelectObject(dc, previous);
            DeleteDC(dc);
        }
        if (bitmap) DeleteObject(bitmap);
        dc = nullptr;
        bitmap = nullptr;
        previous = nullptr;
        bits = nullptr;
        width = 0;
    }

    bool Ensure(HDC reference, LONG neededWidth)
    {
        if (dc && neededWidth <= width)
            return true;
        Reset();
        const LONG nextWidth = std::max<LONG>(neededWidth, 256);
        BITMAPINFO info = {};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), nextWidth, -2, 1, 32, BI_RGB};
        void* nextBits = nullptr;
        bitmap = CreateDIBSection(reference, &info, DIB_RGB_COLORS, &nextBits, nullptr, 0);
        dc = bitmap ? CreateCompatibleDC(reference) : nullptr;
        if (!dc) {
            Reset();
            return false;
        }
        previous = SelectObject(dc, bitmap);
        bits = static_cast<RGBQUAD*>(nextBits);
        width = nextWidth;
        return true;
    }
};

struct D2DThreadCache
{
    ID2D1DCRenderTarget* renderTarget = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    ID2D1RenderTarget* brushTarget = nullptr;
    // Thread-affine raster target and DIB; no HWND or paint coordinates.
    ShellTextRaster shellTextRaster;
    BackgroundSampleBuffer backgroundSample;

    // Named brush sets for paint functions that need several distinct
    // brushes alive at once (not just the single generic one above). Held
    // here -- instead of their own thread_local statics -- so a mod unload
    // while some other thread is still alive doesn't leave that thread's
    // eventual thread-exit cleanup pointing at a ComPtr destructor inside an
    // already-unmapped module: FlsFree (see D2DThreadCachesClear) walks
    // every thread's cache and releases it synchronously, right now, while
    // the module is still loaded, rather than waiting on each thread's own
    // exit timing. Same underlying class of bug as the "no global
    // value-type std::thread" case in the Windhawk skill, just reached via
    // thread_local destructor registration instead of an atexit table.
    // Both are tied to `renderTarget`'s identity, so they're invalidated
    // for free whenever CreateBoundD2DRenderTarget recreates a stale RT --
    // Reset() below clears everything in this struct together.
    ID2D1SolidColorBrush* rgDivPillBrush     = nullptr; // RegeditSection divider drag accent
    ID2D1SolidColorBrush* rgDivOutlineBrush  = nullptr;
    // Edit-border focus/rest line clip mask (PaintControlBorder). Tied to
    // renderTarget's identity the same way brush/brushTarget above are --
    // an ID2D1Layer isn't valid across a render target it wasn't created
    // from, and this cache is per-thread, so two threads painting at once
    // never share the same layer or fight over Reset()/Attach().
    ID2D1Layer* editBorderLineLayer = nullptr;
    ID2D1RenderTarget* editBorderLineLayerRT = nullptr; // identity check only

    // Animated Home glyph door cutout for HDC-backed render targets. The
    // DComp device context owns its layer in PillDComp instead.
    ID2D1Layer* homeDoorMaskLayer = nullptr;
    ID2D1RenderTarget* homeDoorMaskLayerRT = nullptr; // identity check only

    // Menu hover overlay brush (GetMenuHoverBrush), tied to the render
    // target it was made from.
    ID2D1SolidColorBrush* menuHoverBrush = nullptr;
    ID2D1DCRenderTarget* menuHoverBrushRT = nullptr; // identity check only

    // Heap state that would otherwise sit in a thread_local past unload.
    // Not part of Reset(): unrelated to the render target.
    std::wstring themeClassScratch;              // GetCachedThemeClass
    std::vector<BlendScaleColumn> blendScaleColumns; // BlendRowsOverScaled

    // Rounded ListView/TreeView tiles contain thread-affine memory DCs. Keep
    // them in the same FLS-owned cache instead of sharing HDCs between
    // Explorer UI threads. The bounded map can retain simultaneous DPI/theme
    // variants without one monitor continuously evicting another's tile.
    std::unordered_map<RoundedSelectionTileKey, RoundedSelectionTile,
        RoundedSelectionTileKeyHash> roundedSelectionTiles;
    uint32_t roundedSelectionGeneration = UINT32_MAX;
    uint64_t roundedSelectionUseCounter = 0;

    // Nav-pane pill slice and chevron render targets, with the pill's
    // brushes. Per thread because every Explorer window paints on its own
    // UI thread, and a DC render target can't be bound by one thread while
    // another draws through it. Not part of Reset(): a paint that holds
    // one of these may reach CreateBoundD2DRenderTarget midway.
    ID2D1DCRenderTarget* pillRT = nullptr;
    ID2D1DCRenderTarget* glyphRT = nullptr;
    ID2D1SolidColorBrush* pillSliceBrush = nullptr;
    ID2D1DCRenderTarget*  pillSliceBrushRT = nullptr;
    D2D1_COLOR_F          pillSliceBrushClr = {};
    ID2D1SolidColorBrush* pillSliceDropBrush = nullptr;
    ID2D1DCRenderTarget*  pillSliceDropBrushRT = nullptr;
    D2D1_COLOR_F          pillSliceDropBrushClr = {};
    ID2D1GradientStopCollection* pillSliceGradStops = nullptr;
    ID2D1LinearGradientBrush*    pillSliceGradBrush = nullptr;
    ID2D1DCRenderTarget*         pillSliceGradRT = nullptr;
    COLORREF                     pillSliceGradBaseClr = 0;
    COLORREF                     pillSliceGradIndClr = 0;

    void ReleasePillGlyph()
    {
        if (pillSliceBrush) { pillSliceBrush->Release(); pillSliceBrush = nullptr; }
        pillSliceBrushRT = nullptr;
        if (pillSliceDropBrush) { pillSliceDropBrush->Release(); pillSliceDropBrush = nullptr; }
        pillSliceDropBrushRT = nullptr;
        if (pillSliceGradBrush) { pillSliceGradBrush->Release(); pillSliceGradBrush = nullptr; }
        if (pillSliceGradStops) { pillSliceGradStops->Release(); pillSliceGradStops = nullptr; }
        pillSliceGradRT = nullptr;
        if (pillRT) { pillRT->Release(); pillRT = nullptr; }
        if (glyphRT) { glyphRT->Release(); glyphRT = nullptr; }
    }

    void ResetRoundedSelectionTiles()
    {
        roundedSelectionTiles.clear();
        roundedSelectionGeneration = UINT32_MAX;
        roundedSelectionUseCounter = 0;
    }

    void Reset()
    {
        ResetRoundedSelectionTiles();
        if (brush) { brush->Release(); brush = nullptr; }
        brushTarget = nullptr;
        if (renderTarget) { renderTarget->Release(); renderTarget = nullptr; }

        if (rgDivPillBrush)     { rgDivPillBrush->Release();     rgDivPillBrush = nullptr; }
        if (rgDivOutlineBrush)  { rgDivOutlineBrush->Release();  rgDivOutlineBrush = nullptr; }
        if (editBorderLineLayer) { editBorderLineLayer->Release(); editBorderLineLayer = nullptr; }
        editBorderLineLayerRT = nullptr;
        if (homeDoorMaskLayer) { homeDoorMaskLayer->Release(); homeDoorMaskLayer = nullptr; }
        homeDoorMaskLayerRT = nullptr;
        if (menuHoverBrush) { menuHoverBrush->Release(); menuHoverBrush = nullptr; }
        menuHoverBrushRT = nullptr;
    }

    ~D2DThreadCache() { Reset(); ReleasePillGlyph(); }
};

static std::atomic<DWORD> g_d2dThreadCacheFls{FLS_OUT_OF_INDEXES};
static std::atomic<bool> g_d2dThreadCacheDisabled{false};
static INIT_ONCE g_d2dThreadCacheInitOnce = INIT_ONCE_STATIC_INIT;

static bool ProcessShutdownInProgress()
{
    using RtlDllShutdownInProgress_t = BOOLEAN(NTAPI*)();
    static const auto shutdownInProgress = reinterpret_cast<RtlDllShutdownInProgress_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlDllShutdownInProgress"));
    return shutdownInProgress && shutdownInProgress();
}

static void CALLBACK D2DThreadCacheCleanup(void* value)
{
    // At process exit the cache is left to the system: releasing the WIC
    // bitmap target makes WARP flush through the thread pool, which fails
    // fast once the pool is torn down. FlsFree on mod unload still releases
    // everything here.
    if (ProcessShutdownInProgress())
        return;
    delete static_cast<D2DThreadCache*>(value);
}

static BOOL CALLBACK D2DThreadCachesInitOnce(PINIT_ONCE, PVOID, PVOID*)
{
    DWORD index = FlsAlloc(D2DThreadCacheCleanup);
    if (index != FLS_OUT_OF_INDEXES)
        g_d2dThreadCacheFls.store(index, std::memory_order_release);
    return TRUE;
}

static bool D2DThreadCachesInit()
{
    if (g_d2dThreadCacheDisabled.load(std::memory_order_acquire))
        return false;
    InitOnceExecuteOnce(&g_d2dThreadCacheInitOnce,
        D2DThreadCachesInitOnce, nullptr, nullptr);
    return g_d2dThreadCacheFls.load(std::memory_order_acquire) !=
        FLS_OUT_OF_INDEXES;
}

static D2DThreadCache* D2DGetThreadCache(bool create = true)
{
    if (g_d2dThreadCacheDisabled.load(std::memory_order_acquire))
        return nullptr;
    if (!D2DThreadCachesInit())
        return nullptr;
    DWORD index = g_d2dThreadCacheFls.load(std::memory_order_acquire);
    if (index == FLS_OUT_OF_INDEXES)
        return nullptr;
    auto* cache = static_cast<D2DThreadCache*>(FlsGetValue(index));
    if (!cache && create) {
        cache = new (std::nothrow) D2DThreadCache{};
        if (!cache || !FlsSetValue(index, cache)) {
            delete cache;
            return nullptr;
        }
    }
    return cache;
}

static bool D2DThreadCachesClear()
{
    g_d2dThreadCacheDisabled.store(true, std::memory_order_release);
    const DWORD index = g_d2dThreadCacheFls.load(std::memory_order_acquire);
    if (index == FLS_OUT_OF_INDEXES)
        return true;

    // FlsFree only documents failure for an invalid index -- ours is a
    // private static written once by a successful FlsAlloc and never touched
    // elsewhere, so a failure here means real process-state corruption, not a
    // transient condition a retry (bounded or not) would clear. Deliberately
    // does not hold a module reference or pin the module on failure either:
    // per m417z (Windhawk's author), Windhawk expects the module to actually
    // unload once Wh_ModUninit returns, and both a leaked LoadLibrary/
    // GetModuleHandleEx reference and an explicit pin equally violate that --
    // the module never truly unloading is the same problem either way, just
    // via a "supported" mechanism instead of an unsupported one. If this ever
    // fires, the log below is the honest signal: something is already wrong
    // with the process, and artificially keeping this DLL resident doesn't
    // fix that.
    DWORD error = ERROR_SUCCESS;
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (FlsFree(index)) {
            g_d2dThreadCacheFls.store(
                FLS_OUT_OF_INDEXES, std::memory_order_release);
            return true;
        }
        error = GetLastError();
        SwitchToThread();
    }

    Wh_Log(L"D2D FLS cleanup failed error=%lu", error);
    return false;
}

static void CachedTlsRTRecreate()
{
    if (D2DThreadCache* cache = D2DGetThreadCache(false))
        cache->Reset();
}

static HRESULT CreateBoundD2DRenderTarget(HDC hdc, LPCRECT pRect,
    ID2D1Factory1* pFactory, ID2D1DCRenderTarget** ppRT)
{
    if (!pFactory || !ppRT) return E_INVALIDARG;

    D2DThreadCache* cache = D2DGetThreadCache();

    // Try to reuse cached RT
    if (cache && cache->renderTarget) {
        RECT rc = *pRect;
        HRESULT hr = cache->renderTarget->BindDC(hdc, &rc);
        if (SUCCEEDED(hr)) {
            cache->renderTarget->AddRef(); // caller's ComPtr will Release
            *ppRT = cache->renderTarget;
            return S_OK;
        }
        // BindDC failed (stale RT) — recreate
        cache->Reset();
    }

    // Create new RT
    FPUGuard fpu;
    D2D1_RENDER_TARGET_PROPERTIES rtP = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.f, 96.f,
        D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE, D2D1_FEATURE_LEVEL_DEFAULT);
    ID2D1DCRenderTarget* pRT = nullptr;
    HRESULT hr = pFactory->CreateDCRenderTarget(&rtP, &pRT);
    if (FAILED(hr)) return hr;
    RECT rc = *pRect;
    hr = pRT->BindDC(hdc, &rc);
    if (FAILED(hr)) { pRT->Release(); return hr; }

    // Cache for future calls (AddRef for cache). If the per-thread allocation
    // failed, the caller still owns and can use this one-shot render target.
    if (cache) {
        cache->renderTarget = pRT;
        cache->renderTarget->AddRef();
    }
    // Caller gets ownership of one ref
    *ppRT = pRT;
    return S_OK;
}

static ID2D1SolidColorBrush* GetCachedSolidBrush(ID2D1RenderTarget* rt, const D2D1_COLOR_F& clr)
{
    D2DThreadCache* cache = D2DGetThreadCache();
    if (!cache)
        return nullptr;
    if (cache->brush && cache->brushTarget == rt) {
        cache->brush->SetColor(clr);
        return cache->brush;
    }
    if (cache->brush) {
        cache->brush->Release();
        cache->brush = nullptr;
        cache->brushTarget = nullptr;
    }
    ID2D1SolidColorBrush* raw = nullptr;
    if (FAILED(rt->CreateSolidColorBrush(clr, &raw)) || !raw) return nullptr;
    cache->brush = raw;
    cache->brushTarget = rt;
    return raw;
}


static const DOUBLE PILL_LISTVIEW_SCALE_DUR   = 0.167;
static const DOUBLE PILL_LISTVIEW_OPACITY_DUR = 0.083;

struct PillTransitionSnapshot {
    UINT_PTR generation = 0;
    DOUBLE startTime = 0.0;
    LPARAM prevItem = 0;
    LPARAM curItem = 0;
    int prevTop = 0;
    int curTop = 0;
    int itemH = 32;
    int style = 1;
    int blindKind = 0;
    int prevIndentPx = 0;
    int curIndentPx = 0;
    float scale = 1.0f;
    bool useGradient = false;
    bool noClip = false;
    bool useDComp = false;
    bool deferDCompPreparation = false;
    DOUBLE holdDuration = 0.0;
    float outgoingScale = 1.0f;
    float outgoingStartOpacity = 1.0f;
    float incomingStartScale = 0.0f;
    float incomingStartOpacity = 0.0f;
};

static FLOAT EaseOutCubic(DOUBLE t)
{
    if (t <= 0.0) return 0.0f;
    if (t >= 1.0) return 1.0f;
    DOUBLE inv = 1.0 - t;
    return (FLOAT)(1.0 - inv * inv * inv);
}

static FLOAT PillCubicBezierEase(
    DOUBLE t, FLOAT x1, FLOAT y1, FLOAT x2, FLOAT y2)
{
    t = std::clamp(t, 0.0, 1.0);
    auto sample = [](DOUBLE u, DOUBLE p1, DOUBLE p2) {
        DOUBLE inv = 1.0 - u;
        return 3.0 * inv * inv * u * p1 +
               3.0 * inv * u * u * p2 + u * u * u;
    };

    DOUBLE lo = 0.0;
    DOUBLE hi = 1.0;
    for (int i = 0; i < 14; ++i) {
        DOUBLE u = (lo + hi) * 0.5;
        if (sample(u, x1, x2) < t)
            lo = u;
        else
            hi = u;
    }
    return (FLOAT)sample((lo + hi) * 0.5, y1, y2);
}

struct PillListViewIndicatorState {
    float outgoingScale = 1.0f;
    float outgoingOpacity = 1.0f;
    float incomingScale = 0.0f;
    float incomingOpacity = 0.0f;
};

static PillListViewIndicatorState PillSampleListViewIndicator(
    const PillTransitionSnapshot& snap, DOUBLE motionElapsed)
{
    const DOUBLE opacityDuration = (std::max)(
        0.001, PILL_LISTVIEW_OPACITY_DUR - snap.holdDuration);
    const DOUBLE scaleDuration = (std::max)(
        0.001, PILL_LISTVIEW_SCALE_DUR - snap.holdDuration);
    const DOUBLE opacityT = std::clamp(
        motionElapsed / opacityDuration, 0.0, 1.0);
    const DOUBLE scaleT = std::clamp(
        motionElapsed / scaleDuration, 0.0, 1.0);
    const float scaleEase = snap.incomingStartScale > 0.001f
        ? PillCubicBezierEase(scaleT, 0.0f, 0.0f, 0.0f, 1.0f)
        : PillCubicBezierEase(scaleT, 0.167f, 0.167f, 0.0f, 1.0f);

    PillListViewIndicatorState state;
    state.outgoingScale = snap.outgoingScale;
    state.outgoingOpacity = snap.outgoingStartOpacity *
        (1.0f - (float)opacityT);
    state.incomingScale = snap.incomingStartScale +
        (1.0f - snap.incomingStartScale) * scaleEase;
    state.incomingOpacity = snap.incomingStartOpacity +
        (1.0f - snap.incomingStartOpacity) * (float)opacityT;
    return state;
}

static constexpr DWORD kGlyphAnimDurationMs = 160;

static float GlyphChevronAngleAt(
    float startAngle, float targetAngle, DWORD startTick, DWORD now)
{
    if (!startTick || startAngle == targetAngle)
        return targetAngle;

    DOUBLE t = (DOUBLE)(now - startTick) / (DOUBLE)kGlyphAnimDurationMs;
    if (t >= 1.0)
        return targetAngle;
    return startAngle + (targetAngle - startAngle) * EaseOutCubic(t);
}

static const wchar_t* g_glyphFontName = L"Segoe Fluent Icons";

static bool DrawGlyphDW(HDC hdc, const RECT& rc, COLORREF cr, const wchar_t* glyph, int size, float extraScale, float rotationDegrees);
static void GlyphDWriteCacheClear();

static void ConvertPremultipliedDibToStraightAlpha(void* bits, int width, int height)
{
    if (!bits || width <= 0 || height <= 0)
        return;

    BYTE* px = static_cast<BYTE*>(bits);
    const int count = width * height;
    for (int p = 0; p < count; ++p) {
        const BYTE a = px[3];
        if (a > 0 && a < 255) {
            px[0] = static_cast<BYTE>(std::min(255u, (static_cast<unsigned>(px[0]) * 255u + a / 2u) / a));
            px[1] = static_cast<BYTE>(std::min(255u, (static_cast<unsigned>(px[1]) * 255u + a / 2u) / a));
            px[2] = static_cast<BYTE>(std::min(255u, (static_cast<unsigned>(px[2]) * 255u + a / 2u) / a));
        }
        px += 4;
    }
}

static HBITMAP CreateAlphaZeroMaskBitmap(int width, int height, const void* bits)
{
    if (!bits || width <= 0 || height <= 0)
        return nullptr;

    const DWORD maskStride = ((static_cast<DWORD>(width) + 15) / 16) * 2;
    std::vector<BYTE> maskBits(maskStride * static_cast<DWORD>(height), 0);
    const BYTE* src = static_cast<const BYTE*>(bits);
    const size_t srcStride = static_cast<size_t>(width) * 4;
    for (int y = 0; y < height; ++y) {
        const BYTE* row = src + static_cast<size_t>(y) * srcStride;
        BYTE* maskRow = maskBits.data() + static_cast<size_t>(y) * maskStride;
        for (int x = 0; x < width; ++x) {
            if (row[x * 4 + 3] == 0)
                maskRow[x / 8] |= static_cast<BYTE>(0x80 >> (x & 7));
        }
    }

    return CreateBitmap(width, height, 1, 1, maskBits.data());
}

static bool DrawGlyphDW(HDC hdc, const RECT& rc, COLORREF cr, const wchar_t* glyph, int size, float extraScale = 1.0f, float rotationDegrees = 0.0f);

static const wchar_t GLYPH_THISPC[]    = L"\uE7F4";

static const wchar_t GLYPH_DOWNLOADS[] = L"\uE896";

static const wchar_t GLYPH_FOLDER[]    = L"\uE8B7";

static bool IsClassName(HWND hwnd, LPCWSTR className)
{
    if (!hwnd || !className)
        return false;

    wchar_t cls[64] = {};
    return GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
           _wcsicmp(cls, className) == 0;
}

static COLORREF MicaPaneLiftColor(bool dark)
{
    const BYTE level = dark ? 0x07 : 0x06;
    return RGB(level, level, level);
}

// What the Mica card and its header are written as: WinUI's
// LayerFillColorDefault (#4C3A3A3A dark / #80FFFFFF light) and
// LayerOnMicaBaseAltFillColorDefault (#733A3A3A / #B3FFFFFF), premultiplied,
// for DWM to compose over the backdrop. The lift colors above are only the
// controls' own GDI fills, alpha 0, which a floating-point composition (HDR,
// auto color management) drops; RgFillRect_hook rewrites them.
static DWORD RgMicaPanePixel(bool dark)
{
    return dark ? 0x4C111111u : 0x80808080u;
}

static DWORD RgMicaSecondaryPixel(bool dark)
{
    return dark ? 0x731A1A1Au : 0xB3B3B3B3u;
}

static bool DrawChevronGlyphOnRT(ID2D1RenderTarget* pRT, const wchar_t* glyph,
    float fw, float fh, float cx, float cy, float angleDeg,
    ID2D1SolidColorBrush* brush, int fontSizePx);

static bool RgIsValuesList(HWND hwnd);

static void WriteExplorerMicaPixels(HDC hdc, const RECT& rect, DWORD bgra);

static void BlendPremultipliedPixels(HDC hdc, const RECT& rect, DWORD bgra);

static void StretchPremultipliedPixel(HDC hdc, const RECT& rect, DWORD bgra,
    bool blend)
{
    if (!hdc || rect.right <= rect.left || rect.bottom <= rect.top)
        return;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = 1;
    bi.bmiHeader.biHeight = 1;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp)
        return;
    if (bits)
        *static_cast<DWORD*>(bits) = bgra;
    if (HDC mem = CreateCompatibleDC(hdc)) {
        HGDIOBJ old = SelectObject(mem, bmp);
        const int w = rect.right - rect.left, h = rect.bottom - rect.top;
        if (blend) {
            const BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
            AlphaBlend(hdc, rect.left, rect.top, w, h, mem, 0, 0, 1, 1, bf);
        } else {
            StretchBlt(hdc, rect.left, rect.top, w, h, mem, 0, 0, 1, 1, SRCCOPY);
        }
        SelectObject(mem, old);
        DeleteDC(mem);
    }
    DeleteObject(bmp);
}

static void WriteExplorerMicaPixels(HDC hdc, const RECT& line, DWORD bgra)
{
    StretchPremultipliedPixel(hdc, line, bgra, false);
}

static void BlendPremultipliedPixels(HDC hdc, const RECT& rect, DWORD bgra)
{
    StretchPremultipliedPixel(hdc, rect, bgra, true);
}

static UINT_PTR TreePressedHoldTimerId();
static void TreePressedHoldBegin(HWND hwnd, LPARAM lParam);
static void TreePressedHoldCommit(HWND hwnd, LPARAM lParam);

static void TreePressedHoldReset(HWND hwnd, bool invalidate);
static void TreePressedHoldCancelVisible(HWND hwnd, bool invalidate);
static void TreePressedHoldInvalidateItem(HWND hwnd, HTREEITEM item);
static void TreePressedHoldTimerTick(HWND hwnd);

static Microsoft::WRL::ComPtr<IDWriteTextFormat> GlyphDWFormatEnsure(int size);

static constexpr const wchar_t* kChevronGlyphRight      = L"";

static constexpr int kTreeViewChevronGlyphDip = 9;

static bool DrawGlyphDWAlpha(HDC hdc, const RECT& rc, D2D1_COLOR_F color,
    const wchar_t* glyph, int fontSizePx, float offsetY)
{
    if (!hdc || !glyph || !*glyph || !g_d2dFactory)
        return false;
    const int w = rc.right - rc.left;
    const int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0)
        return false;
    auto fmt = GlyphDWFormatEnsure(fontSizePx);
    if (!fmt)
        return false;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib)
        return false;
    HDC mem = CreateCompatibleDC(hdc);
    if (!mem) {
        DeleteObject(dib);
        return false;
    }
    HGDIOBJ old = SelectObject(mem, dib);
    bool drawn = false;
    {
        FPUGuard fpu;
        Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
        const RECT full = { 0, 0, w, h };
        if (SUCCEEDED(CreateBoundD2DRenderTarget(mem, &full, g_d2dFactory, &rt))) {
            rt->BeginDraw();
            if (ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(), color)) {
                rt->SetTransform(D2D1::Matrix3x2F::Translation(0.f, offsetY));
                rt->DrawTextW(glyph, (UINT32)wcslen(glyph), fmt.Get(),
                    D2D1::RectF(0.f, 0.f, (float)w, (float)h), brush);
                rt->SetTransform(D2D1::Matrix3x2F::Identity());
            }
            const HRESULT hr = rt->EndDraw();
            if (hr == D2DERR_RECREATE_TARGET) {
                rt.Reset();
                CachedTlsRTRecreate();
            }
            drawn = SUCCEEDED(hr);
        }
    }
    if (drawn) {
        const BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
        drawn = AlphaBlend(hdc, rc.left, rc.top, w, h, mem, 0, 0, w, h, bf) != FALSE;
    }
    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject(dib);
    return drawn;
}

static bool DrawChevronGlyphOnRT(ID2D1RenderTarget* pRT, const wchar_t* glyph,
    float fw, float fh, float cx, float cy, float angleDeg,
    ID2D1SolidColorBrush* brush, int fontSizePx)
{
    auto fmt = GlyphDWFormatEnsure(fontSizePx);
    if (!fmt)
        return false;
    if (angleDeg != 0.f)
        pRT->SetTransform(D2D1::Matrix3x2F::Rotation(angleDeg, D2D1::Point2F(cx, cy)));
    // Centered on (cx,cy) rather than the fixed [0,0,fw,fh]: with cx==fw/2
    // and cy==fh/2 this is identical to centering on the cell, but it also
    // lets a caller-supplied cy offset actually move the glyph, instead of
    // (cx,cy) only ever acting as a rotation pivot at rest.
    const float halfW = fw * 0.5f, halfH = fh * 0.5f;
    pRT->DrawTextW(glyph, (UINT32)wcslen(glyph), fmt.Get(),
        D2D1::RectF(cx - halfW, cy - halfH, cx + halfW, cy + halfH), brush);
    if (angleDeg != 0.f)
        pRT->SetTransform(D2D1::Matrix3x2F::Identity());
    return true;
}

static thread_local bool g_glowEntry = false;      // DrawTextWithGlow re-entrancy guard

static Microsoft::WRL::ComPtr<IDWriteTextFormat> CreateSegoeVariableAwareTextFormat(
    IDWriteFactory* factory, const wchar_t* const* names, size_t nameCount,
    DWRITE_FONT_WEIGHT weight, float size, UINT dpi, bool italic = false)
{
    if (!factory || !names || nameCount == 0) return {};

    // Segoe UI Variable has no italic axis -- the axis path below only
    // applies to upright text; italic falls through to the legacy loop.
    if (!italic && names[0] && wcsstr(names[0], L"Segoe UI Variable") == names[0]) {
        Microsoft::WRL::ComPtr<IDWriteFactory6> factory6;
        if (SUCCEEDED(factory->QueryInterface(IID_PPV_ARGS(&factory6)))) {
            // opsz is in points, a DPI-independent unit -- `size` is a
            // device-pixel value at the CURRENT monitor DPI (this file's
            // render targets are declared at a fixed 96 DPI, so DIP==pixel
            // for them, but that's a render-target convention, not a claim
            // that `size` itself is DPI-independent). Converting with a
            // hardcoded /96 only produces the true nominal point size at
            // exactly 100% DPI; at any other DPI it scales `size` by the
            // DPI factor first, so the conversion needs to divide that back
            // out again with the real, current `dpi` -- otherwise opsz comes
            // out inflated at higher DPIs (selecting a more compact optical
            // style than the nominal size actually calls for) and the same
            // font ends up a different width per character at different
            // DPIs for the same nominal size. Clamped to Segoe UI Variable's
            // own documented optical-size range (8-36pt).
            const float opsz = std::clamp(size * 72.0f / (float)(dpi ? dpi : 96), 8.0f, 36.0f);
            DWRITE_FONT_AXIS_VALUE axisValues[] = {
                { DWRITE_FONT_AXIS_TAG_WEIGHT, (float)weight },
                { DWRITE_FONT_AXIS_TAG_OPTICAL_SIZE, opsz },
            };
            Microsoft::WRL::ComPtr<IDWriteTextFormat3> fmt3;
            if (SUCCEEDED(factory6->CreateTextFormat(L"Segoe UI Variable", nullptr,
                    axisValues, ARRAYSIZE(axisValues), size, L"", &fmt3)) && fmt3)
                return fmt3;
        }
    }

    const DWRITE_FONT_STYLE style = italic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL;
    Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    for (size_t i = 0; i < nameCount; ++i) {
        if (names[i] && SUCCEEDED(factory->CreateTextFormat(names[i], nullptr, weight,
                style, DWRITE_FONT_STRETCH_NORMAL, size, L"", &fmt)) && fmt)
            break;
    }
    return fmt;
}

class DWriteTextFormatCache {
public:
    // dpi is the actual current monitor DPI for whatever hdc this format
    // will be drawn on -- needed by CreateSegoeVariableAwareTextFormat's
    // optical-size axis calculation (see its own comment), and part of the
    // cache key since the same lf/dtFlags at a different DPI now resolves to
    // a genuinely different format (different opsz for the same nominal size).
    Microsoft::WRL::ComPtr<IDWriteTextFormat> Ensure(IDWriteFactory* factory,
        const LOGFONTW& lf, UINT dtFlags, UINT dpi, float sizeOverride = 0.0f)
    {
        if (!factory) return {};
        const float size = sizeOverride > 0.0f
            ? sizeOverride : static_cast<float>(std::abs(lf.lfHeight));
        if (size <= 0.f) return {};

        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& e : entries_) {
            if (e.size == size && e.weight == lf.lfWeight &&
                e.italic == (lf.lfItalic != 0) && e.flags == dtFlags &&
                e.dpi == dpi && wcscmp(e.face, lf.lfFaceName) == 0)
                return e.fmt;
        }

        const wchar_t* names[] = { lf.lfFaceName };
        Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt = CreateSegoeVariableAwareTextFormat(
            factory, names, 1, (DWRITE_FONT_WEIGHT)lf.lfWeight, size, dpi, lf.lfItalic != 0);
        if (!fmt)
            return {};
        fmt->SetTextAlignment((dtFlags & DT_CENTER) ? DWRITE_TEXT_ALIGNMENT_CENTER :
            (dtFlags & DT_RIGHT) ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
        fmt->SetParagraphAlignment((dtFlags & DT_VCENTER) ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER :
            (dtFlags & DT_BOTTOM) ? DWRITE_PARAGRAPH_ALIGNMENT_FAR : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        // GDI's DrawText wraps by default and only goes single-line when the
        // caller explicitly asks for it (DT_SINGLELINE) -- a hardcoded
        // NO_WRAP here forced multi-line captions (e.g. a checkbox label
        // that legitimately wraps in native GDI) onto one line instead,
        // overflowing/clipping at the right edge no matter how wide the
        // rect was grown, since the real fix is height (more lines), not
        // width.
        fmt->SetWordWrapping((dtFlags & DT_SINGLELINE)
            ? DWRITE_WORD_WRAPPING_NO_WRAP : DWRITE_WORD_WRAPPING_WRAP);
        if (dtFlags & DT_END_ELLIPSIS) {
            Microsoft::WRL::ComPtr<IDWriteInlineObject> ellipsis;
            if (SUCCEEDED(factory->CreateEllipsisTrimmingSign(fmt.Get(), &ellipsis))) {
                DWRITE_TRIMMING trimming = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                fmt->SetTrimming(&trimming, ellipsis.Get());
            }
        }

        if (entries_.size() >= kMaxEntries)
            entries_.erase(entries_.begin());
        Entry e;
        wcsncpy_s(e.face, lf.lfFaceName, _TRUNCATE);
        e.size = size;
        e.weight = lf.lfWeight;
        e.italic = (lf.lfItalic != 0);
        e.flags = dtFlags;
        e.dpi = dpi;
        e.fmt = fmt;
        entries_.push_back(std::move(e));
        return fmt;
    }

    void Clear()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        entries_.clear();
    }

private:
    struct Entry {
        wchar_t face[LF_FACESIZE] = {};
        float size = 0;
        LONG weight = 0;
        bool italic = false;
        UINT flags = 0;
        UINT dpi = 0;
        Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    };
    static constexpr size_t kMaxEntries = 8;
    std::mutex mutex_;
    std::vector<Entry> entries_;
};

static std::mutex g_winUiTextDwMutex;
static Microsoft::WRL::ComPtr<IDWriteFactory> g_winUiTextDwFactory;
static Microsoft::WRL::ComPtr<IDWriteTypography> g_taskManagerTabularTypography;
static DWriteTextFormatCache g_winUiTextDwFormatCache;
static std::atomic<uint64_t> g_shellTextRasterGeneration{1};

struct DesktopTextFontMetrics {
    wchar_t family[LF_FACESIZE] = {};
    UINT16 unitsPerEm = 0;
    INT16 averageWidth = 0;
    bool attempted = false;
};

static DesktopTextFontMetrics g_desktopTextFontMetrics;

static void WinUiTextDWriteCacheClear()
{
    std::lock_guard<std::mutex> lock(g_winUiTextDwMutex);
    g_taskManagerTabularTypography.Reset();
    g_winUiTextDwFactory.Reset();
    g_winUiTextDwFormatCache.Clear();
    g_desktopTextFontMetrics = {};
    g_shellTextRasterGeneration.fetch_add(1, std::memory_order_release);
}

static IDWriteFactory* WinUiTextEnsureDWriteFactoryLocked()
{
    if (g_winUiTextDwFactory)
        return g_winUiTextDwFactory.Get();
    IDWriteFactory* raw = nullptr;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
            __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&raw))) || !raw)
        return nullptr;
    g_winUiTextDwFactory.Attach(raw);
    return g_winUiTextDwFactory.Get();
}

static std::wstring StripMnemonicPrefix(LPCWSTR text, int cch, UINT dtFlags, size_t* outAccelPos)
{
    *outAccelPos = SIZE_MAX;
    std::wstring out;
    if (!text || cch <= 0)
        return out;
    if (dtFlags & DT_NOPREFIX) {
        out.assign(text, (size_t)cch);
        return out;
    }
    out.reserve((size_t)cch);
    bool foundAccel = false;
    for (int i = 0; i < cch; ++i) {
        if (text[i] == L'&' && i + 1 < cch) {
            if (text[i + 1] == L'&') {
                out.push_back(L'&');
                ++i;
                continue;
            }
            if (!foundAccel) {
                *outAccelPos = out.size();
                foundAccel = true;
            }
            continue;
        }
        out.push_back(text[i]);
    }
    return out;
}

static void DrawMnemonicAwareText(ID2D1RenderTarget* rt, IDWriteFactory* factory,
    IDWriteTextFormat* fmt, const std::wstring& text, size_t accelPos, UINT dtFlags,
    const D2D1_RECT_F& textRect, ID2D1Brush* brush, float widthScale = 1.0f,
    D2D1_DRAW_TEXT_OPTIONS drawOptions = D2D1_DRAW_TEXT_OPTIONS_CLIP)
{
    const bool needsUnderline = accelPos != SIZE_MAX && !(dtFlags & DT_HIDEPREFIX);
    const bool needsWidthScale = std::abs(widthScale - 1.0f) > 0.0001f;
    if ((needsUnderline || needsWidthScale) && factory) {
        const float physicalWidth = textRect.right - textRect.left;
        const float layoutWidth = needsWidthScale && widthScale > 0.0f
            ? physicalWidth / widthScale
            : physicalWidth;
        Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
        if (SUCCEEDED(factory->CreateTextLayout(text.c_str(), (UINT32)text.size(), fmt,
                layoutWidth, textRect.bottom - textRect.top, &layout)) && layout) {
            if (needsUnderline) {
                DWRITE_TEXT_RANGE range = { (UINT32)accelPos, 1 };
                layout->SetUnderline(TRUE, range);
            }

            D2D1_MATRIX_3X2_F oldTransform = {};
            if (needsWidthScale) {
                rt->GetTransform(&oldTransform);
                rt->SetTransform(D2D1::Matrix3x2F::Scale(
                    D2D1::SizeF(widthScale, 1.0f),
                    D2D1::Point2F(textRect.left, textRect.top)) *
                    oldTransform);
            }
            rt->DrawTextLayout(D2D1::Point2F(textRect.left, textRect.top), layout.Get(),
                brush, drawOptions);
            if (needsWidthScale)
                rt->SetTransform(oldTransform);
            return;
        }
    }
    rt->DrawTextW(text.c_str(), (UINT32)text.size(), fmt, textRect, brush,
        drawOptions);
}

static float ComputeWinUiWidthScale(HDC hdc, const LOGFONTW& targetLf)
{
    TEXTMETRICW tmOriginal = {};
    if (!GetTextMetricsW(hdc, &tmOriginal) || tmOriginal.tmAveCharWidth <= 0)
        return 1.0f;

    HFONT targetFont = CreateFontIndirectW(&targetLf);
    if (!targetFont)
        return 1.0f;
    HGDIOBJ oldFont = SelectObject(hdc, targetFont);
    TEXTMETRICW tmTarget = {};
    bool ok = GetTextMetricsW(hdc, &tmTarget) && tmTarget.tmAveCharWidth > 0;
    SelectObject(hdc, oldFont);
    DeleteObject(targetFont);
    if (!ok)
        return 1.0f;

    const float scale = (float)tmOriginal.tmAveCharWidth / (float)tmTarget.tmAveCharWidth;
    const float clamped = std::clamp(scale, 0.7f, 1.3f);

    // Full compensation reads as noticeably smaller than the surrounding
    // native-font text. Blend partway back toward 1.0 -- keeps most of the
    // anti-clipping correction while landing closer to the original visual
    // size. Tune this fraction to trade size vs. safety margin (1.0 = full
    // compensation, 0.0 = no compensation at all).
    constexpr float kWidthScaleStrength = 0.4f;
    return 1.0f - (1.0f - clamped) * kWidthScaleStrength;
}

static bool TryDrawNavigationTextCached(HDC hdc, const RECT& rect,
    const std::wstring& text, size_t accelPos, const LOGFONTW& font,
    COLORREF color, UINT flags, IDWriteFactory* factory, IDWriteTextFormat* format,
    float opacity);

static bool DrawWinUiStyledTextDWrite(HDC hdc, LPCRECT rc, LPCWSTR text, int cch,
    const LOGFONTW& lf, COLORREF color, UINT dtFlags, bool tightWidth = false,
    float sizeOverride = 0.0f, float opacity = 1.0f,
    int horizontalInkPaddingPx = 0, int verticalInkPaddingPx = 0,
    bool navigationGpu = false, int preservedVerticalInkPaddingPx = 0)
{
    if (!g_d2dFactory || !hdc || !rc || !text)
        return false;
    const int textLen = cch >= 0 ? cch : (int)wcslen(text);
    if (textLen <= 0)
        return false;

    // A positive lfHeight is the cell height, not the em size the format
    // takes: convert it the way GDI resolves that font.
    if (sizeOverride <= 0.0f && lf.lfHeight > 0) {
        if (HFONT cellFont = CreateFontIndirectW(&lf)) {
            const HGDIOBJ previous = SelectObject(hdc, cellFont);
            TEXTMETRICW tm = {};
            if (previous && GetTextMetricsW(hdc, &tm) &&
                tm.tmHeight > tm.tmInternalLeading)
                sizeOverride = static_cast<float>(tm.tmHeight - tm.tmInternalLeading);
            if (previous)
                SelectObject(hdc, previous);
            DeleteObject(cellFont);
        }
    }

    Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    Microsoft::WRL::ComPtr<IDWriteFactory> dwFactory;
    {
        std::lock_guard<std::mutex> lock(g_winUiTextDwMutex);
        IDWriteFactory* rawFactory = WinUiTextEnsureDWriteFactoryLocked();
        if (!rawFactory)
            return false;
        dwFactory = rawFactory; // own a ref -- used below, after the lock
        fmt = g_winUiTextDwFormatCache.Ensure(
            rawFactory, lf, dtFlags, DpiForPaintHdc(hdc), sizeOverride);
    }
    if (!fmt)
        return false;

    size_t accelPos = SIZE_MAX;
    std::wstring stripped = StripMnemonicPrefix(text, textLen, dtFlags, &accelPos);

    const int horizontalInkPad = (std::max)(0, horizontalInkPaddingPx);
    const int verticalInkPad = (std::max)({0, verticalInkPaddingPx,
        preservedVerticalInkPaddingPx});
    const bool relaxHdcClip = horizontalInkPad > 0 || verticalInkPaddingPx > 0;
    if (verticalInkPad > 32 || rc->top < LONG_MIN + verticalInkPad ||
        rc->bottom > LONG_MAX - verticalInkPad)
        return false;

    // Only the two navigation-label routes opt in. Every other caller keeps
    // the existing software target, clipping, opacity and mnemonic handling.
    if (navigationGpu && !tightWidth && !relaxHdcClip && !verticalInkPad &&
        TryDrawNavigationTextCached(hdc, *rc, stripped, accelPos, lf, color,
            dtFlags, dwFactory.Get(), fmt.Get(), opacity))
        return true;

    // BindDC observes the HDC clip. Only popup-menu callers that explicitly
    // request extra ink padding may relax a narrower text clip; tabs and every
    // other zero-padding caller retain the native control/update-region clip.
    int saved = 0;
    if (relaxHdcClip) {
        saved = SaveDC(hdc);
        if (!saved)
            return false;
        if (SelectClipRgn(hdc, nullptr) == ERROR) {
            RestoreDC(hdc, saved);
            return false;
        }
    }

    RECT bindRect = *rc;
    bindRect.left -= horizontalInkPad;
    bindRect.top -= verticalInkPad;
    bindRect.right += horizontalInkPad;
    bindRect.bottom += verticalInkPad;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, &bindRect, g_d2dFactory, &rt)) || !rt) {
        if (saved)
            RestoreDC(hdc, saved);
        return false;
    }

    D2D1_COLOR_F d2dColor = {};
    d2dColor.r = GetRValue(color) / 255.0f;
    d2dColor.g = GetGValue(color) / 255.0f;
    d2dColor.b = GetBValue(color) / 255.0f;
    d2dColor.a = std::clamp(opacity, 0.0f, 1.0f);
    ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(), d2dColor);
    if (!brush) {
        if (saved)
            RestoreDC(hdc, saved);
        return false;
    }

    const D2D1_RECT_F textRect = D2D1::RectF(
        (float)horizontalInkPad, (float)verticalInkPad,
        (float)(horizontalInkPad + rc->right - rc->left),
        (float)(verticalInkPad + rc->bottom - rc->top));

    // Substitute glyphs render wider on average than the native font
    // comctl32/the app already measured and wrapped/sized layout around.
    // Only worth compensating for callers whose rect can't just grow to
    // absorb the difference (wrap text sized tightly against sibling
    // controls in a dialog template, or Tab captions sized to the native
    // button width via `tightWidth`) -- every other caller already grows
    // its rect via GrowRectForWinUiText and stays untouched here.
    //
    // Tight single-line captions use exact per-string measurements: only
    // compensate when native GDI says the caption fits (including its
    // one-pixel exclusive-edge tolerance) but DirectWrite says it doesn't.
    // Wrapped labels retain their existing average-font compensation, gated
    // by an actual extra-line overflow. Both avoid shrinking text that
    // already fits instead of guessing from DPI alone.
    const bool wrapText = !(dtFlags & DT_SINGLELINE);
    float widthScale = 1.0f;
    if (tightWidth && !wrapText) {
        const float availableWidth = textRect.right - textRect.left;
        Microsoft::WRL::ComPtr<IDWriteTextLayout> probeLayout;
        if (availableWidth > 0.0f &&
            SUCCEEDED(dwFactory->CreateTextLayout(stripped.c_str(),
                (UINT32)stripped.size(), fmt.Get(), 100000.0f,
                textRect.bottom - textRect.top, &probeLayout)) &&
            probeLayout) {
            DWRITE_TEXT_METRICS metrics = {};
            if (SUCCEEDED(probeLayout->GetMetrics(&metrics))) {
                const float naturalWidth =
                    metrics.widthIncludingTrailingWhitespace;
                SIZE nativeExtent = {};
                if (naturalWidth > availableWidth &&
                    GetTextExtentPoint32W(hdc, stripped.c_str(),
                        static_cast<int>(stripped.size()), &nativeExtent) &&
                    nativeExtent.cx > 0 &&
                    nativeExtent.cx <= static_cast<LONG>(
                        std::floor(availableWidth)) + 1) {
                    const float fittedWidth = std::min(
                        static_cast<float>(nativeExtent.cx),
                        std::max(0.75f, availableWidth - 0.25f));
                    const float exactScale = fittedWidth / naturalWidth;
                    // A larger mismatch indicates a genuinely incompatible
                    // metric/font contract; preserve native ellipsis rather
                    // than visibly crushing the caption.
                    if (exactScale >= 0.75f && exactScale < 1.0f)
                        widthScale = exactScale;
                }
            }
        }
    } else if (wrapText) {
        bool needsCompensation = true;
        Microsoft::WRL::ComPtr<IDWriteTextLayout> probeLayout;
        if (SUCCEEDED(dwFactory->CreateTextLayout(stripped.c_str(), (UINT32)stripped.size(),
                fmt.Get(), textRect.right - textRect.left, 100000.0f,
                &probeLayout)) && probeLayout) {
            DWRITE_TEXT_METRICS metrics = {};
            if (SUCCEEDED(probeLayout->GetMetrics(&metrics)))
                needsCompensation =
                    metrics.height > (textRect.bottom - textRect.top) + 0.5f;
        }
        if (needsCompensation)
            widthScale = std::min(1.0f, ComputeWinUiWidthScale(hdc, lf));
    }

    FPUGuard fpu;
    const D2D1_TEXT_ANTIALIAS_MODE oldTextAntialiasMode =
        rt->GetTextAntialiasMode();
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt->BeginDraw();
    DrawMnemonicAwareText(rt.Get(), dwFactory.Get(), fmt.Get(), stripped, accelPos, dtFlags,
        textRect, brush, widthScale,
        (relaxHdcClip || verticalInkPad > 0)
            ? D2D1_DRAW_TEXT_OPTIONS_NONE
            : D2D1_DRAW_TEXT_OPTIONS_CLIP);
    rt->SetTextAntialiasMode(oldTextAntialiasMode);
    const HRESULT hr = rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET)
        CachedTlsRTRecreate();

    if (saved)
        RestoreDC(hdc, saved);
    return SUCCEEDED(hr);
}

static bool ResolveDesktopTextFontMetricsLocked(IDWriteFactory* factory)
{
    if (g_desktopTextFontMetrics.attempted)
        return g_desktopTextFontMetrics.unitsPerEm != 0;
    g_desktopTextFontMetrics.attempted = true;
    if (!factory)
        return false;

    Microsoft::WRL::ComPtr<IDWriteFontCollection> collection;
    if (FAILED(factory->GetSystemFontCollection(&collection)) || !collection)
        return false;

    constexpr LPCWSTR families[] = {L"Segoe UI Variable Text", L"Segoe UI"};
    for (LPCWSTR familyName : families) {
        UINT32 familyIndex = 0;
        BOOL familyExists = FALSE;
        if (FAILED(collection->FindFamilyName(
                familyName, &familyIndex, &familyExists)) || !familyExists)
            continue;

        Microsoft::WRL::ComPtr<IDWriteFontFamily> family;
        Microsoft::WRL::ComPtr<IDWriteFont> font;
        Microsoft::WRL::ComPtr<IDWriteFontFace> face;
        if (FAILED(collection->GetFontFamily(familyIndex, &family)) || !family ||
            FAILED(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, DWRITE_FONT_STYLE_NORMAL, &font)) || !font ||
            FAILED(font->CreateFontFace(&face)) || !face)
            continue;

        const void* tableData = nullptr;
        UINT32 tableSize = 0;
        void* tableContext = nullptr;
        BOOL tableExists = FALSE;
        HRESULT hr = face->TryGetFontTable(
            DWRITE_MAKE_OPENTYPE_TAG('O', 'S', '/', '2'), &tableData,
            &tableSize, &tableContext, &tableExists);
        if (FAILED(hr) || !tableExists || !tableData)
            continue;

        DWRITE_FONT_METRICS metrics = {};
        face->GetMetrics(&metrics);
        INT16 averageWidth = 0;
        if (tableSize >= 4) {
            const auto* bytes = static_cast<const BYTE*>(tableData);
            averageWidth = static_cast<INT16>(
                (static_cast<UINT16>(bytes[2]) << 8) | bytes[3]);
        }
        face->ReleaseFontTable(tableContext);
        if (!metrics.designUnitsPerEm || averageWidth <= 0)
            continue;

        wcscpy_s(g_desktopTextFontMetrics.family, familyName);
        g_desktopTextFontMetrics.unitsPerEm = metrics.designUnitsPerEm;
        g_desktopTextFontMetrics.averageWidth = averageWidth;
        return true;
    }

    return false;
}

static bool GetCurrent32BppDib(HDC hdc, DIBSECTION* dib)
{
    if (!dib)
        return false;

    HBITMAP bitmap = static_cast<HBITMAP>(GetCurrentObject(hdc, OBJ_BITMAP));
    *dib = {};
    return bitmap && GetObjectW(bitmap, sizeof(*dib), dib) == sizeof(*dib) &&
        dib->dsBm.bmBits && dib->dsBm.bmBitsPixel == 32 &&
        dib->dsBm.bmWidth > 0 && std::abs(dib->dsBm.bmHeight) > 0 &&
        dib->dsBm.bmWidthBytes >= dib->dsBm.bmWidth * 4;
}

static void PrepareCurrentDibShadowMask(HDC hdc, BYTE opacity)
{
    DIBSECTION dib = {};
    if (!GetCurrent32BppDib(hdc, &dib))
        return;

    const LONG width = dib.dsBm.bmWidth;
    const LONG height = std::abs(dib.dsBm.bmHeight);
    auto* row = static_cast<BYTE*>(dib.dsBm.bmBits);
    for (LONG y = 0; y < height; ++y) {
        auto* pixels = reinterpret_cast<UINT32*>(row);
        for (LONG x = 0; x < width; ++x) {
            const UINT32 pixel = pixels[x];
            const UINT32 b = ((pixel & 0xFFu) * opacity + 127u) / 255u;
            const UINT32 g = (((pixel >> 8) & 0xFFu) * opacity + 127u) / 255u;
            const UINT32 r = (((pixel >> 16) & 0xFFu) * opacity + 127u) / 255u;
            pixels[x] = b | (g << 8) | (r << 16);
        }
        row += dib.dsBm.bmWidthBytes;
    }
}

struct DesktopShadowTextContext {
    unsigned drawTextPass = 0;
    BYTE shadowMaskOpacity = 255;
};

static thread_local DesktopShadowTextContext* g_desktopShadowTextContext = nullptr;

struct ShellTextExtPlacement {
    int x;
    int y;
    UINT textAlign;
};

struct ShellTextRasterKey {
    std::wstring_view text, face;
    std::array<uint32_t, 28> values = {};
    COLORREF color = 0;
    uint64_t generation = 0;
    uint32_t rendererKind = 0;
    uint64_t Hash() const
    {
        uint64_t hash = std::hash<std::wstring_view>{}(text);
        auto combine = [&](uint64_t value) {
            hash ^= value + 0x9e3779b97f4a7c15ULL + (hash << 6) + (hash >> 2);
        };
        combine(std::hash<std::wstring_view>{}(face));
        for (uint32_t value : values) combine(value);
        combine(color);
        combine(generation);
        combine(rendererKind);
        return hash;
    }
};
static uint32_t ShellTextFloatBits(float value)
{
    uint32_t result;
    memcpy(&result, &value, sizeof(result));
    return result;
}

static ShellTextRasterKey ShellTextMakeNavigationKey(const std::wstring& text,
    const LOGFONTW& font, UINT dpi, UINT flags, LONG width, LONG height,
    COLORREF color, uint64_t generation)
{
    ShellTextRasterKey key;
    key.text = text;
    key.face = std::wstring_view(font.lfFaceName,
        wcsnlen(font.lfFaceName, LF_FACESIZE));
    key.values = {static_cast<uint32_t>(font.lfHeight),
        static_cast<uint32_t>(font.lfWidth),
        static_cast<uint32_t>(font.lfWeight), font.lfItalic, font.lfUnderline,
        font.lfStrikeOut, font.lfCharSet, font.lfQuality, dpi, flags,
        static_cast<uint32_t>(width), static_cast<uint32_t>(height)};
    key.color = color;
    key.generation = generation;
    key.rendererKind = 1;
    return key;
}

class ShellTextRasterCache {
public:
    static constexpr size_t kMaxEntries = 512;
    static constexpr size_t kMaxBytes = 8 * 1024 * 1024;
    static constexpr size_t kMaxEntryBytes = 256 * 1024;
    struct Entry {
        std::wstring text, face;
        std::array<uint32_t, 28> values;
        COLORREF color;
        uint32_t rendererKind;
        int result;
        std::vector<BYTE> pixels;
        size_t bytes;
        std::list<uint64_t>::iterator recent;
    };
    void Clear()
    {
        entries_.clear();
        recent_.clear();
        bytes_ = 0;
    }
    void SyncGeneration(uint64_t generation)
    {
        if (generation_ != generation) {
            Clear();
            generation_ = generation;
        }
    }
    bool Eligible(const ShellTextRasterKey& key, size_t pixelBytes) const
    {
        return key.generation == generation_ && key.text.size() <= 1024 &&
            pixelBytes <= kMaxEntryBytes;
    }
    const Entry* Find(const ShellTextRasterKey& key, uint64_t hash)
    {
        auto found = entries_.find(hash);
        if (found == entries_.end()) return nullptr;
        auto& entry = found->second;
        // Hash collisions never reuse another label's image.
        if (entry.values != key.values || entry.color != key.color ||
            entry.rendererKind != key.rendererKind ||
            entry.text != key.text || entry.face != key.face) return nullptr;
        recent_.splice(recent_.begin(), recent_, entry.recent);
        return &entry;
    }
    bool Store(const ShellTextRasterKey& key, uint64_t hash,
        const ShellTextRaster& source, UINT width, UINT height, int result)
    {
        try {
            Entry entry;
            entry.text = key.text;
            entry.face = key.face;
            entry.values = key.values;
            entry.color = key.color;
            entry.rendererKind = key.rendererKind;
            entry.result = result;
            const size_t rowBytes = static_cast<size_t>(width) * 4;
            entry.pixels.resize(rowBytes * height);
            for (UINT y = 0; y < height; ++y)
                memcpy(entry.pixels.data() + y * rowBytes,
                    source.pixels + static_cast<size_t>(y) * source.width * 4, rowBytes);
            entry.bytes = sizeof(Entry) + 6 * sizeof(void*) + entry.pixels.capacity() +
                (entry.text.capacity() + entry.face.capacity() + 2) * sizeof(wchar_t);
            auto erase = [&](auto found) {
                bytes_ -= found->second.bytes;
                recent_.erase(found->second.recent);
                entries_.erase(found);
            };
            if (auto found = entries_.find(hash); found != entries_.end()) erase(found);
            while (!recent_.empty() && (entries_.size() >= kMaxEntries || bytes_ + entry.bytes > kMaxBytes))
                erase(entries_.find(recent_.back()));
            recent_.push_front(hash);
            entry.recent = recent_.begin();
            const size_t bytes = entry.bytes;
            try {
                entries_.emplace(hash, std::move(entry));
            } catch (...) {
                recent_.pop_front();
                throw;
            }
            bytes_ += bytes;
            return true;
        } catch (const std::bad_alloc&) {
            return false;
        }
    }
private:
    std::unordered_map<uint64_t, Entry> entries_;
    std::list<uint64_t> recent_;
    size_t bytes_ = 0;
    uint64_t generation_ = 0;
};
static std::mutex g_shellTextRasterMutex;
static ShellTextRasterCache g_shellTextRasterCache;
static std::atomic<bool> g_shellTextRasterUnloading{false};
static std::atomic<unsigned> g_shellTextRasterErrorLogs{0};

static void ShellTextRasterLogError(LPCWSTR stage, HRESULT error)
{
    const unsigned index = g_shellTextRasterErrorLogs.fetch_add(1, std::memory_order_relaxed);
    if (index < 8)
        Wh_Log(L"[SHELLTEXT] error stage=%s hr=0x%08lX fallback=software-DirectWrite",
            stage, static_cast<unsigned long>(error));
    else if (index == 8)
        Wh_Log(L"[SHELLTEXT] further errors suppressed");
}
static void ShellTextRasterConfigure()
{
    std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
    g_shellTextRasterCache.Clear();
}
static uint64_t ShellTextRasterGeneration()
{
    return g_shellTextRasterGeneration.load(std::memory_order_acquire);
}

static bool ShellTextRasterBlend(HDC hdc, const RECT& rect, ShellTextRaster& raster)
{
    const BLENDFUNCTION function = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (AlphaBlend(hdc, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, raster.dc, 0, 0, rect.right - rect.left,
            rect.bottom - rect.top, function))
        return true;
    const DWORD error = GetLastError();
    ShellTextRasterLogError(L"AlphaBlend", error ? HRESULT_FROM_WIN32(error) : E_FAIL);
    return false;
}

static ShellTextRaster* ShellTextRasterLoad(UINT width, UINT height,
    const ShellTextRasterKey& key, uint64_t hash, int* result)
{
    D2DThreadCache* thread = D2DGetThreadCache();
    if (!thread)
        return nullptr;
    auto& raster = thread->shellTextRaster;
    GdiFlush(); // Finish reads of the previous DIB before overwriting its pixels.
    if (FAILED(raster.EnsureDib(width, height)))
        return nullptr;
    std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
    auto& cache = g_shellTextRasterCache;
    cache.SyncGeneration(ShellTextRasterGeneration());
    const auto* entry = cache.Find(key, hash);
    if (!entry)
        return nullptr;
    const size_t rowBytes = static_cast<size_t>(width) * 4;
    for (UINT y = 0; y < height; ++y)
        memcpy(raster.pixels + static_cast<size_t>(y) * raster.width * 4,
            entry->pixels.data() + y * rowBytes, rowBytes);
    if (result)
        *result = entry->result;
    return &raster;
}
static bool ShellTextRasterDrawCached(HDC hdc, const RECT& rect,
    const ShellTextRasterKey& key, uint64_t hash, int* result)
{
    ShellTextRaster* raster = ShellTextRasterLoad(rect.right - rect.left,
        rect.bottom - rect.top, key, hash, result);
    return raster && ShellTextRasterBlend(hdc, rect, *raster);
}

template <typename Draw>
static ShellTextRaster* ShellTextRasterRender(UINT width, UINT height,
    COLORREF color, const ShellTextRasterKey& key, uint64_t hash, int result,
    Draw&& draw, bool cacheResult = true)
{
    D2DThreadCache* thread = D2DGetThreadCache();
    if (!thread)
        return nullptr;
    auto& raster = thread->shellTextRaster;
    GdiFlush();
    FPUGuard fpu;
    HRESULT hr = raster.EnsureTarget(g_d2dFactory, width, height);
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-target", hr);
        return nullptr;
    }
    hr = raster.EnsureDib(width, height);
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-DIB", hr);
        return nullptr;
    }

    auto* target = raster.target.Get();
    raster.brush->SetColor(D2D1::ColorF(GetRValue(color) / 255.0f,
        GetGValue(color) / 255.0f, GetBValue(color) / 255.0f, 1.0f));
    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->PushAxisAlignedClip(D2D1::RectF(0, 0, width, height),
        D2D1_ANTIALIAS_MODE_ALIASED);
    target->Clear(D2D1::ColorF(0, 0.0f));
    const bool drawn = draw(target, raster.brush.Get());
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->PopAxisAlignedClip();
    hr = target->EndDraw();
    if (FAILED(hr)) {
        raster.ResetTarget();
        ShellTextRasterLogError(L"EndDraw", hr);
        return nullptr;
    }
    if (!drawn)
        return nullptr;

    const WICRect lockRect = {0, 0, static_cast<INT>(width), static_cast<INT>(height)};
    Microsoft::WRL::ComPtr<IWICBitmapLock> bitmapLock;
    UINT stride = 0, size = 0;
    BYTE* data = nullptr;
    hr = raster.wicBitmap->Lock(&lockRect, WICBitmapLockRead, &bitmapLock);
    if (SUCCEEDED(hr)) hr = bitmapLock->GetStride(&stride);
    if (SUCCEEDED(hr)) hr = bitmapLock->GetDataPointer(&size, &data);
    if (SUCCEEDED(hr) && (!data || stride < width * 4))
        hr = E_UNEXPECTED;
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-lock", hr);
        return nullptr;
    }
    for (UINT y = 0; y < height; ++y)
        memcpy(raster.pixels + static_cast<size_t>(y) * raster.width * 4,
            data + static_cast<size_t>(y) * stride, static_cast<size_t>(width) * 4);
    bitmapLock.Reset();

    if (cacheResult) {
        std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
        auto& cache = g_shellTextRasterCache;
        cache.SyncGeneration(ShellTextRasterGeneration());
        if (cache.Eligible(key, static_cast<size_t>(width) * height * 4))
            cache.Store(key, hash, raster, width, height, result);
    }
    return &raster;
}
static bool ShellTextRasterDrawLayout(HDC hdc, const RECT& rect,
    IDWriteTextLayout* layout, D2D1_POINT_2F origin, float scale, COLORREF color,
    const ShellTextRasterKey& key, uint64_t hash, int result, float opacity = 1.f,
    D2D1_DRAW_TEXT_OPTIONS options = D2D1_DRAW_TEXT_OPTIONS_CLIP)
{
    if (!layout)
        return false;
    ShellTextRaster* raster = ShellTextRasterRender(rect.right - rect.left,
        rect.bottom - rect.top, color, key, hash, result,
        [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush* brush) {
            target->SetTransform(D2D1::Matrix3x2F::Scale(scale, 1.0f));
            brush->SetOpacity(opacity);
            target->DrawTextLayout(origin, layout, brush, options);
            brush->SetOpacity(1.f);
            return true;
        });
    return raster && ShellTextRasterBlend(hdc, rect, *raster);
}

static bool DrawChevronGlyphCached(HDC hdc, const RECT& rc, const wchar_t* glyph,
    float angle, int fontSizePx, bool dark, bool pressed = false,
    const WinUI::Color* foreground = nullptr)
{
    const LONG width = rc.right - rc.left, height = rc.bottom - rc.top;
    if (GetMapMode(hdc) != MM_TEXT || !ShellTextRasterUsable(hdc, width, height))
        return false;
    const WinUI::Color fg = foreground ? *foreground
        : pressed ? WinUI::TextFillColorSecondary(dark)
                  : WinUI::TextFillColorPrimary(dark);
    ShellTextRasterKey key;
    key.text = std::wstring_view(glyph, 1);
    key.face = L"chevron";
    key.values = {static_cast<uint32_t>(fontSizePx), static_cast<uint32_t>(width),
        static_cast<uint32_t>(height), ShellTextFloatBits(angle), fg.alpha};
    key.color = fg.rgb;
    key.generation = ShellTextRasterGeneration();
    key.rendererKind = 3;
    const uint64_t hash = key.Hash();
    ShellTextRaster* raster = ShellTextRasterLoad(width, height, key, hash, nullptr);
    if (!raster) {
        auto format = GlyphDWFormatEnsure(fontSizePx);
        if (!format)
            return false;
        raster = ShellTextRasterRender(width, height, fg.rgb, key, hash, 0,
            [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush* brush) {
                const float w = static_cast<float>(width), h = static_cast<float>(height);
                if (angle != 0.f)
                    target->SetTransform(D2D1::Matrix3x2F::Rotation(angle,
                        D2D1::Point2F(w * 0.5f, h * 0.5f)));
                brush->SetOpacity(fg.alpha / 255.f);
                target->DrawTextW(glyph, 1, format.Get(), D2D1::RectF(0, 0, w, h), brush);
                brush->SetOpacity(1.f);
                return true;
            });
    }
    return raster && ShellTextRasterBlend(hdc, rc, *raster);
}

static bool TryDrawNavigationTextCached(HDC hdc, const RECT& rect,
    const std::wstring& text, size_t accelPos, const LOGFONTW& font,
    COLORREF color, UINT flags, IDWriteFactory* factory, IDWriteTextFormat* format,
    float opacity)
{
    const LONG width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (!factory || !format || text.empty() || GetMapMode(hdc) != MM_TEXT ||
        !(flags & DT_SINGLELINE) || (flags & (DT_CALCRECT | DT_MODIFYSTRING)) ||
        (accelPos != SIZE_MAX && !(flags & DT_HIDEPREFIX)) ||
        !ShellTextRasterUsable(hdc, width, height)) {
        return false;
    }

    auto key = ShellTextMakeNavigationKey(text, font, DpiForPaintHdc(hdc),
        flags, width, height, color, ShellTextRasterGeneration());
    key.values[12] = ShellTextFloatBits(opacity);
    const uint64_t hash = key.Hash();
    if (ShellTextRasterDrawCached(hdc, rect, key, hash, nullptr))
        return true;

    Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
    if (FAILED(factory->CreateTextLayout(text.c_str(),
            static_cast<UINT32>(text.size()), format, static_cast<float>(width),
            static_cast<float>(height), &layout)) || !layout)
        return false;
    return ShellTextRasterDrawLayout(hdc, rect, layout.Get(),
        D2D1::Point2F(0, 0), 1.0f, color, key, hash, 0, opacity);
}

static bool ShellTextNoClipBounds(const RECT& rect,
    const DWRITE_OVERHANG_METRICS& ink, float widthScale,
    RECT* bounds, D2D1_POINT_2F* origin)
{
    if (!bounds || !origin || !std::isfinite(widthScale) || widthScale <= 0.0f ||
        rect.right <= rect.left || rect.bottom <= rect.top)
        return false;
    const float overhangs[] = {
        ink.left * widthScale, ink.top, ink.right * widthScale, ink.bottom};
    LONG padding[4] = {};
    for (unsigned i = 0; i < ARRAYSIZE(padding); ++i) {
        if (!std::isfinite(overhangs[i]) || overhangs[i] > 2048.0f)
            return false;
        // Pixel snapping can extend the measured ink by a pixel.
        padding[i] = static_cast<LONG>(std::ceil(std::max(0.0f, overhangs[i]))) + 1;
    }
    const int64_t left = static_cast<int64_t>(rect.left) - padding[0];
    const int64_t top = static_cast<int64_t>(rect.top) - padding[1];
    const int64_t right = static_cast<int64_t>(rect.right) + padding[2];
    const int64_t bottom = static_cast<int64_t>(rect.bottom) + padding[3];
    if (left < LONG_MIN || top < LONG_MIN || right > LONG_MAX ||
        bottom > LONG_MAX || right - left > 2048 || bottom - top > 512)
        return false;
    *bounds = {static_cast<LONG>(left), static_cast<LONG>(top),
        static_cast<LONG>(right), static_cast<LONG>(bottom)};
    *origin = D2D1::Point2F(padding[0] / widthScale, static_cast<float>(padding[1]));
    return true;
}

static LONG NativeDrawTextWidth(HDC hdc, LPCWSTR text, int length);

static bool DrawShellItemTextDWrite(HDC hdc, LPCWSTR text, int cch,
    LPCRECT rc, UINT dtFlags, unsigned pass, INT* result,
    LONG weightBoost = 50, float heightReduction = 0.5f,
    const ShellTextExtPlacement* extPlacement = nullptr,
    bool /*allowRasterCache*/ = false, bool noLayoutClip = false,
    bool preserveNativeAdvance = false, bool nativeDialogLayout = false,
    int preservedVerticalInkPaddingPx = 0, bool nativeVerticalMetrics = false)
{
    if (!g_d2dFactory || !hdc || !text || !rc || !result ||
        GetMapMode(hdc) != MM_TEXT || (dtFlags & (DT_CALCRECT | DT_MODIFYSTRING)))
        return false;

    const int textLen = cch >= 0 ? cch : static_cast<int>(wcslen(text));
    const LONG width = rc->right - rc->left;
    const LONG height = rc->bottom - rc->top;
    if (textLen <= 0 || width <= 0 || height <= 0)
        return false;
    // Extend only the ink surface. Layout, horizontal clipping and the HDC's
    // control/update/selection clip remain native, unlike popup-menu padding.
    const int verticalInkPad = noLayoutClip ? 0 : preservedVerticalInkPaddingPx;
    if (verticalInkPad < 0 || verticalInkPad > 32 ||
        rc->top < LONG_MIN + verticalInkPad ||
        rc->bottom > LONG_MAX - verticalInkPad ||
        height > LONG_MAX - verticalInkPad * 2)
        return false;
    RECT bindRect = *rc;
    bindRect.top -= verticalInkPad;
    bindRect.bottom += verticalInkPad;
    if (preserveNativeAdvance &&
        (!(dtFlags & DT_SINGLELINE) ||
         (dtFlags & (DT_END_ELLIPSIS | DT_WORD_ELLIPSIS | DT_PATH_ELLIPSIS))))
        return false;
    if (noLayoutClip && (extPlacement || !(dtFlags & DT_NOCLIP) ||
        (!nativeDialogLayout &&
            (!(dtFlags & DT_SINGLELINE) || !(dtFlags & DT_NOPREFIX))) ||
        GetGraphicsMode(hdc) != GM_COMPATIBLE || GetLayout(hdc) != 0 ||
        GetTextCharacterExtra(hdc) != 0))
        return false;

    LOGFONTW targetFont = {};
    TEXTMETRICW originalMetrics = {};
    HFONT selectedFont = static_cast<HFONT>(GetCurrentObject(hdc, OBJ_FONT));
    if (!selectedFont ||
        GetObjectW(selectedFont, sizeof(targetFont), &targetFont) != sizeof(targetFont) ||
        !GetTextMetricsW(hdc, &originalMetrics))
        return false;
    const LOGFONTW sourceFont = targetFont;
    if (noLayoutClip && (sourceFont.lfEscapement || sourceFont.lfOrientation))
        return false;

    const LONG emHeight = targetFont.lfHeight < 0
        ? -targetFont.lfHeight
        : originalMetrics.tmHeight - originalMetrics.tmInternalLeading;
    if (emHeight <= 0)
        return false;
    const float targetEmHeight = std::max(
        1.0f, static_cast<float>(emHeight) - heightReduction);
    const UINT dpi = DpiForPaintHdc(hdc);




































    Microsoft::WRL::ComPtr<IDWriteFactory> dwFactory;
    Microsoft::WRL::ComPtr<IDWriteTextFormat> format;
    Microsoft::WRL::ComPtr<IDWriteTypography> typography;
    float widthScale = 1.0f;
    {
        std::lock_guard<std::mutex> lock(g_winUiTextDwMutex);
        IDWriteFactory* rawFactory = WinUiTextEnsureDWriteFactoryLocked();
        if (!rawFactory || !ResolveDesktopTextFontMetricsLocked(rawFactory))
            return false;

        wcscpy_s(targetFont.lfFaceName, g_desktopTextFontMetrics.family);
        targetFont.lfHeight = -emHeight;
        targetFont.lfWidth = 0;
        targetFont.lfWeight = std::clamp<LONG>(
            targetFont.lfWeight + weightBoost, 1, 999);
        dwFactory = rawFactory;
        format = g_winUiTextDwFormatCache.Ensure(
            rawFactory, targetFont, dtFlags, dpi, targetEmHeight);






        // Only the variable font differs from the GDI face. A replaced Segoe UI
        // (FontWizard) is the same font on both sides, and its rounded GDI
        // average would only widen the text past the native rect.
        const float targetAverageWidth = targetEmHeight *
            g_desktopTextFontMetrics.averageWidth /
            g_desktopTextFontMetrics.unitsPerEm;
        const bool variableFace =
            _wcsicmp(g_desktopTextFontMetrics.family, L"Segoe UI Variable Text") == 0 &&
            _wcsicmp(sourceFont.lfFaceName, g_desktopTextFontMetrics.family) != 0;
        if (variableFace && !preserveNativeAdvance && !nativeDialogLayout &&
            originalMetrics.tmAveCharWidth > 0 && targetAverageWidth > 0.0f) {
            widthScale = std::clamp(
                originalMetrics.tmAveCharWidth / targetAverageWidth, 0.75f, 1.25f);
        }
    }
    if (!format)
        return false;

    const bool nativeMultilineLayout = nativeDialogLayout && !extPlacement &&
        !preserveNativeAdvance && !(dtFlags & DT_SINGLELINE);
    const bool nativeExplicitLines = nativeMultilineLayout &&
        std::wstring_view(text, textLen).find_first_of(L"\r\n") != std::wstring_view::npos;
    const LONG nativeLineHeight = originalMetrics.tmHeight +
        ((dtFlags & DT_EXTERNALLEADING) ? originalMetrics.tmExternalLeading : 0);
    const float layoutWidth = extPlacement
        ? 32768.0f : static_cast<float>(width) / widthScale;
    const float layoutHeight = extPlacement
        ? std::max(static_cast<float>(height), targetEmHeight * 4.0f)
        : static_cast<float>(height);
    Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
    if (FAILED(dwFactory->CreateTextLayout(text, static_cast<UINT32>(textLen),
            format.Get(), layoutWidth, layoutHeight, &layout)) || !layout)
        return false;
    if (typography && FAILED(layout->SetTypography(typography.Get(),
            {0, static_cast<UINT32>(textLen)})))
        return false;
    if ((dtFlags & DT_WORDBREAK) && !(dtFlags & DT_SINGLELINE)) {
        // DrawTextW breaks inside a word only with DT_EDITCONTROL.
        if (FAILED(layout->SetWordWrapping((dtFlags & DT_EDITCONTROL)
                ? DWRITE_WORD_WRAPPING_EMERGENCY_BREAK : DWRITE_WORD_WRAPPING_WRAP)))
            return false;

        Microsoft::WRL::ComPtr<IDWriteTextLayout2> layout2;
        if (SUCCEEDED(layout.As(&layout2)) && layout2 &&
            FAILED(layout2->SetLastLineWrapping(TRUE)))
            return false;
    }
    if ((dtFlags & DT_RTLREADING) && FAILED(layout->SetReadingDirection(
            DWRITE_READING_DIRECTION_RIGHT_TO_LEFT)))
        return false;
    if (nativeMultilineLayout || nativeVerticalMetrics) {
        // Keep the control's GDI line height and baseline, even when the
        // replacement face has different ascent and descent metrics.
        if (nativeLineHeight <= 0 || originalMetrics.tmAscent <= 0 ||
            (nativeMultilineLayout &&
             FAILED(layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR))) ||
            FAILED(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,
                static_cast<float>(nativeLineHeight), static_cast<float>(originalMetrics.tmAscent))))
            return false;
    }
    if (preserveNativeAdvance) {
        // SysLink already splits and positions each line/link using GDI.
        // Match this run's advance, not the font's average character width.
        SIZE native = {};
        DWRITE_TEXT_METRICS natural = {};
        if (!GetTextExtentPoint32W(hdc, text, textLen, &native) || native.cx <= 0 ||
            FAILED(layout->GetMetrics(&natural)) ||
            natural.widthIncludingTrailingWhitespace <= 0.0f)
            return false;
        const float exactScale = native.cx / natural.widthIncludingTrailingWhitespace;
        if (!std::isfinite(exactScale) || exactScale < 0.9f || exactScale > 1.1f)
            return false;
        widthScale = exactScale;
        if (FAILED(layout->SetMaxWidth(static_cast<float>(width) / widthScale)))
            return false;
    }
    if ((dtFlags & DT_WORD_ELLIPSIS) && !(dtFlags & DT_END_ELLIPSIS)) {
        Microsoft::WRL::ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(dwFactory->CreateEllipsisTrimmingSign(
                format.Get(), &ellipsis)) && ellipsis) {
            DWRITE_TRIMMING trimming = {
                DWRITE_TRIMMING_GRANULARITY_WORD, 0, 0};
            if (FAILED(layout->SetTrimming(&trimming, ellipsis.Get())))
                return false;
        }
    }

    // The average-width compensation above preserves the footprint of the
    // original GDI font well, but a particular word can still end up a
    // fraction wider in Segoe UI Variable. Explorer often gives a label an
    // exact, pre-measured rect, so that per-word differences can make even a
    // short name such as "Pastas" trim. Only pay for exact measurements after
    // the already-created layout confirms that it really trimmed such a
    // name. GDI tolerates its integer extent ending one pixel beyond this
    // exclusive-edge rect; accept the same one-pixel near-fit and compress
    // only that word enough to stay inside Direct2D's strict clip. The render
    // target remains bound to the original rect, and genuine overflow keeps
    // its normal ellipsis.
    bool singleWord = true;
    for (int i = 0; i < textLen; ++i) {
        const wchar_t ch = text[i];
        if (ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n') {
            singleWord = false;
            break;
        }
    }

    if (!extPlacement && (!noLayoutClip || nativeDialogLayout) &&
        !preserveNativeAdvance && singleWord &&
        (dtFlags & (DT_END_ELLIPSIS | DT_WORD_ELLIPSIS))) {
        DWRITE_LINE_METRICS lineMetrics[4] = {};
        UINT32 lineCount = 0;
        if (SUCCEEDED(layout->GetLineMetrics(
                lineMetrics, ARRAYSIZE(lineMetrics), &lineCount))) {
            bool isTrimmed = false;
            for (UINT32 i = 0; i < lineCount; ++i)
                isTrimmed = isTrimmed || lineMetrics[i].isTrimmed;

            if (isTrimmed) {
                Microsoft::WRL::ComPtr<IDWriteTextLayout> probeLayout;
                const float probeHeight = std::max(
                    layoutHeight, targetEmHeight * 4.0f);
                if (SUCCEEDED(dwFactory->CreateTextLayout(text,
                        static_cast<UINT32>(textLen), format.Get(), 32768.0f,
                        probeHeight, &probeLayout)) && probeLayout &&
                    (!typography || SUCCEEDED(probeLayout->SetTypography(typography.Get(),
                        {0, static_cast<UINT32>(textLen)})))) {
                    DWRITE_TEXT_METRICS probeMetrics = {};
                    if (SUCCEEDED(probeLayout->GetMetrics(&probeMetrics))) {
                        const float naturalWidth =
                            probeMetrics.widthIncludingTrailingWhitespace;
                        const float physicalWidth = naturalWidth * widthScale;
                        SIZE gdiExtent = {NativeDrawTextWidth(hdc, text, textLen), 0};
                        if (naturalWidth > 0.0f &&
                            gdiExtent.cx > 0 && gdiExtent.cx <= width + 1 &&
                            physicalWidth > static_cast<float>(width) &&
                            physicalWidth <= static_cast<float>(width) + 1.0f) {
                            const float oldMaxWidth = layout->GetMaxWidth();
                            const float fittedPhysicalWidth = std::min(
                                static_cast<float>(gdiExtent.cx),
                                std::max(0.75f,
                                    static_cast<float>(width) - 0.25f));
                            const float fittedScale =
                                std::max(0.01f,
                                    fittedPhysicalWidth / naturalWidth);
                            if (fittedScale < widthScale &&
                                SUCCEEDED(layout->SetMaxWidth(
                                    static_cast<float>(width) / fittedScale))) {
                                DWRITE_LINE_METRICS fittedLines[4] = {};
                                UINT32 fittedLineCount = 0;
                                bool stillTrimmed = true;
                                if (SUCCEEDED(layout->GetLineMetrics(fittedLines,
                                        ARRAYSIZE(fittedLines),
                                        &fittedLineCount))) {
                                    stillTrimmed = false;
                                    for (UINT32 i = 0; i < fittedLineCount; ++i)
                                        stillTrimmed = stillTrimmed ||
                                            fittedLines[i].isTrimmed;
                                }
                                if (!stillTrimmed)
                                    widthScale = fittedScale;
                                else
                                    layout->SetMaxWidth(oldMaxWidth);
                            }
                        }
                    }
                }
            }
        }
    }

    // DirectUI sizes a label's rect with the GDI font. The layout above lets
    // DirectWrite break lines on its own, so a text a few pixels wider in
    // Segoe UI Variable wraps early and loses its last line to the rect
    // ("System and" for "System and Security" in Control Panel). Where GDI
    // fits the text, its line breaks are kept instead: the same lines,
    // without automatic wrapping, compressed just enough for the widest one
    // to fit. Beyond kMaxFitCompression the native GDI text is used; 8% still
    // keeps a kerned short name ("Tasks", 35.16 in GDI's 33 px) in DirectWrite.
    if (!extPlacement && (!noLayoutClip || nativeDialogLayout) && !preserveNativeAdvance) {
        constexpr float kMaxFitCompression = 0.92f;
        bool plainText = true;
        for (int i = 0; i < textLen && plainText; ++i) {
            const wchar_t ch = text[i];
            plainText = ch != L'\t' &&
                (nativeExplicitLines || (ch != L'\r' && ch != L'\n'));
        }
        // Only a layout that wraps, trims or overflows can differ from GDI;
        // a single fitting line (most labels) skips the GDI measuring.
        DWRITE_TEXT_METRICS dwMetrics = {};
        DWRITE_LINE_METRICS dwLines[8] = {};
        UINT32 dwLineCount = 0;
        bool dwSuspect = false;
        if (plainText && SUCCEEDED(layout->GetMetrics(&dwMetrics))) {
            const HRESULT lineHr = layout->GetLineMetrics(
                dwLines, ARRAYSIZE(dwLines), &dwLineCount);
            // More lines than the buffer holds (dwLineCount then is the
            // real count): the native text.
            if (FAILED(lineHr))
                return false;
            dwSuspect = dwLineCount != 1 ||
                dwMetrics.widthIncludingTrailingWhitespace * widthScale >
                    static_cast<float>(width);
            for (UINT32 i = 0; !dwSuspect && i < dwLineCount; ++i)
                dwSuspect = dwLines[i].isTrimmed;
        }
        std::vector<std::pair<int, int>> gdiLines;   // start, length
        bool gdiFits = dwSuspect;
        auto gdiWidth = [&](int start, int length) -> LONG {
            return NativeDrawTextWidth(hdc, text + start, length);
        };
        if (gdiFits) {
            if (!nativeExplicitLines &&
                ((dtFlags & DT_SINGLELINE) || !(dtFlags & DT_WORDBREAK))) {
                gdiFits = gdiWidth(0, textLen) <= width + 1;
                gdiLines.emplace_back(0, textLen);
            } else {
                // DrawTextW's greedy word wrap: as many words per line as fit,
                // the breaking space dropped. A word wider than the rect is
                // broken between characters with DT_EDITCONTROL (Explorer's
                // item labels, e.g. a long file name). Without it the word
                // keeps a line of its own, clipped ("Teclado" 72 px in a
                // 70 px Control Panel rect, its ink still inside), unless an
                // end ellipsis trims it.
                int start = 0;
                while (gdiFits && start < textLen) {
                    int paragraphEnd = textLen;
                    if (nativeExplicitLines) {
                        paragraphEnd = start;
                        while (paragraphEnd < textLen &&
                            text[paragraphEnd] != L'\r' && text[paragraphEnd] != L'\n')
                            ++paragraphEnd;
                    }
                    int lineEnd = -1;
                    int scan = start;
                    if (paragraphEnd == start)
                        lineEnd = start; // Preserve an explicit empty line.
                    else if (!(dtFlags & DT_WORDBREAK)) {
                        gdiFits = gdiWidth(start, paragraphEnd - start) <= width + 1;
                        lineEnd = paragraphEnd;
                    }
                    while ((dtFlags & DT_WORDBREAK) && scan < paragraphEnd) {
                        int wordEnd = scan;
                        while (wordEnd < paragraphEnd && text[wordEnd] != L' ')
                            ++wordEnd;
                        if (gdiWidth(start, wordEnd - start) > width + 1)
                            break;
                        lineEnd = wordEnd;
                        scan = wordEnd;
                        while (scan < paragraphEnd && text[scan] == L' ')
                            ++scan;
                    }
                    if (lineEnd < 0) {
                        int wordEnd = start;
                        while (wordEnd < paragraphEnd && text[wordEnd] != L' ')
                            ++wordEnd;
                        INT fit = 0;
                        SIZE extent = {};
                        if (!(dtFlags & (DT_EDITCONTROL | DT_END_ELLIPSIS))) {
                            lineEnd = wordEnd;
                        } else if (!(dtFlags & DT_EDITCONTROL) ||
                            !GetTextExtentExPointW(hdc, text + start,
                                wordEnd - start, width + 1, &fit, nullptr,
                                &extent) || fit <= 0) {
                            gdiFits = false;   // a word wider than the rect
                            break;
                        } else {
                            lineEnd = start + fit;
                        }
                    }
                    gdiLines.emplace_back(start, lineEnd - start);
                    start = lineEnd;
                    while (start < paragraphEnd && text[start] == L' ')
                        ++start;
                    if (nativeExplicitLines && start == paragraphEnd && start < textLen) {
                        const wchar_t separator = text[start++];
                        if (separator == L'\r' && start < textLen && text[start] == L'\n')
                            ++start;
                    }
                }
                // More lines than the rect holds (rounded, as a rect a few
                // pixels short of a line still shows it): GDI trims too, and
                // so does the DirectWrite layout, with its ellipsis.
                const LONG lineHeight = nativeMultilineLayout
                    ? nativeLineHeight : originalMetrics.tmHeight;
                if (gdiFits && lineHeight > 0 &&
                    static_cast<LONG>(gdiLines.size()) > std::max<LONG>(1,
                        (height + lineHeight / 2) / lineHeight))
                    gdiFits = false;
            }
        }

        bool dwDiffers = false;
        if (gdiFits && !gdiLines.empty()) {
            dwDiffers = dwLineCount != gdiLines.size() ||
                dwMetrics.widthIncludingTrailingWhitespace * widthScale >
                    static_cast<float>(width);
            for (UINT32 i = 0; !dwDiffers && i < dwLineCount; ++i) {
                dwDiffers = dwLines[i].isTrimmed;
                // Equal line counts can still hide an early word break.
                int nativeLength = gdiLines[i].second;
                while (nativeLength > 0 &&
                    text[gdiLines[i].first + nativeLength - 1] == L' ')
                    --nativeLength;
                dwDiffers = dwDiffers || dwLines[i].length -
                    dwLines[i].trailingWhitespaceLength !=
                        static_cast<UINT32>(nativeLength);
            }
        }

        if (dwDiffers) {
            std::wstring broken;
            broken.reserve(static_cast<size_t>(textLen) + gdiLines.size());
            for (size_t i = 0; i < gdiLines.size(); ++i) {
                if (i)
                    broken.push_back(L'\n');
                broken.append(text + gdiLines[i].first, gdiLines[i].second);
            }
            // Measured unbounded: the format's end ellipsis would otherwise
            // report the already trimmed width, and the trim would stay.
            Microsoft::WRL::ComPtr<IDWriteTextLayout> fixed;
            DWRITE_TEXT_METRICS fixedMetrics = {};
            if (FAILED(dwFactory->CreateTextLayout(broken.c_str(),
                    static_cast<UINT32>(broken.size()), format.Get(),
                    32768.0f, std::max(layoutHeight,
                        targetEmHeight * 2.0f * gdiLines.size()), &fixed)) ||
                !fixed ||
                (typography && FAILED(fixed->SetTypography(typography.Get(),
                    {0, static_cast<UINT32>(broken.size())}))) ||
                FAILED(fixed->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP)) ||
                ((dtFlags & DT_RTLREADING) && FAILED(fixed->SetReadingDirection(
                    DWRITE_READING_DIRECTION_RIGHT_TO_LEFT)))) {
                return false;
            }
            if (nativeMultilineLayout) {
                if (FAILED(fixed->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR)) ||
                    FAILED(fixed->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,
                        static_cast<float>(nativeLineHeight), static_cast<float>(originalMetrics.tmAscent))))
                    return false;
            }
            if (FAILED(fixed->GetMetrics(&fixedMetrics)))
                return false;
            const float widest = fixedMetrics.widthIncludingTrailingWhitespace;
            if (widest * widthScale > static_cast<float>(width) && widest > 0.0f) {
                const float fitted = std::max(0.25f,
                    static_cast<float>(width) - 0.25f) / widest;
                if (fitted < widthScale * kMaxFitCompression)
                    return false;
                widthScale = fitted;
            }
            // The rect holds GDI's lines (counted above), but a taller
            // DirectWrite line can push the last one past layoutHeight
            // ("Winhance.Instal" / "ler", 2 x 20.66 in 41 px), where it
            // would vanish without an ellipsis. Keep every line; the bound
            // render target clips the fraction of ink below the rect.
            if (FAILED(fixed->SetMaxWidth(static_cast<float>(width) / widthScale)) ||
                FAILED(fixed->SetMaxHeight(std::max(layoutHeight, fixedMetrics.height))))
                return false;
            layout = fixed;
        }
    }

    DWRITE_TEXT_METRICS metrics = {};
    if (FAILED(layout->GetMetrics(&metrics)))
        return false;

    D2D1_POINT_2F drawOrigin = D2D1::Point2F(0.0f,
        static_cast<float>(verticalInkPad));
    if (nativeVerticalMetrics) {
        // A report column can extend past the window or its print bitmap.
        // Crop only the bound surface; keep the original layout and origin.
        RECT clip{};
        if (GetClipBox(hdc, &clip) == ERROR || !IntersectRect(&bindRect, &bindRect, &clip))
            return false;
        drawOrigin.x = static_cast<float>(rc->left - bindRect.left) / widthScale;
        drawOrigin.y = static_cast<float>(rc->top - bindRect.top);
    }
    if (noLayoutClip) {
        // Ribbon's DT_NOCLIP removes only the layout-box clip, not the HDC
        // update region. Bind enough pixels for the ink without moving the
        // layout/alignment box or clearing the control's native clip.
        DWRITE_OVERHANG_METRICS ink = {};
        if (FAILED(layout->GetOverhangMetrics(&ink)) ||
            !ShellTextNoClipBounds(*rc, ink, widthScale, &bindRect, &drawOrigin))
            return false;
    }
    if (extPlacement) {
        const float naturalLayoutWidth = std::max(
            1.0f, std::ceil(metrics.widthIncludingTrailingWhitespace) + 1.0f);
        if (FAILED(layout->SetMaxWidth(naturalLayoutWidth)) ||
            FAILED(layout->GetMetrics(&metrics))) {
            return false;
        }

        const float textWidth = metrics.widthIncludingTrailingWhitespace * widthScale;
        const float textHeight = metrics.height;
        float originX = static_cast<float>(extPlacement->x);
        if ((extPlacement->textAlign & TA_CENTER) == TA_CENTER)
            originX -= textWidth * 0.5f;
        else if ((extPlacement->textAlign & TA_RIGHT) == TA_RIGHT)
            originX -= textWidth;

        float originY = static_cast<float>(extPlacement->y);
        if ((extPlacement->textAlign & TA_BASELINE) == TA_BASELINE) {
            DWRITE_LINE_METRICS lineMetrics = {};
            UINT32 lineCount = 0;
            if (FAILED(layout->GetLineMetrics(&lineMetrics, 1, &lineCount)) ||
                lineCount == 0) {
                return false;
            }
            originY -= lineMetrics.baseline;
        } else if ((extPlacement->textAlign & TA_BOTTOM) == TA_BOTTOM) {
            originY -= textHeight;
        }

        drawOrigin.x = (originX - bindRect.left) / widthScale;
        drawOrigin.y = originY - bindRect.top;
    }











    COLORREF color = GetTextColor(hdc);
    if (color == CLR_INVALID)
        return false;
    if (nativeVerticalMetrics) {
        const int rasterWidth = bindRect.right - bindRect.left;
        const int rasterHeight = bindRect.bottom - bindRect.top;
        if (!ShellTextRasterUsable(hdc, rasterWidth, rasterHeight))
            return false;
        const int drawnHeight = std::max(1, static_cast<int>(std::ceil(metrics.height)));
        ShellTextRaster* raster = ShellTextRasterRender(rasterWidth, rasterHeight,
            color, {}, 0, drawnHeight, [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush* brush) {
                target->SetTransform(D2D1::Matrix3x2F::Scale(widthScale, 1.0f));
                target->DrawTextLayout(drawOrigin, layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
                return true;
            }, false);
        if (!raster || !ShellTextRasterBlend(hdc, bindRect, *raster))
            return false;
        *result = drawnHeight;
        return true;
    }

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
    if (FAILED(CreateBoundD2DRenderTarget(
            hdc, &bindRect, g_d2dFactory, &rt)) || !rt)
        return false;
    ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(),
        D2D1::ColorF(GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
            GetBValue(color) / 255.0f, 1.0f));
    if (!brush)
        return false;

    FPUGuard fpu;
    D2D1_MATRIX_3X2_F oldTransform = {};
    rt->GetTransform(&oldTransform);
    const D2D1_TEXT_ANTIALIAS_MODE oldTextAntialiasMode =
        rt->GetTextAntialiasMode();
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt->BeginDraw();
    rt->SetTransform(D2D1::Matrix3x2F::Scale(widthScale, 1.0f));
    rt->DrawTextLayout(drawOrigin, layout.Get(), brush,
        (noLayoutClip || verticalInkPad) ? D2D1_DRAW_TEXT_OPTIONS_NONE
                                       : D2D1_DRAW_TEXT_OPTIONS_CLIP);
    rt->SetTransform(oldTransform);
    rt->SetTextAntialiasMode(oldTextAntialiasMode);
    const HRESULT hr = rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET)
        CachedTlsRTRecreate();
    if (FAILED(hr))
        return false;

    *result = std::max(1, static_cast<int>(std::ceil(metrics.height)));
    if (pass == 1 && g_desktopShadowTextContext)
        PrepareCurrentDibShadowMask(hdc,
            g_desktopShadowTextContext->shadowMaskOpacity);
    return true;
}

static bool DrawWinUiStyledTextDWriteInSession(ID2D1RenderTarget* rt, LPCRECT rc,
    LPCWSTR text, int cch, const LOGFONTW& lf, COLORREF color, UINT dtFlags, UINT dpi,
    float opacity = 1.f)
{
    if (!rt || !rc || !text)
        return false;
    const int textLen = cch >= 0 ? cch : (int)wcslen(text);
    if (textLen <= 0)
        return false;

    Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    Microsoft::WRL::ComPtr<IDWriteFactory> dwFactory;
    {
        std::lock_guard<std::mutex> lock(g_winUiTextDwMutex);
        IDWriteFactory* rawFactory = WinUiTextEnsureDWriteFactoryLocked();
        if (!rawFactory)
            return false;
        dwFactory = rawFactory; // own a ref -- used below, after the lock
        fmt = g_winUiTextDwFormatCache.Ensure(rawFactory, lf, dtFlags, dpi);
    }
    if (!fmt)
        return false;

    size_t accelPos = SIZE_MAX;
    std::wstring stripped = StripMnemonicPrefix(text, textLen, dtFlags, &accelPos);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    if (FAILED(rt->CreateSolidColorBrush(
            D2D1::ColorF(GetRValue(color) / 255.f, GetGValue(color) / 255.f,
                GetBValue(color) / 255.f, opacity), &brush)) || !brush)
        return false;

    const D2D1_RECT_F textRect = D2D1::RectF((float)rc->left, (float)rc->top,
        (float)rc->right, (float)rc->bottom);
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    DrawMnemonicAwareText(rt, dwFactory.Get(), fmt.Get(), stripped, accelPos, dtFlags,
        textRect, brush.Get());
    return true;
}

// GDI+ Graphics on the DC, translated so shapes use the part's own
// coordinates like the bound render target does.
static bool BeginPartGraphicsGdip(Gdiplus::Graphics& graphics, LPCRECT pRect)
{
    if (graphics.GetLastStatus() != Gdiplus::Ok ||
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) != Gdiplus::Ok ||
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) != Gdiplus::Ok)
        return false;
    return graphics.TranslateTransform(static_cast<float>(pRect->left),
        static_cast<float>(pRect->top)) == Gdiplus::Ok;
}


static COLORREF RgRenameFill();

static void RgDrawRenameFrame(
    HWND edit, HDC suppliedHdc = nullptr)
{
    if (!edit || !RgMicaActive() || !RgIsRenameEdit(edit))
        return;

    RECT clientRect = {};
    if (!GetClientRect(edit, &clientRect))
        return;
    const int width = clientRect.right - clientRect.left;
    const int height = clientRect.bottom - clientRect.top;
    if (width <= 0 || height <= 0)
        return;

    HDC outputHdc = suppliedHdc ? suppliedHdc : GetDC(edit);
    if (!outputHdc)
        return;

    BITMAPINFO bitmapInfo = {};
    bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
    bitmapInfo.bmiHeader.biWidth = width;
    bitmapInfo.bmiHeader.biHeight = -height;
    bitmapInfo.bmiHeader.biPlanes = 1;
    bitmapInfo.bmiHeader.biBitCount = 32;
    bitmapInfo.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(
        outputHdc, &bitmapInfo, DIB_RGB_COLORS, &bits, nullptr, 0);
    HDC memoryDc = bitmap && bits ? CreateCompatibleDC(outputHdc) : nullptr;
    if (memoryDc) {
        HGDIOBJ previous = SelectObject(memoryDc, bitmap);
        if (previous && previous != HGDI_ERROR) {
            RECT bufferRect = {0, 0, width, height};
            if (HBRUSH brush = GetCachedSolidBrush(RgRenameFill())) {
                (FillRect_orig ? FillRect_orig : FillRect)(
                    memoryDc, &bufferRect, brush);

                const bool previousPrint =
                    g_rgRenameInNativePrint;
                g_rgRenameInNativePrint = true;
                SendMessageW(edit, WM_PRINTCLIENT,
                    reinterpret_cast<WPARAM>(memoryDc), PRF_CLIENT);
                g_rgRenameInNativePrint = previousPrint;

                if (GdiFlush()) {
                    DWORD* pixels = static_cast<DWORD*>(bits);
                    const size_t pixelCount =
                        static_cast<size_t>(width) * height;
                    for (size_t i = 0; i < pixelCount; ++i)
                        pixels[i] |= 0xFF000000u;

                    UINT dpi = GetDpiForWindow(edit);
                    if (!dpi)
                        dpi = USER_DEFAULT_SCREEN_DPI;
                    const int inset = std::min(
                        std::max(1, MulDiv(4, dpi, USER_DEFAULT_SCREEN_DPI)),
                        std::min(width, height) / 2);
                    HRGN outer = CreateRectRgn(0, 0, width, height);
                    HRGN inner = CreateRectRgn(
                        inset, inset, width - inset, height - inset);
                    HRGN frame = CreateRectRgn(0, 0, 0, 0);
                    if (outer && inner && frame &&
                        CombineRgn(frame, outer, inner, RGN_DIFF) != ERROR) {
                        const int savedDc = SaveDC(outputHdc);
                        if (savedDc > 0 &&
                            ExtSelectClipRgn(
                                outputHdc, frame, RGN_AND) != ERROR) {
                            BitBlt(outputHdc, 0, 0, width, height,
                                memoryDc, 0, 0, SRCCOPY);
                        }
                        if (savedDc > 0)
                            RestoreDC(outputHdc, savedDc);
                    }
                    if (frame)
                        DeleteObject(frame);
                    if (inner)
                        DeleteObject(inner);
                    if (outer)
                        DeleteObject(outer);
                }
            }
            SelectObject(memoryDc, previous);
        }
        DeleteDC(memoryDc);
    }
    if (bitmap)
        DeleteObject(bitmap);
    if (!suppliedHdc)
        ReleaseDC(edit, outputHdc);
}

static constexpr int kDwmsbtMainWindow = 2; // DWMSBT_MAINWINDOW (Mica)

struct UAHMENU { HMENU hMenu; HDC hdc; DWORD dwFlags; };
union UAHMENUITEMMETRICS {
    struct { DWORD cx, cy; } rgsizeBar[2];
    struct { DWORD cx, cy; } rgsizePopup[4];
};
struct UAHMENUPOPUPMETRICS { DWORD rgcx[4]; DWORD fUpdateMaxWidths : 2; };
struct UAHMENUITEM { int iPosition; UAHMENUITEMMETRICS umim; UAHMENUPOPUPMETRICS umpm; };
struct UAHDRAWMENUITEM { DRAWITEMSTRUCT dis; UAHMENU um; UAHMENUITEM umi; };

static const wchar_t* PROP_RG_TV_HASLINES_ORIG = L"WH_MW_RGTV_HASLINES";
static const wchar_t* PROP_RG_TV_FULLROWSELECT_ORIG = L"WH_MW_RGTV_FULLROWSELECT";

static const wchar_t* PROP_RG_REBAR_BORDER_ORIG = L"WH_MW_RGRB_BORDER";
static const wchar_t* PROP_RG_REBAR_BANDBORDERS_ORIG = L"WH_MW_RGRB_BANDBORDERS";
static const wchar_t* PROP_RG_REBAR_NODIVIDER_ORIG = L"WH_MW_RGRB_NODIVIDER";

static void RgGlyphIconClearCache();

static std::atomic<UINT> g_navHoverFadeResetMessage{0};
static constexpr UINT kNavHoverFadeTimerIntervalMs = 16;
static constexpr DOUBLE kNavHoverFadeDurationSeconds = 0.14;

static constexpr DOUBLE kNavHoverFadeOutHoldSeconds = 0.02;

struct NavHoverFadeState {
    HTREEITEM hotItem = nullptr;   // item currently fading in / settled hot
    RECT rect = {};
    DOUBLE startTime = 0.0;
    bool trackingLeave = false;
    bool timerActive = false;
    bool fadingOut = false;  // used only by Regedit's rg_hoverFade -- see RgHoverFadeRetarget
    // hotItem was selected at some point while hot -- comctl32 paints a
    // selected+hot row as TREIS_HOTSELECTED, not the plain hot state
    // DrawRoundedItemBg's pill logic reacts to, so no pill of ours was ever
    // shown for it (see the exclusion check below). Stays excluded from
    // fading out even after a later deselect, since a live TVIS_SELECTED
    // check alone can't catch that after the fact.
    bool hotEverSelected = false;

    // The item the mouse just left, fading out independently of whatever is
    // now fading in via hotItem -- lets a direct hop from one item to its
    // neighbor show both animations at once instead of the old item just
    // vanishing. Bounded to one slot: a third item arriving before this
    // one's fade-out finishes cuts it short rather than queuing it.
    HTREEITEM outItem = nullptr;
    RECT outRect = {};  // exact pill bounds, not the narrower label bounds
    DOUBLE outStartTime = 0.0;
};

static float NavFadeCurveProgress(
    DOUBLE startTime, DOUBLE now, bool reverse, DOUBLE holdSeconds = 0.0)
{
    if (startTime <= 0.0)
        return reverse ? 0.f : 1.f;

    DOUBLE elapsed = now - startTime;
    if (holdSeconds > 0.0) {
        if (elapsed <= holdSeconds)
            return reverse ? 1.f : 0.f;
        elapsed -= holdSeconds;
    }
    float t;
    if (elapsed <= 0.0)
        t = 0.f;
    else if (elapsed >= kNavHoverFadeDurationSeconds)
        t = 1.f;
    else {
        t = static_cast<float>(elapsed / kNavHoverFadeDurationSeconds);
        t = t * t * (3.f - 2.f * t);
    }
    return reverse ? (1.f - t) : t;
}

static float NavHoverFadeProgress(
    const NavHoverFadeState& state, DOUBLE now)
{
    if (!state.hotItem)
        return 0.f;
    // Hold applies only while actually fading out -- the nav pane never
    // reaches this function with fadingOut true (its own fade-out reads
    // through the dedicated outItem/NavHoverFadeOutProgress pair instead),
    // so this only ever matters for Regedit's rg_hoverFade, the sole
    // remaining caller that reuses this same field for both directions.
    return NavFadeCurveProgress(state.startTime, now, state.fadingOut,
        state.fadingOut ? kNavHoverFadeOutHoldSeconds : 0.0);
}

static bool IsTreeItemPressed(HWND hwnd, LPCRECT itemRect);

static bool TreeHoverCursorClientPoint(HWND hwnd, POINT* point)
{
    POINT screen = {};
    RECT client = {};
    if (!point || !GetCursorPos(&screen) || WindowFromPoint(screen) != hwnd ||
        !ScreenToClient(hwnd, &screen) || !GetClientRect(hwnd, &client) ||
        !PtInRect(&client, screen)) {
        return false;
    }
    *point = screen;
    return true;
}

static D2D1_COLOR_F ColorFAlpha(COLORREF c, float alpha = 1.f)
{
    return D2D1::ColorF(
        GetRValue(c) / 255.f,
        GetGValue(c) / 255.f,
        GetBValue(c) / 255.f,
        alpha);
}

struct TreeItemPressedCache {
    DWORD tick = 0;
    HWND hwnd = nullptr;
    POINT clientPt = {};
    bool havePt = false;
};
static thread_local TreeItemPressedCache s_treeItemPressedCache;

struct TreePressedHoldState {
    HWND hwnd = nullptr;
    HTREEITEM item = nullptr;
    POINT clientPt = {};
    RECT invalidateRect = {};
    ULONGLONG holdUntil = 0;
    bool trackingPress = false;
    bool holding = false;
    bool selectedAtPress = false;
};

static thread_local TreePressedHoldState s_treePressedHoldState;
static constexpr UINT kTreePressedHoldDurationMs = 84;
static int g_treePressedHoldTimerTag;

static UINT_PTR TreePressedHoldTimerId()
{
    return reinterpret_cast<UINT_PTR>(&g_treePressedHoldTimerTag);
}

static bool TreePressedHoldHitTest(HWND hwnd, LPARAM lParam,
                                  HTREEITEM* item, POINT* clientPt,
                                  RECT* invalidateRect)
{
    if (!hwnd || !item || !clientPt || !invalidateRect)
        return false;

    TVHITTESTINFO hit = {};
    hit.pt.x = static_cast<SHORT>(LOWORD(lParam));
    hit.pt.y = static_cast<SHORT>(HIWORD(lParam));
    const HTREEITEM hitItem = TreeView_HitTest(hwnd, &hit);
    if (!hitItem || (hit.flags & TVHT_NOWHERE))
        return false;

    RECT rect = {};
    if (!TreeView_GetItemRect(hwnd, hitItem, &rect, FALSE))
        return false;

    *item = hitItem;
    *clientPt = hit.pt;
    *invalidateRect = rect;
    return true;
}

static void TreePressedHoldReset(HWND hwnd, bool invalidate)
{
    TreePressedHoldState& state = s_treePressedHoldState;
    if (!state.hwnd || (hwnd && state.hwnd != hwnd))
        return;

    KillTimer(state.hwnd, TreePressedHoldTimerId());
    if (invalidate && IsWindow(state.hwnd) &&
        !IsRectEmpty(&state.invalidateRect)) {
        InvalidateRect(state.hwnd, &state.invalidateRect, FALSE);
    }
    state = {};
}

static void TreePressedHoldCancelVisible(HWND hwnd, bool invalidate)
{
    const TreePressedHoldState& state = s_treePressedHoldState;
    if (state.hwnd != hwnd || !state.holding)
        return;
    // EnsureVisible and layout messages also arrive after clicking the
    // current selection. Cancel only if the held row really moved/disappeared.
    RECT currentRect = {};
    if (!TreeView_GetItemRect(hwnd, state.item, &currentRect, FALSE) ||
        !EqualRect(&state.invalidateRect, &currentRect)) {
        TreePressedHoldReset(hwnd, invalidate);
    }
}

static void TreePressedHoldBegin(HWND hwnd, LPARAM lParam)
{
    TreePressedHoldReset(nullptr, true);

    HTREEITEM item = nullptr;
    POINT point = {};
    RECT rect = {};
    if (!TreePressedHoldHitTest(hwnd, lParam, &item, &point, &rect)) {
        return;
    }

    s_treePressedHoldState.hwnd = hwnd;
    s_treePressedHoldState.item = item;
    s_treePressedHoldState.clientPt = point;
    s_treePressedHoldState.invalidateRect = rect;
    s_treePressedHoldState.selectedAtPress =
        (TreeView_GetItemState(hwnd, item, TVIS_SELECTED) & TVIS_SELECTED) != 0;
    s_treePressedHoldState.trackingPress = true;
}

static void TreePressedHoldCommit(HWND hwnd, LPARAM lParam)
{
    TreePressedHoldState& state = s_treePressedHoldState;
    if (state.hwnd != hwnd || !state.trackingPress) {
        return;
    }

    HTREEITEM item = nullptr;
    POINT point = {};
    RECT rect = {};
    if (!TreePressedHoldHitTest(hwnd, lParam, &item, &point, &rect) ||
        item != state.item) {
        TreePressedHoldReset(hwnd, true);
        return;
    }

    state.clientPt = point;
    state.invalidateRect = rect;
    state.trackingPress = false;
    state.holding = true;
    state.holdUntil = GetTickCount64() + kTreePressedHoldDurationMs;
    if (!SetTimer(hwnd, TreePressedHoldTimerId(),
                  kTreePressedHoldDurationMs, nullptr)) {
        TreePressedHoldReset(hwnd, true);
        return;
    }
    InvalidateRect(hwnd, &state.invalidateRect, FALSE);
}

static void TreePressedHoldInvalidateItem(HWND hwnd, HTREEITEM item)
{
    const TreePressedHoldState& state = s_treePressedHoldState;
    if (state.hwnd == hwnd && state.item == item)
        TreePressedHoldReset(hwnd, true);
}

static void TreePressedHoldTimerTick(HWND hwnd)
{
    TreePressedHoldState& state = s_treePressedHoldState;
    if (state.hwnd != hwnd || !state.holding) {
        KillTimer(hwnd, TreePressedHoldTimerId());
        return;
    }

    const ULONGLONG now = GetTickCount64();
    if (now < state.holdUntil) {
        const UINT remaining = static_cast<UINT>(state.holdUntil - now);
        SetTimer(hwnd, TreePressedHoldTimerId(), (std::max)(1u, remaining), nullptr);
        return;
    }
    TreePressedHoldReset(hwnd, true);
}

static bool IsTreeItemPressed(HWND hwnd, LPCRECT itemRect)
{
    if (!hwnd || !itemRect)
        return false;

    if (!(GetKeyState(VK_LBUTTON) & 0x8000)) {
        TreePressedHoldState& hold = s_treePressedHoldState;
        if (hold.hwnd != hwnd ||
            (!hold.trackingPress && !hold.holding)) {
            return false;
        }

        // Explorer's TreeView consumes button-up inside its modal
        // WM_LBUTTONDOWN tracking loop and repaints selection before that
        // outer message returns. Keep the original item pressed across this
        // intermediate repaint so selected never flashes between the native
        // pressed frame and the post-release hold.
        const bool paintsHeldRow =
            itemRect->bottom > hold.invalidateRect.top &&
            itemRect->top < hold.invalidateRect.bottom;
        return paintsHeldRow &&
            PtInRect(&hold.invalidateRect, hold.clientPt) &&
            (hold.trackingPress || GetTickCount64() < hold.holdUntil);
    }

    const DWORD now = GetTickCount();
    TreeItemPressedCache& c = s_treeItemPressedCache;
    if (c.tick != now || c.hwnd != hwnd) {
        c.tick = now;
        c.hwnd = hwnd;
        POINT cursor = {};
        c.havePt = GetCursorPos(&cursor) && ScreenToClient(hwnd, &cursor);
        c.clientPt = cursor;
    }
    if (!c.havePt)
        return false;

    const TreePressedHoldState& tracked = s_treePressedHoldState;
    if (tracked.hwnd == hwnd && tracked.trackingPress) {
        // The themed background rect can omit a few pixels of the row's
        // horizontal margins/indentation even though TreeView_HitTest treats
        // that point as part of the item. Match the paint rect to the tracked
        // row vertically, but test the cursor against the full item rect that
        // came from TVM_GETITEMRECT(FALSE), so edge/icon clicks get the same
        // pressed feedback as clicks over the label.
        const bool paintsTrackedRow =
            itemRect->bottom > tracked.invalidateRect.top &&
            itemRect->top < tracked.invalidateRect.bottom;
        return paintsTrackedRow &&
               PtInRect(&tracked.invalidateRect, c.clientPt);
    }

    return PtInRect(itemRect, c.clientPt);
}

static bool TreePressedFillSelected(HWND hwnd, LPCRECT itemRect,
    bool selected, bool pressed)
{
    const TreePressedHoldState& hold = s_treePressedHoldState;
    if (!pressed || !itemRect || hold.hwnd != hwnd ||
        (!hold.trackingPress && !hold.holding) ||
        itemRect->bottom <= hold.invalidateRect.top ||
        itemRect->top >= hold.invalidateRect.bottom) {
        return selected;
    }
    // Selection commits during the native release loop. Keep the original
    // pressed fill across that commit/hold, then use the live selected+hover
    // fill on release. Otherwise Pressed -> PressedSelected -> PointerOverSelected
    // flashes the normal selected fill even though hover never left the row.
    return hold.selectedAtPress;
}

static COLORREF BlendOverColor(COLORREF bg, COLORREF fg, float alpha)
{
    alpha = std::clamp(alpha, 0.f, 1.f);
    auto ch = [alpha](BYTE f, BYTE b) {
        return (BYTE)std::lround(f * alpha + b * (1.f - alpha));
    };
    return RGB(ch(GetRValue(fg), GetRValue(bg)),
               ch(GetGValue(fg), GetGValue(bg)),
               ch(GetBValue(fg), GetBValue(bg)));
}

// WinUI-style scrollbar hover background: one continuous pill running the
// length of the whole bar, built from three independently-painted theme
// parts (top/left arrow, track + thumb body, bottom/right arrow). Each part
// only sees its own rect, so the illusion relies on every part sharing the
// exact same cross-width (inset on the side away from where the thumb sits
// — left for vertical bars, top for horizontal — not trimmed on the other
// side) so the edges line up: square corners on parts that are flush
// against a neighbor, and the rounding only on the two outer corners of
// the arrow parts that cap each end of the bar.
static D2D1_RECT_F ScrollbarHoverStripRect(bool isVert, FLOAT fw, FLOAT fh, FLOAT scale)
{
    // Near side (away from the thumb) trims the empty margin without
    // shrinking to the thumb's own width; far side gets a smaller trim too,
    // since the thumb itself never reaches the true edge. Insets are a
    // fraction of the control's own measured cross-width/height, not a fixed
    // scale-derived pixel count -- some windows (certain native file-picker
    // dialogs) aren't fully per-monitor-v2 aware and render the scrollbar
    // narrower than the DPI standard this was tuned against, and a fixed
    // pixel inset would undershoot there. `scale` only sets the floor so a
    // near-zero rect can't collapse the inset.
    FLOAT crossDim  = isVert ? fw : fh;
    FLOAT nearInset = std::max(crossDim * (4.f / 17.f), 1.f * scale);
    FLOAT farInset  = std::max(crossDim * (1.f / 17.f), 0.5f * scale);
    return isVert
        ? D2D1::RectF(nearInset, 0.f, fw - farInset, fh)
        : D2D1::RectF(0.f, nearInset, fw, fh - farInset);
}

// Flat fill, no rounding: the square middle joining the two arrow caps.
static bool FillScrollbarHoverStrip(Gdiplus::Graphics& graphics, bool isVert,
    FLOAT fw, FLOAT fh, FLOAT scale, COLORREF color)
{
    const D2D1_RECT_F rect = ScrollbarHoverStripRect(isVert, fw, fh, scale);
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillRectangle(&brush, Gdiplus::RectF(
            rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top)) == Gdiplus::Ok;
}

enum class ScrollbarCapEdge { Top, Bottom, Left, Right };

// Makes a themed part atomic: its erase, background, border, and glyph are
// committed together. UxTheme owns the temporary surface, so this adds no
// cache or HWND lifecycle.
class AtomicThemePaintBuffer
{
public:
    AtomicThemePaintBuffer(HDC target, LPCRECT rect, bool enabled)
        : m_paint(target)
    {
        if (!enabled || !target || !rect)
            return;
        BP_PAINTPARAMS params = {sizeof(params)};
        m_buffer = BeginBufferedPaint(
            target, rect, BPBF_TOPDOWNDIB, &params, &m_paint);
        if (!m_buffer || !m_paint) {
            if (m_buffer)
                EndBufferedPaint(m_buffer, FALSE);
            m_buffer = nullptr;
            m_paint = target;
        }
    }

    ~AtomicThemePaintBuffer()
    {
        if (m_buffer)
            EndBufferedPaint(m_buffer, m_commit);
    }

    AtomicThemePaintBuffer(const AtomicThemePaintBuffer&) = delete;
    AtomicThemePaintBuffer& operator=(const AtomicThemePaintBuffer&) = delete;

    HDC GetDC() const { return m_paint; }
    void Commit() { m_commit = TRUE; }

private:
    HDC m_paint = nullptr;
    HPAINTBUFFER m_buffer = nullptr;
    BOOL m_commit = FALSE;
};

static bool FillScrollbarRoundedRect(Gdiplus::Graphics& graphics,
    const Gdiplus::RectF& bounds, FLOAT radius, COLORREF color)
{
    Gdiplus::GraphicsPath path;
    if (!RoundedHdcAddPath(path, bounds, radius, true, true, true, true))
        return false;
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillPath(&brush, &path) == Gdiplus::Ok;
}

// Same strip rect as FillScrollbarHoverStrip, rounding only the outer end.
static bool FillScrollbarHoverCap(Gdiplus::Graphics& graphics, bool isVert,
    FLOAT fw, FLOAT fh, FLOAT scale, ScrollbarCapEdge cap, COLORREF color)
{
    D2D1_RECT_F rect = ScrollbarHoverStripRect(isVert, fw, fh, scale);

    // Extra inset on just the outer/rounded edge — pulls the cap in from
    // the control's true edge so the curve sits closer to the arrow glyph
    // instead of reaching all the way out. Doesn't touch the cross-width
    // (left/right for vertical caps, top/bottom for horizontal), so the
    // radius below is unaffected.
    FLOAT capInset = 1.f * scale;
    switch (cap) {
    case ScrollbarCapEdge::Top:    rect.top    += capInset; break;
    case ScrollbarCapEdge::Bottom: rect.bottom -= capInset; break;
    case ScrollbarCapEdge::Left:   rect.left   += capInset; break;
    case ScrollbarCapEdge::Right:  rect.right  -= capInset; break;
    }

    FLOAT r = isVert ? (rect.right - rect.left) / 2.f : (rect.bottom - rect.top) / 2.f;
    if (r <= 0.f) return false;

    const bool top = cap == ScrollbarCapEdge::Top;
    const bool bottom = cap == ScrollbarCapEdge::Bottom;
    const bool left = cap == ScrollbarCapEdge::Left;
    const bool right = cap == ScrollbarCapEdge::Right;
    Gdiplus::GraphicsPath path;
    if (!RoundedHdcAddPath(path, Gdiplus::RectF(
            rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top), r,
            top || left, top || right, bottom || right, bottom || left))
        return false;
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillPath(&brush, &path) == Gdiplus::Ok;
}

static bool PaintScrollbarArrowFallbackGdip(Gdiplus::Graphics& graphics,
    ScrollbarCapEdge edge, FLOAT cx, FLOAT cy, FLOAT scale,
    bool pressed, COLORREF color)
{
    const FLOAT pressScale = pressed ? 0.875f : 1.0f;
    const FLOAT halfW = 3.0f * scale * pressScale;
    const FLOAT halfH = 2.0f * scale * pressScale;
    Gdiplus::PointF points[3] = {};
    switch (edge) {
    case ScrollbarCapEdge::Top:
        points[0] = {cx - halfW, cy + halfH};
        points[1] = {cx, cy - halfH};
        points[2] = {cx + halfW, cy + halfH};
        break;
    case ScrollbarCapEdge::Bottom:
        points[0] = {cx - halfW, cy - halfH};
        points[1] = {cx, cy + halfH};
        points[2] = {cx + halfW, cy - halfH};
        break;
    case ScrollbarCapEdge::Left:
        points[0] = {cx + halfH, cy - halfW};
        points[1] = {cx - halfH, cy};
        points[2] = {cx + halfH, cy + halfW};
        break;
    case ScrollbarCapEdge::Right:
        points[0] = {cx - halfH, cy - halfW};
        points[1] = {cx + halfH, cy};
        points[2] = {cx - halfH, cy + halfW};
        break;
    }
    Gdiplus::Pen pen(GdipColor(color), std::max(1.0f, 1.35f * scale));
    if (pen.GetLastStatus() != Gdiplus::Ok)
        return false;
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    return graphics.DrawLines(&pen, points, ARRAYSIZE(points)) == Gdiplus::Ok;
}

static const wchar_t kSearchIconGlyph[] = L"\uE721"; // Segoe Fluent/MDL2 "Search"

static bool RoundedHdcEnsureGdipLocked()
{
    if (g_roundedHdcGdip.ready)
        return true;
    if (g_roundedHdcGdip.startupAttempted ||
        g_gdipUnloading.load(std::memory_order_acquire))
        return false;

    g_roundedHdcGdip.startupAttempted = true;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_roundedHdcGdip.token, &input, nullptr) !=
        Gdiplus::Ok) {
        g_roundedHdcGdip.token = 0;
        return false;
    }
    g_roundedHdcGdip.ready = true;
    return true;
}

static void RoundedHdcGdipShutdown()
{
    std::unique_lock<std::shared_mutex> lock(g_roundedHdcGdipMutex);
    if (g_roundedHdcGdip.token) {
        Gdiplus::GdiplusShutdown(g_roundedHdcGdip.token);
        g_roundedHdcGdip.token = 0;
    }
    g_roundedHdcGdip.ready = false;
    g_roundedHdcGdip.startupAttempted = false;
}

static bool RoundedHdcAddPath(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& bounds, float radius,
    bool roundTopLeft = true, bool roundTopRight = true,
    bool roundBottomRight = true, bool roundBottomLeft = true)
{
    radius = std::min(radius, std::min(bounds.Width, bounds.Height) * 0.5f);
    if (radius <= 0.0f ||
        !(roundTopLeft || roundTopRight || roundBottomRight || roundBottomLeft)) {
        path.AddRectangle(bounds);
        return path.GetLastStatus() == Gdiplus::Ok;
    }

    const float left = bounds.X, top = bounds.Y;
    const float right = bounds.GetRight(), bottom = bounds.GetBottom();
    const float tl = roundTopLeft ? radius : 0.0f;
    const float tr = roundTopRight ? radius : 0.0f;
    const float br = roundBottomRight ? radius : 0.0f;
    const float bl = roundBottomLeft ? radius : 0.0f;

    path.AddLine(left + tl, top, right - tr, top);
    if (tr > 0.0f)
        path.AddArc(right - tr * 2, top, tr * 2, tr * 2, 270.0f, 90.0f);

    path.AddLine(right, top + tr, right, bottom - br);
    if (br > 0.0f)
        path.AddArc(right - br * 2, bottom - br * 2, br * 2, br * 2, 0.0f, 90.0f);

    path.AddLine(right - br, bottom, left + bl, bottom);
    if (bl > 0.0f)
        path.AddArc(left, bottom - bl * 2, bl * 2, bl * 2, 90.0f, 90.0f);

    path.AddLine(left, bottom - bl, left, top + tl);
    if (tl > 0.0f)
        path.AddArc(left, top, tl * 2, tl * 2, 180.0f, 90.0f);

    path.CloseFigure();
    return path.GetLastStatus() == Gdiplus::Ok;
}

static constexpr LPCWSTR kAppliedThemeProp = L"Win32UIModernizer.AppliedTheme";

static int GetKnownThemeId(LPCWSTR pszSubAppName)
{
    if (!pszSubAppName) return 1;
    if (pszSubAppName[0] == L'\0') return 2;
    if (_wcsicmp(pszSubAppName, L"Explorer") == 0) return 3;
    if (_wcsicmp(pszSubAppName, L"DarkMode_Explorer") == 0) return 4;
    if (_wcsicmp(pszSubAppName, L"DarkMode_CFD") == 0) return 5;
    if (_wcsicmp(pszSubAppName, L"DarkMode_ItemsView") == 0) return 6;
    return 0;
}

static int GetKnownSubId(LPCWSTR pszSubIdList)
{
    if (!pszSubIdList) return 1;
    if (pszSubIdList[0] == L'\0') return 2;
    return 0;
}

static UINT_PTR GetKnownThemeSignature(LPCWSTR pszSubAppName, LPCWSTR pszSubIdList)
{
    int themeId = GetKnownThemeId(pszSubAppName);
    int subId = GetKnownSubId(pszSubIdList);
    if (!themeId || !subId) return 0;
    return ((UINT_PTR)themeId << 8) | (UINT_PTR)subId;
}

static bool IsKnownWindowThemeApplied(HWND hwnd, LPCWSTR pszSubAppName, LPCWSTR pszSubIdList)
{
    if (!hwnd) return false;
    UINT_PTR sig = GetKnownThemeSignature(pszSubAppName, pszSubIdList);
    return sig && (UINT_PTR)GetPropW(hwnd, kAppliedThemeProp) == sig;
}

static LONG NativeDrawTextWidth(HDC hdc, LPCWSTR text, int length)
{
    if (length <= 0)
        return 0;
    RECT rc = {};
    const auto drawText = DrawTextW_orig ? DrawTextW_orig : DrawTextW;
    if (!drawText(hdc, text, length, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX))
        return LONG_MAX;
    return rc.right - rc.left;
}

static bool RgListTextDWrite(HDC hdc, LPCWSTR text, INT count, LPRECT rect,
    UINT format, INT* result);

// ============================================================================
// Registry Editor modernization (RegeditSection)
// ============================================================================
// TryApplyToWindow_Regedit() styles each control (TV/LV/Header/Search) via a
// dedicated subclass, installed on window creation. TreeView rendering uses
// D2D via BindDC; horizontal scroll artifacts are prevented by WM_HSCROLL in
// RgTVSubclassProc forcing a full RedrawWindow after every ScrollWindowEx
// BitBlt.
// ============================================================================

static bool IsCurrentProcessRegedit()
{
    static std::atomic<int> cached{ -1 };
    int val = cached.load(std::memory_order_relaxed);
    if (val == -1)
    {
        wchar_t path[MAX_PATH] = {};
        GetModuleFileNameW(nullptr, path, MAX_PATH);
        wchar_t* name = wcsrchr(path, L'\\');
        val = (name && _wcsicmp(name + 1, L"regedit.exe") == 0) ? 1 : 0;
        cached.store(val, std::memory_order_relaxed);
    }
    return val == 1;
}

// Whole-subsystem gate for every dark/light decision below. Regedit is
// always a single top-level process, so exclusion here always means "this
// process" -- no per-hwnd/file-picker narrowing needed like the shared
// hooks elsewhere. RegeditSection has its own complete light-mode
// rendering at every call site, so this safely routes an excluded
// regedit.exe through it instead of leaving anything half-applied.
static bool RgIsDarkMode()
{
    // A contrast theme brings its own colors, as ShouldCustomDarkModeBeActive.
    return !g_darkModeExcluded.load(std::memory_order_acquire) && IsSystemDarkMode() &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

// ---------------------------------------------------------------------------
// Regedit palette (mode-aware)
// ---------------------------------------------------------------------------
// Dark
// The value list card: WinUI's CardBackgroundFillColorSecondary over the
// dark base.
static constexpr COLORREF kRgDkLVBk       = WinUI::FlattenOver(
    WinUI::Dark::CardBackgroundFillColorSecondary, WinUI::Dark::SolidBackgroundFillColorBase);
static_assert(kRgDkLVBk == RGB(0x27, 0x27, 0x27));
static constexpr COLORREF kRgDkHdrText    = RGB(180, 180, 180);
static constexpr COLORREF kRgDkMenuBk     = Win32MainDark;   // universal dark bg
static constexpr COLORREF kRgDkTVText     = RGB(255, 255, 255);
static constexpr COLORREF kRgDkTVBk       = Win32MainDark;   // universal dark bg, matches Mica dark base
static constexpr float    kRgDkMicaBase   = GetRValue(Win32MainDark) / 255.0f;
// Light
static constexpr COLORREF kRgLtLVBk       = RGB(249, 249, 249);
static constexpr COLORREF kRgLtHdrText    = RGB(60, 60, 60);
static constexpr COLORREF kRgLtTVText     = RGB(0, 0, 0);
static constexpr COLORREF kRgLtTVBk       = RGB(243, 243, 243); // matches Mica light base
static constexpr float    kRgLtMicaBase   = 243.0f / 255.0f;

// The address bar follows WinUI's AutoSuggestBox/TextBox
// (microsoft-ui-xaml controls/dev/CommonStyles/TextBox_themeresources.xaml):
// TextControlBackground, ...PointerOver and ...Focused are
// ControlFillColorDefault, ControlFillColorSecondary and
// ControlFillColorInputActive, flattened over regedit's background.
enum RgSearchState { kRgSearchRest, kRgSearchHot, kRgSearchFocused };

static constexpr COLORREF RgSearchFill(bool dark, RgSearchState state)
{
    const WinUI::ThemeColor& fill = state == kRgSearchFocused ? WinUI::ControlFillColorInputActive
        : state == kRgSearchHot ? WinUI::ControlFillColorSecondary
        : WinUI::ControlFillColorDefault;
    return WinUI::FlattenOver(fill(dark), dark ? kRgDkTVBk : kRgLtTVBk);
}

// ---------------------------------------------------------------------------
// Layout constants (logical px at 96 DPI)
// ---------------------------------------------------------------------------
static constexpr int   kRgSearchHeightBase = 23;
static constexpr int   kRgSearchWidthPct   = 65;
static constexpr int   kRgSearchBarGap     = 6;
static constexpr int   kRgAccentLineH      = 2;
static constexpr int   kRgRestLineH        = 1;
static constexpr int   kRgItemHeightDip   = 32;
static constexpr int   kRgTVIndentDip     = 16;
static constexpr int   kRgTVHMargin       = 4;
static constexpr int   kRgTVLeftInset      = 8;
static constexpr float kRgItemBackplateInsetX = 4.f;
static constexpr float kRgItemBackplateInsetY = 2.f;
static constexpr float kRgItemPillWidthDip = 3.f;
static constexpr float kRgItemPillHeightDip = 16.f;
static constexpr wchar_t kRgOriginalTreeIndentProp[] = L"RegistryEditorModernizer.TreeIndent";

static void RgApplyTreeMetrics(HWND hwnd)
{
    const UINT dpi = GetDpiForWindow(hwnd);
    if (GetPropW(hwnd, kRgOriginalTreeIndentProp))
        TreeView_SetIndent(hwnd, MulDiv(kRgTVIndentDip, dpi, 96));
    TreeView_SetItemHeight(hwnd, MulDiv(kRgItemHeightDip, dpi, 96));
}

// Search bar magnifying-glass icon (same glyph as the Explorer rebar's
// SearchBox, see kSearchIconGlyph) -- shared between RgApplySearchStyle's
// EM_SETMARGINS text inset and RgDrawSearchOverlay's icon rect so they
// can't drift apart. 12 px is AutoSuggestBoxIconFontSize; the icon keeps its
// center (13 px) and the text keeps its start (27 px).
static constexpr int   kRgSearchIconLeftPad = 7;
static constexpr int   kRgSearchIconSize    = 12;
static constexpr int   kRgSearchIconGap     = 8;

// Nudges just the EDITED TEXT down within the search pill, without moving
// the pill itself: the actual Edit HWND is made kRgSearchTextNudge*2 px
// taller than the visible pill (growing downward, past the rounded
// background), while the rounded region/border/icon all keep using the
// original, unpadded height (rg_searchVisibleH). Windows centers a single-
// line edit's text within the control's real (now taller) client rect, so
// the visible half of that extra height reads as the text shifting down --
// the invisible other half is clipped away by SetWindowRgn. Conceptually
// the same "padding baked into something's size to shift what's rendered"
// idea as the Fluent Pin icon's image-list margin trick, just applied to a
// window's height instead of an image cell's width (there's no vertical
// equivalent of EM_SETMARGINS for single-line edits).
static constexpr int   kRgSearchTextNudge = 2;

static constexpr UINT  kRgTVAnimTimerId = 0xCC6410;

static constexpr UINT   kRgPillAnimTimerId = 0xCC6411;
static constexpr UINT   kRgFlushMenuTimerId = 0xCC6412;  // 200ms expand with overshoot
// Hosted on rg_hwndTV itself (mouse messages arrive there directly), unlike
// the three timers above which live on rg_hwndMain (NM_CUSTOMDRAW/
// TVN_DELETEITEM are sent to the tree's parent).
static constexpr UINT   kRgHoverFadeTimerId = 0xCC6413;

// ---------------------------------------------------------------------------
// Regedit pill expand animation state (UI-thread only)
// ---------------------------------------------------------------------------
static DOUBLE     rg_pillAnimStart = 0.0;
static HTREEITEM  rg_pillAnimItem  = nullptr;
static HTREEITEM  rg_pillAnimPrevItem = nullptr;
static float      rg_pillOutgoingScale = 1.0f;
static float      rg_pillOutgoingStartOpacity = 1.0f;
static float      rg_pillIncomingStartScale = 0.0f;
static float      rg_pillIncomingStartOpacity = 0.0f;

// ---------------------------------------------------------------------------
// Regedit per-item chevron animation state (UI-thread only, no lock)
// ---------------------------------------------------------------------------
struct RgTVItemAnim {
    float current    = 0.f;
    float startAngle = 0.f;
    float target     = 0.f;
    DWORD startTick  = 0;
    RECT  rect       = {};
};
static std::unordered_map<HTREEITEM, RgTVItemAnim> rg_tvAnims;
static DWORD rg_tvLastTick = 0;

// Declared here (ahead of its "real" neighbors further down, alongside
// rg_hwndMain/rg_hwndTV) because RgHoverFadeEnabled below needs it and this
// file has no header -- declaration order is compile order.
static std::atomic<bool> rg_unloading{ false };

// ---------------------------------------------------------------------------
// Regedit tree hover fade (UI-thread only, no lock)
// ---------------------------------------------------------------------------
// Mirrors NavHoverFadeState's design exactly -- same struct type and fade
// curve/constants (kNavHoverFadeDurationSeconds, kNavHoverFadeTimerIntervalMs,
// NavHoverFadeProgress, all pure functions with no hidden state) -- but stored
// as a plain global instead of a window prop.
// NavHoverFadeGetState's GetPropW-based lookup elsewhere (DrawRoundedItemBg's
// isNavPaneTree) treats that prop's mere presence on a window as "this is
// the nav pane", so this must never touch that storage. A plain global is
// also simpler here: regedit has exactly one tree (rg_hwndTV), unlike
// Explorer's multiple nav panes across windows.
static NavHoverFadeState rg_hoverFade;

static bool RgHoverFadeGetPaintRect(
    HWND hwnd, HTREEITEM item, RECT* rect)
{
    return hwnd && item && rect &&
        TreeView_GetItemRect(hwnd, item, rect, FALSE) &&
        rect->right > rect->left && rect->bottom > rect->top;
}

static void RgHoverFadeStopTimer(HWND hwnd)
{
    if (!rg_hoverFade.timerActive)
        return;
    KillTimer(hwnd, kRgHoverFadeTimerId);
    rg_hoverFade.timerActive = false;
}

static void RgHoverFadeClear(HWND hwnd, bool invalidate)
{
    RgHoverFadeStopTimer(hwnd);
    if (invalidate && rg_hoverFade.hotItem)
        InvalidateRect(hwnd, &rg_hoverFade.rect, FALSE);
    rg_hoverFade = NavHoverFadeState{};
}

static bool RgHoverFadeEnabled()
{
    return !rg_unloading.load(std::memory_order_acquire) &&
        g_settings.RegeditSection;
}

// Fades in on hover and out on leave, same bidirectional curve as
// NavHoverFadeRetarget/NavHoverFadeProgress (fadingOut reverses the curve).
// Re-targeting the item currently fading out reverses back into a fade-in
// instead of no-op'ing, same as NavHoverFadeRetarget.
static void RgHoverFadeRetarget(HWND hwnd, HTREEITEM hotItem)
{
    if (rg_hoverFade.hotItem == hotItem && !rg_hoverFade.fadingOut)
        return;
    if (!hotItem) {
        if (rg_hoverFade.fadingOut || !rg_hoverFade.hotItem)
            return;
        if (!SysAnimationsEnabled() || (TreeView_GetItemState(
                hwnd, rg_hoverFade.hotItem, TVIS_SELECTED) & TVIS_SELECTED)) {
            RgHoverFadeClear(hwnd, true);
            return;
        }
        RgHoverFadeStopTimer(hwnd);
        rg_hoverFade.fadingOut = true;
        rg_hoverFade.startTime = TimerGetSeconds();
        if (SetTimer(hwnd, kRgHoverFadeTimerId, kNavHoverFadeTimerIntervalMs, nullptr))
            rg_hoverFade.timerActive = true;
        else
            RgHoverFadeClear(hwnd, true);
        return;
    }

    const bool selected =
        (TreeView_GetItemState(hwnd, hotItem, TVIS_SELECTED) & TVIS_SELECTED);

    if (rg_hoverFade.hotItem)
        InvalidateRect(hwnd, &rg_hoverFade.rect, FALSE);
    RgHoverFadeStopTimer(hwnd);
    rg_hoverFade.fadingOut = false;

    rg_hoverFade.hotItem = hotItem;
    rg_hoverFade.startTime = 0.0;
    if (!RgHoverFadeGetPaintRect(hwnd, hotItem, &rg_hoverFade.rect)) {
        rg_hoverFade = NavHoverFadeState{};
        return;
    }

    // Selected or physically pressed: show the highlight immediately, same
    // as NavHoverFadeRetarget -- no fade racing a click or a state the
    // background tint already renders at full strength.
    const bool animate = SysAnimationsEnabled() && !selected &&
        !IsTreeItemPressed(hwnd, &rg_hoverFade.rect);
    if (animate)
        rg_hoverFade.startTime = TimerGetSeconds();

    InvalidateRect(hwnd, &rg_hoverFade.rect, FALSE);
    if (animate) {
        if (SetTimer(hwnd, kRgHoverFadeTimerId, kNavHoverFadeTimerIntervalMs, nullptr))
            rg_hoverFade.timerActive = true;
        else
            rg_hoverFade.startTime = 0.0;
    }
}

static void RgHoverFadeHandleMouseMove(HWND hwnd, LPARAM lParam)
{
    if (!RgHoverFadeEnabled()) {
        RgHoverFadeClear(hwnd, true);
        return;
    }

    TVHITTESTINFO hit = {};
    hit.pt.x = static_cast<SHORT>(LOWORD(lParam));
    hit.pt.y = static_cast<SHORT>(HIWORD(lParam));
    HTREEITEM item = TreeView_HitTest(hwnd, &hit);
    if (rg_hoverFade.hotItem == item && !rg_hoverFade.fadingOut) {
        if (!rg_hoverFade.trackingLeave) {
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            rg_hoverFade.trackingLeave = TrackMouseEvent(&tme) != FALSE;
        }
        return;
    }
    RgHoverFadeRetarget(hwnd, item);
    if (!rg_hoverFade.trackingLeave) {
        TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
        rg_hoverFade.trackingLeave = TrackMouseEvent(&tme) != FALSE;
    }
}

static void RgHoverFadeSyncCursor(HWND hwnd, bool rearmLeave)
{
    if (!rg_hoverFade.hotItem)
        return;
    if (rearmLeave)
        rg_hoverFade.trackingLeave = false;
    POINT point = {};
    if (!TreeHoverCursorClientPoint(hwnd, &point)) {
        RgHoverFadeRetarget(hwnd, nullptr);
        return;
    }
    const RECT previousRect = rg_hoverFade.rect;
    RECT currentRect = {};
    if (RgHoverFadeGetPaintRect(hwnd, rg_hoverFade.hotItem, &currentRect) &&
        !EqualRect(&previousRect, &currentRect)) {
        InvalidateRect(hwnd, &previousRect, FALSE);
        InvalidateRect(hwnd, &currentRect, FALSE);
        rg_hoverFade.rect = currentRect;
    }
    RgHoverFadeHandleMouseMove(hwnd, MAKELPARAM(point.x, point.y));
}

static void RgHoverFadeTimerTick(HWND hwnd)
{
    if (!rg_hoverFade.timerActive)
        return;
    if (!RgHoverFadeEnabled()) {
        RgHoverFadeClear(hwnd, !rg_unloading.load(std::memory_order_acquire));
        return;
    }
    if (!SysAnimationsEnabled()) {
        if (rg_hoverFade.fadingOut) {
            RgHoverFadeClear(hwnd, true);
        } else {
            rg_hoverFade.startTime = 0.0;
            RgHoverFadeStopTimer(hwnd);
            InvalidateRect(hwnd, &rg_hoverFade.rect, FALSE);
        }
        return;
    }

    const DOUBLE now = TimerGetSeconds();
    RECT previousRect = rg_hoverFade.rect;
    if (!RgHoverFadeGetPaintRect(hwnd, rg_hoverFade.hotItem, &rg_hoverFade.rect)) {
        RgHoverFadeClear(hwnd, true);
        return;
    }
    if (!EqualRect(&previousRect, &rg_hoverFade.rect))
        InvalidateRect(hwnd, &previousRect, FALSE);
    InvalidateRect(hwnd, &rg_hoverFade.rect, FALSE);

    // Fading out runs kNavHoverFadeOutHoldSeconds longer than fading in
    // (see NavHoverFadeProgress) -- without adding it here too, this would
    // clear rg_hoverFade (and stop painting it) partway through its own
    // held-then-fading curve, popping it off mid-animation.
    const DOUBLE totalDuration = rg_hoverFade.fadingOut
        ? kNavHoverFadeDurationSeconds + kNavHoverFadeOutHoldSeconds
        : kNavHoverFadeDurationSeconds;
    if (now - rg_hoverFade.startTime >= totalDuration) {
        if (rg_hoverFade.fadingOut) {
            RgHoverFadeClear(hwnd, false);
            return;
        }
        rg_hoverFade.startTime = 0.0;
        RgHoverFadeStopTimer(hwnd);
    }
}

static void RgHoverFadeClearAfterGeometryChange(HWND hwnd)
{
    if (!rg_hoverFade.fadingOut || !rg_hoverFade.hotItem)
        return;

    const RECT previousRect = rg_hoverFade.rect;
    RECT currentRect = {};
    const bool currentRectValid =
        RgHoverFadeGetPaintRect(hwnd, rg_hoverFade.hotItem, &currentRect);
    InvalidateRect(hwnd, &previousRect, FALSE);
    if (currentRectValid) {
        if (!EqualRect(&previousRect, &currentRect))
            InvalidateRect(hwnd, &currentRect, FALSE);
    } else {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    RgHoverFadeClear(hwnd, false);
}

static bool RgUnionTreeItemRect(HWND tv, HTREEITEM item, RECT* inOut, bool* hasRect)
{
    if (!tv || !item || !inOut || !hasRect)
        return false;

    RECT rc = {};
    *reinterpret_cast<HTREEITEM*>(&rc) = item;
    if (!SendMessage(tv, TVM_GETITEMRECT, FALSE, reinterpret_cast<LPARAM>(&rc)))
        return false;

    if (!*hasRect) {
        *inOut = rc;
        *hasRect = true;
    } else {
        UnionRect(inOut, inOut, &rc);
    }
    return true;
}

static void RgInvalidatePillItems(HWND tv)
{
    if (!tv || !IsWindow(tv)) return;

    RECT dirty = {};
    bool hasRect = false;
    RgUnionTreeItemRect(tv, rg_pillAnimPrevItem, &dirty, &hasRect);
    RgUnionTreeItemRect(tv, rg_pillAnimItem, &dirty, &hasRect);
    if (hasRect)
        InvalidateRect(tv, &dirty, FALSE);
    // Neither item resolved a rect (scrolled off-screen, collapsed away, or
    // removed by a tree rebuild mid-animation) -- nothing to redraw, and a
    // WM_TIMER tick must never fall back to invalidating the whole HWND.
}

// Cached D2D DC render target for TV NM_CUSTOMDRAW (reused via BindDC)
static ID2D1DCRenderTarget* rg_tvCachedRT = nullptr;
// Premultiplied under Mica, so the tree's pixels carry the alpha DWM
// composes over the backdrop; opaque otherwise.
static bool rg_tvCachedRTPremultiplied = false;
static ID2D1SolidColorBrush* rg_tvPillSolidBrush = nullptr;
static ID2D1GradientStopCollection* rg_tvPillGradientStops = nullptr;
static ID2D1LinearGradientBrush* rg_tvPillGradientBrush = nullptr;
static COLORREF rg_tvPillGradientAccent = CLR_INVALID;
static COLORREF rg_tvPillGradientBase = CLR_INVALID;

static void RgResetPillAnimationState()
{
    rg_pillAnimStart = 0.0;
    rg_pillAnimItem = nullptr;
    rg_pillAnimPrevItem = nullptr;
    rg_pillOutgoingScale = 1.0f;
    rg_pillOutgoingStartOpacity = 1.0f;
    rg_pillIncomingStartScale = 0.0f;
    rg_pillIncomingStartOpacity = 0.0f;
}

static PillListViewIndicatorState RgSamplePillAnimation(DOUBLE now)
{
    PillTransitionSnapshot snap;
    snap.outgoingScale = rg_pillOutgoingScale;
    snap.outgoingStartOpacity = rg_pillOutgoingStartOpacity;
    snap.incomingStartScale = rg_pillIncomingStartScale;
    snap.incomingStartOpacity = rg_pillIncomingStartOpacity;
    return PillSampleListViewIndicator(
        snap, (std::max)(0.0, now - rg_pillAnimStart));
}

static void RgReleaseTreePillBrushes()
{
    if (rg_tvPillGradientBrush) {
        rg_tvPillGradientBrush->Release();
        rg_tvPillGradientBrush = nullptr;
    }
    if (rg_tvPillGradientStops) {
        rg_tvPillGradientStops->Release();
        rg_tvPillGradientStops = nullptr;
    }
    if (rg_tvPillSolidBrush) {
        rg_tvPillSolidBrush->Release();
        rg_tvPillSolidBrush = nullptr;
    }
    rg_tvPillGradientAccent = CLR_INVALID;
    rg_tvPillGradientBase = CLR_INVALID;
}

static ID2D1Brush* RgGetTreePillBrush(
    COLORREF accent, COLORREF base, bool gradient,
    float left, float top, float bottom, float opacity)
{
    if (!rg_tvCachedRT)
        return nullptr;

    if (gradient) {
        if (!rg_tvPillGradientBrush ||
            rg_tvPillGradientAccent != accent ||
            rg_tvPillGradientBase != base) {
            if (rg_tvPillGradientBrush) {
                rg_tvPillGradientBrush->Release();
                rg_tvPillGradientBrush = nullptr;
            }
            if (rg_tvPillGradientStops) {
                rg_tvPillGradientStops->Release();
                rg_tvPillGradientStops = nullptr;
            }

            const D2D1_GRADIENT_STOP stops[2] = {
                { 0.0f, D2D1::ColorF(GetRValue(accent) / 255.0f,
                                     GetGValue(accent) / 255.0f,
                                     GetBValue(accent) / 255.0f) },
                { 1.0f, D2D1::ColorF(GetRValue(base) / 255.0f,
                                     GetGValue(base) / 255.0f,
                                     GetBValue(base) / 255.0f) }
            };
            HRESULT hr = rg_tvCachedRT->CreateGradientStopCollection(
                stops, ARRAYSIZE(stops), &rg_tvPillGradientStops);
            if (SUCCEEDED(hr)) {
                hr = rg_tvCachedRT->CreateLinearGradientBrush(
                    D2D1::LinearGradientBrushProperties(
                        D2D1::Point2F(left, top),
                        D2D1::Point2F(left, bottom)),
                    rg_tvPillGradientStops, &rg_tvPillGradientBrush);
            }
            if (FAILED(hr)) {
                if (rg_tvPillGradientBrush) {
                    rg_tvPillGradientBrush->Release();
                    rg_tvPillGradientBrush = nullptr;
                }
                if (rg_tvPillGradientStops) {
                    rg_tvPillGradientStops->Release();
                    rg_tvPillGradientStops = nullptr;
                }
            } else {
                rg_tvPillGradientAccent = accent;
                rg_tvPillGradientBase = base;
            }
        }

        if (rg_tvPillGradientBrush) {
            rg_tvPillGradientBrush->SetStartPoint(D2D1::Point2F(left, top));
            rg_tvPillGradientBrush->SetEndPoint(D2D1::Point2F(left, bottom));
            rg_tvPillGradientBrush->SetOpacity(opacity);
            return rg_tvPillGradientBrush;
        }
    }

    if (!rg_tvPillSolidBrush) {
        const D2D1_COLOR_F color = D2D1::ColorF(
            GetRValue(accent) / 255.0f,
            GetGValue(accent) / 255.0f,
            GetBValue(accent) / 255.0f);
        if (FAILED(rg_tvCachedRT->CreateSolidColorBrush(
                color, &rg_tvPillSolidBrush))) {
            return nullptr;
        }
    }
    rg_tvPillSolidBrush->SetColor(D2D1::ColorF(
        GetRValue(accent) / 255.0f,
        GetGValue(accent) / 255.0f,
        GetBValue(accent) / 255.0f));
    rg_tvPillSolidBrush->SetOpacity(opacity);
    return rg_tvPillSolidBrush;
}

// DPI/dark-mode snapshot for the current TV paint pass, set once at
// CDDS_PREPAINT and reused by every CDDS_ITEMPREPAINT until the next one
// (UI-thread only, same as the rest of this file's paint-time state).
static UINT s_rgTvPaintDpi  = 96;
static int s_rgTvPaintScrollX;
static thread_local HWND t_rgTreeScrollRepaint;

static int RgTreeScrolledLeft(int nativeLeft, int scrollX, int minimum)
{
    // Clamp the resting position, then scroll it with the native content.
    return std::max(minimum, nativeLeft + scrollX) - scrollX;
}
static bool s_rgTvPaintDark = false;
// The tree font with the WinUI face the D2D text uses; valid only when read.
static LOGFONTW s_rgTvPaintFont = {};
static bool s_rgTvPaintFontValid = false;

// A plain tree row (no tint, pill or turning chevron) draws its chevron and
// name from the raster cache, where the row's D2D session would draw them:
// `glyphX` and `textLeft` are relative to rcFull, as in that session. Returns
// false, with nothing drawn, when the row can't use the cache; *textDrawn
// says whether the name was drawn.
static bool RgTreeRowDrawCached(HDC hdc, const RECT& rcFull, bool hasChildren,
    int glyphX, int glyphW, float chevronAngle, int textLeft, int textRight,
    LPCWSTR text, bool dark, UINT dpi, bool* textDrawn)
{
    *textDrawn = false;
    if (!s_rgTvPaintFontValid || GetMapMode(hdc) != MM_TEXT)
        return false;
    const LONG rowH = rcFull.bottom - rcFull.top;
    const int textLen = (int)wcslen(text);
    const bool hasText = textLen > 0 && textRight > textLeft;
    // The session clips at the row, not the text rect: keep a margin so glyph
    // overhang past the rect's edges isn't cut.
    const int margin = MulDiv(kRgTVHMargin, (int)dpi, 96);
    const int padLeft = std::min(margin, std::max(0, textLeft));
    const int padRight = margin;
    const RECT area = {rcFull.left + textLeft - padLeft, rcFull.top,
        rcFull.left + textRight + padRight, rcFull.bottom};
    const LONG width = area.right - area.left;
    if (hasText && !ShellTextRasterUsable(hdc, width, rowH))
        return false;

    if (hasChildren) {
        const RECT cell = {rcFull.left + glyphX, rcFull.top,
            rcFull.left + glyphX + glyphW, rcFull.bottom};
        const int fontSizePx = std::max(1, (int)std::lround(
            kTreeViewChevronGlyphDip * (float)dpi / 96.f));
        if (!DrawChevronGlyphCached(hdc, cell, kChevronGlyphRight, chevronAngle,
                fontSizePx, dark))
            return false;
    }
    if (!hasText) {
        *textDrawn = true;
        return true;
    }
    const WinUI::Color foreground = NavigationItemForegroundColor(dark,
        g_settings.NeutralSelection, dark ? kRgDkTVText : kRgLtTVText, false);
    const COLORREF color = foreground.rgb;
    const UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
    const LOGFONTW& font = s_rgTvPaintFont;
    ShellTextRasterKey key;
    key.text = std::wstring_view(text, textLen);
    key.face = std::wstring_view(font.lfFaceName, wcsnlen(font.lfFaceName, LF_FACESIZE));
    key.values = {static_cast<uint32_t>(font.lfHeight), static_cast<uint32_t>(font.lfWidth),
        static_cast<uint32_t>(font.lfWeight), font.lfItalic, font.lfUnderline,
        font.lfStrikeOut, font.lfCharSet, font.lfQuality, dpi, flags,
        static_cast<uint32_t>(width), static_cast<uint32_t>(rowH),
        static_cast<uint32_t>(padLeft), static_cast<uint32_t>(padRight), foreground.alpha};
    key.color = color;
    key.generation = ShellTextRasterGeneration();
    key.rendererKind = 4;
    const uint64_t hash = key.Hash();
    ShellTextRaster* raster = ShellTextRasterLoad(width, rowH, key, hash, nullptr);
    if (!raster) {
        raster = ShellTextRasterRender(width, rowH, color, key, hash, 0,
            [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush*) {
                const RECT local = {padLeft, 0, width - padRight, rowH};
                return DrawWinUiStyledTextDWriteInSession(target, &local, text,
                    textLen, font, color, flags, dpi, foreground.alpha / 255.f);
            });
    }
    *textDrawn = raster && ShellTextRasterBlend(hdc, area, *raster);
    return true;
}

// ---------------------------------------------------------------------------
// Regedit globals
// ---------------------------------------------------------------------------
// Set once (first-writer-wins via compare_exchange) at control creation and
// only cleared on teardown -- plain atomics instead of rg_srw (a SRWLOCK)
// since every access is just a single pointer read/write/CAS, and the only
// real cross-thread case is Wh_ModAfterInit's late-attach scan racing the
// UI thread's own window-creation dispatch.
static std::atomic<HWND> rg_hwndMain{ nullptr };
static std::atomic<HWND> rg_hwndTV{ nullptr };
static std::atomic<HWND> rg_hwndLV{ nullptr };
static std::atomic<HWND> rg_hwndHdr{ nullptr };
static std::atomic<HWND> rg_hwndSearch{ nullptr };
static std::atomic<HWND> rg_hwndRebar{ nullptr };
static std::atomic<HWND> rg_hwndToolbar{ nullptr };
static std::atomic<HWND> rg_hwndStatusbar{ nullptr };

// The values list's cells (comctl32 SHThemeDrawText -> DrawTextW, one
// measuring call with DT_CALCRECT and one drawing call each) through the
// same DirectWrite text as Explorer's folder view. Measurements stay native;
// the displayed values are single-line labels with end ellipses.
static bool RgIsValuesList(HWND hwnd)
{
    return hwnd && hwnd == rg_hwndLV.load(std::memory_order_acquire);
}

static bool RgValuesListTextPaint(HDC dc, UINT flags)
{
    if (!dc || !RgIsValuesList(t_rgListPaintHwnd) || g_glowEntry ||
        rg_unloading.load(std::memory_order_acquire) || (flags & (DT_CALCRECT | DT_MODIFYSTRING)))
        return false;
    const HWND target = WindowFromDC(dc);
    return !target || target == t_rgListPaintHwnd;
}

static UINT RgValuesListTextFlags(UINT flags)
{
    // Report view has already placed wrapping calls at the right baseline.
    // Do not activate their previously ignored vertical alignment flags.
    if (!(flags & DT_SINGLELINE))
        flags &= ~(DT_VCENTER | DT_BOTTOM);
    return (flags & ~(DT_WORDBREAK | DT_EDITCONTROL | DT_WORD_ELLIPSIS | DT_PATH_ELLIPSIS |
        DT_EXPANDTABS | DT_TABSTOP)) |
        DT_SINGLELINE | DT_END_ELLIPSIS;
}

static std::wstring_view RgSingleLineText(std::wstring_view text, std::wstring& storage)
{
    constexpr std::wstring_view breaks = L"\r\n\v\f\u0085\u2028\u2029";
    const size_t first = text.find_first_of(breaks);
    if (first == std::wstring_view::npos)
        return text;
    storage.reserve(text.size());
    storage.assign(text.substr(0, first));
    for (size_t i = first; i < text.size(); ++i) {
        const wchar_t ch = text[i];
        storage.push_back(breaks.find(ch) != std::wstring_view::npos ? L' ' : ch);
        if (ch == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n')
            ++i;
    }
    return storage;
}

static UINT RgPrepareValuesListLabel(LPCWSTR& text, int& count, UINT flags,
    RECT& rect, std::wstring& storage)
{
    const auto label = RgSingleLineText(
        std::wstring_view(text, count < 0 ? wcslen(text) : static_cast<size_t>(count)), storage);
    text = label.data();
    count = static_cast<int>(label.size());
    flags = RgValuesListTextFlags(flags);
    // Native report view positions labels as multiline boxes. Use the actual
    // row when centering the single line, not the shifted label rectangle.
    const auto& row = t_rgListTextRow;
    if (!IsRectEmpty(&row) && rect.top >= row.top && rect.bottom <= row.bottom) {
        rect.top = row.top;
        rect.bottom = row.bottom;
        flags = (flags & ~DT_BOTTOM) | DT_VCENTER;
    }
    return flags;
}

static bool RgListTextDWrite(HDC hdc, LPCWSTR text, INT count, LPRECT rect,
    UINT format, INT* result)
{
    if (!g_settings.RegeditSection || GetBkMode(hdc) != TRANSPARENT)
        return false;
    return DrawShellItemTextDWrite(
        hdc, text, count, rect, format, 2, result, 0, 0.0f,
        nullptr, false, false, false, false, 0, true);
}

static std::atomic<bool> rg_searchFocused{ false };
static std::atomic<bool> rg_searchHot{ false };
static std::atomic<int>  rg_searchBarBottom{ 0 };
// The search Edit's true visible height (before the invisible text-nudge
// padding below it) -- RgUpdateSearchRegion/RgDrawSearchOverlay read this
// instead of the window's own (now taller) client rect.
static std::atomic<int>  rg_searchVisibleH{ 0 };

// GDI resources
static HBRUSH rg_lvBkBrush      = nullptr;
static HBRUSH rg_tvBkBrush      = nullptr;
// Address bar fills per RgSearchState.
static HBRUSH rg_searchBkBrush  = nullptr;
static HBRUSH rg_searchHotBrush = nullptr;
static HBRUSH rg_searchFocusBrush = nullptr;
static HFONT  rg_searchTextFont = nullptr;

static RgSearchState RgSearchCurrentState()
{
    if (rg_searchFocused.load(std::memory_order_relaxed)) return kRgSearchFocused;
    if (rg_searchHot.load(std::memory_order_relaxed)) return kRgSearchHot;
    return kRgSearchRest;
}

static HBRUSH RgSearchBrush(RgSearchState state)
{
    return state == kRgSearchFocused ? rg_searchFocusBrush
        : state == kRgSearchHot ? rg_searchHotBrush
        : rg_searchBkBrush;
}
// Header background, light mode only -- dark mode reuses rg_lvBkBrush.
// Lazily created on first light-mode header paint (RgHdrSubclassProc).
static HBRUSH rg_hdrLtBkBrush   = nullptr;
static bool   rg_colorResourcesDark = false;
static bool   rg_colorResourcesMica = false;

// GDI+ resources for the search edit overlay. The actual Edit clipping still
// uses SetWindowRgn; GDI+ is only for the anti-aliased visual stroke/focus line.
struct RgGdipCache {
    ULONG_PTR token = 0;
    bool startupAttempted = false;
    bool ready = false;
};
static RgGdipCache rg_gdip;
static std::mutex rg_gdipMutex;

// Context menu dark mode resources
static HBRUSH rg_menuBkBrush   = nullptr;
static HMODULE rg_hUxtheme     = nullptr;

// Registered at runtime via RegisterWindowMessageW in Wh_ModInit, not fixed
// WM_APP+N values -- both are sent to regedit's own main window (a window
// this mod doesn't own), same collision reasoning as
// Win32UIModernizer.NavHoverFadeReset.
static std::atomic<UINT> g_rgRefreshColorsMessage{0};
static std::atomic<UINT> g_rgResetDividerMessage{0};
static UINT g_rgListRowsMessage;
static bool g_rgListDrawEnabled;
static std::atomic_bool g_rgHideListFocus;

using RgSetPreferredAppMode_T  = int(WINAPI*)(int);
using RgFlushMenuThemes_T      = void(WINAPI*)();
static RgSetPreferredAppMode_T rg_SetPreferredAppMode = nullptr;
static RgFlushMenuThemes_T     rg_FlushMenuThemes     = nullptr;

// SetMenuInfo hook
static decltype(&SetMenuInfo) rg_SetMenuInfo_orig = nullptr;

// SHDefExtractIconW hook -- GlyphIcons setting. regedit's root ("This
// Computer") and folder/key TreeView icons come from imageres.dll via
// SHDefExtractIconW(-109/-3/-4, ...), not from regedit.exe's own resources.
// Not declared in any standard header (shell32 export, resolved via
// GetProcAddress like rg_SetPreferredAppMode above), so the pointer type is
// spelled out here rather than using decltype like the other Rg*_orig hooks.
// RgGlyphIconShouldReplace/RgGlyphIconGetForLoad are defined later in the
// file, next to the glyph-rendering helpers they call.
using RgSHDefExtractIconW_t =
    HRESULT(WINAPI*)(PCWSTR, int, UINT, HICON*, HICON*, UINT);
static RgSHDefExtractIconW_t rg_SHDefExtractIconW_orig = nullptr;
static bool RgGlyphIconShouldReplace(PCWSTR pszIconFile, int iIndex, UINT* outId);
static HICON RgGlyphIconGetForLoad(UINT id, int size, bool dark, COLORREF accent, bool useAccent);
static bool RgThisPcAccentIconDraw(HDC hdc, int x, int y, int cx, int cy,
    bool dark, COLORREF accent);

// PatBlt/ReleaseCapture hooks -- prototype WinUI-style divider drag visual.
// regedit's own OnLButtonDown draws its ghost-line via PatBlt(..., PATINVERT)
// from inside its own modal mouse-tracking loop (confirmed live via WinDbg:
// the call chain is RegEdit::OnLButtonDown -> GDI32!PatBltStub -> PatBlt, and
// ReleaseCapture fires once, right as that loop ends, followed immediately by
// one last PATINVERT call that only erases the final line). Left completely
// untouched: capture, move-tracking, and the post-drag DPI-normalized split
// value it stores on itself before calling its own ResizeWindow -- only the
// PATINVERT paint itself is swapped for a plain accent line.
static decltype(&PatBlt) rg_PatBlt_orig = nullptr;
static decltype(&ReleaseCapture) rg_ReleaseCapture_orig = nullptr;
static std::atomic<bool> rg_dividerDragEnding{false};
static std::atomic<DWORD> rg_dividerActiveThread{0};
static std::atomic<HWND> rg_dividerActiveMain{nullptr};
static std::atomic<bool> rg_dividerNativeFallback{false};
static SRWLOCK rg_dividerStateLock = SRWLOCK_INIT;

class RgDividerStateGuard
{
public:
    RgDividerStateGuard() { AcquireSRWLockExclusive(&rg_dividerStateLock); }
    ~RgDividerStateGuard() { ReleaseSRWLockExclusive(&rg_dividerStateLock); }
    RgDividerStateGuard(const RgDividerStateGuard&) = delete;
    RgDividerStateGuard& operator=(const RgDividerStateGuard&) = delete;
};
// Tracked in SCREEN space (via GetDCOrgEx), not hdc-local coordinates: if
// regedit ever hands us a freshly-obtained hdc with a different origin
// between two PatBlt calls, restoring at a stored logical x,y against the
// new hdc would land in the wrong spot and never actually erase the old line.
static bool rg_dividerHasBackup = false;
static int rg_dividerLastX = 0, rg_dividerLastY = 0, rg_dividerLastW = 0, rg_dividerLastH = 0;

// D2D blend: accent at opacity over dark/light base (opaque, non-layered window)
static D2D1_COLOR_F RgBlendAccent(COLORREF accent, float opacity)
{
    // Premultiplied tree target (Mica): let the render target compose it.
    if (rg_tvCachedRTPremultiplied)
        return { GetRValue(accent) / 255.f, GetGValue(accent) / 255.f,
                 GetBValue(accent) / 255.f, opacity };
    const bool dark = RgIsDarkMode();
    const float base = dark ? kRgDkMicaBase : kRgLtMicaBase;
    const float ar = GetRValue(accent) / 255.f;
    const float ag = GetGValue(accent) / 255.f;
    const float ab = GetBValue(accent) / 255.f;
    return { base + (ar - base) * opacity,
             base + (ag - base) * opacity,
             base + (ab - base) * opacity, 1.0f };
}

static bool RgEnsureGdipLocked()
{
    if (rg_gdip.ready)
        return true;
    if (rg_gdip.startupAttempted ||
        g_gdipUnloading.load(std::memory_order_acquire))
        return false;

    rg_gdip.startupAttempted = true;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&rg_gdip.token, &input, nullptr) !=
        Gdiplus::Ok) {
        rg_gdip.token = 0;
        return false;
    }

    rg_gdip.ready = true;
    return true;
}

static void RgClearGdipLocked()
{
    if (rg_gdip.token) {
        Gdiplus::GdiplusShutdown(rg_gdip.token);
        rg_gdip.token = 0;
    }
    rg_gdip.ready = false;
    rg_gdip.startupAttempted = false;
}

static Gdiplus::Color RgGdipColor(COLORREF color, BYTE alpha = 255)
{
    return Gdiplus::Color(alpha, GetRValue(color), GetGValue(color),
        GetBValue(color));
}

// The value list: a card in the Mica lift shade, or the opaque one.
static COLORREF RgListBackground(bool dark)
{
    if (RgMicaActive())
        return MicaPaneLiftColor(dark);
    return dark ? kRgDkLVBk : kRgLtLVBk;
}

// Mica behind the whole window, the frame extended over the client so the
// black tree and menu bar reveal it; reverted when the mode goes away.
static constexpr wchar_t kRgMicaAppliedProp[] = L"Win32UIModernizer.RgMica";

static void RgApplyBackdrop(HWND main, bool mica)
{
    if (!main || !IsWindow(main))
        return;
    if (mica) {
        const BOOL darkAttr = RgIsDarkMode() ? TRUE : FALSE;
        DwmSetWindowAttribute(main, DWMWA_USE_IMMERSIVE_DARK_MODE,
            &darkAttr, sizeof(darkAttr));
        static const MARGINS kFullMargins = { -1, -1, -1, -1 };
        DwmExtendFrameIntoClientArea_orig(main, &kFullMargins);
        DwmSetWindowAttribute_orig(main, DWMWA_SYSTEMBACKDROP_TYPE,
            &kDwmsbtMainWindow, sizeof(kDwmsbtMainWindow));
        SetPropW(main, kRgMicaAppliedProp, reinterpret_cast<HANDLE>(1));
    } else if (RemovePropW(main, kRgMicaAppliedProp)) {
        static const MARGINS kNoMargins = { 0, 0, 0, 0 };
        DwmExtendFrameIntoClientArea_orig(main, &kNoMargins);
        const int autoBackdrop = 0; // DWMSBT_AUTO
        DwmSetWindowAttribute_orig(main, DWMWA_SYSTEMBACKDROP_TYPE,
            &autoBackdrop, sizeof(autoBackdrop));
    }
}

// Hairline width of the Mica card stroke and header rules.
static int RgMicaStrokeWidth(UINT dpi)
{
    return std::max(1, MulDiv(1, (int)dpi, 96));
}

static HBRUSH RgHeaderBrush(bool dark)
{
    if (!dark && !rg_hdrLtBkBrush)
        rg_hdrLtBkBrush = CreateSolidBrush(RGB(0xF9, 0xF9, 0xF9));
    return dark ? rg_lvBkBrush : rg_hdrLtBkBrush;
}

// A header rule (bottom edge, item dividers). Mica: the CardStroke rule
// Explorer's content-pane header uses, written with alpha over the
// backdrop. Opaque: DividerStroke blended on the header's own fill, like
// Explorer's opaque surface mode.
static void RgWriteHeaderRule(HDC hdc, const RECT& line, bool dark)
{
    if (RgMicaActive())
        WriteExplorerMicaPixels(hdc, line, static_cast<DWORD>(dark ? 0x19 : 0x0F) << 24);
    else
        BlendPremultipliedPixels(hdc, line, dark ? 0x15151515u : 0x0F000000u);
}

// The header's strip with its bottom rule: under Mica the translucent
// strip Explorer's content-pane header uses, else the header's own fill.
static bool RgPaintHeaderStrip(HDC hdc, const RECT& rc, bool dark, int lineW)
{
    if (RgMicaActive()) {
        WriteExplorerMicaPixels(hdc, rc, RgMicaSecondaryPixel(dark));
    } else if (HBRUSH br = RgHeaderBrush(dark)) {
        FillRect(hdc, &rc, br);
    } else {
        return false;
    }
    const RECT rule = { rc.left, std::max(rc.top, rc.bottom - lineW),
                        rc.right, rc.bottom };
    RgWriteHeaderRule(hdc, rule, dark);
    return true;
}

// The value list's vertical scrollbar runs beside the header, in the
// list's non-client area; its top, as tall as the header, continues the
// header strip so the header reads edge to edge, the bar's hover strip,
// arrow and thumb drawn over it. Part rects are in the list window's
// coordinates (user32 paints the bar on its window DC, or on a buffer
// mapped onto it); a part that does not lie inside the bar's own rect
// there is left alone.
static void RgPaintScrollbarHeaderBand(HWND owner, HDC dc, const RECT& part)
{
    const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
    const HWND hdr = rg_hwndHdr.load(std::memory_order_acquire);
    if (!lv || owner != lv || !hdr || !IsWindowVisible(hdr) ||
        (GetWindowLongW(lv, GWL_EXSTYLE) & WS_EX_LAYOUTRTL))
        return;
    SCROLLBARINFO sbi = { sizeof(sbi) };
    RECT wr, hr;
    if (!GetScrollBarInfo(lv, OBJID_VSCROLL, &sbi) ||
        (sbi.rgstate[0] & (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN)) ||
        !GetWindowRect(lv, &wr) || !GetWindowRect(hdr, &hr))
        return;
    RECT bar = sbi.rcScrollBar;
    OffsetRect(&bar, -wr.left, -wr.top);
    RECT inBar;
    if (!IntersectRect(&inBar, &part, &bar) || !EqualRect(&inBar, &part))
        return;
    const RECT band = { bar.left, bar.top, bar.right,
                        std::min<LONG>(bar.bottom, hr.bottom - wr.top) };
    RECT area;
    if (!IntersectRect(&area, &band, &part))
        return;
    const int saved = SaveDC(dc);
    if (!saved)
        return;
    IntersectClipRect(dc, area.left, area.top, area.right, area.bottom);
    RgPaintHeaderStrip(dc, band, RgIsDarkMode(),
        RgMicaStrokeWidth(GetDpiForWindow(lv)));
    RestoreDC(dc, saved);
}

// The value list's outline, in the gap it keeps from the tree and the
// address bar: a line down its left side, the arc of its rounded corner and
// a line along its top. Under Mica WinUI's CardStrokeColorDefault is written
// with alpha over the revealed backdrop; on the opaque surface
// DividerStrokeColorDefault is blended, like Explorer's pane rule in both.
static void RgPaintCardStroke(HWND main, HDC hdc)
{
    const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
    RECT rc;
    if (!lv || !IsWindowVisible(lv) || !GetWindowRect(lv, &rc))
        return;
    MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&rc), 2);
    const UINT dpi = GetDpiForWindow(main);
    const int r = MulDiv(static_cast<int>(WinUI::OverlayCornerRadius), (int)dpi, 96);
    const int w = RgMicaStrokeWidth(dpi);
    const bool dark = RgIsDarkMode();
    const bool mica = RgMicaActive();
    // Mica: black CardStroke. Opaque: DividerStroke, white 0x15 in dark.
    const BYTE alpha = mica ? (dark ? 0x19 : 0x0F) : (dark ? 0x15 : 0x0F);
    const BYTE level = (!mica && dark) ? 0xFF : 0x00;
    const DWORD stroke = (static_cast<DWORD>(alpha) << 24) |
        (level ? (static_cast<DWORD>(alpha) << 16) |
                 (static_cast<DWORD>(alpha) << 8) | alpha : 0);
    const auto writeLine = [&](const RECT& line) {
        if (mica)
            WriteExplorerMicaPixels(hdc, line, stroke);
        else
            BlendPremultipliedPixels(hdc, line, stroke);
    };

    const RECT left = { rc.left - w, rc.top + r, rc.left, rc.bottom };
    const RECT top = { rc.left + r, rc.top - w, rc.right, rc.top };
    if (left.bottom > left.top)
        writeLine(left);
    if (top.right > top.left)
        writeLine(top);

    const RECT corner = { rc.left - w, rc.top - w, rc.left + r, rc.top + r };
    PaintAlphaSceneGdip(hdc, &corner, [&](Gdiplus::Graphics& graphics) {
        const float fw = static_cast<float>(w);
        Gdiplus::Pen pen(Gdiplus::Color(alpha, level, level, level), fw);
        const float d = 2.f * static_cast<float>(r) + fw;
        graphics.DrawArc(&pen, fw * 0.5f, fw * 0.5f, d, d, 180.f, 90.f);
    });
}

// The strips RgPaintCardStroke writes for a list at `rc` (parent client
// coordinates).
static void RgInvalidateCardStroke(HWND main, const RECT& rc)
{
    const UINT dpi = GetDpiForWindow(main);
    const int r = MulDiv(static_cast<int>(WinUI::OverlayCornerRadius), (int)dpi, 96);
    const int w = RgMicaStrokeWidth(dpi);
    const RECT left = { rc.left - w, rc.top - w, rc.left + r, rc.bottom };
    const RECT top = { rc.left - w, rc.top - w, rc.right, rc.top + r };
    InvalidateRect(main, &left, TRUE);
    InvalidateRect(main, &top, TRUE);
}

// Replacing existing handles must happen on Regedit's UI thread. The initial
// call from RgInitResources is also safe because no control can reference the
// resources yet.
static bool RgRefreshColorResources()
{
    const bool dark = RgIsDarkMode();
    const bool mica = RgMicaActive();
    if (rg_lvBkBrush && rg_tvBkBrush && rg_searchBkBrush && rg_searchHotBrush &&
        rg_searchFocusBrush && rg_menuBkBrush &&
        rg_colorResourcesDark == dark &&
        rg_colorResourcesMica == mica) {
        return true;
    }

    HBRUSH newLv = CreateSolidBrush(RgListBackground(dark));
    HBRUSH newTv = CreateSolidBrush(
        mica ? RGB(0, 0, 0) : (dark ? kRgDkTVBk : kRgLtTVBk));
    HBRUSH newSearch = CreateSolidBrush(RgSearchFill(dark, kRgSearchRest));
    HBRUSH newSearchHot = CreateSolidBrush(RgSearchFill(dark, kRgSearchHot));
    HBRUSH newSearchFocus = CreateSolidBrush(RgSearchFill(dark, kRgSearchFocused));
    HBRUSH newMenu = CreateSolidBrush(kRgDkMenuBk);
    if (!newLv || !newTv || !newSearch || !newSearchHot || !newSearchFocus || !newMenu) {
        if (newLv) DeleteObject(newLv);
        if (newTv) DeleteObject(newTv);
        if (newSearch) DeleteObject(newSearch);
        if (newSearchHot) DeleteObject(newSearchHot);
        if (newSearchFocus) DeleteObject(newSearchFocus);
        if (newMenu) DeleteObject(newMenu);
        return false;
    }

    HBRUSH oldLv = rg_lvBkBrush;
    HBRUSH oldTv = rg_tvBkBrush;
    HBRUSH oldSearch = rg_searchBkBrush;
    HBRUSH oldSearchHot = rg_searchHotBrush;
    HBRUSH oldSearchFocus = rg_searchFocusBrush;
    HBRUSH oldMenu = rg_menuBkBrush;
    rg_searchHotBrush = newSearchHot;
    rg_searchFocusBrush = newSearchFocus;
    rg_lvBkBrush = newLv;
    rg_tvBkBrush = newTv;
    rg_searchBkBrush = newSearch;
    rg_menuBkBrush = newMenu;
    const bool modeChanged = rg_colorResourcesDark != dark;
    rg_colorResourcesDark = dark;
    rg_colorResourcesMica = mica;

    if (modeChanged)
        RgRefreshWindowThemes(dark);
    RgApplyBackdrop(rg_hwndMain.load(std::memory_order_acquire), mica);

    const HWND tv = rg_hwndTV.load(std::memory_order_acquire);
    if (tv && IsWindow(tv)) {
        TreeView_SetBkColor(tv,
            mica ? RGB(0, 0, 0) : (dark ? kRgDkTVBk : kRgLtTVBk));
        TreeView_SetTextColor(tv, dark ? kRgDkTVText : kRgLtTVText);
        InvalidateRect(tv, nullptr, TRUE);
    }

    const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
    if (lv && IsWindow(lv)) {
        const COLORREF lvBk = RgListBackground(dark);
        ListView_SetBkColor(lv, lvBk);
        ListView_SetTextBkColor(lv, RgMicaActive() ? CLR_NONE : lvBk);
        ListView_SetTextColor(lv, dark ? RGB(255, 255, 255) : RGB(0, 0, 0));
        InvalidateRect(lv, nullptr, TRUE);
    }

    const HWND search = rg_hwndSearch.load(std::memory_order_acquire);
    if (search && IsWindow(search))
        InvalidateRect(search, nullptr, TRUE);

    if (oldLv) DeleteObject(oldLv);
    if (oldTv) DeleteObject(oldTv);
    if (oldSearch) DeleteObject(oldSearch);
    if (oldSearchHot) DeleteObject(oldSearchHot);
    if (oldSearchFocus) DeleteObject(oldSearchFocus);
    if (oldMenu) DeleteObject(oldMenu);
    return true;
}

static void RgAddRoundedRect(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& rect, float radius)
{
    const float diameter = radius * 2.0f;
    if (diameter <= 0.0f) {
        path.AddRectangle(rect);
        return;
    }

    path.AddArc(rect.X, rect.Y, diameter, diameter, 180.0f, 90.0f);
    path.AddArc(rect.GetRight() - diameter, rect.Y, diameter, diameter,
        270.0f, 90.0f);
    path.AddArc(rect.GetRight() - diameter, rect.GetBottom() - diameter,
        diameter, diameter, 0.0f, 90.0f);
    path.AddArc(rect.X, rect.GetBottom() - diameter, diameter, diameter,
        90.0f, 90.0f);
    path.CloseFigure();
}

// ---------------------------------------------------------------------------
// SetMenuInfo hook — dark context menu backgrounds (regedit only)
// ---------------------------------------------------------------------------
static WINBOOL WINAPI RgSetMenuInfo_Hook(HMENU hMenu, LPCMENUINFO lpInfo)
{
    // Only intercept in regedit when section is enabled
    if (!g_settings.RegeditSection || !IsCurrentProcessRegedit())
        return rg_SetMenuInfo_orig(hMenu, lpInfo);

    const bool dark = RgIsDarkMode();
    if (!dark)
        return rg_SetMenuInfo_orig(hMenu, lpInfo);

    // Override background brush
    if (!(lpInfo->fMask & MIM_BACKGROUND) || lpInfo->cbSize > 256)
        return rg_SetMenuInfo_orig(hMenu, lpInfo);

    alignas(MENUINFO) BYTE buffer[256];
    memcpy(buffer, lpInfo, lpInfo->cbSize);
    auto* infoCopy = reinterpret_cast<LPMENUINFO>(buffer);
    infoCopy->hbrBack = rg_menuBkBrush ? rg_menuBkBrush : (HBRUSH)GetStockObject(BLACK_BRUSH);
    return rg_SetMenuInfo_orig(hMenu, infoCopy);
}

// Marks the drag as ending so the next PATINVERT PatBlt (regedit's own
// final erase of its ghost-line) is treated as a pure erase instead of
// being replaced with one more accent line draw.
static bool RgIsMainCapture(HWND main, HWND capture)
{
    return main && capture &&
        (capture == main || IsChild(main, capture));
}

static WINBOOL WINAPI RgReleaseCapture_Hook()
{
    {
        RgDividerStateGuard stateGuard;
        const DWORD activeThread =
            rg_dividerActiveThread.load(std::memory_order_acquire);
        if (g_settings.RegeditSection && IsCurrentProcessRegedit() &&
            activeThread == GetCurrentThreadId() &&
            rg_dividerActiveMain.load(std::memory_order_acquire)) {
            rg_dividerDragEnding.store(true, std::memory_order_release);
        }
    }
    return rg_ReleaseCapture_orig();
}

// Pixel-level backup for the accent line, so it can be removed by restoring
// exactly what was under it -- not by asking the window to repaint itself.
// RedrawWindow-based erasing was tried first and rejected: without
// RDW_ALLCHILDREN it doesn't reach the ListView child at all, and the
// ListView's own top-left-corner window region (see RgUpdateListViewRegion)
// depends on the parent's background showing through a carved-out notch --
// forcing WM_ERASEBKGND on the parent there visibly corrupted that notch.
// A raw BitBlt never touches window paint machinery, so neither problem
// applies: it works over any child, and it can't corrupt a sibling's region.
//
// rop's rect is NOT a fixed-width line -- confirmed live by logging ~900
// consecutive calls during one drag: at rest it's a narrow ~5-7px sliver
// centered on the cursor, but while moving it widens to cover the *entire*
// distance traveled since the previous call (seen up to ~75px during a fast
// flick). regedit XORs that whole swept rect in one shot instead of issuing
// a separate erase-old/draw-new pair, so the backup must track the previous
// call's real (x,y,w,h), not an assumed constant -- a fixed-width backup
// only ever restored a fraction of what was actually swept, leaving the
// rest of each fast movement's path unrestored (the trail bug).
static HBITMAP rg_dividerBackupBmp = nullptr;
static int rg_dividerBackupCapW = 0, rg_dividerBackupCapH = 0; // allocated capacity

// Off-screen compose buffer for a whole call's update (old-spot erase + new
// accent draw), so the screen only ever receives one finished frame via a
// single final BitBlt -- see the comment in RgPatBlt_Hook for why separate
// direct-to-hdc calls (erase, save, draw) visibly flicker. Must be a DIB
// section (not a plain CreateCompatibleBitmap DDB): ID2D1DCRenderTarget::
// BindDC requires one, since RgPaintDividerAccent draws into it via D2D.
static HBITMAP rg_dividerFrameBmp = nullptr;
static int rg_dividerFrameCapW = 0, rg_dividerFrameCapH = 0;

static void RgDividerResetTracking()
{
    rg_dividerDragEnding.store(false, std::memory_order_release);
    rg_dividerActiveThread.store(0, std::memory_order_release);
    rg_dividerActiveMain.store(nullptr, std::memory_order_release);
    rg_dividerNativeFallback.store(false, std::memory_order_release);
    rg_dividerHasBackup = false;
}

static void RgDividerResetTrackingThreadSafe()
{
    RgDividerStateGuard stateGuard;
    RgDividerResetTracking();
}

static bool RgDividerRestoreBackup(HDC hdc)
{
    if (!rg_dividerHasBackup)
        return true;
    if (!rg_dividerBackupBmp)
        return false;

    POINT dcOrg{};
    if (!hdc || !GetDCOrgEx(hdc, &dcOrg))
        return false;

    HDC memDC = CreateCompatibleDC(hdc);
    if (!memDC)
        return false;

    HGDIOBJ old = SelectObject(memDC, rg_dividerBackupBmp);
    const bool restored = old && old != HGDI_ERROR &&
        BitBlt(hdc,
            rg_dividerLastX - dcOrg.x, rg_dividerLastY - dcOrg.y,
            rg_dividerLastW, rg_dividerLastH,
            memDC, 0, 0, SRCCOPY);
    if (old && old != HGDI_ERROR)
        SelectObject(memDC, old);
    DeleteDC(memDC);
    if (restored)
        rg_dividerHasBackup = false;
    return restored;
}

static void RgDividerResetOnMainThread(HWND main)
{
    RgDividerStateGuard stateGuard;
    if (rg_dividerHasBackup && main && IsWindow(main)) {
        HDC hdc = GetDC(main);
        const bool restored = hdc && RgDividerRestoreBackup(hdc);
        if (hdc)
            ReleaseDC(main, hdc);
        if (!restored) {
            RedrawWindow(main, nullptr, nullptr,
                RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
    }
    RgDividerResetTracking();
}

static void RgDividerFreeBackup()
{
    RgDividerStateGuard stateGuard;
    if (rg_dividerBackupBmp) { DeleteObject(rg_dividerBackupBmp); rg_dividerBackupBmp = nullptr; }
    rg_dividerBackupCapW = rg_dividerBackupCapH = 0;
    if (rg_dividerFrameBmp) { DeleteObject(rg_dividerFrameBmp); rg_dividerFrameBmp = nullptr; }
    rg_dividerFrameCapW = rg_dividerFrameCapH = 0;
    RgDividerResetTracking();
}

// WinUI-style divider accent, same look as PaintNavDividerHoverPill: a thin
// line plus a wider accent-colored pill with a contrast outline, centered on
// the divider. Drawn unconditionally for the whole drag -- the drag itself
// is the trigger, so fadeFrac is fixed at 1 and centerX is passed in
// explicitly (this rect is a per-call compose buffer, not a fixed strip).
//
// The thin line is drawn via plain GDI InvertRect (not a D2D low-alpha fill,
// unlike PaintNavDividerHoverPill) because it sweeps over TreeView/ListView
// content of unknown, changing color -- inverting stays visible regardless
// of what's underneath. Pill/outline brushes live in the shared per-thread
// D2DThreadCache so Wh_ModUninit's D2DThreadCachesClear() releases them for
// every thread that painted here.

// Half-width of the accent's widest element (the pill + its outline stroke),
// with a small AA-safety margin. Used to size the backup/erase rect instead
// of regedit's own swept PatBlt rect -- we no longer draw at that rect at
// all, so there's nothing to restore there. Must track the pill/stroke
// formulas in RgPaintDividerAccent below.
static float RgDividerScale(HWND main, HDC hdc)
{
    UINT dpi = main ? GetDpiForWindow(main) : 0;
    if (!dpi && hdc)
        dpi = (UINT)std::max(GetDeviceCaps(hdc, LOGPIXELSX), 1);
    if (!dpi)
        dpi = USER_DEFAULT_SCREEN_DPI;
    return (float)dpi / USER_DEFAULT_SCREEN_DPI;
}

static float RgDividerAccentHalfWidth(float scale)
{
    float pillHalfW = std::max(4.5f, 4.5f * scale);
    float strokeW   = std::max(1.f, 2.f * scale);
    return pillHalfW + strokeW;
}

// Thin line's footprint in the same local coord space RgPaintDividerAccent
// draws in (centerX/top/h all relative to the compose buffer's origin) --
// shared so RgPatBlt_Hook's GDI InvertRect lands exactly where the pill's
// own geometry expects the line to be.
static RECT RgDividerLineRectLocal(
    float centerX, float top, float h, float scale)
{
    float lineHalfW = std::max(1.f, 1.f * scale);
    float lineH     = h * 0.9f;
    float lineTop   = top + (h - lineH) / 2.f;
    return RECT{
        (LONG)std::floor(centerX - lineHalfW), (LONG)std::floor(lineTop),
        (LONG)std::ceil(centerX + lineHalfW),  (LONG)std::ceil(lineTop + lineH)
    };
}

static bool RgPaintDividerAccent(
    HDC hdc, int bufW, int bufH, float centerX, float top, float h,
    bool dark, float scale)
{
    if (!g_d2dFactory || bufW <= 0 || bufH <= 0 || h <= 0.f)
        return false;
    FPUGuard fpu;
    RECT rc = {0, 0, bufW, bufH};
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRT;
    if (FAILED(CreateBoundD2DRenderTarget(hdc, &rc, g_d2dFactory, &pRT)))
        return false;

    D2DThreadCache* cache = D2DGetThreadCache();
    if (!cache)
        return false;

    pRT->BeginDraw();

    float pillHalfW = std::max(4.5f, 4.5f * scale);
    float pillHalfH = std::min(14.f * scale, h * 0.5f); // never taller than the divider itself
    float pillCy = top + h / 2.f;
    float strokeW = std::max(1.f, 2.f * scale);

    // Border-as-mask: the outer shape is filled solid with the border color
    // (not stroked), then a smaller shape inset by the border's own
    // thickness is filled with the accent color on top. A centered D2D
    // stroke straddles the fill's edge (half in, half out), blending softly
    // into the accent color right at the boundary -- filling two
    // differently-sized shapes instead gives a crisp, uniform-width ring
    // with a hard edge between the two colors.
    D2D1_RECT_F outerRect = D2D1::RectF(centerX - pillHalfW, pillCy - pillHalfH, centerX + pillHalfW, pillCy + pillHalfH);
    D2D1_ROUNDED_RECT outerShape = D2D1::RoundedRect(outerRect, pillHalfW, pillHalfW);

    D2D1_COLOR_F outlineColor = ColorFAlpha(dark ? Win32MainDark : RGB(0xFF, 0xFF, 0xFF));
    HRESULT hr = S_OK;
    if (cache->rgDivOutlineBrush) {
        cache->rgDivOutlineBrush->SetColor(outlineColor);
    } else {
        hr = pRT->CreateSolidColorBrush(
            outlineColor, &cache->rgDivOutlineBrush);
    }
    if (SUCCEEDED(hr) && cache->rgDivOutlineBrush)
        pRT->FillRoundedRectangle(outerShape, cache->rgDivOutlineBrush);

    float innerHalfW = std::max(0.f, pillHalfW - strokeW);
    float innerHalfH = std::max(0.f, pillHalfH - strokeW);
    D2D1_RECT_F innerRect = D2D1::RectF(centerX - innerHalfW, pillCy - innerHalfH, centerX + innerHalfW, pillCy + innerHalfH);
    D2D1_ROUNDED_RECT innerShape = D2D1::RoundedRect(innerRect, innerHalfW, innerHalfW);

    D2D1_COLOR_F pillFill = ColorFAlpha(GetAccentFillDefault(dark));
    if (SUCCEEDED(hr) && cache->rgDivPillBrush) {
        cache->rgDivPillBrush->SetColor(pillFill);
    } else if (SUCCEEDED(hr)) {
        hr = pRT->CreateSolidColorBrush(
            pillFill, &cache->rgDivPillBrush);
    }
    if (SUCCEEDED(hr) && cache->rgDivPillBrush)
        pRT->FillRoundedRectangle(innerShape, cache->rgDivPillBrush);

    const HRESULT endHr = pRT->EndDraw();
    if (SUCCEEDED(hr))
        hr = endHr;
    if (hr == (HRESULT)D2DERR_RECREATE_TARGET) {
        // Device loss: the shared cached RT (and our brushes, keyed against
        // its identity) are no longer valid. Same recovery as every other
        // CreateBoundD2DRenderTarget call site in this file.
        CachedTlsRTRecreate();
    }
    return SUCCEEDED(hr);
}

// PROTOTYPE: replaces regedit's dotted XOR divider-drag line with a WinUI-
// style accent (see RgPaintDividerAccent), without touching any of the drag
// mechanics that draw it (see the comment above rg_PatBlt_orig). Every call
// restores exactly the rect our own accent covered on the previous call
// before drawing (or, on the drag's last call, before *not* drawing).
static bool RgIsDividerPatBlt(HWND main, HDC hdc, int w, int h,
                              bool requireCapture)
{
    if (!main || !IsWindow(main) || !hdc || w <= 0 || h <= 0 || h <= w)
        return false;

    DWORD mainPid = 0;
    const DWORD mainThread = GetWindowThreadProcessId(main, &mainPid);
    if (mainPid != GetCurrentProcessId() || mainThread != GetCurrentThreadId())
        return false;

    if (requireCapture && !RgIsMainCapture(main, GetCapture()) &&
        GetKeyState(VK_LBUTTON) >= 0) {
        return false;
    }

    const HWND dcWindow = WindowFromDC(hdc);
    if (dcWindow && dcWindow != main && !IsChild(main, dcWindow))
        return false;

    RECT client{};
    if (!GetClientRect(main, &client))
        return false;
    const float scale = RgDividerScale(main, hdc);
    const int minHeight = std::max(
        (int)std::ceil(24.f * scale),
        (int)(client.bottom - client.top) / 3);
    return h >= minHeight;
}

static WINBOOL RgDividerFallbackToNative(
    HDC hdc, int x, int y, int w, int h, DWORD rop)
{
    const HWND main = rg_dividerActiveMain.load(std::memory_order_acquire);
    if (!RgDividerRestoreBackup(hdc) && main) {
        RedrawWindow(main, nullptr, nullptr,
            RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    rg_dividerHasBackup = false;
    rg_dividerNativeFallback.store(true, std::memory_order_release);
    return rg_PatBlt_orig(hdc, x, y, w, h, rop);
}

static WINBOOL WINAPI RgPatBlt_Hook(HDC hdc, int x, int y, int w, int h, DWORD rop)
{
    if (rop != PATINVERT || !g_settings.RegeditSection ||
        !IsCurrentProcessRegedit() || !rg_ReleaseCapture_orig) {
        return rg_PatBlt_orig(hdc, x, y, w, h, rop);
    }

    RgDividerStateGuard stateGuard;

    const DWORD threadId = GetCurrentThreadId();
    DWORD activeThread = rg_dividerActiveThread.load(std::memory_order_acquire);
    HWND main = rg_hwndMain.load(std::memory_order_acquire);

    if (!activeThread) {
        if (!RgIsDividerPatBlt(main, hdc, w, h, true))
            return rg_PatBlt_orig(hdc, x, y, w, h, rop);
        rg_dividerActiveMain.store(main, std::memory_order_release);
        rg_dividerNativeFallback.store(false, std::memory_order_release);
        rg_dividerDragEnding.store(false, std::memory_order_release);
        rg_dividerActiveThread.store(threadId, std::memory_order_release);
        activeThread = threadId;
    }

    if (activeThread != threadId ||
        rg_dividerActiveMain.load(std::memory_order_acquire) != main)
        return rg_PatBlt_orig(hdc, x, y, w, h, rop);

    if (rg_dividerNativeFallback.load(std::memory_order_acquire)) {
        const bool ending =
            rg_dividerDragEnding.load(std::memory_order_acquire);
        const WINBOOL result = rg_PatBlt_orig(hdc, x, y, w, h, rop);
        if (ending && RgIsDividerPatBlt(main, hdc, w, h, false)) {
            rg_dividerDragEnding.store(false, std::memory_order_release);
            RgDividerResetTracking();
        }
        return result;
    }

    POINT dcOrg{};
    if (!GetDCOrgEx(hdc, &dcOrg))
        return RgDividerFallbackToNative(hdc, x, y, w, h, rop);

    const bool ending = rg_dividerDragEnding.load(std::memory_order_acquire);
    if (ending) {
        const bool isExpectedFinalErase =
            RgIsDividerPatBlt(main, hdc, w, h, false);
        if (!isExpectedFinalErase)
            return rg_PatBlt_orig(hdc, x, y, w, h, rop);

        rg_dividerDragEnding.store(false, std::memory_order_release);
        if (!RgDividerRestoreBackup(hdc)) {
            RedrawWindow(main, nullptr, nullptr,
                RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
        RgDividerResetTracking();
        return TRUE;
    }

    if (!RgIsDividerPatBlt(main, hdc, w, h, true))
        return rg_PatBlt_orig(hdc, x, y, w, h, rop);

    // Tracked in screen space so a restore remains correct if regedit obtains
    // a new DC with a different origin during the modal tracking loop.
    const int oldX = rg_dividerLastX - dcOrg.x;
    const int oldY = rg_dividerLastY - dcOrg.y;
    const int oldW = rg_dividerLastW;
    const int oldH = rg_dividerLastH;
    const bool haveOld = rg_dividerHasBackup && rg_dividerBackupBmp;

    const int centerX = x + w / 2;
    const float scale = RgDividerScale(main, hdc);
    const int footHalfW =
        (int)std::ceil(RgDividerAccentHalfWidth(scale));
    const int newX = centerX - footHalfW;
    const int newW = footHalfW * 2;
    const int newY = y;
    const int newH = h;

    const int unionL = haveOld ? std::min(oldX, newX) : newX;
    const int unionT = haveOld ? std::min(oldY, newY) : newY;
    const int unionR = haveOld ? std::max(oldX + oldW, newX + newW) : newX + newW;
    const int unionB = haveOld ? std::max(oldY + oldH, newY + newH) : newY + newH;
    const int unionW = unionR - unionL;
    const int unionH = unionB - unionT;

    if (!rg_dividerFrameBmp || rg_dividerFrameCapW < unionW ||
        rg_dividerFrameCapH < unionH) {
        const int newCapW = std::max(unionW, 128);
        const int newCapH = std::max(unionH, 128);
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = newCapW;
        bi.bmiHeader.biHeight = -newCapH;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP newFrame = CreateDIBSection(
            hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!newFrame || !bits) {
            if (newFrame)
                DeleteObject(newFrame);
            return RgDividerFallbackToNative(hdc, x, y, w, h, rop);
        }
        if (rg_dividerFrameBmp)
            DeleteObject(rg_dividerFrameBmp);
        rg_dividerFrameBmp = newFrame;
        rg_dividerFrameCapW = newCapW;
        rg_dividerFrameCapH = newCapH;
    }

    HDC frameDC = CreateCompatibleDC(hdc);
    if (!frameDC)
        return RgDividerFallbackToNative(hdc, x, y, w, h, rop);

    HGDIOBJ oldFrameBmp = SelectObject(frameDC, rg_dividerFrameBmp);
    bool oldBackupStillValid = haveOld;
    bool composeOk = oldFrameBmp && oldFrameBmp != HGDI_ERROR &&
        BitBlt(frameDC, 0, 0, unionW, unionH,
            hdc, unionL, unionT, SRCCOPY);

    if (composeOk && haveOld) {
        HDC backupDC = CreateCompatibleDC(hdc);
        composeOk = backupDC != nullptr;
        if (backupDC) {
            HGDIOBJ oldBackup = SelectObject(backupDC, rg_dividerBackupBmp);
            composeOk = oldBackup && oldBackup != HGDI_ERROR &&
                BitBlt(frameDC, oldX - unionL, oldY - unionT,
                    oldW, oldH, backupDC, 0, 0, SRCCOPY);
            if (oldBackup && oldBackup != HGDI_ERROR)
                SelectObject(backupDC, oldBackup);
            DeleteDC(backupDC);
        }
    }

    if (composeOk && (!rg_dividerBackupBmp ||
        rg_dividerBackupCapW < newW || rg_dividerBackupCapH != newH)) {
        const int newCapW = std::max(newW, 96);
        HBITMAP newBackup = CreateCompatibleBitmap(hdc, newCapW, newH);
        if (!newBackup) {
            composeOk = false;
        } else {
            if (rg_dividerBackupBmp)
                DeleteObject(rg_dividerBackupBmp);
            rg_dividerBackupBmp = newBackup;
            rg_dividerBackupCapW = newCapW;
            rg_dividerBackupCapH = newH;
            oldBackupStillValid = false;
        }
    }

    if (composeOk) {
        HDC backupDC = CreateCompatibleDC(hdc);
        composeOk = backupDC != nullptr;
        if (backupDC) {
            HGDIOBJ oldBackup = SelectObject(backupDC, rg_dividerBackupBmp);
            composeOk = oldBackup && oldBackup != HGDI_ERROR &&
                BitBlt(backupDC, 0, 0, newW, newH,
                    frameDC, newX - unionL, newY - unionT, SRCCOPY);
            if (composeOk)
                oldBackupStillValid = false;
            if (oldBackup && oldBackup != HGDI_ERROR)
                SelectObject(backupDC, oldBackup);
            DeleteDC(backupDC);
        }
    }

    if (composeOk) {
        const RECT lineRc = RgDividerLineRectLocal(
            (float)(centerX - unionL), (float)(newY - unionT),
            (float)newH, scale);
        HRGN lineRgn = CreateRoundRectRgn(
            lineRc.left, lineRc.top, lineRc.right + 1, lineRc.bottom + 1,
            lineRc.right - lineRc.left, lineRc.right - lineRc.left);
        composeOk = lineRgn && InvertRgn(frameDC, lineRgn);
        if (lineRgn)
            DeleteObject(lineRgn);
    }

    if (composeOk) {
        composeOk = RgPaintDividerAccent(
            frameDC, unionW, unionH,
            (float)(centerX - unionL), (float)(newY - unionT),
            (float)newH, g_darkModeActive, scale);
    }

    if (composeOk) {
        composeOk = !!BitBlt(hdc, unionL, unionT, unionW, unionH,
            frameDC, 0, 0, SRCCOPY);
    }

    if (oldFrameBmp && oldFrameBmp != HGDI_ERROR)
        SelectObject(frameDC, oldFrameBmp);
    DeleteDC(frameDC);

    if (!composeOk) {
        rg_dividerHasBackup = haveOld && oldBackupStillValid;
        if (haveOld && !oldBackupStillValid) {
            RedrawWindow(main, nullptr, nullptr,
                RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
        return RgDividerFallbackToNative(hdc, x, y, w, h, rop);
    }

    rg_dividerLastX = newX + dcOrg.x;
    rg_dividerLastY = newY + dcOrg.y;
    rg_dividerLastW = newW;
    rg_dividerLastH = newH;
    rg_dividerHasBackup = true;
    return TRUE;
}

// Visible pill size (see kRgSearchTextNudge/RgUpdateSearchRegion) -- the
// real client rect is taller, with the extra invisible room below clipped
// away by the window region.
static SIZE RgSearchVisibleSize(HWND hwnd)
{
    RECT rcClient;
    GetClientRect(hwnd, &rcClient);
    const int visibleH = rg_searchVisibleH.load(std::memory_order_relaxed);
    return { rcClient.right, visibleH > 0 ? visibleH : rcClient.bottom };
}

// Search bar overlay (border, bottom line, magnifier) drawn into paintHdc
// over the already painted field.
static void RgPaintSearchOverlay(HWND hwnd, HDC paintHdc, int w, int h, RgSearchState state)
{
    const bool dark = RgIsDarkMode();
    const bool focused = state == kRgSearchFocused;
    const COLORREF fill = RgSearchFill(dark, state);
    const UINT dpi = GetDpiForWindow(hwnd);
    const float cornerPx = (float)MulDiv(static_cast<int>(WinUI::ControlCornerRadius), (int)dpi, 96);
    const float accentLineH = (float)MulDiv(kRgAccentLineH, (int)dpi, 96);
    const float restLineH = (float)MulDiv(kRgRestLineH, (int)dpi, 96);

    // TextControlElevationBorderBrush: ControlStrokeColorDefault around,
    // ControlStrongStrokeColorDefault along the bottom edge.
    const COLORREF borderClr =
        WinUI::FlattenOver(WinUI::ControlStrokeColorDefault(dark), fill);
    bool gdipOverlayDrawn = false;
    {
        std::lock_guard<std::mutex> lock(rg_gdipMutex);
        if (RgEnsureGdipLocked()) {
            // DOCUMENTED EXCEPTION: this regedit search overlay is a tiny
            // post-paint stroke over an existing Edit HDC. GDI+ avoids the
            // aliased GDI RoundRect edge without the setup cost of a one-off
            // D2D DC render target.
            Gdiplus::Graphics graphics(paintHdc);
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

            Gdiplus::GraphicsPath borderPath;
            RgAddRoundedRect(borderPath,
                Gdiplus::RectF(0.5f, 0.5f, (Gdiplus::REAL)w - 1.0f,
                    (Gdiplus::REAL)h - 1.0f),
                cornerPx);
            Gdiplus::Pen borderPen(RgGdipColor(borderClr), 1.0f);
            graphics.DrawPath(&borderPen, &borderPath);

            // Bottom line clipped to the border path above so its ends
            // follow the corner curve, same technique as
            // PaintControlBorder's Edit-field underline.
            graphics.SetClip(&borderPath, Gdiplus::CombineModeReplace);
            if (focused) {
                // GetAccentFromPalette(dark ? ...) directly, not
                // GetAccentIndicator() -- that cache derives dark/light
                // from IsSystemDarkMode() alone, with no exclusion
                // awareness. dark here is already RgIsDarkMode(),
                // correctly exclusion-aware.
                const COLORREF ac = GetAccentFillDefault(dark);
                const Gdiplus::RectF lineRect(
                    0.0f, (Gdiplus::REAL)h - accentLineH, (Gdiplus::REAL)w,
                    (Gdiplus::REAL)accentLineH);
                Gdiplus::SolidBrush lineBrush(RgGdipColor(ac));
                graphics.FillRectangle(&lineBrush, lineRect);
            } else {
                // The elevation border's bottom edge; replaced by the
                // thicker accent line once focused.
                const Gdiplus::RectF lineRect(
                    0.0f, (Gdiplus::REAL)h - restLineH, (Gdiplus::REAL)w,
                    (Gdiplus::REAL)restLineH);
                Gdiplus::SolidBrush lineBrush(RgGdipColor(WinUI::FlattenOver(
                    WinUI::ControlStrongStrokeColorDefault(dark), fill)));
                graphics.FillRectangle(&lineBrush, lineRect);
            }
            graphics.ResetClip();

            gdipOverlayDrawn = graphics.GetLastStatus() == Gdiplus::Ok;
        }
    }

    if (!gdipOverlayDrawn) {
        // 1px border fallback
        HPEN hPen = CreatePen(PS_SOLID, 1, borderClr);
        HBRUSH hNull = static_cast<HBRUSH>(GetStockObject(NULL_BRUSH));
        if (hPen && hNull) {
            const HPEN   hOldPen   = static_cast<HPEN>(SelectObject(paintHdc, hPen));
            const HBRUSH hOldBrush = static_cast<HBRUSH>(SelectObject(paintHdc, hNull));
            const int cornerPxInt = (int)lroundf(cornerPx);
            RoundRect(paintHdc, 0, 0, w, h, cornerPxInt * 2, cornerPxInt * 2);
            SelectObject(paintHdc, hOldPen);
            SelectObject(paintHdc, hOldBrush);
        }
        if (hPen) DeleteObject(hPen);
    }

    // Magnifying-glass icon — same glyph/icon-font as the Explorer rebar's
    // SearchBox (kSearchIconGlyph), left-aligned inside the margin reserved
    // by RgApplySearchStyle's EM_SETMARGINS. AutoSuggestBox's query glyph:
    // TextControlButtonForeground (TextFillColorSecondary).
    {
        const int  iconSize = MulDiv(kRgSearchIconSize, (int)dpi, 96);
        const int  iconX    = MulDiv(kRgSearchIconLeftPad, (int)dpi, 96);
        const RECT rcIcon = { iconX, 0, iconX + iconSize, h };
        DrawGlyphDW(paintHdc, rcIcon,
                    WinUI::FlattenOver(WinUI::TextFillColorSecondary(dark), fill),
                    kSearchIconGlyph, iconSize);
    }

    // Accent line when focused (kRgAccentLineH tall)
    if (focused && !gdipOverlayDrawn) {
        const COLORREF ac = GetAccentFillDefault(dark);
        HBRUSH hBrush = CreateSolidBrush(ac);
        if (hBrush) {
            const float insetX = cornerPx * 0.8f;
            const RECT rcLine = {
                (int)insetX, h - (int)lroundf(accentLineH),
                w - (int)insetX, h
            };
            FillRect(paintHdc, &rcLine, hBrush);
            DeleteObject(hBrush);
        }
    }
}

// The Edit's text line: inside the left margin (magnifier) and the outline,
// above the bottom line. Everything else belongs to the field's chrome.
static RECT RgSearchTextRect(HWND hwnd, int w, int visibleH)
{
    const int dpi = (int)GetDpiForWindow(hwnd);
    return { MulDiv(kRgSearchIconLeftPad + kRgSearchIconSize + kRgSearchIconGap, dpi, 96),
             MulDiv(kRgRestLineH, dpi, 96),
             w - MulDiv(kRgRestLineH, dpi, 96),
             visibleH - MulDiv(kRgAccentLineH, dpi, 96) };
}

// The chrome again over what the Edit just drew outside WM_PAINT (typing,
// selection, clicks). Everything outside the text line is cleared to the
// fill first: the antialiased outline and magnifier drawn over a previous
// copy of themselves would get darker with every redraw.
static void RgDrawSearchOverlay(HWND hwnd)
{
    const SIZE size = RgSearchVisibleSize(hwnd);
    const int w = size.cx, h = size.cy;
    if (w <= 0 || h <= 0) return;

    const RgSearchState state = RgSearchCurrentState();
    HBRUSH fill = RgSearchBrush(state);
    HDC hdc = GetDC(hwnd);
    if (!hdc) return;
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = memDC ? CreateCompatibleBitmap(hdc, w, h) : nullptr;
    HGDIOBJ oldMemBmp = memBmp ? SelectObject(memDC, memBmp) : nullptr;
    if (oldMemBmp) {
        BitBlt(memDC, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        if (fill) {
            const int saved = SaveDC(memDC);
            const RECT text = RgSearchTextRect(hwnd, w, h);
            ExcludeClipRect(memDC, text.left, text.top, text.right, text.bottom);
            const RECT all = {0, 0, w, h};
            FillRect(memDC, &all, fill);
            RestoreDC(memDC, saved);
        }
        RgPaintSearchOverlay(hwnd, memDC, w, h, state);
        BitBlt(hdc, 0, 0, w, h, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldMemBmp);
    } else {
        RgPaintSearchOverlay(hwnd, hdc, w, h, state);
    }
    if (memBmp) DeleteObject(memBmp);
    if (memDC) DeleteDC(memDC);
    ReleaseDC(hwnd, hdc);
}

// The whole field in one off-screen pass: fill, the Edit's own text (via
// WM_PRINTCLIENT) and the overlay, then a single copy to the screen, so a
// state change never shows the fill without its border and magnifier.
// Returns false (painting nothing) when the fill brush doesn't exist yet.
static bool RgPaintSearchBuffered(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return false;
    const RgSearchState state = RgSearchCurrentState();
    HBRUSH fill = RgSearchBrush(state);
    if (!fill) return false;

    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    if (!hdc) return false;
    const SIZE size = RgSearchVisibleSize(hwnd);
    const auto composeInto = [&](HDC dc) {
        FillRect(dc, &rc, fill);
        DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(dc), PRF_CLIENT);
        RgPaintSearchOverlay(hwnd, dc, size.cx, size.cy, state);
    };
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = memDC ? CreateCompatibleBitmap(hdc, rc.right, rc.bottom) : nullptr;
    HGDIOBJ oldMemBmp = memBmp ? SelectObject(memDC, memBmp) : nullptr;
    // The caret is drawn on the screen; keep it out of the copy.
    const bool caret = GetFocus() == hwnd && HideCaret(hwnd);
    if (oldMemBmp) {
        composeInto(memDC);
        BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldMemBmp);
    } else {
        // BeginPaint already validated the area, so it is painted here.
        composeInto(hdc);
    }
    if (caret)
        ShowCaret(hwnd);
    if (memBmp) DeleteObject(memBmp);
    if (memDC) DeleteDC(memDC);
    EndPaint(hwnd, &ps);
    return true;
}

// Search bar: update rounded clip region. Skips the GDI region
// create+SetWindowRgn round-trip when the size hasn't actually changed
// since last time -- WM_WINDOWPOSCHANGED can fire for pure moves or other
// no-op-sized changes, and this control gets repositioned on every main
// window resize tick.
static void RgUpdateSearchRegion(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;
    RECT rcWin;
    GetWindowRect(hwnd, &rcWin);
    const int w = rcWin.right - rcWin.left + 1;
    // Visible pill height, not the window's own (taller, see
    // kRgSearchTextNudge) height -- otherwise the region would extend into
    // the invisible padding and its bottom corners wouldn't land rounded.
    const int visibleH = rg_searchVisibleH.load(std::memory_order_relaxed);
    const int h = (visibleH > 0 ? visibleH : (rcWin.bottom - rcWin.top)) + 1;

    static HWND s_lastHwnd = nullptr;
    static int s_lastW = -1, s_lastH = -1;
    if (hwnd == s_lastHwnd && w == s_lastW && h == s_lastH) return;

    const UINT dpi = GetDpiForWindow(hwnd);
    const int dia = MulDiv(static_cast<int>(WinUI::ControlCornerRadius), (int)dpi, 96) * 2;
    HRGN hRgn = CreateRoundRectRgn(0, 0, w, h, dia, dia);
    if (hRgn) {
        SetWindowRgn(hwnd, hRgn, TRUE);
        s_lastHwnd = hwnd;
        s_lastW = w;
        s_lastH = h;
    }
}

// ListView: top-left corner rounded (WinUI 3 card)
static void RgUpdateListViewRegion(HWND hwnd)
{
    RECT rcWin;
    if (!GetWindowRect(hwnd, &rcWin)) return;
    const int w = rcWin.right  - rcWin.left + 1;
    const int h = rcWin.bottom - rcWin.top  + 1;
    if (w <= 1 || h <= 1) return;

    const UINT dpi = GetDpiForWindow(hwnd);
    const int r = MulDiv(static_cast<int>(WinUI::OverlayCornerRadius), (int)dpi, 96), d = r * 2;
    HRGN hBase = CreateRoundRectRgn(0, 0, w, h, d, d);
    if (!hBase) return;

    // Restore straight corners: TR, BR, BL (only TL stays rounded)
    HRGN hC;
    hC = CreateRectRgn(w-r-1, 0, w, r+1);
    if (hC) { CombineRgn(hBase, hBase, hC, RGN_OR); DeleteObject(hC); }
    hC = CreateRectRgn(w-r-1, h-r-1, w, h);
    if (hC) { CombineRgn(hBase, hBase, hC, RGN_OR); DeleteObject(hC); }
    hC = CreateRectRgn(0, h-r-1, r+1, h);
    if (hC) { CombineRgn(hBase, hBase, hC, RGN_OR); DeleteObject(hC); }

    SetWindowRgn(hwnd, hBase, TRUE);
}

// Search bar: compute geometry
// Assumes hwndSearch and its top-level regedit window share one DPI context
// (true here since hwndSearch is always a child of that same top-level
// window -- WM_WINDOWPOSCHANGING in RgTVSubclassProc reads DPI from
// GetParent(hwnd) for the same reason and relies on the same assumption).
static void RgComputeSearchGeometry(HWND hwndSearch, int clientW,
                                     int* outX, int* outW, int* outH)
{
    const UINT dpi = GetDpiForWindow(hwndSearch);
    *outH = MulDiv(kRgSearchHeightBase, (int)dpi, 96);
    *outW = clientW * kRgSearchWidthPct / 100;
    *outX = (clientW - *outW) / 2;
}

static void RgRepositionSearch(HWND hwndMain, HWND hwndSearch)
{
    if (!hwndMain || !hwndSearch) return;
    if (!IsWindow(hwndMain) || !IsWindow(hwndSearch)) return;

    RECT rcClient;
    GetClientRect(hwndMain, &rcClient);
    if (rcClient.right <= 0) return;

    RECT rcSearch;
    GetWindowRect(hwndSearch, &rcSearch);
    MapWindowPoints(HWND_DESKTOP, hwndMain, reinterpret_cast<POINT*>(&rcSearch), 2);

    int newX, newW, newH;
    RgComputeSearchGeometry(hwndSearch, rcClient.right, &newX, &newW, &newH);

    const int rowH = rcSearch.bottom - rcSearch.top;
    const int newY = rowH > newH ? rcSearch.top + (rowH - newH) / 2 : rcSearch.top;

    // Grow the actual window downward past the visible pill (see
    // kRgSearchTextNudge) -- top/visible height/width are unaffected, only
    // the true client height (which drives the native single-line edit's
    // vertical text centering) increases.
    const UINT dpi     = GetDpiForWindow(hwndSearch);
    const int  extra   = 2 * MulDiv(kRgSearchTextNudge, (int)dpi, 96);
    rg_searchVisibleH.store(newH, std::memory_order_relaxed);

    SetWindowPos(hwndSearch, nullptr, newX, newY, newW, newH + extra,
        SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);

    rg_searchBarBottom.store(newY + newH, std::memory_order_relaxed);
}

// ---------------------------------------------------------------------------
// Forward declarations for subclass procs
// ---------------------------------------------------------------------------
// 5-param WH_SUBCLASSPROC form (no uIdSubclass) -- these install via
// WindhawkUtils::SetWindowSubclassFromAnyThread, which derives its own
// uIdSubclass from the proc pointer and never exposes it to the callback.
static LRESULT CALLBACK RgMainSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
static HBRUSH RgRenameCtlColor(HDC dc, HWND edit);
static LRESULT CALLBACK RgTVSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
static LRESULT CALLBACK RgLVSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
static LRESULT CALLBACK RgHdrSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
static LRESULT CALLBACK RgSearchSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);

// Report view uses the small-image slot for both content and row geometry.
// Pad the actual value images at their original indices and size.
static HIMAGELIST rg_listRowPadding;
static HIMAGELIST rg_listOriginalImages;
static bool rg_listChangingPadding;
// The padded image adds to the ListView's own icon inset.
static constexpr int kRgListGutterDip = 12;
static constexpr int kRgListHeaderHeightDip = 28;
static constexpr float kRgListHeaderTextBoostDip = 1.f;

static HIMAGELIST RgCreatePaddedValueImages(HIMAGELIST source, int gutter, int minHeight)
{
    int cx = 0, cy = 0;
    const int count = ImageList_GetImageCount(source);
    if (count <= 0 || count > 256 || !ImageList_GetIconSize(source, &cx, &cy) ||
        cx <= 0 || cy <= 0 || cx > 128 || cy > 128)
        return nullptr;
    const int width = cx + gutter;
    const int height = std::max(cy, minHeight);
    const size_t size = static_cast<size_t>(width) * height;
    HIMAGELIST output = ImageList_Create(width, height, ILC_COLOR32 | ILC_MASK, count, 1);
    if (!output)
        return nullptr;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    struct {
        BITMAPINFOHEADER header;
        RGBQUAD colors[2];
    } maskInfo{{sizeof(BITMAPINFOHEADER), width, -height, 1, 1, BI_RGB},
               {{0, 0, 0, 0}, {255, 255, 255, 0}}};
    void* maskBits = nullptr;
    HBITMAP mask = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&maskInfo),
                                   DIB_RGB_COLORS, &maskBits, nullptr, 0);
    const size_t maskStride = (static_cast<size_t>(width) + 31) / 32 * 4;
    HDC dc = CreateCompatibleDC(nullptr);
    const HGDIOBJ previous = dc && bitmap ? SelectObject(dc, bitmap) : nullptr;
    bool ok = previous && bits && mask && maskBits;
    if (ok) {
        // Two opaque draws recover alpha for legacy masked and 32-bit icons.
        auto* pixels = static_cast<DWORD*>(bits);
        std::vector<DWORD> black(size);
        for (int i = 0; i < count && ok; ++i) {
            const int y = (height - cy) / 2;
            std::fill_n(pixels, size, 0xFF000000);
            ok = ImageList_Draw(source, i, dc, gutter, y, ILD_TRANSPARENT) != FALSE;
            GdiFlush();
            std::copy_n(pixels, size, black.begin());
            std::fill_n(pixels, size, 0xFFFFFFFF);
            ok = ok && ImageList_Draw(source, i, dc, gutter, y, ILD_TRANSPARENT) != FALSE;
            GdiFlush();
            auto* maskPixels = static_cast<BYTE*>(maskBits);
            std::fill_n(maskPixels, maskStride * height, BYTE{0});
            for (size_t px = 0; px < size; ++px) {
                const int alpha = 255 - std::clamp(
                    static_cast<int>(GetRValue(pixels[px])) - GetRValue(black[px]), 0, 255);
                pixels[px] = (static_cast<DWORD>(alpha) << 24) | (black[px] & 0xFFFFFF);
                if (!alpha) {
                    const size_t x = px % width;
                    maskPixels[px / width * maskStride + x / 8] |= 0x80 >> (x % 8);
                }
            }
            SelectObject(dc, previous);
            ok = ok && ImageList_Add(output, bitmap, mask) == i;
            SelectObject(dc, bitmap);
        }
    }
    if (previous)
        SelectObject(dc, previous);
    if (dc)
        DeleteDC(dc);
    if (bitmap)
        DeleteObject(bitmap);
    if (mask)
        DeleteObject(mask);
    if (!ok) {
        ImageList_Destroy(output);
        return nullptr;
    }
    return output;
}

static constexpr UINT_PTR kRgListPillTimer = 0x5247504C;
struct RgListPillMotion {
    double start;
    float scale;
    float opacity;
    bool incoming;
};
static std::unordered_map<int, RgListPillMotion> rg_listPillMotions;

static void RgClearListPillMotions(HWND hwnd)
{
    if (rg_listPillMotions.empty())
        return;
    KillTimer(hwnd, kRgListPillTimer);
    rg_listPillMotions.clear();
    InvalidateRect(hwnd, nullptr, TRUE);
}

static std::pair<float, float> RgSampleListPill(const RgListPillMotion& motion, double now)
{
    PillTransitionSnapshot snap;
    snap.incomingStartScale = snap.outgoingScale = motion.scale;
    snap.incomingStartOpacity = snap.outgoingStartOpacity = motion.opacity;
    const auto state = PillSampleListViewIndicator(snap, std::max(0.0, now - motion.start));
    return motion.incoming
        ? std::pair{state.incomingScale, state.incomingOpacity}
        : std::pair{state.outgoingScale, state.outgoingOpacity};
}

static void RgListSelectionChanged(HWND hwnd, const NMLISTVIEW& change)
{
    if (!(change.uChanged & LVIF_STATE) || !((change.uOldState ^ change.uNewState) & LVIS_SELECTED))
        return;
    if (!SysAnimationsEnabled() || change.iItem < 0 || rg_listPillMotions.size() >= 32) {
        RgClearListPillMotions(hwnd);
        return;
    }
    const bool selected = (change.uNewState & LVIS_SELECTED) != 0;
    const bool startTimer = rg_listPillMotions.empty();
    const double now = TimerGetSeconds();
    const auto previous = rg_listPillMotions.find(change.iItem);
    const float start = selected ? 0.f : 1.f;
    const auto [scale, opacity] = previous == rg_listPillMotions.end()
        ? std::pair{start, start} : RgSampleListPill(previous->second, now);
    rg_listPillMotions[change.iItem] = {now, scale, opacity, selected};
    if (startTimer && !SetTimer(hwnd, kRgListPillTimer, 16, nullptr))
        RgClearListPillMotions(hwnd);
}

static void RgTickListPills(HWND hwnd)
{
    const double now = TimerGetSeconds();
    for (auto it = rg_listPillMotions.begin(); it != rg_listPillMotions.end();) {
        const double duration = it->second.incoming ? PILL_LISTVIEW_SCALE_DUR : PILL_LISTVIEW_OPACITY_DUR;
        RECT rect{};
        if (ListView_GetItemRect(hwnd, it->first, &rect, LVIR_BOUNDS))
            InvalidateRect(hwnd, &rect, TRUE);
        if (now - it->second.start >= duration)
            it = rg_listPillMotions.erase(it);
        else
            ++it;
    }
    if (rg_listPillMotions.empty())
        KillTimer(hwnd, kRgListPillTimer);
}

static void RgPaintListItemOverlay(HWND hwnd, const NMCUSTOMDRAW& cd, bool listHasFocus);

static void RgSetListRowPadding(HWND hwnd, bool enable, bool refreshImages = false)
{
    if (rg_listChangingPadding)
        return;
    rg_listChangingPadding = true;
    struct ResetPaddingGuard {
        ~ResetPaddingGuard() { rg_listChangingPadding = false; }
    } resetGuard;
    const bool usePadding = enable && g_rgListDrawEnabled &&
        !rg_unloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        ListView_GetView(hwnd) == LV_VIEW_DETAILS &&
        !ListView_GetImageList(hwnd, LVSIL_STATE) &&
        !(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL);
    const HIMAGELIST current = ListView_GetImageList(hwnd, LVSIL_SMALL);
    const HIMAGELIST source = rg_listRowPadding ? rg_listOriginalImages : current;
    HIMAGELIST next = nullptr;
    if (usePadding && source) {
        const int dpi = GetDpiForWindow(hwnd);
        const int gutter = std::max(1, MulDiv(kRgListGutterDip, dpi, 96));
        const int height = std::max(1, MulDiv(kRgItemHeightDip, dpi, 96) - 1);
        int srcWidth = 0, srcHeight = 0, oldWidth = 0, oldHeight = 0;
        if (!refreshImages && rg_listRowPadding &&
            ImageList_GetImageCount(source) == ImageList_GetImageCount(rg_listRowPadding) &&
            ImageList_GetIconSize(source, &srcWidth, &srcHeight) &&
            ImageList_GetIconSize(rg_listRowPadding, &oldWidth, &oldHeight) &&
            oldWidth == srcWidth + gutter && oldHeight == std::max(height, srcHeight))
            return;
        next = RgCreatePaddedValueImages(source, gutter, height);
        if (!next)
            return;
        if (!SetPropW(hwnd, kCustomDrawProp, reinterpret_cast<HANDLE>(1))) {
            ImageList_Destroy(next);
            return;
        }
    } else if (!rg_listRowPadding) {
        return;
    }

    const HIMAGELIST desired = next ? next : source;
    ListView_SetImageList(hwnd, desired, LVSIL_SMALL);
    const bool applied = ListView_GetImageList(hwnd, LVSIL_SMALL) == desired;
    if (applied) {
        if (rg_listRowPadding)
            ImageList_Destroy(rg_listRowPadding);
        rg_listRowPadding = next;
        rg_listOriginalImages = next ? source : nullptr;
    } else if (next) {
        ImageList_Destroy(next);
    }
    if (!rg_listRowPadding) {
        RemovePropW(hwnd, kCustomDrawProp);
        RgClearListPillMotions(hwnd);
    }
    InvalidateRect(hwnd, nullptr, TRUE);
}

// ---------------------------------------------------------------------------
// Subclass: main regedit window
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RgMainSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR /*dwRefData*/)
{
    if (const UINT refreshMsg = g_rgRefreshColorsMessage.load(std::memory_order_acquire);
        refreshMsg && msg == refreshMsg) {
        RgRefreshColorResources();
        if (HWND lv = rg_hwndLV.load(std::memory_order_acquire); lv && g_rgListRowsMessage)
            SendMessageW(lv, g_rgListRowsMessage, TRUE, 0);
        RedrawWindow(hwnd, nullptr, nullptr,
            RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        return 0;
    }
    if (const UINT resetDividerMsg = g_rgResetDividerMessage.load(std::memory_order_acquire);
        resetDividerMsg && msg == resetDividerMsg) {
        RgDividerResetOnMainThread(hwnd);
        return 0;
    }

    switch (msg) {

    case WM_ERASEBKGND:
        if (rg_tvBkBrush) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect_orig(reinterpret_cast<HDC>(wp), &rc, rg_tvBkBrush);
            RgPaintCardStroke(hwnd, reinterpret_cast<HDC>(wp));
            return 1;
        }
        break;

    // UAH menu bar — the UAHMENUBAR HDC is a WINDOW DC (includes NC area).
    // Coordinates are window-relative, NOT client-relative.
    // GetMenuBarInfo returns screen coords; convert via GetWindowRect offset.
    case 0x0091: // WM_UAHDRAWMENU
    {
        // Per-window, not IsSystemDarkMode -- matches UAHWndProc's own check
        // for the same message elsewhere in the file. This mod can force
        // regedit dark independent of the OS-wide setting, and the raw
        // system check disagreed with that, leaving a light menu bar in an
        // otherwise-dark regedit window (or vice versa).
        const bool dark = IsHwndDarkMode(hwnd);
        // Fixed per-window colors, not the hooked GetSysColor, which follows
        // the global mode. Light is WinUI's SolidBackgroundFillColorBase;
        // Mica: black reveals the backdrop behind the bar.
        const COLORREF barBg = RgMicaActive() ? RGB(0, 0, 0)
            : dark ? kRgDkMenuBk : WinUI::Light::SolidBackgroundFillColorBase.rgb;

        struct { HMENU hMenu; HDC hdc; DWORD dwFlags; } *pBar =
            reinterpret_cast<decltype(pBar)>(lp);
        if (!pBar || !pBar->hdc) break;

        MENUBARINFO mbi = { sizeof(mbi) };
        if (!GetMenuBarInfo(hwnd, OBJID_MENU, 0, &mbi)) break;

        // Convert screen coords to window-relative coords
        RECT rcWin;
        GetWindowRect(hwnd, &rcWin);
        const int winW = rcWin.right - rcWin.left;

        RECT rcBar;
        rcBar.left   = 0;  // full window width
        rcBar.top    = mbi.rcBar.top  - rcWin.top;
        rcBar.right  = winW;
        rcBar.bottom = mbi.rcBar.bottom - rcWin.top;

        if (HBRUSH hBr = GetCachedSolidBrush(barBg))
            FillRect_orig(pBar->hdc, &rcBar, hBr);
        return 0;
    }

    case 0x0092: // WM_UAHDRAWMENUITEM
    {
        // Per-window, not IsSystemDarkMode -- see the WM_UAHDRAWMENU case above.
        const bool dark = IsHwndDarkMode(hwnd);
        // Same bar color as the WM_UAHDRAWMENU case above.
        const COLORREF barBg = RgMicaActive() ? RGB(0, 0, 0)
            : dark ? kRgDkMenuBk : WinUI::Light::SolidBackgroundFillColorBase.rgb;

        auto* pItem = reinterpret_cast<UAHDRAWMENUITEM*>(lp);
        if (!pItem || !pItem->um.hdc) break;

        const bool isDisabled = (pItem->dis.itemState & (ODS_GRAYED | ODS_DISABLED)) != 0;
        const bool isHot      = (pItem->dis.itemState & ODS_HOTLIGHT) != 0;
        const bool isSelected = (pItem->dis.itemState & ODS_SELECTED) != 0;
        const bool isInactive = (GetForegroundWindow() != hwnd);

        if (HBRUSH hBr = GetCachedSolidBrush(barBg))
            FillRect_orig(pItem->um.hdc, &pItem->dis.rcItem, hBr);

        if ((isHot || isSelected) && !isDisabled && g_d2dFactory) {
            const RECT* rc = &pItem->dis.rcItem;
            const int w = rc->right - rc->left;
            const int h = rc->bottom - rc->top;
            if (w > 0 && h > 0) {
                const float scale = (float)GetDpiForWindow(hwnd) / (float)USER_DEFAULT_SCREEN_DPI;
                const float cr = ModernizerCornerRadius * scale;
                const float inset = 2.f * scale;
                Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> pRT;
                if (SUCCEEDED(CreateBoundD2DRenderTarget(pItem->um.hdc, rc,
                        g_d2dFactory, &pRT))) {
                    const float alpha = isSelected ? 0.12f : 0.08f;
                    const D2D1_COLOR_F hoverColor = dark
                        ? D2D1::ColorF(1.f, 1.f, 1.f, alpha)
                        : D2D1::ColorF(0.f, 0.f, 0.f, alpha * 0.75f);
                    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> hoverBr;
                    pRT->CreateSolidColorBrush(hoverColor, &hoverBr);
                    if (hoverBr) {
                        pRT->BeginDraw();
                        pRT->FillRoundedRectangle(
                            D2D1::RoundedRect(
                                D2D1::RectF(inset, inset, (float)w - inset, (float)h - inset),
                                cr, cr),
                            hoverBr.Get());
                        if (pRT->EndDraw() == (HRESULT)D2DERR_RECREATE_TARGET) {
                            pRT.Reset();
                            CachedTlsRTRecreate();
                        }
                    }
                }
            }
        }

        wchar_t menuStr[256] = {};
        MENUITEMINFO mii{ sizeof(mii), MIIM_STRING };
        mii.dwTypeData = menuStr;
        mii.cch = ARRAYSIZE(menuStr) - 1;
        if (!GetMenuItemInfoW(pItem->um.hMenu, pItem->umi.iPosition, TRUE, &mii))
            return 0;

        DTTOPTS dtto = { sizeof(dtto) };
        dtto.dwFlags = DTT_TEXTCOLOR;
        dtto.crText = (isDisabled || isInactive)
            ? (dark ? RGB(0xAA, 0xAA, 0xAA) : RGB(0x66, 0x66, 0x66))
            : (dark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x00, 0x00, 0x00));
        DWORD dtFlags = DT_CENTER | DT_SINGLELINE | DT_VCENTER;
        if (pItem->dis.itemState & ODS_NOACCEL)
            dtFlags |= DT_HIDEPREFIX;

        bool drawnViaD2D = false;
        {
            HFONT srcFont = (HFONT)GetCurrentObject(pItem->um.hdc, OBJ_FONT);
            LOGFONTW lf = {};
            if (srcFont && GetObjectW(srcFont, sizeof(lf), &lf)) {
                wcsncpy_s(lf.lfFaceName, L"Segoe UI Variable Text", _TRUNCATE);
                drawnViaD2D = DrawWinUiStyledTextDWrite(pItem->um.hdc, &pItem->dis.rcItem,
                    menuStr, mii.cch, lf, dtto.crText, dtFlags);
            }
        }
        if (!drawnViaD2D) {
            if (HTHEME menuTheme = OpenThemeData(hwnd, L"Menu")) {
                g_glowEntry = true;
                DrawThemeTextEx(menuTheme, pItem->um.hdc, MENU_BARITEM,
                    MBI_NORMAL, menuStr, mii.cch, dtFlags, &pItem->dis.rcItem, &dtto);
                g_glowEntry = false;
                CloseThemeData(menuTheme);
            }
        }
        return 0;
    }

    case WM_THEMECHANGED:
    case WM_SETTINGCHANGE:
        RgUpdateEnvironment();
        g_accentCacheDirty.store(true, std::memory_order_release);
        if (const UINT refreshMsg = g_rgRefreshColorsMessage.load(std::memory_order_acquire))
            PostMessageW(hwnd, refreshMsg, 0, 0);
        else {
            RgRefreshColorResources();
            RedrawWindow(hwnd, nullptr, nullptr,
                RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
        }
        // Regedit has no dedicated broadcast-listener window like Explorer's
        // ThemeMsgWndProc, so re-check the animations-enabled setting here.
        if (msg == WM_SETTINGCHANGE) g_animEnabled = -1;
        break;

    // Menu bar bottom line: the system draws a 1px separator between the menu
    // bar and the client area. This is redrawn AFTER our WM_UAHDRAWMENU handler
    // by DefWindowProc during WM_NCPAINT and WM_ACTIVATE. We post-process both
    // messages to paint over it. (Technique from dark-mode-context-menus mod's
    // DrawUAHMenuNCBottomLine, based on Notepad++ dark mode implementation.)
    case WM_NCPAINT:
    case WM_ACTIVATE: {
        const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
        const bool mica = RgMicaActive();
        const bool dark = IsHwndDarkMode(hwnd);

        MENUBARINFO mbi2 = { sizeof(mbi2) };
        if (GetMenuBarInfo(hwnd, OBJID_MENU, 0, &mbi2)) {
            // Client rect in SCREEN coords → window-relative
            RECT rcClient;
            GetClientRect(hwnd, &rcClient);
            MapWindowPoints(hwnd, nullptr, reinterpret_cast<POINT*>(&rcClient), 2);
            RECT rcWin;
            GetWindowRect(hwnd, &rcWin);
            OffsetRect(&rcClient, -rcWin.left, -rcWin.top);

            // The line is 1px above the client area top
            RECT rcLine = { rcClient.left, rcClient.top - 1,
                            rcClient.right, rcClient.top };

            HDC hdcWin = GetWindowDC(hwnd);
            if (hdcWin) {
                // Use the menu bar's own color to erase the native separator.
                if (HBRUSH hBr = GetCachedSolidBrush(mica ? RGB(0, 0, 0)
                        : dark ? kRgDkMenuBk
                               : WinUI::Light::SolidBackgroundFillColorBase.rgb))
                    FillRect_orig(hdcWin, &rcLine, hBr);
                ReleaseDC(hwnd, hdcWin);
            }
        }
        return res;
    }

    case WM_CTLCOLOREDIT: {
        const HWND search = rg_hwndSearch.load(std::memory_order_acquire);
        const RgSearchState state = RgSearchCurrentState();
        HBRUSH brush = (HWND)lp == search ? RgSearchBrush(state) : nullptr;
        if (brush) {
            const bool dark = RgIsDarkMode();
            const COLORREF fill = RgSearchFill(dark, state);
            // TextControlForeground: TextFillColorPrimary in every state.
            SetTextColor((HDC)wp, WinUI::FlattenOver(WinUI::TextFillColorPrimary(dark), fill));
            SetBkColor((HDC)wp, fill);
            return (LRESULT)brush;
        }
        break;
    }

    case WM_NOTIFY: {
        const NMHDR* nm = reinterpret_cast<const NMHDR*>(lp);
        const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
        if (lv && nm && nm->hwndFrom == lv && GetPropW(lv, kCustomDrawProp) &&
            !rg_unloading.load(std::memory_order_acquire)) {
            if (nm->code == LVN_ITEMCHANGED)
                RgListSelectionChanged(lv, *reinterpret_cast<const NMLISTVIEW*>(lp));
            else if (nm->code == LVN_ODSTATECHANGED)
                RgClearListPillMotions(lv);
            else if (nm->code == NM_CUSTOMDRAW) {
                const auto& cd = reinterpret_cast<const NMLVCUSTOMDRAW*>(lp)->nmcd;
                const LRESULT native = DefSubclassProc(hwnd, msg, wp, lp);
                if (native & CDRF_SKIPDEFAULT)
                    return native;
                if (cd.dwDrawStage == CDDS_PREPAINT) {
                    if (t_rgListPaintHwnd == lv)
                        t_rgListTextRow = {};
                    return native | CDRF_NOTIFYITEMDRAW;
                }
                if (cd.dwDrawStage == CDDS_ITEMPREPAINT) {
                    if (t_rgListPaintHwnd == lv)
                        t_rgListTextRow = cd.rc;
                    return native | CDRF_NOTIFYPOSTPAINT | CDRF_SKIPPOSTPAINT;
                }
                if (cd.dwDrawStage == CDDS_ITEMPOSTPAINT) {
                    if (t_rgListPaintHwnd == lv)
                        t_rgListTextRow = {};
                    RgPaintListItemOverlay(lv, cd, GetFocus() == lv);
                }
                return native;
            }
            break;
        }

        const HWND tv = rg_hwndTV.load(std::memory_order_acquire);

        if (!tv || !nm || nm->hwndFrom != tv) break;

        // Selection change: start pill expand animation at destination item
        if (nm->code == TVN_SELCHANGEDW || nm->code == TVN_SELCHANGEDA) {
            const NMTREEVIEW* nmt = reinterpret_cast<const NMTREEVIEW*>(lp);
            // No OS/mod animation: leave rg_pillAnimItem unset so the pill
            // paints at its full (scale==1.0) size on the very next paint
            // instead of easing in (see the `rg_pillAnimItem == hItem` check
            // in the pill paint code above).
            if (SysAnimationsEnabled()) {
                const DOUBLE now = TimerGetSeconds();
                float outgoingScale = 1.0f;
                float outgoingOpacity = 1.0f;
                float incomingScale = 0.0f;
                float incomingOpacity = 0.0f;
                if (rg_pillAnimItem) {
                    const PillListViewIndicatorState activeState =
                        RgSamplePillAnimation(now);
                    auto sampleItem = [&activeState](
                        HTREEITEM item, HTREEITEM activeIncoming,
                        HTREEITEM activeOutgoing, float defaultScale,
                        float defaultOpacity, float* itemScale,
                        float* itemOpacity) {
                        *itemScale = defaultScale;
                        *itemOpacity = defaultOpacity;
                        if (item == activeIncoming) {
                            *itemScale = activeState.incomingScale;
                            *itemOpacity = activeState.incomingOpacity;
                        } else if (item == activeOutgoing) {
                            *itemScale = activeState.outgoingScale;
                            *itemOpacity = activeState.outgoingOpacity;
                        }
                    };
                    sampleItem(nmt->itemOld.hItem, rg_pillAnimItem,
                        rg_pillAnimPrevItem, 1.0f, 1.0f,
                        &outgoingScale, &outgoingOpacity);
                    sampleItem(nmt->itemNew.hItem, rg_pillAnimItem,
                        rg_pillAnimPrevItem, 0.0f, 0.0f,
                        &incomingScale, &incomingOpacity);
                    RgInvalidatePillItems(tv);
                }
                rg_pillAnimPrevItem = nmt->itemOld.hItem;
                rg_pillAnimItem     = nmt->itemNew.hItem;
                rg_pillAnimStart = now;
                rg_pillOutgoingScale = outgoingScale;
                rg_pillOutgoingStartOpacity = outgoingOpacity;
                rg_pillIncomingStartScale = incomingScale;
                rg_pillIncomingStartOpacity = incomingOpacity;
                if (!SetTimer(hwnd, kRgPillAnimTimerId, 16, nullptr)) {
                    RgResetPillAnimationState();
                }
            } else {
                KillTimer(hwnd, kRgPillAnimTimerId);
                RgResetPillAnimationState();
            }
            RgInvalidatePillItems(tv);
            break;
        }

        // TreeView expand/collapse: start glyph rotation animation
        if (nm->code == TVN_ITEMEXPANDING) {
            if (!SysAnimationsEnabled()) break; // static angle read straight from TVIS_EXPANDED
            const NMTREEVIEW* nmt = reinterpret_cast<const NMTREEVIEW*>(lp);
            HTREEITEM hItem = nmt->itemNew.hItem;
            const bool expanding = (nmt->action & TVE_EXPAND) != 0;
            const float target = expanding ? 90.f : 0.f;
            const DWORD now = GetTickCount();

            auto it = rg_tvAnims.find(hItem);
            if (it == rg_tvAnims.end()) {
                RgTVItemAnim anim;
                anim.current = expanding ? 0.f : 90.f;
                anim.startAngle = anim.current;
                anim.target = target;
                anim.startTick = now;
                rg_tvAnims[hItem] = anim;
            } else {
                auto& anim = it->second;
                anim.current = GlyphChevronAngleAt(
                    anim.startAngle, anim.target, anim.startTick, now);
                anim.startAngle = anim.current;
                anim.target = target;
                anim.startTick = now;
            }

            if (rg_tvLastTick == 0) {
                rg_tvLastTick = now;
                SetTimer(hwnd, kRgTVAnimTimerId, 16, nullptr);
            }
            break;
        }

        // Prune deleted items from animation map
        if (nm->code == TVN_DELETEITEMW || nm->code == TVN_DELETEITEMA) {
            const NMTREEVIEW* nmt = reinterpret_cast<const NMTREEVIEW*>(lp);
            const HTREEITEM deletedItem = nmt->itemOld.hItem;
            rg_tvAnims.erase(deletedItem);
            TreePressedHoldInvalidateItem(tv, deletedItem);
            // Same dangling-HTREEITEM hazard NavHoverFadeInvalidateItem
            // guards against for the nav pane: comctl32 frees the item's
            // backing storage on delete, so rg_hoverFade must drop it
            // immediately rather than holding it across the fade's ~140ms
            // window (or the next timer tick's TreeView_GetItemRect call).
            if (rg_hoverFade.hotItem == deletedItem)
                RgHoverFadeClear(tv, false);
            if (rg_pillAnimItem == deletedItem) {
                KillTimer(hwnd, kRgPillAnimTimerId);
                RgResetPillAnimationState();
            } else if (rg_pillAnimPrevItem == deletedItem) {
                rg_pillAnimPrevItem = nullptr;
                rg_pillOutgoingStartOpacity = 0.0f;
            }
            break;
        }

        if (nm->code != NM_CUSTOMDRAW) break;

        const NMCUSTOMDRAW* cd = reinterpret_cast<const NMCUSTOMDRAW*>(lp);
        switch (cd->dwDrawStage) {
        case CDDS_PREPAINT:
            // Computed once per paint pass instead of once per visible row --
            // both are cheap individually but a tree with hundreds/thousands
            // of visible items (e.g. HKLM\SYSTEM\...\Enum) repaints them all
            // on every scroll/expand.
            s_rgTvPaintDpi  = GetDpiForWindow(tv);
            s_rgTvPaintDark = RgIsDarkMode();
            s_rgTvPaintScrollX = GetScrollPos(tv, SB_HORZ);
            if (t_rgTreeScrollRepaint == tv && rg_tvBkBrush) {
                RECT client{};
                if (GetClientRect(tv, &client))
                    FillRect_orig(cd->hdc, &client, rg_tvBkBrush);
            }
            {
                const HFONT treeFont =
                    reinterpret_cast<HFONT>(SendMessage(tv, WM_GETFONT, 0, 0));
                s_rgTvPaintFontValid = treeFont &&
                    GetObjectW(treeFont, sizeof(s_rgTvPaintFont), &s_rgTvPaintFont);
                if (s_rgTvPaintFontValid)
                    wcsncpy_s(s_rgTvPaintFont.lfFaceName, L"Segoe UI Variable Text",
                        _TRUNCATE);
            }
            return CDRF_NOTIFYITEMDRAW;

        case CDDS_ITEMPREPAINT: {
            // TreeView_BeginFakeCustomDraw sends this with an empty rect
            // while it measures item widths; nothing is painted then, and its
            // DC rejects the cached text's AlphaBlend. Same answer, no paint.
            if (IsRectEmpty(&cd->rc))
                return CDRF_SKIPDEFAULT;
            HDC       hdc   = cd->hdc;
            HTREEITEM hItem = (HTREEITEM)cd->dwItemSpec;
            const UINT dpi  = s_rgTvPaintDpi;
            const bool dark = s_rgTvPaintDark;

            const bool selected = (cd->uItemState & CDIS_SELECTED) != 0;
            // Native CDIS_HOT never arrives here -- comctl32 only computes a
            // hotItem with TVS_TRACKSELECT set, which regedit's tree
            // deliberately never gets (see ApplyTreeRuntimeSettings's
            // IsCurrentProcessRegedit exclusion). Hover is tracked
            // independently instead -- see RgHoverFade* above -- with its
            // own fade-in, same curve as NavHoverFadeState.
            const bool hot = !rg_hoverFade.fadingOut && rg_hoverFade.hotItem == hItem;
            const bool hoverFill = !selected && rg_hoverFade.hotItem == hItem;
            const float hoverProgress = hoverFill
                ? NavHoverFadeProgress(rg_hoverFade, TimerGetSeconds()) : 1.f;

            // Single TVM_GETITEM for everything this item's paint needs
            // (children/expanded/selected state, icon indices, text) --
            // was 3 separate SendMessage round-trips to the same control.
            wchar_t   itemText[512] = {};
            TVITEMEXW tvi = {};
            tvi.mask        = TVIF_CHILDREN | TVIF_STATE | TVIF_IMAGE |
                              TVIF_SELECTEDIMAGE | TVIF_TEXT;
            tvi.hItem       = hItem;
            tvi.stateMask   = TVIS_EXPANDED | TVIS_SELECTED;
            tvi.pszText     = itemText;
            tvi.cchTextMax  = ARRAYSIZE(itemText);
            SendMessage(tv, TVM_GETITEM, 0, reinterpret_cast<LPARAM>(&tvi));
            const bool hasChildren = (tvi.cChildren != 0);
            std::wstring singleLineStorage;
            const LPCWSTR rowText = RgSingleLineText(itemText, singleLineStorage).data();

            // Text rect
            RECT rcText = {};
            *reinterpret_cast<HTREEITEM*>(&rcText) = hItem;
            SendMessage(tv, TVM_GETITEMRECT, TRUE, reinterpret_cast<LPARAM>(&rcText));

            // Full item rect — use TVM_GETITEMRECT(FALSE) instead of cd->rc
            // because cd->rc can be stale during horizontal scroll (the TreeView
            // uses ScrollWindowEx which shifts pixels before updating cd->rc).
            RECT rcFullBuf = {};
            *reinterpret_cast<HTREEITEM*>(&rcFullBuf) = hItem;
            if (!SendMessage(tv, TVM_GETITEMRECT, FALSE, reinterpret_cast<LPARAM>(&rcFullBuf)))
                rcFullBuf = cd->rc; // fallback
            const RECT& rcFull = rcFullBuf;

            const bool pressed = IsTreeItemPressed(tv, &rcFull);
            const bool fillSelected =
                TreePressedFillSelected(tv, &rcFull, selected, pressed);
            const WinUI::Color foreground = NavigationItemForegroundColor(dark,
                g_settings.NeutralSelection,
                dark ? kRgDkTVText : kRgLtTVText, pressed);

            // Shared geometry
            const float hMf  = (float)MulDiv(kRgTVHMargin, (int)dpi, 96);
            const float dpiScale = dpi / 96.f;
            const float bgInset = kRgItemBackplateInsetX * dpiScale;
            const float bgTop = kRgItemBackplateInsetY * dpiScale;
            const float rBg = WinUI::ControlCornerRadius * dpiScale;
            const float wF   = (float)(rcFull.right  - rcFull.left);
            const float hF   = (float)(rcFull.bottom - rcFull.top);
            const int   gap  = MulDiv(3, (int)dpi, 96);

            // Glyph geometry
            HIMAGELIST himl = TreeView_GetImageList(tv, TVSIL_NORMAL);
            int iconW = MulDiv(16, (int)dpi, 96);
            int iconH = iconW;
            if (himl) { ImageList_GetIconSize(himl, &iconW, &iconH); }
            const int glyphW  = MulDiv(14, (int)dpi, 96);
            const int minX    = MulDiv(kRgTVLeftInset, (int)dpi, 96);
            // Resolve the original clamp before applying the scroll offset.
            const int glyphXNat = (int)(rcText.left - gap - iconW - gap - glyphW);
            const int scrollX = s_rgTvPaintScrollX;
            const int glyphX = glyphXNat + scrollX >= 0
                ? RgTreeScrolledLeft(glyphXNat, scrollX, minX) : glyphXNat;
            const int itemStart = hasChildren ? glyphXNat
                : static_cast<int>(rcText.left) - gap - iconW;
            const int bgPad = static_cast<int>(std::lround(bgInset));
            const float bgLeft = static_cast<float>(
                RgTreeScrolledLeft(itemStart - rcFull.left - bgPad, scrollX, bgPad));

            // Icon position -- computed early, before the icon is actually
            // drawn (GDI, further below), since the text rect drawn inside
            // the D2D session just below depends on iconXFinal.
            const int glyphXEnd = glyphX + glyphW;
            int iconX = (int)rcText.left - gap - iconW;
            int iconXFinal = (int)rcText.left;
            if (himl) {
                iconX = (std::max)(glyphXEnd + gap, iconX);
                iconXFinal = iconX + iconW + gap;
            }
            const int iconY = rcFull.top + (rcFull.bottom - rcFull.top - iconH) / 2;
            bool textDrawnViaD2D = false;

            // Rows without a tint, a pill or a turning chevron draw their
            // chevron and name from the raster cache, without a D2D session.
            bool rowCached = false;
            {
                const bool pillOutgoing = rg_pillAnimPrevItem == hItem &&
                    rg_pillAnimPrevItem != rg_pillAnimItem;
                float chevronAngle = (tvi.state & TVIS_EXPANDED) ? 90.f : 0.f;
                bool chevronTurning = false;
                if (hasChildren) {
                    auto it = rg_tvAnims.find(hItem);
                    if (it != rg_tvAnims.end()) {
                        it->second.rect = rcFull;
                        chevronAngle = it->second.current;
                        chevronTurning = it->second.current != it->second.target;
                    }
                }
                if (!selected && !hoverFill && !pressed && !pillOutgoing && !chevronTurning) {
                    const int textLeft =
                        (std::max)(iconXFinal, (int)rcText.left) - rcFull.left;
                    rowCached = RgTreeRowDrawCached(hdc, rcFull, hasChildren,
                        glyphX, glyphW, chevronAngle, textLeft,
                        (int)std::lround(wF - hMf), rowText, dark, dpi,
                        &textDrawnViaD2D);
                }
            }

            // ---- D2D phase: background tint + elastic pill + geometric chevron ----
            // Scroll artifacts are handled by WM_HSCROLL in RgTVSubclassProc
            // forcing a full RedrawWindow after every horizontal scroll.
            if (!rowCached && g_d2dFactory) {
                const bool premultiplied = RgMicaActive();
                if (rg_tvCachedRT && rg_tvCachedRTPremultiplied != premultiplied) {
                    RgReleaseTreePillBrushes();
                    rg_tvCachedRT->Release();
                    rg_tvCachedRT = nullptr;
                }
                if (!rg_tvCachedRT) {
                    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
                        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                            premultiplied ? D2D1_ALPHA_MODE_PREMULTIPLIED
                                          : D2D1_ALPHA_MODE_IGNORE),
                        0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
                        D2D1_FEATURE_LEVEL_DEFAULT);
                    HRESULT hr = g_d2dFactory->CreateDCRenderTarget(&props, &rg_tvCachedRT);
                    if (FAILED(hr)) rg_tvCachedRT = nullptr;
                    rg_tvCachedRTPremultiplied = premultiplied;
                }
                if (rg_tvCachedRT && SUCCEEDED(rg_tvCachedRT->BindDC(hdc, &rcFull))) {
                    rg_tvCachedRT->BeginDraw();

                    // Fade only the unselected hover fill. Selected+hover
                    // and pressed consume their exact NavigationView tokens.
                    if ((selected || hoverFill || pressed) && wF - bgInset > bgLeft &&
                        hF > 2.f * bgTop) {
                        const WinUI::Color fill = NavigationItemFillColor(dark,
                            g_settings.NeutralSelection, GetAccentFillDefault(dark),
                            fillSelected, hot || hoverFill, pressed);
                        const float opacity = fill.alpha / 255.f *
                            ((!selected && !pressed) ? hoverProgress : 1.f);
                        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
                        if (SUCCEEDED(rg_tvCachedRT->CreateSolidColorBrush(
                                RgBlendAccent(fill.rgb, opacity), &brush))) {
                            rg_tvCachedRT->FillRoundedRectangle(
                                D2D1::RoundedRect(
                                    D2D1::RectF(bgLeft, bgTop, wF - bgInset, hF - bgTop), rBg, rBg),
                                brush.Get());
                        }
                    }

                    // Both animated pills share their row's scroll-relative edge.
                    const bool incomingPill = selected;
                    const bool outgoingPill =
                        rg_pillAnimPrevItem == hItem &&
                        rg_pillAnimPrevItem != rg_pillAnimItem;
                    if (incomingPill || outgoingPill) {
                        const float pillW = kRgItemPillWidthDip * dpiScale;
                        float scale = 1.0f;
                        float pillOpacity = 1.0f;
                        if (rg_pillAnimItem) {
                            const PillListViewIndicatorState pillState =
                                RgSamplePillAnimation(TimerGetSeconds());
                            if (outgoingPill) {
                                scale = pillState.outgoingScale;
                                pillOpacity = pillState.outgoingOpacity;
                            } else if (rg_pillAnimItem == hItem) {
                                scale = pillState.incomingScale;
                                pillOpacity = pillState.incomingOpacity;
                            }
                        }

                        const float pillHalf = std::min(kRgItemPillHeightDip * dpiScale,
                            std::max(0.f, hF - 2.f * bgTop)) * 0.5f * scale;
                        const float cy = hF * 0.5f;
                        const float pTop = cy - pillHalf;
                        const float pBot = cy + pillHalf;

                        if (pillOpacity > 0.001f && pBot > pTop + 0.5f) {
                            const COLORREF ac = GetAccentFillDefault(dark);
                            const D2D1_RECT_F pillRect = D2D1::RectF(
                                bgLeft, pTop, bgLeft + pillW, pBot);
                            const COLORREF base = g_settings.AccentGradients
                                ? GetAccentFromPalette(12) : CLR_INVALID;
                            ID2D1Brush* pillBrush = RgGetTreePillBrush(
                                ac, base,
                                g_settings.AccentGradients, bgLeft, pTop,
                                pBot, pillOpacity);
                            if (pillBrush)
                                rg_tvCachedRT->FillRoundedRectangle(
                                    D2D1::RoundedRect(
                                        pillRect, pillW * 0.5f,
                                        pillW * 0.5f),
                                    pillBrush);
                        }
                    }

                    // Chevron: real Fluent glyph first (fixed "closed,
                    // pointing right" ChevronRightSmall shape, rotated by
                    // `angle` -- 0=closed, 90=open, or interpolated
                    // mid-animation -- same rotate-one-shape technique the
                    // hand-drawn lines below already used, and the same
                    // shared glyph helper Explorer's DrawChevronGlyph and
                    // the group-header chevron use). Hand-drawn lines only
                    // if no icon font is installed at all.
                    if (hasChildren) {
                        float angle = 0.f;
                        auto it = rg_tvAnims.find(hItem);
                        if (it != rg_tvAnims.end()) {
                            it->second.rect = rcFull;
                            angle = it->second.current;
                        } else {
                            angle = (tvi.state & TVIS_EXPANDED) ? 90.f : 0.f;
                        }

                        const float cellW = (float)glyphW;
                        const float cellH = hF;
                        const float arrowLen = fminf(cellW, cellH) * 0.30f;
                        const float adx = arrowLen * 0.866f;
                        const float ady = arrowLen * 0.5f;
                        const float cx  = (float)glyphX + cellW * 0.5f;
                        const float cy  = cellH * 0.5f;

                        // Same WinUI TreeViewItemForeground DrawChevronGlyph
                        // uses for the nav pane.
                        const WinUI::Color chevFg = pressed
                            ? WinUI::TextFillColorSecondary(dark)
                            : WinUI::TextFillColorPrimary(dark);
                        const D2D1_COLOR_F chevClr = D2D1::ColorF(
                            GetRValue(chevFg.rgb) / 255.f, GetGValue(chevFg.rgb) / 255.f,
                            GetBValue(chevFg.rgb) / 255.f, chevFg.alpha / 255.f);
                        const float strokeW = 1.6f * (float)dpi / 96.f;
                        Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> chevBr;
                        if (SUCCEEDED(rg_tvCachedRT->CreateSolidColorBrush(chevClr, &chevBr))) {
                            const int chevFontSizePx = std::max(1, (int)std::lround(
                                kTreeViewChevronGlyphDip * (float)dpi / 96.f));
                            if (!DrawChevronGlyphOnRT(rg_tvCachedRT, kChevronGlyphRight,
                                    cellW, cellH, cx, cy, angle, chevBr.Get(), chevFontSizePx)) {
                                if (angle != 0.f)
                                    rg_tvCachedRT->SetTransform(
                                        D2D1::Matrix3x2F::Rotation(angle, D2D1::Point2F(cx, cy)));
                                D2D1_POINT_2F ptTip  = { cx + ady, cy };
                                D2D1_POINT_2F ptTop  = { cx - ady, cy - adx };
                                D2D1_POINT_2F ptBot  = { cx - ady, cy + adx };
                                rg_tvCachedRT->DrawLine(ptTop, ptTip, chevBr.Get(), strokeW);
                                rg_tvCachedRT->DrawLine(ptBot, ptTip, chevBr.Get(), strokeW);
                                if (angle != 0.f)
                                    rg_tvCachedRT->SetTransform(D2D1::Matrix3x2F::Identity());
                            }
                        }
                    }

                    // Text -- same open D2D session as the background/pill/
                    // chevron above, so no extra BeginDraw/EndDraw per item.
                    // Icon still draws via GDI below (ImageList_Draw needs a
                    // real HDC), after this session ends.
                    if (s_rgTvPaintFontValid) {
                        const int textLeft = (std::max)(iconXFinal, (int)rcText.left);
                        RECT rcDraw = {
                            textLeft - rcFull.left, 0,
                            (LONG)std::lround(wF - hMf), (LONG)std::lround(hF)
                        };
                        textDrawnViaD2D = DrawWinUiStyledTextDWriteInSession(
                            rg_tvCachedRT, &rcDraw, rowText, -1, s_rgTvPaintFont,
                            foreground.rgb,
                            DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS,
                            dpi, foreground.alpha / 255.f);
                    }

                    const HRESULT hrEnd = rg_tvCachedRT->EndDraw();
                    if (hrEnd == D2DERR_RECREATE_TARGET) {
                        RgReleaseTreePillBrushes();
                        rg_tvCachedRT->Release();
                        rg_tvCachedRT = nullptr;
                        textDrawnViaD2D = false;
                    }
                }
            }

            // ---- GDI phase: icon + text fallback ----

            // Icon
            if (himl) {
                const bool sel = (tvi.state & TVIS_SELECTED) != 0;
                int idx = (sel && tvi.iSelectedImage >= 0) ? tvi.iSelectedImage : tvi.iImage;

                // Monochrome glyphs consume the foreground state without
                // rebuilding the native image list. Keep its icons as fallback.
                bool drewGlyphIcon = false;
                if (g_settings.RgGlyphIcons) {
                    const wchar_t* glyph = hItem == TreeView_GetRoot(tv)
                        ? GLYPH_THISPC : GLYPH_FOLDER;
                    const COLORREF base = sel ? GetAccentFillDefault(dark)
                        : (dark ? RGB(255, 255, 255) : RGB(25, 26, 26));
                    const WinUI::Color glyphForeground = NavigationItemForegroundColor(
                        dark, g_settings.NeutralSelection, base, pressed);
                    const RECT cell = {iconX, iconY, iconX + iconW, iconY + iconH};
                    const int size = (std::max)(1, iconW * 8 / 10);
                    drewGlyphIcon = DrawChevronGlyphCached(hdc, cell, glyph,
                        0.f, size, dark, pressed, &glyphForeground);
                    if (!drewGlyphIcon) {
                        drewGlyphIcon = DrawGlyphDWAlpha(hdc, cell, D2D1::ColorF(
                            GetRValue(glyphForeground.rgb) / 255.f,
                            GetGValue(glyphForeground.rgb) / 255.f,
                            GetBValue(glyphForeground.rgb) / 255.f,
                            glyphForeground.alpha / 255.f), glyph, size, 0.f);
                    }
                }
                // The root has no selected-image slot; its existing HICON
                // cache holds the handle and locks it throughout the draw.
                if (!drewGlyphIcon && sel && g_settings.RegeditSection && g_settings.RgGlyphIcons &&
                    hItem == TreeView_GetRoot(tv)) {
                    int glyphCx = iconW, glyphCy = iconH;
                    ImageList_GetIconSize(himl, &glyphCx, &glyphCy);
                    drewGlyphIcon = RgThisPcAccentIconDraw(hdc, iconX, iconY,
                        glyphCx, glyphCy, dark, GetAccentFillDefault(dark));
                }
                if (!drewGlyphIcon && idx >= 0)
                    ImageList_Draw(himl, idx, hdc, iconX, iconY, ILD_TRANSPARENT);
            }

            // Text fallback -- only if the D2D session above couldn't draw it
            // (D2D unavailable, format/brush creation failed, device lost).
            if (!textDrawnViaD2D) {
                const HFONT hFont = reinterpret_cast<HFONT>(SendMessage(tv, WM_GETFONT, 0, 0));
                const HFONT hOld  = hFont ? static_cast<HFONT>(SelectObject(hdc, hFont)) : nullptr;

                SetTextColor(hdc, WinUI::FlattenOver(foreground,
                    dark ? kRgDkTVBk : kRgLtTVBk));
                SetBkMode(hdc, TRANSPARENT);

                const int textLeft = (std::max)(iconXFinal, (int)rcText.left);
                RECT rcDraw = {
                    textLeft, rcFull.top,
                    rcFull.right - MulDiv(kRgTVHMargin, (int)dpi, 96),
                    rcFull.bottom
                };
                g_glowEntry = true;
                DrawTextW(hdc, rowText, -1, &rcDraw,
                    DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                g_glowEntry = false;

                if (hOld) SelectObject(hdc, hOld);
            }

            return CDRF_SKIPDEFAULT;
        }
        }
        break;
    }

    case WM_TIMER: {
        // Pill stretch animation timer
        if (wp == kRgPillAnimTimerId) {
            const HWND tvPill = rg_hwndTV.load(std::memory_order_acquire);
            if (!tvPill || !IsWindow(tvPill)) {
                KillTimer(hwnd, kRgPillAnimTimerId);
                RgResetPillAnimationState();
                break;
            }
            DOUBLE elapsed = TimerGetSeconds() - rg_pillAnimStart;
            if (elapsed >= PILL_LISTVIEW_SCALE_DUR) {
                KillTimer(hwnd, kRgPillAnimTimerId);
                RgInvalidatePillItems(tvPill);
                RgResetPillAnimationState();
                return 0;
            }
            RgInvalidatePillItems(tvPill);
            return 0;
        }

        // Menu-theme flush (one-shot, see kRgFlushMenuTimerId)
        if (wp == kRgFlushMenuTimerId) {
            KillTimer(hwnd, kRgFlushMenuTimerId);
            if (rg_FlushMenuThemes) rg_FlushMenuThemes();
            DrawMenuBar(hwnd);
            return 0;
        }

        // Chevron rotation timer
        if (wp != kRgTVAnimTimerId) break;

        const HWND tvTimer = rg_hwndTV.load(std::memory_order_acquire);

        if (!tvTimer || !IsWindow(tvTimer)) {
            KillTimer(hwnd, kRgTVAnimTimerId);
            rg_tvLastTick = 0;
            rg_tvAnims.clear();
            break;
        }

        const DWORD now = GetTickCount();
        rg_tvLastTick = now;

        bool anyMoving = false;
        RECT unionRect = {};
        bool hasRect = false;
        for (auto it = rg_tvAnims.begin(); it != rg_tvAnims.end(); ) {
            auto& anim = it->second;
            if (anim.current == anim.target) {
                it = rg_tvAnims.erase(it);
                continue;
            }
            anim.current = GlyphChevronAngleAt(
                anim.startAngle, anim.target, anim.startTick, now);
            if (anim.current == anim.target)
                anim.startTick = 0;
            if (anim.rect.right > anim.rect.left) {
                if (!hasRect) { unionRect = anim.rect; hasRect = true; }
                else          UnionRect(&unionRect, &unionRect, &anim.rect);
            }
            if (anim.current != anim.target) {
                anyMoving = true;
                ++it;
            } else {
                it = rg_tvAnims.erase(it);
            }
        }

        if (hasRect) {
            InvalidateRect(tvTimer, &unionRect, FALSE);
        } else if (!anyMoving) {
            KillTimer(hwnd, kRgTVAnimTimerId);
            rg_tvLastTick = 0;
        }
        // else: something is still moving but none of the tracked anims have
        // a resolvable rect yet (e.g. the tick right after TVN_ITEMEXPANDING,
        // before NM_CUSTOMDRAW has painted the item once and populated
        // anim.rect) -- skip invalidating this frame rather than falling
        // back to the whole HWND. The numeric state above already advanced,
        // so the next tick redraws correctly once the item's own paint
        // catches up.
        return 0;
    }

    case WM_NCDESTROY:
        RemovePropW(hwnd, kOwnerProp);
        KillTimer(hwnd, kRgTVAnimTimerId);
        KillTimer(hwnd, kRgPillAnimTimerId);
        KillTimer(hwnd, kRgFlushMenuTimerId);
        rg_tvAnims.clear();
        rg_tvLastTick = 0;
        RgResetPillAnimationState();
        RgDividerResetTrackingThreadSafe();
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgMainSubclassProc);
        rg_hwndMain.store(nullptr, std::memory_order_release);
        rg_hwndTV.store(nullptr, std::memory_order_release);
        rg_hwndLV.store(nullptr, std::memory_order_release);
        rg_hwndHdr.store(nullptr, std::memory_order_release);
        rg_hwndSearch.store(nullptr, std::memory_order_release);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Subclass: SysTreeView32 (regedit)
// ---------------------------------------------------------------------------
// The tree keeps its client edge: without it SysTreeView32 leaves stale
// pixels along its right side when the splitter resizes it (reproduced
// natively by removing the edge). The edge ring is painted over in the
// tree's own background instead, black where a backdrop shows through.
static void RgPaintTreeEdge(HWND hwnd)
{
    RECT wr, cr;
    if (!rg_tvBkBrush || !GetWindowRect(hwnd, &wr) || !GetClientRect(hwnd, &cr))
        return;
    MapWindowPoints(hwnd, nullptr, reinterpret_cast<POINT*>(&cr), 2);
    const int edgeX = cr.left - wr.left;
    const int edgeY = cr.top - wr.top;
    if (edgeX <= 0 && edgeY <= 0)
        return;
    const int w = wr.right - wr.left;
    const int h = wr.bottom - wr.top;
    HDC dc = GetWindowDC(hwnd);
    if (!dc)
        return;
    ExcludeClipRect(dc, edgeX, edgeY, w - edgeX, h - edgeY);
    const RECT outer = { 0, 0, w, h };
    FillRect_orig(dc, &outer, rg_tvBkBrush);
    ReleaseDC(hwnd, dc);
}

static LRESULT CALLBACK RgTVSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR /*dwRefData*/)
{
    RgScrollbarOwnerScope scrollbarOwner(hwnd);
    if (msg == WM_CTLCOLOREDIT)
        if (HBRUSH brush = RgRenameCtlColor(reinterpret_cast<HDC>(wp), reinterpret_cast<HWND>(lp)))
            return reinterpret_cast<LRESULT>(brush);
    if (const UINT resetMsg =
            g_navHoverFadeResetMessage.load(std::memory_order_acquire);
        resetMsg && msg == resetMsg) {
        TreePressedHoldReset(hwnd, false);
        return 0;
    }

    switch (msg) {
    case WM_DPICHANGED_AFTERPARENT: {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        if (!rg_unloading.load(std::memory_order_acquire))
            RgApplyTreeMetrics(hwnd);
        return result;
    }
    // Native first: DefWindowProc paints the scrollbars here too.
    case WM_NCPAINT: {
        const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
        RgPaintTreeEdge(hwnd);
        return res;
    }

    case WM_ERASEBKGND:
        if (rg_tvBkBrush) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect_orig(reinterpret_cast<HDC>(wp), &rc, rg_tvBkBrush);
            return 1;
        }
        break;

    case WM_SIZE:
        // FALSE = don't erase. WM_ERASEBKGND handler fills bg separately.
        // TRUE caused full-treeview erase on every resize → visible flicker.
        InvalidateRect(hwnd, nullptr, FALSE);
        TreePressedHoldReset(hwnd, false);
        if (rg_hoverFade.fadingOut)
            RgHoverFadeClear(hwnd, false);
        {
            const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            RgHoverFadeSyncCursor(hwnd, false);
            return result;
        }

    // Horizontal scroll: the TreeView uses ScrollWindowEx (BitBlt) to shift
    // existing pixels, then only repaints the newly exposed strip. Custom-drawn
    // content gets BitBlt'd to stale positions. Force a full immediate repaint
    // after every horizontal scroll to redraw all items at correct coordinates.
    case WM_HSCROLL:
    case WM_MOUSEHWHEEL: {
        const int oldScrollX = GetScrollPos(hwnd, SB_HORZ);
        const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
        TreePressedHoldCancelVisible(hwnd, true);
        if (rg_hoverFade.fadingOut)
            RgHoverFadeClear(hwnd, false);
        // Clear the copied pixels inside custom draw's buffer, without
        // scheduling a separate background erase on the window.
        const HWND previous = t_rgTreeScrollRepaint;
        if (GetScrollPos(hwnd, SB_HORZ) != oldScrollX)
            t_rgTreeScrollRepaint = hwnd;
        RedrawWindow(hwnd, nullptr, nullptr,
            RDW_INVALIDATE | RDW_UPDATENOW);
        t_rgTreeScrollRepaint = previous;
        RgHoverFadeSyncCursor(hwnd, false);
        return res;
    }

    // TreeView may move already-painted pixels while scrolling or changing
    // its hierarchy. Only while a fade-out exists, erase both its old and
    // post-layout bounds so a partial frame cannot remain copied on screen.
    case TVM_EXPAND:
    case TVM_ENSUREVISIBLE:
    case WM_VSCROLL:
    case WM_MOUSEWHEEL:
    case WM_KEYDOWN:
        if (rg_hoverFade.hotItem ||
            (s_treePressedHoldState.hwnd == hwnd &&
             s_treePressedHoldState.holding)) {
            const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            TreePressedHoldCancelVisible(hwnd, true);
            RgHoverFadeClearAfterGeometryChange(hwnd);
            RgHoverFadeSyncCursor(hwnd, false);
            return res;
        }
        break;

    case WM_WINDOWPOSCHANGING: {
        auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
        const bool moving = !(pos->flags & SWP_NOMOVE);
        const bool sizing = !(pos->flags & SWP_NOSIZE);
        if (moving || sizing) {
            const int sb = rg_searchBarBottom.load(std::memory_order_relaxed);
            if (sb > 0) {
                const UINT dpi = GetDpiForWindow(GetParent(hwnd));
                const int  gp  = MulDiv(kRgSearchBarGap, (int)dpi, 96);
                const int  top = sb + gp;
                if (moving && sizing) {
                    const int bot = pos->y + pos->cy;
                    pos->y  = top;
                    pos->cy = (bot > top) ? (bot - top) : 0;
                } else if (moving) {
                    pos->y = top;
                }
            }
        }
        break;
    }

    // Hover fade: see RgHoverFade* above. Falls through to DefSubclassProc
    // in every case below (never consumed) so the tree's own mouse handling
    // (drag, tooltips) is unaffected.
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        TreePressedHoldBegin(hwnd, lp);
        {
            const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            RgHoverFadeSyncCursor(hwnd, true);
            return result;
        }

    case WM_LBUTTONUP: {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        TreePressedHoldCommit(hwnd, lp);
        RgHoverFadeSyncCursor(hwnd, true);
        return result;
    }

    case WM_MOUSEMOVE:
        RgHoverFadeHandleMouseMove(hwnd, lp);
        break;

    case WM_MOUSELEAVE:
        rg_hoverFade.trackingLeave = false;
        RgHoverFadeRetarget(hwnd, nullptr);
        break;

    case WM_TIMER:
        if (wp == kRgHoverFadeTimerId) {
            RgHoverFadeTimerTick(hwnd);
            return 0;
        }
        if (wp == TreePressedHoldTimerId()) {
            TreePressedHoldTimerTick(hwnd);
            return 0;
        }
        break;

    case WM_CANCELMODE:
    case WM_KILLFOCUS:
        TreePressedHoldReset(hwnd, true);
        break;

    case WM_CAPTURECHANGED: {
        if (lp != 0)
            TreePressedHoldReset(hwnd, true);
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        RgHoverFadeSyncCursor(hwnd, true);
        return result;
    }

    case WM_NCDESTROY:
        TreePressedHoldReset(hwnd, false);
        RgHoverFadeClear(hwnd, false);
        RemovePropW(hwnd, kRgOriginalTreeIndentProp);
        RemovePropW(hwnd, kCustomDrawProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgTVSubclassProc);
        rg_hwndTV.store(nullptr, std::memory_order_release);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Subclass: SysListView32 (regedit)
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RgLVSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR /*dwRefData*/)
{
    RgScrollbarOwnerScope scrollbarOwner(hwnd);
    if (msg == WM_CTLCOLOREDIT)
        if (HBRUSH brush = RgRenameCtlColor(reinterpret_cast<HDC>(wp), reinterpret_cast<HWND>(lp)))
            return reinterpret_cast<LRESULT>(brush);
    if (g_rgListRowsMessage && msg == g_rgListRowsMessage) {
        RgSetListRowPadding(hwnd, wp != 0);
        return 0;
    }
    if (msg == WM_PAINT || msg == WM_PRINT || msg == WM_PRINTCLIENT) {
        const HWND oldPaint = std::exchange(t_rgListPaintHwnd, hwnd);
        const RECT oldRow = std::exchange(t_rgListTextRow, RECT{});
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        t_rgListTextRow = oldRow;
        t_rgListPaintHwnd = oldPaint;
        return result;
    }
    switch (msg) {
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    case WM_CHANGEUISTATE:
    case WM_UPDATEUISTATE: {
        const HWND previous = std::exchange(t_rgListFocusUpdate, hwnd);
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        t_rgListFocusUpdate = previous;
        if (GetPropW(hwnd, kCustomDrawProp))
            InvalidateRect(hwnd, nullptr, TRUE);
        return result;
    }
    case WM_TIMER:
        if (wp == kRgListPillTimer) {
            RgTickListPills(hwnd);
            return 0;
        }
        break;
    case LVM_INSERTITEMW:
    case LVM_INSERTITEMA:
    case LVM_DELETEITEM:
    case LVM_DELETEALLITEMS:
    case LVM_SORTITEMS:
    case LVM_SORTITEMSEX:
    case LVM_SETITEMCOUNT:
        RgClearListPillMotions(hwnd);
        break;
    case LVM_GETIMAGELIST:
        if (wp == LVSIL_SMALL && rg_listRowPadding && !rg_listChangingPadding)
            return reinterpret_cast<LRESULT>(rg_listOriginalImages);
        break;
    case LVM_SETIMAGELIST:
        if ((wp == LVSIL_SMALL || wp == LVSIL_STATE) && !rg_listChangingPadding) {
            // Don't transfer ownership of our private image list to a caller.
            RgSetListRowPadding(hwnd, false);
            const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            RgSetListRowPadding(hwnd, true);
            return result;
        }
        break;
    case LVM_SETVIEW:
    case WM_DPICHANGED_AFTERPARENT:
    case WM_THEMECHANGED: {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        RgSetListRowPadding(hwnd, true, msg == WM_THEMECHANGED);
        return result;
    }
    case WM_SIZE:
        RgUpdateListViewRegion(hwnd);
        break;

    // The card stroke lives in the parent's pixels, outside the list: clear
    // it at the old bounds and draw it at the new ones.
    case WM_WINDOWPOSCHANGED:
        {
            const auto* pos = reinterpret_cast<const WINDOWPOS*>(lp);
            const HWND parent = GetParent(hwnd);
            if (parent && pos &&
                (pos->flags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE)) {
                static RECT s_lastRect = {};
                if (!IsRectEmpty(&s_lastRect))
                    RgInvalidateCardStroke(parent, s_lastRect);
                RECT now;
                if (GetWindowRect(hwnd, &now)) {
                    MapWindowPoints(nullptr, parent, reinterpret_cast<POINT*>(&now), 2);
                    RgInvalidateCardStroke(parent, now);
                    s_lastRect = now;
                }
            }
        }
        break;

    case WM_WINDOWPOSCHANGING: {
        auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
        const bool moving = !(pos->flags & SWP_NOMOVE);
        const bool sizing = !(pos->flags & SWP_NOSIZE);
        if (moving || sizing) {
            const int sb = rg_searchBarBottom.load(std::memory_order_relaxed);
            if (sb > 0) {
                const UINT dpi = GetDpiForWindow(GetParent(hwnd));
                const int  gp  = MulDiv(kRgSearchBarGap, (int)dpi, 96);
                const int  top = sb + gp;
                if (moving && sizing) {
                    const int bot = pos->y + pos->cy;
                    pos->y  = top;
                    pos->cy = (bot > top) ? (bot - top) : 0;
                } else if (moving) {
                    pos->y = top;
                }
            }
        }
        break;
    }

    case WM_NCDESTROY:
        RgSetListRowPadding(hwnd, false);
        RemovePropW(hwnd, kCustomDrawProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgLVSubclassProc);
        rg_hwndLV.store(nullptr, std::memory_order_release);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Subclass: SysHeader32 (regedit) -- full custom WM_PAINT
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RgHdrSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR /*dwRefData*/)
{
    switch (msg) {
    case HDM_LAYOUT: {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        auto* layout = reinterpret_cast<HDLAYOUT*>(lp);
        if (result && layout && layout->prc && layout->pwpos && layout->pwpos->cy > 0 &&
            !rg_unloading.load(std::memory_order_acquire)) {
            const int height = MulDiv(kRgListHeaderHeightDip, GetDpiForWindow(hwnd), 96);
            const int extra = std::max(0, height - layout->pwpos->cy);
            layout->pwpos->cy += extra;
            layout->prc->top += extra;
        }
        return result;
    }
    case WM_PAINT: {
        const bool dark = RgIsDarkMode();
        if (!RgMicaActive() && !RgHeaderBrush(dark))
            break;  // brush creation failed: default paint

        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rcClient;
        GetClientRect(hwnd, &rcClient);
        const int micaLineW = RgMicaStrokeWidth(GetDpiForWindow(hwnd));
        RgPaintHeaderStrip(hdc, rcClient, dark, micaLineW);

        const int   n     = Header_GetItemCount(hwnd);
        const HFONT hFont = reinterpret_cast<HFONT>(
                                SendMessage(hwnd, WM_GETFONT, 0, 0));
        const HFONT hOld  = hFont
            ? static_cast<HFONT>(SelectObject(hdc, hFont)) : nullptr;
        SetTextColor(hdc, dark ? kRgDkHdrText : kRgLtHdrText);
        SetBkMode(hdc, TRANSPARENT);

        const UINT dpi = GetDpiForWindow(hwnd);
        const int leftMargin  = MulDiv(8, (int)dpi, 96);
        const int rightMargin = MulDiv(4, (int)dpi, 96);
        LOGFONTW headerFont{};
        TEXTMETRICW metrics{};
        const bool hasHeaderFont = GetObjectW(GetCurrentObject(hdc, OBJ_FONT),
                sizeof(headerFont), &headerFont) == sizeof(headerFont) &&
            GetTextMetricsW(hdc, &metrics) && metrics.tmHeight > metrics.tmInternalLeading;
        const float headerEm = hasHeaderFont
            ? metrics.tmHeight - metrics.tmInternalLeading + kRgListHeaderTextBoostDip * dpi / 96.f
            : 0.f;
        LOGFONTW directWriteFont = headerFont;
        wcsncpy_s(directWriteFont.lfFaceName, L"Segoe UI Variable Text", _TRUNCATE);
        HFONT fallbackFont = nullptr;

        // Native Header_Paint draws a 1px divider per item; skipping
        // WM_PAINT entirely drops it, so redraw it ourselves with the same
        // rule as the header's bottom edge.

        for (int i = 0; i < n; i++) {
            RECT rcItem;
            if (!Header_GetItemRect(hwnd, i, &rcItem)) continue;
            wchar_t buf[256] = {};
            HDITEMW hdi = {};
            hdi.mask       = HDI_TEXT;
            hdi.pszText    = buf;
            hdi.cchTextMax = 256;
            Header_GetItem(hwnd, i, &hdi);
            RECT rcText = { rcItem.left + leftMargin, rcItem.top,
                            rcItem.right - rightMargin, rcItem.bottom };
            const UINT hdrDtFlags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS;
            const bool drawnViaD2D = hasHeaderFont &&
                DrawWinUiStyledTextDWrite(hdc, &rcText, buf, -1, directWriteFont,
                    dark ? kRgDkHdrText : kRgLtHdrText, hdrDtFlags, false, headerEm);
            if (!drawnViaD2D) {
                if (hasHeaderFont && !fallbackFont) {
                    headerFont.lfHeight = -static_cast<LONG>(std::lround(headerEm));
                    fallbackFont = CreateFontIndirectW(&headerFont);
                }
                const HGDIOBJ previous = fallbackFont ? SelectObject(hdc, fallbackFont) : nullptr;
                const bool priorGlow = std::exchange(g_glowEntry, true);
                DrawTextW(hdc, buf, -1, &rcText, hdrDtFlags);
                g_glowEntry = priorGlow;
                if (previous)
                    SelectObject(hdc, previous);
            }
            // One line width further in on dark, where the edge column
            // reads as sitting past the item boundary.
            const int dividerRight = rcItem.right - (dark ? micaLineW : 0);
            const RECT divider = { dividerRight - micaLineW, rcClient.top,
                dividerRight, rcClient.bottom - micaLineW };
            if (divider.bottom > divider.top)
                RgWriteHeaderRule(hdc, divider, dark);
        }

        if (fallbackFont) DeleteObject(fallbackFont);
        if (hOld) SelectObject(hdc, hOld);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_NCDESTROY:
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgHdrSubclassProc);
        rg_hwndHdr.store(nullptr, std::memory_order_release);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Subclass: address bar Edit (regedit)
// ---------------------------------------------------------------------------
static LRESULT CALLBACK RgSearchSubclassProc(
    HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR /*dwRefData*/)
{
    auto redrawOverlayAfterDefault = [&]() -> LRESULT {
        const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
        RgDrawSearchOverlay(hwnd);
        return res;
    };

    switch (msg) {
    case WM_WINDOWPOSCHANGING: {
        auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
        const bool moving = !(pos->flags & SWP_NOMOVE);
        const bool sizing = !(pos->flags & SWP_NOSIZE);
        if (moving || sizing) {
            const HWND parent = GetParent(hwnd);
            if (parent) {
                RECT rp;
                GetClientRect(parent, &rp);
                if (rp.right > 0) {
                    int newX, newW, newH;
                    RgComputeSearchGeometry(hwnd, rp.right, &newX, &newW, &newH);
                    rg_searchVisibleH.store(newH, std::memory_order_relaxed);
                    // Extra invisible height below the visible pill -- see
                    // kRgSearchTextNudge -- so the actual (taller) window
                    // still reports newH as pos->cy's logical row height.
                    const int extra = 2 * MulDiv(kRgSearchTextNudge, (int)GetDpiForWindow(hwnd), 96);
                    // Center vertically: shift Y down by half the height
                    // difference between the row the parent intended and our
                    // reduced height. pos->cy holds the parent's intended height
                    // (before we override it).
                    if (sizing && moving) {
                        const int rowH = pos->cy;
                        if (rowH > newH)
                            pos->y += (rowH - newH) / 2;
                        pos->cx = newW;
                        pos->cy = newH + extra;
                    } else if (sizing) {
                        pos->cx = newW;
                        pos->cy = newH + extra;
                    }
                    if (moving) { pos->x = newX; }
                }
            }
        }
        break;
    }

    case WM_WINDOWPOSCHANGED:
        RgUpdateSearchRegion(hwnd);
        break;

    case WM_ERASEBKGND:
        // WM_PAINT fills the background off-screen with everything else.
        if (RgSearchBrush(RgSearchCurrentState()))
            return 1;
        break;

    case WM_PAINT: {
        // wp is a DC only for WM_PAINT sent by another app's print path.
        if (!wp && RgPaintSearchBuffered(hwnd))
            return 0;
        const LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
        RgDrawSearchOverlay(hwnd);
        return res;
    }

    case EM_SETSEL:
    case WM_SETTEXT:
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
        return redrawOverlayAfterDefault();

    case WM_MOUSEMOVE:
        // PointerOver: the fill changes (ControlFillColorSecondary).
        if (!rg_searchHot.exchange(true, std::memory_order_relaxed)) {
            TRACKMOUSEEVENT track = { sizeof(track), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&track);
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        if (wp & MK_LBUTTON)
            return redrawOverlayAfterDefault();
        break;

    case WM_MOUSELEAVE:
        rg_searchHot.store(false, std::memory_order_relaxed);
        InvalidateRect(hwnd, nullptr, TRUE);
        break;

    // The fill differs per state, so the whole background repaints.
    case WM_SETFOCUS:
        rg_searchFocused.store(true, std::memory_order_relaxed);
        InvalidateRect(hwnd, nullptr, TRUE);
        break;

    case WM_KILLFOCUS:
        rg_searchFocused.store(false, std::memory_order_relaxed);
        InvalidateRect(hwnd, nullptr, TRUE);
        break;

    case WM_NCDESTROY:
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgSearchSubclassProc);
        rg_hwndSearch.store(nullptr, std::memory_order_release);
        rg_searchHot.store(false, std::memory_order_relaxed);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Style helpers (regedit)
// ---------------------------------------------------------------------------
// The edge bits RgRemoveBorderStyles took off a window, for RgUninit:
// the extended-style bits it removed, plus kRgRemovedWsBorder for WS_BORDER.
static constexpr wchar_t kPropRgRemovedBorders[] = L"Win32UIModernizer.RgRemovedBorders";
static constexpr LONG_PTR kRgRemovedWsBorder = 0x40000000;

static void RgRemoveBorderStyles(HWND hwnd)
{
    // The modern border subclass attached at creation, while the control
    // still had its edge, would keep drawing that border without it.


    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    const LONG_PTR newExStyle =
        exStyle & ~(LONG_PTR)(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_DLGMODALFRAME);
    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const LONG_PTR newStyle = style & ~(LONG_PTR)WS_BORDER;
    if (newExStyle == exStyle && newStyle == style)
        return;

    const LONG_PTR removed = (exStyle & ~newExStyle) |
        ((style & WS_BORDER) ? kRgRemovedWsBorder : 0);
    const LONG_PTR alreadyRemoved = reinterpret_cast<LONG_PTR>(
        GetPropW(hwnd, kPropRgRemovedBorders));
    SetPropW(hwnd, kPropRgRemovedBorders,
             reinterpret_cast<HANDLE>(alreadyRemoved | removed));
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, newExStyle);
    SetWindowLongPtrW(hwnd, GWL_STYLE, newStyle);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RedrawWindow(hwnd, nullptr, nullptr,
        RDW_FRAME | RDW_INVALIDATE | RDW_NOERASE | RDW_NOCHILDREN);
}

static void RgRestoreBorderStyles(HWND hwnd)
{
    const LONG_PTR removed = reinterpret_cast<LONG_PTR>(
        RemovePropW(hwnd, kPropRgRemovedBorders));
    if (!removed)
        return;
    const LONG_PTR exBits = removed & ~kRgRemovedWsBorder;
    if (exBits) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                          GetWindowLongPtrW(hwnd, GWL_EXSTYLE) | exBits);
    }
    if (removed & kRgRemovedWsBorder) {
        SetWindowLongPtrW(hwnd, GWL_STYLE,
                          GetWindowLongPtrW(hwnd, GWL_STYLE) | WS_BORDER);
    }
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

static void RgApplyMainStyle(HWND hwnd)
{
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgMainSubclassProc, 0))
        return;
    SetPropW(hwnd, kOwnerProp, reinterpret_cast<HANDLE>(1));
    const bool dark = RgIsDarkMode();

    BOOL darkAttr = dark ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkAttr, sizeof(darkAttr));

    if (dark) {
        COLORREF borderClr = RGB(32, 32, 32);
        DwmSetWindowAttribute(hwnd, 34 /*DWMWA_BORDER_COLOR*/, &borderClr, sizeof(borderClr));
    }

    if (dark && g_cbdAllowDark) g_cbdAllowDark(hwnd, true);

    if (dark && rg_SetPreferredAppMode) {
        RgSetAppMode(2);
        SetTimer(hwnd, kRgFlushMenuTimerId, 1, nullptr);
    }

    if (dark) SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);

    RgApplyBackdrop(hwnd, RgMicaActive());

    // Force NC area redraw so the menu bar picks up the dark theme immediately
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);


}

// Defined later in the file, alongside their Explorer-context call sites.
static void TreeRuntimeSaveAndSetStyleBit(
    HWND hwnd, const wchar_t* prop, LONG bit, bool enabled);
static void TreeRuntimeRestoreStyleBit(HWND hwnd, const wchar_t* prop, LONG bit);

static void RgApplyTreeViewStyle(HWND hwnd)
{
    // Keeps its client edge (see RgPaintTreeEdge); the modern border drawn
    // for that edge would show instead.

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgTVSubclassProc, 0))
        return;
    SetPropW(hwnd, kCustomDrawProp, reinterpret_cast<HANDLE>(1));

    const bool dark = RgIsDarkMode();

    // DarkMode_Explorer makes scrollbars dark. Safe because CDRF_SKIPDEFAULT
    // overrides all item painting — the theme only affects scrollbars/NC area.
    if (dark) {
        const bool themeChanged = !IsKnownWindowThemeApplied(hwnd, L"DarkMode_Explorer", nullptr);
        SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
        if (themeChanged) {
            SendMessage(hwnd, WM_THEMECHANGED, 0, 0);
            // Force immediate NC repaint so the gripper/scrollbar picks up
            // the dark theme before the first visible frame
            RedrawWindow(hwnd, nullptr, nullptr,
                RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW);
        }
    }

    // Background color for empty areas below the last item
    COLORREF tvBk = RgMicaActive()
        ? RGB(0,0,0) : (dark ? kRgDkTVBk : kRgLtTVBk);
    TreeView_SetBkColor(hwnd, tvBk);
    TreeView_SetTextColor(hwnd, dark ? kRgDkTVText : kRgLtTVText);

    // Double-buffer eliminates horizontal scroll artifacts
    TreeView_SetExtendedStyle(hwnd, TVS_EX_DOUBLEBUFFER, TVS_EX_DOUBLEBUFFER);

    // TVS_FULLROWSELECT (matching the ListView's LVS_EX_FULLROWSELECT above)
    // has no effect at all while TVS_HASLINES is set -- comctl32's own
    // TREEVIEW_IsFullRowSelect requires both -- so without clearing it here
    // our background tint paints the full row (see RgMainSubclassProc's
    // NM_CUSTOMDRAW) but only the icon/label was actually clickable/
    // selectable. Clearing TVS_HASLINES draws no native connector lines here
    // regardless, since CDRF_SKIPDEFAULT already makes TREEVIEW_DrawItem
    // return before it would ever call TREEVIEW_DrawItemLines. Unlike the
    // other one-way TVS_EX_DOUBLEBUFFER-style paint tweaks in this file,
    // this one DOES change visible native behavior once our own subclass
    // (which is what actually overrides the rendering) is gone -- native
    // full-row-select highlighting and missing connector lines would show
    // up if RegeditSection is toggled off live without restarting
    // regedit.exe -- so it's saved/restored the same way Explorer-context
    // trees already do via TreeRuntimeSaveAndSetStyleBit, restored in
    // RgUninit alongside this function's other TreeView_Set* reversals.
    TreeRuntimeSaveAndSetStyleBit(hwnd, PROP_RG_TV_HASLINES_ORIG, TVS_HASLINES, false);
    TreeRuntimeSaveAndSetStyleBit(hwnd, PROP_RG_TV_FULLROWSELECT_ORIG, TVS_FULLROWSELECT, true);

    const UINT_PTR nativeIndent = static_cast<UINT_PTR>(TreeView_GetIndent(hwnd));
    SetPropW(hwnd, kRgOriginalTreeIndentProp, reinterpret_cast<HANDLE>(nativeIndent + 1));
    RgApplyTreeMetrics(hwnd);
}

static void RgApplyListViewStyle(HWND hwnd)
{
    const bool dark = RgIsDarkMode();
    RgRemoveBorderStyles(hwnd);

    const COLORREF bk = RgListBackground(dark);
    ListView_SetBkColor(hwnd, bk);
    // Under Mica the rows draw no opaque text background over the card.
    ListView_SetTextBkColor(hwnd, RgMicaActive() ? CLR_NONE : bk);
    ListView_SetTextColor(hwnd, dark ? RGB(255, 255, 255) : RGB(0, 0, 0));

    // Both modes need SetWindowTheme to get properly themed selection highlights
    // and scrollbars. Without it, light mode gets a simplified/classic look.
    const wchar_t* theme = dark ? L"DarkMode_Explorer" : L"Explorer";
    const bool themeChanged = !IsKnownWindowThemeApplied(hwnd, theme, nullptr);
    SetWindowTheme(hwnd, theme, nullptr);
    if (themeChanged)
        SendMessage(hwnd, WM_THEMECHANGED, 0, 0);

    ListView_SetExtendedListViewStyleEx(hwnd,
        LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER,
        LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgLVSubclassProc, 0) &&
        g_rgListRowsMessage)
        SendMessageW(hwnd, g_rgListRowsMessage, TRUE, 0);
    RgUpdateListViewRegion(hwnd);
}

static void RgRelayoutValuesList(HWND list)
{
    RECT client{};
    if (!list || !GetClientRect(list, &client))
        return;
    SendMessageTimeoutW(list, WM_SIZE, SIZE_RESTORED,
        MAKELPARAM(client.right, client.bottom), SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, nullptr);
    RedrawWindow(list, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

static void RgApplyHeaderStyle(HWND hwnd)
{
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgHdrSubclassProc, 0))
        RgRelayoutValuesList(GetParent(hwnd));
}

static void RgApplySearchStyle(HWND hwndMain, HWND hwnd)
{
    RgRemoveBorderStyles(hwnd);

    SetWindowTheme(hwnd, L"", L"");

    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);

    const UINT dpi = GetDpiForWindow(hwnd);

    if (!rg_searchTextFont) {
        // ControlContentThemeFontSize, the TextBox's 14 px.
        const int fontPx = MulDiv(14, (int)dpi, 96);
        rg_searchTextFont = CreateFontW(
            -fontPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
            L"Segoe UI Variable Text");
    }
    if (rg_searchTextFont)
        SendMessage(hwnd, WM_SETFONT, (WPARAM)rg_searchTextFont, TRUE);

    // EM_SETMARGINS MUST come after WM_SETFONT (which resets internal margins)
    // Left padding reserves room for the magnifying-glass icon drawn by
    // RgDrawSearchOverlay, so typed text starts after it instead of behind it.
    const int leftMargin = MulDiv(
        kRgSearchIconLeftPad + kRgSearchIconSize + kRgSearchIconGap, (int)dpi, 96);
    SendMessage(hwnd, EM_SETMARGINS, EC_LEFTMARGIN, MAKELPARAM(leftMargin, 0));

    WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgSearchSubclassProc, 0);
    RgRepositionSearch(hwndMain, hwnd);
    RgUpdateSearchRegion(hwnd);
}

// Forward declaration (needed by callback below)
static bool TryApplyToWindow_Regedit(HWND hwnd);

// Static callback for EnumChildWindows (lambdas don't convert to __stdcall WNDENUMPROC in Clang)
static BOOL CALLBACK RgEnumChildApplyProc(HWND child, LPARAM /*lParam*/)
{
    TryApplyToWindow_Regedit(child);
    return TRUE;
}

// Static callback for EnumWindows in Wh_ModAfterInit (late-attach)
static BOOL CALLBACK RgEnumWindowsAfterInitProc(HWND hwnd, LPARAM /*lParam*/)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;

    TryApplyToWindow_Regedit(hwnd);

    const HWND main = rg_hwndMain.load(std::memory_order_acquire);

    if (main && main == hwnd) {
        EnumChildWindows(hwnd, RgEnumChildApplyProc, 0);
        return FALSE;
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// TryApplyToWindow_Regedit — called for every new window in regedit.exe
// ---------------------------------------------------------------------------
static bool TryApplyToWindow_Regedit(HWND hwnd)
{
    if (!hwnd || !IsWindow(hwnd)) return false;
    if (rg_unloading.load(std::memory_order_acquire)) return false;

    wchar_t cls[64] = {};
    if (!GetClassNameW(hwnd, cls, 64)) return false;

    // Main window detection
    if (wcscmp(cls, L"RegEdit_RegEdit") == 0) {
        bool mine = false;
        { HWND expected = nullptr; mine = rg_hwndMain.compare_exchange_strong(expected, hwnd); }
        if (mine) {
            RgApplyMainStyle(hwnd);
            EnumChildWindows(hwnd, RgEnumChildApplyProc, 0);
            RECT rc;
            GetClientRect(hwnd, &rc);
            PostMessage(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(rc.right, rc.bottom));
        }
        return true;
    }

    // Children must be inside the main window
    const HWND main = rg_hwndMain.load(std::memory_order_acquire);
    if (!main || !IsChild(main, hwnd)) return false;

    // Toolbar, Rebar, StatusBar: apply dark theme + remove borders/separators.
    // The white line below the menu bar is typically the rebar's top border
    // or the toolbar band separator drawn in light colors.
    if (wcscmp(cls, L"ReBarWindow32") == 0 ||
        wcscmp(cls, L"ToolbarWindow32") == 0 ||
        wcscmp(cls, L"msctls_statusbar32") == 0)
    {
        if (wcscmp(cls, L"ReBarWindow32") == 0) {
            HWND expected = nullptr;
            rg_hwndRebar.compare_exchange_strong(expected, hwnd);
        } else if (wcscmp(cls, L"ToolbarWindow32") == 0) {
            HWND expected = nullptr;
            rg_hwndToolbar.compare_exchange_strong(expected, hwnd);
        } else {
            HWND expected = nullptr;
            rg_hwndStatusbar.compare_exchange_strong(expected, hwnd);
        }

        const bool dark = RgIsDarkMode();
        if (dark) {
            SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
            // CCS_NODIVIDER removes the 1px top divider line (the separator).
            // Also strip WS_BORDER and RBS_BANDBORDERS for rebars. Saved via
            // TreeRuntimeSaveAndSetStyleBit (same helper the TreeView bits
            // below use) so RgUninit can put the original bits back -- a
            // live RegeditSection toggle-off or full mod unload would
            // otherwise leave a border-less/dividerless native control
            // behind permanently.
            TreeRuntimeSaveAndSetStyleBit(hwnd, PROP_RG_REBAR_BORDER_ORIG, WS_BORDER, false);
            TreeRuntimeSaveAndSetStyleBit(hwnd, PROP_RG_REBAR_BANDBORDERS_ORIG, RBS_BANDBORDERS, false);
            TreeRuntimeSaveAndSetStyleBit(hwnd, PROP_RG_REBAR_NODIVIDER_ORIG, CCS_NODIVIDER, true);
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        return true;
    }

    // TreeView
    if (!rg_hwndTV.load(std::memory_order_relaxed) && wcscmp(cls, L"SysTreeView32") == 0) {
        bool mine = false;
        { HWND expected = nullptr; mine = rg_hwndTV.compare_exchange_strong(expected, hwnd); }
        if (mine) RgApplyTreeViewStyle(hwnd);
        return true;
    }

    // ListView
    if (!rg_hwndLV.load(std::memory_order_relaxed) && wcscmp(cls, L"SysListView32") == 0) {
        bool mine = false;
        { HWND expected = nullptr; mine = rg_hwndLV.compare_exchange_strong(expected, hwnd); }
        if (mine) RgApplyListViewStyle(hwnd);
        return true;
    }

    // Header (child of ListView)
    if (!rg_hwndHdr.load(std::memory_order_relaxed) && wcscmp(cls, L"SysHeader32") == 0) {
        const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
        if (lv && GetParent(hwnd) == lv) {
            bool mine = false;
            { HWND expected = nullptr; mine = rg_hwndHdr.compare_exchange_strong(expected, hwnd); }
            if (mine) RgApplyHeaderStyle(hwnd);
            return true;
        }
    }

    // Search bar (Edit not inside a ComboBox)
    if (!rg_hwndSearch.load(std::memory_order_relaxed) && wcscmp(cls, L"Edit") == 0) {
        const HWND parent = GetParent(hwnd);
        wchar_t parentCls[64] = {};
        if (parent) GetClassNameW(parent, parentCls, 64);
        const bool inCombo =
            _wcsicmp(parentCls, L"ComboBox")     == 0 ||
            _wcsicmp(parentCls, L"ComboBoxEx32") == 0;
        if (!inCombo) {
            bool mine = false;
            { HWND expected = nullptr; mine = rg_hwndSearch.compare_exchange_strong(expected, hwnd); }
            if (mine) RgApplySearchStyle(main, hwnd);
            return true;
        }
    }

    // Dialogs (Find, Permissions, Select Computer, Import/Export/Load Hive
    // file pickers, etc.) are owned by `main`, not true children of it, so
    // IsChild(main, hwnd) above already routed them to `return false` before
    // reaching here -- they never hit this function at all. Their dark
    // titlebar comes from ApplyPropertyDialogDarkMode's own, unconditional #32770
    // handling elsewhere in the file, not from RegeditSection.

    return false;
}

static HRESULT WINAPI RgSHDefExtractIconW_Hook(PCWSTR pszIconFile, int iIndex,
                                               UINT uFlags, HICON* phiconLarge,
                                               HICON* phiconSmall,
                                               UINT nIconSize)
{
    UINT id = 0;
    if (RgGlyphIconShouldReplace(pszIconFile, iIndex, &id)) {
        // nIconSize packs the large-icon size in the low word, small-icon
        // size in the high word -- each output is baked at its own
        // requested size, not a single shared one.
        const int cx = LOWORD(nIconSize);
        const int cy = HIWORD(nIconSize);
        const int largeSize = std::clamp(cx > 0 ? cx : 16, 8, 256);
        const int smallSize = std::clamp(cy > 0 ? cy : (cx > 0 ? cx : 16), 8, 256);
        const bool dark = RgIsDarkMode();
        // GetAccentFromPalette(dark ? ...) directly, not GetAccentIndicator()
        // -- see the matching comment in RgDrawSearchOverlay.
        const COLORREF accent = GetAccentFillDefault(dark);

        // Only build the outputs the caller actually asked for. If either
        // requested output fails to build, fall through to the real API for
        // both rather than handing back a half-substituted pair. Index 4 is
        // the folder/key iSelectedImage slot -- accent-colored, matching the
        // nav pane's own selected-item convention (see RgGlyphIconGetForLoad).
        const bool useAccent = (id == 4);
        HICON large = phiconLarge ? RgGlyphIconGetForLoad(id, largeSize, dark, accent, useAccent) : nullptr;
        HICON small = phiconSmall ? RgGlyphIconGetForLoad(id, smallSize, dark, accent, useAccent) : nullptr;
        if (!(phiconLarge && !large) && !(phiconSmall && !small)) {
            if (phiconLarge) *phiconLarge = large;
            if (phiconSmall) *phiconSmall = small;
            return S_OK;
        }
        if (large) DestroyIcon(large);
        if (small) DestroyIcon(small);
    }
    return rg_SHDefExtractIconW_orig(pszIconFile, iIndex, uFlags, phiconLarge,
                                     phiconSmall, nIconSize);
}

// ---------------------------------------------------------------------------
// Regedit: init GDI + uxtheme resources
// ---------------------------------------------------------------------------
static void RgInitResources()
{
    // Initial creation can run outside the Regedit UI thread, but there are no
    // old handles to race at that point. Later theme/settings replacements are
    // posted to RgMainSubclassProc and happen on the owning UI thread.
    if (!rg_lvBkBrush)
        RgRefreshColorResources();

    // Uxtheme dark mode APIs
    if (!rg_hUxtheme)
        rg_hUxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (rg_hUxtheme) {
        rg_SetPreferredAppMode = (RgSetPreferredAppMode_T)GetProcAddress(rg_hUxtheme, MAKEINTRESOURCEA(135));
        rg_FlushMenuThemes     = (RgFlushMenuThemes_T)GetProcAddress(rg_hUxtheme, MAKEINTRESOURCEA(136));
    }
}

static bool RgQueueRequiredHooks(bool* anyQueued = nullptr)
{
    bool queued = false;
    bool success = true;

    if (!rg_SetMenuInfo_orig) {
        if (WindhawkUtils::SetFunctionHook(
                SetMenuInfo, RgSetMenuInfo_Hook, &rg_SetMenuInfo_orig)) {
            queued = true;
        } else {
            Wh_Log(L"Failed to hook SetMenuInfo for RegeditSection");
            success = false;
        }
    }
    if (!rg_PatBlt_orig) {
        if (WindhawkUtils::SetFunctionHook(
                PatBlt, RgPatBlt_Hook, &rg_PatBlt_orig)) {
            queued = true;
        } else {
            Wh_Log(L"Failed to hook PatBlt for RegeditSection");
            success = false;
        }
    }
    if (!rg_ReleaseCapture_orig) {
        if (WindhawkUtils::SetFunctionHook(
                ReleaseCapture, RgReleaseCapture_Hook,
                &rg_ReleaseCapture_orig)) {
            queued = true;
        } else {
            Wh_Log(L"Failed to hook ReleaseCapture for RegeditSection");
            success = false;
        }
    }
    if (!rg_SHDefExtractIconW_orig) {
        // Not a static import -- shell32.dll's export table is resolved by
        // hand, same as rg_SetPreferredAppMode above. regedit.exe uses other
        // shell32 APIs (common file-picker dialogs) well before it builds its
        // TreeView icons, so shell32.dll is already loaded by this point.
        HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
        RgSHDefExtractIconW_t shDefExtractIconW = shell32
            ? reinterpret_cast<RgSHDefExtractIconW_t>(
                  GetProcAddress(shell32, "SHDefExtractIconW"))
            : nullptr;
        if (shDefExtractIconW &&
            WindhawkUtils::SetFunctionHook(shDefExtractIconW,
                                           RgSHDefExtractIconW_Hook,
                                           &rg_SHDefExtractIconW_orig)) {
            queued = true;
        } else {
            Wh_Log(L"Failed to hook SHDefExtractIconW for RegeditSection");
            success = false;
        }
    }

    if (anyQueued)
        *anyQueued = queued;
    return success;
}

// ---------------------------------------------------------------------------
// Regedit: uninit — cleanup all resources and subclasses
// ---------------------------------------------------------------------------
// Pure teardown -- does NOT touch rg_unloading. Wh_ModUninit sets that flag
// itself (first thing, before its blocking waits) since this same function
// is also reused by Wh_ModSettingsChanged for a live RegeditSection toggle-
// off, which must NOT permanently latch rg_unloading (a later toggle-on
// needs TryApplyToWindow_Regedit to work again without restarting regedit).
//
// fullUnload=true (Wh_ModUninit, mod/DLL about to unload): also frees the
// GDI/D2D/uxtheme resources.
// fullUnload=false (Wh_ModSettingsChanged, RegeditSection toggled off while
// regedit keeps running): leaves those resources allocated instead of
// deleting them -- rg_searchTextFont/the brushes are read from paint
// handlers on regedit's own UI thread, and Wh_ModSettingsChanged's thread
// isn't guaranteed to be that same thread, so deleting a GDI handle here
// could race an in-flight paint. They're a small, fixed set reused as-is
// if the setting is turned back on, and only ever actually freed once, at
// real mod unload, same as every other subsystem's teardown-vs-live-paint
// exposure in this file.
static void RgUninit(bool fullUnload)
{
    const HWND main   = rg_hwndMain.load(std::memory_order_acquire);
    const HWND tv     = rg_hwndTV.load(std::memory_order_acquire);
    const HWND lv     = rg_hwndLV.load(std::memory_order_acquire);
    const HWND hdr    = rg_hwndHdr.load(std::memory_order_acquire);
    const HWND search = rg_hwndSearch.load(std::memory_order_acquire);
    const HWND rebar     = rg_hwndRebar.load(std::memory_order_acquire);
    const HWND toolbar   = rg_hwndToolbar.load(std::memory_order_acquire);
    const HWND statusbar = rg_hwndStatusbar.load(std::memory_order_acquire);

    if (main && IsWindow(main)) {
        const UINT resetDividerMsg =
            g_rgResetDividerMessage.load(std::memory_order_acquire);
        DWORD_PTR resetIgnored = 0;
        if (!resetDividerMsg ||
            !SendMessageTimeoutW(main, resetDividerMsg, 0, 0,
                SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &resetIgnored)) {
            RgDividerResetTrackingThreadSafe();
        }
    } else {
        RgDividerResetTrackingThreadSafe();
    }

    if (search) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(search, RgSearchSubclassProc);
        if (IsWindow(search)) {
            SetWindowRgn(search, nullptr, TRUE);
            const LONG_PTR ex = GetWindowLongPtrW(search, GWL_EXSTYLE);
            SetWindowLongPtrW(search, GWL_EXSTYLE, ex & ~(LONG_PTR)WS_EX_LAYERED);
            RgRestoreBorderStyles(search);
        }
    }
    if (hdr)  WindhawkUtils::RemoveWindowSubclassFromAnyThread(hdr, RgHdrSubclassProc);
    // Rebar/Toolbar/StatusBar: put back whatever TryApplyToWindow_Regedit's
    // border/divider bits and theme replaced, same reversibility rationale
    // as the TreeView bits below.
    for (HWND chrome : { rebar, toolbar, statusbar }) {
        if (chrome && IsWindow(chrome)) {
            TreeRuntimeRestoreStyleBit(chrome, PROP_RG_REBAR_BORDER_ORIG, WS_BORDER);
            TreeRuntimeRestoreStyleBit(chrome, PROP_RG_REBAR_BANDBORDERS_ORIG, RBS_BANDBORDERS);
            TreeRuntimeRestoreStyleBit(chrome, PROP_RG_REBAR_NODIVIDER_ORIG, CCS_NODIVIDER);
            SetWindowTheme(chrome, nullptr, nullptr);
            SetWindowPos(chrome, nullptr, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
    }
    if (lv) {
        if (g_rgListRowsMessage && IsWindow(lv))
            SendMessageW(lv, g_rgListRowsMessage, FALSE, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(lv, RgLVSubclassProc);
        if (IsWindow(lv)) {
            SetWindowRgn(lv, nullptr, TRUE);
            SetWindowTheme(lv, nullptr, nullptr);
            DWORD_PTR lvIgnored = 0;
            SendMessageTimeoutW(lv, WM_THEMECHANGED, 0, 0,
                SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &lvIgnored);
            ListView_SetExtendedListViewStyleEx(lv,
                LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER, 0);
            ListView_SetBkColor(lv, CLR_DEFAULT);
            ListView_SetTextBkColor(lv, CLR_DEFAULT);
            ListView_SetTextColor(lv, CLR_DEFAULT);
            RgRestoreBorderStyles(lv);
            RgRelayoutValuesList(lv);
        }
    }
    if (tv) {
        RemovePropW(tv, kCustomDrawProp);
        // kRgHoverFadeTimerId lives on tv itself (WM_MOUSEMOVE-driven), unlike
        // the three timers below which live on main.
        KillTimer(tv, kRgHoverFadeTimerId);
        if (const UINT resetMsg =
                g_navHoverFadeResetMessage.load(std::memory_order_acquire)) {
            (void)SendMessageW(tv, resetMsg, 0, 0);
        } else {
            (void)SendMessageW(tv, WM_CANCELMODE, 0, 0);
        }
        rg_hoverFade = NavHoverFadeState{};
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(tv, RgTVSubclassProc);
        if (IsWindow(tv)) {
            if (const HANDLE indent = RemovePropW(tv, kRgOriginalTreeIndentProp))
                TreeView_SetIndent(tv, reinterpret_cast<UINT_PTR>(indent) - 1);
            TreeView_SetItemHeight(tv, -1);
            TreeView_SetBkColor(tv, (COLORREF)-1);    // CLR_DEFAULT
            TreeView_SetTextColor(tv, (COLORREF)-1);
            TreeView_SetExtendedStyle(tv, TVS_EX_DOUBLEBUFFER, 0);
            TreeRuntimeRestoreStyleBit(tv, PROP_RG_TV_HASLINES_ORIG, TVS_HASLINES);
            TreeRuntimeRestoreStyleBit(tv, PROP_RG_TV_FULLROWSELECT_ORIG, TVS_FULLROWSELECT);
            SetWindowTheme(tv, nullptr, nullptr);
        }
    }
    if (main) {
        KillTimer(main, kRgTVAnimTimerId);
        KillTimer(main, kRgPillAnimTimerId);
        KillTimer(main, kRgFlushMenuTimerId);
        rg_tvLastTick = 0;
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(main, RgMainSubclassProc);
        if (IsWindow(main)) {
            RemovePropW(main, kOwnerProp);
            RgApplyBackdrop(main, false);
            SetWindowTheme(main, nullptr, nullptr);
            if (g_cbdAllowDark) g_cbdAllowDark(main, false);
        }
    }

    // Restore search font before deleting it (prevents UAF in Edit control)
    if (search && IsWindow(search)) {
        DWORD_PTR searchIgnored = 0;
        SendMessageTimeoutW(search, WM_SETFONT,
            (WPARAM)GetStockObject(DEFAULT_GUI_FONT), FALSE,
            SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &searchIgnored);
        SendMessageTimeoutW(search, EM_SETMARGINS, EC_LEFTMARGIN, MAKELPARAM(0, 0),
            SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &searchIgnored);
        SetWindowTheme(search, nullptr, nullptr);
    }

    RgRestoreAppMode();








    rg_tvAnims.clear();
    RgResetPillAnimationState();

    if (fullUnload) {
        // Release GDI resources
        if (rg_searchBkBrush)  { DeleteObject(rg_searchBkBrush);  rg_searchBkBrush  = nullptr; }
        if (rg_searchHotBrush) { DeleteObject(rg_searchHotBrush); rg_searchHotBrush = nullptr; }
        if (rg_searchFocusBrush) { DeleteObject(rg_searchFocusBrush); rg_searchFocusBrush = nullptr; }
        if (rg_lvBkBrush)      { DeleteObject(rg_lvBkBrush);      rg_lvBkBrush      = nullptr; }
        if (rg_tvBkBrush)      { DeleteObject(rg_tvBkBrush);      rg_tvBkBrush      = nullptr; }
        if (rg_menuBkBrush)    { DeleteObject(rg_menuBkBrush);    rg_menuBkBrush    = nullptr; }
        if (rg_hdrLtBkBrush)   { DeleteObject(rg_hdrLtBkBrush);   rg_hdrLtBkBrush   = nullptr; }
        if (rg_searchTextFont) { DeleteObject(rg_searchTextFont);  rg_searchTextFont = nullptr; }
        RgDividerFreeBackup(); // PROTOTYPE: divider drag-line pixel backup

        // D2D resources
        RgReleaseTreePillBrushes();
        if (rg_tvCachedRT) { rg_tvCachedRT->Release(); rg_tvCachedRT = nullptr; }
        {
            std::lock_guard<std::mutex> gdipLock(rg_gdipMutex);
            RgClearGdipLocked();
        }

        // Free uxtheme handle — check mitigation policy before FreeLibrary
        // (same pattern as dark-mode-context-menus mod)
        if (rg_hUxtheme) {
            PROCESS_MITIGATION_SYSTEM_CALL_DISABLE_POLICY policy{};
            const bool blocked = GetProcessMitigationPolicy(GetCurrentProcess(),
                ProcessSystemCallDisablePolicy, &policy, sizeof(policy))
                && policy.DisallowWin32kSystemCalls != 0;
            if (!blocked) FreeLibrary(rg_hUxtheme);
            rg_hUxtheme = nullptr;
        }
    }

    rg_hwndMain.store(nullptr, std::memory_order_release);
    rg_hwndTV.store(nullptr, std::memory_order_release);
    rg_hwndLV.store(nullptr, std::memory_order_release);
    rg_hwndHdr.store(nullptr, std::memory_order_release);
    rg_hwndSearch.store(nullptr, std::memory_order_release);
    rg_hwndRebar.store(nullptr, std::memory_order_release);
    rg_hwndToolbar.store(nullptr, std::memory_order_release);
    rg_hwndStatusbar.store(nullptr, std::memory_order_release);
}

// ============================================================================
// END Registry Editor section

static void TreeRuntimeRestoreStyleBit(HWND hwnd, const wchar_t* prop, LONG bit)
{
    HANDLE saved = GetPropW(hwnd, prop);
    if (!saved)
        return;
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if (reinterpret_cast<INT_PTR>(saved) == 2)
        style |= bit;
    else
        style &= ~bit;
    SetWindowLongW(hwnd, GWL_STYLE, style);
    RemovePropW(hwnd, prop);
}

static void TreeRuntimeSaveAndSetStyleBit(
    HWND hwnd, const wchar_t* prop, LONG bit, bool enabled)
{
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if (!GetPropW(hwnd, prop))
        SetPropW(hwnd, prop, reinterpret_cast<HANDLE>(
            static_cast<INT_PTR>((style & bit) ? 2 : 1)));
    LONG next = enabled ? (style | bit) : (style & ~bit);
    if (next != style)
        SetWindowLongW(hwnd, GWL_STYLE, next);
}

static bool ShellIconContainsI(PCWSTR text, PCWSTR needle)
{
    if (!text || !needle || !*needle) return false;
    const size_t needleLen = wcslen(needle);
    for (PCWSTR p = text; *p; ++p)
        if (_wcsnicmp(p, needle, needleLen) == 0)
            return true;
    return false;
}

// ── Regedit TreeView icon replacement (RegeditSection.GlyphIcons) ────────
// Bakes the This Computer / Folder glyphs into standalone HICONs for
// RgSHDefExtractIconW_Hook. No filled-glyph swap: every entry shares the
// same Normal glyph shape and differs only by fill color (accent on the
// selected-item variant, matching the nav pane's own convention).
struct RgGlyphIconCacheEntry {
    UINT id;      // 109 (This Computer), or 3/4 (folder/key, imageres.dll index)
    int size;
    bool dark;
    COLORREF accent;
    bool useAccent;
    HICON icon;
};
static SRWLOCK g_rgGlyphIconCacheLock = SRWLOCK_INIT;
static constexpr size_t kRgGlyphIconCacheMaxEntries = 32;
static std::vector<RgGlyphIconCacheEntry> g_rgGlyphIconCache;

// Caller holds g_rgGlyphIconCacheLock exclusively.
static void RgGlyphIconClearCacheLocked()
{
    for (RgGlyphIconCacheEntry& cached : g_rgGlyphIconCache)
        if (cached.icon)
            DestroyIcon(cached.icon);
    g_rgGlyphIconCache.clear();
}

static void RgThisPcAccentIconClear(); // defined below, alongside its cache

static void RgGlyphIconClearCache()
{
    AcquireSRWLockExclusive(&g_rgGlyphIconCacheLock);
    RgGlyphIconClearCacheLocked();
    ReleaseSRWLockExclusive(&g_rgGlyphIconCacheLock);
    RgThisPcAccentIconClear();
}

// Bakes one standalone HICON via DrawGlyphDW (DirectWrite text render of a
// Segoe Fluent Icons codepoint) rather than SvgGeomEnsure/FillGeometry --
// lighter than the D2D geometry-fill pipeline and reuses the exact call
// every nav-pane icon's font fallback already goes through.
static HICON RgGlyphIconCreate(int size, wchar_t glyphCh, COLORREF color)
{
    if (size <= 0)
        return nullptr;

    HDC hScreen = GetDC(nullptr);
    if (!hScreen) return nullptr;
    HDC hDC = CreateCompatibleDC(hScreen);
    if (!hDC) { ReleaseDC(nullptr, hScreen); return nullptr; }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hBmp) {
        DeleteDC(hDC);
        ReleaseDC(nullptr, hScreen);
        return nullptr;
    }
    HBITMAP hPrev = static_cast<HBITMAP>(SelectObject(hDC, hBmp));
    ZeroMemory(bits, static_cast<SIZE_T>(size) * size * 4);

    // fontSize at 80% of the canvas -- bigger than PinContentIcon's 70%
    // (tuned for a small secondary badge, not a primary tree glyph) but
    // short of the nav pane's full-canvas convention, which needed no
    // margin because NavMetricsGetIconArtSize already centers the art
    // inside a separately-computed text gap. Here the icon and text share
    // a single fixed-size TreeView image-list cell with no such margin
    // logic, so a small reserved edge keeps the glyph from visually
    // crowding into the text/selection padding.
    RECT rc = { 0, 0, size, size };
    const int fontSize = (size * 8) / 10;
    wchar_t buf[2] = { glyphCh, 0 };
    if (!DrawGlyphDW(hDC, rc, color, buf, fontSize)) {
        SelectObject(hDC, hPrev);
        DeleteObject(hBmp);
        DeleteDC(hDC);
        ReleaseDC(nullptr, hScreen);
        return nullptr;
    }

    ConvertPremultipliedDibToStraightAlpha(bits, size, size);
    HBITMAP hMask = CreateAlphaZeroMaskBitmap(size, size, bits);
    SelectObject(hDC, hPrev);

    HICON icon = nullptr;
    if (hMask) {
        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmColor = hBmp;
        ii.hbmMask = hMask;
        icon = CreateIconIndirect(&ii);
        DeleteObject(hMask);
    }
    DeleteObject(hBmp);
    DeleteDC(hDC);
    ReleaseDC(nullptr, hScreen);
    return icon;
}

// `useAccent` is explicit rather than inferred from `id`: index 4 (folder/
// key's iSelectedImage slot) always passes true from
// RgSHDefExtractIconW_Hook; index 109 (This Computer) has no such slot, so
// RgMainSubclassProc's paint code calls this directly with useAccent=true
// for the selected root row instead.
static HICON RgGlyphIconGetForLoad(UINT id, int size, bool dark, COLORREF accent, bool useAccent)
{
    AcquireSRWLockExclusive(&g_rgGlyphIconCacheLock);
    for (RgGlyphIconCacheEntry& cached : g_rgGlyphIconCache) {
        if (cached.id == id && cached.size == size && cached.dark == dark &&
            cached.accent == accent && cached.useAccent == useAccent) {
            HICON result = CopyIcon(cached.icon);
            ReleaseSRWLockExclusive(&g_rgGlyphIconCacheLock);
            return result;
        }
    }
    if (g_rgGlyphIconCache.size() >= kRgGlyphIconCacheMaxEntries)
        RgGlyphIconClearCacheLocked();
    ReleaseSRWLockExclusive(&g_rgGlyphIconCacheLock);

    const wchar_t glyphCh = (id == 109) ? GLYPH_THISPC[0] : GLYPH_FOLDER[0];
    const COLORREF neutralColor = dark ? RGB(255, 255, 255) : RGB(25, 26, 26);
    const COLORREF color = useAccent ? accent : neutralColor;

    HICON icon = RgGlyphIconCreate(size, glyphCh, color);
    if (!icon)
        return nullptr;

    AcquireSRWLockExclusive(&g_rgGlyphIconCacheLock);
    for (RgGlyphIconCacheEntry& cached : g_rgGlyphIconCache) {
        if (cached.id == id && cached.size == size && cached.dark == dark &&
            cached.accent == accent && cached.useAccent == useAccent) {
            HICON result = CopyIcon(cached.icon);
            ReleaseSRWLockExclusive(&g_rgGlyphIconCacheLock);
            DestroyIcon(icon);
            return result;
        }
    }
    if (g_rgGlyphIconCache.size() >= kRgGlyphIconCacheMaxEntries)
        RgGlyphIconClearCacheLocked();
    g_rgGlyphIconCache.push_back({ id, size, dark, accent, useAccent, icon });
    HICON result = CopyIcon(icon);
    ReleaseSRWLockExclusive(&g_rgGlyphIconCacheLock);
    return result;
}

// Dedicated single-slot cache for the This Computer root-row accent icon,
// repainted on every redraw of that row (unlike every other glyph icon,
// baked once into the native image list at startup). Holds one real,
// uncopied HICON reused across paints instead of the general cache's
// lock+scan+CopyIcon+DestroyIcon cycle. Invalidated by RgGlyphIconClearCache
// so it shares that function's existing call sites.
static HICON g_rgThisPcAccentIcon = nullptr;
static int g_rgThisPcAccentSize = 0;
static bool g_rgThisPcAccentDark = false;
static COLORREF g_rgThisPcAccentColor = 0;
static std::mutex g_rgThisPcAccentMutex;

// Caller must hold g_rgThisPcAccentMutex -- see RgThisPcAccentIconDraw below.
static HICON RgThisPcAccentIconGet_Locked(int size, bool dark, COLORREF accent)
{
    if (g_rgThisPcAccentIcon && g_rgThisPcAccentSize == size &&
        g_rgThisPcAccentDark == dark && g_rgThisPcAccentColor == accent) {
        return g_rgThisPcAccentIcon;
    }
    HICON icon = RgGlyphIconCreate(size, GLYPH_THISPC[0], accent);
    if (!icon)
        return g_rgThisPcAccentIcon; // keep showing the stale icon over nothing
    if (g_rgThisPcAccentIcon)
        DestroyIcon(g_rgThisPcAccentIcon);
    g_rgThisPcAccentIcon = icon;
    g_rgThisPcAccentSize = size;
    g_rgThisPcAccentDark = dark;
    g_rgThisPcAccentColor = accent;
    return icon;
}

// Holds g_rgThisPcAccentMutex across the whole get-then-draw sequence, not
// just the cache lookup: RgThisPcAccentIconClear runs from
// RgGlyphIconClearCache/UpdateThemeColors on the message-window thread, and
// without this the handle it hands back could be DestroyIcon'd on that
// thread in the gap between returning here and the regedit UI thread's own
// DrawIconEx call below.
static bool RgThisPcAccentIconDraw(HDC hdc, int x, int y, int cx, int cy,
    bool dark, COLORREF accent)
{
    std::lock_guard<std::mutex> lock(g_rgThisPcAccentMutex);
    HICON icon = RgThisPcAccentIconGet_Locked(cx, dark, accent);
    if (!icon)
        return false;
    DrawIconEx(hdc, x, y, icon, cx, cy, 0, nullptr, DI_NORMAL);
    return true;
}

static void RgThisPcAccentIconClear()
{
    std::lock_guard<std::mutex> lock(g_rgThisPcAccentMutex);
    if (g_rgThisPcAccentIcon) {
        DestroyIcon(g_rgThisPcAccentIcon);
        g_rgThisPcAccentIcon = nullptr;
    }
    g_rgThisPcAccentSize = 0;
}

static bool RgGlyphIconShouldReplace(PCWSTR pszIconFile, int iIndex, UINT* outId)
{
    if (!g_settings.RegeditSection || !g_settings.RgGlyphIcons ||
        !IsCurrentProcessRegedit())
        return false;
    if (!pszIconFile || iIndex >= 0)
        return false;

    const int absIdx = -iIndex;
    if (absIdx != 109 && absIdx != 3 && absIdx != 4)
        return false;

    if (!ShellIconContainsI(pszIconFile, L"\\imageres.dll"))
        return false;

    *outId = static_cast<UINT>(absIdx);
    return true;
}

static Microsoft::WRL::ComPtr<IDWriteFactory> g_glyphDwFactory;
static Microsoft::WRL::ComPtr<IDWriteTextFormat> g_glyphDwFmt;
static int g_glyphDwFmtSize = 0;
static std::mutex g_glyphDwMutex;

static IDWriteFactory* EnsureGlyphDWFactoryLocked() {
    if (g_glyphDwFactory) return g_glyphDwFactory.Get();
    IDWriteFactory* raw = nullptr;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&raw))) || !raw)
        return nullptr;
    g_glyphDwFactory.Attach(raw);
    return g_glyphDwFactory.Get();
}

static Microsoft::WRL::ComPtr<IDWriteTextFormat> GlyphDWFormatEnsure(int size) {
    std::lock_guard<std::mutex> lock(g_glyphDwMutex);
    if (g_glyphDwFmt && g_glyphDwFmtSize == size) return g_glyphDwFmt;
    // No Segoe icon font installed at all (see GlyphDetectFont) -- fail
    // cleanly instead of rendering tofu with a hardcoded name we already
    // know doesn't exist on this system.
    if (!g_glyphFontName || !*g_glyphFontName)
        return {};
    IDWriteFactory* dw = EnsureGlyphDWFactoryLocked();
    if (!dw) return {};
    Microsoft::WRL::ComPtr<IDWriteTextFormat> format;
    if (FAILED(dw->CreateTextFormat(g_glyphFontName, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, float(size), L"", &format)) || !format)
        return {};
    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_glyphDwFmt = format;
    g_glyphDwFmtSize = size;
    return format;
}

static void GlyphDWriteCacheClear() {
    std::lock_guard<std::mutex> lock(g_glyphDwMutex);
    g_glyphDwFmt.Reset();
    g_glyphDwFactory.Reset();
    g_glyphDwFmtSize = 0;
}

static bool DrawGlyphDW(HDC hdc, const RECT& rc, COLORREF cr, const wchar_t* glyph, int size, float extraScale, float rotationDegrees) {
    if (!g_d2dFactory || !glyph || !*glyph) return false;
    auto fmt = GlyphDWFormatEnsure(size);
    if (!fmt) return false;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
    {
        ID2D1DCRenderTarget* raw = nullptr;
        RECT rcCopy = rc;
        if (FAILED(CreateBoundD2DRenderTarget(hdc, &rcCopy, g_d2dFactory, &raw)) || !raw) return false;
        rt.Attach(raw);
    }
    const float w = float(rc.right - rc.left);
    const float h = float(rc.bottom - rc.top);
    const D2D1_COLOR_F clr = {
        GetRValue(cr) / 255.f, GetGValue(cr) / 255.f, GetBValue(cr) / 255.f, 1.0f };
    rt->BeginDraw();
    D2D1::Matrix3x2F transform = D2D1::Matrix3x2F::Identity();
    bool hasTransform = false;
    if (extraScale != 1.0f) {
        if (glyph[0] == GLYPH_DOWNLOADS[0]) {
            // Downloads: squash only the Y axis, anchored at the bottom --
            // width stays put, so it reads as the arrow landing/compressing
            // against the tray instead of shrinking proportionally.
            // DOWNLOADS_SQUASH_AMPLIFY keeps that landing emphasis without
            // making the compression substantially heavier than the shared
            // spring animation.
            static const FLOAT DOWNLOADS_SQUASH_AMPLIFY = 1.4f;
            FLOAT downloadsScale = 1.0f + (extraScale - 1.0f) * DOWNLOADS_SQUASH_AMPLIFY;
            transform = transform * D2D1::Matrix3x2F::Scale(
                D2D1::SizeF(1.0f, downloadsScale), D2D1::Point2F(w / 2.0f, h));
        } else {
            transform = transform * D2D1::Matrix3x2F::Scale(
                D2D1::SizeF(extraScale, extraScale), D2D1::Point2F(w / 2.0f, h / 2.0f));
        }
        hasTransform = true;
    }
    if (rotationDegrees != 0.0f) {
        transform = transform * D2D1::Matrix3x2F::Rotation(
            rotationDegrees, D2D1::Point2F(w / 2.0f, h / 2.0f));
        hasTransform = true;
    }
    if (hasTransform) rt->SetTransform(transform);
    if (ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(), clr)) {
        rt->DrawTextW(glyph, (UINT32)wcslen(glyph), fmt.Get(),
            D2D1::RectF(0, 0, w, h), brush);
    } else {
        rt->EndDraw();
        return false;
    }
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    HRESULT hr = rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        rt.Reset();
        CachedTlsRTRecreate();
        return false;
    }
    return SUCCEEDED(hr);
}

static COLORREF RgScrollbarBackground(HWND owner, bool dark)
{
    if (owner == rg_hwndLV.load(std::memory_order_acquire))
        return RgListBackground(dark);
    return RgMicaActive() ? RGB(0, 0, 0) : (dark ? kRgDkTVBk : kRgLtTVBk);
}

static bool RgPaintScrollbarPart(HWND owner, HDC hdc, int iPartId,
                                 int iStateId, LPCRECT pRect)
{
    const bool darkScrollbar = RgIsDarkMode();
    const COLORREF bg = RgScrollbarBackground(owner, darkScrollbar);
    const auto paintPartBackdrop = [&](HDC dc) {
        RgPaintScrollbarHeaderBand(owner, dc, *pRect);
    };
    const UINT dpi = GetDpiForWindow(owner);
    const float scale = dpi ? static_cast<float>(dpi) / USER_DEFAULT_SCREEN_DPI : 1.f;
    // Opaque equivalents of WinUI's current scrollbar resources. WinUI
    // overlays translucent brushes; Win32 scrollbars consume layout, so
    // using their resolved solid colors avoids exposing the host surface.
    const COLORREF scrollbarForeground = darkScrollbar
        ? RGB(0x9D, 0x9D, 0x9D)  // SystemFillColorSolidNeutral
        : RGB(0x8A, 0x8A, 0x8A);
    const COLORREF scrollbarHover = darkScrollbar
        ? RGB(0x2E, 0x2E, 0x2E)  // solid AcrylicInApp approximation
        : RGB(0xF7, 0xF7, 0xF7);
    const COLORREF scrollbarActiveArrow = darkScrollbar
        ? RGB(0xCF, 0xCF, 0xCF)  // TextFillColorSecondary over hover
        : RGB(0x5E, 0x5E, 0x5E);
    const COLORREF scrollbarDisabled = darkScrollbar
        ? RGB(0x57, 0x57, 0x57)  // ControlStrongFillColorDisabled
        : RGB(0xAE, 0xAE, 0xAE);

    if (iPartId == SBP_GRIPPERVERT || iPartId == SBP_GRIPPERHORZ)
        return true;

    if (iPartId == SBP_SIZEBOX) {
        HBRUSH br = GetCachedSolidBrush(bg);
        if (!br) return false;
        return FillRect_orig(hdc, pRect, br) != 0;
    }

    {
        int w = pRect->right - pRect->left;
        int h = pRect->bottom - pRect->top;
        if (w <= 0 || h <= 0) return true;

        // Track: adaptive in dark mode, pure white in light mode. Whole-
        // bar hover (SCRBS_HOT, sent here too even though the cursor is
        // over an arrow/thumb elsewhere) draws a #2E2E2E pill in the same
        // column the thumb occupies, so the track highlights together
        // with the rest of the bar without a flat full-width rectangle.
        if (iPartId == SBP_UPPERTRACKVERT || iPartId == SBP_LOWERTRACKVERT
         || iPartId == SBP_UPPERTRACKHORZ || iPartId == SBP_LOWERTRACKHORZ) {
            bool isHot = (iStateId != SCRBS_NORMAL && iStateId != SCRBS_DISABLED);
            AtomicThemePaintBuffer paintBuffer(hdc, pRect, isHot);
            HDC paintDC = paintBuffer.GetDC();
            HBRUSH br = GetCachedSolidBrush(bg);
            if (!br) return false;
            FillRect_orig(paintDC, pRect, br);
            paintPartBackdrop(paintDC);

            if (isHot) {
                const bool isVert = iPartId == SBP_UPPERTRACKVERT ||
                    iPartId == SBP_LOWERTRACKVERT;
                RoundedHdcGdipDrawLock gdipLock;
                if (!gdipLock)
                    return false;
                Gdiplus::Graphics graphics(paintDC);
                if (!BeginPartGraphicsGdip(graphics, pRect) ||
                    !FillScrollbarHoverStrip(graphics, isVert,
                        (FLOAT)w, (FLOAT)h, scale, scrollbarHover))
                    return false;
            }
            paintBuffer.Commit();
            return true;
        }

        // Thumb: GDI+ rounded pill. The visible 2/6-DIP widths are what
        // WinUI's 8/12-DIP thumb produces after its transparent stroke.
        if (iPartId == SBP_THUMBBTNVERT || iPartId == SBP_THUMBBTNHORZ) {
            const bool isDisabled = iStateId == SCRBS_DISABLED;
            const bool isHot = iStateId != SCRBS_NORMAL && !isDisabled;
            AtomicThemePaintBuffer paintBuffer(hdc, pRect, isHot);
            HDC paintDC = paintBuffer.GetDC();
            HBRUSH br = GetCachedSolidBrush(bg);
            if (!br) return false;
            FillRect_orig(paintDC, pRect, br);
            paintPartBackdrop(paintDC);
            const bool isVert = iPartId == SBP_THUMBBTNVERT;
            const FLOAT thumbW = (isHot ? 6.f : 2.f) * scale;
            const COLORREF color = isDisabled ? scrollbarDisabled :
                (isHot
                    ? BlendOverColor(scrollbarHover,
                        darkScrollbar ? RGB(255, 255, 255) : RGB(0, 0, 0),
                        darkScrollbar ? 0x8B / 255.f : 0x72 / 255.f)
                    : scrollbarForeground);

            const FLOAT fw = (FLOAT)w;
            const FLOAT fh = (FLOAT)h;
            const FLOAT pad = 2.f * scale;
            const FLOAT edgeGap = 4.f * scale;
            const Gdiplus::RectF thumbRect = isVert
                ? Gdiplus::RectF(fw - thumbW - edgeGap, pad,
                    thumbW, fh - 2.f * pad)
                : Gdiplus::RectF(pad, fh - thumbW - edgeGap,
                    fw - 2.f * pad, thumbW);

            RoundedHdcGdipDrawLock gdipLock;
            if (!gdipLock)
                return false;
            Gdiplus::Graphics graphics(paintDC);
            if (!BeginPartGraphicsGdip(graphics, pRect))
                return false;
            const bool contentOK =
                (!isHot || FillScrollbarHoverStrip(graphics, isVert,
                    fw, fh, scale, scrollbarHover)) &&
                FillScrollbarRoundedRect(
                    graphics, thumbRect, thumbW * 0.5f, color);
            if (!contentOK)
                return false;
            paintBuffer.Commit();
            return true;
        }

        // Arrows: invisible in normal/disabled, chevron on hover/pressed.
        // States 17-20 are undocumented Windows 11 extras: the whole
        // scrollbar widens and reveals arrows together when the cursor
        // is anywhere over it, not just over a specific arrow button —
        // these are the "hot because the bar is hovered" variants of
        // ABS_*HOT, sent to arrows the cursor isn't directly over.
        if (iPartId == SBP_ARROWBTN) {
            // Direct hover brightens the glyph; the undocumented bar-hot
            // states reveal it with the normal foreground color.
            const bool isDirectHot =
                iStateId == ABS_UPHOT || iStateId == ABS_DOWNHOT ||
                iStateId == ABS_LEFTHOT || iStateId == ABS_RIGHTHOT;
            const bool isInactive =
                iStateId == ABS_UPNORMAL || iStateId == ABS_DOWNNORMAL ||
                iStateId == ABS_LEFTNORMAL || iStateId == ABS_RIGHTNORMAL ||
                iStateId == ABS_UPDISABLED || iStateId == ABS_DOWNDISABLED ||
                iStateId == ABS_LEFTDISABLED || iStateId == ABS_RIGHTDISABLED;
            AtomicThemePaintBuffer paintBuffer(hdc, pRect, !isInactive);
            HDC paintDC = paintBuffer.GetDC();
            HBRUSH bgBr = GetCachedSolidBrush(bg);
            if (!bgBr) return false;
            FillRect_orig(paintDC, pRect, bgBr);
            paintPartBackdrop(paintDC);

            // Normal/disabled: no chevron, only the solid host background.
            if (isInactive)
                return true;
            const FLOAT fw = (FLOAT)w;
            const FLOAT fh = (FLOAT)h;
            const FLOAT hotThumbW = 6.f * scale;
            const FLOAT edgeGap = 4.f * scale;
            const bool isVertDir =
                (iStateId >= ABS_UPNORMAL &&
                    iStateId <= ABS_DOWNDISABLED) ||
                iStateId == 17 || iStateId == 18;
            // +0.5px at the 125% DPI baseline (0.4px logical), scaled by
            // DPI -- measured in Photoshop against the thumb's actual
            // position; without this the chevron sits slightly left of
            // where it should be.
            const FLOAT cx = isVertDir
                ? fw - hotThumbW / 2.f - edgeGap + 0.4f * scale
                : fw / 2.f;
            const FLOAT cy = isVertDir
                ? fh / 2.f
                : fh - hotThumbW / 2.f - edgeGap;

            const bool isPressed =
                iStateId == ABS_UPPRESSED ||
                iStateId == ABS_DOWNPRESSED ||
                iStateId == ABS_LEFTPRESSED ||
                iStateId == ABS_RIGHTPRESSED;
            ScrollbarCapEdge capEdge;
            if ((iStateId >= ABS_UPNORMAL && iStateId <= ABS_UPDISABLED) || iStateId == 17) {
                capEdge = ScrollbarCapEdge::Top;
            } else if ((iStateId >= ABS_DOWNNORMAL && iStateId <= ABS_DOWNDISABLED) || iStateId == 18) {
                capEdge = ScrollbarCapEdge::Bottom;
            } else if ((iStateId >= ABS_LEFTNORMAL && iStateId <= ABS_LEFTDISABLED) || iStateId == 19) {
                capEdge = ScrollbarCapEdge::Left;
            } else {
                capEdge = ScrollbarCapEdge::Right;
            }

            // The cap remains at its hover color while pressed; only the
            // glyph changes, matching WinUI's arrow-button feedback.
            const COLORREF capColor = scrollbarHover;
            const COLORREF arrowClr = isPressed
                ? BlendOverColor(capColor,
                    darkScrollbar ? RGB(255, 255, 255) : RGB(0, 0, 0),
                    darkScrollbar ? 0xC5 / 255.f : 0x9E / 255.f)
                : (isDirectHot
                    ? scrollbarActiveArrow : scrollbarForeground);

            {
                RoundedHdcGdipDrawLock gdipLock;
                if (!gdipLock)
                    return false;
                Gdiplus::Graphics graphics(paintDC);
                if (!BeginPartGraphicsGdip(graphics, pRect) ||
                    !FillScrollbarHoverCap(graphics, isVertDir,
                        fw, fh, scale, capEdge, capColor))
                    return false;
            }

            const wchar_t* glyph = nullptr;
            switch (capEdge) {
            case ScrollbarCapEdge::Top: glyph = L"\uEDDB"; break;
            case ScrollbarCapEdge::Bottom: glyph = L"\uEDDC"; break;
            case ScrollbarCapEdge::Left: glyph = L"\uEDD9"; break;
            case ScrollbarCapEdge::Right: glyph = L"\uEDDA"; break;
            }
            RECT glyphRect = *pRect;
            OffsetRect(&glyphRect,
                (int)std::lround(cx - fw * 0.5f),
                (int)std::lround(cy - fh * 0.5f));
            const int glyphSize = std::max(
                1, (int)std::lround(8.f * scale));
            if (!DrawGlyphDW(paintDC, glyphRect, arrowClr, glyph,
                    glyphSize, isPressed ? 0.875f : 1.f, 0.f)) {
                RoundedHdcGdipDrawLock gdipLock;
                if (!gdipLock)
                    return false;
                Gdiplus::Graphics graphics(paintDC);
                if (!BeginPartGraphicsGdip(graphics, pRect) ||
                    !PaintScrollbarArrowFallbackGdip(graphics, capEdge,
                        cx, cy, scale, isPressed, arrowClr))
                    return false;
            }
            paintBuffer.Commit();
            return true;
        }
    }
    return false;
}

static bool IsSystemDarkMode()
{
    return g_systemDark.load(std::memory_order_acquire);
}

static void RgUpdateEnvironment()
{
    g_systemDark = ReadSystemDarkModeFromRegistry();
    g_roundedSelectionHighContrast = SysHighContrastEnabled();
    g_darkModeActive = RgIsDarkMode();
    AccentPaletteInvalidate();
}

static int g_rgPreviousAppMode = -1;
static int g_rgAppliedAppMode = -1;

static void RgSetAppMode(int mode)
{
    if (!rg_SetPreferredAppMode || mode == g_rgAppliedAppMode)
        return;
    const int previous = rg_SetPreferredAppMode(mode);
    if (g_rgPreviousAppMode < 0 || previous != g_rgAppliedAppMode)
        g_rgPreviousAppMode = previous;
    g_rgAppliedAppMode = mode;
}

static void RgRestoreAppMode()
{
    if (rg_SetPreferredAppMode && g_rgPreviousAppMode >= 0) {
        const int current = rg_SetPreferredAppMode(g_rgPreviousAppMode);
        if (current != g_rgAppliedAppMode)
            rg_SetPreferredAppMode(current);
        if (rg_FlushMenuThemes)
            rg_FlushMenuThemes();
    }
    g_rgPreviousAppMode = g_rgAppliedAppMode = -1;
}

static void RgRefreshWindowThemes(bool dark)
{
    HWND main = rg_hwndMain.load(std::memory_order_acquire);
    if (!main)
        return;
    const BOOL darkAttribute = dark;
    DwmSetWindowAttribute(main, DWMWA_USE_IMMERSIVE_DARK_MODE,
                          &darkAttribute, sizeof(darkAttribute));
    if (g_cbdAllowDark)
        g_cbdAllowDark(main, dark);
    RgSetAppMode(dark ? 2 : 0);
    if (rg_FlushMenuThemes)
        rg_FlushMenuThemes();
    const wchar_t* theme = dark ? L"DarkMode_Explorer" : nullptr;
    for (HWND hwnd : {main, rg_hwndTV.load(), rg_hwndRebar.load(),
                      rg_hwndToolbar.load(), rg_hwndStatusbar.load()}) {
        if (hwnd)
            SetWindowTheme(hwnd, theme, nullptr);
    }
    if (HWND lv = rg_hwndLV.load())
        SetWindowTheme(lv, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
}

static COLORREF RgValuesListForeground()
{
    // The list owns its palette. Mica's reveal RGB is not the visible surface.
    return RgIsDarkMode() ? kRgDkTVText : kRgLtTVText;
}

static std::mutex g_brushLock;
static std::unordered_map<COLORREF, HBRUSH> g_brushes;

static HBRUSH GetCachedSolidBrush(COLORREF color)
{
    std::lock_guard guard(g_brushLock);
    auto& brush = g_brushes[color];
    if (!brush)
        brush = CreateSolidBrush(color);
    return brush;
}

static bool ShellTextRasterUsable(HDC hdc, LONG width, LONG height)
{
    if (g_shellTextRasterUnloading.load(std::memory_order_acquire) ||
        width <= 0 || height <= 0 || width > 2048 || height > 512 ||
        static_cast<size_t>(width) * height * 4 > ShellTextRasterCache::kMaxEntryBytes ||
        (GetLayout(hdc) & LAYOUT_RTL))
        return false;
    XFORM world{};
    return GetGraphicsMode(hdc) != GM_ADVANCED ||
        (GetWorldTransform(hdc, &world) && world.eM11 == 1 && world.eM22 == 1 &&
         world.eM12 == 0 && world.eM21 == 0 && world.eDx == 0 && world.eDy == 0);
}

static void LoadSettings()
{
    const auto background = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"Background"));
    g_settings.RgMicaBackdrop = wcscmp(background.get(), L"mica") == 0;
    g_settings.RgGlyphIcons = Wh_GetIntSetting(L"GlyphIcons") != 0;
    g_settings.NeutralSelection = Wh_GetIntSetting(L"NeutralSelection") != 0;
    g_settings.AccentGradients = Wh_GetIntSetting(L"AccentGradients") != 0;
    const auto focus = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"FocusIndicator"));
    g_rgHideListFocus = wcscmp(focus.get(), L"hidden") == 0;
    RgUpdateEnvironment();
}

static bool RgIsRenameEdit(HWND hwnd)
{
    if (!IsClassName(hwnd, L"Edit"))
        return false;
    const HWND parent = GetParent(hwnd);
    const HWND tv = rg_hwndTV.load(std::memory_order_acquire);
    const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
    if (tv && parent == tv)
        return TreeView_GetEditControl(tv) == hwnd;
    if (lv && parent == lv)
        return ListView_GetEditControl(lv) == hwnd;
    return false;
}

// The rename edit's base over Mica, written opaque with its alpha repaired:
// GDI's own alpha-0 fill only shows by adding to the backdrop, which a
// floating-point composition (HDR, auto color management) drops along with
// the text. Dark mode answers the edit's WM_CTLCOLOREDIT with it too.
static COLORREF RgRenameFill()
{
    return RgIsDarkMode() ? kRgDkLVBk : GetSysColor(COLOR_WINDOW);
}

// A tree or list rename edit in dark mode over Mica: the opaque base its
// alpha repair keeps (RgRenameFill).
static HBRUSH RgRenameCtlColor(HDC dc, HWND edit)
{
    if (!dc || !RgMicaActive() || !RgIsDarkMode() || !RgIsRenameEdit(edit) ||
        rg_unloading.load(std::memory_order_acquire))
        return nullptr;
    const COLORREF fill = RgRenameFill();
    HBRUSH brush = GetCachedSolidBrush(fill);
    if (!brush)
        return nullptr;
    SetTextColor(dc, RGB(0xFF, 0xFF, 0xFF));
    SetBkColor(dc, fill);
    return brush;
}

static void RgRepairRename(HWND hwnd, HDC supplied = nullptr)
{
    if (!RgMicaActive() || !RgIsRenameEdit(hwnd))
        return;
    RECT client{};
    if (!GetClientRect(hwnd, &client) || IsRectEmpty(&client))
        return;
    HDC dc = supplied ? supplied : GetDC(hwnd);
    if (dc) {
        RgDrawRenameFrame(hwnd, dc);
        RepairOpaqueHdcAlpha(dc, client);
    }
    if (dc && !supplied)
        ReleaseDC(hwnd, dc);
}

static LRESULT CALLBACK RgRenameSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR)
{
    if (g_rgRenameInNativePrint && msg == WM_PRINTCLIENT)
        return DefSubclassProc(hwnd, msg, wp, lp);
    const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    if (msg != WM_NCDESTROY && rg_unloading.load(std::memory_order_acquire))
        return result;
    switch (msg) {
    case WM_NCDESTROY:
        RemovePropW(hwnd, kRenameProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgRenameSubclass);
        break;
    case WM_PRINTCLIENT:
        if (wp)
            RgRepairRename(hwnd, reinterpret_cast<HDC>(wp));
        break;
    case WM_PAINT: case WM_WINDOWPOSCHANGED: case WM_SETFOCUS:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
    case WM_KEYDOWN: case WM_CHAR: case WM_IME_COMPOSITION:
    case WM_CUT: case WM_PASTE: case WM_CLEAR: case WM_UNDO:
        RgRepairRename(hwnd);
        break;
    case WM_MOUSEMOVE:
        if ((wp & MK_LBUTTON) && GetCapture() == hwnd)
            RgRepairRename(hwnd);
        break;
    }
    return result;
}

static void RgObserveWindow(HWND hwnd)
{
    if (!hwnd || rg_unloading.load(std::memory_order_acquire))
        return;
    const HWND parent = GetParent(hwnd);
    if (parent && (parent == rg_hwndTV.load() || parent == rg_hwndLV.load()) &&
        IsClassName(hwnd, L"Edit")) {
        if (!GetPropW(hwnd, kRenameProp) &&
            WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, RgRenameSubclass, 0)) {
            SetPropW(hwnd, kRenameProp, reinterpret_cast<HANDLE>(1));
        }
        return;
    }
    TryApplyToWindow_Regedit(hwnd);
}

static decltype(&CreateWindowExW) CreateWindowExW_orig;

static HWND WINAPI CreateWindowExW_hook(DWORD ex, LPCWSTR cls, LPCWSTR title, DWORD style,
    int x, int y, int w, int h, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param)
{
    HWND hwnd = CreateWindowExW_orig(ex, cls, title, style, x, y, w, h, parent, menu, instance, param);
    RgObserveWindow(hwnd);
    return hwnd;
}

static int WINAPI DrawTextW_hook(HDC hdc, LPCWSTR text, int count, LPRECT rect, UINT flags)
{
    if (!text || !rect || !count || !RgValuesListTextPaint(hdc, flags))
        return DrawTextW_orig(hdc, text, count, rect, flags);
    std::wstring storage;
    RECT rowRect = *rect;
    flags = RgPrepareValuesListLabel(text, count, flags, rowRect, storage);
    const COLORREF previous = g_roundedSelectionHighContrast.load(std::memory_order_acquire)
        ? CLR_INVALID : SetTextColor(hdc, RgValuesListForeground());
    int result = 0;
    if (!RgListTextDWrite(hdc, text, count, &rowRect, flags, &result))
        result = DrawTextW_orig(hdc, text, count, &rowRect, flags);
    if (previous != CLR_INVALID)
        SetTextColor(hdc, previous);
    return result;
}

static BOOL WINAPI RgDrawFocusRect_hook(HDC dc, LPCRECT rect)
{
    if (dc && rect && !rg_unloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire)) {
        HWND hwnd = WindowFromDC(dc);
        if (!hwnd && GetObjectType(dc) == OBJ_MEMDC)
            hwnd = t_rgListPaintHwnd ? t_rgListPaintHwnd : t_rgListFocusUpdate;
        if (RgIsValuesList(hwnd) && GetPropW(hwnd, kCustomDrawProp)) {
            // Focus can also be toggled with XOR outside NM_CUSTOMDRAW.
            // Repaint instead, so both focus modes use the row's overlay.
            if (t_rgListPaintHwnd != hwnd)
                InvalidateRect(hwnd, rect, TRUE);
            return TRUE;
        }
    }
    return RgDrawFocusRect_orig(dc, rect);
}

static bool RgMicaTextDC(HDC dc)
{
    if (!dc || !RgMicaActive() ||
        rg_unloading.load(std::memory_order_acquire))
        return false;
    HWND hwnd = WindowFromDC(dc);
    if (!hwnd)
        hwnd = t_rgListPaintHwnd;
    return hwnd && (RgIsValuesList(hwnd) || hwnd == rg_hwndHdr.load() ||
                    hwnd == rg_hwndStatusbar.load());
}

static HRESULT RgCompositeThemeText(HTHEME theme, HDC target, int part, int state,
    LPCWSTR text, int count, DWORD flags, LPCRECT rect, const DTTOPTS* options)
{
    if (!DrawThemeTextEx_orig || !rect || IsRectEmpty(rect) || !text ||
        (flags & (DT_CALCRECT | DT_MODIFYSTRING | DT_NOCLIP)) ||
        (options && (options->dwSize != sizeof(DTTOPTS) ||
                     (options->dwFlags & ~DTT_TEXTCOLOR))) ||
        !RgMicaTextDC(target))
        return E_NOTIMPL;

    const HRESULT init = BufferedPaintInit();
    if (FAILED(init))
        return init;
    const BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    BP_PAINTPARAMS params{sizeof(params)};
    params.dwFlags = BPPF_ERASE;
    params.pBlendFunction = &blend;
    HDC dc = nullptr;
    HPAINTBUFFER buffer = BeginBufferedPaint(target, rect, BPBF_TOPDOWNDIB, &params, &dc);
    HRESULT result = E_FAIL;
    if (buffer && dc) {
        SelectObject(dc, GetCurrentObject(target, OBJ_FONT));
        SetBkMode(dc, TRANSPARENT);
        RECT local = *rect;
        DTTOPTS composite{sizeof(composite)};
        if (options)
            composite = *options;
        composite.dwFlags |= DTT_COMPOSITED;
        const bool priorGlow = std::exchange(g_glowEntry, true);
        result = DrawThemeTextEx_orig(theme, dc, part, state, text, count, flags,
                                      &local, &composite);
        g_glowEntry = priorGlow;
    }
    if (buffer)
        EndBufferedPaint(buffer, SUCCEEDED(result));
    BufferedPaintUnInit();
    return result;
}

static HRESULT WINAPI DrawThemeText_hook(HTHEME theme, HDC dc, int part, int state,
    LPCWSTR text, int count, DWORD flags, DWORD flags2, LPCRECT rect)
{
    std::wstring storage;
    RECT rowRect{};
    DTTOPTS listOptions{sizeof(listOptions)};
    const DTTOPTS* compositeOptions = nullptr;
    if (!flags2 && text && count && rect && RgValuesListTextPaint(dc, flags)) {
        rowRect = *rect;
        flags = RgPrepareValuesListLabel(text, count, flags, rowRect, storage);
        rect = &rowRect;
        if (!g_roundedSelectionHighContrast.load(std::memory_order_acquire)) {
            listOptions.dwFlags = DTT_TEXTCOLOR;
            listOptions.crText = RgValuesListForeground();
            compositeOptions = &listOptions;
        }
    }
    if (!flags2 && SUCCEEDED(RgCompositeThemeText(theme, dc, part, state,
                                                text, count, flags, rect, compositeOptions)))
        return S_OK;
    if (compositeOptions && DrawThemeTextEx_orig &&
        SUCCEEDED(DrawThemeTextEx_orig(theme, dc, part, state, text, count,
                                      flags, &rowRect, compositeOptions)))
        return S_OK;
    return DrawThemeText_orig(theme, dc, part, state, text, count, flags, flags2, rect);
}

static HRESULT WINAPI DrawThemeTextEx_hook(HTHEME theme, HDC dc, int part, int state,
    LPCWSTR text, int count, DWORD flags, LPRECT rect, const DTTOPTS* options)
{
    std::wstring storage;
    RECT rowRect{};
    DTTOPTS listOptions{sizeof(listOptions)};
    if (text && count && rect && (!options || (options->dwSize == sizeof(DTTOPTS) &&
        !(options->dwFlags & (DTT_CALLBACK | DTT_CALCRECT)))) && RgValuesListTextPaint(dc, flags)) {
        rowRect = *rect;
        flags = RgPrepareValuesListLabel(text, count, flags, rowRect, storage);
        rect = &rowRect;
        if (!g_roundedSelectionHighContrast.load(std::memory_order_acquire)) {
            if (options)
                listOptions = *options;
            listOptions.dwFlags |= DTT_TEXTCOLOR;
            listOptions.crText = RgValuesListForeground();
            options = &listOptions;
        }
    }
    if (SUCCEEDED(RgCompositeThemeText(theme, dc, part, state, text, count, flags, rect, options)))
        return S_OK;
    return DrawThemeTextEx_orig(theme, dc, part, state, text, count, flags, rect, options);
}

static bool RgIsScrollbarOwner(HWND hwnd)
{
    return hwnd && !rg_unloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        (hwnd == rg_hwndTV.load(std::memory_order_acquire) || RgIsValuesList(hwnd));
}

static HWND RgScrollbarOwnerFromDC(HDC dc)
{
    if (HWND hwnd = WindowFromDC(dc))
        return hwnd;
    return t_rgScrollbarOwner;
}

using RgGetThemeClassFn = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
static RgGetThemeClassFn rg_GetThemeClass;

static bool RgIsThemeClass(HTHEME theme, LPCWSTR className)
{
    wchar_t name[64]{};
    if (!theme || !rg_GetThemeClass ||
        FAILED(rg_GetThemeClass(theme, name, ARRAYSIZE(name))))
        return false;
    const wchar_t* leaf = wcsrchr(name, L':');
    return _wcsicmp(leaf ? leaf + 1 : name, className) == 0;
}

static bool RgIsScrollbarTheme(HTHEME theme)
{
    return RgIsThemeClass(theme, L"ScrollBar");
}

static Gdiplus::RectF RgListBackplate(const RECT& row, const RECT& output, float scale)
{
    return {
        static_cast<float>(row.left - output.left) + kRgItemBackplateInsetX * scale,
        static_cast<float>(row.top - output.top) + kRgItemBackplateInsetY * scale,
        static_cast<float>(row.right - row.left) - 2.f * kRgItemBackplateInsetX * scale,
        static_cast<float>(row.bottom - row.top) - 2.f * kRgItemBackplateInsetY * scale,
    };
}

static void RgPaintListItemOverlay(HWND hwnd, const NMCUSTOMDRAW& cd, bool listHasFocus)
{
    const int item = static_cast<int>(cd.dwItemSpec);
    const UINT state = ListView_GetItemState(hwnd, item, LVIS_SELECTED | LVIS_FOCUSED);
    const bool selected = (state & LVIS_SELECTED) != 0;
    const auto motion = rg_listPillMotions.find(item);
    const auto [expansion, opacity] = motion != rg_listPillMotions.end()
        ? RgSampleListPill(motion->second, TimerGetSeconds())
        : std::pair{1.f, selected ? 1.f : 0.f};
    const bool focused = (state & LVIS_FOCUSED) && !g_rgHideListFocus &&
        listHasFocus && !(SendMessageW(hwnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
    if (opacity <= 0.001f && !focused)
        return;
    RECT row{}, client{}, output{}, clip{};
    if (!ListView_GetItemRect(hwnd, item, &row, LVIR_BOUNDS) ||
        !GetClientRect(hwnd, &client) || !GetClipBox(cd.hdc, &clip) ||
        !IntersectRect(&output, &row, &client) || !IntersectRect(&output, &output, &clip))
        return;
    const float scale = GetDpiForWindow(hwnd) / 96.f;
    if (!focused) {
        const LONG x = row.left + static_cast<LONG>(std::floor(kRgItemBackplateInsetX * scale));
        const LONG right = row.left + static_cast<LONG>(std::ceil(
            (kRgItemBackplateInsetX + kRgItemPillWidthDip) * scale));
        const RECT gutter{x, row.top, right, row.bottom};
        if (!IntersectRect(&output, &output, &gutter))
            return;
    }
    const auto backplate = RgListBackplate(row, output, scale);
    if (backplate.Width <= 0 || backplate.Height <= 0)
        return;
    const bool dark = RgIsDarkMode();
    PaintAlphaSceneGdip(cd.hdc, &output, [&](Gdiplus::Graphics& graphics) {
        const float pillWidth = kRgItemPillWidthDip * scale;
        const float height = std::min(kRgItemPillHeightDip * scale, backplate.Height) * expansion;
        if (opacity > 0.001f && height > 0.5f) {
            const float y = backplate.Y + (backplate.Height - height) * 0.5f;
            const Gdiplus::RectF pill(backplate.X, y, pillWidth, height);
            Gdiplus::GraphicsPath path;
            if (RoundedHdcAddPath(path, pill, pillWidth * 0.5f, true, true, true, true)) {
                const COLORREF accent = GetAccentFillDefault(dark);
                const BYTE alpha = static_cast<BYTE>(std::lround(255.f * opacity));
                bool drawn = false;
                if (g_settings.AccentGradients) {
                    Gdiplus::LinearGradientBrush brush(pill, GdipColor(accent, alpha),
                        GdipColor(GetAccentFromPalette(12), alpha), Gdiplus::LinearGradientModeVertical);
                    drawn = brush.GetLastStatus() == Gdiplus::Ok &&
                        graphics.FillPath(&brush, &path) == Gdiplus::Ok;
                }
                if (!drawn) {
                    Gdiplus::SolidBrush brush(GdipColor(accent, alpha));
                    graphics.FillPath(&brush, &path);
                }
            }
        }
        if (focused) {
            const float stroke = 2.f * scale;
            const float half = stroke * 0.5f;
            const Gdiplus::RectF border(backplate.X + half, backplate.Y + half,
                backplate.Width - stroke, backplate.Height - stroke);
            Gdiplus::GraphicsPath path;
            if (RoundedHdcAddPath(path, border, WinUI::ControlCornerRadius * scale - half,
                                  true, true, true, true)) {
                Gdiplus::Pen pen(GdipColor(dark ? RGB(255, 255, 255) : RGB(0, 0, 0)), stroke);
                graphics.DrawPath(&pen, &path);
            }
        }
    });
}

static bool RgDrawListRow(HTHEME theme, HDC dc, int part, int state,
                          LPCRECT rect, LPCRECT clip)
{
    const bool selected = state == LISS_SELECTED || state == LISS_SELECTEDNOTFOCUS ||
        state == LISS_HOTSELECTED;
    const bool hot = state == LISS_HOT || state == LISS_HOTSELECTED;
    if (part != LVP_LISTITEM || (!selected && !hot) || !dc || !rect ||
        rg_unloading.load(std::memory_order_acquire) ||
        g_roundedSelectionHighContrast.load(std::memory_order_acquire))
        return false;

    const HWND lv = rg_hwndLV.load(std::memory_order_acquire);
    if (!lv || t_rgScrollbarOwner != lv || !GetPropW(lv, kCustomDrawProp) ||
        !RgIsThemeClass(theme, L"ListView"))
        return false;
    const HWND target = WindowFromDC(dc);
    if (target && target != lv)
        return false;

    RECT client{}, output{}, dcClip{};
    if (!GetClientRect(lv, &client) || !GetClipBox(dc, &dcClip))
        return false;
    if (!IntersectRect(&output, &client, rect) ||
        !IntersectRect(&output, &output, &dcClip) ||
        (clip && !IntersectRect(&output, &output, clip)))
        return true;

    const float scale = GetDpiForWindow(lv) / 96.f;
    const auto backplate = RgListBackplate(*rect, output, scale);
    if (backplate.Width <= 0 || backplate.Height <= 0)
        return false;

    const bool dark = RgIsDarkMode();
    const auto fill = NavigationItemFillColor(dark, g_settings.NeutralSelection,
                                              GetAccentFillDefault(dark), selected, hot, false);
    return PaintAlphaSceneGdip(dc, &output, [&](Gdiplus::Graphics& graphics) {
        Gdiplus::GraphicsPath path;
        if (RoundedHdcAddPath(path, backplate,
                             WinUI::ControlCornerRadius * scale, true, true, true, true)) {
            Gdiplus::SolidBrush brush(GdipColor(fill.rgb, fill.alpha));
            graphics.FillPath(&brush, &path);
        }
    });
}

static bool RgDrawScrollbar(HTHEME theme, HDC dc, int part, int state,
                            LPCRECT rect, LPCRECT clip)
{
    if (!dc || !rect || part < SBP_ARROWBTN || part > SBP_SIZEBOX)
        return false;
    const HWND owner = RgScrollbarOwnerFromDC(dc);
    if (!RgIsScrollbarOwner(owner) || !RgIsScrollbarTheme(theme))
        return false;

    const int saved = SaveDC(dc);
    if (!saved)
        return false;
    int region = IntersectClipRect(dc, rect->left, rect->top, rect->right, rect->bottom);
    if (clip && region != ERROR && region != NULLREGION)
        region = IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    const bool painted = region == NULLREGION || (region != ERROR &&
        RgPaintScrollbarPart(owner, dc, part, state, rect));
    RestoreDC(dc, saved);
    return painted;
}

static HRESULT WINAPI DrawThemeBackground_hook(HTHEME theme, HDC dc, int part, int state,
    LPCRECT rect, LPCRECT clip)
{
    if (RgDrawListRow(theme, dc, part, state, rect, clip) ||
        RgDrawScrollbar(theme, dc, part, state, rect, clip))
        return S_OK;
    return DrawThemeBackground_orig(theme, dc, part, state, rect, clip);
}

static decltype(&DrawThemeBackgroundEx) DrawThemeBackgroundEx_orig;
static HRESULT WINAPI DrawThemeBackgroundEx_hook(HTHEME theme, HDC dc, int part, int state,
    LPCRECT rect, const DTBGOPTS* options)
{
    if (!options || (options->dwSize == sizeof(DTBGOPTS) && !(options->dwFlags & ~DTBG_CLIPRECT))) {
        const RECT* clip = options && (options->dwFlags & DTBG_CLIPRECT) ? &options->rcClip : nullptr;
        if (RgDrawListRow(theme, dc, part, state, rect, clip) ||
            RgDrawScrollbar(theme, dc, part, state, rect, clip))
            return S_OK;
    }
    return DrawThemeBackgroundEx_orig(theme, dc, part, state, rect, options);
}

using RgOpenNcThemeDataFn = HTHEME(WINAPI*)(HWND, LPCWSTR);
static RgOpenNcThemeDataFn RgOpenNcThemeData_orig;

static HTHEME WINAPI RgOpenNcThemeData_hook(HWND hwnd, LPCWSTR classList)
{
    if (classList && _wcsicmp(classList, L"ScrollBar") == 0 &&
        RgIsScrollbarOwner(hwnd) && RgIsDarkMode()) {
        if (HTHEME theme = RgOpenNcThemeData_orig(nullptr, L"Explorer::ScrollBar"))
            return theme;
    }
    return RgOpenNcThemeData_orig(hwnd, classList);
}

// user32 sometimes fills the corner between the two bars without asking
// for SBP_SIZEBOX. Match only that exact non-client rectangle.
static bool RgIsScrollbarSizeBox(HWND owner, const RECT& rect)
{
    const LONG style = GetWindowLongW(owner, GWL_STYLE);
    if ((style & (WS_VSCROLL | WS_HSCROLL)) != (WS_VSCROLL | WS_HSCROLL))
        return false;
    const UINT dpi = GetDpiForWindow(owner);
    if (rect.right - rect.left != GetSystemMetricsForDpi(SM_CXVSCROLL, dpi) ||
        rect.bottom - rect.top != GetSystemMetricsForDpi(SM_CYHSCROLL, dpi))
        return false;
    SCROLLBARINFO vert{sizeof(vert)}, horz{sizeof(horz)};
    RECT win{};
    if (!GetWindowRect(owner, &win) ||
        !GetScrollBarInfo(owner, OBJID_VSCROLL, &vert) ||
        !GetScrollBarInfo(owner, OBJID_HSCROLL, &horz) ||
        ((vert.rgstate[0] | horz.rgstate[0]) &
         (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN)))
        return false;
    const RECT corner{vert.rcScrollBar.left - win.left, horz.rcScrollBar.top - win.top,
                      vert.rcScrollBar.right - win.left, horz.rcScrollBar.bottom - win.top};
    return EqualRect(&rect, &corner);
}

static int WINAPI RgFillRect_hook(HDC dc, LPCRECT rect, HBRUSH brush)
{
    // The value list's own erase in the Mica lift color: the card's pixels.
    if (rect && dc && brush && reinterpret_cast<ULONG_PTR>(brush) > COLOR_MENUBAR + 1 &&
        RgMicaActive() && !rg_unloading.load(std::memory_order_acquire)) {
        LOGBRUSH lb = {};
        if (GetObjectW(brush, sizeof(lb), &lb) == sizeof(lb) && lb.lbStyle == BS_SOLID &&
            (lb.lbColor == MicaPaneLiftColor(true) || lb.lbColor == MicaPaneLiftColor(false))) {
            WriteExplorerMicaPixels(dc, *rect,
                RgMicaPanePixel(lb.lbColor == MicaPaneLiftColor(true)));
            return TRUE;
        }
    }
    if (rect && t_rgScrollbarOwner) {
        const HWND owner = RgScrollbarOwnerFromDC(dc);
        if (RgIsScrollbarOwner(owner) && RgIsScrollbarSizeBox(owner, *rect)) {
            if (HBRUSH background = GetCachedSolidBrush(RgScrollbarBackground(owner, RgIsDarkMode())))
                brush = background;
        }
    }
    return FillRect_orig(dc, rect, brush);
}

template <auto Api, typename Result, typename... Args>
struct RgScrollbarApi {
    static inline Result (WINAPI* original)(HWND, Args...);
    static Result WINAPI Hook(HWND hwnd, Args... args)
    {
        RgScrollbarOwnerScope scope(RgIsScrollbarOwner(hwnd) ? hwnd : nullptr);
        return original(hwnd, args...);
    }
};

template <auto Api, typename Result, typename... Args>
static void RgHookScrollbarApi(Result (WINAPI*)(HWND, Args...))
{
    // APIs can share a signature but each needs its own trampoline.
    using Hook = RgScrollbarApi<Api, Result, Args...>;
    WindhawkUtils::SetFunctionHook(Api, Hook::Hook, &Hook::original);
}

static decltype(&GetThemeTransitionDuration) RgGetThemeTransitionDuration_orig;
static HRESULT WINAPI RgGetThemeTransitionDuration_hook(
    HTHEME theme, int part, int from, int to, int property, DWORD* duration)
{
    if (duration && property == TMT_TRANSITIONDURATIONS &&
        part >= SBP_ARROWBTN && part <= SBP_UPPERTRACKVERT &&
        RgIsScrollbarOwner(t_rgScrollbarOwner) && RgIsScrollbarTheme(theme)) {
        *duration = 200;
        return S_OK;
    }
    return RgGetThemeTransitionDuration_orig(theme, part, from, to, property, duration);
}

static void RgQueueScrollbarHooks()
{
    if (!rg_hUxtheme)
        return;
    rg_GetThemeClass = reinterpret_cast<RgGetThemeClassFn>(
        GetProcAddress(rg_hUxtheme, "GetThemeClass"));
    if (!rg_GetThemeClass)
        rg_GetThemeClass = reinterpret_cast<RgGetThemeClassFn>(
            GetProcAddress(rg_hUxtheme, MAKEINTRESOURCEA(74)));
    if (auto openNc = reinterpret_cast<RgOpenNcThemeDataFn>(
            GetProcAddress(rg_hUxtheme, MAKEINTRESOURCEA(49)))) {
        WindhawkUtils::SetFunctionHook(openNc, RgOpenNcThemeData_hook, &RgOpenNcThemeData_orig);
    }
    if (!rg_GetThemeClass)
        return;
    const bool bgHook = WindhawkUtils::SetFunctionHook(
        DrawThemeBackground, DrawThemeBackground_hook, &DrawThemeBackground_orig);
    const bool bgExHook = WindhawkUtils::SetFunctionHook(
        DrawThemeBackgroundEx, DrawThemeBackgroundEx_hook, &DrawThemeBackgroundEx_orig);
    g_rgListDrawEnabled = bgHook && bgExHook;
    WindhawkUtils::SetFunctionHook(GetThemeTransitionDuration, RgGetThemeTransitionDuration_hook,
                                   &RgGetThemeTransitionDuration_orig);
    WindhawkUtils::SetFunctionHook(FillRect, RgFillRect_hook, &FillRect_orig);
    RgHookScrollbarApi<SetScrollInfo>(SetScrollInfo);
    RgHookScrollbarApi<SetScrollPos>(SetScrollPos);
    RgHookScrollbarApi<SetScrollRange>(SetScrollRange);
    RgHookScrollbarApi<ShowScrollBar>(ShowScrollBar);
    RgHookScrollbarApi<EnableScrollBar>(EnableScrollBar);
}

BOOL Wh_ModInit()
{
    LoadSettings();
    EnsureD2DFactory();
    g_recipCyclesPerSecond = [] {
        LARGE_INTEGER frequency{};
        return QueryPerformanceFrequency(&frequency) && frequency.QuadPart
            ? 1.0 / static_cast<double>(frequency.QuadPart) : 0.0;
    }();
    g_rgRefreshColorsMessage = RegisterWindowMessageW(L"RegistryEditorModernizer.RefreshColors");
    g_rgResetDividerMessage = RegisterWindowMessageW(L"RegistryEditorModernizer.ResetDivider");
    g_rgListRowsMessage = RegisterWindowMessageW(L"RegistryEditorModernizer.ListRows");
    g_navHoverFadeResetMessage = RegisterWindowMessageW(L"RegistryEditorModernizer.HoverReset");
    RgInitResources();
    if (rg_hUxtheme) {
        g_cbdAllowDark = reinterpret_cast<decltype(g_cbdAllowDark)>(
            GetProcAddress(rg_hUxtheme, MAKEINTRESOURCEA(133)));
    }
    RgQueueRequiredHooks();
    WindhawkUtils::SetFunctionHook(DrawTextW, DrawTextW_hook, &DrawTextW_orig);
    WindhawkUtils::SetFunctionHook(DrawFocusRect, RgDrawFocusRect_hook, &RgDrawFocusRect_orig);
    if (WindhawkUtils::SetFunctionHook(DrawThemeTextEx, DrawThemeTextEx_hook, &DrawThemeTextEx_orig))
        WindhawkUtils::SetFunctionHook(DrawThemeText, DrawThemeText_hook, &DrawThemeText_orig);
    RgQueueScrollbarHooks();
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_hook, &CreateWindowExW_orig))
        Wh_Log(L"Couldn't hook CreateWindowExW");
    return TRUE;
}

void Wh_ModAfterInit()
{
    EnumWindows(RgEnumWindowsAfterInitProc, 0);
}

void Wh_ModSettingsChanged()
{
    LoadSettings();
    if (HWND main = rg_hwndMain.load(std::memory_order_acquire)) {
        if (UINT msg = g_rgRefreshColorsMessage.load(std::memory_order_acquire))
            PostMessageW(main, msg, 0, 0);
    }
}

static BOOL CALLBACK RgRemoveRenameChild(HWND hwnd, LPARAM)
{
    if (RemovePropW(hwnd, kRenameProp))
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, RgRenameSubclass);
    return TRUE;
}

void Wh_ModBeforeUninit()
{
    rg_unloading = true;
    g_shellTextRasterUnloading = true;
    for (HWND control : {rg_hwndTV.load(), rg_hwndLV.load()}) {
        if (!control)
            continue;
        EnumChildWindows(control, RgRemoveRenameChild, 0);
    }
}

void Wh_ModUninit()
{
    RgUninit(true);
    RgGlyphIconClearCache();
    GlyphDWriteCacheClear();
    WinUiTextDWriteCacheClear();
    ShellTextRasterConfigure();
    RoundedHdcGdipShutdown();
    if (!D2DThreadCachesClear())
        Wh_Log(L"Couldn't clear the Registry Editor render cache");
    for (const auto& [color, brush] : g_brushes)
        if (brush)
            DeleteObject(brush);
    if (g_d2dFactory) {
        g_d2dFactory->Release();
        g_d2dFactory = nullptr;
    }
}
