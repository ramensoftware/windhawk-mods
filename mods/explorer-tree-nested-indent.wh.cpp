// ==WindhawkMod==
// @id              explorer-tree-nested-indent
// @name            Explorer Tree Nested Indent
// @description     Sets a custom horizontal indent width (in spaces) and vertical guide lines for nested folders
// @version         1.7.0
// @author          Ivan Holik
// @github          https://github.com/vanomuradeli
// @homepage        https://github.com/vanomuradeli/windhawk-mods
// @include         *
// @compilerOptions -lcomctl32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Tree Nested Indent

Customizes the horizontal indentation width of nested folders in the Windows
File Explorer navigation pane and standard Open/Save file dialogs
(`NamespaceTreeControl`), with optional vertical guide lines for each
ancestor level.

![Demo](https://raw.githubusercontent.com/vanomuradeli/windhawk-mods/main/assets/explorer-tree-nested-indent/demo-1-6-0.gif)

## Settings

- **Show vertical indent lines:** Draws subtle vertical guide lines for
  nested folder levels (default: `true`).
- **Custom line color:** Use a fixed custom color for the guide lines
  instead of auto-adapting to the current theme (default: `false`).
  Recommended when using translucent-window mods (such as *Windows 11
  File Explorer Styler* with the entire-window effect).
- **Line color:** Color of the vertical guide lines when **Custom line
  color** is enabled (default: `#D6D6D6`).
- **Custom indent width:** Enables overriding the default horizontal indent
  width per nesting level (default: `true`).
- **Indent width (spaces):** Horizontal offset per nesting level measured in
  space characters of the folder tree font (`4`–`20`, default: `7`). Applies
  when **Custom indent width** is enabled.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showLines: true
  $name: Show vertical indent lines
  $description: Draw vertical guide lines for nested folder levels
- customLineColor: false
  $name: Custom line color
  $description: Use a fixed custom color for the guide lines instead of auto-adapting to the current theme
- lineColor: "#D6D6D6"
  $name: Line color
  $description: Color of the vertical guide lines (only applies when Custom line color is enabled)
  #! $format: colorRgb
  #! $showIf:
  #!   customLineColor: true
- customIndent: true
  $name: Custom indent width
  $description: Override the default horizontal indent width per nesting level
- indentSpaces: 7
  $name: Indent width (spaces)
  $description: Horizontal offset per nesting level measured in space characters of the folder tree font (4-20). Applies when Custom indent width is enabled.
  #! $min: 4
  #! $max: 20
  #! $showIf:
  #!   customIndent: true
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ============================================================================
// Constants and data structures
// ============================================================================

constexpr int kMaxTreeDepth = 64;

struct TreeIndentMetrics {
    int defaultIndentPx = 0;
    int customIndentPx = 0;
};

struct PaintCycleCache {
    HWND hTree = nullptr;
    UINT dpi = 96;
    TreeIndentMetrics indent = {};
    COLORREF lineColor = RGB(214, 214, 214);
    bool hasSampledLineColor = false;
    RECT rcClient = {};
    int scrollX = 0;
    bool hasClientRect = false;
};

// ============================================================================
// Global and thread-local state + original hook pointers
// ============================================================================

std::atomic<bool> g_customIndent{true};
std::atomic<int> g_indentSpaces{7};
std::atomic<bool> g_showLines{true};
std::atomic<bool> g_customLineColor{false};
std::atomic<COLORREF> g_lineColor{RGB(214, 214, 214)};
std::atomic<HBRUSH> g_alphaBrush{nullptr};
std::atomic<bool> g_unloading{false};

std::mutex g_treesMutex;
std::unordered_set<HWND> g_subclassedTrees;
std::unordered_set<HWND> g_subclassedParents;

std::mutex g_cacheMutex;
std::unordered_map<UINT64, int> g_cachedSpaceIndent;
std::unordered_map<HWND, COLORREF> g_cachedLineColors;

thread_local int g_paintingShiftX = 0;
thread_local bool g_hasActiveMouseOrigX = false;
thread_local int g_activeMouseOrigX = 0;
thread_local bool g_internalHitTest = false;
thread_local PaintCycleCache g_paintCache = {};

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

using GdiAlphaBlend_t = decltype(&GdiAlphaBlend);
GdiAlphaBlend_t GdiAlphaBlend_Original;

// ============================================================================
// Pure calculation helpers (no Win32 side effects)
// ============================================================================

int CalcFallbackDefaultIndentPx(UINT dpi) {
    return MulDiv(20, dpi, 96);
}

int CalcFallbackSpaceWidthPx(int indentSpaces, UINT dpi) {
    return MulDiv(indentSpaces * 10, dpi, 30);
}

int CalcItemExtraShiftX(int level, int defaultIndentPx, int customIndentPx) {
    int delta = customIndentPx - defaultIndentPx;
    if (delta == 0 || level <= 0) {
        return 0;
    }
    return level * delta;
}

int CalcGuideLineX(int ancestorIndex, int defaultIndentPx, int customIndentPx, bool hasButtonRect, int buttonLeft) {
    int baseOffset = defaultIndentPx / 2;
    if (hasButtonRect) {
        int delta = customIndentPx - defaultIndentPx;
        return buttonLeft + baseOffset + ancestorIndex * delta;
    }
    return ancestorIndex * customIndentPx + baseOffset;
}

bool ShouldCompensatePinIconX(int xoriginDest, int wDest, int clientRight, int scrollX, UINT dpi) {
    if (clientRight <= 0) {
        return false;
    }
    int viewRight = clientRight + scrollX;
    int distFromRight = viewRight - (xoriginDest + wDest);
    int minMargin = -MulDiv(4, dpi, 96);
    int maxMargin = MulDiv(14, dpi, 96);
    return (xoriginDest > scrollX + clientRight / 2 &&
            distFromRight >= minMargin && distFromRight <= maxMargin);
}

int ClampColorChannel(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

// Parses #RRGGBB / RRGGBB (case-insensitive, ignores surrounding whitespace). Returns false on failure.
bool ParseColorHex(const wchar_t* hex, COLORREF* outColor) {
    if (!hex || !outColor) {
        return false;
    }
    auto isSpace = [](wchar_t c) {
        return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n';
    };
    while (isSpace(*hex)) {
        ++hex;
    }
    if (*hex == L'#') {
        ++hex;
    }
    auto hexToNibble = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
        if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
        return -1;
    };
    int nibbles[6];
    for (int i = 0; i < 6; ++i) {
        nibbles[i] = hexToNibble(hex[i]);
        if (nibbles[i] < 0) {
            return false;
        }
    }
    const wchar_t* tail = hex + 6;
    while (isSpace(*tail)) {
        ++tail;
    }
    if (*tail != L'\0') {
        return false;
    }
    *outColor = RGB(
        (nibbles[0] << 4) | nibbles[1],
        (nibbles[2] << 4) | nibbles[3],
        (nibbles[4] << 4) | nibbles[5]);
    return true;
}

COLORREF CalcGuideLineColor(COLORREF bkColor) {
    constexpr int kContrastDelta = 42;
    int r = GetRValue(bkColor);
    int g = GetGValue(bkColor);
    int b = GetBValue(bkColor);
    int luminance = (r * 299 + g * 587 + b * 114) / 1000;
    int delta = (luminance < 128) ? kContrastDelta : -kContrastDelta;
    return RGB(
        ClampColorChannel(r + delta),
        ClampColorChannel(g + delta),
        ClampColorChannel(b + delta));
}

// ============================================================================
// Win32 / TreeView query helpers
// ============================================================================

UINT GetWindowDpi(HWND hWnd) {
    UINT dpi = GetDpiForWindow(hWnd);
    return (dpi != 0) ? dpi : 96;
}

bool HasWindowClass(HWND hWnd, const wchar_t* expectedClass) {
    if (!hWnd) {
        return false;
    }
    wchar_t className[64];
    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
           wcscmp(className, expectedClass) == 0;
}

bool IsNamespaceTreeControl(HWND hWnd) {
    return HasWindowClass(hWnd, L"NamespaceTreeControl");
}

bool IsNavigationTreeView(HWND hWnd) {
    return HasWindowClass(hWnd, L"SysTreeView32") &&
           IsNamespaceTreeControl(GetParent(hWnd));
}

HTREEITEM GetParentTreeItem(HWND hTree, HTREEITEM hItem) {
    return reinterpret_cast<HTREEITEM>(
        SendMessageW(hTree, TVM_GETNEXTITEM, TVGN_PARENT, reinterpret_cast<LPARAM>(hItem)));
}

bool IsHiddenRootItem(HWND hTree, HTREEITEM hItem) {
    if (!hItem) {
        return false;
    }
    if (GetParentTreeItem(hTree, hItem) != nullptr) {
        return false;
    }
    RECT rc = {};
    *reinterpret_cast<HTREEITEM*>(&rc) = hItem;
    LRESULT res = SendMessageW(hTree, TVM_GETITEMRECT, FALSE, reinterpret_cast<LPARAM>(&rc));
    return (!res || rc.bottom <= rc.top);
}

int CollectVisibleAncestors(HWND hTree, HTREEITEM hItem, HTREEITEM* outAncestors, int maxAncestors) {
    int count = 0;
    HTREEITEM hCurr = hItem;
    while (hCurr && count < maxAncestors) {
        hCurr = GetParentTreeItem(hTree, hCurr);
        if (hCurr && !IsHiddenRootItem(hTree, hCurr)) {
            if (outAncestors) {
                outAncestors[count] = hCurr;
            }
            count++;
        }
    }
    return count;
}

int GetItemLevel(HWND hTree, HTREEITEM hItem) {
    return CollectVisibleAncestors(hTree, hItem, nullptr, kMaxTreeDepth);
}

HTREEITEM HitTestItemAtY(HWND hTree, int y) {
    TVHITTESTINFO probe = {};
    probe.pt = {1, y};
    g_internalHitTest = true;
    HTREEITEM hItem = reinterpret_cast<HTREEITEM>(
        SendMessageW(hTree, TVM_HITTEST, 0, reinterpret_cast<LPARAM>(&probe)));
    g_internalHitTest = false;
    return hItem;
}

// ============================================================================
// Tree metrics and WM_PAINT cycle cache
// ============================================================================

int QueryDefaultIndent(HWND hTree, UINT dpi) {
    int indent = static_cast<int>(SendMessageW(hTree, TVM_GETINDENT, 0, 0));
    if (indent <= 0) {
        indent = CalcFallbackDefaultIndentPx(dpi);
    }
    return indent;
}

int QueryIndentWidthPx(HWND hTree, UINT dpi) {
    int indentSpaces = g_indentSpaces.load(std::memory_order_relaxed);
    if (indentSpaces <= 0) {
        return 0;
    }

    HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(hTree, WM_GETFONT, 0, 0));
    UINT64 cacheKey = (static_cast<UINT64>(reinterpret_cast<uintptr_t>(hFont)) << 16) ^ static_cast<UINT64>(dpi);

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto it = g_cachedSpaceIndent.find(cacheKey);
        if (it != g_cachedSpaceIndent.end()) {
            return it->second;
        }
    }

    int widthPx = 0;
    HDC hdc = GetDC(hTree);
    if (hdc) {
        HFONT hUseFont = hFont ? hFont : static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        HGDIOBJ hOldFont = SelectObject(hdc, hUseFont);

        std::wstring spaces(static_cast<size_t>(indentSpaces), L' ');
        SIZE sz = {};
        if (GetTextExtentPoint32W(hdc, spaces.c_str(), indentSpaces, &sz)) {
            widthPx = static_cast<int>(sz.cx);
        }

        SelectObject(hdc, hOldFont);
        ReleaseDC(hTree, hdc);
    }

    if (widthPx <= 0) {
        widthPx = CalcFallbackSpaceWidthPx(indentSpaces, dpi);
    }

    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        g_cachedSpaceIndent[cacheKey] = widthPx;
    }
    return widthPx;
}

