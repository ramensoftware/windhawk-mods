// ==WindhawkMod==
// @id              zone-snap
// @name            Zone Snap
// @description     Drag a window onto a zone of a configurable layout and it snaps there, FancyZones style.
// @version         0.1.2
// @author          Haddy18
// @github          https://github.com/Haddy18
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -ldwmapi
// ==/WindhawkMod==

// Released under the MIT license.
//
// The tool mod launcher at the end of this file is the snippet published in
// Windhawk's wiki (MIT licensed):
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

// ==WindhawkModReadme==
/*
# Zone Snap

![Dragging a window into a zone](https://raw.githubusercontent.com/Haddy18/windhawk-zone-snap/main/docs/zone-snap.gif)

A small replacement for the part of PowerToys' **FancyZones** that matters:
windows snap into zones when you drop them there.

## How it works

The mod runs in a process of its own, with no code inside Explorer and no
hooks: it watches the system's global `EVENT_SYSTEM_MOVESIZESTART` /
`EVENT_SYSTEM_MOVESIZEEND` events (the same ones FancyZones uses), paints a
translucent overlay of the active layout with its own layered window, and on
drop moves the window into the zone under the cursor. Windhawk starts one
small process for it; there is no service, no tray icon and no extra install,
and turning the mod off ends it.

## Layouts

The `Layouts` setting is a list separated by `;` (the first one is the
default), and every entry is an optional `[name]` plus a spec:

| Spec | Zones |
| --- | --- |
| `grid:3x2` | 3 columns × 2 rows, all equal |
| `cols:50,50` | two equal columns, full height |
| `cols:33,34,33` | three columns, custom widths (weights, normalized) |
| `cols:2` | two equal columns (a single number is a count) |
| `rows:70,30` | two rows, custom heights |
| `cols:60,40 rows` | not supported, use `grid:` or one axis |

Zones are numbered left to right, top to bottom; that order is the index the
hotkeys use.

Example:

```
[2x2] grid:2x2; [Editor] cols:70,30; [Three] cols:33,34,33
```

## Hotkeys (optional)

Registered by the mod's own process, so they work on the focused window of
any app. The digits are the **numpad** ones, with NumLock on: a global
`Ctrl+Alt+<top-row digit>` would take AltGr+digit away from every app on the
layouts where AltGr arrives as Ctrl+Alt (German, French, Polish, …).

- `Ctrl+Alt+Numpad 1` … `9`: move the focused window to zone 1…9 of the
  active layout.
- `Ctrl+Alt+Left` / `Ctrl+Alt+Right`: previous / next layout. The choice is
  remembered.

## Similar mods

- **Tiling Helper** tiles every window of a monitor with one Master+Stack
  layout, using hotkeys, and retiles them as they come and go. Zone Snap has
  no continuous management: its point is the drag, the overlay of the zones
  while the window moves and the drop deciding where it lands. Its hotkeys are
  a shortcut on top, not the way the mod is used.
- **Snap Commander** moves the active window to halves and corners with
  hotkeys. That overlaps with Zone Snap's hotkeys only; it has no layouts and
  no overlay while dragging.
- **Slick Window Arrangement** snaps a window to screen edges and to the edges
  of other windows; it has no layouts and no zone overlay.
- **MultiWM** manages windows continuously and per virtual desktop; Zone Snap
  only acts on the window you are dropping.

## Settings

- **Gap** / **Outer gap**: pixels between zones and between zones and the
  monitor's work area.
- **Opacity** / **Color** / **Highlight color**: the overlay.
- **When to snap**: `always`, `only while Shift is held` (a normal drag moves the
  window freely) or `except while Shift is held`. Shift can be pressed or
  released in the middle of a drag and the zones follow.
- **Excluded apps**: comma-separated process names (`Taskmgr.exe, devenv.exe`).

## What it does not do (yet)

Compared to FancyZones: no visual layout editor (layouts are text), no custom
canvas, no spanning a window across two zones, no per-monitor layout memory
(one layout is active at a time, for every monitor), no "restore the original
size when dragged out", no zone numbers drawn on the overlay, and a window is
never snapped while it is being *resized* (that gesture is ignored).

A window of an app running as administrator is not moved: the mod has the
rights of the current user, exactly like FancyZones.

Windows Snap is left alone: dragging a window to the top edge still maximises
it, and if that changes the window size mid-drag the mod cancels its overlay.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- layouts: "[2x2] grid:2x2; [TwoColumns] cols:50,50; [Three] cols:33,34,33"
  $name: Layouts
  $description: Layouts separated by ';'. Each one is an optional [name] plus grid:RxC, cols:w1,w2,... or rows:h1,h2,...
- gap: 8
  $name: Gap between zones (px)
  $description: Empty space between two neighbouring zones.
- outerGap: 8
  $name: Outer gap (px)
  $description: Empty space between the zones and the edges of the monitor work area.
- opacity: 35
  $name: Overlay opacity (0-100)
  $description: How strongly the zones are painted while a window is dragged. 0 is invisible, 100 is solid.
- color: "#4f9cf0"
  $name: Overlay color
  $description: Fill color of the zones, as #RRGGBB.
- highlightColor: "#bcdcff"
  $name: Highlight color
  $description: Fill color of the zone under the cursor, as #RRGGBB.
- dragToZone: true
  $name: Snap on drop
  $description: Show the overlay while moving a window and snap it into the zone under the cursor when released.
- activation: always
  $name: When to snap
  $description: With 'Only while Shift is held', a normal drag moves the window freely and the zones appear when you press Shift. With 'Except while Shift is held' it is the other way round.
  $options:
    - always: Always
    - hold-shift: Only while Shift is held
    - skip-shift: Except while Shift is held
- hotkeys: true
  $name: Enable hotkeys
  $description: Ctrl+Alt+Numpad 1..9 (NumLock on) moves the focused window to a zone, Ctrl+Alt+Left/Right switches layout.
- excludedApps: ""
  $name: Excluded apps
  $description: Process names (Taskmgr.exe, devenv.exe) that are never snapped, comma separated.
*/
// ==/WindhawkModSettings==

