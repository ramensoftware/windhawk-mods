// ==WindhawkMod==
// @id              translucent-taskmgr
// @name            Translucent Task Manager
// @description     Acrylic Task Manager: translucent DirectUI/GDI pages with XAML-quality text
// @version         1.1
// @author          Andrey Gritsay
// @github          https://github.com/Andreigr0
// @homepage        https://github.com/Andreigr0/translucent-taskmgr
// @include         taskmgr.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -ldwmapi -ldwrite -ld2d1 -lole32 -loleaut32 -lruntimeobject -luxtheme -lwindowscodecs
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Gives the whole Task Manager window an acrylic backdrop, including the pages drawn with GDI
(Processes, Performance, App history, Startup apps, Users, Details, Services).

![Processes, light](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/main/screenshots/light-processes.png)
![Performance, dark](https://raw.githubusercontent.com/Andreigr0/translucent-taskmgr/91863306dfa55b6887b15f347b7e1973dd2828b2/screenshots/dark-performance.png)

Requires Windows 11 22H2 or later, with transparency effects on. Like every acrylic window, it turns
opaque while inactive.

Notes:
- If the mod is enabled while Task Manager is open, it finds the page shown through Task Manager's
  symbols. Should they be unavailable, the window is made one pixel wider for a moment instead; when
  it is minimized, maximized or snapped, the header of that page then becomes transparent after the
  next page switch.
- Do not combine it with mods that also restyle Task Manager, such as translucent-windows (it sets
  the backdrop and frame of the same window) or task-manager-modernizer (it repaints the same lists).

How it works:
- Those pages live in a layered child window (NativeHWNDHost) that Task Manager only fades in. It is
  kept at opacity 1: invisible, but still the composition layer that gets mouse input over the XAML
  islands. Every GDI window inside it (DirectUI grids, list views, Performance charts) is painted into
  a 32-bit buffer instead, its alpha rebuilt (list background -> translucent tint), and copied into
  the main window, whose extended DWM frame keeps per-pixel alpha.
- Scroll bars follow the style of Settings and keep native input handling.
- Text normally uses DirectWrite: ExtTextOutW calls are captured as glyph runs (same glyphs and GDI
  positions) and drawn with Direct2D as XAML does, after the alpha is rebuilt. By default the GDI text
  Task Manager draws in Segoe UI 15 px (the rows of Processes, Details and Services) uses Segoe UI
  Variable 17 px, weight 500. This is a setting; the font is swapped where Task Manager selects it,
  so a change applies at once. If captured text keeps failing to reach the page, the affected
  control falls back to greyscale GDI text.
- Shift+mouse wheel scrolls the lists horizontally.
- A click on a DirectUI list (Processes, Users, ...) keeps its scroll position: DirectUI nudges it
  by a pixel or two on selection, which shows as the rows jittering.
- The XAML parts (page backgrounds, header strip, Settings) are made transparent when a page of the
  content Frame is loaded (null backgrounds, so clicks still reach the GDI pages).
- The rest of the window (navigation, header, title bar) shows the main window's own fill: the same
  tint in the colour of the lists, so the whole window has one even background (a setting).
- Everything is undone when the mod is disabled, except:
  - the page backgrounds are put back as they were, but until Task Manager is restarted they no
    longer follow theme changes;
  - list views that were given the system colours in place of "default" (black under the mod's
    alpha rebuild after a live theme switch) keep them until Task Manager sets their colours again.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- backgroundOpacity: 20
  $name: Background opacity, %
  $description: >-
    How much of the theme colour covers the acrylic, for the whole window (lists, charts, navigation,
    header, title bar), 0 (none) to 100 (opaque). Text and icons stay opaque
- rowFont: true
  $name: XAML row font
  $description: >-
    Rows of Processes, Details and Services in Segoe UI Variable, as in the XAML parts
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <wincodec.h>
#include <d2d1.h>
#include <dwrite_3.h>
#undef GetCurrentTime  // Clashes with a member of the XAML animation headers.
#if defined(__x86_64__) || defined(__i386__)
#include <emmintrin.h>
#endif
#include <winrt/base.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Navigation.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <optional>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace xaml {
constexpr UINT_PTR kFindPageTimer = 0x7469;
constexpr UINT_PTR kRestoreSizeTimer = 0x746A;
void FindPageNow(HWND main);
void PutSizeBack();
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
// Disjoint sets, guarded by g_mutex. A settings change only needs the main windows.
std::unordered_set<HWND> g_mainWindows;
std::unordered_set<HWND> g_trackedChildren;
UINT kUnsubclassMessage;  // Registered in Wh_ModInit, not under the loader lock.
UINT kRelayoutMessage;    // Posted to the main window when the row font setting changes.
UINT kFlushHeldMessage;   // Posted by g_heldTimer: paints have been held behind pending clears for a frame.
// Settings: read on the engine thread (init, settings change), used on the UI thread.
std::atomic<int> g_tintAlpha = 51;   // Opacity of the background tint, 0..255.
std::atomic<bool> g_rowFont = true;  // Replace the row font.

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
    bool hostsCharts = false;  // Performance page: device selection drawn as a dimmed backdrop.
    bool fresh = false;  // Reallocated and not yet drawn into.
    bool inheritsBackground = false;  // A chart: background taken from its page (see PageBackground).
    int tint = -1;                    // The tint alpha the image was last rebuilt with.
    RECT pending{};          // Drawn but not yet copied to the main window.
    int depth = 0;           // Nesting of BeginPaint/GetDC redirections.
    bool wholeDirty = false;  // GetDC drew outside the paint rect.
    HDC windowDc = nullptr;  // Real DC while a paint is redirected.
};

// One scroll bar as user32 lays it out (see the scroll bar section).
struct BarPart {
    RECT rect;  // In window coordinates.
    bool vertical;
    int thumbStart, thumbEnd;  // Along the bar from its start; equal when there is no thumb.
    int arrow;                 // Length of each arrow button.
};

// The scroll bars of one window (a ScrollBar control, or a list view's own) as the mod draws them.
struct ScrollBarView {
    ListSurface image;  // The whole window; only the scroll bars are shown.
    HWND panePage = nullptr;  // Index key for a horizontal DirectUI scroll control.
    BarPart parts[2];
    int count = 0;
    bool laidOut = false;   // Read by UpdateScrollBars at least once.
    DWORD activeUntil = 0;  // Shown until then after the list is used.
    DWORD hoverUntil = 0;   // Expanded until then after the pointer leaves.
    int visible = 0;        // Animated, 0..256.
    int expanded = 0;       // Animated, 0..256.
    bool animating = false;  // kScrollBarTimer runs.
    DWORD lastFrame = 0;     // When it last ran.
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
// When each main window's first paint was held behind pending clears. WM_TIMER waits while input keeps
// arriving (a splitter or chart drag), so held paints are also shown once this is a frame old.
std::unordered_map<HWND, ULONGLONG> g_clearsSince;
constexpr ULONGLONG kMaxHeldPaint = 16;
std::unordered_map<HWND, ListSurface> g_surfaces;
// Scroll bars, drawn by the mod (see the scroll bar section). Guarded by g_mutex.
std::unordered_map<HWND, ScrollBarView> g_scrollBars;
std::unordered_map<HWND, std::unordered_set<HWND>> g_paneBars;
// Windows whose captured text did not reach their image (copied in a way the hooks do not follow,
// as on some Task Manager builds): GDI draws their text, so it is never lost (see LostText).
// Guarded by g_mutex.
std::unordered_set<HWND> g_gdiTextWindows;
// Consecutive paints of a window that lost visible text. A single lost paint is normal: a page
// switch or a resize step can draw a buffer that is then discarded. Guarded by g_mutex.
std::unordered_map<HWND, int> g_lostPaints;

using ReleaseDC_t = decltype(&ReleaseDC);
ReleaseDC_t ReleaseDC_Original = ReleaseDC;  // Replaced by the hook's trampoline.
using BitBlt_t = decltype(&BitBlt);
BitBlt_t BitBlt_Original = BitBlt;  // Replaced by the hook's trampoline.

template <size_t N>
bool HasClass(HWND hwnd, const wchar_t (&className)[N]) {
    // One extra character distinguishes a longer class with the same prefix.
    WCHAR name[N + 1];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) == int(N - 1) && wcscmp(name, className) == 0;
}

bool IsHostWindow(HWND hwnd) {
    return HasClass(hwnd, L"NativeHWNDHost");
}

// Every GDI-painted window inside a DirectUI page host: the grids, the list views of Details and
// Services, the charts of Performance. They all paint into the invisible host.
bool IsListWindow(HWND hwnd) {
    for (HWND parent = GetParent(hwnd); parent; parent = GetParent(parent)) {
        if (IsHostWindow(parent)) {
            return true;
        }
    }
    return false;
}

// A chart's fresh surface taken with GetDC (see GetDC_Hook) and whether anything was copied into it.
thread_local HDC t_watchedDc;
thread_local bool t_watchedDrawn;

void FreeSurface(ListSurface& s) {
    if (s.dc && s.dc == t_watchedDc) t_watchedDc = nullptr;  // The handle can be reused.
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
    // A resize keeps the window's background: until the next large repaint, a page measured
    // afresh would leave its charts without a background (their fill then turns transparent).
    DWORD background = s.background;
    bool hasBackground = s.hasBackground, inherits = s.inheritsBackground, charts = s.hostsCharts;
    FreeSurface(s);
    s.background = background;
    s.hasBackground = hasBackground;
    s.inheritsBackground = inherits;
    s.hostsCharts = charts;
    s.fresh = true;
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
    if (!s.oldBitmap || s.oldBitmap == HGDI_ERROR) {
        Wh_Log(L"Selecting surface bitmap failed: %u", GetLastError());
        FreeSurface(s);
        return false;
    }
    s.width = width;
    s.height = height;
    return true;
}

int Channel(DWORD c, int shift) { return (c >> shift) & 0xFF; }

// How far value v has moved from background value b towards black or white, 0..255, relative to
// the most it could move that way (see BuildAlphaTables).
int ChannelCoverage(int b, int v) {
    int range = v < b ? b : 255 - b;
    return range > 0 ? abs(v - b) * 255 / range : 0;
}

// The coverage RebuildAlpha gives `color` over background `bg`: 0 is the tint, 255 opaque.
int Coverage(DWORD bg, DWORD color) {
    int sum = 0;
    for (int shift = 0; shift <= 16; shift += 8) {
        sum += ChannelCoverage(Channel(bg, shift), Channel(color, shift));
    }
    return sum / 3;
}

// The colour covering most of the region, sampled sparsely (at most about 64 x 64 points, so a
// maximized 4K list costs no more than a small one): the list background.
DWORD DominantColor(const ListSurface& s, const RECT& rc, bool page) {
    constexpr int kSamples = 64;
    int stepX = std::max<int>(7, (rc.right - rc.left) / kSamples);
    int stepY = std::max<int>(7, (rc.bottom - rc.top) / kSamples);
    std::unordered_map<DWORD, int> counts;
    std::unordered_map<DWORD, int> header;
    int headerSamples = 0;
    for (int y = rc.top; y < rc.bottom; y += stepY) {
        for (int x = rc.left; x < rc.right; x += stepX) {
            DWORD color = s.bits[y * s.width + x] & 0xFFFFFF;
            counts[color]++;
            if (page && rc.top == 0 && y < 32) {
                header[color]++;
                ++headerSamples;
            }
        }
    }
    DWORD best = 0xFFFFFF;
    int bestCount = -1;
    DWORD neutral = 0;
    int neutralCount = 0;
    int samples = 0;
    for (auto& [color, count] : counts) {
        samples += count;
        if ((color & 0xFFFF) == (color >> 8) && count > neutralCount) {
            neutral = color;
            neutralCount = count;
        }
        if (count > bestCount) {
            best = color;
            bestCount = count;
        }
    }
    // Expanded Users rows have their own lighter fill. The fixed header
    // still contains the page colour even when no empty rows are left.
    // In the light theme the header is the darker one (F6 over white rows):
    // taken as the background it would turn the rows opaque white, so it is
    // used only when the rows stay closer to the tint than the other way round.
    for (auto [color, count] : header) {
        if ((color & 0xFFFF) == (color >> 8) && count * 2 > headerSamples &&
            counts[color] * 32 >= samples && Coverage(color, best) <= Coverage(best, color)) {
            return color;
        }
    }
    if (page && rc.top > 0 && s.hasBackground) {
        return s.background;
    }
    // Processes and Users can scroll the name column out of view. The
    // coloured heat map then outnumbers the actual, neutral page fill.
    if (neutralCount * 10 >= samples && neutralCount > 0) {
        return neutral;
    }
    return best;
}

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
void BuildAlphaTables(DWORD bg, int tint, AlphaTables& t) {
    for (int ch = 0; ch < 3; ch++) {
        int b = Channel(bg, ch * 8);
        for (int v = 0; v < 256; v++) {
            t.coverage[ch][v] = BYTE(ChannelCoverage(b, v));
        }
        for (int c = 0; c < 256; c++) {
            t.removed[ch][c] = BYTE((255 - c) * (255 - tint) * b / 65025);
        }
    }
    for (int c = 0; c < 256; c++) {
        t.alpha[c] = BYTE(tint + (255 - tint) * c / 255);
    }
}

// Selection/hover fills: at most this far from the page grey, shown this much stronger.
constexpr int kSubtleFillRange = 24;
constexpr int kSubtleFillGain = 2;
constexpr int kSubtleFillMax = 32;

// Rebuilds premultiplied alpha: background -> tint alpha, far from background -> opaque.
// Replaces the run of `in` starting at x with `out`, four pixels at a time; returns where it ends.
// Most of a repaint is such runs (the page background), so this is most of RebuildAlpha's work.
int RepeatRun(DWORD* row, int x, int end, DWORD in, DWORD out) {
#if defined(__x86_64__) || defined(__i386__)
    const __m128i want = _mm_set1_epi32(int(in)), put = _mm_set1_epi32(int(out));
    for (; x + 4 <= end; x += 4) {
        __m128i v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row + x));
        if (_mm_movemask_epi8(_mm_cmpeq_epi32(v, want)) != 0xFFFF) break;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(row + x), put);
    }
#endif
    for (; x < end && row[x] == in; ++x) row[x] = out;
    return x;
}

