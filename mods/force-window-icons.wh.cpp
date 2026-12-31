// ==WindhawkMod==
// @id              force-window-icons
// @name            Force Window Icons
// @description     Forces selected applications to use their executable's main icon for all their windows.
// @version         1.0
// @author          ferrys
// @github          https://github.com/atferrys
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Force Window Icons
Forces selected applications to use their executable's main icon for all their windows, useful for replacing Qt app icons, or to show the correct "Never combine" taskbar icons for applications that ignore your redirected resources.

Force Window Icons **DOES NOT** change the icons by itself, the icon replacement must be done with other mods like [Resource Redirect](https://windhawk.net/mods/icon-resource-redirect) or [UWP Assets Redirect](https://windhawk.net/mods/uwp-assets-redirect) (for traditional Win32 programs, and UWP apps, respectively).

To restore the original window icons after disabling the mod, you must restart your target applications or reopen their windows.

# How to
Force Window Icons does not target any application by default, you will need to target them by doing this:
 1. Go to the **Advanced** tab here in the Windhawk mod page.
 2. Add executable names or full paths to the **Custom process inclusion list** (for example, `chrome.exe` or `C:\Program Files\MyApp\Application.exe`).
 3. Save the settings.

# Example: Before and After
Here's an example with some applications that usually ignore redirected icons for their windows:

### Before
![Before example with the Never combine taskbar option](https://raw.githubusercontent.com/atferrys/force-window-icons/main/docs/example-before.png)

### After
![After example with the Never combine taskbar option](https://raw.githubusercontent.com/atferrys/force-window-icons/main/docs/example-after.png)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <atomic>
#include <string>

#ifdef _WIN64
using SetClassLongPtrRet_t = ULONG_PTR;
using SetClassLongPtrVal_t = LONG_PTR;
#else
using SetClassLongPtrRet_t = DWORD;
using SetClassLongPtrVal_t = LONG;
#endif

INIT_ONCE g_iconsInitOnce = INIT_ONCE_STATIC_INIT;
std::atomic<HICON> g_mainIconBig = nullptr;
std::atomic<HICON> g_mainIconSmall = nullptr;

decltype(&SendMessageW) SendMessageW_Original = nullptr;
decltype(&SendMessageA) SendMessageA_Original = nullptr;
decltype(&SendMessageTimeoutW) SendMessageTimeoutW_Original = nullptr;
decltype(&SendMessageTimeoutA) SendMessageTimeoutA_Original = nullptr;
decltype(&SendMessageCallbackW) SendMessageCallbackW_Original = nullptr;
decltype(&SendMessageCallbackA) SendMessageCallbackA_Original = nullptr;
decltype(&PostMessageW) PostMessageW_Original = nullptr;
decltype(&PostMessageA) PostMessageA_Original = nullptr;
decltype(&SendNotifyMessageW) SendNotifyMessageW_Original = nullptr;
decltype(&SendNotifyMessageA) SendNotifyMessageA_Original = nullptr;
decltype(&SetClassLongPtrW) SetClassLongPtrW_Original = nullptr;
decltype(&SetClassLongPtrA) SetClassLongPtrA_Original = nullptr;
decltype(&CreateWindowExW) CreateWindowExW_Original = nullptr;
decltype(&CreateWindowExA) CreateWindowExA_Original = nullptr;
decltype(&DestroyIcon) DestroyIcon_Original = nullptr;

std::wstring GetCurrentExecutablePath() {

    std::wstring path(32768, L'\0');

    DWORD len = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    path.resize(len);

    return path;

}

HICON LoadExecutableIcon(const std::wstring& exePath, int width, int height) {

    HICON icon = nullptr;
    UINT iconId = 0;

    UINT count = PrivateExtractIconsW(exePath.c_str(), 0, width, height, &icon, &iconId, 1, LR_DEFAULTCOLOR);

    if (count == 0 || count == 0xFFFFFFFF || !icon) {
        Wh_Log(L"PrivateExtractIconsW failed for %s (%dx%d, result=%u)",
               exePath.c_str(), width, height, count);
        return nullptr;
    }

    return icon;

}

BOOL CALLBACK InitIconsCallback(PINIT_ONCE, PVOID, PVOID*) {

    std::wstring exePath = GetCurrentExecutablePath();

    if (exePath.empty()) {
        Wh_Log(L"Failed to determine current executable path");
        return TRUE;
    }

    HICON iconBig = LoadExecutableIcon(exePath, GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON));
    HICON iconSmall = LoadExecutableIcon(exePath, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON));

    g_mainIconBig.store(iconBig, std::memory_order_release);
    g_mainIconSmall.store(iconSmall, std::memory_order_release);

    if (iconBig || iconSmall) {
        Wh_Log(L"Loaded main executable icons: %s", exePath.c_str());
    }

    return TRUE;

}

void EnsureIconsLoaded() {
    InitOnceExecuteOnce(&g_iconsInitOnce, InitIconsCallback, nullptr, nullptr);
}

bool IsCurrentProcessWindow(HWND hwnd) {

    if (!hwnd) {
        return false;
    }

    DWORD pid = 0;
    return GetWindowThreadProcessId(hwnd, &pid) != 0 && pid == GetCurrentProcessId();

}

HICON GetReplacementIcon(WPARAM iconType) {
    switch (iconType) {
        case ICON_BIG:
            return g_mainIconBig.load();
        case ICON_SMALL:
            return g_mainIconSmall.load();
        default:
            return nullptr;
    }
}

LPARAM OverrideSetIconParam(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {

    if (message == WM_SETICON && IsCurrentProcessWindow(hwnd)) {

        EnsureIconsLoaded();

        if (HICON icon = GetReplacementIcon(wParam)) {
            return reinterpret_cast<LPARAM>(icon);
        }

    }

    return lParam;

}

SetClassLongPtrVal_t OverrideClassIconParam(HWND hwnd, int index, SetClassLongPtrVal_t newValue) {

    if ((index == GCLP_HICON || index == GCLP_HICONSM) && IsCurrentProcessWindow(hwnd)) {

        EnsureIconsLoaded();

        HICON icon = index == GCLP_HICON
                ? g_mainIconBig.load()
                : g_mainIconSmall.load();

        if (icon) {
            return reinterpret_cast<SetClassLongPtrVal_t>(icon);
        }

    }

    return newValue;

}

void SendSetIconMessage(HWND hwnd, WPARAM iconType, HICON icon, bool crossThread) {

    if (!icon) {
        return;
    }

    const auto lParam = reinterpret_cast<LPARAM>(icon);

    if (crossThread) {
        SendMessageTimeoutW_Original(hwnd, WM_SETICON, iconType, lParam, SMTO_ABORTIFHUNG, 500, nullptr);
    } else {
        SendMessageW_Original(hwnd, WM_SETICON, iconType, lParam);
    }

}

void ApplyIconsToWindow(HWND hwnd, bool crossThread) {

    if (!IsCurrentProcessWindow(hwnd) || (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CHILD)) {
        return;
    }

    EnsureIconsLoaded();

    HICON iconBig = g_mainIconBig.load();
    HICON iconSmall = g_mainIconSmall.load();

    if (!iconBig && !iconSmall) {
        return;
    }

    if (iconBig) {
        SetClassLongPtrW_Original(hwnd, GCLP_HICON, reinterpret_cast<SetClassLongPtrVal_t>(iconBig));
    }

    if (iconSmall) {
        SetClassLongPtrW_Original(hwnd, GCLP_HICONSM, reinterpret_cast<SetClassLongPtrVal_t>(iconSmall));
    }

    SendSetIconMessage(hwnd, ICON_BIG, iconBig, crossThread);
    SendSetIconMessage(hwnd, ICON_SMALL, iconSmall, crossThread);

}

BOOL CALLBACK EnumExistingWindowsProc(HWND hwnd, LPARAM) {
    ApplyIconsToWindow(hwnd, true);
    return TRUE;
}

LRESULT WINAPI SendMessageW_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageW_Original(hwnd, message, wParam, lParam);
}

LRESULT WINAPI SendMessageA_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageA_Original(hwnd, message, wParam, lParam);
}

