// ==WindhawkMod==
// @id              notepad-acrylic
// @name            Notepad Acrylic
// @description     Gives Windows 11 Notepad a modern Acrylic, Mica, Mica Alt, or Blur backdrop behind the whole window, with adjustable editor transparency and crisp opaque text.
// @version         1.0.0
// @author          Mason Herrick
// @github          https://github.com/masonherrick
// @include         notepad.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -ld2d1 -lgdi32 -lcomctl32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Acrylic

Gives the built-in Windows 11 tabbed Notepad a modern translucent look:

![Acrylic, 25% tint](https://raw.githubusercontent.com/masonherrick/windhawk-mods/assets/notepad-acrylic/final_acrylic_25.png)

- **Full-window backdrop**: Applies native Windows 11 Acrylic (or Mica, Mica
  Alt, or Blur) behind the entire Notepad window — title bar, tab strip, menu
  bar, text editor, and status bar.
- **Adjustable transparency**: Control the editor tint opacity (0–100) from
  pure see-through Acrylic (0) to a heavier dark/light tint for extra
  contrast. Changes apply live without restarting Notepad.
- **Opaque, readable text**: Only the window and editor backgrounds become
  translucent; text stays 100% solid and sharp, using grayscale antialiasing
  on the alpha surface.
- **Light and dark mode**: Automatically follows the Notepad/Windows theme, or
  can be forced to Dark or Light.

A more transparent editor (0% tint):

![Acrylic, 0% tint](https://raw.githubusercontent.com/masonherrick/windhawk-mods/assets/notepad-acrylic/final_acrylic_0.png)

## Requirements

- Windows 11 22H2 or newer with the tabbed Notepad app.
- **Transparency effects** enabled (Settings > Personalization > Colors).

## Settings

- **Backdrop type**: The translucent material behind the entire Notepad
  window. Acrylic is the recommended default. Mica and Mica Alt use the
  Windows 11 Mica materials. Blur Behind uses the older blur effect.
- **Editor tint opacity (0-100)**: Extra dark or light tint over the text
  editor. `0` is the purest see-through look, matching the title bar. `100`
  is a solid editor background. This tint applies to the editor area.
- **Theme**: Color theme for the backdrop and editor tint. Follow Windows /
  Notepad, or force Dark or Light. The editor background is detected in both
  palettes, so forcing a theme does not leave the editor opaque.

## Known limitations

- Unfocused windows turn solid. This is standard Windows behavior: Acrylic,
  Mica, and similar backdrops are shown while the window is active, and the
  window becomes opaque when another window has focus.
- Tint opacity applies to the editor area. The title bar, tab strip, menu
  bar, and status bar use the system backdrop without that extra editor tint.
- Classic Windows 10-style Notepad is not supported. The mod loads only in
  the packaged Windows 11 Notepad.
- If the mod is enabled while Notepad is already open, open a new tab or
  restart Notepad so the editor can recreate its render target with
  transparency.

## Translucent Windows

[Translucent Windows](https://windhawk.net/mods/translucent-windows) can apply
a similar backdrop to many apps, but it leaves the Windows 11 Notepad editor
opaque and excludes Notepad by default. This mod is the Notepad-specific
option that also makes the editor translucent. Don't target Notepad with both
mods at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- backdrop: acrylic
  $name: Backdrop type
  $description: Material behind the whole Notepad window.
  $options:
  - acrylic: Acrylic (recommended)
  - mica: Mica
  - micaAlt: Mica Alt
  - blur: Blur Behind
- tintOpacity: 25
  $name: Editor tint opacity (0-100)
  $description: Extra tint over the editor. 0 is see-through; 100 is solid.
- theme: auto
  $name: Theme
  $description: Color theme for the backdrop and editor tint.
  $options:
  - auto: Follow Windows / Notepad
  - dark: Dark
  - light: Light
*/
// ==/WindhawkModSettings==

#include <cstddef>

#include <windhawk_utils.h>

#include <windows.h>

#include <appmodel.h>
#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>

#include <atomic>
#include <cmath>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

constexpr DWORD kDwmUseImmersiveDarkMode = 20;
constexpr DWORD kDwmSystemBackdropType = 38;

constexpr DWORD kDwmSbtAuto = 0;
constexpr DWORD kDwmSbtMainWindow = 2;       // Mica
constexpr DWORD kDwmSbtTransientWindow = 3;  // Acrylic
constexpr DWORD kDwmSbtTabbedWindow = 4;     // Mica Alt

enum class BackdropType {
    Acrylic,
    Mica,
    MicaAlt,
    Blur,
};

enum class ThemeMode {
    Auto,
    Dark,
    Light,
};

std::atomic<BackdropType> g_backdrop{BackdropType::Acrylic};
std::atomic<int> g_tintOpacity{25};
std::atomic<ThemeMode> g_theme{ThemeMode::Auto};
std::atomic<bool> g_unloading{false};

thread_local bool g_inEditorPaint = false;
thread_local HWND g_paintingEditorHwnd = nullptr;
thread_local D2D1_COLOR_F g_paintTint = {};
thread_local bool g_havePaintedBackground = false;
thread_local D2D1_COLOR_F g_paintedBackground = {};

enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_BLURBEHIND = 3,
};

struct ACCENT_POLICY {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;
    int AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

constexpr DWORD kWcaAccentPolicy = 19;

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
SetWindowCompositionAttribute_t g_SetWindowCompositionAttribute = nullptr;

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;

using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original = nullptr;

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

constexpr int kVtblFactoryCreateHwndRenderTarget = 14;
constexpr int kVtblFactoryCreateDCRenderTarget = 16;
constexpr int kVtblTargetCreateCompatible = 12;
constexpr int kVtblTargetFillRectangle = 17;
constexpr int kVtblTargetSetTextAntialiasMode = 34;
constexpr int kVtblTargetClear = 47;

using CreateHwndRenderTarget_t =
    HRESULT(STDMETHODCALLTYPE*)(ID2D1Factory*,
                                const D2D1_RENDER_TARGET_PROPERTIES*,
                                const D2D1_HWND_RENDER_TARGET_PROPERTIES*,
                                ID2D1HwndRenderTarget**);
CreateHwndRenderTarget_t CreateHwndRenderTarget_Original = nullptr;

using CreateDCRenderTarget_t =
    HRESULT(STDMETHODCALLTYPE*)(ID2D1Factory*,
                                const D2D1_RENDER_TARGET_PROPERTIES*,
                                ID2D1DCRenderTarget**);
CreateDCRenderTarget_t CreateDCRenderTarget_Original = nullptr;

using CreateCompatible_t =
    HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                const D2D1_SIZE_F*,
                                const D2D1_SIZE_U*,
                                const D2D1_PIXEL_FORMAT*,
                                D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS,
                                ID2D1BitmapRenderTarget**);
CreateCompatible_t CreateCompatible_Original = nullptr;

using FillRectangle_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                                 const D2D1_RECT_F*,
                                                 ID2D1Brush*);
FillRectangle_t FillRectangle_Hwnd_Original = nullptr;
FillRectangle_t FillRectangle_DC_Original = nullptr;

using SetTextAntialiasMode_t =
    void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, D2D1_TEXT_ANTIALIAS_MODE);
