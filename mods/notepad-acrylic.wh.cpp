// ==WindhawkMod==
// @id              notepad-acrylic
// @name            Notepad Acrylic
// @description     Gives Windows 11 Notepad a modern Acrylic, Mica, Mica Alt, or Blur backdrop behind the whole window, with adjustable editor transparency and crisp opaque text, plus an optional caret outline and a faint current-line highlight.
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
- **Caret outline and width**: Draws the text caret with a thin contrasting
  outline and a configurable minimum width (3 px by default), so it stays
  visible on the translucent background. A thicker Windows text cursor
  (Settings > Accessibility > Text cursor) is kept.
- **Current line highlight**: Draws a faint band behind the line with the
  cursor (5% by default). The band is hidden while text is selected.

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
- **Current line highlight (0-100)**: Opacity of a faint band behind the line
  with the cursor. 0 turns it off.
- **Caret width (1-6)**: Width of the text caret in pixels. The default is 3.
- **Caret color**: Auto uses a high-contrast caret, white in dark mode and
  black in light mode. Accent uses the Windows accent color.
- **Caret outline**: Draws a thin contrasting outline around the cursor so it
  stays visible on any background. Enabled by default.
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
- The mod stays off while Windows high contrast mode is on.
- If Notepad was already open when the mod loaded, disabling the mod may
  need a Notepad restart for a full revert, because the frame margins
  weren't observed.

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
  $description: Color theme for the backdrop and editor tint. Should match Notepad's own theme; forcing the opposite theme leaves Notepad's text colors unchanged, which can make text hard to read.
  $options:
  - auto: Follow Windows / Notepad
  - dark: Dark
  - light: Light
- currentLineHighlight: 5
  $name: Current line highlight
  $description: Opacity of a faint band behind the line with the cursor. 0 turns it off.
- caretWidth: 3
  $name: Caret width
  $description: Minimum width of the text caret in pixels (1-6). If the Windows text cursor thickness (Settings > Accessibility > Text cursor) is larger, that thicker width is used.
- caretColor: auto
  $name: Caret color
  $description: Auto is white in dark mode and black in light mode. Accent uses the Windows accent color.
  $options:
  - auto: Auto (high contrast)
  - accent: Accent color
- caretOutline: true
  $name: Caret outline
  $description: Draw a thin contrasting outline around the cursor so it stays visible on any background
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <appmodel.h>
#include <commctrl.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <richedit.h>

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
std::atomic<int> g_currentLineHighlight{5};
std::atomic<int> g_caretWidth{3};
std::atomic<bool> g_caretAccent{false};
std::atomic<bool> g_caretOutline{true};
std::atomic<ThemeMode> g_theme{ThemeMode::Auto};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_highContrast{false};

bool QueryHighContrast() {
    HIGHCONTRASTW hc = {};
    hc.cbSize = sizeof(hc);
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0)) {
        return (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
    }
    return false;
}

void RefreshHighContrast() {
    g_highContrast = QueryHighContrast();
}

bool HighContrastActive() {
    return g_highContrast.load();
}

thread_local bool g_inEditorPaint = false;
thread_local HWND g_paintingEditorHwnd = nullptr;
thread_local D2D1_COLOR_F g_paintTint = {};
thread_local bool g_havePaintedBackground = false;
thread_local D2D1_COLOR_F g_paintedBackground = {};
thread_local bool g_paintDark = true;
thread_local bool g_haveCaret = false;
thread_local RECT g_caretRect = {};
thread_local float g_paintDpiScale = 1.0f;
thread_local bool g_paintHasSelection = false;
thread_local bool g_paintTextDrawn = false;
// Baselines (DIPs) of glyph runs drawn during the current editor paint.
constexpr int kMaxBaselines = 64;
thread_local float g_paintBaselines[kMaxBaselines];
thread_local int g_paintBaselineCount = 0;
// True when the current editor paint covers most of the editor.
thread_local bool g_paintMostlyFull = false;

void NoteBaseline(float y) {
    if (!g_inEditorPaint) {
        return;
    }
    for (int i = 0; i < g_paintBaselineCount; i++) {
        if (fabsf(g_paintBaselines[i] - y) < 0.5f) {
            return;
        }
    }
    if (g_paintBaselineCount < kMaxBaselines) {
        g_paintBaselines[g_paintBaselineCount++] = y;
    }
}

struct BandState {
    RECT line = {};
    bool valid = false;
};
std::unordered_map<HWND, BandState> g_lastBands;
// Font line height per editor window, in window pixels. Filled on first use
// and dropped on WM_SETFONT, DPI changes, and window destruction.
std::unordered_map<HWND, int> g_fontLineHeights;
// Last full-height caret seen per editor, used as the line height when the
// caret is short (for example on an empty line).
std::unordered_map<HWND, int> g_fullCaretHeights;
// Line spacing measured from the baselines of text drawn in the editor, in
// window pixels. It follows the zoom level, unlike the GDI font metrics.
std::unordered_map<HWND, int> g_measuredLineHeights;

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
constexpr int kVtblTargetDrawTextLayout = 28;
constexpr int kVtblTargetDrawGlyphRun = 29;
constexpr int kVtblTargetSetTextAntialiasMode = 34;
constexpr int kVtblTargetPushAxisAlignedClip = 45;
constexpr int kVtblTargetPopAxisAlignedClip = 46;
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
    // Set only when Notepad itself passed the value through a DWM call.
    bool observedBackdrop = false;
    bool observedDarkMode = false;
    bool observedMargins = false;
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

    int lineHighlight = Wh_GetIntSetting(L"currentLineHighlight");
    if (lineHighlight < 0) {
        lineHighlight = 0;
    }
    if (lineHighlight > 100) {
        lineHighlight = 100;
    }
    g_currentLineHighlight = lineHighlight;

    int caretWidth = Wh_GetIntSetting(L"caretWidth");
    if (caretWidth < 1) {
        caretWidth = 1;
    }
    if (caretWidth > 6) {
        caretWidth = 6;
    }
    g_caretWidth = caretWidth;

    auto caretColor = WindhawkUtils::StringSetting::make(L"caretColor");
    g_caretAccent = wcscmp(caretColor.get(), L"accent") == 0;
    g_caretOutline = Wh_GetIntSetting(L"caretOutline") != 0;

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
        // A successful read is the value Notepad (or DWM) currently has.
        if (haveBackdrop) {
            state.observedBackdrop = true;
        }
    }
    if (!state.capturedDarkMode) {
        state.immersiveDarkMode =
            haveDarkMode ? darkMode : (IsSystemDarkMode() ? TRUE : FALSE);
        state.capturedDarkMode = true;
        if (haveDarkMode) {
            state.observedDarkMode = true;
        }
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
    state.observedBackdrop = true;
}

void StoreNotepadDarkMode(HWND hwnd, BOOL darkMode) {
    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    state.immersiveDarkMode = darkMode;
    state.capturedDarkMode = true;
    state.observedDarkMode = true;
}

