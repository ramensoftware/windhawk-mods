// ==WindhawkMod==
// @id              desktop-double-click-minimize
// @name            Desktop Double-Click Minimize Windows
// @description     Double-click an empty area on the desktop to minimize active windows and restore only those exact windows on a second double-click
// @version         1.0.0
// @author          Thistle-Slime
// @github          https://github.com/Thistle-Slime
// @include         explorer.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Double-Click Minimize Windows

Double-click any empty space on your desktop to quickly minimize all currently open windows, and double-click again to restore only those exact windows.

## Features
* **Smart Window Restore:** Remembers only the windows that were open at the moment you minimized them, leaving previously minimized windows untouched.
* **Picture-in-Picture Protection:** Automatically keeps browser floating mini-players (Chrome, Edge, Firefox, etc.) visible on screen.
* **Custom Process Exclusions:** Add specific apps (like `Discord.exe` or `Spotify.exe`) to keep them open when minimizing everything else.
* **Live Wallpaper Compatible:** Works seamlessly alongside Wallpaper Engine and Lively Wallpaper.

## Credits
* Created by **Thistle-Slime** with assistance from **Google Gemini**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ignorePip: true
  $name: Keep browser Picture-in-Picture windows open
  $description: Prevents floating video mini-players from being minimized
- focusDesktop: true
  $name: Focus desktop after minimizing
  $description: Prevents floating windows from stealing focus when other windows are minimized
- excludedProcesses:
  - ""
  $name: Excluded processes
  $description: Process names (e.g. Discord.exe, Spotify.exe) that will never be minimized
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <vector>
#include <string>
#include <cwctype>

struct {
    bool ignorePip = true;
    bool focusDesktop = true;
    std::vector<std::wstring> excludedProcesses;
} g_settings;

HWND g_hDesktopList = nullptr;
WNDPROC g_origWndProc = nullptr;
std::vector<HWND> g_minimizedWindows;

bool EqualsIgnoreCase(const wchar_t* a, const wchar_t* b) {
    if (!a || !b) return false;
    while (*a && *b) {
        if (towlower(*a) != towlower(*b)) return false;
        ++a;
        ++b;
    }
    return *a == *b;
}

bool ContainsIgnoreCase(const wchar_t* str, const wchar_t* substr) {
    if (!str || !substr) return false;
    size_t lenStr = wcslen(str);
    size_t lenSub = wcslen(substr);
    if (lenSub > lenStr) return false;

    for (size_t i = 0; i <= lenStr - lenSub; ++i) {
        size_t j = 0;
        while (j < lenSub && towlower(str[i + j]) == towlower(substr[j])) {
            ++j;
        }
        if (j == lenSub) return true;
    }
    return false;
}

bool IsProcessExcluded(HWND hWnd) {
    if (g_settings.excludedProcesses.empty()) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (!pid) return false;

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) return false;

    wchar_t path[MAX_PATH] = {};
    DWORD size = MAX_PATH;
    bool excluded = false;

    if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
        const wchar_t* fileName = wcsrchr(path, L'\\');
        fileName = fileName ? fileName + 1 : path;

        for (const auto& proc : g_settings.excludedProcesses) {
            if (!proc.empty() && EqualsIgnoreCase(fileName, proc.c_str())) {
                excluded = true;
                break;
            }
        }
    }

    CloseHandle(hProcess);
    return excluded;
}