SetTextAntialiasMode_t SetTextAntialiasMode_Hwnd_Original = nullptr;
SetTextAntialiasMode_t SetTextAntialiasMode_DC_Original = nullptr;

using Clear_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                         const D2D1_COLOR_F*);
Clear_t Clear_Hwnd_Original = nullptr;
Clear_t Clear_DC_Original = nullptr;

struct MainWindowState {
    DWORD backdropType = kDwmSbtAuto;
    BOOL immersiveDarkMode = FALSE;
    MARGINS margins = {};
    bool capturedBackdrop = false;
    bool capturedDarkMode = false;
    bool capturedMargins = false;
    bool subclassed = false;
};

std::mutex g_mutex;
std::unordered_map<HWND, MainWindowState> g_mainWindows;
std::unordered_set<HWND> g_subclassedChildren;

void LoadSettings() {
    auto backdropStr = WindhawkUtils::StringSetting::make(L"backdrop");
    if (wcscmp(backdropStr.get(), L"mica") == 0) {
        g_backdrop = BackdropType::Mica;
    } else if (wcscmp(backdropStr.get(), L"micaAlt") == 0) {
        g_backdrop = BackdropType::MicaAlt;
    } else if (wcscmp(backdropStr.get(), L"blur") == 0) {
        g_backdrop = BackdropType::Blur;
    } else {
        g_backdrop = BackdropType::Acrylic;
    }

    int opacity = Wh_GetIntSetting(L"tintOpacity");
    if (opacity < 0) {
        opacity = 0;
    }
    if (opacity > 100) {
        opacity = 100;
    }
    g_tintOpacity = opacity;

    auto themeStr = WindhawkUtils::StringSetting::make(L"theme");
    if (wcscmp(themeStr.get(), L"dark") == 0) {
        g_theme = ThemeMode::Dark;
    } else if (wcscmp(themeStr.get(), L"light") == 0) {
        g_theme = ThemeMode::Light;
    } else {
        g_theme = ThemeMode::Auto;
    }
}