#define NOMINMAX 1

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_api.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <string>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum class Activation {
    Always,
    HoldShift,
    SkipShift,
};

struct Settings {
    std::wstring layouts = L"[2x2] grid:2x2";
    int gap = 8;
    int outerGap = 8;
    int opacity = 35;
    COLORREF color = RGB(0x4f, 0x9c, 0xf0);
    COLORREF highlight = RGB(0xbc, 0xdc, 0xff);
    bool dragToZone = true;
    Activation activation = Activation::Always;
    bool hotkeys = true;
    std::vector<std::wstring> excluded;
};

Settings g_settings;

std::wstring GetStringSetting(PCWSTR name) {
    // Wh_GetStringSetting always returns a string, never NULL.
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

std::wstring Trim(const std::wstring& s) {
    size_t begin = s.find_first_not_of(L" \t\r\n");
    if (begin == std::wstring::npos)
        return L"";
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(begin, end - begin + 1);
}

std::wstring ToLower(std::wstring s) {
    for (wchar_t& c : s)
        c = (wchar_t)towlower(c);
    return s;
}

// Splits on any of the given separators.
std::vector<std::wstring> Split(const std::wstring& s,
                                const wchar_t* separators) {
    std::vector<std::wstring> parts;
    std::wstring current;
    for (wchar_t c : s) {
        if (wcschr(separators, c)) {
            std::wstring t = Trim(current);
            if (!t.empty())
                parts.push_back(t);
            current.clear();
        } else {
            current += c;
        }
    }
    std::wstring t = Trim(current);
    if (!t.empty())
        parts.push_back(t);
    return parts;
}

bool ParseColor(const std::wstring& text, COLORREF* out) {
    std::wstring s = Trim(text);
    if (s.size() != 7 || s[0] != L'#')
        return false;
    for (size_t i = 1; i < s.size(); i++) {
        if (!iswxdigit(s[i]))
            return false;
    }
    unsigned long value = wcstoul(s.c_str() + 1, nullptr, 16);
    *out = RGB((BYTE)((value >> 16) & 0xff), (BYTE)((value >> 8) & 0xff),
               (BYTE)(value & 0xff));
    return true;
}

void LoadSettings() {
    Settings s;
    std::wstring layouts = GetStringSetting(L"layouts");
    if (!Trim(layouts).empty())
        s.layouts = layouts;

    s.gap = std::clamp(Wh_GetIntSetting(L"gap"), 0, 200);
    s.outerGap = std::clamp(Wh_GetIntSetting(L"outerGap"), 0, 200);
    s.opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 0, 100);

    COLORREF c = s.color;
    if (ParseColor(GetStringSetting(L"color"), &c))
        s.color = c;
    COLORREF h = s.highlight;
    if (ParseColor(GetStringSetting(L"highlightColor"), &h))
        s.highlight = h;

    s.dragToZone = Wh_GetIntSetting(L"dragToZone") != 0;

    std::wstring activation = ToLower(Trim(GetStringSetting(L"activation")));
    if (activation == L"hold-shift")
        s.activation = Activation::HoldShift;
    else if (activation == L"skip-shift")
        s.activation = Activation::SkipShift;

    s.hotkeys = Wh_GetIntSetting(L"hotkeys") != 0;

    for (const std::wstring& name : Split(GetStringSetting(L"excludedApps"), L",;\r\n"))
        s.excluded.push_back(name);

    g_settings = s;
}

