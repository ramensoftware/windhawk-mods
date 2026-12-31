// ==WindhawkMod==
// @id              taskbar-clock-secondary-only
// @name            Taskbar clock: choose which monitors show it
// @description     Choose which taskbars show the time and date: all, primary only or secondary only. On a single monitor the clock always stays visible (Windows 11)
// @version         1.1.0
// @author          Ajaykumar R
// @github          https://github.com/Ajaykumar-0303
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// Based on "Taskbar tray system icon tweaks" by m417z
// (https://github.com/ramensoftware/windhawk-mods), which provides the
// taskbar XAML discovery code used here.

// ==WindhawkModReadme==
/*
# Taskbar clock: choose which monitors show it

On a multi-monitor setup the time and date appear on every taskbar. This mod
hides the clock on the **primary** taskbar so it only shows on your secondary
display(s), leaving more room for app icons and the system tray on the primary
one. The notification bell stays where it is.

Settings:

* **Show the clock on**: all taskbars, the primary taskbar only, or the
  secondary taskbars only (the default).
* **Always show the clock when only one monitor is connected** (on by
  default). With a single screen there is no secondary taskbar, so the clock
  stays on the primary one. When you plug a second monitor in, the mod applies
  your choice above automatically, and when you unplug it the clock comes back.

## How this differs from other mods

* **Taskbar tray system icon tweaks** (m417z) hides tray icons such as volume,
  network, battery and the bell on every taskbar. It has no option for the
  clock and no per-monitor choice. The taskbar discovery code here is adapted
  from that mod, and this mod hides the clock using the same technique it uses
  for the bell.
* **Windows' own "Show time and date in the system tray" toggle** and
  **Windows 11 Taskbar Styler** can hide the clock, but only on every taskbar
  at once.
* **This mod** hides only the clock, and lets you choose the primary taskbar,
  the secondary taskbars, or both. The new part is the primary/secondary
  choice.

Only Windows 11 (with the XAML taskbar) is supported. Turning the mod off, or
choosing "All taskbars", brings the clock back right away.

Note: Windows must be set to show the taskbar on all displays (Settings >
Personalization > Taskbar > Taskbar behaviors > "Show my taskbar on all
displays"), and the clock must be enabled there, so it exists on the secondary
taskbar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showClockOn: secondaryOnly
  $name: Show the clock on
  $options:
  - everywhere: All taskbars
  - primaryOnly: Primary taskbar only
  - secondaryOnly: Secondary taskbars only
- keepOnSingleMonitor: true
  $name: Always show the clock when only one monitor is connected
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <functional>
#include <list>
#include <optional>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

struct {
    bool hideOnPrimary;
    bool hideOnSecondary;
    bool keepOnSingleMonitor;
} g_settings;

std::atomic<int> g_monitorCount;
HANDLE g_stopEvent;
HANDLE g_watchThread;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_unloading;

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>> g_autoRevokerList{
    std::in_place};

winrt::weak_ref<XamlRoot> g_primaryXamlRoot;  // UI thread only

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

FrameworkElement EnumParentElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    auto parent = element;
    while (true) {
        parent = Media::VisualTreeHelper::GetParent(parent)
                     .try_as<FrameworkElement>();
        if (!parent) {
            return nullptr;
        }

        if (enumCallback(parent)) {
            return parent;
        }
    }
}

FrameworkElement GetParentElementByName(FrameworkElement element, PCWSTR name) {
    return EnumParentElements(element, [name](FrameworkElement parent) {
        return parent.Name() == name;
    });
}

bool IsChildOfElementByName(FrameworkElement element, PCWSTR name) {
    return !!GetParentElementByName(element, name);
}

FrameworkElement GetParentElementByClassName(FrameworkElement element,
                                             PCWSTR className) {
    return EnumParentElements(element, [className](FrameworkElement parent) {
        return winrt::get_class_name(parent) == className;
    });
}

bool IsChildOfElementByClassName(FrameworkElement element, PCWSTR className) {
    return !!GetParentElementByClassName(element, className);
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

FrameworkElement FindChildPanel(FrameworkElement element) {
    return EnumChildElements(element, [](FrameworkElement child) {
        return !!child.try_as<Controls::Panel>();
    });
}

FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original;

void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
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

void LoadSettings() {
    PCWSTR showOn = Wh_GetStringSetting(L"showClockOn");
    g_settings.hideOnPrimary = true;  // "secondaryOnly" (default)
    g_settings.hideOnSecondary = false;
    if (wcscmp(showOn, L"everywhere") == 0) {
        g_settings.hideOnPrimary = false;
    } else if (wcscmp(showOn, L"primaryOnly") == 0) {
        g_settings.hideOnPrimary = false;
        g_settings.hideOnSecondary = true;
    }
    Wh_FreeStringSetting(showOn);
    g_settings.keepOnSingleMonitor = Wh_GetIntSetting(L"keepOnSingleMonitor");
}

// Finds a descendant (any depth up to a limit) by its XAML class name.
FrameworkElement FindDescendantByClassName(FrameworkElement element,
                                           PCWSTR className,
                                           int depth = 0) {
    if (depth > 12) {
        return nullptr;
    }

    FrameworkElement result = nullptr;
    EnumChildElements(element, [&](FrameworkElement child) {
        if (winrt::get_class_name(child) == className) {
            result = child;
            return true;
        }

        if (auto found = FindDescendantByClassName(child, className, depth + 1)) {
            result = found;
            return true;
        }

        return false;
    });

    return result;
}

// Returns whether the given XAML root belongs to the primary taskbar, or
// nothing if that can't be told yet (the taskbar is still loading).
std::optional<bool> IsPrimaryTaskbarXamlRoot(XamlRoot xamlRoot) {
    if (!xamlRoot) {
        return std::nullopt;
    }

    if (auto primary = g_primaryXamlRoot.get()) {
        return primary == xamlRoot;
    }

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return std::nullopt;
    }

    XamlRoot primary = GetTaskbarXamlRoot(hTaskbarWnd);
    if (!primary) {
        return std::nullopt;
    }

    g_primaryXamlRoot = winrt::make_weak(primary);
    return primary == xamlRoot;
}

// Collapses (or restores) the clock of one notification center icon.
void ApplyClockVisibility(FrameworkElement systemTrayIconElement,
                          FrameworkElement dateTimeIconContent,
                          bool isPrimary) {
    bool singleMonitor = GetSystemMetrics(SM_CMONITORS) <= 1;
    bool hide = !g_unloading &&
                !(g_settings.keepOnSingleMonitor && singleMonitor) &&
                (isPrimary ? g_settings.hideOnPrimary
                           : g_settings.hideOnSecondary);

    Wh_Log(L"Clock on %s taskbar, hide=%d", isPrimary ? L"primary" : L"secondary",
           hide);

    dateTimeIconContent.Visibility(hide ? Visibility::Collapsed
                                        : Visibility::Visible);

    // The icon sits in a ContentPresenter inside the notification center
    // button's panel; remove its width too so no gap is left.
    auto contentPresenter =
        Media::VisualTreeHelper::GetParent(systemTrayIconElement)
            .try_as<FrameworkElement>();
    if (contentPresenter) {
        if (hide) {
            contentPresenter.MaxWidth(0);
        } else {
            contentPresenter.ClearValue(FrameworkElement::MaxWidthProperty());
        }
    }
}

// The icon's content is created a moment after it is loaded, so retry a few
// times until the clock (or the bell, which is left alone) shows up.
void ApplyClockStyleWithRetry(FrameworkElement systemTrayIconElement,
                              int attempt) {
    if (attempt >= 10) {
        return;
    }

    try {
        auto clock = FindDescendantByClassName(systemTrayIconElement,
                                               L"SystemTray.DateTimeIconContent");
        if (clock) {
            auto primary =
                IsPrimaryTaskbarXamlRoot(systemTrayIconElement.XamlRoot());
            if (primary) {
                ApplyClockVisibility(systemTrayIconElement, clock, *primary);
                return;
            }
        } else if (FindDescendantByClassName(systemTrayIconElement,
                                             L"SystemTray.TextIconContent")) {
            return;  // The bell, not the clock.
        }
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    systemTrayIconElement.Dispatcher().TryRunAsync(
        winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
        [systemTrayIconElement, attempt]() {
            ApplyClockStyleWithRetry(systemTrayIconElement, attempt + 1);
        });
}

bool ApplyStyle(XamlRoot xamlRoot, bool isPrimary) {
    FrameworkElement systemTrayFrameGrid = nullptr;

    FrameworkElement child = xamlRoot.Content().try_as<FrameworkElement>();
    if (child && (child = FindSystemTrayFrame(child)) &&
        (child = FindChildByName(child, L"SystemTrayFrameGrid"))) {
        systemTrayFrameGrid = child;
    }

    if (!systemTrayFrameGrid) {
        return false;
    }

    FrameworkElement notificationCenterButton =
        FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton");
    if (!notificationCenterButton) {
        return false;
    }

    FrameworkElement panel = nullptr;
    child = notificationCenterButton;
    if ((child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid")) &&
        (child = FindChildByName(child, L"ContentPresenter")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ItemsPresenter")) &&
        (child = FindChildPanel(child))) {
        panel = child;
    }

    if (!panel) {
        return false;
    }

    bool found = false;
    EnumChildElements(panel, [&](FrameworkElement item) {
        FrameworkElement systemTrayIconElement =
            FindChildByName(item, L"SystemTrayIcon");
        if (!systemTrayIconElement) {
            return false;
        }

        auto clock = FindDescendantByClassName(systemTrayIconElement,
                                               L"SystemTray.DateTimeIconContent");
        if (clock) {
            ApplyClockVisibility(systemTrayIconElement, clock, isPrimary);
            found = true;
        }

        return false;
    });

    return found;
}

void* WINAPI IconView_IconView_Hook(void* pThis) {
    Wh_Log(L">");

    void* ret = IconView_IconView_Original(pThis);

    if (g_unloading) {
        return ret;
    }

    FrameworkElement iconView = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(iconView));
    if (!iconView) {
        return ret;
    }

    g_autoRevokerList->emplace_back();
    auto autoRevokerIt = g_autoRevokerList->end();
    --autoRevokerIt;

    *autoRevokerIt = iconView.Loaded(
        winrt::auto_revoke_t{},
        [autoRevokerIt](winrt::Windows::Foundation::IInspectable const& sender,
                        RoutedEventArgs const& e) {
            g_autoRevokerList->erase(autoRevokerIt);

            auto iconView = sender.try_as<FrameworkElement>();
            if (!iconView) {
                return;
            }

            if (winrt::get_class_name(iconView) == L"SystemTray.IconView" &&
                iconView.Name() == L"SystemTrayIcon" &&
                IsChildOfElementByName(iconView, L"NotificationCenterButton")) {
                ApplyClockStyleWithRetry(iconView, 0);
            }
        });

    return ret;
}

void ApplySettings() {
    Wh_Log(L"Applying settings");

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        return;
    }

    RunFromWindowThread(
        hTaskbarWnd,
        [](void* pParam) {
            g_autoRevokerList->clear();

            // Secondary taskbars are created on the primary taskbar's thread.
            EnumThreadWindows(
                GetCurrentThreadId(),
                [](HWND hWnd, LPARAM lParam) -> BOOL {
                    WCHAR className[32];
                    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
                        return TRUE;
                    }

                    XamlRoot xamlRoot = nullptr;
                    bool isPrimary = false;
                    if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
                        xamlRoot = GetTaskbarXamlRoot(hWnd);
                        isPrimary = true;
                        if (xamlRoot) {
                            g_primaryXamlRoot = winrt::make_weak(xamlRoot);
                        }
                    } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") ==
                               0) {
                        xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
                    } else {
                        return TRUE;
                    }

                    if (!xamlRoot) {
                        Wh_Log(L"Getting XamlRoot failed");
                    } else if (!ApplyStyle(xamlRoot, isPrimary)) {
                        Wh_Log(L"ApplyStyle failed");
                    }

                    return TRUE;
                },
                0);

            if (g_unloading) {
                g_autoRevokerList.reset();
            }
        },
        nullptr);
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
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

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // hook Taskbar.View.dll at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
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
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

// Re-applies the clock setting when a monitor is plugged in or removed, so the
// "single monitor" rule takes effect without restarting anything.
DWORD WINAPI MonitorWatchThread(LPVOID) {
    while (WaitForSingleObject(g_stopEvent, 1500) == WAIT_TIMEOUT) {
        int count = GetSystemMetrics(SM_CMONITORS);
        if (count != g_monitorCount.exchange(count) && !g_unloading) {
            Wh_Log(L"Monitor count changed to %d", count);
            ApplySettings();
        }
    }
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    g_monitorCount = GetSystemMetrics(SM_CMONITORS);
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent) {
        g_watchThread = CreateThread(nullptr, 0, MonitorWatchThread, nullptr, 0, nullptr);
    }

    ApplySettings();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, 5000);
        CloseHandle(g_watchThread);
        g_watchThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    ApplySettings();
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();

    ApplySettings();
}