bool IsSystemDarkMode() {
    DWORD val = 0;
    DWORD sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Pe"
                     L"rsonalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
                     &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

bool IsWindowClass(HWND hwnd, const wchar_t* name) {
    wchar_t cls[128] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, name) == 0;
}

MainWindowState& EnsureMainWindowStateLocked(HWND hwnd) {
    return g_mainWindows[hwnd];
}

void CaptureOriginalState(HWND hwnd) {
    DWORD backdropType = kDwmSbtAuto;
    BOOL darkMode = FALSE;
    bool haveBackdrop = SUCCEEDED(DwmGetWindowAttribute(
        hwnd, kDwmSystemBackdropType, &backdropType, sizeof(backdropType)));
    bool haveDarkMode = SUCCEEDED(DwmGetWindowAttribute(
        hwnd, kDwmUseImmersiveDarkMode, &darkMode, sizeof(darkMode)));

    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    if (!state.capturedBackdrop) {
        state.backdropType = haveBackdrop ? backdropType : kDwmSbtAuto;
        state.capturedBackdrop = true;
    }
    if (!state.capturedDarkMode) {
        state.immersiveDarkMode =
            haveDarkMode ? darkMode : (IsSystemDarkMode() ? TRUE : FALSE);
        state.capturedDarkMode = true;
    }
    if (!state.capturedMargins) {
        state.margins = {};
        state.capturedMargins = true;
    }
}

void StoreNotepadBackdrop(HWND hwnd, DWORD backdropType) {
    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    state.backdropType = backdropType;
    state.capturedBackdrop = true;
}

void StoreNotepadDarkMode(HWND hwnd, BOOL darkMode) {
    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    state.immersiveDarkMode = darkMode;
    state.capturedDarkMode = true;
}

void StoreNotepadMargins(HWND hwnd, const MARGINS& margins) {
    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    state.margins = margins;
    state.capturedMargins = true;
}

bool GetStoredNotepadDarkMode(HWND hwnd, BOOL* darkMode) {
    std::lock_guard<std::mutex> lock(g_mutex);
    auto it = g_mainWindows.find(hwnd);
    if (it == g_mainWindows.end() || !it->second.capturedDarkMode) {
        return false;
    }
    *darkMode = it->second.immersiveDarkMode;
    return true;
}

bool IsDarkForWindow(HWND hwnd) {
    ThemeMode theme = g_theme.load();
    if (theme == ThemeMode::Dark) {
        return true;
    }
    if (theme == ThemeMode::Light) {
        return false;
    }

    BOOL storedDark = FALSE;
    if (hwnd && GetStoredNotepadDarkMode(hwnd, &storedDark)) {
        return storedDark != FALSE;
    }

    BOOL darkAttr = FALSE;
    if (hwnd && SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmUseImmersiveDarkMode,
                                                &darkAttr, sizeof(darkAttr)))) {
        return darkAttr != FALSE;
    }
    return IsSystemDarkMode();
}

