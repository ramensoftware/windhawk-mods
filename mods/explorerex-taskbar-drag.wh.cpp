// ==WindhawkMod==
// @id              explorerex-taskbar-drag
// @name            ExplorerEx Taskbar Button Drag
// @description     Enables dragging your apps on the taskbar.
// @version         1.4
// @author          14sev6
// @github          https://github.com/14sev6
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ExplorerEx Taskbar Button Drag (Revistalized)

Enables smooth drag-and-drop reordering for running apps on the `ExplorerEx` taskbar while keeping Aero Glass intact.

![Dragging taskbar buttons in ExplorerEx](https://raw.githubusercontent.com/14sev6/windhawk-assets/c12695021029a25c465e5352997ce6fc8cfc05ae/exexgif.gif)

## Features
- Click and drag any running app button left or right to reorder it (normal clicks still switch and minimize windows).
- Moves grouped app blocks together when taskbar button grouping is enabled.
- Smooth neighbor slide animation while preserving the parent band's Aero Glass background.
- Suppresses tooltips and thumbnail previews while dragging.
- Attaches automatically when `ExplorerEx` creates the task band on login.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <windowsx.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace {

constexpr UINT_PTR kAnimTimerId = 0x56495355;
constexpr DWORD kAnimDurationMs = 140;
constexpr wchar_t kGhostClass[] = L"ExplorerExTaskDragGhost";

struct SlideAnim {
    float startOffsetX = 0.0f;
    DWORD startTick = 0;
};

struct ButtonSpan {
    int start = 0;
    int end = 0;  // inclusive
    std::vector<int> cmdIds;
};

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t g_origCreateWindowExW = nullptr;

UINT g_detachMsg = 0;
std::atomic<HWND> g_toolbar{nullptr};
HWND g_ghost = nullptr;
HBITMAP g_ghostBmp = nullptr;
SIZE g_ghostSize = {};
bool g_ghostClassRegistered = false;

int g_pressIndex = -1;
int g_dragIndex = -1;
int g_dragCmdId = -1;
std::vector<int> g_dragBlockCmdIds;
int g_grabOffsetX = 0;
POINT g_pressPt = {};
LPARAM g_pressLParam = 0;
WPARAM g_pressWParam = 0;
bool g_dragging = false;
bool g_replaying = false;

std::unordered_map<int, SlideAnim> g_anims;

LRESULT CALLBACK ToolbarSubclassProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR
);

HMODULE GetCurrentModModule() {
    HMODULE mod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetCurrentModModule),
        &mod);
    return mod;
}

HWND FindTaskbarToolbar() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) {
        return nullptr;
    }
    HWND rebar = FindWindowExW(tray, nullptr, L"ReBarWindow32", nullptr);
    HWND taskSw = rebar
        ? FindWindowExW(rebar, nullptr, L"MSTaskSwWClass", nullptr)
        : nullptr;
    if (taskSw) {
        HWND tb = FindWindowExW(taskSw, nullptr, TOOLBARCLASSNAMEW, nullptr);
        if (tb) {
            return tb;
        }
    }
    return FindWindowExW(tray, nullptr, TOOLBARCLASSNAMEW, L"Running Applications");
}

bool GetButtonAt(HWND hwnd, int idx, TBBUTTON* out) {
    if (!out || idx < 0) {
        return false;
    }
    *out = {};
    return SendMessageW(hwnd, TB_GETBUTTON, static_cast<WPARAM>(idx),
                        reinterpret_cast<LPARAM>(out)) != 0;
}

bool IsHiddenButton(const TBBUTTON& btn) {
    return (btn.fsState & TBSTATE_HIDDEN) != 0;
}

bool IsSeparator(const TBBUTTON& btn) {
    return (btn.fsStyle & BTNS_SEP) != 0;
}

int GetButtonCmdId(HWND hwnd, int idx) {
    TBBUTTON btn = {};
    if (!GetButtonAt(hwnd, idx, &btn) || IsSeparator(btn)) {
        return -1;
    }
    return btn.idCommand;
}

int RefreshDragIndex(HWND hwnd) {
    if (g_dragCmdId < 0) {
        return -1;
    }
    int idx = static_cast<int>(
        SendMessageW(hwnd, TB_COMMANDTOINDEX, static_cast<WPARAM>(g_dragCmdId), 0));
    if (idx >= 0) {
        g_dragIndex = idx;
    }
    return idx;
}

