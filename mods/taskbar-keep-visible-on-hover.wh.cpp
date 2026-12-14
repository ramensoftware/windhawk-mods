// ==WindhawkMod==
// @id              taskbar-keep-visible-on-hover
// @name            Taskbar auto-hide: stay up after closing Start
// @description     Keeps the auto-hidden taskbar shown when you close Start or Search while the pointer is over it, instead of hiding it and showing it again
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
# Taskbar auto-hide: stay up after closing Start

With *Automatically hide the taskbar* turned on, closing Start or Search while
the pointer is over the taskbar makes the taskbar hide and then show again right
away, because the pointer is still over it. This mod keeps the taskbar shown in
that case. It hides as usual once the pointer leaves it.

In the GIF, the first two times Search is closed, the taskbar hides and
reappears because the pointer is still over it. With the mod enabled, it stays
visible.

![Demonstration](https://i.imgur.com/MvI2jXz.gif)

[Watch the full-quality video](https://files.catbox.moe/4c9dkq.mp4)

The mod works on the taskbars of all monitors. It requires Windows 11 with
taskbar auto-hide turned on.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <atomic>
#include <vector>

std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_unloading;

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

void* QueryViaVtable(void* object, void* vtable) {
    void* ptr = object;
    while (*(void**)ptr != vtable) {
        ptr = (void**)ptr + 1;
    }
    return ptr;
}

// After touch or pen input, Windows hides the cursor and GetCursorPos keeps
// returning the last touch point. The taskbar ignores the cursor position in
// that state, so the mod does too.
bool IsCursorSuppressed() {
    CURSORINFO cursorInfo = {.cbSize = sizeof(cursorInfo)};
    return GetCursorInfo(&cursorInfo) && !(cursorInfo.flags & CURSOR_SHOWING);
}

bool IsPointerOverWindow(HWND hWnd) {
    POINT pt;
    RECT rect;
    return IsWindowVisible(hWnd) && !IsCursorSuppressed() &&
           GetCursorPos(&pt) && GetWindowRect(hWnd, &rect) &&
           PtInRect(&rect, pt);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

// From ViewCoordinator::HandleIsPointerOverTaskbarFrameChanged.
constexpr int kReasonIsPointerOverTaskbarFrameChanged = 7;

constexpr UINT kPointerLeaveCheckIntervalMs = 100;

using ViewCoordinator_UpdateIsExpanded_t = void(WINAPI*)(void* pThis,
                                                         HWND hMMTaskbarWnd,
                                                         int reason);
ViewCoordinator_UpdateIsExpanded_t ViewCoordinator_UpdateIsExpanded_Original;

struct KeptTaskbar {
    HWND hWnd;
    void* viewCoordinator;
};

// Taskbars kept expanded by the mod. Used only on the taskbar thread, which
// also owns the timer.
std::vector<KeptTaskbar> g_keptTaskbars;
UINT_PTR g_pointerLeaveTimer;

void UpdateIsExpandedForTaskbars(const std::vector<KeptTaskbar>& taskbars) {
    for (const auto& taskbar : taskbars) {
        if (IsWindow(taskbar.hWnd)) {
            ViewCoordinator_UpdateIsExpanded_Original(
                taskbar.viewCoordinator, taskbar.hWnd,
                kReasonIsPointerOverTaskbarFrameChanged);
        }
    }
}

// The taskbar re-evaluates its state when the pointer leaves it only if it saw
// the pointer enter it, which it doesn't when it was shown under a pointer that
// didn't move, for example for Start. The timer makes sure that a kept taskbar
// hides once the pointer leaves it.
void CALLBACK PointerLeaveTimerProc(HWND hWnd,
                                    UINT uMsg,
                                    UINT_PTR idEvent,
                                    DWORD dwTime) {
    std::vector<KeptTaskbar> leftTaskbars;
    std::erase_if(g_keptTaskbars, [&leftTaskbars](const KeptTaskbar& taskbar) {
        if (IsWindow(taskbar.hWnd) && IsPointerOverWindow(taskbar.hWnd)) {
            return false;
        }
        leftTaskbars.push_back(taskbar);
        return true;
    });

    if (g_keptTaskbars.empty()) {
        KillTimer(nullptr, g_pointerLeaveTimer);
        g_pointerLeaveTimer = 0;
    }

    for (const auto& taskbar : leftTaskbars) {
        Wh_Log(L"Pointer left taskbar %08X", (DWORD)(ULONG_PTR)taskbar.hWnd);
    }

    UpdateIsExpandedForTaskbars(leftTaskbars);
}

bool KeepTaskbarExpanded(void* viewCoordinator, HWND hMMTaskbarWnd) {
    if (!g_pointerLeaveTimer) {
        g_pointerLeaveTimer = SetTimer(nullptr, 0, kPointerLeaveCheckIntervalMs,
                                       PointerLeaveTimerProc);
        if (!g_pointerLeaveTimer) {
            Wh_Log(L"SetTimer failed: %u", GetLastError());
            return false;
        }
    }

    for (auto& taskbar : g_keptTaskbars) {
        if (taskbar.hWnd == hMMTaskbarWnd) {
            taskbar.viewCoordinator = viewCoordinator;
            return true;
        }
    }

    Wh_Log(L"Keeping taskbar %08X expanded while the pointer is over it",
           (DWORD)(ULONG_PTR)hMMTaskbarWnd);

    g_keptTaskbars.push_back({hMMTaskbarWnd, viewCoordinator});
    return true;
}

void StopKeepingTaskbarsExpanded() {
    if (g_pointerLeaveTimer) {
        KillTimer(nullptr, g_pointerLeaveTimer);
        g_pointerLeaveTimer = 0;
    }

    std::vector<KeptTaskbar> keptTaskbars;
    keptTaskbars.swap(g_keptTaskbars);
    UpdateIsExpandedForTaskbars(keptTaskbars);
}

using ViewCoordinator_ShouldTaskbarBeExpanded_t =
    bool(WINAPI*)(void* pThis, HWND hMMTaskbarWnd, bool expanded);
ViewCoordinator_ShouldTaskbarBeExpanded_t
    ViewCoordinator_ShouldTaskbarBeExpanded_Original;
bool WINAPI ViewCoordinator_ShouldTaskbarBeExpanded_Hook(void* pThis,
                                                         HWND hMMTaskbarWnd,
                                                         bool expanded) {
    bool result = ViewCoordinator_ShouldTaskbarBeExpanded_Original(
        pThis, hMMTaskbarWnd, expanded);

    // `expanded` is the taskbar's current state. Only keep a shown taskbar up,
    // never show a hidden one.
    if (result || !expanded || g_unloading ||
        !ViewCoordinator_UpdateIsExpanded_Original ||
        !IsPointerOverWindow(hMMTaskbarWnd)) {
        return result;
    }

    return KeepTaskbarExpanded(pThis, hMMTaskbarWnd);
}

using TrayUI__SetAutoHideTimer_t = void(WINAPI*)(void* pThis);
TrayUI__SetAutoHideTimer_t TrayUI__SetAutoHideTimer_Original;

// Primary taskbar. Closing Start calls it without checking the pointer.
using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!g_unloading && hTaskbarWnd && IsPointerOverWindow(hTaskbarWnd)) {
        Wh_Log(L"Pointer is over taskbar %08X, setting the hide timer",
               (DWORD)(ULONG_PTR)hTaskbarWnd);
        // The timer hides the taskbar once the pointer leaves it. With the XAML
        // auto-hide, it lets the taskbar view decide, see
        // ViewCoordinator_ShouldTaskbarBeExpanded_Hook.
        TrayUI__SetAutoHideTimer_Original(pThis);
        return;
    }

    TrayUI__Hide_Original(pThis);
}

void* CSecondaryTray_vftable_ISecondaryTray;

using CSecondaryTray_GetTrayWindow_t = HWND(WINAPI*)(void* pThis);
CSecondaryTray_GetTrayWindow_t CSecondaryTray_GetTrayWindow_Original;

// Secondary taskbars. With `immediately` false, it sets the hide timer, which
// works as for the primary taskbar.
using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool immediately);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool immediately) {
    if (immediately && !g_unloading) {
        HWND hWnd = CSecondaryTray_GetTrayWindow_Original(
            QueryViaVtable(pThis, CSecondaryTray_vftable_ISecondaryTray));
        if (IsPointerOverWindow(hWnd)) {
            Wh_Log(L"Pointer is over taskbar %08X, setting the hide timer",
                   (DWORD)(ULONG_PTR)hWnd);
            immediately = false;
        }
    }

    CSecondaryTray__AutoHide_Original(pThis, immediately);
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::ViewCoordinator::ShouldTaskbarBeExpanded(unsigned __int64,bool))"},
            &ViewCoordinator_ShouldTaskbarBeExpanded_Original,
            ViewCoordinator_ShouldTaskbarBeExpanded_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason))"},
            &ViewCoordinator_UpdateIsExpanded_Original,
            nullptr,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed for the taskbar view module");
        return false;
    }

    return true;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: void __cdecl TrayUI::_SetAutoHideTimer(void))"},
            &TrayUI__SetAutoHideTimer_Original,
        },
        {
            {LR"(public: void __cdecl TrayUI::_Hide(void))"},
            &TrayUI__Hide_Original,
            TrayUI__Hide_Hook,
        },
        {
            {LR"(const CSecondaryTray::`vftable'{for `ISecondaryTray'})"},
            &CSecondaryTray_vftable_ISecondaryTray,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CSecondaryTray::GetTrayWindow(void))"},
            &CSecondaryTray_GetTrayWindow_Original,
        },
        {
            {LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
            &CSecondaryTray__AutoHide_Original,
            CSecondaryTray__AutoHide_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed for taskbar.dll");
        return false;
    }

    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module) {
    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Taskbar view module loaded");

        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfTaskbarView(module);
    }

    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    // The module might have loaded after the check in Wh_ModInit, but before
    // the LoadLibraryExW hook took effect.
    if (!g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            HandleLoadedModuleIfTaskbarView(taskbarViewModule);
        }
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    // The timer can only be killed on its thread. The kept taskbars are then
    // updated without the mod, so that none of them stays expanded for good.
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd, [](void*) { StopKeepingTaskbarsExpanded(); }, nullptr);
    }
}
