// ==WindhawkMod==
// @id              taskbar-icon-lock
// @name            Taskbar Icon Lock
// @description     Locks taskbar icons in place so they can't be dragged into a new order by accident; toggle the lock from the taskbar's right-click menu
// @version         1.0.1
// @author          doctorleonardchurch
// @github          https://github.com/doctorleonardchurch
// @homepage        https://github.com/doctorleonardchurch/taskbar-icon-lock
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// @license         GPL-3.0-only
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// The drag hooks follow the "Keep File Explorer first" approach of
// "MacOS Style Dock" (GPL-3.0). The right-click menu item follows the menu
// injection of "Windows 11 Taskbar Drag and Lock" by yorii (GPL-3.0):
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-drag-lock.wh.cpp

// ==WindhawkModReadme==
/*
# Taskbar Icon Lock

Windows 11 lets you drag taskbar icons into a new order, and it's easy to do
by accident. This mod locks them in place.

![The taskbar's right-click menu with Lock taskbar icons checked](https://i.imgur.com/bVeFxvN.png)

While the lock is on, dragging a taskbar icon does nothing: the icon stays
where it is. Clicking, right-clicking, hovering for previews and dropping files
onto icons all work as usual.

## Turning the lock on and off

Right-click an empty part of the taskbar and choose **Lock taskbar icons**. A
check mark shows when the lock is on. The choice is remembered across restarts.
The lock is on when the mod is first installed.

If you'd rather never see the menu item, turn off **Show the menu item** in the
mod's settings: the icons then stay locked all the time.

To rearrange your icons, turn the lock off, drag them where you want, and turn
it back on.

## Notes

* Windows 11 only. Written for build 26300 (26H2).
* The lock is shared by every account on the PC: turning it on or off in one
  account changes it for all of them (each account picks up the change the
  next time its taskbar starts).
* If a future Windows update moves the taskbar's menu code, the menu item won't
  appear and the icons stay locked. To unlock them until the mod is updated,
  turn the mod off.
* Only reordering is locked. To also stop apps from being pinned or unpinned,
  Windows has a built-in policy: set the DWORD `NoPinningToTaskbar` to `1`
  under `HKCU\Software\Policies\Microsoft\Windows\Explorer` and sign out.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showMenuItem: true
  $name: Show the menu item
  $description: >-
    Adds "Lock taskbar icons" to the taskbar's right-click menu so you can turn
    the lock on and off. When this is off, the icons are always locked.
*/
// ==/WindhawkModSettings==

#include <windows.h>

#undef GetCurrentTime

#include <windhawk_utils.h>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/base.h>

#include <atomic>
#include <string_view>
#include <vector>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxi = winrt::Windows::UI::Xaml::Input;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

static constexpr wchar_t kMenuItemText[] = L"Lock taskbar icons";
// Names start with "Windhawk" so that other mods that add items to this menu
// (such as "Windows 11 Taskbar Drag and Lock") recognize and skip them.
static constexpr wchar_t kItemName[] = L"WindhawkTaskbarIconLockItem";
static constexpr wchar_t kSeparatorName[] = L"WindhawkTaskbarIconLockSeparator";
static constexpr wchar_t kLockedValueName[] = L"Locked";

static std::atomic<bool> g_locked = true;        // the menu toggle's state
static std::atomic<bool> g_showMenuItem = true;  // setting
static std::atomic<bool> g_menuAvailable = true;  // menu functions found
static std::atomic<bool> g_taskbarViewModuleHooked = false;

bool IsLocked() {
    // Without the menu item there's no way to unlock, so it's always locked.
    return !g_showMenuItem.load() || !g_menuAvailable.load() || g_locked.load();
}

// =============================================================================
// Blocking icon drags
// =============================================================================
//
// A drag goes through three TaskListButton methods: OnDragStartedGesture when
// the pointer has moved far enough, UpdateDrag as it moves, and
// OnDragCompletedGesture when it's released. While locked, the drag is never
// started, and the rest of that drag is swallowed too. All three run on the
// taskbar's UI thread.

static void* g_blockedButton = nullptr;  // the button whose drag was blocked

using TaskListButton_DragPoint_t = void(WINAPI*)(void* pThis, wf::Point point);
using TaskListButton_Void_t = void(WINAPI*)(void* pThis);

TaskListButton_DragPoint_t TaskListButton_OnDragStartedGesture_Original;
void WINAPI TaskListButton_OnDragStartedGesture_Hook(void* pThis,
                                                     wf::Point point) {
    // Every new drag starts from a clean state, so a drag that never got its
    // completion call can't affect later ones.
    if (IsLocked()) {
        g_blockedButton = pThis;
        return;
    }

    g_blockedButton = nullptr;
    TaskListButton_OnDragStartedGesture_Original(pThis, point);
}

TaskListButton_DragPoint_t TaskListButton_UpdateDrag_Original;
void WINAPI TaskListButton_UpdateDrag_Hook(void* pThis, wf::Point point) {
    if (pThis && pThis == g_blockedButton) {
        return;
    }

    TaskListButton_UpdateDrag_Original(pThis, point);
}

