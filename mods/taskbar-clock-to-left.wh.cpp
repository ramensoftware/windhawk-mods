// ==WindhawkMod==
// @id              taskbar-clock-to-left
// @name            Taskbar Clock to Left
// @description     Move the native Windows 11 clock/notification button to a separate tray on the left
// @version         2.3.21
// @author          pleromyst
// @github          https://github.com/pleromyst
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Clock to Left

This mod creates a dedicated clock tray on the left side of the taskbar and
moves the native Windows 11 clock button into it.
The original button, text, calendar and notification interactions are preserved.

The mod moves the clock when Windows shows only the primary taskbar. When a
secondary taskbar is present, all clocks stay in their native positions.

- Follows the native system tray background, border and spacing. Asymmetric
  decoration faces the left screen edge; the clock text is never mirrored.
- Supports native trays that use a `Grid` or a horizontal `StackPanel` and
  preserves the clock button's own margins.
- Uses the measured positions of Start, search, Task View, Widgets, apps and
  other taskbar buttons to avoid overlap. This includes a Start button fixed
  to the left by another mod.
- Automatically reserves space for the clock when apps crowd a centered,
  full-width taskbar. Windows can shrink app buttons or move them to overflow.
  If the layout cannot be verified, the clock can still return to the right.
- Supports one/two text lines. Three or more lines and content exceeding the
  taskbar window fall back; clipping caused only by a short theme box is allowed.
- Measures nested text formatting and keeps the left tray through brief text
  rebuilds. Measurements unavailable for 500 ms fall back to the native position.
- Enabling the mod starts placement; disabling it restores the native clock.
- After a safety fallback, retries when available space, clock size, or the
  layout changes. If the clock itself was too narrow after layout, the next
  attempt waits for a change to the clock controls or the inputs used to size
  them. Unchanged time ticks do not rescan taskbar items or move the clock.

Inspired by [Taskbar Clock Customization](https://windhawk.net/mods/taskbar-clock-customization)
by [m417z](https://github.com/m417z).

![Taskbar Clock to Left](https://i.imgur.com/Wew0LZh.png)
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <optional>
#include <string_view>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
// The taskbar uses WinUI 2 controls on top of system XAML.
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

constexpr double kLayoutTolerance = 0.5;
constexpr double kTaskbarLayoutGap = 4.0;
constexpr float kNativeClockMeasureLimit = 10000.0f;

enum class SystemButtonKind { None, Start, Search, TaskView, Widgets };

struct HorizontalBounds {
    double left;
    double right;
};

struct SystemButtonLayout {
    uintptr_t identity;
    SystemButtonKind kind;
    bool visible;
    bool fixed;
    HorizontalBounds bounds;
    double marginLeft;
    double outerWidth{};
    double contentWidth{};
    double marginRight{};
};

struct FlowElementLayout {
    uintptr_t identity;
    HorizontalBounds bounds;
    winrt::hstring observedClass;
    std::optional<HorizontalBounds> slot;
};

struct TaskbarElementSample {
    uintptr_t repeaterIdentity{};
    Controls::Grid root{nullptr};
    std::vector<FrameworkElement> elements;
};

struct LeftHostLayoutSnapshot {
    uintptr_t repeaterIdentity;
    double contentLeft;
    double contentWidth;
    double rootWidth;
    double offset;
    bool centered{};
    double rightBoundary{};
    double repeaterDesiredWidth{};
    std::vector<SystemButtonLayout> buttons;
    std::vector<FlowElementLayout> flowElements;
};

// BEGIN CLOCK TRAY
// Cleanup retains unfinished restoration and rejects callbacks from old work.
enum class ClockTrayState {
    Disabled,
    AwaitingLayout,
    NativeWaiting,
    Placing,
    Stable,
    Restoring,
};

enum class ClockTrayReason {
    None,
    NoSpace,
    TooTall,
    TooManyLines,
    UnknownMetrics,
    TargetOwned,
    UnsupportedLayout,
    UnsupportedAppearance,
    ElementReplaced,
    UserDisabled,
};

PCWSTR ClockTrayStateName(ClockTrayState state) {
    switch (state) {
        case ClockTrayState::Disabled:
            return L"disabled";
        case ClockTrayState::AwaitingLayout:
            return L"awaiting-layout";
        case ClockTrayState::NativeWaiting:
            return L"native-waiting";
        case ClockTrayState::Placing:
            return L"placing";
        case ClockTrayState::Stable:
            return L"stable";
        case ClockTrayState::Restoring:
            return L"restoring";
    }
    return L"unknown";
}

PCWSTR ClockTrayReasonName(ClockTrayReason reason) {
    switch (reason) {
        case ClockTrayReason::None:
            return L"none";
        case ClockTrayReason::NoSpace:
            return L"no-space";
        case ClockTrayReason::TooTall:
            return L"too-tall";
        case ClockTrayReason::TooManyLines:
            return L"too-many-lines";
        case ClockTrayReason::UnknownMetrics:
            return L"unknown-metrics";
        case ClockTrayReason::TargetOwned:
            return L"target-owned";
        case ClockTrayReason::UnsupportedLayout:
            return L"unsupported-layout";
        case ClockTrayReason::UnsupportedAppearance:
            return L"unsupported-appearance";
        case ClockTrayReason::ElementReplaced:
            return L"element-replaced";
        case ClockTrayReason::UserDisabled:
            return L"user-disabled";
    }
    return L"unknown";
}

struct ClockTrayRetryKey {
    std::vector<double> sizeInputs;
    std::array<uintptr_t, 2> clockElements;
    std::vector<double> values;
    std::vector<uintptr_t> identities;
    bool operator==(const ClockTrayRetryKey&) const = default;
};

struct ClockTrayRuntime {
    ClockTrayState state{ClockTrayState::Disabled};
    ClockTrayReason reason{ClockTrayReason::None};
    // Bumped whenever queued work must be discarded: reload, unload, or an
    // element replacement seen by the dispatcher.
    uint64_t generation{1};
    // Compare only inputs sampled in the native position. Our own migration
    // changes the tray extent and must not count as newly available space.
    std::optional<ClockTrayRetryKey> lastNativeAttempt;
    bool lastAttemptTooNarrow{};
    unsigned startupChecks{};
    winrt::weak_ref<FrameworkElement> clock;
};

ClockTrayRuntime g_clockTray;

void SetClockTrayResult(ClockTrayState state, ClockTrayReason reason) {
    if (g_clockTray.state == state && g_clockTray.reason == reason) {
        return;
    }
    g_clockTray.state = state;
    g_clockTray.reason = reason;
    Wh_Log(L"[clock-tray] state=%s reason=%s generation=%llu",
           ClockTrayStateName(state), ClockTrayReasonName(reason),
           static_cast<unsigned long long>(g_clockTray.generation));
}

void InvalidateClockTrayWork(ClockTrayReason reason, ClockTrayState state) {
    g_clockTray.generation++;
    g_clockTray.clock = {};
    g_clockTray.reason = reason;
    g_clockTray.state = state;
}

// Owns the clock's temporary host and the state needed to restore it.
struct ClockTrayAppearanceHook {
    winrt::weak_ref<DependencyObject> owner;
    DependencyProperty property{nullptr};
    int64_t token{};
};

struct ClockTrayMetrics {
    double requiredWidth{};
    double requiredHeight{};
    unsigned lines{}; // Three means three or more, including clipped lines.
    double nativeChromeWidth{};
};

struct ClockTrayChromeHook {
    winrt::weak_ref<FrameworkElement> owner;
    winrt::event_token token{};
};

struct ClockTrayPlan {
    ClockTrayReason reason{ClockTrayReason::None};
    double layoutLeft{};
    double visualShift{};
    double hostLeft{};
    double hostWidth{};
    HorizontalBounds visible{};
};

struct TaskbarLoad {
    int items{}, apps{};
    bool operator==(const TaskbarLoad&) const = default;
};

TaskbarLoad ReadTaskbarLoad(int items, const LeftHostLayoutSnapshot& s) {
    int apps = 0;
    for (const auto& item : s.flowElements) {
        if (item.observedClass == L"Taskbar.TaskListButton") ++apps;
    }
    return {items, apps};
}

struct AnchorSample {
    double left, protect, width, scale;
    void* layout;
    uintptr_t repeater;
    unsigned attempt;
    std::vector<SystemButtonLayout> buttons;
    TaskbarLoad load;
};

struct ClockTrayLayoutStamp {
    uintptr_t repeater{};
    uintptr_t source{};
    int count{};
    bool centered{};
    double nativeExtentWidth{};
    std::array<double, 9> geometry{};
    std::vector<std::array<double, 3>> obstacleGeometry;
    std::vector<uintptr_t> textInlines;
    std::vector<winrt::hstring> inlineText;
    bool operator==(const ClockTrayLayoutStamp&) const = default;
};

struct ClockTrayPlacement {
    bool placed{};
    bool restoring{};
    winrt::weak_ref<FrameworkElement> clock;
    // Hold the native element only while it is between parents.
    FrameworkElement detachedClock{nullptr};
    winrt::weak_ref<Controls::Grid> root;
    winrt::weak_ref<Controls::Panel> originalParent;
    uint32_t originalIndex{};
    int originalColumn{};
    int originalColumnSpan{1};
    int originalRow{};
    int originalRowSpan{1};
    HorizontalAlignment originalHorizontalAlignment{};
    VerticalAlignment originalVerticalAlignment{};
    VerticalAlignment appliedVerticalAlignment{VerticalAlignment::Stretch};
    uint32_t changedProperties{};
    uint32_t unsetProperties{};
    Controls::Grid host{nullptr};
    Controls::Border decoration{nullptr};
    std::optional<winrt::event_token> clockSizeToken;
    winrt::weak_ref<FrameworkElement> clockSizeOwner;
    winrt::weak_ref<Controls::Panel> appearanceSource;
    std::vector<ClockTrayAppearanceHook> appearanceHooks;
    std::vector<ClockTrayAppearanceHook> metricHooks;
    std::vector<ClockTrayAppearanceHook> textHooks;
    std::vector<ClockTrayChromeHook> chromeHooks;
    DispatcherTimer chromeRefreshTimer{nullptr};
    std::optional<winrt::event_token> chromeRefreshToken;
    std::vector<Documents::Inline> inlineOwners;
    std::optional<winrt::event_token> metricLayoutToken;
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater> layoutRepeater;
    winrt::weak_ref<winrt::Microsoft::UI::Xaml::Controls::ItemsSourceView> layoutItems;
    std::optional<winrt::event_token> itemsChangedToken;
    std::optional<winrt::event_token> elementPreparedToken;
    std::optional<winrt::event_token> elementClearingToken;
    std::optional<ClockTrayLayoutStamp> layoutStamp;
    std::optional<bool> displaySupported;
    bool layoutTrackingDirty{};
    bool textTrackingDirty{};
    bool geometryDirty{};
    bool metricsDirty{};
    winrt::weak_ref<Controls::StackPanel> textStack;
    std::vector<winrt::weak_ref<FrameworkElement>> obstacleButtons;
    std::optional<ClockTrayMetrics> observedMetrics;
    ClockTrayMetrics metrics;
    ClockTrayPlan plan;
    Controls::ColumnDefinition nativeColumn{nullptr};
    uint64_t arrangeWaitStart{};
    uint64_t nativeSettleUntil{};
    std::optional<uint64_t> metricsWaitStart;
    DispatcherTimer arrangeDeadline{nullptr};
    unsigned anchorAttempt{}, anchorRetries{};
    std::optional<winrt::event_token> arrangeDeadlineToken;
    std::optional<winrt::event_token> clockLoadedToken;
};

// Destroy the owning record explicitly on the taskbar thread after cleanup.
[[clang::no_destroy]] std::optional<ClockTrayPlacement> g_clockTrayPlacement;
bool g_clockTrayWorkActive{};
std::atomic<bool> g_clockTrayCleanupPending{};
// Access the reservation only on the clock UI thread. Hold the layout
// interface while limiting it so its address cannot be reused by a replacement.
struct ClockReservation {
    winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides owner{nullptr};
    winrt::weak_ref<FrameworkElement> repeater;
    std::vector<SystemButtonLayout> buttons;
    uint64_t generation{};
    double width{}, protect{}, scale{};
    int sourceCount{};
    void* base{};
    bool pending{}, arranged{}, invalid{}, verified{};
    PCWSTR sampling{};
    uint64_t started{};
    std::optional<uint64_t> safeSince;
    bool releasing{}, naturalMeasured{};
    double naturalDesired{};
    bool previewVisible{}, previewBlocked{};
    unsigned releaseRetries{}, verifyRetries{};
    bool enterRechecked{};
    uintptr_t startId{};
    bool startReported{};
    TaskbarLoad lastRecheck;
};
ClockReservation g_reserve;
bool g_trialSpent;
TaskbarLoad g_trialLoad;
bool g_visibilityRetryUsed;
bool g_releaseRecovery;
std::atomic<bool> g_measureReady;

void ReleaseMeasure(PCWSTR why) noexcept {
    if (!g_reserve.owner) return;
    auto old = std::move(g_reserve);
    g_reserve = {};
    Wh_Log(L"[reserve] release reason=%s limit=%.2f", why, old.width - old.protect);
    try {
        if (auto rep = old.repeater.get(); rep && rep.IsLoaded()) rep.InvalidateMeasure();
    } catch (...) {
        Wh_Log(L"[reserve] release invalidate failed hr=%08X", winrt::to_hresult());
    }
}


struct ClockTrayWorkScope {
    bool previous{g_clockTrayWorkActive};
    ClockTrayWorkScope() { g_clockTrayWorkActive = true; }
    ~ClockTrayWorkScope() { g_clockTrayWorkActive = previous; }
};

// Defined with the layout code below; declared here for the dispatcher.
bool TryAttachClockTray(FrameworkElement clock, const AnchorSample* anchor = nullptr);
void UpdateClockTrayPlacement();
void RestoreClockTray(ClockTrayReason reason);
void EnsureClockTrayRetry(FrameworkElement clock);
void ProcessClockTrayChanges(uint64_t generation);
bool ClearClockTrayMetricHooks(bool rebind = false);
bool ClockTrayWorkIsCurrent(uint64_t generation);

HWND FindExplorerTaskbarByClass(PCWSTR className) {
    for (HWND window = nullptr;
         (window = FindWindowExW(nullptr, window, className, nullptr));) {
        DWORD processId = 0;
        if (GetWindowThreadProcessId(window, &processId) &&
            processId == GetCurrentProcessId()) {
            return window;
        }
    }
    return nullptr;
}

bool ClockTrayDisplayIsSupported() {
    return FindExplorerTaskbarByClass(L"Shell_TrayWnd") &&
           !FindExplorerTaskbarByClass(L"Shell_SecondaryTrayWnd");
}

void ResetClockTrayForSession() {
    g_clockTray.startupChecks = 0;
    g_trialSpent = g_releaseRecovery = false;
    g_clockTray.clock = {};
    g_clockTray.lastNativeAttempt.reset();
    g_clockTray.generation++;
    if (g_clockTrayCleanupPending) {
        SetClockTrayResult(ClockTrayState::Restoring,
                           ClockTrayReason::ElementReplaced);
        Wh_Log(L"[clock-tray] pending cleanup retained at session start");
        return;
    }
    g_clockTrayPlacement.emplace();
    g_clockTray.reason = ClockTrayReason::None;
    g_clockTray.state = ClockTrayState::AwaitingLayout;
}

// Keep the dedicated host. Only the matching native measure pass may be limited.
void QueueClockTrayUpdate(FrameworkElement clock) {
    if (!clock || g_clockTrayWorkActive ||
        !ClockTrayWorkIsCurrent(g_clockTray.generation)) {
        return;
    }
    if (g_clockTrayCleanupPending && g_clockTrayPlacement->clock.get() != clock) {
        RestoreClockTray(ClockTrayReason::ElementReplaced);
        if (!g_clockTrayPlacement->placed && !g_clockTrayPlacement->detachedClock &&
            !g_clockTrayPlacement->changedProperties && ClearClockTrayMetricHooks()) {
            *g_clockTrayPlacement = {};
            g_clockTrayCleanupPending = false;
        }
        if (g_clockTrayCleanupPending) return;
        g_clockTray.lastNativeAttempt.reset();
    }
    if (!ClockTrayDisplayIsSupported()) {
        ReleaseMeasure(L"unsupported-display");
        if (g_clockTrayPlacement->placed) RestoreClockTray(ClockTrayReason::UnsupportedLayout);
        if (!g_clockTrayCleanupPending) EnsureClockTrayRetry(clock);
        return;
    }
    if (g_clockTrayPlacement->placed) {
        g_clockTrayPlacement->metricsDirty = true;
        g_clockTrayPlacement->layoutTrackingDirty = true;
        return;
    }
    if (g_clockTrayPlacement->clock.get() == clock &&
        g_clockTrayPlacement->metricLayoutToken) {
        g_clockTrayPlacement->geometryDirty = true;
        g_clockTrayPlacement->metricsDirty = true;
        g_clockTrayPlacement->layoutTrackingDirty = true;
        return;
    }
    if (g_clockTrayCleanupPending) return;
    g_clockTray.clock = clock;
    if (g_clockTray.state == ClockTrayState::Disabled) {
        SetClockTrayResult(ClockTrayState::AwaitingLayout, ClockTrayReason::None);
    }
    if (!TryAttachClockTray(clock)) EnsureClockTrayRetry(clock);
}
// END CLOCK TRAY (P2 dispatch)

std::atomic<bool> g_callbacksEnabled;
std::atomic<bool> g_systemTrayHooked;
std::atomic<bool> g_taskbarViewHooked;
std::atomic<bool> g_systemTrayHookAttempted;
std::atomic<bool> g_taskbarViewHookAttempted;
std::atomic<DWORD> g_clockThreadId;

bool ClockTrayWorkIsCurrent(uint64_t generation) {
    return g_callbacksEnabled &&
           g_clockThreadId == GetCurrentThreadId() &&
           generation == g_clockTray.generation && g_clockTrayPlacement.has_value() &&
           g_clockTray.state != ClockTrayState::Restoring;
}

template <typename Callback>
void ApplyClockTrayStep(uint64_t generation, Callback&& callback) {
    if (!ClockTrayWorkIsCurrent(generation)) {
        throw winrt::hresult_error(E_ABORT);
    }
    callback();
    if (!ClockTrayWorkIsCurrent(generation)) {
        throw winrt::hresult_error(E_ABORT);
    }
}

template <typename T>
uint32_t ClockTrayUnsetProperty(FrameworkElement clock,
                               DependencyProperty property, uint32_t bit) {
    auto local = clock.ReadLocalValue(property);
    bool unset = local == DependencyProperty::UnsetValue();
    if (clock.GetBindingExpression(property) ||
        (!unset && !local.try_as<winrt::Windows::Foundation::IReference<T>>())) {
        throw winrt::hresult_error(E_NOTIMPL);
    }
    return unset ? bit : 0;
}

template <typename T>
void SetClockTrayProperty(FrameworkElement clock, DependencyProperty property,
                         T value, uint32_t bit, uint64_t generation) {
    auto parent = Media::VisualTreeHelper::GetParent(clock);
    if ((parent && parent != g_clockTrayPlacement->decoration) ||
        (!parent && g_clockTrayPlacement->detachedClock != clock)) {
        throw winrt::hresult_error(E_ABORT);
    }
    // Recheck binding ownership, but retain the pre-detach local-value snapshot.
    ClockTrayUnsetProperty<T>(clock, property, bit);
    g_clockTrayPlacement->changedProperties |= bit;
    ApplyClockTrayStep(generation, [&] {
        clock.SetValue(property, winrt::box_value(value));
    });
}

template <typename T>
void RestoreClockTrayProperty(FrameworkElement clock, Controls::Panel parent,
                             DependencyProperty property, T original,
                             T applied, uint32_t bit) {
    if (!(g_clockTrayPlacement->changedProperties & bit)) return;
    if (Media::VisualTreeHelper::GetParent(clock) != parent) {
        throw winrt::hresult_error(E_ABORT);
    }
    auto local = clock.ReadLocalValue(property);
    auto value = local.try_as<winrt::Windows::Foundation::IReference<T>>();
    // A binding, cleared local value or a different value belongs to its writer.
    if (!clock.GetBindingExpression(property) && value &&
        value.Value() == applied) {
        if (g_clockTrayPlacement->unsetProperties & bit) {
            clock.ClearValue(property);
        } else {
            clock.SetValue(property, winrt::box_value(original));
        }
    }
    g_clockTrayPlacement->changedProperties &= ~bit;
}
std::atomic<int> g_lastTaskbarCenteredAlignment{-1};
std::atomic_flag g_hookSetupInProgress = ATOMIC_FLAG_INIT;

// BEGIN ALIGNMENT REGISTRY WATCH
// Observe setting changes without polling. Only the taskbar-thread callback
// below can update the alignment cache and invoke the existing placement code.
struct AlignmentRegistryWatch {
    HKEY key{};
    HANDLE event{};
    PTP_WAIT wait{};
    SRWLOCK lock = SRWLOCK_INIT;
    bool stopping = true;
};
AlignmentRegistryWatch g_alignmentRegistryWatch;
std::atomic<bool> g_alignmentRegistryWatchActive;

constexpr wchar_t kAlignmentWatchKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";

void ApplyRegistryAlignmentSynchronously();

bool RegistryAlignmentNeedsUpdate() {
    DWORD value = MAXDWORD;
    DWORD size = sizeof(value);
    LSTATUS status = RegGetValueW(
        g_alignmentRegistryWatch.key, nullptr, L"TaskbarAl",
        RRF_RT_REG_DWORD, nullptr, &value, &size);
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"[alignment-watch] setting read failed: %ld", status);
        return false;
    }
    // Other values under Explorer\Advanced can change when Settings opens.
    // Ignore them: neither placement work nor normal logging is needed.
    int cached = g_lastTaskbarCenteredAlignment;
    return cached != (value != 0 ? 1 : 0);
}

void CALLBACK AlignmentRegistryWatchCallback(PTP_CALLBACK_INSTANCE,
                                             void*,
                                             PTP_WAIT wait,
                                             TP_WAIT_RESULT) {
    auto& watch = g_alignmentRegistryWatch;
    AcquireSRWLockExclusive(&watch.lock);
    if (watch.stopping) {
        ReleaseSRWLockExclusive(&watch.lock);
        return;
    }

    // Keep collecting registry changes while the taskbar handles this one.
    LSTATUS status = RegNotifyChangeKeyValue(
        watch.key, FALSE,
        REG_NOTIFY_CHANGE_LAST_SET | REG_NOTIFY_THREAD_AGNOSTIC,
        watch.event, TRUE);
    bool needsUpdate = RegistryAlignmentNeedsUpdate();
    ReleaseSRWLockExclusive(&watch.lock);

    // Never hold the watch lock across a synchronous call into the UI thread.
    if (needsUpdate && g_callbacksEnabled) {
        ApplyRegistryAlignmentSynchronously();
    }

    AcquireSRWLockExclusive(&watch.lock);
    if (status != ERROR_SUCCESS) {
        g_alignmentRegistryWatchActive = false;
        Wh_Log(L"[alignment-watch] re-arm failed: %ld; using old trigger",
               status);
    } else if (!watch.stopping) {
        // Re-arm the threadpool wait only after the UI call finishes. Rapid
        // changes coalesce instead of running concurrent placement callbacks.
        SetThreadpoolWait(wait, watch.event, nullptr);
    }
    ReleaseSRWLockExclusive(&watch.lock);
}

void StopAlignmentRegistryWatch() {
    auto& watch = g_alignmentRegistryWatch;
    AcquireSRWLockExclusive(&watch.lock);
    watch.stopping = true;
    if (watch.wait) {
        SetThreadpoolWait(watch.wait, nullptr, nullptr);
    }
    ReleaseSRWLockExclusive(&watch.lock);

    if (watch.wait) {
        // Drain before XAML cleanup or DLL unload, with no lock held.
        WaitForThreadpoolWaitCallbacks(watch.wait, TRUE);
        CloseThreadpoolWait(watch.wait);
        watch.wait = nullptr;
    }
    g_alignmentRegistryWatchActive = false;
    if (watch.key) {
        RegCloseKey(watch.key);
        watch.key = nullptr;
    }
    if (watch.event) {
        CloseHandle(watch.event);
        watch.event = nullptr;
    }
}

void StartAlignmentRegistryWatch() {
    auto& watch = g_alignmentRegistryWatch;
    if (watch.wait) {
        return;
    }

    LSTATUS status = RegOpenKeyExW(HKEY_CURRENT_USER, kAlignmentWatchKey, 0,
                                  KEY_QUERY_VALUE | KEY_NOTIFY, &watch.key);
    if (status == ERROR_SUCCESS) {
        watch.event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!watch.event) {
            status = GetLastError();
        }
    }
    if (status == ERROR_SUCCESS) {
        watch.wait = CreateThreadpoolWait(AlignmentRegistryWatchCallback,
                                          nullptr, nullptr);
        if (!watch.wait) {
            status = GetLastError();
        }
    }
    if (status == ERROR_SUCCESS) {
        status = RegNotifyChangeKeyValue(
            watch.key, FALSE,
            REG_NOTIFY_CHANGE_LAST_SET | REG_NOTIFY_THREAD_AGNOSTIC,
            watch.event, TRUE);
    }
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"[alignment-watch] start failed: %ld; using old trigger",
               status);
        StopAlignmentRegistryWatch();
        return;
    }

    g_alignmentRegistryWatchActive = true;
    // The existing initialization has finished before this watch starts.
    // Catch an alignment change that may have happened during initialization.
    if (RegistryAlignmentNeedsUpdate() && g_callbacksEnabled) {
        ApplyRegistryAlignmentSynchronously();
    }
    AcquireSRWLockExclusive(&watch.lock);
    watch.stopping = false;
    SetThreadpoolWait(watch.wait, watch.event, nullptr);
    ReleaseSRWLockExclusive(&watch.lock);
}
// END ALIGNMENT REGISTRY WATCH

using DateTimeIconContent_OnApplyTemplate_t = void(WINAPI*)(void* pThis);
DateTimeIconContent_OnApplyTemplate_t DateTimeIconContent_OnApplyTemplate_Original;

using BadgeIconContent_get_ViewModel_t =
    HRESULT(WINAPI*)(LPVOID pThis, LPVOID pArgs);
BadgeIconContent_get_ViewModel_t BadgeIconContent_get_ViewModel_Original;

using TaskbarFrame_get_Alignment_t = HRESULT(WINAPI*)(void* pThis,
                                                      int* alignment);
TaskbarFrame_get_Alignment_t TaskbarFrame_get_Alignment_Original;

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;

std::vector<HWND> FindExplorerTaskbarWindows();
HWND FindExplorerTaskbarWindow();
void QueueKnownClockPlacementUpdate();

using RunFromWindowThreadProc = void (*)(void* parameter);

