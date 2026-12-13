// ==WindhawkMod==
// @id              pink-context-menu
// @name            Pink Context Menu
// @name:ru-RU      Розовое контекстное меню
// @description     Paints classic Win32 context and dropdown menus in a color of your choice
// @description:ru-RU Красит классические контекстные меню и выпадающие меню в выбранный цвет
// @version         1.0.0
// @author          djuli000
// @github          https://github.com/djuli000
// @include         explorer.exe
// @compilerOptions -luxtheme -lgdi32 -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Pink Context Menu

Paints the classic Windows context menus - right click on the desktop, on a
file, on a taskbar icon - in a color of your choice. The items, their order,
submenus, keyboard navigation and shell extensions stay exactly as Windows
provides them: only the colors change, and only inside the process Windhawk
loaded the mod into. No system color is modified, no other program is affected,
and nothing has to be restored when the mod is disabled.

## Important: Windows 11

On Windows 11 the default right-click menu is **not** a classic Win32 menu but a
separate WinUI/XAML menu drawn by entirely different code, which this mod does
not touch. The classic menu is still there, under **Show more options** or
**Shift+F10**, and that is the one this mod recolors.

To get the classic menu back on a plain right click, run:

```
reg.exe add "HKCU\Software\Classes\CLSID\{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}\InprocServer32" /f /ve
taskkill /f /im explorer.exe & start explorer.exe
```

To undo it:

```
reg.exe delete "HKCU\Software\Classes\CLSID\{86ca1aa0-34aa-4e8b-a509-50c905bae2a2}" /f
taskkill /f /im explorer.exe & start explorer.exe
```

## How it works

A classic menu is drawn by `user32` through visual styles: every part of the
popup - the background, the gutter, an item, the hovered item, a separator -
goes through `DrawThemeBackground` / `DrawThemeBackgroundEx` on a theme of the
`Menu` class, and the item text goes through `DrawThemeText` /
`DrawThemeTextEx`. The mod hooks those calls in-process, confirms that what is
being drawn really is a menu - `GetThemeClass` says the theme is a `Menu` one,
and the drawing surface belongs to a `#32768` popup window - and paints the
parts itself.

`GetSysColor`, `GetSysColorBrush` and `FillRect` are hooked as well, so that
items a shell extension owner-draws follow the same palette. They answer
differently only while a menu is open on the calling thread.

## Other programs

The mod targets `explorer.exe` only. To recolor menus elsewhere, add the
programs under *Advanced -> Custom process inclusion list* (for example
`notepad.exe`), or add `// @include` lines to the mod source.

## What stays as Windows draws it

- The Windows 11 WinUI menu (see above) and the Start menu.
- The outer frame and the shadow of the popup, which DWM draws out of process.
- Menus the system opens without going through `TrackPopupMenu`, such as a
  window's own system menu, when they are not drawn in a `#32768` window.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Background: "#BD33A4"
  $name: Menu background
  $name:ru-RU: Фон меню
  #! $format: colorRgb
- ItemText: "#FFFFFF"
  $name: Item text
  $name:ru-RU: Цвет текста
  #! $format: colorRgb
- Hover: "#D55FBE"
  $name: Hovered item background
  $name:ru-RU: Фон пункта под курсором
  #! $format: colorRgb
- HoverText: "#FFFFFF"
  $name: Hovered item text
  $name:ru-RU: Текст пункта под курсором
  #! $format: colorRgb
- DisabledText: "#E7B4DC"
  $name: Disabled item text
  $name:ru-RU: Текст неактивного пункта
  #! $format: colorRgb
- Separator: "#D55FBE"
  $name: Separator line
  $name:ru-RU: Цвет разделителя
  #! $format: colorRgb
- Border: ""
  $name: Popup border
  $description: Leave empty to keep the system border.
  $name:ru-RU: Рамка меню
  $description:ru-RU: Оставьте пустым, чтобы не трогать системную рамку.
  #! $format: colorRgb
- HoverRadius: 4
  $name: Hover corner radius
  $description: Rounded highlight, as in Windows 11. 0 draws a plain rectangle.
  $name:ru-RU: Скругление подсветки
  $description:ru-RU: Скруглённая подсветка, как в Windows 11. 0 — обычный прямоугольник.
- HoverInset: 2
  $name: Hover inset
  $description: Pixels between the highlight and the edges of the item.
  $name:ru-RU: Отступ подсветки
  $description:ru-RU: Отступ подсветки от краёв пункта, в пикселях.
