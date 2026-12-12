// ==WindhawkMod==
// @id              hide-zoom-annotate-button
// @name            Hide Zoom Corner Annotate Button
// @description     Hides the extremely annoying Zoom annotate icon when you are screensharing
// @version         1.0.0
// @author          FearedFusionX
// @github          https://github.com/FearedFusionX
// @include         Zoom.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Zoom Corner Annotate Button
Hides the extremely annoying Zoom annotate icon (`ZPAnnotateEntryPointClass`) that appears in the corner of your screen when you are screensharing.

![Zoom corner annotate button](https://i.imgur.com/2CLZXoy.png)

You can always get the panel by just clicking on the toolbar icon if needed.

*Disclaimer: AI was used*
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <windows.h>
#include <cwchar>
#include <mutex>
#include <unordered_set>
#include <vector>

namespace {

constexpr wchar_t kAnnotateBtnClass[] = L"ZPAnnotateEntryPointClass";

std::mutex g_hiddenMutex;
std::unordered_set<HWND> g_hiddenWindows;

bool MatchesTargetClass(HWND hwnd) {
    if (!hwnd) {
        return false;
    }

    WCHAR classBuf[256] = {};
    if (GetClassNameW(hwnd, classBuf, ARRAYSIZE(classBuf)) == 0) {
        return false;
    }

    return wcscmp(classBuf, kAnnotateBtnClass) == 0;
}

void RecordHidden(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_hiddenMutex);
    g_hiddenWindows.insert(hwnd);
}

void ForgetHidden(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_hiddenMutex);
    g_hiddenWindows.erase(hwnd);
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t pOriginalShowWindow;

BOOL WINAPI DetourShowWindow(HWND hwnd, int cmdShow) {
    if (MatchesTargetClass(hwnd)) {
        if (cmdShow == SW_HIDE) {
            ForgetHidden(hwnd);
        } else {
            RecordHidden(hwnd);
            Wh_Log(L"Suppressed ShowWindow for annotate button (%p)", hwnd);
            return pOriginalShowWindow(hwnd, SW_HIDE);
        }
    }
    return pOriginalShowWindow(hwnd, cmdShow);
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t pOriginalSetWindowPos;

BOOL WINAPI DetourSetWindowPos(HWND hwnd, HWND insertAfter, int x, int y, int cx, int cy, UINT flags) {
    if (MatchesTargetClass(hwnd)) {
        if (flags & SWP_HIDEWINDOW) {
            ForgetHidden(hwnd);
        } else if (flags & SWP_SHOWWINDOW) {
            RecordHidden(hwnd);
            flags = (flags & ~SWP_SHOWWINDOW) | SWP_HIDEWINDOW;
            Wh_Log(L"Suppressed SetWindowPos for annotate button (%p)", hwnd);
        }
    }
    return pOriginalSetWindowPos(hwnd, insertAfter, x, y, cx, cy, flags);
}

BOOL CALLBACK SweepExistingProc(HWND hwnd, LPARAM) {
    DWORD procId = 0;
    GetWindowThreadProcessId(hwnd, &procId);
    if (procId == GetCurrentProcessId() && MatchesTargetClass(hwnd) && IsWindowVisible(hwnd)) {
        RecordHidden(hwnd);
        ShowWindowAsync(hwnd, SW_HIDE);
        Wh_Log(L"Hid pre-existing annotate button (%p)", hwnd);
    }
    return TRUE;
}


}  // namespace

BOOL Wh_ModInit() {
    if (!WindhawkUtils::SetFunctionHook(ShowWindow, DetourShowWindow, &pOriginalShowWindow) ||
        !WindhawkUtils::SetFunctionHook(SetWindowPos, DetourSetWindowPos, &pOriginalSetWindowPos)) {
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(SweepExistingProc, 0);
}

void Wh_ModUninit() {
    std::vector<HWND> toRestore;
    {
        std::lock_guard<std::mutex> lock(g_hiddenMutex);
        toRestore.assign(g_hiddenWindows.begin(), g_hiddenWindows.end());
        g_hiddenWindows.clear();
    }

    for (HWND hwnd : toRestore) {
        if (MatchesTargetClass(hwnd)) {
            ShowWindowAsync(hwnd, SW_SHOWNA);
        }
    }
}