TreeIndentMetrics QueryTreeIndentMetrics(HWND hTree, UINT dpi) {
    TreeIndentMetrics metrics = {};
    metrics.defaultIndentPx = QueryDefaultIndent(hTree, dpi);
    metrics.customIndentPx = g_customIndent.load(std::memory_order_relaxed)
        ? QueryIndentWidthPx(hTree, dpi)
        : metrics.defaultIndentPx;
    return metrics;
}

TreeIndentMetrics GetTreeIndentMetrics(HWND hTree) {
    if (g_paintCache.hTree == hTree) {
        return g_paintCache.indent;
    }
    return QueryTreeIndentMetrics(hTree, GetWindowDpi(hTree));
}

COLORREF QueryIndentLineColor(HWND hTree) {
    COLORREF bkColor = TreeView_GetBkColor(hTree);
    if (bkColor == CLR_NONE) {
        bkColor = GetSysColor(COLOR_WINDOW);
    }
    return CalcGuideLineColor(bkColor);
}

void TrySamplePaintCycleLineColor(HWND hTree, HDC hdc, const RECT& rcRow, UINT itemState) {
    if (g_paintCache.hTree != hTree || g_paintCache.hasSampledLineColor) {
        return;
    }
    if ((itemState & (CDIS_SELECTED | CDIS_HOT | CDIS_FOCUS)) != 0) {
        return;
    }
    int sampleX = (rcRow.left > 0) ? rcRow.left : 0;
    int sampleY = (rcRow.top > 0) ? rcRow.top : 0;
    if (sampleX >= rcRow.right || sampleY >= rcRow.bottom) {
        return;
    }
    COLORREF pixel = GetPixel(hdc, sampleX, sampleY);
    if (pixel != CLR_INVALID) {
        COLORREF lineColor = CalcGuideLineColor(pixel);
        g_paintCache.lineColor = lineColor;
        g_paintCache.hasSampledLineColor = true;
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        g_cachedLineColors[hTree] = lineColor;
    }
}

