// ==WindhawkMod==
// @id              taskbar-keep-visible-on-hover
// @name            Keep auto-hidden taskbar visible on hover
// @description     Keep an expanded Windows 11 taskbar visible while the pointer is over it.
// @version         0.2
// @author          MightyPotato22
// @github          https://github.com/MightyPotato22
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// GPL-3.0-or-later. Portions based on Taskbar auto-hide per monitor and
// Taskbar auto-hide when maximized by m417z (GPL-3.0).

// ==WindhawkModReadme==
/*
# Keep auto-hidden taskbar visible on hover

## A must for Auto-Hide Taskbar mods

Keep your taskbar visible while your pointer is over it, including when you
close the Start menu with the Windows key. This avoids the distracting hide and
immediate reopen animation. Move the pointer away and the taskbar can auto-hide
normally.

You can see the first two times, the taskbar closes with the windows search and then reappears right after, because the cursor is still hovering on it. When enabled the taskbar checks if it is being hovered, and then doesn't close.

![Taskbar keeper demonstration](https://i.imgur.com/MvI2jXz.gif)

[Watch the full-quality video](https://files.catbox.moe/4c9dkq.mp4)

Requires Windows 11 and taskbar auto-hide. The hide-request workaround targets
the primary taskbar.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <atomic>

using ShouldExpand = bool (WINAPI*)(void*, HWND, bool);
ShouldExpand originalShouldExpand;
std::atomic<bool> hooked{false};

bool WINAPI ShouldExpandHook(void* self, HWND window, bool expanded) {
    bool result = originalShouldExpand(self, window, expanded);
    if (result || !IsWindow(window) || !IsWindowVisible(window) || IsIconic(window)) {
        return result;
    }
    POINT point;
    RECT rect;
    if (GetCursorPos(&point) && GetWindowRect(window, &rect) &&
        PtInRect(&rect, point)) {
        return true;
    }
    return result;
}

bool HookView(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {{
        {LR"(public: bool __cdecl winrt::Taskbar::implementation::ViewCoordinator::ShouldTaskbarBeExpanded(unsigned __int64,bool))"},
        &originalShouldExpand, ShouldExpandHook
    }};
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

// Defer the legacy shell hide while the pointer is over the primary taskbar.
// Timer 2 is the shell's own hide timer; rearming it lets the shell retry
// after the pointer leaves without permanently pinning the taskbar open.
HWND FindCurrentProcessTaskbar() {
    HWND found = nullptr;
    EnumWindows([](HWND window, LPARAM param) -> BOOL {
        DWORD processId = 0;
        WCHAR className[32];
        if (GetWindowThreadProcessId(window, &processId) &&
            processId == GetCurrentProcessId() &&
            GetClassNameW(window, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_TrayWnd") == 0) {
            *reinterpret_cast<HWND*>(param) = window;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&found));
    return found;
}

constexpr UINT_PTR kTrayUITimerHide = 2;
using HideTaskbar = void (WINAPI*)(void*);
HideTaskbar originalHideTaskbar;
void WINAPI HideTaskbarHook(void* self) {
    HWND taskbar = FindCurrentProcessTaskbar();
    POINT point;
    RECT rect;
    if (taskbar && IsWindowVisible(taskbar) && GetCursorPos(&point) &&
        GetWindowRect(taskbar, &rect) && PtInRect(&rect, point)) {
        SetTimer(taskbar, kTrayUITimerHide, 200, nullptr);
        return;
    }
    originalHideTaskbar(self);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t originalLoadLibraryExW;
HMODULE WINAPI LoadLibraryExWHook(LPCWSTR path, HANDLE file, DWORD flags) {
    HMODULE result = originalLoadLibraryExW(path, file, flags);
    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (result && view == result && !hooked.exchange(true)) {
        if (HookView(view)) Wh_ApplyHookOperations();
        else hooked = false;
    }
    return result;
}

BOOL Wh_ModInit() {
    HMODULE taskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbar) return FALSE;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {{
        {LR"(public: void __cdecl TrayUI::_Hide(void))"},
        &originalHideTaskbar, HideTaskbarHook
    }};
    if (!WindhawkUtils::HookSymbols(taskbar, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) return FALSE;
    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (view) {
        if (!HookView(view)) return FALSE;
        hooked = true;
    }
    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    auto loadLibrary = reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kernel, "LoadLibraryExW"));
    return loadLibrary && WindhawkUtils::Wh_SetFunctionHookT(loadLibrary, LoadLibraryExWHook, &originalLoadLibraryExW);
}

