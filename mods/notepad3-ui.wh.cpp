// ==WindhawkMod==
// @id              notepad3-ui
// @name            Notepad3 UI
// @description     Gives Notepad3 a Windows 11 look: a Mica or Acrylic window that shows through the code area, code background tints, a transparent toolbar and status bar, thin scrollbars and more
// @version         1.0.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @donateUrl       https://buymeacoffee.com/widget/page/danrotaru
// @homepage        https://dan13.me/
// @include         notepad3.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -luxtheme -lgdi32 -ld2d1 -ldwrite -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad3 UI

Gives Notepad3 a Windows 11 look.

![Notepad3 UI](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/notepad3-ui/screenshots/main.png)

- **Window material**: Mica, Mica Alt or Acrylic behind the whole window,
  title bar included. It can be made darker or lighter, and can stay on while
  the window is inactive.
- **Code background**: let the material show through the code, or put a tint
  on top of it: the color of your Notepad3 scheme, black, white, blue, purple,
  green, amber, your own color or a gradient, with adjustable opacity. Only the
  background becomes transparent; the text stays fully opaque.
- **Edit border**: no frame around the code area, so it blends into the
  window.
- **Toolbar, status bar and menu bar**: transparent, on the window material.
- **Font size**: one size for all the text in the code, instead of the sizes
  of the scheme. Zooming still works.
- **Scrollbars**: thin scrollbars drawn over the code, or none at all.
- **More**: subtle current line, extra line spacing, hidden change history
  bar, hidden title bar text and icon, window border color.

## Notes

- Requires Windows 11 22H2 or newer for the window material. "Transparency
  effects" must be on in Windows Settings > Personalization > Colors.
- The colors of the code come from your Notepad3 scheme. With a dark scheme,
  use Notepad3's dark mode (View > Dark Mode), or set the material's theme to
  dark, so that light text isn't shown on a light window.
- Windows draws the title bar, so "Darker / lighter" starts below it. At 0 the
  title bar and the rest of the window are seamless. For the same reason, the
  title keeps its place when the icon is hidden.
- The code area needs Notepad3's DirectWrite rendering. While the mod is on, it
  switches to "DirectWrite" if another mode is selected in View > Rendering.
- Dialogs (Find, Replace, Customize Schemes and so on) aren't changed.

## See also