COLORREF GetIndentLineColor(HWND hTree) {
    if (g_paintCache.hTree == hTree) {
        return g_paintCache.lineColor;
    }
    if (g_customLineColor.load(std::memory_order_relaxed)) {
        return g_lineColor.load(std::memory_order_relaxed);
    }
    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        auto it = g_cachedLineColors.find(hTree);
        if (it != g_cachedLineColors.end()) {
            return it->second;
        }
    }
    return QueryIndentLineColor(hTree);
}

PaintCycleCache BuildPaintCycleCache(HWND hTree) {
    PaintCycleCache cache = {};
    cache.hTree = hTree;
    cache.dpi = GetWindowDpi(hTree);
    cache.indent = QueryTreeIndentMetrics(hTree, cache.dpi);
    if (g_customLineColor.load(std::memory_order_relaxed)) {
        cache.lineColor = g_lineColor.load(std::memory_order_relaxed);
        cache.hasSampledLineColor = true;
    } else {
        bool hasCachedColor = false;
        {
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            auto it = g_cachedLineColors.find(hTree);
            if (it != g_cachedLineColors.end()) {
                cache.lineColor = it->second;
                hasCachedColor = true;
            }
        }
        if (!hasCachedColor) {
            cache.lineColor = QueryIndentLineColor(hTree);
        }
    }
    cache.hasClientRect = (GetClientRect(hTree, &cache.rcClient) != FALSE && cache.rcClient.right > 0);
    if (cache.hasClientRect) {
        cache.scrollX = GetScrollPos(hTree, SB_HORZ);
    }
    return cache;
}

