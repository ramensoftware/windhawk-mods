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
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -ldwmapi -ldwrite -ld2d1 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Gives the whole Task Manager window an acrylic backdrop, including the pages drawn with GDI
(Processes, Performance, App history, Startup apps, Users, Details, Services).

![Processes, light](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/main/screenshots/light-processes.png)
![Performance, dark](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/main/screenshots/dark-performance.png)

Requires Windows 11 22H2 or later, with transparency effects on. Like every acrylic window, it turns
opaque while inactive.

Notes:
- If the mod is enabled while Task Manager is open, the window is made one pixel wider for a moment
  to find the page shown. When it is minimized, maximized or snapped, the header of that page
  becomes transparent after the next page switch instead.
- Do not combine it with mods that also restyle Task Manager, such as translucent-windows (it sets
  the backdrop and frame of the same window) or task-manager-modernizer (it repaints the same lists).

How it works:
- Those pages live in a layered child window (NativeHWNDHost) that Task Manager only fades in. It is
  kept at opacity 1: invisible, but still the composition layer that gets mouse input over the XAML
  islands. Every GDI window inside it (DirectUI grids, list views, Performance charts) is painted into
  a 32-bit buffer instead, its alpha rebuilt (list background -> translucent tint), and copied into
  the main window, whose extended DWM frame keeps per-pixel alpha.
- Text is not drawn by GDI: ExtTextOutW calls are captured as glyph runs (same glyphs and GDI
  positions) and drawn with Direct2D as XAML does, after the alpha is rebuilt. By default the GDI text
  Task Manager creates in Segoe UI 15 px (the rows of Processes, Details and Services) uses Segoe UI
  Variable 17 px, weight 500 (a setting).
- The XAML parts (page backgrounds, header strip, Settings) are made transparent when a page of the
  content Frame is loaded (null backgrounds, so clicks still reach the GDI pages).
- Everything is undone when the mod is disabled, except the row font: fonts Task Manager already
  created keep Segoe UI Variable until it recreates them or restarts. The page backgrounds are put
  back as they were, but until Task Manager is restarted they no longer follow theme changes.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tintOpacity: 50
  $name: List background opacity
  $description: Opacity of the tint behind the lists and charts, 0 (none) to 255 (opaque)
- rowFont: true
  $name: XAML row font
  $description: Rows of Processes, Details and Services in Segoe UI Variable, as in the XAML parts
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite_3.h>
#undef GetCurrentTime  // Clashes with a member of the XAML animation headers.
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Navigation.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <optional>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace xaml {
void ClearPageBackgroundBrush();
void Restore();
void FindCurrentPage(HWND main);
void Reset();
void StopFindingPage(HWND main);
}  // namespace xaml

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
UINT kUnsubclassMessage;  // Registered in Wh_ModInit, not under the loader lock.
int g_tintAlpha = 50;   // Setting: opacity of the list background tint.
bool g_rowFont = true;  // Setting: replace the row font.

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
    bool inheritsBackground = false;  // A chart: background taken from its page (see PageBackground).
    RECT pending{};          // Drawn but not yet copied to the main window.
    int depth = 0;           // Nesting of BeginPaint/GetDC redirections.
    bool wholeDirty = false;  // GetDC drew outside the paint rect.
    HDC windowDc = nullptr;  // Real DC while a paint is redirected.
};

// Recursive: Direct2D, drawing text under the lock, calls the hooked GetDC/ReleaseDC.
std::recursive_mutex g_mutex;

// Set in Wh_ModBeforeUninit, while the hooks are still installed: from then on the subclass
// procedures, the present timer and the refresh thread stop, so nothing calls a trampoline after
// Windhawk removes the hooks (before Wh_ModUninit).
std::atomic<bool> g_unloading;

// What Task Manager itself asked for on the main window, put back on unload. UI thread.
MARGINS g_requestedMargins{};
int g_requestedBackdrop = DWMSBT_MAINWINDOW;  // Task Manager uses Mica.
bool g_addedClipChildren = false;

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

// Per-background lookup tables for RebuildAlpha, so the per-pixel loop has no divisions.
struct AlphaTables {
    BYTE coverage[3][256];  // Per channel: how far a value is from the background, 0..255.
    BYTE alpha[256];        // By coverage: tint alpha .. opaque.
    BYTE removed[3][256];   // By coverage: the background share the backdrop replaces.
};

// How far a pixel has moved from the background towards black or white, 0..255, relative to the
// most it could move that way. Text of any colour (black headings, grey captions, coloured links)
// gets its own coverage, so anti-aliased edges are unblended consistently over any backdrop.
// Averaged over the channels: one alpha cannot carry per-channel (subpixel) coverage, and taking
// the strongest channel turns any colour fringe into a saturated outline.
void BuildAlphaTables(DWORD bg, AlphaTables& t) {
    for (int ch = 0; ch < 3; ch++) {
        int b = Channel(bg, ch * 8);
        for (int v = 0; v < 256; v++) {
            int range = v < b ? b : 255 - b;
            t.coverage[ch][v] = BYTE(range > 0 ? abs(v - b) * 255 / range : 0);
        }
        for (int c = 0; c < 256; c++) {
            t.removed[ch][c] = BYTE((255 - c) * (255 - g_tintAlpha) * b / 65025);
        }
    }
    for (int c = 0; c < 256; c++) {
        t.alpha[c] = BYTE(g_tintAlpha + (255 - g_tintAlpha) * c / 255);
    }
}

