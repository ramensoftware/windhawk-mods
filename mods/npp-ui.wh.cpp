// ==WindhawkMod==
// @id              npp-ui
// @name            Notepad++ UI
// @description     Gives Notepad++ a Windows 11 look: a Mica or Acrylic window that shows through the code area, code background tints, redesigned tabs, thin scrollbars and more
// @version         1.0.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @donateUrl       https://buymeacoffee.com/widget/page/danrotaru
// @homepage        https://dan13.me/
// @include         notepad++.exe
// @compilerOptions -lcomctl32 -ldwmapi -luxtheme -lgdi32 -ld2d1 -ldwrite -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad++ UI

Gives Notepad++ a Windows 11 look.

![Notepad++ UI](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/npp-ui/screenshots/main.png)

- **Window material**: Mica, Mica Alt or Acrylic behind the whole window,
  title bar included. It can be made darker or lighter, and can stay on while
  the window is inactive.
- **Code background**: let the material show through the code, or put a tint
  on top of it: the color of your Notepad++ theme, black, white, blue, purple,
  green, amber, your own color or a gradient, with adjustable opacity. Only the
  background becomes transparent; the text stays fully opaque.
- **Tabs**: rounded pills, pills with an accent line, browser-style tabs, an
  underline or plain text, with your own accent color, height and font size.
  Modern buttons scroll the tabs when they don't fit, in a few designs. Less
  space above the tabs, below the window buttons. Closing, pinning,
  dragging and the tab colors of Notepad++ keep working.
- **Document List**: taller rows without the header, a dot on unsaved files,
  an accent line on the current one and a line on the side of the editor.
- **Dot color**: the unsaved-file dot like the tab text, blue or your own
  color.
- **Font size**: one size for all the text in the code, instead of the sizes
  of the theme. Zooming still works.
- **Scrollbars**: thin scrollbars drawn over the code, or none at all.
- **More**: subtle current line, extra line spacing, transparent side panels,
  hidden title bar text and icon, window border color.

## Notes

- Requires Windows 11 22H2 or newer for the window material. "Transparency
  effects" must be on in Windows Settings > Personalization > Colors.
- The colors of the code come from your Notepad++ theme. With a dark theme, use
  Notepad++'s dark mode (or set the material's theme to dark), so that light
  text isn't shown on a light window.
- Windows draws the title bar, so "Darker / lighter" starts below it. At 0 the
  title bar and the rest of the window are seamless. For the same reason, the
  title keeps its place when the icon is hidden.
- With a window material, the text of the code is smoothed in grayscale
  instead of ClearType, which needs an opaque background, so it can look a bit
  thinner.
- The code area needs Notepad++'s DirectWrite rendering. While the mod is on, it
  switches to "DirectWrite (default)" if another mode is selected in
  Preferences > MISC.
- Vertical tabs keep Notepad++'s own tab design.
- Floating panels and dialogs aren't changed.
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
    - none: None (solid, Notepad++ default)
  - theme: auto
    $name: Material theme
    $options:
    - auto: Same as Notepad++ (dark mode on or off)
    - dark: Dark
    - light: Light
  - shade: 0
    $name: Darker / lighter
    $description: From -100 (darkest) to 100 (lightest). 0 keeps the material as it is. Windows draws the title bar, so it isn't affected.
  - keepActive: true
    $name: Keep the material when the window is inactive
    $description: Windows normally replaces it with a solid color when another window is active.
  - panels: transparent
    $name: Docked panels
    $description: Folder as Workspace, Document List, Function List, search results and so on.
    $options:
    - transparent: Transparent
    - solid: Solid
  - border: default
    $name: Window border
    $options:
    - default: Windows default
    - accent: Accent color
    - none: No border
  - hideTitle: false
    $name: Hide the title bar text
  - hideIcon: false
    $name: Hide the title bar icon
  - documentList: modern
    $name: Document List panel
    $options:
    - modern: Modern (taller rows, no header, a dot on unsaved files)
    - default: Notepad++ default
  $name: Window
- code:
  - background: transparent
    $name: Code background
    $options:
    - transparent: Transparent (only the window material)
    - theme: Color of the Notepad++ theme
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
    - theme: Color of the Notepad++ theme
    - none: No highlight
  - fontSize: 0
    $name: Font size
    $description: In points, from 6 to 40, for all the text in the code. 0 uses the sizes of the Notepad++ theme. Zooming still works.
  - lineSpacing: 0
    $name: Extra line spacing (px)
    $description: Added to the height of every line, from 0 to 30.
  - scrollbars: thin
    $name: Scrollbars
    $options:
    - thin: Thin, over the code
    - default: Notepad++ default
    - hidden: Hidden (scroll with the mouse wheel or keyboard)
  $name: Code area
- tabs:
  - style: pill
    $name: Tab style
    $options:
    - pill: Pills
    - pillAccent: Pills with an accent line
    - browser: Browser tabs
    - underline: Underline
    - minimal: Plain text
    - default: Notepad++ default
  - height: 32
    $name: Tab height
    $description: In pixels at 100% scale, from 20 to 60. 0 keeps the height set by Notepad++.
  - radius: 6
    $name: Corner radius
  - fontSize: 0
    $name: Font size
    $description: In points, from 6 to 20. 0 uses the font size of Notepad++.
  - accent: ""
    $name: Accent color
    $description: A hex color such as #4CC2FF. Empty uses the Windows accent color.
  - icon: dot
    $name: File state icon
    $options:
    - dot: A dot on files with unsaved changes
    - default: Notepad++ icons
    - none: No icon
  - dotColor: text
    $name: Dot color
    $description: The dot on unsaved files, in the tabs and the Document List.
    $options:
    - text: White or gray, like the tab text
    - accent: Blue (the accent color)
    - custom: Custom color
  - dotCustom: ""
    $name: Custom dot color
    $description: A hex color such as #FF8C00, used when the dot color is Custom color.
  - closeButton: hover
    $name: Close button
    $description: The button must be on in Notepad++ (Preferences > Tab Bar).
    $options:
    - hover: On the active tab and the tab under the pointer
    - always: On every tab
  - separators: true
    $name: Lines between inactive tabs
  - arrows: modern
    $name: Scroll buttons
    $description: The buttons that show when the tabs don't fit.
    $options:
    - modern: Grouped (one rounded box)
    - separate: Two rounded buttons
    - circles: Two round buttons
    - plain: Only the arrows
    - default: Notepad++ default
  - topSpace: compact
    $name: Space above the tabs
    $description: When the tabs are at the top, without the menu bar and the toolbar.
    $options:
    - compact: Smaller (the tabs start just below the window buttons)
    - default: Windows default
  $name: Tabs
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
#include <atomic>
#include <cmath>
#include <map>
#include <set>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Constants

constexpr DWORD kDwmDarkMode = 20;
constexpr DWORD kDwmBorderColor = 34;
constexpr DWORD kDwmSystemBackdropType = 38;
constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF;
constexpr COLORREF kDwmColorNone = 0xFFFFFFFE;

// Notepad++ messages (Notepad_plus_msgs.h).
constexpr UINT kNppMsg = WM_USER + 1000;
constexpr UINT NPPM_GETEDITORDEFAULTBACKGROUNDCOLOR = kNppMsg + 91;
constexpr UINT NPPM_ISDARKMODEENABLED = kNppMsg + 107;
constexpr UINT NPPM_GETDARKMODECOLORS = kNppMsg + 108;

struct NppDarkColors {
    COLORREF background, softerBackground, hotBackground, pureBackground,
        errorBackground, text, darkerText, disabledText, linkText, edge,
        hotEdge, disabledEdge;
};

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
};
constexpr int kStyleDefault = 32;
constexpr int kStyleLineNumber = 33;
constexpr int kStyleIndentGuide = 37;
constexpr int kElementCaretLineBack = 50;
constexpr int kTechnologyDirectWrite = 1;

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
enum class TabStyle { Default, Pill, PillAccent, Browser, Underline, Minimal };
enum class TabIcon { Default, Dot, None };
enum class DotColor { Text, Accent, Custom };
enum class ArrowStyle { Default, Grouped, Separate, Circles, Plain };
enum class TopSpace { Default, Compact };
enum class Border { Default, Accent, None };

struct Settings {
    Material material;
    Theme theme;
    int shade;
    bool keepActive;
    bool transparentPanels;
    Border border;
    bool hideTitle;
    bool hideIcon;
    bool modernDocumentList;

    CodeBackground codeBackground;
    float codeOpacity;
    COLORREF codeColor;
    COLORREF codeColor2;
    MarginBackground margin;
    CurrentLine currentLine;
    int lineSpacing;
    int codeFontSize;  // 0: the theme's sizes.
    Scrollbars scrollbars;

    TabStyle tabStyle;
    int tabHeight;
    int tabRadius;
    int tabFontSize;  // 0: the font size of Notepad++.
    bool customAccent;
    COLORREF accent;
    TabIcon tabIcon;
    DotColor dotColor;
    COLORREF dotCustom;
    bool closeAlways;
    bool separators;
    ArrowStyle arrows;
    TopSpace topSpace;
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
    s.transparentPanels =
        EnumSetting<bool>(L"window.panels", {{L"solid", false}}, true);
    s.border = EnumSetting<Border>(
        L"window.border",
        {{L"accent", Border::Accent}, {L"none", Border::None}},
        Border::Default);
    s.hideTitle = Wh_GetIntSetting(L"window.hideTitle");
    s.hideIcon = Wh_GetIntSetting(L"window.hideIcon");
    s.modernDocumentList = EnumSetting<bool>(L"window.documentList",
                                             {{L"default", false}}, true);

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
    s.lineSpacing = std::clamp(Wh_GetIntSetting(L"code.lineSpacing"), 0, 30);
    s.codeFontSize = Wh_GetIntSetting(L"code.fontSize");
    s.codeFontSize = s.codeFontSize <= 0 ? 0 : std::clamp(s.codeFontSize, 6, 40);
    s.scrollbars = EnumSetting<Scrollbars>(L"code.scrollbars",
                                           {{L"default", Scrollbars::Default},
                                            {L"hidden", Scrollbars::Hidden}},
                                           Scrollbars::Thin);