int GetExtraShiftForItem(HWND hTree, HTREEITEM hItem) {
    if (!hItem) {
        return 0;
    }
    TreeIndentMetrics metrics = GetTreeIndentMetrics(hTree);
    if (metrics.customIndentPx == metrics.defaultIndentPx) {
        return 0;
    }
    return CalcItemExtraShiftX(GetItemLevel(hTree, hItem), metrics.defaultIndentPx, metrics.customIndentPx);
}

int GetExtraShiftAtY(HWND hTree, int y) {
    return GetExtraShiftForItem(hTree, HitTestItemAtY(hTree, y));
}

// ============================================================================
// Vertical guide line rendering
// ============================================================================

// Pattern brush with only the alpha bits set (0xFF000000). Used to force GDI
// pixels opaque under translucent-window mods (File Explorer Styler, etc.).
HBRUSH GetOrCreateAlphaBrush() {
    HBRUSH hBrush = g_alphaBrush.load(std::memory_order_acquire);
    if (hBrush) {
        return hBrush;
    }
    struct {
        BITMAPINFOHEADER header;
        DWORD bits[1];
    } dib = {{sizeof(BITMAPINFOHEADER), 1, 1, 1, 32, BI_RGB}, {0xFF000000}};
    HBRUSH hNewBrush = CreateDIBPatternBrushPt(&dib, DIB_RGB_COLORS);
    if (!hNewBrush) {
        return nullptr;
    }
    HBRUSH expected = nullptr;
    if (!g_alphaBrush.compare_exchange_strong(
            expected, hNewBrush, std::memory_order_release, std::memory_order_acquire)) {
        DeleteObject(hNewBrush);
        return expected;
    }
    return hNewBrush;
}

