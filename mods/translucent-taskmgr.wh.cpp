// ==WindhawkMod==
// @id              translucent-taskmgr
// @name            Translucent Task Manager
// @description     Acrylic Task Manager: translucent DirectUI/GDI pages with XAML-quality text
// @version         1.0
// @author          Andrey Gritsay
// @github          https://github.com/Andreigr0
// @homepage        https://github.com/Andreigr0/translucent-taskmgr
// @include         taskmgr.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -ladvapi32 -ldwmapi -ldwrite -ld2d1 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Gives the whole Task Manager window an acrylic backdrop, including the pages drawn with GDI
(Processes, Performance, App history, Startup apps, Users, Details, Services).

![Processes, light](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/main/screenshots/light-processes.png)
![Performance, dark](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/main/screenshots/dark-performance.png)

How it works:
- Those pages live in a layered child window (NativeHWNDHost) that Task Manager only fades in. It is
  kept at opacity 1: invisible, but still the composition layer that gets mouse input over the XAML
  islands. Every GDI window inside it (DirectUI grids, list views, Performance charts) is painted into
  a 32-bit buffer instead, its alpha rebuilt (list background -> translucent tint), and copied into
  the main window, whose extended DWM frame keeps per-pixel alpha.
- Text is not drawn by GDI: ExtTextOutW calls are captured as glyph runs (same glyphs and GDI
  positions) and drawn with Direct2D as XAML does, after the alpha is rebuilt. The rows of Processes
  and Details use Segoe UI Variable 17 px, weight 500.

The XAML parts (page backgrounds, header strip, Settings) are made transparent by the mod itself:
it registers as XAML diagnostics and clears those backgrounds (a null brush, so clicks still reach
the GDI pages). Like every acrylic window, it turns opaque while inactive.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite_3.h>
#include <xamlom.h>
#undef GetCurrentTime  // Clashes with a member of the XAML animation headers.
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <atomic>
#include <mutex>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

// The Details and Processes rows use Segoe UI at 15 px, Services at 17 px, which reads much better.
// The row font is created at the Services size in Segoe UI Variable (the Windows 11 / XAML font),
// so the layout follows; its text is drawn one weight step heavier (kRowWeight).
constexpr LONG kRowFontHeight = -15;
constexpr LONG kServicesFontHeight = -17;
constexpr wchar_t kRowFace[] = L"Segoe UI Variable Text";
constexpr FLOAT kRowWeight = 500;

constexpr UINT_PTR kSubclassId = 0x7467;  // 'tg'

// Windows subclassed by the mod. A subclass can only be removed on its window's thread, so on unload
// each is sent kUnsubclassMessage; a callback left behind would run in the unloaded module.
std::unordered_set<HWND> g_subclassed;  // Guarded by g_mutex (declared below).
const UINT kUnsubclassMessage = RegisterWindowMessageW(L"translucent-taskmgr-unsubclass");
constexpr BYTE kTintAlpha = 50;  // Opacity of the list background tint.

// Premultiplied image of one list window, drawn into the main window under its invisible host.
struct ListSurface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    DWORD* bits = nullptr;
    int width = 0;
    int height = 0;
    DWORD background = 0;
    bool hasBackground = false;
    RECT pending{};          // Drawn but not yet copied to the main window.
    int depth = 0;           // Nesting of BeginPaint/GetDC redirections.
    bool wholeDirty = false;  // GetDC drew outside the paint rect.
    HDC windowDc = nullptr;  // Real DC while a paint is redirected.
};

// Recursive: Direct2D, drawing text under the lock, calls the hooked GetDC/ReleaseDC.
std::recursive_mutex g_mutex;

// Cleared together with the next presentation, so the old page stays until the new one is drawn.
std::unordered_map<HWND, std::vector<RECT>> g_pendingClears;
std::unordered_map<HWND, ListSurface> g_surfaces;

using ReleaseDC_t = decltype(&ReleaseDC);
ReleaseDC_t ReleaseDC_Original = ReleaseDC;  // Replaced by the hook's trampoline.
using BitBlt_t = decltype(&BitBlt);
BitBlt_t BitBlt_Original = BitBlt;  // Replaced by the hook's trampoline.

bool HasClass(HWND hwnd, const wchar_t* className) {
    WCHAR name[32];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) && wcscmp(name, className) == 0;
}

// Every GDI-painted window inside a DirectUI page host: the grids, the list views of Details and
// Services, the charts of Performance. They all paint into the invisible host.
bool IsListWindow(HWND hwnd) {
    for (HWND parent = GetParent(hwnd); parent; parent = GetParent(parent)) {
        if (HasClass(parent, L"NativeHWNDHost")) {
            return true;
        }
    }
    return false;
}

void FreeSurface(ListSurface& s) {
    if (s.dc) {
        SelectObject(s.dc, s.oldBitmap);
        DeleteDC(s.dc);
    }
    if (s.bitmap) DeleteObject(s.bitmap);
    s = {};
}

bool EnsureSurface(ListSurface& s, HDC reference, int width, int height) {
    if (s.dc && s.width == width && s.height == height) {
        return true;
    }
    FreeSurface(s);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    s.bitmap = CreateDIBSection(reference, &bi, DIB_RGB_COLORS, (void**)&s.bits, nullptr, 0);
    s.dc = CreateCompatibleDC(reference);
    if (!s.bitmap || !s.dc) {
        Wh_Log(L"Surface %dx%d failed: %u", width, height, GetLastError());
        FreeSurface(s);
        return false;
    }
    s.oldBitmap = SelectObject(s.dc, s.bitmap);
    s.width = width;
    s.height = height;
    return true;
}

// The colour covering most of the region, sampled sparsely: the list background.
DWORD DominantColor(const ListSurface& s, const RECT& rc) {
    std::unordered_map<DWORD, int> counts;
    for (int y = rc.top; y < rc.bottom; y += 7) {
        for (int x = rc.left; x < rc.right; x += 7) {
            counts[s.bits[y * s.width + x] & 0xFFFFFF]++;
        }
    }
    DWORD best = 0xFFFFFF;
    int bestCount = -1;
    for (auto& [color, count] : counts) {
        if (count > bestCount) {
            best = color;
            bestCount = count;
        }
    }
    return best;
}

int Channel(DWORD c, int shift) { return (c >> shift) & 0xFF; }

// How far a pixel has moved from the background towards black or white, 0..255, relative to the
// most it could move that way. Text of any colour (black headings, grey captions, coloured links)
// gets its own coverage, so anti-aliased edges are unblended consistently over any backdrop.
// Averaged over the channels: one alpha cannot carry per-channel (subpixel) coverage, and taking
// the strongest channel turns any colour fringe into a saturated outline.
int Coverage(DWORD c, DWORD bg) {
    int sum = 0;
    for (int sh = 0; sh <= 16; sh += 8) {
        int v = Channel(c, sh), b = Channel(bg, sh);
        int range = v < b ? b : 255 - b;
        sum += range > 0 ? abs(v - b) * 255 / range : 0;
    }
    int coverage = sum / 3;
    return coverage > 255 ? 255 : coverage;
}

// Rebuilds premultiplied alpha: background -> tint alpha, far from background -> opaque.
void RebuildAlpha(ListSurface& s, const RECT& rc) {
    // A small repainted rect can be mostly text, so the background is taken from large repaints only
    // (the rest of the buffer already holds rebuilt pixels).
    LONG area = (rc.right - rc.left) * (rc.bottom - rc.top);
    if (!s.hasBackground || area * 2 >= s.width * s.height) {
        s.background = DominantColor(s, rc);
        s.hasBackground = true;
    }
    DWORD bg = s.background;
    for (int y = rc.top; y < rc.bottom; y++) {
        DWORD* row = s.bits + y * s.width;
        for (int x = rc.left; x < rc.right; x++) {
            DWORD c = row[x];
            int coverage = Coverage(c, bg);
            int a = kTintAlpha + (255 - kTintAlpha) * coverage / 255;
            // The pixel is coverage*text + (1-coverage)*background. Shown over the backdrop it should be
            // coverage*text + (1-coverage)*(tint*background + (1-tint)*backdrop), so the premultiplied
            // colour is the pixel minus the background share that the backdrop replaces.
            int removed = (255 - coverage) * (255 - kTintAlpha);
            DWORD out = DWORD(a) << 24;
            for (int sh = 0; sh <= 16; sh += 8) {
                int v = Channel(c, sh) - removed * Channel(bg, sh) / 65025;
                out |= DWORD(v < 0 ? 0 : v > a ? a : v) << sh;
            }
            row[x] = out;
        }
    }
}