// ---------------------------------------------------------------------------
// Layouts
// ---------------------------------------------------------------------------

struct Layout {
    std::wstring name;
    std::vector<double> cols;  // normalized widths, left to right
    std::vector<double> rows;  // normalized heights, top to bottom
};

std::vector<Layout> g_layouts;
int g_activeLayout = 0;

bool ParseWeights(const std::wstring& text, std::vector<double>* out) {
    out->clear();
    for (const std::wstring& token : Split(text, L",")) {
        wchar_t* end = nullptr;
        double value = wcstod(token.c_str(), &end);
        if (value <= 0 || (end && *end != L'\0'))
            return false;
        out->push_back(value);
    }
    if (out->empty())
        return false;

    // A single number means "this many equal parts".
    if (out->size() == 1) {
        double count = (*out)[0];
        if (count < 1 || count > 10 || count != (double)(int)count)
            return false;
        out->assign((size_t)count, 1.0);
    }

    double sum = 0;
    for (double v : *out)
        sum += v;
    if (sum <= 0)
        return false;
    for (double& v : *out)
        v /= sum;
    return true;
}

bool ParseLayoutSpec(std::wstring spec, Layout* layout) {
    spec = Trim(spec);
    if (spec.empty())
        return false;

    if (spec[0] == L'[') {
        size_t close = spec.find(L']');
        if (close == std::wstring::npos)
            return false;
        layout->name = Trim(spec.substr(1, close - 1));
        spec = Trim(spec.substr(close + 1));
    }

    std::wstring lower = ToLower(spec);
    if (lower.rfind(L"grid:", 0) == 0) {
        std::wstring body = lower.substr(5);
        size_t x = body.find(L'x');
        if (x == std::wstring::npos)
            return false;
        int cols = _wtoi(body.substr(0, x).c_str());
        int rows = _wtoi(body.substr(x + 1).c_str());
        if (cols < 1 || cols > 10 || rows < 1 || rows > 10)
            return false;
        layout->cols.assign((size_t)cols, 1.0 / cols);
        layout->rows.assign((size_t)rows, 1.0 / rows);
    } else if (lower.rfind(L"cols:", 0) == 0) {
        if (!ParseWeights(lower.substr(5), &layout->cols))
            return false;
        layout->rows.assign(1, 1.0);
    } else if (lower.rfind(L"rows:", 0) == 0) {
        if (!ParseWeights(lower.substr(5), &layout->rows))
            return false;
        layout->cols.assign(1, 1.0);
    } else {
        return false;
    }

    if (layout->name.empty()) {
        if (lower.rfind(L"grid:", 0) == 0) {
            layout->name = lower.substr(5);
        } else {
            layout->name = lower.substr(0, 4) + L" " + spec.substr(5);
        }
    }
    return true;
}

void LoadLayouts() {
    g_layouts.clear();
    for (const std::wstring& spec : Split(g_settings.layouts, L";\r\n")) {
        Layout layout;
        if (ParseLayoutSpec(spec, &layout))
            g_layouts.push_back(layout);
        else
            Wh_Log(L"invalid layout: %s", spec.c_str());
    }
    if (g_layouts.empty()) {
        Layout fallback;
        fallback.name = L"2x2";
        fallback.cols.assign(2, 0.5);
        fallback.rows.assign(2, 0.5);
        g_layouts.push_back(fallback);
        Wh_Log(L"no valid layout, using 2x2");
    }

    int saved = Wh_GetIntValue(L"activeLayout", 0);
    if (saved < 0 || saved >= (int)g_layouts.size())
        saved = 0;
    g_activeLayout = saved;
}

const Layout& ActiveLayout() {
    if (g_activeLayout < 0 || g_activeLayout >= (int)g_layouts.size())
        g_activeLayout = 0;
    return g_layouts[g_activeLayout];
}