This mod follows [Notepad++ UI](https://windhawk.net/mods/npp-ui), which gives
the same Windows 11 look to Notepad++, with redesigned tabs and a modern
Document List.
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- window:
  - material: mica
    $name: Window material
    $options:
    - mica: Mica
    - micaAlt: Mica Alt (stronger wallpaper tint)
    - acrylic: Acrylic (blurs what's behind the window, most transparent)
    - none: None (solid, Notepad3 default)
  - theme: auto
    $name: Material theme
    $options:
    - auto: Same as Notepad3 (dark mode on or off)
    - dark: Dark
    - light: Light
  - shade: 0
    $name: Darker / lighter
    $description: From -100 (darkest) to 100 (lightest). 0 keeps the material as it is. Windows draws the title bar, so it isn't affected.
  - keepActive: true
    $name: Keep the material when the window is inactive
    $description: Windows normally replaces it with a solid color when another window is active.
  - bars: transparent
    $name: Toolbar, status bar and menu bar
    $options:
    - transparent: Transparent
    - solid: Solid (Notepad3 default)
  - editBorder: none
    $name: Border around the code
    $options:
    - none: None
    - default: Notepad3 default
  - border: default
    $name: Window border
    $options:
    - default: Windows default
    - accent: Accent color
    - none: No border
  - accent: ""
    $name: Accent color
    $description: For the window border. A hex color such as #4CC2FF. Empty uses the Windows accent color.
  - hideTitle: false
    $name: Hide the title bar text
  - hideIcon: false
    $name: Hide the title bar icon
  $name: Window
- code:
  - background: transparent
    $name: Code background
    $options:
    - transparent: Transparent (only the window material)
    - theme: Color of the Notepad3 scheme
    - black: Black
    - white: White
    - blue: Blue
    - purple: Purple
    - green: Green
    - amber: Amber
    - custom: Custom color
    - gradient: Gradient (custom color to second color)
  - opacity: 40
    $name: Background opacity (%)
    $description: 0 is fully transparent, 100 is solid. Not used by "Transparent".
  - color: "#1E1E2E"
    $name: Custom color
    $description: A hex color. Used by "Custom color" and as the top of the gradient.
  - color2: "#0B3A5B"
    $name: Second color
    $description: The bottom of the gradient.
  - margin: same
    $name: Line number margin
    $options:
    - same: Same as the code
    - transparent: Transparent
    - darker: Slightly darker
    - lighter: Slightly lighter
  - currentLine: subtle
    $name: Current line
    $options:
    - subtle: Subtle highlight
    - theme: Color of the Notepad3 scheme
    - none: No highlight
  - changeHistory: false
    $name: Show the change history bar
    $description: The bar Notepad3 draws next to the line numbers for lines changed since the file was opened.
  - fontSize: 0
    $name: Font size
    $description: In points, from 6 to 40, for all the text in the code. 0 uses the sizes of the Notepad3 scheme. Zooming still works.
  - lineSpacing: 0
    $name: Extra line spacing (px)
    $description: Added to the height of every line, from 0 to 30.
  - scrollbars: thin
    $name: Scrollbars
    $options:
    - thin: Thin, over the code
    - default: Notepad3 default
    - hidden: Hidden (scroll with the mouse wheel or keyboard)
  $name: Code area
*/
// ==/WindhawkModSettings==
// clang-format on

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <uxtheme.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Constants

constexpr DWORD kDwmDarkModeOld = 19;
constexpr DWORD kDwmDarkMode = 20;
constexpr DWORD kDwmBorderColor = 34;
constexpr DWORD kDwmSystemBackdropType = 38;
constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF;
constexpr COLORREF kDwmColorNone = 0xFFFFFFFE;

constexpr WCHAR kMainClass[] = L"Notepad3";

// Scintilla messages (Scintilla.h).
enum : UINT {
    SCI_GETLENGTH = 2006,
    SCI_GETCARETLINEVISIBLE = 2095,
    SCI_SETHSCROLLBAR = 2130,
    SCI_GETHSCROLLBAR = 2131,
    SCI_GETLINEENDPOSITION = 2136,
    SCI_GETFIRSTVISIBLELINE = 2152,
    SCI_GETLINECOUNT = 2154,
    SCI_POINTXFROMPOSITION = 2164,
    SCI_VISIBLEFROMDOCLINE = 2220,
    SCI_DOCLINEFROMVISIBLE = 2221,
    SCI_WRAPCOUNT = 2235,
    SCI_GETMARGINWIDTHN = 2243,
    SCI_GETMARGINBACKN = 2251,
    SCI_GETMARGINS = 2253,
    SCI_GETWRAPMODE = 2269,
    SCI_SETSCROLLWIDTH = 2274,
    SCI_GETSCROLLWIDTH = 2275,
    SCI_GETENDATLASTLINE = 2278,
    SCI_SETVSCROLLBAR = 2280,
    SCI_GETVSCROLLBAR = 2281,
    SCI_LINESONSCREEN = 2370,
    SCI_SETXOFFSET = 2397,
    SCI_GETXOFFSET = 2398,
    SCI_STYLEGETFORE = 2481,
    SCI_STYLEGETBACK = 2482,
    SCI_SETEXTRAASCENT = 2525,
    SCI_GETEXTRAASCENT = 2526,
    SCI_SETEXTRADESCENT = 2527,
    SCI_GETEXTRADESCENT = 2528,
    SCI_SETFIRSTVISIBLELINE = 2613,
    SCI_STYLESETSIZEFRACTIONAL = 2061,
    SCI_STYLEGETSIZEFRACTIONAL = 2062,
    SCI_SETTECHNOLOGY = 2630,
    SCI_GETTECHNOLOGY = 2631,
    SCI_GETELEMENTCOLOUR = 2754,
    SCI_MARKERDEFINE = 2040,
    SCI_MARKERSYMBOLDEFINED = 2529,
};
constexpr int kStyleDefault = 32;
constexpr int kStyleLineNumber = 33;
constexpr int kStyleIndentGuide = 37;
constexpr int kElementCaretLineBack = 50;
constexpr int kTechnologyDirectWrite = 1;
// The change history markers (SC_MARKNUM_HISTORY_*), and the symbol that hides
// them.
constexpr int kMarkerHistoryFirst = 21;
constexpr int kMarkerHistoryCount = 4;
constexpr int kMarkEmpty = 5;

// Undocumented messages that draw the menu bar.
constexpr UINT WM_UAHDRAWMENU = 0x0091;
constexpr UINT WM_UAHDRAWMENUITEM = 0x0092;
struct UahMenu {
    HMENU hmenu;
    HDC hdc;
    DWORD dwFlags;
};
struct UahDrawMenuItem {
    DRAWITEMSTRUCT dis;
    UahMenu um;
    // More fields follow.
};

// ---------------------------------------------------------------------------
// Settings

enum class Material { None, Mica, MicaAlt, Acrylic };
enum class Theme { Auto, Dark, Light };
enum class CodeBackground { Transparent, Theme, Solid, Gradient };
enum class MarginBackground { Same, Transparent, Darker, Lighter };
enum class CurrentLine { Subtle, Theme, None };
enum class Scrollbars { Default, Thin, Hidden };
enum class Border { Default, Accent, None };

struct Settings {
    Material material;
    Theme theme;
    int shade;
    bool keepActive;
    bool transparentBars;
    bool hideEditBorder;
    Border border;
    bool customAccent;
    COLORREF accent;
    bool hideTitle;
    bool hideIcon;

    CodeBackground codeBackground;
    float codeOpacity;
    COLORREF codeColor;
    COLORREF codeColor2;
    MarginBackground margin;
    CurrentLine currentLine;
    bool changeHistory;
    int lineSpacing;
    int codeFontSize;  // 0: the scheme's sizes.
    Scrollbars scrollbars;
} g_settings;

bool ParseHexColor(PCWSTR text, COLORREF* color) {
    while (*text == L' ' || *text == L'#') {
        text++;
    }
    PWSTR end;
    unsigned long value = wcstoul(text, &end, 16);
    if (end - text != 6) {
        return false;
    }
    *color = RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
    return true;
}

template <typename T>
T EnumSetting(PCWSTR name,
              std::initializer_list<std::pair<PCWSTR, T>> values,
              T defaultValue) {
    auto value = WindhawkUtils::StringSetting::make(name);
    for (const auto& [text, result] : values) {
        if (wcscmp(value, text) == 0) {
            return result;
        }
    }
    return defaultValue;
}

void LoadSettings() {
    Settings s{};

    s.material = EnumSetting<Material>(L"window.material",
                                       {{L"none", Material::None},
                                        {L"micaAlt", Material::MicaAlt},
                                        {L"acrylic", Material::Acrylic}},
                                       Material::Mica);
    s.theme = EnumSetting<Theme>(
        L"window.theme", {{L"dark", Theme::Dark}, {L"light", Theme::Light}},
        Theme::Auto);
    s.shade = std::clamp(Wh_GetIntSetting(L"window.shade"), -100, 100);
    s.keepActive = Wh_GetIntSetting(L"window.keepActive");
    s.transparentBars =
        EnumSetting<bool>(L"window.bars", {{L"solid", false}}, true);
    s.hideEditBorder =
        EnumSetting<bool>(L"window.editBorder", {{L"default", false}}, true);
    s.border = EnumSetting<Border>(
        L"window.border",
        {{L"accent", Border::Accent}, {L"none", Border::None}},
        Border::Default);
    s.customAccent = ParseHexColor(
        WindhawkUtils::StringSetting::make(L"window.accent"), &s.accent);
    s.hideTitle = Wh_GetIntSetting(L"window.hideTitle");
    s.hideIcon = Wh_GetIntSetting(L"window.hideIcon");

    s.codeOpacity =
        std::clamp(Wh_GetIntSetting(L"code.opacity"), 0, 100) / 100.f;
    s.codeColor = RGB(0x1E, 0x1E, 0x2E);
    s.codeColor2 = RGB(0x0B, 0x3A, 0x5B);
    ParseHexColor(WindhawkUtils::StringSetting::make(L"code.color"),
                  &s.codeColor);
    ParseHexColor(WindhawkUtils::StringSetting::make(L"code.color2"),
                  &s.codeColor2);
    s.codeBackground = EnumSetting<CodeBackground>(
        L"code.background",
        {{L"theme", CodeBackground::Theme},
         {L"black", CodeBackground::Solid},
         {L"white", CodeBackground::Solid},
         {L"blue", CodeBackground::Solid},
         {L"purple", CodeBackground::Solid},
         {L"green", CodeBackground::Solid},
         {L"amber", CodeBackground::Solid},
         {L"custom", CodeBackground::Solid},
         {L"gradient", CodeBackground::Gradient}},
        CodeBackground::Transparent);
    s.codeColor = EnumSetting<COLORREF>(L"code.background",
                                        {{L"black", RGB(0, 0, 0)},
                                         {L"white", RGB(255, 255, 255)},
                                         {L"blue", RGB(0x0A, 0x3A, 0x82)},
                                         {L"purple", RGB(0x4A, 0x1E, 0x8A)},
                                         {L"green", RGB(0x0B, 0x55, 0x3A)},
                                         {L"amber", RGB(0x7A, 0x48, 0x0A)}},
                                        s.codeColor);
    s.margin = EnumSetting<MarginBackground>(
        L"code.margin",
        {{L"transparent", MarginBackground::Transparent},
         {L"darker", MarginBackground::Darker},
         {L"lighter", MarginBackground::Lighter}},
        MarginBackground::Same);
    s.currentLine = EnumSetting<CurrentLine>(
        L"code.currentLine",
        {{L"theme", CurrentLine::Theme}, {L"none", CurrentLine::None}},
        CurrentLine::Subtle);
    s.changeHistory = Wh_GetIntSetting(L"code.changeHistory");
    s.lineSpacing = std::clamp(Wh_GetIntSetting(L"code.lineSpacing"), 0, 30);
    s.codeFontSize = Wh_GetIntSetting(L"code.fontSize");
    s.codeFontSize = s.codeFontSize <= 0 ? 0 : std::clamp(s.codeFontSize, 6, 40);
    s.scrollbars = EnumSetting<Scrollbars>(L"code.scrollbars",
                                           {{L"default", Scrollbars::Default},
                                            {L"hidden", Scrollbars::Hidden}},
                                           Scrollbars::Thin);

    g_settings = s;
}

// ---------------------------------------------------------------------------
// State. Everything below is only used on the UI thread of Notepad3, except
// for g_mainWnd, which the Wh_Mod* functions read.

struct Editor {
    bool seen = false;  // The original values below are known.
    bool alphaTarget = false;
    ID2D1RenderTarget* target = nullptr;  // For comparing only, not owned.
    int technology = 0;
    bool vScroll = true;
    bool hScroll = true;
    int extraAscent = 0;
    int extraDescent = 0;
    bool spacingSet = false;
    // Thin scrollbars.
    int hot = 0;       // 0: none, 1: vertical, 2: horizontal.
    int dragging = 0;  // Same values.
    int dragOffset = 0;
    LRESULT measuredLine = -1;  // What UpdateScrollWidth ran for.
    LRESULT measuredLength = -1;
    // The sizes of the styles before the mod changed them, in hundredths of a
    // point.
    bool fontSizeSet = false;
    int appliedFontSize = 0;  // The size the mod set last.
    int appFontSizes[256]{};
    // The change history symbols before the mod hid them.
    bool historyHidden = false;
    int appHistorySymbols[kMarkerHistoryCount]{};
};

HWND volatile g_mainWnd;
DWORD g_uiThread;
bool g_active;  // The main window is set up and the mod isn't unloading.
bool g_glass;   // The window material is on.
std::map<HWND, Editor> g_editors;
HWND g_editFrame;  // The list view that Notepad3 draws a border with.

// Notepad3's own dark mode, from what it sets on its window.
bool g_appDark;
bool g_appDarkKnown;
bool g_settingDwm;  // The mod itself calls DwmSetWindowAttribute.

UINT g_controlMsg;

enum ControlCommand : WPARAM { kAttach = 1, kRefresh, kDetach };

bool OnUiThread() {
    return g_active && GetCurrentThreadId() == g_uiThread;
}

int Dp(HWND hwnd, int value) {
    return MulDiv(value, GetDpiForWindow(hwnd), 96);
}

bool IsClass(HWND hwnd, PCWSTR name) {
    WCHAR cls[64];
    return GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, name) == 0;
}

bool IsAppDark() {
    return g_appDark;
}

bool IsDarkWindow() {
    if (g_settings.material == Material::None ||
        g_settings.theme == Theme::Auto) {
        return IsAppDark();
    }
    return g_settings.theme == Theme::Dark;
}

HRESULT SetDwmAttribute(HWND hwnd, DWORD attribute, const void* value,
                        DWORD size) {
    g_settingDwm = true;
    HRESULT hr = DwmSetWindowAttribute(hwnd, attribute, value, size);
    g_settingDwm = false;
    return hr;
}

// The colors Notepad3 fills its bars with in dark mode. They can be changed
// in the [Settings2] section of Notepad3.ini.
std::vector<COLORREF> g_darkKeys;

void LoadDarkKeys() {
    g_darkKeys = {RGB(0x1F, 0x1F, 0x1F), RGB(0x33, 0x33, 0x33)};

    WCHAR exe[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe))) {
        return;
    }
    std::wstring dir = exe;
    dir.resize(dir.find_last_of(L'\\') + 1);
    std::wstring ini = dir + L"Notepad3.ini";

    // The ini file next to Notepad3 can point to another one.
    WCHAR redirect[MAX_PATH];
    if (GetPrivateProfileStringW(L"Notepad3", L"Notepad3.ini", L"", redirect,
                                 ARRAYSIZE(redirect), ini.c_str())) {
        WCHAR expanded[MAX_PATH];
        if (ExpandEnvironmentStringsW(redirect, expanded,
                                      ARRAYSIZE(expanded))) {
            bool absolute = expanded[0] == L'\\' ||
                            (expanded[0] && expanded[1] == L':');
            ini = absolute ? std::wstring(expanded) : dir + expanded;
        }
    }

    for (PCWSTR key : {L"DarkModeBkgColor", L"DarkModeBtnFaceColor"}) {
        WCHAR text[32];
        if (!GetPrivateProfileStringW(L"Settings2", key, L"", text,
                                      ARRAYSIZE(text), ini.c_str())) {
            continue;
        }
        PWSTR end;
        unsigned long value = wcstoul(text, &end, 0);
        if (end == text) {
            continue;
        }
        // Whether it's stored as RGB or as a COLORREF isn't known, so both.
        g_darkKeys.push_back(value & 0xFFFFFF);
        g_darkKeys.push_back(
            RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF));
    }
}