bool RunFromWindowThread(HWND window,
                         RunFromWindowThreadProc procedure,
                         void* parameter,
                         DWORD expectedThreadId = 0) {
    static const UINT message = RegisterWindowMessage(
        L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RunParameters {
        RunFromWindowThreadProc procedure;
        void* parameter;
        bool executed;
    };

    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId || (expectedThreadId && threadId != expectedThreadId)) {
        return false;
    }

    if (threadId == GetCurrentThreadId()) {
        procedure(parameter);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                const auto* messageData =
                    reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (messageData->message == message) {
                    auto* runParameters =
                        reinterpret_cast<RunParameters*>(messageData->lParam);
                    runParameters->procedure(runParameters->parameter);
                    runParameters->executed = true;
                }
            }

            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    RunParameters runParameters{procedure, parameter, false};
    // The parameters and callback both live in this mod. A timeout could let
    // this function return while the target thread is still entering the hook,
    // leaving it with dangling stack and code pointers during mod unloading.
    // Wait synchronously until the taskbar thread has finished the callback.
    SendMessage(window, message, 0,
                reinterpret_cast<LPARAM>(&runParameters));
    UnhookWindowsHookEx(hook);

    return runParameters.executed;
}

FrameworkElement FindAncestor(FrameworkElement element,
                              PCWSTR className,
                              PCWSTR name) {
    for (auto current = element; current;
         current = Media::VisualTreeHelper::GetParent(current)
                       .try_as<FrameworkElement>()) {
        if ((!*name || current.Name() == name) &&
            winrt::get_class_name(current) == className) {
            return current;
        }
    }

    return nullptr;
}

FrameworkElement FindDescendantByName(FrameworkElement element,
                                      PCWSTR name) {
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }

        if (child.Name() == name) {
            return child;
        }

        if (auto result = FindDescendantByName(child, name)) {
            return result;
        }
    }

    return nullptr;
}

bool ReadTaskbarUsesCenteredAlignment() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValue(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
            L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS) {
        return true;
    }

    return value != 0;
}

bool TaskbarUsesCenteredAlignment() {
    int alignment = g_lastTaskbarCenteredAlignment;
    return alignment >= 0 ? alignment != 0
                          : ReadTaskbarUsesCenteredAlignment();
}

bool IsValidHorizontalBounds(HorizontalBounds bounds) {
    return std::isfinite(bounds.left) && std::isfinite(bounds.right) &&
           bounds.left < bounds.right;
}

bool IntersectsViewport(HorizontalBounds bounds, HorizontalBounds viewport) {
    return IsValidHorizontalBounds(bounds) &&
           IsValidHorizontalBounds(viewport) &&
           bounds.left < viewport.right && viewport.left < bounds.right;
}

SystemButtonKind IdentifySystemButton(FrameworkElement element) {
    if (!element) {
        return SystemButtonKind::None;
    }
    auto className = winrt::get_class_name(element);
    if (className == L"Taskbar.ExperienceToggleButton") {
        auto id = Automation::AutomationProperties::GetAutomationId(element);
        if (id == L"StartButton") {
            return SystemButtonKind::Start;
        }
        if (id == L"TaskViewButton") {
            return SystemButtonKind::TaskView;
        }
    } else if (className == L"Taskbar.AugmentedEntryPointButton" &&
               element.Name() == L"AugmentedEntryPointButton") {
        return SystemButtonKind::Widgets;
    } else if (className == L"Taskbar.TaskbarExtensionElement" &&
               Media::VisualTreeHelper::GetChildrenCount(element) == 1) {
        // Only the search-icon template confirmed by the supplied logs.
        auto presenter = Media::VisualTreeHelper::GetChild(element, 0)
                             .try_as<FrameworkElement>();
        if (presenter && winrt::get_class_name(presenter) ==
                             L"Windows.UI.Xaml.Controls.ContentPresenter" &&
            Media::VisualTreeHelper::GetChildrenCount(presenter) == 1) {
            auto content = Media::VisualTreeHelper::GetChild(presenter, 0);
            if (winrt::get_class_name(content) ==
                L"SearchUx.SearchUI.SearchButtonControl") {
                return SystemButtonKind::Search;
            }
        }
    }
    return SystemButtonKind::None;
}

bool IsTaskbarRepeater(FrameworkElement repeater, Controls::Grid root) {
    if (!repeater || repeater.Name() != L"TaskbarFrameRepeater" ||
        winrt::get_class_name(repeater) !=
            L"Microsoft.UI.Xaml.Controls.ItemsRepeater") {
        return false;
    }
    // Template wrappers can change without changing the app row's identity.
    // Its owner and the shared taskbar root must still match exactly.
    auto frame = FindAncestor(repeater, L"Taskbar.TaskbarFrame", L"TaskbarFrame");
    return root && frame &&
           (Media::VisualTreeHelper::GetParent(frame) == root ||
            (root.Name() == L"RootGrid" &&
             Media::VisualTreeHelper::GetParent(repeater) == root &&
             Media::VisualTreeHelper::GetParent(root) == frame));
}

FrameworkElement FindDirectChildByName(FrameworkElement parent, PCWSTR name) {
    if (parent) {
        int count = Media::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < count; i++) {
            auto child = Media::VisualTreeHelper::GetChild(parent, i)
                             .try_as<FrameworkElement>();
            if (child && child.Name() == name) {
                return child;
            }
        }
    }
    return nullptr;
}

FrameworkElement FindTaskbarTemplateElement(FrameworkElement parent, PCWSTR name) {
    FrameworkElement result{nullptr};
    int remaining = 64;
    // Bound discovery to the owner's template. Never enumerate app items or
    // button contents, and reject ambiguous or incomplete searches.
    auto visit = [&](auto&& self, FrameworkElement element, int depth) -> bool {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        if (count && depth == 0) return false;
        for (int i = 0; i < count; i++) {
            if (--remaining < 0) return false;
            auto child = Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>();
            if (!child) continue;
            if (child.Name() == name) {
                if (result) return false;
                result = child;
            } else if (winrt::get_class_name(child) != L"Microsoft.UI.Xaml.Controls.ItemsRepeater" &&
                       !child.try_as<Controls::Primitives::ButtonBase>()) {
                if (!self(self, child, depth - 1)) return false;
            }
        }
        return true;
    };
    return parent && visit(visit, parent, 8) ? result : nullptr;
}

FrameworkElement FindTaskbarRepeater(Controls::Grid root) {
    // New templates put the tray in the repeater and use the frame's own grid.
    if (root && root.Name() == L"RootGrid") {
        auto repeater = FindDirectChildByName(root, L"TaskbarFrameRepeater");
        if (IsTaskbarRepeater(repeater, root)) return repeater;
    }
    auto frame = FindDirectChildByName(root, L"TaskbarFrame");
    auto grid = FindDirectChildByName(frame, L"RootGrid").try_as<Controls::Grid>();
    auto repeater = FindDirectChildByName(grid, L"TaskbarFrameRepeater");
    if (IsTaskbarRepeater(repeater, root)) return repeater;

    repeater = FindTaskbarTemplateElement(frame, L"TaskbarFrameRepeater");
    return IsTaskbarRepeater(repeater, root) ? repeater : nullptr;
}

Controls::Grid GetNativeTrayRoot(FrameworkElement frame) {
    if (!frame || winrt::get_class_name(frame) != L"SystemTray.SystemTrayFrame") {
        return nullptr;
    }
    auto parent = Media::VisualTreeHelper::GetParent(frame);
    if (auto root = parent.try_as<Controls::Grid>()) return root;
    // Recognize the observed tray wrappers before checking their owner.
    if (!parent || winrt::get_class_name(parent) !=
                       L"Windows.UI.Xaml.Controls.ContentPresenter") return nullptr;
    parent = Media::VisualTreeHelper::GetParent(parent);
    if (!parent || winrt::get_class_name(parent) !=
                       L"Taskbar.TaskbarExtensionElement") return nullptr;
    parent = Media::VisualTreeHelper::GetParent(parent);
    if (auto root = parent.try_as<Controls::Grid>()) return root;
    auto repeater = parent.try_as<FrameworkElement>();
    auto root = parent
        ? Media::VisualTreeHelper::GetParent(parent).try_as<Controls::Grid>() : nullptr;
    return root && root.Name() == L"RootGrid" && IsTaskbarRepeater(repeater, root)
        ? root : nullptr;
}

FrameworkElement FindNativeTrayFrame(Controls::Grid root) {
    if (!root) return nullptr;
    FrameworkElement container = root;
    if (root.Name() == L"RootGrid") {
        auto repeater = FindTaskbarRepeater(root);
        if (repeater && Media::VisualTreeHelper::GetParent(repeater) == root) {
            container = repeater;
        }
    }
    FrameworkElement result{nullptr};
    int count = Media::VisualTreeHelper::GetChildrenCount(container);
    for (int i = 0; i < count; i++) {
        auto element = Media::VisualTreeHelper::GetChild(container, i).try_as<FrameworkElement>();
        if (element && winrt::get_class_name(element) == L"Taskbar.TaskbarExtensionElement") {
            if (Media::VisualTreeHelper::GetChildrenCount(element) != 1) continue;
            element = Media::VisualTreeHelper::GetChild(element, 0).try_as<FrameworkElement>();
            if (!element || winrt::get_class_name(element) !=
                                L"Windows.UI.Xaml.Controls.ContentPresenter" ||
                Media::VisualTreeHelper::GetChildrenCount(element) != 1) continue;
            element = Media::VisualTreeHelper::GetChild(element, 0).try_as<FrameworkElement>();
        }
        if (GetNativeTrayRoot(element) == root) {
            if (result) return nullptr;
            result = element;
        }
    }
    return result;
}

std::optional<std::vector<FrameworkElement>> GetRealizedTaskbarElements(
    FrameworkElement element) {
    std::vector<FrameworkElement> elements;
    auto repeater =
        element.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        return std::nullopt;
    }
    auto source = repeater.ItemsSourceView();
    if (!source) {
        return std::nullopt;
    }
    int count = source.Count();
    for (int i = 0; i < count; i++) {
        auto child = repeater.TryGetElement(i).try_as<FrameworkElement>();
        if (child) {
            elements.push_back(child);
        }
    }
    if (elements.empty()) {
        return std::nullopt;
    }
    return elements;
}

std::optional<TaskbarElementSample> CollectTaskbarElements(
    Controls::Grid root, FrameworkElement repeater) {
    if (!root || !repeater || !IsTaskbarRepeater(repeater, root)) {
        return std::nullopt;
    }
    TaskbarElementSample sample;
    sample.repeaterIdentity =
        reinterpret_cast<uintptr_t>(winrt::get_abi(repeater));
    sample.root = root;
    auto elements = GetRealizedTaskbarElements(repeater);
    if (!elements) {
        return std::nullopt;
    }
    sample.elements = std::move(*elements);
    return sample;
}

bool HasLayoutOnlyTransform(FrameworkElement element, FrameworkElement parent) {
    auto transform = element.TransformToVisual(parent);
    auto origin = transform.TransformPoint({0, 0});
    auto xAxis = transform.TransformPoint({1, 0});
    auto yAxis = transform.TransformPoint({0, 1});
    auto offset = element.ActualOffset();
    return std::isfinite(origin.X) && std::isfinite(origin.Y) &&
           std::isfinite(offset.x) && std::isfinite(offset.y) &&
           std::isfinite(xAxis.X) && std::isfinite(xAxis.Y) &&
           std::isfinite(yAxis.X) && std::isfinite(yAxis.Y) &&
           std::abs(origin.X - offset.x) <= kLayoutTolerance &&
           std::abs(origin.Y - offset.y) <= kLayoutTolerance &&
           std::abs(xAxis.X - origin.X - 1) <= 0.0001 &&
           std::abs(xAxis.Y - origin.Y) <= 0.0001 &&
           std::abs(yAxis.X - origin.X) <= 0.0001 &&
           std::abs(yAxis.Y - origin.Y - 1) <= 0.0001;
}

std::optional<HorizontalBounds> TryGetLayoutBounds(
    FrameworkElement element, Controls::Grid root, double width) {
    if (!element || !root || !element.IsLoaded() || !root.XamlRoot() ||
        element.XamlRoot() != root.XamlRoot() ||
        element.Visibility() != Visibility::Visible ||
        !std::isfinite(width) || width <= 0 ||
        !std::isfinite(element.ActualHeight()) || element.ActualHeight() <= 0) {
        return std::nullopt;
    }
    auto parent = Media::VisualTreeHelper::GetParent(element)
                      .try_as<FrameworkElement>();
    // Reject ancestor render/composition transforms, including translations.
    // The element's own Dock transform is deliberately excluded below.
    auto ancestor = parent;
    while (ancestor && ancestor != root) {
        if (!ancestor.IsLoaded() ||
            ancestor.Visibility() != Visibility::Visible) {
            return std::nullopt;
        }
        auto next = Media::VisualTreeHelper::GetParent(ancestor)
                        .try_as<FrameworkElement>();
        if (!next) {
            return std::nullopt;
        }
        if (!HasLayoutOnlyTransform(ancestor, next)) {
            return std::nullopt;
        }
        ancestor = next;
    }
    if (ancestor != root || root.Visibility() != Visibility::Visible) {
        return std::nullopt;
    }
    auto origin = parent.TransformToVisual(root).TransformPoint({0, 0});
    auto offset = element.ActualOffset();
    if (!std::isfinite(offset.x) || !std::isfinite(offset.y)) {
        return std::nullopt;
    }
    HorizontalBounds bounds{origin.X + offset.x, origin.X + offset.x + width};
    return IsValidHorizontalBounds(bounds) ? std::optional{bounds}
                                           : std::nullopt;
}

std::optional<HorizontalBounds> TryGetRepeaterChildBounds(
    FrameworkElement child, FrameworkElement repeater, Controls::Grid root,
    std::optional<double> repeaterOriginX, double width) {
    if (!child || !root || !child.IsLoaded() || !root.XamlRoot() ||
        child.XamlRoot() != root.XamlRoot() ||
        child.Visibility() != Visibility::Visible ||
        !std::isfinite(width) || width <= 0 ||
        !std::isfinite(child.ActualHeight()) || child.ActualHeight() <= 0) {
        return std::nullopt;
    }
    if (Media::VisualTreeHelper::GetParent(child) != repeater) {
        return TryGetLayoutBounds(child, root, width);
    }
    if (!repeaterOriginX) return std::nullopt;
    auto offset = child.ActualOffset();
    if (!std::isfinite(offset.x) || !std::isfinite(offset.y)) {
        return std::nullopt;
    }
    // As in the full path, ignore the child's own Dock transform.
    HorizontalBounds bounds{*repeaterOriginX + offset.x,
                            *repeaterOriginX + offset.x + width};
    return IsValidHorizontalBounds(bounds) ? std::optional{bounds}
                                           : std::nullopt;
}

std::optional<double> IdentifyFixedSystemPrefix(
    std::vector<SystemButtonLayout>& buttons, double origin) {
    // The known Start-left implementation arranges a cluster in this order.
    // Match that arrangement, not a screen-half heuristic or negative Margin
    // alone. An unpinned preceding button stops the cluster.
    double right = origin;
    bool hasPrefix = false;
    bool pinned = true;
    for (auto& button : buttons) {
        button.fixed = false;
    }
    for (auto kind : {SystemButtonKind::Start, SystemButtonKind::Search,
                      SystemButtonKind::TaskView}) {
        for (auto& button : buttons) {
            if (button.kind != kind || !button.visible) {
                continue;
            }
            button.fixed = pinned &&
                std::abs(button.bounds.left - right) <= kLayoutTolerance;
            pinned = button.fixed;
            if (button.fixed) {
                right = button.bounds.right;
                hasPrefix = true;
            }
        }
        if (kind == SystemButtonKind::Start && !hasPrefix) {
            pinned = false;
        }
    }
    for (auto& button : buttons) {
        if (button.kind == SystemButtonKind::Widgets && button.visible) {
            // Native Widgets is left-arranged at its local left Margin. The
            // Start-left mod changes that Margin to place it after its cluster.
            button.fixed = std::abs(button.bounds.left -
                origin - button.marginLeft) <= kLayoutTolerance;
            if (button.fixed) {
                right = std::max(right, button.bounds.right);
                hasPrefix = true;
            }
        }
    }
    return hasPrefix ? std::optional{right} : std::nullopt;
}

std::optional<LeftHostLayoutSnapshot> ReadLeftHostLayout(
    Controls::Grid root, FrameworkElement repeater,
    const TaskbarElementSample& sample) {
    if (!IsTaskbarRepeater(repeater, root) || !root.IsLoaded() ||
        !std::isfinite(root.ActualWidth()) || root.ActualWidth() <= 0) {
        return std::nullopt;
    }
    auto repeaterBounds = TryGetLayoutBounds(repeater, root,
                                             repeater.ActualWidth());
    if (!repeaterBounds) {
        return std::nullopt;
    }
    if (sample.repeaterIdentity !=
            reinterpret_cast<uintptr_t>(winrt::get_abi(repeater)) ||
        winrt::get_abi(sample.root) != winrt::get_abi(root)) {
        return std::nullopt;
    }
    LeftHostLayoutSnapshot snapshot{
        .repeaterIdentity = reinterpret_cast<uintptr_t>(winrt::get_abi(repeater)),
        .contentLeft = repeaterBounds->left,
        .contentWidth = repeaterBounds->right - repeaterBounds->left,
        .rootWidth = root.ActualWidth(),
        .centered = TaskbarUsesCenteredAlignment(),
        .repeaterDesiredWidth = repeater.DesiredSize().Width,
    };
    {
        auto tray = FindNativeTrayFrame(root);
        auto bounds = tray ? TryGetLayoutBounds(tray, root, tray.ActualWidth())
                           : std::nullopt;
        if (!bounds) {
            return std::nullopt;
        }
    }
    // The repeater bounds already validated its parent-to-root chain. Validate
    // the repeater's own hop once; reuse this origin only in this read-only pass.
    std::optional<double> repeaterOriginX;
    auto repeaterParent = Media::VisualTreeHelper::GetParent(repeater)
                              .try_as<FrameworkElement>();
    if (repeaterParent && HasLayoutOnlyTransform(repeater, repeaterParent)) {
        repeaterOriginX = repeater.TransformToVisual(root).TransformPoint({0, 0}).X;
    }
    for (auto child : sample.elements) {
        auto identity = reinterpret_cast<uintptr_t>(winrt::get_abi(child));
        auto kind = IdentifySystemButton(child);
        if (kind == SystemButtonKind::None) continue;
        SystemButtonLayout button{identity, kind,
                                 child.Visibility() == Visibility::Visible,
                                 false, {}, child.Margin().Left};
        button.marginRight = child.Margin().Right;
        if (button.visible) {
            double width = child.ActualWidth();
            button.outerWidth = width;
            if (kind == SystemButtonKind::Widgets) {
                auto panel = FindDirectChildByName(
                    child, L"ExperienceToggleButtonRootPanel");
                if (panel && winrt::get_class_name(panel) ==
                                 L"Taskbar.TaskListButtonPanel" &&
                    panel.IsLoaded() && panel.Visibility() == Visibility::Visible) {
                    auto x = panel.ActualOffset().x;
                    auto panelWidth = panel.ActualWidth();
                    if (std::isfinite(x) && x >= 0 &&
                        std::isfinite(panelWidth) && panelWidth > 0) {
                        // ActualWidth excludes the panel's trailing Margin.
                        // Keep its local left offset, without its Dock transform.
                        width = x + panelWidth;
                    }
                }
            } else if (
                Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
                auto content = Media::VisualTreeHelper::GetChild(child, 0)
                                   .try_as<FrameworkElement>();
                if (content) {
                    width = content.DesiredSize().Width;
                }
            }
            button.contentWidth = width;
            auto bounds = TryGetRepeaterChildBounds(
                child, repeater, root, repeaterOriginX, width);
            if (!bounds || !std::isfinite(button.marginLeft)) {
                return std::nullopt;
            }
            button.bounds = *bounds;
            button.visible = IntersectsViewport(*bounds, {0, snapshot.rootWidth});
        }
        snapshot.buttons.push_back(button);
    }
    auto prefixRight = IdentifyFixedSystemPrefix(snapshot.buttons, snapshot.contentLeft);
    snapshot.offset = prefixRight ? *prefixRight + kTaskbarLayoutGap : snapshot.contentLeft;
    if (!std::isfinite(snapshot.offset)) return std::nullopt;
    return snapshot;
}

// BEGIN CLOCK TRAY LAYOUT (P2)
//
// The independent clock host never moves individual application buttons.
// The experimental cap applies only to a matching centered layout.
// R02: the clock belongs at the screen's left edge unless a real left-pinned
// system-button cluster sits there. A centered dock/pill carries the same
// buttons too, but its left edge is not the screen edge, so anchoring inside
// the pill would land on top of the app row for no reason.
constexpr double kTrayScreenEdgeInset = 12.0;

void IdentifyTrayAnchorButtons(std::vector<SystemButtonLayout>& buttons, double screenLeft) {
    double origin = screenLeft;
    for (const auto& button : buttons) {
        if (button.visible && button.kind == SystemButtonKind::Start &&
            button.bounds.left >= screenLeft - kLayoutTolerance &&
            button.bounds.left <= screenLeft + kTrayScreenEdgeInset) {
            origin = button.bounds.left;
        }
    }
    IdentifyFixedSystemPrefix(buttons, origin);
    for (auto& button : buttons) {
        if (button.kind == SystemButtonKind::Widgets) {
            button.fixed = button.visible && std::abs(button.bounds.left -
                screenLeft - button.marginLeft) <= kLayoutTolerance;
        }
    }
}

double ResolveClockTrayOffset(const LeftHostLayoutSnapshot& layout,
                              double screenLeft) {
    auto buttons = layout.buttons;
    IdentifyTrayAnchorButtons(buttons, screenLeft);
    std::optional<double> right;
    for (const auto& button : buttons) {
        if (!button.visible || !button.fixed) continue;
        double edge = button.bounds.right;
        // Include the current visible extent of the fixed button, not just
        // its layout cell (themes may expand the button outside that cell).
        for (const auto& item : layout.flowElements) {
            if (item.identity == button.identity) edge = std::max(edge, item.bounds.right);
        }
        right = right ? std::max(*right, edge) : edge;
    }
    return right ? *right + kTaskbarLayoutGap : screenLeft;
}

ClockTrayReason CheckClockTrayHorizontalBounds(
    const LeftHostLayoutSnapshot& layout, double screenLeft,
    const HorizontalBounds& bounds) {
    if (!IsValidHorizontalBounds(bounds) ||
        !std::isfinite(screenLeft) || !std::isfinite(layout.rightBoundary)) {
        return ClockTrayReason::UnsupportedLayout;
    }
    if (bounds.left < screenLeft - kLayoutTolerance ||
        bounds.right + kTaskbarLayoutGap > layout.rightBoundary + kLayoutTolerance) {
        return ClockTrayReason::NoSpace;
    }
    for (const auto& item : layout.flowElements) {
        if (!IsValidHorizontalBounds(item.bounds)) return ClockTrayReason::UnsupportedLayout;
        if (bounds.left < item.bounds.right + kTaskbarLayoutGap - kLayoutTolerance &&
            item.bounds.left < bounds.right + kTaskbarLayoutGap - kLayoutTolerance) {
            return ClockTrayReason::NoSpace;
        }
    }
    return ClockTrayReason::None;
}

ClockTrayPlan ComputeClockTrayPlan(const LeftHostLayoutSnapshot& layout,
                                  double screenLeft, double width,
                                  Thickness margin, Thickness border,
                                  Thickness padding, Thickness clockMargin) {
    ClockTrayPlan plan;
    auto valid = [](Thickness value, bool nonnegative) {
        for (double part : {value.Left, value.Top, value.Right, value.Bottom}) {
            if (!std::isfinite(part) || (nonnegative && part < 0)) return false;
        }
        return true;
    };
    if (!std::isfinite(width) || width <= 0 || !valid(margin, false) ||
        !valid(clockMargin, false) || !valid(border, true) || !valid(padding, true)) {
        plan.reason = ClockTrayReason::UnsupportedAppearance;
        return plan;
    }
    double clockLeft = border.Left + padding.Left + clockMargin.Left;
    double boxWidth = clockLeft + width + clockMargin.Right + padding.Right + border.Right;
    // A negative button margin can extend the clock past its decoration.
    double visibleLeft = std::min(0.0, clockLeft);
    double visibleRight = std::max(boxWidth, clockLeft + width);
    plan.layoutLeft = ResolveClockTrayOffset(layout, screenLeft);
    plan.visualShift = std::max(0.0, -margin.Left - visibleLeft);
    plan.hostLeft = plan.layoutLeft + plan.visualShift;
    plan.hostWidth = boxWidth + margin.Left + margin.Right;
    plan.visible = {plan.hostLeft + margin.Left + visibleLeft,
                    plan.hostLeft + margin.Left + visibleRight};
    if (boxWidth <= 0 || !std::isfinite(plan.hostWidth) || plan.hostWidth <= 0 ||
        !std::isfinite(plan.hostLeft)) {
        plan.reason = ClockTrayReason::UnsupportedAppearance;
    } else {
        plan.reason = CheckClockTrayHorizontalBounds(layout, screenLeft, plan.visible);
    }
    return plan;
}

ClockTrayReason CheckClockTrayActualBounds(const LeftHostLayoutSnapshot& layout,
                                         double screenLeft, const ClockTrayPlan& plan,
                                         HorizontalBounds actual) {
    auto reason = CheckClockTrayHorizontalBounds(layout, screenLeft, actual);
    if (reason != ClockTrayReason::None) return reason;
    return std::abs(actual.left - plan.visible.left) > kLayoutTolerance ||
           std::abs(actual.right - plan.visible.right) > kLayoutTolerance
               ? ClockTrayReason::UnsupportedLayout : ClockTrayReason::None;
}

double ReadClockTrayNativeExtentWidth(Controls::Panel parent,
                                     Controls::ColumnDefinition column, int index) {
    if (!parent || !parent.IsLoaded()) throw winrt::hresult_error(E_PENDING);
    double width;
    if (auto grid = parent.try_as<Controls::Grid>()) {
        uint32_t currentIndex = 0;
        if (!column || !grid.ColumnDefinitions().IndexOf(column, currentIndex) ||
            static_cast<int>(currentIndex) != index) throw winrt::hresult_error(E_FAIL);
        width = column.ActualWidth();
    } else {
        auto stack = parent.try_as<Controls::StackPanel>();
        if (!stack || column || stack.Orientation() != Controls::Orientation::Horizontal) {
            throw winrt::hresult_error(E_NOTIMPL);
        }
        width = stack.ActualWidth();
    }
    if (!std::isfinite(width) || width < 0) throw winrt::hresult_error(E_PENDING);
    return width;
}

// A zero-width extension can still host a button that draws outside its slot.
// Accept only an empty visual tree of measured, zero-width layout containers.
bool IsEmptyTaskbarExtension(FrameworkElement element, const XamlRoot& root, unsigned depth = 0) {
    if (!root || !element || depth > 8) return false;
    if (element.Visibility() == Visibility::Collapsed) return depth != 0;
    if (element.ActualWidth() != 0 || !element.IsLoaded() || element.XamlRoot() != root ||
        element.RenderSize().Width != 0 || element.DesiredSize().Width != 0) return false;
    const double height = element.ActualHeight();
    if (!std::isfinite(height) || height < 0 || (!depth && height == 0)) return false;

    auto type = winrt::get_class_name(element);
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    if (!depth) {
        if (type != L"Taskbar.TaskbarExtensionElement") return false;
    } else if (type == L"Windows.UI.Xaml.Controls.ContentPresenter") {
        if (!count && element.as<Controls::ContentPresenter>().Content()) return false;
    } else if (type != L"Windows.UI.Xaml.Controls.Grid" &&
               type != L"Windows.UI.Xaml.Controls.StackPanel" &&
               type != L"Windows.UI.Xaml.Controls.Border" &&
               type != L"Windows.UI.Xaml.Controls.Canvas") {
        return false;
    }

    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!IsEmptyTaskbarExtension(child, root, depth + 1)) return false;
    }
    return true;
}