void DestroyAlphaBrush() {
    HBRUSH hBrush = g_alphaBrush.exchange(nullptr, std::memory_order_acq_rel);
    if (hBrush) {
        DeleteObject(hBrush);
    }
}

void DrawIndentLines(HWND hTree, HDC hdc, HTREEITEM hItem, const RECT& rcRow, UINT itemState) {
    if (!g_showLines.load(std::memory_order_relaxed) || !hItem || rcRow.bottom <= rcRow.top) {
        return;
    }

    TrySamplePaintCycleLineColor(hTree, hdc, rcRow, itemState);

    HTREEITEM ancestors[kMaxTreeDepth];
    int level = CollectVisibleAncestors(hTree, hItem, ancestors, kMaxTreeDepth);

    if (level <= 0) {
        return;
    }

    TreeIndentMetrics metrics = GetTreeIndentMetrics(hTree);

    COLORREF lineColor = GetIndentLineColor(hTree);
    HBRUSH hBrush = static_cast<HBRUSH>(GetStockObject(DC_BRUSH));
    COLORREF prevColor = SetDCBrushColor(hdc, lineColor);

    // Force alpha channel to opaque under translucent-window mods
    // (e.g. Windows 11 File Explorer Styler with entire-window effect).
    constexpr DWORD kRopDestOrPattern = 0x00FA0089;
    HBRUSH hAlphaBrush = GetOrCreateAlphaBrush();
    HGDIOBJ hPrevBrush = hAlphaBrush ? SelectObject(hdc, hAlphaBrush) : nullptr;
    int lineHeight = rcRow.bottom - rcRow.top;

    for (int k = 0; k < level; ++k) {
        HTREEITEM hAncestor = ancestors[level - 1 - k];

        RECT rcButton = {};
        TVGETITEMPARTRECTINFO partInfo = {hAncestor, &rcButton, TVGIPR_BUTTON};
        bool hasButtonRect = SendMessageW(
            hTree, TVM_GETITEMPARTRECT, 0, reinterpret_cast<LPARAM>(&partInfo)) != 0;

        int lineX = CalcGuideLineX(k, metrics.defaultIndentPx, metrics.customIndentPx, hasButtonRect, rcButton.left);
        RECT rcLine = {lineX, rcRow.top, lineX + 1, rcRow.bottom};
        FillRect(hdc, &rcLine, hBrush);

        if (hPrevBrush) {
            PatBlt(hdc, lineX, rcRow.top, 1, lineHeight, kRopDestOrPattern);
        }
    }

    if (hPrevBrush) {
        SelectObject(hdc, hPrevBrush);
    }
    SetDCBrushColor(hdc, prevColor);
}