// ---------------------------------------------------------------------------
// Colors. Straight (not premultiplied) alpha, like Direct2D colors.

using Color = D2D1_COLOR_F;

Color MakeColor(COLORREF c, float a = 1.f) {
    return {GetRValue(c) / 255.f, GetGValue(c) / 255.f, GetBValue(c) / 255.f,
            a};
}

Color Over(const Color& top, const Color& bottom) {
    float a = top.a + bottom.a * (1 - top.a);
    if (a <= 0) {
        return {0, 0, 0, 0};
    }
    auto mix = [&](float t, float b) {
        return (t * top.a + b * bottom.a * (1 - top.a)) / a;
    };
    return {mix(top.r, bottom.r), mix(top.g, bottom.g), mix(top.b, bottom.b),
            a};
}

COLORREF ToColorRef(const Color& c) {
    return RGB(lroundf(c.r * 255), lroundf(c.g * 255), lroundf(c.b * 255));
}

// A premultiplied 32-bit pixel. Never fully zero: an alpha of 1 can't be seen,
// and tells the mod's pixels apart from black ones drawn by GDI (alpha 0).
DWORD ToPixel(const Color& c) {
    DWORD a = std::clamp(lroundf(c.a * 255), 1L, 255L);
    auto channel = [&](float v) { return (DWORD)lroundf(v * c.a * 255); };
    return a << 24 | channel(c.r) << 16 | channel(c.g) << 8 | channel(c.b);
}

// The background of everything that isn't code.
Color ChromeColor() {
    if (!g_glass) {
        return MakeColor(IsAppDark() ? g_darkKeys[0]
                                     : GetSysColor(COLOR_3DFACE));
    }
    float amount = std::abs(g_settings.shade) / 100.f;
    return g_settings.shade < 0 ? Color{0, 0, 0, amount * 0.85f}
                                : Color{1, 1, 1, amount * 0.6f};
}

COLORREF AccentColor(bool dark) {
    if (g_settings.customAccent) {
        return g_settings.accent;
    }
    // Eight RGBA colors, from the lightest to the darkest shade.
    BYTE palette[32];
    DWORD size = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                     L"Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                     &size) == ERROR_SUCCESS &&
        size == sizeof(palette)) {
        const BYTE* c = palette + (dark ? 1 : 4) * 4;
        return RGB(c[0], c[1], c[2]);
    }
    return dark ? RGB(0x4C, 0xC2, 0xFF) : RGB(0x00, 0x5F, 0xB8);
}

// ---------------------------------------------------------------------------
// GDI helpers

struct MemoryBitmap {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ old = nullptr;
    DWORD* bits = nullptr;
    int width = 0;
    int height = 0;

    MemoryBitmap(HDC reference, int w, int h) : width(w), height(h) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        dc = CreateCompatibleDC(reference);
        bitmap = CreateDIBSection(reference, &bi, DIB_RGB_COLORS, (void**)&bits,
                                  nullptr, 0);
        if (dc && bitmap) {
            old = SelectObject(dc, bitmap);
        }
    }
    ~MemoryBitmap() {
        if (old) {
            SelectObject(dc, old);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (dc) {
            DeleteDC(dc);
        }
    }
    MemoryBitmap(const MemoryBitmap&) = delete;
    MemoryBitmap& operator=(const MemoryBitmap&) = delete;

    explicit operator bool() const { return old != nullptr; }
};

// Fills with a pixel value including its alpha, which FillRect can't do.
void FillPixels(HDC hdc, const RECT& rc, DWORD pixel) {
    if (IsRectEmpty(&rc)) {
        return;
    }
    MemoryBitmap source(hdc, 1, 1);
    if (source) {
        *source.bits = pixel;
        StretchBlt(hdc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                   source.dc, 0, 0, 1, 1, SRCCOPY);
    }
}

// GDI leaves the alpha at 0, which the window material shows through. Makes
// everything in the rectangle opaque, except for pixels in one of the key
// colors, which get the given pixel value.
void KeyPixels(HDC hdc,
               const RECT& rc,
               const std::vector<COLORREF>& keys,
               DWORD replacement) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384) {
        return;
    }

    MemoryBitmap buffer(hdc, width, height);
    if (!buffer || !BitBlt(buffer.dc, 0, 0, width, height, hdc, rc.left, rc.top,
                           SRCCOPY)) {
        return;
    }
    GdiFlush();

    std::vector<DWORD> keyPixels;
    for (COLORREF key : keys) {
        keyPixels.push_back(GetRValue(key) << 16 | GetGValue(key) << 8 |
                            GetBValue(key));
    }
    auto convert = [&](DWORD pixel) {
        if (pixel == replacement) {
            return pixel;  // Not painted since the last time.
        }
        DWORD rgb = pixel & 0xFFFFFF;
        return std::find(keyPixels.begin(), keyPixels.end(), rgb) !=
                       keyPixels.end()
                   ? replacement
                   : rgb | 0xFF000000;
    };

    DWORD last = buffer.bits[0];
    DWORD lastResult = convert(last);
    for (DWORD *p = buffer.bits, *end = p + (size_t)width * height; p < end;
         p++) {
        if (*p != last) {
            last = *p;
            lastResult = convert(last);
        }
        *p = lastResult;
    }

    BitBlt(hdc, rc.left, rc.top, width, height, buffer.dc, 0, 0, SRCCOPY);
}

// ---------------------------------------------------------------------------
// Direct2D resources of the mod itself

template <typename T>
void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

ID2D1Factory* g_d2dFactory;
IDWriteFactory* g_dwriteFactory;

bool EnsureFactories() {
    if (!g_d2dFactory) {
        // Scintilla uses a multithreaded factory too. The type has to be the
        // same for HookDirect2D.
        HRESULT hr =
            D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                              __uuidof(ID2D1Factory), nullptr,
                              (void**)&g_d2dFactory);
        if (FAILED(hr)) {
            return false;
        }
    }
    return g_dwriteFactory ||
           SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                         __uuidof(IDWriteFactory),
                                         (IUnknown**)&g_dwriteFactory));
}
// ---------------------------------------------------------------------------
// Code area: the background fills of Scintilla are replaced while it paints

struct EditorPaint {
    HWND hwnd;
    Editor* editor;
    float marginsWidth;
    float height;
    COLORREF textBack;   // The default background of the theme.
    COLORREF textBack2;  // The default background of the language.
    COLORREF guideBack;
    std::vector<COLORREF> marginBacks;
    bool lineVisible;
    COLORREF lineBack;
    Color code;
    Color codeBottom;  // Differs from code for a gradient.
    Color margin;
    Color marginBottom;
    Color line;
    bool gradient;
    ID2D1LinearGradientBrush* codeBrush;
    ID2D1LinearGradientBrush* marginBrush;
};

EditorPaint* g_editorPaint;

constexpr int kVtblFactoryCreateHwndRenderTarget = 14;
constexpr int kVtblTargetCreateCompatible = 12;
constexpr int kVtblTargetFillRectangle = 17;
constexpr int kVtblTargetSetTextAntialiasMode = 34;
constexpr int kVtblTargetEndDraw = 49;

using CreateHwndRenderTarget_t = HRESULT(STDMETHODCALLTYPE*)(
    ID2D1Factory*,
    const D2D1_RENDER_TARGET_PROPERTIES*,
    const D2D1_HWND_RENDER_TARGET_PROPERTIES*,
    ID2D1HwndRenderTarget**);
CreateHwndRenderTarget_t CreateHwndRenderTarget_Original;

using CreateCompatible_t =
    HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                const D2D1_SIZE_F*,
                                const D2D1_SIZE_U*,
                                const D2D1_PIXEL_FORMAT*,
                                D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS,
                                ID2D1BitmapRenderTarget**);
CreateCompatible_t CreateCompatible_Original;

// One for window targets and one for bitmap targets: the two classes may or may
// not share the function.
using FillRectangle_t = void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                                 const D2D1_RECT_F*,
                                                 ID2D1Brush*);
FillRectangle_t FillRectangle_Original[2];

using SetTextAntialiasMode_t =
    void(STDMETHODCALLTYPE*)(ID2D1RenderTarget*, D2D1_TEXT_ANTIALIAS_MODE);
SetTextAntialiasMode_t SetTextAntialiasMode_Original;

using EndDraw_t = HRESULT(STDMETHODCALLTYPE*)(ID2D1RenderTarget*,
                                              D2D1_TAG*,
                                              D2D1_TAG*);
EndDraw_t EndDraw_Original;

HRESULT STDMETHODCALLTYPE CreateHwndRenderTarget_Hook(
    ID2D1Factory* self,
    const D2D1_RENDER_TARGET_PROPERTIES* properties,
    const D2D1_HWND_RENDER_TARGET_PROPERTIES* hwndProperties,
    ID2D1HwndRenderTarget** result) {
    if (!OnUiThread() || !g_editorPaint || !properties || !hwndProperties ||
        hwndProperties->hwnd != g_editorPaint->hwnd) {
        return CreateHwndRenderTarget_Original(self, properties, hwndProperties,
                                               result);
    }

    Editor* editor = g_editorPaint->editor;
    editor->target = nullptr;
    editor->alphaTarget = false;

    HRESULT hr = E_FAIL;
    if (g_glass) {
        D2D1_RENDER_TARGET_PROPERTIES alphaProperties = *properties;
        alphaProperties.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM,
                                       D2D1_ALPHA_MODE_PREMULTIPLIED};
        hr = CreateHwndRenderTarget_Original(self, &alphaProperties,
                                             hwndProperties, result);
        editor->alphaTarget = SUCCEEDED(hr);
    }
    if (FAILED(hr)) {
        hr = CreateHwndRenderTarget_Original(self, properties, hwndProperties,
                                             result);
    }
    if (SUCCEEDED(hr)) {
        editor->target = *result;
    }
    Wh_Log(L"Editor render target: %08X, alpha: %d", hr, editor->alphaTarget);
    return hr;
}

