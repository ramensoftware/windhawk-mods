// ==WindhawkMod==
// @id              explorerex-taskbar-drag
// @name            ExplorerEx Taskbar Button Drag
// @description     Enables dragging your apps on the taskbar.
// @version         1.3
// @author          14sev6
// @github          https://github.com/14sev6
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# This mod is mainly targeted for Revistalized, but may work for other exex things.

Adds the ability to drag your open apps on taskbar.

![Dragging taskbar apps](https://raw.githubusercontent.com/14sev6/windhawk-assets/c12695021029a25c465e5352997ce6fc8cfc05ae/exexgif.gif)

## Features
- Hold click on the app and then drag, the app drags and reorders.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <commctrl.h>
#include <windowsx.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

namespace {

constexpr UINT_PTR kAnimTimerId = 0x56495355;
constexpr UINT kDetachMsg = WM_APP + 0x542;
constexpr DWORD kAnimDurationMs = 140;
constexpr wchar_t kGhostClass[] = L"ExplorerExTaskDragGhost";

struct SlideAnim {
    float startOffsetX = 0.0f;
    DWORD startTick = 0;
};

HWND g_toolbar = nullptr;
bool g_subclassed = false;
HWND g_ghost = nullptr;
HBITMAP g_ghostBmp = nullptr;
SIZE g_ghostSize = {};
bool g_ghostClassRegistered = false;

int g_pressIndex = -1;
int g_dragIndex = -1;
int g_dragCmdId = -1;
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
    DWORD_PTR dwRefData
);

HMODULE GetSelfModule() {
    HMODULE mod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetSelfModule),
        &mod);
    return mod;
}

bool IsTaskBandToolbar(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    wchar_t cls[64] = {};
    if (!GetClassNameW(hwnd, cls, 64) || lstrcmpiW(cls, TOOLBARCLASSNAMEW) != 0) {
        return false;
    }
    HWND parent = GetParent(hwnd);
    if (!parent) {
        return false;
    }
    wchar_t parentCls[64] = {};
    if (!GetClassNameW(parent, parentCls, 64)) {
        return false;
    }
    return lstrcmpiW(parentCls, L"MSTaskSwWClass") == 0;
}

void TryAttachToolbar(HWND tb) {
    if (!tb || !IsWindow(tb)) {
        return;
    }
    if (g_subclassed && g_toolbar == tb && IsWindow(g_toolbar)) {
        return;
    }
    if (g_subclassed && g_toolbar && IsWindow(g_toolbar) && g_toolbar != tb) {
        SendMessageW(g_toolbar, kDetachMsg, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_toolbar, ToolbarSubclassProc);
        g_toolbar = nullptr;
        g_subclassed = false;
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(tb, ToolbarSubclassProc, 0)) {
        g_toolbar = tb;
        g_subclassed = true;
    }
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

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t g_origCreateWindowExW = nullptr;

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
        dwExStyle,
        lpClassName,
        lpWindowName,
        dwStyle,
        X,
        Y,
        nWidth,
        nHeight,
        hWndParent,
        hMenu,
        hInstance,
        lpParam);
    if (hwnd && IsTaskBandToolbar(hwnd)) {
        TryAttachToolbar(hwnd);
    }
    return hwnd;
}

int HitTestButton(HWND hwnd, POINT pt) {
    POINT copy = pt;
    LRESULT idx = SendMessageW(hwnd, TB_HITTEST, 0, reinterpret_cast<LPARAM>(&copy));
    if (idx < 0) {
        return -1;
    }
    TBBUTTON btn = {};
    if (!SendMessageW(hwnd, TB_GETBUTTON, static_cast<WPARAM>(idx), reinterpret_cast<LPARAM>(&btn))) {
        return -1;
    }
    if (btn.fsStyle & BTNS_SEP) {
        return -1;
    }
    return static_cast<int>(idx);
}

int GetButtonCmdId(HWND hwnd, int idx) {
    TBBUTTON btn = {};
    if (!SendMessageW(hwnd, TB_GETBUTTON, static_cast<WPARAM>(idx), reinterpret_cast<LPARAM>(&btn))) {
        return -1;
    }
    return btn.idCommand;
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

HBITMAP CreateTopDownDib32(HDC hdc, int w, int h, void** outBits) {
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    return CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, outBits, nullptr, 0);
}

void PaintParentBackground(HWND child, HDC targetDc) {
    HWND parent = GetParent(child);
    if (!parent) {
        return;
    }
    POINT origin = {0, 0};
    MapWindowPoints(child, parent, &origin, 1);

    POINT oldOrg = {};
    SetViewportOrgEx(targetDc, -origin.x, -origin.y, &oldOrg);
    SendMessageW(parent, WM_ERASEBKGND, reinterpret_cast<WPARAM>(targetDc), 0);
    SendMessageW(parent, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(targetDc),
                 PRF_CLIENT | PRF_ERASEBKGND);
    SetViewportOrgEx(targetDc, oldOrg.x, oldOrg.y, nullptr);
}