void RestorePaintingViewportShift(HDC hdc, RECT* pItemRect = nullptr) {
    if (g_paintingShiftX != 0) {
        OffsetViewportOrgEx(hdc, -g_paintingShiftX, 0, nullptr);
        if (pItemRect) {
            pItemRect->left += g_paintingShiftX;
        }
        g_paintingShiftX = 0;
    }
}

// ============================================================================
// Subclassing and message handling for tree and parent windows
// ============================================================================

LRESULT HandleNavigationTreeCustomDraw(
    HWND hParent,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    LPNMTVCUSTOMDRAW pTvcd) {
    HWND hTree = pTvcd->nmcd.hdr.hwndFrom;
    DWORD stage = pTvcd->nmcd.dwDrawStage;

    switch (stage) {
        case CDDS_PREPAINT: {
            RestorePaintingViewportShift(pTvcd->nmcd.hdc);
            LRESULT res = DefSubclassProc(hParent, uMsg, wParam, lParam);
            return res | CDRF_NOTIFYITEMDRAW;
        }
        case CDDS_ITEMPREPAINT: {
            RestorePaintingViewportShift(pTvcd->nmcd.hdc);

            HTREEITEM hItem = reinterpret_cast<HTREEITEM>(pTvcd->nmcd.dwItemSpec);
            int dx = GetExtraShiftForItem(hTree, hItem);

            LRESULT res = DefSubclassProc(hParent, uMsg, wParam, lParam);

            if (dx != 0) {
                OffsetViewportOrgEx(pTvcd->nmcd.hdc, dx, 0, nullptr);
                pTvcd->nmcd.rc.left -= dx;
                g_paintingShiftX = dx;
            }

            return res | CDRF_NOTIFYPOSTPAINT;
        }
        case CDDS_ITEMPOSTPAINT: {
            RestorePaintingViewportShift(pTvcd->nmcd.hdc, &pTvcd->nmcd.rc);
            HTREEITEM hItem = reinterpret_cast<HTREEITEM>(pTvcd->nmcd.dwItemSpec);

            DrawIndentLines(hTree, pTvcd->nmcd.hdc, hItem, pTvcd->nmcd.rc, pTvcd->nmcd.uItemState);
            return DefSubclassProc(hParent, uMsg, wParam, lParam);
        }
        case CDDS_POSTPAINT: {
            RestorePaintingViewportShift(pTvcd->nmcd.hdc);
            return DefSubclassProc(hParent, uMsg, wParam, lParam);
        }
        default:
            return DefSubclassProc(hParent, uMsg, wParam, lParam);
    }
}

LRESULT HandleTreeGetItemRect(HWND hTree, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    RECT* pRc = reinterpret_cast<RECT*>(lParam);
    HTREEITEM hItem = *reinterpret_cast<HTREEITEM*>(pRc);
    LRESULT res = DefSubclassProc(hTree, uMsg, wParam, lParam);
    if (res) {
        int dx = GetExtraShiftForItem(hTree, hItem) - g_paintingShiftX;
        if (dx != 0) {
            OffsetRect(pRc, dx, 0);
        }
    }
    return res;
}

LRESULT HandleTreeHitTest(HWND hTree, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    LPTVHITTESTINFO pHt = reinterpret_cast<LPTVHITTESTINFO>(lParam);
    int origX = pHt->pt.x;

    int dx = GetExtraShiftAtY(hTree, pHt->pt.y);
    if (dx != 0 && (!g_hasActiveMouseOrigX || origX == g_activeMouseOrigX)) {
        pHt->pt.x = origX - dx;
        LRESULT res = DefSubclassProc(hTree, uMsg, wParam, lParam);
        pHt->pt.x = origX;
        return res;
    }
    return DefSubclassProc(hTree, uMsg, wParam, lParam);
}