std::optional<HorizontalBounds> ReadClockTrayVisualBounds(
    FrameworkElement element, Controls::Grid root) {
    if (!element || !element.IsLoaded() || element.Visibility() != Visibility::Visible ||
        !root.XamlRoot() || element.XamlRoot() != root.XamlRoot() ||
        element.ActualWidth() <= 0 || element.ActualHeight() <= 0) return std::nullopt;
    auto bounds = element.TransformToVisual(root).TransformBounds(
        {0, 0, static_cast<float>(element.ActualWidth()), static_cast<float>(element.ActualHeight())});
    HorizontalBounds horizontal{bounds.X, bounds.X + bounds.Width};
    return IsValidHorizontalBounds(horizontal) ? std::optional{horizontal} : std::nullopt;
}

struct ClockTrayLayout {
    LeftHostLayoutSnapshot snapshot;
    double screenLeft{};
    void* probeLayout{};
    double probeScale{};
};

// The cap is relative to the unmodified full-width slot, never the last
// DesiredSize. The native layout still accounts for the right tray itself.
double LimitMeasure(double input, double originalWidth, double protect) {
    if (!std::isfinite(input) || !std::isfinite(originalWidth) || !std::isfinite(protect) ||
        input <= 0 || protect <= 0 || protect >= originalWidth ||
        std::abs(input - originalWidth) > kLayoutTolerance) return input;
    return std::min(input, originalWidth - protect);
}

bool CanLimitLayout(const ClockTrayLayout& layout) {
    const auto& s = layout.snapshot;
    return layout.probeLayout && s.centered && std::abs(layout.screenLeft) <= kLayoutTolerance &&
           std::abs(s.contentLeft) <= kLayoutTolerance &&
           std::abs(s.contentWidth - s.rootWidth) <= kLayoutTolerance;
}

// IdentifySystemButton already checked AutomationId == StartButton. Task View
// has the same XAML class, so match the exact child in this layout snapshot.
struct FlowStart {
    uintptr_t identity{};
    HorizontalBounds slot{}, visual{};
};

FlowStart ReadFlowStart(const LeftHostLayoutSnapshot& s) {
    const SystemButtonLayout* start = nullptr;
    for (const auto& b : s.buttons) {
        if (!b.visible || b.kind != SystemButtonKind::Start) continue;
        if (start || b.fixed || b.marginLeft < -kLayoutTolerance ||
            !(b.marginRight >= -kLayoutTolerance)) return {};
        start = &b;
    }
    if (!start) return {};
    for (const auto& item : s.flowElements) {
        if (item.identity == start->identity &&
            item.observedClass == L"Taskbar.ExperienceToggleButton")
            return {start->identity, start->bounds, item.bounds};
    }
    return {};
}

bool CanReserveForCollision(const ClockTrayLayout& layout, const ClockTrayPlan& plan,
                            uintptr_t startId = 0, bool diagnose = false) {
    const auto& s = layout.snapshot;
    auto v = plan.visible;
    if (plan.reason != ClockTrayReason::NoSpace || !CanLimitLayout(layout) ||
        v.left < layout.screenLeft - kLayoutTolerance ||
        v.right + kTaskbarLayoutGap >= s.rightBoundary) {
        if (diagnose) Wh_Log(L"[reserve] collision outside usable area left=%.2f right=%.2f",
                             layout.screenLeft, s.rightBoundary);
        return false;
    }
    if (startId && ReadFlowStart(s).identity != startId) return false;
    bool hit = false, hasApp = false;
    for (const auto& item : s.flowElements) {
        const bool app = item.observedClass == L"Taskbar.TaskListButton";
        hasApp |= app;
        if (v.left < item.bounds.right + kTaskbarLayoutGap - kLayoutTolerance &&
            item.bounds.left < v.right + kTaskbarLayoutGap - kLayoutTolerance) {
            if (!app && (!startId || item.identity != startId)) {
                if (diagnose) Wh_Log(L"[reserve] obstacle class=%s bounds=%.2f..%.2f",
                                     item.observedClass.c_str(), item.bounds.left, item.bounds.right);
                return false;
            }
            hit = true;
        }
    }
    if (diagnose && (!hit || !hasApp)) Wh_Log(L"[reserve] collision hit=%d apps=%d", hit, hasApp);
    return hit && hasApp;
}

bool FixedButtonsUnchanged(const std::vector<SystemButtonLayout>& before,
                           const std::vector<SystemButtonLayout>& after) {
    auto pinned = [](const auto& b) { return b.fixed && b.visible; };
    if (std::count_if(before.begin(), before.end(), pinned) !=
        std::count_if(after.begin(), after.end(), pinned)) return false;
    for (const auto& b : before) {
        if (pinned(b) && std::none_of(after.begin(), after.end(), [&](const auto& now) {
                return pinned(now) && b.identity == now.identity && b.kind == now.kind &&
                    std::abs(now.bounds.left - b.bounds.left) <= kLayoutTolerance &&
                    std::abs(now.bounds.right - b.bounds.right) <= kLayoutTolerance;
            })) return false;
    }
    return true;
}

Controls::Panel FindNativeTrayPanel(Controls::Grid root);

std::optional<ClockTrayLayout> ReadClockTrayLayout(Controls::Grid root,
                                                FrameworkElement repeater) {
    auto reject = [](PCWSTR stage) -> std::optional<ClockTrayLayout> {
        Wh_Log(L"[clock-tray] layout unavailable stage=%s", stage);
        return std::nullopt;
    };
    if (root) {
        for (const auto& group : VisualStateManager::GetVisualStateGroups(root)) {
            auto state = group.CurrentState();
            if (group.Name() == L"DockingStates" && state &&
                (state.Name() == L"DockedLeft" || state.Name() == L"DockedRight")) {
                return reject(L"vertical-taskbar");
            }
        }
    }
    auto sample = CollectTaskbarElements(root, repeater);
    if (!sample) return reject(L"repeater-sample");
    auto layout = ReadLeftHostLayout(root, repeater, *sample);
    if (!layout) return reject(L"layout");
    auto content = root.XamlRoot().Content();
    auto transform = root.TransformToVisual(content);
    auto origin = transform.TransformPoint({0, 0});
    auto xAxis = transform.TransformPoint({1, 0});
    auto yAxis = transform.TransformPoint({0, 1});
    auto size = root.XamlRoot().Size();
    if (!std::isfinite(origin.X) || !std::isfinite(origin.Y) ||
        !std::isfinite(xAxis.X) || !std::isfinite(xAxis.Y) ||
        !std::isfinite(yAxis.X) || !std::isfinite(yAxis.Y) ||
        std::abs(xAxis.X - origin.X - 1) > 0.0001 || std::abs(xAxis.Y - origin.Y) > 0.0001 ||
        std::abs(yAxis.X - origin.X) > 0.0001 || std::abs(yAxis.Y - origin.Y - 1) > 0.0001 ||
        !std::isfinite(size.Width) || size.Width <= 0) return reject(L"root-transform-or-size");
    double screenLeft = -origin.X;
    double screenRight = size.Width - origin.X;
    // The native root must cover the taskbar window. Do not pretend an
    // off-root child is visible through a theme's narrowed/clipped root.
    if (!std::isfinite(screenRight) || screenLeft < -kLayoutTolerance ||
        screenRight > root.ActualWidth() + kLayoutTolerance || root.Clip()) {
        Wh_Log(L"[clock-tray] root bounds origin=%.3f width=%.3f screen=%.3f..%.3f clip=%d",
               origin.X, root.ActualWidth(), screenLeft, screenRight, root.Clip() ? 1 : 0);
        return reject(L"root-coverage");
    }
    layout->rightBoundary = screenRight;
    auto tray = FindNativeTrayFrame(root);
    auto trayBounds = ReadClockTrayVisualBounds(tray, root);
    if (!trayBounds) return reject(L"native-tray-bounds");
    layout->rightBoundary = std::min(layout->rightBoundary, trayBounds->left);
    if (auto panel = FindNativeTrayPanel(root)) {
        auto panelBounds = ReadClockTrayVisualBounds(panel, root);
        if (!panelBounds) return reject(L"native-panel-bounds");
        layout->rightBoundary = std::min(layout->rightBoundary, panelBounds->left);
    }
    // Check every realized visible button, including unknown/new button types.
    // Unknown items are obstacles, never assumed to be movable system buttons.
    // A failed measurement is not an empty slot.
    for (const auto& child : sample->elements) {
        if (child.Visibility() != Visibility::Visible) continue;
        auto bounds = ReadClockTrayVisualBounds(child, root);
        if (!bounds) {
            if (IsEmptyTaskbarExtension(child, root.XamlRoot())) {
                static std::atomic_flag logged = ATOMIC_FLAG_INIT;
                if (!logged.test_and_set()) Wh_Log(L"[clock-tray] skipped empty zero-width extension");
                continue;
            }
            Wh_Log(L"[clock-tray] visible item unavailable class=%s name=%s loaded=%d size=%.3fx%.3f",
                   winrt::get_class_name(child).c_str(), child.Name().c_str(), child.IsLoaded() ? 1 : 0,
                   child.ActualWidth(), child.ActualHeight());
            return reject(L"visible-item-bounds");
        }
        if (bounds->right > screenLeft && bounds->left < screenRight) {
            layout->flowElements.push_back({reinterpret_cast<uintptr_t>(winrt::get_abi(child)), *bounds});
            try {
                layout->flowElements.back().observedClass = winrt::get_class_name(child);
                if ((g_reserve.sampling || g_reserve.releasing) &&
                    layout->flowElements.back().observedClass == L"Taskbar.TaskListButton") {
                    layout->flowElements.back().slot = TryGetRepeaterChildBounds(
                        child, repeater, root, layout->contentLeft, child.ActualWidth());
                }
            } catch (...) {
                // Unidentified items remain obstacles.
            }
        }
    }
    ClockTrayLayout result{*layout, screenLeft};
    // Verify the same screen-relative prefix that determines the clock offset.
    IdentifyTrayAnchorButtons(result.snapshot.buttons, screenLeft);
    try {
        namespace mux = winrt::Microsoft::UI::Xaml::Controls;
        result.probeScale = root.XamlRoot().RasterizationScale();
        auto native = repeater.as<mux::ItemsRepeater>().Layout();
        if (native) {
            result.probeLayout = winrt::get_abi(native.try_as<mux::IVirtualizingLayoutOverrides>());
        }
    } catch (...) {
        // Missing diagnostics must not reject a valid layout.
    }
    return result;
}

Controls::Panel FindNativeTrayPanel(Controls::Grid root) {
    auto frame = FindNativeTrayFrame(root);
    if (auto grid = FindDirectChildByName(frame, L"SystemTrayFrameGrid")) {
        if (auto panel = grid.try_as<Controls::Panel>()) return panel;
    }
    return frame.try_as<Controls::Panel>();
}

// Snapshot of the appearance values the native tray actually exposes. Themes
// differ, so nothing is assumed: whatever cannot be read stays at its default.
struct TrayAppearance {
    Media::Brush background{nullptr};
    Media::Brush borderBrush{nullptr};
    CornerRadius cornerRadius{};
    Thickness borderThickness{};
    Thickness margin{};
    Thickness padding{};
    bool hasCornerRadius{};
    bool hasBorder{};
    bool hasMargin{};
    bool hasPadding{};
};

TrayAppearance ReadNativeTrayAppearance(Controls::Panel panel) {
    TrayAppearance appearance{};
    if (!panel) {
        return appearance;
    }
    appearance.background = panel.Background();
    // The native visual box is (cell + Margin - BorderThickness). Themes use
    // both signs of Margin, so mirroring only the border is not enough.
    appearance.margin = panel.Margin();
    appearance.hasMargin = true;
    if (auto grid = panel.try_as<Controls::Grid>()) {
        appearance.cornerRadius = grid.CornerRadius();
        appearance.borderThickness = grid.BorderThickness();
        appearance.borderBrush = grid.BorderBrush();
        appearance.padding = grid.Padding();
        appearance.hasCornerRadius = true;
        appearance.hasBorder = true;
        appearance.hasPadding = true;
    } else if (auto stack = panel.try_as<Controls::StackPanel>()) {
        appearance.cornerRadius = stack.CornerRadius();
        appearance.borderThickness = stack.BorderThickness();
        appearance.borderBrush = stack.BorderBrush();
        appearance.padding = stack.Padding();
        appearance.hasCornerRadius = true;
        appearance.hasBorder = true;
        appearance.hasPadding = true;
    } else if (auto border = panel.try_as<Controls::Border>()) {
        appearance.cornerRadius = border.CornerRadius();
        appearance.borderThickness = border.BorderThickness();
        appearance.borderBrush = border.BorderBrush();
        appearance.padding = border.Padding();
        appearance.hasCornerRadius = true;
        appearance.hasBorder = true;
        appearance.hasPadding = true;
    }
    return appearance;
}

bool TrayThicknessIsFinite(const Thickness& value) {
    return std::isfinite(value.Left) && std::isfinite(value.Top) &&
           std::isfinite(value.Right) && std::isfinite(value.Bottom);
}

TrayAppearance LeftClockTrayAppearance(TrayAppearance appearance) {
    // The source is at the right screen edge. Face its outer edge left while
    // leaving the native button, text and shared brush in their original direction.
    std::swap(appearance.cornerRadius.TopLeft, appearance.cornerRadius.TopRight);
    std::swap(appearance.cornerRadius.BottomLeft, appearance.cornerRadius.BottomRight);
    for (auto value : {&appearance.margin, &appearance.borderThickness, &appearance.padding}) {
        std::swap(value->Left, value->Right);
    }
    return appearance;
}

// Padding moves content, not the box, so a negative component cannot be
// reproduced by shifting. Clamp it and keep the usable parts.
Thickness ClampTrayPadding(const Thickness& value) {
    return Thickness{std::max(0.0, value.Left), std::max(0.0, value.Top),
                     std::max(0.0, value.Right), std::max(0.0, value.Bottom)};
}

// A negative left Margin is how themes expand the pill past its own cell. The
// native tray never sits at the screen edge, so it is never clipped there; our
// clock does. Instead of clipping, move the whole host right by the overflow,
// so the pill keeps its full size and simply starts at the screen edge.
void ApplyClockTrayHostOffset() {
    auto generation = g_clockTray.generation;
    auto host = g_clockTrayPlacement->host;
    if (!host || !g_clockTrayPlacement->placed) {
        return;
    }
    double left = g_clockTrayPlacement->plan.hostLeft;
    auto margin = host.Margin();
    if (std::abs(margin.Left - left) > kLayoutTolerance) {
        margin.Left = left;
        ApplyClockTrayStep(generation, [&] { host.Margin(margin); });
    }
}

void ApplyClockTrayAppearance() {
    auto generation = g_clockTray.generation;
    if (!ClockTrayWorkIsCurrent(generation)) return;
    auto decoration = g_clockTrayPlacement->decoration;
    auto source = g_clockTrayPlacement->appearanceSource.get();
    if (!decoration || !source) {
        return;
    }
    auto appearance = LeftClockTrayAppearance(ReadNativeTrayAppearance(source));
    // One bad property must not abort the whole placement: each step is
    // independent and reports its own failure once.
    auto tryStep = [generation](PCWSTR name, auto&& step) {
        try {
            ApplyClockTrayStep(generation, step);
        } catch (...) {
            Wh_Log(L"[clock-tray] appearance step=%s failed hr=%08X", name,
                   winrt::to_hresult());
        }
    };
    tryStep(L"background",
            [&] { decoration.Background(appearance.background); });
    if (appearance.hasCornerRadius) {
        tryStep(L"radius", [&] {
            decoration.CornerRadius(appearance.cornerRadius);
        });
    }
    if (appearance.hasBorder) {
        tryStep(L"border", [&] {
            ApplyClockTrayStep(generation, [&] {
                decoration.BorderThickness(appearance.borderThickness);
            });
            ApplyClockTrayStep(generation, [&] {
                decoration.BorderBrush(appearance.borderBrush);
            });
        });
    }
    if (appearance.hasPadding) {
        auto padding = ClampTrayPadding(appearance.padding);
        if (!TrayThicknessIsFinite(appearance.padding) ||
            padding.Left != appearance.padding.Left ||
            padding.Top != appearance.padding.Top ||
            padding.Right != appearance.padding.Right ||
            padding.Bottom != appearance.padding.Bottom) {
            // XAML rejects negative Padding outright; keep the positive parts.
            Wh_Log(L"[clock-tray] appearance padding clamped: from "
                   L"%.1f,%.1f,%.1f,%.1f to %.1f,%.1f,%.1f,%.1f",
                   appearance.padding.Left, appearance.padding.Top,
                   appearance.padding.Right, appearance.padding.Bottom,
                   padding.Left, padding.Top, padding.Right, padding.Bottom);
        }
        tryStep(L"padding", [&] { decoration.Padding(padding); });
        appearance.padding = padding;
    }
    if (appearance.hasMargin) {
        tryStep(L"margin", [&] {
            auto host = g_clockTrayPlacement->host;
            double cellHeight = host ? host.ActualHeight() : 0;
            double cellWidth = host ? host.ActualWidth() : 0;
            double fillHeight = cellHeight - appearance.margin.Top -
                                appearance.margin.Bottom -
                                appearance.borderThickness.Top -
                                appearance.borderThickness.Bottom;
            double fillWidth = cellWidth - appearance.margin.Left -
                               appearance.margin.Right -
                               appearance.borderThickness.Left -
                               appearance.borderThickness.Right;
            if (cellHeight > 0 && (fillHeight < 1 || fillWidth < 1)) {
                // A theme with extreme insets must not collapse the layer.
                ApplyClockTrayStep(generation, [&] {
                    decoration.Margin(Thickness{0, 0, 0, 0});
                });
                Wh_Log(L"[clock-tray] appearance margin skipped: cell=%.1fx%.1f "
                       L"margin=%.1f,%.1f,%.1f,%.1f",
                       cellWidth, cellHeight, appearance.margin.Left,
                       appearance.margin.Top, appearance.margin.Right,
                       appearance.margin.Bottom);
            } else {
                ApplyClockTrayStep(generation, [&] {
                    decoration.Margin(appearance.margin);
                });
            }
            // Geometry uses the values that were actually applied, after this
            // pass, rather than mixing the requested appearance with old sizes.
            g_clockTrayPlacement->metricsDirty = true;
        });
    }
}

bool ClearClockTrayAppearanceHooks() {
    // Take the list out before calling XAML; an unregister may reenter us.
    auto hooks = std::move(g_clockTrayPlacement->appearanceHooks);
    g_clockTrayPlacement->appearanceHooks.clear();
    for (const auto& hook : hooks) {
        try {
            if (auto owner = hook.owner.get()) {
                if (hook.property) {
                    owner.UnregisterPropertyChangedCallback(hook.property,
                                                            hook.token);
                }
            }
        } catch (...) {
            g_clockTrayPlacement->appearanceHooks.push_back(hook);
            g_clockTrayCleanupPending = true;
            Wh_Log(L"[clock-tray] appearance removal failed: %08X",
                   winrt::to_hresult());
        }
    }
    return g_clockTrayPlacement->appearanceHooks.empty();
}

void AddClockTrayAppearanceHook(DependencyObject owner,
                                DependencyProperty property) {
    if (!owner || !property) {
        return;
    }
    auto weakDecoration = winrt::make_weak(g_clockTrayPlacement->decoration);
    auto generation = g_clockTray.generation;
    if (!ClockTrayWorkIsCurrent(generation)) {
        throw winrt::hresult_error(E_ABORT);
    }
    int64_t token = owner.RegisterPropertyChangedCallback(
        property,
        [weakDecoration, generation](DependencyObject const&,
                                     DependencyProperty const&) {
            try {
                if (!g_clockTrayWorkActive && ClockTrayWorkIsCurrent(generation) &&
                    weakDecoration.get() == g_clockTrayPlacement->decoration) {
                    ClockTrayWorkScope work;
                    ApplyClockTrayAppearance();
                }
            } catch (...) {
                Wh_Log(L"[clock-tray] appearance update failed: %08X",
                       winrt::to_hresult());
            }
        });
    g_clockTrayPlacement->appearanceHooks.push_back({owner, property, token});
    g_clockTrayCleanupPending = true;
    if (!ClockTrayWorkIsCurrent(generation)) {
        ClearClockTrayAppearanceHooks();
        throw winrt::hresult_error(E_ABORT);
    }
}

// One-way mirror: read the source values, then re-read them when the source
// properties change. Brushes are shareable, so no copy is invented. The source
// is read-only: this never writes to the native tray.
void MirrorNativeTrayAppearance(Controls::Grid root) {
    auto& placement = *g_clockTrayPlacement;
    auto panel = FindNativeTrayPanel(root);
    if (!panel) {
        Wh_Log(L"[clock-tray] appearance source not found");
        return;
    }
    if (placement.appearanceSource.get() != panel) {
        if (!ClearClockTrayAppearanceHooks()) {
            throw winrt::hresult_error(E_FAIL);
        }
        placement.appearanceSource = panel;
        AddClockTrayAppearanceHook(panel, Controls::Panel::BackgroundProperty());
        AddClockTrayAppearanceHook(panel, FrameworkElement::MarginProperty());
        if (auto grid = panel.try_as<Controls::Grid>()) {
            AddClockTrayAppearanceHook(grid, Controls::Grid::CornerRadiusProperty());
            AddClockTrayAppearanceHook(grid, Controls::Grid::BorderThicknessProperty());
            AddClockTrayAppearanceHook(grid, Controls::Grid::PaddingProperty());
        } else if (auto stack = panel.try_as<Controls::StackPanel>()) {
            AddClockTrayAppearanceHook(stack,
                                       Controls::StackPanel::CornerRadiusProperty());
            AddClockTrayAppearanceHook(
                stack, Controls::StackPanel::BorderThicknessProperty());
            AddClockTrayAppearanceHook(stack,
                                       Controls::StackPanel::PaddingProperty());
        } else if (auto border = panel.try_as<Controls::Border>()) {
            AddClockTrayAppearanceHook(border,
                                       Controls::Border::CornerRadiusProperty());
            AddClockTrayAppearanceHook(border,
                                       Controls::Border::BorderThicknessProperty());
            AddClockTrayAppearanceHook(border,
                                       Controls::Border::PaddingProperty());
        }
    }
    ApplyClockTrayAppearance();
}

// BEGIN CLOCK TRAY METRICS (P3)
std::optional<std::wstring> CopyClockTrayText(Controls::TextBlock text,
                                           Controls::TextBlock probe) {
    auto inlines = text.Inlines();
    if (!inlines.Size()) {
        auto value = text.Text();
        probe.Text(value);
        return std::wstring(value);
    }
    std::wstring content;
    auto clone = [&](auto&& self, Documents::InlineCollection source,
                     Documents::InlineCollection target) -> bool {
        for (const auto& item : source) {
            Documents::Inline copy{nullptr};
            if (auto run = item.try_as<Documents::Run>()) {
                Documents::Run cloned;
                cloned.Text(run.Text());
                cloned.FlowDirection(run.FlowDirection());
                content += run.Text();
                copy = cloned;
            } else if (item.try_as<Documents::LineBreak>()) {
                copy = Documents::LineBreak{};
                content += L'\n';
            } else if (auto span = item.try_as<Documents::Span>()) {
                // Span also covers Bold, Italic, Underline and Hyperlink. Preserve
                // their effective text formatting without copying interaction.
                Documents::Span cloned;
                if (!self(self, span.Inlines(), cloned.Inlines())) return false;
                copy = cloned;
            } else {
                return false;
            }
            // Keep each fragment's effective formatting and leave live inlines owned
            // by the native TextBlock. Flattening loses mixed fonts and line breaks.
            copy.FontFamily(item.FontFamily());
            copy.FontSize(item.FontSize());
            copy.FontWeight(item.FontWeight());
            copy.FontStyle(item.FontStyle());
            copy.FontStretch(item.FontStretch());
            copy.CharacterSpacing(item.CharacterSpacing());
            copy.Language(item.Language());
            copy.IsTextScaleFactorEnabled(item.IsTextScaleFactorEnabled());
            copy.TextDecorations(item.TextDecorations());
            target.Append(copy);
        }
        return true;
    };
    return clone(clone, inlines, probe.Inlines())
        ? std::optional{std::move(content)} : std::nullopt;
}

unsigned ClockTrayExplicitLines(std::wstring_view text) {
    unsigned lines = 1;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'\r' || text[i] == L'\n' ||
            text[i] == L'\u2028' || text[i] == L'\u2029') {
            if (++lines == 3) return lines;
            if (text[i] == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n') i++;
        }
    }
    return lines;
}

unsigned ClockTrayMeasuredLines(double full, double one, double two) {
    // Compare layouts of the SAME text, not height / FontSize. Font fallback,
    // explicit LineHeight and wrapped lines need not have the nominal height.
    constexpr double epsilon = 0.01;
    if (!std::isfinite(full) || !std::isfinite(one) || !std::isfinite(two) ||
        one < 1 || two < one - epsilon || full < two - epsilon) return 0;
    if (std::abs(full - one) <= epsilon) return 1;
    if (std::abs(full - two) <= epsilon) return 2;
    return 3;
}

ClockTrayReason CheckClockTrayMetrics(const ClockTrayMetrics& metrics,
                                     double windowHeight) {
    if (metrics.lines >= 3) return ClockTrayReason::TooManyLines;
    if (!metrics.lines || !std::isfinite(metrics.requiredWidth) ||
        !std::isfinite(metrics.requiredHeight) ||
        !std::isfinite(windowHeight) || metrics.requiredWidth <= 0 ||
        metrics.requiredHeight <= 0 || windowHeight <= 0) {
        return ClockTrayReason::UnknownMetrics;
    }
    // Theme insets are deliberately NOT subtracted from windowHeight.
    // One/two lines clipped only by a short themed content box stay on the left.
    return metrics.requiredHeight > windowHeight + kLayoutTolerance
               ? ClockTrayReason::TooTall : ClockTrayReason::None;
}

ClockTrayReason CheckClockTrayVerticalBounds(double top, double height,
                                            double windowHeight) {
    if (!std::isfinite(top) || !std::isfinite(height) ||
        !std::isfinite(windowHeight) || height <= 0 || windowHeight <= 0) {
        return ClockTrayReason::UnknownMetrics;
    }
    return top < -kLayoutTolerance || top + height > windowHeight + kLayoutTolerance
               ? ClockTrayReason::TooTall : ClockTrayReason::None;
}

double ClockTrayWindowHeight(Controls::Grid root) {
    auto xamlRoot = root.XamlRoot();
    if (!xamlRoot) return 0;
    double height = xamlRoot.Size().Height;
    return std::isfinite(height) && height > 0 ? height : 0;
}