BOOL CALLBACK HidePreviewProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId() || !IsWindowVisible(hwnd)) {
        return TRUE;
    }
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    if (lstrcmpiW(cls, L"ThumbnailClass") == 0 ||
        lstrcmpiW(cls, L"ThumbnailStackClass") == 0 ||
        lstrcmpiW(cls, L"tooltips_class32") == 0) {
        ShowWindowAsync(hwnd, SW_HIDE);
    }
    return TRUE;
}

void SuppressHoverPopups(HWND toolbar) {
    HWND tooltips = reinterpret_cast<HWND>(SendMessageW(toolbar, TB_GETTOOLTIPS, 0, 0));
    if (tooltips && IsWindow(tooltips)) {
        SendMessageW(tooltips, TTM_POP, 0, 0);
        ShowWindowAsync(tooltips, SW_HIDE);
    }
    SendMessageW(toolbar, TB_SETHOTITEM, static_cast<WPARAM>(-1), 0);
    EnumWindows(HidePreviewProc, 0);
}

LRESULT CALLBACK GhostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps = {};
        HDC hdc = BeginPaint(hwnd, &ps);
        if (g_ghostBmp) {
            HDC mem = CreateCompatibleDC(hdc);
            HGDIOBJ old = SelectObject(mem, g_ghostBmp);
            BitBlt(hdc, 0, 0, g_ghostSize.cx, g_ghostSize.cy, mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteDC(mem);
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

    HINSTANCE selfInst = GetSelfModule();
    if (!g_ghostClassRegistered) {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = GhostWndProc;
        wc.hInstance = selfInst;
        wc.lpszClassName = kGhostClass;
        g_ghostClassRegistered = (RegisterClassExW(&wc) != 0) ||
                                 (GetLastError() == ERROR_CLASS_ALREADY_EXISTS);
    }

    HDC tbDc = GetDC(toolbar);
    if (!tbDc) {
        return;
    }
    HDC mem = CreateCompatibleDC(tbDc);
    g_ghostBmp = CreateCompatibleBitmap(tbDc, w, h);
    if (mem && g_ghostBmp) {
        HGDIOBJ old = SelectObject(mem, g_ghostBmp);
        BitBlt(mem, 0, 0, w, h, tbDc, rc.left, rc.top, SRCCOPY);
        SelectObject(mem, old);
    }
    if (mem) {
        DeleteDC(mem);
    }
    ReleaseDC(toolbar, tbDc);
    if (!g_ghostBmp) {
        return;
    }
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
        selfInst,
        nullptr);
    if (g_ghost) {
        SetLayeredWindowAttributes(g_ghost, 0, 230, LWA_ALPHA);
        ShowWindow(g_ghost, SW_SHOWNOACTIVATE);
    }
}