- RecolorGlyphs: true
  $name: Recolor check marks and arrows
  $description: Draw the check mark, the radio bullet and the submenu arrow in the text color.
  $name:ru-RU: Перекрашивать галочки и стрелки
  $description:ru-RU: Рисовать галочку, точку и стрелку подменю цветом текста.
- MenuBar: false
  $name: Also recolor the menu bar
  $description: The File / Edit / View strip of classic windows, not just the popups.
  $name:ru-RU: Красить и строку меню
  $description:ru-RU: Полосу «Файл / Правка / Вид» классических окон, а не только попапы.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

// Windows 11 menu parts. Windhawk 1.7.3 ships an older vsstyle.h whose MENU
// parts stop at MENU_SYSTEMRESTORE, so they are spelled out here.
constexpr int kPopupItemFocusable = 27;  // MENU_POPUPITEM_FOCUSABLE
constexpr ATOM kMenuClassAtom = 32768;   // the standard popup menu window class

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

struct Settings {
    COLORREF background = RGB(189, 51, 164);
    COLORREF itemText = RGB(255, 255, 255);
    COLORREF hover = RGB(213, 95, 190);
    COLORREF hoverText = RGB(255, 255, 255);
    COLORREF disabledText = RGB(231, 180, 220);
    COLORREF separator = RGB(213, 95, 190);
    COLORREF border = 0;
    bool hasBorder = false;
    int hoverRadius = 4;
    int hoverInset = 2;
    bool recolorGlyphs = true;
    bool menuBar = false;
};

// Written in Wh_ModInit and then only read: a settings change reloads the mod.
Settings g_settings;

// Brushes handed out by the GetSysColorBrush hook. Created once per mod load
// and deliberately never deleted: a thread that is painting a menu may still
// hold one when the mod unloads, and a deleted handle would make its FillRect
// draw nothing. Two GDI objects per load.
HBRUSH g_backgroundBrush = nullptr;
HBRUSH g_hoverBrush = nullptr;

// uxtheme!GetThemeClass, exported by ordinal only. It is what tells a Menu
// theme handle from any other class that happens to use the same part numbers.
using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
GetThemeClass_t g_getThemeClass = nullptr;

decltype(&DrawThemeBackground) g_drawThemeBackground;
decltype(&DrawThemeBackgroundEx) g_drawThemeBackgroundEx;
decltype(&DrawThemeText) g_drawThemeText;
decltype(&DrawThemeTextEx) g_drawThemeTextEx;
decltype(&TrackPopupMenu) g_trackPopupMenu;
decltype(&TrackPopupMenuEx) g_trackPopupMenuEx;
decltype(&GetSysColor) g_getSysColor;
decltype(&GetSysColorBrush) g_getSysColorBrush;
decltype(&FillRect) g_fillRect;

// A menu is modal on the thread that opened it: the popup window, its repaints
// and the owner-draw items all run there. Keeping the depth thread-local stops
// one thread's menu from recoloring another thread's drawing, and makes the hot
// path a plain TLS read.
thread_local int t_menuDepth = 0;

// Set while this thread paints on the mod's behalf, so our own GDI calls do not
// come back through the hooks.
thread_local bool t_painting = false;

struct MenuScope {
    MenuScope() { ++t_menuDepth; }
    ~MenuScope() { --t_menuDepth; }
};

struct PaintScope {
    PaintScope() { t_painting = true; }
    ~PaintScope() { t_painting = false; }
};

// DrawThemeBackground's clip rect is not the DC's clipping region, so drawing
// the whole part rect could paint outside what the caller asked for. Clipping
// to it keeps the geometry below based on the full part rect either way.
struct ClipScope {
    HDC dc = nullptr;
    int saved = 0;

    ClipScope(HDC target, const RECT* clip) {
        if (!clip) {
            return;
        }
        saved = SaveDC(target);
        if (saved) {
            dc = target;
            IntersectClipRect(target, clip->left, clip->top, clip->right,
                              clip->bottom);
        }
    }

    ~ClipScope() {
        if (dc) {
            RestoreDC(dc, saved);
        }
    }

    ClipScope(const ClipScope&) = delete;
    ClipScope& operator=(const ClipScope&) = delete;
};

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

