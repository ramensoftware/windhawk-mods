// ==WindhawkMod==
// @id              start11-startallback-fixes
// @name            Start11 + StartAllBack compatibility fixes
// @description     Keeps the taskbar search button hidden, and opens the Start11 menu centered above the StartAllBack Start button
// @version         1.1
// @author          NDruce
// @github          https://github.com/NDruce
// @donateUrl       https://ko-fi.com/and_b/tip
// @include         explorer.exe
// @include         Start11_64.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Start11 + StartAllBack compatibility fixes

Fixes two conflicts between Start11 3.x and StartAllBack 3.9.x when the
StartAllBack taskbar is used together with the Start11 menu.

![Start11 with the StartAllBack taskbar, before and after](https://i.imgur.com/NY75Zpv.png)

* **The search button returns to the taskbar.** With the StartAllBack taskbar,
  Start11 takes the code path it has for the Windows 10 taskbar. If the Start11
  search is off, and the search button is hidden, it turns the button back on by
  writing `SearchboxTaskbarMode = 1` to the registry. The mod ignores these
  writes.
* **The menu opens at the left edge of the screen.** The same code path aligns
  the menu to the left without checking where the Start button is. The mod moves
  the menu to the button.

The mod does nothing if StartAllBack isn't active.

## Showing and hiding the search button

While the option **Don't let Start11 show the search button** is on, the part of
Start11 which runs inside of Explorer can neither show nor hide the button, no
matter why it tries to. Use the settings of StartAllBack or Windows to show or
hide the button. If you want Start11 to manage it, turn the option off.

## Compatibility

Tested with Start11 3.0.0.9 and StartAllBack 3.9.30. The mod relies on the names
of modules, window classes and registry values, not on addresses inside of the
programs, so it can survive their minor updates.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- blockSearchButton: true
  $name: Don't let Start11 show the search button
  $name:ru-RU: Не давать Start11 возвращать кнопку поиска
- menuPosition: button
  $name: Position of the Start11 menu
  $name:ru-RU: Положение меню Start11
  $options:
  - button: Centered above the Start button
  - buttonLeft: Aligned to the left edge of the Start button
  - screen: Centered on the screen
  - default: Don't change
  $options:ru-RU:
  - button: По центру над кнопкой Пуск
  - buttonLeft: По левому краю кнопки Пуск
  - screen: По центру экрана
  - default: Не менять
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <initializer_list>

enum class MenuPosition { button, buttonLeft, screen, unchanged };

struct {
    std::atomic<bool> blockSearchButton;
    std::atomic<MenuPosition> menuPosition;
} g_settings;

// StartAllBack is a DLL inside of explorer.exe. In Start11_64.exe, it can only
// be recognized by the property which it sets on the taskbar.
bool IsStartAllBackActive() {
    if (GetModuleHandleW(L"StartAllBackX64.dll")) {
        return true;
    }

    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    return taskbar && GetPropW(taskbar, L"SAB");
}

bool IsStart11Address(void* address) {
    HMODULE start11 = GetModuleHandleW(L"Start10_64.dll");
    HMODULE module;
    return start11 &&
           GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                  GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              (PCWSTR)address, &module) &&
           module == start11;
}

////////////////////////////////////////////////////////////////////////////////
// Search button

bool ShouldHandleSearchValue(PCSTR valueName, void* returnAddress) {
    return g_settings.blockSearchButton && valueName &&
           lstrcmpiA(valueName, "SearchboxTaskbarMode") == 0 &&
           IsStart11Address(returnAddress) && IsStartAllBackActive();
}

// The writes which hide the button are ignored too. Besides turning the button
// on, Start11 has a refresh which writes 0, and then 1 a second later. If only
// the second write was ignored, a button which the user wants to see would
// disappear.
using RegSetValueExA_t = decltype(&RegSetValueExA);
RegSetValueExA_t RegSetValueExA_Original;
LSTATUS WINAPI RegSetValueExA_Hook(HKEY key,
                                   LPCSTR valueName,
                                   DWORD reserved,
                                   DWORD type,
                                   const BYTE* data,
                                   DWORD dataSize) {
    if (ShouldHandleSearchValue(valueName, __builtin_return_address(0))) {
        Wh_Log(L"Ignored a write of SearchboxTaskbarMode");
        return ERROR_SUCCESS;
    }

    return RegSetValueExA_Original(key, valueName, reserved, type, data,
                                   dataSize);
}