bool IsPictureInPicture(HWND hWnd) {
    wchar_t title[256] = {};
    GetWindowTextW(hWnd, title, 256);

    if (ContainsIgnoreCase(title, L"Picture in picture") ||
        ContainsIgnoreCase(title, L"Picture-in-Picture") ||
        ContainsIgnoreCase(title, L"Картинка в картинке") ||
        ContainsIgnoreCase(title, L"Мини-проигрыватель") ||
        ContainsIgnoreCase(title, L"Miniplayer")) {
        return true;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOPMOST) {
        wchar_t className[64] = {};
        GetClassNameW(hWnd, className, 64);

        if (wcsncmp(className, L"Chrome_WidgetWin_", 17) == 0 ||
            wcscmp(className, L"MozillaDialogClass") == 0 ||
            wcscmp(className, L"MozillaWindowClass") == 0) {
            RECT rect = {};
            if (GetWindowRect(hWnd, &rect)) {
                int width = rect.right - rect.left;
                int height = rect.bottom - rect.top;
                int screenW = GetSystemMetrics(SM_CXSCREEN);
                int screenH = GetSystemMetrics(SM_CYSCREEN);
                if (width < screenW * 0.7 && height < screenH * 0.7) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool IsTargetWindow(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || IsIconic(hWnd)) {
        return false;
    }

    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);

    if (!(style & WS_MINIMIZEBOX)) {
        return false;
    }

    if (exStyle & WS_EX_TOOLWINDOW) {
        return false;
    }

    if (GetWindow(hWnd, GW_OWNER) != nullptr && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }

    if (g_settings.ignorePip && IsPictureInPicture(hWnd)) {
        return false;
    }

    if (IsProcessExcluded(hWnd)) {
        return false;
    }

    wchar_t className[64] = {};
    GetClassNameW(hWnd, className, 64);
    if (wcscmp(className, L"Progman") == 0 ||
        wcscmp(className, L"WorkerW") == 0 ||
        wcscmp(className, L"Shell_TrayWnd") == 0 ||
        wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        return false;
    }

    RECT rect = {};
    if (!GetWindowRect(hWnd, &rect) || (rect.right - rect.left <= 0) || (rect.bottom - rect.top <= 0)) {
        return false;
    }

    return true;
}

BOOL CALLBACK EnumWindowsForMinimizeProc(HWND hWnd, LPARAM lParam) {
    if (IsTargetWindow(hWnd)) {
        auto* list = reinterpret_cast<std::vector<HWND>*>(lParam);
        list->push_back(hWnd);
    }
    return TRUE;
}

void ToggleWindows(HWND hDesktopWnd) {
    std::vector<HWND> currentlyOpen;
    EnumWindows(EnumWindowsForMinimizeProc, reinterpret_cast<LPARAM>(&currentlyOpen));

    if (!currentlyOpen.empty()) {
        g_minimizedWindows = currentlyOpen;
        for (HWND hWnd : g_minimizedWindows) {
            PostMessageW(hWnd, WM_SYSCOMMAND, SC_MINIMIZE, 0);
        }
        if (g_settings.focusDesktop && hDesktopWnd) {
            SetForegroundWindow(hDesktopWnd);
        }
        return;
    }

    if (!g_minimizedWindows.empty()) {
        for (auto it = g_minimizedWindows.rbegin(); it != g_minimizedWindows.rend(); ++it) {
            HWND hWnd = *it;
            if (IsWindow(hWnd) && IsIconic(hWnd)) {
                PostMessageW(hWnd, WM_SYSCOMMAND, SC_RESTORE, 0);
            }
        }
        g_minimizedWindows.clear();
    }
}

HWND FindShellDefView(HWND hParent) {
    HWND hChild = nullptr;
    while ((hChild = FindWindowExW(hParent, hChild, nullptr, nullptr)) != nullptr) {
        wchar_t className[64] = {};
        GetClassNameW(hChild, className, 64);
        if (wcscmp(className, L"SHELLDLL_DefView") == 0) {
            return hChild;
        }
        HWND hFound = FindShellDefView(hChild);
        if (hFound) {
            return hFound;
        }
    }
    return nullptr;
}

HWND GetDesktopListView() {
    HWND hProgman = FindWindowW(L"Progman", nullptr);
    HWND hDefView = hProgman ? FindShellDefView(hProgman) : nullptr;

    if (!hDefView) {
        HWND hWorkerW = nullptr;
        while ((hWorkerW = FindWindowExW(nullptr, hWorkerW, L"WorkerW", nullptr)) != nullptr) {
            hDefView = FindShellDefView(hWorkerW);
            if (hDefView) {
                break;
            }
        }
    }

    return hDefView ? FindWindowExW(hDefView, nullptr, L"SysListView32", nullptr) : nullptr;
}

LRESULT CALLBACK DesktopWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_LBUTTONDBLCLK) {
        POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
        LVHITTESTINFO hitTest = {};
        hitTest.pt = pt;
        int itemIndex = (int)SendMessageW(hWnd, LVM_HITTEST, 0, (LPARAM)&hitTest);

        if (itemIndex == -1) {
            ToggleWindows(hWnd);
            return 0;
        }
    } else if (uMsg == WM_NCDESTROY) {
        WNDPROC orig = g_origWndProc;
        g_origWndProc = nullptr;
        g_hDesktopList = nullptr;
        if (orig) {
            SetWindowLongPtrW(hWnd, GWLP_WNDPROC, (LONG_PTR)orig);
            return CallWindowProcW(orig, hWnd, uMsg, wParam, lParam);
        }
    }

    return CallWindowProcW(g_origWndProc, hWnd, uMsg, wParam, lParam);
}

void AttachToDesktop() {
    HWND hList = GetDesktopListView();
    if (hList && hList != g_hDesktopList) {
        if (g_origWndProc && g_hDesktopList) {
            SetWindowLongPtrW(g_hDesktopList, GWLP_WNDPROC, (LONG_PTR)g_origWndProc);
            g_origWndProc = nullptr;
            g_hDesktopList = nullptr;
        }
        WNDPROC orig = (WNDPROC)SetWindowLongPtrW(hList, GWLP_WNDPROC, (LONG_PTR)DesktopWndProc);
        if (orig) {
            g_origWndProc = orig;
            g_hDesktopList = hList;
        }
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Orig;

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName,
                                 DWORD dwStyle, int X, int Y, int nWidth, int nHeight,
                                 HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam) {
HWND hWnd = CreateWindowExW_Orig(dwExStyle, lpClassName, lpWindowName, dwStyle,
X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
if (hWnd && lpClassName && !IS_INTRESOURCE(lpClassName) &&
wcscmp(lpClassName, L"SysListView32") == 0) {
AttachToDesktop();
}
return hWnd;
}
void LoadSettings() {
g_settings.ignorePip = Wh_GetIntSetting(L"ignorePip") != 0;
g_settings.focusDesktop = Wh_GetIntSetting(L"focusDesktop") != 0;
g_settings.excludedProcesses.clear();
for (int i = 0;; ++i) {
PCWSTR proc = Wh_GetStringSetting(L"excludedProcesses[%d]", i);
if (!*proc) {
Wh_FreeStringSetting(proc);
break;
}
g_settings.excludedProcesses.push_back(proc);
Wh_FreeStringSetting(proc);
}
}
BOOL Wh_ModInit() {
LoadSettings();
Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook, (void**)&CreateWindowExW_Orig);
AttachToDesktop();
return TRUE;
}
void Wh_ModSettingsChanged() {
LoadSettings();
}
void Wh_ModUninit() {
if (g_origWndProc && g_hDesktopList) {
SetWindowLongPtrW(g_hDesktopList, GWLP_WNDPROC, (LONG_PTR)g_origWndProc);
g_origWndProc = nullptr;
g_hDesktopList = nullptr;
}
}