ButtonSpan CollectDragSpan(HWND hwnd, int clickedIdx) {
    ButtonSpan span;
    int count = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
    if (clickedIdx < 0 || clickedIdx >= count) {
        return span;
    }

    int start = clickedIdx;
    int end = clickedIdx;

    int next = clickedIdx + 1;
    bool hasTrailingHidden = false;
    while (next < count) {
        TBBUTTON nextBtn = {};
        if (!GetButtonAt(hwnd, next, &nextBtn) || IsSeparator(nextBtn)) {
            break;
        }
        if (IsHiddenButton(nextBtn)) {
            hasTrailingHidden = true;
            end = next;
            ++next;
        } else {
            break;
        }
    }

    if (!hasTrailingHidden && clickedIdx > 0) {
        TBBUTTON prevBtn = {};
        if (GetButtonAt(hwnd, clickedIdx - 1, &prevBtn) &&
            !IsSeparator(prevBtn) && IsHiddenButton(prevBtn)) {
            bool siblingAfter = false;
            if (clickedIdx + 1 < count) {
                TBBUTTON afterBtn = {};
                if (GetButtonAt(hwnd, clickedIdx + 1, &afterBtn) &&
                    !IsSeparator(afterBtn) && !IsHiddenButton(afterBtn)) {
                    siblingAfter = true;
                }
            }
            if (!siblingAfter) {
                start = clickedIdx - 1;
            }
        }
    }

    span.start = start;
    span.end = end;
    for (int i = start; i <= end; ++i) {
        int cmd = GetButtonCmdId(hwnd, i);
        if (cmd >= 0) {
            span.cmdIds.push_back(cmd);
        }
    }
    return span;
}

int HitTestButton(HWND hwnd, POINT pt) {
    POINT copy = pt;
    LRESULT idx = SendMessageW(hwnd, TB_HITTEST, 0, reinterpret_cast<LPARAM>(&copy));
    if (idx < 0) {
        return -1;
    }
    TBBUTTON btn = {};
    if (!GetButtonAt(hwnd, static_cast<int>(idx), &btn)) {
        return -1;
    }
    if (IsSeparator(btn) || IsHiddenButton(btn)) {
        return -1;
    }
    return static_cast<int>(idx);
}

float GetAnimOffsetX(int cmdId, DWORD now) {
    auto it = g_anims.find(cmdId);
    if (it == g_anims.end()) {
        return 0.0f;
    }
    DWORD elapsed = now - it->second.startTick;
    if (elapsed >= kAnimDurationMs) {
        g_anims.erase(it);
        return 0.0f;
    }
    float t = static_cast<float>(elapsed) / static_cast<float>(kAnimDurationMs);
    float inv = 1.0f - t;
    float easeOut = 1.0f - (inv * inv * inv);
    return it->second.startOffsetX * (1.0f - easeOut);
}

bool IsDraggedCmdId(int cmdId) {
    if (cmdId == g_dragCmdId) {
        return true;
    }
    return std::find(g_dragBlockCmdIds.begin(), g_dragBlockCmdIds.end(), cmdId) !=
           g_dragBlockCmdIds.end();
}