void RebuildAlpha(HWND hwnd, ListSurface& s, const RECT& rc) {
    // A small repainted rect can be mostly text, so the background is taken from large repaints only
    // (the rest of the buffer already holds rebuilt pixels).
    LONG area = (rc.right - rc.left) * (rc.bottom - rc.top);
    if (!s.inheritsBackground && (!s.hasBackground || area * 2 >= s.width * s.height)) {
        s.background = DominantColor(s, rc, HasClass(hwnd, L"DirectUIHWND"));
        s.hasBackground = true;
    }
    int tint = g_tintAlpha;  // One value for the whole rebuild: the setting can change meanwhile.
    s.tint = tint;
    if (tint == 255) {
        // Fully opaque: RGB is unchanged. The simple loop can be vectorized.
        for (int y = rc.top; y < rc.bottom; ++y) {
            DWORD* row = s.bits + y * s.width;
            for (int x = rc.left; x < rc.right; ++x) row[x] |= 0xFF000000u;
        }
        return;
    }
    static thread_local AlphaTables tables;
    static thread_local DWORD tablesFor = 0xFFFFFFFF;
    static thread_local int tablesTint = -1;
    if (tablesFor != s.background || tablesTint != tint) {
        BuildAlphaTables(s.background, tint, tables);
        tablesFor = s.background;
        tablesTint = tint;
    }
    const AlphaTables& t = tables;
    // On the Performance page, selection and hover fills differ from a neutral page by a few
    // levels (F6 on white). Unblended like text they would all but vanish; shown as a dimmed
    // (or, on a dark page, lit) backdrop they read like the navigation's selection. Only runs
    // qualify: anti-aliased glyph fringes don't.
    int pageGrey = Channel(s.background, 0);
    bool neutralPage = s.hostsCharts && s.background == RGB(pageGrey, pageGrey, pageGrey);
    int tintGrey = pageGrey * tint / 255;
    // Runs of one colour (the background, row fills) are most of the pixels: the previous result is
    // reused (a maximized 4K page is rebuilt on every scroll step).
    DWORD lastIn = 0, lastOut = 0;
    bool haveLast = false;
    for (int y = rc.top; y < rc.bottom; y++) {
        DWORD* row = s.bits + y * s.width;
        for (int x = rc.left; x < rc.right; x++) {
            DWORD c = row[x];
            if (haveLast && c == lastIn) {
                row[x] = lastOut;
                x = RepeatRun(row, x + 1, rc.right, lastIn, lastOut) - 1;
                continue;
            }
            bool run = (haveLast && ((lastIn ^ c) & 0xFFFFFF) == 0) ||
                       (x + 1 < rc.right && ((row[x + 1] ^ c) & 0xFFFFFF) == 0);
            lastIn = c;
            int b = c & 0xFF, g = (c >> 8) & 0xFF, r = (c >> 16) & 0xFF;
            int delta = b - pageGrey;
            if (neutralPage && run && b == g && b == r && delta != 0 && std::abs(delta) <= kSubtleFillRange) {
                int dim = std::min(kSubtleFillMax, std::abs(delta) * kSubtleFillGain);
                int a = tint + dim * (255 - tint) / 255;
                int v = tintGrey * (255 - dim) / 255 + (delta > 0 ? dim : 0);
                row[x] = lastOut = DWORD(a) << 24 | DWORD(v) * 0x010101u;
                haveLast = true;
                continue;
            }
            int coverage = (t.coverage[0][b] + t.coverage[1][g] + t.coverage[2][r]) / 3;
            int a = t.alpha[coverage];
            // The pixel is coverage*text + (1-coverage)*background. Shown over the backdrop it should be
            // coverage*text + (1-coverage)*(tint*background + (1-tint)*backdrop), so the premultiplied
            // colour is the pixel minus the background share that the backdrop replaces.
            int ob = b - t.removed[0][coverage], og = g - t.removed[1][coverage], orr = r - t.removed[2][coverage];
            ob = ob < 0 ? 0 : ob > a ? a : ob;
            og = og < 0 ? 0 : og > a ? a : og;
            orr = orr < 0 ? 0 : orr > a ? a : orr;
            row[x] = lastOut = DWORD(a) << 24 | DWORD(orr) << 16 | DWORD(og) << 8 | DWORD(ob);
            haveLast = true;
        }
    }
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
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    return g_mainWindows.contains(hwnd);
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

// The rest of the window (navigation, header, title bar, the XAML pages) is tinted like the lists,
// in their colour, so the setting covers the whole window evenly. Until a list has painted, the
// colour follows the window's theme.
constexpr DWORD kNoColor = 0xFFFFFFFF;
constexpr DWORD kDarkPageColor = 0x191919;
std::atomic<DWORD> g_pageColor = kNoColor;  // Background of the last DirectUI page painted.
std::atomic<bool> g_darkTheme = false;      // The window's dark mode (DWMWA_USE_IMMERSIVE_DARK_MODE).

DWORD WindowColor() {
    DWORD color = g_pageColor;
    return color != kNoColor ? color : g_darkTheme ? kDarkPageColor : 0xFFFFFF;
}

DWORD TintPixel(DWORD background);

// DWM composites the caption buttons below the extended client surface. An opaque
// client fill hides them. Let DWM paint the solid colour behind its own glyphs.
COLORREF g_captionColor = DWMWA_COLOR_DEFAULT;
namespace comp = winrt::Windows::UI::Composition;
struct DesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
};
[[clang::no_destroy]] comp::Desktop::DesktopWindowTarget g_captionLayer{nullptr};
// Caption state: main window's UI thread only, like g_captionLayer.
HWND g_transparentBridge;
SIZE g_captionSize;
DWORD g_captionPixel;
bool g_captionZoomed;

// DWM keeps the caption glyphs below the client. Leave their actual theme masks
// clear in the tint rather than drawing duplicate buttons over the system ones.
struct CaptionMask {
    int width, height;
    BYTE alpha[48 * 48];
};
struct CaptionMasks {
    UINT dpi;
    CaptionMask close, maximize, minimize, restore;
};
CaptionMasks g_masks{};

bool ReadCaptionMask(HTHEME theme, IWICBitmapSource* image, int part, CaptionMask& mask) {
    RECT rc{};
    // DWMWINDOW atlas: four vertical states, each with a one-pixel gutter.
    if (FAILED(GetThemeRect(theme, part, 0, 8002, &rc))) {
        return false;
    }
    WICRect area{rc.left + 1, rc.top + 1, rc.right - rc.left - 2, (rc.bottom - rc.top) / 4 - 2};
    if (area.Width < 1 || area.Height < 1 || area.Width > 48 || area.Height > 48) {
        return false;
    }
    DWORD pixels[48 * 48];
    if (FAILED(image->CopyPixels(&area, area.Width * 4, sizeof(pixels), reinterpret_cast<BYTE*>(pixels)))) {
        return false;
    }
    mask.width = area.Width;
    mask.height = area.Height;
    for (int i = 0; i < area.Width * area.Height; ++i) {
        mask.alpha[i] = BYTE(pixels[i] >> 24);
    }
    return true;
}

bool LoadCaptionMasks(HTHEME theme, HMODULE file, UINT dpi) {
    void* bytes = nullptr;
    DWORD length = 0;
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::com_ptr<IWICStream> stream;
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::com_ptr<IWICBitmapSource> image;
    if (FAILED(GetThemeStream(theme, 0, 0, 213, &bytes, &length, file)) ||
        FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->CreateStream(stream.put())) ||
        FAILED(stream->InitializeFromMemory(static_cast<BYTE*>(bytes), length)) ||
        FAILED(factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.put())) ||
        FAILED(decoder->GetFrame(0, frame.put())) ||
        FAILED(WICConvertBitmapSource(GUID_WICPixelFormat32bppBGRA, frame.get(), image.put()))) {
        return false;
    }
    // CTopLevelWindow::CreateGlyphsFromAtlas and UpdateButtonVisuals: four DPI buckets.
    int scale = (dpi >= 120) + (dpi >= 144) + (dpi >= 192);
    return ReadCaptionMask(theme, image.get(), 11 + scale, g_masks.close) &&
           ReadCaptionMask(theme, image.get(), 19 + scale, g_masks.maximize) &&
           ReadCaptionMask(theme, image.get(), 23 + scale, g_masks.minimize) &&
           ReadCaptionMask(theme, image.get(), 27 + scale, g_masks.restore);
}

void EnsureCaptionMasks(UINT dpi) {
    if (g_masks.dpi == dpi) {
        return;
    }
    g_masks = {};
    WCHAR path[MAX_PATH];
    HMODULE file = SUCCEEDED(GetCurrentThemeName(path, MAX_PATH, nullptr, 0, nullptr, 0))
                       ? LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE)
                       : nullptr;
    HTHEME theme = OpenThemeData(nullptr, L"DWMWINDOW");
    if (!file || !theme || !LoadCaptionMasks(theme, file, dpi)) {
        Wh_Log(L"System caption masks unavailable at %u DPI", dpi);
    }
    if (theme) CloseThemeData(theme);
    if (file) FreeLibrary(file);
    g_masks.dpi = dpi;
}

void UncoverGlyph(ListSurface& strip, const CaptionMask& mask, int center, int top) {
    int left = center - mask.width / 2;
    if (left < 0 || top < 0 || left + mask.width > strip.width || top + mask.height > strip.height) {
        return;
    }
    for (int y = 0; y < mask.height; ++y) {
        for (int x = 0; x < mask.width; ++x) {
            if (mask.alpha[y * mask.width + x] > 12) {
                strip.bits[(top + y) * strip.width + left + x] = 0;
            }
        }
    }
}

void UncoverCaption(HWND main, ListSurface& strip) {
    UINT dpi = GetDpiForWindow(main);
    EnsureCaptionMasks(dpi);
    TITLEBARINFOEX info{sizeof(info)};
    if (!SendMessageW(main, WM_GETTITLEBARINFOEX, 0, reinterpret_cast<LPARAM>(&info))) {
        return;
    }
    auto uncover = [&](int index, const CaptionMask& mask, int adjustment) {
        RECT r = info.rgrect[index];
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&r), 2);
        if (!mask.width) {
            // No theme masks (undocumented atlas, third-party style): keep the whole button clear.
            for (int y = std::max(0L, r.top); y < std::min(LONG(strip.height), r.bottom); ++y) {
                for (int x = std::max(0L, r.left); x < std::min(LONG(strip.width), r.right); ++x) {
                    strip.bits[y * strip.width + x] = 0;
                }
            }
            return;
        }
        UncoverGlyph(strip, mask, (r.left + r.right) / 2 + adjustment, (r.bottom - r.top - mask.height) / 2);
    };
    uncover(2, g_masks.minimize, 1);
    uncover(3, IsZoomed(main) ? g_masks.restore : g_masks.maximize, 0);
    uncover(5, g_masks.close, -1);
}

constexpr wchar_t kTitleBridgeClass[] = L"Windows.UI.Composition.DesktopWindowContentBridge";

void RestoreTitleBridge(HWND main) {
    HWND bridge = std::exchange(g_transparentBridge, nullptr);
    if (bridge && GetParent(bridge) == main && HasClass(bridge, kTitleBridgeClass)) {
        auto style = GetWindowLongPtrW(bridge, GWL_EXSTYLE);
        SetLastError(0);
        if (!SetWindowLongPtrW(bridge, GWL_EXSTYLE, style & ~WS_EX_TRANSPARENT) && GetLastError()) {
            Wh_Log(L"Restoring title bridge failed: %u", GetLastError());
        }
    }
}

void RemoveCaptionLayer() {
    if (g_captionLayer) {
        try {
            g_captionLayer.Close();
        } catch (...) {
            Wh_Log(L"Caption layer removal failed: %08X", winrt::to_hresult());
        }
        g_captionLayer = nullptr;
    }
    g_captionSize = {};
}

void AttachCaptionTarget(const comp::Compositor& compositor, HWND hwnd, comp::Desktop::DesktopWindowTarget& target) {
    if (!target) {
        constexpr GUID iid{0x29e691fa, 0x4567, 0x4dca, {0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07}};
        winrt::com_ptr<DesktopInterop> interop;
        winrt::check_hresult(winrt::get_unknown(compositor)->QueryInterface(iid, interop.put_void()));
        winrt::check_hresult(interop->CreateDesktopWindowTarget(hwnd, FALSE, winrt::put_abi(target)));
    }
}

void ComposeCaption(HWND main, ListSurface& strip, int iconArea, DWORD pixel) {
    comp::Compositor compositor = g_captionLayer ? g_captionLayer.Compositor() : comp::Compositor();
    AttachCaptionTarget(compositor, main, g_captionLayer);
    auto root = compositor.CreateContainerVisual();
    root.RelativeSizeAdjustment({1, 1});
    DWORD color = WindowColor();
    auto brush = compositor.CreateColorBrush({BYTE(pixel >> 24), BYTE(color >> 16), BYTE(color >> 8), BYTE(color)});
    auto children = root.Children();
    for (int y = 0; y < strip.height; ++y) {
        DWORD* row = strip.bits + strip.width * y;
        for (int x = 0; x < strip.width;) {
            if (!row[x]) {
                ++x;
                continue;
            }
            int start = x;
            while (x < strip.width && row[x]) ++x;
            auto span = compositor.CreateSpriteVisual();
            span.Brush(brush);
            bool right = start > iconArea;
            bool stretch = !right && x > iconArea;
            span.RelativeOffsetAdjustment({right ? 1.f : 0.f, 0, 0});
            span.Offset({float(start - (right ? strip.width : 0)), float(y), 0});
            span.RelativeSizeAdjustment({stretch ? 1.f : 0.f, 0});
            span.Size({float(x - start - (stretch ? strip.width : 0)), 1});
            children.InsertAtTop(span);
        }
    }
    g_captionLayer.Root(root);
}

HWND FindTitleBridge(HWND main, int height, RECT& r) {
    HWND bridge = nullptr;
    while ((bridge = FindWindowExW(main, bridge, kTitleBridgeClass, nullptr))) {
        if (!IsWindowVisible(bridge) || !GetWindowRect(bridge, &r)) continue;
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&r), 2);
        if (r.top < 0 || r.top >= height || r.bottom <= r.top || r.right <= r.left) continue;
        return bridge;
    }
    return nullptr;
}

// Without WS_EX_TRANSPARENT the search/title island clips the bottom composition
// visual even where its XAML is clear. Leave the input windows above it alone.
void PrepareTitleBridge(HWND main, int height) {
    if (g_transparentBridge && GetParent(g_transparentBridge) == main) return;
    RECT r{};
    HWND bridge = FindTitleBridge(main, height, r);
    if (!bridge) return;
    auto style = GetWindowLongPtrW(bridge, GWL_EXSTYLE);
    if (style & WS_EX_TRANSPARENT) return;
    SetLastError(0);
    if (SetWindowLongPtrW(bridge, GWL_EXSTYLE, style | WS_EX_TRANSPARENT) || !GetLastError()) {
        g_transparentBridge = bridge;
    } else {
        Wh_Log(L"Title bridge transparency failed: %u", GetLastError());
    }
}

void UpdateCaptionLayer(HWND main) {
    DWORD pixel = TintPixel(WindowColor());
    if (!(pixel >> 24) || (pixel >> 24) == 255) {
        RestoreTitleBridge(main);
        RemoveCaptionLayer();
        return;
    }
    RECT client{}, buttons{};
    if (!GetClientRect(main, &client) || client.right <= 0 ||
        FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) ||
        buttons.bottom <= 0) {
        return;
    }
    SIZE size{client.right, buttons.bottom + 1};
    PrepareTitleBridge(main, size.cy);
    bool zoomed = IsZoomed(main) != FALSE;
    if (g_captionLayer && g_captionSize.cy == size.cy && g_captionPixel == pixel &&
        g_captionZoomed == zoomed && g_masks.dpi == GetDpiForWindow(main)) {
        return;
    }
    ListSurface strip{};
    if (!EnsureSurface(strip, nullptr, size.cx, size.cy)) {
        return;
    }
    int iconArea = std::min<int>(size.cx, MulDiv(60, GetDpiForWindow(main), 96));
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    bool copied = dc && BitBlt_Original(strip.dc, 0, 0, iconArea, size.cy, dc, 0, 0, SRCCOPY) && GdiFlush();
    if (dc) ReleaseDC_Original(main, dc);
    for (int y = 0; y < size.cy; ++y) {
        DWORD* line = strip.bits + y * size.cx;
        for (int x = 0; x < iconArea; ++x) {
            line[x] = copied && (line[x] >> 24) && line[x] != line[iconArea - 1] ? 0 : pixel;
        }
        std::fill(line + iconArea, line + size.cx, pixel);
    }
    UncoverCaption(main, strip);
    try {
        ComposeCaption(main, strip, iconArea, pixel);
        g_captionSize = size;
        g_captionPixel = pixel;
        g_captionZoomed = zoomed;
    } catch (...) {
        Wh_Log(L"Caption layer update failed: %08X", winrt::to_hresult());
        RemoveCaptionLayer();
    }
    FreeSurface(strip);
}