D2D1_COLOR_F MakeEditorTintColor(bool dark) {
    float a = g_tintOpacity.load() / 100.0f;
    if (a <= 0.001f) {
        return D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (dark) {
        return D2D1::ColorF(0.10f, 0.10f, 0.10f, a);
    }
    return D2D1::ColorF(0.97f, 0.97f, 0.97f, a);
}

void ApplyBackdrop(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    bool dark = IsDarkForWindow(hwnd);
    BOOL darkVal = dark ? TRUE : FALSE;

    if (DwmSetWindowAttribute_Original) {
        DwmSetWindowAttribute_Original(hwnd, kDwmUseImmersiveDarkMode, &darkVal,
                                       sizeof(darkVal));
    }

    MARGINS margins = {-1, -1, -1, -1};
    if (DwmExtendFrameIntoClientArea_Original) {
        DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
    }

    BackdropType backdrop = g_backdrop.load();
    if (backdrop == BackdropType::Blur) {
        DWORD sbt = kDwmSbtAuto;
        if (DwmSetWindowAttribute_Original) {
            DwmSetWindowAttribute_Original(hwnd, kDwmSystemBackdropType, &sbt,
                                           sizeof(sbt));
        }
        if (g_SetWindowCompositionAttribute) {
            ACCENT_POLICY policy = {};
            policy.AccentState = ACCENT_ENABLE_BLURBEHIND;
            policy.AccentFlags = 2;
            WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                                sizeof(policy)};
            g_SetWindowCompositionAttribute(hwnd, &data);
        }
    } else {
        if (g_SetWindowCompositionAttribute) {
            ACCENT_POLICY policy = {};
            policy.AccentState = ACCENT_DISABLED;
            WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                                sizeof(policy)};
            g_SetWindowCompositionAttribute(hwnd, &data);
        }

        DWORD sbt = kDwmSbtTransientWindow;
        if (backdrop == BackdropType::Mica) {
            sbt = kDwmSbtMainWindow;
        } else if (backdrop == BackdropType::MicaAlt) {
            sbt = kDwmSbtTabbedWindow;
        }

        if (DwmSetWindowAttribute_Original) {
            DwmSetWindowAttribute_Original(hwnd, kDwmSystemBackdropType, &sbt,
                                           sizeof(sbt));
        }
    }

    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

bool IsLikelyEditorBackgroundColor(const D2D1_COLOR_F& c) {
    if (c.a < 0.99f) {
        return false;
    }
    bool nearGray = (fabsf(c.r - c.g) < 0.05f && fabsf(c.g - c.b) < 0.05f);
    if (!nearGray) {
        return false;
    }
    bool darkBackground = c.r >= 0.08f && c.r <= 0.25f;
    bool lightBackground = c.r >= 0.90f;
    return darkBackground || lightBackground;
}

bool FillCoversMostOfTarget(ID2D1RenderTarget* target,
                            const D2D1_RECT_F& rect) {
    D2D1_SIZE_F size = target->GetSize();
    if (size.width <= 0.0f || size.height <= 0.0f) {
        return false;
    }
    float fillWidth = rect.right - rect.left;
    float fillHeight = rect.bottom - rect.top;
    return fillWidth >= size.width * 0.8f && fillHeight >= size.height * 0.8f;
}

void ReplaceFill(ID2D1RenderTarget* target,
                 const D2D1_RECT_F& rect,
                 const D2D1_COLOR_F& color,
                 Clear_t clearOrig) {
    target->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_ALIASED);
    if (clearOrig) {
        clearOrig(target, &color);
    } else {
        target->Clear(color);
    }
    target->PopAxisAlignedClip();
}

bool SameColor(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b) {
    return fabsf(a.r - b.r) < 0.002f && fabsf(a.g - b.g) < 0.002f &&
           fabsf(a.b - b.b) < 0.002f && fabsf(a.a - b.a) < 0.002f;
}

bool FillSpansTargetWidth(ID2D1RenderTarget* target,
                          const D2D1_RECT_F& rect) {
    D2D1_SIZE_F size = target->GetSize();
    if (size.width <= 0.0f) {
        return false;
    }
    return rect.right > rect.left && rect.bottom > rect.top &&
           rect.right - rect.left >= size.width * 0.95f;
}

void HandleFillRectangle(ID2D1RenderTarget* self,
                         const D2D1_RECT_F* rect,
                         ID2D1Brush* brush,
                         FillRectangle_t origFill,
                         Clear_t origClear) {
    if (!g_unloading && g_inEditorPaint && rect && brush) {
        ID2D1SolidColorBrush* solid = nullptr;
        if (SUCCEEDED(brush->QueryInterface(__uuidof(ID2D1SolidColorBrush),
                                            (void**)&solid))) {
            D2D1_COLOR_F col = solid->GetColor();
            solid->Release();
            if (IsLikelyEditorBackgroundColor(col)) {
                bool replace = false;
                if (FillCoversMostOfTarget(self, *rect)) {
                    g_paintedBackground = col;
                    g_havePaintedBackground = true;
                    replace = true;
                } else if (brush->GetOpacity() >= 0.99f) {
                    // Notepad repaints the current line and partial regions
                    // (including the area below the last line) with the same
                    // color as the editor background. Selection and find
                    // highlights use different colors and are left unchanged.
                    replace =
                        (g_havePaintedBackground &&
                         SameColor(col, g_paintedBackground)) ||
                        FillSpansTargetWidth(self, *rect);
                }
                if (replace) {
                    ReplaceFill(self, *rect, g_paintTint, origClear);
                    return;
                }
            }
        }
    }
    origFill(self, rect, brush);
}

