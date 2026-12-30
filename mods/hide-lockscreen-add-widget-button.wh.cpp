// ==WindhawkMod==
// @id              hide-lockscreen-add-widget-button
// @name            Hide Lock Screen Add Widget Button
// @description     Hides the "+" Add widget button on the Windows lock screen
// @version         1.0.4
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
that it cannot find the button after the lock screen has been visible for 10
seconds, and changes nothing.

The lock screen `CoreWindow` is hooked as soon as it exists, even while hidden,
and the button is collapsed before the lock screen is presented to avoid the
`Win+L` flash. On startup, visibility changes and setting changes, the tree is
scanned every 16 ms (for up to 5 seconds) until the button is found. After that,
fast ticks only re-collapse the tracked button and the full visual tree is
re-checked every 500 ms. If the tracked button detaches because the lock screen
recreated its tree, fast scanning re-arms.

No XAML property callbacks are registered and no other visual-tree element is
modified, so other lock screen mods keep working. The button is restored when
the mod is disabled, uninstalled, or the setting is turned off.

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

#include <algorithm>
#include <atomic>
#include <vector>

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
// Steady maintenance checks once the button is hidden.
constexpr ULONGLONG kSteadyScanIntervalMs = 500;
// Frame-rate checks while the window is starting up or changing visibility and
// the button has not been found yet, so it is collapsed before the first frame.
constexpr ULONGLONG kFastScanIntervalMs = 16;
constexpr ULONGLONG kFastScanWindowMs = 5000;
// Visible lock screen without finding the button before logging once.
constexpr ULONGLONG kNotFoundLogAfterMs = 10000;
}  // namespace

// Settings and worker state. Written from Windhawk threads, read from the UI thread.
static std::atomic<bool> g_stop{false};
static std::atomic<bool> g_uninitializing{false};
static std::atomic<bool> g_hideAddButton{true};
static std::atomic<bool> g_dirty{false};
static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;
static HHOOK g_hook = nullptr;
static HWND g_uiWnd = nullptr;
static ULONGLONG g_lastTickTick = 0;
static ULONGLONG g_lastFullScanTick = 0;
static ULONGLONG g_fastScanUntil = 0;
static ULONGLONG g_noButtonSinceTick = 0;
static bool g_haveVisibilitySample = false;
static bool g_lastWindowVisible = false;

// UI-thread-only state. Elements this mod collapsed, so they can be restored.
// Only the lock screen AddButton is ever stored here; no callbacks or handlers
// are attached, so other lock screen mods share the tree without interference.
static std::vector<FrameworkElement> g_hidden;
static bool g_loggedNotFound = false;
static bool g_loggedHookError = false;
static bool g_inApply = false;
static bool g_loggedInstallError = false;

static void LoadSettings() {
    g_hideAddButton.store(Wh_GetIntSetting(L"hideAddButton") != 0);
}

static bool SameElement(FrameworkElement const& a, FrameworkElement const& b) {
    return get_abi(a) == get_abi(b);
}

static void RestoreHiddenButtons() {
    for (auto const& element : g_hidden) {
        try {
            // A detached element is no longer on screen; just drop the reference.
            if (element && VisualTreeHelper::GetParent(element)) {
                element.Visibility(Visibility::Visible);
            }
        } catch (...) {
        }
    }
    if (!g_hidden.empty()) {
        Wh_Log(L"Restored the lock screen add widget button (%zu element(s)).",
               g_hidden.size());
    }
    g_hidden.clear();
}

