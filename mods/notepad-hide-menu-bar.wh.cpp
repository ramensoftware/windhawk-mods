// ==WindhawkMod==
// @id              notepad-hide-menu-bar
// @name            Notepad Hide Menu Bar
// @name:ru-RU      Скрытие панели меню в Блокноте
// @description     Hides the menu bar in classic Notepad and allows toggling it with the Alt key
// @description:ru-RU Скрывает строку меню в классическом Блокноте и позволяет переключать её по клавише Alt
// @version         1.0.0
// @author          Badger
// @github          https://github.com/Bager-git
// @include         notepad.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notepad Hide Menu Bar

Hides the top menu bar (`File`, `Edit`, `Format`, `View`, `Help`) in the classic Win32 Windows Notepad (`notepad.exe`) for a cleaner, distraction-free interface.

## Features
- Automatically hides the menu bar when Notepad opens.
- **Toggle with Alt:** Press and release the `Alt` key to show or hide the menu bar on demand (enabled by default).
- Supports multiple Notepad windows simultaneously.
- Standard `Alt` combinations (such as `Alt+F4` or `Alt+Tab`) continue to work normally without triggering the menu bar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModReadme:ru-RU==
/*
# Скрытие панели меню в Блокноте

Скрывает верхнюю строку меню (`Файл`, `Правка`, `Формат`, `Вид`, `Справка`) в классическом Блокноте Windows (`notepad.exe`) для создания минималистичного интерфейса.

## Возможности
- Автоматически скрывает панель меню при запуске Блокнота.
- **Переключение по Alt:** одиночное нажатие и отпускание клавиши `Alt` показывает или скрывает панель меню (включено по умолчанию).
- Поддерживает одновременную работу с несколькими окнами Блокнота.
- Стандартные комбинации с `Alt` (например, `Alt+F4` или `Alt+Tab`) работают в штатном режиме.
*/
// ==/WindhawkModReadme:ru-RU==

// ==WindhawkModSettings==
/*
- toggleWithAlt: true
  $name: Toggle menu bar with the Alt key
  $name:ru-RU: Переключать панель меню по клавише Alt
  $description: Allows showing and hiding the menu bar (File, Edit, etc.) with a single press of the Alt key
  $description:ru-RU: Позволяет показывать и скрывать строку меню (Файл, Правка и др.) одиночным нажатием клавиши Alt
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <unordered_map>

std::unordered_map<HWND, HMENU> g_savedMenus;
HHOOK g_hMsgHook = NULL;
bool g_toggleWithAlt = true;
bool g_altPressedAlone = false;

void LoadSettings() {
    g_toggleWithAlt = Wh_GetIntSetting(L"toggleWithAlt") != 0;
}

HWND GetNotepadMainWindow(HWND hWnd) {
    HWND hRoot = GetAncestor(hWnd, GA_ROOT);
    if (hRoot) {
        wchar_t className[64];
        if (GetClassNameW(hRoot, className, 64) && wcscmp(className, L"Notepad") == 0) {
            return hRoot;
        }
    }
    return NULL;
}

void ToggleMenuForWindow(HWND hNotepadWnd) {
    if (!hNotepadWnd) return;

    HMENU hCurrentMenu = GetMenu(hNotepadWnd);
    if (hCurrentMenu == NULL) {
        auto it = g_savedMenus.find(hNotepadWnd);
        if (it != g_savedMenus.end() && it->second != NULL) {
            SetMenu(hNotepadWnd, it->second);
            DrawMenuBar(hNotepadWnd);
        }
    } else {
        g_savedMenus[hNotepadWnd] = hCurrentMenu;
        SetMenu(hNotepadWnd, NULL);
        DrawMenuBar(hNotepadWnd);
    }
}

void HideMenuForWindow(HWND hNotepadWnd) {
    if (!hNotepadWnd) return;
    HMENU hCurrentMenu = GetMenu(hNotepadWnd);
    if (hCurrentMenu != NULL) {
        g_savedMenus[hNotepadWnd] = hCurrentMenu;
        SetMenu(hNotepadWnd, NULL);
        DrawMenuBar(hNotepadWnd);
    }
}

LRESULT CALLBACK GetMsgProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE && g_toggleWithAlt) {
        MSG* pMsg = (MSG*)lParam;

        if (pMsg->message == WM_SYSKEYDOWN) {
            if (pMsg->wParam == VK_MENU) {
                if ((pMsg->lParam & (1 << 30)) == 0) {
                    g_altPressedAlone = true;
                }
                pMsg->message = WM_NULL;
            } else {
                g_altPressedAlone = false;
            }
        } else if (pMsg->message == WM_KEYDOWN) {
            g_altPressedAlone = false;
        } else if (pMsg->message == WM_SYSKEYUP || pMsg->message == WM_KEYUP) {
            if (pMsg->wParam == VK_MENU) {
                if (g_altPressedAlone) {
                    g_altPressedAlone = false;
                    HWND hNotepad = GetNotepadMainWindow(pMsg->hwnd);
                    if (hNotepad) {
                        ToggleMenuForWindow(hNotepad);
                    }
                    pMsg->message = WM_NULL;
                }
            }
        }
    }
    return CallNextHookEx(g_hMsgHook, code, wParam, lParam);
}

BOOL CALLBACK EnumWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        wchar_t className[64];
        if (GetClassNameW(hWnd, className, 64) && wcscmp(className, L"Notepad") == 0) {
            HideMenuForWindow(hWnd);
        }
    }
    return TRUE;
}

typedef HWND(WINAPI* CreateWindowExW_t)(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam);

CreateWindowExW_t CreateWindowExW_orig;

HWND WINAPI CreateWindowExW_hook(
    DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle,
    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
    HINSTANCE hInstance, LPVOID lpParam) {
    
    HWND hWnd = CreateWindowExW_orig(
        dwExStyle, lpClassName, lpWindowName, dwStyle,
        X, Y, nWidth, nHeight, hWndParent, hMenu,
        hInstance, lpParam);

    if (hWnd != NULL) {
        wchar_t className[64];
        if (GetClassNameW(hWnd, className, 64) && wcscmp(className, L"Notepad") == 0) {
            HideMenuForWindow(hWnd);
        }
    }
    return hWnd;
}

BOOL Wh_ModInit() {
    LoadSettings();
    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_hook, (void**)&CreateWindowExW_orig);
    g_hMsgHook = SetWindowsHookExW(WH_GETMESSAGE, GetMsgProc, NULL, GetCurrentThreadId());
    EnumWindows(EnumWindowsProc, 0);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_hMsgHook) {
        UnhookWindowsHookEx(g_hMsgHook);
        g_hMsgHook = NULL;
    }
    for (auto& pair : g_savedMenus) {
        HWND hWnd = pair.first;
        HMENU hMenu = pair.second;
        if (IsWindow(hWnd) && hMenu != NULL && GetMenu(hWnd) == NULL) {
            SetMenu(hWnd, hMenu);
            DrawMenuBar(hWnd);
        }
    }
    g_savedMenus.clear();
}