void StoreNotepadMargins(HWND hwnd, const MARGINS& margins) {
    std::lock_guard<std::mutex> lock(g_mutex);
    MainWindowState& state = EnsureMainWindowStateLocked(hwnd);
    state.margins = margins;
    state.capturedMargins = true;
    state.observedMargins = true;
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

D2D1_COLOR_F MakeCurrentLineColor(bool dark) {
    int pct = g_currentLineHighlight.load();
    if (pct <= 0) {
        return g_paintTint;
    }

    float h = pct / 100.0f;
    float band = dark ? 1.0f : 0.0f;
    const D2D1_COLOR_F& tint = g_paintTint;
    float outA = h + tint.a * (1.0f - h);
    if (outA <= 0.0001f) {
        return D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float keep = tint.a * (1.0f - h);
    return D2D1::ColorF((band * h + tint.r * keep) / outA,
                        (band * h + tint.g * keep) / outA,
                        (band * h + tint.b * keep) / outA, outA);
}

int CurrentCaretOutline(HWND hwnd);

bool GetCaretRectInEditor(HWND editor, RECT* out) {
    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetGUIThreadInfo(GetCurrentThreadId(), &info) || !info.hwndCaret) {
        return false;
    }
    if (info.hwndCaret != editor && !IsChild(editor, info.hwndCaret)) {
        return false;
    }
    RECT rc = info.rcCaret;
    // The band uses the original caret core, without the outline.
    int outline = CurrentCaretOutline(info.hwndCaret);
    if (outline > 0) {
        InflateRect(&rc, -outline, -outline);
    }
    if (rc.bottom <= rc.top) {
        return false;
    }
    if (info.hwndCaret != editor) {
        MapWindowPoints(info.hwndCaret, editor, reinterpret_cast<POINT*>(&rc),
                        2);
    }
    *out = rc;
    return true;
}


// Registered once in Wh_ModInit. A fixed WM_APP offset could land in the
// RegisterWindowMessage range and collide with another component's message.
UINT g_refreshCaretMsg = 0;
// Pointer-valued timer ID, so it can't collide with a timer Notepad sets on
// its own editor window.
char g_resizeRedrawTimerAnchor = 0;
const UINT_PTR kResizeRedrawTimer =
    reinterpret_cast<UINT_PTR>(&g_resizeRedrawTimerAnchor);

using CreateCaret_t = BOOL(WINAPI*)(HWND, HBITMAP, int, int);
CreateCaret_t CreateCaret_Original = nullptr;

struct CaretState {
    HBITMAP originalBitmap = nullptr;
    int originalWidth = 1;
    int originalHeight = 1;
    HBITMAP ourBitmap = nullptr;
    bool seen = false;
    int outline = 0;
};

std::unordered_map<HWND, CaretState> g_carets;

int CurrentCaretOutline(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    auto it = g_carets.find(hwnd);
    return it != g_carets.end() ? it->second.outline : 0;
}

bool IsEditorWindow(HWND hwnd) {
    return IsWindowClass(hwnd, L"RichEditD2DPT") ||
           IsWindowClass(hwnd, L"NotepadTextBox");
}

COLORREF GetAccentColorRef() {
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    }
    return RGB(0, 120, 212);
}

HBITMAP MakeSolidCaretBitmap(int width, int height, COLORREF color) {
    if (width < 1) {
        width = 1;
    }
    if (height < 1) {
        height = 1;
    }
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp || !bits) {
        if (bmp) {
            DeleteObject(bmp);
        }
        return nullptr;
    }
    DWORD pixel = (GetRValue(color) << 16) | (GetGValue(color) << 8) | GetBValue(color);
    DWORD* px = static_cast<DWORD*>(bits);
    for (int i = 0; i < width * height; i++) {
        px[i] = pixel;
    }
    return bmp;
}

int ScaledCaretWidth(HWND hwnd) {
    int width = g_caretWidth.load();
    UINT dpi = GetDpiForWindow(hwnd);
    if (dpi > 96) {
        width = MulDiv(width, dpi, 96);
    }
    if (width < 1) {
        width = 1;
    }
    return width;
}

using SetCaretPos_t = BOOL(WINAPI*)(int, int);
SetCaretPos_t SetCaretPos_Original = nullptr;

BOOL WINAPI CreateCaret_Hook(HWND hwnd, HBITMAP bitmap, int width, int height) {
    if (g_unloading || HighContrastActive() || !hwnd || !IsEditorWindow(hwnd)) {
        return CreateCaret_Original(hwnd, bitmap, width, height);
    }

    HBITMAP oldOurs = nullptr;
    HBITMAP useBitmap = bitmap;
    // caretWidth is a minimum: keep a thicker caret that Notepad asks for,
    // such as the Windows text cursor thickness (up to 20).
    int requestedWidth = width > 0 ? width : 1;
    int useWidth = ScaledCaretWidth(hwnd);
    if (requestedWidth > useWidth) {
        useWidth = requestedWidth;
    }
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        CaretState& state = g_carets[hwnd];
        oldOurs = state.ourBitmap;
        state.ourBitmap = nullptr;
        state.originalBitmap = bitmap;
        state.originalWidth = width > 0 ? width : 1;
        state.originalHeight = height > 0 ? height : 1;
        state.seen = true;
    }

    GUITHREADINFO previous = {};
    previous.cbSize = sizeof(previous);
    bool hadCaret = GetGUIThreadInfo(GetCurrentThreadId(), &previous) &&
                    previous.hwndCaret == hwnd;
    int previousOutline = CurrentCaretOutline(hwnd);

    bool dark = IsDarkForWindow(GetAncestor(hwnd, GA_ROOT));
    bool outlined = g_caretOutline.load();
    COLORREF color = g_caretAccent.load()
                         ? GetAccentColorRef()
                         : (dark ? RGB(255, 255, 255)
                                 : (outlined ? RGB(20, 20, 20) : RGB(0, 0, 0)));
    int coreHeight = height > 0 ? height : 1;
    int outline = 0;
    if (outlined) {
        UINT dpi = GetDpiForWindow(hwnd);
        outline = dpi ? MulDiv(1, dpi, 96) : 1;
        if (outline < 1) {
            outline = 1;
        }
    }

    HBITMAP solid = MakeSolidCaretBitmap(useWidth + 2 * outline,
                                         coreHeight + 2 * outline, color);
    if (solid && outline > 0) {
        DIBSECTION ds = {};
        if (GetObjectW(solid, sizeof(ds), &ds) == sizeof(ds) && ds.dsBm.bmBits) {
            // Relative luminance decides which outline contrasts with the core.
            auto linear = [](BYTE c) -> double {
                double v = c / 255.0;
                return v <= 0.04045 ? v / 12.92
                                    : pow((v + 0.055) / 1.055, 2.4);
            };
            double lum = 0.2126 * linear(GetRValue(color)) +
                         0.7152 * linear(GetGValue(color)) +
                         0.0722 * linear(GetBValue(color));
            // Use opaque pixels; zero-valued caret bitmap pixels were not drawn.
            DWORD core = 0xFF000000 | (GetRValue(color) << 16) |
                         (GetGValue(color) << 8) | GetBValue(color);
            DWORD border = lum > 0.179 ? 0xFF0A0A0A : 0xFFFFFFFF;
            int bw = useWidth + 2 * outline;
            int bh = coreHeight + 2 * outline;
            for (int y = 0; y < bh; y++) {
                DWORD* row = reinterpret_cast<DWORD*>(
                    static_cast<BYTE*>(ds.dsBm.bmBits) + y * ds.dsBm.bmWidthBytes);
                for (int x = 0; x < bw; x++) {
                    if (x < outline || x >= bw - outline ||
                        y < outline || y >= bh - outline) {
                        row[x] = border;
                    } else {
                        row[x] = core;
                    }
                }
            }
        } else {
            outline = 0;
        }
    }
    if (!solid) {
        outline = 0;
    }

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_carets[hwnd].outline = outline;
        if (solid) {
            useBitmap = solid;
            g_carets[hwnd].ourBitmap = solid;
        }
    }

    BOOL ok = CreateCaret_Original(
        hwnd, useBitmap, useWidth + 2 * outline,
        outline > 0 ? coreHeight + 2 * outline : height);
    if (!ok && outline > 0) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_carets[hwnd].outline = 0;
    }

    if (ok && hadCaret && previousOutline != outline) {
        // Keep the core at the same position if the editor recreates its caret
        // and does not immediately set the position again.
        if (SetCaretPos_Original) {
            SetCaretPos_Original(
                previous.rcCaret.left + previousOutline - outline,
                previous.rcCaret.top + previousOutline - outline);
        }
        RECT old = previous.rcCaret;
        InvalidateRect(hwnd, &old, FALSE);
        InvalidateRect(hwnd, nullptr, FALSE);
    }

    if (oldOurs) {
        DeleteObject(oldOurs);
    }
    return ok;
}