    s.tabStyle = EnumSetting<TabStyle>(L"tabs.style",
                                       {{L"default", TabStyle::Default},
                                        {L"pillAccent", TabStyle::PillAccent},
                                        {L"browser", TabStyle::Browser},
                                        {L"underline", TabStyle::Underline},
                                        {L"minimal", TabStyle::Minimal}},
                                       TabStyle::Pill);
    s.tabHeight = Wh_GetIntSetting(L"tabs.height");
    s.tabHeight = s.tabHeight <= 0 ? 0 : std::clamp(s.tabHeight, 20, 60);
    s.tabRadius = std::clamp(Wh_GetIntSetting(L"tabs.radius"), 0, 30);
    s.tabFontSize = Wh_GetIntSetting(L"tabs.fontSize");
    s.tabFontSize = s.tabFontSize <= 0 ? 0 : std::clamp(s.tabFontSize, 6, 20);
    s.customAccent = ParseHexColor(
        WindhawkUtils::StringSetting::make(L"tabs.accent"), &s.accent);
    s.tabIcon = EnumSetting<TabIcon>(
        L"tabs.icon",
        {{L"default", TabIcon::Default}, {L"none", TabIcon::None}},
        TabIcon::Dot);
    s.dotColor = EnumSetting<DotColor>(
        L"tabs.dotColor",
        {{L"accent", DotColor::Accent}, {L"custom", DotColor::Custom}},
        DotColor::Text);
    if (s.dotColor == DotColor::Custom &&
        !ParseHexColor(WindhawkUtils::StringSetting::make(L"tabs.dotCustom"),
                       &s.dotCustom)) {
        s.dotColor = DotColor::Accent;
    }
    s.closeAlways =
        EnumSetting<bool>(L"tabs.closeButton", {{L"always", true}}, false);
    s.separators = Wh_GetIntSetting(L"tabs.separators");
    s.arrows = EnumSetting<ArrowStyle>(L"tabs.arrows",
                                       {{L"default", ArrowStyle::Default},
                                        {L"separate", ArrowStyle::Separate},
                                        {L"circles", ArrowStyle::Circles},
                                        {L"plain", ArrowStyle::Plain}},
                                       ArrowStyle::Grouped);
    s.topSpace = EnumSetting<TopSpace>(
        L"tabs.topSpace",
        {{L"default", TopSpace::Default}},
        TopSpace::Compact);

    g_settings = s;
}

// ---------------------------------------------------------------------------
// State. Everything below is only used on the UI thread of Notepad++, except
// for the atomics: the hooks also run on other threads, and the Wh_Mod*
// functions run on the thread of Windhawk.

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
    int nppFontSizes[256]{};
};

struct TabBar {
    int nppWidth = 0;  // What Notepad++ asked for.
    int nppHeight = 0;
    int nppPadding = 0;
    bool styled = false;
    int hover = -1;
};

std::atomic<HWND> g_mainWnd;
std::atomic<DWORD> g_uiThread;
// The main window is set up and the mod isn't unloading.
std::atomic<bool> g_active;
bool g_glass;   // The window material is on.
std::map<HWND, Editor> g_editors;
std::map<HWND, TabBar> g_tabBars;
bool ModernArrows();

// The window buttons, in screen coordinates.
bool GetCaptionButtons(HWND hwnd, RECT* buttons) {
    RECT window;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CAPTION_BUTTON_BOUNDS,
                                     buttons, sizeof(*buttons))) ||
        IsRectEmpty(buttons) || !GetWindowRect(hwnd, &window)) {
        return false;
    }
    OffsetRect(buttons, window.left, window.top);
    return true;
}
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

bool IsNppDark() {
    return SendMessageW(g_mainWnd, NPPM_ISDARKMODEENABLED, 0, 0) != 0;
}

bool IsDarkWindow() {
    if (g_settings.material == Material::None ||
        g_settings.theme == Theme::Auto) {
        return IsNppDark();
    }
    return g_settings.theme == Theme::Dark;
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

NppDarkColors GetNppDarkColors() {
    NppDarkColors colors{};
    SendMessageW(g_mainWnd, NPPM_GETDARKMODECOLORS, sizeof(colors),
                 (LPARAM)&colors);
    return colors;
}

// The background of everything that isn't code.
Color ChromeColor() {
    if (!g_glass) {
        return MakeColor(IsNppDark() ? GetNppDarkColors().background
                                     : GetSysColor(COLOR_3DFACE));
    }
    float amount = std::abs(g_settings.shade) / 100.f;
    return g_settings.shade < 0 ? Color{0, 0, 0, amount * 0.85f}
                                : Color{1, 1, 1, amount * 0.6f};
}

// The Windows accent colors, read once and again after Refresh, which runs when
// the colors of Windows change.
struct AccentColors {
    bool loaded = false;
    COLORREF dark = RGB(0x4C, 0xC2, 0xFF);
    COLORREF light = RGB(0x00, 0x5F, 0xB8);
} g_accentColors;

COLORREF AccentColor(bool dark) {
    if (g_settings.customAccent) {
        return g_settings.accent;
    }
    if (!g_accentColors.loaded) {
        g_accentColors = {};
        g_accentColors.loaded = true;
        // Eight RGBA colors, from the lightest to the darkest shade.
        BYTE palette[32];
        DWORD size = sizeof(palette);
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\"
                         L"Explorer\\Accent",
                         L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                         &size) == ERROR_SUCCESS &&
            size == sizeof(palette)) {
            g_accentColors.dark = RGB(palette[4], palette[5], palette[6]);
            g_accentColors.light = RGB(palette[16], palette[17], palette[18]);
        }
    }
    return dark ? g_accentColors.dark : g_accentColors.light;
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
ID2D1DCRenderTarget* g_tabTarget;

bool EnsureFactories() {
    if (!g_d2dFactory) {
        // Scintilla uses a multithreaded factory too. The type has to be the
        // same for SetDirect2DHooks.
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
    if (color.a < 1) {
        return false;
    }
    COLORREF rgb = ToColorRef(color);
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

// Registers hooks for the functions that a window and a bitmap render target
// use. Their addresses are read from temporary objects.
bool SetDirect2DHooks() {
    if (!EnsureFactories()) {
        return false;
    }

    bool set = false;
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

        set = WindhawkUtils::SetFunctionHook(
                  (CreateHwndRenderTarget_t)
                      factoryVtbl[kVtblFactoryCreateHwndRenderTarget],
                  CreateHwndRenderTarget_Hook,
                  &CreateHwndRenderTarget_Original) &&
              WindhawkUtils::SetFunctionHook(
                  (CreateCompatible_t)windowVtbl[kVtblTargetCreateCompatible],
                  CreateCompatible_Hook, &CreateCompatible_Original) &&
              WindhawkUtils::SetFunctionHook(
                  (FillRectangle_t)windowVtbl[kVtblTargetFillRectangle],
                  FillRectangle_Hook<0>, &FillRectangle_Original[0]) &&
              WindhawkUtils::SetFunctionHook(
                  (SetTextAntialiasMode_t)
                      windowVtbl[kVtblTargetSetTextAntialiasMode],
                  SetTextAntialiasMode_Hook, &SetTextAntialiasMode_Original) &&
              WindhawkUtils::SetFunctionHook(
                  (EndDraw_t)windowVtbl[kVtblTargetEndDraw], EndDraw_Hook,
                  &EndDraw_Original);
        if (set && bitmapVtbl[kVtblTargetFillRectangle] !=
                       windowVtbl[kVtblTargetFillRectangle]) {
            set = WindhawkUtils::SetFunctionHook(
                (FillRectangle_t)bitmapVtbl[kVtblTargetFillRectangle],
                FillRectangle_Hook<1>, &FillRectangle_Original[1]);
        }
    }

    SafeRelease(bitmapTarget);
    SafeRelease(hwndTarget);
    if (temp) {
        DestroyWindow(temp);
    }
    return set;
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

// Notepad++ sets the styles again when the language changes, so this runs
// before every paint. The default style and style 0 tell if it did.
void ApplyCodeFontSize(HWND hwnd, Editor* editor) {
    int size = g_settings.codeFontSize * 100;
    if (!size) {
        if (editor->fontSizeSet) {
            editor->fontSizeSet = false;
            for (int style = 0; style < 256; style++) {
                SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style,
                             editor->nppFontSizes[style]);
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
        // Notepad++'s: keep the size saved for it.
        if (!editor->fontSizeSet || current != editor->appliedFontSize) {
            editor->nppFontSizes[style] = current;
        }
        if (current != size) {
            SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style, size);
        }
    }
    editor->fontSizeSet = true;
    editor->appliedFontSize = size;
}

void RestoreEditor(HWND hwnd, Editor* editor) {
    if (!editor->seen) {
        return;
    }
    if (editor->fontSizeSet) {
        editor->fontSizeSet = false;
        for (int style = 0; style < 256; style++) {
            SendMessageW(hwnd, SCI_STYLESETSIZEFRACTIONAL, style,
                         editor->nppFontSizes[style]);
        }
    }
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
                // Set up here and not when attaching, as only the views that
                // are shown need it. Also if Notepad++ changes the technology.
                ApplyEditorSettings(hwnd, editor);
            }
            ApplyCodeFontSize(hwnd, editor);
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
// Tabs. Before drawing its own design, the mod lets Notepad++ draw the tabs to
// a bitmap that isn't shown, and takes the icons, button positions, button
// states and tab colors from its ImageList_Draw and FillRect calls.

struct CapturedImage {
    HIMAGELIST list;
    int index;
    RECT rect;
};

struct CapturedFill {
    RECT rect;
    COLORREF color;
};

struct TabCapture {
    HDC dc;
    std::vector<CapturedImage> images;
    std::vector<CapturedFill> fills;
};

TabCapture* g_tabCapture;

// The image lists of Notepad++ belong to the comctl32.dll version of its common
// controls, which can differ from the one that the mod is linked to. All the
// image list functions that the mod uses come from that one.
struct ImageListApi {
    decltype(&ImageList_Create) Create = ImageList_Create;
    decltype(&ImageList_Destroy) Destroy = ImageList_Destroy;
    decltype(&ImageList_Draw) Draw = ImageList_Draw;
    decltype(&ImageList_GetIconSize) GetIconSize = ImageList_GetIconSize;
    decltype(&ImageList_GetImageCount) GetImageCount = ImageList_GetImageCount;
} g_imageList;

template <typename T>
void LoadFunction(HMODULE module, const char* name, T* function) {
    if (FARPROC address = GetProcAddress(module, name)) {
        *function = (T)address;
    }
}

// Called on the UI thread, where the activation context of Notepad++ selects
// the comctl32.dll of its controls.
void LoadImageListApi() {
    static bool loaded;
    if (loaded) {
        return;
    }
    loaded = true;

    WNDCLASSW wc{};
    HMODULE module = nullptr;
    if (!GetClassInfoW(nullptr, WC_TABCONTROLW, &wc) || !wc.lpfnWndProc ||
        !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (PCWSTR)wc.lpfnWndProc, &module)) {
        return;
    }
    LoadFunction(module, "ImageList_Create", &g_imageList.Create);
    LoadFunction(module, "ImageList_Destroy", &g_imageList.Destroy);
    LoadFunction(module, "ImageList_Draw", &g_imageList.Draw);
    LoadFunction(module, "ImageList_GetIconSize", &g_imageList.GetIconSize);
    LoadFunction(module, "ImageList_GetImageCount",
                 &g_imageList.GetImageCount);
}

using ImageList_Draw_t = decltype(&ImageList_Draw);
ImageList_Draw_t ImageList_Draw_Original;
BOOL WINAPI
ImageList_Draw_Hook(HIMAGELIST list, int i, HDC hdc, int x, int y, UINT style) {
    if (g_tabCapture && OnUiThread() && hdc == g_tabCapture->dc) {
        int cx = 0;
        int cy = 0;
        g_imageList.GetIconSize(list, &cx, &cy);
        g_tabCapture->images.push_back({list, i, {x, y, x + cx, y + cy}});
        return TRUE;
    }
    return ImageList_Draw_Original(list, i, hdc, x, y, style);
}

using FillRect_t = decltype(&FillRect);
FillRect_t FillRect_Original;
int WINAPI FillRect_Hook(HDC hdc, const RECT* rc, HBRUSH brush) {
    if (g_tabCapture && OnUiThread() && rc && hdc == g_tabCapture->dc) {
        LOGBRUSH lb{};
        if (GetObjectW(brush, sizeof(lb), &lb) && lb.lbStyle == BS_SOLID) {
            g_tabCapture->fills.push_back({*rc, lb.lbColor});
        }
        return 1;
    }
    return FillRect_Original(hdc, rc, brush);
}

// The hooks that need Notepad++'s window: the Direct2D functions that Scintilla
// uses and the ImageList_Draw of its comctl32.dll. They're applied together, so
// that the threads are only suspended once.
void InstallRuntimeHooks() {
    static bool installed;
    if (installed) {
        return;
    }
    installed = true;

    LoadImageListApi();
    bool direct2D = SetDirect2DHooks();
    bool imageList = WindhawkUtils::SetFunctionHook(
        g_imageList.Draw, ImageList_Draw_Hook, &ImageList_Draw_Original);
    bool applied = Wh_ApplyHookOperations();
    Wh_Log(L"Runtime hooks: Direct2D %d, ImageList_Draw %d, applied %d",
           direct2D, imageList, applied);
}

bool IsColorful(COLORREF c) {
    int high = std::max({GetRValue(c), GetGValue(c), GetBValue(c)});
    int low = std::min({GetRValue(c), GetGValue(c), GetBValue(c)});
    return high - low > 24;
}

// Tab captions have an extra & in front of each group of them.
std::wstring DecodeTabLabel(PCWSTR text) {
    std::wstring result;
    while (*text) {
        if (*text == L'&') {
            while (*++text == L'&') {
                result += L'&';
            }
        } else {
            result += *text++;
        }
    }
    return result;
}

struct TextFormatKey {
    std::wstring family;
    float size;
    DWRITE_FONT_WEIGHT weight;
    bool italic;
    bool centered;
    auto operator<=>(const TextFormatKey&) const = default;
};

// Painting asks for the same few formats each time. Cleared in Refresh.
std::map<TextFormatKey, IDWriteTextFormat*> g_textFormats;

void ClearTextFormats() {
    for (auto& [key, format] : g_textFormats) {
        format->Release();
    }
    g_textFormats.clear();
}

// Returns a reference that the caller releases, like a new object.
IDWriteTextFormat* CreateTextFormat(PCWSTR family,
                                    float size,
                                    DWRITE_FONT_WEIGHT weight,
                                    bool italic,
                                    bool centered) {
    TextFormatKey key{family, size, weight, italic, centered};
    if (auto it = g_textFormats.find(key); it != g_textFormats.end()) {
        it->second->AddRef();
        return it->second;
    }

    IDWriteTextFormat* format = nullptr;
    if (FAILED(g_dwriteFactory->CreateTextFormat(
            family, nullptr, weight,
            italic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"", &format))) {
        return nullptr;
    }
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    if (centered) {
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        IDWriteInlineObject* ellipsis = nullptr;
        g_dwriteFactory->CreateEllipsisTrimmingSign(format, &ellipsis);
        format->SetTrimming(&trimming, ellipsis);
        SafeRelease(ellipsis);
    }
    format->AddRef();
    g_textFormats.emplace(std::move(key), format);
    return format;
}

// Used for everything the mod draws with GDI around it: the tabs, the scroll
// buttons and the Document List.
bool EnsureDCTarget() {
    if (!g_tabTarget) {
        D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96,
            96);
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&properties,
                                                      &g_tabTarget))) {
            return false;
        }
    }
    return true;
}