static void PruneDetachedButtons() {
    g_hidden.erase(
        std::remove_if(g_hidden.begin(), g_hidden.end(),
                       [](FrameworkElement const& element) {
                           try {
                               return !element ||
                                      !VisualTreeHelper::GetParent(element);
                           } catch (...) {
                               return true;
                           }
                       }),
        g_hidden.end());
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

// Walks the visual tree under the lock screen root and collects the add widget
// button. Bounded in both depth and node count.
static void CollectAddButtons(DependencyObject const& node,
                              std::vector<FrameworkElement>& found,
                              int& budget,
                              int depth) {
    if (!node || budget <= 0 || depth > kMaxTreeDepth) {
        return;
    }
    --budget;

    if (auto element = node.try_as<FrameworkElement>()) {
        if (IsLockScreenAddButton(element)) {
            found.push_back(element);
        }
    }

    int childCount = 0;
    try {
        childCount = VisualTreeHelper::GetChildrenCount(node);
    } catch (...) {
        return;
    }

    for (int i = 0; i < childCount && budget > 0; ++i) {
        try {
            CollectAddButtons(VisualTreeHelper::GetChild(node, i), found, budget,
                              depth + 1);
        } catch (...) {
        }
    }
}

// Re-collapses every tracked button that Windows flipped back to Visible, and
// drops references to detached elements. Cheap enough for the fast tick path.
static void ReapplyTrackedButtons() {
    PruneDetachedButtons();
    for (auto const& element : g_hidden) {
        try {
            if (element.Visibility() != Visibility::Collapsed) {
                element.Visibility(Visibility::Collapsed);
            }
        } catch (...) {
        }
    }
}

// Must run on the lock screen UI thread. Also runs while the CoreWindow is
// hidden so the button is already collapsed before the lock screen is shown.
// fullScan walks the visual tree; otherwise only the tracked button is
// re-collapsed so the UI thread is not walking the whole tree every frame.
static void ApplyOnUiThread(bool visible, bool fullScan) {
    if (!g_hideAddButton.load()) {
        RestoreHiddenButtons();
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
        return;
    }

    Window window{nullptr};
    try {
        window = Window::Current();
    } catch (...) {
        return;
    }
    if (!window) {
        return;
    }

    UIElement content{nullptr};
    try {
        content = window.Content();
    } catch (...) {
        return;
    }
    if (!content) {
        return;
    }

    if (!fullScan) {
        ReapplyTrackedButtons();
        return;
    }

    std::vector<FrameworkElement> found;
    int budget = kMaxTreeNodes;
    CollectAddButtons(content, found, budget, 0);

    bool hadTracked = !g_hidden.empty();
    PruneDetachedButtons();
    if (hadTracked && g_hidden.empty()) {
        // The lock screen recreated the tree. Go back to frame-rate scanning
        // until the new button is found.
        g_fastScanUntil = GetTickCount64() + kFastScanWindowMs;
    }
    ReapplyTrackedButtons();

    for (auto const& element : found) {
        bool tracked = false;
        for (auto const& hidden : g_hidden) {
            if (SameElement(hidden, element)) {
                tracked = true;
                break;
            }
        }
        if (tracked) {
            continue;
        }

        try {
            if (element.Visibility() == Visibility::Collapsed) {
                // Windows already hid it; leave it alone and untracked.
                continue;
            }
            element.Visibility(Visibility::Collapsed);
            g_hidden.push_back(element);
            Wh_Log(L"Hidden LockScreen AddButton (%zu element(s) tracked).",
                   g_hidden.size());
        } catch (...) {
        }
    }

    if (found.empty() && g_hidden.empty()) {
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
    } else {
        g_noButtonSinceTick = 0;
        g_loggedNotFound = false;
    }
}

// Reads the lock screen CoreWindow's current visibility. Returns false if the
// window is not ready yet; the caller continues scanning either way.
static bool IsLockScreenWindowVisible() {
    try {
        auto window = Window::Current();
        return window && window.Visible();
    } catch (...) {
        return false;
    }
}

// Runs inside the lock screen UI thread via the WH_GETMESSAGE hook.
static void ProcessHookTick() {
    if (g_inApply || g_uninitializing.load()) {
        return;
    }

    g_inApply = true;
    try {
        ULONGLONG now = GetTickCount64();
        bool visible = IsLockScreenWindowVisible();

        bool visibilityChanged =
            !g_haveVisibilitySample || visible != g_lastWindowVisible;
        if (visibilityChanged) {
            g_haveVisibilitySample = true;
            g_lastWindowVisible = visible;
            g_fastScanUntil = now + kFastScanWindowMs;
        }

        bool dirty = g_dirty.exchange(false);
        if (dirty) {
            g_fastScanUntil = now + kFastScanWindowMs;
        }

        // Full tree walk: immediately on settings/visibility change while the
        // button is not tracked, otherwise at the low maintenance rate. While
        // the button is tracked, fast ticks only re-collapse the tracked element.
        bool needFullScan =
            dirty || visibilityChanged || g_hidden.empty() ||
            now - g_lastFullScanTick >= kSteadyScanIntervalMs;
        ULONGLONG interval = now < g_fastScanUntil ? kFastScanIntervalMs
                                                    : kSteadyScanIntervalMs;
        if (visibilityChanged || dirty || now - g_lastTickTick >= interval) {
            g_lastTickTick = now;
            if (needFullScan) {
                g_lastFullScanTick = now;
            }
            ApplyOnUiThread(visible, needFullScan);
            g_loggedHookError = false;
        }
    } catch (winrt::hresult_error const& e) {
        if (!g_loggedHookError) {
            g_loggedHookError = true;
            Wh_Log(L"UI-thread error: %s", e.message().c_str());
        }
    } catch (...) {
        if (!g_loggedHookError) {
            g_loggedHookError = true;
            Wh_Log(L"UI-thread error: unknown");
        }
    }
    g_inApply = false;
}

static LRESULT CALLBACK GetMsgProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE) {
        ProcessHookTick();
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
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

static DWORD WINAPI WorkerThread(LPVOID) {
    while (!g_stop.load()) {
        if (g_hook) {
            if (g_uiWnd && IsWindow(g_uiWnd)) {
                // Keep the UI thread ticking so the scan runs even on a quiet lock screen.
                PostMessageW(g_uiWnd, WM_NULL, 0, 0);
            } else {
                // LockApp destroyed its CoreWindow. Drop the stale hook and wait for
                // the next one instead of posting to a dead handle.
                Wh_Log(L"The lock screen window disappeared; re-hooking on the next one.");
                UnhookWindowsHookEx(g_hook);
                g_hook = nullptr;
                g_uiWnd = nullptr;
                g_dirty.store(true);
                g_lastFullScanTick = 0;
            }
            if (WaitForSingleObject(g_stopEvent, 250) == WAIT_OBJECT_0) {
                break;
            }
            continue;
        }

        // Hook the CoreWindow as soon as it exists, even while hidden, so the
        // button can be collapsed before the lock screen is presented. A
        // visible CoreWindow is preferred if LockApp ever has more than one.
        FindCoreWindowResult result;
        EnumWindows(EnumLockAppWindowProc, reinterpret_cast<LPARAM>(&result));
        HWND found = result.visible ? result.visible : result.hidden;
        if (found) {
            DWORD tid = GetWindowThreadProcessId(found, nullptr);
            HHOOK hook =
                SetWindowsHookExW(WH_GETMESSAGE, GetMsgProc, nullptr, tid);
            if (hook) {
                g_uiWnd = found;
                g_hook = hook;
                g_dirty.store(true);
                g_loggedInstallError = false;
                Wh_Log(L"Installed WH_GETMESSAGE hook on UI thread %u (hwnd=%p, visible=%d).",
                       tid, found, IsWindowVisible(found) ? 1 : 0);
                // Trigger the first scan immediately instead of after a wait.
                PostMessageW(found, WM_NULL, 0, 0);
            } else if (!g_loggedInstallError) {
                g_loggedInstallError = true;
                Wh_Log(L"SetWindowsHookExW failed: %u", GetLastError());
            }
        }
        DWORD waitMs = found ? 250 : 25;
        if (WaitForSingleObject(g_stopEvent, waitMs) == WAIT_OBJECT_0) {
            break;
        }
    }
    return 0;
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

// Runs on the lock screen UI thread during unload: remove the hook and restore
// the button before the DLL goes away.
static void WINAPI TeardownOnUiThread(PVOID) {
    if (g_hook) {
        UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
    }
    RestoreHiddenButtons();
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_stop.store(false);
    g_uninitializing.store(false);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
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
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    if (g_hook && g_uiWnd) {
        if (!RunFromWindowThread(g_uiWnd, TeardownOnUiThread, nullptr)) {
            Wh_Log(L"Failed to run teardown on the UI thread; unhooking directly.");
            UnhookWindowsHookEx(g_hook);
            g_hook = nullptr;
        }
        g_uiWnd = nullptr;
    } else if (g_hook) {
        UnhookWindowsHookEx(g_hook);
        g_hook = nullptr;
        g_uiWnd = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    g_dirty.store(true);
}
