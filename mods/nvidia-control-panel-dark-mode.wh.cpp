// ==WindhawkMod==
// @id              nvidia-control-panel-dark-mode
// @name            Dark Mode for NVIDIA Control Panel
// @description     Gives the classic NVIDIA Control Panel a dark interface, including its settings pages, menu bar, and tooltips.
// @version         1.7
// @author          Nottstalgic
// @github          https://github.com/Nottstalgic
// @license         MIT
// @include         nvcplui.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -ldwmapi -lcomctl32 -luxtheme
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dark Mode for NVIDIA Control Panel

Applies a dark palette to the classic NVIDIA Control Panel. The home page,
navigation tree, menu bar, settings lists, sliders, scroll bars, and tooltips
use dark backgrounds. The mod preserves the reference image on the desktop
color settings page and the 3D preview.

![Manage Display Mode in the dark NVIDIA Control Panel](https://raw.githubusercontent.com/Nottstalgic/windhawk-mods/ff01ef4a8c129f1724d06584eb0d1c0f721d5c92/settings.png)

Enable or disable the mod to switch the theme while the panel is open.

Tested with the English interface of NVIDIA Control Panel 8.1.969.0 on
Windows 11 x64. Other versions and languages may render some controls
differently. This is a community project. Ongoing support is not guaranteed.
*/
// ==/WindhawkModReadme==

/*
Menu-bar drawing references:
https://github.com/ramensoftware/windhawk-mods/blob/main/mods/dark-menus.wh.cpp
(Mgg Sk) https://github.com/adzm/win32-darkmode/tree/darkmenubar

MIT License

Copyright (c) 2019 Richard Yu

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

#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cwchar>

static decltype(&EndPaint) originalEndPaint;
static constexpr wchar_t homePage[] =
    L"{73BCA54E-6AEB-4597-8F27-E1284FF12722}:{B53EBC0C-2251-4AE2-9818-"
    L"FD6AAF843EC2}";

enum class Surface { Other, Home, Navigation, TextControl, Background };

static Surface classify(HWND window) {
    wchar_t name[100]{};
    GetClassNameW(window, name, ARRAYSIZE(name));
    if (wcsncmp(name, L"AfxFrameOrView", 14) == 0 &&
        GetDlgCtrlID(window) == 0xe900) {
        wchar_t page[110]{};
        GetWindowTextW(window, page, ARRAYSIZE(page));
        if (_wcsicmp(page, homePage) == 0)
            return Surface::Home;
        return GetWindow(window, GW_CHILD) ? Surface::Background
                                           : Surface::Other;
    }
    for (HWND parent = window; parent; parent = GetParent(parent)) {
        if (GetDlgCtrlID(parent) == 0xe901)
            return Surface::Navigation;
    }
    if (!wcscmp(name, L"ToolbarWindow32") || !wcscmp(name, L"Button") ||
        !wcscmp(name, L"ComboBox") || !wcscmp(name, L"Edit") ||
        !wcscmp(name, L"msctls_trackbar32"))
        return Surface::TextControl;
    if (!wcscmp(name, L"#32770")) {
        // Paint only the backing area of real settings dialogs. When a dialog
        // contains a reference image or viewport, leave its custom canvas
        // alone.
        for (HWND child = GetWindow(window, GW_CHILD); child;
             child = GetWindow(child, GW_HWNDNEXT)) {
            wchar_t caption[160]{};
            GetWindowTextW(child, caption, ARRAYSIZE(caption));
            if (wcsstr(caption, L"eference image") ||
                wcsstr(caption, L"preview"))
                return Surface::Other;
        }
        return Surface::Background;
    }
    if (!wcscmp(name, L"SysListView32") || !wcscmp(name, L"SysHeader32") ||
        !wcscmp(name, L"SysTreeView32") || !wcscmp(name, L"SysTabControl32") ||
        !wcscmp(name, L"SysLink"))
        return Surface::TextControl;
    if (!wcscmp(name, L"Static")) {
        const int style = GetWindowLongW(window, GWL_STYLE) & SS_TYPEMASK;
        if (style == SS_LEFT || style == SS_CENTER || style == SS_RIGHT ||
            style == SS_LEFTNOWORDWRAP || style == SS_SIMPLE) {
            return Surface::TextControl;
        }
    }
    return Surface::Other;
}

// Limit conversion to neutral pixels and navigation links. Do not process
// unclassified canvases, bitmaps, the reference-image page, or the 3D viewport.
static void paintSurface(HWND window, const PAINTSTRUCT& ps, Surface surface) {
    const RECT r = ps.rcPaint;
    const int width = r.right - r.left, height = r.bottom - r.top;
    if (width <= 0 || height <= 0 || uint64_t(width) * height > 20000000)
        return;
    HDC memory = CreateCompatibleDC(ps.hdc);
    if (!memory)
        return;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    uint32_t* pixels = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(memory, &info, DIB_RGB_COLORS,
                         reinterpret_cast<void**>(&pixels), nullptr, 0);
    if (bitmap) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        if (BitBlt(memory, 0, 0, width, height, ps.hdc, r.left, r.top,
                   SRCCOPY)) {
            GdiFlush();
            RECT client{};
            GetClientRect(window, &client);
            // The branded green banner starts below a thin white top margin.
            // Detect its actual bounds rather than assuming a particular DPI.
            for (int y = 0; y < height; ++y) {
                uint32_t* row = pixels + size_t(y) * width;
                int bannerEnd = -1;
                if (surface == Surface::Home && r.left < client.right / 2) {
                    for (int x = 0; x < width && x + r.left < client.right / 2;
                         ++x) {
                        uint32_t p = row[x];
                        if (((p >> 8) & 255) > 125 && (p & 255) < 25 &&
                            ((p >> 16) & 255) > 65)
                            bannerEnd = x;
                    }
                }
                for (int x = bannerEnd + 1; x < width; ++x) {
                    const uint32_t p = row[x];
                    const int red = (p >> 16) & 255, green = (p >> 8) & 255,
                              blue = p & 255;
                    int hi = std::max({red, green, blue}),
                        lo = std::min({red, green, blue});
                    if (hi - lo <= 14) {
                        const int level = 225 - (red * 193 / 255);
                        row[x] = (level << 16) | (level << 8) | (level + 2);
                    } else if (surface == Surface::Navigation &&
                               blue > red + 50 && green > red + 25 &&
                               red < 90) {
                        row[x] = 0x9bcaff;
                    }
                }
            }
            const int saved = SaveDC(ps.hdc);
            if (saved) {
                for (HWND child = GetWindow(window, GW_CHILD); child;
                     child = GetWindow(child, GW_HWNDNEXT)) {
                    if (!IsWindowVisible(child))
                        continue;
                    RECT box{};
                    GetWindowRect(child, &box);
                    MapWindowPoints(nullptr, window,
                                    reinterpret_cast<POINT*>(&box), 2);
                    ExcludeClipRect(ps.hdc, box.left, box.top, box.right,
                                    box.bottom);
                }
                BitBlt(ps.hdc, r.left, r.top, width, height, memory, 0, 0,
                       SRCCOPY);
                RestoreDC(ps.hdc, saved);
            }
        }
        SelectObject(memory, old);
        DeleteObject(bitmap);
    }
    DeleteDC(memory);
}

static LRESULT CALLBACK
themeProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (msg != WM_PAINT && msg != WM_PRINTCLIENT && msg != WM_PRINT)
        return DefSubclassProc(hwnd, msg, wp, lp);
    const Surface surface = classify(hwnd);
    if (surface == Surface::Other)
        return DefSubclassProc(hwnd, msg, wp, lp);
    RECT area{};
    if (msg == WM_PAINT) {
        if (!GetUpdateRect(hwnd, &area, FALSE))
            return DefSubclassProc(hwnd, msg, wp, lp);
    } else
        GetClientRect(hwnd, &area);
    static thread_local HWND painting = nullptr;
    if (painting == hwnd)
        return DefSubclassProc(hwnd, msg, wp, lp);
    HWND previous = painting;
    painting = hwnd;
    LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    painting = previous;
    HDC dc = msg == WM_PAINT
                 ? GetDCEx(hwnd, nullptr,
                           DCX_CACHE | DCX_CLIPCHILDREN | DCX_CLIPSIBLINGS)
                 : reinterpret_cast<HDC>(wp);
    if (dc) {
        PAINTSTRUCT ps{};
        ps.hdc = dc;
        ps.rcPaint = area;
        paintSurface(hwnd, ps, surface);
        if (msg == WM_PAINT)
            ReleaseDC(hwnd, dc);
    }
    return result;
}
constexpr COLORREF bg = RGB(32, 32, 34), fg = RGB(230, 230, 232),
                   field = RGB(45, 45, 48);
static HBRUSH background, fieldBrush;
static std::atomic_bool paletteReady{false};
static bool light(COLORREF v) {
    int a = GetRValue(v), b = GetGValue(v), c = GetBValue(v);
    return v <= 0xffffff && std::min({a, b, c}) >= 205 &&
           std::max({a, b, c}) - std::min({a, b, c}) < 20;
}
static COLORREF ink(COLORREF v) {
    if (v <= 0xffffff &&
        std::max({GetRValue(v), GetGValue(v), GetBValue(v)}) < 110)
        return fg;
    if (v <= 0xffffff && GetRValue(v) < 55 && GetBValue(v) > 100 &&
        GetGValue(v) < 150)
        return RGB(153, 202, 255);
    return v;
}
static decltype(&GetSysColor) sysColor;
static decltype(&GetSysColorBrush) sysBrush;
static decltype(&SetTextColor) textColor;
static decltype(&SetBkColor) bkColor;
static decltype(&FillRect) fillRect;
static decltype(&CreateSolidBrush) makeBrush;
static bool isBack(int i) {
    return i == COLOR_WINDOW || i == COLOR_BTNFACE || i == COLOR_MENU ||
           i == COLOR_MENUBAR;
}
static bool isText(int i) {
    return i == COLOR_WINDOWTEXT || i == COLOR_BTNTEXT || i == COLOR_MENUTEXT;
}
static DWORD WINAPI color(int i) {
    if (!paletteReady) return sysColor(i);
    return isBack(i) ? bg : isText(i) ? fg : sysColor(i);
}
static HBRUSH WINAPI brush(int i) {
    if (!paletteReady) return sysBrush(i);
    return isBack(i) ? background : sysBrush(i);
}
static COLORREF WINAPI text(HDC dc, COLORREF v) {
    if (!paletteReady) return textColor(dc,v);
    return textColor(dc, ink(v));
}
static COLORREF WINAPI back(HDC dc, COLORREF v) {
    if (!paletteReady) return bkColor(dc,v);
    return bkColor(dc, light(v) ? bg : v);
}
static HBRUSH WINAPI solid(COLORREF v) {
    if (!paletteReady) return makeBrush(v);
    return makeBrush(light(v) ? bg : v);
}
static int WINAPI fill(HDC dc, const RECT* r, HBRUSH b) {
    if (!paletteReady) return fillRect(dc,r,b);
    LOGBRUSH lb{};
    if (reinterpret_cast<ULONG_PTR>(b) <= COLOR_MENUBAR + 1) {
        if (isBack(static_cast<int>(reinterpret_cast<ULONG_PTR>(b)) - 1))
            b = background;
    } else if (GetObjectW(b, sizeof(lb), &lb) == sizeof(lb) &&
               lb.lbStyle == BS_SOLID && light(lb.lbColor))
        b = background;
    return fillRect(dc, r, b);
}
static bool hasVisibleChild(HWND h) {
    for (HWND ch = GetWindow(h, GW_CHILD); ch; ch = GetWindow(ch, GW_HWNDNEXT))
        if (IsWindowVisible(ch))
            return true;
    return false;
}
static bool paintStrips(HWND h, HDC dc, const wchar_t* cls) {
    const bool tab = !wcscmp(cls, WC_TABCONTROLW);
    if (!tab && wcscmp(cls, WC_HEADERW))
        return false;
    if (!dc)
        return true;
    int save = SaveDC(dc);
    if (!save)
        return false;
    RECT r{};
    GetClientRect(h, &r);
    int count = tab ? TabCtrl_GetItemCount(h) : Header_GetItemCount(h);
    RECT band = r;
    if (tab) {
        RECT first{};
        if (TabCtrl_GetItemRect(h, 0, &first))
            band.bottom = first.bottom + 1;
        FrameRect(dc, &r, fieldBrush);
        RECT sheet = r;
        sheet.top = band.bottom;
        FrameRect(dc, &sheet, fieldBrush);
    }
    fillRect(dc, &band, background);
    HFONT font = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
    if (font)
        SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    for (int i = 0; i < count; ++i) {
        wchar_t title[512]{};
        RECT box{};
        if (tab) {
            TCITEMW item{};
            item.mask = TCIF_TEXT;
            item.pszText = title;
            item.cchTextMax = ARRAYSIZE(title);
            if (!TabCtrl_GetItem(h, i, &item) ||
                !TabCtrl_GetItemRect(h, i, &box))
                continue;
        } else {
            HDITEMW item{};
            item.mask = HDI_TEXT;
            item.pszText = title;
            item.cchTextMax = ARRAYSIZE(title);
            if (!Header_GetItem(h, i, &item) || !Header_GetItemRect(h, i, &box))
                continue;
        }
        bool active = tab && TabCtrl_GetCurSel(h) == i;
        fillRect(dc, &box, (!tab || active) ? fieldBrush : background);
        if (active) {
            RECT line = box;
            line.top = line.bottom - 2;
            HBRUSH accent = (HBRUSH)GetStockObject(DC_BRUSH);
            SetDCBrushColor(dc, RGB(121, 173, 213));
            fillRect(dc, &line, accent);
        }
        textColor(dc, fg);
        if (!tab)
            box.left += 6;
        DrawTextW(dc, title, -1, &box,
                  (tab ? DT_CENTER : DT_LEFT) | DT_VCENTER | DT_SINGLELINE |
                      DT_END_ELLIPSIS | DT_NOPREFIX);
    }
    RestoreDC(dc, save);
    return true;
}

static bool nativePaint(HWND h, HDC dc, const wchar_t* cls) {
    if (paintStrips(h, dc, cls))
        return true;
    RECT r{};
    GetClientRect(h, &r);
    DWORD style = GetWindowLongW(h, GWL_STYLE);
    bool label = !wcscmp(cls, L"Static");
    bool button = !wcscmp(cls, L"Button");
    bool dialog = !wcscmp(cls, L"#32770") && (style & WS_CHILD);
    int type = style & (label ? SS_TYPEMASK : BS_TYPEMASK);
    wchar_t caption[2048]{};
    GetWindowTextW(h, caption, ARRAYSIZE(caption));
    bool plain =
        label && (type == SS_LEFT || type == SS_RIGHT || type == SS_CENTER ||
                  type == SS_LEFTNOWORDWRAP || type == SS_SIMPLE ||
                  (type == SS_OWNERDRAW && *caption));
    bool group = button && type == BS_GROUPBOX;
    bool combo = !wcscmp(cls, L"ComboBox") && (style & 3) == CBS_DROPDOWNLIST;
    bool slider = !wcscmp(cls, TRACKBAR_CLASSW) && !(style & TBS_VERT);
    if (label && (GetDlgCtrlID(h) == 0xf01 || GetDlgCtrlID(h) == 0xf02) &&
        *caption) {
        if (!dc)
            return true;
        int saved = SaveDC(dc);
        if (!saved)
            return false;
        HFONT font = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
        if (font)
            SelectObject(dc, font);
        bkColor(dc, bg);
        ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &r, nullptr, 0, nullptr);
        SetBkMode(dc, TRANSPARENT);
        textColor(dc, RGB(239, 239, 241));
        DrawTextW(dc, caption, -1, &r,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        RestoreDC(dc, saved);
        return true;
    }
    if (combo || slider) {
        if (!dc)
            return true;
        int save = SaveDC(dc);
        if (!save)
            return false;
        fillRect(dc, &r, combo ? fieldBrush : background);
        if (combo) {
            int idx = (int)SendMessageW(h, CB_GETCURSEL, 0, 0);
            int len = (int)SendMessageW(h, CB_GETLBTEXTLEN, idx, 0);
            if (idx != CB_ERR && len >= 0 && len < (int)ARRAYSIZE(caption))
                SendMessageW(h, CB_GETLBTEXT, idx, (LPARAM)caption);
            HFONT f = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
            if (f)
                SelectObject(dc, f);
            SetBkMode(dc, TRANSPARENT);
            textColor(dc, fg);
            RECT tr = r;
            tr.left += 6;
            tr.right -= 22;
            DrawTextW(
                dc, caption, -1, &tr,
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
            int x = r.right - 12, y = r.bottom / 2;
            SelectObject(dc, GetStockObject(DC_PEN));
            SetDCPenColor(dc, fg);
            MoveToEx(dc, x - 4, y - 2, nullptr);
            LineTo(dc, x, y + 2);
            LineTo(dc, x + 4, y - 2);
        } else {
            RECT channel{}, thumb{};
            SendMessageW(h, TBM_GETCHANNELRECT, 0, (LPARAM)&channel);
            SendMessageW(h, TBM_GETTHUMBRECT, 0, (LPARAM)&thumb);
            int mid = (thumb.top + thumb.bottom) / 2;
            RECT rail = {channel.left, mid - 1, channel.right, mid + 2};
            HBRUSH brush = (HBRUSH)GetStockObject(DC_BRUSH);
            SetDCBrushColor(dc, RGB(94, 94, 99));
            fillRect(dc, &rail, brush);
            SetDCBrushColor(dc, IsWindowEnabled(h) ? RGB(121, 173, 213)
                                                   : RGB(114, 114, 120));
            fillRect(dc, &thumb, brush);
        }
        if (GetFocus() == h) {
            RECT focus = r;
            InflateRect(&focus, -2, -2);
            DrawFocusRect(dc, &focus);
        }
        RestoreDC(dc, save);
        return true;
    }
    if (!plain && !group && !dialog)
        return false;
    // Leave custom graphics and interactive hit testing to the application.
    if (!dc)
        return true;
    const int saved = SaveDC(dc);
    if (!saved)
        return false;
    if (dialog) {
        for (HWND ch = GetWindow(h, GW_CHILD); ch;
             ch = GetWindow(ch, GW_HWNDNEXT)) {
            if (!IsWindowVisible(ch))
                continue;
            RECT box{};
            GetWindowRect(ch, &box);
            MapWindowPoints(nullptr, h, (POINT*)&box, 2);
            ExcludeClipRect(dc, box.left, box.top, box.right, box.bottom);
        }
    }
    if (!group)
        fillRect(dc, &r, background);
    HFONT font = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
    if (font)
        SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    textColor(dc, IsWindowEnabled(h) ? fg : RGB(160, 160, 164));
    if (group) {
        RECT border = r;
        TEXTMETRICW tm{};
        GetTextMetricsW(dc, &tm);
        border.top += tm.tmHeight / 2;
        FrameRect(dc, &border, fieldBrush);
        RECT title = r;
        title.left += 8;
        SetBkMode(dc, OPAQUE);
        bkColor(dc, bg);
        DrawTextW(dc, caption, -1, &title, DT_SINGLELINE | DT_HIDEPREFIX);
    } else if (plain && *caption) {
        UINT fmt = type == SS_RIGHT    ? DT_RIGHT
                   : type == SS_CENTER ? DT_CENTER
                                       : DT_LEFT;
        if (style & SS_CENTERIMAGE)
            fmt |= DT_VCENTER | DT_SINGLELINE;
        else if (type == SS_LEFTNOWORDWRAP || type == SS_SIMPLE)
            fmt |= DT_SINGLELINE;
        else
            fmt |= DT_WORDBREAK;
        fmt |= (style & SS_NOPREFIX) ? DT_NOPREFIX : DT_HIDEPREFIX;
        DrawTextW(dc, caption, -1, &r, fmt);
    }
    RestoreDC(dc, saved);
    return true;
}

static bool isHome(HWND h) {
    if (GetDlgCtrlID(h) != 0xe900 || hasVisibleChild(h))
        return false;
    wchar_t page[110]{};
    GetWindowTextW(h, page, ARRAYSIZE(page));
    return !_wcsicmp(page, homePage);
}
static BOOL CALLBACK findTree(HWND h, LPARAM arg) {
    wchar_t cls[64]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, WC_TREEVIEWW)) {
        *reinterpret_cast<HWND*>(arg) = h;
        return FALSE;
    }
    return TRUE;
}
static HFONT titleFont;
static int fontDpi;

static void paintPageTitle(HWND h, HDC dc) {
    HWND tree = nullptr;
    EnumChildWindows(GetAncestor(h, GA_ROOT), findTree, (LPARAM)&tree);
    if (!tree)
        return;
    wchar_t title[256]{};
    TVITEMW item{};
    item.mask = TVIF_TEXT;
    item.hItem = TreeView_GetSelection(tree);
    item.pszText = title;
    item.cchTextMax = ARRAYSIZE(title);
    if (!item.hItem || !TreeView_GetItem(tree, &item) || !*title)
        return;
    int dpi = GetDeviceCaps(dc, LOGPIXELSY);
    auto px = [dpi](int logical) { return MulDiv(logical, dpi, 96); };
    RECT bounds{};
    GetClientRect(h, &bounds);
    bounds.bottom = std::min<LONG>(bounds.bottom, px(50));
    HWND defaults = GetDlgItem(h, 0x100);
    if (defaults && IsWindowVisible(defaults)) {
        RECT b{};
        GetWindowRect(defaults, &b);
        MapWindowPoints(nullptr, h, (POINT*)&b, 2);
        // The lower edge of the original header follows the link's lower edge.
        if (b.bottom > 0 && b.bottom < px(80))
            bounds.bottom = b.bottom + px(2);
        ExcludeClipRect(dc, b.left, b.top, b.right, b.bottom);
    }
    fillRect(dc, &bounds, fieldBrush);
    bounds.left += px(12);
    bounds.right -= px(120);
    if (!titleFont || dpi != fontDpi) {
        if (titleFont)
            DeleteObject(titleFont);
        titleFont = CreateFontW(-px(18), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE,
                                FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                DEFAULT_PITCH, L"Segoe UI");
        fontDpi = dpi;
    }
    if (titleFont)
        SelectObject(dc, titleFont);
    textColor(dc, fg);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(
        dc, title, -1, &bounds,
        DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
}

struct MenuPaintContext {
    HMENU menu;
    HDC dc;
    DWORD flags;
};
struct MenuItemPaint {
    DRAWITEMSTRUCT item;
    MenuPaintContext ctx;
    int position;
};
static bool drawMainMenu(HWND h, UINT msg, LPARAM param) {
    if ((msg != 0x91 && msg != 0x92) || !param ||
        (GetWindowLongW(h, GWL_STYLE) & WS_CHILD) || !GetMenu(h))
        return false;
    if (msg == 0x91) {
        auto* ctx = reinterpret_cast<MenuPaintContext*>(param);
        MENUBARINFO bar{sizeof(bar)};
        RECT window{};
        if (!GetMenuBarInfo(h, OBJID_MENU, 0, &bar) ||
            !GetWindowRect(h, &window))
            return false;
        OffsetRect(&bar.rcBar, -window.left, -window.top);
        ++bar.rcBar.bottom;
        fillRect(ctx->dc, &bar.rcBar, background);
        return true;
    }
    auto* data = reinterpret_cast<MenuItemPaint*>(param);
    wchar_t label[256]{};
    if (!GetMenuStringW(data->ctx.menu, data->position, label, ARRAYSIZE(label),
                        MF_BYPOSITION))
        return false;
    HDC dc = data->ctx.dc;
    int saved = SaveDC(dc);
    if (!saved)
        return false;
    RECT box = data->item.rcItem;
    bool hot = (data->item.itemState & (ODS_HOTLIGHT | ODS_SELECTED)) != 0;
    fillRect(dc, &box, hot ? fieldBrush : background);
    NONCLIENTMETRICSW metrics{sizeof(metrics)};
    HFONT font = nullptr;
    if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics),
                              &metrics, 0))
        font = CreateFontIndirectW(&metrics.lfMenuFont);
    if (font)
        SelectObject(dc, font);
    textColor(dc, (data->item.itemState & (ODS_DISABLED | ODS_GRAYED))
                      ? RGB(160, 160, 164)
                      : fg);
    SetBkMode(dc, TRANSPARENT);
    UINT flags = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
    if (data->item.itemState & ODS_NOACCEL)
        flags |= DT_HIDEPREFIX;
    DrawTextW(dc, label, -1, &box, flags);
    RestoreDC(dc, saved);
    if (font)
        DeleteObject(font);
    return true;
}

// Hold the first composited frame until the page has had a themed paint.
static BOOL CALLBACK refresh(HWND,LPARAM);
static std::atomic<HWND> startupFrame{};
static UINT releaseStartupMessage;
static std::atomic_bool unloading{false};
static ULONGLONG firstPagePaint, firstShow;
static constexpr UINT_PTR startupTimer = 0x4e564452;
static std::atomic_bool startupComplete{false};

static void releaseStartup(HWND h) {
    if (!h || h != startupFrame)
        return;
    KillTimer(h, startupTimer);
    BOOL cloak = FALSE;
    DwmSetWindowAttribute(h, DWMWA_CLOAK, &cloak, sizeof(cloak));
    startupFrame = nullptr;
    startupComplete = true;
}

static LRESULT CALLBACK
nativeProc(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (h == startupFrame) {
        if (m == releaseStartupMessage) {
            releaseStartup(h);
            return 0;
        }
        if (m == WM_NCDESTROY) {
            releaseStartup(h);
            if (!unloading)
                paletteReady = true;
        }
        if (m == WM_TIMER && wp == startupTimer && !unloading) {
            auto now = GetTickCount64();
            if (!IsWindowVisible(h))
                return 0;
            if (!firstShow)
                firstShow = now;
            if ((firstPagePaint && now - firstShow >= 450 &&
                 now - firstPagePaint >= 120) ||
                now - firstShow >= 1800) {
                KillTimer(h,startupTimer);
                paletteReady=true;
                EnumWindows(refresh,1);
                DwmFlush();
                releaseStartup(h);
            }
            return 0;
        }
    }
    if (!paletteReady) return DefSubclassProc(h,m,wp,lp);
    if (drawMainMenu(h, m, lp))
        return 0;
    wchar_t cls[96]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if ((m == WM_PAINT || m == WM_PRINTCLIENT || m == WM_PRINT) &&
        nativePaint(h, nullptr, cls)) {
        if (m == WM_PAINT) {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(h, &ps);
            nativePaint(h, dc, cls);
            EndPaint(h, &ps);
        } else {
            nativePaint(h, reinterpret_cast<HDC>(wp), cls);
            if (m == WM_PRINT && (lp & PRF_CHILDREN)) {
                // Let Windows print the original children into their own
                // viewports.
                DefSubclassProc(h, m, wp, lp & ~(PRF_CLIENT | PRF_ERASEBKGND));
            }
        }
        return 0;
    }
    if (m >= WM_CTLCOLORMSGBOX && m <= WM_CTLCOLORSTATIC) {
        DefSubclassProc(h, m, wp, lp);
        auto dc = reinterpret_cast<HDC>(wp);
        bool editable = m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX;
        textColor(dc, IsWindowEnabled(reinterpret_cast<HWND>(lp))
                          ? fg
                          : RGB(156, 156, 161));
        bkColor(dc, editable ? field : bg);
        return reinterpret_cast<LRESULT>(editable ? fieldBrush : background);
    }
    if (GetDlgCtrlID(h) == 0xe900 && hasVisibleChild(h) &&
        (m == WM_PAINT || m == WM_PRINT || m == WM_PRINTCLIENT)) {
        LRESULT result = DefSubclassProc(h, m, wp, lp);
        HDC dc = m == WM_PAINT ? GetDC(h) : reinterpret_cast<HDC>(wp);
        if (dc) {
            int saved = SaveDC(dc);
            if (saved) {
                paintPageTitle(h, dc);
                RestoreDC(dc, saved);
            }
            if (m == WM_PAINT)
                ReleaseDC(h, dc);
        }
        return result;
    }
    if (GetDlgCtrlID(h) == 0xe81c &&
        (m == WM_PAINT || m == WM_PRINT || m == WM_PRINTCLIENT)) {
        LRESULT result = DefSubclassProc(h, m, wp, lp);
        HWND nav = GetDlgItem(h, 0xe901);
        if (nav) {
            RECT position{};
            GetWindowRect(nav, &position);
            MapWindowPoints(nullptr, h, (POINT*)&position, 2);
            RECT band{};
            GetClientRect(h, &band);
            band.bottom = position.top;
            HDC dc = m == WM_PAINT ? GetDC(h) : reinterpret_cast<HDC>(wp);
            if (dc && band.bottom > 0) {
                int saved = SaveDC(dc);
                if (saved) {
                    band.top = std::max<LONG>(0, band.bottom - 5);
                    fillRect(dc, &band, background);
                    RestoreDC(dc, saved);
                }
            }
            if (dc && m == WM_PAINT)
                ReleaseDC(h, dc);
        }
        return result;
    }
    if (isHome(h) && (m == WM_PAINT || m == WM_PRINTCLIENT || m == WM_PRINT))
        return themeProc(h, m, wp, lp, 0);
    return DefSubclassProc(h, m, wp, lp);
}
static constexpr wchar_t marker[] = L"NvDrkNativeControls";
// Store colors as value + 1 in a window property (the mod targets x64).
// Properties disappear with the HWND, including controls destroyed mid-session.
static void controlColor(HWND h, LPCWSTR key, UINT get, UINT set, COLORREF value,
                         bool list, bool install) {
    if (install) {
        const auto old = static_cast<COLORREF>(SendMessageW(h, get, 0, 0));
        if (!SetPropW(h, key, reinterpret_cast<HANDLE>(UINT_PTR(old) + 1)))
            return;
    } else {
        auto saved = reinterpret_cast<UINT_PTR>(RemovePropW(h, key));
        if (!saved) return;
        value = static_cast<COLORREF>(saved - 1);
    }
    SendMessageW(h, set, list ? 0 : value, list ? value : 0);
}
static void controlColors(HWND h, LPCWSTR cls, bool install) {
    if (!wcscmp(cls, WC_TREEVIEWW)) {
        controlColor(h,L"NvDrkBg",TVM_GETBKCOLOR,TVM_SETBKCOLOR,bg,true,install);
        controlColor(h,L"NvDrkFg",TVM_GETTEXTCOLOR,TVM_SETTEXTCOLOR,fg,true,install);
    } else if (!wcscmp(cls, WC_LISTVIEWW)) {
        controlColor(h,L"NvDrkBg",LVM_GETBKCOLOR,LVM_SETBKCOLOR,bg,true,install);
        controlColor(h,L"NvDrkTextBg",LVM_GETTEXTBKCOLOR,LVM_SETTEXTBKCOLOR,bg,true,install);
        controlColor(h,L"NvDrkFg",LVM_GETTEXTCOLOR,LVM_SETTEXTCOLOR,fg,true,install);
    } else if (!_wcsicmp(cls, TOOLTIPS_CLASSW)) {
        controlColor(h,L"NvDrkBg",TTM_GETTIPBKCOLOR,TTM_SETTIPBKCOLOR,field,false,install);
        controlColor(h,L"NvDrkFg",TTM_GETTIPTEXTCOLOR,TTM_SETTIPTEXTCOLOR,RGB(242,242,244),false,install);
    }
}
static BOOL CALLBACK attach(HWND h, LPARAM install) {
    wchar_t cls[90]{};
    GetClassNameW(h, cls, 90);
    if (!install) {
        if (RemovePropW(h, marker)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, nativeProc);
            if (auto edge = RemovePropW(h, L"NvDrkOldEdge")) {
                SetWindowLongPtrW(
                    h, GWL_EXSTYLE,
                    GetWindowLongPtrW(h, GWL_EXSTYLE) | (LONG_PTR)edge);
                SetWindowPos(h, nullptr, 0, 0, 0, 0,
                             SWP_FRAMECHANGED | SWP_NOSIZE | SWP_NOMOVE |
                                 SWP_NOZORDER | SWP_NOACTIVATE);
            }
            if (RemovePropW(h,L"NvDrkTheme")) SetWindowTheme(h, nullptr, nullptr);
            controlColors(h,cls,false);
        }
        return TRUE;
    }
    if (GetPropW(h, marker))
        return TRUE;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, nativeProc, 0))
        return TRUE;
    SetPropW(h, marker, reinterpret_cast<HANDLE>(1));
    if (!(GetWindowLongW(h, GWL_STYLE) & WS_CHILD) &&
        (GetWindowLongW(h, GWL_STYLE) & WS_CAPTION)) {
        BOOL dark = TRUE;
        DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
    }
    if (GetDlgCtrlID(h) == 0xe900) {
        LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
        LONG_PTR edge = ex & (WS_EX_CLIENTEDGE | WS_EX_STATICEDGE);
        if (edge) {
            SetPropW(h, L"NvDrkOldEdge", (HANDLE)edge);
            SetWindowLongPtrW(h, GWL_EXSTYLE, ex & ~edge);
            SetWindowPos(h, nullptr, 0, 0, 0, 0,
                         SWP_FRAMECHANGED | SWP_NOSIZE | SWP_NOMOVE |
                             SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    controlColors(h,cls,true);
    if (!_wcsicmp(cls,TOOLTIPS_CLASSW) && SUCCEEDED(SetWindowTheme(h,L"",L"")))
        SetPropW(h,L"NvDrkTheme",reinterpret_cast<HANDLE>(1));
    if (GetDlgCtrlID(h) == 0xe900 || !wcscmp(cls, L"Button") ||
        !wcscmp(cls, L"Edit") || !wcscmp(cls, WC_TREEVIEWW) ||
        !wcscmp(cls, WC_LISTVIEWW) || !wcscmp(cls, WC_HEADERW) ||
        !wcscmp(cls, L"ScrollBar") ||
        (GetWindowLongW(h, GWL_STYLE) & (WS_VSCROLL | WS_HSCROLL)) ||
        !wcscmp(cls, L"ComboBox") || !wcscmp(cls, TRACKBAR_CLASSW))
        if (SUCCEEDED(SetWindowTheme(h, L"DarkMode_Explorer", nullptr)))
            SetPropW(h,L"NvDrkTheme",reinterpret_cast<HANDLE>(1));
    return TRUE;
}
static BOOL WINAPI end(HWND h, const PAINTSTRUCT* ps) {
    if (startupFrame && !firstPagePaint && GetDlgCtrlID(h) == 0xe900 &&
        GetAncestor(h, GA_ROOT) == startupFrame)
        firstPagePaint = GetTickCount64();
    BOOL ok = originalEndPaint(h, ps);
    if (paletteReady && h && !GetPropW(h, marker)) {
        attach(h, 1);
        if (GetPropW(h, marker))
            InvalidateRect(h, nullptr, TRUE);
    }
    return ok;
}
static BOOL CALLBACK refresh(HWND h, LPARAM apply) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId()) {
        attach(h, apply);
        EnumChildWindows(h, attach, apply);
        if (IsWindowVisible(h) && (GetWindowLongW(h,GWL_STYLE)&WS_CAPTION) == WS_CAPTION) {
            if (apply) startupComplete = true;
            SendMessageTimeoutW(h,WM_SYSCOLORCHANGE,0,0,SMTO_ABORTIFHUNG,500,nullptr);
            SendMessageTimeoutW(h,WM_THEMECHANGED,0,0,SMTO_ABORTIFHUNG,500,nullptr);
        }
        BOOL dark = apply != 0;
        DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
        RedrawWindow(h, nullptr, nullptr,
                     RDW_FRAME | RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
    return TRUE;
}
static void prepareStartup(HWND h) {
    if (!h || unloading || startupComplete || startupFrame || GetWindow(h, GW_OWNER))
        return;
    const LONG style = GetWindowLongW(h, GWL_STYLE);
    if ((style & WS_CHILD) || (style & WS_CAPTION) != WS_CAPTION)
        return;
    wchar_t cls[96]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (wcsncmp(cls, L"Afx:", 4))
        return;
    attach(h, 1);
    if (!GetPropW(h, marker) || !SetTimer(h, startupTimer, 32, nullptr)) {
        startupComplete = true;
        paletteReady = true;
        return;
    }
    BOOL cloak = TRUE;
    if (FAILED(DwmSetWindowAttribute(h, DWMWA_CLOAK, &cloak, sizeof(cloak)))) {
        KillTimer(h, startupTimer);
        startupComplete = true;
        paletteReady = true;
        return;
    }
    startupFrame = h;
}
static decltype(&CreateWindowExW) originalCreate;
static HWND WINAPI createPanel(DWORD ex,
                               LPCWSTR cls,
                               LPCWSTR title,
                               DWORD style,
                               int x,
                               int y,
                               int width,
                               int height,
                               HWND parent,
                               HMENU menu,
                               HINSTANCE instance,
                               LPVOID param) {
    HWND h = originalCreate(ex, cls, title, style, x, y, width, height, parent,
                            menu, instance, param);
    if (!parent && !(style & WS_CHILD) && (style & WS_CAPTION) == WS_CAPTION)
        prepareStartup(h);
    return h;
}
static decltype(&ShowWindow) originalShow;
static BOOL WINAPI showPanel(HWND h, int command) {
    if (command != SW_HIDE && !(GetWindowLongW(h, GWL_STYLE) & WS_CHILD)) {
        wchar_t cls[96]{};
        GetClassNameW(h, cls, ARRAYSIZE(cls));
        if (!wcsncmp(cls, L"Afx:", 4)) {
            attach(h, 1);
            if (paletteReady) EnumChildWindows(h, attach, 1);
            prepareStartup(h);
        }
    }
    return originalShow(h, command);
}
template <typename T>
static bool hook(T target, T replacement, T& original) {
    return Wh_SetFunctionHook(reinterpret_cast<void*>(target),
                              reinterpret_cast<void*>(replacement),
                              reinterpret_cast<void**>(&original));
}
BOOL Wh_ModInit() {
    releaseStartupMessage = RegisterWindowMessageW(L"Windhawk.NvidiaDark.ReleaseStartup");
    if (!releaseStartupMessage) return FALSE;
    background = CreateSolidBrush(bg);
    fieldBrush = CreateSolidBrush(field);
    return background && fieldBrush && hook(EndPaint, end, originalEndPaint) &&
           hook(ShowWindow, showPanel, originalShow) &&
           hook(CreateWindowExW, createPanel, originalCreate) &&
           hook(GetSysColor, color, sysColor) &&
           hook(GetSysColorBrush, brush, sysBrush) &&
           hook(SetTextColor, text, textColor) &&
           hook(SetBkColor, back, bkColor) && hook(FillRect, fill, fillRect) &&
           hook(CreateSolidBrush, solid, makeBrush);
}
static BOOL CALLBACK existingPanel(HWND h,LPARAM) {
    DWORD pid=0;
    GetWindowThreadProcessId(h,&pid);
    if(pid!=GetCurrentProcessId() || !IsWindowVisible(h) || h==startupFrame) return TRUE;
    wchar_t cls[96]{};
    GetClassNameW(h,cls,96);
    if(wcsncmp(cls,L"Afx:",4) || (GetWindowLongW(h,GWL_STYLE)&WS_CAPTION) != WS_CAPTION) return TRUE;
    startupComplete=true;
    paletteReady=true;
    return FALSE;
}
void Wh_ModAfterInit() {
    EnumWindows(existingPanel,0);
    if(paletteReady) EnumWindows(refresh, 1);
}
void Wh_ModUninit() {
    unloading = true;
    if (HWND frame = startupFrame.load())
        SendMessageW(frame, releaseStartupMessage, 0, 0);
    paletteReady = false;
    EnumWindows(refresh, 0);
    if (titleFont)
        DeleteObject(titleFont);
    DeleteObject(fieldBrush);
    DeleteObject(background);
}