HRESULT STDMETHODCALLTYPE
CreateCompatible_Hook(ID2D1RenderTarget* self,
                      const D2D1_SIZE_F* size,
                      const D2D1_SIZE_U* pixelSize,
                      const D2D1_PIXEL_FORMAT* format,
                      D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS options,
                      ID2D1BitmapRenderTarget** result) {
    if (OnUiThread() && g_editorPaint && g_editorPaint->editor->alphaTarget &&
        format) {
        D2D1_PIXEL_FORMAT alphaFormat = *format;
        alphaFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
        HRESULT hr = CreateCompatible_Original(self, size, pixelSize,
                                               &alphaFormat, options, result);
        if (SUCCEEDED(hr)) {
            return hr;
        }
    }
    return CreateCompatible_Original(self, size, pixelSize, format, options,
                                     result);
}

// Unlike a fill, this also replaces what's below, alpha included.
void ReplaceFill(ID2D1RenderTarget* target,
                 const D2D1_RECT_F& rect,
                 const Color& color) {
    target->PushAxisAlignedClip(rect, D2D1_ANTIALIAS_MODE_ALIASED);
    target->Clear(color);
    target->PopAxisAlignedClip();
}

void FillEditorBackground(ID2D1RenderTarget* target,
                          const D2D1_RECT_F& rect,
                          bool inMargin) {
    EditorPaint& paint = *g_editorPaint;
    const Color& top = inMargin ? paint.margin : paint.code;
    if (!paint.gradient) {
        ReplaceFill(target, rect, top);
        return;
    }

    const Color& bottom = inMargin ? paint.marginBottom : paint.codeBottom;
    auto& brush = inMargin ? paint.marginBrush : paint.codeBrush;
    if (!brush) {
        D2D1_GRADIENT_STOP stops[] = {{0, top}, {1, bottom}};
        ID2D1GradientStopCollection* collection = nullptr;
        if (SUCCEEDED(target->CreateGradientStopCollection(
                stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
                &collection))) {
            target->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties({0, 0}, {0, paint.height}),
                D2D1::BrushProperties(), collection, &brush);
            collection->Release();
        }
    }
    ReplaceFill(target, rect, brush ? Color{0, 0, 0, 0} : top);
    if (brush) {
        FillRectangle_Original[0](target, &rect, brush);
    }
}

// Returns true if the fill was replaced.
bool OnEditorFill(ID2D1RenderTarget* target,
                  const D2D1_RECT_F& rect,
                  ID2D1Brush* brush) {
    EditorPaint& paint = *g_editorPaint;
    bool onWindow = target == paint.editor->target;
    bool inMargin = onWindow && rect.right <= paint.marginsWidth + 0.5f;

    ID2D1SolidColorBrush* solid = nullptr;
    if (FAILED(brush->QueryInterface(__uuidof(ID2D1SolidColorBrush),
                                     (void**)&solid))) {
        // A pattern. The only one in the margins is the fold margin's.
        if (inMargin) {
            FillEditorBackground(target, rect, true);
        }
        return inMargin;
    }
    Color color = solid->GetColor();
    solid->Release();
    COLORREF rgb = ToColorRef(color);
    if (color.a < 1) {
        // Notepad3 draws the current line translucent, over the text.
        if (!onWindow || inMargin || !paint.lineVisible ||
            rgb != paint.lineBack ||
            g_settings.currentLine == CurrentLine::Theme) {
            return false;
        }
        if (g_settings.currentLine == CurrentLine::Subtle) {
            ID2D1SolidColorBrush* line = nullptr;
            if (SUCCEEDED(target->CreateSolidColorBrush(paint.line, &line))) {
                FillRectangle_Original[0](target, &rect, line);
                line->Release();
            }
        }
        return true;
    }
    bool isTextBack = rgb == paint.textBack || rgb == paint.textBack2;

    if (!onWindow) {
        // The bitmaps of the indent guides: only keep the dots.
        if (rgb == paint.guideBack || isTextBack) {
            ReplaceFill(target, rect, {0, 0, 0, 0});
            return true;
        }
        return false;
    }

    if (inMargin) {
        if (isTextBack ||
            std::find(paint.marginBacks.begin(), paint.marginBacks.end(),
                      rgb) != paint.marginBacks.end()) {
            FillEditorBackground(target, rect, true);
            return true;
        }
        return false;
    }

    if (isTextBack) {
        FillEditorBackground(target, rect, false);
        return true;
    }

    if (paint.lineVisible && rgb == paint.lineBack &&
        g_settings.currentLine != CurrentLine::Theme) {
        FillEditorBackground(target, rect, false);
        if (g_settings.currentLine == CurrentLine::Subtle) {
            ID2D1SolidColorBrush* line = nullptr;
            if (SUCCEEDED(target->CreateSolidColorBrush(paint.line, &line))) {
                FillRectangle_Original[0](target, &rect, line);
                line->Release();
            }
        }
        return true;
    }
    return false;
}

template <int kIndex>
void STDMETHODCALLTYPE FillRectangle_Hook(ID2D1RenderTarget* self,
                                          const D2D1_RECT_F* rect,
                                          ID2D1Brush* brush) {
    if (OnUiThread() && g_editorPaint && g_editorPaint->editor->target &&
        rect && brush && OnEditorFill(self, *rect, brush)) {
        return;
    }
    FillRectangle_Original[kIndex](self, rect, brush);
}

void STDMETHODCALLTYPE
SetTextAntialiasMode_Hook(ID2D1RenderTarget* self,
                          D2D1_TEXT_ANTIALIAS_MODE mode) {
    // ClearType needs an opaque background.
    if (OnUiThread() && g_editorPaint && g_editorPaint->editor->alphaTarget &&
        mode != D2D1_TEXT_ANTIALIAS_MODE_ALIASED) {
        mode = D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE;
    }
    SetTextAntialiasMode_Original(self, mode);
}

void DrawThinScrollbars(ID2D1RenderTarget* target);

HRESULT STDMETHODCALLTYPE EndDraw_Hook(ID2D1RenderTarget* self,
                                       D2D1_TAG* tag1,
                                       D2D1_TAG* tag2) {
    if (OnUiThread() && g_editorPaint &&
        self == g_editorPaint->editor->target) {
        DrawThinScrollbars(self);
    }
    return EndDraw_Original(self, tag1, tag2);
}

// Hooks the functions that a window and a bitmap render target use. Their
// addresses are read from temporary objects.
void HookDirect2D() {
    static bool hooked;
    if (hooked || !EnsureFactories()) {
        return;
    }

    HWND temp = CreateWindowExW(0, L"Static", nullptr, WS_POPUP, 0, 0, 8, 8,
                                nullptr, nullptr, nullptr, nullptr);
    ID2D1HwndRenderTarget* hwndTarget = nullptr;
    ID2D1BitmapRenderTarget* bitmapTarget = nullptr;
    if (temp &&
        SUCCEEDED(g_d2dFactory->CreateHwndRenderTarget(
            D2D1::RenderTargetProperties(),
            D2D1::HwndRenderTargetProperties(temp, D2D1::SizeU(8, 8)),
            &hwndTarget)) &&
        SUCCEEDED(hwndTarget->CreateCompatibleRenderTarget(&bitmapTarget))) {
        void** factoryVtbl = *(void***)g_d2dFactory;
        void** windowVtbl = *(void***)hwndTarget;
        void** bitmapVtbl = *(void***)bitmapTarget;

        Wh_SetFunctionHook(factoryVtbl[kVtblFactoryCreateHwndRenderTarget],
                           (void*)CreateHwndRenderTarget_Hook,
                           (void**)&CreateHwndRenderTarget_Original);
        Wh_SetFunctionHook(windowVtbl[kVtblTargetCreateCompatible],
                           (void*)CreateCompatible_Hook,
                           (void**)&CreateCompatible_Original);
        Wh_SetFunctionHook(windowVtbl[kVtblTargetFillRectangle],
                           (void*)FillRectangle_Hook<0>,
                           (void**)&FillRectangle_Original[0]);
        if (bitmapVtbl[kVtblTargetFillRectangle] !=
            windowVtbl[kVtblTargetFillRectangle]) {
            Wh_SetFunctionHook(bitmapVtbl[kVtblTargetFillRectangle],
                               (void*)FillRectangle_Hook<1>,
                               (void**)&FillRectangle_Original[1]);
        }
        Wh_SetFunctionHook(windowVtbl[kVtblTargetSetTextAntialiasMode],
                           (void*)SetTextAntialiasMode_Hook,
                           (void**)&SetTextAntialiasMode_Original);
        Wh_SetFunctionHook(windowVtbl[kVtblTargetEndDraw], (void*)EndDraw_Hook,
                           (void**)&EndDraw_Original);
        hooked = Wh_ApplyHookOperations();
    }
    Wh_Log(L"Direct2D hooks: %d", hooked);

    SafeRelease(bitmapTarget);
    SafeRelease(hwndTarget);
    if (temp) {
        DestroyWindow(temp);
    }
}

