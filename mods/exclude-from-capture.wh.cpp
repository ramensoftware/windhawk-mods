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

## Limitations
- `WDA_EXCLUDEFROMCAPTURE` requires Windows 10 version 2004 or later.
- Some context menus and tooltips may still be captured.
- App windows will have to be manually reopened to revert changes.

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
#include <shobjidl.h>
#include <windhawk_utils.h>
#include <mutex>
#include <string>
#include <unordered_map>

struct ExcludedWindow {
    DWORD originalAffinity = WDA_NONE;
    bool taskbarIconHidden = false;
};

std::unordered_map<HWND, ExcludedWindow> g_excludedWindows;
std::mutex g_windowsMutex;

struct {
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

    ITaskbarList* pTaskbarList = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_TaskbarList,
        NULL,
        CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pTaskbarList)
    );

    if (SUCCEEDED(hr) && pTaskbarList) {
        if (SUCCEEDED(pTaskbarList->HrInit())) {
            if (visible) {
                pTaskbarList->AddTab(hWnd);
            } else {
                pTaskbarList->DeleteTab(hWnd);
            }
        }
        pTaskbarList->Release();
    }

    if (SUCCEEDED(hrCoInit)) {
        CoUninitialize();
    }
}

bool ShouldHideTaskbarIcon(HWND hWnd)
{
    LONG_PTR styleEx = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);

    if (styleEx & WS_EX_TOOLWINDOW)
        return false;

    HWND hOwner = GetWindow(hWnd, GW_OWNER);

    return !hOwner || (styleEx & WS_EX_APPWINDOW);
}

LRESULT CALLBACK ExcludedWindowSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR dwRefData)
{
    // force normal cursor through window message
    if (uMsg == WM_SETCURSOR && g_settings.forceNormalCursor) {
        static HCURSOR hArrow = LoadCursorW(nullptr, IDC_ARROW);
        SetCursor(hArrow);
        return TRUE;
    }

    // rehide taskbar icon whenever the window is shown
    if (uMsg == WM_SHOWWINDOW && wParam == TRUE &&
        g_settings.hideTaskbarIcon && ShouldHideTaskbarIcon(hWnd))
    {
        SetTaskbarIconVisible(hWnd, false);

        std::lock_guard<std::mutex> lock(g_windowsMutex);

        auto it = g_excludedWindows.find(hWnd);
        if (it != g_excludedWindows.end())
            it->second.taskbarIconHidden = true;
    }

    // clean up tracking if the window closes normally
    if (uMsg == WM_NCDESTROY) {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_excludedWindows.erase(hWnd);
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// -----------------------------------------------------------------------------
// Window eligibility
// -----------------------------------------------------------------------------

// window eligibility checks mostly from the translucent-windows mod
std::wstring GetWindowClass(HWND hWnd)
{
    WCHAR buffer[MAX_PATH];
    GetClassNameW(hWnd, buffer, MAX_PATH);
    return buffer;
}

BOOL IsWindowClass(HWND hWnd, LPCWSTR className)
{
    return GetWindowClass(hWnd) == className;
}

BOOL IsWindowCloaked(HWND hwnd)
{
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked, sizeof(isCloaked))) && isCloaked;
}

BOOL IsWindowEligible(HWND hWnd)
{
    BOOL isFlyoutWindow = IsWindowClass(hWnd, TOOLTIPS_CLASS) || IsWindowClass(hWnd, L"DropDown") ||
                          IsWindowClass(hWnd, L"ViewControlClass");
    if (isFlyoutWindow)
        return FALSE;

    LONG_PTR styleEx = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);

    HWND hParentWnd = GetAncestor(hWnd, GA_PARENT);
    if (hParentWnd && hParentWnd != GetDesktopWindow())
        return FALSE;

    BOOL hasTitleBar = (style & WS_CAPTION) == WS_CAPTION;
    BOOL hasCaptionButtons = (style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) != 0;
    BOOL hasSystemMenu = (style & WS_SYSMENU) != 0;
    BOOL hasThickFrame = (style & WS_THICKFRAME) == WS_THICKFRAME;
    BOOL isWindowCEF = (IsWindowClass(hWnd, L"Chrome_WidgetWin_1") || IsWindowClass(hWnd, L"Chrome_WidgetWin_0"));

    // https://devblogs.microsoft.com/oldnewthing/20200302-00/?p=103507
    //  Allow containers of Windows Store apps (WinStore.exe, Settings.exe, etc.)
    //  Allow also Chromium Embedded Framework (Brave.exe) created as cloaked.
    if (IsWindowCloaked(hWnd) && !IsWindowClass(hWnd, L"ApplicationFrameWindow") && !isWindowCEF)
        return FALSE;

    // Windows become disabled even when they are displayed (e.g. Recycle Bin) when a pop-up window opens in front.
    if (!IsWindowEnabled(hWnd) && !IsWindowVisible(hWnd))
        return FALSE;

    // Pass ineligible CEF windows like Discord/Vencord
    if (isWindowCEF && (hasCaptionButtons || hasTitleBar))
        return TRUE;
    // Fixes Snipping Tool recording
    if ((styleEx & WS_EX_NOACTIVATE) || (styleEx & WS_EX_TRANSPARENT))
        return FALSE;
    // Most top-level windows
    if ((style & WS_POPUPWINDOW) == WS_POPUPWINDOW || (style & WS_OVERLAPPEDWINDOW) == WS_OVERLAPPEDWINDOW ||
        (styleEx & WS_EX_DLGMODALFRAME) == WS_EX_DLGMODALFRAME)
        return TRUE;
    // Overlapped windows like the Win32 progress window
    if (hasTitleBar && hasSystemMenu && (hasCaptionButtons || hasThickFrame))
        return TRUE;

    return FALSE;
}

