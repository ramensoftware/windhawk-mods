// ==WindhawkMod==
// @id              show-desktop-multi-monitor
// @name            "Show desktop" on multiple monitors
// @name:pl-PL      "Pokaż pulpit" na wielu monitorach
// @description     Adds a "Show desktop" button to the end of the native Windows 11 taskbar on secondary monitors
// @description:pl-PL Dodaje przycisk „Pokaż pulpit” na końcu natywnego paska zadań Windows 11 na dodatkowych monitorach
// @version         1.4.9
// @author          vipkoza (Piotr Kozica)
// @github          https://github.com/vipkoza
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi -luuid
// @license         GPL-3.0
// ==/WindhawkMod==

// The way from a taskbar window to its XamlRoot, and RunFromWindowThread, are
// based on the taskbar mods by m417z (GPL-3.0):
// https://github.com/ramensoftware/windhawk-mods
//
// The independent buttons were inspired by the "Win+D per monitor" mod by easyatm.
// It's a separate implementation, no code was taken from that mod:
// https://windhawk.net/mods/win-d-per-monitor

// ==WindhawkModReadme==
/*
# "Show desktop" on multiple monitors

Windows 11 only has the "Show desktop" button on the primary taskbar. This mod
adds a similar narrow button to the very end of the taskbar on every secondary
monitor.

Any number of monitors is supported. Disabling the mod removes the added buttons.

![The button on a secondary taskbar](https://raw.githubusercontent.com/vipkoza/show-desktop-multi-monitor/main/show-desktop.png)

## Button behavior

* **Global** (default): every button shows the desktop on all monitors, and
  another click brings the windows back, like the original button does.
* **Independent on secondary monitors**: a button on a secondary monitor only
  minimizes and restores the windows of that monitor. The button on the primary
  monitor still shows the desktop on all monitors.
* **Independent on all monitors**: the same, but also on the primary monitor. The
  original button is replaced with the button of this mod while this option is
  selected.

The Win+D keyboard shortcut isn't changed, it always affects all monitors.

**Global**

![Global](https://raw.githubusercontent.com/vipkoza/show-desktop-multi-monitor/main/demo-global.gif)

**Independent on secondary monitors**

![Independent on secondary monitors](https://raw.githubusercontent.com/vipkoza/show-desktop-multi-monitor/main/demo-independent-secondary.gif)

**Independent on all monitors**

![Independent on all monitors](https://raw.githubusercontent.com/vipkoza/show-desktop-multi-monitor/main/demo-independent-all.gif)

## Notes

* Requires the "Show my taskbar on all displays" option of Windows.
* Can be used together with the "Taskbar multi-tray" mod.
* With independent buttons, opening another window after showing the desktop
  makes the next click hide that window, and the windows which were hidden
  before are no longer restored by the button.
* With "Independent on all monitors", the hover and right-click features of the
  original button on the primary monitor aren't available.

## Credits

* The taskbar access code is based on the taskbar mods by
  [m417z](https://github.com/m417z).
* The independent buttons were inspired by the
  [Win+D per monitor](https://windhawk.net/mods/win-d-per-monitor) mod by
  [easyatm](https://github.com/easyatm).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- behavior: global
  $name: Button behavior
  $name:pl-PL: Działanie przycisków
  $description: An independent button only affects the monitor on which it was clicked
  $description:pl-PL: Niezależny przycisk działa tylko na ten monitor, na którym go kliknięto
  $options:
  - global: Global (every button shows the desktop on all monitors)
  - independentSecondary: Independent on secondary monitors, global on the primary one
  - independentAll: Independent on all monitors
  $options:pl-PL:
  - global: Globalne (każdy przycisk pokazuje pulpit na wszystkich monitorach)
  - independentSecondary: Niezależne na dodatkowych monitorach, globalne na głównym
  - independentAll: Niezależne na wszystkich monitorach
- alwaysShowLine: false
  $name: Always show the line on the button
  $name:pl-PL: Zawsze pokazuj kreskę na przycisku
  $description: When disabled, the line on the button is only shown while the mouse is over it
  $description:pl-PL: Gdy wyłączone, kreska na przycisku pojawia się dopiero po najechaniu na niego myszą
- buttonWidth: 12
  $name: Button width
  $name:pl-PL: Szerokość przycisku
  $description: In pixels, before display scaling, from 4 to 100
  $description:pl-PL: W pikselach (przed skalowaniem ekranu), od 4 do 100
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <shobjidl.h>

#include <algorithm>
#include <atomic>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

constexpr WCHAR kButtonName[] = L"WindhawkShowDesktopMultiMonitor";

// The tray elements appear some time after the taskbar window does.
constexpr UINT kRetryIntervalMs = 500;
constexpr int kMaxRetries = 60;
constexpr int kMaxLabelRetries = 4;

enum class Behavior {
    global,
    independentSecondary,
    independentAll,
};

struct {
    Behavior behavior;
    bool alwaysShowLine;
    int buttonWidth;
} g_settings;

std::atomic<bool> g_unloading;

// The state below is only used on the taskbar thread.

struct SavedProperty {
    DependencyProperty property{nullptr};
    winrt::Windows::Foundation::IInspectable localValue;
};

struct InjectedButton {
    winrt::weak_ref<Controls::Button> button;
    // Strong references, since a weak one may expire while the object is in use.
    Controls::ColumnDefinition column{nullptr};
    // The original button which is replaced, only on the primary taskbar.
    FrameworkElement original{nullptr};
    std::vector<SavedProperty> originalProperties;
    int64_t originalVisibilityToken;
    winrt::event_token clickToken;
    winrt::event_token pointerEnteredToken;
    winrt::event_token pointerExitedToken;
    winrt::event_token themeChangedToken;
    winrt::event_token unloadedToken;
};

// Holds XAML objects, which must not be released on process exit. Reset on the
// taskbar thread when the mod is unloaded.
[[clang::no_destroy]] std::optional<std::vector<InjectedButton>> g_buttons{
    std::in_place};
UINT_PTR g_retryTimer;
int g_retryCount;

////////////////////////////////////////////////////////////////////////////////
// Taskbar window -> XamlRoot

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

// The offset of the taskbar XAML element in TaskbarHost, taken from the code of
// TaskbarHost::FrameHeight. Without a recognized pattern the mod does nothing,
// since reading from a wrong offset would crash explorer.
std::optional<size_t> GetTaskbarElementOffset() {
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        return b[7];
    }
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #0x10]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        return (p[3] >> 12) & 0xFF;
    }
#else
#error "Unsupported architecture"
#endif

    return std::nullopt;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd, bool primary) {
    HWND hTaskSwWnd =
        primary ? (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND")
                : FindWindowEx(hTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void** taskBand = (void**)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* vftable = primary ? CTaskBand_ITaskListWndSite_vftable
                            : CSecondaryTaskBand_ITaskListWndSite_vftable;
    for (int i = 0; *taskBand != vftable; i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBand++;
    }

    auto offset = GetTaskbarElementOffset();
    if (!offset) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return nullptr;
    }

    void* taskbarHostSharedPtr[2]{};
    if (primary) {
        CTaskBand_GetTaskbarHost_Original(taskBand, taskbarHostSharedPtr);
    } else {
        CSecondaryTaskBand_GetTaskbarHost_Original(taskBand,
                                                   taskbarHostSharedPtr);
    }

    FrameworkElement taskbarElement = nullptr;
    if (taskbarHostSharedPtr[0]) {
        auto* unknown =
            *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] + *offset);
        if (unknown) {
            unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                    winrt::put_abi(taskbarElement));
        }
    }

    if (taskbarHostSharedPtr[1]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }

    return taskbarElement ? taskbarElement.XamlRoot() : nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Helpers

FrameworkElement FindDescendantByName(DependencyObject const& parent,
                                      PCWSTR name,
                                      int maxDepth) {
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == name) {
            return element;
        }

        if (maxDepth > 1) {
            if (auto found = FindDescendantByName(child, name, maxDepth - 1)) {
                return found;
            }
        }
    }

    return nullptr;
}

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

// Returns the name which the first button among the descendants provides to
// accessibility tools.
winrt::hstring FindButtonLabel(DependencyObject const& parent) {
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        if (auto element = child.try_as<UIElement>()) {
            auto peer = Automation::Peers::FrameworkElementAutomationPeer::
                CreatePeerForElement(element);
            if (peer && peer.GetAutomationControlType() ==
                            Automation::Peers::AutomationControlType::Button) {
                return peer.GetName();
            }
        }

        auto label = FindButtonLabel(child);
        if (!label.empty()) {
            return label;
        }
    }

    return {};
}

// Returns the localized label of the original button on the primary taskbar, or
// an empty string if it isn't available.
winrt::hstring GetOriginalButtonLabel() {
    try {
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        auto xamlRoot =
            hTaskbarWnd ? GetTaskbarXamlRoot(hTaskbarWnd, true) : nullptr;
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        auto original =
            content ? FindDescendantByName(content, L"ShowDesktopStack", 13)
                    : nullptr;
        if (original) {
            return FindButtonLabel(original);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult());
    }

    return {};
}

void ToggleDesktop() {
    // The command the taskbar itself uses for "Show desktop". Posted, so that
    // windows aren't minimized from inside a XAML event handler.
    constexpr WPARAM kToggleDesktopCommand = 407;
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd ||
        !PostMessage(hTaskbarWnd, WM_COMMAND, kToggleDesktopCommand, 0)) {
        Wh_Log(L"Failed to toggle the desktop");
    }
}

////////////////////////////////////////////////////////////////////////////////
// Showing the desktop on a single monitor

struct HiddenWindow {
    HWND hWnd;
    DWORD threadId;  // Detects a window handle which was reused.
};

struct MonitorState {
    // Windows minimized by the button, topmost first.
    std::vector<HiddenWindow> hidden;
    // Windows which can't be minimized, e.g. due to missing permissions. They
    // must not prevent the next click from restoring the other windows.
    std::vector<HiddenWindow> refused;
    ULONGLONG lastClickTime;
};

// By device name, since a monitor handle can change when the display
// configuration changes.
std::map<std::wstring, MonitorState> g_monitorStates;

bool IsSameWindow(HiddenWindow const& window) {
    return IsWindow(window.hWnd) &&
           GetWindowThreadProcessId(window.hWnd, nullptr) == window.threadId;
}

// Whether it's a window that the user would expect to be minimized, similar to
// the windows which are shown on the taskbar.
bool IsAppWindow(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || IsIconic(hWnd) || hWnd == GetShellWindow()) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
    if (!(exStyle & WS_EX_APPWINDOW)) {
        if (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) {
            return false;
        }

        // Click-through overlays.
        if ((exStyle & WS_EX_LAYERED) && (exStyle & WS_EX_TRANSPARENT)) {
            return false;
        }

        // Owned windows are hidden together with their owner.
        HWND hOwner = GetWindow(hWnd, GW_OWNER);
        if (hOwner && IsWindowVisible(hOwner)) {
            return false;
        }
    }

    // Windows on other virtual desktops, suspended store apps.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    for (PCWSTR shellClass :
         {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
          L"Windows.UI.Core.CoreWindow"}) {
        if (_wcsicmp(className, shellClass) == 0) {
            return false;
        }
    }

    // A window which doesn't respond wouldn't be minimized.
    return !IsHungAppWindow(hWnd);
}

std::vector<HWND> GetAppWindowsOnMonitor(HMONITOR monitor) {
    struct EnumParam {
        HMONITOR monitor;
        std::vector<HWND> windows;
    } param{monitor, {}};

    // Enumerates from the topmost window to the bottommost one.
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& param = *reinterpret_cast<EnumParam*>(lParam);
            if (MonitorFromWindow(hWnd, MONITOR_DEFAULTTONULL) ==
                    param.monitor &&
                IsAppWindow(hWnd)) {
                param.windows.push_back(hWnd);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&param));

    return std::move(param.windows);
}

// Restoring a window of another virtual desktop would switch to that desktop.
bool IsOnCurrentVirtualDesktop(IVirtualDesktopManager* manager, HWND hWnd) {
    BOOL onCurrentDesktop;
    return !manager ||
           FAILED(manager->IsWindowOnCurrentVirtualDesktop(
               hWnd, &onCurrentDesktop)) ||
           onCurrentDesktop;
}

constexpr UINT kRestoreTimeoutMs = 300;

// The windows are only asked to change their state, without waiting for them, so
// that a slow app can't block the taskbar.
bool RequestShowState(HWND hWnd, int showCommand, WPARAM sysCommand) {
    return ShowWindowAsync(hWnd, showCommand) ||
           PostMessage(hWnd, WM_SYSCOMMAND, sysCommand, 0);
}

// The restored windows of apps which run as administrator. The mod can't change
// their order.
std::vector<HWND> g_elevatedWindows;

bool RequestRestore(HWND hWnd, bool activate) {
    if (ShowWindowAsync(hWnd, activate ? SW_RESTORE : SW_SHOWNOACTIVATE)) {
        return true;
    }

    // A window of an app which runs as administrator only accepts the command,
    // and it always becomes active. Wait for it, since if another window is
    // activated in the meantime, the taskbar button is highlighted. Incoming
    // messages are blocked, so that the mod can't be unloaded while waiting.
    g_elevatedWindows.push_back(hWnd);
    DWORD_PTR result;
    return SendMessageTimeout(hWnd, WM_SYSCOMMAND, SC_RESTORE, 0,
                              SMTO_BLOCK | SMTO_ABORTIFHUNG, kRestoreTimeoutMs,
                              &result) ||
           GetLastError() == ERROR_TIMEOUT ||
           PostMessage(hWnd, WM_SYSCOMMAND, SC_RESTORE, 0);
}

// Each app restores its windows in its own time, so they may end up in a
// different order. The order is checked shortly after, and corrected if needed.
constexpr UINT kOrderCheckIntervalMs = 70;
constexpr int kMaxOrderChecks = 10;
constexpr int kMaxPlacesToTry = 50;

std::vector<HWND> g_restoredWindows;  // Topmost first.
UINT_PTR g_orderTimer;
int g_orderChecks;

// Some apps activate or raise their window while it's being restored. That's why
// the topmost window is restored last, once the others are ready, or else they
// would cover it for a moment, or their taskbar buttons would be highlighted.
constexpr UINT kMaxReadyTimeMs = 150;

std::vector<HWND> g_pendingWindows;  // Not restored yet, topmost first.
std::vector<HWND> g_notReadyWindows;
HWINEVENTHOOK g_readyHook;

void StopWaitingForWindows() {
    if (g_readyHook) {
        UnhookWinEvent(g_readyHook);
        g_readyHook = nullptr;
    }

    g_notReadyWindows.clear();
}

void StopOrderTimer() {
    if (g_orderTimer) {
        KillTimer(nullptr, g_orderTimer);
        g_orderTimer = 0;
    }

    StopWaitingForWindows();

    while (!g_pendingWindows.empty()) {
        HWND hWnd = g_pendingWindows.back();
        g_pendingWindows.pop_back();
        RequestRestore(hWnd, g_pendingWindows.empty());
    }

    g_elevatedWindows.clear();
    g_restoredWindows.clear();
}

// The restored windows whose order can be changed. Always-on-top windows are
// above the others regardless of the order.
std::vector<HWND> GetOrderedRestoredWindows() {
    auto windows = g_restoredWindows;
    std::erase_if(windows, [](HWND hWnd) {
        return (GetWindowLongPtr(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    });
    return windows;
}

bool AreRestoredWindowsInOrder() {
    auto expected = GetOrderedRestoredWindows();

    struct EnumParam {
        std::vector<HWND> const& expected;
        std::vector<HWND> current;
    } param{expected, {}};

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& param = *reinterpret_cast<EnumParam*>(lParam);
            if (std::find(param.expected.begin(), param.expected.end(),
                          hWnd) != param.expected.end()) {
                param.current.push_back(hWnd);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&param));

    return param.current == expected;
}

bool IsDesktopWindow(HWND hWnd) {
    WCHAR className[32];
    return IsWindowVisible(hWnd) &&
           GetClassName(hWnd, className, ARRAYSIZE(className)) &&
           (_wcsicmp(className, L"Progman") == 0 ||
            _wcsicmp(className, L"WorkerW") == 0);
}

bool PlaceBehind(HWND hWnd, HWND hWndInFront) {
    return SetWindowPos(hWnd, hWndInFront, 0, 0, 0, 0,
                        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                            SWP_ASYNCWINDOWPOS);
}

// Places each window below the previous one. Windows silently ignores requests
// to bring a window of a background app to the top, but not to move it lower.
void OrderRestoredWindows() {
    auto windows = GetOrderedRestoredWindows();
    for (size_t i = 1; i < windows.size(); i++) {
        if (PlaceBehind(windows[i], windows[i - 1])) {
            continue;
        }

        if (std::find(g_elevatedWindows.begin(), g_elevatedWindows.end(),
                      windows[i]) != g_elevatedWindows.end()) {
            continue;
        }

        // Nothing can be placed directly behind a window of an app which runs as
        // administrator. Use the nearest possible place below it, but above the
        // desktop.
        HWND next = windows[i - 1];
        for (int j = 0; j < kMaxPlacesToTry; j++) {
            next = GetWindow(next, GW_HWNDNEXT);
            if (!next || IsDesktopWindow(next)) {
                PlaceBehind(windows[i], HWND_BOTTOM);
                break;
            }

            if (next == windows[i] || PlaceBehind(windows[i], next)) {
                break;
            }
        }
    }
}

// Sometimes the topmost restored window is active, but another window covers it
// and can't be moved. Only a change of the active window helps in this case.
void ReactivateCoveredWindow() {
    HWND expected = g_restoredWindows[0];
    if (GetForegroundWindow() != expected) {
        return;
    }

    for (HWND hWnd = GetWindow(expected, GW_HWNDPREV); hWnd;
         hWnd = GetWindow(hWnd, GW_HWNDPREV)) {
        if (std::find(g_restoredWindows.begin(), g_restoredWindows.end(),
                      hWnd) != g_restoredWindows.end() &&
            !(GetWindowLongPtr(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            Wh_Log(L"Reactivating the topmost restored window");
            SetForegroundWindow(FindCurrentProcessTaskbarWnd());
            SetForegroundWindow(expected);
            return;
        }
    }
}

// Whether the user might be selecting another window.
bool IsUserSelectingWindow() {
    bool selecting = false;
    for (int key : {VK_LBUTTON, VK_RBUTTON, VK_MENU, VK_LWIN, VK_RWIN}) {
        // Nonzero also if the key was pressed since the last check.
        if (GetAsyncKeyState(key)) {
            selecting = true;
        }
    }

    return selecting;
}

void CALLBACK OrderTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    // During the first check, the windows may still be in the process of being
    // restored.
    if (g_orderChecks > 0) {
        // Closed windows, and windows which were minimized again.
        std::erase_if(g_restoredWindows, [](HWND hWnd) {
            return !IsWindow(hWnd) || IsIconic(hWnd);
        });
    }

    if (g_restoredWindows.size() < 2 || IsUserSelectingWindow() ||
        g_orderChecks++ >= kMaxOrderChecks) {
        StopOrderTimer();
        return;
    }

    // Some apps activate their window by themselves after it's restored.
    auto it = std::find(g_restoredWindows.begin(), g_restoredWindows.end(),
                        GetForegroundWindow());
    if (it != g_restoredWindows.end() && it != g_restoredWindows.begin()) {
        Wh_Log(L"Activating the topmost restored window");
        SetForegroundWindow(g_restoredWindows[0]);
    }

    // Keep checking even if the order is right, a slow app may still change it.
    if (!AreRestoredWindowsInOrder()) {
        Wh_Log(L"Correcting the order of the restored windows");
        OrderRestoredWindows();

        // Not each time, to give the apps time to react.
        if (g_orderChecks % 3 == 1) {
            ReactivateCoveredWindow();
        }
    }
}

void MinimizeWindows(MonitorState& state,
                     std::vector<HWND> const& windows,
                     IVirtualDesktopManager* manager) {
    StopOrderTimer();

    // Forget the windows hidden before, like the original button does, except
    // for those of other virtual desktops.
    std::erase_if(state.hidden, [manager](HiddenWindow const& window) {
        return !IsSameWindow(window) ||
               IsOnCurrentVirtualDesktop(manager, window.hWnd);
    });

    // Move the focus away first, or else minimizing the active window would
    // activate a window on another monitor.
    SetForegroundWindow(GetShellWindow());

    std::vector<HiddenWindow> hidden;
    for (HWND hWnd : windows) {
        HiddenWindow window{hWnd, GetWindowThreadProcessId(hWnd, nullptr)};
        if (RequestShowState(hWnd, SW_SHOWMINNOACTIVE, SC_MINIMIZE)) {
            hidden.push_back(window);
        } else {
            Wh_Log(L"Can't minimize %p, error %u", hWnd, GetLastError());
            state.refused.push_back(window);
        }
    }

    state.hidden.insert(state.hidden.begin(), hidden.begin(), hidden.end());
}

void CALLBACK ReadyTimerProc(HWND, UINT, UINT_PTR, DWORD);

// Restores the pending windows, from the bottommost one to the topmost one, to
// keep their order. Returns early if it has to wait for the restored ones.
void RestorePendingWindows() {
    if (g_orderTimer) {
        KillTimer(nullptr, g_orderTimer);
        g_orderTimer = 0;
    }

    while (!g_pendingWindows.empty()) {
        // A window can only get above a window of an app which runs as
        // administrator by being activated.
        bool activate =
            g_pendingWindows.size() == 1 || !g_elevatedWindows.empty();
        if (activate && !g_notReadyWindows.empty()) {
            g_orderTimer =
                SetTimer(nullptr, 0, kMaxReadyTimeMs, ReadyTimerProc);
            return;
        }

        HWND hWnd = g_pendingWindows.back();
        g_pendingWindows.pop_back();
        size_t elevatedCount = g_elevatedWindows.size();
        if (!RequestRestore(hWnd, activate)) {
            continue;
        }

        g_restoredWindows.insert(g_restoredWindows.begin(), hWnd);
        if (activate) {
            SetForegroundWindow(hWnd);
        }

        if (g_elevatedWindows.size() == elevatedCount) {
            g_notReadyWindows.push_back(hWnd);
        }
    }

    StopWaitingForWindows();
    OrderRestoredWindows();

    g_orderChecks = 0;
    g_orderTimer = SetTimer(nullptr, 0, kOrderCheckIntervalMs, OrderTimerProc);
}

// Used if some of the windows aren't ready in time.
void CALLBACK ReadyTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    g_notReadyWindows.clear();
    RestorePendingWindows();
}

void CALLBACK WindowReadyProc(HWINEVENTHOOK,
                              DWORD,
                              HWND hWnd,
                              LONG,
                              LONG,
                              DWORD,
                              DWORD) {
    if (std::erase(g_notReadyWindows, hWnd) && g_notReadyWindows.empty()) {
        RestorePendingWindows();
    }
}

void RestoreWindows(MonitorState& state, IVirtualDesktopManager* manager) {
    StopOrderTimer();

    std::vector<HWND> windows;  // Topmost first.
    std::vector<HiddenWindow> remaining;
    for (auto const& window : state.hidden) {
        if (!IsSameWindow(window) || !IsIconic(window.hWnd)) {
            continue;
        }

        if (IsOnCurrentVirtualDesktop(manager, window.hWnd)) {
            windows.push_back(window.hWnd);
        } else {
            remaining.push_back(window);
        }
    }

    state.hidden = std::move(remaining);

    if (windows.empty()) {
        return;
    }

    // Let the apps activate their windows, or else Windows would highlight their
    // taskbar buttons instead.
    AllowSetForegroundWindow(ASFW_ANY);

    if (windows.size() > 1) {
        // The event is sent after an app has finished restoring its window.
        g_readyHook = SetWinEventHook(
            EVENT_SYSTEM_MINIMIZEEND, EVENT_SYSTEM_MINIMIZEEND, nullptr,
            WindowReadyProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    }

    // Forget the keys pressed before.
    IsUserSelectingWindow();

    g_pendingWindows = std::move(windows);
    RestorePendingWindows();
}

void ToggleDesktopOnMonitor(HMONITOR monitor) {
    MONITORINFOEX monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    if (!GetMonitorInfo(monitor, &monitorInfo)) {
        return;
    }

    auto& state = g_monitorStates[monitorInfo.szDevice];

    // The windows may still be changing their state after the previous click.
    constexpr ULONGLONG kMinClickIntervalMs = 400;
    ULONGLONG now = GetTickCount64();
    if (now - state.lastClickTime < kMinClickIntervalMs) {
        return;
    }
    state.lastClickTime = now;

    std::erase_if(state.refused, [](HiddenWindow const& window) {
        return !IsSameWindow(window);
    });

    auto windows = GetAppWindowsOnMonitor(monitor);
    std::erase_if(windows, [&state](HWND hWnd) {
        return std::any_of(state.refused.begin(), state.refused.end(),
                           [hWnd](HiddenWindow const& window) {
                               return window.hWnd == hWnd;
                           });
    });

    auto manager = winrt::try_create_instance<IVirtualDesktopManager>(
        CLSID_VirtualDesktopManager);

    Wh_Log(L"Monitor %s: %zu visible, %zu hidden", monitorInfo.szDevice,
           windows.size(), state.hidden.size());

    if (!windows.empty()) {
        MinimizeWindows(state, windows, manager.get());
    } else {
        RestoreWindows(state, manager.get());
    }
}

////////////////////////////////////////////////////////////////////////////////
// The button

void StartRetryTimer();

winrt::Windows::UI::Color ThemeColor(ElementTheme theme, BYTE alpha) {
    BYTE c = theme == ElementTheme::Light ? 0x00 : 0xFF;
    return {alpha, c, c, c};
}

struct ButtonBrushes {
    Media::SolidColorBrush line;
    Media::SolidColorBrush hover;
    Media::SolidColorBrush pressed;

    void Update(ElementTheme theme) const {
        line.Color(ThemeColor(theme, 0x80));
        hover.Color(ThemeColor(theme, 0x18));
        pressed.Color(ThemeColor(theme, 0x0C));
    }
};

// Hides the original button without changing its visibility, which is controlled
// by a Windows setting.
void HideOriginalButton(InjectedButton& state) {
    auto set = [&state](DependencyProperty const& property,
                        winrt::Windows::Foundation::IInspectable const& value) {
        state.originalProperties.push_back(
            {property, state.original.ReadLocalValue(property)});
        state.original.SetValue(property, value);
    };

    auto zero = winrt::box_value(0.0);
    set(FrameworkElement::MinWidthProperty(), zero);
    set(FrameworkElement::MaxWidthProperty(), zero);
    set(FrameworkElement::MinHeightProperty(), zero);
    set(FrameworkElement::MaxHeightProperty(), zero);
    set(UIElement::OpacityProperty(), zero);
    set(UIElement::IsHitTestVisibleProperty(), winrt::box_value(false));
}

void RestoreOriginalButton(InjectedButton const& state) {
    if (!state.original) {
        return;
    }

    state.original.UnregisterPropertyChangedCallback(
        UIElement::VisibilityProperty(), state.originalVisibilityToken);

    for (auto const& saved : state.originalProperties) {
        if (saved.localValue == DependencyProperty::UnsetValue()) {
            state.original.ClearValue(saved.property);
        } else {
            state.original.SetValue(saved.property, saved.localValue);
        }
    }
}

// If original isn't null, the new button replaces it.
void AddButton(Controls::Panel const& panel,
               HWND hTaskbarWnd,
               FrameworkElement const& original,
               winrt::hstring const& label) {
    InjectedButton state{};

    auto stackPanel = panel.try_as<Controls::StackPanel>();
    bool vertical =
        stackPanel &&
        stackPanel.Orientation() == Controls::Orientation::Vertical;

    ButtonBrushes brushes;
    Media::SolidColorBrush transparent{winrt::Windows::UI::Color{0, 0, 0, 0}};

    Shapes::Rectangle line;
    line.Width(vertical ? 16 : 1);
    line.Height(vertical ? 1 : 16);
    line.Fill(brushes.line);
    line.Opacity(g_settings.alwaysShowLine ? 1 : 0);

    Controls::Button button;
    button.Name(kButtonName);

    // Colors used by the default button template.
    auto resources = button.Resources();
    auto setResource = [&resources](PCWSTR key,
                                    Media::SolidColorBrush const& brush) {
        resources.Insert(winrt::box_value(winrt::hstring(key)), brush);
    };
    setResource(L"ButtonBackgroundPointerOver", brushes.hover);
    setResource(L"ButtonBackgroundPressed", brushes.pressed);

    button.Background(transparent);
    button.BorderThickness({});
    button.CornerRadius({});
    button.Padding({});
    button.Margin({});
    button.MinWidth(0);
    button.MinHeight(0);
    if (vertical) {
        button.Height(g_settings.buttonWidth);
    } else {
        button.Width(g_settings.buttonWidth);
    }
    button.HorizontalAlignment(HorizontalAlignment::Stretch);
    button.VerticalAlignment(VerticalAlignment::Stretch);
    button.HorizontalContentAlignment(HorizontalAlignment::Center);
    button.VerticalContentAlignment(VerticalAlignment::Center);
    button.IsTabStop(false);
    button.AllowFocusOnInteraction(false);
    button.Content(line);

    Controls::ToolTipService::SetToolTip(button, winrt::box_value(label));
    Automation::AutomationProperties::SetName(button, label);

    state.clickToken = button.Click([hTaskbarWnd](auto const&, auto const&) {
        // On the primary taskbar, this button is only used if all buttons are
        // independent.
        HMONITOR monitor =
            g_settings.behavior != Behavior::global
                ? MonitorFromWindow(hTaskbarWnd, MONITOR_DEFAULTTONULL)
                : nullptr;
        Wh_Log(L"Click, monitor %p", monitor);
        if (monitor) {
            ToggleDesktopOnMonitor(monitor);
        } else {
            ToggleDesktop();
        }
    });

    if (!g_settings.alwaysShowLine) {
        auto lineWeak = winrt::make_weak(line);
        state.pointerEnteredToken =
            button.PointerEntered([lineWeak](auto const&, auto const&) {
                if (auto line = lineWeak.get()) {
                    line.Opacity(1);
                }
            });
        state.pointerExitedToken =
            button.PointerExited([lineWeak](auto const&, auto const&) {
                if (auto line = lineWeak.get()) {
                    line.Opacity(0);
                }
            });
    }

    state.themeChangedToken = button.ActualThemeChanged(
        [brushes](FrameworkElement const& sender, auto const&) {
            brushes.Update(sender.ActualTheme());
        });

    // The tray can be rebuilt by explorer, in which case the button is gone and
    // has to be added to the new one.
    state.unloadedToken = button.Unloaded([](auto const&, auto const&) {
        Wh_Log(L"Button unloaded");
        StartRetryTimer();
    });

    // The tray is a grid with a column per item on older builds, and a stack
    // panel on newer ones.
    auto children = panel.Children();
    uint32_t position = children.Size();
    if (original) {
        if (children.IndexOf(original, position)) {
            position++;
        }
        Controls::Grid::SetColumn(button, Controls::Grid::GetColumn(original));
    } else if (auto grid = panel.try_as<Controls::Grid>()) {
        Controls::ColumnDefinition column;
        column.Width({1, GridUnitType::Auto});
        auto columns = grid.ColumnDefinitions();
        Controls::Grid::SetColumn(button, (int)columns.Size());
        columns.Append(column);
        state.column = column;
    }

    state.button = winrt::make_weak(button);

    state.original = original;

    children.InsertAt(position, button);
    g_buttons->push_back(state);

    // Last, so that the original button stays if adding the new one failed, and
    // so that the callback is always removed when the mod is unloaded.
    if (original) {
        auto& addedState = g_buttons->back();

        // Follow the Windows setting which hides the original button.
        button.Visibility(original.Visibility());
        addedState.originalVisibilityToken =
            original.RegisterPropertyChangedCallback(
                UIElement::VisibilityProperty(),
                [buttonWeak = state.button](DependencyObject const& sender,
                                            auto const&) {
                    auto button = buttonWeak.get();
                    auto original = sender.try_as<UIElement>();
                    if (button && original) {
                        button.Visibility(original.Visibility());
                    }
                });

        HideOriginalButton(addedState);
    }

    brushes.Update(button.ActualTheme());
}

// Returns true if there's nothing left to do for this taskbar.
bool EnsureButton(HWND hTaskbarWnd, bool primary) {
    auto xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd, primary);
    auto content = xamlRoot ? xamlRoot.Content() : nullptr;
    if (!content) {
        return false;
    }

    auto trayElement = FindDescendantByName(content, L"SystemTrayFrameGrid", 12);
    if (!trayElement) {
        return false;
    }

    auto panel = trayElement.try_as<Controls::Panel>();
    if (!panel) {
        Wh_Log(L"Unsupported tray element: %s",
               winrt::get_class_name(trayElement).c_str());
        return true;
    }

    for (auto const& child : panel.Children()) {
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == kButtonName) {
            return true;
        }
    }

    FrameworkElement original = nullptr;
    if (primary) {
        original = FindDescendantByName(panel, L"ShowDesktopStack", 1);
        if (!original) {
            return false;
        }
    }

    auto label = GetOriginalButtonLabel();
    if (label.empty()) {
        // The original button may not be created yet.
        if (g_retryCount < kMaxLabelRetries) {
            return false;
        }

        label = L"Show desktop";
    }

    AddButton(panel, hTaskbarWnd, original, label);
    Wh_Log(L"Added a button to taskbar %p (%s): %s", hTaskbarWnd,
           winrt::get_class_name(panel).c_str(), label.c_str());
    return true;
}

void RemoveButtons() {
    for (auto const& state : *g_buttons) {
        try {
            RestoreOriginalButton(state);

            auto button = state.button.get();
            if (!button) {
                continue;
            }

            button.Click(state.clickToken);
            button.ActualThemeChanged(state.themeChangedToken);
            button.Unloaded(state.unloadedToken);
            if (state.pointerEnteredToken) {
                button.PointerEntered(state.pointerEnteredToken);
                button.PointerExited(state.pointerExitedToken);
            }
            Controls::ToolTipService::SetToolTip(button, nullptr);

            auto panel = button.Parent().try_as<Controls::Panel>();
            if (!panel) {
                continue;
            }

            uint32_t index;
            if (panel.Children().IndexOf(button, index)) {
                panel.Children().RemoveAt(index);
            }

            // Only the last column can be removed without moving the items of
            // other mods. An empty automatic column takes no space.
            auto grid = panel.try_as<Controls::Grid>();
            auto column = state.column;
            if (grid && column) {
                auto columns = grid.ColumnDefinitions();
                if (columns.IndexOf(column, index) &&
                    index + 1 == columns.Size()) {
                    columns.RemoveAt(index);
                }
            }
        } catch (...) {
            Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult());
        }
    }

    g_buttons->clear();
}

// Returns true if all taskbars that need a button have one.
bool EnsureAllButtons() {
    std::erase_if(*g_buttons, [](InjectedButton const& state) {
        if (state.button.get()) {
            return false;
        }

        try {
            RestoreOriginalButton(state);
        } catch (...) {
            Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult());
        }

        return true;
    });

    bool allDone = true;

    // Secondary taskbars are created on the primary taskbar's thread.
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR className[32];
            if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
                return TRUE;
            }

            bool primary = _wcsicmp(className, L"Shell_TrayWnd") == 0;
            if (primary ? g_settings.behavior != Behavior::independentAll
                        : _wcsicmp(className, L"Shell_SecondaryTrayWnd") != 0) {
                return TRUE;
            }

            bool done = false;
            try {
                done = EnsureButton(hWnd, primary);
            } catch (...) {
                Wh_Log(L"Error %08X", (DWORD)winrt::to_hresult());
            }

            if (!done) {
                *reinterpret_cast<bool*>(lParam) = false;
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&allDone));

    return allDone;
}

////////////////////////////////////////////////////////////////////////////////
// When to add the button

void StopRetryTimer() {
    if (g_retryTimer) {
        KillTimer(nullptr, g_retryTimer);
        g_retryTimer = 0;
    }
}

void CALLBACK RetryTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    if (g_unloading || EnsureAllButtons()) {
        StopRetryTimer();
    } else if (++g_retryCount >= kMaxRetries) {
        Wh_Log(L"Giving up, the tray element wasn't found");
        StopRetryTimer();
    }
}

void StartRetryTimer() {
    if (g_unloading) {
        return;
    }

    g_retryCount = 0;
    if (!g_retryTimer) {
        g_retryTimer =
            SetTimer(nullptr, 0, kRetryIntervalMs, RetryTimerProc);
    }
}

// Called when a secondary taskbar is created: on explorer startup, and when a
// monitor is connected.
using CSecondaryTray_InitModelAndHost_t = void(WINAPI*)(void* pThis,
                                                        void* taskbarModel);
CSecondaryTray_InitModelAndHost_t CSecondaryTray_InitModelAndHost_Original;
void WINAPI CSecondaryTray_InitModelAndHost_Hook(void* pThis,
                                                 void* taskbarModel) {
    Wh_Log(L">");

    CSecondaryTray_InitModelAndHost_Original(pThis, taskbarModel);

    StartRetryTimer();
}

using RunFromWindowThreadProc_t = void (*)();

void RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc();
        return;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    ((RunFromWindowThreadProc_t)cwp->lParam)();
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed, error %u", GetLastError());
        return;
    }

    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)proc);

    UnhookWindowsHookEx(hook);
}

void LoadSettings() {
    auto behavior = WindhawkUtils::StringSetting::make(L"behavior");
    g_settings.behavior = Behavior::global;
    if (wcscmp(behavior, L"independentSecondary") == 0) {
        g_settings.behavior = Behavior::independentSecondary;
    } else if (wcscmp(behavior, L"independentAll") == 0) {
        g_settings.behavior = Behavior::independentAll;
    }

    g_settings.alwaysShowLine = Wh_GetIntSetting(L"alwaysShowLine");
    g_settings.buttonWidth =
        std::clamp(Wh_GetIntSetting(L"buttonWidth"), 4, 100);
}

// Removes the buttons, and adds them again with the current settings unless the
// mod is being unloaded.
void ApplySettings() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        // Not the taskbar process, or the taskbar isn't created yet.
        LoadSettings();
        return;
    }

    RunFromWindowThread(hTaskbarWnd, [] {
        StopRetryTimer();
        StopOrderTimer();
        RemoveButtons();

        if (g_unloading) {
            g_buttons.reset();
            return;
        }

        // Loaded here, since the settings are used on the taskbar thread.
        LoadSettings();
        if (!EnsureAllButtons()) {
            StartRetryTimer();
        }
    });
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
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(public: virtual void __cdecl CSecondaryTray::InitModelAndHost(struct winrt::WindowsUdk::UI::Shell::TaskbarModel))"},
            &CSecondaryTray_InitModelAndHost_Original,
            CSecondaryTray_InitModelAndHost_Hook,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    return HookTaskbarDllSymbols();
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    ApplySettings();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;
    ApplySettings();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    ApplySettings();
}