void UpdateCaptionColor(HWND main) {
    DWORD bg = WindowColor();
    COLORREF color = g_tintAlpha == 255 ? RGB(Channel(bg, 16), Channel(bg, 8), Channel(bg, 0))
                                       : DWMWA_COLOR_DEFAULT;
    if (color == g_captionColor) {
        return;
    }
    COLORREF previous = g_captionColor;
    g_captionColor = color;  // The attribute change can itself trigger a frame paint.
    HRESULT hr = DwmSetWindowAttribute(main, DWMWA_CAPTION_COLOR, &color, sizeof(color));
    if (FAILED(hr)) {
        g_captionColor = previous;
        Wh_Log(L"Caption colour failed: %08X", hr);
    }
}

// The window colour at the tint alpha, premultiplied. Under the extended DWM frame it is blended over
// the backdrop; at 0 it is transparent black, the backdrop alone. GDI fills write no alpha, so the
// pixel is copied from a 32-bit bitmap.
void FillClear(HDC dc, const RECT& rc) {
    DWORD pixel = TintPixel(WindowColor());
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), 1, 1, 1, 32, BI_RGB};
    if (!StretchDIBits(dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, 0, 0, 1, 1, &pixel, &info,
                       DIB_RGB_COLORS, SRCCOPY)) {
        FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }
}

// The main window fills its client area with opaque GDI colour, which under the DWM frame adds to
// the backdrop (white turns everything white). Its paint is replaced by transparent black; it clips
// its children so the lists are not painted over.
void ClearMain(HWND main, HDC dc, const RECT& rc) {
    UpdateCaptionColor(main);
    if (g_tintAlpha) {
        RECT buttons{};
        if (SUCCEEDED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) &&
            buttons.bottom > 0) {
            RECT strip = rc;
            strip.bottom = std::min(strip.bottom, buttons.bottom + 1);
            if (strip.bottom > strip.top) {
                FillRect(dc, &strip, (HBRUSH)GetStockObject(BLACK_BRUSH));
                ExcludeClipRect(dc, strip.left, strip.top, strip.right, strip.bottom);
            }
        }
    }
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

// The frame paint draws the caption strip (under the extended frame, inside the client area, a pixel
// lower than the caption buttons) in transparent black around the app icon, which wiped the tint
// there. The tint is put back under what it drew: read back, blended under, written again. Only
// pixels less opaque than the tint are blended, so a strip already tinted (the frame was not
// repainted, or the rows below it) is left as it is. Rare: frame and main window paints only.
void TintCaption(HWND main) {
    if (g_captionLayer || g_captionColor != DWMWA_COLOR_DEFAULT || !g_tintAlpha) {
        return;
    }
    RECT caption{};
    if (FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &caption, sizeof(caption)))) {
        return;
    }
    RECT client;
    if (!GetClientRect(main, &client) || caption.bottom <= 0 || client.right <= 0) {
        return;
    }
    int margin = MulDiv(4, GetDpiForWindow(main), 96);
    int width = client.right, height = std::min<int>(caption.bottom + margin, client.bottom);
    DWORD tint = TintPixel(WindowColor());
    int tintAlpha = Channel(tint, 24);
    if (!tintAlpha || height <= 0) {
        return;  // No tint: transparent black is already right.
    }
    ListSurface strip;
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"TintCaption: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (EnsureSurface(strip, dc, width, height)) {
        if (!BitBlt_Original(strip.dc, 0, 0, width, height, dc, 0, 0, SRCCOPY) || !GdiFlush()) {
            Wh_Log(L"TintCaption: caption read failed");
            FreeSurface(strip);
            ReleaseDC_Original(main, dc);
            return;
        }
        for (DWORD* p = strip.bits; p < strip.bits + width * height; ++p) {
            if (Channel(*p, 24) >= tintAlpha) {
                continue;
            }
            int keep = 255 - Channel(*p, 24);
            DWORD out = 0;
            for (int shift = 0; shift < 32; shift += 8) {
                out |= DWORD(std::min(255, Channel(*p, shift) + Channel(tint, shift) * keep / 255)) << shift;
            }
            *p = out;
        }
        if (!BitBlt_Original(dc, 0, 0, width, height, strip.dc, 0, 0, SRCCOPY)) {
            Wh_Log(L"TintCaption: caption write failed");
        }
    }
    FreeSurface(strip);
    ReleaseDC_Original(main, dc);
}

SIZE g_clearedSize{};  // Client size at the last clearing of the main window. UI thread.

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
        g_clearedSize = {client.right, client.bottom};
    }
    ReleaseDC_Original(main, dc);
}

// Dragging the top edge up also exposes pixels under the search/title island.
// The composition layer ends at the caption buttons, short of the island's bottom.
void RepairTitleBand(HWND main, HDC dc) {
    RECT buttons{}, title{};
    if (!g_tintAlpha || FAILED(DwmGetWindowAttribute(main, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) ||
        buttons.bottom <= 0 || !FindTitleBridge(main, buttons.bottom + 1, title)) {
        return;
    }
    title.top = buttons.bottom + 1;
    if (title.bottom > title.top) {
        FillClear(dc, title);
    }
}

// While the frame is dragged, avoid clearing the entire client area on every paint.
void ClearGrownArea(HWND main) {
    RECT client;
    if (!GetClientRect(main, &client)) {
        return;
    }
    SIZE old = g_clearedSize;
    if (client.right <= old.cx && client.bottom <= old.cy) {
        g_clearedSize = {client.right, client.bottom};
        return;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"ClearGrownArea: GetDCEx failed: %u", GetLastError());
        return;
    }
    if (client.bottom > old.cy) RepairTitleBand(main, dc);
    if (client.right > old.cx) {
        ClearMain(main, dc, {old.cx, 0, client.right, client.bottom});
    }
    if (client.bottom > old.cy) {
        ClearMain(main, dc, {0, old.cy, std::min(old.cx, client.right), client.bottom});
    }
    g_clearedSize = {client.right, client.bottom};
    ReleaseDC_Original(main, dc);
}

// Maintain the index on layout, not once per chart on every frame. Under g_mutex.
void SetPanePage(HWND bar, ScrollBarView& view, HWND page) {
    if (view.panePage == page) return;
    if (auto old = g_paneBars.find(view.panePage); old != g_paneBars.end()) {
        old->second.erase(bar);
        if (old->second.empty()) g_paneBars.erase(old);
    }
    view.panePage = page;
    if (page) g_paneBars[page].insert(bar);
}

// Performance has two panes in one DirectUI window. A wide chart moves
// behind the device list; its horizontal bar marks the actual viewport.
// Use the same bounds for painting, reserving and clearing the chart.
void ClipChartToPane(HWND chart, RECT& screen) {
    HWND page = GetParent(GetParent(chart));
    auto bars = g_paneBars.find(page);
    if (bars == g_paneBars.end()) return;
    for (HWND bar : bars->second) {
        if (!IsWindowVisible(bar) || GetParent(GetParent(bar)) != page) continue;
        RECT track;
        if (GetWindowRect(bar, &track) && screen.right > track.left && screen.left < track.right) {
            screen.left = std::max(screen.left, track.left);
            screen.right = std::min(screen.right, track.right);
            screen.bottom = std::min(screen.bottom, track.top);
            break;
        }
    }
}