void MoveGhost(HWND toolbar, int cursorClientX) {
    if (!g_ghost || !IsWindow(g_ghost)) {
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
    if (g_dragIndex >= 0 &&
        SendMessageW(toolbar, TB_GETITEMRECT, static_cast<WPARAM>(g_dragIndex), reinterpret_cast<LPARAM>(&itemRc))) {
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
    HDC bgDc = CreateCompatibleDC(hdc);
    HBITMAP bgBmp = CreateTopDownDib32(hdc, cw, ch, &bgBits);

    void* srcBits = nullptr;
    HDC srcDc = CreateCompatibleDC(hdc);
    HBITMAP srcBmp = CreateTopDownDib32(hdc, cw, ch, &srcBits);

    void* outBits = nullptr;
    HDC outDc = CreateCompatibleDC(hdc);
    HBITMAP outBmp = CreateTopDownDib32(hdc, cw, ch, &outBits);

    if (!bgDc || !bgBmp || !bgBits || !srcDc || !srcBmp || !srcBits ||
        !outDc || !outBmp || !outBits) {
        if (outBmp) DeleteObject(outBmp);
        if (outDc) DeleteDC(outDc);
        if (srcBmp) DeleteObject(srcBmp);
        if (srcDc) DeleteDC(srcDc);
        if (bgBmp) DeleteObject(bgBmp);
        if (bgDc) DeleteDC(bgDc);
        EndPaint(hwnd, &ps);
        return;
    }

    HGDIOBJ oldBg = SelectObject(bgDc, bgBmp);
    std::memset(bgBits, 0, byteCount);
    PaintParentBackground(hwnd, bgDc);

    HGDIOBJ oldSrc = SelectObject(srcDc, srcBmp);
    std::memcpy(srcBits, bgBits, byteCount);
    DefSubclassProc(hwnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(srcDc),
                    PRF_CLIENT | PRF_ERASEBKGND);

    HGDIOBJ oldOut = SelectObject(outDc, outBmp);
    std::memcpy(outBits, srcBits, byteCount);

    int count = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
    DWORD now = GetTickCount();

    for (int i = 0; i < count; ++i) {
        TBBUTTON btn = {};
        if (!SendMessageW(hwnd, TB_GETBUTTON, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&btn))) {
            continue;
        }
        if (btn.fsStyle & BTNS_SEP) {
            continue;
        }
        bool isDraggedSlot = g_dragging && (btn.idCommand == g_dragCmdId);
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
        if (!SendMessageW(hwnd, TB_GETBUTTON, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&btn))) {
            continue;
        }
        if (btn.fsStyle & BTNS_SEP) {
            continue;
        }
        if (g_dragging && btn.idCommand == g_dragCmdId) {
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

void FinishDrag(HWND hwnd, bool replayClick, WPARAM upWParam, LPARAM upLParam) {
    g_pressIndex = -1;
    g_dragIndex = -1;
    g_dragCmdId = -1;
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

void CleanupOnUiThread(HWND hwnd) {
    KillTimer(hwnd, kAnimTimerId);
    g_pressIndex = -1;
    g_dragIndex = -1;
    g_dragCmdId = -1;
    g_dragging = false;
    DestroyGhost();
    if (GetCapture() == hwnd) {
        ReleaseCapture();
    }
    g_anims.clear();
    if (g_ghostClassRegistered) {
        UnregisterClassW(kGhostClass, GetSelfModule());
        g_ghostClassRegistered = false;
    }
}

LRESULT CALLBACK ToolbarSubclassProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR
) {
    if (g_replaying) {
        return DefSubclassProc(hwnd, msg, wParam, lParam);
    }

    if (msg == kDetachMsg) {
        CleanupOnUiThread(hwnd);
        return 0;
    }

    switch (msg) {
        case WM_PAINT: {
            if (g_dragging || !g_anims.empty()) {
                PaintComposited(hwnd);
                return 0;
            }
            break;
        }

        case WM_NOTIFY: {
            auto* hdr = reinterpret_cast<NMHDR*>(lParam);
            if ((g_pressIndex >= 0 || g_dragging) && hdr &&
                (hdr->code == TTN_GETDISPINFOW || hdr->code == TTN_GETDISPINFOA ||
                 hdr->code == TTN_SHOW || hdr->code == TBN_HOTITEMCHANGE)) {
                return 0;
            }
            break;
        }

        case WM_MOUSEHOVER: {
            if (g_pressIndex >= 0 || g_dragging) {
                return 0;
            }
            break;
        }

        case WM_TIMER: {
            if (g_dragging) {
                SuppressHoverPopups(hwnd);
            }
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
                if (g_anims.empty() && !g_dragging) {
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
                g_pressIndex = idx;
                g_dragIndex = idx;
                g_dragCmdId = GetButtonCmdId(hwnd, idx);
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
                        CreateGhost(hwnd, g_dragIndex);
                        SetTimer(hwnd, kAnimTimerId, 16, nullptr);
                        InvalidateRect(hwnd, nullptr, FALSE);
                    }
                }
                if (g_dragging) {
                    SuppressHoverPopups(hwnd);
                    MoveGhost(hwnd, pt.x);
                    int target = HitTestButton(hwnd, pt);
                    if (target >= 0 && target != g_dragIndex) {
                        int count = static_cast<int>(SendMessageW(hwnd, TB_BUTTONCOUNT, 0, 0));
                        std::unordered_map<int, int> oldLefts;
                        for (int i = 0; i < count; ++i) {
                            int cmd = GetButtonCmdId(hwnd, i);
                            RECT rc = {};
                            if (cmd >= 0 &&
                                SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&rc))) {
                                oldLefts[cmd] = rc.left;
                            }
                        }

                        if (SendMessageW(hwnd, TB_MOVEBUTTON,
                                         static_cast<WPARAM>(g_dragIndex),
                                         static_cast<LPARAM>(target))) {
                            DWORD now = GetTickCount();
                            for (int i = 0; i < count; ++i) {
                                int cmd = GetButtonCmdId(hwnd, i);
                                if (cmd < 0 || cmd == g_dragCmdId) {
                                    continue;
                                }
                                auto it = oldLefts.find(cmd);
                                RECT newRc = {};
                                if (it != oldLefts.end() &&
                                    SendMessageW(hwnd, TB_GETITEMRECT, static_cast<WPARAM>(i), reinterpret_cast<LPARAM>(&newRc))) {
                                    float current = GetAnimOffsetX(cmd, now);
                                    float delta = static_cast<float>(it->second - newRc.left) + current;
                                    if (std::fabs(delta) > 1.0f) {
                                        g_anims[cmd] = {delta, now};
                                    }
                                }
                            }
                            g_dragIndex = target;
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
            g_toolbar = nullptr;
            g_subclassed = false;
            break;
        }
    }

    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_SetFunctionHook(
        reinterpret_cast<void*>(CreateWindowExW),
        reinterpret_cast<void*>(HookedCreateWindowExW),
        reinterpret_cast<void**>(&g_origCreateWindowExW));

    HWND tb = FindTaskbarToolbar();
    if (tb) {
        TryAttachToolbar(tb);
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (g_subclassed && g_toolbar && IsWindow(g_toolbar)) {
        SendMessageW(g_toolbar, kDetachMsg, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_toolbar, ToolbarSubclassProc);
    }
    g_toolbar = nullptr;
    g_subclassed = false;
}
