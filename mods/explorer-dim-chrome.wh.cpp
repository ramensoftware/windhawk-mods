// ==WindhawkMod==
// @id              explorer-dim-chrome
// @name            Explorer Dim Chrome
// @description     A calmer dark Windows 11: quieter File Explorer, no borders on windows, taskbar flyouts, Start, Search and context menus, compact tray
// @version         2.11
// @author          nebx11
// @github          https://github.com/nebx11
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         SearchHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject -luxtheme -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// Built on work by m417z, also GPL-3.0
// (https://github.com/ramensoftware/windhawk-mods):
// - Tray icon layout code: "Taskbar tray icon spacing and grid".
// - File Explorer XAML attach (TAP) approach: "Windows 11 File Explorer Styler".

// ==WindhawkModReadme==
/*
# Explorer Dim Chrome

A quieter dark mode for Windows 11, as one small mod.

![File Explorer](https://raw.githubusercontent.com/nebx11/explorer-dim-chrome/271b56ef284c8498b1e57e86950ee4ef1fd053e2/screenshots/file-explorer.png)

![Context menu](https://raw.githubusercontent.com/nebx11/explorer-dim-chrome/271b56ef284c8498b1e57e86950ee4ef1fd053e2/screenshots/context-menu.png)
![Calendar flyout](https://raw.githubusercontent.com/nebx11/explorer-dim-chrome/271b56ef284c8498b1e57e86950ee4ef1fd053e2/screenshots/calendar.png)
![Tray overflow](https://raw.githubusercontent.com/nebx11/explorer-dim-chrome/271b56ef284c8498b1e57e86950ee4ef1fd053e2/screenshots/tray-overflow.png)

**File Explorer header**
- Address bar row and selected tab match the file list background.
- Address box and search box match the tab strip.
- Command bar separators and dividers are faded.

**Navigation pane and file list**
- Scrollbars, tree chevrons and pin icons are dimmed.
- Separator lines and the pane splitter are dimmed.
- In light mode, pins are drawn at 70% opacity, and thin lines (the colour of
  the line under the command bar) separate the navigation pane from the files
  and the status bar from the panes above it.
- Hover and selection highlights are softer.

**Taskbar**
- The line along the top of the taskbar is hidden.
- Taskbar flyouts (Quick Settings, notifications and calendar, toasts, keyboard layout, tray overflow) have no border.
- Tray icons in a compact grid (width, rows and overflow layout are
  configurable).

**Start menu**
- No border around the Start menu.
- One even background (no lighter top area).
- No border around the Windows Search panel.

**Right-click menus**
- No border on desktop and File Explorer context menus and their submenus.

**All windows**
- The 1px window border is removed.
- In dark mode, title bars use a flat colour matching the window body (light
  mode keeps the Windows default).

Colours follow the system theme.

Open a new File Explorer window after enabling the mod. The tab strip colour
comes from the Windows Mica backdrop and can't be changed without covering the
window buttons, so the other header parts are matched to it.

**Why one mod, and credits**

The parts are bundled on purpose: the calm, borderless look only works when
every surface changes together and shares the same few tones (#191919 body,
#202020 header, #262626 lines). Some parts overlap with existing mods, which
are great choices if you only want one piece:

- Tray icon layout: the code is from
  [Taskbar tray icon spacing and grid](https://windhawk.net/mods/taskbar-notification-icon-spacing)
  by m417z (GPL-3.0), included with credit.
- XAML styling approach: the Windows 11
  [File Explorer](https://windhawk.net/mods/windows-11-file-explorer-styler),
  [Taskbar](https://windhawk.net/mods/windows-11-taskbar-styler),
  [Start Menu](https://windhawk.net/mods/windows-11-start-menu-styler) and
  [Notification Center](https://windhawk.net/mods/windows-11-notification-center-styler)
  Styler mods by m417z.
- Shell and window borders:
  [Windows Border Switch](https://windhawk.net/mods/windows-border-switch) by
  CTravkin and [Invisible Window Borders](https://windhawk.net/mods/invisible-borders)
  by Bo0ii.
- Title bar colours:
  [Windows 11 Custom Title Bar Colours](https://windhawk.net/mods/win11-custom-title-bar-colours)
  by Th3Fanbus and
  [Auto Custom Titlebar Colors](https://windhawk.net/mods/auto-custom-titlebar-colors)
  by Lone.

New in this mod: the dimming of File Explorer's Win32 parts (scrollbars, tree
chevrons, pins, separators, hover and selection highlights) and matching the
File Explorer header to the window body.
Don't run this together with Windows 11 File Explorer Styler, Windows 11 Taskbar
Styler, Windows 11 Start Menu Styler, Windows 11 Notification Center Styler,
UWPSpy or TranslucentTB: they all use XAML diagnostics, and only one of them can
attach to a XAML framework in a process. This mod
also includes the tray layout from "Taskbar tray icon spacing and grid", so turn
that one off too.

Source, screenshots and a one-click installer:
[github.com/nebx11/explorer-dim-chrome](https://github.com/nebx11/explorer-dim-chrome).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- styleExplorerHeader: true
  $name: Style the File Explorer header
  $description: Even out header colours and fade the command bar lines.
- dimStrength: 50
  $name: Dimmed brightness (%)
  $description: >-
    Brightness of scrollbars, chevrons, pins, separators and the pane splitter.
    0 = invisible, 100 = unchanged.
- dimHoverStrength: 70
  $name: Dimmed brightness when hovered (%)
  $description: Brightness of hovered or pressed scrollbars and chevrons.
- highlightStrength: 50
  $name: Hover/selection highlight strength (%)
  $description: >-
    Strength of the highlight behind hovered and selected items in the
    navigation pane and file list. 100 = unchanged.
- dimScrollbars: true
  $name: Dim scrollbars
- dimChevrons: true
  $name: Dim tree chevrons
- dimPins: true
  $name: Dim pin icons
- lightPinOpacity: 70
  $name: Pin opacity in light mode (%)
  $description: 100 = unchanged. Dark mode uses the dimmed brightness above.
- dimSeparators: true
  $name: Dim separator lines and pane splitter
- lightPaneDivider: true
  $name: Pane divider lines in light mode
  $description: 1px #E5E5E5 lines, like the one under the command bar, between the navigation pane and the files and above the status bar.
- removeWindowBorders: true
  $name: Remove window borders
  $description: Removes the 1px border Windows 11 draws around every window.
- hideTaskbarTopLine: true
  $name: Hide the taskbar top line
- noTaskbarFlyoutBorders: true
  $name: Remove taskbar flyout borders
  $description: Quick Settings, notifications and calendar, toasts, keyboard layout and tray overflow.
- noStartMenuBorder: true
  $name: Remove the Start menu border
- evenStartMenuBackground: true
  $name: Even Start menu background
  $description: Removes the lighter overlay so the whole Start menu matches the bottom bar.
- noSearchBorder: true
  $name: Remove the Search panel border
- noContextMenuBorder: true
  $name: Remove context menu borders
  $description: Right-click menus on the desktop and in File Explorer.
- trayLayout: true
  $name: Custom tray icon layout
  $description: Use the tray icon width, rows and overflow settings below.
- notificationIconWidth: 18
  $name: Tray icon width
  $description: Windows 11 default is 32.
- notificationIconRows: 2
  $name: Tray icon rows
- gridArrangement: rowFirstLeftToRight
  $name: Tray grid arrangement
  $options:
  - rowFirstLeftToRight: Row-first, left-to-right
  - columnFirstTopToBottom: Column-first, top-to-bottom
  - rowFirstBottomRowFirst: Row-first, bottom row first
  - columnFirstBottomToTop: Column-first, bottom-to-top
  - columnFirstBottomToTopRightToLeft: Column-first, bottom-to-top, right-to-left
- overflowIconWidth: 18
  $name: Tray overflow icon width
  $description: Icon width in the overflow popup. Windows 11 default is 40.
- overflowIconsPerRow: 12
  $name: Tray overflow icons per row
  $description: Windows 11 default is 5.
- darkTitleBarColor: "#191919"
  $name: Dark mode title bar colour
  $description: >-
    Title bar colour for all windows in dark mode, as #RRGGBB. Leave empty to
    keep the Windows default. Light mode always uses the default.
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <dwmapi.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <xamlom.h>

#include <algorithm>
#include <atomic>
#include <limits>
#include <chrono>
#include <cmath>
#include <functional>
#include <list>
#include <optional>
#include <cwctype>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>

#include <windhawk_utils.h>

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }
    return module;
}

// ============================================================================
// Explorer Dim Chrome additions
//
// Win32 (non-XAML) parts of File Explorer that the XAML styler can't reach:
// scrollbars, tree chevrons, pin icons, separators, hover/selection
// highlights. Plus window border removal and dark title bars for all windows.
// ============================================================================

namespace dimchrome {

struct Settings {
    int strength = 50;           // brightness of dimmed elements, 0..100
    int hoverStrength = 70;      // brightness when hovered/pressed
    int highlightStrength = 50;  // strength of hover/selection item highlight
    bool dimScrollbars = true;
    bool dimChevrons = true;
    bool dimPins = true;
    bool dimSeparators = true;
    int lightPinOpacity = 70;     // pin opacity in light mode, 0..100
    bool lightPaneDivider = true;  // light mode: line between the panes
    bool removeBorders = true;
    DWORD captionColorRef = 0xFFFFFFFF;  // COLORREF, or 0xFFFFFFFF = default
};
Settings g_settings;

int Clamp100(int v) {
    return v < 0 ? 0 : v > 100 ? 100 : v;
}

void LoadSettings() {
    g_settings.strength = Clamp100(Wh_GetIntSetting(L"dimStrength"));
    g_settings.hoverStrength = Clamp100(Wh_GetIntSetting(L"dimHoverStrength"));
    g_settings.highlightStrength =
        Clamp100(Wh_GetIntSetting(L"highlightStrength"));
    g_settings.dimScrollbars = Wh_GetIntSetting(L"dimScrollbars");
    g_settings.dimChevrons = Wh_GetIntSetting(L"dimChevrons");
    g_settings.dimPins = Wh_GetIntSetting(L"dimPins");
    g_settings.dimSeparators = Wh_GetIntSetting(L"dimSeparators");
    g_settings.lightPinOpacity = Clamp100(Wh_GetIntSetting(L"lightPinOpacity"));
    g_settings.lightPaneDivider = Wh_GetIntSetting(L"lightPaneDivider");
    g_settings.removeBorders = Wh_GetIntSetting(L"removeWindowBorders");

    g_settings.captionColorRef = 0xFFFFFFFF;
    auto color = WindhawkUtils::StringSetting::make(L"darkTitleBarColor");
    PCWSTR hex = color.get()[0] == L'#' ? color.get() + 1 : color.get();
    if (wcslen(hex) == 6) {
        wchar_t* end = nullptr;
        unsigned long rgb = wcstoul(hex, &end, 16);
        if (end && *end == 0) {
            g_settings.captionColorRef =
                RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
        }
    }
}

bool ContainsNoCase(std::wstring_view hay, std::wstring_view needle) {
    if (needle.size() > hay.size()) {
        return false;
    }
    for (size_t i = 0; i + needle.size() <= hay.size(); ++i) {
        bool match = true;
        for (size_t j = 0; j < needle.size(); ++j) {
            if (towlower(hay[i + j]) != towlower(needle[j])) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }
    return false;
}

bool IsDarkMode() {
    static std::atomic<DWORD> lastCheck{0};
    static std::atomic<bool> dark{true};
    DWORD now = GetTickCount();
    DWORD last = lastCheck.load();
    if (last == 0 || now - last > 2000) {
        DWORD v = 1, size = sizeof(v);
        if (RegGetValueW(
                HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                L"Personalize",
                L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v,
                &size) == ERROR_SUCCESS) {
            dark = (v == 0);
        }
        lastCheck = now ? now : 1;
    }
    return dark;
}

COLORREF BlendColor(COLORREF fg, COLORREF bg, int pct) {
    auto mix = [pct](int f, int b) { return (BYTE)(b + (f - b) * pct / 100); };
    return RGB(mix(GetRValue(fg), GetRValue(bg)),
               mix(GetGValue(fg), GetGValue(bg)),
               mix(GetBValue(fg), GetBValue(bg)));
}

int Luminance(COLORREF c) {
    return (GetRValue(c) * 30 + GetGValue(c) * 59 + GetBValue(c) * 11) / 100;
}

constexpr COLORREF kDarkPaneBackground = RGB(0x19, 0x19, 0x19);

// ---------------------------------------------------------------- theme classes

enum class Kind { Other, TreeView, ScrollBar };

// What the mod needs to know about a theme handle, worked out once when the
// handle is opened (or first drawn with) instead of on every paint.
struct ThemeInfo {
    Kind kind = Kind::Other;
    bool listView = false;     // LVP_LISTITEM highlights
    bool previewPane = false;  // pane splitter
    bool probed = false;       // class unknown, identified by its parts
};

SRWLOCK g_themeLock = SRWLOCK_INIT;
std::unordered_map<HTHEME, ThemeInfo> g_themes;

ThemeInfo InfoFromClassList(LPCWSTR classList) {
    std::wstring_view cls = classList;
    ThemeInfo info;
    info.kind = ContainsNoCase(cls, L"TreeView")    ? Kind::TreeView
                : ContainsNoCase(cls, L"ScrollBar") ? Kind::ScrollBar
                                                    : Kind::Other;
    info.listView = ContainsNoCase(cls, L"ListView");
    info.previewPane = ContainsNoCase(cls, L"PreviewPane");
    return info;
}

void RememberTheme(HTHEME h, LPCWSTR classList) {
    if (!h || !classList) {
        return;
    }
    ThemeInfo info = InfoFromClassList(classList);
    AcquireSRWLockExclusive(&g_themeLock);
    g_themes[h] = info;
    ReleaseSRWLockExclusive(&g_themeLock);
}

void ForgetTheme(HTHEME h) {
    AcquireSRWLockExclusive(&g_themeLock);
    g_themes.erase(h);
    ReleaseSRWLockExclusive(&g_themeLock);
}

// Theme handles opened before the mod loaded, or opened internally by user32
// (window scrollbars), never pass through the OpenThemeData hooks. Identify
// those by which parts their class defines.
Kind ProbeKind(HTHEME th) {
    auto has = [th](int part) { return IsThemePartDefined(th, part, 0) != FALSE; };
    if (has(SBP_THUMBBTNVERT) && has(SBP_GRIPPERVERT) && has(SBP_SIZEBOX) &&
        !has(12)) {
        return Kind::ScrollBar;
    }
    if (has(TVP_GLYPH) && has(TVP_HOTGLYPH) && !has(5)) {
        return Kind::TreeView;
    }
    return Kind::Other;
}

ThemeInfo InfoOf(HTHEME th) {
    AcquireSRWLockShared(&g_themeLock);
    auto it = g_themes.find(th);
    bool found = it != g_themes.end();
    ThemeInfo info = found ? it->second : ThemeInfo{};
    ReleaseSRWLockShared(&g_themeLock);
    if (found) {
        return info;
    }

    info.kind = ProbeKind(th);
    info.probed = true;
    AcquireSRWLockExclusive(&g_themeLock);
    g_themes[th] = info;
    ReleaseSRWLockExclusive(&g_themeLock);
    return info;
}

using OpenThemeData_t = HTHEME(WINAPI*)(HWND, LPCWSTR);
OpenThemeData_t OpenThemeData_Orig;
HTHEME WINAPI OpenThemeData_Hook(HWND hwnd, LPCWSTR cls) {
    HTHEME h = OpenThemeData_Orig(hwnd, cls);
    RememberTheme(h, cls);
    return h;
}

using OpenThemeDataEx_t = HTHEME(WINAPI*)(HWND, LPCWSTR, DWORD);
OpenThemeDataEx_t OpenThemeDataEx_Orig;
HTHEME WINAPI OpenThemeDataEx_Hook(HWND hwnd, LPCWSTR cls, DWORD flags) {
    HTHEME h = OpenThemeDataEx_Orig(hwnd, cls, flags);
    RememberTheme(h, cls);
    return h;
}

using OpenThemeDataForDpi_t = HTHEME(WINAPI*)(HWND, LPCWSTR, UINT);
OpenThemeDataForDpi_t OpenThemeDataForDpi_Orig;
HTHEME WINAPI OpenThemeDataForDpi_Hook(HWND hwnd, LPCWSTR cls, UINT dpi) {
    HTHEME h = OpenThemeDataForDpi_Orig(hwnd, cls, dpi);
    RememberTheme(h, cls);
    return h;
}

// A closed handle value can be reused for another class.
using CloseThemeData_t = decltype(&CloseThemeData);
CloseThemeData_t CloseThemeData_Orig;
HRESULT WINAPI CloseThemeData_Hook(HTHEME h) {
    ForgetTheme(h);
    return CloseThemeData_Orig(h);
}
// ---------------------------------------------------------------- dim levels

// Hover/selection backgrounds of tree items (nav pane) and list items (file
// list). These fade toward transparent so the pane background shows through.
int HighlightLevel(ThemeInfo const& info, int part, int state) {
    if (g_settings.highlightStrength >= 100 || part != 1 || state <= 1) {
        return -1;
    }
    if (info.kind == Kind::TreeView || info.listView) {  // TVP_TREEITEM, LVP_LISTITEM
        return g_settings.highlightStrength;
    }
    return -1;
}

// Vertical pane splitters, e.g. between the navigation pane and the files
// (PreviewPane class, parts 3/4: a few px wide, full height). The class is
// often unknown, so also match by shape.
bool IsPaneSplitter(ThemeInfo const& info, int part, LPCRECT rc) {
    if (part != 3 && part != 4) {
        return false;
    }
    int w = rc->right - rc->left, h = rc->bottom - rc->top;
    bool shape = w > 0 && w <= 4 && h >= 100;
    return info.previewPane || (shape && info.probed && info.kind == Kind::Other);
}

// In light mode the splitter is drawn almost white. Draw it as a 1px line in
// the colour of the line under the command bar (see exui Tone::Line).
constexpr COLORREF kLightDividerColor = RGB(0xE5, 0xE5, 0xE5);

bool LightDivider(ThemeInfo const& info, int part, LPCRECT rc) {
    return g_settings.lightPaneDivider && !IsDarkMode() && IsPaneSplitter(info, part, rc);
}

void DrawLightDivider(HDC hdc, LPCRECT rc, LPCRECT clip) {
    int x = rc->left + (rc->right - rc->left) / 2;
    RECT line = {x, rc->top, x + 1, rc->bottom};
    if (clip && !IntersectRect(&line, &line, clip)) {
        return;
    }
    if (HBRUSH brush = CreateSolidBrush(kLightDividerColor)) {
        FillRect(hdc, &line, brush);
        DeleteObject(brush);
    }
}

// The status bar has no theme part to hook. In light mode, a line in the same
// colour is drawn across the window above it, when the folder view (the
// DirectUIHWND that hosts the navigation pane, files and status bar) paints.
bool IsFolderViewHost(HWND hwnd) {
    WCHAR cls[32];
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) || wcscmp(cls, L"DirectUIHWND") != 0) {
        return false;
    }
    HWND parent = GetParent(hwnd);
    return parent && GetClassNameW(parent, cls, ARRAYSIZE(cls)) && wcscmp(cls, L"DUIViewWndClassName") == 0;
}

// Bottom edge of the files view in the host's client coordinates, or -1.
int FilesViewBottom(HWND host) {
    for (HWND sink = FindWindowEx(host, nullptr, L"CtrlNotifySink", nullptr); sink;
         sink = FindWindowEx(host, sink, L"CtrlNotifySink", nullptr)) {
        if (IsWindowVisible(sink) && FindWindowEx(sink, nullptr, L"SHELLDLL_DefView", nullptr)) {
            RECT r;
            GetWindowRect(sink, &r);
            MapWindowPoints(HWND_DESKTOP, host, reinterpret_cast<POINT*>(&r), 2);
            return r.bottom;
        }
    }
    return -1;
}

decltype(&EndPaint) EndPaint_Orig;
BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    if (g_settings.lightPaneDivider && ps && ps->hdc && !IsDarkMode() && IsFolderViewHost(hwnd)) {
        RECT client;
        int y = FilesViewBottom(hwnd);
        // No line when the status bar is hidden (the files view reaches the bottom).
        if (GetClientRect(hwnd, &client) && y > 0 && y < client.bottom) {
            RECT line = {client.left, y, client.right, y + 1};
            if (HBRUSH brush = CreateSolidBrush(kLightDividerColor)) {
                FillRect(ps->hdc, &line, brush);
                DeleteObject(brush);
            }
        }
    }
    return EndPaint_Orig(hwnd, ps);
}

// Brightness (0..100) to draw a part at, or -1 to leave it untouched.
int DimLevel(ThemeInfo const& info, int part, int state, LPCRECT rc) {
    int normal = g_settings.strength;
    int hover = g_settings.hoverStrength;
    Kind kind = info.kind;

    if (g_settings.dimSeparators && IsPaneSplitter(info, part, rc)) {
        return normal;
    }

    if (kind == Kind::TreeView && g_settings.dimChevrons) {
        if (part == TVP_GLYPH) {
            return normal;
        }
        if (part == TVP_HOTGLYPH) {
            return hover;
        }
    }

    if (kind == Kind::ScrollBar && g_settings.dimScrollbars) {
        bool hot = (state == SCRBS_HOT || state == SCRBS_PRESSED);
        switch (part) {
            case SBP_THUMBBTNHORZ:
            case SBP_THUMBBTNVERT:
            case SBP_GRIPPERHORZ:
            case SBP_GRIPPERVERT:
                return hot ? hover : normal;
            case SBP_ARROWBTN: {
                // Groups of 4 (normal, hot, pressed, disabled), then hover
                // states 17-20.
                int s = (state - 1) % 4;
                bool arrowHot = state <= 16 && (s == 1 || s == 2);
                return arrowHot ? hover : normal;
            }
        }
    }
    return -1;
}

// ---------------------------------------------------------------- fading

using GdiAlphaBlend_t = decltype(&GdiAlphaBlend);
GdiAlphaBlend_t GdiAlphaBlend_Orig;

BOOL RealAlphaBlend(HDC d, int x, int y, int w, int h, HDC s, int sx, int sy,
                    int sw, int sh, BLENDFUNCTION bf) {
    return (GdiAlphaBlend_Orig ? GdiAlphaBlend_Orig : GdiAlphaBlend)(
        d, x, y, w, h, s, sx, sy, sw, sh, bf);
}

// Render the part on a transparent canvas, pull every pixel toward a base
// colour by `level`, and composite the result onto the target. The base is the
// part's own dominant colour (e.g. a track baked into a scrollbar thumb), or
// transparent. Never reads back from the target DC.
template <typename DrawFn>
bool DrawFaded(HDC hdc, RECT r, int level, bool transparentBase, DrawFn draw) {
    DWORD type = GetObjectType(hdc);
    if (type != OBJ_DC && type != OBJ_MEMDC) {
        return false;
    }

    RECT clip;
    if (GetClipBox(hdc, &clip) == ERROR) {
        return false;
    }
    if (!IntersectRect(&r, &r, &clip)) {
        return true;  // nothing visible
    }
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0 || w > 4096 || h > 4096) {
        return false;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp =
        CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (mem && bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        POINT oldOrg;
        SetViewportOrgEx(mem, -r.left, -r.top, &oldOrg);
        draw(mem);
        SetViewportOrgEx(mem, oldOrg.x, oldOrg.y, nullptr);
        GdiFlush();

        auto* px = (DWORD*)bits;
        size_t n = (size_t)w * h;

        // GDI-drawn content leaves alpha at 0; treat coloured pixels as opaque.
        bool anyAlpha = false;
        for (size_t i = 0; i < n && !anyAlpha; ++i) {
            anyAlpha = (px[i] >> 24) != 0;
        }
        if (!anyAlpha) {
            for (size_t i = 0; i < n; ++i) {
                if (px[i] & 0xFFFFFF) {
                    px[i] |= 0xFF000000;
                }
            }
        }

        // The dominant colour. Theme parts use only a few colours, so a few
        // slots are enough; anti-aliased edge pixels don't win anyway.
        DWORD base = 0;
        if (!transparentBase) {
            constexpr int kSlots = 8;
            DWORD colors[kSlots];
            int counts[kSlots] = {};
            int used = 0;
            int best = -1;
            for (size_t i = 0; i < n; ++i) {
                int slot = 0;
                while (slot < used && colors[slot] != px[i]) {
                    ++slot;
                }
                if (slot == used) {
                    if (used == kSlots) {
                        continue;
                    }
                    colors[used++] = px[i];
                }
                if (++counts[slot] > best) {
                    best = counts[slot];
                    base = colors[slot];
                }
            }
        }

        auto* b = (BYTE*)&base;
        for (size_t i = 0; i < n; ++i) {
            auto* p = (BYTE*)&px[i];
            for (int k = 0; k < 4; ++k) {
                p[k] = (BYTE)(b[k] + ((int)p[k] - (int)b[k]) * level / 100);
            }
            for (int k = 0; k < 3; ++k) {  // keep premultiplied (rgb <= a)
                if (p[k] > p[3]) {
                    p[k] = p[3];
                }
            }
        }

        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = RealAlphaBlend(hdc, r.left, r.top, w, h, mem, 0, 0, w, h, bf) !=
             FALSE;
        SelectObject(mem, old);
    }
    if (bmp) {
        DeleteObject(bmp);
    }
    if (mem) {
        DeleteDC(mem);
    }
    return ok;
}

// ---------------------------------------------------------------- draw hooks

decltype(&DrawThemeBackground) DrawThemeBackground_Next;
HRESULT WINAPI DrawThemeBackground_Hook(HTHEME th,
                                        HDC hdc,
                                        int part,
                                        int state,
                                        LPCRECT rc,
                                        LPCRECT clip) {
    if (rc) {
        ThemeInfo info = InfoOf(th);
        if (LightDivider(info, part, rc)) {
            HRESULT hr = DrawThemeBackground_Next(th, hdc, part, state, rc, clip);
            DrawLightDivider(hdc, rc, clip);
            return hr;
        }
        int level = HighlightLevel(info, part, state);
        bool toTransparent = level >= 0;
        if (!toTransparent) {
            level = DimLevel(info, part, state, rc);
        }
        if (level >= 0 && level < 100) {
            RECT r = *rc;
            if (clip && !IntersectRect(&r, &r, clip)) {
                return S_OK;
            }
            HRESULT hr = S_OK;
            if (DrawFaded(hdc, r, level, toTransparent, [&](HDC dc) {
                    hr = DrawThemeBackground_Next(th, dc, part, state, rc,
                                                  clip);
                })) {
                return hr;
            }
        }
    }
    return DrawThemeBackground_Next(th, hdc, part, state, rc, clip);
}

decltype(&DrawThemeBackgroundEx) DrawThemeBackgroundEx_Next;
HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME th,
                                          HDC hdc,
                                          int part,
                                          int state,
                                          LPCRECT rc,
                                          const DTBGOPTS* opts) {
    if (rc) {
        ThemeInfo info = InfoOf(th);
        if (LightDivider(info, part, rc)) {
            HRESULT hr = DrawThemeBackgroundEx_Next(th, hdc, part, state, rc, opts);
            bool clipped = opts && (opts->dwFlags & DTBG_CLIPRECT);
            DrawLightDivider(hdc, rc, clipped ? &opts->rcClip : nullptr);
            return hr;
        }
        int level = HighlightLevel(info, part, state);
        bool toTransparent = level >= 0;
        if (!toTransparent) {
            level = DimLevel(info, part, state, rc);
        }
        if (level >= 0 && level < 100) {
            RECT r = *rc;
            if (opts && (opts->dwFlags & DTBG_CLIPRECT) &&
                !IntersectRect(&r, &r, &opts->rcClip)) {
                return S_OK;
            }
            HRESULT hr = S_OK;
            if (DrawFaded(hdc, r, level, toTransparent, [&](HDC dc) {
                    hr = DrawThemeBackgroundEx_Next(th, dc, part, state, rc,
                                                    opts);
                })) {
                return hr;
            }
        }
    }
    return DrawThemeBackgroundEx_Next(th, hdc, part, state, rc, opts);
}

// Nav-pane separators are 2-point horizontal polylines. Redraw them with a pen
// whose colour is pulled toward the pane background.
decltype(&Polyline) Polyline_Next;
BOOL WINAPI Polyline_Hook(HDC hdc, const POINT* p, int n) {
    if (g_settings.dimSeparators && p && n == 2 && p[0].y == p[1].y &&
        abs(p[1].x - p[0].x) >= 40 && IsDarkMode()) {
        HGDIOBJ pen = GetCurrentObject(hdc, OBJ_PEN);
        COLORREF color = 0;
        int width = 1;
        bool known = false;
        if (pen == GetStockObject(DC_PEN)) {
            color = GetDCPenColor(hdc);
            known = true;
        } else if (GetObjectType(pen) == OBJ_EXTPEN) {
            EXTLOGPEN elp = {};
            if (GetObjectW(pen, sizeof(elp), &elp)) {
                color = elp.elpColor;
                width = elp.elpWidth ? elp.elpWidth : 1;
                known = true;
            }
        } else {
            LOGPEN lp = {};
            if (GetObjectW(pen, sizeof(lp), &lp)) {
                color = lp.lopnColor;
                width = lp.lopnWidth.x ? lp.lopnWidth.x : 1;
                known = true;
            }
        }
        if (known && Luminance(color) > 0x28) {
            HPEN dim = CreatePen(
                PS_SOLID, width,
                BlendColor(color, kDarkPaneBackground, g_settings.strength));
            if (dim) {
                HGDIOBJ old = SelectObject(hdc, dim);
                BOOL ret = Polyline_Next(hdc, p, n);
                SelectObject(hdc, old);
                DeleteObject(dim);
                return ret;
            }
        }
    }
    return Polyline_Next(hdc, p, n);
}

// Pins in the nav pane come from a tiny image list (one column, a few images),
// unlike folder icons, which come from the large system image list.
BOOL WINAPI GdiAlphaBlend_Hook(HDC d,
                               int x,
                               int y,
                               int w,
                               int h,
                               HDC s,
                               int sx,
                               int sy,
                               int sw,
                               int sh,
                               BLENDFUNCTION bf) {
    // Dark mode uses the dim strength; light mode has its own pin opacity.
    int level = !g_settings.dimPins ? 100 : IsDarkMode() ? g_settings.strength : g_settings.lightPinOpacity;
    if (level < 100 && (bf.AlphaFormat & AC_SRC_ALPHA) && w <= 48 && h <= 48) {
        BITMAP bm = {};
        HGDIOBJ src = GetCurrentObject(s, OBJ_BITMAP);
        if (src && GetObjectW(src, sizeof(bm), &bm) && bm.bmBitsPixel == 32 &&
            bm.bmWidth == sw && bm.bmWidth <= 48 &&
            bm.bmHeight <= bm.bmWidth * 8) {
            bf.SourceConstantAlpha = (BYTE)(bf.SourceConstantAlpha * level / 100);
        }
    }
    return GdiAlphaBlend_Orig(d, x, y, w, h, s, sx, sy, sw, sh, bf);
}

// ---------------------------------------------------------------- window frames
// Removes the 1px DWM border and sets a dark-mode title bar colour on every
// top-level window. Runs on its own thread in the explorer.exe process that
// owns the taskbar (the shell process), started when the taskbar exists.

namespace frame {

constexpr DWORD kBorderColor = 34;   // DWMWA_BORDER_COLOR
constexpr DWORD kCaptionColor = 35;  // DWMWA_CAPTION_COLOR
constexpr DWORD kTextColor = 36;     // DWMWA_TEXT_COLOR
constexpr DWORD kColorNone = 0xFFFFFFFE;
constexpr DWORD kColorDefault = 0xFFFFFFFF;
constexpr COLORREF kLightCaptionText = RGB(0xFF, 0xFF, 0xFF);

std::atomic<bool> g_started;
HANDLE g_thread;
DWORD g_threadId;

// Frame thread only.
bool g_dark = true;
// What the mod set on each window, so it only ever resets its own values and
// leaves colours that apps set themselves alone.
enum : BYTE { kSetBorder = 1, kSetCaption = 2 };
std::unordered_map<HWND, BYTE> g_touched;

// Explorer's own popups (WinUI 3 context menus) set their border colour each
// time they open; keep it at "none" while border removal is on.
std::atomic<bool> g_guardBorders{false};
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Orig;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attr, LPCVOID value, DWORD size) {
    if (attr == kBorderColor && g_guardBorders && value && size == sizeof(DWORD) &&
        *(const DWORD*)value != kColorNone) {
        DWORD none = kColorNone;
        return DwmSetWindowAttribute_Orig(hwnd, attr, &none, sizeof(none));
    }
    return DwmSetWindowAttribute_Orig(hwnd, attr, value, size);
}

HRESULT SetAttribute(HWND hwnd, DWORD attr, DWORD value) {
    auto set = DwmSetWindowAttribute_Orig ? DwmSetWindowAttribute_Orig : DwmSetWindowAttribute;
    return set(hwnd, attr, &value, sizeof(value));
}

void Apply(HWND hwnd) {
    bool caption = g_settings.captionColorRef != kColorDefault && g_dark;
    auto it = g_touched.find(hwnd);
    BYTE set = it != g_touched.end() ? it->second : 0;
    BYTE was = set;

    if (g_settings.removeBorders) {
        SetAttribute(hwnd, kBorderColor, kColorNone);
        set |= kSetBorder;
    }
    if (caption) {
        SetAttribute(hwnd, kCaptionColor, g_settings.captionColorRef);
        // Apps without dark title bars keep dark caption text; make it readable.
        SetAttribute(hwnd, kTextColor, kLightCaptionText);
        set |= kSetCaption;
    } else if (set & kSetCaption) {
        // Back to light mode: undo only what the mod set.
        SetAttribute(hwnd, kCaptionColor, kColorDefault);
        SetAttribute(hwnd, kTextColor, kColorDefault);
        set &= ~kSetCaption;
    }

    if (set) {
        g_touched[hwnd] = set;
    } else if (was) {
        g_touched.erase(hwnd);
    }
}

void ApplyAll() {
    EnumWindows(
        [](HWND hwnd, LPARAM) -> BOOL {
            Apply(hwnd);
            return TRUE;
        },
        0);
}

// Puts back the defaults on the windows the mod changed (and that still exist).
void RestoreTouched() {
    for (auto [hwnd, set] : g_touched) {
        if (!IsWindow(hwnd)) {
            continue;
        }
        if (set & kSetBorder) {
            SetAttribute(hwnd, kBorderColor, kColorDefault);
        }
        if (set & kSetCaption) {
            SetAttribute(hwnd, kCaptionColor, kColorDefault);
            SetAttribute(hwnd, kTextColor, kColorDefault);
        }
    }
    g_touched.clear();
}
void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        g_touched.erase(hwnd);
    } else if (GetAncestor(hwnd, GA_ROOT) == hwnd) {
        Apply(hwnd);
    }
}

bool ReadDarkMode() {
    DWORD v = 1;
    DWORD size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    return v == 0;
}

DWORD WINAPI ThreadProc(LPVOID readyEvent) {
    MSG msg;
    // Create the message queue before Start() returns, so that a WM_QUIT
    // posted by Stop() can't be lost.
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent((HANDLE)readyEvent);

    // Dark mode changes are signalled through the Personalize key.
    HKEY key = nullptr;
    HANDLE changed = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0,
                  KEY_NOTIFY, &key);
    auto watch = [&] {
        if (key && changed) {
            RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, changed, TRUE);
        }
    };
    watch();

    g_dark = ReadDarkMode();
    ApplyAll();
    HWINEVENTHOOK hookShow =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, OnWinEvent, 0, 0, WINEVENT_OUTOFCONTEXT);

    bool quit = false;
    while (!quit) {
        DWORD count = changed ? 1 : 0;
        DWORD r = MsgWaitForMultipleObjects(count, &changed, FALSE, INFINITE, QS_ALLINPUT);
        if (count && r == WAIT_OBJECT_0) {
            watch();
            bool dark = ReadDarkMode();
            if (dark != g_dark) {
                g_dark = dark;
                ApplyAll();
            }
            continue;
        }
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    if (hookShow) {
        UnhookWinEvent(hookShow);
    }
    RestoreTouched();
    if (key) {
        RegCloseKey(key);
    }
    if (changed) {
        CloseHandle(changed);
    }
    return 0;
}

// Called in the shell process once the taskbar window exists (from
// Wh_ModAfterInit, or when Explorer creates the taskbar after the mod loaded).
void Start() {
    // Nothing to do with both features off.
    if (!g_settings.removeBorders && g_settings.captionColorRef == kColorDefault) {
        return;
    }
    if (g_started.exchange(true)) {
        return;
    }
    HANDLE ready = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!ready) {
        return;
    }
    g_thread = CreateThread(nullptr, 0, ThreadProc, ready, 0, &g_threadId);
    if (g_thread) {
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
}


void Stop() {
    g_guardBorders = false;
    if (g_thread) {
        PostThreadMessage(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

bool IsShellProcess() {
    DWORD pid = 0;
    GetWindowThreadProcessId(FindWindow(L"Shell_TrayWnd", nullptr), &pid);
    return pid == GetCurrentProcessId();
}

}  // namespace frame

// ---------------------------------------------------------------- lifecycle

template <typename T>
void HookExport(HMODULE module, const char* name, T hook, T* original) {
    auto target = module ? reinterpret_cast<T>(GetProcAddress(module, name)) : nullptr;
    if (target) {
        WindhawkUtils::SetFunctionHook(target, hook, original);
    } else {
        Wh_Log(L"Missing export %S", name);
    }
}

// Explorer-only hooks (called from Wh_ModInit in explorer.exe).
void Init() {
    HMODULE ux = LoadLibraryEx(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    HMODULE gdi = GetModuleHandle(L"gdi32.dll");
    HookExport(ux, "DrawThemeBackground", DrawThemeBackground_Hook, &DrawThemeBackground_Next);
    HookExport(ux, "DrawThemeBackgroundEx", DrawThemeBackgroundEx_Hook, &DrawThemeBackgroundEx_Next);
    HookExport(gdi, "Polyline", Polyline_Hook, &Polyline_Next);
    HookExport(ux, "OpenThemeData", OpenThemeData_Hook, &OpenThemeData_Orig);
    HookExport(ux, "OpenThemeDataEx", OpenThemeDataEx_Hook, &OpenThemeDataEx_Orig);
    HookExport(ux, "OpenThemeDataForDpi", OpenThemeDataForDpi_Hook, &OpenThemeDataForDpi_Orig);
    HookExport(ux, "CloseThemeData", CloseThemeData_Hook, &CloseThemeData_Orig);
    HookExport(gdi, "GdiAlphaBlend", GdiAlphaBlend_Hook, &GdiAlphaBlend_Orig);
    if (g_settings.lightPaneDivider) {
        HookExport(GetModuleHandle(L"user32.dll"), "EndPaint", EndPaint_Hook, &EndPaint_Orig);
    }
    if (g_settings.removeBorders) {
        frame::g_guardBorders = true;
        HookExport(LoadLibraryEx(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "DwmSetWindowAttribute",
                   frame::DwmSetWindowAttribute_Hook, &frame::DwmSetWindowAttribute_Orig);
    }
}

void AfterInit() {
    if (frame::IsShellProcess()) {
        frame::Start();
    }
}

// The taskbar was just created on this thread: this is the shell process.
void OnTaskbarCreated() {
    frame::Start();
}

void Uninit() {
    frame::Stop();
}

}  // namespace dimchrome
// ============================================================================
// Generic XAML attach (TAP) for one XAML framework
//
// Windows uses two XAML stacks in explorer.exe: File Explorer's header is
// WinUI 3 (Microsoft.UI.Xaml), the taskbar is system XAML (Windows.UI.Xaml).
// XamlHook<Traits> attaches to one of them through XAML diagnostics, reports
// every element added on an enabled thread to Traits::ApplyRules, and hands
// unstyled elements back to the diagnostics so they can be freed.
//
// The approach follows the Windows 11 File Explorer/Taskbar Styler mods by
// m417z (GPL-3.0).
//
// Traits provides:
//   CLSID kClsid; const wchar_t* kConnectionPrefix;
//   HMODULE DiagnosticsModule();
//   bool ApplyRules(winrt::Windows::Foundation::IInspectable const&);
//   void RestoreAllForCurrentThread();
//   using DispatcherQueue = ...;  // matching the framework
// ============================================================================

namespace xaml {

namespace wf = winrt::Windows::Foundation;

// XamlDiagnostics implements this too; xamlom.h doesn't declare it.
// UnregisterInstance drops the reference the diagnostics keep per element.
constexpr GUID IID_IXamlDiagnosticsTestHooks = {
    0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};
struct IXamlDiagnosticsTestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle, void**) = 0;
};

// Runs proc synchronously on the window's thread.
void RunOnWindowThread(HWND hwnd, void (*proc)()) {
    static const UINT msg = RegisterWindowMessage(L"Windhawk_RunOnWindowThread_" WH_MOD_ID);
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) {
        return;
    }
    if (tid == GetCurrentThreadId()) {
        proc();
        return;
    }
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
            auto cwp = (const CWPSTRUCT*)lp;
            if (code == HC_ACTION && cwp->message == msg) {
                ((void (*)())cwp->lParam)();
            }
            return CallNextHookEx(nullptr, code, wp, lp);
        },
        nullptr, tid);
    if (hook) {
        SendMessage(hwnd, msg, 0, (LPARAM)proc);
        UnhookWindowsHookEx(hook);
    }
}

template <class Traits>
class VisualTreeWatcher;

template <class Traits>
struct XamlHook {
    using Watcher = VisualTreeWatcher<Traits>;
    using Timer = decltype(std::declval<typename Traits::DispatcherQueue>().CreateTimer());

    static inline thread_local bool threadEnabled;
    static inline thread_local std::unordered_set<InstanceHandle> styledHandles;
    static inline thread_local std::vector<InstanceHandle> pendingRelease;
    static inline thread_local Timer releaseTimer{nullptr};
    static inline thread_local typename Timer::Tick_revoker releaseTimerRevoker;

    [[clang::no_destroy]] static inline winrt::com_ptr<Watcher> watcher;
    static inline SRWLOCK watcherLock = SRWLOCK_INIT;
    static inline std::atomic<bool> tapInjected;
    static inline std::atomic<bool> stopping;  // set by Detach(); no new work after it
    static inline PTP_TIMER retryTimer;
    static inline std::atomic<int> retriesLeft;

    // Every thread that was ever enabled, so uninit reaches it even after the
    // window that enabled it has closed.
    struct EnabledThread {
        DWORD id;
        HANDLE handle;  // SYNCHRONIZE, to notice the thread exiting
        typename Traits::DispatcherQueue queue{nullptr};
    };
    // The elements hold DispatcherQueue references that mustn't be released at
    // process exit; TeardownAllThreads releases them explicitly with reset().
    [[clang::no_destroy]] static inline std::optional<std::vector<EnabledThread>> enabledThreads{std::in_place};
    static inline SRWLOCK enabledThreadsLock = SRWLOCK_INIT;

    static typename Traits::DispatcherQueue CurrentQueue() {
        try {
            return Traits::DispatcherQueue::GetForCurrentThread();
        } catch (...) {
            return nullptr;
        }
    }

    // The queue may not exist yet when a thread is enabled (the desktop thread
    // gets WinUI 3 content only with its first context menu). Teardown falls
    // back to the thread's windows if it never appears.
    static void RegisterCurrentThread() {
        EnabledThread entry{GetCurrentThreadId(), OpenThread(SYNCHRONIZE, FALSE, GetCurrentThreadId()),
                            CurrentQueue()};
        AcquireSRWLockExclusive(&enabledThreadsLock);
        if (!enabledThreads) {  // torn down
            ReleaseSRWLockExclusive(&enabledThreadsLock);
            if (entry.handle) {
                CloseHandle(entry.handle);
            }
            return;
        }
        // Forget threads that have exited (each File Explorer window has one).
        std::erase_if(*enabledThreads, [](EnabledThread& t) {
            if (!t.handle || WaitForSingleObject(t.handle, 0) != WAIT_OBJECT_0) {
                return false;
            }
            CloseHandle(t.handle);
            return true;
        });
        enabledThreads->push_back(std::move(entry));
        ReleaseSRWLockExclusive(&enabledThreadsLock);
    }

    // Called on enabled threads as reports arrive, to pick up a queue that
    // didn't exist when the thread was registered.
    static inline thread_local bool threadQueueKnown;
    static void UpdateCurrentThreadQueue() {
        if (threadQueueKnown) {
            return;
        }
        auto queue = CurrentQueue();
        if (!queue) {
            return;
        }
        threadQueueKnown = true;
        DWORD id = GetCurrentThreadId();
        AcquireSRWLockExclusive(&enabledThreadsLock);
        if (enabledThreads) {
            for (auto& t : *enabledThreads) {
                if (t.id == id && !t.queue) {
                    t.queue = queue;
                }
            }
        }
        ReleaseSRWLockExclusive(&enabledThreadsLock);
    }

    // Fallback teardown for a thread without a queue: through one of its
    // windows, if it still has any.
    static void TeardownThroughWindow(DWORD threadId) {
        HWND hwnd = nullptr;
        EnumThreadWindows(
            threadId,
            [](HWND w, LPARAM lp) -> BOOL {
                *reinterpret_cast<HWND*>(lp) = w;
                return FALSE;
            },
            reinterpret_cast<LPARAM>(&hwnd));
        if (hwnd) {
            RunOnWindowThread(hwnd, [] {
                if (threadEnabled) {
                    TeardownCurrentThread();
                }
            });
        }
    }

    static winrt::com_ptr<Watcher> GetWatcher() {
        AcquireSRWLockShared(&watcherLock);
        auto w = watcher;
        ReleaseSRWLockShared(&watcherLock);
        return w;
    }

    static winrt::com_ptr<Watcher> ExchangeWatcher(winrt::com_ptr<Watcher> w) {
        AcquireSRWLockExclusive(&watcherLock);
        std::swap(watcher, w);
        ReleaseSRWLockExclusive(&watcherLock);
        return w;
    }

    // Unstyled elements are handed back once a burst of reports has settled.
    // Releasing from inside a report would re-enter XAML mid-walk, hence the
    // dispatcher timer.
    static void DrainReleases();

    static void QueueRelease(InstanceHandle h) {
        if (!h) {
            return;
        }
        pendingRelease.push_back(h);
        try {
            if (!releaseTimer) {
                auto queue = Traits::DispatcherQueue::GetForCurrentThread();
                if (!queue) {
                    return;
                }
                releaseTimer = queue.CreateTimer();
                releaseTimer.IsRepeating(false);
                releaseTimer.Interval(std::chrono::milliseconds{200});
                releaseTimerRevoker = releaseTimer.Tick(winrt::auto_revoke,
                                                        [](auto&&, auto&&) { DrainReleases(); });
            }
            releaseTimer.Start();  // restarts: drains 200 ms after the last report
        } catch (...) {
        }
    }

    static HRESULT InjectTAP() {
        HMODULE self = GetCurrentModuleHandle();
        WCHAR location[MAX_PATH];
        if (!self || !GetModuleFileName(self, location, ARRAYSIZE(location))) {
            return E_FAIL;
        }
        HMODULE diag = Traits::DiagnosticsModule();
        if (!diag) {
            return HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
        }
        auto ixde = reinterpret_cast<decltype(&InitializeXamlDiagnosticsEx)>(
            GetProcAddress(diag, "InitializeXamlDiagnosticsEx"));
        if (!ixde) {
            return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
        }
        // The connection name is numbered; try until one is found.
        HRESULT hr = E_FAIL;
        for (int i = 1; i <= 10000; ++i) {
            WCHAR conn[64];
            wsprintf(conn, L"%s%d", Traits::kConnectionPrefix, i);
            hr = ixde(conn, GetCurrentProcessId(), L"", location, Traits::kClsid, nullptr);
            if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
                Wh_Log(L"InjectTAP %s%d -> %08X", Traits::kConnectionPrefix, i, hr);
                break;
            }
        }
        return hr;
    }

    static void ScheduleRetry() {
        if (stopping) {
            return;
        }
        if (!retryTimer) {
            retriesLeft = 20;
            retryTimer = CreateThreadpoolTimer(
                [](PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
                    if (stopping || tapInjected || --retriesLeft < 0) {
                        return;
                    }
                    tapInjected = true;
                    if (FAILED(InjectTAP())) {
                        tapInjected = false;
                        ScheduleRetry();
                    }
                },
                nullptr, nullptr);
        }
        if (retryTimer) {
            FILETIME due = {};
            *(LONGLONG*)&due = -500 * 10000LL;  // 500 ms
            SetThreadpoolTimer(retryTimer, &due, 0, 0);
        }
    }

    // Enables the current thread and makes sure the TAP is attached.
    static void EnableCurrentThread() {
        if (stopping) {
            return;
        }
        if (!threadEnabled) {
            threadEnabled = true;
            threadQueueKnown = false;
            RegisterCurrentThread();
        }
        // Even on an enabled thread: a new window there may come after the
        // retries have run out.
        if (tapInjected.exchange(true)) {
            return;
        }
        HRESULT hr = InjectTAP();
        if (FAILED(hr)) {
            // The XAML framework may load a moment after the window appears.
            Wh_Log(L"InjectTAP failed: %08X, will retry", hr);
            tapInjected = false;
            ScheduleRetry();
        }
    }

    // Runs on each enabled UI thread during uninit.
    static void TeardownCurrentThread() {
        Traits::RestoreAllForCurrentThread();
        if (auto w = GetWatcher()) {
            for (InstanceHandle h : styledHandles) {
                w->ReleaseHandle(h);
            }
        }
        styledHandles.clear();
        if (releaseTimer) {
            try {
                releaseTimer.Stop();
            } catch (...) {
            }
        }
        releaseTimerRevoker.revoke();
        releaseTimer = nullptr;
        DrainReleases();
        threadEnabled = false;
    }

    // Runs TeardownCurrentThread on every enabled thread that still exists,
    // through its dispatcher queue, and waits for each one.
    static void TeardownAllThreads() {
        AcquireSRWLockExclusive(&enabledThreadsLock);
        std::vector<EnabledThread> threads;
        if (enabledThreads) {
            threads = std::move(*enabledThreads);
            enabledThreads.reset();
        }
        ReleaseSRWLockExclusive(&enabledThreadsLock);

        for (auto& thread : threads) {
            if (thread.id == GetCurrentThreadId()) {
                TeardownCurrentThread();
            } else if (!thread.queue) {
                TeardownThroughWindow(thread.id);
            } else if (thread.handle) {
                HANDLE done = CreateEvent(nullptr, TRUE, FALSE, nullptr);
                bool queued = false;
                try {
                    queued = done && thread.queue.TryEnqueue([done] {
                        if (threadEnabled) {
                            TeardownCurrentThread();
                        }
                        SetEvent(done);
                    });
                } catch (...) {
                }
                if (queued) {
                    // Either the teardown ran, or the thread (and with it
                    // everything it held) is gone.
                    HANDLE waits[] = {done, thread.handle};
                    WaitForMultipleObjects(2, waits, FALSE, INFINITE);
                } else {
                    TeardownThroughWindow(thread.id);
                }
                if (done) {
                    CloseHandle(done);
                }
            }
            if (thread.handle) {
                CloseHandle(thread.handle);
            }
        }
    }

    // Call after TeardownAllThreads.
    static void Detach() {
        stopping = true;
        if (retryTimer) {
            SetThreadpoolTimer(retryTimer, nullptr, 0, 0);
            WaitForThreadpoolTimerCallbacks(retryTimer, TRUE);
            CloseThreadpoolTimer(retryTimer);
            retryTimer = nullptr;
        }
        if (auto w = ExchangeWatcher(nullptr)) {
            w->WaitForAdviseThread();
            w->Unadvise();
        }
    }
};

template <class Traits>
class VisualTreeWatcher
    : public winrt::implements<VisualTreeWatcher<Traits>, IVisualTreeServiceCallback2, winrt::non_agile> {
    using Hook = XamlHook<Traits>;

   public:
    explicit VisualTreeWatcher(winrt::com_ptr<IUnknown> site) : m_diag(site.as<IXamlDiagnostics>()) {
        m_diag->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_testHooks.put_void());
        // AdviseVisualTreeChange can hang when called from this thread. The
        // handle is kept so that Detach() can wait for the call to return.
        this->AddRef();
        m_adviseThread = CreateThread(
            nullptr, 0,
            [](LPVOID p) -> DWORD {
                auto self = reinterpret_cast<VisualTreeWatcher*>(p);
                HRESULT hr = self->m_diag.template as<IVisualTreeService3>()->AdviseVisualTreeChange(self);
                if (FAILED(hr)) {
                    Wh_Log(L"AdviseVisualTreeChange failed: %08X", hr);
                }
                self->Release();
                return 0;
            },
            this, 0, nullptr);
        if (!m_adviseThread) {
            this->Release();
        }
    }

    ~VisualTreeWatcher() {
        if (m_adviseThread) {
            CloseHandle(m_adviseThread);
        }
    }

    void WaitForAdviseThread() {
        if (m_adviseThread) {
            WaitForSingleObject(m_adviseThread, INFINITE);
        }
    }

    void Unadvise() { m_diag.template as<IVisualTreeService3>()->UnadviseVisualTreeChange(this); }

    void ReleaseHandle(InstanceHandle handle) {
        if (m_testHooks) {
            m_testHooks->UnregisterInstance(handle);
        }
    }

   private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation,
                                                 VisualElement element,
                                                 VisualMutationType mutation) override try {
        if (!Hook::threadEnabled) {
            return S_OK;
        }
        Hook::UpdateCurrentThreadQueue();
        if (mutation == Add) {
            try {
                wf::IInspectable obj;
                if (SUCCEEDED(m_diag->GetIInspectableFromHandle(
                        element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj)))) &&
                    obj && Traits::ApplyRules(obj)) {
                    Hook::styledHandles.insert(element.Handle);
                }
            } catch (...) {
            }
            Hook::QueueRelease(element.Handle);
            Hook::QueueRelease(relation.Parent);
        } else if (mutation == Remove) {
            Hook::styledHandles.erase(element.Handle);
            Hook::QueueRelease(element.Handle);
        }
        return S_OK;
    } catch (...) {
        return S_OK;  // an error return stops further reports
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> m_diag;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_testHooks;
    HANDLE m_adviseThread = nullptr;
};

template <class Traits>
void XamlHook<Traits>::DrainReleases() {
    auto pending = std::move(pendingRelease);
    pendingRelease.clear();
    auto w = GetWatcher();
    if (!w) {
        return;
    }
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());
    for (InstanceHandle h : pending) {
        if (!styledHandles.contains(h)) {
            w->ReleaseHandle(h);
        }
    }
}

template <class Traits>
class TAP : public winrt::implements<TAP<Traits>, IObjectWithSite, winrt::non_agile> {
    using Hook = XamlHook<Traits>;

   public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override try {
        if (auto previous = Hook::ExchangeWatcher(nullptr)) {
            previous->Unadvise();
        }
        m_site.copy_from(site);
        if (m_site) {
            // Undo the reference InitializeXamlDiagnosticsEx took on our DLL.
            FreeLibrary(GetCurrentModuleHandle());
            Hook::ExchangeWatcher(winrt::make_self<VisualTreeWatcher<Traits>>(m_site));
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** ppv) noexcept override {
        return m_site.as(riid, ppv);
    }

   private:
    winrt::com_ptr<IUnknown> m_site;
};

template <class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override try {
        *ppv = nullptr;
        if (outer) {
            return CLASS_E_NOAGGREGATION;
        }
        return winrt::make<T>().as(riid, ppv);
    } catch (...) {
        return winrt::to_hresult();
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

// ---------------------------------------------------------------- property tracking

// Remembers each property's original local value so uninit can put it back.
// Values are "sticky": if the app's own code changes the property later (the
// taskbar re-shows its top line, for example), the value is set again.
template <class DependencyObject, class DependencyProperty>
struct AppliedValues {
    struct Entry {
        winrt::weak_ref<DependencyObject> element;
        DependencyProperty property{nullptr};
        wf::IInspectable original;  // local value before we changed it
        wf::IInspectable value;     // value we want
        int64_t token = 0;          // property-changed callback
    };
    std::vector<Entry> entries;
    bool reapplying = false;

    Entry* Find(DependencyObject const& d, DependencyProperty const& dp) {
        for (auto& e : entries) {
            if (e.property == dp) {
                if (auto el = e.element.get(); el && el == d) {
                    return &e;
                }
            }
        }
        return nullptr;
    }

    void Set(DependencyObject const& d, DependencyProperty const& dp, wf::IInspectable const& value) {
        Entry* entry = Find(d, dp);
        if (!entry) {
            // Elements that were destroyed can't call back; forget them.
            std::erase_if(entries, [](Entry const& e) { return !e.element.get(); });
            entries.push_back({winrt::make_weak(d), dp, d.ReadLocalValue(dp), value, 0});
            entry = &entries.back();
            entry->token = d.RegisterPropertyChangedCallback(
                dp, [this](DependencyObject const& sender, DependencyProperty const& prop) {
                    if (reapplying) {
                        return;
                    }
                    if (Entry* e = Find(sender, prop); e && sender.ReadLocalValue(prop) != e->value) {
                        reapplying = true;
                        try {
                            sender.SetValue(prop, e->value);
                        } catch (...) {
                        }
                        reapplying = false;
                    }
                });
        } else {
            entry->value = value;
        }
        reapplying = true;
        try {
            d.SetValue(dp, value);
        } catch (...) {
        }
        reapplying = false;
    }

    template <class UnsetValueFn>
    void RestoreAll(UnsetValueFn unsetValue) {
        reapplying = true;
        for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
            try {
                if (auto el = it->element.get()) {
                    if (it->token) {
                        el.UnregisterPropertyChangedCallback(it->property, it->token);
                    }
                    if (it->original == unsetValue()) {
                        el.ClearValue(it->property);
                    } else {
                        el.SetValue(it->property, it->original);
                    }
                }
            } catch (...) {
            }
        }
        entries.clear();
        reapplying = false;
    }
};
// ---------------------------------------------------------------- window helpers

template <class Pred>
std::vector<HWND> ProcessWindows(Pred pred) {
    struct Param {
        Pred* pred;
        std::vector<HWND> result;
    } param{&pred, {}};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto& p = *reinterpret_cast<Param*>(lp);
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid == GetCurrentProcessId() && (*p.pred)(hwnd)) {
                p.result.push_back(hwnd);
            }
            return TRUE;
        },
        (LPARAM)&param);
    return param.result;
}

bool ClassIs(HWND hwnd, const wchar_t* cls) {
    WCHAR buf[128];
    return hwnd && GetClassName(hwnd, buf, ARRAYSIZE(buf)) && _wcsicmp(buf, cls) == 0;
}

bool EndsWith(std::wstring_view s, std::wstring_view suffix) {
    return s.size() >= suffix.size() && s.substr(s.size() - suffix.size()) == suffix;
}

}  // namespace xaml

// ============================================================================
// File Explorer header styling (WinUI 3 / Microsoft.UI.Xaml)
//
//   Grid#NavigationBarControlGrid                 Background  = body
//   Path#SelectedBackgroundPath (selected tab)    Fill        = body
//   AddressBarControl > Grid#PART_LayoutRoot      Background  = header
//   AutoSuggestBox#FileExplorerSearchBox TextBox  Background  = header
//   AppBarSeparator                               Opacity     = 0.4
//   Command bar root grid                         BorderBrush = line
//   MenuFlyoutPresenter (context menus)           BorderThickness = 0
//
// Colours follow each element's ActualTheme.
// ============================================================================

namespace exui {

namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;

bool g_enabled = true;       // "Style the File Explorer header" setting
bool g_noMenuBorder = true;  // "Remove context menu borders" setting

thread_local xaml::AppliedValues<mux::DependencyObject, mux::DependencyProperty> g_applied;
struct ThemeWatch {
    winrt::weak_ref<mux::FrameworkElement> element;
    mux::FrameworkElement::ActualThemeChanged_revoker revoker;
};
thread_local std::vector<ThemeWatch> g_themeWatches;

enum class Tone { Body, Header, Line };

mux::Media::SolidColorBrush ToneBrush(Tone tone, mux::FrameworkElement const& fe) {
    bool dark = fe.ActualTheme() == mux::ElementTheme::Dark;
    BYTE v = 0;
    switch (tone) {
        case Tone::Body:   v = dark ? 0x19 : 0xFF; break;
        case Tone::Header: v = dark ? 0x20 : 0xF3; break;
        case Tone::Line:   v = dark ? 0x26 : 0xE5; break;
    }
    return mux::Media::SolidColorBrush(winrt::Windows::UI::Color{0xFF, v, v, v});
}

std::wstring ClassOf(mux::DependencyObject const& d) {
    return d ? std::wstring(winrt::get_class_name(d)) : std::wstring();
}

mux::DependencyObject ParentOf(mux::DependencyObject const& d) {
    return d ? mux::Media::VisualTreeHelper::GetParent(d) : nullptr;
}

bool HasAncestor(mux::DependencyObject d, int maxDepth, std::wstring_view classSuffix, std::wstring_view name) {
    for (int i = 0; i < maxDepth && (d = ParentOf(d)); ++i) {
        if (!xaml::EndsWith(ClassOf(d), classSuffix)) {
            continue;
        }
        if (auto fe = d.try_as<mux::FrameworkElement>(); fe && fe.Name() == name) {
            return true;
        }
    }
    return false;
}

bool ApplyToElement(mux::FrameworkElement const& fe, bool watchTheme) {
    std::wstring type = ClassOf(fe);
    std::wstring name(fe.Name());
    bool themed = true;

    if (xaml::EndsWith(type, L".Grid") && name == L"NavigationBarControlGrid") {
        g_applied.Set(fe, mux::Controls::Panel::BackgroundProperty(), ToneBrush(Tone::Body, fe));
    } else if (xaml::EndsWith(type, L".Path") && name == L"SelectedBackgroundPath") {
        g_applied.Set(fe, mux::Shapes::Shape::FillProperty(), ToneBrush(Tone::Body, fe));
    } else if (xaml::EndsWith(type, L".Grid") && name == L"PART_LayoutRoot" &&
               ClassOf(ParentOf(fe)) == L"FileExplorerExtensions.AddressBarControl") {
        g_applied.Set(fe, mux::Controls::Panel::BackgroundProperty(), ToneBrush(Tone::Header, fe));
    } else if (xaml::EndsWith(type, L".TextBox") &&
               HasAncestor(fe, 4, L".AutoSuggestBox", L"FileExplorerSearchBox")) {
        g_applied.Set(fe, mux::Controls::Control::BackgroundProperty(), ToneBrush(Tone::Header, fe));
    } else if (xaml::EndsWith(type, L".AppBarSeparator")) {
        g_applied.Set(fe, mux::UIElement::OpacityProperty(), winrt::box_value(0.4));
        themed = false;
    } else if (xaml::EndsWith(type, L".Grid") &&
               (name == L"CommandBarControlRootGrid" ||
                ClassOf(ParentOf(fe)) == L"FileExplorerExtensions.CommandBarControl_Wave1")) {
        g_applied.Set(fe, mux::Controls::Grid::BorderBrushProperty(), ToneBrush(Tone::Line, fe));
    } else {
        return false;
    }

    if (themed && watchTheme) {
        // Drop handlers of destroyed elements, and don't watch one twice (popup
        // content is reused, so the same element can be reported again).
        std::erase_if(g_themeWatches, [](ThemeWatch const& w) { return !w.element.get(); });
        bool watched = std::any_of(g_themeWatches.begin(), g_themeWatches.end(),
                                   [&](ThemeWatch const& w) { return w.element.get() == fe; });
        if (!watched) {
            // Re-pick colours when the element switches between light and dark.
            g_themeWatches.push_back(
                {winrt::make_weak(fe),
                 fe.ActualThemeChanged(winrt::auto_revoke,
                                       [](mux::FrameworkElement const& sender, wf::IInspectable const&) {
                                           try {
                                               ApplyToElement(sender, false);
                                           } catch (...) {
                                           }
                                       })});
        }
    }
    return true;
}


// Right-click menus are CommandBarFlyouts: a row of icon buttons
// (PrimaryItemsRoot) above a list (SecondaryItemsControl). Each draws its own
// 1px outline; submenus are plain MenuFlyoutPresenters.
// Returns the BorderThickness property to clear, or null if fe isn't one.
mux::DependencyProperty MenuOutlineProperty(mux::FrameworkElement const& fe) {
    std::wstring type = ClassOf(fe);
    std::wstring name(fe.Name());
    if (xaml::EndsWith(type, L".Grid") && name == L"PrimaryItemsRoot" &&
        xaml::EndsWith(ClassOf(ParentOf(ParentOf(ParentOf(ParentOf(fe))))), L".CommandBarFlyoutCommandBar")) {
        return mux::Controls::Grid::BorderThicknessProperty();
    }
    if (xaml::EndsWith(type, L".CommandBarOverflowPresenter") && name == L"SecondaryItemsControl") {
        return mux::Controls::Control::BorderThicknessProperty();
    }
    if (xaml::EndsWith(type, L".Border") && name.empty()) {
        auto layoutRoot = ParentOf(fe).try_as<mux::FrameworkElement>();
        if (layoutRoot && layoutRoot.Name() == L"LayoutRoot" &&
            xaml::EndsWith(ClassOf(ParentOf(layoutRoot)), L".CommandBarOverflowPresenter")) {
            return mux::Controls::Border::BorderThicknessProperty();
        }
    }
    return nullptr;
}

struct Traits {
    // {4F5B9A1E-6C33-4D6B-9C2A-2B1D7E0C9A11}
    static constexpr CLSID kClsid = {
        0x4f5b9a1e, 0x6c33, 0x4d6b, {0x9c, 0x2a, 0x2b, 0x1d, 0x7e, 0x0c, 0x9a, 0x11}};
    static constexpr const wchar_t* kConnectionPrefix = L"WinUIVisualDiagConnection";
    using DispatcherQueue = winrt::Microsoft::UI::Dispatching::DispatcherQueue;

    static HMODULE DiagnosticsModule() { return GetModuleHandle(L"Microsoft.Internal.FrameworkUdk.dll"); }

    static bool ApplyRules(wf::IInspectable const& obj) {
        auto fe = obj.try_as<mux::FrameworkElement>();
        if (!fe) {
            return false;
        }

        // Desktop and File Explorer right-click menus (and Explorer's own
        // dropdown menus) are WinUI 3 menu flyouts in windowed popups.
        if (g_noMenuBorder) {
            if (auto prop = MenuOutlineProperty(fe)) {
                g_applied.Set(fe, prop, winrt::box_value(mux::Thickness{0, 0, 0, 0}));
                return true;
            }
        }
        if (g_noMenuBorder && xaml::EndsWith(ClassOf(fe), L"FlyoutPresenter")) {

            g_applied.Set(fe, mux::Controls::Control::BorderThicknessProperty(),
                          winrt::box_value(mux::Thickness{0, 0, 0, 0}));
            return true;
        }
        return g_enabled && ApplyToElement(fe, true);
    }

    static void RestoreAllForCurrentThread() {
        g_themeWatches.clear();
        g_applied.RestoreAll([] { return mux::DependencyProperty::UnsetValue(); });
    }
};

using Hook = xaml::XamlHook<Traits>;

bool IsFileExplorerWindow(HWND hwnd) {
    // Control Panel uses the legacy frame (a WorkerW child), with no XAML.
    return xaml::ClassIs(hwnd, L"CabinetWClass") && !FindWindowEx(hwnd, nullptr, L"WorkerW", nullptr);
}

// Context menus open on the thread of the window they belong to: the desktop
// (Progman) or a File Explorer window. Their popup windows are created there.
bool IsMenuHostWindow(HWND hwnd) {
    return xaml::ClassIs(hwnd, L"Progman") || xaml::ClassIs(hwnd, L"Microsoft.UI.Content.PopupWindowSiteBridge");
}

bool IsHookWindow(HWND hwnd) {
    return ((g_enabled || g_noMenuBorder) && IsFileExplorerWindow(hwnd)) ||
           (g_noMenuBorder && IsMenuHostWindow(hwnd));
}

void OnWindowCreated(HWND hwnd) {
    if (IsHookWindow(hwnd)) {
        Hook::EnableCurrentThread();
    }
}

void AfterInit() {
    for (HWND hwnd : xaml::ProcessWindows(IsHookWindow)) {
        xaml::RunOnWindowThread(hwnd, [] { Hook::EnableCurrentThread(); });
    }
}

void Uninit() {
    Hook::TeardownAllThreads();
    Hook::Detach();
}

}  // namespace exui

// ============================================================================
// Taskbar and Start menu styling (system XAML / Windows.UI.Xaml)
//
//   Rectangle#BackgroundStroke   Visibility      = Collapsed  (top line / edge)
//   Border#AcrylicBorder         BorderThickness = 0          (borders)
//   Border#AppBorder             BorderThickness = 0          (Search panel)
//
// Runs in explorer.exe (taskbar and its flyouts), StartMenuExperienceHost.exe
// (Start menu) and SearchHost.exe (Windows Search).
// ============================================================================

namespace tbui {

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

bool g_hideTopLine = true;
bool g_noFlyoutBorders = true;
bool g_isStartMenuProcess = false;
bool g_isSearchProcess = false;
bool g_isShellProcess = false;      // ShellExperienceHost.exe / ShellHost.exe
bool g_evenStartBackground = true;  // hide the Start menu's lighter top overlay

thread_local xaml::AppliedValues<wux::DependencyObject, wux::DependencyProperty> g_applied;


struct Traits {
    // {9D7C2E61-0B4A-4F8E-A6D3-5E1C8B2F7A42}
    static constexpr CLSID kClsid = {
        0x9d7c2e61, 0x0b4a, 0x4f8e, {0xa6, 0xd3, 0x5e, 0x1c, 0x8b, 0x2f, 0x7a, 0x42}};
    static constexpr const wchar_t* kConnectionPrefix = L"VisualDiagConnection";
    using DispatcherQueue = winrt::Windows::System::DispatcherQueue;

    static HMODULE DiagnosticsModule() {
        return GetModuleHandle(L"Windows.UI.Xaml.dll");
    }

    static bool ApplyRules(wf::IInspectable const& obj) {
        auto fe = obj.try_as<wux::FrameworkElement>();
        if (!fe) {
            return false;
        }
        std::wstring type(winrt::get_class_name(fe));
        std::wstring name(fe.Name());

        if (g_hideTopLine && name == L"BackgroundStroke" && xaml::EndsWith(type, L".Rectangle")) {
            // Visibility alone can be overridden by the taskbar's own state
            // animations, so also make the line fully transparent.
            g_applied.Set(fe, wux::UIElement::VisibilityProperty(), winrt::box_value(wux::Visibility::Collapsed));
            g_applied.Set(fe, wux::UIElement::OpacityProperty(), winrt::box_value(0.0));
            g_applied.Set(fe, wux::Shapes::Shape::FillProperty(),
                          wux::Media::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
            return true;
        }
        if (g_isStartMenuProcess && g_evenStartBackground && name == L"AcrylicOverlay" &&
            xaml::EndsWith(type, L".Border")) {
            g_applied.Set(fe, wux::UIElement::VisibilityProperty(), winrt::box_value(wux::Visibility::Collapsed));
            return true;
        }
        // Windows Search draws its panel outline with AppBorder (AccentAppBorder
        // when the accent colour is shown on Start).
        if (g_isSearchProcess && g_noFlyoutBorders && (name == L"AppBorder" || name == L"AccentAppBorder") &&
            xaml::EndsWith(type, L".Border")) {
            g_applied.Set(fe, wux::Controls::Border::BorderThicknessProperty(),
                          winrt::box_value(wux::Thickness{0, 0, 0, 0}));
            return true;
        }
        if (g_noFlyoutBorders && name == L"AcrylicBorder" && xaml::EndsWith(type, L".Border")) {
            g_applied.Set(fe, wux::Controls::Border::BorderThicknessProperty(),
                          winrt::box_value(wux::Thickness{0, 0, 0, 0}));
            return true;
        }
        if (g_noFlyoutBorders && !g_isStartMenuProcess && !g_isSearchProcess) {
            if (auto prop = FlyoutOutlineProperty(fe, type, name)) {
                g_applied.Set(fe, prop, winrt::box_value(wux::Thickness{0, 0, 0, 0}));
                return true;
            }
        }
        return false;
    }

    // Flyout panels (Quick Settings, notification centre and calendar, toasts,
    // keyboard layout, tray overflow) draw their outer edge as a uniform 1px
    // line in the system flyout stroke colour, #66757575.
    static wux::DependencyProperty FlyoutOutlineProperty(wux::FrameworkElement const& fe, std::wstring const& type,
                                                         std::wstring const& name) {
        wux::DependencyProperty prop{nullptr};
        wux::Thickness th{};
        wux::Media::Brush brush{nullptr};
        if (auto b = fe.try_as<wux::Controls::Border>()) {
            prop = wux::Controls::Border::BorderThicknessProperty(); th = b.BorderThickness(); brush = b.BorderBrush();
        } else if (auto g = fe.try_as<wux::Controls::Grid>()) {
            prop = wux::Controls::Grid::BorderThicknessProperty(); th = g.BorderThickness(); brush = g.BorderBrush();
        } else {
            return nullptr;
        }
        if (name == L"OverflowFlyoutBackgroundBorder") {
            return prop;  // tray overflow (#33000000)
        }
        if (th.Left != 1 || th.Top != 1 || th.Right != 1 || th.Bottom != 1) {
            return nullptr;
        }
        auto solid = brush.try_as<wux::Media::SolidColorBrush>();
        if (!solid) {
            return nullptr;
        }
        auto c = solid.Color();
        return (c.A == 0x66 && c.R == 0x75 && c.G == 0x75 && c.B == 0x75) ? prop : nullptr;
    }

    static void RestoreAllForCurrentThread() {
        g_applied.RestoreAll([] { return wux::DependencyProperty::UnsetValue(); });
    }
};

using Hook = xaml::XamlHook<Traits>;

// Processes whose XAML lives on a CoreWindow (attached a moment after it opens).
bool IsCoreWindowProcess() {
    return g_isStartMenuProcess || g_isSearchProcess || g_isShellProcess;
}

bool Enabled() {
    return g_hideTopLine || g_noFlyoutBorders || (g_isStartMenuProcess && g_evenStartBackground);
}

// The taskbar's XAML lives in a DesktopWindowContentBridge child of the taskbar
// window. Flyouts and the input switcher get their own XAML host windows. The
// Start menu's XAML lives on its CoreWindow.
bool IsTaskbarXamlWindow(HWND hwnd) {
    if (IsCoreWindowProcess()) {
        return xaml::ClassIs(hwnd, L"Windows.UI.Core.CoreWindow");
    }
    if (xaml::ClassIs(hwnd, L"XamlExplorerHostIslandWindow") ||
        xaml::ClassIs(hwnd, L"Shell_InputSwitchTopLevelWindow")) {
        return true;
    }
    if (xaml::ClassIs(hwnd, L"Windows.UI.Composition.DesktopWindowContentBridge")) {
        HWND parent = GetParent(hwnd);
        return xaml::ClassIs(parent, L"Shell_TrayWnd") || xaml::ClassIs(parent, L"Shell_SecondaryTrayWnd");
    }
    return false;
}

// Delayed attach timers (Search and the shell hosts). They belong to a cleanup
// group, so that uninit can cancel the pending ones and wait for running ones.
SRWLOCK g_delayLock = SRWLOCK_INIT;
PTP_CLEANUP_GROUP g_delayGroup;
TP_CALLBACK_ENVIRON g_delayEnv;
std::atomic<bool> g_stopping;

void AttachLater(HWND hwnd) {
    AcquireSRWLockExclusive(&g_delayLock);
    if (!g_stopping && !g_delayGroup) {
        g_delayGroup = CreateThreadpoolCleanupGroup();
        if (g_delayGroup) {
            InitializeThreadpoolEnvironment(&g_delayEnv);
            SetThreadpoolCallbackCleanupGroup(&g_delayEnv, g_delayGroup, nullptr);
        }
    }
    PTP_TIMER timer = nullptr;
    if (!g_stopping && g_delayGroup) {
        timer = CreateThreadpoolTimer(
            [](PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_TIMER) {
                if (!g_stopping) {
                    xaml::RunOnWindowThread((HWND)ctx, [] { Hook::EnableCurrentThread(); });
                }
            },
            hwnd, &g_delayEnv);
    }
    // Armed under the lock: CancelDelayedAttaches can't close it in between.
    if (timer) {
        FILETIME due = {};
        *(LONGLONG*)&due = -1000 * 10000LL;  // 1 s
        SetThreadpoolTimer(timer, &due, 0, 0);
    }
    ReleaseSRWLockExclusive(&g_delayLock);
}

void CancelDelayedAttaches() {
    AcquireSRWLockExclusive(&g_delayLock);
    g_stopping = true;
    PTP_CLEANUP_GROUP group = std::exchange(g_delayGroup, nullptr);
    ReleaseSRWLockExclusive(&g_delayLock);
    if (group) {
        CloseThreadpoolCleanupGroupMembers(group, TRUE, nullptr);
        CloseThreadpoolCleanupGroup(group);
        DestroyThreadpoolEnvironment(&g_delayEnv);
    }
}

void OnWindowCreated(HWND hwnd) {
    if (!Enabled() || !IsTaskbarXamlWindow(hwnd)) {
        return;
    }
    if (g_isSearchProcess || g_isShellProcess) {
        // The XAML of these isn't ready when the window is created; attach a
        // moment later, on the window's own thread.
        AttachLater(hwnd);
        return;
    }
    Hook::EnableCurrentThread();
}

std::vector<HWND> ExistingWindows() {
    std::vector<HWND> result = xaml::ProcessWindows(IsTaskbarXamlWindow);  // top-level hosts
    if (IsCoreWindowProcess()) {
        return result;
    }
    for (HWND tray : xaml::ProcessWindows([](HWND h) {
             return xaml::ClassIs(h, L"Shell_TrayWnd") || xaml::ClassIs(h, L"Shell_SecondaryTrayWnd");
         })) {
        if (HWND bridge = FindWindowEx(tray, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr)) {
            result.push_back(bridge);
        }
    }
    return result;
}

void AfterInit() {
    if (!Enabled()) {
        return;
    }
    auto windows = ExistingWindows();
    for (HWND hwnd : windows) {
        xaml::RunOnWindowThread(hwnd, [] { Hook::EnableCurrentThread(); });
    }
}

void Uninit() {
    CancelDelayedAttaches();
    Hook::TeardownAllThreads();
    Hook::Detach();
}

}  // namespace tbui

// ============================================================================
// Shared window-creation hooks and the TAP COM server
// ============================================================================

namespace xamlglue {

bool g_explorerProcess = false;  // set by Wh_ModInit

void OnWindowCreated(HWND hwnd) {
    if (g_explorerProcess && xaml::ClassIs(hwnd, L"Shell_TrayWnd")) {
        dimchrome::OnTaskbarCreated();
    }
    exui::OnWindowCreated(hwnd);
    tbui::OnWindowCreated(hwnd);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Orig;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title, DWORD style, int x, int y, int w,
                                 int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExW_Orig(exStyle, cls, title, style, x, y, w, h, parent, menu, inst, param);
    if (hwnd) {
        OnWindowCreated(hwnd);
    }
    return hwnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                           HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Orig;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title, DWORD style, int x, int y, int w,
                                    int h, HWND parent, HMENU menu, HINSTANCE inst, PVOID param, DWORD band) {
    HWND hwnd = CreateWindowInBand_Orig(exStyle, cls, title, style, x, y, w, h, parent, menu, inst, param, band);
    if (hwnd) {
        OnWindowCreated(hwnd);
    }
    return hwnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                             HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Orig;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR title, DWORD style, int x, int y, int w,
                                      int h, HWND parent, HMENU menu, HINSTANCE inst, PVOID param, DWORD band,
                                      DWORD typeFlags) {
    HWND hwnd = CreateWindowInBandEx_Orig(exStyle, cls, title, style, x, y, w, h, parent, menu, inst, param, band,
                                          typeFlags);
    if (hwnd) {
        OnWindowCreated(hwnd);
    }
    return hwnd;
}

void Init() {
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Orig);
    HMODULE user32 = GetModuleHandle(L"user32.dll");
    if (auto p = (CreateWindowInBand_t)GetProcAddress(user32, "CreateWindowInBand")) {
        WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Orig);
    }
    if (auto p = (CreateWindowInBandEx_t)GetProcAddress(user32, "CreateWindowInBandEx")) {
        WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook, &CreateWindowInBandEx_Orig);
    }
}

}  // namespace xamlglue

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID clsid, REFIID riid, LPVOID* ppv) try {
    *ppv = nullptr;
    if (clsid == exui::Traits::kClsid) {
        return winrt::make<xaml::SimpleFactory<xaml::TAP<exui::Traits>>>().as(riid, ppv);
    }
    if (clsid == tbui::Traits::kClsid) {
        return winrt::make<xaml::SimpleFactory<xaml::TAP<tbui::Traits>>>().as(riid, ppv);
    }
    return CLASS_E_CLASSNOTAVAILABLE;
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) _Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}

#pragma clang diagnostic pop

// ============================================================================
// Taskbar tray icon spacing and grid
//
// From "Taskbar tray icon spacing and grid" by m417z (GPL-3.0), unchanged apart
// from being wrapped in a namespace and having its entry points renamed.
// https://github.com/ramensoftware/windhawk-mods
// ============================================================================

namespace tray {
using namespace winrt::Windows::UI::Xaml;

enum class GridArrangement {
    rowFirstLeftToRight,
    columnFirstTopToBottom,
    rowFirstBottomRowFirst,
    columnFirstBottomToTop,
    columnFirstBottomToTopRightToLeft,
};

struct {
    int notificationIconWidth;
    int notificationIconRows;
    GridArrangement gridArrangement;
    int overflowIconWidth;
    int overflowIconsPerRow;
} g_settings;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_unloading;

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

// Only accessed from the taskbar thread, which is also where it's cleared in
// ApplySettings, rather than by the destructor at process exit.
[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>> g_autoRevokerList{
    std::in_place};

winrt::weak_ref<FrameworkElement> g_notificationAreaIconsStackPanel;
winrt::weak_ref<FrameworkElement> g_overflowRootGrid;

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

FrameworkElement FindParentByName(FrameworkElement element, PCWSTR name) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }

        if (parent.Name() == name) {
            return parent;
        }
    }
}

bool IsChildOfElementByName(FrameworkElement element, PCWSTR name) {
    return !!FindParentByName(element, name);
}

FrameworkElement FindParentByClassName(FrameworkElement element,
                                       PCWSTR className) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }

        if (winrt::get_class_name(parent) == className) {
            return parent;
        }
    }
}

bool IsChildOfElementByClassName(FrameworkElement element, PCWSTR className) {
    return !!FindParentByClassName(element, className);
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

template <typename T>
T FindDescendant(DependencyObject element) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        if (auto result = child.try_as<T>()) {
            return result;
        }

        if (auto result = FindDescendant<T>(child)) {
            return result;
        }
    }

    return nullptr;
}

FrameworkElement FindDescendantByName(DependencyObject element, PCWSTR name) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        auto childElement = child.try_as<FrameworkElement>();
        if (childElement && childElement.Name() == name) {
            return childElement;
        }

        if (auto result = FindDescendantByName(child, name)) {
            return result;
        }
    }

    return nullptr;
}

bool IsCurrentVisualState(FrameworkElement element,
                          PCWSTR groupName,
                          PCWSTR stateName) {
    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(element)) {
        if (group.Name() == groupName) {
            auto currentState = group.CurrentState();
            return currentState && currentState.Name() == stateName;
        }
    }

    return false;
}

// The native vertical taskbar switches the tray to a vertical layout with a
// visual state. A tray which is rotated as a whole keeps the horizontal layout.
bool IsVerticalSystemTray(FrameworkElement systemTrayFrameGrid) {
    return IsCurrentVisualState(systemTrayFrameGrid, L"OrientationStates",
                                L"VerticalOrientation");
}

void ApplyNotifyIconViewOverflowStyle(FrameworkElement notifyIconViewElement,
                                      int width) {
    Wh_Log(L"Setting MinWidth=%d for NotifyIconView (overflow)", width);
    notifyIconViewElement.MinWidth(width);

    Wh_Log(L"Setting Height=%d for NotifyIconView (overflow)", width);
    notifyIconViewElement.Height(width);

    FrameworkElement child = notifyIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid"))) {
        EnumChildElements(child, [](FrameworkElement child) {
            auto className = winrt::get_class_name(child);
            if (className == L"SystemTray.ImageIconContent") {
                auto containerGrid = FindChildByName(child, L"ContainerGrid")
                                         .try_as<Controls::Grid>();
                if (containerGrid) {
                    Wh_Log(L"Setting Padding=0 for ContainerGrid");
                    containerGrid.Padding(Thickness{});
                }
            } else {
                Wh_Log(L"Unsupported class name %s of child",
                       className.c_str());
            }

            return false;
        });
    }
}

// With a vertical tray, the width is the extent of the icon along the taskbar,
// its height.
void ApplyNotifyIconViewStyle(FrameworkElement notifyIconViewElement,
                              int width,
                              bool vertical = false) {
    if (vertical) {
        Wh_Log(L"Setting MinHeight=%d for NotifyIconView", width);
        notifyIconViewElement.MinHeight(width);

        // The icon fills its column, which can be narrower than the minimum
        // width of the icon style.
        if (g_unloading) {
            notifyIconViewElement.as<DependencyObject>().ClearValue(
                FrameworkElement::MinWidthProperty());
        } else {
            notifyIconViewElement.MinWidth(0);
        }
    } else {
        Wh_Log(L"Setting MinWidth=%d for NotifyIconView", width);
        notifyIconViewElement.MinWidth(width);
    }

    FrameworkElement child = notifyIconViewElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByName(child, L"ContentGrid"))) {
        EnumChildElements(child, [width](FrameworkElement child) {
            auto className = winrt::get_class_name(child);
            if (className == L"SystemTray.TextIconContent" ||
                className == L"SystemTray.ImageIconContent") {
                auto containerGrid = FindChildByName(child, L"ContainerGrid")
                                         .try_as<Controls::Grid>();
                if (containerGrid) {
                    Wh_Log(L"Setting Padding=0 for ContainerGrid");
                    containerGrid.Padding(Thickness{});
                }
            } else if (className == L"SystemTray.LanguageTextIconContent") {
                child.Width(std::numeric_limits<double>::quiet_NaN());

                // Every language has a different width. ENG is 24. Default
                // width is 44.
                double minWidth = width + 12;
                Wh_Log(L"Setting MinWidth=%f for LanguageTextIconContent",
                       minWidth);
                child.MinWidth(minWidth);
            } else {
                Wh_Log(L"Unsupported class name %s of child",
                       className.c_str());
            }

            return false;
        });
    }
}

void ApplyNotifyIconsStackPanelGridStyle(FrameworkElement stackPanel,
                                         int rows,
                                         int width) {
    double itemHeight = 0;
    if (rows > 1) {
        double stackPanelHeight = stackPanel.ActualHeight();
        double gap = stackPanelHeight - 16 * rows;
        double gapPerItem = std::fmax(gap, 0.0) / (rows + 1);
        // Force the gap to be an even number to prevent blurry icons.
        int gapPerItemEven = static_cast<int>(gapPerItem) / 2 * 2;
        itemHeight = 16 + gapPerItemEven;
    }

    // Count children first for row-first arrangements.
    int childCount = Media::VisualTreeHelper::GetChildrenCount(stackPanel);
    int cols = (childCount + rows - 1) / rows;

    GridArrangement arrangement = g_settings.gridArrangement;

    int indexIter = 0;
    EnumChildElements(stackPanel, [width, rows, itemHeight, cols, arrangement,
                                   &indexIter](FrameworkElement child) {
        int index = indexIter++;

        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        if (rows > 1) {
            child.Height(itemHeight);

            int col, row;
            switch (arrangement) {
                case GridArrangement::rowFirstLeftToRight:
                    col = index % cols;
                    row = index / cols;
                    break;
                case GridArrangement::columnFirstTopToBottom:
                    col = index / rows;
                    row = index % rows;
                    break;
                case GridArrangement::rowFirstBottomRowFirst:
                    col = index % cols;
                    row = (rows - 1) - (index / cols);
                    break;
                case GridArrangement::columnFirstBottomToTop:
                    col = index / rows;
                    row = (rows - 1) - (index % rows);
                    break;
                case GridArrangement::columnFirstBottomToTopRightToLeft:
                    col = (cols - 1) - (index / rows);
                    row = (rows - 1) - (index % rows);
                    break;
            }

            Media::TranslateTransform transform;

            int xOffset = width * (col - index);
            transform.X(xOffset);

            double yOffset = itemHeight * row - itemHeight * (rows - 1) / 2;
            transform.Y(yOffset);

            child.RenderTransform(transform);
        } else {
            auto childDp = child.as<DependencyObject>();
            childDp.ClearValue(FrameworkElement::HeightProperty());
            childDp.ClearValue(UIElement::RenderTransformProperty());
        }

        return false;
    });

    if (rows > 1) {
        int desiredWidth = width * ((indexIter + rows - 1) / rows);
        stackPanel.Width(desiredWidth);
    } else {
        stackPanel.as<DependencyObject>().ClearValue(
            FrameworkElement::WidthProperty());
    }

    g_notificationAreaIconsStackPanel = stackPanel;
}

void ApplyNotifyIconsStackPanelGridStyleOfIcon(
    FrameworkElement notifyIconViewElement,
    int rows,
    int width) {
    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(notifyIconViewElement)
            .try_as<FrameworkElement>();
    if (!contentPresenter || winrt::get_class_name(contentPresenter) !=
                                 L"Windows.UI.Xaml.Controls.ContentPresenter") {
        return;
    }

    auto stackPanel = Media::VisualTreeHelper::GetParent(contentPresenter)
                          .try_as<FrameworkElement>();
    if (!stackPanel || winrt::get_class_name(stackPanel) !=
                           L"Windows.UI.Xaml.Controls.StackPanel") {
        return;
    }

    ApplyNotifyIconsStackPanelGridStyle(stackPanel, rows, width);
}

// A vertical tray which is wide enough arranges the icons in a wrap grid, with
// rows of a fixed height, 44 by default.
void ApplyNotifyIconsWrapGridStyle(Controls::WrapGrid wrapGrid, int width) {
    int itemHeight = g_unloading ? 44 : width;
    Wh_Log(L"Setting ItemHeight=%d for WrapGrid", itemHeight);
    wrapGrid.ItemHeight(itemHeight);
}

void ApplyNotifyIconsWrapGridStyleOfIcon(FrameworkElement notifyIconViewElement,
                                         int width) {
    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(notifyIconViewElement)
            .try_as<FrameworkElement>();
    if (!contentPresenter) {
        return;
    }

    auto wrapGrid = Media::VisualTreeHelper::GetParent(contentPresenter)
                        .try_as<Controls::WrapGrid>();
    if (!wrapGrid) {
        return;
    }

    ApplyNotifyIconsWrapGridStyle(wrapGrid, width);
}

// The rows of a horizontal tray are the columns of a vertical one, as with a
// tray which is rotated as a whole. The columns split the frame width. With a
// single row, as many columns are used as fit an icon with 8 pixels of padding
// on each side. That's 48 for the default icon width of 32, the width of the
// vertical taskbar without labels.
bool ApplyNotifyIconsWrapGridColumns(
    Controls::ItemsControl notificationAreaIcons,
    int rows,
    int width) {
    auto wrapGrid =
        notificationAreaIcons.ItemsPanelRoot().try_as<Controls::WrapGrid>();
    auto systemTrayFrame = FindParentByClassName(notificationAreaIcons,
                                                 L"SystemTray.SystemTrayFrame");
    if (!wrapGrid || !systemTrayFrame) {
        return false;
    }

    double frameWidth = systemTrayFrame.Width();
    if (!(frameWidth > 0)) {
        return false;
    }

    int maxColumns;
    if (rows > 1) {
        // Columns narrower than a 16 pixel icon with the edge inset of the
        // first and last columns would overlap.
        maxColumns = std::min(rows, (int)(frameWidth / 20));
    } else {
        maxColumns = (int)(frameWidth / (width + 16));
    }

    int itemCount = notificationAreaIcons.Items().Size();
    int columns = std::clamp(itemCount, 1, std::max(1, maxColumns));

    double scale = 1;
    if (auto xamlRoot = wrapGrid.XamlRoot()) {
        scale = xamlRoot.RasterizationScale();
    }

    double itemWidth =
        std::max(1.0, std::floor(frameWidth / columns * scale) / scale);

    Wh_Log(L"Setting MaximumRowsOrColumns=%d, ItemWidth=%f for WrapGrid",
           columns, itemWidth);
    wrapGrid.MaximumRowsOrColumns(columns);
    wrapGrid.ItemWidth(itemWidth);

    return true;
}

// Like the taskbar, insets the first and last icons of each row from the frame
// edges, but for the columns of the grid instead of the default ones.
bool ApplyNotifyIconsWrapGridEdgePadding(Controls::ItemsControl itemsControl,
                                         unsigned int itemCount) {
    auto wrapGrid = itemsControl.ItemsPanelRoot().try_as<Controls::WrapGrid>();
    auto systemTrayFrame =
        FindParentByClassName(itemsControl, L"SystemTray.SystemTrayFrame");
    if (!wrapGrid || !systemTrayFrame) {
        return false;
    }

    double frameWidth = systemTrayFrame.Width();
    double itemWidth = wrapGrid.ItemWidth();
    int maximumColumns = wrapGrid.MaximumRowsOrColumns();
    if (!(frameWidth > 0) || !(itemWidth > 0) || maximumColumns < 1) {
        return false;
    }

    constexpr double kInset = 4;
    unsigned int columns = maximumColumns;
    unsigned int rows = (itemCount + columns - 1) / columns;
    double leftover = std::max(frameWidth - itemWidth * columns, 0.0);

    for (unsigned int i = 0; i < itemCount; i++) {
        auto container = itemsControl.ContainerFromIndex(static_cast<int>(i));
        if (!container) {
            continue;
        }

        auto control = FindDescendant<Controls::Control>(container);
        if (!control) {
            continue;
        }

        unsigned int row = i / columns;
        unsigned int column = i % columns;
        unsigned int rowItemCount =
            row == rows - 1 ? itemCount - row * columns : columns;

        Thickness padding{};
        if (column == 0) {
            padding.Left = kInset;
        }

        if (column == rowItemCount - 1) {
            double rowLeftover = rowItemCount == columns ? leftover : 0;
            padding.Right = std::max(kInset - rowLeftover, 0.0);
        }

        control.Padding(padding);

        // The content of icons with a background is inset with the background.
        auto contentGrid = FindDescendantByName(control, L"ContentGrid");
        if (!contentGrid) {
            continue;
        }

        if (FindDescendantByName(control, L"BackgroundBorder")) {
            contentGrid.Margin(padding);
        } else {
            contentGrid.as<DependencyObject>().ClearValue(
                FrameworkElement::MarginProperty());
        }
    }

    return true;
}

// The compact layout of a vertical tray, used when the taskbar doesn't show
// labels, stacks the icons in a single column. For a grid, the icons get the
// wrap grid of the detailed layout, and the rest of the compact layout is kept.
// Returns whether the panel was changed.
bool ApplyNotifyIconsCompactLayoutPanel(
    FrameworkElement systemTrayFrameGrid,
    Controls::ItemsControl notificationAreaIcons,
    int rows) {
    if (!IsCurrentVisualState(systemTrayFrameGrid, L"LayoutStates",
                              L"VerticalCompactLayout")) {
        return false;
    }

    // The panels which the layout states set.
    auto resources = Application::Current().Resources();
    auto compactPanel =
        resources
            .TryLookup(winrt::box_value(L"VerticalNotificationAreaIconsPanel"))
            .try_as<Controls::ItemsPanelTemplate>();
    auto detailedPanel =
        resources
            .TryLookup(winrt::box_value(L"DetailedNotificationAreaIconsPanel"))
            .try_as<Controls::ItemsPanelTemplate>();
    if (!compactPanel || !detailedPanel) {
        Wh_Log(L"Notification area icons panel resources not found");
        return false;
    }

    bool hasDetailedPanel = notificationAreaIcons.ItemsPanel() == detailedPanel;
    if ((rows > 1) == hasDetailedPanel) {
        return false;
    }

    Wh_Log(L"Setting %s panel for NotificationAreaIcons",
           rows > 1 ? L"detailed" : L"compact");
    notificationAreaIcons.ItemsPanel(rows > 1 ? detailedPanel : compactPanel);
    return true;
}

bool ApplyNotifyIconsStyle(FrameworkElement notificationAreaIcons,
                           int rows,
                           int width,
                           bool vertical) {
    FrameworkElement itemsPanel = nullptr;

    FrameworkElement child = notificationAreaIcons;
    if ((child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = EnumChildElements(child, [](FrameworkElement child) {
             return !!child.try_as<Controls::Panel>();
         }))) {
        itemsPanel = child;
    }

    if (!itemsPanel) {
        return false;
    }

    EnumChildElements(itemsPanel, [width, vertical](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement notifyIconViewElement =
            FindChildByName(child, L"NotifyItemIcon");
        if (!notifyIconViewElement) {
            Wh_Log(L"Failed to get notifyIconViewElement of child");
            return false;
        }

        ApplyNotifyIconViewStyle(notifyIconViewElement, width, vertical);
        return false;
    });

    if (!vertical) {
        ApplyNotifyIconsStackPanelGridStyle(itemsPanel, rows, width);
    } else if (auto wrapGrid = itemsPanel.try_as<Controls::WrapGrid>()) {
        ApplyNotifyIconsWrapGridStyle(wrapGrid, width);

        auto itemsControl =
            notificationAreaIcons.try_as<Controls::ItemsControl>();
        if (itemsControl &&
            ApplyNotifyIconsWrapGridColumns(itemsControl, rows, width)) {
            ApplyNotifyIconsWrapGridEdgePadding(itemsControl,
                                                itemsControl.Items().Size());
        }
    }

    return true;
}

void ApplySystemTrayIconStyle(FrameworkElement systemTrayIconElement,
                              int width) {
    Wh_Log(L"Setting width %d for SystemTrayIcon", width);

    FrameworkElement child = systemTrayIconElement;
    if ((child = FindChildByName(child, L"ContainerGrid")) &&
        (child = FindChildByName(child, L"ContentGrid")) &&
        (child = FindChildByClassName(child, L"SystemTray.TextIconContent")) &&
        (child = FindChildByName(child, L"ContainerGrid"))) {
        auto childControl = child.try_as<Controls::Grid>();
        if (childControl) {
            int newPadding = 4;

            if (width > 32) {
                newPadding = (8 + width - 32) / 2;
            } else if (width < 24) {
                newPadding = (8 + width - 24) / 2;
                if (newPadding < 0) {
                    newPadding = 0;
                }
            }

            Wh_Log(L"Setting Padding=%d for ContainerGrid", newPadding);
            childControl.Padding(Thickness{
                .Left = static_cast<double>(newPadding),
                .Right = static_cast<double>(newPadding),
            });
        }
    }
}

bool ApplyControlCenterButtonStyle(FrameworkElement controlCenterButton,
                                   int width) {
    FrameworkElement stackPanel = nullptr;

    FrameworkElement child = controlCenterButton;
    if ((child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
        stackPanel = child;
    }

    if (!stackPanel) {
        return false;
    }

    EnumChildElements(stackPanel, [width](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        FrameworkElement systemTrayIconElement =
            FindChildByName(child, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            Wh_Log(L"Failed to get SystemTrayIcon of child");
            return false;
        }

        ApplySystemTrayIconStyle(systemTrayIconElement, width);
        return false;
    });

    return true;
}

bool ApplyIconStackStyle(PCWSTR containerName,
                         FrameworkElement container,
                         int width) {
    FrameworkElement stackPanel = nullptr;

    FrameworkElement child = container;
    if ((child = FindChildByName(child, L"Content")) &&
        (child = FindChildByName(child, L"IconStack")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.StackPanel"))) {
        stackPanel = child;
    }

    if (!stackPanel) {
        return false;
    }

    EnumChildElements(stackPanel, [containerName,
                                   width](FrameworkElement child) {
        auto childClassName = winrt::get_class_name(child);
        if (childClassName != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child",
                   childClassName.c_str());
            return false;
        }

        if (wcscmp(containerName, L"NotifyIconStack") == 0) {
            FrameworkElement systemTrayChevronIconViewElement =
                FindChildByClassName(child, L"SystemTray.ChevronIconView");
            if (!systemTrayChevronIconViewElement) {
                Wh_Log(L"Failed to get SystemTray.ChevronIconView of child");
                return false;
            }

            ApplyNotifyIconViewStyle(systemTrayChevronIconViewElement, width);
        } else {
            FrameworkElement systemTrayIconElement =
                FindChildByName(child, L"SystemTrayIcon");
            if (!systemTrayIconElement) {
                Wh_Log(L"Failed to get SystemTrayIcon of child");
                return false;
            }

            ApplyNotifyIconViewStyle(systemTrayIconElement, width);
        }

        return false;
    });

    return true;
}

// On newer builds, the XAML root content is the taskbar frame, and the tray
// frame is an item of its repeater.
FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

bool ApplyStyle(XamlRoot xamlRoot, int rows, int width) {
    FrameworkElement systemTrayFrameGrid = nullptr;

    FrameworkElement child = xamlRoot.Content().try_as<FrameworkElement>();
    if (child && (child = FindSystemTrayFrame(child)) &&
        (child = FindChildByName(child, L"SystemTrayFrameGrid"))) {
        systemTrayFrameGrid = child;
    }

    if (!systemTrayFrameGrid) {
        return false;
    }

    bool vertical = IsVerticalSystemTray(systemTrayFrameGrid);

    bool somethingSucceeded = false;

    FrameworkElement notificationAreaIcons =
        FindChildByName(systemTrayFrameGrid, L"NotificationAreaIcons");
    if (notificationAreaIcons) {
        auto itemsControl =
            notificationAreaIcons.try_as<Controls::ItemsControl>();
        if (vertical && itemsControl &&
            ApplyNotifyIconsCompactLayoutPanel(systemTrayFrameGrid,
                                               itemsControl, rows)) {
            // Creates the panel, which is styled below.
            itemsControl.UpdateLayout();
        }

        somethingSucceeded |=
            ApplyNotifyIconsStyle(notificationAreaIcons, rows, width, vertical);
    }

    // The heights of the other icons in a vertical tray are set by the taskbar
    // for each layout.
    if (vertical) {
        return somethingSucceeded;
    }

    FrameworkElement controlCenterButton =
        FindChildByName(systemTrayFrameGrid, L"ControlCenterButton");
    if (controlCenterButton) {
        somethingSucceeded |=
            ApplyControlCenterButtonStyle(controlCenterButton, width);
    }

    for (PCWSTR containerName : {
             L"NotifyIconStack",
             L"MainStack",
             L"NonActivatableStack",
         }) {
        FrameworkElement container =
            FindChildByName(systemTrayFrameGrid, containerName);
        if (container) {
            somethingSucceeded |=
                ApplyIconStackStyle(containerName, container, width);
        }
    }

    return somethingSucceeded;
}

using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original;
void* WINAPI IconView_IconView_Hook(void* pThis) {
    Wh_Log(L">");

    void* ret = IconView_IconView_Original(pThis);

    // A handler registered while unloading could outlive the mod.
    if (g_unloading) {
        return ret;
    }

    FrameworkElement iconView = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(iconView));
    if (!iconView) {
        return ret;
    }

    g_autoRevokerList->emplace_back();
    auto autoRevokerIt = g_autoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = iconView.Loaded(
        winrt::auto_revoke_t{},
        [autoRevokerIt](winrt::Windows::Foundation::IInspectable const& sender,
                        RoutedEventArgs const& e) {
            Wh_Log(L">");

            g_autoRevokerList->erase(autoRevokerIt);

            auto iconView = sender.try_as<FrameworkElement>();
            if (!iconView) {
                return;
            }

            auto className = winrt::get_class_name(iconView);
            Wh_Log(L"className: %s", className.c_str());

            auto systemTrayFrameGrid =
                FindParentByName(iconView, L"SystemTrayFrameGrid");
            bool vertical = systemTrayFrameGrid &&
                            IsVerticalSystemTray(systemTrayFrameGrid);

            if (className == L"SystemTray.NotifyIconView") {
                if (IsChildOfElementByClassName(
                        iconView, L"SystemTray.NotificationAreaOverflow")) {
                    ApplyNotifyIconViewOverflowStyle(
                        iconView, g_settings.overflowIconWidth);
                } else if (vertical) {
                    ApplyNotifyIconViewStyle(
                        iconView, g_settings.notificationIconWidth, true);
                    ApplyNotifyIconsWrapGridStyleOfIcon(
                        iconView, g_settings.notificationIconWidth);
                } else {
                    ApplyNotifyIconViewStyle(iconView,
                                             g_settings.notificationIconWidth);

                    int rows =
                        g_unloading ? 1 : g_settings.notificationIconRows;
                    if (rows > 1) {
                        ApplyNotifyIconsStackPanelGridStyleOfIcon(
                            iconView, rows, g_settings.notificationIconWidth);
                    }
                }
            } else if (vertical) {
                // Other icons of a vertical tray keep their size.
            } else if (className == L"SystemTray.IconView") {
                if (iconView.Name() == L"SystemTrayIcon") {
                    if (IsChildOfElementByName(iconView,
                                               L"ControlCenterButton")) {
                        ApplySystemTrayIconStyle(
                            iconView, g_settings.notificationIconWidth);
                    } else if (IsChildOfElementByName(iconView, L"MainStack") ||
                               IsChildOfElementByName(iconView,
                                                      L"NonActivatableStack")) {
                        ApplyNotifyIconViewStyle(
                            iconView, g_settings.notificationIconWidth);
                    }
                }
            } else if (className == L"SystemTray.ChevronIconView") {
                if (IsChildOfElementByName(iconView, L"NotifyIconStack")) {
                    ApplyNotifyIconViewStyle(iconView,
                                             g_settings.notificationIconWidth);
                }
            }
        });

    return ret;
}

// The layout in which a vertical tray has a single column of icons, each given
// a minimum height whenever the layout is applied.
constexpr int kSystemTrayLayoutModeVerticalCompact = 1;

using NotifyIconView_ApplyLayoutMode_t = void(WINAPI*)(void* pThis,
                                                       int layoutMode);
NotifyIconView_ApplyLayoutMode_t NotifyIconView_ApplyLayoutMode_Original;
void WINAPI NotifyIconView_ApplyLayoutMode_Hook(void* pThis, int layoutMode) {
    Wh_Log(L"> %d", layoutMode);

    NotifyIconView_ApplyLayoutMode_Original(pThis, layoutMode);

    if (g_unloading || layoutMode != kSystemTrayLayoutModeVerticalCompact) {
        return;
    }

    try {
        FrameworkElement notifyIconView = nullptr;
        ((IUnknown**)pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(notifyIconView));
        if (!notifyIconView ||
            IsChildOfElementByClassName(
                notifyIconView, L"SystemTray.NotificationAreaOverflow")) {
            return;
        }

        Wh_Log(L"Setting MinHeight=%d for NotifyIconView",
               g_settings.notificationIconWidth);
        notifyIconView.MinHeight(g_settings.notificationIconWidth);

        // The compact layout state sets its panel some time after the layout of
        // the icons is updated, replacing the panel set for a grid. The icons
        // apply their layout mode once they're moved to that panel, and the
        // grid panel is set again after that.
        if (g_settings.notificationIconRows <= 1) {
            return;
        }

        auto notificationAreaIcons =
            FindParentByName(notifyIconView, L"NotificationAreaIcons")
                .try_as<Controls::ItemsControl>();
        if (!notificationAreaIcons || notificationAreaIcons.ItemsPanelRoot()
                                          .try_as<Controls::WrapGrid>()) {
            return;
        }

        notificationAreaIcons.Dispatcher().TryRunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
            [notificationAreaIconsWeak =
                 winrt::make_weak(notificationAreaIcons)]() {
                auto notificationAreaIcons = notificationAreaIconsWeak.get();
                if (!notificationAreaIcons || g_unloading) {
                    return;
                }

                try {
                    int rows = g_settings.notificationIconRows;
                    auto systemTrayFrameGrid = FindParentByName(
                        notificationAreaIcons, L"SystemTrayFrameGrid");
                    if (!systemTrayFrameGrid ||
                        !ApplyNotifyIconsCompactLayoutPanel(
                            systemTrayFrameGrid, notificationAreaIcons, rows)) {
                        return;
                    }

                    // Creates the panel, which is styled below.
                    notificationAreaIcons.UpdateLayout();
                    ApplyNotifyIconsStyle(notificationAreaIcons, rows,
                                          g_settings.notificationIconWidth,
                                          /*vertical=*/true);
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"Error %08X", hr);
                }
            });
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