void RefreshCaretOnUiThread(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsEditorWindow(hwnd)) {
        return;
    }

    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetGUIThreadInfo(GetCurrentThreadId(), &info) || info.hwndCaret != hwnd) {
        return;
    }

    int outline = CurrentCaretOutline(hwnd);
    POINT pos = {info.rcCaret.left + outline, info.rcCaret.top + outline};
    int height = info.rcCaret.bottom - info.rcCaret.top - 2 * outline;
    HBITMAP bitmap = nullptr;
    int originalWidth = 1;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_carets.find(hwnd);
        if (it != g_carets.end() && it->second.seen) {
            bitmap = it->second.originalBitmap;
            originalWidth = it->second.originalWidth;
            if (height <= 0) {
                height = it->second.originalHeight;
            }
        }
    }
    if (height <= 0) {
        height = 1;
    }

    CreateCaret_Hook(hwnd, bitmap, originalWidth, height);
    SetCaretPos(pos.x, pos.y);
    ShowCaret(hwnd);
}

void RestoreCaretOnUiThread(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsEditorWindow(hwnd)) {
        return;
    }
    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    bool ownsCaret = GetGUIThreadInfo(GetCurrentThreadId(), &info) &&
                     info.hwndCaret == hwnd;
    int outline = CurrentCaretOutline(hwnd);
    POINT pos = {info.rcCaret.left + outline, info.rcCaret.top + outline};
    HBITMAP bitmap = nullptr;
    HBITMAP ours = nullptr;
    int width = 1;
    int height = info.rcCaret.bottom - info.rcCaret.top - 2 * outline;
    bool seen = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_carets.find(hwnd);
        if (it != g_carets.end() && it->second.seen) {
            seen = true;
            bitmap = it->second.originalBitmap;
            width = it->second.originalWidth;
            if (height <= 0) {
                height = it->second.originalHeight;
            }
            ours = it->second.ourBitmap;
            it->second.ourBitmap = nullptr;
            it->second.outline = 0;
        }
    }
    if (!seen || !CreateCaret_Original) {
        return;
    }
    if (ownsCaret) {
        CreateCaret_Original(hwnd, bitmap, width, height > 0 ? height : 1);
        SetCaretPos(pos.x, pos.y);
        ShowCaret(hwnd);
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    if (ours) {
        DeleteObject(ours);
    }
}

void RequestCaretRefresh() {
    std::vector<HWND> editors;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        editors.reserve(g_subclassedChildren.size());
        for (HWND hwnd : g_subclassedChildren) {
            editors.push_back(hwnd);
        }
    }
    for (HWND hwnd : editors) {
        if (IsWindow(hwnd)) {
            PostMessageW(hwnd, g_refreshCaretMsg, 0, 0);
        }
    }
}

// Puts back the backdrop state Notepad had before the mod changed it. Used
// on unload and while high contrast is on. The caller passes the saved state,
// because on unload the window map has already been cleared. Only values
// observed from Notepad are written back: values it passed through its own
// DWM calls, or values read from the window before the mod changed it.
// Anything else goes to the system default, and unobserved margins are left
// alone rather than guessed.
// hooksInstalled is true while the DWM hooks are still in place, so the
// original functions are used to avoid re-entering the hooks.
void RestoreNotepadBackdrop(HWND hwnd,
                            const MainWindowState& state,
                            bool hooksInstalled) {

    if (g_SetWindowCompositionAttribute) {
        ACCENT_POLICY policy = {};
        policy.AccentState = ACCENT_DISABLED;
        WINDOWCOMPOSITIONATTRIBDATA data = {kWcaAccentPolicy, &policy,
                                            sizeof(policy)};
        g_SetWindowCompositionAttribute(hwnd, &data);
    }

    BOOL darkMode = state.observedDarkMode ? state.immersiveDarkMode : FALSE;
    DWORD backdropType =
        state.observedBackdrop ? state.backdropType : kDwmSbtAuto;

    if (hooksInstalled) {
        if (DwmSetWindowAttribute_Original) {
            DwmSetWindowAttribute_Original(hwnd, kDwmUseImmersiveDarkMode,
                                           &darkMode, sizeof(darkMode));
            DwmSetWindowAttribute_Original(hwnd, kDwmSystemBackdropType,
                                           &backdropType, sizeof(backdropType));
        }
        if (state.observedMargins && DwmExtendFrameIntoClientArea_Original) {
            DwmExtendFrameIntoClientArea_Original(hwnd, &state.margins);
        }
    } else {
        DwmSetWindowAttribute(hwnd, kDwmUseImmersiveDarkMode, &darkMode,
                              sizeof(darkMode));
        DwmSetWindowAttribute(hwnd, kDwmSystemBackdropType, &backdropType,
                              sizeof(backdropType));
        if (state.observedMargins) {
            DwmExtendFrameIntoClientArea(hwnd, &state.margins);
        }
    }

    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

void ApplyBackdrop(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    if (HighContrastActive()) {
        // Leave Notepad's own backdrop alone while high contrast is on.
        MainWindowState state;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            auto it = g_mainWindows.find(hwnd);
            if (it != g_mainWindows.end()) {
                state = it->second;
            }
        }
        RestoreNotepadBackdrop(hwnd, state, true);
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

using PushAxisAlignedClip_t =
    void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, const D2D1_RECT_F*,
                             D2D1_ANTIALIAS_MODE);
using PopAxisAlignedClip_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*);

PushAxisAlignedClip_t PushAxisAlignedClip_Hwnd_Original = nullptr;
PushAxisAlignedClip_t PushAxisAlignedClip_DC_Original = nullptr;
PopAxisAlignedClip_t PopAxisAlignedClip_Hwnd_Original = nullptr;
PopAxisAlignedClip_t PopAxisAlignedClip_DC_Original = nullptr;

struct ClipEntry {
    ID2D1RenderTarget* target = nullptr;
    D2D1_RECT_F rect = {};
    D2D1_ANTIALIAS_MODE mode = D2D1_ANTIALIAS_MODE_ALIASED;
    bool dc = false;
};

constexpr int kMaxClips = 16;
thread_local ClipEntry g_clips[kMaxClips];
thread_local int g_clipCount = 0;
// Pushes that weren't recorded (past the cap, or without a rect). Their pops
// are counted here so they don't remove recorded entries.
thread_local int g_clipOverflow = 0;
thread_local bool g_clipTargetIsDC = false;

