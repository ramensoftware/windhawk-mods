// ==WindhawkMod==
// @id              disable-alt-space-menu
// @name            Disable Alt+Space Window Menu
// @description     Blocks the Windows Alt+Space system window menu (Restore/Move/Size) without interfering with launchers like Flow Launcher
// @version         1.0.0
// @author          PanzerTankist
// @github          https://github.com/PanzerTankist
// @license         MIT
// @include         *
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Blocks the legacy Windows `Alt+Space` system window menu (Restore / Move / Size / Minimize / Maximize / Close)
so launchers like Flow Launcher, PowerToys Run, Raycast, or Everything can use `Alt+Space` cleanly everywhere —
including standard Win32 windows, dialog boxes (like `Win+R`), and Electron/Chromium apps.

## Notes
- This mod loads into every process (`@include *`) so it can suppress the window menu in all apps.
- The system window menu remains accessible by right-clicking a window's title bar or programmatically.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

using DefWindowProcW_t = decltype(&DefWindowProcW);
static DefWindowProcW_t DefWindowProcW_Original = nullptr;

using DefWindowProcA_t = decltype(&DefWindowProcA);
static DefWindowProcA_t DefWindowProcA_Original = nullptr;

using DefDlgProcW_t = decltype(&DefDlgProcW);
static DefDlgProcW_t DefDlgProcW_Original = nullptr;

using DefDlgProcA_t = decltype(&DefDlgProcA);
static DefDlgProcA_t DefDlgProcA_Original = nullptr;

using DefFrameProcW_t = decltype(&DefFrameProcW);
static DefFrameProcW_t DefFrameProcW_Original = nullptr;

using DefFrameProcA_t = decltype(&DefFrameProcA);
static DefFrameProcA_t DefFrameProcA_Original = nullptr;

using TrackPopupMenu_t = decltype(&TrackPopupMenu);
static TrackPopupMenu_t TrackPopupMenu_Original = nullptr;

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
static TrackPopupMenuEx_t TrackPopupMenuEx_Original = nullptr;

static bool IsAltSpaceHeld() {
    return GetKeyState(VK_MENU) < 0 && GetKeyState(VK_SPACE) < 0;
}

static bool ShouldBlock(UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (Msg == WM_SYSCHAR && wParam == L' ') {
        return true;
    }
    return Msg == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_KEYMENU &&
           lParam == L' ' && IsAltSpaceHeld();
}

static LRESULT WINAPI DefWindowProcW_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefWindowProcW_Original(hWnd, Msg, wParam, lParam);
}

static LRESULT WINAPI DefWindowProcA_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefWindowProcA_Original(hWnd, Msg, wParam, lParam);
}

static LRESULT WINAPI DefDlgProcW_Hook(HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefDlgProcW_Original(hDlg, Msg, wParam, lParam);
}

static LRESULT WINAPI DefDlgProcA_Hook(HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefDlgProcA_Original(hDlg, Msg, wParam, lParam);
}

static LRESULT WINAPI DefFrameProcW_Hook(HWND hWnd, HWND hWndMDIClient, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefFrameProcW_Original(hWnd, hWndMDIClient, Msg, wParam, lParam);
}

static LRESULT WINAPI DefFrameProcA_Hook(HWND hWnd, HWND hWndMDIClient, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (ShouldBlock(Msg, wParam, lParam)) {
        return 0;
    }
    return DefFrameProcA_Original(hWnd, hWndMDIClient, Msg, wParam, lParam);
}

static BOOL WINAPI TrackPopupMenu_Hook(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT* prcRect) {
    if (hWnd && hMenu && IsAltSpaceHeld() && hMenu == GetSystemMenu(hWnd, FALSE)) {
        return FALSE;
    }
    return TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
}

static BOOL WINAPI TrackPopupMenuEx_Hook(HMENU hMenu, UINT uFlags, int x, int y, HWND hWnd, LPTPMPARAMS lptpm) {
    if (hWnd && hMenu && IsAltSpaceHeld() && hMenu == GetSystemMenu(hWnd, FALSE)) {
        return FALSE;
    }
    return TrackPopupMenuEx_Original(hMenu, uFlags, x, y, hWnd, lptpm);
}

BOOL Wh_ModInit() {
    WindhawkUtils::SetFunctionHook(DefWindowProcW, DefWindowProcW_Hook, &DefWindowProcW_Original);
    WindhawkUtils::SetFunctionHook(DefWindowProcA, DefWindowProcA_Hook, &DefWindowProcA_Original);
    WindhawkUtils::SetFunctionHook(DefDlgProcW, DefDlgProcW_Hook, &DefDlgProcW_Original);
    WindhawkUtils::SetFunctionHook(DefDlgProcA, DefDlgProcA_Hook, &DefDlgProcA_Original);
    WindhawkUtils::SetFunctionHook(DefFrameProcW, DefFrameProcW_Hook, &DefFrameProcW_Original);
    WindhawkUtils::SetFunctionHook(DefFrameProcA, DefFrameProcA_Hook, &DefFrameProcA_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook, &TrackPopupMenu_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook, &TrackPopupMenuEx_Original);
    return TRUE;
}
