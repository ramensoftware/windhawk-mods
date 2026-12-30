// ==WindhawkMod==
// @id              hide-lockscreen-add-widget-button
// @name            Hide Lock Screen Add Widget Button
// @description     Hides the "+" Add widget button on the Windows lock screen
// @version         1.1.0
// @author          vorob1y
// @github          https://github.com/vorob2yy
// @license         GPL-3.0
// @include         LockApp.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Lock Screen Add Widget Button

Hides the "+" Add widget button on the Windows 11 lock screen. Widgets already
pinned to the lock screen, the clock, media controls and status icons are left
alone. Only the button that opens the widget picker is collapsed.

## Before / After

| Before | After |
| :---: | :---: |
| [![Before: Add widget button visible on the lock screen](https://i.imgur.com/cfhsjRal.png)](https://i.imgur.com/cfhsjRa.png) | [![After: Add widget button hidden on the lock screen](https://i.imgur.com/w71Xv1Yl.png)](https://i.imgur.com/w71Xv1Y.png) |

Click an image for the full 1920x1200 screenshot. The custom clock, wallpaper and
status icons are untouched; only the bottom-center Add widget button is gone.

## How it works

The button is the `AddButton` element inside `WidgetsContainer` in the lock
screen widget canvas (`LockApp.exe`, `LockCanvasView.dll`). It is matched by
`x:Name` and parent, not by `x:Uid="LockScreenAddButton"` (that is only the
localized resource key). If a Windows update renames the element, the mod logs
once when the button is still missing with the lock screen visible, and changes
nothing.

The mod is event-driven. As soon as the lock screen `CoreWindow` exists, even
while hidden, it runs one attach pass on the UI thread, finds the button, and
collapses it before the lock screen is presented (this avoids the `Win+L`
flash). It then subscribes to the button's `Visibility` property and
re-collapses it whenever Windows makes it visible again. While the button is
not in the tree yet, a temporary `LayoutUpdated` handler looks for it. If the
lock screen rebuilds its tree, the button's `Unloaded` event and the window's
`VisibilityChanged` event re-arm the lookup. All handlers and property
callbacks are unregistered on unload; they belong only to this mod and do not
affect other mods' callbacks. No periodic tree scans or message hooks run
while the button is tracked.

Only the matched `AddButton` is modified. The mod stores a weak reference to
it (never a strong reference), so lock screen shutdown and mod unload cannot
release XAML objects on the wrong thread. The button is restored to Visible
when the mod is disabled, uninstalled, or the setting is turned off.

## Compatibility with Lock Screen Clock Styler

Verified against Lock Screen Clock Styler 3.2.0, including its default
"Hide Default Widgets" setting. That option collapses the stock MSN weather,
sports and news widget areas (`LockWidgetCanvas`, `DetailTextPanel`,
`AdaptiveCardDetailContainer`); it does not hide the "+" Add widget button.
Both mods can run together: Clock Styler handles the clock and stock widget
areas, while this mod hides only `Button#AddButton` inside
`StackPanel#WidgetsContainer` and leaves pinned widgets, media controls and
status icons alone. Other lock screen mods that style the clock, media
controls or status icons are unaffected.

## Requirements

Requires `LockApp.exe` to be running, which it is after the lock screen has been
shown at least once. After installing or updating the mod, restart LockApp or
reboot/lock once so the new DLL is loaded.

## Settings

- **Hide "Add widget" button** (`hideAddButton`, default `true`) - collapses the
  button while the mod is enabled. Turning the setting off restores the button
  immediately.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideAddButton: true
  $name: Hide "Add widget" button
  $description: Collapses the "+" button on the lock screen that opens the widget picker.
*/
// ==/WindhawkModSettings==

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <atomic>

using namespace winrt;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;

namespace {
// XAML x:Name of the "+" button and its parent StackPanel in LockWidgetCanvas.xaml.
// LockScreenAddButton is only the x:Uid (resource key), not the element name.
constexpr PCWSTR kButtonName = L"AddButton";
constexpr PCWSTR kButtonContainerName = L"WidgetsContainer";
constexpr int kMaxTreeDepth = 96;
constexpr int kMaxTreeNodes = 20000;
// LayoutUpdated fires every layout pass while the button is not tracked yet.
// Throttle the bounded tree walk so rapid layout changes cannot turn into a
// scan loop.
constexpr ULONGLONG kLayoutScanMinIntervalMs = 50;
// Waiting for the lock screen CoreWindow to exist. Kept short so a freshly
// created LockApp CoreWindow is caught before the lock screen is presented.
constexpr DWORD kWindowSearchIntervalMs = 25;
// Retrying the UI-thread attach until Window::Current().Content() is ready.
// Short during startup so the button is caught before presentation, then
// backed off in case the window exists without usable content for a long time.
constexpr DWORD kAttachRetryFastMs = 25;
constexpr DWORD kAttachRetrySlowMs = 250;
constexpr ULONGLONG kAttachFastWindowMs = 5000;
// While attached, the worker only wakes to notice CoreWindow destruction. This
// never touches the UI thread or walks the visual tree.
constexpr DWORD kWindowHealthCheckMs = 250;
// Visible lock screen without finding the button before logging once.
constexpr ULONGLONG kNotFoundLogAfterMs = 10000;
}  // namespace

// Settings and worker state. Written from Windhawk threads, read from the UI thread.
static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_uninitializing{false};
static std::atomic<bool> g_hideAddButton{true};
static std::atomic<bool> g_uiAttached{false};
static std::atomic<HWND> g_uiWnd{nullptr};
static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_wakeEvent = nullptr;

// UI-thread-only state. Only weak references are kept in globals, so their
// destruction is safe from any thread during exit or unload.
static winrt::weak_ref<FrameworkElement> g_hiddenButton;
static winrt::weak_ref<FrameworkElement> g_layoutContent;
static int64_t g_visibilityToken = 0;
static winrt::event_token g_unloadedToken{};
static winrt::event_token g_layoutToken{};
static winrt::event_token g_windowVisibilityToken{};
static bool g_hasVisibilityToken = false;
static bool g_hasUnloadedToken = false;
static bool g_hasLayoutToken = false;
static bool g_hasWindowVisibilityToken = false;
static bool g_inApply = false;
static bool g_loggedNotFound = false;
static bool g_loggedTreeError = false;
static bool g_loggedAttachError = false;
static ULONGLONG g_lastLayoutScanTick = 0;
static ULONGLONG g_noButtonSinceTick = 0;

static void LoadSettings() {
    g_hideAddButton.store(Wh_GetIntSetting(L"hideAddButton") != 0);
}

// The "+" button is Button#AddButton, the direct child of StackPanel#WidgetsContainer.
// Checking the parent keeps an unrelated AddButton inside widget content out.
static bool IsLockScreenAddButton(FrameworkElement const& element) {
    try {
        if (element.Name() != kButtonName) {
            return false;
        }
        auto parent = VisualTreeHelper::GetParent(element);
        auto parentElement = parent.try_as<FrameworkElement>();
        return parentElement && parentElement.Name() == kButtonContainerName;
    } catch (...) {
        return false;
    }
}

// Walks the visual tree under the lock screen root and returns the first
// matching add widget button. Bounded in both depth and node count.
static FrameworkElement FindAddButton(DependencyObject const& node,
                                      int& budget,
                                      int depth) {
    if (!node || budget <= 0 || depth > kMaxTreeDepth) {
        return nullptr;
    }
    --budget;

    if (auto element = node.try_as<FrameworkElement>()) {
        if (IsLockScreenAddButton(element)) {
            return element;
        }
    }

    int childCount = 0;
    try {
        childCount = VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return nullptr;
    }

    for (int i = 0; i < childCount && budget > 0; ++i) {
        try {
            if (auto found = FindAddButton(VisualTreeHelper::GetChild(node, i),
                                           budget, depth + 1)) {
                return found;
            }
        } catch (...) {
        }
    }
    return nullptr;
}

static void ClearHiddenButtonRef() {
    g_hiddenButton = winrt::weak_ref<FrameworkElement>{};
}

static void RevokeButtonSubscriptions(FrameworkElement const& button) {
    try {
        if (g_hasUnloadedToken) {
            button.Unloaded(g_unloadedToken);
        }
    } catch (...) {
    }
    g_hasUnloadedToken = false;

    try {
        if (g_hasVisibilityToken) {
            button.UnregisterPropertyChangedCallback(UIElement::VisibilityProperty(),
                                                     g_visibilityToken);
        }
    } catch (...) {
    }
    g_hasVisibilityToken = false;
}

static void StopLayoutWatcher() {
    if (g_hasLayoutToken) {
        try {
            if (auto content = g_layoutContent.get()) {
                content.LayoutUpdated(g_layoutToken);
            }
        } catch (...) {
        }
    }
    g_hasLayoutToken = false;
    g_layoutContent = winrt::weak_ref<FrameworkElement>{};
}

static void RevokeWindowSubscription() {
    if (g_hasWindowVisibilityToken) {
        try {
            if (auto window = Window::Current()) {
                window.VisibilityChanged(g_windowVisibilityToken);
            }
        } catch (...) {
        }
    }
    g_hasWindowVisibilityToken = false;
}

// Must run on the lock screen UI thread. Restores the button this mod collapsed
// (if it is still attached) and unregisters every handler tied to it.
static void RestoreTrackedButtonOnUiThread() {
    if (auto button = g_hiddenButton.get()) {
        RevokeButtonSubscriptions(button);
        try {
            // A detached element is no longer on screen; just drop the reference.
            if (VisualTreeHelper::GetParent(button)) {
                button.Visibility(Visibility::Visible);
            }
        } catch (...) {
        }
        Wh_Log(L"Restored the lock screen add widget button.");
    }
    ClearHiddenButtonRef();
    g_hasVisibilityToken = false;
    g_hasUnloadedToken = false;
}

static void OnButtonUnloaded(FrameworkElement const& sender);
static void OnLayoutUpdated();
static void OnWindowVisibilityChanged();
static void RefreshOnUiThread();

// Watches layout passes only until the button is found. Revoked as soon as the
// button is tracked.
static void StartLayoutWatcher(FrameworkElement const& content) {
    if (g_hasLayoutToken) {
        if (auto current = g_layoutContent.get(); current && current == content) {
            return;
        }
    }
    StopLayoutWatcher();
    g_layoutContent = content;
    try {
        g_layoutToken =
            content.LayoutUpdated([](auto const&, auto const&) { OnLayoutUpdated(); });
        g_hasLayoutToken = true;
    } catch (...) {
    }
}

static void EnsureWindowSubscription(Window const& window) {
    if (g_hasWindowVisibilityToken) {
        return;
    }
    try {
        g_windowVisibilityToken = window.VisibilityChanged(
            [](auto const&, auto const&) { OnWindowVisibilityChanged(); });
        g_hasWindowVisibilityToken = true;
    } catch (...) {
    }
}

// Stores a weak reference to the button, collapses it, and subscribes to its
// Visibility property so every later attempt by Windows to show it is
// answered immediately. Must run on the lock screen UI thread.
static void TrackAndHideOnUiThread(FrameworkElement const& button) {
    StopLayoutWatcher();
    g_hiddenButton = button;
    try {
        g_visibilityToken = button.RegisterPropertyChangedCallback(
            UIElement::VisibilityProperty(),
            [](DependencyObject const& sender, DependencyProperty const&) {
                if (g_inApply || g_uninitializing.load() ||
                    !g_hideAddButton.load()) {
                    return;
                }
                g_inApply = true;
                try {
                    if (auto element = sender.try_as<FrameworkElement>();
                        element && element.Visibility() != Visibility::Collapsed) {
                        element.Visibility(Visibility::Collapsed);
                    }
                } catch (...) {
                }
                g_inApply = false;
            });
        g_hasVisibilityToken = true;
    } catch (...) {
    }
    try {
        g_unloadedToken = button.Unloaded(
            [](winrt::Windows::Foundation::IInspectable const& sender,
               RoutedEventArgs const&) {
                if (auto element = sender.try_as<FrameworkElement>()) {
                    OnButtonUnloaded(element);
                }
            });
        g_hasUnloadedToken = true;
    } catch (...) {
    }
    button.Visibility(Visibility::Collapsed);
    Wh_Log(L"Hidden LockScreen AddButton (event-driven).");
}

// Must run on the lock screen UI thread with g_inApply held. Also runs while
// the CoreWindow is hidden so the button is already collapsed before the lock
// screen is presented.
static void RefreshCore() {
    Window window{nullptr};
    try {
        window = Window::Current();
    } catch (...) {
        return;
    }
    if (!window) {
        return;
    }

    EnsureWindowSubscription(window);

    FrameworkElement content{nullptr};
    try {
        content = window.Content().try_as<FrameworkElement>();
    } catch (...) {
        return;
    }
    if (!content) {
        return;
    }
    g_uiAttached.store(true);

    if (!g_hideAddButton.load()) {
        StopLayoutWatcher();
        RestoreTrackedButtonOnUiThread();
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
        return;
    }

    if (auto button = g_hiddenButton.get()) {
        bool attached = false;
        try {
            attached = VisualTreeHelper::GetParent(button) != nullptr;
        } catch (...) {
        }
        if (attached) {
            try {
                if (button.Visibility() != Visibility::Collapsed) {
                    button.Visibility(Visibility::Collapsed);
                }
            } catch (...) {
            }
            g_noButtonSinceTick = 0;
            g_loggedNotFound = false;
            return;
        }
        // Windows detached the tracked button without an Unloaded event
        // reaching us. Drop the stale references and look for the new button.
        RevokeButtonSubscriptions(button);
        ClearHiddenButtonRef();
    }

    int budget = kMaxTreeNodes;
    FrameworkElement found = FindAddButton(content, budget, 0);
    if (found) {
        TrackAndHideOnUiThread(found);
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
        return;
    }

    StartLayoutWatcher(content);
    bool visible = false;
    if (HWND hwnd = g_uiWnd.load()) {
        visible = IsWindowVisible(hwnd) != 0;
    }
    if (visible) {
        ULONGLONG now = GetTickCount64();
        if (!g_noButtonSinceTick) {
            g_noButtonSinceTick = now;
        } else if (now - g_noButtonSinceTick >= kNotFoundLogAfterMs &&
                   !g_loggedNotFound) {
            g_loggedNotFound = true;
            Wh_Log(L"Lock screen is visible but Button#AddButton in "
                   L"StackPanel#WidgetsContainer was not found. "
                   L"The element may have been renamed in this Windows build; "
                   L"nothing was changed.");
        }
    } else {
        g_noButtonSinceTick = 0;
    }
}

static void RefreshOnUiThread() {
    if (g_inApply || g_uninitializing.load()) {
        return;
    }
    g_inApply = true;
    try {
        RefreshCore();
    } catch (winrt::hresult_error const& e) {
        if (!g_loggedTreeError) {
            g_loggedTreeError = true;
            Wh_Log(L"UI-thread error: %s", e.message().c_str());
        }
    } catch (...) {
        if (!g_loggedTreeError) {
            g_loggedTreeError = true;
            Wh_Log(L"UI-thread error: unknown");
        }
    }
    g_inApply = false;
}

// The tracked button left the visual tree (lock screen rebuild, window teardown).
// Drop its subscriptions and watch layout passes for the replacement button.
static void OnButtonUnloaded(FrameworkElement const& sender) {
    if (g_inApply || g_uninitializing.load()) {
        return;
    }
    auto tracked = g_hiddenButton.get();
    if (tracked && get_abi(tracked) != get_abi(sender)) {
        // A queued Unloaded from an older button must not clear the current one.
        return;
    }
    g_inApply = true;
    try {
        RevokeButtonSubscriptions(tracked ? tracked : sender);
        ClearHiddenButtonRef();
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
        if (g_hideAddButton.load()) {
            if (auto window = Window::Current()) {
                if (auto content = window.Content().try_as<FrameworkElement>()) {
                    StartLayoutWatcher(content);
                }
            }
        }
    } catch (...) {
    }
    g_inApply = false;
}

// Runs only while the button is not tracked yet. Throttled so rapid layout
// passes cannot turn into a full tree walk every frame.
static void OnLayoutUpdated() {
    if (g_inApply || g_uninitializing.load()) {
        return;
    }
    ULONGLONG now = GetTickCount64();
    if (g_lastLayoutScanTick &&
        now - g_lastLayoutScanTick < kLayoutScanMinIntervalMs) {
        return;
    }
    g_lastLayoutScanTick = now;
    RefreshOnUiThread();
}

static void OnWindowVisibilityChanged() {
    // The lock screen may rebuild its tree while hidden; rescan on every show.
    g_lastLayoutScanTick = 0;
    g_noButtonSinceTick = 0;
    RefreshOnUiThread();
}

struct FindCoreWindowResult {
    HWND visible = nullptr;
    HWND hidden = nullptr;
};

static BOOL CALLBACK EnumLockAppWindowProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }

    wchar_t cls[64] = L"";
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) == 0) {
        return TRUE;
    }
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
        return TRUE;
    }

    auto* result = reinterpret_cast<FindCoreWindowResult*>(lParam);
    if (IsWindowVisible(hwnd)) {
        result->visible = hwnd;
        return FALSE;
    }
    if (!result->hidden) {
        result->hidden = hwnd;
    }
    return TRUE;
}