// Returns false for an empty or malformed value, so a setting can mean
// "leave this alone".
bool ParseHexColor(PCWSTR text, COLORREF* out) {
    if (!text) {
        return false;
    }
    while (*text == L' ' || *text == L'\t') {
        ++text;
    }
    if (*text == L'#') {
        ++text;
    }
    wchar_t* end = nullptr;
    const unsigned long value = wcstoul(text, &end, 16);
    if (!end || end - text != 6) {
        return false;
    }
    while (*end == L' ' || *end == L'\t') {
        ++end;
    }
    if (*end) {
        return false;
    }
    *out = RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
    return true;
}

COLORREF ColorSetting(PCWSTR name, COLORREF fallback) {
    COLORREF color = fallback;
    ParseHexColor(WindhawkUtils::StringSetting::make(name).get(), &color);
    return color;
}

void LoadSettings() {
    Settings settings;
    settings.background = ColorSetting(L"Background", settings.background);
    settings.itemText = ColorSetting(L"ItemText", settings.itemText);
    settings.hover = ColorSetting(L"Hover", settings.hover);
    settings.hoverText = ColorSetting(L"HoverText", settings.hoverText);
    settings.disabledText = ColorSetting(L"DisabledText", settings.disabledText);
    settings.separator = ColorSetting(L"Separator", settings.separator);
    settings.hasBorder = ParseHexColor(
        WindhawkUtils::StringSetting::make(L"Border").get(), &settings.border);
    settings.hoverRadius = Wh_GetIntSetting(L"HoverRadius");
    settings.hoverInset = Wh_GetIntSetting(L"HoverInset");
    settings.recolorGlyphs = Wh_GetIntSetting(L"RecolorGlyphs") != 0;
    settings.menuBar = Wh_GetIntSetting(L"MenuBar") != 0;
    if (settings.hoverRadius < 0) {
        settings.hoverRadius = 0;
    }
    if (settings.hoverInset < 0) {
        settings.hoverInset = 0;
    }
    g_settings = settings;
}

// ---------------------------------------------------------------------------
// Drawing helpers
// ---------------------------------------------------------------------------

int ScaleForDc(HDC dc, int value) {
    const int dpi = GetDeviceCaps(dc, LOGPIXELSY);
    return dpi > 0 ? MulDiv(value, dpi, 96) : value;
}

// No brush needed, so nothing has to be tracked or freed. ETO_OPAQUE respects
// the DC's clipping region, like FillRect does.
void FillSolid(HDC dc, const RECT& rect, COLORREF color) {
    const COLORREF previous = SetBkColor(dc, color);
    ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &rect, nullptr, 0, nullptr);
    SetBkColor(dc, previous);
}

void FillRoundedSolid(HDC dc, const RECT& rect, COLORREF color, int radius) {
    if (radius <= 0) {
        FillSolid(dc, rect, color);
        return;
    }
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    if (brush && pen) {
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, radius * 2,
                  radius * 2);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
    } else {
        FillSolid(dc, rect, color);
    }
    if (brush) {
        DeleteObject(brush);
    }
    if (pen) {
        DeleteObject(pen);
    }
}

void DrawBorderLines(HDC dc, const RECT& rect, COLORREF color, int thickness) {
    if (thickness <= 0) {
        return;
    }
    const RECT edges[] = {
        {rect.left, rect.top, rect.right, rect.top + thickness},
        {rect.left, rect.bottom - thickness, rect.right, rect.bottom},
        {rect.left, rect.top, rect.left + thickness, rect.bottom},
        {rect.right - thickness, rect.top, rect.right, rect.bottom},
    };
    for (const RECT& edge : edges) {
        FillSolid(dc, edge, color);
    }
}

void DrawSubmenuArrow(HDC dc, const RECT& rect, COLORREF color) {
    const int height = rect.bottom - rect.top;
    const int size = height / 3 > 6 ? height / 3 : 6;
    const int centerX = (rect.left + rect.right) / 2;
    const int centerY = (rect.top + rect.bottom) / 2;
    const int half = size / 2;
    POINT points[3] = {
        {centerX - half / 2, centerY - half},
        {centerX - half / 2, centerY + half},
        {centerX + half / 2, centerY},
    };
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    if (brush && pen) {
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        Polygon(dc, points, 3);
        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
    }
    if (brush) {
        DeleteObject(brush);
    }
    if (pen) {
        DeleteObject(pen);
    }
}