LRESULT CALLBACK ParentSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR dwRefData) {
    if (uMsg == WM_NCDESTROY) {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        g_subclassedParents.erase(hWnd);
    } else if (uMsg == WM_NOTIFY) {
        LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
        if (pnmh && pnmh->code == NM_CUSTOMDRAW && IsNavigationTreeView(pnmh->hwndFrom)) {
            return HandleNavigationTreeCustomDraw(
                hWnd, uMsg, wParam, lParam, reinterpret_cast<LPNMTVCUSTOMDRAW>(lParam));
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK TreeViewSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR dwRefData) {
    switch (uMsg) {
        case TVM_GETITEMRECT: {
            if (wParam != FALSE && lParam) {
                return HandleTreeGetItemRect(hWnd, uMsg, wParam, lParam);
            }
            break;
        }
        case TVM_HITTEST: {
            if (!g_internalHitTest && lParam) {
                return HandleTreeHitTest(hWnd, uMsg, wParam, lParam);
            }
            break;
        }
        case WM_MOUSEMOVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDOWN:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONDOWN:
        case WM_MBUTTONUP:
        case WM_MBUTTONDBLCLK: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);

            int dx = GetExtraShiftAtY(hWnd, y);
            if (dx != 0) {
                g_hasActiveMouseOrigX = true;
                g_activeMouseOrigX = x;
                lParam = MAKELPARAM(x - dx, y);
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                g_hasActiveMouseOrigX = false;
                return res;
            }
            break;
        }
        case WM_PAINT: {
            g_paintingShiftX = 0;
            PaintCycleCache prevPaintCache = g_paintCache;
            g_paintCache = BuildPaintCycleCache(hWnd);
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            g_paintCache = prevPaintCache;
            g_paintingShiftX = 0;
            return res;
        }
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE: {
            std::lock_guard<std::mutex> lock(g_cacheMutex);
            g_cachedLineColors.erase(hWnd);
            break;
        }
        case WM_NCDESTROY: {
            {
                std::lock_guard<std::mutex> lock(g_treesMutex);
                g_subclassedTrees.erase(hWnd);
            }
            {
                std::lock_guard<std::mutex> lock(g_cacheMutex);
                g_cachedLineColors.erase(hWnd);
            }
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void EnsureTreeSubclassed(HWND hWnd) {
    bool needTreeSubclass = false;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        needTreeSubclass = g_subclassedTrees.insert(hWnd).second;
    }
    if (needTreeSubclass &&
        !WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, TreeViewSubclassProc, 0)) {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        g_subclassedTrees.erase(hWnd);
    }

    HWND hParent = GetParent(hWnd);
    if (hParent) {
        bool needParentSubclass = false;
        {
            std::lock_guard<std::mutex> lock(g_treesMutex);
            if (g_unloading.load(std::memory_order_acquire)) {
                return;
            }
            needParentSubclass = g_subclassedParents.insert(hParent).second;
        }
        if (needParentSubclass &&
            !WindhawkUtils::SetWindowSubclassFromAnyThread(hParent, ParentSubclassProc, 0)) {
            std::lock_guard<std::mutex> lock(g_treesMutex);
            g_subclassedParents.erase(hParent);
        }
    }
}

void RemoveAllTreeSubclasses() {
    std::vector<HWND> trees;
    std::vector<HWND> parents;
    {
        std::lock_guard<std::mutex> lock(g_treesMutex);
        g_unloading.store(true, std::memory_order_release);
        trees.assign(g_subclassedTrees.begin(), g_subclassedTrees.end());
        parents.assign(g_subclassedParents.begin(), g_subclassedParents.end());
        g_subclassedTrees.clear();
        g_subclassedParents.clear();
    }

    for (HWND hWnd : trees) {
        if (IsWindow(hWnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TreeViewSubclassProc);
        }
    }
    for (HWND hParent : parents) {
        if (IsWindow(hParent)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hParent, ParentSubclassProc);
        }
    }
}