int EditorMarginsWidth(HWND hwnd) {
    int width = 0;
    int count = (int)SendMessageW(hwnd, SCI_GETMARGINS, 0, 0);
    for (int i = 0; i < count; i++) {
        width += (int)SendMessageW(hwnd, SCI_GETMARGINWIDTHN, i, 0);
    }
    return width;
}

void PrepareEditorPaint(HWND hwnd, Editor* editor, EditorPaint* paint) {
    auto styleBack = [&](int style) {
        return (COLORREF)SendMessageW(hwnd, SCI_STYLEGETBACK, style, 0);
    };

    RECT rc;
    GetClientRect(hwnd, &rc);
    paint->hwnd = hwnd;
    paint->editor = editor;
    paint->height = (float)rc.bottom;
    paint->marginsWidth = (float)EditorMarginsWidth(hwnd);
    paint->textBack = styleBack(kStyleDefault);
    paint->textBack2 = styleBack(0);
    paint->guideBack = styleBack(kStyleIndentGuide);
    paint->marginBacks.push_back(styleBack(kStyleLineNumber));
    int margins = (int)SendMessageW(hwnd, SCI_GETMARGINS, 0, 0);
    for (int i = 0; i < margins; i++) {
        paint->marginBacks.push_back(
            (COLORREF)SendMessageW(hwnd, SCI_GETMARGINBACKN, i, 0));
    }
    paint->lineVisible = SendMessageW(hwnd, SCI_GETCARETLINEVISIBLE, 0, 0);
    paint->lineBack = (COLORREF)SendMessageW(hwnd, SCI_GETELEMENTCOLOUR,
                                             kElementCaretLineBack, 0) &
                      0xFFFFFF;

    COLORREF fore =
        (COLORREF)SendMessageW(hwnd, SCI_STYLEGETFORE, kStyleDefault, 0);
    paint->line = MakeColor(fore, 0.07f);

    // Without a window material there's nothing to see through, so the tints
    // are put on the color of the theme.
    Color base = g_glass ? ChromeColor() : MakeColor(paint->textBack);
    float opacity = g_settings.codeOpacity;
    paint->code = paint->codeBottom = base;
    switch (g_settings.codeBackground) {
        case CodeBackground::Transparent:
            break;
        case CodeBackground::Theme:
            paint->code = paint->codeBottom =
                Over(MakeColor(paint->textBack, opacity), base);
            break;
        case CodeBackground::Solid:
            paint->code = paint->codeBottom =
                Over(MakeColor(g_settings.codeColor, opacity), base);
            break;
        case CodeBackground::Gradient:
            paint->gradient = true;
            paint->code = Over(MakeColor(g_settings.codeColor, opacity), base);
            paint->codeBottom =
                Over(MakeColor(g_settings.codeColor2, opacity), base);
            break;
    }

    Color overlay{};
    switch (g_settings.margin) {
        case MarginBackground::Same:
            break;
        case MarginBackground::Transparent:
            paint->margin = paint->marginBottom = base;
            return;
        case MarginBackground::Darker:
            overlay = {0, 0, 0, 0.18f};
            break;
        case MarginBackground::Lighter:
            overlay = {1, 1, 1, 0.06f};
            break;
    }
    paint->margin = Over(overlay, paint->code);
    paint->marginBottom = Over(overlay, paint->codeBottom);
}

// Scintilla keeps its render target, so switch the technology back and forth
// to make it create a new one.
void RecreateEditorTarget(HWND hwnd, Editor* editor, int technology) {
    editor->target = nullptr;
    editor->alphaTarget = false;
    SendMessageW(hwnd, SCI_SETTECHNOLOGY, 0, 0);
    if (technology) {
        SendMessageW(hwnd, SCI_SETTECHNOLOGY, technology, 0);
    }
}

void ApplyEditorSettings(HWND hwnd, Editor* editor) {
    if (!editor->seen) {
        editor->seen = true;
        editor->technology = (int)SendMessageW(hwnd, SCI_GETTECHNOLOGY, 0, 0);
        editor->vScroll = SendMessageW(hwnd, SCI_GETVSCROLLBAR, 0, 0);
        editor->hScroll = SendMessageW(hwnd, SCI_GETHSCROLLBAR, 0, 0);
        editor->extraAscent = (int)SendMessageW(hwnd, SCI_GETEXTRAASCENT, 0, 0);
        editor->extraDescent =
            (int)SendMessageW(hwnd, SCI_GETEXTRADESCENT, 0, 0);
    }

    bool native = g_settings.scrollbars == Scrollbars::Default;
    SendMessageW(hwnd, SCI_SETVSCROLLBAR, native && editor->vScroll, 0);
    SendMessageW(hwnd, SCI_SETHSCROLLBAR, native && editor->hScroll, 0);

    if (g_settings.lineSpacing || editor->spacingSet) {
        int above = g_settings.lineSpacing / 2;
        int below = g_settings.lineSpacing - above;
        SendMessageW(hwnd, SCI_SETEXTRAASCENT, editor->extraAscent + above, 0);
        SendMessageW(hwnd, SCI_SETEXTRADESCENT, editor->extraDescent + below,
                     0);
        editor->spacingSet = g_settings.lineSpacing != 0;
    }

    RecreateEditorTarget(hwnd, editor, kTechnologyDirectWrite);
    InvalidateRect(hwnd, nullptr, FALSE);
}

// Notepad3 sets the styles again when the scheme changes, so this runs
// before every paint. The default style and style 0 tell if it did.
void ApplyCodeFontSize(HWND hwnd, Editor* editor) {
    int size = g_settings.codeFontSize * 100;
    if (!size) {
        if (editor->fontSizeSet) {
            editor->fontSizeSet = false;
            for (int style = 0; style < 256; style++) {
                SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style,
                             editor->appFontSizes[style]);
            }
        }
        return;
    }
    if (SendMessageW(hwnd, SCI_STYLEGETSIZEFRACTIONAL, kStyleDefault, 0) ==
            size &&
        SendMessageW(hwnd, SCI_STYLEGETSIZEFRACTIONAL, 0, 0) == size) {
        return;
    }
    for (int style = 0; style < 256; style++) {
        int current =
            (int)SendMessageW(hwnd, SCI_STYLEGETSIZEFRACTIONAL, style, 0);
        // A style that still has the size set before is the mod's, not
        // Notepad3's: keep the size saved for it.
        if (!editor->fontSizeSet || current != editor->appliedFontSize) {
            editor->appFontSizes[style] = current;
        }
        if (current != size) {
            SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style, size);
        }
    }
    editor->fontSizeSet = true;
    editor->appliedFontSize = size;
}

void RestoreChangeHistory(HWND hwnd, Editor* editor) {
    if (!editor->historyHidden) {
        return;
    }
    editor->historyHidden = false;
    for (int i = 0; i < kMarkerHistoryCount; i++) {
        SendMessageW(hwnd, SCI_MARKERDEFINE, kMarkerHistoryFirst + i,
                     editor->appHistorySymbols[i]);
    }
}

// The bar is drawn over the margin background, which the mod replaces, so only
// its outline would be left. Like the font size, this runs before every paint,
// as Notepad3 defines the markers again when the scheme changes.
void ApplyChangeHistory(HWND hwnd, Editor* editor) {
    if (g_settings.changeHistory) {
        RestoreChangeHistory(hwnd, editor);
        return;
    }
    for (int i = 0; i < kMarkerHistoryCount; i++) {
        int marker = kMarkerHistoryFirst + i;
        int symbol =
            (int)SendMessageW(hwnd, SCI_MARKERSYMBOLDEFINED, marker, 0);
        if (symbol != kMarkEmpty) {
            editor->appHistorySymbols[i] = symbol;
            SendMessageW(hwnd, SCI_MARKERDEFINE, marker, kMarkEmpty);
        }
    }
    editor->historyHidden = true;
}

void RestoreEditor(HWND hwnd, Editor* editor) {
    if (!editor->seen) {
        return;
    }
    if (editor->fontSizeSet) {
        editor->fontSizeSet = false;
        for (int style = 0; style < 256; style++) {
            SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style,
                         editor->appFontSizes[style]);
        }
    }
    RestoreChangeHistory(hwnd, editor);
    SendMessageW(hwnd, SCI_SETVSCROLLBAR, editor->vScroll, 0);
    SendMessageW(hwnd, SCI_SETHSCROLLBAR, editor->hScroll, 0);
    if (editor->spacingSet) {
        SendMessageW(hwnd, SCI_SETEXTRAASCENT, editor->extraAscent, 0);
        SendMessageW(hwnd, SCI_SETEXTRADESCENT, editor->extraDescent, 0);
    }
    RecreateEditorTarget(hwnd, editor, editor->technology);
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------------------
// Thin scrollbars

struct ThinScrollbar {
    bool visible;
    RECT track;
    RECT thumb;
    int position;
    int maximum;
};