// Runs once the layout state is applied, and creates the panel of the icons,
// which is set before. Sets the columns of the tray grids after, and schedules
// the edge padding of the icons, which is applied after the columns are set.
using SystemTrayFrame_UpdateNotificationAreaIconsLayout_t =
    void(WINAPI*)(void* pThis);
SystemTrayFrame_UpdateNotificationAreaIconsLayout_t
    SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original;
void WINAPI
SystemTrayFrame_UpdateNotificationAreaIconsLayout_Hook(void* pThis) {
    Wh_Log(L">");

    Controls::ItemsControl notificationAreaIcons = nullptr;

    if (!g_unloading) {
        try {
            FrameworkElement systemTrayFrame = nullptr;
            ((IUnknown**)pThis)[1]->QueryInterface(
                winrt::guid_of<FrameworkElement>(),
                winrt::put_abi(systemTrayFrame));

            FrameworkElement systemTrayFrameGrid = nullptr;
            if (systemTrayFrame) {
                systemTrayFrameGrid =
                    FindChildByName(systemTrayFrame, L"SystemTrayFrameGrid");
            }

            if (systemTrayFrameGrid) {
                if (auto child = FindChildByName(systemTrayFrameGrid,
                                                 L"NotificationAreaIcons")) {
                    notificationAreaIcons =
                        child.try_as<Controls::ItemsControl>();
                }
            }

            if (notificationAreaIcons) {
                ApplyNotifyIconsCompactLayoutPanel(
                    systemTrayFrameGrid, notificationAreaIcons,
                    g_settings.notificationIconRows);
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original(pThis);

    if (g_unloading || !notificationAreaIcons) {
        return;
    }

    try {
        ApplyNotifyIconsWrapGridColumns(notificationAreaIcons,
                                        g_settings.notificationIconRows,
                                        g_settings.notificationIconWidth);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }
}

using SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t =
    void(WINAPI*)(void* itemsControl, unsigned int itemCount);
SystemTrayFrame_ApplyPositionAwareHorizontalPadding_t
    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original;
void WINAPI SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook(
    void* itemsControl,
    unsigned int itemCount) {
    Wh_Log(L"> %u", itemCount);

    if (!g_unloading) {
        try {
            Controls::ItemsControl itemsControlObject = nullptr;
            winrt::copy_from_abi(itemsControlObject, *(void**)itemsControl);
            if (itemsControlObject &&
                itemsControlObject.Name() == L"NotificationAreaIcons" &&
                ApplyNotifyIconsWrapGridEdgePadding(itemsControlObject,
                                                    itemCount)) {
                return;
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original(itemsControl,
                                                                 itemCount);
}

// The compact layout resets the padding of the icons, which are in a single
// column. A grid of icons is padded like in the detailed layout instead.
using SystemTrayFrame_ResetIconViewLocalPadding_t =
    void(WINAPI*)(void* itemsControl);
SystemTrayFrame_ResetIconViewLocalPadding_t
    SystemTrayFrame_ResetIconViewLocalPadding_Original;
void WINAPI SystemTrayFrame_ResetIconViewLocalPadding_Hook(void* itemsControl) {
    Wh_Log(L">");

    if (!g_unloading && g_settings.notificationIconRows > 1) {
        try {
            Controls::ItemsControl itemsControlObject = nullptr;
            winrt::copy_from_abi(itemsControlObject, *(void**)itemsControl);
            if (itemsControlObject &&
                itemsControlObject.Name() == L"NotificationAreaIcons" &&
                ApplyNotifyIconsWrapGridEdgePadding(
                    itemsControlObject, itemsControlObject.Items().Size())) {
                return;
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    SystemTrayFrame_ResetIconViewLocalPadding_Original(itemsControl);
}

void ApplyOverflowStyle(FrameworkElement overflowRootGrid) {
    Controls::WrapGrid wrapGrid = nullptr;

    FrameworkElement child = overflowRootGrid;
    if ((child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsControl")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildByClassName(child,
                                      L"Windows.UI.Xaml.Controls.WrapGrid"))) {
        wrapGrid = child.try_as<Controls::WrapGrid>();
    }

    if (!wrapGrid) {
        return;
    }

    int width = g_unloading ? 40 : g_settings.overflowIconWidth;
    int maxRows = g_unloading ? 5 : g_settings.overflowIconsPerRow;
    Wh_Log(
        L"Setting ItemWidth/ItemHeight=%d, MaximumRowsOrColumns=%d for "
        L"WrapGrid",
        width, maxRows);

    wrapGrid.ItemWidth(width);
    wrapGrid.ItemHeight(width);
    wrapGrid.MaximumRowsOrColumns(maxRows);

    EnumChildElements(wrapGrid, [width](FrameworkElement child) {
        auto className = winrt::get_class_name(child);
        if (className != L"Windows.UI.Xaml.Controls.ContentPresenter") {
            Wh_Log(L"Unsupported class name %s of child", className.c_str());
            return false;
        }

        auto notifyIconView =
            FindChildByClassName(child, L"SystemTray.NotifyIconView");
        if (notifyIconView) {
            ApplyNotifyIconViewOverflowStyle(notifyIconView, width);
        }

        return false;
    });
}

using OverflowXamlIslandManager_InitializeIfNeeded_t =
    void(WINAPI*)(void* pThis);
OverflowXamlIslandManager_InitializeIfNeeded_t
    OverflowXamlIslandManager_InitializeIfNeeded_Original;
void WINAPI OverflowXamlIslandManager_InitializeIfNeeded_Hook(void* pThis) {
    Wh_Log(L">");

    OverflowXamlIslandManager_InitializeIfNeeded_Original(pThis);

    if (g_overflowRootGrid.get()) {
        return;
    }

    FrameworkElement overflowRootGrid = nullptr;
    ((IUnknown**)pThis)[5]->QueryInterface(winrt::guid_of<Controls::Grid>(),
                                           winrt::put_abi(overflowRootGrid));
    if (!overflowRootGrid) {
        Wh_Log(L"No OverflowRootGrid");
        return;
    }

    if (!overflowRootGrid.IsLoaded()) {
        Wh_Log(L"OverflowRootGrid not loaded");
        return;
    }

    g_overflowRootGrid = overflowRootGrid;
    ApplyOverflowStyle(overflowRootGrid);
}

using StackViewModel_UpdateIconIndexes_t = void(WINAPI*)(void* pThis);
StackViewModel_UpdateIconIndexes_t StackViewModel_UpdateIconIndexes_Original;
void WINAPI StackViewModel_UpdateIconIndexes_Hook(void* pThis) {
    Wh_Log(L">");

    StackViewModel_UpdateIconIndexes_Original(pThis);

    int rows = g_unloading ? 1 : g_settings.notificationIconRows;
    if (rows > 1) {
        if (auto stackPanel = g_notificationAreaIconsStackPanel.get()) {
            ApplyNotifyIconsStackPanelGridStyle(
                stackPanel, rows, g_settings.notificationIconWidth);
        }
    }
}

void* CTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void LoadSettings() {
    g_settings.notificationIconWidth =
        std::max(Wh_GetIntSetting(L"notificationIconWidth"), 1);
    g_settings.notificationIconRows =
        std::max(Wh_GetIntSetting(L"notificationIconRows"), 1);

    PCWSTR gridArrangement = Wh_GetStringSetting(L"gridArrangement");
    g_settings.gridArrangement = GridArrangement::rowFirstLeftToRight;
    if (wcscmp(gridArrangement, L"columnFirstTopToBottom") == 0) {
        g_settings.gridArrangement = GridArrangement::columnFirstTopToBottom;
    } else if (wcscmp(gridArrangement, L"rowFirstBottomRowFirst") == 0) {
        g_settings.gridArrangement = GridArrangement::rowFirstBottomRowFirst;
    } else if (wcscmp(gridArrangement, L"columnFirstBottomToTop") == 0) {
        g_settings.gridArrangement = GridArrangement::columnFirstBottomToTop;
    } else if (wcscmp(gridArrangement, L"columnFirstBottomToTopRightToLeft") ==
               0) {
        g_settings.gridArrangement =
            GridArrangement::columnFirstBottomToTopRightToLeft;
    }
    Wh_FreeStringSetting(gridArrangement);

    g_settings.overflowIconWidth =
        std::max(Wh_GetIntSetting(L"overflowIconWidth"), 1);
    g_settings.overflowIconsPerRow =
        std::max(Wh_GetIntSetting(L"overflowIconsPerRow"), 1);
}

void ApplySettings() {
    struct ApplySettingsParam {
        HWND hTaskbarWnd;
        int rows;
        int width;
        winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
    };

    Wh_Log(L"Applying settings");

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        return;
    }

    ApplySettingsParam param{
        .hTaskbarWnd = hTaskbarWnd,
        .rows = g_unloading ? 1 : g_settings.notificationIconRows,
        .width = g_unloading ? 32 : g_settings.notificationIconWidth,
    };

    RunFromWindowThread(
        hTaskbarWnd,
        [](void* pParam) {
            ApplySettingsParam& param = *(ApplySettingsParam*)pParam;

            g_autoRevokerList->clear();

            auto xamlRoot = GetTaskbarXamlRoot(param.hTaskbarWnd);
            if (!xamlRoot) {
                Wh_Log(L"Getting XamlRoot failed");
                return;
            }

            if (g_unloading) {
                if (auto content = xamlRoot.Content()) {
                    param.dispatcher = content.Dispatcher();
                }
            }

            if (!ApplyStyle(xamlRoot, param.rows, param.width)) {
                Wh_Log(L"ApplyStyle failed");
            }

            if (auto overflowRootGrid = g_overflowRootGrid.get()) {
                ApplyOverflowStyle(overflowRootGrid);
            }
        },
        &param);

    // The callbacks queued by NotifyIconView_ApplyLayoutMode_Hook run mod code,
    // and none are queued while unloading. They run at Normal priority, so all
    // of them have run once a Low priority callback runs.
    if (param.dispatcher) {
        try {
            param.dispatcher
                .TryRunAsync(
                    winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                    [] {})
                .get();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::InitializeIfNeeded(void))"},
            &OverflowXamlIslandManager_InitializeIfNeeded_Original,
            OverflowXamlIslandManager_InitializeIfNeeded_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::StackViewModel::UpdateIconIndexes(void))"},
            &StackViewModel_UpdateIconIndexes_Original,
            StackViewModel_UpdateIconIndexes_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::NotifyIconView::ApplyLayoutMode(enum winrt::SystemTray::SystemTrayLayoutMode))"},
            &NotifyIconView_ApplyLayoutMode_Original,
            NotifyIconView_ApplyLayoutMode_Hook,
            true,  // Only used with the native vertical taskbar.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::UpdateNotificationAreaIconsLayout(void))"},
            &SystemTrayFrame_UpdateNotificationAreaIconsLayout_Original,
            SystemTrayFrame_UpdateNotificationAreaIconsLayout_Hook,
            true,  // Only used with the native vertical taskbar.
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ApplyPositionAwareHorizontalPadding(struct winrt::Windows::UI::Xaml::Controls::ItemsControl const &,unsigned int))"},
            &SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Original,
            SystemTrayFrame_ApplyPositionAwareHorizontalPadding_Hook,
            true,  // Only used with the native vertical taskbar.
        },
        {
            {LR"(private: static void __cdecl winrt::SystemTray::implementation::SystemTrayFrame::ResetIconViewLocalPadding(struct winrt::Windows::UI::Xaml::Controls::ItemsControl const &))"},
            &SystemTrayFrame_ResetIconViewLocalPadding_Original,
            SystemTrayFrame_ResetIconViewLocalPadding_Hook,
            true,  // Only used with the native vertical taskbar.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // hook Taskbar.View.dll at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

// ---------------------------------------------------------------- entry points

// Whether any tray hook was queued; BeforeUninit must run if so.
bool g_hooksQueued = false;

// The original mod returned FALSE from Wh_ModInit on failure, which this mod
// can't do (the rest of it should keep working). So nothing is queued unless
// every lookup succeeded.
bool Init() {
    LoadSettings();

    if (!HookTaskbarDllSymbols()) {
        return false;
    }

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return false;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    g_hooksQueued = true;
    return true;
}

void AfterInit() {
    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    ApplySettings();
}

void BeforeUninit() {
    g_unloading = true;
    ApplySettings();
}

}  // namespace tray
// ============================================================================
// Mod entry points
//
// The mod loads into explorer.exe (File Explorer, taskbar, window frames) and
// StartMenuExperienceHost.exe (Start menu) and SearchHost.exe (Search). Each
// process runs only its parts.
// ============================================================================

enum class Process { Explorer, StartMenu, Search, Shell };
Process g_process = Process::Explorer;
bool g_trayEnabled;

Process DetectProcess() {
    WCHAR path[MAX_PATH];
    DWORD n = GetModuleFileName(nullptr, path, ARRAYSIZE(path));
    PCWSTR name = (n && n < ARRAYSIZE(path)) ? wcsrchr(path, L'\\') : nullptr;
    if (name && _wcsicmp(name + 1, L"StartMenuExperienceHost.exe") == 0) {
        return Process::StartMenu;
    }
    if (name && _wcsicmp(name + 1, L"SearchHost.exe") == 0) {
        return Process::Search;
    }
    // Quick Settings, the notification centre/calendar and toasts.
    if (name && (_wcsicmp(name + 1, L"ShellExperienceHost.exe") == 0 || _wcsicmp(name + 1, L"ShellHost.exe") == 0)) {
        return Process::Shell;
    }
    return Process::Explorer;
}

BOOL Wh_ModInit() {
    g_process = DetectProcess();

    if (g_process == Process::Search) {
        bool noBorder = Wh_GetIntSetting(L"noSearchBorder");
        tbui::g_isSearchProcess = true;
        tbui::g_hideTopLine = noBorder;
        tbui::g_noFlyoutBorders = noBorder;
        exui::g_enabled = false;
        exui::g_noMenuBorder = false;
        xamlglue::Init();
        return TRUE;
    }

    if (g_process == Process::Shell) {
        bool noBorder = Wh_GetIntSetting(L"noTaskbarFlyoutBorders");
        tbui::g_isShellProcess = true;
        tbui::g_hideTopLine = false;
        tbui::g_noFlyoutBorders = noBorder;
        exui::g_enabled = false;
        exui::g_noMenuBorder = false;
        xamlglue::Init();
        return TRUE;
    }

    if (g_process == Process::StartMenu) {
        bool noBorder = Wh_GetIntSetting(L"noStartMenuBorder");
        tbui::g_isStartMenuProcess = true;
        tbui::g_hideTopLine = noBorder;
        tbui::g_noFlyoutBorders = noBorder;
        tbui::g_evenStartBackground = Wh_GetIntSetting(L"evenStartMenuBackground");
        exui::g_enabled = false;
        exui::g_noMenuBorder = false;
        xamlglue::Init();
        return TRUE;
    }

    xamlglue::g_explorerProcess = true;
    dimchrome::LoadSettings();
    exui::g_enabled = Wh_GetIntSetting(L"styleExplorerHeader");
    exui::g_noMenuBorder = Wh_GetIntSetting(L"noContextMenuBorder");
    tbui::g_hideTopLine = Wh_GetIntSetting(L"hideTaskbarTopLine");
    tbui::g_noFlyoutBorders = Wh_GetIntSetting(L"noTaskbarFlyoutBorders");
    g_trayEnabled = Wh_GetIntSetting(L"trayLayout");

    dimchrome::Init();
    xamlglue::Init();

    // A failure here (e.g. symbols not found after a Windows update) only
    // disables the tray layout: tray::Init queues no hooks unless it succeeds.
    if (g_trayEnabled && !tray::Init()) {
        Wh_Log(L"Tray layout unavailable");
        g_trayEnabled = false;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    tbui::AfterInit();
    if (g_process != Process::Explorer) {
        return;
    }
    exui::AfterInit();
    dimchrome::AfterInit();
    if (g_trayEnabled) {
        tray::AfterInit();
    }
}

void Wh_ModBeforeUninit() {
    if (g_process == Process::Explorer && tray::g_hooksQueued) {
        tray::BeforeUninit();
    }
}

void Wh_ModUninit() {
    tbui::Uninit();
    if (g_process != Process::Explorer) {
        return;
    }
    dimchrome::Uninit();
    exui::Uninit();
}

// Settings changes reload the mod: every part starts clean.
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}
