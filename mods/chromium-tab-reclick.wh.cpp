// ==WindhawkMod==
// @id              chromium-tab-reclick
// @name            Chrome / Edge: Reclick Active Tab
// @name:ja-JP      Chrome・Edge：タブの再クリックで戻る
// @description     Reclick the active browser tab to switch to the previously selected tab in the same window.
// @description:ja-JP 選択中のタブを再クリックすると、同じウィンドウで直前に表示したタブに戻ります。
// @version         0.5.2
// @author          S.Takara
// @github          https://github.com/takaraccho
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chrome / Edge: Reclick Active Tab

Left-clicking the active tab again switches back to the tab that was active before it in the same window. Horizontal and vertical tabs are both supported.

- Targets the foreground Chrome or Edge window.
- Plain left clicks only: modified clicks, drags, middle and right clicks, wheel scrolling and long presses are ignored.
- History is kept per window and starts at the first tab click after the mod is enabled. Click and selection processing is shared by all windows, so operating two windows at once can rarely drop a re-click.
- The original click is never swallowed. If Edge's "Close tab by double-click" is on, a very short second click closes the tab as Edge decides; a longer one switches first and then reaches the second click.
- Runs inside explorer.exe (the shell process). The mouse hook thread and the UI Automation worker declare Per-Monitor v2 DPI awareness themselves instead of relying on the host process.
- Uses Windows UI Automation selection events, with a polling fallback. May break when Chrome or Edge changes.
- If something misbehaves, disable the mod. Log lines start with `Tab reclick:`.

# Chrome・Edge：タブの再クリックで戻る

選択中のタブをもう一度左クリックすると、同じウィンドウで直前に表示していたタブに戻ります。
横タブ・垂直タブの両方を対象にしています。

## 動作の条件
- 最前面の Chrome または Edge のウィンドウが対象です。
- 左ボタンの通常クリックのみ。修飾キー併用・ドラッグ・中クリック・右クリックは対象外です。
- 履歴はウィンドウごとに、Mod有効化後に最初にタブをクリックした時点から記録します。
- explorer.exe（シェルプロセス）内で動作します。フック用スレッドとUI Automation用スレッドは、ホストのDPI設定に頼らず Per-Monitor v2 を自前で明示します。
- 履歴はウィンドウごとに独立しています。クリック待ちと選択の通知は全ウィンドウで共有するため、別ウィンドウを同時に操作すると、まれに再クリックが効かないことがあります。
- 続けて再クリックすると、直前のタブと現在のタブを往復します。

## 仕組みと注意
- Windows UI Automation でタブの選択イベントを購読して選択状態を追跡し、イベントが使えない場合は一定間隔の状態確認に切り替えます。
- 元のクリックは横取りしません。
- Edgeで「ダブルクリックでタブを閉じる」が有効なとき、ごく短い間隔の2回目クリックは取りこぼしてEdgeがタブを閉じます。間隔がこれより長いダブルクリックでは、1回目のクリックで直前のタブに切り替わってから2回目のクリックが届きます。
- Chrome・Edge の更新で動作しなくなる可能性があります。
- 誤動作したら Mod を無効にしてください。ログに `Tab reclick:` で始まる行が出ます。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DiagnosticLogging: false
  $name: Write diagnostic logs
  $name:ja-JP: 診断ログを出力する
  $description: Logs the outcome of every click the mod inspects. Turn it on only when reporting a problem; it makes the Windhawk log verbose.
  $description:ja-JP: クリックごとの判定内容をログに出します。問題を報告するときだけオンにしてください。Windhawkのログが増えます。
- AllowInjectedClicks: true
  $name: Also respond to clicks sent by software
  $name:ja-JP: ソフトが送るクリックでもタブを戻す
  $description: Some mouse utilities and remote-control tools send clicks through software. Leave this on if your usual clicks only work with it enabled. Turn it off if automated clicks switch tabs unexpectedly.
  $description:ja-JP: マウス用ソフトやリモート操作では、普段のクリックでもソフト経由になることがあります。オフにしてタブが戻らなくなったら、オンにしてください。自動操作で意図せずタブが戻る場合はオフにできます。
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <cstdio>
#include <oleacc.h>
#include <uiautomationclient.h>
#include <wrl/client.h>
#include <array>
#include <atomic>
#include <cstddef>
#include <cwchar>
#include <map>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;
using Element = ComPtr<IUIAutomationElement>;