bool IsHostWindow(HWND hwnd) {
    return HasClass(hwnd, L"NativeHWNDHost");
}

// Task Manager makes the list host a layered child (faded in by SetWindowOpacity 0 -> 255 on a
// timer, DataGridNativeHWNDHost::OnMessage). A layered child with constant opacity drops per-pixel
// alpha, but it must stay layered: input over XAML islands is routed by composition visuals, and
// only as its own layer is the host above the island that covers the client area. So the host is
// kept at opacity 1 (invisible, still hit-tested) and the list image is drawn under it, into the
// main window, whose redirection surface keeps alpha under the extended DWM frame.
constexpr BYTE kHostAlpha = 1;

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
SetLayeredWindowAttributes_t SetLayeredWindowAttributes_Original;

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hwnd, COLORREF key, BYTE alpha, DWORD flags) {
    if (IsHostWindow(hwnd)) {
        return SetLayeredWindowAttributes_Original(hwnd, 0, kHostAlpha, LWA_ALPHA);
    }
    return SetLayeredWindowAttributes_Original(hwnd, key, alpha, flags);
}

void ApplyBackdrop(HWND hwnd);

bool IsMainWindow(HWND hwnd);

// Transparent black: under the extended DWM frame it shows the backdrop.
void FillClear(HDC dc, const RECT& rc) {
    FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
}

// The main window fills its client area with opaque GDI colour, which under the DWM frame adds to
// the backdrop (white turns everything white). Its paint is replaced by transparent black; it clips
// its children so the lists are not painted over.
void ClearMain(HWND main, HDC dc, const RECT& rc) {
    // Layered children are not clipped out of their parent, and the list images under the hosts are
    // not repainted until Task Manager's UI thread is free again, so those areas are left alone.
    EnumChildWindows(main, [](HWND child, LPARAM dc) -> BOOL {
        if (IsHostWindow(child) && IsWindowVisible(child)) {
            RECT rc;
            GetWindowRect(child, &rc);
            MapWindowPoints(nullptr, GetAncestor(child, GA_ROOT), (POINT*)&rc, 2);
            ExcludeClipRect(reinterpret_cast<HDC>(dc), rc.left, rc.top, rc.right, rc.bottom);
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(dc));
    FillClear(dc, rc);
}

void RepaintMain(HWND main, const PAINTSTRUCT* ps) {
    LONG_PTR style = GetWindowLongPtrW(main, GWL_STYLE);
    if (!(style & WS_CLIPCHILDREN)) {
        SetWindowLongPtrW(main, GWL_STYLE, style | WS_CLIPCHILDREN);
    }
    ClearMain(main, ps->hdc, ps->rcPaint);
}

// The paint rect of the main window never includes the top 38 px of the client area (under the
// title bar), so they would keep Task Manager's first white fill. The whole client area is cleared
// through an unclipped DC instead.
void ClearWholeMain(HWND main) {
    LONG_PTR style = GetWindowLongPtrW(main, GWL_STYLE);
    if (!(style & WS_CLIPCHILDREN)) {
        SetWindowLongPtrW(main, GWL_STYLE, style | WS_CLIPCHILDREN);
    }
    RECT client;
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"ClearWholeMain: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (GetClientRect(main, &client)) {
        ClearMain(main, dc, client);
    }
    ReleaseDC_Original(main, dc);
}

// Child windows paint their own image (Details: list view inside the DirectUI page), so a parent's
// image must not cover them.
void ExcludeChildren(HDC dc, HWND list, HWND main) {
    for (HWND child = GetWindow(list, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (!IsWindowVisible(child)) {
            continue;
        }
        RECT rc;
        GetWindowRect(child, &rc);
        MapWindowPoints(nullptr, main, (POINT*)&rc, 2);
        ExcludeClipRect(dc, rc.left, rc.top, rc.right, rc.bottom);
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR);

// Copies the drawn part of a list image into the main window.
void PresentNow(HWND hwnd, ListSurface& s, const RECT& rc) {
    // Hidden windows still draw: the Performance charts keep updating through GetDC on other pages.
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    static HWND backdropApplied;
    if (backdropApplied != main) {
        backdropApplied = main;
        ApplyBackdrop(main);
        if (SetWindowSubclass(main, MainSubclass, kSubclassId, 0)) {
            g_subclassed.insert(main);
        }
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return;
    }
    ExcludeChildren(dc, hwnd, main);
    POINT offset{0, 0};
    MapWindowPoints(hwnd, main, &offset, 1);
    BitBlt_Original(dc, offset.x + rc.left, offset.y + rc.top, rc.right - rc.left, rc.bottom - rc.top, s.dc,
                    rc.left, rc.top, SRCCOPY);
    ReleaseDC_Original(main, dc);
}

// When a tab switch hides windows, their areas are cleared and the new page is drawn in many paints
// (DirectUI elements, list views, charts). Showing each at once exposes a half-drawn page, so the
// clearing and the paints are copied together once the paints are done: WM_TIMER is dispatched only
// after all pending WM_PAINT.
constexpr UINT_PTR kPresentTimer = 0x7467;


// While the user drags the frame, the modal size loop dispatches WM_TIMER only at the end, so the
// lists would stay stale for the whole drag. Then clearings and paints are shown at once.
std::atomic<HWND> g_sizing;

void FlushClears(HWND main) {
    auto clears = g_pendingClears.find(main);
    if (clears != g_pendingClears.end()) {
        if (HDC dc = GetDCEx(main, nullptr, DCX_CACHE)) {
            for (const RECT& rc : clears->second) {
                FillClear(dc, rc);
            }
            ReleaseDC_Original(main, dc);
        }
        g_pendingClears.erase(clears);
    }
}

void CALLBACK PresentPending(HWND main, UINT, UINT_PTR id, DWORD) {
    KillTimer(main, id);
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    FlushClears(main);
    for (auto& [list, s] : g_surfaces) {
        if (!IsRectEmpty(&s.pending) && IsWindow(list) && GetAncestor(list, GA_ROOT) == main) {
            PresentNow(list, s, s.pending);
        }
        s.pending = {};
    }
}

// On theme changes Task Manager rebuilds the window frame (SWP_FRAMECHANGED), which wipes the pages
// copied into the main window, and then its UI thread is busy restyling XAML for about half a second:
// nothing repaints, so the pages would stay empty. The finished images are copied again from a
// worker thread meanwhile. Owned by the mod: stopped and joined in Wh_ModUninit.
constexpr DWORD kRefreshDuration = 1500;  // ms
constexpr DWORD kRefreshInterval = 16;    // ms, one frame
HANDLE g_refreshThread;
HANDLE g_refreshStop;  // Manual-reset event: set on unload.
std::atomic<DWORD> g_refreshUntil;

void RefreshAll(HWND main) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (auto& [list, s] : g_surfaces) {
        if (s.depth == 0 && s.dc && IsWindow(list) && GetAncestor(list, GA_ROOT) == main) {
            PresentNow(list, s, RECT{0, 0, s.width, s.height});
        }
    }
}

DWORD WINAPI RefreshThread(LPVOID param) {
    HWND main = static_cast<HWND>(param);
    while (WaitForSingleObject(g_refreshStop, kRefreshInterval) == WAIT_TIMEOUT &&
           int(g_refreshUntil - GetTickCount()) > 0) {
        RefreshAll(main);
    }
    return 0;
}

void ScheduleRefresh(HWND main) {
    g_refreshUntil = GetTickCount() + kRefreshDuration;
    if (g_refreshThread && WaitForSingleObject(g_refreshThread, 0) == WAIT_TIMEOUT) {
        return;  // Still running; the deadline was extended.
    }
    if (g_refreshThread) {
        CloseHandle(g_refreshThread);
    }
    if (!g_refreshStop) {
        g_refreshStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }
    g_refreshThread = CreateThread(nullptr, 0, RefreshThread, main, 0, nullptr);
    if (!g_refreshThread) {
        Wh_Log(L"Refresh thread failed: %u", GetLastError());
    }
}

// Sent outside the lock: the window threads take it while painting.
void RemoveSubclasses() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        windows.assign(g_subclassed.begin(), g_subclassed.end());
        g_subclassed.clear();
    }
    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) {
            SendMessageW(hwnd, kUnsubclassMessage, 0, 0);
        }
    }
}