void NotePushClip(ID2D1RenderTarget* target,
                  const D2D1_RECT_F* rect,
                  D2D1_ANTIALIAS_MODE mode) {
    if (g_clipCount < kMaxClips && rect) {
        g_clips[g_clipCount].target = target;
        g_clips[g_clipCount].rect = *rect;
        g_clips[g_clipCount].mode = mode;
        g_clips[g_clipCount].dc = g_clipTargetIsDC;
        g_clipCount++;
    } else {
        g_clipOverflow++;
    }
}

void NotePopClip() {
    if (g_clipOverflow > 0) {
        g_clipOverflow--;
    } else if (g_clipCount > 0) {
        g_clipCount--;
    }
}

void STDMETHODCALLTYPE
PushAxisAlignedClip_Hwnd_Hook(ID2D1RenderTarget* self,
                              const D2D1_RECT_F* rect,
                              D2D1_ANTIALIAS_MODE mode) {
    g_clipTargetIsDC = false;
    NotePushClip(self, rect, mode);
    PushAxisAlignedClip_Hwnd_Original(self, rect, mode);
}

void STDMETHODCALLTYPE
PushAxisAlignedClip_DC_Hook(ID2D1RenderTarget* self,
                            const D2D1_RECT_F* rect,
                            D2D1_ANTIALIAS_MODE mode) {
    g_clipTargetIsDC = true;
    NotePushClip(self, rect, mode);
    PushAxisAlignedClip_DC_Original(self, rect, mode);
}

void STDMETHODCALLTYPE PopAxisAlignedClip_Hwnd_Hook(ID2D1RenderTarget* self) {
    NotePopClip();
    PopAxisAlignedClip_Hwnd_Original(self);
}

void STDMETHODCALLTYPE PopAxisAlignedClip_DC_Hook(ID2D1RenderTarget* self) {
    NotePopClip();
    PopAxisAlignedClip_DC_Original(self);
}

void PushClipRaw(ID2D1RenderTarget* target,
                 const D2D1_RECT_F& rect,
                 D2D1_ANTIALIAS_MODE mode,
                 bool dc) {
    if (dc && PushAxisAlignedClip_DC_Original) {
        PushAxisAlignedClip_DC_Original(target, &rect, mode);
    } else if (!dc && PushAxisAlignedClip_Hwnd_Original) {
        PushAxisAlignedClip_Hwnd_Original(target, &rect, mode);
    } else {
        target->PushAxisAlignedClip(&rect, mode);
    }
}

void PopClipRaw(ID2D1RenderTarget* target, bool dc) {
    if (dc && PopAxisAlignedClip_DC_Original) {
        PopAxisAlignedClip_DC_Original(target);
    } else if (!dc && PopAxisAlignedClip_Hwnd_Original) {
        PopAxisAlignedClip_Hwnd_Original(target);
    } else {
        target->PopAxisAlignedClip();
    }
}

void ReplaceFill(ID2D1RenderTarget* target,
                 const D2D1_RECT_F& rect,
                 const D2D1_COLOR_F& color,
                 Clear_t clearOrig) {
    bool dc = clearOrig && clearOrig == Clear_DC_Original;
    PushClipRaw(target, rect, D2D1_ANTIALIAS_MODE_ALIASED, dc);
    if (clearOrig) {
        clearOrig(target, &color);
    } else {
        target->Clear(color);
    }
    PopClipRaw(target, dc);
}

// Draw the current-line band even if Notepad has clipped this paint to a
// short slice (empty lines can be clipped to a few pixels). Temporarily
// lift axis-aligned clips, paint the full line box, then restore them.
void ReplaceFillIgnoringClips(ID2D1RenderTarget* target,
                              const D2D1_RECT_F& rect,
                              const D2D1_COLOR_F& color,
                              Clear_t clearOrig) {
    bool dc = clearOrig && clearOrig == Clear_DC_Original;
    int saved = g_clipCount;
    ClipEntry local[kMaxClips];
    for (int i = 0; i < saved; i++) {
        local[i] = g_clips[i];
    }
    for (int i = saved - 1; i >= 0; i--) {
        if (local[i].target == target) {
            PopClipRaw(target, local[i].dc);
        }
    }
    PushClipRaw(target, rect, D2D1_ANTIALIAS_MODE_ALIASED, dc);
    if (clearOrig) {
        clearOrig(target, &color);
    } else {
        target->Clear(color);
    }
    PopClipRaw(target, dc);
    for (int i = 0; i < saved; i++) {
        if (local[i].target == target) {
            PushClipRaw(target, local[i].rect, local[i].mode, local[i].dc);
        }
    }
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

int MeasureFontLineHeightPx(HWND hwnd) {
    if (!hwnd) {
        return 0;
    }
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(hwnd, WM_GETFONT, 0, 0));
    HDC hdc = GetDC(hwnd);
    if (!hdc) {
        return 0;
    }
    HGDIOBJ old = nullptr;
    if (font) {
        old = SelectObject(hdc, font);
    }
    TEXTMETRICW tm = {};
    int height = 0;
    if (GetTextMetricsW(hdc, &tm)) {
        height = tm.tmHeight + tm.tmExternalLeading;
        if (height < tm.tmHeight) {
            height = tm.tmHeight;
        }
    }
    if (old) {
        SelectObject(hdc, old);
    }
    ReleaseDC(hwnd, hdc);
    return height;
}

int FontLineHeightPx(HWND hwnd) {
    if (!hwnd) {
        return 0;
    }
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_fontLineHeights.find(hwnd);
        if (it != g_fontLineHeights.end()) {
            return it->second;
        }
    }
    int height = MeasureFontLineHeightPx(hwnd);
    if (height > 0) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_fontLineHeights[hwnd] = height;
    }
    return height;
}

void ForgetLineHeight(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_fontLineHeights.erase(hwnd);
    g_fullCaretHeights.erase(hwnd);
    g_measuredLineHeights.erase(hwnd);
}

// The editor draws with DirectWrite and scales the caret with the zoom level,
// while the GDI font from WM_GETFONT doesn't change with zoom. So the line
// height comes from the caret whenever the caret has its full height. On an
// empty line the caret can be only a few pixels tall; then the last full
// caret height seen in this editor is used, and the font height only if no
// full caret has been seen yet.
int MeasuredLineHeightPx(HWND hwnd) {
    if (!hwnd) {
        return 0;
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    auto it = g_measuredLineHeights.find(hwnd);
    return it != g_measuredLineHeights.end() ? it->second : 0;
}

int LineHeightPx(HWND hwnd, int caretPx) {
    int measured = MeasuredLineHeightPx(hwnd);
    if (measured > 0) {
        // The measured spacing follows zoom. A caret taller than the spacing
        // (unusual) still wins so the band covers the caret.
        return caretPx > measured ? caretPx : measured;
    }

    int fontPx = FontLineHeightPx(hwnd);
    int cached = 0;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_fullCaretHeights.find(hwnd);
        if (it != g_fullCaretHeights.end()) {
            cached = it->second;
        }
    }

    bool fullCaret;
    if (cached > 0) {
        // A short caret on an empty line is far below the line height; small
        // differences come from rounding at different zoom levels.
        fullCaret = caretPx * 4 >= cached * 3;
    } else {
        // No full caret seen yet. At 100% zoom the caret is about as tall as
        // the font's line, so treat a caret close to it as full.
        fullCaret = fontPx <= 0 || caretPx * 5 >= fontPx * 4;
    }

    if (fullCaret && caretPx > 0) {
        if (caretPx != cached) {
            std::lock_guard<std::mutex> lock(g_mutex);
            g_fullCaretHeights[hwnd] = caretPx;
        }
        // Keep the previous look at 100% zoom, where the font line can be a
        // little taller than the caret.
        if (fontPx > caretPx && caretPx * 5 >= fontPx * 4) {
            return fontPx;
        }
        return caretPx;
    }

    if (cached > 0) {
        return cached;
    }
    return fontPx > caretPx ? fontPx : caretPx;
}