namespace {
// ---------------------------------------------------------------------------
// Timing, geometry and limits
// ---------------------------------------------------------------------------

constexpr DWORD kReconcileMs = 750;           // sampling interval without events
constexpr DWORD kReconcileWithEventsMs = 2000;  // safety net while events work
constexpr DWORD kUiaTimeoutMs = 350;          // UI Automation calls give up quickly
constexpr DWORD kClickPolicyMs = 350;         // a click must be handled within this
constexpr DWORD kMaxPressMs = 500;            // a longer press is not a click
constexpr LONG kDragSlopPx = 3;               // movement allowed inside a click
constexpr DWORD kClickWaitIndex = 1;          // wait slot of clickEvent
constexpr DWORD kNoticeWaitIndex = 2;         // wait slot of noticeEvent
constexpr DWORD kSettleAfterClickMs = 30;     // let the browser finish the click
constexpr DWORD kThreadStopMs = 5000;         // graceful thread shutdown
constexpr DWORD kInitRetries = 3;             // attempts for hook / UIA setup
constexpr DWORD kInitRetryMs = 1000;          // pause between setup attempts
constexpr DWORD kMaintenanceMs = 15000;       // sweep interval for closed windows
constexpr int kMaxAncestryDepth = 24;         // how far to walk up to the window root
constexpr int kMaxOverlayTabItems = 128;      // fail closed for very large strips
constexpr std::size_t kMaxQueuedNotices = 32;
constexpr std::size_t kTabStripNameChars = 160;

// ---------------------------------------------------------------------------
// State shared between the hook thread, the worker thread and the UI thread
// ---------------------------------------------------------------------------

HANDLE stopEvent = nullptr, clickEvent = nullptr, noticeEvent = nullptr;
HANDLE hookThread = nullptr, workerThread = nullptr;
SRWLOCK clickLock = SRWLOCK_INIT;
std::atomic<ULONGLONG> leftPressedAt{0};  // tick of the press in progress; 0 = up
std::atomic<bool> clickQueued{false};  // worker still has to handle `pending`
std::atomic<bool> allowInjectedClicks{true};  // overridden by the saved Windhawk setting
std::atomic<bool> diagnosticLog{false};       // per-click logs, off by default

// Every left-button press gets a unique number for the worker's duplicate
// check. It is not a freshness token.
std::atomic<unsigned> gestureSequence{0};

// Whether the hook currently sees the left button held. The hook clears the
// tick on button-up; HealLeftHeld() repairs a release that never arrived.
bool LeftHeld() { return leftPressedAt.load() != 0; }


// Mouse input advances the epoch of the window it targets, so input aimed at
// one browser window never invalidates a sample taken from another window.
struct WindowEpochSlot {
    HWND hwnd;      // null = free slot
    unsigned epoch;
};
constexpr std::size_t kMaxEpochWindows = 16;
SRWLOCK epochLock = SRWLOCK_INIT;
WindowEpochSlot epochSlots[kMaxEpochWindows] = {};

// Hook-side verdict cache: whether a `Chrome_WidgetWin_1` window belongs to
// Chrome/Edge. Electron and WebView2 apps share that window class; the answer
// never changes for a live window, so opening a process handle on every click
// and wheel event is unnecessary.
struct WindowKindSlot {
    HWND hwnd;     // null = free slot
    DWORD pid;     // process that owned the window when the verdict was taken
    bool browser;  // belongs to chrome.exe or msedge.exe
};
constexpr std::size_t kMaxKindWindows = 32;
SRWLOCK kindLock = SRWLOCK_INIT;
WindowKindSlot kindSlots[kMaxKindWindows] = {};

// Clears the epoch table and the window-kind cache (on init, and by the tests).
void ResetWindowEpochs() {
    AcquireSRWLockExclusive(&epochLock);
    for (auto& slot : epochSlots) slot = {};
    ReleaseSRWLockExclusive(&epochLock);
    AcquireSRWLockExclusive(&kindLock);
    for (auto& slot : kindSlots) slot = {};
    ReleaseSRWLockExclusive(&kindLock);
}

// Frees the slot of `window` once its history is gone (worker thread).
void ForgetWindowEpoch(HWND window) {
    AcquireSRWLockExclusive(&epochLock);
    for (auto& slot : epochSlots) {
        if (slot.hwnd == window) { slot.hwnd = nullptr; break; }
    }
    ReleaseSRWLockExclusive(&epochLock);
}

// Advances the epoch of `window` and returns the new value, or 0 when the
// window cannot be tracked right now. Called from the hook thread only: the
// hook never waits for another thread, and 0 simply skips the gesture - the
// window re-samples on a later click. A live window never loses its slot: a
// slot left behind by a destroyed window is reclaimed for the newcomer, and
// when every slot belongs to a live window the newcomer is left untracked
// rather than evicting one (no window shares another's epoch).
unsigned BumpWindowEpoch(HWND window) {
    if (!window) return 0;
    if (!TryAcquireSRWLockExclusive(&epochLock)) return 0;
    WindowEpochSlot* match = nullptr;
    WindowEpochSlot* free = nullptr;
    WindowEpochSlot* dead = nullptr;
    for (auto& slot : epochSlots) {
        if (slot.hwnd == window) { match = &slot; break; }
        if (!slot.hwnd) {
            if (!free) free = &slot;
        } else if (!IsWindow(slot.hwnd)) {
            if (!dead) dead = &slot;
        }
    }
    WindowEpochSlot* target = match ? match : (free ? free : dead);
    if (!target) {
        ReleaseSRWLockExclusive(&epochLock);
        return 0;
    }
    if (target != match) {
        target->hwnd = window;
        target->epoch = 0;
    }
    if (++target->epoch == 0) target->epoch = 1;  // 0 stays "not tracked"
    const unsigned epoch = target->epoch;
    ReleaseSRWLockExclusive(&epochLock);
    return epoch;
}

// Current epoch of `window`; 0 when no input was seen in it yet.
unsigned WindowEpochOf(HWND window) {
    unsigned epoch = 0;
    AcquireSRWLockShared(&epochLock);
    for (const auto& slot : epochSlots) {
        if (slot.hwnd == window) { epoch = slot.epoch; break; }
    }
    ReleaseSRWLockShared(&epochLock);
    return epoch;
}

// One left-button gesture that passed the hook's click filter.
struct Click {
    HWND hwnd{};
    POINT down{}, up{};
    ULONGLONG downTime{}, upTime{};
    unsigned sequence{};     // unique per press
    unsigned windowEpoch{};  // window input epoch when the press started
    bool activated{};        // the press started on a non-foreground window
};
constexpr std::size_t kMaxPendingClicks = 4;
Click pendingClicks[kMaxPendingClicks];  // ring buffer under clickLock
std::size_t pendingHead = 0, pendingCount = 0;  // under clickLock

// Pending clicks ring (guarded by clickLock; callers hold the lock).
// Appends `click`; when the ring is full the oldest click is dropped, so a
// burst of quick clicks keeps the newest ones instead of overwriting one slot.
void PushPendingClick(const Click& click) {
    if (pendingCount == kMaxPendingClicks) {
        pendingHead = (pendingHead + 1) % kMaxPendingClicks;
        --pendingCount;
    }
    pendingClicks[(pendingHead + pendingCount) % kMaxPendingClicks] = click;
    ++pendingCount;
    clickQueued.store(true);
}

bool PopPendingClick(Click& out) {
    AcquireSRWLockExclusive(&clickLock);
    if (pendingCount == 0) {
        clickQueued.store(false);
        ReleaseSRWLockExclusive(&clickLock);
        return false;
    }
    out = pendingClicks[pendingHead];
    pendingHead = (pendingHead + 1) % kMaxPendingClicks;
    --pendingCount;
    if (pendingCount == 0) clickQueued.store(false);
    ReleaseSRWLockExclusive(&clickLock);
    return true;
}

void ResetPendingClicks() {
    AcquireSRWLockExclusive(&clickLock);
    pendingHead = 0;
    pendingCount = 0;
    clickQueued.store(false);
    ReleaseSRWLockExclusive(&clickLock);
}
Click gesture;  // the press in progress; hook thread only
static_assert(std::is_trivially_copyable_v<Click>);  // copied between threads under clickLock

// A sample only describes the tab the user sees if no tracked input (button
// down, other button, wheel) happened in that window between the sample and
// this gesture. Each window has its own input epoch.
constexpr bool SampledBeforeGesture(bool sampled, unsigned sampleEpoch, unsigned clickEpoch) {
    return sampled && sampleEpoch + 1u == clickEpoch;
}
static_assert(SampledBeforeGesture(true, 4, 5));
static_assert(!SampledBeforeGesture(false, 4, 5));
static_assert(!SampledBeforeGesture(true, 5, 5));
static_assert(!SampledBeforeGesture(true, 0, 2));

// ---------------------------------------------------------------------------
// Win32 helpers
// ---------------------------------------------------------------------------

bool HasModifier() {
    return ((GetAsyncKeyState(VK_SHIFT) | GetAsyncKeyState(VK_CONTROL) |
             GetAsyncKeyState(VK_MENU) | GetAsyncKeyState(VK_LWIN) |
             GetAsyncKeyState(VK_RWIN)) & 0x8000) != 0;
}

bool IsChromiumWindow(HWND window) {
    WCHAR name[64];
    return window && GetClassNameW(window, name, ARRAYSIZE(name)) &&
           std::wcscmp(name, L"Chrome_WidgetWin_1") == 0;
}

HWND WindowAt(POINT point) {
    HWND hit = WindowFromPhysicalPoint(point);
    return hit ? GetAncestor(hit, GA_ROOT) : nullptr;
}

const WCHAR* FileNameOf(const WCHAR* path) {
    const WCHAR* slash = std::wcsrchr(path, L'\\');
    return slash ? slash + 1 : path;
}

bool IsBrowserExecutable(const WCHAR* name) {
    return _wcsicmp(name, L"chrome.exe") == 0 || _wcsicmp(name, L"msedge.exe") == 0;
}

// Process id of a Chrome/Edge window; 0 for anything else.
DWORD BrowserPid(HWND hwnd) {
    if (!IsChromiumWindow(hwnd)) return 0;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) return 0;
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return 0;
    WCHAR path[1024];
    DWORD size = ARRAYSIZE(path);
    const BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return 0;
    return IsBrowserExecutable(FileNameOf(path)) ? pid : 0;
}

