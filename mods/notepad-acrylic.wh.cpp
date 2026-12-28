// ==WindhawkMod==
// @id              notepad-acrylic
// @name            Notepad Acrylic
// @description     Gives Windows 11 Notepad a modern Acrylic, Mica, Mica Alt, or Blur backdrop behind the whole window, with adjustable editor transparency and crisp opaque text.
// @version         1.0.0
// @author          Mason Herrick
// @github          https://github.com/masonherrick
// @include         notepad.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -ld2d1 -lgdi32 -lcomctl32 -luxtheme -luuid -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Acrylic

Gives the built-in Windows 11 tabbed Notepad a modern translucent look:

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
  Notepad, or force Dark or Light.

## Known limitations

- Unfocused windows turn solid. This is standard Windows behavior: Acrylic,
  Mica, and similar backdrops are shown while the window is active, and the
  window becomes opaque when another window has focus.
- Tint opacity applies to the editor area. The title bar, tab strip, menu
  bar, and status bar use the system backdrop without that extra editor tint.
- Classic Windows 10-style Notepad is not supported. The mod targets the
  Windows 11 tabbed Notepad.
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

#include <windhawk_utils.h>

#include <windows.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>

#include <atomic>
#include <cmath>
#include <mutex>
#include <unordered_map>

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

struct Settings {
    BackdropType backdrop = BackdropType::Acrylic;
    int tintOpacity = 25;
    ThemeMode theme = ThemeMode::Auto;
};

Settings g_settings;
std::atomic<bool> g_unloading{false};
thread_local bool g_inOurDwmCall = false;
thread_local bool g_inEditorPaint = false;
thread_local HWND g_paintingEditorHwnd = nullptr;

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

std::mutex g_mutex;
std::unordered_map<HWND, bool> g_mainWindows;
std::unordered_map<HWND, bool> g_subclassedChildren;
std::atomic<bool> g_d2dHooked{false};

void LoadSettings() {
    auto backdropStr = WindhawkUtils::StringSetting::make(L"backdrop");
    if (wcscmp(backdropStr.get(), L"mica") == 0) {
        g_settings.backdrop = BackdropType::Mica;
    } else if (wcscmp(backdropStr.get(), L"micaAlt") == 0) {
        g_settings.backdrop = BackdropType::MicaAlt;
    } else if (wcscmp(backdropStr.get(), L"blur") == 0) {
        g_settings.backdrop = BackdropType::Blur;
    } else {
        g_settings.backdrop = BackdropType::Acrylic;
    }

    int opacity = Wh_GetIntSetting(L"tintOpacity");
    if (opacity < 0) {
        opacity = 0;
    }
    if (opacity > 100) {
        opacity = 100;
    }
    g_settings.tintOpacity = opacity;

    auto themeStr = WindhawkUtils::StringSetting::make(L"theme");
    if (wcscmp(themeStr.get(), L"dark") == 0) {
        g_settings.theme = ThemeMode::Dark;
    } else if (wcscmp(themeStr.get(), L"light") == 0) {
        g_settings.theme = ThemeMode::Light;
    } else {
        g_settings.theme = ThemeMode::Auto;
    }
}

bool IsSystemDarkMode() {
    DWORD val = 0;
    DWORD sz = sizeof(val);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val,
            &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

bool IsDarkForWindow(HWND hwnd) {
    if (g_settings.theme == ThemeMode::Dark) {
        return true;
    }
    if (g_settings.theme == ThemeMode::Light) {
        return false;
    }
    BOOL darkAttr = FALSE;
    if (hwnd && SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmUseImmersiveDarkMode,
                                                &darkAttr, sizeof(darkAttr)))) {
        return darkAttr != FALSE;
    }
    return IsSystemDarkMode();
}

bool IsWindowClass(HWND hwnd, const wchar_t* name) {
    wchar_t cls[128] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, name) == 0;
}

