// ==WindhawkMod==
// @id              taskbar-tray-side
// @name            Taskbar Tray Side
// @description     Move the whole Windows 11 notification area to the left, with optional mirroring, while keeping centered taskbar apps in place.
// @version         1.3.4
// @author          sev
// @github          https://github.com/espensev
// @license         MIT
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Tray Side

Move the entire notification area to the left end of a horizontal Windows 11
taskbar. The hidden-icons arrow, app tray icons, system controls, clock and
Show desktop move together. Centered apps stay in the middle.

![The native right corner and the mirrored left corner of the taskbar](https://raw.githubusercontent.com/espensev/windhawk-mods/a23b96de1e5bfd1292617792af43d737c9647234/taskbar-tray-side-1.3.3.png)

**Tray side** selects Left or restores the Windows layout with Right. With
**Mirror tray internal order** on, Show desktop and the clock sit at the outer
left and the hidden-icons arrow sits toward the apps. Text and icons
stay upright. Turn mirroring off to keep the usual item order on the left.

On newer taskbars, the tray stays on the right if the app buttons occupy the
left end. **Move shell flyouts with the tray** places Quick Settings and
Notification Center beside the tray on displays where Windows exposes its
native tray position. On other displays Windows chooses the flyout position.

On supported left-to-right layouts, Notification Center (Win+N) slides in
from the left when placed there and returns to that edge when dismissed.
This works with either tray icon order and respects disabled animations.

If you use Windows 11 Notification Center Styler, a fixed positive
`Translation.X` on the page, its presenter, `RootGrid` or `RootContent`
can shift the open panel to the left. Remove that style or turn off
**Move shell flyouts with the tray** to keep the native animation.

[Taskbar Clock to Left](https://windhawk.net/mods/taskbar-clock-to-left) moves
the clock on its own. Use Taskbar Tray Side to move the whole notification
area and its hidden-icons overflow. If you use
[Shell Flyout Positions](https://windhawk.net/mods/shell-flyout-positions)
for Quick Settings or Notification Center, turn **Move shell flyouts with
the tray** off here so that mod controls those panels.

If you used a local copy of Taskbar Tray Side, disable it before enabling the
catalog version. Both copies control the same notification area. If the tray
is still offset after disabling an older local copy, restart Explorer.

The mod has not been tested with right-to-left display languages.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- side: left
  $name: Tray side
  $description: >-
    Left places the tray cluster on the left edge and keeps the
    centered app buttons in the middle. Right restores the Windows layout.
  $options:
  - left: Left
  - right: Right
- mirror: true
  $name: Mirror tray internal order (left side)
  $description: >-
    When Tray side is Left, reverses the tray's internal item order so Show
    desktop and a left-aligned clock sit at the outer left corner while the
    hidden-icons chevron sits inward, without mirroring icons or text.
- moveShellFlyouts: true
  $name: Move shell flyouts with the tray
  $description: >-
    Place Quick Settings and Notification Center beside the left-hand tray.
    Turn this off to use Windows or another mod for those two panels.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <dwmapi.h>
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// BEGIN UI DISPATCH LIFETIME
namespace UiDispatch {

    using Token = uintptr_t;
    using WorkCallback = void (*)(uintptr_t kind, uintptr_t key);
    using RestoreCallback = void (*)();

    namespace {

        struct Work {
            uintptr_t kind;
            uintptr_t key;
        };

        struct Endpoint {
            Token token = 0;
            DWORD threadId = 0;
            HANDLE thread = nullptr;
            HANDLE readyEvent = nullptr;
            HWND window = nullptr;
            bool ready = false;
            bool wakePosted = false;
            bool restoreIssued = false;
            // Only touched by the owning UI thread. Covers every WndProc frame,
            // including a stop request delivered during a nested message pump.
            unsigned depth = 0;
            std::deque<Work> pending;

            ~Endpoint() {
                // Process-exit cleanup must not wait, dispatch, or destroy UI objects.
                if (readyEvent) CloseHandle(readyEvent);
                if (thread) CloseHandle(thread);
            }
        };

        std::mutex g_lock;
        std::mutex g_stopLock;
        std::vector<std::unique_ptr<Endpoint>> g_endpoints;
        Token g_nextToken = 1;
        HMODULE g_instance = nullptr;
        ATOM g_class = 0;
        UINT g_wakeMessage = 0;
        UINT g_stopMessage = 0;
        bool g_stopping = false;
        WorkCallback g_work = nullptr;
        RestoreCallback g_restore = nullptr;
        constexpr LRESULT kStopped = 0x54545331;

        // g_lock must be held. PostMessage is asynchronous and cannot call WndProc.
        bool WakeLocked(Endpoint& endpoint) {
            if (g_stopping || !endpoint.window || endpoint.pending.empty() ||
                endpoint.wakePosted) {
                return true;
            }
            if (!PostMessageW(endpoint.window, g_wakeMessage, endpoint.token, 0)) {
                return false;
            }
            endpoint.wakePosted = true;
            return true;
        }

        struct WindowCall {
            Endpoint& endpoint;
            explicit WindowCall(Endpoint& value) : endpoint(value) { ++endpoint.depth; }
            ~WindowCall() {
                if (--endpoint.depth == 0) {
                    std::lock_guard<std::mutex> lock(g_lock);
                    // A nested pump may consume the wake while a callback is active.
                    // Rearm only when that outer callback is returning; reposting in
                    // the nested handler itself would keep PeekMessage spinning.
                    WakeLocked(endpoint);
                }
            }
        };

        LRESULT CALLBACK WindowProc(HWND window, UINT message,
            WPARAM wParam, LPARAM lParam) {
            Endpoint* endpoint = reinterpret_cast<Endpoint*>(
                GetWindowLongPtrW(window, GWLP_USERDATA));
            if (message == WM_NCCREATE) {
                auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
                endpoint = static_cast<Endpoint*>(create->lpCreateParams);
                SetWindowLongPtrW(window, GWLP_USERDATA,
                    reinterpret_cast<LONG_PTR>(endpoint));
                std::lock_guard<std::mutex> lock(g_lock);
                endpoint->window = window;
            }
            if (!endpoint) {
                return DefWindowProcW(window, message, wParam, lParam);
            }

            WindowCall call(*endpoint);
            if (message == g_wakeMessage && wParam == endpoint->token) {
                Work item{};
                WorkCallback callback = nullptr;
                {
                    std::lock_guard<std::mutex> lock(g_lock);
                    endpoint->wakePosted = false;
                    if (g_stopping) {
                        endpoint->pending.clear();
                        return 0;
                    }
                    if (endpoint->depth != 1 || endpoint->pending.empty()) {
                        return 0;
                    }
                    item = endpoint->pending.front();
                    endpoint->pending.pop_front();
                    callback = g_work;
                }
                // Callers log their own errors. An exception must never cross USER32.
                try {
                    if (callback) callback(item.kind, item.key);
                }
                catch (...) {
                }
                return 0;
            }

            if (message == g_stopMessage && wParam == endpoint->token) {
                RestoreCallback callback = nullptr;
                {
                    std::lock_guard<std::mutex> lock(g_lock);
                    if (!g_stopping || endpoint->depth != 1) {
                        return 0;
                    }
                    endpoint->pending.clear();
                    endpoint->wakePosted = false;
                    if (!endpoint->restoreIssued) {
                        endpoint->restoreIssued = true;
                        callback = g_restore;
                    }
                }
                try {
                    if (callback) callback();
                }
                catch (...) {
                }
                // DestroyWindow executes the final window callbacks on this thread.
                // kStopped is observed only after this entire WndProc returns through
                // USER32 to the synchronous SendMessage caller.
                return DestroyWindow(window) ? kStopped : 0;
            }

            if (message == WM_NCDESTROY) {
                {
                    std::lock_guard<std::mutex> lock(g_lock);
                    endpoint->window = nullptr;
                    endpoint->wakePosted = false;
                    endpoint->pending.clear();
                }
                SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            }
            else if (message == WM_CLOSE) {
                // Only Stop, or termination of the owning thread, may retire this
                // private message-only window. A posted WM_CLOSE is not a barrier.
                return 0;
            }
            return DefWindowProcW(window, message, wParam, lParam);
        }

    }  // namespace

    bool Initialize(WorkCallback work, RestoreCallback restore) {
        std::lock_guard<std::mutex> lock(g_lock);
        if (g_class || g_stopping || !work || !restore) {
            return false;
        }
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&WindowProc),
            &g_instance)) {
            return false;
        }
        std::wstring name = L"Windhawk_TaskbarTraySide_Dispatch_" +
            std::to_wstring(reinterpret_cast<uintptr_t>(g_instance));
        g_wakeMessage = RegisterWindowMessageW(L"Windhawk_TaskbarTraySide_Dispatch_Wake");
        g_stopMessage = RegisterWindowMessageW(L"Windhawk_TaskbarTraySide_Dispatch_Stop");
        if (!g_wakeMessage || !g_stopMessage) return false;

        WNDCLASSW windowClass{};
        windowClass.hInstance = g_instance;
        windowClass.lpfnWndProc = WindowProc;
        windowClass.lpszClassName = name.c_str();
        g_class = RegisterClassW(&windowClass);
        if (!g_class) return false;
        g_work = work;
        g_restore = restore;
        return true;
    }

    Token EnsureForCurrentThread() {
        Endpoint* endpoint = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            if (!g_class || g_stopping) return 0;
            DWORD currentThread = GetCurrentThreadId();
            for (auto const& item : g_endpoints) {
                if (item->threadId == currentThread &&
                    WaitForSingleObject(item->thread, 0) != WAIT_OBJECT_0) {
                    // Creation can reenter layout before CreateWindowEx returns.
                    return item->ready && item->window ? item->token : 0;
                }
            }

            auto created = std::make_unique<Endpoint>();
            created->token = g_nextToken++;
            created->threadId = currentThread;
            if (!DuplicateHandle(GetCurrentProcess(), GetCurrentThread(),
                GetCurrentProcess(), &created->thread,
                SYNCHRONIZE, FALSE, 0)) {
                return 0;
            }
            created->readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (!created->readyEvent) return 0;
            endpoint = created.get();
            g_endpoints.push_back(std::move(created));
        }

        // Publish the endpoint first, but never hold g_lock across USER32 calls
        // that can synchronously call WindowProc or other hooked functions.
        HWND window = CreateWindowExW(0, MAKEINTATOM(g_class), L"", 0,
            0, 0, 0, 0, HWND_MESSAGE, nullptr,
            g_instance, endpoint);
        std::lock_guard<std::mutex> lock(g_lock);
        endpoint->ready = true;
        SetEvent(endpoint->readyEvent);
        return window && !g_stopping ? endpoint->token : 0;
    }

    bool Post(Token token, uintptr_t kind, uintptr_t key) {
        std::lock_guard<std::mutex> lock(g_lock);
        if (g_stopping || !token) return false;
        for (auto const& endpoint : g_endpoints) {
            if (endpoint->token != token) continue;
            if (!endpoint->ready || !endpoint->window) return false;
            endpoint->pending.push_back({ kind, key });
            if (!WakeLocked(*endpoint)) {
                endpoint->pending.pop_back();
                return false;
            }
            return true;
        }
        return false;
    }

    // Call from the loader/engine thread, never from a work or restore callback.
    // The caller must also quiesce its own hooks/timers before unloading their
    // code. This barrier owns the window callbacks, not arbitrary callers of Post.
    // A hung UI thread delays unload: no timeout may let code outlive its DLL.
    void Stop() {
        std::lock_guard<std::mutex> stopLock(g_stopLock);
        std::vector<std::unique_ptr<Endpoint>> endpoints;
        {
            std::lock_guard<std::mutex> lock(g_lock);
            g_stopping = true;
            endpoints.swap(g_endpoints);
        }

        for (auto const& endpoint : endpoints) {
            HANDLE readyOrExited[] = { endpoint->readyEvent, endpoint->thread };
            WaitForMultipleObjects(2, readyOrExited, FALSE, INFINITE);
            while (WaitForSingleObject(endpoint->thread, 0) != WAIT_OBJECT_0) {
                HWND window;
                {
                    std::lock_guard<std::mutex> lock(g_lock);
                    window = endpoint->window;
                }
                if (!window) {
                    // WM_NCDESTROY by itself is not completion: it writes this
                    // state from inside DLL code. Only the thread handle proves
                    // that an unexpected destruction/exit has finished. Failed
                    // CreateWindowEx is handled the same way: its ready event
                    // does not prove the creating call has returned from the DLL.
                    WaitForSingleObject(endpoint->thread, INFINITE);
                    break;
                }
                // The private message and token cannot command an unrelated HWND
                // if Windows recycles a handle after this snapshot of the record.
                LRESULT result = SendMessageW(window, g_stopMessage,
                    endpoint->token, 0);
                if (result == kStopped) break;
                // Nested stop sees depth > 1 and reports busy. Let the outer UI
                // callback finish, then obtain a fresh synchronous barrier.
                Sleep(10);
            }
        }

        // A registered class also retains the WndProc address. Do not return an
        // unload-safe result while USER32 can still create a window with it.
        // This cannot fail after all owned endpoints retired normally; an
        // unexpected failure keeps unload pending instead of leaving stale code.
        if (g_class) {
            while (!UnregisterClassW(MAKEINTATOM(g_class), g_instance)) {
                Sleep(10);
            }
        }
        {
            std::lock_guard<std::mutex> lock(g_lock);
            g_class = 0;
            g_work = nullptr;
            g_restore = nullptr;
        }
    }

}  // namespace UiDispatch
// END UI DISPATCH LIFETIME

// BEGIN TRAY SETTLING POLICY
// Kept independent of Windows/XAML so the exact policy can use a fake clock.

namespace TraySettling {

    struct State {
        double width = 0.0;
        double pendingTarget = 0.0;
        uint64_t dueAt = 0;
        bool pending = false;
        bool queued = false;

        uint64_t burstStartTick = 0;
        unsigned burstUpdates = 0;
        unsigned directionReversals = 0;
        int lastDeltaSign = 0;

        void CancelPending() noexcept {
            pending = false;
            queued = false;
            dueAt = 0;
            pendingTarget = width;
        }

        void Reset(double initialWidth = 0.0) noexcept {
            *this = State{};
            if (std::isfinite(initialWidth) && initialWidth >= 0.0) {
                width = initialWidth;
                pendingTarget = initialWidth;
            }
        }

        // Return true only when the caller should apply width immediately.
        // Feedback observed while a settlement is being flushed is not new input.
        bool Observe(double desired, uint64_t now,
            bool internalLayout = false) noexcept {
            if (internalLayout || !std::isfinite(desired) || desired < 0.0) {
                return false;
            }
            if (now - burstStartTick > 1000) {
                burstStartTick = now;
                burstUpdates = 0;
                directionReversals = 0;
                lastDeltaSign = 0;
            }
            double delta = desired - width;
            if (std::fabs(delta) < 1.0) {
                CancelPending();
                return false;
            }

            int sign = delta > 0.0 ? 1 : -1;
            bool reversed = lastDeltaSign != 0 && sign != lastDeltaSign;
            if ((reversed && directionReversals >= 6) || burstUpdates >= 90) {
                // Identical layout observations must not postpone a stable target
                // forever. A changed target receives its own deadline.
                if (!pending || std::fabs(desired - pendingTarget) >= 1.0) {
                    pending = true;
                    pendingTarget = desired;
                    dueAt = now + 250;
                }
                return false;
            }

            if (reversed) ++directionReversals;
            lastDeltaSign = sign;
            ++burstUpdates;
            width = desired;
            CancelPending();
            return true;
        }

        // The shared native timer queues only due, unqueued grids. If Post fails,
        // the caller cancels the request instead of autonomously retrying forever.
        bool TryQueue(uint64_t now) noexcept {
            if (!pending || queued || now < dueAt) return false;
            queued = true;
            return true;
        }

        // Messages carry only a grid ID. Re-read its current request here so an
        // old wake can neither apply a captured stale width nor bypass a newer
        // target's deadline. False with pending=true tells the caller to rearm.
        bool Consume(uint64_t now, double currentDesired) noexcept {
            queued = false;
            if (!pending || now < dueAt) return false;
            CancelPending();
            if (!std::isfinite(currentDesired) || currentDesired < 0.0 ||
                std::fabs(currentDesired - width) < 1.0) {
                return false;
            }
            width = currentDesired;
            return true;
        }
    };

}  // namespace TraySettling
// END TRAY SETTLING POLICY

using namespace winrt::Windows::UI::Xaml;

namespace {

    enum class TraySide { Left, Right };

    enum class TargetProcess {
        Other,
        Explorer,
        ShellExperienceHost,
        ShellHost,
    };

    enum class ManagedWindowKind {
        None,
        TrayOverflow,
        ShellFlyout,
    };

    template <typename T>
    struct TrackedProperty {
        bool tracked = false;
        bool hadLocal = false;
        T original{};
    };

    struct MirroredElementRecord {
        void* abiKey = nullptr;
        winrt::weak_ref<FrameworkElement> element;
        TrackedProperty<FlowDirection> flow{ false, false, FlowDirection::LeftToRight };
        TrackedProperty<HorizontalAlignment> horizAlign{
            false, false, HorizontalAlignment::Stretch };
        TrackedProperty<TextAlignment> textAlign{ false, false, TextAlignment::Left };
    };

    struct ChildState {
        winrt::weak_ref<FrameworkElement> element;
        int column = 0;
        int columnSpan = 1;
        HorizontalAlignment alignment = HorizontalAlignment::Stretch;
    };

    struct GridState {
        void* abiKey = nullptr;
        winrt::weak_ref<Controls::Grid> grid;
        UiDispatch::Token dispatcher = 0;
        uintptr_t dispatchKey = 0;
        DWORD ownerThreadId = 0;
        std::vector<GridLength> originalWidths;
        int originalCount = 0;
        std::vector<ChildState> children;
        std::vector<MirroredElementRecord> mirroredElements;
        TraySettling::State settling;
        bool columnSyncQueued = false;
        bool captured = false;
        // Set after a full restore to the captured Windows layout; cleared by
        // PlaceTray. Lets right-side measure passes skip redundant restores.
        bool restored = false;
    };

    struct GridSnapshot {
        int originalCount = 0;
        std::vector<GridLength> originalWidths;
        std::vector<ChildState> children;
        std::vector<MirroredElementRecord> mirroredElements;
    };

    TargetProcess g_targetProcess = TargetProcess::Other;
    std::atomic<TraySide> g_side{ TraySide::Left };
    std::atomic<bool> g_mirror{ true };
    std::atomic<bool> g_moveShellFlyouts{ true };
    std::atomic<bool> g_unloading{ false };
    std::atomic<int> g_hookCalls{ 0 };
    std::atomic<bool> g_notifyMoved{ false };

    std::mutex g_stateLock;
    std::vector<GridState> g_states;
    uintptr_t g_nextGridDispatchKey = 1;  // Protected by g_stateLock; never reused.
    PTP_TIMER g_settleTimer = nullptr;
    // Protected by g_stateLock; zero means no outstanding native deadline.
    uint64_t g_settleTimerDue = 0;

    enum class GridWork : uintptr_t {
        Refresh,
        RefreshAndLog,
        Log,
        Settle,
        // TrayInFrame trays, keyed by FrameTrayState::dispatchKey.
        FrameRefresh,
        FrameRefreshAndLog,
        FrameSync,
    };

    thread_local int g_inApply = 0;
    thread_local int g_inSettling = 0;
    thread_local int g_inSync = 0;
    thread_local bool g_inWindowPos = false;

    using LayoutOverride_t = int(WINAPI*)(void* pThis,
        winrt::Windows::Foundation::Size size,
        winrt::Windows::Foundation::Size* result);
    LayoutOverride_t SystemTrayFrame_MeasureOverride_Original = nullptr;
    LayoutOverride_t SystemTrayFrame_ArrangeOverride_Original = nullptr;
    LayoutOverride_t TaskbarFrame_MeasureOverride_Original = nullptr;

    using VirtualizingLayoutOverride_t =
        int(WINAPI*)(void* pThis,
            void* context,
            winrt::Windows::Foundation::Size size,
            winrt::Windows::Foundation::Size* result);
    VirtualizingLayoutOverride_t TaskbarCollapsibleLayout_ArrangeOverride_Original =
        nullptr;