void StopRefresh() {
    if (g_refreshThread) {
        SetEvent(g_refreshStop);
        WaitForSingleObject(g_refreshThread, INFINITE);
        CloseHandle(g_refreshThread);
        g_refreshThread = nullptr;
    }
    if (g_refreshStop) {
        CloseHandle(g_refreshStop);
        g_refreshStop = nullptr;
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    if (msg == WM_ERASEBKGND) {
        return 1;  // Painted in RepaintMain; erasing would wipe the list images (see there).
    }
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kPresentTimer);
        RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
        return 0;
    }
    switch (msg) {
        case WM_PAINT: {
            // Task Manager leaves the main window's paint to DefWindowProc, whose internal BeginPaint
            // bypasses the hooks, so the client area would keep its first opaque white GDI fill.
            // DWM hides it on screen, but screen capture through GDI shows it under the XAML islands.
            // While the frame is dragged every frame repaints the whole client area, and clearing it
            // each time makes resizing lag. The white fill is only visible to GDI screen capture, so
            // the paint is skipped until WM_EXITSIZEMOVE repaints once.
            if (g_sizing == hwnd) {
                ValidateRect(hwnd, nullptr);
                return 0;
            }
            ValidateRect(hwnd, nullptr);
            ClearWholeMain(hwnd);
            // The app icon of the caption is drawn by the frame paint into the same top strip.
            DefSubclassProc(hwnd, WM_NCPAINT, 1, 0);
            return 0;
        }
        case WM_ENTERSIZEMOVE:
            g_sizing = hwnd;
            break;
        case WM_EXITSIZEMOVE:
            g_sizing = nullptr;
            InvalidateRect(hwnd, nullptr, FALSE);
            break;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_DWMCOMPOSITIONCHANGED: {
            LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            ScheduleRefresh(hwnd);
            return result;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_subclassed.erase(hwnd);
            }
            break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void SchedulePresent(HWND main) {
    SetTimer(main, kPresentTimer, 0, PresentPending);
}

// Ordinary paints (scrolling, live updates) are shown at once: WM_TIMER comes after every other
// message, so deferring them makes scrolling lag. Only while a page switch has cleared areas waiting
// are paints held back, to be shown together with the clearing.
void Present(HWND hwnd, ListSurface& s, const RECT& rc) {
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_sizing == main) {
        FlushClears(main);
    }
    if (g_pendingClears.find(main) == g_pendingClears.end()) {
        PresentNow(hwnd, s, rc);
        return;
    }
    UnionRect(&s.pending, &s.pending, &rc);
    SchedulePresent(main);
}

// Scrolling moves pixels inside the (invisible) host instead of repainting them; the image under it
// has to be repainted whole.
using ScrollWindowEx_t = decltype(&ScrollWindowEx);
ScrollWindowEx_t ScrollWindowEx_Original;

int WINAPI ScrollWindowEx_Hook(HWND hwnd, int dx, int dy, const RECT* scroll, const RECT* clip, HRGN update,
                               LPRECT updateRect, UINT flags) {
    int result = ScrollWindowEx_Original(hwnd, dx, dy, scroll, clip, update, updateRect, flags);
    if (IsListWindow(hwnd)) {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    return result;
}

// The list image lives in the main window, so when a list (or its host) is hidden, moved or resized
// - switching pages, resizing the window - its old area must be cleared there and the lists that
// remain visible redrawn.
void SchedulePresent(HWND main);

void ClearInMain(HWND hwnd, const RECT& screenRect) {
    HWND main = GetAncestor(hwnd, GA_ROOT);
    RECT rc = screenRect;
    MapWindowPoints(nullptr, main, (POINT*)&rc, 2);
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        g_pendingClears[main].push_back(rc);
    }
    RedrawWindow(main, &rc, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
    // The list host is layered, so the main window's invalidation does not reach it: the page
    // underneath has to repaint the cleared area itself.
    for (HWND host = GetParent(hwnd); host; host = GetParent(host)) {
        if (IsHostWindow(host)) {
            RECT inHost = screenRect;
            MapWindowPoints(nullptr, host, (POINT*)&inHost, 2);
            RedrawWindow(host, &inHost, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            break;
        }
    }
    SchedulePresent(main);
}


// Where the window was before a position change, if it was showing anything there. A window that
// was hidden left nothing behind; clearing its old rect would punch holes into the page still shown
// (switching to Performance moves its hidden charts into place).
struct TrackedPosition {
    RECT rect;
    bool visible;
};

LRESULT CALLBACK TrackSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto* old = reinterpret_cast<TrackedPosition*>(data);
    if (msg == kUnsubclassMessage) {
        RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
        delete old;
        return 0;
    }
    switch (msg) {
        case WM_WINDOWPOSCHANGING:
            GetWindowRect(hwnd, &old->rect);
            old->visible = IsWindowVisible(hwnd);
            break;
        case WM_WINDOWPOSCHANGED: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
            bool changed = (pos->flags & SWP_HIDEWINDOW) || !(pos->flags & SWP_NOMOVE) || !(pos->flags & SWP_NOSIZE);
            if (changed && old->visible && !IsRectEmpty(&old->rect)) {
                ClearInMain(hwnd, old->rect);
            }
            break;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
            delete old;
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_subclassed.erase(hwnd);
            }
            break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void Track(HWND hwnd) {
    DWORD_PTR existing;
    if (!GetWindowSubclass(hwnd, TrackSubclass, kSubclassId, &existing)) {
        auto* position = new TrackedPosition{};
        if (!SetWindowSubclass(hwnd, TrackSubclass, kSubclassId, reinterpret_cast<DWORD_PTR>(position))) {
            delete position;
            return;
        }
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        g_subclassed.insert(hwnd);
    }
}

// ---- Text --------------------------------------------------------------------------------------
// GDI text cannot carry alpha, and recovering it from pixels over a backdrop is never exact. So
// text is not drawn by GDI at all: ExtTextOutW calls made while a list paints (DirectUI and list
// views draw through Uniscribe into their own buffers) are rendered with DirectWrite greyscale
// anti-aliasing through Direct2D, as XAML does (gamma-correct blending), using the same glyphs,
// font and GDI positions. The glyph runs follow the buffers through BitBlt and are drawn onto the
// surface after its alpha is rebuilt.

struct FaceRelease {
    void operator()(IDWriteFontFace* face) const { face->Release(); }
};

struct TextOp {
    std::shared_ptr<IDWriteFontFace> face;
    FLOAT emSize;
    std::vector<UINT16> glyphs;
    std::vector<FLOAT> advances;
    POINT origin;  // Baseline start, device coordinates of the DC the run belongs to.
    RECT bounds;   // Approximate ink box, to match runs with copied rects.
    RECT clip;
    COLORREF color;
};

using TextOps = std::vector<std::shared_ptr<TextOp>>;

// Paints run on the thread that owns the list windows.
thread_local std::unordered_map<HDC, TextOps> t_text;
thread_local int t_paintDepth = 0;
// Set while Direct2D draws onto a surface: its own BitBlt calls must not move the runs.
thread_local bool t_compositing = false;

IDWriteFactory2* g_dwrite;
IDWriteGdiInterop* g_gdiInterop;
ID2D1Factory* g_d2d;

bool InitDirectWrite() {
    HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory2),
                                     reinterpret_cast<IUnknown**>(&g_dwrite));
    if (FAILED(hr) || FAILED(hr = g_dwrite->GetGdiInterop(&g_gdiInterop))) {
        Wh_Log(L"DirectWrite unavailable: %08X", hr);
        return false;
    }
    if (FAILED(hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory), nullptr,
                                      (void**)&g_d2d))) {
        Wh_Log(L"Direct2D unavailable: %08X", hr);
        return false;
    }
    return true;
}