std::vector<RECT> ComputeZones(const Layout& layout, const RECT& workArea) {
    std::vector<RECT> zones;
    RECT area = workArea;
    int outer = g_settings.outerGap;
    area.left += outer;
    area.top += outer;
    area.right -= outer;
    area.bottom -= outer;
    if (area.right - area.left < 80 || area.bottom - area.top < 80)
        return zones;

    int width = area.right - area.left;
    int height = area.bottom - area.top;

    std::vector<int> xs;
    xs.push_back(area.left);
    double acc = 0;
    for (size_t i = 0; i < layout.cols.size(); i++) {
        acc += layout.cols[i];
        int x = (i + 1 == layout.cols.size())
                    ? area.right
                    : area.left + (int)lround(width * acc);
        xs.push_back(x);
    }

    std::vector<int> ys;
    ys.push_back(area.top);
    acc = 0;
    for (size_t i = 0; i < layout.rows.size(); i++) {
        acc += layout.rows[i];
        int y = (i + 1 == layout.rows.size())
                    ? area.bottom
                    : area.top + (int)lround(height * acc);
        ys.push_back(y);
    }

    int half = g_settings.gap / 2;
    for (size_t r = 0; r + 1 < ys.size(); r++) {
        for (size_t c = 0; c + 1 < xs.size(); c++) {
            RECT zone;
            zone.left = xs[c] + (c == 0 ? 0 : half);
            zone.top = ys[r] + (r == 0 ? 0 : half);
            zone.right = xs[c + 1] - (c + 1 == layout.cols.size() ? 0 : half);
            zone.bottom = ys[r + 1] - (r + 1 == layout.rows.size() ? 0 : half);
            if (zone.right - zone.left > 40 && zone.bottom - zone.top > 40)
                zones.push_back(zone);
        }
    }
    return zones;
}

// ---------------------------------------------------------------------------
// Overlay
// ---------------------------------------------------------------------------

inline uint32_t Premultiplied(COLORREF color, int alpha) {
    int r = GetRValue(color) * alpha / 255;
    int g = GetGValue(color) * alpha / 255;
    int b = GetBValue(color) * alpha / 255;
    return ((uint32_t)alpha << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) |
           (uint32_t)b;
}

class Overlay {
   public:
    bool EnsureWindow() {
        if (hwnd_ && !IsWindow(hwnd_))
            hwnd_ = nullptr;  // the window is gone: build a new one
        if (hwnd_)
            return true;
        WNDCLASSEXW wc = {sizeof(wc)};
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"ZoneSnap_Overlay";
        RegisterClassExW(&wc);  // ok if it already exists
        hwnd_ = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            L"ZoneSnap_Overlay", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
            wc.hInstance, nullptr);
        if (!hwnd_)
            Wh_Log(L"overlay window failed: %d", (int)GetLastError());
        return hwnd_ != nullptr;
    }

    HWND Hwnd() const { return hwnd_; }

    bool Visible() const { return hwnd_ && IsWindowVisible(hwnd_); }

    void Show(const RECT& target,
              const std::vector<RECT>& zones,
              int hot) {
        int width = target.right - target.left;
        int height = target.bottom - target.top;
        if (width <= 0 || height <= 0)
            return;
        // A display mode change can leave a layered window unusable (the
        // system asks for layered windows to be re-created when it happens).
        // If the update fails, build a fresh window and surface once.
        for (int attempt = 0; attempt < 2; attempt++) {
            if (!EnsureWindow())
                return;
            if (!EnsureSurface(width, height))
                return;

            memset(bits_, 0, (size_t)width * height * 4);

            int alpha = g_settings.opacity * 255 / 100;
            int hotAlpha = std::min(255, alpha + 45);
            uint32_t fill = Premultiplied(g_settings.color, alpha);
            uint32_t hotFill = Premultiplied(g_settings.highlight, hotAlpha);
            uint32_t border = Premultiplied(g_settings.highlight,
                                            std::min(255, alpha + 70));

            for (size_t i = 0; i < zones.size(); i++) {
                RECT r = zones[i];
                OffsetRect(&r, -target.left, -target.top);
                Fill(r, (int)i == hot ? hotFill : fill);
                Frame(r, 1, border);
            }

            POINT dst = {target.left, target.top};
            POINT src = {0, 0};
            SIZE size = {width, height};
            BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            if (UpdateLayeredWindow(hwnd_, nullptr, &dst, &size, dc_, &src, 0,
                                    &blend, ULW_ALPHA)) {
                SetWindowPos(hwnd_, HWND_TOPMOST, target.left, target.top,
                             width, height,
                             SWP_NOACTIVATE | SWP_SHOWWINDOW);
                return;
            }
            Wh_Log(L"UpdateLayeredWindow failed: %d", (int)GetLastError());
            Reset();
        }
    }

    void Hide() {
        if (hwnd_)
            ShowWindow(hwnd_, SW_HIDE);
        // The mod sits idle most of the time; a full-monitor surface is tens
        // of megabytes, and EnsureSurface builds it again on the next drag.
        DestroySurface();
    }

    // Drops the window and its surface; EnsureWindow builds them again.
    void Reset() {
        DestroySurface();
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
    }

   private:
    bool EnsureSurface(int width, int height) {
        if (bits_ && width == width_ && height == height_)
            return true;
        DestroySurface();
        HDC screen = GetDC(nullptr);
        dc_ = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!dc_)
            return false;
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = width;
        bi.bmiHeader.biHeight = -height;  // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        bmp_ = CreateDIBSection(dc_, &bi, DIB_RGB_COLORS, &bits_, nullptr, 0);
        if (!bmp_ || !bits_) {
            DestroySurface();
            return false;
        }
        old_ = SelectObject(dc_, bmp_);
        width_ = width;
        height_ = height;
        return true;
    }

    void DestroySurface() {
        // The bitmap has to leave the DC before it can be deleted, or the GDI
        // object stays alive: this runs on every drag now.
        if (dc_ && old_) {
            SelectObject(dc_, old_);
            old_ = nullptr;
        }
        if (bmp_) {
            DeleteObject(bmp_);
            bmp_ = nullptr;
        }
        if (dc_) {
            DeleteDC(dc_);
            dc_ = nullptr;
        }
        bits_ = nullptr;
        width_ = height_ = 0;
    }

    void Fill(RECT r, uint32_t color) {
        if (!bits_)
            return;
        r.left = std::max<LONG>(0, r.left);
        r.top = std::max<LONG>(0, r.top);
        r.right = std::min<LONG>(width_, r.right);
        r.bottom = std::min<LONG>(height_, r.bottom);
        uint32_t* pixels = (uint32_t*)bits_;
        for (LONG y = r.top; y < r.bottom; y++) {
            uint32_t* row = pixels + (size_t)y * width_;
            for (LONG x = r.left; x < r.right; x++)
                row[x] = color;
        }
    }

    void Frame(RECT r, int thickness, uint32_t color) {
        RECT top = {r.left, r.top, r.right, r.top + thickness};
        RECT bottom = {r.left, r.bottom - thickness, r.right, r.bottom};
        RECT left = {r.left, r.top, r.left + thickness, r.bottom};
        RECT right = {r.right - thickness, r.top, r.right, r.bottom};
        Fill(top, color);
        Fill(bottom, color);
        Fill(left, color);
        Fill(right, color);
    }

    HWND hwnd_ = nullptr;
    HDC dc_ = nullptr;
    HBITMAP bmp_ = nullptr;
    HGDIOBJ old_ = nullptr;  // the DC's original bitmap, put back on destroy
    void* bits_ = nullptr;
    int width_ = 0;
    int height_ = 0;
};