// One line high, aligned to the top of the system caret.
bool GetCaretLineRect(ID2D1RenderTarget* target, D2D1_RECT_F* out) {
    if (!g_haveCaret) {
        return false;
    }
    float scale = g_paintDpiScale;
    float top = g_caretRect.top * scale;
    float bottom = g_caretRect.bottom * scale;
    int caretPx = g_caretRect.bottom - g_caretRect.top;
    int linePx = LineHeightPx(g_paintingEditorHwnd, caretPx);
    if (linePx > caretPx) {
        bottom = top + linePx * scale;
    }
    if (bottom - top <= 0.5f) {
        return false;
    }
    top = floorf(top + 0.5f);
    bottom = floorf(bottom + 0.5f);
    if (bottom <= top) {
        return false;
    }
    D2D1_SIZE_F size = target->GetSize();
    out->left = 0.0f;
    out->top = top;
    out->right = size.width;
    out->bottom = bottom;
    return true;
}

void HandleFillRectangle(ID2D1RenderTarget* self,
                         const D2D1_RECT_F* rect,
                         ID2D1Brush* brush,
                         FillRectangle_t origFill,
                         Clear_t origClear) {
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint && rect && brush) {
        ID2D1SolidColorBrush* solid = nullptr;
        if (SUCCEEDED(brush->QueryInterface(__uuidof(ID2D1SolidColorBrush),
                                            (void**)&solid))) {
            D2D1_COLOR_F col = solid->GetColor();
            solid->Release();
            bool grayish = fabsf(col.r - col.g) < 0.05f &&
                           fabsf(col.g - col.b) < 0.05f;
            if (!grayish && rect->right - rect->left > 2.0f &&
                rect->bottom - rect->top > 2.0f) {
                // Selection and find highlights are colored, unlike the
                // editor background. Hide the current-line band while one
                // of those is visible.
                g_paintHasSelection = true;
                D2D1_RECT_F line = {};
                // Only erase the caret-line band before glyphs are drawn.
                // Selection fills can be painted after the text, and clearing
                // the line then wipes that line's glyphs.
                if (!g_paintTextDrawn && GetCaretLineRect(self, &line)) {
                    ReplaceFillIgnoringClips(self, line, g_paintTint, origClear);
                }
            }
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
                    // Paint the background fill with the editor tint first.
                    // Notepad's current-line fill is taller than one line
                    // (about 35px for a 19px line), so recoloring that whole
                    // rect would bleed into the lines above and below.
                    ReplaceFill(self, *rect, g_paintTint, origClear);
                    if (g_currentLineHighlight.load() > 0 && !g_paintHasSelection) {
                        D2D1_RECT_F line = {};
                        if (GetCaretLineRect(self, &line)) {
                            bool overlaps = rect->right > line.left &&
                                            rect->left < line.right &&
                                            rect->bottom > line.top &&
                                            rect->top < line.bottom;
                            if (overlaps) {
                                // The fill Notepad uses on an empty line can be
                                // only a few pixels tall. Paint the whole line
                                // box, one line high, rather than the overlap.
                                ReplaceFillIgnoringClips(
                                    self, line, MakeCurrentLineColor(g_paintDark),
                                    origClear);
                            }
                        }
                    }
                    return;
                }
            }
        }
    }
    origFill(self, rect, brush);
}


using DrawGlyphRun_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                                D2D1_POINT_2F,
                                                const DWRITE_GLYPH_RUN*,
                                                ID2D1Brush*,
                                                DWRITE_MEASURING_MODE);
using DrawTextLayout_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                                  D2D1_POINT_2F,
                                                  IDWriteTextLayout*,
                                                  ID2D1Brush*,
                                                  D2D1_DRAW_TEXT_OPTIONS);
DrawGlyphRun_t DrawGlyphRun_Hwnd_Original = nullptr;
DrawGlyphRun_t DrawGlyphRun_DC_Original = nullptr;
DrawTextLayout_t DrawTextLayout_Hwnd_Original = nullptr;
DrawTextLayout_t DrawTextLayout_DC_Original = nullptr;

void NoteLayoutBaselines(D2D1_POINT_2F origin, IDWriteTextLayout* layout) {
    if (!layout) {
        return;
    }
    DWRITE_LINE_METRICS lines[32];
    UINT32 count = 0;
    if (FAILED(layout->GetLineMetrics(lines, ARRAYSIZE(lines), &count)) ||
        count == 0) {
        NoteBaseline(origin.y);
        return;
    }
    float y = origin.y;
    for (UINT32 i = 0; i < count; i++) {
        NoteBaseline(y + lines[i].baseline);
        y += lines[i].height;
    }
}

void STDMETHODCALLTYPE DrawGlyphRun_Hwnd_Hook(ID2D1RenderTarget* self,
                                              D2D1_POINT_2F baseline,
                                              const DWRITE_GLYPH_RUN* run,
                                              ID2D1Brush* brush,
                                              DWRITE_MEASURING_MODE mode) {
    if (g_inEditorPaint) {
        g_paintTextDrawn = true;
        NoteBaseline(baseline.y);
    }
    DrawGlyphRun_Hwnd_Original(self, baseline, run, brush, mode);
}

void STDMETHODCALLTYPE DrawGlyphRun_DC_Hook(ID2D1RenderTarget* self,
                                            D2D1_POINT_2F baseline,
                                            const DWRITE_GLYPH_RUN* run,
                                            ID2D1Brush* brush,
                                            DWRITE_MEASURING_MODE mode) {
    if (g_inEditorPaint) {
        g_paintTextDrawn = true;
        NoteBaseline(baseline.y);
    }
    DrawGlyphRun_DC_Original(self, baseline, run, brush, mode);
}

void STDMETHODCALLTYPE DrawTextLayout_Hwnd_Hook(ID2D1RenderTarget* self,
                                                D2D1_POINT_2F origin,
                                                IDWriteTextLayout* layout,
                                                ID2D1Brush* brush,
                                                D2D1_DRAW_TEXT_OPTIONS options) {
    if (g_inEditorPaint) {
        g_paintTextDrawn = true;
        NoteLayoutBaselines(origin, layout);
    }
    DrawTextLayout_Hwnd_Original(self, origin, layout, brush, options);
}

void STDMETHODCALLTYPE DrawTextLayout_DC_Hook(ID2D1RenderTarget* self,
                                              D2D1_POINT_2F origin,
                                              IDWriteTextLayout* layout,
                                              ID2D1Brush* brush,
                                              D2D1_DRAW_TEXT_OPTIONS options) {
    if (g_inEditorPaint) {
        g_paintTextDrawn = true;
        NoteLayoutBaselines(origin, layout);
    }
    DrawTextLayout_DC_Original(self, origin, layout, brush, options);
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


void PaintCurrentLineBand(ID2D1RenderTarget* self, Clear_t origClear) {
    if (g_currentLineHighlight.load() <= 0 || g_paintHasSelection) {
        return;
    }
    D2D1_RECT_F line = {};
    if (!GetCaretLineRect(self, &line)) {
        return;
    }
    ReplaceFillIgnoringClips(self, line, MakeCurrentLineColor(g_paintDark),
                                 origClear);
}

void STDMETHODCALLTYPE Clear_Hwnd_Hook(ID2D1RenderTarget* self,
                                       const D2D1_COLOR_F* color) {
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint && color &&
        IsLikelyEditorBackgroundColor(*color)) {
        g_paintedBackground = *color;
        g_havePaintedBackground = true;
        Clear_Hwnd_Original(self, &g_paintTint);
        PaintCurrentLineBand(self, Clear_Hwnd_Original);
        return;
    }
    Clear_Hwnd_Original(self, color);
}