LRESULT CALLBACK GhostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps = {};
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_ghostBmp) {
            HDC mem = CreateCompatibleDC(hdc);
            if (mem) {
                HGDIOBJ old = SelectObject(mem, g_ghostBmp);
                BitBlt(hdc, 0, 0, g_ghostSize.cx, g_ghostSize.cy, mem, 0, 0, SRCCOPY);
                SelectObject(mem, old);
                DeleteDC(mem);
            }
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void DestroyGhost() {
    if (g_ghost && IsWindow(g_ghost)) {
        DestroyWindow(g_ghost);
    }
    g_ghost = nullptr;
    if (g_ghostBmp) {
        DeleteObject(g_ghostBmp);
        g_ghostBmp = nullptr;
    }
    g_ghostSize = {};
}

void UnregisterGhostClass() {
    if (g_ghostClassRegistered) {
        UnregisterClassW(kGhostClass, GetCurrentModModule());
        g_ghostClassRegistered = false;
    }
}

void CreateGhost(HWND toolbar, int idx) {
    DestroyGhost();

    RECT rc = {};
    if (!SendMessageW(toolbar, TB_GETITEMRECT, static_cast<WPARAM>(idx), reinterpret_cast<LPARAM>(&rc))) {
        return;
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) {
        return;
    }

    HMODULE mod = GetCurrentModModule();
    if (!g_ghostClassRegistered) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = GhostWndProc;
        wc.hInstance = mod;
        wc.lpszClassName = kGhostClass;
        if (!RegisterClassExW(&wc)) {
            Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
            return;
        }
        g_ghostClassRegistered = true;
    }

    HDC tbDc = GetDC(toolbar);
    if (!tbDc) {
        return;
    }
    HDC mem = CreateCompatibleDC(tbDc);
    if (!mem) {
        ReleaseDC(toolbar, tbDc);
        return;
    }
    g_ghostBmp = CreateCompatibleBitmap(tbDc, w, h);
    if (!g_ghostBmp) {
        DeleteDC(mem);
        ReleaseDC(toolbar, tbDc);
        return;
    }
    HGDIOBJ old = SelectObject(mem, g_ghostBmp);
    BitBlt(mem, 0, 0, w, h, tbDc, rc.left, rc.top, SRCCOPY);
    SelectObject(mem, old);
    DeleteDC(mem);
    ReleaseDC(toolbar, tbDc);
    g_ghostSize = {w, h};

    POINT topLeft = {rc.left, rc.top};
    ClientToScreen(toolbar, &topLeft);

    g_ghost = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kGhostClass,
        L"",
        WS_POPUP,
        topLeft.x,
        topLeft.y,
        w,
        h,
        nullptr,
        nullptr,
        mod,
        nullptr);
    if (g_ghost) {
        SetLayeredWindowAttributes(g_ghost, 0, 230, LWA_ALPHA);
        ShowWindow(g_ghost, SW_SHOWNOACTIVATE);
    }
}

void FinishDrag(HWND hwnd, bool replayClick, WPARAM upWParam, LPARAM upLParam) {
    g_pressIndex = -1;
    g_dragIndex = -1;
    g_dragCmdId = -1;
    g_dragBlockCmdIds.clear();
    g_dragging = false;
    DestroyGhost();
    if (GetCapture() == hwnd) {
        ReleaseCapture();
    }
    InvalidateRect(hwnd, nullptr, FALSE);
    if (replayClick) {
        g_replaying = true;
        DefSubclassProc(hwnd, WM_LBUTTONDOWN, g_pressWParam, g_pressLParam);
        DefSubclassProc(hwnd, WM_LBUTTONUP, upWParam, upLParam);
        g_replaying = false;
    }
}

void MoveGhost(HWND toolbar, int cursorClientX) {
    if (!g_ghost || !IsWindow(g_ghost)) {
        return;
    }
    int dragIndex = RefreshDragIndex(toolbar);
    if (dragIndex < 0) {
        FinishDrag(toolbar, false, 0, 0);
        return;
    }

    RECT tbClient = {};
    GetClientRect(toolbar, &tbClient);
    int clampedX = std::clamp(
        cursorClientX - g_grabOffsetX,
        0,
        std::max(0, static_cast<int>(tbClient.right) - static_cast<int>(g_ghostSize.cx)));

    POINT pt = {clampedX, 0};
    RECT itemRc = {};
    if (SendMessageW(toolbar, TB_GETITEMRECT, static_cast<WPARAM>(dragIndex),
                     reinterpret_cast<LPARAM>(&itemRc))) {
        pt.y = itemRc.top;
    }
    ClientToScreen(toolbar, &pt);
    SetWindowPos(
        g_ghost,
        HWND_TOPMOST,
        pt.x,
        pt.y,
        0,
        0,
        SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

BOOL CALLBACK HideHoverWindowProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != static_cast<DWORD>(lParam) || !IsWindowVisible(hwnd)) {
        return TRUE;
    }
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) > 0) {
        if (lstrcmpiW(cls, L"ThumbnailClass") == 0 ||
            lstrcmpiW(cls, L"ThumbnailStackClass") == 0 ||
            lstrcmpiW(cls, L"tooltips_class32") == 0) {
            ShowWindowAsync(hwnd, SW_HIDE);
        }
    }
    return TRUE;
}

