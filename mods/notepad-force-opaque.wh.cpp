// ==WindhawkMod==
// @id              notepad-force-opaque
// @name            Notepad Force Solid Mode
// @description     Forces notepad.exe windows from translucent/transparent into solid opaque mode
// @version         1.0.0
// @author          YourName
// @github          https://github.com/YourGitHubUsername
// @include         notepad.exe
// @compilerOptions -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Force Solid Mode

Forces `notepad.exe` windows to remain completely solid (opaque), preventing translucent or transparent effects caused by Windows 11 Mica/Acrylic backdrops or third-party transparency utilities.

## How It Works
* Strips the `WS_EX_LAYERED` extended window style and forces alpha values to `255` via `SetLayeredWindowAttributes`.
* Overrides `DwmSetWindowAttribute` (`DWMWA_SYSTEMBACKDROP_TYPE`) to `DWMSBT_NONE` so Windows 11 Notepad uses a solid background instead of Mica.
* Restores existing open Notepad windows immediately when the mod is loaded or enabled.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ForceSolid: true
  $name: Force Solid Opaque Window
  $description: Prevents Notepad from becoming translucent or transparent.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <windhawk_utils.h>

#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif

#ifndef DWMSBT_NONE
#define DWMSBT_NONE 1
#endif

bool g_forceSolid = true;

void MakeWindowSolid(HWND hWnd) {
    if (!IsWindow(hWnd)) {
        return;
    }

    // 1. Remove WS_EX_LAYERED extended style (classic transparency)
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_LAYERED) {
        SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle & ~WS_EX_LAYERED);
        RedrawWindow(hWnd, nullptr, nullptr, RDW_ERASE | RDW_INVALIDATE | RDW_FRAME | RDW_ALLCHILDREN);
    }

    // 2. Disable Windows 11 Mica/Acrylic system backdrop
    DWORD backdrop = DWMSBT_NONE;
    DwmSetWindowAttribute(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
}

BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    if (processId == GetCurrentProcessId()) {
        MakeWindowSolid(hWnd);
    }
    return TRUE;
}

using SetLayeredWindowAttributes_t = decltype(&SetLayeredWindowAttributes);
SetLayeredWindowAttributes_t pOriginalSetLayeredWindowAttributes;

BOOL WINAPI SetLayeredWindowAttributes_Hook(HWND hwnd, COLORREF crKey, BYTE bAlpha, DWORD dwFlags) {
    if (g_forceSolid && (dwFlags & LWA_ALPHA)) {
        bAlpha = 255;
    }
    return pOriginalSetLayeredWindowAttributes(hwnd, crKey, bAlpha, dwFlags);
}

using SetWindowLongPtrW_t = decltype(&SetWindowLongPtrW);
SetWindowLongPtrW_t pOriginalSetWindowLongPtrW;

LONG_PTR WINAPI SetWindowLongPtrW_Hook(HWND hWnd, int nIndex, LONG_PTR dwNewLong) {
    if (g_forceSolid && nIndex == GWL_EXSTYLE) {
        dwNewLong &= ~WS_EX_LAYERED;
    }
    return pOriginalSetWindowLongPtrW(hWnd, nIndex, dwNewLong);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t pOriginalDwmSetWindowAttribute;

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute) {
    DWORD solidBackdrop = DWMSBT_NONE;
    if (g_forceSolid && dwAttribute == DWMWA_SYSTEMBACKDROP_TYPE && pvAttribute != nullptr) {
        pvAttribute = &solidBackdrop;
        cbAttribute = sizeof(solidBackdrop);
    }
    return pOriginalDwmSetWindowAttribute(hwnd, dwAttribute, pvAttribute, cbAttribute);
}

void LoadSettings() {
    g_forceSolid = Wh_GetIntSetting(L"ForceSolid") != 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Notepad Force Solid Mode");
    LoadSettings();

    Wh_SetFunctionHook((void*)SetLayeredWindowAttributes, (void*)SetLayeredWindowAttributes_Hook, (void**)&pOriginalSetLayeredWindowAttributes);
    Wh_SetFunctionHook((void*)SetWindowLongPtrW, (void*)SetWindowLongPtrW_Hook, (void**)&pOriginalSetWindowLongPtrW);
    Wh_SetFunctionHook((void*)DwmSetWindowAttribute, (void*)DwmSetWindowAttribute_Hook, (void**)&pOriginalDwmSetWindowAttribute);

    if (g_forceSolid) {
        EnumWindows(EnumWindowsProc, 0);
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Notepad Force Solid Mode");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_forceSolid) {
        EnumWindows(EnumWindowsProc, 0);
    }
}