void STDMETHODCALLTYPE FillRectangle_Hwnd_Hook(ID2D1RenderTarget* self,
                                               const D2D1_RECT_F* rect,
                                               ID2D1Brush* brush) {
    HandleFillRectangle(self, rect, brush, FillRectangle_Hwnd_Original,
                        Clear_Hwnd_Original);
}

void STDMETHODCALLTYPE FillRectangle_DC_Hook(ID2D1RenderTarget* self,
                                             const D2D1_RECT_F* rect,
                                             ID2D1Brush* brush) {
    HandleFillRectangle(self, rect, brush, FillRectangle_DC_Original,
                        Clear_DC_Original);
}

void STDMETHODCALLTYPE Clear_Hwnd_Hook(ID2D1RenderTarget* self,
                                       const D2D1_COLOR_F* color) {
    if (!g_unloading && g_inEditorPaint && color &&
        IsLikelyEditorBackgroundColor(*color)) {
        g_paintedBackground = *color;
        g_havePaintedBackground = true;
        Clear_Hwnd_Original(self, &g_paintTint);
        return;
    }
    Clear_Hwnd_Original(self, color);
}

void STDMETHODCALLTYPE Clear_DC_Hook(ID2D1RenderTarget* self,
                                     const D2D1_COLOR_F* color) {
    if (!g_unloading && g_inEditorPaint && color &&
        IsLikelyEditorBackgroundColor(*color)) {
        g_paintedBackground = *color;
        g_havePaintedBackground = true;
        Clear_DC_Original(self, &g_paintTint);
        return;
    }
    Clear_DC_Original(self, color);
}

void STDMETHODCALLTYPE
SetTextAntialiasMode_Hwnd_Hook(ID2D1RenderTarget* self,
                               D2D1_TEXT_ANTIALIAS_MODE mode) {
    if (!g_unloading && g_inEditorPaint &&
        (mode == D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE ||
         mode == D2D1_TEXT_ANTIALIAS_MODE_DEFAULT)) {
        mode = D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE;
    }
    SetTextAntialiasMode_Hwnd_Original(self, mode);
}

void STDMETHODCALLTYPE
SetTextAntialiasMode_DC_Hook(ID2D1RenderTarget* self,
                             D2D1_TEXT_ANTIALIAS_MODE mode) {
    if (!g_unloading && g_inEditorPaint &&
        (mode == D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE ||
         mode == D2D1_TEXT_ANTIALIAS_MODE_DEFAULT)) {
        mode = D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE;
    }
    SetTextAntialiasMode_DC_Original(self, mode);
}

HRESULT STDMETHODCALLTYPE CreateHwndRenderTarget_Hook(
    ID2D1Factory* self,
    const D2D1_RENDER_TARGET_PROPERTIES* properties,
    const D2D1_HWND_RENDER_TARGET_PROPERTIES* hwndProperties,
    ID2D1HwndRenderTarget** result) {
    if (!g_unloading && properties && hwndProperties &&
        IsWindowClass(hwndProperties->hwnd, L"RichEditD2DPT")) {
        D2D1_RENDER_TARGET_PROPERTIES alphaProps = *properties;
        alphaProps.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED};
        HRESULT hr = CreateHwndRenderTarget_Original(self, &alphaProps,
                                                     hwndProperties, result);
        if (SUCCEEDED(hr)) {
            (*result)->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            return hr;
        }
    }
    return CreateHwndRenderTarget_Original(self, properties, hwndProperties,
                                           result);
}

HRESULT STDMETHODCALLTYPE
CreateDCRenderTarget_Hook(ID2D1Factory* self,
                          const D2D1_RENDER_TARGET_PROPERTIES* properties,
                          ID2D1DCRenderTarget** result) {
    if (!g_unloading && g_inEditorPaint && properties) {
        D2D1_RENDER_TARGET_PROPERTIES alphaProps = *properties;
        alphaProps.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM,
                                  D2D1_ALPHA_MODE_PREMULTIPLIED};
        HRESULT hr = CreateDCRenderTarget_Original(self, &alphaProps, result);
        if (SUCCEEDED(hr)) {
            (*result)->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            return hr;
        }
    }
    return CreateDCRenderTarget_Original(self, properties, result);
}