void SuppressHoverPopups(HWND hwnd) {
    SendMessageW(hwnd, TB_SETHOTITEM, static_cast<WPARAM>(-1), 0);
    HWND tt = reinterpret_cast<HWND>(SendMessageW(hwnd, TB_GETTOOLTIPS, 0, 0));
    if (tt && IsWindow(tt)) {
        SendMessageW(tt, TTM_POP, 0, 0);
        ShowWindowAsync(tt, SW_HIDE);
    }
    EnumWindows(HideHoverWindowProc, static_cast<LPARAM>(GetCurrentProcessId()));
}

HBITMAP CreateTopDownDib32(HDC refDc, int w, int h, void** outBits) {
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(refDc, &bmi, DIB_RGB_COLORS, outBits, nullptr, 0);
}

void PaintParentBackground(HWND hwnd, HDC bgDc, int cw, int ch) {
    HWND parent = GetParent(hwnd);
    if (!parent) {
        return;
    }
    RECT prc = {};
    GetClientRect(parent, &prc);
    int pw = prc.right - prc.left;
    int ph = prc.bottom - prc.top;
    if (pw <= 0 || ph <= 0) {
        return;
    }

    void* pBits = nullptr;
    HDC pDc = CreateCompatibleDC(bgDc);
    if (!pDc) {
        return;
    }
    HBITMAP pBmp = CreateTopDownDib32(bgDc, pw, ph, &pBits);
    if (!pBmp || !pBits) {
        if (pBmp) {
            DeleteObject(pBmp);
        }
        DeleteDC(pDc);
        return;
    }
    std::memset(pBits, 0, static_cast<size_t>(pw) * static_cast<size_t>(ph) * 4);
    HGDIOBJ oldP = SelectObject(pDc, pBmp);

    SendMessageW(parent, WM_ERASEBKGND, reinterpret_cast<WPARAM>(pDc), 0);
    SendMessageW(parent, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(pDc),
                 PRF_CLIENT | PRF_ERASEBKGND);

    POINT origin = {0, 0};
    MapWindowPoints(hwnd, parent, &origin, 1);
    BitBlt(bgDc, 0, 0, cw, ch, pDc, origin.x, origin.y, SRCCOPY);

    SelectObject(pDc, oldP);
    DeleteObject(pBmp);
    DeleteDC(pDc);
}

