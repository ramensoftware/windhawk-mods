// ==WindhawkMod==
// @id              exclude-from-capture
// @name            Exclude from Capture
// @description     Exclude select windows from screen recordings and screenshots
// @version         1.0
// @author          darkthemer
// @github          https://github.com/darkthemer
// @compilerOptions -ldwmapi -lole32 -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Exclude from Capture

This mod allows users to exclude select windows from screen capture (e.g. Discord, OBS, ShareX, Zoom).
Optionally, it can also hide the taskbar icons of and force normal cursors on capture-excluded windows.

## How to exclude windows

1. Go to this mod's `Advanced` tab
2. Under `Custom process inclusion list`, input the process name/s
    - (e.g. firefox.exe)
3. Click the `Save` button

## Notes
- `WDA_EXCLUDEFROMCAPTURE` requires Windows 10 version 2004 or later.
- Adding `explorer.exe` to the inclusion list affects **all** top-level windows owned by the Windows Explorer process, 
including the taskbar, desktop icons, Start menu, system tray, and context menus.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideTaskbarIcon: false
  $name: Hide Taskbar Icon
  $description: Hide taskbar icon of capture-excluded windows
- forceNormalCursor: false
  $name: Force Normal Cursor
  $description: Force normal cursor on capture-excluded windows
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <mutex>
#include <shobjidl.h>
#include <unordered_map>
#include <vector>
#include <windhawk_utils.h>

struct ExcludedWindow
{
    DWORD originalAffinity = WDA_NONE;
    bool taskbarIconHidden = false;
};

std::unordered_map<HWND, ExcludedWindow> g_excludedWindows;
std::mutex g_windowsMutex;

struct
{
    bool hideTaskbarIcon;
    bool forceNormalCursor;
} g_settings;

using SetWindowDisplayAffinity_t = decltype(&SetWindowDisplayAffinity);
SetWindowDisplayAffinity_t SetWindowDisplayAffinity_orig = nullptr;

// -----------------------------------------------------------------------------
// Taskbar & Subclass Helpers
// -----------------------------------------------------------------------------

void SetTaskbarIconVisible(HWND hWnd, bool visible)
{
    HRESULT hrCoInit = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);

    ITaskbarList *pTaskbarList = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_TaskbarList, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pTaskbarList));

    if (SUCCEEDED(hr) && pTaskbarList)
    {
        if (SUCCEEDED(pTaskbarList->HrInit()))
        {
            if (visible)
            {
                pTaskbarList->AddTab(hWnd);
            }
            else
            {
                pTaskbarList->DeleteTab(hWnd);
            }
        }
        pTaskbarList->Release();
    }

    if (SUCCEEDED(hrCoInit))
    {
        CoUninitialize();
    }
}

bool ShouldHideTaskbarIcon(HWND hWnd)
{
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    LONG_PTR styleEx = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);

    if (styleEx & WS_EX_TOOLWINDOW)
        return false;

    if ((styleEx & WS_EX_NOACTIVATE) && !(styleEx & WS_EX_APPWINDOW))
        return false;

    HWND hOwner = GetWindow(hWnd, GW_OWNER);
    if (hOwner && !(styleEx & WS_EX_APPWINDOW))
        return false;

    // Explorer does not create taskbar buttons for captionless WS_POPUP windows
    // unless WS_EX_APPWINDOW is explicitly set (catches Qt/Chromium helper windows)
    if ((style & WS_POPUP) && !(style & WS_CAPTION) && !(styleEx & WS_EX_APPWINDOW))
        return false;

    // Ignore 0x0 or completely offscreen helper windows
    RECT rc{};
    if (GetWindowRect(hWnd, &rc))
    {
        if (rc.right - rc.left <= 0 || rc.bottom - rc.top <= 0)
            return false;

        RECT rcVirtual = {
            GetSystemMetrics(SM_XVIRTUALSCREEN),
            GetSystemMetrics(SM_YVIRTUALSCREEN),
            GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN),
            GetSystemMetrics(SM_YVIRTUALSCREEN) + GetSystemMetrics(SM_CYVIRTUALSCREEN)
        };
        RECT rcIntersect{};
        if (!IntersectRect(&rcIntersect, &rc, &rcVirtual))
            return false;
    }

    // Ignore DWM-cloaked windows
    BOOL isCloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &isCloaked, sizeof(isCloaked))) && isCloaked)
        return false;

    return true;
}