// Child windows paint their own image (Details: list view inside the DirectUI page), so a parent's
// image must not cover them.
void ExcludeChildren(HDC dc, HWND list, HWND main, std::vector<HWND>* movedCharts) {
    for (HWND child = GetWindow(list, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
        if (!IsWindowVisible(child)) {
            continue;
        }
        RECT rc;
        GetWindowRect(child, &rc);
        if (HWND chart = GetWindow(child, GW_CHILD); chart && HasClass(chart, L"CvChartWindow")) {
            ClipChartToPane(chart, rc);
            if (IsRectEmpty(&rc)) {
                continue;
            }
            if (movedCharts) {
                for (; chart; chart = GetWindow(chart, GW_HWNDNEXT)) {
                    if (HasClass(chart, L"CvChartWindow")) movedCharts->push_back(chart);
                }
            }
        }
        MapWindowPoints(nullptr, main, (POINT*)&rc, 2);
        ExcludeClipRect(dc, rc.left, rc.top, rc.right, rc.bottom);
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR);
void FlushHeldPaints(HWND main);

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = DwmSetWindowAttribute;
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original = DwmExtendFrameIntoClientArea;

// The main DC bypasses child clipping. Scrolled charts can be entirely above
// the page even though their windows still have WS_VISIBLE.
bool ClipToParents(HWND hwnd, HWND main, RECT& rect) {
    for (HWND parent = GetParent(hwnd); parent && parent != main; parent = GetParent(parent)) {
        RECT client;
        if (!GetClientRect(parent, &client)) {
            return false;
        }
        MapWindowPoints(parent, main, reinterpret_cast<POINT*>(&client), 2);
        if (!IntersectRect(&rect, &rect, &client)) {
            return false;
        }
    }
    return true;
}

void PresentMovedCharts(const std::vector<HWND>& charts);

// Copies the drawn part of a list image into the main window.
void PresentNow(HWND hwnd, ListSurface& s, const RECT& rc, bool includeCharts = true) {
    // Hidden windows still draw: the Performance charts keep updating through GetDC on other pages.
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    POINT offset{};
    MapWindowPoints(hwnd, main, &offset, 1);
    RECT dst = rc;
    OffsetRect(&dst, offset.x, offset.y);
    if (HasClass(hwnd, L"CvChartWindow")) {
        RECT viewport;
        if (!GetWindowRect(hwnd, &viewport)) {
            return;
        }
        ClipChartToPane(hwnd, viewport);
        if (IsRectEmpty(&viewport)) {
            return;
        }
        MapWindowPoints(nullptr, main, reinterpret_cast<POINT*>(&viewport), 2);
        if (!IntersectRect(&dst, &dst, &viewport)) {
            return;
        }
    }
    if (!ClipToParents(hwnd, main, dst)) {
        return;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return;
    }
    std::vector<HWND> charts;
    ExcludeChildren(dc, hwnd, main, includeCharts && HasClass(hwnd, L"DirectUIHWND") ? &charts : nullptr);
    BitBlt_Original(dc, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top, s.dc,
                    dst.left - offset.x, dst.top - offset.y, SRCCOPY);
    ReleaseDC_Original(main, dc);
    if (!charts.empty()) PresentMovedCharts(charts);
}

// DirectUI scrolls the chart containers without asking chartv to draw.
// Fill the holes excluded above from the last completed chart images now,
// rather than leaving slices of the old frame until the next data sample.
void PresentMovedCharts(const std::vector<HWND>& charts) {
    for (HWND chart : charts) {
        auto it = g_surfaces.find(chart);
        if (it == g_surfaces.end() || !IsWindowVisible(chart)) continue;
        auto& image = it->second;
        if (image.depth || !image.dc) continue;
        RECT client;
        if (GetClientRect(chart, &client) && client.right == image.width && client.bottom == image.height) {
            PresentNow(chart, image, client, false);
        }
    }
}

// A ScrollBar control is drawn whole; a window with scroll bars only outside its client area.
bool IsScrollBarControl(HWND hwnd) {
    return HasClass(hwnd, L"ScrollBar");
}

// The client area of `hwnd` in its window coordinates.
RECT ClientInWindow(HWND hwnd) {
    RECT window, client;
    GetWindowRect(hwnd, &window);
    GetClientRect(hwnd, &client);
    MapWindowPoints(hwnd, nullptr, (POINT*)&client, 2);
    OffsetRect(&client, -window.left, -window.top);
    return client;
}

// Copies the scroll bar image of `hwnd` into the main window. Called under g_mutex.
void PresentScrollBarsNow(HWND hwnd, ListSurface& s) {
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return;
    }
    RECT window;
    GetWindowRect(hwnd, &window);
    MapWindowPoints(nullptr, main, (POINT*)&window, 2);
    if (!IsScrollBarControl(hwnd)) {
        RECT client = ClientInWindow(hwnd);
        ExcludeClipRect(dc, window.left + client.left, window.top + client.top, window.left + client.right,
                        window.top + client.bottom);
    }
    BitBlt_Original(dc, window.left, window.top, s.width, s.height, s.dc, 0, 0, SRCCOPY);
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

// Called under g_mutex. The scroll bars are drawn again over the cleared areas: they are not
// repainted by their windows (an old area of a moved bar can overlap the new one).
void FlushClears(HWND main) {
    auto clears = g_pendingClears.find(main);
    if (clears == g_pendingClears.end()) {
        return;
    }
    if (HDC dc = GetDCEx(main, nullptr, DCX_CACHE)) {
        for (const RECT& rc : clears->second) {
            FillClear(dc, rc);
        }
        ReleaseDC_Original(main, dc);
    }
    g_pendingClears.erase(clears);
    g_clearsSince.erase(main);
    for (auto& [hwnd, view] : g_scrollBars) {
        if (view.image.dc && IsWindow(hwnd) && GetAncestor(hwnd, GA_ROOT) == main) {
            PresentScrollBarsNow(hwnd, view.image);
        }
    }
}

void PresentPending(HWND main) {
    if (g_unloading) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    FlushClears(main);
    for (auto& [list, s] : g_surfaces) {
        if (s.depth > 0) continue;  // Still being drawn: its own EndRedirect presents it.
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
            // This pass already visits every chart. Don't scan all surfaces again per page.
            PresentNow(list, s, RECT{0, 0, s.width, s.height}, false);
        }
    }
    for (auto& [hwnd, view] : g_scrollBars) {
        if (view.image.dc && IsWindow(hwnd) && GetAncestor(hwnd, GA_ROOT) == main) {
            PresentScrollBarsNow(hwnd, view.image);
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
        windows.reserve(g_trackedChildren.size() + g_mainWindows.size());
        windows.insert(windows.end(), g_trackedChildren.begin(), g_trackedChildren.end());
        windows.insert(windows.end(), g_mainWindows.begin(), g_mainWindows.end());
        g_trackedChildren.clear();
        g_mainWindows.clear();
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

// The hosts are layered, so the main window's invalidation does not reach them. RDW_UPDATENOW
// (painting before returning) only on the window's own thread; elsewhere it is only invalidated.
void RedrawEverything(HWND main, bool now = true) {
    UINT flags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | (now ? RDW_UPDATENOW : 0);
    RedrawWindow(main, nullptr, nullptr, flags | RDW_FRAME);
    EnumChildWindows(main, [](HWND child, LPARAM flags) -> BOOL {
        if (IsHostWindow(child)) {
            RedrawWindow(child, nullptr, nullptr, UINT(flags));
        }
        return TRUE;
    }, flags);
}

// DirectUI (dui70) keeps each element's measured size and measures again only when the element
// changes, so names measured with the previous row font kept their old width and were cut off
// with "..." until the page was rebuilt. Each DirectUI window holds its root element at window
// extra offset 0 (HWNDElement::StaticWndProc); the exported _InvalidateCachedDSConstraints marks
// that whole tree for measuring, and a WM_SIZE pair (the real size last) lays it out again.
// dui70 registers the class for Task Manager (its module), so a window qualifies when its root
// element's vtable lies in dui70 or Task Manager. UI thread of the windows.
bool IsOwnThread(HWND hwnd);

bool IsDirectUiElement(void* element) {
    HMODULE owner = nullptr;
    void* vtable = nullptr;
    if (!ReadProcessMemory(GetCurrentProcess(), element, &vtable, sizeof(vtable), nullptr) || !vtable) {
        return false;
    }
    return GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              static_cast<LPCWSTR>(vtable), &owner) &&
           (owner == GetModuleHandleW(L"dui70.dll") || owner == GetModuleHandleW(nullptr));
}

void RelayoutDirectUi(HWND main) {
    using Invalidate_t = void(__cdecl*)(void* element);
    HMODULE dui = GetModuleHandleW(L"dui70.dll");
    if (!dui) {
        return;
    }
    struct Exports {
        Invalidate_t invalidate;
        HMODULE module;
    } exports{reinterpret_cast<Invalidate_t>(GetProcAddress(
                  dui, "?_InvalidateCachedDSConstraints@Element@DirectUI@@KAXPEAV12@@Z")),
              GetModuleHandleW(nullptr)};
    if (!exports.invalidate) {
        Wh_Log(L"dui70 layout export not found");
        return;
    }
    EnumChildWindows(main, [](HWND hwnd, LPARAM param) -> BOOL {
        auto& exports = *reinterpret_cast<Exports*>(param);
        RECT client;
        if (!HasClass(hwnd, L"DirectUIHWND") || !IsOwnThread(hwnd) ||
            GetClassLongPtrW(hwnd, GCLP_HMODULE) != reinterpret_cast<ULONG_PTR>(exports.module) ||
            !GetClientRect(hwnd, &client)) {
            return TRUE;
        }
        if (void* root = reinterpret_cast<void*>(GetWindowLongPtrW(hwnd, 0)); root && IsDirectUiElement(root)) {
            exports.invalidate(root);
            SendMessageW(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(client.right + 1, client.bottom));
            SendMessageW(hwnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(client.right, client.bottom));
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&exports));
}

// Undoes every change to the main window. UI thread, after its subclass is removed.
void FreeThreadText();

void RestoreMain(HWND main) {
    RestoreTitleBridge(main);
    RemoveCaptionLayer();
    if (g_captionColor != DWMWA_COLOR_DEFAULT) {
        g_captionColor = DWMWA_COLOR_DEFAULT;
        HRESULT hr = DwmSetWindowAttribute(main, DWMWA_CAPTION_COLOR, &g_captionColor, sizeof(g_captionColor));
        if (FAILED(hr)) {
            Wh_Log(L"Restoring caption colour failed: %08X", hr);
        }
    }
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
    RelayoutDirectUi(main);  // Names measured with the row font, measured again with Task Manager's.
    // Painted now; the paint hooks are already removed.
    RedrawEverything(main);
    FreeThreadText();
}

constexpr UINT_PTR kPaletteTimer = 0x746C;
// A frame change dropped during a theme refresh (see SetWindowPos_Hook) is applied once the refresh
// ends: some of them are the ones that turn the caption into client area, and without them the
// system caption is drawn over Task Manager's own title (a doubled title bar).
constexpr UINT_PTR kFrameTimer = 0x746D;
using SetWindowPos_t = decltype(&SetWindowPos);
extern SetWindowPos_t SetWindowPos_Original;
bool g_frameChangeDropped = false;  // UI thread.

void ApplyDroppedFrameChange(HWND main) {
    int left = int(g_refreshUntil - GetTickCount());
    if (left > 0) {
        if (!SetTimer(main, kFrameTimer, left + 50, nullptr)) {
            Wh_Log(L"Frame timer failed: %u", GetLastError());
        }
        return;
    }
    KillTimer(main, kFrameTimer);
    if (g_frameChangeDropped) {
        g_frameChangeDropped = false;
        SetWindowPos_Original(main, nullptr, 0, 0, 0, 0,
                              SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

LRESULT CALLBACK MainSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kPresentTimer);
        KillTimer(hwnd, kPaletteTimer);
        KillTimer(hwnd, kFrameTimer);
        RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
        if (g_frameChangeDropped) {
            // Not left for the timer just killed. Direct call: the hooks are already removed.
            g_frameChangeDropped = false;
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        }
        RestoreMain(hwnd);
        return 0;
    }
    if (g_unloading && msg != WM_NCDESTROY) {
        return DefSubclassProc(hwnd, msg, wp, lp);  // Until the unsubclass message arrives.
    }
    // KillTimer doesn't remove already queued messages. Keep DLL addresses
    // out of WM_TIMER so queued ticks are harmless after unsubclassing.
    if (msg == WM_TIMER && !lp) {
        switch (wp) {
            case kPresentTimer:
                KillTimer(hwnd, wp);
                PresentPending(hwnd);
                return 0;
            case xaml::kFindPageTimer:
                KillTimer(hwnd, wp);
                xaml::FindPageNow(hwnd);
                return 0;
            case xaml::kRestoreSizeTimer:
                xaml::PutSizeBack();
                return 0;
        }
    }
    if (msg == WM_TIMER && wp == kPaletteTimer) {
        KillTimer(hwnd, kPaletteTimer);
        // DirectUI can read the previous palette while XAML is processing
        // the broadcast. Reapply it locally once the UI queue is idle.
        DefSubclassProc(hwnd, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"ImmersiveColorSet"));
        return 0;
    }
    if (msg == kFlushHeldMessage) {
        FlushHeldPaints(hwnd);
        return 0;
    }
    if (msg == kRelayoutMessage) {
        RelayoutDirectUi(hwnd);
        RedrawEverything(hwnd);
        return 0;
    }
    if (msg == WM_TIMER && wp == kFrameTimer) {
        ApplyDroppedFrameChange(hwnd);
        return 0;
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
            // With a tint the uncleared area shows, so only the area the window grew by is filled
            // then, and the caption strip the frame paint wiped is tinted again.
            if (g_sizing == hwnd) {
                ValidateRect(hwnd, nullptr);
                ClearGrownArea(hwnd);
                TintCaption(hwnd);
                return 0;
            }
            ValidateRect(hwnd, nullptr);
            ClearWholeMain(hwnd);
            // The app icon of the caption is drawn by the frame paint into the same top strip.
            DefSubclassProc(hwnd, WM_NCPAINT, 1, 0);
            UpdateCaptionLayer(hwnd);
            TintCaption(hwnd);
            return 0;
        }
        case WM_NCPAINT:
        case WM_NCACTIVATE: {
            // Both draw the caption strip again (see TintCaption).
            LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            TintCaption(hwnd);
            return result;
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
            // Not before the window is shown: in the dark theme Task Manager sends itself
            // WM_THEMECHANGED while starting, and the frame changes that follow are the ones that
            // turn the caption into client area (dropped, the system caption stayed visible).
            if (msg == WM_THEMECHANGED) g_masks.dpi = 0;  // Another visual style: reload the masks.
            if (!IsWindowVisible(hwnd)) {
                return DefSubclassProc(hwnd, msg, wp, lp);
            }
            g_refreshUntil = GetTickCount() + kRefreshDuration;
            bool palette = msg == WM_SETTINGCHANGE && lp &&
                           !lstrcmpiW(reinterpret_cast<LPCWSTR>(lp), L"ImmersiveColorSet");
            LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            if (palette && !SetTimer(hwnd, kPaletteTimer, 50, nullptr)) {
                Wh_Log(L"Palette refresh timer failed: %u", GetLastError());
            }
            ScheduleRefresh(hwnd);
            return result;
        }
        case WM_NCDESTROY:
            g_transparentBridge = nullptr;
            RemoveCaptionLayer();
            g_captionColor = DWMWA_COLOR_DEFAULT;
            RemoveWindowSubclass(hwnd, MainSubclass, kSubclassId);
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_mainWindows.erase(hwnd);
                g_pendingClears.erase(hwnd);
                g_clearsSince.erase(hwnd);
            }
            // The timers die with the window; a later main window starts with no state of this one.
            g_frameChangeDropped = false;
            if (g_sizing == hwnd) {
                g_sizing = nullptr;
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
    if (!SetTimer(main, kPresentTimer, 0, nullptr)) {
        Wh_Log(L"Present timer failed: %u", GetLastError());
        PresentPending(main);
    }
}

// WM_TIMER (SchedulePresent) is not delivered while input keeps arriving: dragging the Performance
// splitter held its paints for up to a second. A posted message is delivered before input, so a
// thread pool timer posts one a frame after the first held paint.
PTP_TIMER g_heldTimer;
std::atomic<HWND> g_heldMain;

void CALLBACK FlushHeldSoon(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    if (HWND main = g_heldMain.exchange(nullptr); main && !g_unloading) {
        PostMessageW(main, kFlushHeldMessage, 0, 0);
    }
}

void ArmHeldFlush(HWND main) {
    if (!g_heldTimer || g_unloading) {
        return;
    }
    g_heldMain = main;
    LARGE_INTEGER due;
    due.QuadPart = -LONGLONG(kMaxHeldPaint) * 10000;  // Relative, in 100 ns units.
    FILETIME ft{due.LowPart, DWORD(due.HighPart)};
    SetThreadpoolTimer(g_heldTimer, &ft, 0, 0);
}

// Paints still waiting are drawn now, so the frame shown is whole rather than whatever was drawn
// in the frame so far.
void FlushHeldPaints(HWND main) {
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        if (g_pendingClears.find(main) == g_pendingClears.end()) {
            return;
        }
    }
    RedrawWindow(main, nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN);
    PresentPending(main);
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
        RECT all;
        UnionRect(&all, &rc, &s.pending);  // Held while it was drawn (see PresentPending).
        s.pending = {};
        PresentNow(hwnd, s, all);
        return;
    }
    UnionRect(&s.pending, &s.pending, &rc);
    // Counted from the first held paint: a page switch's burst of paints stays together however
    // long the navigation before it took, while a drag still shows a frame at a time.
    auto [since, first] = g_clearsSince.try_emplace(main, GetTickCount64());
    if (GetTickCount64() - since->second >= kMaxHeldPaint) {
        PresentPending(main);
    } else if (first) {
        ArmHeldFlush(main);
    }
}

// Scrolling moves pixels inside the (invisible) host and repaints only the area uncovered. The
// list image is moved the same way, so it is not repainted whole on every step (a maximized 4K
// window scrolled visibly slower).
using ScrollWindowEx_t = decltype(&ScrollWindowEx);
ScrollWindowEx_t ScrollWindowEx_Original;

// Moves the list pixels already shown in the main window instead of copying the whole moved image
// again: on a maximized 4K window that copy took ~16 ms a step, as GDI waits for DWM on the window's
// surface. Only when the shown image is current (nothing held) and not cut by a parent. Called under
// g_mutex.
bool ScrollShown(HWND hwnd, const ListSurface& s, const RECT& moved, int dx, int dy) {
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_pendingClears.count(main) || !IsRectEmpty(&s.pending) || !IsWindowVisible(hwnd)) {
        return false;
    }
    POINT offset{};
    MapWindowPoints(hwnd, main, &offset, 1);
    RECT to = moved;
    OffsetRect(&to, offset.x, offset.y);
    RECT visible = to;
    RECT from = to;  // The source must be shown too, or hidden pixels move in.
    OffsetRect(&from, -dx, -dy);
    RECT shownFrom = from;
    if (!ClipToParents(hwnd, main, visible) || !EqualRect(&visible, &to) ||
        !ClipToParents(hwnd, main, shownFrom) || !EqualRect(&shownFrom, &from)) {
        return false;
    }
    HDC dc = GetDCEx(main, nullptr, DCX_CACHE);
    if (!dc) {
        Wh_Log(L"GetDCEx failed: %u", GetLastError());
        return false;
    }
    std::vector<HWND> charts;
    ExcludeChildren(dc, hwnd, main, HasClass(hwnd, L"DirectUIHWND") ? &charts : nullptr);
    BOOL ok = BitBlt_Original(dc, to.left, to.top, to.right - to.left, to.bottom - to.top, dc, to.left - dx,
                              to.top - dy, SRCCOPY);
    ReleaseDC_Original(main, dc);
    if (!charts.empty()) PresentMovedCharts(charts);
    return ok;
}

bool ScrollSurface(HWND hwnd, int dx, int dy, const RECT* scroll, const RECT* clip) {
    RECT client;
    GetClientRect(hwnd, &client);
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    if (it == g_surfaces.end() || it->second.depth > 0 || !it->second.dc ||
        it->second.width != client.right || it->second.height != client.bottom) {
        return false;
    }
    ListSurface& s = it->second;
    RECT area = client, bounds = client;
    if (scroll) {
        IntersectRect(&area, &area, scroll);
    }
    if (clip) {
        IntersectRect(&bounds, &bounds, clip);
    }
    // The pixels of `area` that land inside `bounds` once moved.
    RECT dst = area;
    OffsetRect(&dst, dx, dy);
    if (IntersectRect(&dst, &dst, &bounds)) {
        RECT src = dst;
        OffsetRect(&src, -dx, -dy);
        BitBlt_Original(s.dc, dst.left, dst.top, dst.right - dst.left, dst.bottom - dst.top, s.dc, src.left,
                        src.top, SRCCOPY);
        GdiFlush();
        if (!ScrollShown(hwnd, s, dst, dx, dy)) {
            Present(hwnd, s, dst);
        }
    }
    return true;
}