Controls::StackPanel FindClockTrayTextStack(FrameworkElement clock) {
    auto time = FindDescendantByName(clock, L"TimeInnerTextBlock");
    auto date = FindDescendantByName(clock, L"DateInnerTextBlock");
    auto anchor = time ? time : date;
    if (!anchor) return nullptr;
    auto stack = Media::VisualTreeHelper::GetParent(anchor).try_as<Controls::StackPanel>();
    if (!stack || (time && Media::VisualTreeHelper::GetParent(time) != stack) ||
        (date && Media::VisualTreeHelper::GetParent(date) != stack) ||
        stack.Orientation() != Controls::Orientation::Vertical ||
        !stack.Children().Size()) return nullptr;
    return stack;
}

std::optional<double> ResolveClockTrayChrome(double clockWidth, double stackWidth) {
    double value = clockWidth - stackWidth;
    if (!std::isfinite(value) || value < -kLayoutTolerance) return std::nullopt;
    return std::max(0.0, value);
}

Controls::StackPanel FindClockTrayChromePanel(FrameworkElement clock,
                                               Controls::StackPanel textStack) {
    Controls::StackPanel panel{nullptr};
    for (DependencyObject node = textStack; node;
         node = Media::VisualTreeHelper::GetParent(node)) {
        if (node == clock) return panel;
        if (panel) continue;
        auto stack = node.try_as<Controls::StackPanel>();
        if (stack && stack.Orientation() == Controls::Orientation::Horizontal &&
            Media::VisualTreeHelper::GetParent(stack).try_as<Controls::ItemsPresenter>()) {
            panel = stack;
        }
    }
    return nullptr;
}

double SelectClockTrayLiveWidth(double panelWidth, double desiredWidth,
                                double presenterWidth, double placedWidth) {
    if (std::isfinite(desiredWidth) && desiredWidth > 0 &&
        desiredWidth <= placedWidth + kLayoutTolerance &&
        desiredWidth < panelWidth - kLayoutTolerance && presenterWidth > 0 &&
        presenterWidth <= desiredWidth + kLayoutTolerance) {
        // The panel can still fill the old host after an item disappears.
        // The smaller desire is usable only if current item widths agree.
        return desiredWidth;
    }
    return panelWidth;
}

std::optional<double> ReadClockTrayLiveChrome(FrameworkElement clock,
                                             Controls::StackPanel textStack,
                                             double stackWidth, double placedWidth) {
    auto panel = FindClockTrayChromePanel(clock, textStack);
    double width = clock.DesiredSize().Width;
    if (panel) {
        if (!panel.IsLoaded() || panel.Visibility() != Visibility::Visible ||
            !std::isfinite(panel.ActualWidth()) || panel.ActualWidth() <= 0) return std::nullopt;
        double presenterWidth = 0;
        for (const auto& child : panel.Children()) {
            if (auto item = child.try_as<Controls::ContentPresenter>();
                item && item.Visibility() == Visibility::Visible) {
                if (!item.IsLoaded() || item.ActualWidth() <= 0) {
                    presenterWidth = NAN;
                    break;
                }
                auto margin = item.Margin();
                presenterWidth += item.ActualWidth() + margin.Left + margin.Right;
            }
        }
        width = SelectClockTrayLiveWidth(panel.ActualWidth(), width, presenterWidth, placedWidth);
    }
    if (!std::isfinite(width) || width <= 0) return std::nullopt;
    // New text can need more room than the current arrange already gives it.
    return ResolveClockTrayChrome(std::max(width, stackWidth), stackWidth);
}