// Runs proc on the thread that owns hWnd and returns after it has finished.
// Based on RunFromWindowThread from the Taskbar Labels for Windows 11 mod by
// m417z (GPL-3.0).
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID procParam;
};

static UINT g_runFromWindowThreadMsg = 0;

static LRESULT CALLBACK RunFromWindowThreadHookProc(int nCode,
                                                    WPARAM wParam,
                                                    LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_runFromWindowThreadMsg) {
            auto* param = reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            param->proc(param->procParam);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    if (!g_runFromWindowThreadMsg) {
        g_runFromWindowThreadMsg =
            RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    }

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHookProc,
                                   nullptr, threadId);
    if (!hook) {
        return false;
    }

    RunFromWindowThreadParam param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessageW(hWnd, g_runFromWindowThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));

    UnhookWindowsHookEx(hook);
    return true;
}

// One-time attach on the lock screen UI thread: subscribe to the window's
// VisibilityChanged event and run the initial lookup. Retried by the worker
// until Window::Current().Content() is ready.
static void WINAPI AttachOnUiThread(PVOID) {
    if (g_uninitializing.load()) {
        return;
    }
    g_inApply = true;
    try {
        // Drop anything left over from a previous lock screen window.
        StopLayoutWatcher();
        RevokeWindowSubscription();
        if (auto button = g_hiddenButton.get()) {
            RevokeButtonSubscriptions(button);
        }
        ClearHiddenButtonRef();
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
        g_lastLayoutScanTick = 0;

        RefreshCore();
    } catch (winrt::hresult_error const& e) {
        if (!g_loggedTreeError) {
            g_loggedTreeError = true;
            Wh_Log(L"Attach error: %s", e.message().c_str());
        }
    } catch (...) {
        if (!g_loggedTreeError) {
            g_loggedTreeError = true;
            Wh_Log(L"Attach error: unknown");
        }
    }
    g_inApply = false;
}