int WINAPI ScrollWindowEx_Hook(HWND hwnd, int dx, int dy, const RECT* scroll, const RECT* clip, HRGN update,
                               LPRECT updateRect, UINT flags) {
    int result = ScrollWindowEx_Original(hwnd, dx, dy, scroll, clip, update, updateRect, flags);
    if (!g_unloading && result != ERROR && IsListWindow(hwnd) && !ScrollSurface(hwnd, dx, dy, scroll, clip)) {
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
    // SetTimer resets an existing timer. During a continuous scroll, keep
    // the first deadline instead of postponing it on each move and paint.
    bool first;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto& clears = g_pendingClears[main];
        first = clears.empty();
        clears.push_back(rc);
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
    if (first) {
        SchedulePresent(main);
    }
}

// Where the window was before a position change, if it was showing anything there. A window that
// was hidden left nothing behind; clearing its old rect would punch holes into the page still shown
// (switching to Performance moves its hidden charts into place).
struct TrackedPosition {
    RECT rect;
    bool visible;
    int wheelRemainder = 0;
};

constexpr UINT_PTR kScrollBarTimer = 0x746B;  // On a window with scroll bars: their animation.

// On the window's own thread, when the window goes away or the mod unloads.
void FreeWindowSurface(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    auto it = g_surfaces.find(hwnd);
    if (it != g_surfaces.end() && it->second.depth == 0) {
        FreeSurface(it->second);
        g_surfaces.erase(it);
    }
    if (auto bars = g_scrollBars.find(hwnd); bars != g_scrollBars.end()) {
        SetPanePage(hwnd, bars->second, nullptr);
        FreeSurface(bars->second.image);
        g_scrollBars.erase(bars);
    }
    g_gdiTextWindows.erase(hwnd);
    g_lostPaints.erase(hwnd);
}

void AnimateScrollBars(HWND hwnd);
void OnScrollBarMessage(HWND hwnd, UINT msg);

struct GridBars {
    HWND horizontal = nullptr;
    HWND vertical = nullptr;
};

GridBars VisibleGridBars(HWND page) {
    GridBars bars;
    EnumChildWindows(page, [](HWND child, LPARAM data) -> BOOL {
        if (IsScrollBarControl(child) && IsWindowVisible(child)) {
            auto& bars = *reinterpret_cast<GridBars*>(data);
            if (GetWindowLongPtrW(child, GWL_STYLE) & SBS_VERT) {
                bars.vertical = child;
            } else {
                bars.horizontal = child;
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&bars));
    return bars;
}

bool ShiftWheel(HWND hwnd, WPARAM wp, int& remainder) {
    HWND bar = nullptr;
    if (HasClass(hwnd, L"DirectUIHWND")) {
        bar = VisibleGridBars(hwnd).horizontal;
        if (!bar) return false;
    } else if (!(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_HSCROLL)) {
        return false;
    }
    int delta = remainder + GET_WHEEL_DELTA_WPARAM(wp);
    remainder = delta % WHEEL_DELTA;
    int steps = delta / WHEEL_DELTA;
    if (bar) {
        for (int i = 0; i < abs(steps) * 3 && IsWindow(bar); ++i) {
            SendMessageW(GetParent(bar), WM_HSCROLL, steps > 0 ? SB_LINELEFT : SB_LINERIGHT,
                         reinterpret_cast<LPARAM>(bar));
        }
    } else if (steps && HasClass(hwnd, L"SysListView32")) {
        SendMessageW(hwnd, LVM_SCROLL, -steps * MulDiv(30, GetDpiForWindow(hwnd), 96), 0);
    } else if (steps) {
        return false;
    }
    return true;
}

// DirectUI brings an already visible row into view on button-up, shifting
// the viewport by the focus border. Keep intentional larger movements.
void RestoreGridPosition(HWND bar, int before, UINT message) {
    if (!bar || !IsWindowVisible(bar)) return;
    int drift = GetScrollPos(bar, SB_CTL) - before;
    if (!drift || abs(drift) > 2) return;
    SetScrollPos(bar, SB_CTL, before, TRUE);
    SendMessageW(GetParent(bar), message, MAKEWPARAM(SB_THUMBTRACK, before), reinterpret_cast<LPARAM>(bar));
}

LRESULT SelectGridRow(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    GridBars bars = VisibleGridBars(hwnd);
    int x = bars.horizontal ? GetScrollPos(bars.horizontal, SB_CTL) : 0;
    int y = bars.vertical ? GetScrollPos(bars.vertical, SB_CTL) : 0;
    LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    RestoreGridPosition(bars.horizontal, x, WM_HSCROLL);
    RestoreGridPosition(bars.vertical, y, WM_VSCROLL);
    return result;
}

LRESULT CALLBACK TrackSubclass(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR data) {
    auto* old = reinterpret_cast<TrackedPosition*>(data);
    // A cold light launch uses explicit system colours. On a live switch
    // Task Manager sends CLR_DEFAULT instead; its RGB bits are black, which
    // leaks into icon masks, hover brushes and separators in themed lists.
    if (!g_unloading && (msg == LVM_SETBKCOLOR || msg == LVM_SETTEXTBKCOLOR || msg == LVM_SETTEXTCOLOR) &&
        static_cast<COLORREF>(lp) == CLR_DEFAULT && HasClass(hwnd, L"SysListView32")) {
        lp = GetSysColor(msg == LVM_SETTEXTCOLOR ? COLOR_WINDOWTEXT : COLOR_WINDOW);
    }
    if (!g_unloading && msg == WM_MOUSEWHEEL && (wp & MK_SHIFT) &&
        ShiftWheel(hwnd, wp, old->wheelRemainder)) {
        return 0;
    }
    if (!g_unloading && msg == WM_LBUTTONUP && HasClass(hwnd, L"DirectUIHWND")) {
        return SelectGridRow(hwnd, msg, wp, lp);
    }
    if (msg == kUnsubclassMessage) {
        KillTimer(hwnd, kScrollBarTimer);
        RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
        delete old;
        FreeWindowSurface(hwnd);
        return 0;
    }
    if (msg == WM_TIMER && wp == kScrollBarTimer) {
        if (g_unloading) {
            KillTimer(hwnd, kScrollBarTimer);
        } else {
            AnimateScrollBars(hwnd);
        }
        return 0;
    }
    switch (msg) {
        case WM_WINDOWPOSCHANGING:
            GetWindowRect(hwnd, &old->rect);
            old->visible = IsWindowVisible(hwnd);
            if (old->visible && HasClass(hwnd, L"CvChartWindow")) {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                ClipChartToPane(hwnd, old->rect);
            }
            break;
        case WM_WINDOWPOSCHANGED: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lp);
            bool changed = (pos->flags & SWP_HIDEWINDOW) || !(pos->flags & SWP_NOMOVE) || !(pos->flags & SWP_NOSIZE);
            if (changed && old->visible && !IsRectEmpty(&old->rect)) {
                // A list-view header grows to the left as the columns scroll.
                // Its visible area stays put; queuing a page clear on every
                // step would defer the entire list until input stops.
                RECT now;
                if (HasClass(hwnd, L"SysHeader32") && IsWindowVisible(hwnd) &&
                    GetWindowRect(hwnd, &now) && now.top == old->rect.top &&
                    now.bottom == old->rect.bottom && now.right == old->rect.right) {
                    InvalidateRect(hwnd, nullptr, FALSE);
                } else {
                    ClearInMain(hwnd, old->rect);
                }
            }
            break;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, TrackSubclass, kSubclassId);
            delete old;
            FreeWindowSurface(hwnd);  // Not mid-paint: WM_NCDESTROY does not come inside its own paint.
            {
                std::lock_guard<std::recursive_mutex> lock(g_mutex);
                g_trackedChildren.erase(hwnd);
            }
            break;
    }
    LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    if (!g_unloading) {
        OnScrollBarMessage(hwnd, msg);
    }
    return result;
}

// Under g_mutex, checked against g_unloading: RemoveSubclasses takes its list under the same lock
// once g_unloading is set, so every subclass is either in that list or never installed.
void Track(HWND hwnd) {
    DWORD_PTR existing;
    if (GetWindowSubclass(hwnd, TrackSubclass, kSubclassId, &existing)) {
        return;
    }
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (g_unloading) {
        return;
    }
    auto* position = new TrackedPosition{};
    if (!SetWindowSubclass(hwnd, TrackSubclass, kSubclassId, reinterpret_cast<DWORD_PTR>(position))) {
        delete position;
        return;
    }
    g_trackedChildren.insert(hwnd);
}

// ---- Scroll bars -------------------------------------------------------------------------------
// user32 draws scroll bars itself, outside BeginPaint: the ScrollBar controls of the DirectUI pages
// and the non-client scroll bars of the Details and Services list views. That drawing stays in the
// invisible host. The mod draws its own scroll bars into the main window instead, in the style of
// the XAML pages (Settings): a thin indicator while the list is used, a wider thumb with arrows
// under the pointer, nothing when idle. Input still goes to user32's scroll bars; the drawing
// follows their layout (GetScrollBarInfo).

constexpr UINT kScrollBarFrame = 16;             // ms
constexpr DWORD kScrollBarIdle = 1500;           // ms the indicator stays after the list is used
constexpr DWORD kScrollBarCollapseDelay = 400;   // ms the bar stays expanded after the pointer leaves
constexpr int kScrollBarStep = 48;               // Animation progress per frame, of 256 (about 90 ms).
// Sizes at 96 DPI, as in the XAML ScrollBar.
constexpr float kIndicatorWidth = 2;
constexpr float kThumbWidth = 6;
constexpr float kIndicatorInset = 3;  // From the outer edge.
constexpr float kArrowHeight = 4;

bool PageBackground(HWND chart, DWORD* background, bool fromChart = false);

bool HasScrollBars(HWND hwnd) {
    return IsScrollBarControl(hwnd) || (GetWindowLongPtrW(hwnd, GWL_STYLE) & (WS_VSCROLL | WS_HSCROLL));
}

bool IsOwnThread(HWND hwnd) {
    return GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId();
}

// Sends SBM_GETSCROLLBARINFO to a ScrollBar control: only on its own thread, outside g_mutex.
bool ReadBarPart(HWND hwnd, LONG object, const RECT& window, BarPart* part) {
    SCROLLBARINFO info{sizeof(info)};
    if (!GetScrollBarInfo(hwnd, object, &info) ||
        (info.rgstate[0] & (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN))) {
        return false;
    }
    part->rect = info.rcScrollBar;
    OffsetRect(&part->rect, -window.left, -window.top);
    part->vertical = object == OBJID_VSCROLL ||
                     (object == OBJID_CLIENT && (GetWindowLongPtrW(hwnd, GWL_STYLE) & SBS_VERT));
    bool usable = !(info.rgstate[0] & STATE_SYSTEM_UNAVAILABLE) && info.xyThumbBottom > info.xyThumbTop;
    part->thumbStart = usable ? info.xyThumbTop : 0;
    part->thumbEnd = usable ? info.xyThumbBottom : 0;
    part->arrow = info.dxyLineButton;
    return !IsRectEmpty(&part->rect);
}

int ReadBars(HWND hwnd, const RECT& window, BarPart parts[2]) {
    if (IsScrollBarControl(hwnd)) {
        return ReadBarPart(hwnd, OBJID_CLIENT, window, &parts[0]) ? 1 : 0;
    }
    int count = 0;
    count += ReadBarPart(hwnd, OBJID_VSCROLL, window, &parts[count]) ? 1 : 0;
    count += ReadBarPart(hwnd, OBJID_HSCROLL, window, &parts[count]) ? 1 : 0;
    return count;
}

// The background the bars sit on: a list view's own, or the page's. Called under g_mutex.
bool BarBackground(HWND hwnd, DWORD* background) {
    auto it = g_surfaces.find(hwnd);
    if (it != g_surfaces.end() && it->second.hasBackground) {
        *background = it->second.background;
        return true;
    }
    return PageBackground(hwnd, background);
}

// The list background as RebuildAlpha turns it: the tint, premultiplied.
DWORD TintPixel(DWORD background) {
    DWORD a = DWORD(g_tintAlpha);
    return a << 24 | DWORD(Channel(background, 16)) * a / 255 << 16 | DWORD(Channel(background, 8)) * a / 255 << 8 |
           DWORD(Channel(background, 0)) * a / 255;
}

// Blends `ink` (an opaque colour) at `alpha` (0..255) over a premultiplied pixel.
void BlendInk(DWORD& pixel, DWORD ink, int alpha) {
    if (alpha <= 0) {
        return;
    }
    int keep = 255 - alpha;
    DWORD out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        int source = shift == 24 ? 255 : Channel(ink, shift);
        out |= DWORD(source * alpha / 255 + Channel(pixel, shift) * keep / 255) << shift;
    }
    pixel = out;
}

// Draws into one bar in its own axes: `along` runs with the bar, `across` over its width.
struct BarCanvas {
    ListSurface& s;
    const BarPart& part;
    DWORD ink;

    int Length() const { return part.vertical ? part.rect.bottom - part.rect.top : part.rect.right - part.rect.left; }
    int Breadth() const { return part.vertical ? part.rect.right - part.rect.left : part.rect.bottom - part.rect.top; }

    void Blend(int along, int across, int alpha) {
        int x = part.rect.left + (part.vertical ? across : along);
        int y = part.rect.top + (part.vertical ? along : across);
        if (x >= 0 && y >= 0 && x < s.width && y < s.height) {
            BlendInk(s.bits[y * s.width + x], ink, alpha);
        }
    }

    // A capsule from `start` to `end` along the bar, `width` wide around `centre`, anti-aliased.
    void Capsule(float start, float end, float centre, float width, int alpha) {
        float radius = width / 2;
        if (end - start < width) {
            end = start + width;
        }
        for (int a = int(start) - 1; a <= int(end) + 1; a++) {
            for (int c = int(centre - radius) - 1; c <= int(centre + radius) + 1; c++) {
                float pa = a + 0.5f, pc = c + 0.5f;
                float na = std::clamp(pa, start + radius, end - radius);
                float distance = std::hypot(pa - na, pc - centre) - radius;
                float coverage = std::clamp(0.5f - distance, 0.0f, 1.0f);
                Blend(a, c, int(alpha * coverage));
            }
        }
    }

    // A triangle pointing to the start (or the end) of the bar, 4x4 supersampled.
    void Arrow(float tipAlong, float centre, float height, bool towardsStart, int alpha) {
        float direction = towardsStart ? 1.0f : -1.0f;  // From the tip to the base.
        for (int a = int(tipAlong - height) - 1; a <= int(tipAlong + height) + 1; a++) {
            for (int c = int(centre - height) - 1; c <= int(centre + height) + 1; c++) {
                int inside = 0;
                for (int sa = 0; sa < 4; sa++) {
                    for (int sc = 0; sc < 4; sc++) {
                        float depth = (a + (sa + 0.5f) / 4 - tipAlong) * direction;
                        float side = std::fabs(c + (sc + 0.5f) / 4 - centre);
                        inside += depth >= 0 && depth <= height && side <= depth ? 1 : 0;
                    }
                }
                Blend(a, c, alpha * inside / 16);
            }
        }
    }
};

void DrawBarPart(ListSurface& s, const BarPart& part, DWORD ink, int inkAlpha, const ScrollBarView& view,
                 float scale) {
    BarCanvas canvas{s, part, ink};
    float t = view.expanded / 256.0f;
    float width = (kIndicatorWidth + (kThumbWidth - kIndicatorWidth) * t) * scale;
    float breadth = float(canvas.Breadth());
    float collapsedCentre = breadth - kIndicatorInset * scale - kIndicatorWidth * scale / 2;
    float centre = collapsedCentre + (breadth / 2 - collapsedCentre) * t;
    int alpha = inkAlpha * view.visible / 256;
    if (part.thumbEnd > part.thumbStart) {
        canvas.Capsule(float(part.thumbStart), float(part.thumbEnd), centre, width, alpha);
    }
    int arrowAlpha = alpha * view.expanded / 256;
    if (arrowAlpha > 0 && part.arrow > 0) {
        float height = kArrowHeight * scale;
        canvas.Arrow(part.arrow / 2.0f - height / 2, breadth / 2, height, true, arrowAlpha);
        canvas.Arrow(canvas.Length() - part.arrow / 2.0f + height / 2, breadth / 2, height, false, arrowAlpha);
    }
}

