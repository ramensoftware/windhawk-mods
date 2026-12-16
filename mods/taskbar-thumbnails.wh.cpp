// ==WindhawkMod==
// @id              taskbar-thumbnails
// @name            Disable Taskbar Thumbnails
// @description     Disable taskbar thumbnail and virtual desktop switcher hover flyouts, or replace thumbnails with a list
// @version         1.2.1
// @author          m417z
// @github          https://github.com/m417z
// @twitter         https://twitter.com/m417z
// @homepage        https://m417z.com/
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# Disable Taskbar Thumbnails

Disable taskbar thumbnails on hover, or replace them with a list.

Only Windows 10 64-bit and Windows 11 are supported. For older Windows versions
check out [7+ Taskbar Tweaker](https://tweaker.ramensoftware.com/).

![Demonstration](https://i.imgur.com/62DSgxs.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mode: disabled
  $name: Preview on hover or click
  $options:
  - disabled: Disable on hover, thumbnails on click
  - listOnClick: Disable on hover, list on click
  - list: List
  - thumbnails: Thumbnails
- noVirtualDesktopSwitcherHover: false
  $name: Disable virtual desktop switcher on hover
  $description: >-
    Disables the virtual desktop switcher flyout that appears when hovering
    over the Task View button on the taskbar. Only works on Windows 11 with
    the new taskbar.
- noTooltips: false
  $name: Disable tooltips on hover
  $description: >-
    Only works for classic thumbnail previews, not for the new Windows 11
    implementation of thumbnail previews.
- oldTaskbarOnWin11: false
  $name: Customize the old taskbar on Windows 11
  $description: >-
    Enable this option to customize the old taskbar on Windows 11 (if using
    ExplorerPatcher or a similar tool).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <psapi.h>

#include <atomic>

enum class Mode {
    disabled,
    listOnClick,
    list,
    thumbnails,
};

struct {
    Mode mode;
    bool noVirtualDesktopSwitcherHover;
    bool noTooltips;
    bool oldTaskbarOnWin11;
} g_settings;

enum class WinVersion {
    Unsupported,
    Win10,
    Win11,
};

WinVersion g_winVersion;

std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_initialized;
std::atomic<bool> g_explorerPatcherInitialized;

std::atomic<DWORD> g_showTaskListButtonHoverFlyoutThreadId;
bool g_inTransitionToFlyoutVisibleStickyState;

struct HoverFlyoutWindowState {
    HWND hWnd = nullptr;
    int pendingCmdShow = SW_HIDE;
    BOOL pendingEnable = FALSE;
};

HoverFlyoutWindowState g_hoverFlyoutWindow;

using GetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, PDWORD pdwBand);
GetWindowBand_t pGetWindowBand;

// Detects the virtual desktop switcher flyout shown when hovering over the Task
// View button on the taskbar.
bool IsVirtualDesktopSwitcherHoverWindow(HWND hWnd) {
    // Must be in the current process (explorer.exe).
    DWORD dwProcessId = 0;
    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, &dwProcessId);
    if (!dwThreadId || dwProcessId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"XamlExplorerHostIslandWindow") != 0) {
        return false;
    }

    // The Alt+Tab window uses band ZBID_SYSTEM_TOOLS, the Win+Tab window uses
    // band ZBID_IMMERSIVE_APPCHROME, the virtual desktop switcher uses band
    // ZBID_IMMERSIVE_EDGY.
    constexpr DWORD ZBID_IMMERSIVE_EDGY = 7;

    DWORD band = 0;
    if (!pGetWindowBand || !pGetWindowBand(hWnd, &band) ||
        band != ZBID_IMMERSIVE_EDGY) {
        return false;
    }

    // Check thread description for "MultitaskingView".
    HANDLE hThread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, dwThreadId);
    if (!hThread) {
        return false;
    }

    bool isMultitaskingView = false;
    PWSTR description = nullptr;
    if (SUCCEEDED(GetThreadDescription(hThread, &description)) && description) {
        isMultitaskingView = wcscmp(description, L"MultitaskingView") == 0;
        LocalFree(description);
    }

    CloseHandle(hThread);
    return isMultitaskingView;
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original;
BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (g_settings.noVirtualDesktopSwitcherHover && nCmdShow != SW_HIDE &&
        IsVirtualDesktopSwitcherHoverWindow(hWnd)) {
        Wh_Log(L"> %08X - %d (virtual desktop switcher)",
               (DWORD)(DWORD_PTR)hWnd, nCmdShow);
        return TRUE;
    }

    if (g_showTaskListButtonHoverFlyoutThreadId == GetCurrentThreadId() &&
        !g_inTransitionToFlyoutVisibleStickyState) {
        Wh_Log(L"> %08X - %d", (DWORD)(DWORD_PTR)hWnd, nCmdShow);

        if (nCmdShow != SW_HIDE) {
            if (hWnd != g_hoverFlyoutWindow.hWnd) {
                g_hoverFlyoutWindow = {.hWnd = hWnd};
            }

            g_hoverFlyoutWindow.pendingCmdShow = nCmdShow;

            return TRUE;
        } else if (hWnd == g_hoverFlyoutWindow.hWnd) {
            g_hoverFlyoutWindow.pendingCmdShow = SW_HIDE;
        }
    }

    return ShowWindow_Original(hWnd, nCmdShow);
}