ThinScrollbar GetThinScrollbar(HWND hwnd, bool vertical) {
    ThinScrollbar bar{};
    RECT rc;
    GetClientRect(hwnd, &rc);
    int size = Dp(hwnd, 14);
    int page;
    if (vertical) {
        int lines = (int)SendMessageW(hwnd, SCI_GETLINECOUNT, 0, 0);
        int total =
            (int)SendMessageW(hwnd, SCI_VISIBLEFROMDOCLINE, lines - 1, 0) +
            (int)SendMessageW(hwnd, SCI_WRAPCOUNT, lines - 1, 0);
        page = (int)SendMessageW(hwnd, SCI_LINESONSCREEN, 0, 0);
        bar.maximum = SendMessageW(hwnd, SCI_GETENDATLASTLINE, 0, 0)
                          ? total - page
                          : total - 1;
        bar.position = (int)SendMessageW(hwnd, SCI_GETFIRSTVISIBLELINE, 0, 0);
        if (total <= page && !bar.position) {
            return bar;  // Everything is visible.
        }
        bar.track = {rc.right - size, 0, rc.right, rc.bottom};
    } else {
        if (SendMessageW(hwnd, SCI_GETWRAPMODE, 0, 0)) {
            return bar;
        }
        int margins = EditorMarginsWidth(hwnd);
        page = rc.right - margins;
        bar.position = (int)SendMessageW(hwnd, SCI_GETXOFFSET, 0, 0);
        bar.maximum = std::max(
            (int)SendMessageW(hwnd, SCI_GETSCROLLWIDTH, 0, 0) - page,
            bar.position);
        bar.track = {margins, rc.bottom - size, rc.right - size, rc.bottom};
    }

    int length = vertical ? bar.track.bottom - bar.track.top
                          : bar.track.right - bar.track.left;
    int minimum = Dp(hwnd, 28);
    if (bar.maximum <= 0 || page <= 0 || length < minimum * 2) {
        return bar;
    }

    int thumb = std::max(
        minimum, (int)((long long)length * page / (bar.maximum + page)));
    int offset = (int)((long long)(length - thumb) *
                       std::clamp(bar.position, 0, bar.maximum) / bar.maximum);
    bar.thumb = bar.track;
    if (vertical) {
        bar.thumb.top += offset;
        bar.thumb.bottom = bar.thumb.top + thumb;
    } else {
        bar.thumb.left += offset;
        bar.thumb.right = bar.thumb.left + thumb;
    }
    bar.visible = true;
    return bar;
}

void DrawThinScrollbars(ID2D1RenderTarget* target) {
    if (g_settings.scrollbars != Scrollbars::Thin) {
        return;
    }
    HWND hwnd = g_editorPaint->hwnd;
    Editor* editor = g_editorPaint->editor;
    COLORREF fore =
        (COLORREF)SendMessageW(hwnd, SCI_STYLEGETFORE, kStyleDefault, 0);

    for (int which = 1; which <= 2; which++) {
        bool vertical = which == 1;
        ThinScrollbar bar = GetThinScrollbar(hwnd, vertical);
        if (!bar.visible) {
            continue;
        }
        bool hot = editor->hot == which || editor->dragging == which;
        float width = (float)Dp(hwnd, hot ? 8 : 4);
        float inset = (float)Dp(hwnd, hot ? 3 : 4);
        D2D1_RECT_F rc = {(float)bar.thumb.left, (float)bar.thumb.top,
                          (float)bar.thumb.right, (float)bar.thumb.bottom};
        if (vertical) {
            rc.right -= inset;
            rc.left = rc.right - width;
            rc.top += inset;
            rc.bottom -= inset;
        } else {
            rc.bottom -= inset;
            rc.top = rc.bottom - width;
            rc.left += inset;
            rc.right -= inset;
        }
        float alpha = editor->dragging == which ? 0.6f : hot ? 0.45f : 0.28f;
        ID2D1SolidColorBrush* brush = nullptr;
        if (SUCCEEDED(target->CreateSolidColorBrush(MakeColor(fore, alpha),
                                                    &brush))) {
            target->FillRoundedRectangle(
                D2D1::RoundedRect(rc, width / 2, width / 2), brush);
            brush->Release();
        }
    }
}

// Scintilla only keeps track of the longest line while its own horizontal
// scrollbar is on.
void UpdateScrollWidth(HWND hwnd, Editor* editor) {
    LRESULT first = SendMessageW(hwnd, SCI_GETFIRSTVISIBLELINE, 0, 0);
    LRESULT length = SendMessageW(hwnd, SCI_GETLENGTH, 0, 0);
    if (SendMessageW(hwnd, SCI_GETWRAPMODE, 0, 0)) {
        editor->measuredLine = -1;
        return;
    }
    if (first == editor->measuredLine && length == editor->measuredLength) {
        return;
    }
    editor->measuredLine = first;
    editor->measuredLength = length;
    LRESULT count = SendMessageW(hwnd, SCI_LINESONSCREEN, 0, 0) + 1;
    LRESULT lines = SendMessageW(hwnd, SCI_GETLINECOUNT, 0, 0);
    int right = 0;
    for (LRESULT i = first; i < first + count; i++) {
        LRESULT line = SendMessageW(hwnd, SCI_DOCLINEFROMVISIBLE, i, 0);
        if (line >= lines) {
            break;
        }
        LRESULT end = SendMessageW(hwnd, SCI_GETLINEENDPOSITION, line, 0);
        right = std::max(
            right, (int)SendMessageW(hwnd, SCI_POINTXFROMPOSITION, 0, end));
    }
    int width = right - EditorMarginsWidth(hwnd) +
                (int)SendMessageW(hwnd, SCI_GETXOFFSET, 0, 0) + Dp(hwnd, 16);
    if (width > SendMessageW(hwnd, SCI_GETSCROLLWIDTH, 0, 0)) {
        SendMessageW(hwnd, SCI_SETSCROLLWIDTH, width, 0);
        InvalidateRect(hwnd, nullptr, FALSE);
    }
}

int ThinScrollbarAt(HWND hwnd, POINT pt) {
    if (g_settings.scrollbars == Scrollbars::Thin) {
        for (int which = 1; which <= 2; which++) {
            ThinScrollbar bar = GetThinScrollbar(hwnd, which == 1);
            if (bar.visible && PtInRect(&bar.track, pt)) {
                return which;
            }
        }
    }
    return 0;
}

void DragThinScrollbar(HWND hwnd, Editor* editor, POINT pt) {
    bool vertical = editor->dragging == 1;
    ThinScrollbar bar = GetThinScrollbar(hwnd, vertical);
    if (!bar.visible) {
        return;
    }
    int thumb = vertical ? bar.thumb.bottom - bar.thumb.top
                         : bar.thumb.right - bar.thumb.left;
    int start = vertical ? bar.track.top : bar.track.left;
    int length = (vertical ? bar.track.bottom : bar.track.right) - start - thumb;
    int offset = (vertical ? pt.y : pt.x) - editor->dragOffset - start;
    int position = length > 0
                       ? (int)((long long)std::clamp(offset, 0, length) *
                               bar.maximum / length)
                       : 0;
    SendMessageW(hwnd, vertical ? SCI_SETFIRSTVISIBLELINE : SCI_SETXOFFSET,
                 position, 0);
}

// Returns true if the message was for a scrollbar.
bool OnThinScrollbarMessage(HWND hwnd,
                            Editor* editor,
                            UINT msg,
                            LPARAM lParam) {
    POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    auto setHot = [&](int hot) {
        if (editor->hot != hot) {
            editor->hot = hot;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    };

    switch (msg) {
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            int which = ThinScrollbarAt(hwnd, pt);
            if (!which) {
                return false;
            }
            ThinScrollbar bar = GetThinScrollbar(hwnd, which == 1);
            editor->dragging = which;
            if (PtInRect(&bar.thumb, pt)) {
                editor->dragOffset =
                    which == 1 ? pt.y - bar.thumb.top : pt.x - bar.thumb.left;
            } else {
                // Center the thumb on the pointer.
                editor->dragOffset =
                    (which == 1 ? bar.thumb.bottom - bar.thumb.top
                                : bar.thumb.right - bar.thumb.left) /
                    2;
            }
            SetCapture(hwnd);
            DragThinScrollbar(hwnd, editor, pt);
            InvalidateRect(hwnd, nullptr, FALSE);
            return true;
        }
        case WM_MOUSEMOVE:
            if (editor->dragging) {
                DragThinScrollbar(hwnd, editor, pt);
                return true;
            }
            if (GetCapture() == hwnd) {
                return false;  // Selecting text.
            }
            setHot(ThinScrollbarAt(hwnd, pt));
            if (editor->hot) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&track);
            }
            return editor->hot != 0;
        case WM_LBUTTONUP:
            if (editor->dragging) {
                editor->dragging = 0;
                ReleaseCapture();
                InvalidateRect(hwnd, nullptr, FALSE);
                return true;
            }
            return false;
        case WM_CAPTURECHANGED:
            if (editor->dragging) {
                editor->dragging = 0;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return false;
        case WM_MOUSELEAVE:
            setHot(0);
            return false;
        case WM_SETCURSOR:
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            if (LOWORD(lParam) == HTCLIENT &&
                (editor->dragging || ThinScrollbarAt(hwnd, pt))) {
                SetCursor(LoadCursorW(nullptr, IDC_ARROW));
                return true;
            }
            return false;
    }
    return false;
}