// Only unscaled mappings are handled (DirectUI offsets elements with translating world
// transforms, which LPtoDP applies); anything else keeps GDI text.
bool HasPlainMapping(HDC dc) {
    if (GetMapMode(dc) != MM_TEXT) {
        return false;
    }
    if (GetGraphicsMode(dc) != GM_ADVANCED) {
        return true;
    }
    XFORM x;
    return GetWorldTransform(dc, &x) && x.eM11 == 1 && x.eM12 == 0 && x.eM21 == 0 && x.eM22 == 1;
}

struct GlyphLine {
    std::vector<UINT16> glyphs;
    std::vector<FLOAT> advances;
    int width = 0;
};

bool BuildGlyphLine(HDC dc, UINT options, LPCWSTR text, UINT count, const INT* dx, GlyphLine& line) {
    line.glyphs.resize(count);
    if (options & ETO_GLYPH_INDEX) {
        for (UINT i = 0; i < count; i++) {
            line.glyphs[i] = text[i];
        }
    } else {
        std::vector<WORD> indices(count);
        if (GetGlyphIndicesW(dc, text, count, indices.data(), GGI_MARK_NONEXISTING_GLYPHS) == GDI_ERROR) {
            return false;
        }
        for (UINT i = 0; i < count; i++) {
            if (indices[i] == 0xFFFF) {
                return false;  // Needs font fallback, which GDI does and a single face cannot.
            }
            line.glyphs[i] = indices[i];
        }
    }
    std::vector<INT> widths(count);
    if (dx) {
        int step = (options & ETO_PDY) ? 2 : 1;
        for (UINT i = 0; i < count; i++) {
            if (step == 2 && dx[i * 2 + 1] != 0) {
                return false;  // Vertical offsets.
            }
            widths[i] = dx[i * step];
        }
    } else if (!GetCharWidthI(dc, 0, count, line.glyphs.data(), widths.data())) {
        return false;
    }
    line.advances.assign(widths.begin(), widths.end());
    for (INT w : widths) {
        line.width += w;
    }
    return true;
}

// GDI only exposes the named instances of a variable font; the weight axis is set directly.
// Takes ownership of `face`, returns the face to use.
IDWriteFontFace* WithWeight(IDWriteFontFace* face, FLOAT weight) {
    IDWriteFontFace5* face5;
    if (FAILED(face->QueryInterface(__uuidof(IDWriteFontFace5), (void**)&face5))) {
        return face;
    }
    IDWriteFontResource* resource;
    IDWriteFontFace5* weighted = nullptr;
    UINT32 count = face5->GetFontAxisValueCount();
    std::vector<DWRITE_FONT_AXIS_VALUE> axes(count);
    if (count && SUCCEEDED(face5->GetFontAxisValues(axes.data(), count)) &&
        SUCCEEDED(face5->GetFontResource(&resource))) {
        for (auto& axis : axes) {
            if (axis.axisTag == DWRITE_FONT_AXIS_TAG_WEIGHT) {
                axis.value = weight;
            }
        }
        HRESULT hr = resource->CreateFontFace(face5->GetSimulations(), axes.data(), count, &weighted);
        if (FAILED(hr)) {
            Wh_Log(L"Weighted font face failed: %08X", hr);
        }
        resource->Release();
    }
    face5->Release();
    if (!weighted) {
        return face;
    }
    face->Release();
    return weighted;
}

std::shared_ptr<IDWriteFontFace> FontFaceOf(HDC dc) {
    struct CachedFace {
        LOGFONTW font;
        std::shared_ptr<IDWriteFontFace> face;
    };
    thread_local std::unordered_map<HFONT, CachedFace> cache;
    HFONT font = (HFONT)GetCurrentObject(dc, OBJ_FONT);
    LOGFONTW logFont{};
    GetObjectW(font, sizeof(logFont), &logFont);
    auto it = cache.find(font);
    if (it != cache.end() && memcmp(&it->second.font, &logFont, sizeof(logFont)) == 0) {
        return it->second.face;
    }
    IDWriteFontFace* face = nullptr;
    if (FAILED(g_gdiInterop->CreateFontFaceFromHdc(dc, &face))) {
        return nullptr;
    }
    if (_wcsicmp(logFont.lfFaceName, kRowFace) == 0) {
        face = WithWeight(face, kRowWeight);
    }
    std::shared_ptr<IDWriteFontFace> shared(face, FaceRelease());
    cache[font] = {logFont, shared};
    return shared;
}

// Captures one ExtTextOutW call as a glyph run. `box` receives the text cell, for opaque backgrounds.
std::shared_ptr<TextOp> RenderText(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
                                   UINT count, const INT* dx, RECT* box) {
    UINT align = GetTextAlign(dc);
    if ((options & ETO_RTLREADING) || !HasPlainMapping(dc)) {
        return nullptr;
    }
    GlyphLine line;
    std::shared_ptr<IDWriteFontFace> face = FontFaceOf(dc);
    TEXTMETRICW tm;
    if (!face || !GetTextMetricsW(dc, &tm) || !BuildGlyphLine(dc, options, text, count, dx, line)) {
        return nullptr;
    }
    // Uniscribe draws runs from the current position, which the call then advances.
    POINT current;
    if (align & TA_UPDATECP) {
        GetCurrentPositionEx(dc, &current);
        x = current.x;
        y = current.y;
    }
    if ((align & TA_CENTER) == TA_CENTER) {
        x -= line.width / 2;
    } else if (align & TA_RIGHT) {
        x -= line.width;
    }
    if ((align & TA_UPDATECP) && (align & TA_CENTER) != TA_CENTER) {
        MoveToEx(dc, (align & TA_RIGHT) ? x : x + line.width, current.y, nullptr);
    }
    int baseline = (align & TA_BASELINE) == TA_BASELINE ? y : (align & TA_BOTTOM) ? y - tm.tmDescent : y + tm.tmAscent;
    *box = {x, baseline - tm.tmAscent, x + line.width, baseline + tm.tmDescent};
    POINT origin{x, baseline};
    LPtoDP(dc, &origin, 1);

    auto op = std::make_shared<TextOp>();
    op->face = std::move(face);
    op->emSize = FLOAT(tm.tmHeight - tm.tmInternalLeading);
    op->glyphs = std::move(line.glyphs);
    op->advances = std::move(line.advances);
    op->origin = origin;
    op->bounds = {origin.x - tm.tmHeight, origin.y - tm.tmAscent - tm.tmHeight / 2,
                  origin.x + line.width + tm.tmHeight, origin.y + tm.tmDescent + tm.tmHeight / 2};
    RECT clip;
    GetClipBox(dc, &clip);
    if ((options & ETO_CLIPPED) && rect) {
        IntersectRect(&clip, &clip, rect);
    }
    LPtoDP(dc, (POINT*)&clip, 2);
    op->clip = clip;
    op->color = GetTextColor(dc);
    return op;
}