void DrawCheckGlyph(HDC dc, const RECT& rect, int state, COLORREF color) {
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    const int shortest = width < height ? width : height;
    const int size = shortest / 2 > 8 ? shortest / 2 : 8;
    const int centerX = (rect.left + rect.right) / 2;
    const int centerY = (rect.top + rect.bottom) / 2;
    const bool bullet =
        state == MC_BULLETNORMAL || state == MC_BULLETDISABLED;

    if (bullet) {
        const int radius = size / 4 > 2 ? size / 4 : 2;
        HBRUSH brush = CreateSolidBrush(color);
        HPEN pen = CreatePen(PS_SOLID, 1, color);
        if (brush && pen) {
            HGDIOBJ oldBrush = SelectObject(dc, brush);
            HGDIOBJ oldPen = SelectObject(dc, pen);
            Ellipse(dc, centerX - radius, centerY - radius, centerX + radius,
                    centerY + radius);
            SelectObject(dc, oldBrush);
            SelectObject(dc, oldPen);
        }
        if (brush) {
            DeleteObject(brush);
        }
        if (pen) {
            DeleteObject(pen);
        }
        return;
    }

    const int thickness = size / 5 > 1 ? size / 5 : 1;
    POINT points[3] = {
        {centerX - size / 2, centerY},
        {centerX - size / 6, centerY + size / 3},
        {centerX + size / 2, centerY - size / 3},
    };
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    if (pen) {
        HGDIOBJ oldPen = SelectObject(dc, pen);
        Polyline(dc, points, 3);
        SelectObject(dc, oldPen);
        DeleteObject(pen);
    }
}

// ---------------------------------------------------------------------------
// "Is this a menu?"
// ---------------------------------------------------------------------------

bool IsMenuWindow(HWND hwnd) {
    return hwnd && GetClassLongPtrW(hwnd, GCW_ATOM) == kMenuClassAtom;
}

// True while this thread is inside a tracked popup, or while the DC belongs to
// a popup menu window. Used by the system-color hooks, which have no theme
// handle to go by.
bool InMenuDrawing(HDC dc) {
    if (t_menuDepth > 0) {
        return true;
    }
    return dc && IsMenuWindow(WindowFromDC(dc));
}

// The MENU_* part numbers only mean "menu" in the Menu theme class; the same
// numbers belong to other elements in Button, Toolbar and the rest. Without
// GetThemeClass the mod falls back to the window class alone, which is narrower
// but never wrong.
bool IsMenuSurface(HTHEME theme, HDC dc) {
    if (!dc) {
        return false;
    }
    bool menuClass = false;
    if (g_getThemeClass) {
        WCHAR name[32];
        menuClass = SUCCEEDED(g_getThemeClass(theme, name, ARRAYSIZE(name))) &&
                    _wcsicmp(name, L"Menu") == 0;
        if (!menuClass) {
            return false;
        }
    }
    if (HWND hwnd = WindowFromDC(dc)) {
        return IsMenuWindow(hwnd);
    }
    // A buffered paint or an owner-drawn item draws into a memory DC, which
    // belongs to no window. The menu loop is modal on this thread, so a
    // Menu-class draw here is this menu's.
    return menuClass && t_menuDepth > 0;
}

bool IsPopupItemPart(int part) {
    return part == MENU_POPUPITEM || part == kPopupItemFocusable;
}

bool IsHotState(int part, int state) {
    if (part == MENU_BARITEM) {
        return state == MBI_HOT || state == MBI_PUSHED;
    }
    return state == MPI_HOT || state == MPI_DISABLEDHOT;
}

bool IsDisabledState(int part, int state) {
    if (part == MENU_BARITEM) {
        return state == MBI_DISABLED || state == MBI_DISABLEDHOT ||
               state == MBI_DISABLEDPUSHED;
    }
    return state == MPI_DISABLED || state == MPI_DISABLEDHOT;
}

// ---------------------------------------------------------------------------
// Theme background hooks
// ---------------------------------------------------------------------------