Overlay g_overlay;

// ---------------------------------------------------------------------------
// Drag handling
// ---------------------------------------------------------------------------

const UINT kTimerDrag = 1;
const UINT kMsgPlace = WM_APP + 1;
const UINT kMsgReload = WM_APP + 2;
const UINT kMsgDisplayChange = WM_APP + 3;

struct DragState {
    bool active = false;
    bool canceled = false;
    HWND hwnd = nullptr;
    RECT startRect = {};
    // The monitor the size baseline belongs to: a DPI change on another
    // monitor resizes the window without it being a resize.
    HMONITOR startMonitor = nullptr;
    RECT monitorRect = {};
    RECT workRect = {};
    std::vector<RECT> zones;
    int hot = -1;
    bool moved = false;
};

DragState g_drag;
// Pending placement, handled on the worker thread (both sides of kMsgPlace run
// there, so nothing has to be allocated or freed).
HWND g_pendingHwnd = nullptr;
RECT g_pendingZone = {};
HWND g_msgWindow = nullptr;
HWND g_displayWatcher = nullptr;
HWINEVENTHOOK g_eventHook = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_workerThread = nullptr;

bool IsExcluded(HWND hwnd) {
    if (g_settings.excluded.empty())
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid)
        return false;
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process)
        return false;
    WCHAR path[MAX_PATH];
    DWORD size = MAX_PATH;
    bool excluded = false;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        const WCHAR* base = wcsrchr(path, L'\\');
        base = base ? base + 1 : path;
        for (const std::wstring& name : g_settings.excluded) {
            if (_wcsicmp(base, name.c_str()) == 0) {
                excluded = true;
                break;
            }
        }
    }
    CloseHandle(process);
    return excluded;
}

int ZoneAtPoint(const std::vector<RECT>& zones, POINT pt) {
    for (size_t i = 0; i < zones.size(); i++) {
        if (PtInRect(&zones[i], pt))
            return (int)i;
    }
    return -1;
}

// Windows positions a snapped window so that its visible frame (the DWM
// extended frame bounds) touches the edge of the zone: the invisible resize
// borders of a normal window hang outside it. Setting the window rect itself to
// the zone leaves those invisible borders inside and shows up as padding, so
// expand the target by the current invisible borders instead.
RECT WindowRectForVisibleBounds(HWND hwnd, RECT bounds) {
    RECT windowRect;
    RECT frameBounds;
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                     &frameBounds, sizeof(frameBounds))) ||
        !GetWindowRect(hwnd, &windowRect))
        return bounds;
    bounds.left -= frameBounds.left - windowRect.left;
    bounds.top -= frameBounds.top - windowRect.top;
    bounds.right += windowRect.right - frameBounds.right;
    bounds.bottom += windowRect.bottom - frameBounds.bottom;
    return bounds;
}