bool RemoveClockTrayChromeHook(ClockTrayChromeHook const& hook) noexcept {
    try {
        if (auto owner = hook.owner.get()) {
            auto events = owner.as<IFrameworkElement>();
            auto abi = reinterpret_cast<winrt::impl::abi_t<IFrameworkElement>*>(winrt::get_abi(events));
            winrt::check_hresult(abi->remove_SizeChanged(hook.token));
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool ClearClockTrayChromeTracking() {
    auto& p = *g_clockTrayPlacement;
    std::erase_if(p.chromeHooks, RemoveClockTrayChromeHook);
    try {
        if (p.chromeRefreshTimer) {
            p.chromeRefreshTimer.Stop();
            if (p.chromeRefreshToken) {
                auto events = p.chromeRefreshTimer.as<IDispatcherTimer>();
                auto abi = reinterpret_cast<winrt::impl::abi_t<IDispatcherTimer>*>(winrt::get_abi(events));
                winrt::check_hresult(abi->remove_Tick(*p.chromeRefreshToken));
            }
        }
        p.chromeRefreshToken.reset();
        p.chromeRefreshTimer = nullptr;
        return p.chromeHooks.empty();
    } catch (...) {
        return false;
    }
}

bool ClockTrayChromeRefreshPending() {
    auto timer = g_clockTrayPlacement->chromeRefreshTimer;
    return timer && timer.IsEnabled();
}

void QueueClockTrayChromeRefresh(uint64_t generation) noexcept {
    if (!ClockTrayWorkIsCurrent(generation) || !g_clockTrayPlacement->placed) return;
    auto& p = *g_clockTrayPlacement;
    try {
        if (!p.chromeRefreshTimer) {
            DispatcherTimer timer;
            timer.Interval(winrt::Windows::Foundation::TimeSpan{160000});
            p.chromeRefreshToken = timer.Tick([generation](auto const& sender, auto const&) {
                try {
                    auto timer = sender.template as<DispatcherTimer>();
                    if (ClockTrayWorkIsCurrent(generation) && g_clockTrayWorkActive) return;
                    timer.Stop();
                    if (!ClockTrayWorkIsCurrent(generation) || !g_clockTrayPlacement->placed) return;
                    g_clockTrayPlacement->metricsDirty = true;
                    UpdateClockTrayPlacement();
                } catch (...) {
                    Wh_Log(L"[clock-tray] chrome refresh failed: %08X", winrt::to_hresult());
                }
            });
            p.chromeRefreshTimer = timer;
            g_clockTrayCleanupPending = true;
        }
        // Coalesce the panel and presenter notifications from this layout pass.
        if (!p.chromeRefreshTimer.IsEnabled()) p.chromeRefreshTimer.Start();
    } catch (...) {
        p.metricsDirty = true;
        Wh_Log(L"[clock-tray] chrome refresh queue failed: %08X", winrt::to_hresult());
    }
}

void WatchClockTrayChrome(FrameworkElement clock, uint64_t generation) {
    auto& p = *g_clockTrayPlacement;
    if (!p.placed) return;
    std::vector<FrameworkElement> owners;
    auto stack = p.textStack.get();
    if (!stack || !stack.IsLoaded()) stack = FindClockTrayTextStack(clock);
    if (auto panel = FindClockTrayChromePanel(clock, stack)) {
        owners.push_back(panel);
        for (auto const& child : panel.Children()) {
            if (auto item = child.try_as<Controls::ContentPresenter>()) owners.push_back(item);
        }
    }
    auto& hooks = p.chromeHooks;
    auto removed = std::erase_if(hooks, [&](auto const& hook) {
        return std::ranges::find(owners, hook.owner.get()) == owners.end() &&
               RemoveClockTrayChromeHook(hook);
    });
    bool changed = removed != 0;
    hooks.reserve(hooks.size() + owners.size());
    for (const auto& owner : owners) {
        if (std::ranges::any_of(hooks, [&](auto const& hook) { return hook.owner.get() == owner; })) continue;
        auto weak = winrt::make_weak(owner);
        auto token = owner.SizeChanged([generation](auto const&, SizeChangedEventArgs const& args) {
            try {
                if (args.NewSize().Width != args.PreviousSize().Width) QueueClockTrayChromeRefresh(generation);
            } catch (...) {
                Wh_Log(L"[clock-tray] chrome size handling failed: %08X", winrt::to_hresult());
            }
        });
        hooks.push_back({std::move(weak), token});
        g_clockTrayCleanupPending = true;
        changed = true;
    }
    if (changed) QueueClockTrayChromeRefresh(generation);
}

bool ClockTrayCanWaitForArrange(bool placing, uint64_t elapsed) {
    return placing && elapsed < 500;
}

bool ClockTrayCanWaitForMetrics(std::optional<uint64_t>& start, uint64_t now) {
    if (!start) start = now;
    return ClockTrayCanWaitForArrange(true, now - *start);
}

uint64_t ClockTrayArrangeDelay(bool nativeRetry, std::optional<uint64_t> start,
                               uint64_t now) {
    if (!start) return nativeRetry ? 100 : 500;
    auto elapsed = now - *start;
    return elapsed < 500 ? 500 - elapsed : 1;
}

bool WaitForClockTrayArrange() {
    auto& placement = *g_clockTrayPlacement;
    if (!ClockTrayCanWaitForArrange(g_clockTray.state == ClockTrayState::Placing,
            GetTickCount64() - placement.arrangeWaitStart)) return false;
    placement.metricsDirty = true;
    // Loaded and the one-shot deadline drive progress. Invalidating arrange
    // here spins through LayoutUpdated before XAML can deliver Loaded.
    return true;
}

bool StopClockTrayArrangeDeadline() {
    auto& placement = *g_clockTrayPlacement;
    try {
        if (placement.arrangeDeadline) {
            placement.arrangeDeadline.Stop();
            if (placement.arrangeDeadlineToken) {
                auto events = placement.arrangeDeadline.as<IDispatcherTimer>();
                auto abi = reinterpret_cast<winrt::impl::abi_t<IDispatcherTimer>*>(winrt::get_abi(events));
                winrt::check_hresult(abi->remove_Tick(*placement.arrangeDeadlineToken));
            }
        }
        if (placement.anchorAttempt) {
            Wh_Log(L"[reserve] anchor-cancel attempt=%u retries=%u",
                   placement.anchorAttempt, placement.anchorRetries);
            placement.anchorAttempt = 0;
        }
        placement.arrangeDeadlineToken.reset();
        placement.arrangeDeadline = nullptr;
        return true;
    } catch (...) {
        g_clockTrayCleanupPending = true;
        Wh_Log(L"[clock-tray] arrange deadline removal failed: %08X", winrt::to_hresult());
        return false;
    }
}

bool TrialReady(uint64_t elapsed, uint64_t safeFor, bool fit) {
    return elapsed >= 500 && fit && safeFor >= 160;
}

unsigned NextTrialDelay(uint64_t elapsedMs) {
    // A late dispatch skips missed ticks. Never extend the original deadline.
    if (elapsedMs >= 1200) return 0;
    if (elapsedMs >= 500) return static_cast<unsigned>(std::min<uint64_t>(80, 1200 - elapsedMs));
    unsigned target = elapsedMs < 50 ? 50 : (static_cast<unsigned>(elapsedMs) / 100 + 1) * 100;
    return static_cast<unsigned>(target - elapsedMs);
}

bool HasReleaseSlack(double desired, double limit) {
    return std::isfinite(desired) && std::isfinite(limit) && desired > 0 &&
           desired + kTaskbarLayoutGap < limit;
}

bool SameReservationLayout(const ClockTrayLayout& layout) {
    const auto& r = g_reserve;
    const auto& s = layout.snapshot;
    return CanLimitLayout(layout) && r.generation == g_clockTray.generation &&
        layout.probeLayout == winrt::get_abi(r.owner) && layout.probeScale == r.scale &&
        reinterpret_cast<uintptr_t>(winrt::get_abi(r.repeater.get())) == s.repeaterIdentity &&
        std::abs(s.rootWidth - r.width) <= kLayoutTolerance &&
        std::abs(s.contentWidth - r.width) <= kLayoutTolerance;
}

bool FlowStartFits(const LeftHostLayoutSnapshot& s, PCWSTR phase = nullptr,
                   bool* animating = nullptr) {
    const auto& r = g_reserve;
    if (!r.startId) return true;
    auto start = ReadFlowStart(s);
    auto fits = [&](HorizontalBounds b) {
        return b.left >= r.protect - kLayoutTolerance &&
               b.right <= s.rightBoundary + kLayoutTolerance;
    };
    bool same = start.identity == r.startId;
    bool slotFits = same && fits(start.slot);
    bool ok = slotFits && fits(start.visual);
    if (animating) *animating = slotFits && !ok;
    if (phase) {
        Wh_Log(L"[reserve] native-start phase=%s same=%d slot=%.2f..%.2f visual=%.2f..%.2f allowed=%.2f..%.2f fit=%d",
               phase, same, start.slot.left, start.slot.right, start.visual.left, start.visual.right,
               r.protect, s.rightBoundary, ok);
    }
    return ok;
}

bool RecordTrialSample(const ClockTrayLayout& layout, uint64_t elapsed) {
    auto& r = g_reserve;
    const auto& s = layout.snapshot;
    HorizontalBounds slot{}, visual{};
    int count = 0, slots = 0;
    for (const auto& item : s.flowElements) {
        if (item.observedClass != L"Taskbar.TaskListButton") continue;
        visual.left = count ? std::min(visual.left, item.bounds.left) : item.bounds.left;
        visual.right = count ? std::max(visual.right, item.bounds.right) : item.bounds.right;
        count++;
        if (item.slot) {
            slot.left = slots ? std::min(slot.left, item.slot->left) : item.slot->left;
            slot.right = slots ? std::max(slot.right, item.slot->right) : item.slot->right;
            slots++;
        }
    }
    auto fits = [&](HorizontalBounds b) {
        return b.left >= r.protect - kLayoutTolerance && b.right <= s.rightBoundary + kLayoutTolerance;
    };
    bool fixed = FixedButtonsUnchanged(r.buttons, s.buttons);
    if (!fixed || !SameReservationLayout(layout)) r.invalid = true;
    bool slotFit = count && slots == count && fits(slot);
    bool visualFit = count && fits(visual);
    bool report = r.startId && r.arranged && !r.startReported;
    bool startFit = FlowStartFits(s, !NextTrialDelay(elapsed) ? L"deadline" :
                                   report ? L"sample" : nullptr);
    if (report) r.startReported = true;
    bool fit = startFit && slotFit && visualFit && r.arranged && !r.invalid;
    if (!fit) r.safeSince.reset();
    else if (!r.safeSince) r.safeSince = elapsed;
    uint64_t safeFor = r.safeSince ? elapsed - *r.safeSince : 0;
    bool stable = TrialReady(elapsed, safeFor, fit);
    return stable;
}

// Visual-only preview. The hit target stays disabled until final verification.
bool CanPreviewClock(bool attaching, uint64_t elapsedMs, bool fit, bool clear, bool blocked) {
    // A newly attached clock can trigger a delayed leftward sweep of the apps.
    return fit && clear && !blocked && (!attaching || elapsedMs >= 350);
}

bool PreviewBoundsClear(const ClockTrayLayout& layout, const ClockTrayPlan& plan,
                        HorizontalBounds actual) {
    const auto& r = g_reserve;
    const auto& s = layout.snapshot;
    if (!r.arranged || r.invalid || !SameReservationLayout(layout) || !FlowStartFits(s) ||
        !FixedButtonsUnchanged(r.buttons, s.buttons) ||
        std::abs(plan.visible.right + kTaskbarLayoutGap - r.protect) > kLayoutTolerance ||
        CheckClockTrayActualBounds(s, layout.screenLeft, plan, actual) != ClockTrayReason::None)
        return false;
    bool found = false;
    for (const auto& item : s.flowElements) {
        if (item.observedClass != L"Taskbar.TaskListButton") continue;
        found = true;
        auto fits = [&](HorizontalBounds b) {
            return b.left >= r.protect - kLayoutTolerance &&
                   b.right <= s.rightBoundary + kLayoutTolerance;
        };
        if (!item.slot || !fits(*item.slot) || !fits(item.bounds)) return false;
    }
    return found;
}

void UpdateClockPreview(const ClockTrayLayout* layout, uint64_t elapsed) {
    auto& r = g_reserve;
    if (!r.sampling || r.previewBlocked) return;
    auto& p = *g_clockTrayPlacement;
    bool show = false;
    if (layout && r.safeSince && p.placed) {
        auto clock = p.clock.get();
        auto root = p.root.get();
        auto box = ReadClockTrayVisualBounds(p.decoration, root);
        auto face = ReadClockTrayVisualBounds(clock, root);
        if (box && face && clock.ActualWidth() + kLayoutTolerance >= p.metrics.requiredWidth &&
            Media::VisualTreeHelper::GetParent(clock) == p.decoration) {
            HorizontalBounds actual{std::min(box->left, face->left), std::max(box->right, face->right)};
            show = CanPreviewClock(wcscmp(r.sampling, L"attached") == 0, elapsed,
                                   r.safeSince.has_value(), PreviewBoundsClear(*layout, p.plan, actual),
                                   r.previewBlocked);
        }
    }
    if (show == r.previewVisible) return;
    auto host = p.host;
    ApplyClockTrayStep(r.generation, [&] {
        if (show) host.ClearValue(UIElement::OpacityProperty());
        else host.Opacity(0);
    });
    r.previewVisible = show;
    // If a later frame intrudes, stay masked until verification; never flash repeatedly.
    if (!show) r.previewBlocked = true;
    Wh_Log(L"[reserve] preview phase=%s ms=%llu visible=%d hit=0 blocked=%d",
           r.sampling, static_cast<unsigned long long>(elapsed), show, r.previewBlocked);
}

bool SamplePlacedTrial(bool guardOnly = false) {
    ClockTrayWorkScope work;
    auto root = g_clockTrayPlacement->root.get();
    auto repeater = g_reserve.repeater.get();
    if (!root || !repeater || !ClockTrayDisplayIsSupported()) {
        if (!guardOnly) g_reserve.invalid = true;
        UpdateClockPreview(nullptr, GetTickCount64() - g_reserve.started);
        return false;
    }
    auto layout = ReadClockTrayLayout(root, repeater);
    if (!g_reserve.sampling || !ClockTrayWorkIsCurrent(g_reserve.generation)) return false;
    uint64_t elapsed = GetTickCount64() - g_reserve.started;
    if (!layout) {
        if (!guardOnly) {
            g_reserve.safeSince.reset();
            Wh_Log(L"[reserve] sample unavailable");
        }
        UpdateClockPreview(nullptr, elapsed);
        return false;
    }
    bool stable = !guardOnly && RecordTrialSample(*layout, elapsed);
    if (!stable || g_reserve.previewVisible) UpdateClockPreview(&*layout, elapsed);
    return stable;
}

void BeginPlacedTrial(PCWSTR phase) {
    auto& r = g_reserve;
    auto host = g_clockTrayPlacement->host;
    // Only our own host is masked. Keep the clock participating in layout.
    ApplyClockTrayStep(r.generation, [&] { host.IsHitTestVisible(false); });
    ApplyClockTrayStep(r.generation, [&] { host.Opacity(0); });
    r.pending = true;
    r.sampling = phase;
    r.verifyRetries = 0;
    r.previewVisible = r.previewBlocked = false;
    r.safeSince.reset();
    r.started = GetTickCount64();
    SamplePlacedTrial();
}

bool RetryReleaseCheck();

// Intervals from the previous check, targeting 100, 250, 500 and 1000 ms.
constexpr unsigned kStartupIntervals[] = {100, 150, 250, 500};

// Restart this timer so the original sample and its attempt limit survive.
void RetryAnchorCheck(DispatcherTimer timer, unsigned attempt, PCWSTR reason) {
    auto& p = *g_clockTrayPlacement;
    if (p.anchorRetries >= 3) {
        p.anchorAttempt = 0;
        Wh_Log(L"[reserve] anchor-stop reason=%s attempt=%u retries=%u",
               reason, attempt, p.anchorRetries);
        return;
    }
    p.anchorAttempt = attempt;
    ++p.anchorRetries;
    Wh_Log(L"[reserve] anchor-retry reason=%s attempt=%u retry=%u delay=50",
           reason, attempt, p.anchorRetries);
    timer.Interval(winrt::Windows::Foundation::TimeSpan{500000});
    timer.Start();
}

void StartClockTrayArrangeDeadline(bool nativeRetry = false, unsigned startupDelay = 0,
                                   std::optional<AnchorSample> anchor = std::nullopt) {
    if (!StopClockTrayArrangeDeadline()) throw winrt::hresult_error(E_FAIL);
    auto generation = g_clockTray.generation;
    auto& placement = *g_clockTrayPlacement;
    placement.arrangeWaitStart = GetTickCount64();
    placement.anchorAttempt = anchor ? anchor->attempt : 0;
    placement.anchorRetries = 0;
    placement.arrangeDeadline = DispatcherTimer{};
    auto delay = ClockTrayArrangeDelay(nativeRetry, placement.metricsWaitStart,
                                      placement.arrangeWaitStart);
    if (startupDelay) delay = startupDelay;
    if (g_reserve.pending) delay = g_reserve.releasing && g_reserve.releaseRetries ? 100 : 250;
    if (g_reserve.sampling) {
        delay = NextTrialDelay(GetTickCount64() - g_reserve.started);
        if (!delay) delay = 1;
    }
    placement.arrangeDeadline.Interval(winrt::Windows::Foundation::TimeSpan{int64_t(delay * 10000)});
    placement.arrangeDeadlineToken = placement.arrangeDeadline.Tick(
        [generation, startupDelay, anchor = std::move(anchor)](winrt::Windows::Foundation::IInspectable const& sender,
                     winrt::Windows::Foundation::IInspectable const&) {
            try {
                sender.as<DispatcherTimer>().Stop();
                if (!ClockTrayWorkIsCurrent(generation)) return;
                if (sender != g_clockTrayPlacement->arrangeDeadline) return;
                g_clockTrayPlacement->metricsDirty = true;
                if (g_clockTrayWorkActive) {
                    if (anchor) {
                        RetryAnchorCheck(sender.as<DispatcherTimer>(), anchor->attempt, L"busy");
                    } else if (g_clockTrayPlacement->metricsWaitStart || g_reserve.pending) {
                        auto timer = sender.as<DispatcherTimer>();
                        timer.Interval(winrt::Windows::Foundation::TimeSpan{10000});
                        timer.Start();
                    }
                    return;
                }
                if (anchor) {
                    g_clockTrayPlacement->anchorAttempt = 0;
                    Wh_Log(L"[reserve] anchor-tick attempt=%u ms=%llu", anchor->attempt,
                           static_cast<unsigned long long>(GetTickCount64() - g_clockTrayPlacement->arrangeWaitStart));
                }
                const auto finalPhase = g_reserve.sampling;
                const bool finalCheck = finalPhase != nullptr;
                if (finalCheck) {
                    bool stable = SamplePlacedTrial();
                    if (!ClockTrayWorkIsCurrent(generation) || !g_reserve.sampling ||
                        sender != g_clockTrayPlacement->arrangeDeadline) return;
                    unsigned next = NextTrialDelay(GetTickCount64() - g_reserve.started);
                    if (!stable && next && !g_reserve.invalid) {
                        auto timer = sender.as<DispatcherTimer>();
                        timer.Interval(winrt::Windows::Foundation::TimeSpan{int64_t(next) * 10000});
                        timer.Start();
                        return;
                    }
                    Wh_Log(L"[reserve] settle phase=%s stable=%d invalid=%d",
                           g_reserve.sampling, stable, g_reserve.invalid);
                    g_reserve.sampling = nullptr;
                    if (!stable || g_reserve.invalid) {
                        RestoreClockTray(ClockTrayReason::UnsupportedLayout);
                        return;
                    }
                }
                const bool checkRelease = g_reserve.releasing;
                const bool checkTrial = g_reserve.pending;
                g_reserve.pending = false;
                if (g_clockTrayPlacement->placed) {
                    UpdateClockTrayPlacement();
                } else {
                    auto clock = g_clockTrayPlacement->clock.get();
                    if ((startupDelay || anchor) && !checkTrial && clock && !g_reserve.owner) {
                        // The visual tree can settle without changing the layout stamp.
                        g_clockTray.lastNativeAttempt.reset();
                        if (!anchor && !g_clockTrayPlacement->nativeSettleUntil)
                            Wh_Log(L"[reserve] startup-check attempt=%u", g_clockTray.startupChecks);
                    }
                    if (!clock || !TryAttachClockTray(clock, anchor ? &*anchor : nullptr)) {
                        if (anchor && clock && ClockTrayWorkIsCurrent(generation) &&
                            sender == g_clockTrayPlacement->arrangeDeadline &&
                            !g_clockTrayPlacement->placed && !g_reserve.owner &&
                            g_clockTray.state == ClockTrayState::AwaitingLayout) {
                            RetryAnchorCheck(sender.as<DispatcherTimer>(), anchor->attempt, L"awaiting-layout");
                            return;
                        }
                        if (checkTrial && ClockTrayWorkIsCurrent(generation) && g_reserve.owner) {
                            // Removing the cap leaves a transient gap while the icons slide back.
                            ReleaseMeasure(L"enter-rejected");
                            if (clock && ClockTrayWorkIsCurrent(generation)) {
                                g_clockTrayPlacement->nativeSettleUntil = GetTickCount64() + 500;
                                Wh_Log(L"[reserve] native-settle delay=500");
                                StartClockTrayArrangeDeadline(true, 500);
                                return;
                            }
                        }
                        if (clock) EnsureClockTrayRetry(clock);
                    }
                }
                if (!checkTrial || !ClockTrayWorkIsCurrent(generation) || !g_reserve.owner) return;
                if (checkRelease && g_reserve.releasing) {
                    // A chrome refresh or a metric rebind can defer the entire update.
                    if (!RetryReleaseCheck()) RestoreClockTray(ClockTrayReason::UnknownMetrics);
                } else if (finalPhase && !g_reserve.verified) {
                    // Rebinding metric hooks can remove this timer and queue a chrome refresh.
                    // Resume sampling with the original start time and all preview guards.
                    auto& r = g_reserve;
                    auto& p = *g_clockTrayPlacement;
                    auto elapsed = GetTickCount64() - r.started;
                    if (!p.placed || r.invalid || !r.arranged || r.verifyRetries >= 4 ||
                        !NextTrialDelay(elapsed)) {
                        Wh_Log(L"[reserve] verify-stop phase=%s retries=%u ms=%llu", finalPhase,
                               r.verifyRetries, static_cast<unsigned long long>(elapsed));
                        RestoreClockTray(ClockTrayReason::UnknownMetrics);
                        return;
                    }
                    ++r.verifyRetries;
                    r.sampling = finalPhase;
                    r.pending = true;
                    Wh_Log(L"[reserve] verify-retry phase=%s retry=%u ms=%llu chrome=%d metrics=%d tracking=%d",
                           finalPhase, r.verifyRetries, static_cast<unsigned long long>(elapsed),
                           ClockTrayChromeRefreshPending(), p.metricsWaitStart.has_value(),
                           p.layoutTrackingDirty || p.textTrackingDirty);
                    StartClockTrayArrangeDeadline();
                } else if (!g_reserve.verified && (!g_clockTrayPlacement->arrangeDeadline ||
                           !g_clockTrayPlacement->arrangeDeadline.IsEnabled())) {
                    RestoreClockTray(ClockTrayReason::UnknownMetrics);
                }
            } catch (...) {
                if (ClockTrayWorkIsCurrent(generation)) RestoreClockTray(ClockTrayReason::UnknownMetrics);
            }
        });
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [&] { placement.arrangeDeadline.Start(); });
}

bool RetryReleaseCheck() {
    auto& r = g_reserve;
    auto& p = *g_clockTrayPlacement;
    uint64_t elapsed = GetTickCount64() - r.started;
    if (!p.placed || r.invalid || !r.verified || r.releaseRetries >= 4 || elapsed >= 750) {
        Wh_Log(L"[reserve] release-check stopped retries=%u ms=%llu invalid=%d",
               r.releaseRetries, static_cast<unsigned long long>(elapsed), r.invalid);
        return false;
    }
    r.pending = true;
    ++r.releaseRetries;
    Wh_Log(L"[reserve] release-check retry=%u ms=%llu measured=%d chrome=%d metrics=%d tracking=%d",
           r.releaseRetries, static_cast<unsigned long long>(elapsed), r.naturalMeasured,
           ClockTrayChromeRefreshPending(), p.metricsWaitStart.has_value(),
           p.layoutTrackingDirty || p.textTrackingDirty);
    // Recreate the timer because updating metric subscriptions can remove its token.
    StartClockTrayArrangeDeadline();
    return true;
}

bool WaitForClockTrayMetrics() {
    auto& placement = *g_clockTrayPlacement;
    auto root = placement.root.get();
    if (!placement.placed || !root ||
        CheckClockTrayMetrics(placement.metrics, ClockTrayWindowHeight(root)) != ClockTrayReason::None ||
        !ClockTrayCanWaitForMetrics(placement.metricsWaitStart, GetTickCount64())) return false;
    placement.metricsDirty = true;
    if (!placement.arrangeDeadline || !placement.arrangeDeadline.IsEnabled()) {
        StartClockTrayArrangeDeadline();
    }
    return true;
}

ClockTrayMetrics ReadClockTrayMetrics(FrameworkElement clock) {
    ClockTrayMetrics result;
    auto unknown = [](PCWSTR stage) -> ClockTrayMetrics {
        if (g_clockTray.reason != ClockTrayReason::UnknownMetrics) {
            Wh_Log(L"[clock-tray] metrics unavailable stage=%s", stage);
        }
        return {};
    };
    auto stack = g_clockTrayPlacement->clock.get() == clock
        ? g_clockTrayPlacement->textStack.get() : nullptr;
    if (!stack || !stack.IsLoaded()) stack = FindClockTrayTextStack(clock);
    if (!stack || !stack.IsLoaded() || stack.Visibility() != Visibility::Visible ||
        stack.Orientation() != Controls::Orientation::Vertical ||
        clock.ActualWidth() <= 0 || stack.ActualWidth() <= 0) {
        return unknown(L"text-stack");
    }
    std::optional<double> chrome;
    if (!g_clockTrayPlacement->placed) {
        chrome = ResolveClockTrayChrome(clock.ActualWidth(), stack.ActualWidth());
        if (!chrome) return unknown(L"button-chrome");
    }
    auto padding = stack.Padding();
    auto border = stack.BorderThickness();
    double stackWidth = 0;
    double stackHeight = padding.Top + padding.Bottom + border.Top + border.Bottom;
    unsigned blocks = 0;
    for (const auto& child : stack.Children()) {
        if (child.Visibility() == Visibility::Collapsed) continue;
        auto text = child.try_as<Controls::TextBlock>();
        if (!text) return unknown(L"text-child-type");
        Controls::TextBlock probe;
        auto content = CopyClockTrayText(text, probe);
        if (!content) return unknown(L"unsupported-inline");
        if (content->empty()) continue;
        unsigned explicitLines = ClockTrayExplicitLines(*content);
        if (result.lines + explicitLines >= 3) {
            result.lines = 3;
            return result;
        }
        probe.FontFamily(text.FontFamily());
        probe.FontSize(text.FontSize());
        probe.FontWeight(text.FontWeight());
        probe.FontStyle(text.FontStyle());
        probe.FontStretch(text.FontStretch());
        probe.CharacterSpacing(text.CharacterSpacing());
        probe.LineHeight(text.LineHeight());
        probe.LineStackingStrategy(text.LineStackingStrategy());
        probe.TextLineBounds(text.TextLineBounds());
        probe.TextReadingOrder(text.TextReadingOrder());
        probe.TextAlignment(text.TextAlignment());
        probe.FlowDirection(text.FlowDirection());
        probe.Language(text.Language());
        probe.IsTextScaleFactorEnabled(text.IsTextScaleFactorEnabled());
        probe.Padding(text.Padding());
        probe.TextTrimming(TextTrimming::None);
        probe.TextWrapping(TextWrapping::NoWrap);
        // Only the detached probe is measured. Measuring the live element
        // would invalidate its arrange and overwrite its constrained result.
        probe.Measure({kNativeClockMeasureLimit, kNativeClockMeasureLimit});
        auto natural = probe.DesiredSize();
        if (natural.Width >= kNativeClockMeasureLimit ||
            natural.Height >= kNativeClockMeasureLimit) return unknown(L"measure-limit");
        float available = kNativeClockMeasureLimit;
        if (text.TextWrapping() != TextWrapping::NoWrap) {
            available = static_cast<float>(text.ActualWidth());
            if (!std::isfinite(available) || available <= 0) return unknown(L"wrap-width");
            // Fractional native arrange widths can be slightly narrower than the
            // detached probe. Correct only a near-fit, visibly single-line row;
            // a clipped multi-line block must still fail the line-count check.
            if (explicitLines == 1 && natural.Width > available &&
                natural.Width - available <= 1.5f &&
                std::abs(text.ActualHeight() - natural.Height) <= kLayoutTolerance) {
                available = natural.Width;
            }
            probe.TextWrapping(text.TextWrapping());
        }
        probe.Measure({available, kNativeClockMeasureLimit});
        auto full = probe.DesiredSize();
        if (full.Height >= kNativeClockMeasureLimit) return unknown(L"wrapped-measure-limit");
        probe.MaxLines(1);
        probe.Measure({available, kNativeClockMeasureLimit});
        double one = probe.DesiredSize().Height;
        probe.MaxLines(2);
        probe.Measure({available, kNativeClockMeasureLimit});
        unsigned lines = ClockTrayMeasuredLines(full.Height, one, probe.DesiredSize().Height);
        if (!lines) {
            return unknown(L"measured-lines");
        }
        result.lines += std::max(lines, explicitLines);
        if (result.lines >= 3) return result;
        auto margin = text.Margin();
        double width = std::max<double>(full.Width, text.MinWidth());
        if (std::isfinite(text.Width())) width = std::max(width, text.Width());
        // A caller-imposed horizontal cap can still hide complete content.
        // Keep the caller's property intact and report an unsupported input.
        if (width > text.MaxWidth() + kLayoutTolerance ||
            (std::isfinite(text.Width()) && full.Width > text.Width() + kLayoutTolerance)) return unknown(L"text-width-cap");
        stackWidth = std::max(stackWidth, width + margin.Left + margin.Right);
        double height = std::max<double>(full.Height, text.MinHeight());
        if (std::isfinite(text.Height())) height = std::max(height, text.Height());
        stackHeight += height + margin.Top + margin.Bottom;
        blocks++;
    }
    if (!blocks || !std::isfinite(stack.Spacing()) || stack.Spacing() < 0) return unknown(L"empty-or-negative-spacing");
    stackHeight += (blocks - 1) * stack.Spacing();
    stackWidth += padding.Left + padding.Right + border.Left + border.Right;
    stackWidth = std::max(stackWidth, stack.MinWidth());
    if (std::isfinite(stack.Width())) stackWidth = std::max(stackWidth, stack.Width());
    if (stackWidth > stack.MaxWidth() + kLayoutTolerance ||
        (std::isfinite(stack.Width()) && stackWidth > stack.Width() + kLayoutTolerance)) return unknown(L"stack-width-cap");
    // The outer clock width is constrained by our host after reparenting.
    if (g_clockTrayPlacement->placed) {
        chrome = ReadClockTrayLiveChrome(clock, stack, stackWidth,
                                        g_clockTrayPlacement->metrics.requiredWidth);
        if (!chrome) return unknown(L"button-chrome");
    }
    result.nativeChromeWidth = *chrome;
    result.requiredWidth = std::max(stackWidth + *chrome, clock.MinWidth());
    if (std::isfinite(clock.Width())) result.requiredWidth = std::max(result.requiredWidth, clock.Width());
    if (result.requiredWidth > clock.MaxWidth() + kLayoutTolerance ||
        (std::isfinite(clock.Width()) && result.requiredWidth > clock.Width() + kLayoutTolerance)) return unknown(L"clock-width-cap");
    result.requiredHeight = std::max({stackHeight, stack.MinHeight(), clock.MinHeight()});
    if (std::isfinite(stack.Height())) result.requiredHeight = std::max(result.requiredHeight, stack.Height());
    if (std::isfinite(clock.Height())) result.requiredHeight = std::max(result.requiredHeight, clock.Height());
    return result;
}

bool ClearClockTrayPropertyHooks(std::vector<ClockTrayAppearanceHook>& hooks) {
    auto pending = std::move(hooks);
    hooks.clear();
    for (const auto& hook : pending) {
        try {
            if (auto owner = hook.owner.get()) {
                owner.UnregisterPropertyChangedCallback(hook.property, hook.token);
            }
        } catch (...) {
            hooks.push_back(hook);
        }
    }
    return hooks.empty();
}

bool ClearClockTrayTextHooks() {
    auto& placement = *g_clockTrayPlacement;
    bool complete = ClearClockTrayPropertyHooks(placement.textHooks);
    if (complete) placement.inlineOwners.clear();
    else g_clockTrayCleanupPending = true;
    return complete;
}

bool ClearClockTrayMetricHooks(bool rebind) {
    auto& placement = *g_clockTrayPlacement;
    // The timer owns the anchor sample. An ordinary retry would lose it and
    // be deduplicated if the geometry is unchanged.
    bool keepAnchor = rebind && placement.anchorAttempt && placement.arrangeDeadline &&
                      placement.arrangeDeadline.IsEnabled();
    if (keepAnchor) Wh_Log(L"[reserve] anchor-rebind attempt=%u", placement.anchorAttempt);
    bool deadlineRemoved = keepAnchor || StopClockTrayArrangeDeadline();
    bool chromeRemoved = ClearClockTrayChromeTracking();
    bool textRemoved = ClearClockTrayTextHooks();
    bool propertiesRemoved = ClearClockTrayPropertyHooks(placement.metricHooks);
    try {
        if (auto clock = placement.clock.get(); clock && placement.metricLayoutToken) {
            auto events = clock.as<IFrameworkElement>();
            auto abi = reinterpret_cast<winrt::impl::abi_t<IFrameworkElement>*>(winrt::get_abi(events));
            winrt::check_hresult(abi->remove_LayoutUpdated(*placement.metricLayoutToken));
        }
        placement.metricLayoutToken.reset();
    } catch (...) {}
    auto revoke = [](auto owner, auto& token, auto remove) {
        try {
            if (owner && token) remove(owner, *token);
            token.reset();
        } catch (...) {}
    };
    revoke(placement.clock.get(), placement.clockLoadedToken,
           [](auto owner, auto token) {
               auto events = owner.template as<IFrameworkElement>();
               auto abi = reinterpret_cast<winrt::impl::abi_t<IFrameworkElement>*>(winrt::get_abi(events));
               winrt::check_hresult(abi->remove_Loaded(token));
           });
    // The projected event removers are noexcept and discard HRESULT. Check the
    // ABI result for these new subscriptions so a failure really retains them.
    revoke(placement.layoutItems.get(), placement.itemsChangedToken,
           [](auto owner, auto token) {
               auto events = owner.template as<Interop::INotifyCollectionChanged>();
               auto abi = reinterpret_cast<winrt::impl::abi_t<Interop::INotifyCollectionChanged>*>(winrt::get_abi(events));
               winrt::check_hresult(abi->remove_CollectionChanged(token));
           });
    revoke(placement.layoutRepeater.get(), placement.elementPreparedToken,
           [](auto owner, auto token) {
               auto events = owner.template as<winrt::Microsoft::UI::Xaml::Controls::IItemsRepeater>();
               auto abi = reinterpret_cast<winrt::impl::abi_t<winrt::Microsoft::UI::Xaml::Controls::IItemsRepeater>*>(winrt::get_abi(events));
               winrt::check_hresult(abi->remove_ElementPrepared(token));
           });
    revoke(placement.layoutRepeater.get(), placement.elementClearingToken,
           [](auto owner, auto token) {
               auto events = owner.template as<winrt::Microsoft::UI::Xaml::Controls::IItemsRepeater>();
               auto abi = reinterpret_cast<winrt::impl::abi_t<winrt::Microsoft::UI::Xaml::Controls::IItemsRepeater>*>(winrt::get_abi(events));
               winrt::check_hresult(abi->remove_ElementClearing(token));
           });
    bool complete = deadlineRemoved && chromeRemoved && textRemoved && propertiesRemoved && !placement.clockLoadedToken &&
                    !placement.metricLayoutToken &&
                    !placement.itemsChangedToken && !placement.elementPreparedToken && !placement.elementClearingToken;
    if (complete) {
        placement.layoutItems = {};
        placement.layoutRepeater = {};
        placement.layoutStamp.reset();
    }
    if (!complete) {
        if (keepAnchor) StopClockTrayArrangeDeadline();
        g_clockTrayCleanupPending = true;
        Wh_Log(L"[clock-tray] metrics removal incomplete");
    }
    return complete;
}

void ReadClockTrayTextStamp(ClockTrayLayoutStamp& stamp, Controls::StackPanel stack) {
    stamp.textInlines.clear();
    stamp.inlineText.clear();
    if (stack) {
        stamp.textInlines.push_back(reinterpret_cast<uintptr_t>(winrt::get_abi(stack)));
        auto visit = [&](auto&& self, Documents::InlineCollection inlines) -> void {
            for (const auto& item : inlines) {
                stamp.textInlines.push_back(reinterpret_cast<uintptr_t>(winrt::get_abi(item)));
                if (auto run = item.try_as<Documents::Run>()) stamp.inlineText.push_back(run.Text());
                if (auto span = item.try_as<Documents::Span>()) {
                    self(self, span.Inlines());
                    stamp.textInlines.push_back(0);
                }
            }
        };
        for (const auto& child : stack.Children()) {
            auto text = child.try_as<Controls::TextBlock>();
            if (!text) continue;
            stamp.textInlines.push_back(reinterpret_cast<uintptr_t>(winrt::get_abi(text)));
            visit(visit, text.Inlines());
            stamp.textInlines.push_back(0);
        }
    }
}

ClockTrayLayoutStamp ReadClockTrayLayoutStamp() {
    auto& placement = *g_clockTrayPlacement;
    auto root = placement.root.get();
    // Reuse the watched repeater on ordinary layout passes. Rediscover it
    // when tracking is invalidated or the old control leaves this taskbar.
    auto repeater = placement.layoutRepeater.get();
    if (placement.layoutTrackingDirty || !repeater || !repeater.IsLoaded() ||
        !IsTaskbarRepeater(repeater, root)) {
        repeater = FindTaskbarRepeater(root)
            .try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    }
    if (!repeater) throw winrt::hresult_error(E_PENDING);
    auto source = repeater.ItemsSourceView();
    auto parent = placement.originalParent.get();
    if (!source || !parent || !parent.IsLoaded() || !root.IsLoaded() ||
        !root.XamlRoot() || parent.XamlRoot() != root.XamlRoot()) {
        throw winrt::hresult_error(E_FAIL);
    }
    double nativeWidth = ReadClockTrayNativeExtentWidth(parent, placement.nativeColumn,
                                                       placement.originalColumn);
    auto rootOrigin = root.TransformToVisual(root.XamlRoot().Content()).TransformPoint({0, 0});
    auto repeaterOrigin = repeater.TransformToVisual(root).TransformPoint({0, 0});
    ClockTrayLayoutStamp stamp{
        reinterpret_cast<uintptr_t>(winrt::get_abi(repeater)),
        reinterpret_cast<uintptr_t>(winrt::get_abi(source)), source.Count(), TaskbarUsesCenteredAlignment(),
        nativeWidth,
        {rootOrigin.X, root.ActualWidth(), root.ActualHeight(), root.XamlRoot().RasterizationScale(),
         repeaterOrigin.X, repeater.ActualWidth(), repeater.DesiredSize().Width,
         parent.ActualWidth(), parent.ActualOffset().x}};
    if (stamp.count < 0) throw winrt::hresult_error(E_FAIL);
    for (double value : stamp.geometry) {
        if (!std::isfinite(value)) throw winrt::hresult_error(E_FAIL);
    }
    // System/custom buttons can mutate an existing Transform. Check their
    // cached bounds too, without rescanning the app items on every time tick.
    stamp.obstacleGeometry.reserve(placement.obstacleButtons.size());
    for (auto weakButton : placement.obstacleButtons) {
        std::array<double, 3> geometry{};
        if (auto button = weakButton.get();
            button && button.Visibility() == Visibility::Visible) {
            auto bounds = ReadClockTrayVisualBounds(button, root);
            if (bounds) {
                geometry = {bounds->left, bounds->right, 1};
            } else if (!IsEmptyTaskbarExtension(button, root.XamlRoot())) {
                throw winrt::hresult_error(E_PENDING);
            }
        }
        stamp.obstacleGeometry.push_back(geometry);
    }
    auto textStack = placement.textStack.get();
    if (!textStack || !textStack.IsLoaded()) {
        if (auto current = FindClockTrayTextStack(placement.clock.get())) textStack = current;
    }
    ReadClockTrayTextStamp(stamp, textStack);
    return stamp;
}

void WatchClockTrayTextMetrics(FrameworkElement clock, uint64_t generation) {
    auto watch = [generation](DependencyObject owner, DependencyProperty property) {
        int64_t token = owner.RegisterPropertyChangedCallback(property,
            [generation](DependencyObject const&, DependencyProperty const&) {
                if (ClockTrayWorkIsCurrent(generation)) g_clockTrayPlacement->metricsDirty = true;
            });
        g_clockTrayPlacement->textHooks.push_back({owner, property, token});
        g_clockTrayCleanupPending = true;
        ApplyClockTrayStep(generation, [] {});
    };
    auto stack = FindClockTrayTextStack(clock);
    if (!stack) throw winrt::hresult_error(E_FAIL);
    g_clockTrayPlacement->textStack = stack;
    std::vector<FrameworkElement> textElements{clock, stack};
    for (const auto& child : stack.Children()) {
        if (auto element = child.try_as<FrameworkElement>()) textElements.push_back(element);
    }
    for (FrameworkElement element : textElements) {
        for (auto property : {UIElement::VisibilityProperty(), FrameworkElement::WidthProperty(),
                 FrameworkElement::HeightProperty(), FrameworkElement::MinWidthProperty(),
                 FrameworkElement::MaxWidthProperty(), FrameworkElement::MinHeightProperty(),
                 FrameworkElement::MaxHeightProperty(), FrameworkElement::MarginProperty()}) watch(element, property);
        if (auto text = element.try_as<Controls::TextBlock>()) {
            for (auto property : {Controls::TextBlock::TextProperty(), Controls::TextBlock::FontFamilyProperty(),
                     Controls::TextBlock::FontSizeProperty(), Controls::TextBlock::FontWeightProperty(),
                     Controls::TextBlock::FontStyleProperty(), Controls::TextBlock::FontStretchProperty(),
                     Controls::TextBlock::CharacterSpacingProperty(), Controls::TextBlock::LineHeightProperty(),
                     Controls::TextBlock::LineStackingStrategyProperty(), Controls::TextBlock::TextWrappingProperty(),
                     Controls::TextBlock::TextLineBoundsProperty(), Controls::TextBlock::PaddingProperty(),
                     Controls::TextBlock::IsTextScaleFactorEnabledProperty(), FrameworkElement::LanguageProperty(),
                     FrameworkElement::FlowDirectionProperty(), Controls::TextBlock::TextReadingOrderProperty()}) watch(text, property);
            auto watchInlines = [&](auto&& self, Documents::InlineCollection inlines) -> void {
                for (const auto& item : inlines) {
                    // Keep the subscribed XAML peer stable until its callbacks are removed.
                    g_clockTrayPlacement->inlineOwners.push_back(item);
                    for (auto property : {Documents::TextElement::FontFamilyProperty(), Documents::TextElement::FontSizeProperty(),
                             Documents::TextElement::FontWeightProperty(), Documents::TextElement::FontStyleProperty(),
                             Documents::TextElement::FontStretchProperty(), Documents::TextElement::CharacterSpacingProperty(),
                             Documents::TextElement::LanguageProperty(), Documents::TextElement::IsTextScaleFactorEnabledProperty(),
                             Documents::TextElement::TextDecorationsProperty()}) watch(item, property);
                    if (auto run = item.try_as<Documents::Run>()) {
                        watch(run, Documents::Run::FlowDirectionProperty());
                    }
                    if (auto span = item.try_as<Documents::Span>()) self(self, span.Inlines());
                }
            };
            watchInlines(watchInlines, text.Inlines());
        }
    }
    watch(stack, Controls::StackPanel::SpacingProperty());
    watch(stack, Controls::StackPanel::PaddingProperty());
    watch(stack, Controls::StackPanel::BorderThicknessProperty());
    watch(stack, Controls::StackPanel::OrientationProperty());
    auto& placement = *g_clockTrayPlacement;
    placement.textTrackingDirty = false;
    placement.metricsDirty = true;
    if (placement.layoutStamp) ReadClockTrayTextStamp(*placement.layoutStamp, stack);
}

bool RebindClockTrayTextMetrics(FrameworkElement clock, uint64_t generation) {
    auto& placement = *g_clockTrayPlacement;
    if (!FindClockTrayTextStack(clock)) {
        if (placement.placed && !WaitForClockTrayMetrics()) RestoreClockTray(ClockTrayReason::UnknownMetrics);
        return false;
    }
    if (!ClearClockTrayTextHooks()) throw winrt::hresult_error(E_FAIL);
    WatchClockTrayTextMetrics(clock, generation);
    return true;
}

void WatchClockTrayMetrics(FrameworkElement clock, uint64_t generation) {
    WatchClockTrayTextMetrics(clock, generation);
    auto watchGeometry = [generation](DependencyObject owner, DependencyProperty property) {
        auto token = owner.RegisterPropertyChangedCallback(property,
            [generation](auto const&, auto const&) {
                if (ClockTrayWorkIsCurrent(generation)) g_clockTrayPlacement->geometryDirty = true;
            });
        g_clockTrayPlacement->metricHooks.push_back({owner, property, token});
        g_clockTrayCleanupPending = true;
        ApplyClockTrayStep(generation, [] {});
    };
    for (auto property : {Controls::Grid::ColumnProperty(), Controls::Grid::ColumnSpanProperty(),
             Controls::Grid::RowProperty(), Controls::Grid::RowSpanProperty(),
             FrameworkElement::HorizontalAlignmentProperty(), FrameworkElement::VerticalAlignmentProperty(),
             FrameworkElement::MarginProperty()}) watchGeometry(clock, property);
    // The same observers remain useful in the native waiting position.
    auto& placement = *g_clockTrayPlacement;
    placement.layoutTrackingDirty = false;
    auto root = placement.root.get();
    auto repeater = FindTaskbarRepeater(root)
        .try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) throw winrt::hresult_error(E_PENDING);
    auto source = repeater.ItemsSourceView();
    if (!source) throw winrt::hresult_error(E_FAIL);
    placement.layoutRepeater = repeater;
    placement.layoutItems = source;
    auto changed = [generation](auto const&, auto const&) {
        if (ClockTrayWorkIsCurrent(generation)) {
            g_clockTrayPlacement->layoutTrackingDirty = true;
            g_clockTrayPlacement->geometryDirty = true;
        }
    };
    placement.itemsChangedToken = source.CollectionChanged(changed);
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [] {});
    placement.elementPreparedToken = repeater.ElementPrepared(changed);
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [] {});
    placement.elementClearingToken = repeater.ElementClearing(changed);
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [] {});
    auto elements = GetRealizedTaskbarElements(repeater);
    if (!elements) throw winrt::hresult_error(E_FAIL);
    placement.obstacleButtons.clear();
    for (auto element : *elements) {
        if (winrt::get_class_name(element) != L"Taskbar.TaskListButton") {
            placement.obstacleButtons.push_back(element);
        }
    }
    elements->push_back(root);
    auto trayAncestor = placement.originalParent.get().as<FrameworkElement>();
    while (trayAncestor && trayAncestor != root) {
        elements->push_back(trayAncestor);
        trayAncestor = Media::VisualTreeHelper::GetParent(trayAncestor).try_as<FrameworkElement>();
    }
    auto ancestor = repeater.as<FrameworkElement>();
    while (ancestor && ancestor != root) {
        elements->push_back(ancestor);
        ancestor = Media::VisualTreeHelper::GetParent(ancestor).try_as<FrameworkElement>();
    }
    if (auto sourcePanel = FindNativeTrayPanel(root)) elements->push_back(sourcePanel);
    for (auto element : *elements) {
        for (auto property : {FrameworkElement::ActualWidthProperty(), FrameworkElement::ActualHeightProperty(),
                 FrameworkElement::MarginProperty(), UIElement::VisibilityProperty(),
                 FrameworkElement::HorizontalAlignmentProperty(), UIElement::RenderTransformProperty()}) {
            watchGeometry(element, property);
        }
    }
    // Native tray insets may change without changing the source panel's size.
    if (auto panel = FindNativeTrayPanel(root)) {
        if (auto grid = panel.try_as<Controls::Grid>()) {
            watchGeometry(grid, Controls::Grid::PaddingProperty());
            watchGeometry(grid, Controls::Grid::BorderThicknessProperty());
        } else if (auto stackPanel = panel.try_as<Controls::StackPanel>()) {
            watchGeometry(stackPanel, Controls::StackPanel::PaddingProperty());
            watchGeometry(stackPanel, Controls::StackPanel::BorderThicknessProperty());
            watchGeometry(stackPanel, Controls::StackPanel::OrientationProperty());
            watchGeometry(stackPanel, Controls::StackPanel::SpacingProperty());
        } else if (auto border = panel.try_as<Controls::Border>()) {
            watchGeometry(border, Controls::Border::PaddingProperty());
            watchGeometry(border, Controls::Border::BorderThicknessProperty());
        }
    }
    placement.layoutStamp = ReadClockTrayLayoutStamp();
    placement.displaySupported = ClockTrayDisplayIsSupported();
    placement.clockLoadedToken = clock.Loaded(
        [generation](winrt::Windows::Foundation::IInspectable const&,
                     RoutedEventArgs const&) {
            if (!ClockTrayWorkIsCurrent(generation)) return;
            g_clockTrayPlacement->metricsDirty = true;
            // Let the native Loaded wave finish before reading descendants.
            // The next layout or the one-shot deadline performs the check.
        });
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [] {});
    g_clockTrayPlacement->metricLayoutToken = clock.LayoutUpdated(
        [generation](winrt::Windows::Foundation::IInspectable const&,
                     winrt::Windows::Foundation::IInspectable const&) {
            ProcessClockTrayChanges(generation);
        });
    g_clockTrayCleanupPending = true;
    ApplyClockTrayStep(generation, [] {});
    g_clockTrayPlacement->metricsDirty = true;
    WatchClockTrayChrome(clock, generation);
}
// END CLOCK TRAY METRICS (P3)