void PaintComposited(HWND hwnd) {
    PAINTSTRUCT ps = {};
    HDC hdc = BeginPaint(hwnd, &ps);

    RECT client = {};
    GetClientRect(hwnd, &client);
    int cw = client.right - client.left;
    int ch = client.bottom - client.top;
    if (cw <= 0 || ch <= 0) {
        EndPaint(hwnd, &ps);
        return;
    }

    size_t byteCount = static_cast<size_t>(cw) * static_cast<size_t>(ch) * 4;

    void* bgBits = nullptr;
    void* srcBits = nullptr;
    void* outBits = nullptr;

    HDC bgDc = CreateCompatibleDC(hdc);
    HDC srcDc = CreateCompatibleDC(hdc);
    HDC outDc = CreateCompatibleDC(hdc);
    HBITMAP bgBmp = bgDc ? CreateTopDownDib32(hdc, cw, ch, &bgBits) : nullptr;
    HBITMAP srcBmp = srcDc ? CreateTopDownDib32(hdc, cw, ch, &srcBits) : nullptr;
    HBITMAP outBmp = outDc ? CreateTopDownDib32(hdc, cw, ch, &outBits) : nullptr;

    if (!bgDc || !srcDc || !outDc || !bgBmp || !srcBmp || !outBmp ||
        !bgBits || !srcBits || !outBits) {
        if (bgBmp) DeleteObject(bgBmp);
        if (srcBmp) DeleteObject(srcBmp);
        if (outBmp) DeleteObject(outBmp);
        if (bgDc) DeleteDC(bgDc);
        if (srcDc) DeleteDC(srcDc);
        if (outDc) DeleteDC(outDc);
        DefSubclassProc(hwnd, WM_PAINT, 0, 0);
        EndPaint(hwnd, &ps);
        return;
    }

    std::memset(bgBits, 0, byteCount);
    std::memset(srcBits, 0, byteCount);

    HGDIOBJ oldBg = SelectObject(bgDc, bgBmp);
    PaintParentBackground(hwnd, bgDc, cw, ch);

    HGDIOBJ oldSrc = SelectObject(srcDc, srcBmp);
    std::memcpy(srcBits, bgBits, byteCount);
    DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(srcDc), PRF_CLIENT);

    HGDIOBJ oldOut = SelectObject(outDc, outBmp);
    std::memcpy(outBits, srcBits, byteCount);

    int count = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
    DWORD now = GetTickCount();

    for (int i = 0; i < count; ++i) {
        TBBUTTON btn = {};
        if (!GetButtonAt(hwnd, i, &btn) || IsSeparator(btn) || IsHiddenButton(btn)) {
            continue;
        }
        bool isDraggedSlot = g_dragging && IsDraggedCmdId(btn.idCommand);
        float offset = isDraggedSlot ? 0.0f : GetAnimOffsetX(btn.idCommand, now);
        if (isDraggedSlot || std::fabs(offset) > 0.25f) {
            RECT rc = {};
            if (SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&rc))) {
                BitBlt(outDc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                       bgDc, rc.left, rc.top, SRCCOPY);
            }
        }
    }

    for (int i = 0; i < count; ++i) {
        TBBUTTON btn = {};
        if (!GetButtonAt(hwnd, i, &btn) || IsSeparator(btn) || IsHiddenButton(btn)) {
            continue;
        }
        if (g_dragging && IsDraggedCmdId(btn.idCommand)) {
            continue;
        }
        auto it = g_anims.find(btn.idCommand);
        if (it == g_anims.end()) {
            continue;
        }
        float offset = GetAnimOffsetX(btn.idCommand, now);
        if (std::fabs(offset) <= 0.25f) {
            continue;
        }
        RECT rc = {};
        if (SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&rc))) {
            int destX = rc.left + static_cast<int>(std::lround(offset));
            BitBlt(outDc, destX, rc.top, rc.right - rc.left, rc.bottom - rc.top,
                   srcDc, rc.left, rc.top, SRCCOPY);
        }
    }

    BitBlt(hdc, 0, 0, cw, ch, outDc, 0, 0, SRCCOPY);

    SelectObject(outDc, oldOut);
    DeleteObject(outBmp);
    DeleteDC(outDc);
    SelectObject(srcDc, oldSrc);
    DeleteObject(srcBmp);
    DeleteDC(srcDc);
    SelectObject(bgDc, oldBg);
    DeleteObject(bgBmp);
    DeleteDC(bgDc);
    EndPaint(hwnd, &ps);
}

bool MoveBlockToTarget(HWND hwnd, int targetIdx) {
    if (g_dragBlockCmdIds.empty()) {
        return false;
    }

    std::vector<int> currentIndexes;
    currentIndexes.reserve(g_dragBlockCmdIds.size());
    for (int cmd : g_dragBlockCmdIds) {
        int idx = static_cast<int>(
            SendMessageW(hwnd, TB_COMMANDTOINDEX, static_cast<WPARAM>(cmd), 0));
        if (idx < 0) {
            return false;
        }
        currentIndexes.push_back(idx);
    }
    std::sort(currentIndexes.begin(), currentIndexes.end());

    int blockFirst = currentIndexes.front();
    int blockLast = currentIndexes.back();
    if (targetIdx >= blockFirst && targetIdx <= blockLast) {
        return false;
    }

    ButtonSpan targetSpan = CollectDragSpan(hwnd, targetIdx);
    int dest = (targetIdx < blockFirst) ? targetSpan.start : targetSpan.end;

    bool movedAny = false;
    if (dest < blockFirst) {
        int insertAt = dest;
        for (int cmd : g_dragBlockCmdIds) {
            int cur = static_cast<int>(
                SendMessageW(hwnd, TB_COMMANDTOINDEX, static_cast<WPARAM>(cmd), 0));
            if (cur >= 0 && cur != insertAt) {
                if (SendMessageW(hwnd, TB_MOVEBUTTON,
                                 static_cast<WPARAM>(cur),
                                 static_cast<LPARAM>(insertAt))) {
                    movedAny = true;
                }
            }
            ++insertAt;
        }
    } else if (dest > blockLast) {
        int insertAt = dest;
        for (auto it = g_dragBlockCmdIds.rbegin(); it != g_dragBlockCmdIds.rend(); ++it) {
            int cur = static_cast<int>(
                SendMessageW(hwnd, TB_COMMANDTOINDEX, static_cast<WPARAM>(*it), 0));
            if (cur >= 0 && cur != insertAt) {
                if (SendMessageW(hwnd, TB_MOVEBUTTON,
                                 static_cast<WPARAM>(cur),
                                 static_cast<LPARAM>(insertAt))) {
                    movedAny = true;
                }
            }
            --insertAt;
        }
    }

    return movedAny;
}