void UpdateTaskbarIconIfNeeded(HWND hWnd)
{
    if (!g_settings.hideTaskbarIcon || !IsWindowVisible(hWnd) || !ShouldHideTaskbarIcon(hWnd))
        return;

    bool shouldHide = false;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        auto it = g_excludedWindows.find(hWnd);
        if (it != g_excludedWindows.end() && !it->second.taskbarIconHidden)
        {
            it->second.taskbarIconHidden = true;
            shouldHide = true;
        }
    }

    if (shouldHide)
    {
        SetTaskbarIconVisible(hWnd, false);
    }
}

LRESULT CALLBACK ExcludedWindowSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR dwRefData)
{
    // force normal cursor through window message
    if (uMsg == WM_SETCURSOR && g_settings.forceNormalCursor)
    {
        static HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);
        SetCursor(hArrow);
        return TRUE;
    }

    // rehide taskbar icon whenever the window is shown
    if ((uMsg == WM_SHOWWINDOW && wParam == TRUE) ||
        (uMsg == WM_WINDOWPOSCHANGED && (((WINDOWPOS *)lParam)->flags & SWP_SHOWWINDOW)))
    {
        UpdateTaskbarIconIfNeeded(hWnd);
    }

    // clean up tracking if the window closes normally
    if (uMsg == WM_NCDESTROY)
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_excludedWindows.erase(hWnd);
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// -----------------------------------------------------------------------------
// Mod functionality
// -----------------------------------------------------------------------------

VOID ExcludeFromCapture(HWND hWnd, bool aboutToShow = false)
{
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hWnd, &pid) || pid != GetCurrentProcessId())
        return;

    if (!IsWindow(hWnd) || GetAncestor(hWnd, GA_ROOT) != hWnd)
        return;

    if (!aboutToShow && !IsWindowVisible(hWnd))
        return;

    DWORD originalAffinity = WDA_NONE;
    GetWindowDisplayAffinity(hWnd, &originalAffinity);

    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);

        if (!g_excludedWindows.insert({hWnd, {originalAffinity, false}}).second)
            return;
    }

    Wh_Log(L"Hidden: %p", hWnd);

    SetWindowDisplayAffinity_orig(hWnd, WDA_EXCLUDEFROMCAPTURE);

    UpdateTaskbarIconIfNeeded(hWnd);

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, ExcludedWindowSubclassProc, 0))
    {
        Wh_Log(L"Failed to subclass: %p", hWnd);

        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            g_excludedWindows.erase(hWnd);
        }

        SetWindowDisplayAffinity_orig(hWnd, originalAffinity);
        return;
    }

}

// -----------------------------------------------------------------------------
// Window Enumeration
// -----------------------------------------------------------------------------

BOOL CALLBACK ApplyEnumWindowsProc(HWND hWnd, LPARAM)
{
    ExcludeFromCapture(hWnd);

    return TRUE;
}

// -----------------------------------------------------------------------------
// Hooks
// -----------------------------------------------------------------------------

using CreateWindowExA_t = decltype(&CreateWindowExA);
CreateWindowExA_t CreateWindowExA_orig = nullptr;

