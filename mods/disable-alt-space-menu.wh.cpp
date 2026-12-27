// ==WindhawkMod==
// @id              disable-alt-space-menu
// @name            Disable Alt+Space Window Menu
// @description     Blocks the Windows Alt+Space system window menu (Restore/Move/Size) without interfering with launchers like Flow Launcher
// @version         1.0.0
// @author          PanzerTankist
// @github          https://github.com/PanzerTankist
// @license         MIT
// @include         *
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
Blocks the legacy Windows Alt+Space system menu (`WM_SYSCOMMAND` + `SC_KEYMENU` + `VK_SPACE`
and direct `TrackPopupMenu` system menu triggers on Alt+Space in Electron/Chromium apps)
so launchers like Flow Launcher can use `Alt+Space` cleanly everywhere.
*/
// ==/WindhawkModReadme==

#include <windows.h>

using DefWindowProcW_t = decltype(&DefWindowProcW);
static DefWindowProcW_t DefWindowProcW_Original = nullptr;

using DefWindowProcA_t = decltype(&DefWindowProcA);
static DefWindowProcA_t DefWindowProcA_Original = nullptr;

using TrackPopupMenu_t = decltype(&TrackPopupMenu);
static TrackPopupMenu_t TrackPopupMenu_Original = nullptr;

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
static TrackPopupMenuEx_t TrackPopupMenuEx_Original = nullptr;

static bool IsAltSpaceHeld() {
    return (GetAsyncKeyState(VK_MENU) & 0x8000) && (GetAsyncKeyState(VK_SPACE) & 0x8000);
}

static LRESULT WINAPI DefWindowProcW_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (Msg == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_KEYMENU && lParam == VK_SPACE) {
        return 0;
    }
    if (Msg == WM_SYSCHAR && wParam == VK_SPACE) {
        return 0;
    }
    return DefWindowProcW_Original(hWnd, Msg, wParam, lParam);
}

static LRESULT WINAPI DefWindowProcA_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (Msg == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_KEYMENU && lParam == VK_SPACE) {
        return 0;
    }
    if (Msg == WM_SYSCHAR && wParam == VK_SPACE) {
        return 0;
    }
    return DefWindowProcA_Original(hWnd, Msg, wParam, lParam);
}

static BOOL WINAPI TrackPopupMenu_Hook(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT* prcRect) {
    if (hWnd && hMenu && hMenu == GetSystemMenu(hWnd, FALSE) && IsAltSpaceHeld()) {
        return FALSE;
    }
    return TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
}

static BOOL WINAPI TrackPopupMenuEx_Hook(HMENU hMenu, UINT uFlags, int x, int y, HWND hWnd, LPTPMPARAMS lptpm) {
    if (hWnd && hMenu && hMenu == GetSystemMenu(hWnd, FALSE) && IsAltSpaceHeld()) {
        return FALSE;
    }
    return TrackPopupMenuEx_Original(hMenu, uFlags, x, y, hWnd, lptpm);
}

BOOL Wh_ModInit() {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        return FALSE;
    }

    auto pDefW = GetProcAddress(user32, "DefWindowProcW");
    auto pDefA = GetProcAddress(user32, "DefWindowProcA");
    auto pTpm  = GetProcAddress(user32, "TrackPopupMenu");
    auto pTpmE = GetProcAddress(user32, "TrackPopupMenuEx");

    if (pDefW) Wh_SetFunctionHook((void*)pDefW, (void*)DefWindowProcW_Hook, (void**)&DefWindowProcW_Original);
    if (pDefA) Wh_SetFunctionHook((void*)pDefA, (void*)DefWindowProcA_Hook, (void**)&DefWindowProcA_Original);
    if (pTpm)  Wh_SetFunctionHook((void*)pTpm,  (void*)TrackPopupMenu_Hook, (void**)&TrackPopupMenu_Original);
    if (pTpmE) Wh_SetFunctionHook((void*)pTpmE, (void*)TrackPopupMenuEx_Hook, (void**)&TrackPopupMenuEx_Original);

    return TRUE;
}

void Wh_ModUninit() {
}