HRESULT STDMETHODCALLTYPE
CreateCompatible_Hook(ID2D1RenderTarget* self,
                      const D2D1_SIZE_F* size,
                      const D2D1_SIZE_U* pixelSize,
                      const D2D1_PIXEL_FORMAT* format,
                      D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS options,
                      ID2D1BitmapRenderTarget** result) {
    if (!g_unloading && g_inEditorPaint && format) {
        D2D1_PIXEL_FORMAT alphaFmt = *format;
        alphaFmt.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
        HRESULT hr = CreateCompatible_Original(self, size, pixelSize, &alphaFmt,
                                               options, result);
        if (SUCCEEDED(hr)) {
            return hr;
        }
    }
    return CreateCompatible_Original(self, size, pixelSize, format, options,
                                     result);
}

void HookD2D() {
    ID2D1Factory* factory = nullptr;
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                                 __uuidof(ID2D1Factory), nullptr,
                                 (void**)&factory)) ||
        !factory) {
        return;
    }

    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED));

    void* dcFillPtr = nullptr;
    void* dcClearPtr = nullptr;
    void* dcAaPtr = nullptr;
    void* dcCompatPtr = nullptr;

    ID2D1DCRenderTarget* dcTarget = nullptr;
    if (SUCCEEDED(factory->CreateDCRenderTarget(&props, &dcTarget)) &&
        dcTarget) {
        void** vtbl = *(void***)dcTarget;
        dcFillPtr = vtbl[kVtblTargetFillRectangle];
        dcClearPtr = vtbl[kVtblTargetClear];
        dcAaPtr = vtbl[kVtblTargetSetTextAntialiasMode];
        dcCompatPtr = vtbl[kVtblTargetCreateCompatible];
        dcTarget->Release();
    }

    void* hwndFillPtr = nullptr;
    void* hwndClearPtr = nullptr;
    void* hwndAaPtr = nullptr;

    HWND dummyHwnd = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1,
                                     nullptr, nullptr, nullptr, nullptr);
    if (dummyHwnd) {
        ID2D1HwndRenderTarget* hwndTarget = nullptr;
        if (SUCCEEDED(factory->CreateHwndRenderTarget(
                props,
                D2D1::HwndRenderTargetProperties(dummyHwnd, D2D1::SizeU(1, 1)),
                &hwndTarget)) &&
            hwndTarget) {
            void** vtbl = *(void***)hwndTarget;
            hwndFillPtr = vtbl[kVtblTargetFillRectangle];
            hwndClearPtr = vtbl[kVtblTargetClear];
            hwndAaPtr = vtbl[kVtblTargetSetTextAntialiasMode];
            hwndTarget->Release();
        }
        DestroyWindow(dummyHwnd);
    }

    void** factoryVtbl = *(void***)factory;
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<CreateHwndRenderTarget_t>(
            factoryVtbl[kVtblFactoryCreateHwndRenderTarget]),
        CreateHwndRenderTarget_Hook, &CreateHwndRenderTarget_Original);
    WindhawkUtils::SetFunctionHook(
        reinterpret_cast<CreateDCRenderTarget_t>(
            factoryVtbl[kVtblFactoryCreateDCRenderTarget]),
        CreateDCRenderTarget_Hook, &CreateDCRenderTarget_Original);

    if (dcFillPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FillRectangle_t>(dcFillPtr), FillRectangle_DC_Hook,
            &FillRectangle_DC_Original);
    }
    if (dcClearPtr) {
        WindhawkUtils::SetFunctionHook(reinterpret_cast<Clear_t>(dcClearPtr),
                                       Clear_DC_Hook, &Clear_DC_Original);
    }
    if (dcAaPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<SetTextAntialiasMode_t>(dcAaPtr),
            SetTextAntialiasMode_DC_Hook, &SetTextAntialiasMode_DC_Original);
    }
    if (dcCompatPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<CreateCompatible_t>(dcCompatPtr),
            CreateCompatible_Hook, &CreateCompatible_Original);
    }

    if (hwndFillPtr && hwndFillPtr != dcFillPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FillRectangle_t>(hwndFillPtr),
            FillRectangle_Hwnd_Hook, &FillRectangle_Hwnd_Original);
    }
    if (hwndClearPtr && hwndClearPtr != dcClearPtr) {
        WindhawkUtils::SetFunctionHook(reinterpret_cast<Clear_t>(hwndClearPtr),
                                       Clear_Hwnd_Hook, &Clear_Hwnd_Original);
    }
    if (hwndAaPtr && hwndAaPtr != dcAaPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<SetTextAntialiasMode_t>(hwndAaPtr),
            SetTextAntialiasMode_Hwnd_Hook,
            &SetTextAntialiasMode_Hwnd_Original);
    }

    factory->Release();
}