using EnableWindow_t = decltype(&EnableWindow);
EnableWindow_t EnableWindow_Original;
BOOL WINAPI EnableWindow_Hook(HWND hWnd, BOOL bEnable) {
    if (g_showTaskListButtonHoverFlyoutThreadId == GetCurrentThreadId() &&
        !g_inTransitionToFlyoutVisibleStickyState) {
        Wh_Log(L"> %08X - %d", (DWORD)(DWORD_PTR)hWnd, bEnable);

        if (bEnable) {
            if (hWnd != g_hoverFlyoutWindow.hWnd) {
                g_hoverFlyoutWindow = {.hWnd = hWnd};
            }

            g_hoverFlyoutWindow.pendingEnable = bEnable;

            return TRUE;
        } else if (hWnd == g_hoverFlyoutWindow.hWnd) {
            g_hoverFlyoutWindow.pendingEnable = FALSE;
        }
    }

    return EnableWindow_Original(hWnd, bEnable);
}

using HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_t =
    void(WINAPI*)(void* pThis, void* param1);
HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_t
    HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original;
void WINAPI
HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Hook(void* pThis,
                                                           void* param1) {
    Wh_Log(L">");

    if (g_settings.mode != Mode::disabled &&
        g_settings.mode != Mode::listOnClick) {
        HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original(pThis,
                                                                       param1);
        return;
    }

    g_inTransitionToFlyoutVisibleStickyState = true;

    HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original(pThis,
                                                                   param1);

    g_inTransitionToFlyoutVisibleStickyState = false;

    HWND hFlyoutWnd = g_hoverFlyoutWindow.hWnd;
    if (hFlyoutWnd) {
        if (int pendingCmdShow = g_hoverFlyoutWindow.pendingCmdShow) {
            ShowWindow_Original(hFlyoutWnd, pendingCmdShow);
        }

        if (BOOL pendingEnable = g_hoverFlyoutWindow.pendingEnable) {
            EnableWindow_Original(hFlyoutWnd, pendingEnable);
        }
    }

    g_hoverFlyoutWindow = {};
}

using HoverFlyoutController_ShowTaskListButtonHoverFlyout_t =
    void(WINAPI*)(void* pThis,
                  void* param1,
                  void* param2,
                  int param3,
                  int param4,
                  bool param5);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original;