// Returns true when the mod has drawn the part itself and the original call
// must be skipped.
bool PaintMenuPart(HTHEME theme,
                   HDC dc,
                   int part,
                   int state,
                   const RECT* rect,
                   const RECT* clip) {
    if (!rect || t_painting) {
        return false;
    }
    switch (part) {
        case MENU_POPUPBACKGROUND:
        case MENU_POPUPGUTTER:
        case MENU_POPUPSEPARATOR:
        case MENU_POPUPCHECK:
        case MENU_POPUPCHECKBACKGROUND:
        case MENU_POPUPSUBMENU:
        case MENU_POPUPBORDERS:
        case MENU_POPUPITEM:
        case kPopupItemFocusable:
            break;
        case MENU_BARBACKGROUND:
        case MENU_BARITEM:
            if (!g_settings.menuBar) {
                return false;
            }
            break;
        default:
            return false;
    }
    if (!IsMenuSurface(theme, dc)) {
        return false;
    }

    // Everything below draws inside the part rect, so an empty clip means there
    // is nothing to paint - but the part is still ours, and the original must
    // not run.
    RECT visible = *rect;
    if (clip && !IntersectRect(&visible, &visible, clip)) {
        return true;
    }

    PaintScope paintScope;
    ClipScope clipScope(dc, clip);
    switch (part) {
        case MENU_POPUPBACKGROUND:
        case MENU_BARBACKGROUND:
            FillSolid(dc, *rect, g_settings.background);
            return true;

        // The popup background already covers these, and leaving them alone
        // keeps one continuous color under the items.
        case MENU_POPUPGUTTER:
        case MENU_POPUPCHECKBACKGROUND:
            return true;

        case MENU_POPUPITEM:
        case kPopupItemFocusable:
        case MENU_BARITEM: {
            // The item is repainted in its normal state when the mouse leaves
            // it, so the background has to be laid down every time, or the old
            // highlight stays on screen.
            FillSolid(dc, *rect, g_settings.background);
            if (IsHotState(part, state)) {
                RECT highlight = *rect;
                InflateRect(&highlight, -ScaleForDc(dc, g_settings.hoverInset),
                            -ScaleForDc(dc, g_settings.hoverInset));
                if (!IsRectEmpty(&highlight)) {
                    FillRoundedSolid(dc, highlight, g_settings.hover,
                                     ScaleForDc(dc, g_settings.hoverRadius));
                }
            }
            return true;
        }

        case MENU_POPUPSEPARATOR: {
            const int thickness = ScaleForDc(dc, 1);
            const int middle = (rect->top + rect->bottom - thickness) / 2;
            const RECT line = {rect->left, middle, rect->right,
                               middle + thickness};
            FillSolid(dc, line, g_settings.separator);
            return true;
        }

        case MENU_POPUPCHECK:
            if (!g_settings.recolorGlyphs) {
                return false;
            }
            DrawCheckGlyph(dc, *rect, state,
                           state == MC_CHECKMARKDISABLED ||
                                   state == MC_BULLETDISABLED
                               ? g_settings.disabledText
                               : g_settings.itemText);
            return true;

        case MENU_POPUPSUBMENU:
            if (!g_settings.recolorGlyphs) {
                return false;
            }
            DrawSubmenuArrow(dc, *rect,
                             state == MSM_DISABLED ? g_settings.disabledText
                                                   : g_settings.itemText);
            return true;

        case MENU_POPUPBORDERS:
            if (!g_settings.hasBorder) {
                return false;
            }
            DrawBorderLines(dc, *rect, g_settings.border, ScaleForDc(dc, 1));
            return true;
    }
    return false;
}

HRESULT WINAPI DrawThemeBackgroundHook(HTHEME theme,
                                       HDC dc,
                                       int part,
                                       int state,
                                       const RECT* rect,
                                       const RECT* clip) {
    if (PaintMenuPart(theme, dc, part, state, rect, clip)) {
        return S_OK;
    }
    return g_drawThemeBackground(theme, dc, part, state, rect, clip);
}

HRESULT WINAPI DrawThemeBackgroundExHook(HTHEME theme,
                                         HDC dc,
                                         int part,
                                         int state,
                                         const RECT* rect,
                                         const DTBGOPTS* options) {
    // DTBG_OMITBORDER, DTBG_OMITCONTENT and mirrored drawing change what the
    // call is asking for, so those are left to the original.
    const bool plain =
        !options ||
        (options->dwSize == sizeof(*options) &&
         (options->dwFlags & ~static_cast<DWORD>(DTBG_CLIPRECT)) == 0);
    const RECT* clip =
        options && (options->dwFlags & DTBG_CLIPRECT) ? &options->rcClip
                                                      : nullptr;
    if (plain && PaintMenuPart(theme, dc, part, state, rect, clip)) {
        return S_OK;
    }
    return g_drawThemeBackgroundEx(theme, dc, part, state, rect, options);
}