void STDMETHODCALLTYPE Clear_DC_Hook(ID2D1RenderTarget* self,
                                     const D2D1_COLOR_F* color) {
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint && color &&
        IsLikelyEditorBackgroundColor(*color)) {
        g_paintedBackground = *color;
        g_havePaintedBackground = true;
        Clear_DC_Original(self, &g_paintTint);
        PaintCurrentLineBand(self, Clear_DC_Original);
        return;
    }
    Clear_DC_Original(self, color);
}

void STDMETHODCALLTYPE
SetTextAntialiasMode_Hwnd_Hook(ID2D1RenderTarget* self,
                               D2D1_TEXT_ANTIALIAS_MODE mode) {
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint &&
        (mode == D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE ||
         mode == D2D1_TEXT_ANTIALIAS_MODE_DEFAULT)) {
        mode = D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE;
    }
    SetTextAntialiasMode_Hwnd_Original(self, mode);
}

void STDMETHODCALLTYPE
SetTextAntialiasMode_DC_Hook(ID2D1RenderTarget* self,
                             D2D1_TEXT_ANTIALIAS_MODE mode) {
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint &&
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
    if (!g_unloading && !HighContrastActive() && properties && hwndProperties &&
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
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint && properties) {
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
    if (!g_unloading && !HighContrastActive() && g_inEditorPaint && format) {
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
    void* dcPushPtr = nullptr;
    void* dcPopPtr = nullptr;
    void* dcGlyphPtr = nullptr;
    void* dcLayoutPtr = nullptr;

    ID2D1DCRenderTarget* dcTarget = nullptr;
    if (SUCCEEDED(factory->CreateDCRenderTarget(&props, &dcTarget)) &&
        dcTarget) {
        void** vtbl = *(void***)dcTarget;
        dcFillPtr = vtbl[kVtblTargetFillRectangle];
        dcClearPtr = vtbl[kVtblTargetClear];
        dcAaPtr = vtbl[kVtblTargetSetTextAntialiasMode];
        dcCompatPtr = vtbl[kVtblTargetCreateCompatible];
        dcPushPtr = vtbl[kVtblTargetPushAxisAlignedClip];
        dcPopPtr = vtbl[kVtblTargetPopAxisAlignedClip];
        dcGlyphPtr = vtbl[kVtblTargetDrawGlyphRun];
        dcLayoutPtr = vtbl[kVtblTargetDrawTextLayout];
        dcTarget->Release();
    }

    void* hwndFillPtr = nullptr;
    void* hwndClearPtr = nullptr;
    void* hwndAaPtr = nullptr;
    void* hwndPushPtr = nullptr;
    void* hwndPopPtr = nullptr;
    void* hwndGlyphPtr = nullptr;
    void* hwndLayoutPtr = nullptr;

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
            hwndPushPtr = vtbl[kVtblTargetPushAxisAlignedClip];
            hwndPopPtr = vtbl[kVtblTargetPopAxisAlignedClip];
            hwndGlyphPtr = vtbl[kVtblTargetDrawGlyphRun];
            hwndLayoutPtr = vtbl[kVtblTargetDrawTextLayout];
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

    if (dcPushPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<PushAxisAlignedClip_t>(dcPushPtr),
            PushAxisAlignedClip_DC_Hook, &PushAxisAlignedClip_DC_Original);
    }
    if (dcPopPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<PopAxisAlignedClip_t>(dcPopPtr),
            PopAxisAlignedClip_DC_Hook, &PopAxisAlignedClip_DC_Original);
    }
    if (hwndPushPtr && hwndPushPtr != dcPushPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<PushAxisAlignedClip_t>(hwndPushPtr),
            PushAxisAlignedClip_Hwnd_Hook, &PushAxisAlignedClip_Hwnd_Original);
    } else if (hwndPushPtr && hwndPushPtr == dcPushPtr) {
        PushAxisAlignedClip_Hwnd_Original = PushAxisAlignedClip_DC_Original;
    }
    if (hwndPopPtr && hwndPopPtr != dcPopPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<PopAxisAlignedClip_t>(hwndPopPtr),
            PopAxisAlignedClip_Hwnd_Hook, &PopAxisAlignedClip_Hwnd_Original);
    } else if (hwndPopPtr && hwndPopPtr == dcPopPtr) {
        PopAxisAlignedClip_Hwnd_Original = PopAxisAlignedClip_DC_Original;
    }


    if (dcGlyphPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DrawGlyphRun_t>(dcGlyphPtr), DrawGlyphRun_DC_Hook,
            &DrawGlyphRun_DC_Original);
    }
    if (dcLayoutPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DrawTextLayout_t>(dcLayoutPtr),
            DrawTextLayout_DC_Hook, &DrawTextLayout_DC_Original);
    }
    if (hwndGlyphPtr && hwndGlyphPtr != dcGlyphPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DrawGlyphRun_t>(hwndGlyphPtr),
            DrawGlyphRun_Hwnd_Hook, &DrawGlyphRun_Hwnd_Original);
    } else if (hwndGlyphPtr && hwndGlyphPtr == dcGlyphPtr) {
        DrawGlyphRun_Hwnd_Original = DrawGlyphRun_DC_Original;
    }
    if (hwndLayoutPtr && hwndLayoutPtr != dcLayoutPtr) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<DrawTextLayout_t>(hwndLayoutPtr),
            DrawTextLayout_Hwnd_Hook, &DrawTextLayout_Hwnd_Original);
    } else if (hwndLayoutPtr && hwndLayoutPtr == dcLayoutPtr) {
        DrawTextLayout_Hwnd_Original = DrawTextLayout_DC_Original;
    }

    factory->Release();
}

bool EditorHasSelection(HWND hwnd) {
    CHARRANGE range = {};
    range.cpMin = -1;
    range.cpMax = -1;
    SendMessageW(hwnd, EM_EXGETSEL, 0, reinterpret_cast<LPARAM>(&range));
    if (range.cpMin >= 0 && range.cpMax >= 0) {
        return range.cpMin != range.cpMax;
    }
    DWORD start = 0;
    DWORD end = 0;
    LRESULT packed = SendMessageW(hwnd, EM_GETSEL,
                                  reinterpret_cast<WPARAM>(&start),
                                  reinterpret_cast<LPARAM>(&end));
    if (start != end) {
        return true;
    }
    DWORD packedStart = LOWORD(packed);
    DWORD packedEnd = HIWORD(packed);
    return packedStart != packedEnd;
}