bool IsTabStyled(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    return g_settings.tabStyle != TabStyle::Default &&
           (style & TCS_OWNERDRAWFIXED) && !(style & TCS_VERTICAL);
}

int TabAt(HWND hwnd, POINT pt) {
    TCHITTESTINFO hit{pt, 0};
    return (int)SendMessageW(hwnd, TCM_HITTEST, 0, (LPARAM)&hit);
}

constexpr WCHAR kGlyphClose[] = L"\uE8BB";
constexpr WCHAR kGlyphPin[] = L"\uE718";
constexpr WCHAR kGlyphPinned[] = L"\uE840";

// Called from the subclass procedure of the tab bar.
void DrawTabStrip(HWND hwnd, HDC hdc, const RECT& strip) {
    MemoryBitmap buffer(hdc, strip.right, strip.bottom);
    if (!buffer || !EnsureFactories()) {
        return;
    }

    TabCapture capture{buffer.dc, {}, {}};
    g_tabCapture = &capture;
    int saved = SaveDC(buffer.dc);
    DefSubclassProc(hwnd, WM_PRINTCLIENT, (WPARAM)buffer.dc, PRF_CLIENT);
    RestoreDC(buffer.dc, saved);
    g_tabCapture = nullptr;
    GdiFlush();

    if (!EnsureDCTarget()) {
        return;
    }
    RECT bounds = {0, 0, buffer.width, buffer.height};
    ID2D1SolidColorBrush* brush = nullptr;
    if (FAILED(g_tabTarget->BindDC(buffer.dc, &bounds)) ||
        FAILED(g_tabTarget->CreateSolidColorBrush(Color{0, 0, 0, 1}, &brush))) {
        SafeRelease(g_tabTarget);
        return;
    }

    const float px = (float)GetDpiForWindow(hwnd) / 96;

    LOGFONTW lf{};
    auto font = (HFONT)SendMessageW(hwnd, WM_GETFONT, 0, 0);
    if (!font || !GetObjectW(font, sizeof(lf), &lf)) {
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
        lf.lfHeight = -lroundf(12 * px);
    }
    float fontSize = g_settings.tabFontSize ? g_settings.tabFontSize * px * 4 / 3
                     : lf.lfHeight < 0          ? (float)-lf.lfHeight
                     : lf.lfHeight              ? lf.lfHeight * 0.75f
                                                : 12 * px;
    auto weight = (DWRITE_FONT_WEIGHT)std::clamp<int>(
        lf.lfWeight ? lf.lfWeight : FW_NORMAL, 100, 900);
    IDWriteTextFormat* textFormat =
        CreateTextFormat(lf.lfFaceName, fontSize, weight, lf.lfItalic, false);
    IDWriteTextFormat* closeFormat =
        CreateTextFormat(L"Segoe Fluent Icons", 9 * px,
                         DWRITE_FONT_WEIGHT_NORMAL, false, true);
    IDWriteTextFormat* pinFormat =
        CreateTextFormat(L"Segoe Fluent Icons", 12 * px,
                         DWRITE_FONT_WEIGHT_NORMAL, false, true);

    const bool dark = IsDarkWindow();
    const COLORREF white = RGB(255, 255, 255);
    const COLORREF ink = dark ? white : RGB(0, 0, 0);
    const COLORREF accent = AccentColor(dark);
    const TabStyle style = g_settings.tabStyle;
    const bool pill = style == TabStyle::Pill || style == TabStyle::PillAccent;
    const float radius = g_settings.tabRadius * px;
    const int count = (int)SendMessageW(hwnd, TCM_GETITEMCOUNT, 0, 0);
    const int selected = (int)SendMessageW(hwnd, TCM_GETCURSEL, 0, 0);
    const int hover = g_tabBars[hwnd].hover;
    const auto iconList =
        (HIMAGELIST)SendMessageW(hwnd, TCM_GETIMAGELIST, 0, 0);

    struct PendingIcon {
        int index;
        int x;
        int y;
    };
    std::vector<PendingIcon> icons;

    ID2D1DCRenderTarget* t = g_tabTarget;
    auto use = [&](COLORREF color, float alpha) {
        brush->SetColor(MakeColor(color, alpha));
        return brush;
    };

    t->BeginDraw();
    t->Clear(ChromeColor());
    t->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

    // When the tabs don't fit, the ones scrolled out to the left still have a
    // rectangle, which ends where the first one shown starts.
    int first = 0;
    HWND arrows = FindWindowExW(hwnd, nullptr, UPDOWN_CLASSW, nullptr);
    bool clipped = false;
    if (arrows && IsWindowVisible(arrows)) {
        first = (int)SendMessageW(arrows, UDM_GETPOS32, 0, 0);
        // A tab cut off by the scroll buttons ends a bit before them.
        RECT rc;
        GetWindowRect(arrows, &rc);
        MapWindowPoints(nullptr, hwnd, (POINT*)&rc, 2);
        if (ModernArrows()) {
            t->PushAxisAlignedClip(
                D2D1::RectF(0, 0, rc.left - 4 * px, (float)strip.bottom),
                D2D1_ANTIALIAS_MODE_ALIASED);
            clipped = true;
        }
    }

    for (int i = first; i < count; i++) {
        RECT item{};
        SendMessageW(hwnd, TCM_GETITEMRECT, i, (LPARAM)&item);
        if (item.right <= 0 || item.left >= strip.right) {
            continue;
        }

        WCHAR text[2 * MAX_PATH]{};
        TCITEMW info{};
        info.mask = TCIF_TEXT | TCIF_IMAGE;
        info.pszText = text;
        info.cchTextMax = ARRAYSIZE(text) - 1;
        info.iImage = -1;
        SendMessageW(hwnd, TCM_GETITEMW, i, (LPARAM)&info);

        const bool active = i == selected;
        const bool hot = i == hover;
        const D2D1_RECT_F full = {(float)item.left, (float)item.top,
                                  (float)item.right, (float)item.bottom};

        // The color of the tab, if one was set in Notepad++.
        bool hasColor = false;
        COLORREF tabColor = accent;
        for (const CapturedFill& fill : capture.fills) {
            POINT center = {(fill.rect.left + fill.rect.right) / 2,
                            (fill.rect.top + fill.rect.bottom) / 2};
            if (PtInRect(&item, center) && IsColorful(fill.color)) {
                hasColor = true;
                tabColor = fill.color;
            }
        }

        D2D1_RECT_F shape = full;
        if (pill) {
            shape.left += 2 * px;
            shape.right -= 2 * px;
            shape.top += 3 * px;
            shape.bottom -= 3 * px;
            auto rounded = D2D1::RoundedRect(shape, radius, radius);
            if (hasColor) {
                t->FillRoundedRectangle(
                    rounded,
                    use(tabColor, active ? 0.55f : hot ? 0.45f : 0.35f));
            } else if (active || hot) {
                float alpha = dark ? (active ? 0.11f : 0.05f)
                                   : (active ? 0.75f : 0.35f);
                t->FillRoundedRectangle(rounded, use(white, alpha));
            }
            if (active) {
                D2D1_RECT_F edge = {shape.left + 0.5f, shape.top + 0.5f,
                                    shape.right - 0.5f, shape.bottom - 0.5f};
                float edgeRadius = std::max(0.f, radius - 0.5f);
                t->DrawRoundedRectangle(
                    D2D1::RoundedRect(edge, edgeRadius, edgeRadius),
                    use(ink, 0.08f), 1);
                if (style == TabStyle::PillAccent) {
                    float length =
                        std::min(24 * px, (shape.right - shape.left) / 2);
                    float middle = (shape.left + shape.right) / 2;
                    D2D1_RECT_F line = {middle - length / 2,
                                        shape.bottom - 3 * px,
                                        middle + length / 2, shape.bottom};
                    t->FillRoundedRectangle(
                        D2D1::RoundedRect(line, 1.5f * px, 1.5f * px),
                        use(tabColor, 1));
                }
            }
        } else if (style == TabStyle::Browser) {
            if (active || hot || hasColor) {
                // Rounded at the top only: the bottom is cut off.
                shape.top += 4 * px;
                t->PushAxisAlignedClip(shape, D2D1_ANTIALIAS_MODE_ALIASED);
                shape.bottom += radius + 1;
                float alpha = dark ? (active ? 0.12f : 0.05f)
                                   : (active ? 0.8f : 0.35f);
                t->FillRoundedRectangle(
                    D2D1::RoundedRect(shape, radius, radius),
                    hasColor
                        ? use(tabColor, active ? 0.55f : hot ? 0.45f : 0.35f)
                        : use(white, alpha));
                t->PopAxisAlignedClip();
            }
        } else if (style == TabStyle::Underline) {
            if (hot && !active) {
                t->FillRectangle(full, use(ink, 0.05f));
            }
            if (active || hasColor) {
                float height = (active ? 3 : 2) * px;
                D2D1_RECT_F line = {full.left + 6 * px, full.bottom - height,
                                    full.right - 6 * px, full.bottom};
                t->FillRoundedRectangle(
                    D2D1::RoundedRect(line, height / 2, height / 2),
                    use(tabColor, active ? 1 : 0.6f));
            }
        } else if (hasColor) {
            D2D1_RECT_F line = {full.left + 8 * px, full.bottom - 2 * px,
                                full.right - 8 * px, full.bottom};
            t->FillRectangle(line, use(tabColor, active ? 1 : 0.6f));
        }

        // A line after this tab, unless it touches a highlighted one.
        auto highlighted = [&](int tab) {
            return style != TabStyle::Minimal &&
                   (tab == selected || tab == hover);
        };
        if (g_settings.separators && i + 1 < count && !highlighted(i) &&
            !highlighted(i + 1)) {
            float middle = (full.top + full.bottom) / 2;
            float half = 8 * px;
            D2D1_RECT_F line = {full.right - 1, std::floor(middle - half),
                                full.right, std::floor(middle + half)};
            t->FillRectangle(line, use(ink, 0.15f));
        }

        // Buttons.
        float textRight = full.right - 8 * px;
        bool hasCloseButton = std::any_of(
            capture.images.begin(), capture.images.end(),
            [&](const CapturedImage& image) {
                return image.list != iconList &&
                       g_imageList.GetImageCount(image.list) != 7;
            });
        for (const CapturedImage& image : capture.images) {
            POINT center = {(image.rect.left + image.rect.right) / 2,
                            (image.rect.top + image.rect.bottom) / 2};
            if (image.list == iconList || !PtInRect(&item, center)) {
                continue;
            }
            // The close button has 5 images and the pin button has 7. Image 2
            // is for the pointer being over the button. 4 is the pressed close
            // button or the pin of a pinned tab (5 if the pointer is over it),
            // and 6 is no pin button.
            bool isPin = g_imageList.GetImageCount(image.list) == 7;
            bool pinned = isPin && (image.index == 4 || image.index == 5);
            bool pressed = !isPin && image.index == 4;
            bool hotButton = image.index == 2 || (isPin && image.index == 5);
            bool visible = active || hot ||
                           (isPin ? pinned : g_settings.closeAlways);
            if (!visible || (isPin && image.index == 6)) {
                continue;
            }

            // Notepad++ draws the buttons a bit off from where it takes clicks.
            // Use the latter: see TabButtonZone::getButtonRectFrom.
            float size = (float)(image.rect.right - image.rect.left);
            float border = std::floor((full.bottom - full.top - size + 1) / 2);
            float x = full.right - border - size;
            if (isPin && hasCloseButton) {
                x -= size + (IsNppDark() ? 4 : 8) * px;
            }
            float grow = std::max(0.f, (20 * px - size) / 2);
            D2D1_RECT_F button = {x - grow, full.top + border - grow,
                                  x + size + grow,
                                  full.top + border + size + grow};
            textRight = std::min(textRight, button.left);
            if (hotButton || pressed) {
                t->FillRoundedRectangle(
                    D2D1::RoundedRect(button, 4 * px, 4 * px),
                    use(ink, pressed ? 0.07f : 0.12f));
            }
            float alpha = hotButton || pressed ? 0.95f : active ? 0.75f : 0.55f;
            if (IDWriteTextFormat* format = isPin ? pinFormat : closeFormat) {
                t->DrawText(isPin ? (pinned ? kGlyphPinned : kGlyphPin)
                                  : kGlyphClose,
                            1, format, button,
                            pinned ? use(accent, 1) : use(ink, alpha));
            }
        }

        // File state. Image 1 is for unsaved changes. 2 and up are for
        // read-only and monitored files, which keep their icon.
        float left = full.left + 12 * px;
        bool nppIcon = iconList && info.iImage >= 0 &&
                       (g_settings.tabIcon == TabIcon::Default ||
                        (g_settings.tabIcon == TabIcon::Dot &&
                         info.iImage >= 2));
        if (nppIcon) {
            int cx = 0;
            int cy = 0;
            g_imageList.GetIconSize(iconList, &cx, &cy);
            icons.push_back({info.iImage, (int)(left - 2 * px),
                             (int)(item.top + item.bottom - cy) / 2});
            left += cx + 3 * px;
        } else if (g_settings.tabIcon == TabIcon::Dot && info.iImage == 1) {
            float middle = (full.top + full.bottom) / 2;
            float textAlpha = active ? 1.f : hot ? 0.9f : 0.68f;
            t->FillEllipse(
                D2D1::Ellipse({left + 3 * px, middle}, 3 * px, 3 * px),
                g_settings.dotColor == DotColor::Text ? use(ink, textAlpha)
                : g_settings.dotColor == DotColor::Custom
                    ? use(g_settings.dotCustom, 1)
                    : use(accent, 1));
            left += 12 * px;
        }

        std::wstring label = DecodeTabLabel(text);
        if (textFormat && textRight > left) {
            float alpha = active ? 1.f : hot ? 0.9f : 0.68f;
            D2D1_RECT_F box = {left, full.top, textRight, full.bottom - px};
            t->DrawText(label.c_str(), (UINT32)label.size(), textFormat, box,
                        use(ink, alpha), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
    }

    if (clipped) {
        t->PopAxisAlignedClip();
    }
    HRESULT hr = t->EndDraw();
    SafeRelease(brush);
    SafeRelease(textFormat);
    SafeRelease(closeFormat);
    SafeRelease(pinFormat);
    if (FAILED(hr)) {
        SafeRelease(g_tabTarget);
        return;
    }

    for (const PendingIcon& icon : icons) {
        g_imageList.Draw(iconList, icon.index, buffer.dc, icon.x, icon.y,
                         ILD_TRANSPARENT);
    }

    BitBlt(hdc, 0, 0, buffer.width, buffer.height, buffer.dc, 0, 0, SRCCOPY);
}

bool g_ownPaint;  // The mod painted this: don't change the alpha afterwards.

void PaintTabBar(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    if (!hdc) {
        return;
    }

    RECT client;
    GetClientRect(hwnd, &client);
    RECT strip = {0, 0, client.right, 0};
    int count = (int)SendMessageW(hwnd, TCM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < count; i++) {
        RECT item{};
        SendMessageW(hwnd, TCM_GETITEMRECT, i, (LPARAM)&item);
        strip.bottom = std::max(strip.bottom, item.bottom);
    }
    strip.bottom = std::min(strip.bottom, client.bottom);

    // The tab bar doesn't clip its children, so it would paint over the
    // scroll buttons, which aren't always painted again after it.
    HWND arrows = FindWindowExW(hwnd, nullptr, UPDOWN_CLASSW, nullptr);
    if (arrows && IsWindowVisible(arrows)) {
        RECT rc;
        GetWindowRect(arrows, &rc);
        MapWindowPoints(nullptr, hwnd, (POINT*)&rc, 2);
        ExcludeClipRect(hdc, rc.left, rc.top, rc.right, rc.bottom);
    }

    RECT rest = client;
    rest.top = strip.bottom;
    FillPixels(hdc, rest, ToPixel(ChromeColor()));
    if (!IsRectEmpty(&strip)) {
        DrawTabStrip(hwnd, hdc, strip);
    }

    g_ownPaint = true;
    EndPaint(hwnd, &ps);
    g_ownPaint = false;
}

// Notepad++ uses 6, 10 or 16, depending on how many buttons the tabs have.
int StyledTabPadding(HWND hwnd, const TabBar* bar) {
    int padding = bar->nppPadding >= Dp(hwnd, 14)  ? 15
                  : bar->nppPadding >= Dp(hwnd, 8) ? 13
                                                   : 8;
    if (g_settings.tabIcon == TabIcon::Default) {
        padding += 4;
    }
    if (GetWindowLongPtrW(hwnd, GWL_STYLE) & TCS_MULTILINE) {
        // Counted two times instead of three.
        padding = padding * 3 / 2;
    }
    return Dp(hwnd, padding);
}

void SetTabMetrics(HWND hwnd, int width, int height, int padding) {
    DefSubclassProc(hwnd, TCM_SETPADDING, 0, MAKELPARAM(padding, 0));
    // The tabs are only measured again if the size changes.
    DefSubclassProc(hwnd, TCM_SETITEMSIZE, 0, MAKELPARAM(width, height + 1));
    DefSubclassProc(hwnd, TCM_SETITEMSIZE, 0, MAKELPARAM(width, height));
}

void ApplyTabSize(HWND hwnd, TabBar* bar, bool styled) {
    if (!bar->nppHeight) {
        // The mod was loaded after Notepad++ set these. Find them out.
        RECT item{};
        if (!SendMessageW(hwnd, TCM_GETITEMRECT, 0, (LPARAM)&item)) {
            return;
        }
        bar->nppHeight = item.bottom - item.top;
        bar->nppWidth = Dp(hwnd, 45);
        int width = item.right - item.left;
        // The padding is counted two or three times, depending on the icon.
        auto widthFor = [&](int padding) {
            SetTabMetrics(hwnd, bar->nppWidth, bar->nppHeight, padding);
            SendMessageW(hwnd, TCM_GETITEMRECT, 0, (LPARAM)&item);
            return (int)(item.right - item.left);
        };
        int width100 = widthFor(100);
        int times = std::max(1, (width100 - widthFor(50)) / 50);
        bar->nppPadding =
            std::clamp(100 - (width100 - width) / times, 0, 100);
        Wh_Log(L"Tabs: height %d, padding %d", bar->nppHeight, bar->nppPadding);
    }

    bar->styled = styled;
    int height = styled && g_settings.tabHeight ? Dp(hwnd, g_settings.tabHeight)
                                                : bar->nppHeight;
    SetTabMetrics(hwnd, bar->nppWidth, height,
                  styled ? StyledTabPadding(hwnd, bar) : bar->nppPadding);
}

LRESULT CALLBACK TabSubclassProc(HWND hwnd,
                                 UINT msg,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        g_tabBars.erase(hwnd);
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    auto it = g_tabBars.find(hwnd);
    if (it == g_tabBars.end()) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    TabBar* bar = &it->second;

    if (msg == g_controlMsg) {
        bool styled = wParam == kRefresh && IsTabStyled(hwnd);
        if (styled || bar->styled) {
            ApplyTabSize(hwnd, bar, styled);
        }
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;
    }
    if (!g_active) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    auto setHover = [&](int hover) {
        if (bar->hover != hover) {
            bar->hover = hover;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    };

    switch (msg) {
        case WM_PAINT:
            if (IsTabStyled(hwnd)) {
                PaintTabBar(hwnd);
                return 0;
            }
            break;

        case WM_ERASEBKGND:
            if (IsTabStyled(hwnd)) {
                return 1;
            }
            break;

        case WM_NCHITTEST: {
            HWND root = GetAncestor(hwnd, GA_ROOT);
            RECT buttons;
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (g_active && g_settings.topSpace != TopSpace::Default &&
                GetCaptionButtons(root, &buttons) && PtInRect(&buttons, pt)) {
                return HTTRANSPARENT;
            }
            break;
        }

        case TCM_SETITEMSIZE:
            bar->nppWidth = GET_X_LPARAM(lParam);
            bar->nppHeight = GET_Y_LPARAM(lParam);
            if (bar->styled && g_settings.tabHeight) {
                lParam = MAKELPARAM(bar->nppWidth,
                                    Dp(hwnd, g_settings.tabHeight));
            }
            break;

        case TCM_SETPADDING:
            bar->nppPadding = GET_X_LPARAM(lParam);
            if (bar->styled) {
                lParam = MAKELPARAM(StyledTabPadding(hwnd, bar),
                                    GET_Y_LPARAM(lParam));
            }
            break;

        case WM_MOUSEMOVE: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            setHover(TabAt(hwnd, {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)}));
            return result;
        }

        case WM_MOUSELEAVE:
            setHover(-1);
            break;

        case WM_STYLECHANGED:
            // Vertical or multi-line tabs were turned on or off.
            if (((STYLESTRUCT*)lParam)->styleOld !=
                ((STYLESTRUCT*)lParam)->styleNew) {
                PostMessageW(hwnd, g_controlMsg, kRefresh, 0);
            }
            break;

        case TCM_SETCURSEL:
        case TCM_DELETEITEM: {
            // The tab control only redraws the two tabs, but the lines next to
            // them change as well.
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hwnd, nullptr, FALSE);
            return result;
        }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Windows that the mod paints itself, apart from the tabs

struct OwnPaint {
    ID2D1RenderTarget* t;
    ID2D1SolidColorBrush* brush;
    RECT client;
    float px;
    bool dark;
    COLORREF ink;

    ID2D1SolidColorBrush* use(COLORREF color, float alpha) {
        brush->SetColor(MakeColor(color, alpha));
        return brush;
    }
};

// Handles WM_PAINT with a Direct2D target that keeps the alpha.
template <typename Draw>
void PaintOwn(HWND hwnd, Draw&& draw) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    if (!hdc) {
        return;
    }
    RECT client;
    GetClientRect(hwnd, &client);
    if (!IsRectEmpty(&client) && EnsureFactories() && EnsureDCTarget()) {
        MemoryBitmap buffer(hdc, client.right, client.bottom);
        ID2D1SolidColorBrush* brush = nullptr;
        if (buffer &&
            SUCCEEDED(g_tabTarget->BindDC(buffer.dc, &client)) &&
            SUCCEEDED(g_tabTarget->CreateSolidColorBrush(Color{0, 0, 0, 1},
                                                         &brush))) {
            bool dark = IsDarkWindow();
            OwnPaint paint{g_tabTarget,
                           brush,
                           client,
                           (float)GetDpiForWindow(hwnd) / 96,
                           dark,
                           dark ? RGB(255, 255, 255) : RGB(0, 0, 0)};
            g_tabTarget->BeginDraw();
            g_tabTarget->Clear(ChromeColor());
            g_tabTarget->SetTextAntialiasMode(
                D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            draw(paint);
            HRESULT hr = g_tabTarget->EndDraw();
            SafeRelease(brush);
            if (SUCCEEDED(hr)) {
                // A fully transparent background is 0, which is also GDI's
                // black. Use the mod's own value for it.
                GdiFlush();
                DWORD chrome = ToPixel(ChromeColor());
                for (DWORD *p = buffer.bits,
                           *end = p + (size_t)client.right * client.bottom;
                     p < end; p++) {
                    if (!*p) {
                        *p = chrome;
                    }
                }
                BitBlt(hdc, 0, 0, client.right, client.bottom, buffer.dc, 0, 0,
                       SRCCOPY);
            } else {
                SafeRelease(g_tabTarget);
            }
        }
    }
    g_ownPaint = true;
    EndPaint(hwnd, &ps);
    g_ownPaint = false;
}

IDWriteTextFormat* CreateWindowTextFormat(HWND hwnd, float px, float scale) {
    LOGFONTW lf{};
    auto font = (HFONT)SendMessageW(hwnd, WM_GETFONT, 0, 0);
    if (!font || !GetObjectW(font, sizeof(lf), &lf)) {
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
        lf.lfHeight = -lroundf(12 * px);
    }
    float size = lf.lfHeight < 0 ? (float)-lf.lfHeight
                 : lf.lfHeight   ? lf.lfHeight * 0.75f
                                 : 12 * px;
    return CreateTextFormat(lf.lfFaceName, size * scale, DWRITE_FONT_WEIGHT_NORMAL,
                            false, false);
}

// ---------------------------------------------------------------------------
// The buttons that scroll the tabs (an up-down control in the tab bar)

constexpr WCHAR kGlyphLeft[] = L"\uE76B";
constexpr WCHAR kGlyphRight[] = L"\uE76C";

struct Arrows {
    int hover = 0;  // The button under the pointer: 0, 1 or 2.
    // Where the tabs put the control, before the mod lined it up with them.
    bool moved = false;
    int nppTop = 0;
    int nppHeight = 0;
};

std::map<HWND, Arrows> g_arrows;

bool ModernArrows() {
    return g_settings.arrows != ArrowStyle::Default;
}

// The rows of the tabs, in the coordinates of the tab bar.
bool GetTabRow(HWND tabs, RECT* row) {
    int selected = (int)SendMessageW(tabs, TCM_GETCURSEL, 0, 0);
    return SendMessageW(tabs, TCM_GETITEMRECT, std::max(selected, 0),
                        (LPARAM)row) != 0;
}

void PaintArrows(HWND hwnd, int hover) {
    int low = 0;
    int high = 0;
    SendMessageW(hwnd, UDM_GETRANGE32, (WPARAM)&low, (LPARAM)&high);
    int position = (int)SendMessageW(hwnd, UDM_GETPOS32, 0, 0);
    bool pressed = GetCapture() == hwnd && GetKeyState(VK_LBUTTON) < 0;
    const ArrowStyle style = g_settings.arrows;

    PaintOwn(hwnd, [&](OwnPaint& p) {
        IDWriteTextFormat* format = CreateTextFormat(
            L"Segoe Fluent Icons", 10 * p.px, DWRITE_FONT_WEIGHT_NORMAL,
            false, true);
        // The same inset as the pills of the tabs, so both line up.
        float right = (float)p.client.right - 2 * p.px;
        float left = 2 * p.px;
        float top = 3 * p.px;
        float bottom = p.client.bottom - 3 * p.px;
        float extra = (bottom - top) - 28 * p.px;
        if (extra > 0) {
            top += extra / 2;
            bottom -= extra / 2;
        }
        // Square buttons, at the right end.
        float gap = style == ArrowStyle::Separate ? 2 * p.px : 0;
        if (style == ArrowStyle::Grouped || style == ArrowStyle::Separate) {
            float side = std::min(bottom - top, (right - left - gap) / 2);
            top += (bottom - top - side) / 2;
            bottom = top + side;
            left = right - 2 * side - gap;
        }
        float height = bottom - top;
        float radius = std::min(g_settings.tabRadius * p.px, height / 2);

        if (style == ArrowStyle::Grouped) {
            D2D1_RECT_F group = {left, top, right, bottom};
            p.t->FillRoundedRectangle(D2D1::RoundedRect(group, radius, radius),
                                      p.use(p.ink, p.dark ? 0.06f : 0.04f));
            D2D1_RECT_F edge = {left + 0.5f, top + 0.5f, right - 0.5f,
                                bottom - 0.5f};
            p.t->DrawRoundedRectangle(
                D2D1::RoundedRect(edge, std::max(0.f, radius - 0.5f),
                                  std::max(0.f, radius - 0.5f)),
                p.use(p.ink, 0.08f), 1);
            float middle = std::round((left + right) / 2);
            p.t->FillRectangle(
                D2D1::RectF(middle, top + height / 4, middle + 1,
                            bottom - height / 4),
                p.use(p.ink, 0.12f));
        }

        float width = (right - left - gap) / 2;
        for (int button = 1; button <= 2; button++) {
            bool enabled = button == 1 ? position > low : position < high;
            bool hot = enabled && hover == button;
            D2D1_RECT_F rc = button == 1
                                 ? D2D1::RectF(left, top, left + width, bottom)
                                 : D2D1::RectF(right - width, top, right,
                                               bottom);
            switch (style) {
                case ArrowStyle::Grouped: {
                    if (hot) {
                        D2D1_RECT_F inner = {rc.left + 2 * p.px,
                                             rc.top + 2 * p.px,
                                             rc.right - 2 * p.px,
                                             rc.bottom - 2 * p.px};
                        float r = std::max(0.f, radius - 2 * p.px);
                        p.t->FillRoundedRectangle(
                            D2D1::RoundedRect(inner, r, r),
                            p.use(p.ink, pressed ? 0.12f : 0.08f));
                    }
                    break;
                }
                case ArrowStyle::Separate:
                case ArrowStyle::Plain: {
                    D2D1_RECT_F box = rc;
                    if (style == ArrowStyle::Plain) {
                        box.left += 1 * p.px;
                        box.right -= 1 * p.px;
                    }
                    float alpha = hot ? (pressed ? 0.14f : 0.1f)
                                  : style == ArrowStyle::Separate
                                      ? (p.dark ? 0.05f : 0.035f)
                                      : 0;
                    if (alpha > 0) {
                        p.t->FillRoundedRectangle(
                            D2D1::RoundedRect(box, radius, radius),
                            p.use(p.ink, alpha));
                    }
                    break;
                }
                case ArrowStyle::Circles: {
                    float size = std::min(height, rc.right - rc.left - 2 * p.px);
                    D2D1_POINT_2F center = {(rc.left + rc.right) / 2,
                                            (rc.top + rc.bottom) / 2};
                    p.t->FillEllipse(
                        D2D1::Ellipse(center, size / 2, size / 2),
                        p.use(p.ink, hot ? (pressed ? 0.16f : 0.12f)
                                         : (p.dark ? 0.06f : 0.04f)));
                    break;
                }
                case ArrowStyle::Default:
                    break;
            }
            if (format) {
                PCWSTR glyph = button == 1 ? kGlyphLeft : kGlyphRight;
                p.t->DrawText(glyph, 1, format, rc,
                              p.use(p.ink, !enabled ? 0.3f
                                           : hot    ? 1.f
                                                    : 0.8f));
            }
        }
        SafeRelease(format);
    });
}

// Gives the control the height of the tabs, so the buttons can be as tall as
// them and centered on them.
void AlignArrows(HWND hwnd, Arrows* arrows, WINDOWPOS* pos) {
    if (!ModernArrows() || !g_active) {
        return;
    }
    RECT row{};
    if (!GetTabRow(GetParent(hwnd), &row) || row.bottom <= row.top) {
        return;
    }
    if (!arrows->moved || pos->y != row.top ||
        pos->cy != row.bottom - row.top) {
        arrows->nppTop = pos->y;
        arrows->nppHeight = pos->cy;
    }
    arrows->moved = true;
    pos->y = row.top;
    pos->cy = row.bottom - row.top;
}

// Places the control again: lined up with the tabs, or where the tabs put it.
void PlaceArrows(HWND hwnd) {
    auto it = g_arrows.find(hwnd);
    if (it == g_arrows.end()) {
        return;
    }
    RECT rc;
    GetWindowRect(hwnd, &rc);
    MapWindowPoints(nullptr, GetParent(hwnd), (POINT*)&rc, 2);
    int top = rc.top;
    int height = rc.bottom - rc.top;
    if ((!ModernArrows() || !g_active) && it->second.moved) {
        it->second.moved = false;
        top = it->second.nppTop;
        height = it->second.nppHeight;
    }
    SetWindowPos(hwnd, nullptr, rc.left, top, rc.right - rc.left, height,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    InvalidateRect(hwnd, nullptr, TRUE);
}

LRESULT CALLBACK ArrowsSubclassProc(HWND hwnd,
                                    UINT msg,
                                    WPARAM wParam,
                                    LPARAM lParam,
                                    DWORD_PTR) {
    if (msg == WM_NCDESTROY) {
        g_arrows.erase(hwnd);
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    auto it = g_arrows.find(hwnd);
    if (it == g_arrows.end()) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    Arrows* arrows = &it->second;
    if (msg == WM_WINDOWPOSCHANGING) {
        auto pos = (WINDOWPOS*)lParam;
        if (!(pos->flags & (SWP_NOMOVE | SWP_NOSIZE))) {
            AlignArrows(hwnd, arrows, pos);
        }
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    if (msg == WM_NCHITTEST && g_active &&
        g_settings.topSpace != TopSpace::Default) {
        // Below the window buttons: let them have it.
        RECT buttons;
        POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        if (GetCaptionButtons(GetAncestor(hwnd, GA_ROOT), &buttons) &&
            PtInRect(&buttons, pt)) {
            return HTTRANSPARENT;
        }
    }
    if (!g_active || !ModernArrows()) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_PAINT:
            PaintArrows(hwnd, arrows->hover);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_MOUSEMOVE: {
            RECT rc;
            GetClientRect(hwnd, &rc);
            int hover = GET_X_LPARAM(lParam) < rc.right / 2 ? 1 : 2;
            if (arrows->hover != hover) {
                arrows->hover = hover;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&track);
            break;
        }

        case WM_MOUSELEAVE:
            arrows->hover = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_LBUTTONUP:
        case WM_CAPTURECHANGED:
        case UDM_SETPOS:
        case UDM_SETPOS32:
        case UDM_SETRANGE:
        case UDM_SETRANGE32: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hwnd, nullptr, FALSE);
            return result;
        }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void AttachArrows(HWND hwnd) {
    if (IsClass(hwnd, UPDOWN_CLASSW) && g_tabBars.contains(GetParent(hwnd)) &&
        g_arrows.try_emplace(hwnd).second) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ArrowsSubclassProc,
                                                      0);
        PlaceArrows(hwnd);
    }
}

// ---------------------------------------------------------------------------
// Document List panel

struct FileList {
    bool applied = false;
    LONG_PTR nppStyle = 0;
    HIMAGELIST nppImages = nullptr;
    HIMAGELIST rowImages = nullptr;  // Empty, only sets the row height.
    int hover = -1;
};

std::map<HWND, FileList> g_fileLists;

// The style of the list of VerticalFileSwitcherListView.cpp.
bool IsDocumentList(HWND hwnd) {
    constexpr LONG_PTR kStyle = LVS_REPORT | LVS_AUTOARRANGE |
                                LVS_SHAREIMAGELISTS | LVS_SHOWSELALWAYS;
    return IsClass(hwnd, WC_LISTVIEWW) &&
           (GetWindowLongPtrW(hwnd, GWL_STYLE) & (kStyle | LVS_TYPEMASK)) ==
               kStyle &&
           IsClass(GetParent(hwnd), L"#32770");
}

void ApplyFileList(HWND hwnd, FileList* list) {
    bool modern = g_active && g_settings.modernDocumentList &&
                  (SendMessageW(hwnd, LVM_GETEXTENDEDLISTVIEWSTYLE, 0, 0) &
                   LVS_EX_BORDERSELECT);
    if (modern == list->applied) {
        InvalidateRect(hwnd, nullptr, TRUE);
        return;
    }
    list->applied = modern;
    if (modern) {
        list->nppStyle = GetWindowLongPtrW(hwnd, GWL_STYLE);
        SetWindowLongPtrW(hwnd, GWL_STYLE,
                          (list->nppStyle & ~WS_BORDER) | LVS_NOCOLUMNHEADER);
        list->nppImages =
            (HIMAGELIST)SendMessageW(hwnd, LVM_GETIMAGELIST, LVSIL_SMALL, 0);
        if (!list->rowImages) {
            list->rowImages =
                g_imageList.Create(1, Dp(hwnd, 26), ILC_COLOR32, 0, 1);
        }
        DefSubclassProc(hwnd, LVM_SETIMAGELIST, LVSIL_SMALL,
                        (LPARAM)list->rowImages);
    } else {
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        style = (style & ~(WS_BORDER | LVS_NOCOLUMNHEADER)) |
                (list->nppStyle & (WS_BORDER | LVS_NOCOLUMNHEADER));
        SetWindowLongPtrW(hwnd, GWL_STYLE, style);
        DefSubclassProc(hwnd, LVM_SETIMAGELIST, LVSIL_SMALL,
                        (LPARAM)list->nppImages);
    }
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
    InvalidateRect(hwnd, nullptr, TRUE);
}

constexpr WCHAR kGlyphLock[] = L"\uE72E";
constexpr WCHAR kGlyphView[] = L"\uE890";

void PaintFileList(HWND hwnd, const FileList* list) {
    PaintOwn(hwnd, [&](OwnPaint& p) {
        IDWriteTextFormat* format = CreateWindowTextFormat(hwnd, p.px, 1);
        IDWriteTextFormat* small = CreateWindowTextFormat(hwnd, p.px, 0.9f);
        IDWriteTextFormat* glyphs = CreateTextFormat(
            L"Segoe Fluent Icons", 11 * p.px, DWRITE_FONT_WEIGHT_NORMAL,
            false, true);
        const COLORREF accent = AccentColor(p.dark);

        // Group headers, when both views are used.
        if (small && SendMessageW(hwnd, LVM_ISGROUPVIEWENABLED, 0, 0)) {
            int groups = (int)SendMessageW(hwnd, LVM_GETGROUPCOUNT, 0, 0);
            for (int i = 0; i < groups; i++) {
                WCHAR header[128]{};
                LVGROUP group{};
                group.cbSize = sizeof(group);
                group.mask = LVGF_HEADER | LVGF_GROUPID;
                group.pszHeader = header;
                group.cchHeader = ARRAYSIZE(header) - 1;
                if (!SendMessageW(hwnd, LVM_GETGROUPINFOBYINDEX, i,
                                  (LPARAM)&group) ||
                    !header[0]) {
                    continue;
                }
                RECT rc{};
                rc.top = LVGGR_HEADER;
                SendMessageW(hwnd, LVM_GETGROUPRECT, group.iGroupId,
                             (LPARAM)&rc);
                D2D1_RECT_F box = {rc.left + 12 * p.px, (float)rc.top,
                                   (float)rc.right, (float)rc.bottom};
                p.t->DrawText(header, (UINT32)wcslen(header), small, box,
                              p.use(p.ink, 0.55f),
                              D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }

        HWND header = (HWND)SendMessageW(hwnd, LVM_GETHEADER, 0, 0);
        int columns = header ? Header_GetItemCount(header) : 1;
        int count = (int)SendMessageW(hwnd, LVM_GETITEMCOUNT, 0, 0);
        for (int i = 0; i < count; i++) {
            RECT rc{};
            rc.left = LVIR_BOUNDS;
            if (!SendMessageW(hwnd, LVM_GETITEMRECT, i, (LPARAM)&rc) ||
                rc.bottom <= 0 || rc.top >= p.client.bottom) {
                continue;
            }
            bool selected =
                SendMessageW(hwnd, LVM_GETITEMSTATE, i, LVIS_SELECTED) != 0;
            bool hot = i == list->hover;

            D2D1_RECT_F row = {4 * p.px, rc.top + 1 * p.px,
                               p.client.right - 4 * p.px,
                               rc.bottom - 1 * p.px};
            if (selected || hot) {
                p.t->FillRoundedRectangle(
                    D2D1::RoundedRect(row, 4 * p.px, 4 * p.px),
                    p.use(p.ink, selected ? (p.dark ? 0.09f : 0.06f)
                                          : (p.dark ? 0.05f : 0.035f)));
            }
            if (selected) {
                float middle = (row.top + row.bottom) / 2;
                float half = std::min(8 * p.px, (row.bottom - row.top) / 2 - 2);
                D2D1_RECT_F bar = {row.left, middle - half, row.left + 3 * p.px,
                                   middle + half};
                p.t->FillRoundedRectangle(
                    D2D1::RoundedRect(bar, 1.5f * p.px, 1.5f * p.px),
                    p.use(accent, 1));
            }

            LVITEMW item{};
            item.mask = LVIF_IMAGE;
            item.iItem = i;
            SendMessageW(hwnd, LVM_GETITEMW, 0, (LPARAM)&item);
            float iconX = rc.left + 15 * p.px;
            float middle = (row.top + row.bottom) / 2;
            if (item.iImage == 1) {
                p.t->FillEllipse(
                    D2D1::Ellipse({iconX, middle}, 3 * p.px, 3 * p.px),
                    g_settings.dotColor == DotColor::Text
                        ? p.use(p.ink, selected || hot ? 1.f : 0.82f)
                    : g_settings.dotColor == DotColor::Custom
                        ? p.use(g_settings.dotCustom, 1)
                        : p.use(accent, 1));
            } else if ((item.iImage == 2 || item.iImage == 3) && glyphs) {
                D2D1_RECT_F box = {iconX - 8 * p.px, row.top, iconX + 8 * p.px,
                                   row.bottom};
                p.t->DrawText(item.iImage == 2 ? kGlyphLock : kGlyphView, 1,
                              glyphs, box, p.use(p.ink, 0.6f));
            }

            float left = rc.left + 25 * p.px;
            float x = (float)rc.left;
            for (int column = 0; column < columns && format; column++) {
                float width =
                    (float)SendMessageW(hwnd, LVM_GETCOLUMNWIDTH, column, 0);
                WCHAR text[MAX_PATH]{};
                LVITEMW sub{};
                sub.iSubItem = column;
                sub.pszText = text;
                sub.cchTextMax = ARRAYSIZE(text) - 1;
                int length = (int)SendMessageW(hwnd, LVM_GETITEMTEXTW, i,
                                               (LPARAM)&sub);
                // The last column may use the room of the icon.
                float right = column + 1 < columns
                                  ? std::min(x + width, row.right)
                                  : row.right;
                D2D1_RECT_F box = {column ? x + 4 * p.px : left, row.top,
                                   right - 6 * p.px, row.bottom};
                if (length > 0 && box.right > box.left) {
                    p.t->DrawText(
                        text, length, column ? small : format, box,
                        p.use(p.ink, column ? 0.55f
                                     : selected || hot ? 1.f
                                                       : 0.82f),
                        D2D1_DRAW_TEXT_OPTIONS_CLIP);
                }
                x += width;
            }
        }

        // A line on the side of the editor, as the panel has no border.
        if (HWND main = GetAncestor(hwnd, GA_ROOT)) {
            RECT panel{};
            RECT window{};
            GetWindowRect(hwnd, &panel);
            GetWindowRect(main, &window);
            bool onLeft = panel.left + panel.right < window.left + window.right;
            float x = onLeft ? p.client.right - 1.f : 0.f;
            p.t->FillRectangle(
                D2D1::RectF(x, 0, x + 1, (float)p.client.bottom),
                p.use(p.ink, 0.15f));
        }
        SafeRelease(format);
        SafeRelease(small);
        SafeRelease(glyphs);
    });
}

LRESULT CALLBACK FileListSubclassProc(HWND hwnd,
                                      UINT msg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      DWORD_PTR) {
    auto it = g_fileLists.find(hwnd);
    if (msg == WM_NCDESTROY) {
        if (it != g_fileLists.end()) {
            if (it->second.rowImages) {
                g_imageList.Destroy(it->second.rowImages);
            }
            g_fileLists.erase(it);
        }
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    if (it == g_fileLists.end()) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }
    FileList* list = &it->second;
    if (msg == g_controlMsg) {
        ApplyFileList(hwnd, list);
        return 0;
    }
    if (!list->applied) {
        // Notepad++ sets the extended style after creating the list.
        if (msg == WM_PAINT && g_active && g_settings.modernDocumentList) {
            ApplyFileList(hwnd, list);
        }
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    auto setHover = [&](int hover) {
        if (list->hover != hover) {
            list->hover = hover;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    };

    switch (msg) {
        case WM_PAINT:
            PaintFileList(hwnd, list);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case LVM_SETIMAGELIST:
            if (wParam == LVSIL_SMALL) {
                auto previous = (LRESULT)list->nppImages;
                list->nppImages = (HIMAGELIST)lParam;
                return previous;
            }
            break;

        case WM_MOUSEMOVE: {
            LVHITTESTINFO hit{};
            hit.pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int item = (int)SendMessageW(hwnd, LVM_HITTEST, 0, (LPARAM)&hit);
            setHover(item);
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&track);
            break;
        }

        case WM_MOUSELEAVE:
            setHover(-1);
            break;

        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case WM_VSCROLL:
        case WM_MOUSEWHEEL: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            InvalidateRect(hwnd, nullptr, FALSE);
            return result;
        }
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void AttachFileList(HWND hwnd) {
    if (IsDocumentList(hwnd) && g_fileLists.try_emplace(hwnd).second) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd,
                                                      FileListSubclassProc, 0);
        InvalidateRect(hwnd, nullptr, TRUE);
    }
}

// ---------------------------------------------------------------------------
// Everything else in the window (toolbar, status bar, panels): turn the
// background color into alpha after it was painted

// Returns false if the pixels of the window should be left alone.
bool GetKeyColors(HWND hwnd, std::vector<COLORREF>* keys) {
    if (!g_glass || GetAncestor(hwnd, GA_ROOT) != g_mainWnd) {
        return false;
    }
    if (IsClass(hwnd, L"Scintilla") &&
        SendMessageW(hwnd, SCI_GETTECHNOLOGY, 0, 0)) {
        return false;  // Drawn by Direct2D.
    }

    bool panel = false;
    for (HWND w = hwnd; w && w != g_mainWnd; w = GetParent(w)) {
        if (IsClass(w, L"#32770") || IsClass(w, L"dockingManager")) {
            panel = true;
            break;
        }
    }
    if (panel && !g_settings.transparentPanels) {
        return true;
    }

    if (IsNppDark()) {
        NppDarkColors colors = GetNppDarkColors();
        keys->push_back(colors.background);
        keys->push_back(colors.pureBackground);
    } else {
        keys->push_back(GetSysColor(COLOR_3DFACE));
        keys->push_back(GetSysColor(COLOR_MENU));
        keys->push_back(GetSysColor(COLOR_WINDOW));
    }
    if (panel) {
        // The trees and lists use the background of the code.
        keys->push_back((COLORREF)SendMessageW(
            g_mainWnd, NPPM_GETEDITORDEFAULTBACKGROUNDCOLOR, 0, 0));
    }
    return true;
}

// Dialogs and the splitters of the docked panels are painted by
// DefWindowProc, which doesn't call the hooked EndPaint.
std::set<HWND> g_backgrounds;

LRESULT CALLBACK BackgroundSubclassProc(HWND hwnd,
                                        UINT msg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        DWORD_PTR) {
    LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
    if (msg == WM_NCDESTROY) {
        g_backgrounds.erase(hwnd);
    } else if (msg == WM_ERASEBKGND && g_active) {
        // Child windows also use this message to get what's behind them.
        HDC hdc = (HDC)wParam;
        std::vector<COLORREF> keys;
        RECT rc;
        if (WindowFromDC(hdc) == hwnd && GetKeyColors(hwnd, &keys) &&
            GetClipBox(hdc, &rc) > NULLREGION) {
            KeyPixels(hdc, rc, keys, ToPixel(ChromeColor()));
        }
    }
    return result;
}

void AttachBackground(HWND hwnd) {
    if (!g_backgrounds.contains(hwnd) &&
        (IsClass(hwnd, L"#32770") || IsClass(hwnd, L"nsdockspliter") ||
         IsClass(hwnd, L"wedockspliter"))) {
        g_backgrounds.insert(hwnd);
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            hwnd, BackgroundSubclassProc, 0);
        InvalidateRect(hwnd, nullptr, TRUE);
    }
}

using EndPaint_t = decltype(&EndPaint);
EndPaint_t EndPaint_Original;
BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    if (!g_ownPaint && OnUiThread() && ps && ps->hdc) {
        std::vector<COLORREF> keys;
        if (GetKeyColors(hwnd, &keys)) {
            KeyPixels(ps->hdc, ps->rcPaint, keys, ToPixel(ChromeColor()));
            // Panels can be created at any time and docked later.
            for (HWND w = hwnd; w && w != g_mainWnd; w = GetParent(w)) {
                AttachBackground(w);
            }
        }
    }
    return EndPaint_Original(hwnd, ps);
}

// Edit boxes draw what's typed outside of WM_PAINT.
using ReleaseDC_t = decltype(&ReleaseDC);
ReleaseDC_t ReleaseDC_Original;
int WINAPI ReleaseDC_Hook(HWND hwnd, HDC hdc) {
    if (hwnd && g_glass && OnUiThread() && IsClass(hwnd, L"Edit") &&
        IsWindowVisible(hwnd)) {
        std::vector<COLORREF> keys;
        if (GetKeyColors(hwnd, &keys)) {
            RECT rc;
            GetClientRect(hwnd, &rc);
            KeyPixels(hdc, rc, keys, ToPixel(ChromeColor()));
        }
    }
    return ReleaseDC_Original(hwnd, hdc);
}

// ---------------------------------------------------------------------------
// Main window

// WTNCA_NODRAWICON doesn't hide the icon of Notepad++, and keeps hiding it
// once cleared. So the title bar gets an empty small icon. The space stays:
// the window manager draws the title bar, always with room for an icon.
// Other programs get the real icon from WM_GETICON.
HICON g_blankIcon;
HICON g_nppSmallIcon;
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
        g_nppSmallIcon =
            (HICON)SendMessageW(hwnd, WM_GETICON, ICON_SMALL, 0);
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_blankIcon);
    } else {
        // Without an icon of its own, the window used the one of its class.
        // After WM_SETICON, the title bar no longer falls back to it.
        HICON icon = g_nppSmallIcon
                         ? g_nppSmallIcon
                         : (HICON)GetClassLongPtrW(hwnd, GCLP_HICONSM);
        SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)icon);
        g_nppSmallIcon = nullptr;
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
    DwmSetWindowAttribute(hwnd, kDwmDarkMode, &dark, sizeof(dark));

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
    HRESULT hr = DwmSetWindowAttribute(hwnd, kDwmSystemBackdropType, &backdrop,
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
    DwmSetWindowAttribute(hwnd, kDwmBorderColor, &border, sizeof(border));

    SetTitleVisibility(hwnd, s.hideTitle, s.hideIcon);
}