// Runs on the lock screen UI thread after the setting changed.
static void WINAPI SettingsChangedOnUiThread(PVOID) {
    if (g_uninitializing.load()) {
        return;
    }
    g_lastLayoutScanTick = 0;
    g_noButtonSinceTick = 0;
    g_loggedNotFound = false;
    RefreshOnUiThread();
}

// Runs on the lock screen UI thread during unload: unregister every handler
// and restore the button before the DLL goes away.
static void WINAPI TeardownOnUiThread(PVOID) {
    g_inApply = true;
    StopLayoutWatcher();
    RevokeWindowSubscription();
    RestoreTrackedButtonOnUiThread();
    g_uiAttached.store(false);
    g_inApply = false;
}

static DWORD WINAPI WorkerThread(LPVOID) {
    ULONGLONG unattachedSince = 0;
    while (!g_stop.load()) {
        HWND hwnd = g_uiWnd.load();
        if (hwnd && !IsWindow(hwnd)) {
            // LockApp destroyed its CoreWindow. Window is hidden or recreated
            // later; wait for the next one instead of touching dead handles.
            Wh_Log(L"The lock screen window disappeared; waiting for the next one.");
            g_uiWnd.store(nullptr);
            g_uiAttached.store(false);
            unattachedSince = 0;
            hwnd = nullptr;
        }

        if (hwnd) {
            if (!g_uiAttached.load()) {
                // Window exists but Window::Current().Content() was not ready
                // yet. Retry the UI-thread attach shortly.
                ULONGLONG now = GetTickCount64();
                if (!unattachedSince) {
                    unattachedSince = now;
                }
                if (!RunFromWindowThread(hwnd, AttachOnUiThread, nullptr)) {
                    if (!g_loggedAttachError) {
                        g_loggedAttachError = true;
                        Wh_Log(L"Failed to run the attach pass on UI thread %u (hwnd=%p).",
                               GetWindowThreadProcessId(hwnd, nullptr), hwnd);
                    }
                }
                DWORD retryMs = now - unattachedSince < kAttachFastWindowMs
                                    ? kAttachRetryFastMs
                                    : kAttachRetrySlowMs;
                if (WaitForSingleObject(g_stopEvent, retryMs) == WAIT_OBJECT_0) {
                    break;
                }
                continue;
            }
            unattachedSince = 0;

            // Attached. Nothing to do until the setting changes or LockApp
            // destroys its CoreWindow.
            HANDLE waits[2] = {g_stopEvent, g_wakeEvent};
            DWORD wr = WaitForMultipleObjects(2, waits, FALSE,
                                              kWindowHealthCheckMs);
            if (wr == WAIT_OBJECT_0) {
                break;
            }
            if (wr == WAIT_OBJECT_0 + 1 && IsWindow(hwnd)) {
                RunFromWindowThread(hwnd, SettingsChangedOnUiThread, nullptr);
            }
            continue;
        }

        unattachedSince = 0;
        // Attach the CoreWindow as soon as it exists, even while hidden, so
        // the button can be collapsed before the lock screen is presented. A
        // visible CoreWindow is preferred if LockApp ever has more than one.
        FindCoreWindowResult result;
        EnumWindows(EnumLockAppWindowProc, reinterpret_cast<LPARAM>(&result));
        HWND found = result.visible ? result.visible : result.hidden;
        if (found) {
            g_uiWnd.store(found);
            g_uiAttached.store(false);
            continue;
        }
        if (WaitForSingleObject(g_stopEvent, kWindowSearchIntervalMs) ==
            WAIT_OBJECT_0) {
            break;
        }
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_stop.store(false);
    g_uninitializing.store(false);
    g_uiAttached.store(false);
    g_uiWnd.store(nullptr);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent) {
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_wakeEvent) {
            CloseHandle(g_wakeEvent);
            g_wakeEvent = nullptr;
        }
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    g_uninitializing.store(true);
    g_stop.store(true);
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_wakeEvent) {
        SetEvent(g_wakeEvent);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_wakeEvent) {
        CloseHandle(g_wakeEvent);
        g_wakeEvent = nullptr;
    }

    HWND hwnd = g_uiWnd.load();
    if (hwnd && IsWindow(hwnd)) {
        if (!RunFromWindowThread(hwnd, TeardownOnUiThread, nullptr)) {
            Wh_Log(L"Failed to run teardown on the UI thread; dropping weak references.");
            ClearHiddenButtonRef();
            g_layoutContent = winrt::weak_ref<FrameworkElement>{};
        }
    } else {
        // The lock screen window is already gone; weak references are safe to
        // drop from any thread.
        ClearHiddenButtonRef();
        g_layoutContent = winrt::weak_ref<FrameworkElement>{};
    }
    g_uiWnd.store(nullptr);
    g_uiAttached.store(false);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_wakeEvent) {
        SetEvent(g_wakeEvent);
    }
}