// ---------------------------------------------------------------------------
// Theme text hooks
// ---------------------------------------------------------------------------

bool MenuTextColor(HTHEME theme,
                   HDC dc,
                   int part,
                   int state,
                   DWORD flags,
                   COLORREF* out) {
    if (t_painting || (flags & DT_CALCRECT)) {
        return false;
    }
    if (!IsPopupItemPart(part) &&
        !(part == MENU_BARITEM && g_settings.menuBar)) {
        return false;
    }
    if (!IsMenuSurface(theme, dc)) {
        return false;
    }
    if (IsDisabledState(part, state)) {
        *out = g_settings.disabledText;
    } else if (IsHotState(part, state)) {
        *out = g_settings.hoverText;
    } else {
        *out = g_settings.itemText;
    }
    return true;
}

HRESULT WINAPI DrawThemeTextHook(HTHEME theme,
                                 HDC dc,
                                 int part,
                                 int state,
                                 PCWSTR text,
                                 int length,
                                 DWORD flags,
                                 DWORD flags2,
                                 LPCRECT rect) {
    COLORREF color;
    if (rect && MenuTextColor(theme, dc, part, state, flags, &color)) {
        // Themed text takes its color from the theme, not from the DC, so the
        // only way to change it is the Ex form with DTT_TEXTCOLOR.
        RECT area = *rect;
        DTTOPTS options{};
        options.dwSize = sizeof(options);
        options.dwFlags = DTT_TEXTCOLOR;
        options.crText = color;
        PaintScope paintScope;
        return g_drawThemeTextEx(theme, dc, part, state, text, length, flags,
                                 &area, &options);
    }
    return g_drawThemeText(theme, dc, part, state, text, length, flags, flags2,
                           rect);
}

HRESULT WINAPI DrawThemeTextExHook(HTHEME theme,
                                   HDC dc,
                                   int part,
                                   int state,
                                   PCWSTR text,
                                   int length,
                                   DWORD flags,
                                   RECT* rect,
                                   const DTTOPTS* options) {
    COLORREF color;
    // A DTTOPTS of another size comes from a different SDK; copying it as this
    // one would read past its end. DTT_CALCRECT is a measurement, not a paint.
    const bool known = !options || (options->dwSize == sizeof(*options) &&
                                    !(options->dwFlags & DTT_CALCRECT));
    if (known && MenuTextColor(theme, dc, part, state, flags, &color)) {
        DTTOPTS adjusted{};
        if (options) {
            adjusted = *options;
        } else {
            adjusted.dwSize = sizeof(adjusted);
        }
        adjusted.dwFlags |= DTT_TEXTCOLOR;
        adjusted.crText = color;
        PaintScope paintScope;
        return g_drawThemeTextEx(theme, dc, part, state, text, length, flags,
                                 rect, &adjusted);
    }
    return g_drawThemeTextEx(theme, dc, part, state, text, length, flags, rect,
                             options);
}

// ---------------------------------------------------------------------------
// System color hooks, for items that programs and shell extensions draw
// themselves. They only answer differently while a menu is up on this thread.
// ---------------------------------------------------------------------------

BOOL WINAPI TrackPopupMenuHook(HMENU menu,
                               UINT flags,
                               int x,
                               int y,
                               int reserved,
                               HWND hwnd,
                               const RECT* rect) {
    MenuScope menuScope;
    return g_trackPopupMenu(menu, flags, x, y, reserved, hwnd, rect);
}

BOOL WINAPI TrackPopupMenuExHook(HMENU menu,
                                 UINT flags,
                                 int x,
                                 int y,
                                 HWND hwnd,
                                 TPMPARAMS* params) {
    MenuScope menuScope;
    return g_trackPopupMenuEx(menu, flags, x, y, hwnd, params);
}

DWORD WINAPI GetSysColorHook(int index) {
    if (t_menuDepth > 0) {
        switch (index) {
            case COLOR_MENU:
            case COLOR_MENUBAR:
                return g_settings.background;
            case COLOR_MENUTEXT:
                return g_settings.itemText;
            case COLOR_HIGHLIGHT:
            case COLOR_MENUHILIGHT:
                return g_settings.hover;
            case COLOR_HIGHLIGHTTEXT:
                return g_settings.hoverText;
            case COLOR_GRAYTEXT:
                return g_settings.disabledText;
        }
    }
    return g_getSysColor(index);
}