void PlaceWindow(HWND hwnd, const RECT& zone) {
    if (!IsWindow(hwnd))
        return;
    // Async on purpose: a hung window must not stall the mod's worker thread,
    // which also owns the overlay and the hotkeys.
    if (IsZoomed(hwnd))
        ShowWindowAsync(hwnd, SW_RESTORE);
    const RECT target = WindowRectForVisibleBounds(hwnd, zone);
    SetWindowPos(hwnd, nullptr, target.left, target.top,
                 target.right - target.left, target.bottom - target.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                     SWP_ASYNCWINDOWPOS);
}

void UpdateOverlay(POINT cursor) {
    HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONULL);
    if (!monitor)
        return;
    MONITORINFO info = {sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info))
        return;

    bool recomputed = false;
    if (!EqualRect(&info.rcMonitor, &g_drag.monitorRect) ||
        !EqualRect(&info.rcWork, &g_drag.workRect) || g_drag.zones.empty()) {
        g_drag.monitorRect = info.rcMonitor;
        g_drag.workRect = info.rcWork;
        g_drag.zones = ComputeZones(ActiveLayout(), info.rcWork);
        g_drag.hot = -1;
        recomputed = true;
    }

    // A drag that starts in a gap or in the outer margin has to paint the
    // zones too, not wait for the cursor to enter one.
    int hot = ZoneAtPoint(g_drag.zones, cursor);
    if (hot == g_drag.hot && !recomputed)
        return;
    g_drag.hot = hot;
    g_overlay.Show(g_drag.monitorRect, g_drag.zones, hot);
}

// Whether the zones are wanted right now. Read once per tick and again on the
// drop, so pressing or releasing Shift mid-drag takes effect immediately.
bool WantsSnap() {
    switch (g_settings.activation) {
        case Activation::HoldShift:
            return (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
        case Activation::SkipShift:
            return (GetAsyncKeyState(VK_SHIFT) & 0x8000) == 0;
        case Activation::Always:
        default:
            return true;
    }
}

void EndDrag(bool snap) {
    KillTimer(g_msgWindow, kTimerDrag);
    g_overlay.Hide();
    if (snap && g_drag.active && !g_drag.canceled && g_drag.hot >= 0 &&
        g_drag.hot < (int)g_drag.zones.size() && IsWindow(g_drag.hwnd)) {
        g_pendingHwnd = g_drag.hwnd;
        g_pendingZone = g_drag.zones[g_drag.hot];
        // Let the shell finish its own move handling before we touch the
        // window, otherwise the drop can overwrite our position.
        PostMessageW(g_msgWindow, kMsgPlace, 0, 0);
    }
    g_drag = DragState();
}

void LogIgnoredDrag(HWND hwnd, PCWSTR reason) {
    wchar_t cls[128] = L"";
    if (hwnd)
        GetClassNameW(hwnd, cls, 128);
    Wh_Log(L"drag ignored (%s): class=%s hwnd=%p", reason,
           cls[0] ? cls : L"?", hwnd);
}

bool IsSnappable(HWND hwnd) {
    if (!hwnd)
        return false;
    if (!IsWindowVisible(hwnd)) {
        LogIgnoredDrag(hwnd, L"not visible");
        return false;
    }
    if (hwnd == g_overlay.Hwnd() || hwnd == g_msgWindow ||
        hwnd == g_displayWatcher)
        return false;
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        LogIgnoredDrag(hwnd, L"not a top-level window");
        return false;
    }
    LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if (!(style & WS_VISIBLE) || (style & WS_CHILD)) {
        LogIgnoredDrag(hwnd, L"hidden or child style");
        return false;
    }
    if (GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) {
        LogIgnoredDrag(hwnd, L"tool window");
        return false;
    }
    if (IsZoomed(hwnd)) {
        LogIgnoredDrag(hwnd, L"maximized");
        return false;
    }
    if (IsExcluded(hwnd)) {
        LogIgnoredDrag(hwnd, L"excluded app");
        return false;
    }

    // Skip windows that fill the monitor: fullscreen apps and games.
    RECT rect;
    if (!GetWindowRect(hwnd, &rect))
        return false;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {sizeof(info)};
    if (GetMonitorInfoW(monitor, &info) && EqualRect(&rect, &info.rcMonitor)) {
        LogIgnoredDrag(hwnd, L"fills the monitor");
        return false;
    }

    return true;
}

