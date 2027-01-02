// ==WindhawkMod==
// @id              taskbar-collapse-to-running
// @name            Taskbar collapse to running apps
// @description     Collapse taskbar down to running apps and reveal them on demand.
// @version         1.2.0
// @author          Lars
// @github          https://github.com/LarsGudm
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar collapse to running apps

Click the empty part of the taskbar to display only running apps. Click again to reveal.
There's also a hover mode to reveal apps when cursor rests on the open taskbar - or use a custom hotkey!

![Demo](https://i.imgur.com/jgDv8Su.gif)

## Collapse/Reveal modes
* **Click** - left-click empty taskbar to toggle (default setting)
* **Hover** - rest the cursor on empty taskbar to reveal
* **Rest** - hover, but triggers only below the "Rest speed" setting.
* **Hotkey only** - toggle collapse (default: `Ctrl+Alt+T`)

### Extra options
* **Start** - reveal while Start menu is open (off by default)
* **Deadzone padding** - creates a safe area around taskbar elements where click/hover/rest reveal won't take.

&nbsp;

---

## Credits
\* Visual-tree helpers adapted from **Taskbar Labels** by **m417z** \
\* Thanks to https://easings.net/ for the easing curve values. 

## Notes
\* Built with Claude and tested on Windows 11. \
\* While the mod is enabled, Windows' own taskbar button animations are switched off.

### Other recommended mods
\* [Taskbar Dock Animation](https://windhawk.net/mods/taskbar-dock-animation) 
by **Ph0en1x-dev** - the icon hover effect shown in the gif. \
\* [Taskbar height and icon size](https://windhawk.net/mods/taskbar-icon-size) 
by **m417z** - for icon sizing and spacing.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Hotkey: Ctrl+Alt+T
  $name: Toggle hotkey
  $description: Modifiers Ctrl, Alt, Shift, Win plus one of A-Z, 0-9, F1-F24, Space. Leave empty for no hotkey
- RevealTrigger: click
  $name: Reveal trigger
  $options:
  - click: Click
  - rest: Rest
  - hover: Hover
  - hotkey: Hotkey only
- NarrowOverflow: true
  $name: Narrow overflow layout
  $description: >-
    (Recommended) Simplifies the overflow chevron and always keeps one 
    empty slot free for clicking. Also turns off Windows' "Show smaller 
    taskbar buttons", which would interfere with the layout.
- RevealOnWinStart: false
  $name: Reveal on Start Menu
  $description: >-
    Reveals taskbar whilst Windows Start Menu is open
- StartRevealed: true
  $name: Uncollapsed at startup
  $description: >-
    Reveal full taskbar when the mod loads. Off restores the last collapse
    state when mod reloads (*applies only to Click and Hotkey only triggers)
- FadeNotRunning: true
  $name: Fade not-running apps
  $description: >-
    Fades the not-running apps out before the mid-transition cut and in after
    it, over a quarter of the animation. Off cuts them instantly.
- DimNotRunning: false
  $name: Dim not-running apps
  $description: >-
    Dims the icons of pinned apps that aren't running (does not impact performance)
- DimAmountPct: 38
  $name: Dim amount (%)
  $description: >-
    How much the icons dim; 100 is invisible (only applies to: Dim
    not-running apps)
- AnimationMode: slide
  $name: Reveal animation
  $description: >-
    How revealing and collapsing are animated. Slide moves the icons to their
    new spots; None flips them instantly.
  $options:
  - none: None
  - slide: Slide
- AnimationCurve: circ
  $name: Easing curve
  $options:
  - sine: easeInOutSine
  - cubic: easeInOutCubic
  - circ: easeInOutCirc
- AnimationDurationMs: 300
  $name: Animation length (ms)
- SnappinessPct: 30
  $name: Snappiness (%)
  $description: >-
    How much of the motion the mid-transition cut takes. The icons travel to
    their new spots, and this share of that journey is skipped at the cut,
    where the icons swapping hides the jump. 0 is fully smooth, 100 is
    maximum snap.
- RevealDelayMs: 30
  $name: Reveal delay (ms)
  $description: >-
    How long the cursor must stay in the empty taskbar area before the icons
    come back (only applies to: Reveal trigger > Hover / Rest)
- RestSpeedPxPerSec: 300
  $name: Rest speed (px/s)
  $description: >-
    How slow the cursor must be moving across empty taskbar area to count as resting (only applies to: Reveal trigger > Rest)
- ElementPaddingPx: 12
  $name: Deadzone padding (px)
  $description: >-
    Safe area around every taskbar element to prevent unwanted transitions.
- HoverGraceMs: 150
  $name: Grace period (ms)
  $description: >-
    How long the cursor may be off the taskbar before it collapses again
    (only applies to: Reveal trigger > Hover / Rest)
*/
// ==/WindhawkModSettings==

// --- SETUP ---

#include <windhawk_utils.h>

#include <shobjidl.h>

// winbase.h's GetCurrentTime macro collides with the XAML animation headers.
#undef GetCurrentTime

#ifndef SPI_SETLOGICALDPIOVERRIDE
#define SPI_SETLOGICALDPIOVERRIDE 0x009F
#endif

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cwctype>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::Point;

typedef void (*RunFromWindowThreadProc_t)(PVOID);
void RunOnAllTaskbarThreads(RunFromWindowThreadProc_t proc, PVOID param);
bool PointerClearsSurfaces(void* key, Point framePt);
bool CursorOverAnyTaskbar();
void ApplyOnThisThreadNow();
void WakeAllFramesAsync(bool skipCurrentThread = false);
void StartHotkeyThread();
void NudgeTaskbarsForDiscovery();
bool PostApply(winrt::Windows::UI::Core::CoreDispatcher const& dispatcher,
               DWORD threadId);

constexpr double kSpeedSampleStaleMs = 150.0;

constexpr int kTimerIntervalMs = 100;
constexpr double kPlateStillMs = 250;

struct EasingCurve {
    double x1;
    double y1;
    double x2;
    double y2;
};

// Thanks to https://easings.net/ for the easing curve values.
constexpr EasingCurve kEaseInOutSine{0.37, 0.0, 0.63, 1.0};
constexpr EasingCurve kEaseInOutCubic{0.65, 0.0, 0.35, 1.0};
constexpr EasingCurve kEaseInOutCirc{0.85, 0.0, 0.15, 1.0};

// An id, so a settings change can never be read half-updated.
enum class CurveId { Sine, Cubic, Circ };

EasingCurve const& CurveFor(CurveId id) {
    switch (id) {
        case CurveId::Cubic:
            return kEaseInOutCubic;
        case CurveId::Circ:
            return kEaseInOutCirc;
        default:
            return kEaseInOutSine;
    }
}

enum class AnimationMode { None, Slide };
enum class RevealTrigger { Hotkey, Hover, Rest, Click };

// GapClose: hide instantly, hold the gap a beat, then ease the row shut.
enum class AnimKind { Accordion, GapClose };

// Long enough for Windows' close churn to pass, short enough to read as one
// motion.
constexpr double kGapHoldMs = 250.0;

// --- STATE ---

struct {
    std::atomic<RevealTrigger> revealTrigger;
    std::atomic<bool> revealOnWinStart;
    std::atomic<int> restSpeedPxPerSec;
    std::atomic<int> revealDelayMs;
    std::atomic<int> elementPaddingPx;
    std::atomic<int> hoverGraceMs;
    std::atomic<AnimationMode> animationMode;
    std::atomic<CurveId> animationCurve;
    std::atomic<int> animationDurationMs;
    std::atomic<int> snappinessPct;
    std::atomic<bool> fadeNotRunning;
    std::atomic<bool> dimNotRunning;
    std::atomic<int> dimAmountPct;
    std::atomic<bool> narrowOverflow;
} g_settings;

bool IsHoverLike(RevealTrigger t) {
    return t == RevealTrigger::Hover || t == RevealTrigger::Rest;
}

std::atomic<bool> g_unloading = false;

// What the strip is measured with. KeepSlot is Windows' own overflow in a bar
// one click slot shorter.
enum class OverflowMode { Unsynced, Windows, KeepSlot, Narrow };

OverflowMode WantedOverflowMode() {
    if (g_unloading) {
        return OverflowMode::Windows;
    }
    if (g_settings.narrowOverflow) {
        return OverflowMode::Narrow;
    }
    return g_settings.revealTrigger == RevealTrigger::Hotkey
               ? OverflowMode::Windows
               : OverflowMode::KeepSlot;
}
std::atomic<bool> g_taskbarViewDllLoaded = false;

// Revealed (click, hotkey, startup) holds until the next flip. HoverRevealed
// (hover, rest, Start) ages out on grace and is never saved.
enum class RevealState { Collapsed, Revealed, HoverRevealed };
std::atomic<RevealState> g_reveal = RevealState::Collapsed;

// Holds a HoverRevealed against grace while Start is open.
std::atomic<bool> g_startOpen = false;

// Click and hotkey: any reveal collapses, collapsed reveals. Atomic because
// clicks, hover, Start and the hotkey write it from different threads.
RevealState FlipReveal() {
    RevealState prev = g_reveal.load();
    RevealState next;
    do {
        next = prev == RevealState::Collapsed ? RevealState::Revealed
                                              : RevealState::Collapsed;
    } while (!g_reveal.compare_exchange_weak(prev, next));
    return next;
}

std::atomic<int> g_lastSavedRevealed = -1;

void PersistRevealState() {
    int value = g_reveal == RevealState::Revealed ? 1 : 0;
    if (g_lastSavedRevealed.exchange(value) != value) {
        Wh_SetIntValue(L"RevealedState", value);
    }
}

std::atomic<ULONGLONG> g_lastCursorInsideTick = 0;

std::atomic<ULONGLONG> g_emptyHoverSinceTick = 0;

std::atomic<double> g_cursorSpeedPxS = 0;
std::atomic<double> g_speedSampleMs = 0;
std::atomic<bool> g_speedMeasured = false;
std::atomic<bool> g_lastPointerQualified = false;
POINT g_speedSamplePrevPos = {};

void* g_lastQualifiedKey = nullptr;
Point g_lastQualifiedFramePt = {};

// Each bump forces one instant, unanimated apply.
std::atomic<uint64_t> g_instantApplyGen = 0;

// Wakes queued but not yet run, per target thread; unload drains these.
std::mutex g_wakesMutex;
std::unordered_map<DWORD, int> g_pendingWakes;

// Sink callbacks in flight; teardown waits for zero (Unadvise does not fence).
std::atomic<int> g_sinkCallbacks = 0;

std::mutex g_hotkeyThreadMutex;
HANDLE g_hotkeyThread = nullptr;
DWORD g_hotkeyThreadId = 0;
// Signalled once the worker owns a message queue, so WM_QUIT cannot be lost.
HANDLE g_hotkeyThreadReady = nullptr;

struct DeanimatedButton {
    winrt::weak_ref<FrameworkElement> button;
    Media::Animation::TransitionCollection originalTransitions{nullptr};
    winrt::Windows::UI::Composition::ImplicitAnimationCollection
        originalImplicit{nullptr};
};

// Never UIElement.Translation for this: Windows animates that facade itself,
// and every zero crossing rebuilds XAML's transform expressions; one lost race
// draws the icon a slot off until Explorer restarts.
struct SlideEntry {
    winrt::weak_ref<FrameworkElement> element;
    Media::TranslateTransform transform{nullptr};
    // Taskbar Dock Animation owns a TransformGroup here: ours is appended to a
    // foreign group, and a plain foreign transform gets wrapped in one of ours.
    Media::TransformGroup group{nullptr};
    Media::Transform wrapped{nullptr};
    bool groupOurs = false;
};

// Owned by its taskbar's UI thread; only dispatcher is read cross-thread,
// under g_framesMutex.
struct FrameContext {
    void* key = nullptr;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<FrameworkElement> repeater;
    DispatcherTimer timer{nullptr};
    winrt::event_token tickToken{};
    DWORD threadId = 0;
    // Buttons this mod hid, and therefore the only ones it may show again.
    std::vector<winrt::weak_ref<FrameworkElement>> hiddenByUs;
    // Containers hidden on suspicion; shown again the moment they have an icon.
    std::vector<winrt::weak_ref<FrameworkElement>> phantomHidden;
    // The overflow flyout's list and the idle entries hidden in it. The list
    // sits outside every frame; the first frame on its thread keeps these.
    winrt::weak_ref<FrameworkElement> flyoutRepeater;
    std::vector<winrt::weak_ref<FrameworkElement>> flyoutHidden;
    winrt::event_token flyoutLayoutToken{};
    bool flyoutHooked = false;
    // Icons this mod dimmed, with the opacity each is restored to.
    std::vector<std::pair<winrt::weak_ref<FrameworkElement>, double>>
        dimmedByUs;
    std::vector<winrt::weak_ref<FrameworkElement>> lastButtons;
    std::vector<DeanimatedButton> deanimated;
    // Buttons Windows emptied for reuse, their background fade held off.
    struct StilledPlate {
        winrt::weak_ref<FrameworkElement> button;
        winrt::weak_ref<Controls::Border> plate;
        BrushTransition fade{nullptr};
        double shownSinceMs = 0;
    };
    std::vector<StilledPlate> stilledPlates;
    std::vector<SlideEntry> slides;
    OverflowMode overflowModeApplied = OverflowMode::Unsynced;
    bool vertical = false;

    // Visibility state currently on screen; -1 until the first apply.
    int appliedCollapse = -1;
    // When a collapse last landed hides; arms the ghost guard for a beat.
    double collapseLandedMs = 0;
    bool animActive = false;
    AnimKind animKind = AnimKind::Accordion;
    bool animTargetCollapse = false;
    double animStartMs = 0;
    // Measured once before the first frame; the tick only interpolates, and
    // divergence from the table kills the run.
    struct PlanEntry {
        FrameworkElement element{nullptr};
        double startAlong = 0;
        double finalAlong = 0;
        // On the bar per phase, not raw Visibility: Windows parks overflowed
        // icons off-screen, still Visible.
        bool visibleBefore = false;
        bool visibleAfter = false;
        bool visiblePhase1 = false;
        // False when off the bar in both phases: nothing to animate to or from.
        bool animate = true;
    };
    std::vector<PlanEntry> animPlan;
    // Row length the last reveal pushed into the overflow, which the next
    // collapse brings back. Remembered: overflowed buttons are cleared
    // containers and cannot be asked.
    double overflowedLength = 0;
    // Where the chevron stood after the last animated collapse, negative
    // when Windows retired it, and the frame length that held for.
    double chevronLandedAlong = -1;
    double chevronLandedFrame = 0;
    // Strip child count when the run began; a change is divergence.
    int animChildCount = -1;
    bool animSwapped = false;
    // Fade factor last written to the fading icons.
    double animFade = 0;
    // False cuts at the apex instead: the setting is off, or the row overflows.
    bool animFadeRun = false;
    // Collapse run ended; the real hides land on the next dispatcher pass.
    bool animFinalizePending = false;
    std::vector<float> animGapOffsets;
    struct GapHidden {
        FrameworkElement element{nullptr};
        double opacity = 1;
        double maxWidth = 0;
        // The tick drives its opacity through the run; the rest stay at zero.
        bool fades = false;
    };
    // Held transparent and widthless for the run, so a re-show by Windows
    // neither draws nor takes space; StopAnimation restores whatever is left.
    std::vector<GapHidden> gapHidden;
    // Buttons Windows pulled in from the overflow as a gap-close began, with
    // the opacity each is given back when the run ends.
    std::vector<std::pair<FrameworkElement, double>> gapArrivals;
    // The gap run opens a slot instead: an app started while collapsed.
    bool gapOpening = false;
    std::vector<FrameworkElement> animButtons;
    winrt::event_token renderingToken{};
    bool renderingHooked = false;
    // Coalesces UpdateVisualStates bursts; cleared when the apply runs.
    bool applyPosted = false;
    // Retry budget for an apply that found no buttons (taskbar mid-rebuild).
    // Armed once per generation, or a buttonless frame re-arms forever.
    int applyRetries = 0;
    uint64_t retriesArmedGen = std::numeric_limits<uint64_t>::max();
    uint64_t instantGenSeen = 0;
};

std::mutex g_framesMutex;

// Never destroyed: CRT shutdown would release XAML from the wrong thread.
[[clang::no_destroy]] std::optional<std::unordered_map<void*, FrameContext>>
    g_frames{std::in_place};

// Opened by each taskbar thread on itself at registration, held until unload:
// the open handle keeps the id from being recycled, so an unload wait on it
// is a wait on that thread and no other. Guarded by g_framesMutex.
std::unordered_map<DWORD, HANDLE> g_frameThreads;

FrameContext* GetFrameContext(void* key);
int HidePhantomButtons(FrameContext& ctx,
                       FrameworkElement repeater,
                       FrameworkElement frame,
                       PCWSTR where);

// Animation clock; GetTickCount64's ~16 ms quantum reads as stutter.
double NowMs() {
    static const double frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return (double)f.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1000.0 / frequency;
}

// --- VISUAL TREE ---

// Adapted from taskbar-labels (m417z).
FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> const& enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

void CollectTaskListButtons(FrameworkElement root,
                            int depth,
                            std::vector<FrameworkElement>& out) {
    if (!root || depth < 0) {
        return;
    }

    EnumChildElements(root, [&](FrameworkElement child) {
        auto classNameHstring = winrt::get_class_name(child);
        std::wstring_view className(classNameHstring);
        if (className.find(L"TaskListButton") != std::wstring_view::npos &&
            className.find(L"Panel") == std::wstring_view::npos) {
            out.push_back(child);
        } else {
            CollectTaskListButtons(child, depth - 1, out);
        }
        return false;
    });
}

FrameworkElement FindVisibleIcon(FrameworkElement root, int depth) {
    if (!root || depth < 0) {
        return nullptr;
    }
    FrameworkElement found = nullptr;
    EnumChildElements(root, [&](FrameworkElement child) {
        try {
            if (child.Visibility() == Visibility::Visible &&
                winrt::get_class_name(child) ==
                    L"Windows.UI.Xaml.Controls.Image") {
                found = child;
                return true;
            }
        } catch (winrt::hresult_error const&) {
        }
        found = FindVisibleIcon(child, depth - 1);
        return found != nullptr;
    });
    return found;
}

// The promoted-slot divider: a hairline rectangle spanning the button.
FrameworkElement FindDividerRect(FrameworkElement root,
                                 int depth,
                                 bool vertical) {
    if (!root || depth < 0) {
        return nullptr;
    }
    FrameworkElement found = nullptr;
    EnumChildElements(root, [&](FrameworkElement child) {
        try {
            double along =
                vertical ? child.ActualHeight() : child.ActualWidth();
            double across =
                vertical ? child.ActualWidth() : child.ActualHeight();
            if (child.Visibility() == Visibility::Visible && along < 2.0 &&
                across >= 24.0 &&
                winrt::get_class_name(child) ==
                    L"Windows.UI.Xaml.Shapes.Rectangle") {
                found = child;
                return true;
            }
        } catch (winrt::hresult_error const&) {
        }
        found = FindDividerRect(child, depth - 1, vertical);
        return found != nullptr;
    });
    return found;
}

// Adapted from taskbar-labels (m417z). Mandatory symbol: a build missing it
// refuses to load rather than mis-hide.
using TaskListButton_get_IsRunning_t = HRESULT(__cdecl*)(void* pThis,
                                                         bool* running);
TaskListButton_get_IsRunning_t TaskListButton_get_IsRunning_Original;

// The promoted flag, on the same interface and called the same way. Optional:
// without it a promotion made before Narrow overflow came on just lingers.
TaskListButton_get_IsRunning_t TaskListButton_get_IsMostRecentlyUsed;
using TaskListButton_put_IsMostRecentlyUsed_t = HRESULT(__cdecl*)(void* pThis,
                                                                  bool value);
TaskListButton_put_IsMostRecentlyUsed_t TaskListButton_put_IsMostRecentlyUsed;

// Fails open: hide only on a positive answer from the exact runtime class.
bool TaskListButton_IsRunning(FrameworkElement taskListButtonElement) {
    if (!TaskListButton_get_IsRunning_Original ||
        winrt::get_class_name(taskListButtonElement) !=
            L"Taskbar.TaskListButton") {
        return true;
    }
    bool isRunning = false;
    if (FAILED(TaskListButton_get_IsRunning_Original(
            winrt::get_abi(taskListButtonElement
                               .as<winrt::Windows::Foundation::IUnknown>()),
            &isRunning))) {
        return true;
    }
    return isRunning;
}

// Snapshot for loops that write Visibility: the UpdateVisualStates hook can
// push into hiddenByUs from inside such a write.
std::vector<FrameworkElement> ResolveHiddenByUs(FrameContext& ctx) {
    std::vector<FrameworkElement> resolved;
    for (size_t i = 0; i < ctx.hiddenByUs.size(); i++) {
        if (auto button = ctx.hiddenByUs[i].get()) {
            resolved.push_back(button);
        }
    }
    return resolved;
}

// --- HIDDEN SET & WINDOWS ANIMATIONS ---

bool TakeFromHiddenSet(std::vector<winrt::weak_ref<FrameworkElement>>& hidden,
                       FrameworkElement const& element,
                       bool remove) {
    bool found = false;

    for (size_t i = 0; i < hidden.size();) {
        auto resolved = hidden[i].get();
        if (!resolved) {
            hidden.erase(hidden.begin() + i);
            continue;
        }

        if (resolved == element) {
            found = true;
            if (remove) {
                hidden.erase(hidden.begin() + i);
                continue;
            }
        }

        i++;
    }

    return found;
}

bool IsInRecyclePool(FrameContext& ctx, FrameworkElement const& element);

void DeanimateButton(FrameContext& ctx, FrameworkElement button) {
    if (IsInRecyclePool(ctx, button)) {
        return;
    }
    // Every pass, not strip-once: Windows re-arms ImplicitAnimations on every
    // button at an item add and at drag start, and one stripped too early
    // slides forever.
    DeanimatedButton* known = nullptr;
    for (size_t i = 0; i < ctx.deanimated.size();) {
        auto resolved = ctx.deanimated[i].button.get();
        if (!resolved) {
            ctx.deanimated.erase(ctx.deanimated.begin() + i);
            continue;
        }
        if (resolved == button) {
            known = &ctx.deanimated[i];
        }
        i++;
    }

    auto visual = Hosting::ElementCompositionPreview::GetElementVisual(button);
    auto transitions = button.Transitions();
    auto implicit_ = visual ? visual.ImplicitAnimations() : nullptr;

    if (!known) {
        DeanimatedButton entry;
        entry.button = winrt::make_weak(button);
        entry.originalTransitions = transitions;
        entry.originalImplicit = implicit_;
        ctx.deanimated.push_back(entry);
    } else {
        if (transitions && !known->originalTransitions) {
            known->originalTransitions = transitions;
        }
        if (implicit_ && !known->originalImplicit) {
            known->originalImplicit = implicit_;
        }
    }

    if (transitions) {
        button.Transitions(nullptr);
    }
    if (visual && implicit_) {
        visual.ImplicitAnimations(nullptr);
    }
}

// Only the reversible pair (Transitions, ImplicitAnimations); the implicit
// show/hide channel has no getter and must stay Windows'.
void DeanimateRunSet(FrameContext& ctx,
                     std::vector<FrameworkElement> const& buttons) {
    for (auto const& button : buttons) {
        DeanimateButton(ctx, button);
    }
    // Start and search recentre with the row, so they go still too.
    if (auto repeater = ctx.repeater.get()) {
        EnumChildElements(repeater, [&](FrameworkElement child) {
            DeanimateButton(ctx, child);
            return false;
        });
    }
}

void ReanimateButtons(FrameContext& ctx) {
    for (auto& entry : ctx.deanimated) {
        auto button = entry.button.get();
        if (!button) {
            continue;
        }

        try {
            button.Transitions(entry.originalTransitions);
            if (auto visual =
                    Hosting::ElementCompositionPreview::GetElementVisual(
                        button)) {
                visual.ImplicitAnimations(entry.originalImplicit);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.deanimated.clear();
}

// --- EASING ---

// One axis of a cubic bezier whose endpoints are fixed at 0 and 1.
double BezierAxis(double p1, double p2, double u) {
    double v = 1 - u;
    return 3 * p1 * v * v * u + 3 * p2 * v * u * u + u * u * u;
}

double CubicBezierEase(EasingCurve const& curve, double t) {
    if (t <= 0) {
        return 0;
    }
    if (t >= 1) {
        return 1;
    }

    double lo = 0;
    double hi = 1;
    for (int i = 0; i < 24; i++) {
        double mid = (lo + hi) * 0.5;
        if (BezierAxis(curve.x1, curve.x2, mid) < t) {
            lo = mid;
        } else {
            hi = mid;
        }
    }

    return BezierAxis(curve.y1, curve.y2, (lo + hi) * 0.5);
}

// --- SLIDES ---

// Identity, not interface pointer: the same object answers with a different
// pointer per interface.
bool SameObject(IInspectable const& a, IInspectable const& b) {
    if (!a || !b) {
        return !a && !b;
    }
    return a.as<winrt::Windows::Foundation::IUnknown>() ==
           b.as<winrt::Windows::Foundation::IUnknown>();
}

SlideEntry* FindSlide(FrameContext& ctx, FrameworkElement const& element) {
    SlideEntry* found = nullptr;
    for (size_t i = 0; i < ctx.slides.size();) {
        auto resolved = ctx.slides[i].element.get();
        if (!resolved) {
            ctx.slides.erase(ctx.slides.begin() + i);
            continue;
        }
        if (resolved == element) {
            found = &ctx.slides[i];
        }
        i++;
    }
    return found;
}

// Re-seated on every write: another mod can replace RenderTransform at any
// time (Taskbar Dock Animation does), and a stranded transform moves nothing.
SlideEntry* EnsureSlide(FrameContext& ctx, FrameworkElement const& element) {
    SlideEntry* entry = FindSlide(ctx, element);
    if (!entry) {
        SlideEntry fresh;
        fresh.element = winrt::make_weak(element);
        fresh.transform = Media::TranslateTransform();
        ctx.slides.push_back(std::move(fresh));
        entry = &ctx.slides.back();
    }
    auto current = element.RenderTransform();
    bool attached = entry->group ? SameObject(current, entry->group)
                                 : SameObject(current, entry->transform);
    if (attached) {
        return entry;
    }
    entry->group = nullptr;
    entry->wrapped = nullptr;
    entry->groupOurs = false;
    if (!current) {
        element.RenderTransform(entry->transform);
    } else if (auto group = current.try_as<Media::TransformGroup>()) {
        group.Children().Append(entry->transform);
        entry->group = group;
    } else {
        auto wrapper = Media::TransformGroup();
        wrapper.Children().Append(current);
        wrapper.Children().Append(entry->transform);
        element.RenderTransform(wrapper);
        entry->group = wrapper;
        entry->wrapped = current;
        entry->groupOurs = true;
    }
    return entry;
}

double Along(FrameContext const& ctx, Point pt) {
    return ctx.vertical ? pt.Y : pt.X;
}

double LengthOf(FrameContext const& ctx, FrameworkElement const& element) {
    return ctx.vertical ? element.ActualHeight() : element.ActualWidth();
}

// Zero on an element at rest is a no-op: sweeps must not seat a transform on
// an untouched button, nor re-seat one on a button Windows has since pooled.
void SetSlide(FrameContext& ctx,
              FrameworkElement const& element,
              double along) {
    try {
        if (along == 0) {
            auto resting = FindSlide(ctx, element);
            if (!resting ||
                (resting->transform.X() == 0 && resting->transform.Y() == 0)) {
                return;
            }
        }
        auto entry = EnsureSlide(ctx, element);
        if (ctx.vertical) {
            entry->transform.Y(along);
        } else {
            entry->transform.X(along);
        }
    } catch (winrt::hresult_error const&) {
    }
}

double GetSlide(FrameContext& ctx, FrameworkElement const& element) {
    try {
        if (auto entry = FindSlide(ctx, element)) {
            return ctx.vertical ? entry->transform.Y() : entry->transform.X();
        }
    } catch (winrt::hresult_error const&) {
    }
    return 0;
}

void DetachSlides(FrameContext& ctx) {
    for (auto& entry : ctx.slides) {
        auto element = entry.element.get();
        if (!element) {
            continue;
        }
        try {
            entry.transform.X(0);
            entry.transform.Y(0);
            auto current = element.RenderTransform();
            if (entry.group) {
                if (SameObject(current, entry.group)) {
                    if (entry.groupOurs) {
                        element.RenderTransform(entry.wrapped);
                    } else {
                        auto children = entry.group.Children();
                        uint32_t index = 0;
                        if (children.IndexOf(entry.transform, index)) {
                            children.RemoveAt(index);
                        }
                    }
                }
            } else if (SameObject(current, entry.transform)) {
                element.RenderTransform(nullptr);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.slides.clear();
}

// --- COLLAPSE ---

// Windows' domain: a parked container's running state is the husk's, not the
// app's.
bool IsParkedOffBar(FrameContext& ctx, FrameworkElement const& button) {
    auto frame = ctx.frame.get();
    if (!frame) {
        return false;
    }
    try {
        double along = Along(
            ctx, button.TransformToVisual(frame).TransformPoint(Point{0, 0}));
        double frameLength = LengthOf(ctx, frame);
        return along < -1 || (frameLength > 0 && along > frameLength);
    } catch (winrt::hresult_error const&) {
        return false;
    }
}

// An overflowed button sits in Windows' recycle pool, far off the bar, and the
// mod writes nothing to it there. Not IsParkedOffBar: a button that just slid
// reads off the bar at a landing, and only the pool sits this far out.
bool IsInRecyclePool(FrameContext& ctx, FrameworkElement const& element) {
    auto frame = ctx.frame.get();
    if (!frame) {
        return false;
    }
    try {
        return Along(ctx, element.TransformToVisual(frame).TransformPoint(
                              Point{0, 0})) < -5000;
    } catch (winrt::hresult_error const&) {
        return false;
    }
}

// --- PLATES ---

// Windows reuses app buttons, and a button's background fades between states.
// One that last held the active app keeps that plate while it is out of use,
// and fades it out under the next app it is given.
bool StillPlate(FrameContext& ctx, FrameworkElement const& button) {
    Controls::Border plate{nullptr};
    EnumChildElements(button, [&](FrameworkElement panel) {
        return EnumChildElements(panel, [&](FrameworkElement child) {
                   if (child.Name() == L"BackgroundElement") {
                       plate = child.try_as<Controls::Border>();
                   }
                   return plate != nullptr;
               }) != nullptr;
    });
    if (!plate) {
        return false;
    }
    for (auto& entry : ctx.stilledPlates) {
        if (entry.plate.get() == plate) {
            entry.shownSinceMs = 0;
            return true;
        }
    }
    auto fade = plate.BackgroundTransition();
    if (!fade) {
        return false;
    }
    ctx.stilledPlates.push_back(
        {winrt::make_weak(button), winrt::make_weak(plate), fade});
    plate.BackgroundTransition(nullptr);
    return true;
}

// Gives the fades back, each once its button has been on the bar long enough
// to be drawn without one. True while any is still waiting for that.
bool ReleasePlates(FrameContext& ctx, bool all) {
    bool waiting = false;
    auto& entries = ctx.stilledPlates;
    for (size_t i = 0; i < entries.size();) {
        auto& entry = entries[i];
        auto button = entry.button.get();
        auto plate = entry.plate.get();
        try {
            if (button && plate && !all) {
                if (button.Visibility() != Visibility::Visible ||
                    IsInRecyclePool(ctx, button)) {
                    entry.shownSinceMs = 0;
                    i++;
                    continue;
                }
                if (entry.shownSinceMs == 0) {
                    entry.shownSinceMs = NowMs();
                }
                if (NowMs() - entry.shownSinceMs < kPlateStillMs) {
                    waiting = true;
                    i++;
                    continue;
                }
            }
            if (plate) {
                plate.BackgroundTransition(entry.fade);
            }
        } catch (winrt::hresult_error const&) {
        }
        entries.erase(entries.begin() + i);
    }
    return waiting;
}

// --- OVERFLOW ---

// Where the chevron stands along the bar, a slide of ours taken back out.
// Negative when Windows has it hidden or parked.
double ChevronAlong(FrameContext& ctx) {
    auto repeater = ctx.repeater.get();
    auto frame = ctx.frame.get();
    double along = -1;
    if (!repeater || !frame) {
        return along;
    }
    EnumChildElements(repeater, [&](FrameworkElement child) {
        try {
            if (winrt::get_class_name(child) ==
                L"Taskbar.OverflowToggleButton") {
                if (child.Visibility() == Visibility::Visible &&
                    !IsParkedOffBar(ctx, child)) {
                    along = Along(ctx,
                                  child.TransformToVisual(frame).TransformPoint(
                                      Point{0, 0})) -
                            GetSlide(ctx, child);
                }
                return true;
            }
        } catch (winrt::hresult_error const&) {
        }
        return false;
    });
    return along;
}

bool ChevronOnBar(FrameContext& ctx) {
    return ChevronAlong(ctx) >= 0;
}

// Windows decides a promotion once and keeps it, so one made before Narrow
// overflow came on outlives the hooks that block new ones. The button carries
// the flag itself, and the divider and the widening hang off it.
void ClearPromotedButtons(FrameContext& ctx, FrameworkElement const& repeater) {
    if (!TaskListButton_get_IsMostRecentlyUsed ||
        !TaskListButton_put_IsMostRecentlyUsed) {
        return;
    }
    std::vector<FrameworkElement> buttons;
    CollectTaskListButtons(repeater, 3, buttons);
    for (auto& button : buttons) {
        try {
            if (winrt::get_class_name(button) != L"Taskbar.TaskListButton" ||
                IsInRecyclePool(ctx, button)) {
                continue;
            }
            void* abi = winrt::get_abi(
                button.as<winrt::Windows::Foundation::IUnknown>());
            bool promoted = false;
            if (FAILED(TaskListButton_get_IsMostRecentlyUsed(abi, &promoted)) ||
                !promoted) {
                continue;
            }
            HRESULT hr = TaskListButton_put_IsMostRecentlyUsed(abi, false);
            Wh_Log(L"Promotion cleared (%08X) on [%s]", (unsigned)hr,
                   Automation::AutomationProperties::GetName(button).c_str());
        } catch (winrt::hresult_error const&) {
        }
    }
}

// The promotion flag is applied inside the strip's layout pass, so a toggle
// only lands on the next measure: force one.
void SyncOverflowSettings(FrameContext& ctx) {
    auto repeater = ctx.repeater.get();
    auto frame = ctx.frame.get();
    if (!repeater || !frame) {
        return;
    }

    OverflowMode mode = WantedOverflowMode();
    if (ctx.overflowModeApplied != mode &&
        !(ctx.overflowModeApplied == OverflowMode::Unsynced &&
          mode == OverflowMode::Windows)) {
        if (mode == OverflowMode::Narrow) {
            ClearPromotedButtons(ctx, repeater);
        }
        try {
            repeater.InvalidateMeasure();
        } catch (winrt::hresult_error const&) {
        }
        Wh_Log(L"Overflow mode %d, strip re-measured", (int)mode);
    }
    ctx.overflowModeApplied = mode;
}

// The icon, never the button: button Opacity is the runs' hide channel, and
// the two multiply, so a held button still lands dimmed.
// A hidden button's icon goes fully transparent. Windows can leave the icon of
// a button it has just pulled onto the bar on screen after the button is
// Collapsed (hit-testing no longer finds it); the leftover follows this
// opacity, so at zero it is never seen.
void SetIconDimmed(FrameContext& ctx,
                   FrameworkElement const& button,
                   bool dim,
                   bool hidden) {
    try {
        auto icon = FindVisibleIcon(button, 3);
        if (!icon) {
            return;
        }
        int known = -1;
        for (size_t i = 0; i < ctx.dimmedByUs.size();) {
            auto resolved = ctx.dimmedByUs[i].first.get();
            if (!resolved) {
                ctx.dimmedByUs.erase(ctx.dimmedByUs.begin() + i);
                continue;
            }
            if (resolved == icon) {
                known = (int)i;
            }
            i++;
        }
        if (!dim && !hidden) {
            if (known >= 0) {
                icon.Opacity(ctx.dimmedByUs[known].second);
                ctx.dimmedByUs.erase(ctx.dimmedByUs.begin() + known);
            }
            return;
        }
        if (known < 0) {
            known = (int)ctx.dimmedByUs.size();
            ctx.dimmedByUs.emplace_back(winrt::make_weak(icon), icon.Opacity());
        }
        double shown = dim ? 1 - (double)g_settings.dimAmountPct / 100.0 : 1.0;
        icon.Opacity(hidden ? 0.0 : ctx.dimmedByUs[known].second * shown);
    } catch (winrt::hresult_error const&) {
    }
}

// Whether the idle apps on this thread's taskbars are hidden right now. The
// overflow fit reads it inside Windows' layout pass, where no frame context
// is at hand. Not the reveal state: a collapse hides only when it lands.
thread_local bool t_idleHidden = false;

// Whether a collapse leaves a chevron, by the rule the overflow fit applies.
// Empty while the fit is off or has not seen a layout pass.
std::optional<bool> OverflowFit_ChevronAfterCollapse();

// With deferHide set, hides are only faded; CollapseDeferredHides lands them.
// Returns the buttons newly hidden or deferred by this call.
int SetCollapseState(
    FrameContext& ctx,
    std::vector<FrameworkElement> const& buttons,
    bool collapse,
    std::vector<std::pair<FrameworkElement, double>>* deferHide = nullptr,
    std::vector<FrameworkElement>* shownButtons = nullptr) {
    int hid = 0;
    int deferred = 0;
    int shown = 0;
    for (auto const& button : buttons) {
        try {
            bool weHidIt = TakeFromHiddenSet(ctx.hiddenByUs, button, false);
            bool running = TaskListButton_IsRunning(button);
            bool shouldHide = collapse && !running;

            // A pooled button gets no write at all: it reports not running
            // whatever its app is doing, and Windows may be re-preparing it.
            if (button.Visibility() == Visibility::Visible &&
                IsParkedOffBar(ctx, button)) {
                continue;
            }

            SetIconDimmed(ctx, button, g_settings.dimNotRunning && !running,
                          shouldHide);

            if (shouldHide) {
                // Windows' own hides stay unrecorded; recorded ones re-assert.
                if (button.Visibility() == Visibility::Visible) {
                    if (deferHide) {
                        deferHide->emplace_back(button, button.Opacity());
                        button.Opacity(0);
                        deferred++;
                    } else {
                        button.Visibility(Visibility::Collapsed);
                        if (!weHidIt) {
                            ctx.hiddenByUs.push_back(winrt::make_weak(button));
                        }
                        hid++;
                    }
                }
            } else if (weHidIt) {
                // A retired container: shown, it draws its leftover plate over
                // the icon now in that slot. Kept hidden until it runs.
                if (!running && !FindVisibleIcon(button, 3)) {
                    if (!collapse && ctx.appliedCollapse == 1) {
                        Wh_Log(L"Kept hidden (no icon): %s",
                               Automation::AutomationProperties::GetName(button)
                                   .c_str());
                    }
                } else {
                    button.Visibility(Visibility::Visible);
                    TakeFromHiddenSet(ctx.hiddenByUs, button, true);
                    shown++;
                    if (shownButtons) {
                        shownButtons->push_back(button);
                    }
                }
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    if (hid || deferred || shown) {
        Wh_Log(L"collapse=%d hid=%d deferred=%d shown=%d", (int)collapse, hid,
               deferred, shown);
    }

    // Fresh hides trigger Windows' overflow drain; arm the ghost guard for it.
    if (collapse && (hid > 0 || deferred > 0)) {
        ctx.collapseLandedMs = NowMs();
    }

    ctx.appliedCollapse = collapse ? 1 : 0;
    t_idleHidden = collapse;
    return hid + deferred;
}

// Each hide frees a slot Windows refills from overflow during layout, and an
// idle refill needs hiding in turn; loop until a layout brings nothing new.
// Bounded by time, not by a pass count: the refill comes a few apps per
// layout, so a long overflow needs more passes, and whatever the bound cuts
// off trickles in after the landing, one visible gap-close each.
void SettleCollapse(FrameContext& ctx,
                    FrameworkElement const& frame,
                    std::vector<FrameworkElement> const& buttons) {
    int passes = 0;
    double startMs = NowMs();
    while (passes < 32 && NowMs() - startMs < 250.0) {
        passes++;
        // The idle apps come in together, in buttons Windows may have
        // built for the occasion: collect afresh.
        std::vector<FrameworkElement> current;
        if (auto repeater = ctx.repeater.get()) {
            CollectTaskListButtons(repeater, 3, current);
        }
        auto const& set = current.empty() ? buttons : current;
        DeanimateRunSet(ctx, set);
        int hid = SetCollapseState(ctx, set, true);
        try {
            frame.UpdateLayout();
        } catch (winrt::hresult_error const&) {
            break;
        }
        if (hid == 0) {
            break;
        }
    }
}

void OnRenderingTick(void* key);

void HookRendering(FrameContext& ctx, void* key) {
    if (ctx.renderingHooked) {
        return;
    }
    ctx.renderingToken = Media::CompositionTarget::Rendering(
        [key](IInspectable const&, IInspectable const&) {
            OnRenderingTick(key);
        });
    ctx.renderingHooked = true;
}

void UnhookRendering(FrameContext& ctx) {
    if (!ctx.renderingHooked) {
        return;
    }
    // Flag first: a revoke that throws has nothing left to retry.
    ctx.renderingHooked = false;
    try {
        Media::CompositionTarget::Rendering(ctx.renderingToken);
    } catch (winrt::hresult_error const&) {
    }
}

void CollapseDeferredHides(
    FrameContext& ctx,
    std::vector<std::pair<FrameworkElement, double>>& deferHide) {
    for (auto& entry : deferHide) {
        try {
            if (entry.first.Visibility() == Visibility::Visible) {
                // Recorded before any read or write: a throw part-way must
                // still leave the element in gapHidden, or its faded opacity
                // is never restored. A failed width read restores the default.
                FrameContext::GapHidden held;
                held.element = entry.first;
                held.opacity = entry.second;
                held.maxWidth = std::numeric_limits<double>::infinity();
                ctx.gapHidden.push_back(std::move(held));
                ctx.gapHidden.back().maxWidth = entry.first.MaxWidth();
                entry.first.Visibility(Visibility::Collapsed);
                if (!TakeFromHiddenSet(ctx.hiddenByUs, entry.first, false)) {
                    ctx.hiddenByUs.push_back(winrt::make_weak(entry.first));
                }
                entry.first.MaxWidth(0);
            } else {
                // Windows hid it itself; not ours to keep.
                entry.first.Opacity(entry.second);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    deferHide.clear();
}

void StopAnimation(FrameContext& ctx) {
    if (ctx.animActive) {
        Wh_Log(L"run end kind=%d target=%d", (int)ctx.animKind,
               (int)ctx.animTargetCollapse);
    }
    // Collapsed since the start, so these restores are invisible here.
    for (auto& entry : ctx.gapHidden) {
        try {
            entry.element.MaxWidth(entry.maxWidth);
            entry.element.Opacity(entry.opacity);
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.gapHidden.clear();
    for (auto& [element, opacity] : ctx.gapArrivals) {
        try {
            // An idle arrival is hidden by the next apply, a frame after this
            // release. Its icon goes clear first, or that frame shows it.
            if (ctx.appliedCollapse == 1 && !g_unloading &&
                !TaskListButton_IsRunning(element)) {
                SetIconDimmed(ctx, element, false, true);
            }
            element.Opacity(opacity);
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.gapArrivals.clear();
    ctx.gapOpening = false;
    ctx.animActive = false;
    ctx.animSwapped = false;
    ctx.animFinalizePending = false;
    UnhookRendering(ctx);
    // Per element: one dead element must not strand the rest slid.
    for (auto const& button : ctx.animButtons) {
        SetSlide(ctx, button, 0);
    }
    for (auto& entry : ctx.animPlan) {
        SetSlide(ctx, entry.element, 0);
    }
    ctx.animPlan.clear();
    ctx.animChildCount = -1;
    ctx.animButtons.clear();
    ctx.animGapOffsets.clear();
}

// --- ANIMATION PLAN ---

int CountStripChildren(FrameContext& ctx) {
    auto repeater = ctx.repeater.get();
    if (!repeater) {
        return -1;
    }
    int count = 0;
    EnumChildElements(repeater, [&](FrameworkElement) {
        count++;
        return false;
    });
    return count;
}

// TaskbarAl: 0 packs the row from the start, 1 or absent centres it.
bool RowIsCentred() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

// Everything here lands in one dispatcher pass, so a reveal's layout flip and
// its starting slides render together. A collapse flips nothing here: it
// animates over the old layout and FinalizeCollapseRun lands the new one.
bool BuildAnimPlan(FrameContext& ctx,
                   FrameworkElement frame,
                   bool targetCollapse) {
    ctx.animPlan.clear();
    ctx.animChildCount = CountStripChildren(ctx);

    std::vector<FrameworkElement> elements;
    if (auto repeater = ctx.repeater.get()) {
        EnumChildElements(repeater, [&](FrameworkElement child) {
            // The tray's host is a child of this repeater but not part of the
            // row; planned, it reads as a stayer that never moves and the
            // row's tail is spaced against it.
            if (winrt::get_class_name(child) !=
                L"Taskbar.TaskbarExtensionElement") {
                elements.push_back(child);
            }
            return false;
        });
    }
    if (elements.empty()) {
        elements = ctx.animButtons;
        ctx.animChildCount = (int)elements.size();
    }

    double frameLength = 0;
    try {
        frameLength = LengthOf(ctx, frame);
    } catch (winrt::hresult_error const&) {
    }

    // On the bar: Visible and inside the strip. An icon pushed past the edge
    // is parked off-screen, still Visible, so it counts as absent.
    auto measure = [&](FrameworkElement const& element, double* along) {
        if (element.Visibility() != Visibility::Visible) {
            return false;
        }
        try {
            *along = Along(ctx, element.TransformToVisual(frame).TransformPoint(
                                    Point{0, 0}));
            double length = LengthOf(ctx, element);
            bool onBar = frameLength <= 0 ||
                         (*along >= -1 && *along + length <= frameLength + 1);
            // The promoted-slot state widens the button beside the chevron and
            // shifts its glyph, so track the glyph, not the edge.
            if (onBar) {
                if (auto icon = FindVisibleIcon(element, 3)) {
                    *along =
                        Along(ctx, icon.TransformToVisual(frame).TransformPoint(
                                       Point{0, 0}));
                }
            }
            return onBar;
        } catch (winrt::hresult_error const&) {
            return false;
        }
    };

    for (auto const& element : elements) {
        FrameContext::PlanEntry entry;
        entry.element = element;
        entry.visibleBefore = measure(element, &entry.startAlong);
        ctx.animPlan.push_back(std::move(entry));
    }

    if (targetCollapse) {
        // Worked out, never rehearsed: flipping the live row to measure it
        // drains the overflow and spends Windows' entrance animation on a
        // layout that lasts one pass. The buttons the collapse will hide
        // leave, the chevron with them unless the overflow outlives the
        // collapse, and every stayer closes up by the
        // lengths leaving before it. A centred row then shifts as a whole to
        // where Windows will seat its new length.
        FrameContext::PlanEntry* chevron = nullptr;
        for (auto& entry : ctx.animPlan) {
            entry.visibleAfter = entry.visibleBefore;
            entry.animate = entry.visibleBefore;
            if (!entry.visibleBefore) {
                continue;
            }
            try {
                bool isButton =
                    std::find(ctx.animButtons.begin(), ctx.animButtons.end(),
                              entry.element) != ctx.animButtons.end();
                if (isButton) {
                    entry.visibleAfter =
                        TaskListButton_IsRunning(entry.element);
                } else if (winrt::get_class_name(entry.element) ==
                           L"Taskbar.OverflowToggleButton") {
                    entry.visibleAfter = false;
                    chevron = &entry;
                }
            } catch (winrt::hresult_error const&) {
            }
        }
        // With Narrow overflow the mod's own rule decides the chevron, and
        // the same number of apps stands before it in both states: a chevron
        // that stays does not move. Without it Windows decides, and that
        // cannot be worked out ahead: it leaves an app behind the chevron
        // that would fit, and a re-measure does not make it look again. Then
        // the chevron does what it did at the last collapse, and a miss
        // costs one jump at the landing.
        std::optional<bool> ruled;
        if (chevron) {
            ruled = OverflowFit_ChevronAfterCollapse();
        }
        bool chevronStays = ruled ? *ruled
                                  : chevron && ctx.chevronLandedAlong >= 0 &&
                                        ctx.chevronLandedFrame == frameLength;
        double chevronFinal =
            ruled ? chevron->startAlong : ctx.chevronLandedAlong;
        if (chevron) {
            chevron->visibleAfter = chevronStays;
        }
        double recentre = 0;
        // A full row stays where it is.
        if (frameLength > 0 && RowIsCentred() && !chevronStays) {
            double left = frameLength;
            double right = 0;
            double leaving = 0;
            for (auto& entry : ctx.animPlan) {
                if (!entry.visibleBefore) {
                    continue;
                }
                try {
                    double edge = Along(
                        ctx,
                        entry.element.TransformToVisual(frame).TransformPoint(
                            Point{0, 0}));
                    double length = LengthOf(ctx, entry.element);
                    left = std::min(left, edge);
                    right = std::max(right, edge + length);
                    if (!entry.visibleAfter) {
                        leaving += length;
                    }
                } catch (winrt::hresult_error const&) {
                }
            }
            double returning = ChevronOnBar(ctx) ? ctx.overflowedLength : 0;
            if (left < right) {
                double length = right - left - leaving + returning;
                // Mid-frame, unless the tray is in the way: a row the tray
                // pushes left ends where it ends now.
                recentre =
                    std::min((frameLength - length) / 2, right - length) - left;
            }
        }
        for (auto& entry : ctx.animPlan) {
            if (entry.visibleBefore && entry.visibleAfter) {
                double closed = 0;
                for (auto& other : ctx.animPlan) {
                    if (other.visibleBefore && !other.visibleAfter &&
                        other.startAlong < entry.startAlong) {
                        try {
                            closed += LengthOf(ctx, other.element);
                        } catch (winrt::hresult_error const&) {
                        }
                    }
                }
                entry.finalAlong = &entry == chevron
                                       ? chevronFinal
                                       : entry.startAlong - closed + recentre;
            }
        }
    } else {
        SetCollapseState(ctx, ctx.animButtons, targetCollapse);
        // Showing icons can push others into the overflow, which re-runs
        // layout; one pass measures a half-settled row.
        for (int pass = 0; pass < 3; pass++) {
            frame.UpdateLayout();
        }
        // The flip can seat a retired container back in the row, on top of a
        // real icon; the pre-plan check ran while it was still collapsed.
        if (auto repeater = ctx.repeater.get()) {
            if (HidePhantomButtons(ctx, repeater, frame, L"plan") > 0) {
                frame.UpdateLayout();
            }
        }
        ctx.overflowedLength = 0;
        for (auto& entry : ctx.animPlan) {
            entry.visibleAfter = measure(entry.element, &entry.finalAlong);
            entry.animate = entry.visibleBefore || entry.visibleAfter;
            if (entry.visibleBefore && !entry.visibleAfter) {
                try {
                    ctx.overflowedLength += LengthOf(ctx, entry.element);
                } catch (winrt::hresult_error const&) {
                }
            }
        }
    }
    // The chevron is Windows' to retire: held invisible in its slot, never
    // folded, so nothing reflows mid-plan.
    if (targetCollapse) {
        for (auto& entry : ctx.animPlan) {
            if (!entry.animate || !entry.visibleBefore || entry.visibleAfter) {
                continue;
            }
            try {
                if (winrt::get_class_name(entry.element) !=
                    L"Taskbar.OverflowToggleButton") {
                    continue;
                }
                FrameContext::GapHidden held;
                held.element = entry.element;
                held.opacity = entry.element.Opacity();
                held.maxWidth = entry.element.MaxWidth();
                entry.element.Opacity(0);
                ctx.gapHidden.push_back(std::move(held));
                entry.animate = false;
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    // The divider dies at frame one: the collapsed row has no promoted slot.
    if (targetCollapse) {
        for (auto& entry : ctx.animPlan) {
            if (!entry.animate || !entry.visibleBefore) {
                continue;
            }
            try {
                if (LengthOf(ctx, entry.element) <= 34.0 ||
                    winrt::get_class_name(entry.element) !=
                        L"Taskbar.TaskListButton") {
                    continue;
                }
                if (auto divider =
                        FindDividerRect(entry.element, 3, ctx.vertical)) {
                    FrameContext::GapHidden held;
                    held.element = divider;
                    held.opacity = divider.Opacity();
                    held.maxWidth = divider.MaxWidth();
                    divider.Opacity(0);
                    ctx.gapHidden.push_back(std::move(held));
                }
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    // The row as an array of slot lengths: closing (or opening) a one-sided
    // entry's slot moves everything past it, and stayers keep their own
    // travel. One-sided entries between two stayers share that closing
    // evenly, so their spacing stays even mid-run; with no stayer past them
    // each closes its own slot in full, toward the last stayer before it.
    // haveStart fills finalAlong for disappearing entries, the other call
    // startAlong for appearing ones.
    auto fill = [&](bool haveStart) {
        std::vector<FrameContext::PlanEntry*> row;
        for (auto& entry : ctx.animPlan) {
            if (entry.animate &&
                (haveStart ? entry.visibleBefore : entry.visibleAfter)) {
                row.push_back(&entry);
            }
        }
        auto key = [&](FrameContext::PlanEntry* entry) {
            return haveStart ? entry->startAlong : entry->finalAlong;
        };
        std::stable_sort(
            row.begin(), row.end(),
            [&](FrameContext::PlanEntry* a, FrameContext::PlanEntry* b) {
                return key(a) < key(b);
            });
        auto travelOf = [&](FrameContext::PlanEntry* entry) {
            return haveStart ? entry->finalAlong - entry->startAlong
                             : entry->startAlong - entry->finalAlong;
        };
        std::vector<FrameContext::PlanEntry*> run;
        FrameContext::PlanEntry* lead = nullptr;
        auto settle = [&](FrameContext::PlanEntry* trail) {
            double span = lead && trail ? key(trail) - key(lead) : 0;
            double closed = 0;
            for (auto* entry : run) {
                double travel = lead ? travelOf(lead) : 0;
                if (span > 0.5) {
                    travel += (travelOf(trail) - travel) *
                              (key(entry) - key(lead)) / span;
                } else {
                    try {
                        closed += LengthOf(ctx, entry->element);
                    } catch (winrt::hresult_error const&) {
                    }
                    travel -= closed;
                }
                (haveStart ? entry->finalAlong : entry->startAlong) =
                    key(entry) + travel;
            }
            run.clear();
        };
        for (auto* entry : row) {
            if (entry->visibleBefore && entry->visibleAfter) {
                settle(entry);
                lead = entry;
            } else {
                run.push_back(entry);
            }
        }
        settle(nullptr);
    };
    fill(true);
    fill(false);

    // Appearing icons hold their slots transparent until the apex: an opacity
    // cut cannot tear against the translations, a layout flip can. An icon
    // the reveal sends to the overflow is already in Windows' recycle pool
    // and gets no slide.
    if (!targetCollapse) {
        for (auto& entry : ctx.animPlan) {
            if (!entry.animate) {
                continue;
            }
            try {
                if (!entry.visibleBefore && entry.visibleAfter) {
                    FrameContext::GapHidden held;
                    held.element = entry.element;
                    held.opacity = entry.element.Opacity();
                    held.maxWidth = entry.element.MaxWidth();
                    held.fades = true;
                    entry.element.Opacity(0);
                    ctx.gapHidden.push_back(std::move(held));
                    SetSlide(ctx, entry.element, 0);
                } else if (entry.visibleBefore && entry.visibleAfter) {
                    SetSlide(ctx, entry.element,
                             entry.startAlong - entry.finalAlong);
                }
            } catch (winrt::hresult_error const&) {
            }
        }
    }

    ctx.animFadeRun = g_settings.fadeNotRunning;
    // Seat every slide here, in dispatcher context, not in the first tick. An
    // entry absent from the run's layout is in the recycle pool and gets none.
    for (auto& entry : ctx.animPlan) {
        if (!(targetCollapse ? entry.visibleBefore : entry.visibleAfter)) {
            continue;
        }
        if (entry.animate) {
            try {
                EnsureSlide(ctx, entry.element);
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    for (auto& entry : ctx.animPlan) {
        try {
            entry.visiblePhase1 =
                entry.element.Visibility() == Visibility::Visible;
        } catch (winrt::hresult_error const&) {
            entry.visiblePhase1 = entry.visibleBefore;
        }
    }

    // A reveal's flip makes Windows re-arm its reposition animations in this
    // same pass; strip last, or the commit animates.
    DeanimateRunSet(ctx, ctx.animButtons);

    return !ctx.animPlan.empty();
}

// --- PHANTOMS ---

void RestoreRepairedPhantoms(FrameContext& ctx, FrameworkElement frame) {
    for (size_t i = 0; i < ctx.phantomHidden.size();) {
        auto element = ctx.phantomHidden[i].get();
        if (!element) {
            ctx.phantomHidden.erase(ctx.phantomHidden.begin() + i);
            continue;
        }
        // Nothing hidden on suspicion may outlive the suspicion.
        bool restore = false;
        PCWSTR why = L"threw";
        double along = 0;
        try {
            along = Along(ctx, element.TransformToVisual(frame).TransformPoint(
                                   Point{0, 0}));
            double frameLength = LengthOf(ctx, frame);
            if (FindVisibleIcon(element, 3)) {
                why = L"has icon";
                restore = true;
            } else if (along < 0 || (frameLength > 0 && along > frameLength)) {
                why = L"off bar";
                restore = true;
            }
        } catch (winrt::hresult_error const&) {
            restore = true;
        }
        if (!restore) {
            i++;
            continue;
        }
        std::wstring name = L"?";
        try {
            name = std::wstring(
                Automation::AutomationProperties::GetName(element));
        } catch (winrt::hresult_error const&) {
        }
        try {
            Wh_Log(L"Phantom restored (%s) at along=%.1f: %s", why, along,
                   name.c_str());
            element.Visibility(Visibility::Visible);
        } catch (winrt::hresult_error const&) {
        }
        ctx.phantomHidden.erase(ctx.phantomHidden.begin() + i);
    }
}

// A phantom: a container the taskbar started tearing down and left in the
// row, icon already dropped, drawing its plate over the real button at the
// same spot (the stray highlight). Two buttons at one position along the strip,
// one without an icon, identifies it. Windows re-shows the container itself if
// it reuses it.
int HidePhantomButtons(FrameContext& ctx,
                       FrameworkElement repeater,
                       FrameworkElement frame,
                       PCWSTR where) {
    struct Candidate {
        FrameworkElement element{nullptr};
        double along = 0;
        bool hasIcon = false;
    };
    std::vector<Candidate> row;

    EnumChildElements(repeater, [&](FrameworkElement child) {
        try {
            if (child.Visibility() != Visibility::Visible) {
                return false;
            }
            auto classNameHstring = winrt::get_class_name(child);
            std::wstring_view className(classNameHstring);
            if (className.find(L"TaskListButton") == std::wstring_view::npos ||
                className.find(L"Panel") != std::wstring_view::npos) {
                return false;
            }
            Candidate candidate;
            candidate.element = child;
            candidate.along = Along(
                ctx,
                child.TransformToVisual(frame).TransformPoint(Point{0, 0}));
            // Parked containers and overflow entries sit thousands of pixels
            // off-screen; not this check's business.
            double frameLength = LengthOf(ctx, frame);
            if (candidate.along < 0 ||
                (frameLength > 0 && candidate.along > frameLength)) {
                return false;
            }
            candidate.hasIcon = FindVisibleIcon(child, 3) != nullptr;
            row.push_back(std::move(candidate));
        } catch (winrt::hresult_error const&) {
        }
        return false;
    });

    int hidden = 0;
    for (auto& candidate : row) {
        if (candidate.hasIcon) {
            continue;
        }
        for (auto& other : row) {
            if (other.element == candidate.element || !other.hasIcon) {
                continue;
            }
            if (std::abs(candidate.along - other.along) > 1.0) {
                continue;
            }
            // Names first, on their own: the hide must not hang on a log.
            std::wstring candName = L"?";
            std::wstring otherName = L"?";
            try {
                candName =
                    std::wstring(Automation::AutomationProperties::GetName(
                        candidate.element));
                otherName = std::wstring(
                    Automation::AutomationProperties::GetName(other.element));
            } catch (winrt::hresult_error const&) {
            }
            try {
                Wh_Log(L"Phantom hidden (%s) at along=%.1f: %s over %s", where,
                       candidate.along, candName.c_str(), otherName.c_str());
                candidate.element.Visibility(Visibility::Collapsed);
                ctx.phantomHidden.push_back(
                    winrt::make_weak(candidate.element));
                hidden++;
            } catch (winrt::hresult_error const&) {
            }
            break;
        }
    }
    return hidden;
}

// --- FINALIZE & GAP CLOSE ---

// Only the mod's own TranslateTransform is checked. Opacity and width are
// never swept: other mods zero them on purpose (tray hiding, indicator
// styling).
int VerifyRowSettled(FrameContext& ctx, FrameworkElement root, int depth) {
    if (!root || depth < 0) {
        return 0;
    }

    int repairs = 0;
    EnumChildElements(root, [&](FrameworkElement child) {
        try {
            double slide = GetSlide(ctx, child);
            if (slide != 0) {
                Wh_Log(
                    L"Settle repair: slide %.1f on %s (%s)", slide,
                    winrt::get_class_name(child).c_str(),
                    Automation::AutomationProperties::GetName(child).c_str());
                SetSlide(ctx, child, 0);
                repairs++;
            }
        } catch (winrt::hresult_error const&) {
        }

        repairs += VerifyRowSettled(ctx, child, depth - 1);
        return false;
    });
    return repairs;
}

// Order of the next running button to return around a collapse landing.
// Windows delays each entrance by the button's index in the whole list, hidden
// pins included; the entrance hook restaggers by this instead, until
// t_landingEntranceUntilMs. That outlives the settle: a button Windows has to
// build first asks for its entrance a tick after the landing.
thread_local int t_landingEntranceOrder = 0;
thread_local double t_landingEntranceUntilMs = 0;

// Off the render clock on purpose: a layout flip inside the Rendering handler
// can land a frame apart from that tick's composition writes.
void FinalizeCollapseRun(FrameContext& ctx) {
    ctx.animFinalizePending = false;
    // Windows re-arms its reposition animations between the apex and here;
    // strip them again, or the layout flip glides or strands the survivors.
    for (auto& entry : ctx.animPlan) {
        try {
            DeanimateButton(ctx, entry.element);
        } catch (winrt::hresult_error const&) {
        }
    }
    std::vector<FrameworkElement> buttons = ctx.animButtons;
    // The hides make Windows re-arm again before the pass commits, and its
    // overflow drain can surface non-running icons; settle hides them in this
    // pass or they render for a frame.
    if (auto frame = ctx.frame.get()) {
        t_landingEntranceOrder = 0;
        t_landingEntranceUntilMs = std::numeric_limits<double>::infinity();
        try {
            SettleCollapse(ctx, frame, buttons);
        } catch (winrt::hresult_error const&) {
            Wh_Log(L"Collapse finalize: SettleCollapse threw");
        }
        t_landingEntranceUntilMs = NowMs() + 250;
        ctx.chevronLandedAlong = ChevronAlong(ctx);
        try {
            ctx.chevronLandedFrame = LengthOf(ctx, frame);
        } catch (winrt::hresult_error const&) {
        }
    }
    DeanimateRunSet(ctx, buttons);
    // Back from the overflow: Windows clears its reposition animation off
    // these icons, bar the last one's, where it plays over the entrance. An
    // icon left with composition Translation on ignores Windows' park under
    // the bar and shows at rest until its entrance starts.
    for (auto& entry : ctx.animPlan) {
        if (entry.visibleBefore) {
            continue;
        }
        try {
            if (entry.element.Visibility() != Visibility::Visible) {
                continue;
            }
            if (auto icon = FindVisibleIcon(entry.element, 3)) {
                DeanimateButton(ctx, icon);
                Hosting::ElementCompositionPreview::SetIsTranslationEnabled(
                    icon, false);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    StopAnimation(ctx);
    // From the frame, not the cached row: the cached container can be stale.
    if (auto frame = ctx.frame.get()) {
        if (int repaired = VerifyRowSettled(ctx, frame, 5)) {
            Wh_Log(L"Collapse finalize: verify repaired %d", repaired);
        }
        if (auto repeater = ctx.repeater.get()) {
            HidePhantomButtons(ctx, repeater, frame, L"finalize");
        }
    }
    PostApply(ctx.dispatcher, ctx.threadId);
}

void StartAnimation(FrameContext& ctx,
                    std::vector<FrameworkElement> buttons,
                    bool targetCollapse) {
    Wh_Log(L"run start accordion target=%d buttons=%d", (int)targetCollapse,
           (int)buttons.size());
    ctx.animActive = true;
    ctx.animKind = AnimKind::Accordion;
    ctx.animTargetCollapse = targetCollapse;
    ctx.animSwapped = false;
    // Where the fading icons stand at frame one: leaving ones opaque, arriving
    // ones held at zero by the plan.
    ctx.animFade = targetCollapse ? 1 : 0;
    ctx.animButtons = std::move(buttons);
    bool planned = false;
    if (auto frame = ctx.frame.get()) {
        // No pre-sort: the plan assigns fold order from the measured
        // along-position itself.
        planned = BuildAnimPlan(ctx, frame, targetCollapse);
    }
    // After the plan: its layout passes can take most of a run's duration
    // when icons leave overflow, and a clock started earlier skips the slide.
    ctx.animStartMs = NowMs();
    if (!planned) {
        SetCollapseState(ctx, ctx.animButtons, targetCollapse);
        StopAnimation(ctx);
        return;
    }
    HookRendering(ctx, ctx.key);
}

void MeasureGapOffsets(FrameContext& ctx,
                       FrameworkElement frame,
                       std::vector<FrameworkElement> const& opened) {
    std::vector<FrameworkElement> survivors;
    std::vector<double> oldAlong;
    double frameLength = LengthOf(ctx, frame);
    for (auto const& button : ctx.animButtons) {
        if (button.Visibility() != Visibility::Visible) {
            continue;
        }
        try {
            double along = Along(
                ctx,
                button.TransformToVisual(frame).TransformPoint(Point{0, 0}));
            survivors.push_back(button);
            oldAlong.push_back(along);
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.animButtons = std::move(survivors);
    ctx.animGapOffsets.clear();
    if (ctx.animButtons.empty()) {
        return;
    }

    // Keep: without this strip a drag reorder leaves a double gap. The channel
    // responsible was never identified.
    DeanimateRunSet(ctx, ctx.animButtons);
    frame.UpdateLayout();

    // A re-show inside that layout pass reads as gaps already closed; repair
    // and lay out again.
    bool reShown = false;
    for (auto const& button : ResolveHiddenByUs(ctx)) {
        // Running is a genuine launch, not a re-show; let it by.
        if (button.Visibility() == Visibility::Visible &&
            !TaskListButton_IsRunning(button)) {
            button.Visibility(Visibility::Collapsed);
            reShown = true;
        }
    }
    if (reShown) {
        Wh_Log(L"GapClose: re-show during gap measurement, repaired");
        frame.UpdateLayout();
    }

    bool anyMoved = false;
    std::vector<size_t> arrived;
    auto parkedAt = [&](double along) {
        return along < -1 || (frameLength > 0 && along > frameLength);
    };
    std::vector<FrameworkElement> kept;
    for (size_t i = 0; i < ctx.animButtons.size(); i++) {
        auto const& button = ctx.animButtons[i];
        double offset = 0;
        // One just shown was never laid out: its old spot means nothing.
        bool wasParked =
            parkedAt(oldAlong[i]) ||
            std::find(opened.begin(), opened.end(), button) != opened.end();
        try {
            // An idle app Windows pulled in during that pass was hidden as it
            // arrived (HideIdleArrival). A hidden survivor would stop the run.
            if (button.Visibility() != Visibility::Visible) {
                continue;
            }
            double newAlong = Along(
                ctx,
                button.TransformToVisual(frame).TransformPoint(Point{0, 0}));
            // Gone behind the chevron: Windows' button now, and one it hides
            // would stop the run.
            if (ctx.gapOpening && parkedAt(newAlong)) {
                continue;
            }
            if (!wasParked) {
                // One that left the bar (the chevron, retired) has nowhere
                // to slide from: its new spot is Windows' parking place.
                if (!parkedAt(newAlong)) {
                    offset = oldAlong[i] - newAlong;
                }
            } else if (!parkedAt(newAlong)) {
                arrived.push_back(kept.size());
            }
        } catch (winrt::hresult_error const&) {
        }
        if (offset > 0.5 || offset < -0.5) {
            anyMoved = true;
        } else {
            offset = 0;
        }
        kept.push_back(button);
        ctx.animGapOffsets.push_back((float)offset);
    }
    ctx.animButtons = std::move(kept);
    if (!anyMoved) {
        ctx.animGapOffsets.clear();
        return;
    }

    for (size_t i = 0; i < ctx.animButtons.size(); i++) {
        SetSlide(ctx, ctx.animButtons[i], ctx.animGapOffsets[i]);
    }

    // The gap just made lets Windows pull a button in from the overflow, into
    // a slot its neighbour is still sliding out of. Windows does not always
    // play that button's entrance, so it is held unseen for the run.
    for (size_t i : arrived) {
        try {
            auto const& button = ctx.animButtons[i];
            ctx.gapArrivals.emplace_back(button, button.Opacity());
            button.Opacity(0);
        } catch (winrt::hresult_error const&) {
        }
    }
}

// Hide and freeze must land in one pass, or the row renders a frame with the
// gap already closed.
void StartGapCloseAnimation(
    FrameContext& ctx,
    std::vector<FrameworkElement> const& buttons,
    std::vector<std::pair<FrameworkElement, double>> deferHide,
    std::vector<FrameworkElement> const& opened = {}) {
    Wh_Log(L"run start gapclose hides=%d opened=%d", (int)deferHide.size(),
           (int)opened.size());
    // Everything the repeater lays out: on a centred bar Start and search
    // shift too.
    ctx.animButtons.clear();
    if (auto repeater = ctx.repeater.get()) {
        EnumChildElements(repeater, [&](FrameworkElement child) {
            ctx.animButtons.push_back(child);
            return false;
        });
    }
    if (ctx.animButtons.empty()) {
        ctx.animButtons = buttons;
    }
    ctx.animChildCount = CountStripChildren(ctx);
    ctx.animGapOffsets.clear();
    ctx.animActive = true;
    ctx.animKind = AnimKind::GapClose;
    // Matches the applied state so the tick keeps its hands off while it runs.
    ctx.animTargetCollapse = ctx.appliedCollapse == 1;
    ctx.animStartMs = NowMs();
    ctx.animSwapped = false;
    ctx.gapOpening = !opened.empty();
    CollapseDeferredHides(ctx, deferHide);
    if (auto frame = ctx.frame.get()) {
        MeasureGapOffsets(ctx, frame, opened);
    }
    if (ctx.gapOpening) {
        // No hold before the slide, and the chevron may have joined the strip
        // in that layout.
        ctx.animSwapped = true;
        ctx.animStartMs = NowMs();
        ctx.animChildCount = CountStripChildren(ctx);
    }
    if (ctx.animGapOffsets.empty()) {
        StopAnimation(ctx);
        return;
    }
    // The hide and freeze re-armed Windows' animations mid-pass; strip last.
    DeanimateRunSet(ctx, ctx.animButtons);
    HookRendering(ctx, ctx.key);
}

// --- APPLY & RENDER ---

// While collapsed the overflow flyout lists running apps only. Windows
// collapses the per-window entries itself and never shows an entry again; see
// OverflowFlyoutLayout_ShouldIncludeElement_Hook.
void SyncFlyoutList(FrameContext& ctx, bool collapse) {
    if (!collapse || g_unloading) {
        std::vector<FrameworkElement> hidden;
        for (auto& weak : ctx.flyoutHidden) {
            if (auto button = weak.get()) {
                hidden.push_back(button);
            }
        }
        ctx.flyoutHidden.clear();
        for (auto& button : hidden) {
            try {
                // Recycled since for a running app: that entry is Windows'
                // call.
                if (!TaskListButton_IsRunning(button)) {
                    button.Visibility(Visibility::Visible);
                }
            } catch (winrt::hresult_error const&) {
            }
        }
        return;
    }
    auto repeater = ctx.flyoutRepeater.get();
    if (!repeater) {
        return;
    }
    std::vector<FrameworkElement> buttons;
    CollectTaskListButtons(repeater, 0, buttons);
    for (auto& button : buttons) {
        try {
            if (button.Visibility() == Visibility::Visible &&
                !TaskListButton_IsRunning(button)) {
                button.Visibility(Visibility::Collapsed);
                if (!TakeFromHiddenSet(ctx.flyoutHidden, button, false)) {
                    ctx.flyoutHidden.push_back(winrt::make_weak(button));
                }
            }
        } catch (winrt::hresult_error const&) {
        }
    }
}

void UntrackFlyoutList(FrameContext& ctx) {
    if (!ctx.flyoutHooked) {
        return;
    }
    ctx.flyoutHooked = false;
    if (auto list = ctx.flyoutRepeater.get()) {
        try {
            list.LayoutUpdated(ctx.flyoutLayoutToken);
        } catch (winrt::hresult_error const&) {
        }
    }
    ctx.flyoutRepeater = nullptr;
}

// Windows writes an entry's Visibility after UpdateVisualStates has fired for
// it, so a hide from that hook is overwritten, and one from the posted apply
// lands a frame late: the flyout opens full and then shrinks. LayoutUpdated
// falls between the two, after Windows' pass and before the frame is drawn.
// The handler must be revoked before unload, wherever the context dies.
void TrackFlyoutList(FrameContext& ctx, FrameworkElement const& list) {
    if (ctx.flyoutHooked && ctx.flyoutRepeater.get() == list) {
        return;
    }
    UntrackFlyoutList(ctx);
    ctx.flyoutRepeater = winrt::make_weak(list);
    void* key = ctx.key;
    ctx.flyoutLayoutToken =
        list.LayoutUpdated([key](IInspectable const&, IInspectable const&) {
            if (g_unloading) {
                return;
            }
            try {
                if (FrameContext* ctx = GetFrameContext(key)) {
                    SyncFlyoutList(*ctx, g_reveal == RevealState::Collapsed);
                }
            } catch (...) {
            }
        });
    ctx.flyoutHooked = true;
}

// Never runs mid-animation; reports false so pending work can retry.
bool ApplyToFrame(FrameContext& ctx, bool collapse, bool instantRequested) {
    auto frame = ctx.frame.get();
    if (!frame) {
        return false;
    }
    ctx.vertical = frame.ActualHeight() > frame.ActualWidth();
    if (!collapse) {
        t_landingEntranceUntilMs = 0;
    }

    std::vector<FrameworkElement> buttons;
    if (auto repeater = ctx.repeater.get()) {
        // A rebuild (DPI change) can leave the cached container alive but
        // detached, handing back stale buttons.
        bool attached = false;
        try {
            attached = Media::VisualTreeHelper::GetParent(repeater) != nullptr;
        } catch (winrt::hresult_error const&) {
        }
        if (attached) {
            CollectTaskListButtons(repeater, 3, buttons);
        } else {
            ctx.repeater = nullptr;
        }
    }
    if (buttons.empty()) {
        CollectTaskListButtons(frame, 8, buttons);
        if (!buttons.empty()) {
            if (auto parent = Media::VisualTreeHelper::GetParent(buttons[0])
                                  .try_as<FrameworkElement>()) {
                ctx.repeater = winrt::make_weak(parent);
            }
        }
    }

    // Before anything counts: a phantom is a visible button to every line
    // below.
    RestoreRepairedPhantoms(ctx, frame);
    if (auto repeater = ctx.repeater.get()) {
        if (HidePhantomButtons(ctx, repeater, frame, L"apply") > 0) {
            buttons.clear();
            CollectTaskListButtons(repeater, 3, buttons);
        }
    }

    SyncOverflowSettings(ctx);
    SyncFlyoutList(ctx, collapse);

    // Only replace the known-good set on success: a rebuild that walks up
    // empty must not leave IsPointerClearOfButtons with nothing to test.
    if (buttons.empty()) {
        return false;
    }

    ctx.lastButtons.clear();
    for (auto& button : buttons) {
        ctx.lastButtons.push_back(winrt::make_weak(button));
    }

    // Windows' animations play from a hidden icon's old spot; off while the mod
    // manages the row.
    if (!g_unloading) {
        DeanimateRunSet(ctx, buttons);
    }

    bool instant = instantRequested || ctx.appliedCollapse < 0 ||
                   g_settings.animationMode == AnimationMode::None;

    if (!instant && (collapse ? 1 : 0) != ctx.appliedCollapse) {
        StartAnimation(ctx, std::move(buttons), collapse);
        return true;
    }

    bool animateGaps = !instant && !g_unloading &&
                       g_settings.animationMode == AnimationMode::Slide &&
                       (collapse ? 1 : 0) == ctx.appliedCollapse;
    std::vector<std::pair<FrameworkElement, double>> deferHide;
    std::vector<FrameworkElement> opened;
    bool instantReveal =
        instant && !collapse && ctx.appliedCollapse == 1 && !g_unloading;
    if (instant && collapse) {
        SettleCollapse(ctx, frame, buttons);
    } else {
        SetCollapseState(ctx, buttons, collapse,
                         animateGaps ? &deferHide : nullptr,
                         animateGaps && collapse ? &opened : nullptr);
    }
    if (instantReveal) {
        // Windows re-arms its slides inside this layout; stripped before the
        // frame is drawn, or the running apps glide across the idle ones.
        try {
            frame.UpdateLayout();
            DeanimateRunSet(ctx, buttons);
        } catch (winrt::hresult_error const&) {
        }
    }
    if (!deferHide.empty()) {
        StartGapCloseAnimation(ctx, buttons, std::move(deferHide));
    } else if (!opened.empty()) {
        StartGapCloseAnimation(ctx, buttons, {}, opened);
    } else if (!ctx.animActive) {
        // A recycled container can resurface with a stale slide. Shallow here,
        // on every taskbar event; the landing does the deep sweep.
        if (auto repeater = ctx.repeater.get()) {
            VerifyRowSettled(ctx, repeater, 0);
        }
    }
    return true;
}

void OnRenderingTick(void* key) {
    FrameContext* ctx = GetFrameContext(key);
    if (!ctx) {
        return;
    }
    if (!ctx->animActive) {
        return;
    }

    if (g_unloading || ctx->animButtons.empty()) {
        StopAnimation(*ctx);
        return;
    }

    double duration = (double)g_settings.animationDurationMs;
    double t =
        duration > 0
            ? std::clamp((NowMs() - ctx->animStartMs) / duration, 0.0, 1.0)
            : 1.0;
    double eased = CubicBezierEase(CurveFor(g_settings.animationCurve), t);

    int childCount = CountStripChildren(*ctx);
    bool countDiverged = ctx->animChildCount >= 0 && childCount >= 0 &&
                         childCount != ctx->animChildCount;

    if (ctx->animKind == AnimKind::GapClose) {
        if (countDiverged) {
            Wh_Log(L"gapclose diverge: children %d -> %d", ctx->animChildCount,
                   childCount);
            StopAnimation(*ctx);
            return;
        }
        try {
            for (auto& button : ctx->animButtons) {
                if (button.Visibility() != Visibility::Visible) {
                    Wh_Log(L"gapclose diverge: survivor hidden");
                    StopAnimation(*ctx);
                    return;
                }
            }
        } catch (winrt::hresult_error const&) {
            StopAnimation(*ctx);
            return;
        }
        // Windows' close churn can re-show a hidden icon any frame; re-assert
        // every frame. Transparent and widthless, a lost race renders empty.
        try {
            bool repaired = false;
            for (size_t i = 0; i < ctx->gapHidden.size();) {
                auto& entry = ctx->gapHidden[i];
                // Relaunched mid-run: the button is Windows' again.
                if (TaskListButton_IsRunning(entry.element)) {
                    entry.element.MaxWidth(entry.maxWidth);
                    entry.element.Opacity(entry.opacity);
                    ctx->gapHidden.erase(ctx->gapHidden.begin() + i);
                    continue;
                }
                if (entry.element.Opacity() != 0.0) {
                    entry.element.Opacity(0);
                }
                if (entry.element.MaxWidth() != 0.0) {
                    entry.element.MaxWidth(0);
                }
                i++;
            }
            for (auto const& button : ResolveHiddenByUs(*ctx)) {
                // Running is a genuine launch, not a re-show; let it by.
                if (button.Visibility() == Visibility::Visible &&
                    !TaskListButton_IsRunning(button)) {
                    button.Visibility(Visibility::Collapsed);
                    repaired = true;
                }
            }
            // Same-frame layout, or survivors render once at shifted spots.
            if (repaired) {
                if (auto frame = ctx->frame.get()) {
                    frame.UpdateLayout();
                }
            }
        } catch (winrt::hresult_error const&) {
        }

        if (!ctx->animSwapped) {
            double now = NowMs();
            if (now - ctx->animStartMs < kGapHoldMs) {
                return;
            }
            ctx->animSwapped = true;
            ctx->animStartMs = now;
            return;
        }

        double closeT =
            duration > 0
                ? std::clamp((NowMs() - ctx->animStartMs) / duration, 0.0, 1.0)
                : 1.0;
        if (closeT >= 1.0) {
            StopAnimation(*ctx);
            return;
        }
        double factor =
            1.0 - CubicBezierEase(CurveFor(g_settings.animationCurve), closeT);
        for (size_t i = 0; i < ctx->animButtons.size(); i++) {
            SetSlide(*ctx, ctx->animButtons[i],
                     ctx->animGapOffsets[i] * factor);
        }
        if (ctx->gapOpening) {
            // Unseen until its neighbour is halfway out of the slot.
            for (auto& [element, opacity] : ctx->gapArrivals) {
                try {
                    element.Opacity(opacity *
                                    std::clamp(1.0 - 2.0 * factor, 0.0, 1.0));
                } catch (winrt::hresult_error const&) {
                }
            }
        }
        return;
    }

    bool diverged = countDiverged;
    if (diverged) {
        Wh_Log(L"accordion diverge: children %d -> %d", ctx->animChildCount,
               childCount);
    }
    if (!diverged) {
        try {
            for (auto& entry : ctx->animPlan) {
                // Overflowed throughout: Windows moves it on its own clock.
                if (!entry.animate) {
                    continue;
                }
                // Visibility never flips mid-run, so the phase-one snapshot
                // holds for the whole run.
                if ((entry.element.Visibility() == Visibility::Visible) !=
                    entry.visiblePhase1) {
                    try {
                        Wh_Log(
                            L"accordion diverge: vis flip on %s expect=%d "
                            L"swapped=%d",
                            Automation::AutomationProperties::GetName(
                                entry.element)
                                .c_str(),
                            (int)entry.visiblePhase1, (int)ctx->animSwapped);
                    } catch (winrt::hresult_error const&) {
                    }
                    diverged = true;
                    break;
                }
            }
        } catch (winrt::hresult_error const&) {
            Wh_Log(L"accordion diverge: threw");
            diverged = true;
        }
    }
    if (diverged) {
        // Land first, then clean: the reverse order flashes the full row.
        // Stripped again first, or the landing glides on Windows' re-armed
        // animations.
        bool target = ctx->animTargetCollapse;
        std::vector<FrameworkElement> buttons = ctx->animButtons;
        for (auto& entry : ctx->animPlan) {
            try {
                DeanimateButton(*ctx, entry.element);
            } catch (winrt::hresult_error const&) {
            }
        }
        SetCollapseState(*ctx, buttons, target);
        StopAnimation(*ctx);
        return;
    }

    // Opacity only, on the run's own clock and not the easing; layout never
    // moves mid-run. Leaving icons reach zero at the apex, arriving ones
    // start from it; without the fade both cut there.
    bool collapse = ctx->animTargetCollapse;
    double fade = (t >= 0.5) != collapse ? 1.0 : 0.0;
    if (ctx->animFadeRun) {
        fade = std::clamp((collapse ? 0.5 - t : t - 0.5) / 0.25, 0.0, 1.0);
    }
    if (fade != ctx->animFade) {
        // Leaving icons are recorded as they start to go, and arriving ones
        // released once whole: an icon is held no longer than it is changing.
        if (collapse && ctx->animFade == 1.0) {
            for (auto& entry : ctx->animPlan) {
                if (!entry.animate || !entry.visibleBefore ||
                    entry.visibleAfter) {
                    continue;
                }
                try {
                    FrameContext::GapHidden held;
                    held.element = entry.element;
                    held.opacity = entry.element.Opacity();
                    held.maxWidth = entry.element.MaxWidth();
                    held.fades = true;
                    ctx->gapHidden.push_back(std::move(held));
                } catch (winrt::hresult_error const&) {
                }
            }
        }
        ctx->animFade = fade;
        for (auto& held : ctx->gapHidden) {
            if (!held.fades) {
                continue;
            }
            try {
                held.element.Opacity(held.opacity * fade);
            } catch (winrt::hresult_error const&) {
            }
        }
        if (!collapse && fade == 1.0) {
            std::erase_if(
                ctx->gapHidden,
                [](FrameContext::GapHidden const& held) { return held.fades; });
        }
    }

    if (t >= 0.5 && !ctx->animSwapped) {
        ctx->animSwapped = true;
        // The opacity flip can prompt fresh animations while the tick is
        // paused.
        for (auto& button : ctx->animButtons) {
            DeanimateButton(*ctx, button);
        }
    }

    if (t >= 1.0) {
        if (ctx->animTargetCollapse) {
            // Land the layout off the render clock, in the next dispatcher
            // pass.
            ctx->animFinalizePending = true;
            UnhookRendering(*ctx);
            PostApply(ctx->dispatcher, ctx->threadId);
            return;
        }
        StopAnimation(*ctx);
        return;
    }

    // Snappiness skips that share of the travel at the apex, where the icon
    // swap hides the jump.
    double skip = (double)g_settings.snappinessPct / 100.0;
    double progress = eased * (1 - skip) + (ctx->animSwapped ? skip : 0);

    try {
        for (auto& entry : ctx->animPlan) {
            bool visible =
                ctx->animSwapped ? entry.visibleAfter : entry.visibleBefore;
            // Reveal runs on the final layout throughout, collapse on the
            // starting layout; no apex switch. An entry absent from that
            // layout sits in Windows' recycle pool and is never slid.
            bool laidOut = ctx->animTargetCollapse ? entry.visibleBefore
                                                   : entry.visibleAfter;
            if (!visible || !laidOut || !entry.animate) {
                SetSlide(*ctx, entry.element, 0);
                continue;
            }
            double travel =
                ctx->animTargetCollapse
                    ? (entry.finalAlong - entry.startAlong) * progress
                    : (entry.startAlong - entry.finalAlong) * (1 - progress);
            SetSlide(*ctx, entry.element, travel);
        }
    } catch (winrt::hresult_error const&) {
    }
}

void RestoreFrame(FrameContext& ctx) {
    StopAnimation(ctx);
    DetachSlides(ctx);

    for (auto& weak : ctx.hiddenByUs) {
        if (auto button = weak.get()) {
            try {
                button.Visibility(Visibility::Visible);
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    ctx.hiddenByUs.clear();
    for (auto& weak : ctx.phantomHidden) {
        if (auto button = weak.get()) {
            try {
                button.Visibility(Visibility::Visible);
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    ctx.phantomHidden.clear();
    SyncFlyoutList(ctx, false);
    UntrackFlyoutList(ctx);
    for (auto& [weak, opacity] : ctx.dimmedByUs) {
        if (auto icon = weak.get()) {
            try {
                icon.Opacity(opacity);
            } catch (winrt::hresult_error const&) {
            }
        }
    }
    ctx.dimmedByUs.clear();
    SyncOverflowSettings(ctx);
    ReanimateButtons(ctx);
    ReleasePlates(ctx, true);
}

// --- TIMER & FRAMES ---

void OnTimerTick(void* key) {
    FrameContext* ctx = nullptr;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        auto it = g_frames->find(key);
        if (it == g_frames->end()) {
            return;
        }
        ctx = &it->second;
    }

    if (!ctx->frame.get()) {
        // The rendering hook must go too, or it dangles after unload.
        StopAnimation(*ctx);
        UntrackFlyoutList(*ctx);
        std::lock_guard<std::mutex> guard(g_framesMutex);
        if (ctx->timer) {
            ctx->timer.Stop();
            ctx->timer.Tick(ctx->tickToken);
        }
        g_frames->erase(key);
        return;
    }

    if (g_unloading) {
        // Full teardown: a Tick handler must not outlive the unload sweeps.
        RestoreFrame(*ctx);
        std::lock_guard<std::mutex> guard(g_framesMutex);
        if (ctx->timer) {
            ctx->timer.Stop();
            ctx->timer.Tick(ctx->tickToken);
        }
        g_frames->erase(key);
        return;
    }

    ULONGLONG now = GetTickCount64();
    RevealTrigger trigger = g_settings.revealTrigger;
    bool hoverLike = IsHoverLike(trigger);
    bool cursorInside = CursorOverAnyTaskbar();
    // A flip must reach every monitor; only a posted wake does that now.
    bool flipped = false;

    RevealState reveal = g_reveal;
    if (reveal == RevealState::HoverRevealed) {
        bool expire = false;
        if (g_startOpen) {
            g_lastCursorInsideTick = now;
        } else if (!hoverLike) {
            // Left over from a trigger switch; nothing else would age it.
            expire = true;
        } else if (cursorInside) {
            g_lastCursorInsideTick = now;
        } else if (now - g_lastCursorInsideTick >
                   (ULONGLONG)g_settings.hoverGraceMs) {
            expire = true;
        }
        RevealState expected = RevealState::HoverRevealed;
        if (expire && g_reveal.compare_exchange_strong(
                          expected, RevealState::Collapsed)) {
            g_emptyHoverSinceTick = 0;
            flipped = true;
        }
    } else if (reveal == RevealState::Collapsed && hoverLike) {
        // The tick has the last word on the latch; exit events can be missed.
        if (!cursorInside) {
            g_lastPointerQualified = false;
            g_emptyHoverSinceTick = 0;
        }

        if (trigger == RevealTrigger::Rest) {
            double speed = NowMs() - g_speedSampleMs > kSpeedSampleStaleMs
                               ? 0.0
                               : g_cursorSpeedPxS.load();
            if (speed > (double)g_settings.restSpeedPxPerSec) {
                g_emptyHoverSinceTick = 0;
            } else if (g_emptyHoverSinceTick == 0 && g_lastPointerQualified &&
                       cursorInside) {
                // Parked cursors produce no events; arm off the last check.
                g_emptyHoverSinceTick = now;
            }
        }

        ULONGLONG since = g_emptyHoverSinceTick;
        if (since != 0 && cursorInside &&
            now - since >= (ULONGLONG)g_settings.revealDelayMs) {
            if (PointerClearsSurfaces(g_lastQualifiedKey,
                                      g_lastQualifiedFramePt)) {
                RevealState expected = RevealState::Collapsed;
                flipped = g_reveal.compare_exchange_strong(
                    expected, RevealState::HoverRevealed);
            } else {
                g_lastPointerQualified = false;
            }
            g_emptyHoverSinceTick = 0;
        }
    }

    if (flipped) {
        WakeAllFramesAsync();
    }

    bool desired = g_reveal == RevealState::Collapsed;

    // Consumed only on a successful apply.
    uint64_t instantGen = g_instantApplyGen;
    bool instant = ctx->instantGenSeen != instantGen;

    if (ctx->animFinalizePending) {
        FinalizeCollapseRun(*ctx);
    }

    // Watchdog: Rendering stops when the bar is not being composed.
    if (ctx->animActive &&
        NowMs() - ctx->animStartMs >
            (double)g_settings.animationDurationMs * 3.0 + 1000.0) {
        Wh_Log(L"watchdog fired");
        // Land the target, or the next apply starts the same animation
        // again. Idempotent for a reveal that already landed.
        if (ctx->animKind == AnimKind::Accordion) {
            auto frame = ctx->frame.get();
            if (ctx->animTargetCollapse && frame) {
                SettleCollapse(*ctx, frame, ctx->animButtons);
            } else {
                SetCollapseState(*ctx, ctx->animButtons,
                                 ctx->animTargetCollapse);
            }
        }
        StopAnimation(*ctx);
    }

    // A toggle faster than the animation is an instant flip, and a press
    // mid-run an instant landing; never a second animation.
    bool killed = false;
    if (ctx->animActive && (instant || desired != ctx->animTargetCollapse)) {
        StopAnimation(*ctx);
        killed = true;
    }
    if (!ctx->animActive) {
        if (ApplyToFrame(*ctx, desired, instant || killed)) {
            ctx->instantGenSeen = instantGen;
            ctx->applyRetries = 0;
        } else if (ctx->applyRetries > 0) {
            ctx->applyRetries--;
        } else if (ctx->retriesArmedGen != instantGen &&
                   (instant || ctx->appliedCollapse < 0)) {
            ctx->applyRetries = 20;
            ctx->retriesArmedGen = instantGen;
        }
    }

    bool platesWaiting = ReleasePlates(*ctx, false);

    // The timer runs only while something needs a clock; everything else
    // arrives as events. Reveal terms are global: cost, not correctness.
    bool timing =
        ctx->animActive || platesWaiting || g_emptyHoverSinceTick != 0 ||
        (g_reveal == RevealState::HoverRevealed && hoverLike && !g_startOpen) ||
        (hoverLike && g_reveal == RevealState::Collapsed &&
         g_lastPointerQualified) ||
        ctx->applyRetries > 0;
    if (timing != ctx->timer.IsEnabled()) {
        if (timing) {
            ctx->timer.Start();
        } else {
            ctx->timer.Stop();
        }
    }
}

// Counted per target thread, so unload can tell a wake a dead thread will
// never run from one still coming. The decrement is tied to the delegate's
// LIFETIME, so a dropped wake still counts down. Increment first: a throwing
// ctor calls the deleter.
bool PostApply(winrt::Windows::UI::Core::CoreDispatcher const& dispatcher,
               DWORD threadId) {
    {
        std::lock_guard<std::mutex> guard(g_wakesMutex);
        g_pendingWakes[threadId]++;
    }
    auto pending = std::shared_ptr<void>(nullptr, [threadId](void*) {
        std::lock_guard<std::mutex> guard(g_wakesMutex);
        if (--g_pendingWakes[threadId] == 0) {
            g_pendingWakes.erase(threadId);
        }
    });
    // The count must never rise after unload's drain saw zero.
    if (g_unloading) {
        return false;
    }
    try {
        dispatcher.RunAsync(
            winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
            [pending]() {
                if (!g_unloading) {
                    try {
                        ApplyOnThisThreadNow();
                    } catch (...) {
                    }
                }
            });
        return true;
    } catch (winrt::hresult_error const&) {
        return false;
    }
}

// Runs inside a hook: the first apply is posted, never run here.
void RegisterFrame(void* key, FrameworkElement frame) {
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);

        // Under the lock: must not insert a live timer after cleanup ran.
        if (g_unloading) {
            return;
        }

        auto it = g_frames->find(key);
        if (it != g_frames->end()) {
            if (it->second.frame.get()) {
                return;
            }
            StopAnimation(it->second);
            UntrackFlyoutList(it->second);
            if (it->second.timer) {
                it->second.timer.Stop();
                it->second.timer.Tick(it->second.tickToken);
            }
            g_frames->erase(it);
        }

        FrameContext ctx;
        ctx.key = key;
        ctx.instantGenSeen = g_instantApplyGen;
        ctx.frame = winrt::make_weak(frame);
        ctx.dispatcher = frame.Dispatcher();
        ctx.threadId = GetCurrentThreadId();
        ctx.applyPosted = true;

        ctx.timer = DispatcherTimer();
        ctx.timer.Interval(std::chrono::milliseconds(kTimerIntervalMs));
        ctx.tickToken =
            ctx.timer.Tick([key](IInspectable const&, IInspectable const&) {
                OnTimerTick(key);
            });

        dispatcher = ctx.dispatcher;
        Wh_Log(L"Registered taskbar frame on thread %u", ctx.threadId);
        g_frames->insert_or_assign(key, std::move(ctx));
        DWORD threadId = GetCurrentThreadId();
        if (!g_frameThreads.contains(threadId)) {
            if (HANDLE hThread = OpenThread(SYNCHRONIZE, FALSE, threadId)) {
                g_frameThreads.emplace(threadId, hThread);
            }
        }
    }
    // Outside the lock: the one COM call this function makes.
    if (!PostApply(dispatcher, GetCurrentThreadId())) {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        auto it = g_frames->find(key);
        if (it != g_frames->end()) {
            it->second.applyPosted = false;
        }
    }
    // Late Taskbar.View.dll loads skip the loader-lock path; catch up here.
    StartHotkeyThread();
}

// A dead frame at a recycled address must not block re-registration.
bool IsFrameRegistered(void* key) {
    std::lock_guard<std::mutex> guard(g_framesMutex);
    auto it = g_frames->find(key);
    return it != g_frames->end() && it->second.frame.get() != nullptr;
}

// Stable addresses, single-thread owners; the pointer outlives the lock.
FrameContext* GetFrameContext(void* key) {
    std::lock_guard<std::mutex> guard(g_framesMutex);
    auto it = g_frames->find(key);
    return it == g_frames->end() ? nullptr : &it->second;
}

void ApplyOnThisThreadNow() {
    std::vector<void*> keys;
    DWORD threadId = GetCurrentThreadId();
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, ctx] : *g_frames) {
            if (ctx.threadId == threadId) {
                ctx.applyPosted = false;
                keys.push_back(key);
            }
        }
    }

    for (void* key : keys) {
        OnTimerTick(key);
    }
}

void StartTimersOnThisThread() {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> guard(g_framesMutex);
    for (auto& [key, ctx] : *g_frames) {
        if (ctx.threadId == threadId && ctx.timer && !ctx.timer.IsEnabled()) {
            ctx.timer.Start();
        }
    }
}

void WakeAllFramesAsync(bool skipCurrentThread) {
    if (g_unloading) {
        return;
    }

    // After the unload guard on purpose: the pre-unload reveal state persists.
    PersistRevealState();

    DWORD threadId = GetCurrentThreadId();
    std::vector<std::pair<winrt::Windows::UI::Core::CoreDispatcher, DWORD>>
        targets;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, ctx] : *g_frames) {
            // Callers that already applied inline skip themselves.
            if (skipCurrentThread && ctx.threadId == threadId) {
                continue;
            }
            if (ctx.dispatcher) {
                targets.emplace_back(ctx.dispatcher, ctx.threadId);
            }
        }
    }

    for (auto& [dispatcher, target] : targets) {
        PostApply(dispatcher, target);
    }
}

// --- HOVER ---

bool CursorOverAnyTaskbar() {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return false;
    }

    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return false;
    }

    HWND hRoot = GetAncestor(hWnd, GA_ROOT);
    if (!hRoot) {
        return false;
    }

    WCHAR className[64];
    if (!GetClassNameW(hRoot, className, ARRAYSIZE(className))) {
        return false;
    }

    if (wcscmp(className, L"Shell_TrayWnd") == 0 ||
        wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
        return true;
    }

    // Popups on a taskbar thread count as taskbar, or grace collapses menus.
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(hRoot, &processId);
    if (threadId && processId == GetCurrentProcessId()) {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, ctx] : *g_frames) {
            if (ctx.threadId == threadId) {
                return true;
            }
        }
    }

    return false;
}

bool IsPointerOverEmptySpace(Input::PointerRoutedEventArgs const& args) {
    auto source = args.OriginalSource().try_as<DependencyObject>();

    for (int i = 0; source && i < 16; i++) {
        if (auto element = source.try_as<FrameworkElement>()) {
            auto classNameHstring = winrt::get_class_name(element);
            std::wstring_view className(classNameHstring);
            if (className == L"Taskbar.TaskbarFrame") {
                break;
            }
            if (className.find(L"Button") != std::wstring_view::npos ||
                className.find(L"SystemTray") != std::wstring_view::npos) {
                return false;
            }
        }
        source = Media::VisualTreeHelper::GetParent(source);
    }

    return true;
}

bool IsPointerClearOfButtons(FrameContext& ctx,
                             FrameworkElement frame,
                             Point point,
                             double padding) {
    for (auto& weak : ctx.lastButtons) {
        auto button = weak.get();
        if (!button || button.Visibility() != Visibility::Visible) {
            continue;
        }

        double width = button.ActualWidth();
        double height = button.ActualHeight();
        if (width <= 0.5 || height <= 0.5) {
            continue;
        }

        Point origin{0, 0};
        try {
            origin = button.TransformToVisual(frame).TransformPoint(origin);
        } catch (winrt::hresult_error const&) {
            continue;
        }

        if (point.X >= origin.X - padding &&
            point.X <= origin.X + width + padding &&
            point.Y >= origin.Y - padding &&
            point.Y <= origin.Y + height + padding) {
            return false;
        }
    }

    return true;
}

// From the bar's root, so tray/Start/widgets get the same clearance.
bool ProbeStripIsClear(FrameworkElement frame,
                       Point framePt,
                       double padding,
                       bool vertical) {
    Point hostPt = framePt;
    FrameworkElement root = frame;
    try {
        hostPt = frame.TransformToVisual(nullptr).TransformPoint(framePt);
        for (auto parent = frame; parent;) {
            parent = Media::VisualTreeHelper::GetParent(parent)
                         .try_as<FrameworkElement>();
            if (parent) {
                root = parent;
            }
        }
    } catch (winrt::hresult_error const&) {
        return true;
    }

    double offsets[3] = {-padding, 0, padding};
    for (double offset : offsets) {
        Point probe = vertical ? Point{hostPt.X, (float)(hostPt.Y + offset)}
                               : Point{(float)(hostPt.X + offset), hostPt.Y};
        try {
            auto hits = Media::VisualTreeHelper::FindElementsInHostCoordinates(
                probe, root);
            for (auto const& hit : hits) {
                auto element = hit.try_as<FrameworkElement>();
                if (!element) {
                    continue;
                }
                auto classNameHstring = winrt::get_class_name(element);
                std::wstring_view className(classNameHstring);
                if (className.find(L"Button") != std::wstring_view::npos ||
                    className.find(L"SystemTray") != std::wstring_view::npos ||
                    className.find(L"TaskItemThumbnail") !=
                        std::wstring_view::npos) {
                    return false;
                }
            }
        } catch (winrt::hresult_error const&) {
        }
    }

    return true;
}

// Cheap per-move half: enough to arm or clear the dwell.
bool PointerQualifiesForReveal(void* key,
                               Input::PointerRoutedEventArgs const& args) {
    if (!IsPointerOverEmptySpace(args)) {
        return false;
    }

    g_lastQualifiedKey = key;
    g_lastQualifiedFramePt = Point{0, 0};

    if (g_settings.elementPaddingPx <= 0) {
        return true;
    }

    FrameContext* ctx = GetFrameContext(key);
    FrameworkElement frame = ctx ? ctx->frame.get() : nullptr;
    if (!ctx || !frame) {
        return true;
    }

    Point framePt = args.GetCurrentPoint(frame).Position();
    if (!IsPointerClearOfButtons(*ctx, frame, framePt,
                                 g_settings.elementPaddingPx)) {
        return false;
    }

    g_lastQualifiedFramePt = framePt;
    return true;
}

// Expensive half, run once at the flip rather than per move.
bool PointerClearsSurfaces(void* key, Point framePt) {
    if (g_settings.elementPaddingPx <= 0) {
        return true;
    }

    FrameContext* ctx = GetFrameContext(key);
    FrameworkElement frame = nullptr;
    if (ctx) {
        // Fail open: any tick may resolve another thread's frame here.
        try {
            frame = ctx->frame.get();
        } catch (winrt::hresult_error const&) {
            return true;
        }
    }
    if (!frame) {
        return true;
    }

    // A different window within the padding is a seam; probes past the bar's
    // own window are the screen edge or the next monitor, not a seam.
    POINT screenPt;
    if (GetCursorPos(&screenPt)) {
        HWND hAt = WindowFromPoint(screenPt);
        if (hAt) {
            UINT dpi = GetDpiForWindow(hAt);
            int paddingPx =
                MulDiv(g_settings.elementPaddingPx, dpi ? (int)dpi : 96, 96);
            HWND hBar = GetAncestor(hAt, GA_ROOT);
            RECT barRect{};
            bool haveRect = hBar && GetWindowRect(hBar, &barRect);
            int stepX = ctx->vertical ? 0 : paddingPx;
            int stepY = ctx->vertical ? paddingPx : 0;
            POINT probes[2] = {{screenPt.x - stepX, screenPt.y - stepY},
                               {screenPt.x + stepX, screenPt.y + stepY}};
            for (POINT const& probe : probes) {
                if (haveRect && (ctx->vertical ? (probe.y < barRect.top ||
                                                  probe.y >= barRect.bottom)
                                               : (probe.x < barRect.left ||
                                                  probe.x >= barRect.right))) {
                    continue;
                }
                if (WindowFromPoint(probe) != hAt) {
                    return false;
                }
            }
        }
    }

    return ProbeStripIsClear(frame, framePt, g_settings.elementPaddingPx,
                             ctx->vertical);
}

// --- HOOKS ---

// QI to one interface: raw hook pointers differ per interface slot.
void* FrameKeyFromThis(void* pThis, FrameworkElement* elementOut) {
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(element));
    if (!element) {
        return nullptr;
    }

    void* key = winrt::get_abi(element);
    *elementOut = std::move(element);
    return key;
}

// Catch-all per hook: an exception across the COM ABI kills explorer.

using TaskbarFrame_OnPointerMoved_t = int(__cdecl*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original;
void HandlePointerMoved(void* pThis, void* pArgs) {
    if (g_unloading) {
        return;
    }

    FrameworkElement element = nullptr;
    void* key = FrameKeyFromThis(pThis, &element);
    if (!key) {
        return;
    }

    if (!IsFrameRegistered(key)) {
        if (winrt::get_class_name(element) != L"Taskbar.TaskbarFrame") {
            return;
        }
        RegisterFrame(key, element);
    }

    g_lastCursorInsideTick = GetTickCount64();

    RevealTrigger trigger = g_settings.revealTrigger;
    if (!IsHoverLike(trigger) || g_reveal != RevealState::Collapsed) {
        return;
    }

    // Under 1 ms would divide into garbage; a gap over stale is a pause
    // whose first event has no measurement and must not arm anything.
    if (trigger == RevealTrigger::Rest) {
        POINT pt;
        if (GetCursorPos(&pt)) {
            double nowMs = NowMs();
            double prevMs = g_speedSampleMs.load();
            double dt = nowMs - prevMs;
            if (prevMs == 0 || dt > kSpeedSampleStaleMs) {
                g_cursorSpeedPxS = 0;
                g_speedMeasured = false;
                g_speedSampleMs = nowMs;
                g_speedSamplePrevPos = pt;
                return;
            }
            if (dt >= 1.0) {
                double dx = (double)(pt.x - g_speedSamplePrevPos.x);
                double dy = (double)(pt.y - g_speedSamplePrevPos.y);
                double instant = sqrt(dx * dx + dy * dy) * 1000.0 / dt;
                // Seeded, never averaged with the reset zero.
                g_cursorSpeedPxS =
                    g_speedMeasured ? (g_cursorSpeedPxS.load() + instant) * 0.5
                                    : instant;
                g_speedMeasured = true;
                g_speedSampleMs = nowMs;
                g_speedSamplePrevPos = pt;
            }
        }
    }

    Input::PointerRoutedEventArgs args = nullptr;
    ((IUnknown*)pArgs)
        ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                         winrt::put_abi(args));
    if (!args) {
        return;
    }

    if (!PointerQualifiesForReveal(key, args)) {
        g_lastPointerQualified = false;
        g_emptyHoverSinceTick = 0;
        return;
    }
    g_lastPointerQualified = true;
    StartTimersOnThisThread();

    if (trigger == RevealTrigger::Rest &&
        g_cursorSpeedPxS > (double)g_settings.restSpeedPxPerSec) {
        g_emptyHoverSinceTick = 0;
        return;
    }

    ULONGLONG now = GetTickCount64();
    ULONGLONG since = g_emptyHoverSinceTick;
    if (since == 0) {
        g_emptyHoverSinceTick = now;
        since = now;
    }
    if (now - since < (ULONGLONG)g_settings.revealDelayMs) {
        return;
    }

    if (!PointerClearsSurfaces(key, g_lastQualifiedFramePt)) {
        g_lastPointerQualified = false;
        g_emptyHoverSinceTick = 0;
        return;
    }

    RevealState expected = RevealState::Collapsed;
    g_reveal.compare_exchange_strong(expected, RevealState::HoverRevealed);
    g_emptyHoverSinceTick = 0;
    ApplyOnThisThreadNow();
    // Other monitors' taskbars have no running timer to notice the flip.
    WakeAllFramesAsync(true);
}

int __cdecl TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    int ret = TaskbarFrame_OnPointerMoved_Original(pThis, pArgs);
    try {
        HandlePointerMoved(pThis, pArgs);
    } catch (...) {
    }
    return ret;
}

// Exits bubble from children and other pointers too; a position still
// inside the frame keeps the state.
using TaskbarFrame_OnPointerExited_t = int(__cdecl*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerExited_t TaskbarFrame_OnPointerExited_Original;
void HandlePointerExited(void* pThis, void* pArgs) {
    if (g_unloading) {
        return;
    }

    bool stillInside = false;
    FrameworkElement element = nullptr;
    FrameKeyFromThis(pThis, &element);
    if (element && pArgs) {
        Input::PointerRoutedEventArgs args = nullptr;
        ((IUnknown*)pArgs)
            ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                             winrt::put_abi(args));
        if (args) {
            try {
                Point pt = args.GetCurrentPoint(element).Position();
                stillInside = pt.X >= 0 && pt.Y >= 0 &&
                              pt.X < element.ActualWidth() &&
                              pt.Y < element.ActualHeight();
            } catch (winrt::hresult_error const&) {
            }
        }
    }

    if (!stillInside) {
        g_lastPointerQualified = false;
        g_emptyHoverSinceTick = 0;
    }
}

int __cdecl TaskbarFrame_OnPointerExited_Hook(void* pThis, void* pArgs) {
    int ret = TaskbarFrame_OnPointerExited_Original(pThis, pArgs);
    try {
        HandlePointerExited(pThis, pArgs);
    } catch (...) {
    }
    return ret;
}

using TaskbarFrame_OnPointerPressed_t = int(__cdecl*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerPressed_t TaskbarFrame_OnPointerPressed_Original;
void HandlePointerPressed(void* pThis, void* pArgs) {
    if (g_unloading || g_settings.revealTrigger != RevealTrigger::Click) {
        return;
    }

    FrameworkElement element = nullptr;
    void* key = FrameKeyFromThis(pThis, &element);
    if (!key || !IsFrameRegistered(key)) {
        return;
    }

    Input::PointerRoutedEventArgs args = nullptr;
    ((IUnknown*)pArgs)
        ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                         winrt::put_abi(args));
    if (!args) {
        return;
    }

    // Left button only: right-click belongs to the taskbar's context menu.
    if (args.GetCurrentPoint(nullptr).Properties().PointerUpdateKind() !=
        winrt::Windows::UI::Input::PointerUpdateKind::LeftButtonPressed) {
        return;
    }

    if (!PointerQualifiesForReveal(key, args) ||
        !PointerClearsSurfaces(key, g_lastQualifiedFramePt)) {
        return;
    }

    // A press mid-transition lands the state the run is heading to, rather
    // than snapping back to the one it left. A gap-close is not a transition:
    // a press during one still toggles.
    FrameContext* ctx = GetFrameContext(key);
    if (ctx && ctx->animActive && ctx->animKind == AnimKind::Accordion) {
        g_instantApplyGen++;
    } else {
        FlipReveal();
    }
    g_emptyHoverSinceTick = 0;
    ApplyOnThisThreadNow();
    // Other monitors' taskbars have no running timer to notice the flip.
    WakeAllFramesAsync(true);
}

int __cdecl TaskbarFrame_OnPointerPressed_Hook(void* pThis, void* pArgs) {
    int ret = TaskbarFrame_OnPointerPressed_Original(pThis, pArgs);
    try {
        HandlePointerPressed(pThis, pArgs);
    } catch (...) {
    }
    return ret;
}

// Second discovery path, for taskbars the cursor has not visited yet.
using TaskbarFrame_MeasureOverride_t =
    int(__cdecl*)(void* pThis,
                  winrt::Windows::Foundation::Size size,
                  winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
void HandleFrameMeasure(void* pThis) {
    // Layout hot path: cheapest guard first.
    if (g_unloading) {
        return;
    }

    FrameworkElement element = nullptr;
    void* key = FrameKeyFromThis(pThis, &element);
    if (!key || IsFrameRegistered(key)) {
        return;
    }

    if (winrt::get_class_name(element) == L"Taskbar.TaskbarFrame") {
        RegisterFrame(key, element);
    }
}

int __cdecl TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);
    try {
        HandleFrameMeasure(pThis);
    } catch (...) {
    }
    return ret;
}

// Optional, same interface and call shape as get_IsRunning.
TaskListButton_get_IsRunning_t TaskListButton_get_HasLabel;

// Several frames can share a thread; an element is judged against its own
// frame, found by walking up from it. anyOnThread gets a frame of this thread
// for an element that sits outside every one.
FrameContext* FrameContextOf(FrameworkElement const& element,
                             FrameContext** anyOnThread = nullptr) {
    std::vector<FrameContext*> candidates;
    DWORD threadId = GetCurrentThreadId();
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, frameCtx] : *g_frames) {
            if (frameCtx.threadId == threadId) {
                candidates.push_back(&frameCtx);
            }
        }
    }
    if (anyOnThread) {
        *anyOnThread = candidates.empty() ? nullptr : candidates[0];
    }
    auto node =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    for (int depth = 0; node && depth < 12; depth++) {
        for (auto* candidate : candidates) {
            if (candidate->frame.get() == node) {
                return candidate;
            }
        }
        node =
            Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
    }
    return nullptr;
}

// While the idle apps are hidden, one that Windows brings onto the bar is
// hidden here, as its button is handed over and before any layout pass has
// measured it. Left for the posted apply, it is on screen for a frame, and
// Windows measures it at full width in its next pass, finds no room, sends
// it back behind the chevron and brings it in again the pass after.
bool HideIdleArrival(void* buttonAbi) {
    try {
        winrt::Windows::Foundation::IUnknown unknown;
        winrt::copy_from_abi(unknown, buttonAbi);
        auto element = unknown.try_as<FrameworkElement>();
        if (!element || TaskListButton_IsRunning(element)) {
            return false;
        }
        FrameContext* ctx = FrameContextOf(element);
        if (!ctx || ctx->appliedCollapse != 1) {
            return false;
        }
        SetIconDimmed(*ctx, element, g_settings.dimNotRunning, true);
        element.Visibility(Visibility::Collapsed);
        if (!TakeFromHiddenSet(ctx->hiddenByUs, element, false)) {
            ctx->hiddenByUs.push_back(winrt::make_weak(element));
        }
        return true;
    } catch (...) {
    }
    return false;
}

bool HasLabel(void* buttonAbi) {
    bool labelled = false;
    return TaskListButton_get_HasLabel && buttonAbi &&
           SUCCEEDED(TaskListButton_get_HasLabel(buttonAbi, &labelled)) &&
           labelled;
}

// Set while Windows starts one button's entrance; zero otherwise.
thread_local double t_entranceValue = 0;
thread_local int64_t t_entranceDuration = 0;

using TaskListButton_StartEntranceAnimation_t =
    void(__cdecl*)(void* pThis, double value, int64_t duration);
TaskListButton_StartEntranceAnimation_t
    TaskListButton_StartEntranceAnimation_Original;

// Blocking a promotion leaves Windows waiting for a regroup that never moves
// a button. Until that clears, it plays the regroup animation in place of
// every slide-in, and on an unlabelled button that shows nothing.
using TaskListButton_PlayGlommingAnimation_t = void(__cdecl*)(void* pThis);
TaskListButton_PlayGlommingAnimation_t
    TaskListButton_PlayGlommingAnimation_Original;
void __cdecl TaskListButton_PlayGlommingAnimation_Hook(void* pThis) {
    double value = std::exchange(t_entranceValue, 0);
    if (value > 0 && TaskListButton_StartEntranceAnimation_Original) {
        TaskListButton_StartEntranceAnimation_Original(pThis, value,
                                                       t_entranceDuration);
        return;
    }
    TaskListButton_PlayGlommingAnimation_Original(pThis);
}

using TaskbarFrame_StartTaskListButtonEntranceAnimation_t =
    void(__cdecl*)(void* pThis,
                   void** button,
                   unsigned index,
                   int64_t duration,
                   double value);
TaskbarFrame_StartTaskListButtonEntranceAnimation_t
    TaskbarFrame_StartTaskListButtonEntranceAnimation_Original;
void __cdecl TaskbarFrame_StartTaskListButtonEntranceAnimation_Hook(
    void* pThis,
    void** button,
    unsigned index,
    int64_t duration,
    double value) {
    // A button we collapsed before Windows asked has no size. Forwarding that
    // request made Explorer fail fast (E_INVALIDARG in Windows.UI.Xaml).
    if (value <= 0) {
        Wh_Log(L"Zero-size entrance skipped: index=%u", index);
        return;
    }
    // Only with Narrow overflow: that is where idle apps come in several at a
    // time. A hidden button gets no entrance.
    if (t_idleHidden && g_settings.narrowOverflow && !g_unloading &&
        HideIdleArrival(*button)) {
        return;
    }
    if (NowMs() < t_landingEntranceUntilMs) {
        // With a second window of an app open, Windows builds a labelled
        // button for it in every layout pass and throws it away at once. An
        // entrance started on it leaves Windows' in-progress mark on the
        // recycled button object, and Windows refuses the entrance of the
        // next app handed that object.
        if (HasLabel(*button)) {
            return;
        }
        bool running = true;
        try {
            winrt::Windows::Foundation::IUnknown unknown;
            winrt::copy_from_abi(unknown, *button);
            if (auto element = unknown.try_as<FrameworkElement>()) {
                running = TaskListButton_IsRunning(element);
            }
        } catch (...) {
        }
        // 16 ms a step, in 100 ns ticks. The hidden ones wait for nothing.
        duration = running ? 160000LL * t_landingEntranceOrder++ : 0;
    }
    t_entranceDuration = duration;
    t_entranceValue =
        g_settings.narrowOverflow && !g_unloading && !HasLabel(*button) ? value
                                                                        : 0;
    TaskbarFrame_StartTaskListButtonEntranceAnimation_Original(
        pThis, button, index, duration, value);
    t_entranceValue = 0;
}

using TaskListButton_OnClearing_t = void(__cdecl*)(void* pThis);
TaskListButton_OnClearing_t TaskListButton_OnClearing_Original;
void __cdecl TaskListButton_OnClearing_Hook(void* pThis) {
    if (!g_unloading) {
        try {
            // pThis is the implementation object; its first interface sits
            // three pointers in.
            winrt::Windows::Foundation::IUnknown unknown;
            winrt::copy_from_abi(unknown, (void**)pThis + 3);
            if (auto button = unknown.try_as<FrameworkElement>()) {
                if (FrameContext* ctx = FrameContextOf(button)) {
                    StillPlate(*ctx, button);
                }
            }
        } catch (...) {
        }
    }
    TaskListButton_OnClearing_Original(pThis);
}

// --- OVERFLOW FIT ---
// Windows fits the task strip in one pass per layout (UpdateOverflow): it adds
// up the items that can never overflow, sets room aside for one recently used
// app, then lets each app onto the bar while it still fits. Left alone, the
// room set aside is as wide as whichever app it picked (nothing when this mod
// has hidden that app), the chevron's width counts against the apps while it
// shows and twice for the last app in line, and an idle app behind the chevron
// is estimated at full width although this mod hides it on arrival.
// With Narrow overflow on, three inputs of that pass are replaced. The outcome
// is one empty slot always, and a chevron only when the apps that take room do
// not all fit beside that slot.
using SetIsMostRecentlyUsedForGroup_t = void(__cdecl*)(void* pThis,
                                                       void* context,
                                                       unsigned int index,
                                                       bool value);
SetIsMostRecentlyUsedForGroup_t SetIsMostRecentlyUsedForGroup_Original;

enum : uint8_t { kFitOther, kFitGroup, kFitWindow, kFitChevron };
struct OverflowFitPass {
    int phase = 0;  // 1 adding up the fixed items, 2 fitting the apps
    bool inSetAside = false;
    bool setAsideArmed = false;
    unsigned setAsideIndex = 0;
    float room = 0;
    float fixed = 0;  // without the chevron
    bool chevronHeld = false;
    int promoted = -1;  // a group Windows holds as promoted, by item index
    std::vector<uint8_t> kinds;
};
thread_local OverflowFitPass t_fit;
// One app's extent and the chevron's, as last measured. Both are in
// device-independent units, so one pair serves every taskbar on the thread.
thread_local float t_fitSlot = 0;
thread_local float t_fitChevron = 0;

bool OverflowFit_Active() {
    return g_settings.narrowOverflow && !g_unloading;
}

// Without Narrow overflow the click slot is taken off the room of all three
// steps of Windows' measure: collapse (labels and icons shrink), expand, and
// the overflow pass. With different rooms, one step undoes what another did
// and the icons flip size on every layout.
constexpr float kClickSlot = 44;
float OverflowFit_RoomLeft(float available) {
    return WantedOverflowMode() == OverflowMode::KeepSlot
               ? std::max(0.0f, available - kClickSlot)
               : available;
}

using OverflowFit_Collapse_t = float(__cdecl*)(void* pThis,
                                               void* context,
                                               float total,
                                               float available);
OverflowFit_Collapse_t OverflowFit_Collapse_Original;
float __cdecl OverflowFit_Collapse_Hook(void* pThis,
                                        void* context,
                                        float total,
                                        float available) {
    return OverflowFit_Collapse_Original(pThis, context, total,
                                         OverflowFit_RoomLeft(available));
}

uint8_t OverflowFit_KindOf(void* item) {
    if (!item) {
        return kFitOther;
    }
    try {
        winrt::Windows::Foundation::IInspectable inspectable;
        winrt::copy_from_abi(inspectable, item);
        winrt::hstring name = winrt::get_class_name(inspectable);
        if (name == L"Taskbar.TaskListGroupViewModel") {
            return kFitGroup;
        }
        if (name == L"Taskbar.TaskListWindowViewModel") {
            return kFitWindow;
        }
        if (name == L"Taskbar.OverflowItemViewModel") {
            return kFitChevron;
        }
    } catch (...) {
    }
    return kFitOther;
}

// Windows asks this of every item in turn while it adds up the fixed ones, so
// the call order there is the item index. Only the third argument is live:
// the optimiser dropped the other two (26300.10251).
using OverflowFit_CanMove_t = bool(__cdecl*)(void* pThis,
                                             void* context,
                                             void** item);
OverflowFit_CanMove_t OverflowFit_CanMove_Original;
bool __cdecl OverflowFit_CanMove_Hook(void* pThis, void* context, void** item) {
    if (t_fit.phase == 1) {
        t_fit.kinds.push_back(OverflowFit_KindOf(item ? *item : nullptr));
    }
    return OverflowFit_CanMove_Original(pThis, context, item);
}

// The apps of the last layout pass: a group, running when a window follows.
int OverflowFit_Apps(bool runningOnly) {
    auto const& kinds = t_fit.kinds;
    int apps = 0;
    for (size_t i = 0; i < kinds.size(); i++) {
        if (kinds[i] == kFitGroup &&
            (!runningOnly ||
             (i + 1 < kinds.size() && kinds[i + 1] == kFitWindow))) {
            apps++;
        }
    }
    return apps;
}

// Reads the last pass on this thread. With several taskbars on one thread
// that can be another bar's pass.
std::optional<bool> OverflowFit_ChevronAfterCollapse() {
    if (!OverflowFit_Active() || t_fitSlot <= 0 || t_fit.kinds.empty()) {
        return std::nullopt;
    }
    return t_fit.fixed + t_fitSlot * (OverflowFit_Apps(true) + 1) > t_fit.room;
}

using OverflowFit_MinExtent_t = float(__cdecl*)(void* pThis,
                                                void* context,
                                                unsigned index);
OverflowFit_MinExtent_t OverflowFit_MinExtent_Original;
float __cdecl OverflowFit_MinExtent_Hook(void* pThis,
                                         void* context,
                                         unsigned index) {
    float extent = OverflowFit_MinExtent_Original(pThis, context, index);
    OverflowFitPass& fit = t_fit;
    if (fit.phase == 1) {
        uint8_t kind = index < fit.kinds.size() ? fit.kinds[index] : kFitOther;
        if (kind == kFitChevron) {
            if (extent > 0) {
                t_fitChevron = extent;
            }
            // The chevron takes no room in Windows' sums; the room set aside
            // below carries its width whenever it will be needed.
            if (OverflowFit_Active() && t_fitSlot > 0) {
                fit.chevronHeld = true;
                return 0;
            }
        } else if (kind == kFitOther) {
            fit.fixed += extent;
        } else if (kind == kFitGroup) {
            // The only app measured this early is one already promoted.
            fit.promoted = (int)index;
        }
        return extent;
    }
    if (!fit.inSetAside || !fit.setAsideArmed || index != fit.setAsideIndex) {
        return extent;
    }
    fit.setAsideArmed = false;
    if (extent > 0) {
        t_fitSlot = extent;
    }
    if (!OverflowFit_Active() || t_fitSlot <= 0) {
        return extent;
    }
    // Every app takes room while revealed, only the running ones once the
    // idle ones are hidden.
    int apps = OverflowFit_Apps(t_idleHidden);
    bool fits = fit.fixed + t_fitSlot * (apps + 1) <= fit.room;
    float setAside = t_fitSlot + (fit.chevronHeld && !fits ? t_fitChevron : 0);
    thread_local int lastApps = -1;
    thread_local bool lastFits = false;
    if (apps != lastApps || fits != lastFits) {
        lastApps = apps;
        lastFits = fits;
        Wh_Log(
            L"Overflow fit: apps=%d fits=%d room=%.1f fixed=%.1f "
            L"slot=%.1f set-aside=%.1f",
            apps, (int)fits, fit.room, fit.fixed, t_fitSlot, setAside);
    }
    return setAside;
}

// The same early measure, for a promoted app that is behind the chevron.
OverflowFit_MinExtent_t OverflowFit_EstimatedElement_Original;
float __cdecl OverflowFit_EstimatedElement_Hook(void* pThis,
                                                void* context,
                                                unsigned index) {
    OverflowFitPass& fit = t_fit;
    if (fit.phase == 1 && index < fit.kinds.size() &&
        fit.kinds[index] == kFitGroup) {
        fit.promoted = (int)index;
    }
    return OverflowFit_EstimatedElement_Original(pThis, context, index);
}

using OverflowFit_SetAside_t = void(__cdecl*)(void* pThis,
                                              void* context,
                                              void* state);
OverflowFit_SetAside_t OverflowFit_SetAside_Original;
void __cdecl OverflowFit_SetAside_Hook(void* pThis,
                                       void* context,
                                       void* state) {
    t_fit.phase = 2;
    t_fit.inSetAside = true;
    t_fit.setAsideArmed = false;
    // The hooks block every new promotion, so a promoted app here was promoted
    // before they were in (a reload leaves one). Windows keeps its seat until
    // another app is activated; this is its own call for taking it back.
    if (t_fit.promoted >= 0 && OverflowFit_Active() &&
        SetIsMostRecentlyUsedForGroup_Original) {
        Wh_Log(L"Stale promotion demoted: index=%d", t_fit.promoted);
        SetIsMostRecentlyUsedForGroup_Original(pThis, context,
                                               (unsigned)t_fit.promoted, false);
    }
    OverflowFit_SetAside_Original(pThis, context, state);
    t_fit.inSetAside = false;
}

// Windows runs the overflow pass only while something overflows, or when the
// summed extent of the strip exceeds the room. This is the last step of that
// sum when nothing overflows. The empty slot is counted into it, so a row
// that would fill the slot sends Windows into the pass, where the fit above
// decides. The pass's own total includes the slot already.
// The slot's width is only learned inside that pass, so until it is known the
// pass is forced: a row that just fits after a load would never get its slot.
using OverflowFit_Expand_t = float(__cdecl*)(void* pThis,
                                             void* context,
                                             float total,
                                             float available);
OverflowFit_Expand_t OverflowFit_Expand_Original;
float __cdecl OverflowFit_Expand_Hook(void* pThis,
                                      void* context,
                                      float total,
                                      float available) {
    float room = OverflowFit_RoomLeft(available);
    float extent = OverflowFit_Expand_Original(pThis, context, total, room);
    if (!OverflowFit_Active()) {
        // Windows compares this with the full room.
        return extent + (available - room);
    }
    return extent + (t_fitSlot > 0 ? t_fitSlot : available);
}

// Windows asks this only of a group that is behind the chevron. This mod hides
// an idle one once it arrives, so while the idle apps are hidden it is
// estimated at no width: it passes the room test whatever is left and adds
// nothing. A group already on the bar is measured for real and not touched.
using OverflowFit_EstimatedGroup_t = float(__cdecl*)(void* pThis,
                                                     void* context,
                                                     unsigned index);
OverflowFit_EstimatedGroup_t OverflowFit_EstimatedGroup_Original;
float __cdecl OverflowFit_EstimatedGroup_Hook(void* pThis,
                                              void* context,
                                              unsigned index) {
    float extent = OverflowFit_EstimatedGroup_Original(pThis, context, index);
    OverflowFitPass& fit = t_fit;
    bool idle =
        fit.phase == 2 && index < fit.kinds.size() &&
        fit.kinds[index] == kFitGroup &&
        !(index + 1 < fit.kinds.size() && fit.kinds[index + 1] == kFitWindow);
    return idle && t_idleHidden && OverflowFit_Active() ? 0 : extent;
}

// MSVC returns the pair<float, bool> through a hidden pointer after pThis.
using OverflowFit_UpdateOverflow_t = void*(__cdecl*)(void* pThis,
                                                     void* result,
                                                     void* context,
                                                     float available);
OverflowFit_UpdateOverflow_t OverflowFit_UpdateOverflow_Original;
void* __cdecl OverflowFit_UpdateOverflow_Hook(void* pThis,
                                              void* result,
                                              void* context,
                                              float available) {
    available = OverflowFit_RoomLeft(available);
    OverflowFitPass& fit = t_fit;
    fit.phase = 1;
    fit.inSetAside = false;
    fit.setAsideArmed = false;
    fit.room = available;
    fit.fixed = 0;
    fit.chevronHeld = false;
    fit.promoted = -1;
    fit.kinds.clear();
    void* ret =
        OverflowFit_UpdateOverflow_Original(pThis, result, context, available);
    fit.phase = 0;
    return ret;
}

// The flyout's layout asks this about each entry just before measuring it. A no
// collapses the entry, but a yes never shows it again, so one that was hidden
// before and is reused for another app would leave a gap. Idle apps stay
// hidden while collapsed: SyncFlyoutList would hide them again, in a loop.
using OverflowFlyoutLayout_ShouldIncludeElement_t =
    bool(__cdecl*)(void* pThis, UIElement const& element);
OverflowFlyoutLayout_ShouldIncludeElement_t
    OverflowFlyoutLayout_ShouldIncludeElement_Original;
bool __cdecl OverflowFlyoutLayout_ShouldIncludeElement_Hook(
    void* pThis,
    UIElement const& element) {
    bool include =
        OverflowFlyoutLayout_ShouldIncludeElement_Original(pThis, element);
    if (!include || g_unloading) {
        return include;
    }
    try {
        auto entry = element.try_as<FrameworkElement>();
        if (entry && entry.Visibility() == Visibility::Collapsed &&
            winrt::get_class_name(entry) == L"Taskbar.TaskListButton" &&
            (g_reveal != RevealState::Collapsed ||
             TaskListButton_IsRunning(entry))) {
            entry.Visibility(Visibility::Visible);
            Wh_Log(L"Chevron list: left hidden, shown again: %s",
                   Automation::AutomationProperties::GetName(entry).c_str());
        }
    } catch (...) {
    }
    return include;
}

// Fired on button state changes (launch/close/active). The apply is posted,
// never inline: heavy work in the update pass risks rerendering loops.
using TaskListButton_UpdateVisualStates_t = void(__cdecl*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void __cdecl TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);
    if (g_unloading) {
        return;
    }
    // Ghost guard: Windows' overflow drain can surface a non-running icon for
    // a frame before the posted apply; this hook runs inside the drain's own
    // pass, early enough to hide it unrendered.
    try {
        if (g_reveal == RevealState::Collapsed) {
            // Adapted from taskbar-labels (m417z): pThis is the implementation
            // object, not an ABI pointer; its first interface sits three
            // pointers in.
            void* unknownAbi = (void**)pThis + 3;
            winrt::Windows::Foundation::IUnknown unknown;
            winrt::copy_from_abi(unknown, unknownAbi);
            FrameworkElement element = unknown.try_as<FrameworkElement>();
            FrameContext* ctx = nullptr;
            if (element) {
                FrameContext* anyOnThread = nullptr;
                ctx = FrameContextOf(element, &anyOnThread);
                // Outside every frame: the overflow flyout's entry.
                if (!ctx && anyOnThread) {
                    auto list = Media::VisualTreeHelper::GetParent(element)
                                    .try_as<FrameworkElement>();
                    if (list && list.Name() == L"OverflowFlyoutListRepeater") {
                        TrackFlyoutList(*anyOnThread, list);
                        // Windows fills an entry in before it marks it
                        // running, and SyncFlyoutList hides one it meets in
                        // between. Windows collapses its per-window entries
                        // after this, so they do not come back doubled.
                        if (TaskListButton_IsRunning(element) &&
                            TakeFromHiddenSet(anyOnThread->flyoutHidden,
                                              element, true) &&
                            element.Visibility() == Visibility::Collapsed) {
                            Wh_Log(
                                L"Chevron list: running after all, shown "
                                L"again: %s",
                                Automation::AutomationProperties::GetName(
                                    element)
                                    .c_str());
                            element.Visibility(Visibility::Visible);
                        }
                    }
                }
            }
            if (ctx && ctx->appliedCollapse == 1 &&
                NowMs() - ctx->collapseLandedMs < 1000.0) {
                if (winrt::get_class_name(element) ==
                        L"Taskbar.TaskListButton" &&
                    element.Visibility() == Visibility::Visible &&
                    !TaskListButton_IsRunning(element) &&
                    !IsParkedOffBar(*ctx, element)) {
                    Wh_Log(L"ghost hidden on sight: %s",
                           Automation::AutomationProperties::GetName(element)
                               .c_str());
                    element.Visibility(Visibility::Collapsed);
                    if (!TakeFromHiddenSet(ctx->hiddenByUs, element, false)) {
                        ctx->hiddenByUs.push_back(winrt::make_weak(element));
                    }
                }
            }
        }
    } catch (...) {
    }
    try {
        winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
        DWORD threadId = GetCurrentThreadId();
        {
            std::lock_guard<std::mutex> guard(g_framesMutex);
            for (auto& [key, ctx] : *g_frames) {
                if (ctx.threadId == threadId && ctx.dispatcher) {
                    if (ctx.applyPosted) {
                        return;
                    }
                    ctx.applyPosted = true;
                    dispatcher = ctx.dispatcher;
                    break;
                }
            }
        }
        if (dispatcher && !PostApply(dispatcher, threadId)) {
            // Failed post: un-latch, or this thread goes deaf to events.
            std::lock_guard<std::mutex> guard(g_framesMutex);
            for (auto& [key, ctx] : *g_frames) {
                if (ctx.threadId == threadId) {
                    ctx.applyPosted = false;
                }
            }
        }
    } catch (...) {
    }
}

// The promoted app's divider and widening hang off this flag alone; the
// overflow fitting around it (TryPromoteMru) must run untouched, or nothing
// is ever capped.
void __cdecl SetIsMostRecentlyUsedForGroup_Hook(void* pThis,
                                                void* context,
                                                unsigned int index,
                                                bool value) {
    if (value && t_fit.inSetAside) {
        t_fit.setAsideArmed = true;
        t_fit.setAsideIndex = index;
    }
    if (value && g_settings.narrowOverflow && !g_unloading) {
        value = false;
    }
    SetIsMostRecentlyUsedForGroup_Original(pThis, context, index, value);
}

// Focusing a running app from the overflow flyout promotes it without
// passing through the layout above; the flag lands on its view model.
bool AllowViewModelPromotion(bool value) {
    return value && (!g_settings.narrowOverflow || g_unloading);
}

using ViewModel_IsMostRecentlyUsed_t = void(__cdecl*)(void* pThis, bool value);
ViewModel_IsMostRecentlyUsed_t
    TaskListGroupViewModel_IsMostRecentlyUsed_Original;
void __cdecl TaskListGroupViewModel_IsMostRecentlyUsed_Hook(void* pThis,
                                                            bool value) {
    TaskListGroupViewModel_IsMostRecentlyUsed_Original(
        pThis, AllowViewModelPromotion(value));
}

ViewModel_IsMostRecentlyUsed_t
    TaskListWindowViewModel_IsMostRecentlyUsed_Original;
void __cdecl TaskListWindowViewModel_IsMostRecentlyUsed_Hook(void* pThis,
                                                             bool value) {
    TaskListWindowViewModel_IsMostRecentlyUsed_Original(
        pThis, AllowViewModelPromotion(value));
}

// Icon size in px: Windows sends 16 while the bar is full and 24 otherwise
// (build 26200). The floor is the largest size seen, so a size another mod
// raised is kept. Its shrink also re-runs promotion outside
// SetIsMostRecentlyUsedForGroup.
std::atomic<double> g_iconSizeFloor = 24.0;
using TaskbarConfiguration_SetDynamicIconSize_t = bool(__cdecl*)(void* pThis,
                                                                 double size);
TaskbarConfiguration_SetDynamicIconSize_t
    TaskbarConfiguration_SetDynamicIconSize_Original;
bool __cdecl TaskbarConfiguration_SetDynamicIconSize_Hook(void* pThis,
                                                          double size) {
    double floor = g_iconSizeFloor;
    if (size > floor) {
        floor = size;
        g_iconSizeFloor = floor;
    }
    if (size < floor && g_settings.narrowOverflow && !g_unloading) {
        size = floor;
    }
    return TaskbarConfiguration_SetDynamicIconSize_Original(pThis, size);
}

// --- HOTKEY & START ---

bool ParseHotkey(std::wstring spec, UINT* modifiers, UINT* vk) {
    *modifiers = 0;
    *vk = 0;

    size_t pos = 0;
    while (pos <= spec.size()) {
        size_t plus = spec.find(L'+', pos);
        std::wstring token = spec.substr(
            pos, plus == std::wstring::npos ? std::wstring::npos : plus - pos);

        size_t first = token.find_first_not_of(L" \t");
        size_t last = token.find_last_not_of(L" \t");
        token = (first == std::wstring::npos)
                    ? L""
                    : token.substr(first, last - first + 1);
        for (auto& c : token) {
            c = towlower(c);
        }

        if (!token.empty()) {
            if (token == L"ctrl" || token == L"control") {
                *modifiers |= MOD_CONTROL;
            } else if (token == L"alt") {
                *modifiers |= MOD_ALT;
            } else if (token == L"shift") {
                *modifiers |= MOD_SHIFT;
            } else if (token == L"win") {
                *modifiers |= MOD_WIN;
            } else if (token == L"space") {
                if (*vk) {
                    return false;
                }
                *vk = VK_SPACE;
            } else if (token.size() == 1 &&
                       ((token[0] >= L'a' && token[0] <= L'z') ||
                        (token[0] >= L'0' && token[0] <= L'9'))) {
                if (*vk) {
                    return false;
                }
                *vk = towupper(token[0]);
            } else if (token[0] == L'f' && token.size() >= 2 &&
                       token.size() <= 3) {
                int n = _wtoi(token.c_str() + 1);
                if (n < 1 || n > 24 || *vk) {
                    return false;
                }
                *vk = VK_F1 + n - 1;
            } else {
                return false;
            }
        }

        if (plus == std::wstring::npos) {
            break;
        }
        pos = plus + 1;
    }

    return *vk != 0;
}

// Never waits on a taskbar thread, or unload could strand the worker.
void ToggleCollapse() {
    bool revealed = FlipReveal() == RevealState::Revealed;
    g_emptyHoverSinceTick = 0;
    g_lastPointerQualified = false;
    g_instantApplyGen++;
    Wh_Log(L"Hotkey toggled reveal to %d", (int)revealed);
    WakeAllFramesAsync();

    bool anyFrames;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        anyFrames = !g_frames->empty();
    }
    if (!anyFrames) {
        NudgeTaskbarsForDiscovery();
    }
}

void OnStartMenuVisibility(bool visible) {
    if (g_unloading || !g_settings.revealOnWinStart) {
        return;
    }

    if (visible) {
        // Flag first, or the tick can age the reveal before it is held.
        g_startOpen = true;
        RevealState expected = RevealState::Collapsed;
        if (g_reveal.compare_exchange_strong(expected,
                                             RevealState::HoverRevealed)) {
            Wh_Log(L"Start menu opened, revealing");
            WakeAllFramesAsync();
        }
        return;
    }

    if (g_startOpen.exchange(false)) {
        // Hover hands over to grace; elsewhere the reveal ends with Start.
        if (IsHoverLike(g_settings.revealTrigger) && CursorOverAnyTaskbar()) {
            g_lastCursorInsideTick = GetTickCount64();
        } else {
            RevealState expected = RevealState::HoverRevealed;
            g_reveal.compare_exchange_strong(expected, RevealState::Collapsed);
        }
        Wh_Log(L"Start menu closed");
        WakeAllFramesAsync();
    }
}

// Callbacks arrive on COM worker threads; only thread-safe state here.
class StartVisibilitySink final : public IAppVisibilityEvents {
   public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppvObject) override {
        if (!ppvObject) {
            return E_POINTER;
        }
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(IAppVisibilityEvents)) {
            *ppvObject = static_cast<IAppVisibilityEvents*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override {
        return (ULONG)InterlockedIncrement(&m_refCount);
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG remaining = (ULONG)InterlockedDecrement(&m_refCount);
        if (remaining == 0) {
            delete this;
        }
        return remaining;
    }

    HRESULT STDMETHODCALLTYPE
    AppVisibilityOnMonitorChanged(HMONITOR,
                                  MONITOR_APP_VISIBILITY,
                                  MONITOR_APP_VISIBILITY) override {
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    LauncherVisibilityChange(BOOL currentVisibleState) override {
        // First thing: teardown waits on this count for a call in flight.
        g_sinkCallbacks++;
        // One log so a build where IAppVisibility goes silent is diagnosable.
        static std::atomic<bool> seen = false;
        if (!seen.exchange(true)) {
            Wh_Log(L"Start visibility events active");
        }
        try {
            OnStartMenuVisibility(currentVisibleState != FALSE);
        } catch (...) {
        }
        g_sinkCallbacks--;
        return S_OK;
    }

   private:
    LONG m_refCount = 1;
};

DWORD WINAPI HotkeyThreadProc(LPVOID param) {
    // Create and announce the queue before anything slow: WM_QUIT must land.
    MSG queuePrimer;
    PeekMessageW(&queuePrimer, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_hotkeyThreadReady);

    // A raw thread entry: an escaping exception would terminate explorer.
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (winrt::hresult_error const&) {
        Wh_Log(L"init_apartment failed, hotkey thread not running");
        return 0;
    }

    ULONG_PTR packed = (ULONG_PTR)param;
    UINT modifiers = (UINT)(packed >> 16);
    UINT vk = (UINT)(packed & 0xFFFF);

    bool hotkeyRegistered =
        vk != 0 && RegisterHotKey(nullptr, 1, modifiers | MOD_NOREPEAT, vk);
    if (vk != 0 && !hotkeyRegistered) {
        Wh_Log(L"RegisterHotKey failed, error %u", GetLastError());
    }

    winrt::com_ptr<IAppVisibility> appVisibility;
    DWORD adviseCookie = 0;
    StartVisibilitySink* sink = nullptr;
    if (g_settings.revealOnWinStart) {
        if (SUCCEEDED(CoCreateInstance(__uuidof(AppVisibility), nullptr,
                                       CLSCTX_ALL,
                                       IID_PPV_ARGS(appVisibility.put())))) {
            sink = new StartVisibilitySink();
            if (FAILED(appVisibility->Advise(sink, &adviseCookie))) {
                adviseCookie = 0;
                Wh_Log(L"IAppVisibility::Advise failed");
            }
        } else {
            Wh_Log(L"AppVisibility unavailable, start menu reveal inactive");
        }
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_HOTKEY && msg.wParam == 1) {
            ToggleCollapse();
        }
    }

    if (appVisibility && adviseCookie) {
        appVisibility->Unadvise(adviseCookie);
    }
    // A callback that slipped past Unadvise may still be running.
    while (g_sinkCallbacks.load() > 0) {
        Sleep(1);
    }
    if (sink) {
        sink->Release();
    }
    appVisibility = nullptr;
    if (hotkeyRegistered) {
        UnregisterHotKey(nullptr, 1);
    }

    winrt::uninit_apartment();
    return 0;
}

void StartHotkeyThread() {
    // try_lock, never block: this runs from RegisterFrame, i.e. inside a
    // taskbar layout pass, and a settings save holds this mutex across an
    // unbounded join. Opportunistic — the next registration retries.
    std::unique_lock<std::mutex> guard(g_hotkeyThreadMutex, std::try_to_lock);
    if (!guard.owns_lock()) {
        return;
    }
    // The unloading check closes the race with StopHotkeyThread: a start
    // that lost this lock to unload must not spawn into a dying image.
    if (g_hotkeyThread || g_unloading) {
        return;
    }

    auto spec = WindhawkUtils::StringSetting::make(L"Hotkey");
    UINT modifiers = 0;
    UINT vk = 0;
    bool valid = ParseHotkey(spec.get(), &modifiers, &vk);

    if (!valid) {
        if (*spec.get()) {
            Wh_Log(L"Hotkey spec not understood, hotkey disabled");
        }
        modifiers = 0;
        vk = 0;
    }
    if (!valid && !g_settings.revealOnWinStart) {
        return;
    }

    g_hotkeyThreadReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hotkeyThreadReady) {
        return;
    }

    ULONG_PTR packed = ((ULONG_PTR)modifiers << 16) | vk;
    g_hotkeyThread = CreateThread(nullptr, 0, HotkeyThreadProc, (LPVOID)packed,
                                  0, &g_hotkeyThreadId);
    if (!g_hotkeyThread) {
        CloseHandle(g_hotkeyThreadReady);
        g_hotkeyThreadReady = nullptr;
    }
}

// Unbounded on purpose: a surviving thread would resume in a freed image.
void StopHotkeyThread() {
    std::lock_guard<std::mutex> guard(g_hotkeyThreadMutex);
    if (!g_hotkeyThread) {
        return;
    }

    WaitForSingleObject(g_hotkeyThreadReady, INFINITE);
    PostThreadMessageW(g_hotkeyThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hotkeyThread, INFINITE);

    CloseHandle(g_hotkeyThread);
    CloseHandle(g_hotkeyThreadReady);
    g_hotkeyThread = nullptr;
    g_hotkeyThreadReady = nullptr;
    g_hotkeyThreadId = 0;
}

// --- TASKBAR UI THREADS ---

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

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

    HHOOK hook = SetWindowsHookExW(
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
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);
    return true;
}

// Do not call holding g_framesMutex: blocks on each target thread.
void RunOnAllTaskbarThreads(RunFromWindowThreadProc_t proc, PVOID param) {
    std::vector<HWND> windows;
    std::vector<DWORD> threadIds;

    auto consider = [&](HWND hWnd) {
        DWORD processId = 0;
        DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
        if (!threadId || processId != GetCurrentProcessId()) {
            return;
        }
        for (DWORD seen : threadIds) {
            if (seen == threadId) {
                return;
            }
        }
        threadIds.push_back(threadId);
        windows.push_back(hWnd);
    };

    // Iterated: the first Shell_TrayWnd can belong to another process.
    HWND hPrimary = nullptr;
    while ((hPrimary =
                FindWindowExW(nullptr, hPrimary, L"Shell_TrayWnd", nullptr))) {
        consider(hPrimary);
    }
    HWND hSecondary = nullptr;
    while ((hSecondary = FindWindowExW(nullptr, hSecondary,
                                       L"Shell_SecondaryTrayWnd", nullptr))) {
        consider(hSecondary);
    }

    for (HWND hWnd : windows) {
        RunFromWindowThread(hWnd, proc, param);
    }
}

// Kicks TrayUI::_HandleSettingChange down its DPI path (the taskbar-icon-size
// pattern). Not a reliable wake: the recompute re-measures the XAML frame
// only when the frame size changes, and not at all on a vertical taskbar, so
// a taskbar idle since before the mod loaded can stay undiscovered until its
// first pointer or button event. The resize below is the wake that holds.
//
// A layout Windows cannot skip: the XAML island follows its host window's
// size, so one pixel off re-measures the frame and fires the hooked
// MeasureOverride. The restore waits for that pass: two resizes in one tick
// cancel out and nothing is measured. Never called on a taskbar thread.
void ResizeNudge(HWND hTaskbarWnd) {
    const UINT flags =
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
    int hosts = 0;
    HWND hHost = nullptr;
    while (
        (hHost = FindWindowExW(
             hTaskbarWnd, hHost,
             L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr))) {
        RECT rect{};
        if (!GetWindowRect(hHost, &rect)) {
            continue;
        }
        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;
        if (width < 2 || height < 2) {
            continue;
        }
        hosts++;
        auto frameCount = [] {
            std::lock_guard<std::mutex> guard(g_framesMutex);
            return g_frames->size();
        };
        size_t before = frameCount();
        if (!SetWindowPos(hHost, nullptr, 0, 0, width, height - 1, flags)) {
            continue;
        }
        for (int i = 0; i < 20 && frameCount() == before; i++) {
            Sleep(20);
        }
        // Explorer can resize the host during the wait, and that size must
        // stay. An unchanged height is the async shrink still on its way.
        RECT now{};
        if (GetWindowRect(hHost, &now) && now.right - now.left == width &&
            (now.bottom - now.top == height ||
             now.bottom - now.top == height - 1)) {
            SetWindowPos(hHost, nullptr, 0, 0, width, height, flags);
        }
        Wh_Log(L"Wake nudge: %dx%d host, frames %d -> %d", width, height,
               (int)before, (int)frameCount());
    }
    if (!hosts) {
        Wh_Log(L"Wake nudge: no XAML host window under the taskbar");
    }
}

void NudgeTaskbarsForDiscovery() {
    for (PCWSTR className : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND hWnd = nullptr;
        while ((hWnd = FindWindowExW(nullptr, hWnd, className, nullptr))) {
            DWORD processId = 0;
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId()) {
                SendMessageTimeoutW(hWnd, WM_SETTINGCHANGE,
                                    SPI_SETLOGICALDPIOVERRIDE, 0,
                                    SMTO_ABORTIFHUNG, 1000, nullptr);
                ResizeNudge(hWnd);
            }
        }
    }
}

void CleanupOnThisThread() {
    DWORD threadId = GetCurrentThreadId();
    std::vector<FrameContext> mine;

    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto it = g_frames->begin(); it != g_frames->end();) {
            if (it->second.threadId == threadId) {
                mine.push_back(std::move(it->second));
                it = g_frames->erase(it);
            } else {
                ++it;
            }
        }
    }

    // Outside the lock: XAML teardown can re-enter hooks that take it. The
    // contexts die here, on their owning thread. Runs inside a CALLWNDPROC
    // hook or dispatcher lambda; an escaping throw is fatal or hangs unload.
    for (auto& ctx : mine) {
        try {
            if (ctx.timer) {
                ctx.timer.Stop();
                ctx.timer.Tick(ctx.tickToken);
            }
            RestoreFrame(ctx);
        } catch (winrt::hresult_error const&) {
        }
    }
}

// --- LIFETIME ---

void LoadSettings() {
    g_settings.revealOnWinStart = Wh_GetIntSetting(L"RevealOnWinStart") != 0;

    auto trigger = WindhawkUtils::StringSetting::make(L"RevealTrigger");
    g_settings.revealTrigger = RevealTrigger::Click;
    if (wcscmp(trigger.get(), L"hover") == 0) {
        g_settings.revealTrigger = RevealTrigger::Hover;
    } else if (wcscmp(trigger.get(), L"rest") == 0) {
        g_settings.revealTrigger = RevealTrigger::Rest;
    } else if (wcscmp(trigger.get(), L"hotkey") == 0 ||
               // Saved by 1.1.0 and older.
               wcscmp(trigger.get(), L"never") == 0) {
        g_settings.revealTrigger = RevealTrigger::Hotkey;
    }

    g_settings.restSpeedPxPerSec =
        std::clamp(Wh_GetIntSetting(L"RestSpeedPxPerSec"), 10, 10000);

    g_settings.revealDelayMs =
        std::clamp(Wh_GetIntSetting(L"RevealDelayMs"), 0, 5000);
    g_settings.elementPaddingPx =
        std::clamp(Wh_GetIntSetting(L"ElementPaddingPx"), 0, 200);
    g_settings.hoverGraceMs =
        std::clamp(Wh_GetIntSetting(L"HoverGraceMs"), 0, 5000);

    g_settings.animationDurationMs =
        std::clamp(Wh_GetIntSetting(L"AnimationDurationMs"), 0, 5000);
    g_settings.snappinessPct =
        std::clamp(Wh_GetIntSetting(L"SnappinessPct"), 0, 100);
    g_settings.fadeNotRunning = Wh_GetIntSetting(L"FadeNotRunning") != 0;

    g_settings.dimNotRunning = Wh_GetIntSetting(L"DimNotRunning") != 0;
    g_settings.dimAmountPct =
        std::clamp(Wh_GetIntSetting(L"DimAmountPct"), 0, 100);
    g_settings.narrowOverflow = Wh_GetIntSetting(L"NarrowOverflow") != 0;

    auto mode = WindhawkUtils::StringSetting::make(L"AnimationMode");
    g_settings.animationMode = wcscmp(mode.get(), L"slide") == 0
                                   ? AnimationMode::Slide
                                   : AnimationMode::None;

    auto curve = WindhawkUtils::StringSetting::make(L"AnimationCurve");
    g_settings.animationCurve = CurveId::Sine;
    if (wcscmp(curve.get(), L"cubic") == 0) {
        g_settings.animationCurve = CurveId::Cubic;
    } else if (wcscmp(curve.get(), L"circ") == 0) {
        g_settings.animationCurve = CurveId::Circ;
    }

    g_startOpen = false;
    g_emptyHoverSinceTick = 0;
    g_lastPointerQualified = false;
}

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
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerPressed(void *))"},
            &TaskbarFrame_OnPointerPressed_Original,
            TaskbarFrame_OnPointerPressed_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
            &TaskbarFrame_OnPointerExited_Original,
            TaskbarFrame_OnPointerExited_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsRunning(bool *))"},
            &TaskListButton_get_IsRunning_Original,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsMostRecentlyUsed(bool *))"},
            &TaskListButton_get_IsMostRecentlyUsed,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_IsMostRecentlyUsed(bool))"},
            &TaskListButton_put_IsMostRecentlyUsed,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_HasLabel(bool *))"},
            &TaskListButton_get_HasLabel,
            nullptr,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::StartTaskListButtonEntranceAnimation(struct winrt::Taskbar::TaskListButton const &,unsigned int,class std::chrono::duration<__int64,struct std::ratio<1,10000000> >,double))"},
            &TaskbarFrame_StartTaskListButtonEntranceAnimation_Original,
            TaskbarFrame_StartTaskListButtonEntranceAnimation_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::StartEntranceAnimation(double,class std::chrono::duration<__int64,struct std::ratio<1,10000000> >))"},
            &TaskListButton_StartEntranceAnimation_Original,
            nullptr,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::PlayGlommingAnimation(void))"},
            &TaskListButton_PlayGlommingAnimation_Original,
            TaskListButton_PlayGlommingAnimation_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OnClearing(void))"},
            &TaskListButton_OnClearing_Original,
            TaskListButton_OnClearing_Hook,
            true,
        },
        {
            {LR"(protected: struct std::pair<float,bool> __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::UpdateOverflow(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,float))"},
            &OverflowFit_UpdateOverflow_Original,
            OverflowFit_UpdateOverflow_Hook,
            true,
        },
        {
            {LR"(protected: bool __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::CanItemMoveToOverflow(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,struct winrt::Taskbar::ITaskbarItemViewModel const &))"},
            &OverflowFit_CanMove_Original,
            OverflowFit_CanMove_Hook,
            true,
        },
        {
            {LR"(protected: float __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::GetElementMinExtent(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,unsigned int))"},
            &OverflowFit_MinExtent_Original,
            OverflowFit_MinExtent_Hook,
            true,
        },
        {
            {LR"(protected: void __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::CalculateInitialMruState(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::UpdateOverflowState &))"},
            &OverflowFit_SetAside_Original,
            OverflowFit_SetAside_Hook,
            true,
        },
        {
            {LR"(protected: float __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::CalculateEstimatedGroupTotalMinExtent(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,unsigned int))"},
            &OverflowFit_EstimatedGroup_Original,
            OverflowFit_EstimatedGroup_Hook,
            true,
        },
        {
            {LR"(protected: float __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::CalculateEstimatedElementMinExtent(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,unsigned int))"},
            &OverflowFit_EstimatedElement_Original,
            OverflowFit_EstimatedElement_Hook,
            true,
        },
        {
            {LR"(protected: float __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::CollapseTaskbarItems(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,float,float))"},
            &OverflowFit_Collapse_Original,
            OverflowFit_Collapse_Hook,
            true,
        },
        {
            {LR"(protected: float __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::ExpandTaskbarItems(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,float,float))"},
            &OverflowFit_Expand_Original,
            OverflowFit_Expand_Hook,
            true,
        },
        {
            {LR"(protected: void __cdecl winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::SetIsMostRecentlyUsedForGroup(struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutBase<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayoutXamlTraits>::LayoutContext &,unsigned int,bool))"},
            &SetIsMostRecentlyUsedForGroup_Original,
            SetIsMostRecentlyUsedForGroup_Hook,
            true,
        },
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::SetDynamicIconSize(double))"},
            &TaskbarConfiguration_SetDynamicIconSize_Original,
            TaskbarConfiguration_SetDynamicIconSize_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListGroupViewModel::IsMostRecentlyUsed(bool))"},
            &TaskListGroupViewModel_IsMostRecentlyUsed_Original,
            TaskListGroupViewModel_IsMostRecentlyUsed_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListWindowViewModel::IsMostRecentlyUsed(bool))"},
            &TaskListWindowViewModel_IsMostRecentlyUsed_Original,
            TaskListWindowViewModel_IsMostRecentlyUsed_Hook,
            true,
        },
        {
            {LR"(private: bool __cdecl winrt::Taskbar::implementation::OverflowFlyoutLayout::ShouldIncludeElement(struct winrt::Windows::UI::Xaml::UIElement const &))"},
            &OverflowFlyoutLayout_ShouldIncludeElement_Original,
            OverflowFlyoutLayout_ShouldIncludeElement_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed, mod will not load");
        return false;
    }

    Wh_Log(
        L"HookSymbols ok (OnPointerMoved=%d OnPointerPressed=%d "
        L"OnPointerExited=%d MeasureOverride=%d)",
        (int)(TaskbarFrame_OnPointerMoved_Original != nullptr),
        (int)(TaskbarFrame_OnPointerPressed_Original != nullptr),
        (int)(TaskbarFrame_OnPointerExited_Original != nullptr),
        (int)(TaskbarFrame_MeasureOverride_Original != nullptr));
    Wh_Log(
        L"Entrance hooks: buttonEntrance=%d clearing=%d slideIn=%d regroup=%d",
        (int)(TaskbarFrame_StartTaskListButtonEntranceAnimation_Original !=
              nullptr),
        (int)(TaskListButton_OnClearing_Original != nullptr),
        (int)(TaskListButton_StartEntranceAnimation_Original != nullptr),
        (int)(TaskListButton_PlayGlommingAnimation_Original != nullptr));
    Wh_Log(
        L"Overflow fit hooks: pass=%d items=%d extent=%d setAside=%d "
        L"estimate=%d promoted=%d collapse=%d sum=%d",
        (int)(OverflowFit_UpdateOverflow_Original != nullptr),
        (int)(OverflowFit_CanMove_Original != nullptr),
        (int)(OverflowFit_MinExtent_Original != nullptr),
        (int)(OverflowFit_SetAside_Original != nullptr),
        (int)(OverflowFit_EstimatedGroup_Original != nullptr),
        (int)(OverflowFit_EstimatedElement_Original != nullptr),
        (int)(OverflowFit_Collapse_Original != nullptr),
        (int)(OverflowFit_Expand_Original != nullptr));
    if (!TaskbarFrame_OnPointerPressed_Original) {
        Wh_Log(L"OnPointerPressed hook missing, click reveal will not work");
    }
    if (!TaskbarConfiguration_SetDynamicIconSize_Original) {
        Wh_Log(L"SetDynamicIconSize hook missing");
    }
    if (!OverflowFlyoutLayout_ShouldIncludeElement_Original) {
        Wh_Log(
            L"ShouldIncludeElement hook missing, the chevron's list can "
            L"miss an app");
    }
    if (!TaskListGroupViewModel_IsMostRecentlyUsed_Original ||
        !TaskListWindowViewModel_IsMostRecentlyUsed_Original) {
        Wh_Log(L"View model promotion hooks missing (group=%d window=%d)",
               (int)(TaskListGroupViewModel_IsMostRecentlyUsed_Original !=
                     nullptr),
               (int)(TaskListWindowViewModel_IsMostRecentlyUsed_Original !=
                     nullptr));
    }
    if (!SetIsMostRecentlyUsedForGroup_Original) {
        Wh_Log(
            L"SetIsMostRecentlyUsedForGroup hook missing, narrow "
            L"overflow will not work");
    }
    return true;
}