LRESULT WINAPI SendMessageTimeoutW_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, UINT flags, UINT timeout, PDWORD_PTR result) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageTimeoutW_Original(hwnd, message, wParam, lParam, flags, timeout, result);
}

LRESULT WINAPI SendMessageTimeoutA_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, UINT flags, UINT timeout, PDWORD_PTR result) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageTimeoutA_Original(hwnd, message, wParam, lParam, flags, timeout, result);
}

BOOL WINAPI SendMessageCallbackW_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, SENDASYNCPROC callback, ULONG_PTR data) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageCallbackW_Original(hwnd, message, wParam, lParam, callback, data);
}

BOOL WINAPI SendMessageCallbackA_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, SENDASYNCPROC callback, ULONG_PTR data) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendMessageCallbackA_Original(hwnd, message, wParam, lParam, callback, data);
}

BOOL WINAPI PostMessageW_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return PostMessageW_Original(hwnd, message, wParam, lParam);
}

BOOL WINAPI PostMessageA_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return PostMessageA_Original(hwnd, message, wParam, lParam);
}

BOOL WINAPI SendNotifyMessageW_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendNotifyMessageW_Original(hwnd, message, wParam, lParam);
}

BOOL WINAPI SendNotifyMessageA_Hook(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    lParam = OverrideSetIconParam(hwnd, message, wParam, lParam);
    return SendNotifyMessageA_Original(hwnd, message, wParam, lParam);
}