void OnMoveStart(HWND hwnd) {
    if (!g_settings.dragToZone)
        return;
    if (g_layouts.empty())
        return;
    if (!IsSnappable(hwnd))
        return;

    if (!GetWindowRect(hwnd, &g_drag.startRect))
        return;
    g_drag.startMonitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);

    g_drag.active = true;
    g_drag.canceled = false;
    g_drag.hwnd = hwnd;
    g_drag.hot = -1;
    g_drag.moved = false;
    g_drag.zones.clear();
    g_drag.monitorRect = RECT{};
    g_drag.workRect = RECT{};
    SetTimer(g_msgWindow, kTimerDrag, 30, nullptr);
}

void OnMoveEnd(HWND hwnd) {
    if (!g_drag.active || hwnd != g_drag.hwnd)
        return;
    EndDrag(WantsSnap());
}

void OnTick() {
    if (!g_drag.active) {
        KillTimer(g_msgWindow, kTimerDrag);
        return;
    }
    if (!IsWindow(g_drag.hwnd)) {
        EndDrag(false);
        return;
    }
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        g_drag.canceled = true;
        EndDrag(false);
        return;
    }

    RECT rect;
    if (GetWindowRect(g_drag.hwnd, &rect)) {
        if (rect.left != g_drag.startRect.left ||
            rect.top != g_drag.startRect.top)
            g_drag.moved = true;
        bool resized =
            rect.right - rect.left != g_drag.startRect.right - g_drag.startRect.left ||
            rect.bottom - rect.top != g_drag.startRect.bottom - g_drag.startRect.top;
        if (resized) {
            // Crossed to a monitor with another scale factor: Windows resizes
            // the window for the new DPI mid-drag, so the baseline follows
            // instead of the drag being treated as a resize.
            HMONITOR monitor =
                MonitorFromWindow(g_drag.hwnd, MONITOR_DEFAULTTONEAREST);
            if (monitor == g_drag.startMonitor) {
                // Being resized instead of moved: leave it alone.
                EndDrag(false);
                return;
            }
            g_drag.startMonitor = monitor;
            g_drag.startRect = rect;
        }
    }

    if (!WantsSnap()) {
        // Shift (or its release) switched the zones off mid-drag.
        if (g_overlay.Visible()) {
            g_overlay.Hide();
            g_drag.hot = -1;
        }
        return;
    }

    // A child window (or an MDI document) can have its own move loop while
    // the top-level window stays put: the zones only appear once the
    // top-level window has really moved.
    if (!g_drag.moved)
        return;

    POINT cursor;
    if (GetCursorPos(&cursor))
        UpdateOverlay(cursor);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG,
                           DWORD, DWORD) {
    if (event != EVENT_SYSTEM_MOVESIZESTART &&
        event != EVENT_SYSTEM_MOVESIZEEND)
        return;
    if (!hwnd)
        return;
    // Do not drop the event on idObject/idChild or on a child handle: File
    // Explorer's Windows 11 frame can report a child window (or a non-window
    // object) for the move; normalize to the top-level window instead.
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (root)
        hwnd = root;
    if (event == EVENT_SYSTEM_MOVESIZESTART)
        OnMoveStart(hwnd);
    else
        OnMoveEnd(hwnd);
}

// ---------------------------------------------------------------------------
// Hotkeys
// ---------------------------------------------------------------------------

void UnregisterHotkeys() {
    if (!g_msgWindow)
        return;
    UnregisterHotKey(g_msgWindow, 1);
    UnregisterHotKey(g_msgWindow, 2);
    for (int i = 0; i < 9; i++)
        UnregisterHotKey(g_msgWindow, 100 + i);
}

void RegisterHotkeys() {
    UnregisterHotkeys();
    if (!g_settings.hotkeys)
        return;
    for (int i = 0; i < 9; i++) {
        if (!RegisterHotKey(g_msgWindow, 100 + i, MOD_CONTROL | MOD_ALT,
                            VK_NUMPAD1 + i)) {
            Wh_Log(L"hotkey for zone %d not available", i + 1);
        }
    }
    if (!RegisterHotKey(g_msgWindow, 1, MOD_CONTROL | MOD_ALT, VK_LEFT))
        Wh_Log(L"hotkey for the previous layout not available");
    if (!RegisterHotKey(g_msgWindow, 2, MOD_CONTROL | MOD_ALT, VK_RIGHT))
        Wh_Log(L"hotkey for the next layout not available");
}

void SnapForegroundWindow(int zoneIndex) {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || IsZoomed(hwnd) || IsExcluded(hwnd))
        return;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info = {sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info))
        return;
    std::vector<RECT> zones = ComputeZones(ActiveLayout(), info.rcWork);
    if (zoneIndex < 0 || zoneIndex >= (int)zones.size())
        return;
    PlaceWindow(hwnd, zones[zoneIndex]);
}