// Catches a Taskbar.View.dll that loads after this mod does.
using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module) {
        return module;
    }

    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        // The hotkey thread is not started here: this runs under the loader
        // lock, and a new thread blocks on it. RegisterFrame starts it.
        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    LoadSettings();

    int saved = Wh_GetIntValue(L"RevealedState", 0);
    g_lastSavedRevealed = saved;
    if ((saved || Wh_GetIntSetting(L"StartRevealed")) &&
        !IsHoverLike(g_settings.revealTrigger)) {
        g_reveal = RevealState::Revealed;
    }
    PersistRevealState();

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
        // Only the shell explorer loads Taskbar.View.dll; other instances
        // must not grab the hotkey or the Start watcher.
        StartHotkeyThread();
    } else {
        HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
        if (!kernelBaseModule) {
            Wh_Log(L"kernelbase.dll not found");
            return FALSE;
        }
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        if (!pKernelBaseLoadLibraryExW) {
            Wh_Log(L"LoadLibraryExW not found in kernelbase.dll");
            return FALSE;
        }
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_taskbarViewDllLoaded) {
        // Retry for a load that raced the LoadLibraryExW hook going live.
        HMODULE taskbarViewModule = GetTaskbarViewModuleHandle();
        if (taskbarViewModule && !g_taskbarViewDllLoaded.exchange(true)) {
            if (HookTaskbarViewDllSymbols(taskbarViewModule)) {
                Wh_ApplyHookOperations();
                StartHotkeyThread();
            }
        }
    }

    // An already-idle taskbar fires no hook on its own.
    if (g_taskbarViewDllLoaded) {
        NudgeTaskbarsForDiscovery();
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");

    StopHotkeyThread();
    LoadSettings();
    if (IsHoverLike(g_settings.revealTrigger)) {
        RevealState expected = RevealState::Revealed;
        g_reveal.compare_exchange_strong(expected, RevealState::HoverRevealed);
    }

    if (g_taskbarViewDllLoaded) {
        StartHotkeyThread();
    }

    g_instantApplyGen++;
    // The timers are stopped while idle, so the new settings must be pushed.
    WakeAllFramesAsync();

    bool anyFrames;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        anyFrames = !g_frames->empty();
    }
    if (!anyFrames && g_taskbarViewDllLoaded) {
        NudgeTaskbarsForDiscovery();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Uninit");

    g_unloading = true;
    StopHotkeyThread();

    RunOnAllTaskbarThreads([](PVOID) { CleanupOnThisThread(); }, nullptr);

    // Second sweep: every timer must stop on its own thread.
    std::vector<DWORD> leftoverThreads;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, ctx] : *g_frames) {
            leftoverThreads.push_back(ctx.threadId);
        }
    }
    for (DWORD threadId : leftoverThreads) {
        HWND hAny = nullptr;
        EnumThreadWindows(
            threadId,
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                *(HWND*)lParam = hWnd;
                return FALSE;
            },
            (LPARAM)&hAny);
        if (hAny) {
            RunFromWindowThread(
                hAny, [](PVOID) { CleanupOnThisThread(); }, nullptr);
        }
    }

    // Last resort: the context's dispatcher cleans up on its own thread.
    std::vector<std::pair<winrt::Windows::UI::Core::CoreDispatcher, DWORD>>
        stragglers;
    {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        for (auto& [key, ctx] : *g_frames) {
            if (ctx.dispatcher) {
                stragglers.emplace_back(ctx.dispatcher, ctx.threadId);
            }
        }
    }

    // No handle reads as dead: nothing on that thread can ever run mod code.
    auto frameThread = [](DWORD threadId) -> HANDLE {
        std::lock_guard<std::mutex> guard(g_framesMutex);
        auto it = g_frameThreads.find(threadId);
        return it == g_frameThreads.end() ? nullptr : it->second;
    };

    for (auto& [dispatcher, threadId] : stragglers) {
        HANDLE hThread = frameThread(threadId);
        if (!hThread || WaitForSingleObject(hThread, 0) == WAIT_OBJECT_0) {
            continue;
        }
        HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!done) {
            continue;
        }
        bool queued = false;
        {
            // Signalled on delegate DESTRUCTION, even if dropped uninvoked.
            auto signal = std::shared_ptr<void>(
                nullptr, [done](void*) { SetEvent(done); });
            // Bounded retry: a transient failure gets more chances, but a
            // dispatcher that is permanently shut down must not spin here.
            // Its thread cannot run timer ticks either, so giving up is safe.
            for (int attempt = 0; attempt < 5 && !queued; attempt++) {
                if (attempt &&
                    WaitForSingleObject(hThread, 10) == WAIT_OBJECT_0) {
                    break;
                }
                try {
                    dispatcher.RunAsync(
                        winrt::Windows::UI::Core::CoreDispatcherPriority::High,
                        [signal]() {
                            try {
                                CleanupOnThisThread();
                            } catch (...) {
                            }
                        });
                    queued = true;
                } catch (winrt::hresult_error const&) {
                }
            }
            if (!queued) {
                Wh_Log(L"Straggler cleanup could not be queued");
            }
        }
        if (queued) {
            // Unbounded: giving up lets the lambda run in a freed image. On
            // thread death the event is deliberately leaked (delegate owns it).
            HANDLE waits[2] = {done, hThread};
            if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) ==
                WAIT_OBJECT_0) {
                CloseHandle(done);
            }
        } else {
            CloseHandle(done);
        }
    }

    // Unbounded while any thread still owing a wake is alive: a dropped wake
    // still counts down, and a dead thread's wakes can never run mod code.
    for (;;) {
        std::vector<DWORD> owing;
        {
            std::lock_guard<std::mutex> guard(g_wakesMutex);
            for (auto& [threadId, count] : g_pendingWakes) {
                if (count > 0) {
                    owing.push_back(threadId);
                }
            }
        }
        bool anyAlive = false;
        for (DWORD threadId : owing) {
            HANDLE hThread = frameThread(threadId);
            if (hThread && WaitForSingleObject(hThread, 0) == WAIT_TIMEOUT) {
                anyAlive = true;
                break;
            }
        }
        if (!anyAlive) {
            break;
        }
        Sleep(10);
    }

    // Leftovers stay referenced (safer than a wrong-thread release). Not
    // reset() here: hooks still run unlocked g_unloading checks.
    std::lock_guard<std::mutex> guard(g_framesMutex);
    if (!g_frames->empty()) {
        Wh_Log(L"%u taskbar contexts could not be cleaned up",
               (unsigned)g_frames->size());
    }
    for (auto& [threadId, hThread] : g_frameThreads) {
        CloseHandle(hThread);
    }
    g_frameThreads.clear();
}

// Hooks are gone, so an empty map can be released here; a non-empty one would
// release XAML from the wrong thread.
void Wh_ModUninit() {
    std::lock_guard<std::mutex> guard(g_framesMutex);
    if (g_frames->empty()) {
        g_frames.reset();
    }
}