// uxtheme draws composited text (DTT_COMPOSITED, used e.g. by win32-ui-modernizer in dark mode) as
// a black mask in a scratch bitmap and turns it into coloured alpha itself. Taking the text out of
// that mask leaves nothing to show, so such calls are left to GDI.
bool CalledFromUxTheme() {
    static HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme) {
        return false;
    }
    void* frames[24];
    USHORT count = RtlCaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < count; i++) {
        HMODULE module;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               (LPCWSTR)frames[i], &module) &&
            module == uxtheme) {
            return true;
        }
    }
    return false;
}

using ExtTextOutW_t = BOOL(WINAPI*)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
ExtTextOutW_t ExtTextOutW_Original;

BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text, UINT count,
                             const INT* dx) {
    if (t_paintDepth == 0 || !text || count == 0 || !g_dwrite || CalledFromUxTheme()) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    RECT box;
    auto op = RenderText(dc, x, y, options, rect, text, count, dx, &box);
    if (!op) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    if ((options & ETO_OPAQUE) && rect) {
        ExtTextOutW_Original(dc, 0, 0, ETO_OPAQUE, rect, nullptr, 0, nullptr);
    } else if (GetBkMode(dc) == OPAQUE) {
        ExtTextOutW_Original(dc, 0, 0, ETO_OPAQUE, &box, nullptr, 0, nullptr);
    }
    t_text[dc].push_back(std::move(op));
    return TRUE;
}

RECT DeviceRect(HDC dc, int x, int y, int cx, int cy) {
    RECT rc{x, y, x + cx, y + cy};
    LPtoDP(dc, (POINT*)&rc, 2);
    return rc;
}

// Moves the masks inside the copied source rect to the destination DC.
void TransferText(HDC src, RECT from, HDC dst, RECT to) {
    auto it = t_text.find(src);
    if (it == t_text.end()) {
        return;
    }
    int ox = to.left - from.left, oy = to.top - from.top;
    TextOps& ops = it->second;
    TextOps& out = t_text[dst];
    for (auto op = ops.begin(); op != ops.end();) {
        RECT overlap;
        if (!IntersectRect(&overlap, &(*op)->bounds, &from)) {
            ++op;
            continue;
        }
        auto moved = std::make_shared<TextOp>(**op);
        moved->origin.x += ox;
        moved->origin.y += oy;
        OffsetRect(&moved->bounds, ox, oy);
        OffsetRect(&moved->clip, ox, oy);
        IntersectRect(&moved->clip, &moved->clip, &to);
        out.push_back(std::move(moved));
        op = ops.erase(op);
    }
}

BOOL WINAPI BitBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, DWORD rop) {
    BOOL ok = BitBlt_Original(dst, x, y, cx, cy, src, sx, sy, rop);
    if (ok && t_paintDepth > 0 && !t_compositing && src && src != dst) {
        TransferText(src, DeviceRect(src, sx, sy, cx, cy), dst, DeviceRect(dst, x, y, cx, cy));
    }
    return ok;
}

// DirectUI also composes its buffers with alpha blending (dark theme) or stretching; the runs follow
// those copies too. Stretched copies are 1:1 in practice; only the destination offset is applied.
using StretchBlt_t = decltype(&StretchBlt);
StretchBlt_t StretchBlt_Original;
using GdiAlphaBlend_t = decltype(&GdiAlphaBlend);
GdiAlphaBlend_t GdiAlphaBlend_Original;
using GdiTransparentBlt_t = decltype(&GdiTransparentBlt);
GdiTransparentBlt_t GdiTransparentBlt_Original;

void TransferScaled(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy) {
    if (t_paintDepth > 0 && !t_compositing && src && src != dst && cx == scx && cy == scy) {
        TransferText(src, DeviceRect(src, sx, sy, scx, scy), dst, DeviceRect(dst, x, y, cx, cy));
    }
}

BOOL WINAPI StretchBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                            DWORD rop) {
    BOOL ok = StretchBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, rop);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiAlphaBlend_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                               BLENDFUNCTION blend) {
    BOOL ok = GdiAlphaBlend_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, blend);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiTransparentBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx,
                                   int scy, UINT key) {
    BOOL ok = GdiTransparentBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, key);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

// Draws the runs that reached a surface with Direct2D, bound to the surface's premultiplied DIB.
void CompositeText(ListSurface& s, const RECT& rc, TextOps& ops) {
    if (ops.empty()) {
        return;
    }
    thread_local ID2D1DCRenderTarget* target;
    thread_local ID2D1SolidColorBrush* brush;
    if (!target) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        HRESULT hr = g_d2d->CreateDCRenderTarget(&props, &target);
        if (SUCCEEDED(hr)) {
            hr = target->CreateSolidColorBrush(D2D1::ColorF(0), &brush);
        }
        if (FAILED(hr)) {
            Wh_Log(L"Direct2D target failed: %08X", hr);
            return;
        }
        // Exactly what XAML does in this process (observed on its DrawGlyphRun calls): default
        // antialiasing, which is greyscale on a target with alpha, and Direct2D's default rendering
        // parameters.
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
    }
    GdiFlush();
    t_compositing = true;
    if (FAILED(target->BindDC(s.dc, &rc))) {
        t_compositing = false;
        return;
    }
    target->BeginDraw();
    for (auto& op : ops) {
        RECT clip;
        if (!IntersectRect(&clip, &op->clip, &rc)) {
            continue;
        }
        OffsetRect(&clip, -rc.left, -rc.top);
        target->PushAxisAlignedClip(D2D1::RectF(FLOAT(clip.left), FLOAT(clip.top), FLOAT(clip.right),
                                                FLOAT(clip.bottom)),
                                    D2D1_ANTIALIAS_MODE_ALIASED);
        brush->SetColor(D2D1::ColorF(GetRValue(op->color) / 255.0f, GetGValue(op->color) / 255.0f,
                                     GetBValue(op->color) / 255.0f));
        DWRITE_GLYPH_RUN run{op->face.get(), op->emSize, UINT32(op->glyphs.size()), op->glyphs.data(),
                             op->advances.data(), nullptr, FALSE, 0};
        target->DrawGlyphRun(D2D1::Point2F(FLOAT(op->origin.x - rc.left), FLOAT(op->origin.y - rc.top)), &run,
                             brush, DWRITE_MEASURING_MODE_NATURAL);
        target->PopAxisAlignedClip();
    }
    HRESULT hr = target->EndDraw();
    t_compositing = false;
    if (FAILED(hr)) {
        Wh_Log(L"Direct2D draw failed: %08X", hr);
        if (hr == D2DERR_RECREATE_TARGET) {
            brush->Release();
            target->Release();
            brush = nullptr;
            target = nullptr;
        }
    }
}

// Starts drawing a list window into its surface instead of its real DC. Nested starts (a chart
// calls GetDC inside its own BeginPaint) share the redirection.
HDC BeginRedirect(HWND hwnd, HDC realDc) {
    Track(hwnd);
    if (HWND host = GetParent(hwnd); host && IsHostWindow(host)) {
        Track(host);
    }
    RECT client;
    GetClientRect(hwnd, &client);
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    ListSurface& s = g_surfaces[hwnd];
    if (s.depth > 0) {
        s.depth++;
        s.wholeDirty = true;
        return s.dc;
    }
    if (client.right <= 0 || client.bottom <= 0 || !EnsureSurface(s, realDc, client.right, client.bottom)) {
        return nullptr;
    }
    s.windowDc = realDc;
    s.depth = 1;
    if (t_paintDepth++ == 0) {
        t_text.clear();
    }
    s.wholeDirty = false;
    return s.dc;
}

