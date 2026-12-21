// ==WindhawkMod==
// @id              exclude-from-capture
// @name            Exclude from Capture
// @description     Exclude select windows from screen recordings and screenshots
// @version         1.0
// @author          darkthemer
// @github          https://github.com/darkthemer
// @compilerOptions -lole32 -lcomctl32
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
including the taskbar and desktop.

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

#include <mutex>
#include <shobjidl.h>
#include <unordered_map>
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

HWINEVENTHOOK g_winEventHook = nullptr;
UINT g_uTaskbarCreatedMsg = 0;

using SetWindowDisplayAffinity_t = decltype(&SetWindowDisplayAffinity);
SetWindowDisplayAffinity_t SetWindowDisplayAffinity_orig = nullptr;

// -----------------------------------------------------------------------------
// Taskbar & Subclass Helpers
// -----------------------------------------------------------------------------

bool SetTaskbarTabState(HWND hWnd, bool hide)
{
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool comInitialized = SUCCEEDED(hrInit);

    ITaskbarList *pTaskbar = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pTaskbar));
    bool success = false;

    if (SUCCEEDED(hr) && pTaskbar)
    {
        if (SUCCEEDED(pTaskbar->HrInit()))
        {
            if (hide)
                success = SUCCEEDED(pTaskbar->DeleteTab(hWnd));
            else
                success = SUCCEEDED(pTaskbar->AddTab(hWnd));
        }
        pTaskbar->Release();
    }

    if (comInitialized)
        CoUninitialize();

    return success;
}

void UpdateWindowTaskbarState(HWND hWnd, bool hide)
{
    if (!IsWindow(hWnd))
        return;

    // Only modify taskbar tabs for windows that naturally belong on the taskbar
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW)
        return;

    if (GetWindow(hWnd, GW_OWNER) != nullptr && !(exStyle & WS_EX_APPWINDOW))
        return;

    bool shouldCallCom = false;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        auto it = g_excludedWindows.find(hWnd);
        if (it == g_excludedWindows.end())
            return;

        if (hide && !it->second.taskbarIconHidden && IsWindowVisible(hWnd))
        {
            it->second.taskbarIconHidden = true;
            shouldCallCom = true;
        }
        else if (!hide && it->second.taskbarIconHidden)
        {
            it->second.taskbarIconHidden = false;
            shouldCallCom = true;
        }
    }

    if (shouldCallCom)
    {
        if (!SetTaskbarTabState(hWnd, hide))
        {
            // Revert state if COM call failed
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_excludedWindows.find(hWnd);
            if (it != g_excludedWindows.end())
                it->second.taskbarIconHidden = !hide;
        }
    }
}

LRESULT CALLBACK ExcludedWindowSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR dwRefData)
{
    // Force normal cursor through window message
    if (uMsg == WM_SETCURSOR && g_settings.forceNormalCursor)
    {
        static HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);
        SetCursor(hArrow);
        return TRUE;
    }

    // Re-enforce capture exclusion when a window changes styles, activates, or updates DWM
    if (uMsg == WM_ACTIVATE || uMsg == WM_STYLECHANGED || uMsg == WM_DWMCOMPOSITIONCHANGED)
    {
        DWORD currentAffinity = WDA_NONE;
        if (GetWindowDisplayAffinity(hWnd, &currentAffinity) && currentAffinity != WDA_EXCLUDEFROMCAPTURE)
            SetWindowDisplayAffinity_orig(hWnd, WDA_EXCLUDEFROMCAPTURE);

        if (g_settings.hideTaskbarIcon && IsWindowVisible(hWnd))
            SetTaskbarTabState(hWnd, true);
    }

    // Re-hide taskbar icon if Windows Explorer restarts
    if (g_uTaskbarCreatedMsg != 0 && uMsg == g_uTaskbarCreatedMsg && g_settings.hideTaskbarIcon)
    {
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_excludedWindows.find(hWnd);
            if (it != g_excludedWindows.end())
                it->second.taskbarIconHidden = false;
        }
        UpdateWindowTaskbarState(hWnd, true);
    }

    // Handle taskbar icon state when window visibility changes
    if (uMsg == WM_WINDOWPOSCHANGED)
    {
        WINDOWPOS *pPos = (WINDOWPOS *)lParam;
        if (pPos->flags & SWP_HIDEWINDOW)
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_excludedWindows.find(hWnd);
            if (it != g_excludedWindows.end())
                it->second.taskbarIconHidden = false;
        }
        else if ((pPos->flags & SWP_SHOWWINDOW) && g_settings.hideTaskbarIcon)
        {
            UpdateWindowTaskbarState(hWnd, true);
        }
    }

    // Clean up tracking if the window closes normally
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

    bool newlyAdded = false;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        newlyAdded = g_excludedWindows.insert({hWnd, {originalAffinity, false}}).second;
    }

    if (newlyAdded)
    {
        Wh_Log(L"Hidden: %p", hWnd);

        SetWindowDisplayAffinity_orig(hWnd, WDA_EXCLUDEFROMCAPTURE);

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

    // Ensure taskbar icon state matches current setting (handles both new windows and live setting toggles)
    UpdateWindowTaskbarState(hWnd, g_settings.hideTaskbarIcon);
}