bool ClockTraySameMetrics(const ClockTrayMetrics& a, const ClockTrayMetrics& b) {
    // Do not round away small growth: it may consume the last safe gap.
    return a.requiredWidth == b.requiredWidth && a.requiredHeight == b.requiredHeight &&
           a.lines == b.lines && a.nativeChromeWidth == b.nativeChromeWidth;
}

ClockTrayRetryKey MakeClockTrayRetryKey(const ClockTrayLayout& layout,
                                       const ClockTrayMetrics& metrics,
                                       const TrayAppearance& appearance,
                                       FrameworkElement clock,
                                       Thickness clockMargin, double windowHeight) {
    auto& sample = layout.snapshot;
    ClockTrayRetryKey key{
        {windowHeight, sample.rootWidth, clock.XamlRoot().RasterizationScale(),
         metrics.requiredWidth, metrics.requiredHeight, double(metrics.lines),
         metrics.nativeChromeWidth, clock.Width(), clock.MinWidth(), clock.MaxWidth()},
        {reinterpret_cast<uintptr_t>(winrt::get_abi(clock)),
         reinterpret_cast<uintptr_t>(winrt::get_abi(FindClockTrayTextStack(clock)))},
        {layout.screenLeft, sample.contentLeft, sample.contentWidth, sample.offset,
         double(sample.centered), sample.rightBoundary, sample.repeaterDesiredWidth},
        {sample.repeaterIdentity},
    };
    for (auto value : {clockMargin, appearance.margin, appearance.borderThickness,
                       ClampTrayPadding(appearance.padding)}) {
        key.sizeInputs.insert(key.sizeInputs.end(), {value.Left, value.Top, value.Right, value.Bottom});
    }
    for (auto& button : sample.buttons) {
        key.identities.push_back(button.identity);
        key.values.insert(key.values.end(), {double(button.kind), double(button.visible),
            double(button.fixed), button.bounds.left, button.bounds.right, button.marginLeft,
            button.outerWidth, button.contentWidth, button.marginRight});
    }
    for (auto& item : sample.flowElements) {
        key.identities.push_back(item.identity);
        key.values.insert(key.values.end(), {item.bounds.left, item.bounds.right});
    }
    // Unknown measurements also need a stable key; NaN never compares equal.
    for (auto& value : key.sizeInputs) if (std::isnan(value)) value = 0;
    for (auto& value : key.values) if (std::isnan(value)) value = 0;
    return key;
}

bool ClockTrayBeginNativeAttempt(ClockTrayRetryKey key) {
    if (const auto& previous = g_clockTray.lastNativeAttempt; previous) {
        // Moving app icons can free space, but can't enlarge the clock inside
        // its own container. Do not retry the same failed width on animation.
        if (*previous == key ||
            (g_clockTray.lastAttemptTooNarrow && previous->clockElements == key.clockElements &&
             previous->sizeInputs == key.sizeInputs)) return false;
    }
    g_clockTray.lastAttemptTooNarrow = false;
    g_clockTray.lastNativeAttempt = std::move(key);
    return true;
}

void ProcessClockTrayChanges(uint64_t generation) {
    if (g_clockTrayWorkActive || !ClockTrayWorkIsCurrent(generation)) return;
    try {
        auto& current = *g_clockTrayPlacement;
        bool displaySupported = ClockTrayDisplayIsSupported();
        bool displayChanged = current.displaySupported != displaySupported;
        current.displaySupported = displaySupported;
        if (!displaySupported) {
            ReleaseMeasure(L"unsupported-display");
            if (current.placed) RestoreClockTray(ClockTrayReason::UnsupportedLayout);
            return;
        }
        // LayoutUpdated may revoke an early preview, but only the timer advances stability.
        if (g_reserve.pending) {
            if (g_reserve.previewVisible && g_reserve.sampling) SamplePlacedTrial(true);
            return;
        }
        if (displayChanged) {
            current.geometryDirty = true;
            // The native layout may be identical to the last successful move.
            g_clockTray.lastNativeAttempt.reset();
        }
        auto clock = current.clock.get();
        if (!clock) return;
        if (current.placed && !clock.IsLoaded() && WaitForClockTrayArrange()) return;
        auto stamp = ReadClockTrayLayoutStamp();
        // Run.Text has no dependency property and does not notify TextBlock.Text.
        // Content-only ticks need a measurement, not an app-row geometry scan.
        if (current.layoutStamp && current.layoutStamp->inlineText != stamp.inlineText) {
            current.metricsDirty = true;
            current.layoutStamp->inlineText = stamp.inlineText;
        }
        if (!current.layoutStamp || current.layoutStamp->textInlines != stamp.textInlines) {
            current.textTrackingDirty = true;
            current.metricsDirty = true;
            if (current.layoutStamp) current.layoutStamp->textInlines = stamp.textInlines;
        }
        if (!current.layoutStamp || *current.layoutStamp != stamp) {
            if (!current.layoutStamp || current.layoutStamp->source != stamp.source ||
                current.layoutStamp->repeater != stamp.repeater) current.layoutTrackingDirty = true;
            current.layoutStamp = stamp;
            current.geometryDirty = true;
        }
        if (current.layoutTrackingDirty && !current.placed) {
            ClockTrayWorkScope work;
            if (!ClearClockTrayMetricHooks(true)) return;
            WatchClockTrayMetrics(clock, generation);
            current.geometryDirty = true;
        } else if (current.textTrackingDirty && !current.layoutTrackingDirty) {
            ClockTrayWorkScope work;
            if (!RebindClockTrayTextMetrics(clock, generation)) return;
        }
        WatchClockTrayChrome(clock, generation);
        if (ClockTrayChromeRefreshPending()) return;
        bool metricsChanged = false;
        if (current.metricsDirty) {
            ClockTrayWorkScope work;
            current.metricsDirty = false;
            auto metrics = ReadClockTrayMetrics(clock);
            metricsChanged = !current.observedMetrics || !ClockTraySameMetrics(*current.observedMetrics, metrics);
            if (current.metricsWaitStart &&
                CheckClockTrayMetrics(metrics, ClockTrayWindowHeight(current.root.get())) == ClockTrayReason::None) {
                metricsChanged = true;
            }
            current.observedMetrics = metrics;
        }
        if (current.geometryDirty || current.layoutTrackingDirty || metricsChanged) {
            current.geometryDirty = false;
            if (current.placed) {
                UpdateClockTrayPlacement();
            } else if (!current.arrangeDeadline || !current.arrangeDeadline.IsEnabled()) {
                StartClockTrayArrangeDeadline(true);
            }
        }
    } catch (...) {
        if (ClockTrayWorkIsCurrent(generation)) {
            if (g_clockTrayPlacement->placed) RestoreClockTray(ClockTrayReason::ElementReplaced);
            else {
                ClockTrayWorkScope work;
                if (ClearClockTrayMetricHooks()) {
                    *g_clockTrayPlacement = {};
                    g_clockTrayCleanupPending = false;
                    EnsureClockTrayRetry(g_clockTray.clock.get());
                }
            }
        }
    }
}

void EnsureClockTrayRetry(FrameworkElement clock) {
    if (!clock || !ClockTrayWorkIsCurrent(g_clockTray.generation) ||
        g_clockTrayPlacement->placed) return;
    ClockTrayWorkScope work;
    if (g_clockTrayPlacement->metricLayoutToken) return;
    if (g_clockTrayPlacement->clockLoadedToken) {
        if (!clock.IsLoaded() || !ClearClockTrayMetricHooks()) return;
        *g_clockTrayPlacement = {};
        g_clockTrayCleanupPending = false;
    }
    if (g_clockTrayCleanupPending) return;
    auto generation = g_clockTray.generation;
    try {
        if (!clock.IsLoaded()) {
            // Startup/template creation needs only Loaded, not a frame budget.
            g_clockTrayPlacement->clock = clock;
            g_clockTray.clock = clock;
            g_clockTrayPlacement->clockLoadedToken = clock.Loaded(
                [generation](auto const&, auto const&) {
                    if (!g_clockTrayWorkActive && ClockTrayWorkIsCurrent(generation)) {
                        try { StartClockTrayArrangeDeadline(true); }
                        catch (...) { RestoreClockTray(ClockTrayReason::UnknownMetrics); }
                    }
                });
            g_clockTrayCleanupPending = true;
            ApplyClockTrayStep(generation, [] {});
            StartClockTrayArrangeDeadline(true);
            return;
        }
        auto parent = Media::VisualTreeHelper::GetParent(clock).try_as<Controls::Panel>();
        auto frame = parent ? Media::VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>() : nullptr;
        auto root = GetNativeTrayRoot(frame);
        int column = Controls::Grid::GetColumn(clock);
        if (!parent || parent.Name() != L"SystemTrayFrameGrid" || !frame ||
            winrt::get_class_name(frame) != L"SystemTray.SystemTrayFrame" ||
            !root || !root.IsLoaded()) return;
        Controls::ColumnDefinition nativeColumn{nullptr};
        if (auto grid = parent.try_as<Controls::Grid>()) {
            if (column < 0 || uint32_t(column) >= grid.ColumnDefinitions().Size()) return;
            nativeColumn = grid.ColumnDefinitions().GetAt(column);
        }
        ReadClockTrayNativeExtentWidth(parent, nativeColumn, column);
        auto& current = *g_clockTrayPlacement;
        current.clock = clock;
        current.root = root;
        current.originalParent = parent;
        current.originalColumn = column;
        current.nativeColumn = nativeColumn;
        g_clockTray.clock = clock;
        WatchClockTrayMetrics(clock, generation);
        StartClockTrayArrangeDeadline(true);
    } catch (...) {
        // Keep failed removals recorded; a later unload can retry safely.
        bool complete = ClearClockTrayMetricHooks();
        if (complete) *g_clockTrayPlacement = {};
        g_clockTrayCleanupPending = !complete;
        SetClockTrayResult(ClockTrayState::NativeWaiting, ClockTrayReason::UnsupportedLayout);
    }
}

void LogTrayAnchor(PCWSTR phase, const ClockTrayLayout& layout, const ClockTrayPlan& plan) {
    Wh_Log(L"[reserve] anchor phase=%s left=%.2f visible=%.2f..%.2f",
           phase, plan.layoutLeft, plan.visible.left, plan.visible.right);
    for (const auto& b : layout.snapshot.buttons) {
        if (!b.visible) continue;
        PCWSTR kind = b.kind == SystemButtonKind::Start ? L"Start" :
                      b.kind == SystemButtonKind::Search ? L"Search" :
                      b.kind == SystemButtonKind::TaskView ? L"TaskView" : L"Widgets";
        Wh_Log(L"[reserve] button=%s fixed=%d bounds=%.2f..%.2f margins=%.2f,%.2f",
               kind, b.fixed, b.bounds.left, b.bounds.right, b.marginLeft, b.marginRight);
    }
}

bool RequestMeasure(FrameworkElement clock, FrameworkElement repeater,
                    const ClockTrayLayout& layout, const ClockTrayPlan& plan,
                    const AnchorSample* anchor = nullptr) {
    if (plan.reason != ClockTrayReason::NoSpace) return false;
    auto& p = *g_clockTrayPlacement;
    auto skip = [&](PCWSTR why) {
        Wh_Log(L"[reserve] skip reason=%s phase=%s generation=%llu", why,
               p.placed ? L"update" : L"enter", static_cast<unsigned long long>(g_clockTray.generation));
        return false;
    };
    if (g_reserve.owner) return skip(L"active");
    if (g_releaseRecovery) return skip(L"release-recovery");
    if (!g_measureReady) return skip(L"not-ready");
    if (!CanLimitLayout(layout)) return skip(L"layout-mismatch");
    if (!g_trialSpent)
        LogTrayAnchor(p.placed ? L"update" : anchor ? L"confirm" : L"enter", layout, plan);
    auto start = ReadFlowStart(layout.snapshot);
    const auto startId = start.identity &&
        start.visual.left < plan.visible.right + kTaskbarLayoutGap - kLayoutTolerance &&
        start.visual.right + kTaskbarLayoutGap > plan.visible.left + kLayoutTolerance
        ? start.identity : 0;
    if (!CanReserveForCollision(layout, plan, startId, true)) return skip(L"blocked-collision");
    auto generation = g_clockTray.generation;
    auto width = layout.snapshot.contentWidth;
    auto protect = plan.visible.right + kTaskbarLayoutGap;
    double limit = LimitMeasure(width, width, protect);
    if (limit >= width || !std::isfinite(limit)) return skip(L"invalid-limit");
    namespace mux = winrt::Microsoft::UI::Xaml::Controls;
    auto native = repeater.as<mux::ItemsRepeater>().Layout();
    if (!native) return skip(L"no-layout");
    auto owner = native.try_as<mux::IVirtualizingLayoutOverrides>();
    if (winrt::get_abi(owner) != layout.probeLayout) return skip(L"owner-mismatch");
    // The first native-position attempt can precede all layout subscriptions.
    if (!p.placed && !p.metricLayoutToken) EnsureClockTrayRetry(clock);
    if (!ClockTrayWorkIsCurrent(generation) || !p.metricLayoutToken ||
        p.clock.get() != clock || p.layoutRepeater.get() != repeater) return skip(L"tracking-mismatch");
    auto source = p.layoutItems.get();
    if (!source || source.Count() <= 0) return skip(L"no-source");
    const auto current = ReadTaskbarLoad(source.Count(), layout.snapshot);
    if (g_trialSpent && current.items == g_trialLoad.items &&
        (current.apps == g_trialLoad.apps || g_visibilityRetryUsed)) {
        Wh_Log(L"[reserve] skip reason=trial-spent phase=%s items=%d apps=%d previousApps=%d visibleRetryUsed=%d",
               p.placed ? L"update" : L"enter", current.items, current.apps,
               g_trialLoad.apps, g_visibilityRetryUsed);
        return false;
    }
    if (p.placed) {
        // Never leave a potentially overlapping clock on screen while waiting.
        if (std::abs(p.plan.layoutLeft - plan.layoutLeft) > kLayoutTolerance ||
            std::abs(p.plan.visible.right - plan.visible.right) > kLayoutTolerance)
            return skip(L"anchor-changed");
    } else {
        const auto& s = layout.snapshot;
        bool stable = anchor && anchor->load == current && anchor->layout == layout.probeLayout &&
            anchor->repeater == s.repeaterIdentity && anchor->scale == layout.probeScale &&
            std::abs(anchor->width - width) <= kLayoutTolerance &&
            std::abs(anchor->left - plan.layoutLeft) <= kLayoutTolerance &&
            std::abs(anchor->protect - protect) <= kLayoutTolerance &&
            FixedButtonsUnchanged(anchor->buttons, s.buttons);
        if (!stable) {
            if (anchor && anchor->attempt >= 3) return skip(L"anchor-unstable");
            unsigned attempt = anchor ? anchor->attempt + 1 : 1;
            Wh_Log(L"[reserve] anchor-wait attempt=%u protect=%.2f delay=100", attempt, protect);
            StartClockTrayArrangeDeadline(true, 0, AnchorSample{
                plan.layoutLeft, protect, width, layout.probeScale, layout.probeLayout,
                s.repeaterIdentity, attempt, s.buttons, current});
            return true;
        }
    }
    // One retry for a change in realized apps alone. Moving the clock can
    // itself change how many buttons fit, so never chase alternating counts.
    g_visibilityRetryUsed = g_trialSpent && current.items == g_trialLoad.items;
    if (g_trialSpent) {
        LogTrayAnchor(p.placed ? L"update-retry" : L"enter-retry", layout, plan);
        Wh_Log(L"[reserve] retry-load items=%d->%d apps=%d->%d",
               g_trialLoad.items, current.items, g_trialLoad.apps, current.apps);
    }
    g_trialLoad = current;
    g_trialSpent = true;
    g_reserve = {owner, repeater, layout.snapshot.buttons, generation, width, protect,
                 layout.probeScale, current.items, nullptr, true};
    g_clockTray.lastNativeAttempt.reset();
    g_reserve.startId = startId;
    if (startId) FlowStartFits(layout.snapshot, L"request");
    Wh_Log(L"[reserve] request phase=%s original=%.2f protect=%.2f limit=%.2f items=%d apps=%d",
           p.placed ? L"update" : L"enter", width, protect, limit, current.items, current.apps);
    if (p.placed) BeginPlacedTrial(L"update");
    StartClockTrayArrangeDeadline();
    ApplyClockTrayStep(generation, [&] { repeater.InvalidateMeasure(); });
    return true;
}

bool ReservationMatches(const ClockTrayLayout& layout, const ClockTrayPlan& plan,
                        bool* retryEnter = nullptr) {
    const auto& r = g_reserve;
    if (!r.owner) return true;
    const auto& s = layout.snapshot;
    double overflow = 0;
    for (const auto& item : s.flowElements) {
        if (item.observedClass != L"Taskbar.TaskListButton") continue;
        overflow = std::max({overflow, r.protect - item.bounds.left,
                             item.bounds.right - s.rightBoundary});
    }
    const double drift = std::abs(plan.visible.right + kTaskbarLayoutGap - r.protect);
    bool startAnimating = false;
    PCWSTR reason = nullptr;
    if (!r.arranged) reason = L"not-arranged";
    else if (r.invalid) reason = L"invalid-pass";
    else if (!SameReservationLayout(layout)) reason = L"layout-changed";
    else if (!FixedButtonsUnchanged(r.buttons, s.buttons)) reason = L"fixed-buttons";
    else if (!FlowStartFits(s, r.verified ? nullptr : L"check", &startAnimating)) {
        // Only defer when the native slot has cleared and its visual is still moving.
        if (retryEnter && r.base && !r.enterRechecked && startAnimating &&
            drift <= kLayoutTolerance && CanReserveForCollision(layout, plan, r.startId)) {
            *retryEnter = true;
            return false;
        }
        reason = L"native-start";
    } else if (!(drift <= kLayoutTolerance) || overflow > kLayoutTolerance) {
        reason = drift <= kLayoutTolerance ? L"app-overflow" : L"protect-drift";
        if (retryEnter && overflow > kLayoutTolerance) {
            // A small displacement may settle. Never use this window for acceptance.
            if (!r.base) reason = L"not-measured";
            else if (r.enterRechecked) reason = L"retry-used";
            else if (!(drift <= kLayoutTolerance ||
                       (overflow <= kTaskbarLayoutGap && drift <= kTaskbarLayoutGap))) {
                reason = L"protect-drift";
            } else if (plan.reason != ClockTrayReason::None && !CanReserveForCollision(layout, plan, r.startId, true)) {
                reason = L"unsafe-plan";
            } else {
                *retryEnter = true;
                Wh_Log(L"[reserve] enter-wait overflow=%.2f drift=%.2f", overflow, drift);
                return false;
            }
        }
    }
    if (!reason) return true;
    LogTrayAnchor(L"rejected", layout, plan);
    Wh_Log(L"[reserve] rejected phase=%s reason=%s overflow=%.2f drift=%.2f",
           retryEnter ? L"enter" : L"update", reason, overflow, drift);
    return false;
}

// Keep the owner and the one-attempt latch until an uncapped pass is observed.
// Keep the existing cap during a temporary collision while Windows rearranges
// buttons. The normal trial timer masks the clock and bounds the wait.
bool RecheckCrowdedTray(const ClockTrayLayout& layout, const ClockTrayPlan& plan) {
    auto& r = g_reserve;
    const auto& s = layout.snapshot;
    if (!r.owner || !r.verified || r.pending || r.releasing || r.invalid || !r.arranged ||
        !SameReservationLayout(layout) || !FixedButtonsUnchanged(r.buttons, s.buttons) ||
        std::abs(plan.visible.right + kTaskbarLayoutGap - r.protect) > kLayoutTolerance ||
        (r.startId && ReadFlowStart(s).identity != r.startId) ||
        (plan.reason != ClockTrayReason::None &&
         !CanReserveForCollision(layout, plan, r.startId))) return false;
    auto source = g_clockTrayPlacement->layoutItems.get();
    if (!source) return false;
    auto current = ReadTaskbarLoad(source.Count(), s);
    if (current.items <= 0 || !current.apps || current == r.lastRecheck) return false;
    r.lastRecheck = current;
    r.verified = r.startReported = false;
    Wh_Log(L"[reserve] crowd-check items=%d apps=%d limit=%.2f",
           current.items, current.apps, r.width - r.protect);
    BeginPlacedTrial(L"crowded");
    StartClockTrayArrangeDeadline();
    return true;
}

void CheckReleaseSlack(FrameworkElement repeater, double desired) {
    auto& r = g_reserve;
    auto source = g_clockTrayPlacement->layoutItems.get();
    if (!source || source.Count() >= r.sourceCount ||
        !HasReleaseSlack(desired, r.width - r.protect)) return;
    r.releasing = r.pending = true;
    r.started = GetTickCount64();
    r.releaseRetries = 0;
    r.naturalMeasured = false;
    r.naturalDesired = 0;
    Wh_Log(L"[reserve] release reason=slack limit=%.2f desired=%.2f count=%d initial=%d",
           r.width - r.protect, desired, source.Count(), r.sourceCount);
    StartClockTrayArrangeDeadline();
    ApplyClockTrayStep(r.generation, [&] { repeater.InvalidateMeasure(); });
}

bool ReclaimIfNeeded(FrameworkElement repeater, const ClockTrayLayout& layout,
                     const ClockTrayPlan& plan) {
    auto& r = g_reserve;
    if (!r.releasing || r.invalid || !SameReservationLayout(layout) ||
        !FixedButtonsUnchanged(r.buttons, layout.snapshot.buttons) ||
        std::abs(plan.visible.right + kTaskbarLayoutGap - r.protect) > kLayoutTolerance ||
        (plan.reason != ClockTrayReason::None && !CanReserveForCollision(layout, plan, r.startId))) return false;
    auto source = g_clockTrayPlacement->layoutItems.get();
    if (!source) { r.invalid = true; return false; }
    double limit = r.width - r.protect;
    bool slack = r.naturalMeasured && HasReleaseSlack(r.naturalDesired, limit) &&
                 HasReleaseSlack(layout.snapshot.repeaterDesiredWidth, limit);
    bool safe = plan.reason == ClockTrayReason::None &&
        FlowStartFits(layout.snapshot, L"release") && std::all_of(
        layout.snapshot.flowElements.begin(), layout.snapshot.flowElements.end(), [&](const auto& item) {
            if (item.observedClass != L"Taskbar.TaskListButton") return true;
            auto fits = [&](HorizontalBounds b) {
                return b.left >= r.protect - kLayoutTolerance &&
                       b.right <= layout.snapshot.rightBoundary + kLayoutTolerance;
            };
            return item.slot && fits(*item.slot) && fits(item.bounds);
        });
    if (slack && safe) return false;  // Still need actual clock bounds below.
    // A quick re-open or stale measurement must not start a release/reclaim loop.
    Wh_Log(L"[reserve] reclaim measured=%d slack=%d safe=%d count=%d",
           r.naturalMeasured, slack, safe, source.Count());
    r.sourceCount = std::min(r.sourceCount, source.Count());
    r.startReported = false;
    r.releasing = r.verified = r.arranged = false;
    BeginPlacedTrial(L"reclaim");
    StartClockTrayArrangeDeadline();
    ApplyClockTrayStep(r.generation, [&] { repeater.InvalidateMeasure(); });
    return true;
}

// After an interrupted release, re-arm only on an independently validated
// uncapped placement. Never reset the one-attempt guard on a failed trial.
void ConfirmReleaseRecovery(const ClockTrayLayout& layout, HorizontalBounds actual) {
    if (!g_trialSpent || g_reserve.owner || !CanLimitLayout(layout)) return;
    // A normal uncapped placement can also recover from an earlier failed
    // trial. Require extra clearance so a boundary animation cannot rearm it.
    if (!g_releaseRecovery && CheckClockTrayHorizontalBounds(layout.snapshot, layout.screenLeft,
            {actual.left, actual.right + kTaskbarLayoutGap}) != ClockTrayReason::None) return;
    double limit = layout.snapshot.contentWidth - actual.right - kTaskbarLayoutGap;
    if (!HasReleaseSlack(layout.snapshot.repeaterDesiredWidth, limit)) return;
    g_releaseRecovery = false;
    g_trialSpent = false;
    Wh_Log(L"[reserve] uncapped placement verified desired=%.2f limit=%.2f rearmed=1",
           layout.snapshot.repeaterDesiredWidth, limit);
}

void FinishRelease() {
    Wh_Log(L"[reserve] released layout verified desired=%.2f rearmed=1", g_reserve.naturalDesired);
    g_reserve = {};
    g_trialSpent = false;
}