void RememberAndInvalidateStaleBand(HWND hwnd) {
    RECT client = {};
    GetClientRect(hwnd, &client);

    RECT current = {};
    bool haveCurrent = g_haveCaret && !g_paintHasSelection &&
                       g_currentLineHighlight.load() > 0;
    if (haveCurrent) {
        current = g_caretRect;
        int linePx = LineHeightPx(hwnd, current.bottom - current.top);
        if (linePx > current.bottom - current.top) {
            current.bottom = current.top + linePx;
        }
        current.left = client.left;
        current.right = client.right;
        if (current.bottom <= current.top) {
            haveCurrent = false;
        }
    }

    RECT stale = {};
    bool haveStale = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        BandState& state = g_lastBands[hwnd];
        if (state.valid) {
            bool same = haveCurrent && state.line.top == current.top &&
                        state.line.bottom == current.bottom;
            if (!same) {
                stale = state.line;
                stale.left = client.left;
                stale.right = client.right;
                haveStale = stale.bottom > stale.top;
            }
        }
        if (haveCurrent) {
            state.line = current;
            state.valid = true;
        } else {
            state.valid = false;
        }
    }

    if (haveStale) {
        // The previous band may sit outside this paint's update region,
        // especially to the right of a partial selection repaint. Force that
        // row to be redrawn so the background replace clears the old band.
        InvalidateRect(hwnd, &stale, FALSE);
    }
}

BOOL WINAPI SetCaretPos_Hook(int x, int y) {
    HWND caretHwnd = nullptr;
    RECT before = {};
    int outline = 0;
    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    if (GetGUIThreadInfo(GetCurrentThreadId(), &info) && info.hwndCaret &&
        IsEditorWindow(info.hwndCaret)) {
        outline = CurrentCaretOutline(info.hwndCaret);
        if (!g_unloading) {
            caretHwnd = info.hwndCaret;
            before = info.rcCaret;
            if (outline > 0) {
                InflateRect(&before, -outline, -outline);
            }
        }
    }

    BOOL ok = SetCaretPos_Original(x - outline, y - outline);

    if (caretHwnd && before.top != y) {
        RECT client = {};
        GetClientRect(caretHwnd, &client);
        RECT stale = before;
        int linePx = LineHeightPx(caretHwnd, stale.bottom - stale.top);
        if (linePx > stale.bottom - stale.top) {
            stale.bottom = stale.top + linePx;
        }
        stale.left = client.left;
        stale.right = client.right;
        if (stale.bottom > stale.top) {
            InvalidateRect(caretHwnd, &stale, FALSE);
        }

        RECT stored = {};
        bool haveStored = false;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            auto it = g_lastBands.find(caretHwnd);
            if (it != g_lastBands.end() && it->second.valid) {
                stored = it->second.line;
                haveStored = true;
            }
        }
        if (haveStored) {
            stored.left = client.left;
            stored.right = client.right;
            if (stored.bottom > stored.top &&
                (stored.top != stale.top || stored.bottom != stale.bottom)) {
                InvalidateRect(caretHwnd, &stored, FALSE);
            }
        }
    }
    return ok;
}

void BeginEditorPaint(HWND hwnd) {
    g_inEditorPaint = true;
    g_clipCount = 0;
    g_clipOverflow = 0;
    g_paintTextDrawn = false;
    g_paintBaselineCount = 0;
    g_paintMostlyFull = false;
    {
        // The update region is still valid here, before BeginPaint.
        RECT update = {};
        RECT client = {};
        if (GetUpdateRect(hwnd, &update, FALSE) && GetClientRect(hwnd, &client)) {
            int cw = client.right - client.left;
            int ch = client.bottom - client.top;
            int uw = update.right - update.left;
            int uh = update.bottom - update.top;
            g_paintMostlyFull =
                cw > 0 && ch > 0 && uw * 10 >= cw * 8 && uh * 10 >= ch * 8;
        }
    }
    g_paintingEditorHwnd = hwnd;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    g_paintDark = IsDarkForWindow(root);
    g_paintTint = MakeEditorTintColor(g_paintDark);

    g_haveCaret = GetCaretRectInEditor(hwnd, &g_caretRect);
    g_paintHasSelection = EditorHasSelection(hwnd);
    UINT dpi = GetDpiForWindow(hwnd);
    g_paintDpiScale = dpi ? 96.0f / static_cast<float>(dpi) : 1.0f;
}

using GetCaretPos_t = BOOL(WINAPI*)(LPPOINT);
GetCaretPos_t GetCaretPos_Original = nullptr;

BOOL WINAPI GetCaretPos_Hook(LPPOINT point) {
    BOOL ok = GetCaretPos_Original(point);
    if (ok && point) {
        GUITHREADINFO info = {};
        info.cbSize = sizeof(info);
        if (GetGUIThreadInfo(GetCurrentThreadId(), &info) && info.hwndCaret) {
            int outline = CurrentCaretOutline(info.hwndCaret);
            point->x += outline;
            point->y += outline;
        }
    }
    return ok;
}

void InvalidateCaretLineBands(HWND hwnd) {
    RECT client = {};
    GetClientRect(hwnd, &client);

    RECT caret = {};
    if (GetCaretRectInEditor(hwnd, &caret)) {
        int linePx = LineHeightPx(hwnd, caret.bottom - caret.top);
        if (linePx > caret.bottom - caret.top) {
            caret.bottom = caret.top + linePx;
        }
        caret.left = client.left;
        caret.right = client.right;
        InflateRect(&caret, 0, 2);
        if (caret.bottom > caret.top) {
            InvalidateRect(hwnd, &caret, FALSE);
        }
    }

    RECT stored = {};
    bool haveStored = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_lastBands.find(hwnd);
        if (it != g_lastBands.end() && it->second.valid) {
            stored = it->second.line;
            haveStored = true;
        }
    }
    if (haveStored) {
        stored.left = client.left;
        stored.right = client.right;
        InflateRect(&stored, 0, 2);
        if (stored.bottom > stored.top) {
            InvalidateRect(hwnd, &stored, FALSE);
        }
    }
}