HWND WINAPI CreateWindowExA_hook(
    DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam)
{
    HWND hWnd = CreateWindowExA_orig(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);

    if (hWnd && (dwStyle & WS_VISIBLE))
    {
        ExcludeFromCapture(hWnd, true);
    }

    return hWnd;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_orig = nullptr;

HWND WINAPI CreateWindowExW_hook(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam)
{
    HWND hWnd = CreateWindowExW_orig(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);

    if (hWnd && (dwStyle & WS_VISIBLE))
    {
        ExcludeFromCapture(hWnd, true);
    }

    return hWnd;
}

bool IsShowCommand(int nCmdShow)
{
    switch (nCmdShow)
    {
    case SW_SHOWNORMAL:
    case SW_SHOWMAXIMIZED:
    case SW_SHOWNOACTIVATE:
    case SW_SHOW:
    case SW_RESTORE:
    case SW_SHOWDEFAULT:
        return true;
    default:
        return false;
    }
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_orig = nullptr;

BOOL WINAPI ShowWindow_hook(HWND hWnd, int nCmdShow)
{
    if (IsShowCommand(nCmdShow))
        ExcludeFromCapture(hWnd, true);

    return ShowWindow_orig(hWnd, nCmdShow);
}

using ShowWindowAsync_t = decltype(&ShowWindowAsync);
ShowWindowAsync_t ShowWindowAsync_orig = nullptr;

BOOL WINAPI ShowWindowAsync_hook(HWND hWnd, int nCmdShow)
{
    if (IsShowCommand(nCmdShow))
        ExcludeFromCapture(hWnd, true);

    return ShowWindowAsync_orig(hWnd, nCmdShow);
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_orig = nullptr;

BOOL WINAPI SetWindowPos_hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags)
{
    if (uFlags & SWP_SHOWWINDOW)
        ExcludeFromCapture(hWnd, true);

    return SetWindowPos_orig(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

using SetCursor_t = decltype(&SetCursor);
SetCursor_t SetCursor_orig = nullptr;

HCURSOR WINAPI SetCursor_hook(HCURSOR hCursor)
{
    static HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);

    if (hCursor != hArrow && g_settings.forceNormalCursor)
    {
        POINT pt;
        if (GetCursorPos(&pt))
        {
            HWND hWndUnderMouse = WindowFromPoint(pt);
            if (hWndUnderMouse)
            {
                HWND hRoot = GetAncestor(hWndUnderMouse, GA_ROOT);

                std::lock_guard<std::mutex> lock(g_windowsMutex);
                if (g_excludedWindows.count(hWndUnderMouse) || (hRoot && g_excludedWindows.count(hRoot)))
                    return SetCursor_orig(hArrow);
            }
        }
    }

    return SetCursor_orig(hCursor);
}

BOOL WINAPI SetWindowDisplayAffinity_hook(HWND hWnd, DWORD dwAffinity)
{
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);

        auto it = g_excludedWindows.find(hWnd);

        if (it != g_excludedWindows.end())
        {
            Wh_Log(L"App affinity request: HWND=%p requested=%lu previous=%lu", hWnd, dwAffinity,
                   it->second.originalAffinity);

            if (dwAffinity != WDA_EXCLUDEFROMCAPTURE)
            {
                it->second.originalAffinity = dwAffinity;
            }

            dwAffinity = WDA_EXCLUDEFROMCAPTURE;
        }
    }

    return SetWindowDisplayAffinity_orig(hWnd, dwAffinity);
}

// -----------------------------------------------------------------------------
// Windhawk functions
// -----------------------------------------------------------------------------

void LoadSettings()
{
    g_settings.hideTaskbarIcon = Wh_GetIntSetting(L"hideTaskbarIcon");
    g_settings.forceNormalCursor = Wh_GetIntSetting(L"forceNormalCursor");
}

BOOL Wh_ModInit()
{
    Wh_Log(L"Init");

    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_hook, &CreateWindowExA_orig);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_hook, &CreateWindowExW_orig);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_hook, &ShowWindow_orig);
    WindhawkUtils::SetFunctionHook(ShowWindowAsync, ShowWindowAsync_hook, &ShowWindowAsync_orig);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_hook, &SetWindowPos_orig);
    WindhawkUtils::SetFunctionHook(SetCursor, SetCursor_hook, &SetCursor_orig);
    WindhawkUtils::SetFunctionHook(SetWindowDisplayAffinity, SetWindowDisplayAffinity_hook,
                                   &SetWindowDisplayAffinity_orig);

    return TRUE;
}

void Wh_ModAfterInit()
{
    Wh_Log(L"AfterInit");

    EnumWindows(ApplyEnumWindowsProc, 0);
}

void Wh_ModUninit()
{
    Wh_Log(L"Uninit");

    std::unordered_map<HWND, ExcludedWindow> windows;

    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        windows.swap(g_excludedWindows);
    }

    for (const auto &[hWnd, state] : windows)
    {
        if (!IsWindow(hWnd))
            continue;

        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, ExcludedWindowSubclassProc);

        BOOL result = SetWindowDisplayAffinity_orig(hWnd, state.originalAffinity);

        Wh_Log(L"Unhidden: HWND=%p affinity=%lu result=%d", hWnd, state.originalAffinity, result);

        if (state.taskbarIconHidden && IsWindowVisible(hWnd) && ShouldHideTaskbarIcon(hWnd))
            SetTaskbarIconVisible(hWnd, true);
    }
}

void Wh_ModSettingsChanged()
{
    Wh_Log(L"SettingsChanged");

    LoadSettings();

    std::vector<HWND> toHide, toShow;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);

        for (auto &[hWnd, state] : g_excludedWindows)
        {
            if (g_settings.hideTaskbarIcon)
            {
                if (!state.taskbarIconHidden && IsWindowVisible(hWnd) && ShouldHideTaskbarIcon(hWnd))
                {
                    state.taskbarIconHidden = true;
                    toHide.push_back(hWnd);
                }
            }
            else if (state.taskbarIconHidden)
            {
                state.taskbarIconHidden = false;
                if (IsWindowVisible(hWnd) && ShouldHideTaskbarIcon(hWnd))
                    toShow.push_back(hWnd);
            }
        }
    }

    for (HWND hWnd : toHide)
        SetTaskbarIconVisible(hWnd, false);
    for (HWND hWnd : toShow)
        SetTaskbarIconVisible(hWnd, true);

    EnumWindows(ApplyEnumWindowsProc, 0);
}