// Whether `window` belongs to Chrome or Edge. The class check is cheap; the
// process check is cached per window (hwnd + pid, so a reused hwnd is not
// mistaken for the old one). Lookups take a shared lock and never wait; the
// process is opened at most once per window, and when the cache is full an
// entry that is not a browser is evicted first so Electron/WebView2 windows
// cannot push Chrome/Edge out.
bool IsBrowserTarget(HWND window) {
    if (!IsChromiumWindow(window)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (!pid) return false;
    if (TryAcquireSRWLockShared(&kindLock)) {
        bool known = false, browser = false;
        for (const auto& slot : kindSlots) {
            if (slot.hwnd == window && slot.pid == pid) {
                known = true;
                browser = slot.browser;
                break;
            }
        }
        ReleaseSRWLockShared(&kindLock);
        if (known) return browser;
    } else {
        // Contention: the hook must not wait. The class check already passed,
        // so a real browser is never rejected here.
        return true;
    }
    const bool browser = BrowserPid(window) != 0;
    if (TryAcquireSRWLockExclusive(&kindLock)) {
        WindowKindSlot* target = nullptr;
        WindowKindSlot* freeSlot = nullptr;
        WindowKindSlot* dead = nullptr;
        WindowKindSlot* nonBrowser = nullptr;
        for (auto& slot : kindSlots) {
            if (slot.hwnd == window) { target = &slot; break; }
            if (!slot.hwnd) { if (!freeSlot) freeSlot = &slot; continue; }
            if (!IsWindow(slot.hwnd)) { if (!dead) dead = &slot; continue; }
            if (!slot.browser && !nonBrowser) nonBrowser = &slot;
        }
        if (!target) target = freeSlot ? freeSlot : (dead ? dead : nonBrowser);
        if (target) { target->hwnd = window; target->pid = pid; target->browser = browser; }
        ReleaseSRWLockExclusive(&kindLock);
    }
    return browser;
}

bool OutsideDragSlop(POINT a, POINT b) {
    const LONG dx = b.x - a.x;
    const LONG dy = b.y - a.y;
    return dx < -kDragSlopPx || dx > kDragSlopPx || dy < -kDragSlopPx || dy > kDragSlopPx;
}

// ---------------------------------------------------------------------------
// Low-level mouse hook
// ---------------------------------------------------------------------------

void BeginGesture(Click& gesture, const MSLLHOOKSTRUCT& mouse) {
    leftPressedAt.store(GetTickCount64());
    gesture = {};
    gesture.sequence = ++gestureSequence;
    // The window under the pointer, not the foreground one: a click that
    // activates an inactive browser window is recorded as well, so it does not
    // depend on a selection notice arriving before the next click.
    HWND target = WindowAt(mouse.pt);
    if (!IsBrowserTarget(target)) return;  // not Chrome/Edge: no epoch to advance
    // Any press inside the window makes its last sample stale, with or without
    // modifiers: such a click may change tabs without being handled as a click.
    gesture.windowEpoch = BumpWindowEpoch(target);
    if (!gesture.windowEpoch) return;  // table busy: skip this gesture, never wait
    if (HasModifier()) return;
    gesture.activated = target != GetForegroundWindow();
    gesture.hwnd = target;
    gesture.down = mouse.pt;
    gesture.downTime = GetTickCount64();
}

void TrackMove(Click& gesture, const MSLLHOOKSTRUCT& mouse) {
    if (gesture.hwnd && OutsideDragSlop(gesture.down, mouse.pt)) gesture.hwnd = nullptr;
}

// Publishes the press as a click when it stayed on the same Chrome window.
void FinishGesture(Click& gesture, const MSLLHOOKSTRUCT& mouse) {
    gesture.up = mouse.pt;
    gesture.upTime = GetTickCount64();
    const bool isClick = gesture.hwnd && gesture.upTime - gesture.downTime <= kMaxPressMs &&
                         !OutsideDragSlop(gesture.down, gesture.up) && !HasModifier() &&
                         GetForegroundWindow() == gesture.hwnd &&
                         WindowAt(gesture.up) == gesture.hwnd &&
                         TryAcquireSRWLockExclusive(&clickLock);
    if (isClick) {
        PushPendingClick(gesture);
        ReleaseSRWLockExclusive(&clickLock);
        SetEvent(clickEvent);
    }
    gesture = {};
    leftPressedAt.store(0);
}

// Other mouse input makes the targeted window's sample stale and cancels a
// press in flight. Windows that are not Chromium windows are ignored.
void InvalidateGesture(Click& gesture, const MSLLHOOKSTRUCT& mouse) {
    gesture.hwnd = nullptr;
    HWND target = WindowAt(mouse.pt);
    if (IsBrowserTarget(target)) BumpWindowEpoch(target);
}

// This hook never consumes a click, calls UI Automation, or waits for the worker.
LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data) {
    if (code != HC_ACTION) return CallNextHookEx(nullptr, code, message, data);
    const auto& mouse = *reinterpret_cast<const MSLLHOOKSTRUCT*>(data);
    if ((mouse.flags & LLMHF_INJECTED) && !allowInjectedClicks.load())
        return CallNextHookEx(nullptr, code, message, data);

    switch (message) {
        case WM_LBUTTONDOWN:
            BeginGesture(gesture, mouse);
            break;
        case WM_MOUSEMOVE:
            TrackMove(gesture, mouse);
            break;
        case WM_LBUTTONUP:
            FinishGesture(gesture, mouse);
            break;
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_XBUTTONDOWN:
            InvalidateGesture(gesture, mouse);
            break;
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            // Scrolling does not change the selected tab: it only cancels a
            // press in flight and leaves the window's sample valid.
            gesture.hwnd = nullptr;
            break;
        default:
            break;
    }
    return CallNextHookEx(nullptr, code, message, data);
}

// Worker-side repair of a press whose button-up never reached the hook (secure
// desktop, lock screen, an injected release while those are ignored). Once the
// press is older than any click, the physical button state is authoritative.
void HealLeftHeld() {
    const ULONGLONG pressed = leftPressedAt.load();
    if (!pressed || GetTickCount64() - pressed <= kMaxPressMs) return;
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) return;
    ULONGLONG expected = pressed;
    if (leftPressedAt.compare_exchange_strong(expected, 0))
        Wh_Log(L"Tab reclick: left button state recovered");
}

DWORD WINAPI WorkerMain(void*);  // defined below, started by HookMain

// Hook thread: waits for the Explorer shell window, then installs the hook.
DWORD WINAPI HookMain(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    // When Explorer launches separate folder processes, only the shell runs
    // the hook.
    HWND shell = nullptr;
    while (!(shell = GetShellWindow())) {
        if (WaitForSingleObject(stopEvent, 200) != WAIT_TIMEOUT) return 0;
    }
    DWORD shellPid = 0;
    GetWindowThreadProcessId(shell, &shellPid);
    if (!shellPid || shellPid != GetCurrentProcessId()) {
        Wh_Log(L"Tab reclick: not the shell process; hook not installed");
        return 0;
    }
    if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return 0;

    // Only the shell process runs the worker: folder windows opened in a
    // separate explorer.exe process must not keep a UI Automation client alive.
    workerThread = CreateThread(nullptr, 0, WorkerMain, nullptr, 0, nullptr);
    if (!workerThread) {
        Wh_Log(L"Tab reclick: worker thread failed: %lu", GetLastError());
        return 0;
    }

    HMODULE self = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&MouseHook), &self)) {
        Wh_Log(L"Tab reclick: module lookup failed: %lu", GetLastError());
        return 0;
    }
    HHOOK hook = nullptr;
    for (DWORD attempt = 1; attempt <= kInitRetries && !hook; ++attempt) {
        if (attempt > 1 && WaitForSingleObject(stopEvent, kInitRetryMs) != WAIT_TIMEOUT)
            return 0;
        hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, self, 0);
        if (!hook)
            Wh_Log(L"Tab reclick: mouse hook failed: %lu (attempt %lu)", GetLastError(), attempt);
    }
    if (!hook) return 0;
    Wh_Log(L"Tab reclick: mouse hook ready");
    MSG message;
    bool quitting = false;
    while (!quitting &&
           MsgWaitForMultipleObjectsEx(1, &stopEvent, INFINITE, QS_ALLINPUT,
                                    MWMO_INPUTAVAILABLE) ==
               WAIT_OBJECT_0 + 1) {
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) { quitting = true; break; }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) break;
    }
    UnhookWindowsHookEx(hook);
    return 0;
}