    using LoadLibraryExW_t = decltype(&LoadLibraryExW);
    LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

    using SetWindowPos_t = decltype(&SetWindowPos);
    SetWindowPos_t SetWindowPos_Original = nullptr;

    using MoveWindow_t = decltype(&MoveWindow);
    MoveWindow_t MoveWindow_Original = nullptr;

    using ShowWindow_t = decltype(&ShowWindow);
    ShowWindow_t ShowWindow_Original = nullptr;

    using DeferWindowPos_t = decltype(&DeferWindowPos);
    DeferWindowPos_t DeferWindowPos_Original = nullptr;

    using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
    DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;

    struct HookScope {
        HookScope() noexcept { g_hookCalls.fetch_add(1, std::memory_order_relaxed); }
        ~HookScope() noexcept { g_hookCalls.fetch_sub(1, std::memory_order_release); }
        HookScope(HookScope const&) = delete;
        HookScope& operator=(HookScope const&) = delete;
    };

    struct ReentrancyGuard {
        int& counter;
        explicit ReentrancyGuard(int& c) noexcept : counter(c) { ++counter; }
        ~ReentrancyGuard() noexcept { --counter; }
        ReentrancyGuard(ReentrancyGuard const&) = delete;
        ReentrancyGuard& operator=(ReentrancyGuard const&) = delete;
    };

    struct WindowPosGuard {
        bool active = false;
        WindowPosGuard() noexcept {
            if (!g_inWindowPos) {
                g_inWindowPos = true;
                active = true;
            }
        }
        ~WindowPosGuard() noexcept {
            if (active) {
                g_inWindowPos = false;
            }
        }
        WindowPosGuard(WindowPosGuard const&) = delete;
        WindowPosGuard& operator=(WindowPosGuard const&) = delete;
    };

    // ---------------------------------------------------------------------------
    // Process detection & taskbar orientation
    // ---------------------------------------------------------------------------

    bool CommandLineHasFactorySwitch(PCWSTR cmdLine) {
        if (!cmdLine) {
            return false;
        }
        auto matchToken = [&](PCWSTR token, size_t tokenLen) {
            for (PCWSTR p = cmdLine; *p != L'\0'; ++p) {
                if (p == cmdLine || (*p != L' ' && *p != L'\t')) {
                    continue;
                }
                while (*p == L' ' || *p == L'\t') {
                    ++p;
                }
                if (_wcsnicmp(p, token, tokenLen) == 0) {
                    wchar_t next = p[tokenLen];
                    if (next == L'\0' || next == L' ' || next == L'\t' ||
                        next == L':' || next == L'=' || next == L',') {
                        return true;
                    }
                }
                if (*p == L'\0') {
                    break;
                }
            }
            return false;
            };
        return matchToken(L"/factory", 8) || matchToken(L"-factory", 8);
    }

    TargetProcess DetectTargetProcess() {
        WCHAR modulePath[MAX_PATH]{};
        DWORD len = GetModuleFileNameW(nullptr, modulePath, ARRAYSIZE(modulePath));
        if (len == 0 || len >= ARRAYSIZE(modulePath)) {
            return TargetProcess::Other;
        }
        PCWSTR baseName = wcsrchr(modulePath, L'\\');
        baseName = baseName ? (baseName + 1) : modulePath;
        if (_wcsicmp(baseName, L"explorer.exe") == 0) {
            return CommandLineHasFactorySwitch(GetCommandLineW())
                ? TargetProcess::Other
                : TargetProcess::Explorer;
        }
        if (_wcsicmp(baseName, L"ShellExperienceHost.exe") == 0) {
            return TargetProcess::ShellExperienceHost;
        }
        if (_wcsicmp(baseName, L"ShellHost.exe") == 0) {
            return TargetProcess::ShellHost;
        }
        return TargetProcess::Other;
    }

    HWND FindCurrentProcessTaskbarWnd() {
        DWORD currentPid = GetCurrentProcessId();
        HWND wnd = nullptr;
        while ((wnd = FindWindowExW(nullptr, wnd, L"Shell_TrayWnd", nullptr)) !=
            nullptr) {
            DWORD pid = 0;
            if (GetWindowThreadProcessId(wnd, &pid) && pid == currentPid) {
                return wnd;
            }
        }
        return nullptr;
    }

    bool IsTopLevelWindowOfCurrentProcess(HWND hWnd, DWORD* outThreadId = nullptr) {
        if (!hWnd || (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) != 0) {
            return false;
        }
        DWORD pid = 0;
        DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
        if (!tid || pid != GetCurrentProcessId()) {
            return false;
        }
        if (outThreadId) {
            *outThreadId = tid;
        }
        return true;
    }

    // Pure shared-desktop-heap geometry check (avoids synchronous WM_COPYDATA IPC
    // via SHAppBarMessage inside XAML layout passes and Win32 window-pos hooks).
    bool IsVerticalTaskbar() {
        HWND taskbar = g_targetProcess == TargetProcess::Explorer
            ? FindCurrentProcessTaskbarWnd()
            : FindWindowW(L"Shell_TrayWnd", nullptr);
        RECT rc{};
        if (!taskbar || !GetWindowRect(taskbar, &rc)) {
            return false;
        }
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;
        return width > 0 && height > width;
    }

    bool ShouldPlaceOnLeft() {
        return !g_unloading.load(std::memory_order_acquire) &&
            g_side.load(std::memory_order_relaxed) == TraySide::Left &&
            !IsVerticalTaskbar();
    }

    bool ShouldMirrorTray() {
        return ShouldPlaceOnLeft() && g_mirror.load(std::memory_order_relaxed);
    }

    // BEGIN TRAY IN FRAME GEOMETRY
    // Placement decisions for the TrayInFrame taskbar tree and shell flyouts.
    struct FrameItemSpan {
        double left = 0.0;
        double width = 0.0;
    };

    // Render offset that moves the tray's slot in the taskbar row to the row's
    // left edge. The slot itself stays where the taskbar's layout put it.
    double TrayInFrameOffsetX(double slotLeft) {
        return std::isfinite(slotLeft) && slotLeft > 0.0 ? -slotLeft : 0.0;
    }

    // True when a realized row item other than the tray lies under the tray's
    // left-end position: a left-aligned taskbar, or a centered app group wide
    // enough to reach the left end. Items the row has recycled are parked far
    // off-screen and are ignored.
    bool IsLeftEndOccupied(std::vector<FrameItemSpan> const& items,
        double trayWidth) {
        if (!(trayWidth >= 1.0) || !std::isfinite(trayWidth)) {
            return false;
        }
        for (auto const& item : items) {
            if (!(item.width >= 1.0) || !std::isfinite(item.left) ||
                !std::isfinite(item.width) || item.left + item.width <= 0.0) {
                continue;
            }
            if (item.left < trayWidth) {
                return true;
            }
        }
        return false;
    }

    // Explorer's copy of this mod keeps the primary TrayNotifyWnd on the XAML
    // tray's rendered rectangle, so its centre tells every process which side the
    // tray is really on.
    bool NotifyRectOnLeft(RECT const& notify, RECT const& taskbar) {
        if (notify.right <= notify.left || taskbar.right <= taskbar.left) {
            return false;
        }
        long long notifyCentre =
            static_cast<long long>(notify.left) + notify.right;
        long long taskbarCentre =
            static_cast<long long>(taskbar.left) + taskbar.right;
        return notifyCentre < taskbarCentre;
    }
    // END TRAY IN FRAME GEOMETRY

    // ---------------------------------------------------------------------------
    // Unified overflow & shell flyout placement
    // ---------------------------------------------------------------------------

    enum class CoreWindowRole {
        Other,
        QuickActions,
        ActionCenter,
    };

    CoreWindowRole GetCoreWindowThreadRole(DWORD threadId) {
        if (!threadId) {
            return CoreWindowRole::Other;
        }
        HANDLE thread =
            OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
        if (!thread) {
            return CoreWindowRole::Other;
        }
        CoreWindowRole role = CoreWindowRole::Other;
        PWSTR desc = nullptr;
        if (SUCCEEDED(GetThreadDescription(thread, &desc)) && desc) {
            if (wcscmp(desc, L"QuickActions") == 0) {
                role = CoreWindowRole::QuickActions;
            }
            else if (wcscmp(desc, L"ActionCenter") == 0) {
                role = CoreWindowRole::ActionCenter;
            }
            LocalFree(desc);
        }
        CloseHandle(thread);
        return role;
    }

    bool IsNotificationCenterHeight(int height, MONITORINFO const& mi) {
        int workHeight = mi.rcWork.bottom - mi.rcWork.top;
        return workHeight > 0 && height >= workHeight / 2;
    }

    bool GetMonitorInfoForRect(RECT const& rect, MONITORINFO* mi) {
        HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
        mi->cbSize = sizeof(*mi);
        return monitor && GetMonitorInfoW(monitor, mi);
    }