// Draws the bars from their last layout and shows them. Any thread, under g_mutex: no messages.
void DrawScrollBars(HWND hwnd, ScrollBarView& view) {
    DWORD background;
    RECT window;
    if (!view.laidOut || !BarBackground(hwnd, &background) || !GetWindowRect(hwnd, &window) ||
        !EnsureSurface(view.image, nullptr, window.right - window.left, window.bottom - window.top)) {
        return;  // Drawn once a page colour is known (see RedrawScrollBarsOf).
    }
    ListSurface& s = view.image;
    // A list view's non-client bars share a window-sized bitmap. Never
    // rewrite the millions of client pixels excluded by PresentScrollBarsNow.
    RECT client{};
    if (!IsScrollBarControl(hwnd)) {
        RECT bounds{0, 0, s.width, s.height};
        RECT area = ClientInWindow(hwnd);
        IntersectRect(&client, &bounds, &area);
    }
    DWORD tint = TintPixel(background);
    std::fill(s.bits, s.bits + client.top * s.width, tint);
    for (int y = client.top; y < client.bottom; ++y) {
        DWORD* row = s.bits + y * s.width;
        std::fill(row, row + client.left, tint);
        std::fill(row + client.right, row + s.width, tint);
    }
    std::fill(s.bits + client.bottom * s.width, s.bits + s.width * s.height, tint);
    int luminance = (Channel(background, 16) * 299 + Channel(background, 8) * 587 + Channel(background, 0) * 114) / 1000;
    bool dark = luminance < 128;
    // The XAML thumb colour: ControlStrongFillColorDefault.
    DWORD ink = dark ? 0xFFFFFF : 0x000000;
    int inkAlpha = dark ? 139 : 114;
    float scale = GetDpiForWindow(hwnd) / 96.0f;
    for (int i = 0; i < view.count; i++) {
        DrawBarPart(s, view.parts[i], ink, inkAlpha, view, scale > 0 ? scale : 1);
    }
    HWND main = GetAncestor(hwnd, GA_ROOT);
    if (g_pendingClears.find(main) == g_pendingClears.end() || g_sizing == main) {
        PresentScrollBarsNow(hwnd, s);
    }  // Otherwise shown with the clearing (FlushClears).
}

void EnsureAnimation(HWND hwnd);

// Lays out and draws the bars of `hwnd` again. On the window's own thread.
void UpdateScrollBars(HWND hwnd) {
    if (!IsOwnThread(hwnd) || !HasScrollBars(hwnd) || !RootIsSubclassedMain(hwnd)) {
        return;
    }
    // Followed while still hidden too: a page shows its bars with the page, and nothing else would
    // draw over the area under them.
    Track(hwnd);
    if (!IsWindowVisible(hwnd)) {
        return;
    }
    RECT window;
    GetWindowRect(hwnd, &window);
    BarPart parts[2];
    int count = ReadBars(hwnd, window, parts);
    // A ScrollBar control with nothing to scroll still covers its area, which only the mod draws.
    bool control = IsScrollBarControl(hwnd);
    if (!count && !control) {
        return;
    }
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        ScrollBarView& view = g_scrollBars[hwnd];
        bool horizontal = control && !(GetWindowLongPtrW(hwnd, GWL_STYLE) & SBS_VERT);
        SetPanePage(hwnd, view, horizontal ? GetParent(GetParent(hwnd)) : nullptr);
        std::copy(parts, parts + count, view.parts);
        view.count = count;
        view.laidOut = true;
        DrawScrollBars(hwnd, view);
    }
    EnsureAnimation(hwnd);
}

// The page under some bars has painted, possibly in a new colour (theme change). Under g_mutex.
void RedrawScrollBarsOf(HWND page) {
    for (auto& [hwnd, view] : g_scrollBars) {
        if ((hwnd == page || IsChild(page, hwnd)) && IsWindowVisible(hwnd)) {
            DrawScrollBars(hwnd, view);
        }
    }
}

// Starts the animation if the bars are not at rest, or restarts it if its timer stopped coming
// (it is not reset while running: pointer messages come faster than its frames). On the window's
// own thread.
void EnsureAnimation(HWND hwnd) {
    constexpr DWORD kStalled = 10 * kScrollBarFrame;
    bool start;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        if (it == g_scrollBars.end()) {
            return;
        }
        ScrollBarView& view = it->second;
        DWORD now = GetTickCount();
        bool atRest = view.visible == 0 && int(view.activeUntil - now) <= 0;
        start = view.animating ? now - view.lastFrame > kStalled : !atRest;
        if (start) {
            view.animating = true;
            view.lastFrame = now;
        }
    }
    if (start && !SetTimer(hwnd, kScrollBarTimer, kScrollBarFrame, nullptr)) {
        Wh_Log(L"Scroll bar timer failed: %u", GetLastError());
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        if (auto it = g_scrollBars.find(hwnd); it != g_scrollBars.end()) {
            it->second.animating = false;
        }
    }
}

// Shows the bars of `hwnd` for a while: the list was scrolled or the pointer moved over it.
void ActivateScrollBars(HWND hwnd) {
    if (!IsOwnThread(hwnd)) {
        return;  // Its timer can only be set on its thread.
    }
    bool known;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        known = it != g_scrollBars.end();
        if (known) {
            it->second.activeUntil = GetTickCount() + kScrollBarIdle;
        }
    }
    if (!known) {
        UpdateScrollBars(hwnd);  // Found now; activated on the next message.
        return;
    }
    EnsureAnimation(hwnd);
}

// A DirectUI page gets the pointer, its ScrollBar controls do not.
void ActivateChildScrollBars(HWND page) {
    EnumChildWindows(page, [](HWND child, LPARAM) -> BOOL {
        if (IsScrollBarControl(child) && IsWindowVisible(child)) {
            ActivateScrollBars(child);
        }
        return TRUE;
    }, 0);
}

bool PointerOverBars(HWND hwnd, const ScrollBarView& view) {
    if (IsScrollBarControl(hwnd) && GetCapture() == hwnd) {
        return true;  // Dragging the thumb.
    }
    POINT pointer;
    RECT window;
    if (!GetCursorPos(&pointer) || !GetWindowRect(hwnd, &window)) {
        return false;
    }
    for (int i = 0; i < view.count; i++) {
        RECT rc = view.parts[i].rect;
        OffsetRect(&rc, window.left, window.top);
        if (PtInRect(&rc, pointer)) {
            return true;
        }
    }
    return false;
}

int StepTowards(int value, int target) {
    return value < target ? std::min(value + kScrollBarStep, target) : std::max(value - kScrollBarStep, target);
}

// kScrollBarTimer: expands under the pointer, collapses and fades out when idle.
void AnimateScrollBars(HWND hwnd) {
    bool done;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto it = g_scrollBars.find(hwnd);
        if (it == g_scrollBars.end()) {
            KillTimer(hwnd, kScrollBarTimer);
            return;
        }
        ScrollBarView& view = it->second;
        DWORD now = GetTickCount();
        view.lastFrame = now;
        if (PointerOverBars(hwnd, view)) {
            view.hoverUntil = now + kScrollBarCollapseDelay;
            view.activeUntil = now + kScrollBarIdle;
        }
        int expanded = int(view.hoverUntil - now) > 0 ? 256 : 0;
        int visible = int(view.activeUntil - now) > 0 ? 256 : 0;
        view.expanded = StepTowards(view.expanded, expanded);
        view.visible = StepTowards(view.visible, visible);
        done = view.visible == 0 && visible == 0;
        if (done) {
            view.expanded = 0;
            view.animating = false;
            KillTimer(hwnd, kScrollBarTimer);
        }
    }
    UpdateScrollBars(hwnd);
}

// A page is shown by showing its host: the bars inside get no message of their own.
void UpdateScrollBarsUnder(HWND host) {
    EnumChildWindows(host, [](HWND child, LPARAM) -> BOOL {
        if (HasScrollBars(child)) {
            UpdateScrollBars(child);
        }
        return TRUE;
    }, 0);
}

// After the window handled `msg`: its bars may have moved, changed or been used.
void OnScrollBarMessage(HWND hwnd, UINT msg) {
    if (msg == WM_WINDOWPOSCHANGED && IsHostWindow(hwnd)) {
        UpdateScrollBarsUnder(hwnd);
        return;
    }
    switch (msg) {
        case WM_MOUSEMOVE:
        case WM_NCMOUSEMOVE:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            if (HasScrollBars(hwnd)) {
                ActivateScrollBars(hwnd);
            } else if (HasClass(hwnd, L"DirectUIHWND")) {
                ActivateChildScrollBars(hwnd);
            }
            break;
        case WM_WINDOWPOSCHANGED:
        case WM_NCPAINT:
        case WM_ENABLE:
        case WM_THEMECHANGED:
        case WM_STYLECHANGED:
        case SBM_SETSCROLLINFO:
        case SBM_SETPOS:
        case SBM_SETRANGE:
        case SBM_SETRANGEREDRAW:
            if (HasScrollBars(hwnd)) {
                UpdateScrollBars(hwnd);
            }
            break;
    }
}

// The lists update their scroll bars through SetScrollInfo, which is also how the bars are found.
// Only a position change shows them: the Processes list sets its range on every refresh.
using SetScrollInfo_t = decltype(&SetScrollInfo);
SetScrollInfo_t SetScrollInfo_Original;

int WINAPI SetScrollInfo_Hook(HWND hwnd, int bar, LPCSCROLLINFO info, BOOL redraw) {
    bool watched = !g_unloading && hwnd && IsOwnThread(hwnd) && IsListWindow(hwnd);
    int before = watched ? GetScrollPos(hwnd, bar) : 0;
    int result = SetScrollInfo_Original(hwnd, bar, info, redraw);
    if (watched) {
        if (info && (info->fMask & SIF_POS) && GetScrollPos(hwnd, bar) != before) {
            ActivateScrollBars(hwnd);
        }
        UpdateScrollBars(hwnd);
    }
    return result;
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

using TextOps = std::vector<std::unique_ptr<TextOp>>;
thread_local std::unordered_map<HDC, TextOps> t_text;


// One row across the middle: catches a fill drawn by a call the hooks do not see. Reading more of a
// fresh DIB faults its untouched pages in, which cost more than the scan it replaces.
bool SampledEmpty(const ListSurface& s) {
    if (!s.bits || s.width <= 0 || s.height <= 0) return true;
    const DWORD* row = s.bits + size_t(s.height / 2) * s.width;
    for (int i = 0; i < 32; ++i) {
        if (row[size_t(s.width - 1) * i / 31]) return false;
    }
    return true;
}

void NoteBlit(HDC dst) {
    if (dst == t_watchedDc) t_watchedDrawn = true;
}

// thread_local destructors do not run for a thread that outlives the mod: frees the buckets now.
void FreeThreadText() {
    std::unordered_map<HDC, TextOps>().swap(t_text);
}

// Paints run on the thread that owns the list windows.
thread_local int t_paintDepth = 0;
thread_local HWND t_paintWindow;  // The outermost window being painted.

// The fallback decision changes only at the end of an outer paint, under g_mutex.
thread_local bool t_gdiText;

// Runs left at the end of a paint were never copied to the surface. Only runs inside the painted
// rect count: list views draw whole rows into their buffer and copy just the updated cells, and runs
// clipped away entirely (measuring DCs, DirectUI cells narrowed by a resize) never showed anyway.
bool LostText(const RECT& painted) {
    for (auto& [dc, ops] : t_text) {
        for (auto& op : ops) {
            RECT ink;
            if (IntersectRect(&ink, &op->clip, &op->bounds) && IntersectRect(&ink, &ink, &painted)) {
                return true;
            }
        }
    }
    return false;
}

// Switches a window to GDI text only when it keeps losing text: GDI text is a fallback for copies
// the hooks do not follow, not for one discarded buffer. The caller (EndRedirect) holds g_mutex;
// InvalidateRect of a window on this thread sends no message, so that is safe.
void CountLostText(HWND hwnd, bool lost) {
    constexpr int kLostPaintsForGdi = 3;
    if (!lost) {
        g_lostPaints.erase(hwnd);
        return;
    }
    if (++g_lostPaints[hwnd] < kLostPaintsForGdi || !g_gdiTextWindows.insert(hwnd).second) return;
    g_lostPaints.erase(hwnd);
    WCHAR name[64] = L"";
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    Wh_Log(L"Text of %s did not reach its image; drawn by GDI", name);
    InvalidateRect(hwnd, nullptr, TRUE);
}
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
        std::copy_n(text, count, line.glyphs.begin());
    } else {
        if (GetGlyphIndicesW(dc, text, count, line.glyphs.data(), GGI_MARK_NONEXISTING_GLYPHS) == GDI_ERROR ||
            std::find(line.glyphs.begin(), line.glyphs.end(), 0xFFFF) != line.glyphs.end()) {
            return false;  // A missing glyph needs GDI font fallback.
        }
    }
    // Most cells already supply advances. Only GDI measurement needs scratch storage.
    INT local[64];
    std::vector<INT> longer;
    bool paired = dx && (options & ETO_PDY);
    if (!dx) {
        INT* widths = local;
        if (count > ARRAYSIZE(local)) {
            longer.resize(count);
            widths = longer.data();
        }
        if (!GetCharWidthI(dc, 0, count, line.glyphs.data(), widths)) return false;
        dx = widths;
    }
    line.advances.reserve(count);
    for (UINT i = 0; i < count; ++i, dx += paired ? 2 : 1) {
        if (paired && dx[1] != 0) return false;  // Vertical offsets.
        line.advances.push_back(FLOAT(*dx));
        line.width += *dx;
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
using FontFaces = std::unordered_map<std::wstring, std::shared_ptr<IDWriteFontFace>>;
[[clang::no_destroy]] std::optional<FontFaces> g_faces{std::in_place};

const std::shared_ptr<IDWriteFontFace>* LookUpFontFace(HDC dc, const LOGFONTW& logFont);

// The last font looked up on this thread: a paint draws most runs in one or two fonts. Plain data,
// so nothing is released when a thread outlives the mod: an element of g_faces, whose nodes stay
// in place until the map is cleared on unload.
thread_local LOGFONTW t_lastFont;
thread_local const std::shared_ptr<IDWriteFontFace>* t_lastFace;

std::shared_ptr<IDWriteFontFace> FontFaceOf(HDC dc) {
    LOGFONTW logFont{};
    if (!GetObjectW(GetCurrentObject(dc, OBJ_FONT), sizeof(logFont), &logFont)) {
        return nullptr;  // Drawn by GDI instead.
    }
    // Bytes after the name's terminator are not part of the font.
    size_t nameLength = wcsnlen(logFont.lfFaceName, LF_FACESIZE);
    std::fill(logFont.lfFaceName + nameLength, logFont.lfFaceName + LF_FACESIZE, L'\0');
    if (t_lastFace && memcmp(&logFont, &t_lastFont, sizeof(logFont)) == 0) {
        return *t_lastFace;
    }
    const std::shared_ptr<IDWriteFontFace>* face = LookUpFontFace(dc, logFont);
    if (!face) {
        return nullptr;
    }
    t_lastFont = logFont;
    t_lastFace = face;
    return *face;
}

const std::shared_ptr<IDWriteFontFace>* LookUpFontFace(HDC dc, const LOGFONTW& logFont) {
    std::wstring key(reinterpret_cast<const wchar_t*>(&logFont), sizeof(logFont) / sizeof(wchar_t));
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!g_faces) return nullptr;
    auto it = g_faces->find(key);
    if (it != g_faces->end()) {
        return &it->second;
    }
    IDWriteFontFace* face = nullptr;
    if (FAILED(g_gdiInterop->CreateFontFaceFromHdc(dc, &face))) {
        return nullptr;
    }
    if (_wcsicmp(logFont.lfFaceName, kRowFace) == 0) {
        face = WithWeight(face, kRowWeight);
    }
    auto inserted = g_faces->emplace(std::move(key), std::shared_ptr<IDWriteFontFace>(face, FaceRelease()));
    return &inserted.first->second;
}