bool TryAttachClockTray(FrameworkElement clock, const AnchorSample* anchor) {
    auto generation = g_clockTray.generation;
    if (!clock || g_clockTrayWorkActive || !ClockTrayWorkIsCurrent(generation) ||
        g_clockTrayPlacement->placed || !ClockTrayDisplayIsSupported()) {
        return false;
    }
    auto& placement = *g_clockTrayPlacement;
    ClockTrayWorkScope work;
    PCWSTR stage = L"validate";
    try {
        if (placement.nativeSettleUntil && !g_reserve.owner) {
            auto now = GetTickCount64();
            if (now < placement.nativeSettleUntil) {
                // A layout rebind may have replaced the original delay with a shorter timer.
                auto remaining = static_cast<unsigned>(placement.nativeSettleUntil - now);
                StartClockTrayArrangeDeadline(true, std::max(remaining, 16u));
                return false;
            }
            placement.nativeSettleUntil = 0;
            g_clockTray.lastNativeAttempt.reset();
            Wh_Log(L"[reserve] native-settled reading fresh layout");
        }
        auto originalParent =
            Media::VisualTreeHelper::GetParent(clock).try_as<Controls::Panel>();
        if (!originalParent || originalParent.Name() != L"SystemTrayFrameGrid") {
            Wh_Log(L"[clock-tray] unexpected clock parent");
            SetClockTrayResult(ClockTrayState::NativeWaiting,
                               ClockTrayReason::UnsupportedLayout);
            return false;
        }
        auto frame =
            Media::VisualTreeHelper::GetParent(originalParent)
                .try_as<FrameworkElement>();
        if (!frame ||
            winrt::get_class_name(frame) != L"SystemTray.SystemTrayFrame") {
            SetClockTrayResult(ClockTrayState::NativeWaiting,
                               ClockTrayReason::UnsupportedLayout);
            return false;
        }
        auto root = GetNativeTrayRoot(frame);
        if (!root || !root.IsLoaded()) {
            SetClockTrayResult(ClockTrayState::AwaitingLayout,
                               ClockTrayReason::None);
            return false;
        }
        auto nativeGrid = originalParent.try_as<Controls::Grid>();
        int columnIndex = Controls::Grid::GetColumn(clock);
        if (nativeGrid && (columnIndex < 0 || Controls::Grid::GetColumnSpan(clock) != 1 ||
            static_cast<uint32_t>(columnIndex) >= nativeGrid.ColumnDefinitions().Size())) {
            Wh_Log(L"[clock-tray] native column unavailable parent=%s column=%d span=%d count=%u",
                   winrt::get_class_name(originalParent).c_str(), columnIndex,
                   Controls::Grid::GetColumnSpan(clock), nativeGrid ? nativeGrid.ColumnDefinitions().Size() : 0);
            SetClockTrayResult(ClockTrayState::NativeWaiting, ClockTrayReason::UnsupportedLayout);
            return false;
        }
        Controls::ColumnDefinition nativeColumn = nativeGrid
            ? nativeGrid.ColumnDefinitions().GetAt(columnIndex) : nullptr;
        double nativeWidth = ReadClockTrayNativeExtentWidth(originalParent, nativeColumn, columnIndex);
        double nativeStackClockWidth = nativeGrid ? 0 : clock.DesiredSize().Width;
        if (nativeWidth <= 0 || !std::isfinite(nativeStackClockWidth) ||
            (!nativeGrid && nativeStackClockWidth <= 0)) {
            SetClockTrayResult(ClockTrayState::AwaitingLayout, ClockTrayReason::UnknownMetrics);
            return false;
        }
        auto repeater = FindTaskbarRepeater(root);
        stage = L"layout";
        auto layout = ReadClockTrayLayout(root, repeater);
        if (!layout) {
            SetClockTrayResult(ClockTrayState::NativeWaiting,
                               ClockTrayReason::UnsupportedLayout);
            return false;
        }
        stage = L"metrics";
        auto metrics = ReadClockTrayMetrics(clock);
        auto appearance = LeftClockTrayAppearance(ReadNativeTrayAppearance(FindNativeTrayPanel(root)));
        auto clockMargin = clock.Margin();
        auto key = MakeClockTrayRetryKey(*layout, metrics, appearance, clock,
                                        clockMargin, ClockTrayWindowHeight(root));
        auto source = repeater.as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>().ItemsSourceView();
        key.identities.push_back(reinterpret_cast<uintptr_t>(winrt::get_abi(source)));
        // The visible row can stay identical as more apps enter overflow.
        if (source) key.values.push_back(source.Count());
        // Releasing a binding or replacing a local style is an effective
        // ownership change even when the resulting text width stays equal.
        for (auto property : {Controls::Grid::ColumnProperty(), Controls::Grid::ColumnSpanProperty(),
                 Controls::Grid::RowProperty(), Controls::Grid::RowSpanProperty(),
                 FrameworkElement::HorizontalAlignmentProperty(), FrameworkElement::VerticalAlignmentProperty()}) {
            key.values.push_back(clock.GetBindingExpression(property) ? 1 : 0);
            key.values.push_back(clock.ReadLocalValue(property) == DependencyProperty::UnsetValue() ? 1 : 0);
        }
        if (!ClockTrayBeginNativeAttempt(std::move(key))) return false;
        auto metricsReason = CheckClockTrayMetrics(metrics, ClockTrayWindowHeight(root));
        if (metricsReason != ClockTrayReason::None) {
            SetClockTrayResult(metricsReason == ClockTrayReason::UnknownMetrics
                                   ? ClockTrayState::AwaitingLayout : ClockTrayState::NativeWaiting,
                               metricsReason);
            return false;
        }
        double width = metrics.requiredWidth;
        auto plan = ComputeClockTrayPlan(layout->snapshot, layout->screenLeft, width,
            appearance.margin, appearance.borderThickness, ClampTrayPadding(appearance.padding), clockMargin);
        bool retryEnter = false;
        if (!ReservationMatches(*layout, plan, &retryEnter)) {
            if (retryEnter) {
                // Keep the clock native until a second sample confirms the app bounds.
                g_reserve.enterRechecked = true;
                g_reserve.pending = true;
                g_clockTray.lastNativeAttempt.reset();
                Wh_Log(L"[reserve] enter-recheck delay=250");
                StartClockTrayArrangeDeadline();
                return true;
            }
            SetClockTrayResult(ClockTrayState::NativeWaiting, ClockTrayReason::UnsupportedLayout);
            return false;
        }
        if (anchor && plan.reason != ClockTrayReason::NoSpace)
            LogTrayAnchor(L"recomputed", *layout, plan);
        if (RequestMeasure(clock, repeater, *layout, plan, anchor)) return false;
        if (plan.reason != ClockTrayReason::None) {
            Wh_Log(L"[clock-tray] plan rejected reason=%s visible=%.3f..%.3f boundary=%.3f",
                   ClockTrayReasonName(plan.reason), plan.visible.left, plan.visible.right,
                   layout->snapshot.rightBoundary);
            SetClockTrayResult(ClockTrayState::NativeWaiting,
                               plan.reason);
            if (!anchor && plan.reason == ClockTrayReason::NoSpace &&
                !g_trialSpent && !g_reserve.owner && CanLimitLayout(*layout) &&
                g_clockTray.startupChecks < ARRAYSIZE(kStartupIntervals)) {
                EnsureClockTrayRetry(clock);
                if (ClockTrayWorkIsCurrent(generation) && placement.metricLayoutToken &&
                    placement.clock.get() == clock) {
                    unsigned delay = kStartupIntervals[g_clockTray.startupChecks++];
                    StartClockTrayArrangeDeadline(true, delay);
                }
            }
            return false;
        }
        uint32_t originalIndex = 0;
        if (!originalParent.Children().IndexOf(clock.as<UIElement>(),
                                               originalIndex)) {
            SetClockTrayResult(ClockTrayState::NativeWaiting,
                               ClockTrayReason::ElementReplaced);
            return false;
        }

        if (!ClearClockTrayMetricHooks()) return false;
        Controls::Grid host;
        host.Name(L"TaskbarClockToLeftHost");
        host.HorizontalAlignment(HorizontalAlignment::Left);
        host.VerticalAlignment(VerticalAlignment::Stretch);
        host.Margin(Thickness{plan.hostLeft, 0, 0, 0});
        host.Width(plan.hostWidth);
        // Keep the clock at its natural width while the host still has the
        // previous width. Otherwise the bell shifts the centered text for a frame.
        if (FindClockTrayChromePanel(clock, FindClockTrayTextStack(clock))) {
            Controls::ColumnDefinition contentColumn;
            contentColumn.Width({1, GridUnitType::Auto});
            host.ColumnDefinitions().Append(contentColumn);
        }
        Controls::Grid::SetColumn(host, 0);
        Controls::Grid::SetColumnSpan(
            host, std::max<int>(1, root.ColumnDefinitions().Size()));
        Controls::Grid::SetRow(host, 0);
        Controls::Grid::SetRowSpan(
            host, std::max<int>(1, root.RowDefinitions().Size()));

        Controls::Border decoration;
        decoration.Name(L"TaskbarClockToLeftBackground");
        // The border is the clock's parent now, so it must stay hit-testable;
        // its insets are what the theme applies around the native tray content.
        decoration.HorizontalAlignment(HorizontalAlignment::Stretch);
        decoration.VerticalAlignment(VerticalAlignment::Stretch);

        placement = ClockTrayPlacement{};
        placement.clock = clock;
        placement.root = root;
        placement.originalParent = originalParent;
        placement.originalIndex = originalIndex;
        placement.originalColumn = Controls::Grid::GetColumn(clock);
        placement.originalColumnSpan = Controls::Grid::GetColumnSpan(clock);
        placement.originalRow = Controls::Grid::GetRow(clock);
        placement.originalRowSpan = Controls::Grid::GetRowSpan(clock);
        placement.originalHorizontalAlignment = clock.HorizontalAlignment();
        placement.originalVerticalAlignment = clock.VerticalAlignment();
        placement.appliedVerticalAlignment = VerticalAlignment::Stretch;
        placement.unsetProperties =
            ClockTrayUnsetProperty<int>(clock, Controls::Grid::ColumnProperty(), 1) |
            ClockTrayUnsetProperty<int>(clock, Controls::Grid::ColumnSpanProperty(), 2) |
            ClockTrayUnsetProperty<int>(clock, Controls::Grid::RowProperty(), 4) |
            ClockTrayUnsetProperty<int>(clock, Controls::Grid::RowSpanProperty(), 8) |
            ClockTrayUnsetProperty<HorizontalAlignment>(clock,
                FrameworkElement::HorizontalAlignmentProperty(), 16) |
            ClockTrayUnsetProperty<VerticalAlignment>(clock,
                FrameworkElement::VerticalAlignmentProperty(), 32);
        placement.host = host;
        placement.decoration = decoration;
        placement.plan = plan;
        placement.nativeColumn = nativeColumn;
        placement.metrics = metrics;
        placement.observedMetrics = metrics;
        placement.arrangeWaitStart = GetTickCount64();
        g_clockTray.startupChecks = ARRAYSIZE(kStartupIntervals);
        placement.placed = true;
        g_clockTrayCleanupPending = true;

        stage = L"remove-clock";
        placement.detachedClock = clock;
        ApplyClockTrayStep(generation, [&] {
            originalParent.Children().RemoveAt(originalIndex);
        });
        SetClockTrayProperty(clock, Controls::Grid::ColumnProperty(),
                             0, 1, generation);
        SetClockTrayProperty(clock, Controls::Grid::ColumnSpanProperty(),
                             1, 2, generation);
        SetClockTrayProperty(clock, Controls::Grid::RowProperty(),
                             0, 4, generation);
        SetClockTrayProperty(clock, Controls::Grid::RowSpanProperty(),
                             1, 8, generation);
        SetClockTrayProperty(clock, FrameworkElement::HorizontalAlignmentProperty(),
                             HorizontalAlignment::Stretch, 16, generation);
        SetClockTrayProperty(clock, FrameworkElement::VerticalAlignmentProperty(),
                             placement.appliedVerticalAlignment, 32, generation);
        // Faithful structure: the decoration is the clock's parent, so the
        // theme's Margin and BorderThickness inset the content exactly as they
        // inset the native tray's icons.
        stage = L"attach-child";
        ApplyClockTrayStep(generation, [&] { decoration.Child(clock.as<UIElement>()); });
        placement.detachedClock = nullptr;
        stage = L"append-host";
        ApplyClockTrayStep(generation, [&] { host.Children().Append(decoration); });
        ApplyClockTrayStep(generation, [&] { root.Children().Append(host.as<UIElement>()); });
        stage = L"appearance";
        ApplyClockTrayStep(generation, [&] { MirrorNativeTrayAppearance(root); });
        stage = L"size-hook";
        auto weakClock = winrt::make_weak(clock);
        placement.clockSizeToken = clock.SizeChanged(
            [weakClock, generation](winrt::Windows::Foundation::IInspectable const&,
                        SizeChangedEventArgs const&) {
                try {
                    if (!g_clockTrayWorkActive && ClockTrayWorkIsCurrent(generation) &&
                        weakClock.get() == g_clockTrayPlacement->clock.get()) {
                        g_clockTrayPlacement->metricsDirty = true;
                    }
                } catch (...) {
                    Wh_Log(L"[clock-tray] size handling failed: %08X",
                           winrt::to_hresult());
                }
            });
        placement.clockSizeOwner = clock;
        g_clockTrayCleanupPending = true;
        ApplyClockTrayStep(generation, [] {});
        stage = L"metrics-hooks";
        WatchClockTrayMetrics(clock, generation);
        if (g_reserve.owner) {
            stage = L"settle";
            BeginPlacedTrial(L"attached");
        }
        StartClockTrayArrangeDeadline();
        SetClockTrayResult(ClockTrayState::Placing, ClockTrayReason::None);
        return true;
    } catch (...) {
        Wh_Log(L"[clock-tray] attach failed stage=%s hr=%08X",
               stage, winrt::to_hresult());
        if (generation == g_clockTray.generation) {
            RestoreClockTray(ClockTrayReason::UnsupportedLayout);
        }
        return false;
    }
}

void UpdateClockTrayPlacement() {
    auto generation = g_clockTray.generation;
    if (g_clockTrayWorkActive || !ClockTrayWorkIsCurrent(generation) ||
        !g_clockTrayPlacement->placed) {
        return;
    }
    auto& placement = *g_clockTrayPlacement;
    if (!ClockTrayDisplayIsSupported()) {
        RestoreClockTray(ClockTrayReason::UnsupportedLayout);
        return;
    }
    if (g_reserve.pending) return;
    if (ClockTrayChromeRefreshPending()) return;
    ClockTrayWorkScope work;
    auto clock = placement.clock.get();
    auto host = placement.host;
    auto root = placement.root.get();
    if (!clock || !host || !root) {
        RestoreClockTray(ClockTrayReason::ElementReplaced);
        return;
    }
    try {
        if (Media::VisualTreeHelper::GetParent(clock) != placement.decoration) {
            RestoreClockTray(ClockTrayReason::TargetOwned);
            return;
        }
        ReadClockTrayNativeExtentWidth(
            placement.originalParent.get(), placement.nativeColumn,
            placement.originalColumn);
        if (placement.layoutTrackingDirty) {
            if (!FindClockTrayTextStack(clock)) {
                if (WaitForClockTrayMetrics()) return;
                RestoreClockTray(ClockTrayReason::UnknownMetrics);
                return;
            }
            if (!ClearClockTrayMetricHooks()) throw winrt::hresult_error(E_FAIL);
            WatchClockTrayMetrics(clock, generation);
            if (g_clockTray.state == ClockTrayState::Placing) StartClockTrayArrangeDeadline();
        } else if (placement.textTrackingDirty && !RebindClockTrayTextMetrics(clock, generation)) {
            return;
        }
        if (ClockTrayChromeRefreshPending()) return;
        if (!clock.IsLoaded() || !host.IsLoaded() || !placement.decoration.IsLoaded() ||
            clock.ActualWidth() <= 0 || clock.ActualHeight() <= 0) {
            if (WaitForClockTrayMetrics()) return;
            Wh_Log(L"[clock-tray] arrange deadline loaded=%d,%d,%d clock=%.3fx%.3f",
                   clock.IsLoaded() ? 1 : 0, host.IsLoaded() ? 1 : 0,
                   placement.decoration.IsLoaded() ? 1 : 0, clock.ActualWidth(), clock.ActualHeight());
            RestoreClockTray(ClockTrayReason::UnknownMetrics);
            return;
        }
        auto repeater = FindTaskbarRepeater(root);
        auto layout = ReadClockTrayLayout(root, repeater);
        if (!layout) {
            RestoreClockTray(ClockTrayReason::UnsupportedLayout);
            return;
        }
        auto metrics = placement.observedMetrics.value_or(ClockTrayMetrics{});
        if (placement.metricsDirty || !placement.observedMetrics) metrics = ReadClockTrayMetrics(clock);
        placement.observedMetrics = metrics;
        placement.metricsDirty = false;
        double windowHeight = ClockTrayWindowHeight(root);
        auto metricsReason = CheckClockTrayMetrics(metrics, windowHeight);
        if (metricsReason == ClockTrayReason::UnknownMetrics && WaitForClockTrayMetrics()) {
            metrics = placement.metrics;
            metricsReason = ClockTrayReason::None;
        } else if (metricsReason == ClockTrayReason::None) {
            placement.metricsWaitStart.reset();
        }
        if (metricsReason != ClockTrayReason::None) {
            Wh_Log(L"[clock-tray] metrics rejected lines=%u required=%.3fx%.3f window=%.3f",
                   metrics.lines, metrics.requiredWidth, metrics.requiredHeight, windowHeight);
            RestoreClockTray(metricsReason);
            return;
        }
        auto bounds = clock.TransformToVisual(root.XamlRoot().Content()).TransformBounds(
            {0, 0, static_cast<float>(clock.ActualWidth()), static_cast<float>(clock.ActualHeight())});
        auto boundsReason = CheckClockTrayVerticalBounds(bounds.Y, bounds.Height, windowHeight);
        if (boundsReason != ClockTrayReason::None) {
            RestoreClockTray(boundsReason);
            return;
        }
        auto decoration = placement.decoration;
        auto clockMargin = clock.Margin();
        auto plan = ComputeClockTrayPlan(layout->snapshot, layout->screenLeft,
            metrics.requiredWidth, decoration.Margin(), decoration.BorderThickness(),
            decoration.Padding(), clockMargin);
        if (ReclaimIfNeeded(repeater, *layout, plan)) return;
        if (!ReservationMatches(*layout, plan)) {
            if (RecheckCrowdedTray(*layout, plan)) return;
            RestoreClockTray(ClockTrayReason::UnsupportedLayout);
            return;
        }
        if (RequestMeasure(clock, repeater, *layout, plan)) return;
        if (plan.reason != ClockTrayReason::None) {
            Wh_Log(L"[clock-tray] plan rejected reason=%s visible=%.3f..%.3f boundary=%.3f",
                   ClockTrayReasonName(plan.reason), plan.visible.left, plan.visible.right,
                   layout->snapshot.rightBoundary);
            RestoreClockTray(plan.reason);
            return;
        }
        bool changed = !std::isfinite(host.Width()) || std::abs(host.Width() - plan.hostWidth) > 0.01 ||
                       std::abs(host.Margin().Left - plan.hostLeft) > kLayoutTolerance;
        placement.plan = plan;
        if (!std::isfinite(host.Width()) || std::abs(host.Width() - plan.hostWidth) > 0.01) {
            ApplyClockTrayStep(generation, [&] { host.Width(plan.hostWidth); });
        }
        auto alignment = VerticalAlignment::Stretch;
        if (clock.VerticalAlignment() != placement.appliedVerticalAlignment) {
            RestoreClockTray(ClockTrayReason::TargetOwned);
            return;
        }
        if (alignment != placement.appliedVerticalAlignment) {
            changed = true;
            // Record the intended value before the setter can synchronously reenter.
            placement.appliedVerticalAlignment = alignment;
            SetClockTrayProperty(clock, FrameworkElement::VerticalAlignmentProperty(),
                                 alignment, 32, generation);
        }
        ApplyClockTrayHostOffset();
        if (changed) {
            // Validate the resulting rectangle after XAML has arranged our
            // writes. Old ActualWidth is not evidence that a new width fits.
            placement.metricsDirty = true;
            if (g_clockTray.state == ClockTrayState::Stable) StartClockTrayArrangeDeadline();
            SetClockTrayResult(ClockTrayState::Placing, ClockTrayReason::None);
            return;
        }
        auto boxBounds = ReadClockTrayVisualBounds(decoration, root);
        auto clockBounds = ReadClockTrayVisualBounds(clock, root);
        if (!boxBounds || !clockBounds || clock.ActualWidth() + kLayoutTolerance < metrics.requiredWidth) {
            Wh_Log(L"[clock-tray] arranged metrics boxValid=%d clockValid=%d actualWidth=%.3f requiredWidth=%.3f nativeChrome=%.3f clockMargin=%.3f,%.3f",
                   boxBounds ? 1 : 0, clockBounds ? 1 : 0, clock.ActualWidth(), metrics.requiredWidth,
                   metrics.nativeChromeWidth, clockMargin.Left, clockMargin.Right);
            if (placement.metricsWaitStart && WaitForClockTrayMetrics()) return;
            if (WaitForClockTrayArrange()) return;
            g_clockTray.lastAttemptTooNarrow = boxBounds && clockBounds;
            RestoreClockTray(ClockTrayReason::UnknownMetrics);
            return;
        }
        HorizontalBounds actual{std::min(boxBounds->left, clockBounds->left),
                                std::max(boxBounds->right, clockBounds->right)};
        auto actualReason = CheckClockTrayActualBounds(layout->snapshot, layout->screenLeft, plan, actual);
        if (actualReason != ClockTrayReason::None) {
            Wh_Log(L"[clock-tray] arranged bounds rejected reason=%s planned=%.3f..%.3f actual=%.3f..%.3f",
                   ClockTrayReasonName(actualReason), plan.visible.left, plan.visible.right,
                   actual.left, actual.right);
            RestoreClockTray(actualReason);
            return;
        }
        placement.metrics = metrics;
        if (placement.metricsWaitStart) return;
        if (!StopClockTrayArrangeDeadline()) throw winrt::hresult_error(E_FAIL);
        placement.arrangeWaitStart = 0;
        // A confirmed success is not a failed input. The next safety fallback
        // must allow recovery even if space returns before its deferred check.
        g_clockTray.lastNativeAttempt.reset();
        SetClockTrayResult(ClockTrayState::Stable, ClockTrayReason::None);
        if (g_reserve.owner) {
            if (!g_reserve.verified) {
                if (!g_reserve.previewVisible)
                    ApplyClockTrayStep(generation, [&] { host.ClearValue(UIElement::OpacityProperty()); });
                g_reserve.previewVisible = false;
                ApplyClockTrayStep(generation, [&] { host.ClearValue(UIElement::IsHitTestVisibleProperty()); });
                g_reserve.verified = true;
                Wh_Log(L"[reserve] verified actual=%.2f..%.2f limit=%.2f", actual.left,
                       actual.right, g_reserve.width - g_reserve.protect);
            } else if (g_reserve.releasing) {
                FinishRelease();
            } else {
                CheckReleaseSlack(repeater, layout->snapshot.repeaterDesiredWidth);
            }
        } else if (g_trialSpent) {
            ConfirmReleaseRecovery(*layout, actual);
        }
    } catch (...) {
        Wh_Log(L"[clock-tray] placement update failed: %08X",
               winrt::to_hresult());
        if (generation == g_clockTray.generation) {
            RestoreClockTray(ClockTrayReason::UnsupportedLayout);
        }
    }
}

void RestoreClockTray(ClockTrayReason reason) {
    if (!g_clockTrayPlacement) return;
    auto& placement = *g_clockTrayPlacement;
    if (placement.restoring) return;
    const bool disabling = reason == ClockTrayReason::UserDisabled;
    if (reason == ClockTrayReason::UnknownMetrics && !g_clockTray.lastAttemptTooNarrow) {
        // A transient text rebuild is not a rejected layout/width input.
        g_clockTray.lastNativeAttempt.reset();
    }
    const bool recoverRelease = !disabling && (g_releaseRecovery ||
        (reason == ClockTrayReason::UnknownMetrics && g_reserve.releasing &&
         g_reserve.verified && !g_reserve.invalid));
    ClockTrayWorkScope work;
    placement.restoring = true;
    ReleaseMeasure(disabling ? L"disabled" : ClockTrayReasonName(reason));
    InvalidateClockTrayWork(reason, ClockTrayState::Restoring);
    bool subscriptionsRemoved = true;
    try {
        if (auto owner = placement.clockSizeOwner.get()) {
            if (placement.clockSizeToken) {
                owner.SizeChanged(*placement.clockSizeToken);
            }
        }
        placement.clockSizeToken.reset();
        placement.clockSizeOwner = {};
    } catch (...) {
        subscriptionsRemoved = false;
        Wh_Log(L"[clock-tray] size removal failed: %08X", winrt::to_hresult());
    }
    if (!ClearClockTrayAppearanceHooks()) subscriptionsRemoved = false;
    if (!ClearClockTrayMetricHooks()) subscriptionsRemoved = false;

    auto clock = placement.clock.get();
    if (!clock) clock = placement.detachedClock;
    auto host = placement.host;
    auto root = placement.root.get();
    auto decoration = placement.decoration;
    auto originalParent = placement.originalParent.get();
    bool nativeWaiting = clock && !placement.placed && !placement.detachedClock && !placement.changedProperties;
    bool restored = false;
    bool released = !clock;
    try {
        if (nativeWaiting) {
            // A native waiting record owns observers, never the native parent.
            released = true;
        } else if (clock) {
            auto parent = Media::VisualTreeHelper::GetParent(clock);
            bool external = parent && parent != decoration && parent != host &&
                            parent != originalParent;
            if (external) {
                // Never remove the clock from a different mod's parent.
                reason = ClockTrayReason::TargetOwned;
                released = true;
            } else {
                auto nativeParentIsValid = [&] {
                    return originalParent && originalParent.IsLoaded() &&
                           root && root.IsLoaded() && originalParent.XamlRoot() &&
                           originalParent.XamlRoot() == root.XamlRoot();
                };
                if (!nativeParentIsValid()) {
                    throw winrt::hresult_error(E_PENDING);
                }
                if (!parent && placement.detachedClock != clock) {
                    // An unparented element without our handoff record is not ours.
                    throw winrt::hresult_error(E_ABORT);
                }
                if (parent == decoration || parent == host) {
                    placement.detachedClock = clock;
                    if (parent == decoration && decoration.Child() == clock) {
                        decoration.Child(nullptr);
                    } else if (parent == host) {
                        uint32_t index = 0;
                        if (host.Children().IndexOf(clock.as<UIElement>(), index)) {
                            host.Children().RemoveAt(index);
                        }
                    }
                }
                parent = Media::VisualTreeHelper::GetParent(clock);
                if (!parent && nativeParentIsValid()) {
                    auto children = originalParent.Children();
                    children.InsertAt(std::min<uint32_t>(placement.originalIndex,
                                                        children.Size()),
                                      clock.as<UIElement>());
                }
                if (Media::VisualTreeHelper::GetParent(clock) != originalParent ||
                    !nativeParentIsValid()) {
                    throw winrt::hresult_error(E_ABORT);
                }
                placement.detachedClock = nullptr;
                RestoreClockTrayProperty(clock, originalParent,
                    Controls::Grid::ColumnProperty(), placement.originalColumn, 0, 1);
                RestoreClockTrayProperty(clock, originalParent,
                    Controls::Grid::ColumnSpanProperty(), placement.originalColumnSpan, 1, 2);
                RestoreClockTrayProperty(clock, originalParent,
                    Controls::Grid::RowProperty(), placement.originalRow, 0, 4);
                RestoreClockTrayProperty(clock, originalParent,
                    Controls::Grid::RowSpanProperty(), placement.originalRowSpan, 1, 8);
                RestoreClockTrayProperty(clock, originalParent,
                    FrameworkElement::HorizontalAlignmentProperty(),
                    placement.originalHorizontalAlignment, HorizontalAlignment::Stretch, 16);
                RestoreClockTrayProperty(clock, originalParent,
                    FrameworkElement::VerticalAlignmentProperty(),
                    placement.originalVerticalAlignment, placement.appliedVerticalAlignment, 32);
                restored = Media::VisualTreeHelper::GetParent(clock) == originalParent &&
                           nativeParentIsValid();
                released = restored;
            }
        }
    } catch (...) {
        Wh_Log(L"[clock-tray] restore failed: %08X", winrt::to_hresult());
    }
    bool containersRemoved = false;
    if (released) try {
        if (decoration && decoration.Child()) {
            throw winrt::hresult_error(E_PENDING);
        }
        if (host) {
            // Only the empty decoration is ours to remove. Keep unexpected children.
            if (host.Children().Size() == 1 && host.Children().GetAt(0) == decoration) {
                host.Children().RemoveAt(0);
            }
            if (host.Children().Size() != 0 || (decoration && decoration.Child())) {
                throw winrt::hresult_error(E_PENDING);
            }
            auto parent = Media::VisualTreeHelper::GetParent(host);
            if (parent && parent == root) {
                uint32_t index = 0;
                if (root.Children().IndexOf(host.as<UIElement>(), index)) {
                    root.Children().RemoveAt(index);
                }
            }
            if (Media::VisualTreeHelper::GetParent(host) || host.Children().Size() ||
                (decoration && decoration.Child())) {
                throw winrt::hresult_error(E_PENDING);
            }
        }
        containersRemoved = true;
    } catch (...) {
        Wh_Log(L"[clock-tray] container cleanup failed: %08X",
               winrt::to_hresult());
    }
    bool complete = released && containersRemoved && subscriptionsRemoved;
    placement.restoring = false;
    if (complete) {
        if (disabling) {
            g_clockTrayPlacement.reset();
        } else {
            placement = ClockTrayPlacement{};
        }
    }
    g_releaseRecovery = recoverRelease && complete && restored;
    if (g_releaseRecovery) Wh_Log(L"[reserve] release recovery waiting for safe placement");
    g_clockTrayCleanupPending = !complete;
    SetClockTrayResult(!complete ? ClockTrayState::Restoring :
                      disabling ? ClockTrayState::Disabled :
                      ClockTrayState::NativeWaiting, reason);
    Wh_Log(L"[clock-tray] restored reason=%s accepted=%d cleanup=%d",
           ClockTrayReasonName(reason), restored ? 1 : 0, complete ? 1 : 0);
    if (complete && (restored || nativeWaiting) && !disabling && g_callbacksEnabled) {
        EnsureClockTrayRetry(clock);
    }
}
// END CLOCK TRAY LAYOUT (P2)