// ============================================================================
// Win32 API hooks and mod lifecycle
// ============================================================================

HWND WINAPI CreateWindowExW_Hook(
    DWORD dwExStyle,
    LPCWSTR lpClassName,
    LPCWSTR lpWindowName,
    DWORD dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    HWND hWndParent,
    HMENU hMenu,
    HINSTANCE hInstance,
    LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);

    if (hWnd && !g_unloading.load(std::memory_order_acquire) && IsNavigationTreeView(hWnd)) {
        EnsureTreeSubclassed(hWnd);
    }
    return hWnd;
}

BOOL WINAPI GdiAlphaBlend_Hook(
    HDC hdcDest,
    int xoriginDest,
    int yoriginDest,
    int wDest,
    int hDest,
    HDC hdcSrc,
    int xoriginSrc,
    int yoriginSrc,
    int wSrc,
    int hSrc,
    BLENDFUNCTION ftn) {
    if (g_paintingShiftX != 0 && g_paintCache.hTree != nullptr && g_paintCache.hasClientRect) {
        if (ShouldCompensatePinIconX(
                xoriginDest, wDest, g_paintCache.rcClient.right, g_paintCache.scrollX, g_paintCache.dpi)) {
            xoriginDest -= g_paintingShiftX;
        }
    }
    return GdiAlphaBlend_Original(
        hdcDest, xoriginDest, yoriginDest, wDest, hDest,
        hdcSrc, xoriginSrc, yoriginSrc, wSrc, hSrc, ftn);
}

BOOL CALLBACK EnumChildProc(HWND hWnd, LPARAM lParam) {
    if (IsNavigationTreeView(hWnd)) {
        if (lParam != 0) {
            EnsureTreeSubclassed(hWnd);
        }
        InvalidateRect(hWnd, nullptr, TRUE);
    }
    return TRUE;
}

BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        EnumChildWindows(hWnd, EnumChildProc, lParam);
    }
    return TRUE;
}

void RefreshExistingTrees(bool active) {
    {
        std::lock_guard<std::mutex> lock(g_cacheMutex);
        g_cachedSpaceIndent.clear();
        g_cachedLineColors.clear();
    }
    EnumWindows(EnumWindowsProc, active ? 1 : 0);
}

void LoadSettings() {
    g_customIndent.store(Wh_GetIntSetting(L"customIndent") != 0, std::memory_order_relaxed);
    int indentSpaces = Wh_GetIntSetting(L"indentSpaces");
    if (indentSpaces < 4) {
        indentSpaces = 4;
    } else if (indentSpaces > 20) {
        indentSpaces = 20;
    }
    g_indentSpaces.store(indentSpaces, std::memory_order_relaxed);
    g_showLines.store(Wh_GetIntSetting(L"showLines") != 0, std::memory_order_relaxed);

    g_customLineColor.store(Wh_GetIntSetting(L"customLineColor") != 0, std::memory_order_relaxed);

    COLORREF parsedColor = RGB(214, 214, 214);
    WindhawkUtils::StringSetting colorStr(Wh_GetStringSetting(L"lineColor"));
    if (!ParseColorHex(colorStr, &parsedColor)) {
        Wh_Log(L"Invalid lineColor: %s", colorStr.get());
    }
    g_lineColor.store(parsedColor, std::memory_order_relaxed);
}

BOOL Wh_ModInit() {
    g_unloading.store(false, std::memory_order_release);
    LoadSettings();

    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original)) {
        return FALSE;
    }
    WindhawkUtils::SetFunctionHook(GdiAlphaBlend, GdiAlphaBlend_Hook, &GdiAlphaBlend_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    RefreshExistingTrees(true);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RefreshExistingTrees(true);
}

void Wh_ModBeforeUninit() {
    RemoveAllTreeSubclasses();
    RefreshExistingTrees(false);
    DestroyAlphaBrush();
}