// Ends a redirection: rebuilds alpha of the drawn rect and presents it. Returns the real DC to
// release, or nullptr if the window was not redirected or the redirection is still nested.
HDC EndRedirect(HWND hwnd, HDC dc, RECT rc, bool* redirected) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    *redirected = it != g_surfaces.end() && it->second.depth > 0 && dc == it->second.dc;
    if (!*redirected) {
        return nullptr;
    }
    ListSurface& s = it->second;
    if (--s.depth > 0) {
        return nullptr;
    }
    GdiFlush();
    RECT bounds{0, 0, s.width, s.height};
    if (s.wholeDirty) {
        rc = bounds;
    }
    IntersectRect(&rc, &rc, &bounds);
    if (!IsRectEmpty(&rc)) {
        RebuildAlpha(s, rc);
        CompositeText(s, rc, t_text[s.dc]);
        Present(hwnd, s, rc);
    }
    t_text.erase(s.dc);
    if (--t_paintDepth == 0) {
        t_text.clear();
    }
    HDC real = s.windowDc;
    s.windowDc = nullptr;
    return real;
}

using BeginPaint_t = decltype(&BeginPaint);
BeginPaint_t BeginPaint_Original;

HDC WINAPI BeginPaint_Hook(HWND hwnd, LPPAINTSTRUCT ps) {
    HDC dc = BeginPaint_Original(hwnd, ps);
    if (!dc || !IsListWindow(hwnd)) {
        return dc;
    }
    HDC surface = BeginRedirect(hwnd, dc);
    if (!surface) {
        return dc;
    }
    ps->hdc = surface;
    return surface;
}

using EndPaint_t = decltype(&EndPaint);
EndPaint_t EndPaint_Original;

BOOL WINAPI EndPaint_Hook(HWND hwnd, const PAINTSTRUCT* ps) {
    if (IsMainWindow(hwnd)) {
        RepaintMain(hwnd, ps);
        return EndPaint_Original(hwnd, ps);
    }
    bool redirected;
    HDC real = EndRedirect(hwnd, ps->hdc, ps->rcPaint, &redirected);
    if (!redirected) {
        return EndPaint_Original(hwnd, ps);
    }
    PAINTSTRUCT copy = *ps;
    copy.hdc = real ? real : ps->hdc;
    return EndPaint_Original(hwnd, &copy);
}

// The Performance charts (chartv.dll) render into a memory bitmap and copy it through GetDC.
using GetDC_t = decltype(&GetDC);
GetDC_t GetDC_Original;

HDC WINAPI GetDC_Hook(HWND hwnd) {
    HDC dc = GetDC_Original(hwnd);
    if (!dc || !hwnd || !HasClass(hwnd, L"CvChartWindow")) {
        return dc;
    }
    HDC surface = BeginRedirect(hwnd, dc);
    if (!surface) {
        return dc;
    }
    // A nested GetDC got the surface; its own real DC is not needed.
    bool nested;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        nested = g_surfaces[hwnd].windowDc != dc;
    }
    if (nested) {
        ReleaseDC_Original(hwnd, dc);
    }
    return surface;
}

int WINAPI ReleaseDC_Hook(HWND hwnd, HDC dc) {
    if (!hwnd) {
        return ReleaseDC_Original(hwnd, dc);
    }
    bool redirected;
    RECT all{0, 0, 0x7FFF, 0x7FFF};
    HDC real = EndRedirect(hwnd, dc, all, &redirected);
    if (!redirected) {
        return ReleaseDC_Original(hwnd, dc);
    }
    return real ? ReleaseDC_Original(hwnd, real) : 1;
}

// System acrylic behind the whole client area.
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original = DwmExtendFrameIntoClientArea;

// Task Manager resets the frame margins on every theme change; the pages drawn into the main window
// vanish until it is extended again, so the main window keeps the whole client area as frame.
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hwnd, const MARGINS* margins) {
    if (IsMainWindow(hwnd)) {
        MARGINS whole{-1, -1, -1, -1};
        return DwmExtendFrameIntoClientArea_Original(hwnd, &whole);
    }
    return DwmExtendFrameIntoClientArea_Original(hwnd, margins);
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

// On theme changes Task Manager re-applies its frame with SWP_FRAMECHANGED. That wipes the pages
// copied into the main window, and they cannot be shown again until its UI thread, busy restyling
// XAML for about half a second, commits the next frame. The frame is extended over the whole window
// and DWM redraws the caption on its own, so a pure frame change is dropped.
BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int cx, int cy, UINT flags) {
    constexpr UINT kPureFrameChange = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER;
    if ((flags & SWP_FRAMECHANGED) && (flags & kPureFrameChange) == kPureFrameChange &&
        !(flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) && IsMainWindow(hwnd)) {
        return TRUE;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;

// Task Manager sets Mica on the main window right before showing it, which is opaque until the mod
// would re-apply Acrylic on the first list paint: the open animation showed a solid dark window.
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attribute, LPCVOID value, DWORD size) {
    if (attribute == DWMWA_SYSTEMBACKDROP_TYPE && IsMainWindow(hwnd)) {
        int backdrop = DWMSBT_TRANSIENTWINDOW;
        return DwmSetWindowAttribute_Original(hwnd, attribute, &backdrop, sizeof(backdrop));
    }
    return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
}

void ApplyBackdrop(HWND hwnd) {
    MARGINS margins{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea_Original(hwnd, &margins);
    int backdrop = DWMSBT_TRANSIENTWINDOW;
    HRESULT hr = DwmSetWindowAttribute_Original(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
    if (FAILED(hr)) {
        Wh_Log(L"DWMWA_SYSTEMBACKDROP_TYPE failed: %08X", hr);
    }
}

bool IsMainWindow(HWND hwnd) {
    if (!hwnd) return false;
    WCHAR name[32];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) && wcscmp(name, L"TaskManagerWindow") == 0;
}


using CreateFontIndirectW_t = decltype(&CreateFontIndirectW);
CreateFontIndirectW_t CreateFontIndirectW_Original;

HFONT WINAPI CreateFontIndirectW_Hook(const LOGFONTW* font) {
    if (!font || font->lfHeight != kRowFontHeight || _wcsicmp(font->lfFaceName, L"Segoe UI") != 0) {
        return CreateFontIndirectW_Original(font);
    }
    LOGFONTW copy = *font;
    copy.lfHeight = kServicesFontHeight;
    wcscpy_s(copy.lfFaceName, kRowFace);
    return CreateFontIndirectW_Original(&copy);
}

}  // namespace
namespace xaml {
void TryInject();
}
namespace {

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

// Subclassed from creation: until then its background is erased with the opaque class brush, which
// shows during the open animation.
void SubclassMain(HWND hwnd) {
    if (SetWindowSubclass(hwnd, MainSubclass, kSubclassId, 0)) {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        g_subclassed.insert(hwnd);
    }
}

// Applied as soon as the main window exists, so it never shows its opaque first frames. Task
// Manager creates it through CreateWindowInBand(Ex), other windows go through CreateWindowExW.
void OnWindowCreated(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    if (IsMainWindow(hwnd)) {
        ApplyBackdrop(hwnd);
        SubclassMain(hwnd);
    }
    // Each attempt before the XAML core exists walks thousands of connection names (~200 ms on the
    // UI thread), so it waits for the first island bridge, created once the core is up.
    WCHAR name[64];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") == 0) {
        xaml::TryInject();
    }
}

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                 int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                 LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent,
                                         menu, instance, param);
    OnWindowCreated(hwnd);
    return hwnd;
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                           HINSTANCE, LPVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;

HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                    int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                    LPVOID param, DWORD band) {
    HWND hwnd = CreateWindowInBand_Original(exStyle, className, windowName, style, x, y, width, height, parent,
                                            menu, instance, param, band);
    OnWindowCreated(hwnd);
    return hwnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                             HINSTANCE, LPVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;

HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x,
                                      int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance,
                                      LPVOID param, DWORD band, DWORD typeFlags) {
    HWND hwnd = CreateWindowInBandEx_Original(exStyle, className, windowName, style, x, y, width, height,
                                              parent, menu, instance, param, band, typeFlags);
    OnWindowCreated(hwnd);
    return hwnd;
}

}  // namespace