void CleanupOnUiThread(HWND hwnd) {
    KillTimer(hwnd, kAnimTimerId);
    DestroyGhost();
    UnregisterGhostClass();
    g_anims.clear();
    g_pressIndex = -1;
    g_dragIndex = -1;
    g_dragCmdId = -1;
    g_dragBlockCmdIds.clear();
    g_dragging = false;
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ToolbarSubclassProc);
}

void AttachToToolbar(HWND tb) {
    if (!tb || !IsWindow(tb)) {
        return;
    }
    HWND prev = g_toolbar.load();
    if (prev == tb) {
        return;
    }
    if (prev && IsWindow(prev)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(prev, ToolbarSubclassProc);
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(tb, ToolbarSubclassProc, 0)) {
        g_toolbar.store(tb);
    }
}

LRESULT CALLBACK ToolbarSubclassProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR
) {
    if (g_detachMsg != 0 && msg == g_detachMsg) {
        CleanupOnUiThread(hwnd);
        return 0;
    }

    if (g_replaying) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    switch (msg) {
        case WM_MOUSEHOVER: {
            if (g_pressIndex >= 0 || g_dragging) {
                return 0;
            }
            break;
        }

        case WM_NOTIFY: {
            if (g_pressIndex >= 0 || g_dragging) {
                auto* hdr = reinterpret_cast<NMHDR*>(lParam);
                if (hdr && (hdr->code == TTN_GETDISPINFO ||
                            hdr->code == TTN_SHOW ||
                            hdr->code == TBN_HOTITEMCHANGE)) {
                    return 0;
                }
            }
            break;
        }

        case WM_PAINT: {
            if (g_dragging || !g_anims.empty()) {
                PaintComposited(hwnd);
                return 0;
            }
            break;
        }

        case WM_TIMER: {
            if (wParam == kAnimTimerId) {
                DWORD now = GetTickCount();
                for (auto it = g_anims.begin(); it != g_anims.end();) {
                    if (now - it->second.startTick >= kAnimDurationMs) {
                        it = g_anims.erase(it);
                    } else {
                        ++it;
                    }
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                if (g_anims.empty()) {
                    KillTimer(hwnd, kAnimTimerId);
                }
                return 0;
            }
            break;
        }

        case WM_LBUTTONDOWN: {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int idx = HitTestButton(hwnd, pt);
            if (idx >= 0) {
                RECT rc = {};
                SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(idx), reinterpret_cast<LPARAM>(&rc));
                ButtonSpan span = CollectDragSpan(hwnd, idx);
                g_pressIndex = idx;
                g_dragIndex = idx;
                g_dragCmdId = GetButtonCmdId(hwnd, idx);
                g_dragBlockCmdIds = std::move(span.cmdIds);
                g_grabOffsetX = pt.x - rc.left;
                g_pressPt = pt;
                g_pressLParam = lParam;
                g_pressWParam = wParam;
                g_dragging = false;
                SuppressHoverPopups(hwnd);
                SetCapture(hwnd);
                return 0;
            }
            break;
        }

        case WM_MOUSEMOVE: {
            if (g_pressIndex >= 0 && (wParam & MK_LBUTTON)) {
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (!g_dragging) {
                    int dx = std::abs(pt.x - g_pressPt.x);
                    int dy = std::abs(pt.y - g_pressPt.y);
                    if (dx >= GetSystemMetrics(SM_CXDRAG) || dy >= GetSystemMetrics(SM_CYDRAG)) {
                        g_dragging = true;
                        SuppressHoverPopups(hwnd);
                        int dragIndex = RefreshDragIndex(hwnd);
                        if (dragIndex < 0) {
                            FinishDrag(hwnd, false, 0, 0);
                            return 0;
                        }
                        CreateGhost(hwnd, dragIndex);
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                if (g_dragging) {
                    SuppressHoverPopups(hwnd);
                    int dragIndex = RefreshDragIndex(hwnd);
                    if (dragIndex < 0) {
                        FinishDrag(hwnd, false, 0, 0);
                        return 0;
                    }
                    MoveGhost(hwnd, pt.x);
                    int target = HitTestButton(hwnd, pt);
                    if (target >= 0 && target != dragIndex) {
                        int count = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
                        std::unordered_map<int, int> oldLefts;
                        for (int i = 0; i < count; ++i) {
                            int cmd = GetButtonCmdId(hwnd, i);
                            RECT rc = {};
                            if (cmd >= 0 &&
                                SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i),
                                             reinterpret_cast<LPARAM>(&rc))) {
                                oldLefts[cmd] = rc.left;
                            }
                        }

                        if (MoveBlockToTarget(hwnd, target)) {
                            DWORD now = GetTickCount();
                            int newCount = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
                            for (int i = 0; i < newCount; ++i) {
                                int cmd = GetButtonCmdId(hwnd, i);
                                if (cmd < 0 || IsDraggedCmdId(cmd)) {
                                    continue;
                                }
                                auto it = oldLefts.find(cmd);
                                RECT newRc = {};
                                if (it != oldLefts.end() &&
                                    SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i),
                                                 reinterpret_cast<LPARAM>(&newRc))) {
                                    float current = GetAnimOffsetX(cmd, now);
                                    float delta = static_cast<float>(it->second - newRc.left) + current;
                                    if (std::fabs(delta) > 1.0f) {
                                        g_anims[cmd] = {delta, now};
                                    }
                                }
                            }
                            RefreshDragIndex(hwnd);
                            SetTimer(hwnd, kAnimTimerId, 16, nullptr);
                            InvalidateRect(hwnd, nullptr, FALSE);
                        }
                    }
                    return 0;
                }
            }
            break;
        }

        case WM_LBUTTONUP: {
            if (g_pressIndex >= 0) {
                FinishDrag(hwnd, !g_dragging, wParam, lParam);
                return 0;
            }
            break;
        }

        case WM_CAPTURECHANGED: {
            if (reinterpret_cast<HWND>(lParam) != hwnd && g_pressIndex >= 0) {
                FinishDrag(hwnd, false, 0, 0);
            }
            break;
        }

        case WM_NCDESTROY: {
            CleanupOnUiThread(hwnd);
            if (g_toolbar.load() == hwnd) {
                g_toolbar.store(nullptr);
            }
            break;
        }
    }

    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