    // Class name, owner process, and thread role are checked first; the monitor is
    // queried only for shell flyouts (which need it for placement), so unrelated
    // windows passing through the window-position hooks stay cheap.
    ManagedWindowKind ClassifyManagedWindow(HWND hWnd,
        RECT const& proposed,
        MONITORINFO* outMi) {
        if (!hWnd || (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) != 0) {
            return ManagedWindowKind::None;
        }

        WCHAR className[64]{};
        if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) == 0) {
            return ManagedWindowKind::None;
        }

        wchar_t first = className[0];
        if (first != L'T' && first != L't' && first != L'C' && first != L'c' &&
            first != L'W' && first != L'w') {
            return ManagedWindowKind::None;
        }

        DWORD pid = 0;
        DWORD tid = GetWindowThreadProcessId(hWnd, &pid);
        // Each host manages its own windows. In particular Explorer never
        // races the shell host to move or restore the same panel.
        if (!tid || pid != GetCurrentProcessId()) {
            return ManagedWindowKind::None;
        }

        if (wcscmp(className, L"TopLevelWindowForOverflowXamlIsland") == 0) {
            return g_targetProcess == TargetProcess::Explorer
                ? ManagedWindowKind::TrayOverflow
                : ManagedWindowKind::None;
        }

        if (_wcsicmp(className, L"ControlCenterWindow") == 0) {
            return (g_targetProcess == TargetProcess::ShellHost &&
                    GetMonitorInfoForRect(proposed, outMi))
                ? ManagedWindowKind::ShellFlyout
                : ManagedWindowKind::None;
        }

        if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
            if (g_targetProcess != TargetProcess::ShellExperienceHost) {
                return ManagedWindowKind::None;
            }

            CoreWindowRole role = GetCoreWindowThreadRole(tid);
            if (role == CoreWindowRole::Other ||
                !GetMonitorInfoForRect(proposed, outMi)) {
                return ManagedWindowKind::None;
            }
            if (role == CoreWindowRole::QuickActions) {
                return ManagedWindowKind::ShellFlyout;
            }
            // ActionCenter: move the full-height Notification Center, never the
            // short toast banners hosted on the same thread.
            if (IsNotificationCenterHeight(proposed.bottom - proposed.top, *outMi)) {
                return ManagedWindowKind::ShellFlyout;
            }
        }

        return ManagedWindowKind::None;
    }

    // Numeric window properties expire with this window, even if its HWND is
    // reused. The offset is relative to the monitor's work area.
    constexpr PCWSTR kFlyoutMonitor = L"Windhawk.taskbar-tray-side.FlyoutMonitor";
    constexpr PCWSTR kFlyoutOffset = L"Windhawk.taskbar-tray-side.FlyoutOffset";

    struct FlyoutPlacementChange {
        HMONITOR monitor = nullptr;
        LONG nativeOffset = 0;  // Zero releases an existing override.

        void Commit(HWND wnd) const {
            if (!monitor) {
                return;
            }
            if (nativeOffset &&
                SetPropW(wnd, kFlyoutOffset, LongToHandle(nativeOffset)) &&
                SetPropW(wnd, kFlyoutMonitor, monitor)) {
                return;
            }
            RemovePropW(wnd, kFlyoutMonitor);
            RemovePropW(wnd, kFlyoutOffset);
        }
    };

    // Shell hosts can read native tray geometry across processes. A clock-only
    // secondary taskbar may have no native tray window to measure.
    std::optional<TraySide> GetTraySideForMonitor(HMONITOR target) {
        HWND taskbar = g_targetProcess == TargetProcess::Explorer
            ? FindCurrentProcessTaskbarWnd()
            : FindWindowW(L"Shell_TrayWnd", nullptr);
        if (!taskbar || !target) {
            return std::nullopt;
        }
        if (MonitorFromWindow(taskbar, MONITOR_DEFAULTTONULL) != target) {
            DWORD shellPid = 0;
            GetWindowThreadProcessId(taskbar, &shellPid);
            HWND secondary = nullptr;
            while ((secondary = FindWindowExW(nullptr, secondary,
                L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) {
                DWORD pid = 0;
                if (GetWindowThreadProcessId(secondary, &pid) && pid == shellPid &&
                    MonitorFromWindow(secondary, MONITOR_DEFAULTTONULL) == target) {
                    break;
                }
            }
            if (!secondary) {
                return std::nullopt;
            }
            taskbar = secondary;
        }

        HWND notify = FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
        RECT taskbarRect{};
        RECT notifyRect{};
        RECT overlap{};
        if (!notify || !(GetWindowLongPtrW(notify, GWL_STYLE) & WS_VISIBLE) ||
            !GetWindowRect(taskbar, &taskbarRect) ||
            !GetWindowRect(notify, &notifyRect) ||
            !IntersectRect(&overlap, &taskbarRect, &notifyRect) ||
            taskbarRect.bottom - taskbarRect.top >= taskbarRect.right - taskbarRect.left) {
            return std::nullopt;
        }
        return NotifyRectOnLeft(notifyRect, taskbarRect) ? TraySide::Left : TraySide::Right;
    }

    HMONITOR ResolveOverflowMonitor(int x, int y, int width, int height) {
        HWND bestTaskbar = nullptr;
        long long bestScore = LLONG_MAX;

        auto considerTaskbar = [&](HWND taskbar) {
            if (!taskbar) {
                return;
            }
            RECT tb{};
            if (!GetWindowRect(taskbar, &tb)) {
                return;
            }
            int vGap = std::max(0, std::max(static_cast<int>(tb.top) - (y + height),
                y - static_cast<int>(tb.bottom)));
            if (vGap > 96) {
                return;
            }
            long long hDist = std::llabs(static_cast<long long>(x) -
                static_cast<long long>(tb.left));
            long long score = hDist + static_cast<long long>(vGap) * 4;
            if (score < bestScore) {
                bestScore = score;
                bestTaskbar = taskbar;
            }
            };

        considerTaskbar(FindCurrentProcessTaskbarWnd());
        HWND secondary = nullptr;
        while ((secondary = FindWindowExW(nullptr, secondary,
            L"Shell_SecondaryTrayWnd", nullptr)) !=
            nullptr) {
            if (IsTopLevelWindowOfCurrentProcess(secondary)) {
                considerTaskbar(secondary);
            }
        }

        if (bestTaskbar) {
            if (HMONITOR mon =
                MonitorFromWindow(bestTaskbar, MONITOR_DEFAULTTONEAREST)) {
                return mon;
            }
        }

        POINT anchor{ x + width / 2, y + height / 2 };
        return MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
    }

    int ClampOverflowX(int x, int y, int width, int height) {
        HMONITOR monitor = ResolveOverflowMonitor(x, y, width, height);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (!monitor || !GetMonitorInfoW(monitor, &mi)) {
            return x;
        }
        int minX = mi.rcWork.left;
        int maxX = std::max(minX, static_cast<int>(mi.rcWork.right) - width);
        return std::clamp(x, minX, maxX);
    }

    bool TryComputeManagedWindowX(HWND hWnd,
        int x,
        int y,
        int width,
        int height,
        int* outDesiredX,
        FlyoutPlacementChange& change,
        std::optional<bool> revealPolicy = std::nullopt) {
        if (width <= 0 || height <= 0) {
            return false;
        }

        RECT proposed{ x, y, x + width, y + height };
        MONITORINFO mi{};
        ManagedWindowKind kind = ClassifyManagedWindow(hWnd, proposed, &mi);
        if (kind == ManagedWindowKind::None) {
            return false;
        }

        if (kind == ManagedWindowKind::TrayOverflow) {
            if (!ShouldPlaceOnLeft()) {
                return false;
            }
            int clampedX = ClampOverflowX(x, y, width, height);
            if (clampedX == x) {
                return false;
            }
            *outDesiredX = clampedX;
            return true;
        }

        // ManagedWindowKind::ShellFlyout
        auto previousMonitor = GetPropW(hWnd, kFlyoutMonitor);
        bool followTray = revealPolicy ? *revealPolicy && !g_unloading.load()
            : g_moveShellFlyouts.load(std::memory_order_relaxed) && ShouldPlaceOnLeft();
        if (!followTray && !previousMonitor) {
            return false;
        }
        HMONITOR monitor = MonitorFromRect(&proposed, MONITOR_DEFAULTTONEAREST);
        std::optional<TraySide> traySide;
        if (followTray) {
            traySide = GetTraySideForMonitor(monitor);
        }
        if (traySide == TraySide::Left) {
            if (x != mi.rcWork.left) {
                change = { monitor, x - mi.rcWork.left };
                *outDesiredX = mi.rcWork.left;
                return true;
            }
            if (previousMonitor && previousMonitor != monitor) {
                change = { monitor, 0 };
            }
            return false;
        }
        if (!previousMonitor) {
            return false;
        }
        change = { monitor, 0 };
        if (previousMonitor != monitor || x != mi.rcWork.left ||
            (followTray && !traySide)) {
            return false;
        }
        LONG offset = HandleToLong(GetPropW(hWnd, kFlyoutOffset));
        if (!offset) {
            return false;
        }
        *outDesiredX = mi.rcWork.left + offset;
        return true;
    }

    void RepositionManagedWindowIfNeeded(HWND hWnd, UINT extraSwpFlags = 0,
        std::optional<bool> revealPolicy = std::nullopt) {
        if (!hWnd || (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) != 0) {
            return;
        }
        RECT rc{};
        if (!GetWindowRect(hWnd, &rc)) {
            return;
        }
        int width = rc.right - rc.left;
        int height = rc.bottom - rc.top;
        int desiredX = rc.left;
        FlyoutPlacementChange change;
        if (!TryComputeManagedWindowX(hWnd, rc.left, rc.top, width, height,
            &desiredX, change, revealPolicy)) {
            change.Commit(hWnd);
            return;
        }

        auto setPos = SetWindowPos_Original ? SetWindowPos_Original : &SetWindowPos;
        WindowPosGuard guard;
        if (setPos(hWnd, nullptr, desiredX, rc.top, width, height,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER | extraSwpFlags)) {
            change.Commit(hWnd);
        }
    }

    void SyncExistingManagedWindows() {
        const PCWSTR classes[] = {
            L"TopLevelWindowForOverflowXamlIsland",
            L"Windows.UI.Core.CoreWindow",
            L"ControlCenterWindow",
        };
        for (PCWSTR className : classes) {
            HWND wnd = nullptr;
            while ((wnd = FindWindowExW(nullptr, wnd, className, nullptr)) !=
                nullptr) {
                // An owned shell panel must finish its move before a settings
                // change or unload can observe and restore that position.
                UINT flags = g_targetProcess == TargetProcess::Explorer ? SWP_ASYNCWINDOWPOS : 0;
                RepositionManagedWindowIfNeeded(wnd, flags);
            }
        }
    }

    // Explorer reveals Notification Center; its own host receives the queued
    // native moves. Ask the host to measure the panel at both of those points.
    UINT NotificationCenterRevealMessage() {
        static const UINT message = RegisterWindowMessageW(
            L"Windhawk.taskbar-tray-side.NotificationCenterReveal");
        return message;
    }

    // The shell host can resume before its settings-change callback runs.
    // Explorer publishes the active preference on its own taskbar. Queued
    // requests always read the latest value, including a later disable.
    constexpr PCWSTR kFollowNotificationCenter = L"Windhawk.taskbar-tray-side.FollowNotificationCenter";

    void PublishNotificationCenterPolicy() {
        if (HWND taskbar = FindCurrentProcessTaskbarWnd()) {
            if (g_moveShellFlyouts.load() && ShouldPlaceOnLeft()) {
                SetPropW(taskbar, kFollowNotificationCenter, LongToHandle(1));
            } else {
                RemovePropW(taskbar, kFollowNotificationCenter);
            }
        }
    }

    bool IsActionCenterWindow(HWND wnd, DWORD* pid) {
        WCHAR name[64]{};
        DWORD tid = GetWindowThreadProcessId(wnd, pid);
        return tid && !(GetWindowLongPtrW(wnd, GWL_STYLE) & WS_CHILD) &&
            GetClassNameW(wnd, name, ARRAYSIZE(name)) &&
            wcscmp(name, L"Windows.UI.Core.CoreWindow") == 0 &&
            GetCoreWindowThreadRole(tid) == CoreWindowRole::ActionCenter;
    }

    bool IsNotificationCenterHost(HWND wnd, PCWSTR hostImage) {
        DWORD pid = 0;
        if (!IsActionCenterWindow(wnd, &pid)) return false;
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!process) return false;
        WCHAR path[MAX_PATH];
        DWORD length = ARRAYSIZE(path);
        bool read = QueryFullProcessImageNameW(process, 0, path, &length);
        CloseHandle(process);
        PCWSTR slash = read ? wcsrchr(path, L'\\') : nullptr;
        return slash && _wcsicmp(slash + 1, hostImage) == 0;
    }

    // The shell omits WM_WINDOWPOSCHANGING for queued moves, including moves
    // posted while the cold panel is still 1 px. Let its host see delivery
    // before Windows publishes the new full-size rectangle.
    UINT NotificationCenterMoveFlags(HWND wnd, UINT flags, PCWSTR hostImage) {
        constexpr UINT queuedMove = SWP_ASYNCWINDOWPOS | SWP_NOSENDCHANGING | SWP_NOSIZE;
        if ((flags & (queuedMove | SWP_NOMOVE)) == queuedMove &&
            g_moveShellFlyouts.load() && g_side.load() == TraySide::Left &&
            !g_unloading.load() && IsNotificationCenterHost(wnd, hostImage)) {
            flags &= ~SWP_NOSENDCHANGING;
        }
        return flags;
    }

    bool UseLeftSlide(RECT const& panel, MONITORINFO const& mi, bool follow, bool animations) {
        return follow && animations && panel.left == mi.rcWork.left &&
            panel.right > panel.left && panel.right < mi.rcWork.right &&
            IsNotificationCenterHeight(panel.bottom - panel.top, mi);
    }

    struct SlidePath {
        FrameworkElement presenter{nullptr}, page{nullptr}, grid{nullptr}, content{nullptr};
    };

    // Match only the Win+N tree. The same host also creates toast windows.
    SlidePath NotificationSlidePath(Controls::Frame const& frame) {
        auto first = [](FrameworkElement const& parent) -> FrameworkElement {
            if (!parent || !Media::VisualTreeHelper::GetChildrenCount(parent)) return nullptr;
            return Media::VisualTreeHelper::GetChild(parent, 0).try_as<FrameworkElement>();
        };
        auto presenter = first(frame);
        auto page = first(presenter);
        if (!page || winrt::get_class_name(page) != L"ActionCenter.NotificationCenterPage" ||
            page.FlowDirection() != FlowDirection::LeftToRight) return {};
        auto grid = first(page);
        auto content = first(grid);
        if (!content || grid.Name() != L"RootGrid" || content.Name() != L"RootContent") return {};
        return {presenter, page, grid, content};
    }

    struct NotificationSlide {
        winrt::weak_ref<Controls::Frame> frame;
        winrt::weak_ref<FrameworkElement> presenter, page, grid, content;
        winrt::Windows::UI::Composition::ExpressionAnimation animation{nullptr};

        bool updating = false;
        bool retired = false;

        void Update(Controls::Frame const& next, SlidePath const& path) {
            bool eligible = next && path.content && next.FlowDirection() == FlowDirection::LeftToRight;
            if (animation) {
                auto old = frame.get();
                if (eligible && old == next && presenter.get() == path.presenter &&
                    page.get() == path.page && grid.get() == path.grid && content.get() == path.content) return;
                if (old) {
                    old.StopAnimation(animation);
                    // Stopping while hidden leaves the last negative offset on
                    // the frame. Even a zero readback can precede the composition
                    // commit, so explicitly restore the original zero in that case.
                    auto translation = old.Translation();
                    if (translation.x <= 0) {
                        translation.x = 0;
                        old.Translation(translation);
                    }
                }
                animation = nullptr;
            }
            if (!eligible || next.Translation().x != 0) return;

            // The shell animates content inside a stationary HWND. If the
            // inner elements slide by +x, moving the frame by -2x gives -x.
            // Keep the native timing, cancellation and zero resting position.
            auto compositor = Hosting::ElementCompositionPreview::GetElementVisual(next).Compositor();
            auto expr = compositor.CreateExpressionAnimation(
                L"-2.0f * Max(0.0f, presenter.Translation.X + page.Translation.X + "
                L"grid.Translation.X + content.Translation.X)");
            expr.Target(L"Translation.X");
            expr.SetExpressionReferenceParameter(L"presenter", path.presenter);
            expr.SetExpressionReferenceParameter(L"page", path.page);
            expr.SetExpressionReferenceParameter(L"grid", path.grid);
            expr.SetExpressionReferenceParameter(L"content", path.content);
            frame = winrt::make_weak(next);
            presenter = winrt::make_weak(path.presenter);
            page = winrt::make_weak(path.page);
            grid = winrt::make_weak(path.grid);
            content = winrt::make_weak(path.content);
            next.StartAnimation(expr);
            animation = expr;
        }
    };

    // The map is shared across UI threads. Only the owner of a window may
    // touch its entry. Never destroy a composition object during process exit.
    using SlideMap = std::map<HWND, std::shared_ptr<NotificationSlide>>;
    std::mutex g_slidesLock;
    [[clang::no_destroy]] std::optional<SlideMap> g_slides;

    std::shared_ptr<NotificationSlide> AcquireSlide(HWND wnd, bool enable) {
        std::lock_guard lock(g_slidesLock);
        if (!g_slides) {
            if (!enable) return {};
            g_slides.emplace();
        }
        auto it = g_slides->find(wnd);
        if (it == g_slides->end()) {
            if (!enable) return {};
            auto slide = std::make_shared<NotificationSlide>();
            g_slides->emplace(wnd, slide);
            return slide;
        }
        auto slide = it->second;
        if (!enable) {
            slide->retired = true;
            g_slides->erase(it);
        }
        return slide;
    }

    void SyncNotificationSlide(HWND wnd, bool follow) noexcept {
        try {
            RECT rect{};
            MONITORINFO mi{};
            BOOL animations = FALSE;
            bool left = follow && !g_unloading.load() && GetWindowRect(wnd, &rect) &&
                GetMonitorInfoForRect(rect, &mi) &&
                SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0) &&
                UseLeftSlide(rect, mi, follow, animations);
            auto slide = AcquireSlide(wnd, left);
            if (!slide || slide->updating) return;

            // XAML can pump a nested destroy or unload message. It retires
            // the entry immediately and lets this outer call detach it.
            slide->updating = true;
            try {
                if (left) {
                    auto window = Window::Current();
                    auto frame = window ? window.Content().try_as<Controls::Frame>() : nullptr;
                    slide->Update(frame, frame ? NotificationSlidePath(frame) : SlidePath{});
                }
            } catch (...) {
                slide->updating = false;
                slide->Update(nullptr, {});
                throw;
            }
            slide->updating = false;
            if (slide->retired || g_unloading.load()) slide->Update(nullptr, {});
        } catch (...) {
            Wh_Log(L"Notification Center slide unavailable");
        }
    }

    bool ExplorerFollowsTray() {
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        return taskbar && GetPropW(taskbar, kFollowNotificationCenter);
    }

    LRESULT CALLBACK NotificationCenterProc(HWND wnd, UINT message, WPARAM wParam,
        LPARAM lParam, DWORD_PTR) {
        HookScope scope;
        // Windhawk delivers subclass removal on this window's owner thread.
        if (g_unloading.load() || message == WM_NCDESTROY) {
            SyncNotificationSlide(wnd, false);
        }
        if (message && message == NotificationCenterRevealMessage()) {
            bool follow = ExplorerFollowsTray();
            RepositionManagedWindowIfNeeded(wnd, 0, follow);
            SyncNotificationSlide(wnd, follow);
            return 1;
        }
        bool external = !g_inWindowPos && !g_unloading.load();
        LRESULT result = DefSubclassProc(wnd, message, wParam, lParam);
        if (external && message == WM_WINDOWPOSCHANGING) {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            RECT current{};
            if ((pos->flags & (SWP_NOMOVE | SWP_NOSIZE)) == SWP_NOSIZE &&
                GetWindowRect(wnd, &current) && current.top == pos->y) {
                int desired = pos->x;
                FlyoutPlacementChange change;
                if (TryComputeManagedWindowX(wnd, pos->x, pos->y,
                        current.right - current.left, current.bottom - current.top, &desired, change) &&
                    current.left == desired) {
                    // The host already placed the sized panel. Keep it there
                    // and remember the final native target for restoration.
                    pos->x = desired;
                    change.Commit(wnd);
                }
            }
        } else if (external && message == WM_WINDOWPOSCHANGED &&
                   !(reinterpret_cast<const WINDOWPOS*>(lParam)->flags & SWP_NOMOVE)) {
            RepositionManagedWindowIfNeeded(wnd);
        }
        if (!g_unloading.load() && (message == WM_WINDOWPOSCHANGED || message == WM_ACTIVATE ||
            message == WM_SETTINGCHANGE || message == WM_DISPLAYCHANGE || message == WM_SHOWWINDOW)) {
            SyncNotificationSlide(wnd, ExplorerFollowsTray());
        }
        return result;
    }

    void ObserveNotificationCenter(HWND wnd, bool fromEngineThread = false) {
        if (g_targetProcess != TargetProcess::ShellExperienceHost || g_unloading.load()) return;
        DWORD pid = 0;
        auto tid = GetWindowThreadProcessId(wnd, &pid);
        if (pid != GetCurrentProcessId() || (!fromEngineThread && tid != GetCurrentThreadId())) return;
        if (IsActionCenterWindow(wnd, &pid)) {
            WindhawkUtils::SetWindowSubclassFromAnyThread(wnd, NotificationCenterProc, 0);
        }
    }

    void UpdateNotificationCenterWindows(bool install) {
        if (g_targetProcess != TargetProcess::ShellExperienceHost) return;
        HWND wnd = nullptr;
        while ((wnd = FindWindowExW(nullptr, wnd, L"Windows.UI.Core.CoreWindow", nullptr))) {
            if (!IsTopLevelWindowOfCurrentProcess(wnd)) continue;
            if (install) ObserveNotificationCenter(wnd, true);
            else WindhawkUtils::RemoveWindowSubclassFromAnyThread(wnd, NotificationCenterProc);
        }
    }

    // At cold start the host sizes a 1 px or zero-width placeholder. Its
    // size-only call carries Explorer's destination even if the posted move
    // hasn't reached the window. Use it only for a full-height panel whose
    // proposed top and right edge match an actual monitor's work area.
    bool IsColdNotificationCenterSize(HWND wnd, UINT flags, RECT const& old,
        int x, int y, int width, int height) {
        if (g_targetProcess != TargetProcess::ShellExperienceHost ||
            (flags & (SWP_NOMOVE | SWP_NOSIZE)) != SWP_NOMOVE ||
            (old.right - old.left > 1 && old.bottom - old.top > 1) ||
            width <= 1 || height <= 1) return false;
        MONITORINFO mi{sizeof(mi)};
        HMONITOR monitor = MonitorFromPoint({x, y}, MONITOR_DEFAULTTONULL);
        DWORD pid = 0;
        return monitor && GetMonitorInfoW(monitor, &mi) && y == mi.rcWork.top &&
            static_cast<int64_t>(x) + width == mi.rcWork.right &&
            IsNotificationCenterHeight(height, mi) && IsActionCenterWindow(wnd, &pid) &&
            pid == GetCurrentProcessId();
    }

    void RequestNotificationCenterPlacement(HWND wnd, PCWSTR hostImage = L"ShellExperienceHost.exe") {
        RECT rc{};
        MONITORINFO mi{};
        if (!IsNotificationCenterHost(wnd, hostImage) || !GetWindowRect(wnd, &rc) ||
            !GetMonitorInfoForRect(rc, &mi) || !IsNotificationCenterHeight(rc.bottom - rc.top, mi)) return;
        PublishNotificationCenterPolicy();
        auto monitor = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
        auto owner = GetPropW(wnd, kFlyoutMonitor);
        bool left = g_moveShellFlyouts.load() && ShouldPlaceOnLeft() &&
            GetTraySideForMonitor(monitor) == TraySide::Left;
        if (left ? (rc.left == mi.rcWork.left && (!owner || owner == monitor)) : !owner) {
            return;
        }
        // Only the host running this mod handles this pointer-free request.
        // A suspended host must never hold up Explorer waiting for a reply.
        UINT message = NotificationCenterRevealMessage();
        DWORD_PTR result = 0;
        if (!message) return;
        if (!SendMessageTimeoutW(wnd, message, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 150, &result)) {
            PostMessageW(wnd, message, 0, 0);
        } else if (!result && left) {
            // After re-enabling, a suspended host can accept window messages
            // before Windhawk has loaded this DLL. Its AfterInit places the
            // existing panel. Give that first placement one bounded interval.
            static std::atomic<HWND> lastUnobserved{nullptr};
            if (lastUnobserved.exchange(wnd) != wnd) {
                ULONGLONG until = GetTickCount64() + 275;
                RECT current;
                while (GetTickCount64() < until && !g_unloading.load() &&
                       GetWindowRect(wnd, &current) && current.left == rc.left) {
                    Sleep(8);
                }
            }
        }
    }

    void NotifyExistingNotificationCenters() {
        PublishNotificationCenterPolicy();
        UINT message = NotificationCenterRevealMessage();
        if (!message) return;
        HWND wnd = nullptr;
        while ((wnd = FindWindowExW(nullptr, wnd, L"Windows.UI.Core.CoreWindow", nullptr))) {
            if (IsNotificationCenterHost(wnd, L"ShellExperienceHost.exe")) {
                PostMessageW(wnd, message, 0, 0);
            }
        }
    }

    // The primary TrayNotifyWnd's target in screen coordinates while a
    // TrayInFrame tray is moved. Explorer re-applies the tray's layout rectangle
    // (the right end) to that window after taskbar relayouts and setting changes;
    // the window-position hooks redirect those moves here.
    std::mutex g_notifyRedirectLock;
    HWND g_notifyRedirectWindow = nullptr;  // Protected by g_notifyRedirectLock.
    RECT g_notifyRedirectTarget{};          // Protected by g_notifyRedirectLock.
    std::atomic<HWND> g_redirectNotifyWindow{ nullptr };
    std::atomic<int> g_notifyRedirects{ 0 };

    void SetNotifyRedirect(HWND notify, RECT const& target) {
        {
            std::lock_guard<std::mutex> lock(g_notifyRedirectLock);
            g_notifyRedirectWindow = notify;
            g_notifyRedirectTarget = target;
        }
        g_redirectNotifyWindow.store(notify, std::memory_order_release);
    }

    void ClearNotifyRedirect() {
        g_redirectNotifyWindow.store(nullptr, std::memory_order_release);
        std::lock_guard<std::mutex> lock(g_notifyRedirectLock);
        g_notifyRedirectWindow = nullptr;
    }

    // Explorer only. Rewrites a move of the redirected TrayNotifyWnd to the moved
    // tray's rectangle, in the parent's client coordinates. A z-order-only call
    // (SWP_NOMOVE and SWP_NOSIZE) is left alone.
    bool TryRedirectNotifyMove(HWND hWnd, UINT flags, int* x, int* y, int* cx,
        int* cy) {
        if (g_targetProcess != TargetProcess::Explorer || !hWnd || g_inWindowPos ||
            hWnd != g_redirectNotifyWindow.load(std::memory_order_acquire) ||
            (flags & (SWP_NOMOVE | SWP_NOSIZE)) == (SWP_NOMOVE | SWP_NOSIZE)) {
            return false;
        }
        RECT target{};
        {
            std::lock_guard<std::mutex> lock(g_notifyRedirectLock);
            if (g_notifyRedirectWindow != hWnd) {
                return false;
            }
            target = g_notifyRedirectTarget;
        }
        POINT origin{ target.left, target.top };
        if (HWND parent = GetParent(hWnd)) {
            ScreenToClient(parent, &origin);
        }
        int newCx = target.right - target.left;
        int newCy = target.bottom - target.top;
        if (++g_notifyRedirects <= 5) {
            Wh_Log(L"Redirected a TrayNotifyWnd move (%d,%d %dx%d flags=0x%X) to "
                L"(%ld,%ld %dx%d)",
                *x, *y, *cx, *cy, flags, origin.x, origin.y, newCx, newCy);
        }
        *x = origin.x;
        *y = origin.y;
        *cx = newCx;
        *cy = newCy;
        return true;
    }

    BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
        HWND hWndInsertAfter,
        int X,
        int Y,
        int cx,
        int cy,
        UINT uFlags) {
        HookScope scope;
        if (g_targetProcess == TargetProcess::Explorer && !g_inWindowPos) {
            uFlags = NotificationCenterMoveFlags(hWnd, uFlags, L"ShellExperienceHost.exe");
        }
        if (!g_inWindowPos && (uFlags & SWP_NOMOVE) && !(uFlags & SWP_NOSIZE)) {
            ObserveNotificationCenter(hWnd);
        }
        // A cross-thread asynchronous request can take effect after settings
        // change or unload. Leave its coordinates and delivery to the caller.
        bool asynchronousShellMove = g_targetProcess != TargetProcess::Explorer &&
            (uFlags & SWP_ASYNCWINDOWPOS) &&
            GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId();
        FlyoutPlacementChange change;
        if (TryRedirectNotifyMove(hWnd, uFlags, &X, &Y, &cx, &cy)) {
            uFlags &= ~(SWP_NOMOVE | SWP_NOSIZE);
        }
        else if (!asynchronousShellMove && !g_inWindowPos && hWnd && !(uFlags & SWP_HIDEWINDOW) &&
            (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) == 0) {
            WCHAR className[8]{};
            if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0) {
                wchar_t first = className[0];
                if (first == L'T' || first == L't' || first == L'C' ||
                    first == L'c' || first == L'W' || first == L'w') {
                    RECT rc{};
                    bool needExisting =
                        (uFlags & (SWP_NOMOVE | SWP_NOSIZE)) != 0;
                    if (!needExisting || GetWindowRect(hWnd, &rc)) {
                        int targetX = (uFlags & SWP_NOMOVE) ? rc.left : X;
                        int targetY = (uFlags & SWP_NOMOVE) ? rc.top : Y;
                        int targetW =
                            (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
                        int targetH =
                            (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;
                        if (IsColdNotificationCenterSize(hWnd, uFlags, rc, X, Y, cx, cy)) {
                            targetX = X;
                            targetY = Y;
                        }
                        int desiredX = targetX;
                        if (TryComputeManagedWindowX(hWnd, targetX, targetY,
                            targetW, targetH, &desiredX, change)) {
                            X = desiredX;
                            Y = targetY;
                            uFlags &= ~SWP_NOMOVE;
                        }
                    }
                }
            }
        }

        WindowPosGuard guard;
        BOOL result = SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
        if (result) {
            change.Commit(hWnd);
        }
        return result;
    }

    BOOL WINAPI MoveWindow_Hook(HWND hWnd,
        int X,
        int Y,
        int nWidth,
        int nHeight,
        BOOL bRepaint) {
        HookScope scope;
        FlyoutPlacementChange change;
        if (TryRedirectNotifyMove(hWnd, 0, &X, &Y, &nWidth, &nHeight)) {
            // Redirected; MoveWindow always moves and sizes.
        }
        else if (!g_inWindowPos && hWnd && nWidth > 0 && nHeight > 0) {
            int desiredX = X;
            if (TryComputeManagedWindowX(hWnd, X, Y, nWidth, nHeight, &desiredX, change)) {
                X = desiredX;
            }
        }

        WindowPosGuard guard;
        BOOL result = MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
        if (result) {
            change.Commit(hWnd);
        }
        return result;
    }

    HDWP WINAPI DeferWindowPos_Hook(HDWP hWinPosInfo,
        HWND hWnd,
        HWND hWndInsertAfter,
        int x,
        int y,
        int cx,
        int cy,
        UINT uFlags) {
        HookScope scope;
        if (TryRedirectNotifyMove(hWnd, uFlags, &x, &y, &cx, &cy)) {
            uFlags &= ~(SWP_NOMOVE | SWP_NOSIZE);
        }
        return DeferWindowPos_Original(hWinPosInfo, hWnd, hWndInsertAfter, x, y,
            cx, cy, uFlags);
    }

    BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
        HookScope scope;
        if (!g_inWindowPos && hWnd && nCmdShow != SW_HIDE) {
            ObserveNotificationCenter(hWnd);
            RepositionManagedWindowIfNeeded(hWnd);
        }
        return ShowWindow_Original(hWnd, nCmdShow);
    }

    HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
        DWORD dwAttribute,
        LPCVOID pvAttribute,
        DWORD cbAttribute) {
        HookScope scope;
        if (!g_inWindowPos && dwAttribute == DWMWA_CLOAK &&
            cbAttribute == sizeof(BOOL) && pvAttribute &&
            !(*static_cast<const BOOL*>(pvAttribute)) && hwnd) {
            if (g_targetProcess == TargetProcess::Explorer) {
                RequestNotificationCenterPlacement(hwnd);
            }
            RepositionManagedWindowIfNeeded(hwnd);
        }
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
            cbAttribute);
    }

    // ---------------------------------------------------------------------------
    // XAML helpers & lossless internal tray mirroring
    // ---------------------------------------------------------------------------

    bool ClassHas(DependencyObject const& element, std::wstring_view token) {
        auto name = winrt::get_class_name(element);
        std::wstring_view view(name.c_str(), name.size());
        return view.find(token) != std::wstring_view::npos;
    }

    // Diagnostics for a changed taskbar tree after a Windows update. Each is logged
    // at most once or twice per load and is visible only with mod logging enabled.
    std::atomic<bool> g_loggedTrayHostMiss{ false };
    std::atomic<bool> g_loggedTaskbarHostMiss{ false };
    std::atomic<int> g_dispatchMisses{ 0 };

    std::wstring DescribeElement(DependencyObject const& object) {
        if (!object) {
            return L"(null)";
        }
        std::wstring text(winrt::get_class_name(object));
        if (auto element = object.try_as<FrameworkElement>()) {
            auto name = element.Name();
            if (!name.empty()) {
                text += L'#';
                text += name;
            }
        }
        return text;
    }

    // Root-relative left edge and width in DIP, e.g. " @1520.0+48.0".
    std::wstring DescribeBounds(DependencyObject const& object) {
        auto element = object.try_as<FrameworkElement>();
        if (!element) {
            return L"";
        }
        try {
            auto origin = element.TransformToVisual(nullptr).TransformPoint(
                winrt::Windows::Foundation::Point{ 0, 0 });
            wchar_t text[64];
            std::swprintf(text, std::size(text), L" @%.1f+%.1f", origin.X,
                element.ActualWidth());
            return text;
        }
        catch (...) {
            return L" @?";
        }
    }

    void LogHostGridMissOnce(FrameworkElement const& start) {
        bool tray = ClassHas(start, L"SystemTray.SystemTrayFrame");
        auto& logged = tray ? g_loggedTrayHostMiss : g_loggedTaskbarHostMiss;
        if (logged.exchange(true)) {
            return;
        }
        Wh_Log(L"Host grid not found from %s%s; ancestors:",
            DescribeElement(start).c_str(), DescribeBounds(start).c_str());
        DependencyObject current = start;
        for (int depth = 1; depth <= 10; ++depth) {
            current = Media::VisualTreeHelper::GetParent(current);
            if (!current) {
                break;
            }
            int count = Media::VisualTreeHelper::GetChildrenCount(current);
            bool listAll = ClassHas(current, L"ItemsRepeater");
            std::wstring line = DescribeElement(current) + DescribeBounds(current) +
                L" children=" + std::to_wstring(count) +
                (listAll ? L" (listed below)" : L":");
            for (int i = 0; !listAll && i < count && i < 6; ++i) {
                line += L' ';
                line += DescribeElement(Media::VisualTreeHelper::GetChild(current, i));
            }
            Wh_Log(L"  [%d] %s", depth, line.c_str());
            // A changed taskbar may host the tray as an item of a repeater.
            for (int i = 0; listAll && i < count && i < 40; ++i) {
                auto child = Media::VisualTreeHelper::GetChild(current, i);
                Wh_Log(L"      item %d: %s%s", i, DescribeElement(child).c_str(),
                    DescribeBounds(child).c_str());
            }
        }
    }

    FrameworkElement AsFrameworkElement(void* instance) {
        FrameworkElement element = nullptr;
        if (!instance) {
            return element;
        }
        reinterpret_cast<IUnknown*>(instance)->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
        return element;
    }

    FrameworkElement FindDescendantByName(DependencyObject const& root,
        std::wstring_view targetName,
        int maxDepth) {
        if (!root || maxDepth < 0) {
            return nullptr;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(root, i);
            if (!child) {
                continue;
            }
            if (auto fe = child.try_as<FrameworkElement>()) {
                if (fe.Name() == targetName) {
                    return fe;
                }
            }
            if (maxDepth > 0) {
                if (auto found =
                    FindDescendantByName(child, targetName, maxDepth - 1)) {
                    return found;
                }
            }
        }
        return nullptr;
    }

    bool HasPrimaryTrayDescendant(DependencyObject const& root, int maxDepth) {
        if (!root || maxDepth < 0) {
            return false;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(root, i);
            if (!child) {
                continue;
            }
            if (auto fe = child.try_as<FrameworkElement>()) {
                auto name = fe.Name();
                // A clock-only secondary tray can contain these same template
                // parts collapsed or without layout width.
                if ((name == L"NotifyIconStack" ||
                     name == L"NotificationAreaIcons" ||
                     name == L"ControlCenterButton") &&
                    fe.Visibility() == Visibility::Visible && fe.ActualWidth() >= 1.0) {
                    return true;
                }
            }
            if (maxDepth > 0 && HasPrimaryTrayDescendant(child, maxDepth - 1)) {
                return true;
            }
        }
        return false;
    }

    bool IsPrimarySystemTrayFrame(FrameworkElement const& element) {
        return ClassHas(element, L"SystemTray.SystemTrayFrame") &&
            HasPrimaryTrayDescendant(element, 4);
    }

    MirroredElementRecord& EnsureMirrorRecord(
        std::vector<MirroredElementRecord>& records,
        FrameworkElement const& fe) {
        void* abi = winrt::get_abi(fe);
        for (auto& rec : records) {
            if (rec.abiKey == abi) {
                if (auto existing = rec.element.get()) {
                    return rec;
                }
            }
        }
        records.erase(
            std::remove_if(records.begin(), records.end(),
                [](MirroredElementRecord const& r) {
                    return !r.element.get();
                }),
            records.end());
        MirroredElementRecord created;
        created.abiKey = abi;
        created.element = winrt::make_weak(fe);
        records.push_back(std::move(created));
        return records.back();
    }

    void InvalidateElementAndParentArrange(DependencyObject const& obj) {
        if (!obj) {
            return;
        }
        if (auto ui = obj.try_as<UIElement>()) {
            ui.InvalidateArrange();
        }
        if (auto parent = Media::VisualTreeHelper::GetParent(obj).try_as<UIElement>()) {
            parent.InvalidateArrange();
        }
    }

    void InvalidateSubtreeToRoot(DependencyObject const& start,
        DependencyObject const& stopInclusive) {
        DependencyObject cur = start;
        for (int depth = 0; depth < 12 && cur; ++depth) {
            if (auto ui = cur.try_as<UIElement>()) {
                ui.InvalidateMeasure();
                ui.InvalidateArrange();
            }
            if (stopInclusive && cur == stopInclusive) {
                break;
            }
            cur = Media::VisualTreeHelper::GetParent(cur);
        }
    }

    bool SetTrackedFlowDirection(std::vector<MirroredElementRecord>& records,
        FrameworkElement const& fe,
        FlowDirection desired,
        FlowDirection fallbackDefault =
        FlowDirection::LeftToRight) {
        auto& rec = EnsureMirrorRecord(records, fe);
        if (!rec.flow.tracked) {
            bool hadLocal =
                (fe.ReadLocalValue(FrameworkElement::FlowDirectionProperty()) !=
                    DependencyProperty::UnsetValue());
            FlowDirection current = fe.FlowDirection();
            if (hadLocal && current != fallbackDefault &&
                fallbackDefault == FlowDirection::LeftToRight) {
                // Self-heal if a prior session left a local RTL override behind.
                hadLocal = false;
                current = fallbackDefault;
            }
            rec.flow.hadLocal = hadLocal;
            rec.flow.original = current;
            rec.flow.tracked = true;
        }
        if (fe.FlowDirection() == desired) {
            return false;
        }
        fe.FlowDirection(desired);
        InvalidateElementAndParentArrange(fe);
        return true;
    }

    bool SetTrackedHorizontalAlignment(std::vector<MirroredElementRecord>& records,
        FrameworkElement const& fe,
        HorizontalAlignment desired) {
        auto& rec = EnsureMirrorRecord(records, fe);
        if (!rec.horizAlign.tracked) {
            rec.horizAlign.hadLocal = (fe.ReadLocalValue(
                FrameworkElement::
                HorizontalAlignmentProperty()) !=
                DependencyProperty::UnsetValue());
            rec.horizAlign.original = fe.HorizontalAlignment();
            rec.horizAlign.tracked = true;
        }
        if (fe.HorizontalAlignment() == desired) {
            return false;
        }
        fe.HorizontalAlignment(desired);
        fe.InvalidateMeasure();
        InvalidateElementAndParentArrange(fe);
        return true;
    }

    bool SetTrackedTextAlignment(std::vector<MirroredElementRecord>& records,
        Controls::TextBlock const& tb,
        TextAlignment desired) {
        auto& rec = EnsureMirrorRecord(records, tb);
        if (!rec.textAlign.tracked) {
            rec.textAlign.hadLocal =
                (tb.ReadLocalValue(Controls::TextBlock::TextAlignmentProperty()) !=
                    DependencyProperty::UnsetValue());
            rec.textAlign.original = tb.TextAlignment();
            rec.textAlign.tracked = true;
        }
        if (tb.TextAlignment() == desired) {
            return false;
        }
        tb.TextAlignment(desired);
        tb.InvalidateMeasure();
        InvalidateElementAndParentArrange(tb);
        return true;
    }

    bool ReverseFirstHorizontalItemsPanelImpl(
        std::vector<MirroredElementRecord>& records,
        DependencyObject const& root,
        int maxDepth,
        FlowDirection outerDefault,
        bool& changed) {
        if (!root || maxDepth < 0) {
            return false;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(root, i);
            if (!child) {
                continue;
            }
            if (child.try_as<Controls::ItemsPresenter>()) {
                int panelCount = Media::VisualTreeHelper::GetChildrenCount(child);
                for (int p = 0; p < panelCount; ++p) {
                    auto panelObj = Media::VisualTreeHelper::GetChild(child, p);
                    auto panelFe = panelObj.try_as<FrameworkElement>();
                    if (!panelFe) {
                        continue;
                    }
                    if (auto sp = panelObj.try_as<Controls::StackPanel>()) {
                        if (sp.Orientation() != Controls::Orientation::Horizontal) {
                            continue;
                        }
                    }
                    else if (auto isp =
                        panelObj.try_as<Controls::ItemsStackPanel>()) {
                        if (isp.Orientation() !=
                            Controls::Orientation::Horizontal) {
                            continue;
                        }
                    }
                    else if (!panelObj.try_as<Controls::Panel>()) {
                        continue;
                    }

                    changed = SetTrackedFlowDirection(
                        records, panelFe, FlowDirection::RightToLeft,
                        outerDefault) ||
                        changed;
                    int itemCount =
                        Media::VisualTreeHelper::GetChildrenCount(panelFe);
                    for (int k = 0; k < itemCount; ++k) {
                        if (auto itemFe =
                            Media::VisualTreeHelper::GetChild(panelFe, k)
                            .try_as<FrameworkElement>()) {
                            changed = SetTrackedFlowDirection(
                                records, itemFe,
                                FlowDirection::LeftToRight,
                                outerDefault) ||
                                changed;
                        }
                    }
                }
                return true;
            }
            if (maxDepth > 0 &&
                ReverseFirstHorizontalItemsPanelImpl(records, child, maxDepth - 1,
                    outerDefault, changed)) {
                return true;
            }
        }
        return false;
    }

    bool ReverseFirstHorizontalItemsPanel(
        std::vector<MirroredElementRecord>& records,
        DependencyObject const& root,
        int maxDepth,
        FlowDirection outerDefault) {
        bool changed = false;
        ReverseFirstHorizontalItemsPanelImpl(records, root, maxDepth, outerDefault,
            changed);
        return changed;
    }

    bool AlignClockElementsLeft(std::vector<MirroredElementRecord>& records,
        DependencyObject const& root,
        int maxDepth) {
        if (!root || maxDepth < 0) {
            return false;
        }
        bool changed = false;
        int count = Media::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(root, i);
            if (!child) {
                continue;
            }
            if (auto fe = child.try_as<FrameworkElement>()) {
                auto name = fe.Name();
                if (name == L"DateTimeStackPanel") {
                    changed = SetTrackedHorizontalAlignment(
                        records, fe, HorizontalAlignment::Left) ||
                        changed;
                }
                else if (name == L"TimeInnerTextBlock" ||
                    name == L"DateInnerTextBlock") {
                    if (fe.HorizontalAlignment() == HorizontalAlignment::Right) {
                        changed = SetTrackedHorizontalAlignment(
                            records, fe, HorizontalAlignment::Left) ||
                            changed;
                    }
                    if (auto tb = fe.try_as<Controls::TextBlock>()) {
                        changed = SetTrackedTextAlignment(records, tb,
                            TextAlignment::Left) ||
                            changed;
                    }
                }
            }
            if (maxDepth > 0) {
                changed =
                    AlignClockElementsLeft(records, child, maxDepth - 1) || changed;
            }
        }
        return changed;
    }

    bool ApplyMirroredTrayElements(std::vector<MirroredElementRecord>& records,
        FrameworkElement const& trayFrame) {
        if (!trayFrame) {
            return false;
        }
        FrameworkElement trayGrid =
            FindDescendantByName(trayFrame, L"SystemTrayFrameGrid", 5);
        if (!trayGrid) {
            return false;
        }

        const FlowDirection outerDefault = trayFrame.FlowDirection();
        bool changed = SetTrackedFlowDirection(
            records, trayGrid, FlowDirection::RightToLeft, outerDefault);

        int childCount = Media::VisualTreeHelper::GetChildrenCount(trayGrid);
        for (int i = 0; i < childCount; ++i) {
            auto child =
                Media::VisualTreeHelper::GetChild(trayGrid, i)
                .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }

            // Stop RTL inheritance on every direct child so glyphs, badges, text,
            // tooltips, and context menus stay LeftToRight.
            changed = SetTrackedFlowDirection(
                records, child, FlowDirection::LeftToRight,
                outerDefault) ||
                changed;

            auto name = child.Name();
            if (name == L"ShowDesktopStack") {
                if (auto pipe =
                    FindDescendantByName(child, L"ShowDesktopPipe", 16)) {
                    if (auto pipeParent = Media::VisualTreeHelper::GetParent(pipe)
                        .try_as<Controls::Grid>()) {
                        changed = SetTrackedFlowDirection(
                            records, pipeParent,
                            FlowDirection::RightToLeft, outerDefault) ||
                            changed;
                    }
                }
                continue;
            }
            if (name == L"NotifyIconStack") {
                continue;
            }

            if (name == L"NotificationCenterButton" ||
                name == L"ControlCenterButton" ||
                name == L"NotificationAreaIcons" || name == L"MainStack" ||
                name == L"NonActivatableStack" ||
                ClassHas(child, L"SystemTray.OmniButton") ||
                ClassHas(child, L"SystemTray.NotificationAreaIcons") ||
                ClassHas(child, L"SystemTray.Stack")) {
                changed = ReverseFirstHorizontalItemsPanel(records, child, 12,
                    outerDefault) ||
                    changed;
            }

            if (name == L"NotificationCenterButton" ||
                name == L"SecondaryClockStack") {
                changed = AlignClockElementsLeft(records, child, 20) || changed;
            }
        }

        if (changed) {
            InvalidateSubtreeToRoot(trayGrid, trayFrame);
        }
        return changed;
    }

    bool RestoreMirroredElementRecords(
        std::vector<MirroredElementRecord> const& records,
        FrameworkElement const& trayFrame = nullptr) {
        bool changed = false;
        for (auto const& rec : records) {
            auto fe = rec.element.get();
            if (!fe) {
                continue;
            }
            if (rec.flow.tracked) {
                if (rec.flow.hadLocal) {
                    if (fe.FlowDirection() != rec.flow.original) {
                        fe.FlowDirection(rec.flow.original);
                        InvalidateElementAndParentArrange(fe);
                        changed = true;
                    }
                }
                else if (fe.ReadLocalValue(
                    FrameworkElement::FlowDirectionProperty()) !=
                    DependencyProperty::UnsetValue()) {
                    fe.ClearValue(FrameworkElement::FlowDirectionProperty());
                    InvalidateElementAndParentArrange(fe);
                    changed = true;
                }
            }
            if (rec.horizAlign.tracked) {
                bool localChanged = false;
                if (rec.horizAlign.hadLocal) {
                    if (fe.HorizontalAlignment() != rec.horizAlign.original) {
                        fe.HorizontalAlignment(rec.horizAlign.original);
                        localChanged = true;
                    }
                }
                else {
                    if (fe.ReadLocalValue(
                        FrameworkElement::HorizontalAlignmentProperty()) !=
                        DependencyProperty::UnsetValue()) {
                        fe.ClearValue(
                            FrameworkElement::HorizontalAlignmentProperty());
                        localChanged = true;
                    }
                    if (fe.HorizontalAlignment() != rec.horizAlign.original) {
                        fe.HorizontalAlignment(rec.horizAlign.original);
                        localChanged = true;
                    }
                }
                if (localChanged) {
                    fe.InvalidateMeasure();
                    InvalidateElementAndParentArrange(fe);
                    changed = true;
                }
            }
            if (rec.textAlign.tracked) {
                if (auto tb = fe.try_as<Controls::TextBlock>()) {
                    bool localChanged = false;
                    if (rec.textAlign.hadLocal) {
                        if (tb.TextAlignment() != rec.textAlign.original) {
                            tb.TextAlignment(rec.textAlign.original);
                            localChanged = true;
                        }
                    }
                    else {
                        if (tb.ReadLocalValue(
                            Controls::TextBlock::TextAlignmentProperty()) !=
                            DependencyProperty::UnsetValue()) {
                            tb.ClearValue(
                                Controls::TextBlock::TextAlignmentProperty());
                            localChanged = true;
                        }
                        if (tb.TextAlignment() != rec.textAlign.original) {
                            tb.TextAlignment(rec.textAlign.original);
                            localChanged = true;
                        }
                    }
                    if (localChanged) {
                        tb.InvalidateMeasure();
                        InvalidateElementAndParentArrange(tb);
                        changed = true;
                    }
                }
            }
        }
        if (changed && trayFrame) {
            if (auto trayGrid =
                FindDescendantByName(trayFrame, L"SystemTrayFrameGrid", 5)) {
                InvalidateSubtreeToRoot(trayGrid, trayFrame);
            }
            else {
                InvalidateSubtreeToRoot(trayFrame, trayFrame);
            }
        }
        return changed;
    }

    // ---------------------------------------------------------------------------
    // Host grid column placement & centering spacer
    // ---------------------------------------------------------------------------

    bool SetColumn(FrameworkElement const& element, int column) {
        if (Controls::Grid::GetColumn(element) == column) {
            return false;
        }
        Controls::Grid::SetColumn(element, column);
        return true;
    }

    bool SetColumnSpan(FrameworkElement const& element, int span) {
        if (Controls::Grid::GetColumnSpan(element) == span) {
            return false;
        }
        Controls::Grid::SetColumnSpan(element, span);
        return true;
    }

    bool SetAlignment(FrameworkElement const& element,
        HorizontalAlignment alignment) {
        if (element.HorizontalAlignment() == alignment) {
            return false;
        }
        element.HorizontalAlignment(alignment);
        return true;
    }

    bool SetWidth(Controls::ColumnDefinition const& definition,
        GridLength const& width) {
        if (definition.Width() == width) {
            return false;
        }
        definition.Width(width);
        return true;
    }

    bool IsTaskbarHostGrid(Controls::Grid const& grid) {
        bool hasTray = false;
        bool hasTaskbar = false;
        int childCount = Media::VisualTreeHelper::GetChildrenCount(grid);
        for (int i = 0; i < childCount; ++i) {
            auto child =
                Media::VisualTreeHelper::GetChild(grid, i)
                .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            if (ClassHas(child, L"SystemTray.SystemTrayFrame")) {
                hasTray = true;
            }
            else if (ClassHas(child, L"Taskbar.TaskbarFrame")) {
                hasTaskbar = true;
            }
        }
        return hasTray && hasTaskbar;
    }

    Controls::Grid FindHostGrid(FrameworkElement const& start) {
        FrameworkElement current = start;
        for (int depth = 0; depth < 8 && current; ++depth) {
            auto parent = Media::VisualTreeHelper::GetParent(current)
                .try_as<FrameworkElement>();
            if (!parent) {
                break;
            }
            if (auto grid = parent.try_as<Controls::Grid>()) {
                if (IsTaskbarHostGrid(grid)) {
                    return grid;
                }
            }
            current = parent;
        }
        return nullptr;
    }

    FrameworkElement FindTrayChildOfGrid(Controls::Grid const& grid) {
        int childCount = Media::VisualTreeHelper::GetChildrenCount(grid);
        for (int i = 0; i < childCount; ++i) {
            auto child =
                Media::VisualTreeHelper::GetChild(grid, i)
                .try_as<FrameworkElement>();
            if (child && ClassHas(child, L"SystemTray.SystemTrayFrame")) {
                return child;
            }
        }
        return nullptr;
    }

    bool IsGridAlreadyMutated(Controls::Grid const& grid) {
        auto definitions = grid.ColumnDefinitions();
        if (definitions.Size() != 3 ||
            definitions.GetAt(0).Width().GridUnitType != GridUnitType::Auto ||
            definitions.GetAt(1).Width().GridUnitType != GridUnitType::Star) {
            return false;
        }
        if (auto tray = FindTrayChildOfGrid(grid)) {
            return Controls::Grid::GetColumn(tray) == 0 &&
                tray.HorizontalAlignment() == HorizontalAlignment::Left;
        }
        return false;
    }

    GridState* FindStateLocked(void* abiKey) {
        for (auto& state : g_states) {
            if (state.abiKey == abiKey && state.grid.get()) {
                return &state;
            }
        }
        return nullptr;
    }

    void PruneExpiredStatesLocked() {
        g_states.erase(
            std::remove_if(g_states.begin(), g_states.end(),
                [](GridState const& s) { return !s.grid.get(); }),
            g_states.end());
    }

    bool EnsureGridCaptured(Controls::Grid const& grid) {
        void* abiKey = winrt::get_abi(grid);
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            PruneExpiredStatesLocked();
            if (GridState* existing = FindStateLocked(abiKey)) {
                if (existing->captured) {
                    return true;
                }
            }
        }

        // Read XAML properties outside g_stateLock to prevent lock inversion.
        // Capturing runs on the XAML owner thread. The private dispatch window
        // must be established there; queued messages carry no WinRT delegates.
        auto dispatcher = g_unloading.load(std::memory_order_acquire)
            ? 0 : UiDispatch::EnsureForCurrentThread();
        if (!dispatcher) {
            // Never mutate a grid whose owner thread we cannot reach for teardown.
            // One miss is expected while the endpoint window is being created.
            int misses = ++g_dispatchMisses;
            if (!g_unloading.load(std::memory_order_acquire) &&
                (misses == 2 || misses == 50)) {
                Wh_Log(L"UI dispatch endpoint unavailable (miss %d, thread %u)",
                    misses, static_cast<unsigned>(GetCurrentThreadId()));
            }
            return false;
        }

        auto definitions = grid.ColumnDefinitions();
        int childCount = Media::VisualTreeHelper::GetChildrenCount(grid);
        bool alreadyMutated = IsGridAlreadyMutated(grid);

        int originalCount = 0;
        std::vector<GridLength> originalWidths;
        if (!alreadyMutated) {
            originalCount = static_cast<int>(definitions.Size());
            originalWidths.reserve(originalCount);
            for (uint32_t i = 0; i < definitions.Size(); ++i) {
                originalWidths.push_back(definitions.GetAt(i).Width());
            }
        }

        std::vector<ChildState> children;
        children.reserve(childCount);
        for (int i = 0; i < childCount; ++i) {
            auto child =
                Media::VisualTreeHelper::GetChild(grid, i)
                .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            ChildState cs;
            cs.element = winrt::make_weak(child);
            if (alreadyMutated) {
                cs.column = 0;
                cs.columnSpan = 1;
                if (ClassHas(child, L"SystemTray.SystemTrayFrame")) {
                    cs.alignment = HorizontalAlignment::Right;
                }
                else if (ClassHas(child, L"Taskbar.TaskbarFrame")) {
                    cs.alignment = HorizontalAlignment::Stretch;
                }
                else {
                    cs.alignment = child.HorizontalAlignment();
                }
            }
            else {
                cs.column = Controls::Grid::GetColumn(child);
                cs.columnSpan = Controls::Grid::GetColumnSpan(child);
                cs.alignment = child.HorizontalAlignment();
            }
            children.push_back(std::move(cs));
        }

        std::lock_guard<std::mutex> lock(g_stateLock);
        GridState* state = FindStateLocked(abiKey);
        if (!state) {
            GridState created;
            created.abiKey = abiKey;
            created.grid = winrt::make_weak(grid);
            created.dispatchKey = g_nextGridDispatchKey++;
            created.ownerThreadId = GetCurrentThreadId();
            g_states.push_back(std::move(created));
            state = &g_states.back();
        }
        if (dispatcher && !state->dispatcher) {
            state->dispatcher = dispatcher;
        }
        if (!state->captured) {
            state->originalCount = originalCount;
            state->originalWidths = std::move(originalWidths);
            state->children = std::move(children);
            state->captured = true;
            Wh_Log(L"Captured host grid: columns=%d children=%d mutated=%d thread=%u",
                originalCount, childCount, alreadyMutated ? 1 : 0,
                static_cast<unsigned>(state->ownerThreadId));
        }
        return true;
    }

    void SyncGridMirrorState(Controls::Grid const& grid,
        FrameworkElement const& trayChild) {
        if (!trayChild) {
            return;
        }
        void* abiKey = winrt::get_abi(grid);
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            GridState* state = FindStateLocked(abiKey);
            if (!state || !state->captured || !state->dispatcher) {
                // The measure-only fallback also reaches this helper. If endpoint
                // creation failed, do not apply mirroring with nowhere to retain
                // its original values or dispatch their restoration.
                return;
            }
        }

        if (ShouldMirrorTray()) {
            std::vector<MirroredElementRecord> records;
            {
                std::lock_guard<std::mutex> lock(g_stateLock);
                if (GridState* state = FindStateLocked(abiKey)) {
                    records = std::move(state->mirroredElements);
                }
            }
            ApplyMirroredTrayElements(records, trayChild);
            {
                std::lock_guard<std::mutex> lock(g_stateLock);
                if (GridState* state = FindStateLocked(abiKey)) {
                    state->mirroredElements = std::move(records);
                }
            }
        }
        else {
            std::vector<MirroredElementRecord> toRestore;
            {
                std::lock_guard<std::mutex> lock(g_stateLock);
                if (GridState* state = FindStateLocked(abiKey)) {
                    toRestore = std::move(state->mirroredElements);
                    state->mirroredElements.clear();
                }
            }
            if (!toRestore.empty()) {
                RestoreMirroredElementRecords(toRestore, trayChild);
            }
        }
    }

    void QueueAsyncGridApply(Controls::Grid const& grid);
    void RearmSettleTimerLocked();
    void UpdateVisualRootLayout(UIElement const& start);

    bool EnsureColumns(Controls::Grid const& grid, double spacerWidth) {
        auto definitions = grid.ColumnDefinitions();
        bool changed = false;
        while (definitions.Size() < 3) {
            definitions.Append(Controls::ColumnDefinition());
            changed = true;
        }

        GridLength tray{ 0.0, GridUnitType::Auto };
        GridLength middle{ 1.0, GridUnitType::Star };
        GridLength spacer = spacerWidth >= 1.0
            ? GridLength{ spacerWidth, GridUnitType::Pixel }
        : GridLength{ 0.0, GridUnitType::Auto };
        changed = SetWidth(definitions.GetAt(0), tray) || changed;
        changed = SetWidth(definitions.GetAt(1), middle) || changed;
        changed = SetWidth(definitions.GetAt(2), spacer) || changed;
        return changed;
    }

    bool PlaceTray(Controls::Grid const& grid,
        bool inLayoutPass = false,
        bool syncMirror = true) {
        if (!EnsureGridCaptured(grid)) {
            return false;
        }

        FrameworkElement trayChild = FindTrayChildOfGrid(grid);
        if (inLayoutPass && grid.ColumnDefinitions().Size() < 3) {
            if (syncMirror) {
                SyncGridMirrorState(grid, trayChild);
            }
            QueueAsyncGridApply(grid);
            return false;
        }

        double trayActualW = trayChild ? trayChild.ActualWidth() : 0.0;
        double gridActualW = grid.ActualWidth();
        void* abiKey = winrt::get_abi(grid);

        double spacerWidth = 0.0;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* found = FindStateLocked(abiKey)) {
                found->restored = false;
                if (found->settling.width < 1.0 && trayActualW >= 1.0) {
                    found->settling.width =
                        gridActualW >= 1.0
                        ? std::max(0.0,
                            std::min(trayActualW, gridActualW - trayActualW))
                        : trayActualW;
                }
                spacerWidth = found->settling.width;
            }
        }

        bool changed = EnsureColumns(grid, spacerWidth);
        int childCount = Media::VisualTreeHelper::GetChildrenCount(grid);
        for (int i = 0; i < childCount; ++i) {
            auto child =
                Media::VisualTreeHelper::GetChild(grid, i)
                .try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            if (ClassHas(child, L"SystemTray.SystemTrayFrame")) {
                changed = SetColumn(child, 0) || changed;
                changed = SetColumnSpan(child, 1) || changed;
                changed = SetAlignment(child, HorizontalAlignment::Left) || changed;
            }
            else if (ClassHas(child, L"Taskbar.TaskbarFrame")) {
                changed = SetColumn(child, 1) || changed;
                changed = SetColumnSpan(child, 1) || changed;
                changed =
                    SetAlignment(child, HorizontalAlignment::Stretch) || changed;
            }
            else if (child.HorizontalAlignment() ==
                HorizontalAlignment::Stretch) {
                // Keep stretched background elements spanning all three columns.
                changed = SetColumn(child, 0) || changed;
                changed = SetColumnSpan(child, 3) || changed;
            }
            else if (Controls::Grid::GetColumn(child) == 0) {
                changed = SetColumn(child, 1) || changed;
                changed = SetColumnSpan(child, 1) || changed;
            }
        }

        if (syncMirror) {
            SyncGridMirrorState(grid, trayChild);
        }

        if (changed && trayChild) {
            trayChild.InvalidateArrange();
        }
        return changed;
    }

    bool RestoreGrid(Controls::Grid const& grid, bool inLayoutPass = false) {
        bool isMutated = IsGridAlreadyMutated(grid);
        if (isMutated && !EnsureGridCaptured(grid)) {
            return false;
        }

        int targetCount = -1;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* state = FindStateLocked(winrt::get_abi(grid))) {
                if (state->captured) {
                    // Already back on the Windows layout and nothing re-mutated
                    // it: skip the snapshot copy and per-child property writes
                    // that would otherwise run on every taskbar measure pass.
                    if (state->restored && !isMutated &&
                        state->mirroredElements.empty()) {
                        return false;
                    }
                    targetCount = state->originalCount;
                }
            }
        }
        if (targetCount < 0) {
            return false;
        }

        auto definitions = grid.ColumnDefinitions();
        if (inLayoutPass &&
            static_cast<int>(definitions.Size()) != targetCount) {
            QueueAsyncGridApply(grid);
            return false;
        }

        GridSnapshot snap;
        bool haveSnapshot = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* state = FindStateLocked(winrt::get_abi(grid))) {
                if (state->captured) {
                    snap.originalCount = state->originalCount;
                    snap.originalWidths = state->originalWidths;
                    snap.children = state->children;
                    snap.mirroredElements = std::move(state->mirroredElements);
                    state->mirroredElements.clear();
                    state->settling.Reset();
                    RearmSettleTimerLocked();
                    haveSnapshot = true;
                }
            }
        }

        if (!haveSnapshot) {
            return false;
        }

        FrameworkElement trayChild = FindTrayChildOfGrid(grid);
        if (!snap.mirroredElements.empty()) {
            RestoreMirroredElementRecords(snap.mirroredElements, trayChild);
        }

        while (static_cast<int>(definitions.Size()) > snap.originalCount) {
            definitions.RemoveAtEnd();
        }
        while (static_cast<int>(definitions.Size()) < snap.originalCount) {
            definitions.Append(Controls::ColumnDefinition());
        }
        for (int i = 0; i < snap.originalCount; ++i) {
            SetWidth(definitions.GetAt(i), snap.originalWidths[i]);
        }

        for (auto const& childState : snap.children) {
            if (auto child = childState.element.get()) {
                SetColumn(child, childState.column);
                SetColumnSpan(child, childState.columnSpan);
                SetAlignment(child, childState.alignment);
            }
        }

        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* state = FindStateLocked(winrt::get_abi(grid))) {
                state->restored = true;
            }
        }
        return true;
    }

    bool ApplyTrayInFrameBeforeLayout(FrameworkElement const& element,
        bool syncMirror);

    void ApplyFromElement(FrameworkElement const& element, bool syncMirror = true) {
        auto grid = FindHostGrid(element);
        if (!grid) {
            if (!ApplyTrayInFrameBeforeLayout(element, syncMirror)) {
                LogHostGridMissOnce(element);
            }
            return;
        }
        if (!ShouldPlaceOnLeft()) {
            RestoreGrid(grid, /*inLayoutPass=*/true);
            return;
        }
        PlaceTray(grid, /*inLayoutPass=*/true, syncMirror);
    }

    // ---------------------------------------------------------------------------
    // Primary Win32 TrayNotifyWnd synchronization & spacer settle timer
    // ---------------------------------------------------------------------------

    // Converts a rectangle in the taskbar island's XAML root coordinates (DIP) to
    // physical screen pixels, accepting it only if it lies on the taskbar.
    bool TryRootBoundsToScreenRect(winrt::Windows::Foundation::Rect const& bounds,
        RECT* screenRect) {
        HWND taskbar = FindCurrentProcessTaskbarWnd();
        if (!taskbar) {
            return false;
        }

        UINT dpi = GetDpiForWindow(taskbar);
        if (dpi < 96) {
            dpi = 96;
        }
        double scale = static_cast<double>(dpi) / 96.0;

        RECT taskbarRect{};
        if (!GetWindowRect(taskbar, &taskbarRect)) {
            return false;
        }
        POINT origin{ 0, 0 };
        ClientToScreen(taskbar, &origin);

        auto makeRect = [&](int originX, int originY) {
            RECT rect{};
            rect.left = originX + static_cast<int>(std::lround(bounds.X * scale));
            rect.top = originY + static_cast<int>(std::lround(bounds.Y * scale));
            rect.right =
                rect.left +
                std::max(1, static_cast<int>(std::lround(bounds.Width * scale)));
            rect.bottom =
                rect.top +
                std::max(1, static_cast<int>(std::lround(bounds.Height * scale)));
            return rect;
            };

        auto score = [&](RECT const& rect) {
            RECT intersection{};
            if (!IntersectRect(&intersection, &rect, &taskbarRect)) {
                return 0;
            }
            int area = (intersection.right - intersection.left) *
                (intersection.bottom - intersection.top);
            int wanted = (rect.right - rect.left) * (rect.bottom - rect.top);
            return (wanted <= 0 || area * 2 < wanted) ? 0 : area;
            };

        RECT asChild = makeRect(origin.x, origin.y);
        RECT asScreen = makeRect(0, 0);
        int childScore = score(asChild);
        int screenScore = score(asScreen);
        if (childScore == 0 && screenScore == 0) {
            return false;
        }

        RECT chosen = childScore >= screenScore ? asChild : asScreen;
        int width = chosen.right - chosen.left;
        int height = chosen.bottom - chosen.top;
        // Both rectangles are physical pixels at the taskbar's DPI, so the tray
        // may span up to the taskbar's own width at any scale or icon count.
        int taskbarWidth = taskbarRect.right - taskbarRect.left;
        int taskbarHeight = taskbarRect.bottom - taskbarRect.top;
        if (width < 40 || width > taskbarWidth || height < 16 ||
            height > taskbarHeight + 12) {
            return false;
        }
        *screenRect = chosen;
        return true;
    }

    bool TryGetElementScreenRect(FrameworkElement const& element,
        RECT* screenRect) {
        if (element.ActualWidth() < 1.0 || element.ActualHeight() < 1.0) {
            return false;
        }
        auto transform = element.TransformToVisual(nullptr);
        return TryRootBoundsToScreenRect(
            transform.TransformBounds(winrt::Windows::Foundation::Rect{
                0, 0, static_cast<float>(element.ActualWidth()),
                static_cast<float>(element.ActualHeight()) }),
                screenRect);
    }

    void PositionNotifyWindow(HWND notify, RECT const& screen) {
        HWND parent = GetParent(notify);
        POINT origin{ screen.left, screen.top };
        if (parent && (GetWindowLongPtrW(notify, GWL_STYLE) & WS_CHILD) != 0) {
            ScreenToClient(parent, &origin);
        }

        int width = screen.right - screen.left;
        int height = screen.bottom - screen.top;
        RECT current{};
        if (GetWindowRect(notify, &current) && current.left == screen.left &&
            current.top == screen.top && current.right - current.left == width &&
            current.bottom - current.top == height) {
            return;
        }

        WindowPosGuard guard;
        auto setPos = SetWindowPos_Original ? SetWindowPos_Original : &SetWindowPos;
        setPos(notify, nullptr, origin.x, origin.y, width, height,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        g_notifyMoved.store(true, std::memory_order_relaxed);
    }

    void RestoreNotifyWindow(FrameworkElement const& trayElement = nullptr) {
        HWND taskbar = FindCurrentProcessTaskbarWnd();
        HWND notify = taskbar
            ? FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd",
                nullptr)
            : nullptr;
        if (!taskbar || !notify) {
            return;
        }

        RECT taskbarRect{};
        RECT current{};
        if (!GetWindowRect(taskbar, &taskbarRect) ||
            !GetWindowRect(notify, &current)) {
            return;
        }

        int taskbarWidth = taskbarRect.right - taskbarRect.left;
        if (taskbarWidth <= 0) {
            return;
        }

        int taskbarMid = (taskbarRect.left + taskbarRect.right) / 2;
        if (!g_notifyMoved.load(std::memory_order_relaxed) &&
            current.left > taskbarMid) {
            return;
        }

        int width = std::max(1L, current.right - current.left);
        if (trayElement && IsPrimarySystemTrayFrame(trayElement) &&
            trayElement.ActualWidth() >= 1.0) {
            UINT dpi = GetDpiForWindow(taskbar);
            if (dpi < 96) {
                dpi = 96;
            }
            int scaled = static_cast<int>(std::lround(
                trayElement.ActualWidth() * static_cast<double>(dpi) / 96.0));
            // Same bound as left placement: an XAML width wider than the taskbar
            // is invalid, so restoration keeps the native width instead.
            if (scaled >= 40 && scaled <= taskbarWidth) {
                width = scaled;
            }
        }
        width = std::min(width, taskbarWidth);

        RECT restoreTarget{};
        restoreTarget.right = taskbarRect.right;
        restoreTarget.left = taskbarRect.right - width;
        restoreTarget.top = taskbarRect.top;
        restoreTarget.bottom = taskbarRect.bottom;

        PositionNotifyWindow(notify, restoreTarget);
        g_notifyMoved.store(false, std::memory_order_relaxed);
    }

    void SyncNotifyWindow(FrameworkElement const& element) {
        if (g_inSync > 0 || !IsPrimarySystemTrayFrame(element)) {
            return;
        }

        if (!ShouldPlaceOnLeft()) {
            RestoreNotifyWindow(element);
            return;
        }
        if (Controls::Grid::GetColumn(element) != 0) {
            return;
        }

        HWND taskbar = FindCurrentProcessTaskbarWnd();
        HWND notify = taskbar
            ? FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd",
                nullptr)
            : nullptr;
        if (!notify) {
            return;
        }

        RECT target{};
        if (!TryGetElementScreenRect(element, &target)) {
            return;
        }

        ReentrancyGuard syncGuard(g_inSync);
        PositionNotifyWindow(notify, target);
    }

    // BEGIN TRAY SETTLING INTEGRATION
    // Call only with g_stateLock held. Arming under the same lock as pending
    // changes prevents a later grid from overwriting an earlier grid's deadline.
    void RearmSettleTimerLocked() {
        if (!g_settleTimer) {
            return;
        }
        uint64_t next = 0;
        if (!g_unloading.load(std::memory_order_acquire)) {
            for (auto const& state : g_states) {
                auto const& request = state.settling;
                if (state.captured && request.pending && !request.queued &&
                    (!next || request.dueAt < next)) {
                    next = request.dueAt;
                }
            }
        }
        // Replacing an unchanged timer can postpone an overdue callback whenever
        // layout keeps reporting the same target. Leave that native wake intact.
        if (next == g_settleTimerDue) {
            return;
        }
        g_settleTimerDue = next;
        if (!next) {
            SetThreadpoolTimer(g_settleTimer, nullptr, 0, 0);
            return;
        }
        uint64_t now = GetTickCount64();
        uint64_t delay = next > now ? next - now : 1;
        ULARGE_INTEGER due{};
        due.QuadPart = static_cast<ULONGLONG>(-static_cast<int64_t>(delay) * 10000LL);
        FILETIME ftDue{};
        ftDue.dwLowDateTime = due.LowPart;
        ftDue.dwHighDateTime = due.HighPart;
        SetThreadpoolTimer(g_settleTimer, &ftDue, 0, 0);
    }

    void CancelGridSettlement(Controls::Grid const& g) {
        std::lock_guard<std::mutex> lock(g_stateLock);
        if (GridState* state = FindStateLocked(winrt::get_abi(g))) {
            state->settling.CancelPending();
        }
        RearmSettleTimerLocked();
    }

    void ApplySettledGridWidth(Controls::Grid const& g) {
        try {
            if (!ShouldPlaceOnLeft()) {
                CancelGridSettlement(g);
                return;
            }
            auto trayChild = FindTrayChildOfGrid(g);
            double width = trayChild ? trayChild.ActualWidth() : 0.0;
            double gridWidth = g.ActualWidth();
            if (width < 1.0 || !std::isfinite(width) || !std::isfinite(gridWidth)) {
                CancelGridSettlement(g);
                return;
            }
            double desiredSpacer = gridWidth >= 1.0
                ? std::max(0.0, std::min(width, gridWidth - width))
                : width;
            bool applyUpdate = false;
            {
                std::lock_guard<std::mutex> lock(g_stateLock);
                if (GridState* state = FindStateLocked(winrt::get_abi(g))) {
                    if (state->captured) {
                        applyUpdate = state->settling.Consume(GetTickCount64(), desiredSpacer);
                    }
                }
                RearmSettleTimerLocked();
            }
            if (applyUpdate) {
                // Consume the request before flushing our own layout. The hooks
                // skip these passes, and direct observations during the flush are
                // marked internal, so this apply cannot schedule itself again.
                {
                    ReentrancyGuard settlingGuard(g_inSettling);
                    ReentrancyGuard applyGuard(g_inApply);
                    EnsureColumns(g, desiredSpacer);
                    g.InvalidateMeasure();
                    g.InvalidateArrange();
                    UpdateVisualRootLayout(g);
                }
                // The guarded hooks skip their normal native-window follow-up.
                SyncNotifyWindow(trayChild);
            }
        }
        catch (...) {
            CancelGridSettlement(g);
            throw;
        }
    }

    VOID CALLBACK SettleTimerCallback(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
        HookScope scope;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            g_settleTimerDue = 0;
            bool active = ShouldPlaceOnLeft();
            uint64_t now = GetTickCount64();
            for (auto& state : g_states) {
                if (!active || g_unloading.load(std::memory_order_acquire)) {
                    state.settling.CancelPending();
                }
                else if (state.captured && state.settling.TryQueue(now)) {
                    if (!UiDispatch::Post(state.dispatcher,
                        static_cast<uintptr_t>(GridWork::Settle),
                        state.dispatchKey)) {
                        // A missing endpoint cannot service this request. Do not
                        // create a timer retry loop; a new observation may retry.
                        state.settling.CancelPending();
                    }
                }
            }
            RearmSettleTimerLocked();
        }
    }

    void NoteTrayWidth(FrameworkElement const& element,
        bool inLayoutPass = false) {
        if (!ClassHas(element, L"SystemTray.SystemTrayFrame") ||
            !ShouldPlaceOnLeft()) {
            return;
        }

        auto grid = FindHostGrid(element);
        if (!grid) {
            return;
        }
        if (inLayoutPass && grid.ColumnDefinitions().Size() < 3) {
            QueueAsyncGridApply(grid);
            return;
        }

        double width = element.ActualWidth();
        if (width < 1.0 || !std::isfinite(width)) {
            return;
        }

        double gridWidth = grid.ActualWidth();
        if (!std::isfinite(gridWidth)) {
            return;
        }
        double desiredSpacer =
            gridWidth >= 1.0 ? std::max(0.0, std::min(width, gridWidth - width))
            : width;

        bool update = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            GridState* state = FindStateLocked(winrt::get_abi(grid));
            if (!state || !state->captured) {
                return;
            }
            update = state->settling.Observe(desiredSpacer, GetTickCount64(),
                g_inSettling != 0);
            RearmSettleTimerLocked();
        }
        if (update) {
            EnsureColumns(grid, desiredSpacer);
            grid.InvalidateMeasure();
        }
    }
    // END TRAY SETTLING INTEGRATION

    // ---------------------------------------------------------------------------
    // TrayInFrame taskbar tree
    // ---------------------------------------------------------------------------
    // Newer Windows 11 builds host the tray as an item of the taskbar's own row
    // instead of beside TaskbarFrame in a host grid:
    //   Taskbar.TaskbarFrame > Grid#RootGrid
    //     > Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater
    //       > Taskbar.TaskbarExtensionElement > ContentPresenter
    //         > SystemTray.SystemTrayFrame
    // The row already centres the app buttons on its full width, so only the
    // tray's rendering moves: a TranslateTransform on SystemTrayFrame maps the
    // tray to the row's left edge. Layout is unchanged; XAML hit testing and
    // TransformToVisual follow the transform, so the native TrayNotifyWnd is
    // synchronized from the moved tray as it is for the host grid.
    //
    // The transform is recognized by an AutomationId tag, never by reference.
    // XAML may release the framework peer of a transform that only XAML still
    // holds, and a weak reference to that peer then stops resolving; that is how
    // 1.3.0 lost track of its offset. A tagged transform is this mod's by
    // definition, including one left by an earlier load.
    //
    // Positions come from layout offsets (ActualOffset), never from
    // TransformToVisual on the tray: that keeps reporting the previous transform
    // until XAML's next render walk, so reading it back right after a change made
    // 1.3.1's offset run away.

    constexpr wchar_t kTrayOffsetTag[] = L"Windhawk.taskbar-tray-side.TrayOffset";

    struct FrameTrayState {
        void* abiKey = nullptr;  // SystemTray.SystemTrayFrame
        winrt::weak_ref<FrameworkElement> tray;
        UiDispatch::Token dispatcher = 0;
        uintptr_t dispatchKey = 0;
        DWORD ownerThreadId = 0;
        // The tray's local RenderTransform was explicitly null, not unset, before
        // this mod's transform replaced it.
        bool restoreNullTransform = false;
        // Another component owns the tray's local RenderTransform.
        bool transformBlocked = false;
        std::vector<MirroredElementRecord> mirroredElements;
        bool leftEndOccupied = false;
        bool syncQueued = false;
        bool loggedPlacement = false;
        bool loggedBlocked = false;
        bool loggedSummary = false;
    };

    std::vector<FrameTrayState> g_frameTrays;  // Protected by g_stateLock.
    std::atomic<int> g_frameOffsetCorrections{ 0 };
    std::atomic<bool> g_rowLayoutHookSeen{ false };

    FrameTrayState* FindFrameTrayLocked(void* abiKey) {
        for (auto& state : g_frameTrays) {
            if (state.abiKey == abiKey && state.tray.get()) {
                return &state;
            }
        }
        return nullptr;
    }

    void PruneExpiredFrameTraysLocked() {
        g_frameTrays.erase(
            std::remove_if(g_frameTrays.begin(), g_frameTrays.end(),
                [](FrameTrayState const& s) { return !s.tray.get(); }),
            g_frameTrays.end());
    }

    // Finds the row item and row hosting a SystemTrayFrame in the TrayInFrame
    // tree. Returns false for the host-grid tree.
    bool FindTrayInFrameHost(FrameworkElement const& tray,
        FrameworkElement* outItem,
        FrameworkElement* outRepeater) {
        if (!tray) {
            return false;
        }
        DependencyObject current = tray;
        for (int depth = 0; depth < 3; ++depth) {
            auto parent = Media::VisualTreeHelper::GetParent(current);
            if (!parent) {
                return false;
            }
            if (ClassHas(parent, L"ItemsRepeater")) {
                auto item = current.try_as<FrameworkElement>();
                auto repeater = parent.try_as<FrameworkElement>();
                if (!item || !repeater ||
                    !ClassHas(item, L"Taskbar.TaskbarExtensionElement")) {
                    return false;
                }
                if (outItem) {
                    *outItem = item;
                }
                if (outRepeater) {
                    *outRepeater = repeater;
                }
                return true;
            }
            current = parent;
        }
        return false;
    }

    // Records a TrayInFrame tray on its owner thread. As for host grids, a tray
    // is never changed unless its owner thread can be reached to restore it when
    // the mod unloads.
    bool EnsureFrameTrayCaptured(FrameworkElement const& tray) {
        void* abiKey = winrt::get_abi(tray);
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FindFrameTrayLocked(abiKey)) {
                return true;
            }
        }

        auto dispatcher = g_unloading.load(std::memory_order_acquire)
            ? 0 : UiDispatch::EnsureForCurrentThread();
        if (!dispatcher) {
            int misses = ++g_dispatchMisses;
            if (!g_unloading.load(std::memory_order_acquire) &&
                (misses == 2 || misses == 50)) {
                Wh_Log(L"UI dispatch endpoint unavailable (miss %d, thread %u)",
                    misses, static_cast<unsigned>(GetCurrentThreadId()));
            }
            return false;
        }

        bool primary = IsPrimarySystemTrayFrame(tray);
        std::lock_guard<std::mutex> lock(g_stateLock);
        if (FindFrameTrayLocked(abiKey)) {
            return true;
        }
        PruneExpiredFrameTraysLocked();
        FrameTrayState created;
        created.abiKey = abiKey;
        created.tray = winrt::make_weak(tray);
        created.dispatcher = dispatcher;
        created.dispatchKey = g_nextGridDispatchKey++;
        created.ownerThreadId = GetCurrentThreadId();
        g_frameTrays.push_back(std::move(created));
        Wh_Log(L"Captured TrayInFrame tray: primary=%d thread=%u", primary ? 1 : 0,
            static_cast<unsigned>(GetCurrentThreadId()));
        return true;
    }

    bool IsFrameTrayLeftEndOccupied(FrameworkElement const& tray) {
        std::lock_guard<std::mutex> lock(g_stateLock);
        FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray));
        return state && state->leftEndOccupied;
    }

    // Left side requested, the left end is free, and no other component owns the
    // tray's RenderTransform. Mirroring is applied only to a tray that moves.
    bool IsFrameTrayPlaceable(FrameworkElement const& tray) {
        if (!ShouldPlaceOnLeft()) {
            return false;
        }
        std::lock_guard<std::mutex> lock(g_stateLock);
        FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray));
        return state && !state->leftEndOccupied && !state->transformBlocked;
    }

    winrt::Windows::Foundation::IInspectable LocalRenderTransform(
        FrameworkElement const& tray) {
        return tray.ReadLocalValue(UIElement::RenderTransformProperty());
    }

    bool IsUnset(winrt::Windows::Foundation::IInspectable const& value) {
        return value == DependencyProperty::UnsetValue();
    }

    Media::TranslateTransform AsOwnTrayOffset(
        winrt::Windows::Foundation::IInspectable const& value) {
        if (!value || IsUnset(value)) {
            return nullptr;
        }
        auto transform = value.try_as<Media::TranslateTransform>();
        if (!transform || Automation::AutomationProperties::GetAutomationId(
            transform) != kTrayOffsetTag) {
            return nullptr;
        }
        return transform;
    }

    double CurrentFrameTrayOffset(FrameworkElement const& tray) {
        auto own = AsOwnTrayOffset(LocalRenderTransform(tray));
        return own ? own.X() : 0.0;
    }

    void MarkFrameTrayBlocked(FrameworkElement const& tray,
        winrt::Windows::Foundation::IInspectable const& local) {
        bool log = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray))) {
                state->transformBlocked = true;
                log = !state->loggedBlocked;
                state->loggedBlocked = true;
            }
        }
        if (log) {
            Wh_Log(L"The tray already has a local RenderTransform (%s); leaving "
                L"the tray in place",
                winrt::get_class_name(local).c_str());
        }
    }

    // Installs or updates this mod's tagged transform. Returns false, leaving the
    // tray alone, when another component owns its local RenderTransform.
    bool SetFrameTrayOffset(FrameworkElement const& tray,
        winrt::Windows::Foundation::IInspectable const& local,
        double offsetX) {
        void* abiKey = winrt::get_abi(tray);
        if (auto own = AsOwnTrayOffset(local)) {
            if (std::fabs(own.X() - offsetX) > 0.01) {
                own.X(offsetX);
            }
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(abiKey)) {
                state->transformBlocked = false;
            }
            return true;
        }
        bool unset = IsUnset(local);
        if (!unset && local) {
            MarkFrameTrayBlocked(tray, local);
            return false;
        }

        Media::TranslateTransform created;
        created.X(offsetX);
        Automation::AutomationProperties::SetAutomationId(created, kTrayOffsetTag);
        tray.RenderTransform(created);
        std::lock_guard<std::mutex> lock(g_stateLock);
        if (FrameTrayState* state = FindFrameTrayLocked(abiKey)) {
            state->restoreNullTransform = !unset && !local;
            state->transformBlocked = false;
        }
        return true;
    }

    // Removes this mod's tagged transform, including one left by an earlier load.
    // A transform without the tag is never touched here.
    void ClearFrameTrayOffset(FrameworkElement const& tray) {
        if (!AsOwnTrayOffset(LocalRenderTransform(tray))) {
            return;
        }
        bool restoreNull = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray))) {
                restoreNull = state->restoreNullTransform;
            }
        }
        if (restoreNull) {
            tray.RenderTransform(nullptr);
        }
        else {
            tray.ClearValue(UIElement::RenderTransformProperty());
        }
    }

    // Applies or restores internal mirroring. Records are put back even if a XAML
    // call throws part way, so every changed property can still be restored.
    void SyncFrameTrayMirror(FrameworkElement const& tray, bool mirror) {
        void* abiKey = winrt::get_abi(tray);
        std::vector<MirroredElementRecord> records;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            FrameTrayState* state = FindFrameTrayLocked(abiKey);
            if (!state || !state->dispatcher) {
                return;
            }
            records = std::move(state->mirroredElements);
            state->mirroredElements.clear();
        }
        auto putBack = [&] {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(abiKey)) {
                for (auto& record : records) {
                    state->mirroredElements.push_back(std::move(record));
                }
            }
            };
        try {
            if (mirror) {
                ApplyMirroredTrayElements(records, tray);
            }
            else if (!records.empty()) {
                RestoreMirroredElementRecords(records, tray);
                records.clear();
            }
        }
        catch (...) {
            putBack();
            throw;
        }
        putBack();
    }

    // Before the tray's own measure or arrange: mirroring changes the tray's
    // internal layout, so it is applied before the original override runs.
    void PrepareFrameTray(FrameworkElement const& tray) {
        if (!ShouldPlaceOnLeft()) {
            SyncFrameTrayMirror(tray, false);
            return;
        }
        if (!EnsureFrameTrayCaptured(tray)) {
            return;
        }
        SyncFrameTrayMirror(tray, g_mirror.load(std::memory_order_relaxed) &&
            IsFrameTrayPlaceable(tray));
    }

    // Where the row laid the tray out: the sum of layout offsets from the tray up
    // to the row. RenderTransforms never contribute, so the result is exact even
    // right after this mod changes its own transform.
    bool FrameTrayLayoutOrigin(FrameworkElement const& tray,
        FrameworkElement const& repeater,
        winrt::Windows::Foundation::Point* origin) {
        float x = 0.0f;
        float y = 0.0f;
        DependencyObject current = tray;
        for (int depth = 0; depth < 4; ++depth) {
            auto element = current.try_as<UIElement>();
            if (!element) {
                return false;
            }
            auto offset = element.ActualOffset();
            x += offset.x;
            y += offset.y;
            auto parent = Media::VisualTreeHelper::GetParent(current);
            if (!parent) {
                return false;
            }
            if (parent == repeater) {
                *origin = { x, y };
                return true;
            }
            current = parent;
        }
        return false;
    }

    // The moved tray's screen rectangle, from its layout origin plus this mod's
    // offset, projected through the row (whose transform this mod never changes).
    bool TryGetFrameTrayScreenRect(FrameworkElement const& tray,
        FrameworkElement const& repeater,
        RECT* screenRect) {
        winrt::Windows::Foundation::Point origin{};
        double width = tray.ActualWidth();
        double height = tray.ActualHeight();
        if (width < 1.0 || height < 1.0 ||
            !FrameTrayLayoutOrigin(tray, repeater, &origin)) {
            return false;
        }
        float left = origin.X + static_cast<float>(CurrentFrameTrayOffset(tray));
        auto bounds = repeater.TransformToVisual(nullptr).TransformBounds(
            winrt::Windows::Foundation::Rect{ left, origin.Y,
                                             static_cast<float>(width),
                                             static_cast<float>(height) });
        return TryRootBoundsToScreenRect(bounds, screenRect);
    }

    // Moves the tray's rendering to the row's left edge, or back. In the row
    // layout hook every offset is final for the pass, so nothing renders at the
    // old place; elsewhere the post-layout sync corrects any stale offset.
    void ApplyFrameTrayPosition(FrameworkElement const& tray, double layoutLeft) {
        if (!ShouldPlaceOnLeft() || IsFrameTrayLeftEndOccupied(tray)) {
            ClearFrameTrayOffset(tray);
            return;
        }
        if (!EnsureFrameTrayCaptured(tray)) {
            return;
        }
        double offset = TrayInFrameOffsetX(layoutLeft);
        if (!SetFrameTrayOffset(tray, LocalRenderTransform(tray), offset)) {
            return;
        }
        bool log = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray))) {
                log = !state->loggedPlacement;
                state->loggedPlacement = true;
            }
        }
        if (log) {
            Wh_Log(L"TrayInFrame: tray laid out at %.1f+%.1f in the row; render "
                L"offset %.1f",
                layoutLeft, tray.ActualWidth(), offset);
        }
    }

    void PositionFrameTray(FrameworkElement const& tray,
        FrameworkElement const& repeater) {
        winrt::Windows::Foundation::Point origin{};
        if (FrameTrayLayoutOrigin(tray, repeater, &origin)) {
            ApplyFrameTrayPosition(tray, origin.X);
        }
    }

    // Post-layout follow-up, coalesced per tray: occupancy, offset check,
    // mirroring, and the native TrayNotifyWnd.
    void QueueFrameTraySync(FrameworkElement const& tray) {
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_stateLock);
        FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray));
        if (!state || state->syncQueued) {
            return;
        }
        state->syncQueued =
            UiDispatch::Post(state->dispatcher,
                static_cast<uintptr_t>(GridWork::FrameSync),
                state->dispatchKey);
    }

    bool QueueFrameTraySyncsForCurrentThread() {
        if (g_unloading.load(std::memory_order_acquire)) {
            return false;
        }
        bool any = false;
        std::lock_guard<std::mutex> lock(g_stateLock);
        for (auto& state : g_frameTrays) {
            if (state.ownerThreadId != GetCurrentThreadId()) {
                continue;
            }
            any = true;
            if (!state.syncQueued) {
                state.syncQueued =
                    UiDispatch::Post(state.dispatcher,
                        static_cast<uintptr_t>(GridWork::FrameSync),
                        state.dispatchKey);
            }
        }
        return any;
    }

    // Returns true when the left-end decision changed.
    bool UpdateLeftEndOccupancy(FrameworkElement const& tray,
        FrameworkElement const& item,
        FrameworkElement const& repeater) {
        if (!ShouldPlaceOnLeft()) {
            return false;
        }
        std::vector<FrameItemSpan> spans;
        void* itemAbi = winrt::get_abi(item);
        int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(repeater, i)
                .try_as<FrameworkElement>();
            if (!child || winrt::get_abi(child) == itemAbi ||
                child.Visibility() != Visibility::Visible) {
                continue;
            }
            auto slot =
                Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
            spans.push_back({ slot.X, slot.Width });
        }
        bool occupied = IsLeftEndOccupied(spans, tray.ActualWidth());

        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray));
            if (!state || state->leftEndOccupied == occupied) {
                return false;
            }
            state->leftEndOccupied = occupied;
        }
        if (occupied) {
            Wh_Log(L"TrayInFrame: app buttons occupy the left end; the tray "
                L"stays on the right");
        }
        else {
            Wh_Log(L"TrayInFrame: the left end is free again");
        }
        return true;
    }

    // The primary tray's native TrayNotifyWnd follows the tray's rendered
    // rectangle, and Explorer's own later moves of it are redirected there while
    // the tray is moved.
    void SyncFrameTrayNotifyWindow(FrameworkElement const& tray,
        FrameworkElement const& repeater) {
        if (g_inSync > 0 || !IsPrimarySystemTrayFrame(tray)) {
            return;
        }
        if (!ShouldPlaceOnLeft()) {
            ClearNotifyRedirect();
            RestoreNotifyWindow(tray);
            return;
        }
        HWND taskbar = FindCurrentProcessTaskbarWnd();
        HWND notify = taskbar ? FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd",
            nullptr)
            : nullptr;
        RECT target{};
        if (!notify || !TryGetFrameTrayScreenRect(tray, repeater, &target)) {
            ClearNotifyRedirect();
            return;
        }
        {
            ReentrancyGuard syncGuard(g_inSync);
            PositionNotifyWindow(notify, target);
        }
        if (CurrentFrameTrayOffset(tray) != 0.0) {
            SetNotifyRedirect(notify, target);
        }
        else {
            ClearNotifyRedirect();
        }
    }

    void LogFrameTraySummary(FrameworkElement const& tray,
        FrameworkElement const& repeater) {
        winrt::Windows::Foundation::Point origin{};
        FrameTrayLayoutOrigin(tray, repeater, &origin);
        RECT notify{};
        if (HWND taskbar = FindCurrentProcessTaskbarWnd()) {
            if (HWND window =
                FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr)) {
                GetWindowRect(window, &notify);
            }
        }
        int records = 0;
        bool blocked = false;
        bool occupied = false;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray))) {
                records = static_cast<int>(state->mirroredElements.size());
                blocked = state->transformBlocked;
                occupied = state->leftEndOccupied;
            }
        }
        Wh_Log(L"TrayInFrame layout: tray laid out at %.1f+%.1f in the row, "
            L"offset %.1f, occupied=%d blocked=%d mirror records=%d primary=%d "
            L"notify=(%ld..%ld) redirect=%d",
            origin.X, tray.ActualWidth(), CurrentFrameTrayOffset(tray),
            occupied ? 1 : 0, blocked ? 1 : 0, records,
            IsPrimarySystemTrayFrame(tray) ? 1 : 0, notify.left, notify.right,
            g_redirectNotifyWindow.load(std::memory_order_relaxed) ? 1 : 0);
    }

    // Runs from the tray's dispatch endpoint after a layout pass, when every
    // position is final.
    void SyncFrameTrayAfterLayout(FrameworkElement const& tray, bool logSummary) {
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (FrameTrayState* state = FindFrameTrayLocked(winrt::get_abi(tray))) {
                state->syncQueued = false;
                logSummary = logSummary || !state->loggedSummary;
                state->loggedSummary = true;
            }
        }
        FrameworkElement item = nullptr;
        FrameworkElement repeater = nullptr;
        if (!FindTrayInFrameHost(tray, &item, &repeater)) {
            return;
        }
        {
            ReentrancyGuard guard(g_inApply);
            UpdateLeftEndOccupancy(tray, item, repeater);
            double before = CurrentFrameTrayOffset(tray);
            PositionFrameTray(tray, repeater);
            double after = CurrentFrameTrayOffset(tray);
            if (before != 0.0 && after != 0.0 && std::fabs(after - before) > 0.5 &&
                ++g_frameOffsetCorrections <= 5) {
                Wh_Log(L"TrayInFrame offset corrected after layout: %.1f -> %.1f",
                    before, after);
            }
            // Mirroring follows the placement decision, which may just have
            // changed. Unchanged mirroring makes no property writes.
            PrepareFrameTray(tray);
        }
        SyncFrameTrayNotifyWindow(tray, repeater);
        if (logSummary) {
            LogFrameTraySummary(tray, repeater);
        }
    }

    void RefreshFrameTrayOnUiThread(FrameworkElement const& tray,
        bool logSummary) {
        FrameworkElement repeater = nullptr;
        if (!FindTrayInFrameHost(tray, nullptr, &repeater)) {
            return;
        }
        {
            ReentrancyGuard guard(g_inApply);
            PrepareFrameTray(tray);
            PositionFrameTray(tray, repeater);
        }
        tray.InvalidateMeasure();
        tray.InvalidateArrange();
        UpdateVisualRootLayout(tray);
        SyncFrameTrayAfterLayout(tray, logSummary);
    }

    // After the taskbar row's layout has arranged every item. Returns true when
    // at least one tray was positioned.
    bool PositionFrameTraysForCurrentThread() {
        std::vector<winrt::weak_ref<FrameworkElement>> trays;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto const& state : g_frameTrays) {
                if (state.ownerThreadId == GetCurrentThreadId()) {
                    trays.push_back(state.tray);
                }
            }
        }
        bool any = false;
        for (auto const& weakTray : trays) {
            auto tray = weakTray.get();
            FrameworkElement repeater = nullptr;
            if (!tray || !FindTrayInFrameHost(tray, nullptr, &repeater)) {
                continue;
            }
            PositionFrameTray(tray, repeater);
            QueueFrameTraySync(tray);
            any = true;
        }
        return any;
    }

    void RestoreFrameTraysForCurrentThread() {
        std::vector<winrt::weak_ref<FrameworkElement>> trays;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto const& state : g_frameTrays) {
                if (state.ownerThreadId == GetCurrentThreadId()) {
                    trays.push_back(state.tray);
                }
            }
        }
        if (trays.empty()) {
            return;
        }
        ClearNotifyRedirect();
        for (auto const& weakTray : trays) {
            try {
                if (auto tray = weakTray.get()) {
                    ReentrancyGuard guard(g_inApply);
                    ClearFrameTrayOffset(tray);
                    SyncFrameTrayMirror(tray, false);
                    tray.InvalidateMeasure();
                    tray.InvalidateArrange();
                    UpdateVisualRootLayout(tray);
                }
            }
            catch (...) {
                Wh_Log(L"Restoring a tray during dispatch shutdown failed");
            }
        }
    }

    // A TaskbarFrame whose row hosts the tray. Its measure needs no placement; a
    // post-layout check of its trays covers taskbar resizes that move the tray's
    // slot without arranging the tray itself.
    bool HandleTrayInFrameTaskbar(FrameworkElement const& frame) {
        if (!ClassHas(frame, L"Taskbar.TaskbarFrame")) {
            return false;
        }
        if (QueueFrameTraySyncsForCurrentThread()) {
            return true;
        }
        auto repeater = FindDescendantByName(frame, L"TaskbarFrameRepeater", 2);
        if (!repeater) {
            return false;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < count && i < 64; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(repeater, i);
            if (child && ClassHas(child, L"Taskbar.TaskbarExtensionElement")) {
                return true;
            }
        }
        return false;
    }

    bool ApplyTrayInFrameBeforeLayout(FrameworkElement const& element,
        bool syncMirror) {
        if (!ClassHas(element, L"SystemTray.SystemTrayFrame")) {
            return HandleTrayInFrameTaskbar(element);
        }
        if (!FindTrayInFrameHost(element, nullptr, nullptr)) {
            return false;
        }
        if (syncMirror) {
            PrepareFrameTray(element);
        }
        return true;
    }

    // ---------------------------------------------------------------------------
    // XAML layout hooks & module loading
    // ---------------------------------------------------------------------------

    // Identical COMDAT folding shares the hooked SystemTrayFrame and TaskbarFrame
    // thunks with other classes in the same DLL (StackListView, for example), so
    // the hooks act only for the class they are named after.
    FrameworkElement AsElementOfClass(void* instance, std::wstring_view className) {
        auto element = AsFrameworkElement(instance);
        return element && ClassHas(element, className) ? element : nullptr;
    }

    int WINAPI SystemTrayFrame_MeasureOverride_Hook(
        void* pThis,
        winrt::Windows::Foundation::Size size,
        winrt::Windows::Foundation::Size* result) {
        HookScope scope;
        FrameworkElement element = nullptr;
        if (pThis && g_inApply == 0) {
            ReentrancyGuard guard(g_inApply);
            try {
                element = AsElementOfClass(pThis, L"SystemTray.SystemTrayFrame");
                if (element) {
                    ApplyFromElement(element,
                        !SystemTrayFrame_ArrangeOverride_Original);
                }
            }
            catch (winrt::hresult_error const& ex) {
                Wh_Log(L"SystemTrayFrame measure placement failed: 0x%08X %s",
                    static_cast<unsigned>(ex.code()), ex.message().c_str());
            }
            catch (...) {
                Wh_Log(L"SystemTrayFrame measure placement failed");
            }
        }

        int ret = SystemTrayFrame_MeasureOverride_Original(pThis, size, result);

        if (element && g_inApply == 0 && !SystemTrayFrame_ArrangeOverride_Original) {
            ReentrancyGuard guard(g_inApply);
            try {
                if (FindTrayInFrameHost(element, nullptr, nullptr)) {
                    // Without the arrange hook, place after the layout pass.
                    QueueFrameTraySync(element);
                }
                else {
                    if (ShouldMirrorTray()) {
                        if (auto grid = FindHostGrid(element)) {
                            SyncGridMirrorState(grid, element);
                        }
                    }
                    NoteTrayWidth(element, /*inLayoutPass=*/true);
                    SyncNotifyWindow(element);
                }
            }
            catch (...) {
                Wh_Log(L"SystemTrayFrame measure follow-up failed");
            }
        }
        return ret;
    }

    int WINAPI SystemTrayFrame_ArrangeOverride_Hook(
        void* pThis,
        winrt::Windows::Foundation::Size size,
        winrt::Windows::Foundation::Size* result) {
        HookScope scope;
        FrameworkElement element = nullptr;
        if (pThis && g_inApply == 0) {
            ReentrancyGuard guard(g_inApply);
            try {
                element = AsElementOfClass(pThis, L"SystemTray.SystemTrayFrame");
                if (element) {
                    // Also runs after MeasureOverride has materialized any newly
                    // generated item containers inside ItemsPresenter panels.
                    ApplyFromElement(element);
                }
            }
            catch (winrt::hresult_error const& ex) {
                Wh_Log(L"SystemTrayFrame arrange placement failed: 0x%08X %s",
                    static_cast<unsigned>(ex.code()), ex.message().c_str());
            }
            catch (...) {
                Wh_Log(L"SystemTrayFrame arrange placement failed");
            }
        }

        int ret = SystemTrayFrame_ArrangeOverride_Original
            ? SystemTrayFrame_ArrangeOverride_Original(pThis, size, result)
            : 0;

        if (element && g_inApply == 0) {
            ReentrancyGuard guard(g_inApply);
            try {
                FrameworkElement repeater = nullptr;
                if (FindTrayInFrameHost(element, nullptr, &repeater)) {
                    // Offsets above the tray are not final until the row's layout
                    // returns; its hook positions the tray once it has been seen.
                    if (!g_rowLayoutHookSeen.load(std::memory_order_relaxed)) {
                        PositionFrameTray(element, repeater);
                    }
                    QueueFrameTraySync(element);
                }
                else {
                    NoteTrayWidth(element, /*inLayoutPass=*/true);
                    SyncNotifyWindow(element);
                }
            }
            catch (...) {
                Wh_Log(L"SystemTrayFrame arrange follow-up failed");
            }
        }
        return ret;
    }

    // The taskbar row's layout (TrayInFrame tree). When the original arrange
    // returns, every item, the tray's extension element included, is arranged
    // with final offsets for this pass, so the tray's offset is exact before
    // anything renders.
    int WINAPI TaskbarCollapsibleLayout_ArrangeOverride_Hook(
        void* pThis,
        void* context,
        winrt::Windows::Foundation::Size size,
        winrt::Windows::Foundation::Size* result) {
        HookScope scope;
        int ret = TaskbarCollapsibleLayout_ArrangeOverride_Original(pThis, context,
            size, result);
        if (g_inApply == 0) {
            ReentrancyGuard guard(g_inApply);
            try {
                if (PositionFrameTraysForCurrentThread() &&
                    !g_rowLayoutHookSeen.exchange(true)) {
                    Wh_Log(L"TrayInFrame: the row layout hook positions the tray");
                }
            }
            catch (...) {
                Wh_Log(L"Taskbar row arrange follow-up failed");
            }
        }
        return ret;
    }

    int WINAPI TaskbarFrame_MeasureOverride_Hook(
        void* pThis,
        winrt::Windows::Foundation::Size size,
        winrt::Windows::Foundation::Size* result) {
        HookScope scope;
        if (pThis && g_inApply == 0) {
            ReentrancyGuard guard(g_inApply);
            try {
                if (auto element =
                    AsElementOfClass(pThis, L"Taskbar.TaskbarFrame")) {
                    ApplyFromElement(element, /*syncMirror=*/false);
                }
            }
            catch (winrt::hresult_error const& ex) {
                Wh_Log(L"TaskbarFrame measure placement failed: 0x%08X %s",
                    static_cast<unsigned>(ex.code()), ex.message().c_str());
            }
            catch (...) {
                Wh_Log(L"TaskbarFrame measure placement failed");
            }
        }
        return TaskbarFrame_MeasureOverride_Original(pThis, size, result);
    }

    bool HookLayoutSymbols(HMODULE module, bool tray, bool taskbar) {
        // The catalog symbol extractor recognizes COMBINED_SH as a collection
        // assembled from the module-specific declarations below.
        using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
        std::vector<COMBINED_SH> hooks;
        if (tray) {
            // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
            WindhawkUtils::SYMBOL_HOOK trayHooks[] = {
                {
                    { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))" },
                    &SystemTrayFrame_MeasureOverride_Original,
                    SystemTrayFrame_MeasureOverride_Hook,
                },
                {
                    { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))" },
                    &SystemTrayFrame_ArrangeOverride_Original,
                    SystemTrayFrame_ArrangeOverride_Hook,
                    true,
                },
            };
            for (auto& hook : trayHooks) hooks.push_back(std::move(hook));
        }
        if (taskbar) {
            // Taskbar.View.dll, ExplorerExtensions.dll
            WindhawkUtils::SYMBOL_HOOK taskbarHooks[] = {
                {
                    { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))" },
                    &TaskbarFrame_MeasureOverride_Original,
                    TaskbarFrame_MeasureOverride_Hook,
                },
                {
                    // Optional: the row layout of the TrayInFrame tree. Without it the
                    // tray hooks still place the tray, and a post-layout check
                    // corrects any slot that moved without arranging the tray.
                    { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))" },
                    &TaskbarCollapsibleLayout_ArrangeOverride_Original,
                    TaskbarCollapsibleLayout_ArrangeOverride_Hook,
                    true,
                },
            };
            for (auto& hook : taskbarHooks) hooks.push_back(std::move(hook));
        }
        // Windhawk caches symbols per module. Resolve both groups together
        // when the installed layout places them in the same DLL.
        return WindhawkUtils::HookSymbols(module, hooks.data(), hooks.size());
    }

    struct LayoutModules {
        HMODULE tray;
        HMODULE taskbar;
    };

    LayoutModules SelectLayoutModules(HMODULE tray, HMODULE view, HMODULE extensions,
        WORD viewMajor) {
        // Taskbar.View.dll 2604 moved the SystemTray types into their own DLL.
        // An unknown version must not claim tray symbols in Taskbar.View.dll.
        // ExplorerExtensions.dll holds them only when Taskbar.View.dll is
        // absent. With a newer view loaded, wait for SystemTray.dll.
        if (!tray) {
            tray = view ? (viewMajor && viewMajor < 2604 ? view : nullptr) : extensions;
        }
        return { tray, view ? view : extensions };
    }

    WORD ReadModuleMajorVersion(HMODULE module) {
        HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
        HGLOBAL loaded = resource ? LoadResource(module, resource) : nullptr;
        void* data = loaded ? LockResource(loaded) : nullptr;
        void* value = nullptr;
        UINT size = 0;
        if (!data || !VerQueryValueW(data, L"\\", &value, &size) ||
            size < sizeof(VS_FIXEDFILEINFO)) return 0;
        auto* info = static_cast<const VS_FIXEDFILEINFO*>(value);
        return info->dwSignature == VS_FFI_SIGNATURE ? HIWORD(info->dwFileVersionMS) : 0;
    }

    LayoutModules GetLayoutModules() {
        HMODULE tray = GetModuleHandleW(L"SystemTray.dll");
        HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
        HMODULE extensions = GetModuleHandleW(L"ExplorerExtensions.dll");
        // Startup and subsequent scans are serialized. Read the version once
        // while a newer view is waiting for SystemTray.dll to load.
        static HMODULE versionedView = nullptr;
        static WORD viewMajor = 0;
        if (!tray && view && view != versionedView) {
            viewMajor = ReadModuleMajorVersion(view);
            versionedView = view;
        }
        return SelectLayoutModules(tray, view, extensions, viewMajor);
    }

    // BEGIN DELAYED MODULE HOOKS
    // SystemTray.dll and Taskbar.View.dll usually load after Wh_ModInit. After a
    // Windows update their symbols are uncached: Windhawk downloads PDBs and loads
    // msdia and symsrv while resolving them, on the resolving thread (reentering
    // LoadLibraryExW_Hook) and on helper threads. A loader call therefore never
    // waits for another thread's resolution. One caller owns the scan; every other
    // caller records a request and returns at once, and the owner rescans before
    // it releases ownership, so a module that appears mid-scan is still hooked.
    // Both scan flags use sequentially consistent operations: a request stored
    // just before a failed claim must be seen by the owner after its release.
    std::atomic<bool> g_systemTrayHooked{ false };
    std::atomic<bool> g_taskbarViewHooked{ false };
    std::atomic<bool> g_moduleScanOwned{ false };
    std::atomic<bool> g_moduleScanRequested{ false };
    // GetTickCount64() values before which a failed lookup is not retried.
    // Windhawk throttles a failed lookup itself, except while mod logging is
    // enabled; the delay also keeps a failing lookup's own nested loads from
    // re-triggering it within one scan.
    std::atomic<uint64_t> g_systemTrayRetryAt{ 0 };
    std::atomic<uint64_t> g_taskbarViewRetryAt{ 0 };
    constexpr uint64_t kModuleHookRetryDelayMs = 30000;

    struct ModuleScanOwnership {
        ModuleScanOwnership() noexcept = default;
        ~ModuleScanOwnership() noexcept { g_moduleScanOwned.store(false); }
        ModuleScanOwnership(ModuleScanOwnership const&) = delete;
        ModuleScanOwnership& operator=(ModuleScanOwnership const&) = delete;
    };

    // Called at startup and by the delayed scan owner. Only a successful batch
    // completes its groups. A failure defers the whole batch for retry.
    template<typename Install>
    bool StageLayoutHooks(LayoutModules modules, Install install) {
        HMODULE tray = g_systemTrayHooked.load() ? nullptr : modules.tray;
        HMODULE taskbar = g_taskbarViewHooked.load() ? nullptr : modules.taskbar;
        auto stage = [&](HMODULE module, bool hasTray, bool hasTaskbar) {
            uint64_t now = GetTickCount64();
            if ((hasTray && now < g_systemTrayRetryAt.load()) ||
                (hasTaskbar && now < g_taskbarViewRetryAt.load())) return false;
            bool installed = false;
            try {
                installed = install(module, hasTray, hasTaskbar);
            } catch (...) {
                // Symbol resolution must not throw out of the loader callback.
            }
            if (installed) {
                if (hasTray) g_systemTrayHooked.store(true);
                if (hasTaskbar) g_taskbarViewHooked.store(true);
            } else {
                uint64_t retryAt = GetTickCount64() + kModuleHookRetryDelayMs;
                if (hasTray) g_systemTrayRetryAt.store(retryAt);
                if (hasTaskbar) g_taskbarViewRetryAt.store(retryAt);
                Wh_Log(L"Layout symbol lookup failed for module %p; retry in %u s",
                    module, static_cast<unsigned>(kModuleHookRetryDelayMs / 1000));
            }
            return installed;
        };
        if (tray && tray == taskbar) return stage(tray, true, true);
        bool staged = tray && stage(tray, true, false);
        if (taskbar) staged = stage(taskbar, false, true) || staged;
        return staged;
    }

    bool ScanDelayedModules() {
        return StageLayoutHooks(GetLayoutModules(), HookLayoutSymbols);
    }

    void TryHookLoadedModules() {
        if (g_targetProcess != TargetProcess::Explorer ||
            g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        if (g_systemTrayHooked.load(std::memory_order_acquire) &&
            g_taskbarViewHooked.load(std::memory_order_acquire)) {
            return;
        }

        // Recorded first, so the scan owner (possibly this thread, further up the
        // stack in its own symbol resolution) rescans before it releases.
        g_moduleScanRequested.store(true);
        static thread_local int inModuleScan = 0;
        if (inModuleScan != 0) {
            return;
        }
        ReentrancyGuard guard(inModuleScan);

        while (g_moduleScanRequested.load()) {
            bool expected = false;
            if (!g_moduleScanOwned.compare_exchange_strong(expected, true)) {
                return;  // The owner observes this request before it releases.
            }
            ModuleScanOwnership ownership;
            bool staged = false;
            while (g_moduleScanRequested.exchange(false)) {
                staged = ScanDelayedModules() || staged;
            }
            // Windhawk also refuses hook operations once uninitialization begins.
            if (staged && !g_unloading.load(std::memory_order_acquire)) {
                Wh_ApplyHookOperations();
            }
        }
    }

    HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
        HANDLE file,
        DWORD flags) {
        HookScope scope;
        HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
        if (module && (!g_systemTrayHooked.load(std::memory_order_acquire) ||
            !g_taskbarViewHooked.load(std::memory_order_acquire))) {
            // Symbol resolution must not change the caller's last-error value.
            DWORD lastError = GetLastError();
            TryHookLoadedModules();
            SetLastError(lastError);
        }
        return module;
    }
    // END DELAYED MODULE HOOKS

    bool HookWindowPositionApis() {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (!user32) {
            user32 = LoadLibraryExW(L"user32.dll", nullptr,
                LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
        if (!user32) {
            return false;
        }
        auto* setWindowPos = reinterpret_cast<SetWindowPos_t>(
            GetProcAddress(user32, "SetWindowPos"));
        if (!setWindowPos ||
            !WindhawkUtils::SetFunctionHook(setWindowPos, SetWindowPos_Hook,
                &SetWindowPos_Original)) {
            Wh_Log(L"SetWindowPos hook failed");
            return false;
        }
        if (auto* moveWindow = reinterpret_cast<MoveWindow_t>(
            GetProcAddress(user32, "MoveWindow"))) {
            WindhawkUtils::SetFunctionHook(moveWindow, MoveWindow_Hook,
                &MoveWindow_Original);
        }
        if (auto* showWindow = reinterpret_cast<ShowWindow_t>(
            GetProcAddress(user32, "ShowWindow"))) {
            WindhawkUtils::SetFunctionHook(showWindow, ShowWindow_Hook,
                &ShowWindow_Original);
        }
        // Explorer may position its legacy child windows in one deferred batch.
        if (g_targetProcess == TargetProcess::Explorer) {
            if (auto* deferWindowPos = reinterpret_cast<DeferWindowPos_t>(
                GetProcAddress(user32, "DeferWindowPos"))) {
                WindhawkUtils::SetFunctionHook(deferWindowPos, DeferWindowPos_Hook,
                    &DeferWindowPos_Original);
            }
        }
        return true;
    }

    void LoadSettings() {
        WindhawkUtils::StringSetting side(Wh_GetStringSetting(L"side"));
        TraySide parsedSide =
            (side && _wcsicmp(side, L"right") == 0) ? TraySide::Right
            : TraySide::Left;

        bool parsedMirror = Wh_GetIntSetting(L"mirror") != 0;

        g_side.store(parsedSide, std::memory_order_relaxed);
        g_mirror.store(parsedMirror, std::memory_order_relaxed);
        g_moveShellFlyouts.store(Wh_GetIntSetting(L"moveShellFlyouts") != 0,
            std::memory_order_relaxed);
        Wh_Log(L"Settings: side=%s, mirror=%d",
            parsedSide == TraySide::Left ? L"left" : L"right",
            parsedMirror ? 1 : 0);
    }

    void LogTrayLayoutSummary(Controls::Grid const& grid,
        FrameworkElement const& trayChild) {
        if (!trayChild) {
            return;
        }
        auto trayGrid = FindDescendantByName(trayChild, L"SystemTrayFrameGrid", 5);
        if (!trayGrid) {
            return;
        }

        RECT nRc{};
        if (HWND tb = FindCurrentProcessTaskbarWnd()) {
            if (HWND notify = FindWindowExW(tb, nullptr, L"TrayNotifyWnd", nullptr)) {
                GetWindowRect(notify, &nRc);
            }
        }

        auto trayGridClass = winrt::get_class_name(trayGrid);
        Wh_Log(L"Tray layout: gridW=%.1f trayW=%.1f trayCol=%d trayGrid=%s flow=%d "
            L"notify=(%ld,%ld..%ld,%ld)",
            grid.ActualWidth(), trayChild.ActualWidth(),
            Controls::Grid::GetColumn(trayChild), trayGridClass.c_str(),
            static_cast<int>(trayGrid.FlowDirection()), nRc.left, nRc.top,
            nRc.right, nRc.bottom);
    }

    void UpdateVisualRootLayout(UIElement const& start) {
        if (!start) {
            return;
        }
        UIElement top = start;
        DependencyObject cur = start;
        for (int depth = 0; depth < 24 && cur; ++depth) {
            if (auto ui = cur.try_as<UIElement>()) {
                top = ui;
            }
            cur = Media::VisualTreeHelper::GetParent(cur);
        }
        top.UpdateLayout();
    }

    void RefreshGridOnUiThread(Controls::Grid const& g, bool logSummary = false) {
        if (!g) {
            return;
        }
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* state = FindStateLocked(winrt::get_abi(g))) {
                state->columnSyncQueued = false;
            }
        }

        auto trayChild = FindTrayChildOfGrid(g);
        {
            ReentrancyGuard guard(g_inApply);
            if (ShouldPlaceOnLeft()) {
                PlaceTray(g, /*inLayoutPass=*/false, /*syncMirror=*/true);
            }
            else {
                RestoreGrid(g, /*inLayoutPass=*/false);
            }
        }
        if (trayChild) {
            trayChild.InvalidateMeasure();
            trayChild.InvalidateArrange();
        }
        g.InvalidateMeasure();
        g.InvalidateArrange();
        UpdateVisualRootLayout(g);
        if (ShouldPlaceOnLeft()) {
            if (trayChild) {
                NoteTrayWidth(trayChild);
                SyncNotifyWindow(trayChild);
            }
        }
        else {
            RestoreNotifyWindow(trayChild);
        }
        if (logSummary && !g_unloading.load(std::memory_order_acquire)) {
            std::lock_guard<std::mutex> lock(g_stateLock);
            if (GridState* state = FindStateLocked(winrt::get_abi(g))) {
                UiDispatch::Post(state->dispatcher,
                    static_cast<uintptr_t>(GridWork::Log),
                    state->dispatchKey);
            }
        }
    }

    void DispatchFrameTrayWork(GridWork work, uintptr_t key) {
        FrameworkElement tray = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto const& state : g_frameTrays) {
                if (state.dispatchKey == key &&
                    state.ownerThreadId == GetCurrentThreadId()) {
                    tray = state.tray.get();
                    break;
                }
            }
        }
        if (!tray) {
            return;
        }
        try {
            if (work == GridWork::FrameSync) {
                SyncFrameTrayAfterLayout(tray, /*logSummary=*/false);
            }
            else {
                RefreshFrameTrayOnUiThread(tray,
                    work == GridWork::FrameRefreshAndLog);
            }
        }
        catch (...) {
            Wh_Log(L"Dispatched tray work failed");
        }
    }

    void DispatchGridWork(uintptr_t kind, uintptr_t key) {
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        auto work = static_cast<GridWork>(kind);
        if (work == GridWork::FrameRefresh ||
            work == GridWork::FrameRefreshAndLog || work == GridWork::FrameSync) {
            DispatchFrameTrayWork(work, key);
            return;
        }
        Controls::Grid grid = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto const& state : g_states) {
                if (state.dispatchKey == key &&
                    state.ownerThreadId == GetCurrentThreadId()) {
                    grid = state.grid.get();
                    break;
                }
            }
        }
        if (!grid) {
            return;  // Expired grids never redirect queued work to a new grid.
        }
        try {
            switch (static_cast<GridWork>(kind)) {
            case GridWork::Refresh:
                RefreshGridOnUiThread(grid);
                break;
            case GridWork::RefreshAndLog:
                RefreshGridOnUiThread(grid, /*logSummary=*/true);
                break;
            case GridWork::Log:
                LogTrayLayoutSummary(grid, FindTrayChildOfGrid(grid));
                break;
            case GridWork::Settle:
                ApplySettledGridWidth(grid);
                break;
            case GridWork::FrameRefresh:
            case GridWork::FrameRefreshAndLog:
            case GridWork::FrameSync:
                break;
            }
        }
        catch (...) {
            Wh_Log(L"Dispatched grid work failed");
        }
    }

    // The dispatch restore callback: runs once on every endpoint's owner thread
    // while the mod unloads.
    void RestoreGridsForCurrentThread() {
        RestoreFrameTraysForCurrentThread();
        std::vector<winrt::weak_ref<Controls::Grid>> grids;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto const& state : g_states) {
                if (state.ownerThreadId == GetCurrentThreadId()) {
                    grids.push_back(state.grid);
                }
            }
        }
        for (auto const& weakGrid : grids) {
            try {
                if (auto grid = weakGrid.get()) {
                    ReentrancyGuard guard(g_inApply);
                    RestoreGrid(grid, /*inLayoutPass=*/false);
                    grid.InvalidateMeasure();
                    grid.InvalidateArrange();
                    UpdateVisualRootLayout(grid);
                }
            }
            catch (...) {
                Wh_Log(L"Restoring a grid during dispatch shutdown failed");
            }
        }
    }

    void QueueAsyncGridApply(Controls::Grid const& grid) {
        if (!grid || g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_stateLock);
        GridState* state = FindStateLocked(winrt::get_abi(grid));
        if (!state || state->columnSyncQueued) {
            return;
        }
        state->columnSyncQueued = UiDispatch::Post(
            state->dispatcher, static_cast<uintptr_t>(GridWork::Refresh),
            state->dispatchKey);
    }

    void KickTaskbars() {
        if (g_targetProcess != TargetProcess::Explorer) {
            return;
        }

        std::vector<std::pair<UiDispatch::Token, uintptr_t>> grids;
        std::vector<std::pair<UiDispatch::Token, uintptr_t>> frameTrays;
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            PruneExpiredStatesLocked();
            PruneExpiredFrameTraysLocked();
            for (auto const& state : g_states) {
                grids.emplace_back(state.dispatcher, state.dispatchKey);
            }
            for (auto const& state : g_frameTrays) {
                frameTrays.emplace_back(state.dispatcher, state.dispatchKey);
            }
        }

        for (auto const& [dispatcher, key] : grids) {
            UiDispatch::Post(dispatcher,
                static_cast<uintptr_t>(GridWork::RefreshAndLog), key);
        }
        for (auto const& [dispatcher, key] : frameTrays) {
            UiDispatch::Post(dispatcher,
                static_cast<uintptr_t>(GridWork::FrameRefreshAndLog),
                key);
        }
        bool noState = grids.empty() && frameTrays.empty();

        if (!ShouldPlaceOnLeft()) {
            ClearNotifyRedirect();
            RestoreNotifyWindow();
        }

        auto kick = [&](HWND window) {
            if (!window) {
                return;
            }
            PostMessageW(window, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
            if (noState && !g_unloading.load(std::memory_order_acquire)) {
                HWND bridge = FindWindowExW(
                    window, nullptr,
                    L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
                RECT rc{};
                if (bridge && GetWindowRect(bridge, &rc)) {
                    int w = rc.right - rc.left;
                    int h = rc.bottom - rc.top;
                    if (w > 2 && h > 0) {
                        auto setPos = SetWindowPos_Original ? SetWindowPos_Original
                            : &SetWindowPos;
                        const UINT flags = SWP_NOMOVE | SWP_NOZORDER |
                            SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                            SWP_ASYNCWINDOWPOS;
                        WindowPosGuard guard;
                        setPos(bridge, nullptr, 0, 0, w - 1, h, flags);
                        Sleep(40);
                        setPos(bridge, nullptr, 0, 0, w, h, flags);
                    }
                }
            }
            };

        kick(FindCurrentProcessTaskbarWnd());
        HWND secondary = nullptr;
        while ((secondary = FindWindowExW(nullptr, secondary,
            L"Shell_SecondaryTrayWnd", nullptr)) !=
            nullptr) {
            if (IsTopLevelWindowOfCurrentProcess(secondary)) {
                kick(secondary);
            }
        }
    }

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L">");
    g_targetProcess = DetectTargetProcess();
    if (g_targetProcess == TargetProcess::Other) {
        return FALSE;
    }

    LoadSettings();

    if (!HookWindowPositionApis()) {
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(&DwmSetWindowAttribute,
        DwmSetWindowAttribute_Hook, &DwmSetWindowAttribute_Original);

    if (g_targetProcess != TargetProcess::Explorer) {
        return TRUE;
    }

    g_settleTimer = CreateThreadpoolTimer(SettleTimerCallback, nullptr, nullptr);
    if (!g_settleTimer) {
        Wh_Log(L"Spacer settle timer creation failed");
        return FALSE;
    }

    LayoutModules modules = GetLayoutModules();
    StageLayoutHooks(modules, HookLayoutSymbols);
    if (!g_systemTrayHooked.load() && (modules.tray ||
        (modules.taskbar && !g_taskbarViewHooked.load()))) {
        CloseThreadpoolTimer(g_settleTimer);
        g_settleTimer = nullptr;
        return FALSE;
    }

    if (!g_systemTrayHooked.load() || !g_taskbarViewHooked.load()) {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto* loadLibraryExW =
            kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                GetProcAddress(kernelBase, "LoadLibraryExW"))
            : nullptr;
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                &LoadLibraryExW_Original)) {
            Wh_Log(L"LoadLibraryExW hook failed");
            if (!g_systemTrayHooked.load(std::memory_order_relaxed) &&
                !g_taskbarViewHooked.load(std::memory_order_relaxed)) {
                if (g_settleTimer) {
                    CloseThreadpoolTimer(g_settleTimer);
                    g_settleTimer = nullptr;
                }
                return FALSE;
            }
        }
    }

    // Register last: a failed Wh_ModInit receives no Uninit callback, so no
    // later fallible setup may strand a window class pointing into this DLL.
    if (!UiDispatch::Initialize(DispatchGridWork, RestoreGridsForCurrentThread)) {
        Wh_Log(L"UI dispatch initialization failed");
        if (g_settleTimer) {
            CloseThreadpoolTimer(g_settleTimer);
            g_settleTimer = nullptr;
        }
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    UpdateNotificationCenterWindows(true);
    if (g_targetProcess == TargetProcess::Explorer) {
        TryHookLoadedModules();
        NotifyExistingNotificationCenters();
        KickTaskbars();
    }
    SyncExistingManagedWindows();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    if (g_targetProcess == TargetProcess::Explorer) {
        {
            std::lock_guard<std::mutex> lock(g_stateLock);
            for (auto& state : g_states) {
                state.settling.Reset();
            }
            RearmSettleTimerLocked();
        }
        NotifyExistingNotificationCenters();
        KickTaskbars();
    }
    SyncExistingManagedWindows();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading.store(true, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lock(g_stateLock);
        for (auto& state : g_states) {
            state.settling.CancelPending();
        }
        RearmSettleTimerLocked();
    }
    if (g_settleTimer) {
        WaitForThreadpoolTimerCallbacks(g_settleTimer, TRUE);
    }
    if (g_targetProcess == TargetProcess::Explorer) {
        NotifyExistingNotificationCenters();
        ClearNotifyRedirect();
        RestoreNotifyWindow();
    }
    SyncExistingManagedWindows();
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (g_settleTimer) {
        SetThreadpoolTimer(g_settleTimer, nullptr, 0, 0);
        WaitForThreadpoolTimerCallbacks(g_settleTimer, TRUE);
    }
    // Hooks have been removed. This restores each captured grid on its owner
    // thread and proves every private dispatch WndProc has returned before
    // releasing grid state. A stalled UI delays unload instead of escaping a
    // bounded wait with callbacks still pointing into this DLL.
    UiDispatch::Stop();
    // A synchronous layout or symbol lookup can still be returning on another thread.
    while (g_hookCalls.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }
    UpdateNotificationCenterWindows(false);
    // A nested message pump can receive the removal request while a callback
    // is returning through DefSubclassProc on that thread.
    while (g_hookCalls.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }
    {
        std::lock_guard<std::mutex> lock(g_stateLock);
        if (g_settleTimer) {
            CloseThreadpoolTimer(g_settleTimer);
            g_settleTimer = nullptr;
        }
        g_settleTimerDue = 0;
        g_states.clear();
        g_frameTrays.clear();
    }
    // Subclass removal has released each animation on its UI thread and
    // the last callback has returned. Now release the empty container.
    g_slides.reset();
}