// -----------------------------------------------------------------------------
// Mod functionality
// -----------------------------------------------------------------------------

VOID ExcludeFromCapture(HWND hWnd)
{
    if (!IsWindowEligible(hWnd))
        return;

    DWORD originalAffinity = WDA_NONE;
    GetWindowDisplayAffinity(hWnd, &originalAffinity);

    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);

        if (!g_excludedWindows.insert({
            hWnd,
            { originalAffinity, false }
        }).second)
            return;
    }

    Wh_Log(L"Hidden: %p", hWnd);

    SetWindowDisplayAffinity_orig(hWnd, WDA_EXCLUDEFROMCAPTURE);

    if (g_settings.hideTaskbarIcon &&
        IsWindowVisible(hWnd) &&
        ShouldHideTaskbarIcon(hWnd))
    {
        SetTaskbarIconVisible(hWnd, false);

        std::lock_guard<std::mutex> lock(g_windowsMutex);

        auto it = g_excludedWindows.find(hWnd);
        if (it != g_excludedWindows.end())
            it->second.taskbarIconHidden = true;
    }

    WindhawkUtils::SetWindowSubclassFromAnyThread(
        hWnd,
        ExcludedWindowSubclassProc,
        0
    );
}

// -----------------------------------------------------------------------------
// Window Enumeration
// -----------------------------------------------------------------------------

BOOL CALLBACK ApplyEnumWindowsProc(HWND hWnd, LPARAM)
{
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(hWnd, &pid) || pid != GetCurrentProcessId())
        return TRUE;

    ExcludeFromCapture(hWnd);

    return TRUE;
}

// -----------------------------------------------------------------------------
// Hooks
// -----------------------------------------------------------------------------

using DefWindowProc_t = decltype(&DefWindowProcW);
DefWindowProc_t DefWindowProc_orig;

LRESULT WINAPI DefWindowProc_hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == WM_NCCREATE)
        ExcludeFromCapture(hWnd);

    return DefWindowProc_orig(hWnd, Msg, wParam, lParam);
}

using DefDlgProc_t = decltype(&DefDlgProcW);
DefDlgProc_t DefDlgProc_orig;

LRESULT WINAPI DefDlgProc_hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    if (Msg == WM_NCCREATE)
        ExcludeFromCapture(hWnd);

    return DefDlgProc_orig(hWnd, Msg, wParam, lParam);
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

using SetWindowDisplayAffinity_t = decltype(&SetWindowDisplayAffinity);

BOOL WINAPI SetWindowDisplayAffinity_hook(HWND hWnd, DWORD dwAffinity)
{
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);

        auto it = g_excludedWindows.find(hWnd);

        if (it != g_excludedWindows.end())
        {
            Wh_Log(
                L"App affinity request: HWND=%p requested=%lu previous=%lu",
                hWnd,
                dwAffinity,
                it->second.originalAffinity
            );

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

    WindhawkUtils::SetFunctionHook(DefWindowProcW, DefWindowProc_hook, &DefWindowProc_orig);
    WindhawkUtils::SetFunctionHook(DefDlgProcW, DefDlgProc_hook, &DefDlgProc_orig);
    WindhawkUtils::SetFunctionHook(SetCursor, SetCursor_hook, &SetCursor_orig);
    WindhawkUtils::SetFunctionHook(SetWindowDisplayAffinity, SetWindowDisplayAffinity_hook, &SetWindowDisplayAffinity_orig);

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

    for (const auto& [hWnd, state] : windows)
    {
        if (!IsWindow(hWnd))
            continue;

        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd,
            ExcludedWindowSubclassProc
        );

        // BOOL result = SetWindowDisplayAffinity_orig(
        //     hWnd,
        //     state.originalAffinity
        // );

        // Wh_Log(
        //     L"Unhidden: HWND=%p affinity=%lu result=%d",
        //     hWnd,
        //     state.originalAffinity,
        //     result
        // );

        if (state.taskbarIconHidden && IsWindowVisible(hWnd))
            SetTaskbarIconVisible(hWnd, true);
    }
}

void Wh_ModSettingsChanged()
{
    Wh_Log(L"SettingsChanged");

    LoadSettings();

    std::lock_guard<std::mutex> lock(g_windowsMutex);

    for (auto& [hWnd, state] : g_excludedWindows)
    {
        if (!IsWindow(hWnd))
            continue;

        if (g_settings.hideTaskbarIcon)
        {
            if (!state.taskbarIconHidden &&
                IsWindowVisible(hWnd))
            {
                SetTaskbarIconVisible(hWnd, false);
                state.taskbarIconHidden = true;
            }
        }
        else if (state.taskbarIconHidden)
        {
            SetTaskbarIconVisible(hWnd, true);
            state.taskbarIconHidden = false;
        }
    }

    EnumWindows(ApplyEnumWindowsProc, 0);
}