// ---------------------------------------------------------------------------
// UI Automation selection events
// ---------------------------------------------------------------------------

// One queued selection event: the selected element and the tick it was queued.
struct Notice {
    Element item;
    ULONGLONG time{};
};

// Receives UIA selection events. It only queues a reference and signals the
// worker; all other UIA work stays on the worker thread.
class SelectionHandler final : public IUIAutomationEventHandler {
public:
    explicit SelectionHandler(HANDLE wake) : wake_(wake) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        if (id == __uuidof(IUnknown) || id == __uuidof(IUIAutomationEventHandler)) {
            *out = static_cast<IUIAutomationEventHandler*>(this);
        } else {
            *out = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return static_cast<ULONG>(++refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const long refs = --refs_;
        if (!refs) delete this;
        return static_cast<ULONG>(refs);
    }

    HRESULT STDMETHODCALLTYPE HandleAutomationEvent(IUIAutomationElement* sender, EVENTID eventId) override {
        if (!sender || eventId != UIA_SelectionItem_ElementSelectedEventId || !active_.load())
            return S_OK;
        Element item(sender);  // the ComPtr constructor takes its own reference
        Notice notice{std::move(item), GetTickCount64()};
        Notice displaced;
        AcquireSRWLockExclusive(&lock_);
        if (!active_.load()) {
            ReleaseSRWLockExclusive(&lock_);
            return S_OK;
        }
        // Fixed-size ring: no allocation in the event callback, and the oldest
        // notice is dropped when the worker falls behind.
        if (count_ == kMaxQueuedNotices) {
            displaced = std::move(queue_[head_]);
            queue_[head_] = std::move(notice);
            head_ = (head_ + 1) % kMaxQueuedNotices;
        } else {
            queue_[(head_ + count_) % kMaxQueuedNotices] = std::move(notice);
            ++count_;
        }
        SetEvent(wake_);
        ReleaseSRWLockExclusive(&lock_);
        return S_OK;
    }

    std::vector<Notice> TakeAll() {
        std::vector<Notice> items;
        items.reserve(kMaxQueuedNotices);
        AcquireSRWLockExclusive(&lock_);
        for (std::size_t i = 0; i < count_; ++i)
            items.push_back(std::move(queue_[(head_ + i) % kMaxQueuedNotices]));
        head_ = 0;
        count_ = 0;
        ReleaseSRWLockExclusive(&lock_);
        return items;
    }

    void Deactivate() { (void)DeactivateAndTakeAll(); }

    // Stops accepting events and returns the queued notices so the caller can
    // release their element references before the handler itself goes away.
    std::vector<Notice> DeactivateAndTakeAll() {
        std::vector<Notice> items;
        items.reserve(kMaxQueuedNotices);
        AcquireSRWLockExclusive(&lock_);
        active_.store(false);
        for (std::size_t i = 0; i < count_; ++i)
            items.push_back(std::move(queue_[(head_ + i) % kMaxQueuedNotices]));
        head_ = 0;
        count_ = 0;
        ReleaseSRWLockExclusive(&lock_);
        return items;
    }

    // Puts notices that could not be applied back at the oldest end of the
    // ring, keeping their order; the oldest are dropped when the ring is full.
    void Requeue(std::vector<Notice>& items, std::size_t from) {
        if (from >= items.size()) return;
        AcquireSRWLockExclusive(&lock_);
        if (!active_.load()) { ReleaseSRWLockExclusive(&lock_); return; }
        const std::size_t wanted = items.size() - from;
        const std::size_t room = kMaxQueuedNotices - count_;
        const std::size_t keep = wanted < room ? wanted : room;
        const std::size_t skip = wanted - keep;
        const std::size_t newHead = (head_ + kMaxQueuedNotices - keep) % kMaxQueuedNotices;
        for (std::size_t i = 0; i < keep; ++i)
            queue_[(newHead + i) % kMaxQueuedNotices] = std::move(items[from + skip + i]);
        head_ = newHead;
        count_ += keep;
        if (keep && active_.load() && wake_) SetEvent(wake_);
        ReleaseSRWLockExclusive(&lock_);
    }

    bool HasPending() const {
        AcquireSRWLockShared(&lock_);
        const bool pending = count_ != 0;
        ReleaseSRWLockShared(&lock_);
        return pending;
    }

private:
    std::atomic<long> refs_{1};
    std::atomic<bool> active_{true};
    HANDLE wake_;
    mutable SRWLOCK lock_ = SRWLOCK_INIT;
    std::array<Notice, kMaxQueuedNotices> queue_{};
    std::size_t head_ = 0;  // index of the oldest queued notice
    std::size_t count_ = 0;
};

// ---------------------------------------------------------------------------
// Tab strip recognition
// ---------------------------------------------------------------------------

// Name pattern of Chromium's tab strip containers (screen readers use these).
// Works on a stack buffer: this runs inside UI Automation walks, so it must not
// allocate.
bool HasTabStripToken(const wchar_t* value) {
    wchar_t compact[kTabStripNameChars + 1];
    std::size_t length = 0;
    for (auto p = value; p && *p && length < kTabStripNameChars; ++p) {
        const wchar_t c = *p;
        if (c >= L'A' && c <= L'Z') compact[length++] = static_cast<wchar_t>(c - L'A' + L'a');
        else if ((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9')) compact[length++] = c;
    }
    compact[length] = 0;
    return std::wcsstr(compact, L"tabstrip") != nullptr ||
           std::wcsstr(compact, L"verticaltabs") != nullptr ||
           std::wcsstr(compact, L"verticaltablist") != nullptr ||
           std::wcsstr(compact, L"browsertablist") != nullptr;
}

constexpr bool IsFallbackContainer(CONTROLTYPEID type) {
    return type == UIA_ListControlTypeId || type == UIA_GroupControlTypeId ||
           type == UIA_PaneControlTypeId || type == UIA_CustomControlTypeId;
}

constexpr bool AcceptsContainer(CONTROLTYPEID type, bool tabRole, bool linked, bool stripId) {
    // An item without the tab role comes from an alternate provider: require
    // both a selection-container link and explicit tab-strip naming, whatever
    // the container control type is.
    if (!tabRole) return linked && stripId;
    if (type == UIA_TabControlTypeId) return true;
    return IsFallbackContainer(type) && (linked || stripId);
}

static_assert(AcceptsContainer(UIA_TabControlTypeId, true, false, false));
static_assert(AcceptsContainer(UIA_ListControlTypeId, true, true, false));
static_assert(AcceptsContainer(UIA_PaneControlTypeId, false, true, true));
static_assert(!AcceptsContainer(UIA_TabControlTypeId, false, true, false));
static_assert(!AcceptsContainer(UIA_ListControlTypeId, false, true, false));
static_assert(!AcceptsContainer(UIA_PaneControlTypeId, false, false, true));
static_assert(!AcceptsContainer(UIA_ButtonControlTypeId, true, true, true));
static_assert(!AcceptsContainer(UIA_DocumentControlTypeId, true, true, true));

// ---------------------------------------------------------------------------
// Per-window state and the work done for each click
// ---------------------------------------------------------------------------

// What is known about one browser window: its tab strip and the tabs that were
// active most recently, together with the freshness of the last sample.
struct History {
    DWORD pid{};
    Element root, strip, current, previous;
    bool sampled{};          // current/previous hold a real sample
    unsigned sampleEpoch{};  // window input epoch of that sample
    bool events{};           // selection events are registered for this strip
};

struct Tracker {
    // Outcome of classifying a node found while walking up from the hit point.
    enum class TabCheck { NotTab, Tab, Reject };

    ComPtr<IUIAutomation> automation;
    ComPtr<IUIAutomationTreeWalker> walker;
    ComPtr<IUIAutomationCondition> selectedItem;
    ComPtr<IUIAutomationCondition> tabItemCondition;  // ControlType == TabItem
    ComPtr<IUIAutomationCondition> buttonCondition;   // ControlType == Button
    std::map<HWND, History> histories;
    SelectionHandler* handler = nullptr;

    ~Tracker() { Shutdown(); }

    void Shutdown() {
        if (!handler) return;
        // Drop queued element references first: they must not outlive this
        // thread's COM apartment (CoUninitialize runs right after the tracker
        // is destroyed). The handler itself is released last because an event
        // callback may still be in flight.
        auto queued = handler->DeactivateAndTakeAll();
        queued.clear();
        if (automation) {
            for (auto& entry : histories) {
                History& state = entry.second;
                if (state.events && state.strip) {
                    const HRESULT hr = automation->RemoveAutomationEventHandler(
                        UIA_SelectionItem_ElementSelectedEventId, state.strip.Get(), handler);
                    if (FAILED(hr))
                        Wh_Log(L"Tab reclick: event removal failed (0x%08lX)",
                               static_cast<unsigned long>(hr));
                }
            }
        }
        handler->Release();
        handler = nullptr;
    }

    bool Initialize(HANDLE wake) {
        ComPtr<IUIAutomation2> fast;
        if (FAILED(CoCreateInstance(__uuidof(CUIAutomation8), nullptr,
                                    CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&fast))))
            return false;
        fast->put_ConnectionTimeout(kUiaTimeoutMs);
        fast->put_TransactionTimeout(kUiaTimeoutMs);
        fast->put_AutoSetFocus(FALSE);
        if (FAILED(fast.As(&automation)) || FAILED(automation->get_RawViewWalker(&walker)))
            return false;

        VARIANT on{};
        on.vt = VT_BOOL;
        on.boolVal = VARIANT_TRUE;
        if (FAILED(automation->CreatePropertyCondition(
                UIA_SelectionItemIsSelectedPropertyId, on, &selectedItem)))
            return false;
        VARIANT tabItem{};
        tabItem.vt = VT_I4;
        tabItem.lVal = UIA_TabItemControlTypeId;
        if (FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, tabItem,
                                                       &tabItemCondition)))
            return false;
        VARIANT button{};
        button.vt = VT_I4;
        button.lVal = UIA_ButtonControlTypeId;
        if (FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, button,
                                                       &buttonCondition)))
            return false;
        handler = new (std::nothrow) SelectionHandler(wake);
        return handler != nullptr;
    }

    bool Same(const Element& a, const Element& b) const {
        if (!a || !b) return false;
        if (a.Get() == b.Get()) return true;  // same interface pointer: no UIA call needed
        BOOL same = FALSE;
        return SUCCEEDED(automation->CompareElements(a.Get(), b.Get(), &same)) && same;
    }

    static ComPtr<IUIAutomationSelectionItemPattern> SelectionItem(const Element& element) {
        ComPtr<IUIAutomationSelectionItemPattern> item;
        if (element) element->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_PPV_ARGS(&item));
        return item;
    }

    static bool HasPageTabRole(const Element& node) {
        VARIANT role{};
        const HRESULT hr = node->GetCurrentPropertyValue(UIA_LegacyIAccessibleRolePropertyId, &role);
        const bool tab = SUCCEEDED(hr) && role.vt == VT_I4 && role.lVal == ROLE_SYSTEM_PAGETAB;
        VariantClear(&role);
        return tab;
    }

    static bool IsNamedTabStrip(const Element& node) {
        BSTR value = nullptr;
        bool match = SUCCEEDED(node->get_CurrentClassName(&value)) && HasTabStripToken(value);
        SysFreeString(value);
        if (match) return true;
        value = nullptr;
        match = SUCCEEDED(node->get_CurrentAutomationId(&value)) && HasTabStripToken(value);
        SysFreeString(value);
        return match;
    }

    // Classifies a node as a tab item, as an unrelated node, or as a sign that
    // this tree is not a tab strip. A tab item without the tab role must carry
    // a selection container so it cannot be confused with list rows.
    TabCheck CheckTabNode(const Element& node, CONTROLTYPEID type, bool& tabRole,
                          Element& selectionContainer, bool diagnostics) const {
        const bool alternate = type == UIA_ListItemControlTypeId || type == UIA_CustomControlTypeId;
        tabRole = type == UIA_TabItemControlTypeId || (alternate && HasPageTabRole(node));
        if (!tabRole && type != UIA_ListItemControlTypeId) return TabCheck::NotTab;

        auto item = SelectionItem(node);
        if (!item && type != UIA_TabItemControlTypeId) {
            if (diagnostics)
                Wh_Log(L"Tab reclick: alternate item has no SelectionItem (item=%ld)",
                       static_cast<long>(type));
            return TabCheck::Reject;
        }
        if (item) item->get_CurrentSelectionContainer(&selectionContainer);
        if (!tabRole && !selectionContainer) {
            if (diagnostics)
                Wh_Log(L"Tab reclick: alternate item has no selection container (item=%ld)",
                       static_cast<long>(type));
            return TabCheck::Reject;
        }
        return TabCheck::Tab;
    }

    // Whether `node` can be the tab strip that contains the recognized item.
    bool IsStripContainer(const Element& node, CONTROLTYPEID type, bool tabRole,
                          const Element& selectionContainer) const {
        const bool linked = Same(node, selectionContainer);
        if (AcceptsContainer(type, tabRole, linked, false)) return true;
        if (!(tabRole || linked)) return false;
        if (type != UIA_TabControlTypeId && !IsFallbackContainer(type)) return false;
        return AcceptsContainer(type, tabRole, linked, IsNamedTabStrip(node));
    }

    // Walks up from `node` to this window's root and returns the tab strip that
    // owns the hit. Rejects web content, child buttons and other processes.
    Element StripOf(Element node, const Element& root, DWORD pid, bool hitTest,
                    Element* outTab = nullptr, bool diagnostics = false) const {
        Element tab, strip, selectionContainer;
        bool tabRole = false;
        CONTROLTYPEID hitType = 0, ancestorType = 0;
        for (int depth = 0; node && depth < kMaxAncestryDepth; ++depth) {
            if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) return {};
            if (Same(node, root)) {
                if (outTab && strip) *outTab = tab;
                if (diagnostics && !strip) {
                    Wh_Log(L"Tab reclick: no native tab strip (hit=%ld, ancestor=%ld, tabRole=%d, selectionContainer=%d)",
                           static_cast<long>(hitType), static_cast<long>(ancestorType), tabRole,
                           !!selectionContainer);
                }
                return strip;
            }
            CONTROLTYPEID type = 0;
            int owner = 0;
            if (FAILED(node->get_CurrentControlType(&type)) ||
                FAILED(node->get_CurrentProcessId(&owner)) ||
                static_cast<DWORD>(owner) != pid || type == UIA_DocumentControlTypeId)
                return {};
            if (depth == 0) hitType = type;

            if (!tab) {
                switch (CheckTabNode(node, type, tabRole, selectionContainer, diagnostics)) {
                    case TabCheck::Reject:
                        return {};
                    case TabCheck::Tab:
                        tab = node;
                        break;
                    case TabCheck::NotTab:
                        // Only the tab's own label or icon may lead to a tab.
                        if (!hitTest || (type != UIA_TextControlTypeId && type != UIA_ImageControlTypeId)) {
                            if (diagnostics && type != UIA_ButtonControlTypeId)
                                Wh_Log(L"Tab reclick: unsupported hit control (hit=%ld, control=%ld)",
                                       static_cast<long>(hitType), static_cast<long>(type));
                            return {};
                        }
                        break;
                }
            } else if (!strip) {
                if (!ancestorType) ancestorType = type;
                if (IsStripContainer(node, type, tabRole, selectionContainer)) strip = node;
            }

            Element parent;
            if (FAILED(walker->GetParentElement(node.Get(), &parent))) return {};
            node = std::move(parent);
        }
        return {};
    }

    // Chrome's vertical tab strip answers UIA hit-testing with an overlay view
    // (a Pane such as ShadowFrameView) that sits above the tabs, so the hit
    // node is not a tab item and its ancestry holds no strip. Rescue that case
    // only for the observed ShadowFrameView directly under the vertical strip.
    Element StripByBounds(const Element& hit, POINT point, const Element& root, DWORD pid,
                          Element* outTab, ULONGLONG upTime) const {
        if (!tabItemCondition) return {};
        const auto inTime = [&] {
            return WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT &&
                   GetTickCount64() - upTime <= kClickPolicyMs;
        };
        const auto isPane = [pid](const Element& element, const wchar_t* expected) {
            CONTROLTYPEID type = 0;
            int owner = 0;
            if (!element || FAILED(element->get_CurrentControlType(&type)) ||
                type != UIA_PaneControlTypeId || FAILED(element->get_CurrentProcessId(&owner)) ||
                static_cast<DWORD>(owner) != pid) return false;
            BSTR name = nullptr;
            const bool match = SUCCEEDED(element->get_CurrentClassName(&name)) && name &&
                               std::wcscmp(name, expected) == 0;
            SysFreeString(name);
            return match;
        };
        Element region;
        if (!inTime() || !isPane(hit, L"ShadowFrameView") ||
            FAILED(walker->GetParentElement(hit.Get(), &region)) ||
            !isPane(region, L"VerticalTabStripRegionView")) return {};

        ComPtr<IUIAutomationElementArray> entries;
        int count = 0;
        if (!inTime() || FAILED(region->FindAll(TreeScope_Descendants, tabItemCondition.Get(), &entries)) ||
            !entries || FAILED(entries->get_Length(&count))) return {};
        if (count > kMaxOverlayTabItems) {
            if (diagnosticLog.load())
                Wh_Log(L"Tab reclick: tab strip too large (%d items)", count);
            return {};
        }
        Element candidate;
        for (int i = 0; i < count; ++i) {
            Element item;
            RECT bounds{};
            BOOL offscreen = TRUE;
            if (!inTime() || FAILED(entries->GetElement(i, &item)) || !item ||
                FAILED(item->get_CurrentIsOffscreen(&offscreen))) return {};
            if (offscreen) continue;
            if (FAILED(item->get_CurrentBoundingRectangle(&bounds))) return {};
            if (point.x < bounds.left || point.x >= bounds.right ||
                point.y < bounds.top || point.y >= bounds.bottom) continue;
            if (candidate) return {};  // overlapping visible candidates: no guess
            candidate = std::move(item);
        }
        if (!candidate || !inTime()) return {};
        // A button inside the tab (mute, close) sits under the same overlay:
        // a click on it is not a re-click of the tab itself.
        ComPtr<IUIAutomationElementArray> buttons;
        int buttonCount = 0;
        if (!inTime() ||
            FAILED(candidate->FindAll(TreeScope_Descendants, buttonCondition.Get(), &buttons)) ||
            !buttons || FAILED(buttons->get_Length(&buttonCount)) || buttonCount > kMaxOverlayTabItems)
            return {};
        for (int i = 0; i < buttonCount; ++i) {
            Element button;
            RECT bounds{};
            BOOL offscreen = TRUE;
            if (!inTime() || FAILED(buttons->GetElement(i, &button)) || !button ||
                FAILED(button->get_CurrentIsOffscreen(&offscreen))) return {};
            if (offscreen) continue;
            if (FAILED(button->get_CurrentBoundingRectangle(&bounds))) return {};
            if (point.x >= bounds.left && point.x < bounds.right &&
                point.y >= bounds.top && point.y < bounds.bottom) return {};
        }
        return StripOf(candidate, root, pid, false, outTab);
    }

    Element Hit(POINT point, const Element& root, DWORD pid, Element* tab, ULONGLONG upTime,
                bool diagnostics = false) const {
        Element hit;
        if (FAILED(automation->ElementFromPoint(point, &hit)) || !hit) return {};
        Element strip = StripOf(hit, root, pid, true, tab, false);
        if (strip) return strip;
        strip = StripByBounds(hit, point, root, pid, tab, upTime);
        if (strip) {
            if (diagnostics) Wh_Log(L"Tab reclick: tab located by bounds under an overlay hit");
            return strip;
        }
        return {};
    }

    // Fills `entries`/`count` with the strip's selection. A single
    // SelectionPattern call replaces enumerating descendants; the property
    // search is only a fallback for providers without that pattern.
    bool CollectSelection(const Element& strip, ComPtr<IUIAutomationElementArray>& entries,
                          int& count) const {
        ComPtr<IUIAutomationSelectionPattern> selection;
        if (SUCCEEDED(strip->GetCurrentPatternAs(UIA_SelectionPatternId, IID_PPV_ARGS(&selection))) &&
            selection && SUCCEEDED(selection->GetCurrentSelection(&entries)) && entries &&
            SUCCEEDED(entries->get_Length(&count))) {
            return true;
        }
        return SUCCEEDED(strip->FindAll(TreeScope_Descendants, selectedItem.Get(), &entries)) &&
               entries && SUCCEEDED(entries->get_Length(&count));
    }

    // The single selected tab of the strip, or null when the selection is
    // missing, ambiguous or not a tab of this strip.
    Element SelectedInStrip(const History& state) const {
        if (!state.strip) return {};
        ComPtr<IUIAutomationElementArray> entries;
        int count = 0;
        if (!CollectSelection(state.strip, entries, count) || count != 1) return {};
        Element active;
        if (FAILED(entries->GetElement(0, &active)) || !active) return {};
        if (!IsOnStrip(active, state.root, state.pid, state.strip)) return {};
        return active;
    }

    // Records a fresh sample. Only a change of the active tab moves `previous`.
    void Observe(History& state, Element active, unsigned epoch) const {
        if (!Same(active, state.current)) {
            state.previous = std::move(state.current);
            state.current = std::move(active);
        }
        state.sampled = true;
        state.sampleEpoch = epoch;
    }

    bool Register(History& state) {
        if (!handler || !state.strip) return false;
        const HRESULT hr = automation->AddAutomationEventHandler(
            UIA_SelectionItem_ElementSelectedEventId, state.strip.Get(),
            TreeScope_Descendants, nullptr, handler);
        state.events = SUCCEEDED(hr);
        Wh_Log(L"Tab reclick: selection events %s (0x%08lX)",
               state.events ? L"registered" : L"unavailable", static_cast<unsigned long>(hr));
        return state.events;
    }

    void Unregister(History& state) {
        if (state.events && state.strip && automation && handler) {
            automation->RemoveAutomationEventHandler(
                UIA_SelectionItem_ElementSelectedEventId, state.strip.Get(), handler);
        }
        state.events = false;
    }

    bool HasEventRegistration() const {
        for (const auto& entry : histories) {
            if (entry.second.events) return true;
        }
        return false;
    }

    // True when `item` is a descendant of the tab strip tracked for `state`.
    bool IsOnStrip(const Element& item, const Element& root, DWORD pid, const Element& strip) const {
        return Same(StripOf(item, root, pid, false), strip);
    }

    enum class NoticeResult { NoMatch, Done, Interrupted };

    // Applies one notice to one window's history. Done covers both "applied"
    // and "input moved on, so the notice is stale": either way this notice is
    // finished and must not be offered to another history.
    NoticeResult ApplyNoticeToHistory(History& state, HWND hwnd, const Notice& notice,
                                      const Click* click) {
        if (!IsWindow(hwnd)) return NoticeResult::NoMatch;  // swept by maintenance later
        const unsigned epoch = WindowEpochOf(hwnd);
        if (!IsOnStrip(notice.item, state.root, state.pid, state.strip)) return NoticeResult::NoMatch;
        if (LeftHeld() || WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0)
            return NoticeResult::Interrupted;
        if (epoch != WindowEpochOf(hwnd)) return NoticeResult::Done;  // new input: stale notice
        const bool beforeGesture = click && hwnd == click->hwnd && epoch &&
                                   epoch == click->windowEpoch && notice.time < click->downTime;
        Observe(state, notice.item, beforeGesture ? epoch - 1 : epoch);
        return NoticeResult::Done;
    }

    // Event-driven updates. The queue is only emptied when its notices can be
    // applied: a notice that arrives while the button is down (or after the
    // click's time budget ran out) is put back for a later drain. `click` is
    // the click being handled, or null for a plain drain: a notice queued
    // before that click's press describes the selection the user saw before
    // clicking, so it counts as a sample taken before the gesture. The clicked
    // window's history is checked first, so a click's own notice does not pay
    // for walking other windows' strips inside the click's time budget.
    void ApplyNotices(const Click* click) {
        if (!handler || LeftHeld()) return;
        std::vector<Notice> notices = handler->TakeAll();
        const auto expired = [&] {
            return LeftHeld() || WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0 ||
                   (click && GetTickCount64() - click->upTime > kClickPolicyMs);
        };
        for (std::size_t i = 0; i < notices.size(); ++i) {
            if (expired()) { handler->Requeue(notices, i); return; }
            int owner = 0;
            if (!notices[i].item || FAILED(notices[i].item->get_CurrentProcessId(&owner))) continue;
            const DWORD ownerPid = static_cast<DWORD>(owner);
            bool done = false, interrupted = false;
            if (click) {
                auto it = histories.find(click->hwnd);
                if (it != histories.end() && it->second.pid == ownerPid) {
                    const NoticeResult r = ApplyNoticeToHistory(it->second, it->first, notices[i], click);
                    if (r == NoticeResult::Interrupted) { interrupted = true; }
                    done = r == NoticeResult::Done;
                }
            }
            for (auto& entry : histories) {
                if (done || interrupted) break;
                if (expired()) { interrupted = true; break; }
                if (click && entry.first == click->hwnd) continue;
                if (entry.second.pid != ownerPid) continue;  // no UIA call for other processes
                const NoticeResult r = ApplyNoticeToHistory(entry.second, entry.first, notices[i], click);
                if (r == NoticeResult::Interrupted) interrupted = true;
                done = r == NoticeResult::Done;
            }
            if (interrupted) { handler->Requeue(notices, i); return; }
        }
    }

    void ProcessNotices() { ApplyNotices(nullptr); }

    bool HasPendingNotices() const { return handler && handler->HasPending(); }

    // Forgets windows that no longer exist so their UIA references and their
    // selection-event registration are released.
    void PruneClosedWindows() {
        for (auto it = histories.begin(); it != histories.end();) {
            if (IsWindow(it->first)) {
                ++it;
            } else {
                Unregister(it->second);
                ForgetWindowEpoch(it->first);
                it = histories.erase(it);
            }
        }
    }

    // Slow safety net for missed events, and the only tracker when events are
    // unavailable. One selection query, not a full descendant enumeration.
    void Reconcile() {
        PruneClosedWindows();
        if (clickQueued.load()) return;  // an in-flight click owns the next state
        HWND hwnd = GetForegroundWindow();
        auto found = histories.find(hwnd);
        if (found == histories.end() || !found->second.sampled ||
            LeftHeld() || HasModifier()) return;
        History& state = found->second;
        const unsigned epoch = WindowEpochOf(hwnd);
        auto active = SelectedInStrip(state);
        if (active && epoch == WindowEpochOf(hwnd) && !LeftHeld() && GetForegroundWindow() == hwnd)
            Observe(state, std::move(active), epoch);
    }

    // A click is handled only promptly, untouched and while its window is still
    // in front; otherwise the user's intent is no longer known.
    bool StillValid(const Click& click) const {
        return WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT &&
               WindowEpochOf(click.hwnd) == click.windowEpoch && !HasModifier() &&
               GetForegroundWindow() == click.hwnd &&
               GetTickCount64() - click.upTime <= kClickPolicyMs;
    }

    // Tab strip and clicked tab of a click that passed the hook's filter.
    Element ResolveClickTarget(const Click& click, DWORD& pid, Element& root,
                               Element& clicked) const {
        pid = BrowserPid(click.hwnd);
        if (!pid || FAILED(automation->ElementFromHandle(click.hwnd, &root)) || !root) return {};
        Element released;
        auto strip = Hit(click.down, root, pid, &clicked, click.upTime, diagnosticLog.load());
        if (!strip) return {};
        if (click.down.x != click.up.x || click.down.y != click.up.y) {
            auto releaseStrip = Hit(click.up, root, pid, &released, click.upTime);
            if (!Same(strip, releaseStrip) || !Same(clicked, released)) return {};
        }
        return strip;
    }

    // Points the history at `strip`, dropping everything when the window's tab
    // strip was rebuilt or replaced.
    void BindStrip(History& state, DWORD pid, const Element& root, const Element& strip,
                   const Element& clicked) {
        const bool changed = state.pid != pid || !Same(state.root, root) || !Same(state.strip, strip);
        if (!changed) return;
        Unregister(state);
        state = {};
        state.pid = pid;
        state.root = root;
        state.strip = strip;
        CONTROLTYPEID tabType = 0, stripType = 0;
        clicked->get_CurrentControlType(&tabType);
        strip->get_CurrentControlType(&stripType);
        Wh_Log(L"Tab reclick: native tab strip found (item=%ld, container=%ld)",
               static_cast<long>(tabType), static_cast<long>(stripType));
        Register(state);
    }

    // Selects the previously active tab, unless the selection moved meanwhile.
    void SelectPrevious(History& state, const Click& click, const Element& clicked,
                        Element& current) const {
        auto item = SelectionItem(state.previous);
        if (!item || !StillValid(click) || !Same(clicked, SelectedInStrip(state)) || !StillValid(click))
            return;
        const HRESULT result = item->Select();
        if (diagnosticLog.load())
            Wh_Log(L"Tab reclick: select returned 0x%08lX", static_cast<unsigned long>(result));
        current = SelectedInStrip(state);
    }

    // Refreshes the recorded tab of a window whose click was not on a tab
    // (page, toolbar, strip margin, close button). The click may still have
    // changed the tabs - the "+" button opens and selects one - and it also
    // made the last sample stale, so take a fresh one right away.
    void Resample(const Click& click) {
        auto found = histories.find(click.hwnd);
        if (found == histories.end() || !found->second.strip) return;
        History& state = found->second;
        const unsigned epoch = WindowEpochOf(click.hwnd);
        auto active = SelectedInStrip(state);
        if (active && epoch == WindowEpochOf(click.hwnd) && StillValid(click))
            Observe(state, std::move(active), epoch);
    }

    // Learns from a click: learns the strip on first sight, then either records
    // the newly active tab or, for a re-click of the active tab, selects the
    // tab that was active before it.
    void Process(const Click& click) {
        // Selection changes raised before this click (a keyboard switch, or a
        // click that activated an inactive window) are applied first, so the
        // re-click compares against the tab the user actually sees.
        ApplyNotices(&click);
        if (!StillValid(click)) {
            if (diagnosticLog.load())
                Wh_Log(L"Tab reclick: click dropped (stale, modifier or window changed) activated=%d",
                   click.activated);
            return;
        }
        DWORD pid = 0;
        Element root, clicked;
        auto strip = ResolveClickTarget(click, pid, root, clicked);
        if (!strip) {
            if (diagnosticLog.load())
                Wh_Log(L"Tab reclick: click not on a tab (hwnd=%p, activated=%d)",
                   reinterpret_cast<void*>(click.hwnd), click.activated);
            Resample(click);
            return;
        }

        History& state = histories[click.hwnd];
        BindStrip(state, pid, root, strip, clicked);

        auto current = SelectedInStrip(state);
        if (!StillValid(click)) return;
        if (!current) {
            // An unreadable selection (none, or several tabs selected) says
            // nothing about which tab is active: keep the recorded tabs and
            // only mark the sample invalid so the next click samples again.
            if (diagnosticLog.load()) Wh_Log(L"Tab reclick: no unambiguous selected tab in container");
            state.sampled = false;
            return;
        }

        // A click on an inactive window only activates it: it records the tab
        // it selected, but never counts as a re-click.
        const bool sampledBefore =
            SampledBeforeGesture(state.sampled, state.sampleEpoch, click.windowEpoch);
        const bool sameCurrent = Same(clicked, state.current);
        const bool sameSelected = Same(clicked, current);
        const bool reclick = !click.activated && sampledBefore && sameCurrent && sameSelected;
        if (diagnosticLog.load())
            Wh_Log(L"Tab reclick: click hwnd=%p activated=%d sampled=%d sampledBefore=%d "
               L"sameCurrent=%d sameSelected=%d hasPrevious=%d reclick=%d",
               reinterpret_cast<void*>(click.hwnd), click.activated, state.sampled, sampledBefore,
               sameCurrent, sameSelected, state.previous ? 1 : 0, reclick);
        if (reclick && state.previous) {
            if (IsOnStrip(state.previous, root, pid, strip)) {
                SelectPrevious(state, click, clicked, current);
            } else {
                // Drop a reference to a closed or recreated tab so it cannot
                // block future switches.
                state.previous.Reset();
            }
        }
        if (!StillValid(click)) return;
        if (!current) {
            // Select() ran but the new selection could not be read back (none
            // or several tabs selected): keep the recorded tabs and only mark
            // the sample invalid, exactly as when the pre-click read failed.
            state.sampled = false;
            return;
        }
        Observe(state, std::move(current), click.windowEpoch);
    }
};