LRESULT CALLBACK EditorSubclassProc(HWND hwnd,
                                    UINT msg,
                                    WPARAM wParam,
                                    LPARAM lParam,
                                    DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        g_editors.erase(hwnd);
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    auto it = g_editors.find(hwnd);
    if (!g_active || it == g_editors.end()) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    Editor* editor = &it->second;

    switch (msg) {
        case WM_PAINT: {
            if (g_editorPaint) {
                break;
            }
            if (!editor->seen || SendMessageW(hwnd, SCI_GETTECHNOLOGY, 0, 0) !=
                                     kTechnologyDirectWrite) {
                // Set up here and not when attaching, as only a view that
                // is shown needs it. Also if Notepad3 changes the technology.
                ApplyEditorSettings(hwnd, editor);
            }
            ApplyCodeFontSize(hwnd, editor);
            ApplyChangeHistory(hwnd, editor);
            if (g_settings.scrollbars != Scrollbars::Default) {
                // Notepad3 may turn its scrollbars on again.
                if (SendMessageW(hwnd, SCI_GETVSCROLLBAR, 0, 0)) {
                    editor->vScroll = true;
                    SendMessageW(hwnd, SCI_SETVSCROLLBAR, FALSE, 0);
                }
                if (SendMessageW(hwnd, SCI_GETHSCROLLBAR, 0, 0)) {
                    editor->hScroll = true;
                    SendMessageW(hwnd, SCI_SETHSCROLLBAR, FALSE, 0);
                }
            }
            if (g_settings.scrollbars == Scrollbars::Thin) {
                // The scrollbars are translucent, so what's below them has to
                // be painted again each time.
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            EditorPaint paint{};
            PrepareEditorPaint(hwnd, editor, &paint);
            g_editorPaint = &paint;
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            g_editorPaint = nullptr;
            SafeRelease(paint.codeBrush);
            SafeRelease(paint.marginBrush);
            if (g_settings.scrollbars == Scrollbars::Thin) {
                UpdateScrollWidth(hwnd, editor);
            }
            return result;
        }

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_LBUTTONUP:
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE:
        case WM_CAPTURECHANGED:
        case WM_SETCURSOR:
            if (OnThinScrollbarMessage(hwnd, editor, msg, lParam)) {
                return msg == WM_SETCURSOR ? TRUE : 0;
            }
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// The border around the code. Notepad3 draws it with a list view that has a
// client edge, behind the editor. Without the border, it's painted like the
// rest of the window.

HWND MainEditor() {
    for (auto& [hwnd, editor] : g_editors) {
        return hwnd;
    }
    return nullptr;
}

void FillEditFrame(HWND hwnd, HDC hdc, const RECT& rc) {
    if (g_glass) {
        FillPixels(hdc, rc, ToPixel(ChromeColor()));
        return;
    }
    // Nothing to see through: use the background of the code.
    COLORREF color = GetSysColor(COLOR_WINDOW);
    if (HWND editor = MainEditor()) {
        color = (COLORREF)SendMessageW(editor, SCI_STYLEGETBACK, kStyleDefault,
                                       0);
    }
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(hdc, &rc, brush);
    DeleteObject(brush);
}

LRESULT CALLBACK EditFrameSubclassProc(HWND hwnd,
                                       UINT msg,
                                       WPARAM wParam,
                                       LPARAM lParam,
                                       DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        if (g_editFrame == hwnd) {
            g_editFrame = nullptr;
        }
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    if (!g_active || !g_settings.hideEditBorder) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_NCPAINT: {
            HDC hdc = GetWindowDC(hwnd);
            RECT rc;
            if (hdc && GetWindowRect(hwnd, &rc)) {
                OffsetRect(&rc, -rc.left, -rc.top);
                FillEditFrame(hwnd, hdc, rc);
            }
            if (hdc) {
                ReleaseDC(hwnd, hdc);
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
        case WM_PRINTCLIENT: {
            PAINTSTRUCT ps;
            HDC hdc = msg == WM_PAINT ? BeginPaint(hwnd, &ps) : (HDC)wParam;
            if (hdc) {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillEditFrame(hwnd, hdc, rc);
            }
            if (msg == WM_PAINT) {
                EndPaint(hwnd, &ps);
            }
            return 0;
        }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void AttachEditFrame(HWND hwnd) {
    if (g_editFrame != hwnd && IsClass(hwnd, WC_LISTVIEWW) &&
        GetParent(hwnd) == g_mainWnd &&
        (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_CLIENTEDGE)) {
        g_editFrame = hwnd;
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            hwnd, EditFrameSubclassProc, 0);
    }
}

// ---------------------------------------------------------------------------
// The toolbar, the status bar and the rest of the window: turn the background
// color into alpha after it was painted

// Returns false if the pixels of the window should be left alone.
bool GetKeyColors(HWND hwnd, std::vector<COLORREF>* keys) {
    if (!g_glass || !g_settings.transparentBars ||
        GetAncestor(hwnd, GA_ROOT) != g_mainWnd || hwnd == g_mainWnd) {
        return false;
    }
    if (IsClass(hwnd, L"Scintilla") ||
        (hwnd == g_editFrame && g_settings.hideEditBorder)) {
        return false;  // Painted by the mod.
    }
    if (IsAppDark()) {
        *keys = g_darkKeys;
    } else {
        keys->push_back(GetSysColor(COLOR_3DFACE));
        keys->push_back(GetSysColor(COLOR_MENU));
        keys->push_back(GetSysColor(COLOR_WINDOW));
    }
    return true;
}

using EndPaint_t = decltype(&EndPaint);
EndPaint_t EndPaint_Original;
BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    if (OnUiThread() && ps && ps->hdc) {
        std::vector<COLORREF> keys;
        if (GetKeyColors(hwnd, &keys)) {
            KeyPixels(ps->hdc, ps->rcPaint, keys, ToPixel(ChromeColor()));
        }
    }
    return EndPaint_Original(hwnd, ps);
}

// Notepad3 turns its dark mode on and off with this. The mod keeps what it
// asked for, and sets its own theme instead.
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD attribute,
                                          LPCVOID value,
                                          DWORD size) {
    if (!g_settingDwm && hwnd && hwnd == g_mainWnd && value &&
        size >= sizeof(BOOL) &&
        (attribute == kDwmDarkMode || attribute == kDwmDarkModeOld)) {
        bool dark = *(const BOOL*)value != 0;
        bool changed = !g_appDarkKnown || dark != g_appDark;
        g_appDark = dark;
        g_appDarkKnown = true;
        if (g_active && changed) {
            MSG pending;
            if (!PeekMessageW(&pending, hwnd, g_controlMsg, g_controlMsg,
                              PM_NOREMOVE)) {
                PostMessageW(hwnd, g_controlMsg, kRefresh, 0);
            }
        }
        if (g_active) {
            BOOL ours = IsDarkWindow();
            return DwmSetWindowAttribute_Original(hwnd, attribute, &ours,
                                                  sizeof(ours));
        }
    }
    return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
}

// ---------------------------------------------------------------------------
// Main window

// The title bar gets an empty small icon to hide it. The space stays: the
// window manager draws the title bar, always with room for an icon. Other
// programs get the real icon from WM_GETICON.
HICON g_blankIcon;
HICON g_appSmallIcon;
bool g_iconHidden;
bool g_settingIcon;

void SetIconHidden(HWND hwnd, bool hide) {
    if (hide == g_iconHidden) {
        return;
    }
    if (hide && !g_blankIcon) {
        int cx = GetSystemMetrics(SM_CXSMICON);
        int cy = GetSystemMetrics(SM_CYSMICON);
        int stride = ((cx + 15) / 16) * 2;
        std::vector<BYTE> andMask(stride * cy, 0xFF);
        std::vector<BYTE> xorMask(stride * cy, 0);
        g_blankIcon =
            CreateIcon(nullptr, cx, cy, 1, 1, andMask.data(), xorMask.data());
        if (!g_blankIcon) {
            return;
        }
    }
    g_settingIcon = true;
    if (hide) {
        g_appSmallIcon = (HICON)SendMessageW(hwnd, WM_GETICON, ICON_SMALL, 0);
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_blankIcon);
    } else {
        // Without an icon of its own, the window used the one of its class.
        // After WM_SETICON, the title bar no longer falls back to it.
        HICON icon = g_appSmallIcon
                         ? g_appSmallIcon
                         : (HICON)GetClassLongPtrW(hwnd, GCLP_HICONSM);
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)icon);
        g_appSmallIcon = nullptr;
    }
    g_settingIcon = false;
    g_iconHidden = hide;
}

void SetTitleVisibility(HWND hwnd, bool hideTitle, bool hideIcon) {
    SetIconHidden(hwnd, hideIcon);
    WTA_OPTIONS options{};
    options.dwMask = WTNCA_NODRAWCAPTION;
    options.dwFlags = hideTitle ? WTNCA_NODRAWCAPTION : 0;
    SetWindowThemeAttribute(hwnd, WTA_NONCLIENT, &options, sizeof(options));
}

void ApplyWindowAttributes(HWND hwnd) {
    const Settings& s = g_settings;

    BOOL dark = IsDarkWindow();
    SetDwmAttribute(hwnd, kDwmDarkMode, &dark, sizeof(dark));

    int backdrop = 0;
    switch (s.material) {
        case Material::None:
            break;
        case Material::Mica:
            backdrop = 2;
            break;
        case Material::Acrylic:
            backdrop = 3;
            break;
        case Material::MicaAlt:
            backdrop = 4;
            break;
    }
    HRESULT hr = SetDwmAttribute(hwnd, kDwmSystemBackdropType, &backdrop,
                                 sizeof(backdrop));
    if (FAILED(hr)) {
        Wh_Log(L"The window material isn't supported: %08X", hr);
    }
    g_glass = backdrop && SUCCEEDED(hr);

    MARGINS margins{};
    if (g_glass) {
        margins = {-1, -1, -1, -1};
    }
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    COLORREF border = s.border == Border::None     ? kDwmColorNone
                      : s.border == Border::Accent ? AccentColor(dark)
                                                   : kDwmColorDefault;
    SetDwmAttribute(hwnd, kDwmBorderColor, &border, sizeof(border));

    SetTitleVisibility(hwnd, s.hideTitle, s.hideIcon);
}