void ResetWindowAttributes(HWND hwnd) {
    MARGINS margins{};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
    int backdrop = 0;
    DwmSetWindowAttribute(hwnd, kDwmSystemBackdropType, &backdrop,
                          sizeof(backdrop));
    BOOL dark = IsNppDark();
    DwmSetWindowAttribute(hwnd, kDwmDarkMode, &dark, sizeof(dark));
    COLORREF border = kDwmColorDefault;
    DwmSetWindowAttribute(hwnd, kDwmBorderColor, &border, sizeof(border));
    SetTitleVisibility(hwnd, false, false);
}

void RedrawEverything(HWND hwnd) {
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
    // Notepad++ lays out its window for the new height of the tabs. Without a
    // size it uses the current one.
    if (!IsIconic(hwnd)) {
        SendMessageW(hwnd, WM_SIZE, SIZE_RESTORED, 0);
    }
    SendMessageW(hwnd, WM_NCACTIVATE, GetForegroundWindow() == hwnd, 0);
    RedrawWindow(hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

void AttachChildren(HWND mainWnd) {
    EnumChildWindows(
        mainWnd,
        [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
            AttachBackground(hwnd);
            AttachFileList(hwnd);

            // Only the editors and tab bars of the documents, not the ones in
            // panels. They move to a splitter when both views are used.
            HWND parent = GetParent(hwnd);
            if (parent != (HWND)lParam &&
                !IsClass(parent, L"splitterContainer")) {
                return TRUE;
            }
            if (IsClass(hwnd, L"Scintilla")) {
                if (g_editors.try_emplace(hwnd).second) {
                    WindhawkUtils::SetWindowSubclassFromAnyThread(
                        hwnd, EditorSubclassProc, 0);
                }
            } else if (IsClass(hwnd, WC_TABCONTROLW)) {
                if (g_tabBars.try_emplace(hwnd).second) {
                    WindhawkUtils::SetWindowSubclassFromAnyThread(
                        hwnd, TabSubclassProc, 0);
                }
                if (HWND arrows = FindWindowExW(hwnd, nullptr, UPDOWN_CLASSW,
                                                nullptr)) {
                    AttachArrows(arrows);
                }
            }
            return TRUE;
        },
        (LPARAM)mainWnd);
}

void Refresh(HWND hwnd) {
    g_accentColors.loaded = false;
    ClearTextFormats();
    ApplyWindowAttributes(hwnd);
    for (auto& [tabs, bar] : g_tabBars) {
        SendMessageW(tabs, g_controlMsg, kRefresh, 0);
    }
    for (auto& [editor, state] : g_editors) {
        if (state.seen) {
            ApplyEditorSettings(editor, &state);
        }
    }
    for (auto& [list, state] : g_fileLists) {
        SendMessageW(list, g_controlMsg, kRefresh, 0);
    }
    RedrawEverything(hwnd);
    for (auto& [arrows, state] : g_arrows) {
        PlaceArrows(arrows);
    }
}

void Attach(HWND hwnd) {
    g_uiThread = GetCurrentThreadId();
    InstallRuntimeHooks();
    AttachChildren(hwnd);
    g_active = true;
    Refresh(hwnd);
    Wh_Log(L"Attached to %p: %d editors, %d tab bars", hwnd,
           (int)g_editors.size(), (int)g_tabBars.size());
}

void Detach(HWND hwnd) {
    g_active = false;
    g_glass = false;
    for (auto& [tabs, bar] : g_tabBars) {
        SendMessageW(tabs, g_controlMsg, kDetach, 0);
    }
    for (auto& [editor, state] : g_editors) {
        RestoreEditor(editor, &state);
    }
    for (auto& [list, state] : g_fileLists) {
        SendMessageW(list, g_controlMsg, kDetach, 0);
    }
    ResetWindowAttributes(hwnd);
    RedrawEverything(hwnd);
    for (auto& [arrows, state] : g_arrows) {
        PlaceArrows(arrows);
    }
    ClearTextFormats();
    SafeRelease(g_tabTarget);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);
}

// The color that the menu bar was filled with, to replace in its items.
COLORREF g_menuBarColor = CLR_INVALID;

// The tab bar at the top of the window, if nothing is above it.
HWND TopTabBar(HWND hwnd) {
    for (auto& [tabs, bar] : g_tabBars) {
        RECT rc;
        if (IsWindowVisible(tabs) && GetParent(tabs) == hwnd &&
            GetWindowRect(tabs, &rc)) {
            MapWindowPoints(nullptr, hwnd, (POINT*)&rc, 2);
            if (rc.top <= 0 && !(GetWindowLongPtrW(tabs, GWL_STYLE) &
                                 (TCS_VERTICAL | TCS_BOTTOM))) {
                return tabs;
            }
        }
    }
    return nullptr;
}

// Moves the top of the client area up into the title bar, when the tabs are
// at the top. The tabs keep a margin above them, which goes below the window
// buttons. The title text stays above the tabs.
void TrimTitleBar(HWND hwnd, NCCALCSIZE_PARAMS* params, int windowTop) {
    if (g_settings.topSpace == TopSpace::Default || GetMenu(hwnd) ||
        !TopTabBar(hwnd)) {
        return;
    }
    int top = params->rgrc[0].top - Dp(hwnd, 4);
    params->rgrc[0].top = std::max(top, windowTop + Dp(hwnd, 24));
}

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
                                  DWORD_PTR);