// Captures one ExtTextOutW call as a glyph run. `box` receives the text cell, for opaque backgrounds.
std::unique_ptr<TextOp> RenderText(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text,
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

    auto op = std::make_unique<TextOp>();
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

// Greyscale copies of the fonts GDI still draws list text with, keyed by the logical font. Guarded
// by g_mutex; deleted in Wh_ModUninit, after the hooks are gone.
std::unordered_map<std::wstring, HFONT> g_greyFonts;

// Text GDI still draws in a list (runs DirectWrite cannot take, or a window whose runs got lost)
// must not use ClearType: its per-channel coverage survives the alpha rebuild as red and blue
// fringes over the backdrop. The same font with greyscale antialiasing is selected for the call.
BOOL GreyscaleTextOut(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text, UINT count,
                      const INT* dx) {
    HGDIOBJ font = GetCurrentObject(dc, OBJ_FONT);
    LOGFONTW logFont{};
    HFONT grey = nullptr;
    if (font && GetObjectW(font, sizeof(logFont), &logFont) && logFont.lfQuality != ANTIALIASED_QUALITY &&
        logFont.lfQuality != NONANTIALIASED_QUALITY) {
        std::fill(logFont.lfFaceName + wcsnlen(logFont.lfFaceName, LF_FACESIZE), logFont.lfFaceName + LF_FACESIZE,
                  L'\0');
        logFont.lfQuality = ANTIALIASED_QUALITY;
        std::wstring key(reinterpret_cast<const wchar_t*>(&logFont), sizeof(logFont) / sizeof(wchar_t));
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        auto [it, inserted] = g_greyFonts.try_emplace(std::move(key), nullptr);
        if (inserted && !(it->second = CreateFontIndirectW(&logFont))) {
            Wh_Log(L"Greyscale font failed: %u", GetLastError());
        }
        grey = it->second;
    }
    if (!grey) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    HGDIOBJ old = SelectObject(dc, grey);
    BOOL ok = ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    SelectObject(dc, old);
    return ok;
}

void DeleteGreyFonts() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (auto& [key, font] : g_greyFonts) {
        if (font) {
            DeleteObject(font);
        }
    }
    g_greyFonts.clear();
}

BOOL WINAPI ExtTextOutW_Hook(HDC dc, int x, int y, UINT options, const RECT* rect, LPCWSTR text, UINT count,
                             const INT* dx) {
    if (t_paintDepth == 0 || !text || count == 0 || !g_dwrite || CalledFromUxTheme()) {
        return ExtTextOutW_Original(dc, x, y, options, rect, text, count, dx);
    }
    if (t_gdiText) {
        return GreyscaleTextOut(dc, x, y, options, rect, text, count, dx);
    }
    RECT box;
    auto op = RenderText(dc, x, y, options, rect, text, count, dx, &box);
    if (!op) {
        return GreyscaleTextOut(dc, x, y, options, rect, text, count, dx);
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
void TransferText(HDC src, int sx, int sy, HDC dst, int x, int y, int cx, int cy) {
    if (!t_paintDepth || t_compositing || !src || src == dst || t_text.empty()) return;
    // A one-pixel line is a read-back (the list samples each cell it just drew), not a copy of the
    // text to where it will be shown: the runs stay in the source.
    if (cx <= 1 || cy <= 1) {
        return;
    }
    auto it = t_text.find(src);
    if (it == t_text.end() || it->second.empty()) {
        return;
    }
    RECT from = DeviceRect(src, sx, sy, cx, cy);
    RECT to = DeviceRect(dst, x, y, cx, cy);
    int ox = to.left - from.left, oy = to.top - from.top;
    TextOps& ops = it->second;
    TextOps& out = t_text[dst];
    // Compact once, preserving draw order in both DCs without copying glyph arrays.
    size_t kept = 0;
    for (auto& op : ops) {
        RECT overlap;
        if (!IntersectRect(&overlap, &op->bounds, &from)) {
            if (&ops[kept] != &op) ops[kept] = std::move(op);
            ++kept;
            continue;
        }
        op->origin.x += ox;
        op->origin.y += oy;
        OffsetRect(&op->bounds, ox, oy);
        OffsetRect(&op->clip, ox, oy);
        IntersectRect(&op->clip, &op->clip, &to);
        out.push_back(std::move(op));
    }
    ops.resize(kept);
}

BOOL WINAPI BitBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, DWORD rop) {
    BOOL ok = BitBlt_Original(dst, x, y, cx, cy, src, sx, sy, rop);
    if (ok) NoteBlit(dst);
    if (ok) TransferText(src, sx, sy, dst, x, y, cx, cy);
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
    if (cx == scx && cy == scy) TransferText(src, sx, sy, dst, x, y, cx, cy);
}

BOOL WINAPI StretchBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                            DWORD rop) {
    BOOL ok = StretchBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, rop);
    if (ok) NoteBlit(dst);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiAlphaBlend_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx, int scy,
                               BLENDFUNCTION blend) {
    BOOL ok = GdiAlphaBlend_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, blend);
    if (ok) NoteBlit(dst);
    if (ok) {
        TransferScaled(dst, x, y, cx, cy, src, sx, sy, scx, scy);
    }
    return ok;
}

BOOL WINAPI GdiTransparentBlt_Hook(HDC dst, int x, int y, int cx, int cy, HDC src, int sx, int sy, int scx,
                                   int scy, UINT key) {
    BOOL ok = GdiTransparentBlt_Original(dst, x, y, cx, cy, src, sx, sy, scx, scy, key);
    if (ok) NoteBlit(dst);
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
    g_faces.reset();  // Release faces before DLL unload.
    if (g_gdiInterop) g_gdiInterop->Release();
    if (g_dwrite) g_dwrite->Release();
    if (g_d2d) g_d2d->Release();
    g_gdiInterop = nullptr;
    g_dwrite = nullptr;
    g_d2d = nullptr;
}

// Draws the runs that reached a surface with Direct2D, bound to the surface's premultiplied DIB.
// The shared Direct2D target, created on first use. Under g_mutex.
ID2D1DCRenderTarget* TextTarget() {
    if (!g_target) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        HRESULT hr = g_d2d->CreateDCRenderTarget(&props, &g_target);
        if (SUCCEEDED(hr)) {
            hr = g_target->CreateSolidColorBrush(D2D1::ColorF(0), &g_brush);
        }
        if (FAILED(hr)) {
            Wh_Log(L"Direct2D target failed: %08X", hr);
            ReleaseTextTarget();
            return nullptr;
        }
        // Exactly what XAML does in this process (observed on its DrawGlyphRun calls): default
        // antialiasing, which is greyscale on a target with alpha, and Direct2D's default rendering
        // parameters.
        g_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_DEFAULT);
    }
    return g_target;
}

// Draws the runs [first, last) into `rc` of the surface. False if the target had to be dropped.
bool DrawTextBatch(ListSurface& s, const RECT& rc, TextOps::iterator first, TextOps::iterator last) {
    ID2D1DCRenderTarget* target = TextTarget();
    if (!target || FAILED(target->BindDC(s.dc, &rc))) {
        return target != nullptr;
    }
    target->BeginDraw();
    std::optional<COLORREF> lastColor;
    for (auto it = first; it != last; ++it) {
        const TextOp& op = **it;
        RECT clip;
        if (!IntersectRect(&clip, &op.clip, &rc)) {
            continue;
        }
        OffsetRect(&clip, -rc.left, -rc.top);
        target->PushAxisAlignedClip(D2D1::RectF(FLOAT(clip.left), FLOAT(clip.top), FLOAT(clip.right),
                                                FLOAT(clip.bottom)),
                                    D2D1_ANTIALIAS_MODE_ALIASED);
        if (lastColor != op.color) {
            g_brush->SetColor(D2D1::ColorF(GetRValue(op.color) / 255.0f, GetGValue(op.color) / 255.0f,
                                           GetBValue(op.color) / 255.0f));
            lastColor = op.color;
        }
        DWRITE_GLYPH_RUN run{op.face.get(), op.emSize, UINT32(op.glyphs.size()), op.glyphs.data(),
                             op.advances.data(), nullptr, FALSE, 0};
        target->DrawGlyphRun(D2D1::Point2F(FLOAT(op.origin.x - rc.left), FLOAT(op.origin.y - rc.top)), &run,
                             g_brush, DWRITE_MEASURING_MODE_NATURAL);
        target->PopAxisAlignedClip();
    }
    HRESULT hr = target->EndDraw();
    if (FAILED(hr)) {
        Wh_Log(L"Direct2D draw failed: %08X", hr);
        if (hr == D2DERR_RECREATE_TARGET) {
            ReleaseTextTarget();
            return false;
        }
    }
    return true;
}

LONGLONG Area(const RECT& r) {
    return LONGLONG(r.right - r.left) * (r.bottom - r.top);
}

// Direct2D copies the whole bound rect in and out of the DIB, so the runs are drawn in batches of
// neighbours, each bound to its own ink: bound to all of a maximized 4K page, a repaint with the
// sidebar labels and one header run took ~12 ms. Batches keep the draw order.
void CompositeText(ListSurface& s, const RECT& painted, TextOps& ops) {
    GdiFlush();
    t_compositing = true;
    RECT batch{};
    LONGLONG inked = 0;
    auto first = ops.begin();
    for (auto it = ops.begin(); it != ops.end(); ++it) {
        RECT ink;
        if (!IntersectRect(&ink, &(*it)->clip, &(*it)->bounds) || !IntersectRect(&ink, &ink, &painted)) {
            continue;
        }
        RECT grown;
        UnionRect(&grown, &batch, &ink);
        // Joined while the union stays mostly ink: rows of a list, not a sidebar and a far header.
        constexpr LONGLONG kSlack = 64 * 64;
        if (!IsRectEmpty(&batch) && Area(grown) > 2 * (inked + Area(ink)) + kSlack) {
            // A failed batch (target lost) does not stop the rest: TextTarget recreates the target.
            DrawTextBatch(s, batch, first, it);
            first = it;
            grown = ink;
            inked = 0;
        }
        batch = grown;
        inked += Area(ink);
    }
    if (!IsRectEmpty(&batch)) {
        DrawTextBatch(s, batch, first, ops.end());
    }
    t_compositing = false;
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
        t_paintWindow = hwnd;
        t_gdiText = g_gdiTextWindows.contains(hwnd);
    }
    s.wholeDirty = false;
    return s.dc;
}

// A chart's own most common colour is its fill once usage passes half (memory, GPU memory), which
// would turn the empty part opaque. Its background is the one of the DirectUI page it sits on.
// Called under g_mutex.
bool PageBackground(HWND chart, DWORD* background, bool fromChart) {
    for (HWND parent = GetParent(chart); parent; parent = GetParent(parent)) {
        auto it = g_surfaces.find(parent);
        if (it != g_surfaces.end() && it->second.hasBackground && !it->second.inheritsBackground) {
            it->second.hostsCharts |= fromChart;  // Scroll bars ask too, on every page.
            *background = it->second.background;
            return true;
        }
    }
    // A page not painted yet: the last page colour, never the chart's own fill.
    *background = g_pageColor;
    return *background != kNoColor;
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
        // During resize chartv can acquire and release the new DC before
        // copying any pixels. Leave that empty DIB transparent; rebuilding
        // its alpha would turn every zero into opaque black. For a GetDC the
        // copies are watched: scanning the empty DIB on every resize step was
        // most of the time spent dragging the Performance splitter.
        bool watched = t_watchedDc == s.dc;
        bool empty = s.fresh && (watched ? !t_watchedDrawn && SampledEmpty(s)
                                         : std::all_of(s.bits, s.bits + s.width * s.height,
                                                       [](DWORD pixel) { return pixel == 0; }));
        if (watched) t_watchedDc = nullptr;
        if (empty) {
            SetRectEmpty(&rc);
        }
        DWORD background;
        s.inheritsBackground = PageBackground(hwnd, &background, true);
        if (s.inheritsBackground) {
            s.background = background;
            s.hasBackground = true;
        }
    }
    if (!IsRectEmpty(&rc)) {
        s.fresh = false;
        bool hadBackground = s.hasBackground;
        DWORD oldBackground = s.background;
        int oldTint = s.tint;
        RebuildAlpha(hwnd, s, rc);
        if (auto text = t_text.find(s.dc); text != t_text.end()) {
            CompositeText(s, rc, text->second);
        }
        Present(hwnd, s, rc);
        if (!hadBackground || s.background != oldBackground || s.tint != oldTint) {
            RedrawScrollBarsOf(hwnd);  // Drawn on this background and tint.
        }
        if (!s.inheritsBackground && HasClass(hwnd, L"DirectUIHWND") && IsWindowVisible(hwnd) &&
            g_pageColor.exchange(s.background) != s.background) {
            // The rest of the window is tinted in this colour (FillClear): cleared again.
            InvalidateRect(GetAncestor(hwnd, GA_ROOT), nullptr, FALSE);
        }
    }
    t_text.erase(s.dc);
    if (--t_paintDepth == 0) {
        CountLostText(t_paintWindow, LostText(rc));
        t_paintWindow = nullptr;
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
    // ScrollBar controls stay in the host: the mod draws its own scroll bars (see UpdateScrollBars).
    if (!dc || g_unloading || !IsListWindow(hwnd) || IsScrollBarControl(hwnd) || !RootIsSubclassedMain(hwnd)) {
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
    } else if (std::lock_guard<std::recursive_mutex> lock(g_mutex); g_surfaces[hwnd].fresh) {
        t_watchedDc = surface;
        t_watchedDrawn = false;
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
        IsSubclassedMain(hwnd) && IsOwnThread(hwnd)) {
        if (!g_frameChangeDropped) {
            g_frameChangeDropped = true;
            ApplyDroppedFrameChange(hwnd);  // Schedules it for the end of the refresh.
        }
        return TRUE;
    }
    return SetWindowPos_Original(hwnd, after, x, y, cx, cy, flags);
}

// Task Manager sets Mica on the main window right before showing it, which is opaque until the mod
// would re-apply Acrylic on the first list paint: the open animation showed a solid dark window.
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD attribute, LPCVOID value, DWORD size) {
    if (attribute == DWMWA_USE_IMMERSIVE_DARK_MODE && value && size == sizeof(BOOL) && IsMainWindow(hwnd)) {
        bool dark = *static_cast<const BOOL*>(value) != FALSE;
        if (g_darkTheme.exchange(dark) != dark) {
            // The page colour is of the old theme. On Settings (XAML only) no list paints to
            // replace it, so the theme's colour is used until one does.
            g_pageColor = kNoColor;
            if (!g_unloading && IsSubclassedMain(hwnd)) {
                RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME);
            }
        }
    }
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