TaskListButton_Void_t TaskListButton_OnDragCompletedGesture_Original;
void WINAPI TaskListButton_OnDragCompletedGesture_Hook(void* pThis) {
    if (pThis && pThis == g_blockedButton) {
        g_blockedButton = nullptr;
        return;
    }

    TaskListButton_OnDragCompletedGesture_Original(pThis);
}

// =============================================================================
// The right-click menu item
// =============================================================================

static thread_local int g_taskbarSettingsMenuDepth = 0;
static thread_local bool g_currentMenuInjected = false;

bool IsWindhawkInjectedItem(wuxc::MenuFlyoutItemBase const& baseItem) {
    try {
        if (auto frameworkElement = baseItem.try_as<wux::FrameworkElement>()) {
            auto name = frameworkElement.Name();
            return std::wstring_view(name.c_str(), name.size())
                .starts_with(L"Windhawk");
        }
    } catch (...) {
    }

    return false;
}

winrt::hstring GetMenuItemText(wuxc::MenuFlyoutItemBase const& baseItem) {
    try {
        if (auto item = baseItem.try_as<wuxc::MenuFlyoutItem>()) {
            return item.Text();
        }
        if (auto subMenu = baseItem.try_as<wuxc::MenuFlyoutSubItem>()) {
            return subMenu.Text();
        }
    } catch (...) {
    }

    return {};
}

bool IsSeparator(wuxc::MenuFlyoutItemBase const& baseItem) {
    try {
        return !!baseItem.try_as<wuxc::MenuFlyoutSeparator>();
    } catch (...) {
    }

    return false;
}

void OnLockToggleClick(wf::IInspectable const& sender,
                       wux::RoutedEventArgs const&) {
    try {
        const bool locked = !g_locked.load();
        g_locked.store(locked);
        Wh_SetIntValue(kLockedValueName, locked ? 1 : 0);

        if (auto item = sender.try_as<wuxc::MenuFlyoutItem>()) {
            if (auto icon = item.Icon()) {
                icon.Opacity(locked ? 1.0 : 0.0);
            }
        }

        Wh_Log(L"Icon lock %s", locked ? L"on" : L"off");
    } catch (...) {
        Wh_Log(L"Icon lock toggle failed");
    }
}

using MenuFlyoutItemBaseVector_Append_t =
    void(__cdecl*)(void* pThis, wuxc::MenuFlyoutItemBase const& item);
MenuFlyoutItemBaseVector_Append_t MenuFlyoutItemBaseVector_Append_Original;

// The click handler lives in this DLL, so it's revoked before the mod unloads.
// Every access to this list happens on the taskbar's UI thread.
struct InjectedItem {
    winrt::weak_ref<wuxc::MenuFlyoutItem> item;
    winrt::event_token clickToken{};
};

static std::vector<InjectedItem> g_injectedItems;

void AppendInjectedItems(void* vectorThis) {
    wuxc::MenuFlyoutItem item;
    item.Name(kItemName);
    item.Text(kMenuItemText);

    // A check mark that's visible only while locked.
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(L"\xE73E");
    icon.FontSize(16);
    icon.Opacity(g_locked.load() ? 1.0 : 0.0);
    item.Icon(icon);

    const winrt::event_token clickToken =
        item.Click(wux::RoutedEventHandler{&OnLockToggleClick});

    std::erase_if(g_injectedItems,
                  [](InjectedItem const& entry) { return !entry.item.get(); });
    g_injectedItems.push_back(
        {winrt::weak_ref<wuxc::MenuFlyoutItem>(item), clickToken});

    wuxc::MenuFlyoutSeparator separator;
    separator.Name(kSeparatorName);

    MenuFlyoutItemBaseVector_Append_Original(vectorThis, item);
    MenuFlyoutItemBaseVector_Append_Original(vectorThis, separator);

    g_currentMenuInjected = true;
}

// The item goes at the top of the menu: it's added just before the menu's own
// first item.
void __cdecl MenuFlyoutItemBaseVector_Append_Hook(
    void* pThis,
    wuxc::MenuFlyoutItemBase const& item) {
    if (g_taskbarSettingsMenuDepth > 0 && !g_currentMenuInjected &&
        g_showMenuItem.load()) {
        try {
            if (!IsSeparator(item) && !IsWindhawkInjectedItem(item) &&
                !GetMenuItemText(item).empty()) {
                AppendInjectedItems(pThis);
            }
        } catch (...) {
            Wh_Log(L"Menu inspection failed; not adding the item");
        }
    }

    MenuFlyoutItemBaseVector_Append_Original(pThis, item);
}

struct ScopedTaskbarSettingsMenuBuild {
    bool outer = false;

    ScopedTaskbarSettingsMenuBuild() {
        outer = g_taskbarSettingsMenuDepth++ == 0;
        if (outer) {
            g_currentMenuInjected = false;
        }
    }

    ~ScopedTaskbarSettingsMenuBuild() { g_taskbarSettingsMenuDepth--; }
};