// ---------------------------------------------------------------------------------------------
// XAML part: the page backgrounds of the XAML shell are opaque theme brushes and would cover the
// backdrop. The mod registers itself as XAML diagnostics (a TAP, like Windows 11 styler does) to be
// told about every element added to the tree, and clears the backgrounds that matter. A null brush,
// not Transparent: a transparent brush is still hit-testable and would take the clicks meant for
// the GDI pages underneath.
namespace xaml {

namespace wux = winrt::Windows::UI::Xaml;

std::atomic<DWORD> g_uiThread;

std::wstring ClassOf(const winrt::Windows::Foundation::IInspectable& object) {
    return object ? std::wstring(winrt::get_class_name(object)) : std::wstring();
}

bool IsPageClass(const std::wstring& name) {
    return name.rfind(L"TaskManagerApp.", 0) == 0 && name.size() > 4 && name.ends_with(L"Page");
}

void ClearBackground(const wux::DependencyObject& element) {
    if (auto panel = element.try_as<wux::Controls::Panel>()) {
        panel.Background(nullptr);
    } else if (auto border = element.try_as<wux::Controls::Border>()) {
        border.Background(nullptr);
    } else if (auto control = element.try_as<wux::Controls::Control>()) {
        control.Background(nullptr);
    }
}

// The layout containers near the top of each page: its root grid, the header strip (a grid holding
// the title and the CommandBar) and the Settings scroll viewer.
bool IsNearPage(wux::DependencyObject element) {
    for (int depth = 0; depth < 3 && element; depth++) {
        element = wux::Media::VisualTreeHelper::GetParent(element);
        if (element && IsPageClass(ClassOf(element))) {
            return true;
        }
    }
    return false;
}

// The grid inside the shell's ScrollViewer (ScrollContentPresenter > Border > Grid).
bool IsScrollContentGrid(const wux::DependencyObject& element) {
    auto parent = wux::Media::VisualTreeHelper::GetParent(element);
    if (ClassOf(parent) != L"Windows.UI.Xaml.Controls.Border") {
        return false;
    }
    return ClassOf(wux::Media::VisualTreeHelper::GetParent(parent)) ==
           L"Windows.UI.Xaml.Controls.ScrollContentPresenter";
}

bool ShouldClear(const wux::DependencyObject& element, const std::wstring& type) {
    if (type == L"Windows.UI.Xaml.Controls.Grid") {
        return IsNearPage(element) || IsScrollContentGrid(element);
    }
    return (type == L"Windows.UI.Xaml.Controls.CommandBar" || type == L"Windows.UI.Xaml.Controls.ScrollViewer") &&
           IsNearPage(element);
}

// The pages take their opaque fill from this theme brush. Clearing elements as they are reported
// comes a few frames late (they are reported after the first render), so the brush itself is made
// transparent in every theme as soon as the application resources exist, before any page is built.
constexpr wchar_t kPageBackgroundKey[] = L"AppBackgroundFillColorBrush";

int ClearThemeBrush(const wux::ResourceDictionary& dictionary, const winrt::Windows::Foundation::IInspectable& key,
                    int depth) {
    if (depth > 4) {
        return 0;
    }
    int cleared = 0;
    if (auto brush = dictionary.TryLookup(key).try_as<wux::Media::SolidColorBrush>()) {
        if (dictionary.HasKey(key)) {
            brush.Color(winrt::Windows::UI::Color{0, 0, 0, 0});
            cleared++;
        }
    }
    for (auto theme : dictionary.ThemeDictionaries()) {
        if (auto inner = theme.Value().try_as<wux::ResourceDictionary>()) {
            cleared += ClearThemeBrush(inner, key, depth + 1);
        }
    }
    for (auto merged : dictionary.MergedDictionaries()) {
        cleared += ClearThemeBrush(merged, key, depth + 1);
    }
    return cleared;
}

// Called on the UI thread for each reported element until the resources are found.
bool ClearPageBackgroundBrush() {
    auto app = wux::Application::Current();
    if (!app) {
        return false;
    }
    int cleared = ClearThemeBrush(app.Resources(), winrt::box_value(kPageBackgroundKey), 0);
    return cleared > 0;
}

class Watcher : public winrt::implements<Watcher, IVisualTreeServiceCallback2, winrt::non_agile> {
public:
    explicit Watcher(winrt::com_ptr<IXamlDiagnostics> diagnostics) : diagnostics_(std::move(diagnostics)) {
        // Advising from the thread that set the site can hang in Advising::RunOnUIThread.
        AddRef();
        HANDLE thread = CreateThread(nullptr, 0, [](LPVOID self) -> DWORD {
            auto* watcher = static_cast<Watcher*>(self);
            HRESULT hr = watcher->diagnostics_.as<IVisualTreeService3>()->AdviseVisualTreeChange(watcher);
            if (FAILED(hr)) {
                Wh_Log(L"AdviseVisualTreeChange failed: %08X", hr);
            }
            watcher->Release();
            return 0;
        }, this, 0, nullptr);
        if (thread) {
            CloseHandle(thread);
        } else {
            Wh_Log(L"Advise thread failed: %u", GetLastError());
            Release();
        }
    }

    void Unadvise() {
        HRESULT hr = diagnostics_.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
        if (FAILED(hr)) {
            Wh_Log(L"UnadviseVisualTreeChange failed: %08X", hr);
        }
    }

private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation, VisualElement element,
                                                 VisualMutationType mutation) noexcept override {
        if (mutation != Add || GetCurrentThreadId() != g_uiThread) {
            return S_OK;
        }
        try {
            if (!brushCleared_) {
                brushCleared_ = ClearPageBackgroundBrush();
            }
            winrt::Windows::Foundation::IInspectable object;
            winrt::check_hresult(diagnostics_->GetIInspectableFromHandle(
                element.Handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(object))));
            auto dependency = object.try_as<wux::DependencyObject>();
            if (dependency) {
                if (ShouldClear(dependency, element.Type)) {
                    ClearBackground(dependency);
                }
            }
        } catch (...) {
            Wh_Log(L"Visual tree change failed: %08X", winrt::to_hresult());
        }
        return S_OK;  // An error stops further notifications.
    }

    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override {
        return S_OK;
    }

    winrt::com_ptr<IXamlDiagnostics> diagnostics_;
    bool brushCleared_ = false;  // UI thread only.
};

winrt::com_ptr<Watcher> g_watcher;

HMODULE CurrentModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&CurrentModule), &module);
    return module;
}

// {5F3B0C51-8E0B-4E39-9C1D-6A4F2D7E9B21}
constexpr CLSID kTapClsid = {0x5f3b0c51, 0x8e0b, 0x4e39, {0x9c, 0x1d, 0x6a, 0x4f, 0x2d, 0x7e, 0x9b, 0x21}};

class Tap : public winrt::implements<Tap, IObjectWithSite, winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) noexcept override try {
        if (g_watcher) {
            g_watcher->Unadvise();
            g_watcher = nullptr;
        }
        site_.copy_from(site);
        if (site_) {
            // InitializeXamlDiagnosticsEx loaded this module once more; Windhawk owns its lifetime.
            FreeLibrary(CurrentModule());
            g_watcher = winrt::make_self<Watcher>(site_.as<IXamlDiagnostics>());
        }
        return S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void** site) noexcept override {
        return site_.as(riid, site);
    }

private:
    winrt::com_ptr<IUnknown> site_;
};

struct TapFactory : winrt::implements<TapFactory, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID riid, void** object) noexcept override try {
        *object = nullptr;
        if (outer) {
            return CLASS_E_NOAGGREGATION;
        }
        return winrt::make<Tap>().as(riid, object);
    } catch (...) {
        return winrt::to_hresult();
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

// The composition diagnostics rebuild a process-wide walker without locking whenever a visual is
// added, which corrupts the heap with several UI threads. Only element mutations are needed, so
// XAML is told DisableCompositionDiag=1 (read once, inside AdviseVisualTreeChange).
using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;

LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY key, LPCWSTR subKey, DWORD options, REGSAM sam, PHKEY result) {
    LSTATUS status = RegOpenKeyExW_Original(key, subKey, options, sam, result);
    if (status != ERROR_SUCCESS && key == HKEY_LOCAL_MACHINE && subKey &&
        _wcsicmp(subKey, L"Software\\Microsoft\\XAML\\Debug") == 0) {
        return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft", options, sam, result);
    }
    return status;
}