void ApplyBackdrop(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    bool dark = IsDarkForWindow(hwnd);
    BOOL darkVal = dark ? TRUE : FALSE;

    g_inOurDwmCall = true;

    if (DwmSetWindowAttribute_Original) {
        DwmSetWindowAttribute_Original(hwnd, kDwmUseImmersiveDarkMode, &darkVal,
                                       sizeof(darkVal));
    }

    MARGINS margins = {-1, -1, -1, -1};
    if (DwmExtendFrameIntoClientArea_Original) {
        DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
    }

    if (g_settings.backdrop == BackdropType::Blur) {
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
        if (g_settings.backdrop == BackdropType::Mica) {
            sbt = kDwmSbtMainWindow;
        } else if (g_settings.backdrop == BackdropType::MicaAlt) {
            sbt = kDwmSbtTabbedWindow;
        } else {
            sbt = kDwmSbtTransientWindow;
        }

        if (DwmSetWindowAttribute_Original) {
            DwmSetWindowAttribute_Original(hwnd, kDwmSystemBackdropType, &sbt,
                                           sizeof(sbt));
        }
    }

    g_inOurDwmCall = false;

    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

D2D1_COLOR_F GetEditorTintColor(HWND editorHwnd) {
    HWND root = GetAncestor(editorHwnd, GA_ROOT);
    bool dark = IsDarkForWindow(root);

    float a = g_settings.tintOpacity / 100.0f;
    if (a <= 0.001f) {
        return D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
    }
    if (dark) {
        return D2D1::ColorF(0.10f, 0.10f, 0.10f, a);
    } else {
        return D2D1::ColorF(0.97f, 0.97f, 0.97f, a);
    }
}

bool IsLikelyEditorBackgroundColor(const D2D1_COLOR_F& c, bool dark) {
    if (c.a < 0.99f) {
        return false;
    }
    if (dark) {
        bool nearGray = (fabsf(c.r - c.g) < 0.05f && fabsf(c.g - c.b) < 0.05f);
        return nearGray && c.r >= 0.08f && c.r <= 0.25f;
    } else {
        bool nearWhite = (fabsf(c.r - c.g) < 0.05f && fabsf(c.g - c.b) < 0.05f);
        return nearWhite && c.r >= 0.90f;
    }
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
            HWND root = GetAncestor(g_paintingEditorHwnd, GA_ROOT);
            bool dark = IsDarkForWindow(root);
            if (IsLikelyEditorBackgroundColor(col, dark)) {
                D2D1_COLOR_F tint = GetEditorTintColor(g_paintingEditorHwnd);
                ReplaceFill(self, *rect, tint, origClear);
                return;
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
    if (!g_unloading && g_inEditorPaint && color) {
        HWND root = GetAncestor(g_paintingEditorHwnd, GA_ROOT);
        bool dark = IsDarkForWindow(root);
        if (IsLikelyEditorBackgroundColor(*color, dark)) {
            D2D1_COLOR_F tint = GetEditorTintColor(g_paintingEditorHwnd);
            Clear_Hwnd_Original(self, &tint);
            return;
        }
    }
    Clear_Hwnd_Original(self, color);
}

void STDMETHODCALLTYPE Clear_DC_Hook(ID2D1RenderTarget* self,
                                     const D2D1_COLOR_F* color) {
    if (!g_unloading && g_inEditorPaint && color) {
        HWND root = GetAncestor(g_paintingEditorHwnd, GA_ROOT);
        bool dark = IsDarkForWindow(root);
        if (IsLikelyEditorBackgroundColor(*color, dark)) {
            D2D1_COLOR_F tint = GetEditorTintColor(g_paintingEditorHwnd);
            Clear_DC_Original(self, &tint);
            return;
        }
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
    if (!g_unloading && properties) {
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
    if (g_d2dHooked.exchange(true)) {
        return;
    }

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
    Wh_SetFunctionHook(factoryVtbl[kVtblFactoryCreateHwndRenderTarget],
                       (void*)CreateHwndRenderTarget_Hook,
                       (void**)&CreateHwndRenderTarget_Original);
    Wh_SetFunctionHook(factoryVtbl[kVtblFactoryCreateDCRenderTarget],
                       (void*)CreateDCRenderTarget_Hook,
                       (void**)&CreateDCRenderTarget_Original);

    if (dcFillPtr) {
        Wh_SetFunctionHook(dcFillPtr, (void*)FillRectangle_DC_Hook,
                           (void**)&FillRectangle_DC_Original);
    }
    if (dcClearPtr) {
        Wh_SetFunctionHook(dcClearPtr, (void*)Clear_DC_Hook,
                           (void**)&Clear_DC_Original);
    }
    if (dcAaPtr) {
        Wh_SetFunctionHook(dcAaPtr, (void*)SetTextAntialiasMode_DC_Hook,
                           (void**)&SetTextAntialiasMode_DC_Original);
    }
    if (dcCompatPtr) {
        Wh_SetFunctionHook(dcCompatPtr, (void*)CreateCompatible_Hook,
                           (void**)&CreateCompatible_Original);
    }

    if (hwndFillPtr && hwndFillPtr != dcFillPtr) {
        Wh_SetFunctionHook(hwndFillPtr, (void*)FillRectangle_Hwnd_Hook,
                           (void**)&FillRectangle_Hwnd_Original);
    }
    if (hwndClearPtr && hwndClearPtr != dcClearPtr) {
        Wh_SetFunctionHook(hwndClearPtr, (void*)Clear_Hwnd_Hook,
                           (void**)&Clear_Hwnd_Original);
    }
    if (hwndAaPtr && hwndAaPtr != dcAaPtr) {
        Wh_SetFunctionHook(hwndAaPtr, (void*)SetTextAntialiasMode_Hwnd_Hook,
                           (void**)&SetTextAntialiasMode_Hwnd_Original);
    }

    factory->Release();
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
        g_inEditorPaint = true;
        g_paintingEditorHwnd = hwnd;
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        g_inEditorPaint = prevIn;
        g_paintingEditorHwnd = prevHwnd;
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

    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_subclassedChildren.count(hwnd)) {
        return;
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ChildSubclassProc,
                                                      isRichEdit ? 1 : 0)) {
        g_subclassedChildren[hwnd] = true;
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

    if (msg == WM_DWMCOMPOSITIONCHANGED || msg == WM_THEMECHANGED ||
        msg == WM_SETTINGCHANGE) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        ApplyBackdrop(hwnd);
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
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_mainWindows.count(hwnd)) {
            if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                    hwnd, MainSubclassProc, 0)) {
                g_mainWindows[hwnd] = true;
            }
        }
    }
    EnumChildWindows(hwnd, EnumChildProc, 0);
    ApplyBackdrop(hwnd);
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    if (!g_unloading && !g_inOurDwmCall && IsWindowClass(hwnd, L"Notepad")) {
        if (dwAttribute == kDwmSystemBackdropType) {
            ApplyBackdrop(hwnd);
            return S_OK;
        }
        if (dwAttribute == kDwmUseImmersiveDarkMode) {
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
    if (!g_unloading && !g_inOurDwmCall && IsWindowClass(hWnd, L"Notepad")) {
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

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        g_SetWindowCompositionAttribute =
            (SetWindowCompositionAttribute_t)GetProcAddress(
                hUser32, "SetWindowCompositionAttribute");
    }

    Wh_SetFunctionHook((void*)DwmSetWindowAttribute,
                       (void*)DwmSetWindowAttribute_Hook,
                       (void**)&DwmSetWindowAttribute_Original);
    Wh_SetFunctionHook((void*)DwmExtendFrameIntoClientArea,
                       (void*)DwmExtendFrameIntoClientArea_Hook,
                       (void**)&DwmExtendFrameIntoClientArea_Original);
    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook,
                       (void**)&CreateWindowExW_Original);

    HookD2D();

    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(EnumExistingWindowsProc, 0);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    std::lock_guard<std::mutex> lock(g_mutex);
    for (auto& kv : g_mainWindows) {
        if (IsWindow(kv.first)) {
            ApplyBackdrop(kv.first);
        }
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    std::lock_guard<std::mutex> lock(g_mutex);
    for (auto& kv : g_subclassedChildren) {
        if (IsWindow(kv.first)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(kv.first,
                                                             ChildSubclassProc);
        }
    }
    g_subclassedChildren.clear();
    for (auto& kv : g_mainWindows) {
        if (IsWindow(kv.first)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(kv.first,
                                                             MainSubclassProc);
            if (g_SetWindowCompositionAttribute) {
                ACCENT_POLICY policy = {};
                policy.AccentState = ACCENT_DISABLED;
                WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                                    sizeof(policy)};
                g_SetWindowCompositionAttribute(kv.first, &data);
            }
            DWORD sbt = kDwmSbtTabbedWindow;
            DwmSetWindowAttribute(kv.first, kDwmSystemBackdropType, &sbt,
                                  sizeof(sbt));
            RedrawWindow(
                kv.first, nullptr, nullptr,
                RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
        }
    }
    g_mainWindows.clear();
}