void CycleLayout(int delta) {
    if (g_layouts.size() < 2)
        return;
    int count = (int)g_layouts.size();
    g_activeLayout = ((g_activeLayout + delta) % count + count) % count;
    Wh_SetIntValue(L"activeLayout", g_activeLayout);
    Wh_Log(L"active layout: %s", g_layouts[g_activeLayout].name.c_str());
}

void InstallEventHook() {
    if (g_eventHook) {
        UnhookWinEvent(g_eventHook);
        g_eventHook = nullptr;
    }
    // WINEVENT_SKIPOWNPROCESS: the mod runs in its own process, so there is
    // nothing of ours worth snapping. Explorer's windows are another process
    // and still come through.
    g_eventHook = SetWinEventHook(
        EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!g_eventHook)
        Wh_Log(L"SetWinEventHook failed: %d", (int)GetLastError());
}

// A hidden top-level window, because WM_DISPLAYCHANGE is broadcast to
// top-level windows only (the message-only window never receives it). After a
// resolution, DPI or work-area change everything cached from the old mode is
// dropped: the drag, the monitor geometry, the layered overlay window and the
// event hook itself.
LRESULT CALLBACK DisplayProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DISPLAYCHANGE ||
        (msg == WM_SETTINGCHANGE && wParam == SPI_SETWORKAREA) ||
        msg == WM_DPICHANGED) {
        if (g_msgWindow)
            PostMessageW(g_msgWindow, kMsgDisplayChange, 0, 0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void CreateDisplayWatcher() {
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = DisplayProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"ZoneSnap_DisplayWatcher";
    RegisterClassExW(&wc);  // ok if it already exists
    g_displayWatcher = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!g_displayWatcher)
        Wh_Log(L"display watcher failed: %d", (int)GetLastError());
}

void OnDisplayChange() {
    Wh_Log(L"display change: resetting");
    EndDrag(false);
    g_pendingHwnd = nullptr;
    // A layered window can stop painting after a mode change, and the hook can
    // stop delivering events: rebuild both instead of waiting for a restart.
    g_overlay.Reset();
    InstallEventHook();
}

LRESULT CALLBACK MsgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            if (wParam == kTimerDrag)
                OnTick();
            return 0;
        case WM_HOTKEY: {
            int id = (int)wParam;
            if (id >= 100 && id < 109) {
                SnapForegroundWindow(id - 100);
            } else if (id == 1) {
                CycleLayout(-1);
            } else if (id == 2) {
                CycleLayout(1);
            }
            return 0;
        }
        case kMsgPlace:
            if (g_pendingHwnd) {
                PlaceWindow(g_pendingHwnd, g_pendingZone);
                g_pendingHwnd = nullptr;
            }
            return 0;
        case kMsgReload:
            // Settings are reloaded here, on the thread that reads them, so a
            // save can never free a vector while a drag is iterating it.
            LoadSettings();
            LoadLayouts();
            RegisterHotkeys();
            return 0;
        case kMsgDisplayChange:
            OnDisplayChange();
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

DWORD WINAPI WorkerThread(LPVOID) {
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = MsgProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"ZoneSnap_Message";
    RegisterClassExW(&wc);
    g_msgWindow = CreateWindowExW(0, L"ZoneSnap_Message", L"Zone Snap", 0, 0, 0,
                                  0, 0, HWND_MESSAGE, nullptr, wc.hInstance,
                                  nullptr);
    if (!g_msgWindow) {
        Wh_Log(L"could not create the message window");
        return 1;
    }

    CreateDisplayWatcher();
    InstallEventHook();
    RegisterHotkeys();

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_eventHook) {
        UnhookWinEvent(g_eventHook);
        g_eventHook = nullptr;
    }
    if (g_displayWatcher) {
        DestroyWindow(g_displayWatcher);
        g_displayWatcher = nullptr;
    }
    UnregisterHotkeys();
    g_overlay.Reset();
    return 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Zone Snap %s", WH_MOD_VERSION);
    LoadSettings();
    LoadLayouts();

    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0,
                                  &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %d", (int)GetLastError());
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    if (g_workerThreadId)
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
    // The worker owns every window and hook, so it has to be gone before
    // the DLL can be unloaded.
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
}

void WhTool_ModSettingsChanged() {
    // Only the message: the reload itself happens on the worker thread, which
    // is the one reading the settings, the layouts and the hotkeys.
    if (g_msgWindow)
        PostMessageW(g_msgWindow, kMsgReload, 0, 0);
}

// ---------------------------------------------------------------------------
// Tool mod launcher
//
// The mod does not hook anything and only uses public APIs, so it must not run
// inside explorer.exe. This is the snippet from Windhawk's wiki, pasted as is:
// it starts a dedicated windhawk.exe for the mod, where the WhTool_* callbacks
// above run.
//
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
// ---------------------------------------------------------------------------

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