HWND WINAPI HookedCreateWindowExW(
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
    LPVOID lpParam
) {
    HWND hwnd = g_origCreateWindowExW(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
    if (hwnd && hWndParent && !IS_INTRESOURCE(lpClassName) &&
        lstrcmpiW(lpClassName, TOOLBARCLASSNAMEW) == 0) {
        wchar_t parentCls[64] = {};
        if (GetClassNameW(hWndParent, parentCls, 64) > 0 &&
            lstrcmpiW(parentCls, L"MSTaskSwWClass") == 0) {
            AttachToToolbar(hwnd);
        }
    }
    return hwnd;
}

}  // namespace

BOOL Wh_ModInit() {
    g_detachMsg = RegisterWindowMessageW(L"Windhawk_Detach_" WH_MOD_ID);
    if (!g_detachMsg) {
        return FALSE;
    }

    Wh_SetFunctionHook(
        reinterpret_cast<void*>(CreateWindowExW),
        reinterpret_cast<void*>(HookedCreateWindowExW),
        reinterpret_cast<void**>(&g_origCreateWindowExW));

    HWND tb = FindTaskbarToolbar();
    if (tb) {
        AttachToToolbar(tb);
    }
    return TRUE;
}

void Wh_ModUninit() {
    HWND tb = g_toolbar.exchange(nullptr);
    if (tb && IsWindow(tb) && g_detachMsg != 0) {
        SendMessageW(tb, g_detachMsg, 0, 0);
    }
}