// -----------------------------------------------------------------------------
// WinEvent
// -----------------------------------------------------------------------------

void CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook, DWORD event, HWND hWnd, LONG idObject, LONG idChild,
                           DWORD idEventThread, DWORD dwmsEventTime)
{
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hWnd)
        return;

    if (event == EVENT_OBJECT_SHOW || event == EVENT_OBJECT_CREATE || event == EVENT_OBJECT_REORDER)
        ExcludeFromCapture(hWnd, event == EVENT_OBJECT_SHOW);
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

HWND WINAPI CreateWindowExA_hook(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, int X, int Y,
                                 int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance,
                                 LPVOID lpParam)
{
    HWND hWnd = CreateWindowExA_orig(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent,
                                     hMenu, hInstance, lpParam);

    if (hWnd && (dwStyle & WS_VISIBLE))
    {
        ExcludeFromCapture(hWnd, true);
        UpdateWindowTaskbarState(hWnd, g_settings.hideTaskbarIcon);
    }

    return hWnd;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_orig = nullptr;

HWND WINAPI CreateWindowExW_hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X,
                                 int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance,
                                 LPVOID lpParam)
{
    HWND hWnd = CreateWindowExW_orig(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent,
                                     hMenu, hInstance, lpParam);

    if (hWnd && (dwStyle & WS_VISIBLE))
    {
        ExcludeFromCapture(hWnd, true);
        UpdateWindowTaskbarState(hWnd, g_settings.hideTaskbarIcon);
    }

    return hWnd;
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_orig = nullptr;

BOOL WINAPI ShowWindow_hook(HWND hWnd, int nCmdShow)
{
    if (nCmdShow != SW_HIDE)
        ExcludeFromCapture(hWnd, true);

    BOOL res = ShowWindow_orig(hWnd, nCmdShow);

    if (nCmdShow != SW_HIDE && g_settings.hideTaskbarIcon)
        UpdateWindowTaskbarState(hWnd, true);

    return res;
}

using ShowWindowAsync_t = decltype(&ShowWindowAsync);
ShowWindowAsync_t ShowWindowAsync_orig = nullptr;

BOOL WINAPI ShowWindowAsync_hook(HWND hWnd, int nCmdShow)
{
    if (nCmdShow != SW_HIDE)
        ExcludeFromCapture(hWnd, true);

    BOOL res = ShowWindowAsync_orig(hWnd, nCmdShow);

    if (nCmdShow != SW_HIDE && g_settings.hideTaskbarIcon)
        UpdateWindowTaskbarState(hWnd, true);

    return res;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_orig = nullptr;

BOOL WINAPI SetWindowPos_hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags)
{
    if (uFlags & SWP_SHOWWINDOW)
        ExcludeFromCapture(hWnd, true);

    BOOL res = SetWindowPos_orig(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);

    if ((uFlags & SWP_SHOWWINDOW) && g_settings.hideTaskbarIcon)
        UpdateWindowTaskbarState(hWnd, true);

    return res;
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

            it->second.originalAffinity = dwAffinity;
            dwAffinity = WDA_EXCLUDEFROMCAPTURE;
        }
    }

    return SetWindowDisplayAffinity_orig(hWnd, dwAffinity);
}

// -----------------------------------------------------------------------------
// Windhawk Lifecycle Functions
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
    g_uTaskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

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

    g_winEventHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_REORDER, nullptr, WinEventProc,
                                     GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);

    EnumWindows(ApplyEnumWindowsProc, 0);
}

void Wh_ModUninit()
{
    Wh_Log(L"Uninit");

    if (g_winEventHook)
    {
        UnhookWinEvent(g_winEventHook);
        g_winEventHook = nullptr;
    }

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

        if (state.taskbarIconHidden)
            SetTaskbarTabState(hWnd, false);

        BOOL result = SetWindowDisplayAffinity_orig(hWnd, state.originalAffinity);

        Wh_Log(L"Unhidden: HWND=%p affinity=%lu result=%d", hWnd, state.originalAffinity, result);
    }
}