HRESULT WINAPI TaskbarFrame_get_Alignment_Hook(void* pThis, int* alignment) {
    HRESULT result = TaskbarFrame_get_Alignment_Original(pThis, alignment);

    try {
        // The registry watch is authoritative while active. Keep this hook
        // as a fallback without letting a stale getter overwrite its cache.
        if (!g_alignmentRegistryWatchActive && g_callbacksEnabled &&
            SUCCEEDED(result) && alignment) {
            int centeredAlignment = *alignment != 0 ? 1 : 0;
            int previousAlignment =
                g_lastTaskbarCenteredAlignment.exchange(centeredAlignment);
            if (g_callbacksEnabled && previousAlignment >= 0 &&
                previousAlignment != centeredAlignment) {
                QueueKnownClockPlacementUpdate();
            }
        }
    } catch (...) {
        Wh_Log(L"Taskbar alignment handling failed: %08X",
               winrt::to_hresult());
    }

    return result;
}
winrt::weak_ref<FrameworkElement> g_clockContent;
HWND g_primaryClockTaskbar;

void QueueKnownClockPlacementUpdate() {
    if (g_callbacksEnabled && g_clockThreadId == GetCurrentThreadId()) {
        if (auto clock = g_clockTray.clock.get()) QueueClockTrayUpdate(clock);
    }
}

bool ClockBelongsToPrimaryTaskbar(FrameworkElement clock, HWND primary) {
    if (!primary) return false;
    auto content = g_clockContent.get();
    auto knownRoot = content ? content.XamlRoot() : nullptr;
    auto xamlRoot = clock.XamlRoot();
    if (g_primaryClockTaskbar == primary && xamlRoot && xamlRoot == knownRoot) {
        return true;
    }
    if (!knownRoot && !FindExplorerTaskbarByClass(L"Shell_SecondaryTrayWnd")) {
        return true;
    }

    // Taskbars can share a thread, and an old secondary clock can outlive
    // its window. Check an unfamiliar clock's location before claiming it.
    if (!clock.IsLoaded()) return false;

    auto peer = Automation::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(clock);
    RECT taskbar{};
    if (!peer || !GetWindowRect(primary, &taskbar)) return false;
    auto bounds = peer.GetBoundingRectangle();
    double x = bounds.X + bounds.Width / 2.0;
    double y = bounds.Y + bounds.Height / 2.0;
    return bounds.Width > 0 && bounds.Height > 0 &&
           x >= taskbar.left && x < taskbar.right &&
           y >= taskbar.top && y < taskbar.bottom;
}

void UpdateClockPlacement(FrameworkElement content) {
    if (!g_callbacksEnabled || g_clockTrayWorkActive) return;
    DWORD thread = GetCurrentThreadId();
    if (g_clockThreadId && g_clockThreadId != thread) return;
    auto clock = FindAncestor(content, L"SystemTray.OmniButton", L"NotificationCenterButton");
    if (!clock) return;
    auto primary = FindExplorerTaskbarByClass(L"Shell_TrayWnd");
    {
        ClockTrayWorkScope work;
        if (!ClockBelongsToPrimaryTaskbar(clock, primary)) return;
    }
    g_clockThreadId = thread;
    g_clockContent = content;
    g_primaryClockTaskbar = primary;
    QueueClockTrayUpdate(clock);
}

void UpdateKnownClocksCallback(void*) {
    try {
        if (auto content = g_clockContent.get()) UpdateClockPlacement(content);
    } catch (...) {
        Wh_Log(L"Known clock update failed: %08X", winrt::to_hresult());
    }
}

void CleanupTaskbarStateCallback(void*) {
    RestoreClockTray(ClockTrayReason::UserDisabled);
    if (!g_clockTrayCleanupPending) {
        g_clockContent = {};
        g_primaryClockTaskbar = nullptr;
    }
}

bool RunOnTaskbarThread(RunFromWindowThreadProc procedure, void* parameter,
                        PCWSTR operation) {
    auto taskbarWindows = FindExplorerTaskbarWindows();
    if (taskbarWindows.empty()) {
        Wh_Log(L"%s skipped: taskbar window not found", operation);
        return false;
    }

    DWORD expectedThreadId = g_clockThreadId;
    for (HWND taskbarWindow : taskbarWindows) {
        if (RunFromWindowThread(taskbarWindow, procedure, parameter,
                                expectedThreadId)) {
            return true;
        }
    }

    Wh_Log(L"%s failed on all %u taskbar-thread windows", operation,
           static_cast<unsigned>(taskbarWindows.size()));
    return false;
}

// BEGIN REGISTRY ALIGNMENT DISPATCH
void ApplyRegistryAlignmentCallback(void*) {
    if (!g_callbacksEnabled) {
        return;
    }

    // Read the latest value on the UI thread, not the value from a possibly
    // older notification. Quick back-and-forth switches cannot apply stale data.
    DWORD value = MAXDWORD;
    DWORD size = sizeof(value);
    LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER, kAlignmentWatchKey, L"TaskbarAl",
        RRF_RT_REG_DWORD, nullptr, &value, &size);
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"[alignment-watch] UI alignment read failed: %ld", status);
        return;
    }

    int alignment = value != 0 ? 1 : 0;
    int previous = g_lastTaskbarCenteredAlignment.exchange(alignment);
    if (previous == alignment) {
        return;
    }
    UpdateKnownClocksCallback(nullptr);
}

void ApplyRegistryAlignmentSynchronously() {
    try {
        if (g_callbacksEnabled) {
            RunOnTaskbarThread(ApplyRegistryAlignmentCallback, nullptr,
                              L"Alignment notification");
        }
    } catch (...) {
        Wh_Log(L"[alignment-watch] UI dispatch failed: %08X",
               winrt::to_hresult());
    }
}
// END REGISTRY ALIGNMENT DISPATCH

void UpdateKnownClocksSynchronously() {
    RunOnTaskbarThread(UpdateKnownClocksCallback, nullptr,
                       L"Clock placement update");
}
bool CleanupTaskbarStateSynchronously() {
    if (RunOnTaskbarThread(CleanupTaskbarStateCallback, nullptr, L"Clock layout cleanup")) return true;
    auto content = g_clockContent.get();
    if (!content && g_clockTrayPlacement) content = g_clockTrayPlacement->clock.get();
    if (!content) return !g_clockTrayCleanupPending;
    try {
        auto dispatcher = content.Dispatcher();
        if (!dispatcher) return false;
        if (dispatcher.HasThreadAccess()) {
            CleanupTaskbarStateCallback(nullptr);
        } else {
            dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::High,
                [] { CleanupTaskbarStateCallback(nullptr); }).get();
        }
        return true;
    } catch (...) {
        Wh_Log(L"Clock dispatcher cleanup failed: %08X", winrt::to_hresult());
        return false;
    }
}

void WINAPI DateTimeIconContent_OnApplyTemplate_Hook(void* pThis) {
    DateTimeIconContent_OnApplyTemplate_Original(pThis);

    try {
        FrameworkElement content = nullptr;
        IUnknown* contentUnknown = pThis ? ((IUnknown**)pThis)[1] : nullptr;
        if (contentUnknown &&
            SUCCEEDED(contentUnknown->QueryInterface(
                winrt::guid_of<FrameworkElement>(),
                winrt::put_abi(content)))) {
            UpdateClockPlacement(content);
        }
    } catch (...) {
        Wh_Log(L"Clock template handling failed: %08X",
               winrt::to_hresult());
    }
}

HRESULT WINAPI BadgeIconContent_get_ViewModel_Hook(LPVOID pThis,
                                                    LPVOID pArgs) {
    HRESULT result = BadgeIconContent_get_ViewModel_Original(pThis, pArgs);

    try {
        winrt::Windows::Foundation::IInspectable object = nullptr;
        winrt::check_hresult(
            ((IUnknown*)pThis)
                ->QueryInterface(
                    winrt::guid_of<
                        winrt::Windows::Foundation::IInspectable>(),
                    winrt::put_abi(object)));

        if (winrt::get_class_name(object) ==
            L"SystemTray.DateTimeIconContent") {
            auto content = object.as<FrameworkElement>();
            if (content.IsLoaded()) {
                UpdateClockPlacement(content);
            }
        }
    } catch (...) {
        Wh_Log(L"Clock ViewModel handling failed: %08X",
               winrt::to_hresult());
    }

    return result;
}

std::vector<HWND> FindExplorerTaskbarWindows() {
    struct TaskbarWindows {
        DWORD preferredThreadId;
        HWND preferredSystemTrayWindow;
        HWND preferredShellTrayWindow;
        std::vector<HWND> preferredOtherWindows;
        HWND systemTrayWindow;
        HWND shellTrayWindow;
    } windows{};
    windows.preferredThreadId = g_clockThreadId;

    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto* windows = reinterpret_cast<TaskbarWindows*>(parameter);
            DWORD processId = 0;
            DWORD threadId = GetWindowThreadProcessId(window, &processId);
            WCHAR className[64];
            if (!threadId || processId != GetCurrentProcessId() ||
                !GetClassName(window, className, ARRAYSIZE(className))) {
                return TRUE;
            }

            if (_wcsicmp(className, L"SystemTray_Main") == 0) {
                if (!windows->systemTrayWindow) {
                    windows->systemTrayWindow = window;
                }
                if (windows->preferredThreadId == threadId &&
                    !windows->preferredSystemTrayWindow) {
                    windows->preferredSystemTrayWindow = window;
                }
            } else if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
                if (!windows->shellTrayWindow) {
                    windows->shellTrayWindow = window;
                }
                if (windows->preferredThreadId == threadId &&
                    !windows->preferredShellTrayWindow) {
                    windows->preferredShellTrayWindow = window;
                }
            } else if (windows->preferredThreadId == threadId) {
                windows->preferredOtherWindows.push_back(window);
            }

            return TRUE;
        },
        reinterpret_cast<LPARAM>(&windows));

    std::vector<HWND> result;
    auto appendUnique = [&result](HWND window) {
        if (window && std::find(result.begin(), result.end(), window) ==
                          result.end()) {
            result.push_back(window);
        }
    };

    if (windows.preferredThreadId) {
        appendUnique(windows.preferredSystemTrayWindow);
        appendUnique(windows.preferredShellTrayWindow);
        for (HWND window : windows.preferredOtherWindows) {
            appendUnique(window);
        }
    } else {
        appendUnique(windows.systemTrayWindow);
        appendUnique(windows.shellTrayWindow);
    }

    return result;
}

HWND FindExplorerTaskbarWindow() {
    auto windows = FindExplorerTaskbarWindows();
    return windows.empty() ? nullptr : windows.front();
}

void RefreshTaskbarClock() {
    if (!FindExplorerTaskbarWindow()) {
        return;
    }

    // Windows watches this key for clock changes. Creating and immediately
    // deleting a private value refreshes the already-created clock without
    // changing any user setting.
    constexpr WCHAR valueName[] =
        L"_temp_windhawk_taskbar-clock-to-left";
    HKEY key = nullptr;
    if (RegOpenKeyEx(HKEY_CURRENT_USER,
                     L"Control Panel\\TimeDate\\AdditionalClocks", 0,
                     KEY_WRITE, &key) == ERROR_SUCCESS) {
        if (RegSetValueEx(key, valueName, 0, REG_SZ,
                          reinterpret_cast<const BYTE*>(L""),
                          sizeof(WCHAR)) == ERROR_SUCCESS) {
            RegDeleteValue(key, valueName);
        }
        RegCloseKey(key);
    }
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE module) {
    HRSRC resource =
        FindResource(module, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (!resource) {
        return nullptr;
    }

    HGLOBAL loadedResource = LoadResource(module, resource);
    void* data = loadedResource ? LockResource(loadedResource) : nullptr;
    void* fixedInfo = nullptr;
    UINT size = 0;
    if (!data || !VerQueryValue(data, L"\\", &fixedInfo, &size) || !size) {
        return nullptr;
    }

    return static_cast<VS_FIXEDFILEINFO*>(fixedInfo);
}

HMODULE GetSystemTrayModule() {
    if (HMODULE module = GetModuleHandle(L"SystemTray.dll")) {
        return module;
    }

    if (HMODULE module = GetModuleHandle(L"Taskbar.View.dll")) {
        auto version = GetModuleVersionInfo(module);
        WORD major = version ? HIWORD(version->dwFileVersionMS) : 0;
        if (major && major < 2604) {
            return module;
        }

        // On newer builds the clock implementation is loaded later from
        // SystemTray.dll. Don't latch an ExplorerExtensions fallback before
        // that real module arrives.
        return nullptr;
    }

    return GetModuleHandle(L"ExplorerExtensions.dll");
}

HMODULE GetTaskbarViewModule() {
    if (HMODULE module = GetModuleHandle(L"Taskbar.View.dll")) {
        return module;
    }

    return GetModuleHandle(L"ExplorerExtensions.dll");
}

bool HookTaskbarView(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::get_Alignment(int *))"},
            &TaskbarFrame_get_Alignment_Original,
            TaskbarFrame_get_Alignment_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

bool HookSystemTray(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: void __cdecl winrt::SystemTray::implementation::DateTimeIconContent::OnApplyTemplate(void))"},
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::BadgeIconContent,struct winrt::SystemTray::IBadgeIconContent>::get_ViewModel(void * *))"},
            &BadgeIconContent_get_ViewModel_Original,
            BadgeIconContent_get_ViewModel_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

bool HookTaskbarViewAndSystemTray(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::get_Alignment(int *))"},
            &TaskbarFrame_get_Alignment_Original,
            TaskbarFrame_get_Alignment_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SystemTray::implementation::DateTimeIconContent::OnApplyTemplate(void))"},
            &DateTimeIconContent_OnApplyTemplate_Original,
            DateTimeIconContent_OnApplyTemplate_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::BadgeIconContent,struct winrt::SystemTray::IBadgeIconContent>::get_ViewModel(void * *))"},
            &BadgeIconContent_get_ViewModel_Original,
            BadgeIconContent_get_ViewModel_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

// Only the target measure input changes. Native results and arrange arguments pass through.
using ProbeSize = winrt::Windows::Foundation::Size;
using MeasureAbi = HRESULT(WINAPI*)(void*, void*, ProbeSize, ProbeSize*);
// MSVC x64 instance methods returning Size use a caller-provided result slot.
using LayoutPass = ProbeSize*(__cdecl*)(void*, ProbeSize*, const void*, ProbeSize);
MeasureAbi g_measureAbi;
LayoutPass g_defaultPass, g_dynamicPass, g_unifiedPass, g_arrangePass;

struct MeasureProbe {
    void* base{};
    PCWSTR path{L"unknown"};
};
thread_local MeasureProbe* g_activeMeasure;

HRESULT WINAPI ObserveMeasure(void* owner, void* context, ProbeSize available, ProbeSize* result) {
    if (!g_callbacksEnabled) return g_measureAbi(owner, context, available, result);
    MeasureProbe current;
    auto previous = g_activeMeasure;
    g_activeMeasure = &current;
    const float original = available.Width;
    const bool trial = !previous && g_clockThreadId == GetCurrentThreadId() && g_reserve.owner &&
        winrt::get_abi(g_reserve.owner) == owner && !g_reserve.invalid &&
        ClockTrayWorkIsCurrent(g_reserve.generation);
    const bool natural = trial && g_reserve.releasing;
    if (trial && !natural) {
        available.Width = static_cast<float>(LimitMeasure(original, g_reserve.width, g_reserve.protect));
    }
    HRESULT hr = g_measureAbi(owner, context, available, result);
    if (trial && g_reserve.owner && winrt::get_abi(g_reserve.owner) == owner) {
        bool validWidth = natural ? std::isfinite(original) &&
            std::abs(original - g_reserve.width) <= kLayoutTolerance : available.Width != original;
        if (!current.base || FAILED(hr) || !result || !validWidth ||
            (g_reserve.base && g_reserve.base != current.base)) {
            g_reserve.invalid = true;
            if (g_clockTrayPlacement) g_clockTrayPlacement->geometryDirty = true;
        }
        if (natural && g_reserve.releasing && !g_reserve.invalid) {
            g_reserve.naturalMeasured = true;
            g_reserve.naturalDesired = result->Width;
            Wh_Log(L"[reserve] natural original=%.2f desired=%.2f", original, result->Width);
        } else if (!g_reserve.base || g_reserve.invalid) {
            Wh_Log(L"[reserve] apply original=%.2f sent=%.2f path=%s valid=%d",
                   original, available.Width, current.path, !g_reserve.invalid);
        }
        g_reserve.base = current.base;
    }
    g_activeMeasure = previous;
    return hr;
}

ProbeSize* ObserveDefault(void* base, ProbeSize* out, const void* context, ProbeSize size) {
    if (g_activeMeasure) *g_activeMeasure = {base, L"default"};
    return g_defaultPass(base, out, context, size);
}

ProbeSize* ObserveDynamic(void* base, ProbeSize* out, const void* context, ProbeSize size) {
    if (g_activeMeasure) *g_activeMeasure = {base, L"dynamic"};
    return g_dynamicPass(base, out, context, size);
}

ProbeSize* ObserveUnified(void* base, ProbeSize* out, const void* context, ProbeSize size) {
    // A nested default/dynamic pass can still identify the more specific path.
    if (g_activeMeasure && !g_activeMeasure->base) *g_activeMeasure = {base, L"unified"};
    return g_unifiedPass(base, out, context, size);
}

ProbeSize* ObserveArrange(void* base, ProbeSize* out, const void* context, ProbeSize size) {
    auto result = g_arrangePass(base, out, context, size);
    if (g_callbacksEnabled && g_clockThreadId == GetCurrentThreadId() && g_reserve.owner &&
        base && g_reserve.base == base && ClockTrayWorkIsCurrent(g_reserve.generation)) {
        if (!out || result != out || !std::isfinite(size.Width) || !std::isfinite(out->Width) ||
            std::abs(size.Width - g_reserve.width) > kLayoutTolerance ||
            std::abs(out->Width - g_reserve.width) > kLayoutTolerance) g_reserve.invalid = true;
        if (g_reserve.invalid && g_clockTrayPlacement) g_clockTrayPlacement->geometryDirty = true;
        g_reserve.arranged = true;
    }
    return result;
}

void HookTrayReservation(HMODULE module) {
           // Leave the WinRT ArrangeOverride entry used by Start-left untouched.
           // Taskbar.View.dll, ExplorerExtensions.dll
           WindhawkUtils::SYMBOL_HOOK probes[] = {
        { {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::MeasureOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
          &g_measureAbi, ObserveMeasure, true },
        { {LR"(public: struct winrt::Windows::Foundation::Size __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::MeasureOverride_Default(struct winrt::Microsoft::UI::Xaml::Controls::VirtualizingLayoutContext const &,struct winrt::Windows::Foundation::Size))"},
          &g_defaultPass, ObserveDefault, true },
        { {LR"(public: struct winrt::Windows::Foundation::Size __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::MeasureOverride_TaskbarDynamicIconScaling(struct winrt::Microsoft::UI::Xaml::Controls::VirtualizingLayoutContext const &,struct winrt::Windows::Foundation::Size))"},
          &g_dynamicPass, ObserveDynamic, true },
        { {LR"(public: struct winrt::Windows::Foundation::Size __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::MeasureOverride(struct winrt::Microsoft::UI::Xaml::Controls::VirtualizingLayoutContext const &,struct winrt::Windows::Foundation::Size))"},
          &g_unifiedPass, ObserveUnified, true },
        { {LR"(public: struct winrt::Windows::Foundation::Size __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::ArrangeOverride(struct winrt::Microsoft::UI::Xaml::Controls::VirtualizingLayoutContext const &,struct winrt::Windows::Foundation::Size))"},
          &g_arrangePass, ObserveArrange, true },
    };
    bool ok = WindhawkUtils::HookSymbols(module, probes, ARRAYSIZE(probes));
    g_measureReady = ok && g_measureAbi && g_arrangePass && (g_defaultPass || g_dynamicPass || g_unifiedPass);
    auto v = GetModuleVersionInfo(module);
    Wh_Log(L"[reserve] build=" WH_MOD_VERSION L" view=%u.%u.%u.%u setup=%d measure=%d default=%d dynamic=%d unified=%d arrange=%d ready=%d",
           v ? HIWORD(v->dwFileVersionMS) : 0, v ? LOWORD(v->dwFileVersionMS) : 0,
           v ? HIWORD(v->dwFileVersionLS) : 0, v ? LOWORD(v->dwFileVersionLS) : 0,
           ok, !!g_measureAbi, !!g_defaultPass, !!g_dynamicPass, !!g_unifiedPass, !!g_arrangePass, g_measureReady.load());
}

struct HookSetupGuard {
    ~HookSetupGuard() {
        g_hookSetupInProgress.clear(std::memory_order_release);
    }
};

bool TryHookAvailableModules(bool applyImmediately) {
    // Once both module roles have been attempted, no later DLL load can add
    // useful work. In particular, don't repeatedly invalidate and resolve the
    // same symbol cache if a symbol wasn't available on this Windows build.
    if (g_taskbarViewHookAttempted && g_systemTrayHookAttempted) {
        return g_taskbarViewHooked && g_systemTrayHooked;
    }

    if (g_hookSetupInProgress.test_and_set(std::memory_order_acquire)) {
        return true;
    }
    HookSetupGuard guard;

    if (g_taskbarViewHookAttempted && g_systemTrayHookAttempted) {
        return g_taskbarViewHooked && g_systemTrayHooked;
    }

    HMODULE taskbarViewModule = GetTaskbarViewModule();
    HMODULE systemTrayModule = GetSystemTrayModule();
    bool taskbarViewHookedNow = false;
    bool systemTrayHookedNow = false;
    bool success = true;

    if (taskbarViewModule && taskbarViewModule == systemTrayModule) {
        if (!g_taskbarViewHookAttempted &&
            !g_systemTrayHookAttempted) {
            // Mark the shared module before resolving symbols so a failed
            // attempt isn't repeated from every later LoadLibraryExW call.
            g_taskbarViewHookAttempted = true;
            g_systemTrayHookAttempted = true;
            if (HookTaskbarViewAndSystemTray(taskbarViewModule)) {
                g_taskbarViewHooked = true;
                g_systemTrayHooked = true;
                taskbarViewHookedNow = true;
                systemTrayHookedNow = true;
            } else {
                Wh_Log(L"Failed to hook the shared taskbar module");
                success = false;
            }
        } else {
            // A mixed attempted state is unusual, but can occur if the module
            // candidates change during Explorer startup. Attempt only the role
            // that hasn't been handled yet.
            if (!g_taskbarViewHookAttempted) {
                g_taskbarViewHookAttempted = true;
                if (HookTaskbarView(taskbarViewModule)) {
                    g_taskbarViewHooked = true;
                    taskbarViewHookedNow = true;
                } else {
                    Wh_Log(L"Failed to hook the Windows 11 taskbar layout");
                    success = false;
                }
            }
            if (!g_systemTrayHookAttempted) {
                g_systemTrayHookAttempted = true;
                if (HookSystemTray(systemTrayModule)) {
                    g_systemTrayHooked = true;
                    systemTrayHookedNow = true;
                } else {
                    Wh_Log(L"Failed to hook the Windows 11 system tray");
                    success = false;
                }
            }
        }
    } else {
        if (taskbarViewModule && !g_taskbarViewHookAttempted) {
            g_taskbarViewHookAttempted = true;
            if (HookTaskbarView(taskbarViewModule)) {
                g_taskbarViewHooked = true;
                taskbarViewHookedNow = true;
            } else {
                Wh_Log(L"Failed to hook the Windows 11 taskbar layout");
                success = false;
            }
        }

        if (systemTrayModule && !g_systemTrayHookAttempted) {
            g_systemTrayHookAttempted = true;
            if (HookSystemTray(systemTrayModule)) {
                g_systemTrayHooked = true;
                systemTrayHookedNow = true;
            } else {
                Wh_Log(L"Failed to hook the Windows 11 system tray");
                success = false;
            }
        }
    }

    if (taskbarViewHookedNow) HookTrayReservation(taskbarViewModule);
    if (applyImmediately && (taskbarViewHookedNow || systemTrayHookedNow)) {
        Wh_ApplyHookOperations();
    }

    return success;
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module) {
        TryHookAvailableModules(true);
    }
    return module;
}

BOOL Wh_ModInit() {
    ResetClockTrayForSession();
    Wh_Log(L"[clock-tray] build=" WH_MOD_VERSION L" reservation=always-on");
    g_clockThreadId = 0;
    g_lastTaskbarCenteredAlignment =
        ReadTaskbarUsesCenteredAlignment() ? 1 : 0;
    g_callbacksEnabled = true;

    if (!TryHookAvailableModules(false)) {
        return FALSE;
    }

    HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
    auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
        GetProcAddress(kernelBase, "LoadLibraryExW"));
    if (!loadLibraryExW ||
        !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                        &LoadLibraryExW_Original)) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    TryHookAvailableModules(true);

    if (g_taskbarViewHooked) {
        UpdateKnownClocksSynchronously();
    }
    if (g_systemTrayHooked) {
        RefreshTaskbarClock();
    }
    StartAlignmentRegistryWatch();
}

void Wh_ModBeforeUninit() {
    g_callbacksEnabled = false;
    // Invalidate tray work inside RestoreClockTray on the owning UI thread.
    Wh_Log(L"[clock-tray] unloading; callbacks disabled");
    StopAlignmentRegistryWatch();
    // Revoke all mod-owned XAML delegates and release their containers while
    // the mod code and hooks are still present. The synchronous taskbar-thread
    // call must finish before Windhawk can continue unloading this DLL.
    CleanupTaskbarStateSynchronously();
}

void Wh_ModUninit() {
    g_callbacksEnabled = false;
    StopAlignmentRegistryWatch();
    // Retry incomplete cleanup before the DLL can unload.
    if (g_clockTrayCleanupPending) {
        CleanupTaskbarStateSynchronously();
    }
    if (g_clockTrayCleanupPending) {
        Wh_Log(L"[clock-tray] cleanup incomplete after synchronous retry; unloading");
    }
}