void ResetWindowAttributes(HWND hwnd) {
    MARGINS margins{};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
    int backdrop = 0;
    SetDwmAttribute(hwnd, kDwmSystemBackdropType, &backdrop, sizeof(backdrop));
    BOOL dark = IsAppDark();
    SetDwmAttribute(hwnd, kDwmDarkMode, &dark, sizeof(dark));
    COLORREF border = kDwmColorDefault;
    SetDwmAttribute(hwnd, kDwmBorderColor, &border, sizeof(border));
    SetTitleVisibility(hwnd, false, false);
}

void RedrawEverything(HWND hwnd) {
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
    if (g_editFrame) {
        SetWindowPos(g_editFrame, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_FRAMECHANGED);
    }
    SendMessageW(hwnd, WM_NCACTIVATE, GetForegroundWindow() == hwnd, 0);
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

void AttachChildren(HWND mainWnd) {
    EnumChildWindows(
        mainWnd,
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (GetParent(hwnd) != (HWND)lParam) {
                return TRUE;
            }
            if (IsClass(hwnd, L"Scintilla")) {
                if (g_editors.try_emplace(hwnd).second) {
                    WindhawkUtils::SetWindowSubclassFromAnyThread(
                        hwnd, EditorSubclassProc, 0);
                }
            } else {
                AttachEditFrame(hwnd);
            }
            return TRUE;
        },
        (LPARAM)mainWnd);
}

void Refresh(HWND hwnd) {
    ApplyWindowAttributes(hwnd);
    for (auto& [editor, state] : g_editors) {
        if (state.seen) {
            ApplyEditorSettings(editor, &state);
        }
    }
    RedrawEverything(hwnd);
}

void Attach(HWND hwnd) {
    g_uiThread = GetCurrentThreadId();
    if (!g_appDarkKnown) {
        BOOL dark = FALSE;
        if (SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmDarkMode, &dark,
                                            sizeof(dark)))) {
            g_appDark = dark;
        }
        g_appDarkKnown = true;
    }
    HookDirect2D();
    AttachChildren(hwnd);
    g_active = true;
    Refresh(hwnd);
    Wh_Log(L"Attached to %p: %d editors, edit frame %p, dark %d", hwnd,
           (int)g_editors.size(), g_editFrame, g_appDark);
}

void Detach(HWND hwnd) {
    g_active = false;
    g_glass = false;
    for (auto& [editor, state] : g_editors) {
        RestoreEditor(editor, &state);
    }
    ResetWindowAttributes(hwnd);
    RedrawEverything(hwnd);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);
}

// The color that the menu bar was filled with, to replace in its items.
COLORREF g_menuBarColor = CLR_INVALID;

bool GetMenuBarRects(HWND hwnd, RECT* bar, RECT* line) {
    MENUBARINFO info{};
    info.cbSize = sizeof(info);
    RECT window;
    RECT client;
    if (!GetMenu(hwnd) || !GetMenuBarInfo(hwnd, OBJID_MENU, 0, &info) ||
        !GetWindowRect(hwnd, &window) || !GetClientRect(hwnd, &client)) {
        return false;
    }
    *bar = info.rcBar;
    OffsetRect(bar, -window.left, -window.top);
    MapWindowPoints(hwnd, nullptr, (POINT*)&client, 2);
    OffsetRect(&client, -window.left, -window.top);
    // Between the menu bar and the client area.
    *line = {client.left, client.top - 1, client.right, client.top};
    return true;
}

bool MenuBarTransparent() {
    return g_glass && g_settings.transparentBars;
}

void KeyMenuBar(HWND hwnd, HDC hdc) {
    RECT bar;
    RECT line;
    if (GetMenuBarRects(hwnd, &bar, &line)) {
        // Nothing but the background was drawn so far.
        g_menuBarColor = GetPixel(hdc, (bar.left + bar.right) / 2,
                                  (bar.top + bar.bottom) / 2);
        KeyPixels(hdc, bar, {g_menuBarColor}, ToPixel(ChromeColor()));
    }
}

void ClearMenuBarLine(HWND hwnd) {
    RECT bar;
    RECT line;
    if (GetMenuBarRects(hwnd, &bar, &line)) {
        HDC hdc = GetWindowDC(hwnd);
        FillPixels(hdc, line, ToPixel(ChromeColor()));
        ReleaseDC(hwnd, hdc);
    }
}

LRESULT CALLBACK MainSubclassProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  DWORD_PTR) {
    if (msg == g_controlMsg) {
        switch (wParam) {
            case kAttach:
                if (!g_active) {
                    Attach(hwnd);
                }
                break;
            case kRefresh:
                if (lParam) {
                    LoadSettings();
                }
                if (g_active) {
                    Refresh(hwnd);
                }
                break;
            case kDetach:
                if (g_active) {
                    Detach(hwnd);
                }
                break;
        }
        return 0;
    }
    if (g_iconHidden && !g_settingIcon) {
        if (msg == WM_GETICON &&
            (wParam == ICON_SMALL || wParam == ICON_SMALL2)) {
            if (g_appSmallIcon) {
                return (LRESULT)g_appSmallIcon;
            }
            return GetClassLongPtrW(hwnd, GCLP_HICONSM);
        }
        if (msg == WM_SETICON && wParam == ICON_SMALL) {
            auto previous = (LRESULT)g_appSmallIcon;
            g_appSmallIcon = (HICON)lParam;
            return previous;
        }
    }
    if (!g_active) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_ERASEBKGND:
            if (g_glass) {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillPixels((HDC)wParam, rc, ToPixel(ChromeColor()));
                return 1;
            }
            break;

        case WM_NCACTIVATE:
        case WM_NCPAINT: {
            if (msg == WM_NCACTIVATE && g_glass && g_settings.keepActive) {
                wParam = TRUE;
            }
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (MenuBarTransparent()) {
                ClearMenuBarLine(hwnd);
            }
            return result;
        }

        case WM_UAHDRAWMENU: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (MenuBarTransparent() && lParam) {
                KeyMenuBar(hwnd, ((UahMenu*)lParam)->hdc);
            }
            return result;
        }

        case WM_UAHDRAWMENUITEM: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (MenuBarTransparent() && lParam &&
                g_menuBarColor != CLR_INVALID) {
                auto item = (UahDrawMenuItem*)lParam;
                KeyPixels(item->um.hdc, item->dis.rcItem, {g_menuBarColor},
                          ToPixel(ChromeColor()));
            }
            return result;
        }

        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_DPICHANGED: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            // Once, after Notepad3 has handled it and any related messages.
            MSG pending;
            if (!PeekMessageW(&pending, hwnd, g_controlMsg, g_controlMsg,
                              PM_NOREMOVE)) {
                PostMessageW(hwnd, g_controlMsg, kRefresh, 0);
            }
            return result;
        }

        case WM_NCDESTROY:
            g_active = false;
            g_glass = false;
            g_mainWnd = nullptr;
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void AttachMainWindow(HWND hwnd) {
    g_mainWnd = hwnd;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, MainSubclassProc,
                                                      0)) {
        SendMessageW(hwnd, g_controlMsg, kAttach, 0);
    } else {
        g_mainWnd = nullptr;
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle,
                                 LPCWSTR className,
                                 LPCWSTR windowName,
                                 DWORD style,
                                 int x,
                                 int y,
                                 int width,
                                 int height,
                                 HWND parent,
                                 HMENU menu,
                                 HINSTANCE instance,
                                 LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style,
                                         x, y, width, height, parent, menu,
                                         instance, param);
    // Notepad3 creates its editor and bars in the WM_CREATE of its main
    // window, so at this point it's complete and not shown yet.
    if (hwnd && !g_mainWnd && !parent && !IS_INTRESOURCE(className) &&
        wcscmp(className, kMainClass) == 0) {
        AttachMainWindow(hwnd);
    } else if (hwnd && parent == g_mainWnd && OnUiThread()) {
        AttachEditFrame(hwnd);
    }
    return hwnd;
}

// ---------------------------------------------------------------------------

HWND FindMainWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid == GetCurrentProcessId() && IsClass(hwnd, kMainClass)) {
                *(HWND*)lParam = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

BOOL Wh_ModInit() {
    LoadSettings();
    LoadDarkKeys();
    g_controlMsg = RegisterWindowMessageW(L"Windhawk_Control_" WH_MOD_ID);

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook, &EndPaint_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_mainWnd) {
        if (HWND hwnd = FindMainWindow()) {
            AttachMainWindow(hwnd);
        }
    }
}

void Wh_ModSettingsChanged() {
    if (HWND hwnd = g_mainWnd) {
        SendMessageW(hwnd, g_controlMsg, kRefresh, TRUE);
    } else {
        LoadSettings();
    }
}

void Wh_ModBeforeUninit() {
    if (HWND hwnd = g_mainWnd) {
        SendMessageW(hwnd, g_controlMsg, kDetach, 0);
        for (auto& [editor, state] : g_editors) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                editor, EditorSubclassProc);
        }
        if (g_editFrame) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                g_editFrame, EditFrameSubclassProc);
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd,
                                                         MainSubclassProc);
    }
    if (g_blankIcon) {
        DestroyIcon(g_blankIcon);
        g_blankIcon = nullptr;
    }
}