using ContextMenus_ShowTaskbarSettingsContextMenu_t =
    void(__cdecl*)(wux::FrameworkElement const& target,
                   void* taskbarSettings,
                   wuxi::ContextRequestedEventArgs const& args,
                   unsigned long long options);
ContextMenus_ShowTaskbarSettingsContextMenu_t
    ContextMenus_ShowTaskbarSettingsContextMenu_Original;

void __cdecl ContextMenus_ShowTaskbarSettingsContextMenu_Hook(
    wux::FrameworkElement const& target,
    void* taskbarSettings,
    wuxi::ContextRequestedEventArgs const& args,
    unsigned long long options) {
    ScopedTaskbarSettingsMenuBuild scopedBuild;

    ContextMenus_ShowTaskbarSettingsContextMenu_Original(
        target, taskbarSettings, args, options);
}

// =============================================================================
// Hooking the taskbar module
// =============================================================================

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }

    return module;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragStartedGesture(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_OnDragStartedGesture_Original,
            TaskListButton_OnDragStartedGesture_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateDrag(struct winrt::Windows::Foundation::Point))"},
            &TaskListButton_UpdateDrag_Original,
            TaskListButton_UpdateDrag_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnDragCompletedGesture(void))"},
            &TaskListButton_OnDragCompletedGesture_Original,
            TaskListButton_OnDragCompletedGesture_Hook,
        },
        // The menu item is optional: if these are missing, the icons are
        // still locked, just without a way to toggle from the menu.
        {
            {LR"(void __cdecl winrt::Taskbar::implementation::ContextMenus::ShowTaskbarSettingsContextMenu(struct winrt::Windows::UI::Xaml::FrameworkElement const &,struct winrt::WindowsUdk::UI::Shell::TaskbarSettings const &,struct winrt::Windows::UI::Xaml::Input::ContextRequestedEventArgs const &,unsigned __int64))"},
            &ContextMenus_ShowTaskbarSettingsContextMenu_Original,
            ContextMenus_ShowTaskbarSettingsContextMenu_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IVector<struct winrt::Windows::Foundation::Collections::IVector<struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>,struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase>::Append(struct winrt::Windows::UI::Xaml::Controls::MenuFlyoutItemBase const &)const )"},
            &MenuFlyoutItemBaseVector_Append_Original,
            MenuFlyoutItemBaseVector_Append_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"Drag functions not found; this Windows build isn't supported");
        return false;
    }

    // Both menu hooks are needed for the item; if either is missing, neither
    // is used (the Append hook does nothing outside a menu build anyway).
    if (!ContextMenus_ShowTaskbarSettingsContextMenu_Original ||
        !MenuFlyoutItemBaseVector_Append_Original) {
        Wh_Log(L"Menu functions not found; icons stay locked with no menu item");
        g_menuAvailable.store(false);
    }

    Wh_Log(L"Taskbar hooks installed");
    return true;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module) {
    if (!module || g_taskbarViewModuleHooked ||
        GetTaskbarViewModuleHandle() != module ||
        g_taskbarViewModuleHooked.exchange(true)) {
        return;
    }

    Wh_Log(L"Taskbar module loaded");
    if (HookTaskbarViewDllSymbols(module)) {
        Wh_ApplyHookOperations();
    }
}

// The taskbar module loads late when Explorer starts after the mod.
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_taskbarViewModuleHooked) {
        HandleLoadedModuleIfTaskbarView(module);
    }

    return module;
}

// =============================================================================
// Running code on the taskbar's thread (for cleanup on unload)
// =============================================================================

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

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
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

// =============================================================================
// Windhawk entry points
// =============================================================================

void LoadSettings() {
    g_showMenuItem.store(Wh_GetIntSetting(L"showMenuItem") != 0);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    LoadSettings();
    g_locked.store(Wh_GetIntValue(kLockedValueName, 1) != 0);
    Wh_Log(L"Icon lock is %s", IsLocked() ? L"on" : L"off");

    if (HMODULE module = GetTaskbarViewModuleHandle()) {
        g_taskbarViewModuleHooked = true;
        HookTaskbarViewDllSymbols(module);
    } else {
        Wh_Log(L"Taskbar module not loaded yet; waiting for it");

        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibraryExW =
            kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                             GetProcAddress(kernelBase, "LoadLibraryExW"))
                       : nullptr;
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            Wh_Log(L"Couldn't watch for the taskbar module");
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    // The module may have loaded between Wh_ModInit and now.
    if (!g_taskbarViewModuleHooked) {
        if (HMODULE module = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewModuleHooked.exchange(true) &&
                HookTaskbarViewDllSymbols(module)) {
                Wh_ApplyHookOperations();
            }
        }
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(L"Settings changed; icon lock is %s", IsLocked() ? L"on" : L"off");
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");

    // The hooks are already removed. The click handlers of menu items still
    // alive point into this DLL, so they're revoked on the taskbar's thread.
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](PVOID) {
                for (auto const& entry : g_injectedItems) {
                    try {
                        if (auto item = entry.item.get()) {
                            item.Click(entry.clickToken);
                        }
                    } catch (...) {
                    }
                }
                g_injectedItems.clear();
            },
            nullptr);
    }
}