HBRUSH WINAPI GetSysColorBrushHook(int index) {
    if (t_menuDepth > 0) {
        switch (index) {
            case COLOR_MENU:
            case COLOR_MENUBAR:
                if (g_backgroundBrush) {
                    return g_backgroundBrush;
                }
                break;
            case COLOR_HIGHLIGHT:
            case COLOR_MENUHILIGHT:
                if (g_hoverBrush) {
                    return g_hoverBrush;
                }
                break;
        }
    }
    return g_getSysColorBrush(index);
}

// A system color pseudo-handle, (HBRUSH)(COLOR_X + 1), is resolved inside
// user32 from shared memory, so it never reaches the GetSysColorBrush hook.
int WINAPI FillRectHook(HDC dc, const RECT* rect, HBRUSH brush) {
    if (!t_painting && rect) {
        const ULONG_PTR value = reinterpret_cast<ULONG_PTR>(brush);
        if (value && value <= COLOR_MENUBAR + 1) {
            COLORREF color = 0;
            bool recolor = false;
            switch (static_cast<int>(value) - 1) {
                case COLOR_MENU:
                case COLOR_MENUBAR:
                    color = g_settings.background;
                    recolor = true;
                    break;
                case COLOR_HIGHLIGHT:
                case COLOR_MENUHILIGHT:
                    color = g_settings.hover;
                    recolor = true;
                    break;
            }
            if (recolor && InMenuDrawing(dc)) {
                PaintScope paintScope;
                FillSolid(dc, *rect, color);
                return 1;
            }
        }
    }
    return g_fillRect(dc, rect, brush);
}

// ---------------------------------------------------------------------------
// Mod lifetime
// ---------------------------------------------------------------------------

void ResolveGetThemeClass() {
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) {
        return;
    }
    auto resolved = reinterpret_cast<GetThemeClass_t>(
        GetProcAddress(uxtheme, MAKEINTRESOURCEA(74)));
    if (!resolved) {
        return;
    }
    // Ordinal 74 is GetThemeClass on every current build, but an ordinal is not
    // a contract: ask a known Menu theme for its class name and only keep the
    // pointer if the answer is the expected one.
    HTHEME probe = OpenThemeData(nullptr, L"Menu");
    if (!probe) {
        return;
    }
    WCHAR name[32];
    const bool ok = SUCCEEDED(resolved(probe, name, ARRAYSIZE(name))) &&
                    _wcsicmp(name, L"Menu") == 0;
    CloseThemeData(probe);
    if (ok) {
        g_getThemeClass = resolved;
    } else {
        Wh_Log(L"uxtheme ordinal 74 is not GetThemeClass; using the window "
               L"class check only");
    }
}

BOOL Wh_ModInit() {
    LoadSettings();
    ResolveGetThemeClass();

    g_backgroundBrush = CreateSolidBrush(g_settings.background);
    g_hoverBrush = CreateSolidBrush(g_settings.hover);

    if (!WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                       DrawThemeBackgroundHook,
                                       &g_drawThemeBackground) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx,
                                        DrawThemeBackgroundExHook,
                                        &g_drawThemeBackgroundEx) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeText, DrawThemeTextHook,
                                        &g_drawThemeText) ||
        !WindhawkUtils::SetFunctionHook(DrawThemeTextEx, DrawThemeTextExHook,
                                        &g_drawThemeTextEx)) {
        Wh_Log(L"Failed to hook the theme drawing functions");
        return FALSE;
    }

    // The rest only widens coverage to owner-drawn items; the mod is still
    // useful without them.
    if (!WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenuHook,
                                       &g_trackPopupMenu) ||
        !WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuExHook,
                                        &g_trackPopupMenuEx) ||
        !WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColorHook,
                                        &g_getSysColor) ||
        !WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrushHook,
                                        &g_getSysColorBrush) ||
        !WindhawkUtils::SetFunctionHook(FillRect, FillRectHook, &g_fillRect)) {
        Wh_Log(L"Owner-draw coverage is unavailable; themed menus still work");
    }

    return TRUE;
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    // Reloading keeps every hook reading one consistent set of colors, with no
    // locking on the drawing path.
    *bReload = TRUE;
    return TRUE;
}