LSTATUS WINAPI RegQueryValueExW_Hook(HKEY key, LPCWSTR name, LPDWORD reserved, LPDWORD type, LPBYTE data,
                                     LPDWORD size) {
    if (!name || _wcsicmp(name, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(key, name, reserved, type, data, size);
    }
    if (type) *type = REG_DWORD;
    if (data && (!size || *size < sizeof(DWORD))) {
        if (size) *size = sizeof(DWORD);
        return ERROR_MORE_DATA;
    }
    if (data) *reinterpret_cast<DWORD*>(data) = 1;
    if (size) *size = sizeof(DWORD);
    return ERROR_SUCCESS;
}

// Called on window creation; connects once XAML is loaded on the creating thread.
void TryInject() {
    if (g_uiThread || !GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        return;
    }
    DWORD none = 0;
    if (!g_uiThread.compare_exchange_strong(none, GetCurrentThreadId())) {
        return;
    }
    using Initialize_t = decltype(&InitializeXamlDiagnosticsEx);
    auto initialize = reinterpret_cast<Initialize_t>(
        GetProcAddress(GetModuleHandleW(L"Windows.UI.Xaml.dll"), "InitializeXamlDiagnosticsEx"));
    WCHAR location[MAX_PATH];
    if (!initialize || !GetModuleFileNameW(CurrentModule(), location, ARRAYSIZE(location))) {
        return;
    }
    HRESULT hr = HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    // The connection name is per XAML core; the first one that exists is ours.
    for (int i = 1; i <= 10000 && hr == HRESULT_FROM_WIN32(ERROR_NOT_FOUND); i++) {
        WCHAR connection[64];
        wsprintfW(connection, L"VisualDiagConnection%d", i);
        hr = initialize(connection, GetCurrentProcessId(), L"", location, kTapClsid, nullptr);
    }
    if (FAILED(hr)) {
        Wh_Log(L"InitializeXamlDiagnosticsEx failed: %08X", hr);
        g_uiThread = 0;  // No XAML core on this thread yet; retry on the next window.
    }
}

// The mod can be loaded into a running Task Manager (installed or updated): no window is created
// then, so the connection is made on the main window's thread right away. The existing tree is
// reported as added elements once advised.
void InjectIntoRunning() {
    HWND main = nullptr;
    EnumWindows([](HWND hwnd, LPARAM lp) -> BOOL {
        DWORD pid;
        GetWindowThreadProcessId(hwnd, &pid);
        WCHAR name[32];
        if (pid == GetCurrentProcessId() && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
            wcscmp(name, L"TaskManagerWindow") == 0) {
            *reinterpret_cast<HWND*>(lp) = hwnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&main));
    if (!main) {
        return;  // Not started yet; TryInject runs on window creation.
    }
    static const UINT runMessage = RegisterWindowMessageW(L"translucent-taskmgr-inject");
    DWORD thread = GetWindowThreadProcessId(main, nullptr);
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
        auto* message = reinterpret_cast<const CWPSTRUCT*>(lp);
        if (code == HC_ACTION && message->message == runMessage) {
            TryInject();
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }, nullptr, thread);
    if (!hook) {
        Wh_Log(L"Inject hook failed: %u", GetLastError());
        return;
    }
    SendMessageW(main, runMessage, 0, 0);
    UnhookWindowsHookEx(hook);
}

void Uninit() {
    if (g_watcher) {
        g_watcher->Unadvise();
        g_watcher = nullptr;
    }
}

}  // namespace xaml

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID clsid, REFIID riid, LPVOID* object) try {
    *object = nullptr;
    if (clsid != xaml::kTapClsid) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    return winrt::make<xaml::TapFactory>().as(riid, object);
} catch (...) {
    return winrt::to_hresult();
}

__declspec(dllexport) STDAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}
#pragma clang diagnostic pop

BOOL Wh_ModInit() {
    if (InitDirectWrite()) {
        HMODULE gdi = LoadLibraryW(L"gdi32full.dll");
        Wh_SetFunctionHook((void*)GetProcAddress(gdi, "ExtTextOutW"), (void*)ExtTextOutW_Hook,
                           (void**)&ExtTextOutW_Original);
        Wh_SetFunctionHook((void*)GetProcAddress(gdi, "BitBlt"), (void*)BitBlt_Hook, (void**)&BitBlt_Original);
        Wh_SetFunctionHook((void*)GetProcAddress(gdi, "StretchBlt"), (void*)StretchBlt_Hook,
                           (void**)&StretchBlt_Original);
        Wh_SetFunctionHook((void*)GetProcAddress(gdi, "GdiAlphaBlend"), (void*)GdiAlphaBlend_Hook,
                           (void**)&GdiAlphaBlend_Original);
        Wh_SetFunctionHook((void*)GetProcAddress(gdi, "GdiTransparentBlt"), (void*)GdiTransparentBlt_Hook,
                           (void**)&GdiTransparentBlt_Original);
    }
    Wh_SetFunctionHook((void*)SetLayeredWindowAttributes, (void*)SetLayeredWindowAttributes_Hook,
                       (void**)&SetLayeredWindowAttributes_Original);
    Wh_SetFunctionHook((void*)ScrollWindowEx, (void*)ScrollWindowEx_Hook, (void**)&ScrollWindowEx_Original);
    Wh_SetFunctionHook((void*)CreateFontIndirectW, (void*)CreateFontIndirectW_Hook,
                       (void**)&CreateFontIndirectW_Original);
    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook, (void**)&CreateWindowExW_Original);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (auto band = GetProcAddress(user32, "CreateWindowInBand")) {
        Wh_SetFunctionHook((void*)band, (void*)CreateWindowInBand_Hook, (void**)&CreateWindowInBand_Original);
    }
    if (auto bandEx = GetProcAddress(user32, "CreateWindowInBandEx")) {
        Wh_SetFunctionHook((void*)bandEx, (void*)CreateWindowInBandEx_Hook, (void**)&CreateWindowInBandEx_Original);
    }
    Wh_SetFunctionHook((void*)BeginPaint, (void*)BeginPaint_Hook, (void**)&BeginPaint_Original);
    Wh_SetFunctionHook((void*)GetDC, (void*)GetDC_Hook, (void**)&GetDC_Original);
    Wh_SetFunctionHook((void*)ReleaseDC, (void*)ReleaseDC_Hook, (void**)&ReleaseDC_Original);
    Wh_SetFunctionHook((void*)EndPaint, (void*)EndPaint_Hook, (void**)&EndPaint_Original);
    Wh_SetFunctionHook((void*)DwmSetWindowAttribute, (void*)DwmSetWindowAttribute_Hook,
                       (void**)&DwmSetWindowAttribute_Original);
    Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook, (void**)&SetWindowPos_Original);
    Wh_SetFunctionHook((void*)DwmExtendFrameIntoClientArea, (void*)DwmExtendFrameIntoClientArea_Hook,
                       (void**)&DwmExtendFrameIntoClientArea_Original);
    Wh_SetFunctionHook((void*)RegOpenKeyExW, (void*)xaml::RegOpenKeyExW_Hook, (void**)&xaml::RegOpenKeyExW_Original);
    Wh_SetFunctionHook((void*)RegQueryValueExW, (void*)xaml::RegQueryValueExW_Hook,
                       (void**)&xaml::RegQueryValueExW_Original);
    return TRUE;
}

void Wh_ModUninit() {
    StopRefresh();
    RemoveSubclasses();
    xaml::Uninit();
}

void Wh_ModAfterInit() {
    xaml::InjectIntoRunning();
}