// Ignoring the writes isn't enough: Start11 would see the hidden button each
// time it loads its settings, try to turn it on, and broadcast a settings
// change. Report that the button is already there, so that it doesn't try.
using RegQueryValueExA_t = decltype(&RegQueryValueExA);
RegQueryValueExA_t RegQueryValueExA_Original;
LSTATUS WINAPI RegQueryValueExA_Hook(HKEY key,
                                     LPCSTR valueName,
                                     LPDWORD reserved,
                                     LPDWORD type,
                                     LPBYTE data,
                                     LPDWORD dataSize) {
    void* returnAddress = __builtin_return_address(0);

    LSTATUS result = RegQueryValueExA_Original(key, valueName, reserved, type,
                                               data, dataSize);
    if (result == ERROR_SUCCESS && data && dataSize &&
        *dataSize == sizeof(DWORD) &&
        ShouldHandleSearchValue(valueName, returnAddress)) {
        DWORD value;
        memcpy(&value, data, sizeof(value));
        if (value == 0) {
            Wh_Log(L"Reported the search button as visible");
            value = 1;
            memcpy(data, &value, sizeof(value));
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Menu position

// StartAllBack has a window of the same class for its own menu, hence the check
// of the module. It's also the cheapest check, so it goes first: the hooks run
// for every window which is moved in the process.
bool IsStart11Menu(HWND hWnd) {
    HMODULE start11 = GetModuleHandleW(L"Start10_64.dll");
    if (!start11 ||
        (HMODULE)GetWindowLongPtrW(hWnd, GWLP_HINSTANCE) != start11) {
        return false;
    }

    WCHAR className[32];
    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
           _wcsicmp(className, L"DV2ControlHost") == 0;
}

HWND FindTaskbar(HMONITOR monitor) {
    for (PCWSTR className : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND taskbar = nullptr;
        while ((taskbar = FindWindowExW(nullptr, taskbar, className, nullptr))) {
            if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) ==
                monitor) {
                return taskbar;
            }
        }
    }

    return nullptr;
}

int GetMenuX(int x, int y, int width, int height) {
    MenuPosition position = g_settings.menuPosition;
    if (position == MenuPosition::unchanged || width <= 0 || height <= 0 ||
        !IsStartAllBackActive()) {
        return x;
    }

    // No monitor means that the menu is being moved out of the screen.
    RECT menuRect{x, y, x + width, y + height};
    HMONITOR monitor = MonitorFromRect(&menuRect, MONITOR_DEFAULTTONULL);
    MONITORINFO monitorInfo{.cbSize = sizeof(monitorInfo)};
    if (!monitor || !GetMonitorInfoW(monitor, &monitorInfo)) {
        return x;
    }

    int newX;
    if (position == MenuPosition::screen) {
        newX = (monitorInfo.rcMonitor.left + monitorInfo.rcMonitor.right -
                width) /
               2;
    } else {
        // With a vertical taskbar, the menu can't be above the button.
        HWND taskbar = FindTaskbar(monitor);
        RECT taskbarRect;
        if (!taskbar || !GetWindowRect(taskbar, &taskbarRect) ||
            taskbarRect.right - taskbarRect.left <
                taskbarRect.bottom - taskbarRect.top) {
            return x;
        }

        HWND button = FindWindowExW(taskbar, nullptr, L"Start", nullptr);
        RECT buttonRect;
        if (!button || !IsWindowVisible(button) ||
            !GetWindowRect(button, &buttonRect) || IsRectEmpty(&buttonRect)) {
            return x;
        }

        newX = position == MenuPosition::buttonLeft
                   ? buttonRect.left
                   : (buttonRect.left + buttonRect.right - width) / 2;
    }

    newX = std::min(newX, (int)monitorInfo.rcWork.right - width);
    newX = std::max(newX, (int)monitorInfo.rcWork.left);
    return newX;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;
BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int x,
                              int y,
                              int cx,
                              int cy,
                              UINT flags) {
    if (!(flags & SWP_NOMOVE) && IsStart11Menu(hWnd)) {
        int width = cx;
        int height = cy;
        RECT rect;
        if ((flags & SWP_NOSIZE) && GetWindowRect(hWnd, &rect)) {
            width = rect.right - rect.left;
            height = rect.bottom - rect.top;
        }

        int newX = GetMenuX(x, y, width, height);
        if (newX != x) {
            Wh_Log(L"SetWindowPos: x %d -> %d, width %d", x, newX, width);
            x = newX;
        }
    }

    return SetWindowPos_Original(hWnd, hWndInsertAfter, x, y, cx, cy, flags);
}

using MoveWindow_t = decltype(&MoveWindow);
MoveWindow_t MoveWindow_Original;
BOOL WINAPI
MoveWindow_Hook(HWND hWnd, int x, int y, int width, int height, BOOL repaint) {
    if (IsStart11Menu(hWnd)) {
        int newX = GetMenuX(x, y, width, height);
        if (newX != x) {
            Wh_Log(L"MoveWindow: x %d -> %d, width %d", x, newX, width);
            x = newX;
        }
    }

    return MoveWindow_Original(hWnd, x, y, width, height, repaint);
}

////////////////////////////////////////////////////////////////////////////////

void LoadSettings() {
    g_settings.blockSearchButton = Wh_GetIntSetting(L"blockSearchButton");

    WindhawkUtils::StringSetting position =
        WindhawkUtils::StringSetting::make(L"menuPosition");
    if (wcscmp(position, L"buttonLeft") == 0) {
        g_settings.menuPosition = MenuPosition::buttonLeft;
    } else if (wcscmp(position, L"screen") == 0) {
        g_settings.menuPosition = MenuPosition::screen;
    } else if (wcscmp(position, L"default") == 0) {
        g_settings.menuPosition = MenuPosition::unchanged;
    } else {
        g_settings.menuPosition = MenuPosition::button;
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    // The functions of advapi32.dll only jump to the ones of kernelbase.dll.
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto regSetValueExA =
        (RegSetValueExA_t)GetProcAddress(kernelBase, "RegSetValueExA");
    auto regQueryValueExA =
        (RegQueryValueExA_t)GetProcAddress(kernelBase, "RegQueryValueExA");
    if (!regSetValueExA || !regQueryValueExA) {
        Wh_Log(L"The registry functions weren't found");
        return FALSE;
    }

    return WindhawkUtils::SetFunctionHook(regSetValueExA, RegSetValueExA_Hook,
                                          &RegSetValueExA_Original) &&
           WindhawkUtils::SetFunctionHook(regQueryValueExA,
                                          RegQueryValueExA_Hook,
                                          &RegQueryValueExA_Original) &&
           WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                          &SetWindowPos_Original) &&
           WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook,
                                          &MoveWindow_Original);
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
}