// ---------------------------------------------------------------------------
// Worker thread
// ---------------------------------------------------------------------------

// Owns the Tracker. All UI Automation calls happen here, never in the hook.
DWORD WINAPI WorkerMain(void*) {
    // The host process may not be DPI aware: pointer coordinates and UIA
    // bounds must be physical pixels, so this thread opts into Per-Monitor v2.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(com)) {
        Wh_Log(L"Tab reclick: COM initialization failed: 0x%08lX", static_cast<unsigned long>(com));
        return 0;
    }
    {
        // Scoped so the tracker and its COM objects are released on this
        // thread, before CoUninitialize().
        Tracker tracker;
        bool ready = false;
        for (DWORD attempt = 1; attempt <= kInitRetries && !ready; ++attempt) {
            if (attempt > 1 && WaitForSingleObject(stopEvent, kInitRetryMs) != WAIT_TIMEOUT) break;
            ready = tracker.Initialize(noticeEvent);
            if (!ready)
                Wh_Log(L"Tab reclick: UI Automation initialization failed (attempt %lu)", attempt);
        }
        if (!ready) {
            Wh_Log(L"Tab reclick: UI Automation unavailable");
        } else {
            const HANDLE events[] = {stopEvent, clickEvent, noticeEvent};
            unsigned lastProcessed = 0;
            ULONGLONG lastReconcile = GetTickCount64();
            ULONGLONG lastMaintenance = GetTickCount64();
            for (;;) {
                const DWORD wait =
                    WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, kReconcileMs);
                HealLeftHeld();
                if (wait == WAIT_OBJECT_0 + kClickWaitIndex) {
                    Click click;
                    if (!PopPendingClick(click)) continue;
                    if (click.sequence == lastProcessed) continue;
                    lastProcessed = click.sequence;
                    // Let the browser process its original button-up first.
                    if (WaitForSingleObject(stopEvent, kSettleAfterClickMs) != WAIT_TIMEOUT) break;
                    tracker.Process(click);
                } else if (wait == WAIT_OBJECT_0 + kNoticeWaitIndex) {
                    tracker.ProcessNotices();
                    lastReconcile = GetTickCount64();
                } else if (wait == WAIT_TIMEOUT) {
                    if (clickQueued.load()) continue;
                    const ULONGLONG now = GetTickCount64();
                    // Closed windows are swept on their own timer: a steady
                    // stream of notices must not postpone it.
                    if (now - lastMaintenance >= kMaintenanceMs) {
                        tracker.PruneClosedWindows();
                        lastMaintenance = now;
                    }
                    // Notices requeued while the button was down wait here.
                    if (tracker.HasPendingNotices()) {
                        tracker.ProcessNotices();
                        lastReconcile = now;
                        continue;
                    }
                    // Never sample over an in-flight click: its state must only
                    // be decided by Process.
                    const DWORD interval =
                        tracker.HasEventRegistration() ? kReconcileWithEventsMs : kReconcileMs;
                    if (now - lastReconcile >= interval) {
                        tracker.Reconcile();
                        lastReconcile = GetTickCount64();
                    }
                } else {
                    break;
                }
            }
        }
    }
    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Mod entry points
