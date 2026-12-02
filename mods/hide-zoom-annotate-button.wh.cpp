// ==WindhawkMod==
// @id              hide-zoom-annotate-button
// @name            Hide Zoom Corner Annotate Button
// @description     Hides the extremely annoying zoom annotate icon when you are screensharing
// @version         1.0.0
// @author          FearedFusionX
// @github          https://github.com/FearedFusionX
// @include         Zoom.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Zoom Corner Annotate Button
Hides the extremely annoying zoom annotate icon (`ZPAnnotateEntryPointClass`) that appears in the corner of your screen when you are screensharing.

You can always get the panel by just clicking on the toolbar icon if needed.

*Disclaimer: AI was used*
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <cwchar>

const wchar_t* kTargetClass = L"ZPAnnotateEntryPointClass";

bool IsAnnotateEntryPoint(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }

    WCHAR className[256] = {0};
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) == 0) {
        return false;
    }

    return wcscmp(className, kTargetClass) == 0;
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Orig;

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (nCmdShow != SW_HIDE && IsAnnotateEntryPoint(hWnd)) {
        Wh_Log(L"Blocked ZPAnnotateEntryPointClass via ShowWindow (HWND: %p)", hWnd);
        return ShowWindow_Orig(hWnd, SW_HIDE);
    }
    return ShowWindow_Orig(hWnd, nCmdShow);
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Orig;

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if ((uFlags & SWP_SHOWWINDOW) && IsAnnotateEntryPoint(hWnd)) {
        uFlags &= ~SWP_SHOWWINDOW;
        uFlags |= SWP_HIDEWINDOW;
        Wh_Log(L"Hid ZPAnnotateEntryPointClass via SetWindowPos (HWND: %p)", hWnd);
    }
    return SetWindowPos_Orig(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

BOOL CALLBACK HideExistingWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsAnnotateEntryPoint(hWnd)) {
        ShowWindow_Orig(hWnd, SW_HIDE);
        Wh_Log(L"Hid existing ZPAnnotateEntryPointClass window (HWND: %p)", hWnd);
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    if (!Wh_SetFunctionHook((void*)ShowWindow, (void*)ShowWindow_Hook, (void**)&ShowWindow_Orig)) {
        return FALSE;
    }

    if (!Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook, (void**)&SetWindowPos_Orig)) {
        return FALSE;
    }

    // Also hide the button immediately if you're already mid-screenshare when enabling the mod
    EnumWindows(HideExistingWindowsProc, 0);

    return TRUE;
}