// The row font is swapped where a font is selected into a DC, not where it is created: DirectUI
// caches the fonts it creates for the life of the process, so a swap at creation could only change
// after a restart. Selected in place of Task Manager's font, it is used for measuring and drawing
// alike, so a setting change or unload takes effect with the next layout (see RelayoutDirectUi).
// Each cached DirectUI handle needs its own replacement so SelectObject can return the exact
// original handle even when two fonts have identical metrics. Own lock: selected
// from any thread, also inside g_mutex.
std::mutex g_rowFontLock;
std::unordered_map<HGDIOBJ, HFONT> g_rowFonts;
std::unordered_map<HGDIOBJ, HGDIOBJ> g_originalFonts;
std::vector<HFONT> g_selectedRowFonts;  // Replacements whose original was deleted while selected.

HFONT RowFontFor(HGDIOBJ object) {
    LOGFONTW font{};
    if (!GetObjectW(object, sizeof(font), &font) ||
        font.lfHeight != kRowFontHeight || _wcsicmp(font.lfFaceName, L"Segoe UI") != 0) {
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    auto [it, inserted] = g_rowFonts.try_emplace(object, nullptr);
    if (inserted) {
        font.lfHeight = kServicesFontHeight;
        wcscpy_s(font.lfFaceName, kRowFace);
        if (!(it->second = CreateFontIndirectW(&font))) {
            Wh_Log(L"Row font failed: %u", GetLastError());
        } else {
            g_originalFonts.emplace(it->second, object);
        }
    }
    return it->second;
}

decltype(&DeleteObject) DeleteObject_Original;

BOOL WINAPI DeleteObject_Hook(HGDIOBJ object) {
    if (!object || GetObjectType(object) != OBJ_FONT) {
        return DeleteObject_Original(object);
    }
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    BOOL result = DeleteObject_Original(object);
    if (result) {
        auto it = g_rowFonts.find(object);
        if (it != g_rowFonts.end()) {
            HFONT row = it->second;
            g_originalFonts.erase(row);
            g_rowFonts.erase(it);
            if (row && !DeleteObject_Original(row)) {
                g_selectedRowFonts.push_back(row);  // Still selected in a DC; retried on unload.
            }
        }
    }
    return result;
}

void DeleteRowFonts() {
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    for (auto& [key, font] : g_rowFonts) {
        // Fails only while still selected in some DC: that DC keeps it, Task Manager's next select
        // replaces it.
        if (font && !DeleteObject(font)) {
            Wh_Log(L"Row font still selected, left to Task Manager");
        }
    }
    for (HFONT font : g_selectedRowFonts) {
        if (!DeleteObject(font)) Wh_Log(L"Row font still selected, left to Task Manager");
    }
    g_selectedRowFonts.clear();
    g_rowFonts.clear();
    g_originalFonts.clear();
}

using SelectObject_t = decltype(&SelectObject);
SelectObject_t SelectObject_Original;

HGDIOBJ WINAPI SelectObject_Hook(HDC dc, HGDIOBJ object) {
    if (!object || GetObjectType(object) != OBJ_FONT) {
        return SelectObject_Original(dc, object);
    }
    if (!g_unloading && g_rowFont) {
        if (HFONT row = RowFontFor(object)) {
            object = row;
        }
    }
    HGDIOBJ previous = SelectObject_Original(dc, object);
    std::lock_guard<std::mutex> lock(g_rowFontLock);
    auto it = g_originalFonts.find(previous);
    return it == g_originalFonts.end() ? previous : it->second;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

// Subclassed from creation: until then its background is erased with the opaque class brush, which
// shows during the open animation.
// Everything else done to the main window is undone from its unsubclass message, so nothing else is
// done when this fails.
// Under g_mutex for the reason given at Track.
bool SubclassMain(HWND hwnd) {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (g_unloading) {
        return false;
    }
    if (!SetWindowSubclass(hwnd, MainSubclass, kSubclassId, 0)) {
        Wh_Log(L"Main window subclass failed");
        return false;
    }
    g_mainWindows.insert(hwnd);
    return true;
}

// The XAML handlers are revoked from the main window's unsubclass message, so they are only added
// on a thread whose main window is subclassed: otherwise they could outlive the module.
bool MainSubclassedOnThisThread() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    for (HWND hwnd : g_mainWindows) {
        if (IsOwnThread(hwnd)) {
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
    // Followed from creation: a page can show its ScrollBar controls before it first sets them.
    if (IsScrollBarControl(hwnd) && IsListWindow(hwnd) && RootIsSubclassedMain(hwnd)) {
        Track(hwnd);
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
using Backgrounds = std::unordered_map<uintptr_t, ClearedBackground>;
[[clang::no_destroy]] std::optional<Backgrounds> g_backgrounds{std::in_place};
std::vector<ClearedBrush> g_brushes;  // Weak refs only: safe to destroy at exit.
bool g_brushCleared = false;

wux::DependencyProperty BackgroundProperty(const wux::DependencyObject& element) {
    if (element.try_as<wux::Controls::Panel>()) return wux::Controls::Panel::BackgroundProperty();
    if (element.try_as<wux::Controls::Border>()) return wux::Controls::Border::BackgroundProperty();
    if (element.try_as<wux::Controls::Control>()) return wux::Controls::Control::BackgroundProperty();
    return nullptr;
}

void ClearBackground(const wux::DependencyObject& element) {
    if (!g_backgrounds) return;
    // COM identity is only a lookup key. Check the weak reference before
    // reusing an entry, since a destroyed element's address can be recycled.
    auto identity = element.as<IUnknown>();
    auto key = reinterpret_cast<uintptr_t>(identity.get());
    auto it = g_backgrounds->find(key);
    if (it != g_backgrounds->end() && it->second.element.get() == element) {
        element.SetValue(it->second.property, nullptr);
        return;
    }
    auto property = BackgroundProperty(element);
    if (!property) return;
    g_backgrounds->insert_or_assign(key, ClearedBackground{winrt::make_weak(element), property,
                                                          element.ReadLocalValue(property)});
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
        if (!g_backgrounds) return;
        std::erase_if(*g_backgrounds, [](const auto& entry) { return !entry.second.element.get(); });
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
    std::erase_if(g_pendingLoads, [](const PendingLoad& p) { return !p.page.get(); });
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
    std::erase_if(g_frames, [](const WatchedFrame& f) { return !f.frame.get(); });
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
constexpr UINT kFindPageTimeout = 250;
HWND g_resizedMain;
RECT g_resizedFrom;

void FindFrameAbove(wux::DependencyObject element) {
    for (; element; element = wux::Media::VisualTreeHelper::GetParent(element)) {
        if (auto frame = element.try_as<wux::Controls::Frame>()) {
            g_findFrame = false;
            WatchFrame(frame);
            if (g_resizedMain && !SetTimer(g_resizedMain, kRestoreSizeTimer, 0, nullptr)) {
                Wh_Log(L"Early size restore timer failed: %u", GetLastError());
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

// Task Manager's AppLogic singleton holds the content Frame: read directly, the Frame is found
// without a layout pass, which a maximized or snapped window cannot be given (it would lose that
// state if resized). Only located, not hooked.
using AppLogicCurrent_t = void**(WINAPI*)(void** result);
AppLogicCurrent_t AppLogicCurrent;
using GetContentFrame_t = int32_t(WINAPI*)(void* self, void** result);
GetContentFrame_t AppLogicGetContentFrame;

wux::Controls::Frame AppLogicFrame() {
    if (!AppLogicCurrent || !AppLogicGetContentFrame) {
        return nullptr;
    }
    try {
        winrt::Windows::Foundation::IInspectable logic{nullptr};
        AppLogicCurrent(winrt::put_abi(logic));
        if (!logic) {
            return nullptr;
        }
        winrt::Windows::Foundation::IInspectable content{nullptr};
        winrt::check_hresult(AppLogicGetContentFrame(winrt::get_abi(logic), winrt::put_abi(content)));
        return content ? content.try_as<wux::Controls::Frame>() : nullptr;
    } catch (...) {
        Wh_Log(L"AppLogic frame: %08X", winrt::to_hresult());
        return nullptr;
    }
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
        {{LR"(public: static struct winrt::TaskManagerApp::AppLogic __cdecl winrt::TaskManagerApp::AppLogic::Current(void))"},
         &AppLogicCurrent, nullptr, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::TaskManagerApp::implementation::AppLogic,struct winrt::TaskManagerApp::IAppLogic>::GetContentFrame(void * *))"},
         &AppLogicGetContentFrame, nullptr, true},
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
    if (!SetWindowPos(main, nullptr, 0, 0, g_resizedFrom.right - g_resizedFrom.left,
                      g_resizedFrom.bottom - g_resizedFrom.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE)) {
        Wh_Log(L"Restoring window size after page detection failed: %u", GetLastError());
        return;
    }
    // The page probe resizes DirectUI after the initial font layout. Its periodic
    // updates can skip the start of the header indefinitely. Queue one full paint
    // of the visible hosts at the final size, outside the XAML layout callback.
    if (!g_unloading) RedrawEverything(main, false);
}

// Snapped: a programmatic resize may drop the snap state. user32 export, not in the SDK headers.
bool IsSnapped(HWND hwnd) {
    using IsWindowArranged_t = BOOL(WINAPI*)(HWND);
    static auto isWindowArranged = reinterpret_cast<IsWindowArranged_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "IsWindowArranged"));
    return isWindowArranged && isWindowArranged(hwnd);
}

void FindPageNow(HWND main) {
    if (g_unloading || g_resizedMain) {
        return;
    }
    if (auto frame = AppLogicFrame()) {
        WatchFrame(frame);
        RedrawEverything(main, false);
        return;
    }
    if (IsIconic(main) || IsZoomed(main) || IsSnapped(main)) {
        return;  // The header turns transparent at the next page switch.
    }
    if (!GetWindowRect(main, &g_resizedFrom) || !SetTimer(main, kRestoreSizeTimer, kFindPageTimeout, nullptr)) {
        Wh_Log(L"Preparing page detection failed: %u", GetLastError());
        return;  // Nothing would put the size back.
    }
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
    bool measured = MeasureProcesses_Original && MeasurePerformance_Original;
    bool direct = AppLogicCurrent && AppLogicGetContentFrame;
    if ((measured || direct) && !SetTimer(main, kFindPageTimer, 0, nullptr)) {
        Wh_Log(L"Page detection timer failed: %u", GetLastError());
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
    for (auto& [key, cleared] : *g_backgrounds) {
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
    // Set before the mod was loaded, so the hook has not seen it.
    BOOL dark = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(main, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark)))) {
        g_darkTheme = dark != FALSE;
    }
    ApplyBackdrop(main);
    SetHostsAlpha(main, kHostAlpha);
    xaml::ClearPageBackgroundBrush();
    xaml::FindCurrentPage(main);
    RelayoutDirectUi(main);  // Laid out with Task Manager's font before the mod was loaded.
    RedrawEverything(main);
    // Its ScrollBar controls exist already, so no creation or message has made them tracked.
    EnumChildWindows(main, [](HWND child, LPARAM) -> BOOL {
        if (IsHostWindow(child)) {
            UpdateScrollBarsUnder(child);
        }
        return TRUE;
    }, 0);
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
    // Set-up must finish on the UI thread before hooks may run there, and unload must likewise
    // wait for the undo: a timeout would leave subclass procedures pointing into a freed DLL.
    SendMessageW(main, kSetUpMessage, 0, 0);
    UnhookWindowsHookEx(hook);
}

void FreeAllSurfaces() {
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    // A paint still redirected into a surface keeps using its DC; leave that one rather than
    // free it under the painting thread.
    std::erase_if(g_surfaces, [](auto& entry) {
        if (entry.second.depth) {
            Wh_Log(L"Surface still painting at unload, left allocated");
            return false;
        }
        FreeSurface(entry.second);
        return true;
    });
    for (auto& [hwnd, view] : g_scrollBars) {
        FreeSurface(view.image);
    }
    g_scrollBars.clear();
    g_paneBars.clear();
    g_pendingClears.clear();
    g_clearsSince.clear();
}

void LoadSettings() {
    int percent = std::clamp(Wh_GetIntSetting(L"backgroundOpacity"), 0, 100);
    g_tintAlpha = (percent * 255 + 50) / 100;
    g_rowFont = Wh_GetIntSetting(L"rowFont") != 0;
}

// The lists are repainted with the new tint and row font.
// Engine thread: the windows are only invalidated, their own threads repaint them.
void ApplySettings(bool fontChanged) {
    std::vector<HWND> mains;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        mains.assign(g_mainWindows.begin(), g_mainWindows.end());
    }
    for (HWND main : mains) {
        RedrawEverything(main, false);
        if (fontChanged && !PostMessageW(main, kRelayoutMessage, 0, 0)) {
            Wh_Log(L"Relayout post failed: %u", GetLastError());
        }
    }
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
    kRelayoutMessage = RegisterWindowMessageW(L"translucent-taskmgr-relayout");
    kFlushHeldMessage = RegisterWindowMessageW(L"translucent-taskmgr-flush-held");
    if (!kUnsubclassMessage || !kSetUpMessage || !kRelayoutMessage || !kFlushHeldMessage) {
        Wh_Log(L"RegisterWindowMessage failed: %u", GetLastError());
        return FALSE;  // 0 would be taken for WM_NULL.
    }
    LoadSettings();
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
    WindhawkUtils::SetFunctionHook(SetScrollInfo, SetScrollInfo_Hook, &SetScrollInfo_Original);
    WindhawkUtils::SetFunctionHook(SelectObject, SelectObject_Hook, &SelectObject_Original);
    WindhawkUtils::SetFunctionHook(DeleteObject, DeleteObject_Hook, &DeleteObject_Original);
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
    g_heldTimer = CreateThreadpoolTimer(FlushHeldSoon, nullptr, nullptr);
    if (!g_heldTimer) {
        Wh_Log(L"Held paint timer failed: %u", GetLastError());  // Held paints then wait for WM_TIMER.
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    SetUpRunningTaskManager();
}

void Wh_ModSettingsChanged() {
    bool oldFont = g_rowFont;
    LoadSettings();
    ApplySettings(oldFont != g_rowFont);
}

void Wh_ModBeforeUninit() {
    StopRefresh();  // Sets g_unloading under the refresh lock; the refresh presents call trampolines.
    // Barrier: a sent message is processed only between messages, so a paint redirected before
    // g_unloading was set has reached its EndPaint/ReleaseDC while the hooks still exist.
    std::vector<HWND> mains;
    {
        std::lock_guard<std::recursive_mutex> lock(g_mutex);
        mains.assign(g_mainWindows.begin(), g_mainWindows.end());
    }
    for (HWND main : mains) {
        if (IsWindow(main)) SendMessageW(main, WM_NULL, 0, 0);
    }
    // After the barrier: no paint is redirected any more, so nothing arms the timer again.
    if (g_heldTimer) {
        SetThreadpoolTimer(g_heldTimer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_heldTimer, TRUE);
        CloseThreadpoolTimer(g_heldTimer);
        g_heldTimer = nullptr;
    }
}

void Wh_ModUninit() {
    // The refresh thread was stopped in Wh_ModBeforeUninit. Each window undoes its changes on its own
    // thread.
    RemoveSubclasses();
    FreeAllSurfaces();
    ReleaseText();
    DeleteGreyFonts();
    DeleteRowFonts();
}