// Rebuilds premultiplied alpha: background -> tint alpha, far from background -> opaque.
void RebuildAlpha(ListSurface& s, const RECT& rc) {
    // A small repainted rect can be mostly text, so the background is taken from large repaints only
    // (the rest of the buffer already holds rebuilt pixels).
    LONG area = (rc.right - rc.left) * (rc.bottom - rc.top);
    if (s.inheritsBackground) {
        // Set by the caller from the page underneath.
    } else if (!s.hasBackground || area * 2 >= s.width * s.height) {
        s.background = DominantColor(s, rc);
        s.hasBackground = true;
    }
    static thread_local AlphaTables tables;
    static thread_local DWORD tablesFor = 0xFFFFFFFF;
    if (tablesFor != s.background) {
        BuildAlphaTables(s.background, tables);
        tablesFor = s.background;
    }
    const AlphaTables& t = tables;
    for (int y = rc.top; y < rc.bottom; y++) {
        DWORD* row = s.bits + y * s.width;
        for (int x = rc.left; x < rc.right; x++) {
            DWORD c = row[x];
            int b = c & 0xFF, g = (c >> 8) & 0xFF, r = (c >> 16) & 0xFF;
            int coverage = (t.coverage[0][b] + t.coverage[1][g] + t.coverage[2][r]) / 3;
            int a = t.alpha[coverage];
            // The pixel is coverage*text + (1-coverage)*background. Shown over the backdrop it should be
            // coverage*text + (1-coverage)*(tint*background + (1-tint)*backdrop), so the premultiplied
            // colour is the pixel minus the background share that the backdrop replaces.
            int ob = b - t.removed[0][coverage], og = g - t.removed[1][coverage], orr = r - t.removed[2][coverage];
            ob = ob < 0 ? 0 : ob > a ? a : ob;
            og = og < 0 ? 0 : og > a ? a : og;
            orr = orr < 0 ? 0 : orr > a ? a : orr;
            row[x] = DWORD(a) << 24 | DWORD(orr) << 16 | DWORD(og) << 8 | DWORD(ob);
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

bool IsMainWindow(HWND hwnd);

// The main window is only changed while subclassed: its unsubclass message undoes the changes.
bool IsSubclassedMain(HWND hwnd) {
    if (!IsMainWindow(hwnd)) {
        return false;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    return g_subclassed.count(hwnd) != 0;
}

// For the windows inside it: hosts, lists and charts.
bool RootIsSubclassedMain(HWND hwnd) {
    return IsSubclassedMain(GetAncestor(hwnd, GA_ROOT));
}

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
SetLayeredWindowAttributes_t SetLayeredWindowAttributes_Original;

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hwnd, COLORREF key, BYTE alpha, DWORD flags) {
    if (!g_unloading && IsHostWindow(hwnd) && RootIsSubclassedMain(hwnd)) {
        return SetLayeredWindowAttributes_Original(hwnd, 0, kHostAlpha, LWA_ALPHA);
    }
    return SetLayeredWindowAttributes_Original(hwnd, key, alpha, flags);
}

void ApplyBackdrop(HWND hwnd);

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
    EnumChildWindows(main, [](HWND child, LPARAM param) -> BOOL {
        if (IsHostWindow(child) && IsWindowVisible(child)) {
            RECT host;
            GetWindowRect(child, &host);
            MapWindowPoints(nullptr, GetAncestor(child, GA_ROOT), (POINT*)&host, 2);
            ExcludeClipRect(reinterpret_cast<HDC>(param), host.left, host.top, host.right, host.bottom);
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(dc));
    FillClear(dc, rc);
}

void EnsureClipChildren(HWND main) {
    LONG_PTR style = GetWindowLongPtrW(main, GWL_STYLE);
    if (!(style & WS_CLIPCHILDREN)) {
        SetWindowLongPtrW(main, GWL_STYLE, style | WS_CLIPCHILDREN);
        g_addedClipChildren = true;
    }
}

void RepaintMain(HWND main, const PAINTSTRUCT* ps) {
    EnsureClipChildren(main);
    ClearMain(main, ps->hdc, ps->rcPaint);
}

// The paint rect of the main window never includes the top 38 px of the client area (under the
// title bar), so they would keep Task Manager's first white fill. The whole client area is cleared
// through an unclipped DC instead.
void ClearWholeMain(HWND main) {
    EnsureClipChildren(main);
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

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = DwmSetWindowAttribute;
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original = DwmExtendFrameIntoClientArea;

// Copies the drawn part of a list image into the main window.
void PresentNow(HWND hwnd, ListSurface& s, const RECT& rc) {
    // Hidden windows still draw: the Performance charts keep updating through GetDC on other pages.
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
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
    if (g_unloading) {
        return;
    }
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
// worker thread meanwhile. Owned by the mod: stopped and joined in Wh_ModBeforeUninit, while the
// hooks it calls through are still installed.
constexpr DWORD kRefreshDuration = 1500;  // ms
constexpr DWORD kRefreshInterval = 16;    // ms, one frame
// Started on the UI thread, stopped on Windhawk's thread: both under g_refreshLock.
std::mutex g_refreshLock;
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
    while (WaitForSingleObject(g_refreshStop, kRefreshInterval) == WAIT_TIMEOUT && !g_unloading &&
           int(g_refreshUntil - GetTickCount()) > 0) {
        RefreshAll(main);
    }
    return 0;
}

void ScheduleRefresh(HWND main) {
    std::lock_guard<std::mutex> lock(g_refreshLock);
    if (g_unloading) {
        return;  // Checked under the lock: StopRefresh cannot have run in between.
    }
    g_refreshUntil = GetTickCount() + kRefreshDuration;
    if (g_refreshThread && WaitForSingleObject(g_refreshThread, 0) == WAIT_TIMEOUT) {
        return;  // Still running; the deadline was extended.
    }
    if (g_refreshThread) {
        CloseHandle(g_refreshThread);
    }
    if (!g_refreshStop) {
        g_refreshStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_refreshStop) {
            Wh_Log(L"Refresh event failed: %u", GetLastError());
            g_refreshThread = nullptr;
            return;
        }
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
    std::lock_guard<std::mutex> lock(g_refreshLock);
    g_unloading = true;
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

// Direct calls: during unload the hooks are already removed; while hooked, the hook forces alpha 1.
void SetHostsAlpha(HWND main, BYTE alpha) {
    EnumChildWindows(main, [](HWND child, LPARAM param) -> BOOL {
        if (IsHostWindow(child)) {
            SetLayeredWindowAttributes(child, 0, BYTE(param), LWA_ALPHA);
        }
        return TRUE;
    }, alpha);
}

// The hosts are layered, so the main window's invalidation does not reach them.
void RedrawEverything(HWND main) {
    constexpr UINT kFlags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW;
    RedrawWindow(main, nullptr, nullptr, kFlags | RDW_FRAME);
    EnumChildWindows(main, [](HWND child, LPARAM) -> BOOL {
        if (IsHostWindow(child)) {
            RedrawWindow(child, nullptr, nullptr, kFlags);
        }
        return TRUE;
    }, 0);
}

// Undoes every change to the main window. UI thread, after its subclass is removed.
void FreeThreadText();

void RestoreMain(HWND main) {
    xaml::StopFindingPage(main);
    xaml::Restore();
    SetHostsAlpha(main, 255);
    // Direct calls: Windhawk removed the hooks before Wh_ModUninit.
    DwmSetWindowAttribute(main, DWMWA_SYSTEMBACKDROP_TYPE, &g_requestedBackdrop, sizeof(int));
    DwmExtendFrameIntoClientArea(main, &g_requestedMargins);
    if (g_addedClipChildren) {
        SetWindowLongPtrW(main, GWL_STYLE, GetWindowLongPtrW(main, GWL_STYLE) & ~WS_CLIPCHILDREN);
        g_addedClipChildren = false;
    }
    // Painted now; the paint hooks are already removed.
    RedrawEverything(main);
    FreeThreadText();
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kPresentTimer);
        RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
        RestoreMain(hwnd);
        return 0;
    }
    if (g_unloading && msg != WM_NCDESTROY) {
        return DefSubclassProc(hwnd, msg, wp, lp);  // Until the unsubclass message arrives.
    }
    if (msg == WM_ERASEBKGND) {
        return 1;  // Painted in RepaintMain; erasing would wipe the list images (see there).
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
            // Before Task Manager handles it: its frame change is dropped only during a refresh.
            g_refreshUntil = GetTickCount() + kRefreshDuration;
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
            xaml::StopFindingPage(hwnd);
            xaml::Restore();  // Revokes the handlers: the frames may outlive this window.
            xaml::Reset();    // A later main window in this process is set up afresh.
            break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void SchedulePresent(HWND main) {
    if (g_unloading || !IsSubclassedMain(main)) {
        return;  // Only the unsubclass message kills the timer.
    }
    if (!SetTimer(main, kPresentTimer, 0, PresentPending)) {
        PresentPending(main, 0, 0, 0);  // A list on another thread: flushed now, not held back.
    }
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
    if (!g_unloading && IsListWindow(hwnd)) {
        InvalidateRect(hwnd, nullptr, FALSE);
    }
    return result;
}

// The list image lives in the main window, so when a list (or its host) is hidden, moved or resized
// - switching pages, resizing the window - its old area must be cleared there and the lists that
// remain visible redrawn.

void ClearInMain(HWND hwnd, const RECT& screenRect) {
    if (g_unloading) {
        return;
    }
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

// On the window's own thread, when the window goes away or the mod unloads.
void FreeWindowSurface(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    if (it != g_surfaces.end() && it->second.depth == 0) {
        FreeSurface(it->second);
        g_surfaces.erase(it);
    }
}

LRESULT CALLBACK TrackSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto* old = reinterpret_cast<TrackedPosition*>(data);
    if (msg == kUnsubclassMessage) {
        RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
        delete old;
        FreeWindowSurface(hwnd);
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
            FreeWindowSurface(hwnd);  // Not mid-paint: WM_NCDESTROY does not come inside its own paint.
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
thread_local std::unordered_map<HDC, TextOps> t_text;

// thread_local destructors do not run for a thread that outlives the mod: frees the buckets now.
void FreeThreadText() {
    std::unordered_map<HDC, TextOps>().swap(t_text);
}

// Paints run on the thread that owns the list windows.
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

// Keyed by the logical font, not the HFONT: handles are deleted and reused, logical fonts are few.
// Guarded by g_mutex; released in Wh_ModUninit.
std::unordered_map<std::wstring, std::shared_ptr<IDWriteFontFace>> g_faces;

std::shared_ptr<IDWriteFontFace> FontFaceOf(HDC dc) {
    LOGFONTW logFont{};
    if (!GetObjectW(GetCurrentObject(dc, OBJ_FONT), sizeof(logFont), &logFont)) {
        return nullptr;  // Drawn by GDI instead.
    }
    // Bytes after the name's terminator are not part of the font.
    size_t nameLength = wcsnlen(logFont.lfFaceName, LF_FACESIZE);
    std::fill(logFont.lfFaceName + nameLength, logFont.lfFaceName + LF_FACESIZE, L'\0');
    std::wstring key(reinterpret_cast<const wchar_t*>(&logFont), sizeof(logFont) / sizeof(wchar_t));
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_faces.find(key);
    if (it != g_faces.end()) {
        return it->second;
    }
    IDWriteFontFace* face = nullptr;
    if (FAILED(g_gdiInterop->CreateFontFaceFromHdc(dc, &face))) {
        return nullptr;
    }
    if (_wcsicmp(logFont.lfFaceName, kRowFace) == 0) {
        face = WithWeight(face, kRowWeight);
    }
    std::shared_ptr<IDWriteFontFace> shared(face, FaceRelease());
    g_faces[key] = shared;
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
    POINT current{x, y};
    if ((align & TA_UPDATECP) && GetCurrentPositionEx(dc, &current)) {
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
// Its address range is compared with the stack: no loader lock per frame.
// uxtheme's image range, looked up until it is loaded. Atomics: any painting thread may set it.
std::atomic<const char*> g_uxThemeBegin;
std::atomic<const char*> g_uxThemeEnd;

bool CalledFromUxTheme() {
    const char* begin = g_uxThemeBegin.load(std::memory_order_acquire);
    const char* end = g_uxThemeEnd.load(std::memory_order_relaxed);
    if (!begin) {
        auto* base = reinterpret_cast<const char*>(GetModuleHandleW(L"uxtheme.dll"));
        if (!base) {
            return false;
        }
        auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
        begin = base;
        end = base + nt->OptionalHeader.SizeOfImage;
        g_uxThemeEnd.store(end, std::memory_order_relaxed);
        g_uxThemeBegin.store(begin, std::memory_order_release);
    }
    void* frames[24];
    USHORT count = RtlCaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < count; i++) {
        auto* frame = static_cast<const char*>(frames[i]);
        if (frame >= begin && frame < end) {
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

// Shared by every surface; used under g_mutex (CompositeText runs inside EndRedirect's lock).
ID2D1DCRenderTarget* g_target;
ID2D1SolidColorBrush* g_brush;

void ReleaseTextTarget() {
    if (g_brush) {
        g_brush->Release();
        g_brush = nullptr;
    }
    if (g_target) {
        g_target->Release();
        g_target = nullptr;
    }
}

void ReleaseText() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    ReleaseTextTarget();
    g_faces.clear();
    if (g_gdiInterop) g_gdiInterop->Release();
    if (g_dwrite) g_dwrite->Release();
    if (g_d2d) g_d2d->Release();
    g_gdiInterop = nullptr;
    g_dwrite = nullptr;
    g_d2d = nullptr;
}

// Draws the runs that reached a surface with Direct2D, bound to the surface's premultiplied DIB.
void CompositeText(ListSurface& s, const RECT& rc, TextOps& ops) {
    if (ops.empty()) {
        return;
    }
    ID2D1DCRenderTarget*& target = g_target;
    ID2D1SolidColorBrush*& brush = g_brush;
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
            ReleaseTextTarget();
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
            ReleaseTextTarget();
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
    auto [it, inserted] = g_surfaces.try_emplace(hwnd);
    ListSurface& s = it->second;
    if (s.depth > 0) {
        s.depth++;
        s.wholeDirty = true;
        return s.dc;
    }
    if (client.right <= 0 || client.bottom <= 0 || !EnsureSurface(s, realDc, client.right, client.bottom)) {
        if (inserted) {
            g_surfaces.erase(it);  // Nothing allocated; no entry for a window that may never be tracked.
        }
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

// A chart's own most common colour is its fill once usage passes half (memory, GPU memory), which
// would turn the empty part opaque. Its background is the one of the DirectUI page it sits on.
// Called under g_mutex.
bool PageBackground(HWND chart, DWORD* background) {
    for (HWND parent = GetParent(chart); parent; parent = GetParent(parent)) {
        auto it = g_surfaces.find(parent);
        if (it != g_surfaces.end() && it->second.hasBackground && !it->second.inheritsBackground) {
            *background = it->second.background;
            return true;
        }
    }
    return false;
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
    if (HasClass(hwnd, L"CvChartWindow")) {
        DWORD background;
        s.inheritsBackground = PageBackground(hwnd, &background);
        if (s.inheritsBackground) {
            s.background = background;
            s.hasBackground = true;
        }
    }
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
    if (!dc || g_unloading || !IsListWindow(hwnd) || !RootIsSubclassedMain(hwnd)) {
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
    if (!g_unloading && IsSubclassedMain(hwnd)) {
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
    if (!dc || !hwnd || g_unloading || !HasClass(hwnd, L"CvChartWindow") || !RootIsSubclassedMain(hwnd)) {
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

// Task Manager resets the frame margins on every theme change; the pages drawn into the main window
// vanish until it is extended again, so the main window keeps the whole client area as frame.
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hwnd, const MARGINS* margins) {
    if (!g_unloading && margins && IsMainWindow(hwnd)) {
        g_requestedMargins = *margins;  // Recorded even before the subclass (set up at creation).
        if (!IsSubclassedMain(hwnd)) {
            return DwmExtendFrameIntoClientArea_Original(hwnd, margins);
        }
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
// and DWM redraws the caption on its own, so a pure frame change is dropped while a theme-change
// refresh runs.
BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND after, int x, int y, int cx, int cy, UINT flags) {
    constexpr UINT kPureFrameChange = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER;
    if (!g_unloading && (flags & SWP_FRAMECHANGED) && (flags & kPureFrameChange) == kPureFrameChange &&
        !(flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW)) && int(g_refreshUntil - GetTickCount()) > 0 &&
        IsMainWindow(hwnd)) {
        return TRUE;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

// Task Manager sets Mica on the main window right before showing it, which is opaque until the mod
// would re-apply Acrylic on the first list paint: the open animation showed a solid dark window.
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attribute, LPCVOID value, DWORD size) {
    if (!g_unloading && attribute == DWMWA_SYSTEMBACKDROP_TYPE && value && size == sizeof(int) &&
        IsMainWindow(hwnd)) {
        g_requestedBackdrop = *static_cast<const int*>(value);
        if (!IsSubclassedMain(hwnd)) {
            return DwmSetWindowAttribute_Original(hwnd, attribute, value, size);
        }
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
    return hwnd && HasClass(hwnd, L"TaskManagerWindow");
}


using CreateFontIndirectW_t = decltype(&CreateFontIndirectW);
CreateFontIndirectW_t CreateFontIndirectW_Original;

HFONT WINAPI CreateFontIndirectW_Hook(const LOGFONTW* font) {
    if (g_unloading || !g_rowFont || !font || font->lfHeight != kRowFontHeight || _wcsicmp(font->lfFaceName, L"Segoe UI") != 0) {
        return CreateFontIndirectW_Original(font);
    }
    LOGFONTW copy = *font;
    copy.lfHeight = kServicesFontHeight;
    wcscpy_s(copy.lfFaceName, kRowFace);
    return CreateFontIndirectW_Original(&copy);
}


using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

// Subclassed from creation: until then its background is erased with the opaque class brush, which
// shows during the open animation.
// Everything else done to the main window is undone from its unsubclass message, so nothing else is
// done when this fails.
bool SubclassMain(HWND hwnd) {
    if (!SetWindowSubclass(hwnd, MainSubclass, kSubclassId, 0)) {
        Wh_Log(L"Main window subclass failed");
        return false;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    g_subclassed.insert(hwnd);
    return true;
}

// The XAML handlers are revoked from the main window's unsubclass message, so they are only added
// on a thread whose main window is subclassed: otherwise they could outlive the module.
bool MainSubclassedOnThisThread() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (HWND hwnd : g_subclassed) {
        if (IsMainWindow(hwnd) && GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId()) {
            return true;
        }
    }
    return false;
}

// Applied as soon as the main window exists, so it never shows its opaque first frames. Task
// Manager creates it through CreateWindowInBand(Ex), other windows go through CreateWindowExW.
// May run twice for one window (CreateWindowExW can reach CreateWindowInBandEx): harmless, the
// subclass entry is replaced, the set ignores the duplicate and g_brushCleared stops a second clear.
void OnWindowCreated(HWND hwnd) {
    if (g_unloading) {
        return;
    }
    if (!hwnd) {
        return;
    }
    if (IsMainWindow(hwnd) && SubclassMain(hwnd)) {
        ApplyBackdrop(hwnd);
    }
    // The application resources exist once the first island bridge is created. Only the main
    // window's own islands: g_brushes belongs to its UI thread.
    WCHAR name[64];
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 && root &&
        IsSubclassedMain(root) && GetWindowThreadProcessId(root, nullptr) == GetCurrentThreadId()) {
        xaml::ClearPageBackgroundBrush();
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
// backdrop. The theme brush they use is made transparent, and when a page of the shell's content
// Frame is loaded, the layout containers near it get a null background. A null brush, not Transparent: a transparent brush is still hit-testable and would take
// the clicks meant for the GDI pages underneath. Everything changed is recorded and put back when the
// mod is unloaded.
namespace xaml {

namespace wux = winrt::Windows::UI::Xaml;

std::wstring ClassOf(const winrt::Windows::Foundation::IInspectable& object) {
    return object ? std::wstring(winrt::get_class_name(object)) : std::wstring();
}

bool IsPageClass(const std::wstring& name) {
    return name.starts_with(L"TaskManagerApp.") && name.ends_with(L"Page");
}

// Original values, UI thread only.
struct ClearedBackground {
    winrt::weak_ref<wux::DependencyObject> element;
    wux::DependencyProperty property{nullptr};
    winrt::Windows::Foundation::IInspectable value;  // ReadLocalValue: UnsetValue if not set locally.
};
struct ClearedBrush {
    winrt::weak_ref<wux::Media::SolidColorBrush> brush;
    winrt::Windows::UI::Color color;
};
// Strong XAML references: released on the UI thread by Restore(), never by the automatic destructor
// at process exit.
[[clang::no_destroy]] std::optional<std::vector<ClearedBackground>> g_backgrounds{std::in_place};
std::vector<ClearedBrush> g_brushes;
bool g_brushCleared = false;

wux::DependencyProperty BackgroundProperty(const wux::DependencyObject& element) {
    if (element.try_as<wux::Controls::Panel>()) return wux::Controls::Panel::BackgroundProperty();
    if (element.try_as<wux::Controls::Border>()) return wux::Controls::Border::BackgroundProperty();
    if (element.try_as<wux::Controls::Control>()) return wux::Controls::Control::BackgroundProperty();
    return nullptr;
}

void ClearBackground(const wux::DependencyObject& element) {
    auto property = BackgroundProperty(element);
    if (!property || !g_backgrounds) {
        return;
    }
    std::erase_if(*g_backgrounds, [](const ClearedBackground& c) { return !c.element.get(); });
    for (auto& cleared : *g_backgrounds) {
        if (cleared.element.get() == element) {
            element.SetValue(property, nullptr);  // A page loaded again: keep the first original.
            return;
        }
    }
    g_backgrounds->push_back({winrt::make_weak(element), property, element.ReadLocalValue(property)});
    element.SetValue(property, nullptr);
}

// The layout containers near the top of each page: its root grid, the header strip (a grid holding
// the title and the CommandBar) and the Settings scroll viewer.
bool ShouldClearBelowPage(const std::wstring& type) {
    return type == L"Windows.UI.Xaml.Controls.Grid" || type == L"Windows.UI.Xaml.Controls.CommandBar" ||
           type == L"Windows.UI.Xaml.Controls.ScrollViewer";
}

void ClearBelow(const wux::DependencyObject& element, int depth) {
    if (depth > 3) {
        return;
    }
    if (depth > 0 && ShouldClearBelowPage(ClassOf(element))) {
        ClearBackground(element);
    }
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        ClearBelow(wux::Media::VisualTreeHelper::GetChild(element, i), depth + 1);
    }
}

// The grid inside the shell's ScrollViewer that holds the pages (ScrollContentPresenter > Border >
// Grid), found walking up from a page.
void ClearShellAbove(wux::DependencyObject element) {
    for (int depth = 0; depth < 12 && element; depth++) {
        auto parent = wux::Media::VisualTreeHelper::GetParent(element);
        auto grandparent = parent ? wux::Media::VisualTreeHelper::GetParent(parent) : nullptr;
        if (ClassOf(element) == L"Windows.UI.Xaml.Controls.Grid" &&
            ClassOf(parent) == L"Windows.UI.Xaml.Controls.Border" &&
            ClassOf(grandparent) == L"Windows.UI.Xaml.Controls.ScrollContentPresenter") {
            ClearBackground(element);
        }
        element = parent;
    }
}

// The pages take their opaque fill from this theme brush. It is made transparent in every theme as
// soon as the application resources exist, before any page is built, so the first frames are not
// opaque.
constexpr wchar_t kPageBackgroundKey[] = L"AppBackgroundFillColorBrush";

void ClearThemeBrush(const wux::ResourceDictionary& dictionary, const winrt::Windows::Foundation::IInspectable& key,
                     int depth) {
    if (depth > 4) {
        return;
    }
    if (dictionary.HasKey(key)) {
        if (auto brush = dictionary.Lookup(key).try_as<wux::Media::SolidColorBrush>()) {
            g_brushes.push_back({winrt::make_weak(brush), brush.Color()});
            brush.Color(winrt::Windows::UI::Color{0, 0, 0, 0});
        }
    }
    for (auto theme : dictionary.ThemeDictionaries()) {
        if (auto inner = theme.Value().try_as<wux::ResourceDictionary>()) {
            ClearThemeBrush(inner, key, depth + 1);
        }
    }
    for (auto merged : dictionary.MergedDictionaries()) {
        ClearThemeBrush(merged, key, depth + 1);
    }
}

// Called on the UI thread (window creation, page loads) until the resources exist.
void ClearPageBackgroundBrush() {
    if (g_brushCleared || !GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        return;
    }
    try {
        auto app = wux::Application::Current();
        if (!app) {
            return;
        }
        ClearThemeBrush(app.Resources(), winrt::box_value(kPageBackgroundKey), 0);
        g_brushCleared = !g_brushes.empty();
    } catch (...) {
        // No application on this thread yet: retried on the next window.
    }
}

void OnPageLoaded(const winrt::Windows::Foundation::IInspectable& page) {
    try {
        ClearPageBackgroundBrush();
        auto element = page.try_as<wux::DependencyObject>();
        if (!element || !IsPageClass(ClassOf(element))) {
            return;
        }
        ClearBelow(element, 0);
        ClearShellAbove(element);
    } catch (...) {
        Wh_Log(L"Page loaded: %08X", winrt::to_hresult());
    }
}

// Pages are shown in the shell's content Frame. Task Manager reads it through
// NavigationControl::ContentFrame() on every navigation, so the getter is hooked to find the Frame,
// which is then followed through its Navigated event. Each page is processed once it is loaded.
struct WatchedFrame {
    winrt::weak_ref<wux::Controls::Frame> frame;
    winrt::event_token navigated;
};
std::vector<WatchedFrame> g_frames;  // UI thread only.

struct PendingLoad {
    winrt::weak_ref<wux::FrameworkElement> page;
    winrt::event_token loaded;
};
std::vector<PendingLoad> g_pendingLoads;  // UI thread only; revoked on unload if still pending.

void ProcessWhenLoaded(const winrt::Windows::Foundation::IInspectable& content) {
    auto page = content.try_as<wux::FrameworkElement>();
    if (!page) {
        return;
    }
    if (page.IsLoaded()) {
        OnPageLoaded(page);
        return;
    }
    for (auto& pending : g_pendingLoads) {
        if (pending.page.get() == page) {
            return;
        }
    }
    auto token = page.Loaded([](const winrt::Windows::Foundation::IInspectable& sender, const wux::RoutedEventArgs&) {
        try {
            auto element = sender.as<wux::FrameworkElement>();
            for (auto it = g_pendingLoads.begin(); it != g_pendingLoads.end(); ++it) {
                if (it->page.get() == element) {
                    element.Loaded(it->loaded);
                    g_pendingLoads.erase(it);
                    break;
                }
            }
            OnPageLoaded(element);
        } catch (...) {
            Wh_Log(L"Loaded: %08X", winrt::to_hresult());
        }
    });
    g_pendingLoads.push_back({winrt::make_weak(page), token});
}

void WatchFrame(const wux::Controls::Frame& frame) {
    for (auto& watched : g_frames) {
        if (watched.frame.get() == frame) {
            return;
        }
    }
    auto token = frame.Navigated([](const winrt::Windows::Foundation::IInspectable&,
                                    const wux::Navigation::NavigationEventArgs& args) {
        try {
            ProcessWhenLoaded(args.Content());
        } catch (...) {
            Wh_Log(L"Navigated: %08X", winrt::to_hresult());
        }
    });
    g_frames.push_back({winrt::make_weak(frame), token});
    ProcessWhenLoaded(frame.Content());
}

// Frame ContentFrame(): the Frame is returned through a hidden result pointer.
using ContentFrame_t = void**(WINAPI*)(void* self, void** result);
ContentFrame_t ContentFrame_Original;

void** WINAPI ContentFrame_Hook(void* self, void** result) {
    void** returned = ContentFrame_Original(self, result);
    if (g_unloading) {
        return returned;
    }
    try {
        wux::Controls::Frame frame{nullptr};
        winrt::copy_from_abi(frame, *returned);
        if (frame && MainSubclassedOnThisThread()) {
            ClearPageBackgroundBrush();
            WatchFrame(frame);
        }
    } catch (...) {
        Wh_Log(L"ContentFrame: %08X", winrt::to_hresult());
    }
    return returned;
}

// Loaded into a running Task Manager, the mod has missed the navigation to the page shown, and
// ContentFrame() is not called again until the next one. The pages' MeasureOverride is (two folded
// templates cover all of them), so the Frame is found as the ancestor of the page measured. UI thread.
bool g_findFrame = false;
constexpr UINT_PTR kFindPageTimer = 0x7469;
constexpr UINT_PTR kRestoreSizeTimer = 0x746A;
constexpr UINT kFindPageTimeout = 250;
HWND g_resizedMain;
RECT g_resizedFrom;
void CALLBACK PutSizeBackNow(HWND, UINT, UINT_PTR, DWORD);

void FindFrameAbove(wux::DependencyObject element) {
    for (; element; element = wux::Media::VisualTreeHelper::GetParent(element)) {
        if (auto frame = element.try_as<wux::Controls::Frame>()) {
            g_findFrame = false;
            WatchFrame(frame);
            if (g_resizedMain) {
                SetTimer(g_resizedMain, kRestoreSizeTimer, 0, PutSizeBackNow);  // Not inside layout.
            }
            return;
        }
    }
}

// int32_t MeasureOverride(Size, Size*) of C++/WinRT's produce<Page, IFrameworkElementOverrides>, the
// ABI method XAML calls: self is the page's IFrameworkElementOverrides pointer.
using MeasureOverride_t = int32_t(WINAPI*)(void* self, winrt::Windows::Foundation::Size available, void* result);

void OnMeasure(void* self) {
    if (!g_findFrame || g_unloading) {
        return;
    }
    try {
        winrt::Windows::Foundation::IInspectable page{nullptr};
        winrt::copy_from_abi(page, self);
        if (auto element = page.try_as<wux::DependencyObject>()) {
            FindFrameAbove(element);
        }
    } catch (...) {
        Wh_Log(L"MeasureOverride: %08X", winrt::to_hresult());
    }
}

MeasureOverride_t MeasureProcesses_Original;
int32_t WINAPI MeasureProcesses_Hook(void* self, winrt::Windows::Foundation::Size available, void* result) {
    int32_t hr = MeasureProcesses_Original(self, available, result);
    OnMeasure(self);
    return hr;
}

MeasureOverride_t MeasurePerformance_Original;
int32_t WINAPI MeasurePerformance_Hook(void* self, winrt::Windows::Foundation::Size available, void* result) {
    int32_t hr = MeasurePerformance_Original(self, available, result);
    OnMeasure(self);
    return hr;
}

bool HookPageLoaded() {
    WindhawkUtils::SYMBOL_HOOK taskmgrExeHooks[] = {
        {{LR"(public: struct winrt::Windows::UI::Xaml::Controls::Frame __cdecl winrt::TaskManagerApp::implementation::NavigationControl::ContentFrame(void))"},
         &ContentFrame_Original, ContentFrame_Hook},
        // Optional, for loading into a running Task Manager. Folded: together they cover every page.
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::ProcessesPage,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &MeasureProcesses_Original, MeasureProcesses_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::PerformancePage,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &MeasurePerformance_Original, MeasurePerformance_Hook, true},
    };
    if (!WindhawkUtils::HookSymbols(GetModuleHandleW(nullptr), taskmgrExeHooks, ARRAYSIZE(taskmgrExeHooks))) {
        Wh_Log(L"Task Manager symbols not found");
        return false;
    }
    return true;
}

// Task Manager lays the XAML out again when its window is resized, but asynchronously: the window
// is made one pixel wider, and put back once the Frame is found (or after kFindPageTimeout).

void PutSizeBack() {
    HWND main = std::exchange(g_resizedMain, nullptr);
    if (!main) {
        return;
    }
    KillTimer(main, kRestoreSizeTimer);
    g_findFrame = false;
    SetWindowPos(main, nullptr, 0, 0, g_resizedFrom.right - g_resizedFrom.left,
                 g_resizedFrom.bottom - g_resizedFrom.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void CALLBACK PutSizeBackNow(HWND, UINT, UINT_PTR, DWORD) {
    PutSizeBack();
}

// Snapped: a programmatic resize may drop the snap state. user32 export, not in the SDK headers.
bool IsSnapped(HWND hwnd) {
    using IsWindowArranged_t = BOOL(WINAPI*)(HWND);
    static auto isWindowArranged = reinterpret_cast<IsWindowArranged_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "IsWindowArranged"));
    return isWindowArranged && isWindowArranged(hwnd);
}

void CALLBACK FindPageNow(HWND main, UINT, UINT_PTR id, DWORD) {
    KillTimer(main, id);
    if (g_unloading || IsIconic(main) || IsZoomed(main) || IsSnapped(main) || g_resizedMain) {
        return;  // The header turns transparent at the next page switch.
    }
    if (!SetTimer(main, kRestoreSizeTimer, kFindPageTimeout, PutSizeBackNow)) {
        return;  // Nothing would put the size back.
    }
    GetWindowRect(main, &g_resizedFrom);
    g_resizedMain = main;
    g_findFrame = true;
    // Wider, not taller: the pages sit in a ScrollViewer, unbounded vertically.
    SetWindowPos(main, nullptr, 0, 0, g_resizedFrom.right - g_resizedFrom.left + 1,
                 g_resizedFrom.bottom - g_resizedFrom.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void StopFindingPage(HWND main) {
    KillTimer(main, kFindPageTimer);
    PutSizeBack();
}

void FindCurrentPage(HWND main) {
    if (MeasureProcesses_Original && MeasurePerformance_Original) {
        SetTimer(main, kFindPageTimer, 0, FindPageNow);
    }
}

void Reset() {
    if (!g_backgrounds) {
        g_backgrounds.emplace();
    }
}

// Puts back every changed value. UI thread (the main window's unsubclass message).
void Restore() {
    if (!g_backgrounds) {
        return;  // Already restored.
    }
    // Item by item: one disconnected element must not leave the rest transparent.
    for (auto& cleared : *g_backgrounds) {
        try {
            if (auto element = cleared.element.get()) {
                if (cleared.value == wux::DependencyProperty::UnsetValue()) {
                    element.ClearValue(cleared.property);
                } else if (auto binding = cleared.value.try_as<wux::Data::BindingExpression>()) {
                    if (auto target = element.try_as<wux::FrameworkElement>()) {
                        target.SetBinding(cleared.property, binding.ParentBinding());
                    }
                } else {
                    element.SetValue(cleared.property, cleared.value);
                }
            }
        } catch (...) {
            Wh_Log(L"Background restore: %08X", winrt::to_hresult());
        }
    }
    // Reversed: a retried clear records a brush again, after it was already made transparent.
    for (auto it = g_brushes.rbegin(); it != g_brushes.rend(); ++it) {
        try {
            if (auto brush = it->brush.get()) {
                brush.Color(it->color);
            }
        } catch (...) {
            Wh_Log(L"Brush restore: %08X", winrt::to_hresult());
        }
    }
    // Each revocation on its own: XAML may be torn down, and nothing may escape the window procedure.
    for (auto& watched : g_frames) {
        try {
            if (auto frame = watched.frame.get()) {
                frame.Navigated(watched.navigated);
            }
        } catch (...) {
            Wh_Log(L"Navigated revoke: %08X", winrt::to_hresult());
        }
    }
    g_frames.clear();
    for (auto& pending : g_pendingLoads) {
        try {
            if (auto page = pending.page.get()) {
                page.Loaded(pending.loaded);
            }
        } catch (...) {
            Wh_Log(L"Loaded revoke: %08X", winrt::to_hresult());
        }
    }
    g_pendingLoads.clear();
    g_backgrounds.reset();
    g_brushes.clear();
    g_brushCleared = false;
    g_findFrame = false;
}

}  // namespace xaml

namespace {

// The mod can be loaded into a running Task Manager (enabled or updated): the main window exists
// already, so it is set up on its UI thread through a one-off WH_CALLWNDPROC hook. The pages shown
// are found through FindCurrentPage.
void SetUpRunning(HWND main) {
    if (!SubclassMain(main)) {
        return;
    }
    ApplyBackdrop(main);
    SetHostsAlpha(main, kHostAlpha);
    xaml::ClearPageBackgroundBrush();
    xaml::FindCurrentPage(main);
    RedrawEverything(main);
}

HWND FindMainWindow() {
    HWND main = nullptr;
    EnumWindows([](HWND hwnd, LPARAM lp) -> BOOL {
        DWORD pid;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId() && IsMainWindow(hwnd)) {
            *reinterpret_cast<HWND*>(lp) = hwnd;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&main));
    return main;
}

UINT kSetUpMessage;  // Registered in Wh_ModInit.

void SetUpRunningTaskManager() {
    HWND main = FindMainWindow();
    if (!main) {
        return;  // Not started yet: set up on window creation.
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
        auto* message = reinterpret_cast<const CWPSTRUCT*>(lp);
        if (code == HC_ACTION && message->message == kSetUpMessage) {
            SetUpRunning(message->hwnd);
        }
        return CallNextHookEx(nullptr, code, wp, lp);
    }, nullptr, GetWindowThreadProcessId(main, nullptr));
    if (!hook) {
        Wh_Log(L"Set-up hook failed: %u", GetLastError());
        return;
    }
    SendMessageW(main, kSetUpMessage, 0, 0);
    UnhookWindowsHookEx(hook);
}

void FreeAllSurfaces() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (auto& [hwnd, s] : g_surfaces) {
        FreeSurface(s);
    }
    g_surfaces.clear();
    g_pendingClears.clear();
}

template <typename T>
void HookExport(HMODULE module, const char* name, T hook, T* original) {
    auto target = reinterpret_cast<T>(GetProcAddress(module, name));
    if (!target) {
        Wh_Log(L"%S not found", name);
        return;
    }
    WindhawkUtils::SetFunctionHook(target, hook, original);
}

}  // namespace

BOOL Wh_ModInit() {
    kUnsubclassMessage = RegisterWindowMessageW(L"translucent-taskmgr-unsubclass");
    kSetUpMessage = RegisterWindowMessageW(L"translucent-taskmgr-setup");
    if (!kUnsubclassMessage || !kSetUpMessage) {
        Wh_Log(L"RegisterWindowMessage failed: %u", GetLastError());
        return FALSE;  // 0 would be taken for WM_NULL.
    }
    g_tintAlpha = std::clamp(Wh_GetIntSetting(L"tintOpacity"), 0, 255);
    g_rowFont = Wh_GetIntSetting(L"rowFont") != 0;
    // gdi32 forwards these to gdi32full, which every GUI process has loaded.
    HMODULE gdi = GetModuleHandleW(L"gdi32full.dll");
    if (gdi && InitDirectWrite()) {
        HookExport(gdi, "ExtTextOutW", ExtTextOutW_Hook, &ExtTextOutW_Original);
        HookExport(gdi, "BitBlt", BitBlt_Hook, &BitBlt_Original);
        HookExport(gdi, "StretchBlt", StretchBlt_Hook, &StretchBlt_Original);
        HookExport(gdi, "GdiAlphaBlend", GdiAlphaBlend_Hook, &GdiAlphaBlend_Original);
        HookExport(gdi, "GdiTransparentBlt", GdiTransparentBlt_Hook, &GdiTransparentBlt_Original);
    }
    WindhawkUtils::SetFunctionHook(SetLayeredWindowAttributes, SetLayeredWindowAttributes_Hook,
                                   &SetLayeredWindowAttributes_Original);
    WindhawkUtils::SetFunctionHook(ScrollWindowEx, ScrollWindowEx_Hook, &ScrollWindowEx_Original);
    WindhawkUtils::SetFunctionHook(CreateFontIndirectW, CreateFontIndirectW_Hook, &CreateFontIndirectW_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    HookExport(user32, "CreateWindowInBand", CreateWindowInBand_Hook, &CreateWindowInBand_Original);
    HookExport(user32, "CreateWindowInBandEx", CreateWindowInBandEx_Hook, &CreateWindowInBandEx_Original);
    WindhawkUtils::SetFunctionHook(BeginPaint, BeginPaint_Hook, &BeginPaint_Original);
    WindhawkUtils::SetFunctionHook(EndPaint, EndPaint_Hook, &EndPaint_Original);
    WindhawkUtils::SetFunctionHook(GetDC, GetDC_Hook, &GetDC_Original);
    WindhawkUtils::SetFunctionHook(ReleaseDC, ReleaseDC_Hook, &ReleaseDC_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetWindowAttribute_Hook, &DwmSetWindowAttribute_Original);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, DwmExtendFrameIntoClientArea_Hook,
                                   &DwmExtendFrameIntoClientArea_Original);
    xaml::HookPageLoaded();
    return TRUE;
}

void Wh_ModAfterInit() {
    SetUpRunningTaskManager();
}

void Wh_ModBeforeUninit() {
    StopRefresh();  // Sets g_unloading under the refresh lock; the refresh presents call trampolines.
}

void Wh_ModUninit() {
    // The refresh thread was stopped in Wh_ModBeforeUninit. Each window undoes its changes on its own
    // thread.
    RemoveSubclasses();
    FreeAllSurfaces();
    ReleaseText();
}