void BeginEditorPaint(HWND hwnd) {
    g_inEditorPaint = true;
    g_paintingEditorHwnd = hwnd;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    g_paintTint = MakeEditorTintColor(IsDarkForWindow(root));
}

LRESULT CALLBACK ChildSubclassProc(HWND hwnd,
                                   UINT msg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   DWORD_PTR dwRefData) {
    if (g_unloading) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    if (msg == WM_ERASEBKGND) {
        HDC hdc = (HDC)wParam;
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return 1;
    }

    if (msg == WM_PAINT && dwRefData == 1) {
        bool prevIn = g_inEditorPaint;
        HWND prevHwnd = g_paintingEditorHwnd;
        D2D1_COLOR_F prevTint = g_paintTint;
        BeginEditorPaint(hwnd);
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        g_inEditorPaint = prevIn;
        g_paintingEditorHwnd = prevHwnd;
        g_paintTint = prevTint;
        return r;
    }

    if (msg == WM_NCDESTROY) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_subclassedChildren.erase(hwnd);
    }

    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void SubclassChildIfRelevant(HWND hwnd) {
    bool isRichEdit = IsWindowClass(hwnd, L"RichEditD2DPT");
    bool isTextBox = !isRichEdit && IsWindowClass(hwnd, L"NotepadTextBox");
    if (!isRichEdit && !isTextBox) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_subclassedChildren.insert(hwnd).second) {
            return;
        }
    }

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ChildSubclassProc,
                                                       isRichEdit ? 1 : 0)) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_subclassedChildren.erase(hwnd);
    }
}

LRESULT CALLBACK MainSubclassProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  DWORD_PTR dwRefData) {
    if (g_unloading) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    if (msg == WM_ERASEBKGND) {
        HDC hdc = (HDC)wParam;
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
        return 1;
    }

    if (msg == WM_SHOWWINDOW && wParam == TRUE) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        ApplyBackdrop(hwnd);
        return r;
    }

    if (msg == WM_DWMCOMPOSITIONCHANGED || msg == WM_THEMECHANGED) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        ApplyBackdrop(hwnd);
        return r;
    }

    if (msg == WM_SETTINGCHANGE) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        if (lParam && wcscmp(reinterpret_cast<LPCWSTR>(lParam),
                             L"ImmersiveColorSet") == 0) {
            ApplyBackdrop(hwnd);
        }
        return r;
    }

    if (msg == WM_NCDESTROY) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_mainWindows.erase(hwnd);
    }

    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

BOOL CALLBACK EnumChildProc(HWND hwnd, LPARAM lParam) {
    SubclassChildIfRelevant(hwnd);
    return TRUE;
}

void AttachToMainWindow(HWND hwnd) {
    bool shouldSubclass = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
        if (!state.subclassed) {
            state.subclassed = true;
            shouldSubclass = true;
        }
    }

    if (shouldSubclass && !WindhawkUtils::SetWindowSubclassFromAnyThread(
                              hwnd, MainSubclassProc, 0)) {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_mainWindows.find(hwnd);
        if (it != g_mainWindows.end()) {
            it->second.subclassed = false;
        }
    }

    CaptureOriginalState(hwnd);
    EnumChildWindows(hwnd, EnumChildProc, 0);
    ApplyBackdrop(hwnd);
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    if (!g_unloading && IsWindowClass(hwnd, L"Notepad")) {
        if (dwAttribute == kDwmSystemBackdropType) {
            if (pvAttribute && cbAttribute >= sizeof(DWORD)) {
                StoreNotepadBackdrop(hwnd,
                                     *static_cast<const DWORD*>(pvAttribute));
            }
            ApplyBackdrop(hwnd);
            return S_OK;
        }
        if (dwAttribute == kDwmUseImmersiveDarkMode) {
            if (pvAttribute && cbAttribute >= sizeof(BOOL)) {
                StoreNotepadDarkMode(hwnd,
                                     *static_cast<const BOOL*>(pvAttribute));
            }
            HRESULT hr = DwmSetWindowAttribute_Original(
                hwnd, dwAttribute, pvAttribute, cbAttribute);
            ApplyBackdrop(hwnd);
            return hr;
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                          cbAttribute);
}

HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hWnd,
                                                 const MARGINS* pMarInset) {
    if (!g_unloading && IsWindowClass(hWnd, L"Notepad")) {
        if (pMarInset) {
            StoreNotepadMargins(hWnd, *pMarInset);
        }
        MARGINS full = {-1, -1, -1, -1};
        return DwmExtendFrameIntoClientArea_Original(hWnd, &full);
    }
    return DwmExtendFrameIntoClientArea_Original(hWnd, pMarInset);
}

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!g_unloading && hwnd) {
        if (IsWindowClass(hwnd, L"Notepad")) {
            AttachToMainWindow(hwnd);
        } else {
            SubclassChildIfRelevant(hwnd);
        }
    }
    return hwnd;
}

BOOL CALLBACK EnumExistingWindowsProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && IsWindowClass(hwnd, L"Notepad")) {
        AttachToMainWindow(hwnd);
    }
    return TRUE;
}

void RestoreMainWindow(HWND hwnd, const MainWindowState& state) {
    if (!IsWindow(hwnd)) {
        return;
    }

    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, MainSubclassProc);

    if (g_SetWindowCompositionAttribute) {
        ACCENT_POLICY policy = {};
        policy.AccentState = ACCENT_DISABLED;
        WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                            sizeof(policy)};
        g_SetWindowCompositionAttribute(hwnd, &data);
    }

    BOOL darkMode = state.capturedDarkMode ? state.immersiveDarkMode : FALSE;
    DWORD backdropType =
        state.capturedBackdrop ? state.backdropType : kDwmSbtAuto;
    MARGINS margins = state.capturedMargins ? state.margins : MARGINS{};

    if (DwmSetWindowAttribute_Original) {
        DwmSetWindowAttribute_Original(hwnd, kDwmUseImmersiveDarkMode,
                                       &darkMode, sizeof(darkMode));
        DwmSetWindowAttribute_Original(hwnd, kDwmSystemBackdropType,
                                       &backdropType, sizeof(backdropType));
    } else {
        DwmSetWindowAttribute(hwnd, kDwmUseImmersiveDarkMode, &darkMode,
                              sizeof(darkMode));
        DwmSetWindowAttribute(hwnd, kDwmSystemBackdropType, &backdropType,
                              sizeof(backdropType));
    }

    if (DwmExtendFrameIntoClientArea_Original) {
        DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
    } else {
        DwmExtendFrameIntoClientArea(hwnd, &margins);
    }

    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

}  // namespace

BOOL Wh_ModInit() {
    UINT32 packageNameLength = 0;
    if (GetCurrentPackageFullName(&packageNameLength, nullptr) ==
        APPMODEL_ERROR_NO_PACKAGE) {
        Wh_Log(L"Not the packaged Windows 11 Notepad, skipping");
        return FALSE;
    }

    LoadSettings();

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        g_SetWindowCompositionAttribute =
            (SetWindowCompositionAttribute_t)GetProcAddress(
                hUser32, "SetWindowCompositionAttribute");
    }

    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea,
                                   DwmExtendFrameIntoClientArea_Hook,
                                   &DwmExtendFrameIntoClientArea_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    HookD2D();

    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(EnumExistingWindowsProc, 0);
}

void Wh_ModSettingsChanged() {
    LoadSettings();

    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        windows.reserve(g_mainWindows.size());
        for (const auto& kv : g_mainWindows) {
            windows.push_back(kv.first);
        }
    }

    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) {
            ApplyBackdrop(hwnd);
        }
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    std::vector<HWND> children;
    std::vector<std::pair<HWND, MainWindowState>> mains;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        children.assign(g_subclassedChildren.begin(),
                        g_subclassedChildren.end());
        mains.reserve(g_mainWindows.size());
        for (const auto& kv : g_mainWindows) {
            mains.push_back(kv);
        }
        g_subclassedChildren.clear();
        g_mainWindows.clear();
    }

    for (HWND hwnd : children) {
        if (IsWindow(hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd,
                                                             ChildSubclassProc);
        }
    }

    for (const auto& kv : mains) {
        RestoreMainWindow(kv.first, kv.second);
    }
}