SetClassLongPtrRet_t WINAPI SetClassLongPtrW_Hook(HWND hwnd, int index, SetClassLongPtrVal_t newValue) {
    newValue = OverrideClassIconParam(hwnd, index, newValue);
    return SetClassLongPtrW_Original(hwnd, index, newValue);
}

SetClassLongPtrRet_t WINAPI SetClassLongPtrA_Hook(HWND hwnd, int index, SetClassLongPtrVal_t newValue) {
    newValue = OverrideClassIconParam(hwnd, index, newValue);
    return SetClassLongPtrA_Original(hwnd, index, newValue);
}

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID parameter) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu, instance, parameter);
    if (hwnd) {
        ApplyIconsToWindow(hwnd, false);
    }
    return hwnd;
}

HWND WINAPI CreateWindowExA_Hook(DWORD exStyle, LPCSTR className, LPCSTR windowName, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID parameter) {
    HWND hwnd = CreateWindowExA_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu, instance, parameter);
    if (hwnd) {
        ApplyIconsToWindow(hwnd, false);
    }
    return hwnd;
}

BOOL WINAPI DestroyIcon_Hook(HICON icon) {

    // The cached icons are shared by all windows and classes of the process.
    // The app may get them back from WM_SETICON / SetClassLongPtr and try to free them as "its old icon".
    HICON iconBig = g_mainIconBig.load();
    HICON iconSmall = g_mainIconSmall.load();

    if (icon && (icon == iconBig || icon == iconSmall)) {
        return TRUE;
    }

    return DestroyIcon_Original(icon);

}

BOOL Wh_ModInit() {

    const bool hooked =
        WindhawkUtils::SetFunctionHook(SendMessageW, SendMessageW_Hook, &SendMessageW_Original) &&
        WindhawkUtils::SetFunctionHook(SendMessageA, SendMessageA_Hook, &SendMessageA_Original) &&
        WindhawkUtils::SetFunctionHook(SendMessageTimeoutW, SendMessageTimeoutW_Hook, &SendMessageTimeoutW_Original) &&
        WindhawkUtils::SetFunctionHook(SendMessageTimeoutA, SendMessageTimeoutA_Hook, &SendMessageTimeoutA_Original) &&
        WindhawkUtils::SetFunctionHook(SendMessageCallbackW, SendMessageCallbackW_Hook, &SendMessageCallbackW_Original) &&
        WindhawkUtils::SetFunctionHook(SendMessageCallbackA, SendMessageCallbackA_Hook, &SendMessageCallbackA_Original) &&
        WindhawkUtils::SetFunctionHook(PostMessageW, PostMessageW_Hook, &PostMessageW_Original) &&
        WindhawkUtils::SetFunctionHook(PostMessageA, PostMessageA_Hook, &PostMessageA_Original) &&
        WindhawkUtils::SetFunctionHook(SendNotifyMessageW, SendNotifyMessageW_Hook, &SendNotifyMessageW_Original) &&
        WindhawkUtils::SetFunctionHook(SendNotifyMessageA, SendNotifyMessageA_Hook, &SendNotifyMessageA_Original) &&
        WindhawkUtils::SetFunctionHook(SetClassLongPtrW, SetClassLongPtrW_Hook, &SetClassLongPtrW_Original) &&
        WindhawkUtils::SetFunctionHook(SetClassLongPtrA, SetClassLongPtrA_Hook, &SetClassLongPtrA_Original) &&
        WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original) &&
        WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &CreateWindowExA_Original) &&
        WindhawkUtils::SetFunctionHook(DestroyIcon, DestroyIcon_Hook, &DestroyIcon_Original);

    if (!hooked) {
        Wh_Log(L"Failed to hook the required functions");
        return FALSE;
    }

    return TRUE;

}

void Wh_ModAfterInit() {
    EnumWindows(EnumExistingWindowsProc, 0);
}

void Wh_ModUninit() {

    HICON iconBig = g_mainIconBig.exchange(nullptr);
    HICON iconSmall = g_mainIconSmall.exchange(nullptr);

    if (iconBig) {
        DestroyIcon(iconBig);
    }

    if (iconSmall) {
        DestroyIcon(iconSmall);
    }

}