void WINAPI
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Hook(void* pThis,
                                                         void* param1,
                                                         void* param2,
                                                         int param3,
                                                         int param4,
                                                         bool param5) {
    Wh_Log(L">");

    if (g_settings.mode != Mode::disabled &&
        g_settings.mode != Mode::listOnClick) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original(
            pThis, param1, param2, param3, param4, param5);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();

    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original(
        pThis, param1, param2, param3, param4, param5);

    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

using HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_t = void(
    WINAPI*)(void* pThis, void* param1, void* param2, int param3, int param4);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original;
void WINAPI
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Hook(void* pThis,
                                                              void* param1,
                                                              void* param2,
                                                              int param3,
                                                              int param4) {
    Wh_Log(L">");

    if (g_settings.mode != Mode::disabled &&
        g_settings.mode != Mode::listOnClick) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original(
            pThis, param1, param2, param3, param4);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();

    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original(
        pThis, param1, param2, param3, param4);

    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

using HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_t =
    void(WINAPI*)(void* pThis, void* param1, void* param2, int param3);
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_t
    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original;
void WINAPI
HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Hook(void* pThis,
                                                              void* param1,
                                                              void* param2,
                                                              int param3) {
    Wh_Log(L">");

    if (g_settings.mode != Mode::disabled &&
        g_settings.mode != Mode::listOnClick) {
        HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original(
            pThis, param1, param2, param3);
        return;
    }

    g_showTaskListButtonHoverFlyoutThreadId = GetCurrentThreadId();

    HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original(
        pThis, param1, param2, param3);

    g_showTaskListButtonHoverFlyoutThreadId = 0;
}

using FlyoutFrame_CanFitAndUpdateScaleFactor_t = bool(WINAPI*)(void* pThis,
                                                               void* param1);
FlyoutFrame_CanFitAndUpdateScaleFactor_t
    FlyoutFrame_CanFitAndUpdateScaleFactor_Original;
bool WINAPI FlyoutFrame_CanFitAndUpdateScaleFactor_Hook(void* pThis,
                                                        void* param1) {
    Wh_Log(L">");

    if (g_settings.mode == Mode::list || g_settings.mode == Mode::listOnClick) {
        return false;
    }

    return FlyoutFrame_CanFitAndUpdateScaleFactor_Original(pThis, param1);
}

using CTaskListWnd__DisplayExtendedUI_t = HRESULT(WINAPI*)(void* pThis,
                                                           void* taskBtnGroup,
                                                           int param2,
                                                           DWORD flags,
                                                           int param4);
CTaskListWnd__DisplayExtendedUI_t CTaskListWnd__DisplayExtendedUI_Original;
HRESULT WINAPI CTaskListWnd__DisplayExtendedUI_Hook(void* pThis,
                                                    void* taskBtnGroup,
                                                    int param2,
                                                    DWORD flags,
                                                    int param4) {
    Wh_Log(L"> %x", flags);

    bool persistent = flags & 2;
    if (!persistent && (g_settings.mode == Mode::disabled ||
                        g_settings.mode == Mode::listOnClick)) {
        return S_OK;
    }

    HRESULT ret = CTaskListWnd__DisplayExtendedUI_Original(
        pThis, taskBtnGroup, param2, flags, param4);

    return ret;
}

using CTaskListThumbnailWnd__CanShowThumbnails_t = BOOL(WINAPI*)(void* pThis,
                                                                 void* param1,
                                                                 int param2,
                                                                 int param3);
CTaskListThumbnailWnd__CanShowThumbnails_t
    CTaskListThumbnailWnd__CanShowThumbnails_Original;
BOOL WINAPI CTaskListThumbnailWnd__CanShowThumbnails_Hook(void* pThis,
                                                          void* param1,
                                                          int param2,
                                                          int param3) {
    Wh_Log(L">");

    if (g_settings.mode == Mode::list || g_settings.mode == Mode::listOnClick) {
        return FALSE;
    }

    BOOL ret = CTaskListThumbnailWnd__CanShowThumbnails_Original(
        pThis, param1, param2, param3);

    return ret;
}

using CTaskListWnd__ShowToolTip_t = void(WINAPI*)(void* pThis, DWORD flags);
CTaskListWnd__ShowToolTip_t CTaskListWnd__ShowToolTip_Original;
void WINAPI CTaskListWnd__ShowToolTip_Hook(void* pThis, DWORD flags) {
    Wh_Log(L"> %x", flags);

    if (g_settings.noTooltips) {
        return;
    }

    CTaskListWnd__ShowToolTip_Original(pThis, flags);
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutModel::TransitionToFlyoutVisibleStickyState(struct winrt::hstring))"},
            &HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Original,
            HoverFlyoutModel_TransitionToFlyoutVisibleStickyState_Hook,
            true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind,enum winrt::WindowsUdk::UI::Shell::TaskbarFlyoutKind,bool))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Hook,
            true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
        },
        {
            // Pre-KB5132057:
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind,enum winrt::WindowsUdk::UI::Shell::TaskbarFlyoutKind))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old1_Hook,
            true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
        },
        {
            // Pre-KB5053656 (March 27, 2025):
            {LR"(private: void __cdecl winrt::Taskbar::implementation::HoverFlyoutController::ShowTaskListButtonHoverFlyout(class std::vector<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement>,class std::allocator<struct winrt::weak_ref<struct winrt::Windows::UI::Xaml::FrameworkElement> > >,struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"},
            &HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Original,
            HoverFlyoutController_ShowTaskListButtonHoverFlyout_Old2_Hook,
            true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
        },
        {
            {LR"(private: bool __cdecl winrt::Taskbar::implementation::FlyoutFrame::CanFitAndUpdateScaleFactor(struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::Foundation::IInspectable> const &))"},
            &FlyoutFrame_CanFitAndUpdateScaleFactor_Original,
            FlyoutFrame_CanFitAndUpdateScaleFactor_Hook,
            true,  // New XAML thumbnails, enabled in late Windows 11 24H2.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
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

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (g_winVersion >= WinVersion::Win11 && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

bool HookTaskbarSymbols() {
    HMODULE module;
    if (g_winVersion <= WinVersion::Win10) {
        module = GetModuleHandle(nullptr);
    } else {
        module = LoadLibraryEx(L"taskbar.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) {
            Wh_Log(L"Couldn't load taskbar.dll");
            return false;
        }
    }

    // Taskbar.dll, explorer.exe
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(protected: long __cdecl CTaskListWnd::_DisplayExtendedUI(struct ITaskBtnGroup *,int,unsigned long,int))"},
            &CTaskListWnd__DisplayExtendedUI_Original,
            CTaskListWnd__DisplayExtendedUI_Hook,
            true,  // Removed in 10.0.26100.8313.
        },
        {
            {LR"(private: int __cdecl CTaskListThumbnailWnd::_CanShowThumbnails(class CDPA<struct ITaskThumbnail,class CTContainer_PolicyUnOwned<struct ITaskThumbnail> > const *,int,int))"},
            &CTaskListThumbnailWnd__CanShowThumbnails_Original,
            CTaskListThumbnailWnd__CanShowThumbnails_Hook,
            true,  // In case it's removed in the future.
        },
        {
            {LR"(protected: void __cdecl CTaskListWnd::_ShowToolTip(enum ShowToolTipFlags))"},
            &CTaskListWnd__ShowToolTip_Original,
            CTaskListWnd__ShowToolTip_Hook,
            true,  // Removed in 10.0.26100.8313.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

WinVersion GetExplorerVersion(bool* hasWin10Taskbar) {
    *hasWin10Taskbar = false;

    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo) {
        return WinVersion::Unsupported;
    }

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD minor = LOWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD qfe = LOWORD(fixedFileInfo->dwFileVersionLS);

    Wh_Log(L"Version: %u.%u.%u.%u", major, minor, build, qfe);

    switch (major) {
        case 10:
            // explorer.exe includes the Win10 taskbar before this build.
            *hasWin10Taskbar = build < 26100 || (build == 26100 && qfe < 1301);
            if (build < 22000) {
                return WinVersion::Win10;
            } else {
                return WinVersion::Win11;
            }
            break;
    }

    return WinVersion::Unsupported;
}

struct EXPLORER_PATCHER_HOOK {
    PCSTR symbol;
    void** pOriginalFunction;
    void* hookFunction = nullptr;
    bool optional = false;

    template <typename Prototype>
    EXPLORER_PATCHER_HOOK(
        PCSTR symbol,
        Prototype** originalFunction,
        std::type_identity_t<Prototype*> hookFunction = nullptr,
        bool optional = false)
        : symbol(symbol),
          pOriginalFunction(reinterpret_cast<void**>(originalFunction)),
          hookFunction(reinterpret_cast<void*>(hookFunction)),
          optional(optional) {}
};

bool HookExplorerPatcherSymbols(HMODULE explorerPatcherModule) {
    if (g_explorerPatcherInitialized.exchange(true)) {
        return true;
    }

    if (g_winVersion >= WinVersion::Win11) {
        g_winVersion = WinVersion::Win10;
    }

    EXPLORER_PATCHER_HOOK hooks[] = {
        {R"(?_DisplayExtendedUI@CTaskListWnd@@IEAAJPEAUITaskBtnGroup@@HKH@Z)",
         &CTaskListWnd__DisplayExtendedUI_Original,
         CTaskListWnd__DisplayExtendedUI_Hook},
        {R"(?_CanShowThumbnails@CTaskListThumbnailWnd@@AEAAHPEBV?$CDPA@UITaskThumbnail@@V?$CTContainer_PolicyUnOwned@UITaskThumbnail@@@@@@HH@Z)",
         &CTaskListThumbnailWnd__CanShowThumbnails_Original,
         CTaskListThumbnailWnd__CanShowThumbnails_Hook},
        {R"(?_ShowToolTip@CTaskListWnd@@IEAAXW4ShowToolTipFlags@@@Z)",
         &CTaskListWnd__ShowToolTip_Original, CTaskListWnd__ShowToolTip_Hook},
    };

    bool succeeded = true;

    for (const auto& hook : hooks) {
        void* ptr = (void*)GetProcAddress(explorerPatcherModule, hook.symbol);
        if (!ptr) {
            Wh_Log(L"ExplorerPatcher symbol%s doesn't exist: %S",
                   hook.optional ? L" (optional)" : L"", hook.symbol);
            if (!hook.optional) {
                succeeded = false;
            }
            continue;
        }

        if (hook.hookFunction) {
            Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);
        } else {
            *hook.pOriginalFunction = ptr;
        }
    }

    if (!succeeded) {
        Wh_Log(L"HookExplorerPatcherSymbols failed");
    } else if (g_initialized) {
        Wh_ApplyHookOperations();
    }

    return succeeded;
}

bool IsExplorerPatcherModule(HMODULE module) {
    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(module, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            return false;
    }

    PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\');
    if (!moduleFileName) {
        return false;
    }

    moduleFileName++;

    if (_wcsnicmp(L"ep_taskbar.", moduleFileName, sizeof("ep_taskbar.") - 1) ==
        0) {
        Wh_Log(L"ExplorerPatcher taskbar module: %s", moduleFileName);
        return true;
    }

    return false;
}

bool HandleLoadedExplorerPatcher() {
    HMODULE hMods[1024];
    DWORD cbNeeded;
    if (EnumProcessModules(GetCurrentProcess(), hMods, sizeof(hMods),
                           &cbNeeded)) {
        for (size_t i = 0; i < cbNeeded / sizeof(HMODULE); i++) {
            if (IsExplorerPatcherModule(hMods[i])) {
                return HookExplorerPatcherSymbols(hMods[i]);
            }
        }
    }

    return true;
}

void HandleLoadedModuleIfExplorerPatcher(HMODULE module) {
    if (module && !((ULONG_PTR)module & 3) && !g_explorerPatcherInitialized) {
        if (IsExplorerPatcherModule(module)) {
            HookExplorerPatcherSymbols(module);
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
        HandleLoadedModuleIfExplorerPatcher(module);
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    }

    return module;
}

void LoadSettings() {
    PCWSTR mode = Wh_GetStringSetting(L"mode");
    g_settings.mode = Mode::disabled;
    if (wcscmp(mode, L"listOnClick") == 0) {
        g_settings.mode = Mode::listOnClick;
    } else if (wcscmp(mode, L"list") == 0) {
        g_settings.mode = Mode::list;
    } else if (wcscmp(mode, L"thumbnails") == 0) {
        g_settings.mode = Mode::thumbnails;
    }
    Wh_FreeStringSetting(mode);

    g_settings.noVirtualDesktopSwitcherHover =
        Wh_GetIntSetting(L"noVirtualDesktopSwitcherHover");

    g_settings.noTooltips = Wh_GetIntSetting(L"noTooltips");

    g_settings.oldTaskbarOnWin11 = Wh_GetIntSetting(L"oldTaskbarOnWin11");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    bool hasWin10Taskbar;
    g_winVersion = GetExplorerVersion(&hasWin10Taskbar);
    if (g_winVersion == WinVersion::Unsupported) {
        Wh_Log(L"Unsupported Windows version");
        return FALSE;
    }

    if (g_settings.oldTaskbarOnWin11) {
        if (g_winVersion >= WinVersion::Win11) {
            g_winVersion = WinVersion::Win10;
        }

        if (hasWin10Taskbar && !HookTaskbarSymbols()) {
            return FALSE;
        }
    } else if (g_winVersion >= WinVersion::Win11) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            g_taskbarViewDllLoaded = true;
            if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
                return FALSE;
            }
        } else {
            Wh_Log(L"Taskbar view module not loaded yet");
        }

        if (!HookTaskbarSymbols()) {
            return FALSE;
        }

        HMODULE win32u = GetModuleHandle(L"win32u.dll");
        if (!win32u) {
            Wh_Log(L"Failed to get win32u.dll");
            return FALSE;
        }

        WindhawkUtils::SetFunctionHook(
            (ShowWindow_t)GetProcAddress(win32u, "NtUserShowWindow"),
            ShowWindow_Hook, &ShowWindow_Original);

        WindhawkUtils::SetFunctionHook(
            (EnableWindow_t)GetProcAddress(win32u, "NtUserEnableWindow"),
            EnableWindow_Hook, &EnableWindow_Original);

        if (HMODULE user32 = GetModuleHandle(L"user32.dll")) {
            pGetWindowBand =
                (GetWindowBand_t)GetProcAddress(user32, "GetWindowBand");
        }
    } else {
        if (!HookTaskbarSymbols()) {
            return FALSE;
        }
    }

    if (!HandleLoadedExplorerPatcher()) {
        Wh_Log(L"HandleLoadedExplorerPatcher failed");
        return FALSE;
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    g_initialized = true;

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_winVersion >= WinVersion::Win11 && !g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");

                if (HookTaskbarViewDllSymbols(taskbarViewModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    // Try again in case there's a race between the previous attempt and the
    // LoadLibraryExW hook.
    if (!g_explorerPatcherInitialized) {
        HandleLoadedExplorerPatcher();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    bool prevOldTaskbarOnWin11 = g_settings.oldTaskbarOnWin11;

    LoadSettings();

    *bReload = g_settings.oldTaskbarOnWin11 != prevOldTaskbarOnWin11;

    return TRUE;
}