// ---------------------------------------------------------------------------

// Waits for a thread before the mod is unloaded: any thread still running mod
// code after unload would crash the host process.
// Give a stuck UI Automation call a bounded wait so unloading never blocks
// forever; the thread closes its handles and is abandoned if it is slow.
void JoinThread(HANDLE& thread) {
    if (!thread) return;
    if (WaitForSingleObject(thread, kThreadStopMs) == WAIT_TIMEOUT)
        Wh_Log(L"Tab reclick: thread is slow to stop; exiting without waiting");
    CloseHandle(thread);
    thread = nullptr;
}

void Stop() {
    if (stopEvent) SetEvent(stopEvent);
    JoinThread(hookThread);
    JoinThread(workerThread);
    for (HANDLE* handle : {&clickEvent, &noticeEvent, &stopEvent}) {
        if (*handle) CloseHandle(*handle);
        *handle = nullptr;
    }
}
}  // namespace

BOOL WhTool_ModInit() {
    allowInjectedClicks.store(Wh_GetIntSetting(L"AllowInjectedClicks") != 0);
    diagnosticLog.store(Wh_GetIntSetting(L"DiagnosticLogging") != 0);
    leftPressedAt.store(0);
    ResetPendingClicks();
    gesture = {};
    ResetWindowEpochs();
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    clickEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    noticeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!stopEvent || !clickEvent || !noticeEvent) {
        Stop();
        return FALSE;
    }
    hookThread = CreateThread(nullptr, 0, HookMain, nullptr, 0, nullptr);
    if (!hookThread) {
        Stop();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() { Stop(); }

void WhTool_ModSettingsChanged() {
    allowInjectedClicks.store(Wh_GetIntSetting(L"AllowInjectedClicks") != 0);
    diagnosticLog.store(Wh_GetIntSetting(L"DiagnosticLogging") != 0);
}

// Windhawk calls the standard callbacks in explorer.exe. The handler bodies
// keep their WhTool_* names, so the unit tests and these callbacks stay the same.
BOOL Wh_ModInit() { return WhTool_ModInit(); }
void Wh_ModSettingsChanged() { WhTool_ModSettingsChanged(); }
void Wh_ModUninit() { WhTool_ModUninit(); }