// On unload. Runs on the UI thread, like the WM_NCDESTROY handlers that also
// remove windows from these maps.
void RemoveSubclasses(HWND mainWnd) {
    for (auto& [editor, state] : g_editors) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(editor,
                                                         EditorSubclassProc);
    }
    for (auto& [tabs, bar] : g_tabBars) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(tabs, TabSubclassProc);
    }
    for (HWND background : g_backgrounds) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            background, BackgroundSubclassProc);
    }
    for (auto& [arrows, hover] : g_arrows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(arrows,
                                                         ArrowsSubclassProc);
    }
    for (auto& [list, state] : g_fileLists) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(list,
                                                         FileListSubclassProc);
        if (state.rowImages) {
            g_imageList.Destroy(state.rowImages);
        }
    }
    g_editors.clear();
    g_tabBars.clear();
    g_backgrounds.clear();
    g_arrows.clear();
    g_fileLists.clear();
    // Allowed from inside the subclass procedure itself.
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(mainWnd, MainSubclassProc);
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
                RemoveSubclasses(hwnd);
                break;
        }
        return 0;
    }
    if (g_iconHidden && !g_settingIcon) {
        if (msg == WM_GETICON &&
            (wParam == ICON_SMALL || wParam == ICON_SMALL2)) {
            if (g_nppSmallIcon) {
                return (LRESULT)g_nppSmallIcon;
            }
            return GetClassLongPtrW(hwnd, GCLP_HICONSM);
        }
        if (msg == WM_SETICON && wParam == ICON_SMALL) {
            auto previous = (LRESULT)g_nppSmallIcon;
            g_nppSmallIcon = (HICON)lParam;
            return previous;
        }
    }
    if (!g_active) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_NCCALCSIZE:
            if (wParam && lParam) {
                auto params = (NCCALCSIZE_PARAMS*)lParam;
                int windowTop = params->rgrc[0].top;
                LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
                TrimTitleBar(hwnd, params, windowTop);
                return result;
            }
            break;

        case WM_NCHITTEST: {
            // The bottom of the window buttons may be over the tab bar, which
            // lets this through.
            RECT buttons;
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            LRESULT result;
            if (g_settings.topSpace == TopSpace::Default ||
                !GetCaptionButtons(hwnd, &buttons) || !PtInRect(&buttons, pt)) {
                break;
            }
            if (DwmDefWindowProc(hwnd, msg, wParam, lParam, &result)) {
                return result;
            }
            result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (result != HTCLIENT) {
                return result;
            }
            // Windows only knows the buttons above the client area.
            LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
            bool minMax = style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
            if (!minMax) {
                return HTCLOSE;
            }
            int width = std::max(1L, (buttons.right - buttons.left) / 3);
            int index = (pt.x - buttons.left) / width;
            return index == 0 ? HTMINBUTTON : index == 1 ? HTMAXBUTTON : HTCLOSE;
        }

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
            if (g_glass) {
                ClearMenuBarLine(hwnd);
            }
            return result;
        }

        case WM_UAHDRAWMENU: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (g_glass && lParam) {
                KeyMenuBar(hwnd, ((UahMenu*)lParam)->hdc);
            }
            return result;
        }

        case WM_UAHDRAWMENUITEM: {
            LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
            if (g_glass && lParam && g_menuBarColor != CLR_INVALID) {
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
            // Once, after Notepad++ has handled it and any related messages.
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
    // Notepad++ creates everything in the WM_CREATE of its main window, so at
    // this point it's complete and not shown yet.
    if (hwnd && !g_mainWnd && !parent && !IS_INTRESOURCE(className) &&
        wcscmp(className, L"Notepad++") == 0) {
        AttachMainWindow(hwnd);
    } else if (hwnd && parent && OnUiThread()) {
        if (GetAncestor(hwnd, GA_ROOT) == g_mainWnd) {
            AttachBackground(hwnd);
        }
        AttachArrows(hwnd);
        AttachFileList(hwnd);
    }
    return hwnd;
}

// ---------------------------------------------------------------------------

HWND FindMainWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) WINAPI -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid == GetCurrentProcessId() && IsClass(hwnd, L"Notepad++")) {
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
    g_controlMsg = RegisterWindowMessageW(L"Windhawk_Control_" WH_MOD_ID);

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook, &EndPaint_Original);
    WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDC_Hook,
                                   &ReleaseDC_Original);
    WindhawkUtils::SetFunctionHook(FillRect, FillRect_Hook, &FillRect_Original);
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
    // Everything is undone and the subclasses are removed on the UI thread.
    if (HWND hwnd = g_mainWnd) {
        SendMessageW(hwnd, g_controlMsg, kDetach, 0);
    }
    if (g_blankIcon) {
        DestroyIcon(g_blankIcon);
        g_blankIcon = nullptr;
    }
}