// After the editor paints, derive the line spacing from the baselines of the
// text it drew. The smallest gap between two distinct baselines is one line.
void UpdateMeasuredLineHeight(HWND hwnd) {
    // Only trust paints that covered most of the editor. A partial repaint,
    // for example near a Markdown heading, can see different line gaps than
    // a full paint, and updating from both could make them keep repainting
    // each other.
    if (!g_paintMostlyFull || g_paintBaselineCount < 2) {
        return;
    }
    float best = 0.0f;
    for (int i = 0; i < g_paintBaselineCount; i++) {
        for (int j = i + 1; j < g_paintBaselineCount; j++) {
            float d = fabsf(g_paintBaselines[i] - g_paintBaselines[j]);
            if (d >= 2.0f && (best == 0.0f || d < best)) {
                best = d;
            }
        }
    }
    if (best <= 0.0f) {
        return;
    }
    UINT dpi = GetDpiForWindow(hwnd);
    int px = static_cast<int>(best * (dpi ? dpi : 96) / 96.0f + 0.5f);
    if (px <= 0) {
        return;
    }
    bool changed = false;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_measuredLineHeights.find(hwnd);
        if (it == g_measuredLineHeights.end() || it->second != px) {
            g_measuredLineHeights[hwnd] = px;
            changed = true;
        }
    }
    if (changed) {
        // The band in this paint used the previous spacing. Repaint once so
        // it uses the spacing just measured, for example after a zoom change.
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

LRESULT CALLBACK ChildSubclassProc(HWND hwnd,
                                   UINT msg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   DWORD_PTR dwRefData) {
    // Uninit sends this while g_unloading is already set, so handle it first.
    // Otherwise the restore is skipped and the custom caret stays behind.
    if (g_refreshCaretMsg && msg == g_refreshCaretMsg) {
        if (wParam == 1) {
            // Sent by Wh_ModUninit on this window's thread.
            KillTimer(hwnd, kResizeRedrawTimer);
        }
        if (wParam == 1 || HighContrastActive()) {
            RestoreCaretOnUiThread(hwnd);
        } else {
            RefreshCaretOnUiThread(hwnd);
        }
        return 0;
    }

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
        bool prevDark = g_paintDark;
        bool prevHaveCaret = g_haveCaret;
        RECT prevCaret = g_caretRect;
        float prevScale = g_paintDpiScale;
        bool prevSelection = g_paintHasSelection;
        bool prevTextDrawn = g_paintTextDrawn;
        bool prevMostlyFull = g_paintMostlyFull;
        BeginEditorPaint(hwnd);
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        g_inEditorPaint = prevIn;
        g_paintingEditorHwnd = prevHwnd;
        g_paintTint = prevTint;
        g_paintDark = prevDark;
        g_haveCaret = prevHaveCaret;
        g_caretRect = prevCaret;
        g_paintDpiScale = prevScale;
        g_paintHasSelection = prevSelection;
        g_paintTextDrawn = prevTextDrawn;
        RememberAndInvalidateStaleBand(hwnd);
        // Measure while this paint's coverage flag is still set. Restoring
        // the previous flag first would make every top-level paint look
        // partial, so the measured spacing would never update.
        UpdateMeasuredLineHeight(hwnd);
        g_paintMostlyFull = prevMostlyFull;
        return r;
    }

    if ((msg == WM_DPICHANGED || msg == WM_DPICHANGED_AFTERPARENT) &&
        dwRefData == 1) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        ForgetLineHeight(hwnd);
        PostMessageW(hwnd, g_refreshCaretMsg, 0, 0);
        return r;
    }

    if (msg == WM_SIZE && dwRefData == 1 && wParam != SIZE_MINIMIZED) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        // After maximize/restore Notepad can paint again after this
        // message and leave a clipped band near the old window edge,
        // with a line missing until the next keystroke. Don't repaint
        // synchronously on every step of a live resize; invalidate now
        // and repaint once more after the resize sequence has finished.
        InvalidateRect(hwnd, nullptr, TRUE);
        SetTimer(hwnd, kResizeRedrawTimer, 80, nullptr);
        return r;
    }

    if (msg == WM_TIMER && wParam == kResizeRedrawTimer) {
        KillTimer(hwnd, kResizeRedrawTimer);
        if (dwRefData == 1 && !g_unloading) {
            RedrawWindow(hwnd, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW |
                             RDW_ALLCHILDREN);
        }
        return 0;
    }

    if ((msg == WM_SETFOCUS || msg == WM_KILLFOCUS) && dwRefData == 1 &&
        !HighContrastActive()) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        // The caret hides while the editor is inactive, and the
        // current-line band is tied to the caret. Repaint so the band
        // and caret match the new focus state.
        RedrawWindow(hwnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
        return r;
    }

    if (msg == WM_KEYUP || msg == WM_LBUTTONUP || msg == WM_CHAR) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        if (dwRefData == 1 && !g_unloading && !HighContrastActive()) {
            InvalidateCaretLineBands(hwnd);
        }
        return r;
    }

    if (msg == WM_SETFONT && dwRefData == 1) {
        ForgetLineHeight(hwnd);
    }

    if (msg == WM_NCDESTROY) {
        KillTimer(hwnd, kResizeRedrawTimer);
        HBITMAP ours = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            g_subclassedChildren.erase(hwnd);
            auto it = g_carets.find(hwnd);
            if (it != g_carets.end()) {
                ours = it->second.ourBitmap;
                g_carets.erase(it);
            }
            g_lastBands.erase(hwnd);
            g_fontLineHeights.erase(hwnd);
            g_fullCaretHeights.erase(hwnd);
            g_measuredLineHeights.erase(hwnd);
        }
        if (ours) {
            DeleteObject(ours);
        }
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

    if (msg == WM_ACTIVATE) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        if (LOWORD(wParam) != WA_INACTIVE && !HighContrastActive()) {
            // Coming back from another window can leave the backdrop or the
            // editor showing a stale frame until something else repaints.
            // ApplyBackdrop already redraws the window and its children.
            ApplyBackdrop(hwnd);
        }
        return r;
    }

    if (msg == WM_DWMCOMPOSITIONCHANGED || msg == WM_THEMECHANGED) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        RefreshHighContrast();
        ApplyBackdrop(hwnd);
        RequestCaretRefresh();
        return r;
    }

    if (msg == WM_SETTINGCHANGE) {
        LRESULT r = DefSubclassProc(hwnd, msg, wParam, lParam);
        if (lParam && (wcscmp(reinterpret_cast<LPCWSTR>(lParam),
                              L"ImmersiveColorSet") == 0 ||
                       wcscmp(reinterpret_cast<LPCWSTR>(lParam),
                              L"HighContrast") == 0)) {
            RefreshHighContrast();
            ApplyBackdrop(hwnd);
            RequestCaretRefresh();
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
            if (!HighContrastActive()) {
                ApplyBackdrop(hwnd);
                return S_OK;
            }
        }
        if (dwAttribute == kDwmUseImmersiveDarkMode) {
            if (pvAttribute && cbAttribute >= sizeof(BOOL)) {
                StoreNotepadDarkMode(hwnd,
                                     *static_cast<const BOOL*>(pvAttribute));
            }
            if (!HighContrastActive()) {
                HRESULT hr = DwmSetWindowAttribute_Original(
                    hwnd, dwAttribute, pvAttribute, cbAttribute);
                ApplyBackdrop(hwnd);
                return hr;
            }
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
        if (HighContrastActive()) {
            return DwmExtendFrameIntoClientArea_Original(hWnd, pMarInset);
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

    // The hooks are already removed here, so the plain DWM calls go straight
    // to DWM.
    RestoreNotepadBackdrop(hwnd, state, false);
}

}  // namespace

BOOL Wh_ModInit() {
    UINT32 packageNameLength = 0;
    if (GetCurrentPackageFullName(&packageNameLength, nullptr) ==
        APPMODEL_ERROR_NO_PACKAGE) {
        Wh_Log(L"Not the packaged Windows 11 Notepad, skipping");
        return FALSE;
    }

    g_refreshCaretMsg =
        RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID L"_RefreshCaret");

    LoadSettings();
    RefreshHighContrast();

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
    WindhawkUtils::SetFunctionHook(CreateCaret, CreateCaret_Hook,
                                   &CreateCaret_Original);
    WindhawkUtils::SetFunctionHook(SetCaretPos, SetCaretPos_Hook,
                                   &SetCaretPos_Original);
    WindhawkUtils::SetFunctionHook(GetCaretPos, GetCaretPos_Hook,
                                   &GetCaretPos_Original);

    HookD2D();

    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(EnumExistingWindowsProc, 0);
    RequestCaretRefresh();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RefreshHighContrast();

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

    RequestCaretRefresh();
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
            if (g_refreshCaretMsg) {
                SendMessageW(hwnd, g_refreshCaretMsg, 1, 0);
            }
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd,
                                                             ChildSubclassProc);
            // Repaint so the current-line band and any caret outline pixels
            // are replaced by Notepad's own drawing.
            RedrawWindow(hwnd, nullptr, nullptr,
                         RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
        }
    }

    for (const auto& kv : mains) {
        RestoreMainWindow(kv.first, kv.second);
    }
}
