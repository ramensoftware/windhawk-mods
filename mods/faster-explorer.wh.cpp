// ==WindhawkMod==
// @id              faster-explorer
// @name            FasterExplorer
// @description     Removes the hover and selection lag on desktops with many icons (Windows 10 x64)
// @version         1.0.3
// @author          soshin1337
// @github          https://github.com/soshin1337
// @homepage        https://github.com/soshin1337/FasterExplorer
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -lgdi32 -lshlwapi -luxtheme
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# FasterExplorer

Removes the lag of a Windows 10 desktop with many icons. Selecting icons becomes much faster, and
the highlight stays under the mouse even when you move it fast. Only the desktop is affected. Icons
are not moved.

![Selecting 205 icons without and with the mod](https://raw.githubusercontent.com/soshin1337/FasterExplorer/main/media/selection.gif)

![Moving the mouse over the icons without and with the mod](https://raw.githubusercontent.com/soshin1337/FasterExplorer/main/media/hover.gif)

## Requirements

Windows 10 x64, versions 2004 to 22H2 (`comctl32.dll` 6.0.19041). On other systems, including
Windows 11, the mod does nothing.

**The selection gets its full speed only while the icons are on a transparent layer of their own.**
They are while Wallpaper Engine or a similar program is running. With an ordinary wallpaper the
selection becomes about 2 times faster. The highlight is faster in both cases.

## Before and after

Measured on one PC in a test window with 205 icons and the same settings as the desktop:

| | With Wallpaper Engine or similar | With an ordinary wallpaper |
|---|---|---|
| Selecting all icons and going back | 34 → 730 fps | 35 → 75 fps |
| Selecting at a normal speed | 48 → 640 fps | 64 → 116 fps |
| Highlight moves to the next icon | 10 → 4 ms | 9 → 2 ms |
| Deselecting all icons | 98 → 28 ms | no change |

## What the mod does

**Highlight.** With several monitors the desktop list checks all icons one by one on every mouse
move, measuring each label, and does it twice. This mod

- searches once and measures only the labels near the cursor;
- repaints right after the highlighted icon changes. Windows repaints only when no mouse input is
  waiting, so a fast mouse can postpone the highlight until it stops;
- draws only the icons that have changed, not everything between them.

**Selection.** While you drag a selection rectangle, Windows draws every icon inside it again on
each mouse move, which is slower the more icons are selected. This mod remembers how the desktop
looked before the rectangle appeared, prepares the selected look of an icon once and then only
copies: the picture, the selected icons and the rectangle. So the speed does not depend on the
number of icons. The picture is kept until the icons are deselected, to make that fast, too.

An ordinary wallpaper and the icons are one picture, so there Windows still draws the selection,
only without the icons that have not changed.

## Good to know

- In every selection, one icon and a corner of the rectangle are compared with what Windows draws. If
  they do not look the same, because of an unusual theme or another mod for example, Windows draws the
  selection as usual.
- Icons that overlap or are cut off by the edge of the screen are always drawn by Windows.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <psapi.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <wchar.h>

#include <algorithm>
#include <atomic>

// Offsets inside comctl32's internal LISTITEM. The functions that use this and the structures below
// are the same in all 19 builds on Winbindex, from 6.0.19041.488 to 6.0.19041.7811.
constexpr size_t kLabelSizeOffset = 0x0A;  // short[4]: single, multi, folded, unfolded
constexpr size_t kPositionOffset = 0x50;   // POINT
constexpr short kSizeUnknown = 0x7FFF;
// Current rubber band inside CLVSelectionManager.
constexpr size_t kBandOffset = 0x20;       // RECT
// The structure CLVDrawItemManager::DrawItem gets.
constexpr size_t kDrawIndexOffset = 0x70;  // LONG_PTR

using OnMouseMove_t = void(__cdecl*)(void*, HWND, WPARAM, LPARAM);
using ItemHitTest_t = int(__cdecl*)(void*, int, int, UINT*, int*, int*);
using RecomputeLabelSize_t = void(__cdecl*)(void*, void*, BYTE*, int, HDC, int);
using DragSelect_t = void(__cdecl*)(void*, int, int);
using WndProc_t = LRESULT(__cdecl*)(void*, HWND, UINT, WPARAM, LPARAM);
using OnPaint_t = void(__cdecl*)(void*, HDC);
using DrawItem_t = int(__cdecl*)(void*, BYTE*);
using InvalidateRect_t = BOOL(WINAPI*)(HWND, const RECT*, BOOL);
OnMouseMove_t OnMouseMove_Original;
ItemHitTest_t ItemHitTest_Original;
RecomputeLabelSize_t RecomputeLabelSize_Original;
DragSelect_t DragSelect_Original;
WndProc_t WndProc_Original;
OnPaint_t OnPaint_Original;
DrawItem_t DrawItem_Original;
InvalidateRect_t InvalidateRect_Original;

// How many hooks are running now, on all threads. The mod must not be unloaded while one of them is
// on a stack. DragSelect, for example, only returns when the button is released.
std::atomic<int> g_running{0};
struct Running {
    Running() { g_running++; }
    ~Running() { g_running--; }
};

bool IsDesktopThread() {
    HWND shell = GetShellWindow();
    return shell && GetWindowThreadProcessId(shell, nullptr) == GetCurrentThreadId();
}

// ---------------------------------------------------------------------------------------------
// Skipping far icons. Everything here is written only by the desktop thread; other threads only
// compare the thread id.

// For every search and every repaint the list measures the labels of all icons, and it draws
// everything inside the bounding box of what has to be repainted. That is what makes it slow.
// While this is set, icons that do not touch g_area are skipped.
std::atomic<DWORD> g_filterThread = 0;
HWND g_filterWindow;
HRGN g_area;                       // in window coordinates
POINT g_origin;
SIZE g_cell;
int g_focused;

void SetFilter(HWND hwnd) {
    const DWORD spacing = (DWORD)SendMessageW(hwnd, LVM_GETITEMSPACING, FALSE, 0);
    g_cell = {LOWORD(spacing), HIWORD(spacing)};
    if (!g_cell.cx || !g_cell.cy || !SendMessageW(hwnd, LVM_GETORIGIN, 0, (LPARAM)&g_origin)) return;
    g_filterWindow = hwnd;
    g_focused = (int)SendMessageW(hwnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
    g_filterThread = GetCurrentThreadId();
}

// Labels stay about within the cell. Only the focused icon can show a long name below it.
bool IsFar(int index, POINT place) {
    const RECT around = {place.x - g_origin.x - g_cell.cx, place.y - g_origin.y - g_cell.cy,
                         place.x - g_origin.x + 2 * g_cell.cx, place.y - g_origin.y + 2 * g_cell.cy};
    return index != g_focused && !RectInRegion(g_area, &around);
}

int __cdecl DrawItem_Hook(void* self, BYTE* draw) {
    Running running;
    if (g_filterThread == GetCurrentThreadId()) {
        const WPARAM index = *(const LONG_PTR*)(draw + kDrawIndexOffset);
        POINT place;
        RECT r = {LVIR_BOUNDS};
        if (SendMessageW(g_filterWindow, LVM_GETITEMPOSITION, index, (LPARAM)&place) && IsFar((int)index, place)) {
            return 1;  // go on with the next icon
        }
        // Letters can stick out by a pixel or two.
        if (SendMessageW(g_filterWindow, LVM_GETITEMRECT, index, (LPARAM)&r) && InflateRect(&r, 2, 2) &&
            !RectInRegion(g_area, &r)) {
            return 1;
        }
    }
    return DrawItem_Original(self, draw);
}

// ---------------------------------------------------------------------------------------------
// Hover

std::atomic<DWORD> g_moveThread = 0;   // set while the list handles a mouse move
HWND g_moveWindow;
struct { bool valid; int x, y, result, group, subItem; UINT flags; } g_last;  // the last search

void __cdecl OnMouseMove_Hook(void* self, HWND hwnd, WPARAM wParam, LPARAM lParam) {
    Running running;
    if (g_moveThread || !hwnd || !IsDesktopThread() ||
        !(GetWindowLongW(hwnd, GWL_STYLE) & LVS_OWNERDATA)) {
        OnMouseMove_Original(self, hwnd, wParam, lParam);
        return;
    }
    g_moveWindow = hwnd;
    g_last.valid = false;
    g_moveThread = GetCurrentThreadId();
    OnMouseMove_Original(self, hwnd, wParam, lParam);
    g_moveThread = 0;
    UpdateWindow(hwnd);  // does nothing if the highlight has not moved
}

int __cdecl ItemHitTest_Hook(void* self, int x, int y, UINT* flags, int* group, int* subItem) {
    Running running;
    if (g_moveThread != GetCurrentThreadId()) {
        return ItemHitTest_Original(self, x, y, flags, group, subItem);
    }
    if (!g_last.valid || g_last.x != x || g_last.y != y) {
        g_last = {false, x, y, -1, -1, 0, 0};
        SetRectRgn(g_area, x, y, x + 1, y + 1);
        SetFilter(g_moveWindow);
        g_last.result = ItemHitTest_Original(self, x, y, &g_last.flags, &g_last.group, &g_last.subItem);
        g_filterThread = 0;
        g_last.valid = true;
    }
    if (flags) *flags = g_last.flags;
    if (group) *group = g_last.group;
    if (subItem) *subItem = g_last.subItem;
    return g_last.result;
}

// ---------------------------------------------------------------------------------------------
// Selection. Same threading rule as above.

constexpr int kMaxIcons = 4096;
constexpr int kMargin = 10;        // the list invalidates this much around an icon, at any scaling

struct Icon {
    POINT place;       // of its image, in window coordinates
    RECT area;         // where it is or was seen, without the margin
    bool inPicture;    // selected in the picture
    bool selected;     // selected on the screen
    bool ready;        // its selected look is in g_looks
    bool byList;       // only the list can draw it: focused, highlighted or changed meanwhile
};

struct Picture {
    HDC dc;
    HBITMAP bitmap;
    DWORD* pixels;     // premultiplied, like the window itself
    int width, height;
};

std::atomic<DWORD> g_dragThread = 0;   // set while DragSelect runs
void* g_dragSelf;
bool g_started, g_bandKnown, g_painting;
bool g_iconProven, g_bandProven;   // an icon and the band look like Windows draws them
HWND g_list;
RECT g_band;                       // as it is painted now
POINT g_start;                     // the corner of it that does not move
Icon g_icons[kMaxIcons];
int g_iconCount;
Picture g_picture;                 // the list as it was before the band appeared
Picture g_looks;                   // the selected look of the icons, at the same places
HTHEME g_theme;
LONG g_labelTop;                   // where the labels start, from the top of the icons
float g_power[256];                // for mixing the colors of letters
BYTE g_root[4097];
DWORD g_frame[256 * 1024];
RECT g_dirty[kMaxIcons + 4];
struct LabelSize { bool known; short size[4]; };
LabelSize g_labels[kMaxIcons];

void FreePicture(Picture& picture) {
    if (picture.dc) DeleteDC(picture.dc);
    if (picture.bitmap) DeleteObject(picture.bitmap);
    picture = {};
}

// A new picture is fully transparent.
bool CreatePicture(Picture& picture, int width, int height) {
    BITMAPINFO info = {};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    picture = {CreateCompatibleDC(nullptr)};
    if (!picture.dc) return false;
    picture.bitmap = CreateDIBSection(picture.dc, &info, DIB_RGB_COLORS, (void**)&picture.pixels, nullptr, 0);
    if (!picture.bitmap) {
        FreePicture(picture);
        return false;
    }
    SelectObject(picture.dc, picture.bitmap);
    picture.width = width;
    picture.height = height;
    return true;
}

bool TakePicture(Picture& picture, HWND hwnd, const RECT& area) {
    if (!CreatePicture(picture, area.right - area.left, area.bottom - area.top)) return false;
    HDC window = GetDC(hwnd);
    const bool done = window && BitBlt(picture.dc, 0, 0, picture.width, picture.height, window, area.left, area.top, SRCCOPY);
    if (window) ReleaseDC(hwnd, window);
    GdiFlush();
    if (!done) FreePicture(picture);
    return done;
}

// Lays one premultiplied color over another.
inline DWORD Over(DWORD top, DWORD bottom) {
    const DWORD rest = 255 - (top >> 24);
    DWORD even = (bottom & 0xFF00FF) * rest + 0x800080;
    DWORD odd = (bottom >> 8 & 0xFF00FF) * rest + 0x800080;
    even = (even + (even >> 8 & 0xFF00FF)) >> 8 & 0xFF00FF;
    odd = (odd + (odd >> 8 & 0xFF00FF)) & 0xFF00FF00;
    return top + (even | odd);
}

DWORD SystemColor(int index, DWORD alpha) {
    const COLORREF c = GetSysColor(index);
    return alpha << 24 | GetRValue(c) * alpha / 255 << 16 | GetGValue(c) * alpha / 255 << 8 | GetBValue(c) * alpha / 255;
}

// Puts a part of the window together in g_frame.
void Compose(const RECT& part) {
    const int width = part.right - part.left;
    auto line = [&](LONG y) { return g_frame + (y - part.top) * width - part.left; };
    for (LONG y = part.top; y < part.bottom; y++) {
        memcpy(line(y) + part.left, g_picture.pixels + (size_t)y * g_picture.width + part.left, width * sizeof(DWORD));
    }
    RECT r;
    for (int i = 0; i < g_iconCount; i++) {
        const Icon& icon = g_icons[i];
        if (!icon.selected || !icon.ready || icon.byList || !IntersectRect(&r, &icon.area, &part)) continue;
        for (LONG y = r.top; y < r.bottom; y++) {
            memcpy(line(y) + r.left, g_looks.pixels + (size_t)y * g_looks.width + r.left, (r.right - r.left) * sizeof(DWORD));
        }
    }
    if (!IntersectRect(&r, &g_band, &part)) return;
    // The same colors as in CLVDrawManager::_PaintMarquee.
    const DWORD fill = SystemColor(COLOR_HOTLIGHT, 70), outline = SystemColor(COLOR_HIGHLIGHT, 255);
    for (LONG y = r.top; y < r.bottom; y++) {
        DWORD* pixels = line(y);
        const bool edge = y == g_band.top || y == g_band.bottom - 1;
        for (LONG x = r.left; x < r.right; x++) pixels[x] = edge ? outline : Over(fill, pixels[x]);
        if (r.left == g_band.left) pixels[r.left] = outline;
        if (r.right == g_band.right) pixels[r.right - 1] = outline;
    }
}

void Show(HDC window, RECT r) {
    const RECT all = {0, 0, g_picture.width, g_picture.height};
    if (!IntersectRect(&r, &r, &all)) return;
    const int width = r.right - r.left;
    const int rows = (std::max)((int)ARRAYSIZE(g_frame) / width, 1);
    for (LONG top = r.top; top < r.bottom; top += rows) {
        const RECT part = {r.left, top, r.right, (std::min)(top + rows, r.bottom)};
        const int height = part.bottom - part.top;
        Compose(part);
        BITMAPINFO info = {};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
        SetDIBitsToDevice(window, part.left, part.top, width, height, 0, 0, 0, height, g_frame, &info, DIB_RGB_COLORS);
    }
}

bool IsSelected(int index) {
    return SendMessageW(g_list, LVM_GETITEMSTATE, index, LVIS_SELECTED) != 0;
}

POINT PlaceOf(int index) {
    POINT place = {}, origin = {};
    SendMessageW(g_list, LVM_GETITEMPOSITION, index, (LPARAM)&place);
    SendMessageW(g_list, LVM_GETORIGIN, 0, (LPARAM)&origin);
    return {place.x - origin.x, place.y - origin.y};
}

RECT BoundsOf(int index) {
    RECT r = {LVIR_BOUNDS};
    if (!SendMessageW(g_list, LVM_GETITEMRECT, index, (LPARAM)&r)) SetRectEmpty(&r);
    return r;
}

bool AnySelected() {
    for (int i = 0; i < g_iconCount; i++) {
        if (g_icons[i].selected) return true;
    }
    return false;
}

// Is there nothing at an empty place of the list? If the list contains the wallpaper, too, then the
// icons cannot be separated from it. A wallpaper can be black here, so DrawLook checks every icon.
bool IsLayer(int x, int y) {
    HDC window = GetDC(g_list);
    const COLORREF color = window ? GetPixel(window, x, y) : CLR_INVALID;
    if (window) ReleaseDC(g_list, window);
    return color == 0;
}

// Remembers the icons as they are on the screen now.
bool ScanIcons() {
    g_iconCount = (int)SendMessageW(g_list, LVM_GETITEMCOUNT, 0, 0);
    if (g_iconCount <= 0 || g_iconCount > kMaxIcons) return false;
    const int hot = (int)SendMessageW(g_list, LVM_GETHOTITEM, 0, 0);
    const int focused = (int)SendMessageW(g_list, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
    const DWORD spacing = (DWORD)SendMessageW(g_list, LVM_GETITEMSPACING, FALSE, 0);
    for (int i = 0; i < g_iconCount; i++) {
        Icon& icon = g_icons[i];
        icon = {PlaceOf(i)};
        icon.selected = icon.inPicture = IsSelected(i);
        icon.byList = i == hot || i == focused;
        for (int k = 0; k < i; k++) {
            Icon& other = g_icons[k];
            if (abs(icon.place.x - other.place.x) < LOWORD(spacing) && abs(icon.place.y - other.place.y) < HIWORD(spacing)) {
                icon.byList = other.byList = true;  // they overlap
            }
        }
    }
    for (int i = 0; i < g_iconCount; i++) {
        if (g_icons[i].byList) g_icons[i].area = BoundsOf(i);
    }
    return true;
}

// Gets everything ready that is needed to put frames together.
bool Prepare() {
    RECT client, label = {LVIR_LABEL};
    GetClientRect(g_list, &client);
    g_theme = OpenThemeData(g_list, L"ListView");
    if (!g_theme || !TakePicture(g_picture, g_list, client) || !CreatePicture(g_looks, client.right, client.bottom)) return false;
    SendMessageW(g_list, LVM_GETITEMRECT, 0, (LPARAM)&label);
    g_labelTop = label.top - BoundsOf(0).top;
    // GDI raises colors to this power before it mixes them for ClearType.
    UINT contrast = 1400;
    SystemParametersInfoW(SPI_GETFONTSMOOTHINGCONTRAST, 0, &contrast, 0);
    const float power = contrast / 1000.0f;
    for (int i = 0; i < 256; i++) g_power[i] = powf(i / 255.0f, power);
    for (int i = 0; i <= 4096; i++) g_root[i] = (BYTE)(powf(i / 4096.0f, 1 / power) * 255 + 0.5f);
    return true;
}

// The picture and all that belongs to it is not needed or not right anymore. Windows paints as
// usual until the next drag.
void Forget() {
    FreePicture(g_picture);
    FreePicture(g_looks);
    if (g_theme) CloseThemeData(g_theme);
    g_theme = nullptr;
    g_bandKnown = false;
}

// Draws a selected icon into g_looks. Windows draws the background of the theme, the icon, a shadow
// and white letters. All of it can be taken from the picture except the shadow below the letters,
// but that is only the shape of the letters, blurred (see DrawShadowText).
bool DrawLook(const RECT& area) {
    const int width = g_picture.width, height = g_picture.height;
    // Letters cut off by the edge of the window are not in the picture, but they have a shadow, too.
    if (area.left < 0 || area.top < 0 || area.right > width || area.bottom > height) return false;
    const LONG left = (std::max)(area.left - 1, 0L), right = (std::min)(area.right + 1, (LONG)width);
    const LONG top = area.top + g_labelTop, bottom = (std::min)(area.bottom + 1, (LONG)height);
    auto isLetter = [&](LONG x, LONG y) {
        return x >= left && x < right && y >= top && y < bottom && (g_picture.pixels[(size_t)y * width + x] & 0xFFFFFF);
    };
    // On a transparent layer, no color is above its alpha value. If one is, this is the wallpaper.
    for (LONG y = area.top; y < bottom; y++) {
        for (LONG x = left; x < right; x++) {
            const DWORD color = g_picture.pixels[(size_t)y * width + x], alpha = color >> 24;
            if ((color & 0xFF) > alpha || (color >> 8 & 0xFF) > alpha || (color >> 16 & 0xFF) > alpha) return false;
        }
    }
    if (FAILED(DrawThemeBackground(g_theme, g_looks.dc, LVP_LISTITEM, LISS_SELECTED, &area, nullptr))) return false;
    GdiFlush();
    for (LONG y = area.top; y < area.bottom; y++) {
        const DWORD* normal = g_picture.pixels + (size_t)y * width;
        DWORD* look = g_looks.pixels + (size_t)y * width;
        for (LONG x = area.left; x < area.right; x++) {
            if (y < top || !(normal[x] & 0xFFFFFF)) {
                look[x] = Over(normal[x], look[x]);
                continue;
            }
            int shadow = 0;
            for (int row = -3; row <= 1; row++) {
                int count = 0;
                for (int column = -2; column <= 1; column++) count += isLetter(x + column, y + row);
                shadow += count * 255 / 4;
            }
            const DWORD below = Over((DWORD)(std::min)(shadow / 4, 255) << 24, look[x]);
            look[x] = 0xFF000000;
            for (int shift = 0; shift < 24; shift += 8) {
                const float cover = g_power[normal[x] >> shift & 0xFF];
                const float mixed = cover + (1 - cover) * g_power[below >> shift & 0xFF];
                look[x] |= (DWORD)g_root[(int)(mixed * 4096 + 0.5f)] << shift;
            }
        }
    }
    return true;
}

// Lets the list draw what is invalid.
void PaintByList() {
    g_painting = true;
    UpdateWindow(g_list);
    g_painting = false;
}

// Compares a place as this mod has painted it with what the list paints.
bool LooksRight(const RECT& area) {
    Picture own, real;
    if (!TakePicture(own, g_list, area)) return false;
    InvalidateRect_Original(g_list, &area, TRUE);
    PaintByList();
    const int count = own.width * own.height;
    int wrong = count;
    if (TakePicture(real, g_list, area)) {
        wrong = 0;
        for (int i = 0; i < count; i++) {
            for (int shift = 0; shift < 32; shift += 8) {
                // The colors are rounded a little differently.
                if (abs((int)(own.pixels[i] >> shift & 0xFF) - (int)(real.pixels[i] >> shift & 0xFF)) > 3) {
                    wrong++;
                    break;
                }
            }
        }
        FreePicture(real);
    }
    FreePicture(own);
    return wrong <= count / 500;
}

// Repaints g_dirty and everything else that is invalid. Returns false if the window does not
// match the picture anymore.
bool Repaint(int dirtyCount) {
    if (GetFocus() != g_list || SendMessageW(g_list, LVM_GETITEMCOUNT, 0, 0) != g_iconCount) return false;
    const int focused = (int)SendMessageW(g_list, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);
    const Icon* changed = nullptr;
    bool known = true;
    HRGN update = CreateRectRgn(0, 0, 0, 0);
    if (GetUpdateRgn(g_list, update, FALSE) > NULLREGION) {
        for (int i = 0; i < g_iconCount; i++) {
            Icon& icon = g_icons[i];
            if (!PtInRegion(update, icon.place.x + 8, icon.place.y + 8)) continue;
            const POINT place = PlaceOf(i);
            known = place.x == icon.place.x && place.y == icon.place.y;
            if (!known) break;  // it is not the same icon anymore
            const bool selected = IsSelected(i);
            // If it is not only the selection that has changed, then it is the look of the icon.
            if (i == focused || selected == icon.selected || (icon.inPicture && !selected)) {
                icon.byList = true;
                g_labels[i].known = false;
            }
            icon.selected = selected;
            if (icon.byList || IsRectEmpty(&icon.area)) {
                const RECT bounds = BoundsOf(i);
                UnionRect(&icon.area, &icon.area, &bounds);
            }
            if (selected && !icon.byList) {
                if (!icon.ready) icon.ready = DrawLook(icon.area);
                if (icon.ready) changed = &icon;
                else icon.byList = true;
            }
            RECT r = icon.area;
            g_dirty[dirtyCount++] = r;
            InflateRect(&r, kMargin, kMargin);
            ValidateRect(g_list, &r);
        }
    }
    HDC window = known && !GetUpdateRect(g_list, nullptr, FALSE) ? GetDC(g_list) : nullptr;
    if (!window) InvalidateRgn(g_list, update, TRUE);  // something else has changed
    DeleteObject(update);
    if (!window) return false;
    for (int i = 0; i < g_iconCount; i++) {
        if (!g_icons[i].byList) continue;
        const RECT& area = g_icons[i].area;
        RECT r;
        ExcludeClipRect(window, area.left, area.top, area.right, area.bottom);
        for (int k = 0; k < dirtyCount; k++) {
            if (!IntersectRect(&r, &area, &g_dirty[k])) continue;
            InvalidateRect_Original(g_list, &area, TRUE);
            break;
        }
    }
    for (int k = 0; k < dirtyCount; k++) Show(window, g_dirty[k]);
    ReleaseDC(g_list, window);
    PaintByList();
    // Themes and other mods can change how it looks. So one icon and one corner of the band are compared
    // in every drag. If they are not the same, the list draws everything itself.
    if (changed && !g_iconProven) g_iconProven = LooksRight(changed->area);
    bool same = !changed || g_iconProven;
    const RECT around = {g_start.x - 8, g_start.y - 8, g_start.x + 9, g_start.y + 9};
    RECT corner;
    if (same && !g_bandProven && IntersectRect(&corner, &g_band, &around) && corner.right - corner.left >= 8 &&
        corner.bottom - corner.top >= 8) {
        same = g_bandProven = LooksRight(corner);
    }
    if (!same) InvalidateRect_Original(g_list, nullptr, TRUE);
    return same;
}

BOOL WINAPI InvalidateRect_Hook(HWND hwnd, const RECT* rect, BOOL erase) {
    Running running;
    if (!rect || g_dragThread != GetCurrentThreadId() || g_painting) {
        return InvalidateRect_Original(hwnd, rect, erase);
    }
    const RECT now = *(const RECT*)((const BYTE*)g_dragSelf + kBandOffset);
    if (!g_started) {
        // The first call passes exactly the initial band. This also proves the offset right.
        if (EqualRect(rect, &now)) {
            g_started = true;
            Forget();
            g_list = hwnd;
            g_band = now;
            g_start = {now.left, now.top};
            g_iconProven = g_bandProven = false;
            // A scrolling list would move the icons, and a mirrored one has other coordinates.
            g_bandKnown = IsLayer(now.left, now.top) && ScanIcons() && (GetWindowLongW(hwnd, GWL_STYLE) & LVS_NOSCROLL) &&
                          !(GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL);
        }
        return InvalidateRect_Original(hwnd, rect, erase);
    }
    const RECT old = g_band;
    RECT expected;
    UnionRect(&expected, &old, &now);
    InflateRect(&expected, 1, 1);
    if (!g_bandKnown || hwnd != g_list || !EqualRect(rect, &expected)) {
        return InvalidateRect_Original(hwnd, rect, erase);
    }
    // At the first step there is no band on the screen yet.
    const bool ready = g_picture.dc || Prepare();
    int count = 0;
    if (EqualRect(&old, &now)) {
        // The final call: the button is up and the band disappears.
        SetRectEmpty(&g_band);
        g_dirty[count++] = expected;
    } else {
        // Strips between the old and the new position of each edge, including both outlines.
        g_band = now;
        LONG left = expected.left, right = expected.right;
        const LONG top = expected.top, bottom = expected.bottom;
        if (old.left != now.left) {
            const LONG edge = (std::max)(old.left, now.left) + 1;
            g_dirty[count++] = {left, top, edge, bottom};
            left = edge;
        }
        if (old.right != now.right) {
            const LONG edge = (std::min)(old.right, now.right) - 1;
            g_dirty[count++] = {edge, top, right, bottom};
            right = edge;
        }
        if (old.top != now.top) g_dirty[count++] = {left, top, right, (std::max)(old.top, now.top) + 1};
        if (old.bottom != now.bottom) g_dirty[count++] = {left, (std::min)(old.bottom, now.bottom) - 1, right, bottom};
    }
    if (ready && Repaint(count)) return TRUE;
    Forget();
    return InvalidateRect_Original(hwnd, rect, erase);
}

void __cdecl DragSelect_Hook(void* self, int x, int y) {
    Running running;
    if (g_dragThread || !IsDesktopThread()) {
        DragSelect_Original(self, x, y);
        return;
    }
    g_dragSelf = self;
    g_started = false;
    memset(g_labels, 0, sizeof(g_labels));
    g_dragThread = GetCurrentThreadId();
    DragSelect_Original(self, x, y);  // returns when the button is released
    g_dragThread = 0;
    g_bandKnown = false;
    // While icons stay selected, the picture is needed to deselect them quickly.
    if (!AnySelected()) Forget();
}

HWND g_paintWindow;                // the list that handles WM_PAINT now, on the desktop thread

LRESULT __cdecl WndProc_Hook(void* self, HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    // Menus, dialogs and dragging icons run inside of messages. The tail call leaves nothing of the mod
    // on the stack, so they do not have to end before it can be unloaded.
    if (message != WM_PAINT) {
        [[clang::musttail]] return WndProc_Original(self, hwnd, message, wParam, lParam);
    }
    Running running;
    if (!IsDesktopThread()) return WndProc_Original(self, hwnd, message, wParam, lParam);
    const HWND previous = g_paintWindow;
    g_paintWindow = hwnd;
    const LRESULT result = WndProc_Original(self, hwnd, message, wParam, lParam);
    g_paintWindow = previous;
    return result;
}

void __cdecl OnPaint_Hook(void* self, HDC hdc) {
    Running running;
    const HWND hwnd = IsDesktopThread() ? g_paintWindow : nullptr;
    if (hdc || !hwnd || !(GetWindowLongW(hwnd, GWL_STYLE) & LVS_OWNERDATA)) {
        OnPaint_Original(self, hdc);
        return;
    }
    if (g_picture.dc && hwnd == g_list && !g_painting) {
        if (Repaint(0)) {
            if (!g_dragThread && !AnySelected()) Forget();
            return;
        }
        Forget();
    }
    if (GetUpdateRgn(hwnd, g_area, FALSE) != ERROR) SetFilter(hwnd);
    OnPaint_Original(self, hdc);
    g_filterThread = 0;
}

// ---------------------------------------------------------------------------------------------

void __cdecl RecomputeLabelSize_Hook(void* self, void* drawState, BYTE* item, int index, HDC hdc, int useItem) {
    Running running;
    const DWORD thread = GetCurrentThreadId();
    const bool filter = g_filterThread == thread;
    // While the band moves, the list asks for the size of every label at every step.
    const bool remember = !filter && g_dragThread == thread && g_bandKnown && !useItem && index >= 0 && index < kMaxIcons;
    // Only touch an item in exactly the expected state: position known, size not.
    if (item && (filter || remember)) {
        const POINT place = *(const POINT*)(item + kPositionOffset);
        short* size = (short*)(item + kLabelSizeOffset);
        if (place.x != 0x7FFFFFFF && place.y != 0x7FFFFFFF && size[2] == kSizeUnknown) {
            if (filter && IsFar(index, place)) {
                size[0] = size[1] = size[2] = size[3] = 0;
                return;
            }
            if (remember) {
                LabelSize& label = g_labels[index];
                if (!label.known) {
                    RecomputeLabelSize_Original(self, drawState, item, index, hdc, useItem);
                    memcpy(label.size, size, sizeof(label.size));
                    label.known = size[2] != kSizeUnknown;
                }
                memcpy(size, label.size, sizeof(label.size));
                return;
            }
        }
    }
    RecomputeLabelSize_Original(self, drawState, item, index, hdc, useItem);
}

HMODULE FindComctl6() {
    HMODULE modules[1024];
    DWORD needed = 0;
    if (!EnumProcessModules(GetCurrentProcess(), modules, sizeof(modules), &needed)) return nullptr;
    for (DWORD i = 0; i < needed / sizeof(HMODULE) && i < 1024; i++) {
        WCHAR path[MAX_PATH];
        if (!GetModuleFileNameW(modules[i], path, MAX_PATH)) continue;
        _wcslwr(path);
        if (wcsstr(path, L"common-controls_6595b64144ccf1df_6.0.") && wcsstr(path, L"\\comctl32.dll")) return modules[i];
    }
    return nullptr;
}

HMODULE LoadComctl6() {
    if (HMODULE module = FindComctl6()) return module;
    WCHAR exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    ACTCTXW ctx = {sizeof(ctx)};
    ctx.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID;
    ctx.lpSource = exe;
    ctx.lpResourceName = MAKEINTRESOURCEW(1);
    HANDLE handle = CreateActCtxW(&ctx);
    ULONG_PTR cookie;
    if (handle != INVALID_HANDLE_VALUE) {
        if (ActivateActCtx(handle, &cookie)) {
            LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            DeactivateActCtx(0, cookie);
        }
        ReleaseActCtx(handle);
    }
    return FindComctl6();
}

// Folder windows can have an explorer.exe of their own. There is no desktop in it.
bool IsShellProcess() {
    DWORD process = 0;
    if (HWND shell = GetShellWindow(); shell && GetWindowThreadProcessId(shell, &process)) {
        return process == GetCurrentProcessId();
    }
    // The shell is starting and has no window yet.
    const PCWSTR line = GetCommandLineW();
    return !StrStrIW(line, L"/factory") && !StrStrIW(line, L"/separate");
}

BOOL Wh_ModInit() {
    if (!IsShellProcess()) return FALSE;
    HMODULE comctl = LoadComctl6();
    if (!comctl) {
        Wh_Log(L"comctl32 v6 not found");
        return FALSE;
    }
    // The internal offsets are only known for the Windows 10 19041 family.
    WCHAR path[MAX_PATH];
    GetModuleFileNameW(comctl, path, MAX_PATH);
    if (!wcsstr(path, L"_6.0.19041.")) {
        Wh_Log(L"Unsupported comctl32: %s", path);
        return FALSE;
    }
    // comctl32.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: void __cdecl CLVMouseManager::OnMouseMove(struct HWND__ *,unsigned __int64,__int64))"},
         &OnMouseMove_Original, OnMouseMove_Hook},
        {{LR"(public: virtual int __cdecl CLVIconView::v_ItemHitTest(int,int,unsigned int *,int *,int *))"},
         &ItemHitTest_Original, ItemHitTest_Hook},
        {{LR"(public: virtual void __cdecl CLVView::v_RecomputeLabelSize(class CLVDrawState *,struct _LISTITEM *,int,struct HDC__ *,int))"},
         &RecomputeLabelSize_Original, RecomputeLabelSize_Hook},
        {{LR"(public: void __cdecl CLVSelectionManager::DragSelect(int,int))"},
         &DragSelect_Original, DragSelect_Hook},
        {{LR"(public: __int64 __cdecl CListView::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
         &WndProc_Original, WndProc_Hook},
        {{LR"(public: void __cdecl CLVDrawManager::OnPaint(struct HDC__ *))"},
         &OnPaint_Original, OnPaint_Hook},
        {{LR"(public: int __cdecl CLVDrawItemManager::DrawItem(struct LVDRAWITEM *))"},
         &DrawItem_Original, DrawItem_Hook},
    };
    if (!WindhawkUtils::HookSymbols(comctl, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed");
        return FALSE;
    }
    if (!WindhawkUtils::SetFunctionHook(InvalidateRect, InvalidateRect_Hook, &InvalidateRect_Original)) {
        Wh_Log(L"InvalidateRect hook failed");
        return FALSE;
    }
    g_area = CreateRectRgn(0, 0, 0, 0);
    return g_area != nullptr;
}

void Wh_ModUninit() {
    while (g_running > 0) Sleep(10);
    Forget();
    DeleteObject(g_area);
}
