// ==WindhawkMod==
// @id              fences-smooth-page-swipe
// @name            Fences Smooth Page Swipe
// @description     Makes Stardock Fences 7 desktop page swipes smooth: frames timed to the monitor refresh, fences glide instead of repainting every step
// @version         1.0
// @author          Helgi
// @github          https://github.com/Veskomenas
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fences Smooth Page Swipe

Makes desktop page swipes in
[Stardock Fences 7](https://www.stardock.com/products/fences/) smooth,
especially on high refresh rate monitors.

Fences draws the swipe animation with GDI on the CPU, and a few details of how
it does that make it stutter:

- **Dragging:** on every frame Fences moves each fence window, makes it repaint
  right away and waits for it (about 13 ms per fence). With a few fences on the
  page, dragging runs at about 15 fps.
- **Slide after letting go:** a separate thread animates the slide, but every
  step still repaints every fence, so the fences fall behind the sliding page.
- **Timing:** the animation uses a 10 ms timer that is not in step with the
  monitor, so frames stay on screen for uneven times.
- **Frame clear:** every frame copies the background pixel by pixel in a slow
  loop.

What the mod changes:

- While the page moves, fences change position without repainting (their
  content stays the same) and repaint once when the page stops.
- Animation frames are timed to the monitor refresh. When frames are fast
  enough, the slide runs one step per refresh and still takes as long as it
  does without the mod (on a high refresh rate monitor that means more,
  smaller steps).
- Mouse moves are ignored while the page slides, so a flick does not hold up
  the fences.
- The frame clear is a single memory copy.

On a 165 Hz monitor a drag frame went from about 60 ms to about 7 ms, and the
slide runs at the full refresh rate.

## Compatibility

- Made for and tested with Fences 7.0.0.9 on Windows 11 (64-bit).
- The mod finds the code it changes with byte patterns and checks it before
  changing anything. If a Fences update changes that code, the affected part of
  the mod turns itself off and Fences works as it does without the mod. The
  mod's log shows what was found.
- With monitors of different refresh rates, the animation is timed to the main
  display.
- Fences 5 and 6 are not supported.

This mod is not affiliated with Stardock.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- smoothDrag: true
  $name: Smooth dragging
  $description: >-
    While you drag a page, fences move without forced repaints and frames are
    timed to the monitor refresh
- smoothSlide: true
  $name: Smooth slide
  $description: >-
    After you let go, fences glide with the page and repaint once at the end,
    the slide is timed to the monitor refresh, and mouse moves are ignored
    until it ends
- refreshesPerStep: 0
  $name: Refreshes per slide step
  $description: >-
    0 = automatic: one step per refresh while frames are fast enough,
    otherwise Fences' own steps. 1 = always one step per refresh. 2 to 8 =
    that many refreshes per step, with Fences' own steps.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>

#include <algorithm>
#include <atomic>

// Originals of the hooked functions and the resume addresses of the code
// patches. Outside the namespace: the assembly below refers to them by name.
extern "C" {
decltype(&Sleep) g_fsvOrigSleep;
decltype(&GetDC) g_fsvOrigGetDC;
decltype(&UpdateWindow) g_fsvOrigUpdateWindow;
decltype(&RedrawWindow) g_fsvOrigRedrawWindow;
decltype(&GetWindowRect) g_fsvOrigGetWindowRect;
decltype(&EqualRect) g_fsvOrigEqualRect;
decltype(&PostMessageW) g_fsvOrigPostMessageW;
decltype(&SendMessageW) g_fsvOrigSendMessageW;
decltype(&SendMessageTimeoutW) g_fsvOrigSendMessageTimeoutW;
decltype(&DispatchMessageW) g_fsvOrigDispatchMessageW;
decltype(&LoadLibraryExW) g_fsvOrigLoadLibraryExW;
void* g_fsvCopyResume;
void* g_fsvReleaseResume;
}

namespace {

// ---------------------------------------------------------------------------
// Fences internals.
//
// Fences 7 runs inside explorer.exe (DesktopDock64.dll). A page swipe is drawn
// by one frame function: GetDC, clear the frame buffer, draw the pages and
// fences, move every fence window (message 0x60A, wParam 1), notify (0x745).
//
// - Drag: frames run on the desktop thread, one per mouse move. Fence moves
//   are sent with SendMessageTimeoutW; the fence handler moves the window,
//   then forces a repaint with RedrawWindow + UpdateWindow.
// - Release: a worker thread animates the slide: N steps, Sleep(10 - elapsed)
//   between them. Fence moves are posted to the desktop thread, whose handler
//   repaints every fence on every step, slower than the slide itself.
// ---------------------------------------------------------------------------

constexpr UINT kMsgFenceMove = 0x60A;  // also in FsvSendMessageTimeoutWThunk
constexpr UINT kMsgFrameDone = 0x745;
// RedrawWindow flags of the fence handler.
constexpr UINT kFenceRedrawFlags = RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN;

// Byte patterns ("??" = any byte: addresses and stack offsets that move
// between builds). Each must match exactly once.

// Frame function: end pointers of the clean background and of the frame
// buffer (width * height * 4 bytes past their start), then the loop that
// copies one into the other pixel by pixel, back to front.
constexpr char kPatFrameClear[] =
    "8B 05 ?? ?? ?? ?? 0F AF 05 ?? ?? ?? ?? 48 98 48 8B 0D ?? ?? ?? ?? "
    "48 8D 04 81 48 89 84 24 ?? ?? ?? ?? "
    "8B 05 ?? ?? ?? ?? 0F AF 05 ?? ?? ?? ?? 48 98 48 8B 0D ?? ?? ?? ?? "
    "48 8D 04 81 48 89 84 24 ?? ?? ?? ?? "
    "C7 84 24 ?? ?? ?? ?? 00 00 00 00 EB 10 8B 84 24 ?? ?? ?? ?? FF C0 "
    "89 84 24 ?? ?? ?? ?? 8B 05 ?? ?? ?? ?? 39 84 24 ?? ?? ?? ?? 7D 6F "
    "C7 84 24 ?? ?? ?? ?? 00 00 00 00 EB 10 8B 84 24 ?? ?? ?? ?? FF C0 "
    "89 84 24 ?? ?? ?? ?? 8B 05 ?? ?? ?? ?? 39 84 24 ?? ?? ?? ?? 7D 3E "
    "48 8B 84 24 ?? ?? ?? ?? 48 83 E8 04 48 89 84 24 ?? ?? ?? ?? "
    "48 8B 84 24 ?? ?? ?? ?? 48 83 E8 04 48 89 84 24 ?? ?? ?? ?? "
    "48 8B 84 24 ?? ?? ?? ?? 48 8B 8C 24 ?? ?? ?? ?? 8B 09 89 08 EB A3 "
    "E9 72 FF FF FF";
constexpr size_t kFrameWidth1 = 0x02;   // disp32 of [width], next at +4
constexpr size_t kFrameHeight1 = 0x09;  // disp32 of [height]
constexpr size_t kFrameBgBits = 0x12;   // disp32 of [background bits]
constexpr size_t kFrameWidth2 = 0x24;
constexpr size_t kFrameHeight2 = 0x2B;
constexpr size_t kFrameDrawBits = 0x34;       // disp32 of [frame bits]
constexpr size_t kClearLoop = 0x44;           // the copy loop
constexpr size_t kClearHeight = 0x44 + 0x1F;  // disp32 of [height] in the loop
constexpr size_t kClearWidth = 0x44 + 0x4B;   // disp32 of [width] in the loop
constexpr size_t kClearResume = 0x44 + 0x9B;  // first instruction after it
// Stack slots, as disp32 of [rsp+disp32]: where the end pointers of the
// background and of the frame buffer are stored, and where the loop loads its
// destination and source pointers from.
constexpr size_t kFrameBgEnd = 0x1E;
constexpr size_t kFrameDrawEnd = 0x40;
constexpr size_t kClearDst = 0x44 + 0x84;
constexpr size_t kClearSrc = 0x44 + 0x8C;

// End of the frame function: if dragging, SendMessageW(notifier, 0x745).
constexpr char kPatDragNotify[] =
    "0F B6 05 ?? ?? ?? ?? 85 C0 74 ?? 48 8B 05 ?? ?? ?? ?? "
    "0F B6 80 ?? ?? ?? ?? 85 C0 75 ?? 45 33 C9 45 33 C0 BA 45 07 00 00 "
    "48 8B 05 ?? ?? ?? ?? 48 8B 88 ?? ?? ?? ?? FF 15 ?? ?? ?? ??";
constexpr size_t kDragFlag = 3;       // disp32 of the "dragging" byte
constexpr size_t kDragSendCall = 54;  // call [SendMessageW]

// Release slide: start of the step loop. N at [rsp+78h], step i at
// [rsp+88h]; FsvReleaseTramp relies on both offsets.
constexpr char kPatReleaseInit[] =
    "E8 ?? ?? ?? ?? 0F B6 C0 85 C0 74 0D 8B 44 24 78 99 2B C2 D1 F8 "
    "89 44 24 78 C7 84 24 88 00 00 00 01 00 00 00 EB 10 "
    "8B 84 24 88 00 00 00 FF C0 89 84 24 88 00 00 00 "
    "8B 44 24 78 39 84 24 88 00 00 00 0F 8F ?? ?? ?? ??";
// "mov dword [rsp+88h], 1; jmp cond". Only the je at +0x0A jumps here (to the
// first byte), and the loop's back-edge goes past it.
constexpr size_t kReleaseInit = 25;
constexpr size_t kReleaseResume = 54;  // the loop condition

// Release slide: Sleep(10 - elapsed) between steps.
constexpr char kPatReleaseSleep[] =
    "B8 0A 00 00 00 2B 84 24 ?? ?? ?? ?? 8B C8 FF 15 ?? ?? ?? ??";
constexpr size_t kSleepCall = 14;

// Fence move handler: RedrawWindow(fence, 0, 0, 0x85), UpdateWindow(fence).
constexpr char kPatHandlerRepaint[] =
    "41 B9 85 00 00 00 45 33 C0 33 D2 48 8B 84 24 ?? ?? ?? ?? "
    "48 8B 88 ?? ?? ?? ?? FF 15 ?? ?? ?? ?? 90 "
    "48 8B 84 24 ?? ?? ?? ?? 48 8B 88 ?? ?? ?? ?? FF 15 ?? ?? ?? ??";
constexpr size_t kHandlerRedrawCall = 26;
constexpr size_t kHandlerUpdCall = 48;

struct Layout {
    // Required.
    void** sleepSlot;     // DesktopDock64's IAT slot of Sleep
    BYTE* sleepRet;       // return address of the release step's Sleep
    BYTE* frameGetDcRet;  // return address of the frame's GetDC
    BYTE* dragging;       // byte, 1 while a mouse drag runs
    // Fast frame clear (optional).
    BYTE* clearLoop;
    BYTE* clearResume;
    BYTE** bgBits;
    BYTE** drawBits;
    int* width;
    int* height;
    // One step per refresh (optional).
    BYTE* relInit;
    BYTE* relResume;
    // Fence repaints held back during the slide (optional).
    BYTE* handlerGwrRet;     // first GetWindowRect: the handler starts
    BYTE* handlerRedrawRet;  // RedrawWindow(fence, 0x85)
    BYTE* handlerUpdRet;     // UpdateWindow(fence)
    BYTE* handlerEndRet;     // EqualRect after the move: the move is done
};

Layout g_layout;
HMODULE g_dd = nullptr;
BYTE* g_ddBase = nullptr;
SRWLOCK g_patchLock = SRWLOCK_INIT;
std::atomic<bool> g_unloading{false};

// Threads inside the mod's own code (hooks that do work, code patch stubs),
// so unloading can wait for them.
std::atomic<int> g_inFlight{0};
struct InFlight {
    InFlight() { g_inFlight++; }
    ~InFlight() { g_inFlight--; }
};

// Settings.
std::atomic<bool> g_smoothDrag{true};
std::atomic<bool> g_smoothSlide{true};
std::atomic<int> g_refreshesPerStep{0};

// Modes in effect, taken from the settings when a drag or slide starts.
constexpr DWORD kDragSkipUpdate = 0x1;  // no forced fence repaint per frame
constexpr DWORD kDragPace = 0x2;        // drag frames on the refresh grid
constexpr DWORD kRelSkipPaint = 0x1;    // no fence repaints during the slide
constexpr DWORD kRelPace = 0x2;         // slide steps on the refresh grid
constexpr DWORD kRelAutoFast = 0x4;     // auto: one step per refresh
constexpr DWORD kRelDeferDrag = 0x8;    // hold fence repaints during the drag
constexpr DWORD kRelDropMouse = 0x10;   // ignore mouse moves during the slide
std::atomic<DWORD> g_dragMode{0};
std::atomic<DWORD> g_relMode{0};

void LoadSettings() {
    g_smoothDrag = Wh_GetIntSetting(L"smoothDrag") != 0;
    g_smoothSlide = Wh_GetIntSetting(L"smoothSlide") != 0;
    g_refreshesPerStep =
        std::clamp(Wh_GetIntSetting(L"refreshesPerStep"), 0, 8);
}

void ReadModes() {
    const bool drag = g_smoothDrag.load();
    const bool slide = g_smoothSlide.load();
    g_dragMode = drag ? kDragSkipUpdate | kDragPace : 0;
    g_relMode = slide ? kRelSkipPaint | kRelPace | kRelAutoFast |
                            kRelDropMouse | (drag ? kRelDeferDrag : 0)
                      : 0;
}

// ---------------------------------------------------------------------------
// Timing.
// ---------------------------------------------------------------------------

LARGE_INTEGER g_freq;
std::atomic<double> g_periodMs{6.06};

LONGLONG Qpc() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return t.QuadPart;
}

double ToMs(LONGLONG qpc) {
    return qpc * 1000.0 / g_freq.QuadPart;
}

LONGLONG FromMs(double ms) {
    return (LONGLONG)(ms * g_freq.QuadPart / 1000.0);
}

HANDLE CreatePaceTimer() {
    return CreateWaitableTimerExW(nullptr, nullptr,
                                  CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                  TIMER_ALL_ACCESS);
}

void WaitUntil(LONGLONG target, HANDLE timer) {
    LONGLONG now = Qpc();
    LONGLONG cap = now + FromMs(50);
    if (target > cap) {
        target = cap;
    }
    LONGLONG spinFrom = target - FromMs(0.3);
    if (timer && spinFrom > now) {
        LARGE_INTEGER due;
        // Relative, in 100 ns units.
        due.QuadPart = -(LONGLONG)(ToMs(spinFrom - now) * 10000.0);
        if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
            WaitForSingleObject(timer, 60);
        }
    } else if (spinFrom > now) {
        g_fsvOrigSleep((DWORD)ToMs(spinFrom - now));
    }
    while (Qpc() < target) {
        YieldProcessor();
    }
}

// Frame pacing state. The drag (desktop thread) and the slide (worker thread)
// keep separate states: their frames cost different times. Each has its own
// timer, because a drag can start while the previous slide still runs.
struct PaceState {
    LONGLONG lastShown;  // QPC of the vblank the last frame targeted
    LONGLONG lastWake;   // QPC when we returned to Fences
    double minMs;        // observed busy-time window, adaptive
    double maxMs;
    int lastSlip;  // refreshes added because a frame was late
    HANDLE timer;
};
PaceState g_dragPace = {0, 0, 3.0, 7.0, 0, nullptr};
PaceState g_relPace = {0, 0, 2.5, 5.0, 0, nullptr};

// Refreshes closest to Fences' 10 ms step.
int BaseVblanks(double periodMs) {
    return std::clamp((int)(10.0 / periodMs + 0.5), 1, 8);
}

double CurrentPeriodMs() {
    DWM_TIMING_INFO ti = {};
    ti.cbSize = sizeof(ti);
    if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) &&
        ti.qpcRefreshPeriod) {
        g_periodMs = ToMs((LONGLONG)ti.qpcRefreshPeriod);
    }
    return g_periodMs;
}

// Waits so that the frame Fences renders after we return finishes in the
// middle of a refresh interval, n refreshes after the previous one.
void PaceStep(PaceState& s, DWORD requestedMs, int n) {
    s.lastSlip = 0;
    DWM_TIMING_INFO ti = {};
    ti.cbSize = sizeof(ti);
    if (FAILED(DwmGetCompositionTimingInfo(nullptr, &ti)) ||
        ti.qpcRefreshPeriod == 0 || ti.qpcVBlank == 0) {
        g_fsvOrigSleep(requestedMs);
        return;
    }

    const LONGLONG period = (LONGLONG)ti.qpcRefreshPeriod;
    const LONGLONG vblank = (LONGLONG)ti.qpcVBlank;
    const double periodMs = ToMs(period);
    g_periodMs = periodMs;
    const LONGLONG now = Qpc();
    n = std::clamp(n <= 0 ? BaseVblanks(periodMs) : n, 1, 8);

    const bool newSwipe = s.lastWake == 0 || now - s.lastWake > FromMs(100);
    if (!newSwipe) {
        // Time Fences spent since our last return: the busy time of one
        // frame. The expected window adapts slowly.
        const double drawMs = ToMs(now - s.lastWake);
        if (drawMs > 0 && drawMs < 40) {
            if (drawMs > s.maxMs) {
                s.maxMs = drawMs;
            } else {
                s.maxMs += (drawMs - s.maxMs) * 0.05;
            }
            if (drawMs < s.minMs) {
                s.minMs = drawMs;
            } else {
                s.minMs += (drawMs - s.minMs) * 0.05;
            }
            s.minMs = std::min(s.minMs, s.maxMs);
        }
    }

    const LONGLONG prevShown = s.lastShown;
    const bool continuing = !newSwipe && prevShown != 0;
    const LONGLONG showEarliest = continuing
                                      ? prevShown + n * period - period / 2
                                      : now + FromMs(s.maxMs);

    // First vblank at or after showEarliest.
    const LONGLONG delta = showEarliest - vblank;
    const LONGLONG k =
        delta >= 0 ? (delta + period - 1) / period : -((-delta) / period);
    LONGLONG show = vblank + k * period;

    LONGLONG wake = show - period / 2 - FromMs((s.minMs + s.maxMs) / 2.0);
    // A window wider than one refresh cannot be centred: make sure the
    // slowest frame still finishes before `show`.
    if (s.maxMs - s.minMs > periodMs) {
        wake = show - FromMs(s.maxMs) - FromMs(0.5);
    }
    // A frame finishing before the previous frame's vblank would replace it
    // before it was ever shown.
    if (continuing) {
        wake = std::max(wake, prevShown - FromMs(s.minMs) + FromMs(0.5));
    }
    // Never wake in the past; when late, take the next grid slot.
    while (wake < now) {
        wake += period;
        show += period;
        s.lastSlip++;
    }

    WaitUntil(wake, s.timer);
    s.lastShown = show;
    s.lastWake = Qpc();
}

// ---------------------------------------------------------------------------
// Per-gesture statistics. They pick the refreshes per frame automatically and
// go to the mod's log, one line per drag and per slide.
// ---------------------------------------------------------------------------

struct FrameRec {
    float pre;   // from our return to the next frame (message loop)
    float work;  // the frame itself
    unsigned char slip;
};
struct RelRec {
    float busy;
    unsigned char slip;
};
constexpr int kMaxRec = 1024;
constexpr int kMaxRel = 512;
constexpr int kMaxLat = 2048;

struct GestureStats {
    bool active;
    int n;  // refreshes per drag frame
    int frames;
    FrameRec rec[kMaxRec];
    bool relSeen;
    bool relAuto;  // the slide's steps were picked automatically
    bool relFast;  // one step per refresh
    int relN;
    int relSteps;     // Fences' step count
    int relStepsRun;  // after the change
    int relFrames;
    RelRec relRec[kMaxRel];
    int lats;
    float lat[kMaxLat];  // how long each fence move waited for the desktop
    LONGLONG lastActivity;
};

GestureStats g_gs;
SRWLOCK g_statsLock = SRWLOCK_INIT;
float g_tmp[kMaxLat];
float g_col[kMaxLat];
int g_dragN = 2;
std::atomic<int> g_autoN{2};
std::atomic<bool> g_relAutoFast{true};
int g_relN = 0;  // refreshes per slide step

// p50 / p90 / max of the non-negative values.
void Pct(float* out, const float* v, int n) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        if (v[i] >= 0) {
            g_tmp[m++] = v[i];
        }
    }
    if (m == 0) {
        out[0] = out[1] = out[2] = -1;
        return;
    }
    std::sort(g_tmp, g_tmp + m);
    out[0] = g_tmp[m / 2];
    out[1] = g_tmp[std::min(m - 1, (m * 9) / 10)];
    out[2] = g_tmp[m - 1];
}

void FlushDragLocked(const GestureStats& g) {
    float busy[3];
    int slips = 0, valid = 0;
    for (int i = 0; i < g.frames; i++) {
        const FrameRec& r = g.rec[i];
        g_col[i] = (r.pre >= 0 && r.work >= 0) ? r.pre + r.work : -1;
        if (g_col[i] >= 0) {
            valid++;
        }
        slips += r.slip;
    }
    Pct(busy, g_col, g.frames);
    const double periodMs = g_periodMs;
    Wh_Log(
        L"drag: %d frames, %d refresh(es) per frame, %d late, frame time "
        L"p50 %.1f / p90 %.1f ms, refresh %.2f ms",
        g.frames, g.n, slips, busy[0], busy[1], periodMs);

    // Refreshes per frame for the next drag: 1 when frames fit in one refresh
    // with margin, back to 2 when too many frames were late.
    if (g.n == 2 && valid >= 10 && busy[1] > 0 && busy[1] < periodMs - 0.6) {
        g_autoN = 1;
    } else if (g.n == 1 && valid >= 10 && slips * 8 > valid) {
        g_autoN = 2;
    }
}

void FlushReleaseLocked(const GestureStats& g) {
    float busy[3], lat[3];
    int slips = 0, valid = 0;
    for (int i = 0; i < g.relFrames; i++) {
        const RelRec& r = g.relRec[i];
        g_col[i] = r.busy;
        if (r.busy >= 0) {
            valid++;
        }
        slips += r.slip;
    }
    Pct(busy, g_col, g.relFrames);
    Pct(lat, g.lat, g.lats);
    Wh_Log(
        L"slide: %d frames, steps %d -> %d, %d refresh(es) per step%s, %d "
        L"late, step time p50 %.1f / p90 %.1f ms, fence delay p50 %.1f / "
        L"max %.1f ms",
        g.relFrames, g.relSteps, g.relStepsRun, g.relN,
        g.relAuto ? L" (auto)" : L"", slips, busy[0], busy[1], lat[0], lat[2]);

    // Automatic mode for the next slide: one step per refresh while frames
    // fit, back to Fences' steps when too many frames were late.
    if (!g.relAuto) {
        return;
    }
    if (g.relFast && valid >= 8 && slips * 8 > valid) {
        g_relAutoFast = false;
    } else if (!g.relFast && valid >= 8 && busy[1] > 0 &&
               busy[1] < g_periodMs - 0.8) {
        g_relAutoFast = true;
    }
}

// Caller holds g_statsLock.
void FlushStatsLocked() {
    GestureStats& g = g_gs;
    if (!g.active) {
        return;
    }
    g.active = false;
    if (g.frames > 0) {
        FlushDragLocked(g);
    }
    if (g.relSeen) {
        FlushReleaseLocked(g);
    }
}

// Caller holds g_statsLock.
void StartGestureLocked(int n, LONGLONG now) {
    GestureStats& g = g_gs;
    g.active = true;
    g.n = n;
    g.frames = 0;
    g.relSeen = false;
    g.relFrames = 0;
    g.lats = 0;
    g.lastActivity = now;
}

// ---------------------------------------------------------------------------
// The mod's background thread: statistics, the safety net and patching a
// DesktopDock64.dll that is loaded after the mod. It sleeps until a gesture
// or a load wakes it.
// ---------------------------------------------------------------------------

HANDLE g_workerWake = nullptr;
std::atomic<HMODULE> g_pendingDd{nullptr};
std::atomic<int> g_loadInFlight{0};

void WakeWorker() {
    if (g_workerWake) {
        SetEvent(g_workerWake);
    }
}

// ---------------------------------------------------------------------------
// Swipe tracking.
// ---------------------------------------------------------------------------

// True between a frame's GetDC and its 0x745 notify, on the drawing thread.
thread_local bool t_inFrame = false;
// The current frame is a mouse-drag frame (desktop thread), not a slide frame.
thread_local bool t_frameDrag = false;
// When the current frame started, on the drawing thread.
thread_local LONGLONG t_frameStart = 0;
// Inside Fences' SendMessageTimeoutW(fence, 0x60A).
thread_local int t_inDragFence = 0;

// A drag frame moves a fence: the fence's move handler runs on this thread,
// inside the frame's SendMessageTimeoutW.
bool InDragFenceMove() {
    return t_inDragFence && t_inFrame && t_frameDrag;
}

std::atomic<LONGLONG> g_lastDragFrameDone{0};
// When the latest drag frame started: a drag runs from its first frame on.
std::atomic<LONGLONG> g_lastDragFrameStart{0};
LONGLONG g_lastDragWake = 0;  // desktop thread only

// Fence repaints held back during a drag or slide.
constexpr int kMaxDefer = 64;
std::atomic<LONGLONG> g_relAnimUntil{0};
SRWLOCK g_deferLock = SRWLOCK_INIT;
HWND g_defer[kMaxDefer];
int g_deferCount = 0;

// The slide being tracked, from its start until its held-back fence repaints
// are flushed. Its worker thread posts every fence move; the desktop thread
// applies them. The flush waits until the worker has posted the final
// placement (g_epiDone) and the desktop thread has finished every posted
// move (g_movesDone == g_postHead), so no queued move repaints synchronously.
std::atomic<bool> g_relActive{false};
std::atomic<DWORD> g_relTid{0};
std::atomic<bool> g_epiDone{false};
std::atomic<unsigned> g_movesDone{0};
std::atomic<DWORD> g_deskTid{0};
// Post time of every tracked move, to measure how long the desktop thread
// takes to apply it. Single producer (worker), single consumer (desktop
// thread); head and tail count up, the ring wraps.
constexpr unsigned kRing = 1024;
LONGLONG g_postRing[kRing];
std::atomic<unsigned> g_postHead{0};
std::atomic<unsigned> g_postTail{0};
thread_local bool t_ringMove = false;  // the running handler popped an entry

// A slide starts on this (worker) thread: track its fence moves from here on.
// A slide still waiting for its flush is taken over; its held-back repaints
// are flushed with this one.
void BeginSlideTracking() {
    g_epiDone = false;
    g_postHead = 0;
    g_postTail = 0;
    g_movesDone = 0;
    g_relTid = GetCurrentThreadId();
    // The slide window opens now, before the first frame's posts, so the
    // safety net cannot flush the drag's held-back repaints at the start.
    if (g_relMode & kRelSkipPaint) {
        g_relAnimUntil = Qpc() + FromMs(80);
    }
    g_relActive = true;
    WakeWorker();
}

// Invalidates the fences whose repaint was held back. Returns how many.
int FlushDeferred() {
    HWND list[kMaxDefer];
    AcquireSRWLockExclusive(&g_deferLock);
    g_relAnimUntil = 0;
    const int n = g_deferCount;
    memcpy(list, g_defer, n * sizeof(HWND));
    g_deferCount = 0;
    ReleaseSRWLockExclusive(&g_deferLock);
    for (int i = 0; i < n; i++) {
        if (IsWindow(list[i])) {
            RedrawWindow(list[i], nullptr, nullptr, kFenceRedrawFlags);
        }
    }
    return n;
}

// Holds back one fence invalidation. For a slide the slide window is checked
// again under the lock, so FlushDeferred never misses an entry. False: not
// held back.
bool DeferRedraw(HWND hwnd, bool slide) {
    bool ok = false;
    bool added = false;
    AcquireSRWLockExclusive(&g_deferLock);
    if (!slide || g_relAnimUntil.load() > Qpc()) {
        int i = 0;
        while (i < g_deferCount && g_defer[i] != hwnd) {
            i++;
        }
        if (i < g_deferCount) {
            ok = true;
        } else if (g_deferCount < kMaxDefer) {
            g_defer[g_deferCount++] = hwnd;
            ok = added = true;
        }
    }
    ReleaseSRWLockExclusive(&g_deferLock);
    // The worker's safety net repaints it if nothing else does.
    if (added) {
        WakeWorker();
    }
    return ok;
}

// Flushes the slide's held-back repaints once its final placement was posted
// and the desktop thread has finished every posted move; until then the
// handler keeps skipping its repaints. Runs on the desktop thread (end of the
// last move) or on the slide thread (final placement posted after the desktop
// thread caught up); the exchange lets only one of them flush.
void TrySlideFlush() {
    if (!g_relActive.load() || !g_epiDone.load()) {
        return;
    }
    const unsigned done =
        g_layout.handlerEndRet ? g_movesDone.load() : g_postTail.load();
    if ((int)(done - g_postHead.load()) < 0) {
        return;  // moves still queued or running
    }
    bool expected = true;
    if (g_relActive.compare_exchange_strong(expected, false)) {
        FlushDeferred();
    }
}

// A drag gesture starts (desktop thread, at its first frame's GetDC).
void BeginGesture(LONGLONG now) {
    ReadModes();
    AcquireSRWLockExclusive(&g_statsLock);
    // The previous gesture's numbers pick this one's refreshes per frame.
    FlushStatsLocked();
    g_dragN = std::clamp(g_autoN.load(), 1, 4);
    StartGestureLocked(g_dragN, now);
    ReleaseSRWLockExclusive(&g_statsLock);
    WakeWorker();
}

// The frame function's GetDC: a frame starts on this thread.
void OnFrameStart() {
    const LONGLONG now = Qpc();
    const DWORD tid = GetCurrentThreadId();
    // Drag frames run on the desktop thread; a frame of the slide thread is a
    // slide frame even if a new drag already started.
    const bool drag =
        *g_layout.dragging && !(g_relActive.load() && g_relTid.load() == tid);
    if (drag) {
        g_deskTid.store(tid, std::memory_order_relaxed);
        g_lastDragFrameStart = now;
        const LONGLONG last = g_lastDragFrameDone.load();
        if (last == 0 || now - last > FromMs(150)) {
            BeginGesture(now);
        }
    }
    t_frameDrag = drag;
    t_inFrame = true;
    t_frameStart = Qpc();
}

// After a frame (its 0x745 notify), or after the slide's final placement.
void FrameDone() {
    const bool wasInFrame = t_inFrame;
    const bool dragFrame = t_frameDrag;
    const LONGLONG start = t_frameStart;
    t_inFrame = false;
    t_frameDrag = false;
    t_frameStart = 0;
    const LONGLONG now = Qpc();
    if (!wasInFrame) {
        if (g_relActive.load() && GetCurrentThreadId() == g_relTid.load()) {
            // The slide thread's notify after its last frame: the final
            // placement has been posted.
            g_epiDone = true;
            TrySlideFlush();
            return;
        }
        if (!*g_layout.dragging) {
            return;
        }
    }
    if (wasInFrame && !dragFrame) {
        return;  // a slide frame; the Sleep hook paces those
    }
    const LONGLONG last = g_lastDragFrameDone.load();
    const bool continuing = last && now - last < FromMs(150);
    FrameRec r = {};
    r.work = start ? (float)ToMs(now - start) : -1.f;
    r.pre = (continuing && start && start > g_lastDragWake)
                ? (float)ToMs(start - g_lastDragWake)
                : -1.f;
    if (g_dragMode & kDragPace) {
        PaceStep(g_dragPace, 10, g_dragN);
        r.slip = (unsigned char)std::min(g_dragPace.lastSlip, 255);
    }
    g_lastDragFrameDone = now;
    g_lastDragWake = Qpc();

    AcquireSRWLockExclusive(&g_statsLock);
    if (g_gs.active && g_gs.frames < kMaxRec) {
        g_gs.rec[g_gs.frames++] = r;
        g_gs.lastActivity = g_lastDragWake;
    }
    ReleaseSRWLockExclusive(&g_statsLock);
}

// Fences posted 0x60A(1) to a fence.
void OnFenceMovePosted() {
    const DWORD tid = GetCurrentThreadId();
    if (t_inFrame && !t_frameDrag) {
        // A slide frame moves the fences. A slide whose start we did not see
        // (release patch off), or a new slide thread, is tracked from here.
        if (!g_relActive.load() || g_relTid.load() != tid) {
            BeginSlideTracking();
        }
    } else if (t_inFrame || !g_relActive.load() || g_relTid.load() != tid) {
        if (!t_inFrame && !g_relActive.load()) {
            // A placement outside any slide: repaint what was held back.
            // During a slide its own flush covers everything.
            FlushDeferred();
        }
        return;
    }
    // A slide frame's move, or the slide's final placement after its last
    // frame.
    const LONGLONG now = Qpc();
    if (g_relMode & kRelSkipPaint) {
        g_relAnimUntil = now + FromMs(80);
    }
    const unsigned h = g_postHead.load();
    g_postRing[h % kRing] = now;
    g_postHead = h + 1;
}

// The desktop thread starts the fence move handler.
void OnFenceMoveHandled() {
    g_deskTid.store(GetCurrentThreadId(), std::memory_order_relaxed);
    t_ringMove = false;
    const unsigned tail = g_postTail.load();
    if ((int)(g_postHead.load() - tail) <= 0) {
        return;
    }
    const float lat = (float)ToMs(Qpc() - g_postRing[tail % kRing]);
    g_postTail = tail + 1;
    t_ringMove = true;

    AcquireSRWLockExclusive(&g_statsLock);
    if (g_gs.active && g_gs.relSeen && g_gs.lats < kMaxLat) {
        g_gs.lat[g_gs.lats++] = lat;
    }
    ReleaseSRWLockExclusive(&g_statsLock);
}

// The desktop thread finished a fence move (moved, repaint skipped, or the
// fence was already in place).
void OnFenceMoveDone() {
    if (!t_ringMove) {
        return;
    }
    t_ringMove = false;
    g_movesDone++;
    TrySlideFlush();
}

// A slide starts (worker thread, before its first frame). *pN is Fences' step
// count, one step per 10 ms. With one step per refresh it is scaled so that
// the slide keeps that duration.
void ReleaseBegin(int* pN) {
    ReadModes();
    const DWORD mode = g_relMode;
    const int fixed = (mode & kRelPace) ? g_refreshesPerStep.load() : 0;
    const double periodMs = CurrentPeriodMs();
    const bool autoMode = fixed == 0 && (mode & kRelAutoFast);
    const bool fast = fixed == 1 || (autoMode && g_relAutoFast.load());
    const int n = fast ? 1 : (fixed >= 2 ? fixed : BaseVblanks(periodMs));

    const int steps = *pN;
    int run = steps;
    if (fast && steps > 0 && steps <= 1000) {
        const double perFencesStep = std::clamp(10.0 / periodMs, 0.25, 8.0);
        run = std::max(1, (int)(steps * perFencesStep + 0.5));
        *pN = run;
    }
    g_relN = n;
    const LONGLONG now = Qpc();

    // A previous slide's line goes out before its numbers are reset.
    AcquireSRWLockExclusive(&g_statsLock);
    if (g_gs.active && g_gs.relSeen) {
        FlushStatsLocked();
    }
    ReleaseSRWLockExclusive(&g_statsLock);

    // New slide: no timing carried over from the previous one.
    g_relPace.lastWake = 0;
    g_relPace.lastShown = 0;
    BeginSlideTracking();

    AcquireSRWLockExclusive(&g_statsLock);
    if (!g_gs.active) {
        StartGestureLocked(0, now);
    }
    g_gs.relSeen = true;
    g_gs.relAuto = autoMode;
    g_gs.relFast = fast;
    g_gs.relN = n;
    g_gs.relSteps = steps;
    g_gs.relStepsRun = run;
    g_gs.relFrames = 0;
    g_gs.lats = 0;
    g_gs.lastActivity = now;
    ReleaseSRWLockExclusive(&g_statsLock);
}

// The release step's Sleep, paced to the refresh grid.
void PacedSleep(DWORD ms) {
    const LONGLONG now = Qpc();
    float busy = -1.f;
    if (g_relPace.lastWake && now - g_relPace.lastWake < FromMs(100)) {
        busy = (float)ToMs(now - g_relPace.lastWake);
    }
    PaceStep(g_relPace, ms, g_relN);
    const RelRec r = {busy, (unsigned char)std::min(g_relPace.lastSlip, 255)};
    AcquireSRWLockExclusive(&g_statsLock);
    if (g_gs.active) {
        if (g_gs.relSeen && g_gs.relFrames < kMaxRel) {
            g_gs.relRec[g_gs.relFrames++] = r;
        }
        g_gs.lastActivity = Qpc();
    }
    ReleaseSRWLockExclusive(&g_statsLock);
}

// "DesktopDock64.dll" or "DesktopDock64", with or without a path.
bool IsDesktopDockName(PCWSTR name) {
    if (!name) {
        return false;
    }
    PCWSTR file = name;
    for (PCWSTR p = name; *p; p++) {
        if (*p == L'\\' || *p == L'/') {
            file = p + 1;
        }
    }
    return _wcsicmp(file, L"DesktopDock64.dll") == 0 ||
           _wcsicmp(file, L"DesktopDock64") == 0;
}

}  // namespace

// ---------------------------------------------------------------------------
// Code patches. Each patched spot calls (call [rip+disp32], through a pointer
// near Fences' code) a trampoline here, which calls a C stub and then goes on
// at a resume address in Fences instead of returning to the patched spot. The
// return address the call leaves is in Fences' function, so stack walks and
// exceptions get through the trampoline. Nothing returns to the patched spot,
// so restoring the original bytes is safe even while a thread is inside a
// stub.
//
// Fast frame clear: one memmove instead of millions of single-pixel copies.
// Release start: lets ReleaseBegin change the step count, then does the
// overwritten "i = 1" and resumes at the loop condition.
// ---------------------------------------------------------------------------
extern "C" {

__attribute__((used)) void FsvCopyStub() {
    InFlight guard;
    if (!g_ddBase) {
        return;
    }
    BYTE* src = *g_layout.bgBits;
    BYTE* dst = *g_layout.drawBits;
    const int w = *g_layout.width;
    const int h = *g_layout.height;
    if (src && dst && w > 0 && h > 0) {
        memmove(dst, src, (size_t)w * (size_t)h * 4);
    }
}

__attribute__((used)) void FsvReleaseStub(int* pN) {
    InFlight guard;
    if (g_ddBase) {
        ReleaseBegin(pN);
    }
}

// Called from Fences code where RSP is 16-byte aligned before the call.
// Fences' unoptimized code keeps nothing in registers across these spots.
// The trampolines are plain functions with unwind info, except that they
// leave the way longjmp does: they drop their return address, and its copy on
// the shadow stack when hardware-enforced stack protection is on, and jump to
// the resume address. A "ret" there would not match the shadow stack. rdsspq
// leaves 0 without shadow stacks (incsspq would fault then).
#define FSV_TRAMP_EXIT(resume) \
    "xorl %eax, %eax\n"        \
    "rdsspq %rax\n"            \
    "testq %rax, %rax\n"       \
    "jz 1f\n"                  \
    "movl $1, %eax\n"          \
    "incsspq %rax\n"           \
    "1:\n"                     \
    "movq " resume             \
    "(%rip), %rax\n"           \
    "addq $0x30, %rsp\n"       \
    "jmpq *%rax\n"

void FsvCopyTramp();
__asm__(
    ".text\n"
    ".globl FsvCopyTramp\n"
    ".def FsvCopyTramp; .scl 2; .type 32; .endef\n"
    ".p2align 4\n"
    "FsvCopyTramp:\n"
    ".seh_proc FsvCopyTramp\n"
    "subq $0x28, %rsp\n"
    ".seh_stackalloc 0x28\n"
    ".seh_endprologue\n"
    "callq FsvCopyStub\n" FSV_TRAMP_EXIT("g_fsvCopyResume") ".seh_endproc\n");

// Same frame as the release loop: N at 0x78 and i at 0x88 above Fences' RSP,
// which is 0x30 above RSP here (return address and 0x28).
void FsvReleaseTramp();
__asm__(
    ".text\n"
    ".globl FsvReleaseTramp\n"
    ".def FsvReleaseTramp; .scl 2; .type 32; .endef\n"
    ".p2align 4\n"
    "FsvReleaseTramp:\n"
    ".seh_proc FsvReleaseTramp\n"
    "subq $0x28, %rsp\n"
    ".seh_stackalloc 0x28\n"
    ".seh_endprologue\n"
    "leaq 0xA8(%rsp), %rcx\n"
    "callq FsvReleaseStub\n"
    "movl $1, 0xB8(%rsp)\n" FSV_TRAMP_EXIT(
        "g_fsvReleaseResume") ".seh_endproc\n");

// ---------------------------------------------------------------------------
// Hooks: DesktopDock64's own imports (IAT), so they only see Fences' calls,
// plus LoadLibraryExW and DispatchMessageW for all of explorer.
//
// Each hook is a thunk that passes the call's four register arguments to a
// "pre" function, with `sp`, the caller's stack (sp[0] is the return address,
// which tells Fences' call sites apart; sp[5] on are the stack arguments),
// and a place for a result. A pre function that returns TRUE has handled the
// call, and the thunk returns its result. Otherwise the thunk restores the
// registers and jumps to the original function, which returns straight to
// the caller. So a call that the mod lets through, however long it blocks (a
// Sleep, a SendMessageW into a modal loop, a message dispatch), never has
// this DLL on its stack, and Windhawk can unload the mod at any time.
//
// The thunks have unwind info (the pushes and the stack allocation), so stack
// walks get through them while a pre function runs, as for any function.
// ---------------------------------------------------------------------------

#define FSV_HOOK_THUNK(name, pre, orig) \
    void name();                        \
    __asm__(                            \
        ".text\n"                       \
        ".globl " #name                 \
        "\n"                            \
        ".def " #name                   \
        "; .scl 2; .type 32; .endef\n"  \
        ".p2align 4\n" #name            \
        ":\n"                           \
        ".seh_proc " #name              \
        "\n"                            \
        "pushq %rcx\n"                  \
        ".seh_pushreg %rcx\n"           \
        "pushq %rdx\n"                  \
        ".seh_pushreg %rdx\n"           \
        "pushq %r8\n"                   \
        ".seh_pushreg %r8\n"            \
        "pushq %r9\n"                   \
        ".seh_pushreg %r9\n"            \
        "subq $0x38, %rsp\n"            \
        ".seh_stackalloc 0x38\n"        \
        ".seh_endprologue\n"            \
        "leaq 0x58(%rsp), %rax\n"       \
        "movq %rax, 0x20(%rsp)\n"       \
        "leaq 0x30(%rsp), %rax\n"       \
        "movq %rax, 0x28(%rsp)\n"       \
        "callq " #pre                   \
        "\n"                            \
        "testl %eax, %eax\n"            \
        "jnz 1f\n"                      \
        "addq $0x38, %rsp\n"            \
        "popq %r9\n"                    \
        "popq %r8\n"                    \
        "popq %rdx\n"                   \
        "popq %rcx\n"                   \
        "jmpq *" #orig                  \
        "(%rip)\n"                      \
        "1:\n"                          \
        "movq 0x30(%rsp), %rax\n"       \
        "addq $0x58, %rsp\n"            \
        "retq\n"                        \
        ".seh_endproc\n")

// Sleep: the release slide's Sleep(10 - elapsed) between steps becomes a wait
// for the right point of the refresh grid.
__attribute__((used)) BOOL FsvPreSleep(UINT_PTR ms,
                                       UINT_PTR,
                                       UINT_PTR,
                                       UINT_PTR,
                                       UINT_PTR* sp,
                                       UINT_PTR*) {
    if ((BYTE*)sp[0] != g_layout.sleepRet || !(g_relMode & kRelPace)) {
        return FALSE;
    }
    InFlight guard;
    if (!g_ddBase) {
        return FALSE;
    }
    PacedSleep((DWORD)ms);
    return TRUE;
}

__attribute__((used)) BOOL
FsvPreGetDC(UINT_PTR, UINT_PTR, UINT_PTR, UINT_PTR, UINT_PTR* sp, UINT_PTR*) {
    if ((BYTE*)sp[0] == g_layout.frameGetDcRet) {
        InFlight guard;
        if (g_ddBase) {
            OnFrameStart();
        }
    }
    return FALSE;
}

__attribute__((used)) BOOL FsvPreUpdateWindow(UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR* sp,
                                              UINT_PTR* result) {
    // Drag: the forced repaint of a fence the frame just moved. Slide: the
    // fence only changed position, its content is the same.
    if ((InDragFenceMove() && (g_dragMode & kDragSkipUpdate)) ||
        ((BYTE*)sp[0] == g_layout.handlerUpdRet &&
         g_relAnimUntil.load() > Qpc())) {
        *result = TRUE;
        return TRUE;
    }
    return FALSE;
}

__attribute__((used)) BOOL FsvPreRedrawWindow(UINT_PTR hwnd,
                                              UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR* sp,
                                              UINT_PTR* result) {
    if (!hwnd || (BYTE*)sp[0] != g_layout.handlerRedrawRet) {
        return FALSE;
    }
    InFlight guard;
    // Drag: the fence moves inside SendMessageTimeoutW on this thread. Held
    // back so that no burst of repaints lands at the start of the slide.
    if ((InDragFenceMove() && (g_relMode & kRelDeferDrag) &&
         DeferRedraw((HWND)hwnd, false)) ||
        (g_relAnimUntil.load() > Qpc() && DeferRedraw((HWND)hwnd, true))) {
        *result = TRUE;
        return TRUE;
    }
    return FALSE;
}

__attribute__((used)) BOOL FsvPreGetWindowRect(UINT_PTR,
                                               UINT_PTR,
                                               UINT_PTR,
                                               UINT_PTR,
                                               UINT_PTR* sp,
                                               UINT_PTR*) {
    if ((BYTE*)sp[0] == g_layout.handlerGwrRet) {
        InFlight guard;
        OnFenceMoveHandled();
    }
    return FALSE;
}

// The handler's EqualRect after the move: the fence move is done.
__attribute__((used)) BOOL FsvPreEqualRect(UINT_PTR,
                                           UINT_PTR,
                                           UINT_PTR,
                                           UINT_PTR,
                                           UINT_PTR* sp,
                                           UINT_PTR*) {
    if ((BYTE*)sp[0] == g_layout.handlerEndRet) {
        InFlight guard;
        OnFenceMoveDone();
    }
    return FALSE;
}

__attribute__((used)) BOOL FsvPrePostMessageW(UINT_PTR,
                                              UINT_PTR msg,
                                              UINT_PTR wp,
                                              UINT_PTR,
                                              UINT_PTR*,
                                              UINT_PTR*) {
    if ((UINT)msg == kMsgFrameDone) {
        InFlight guard;
        if (g_ddBase) {
            FrameDone();
        }
    } else if ((UINT)msg == kMsgFenceMove && wp == 1) {
        InFlight guard;
        if (g_ddBase) {
            OnFenceMovePosted();
        }
    }
    return FALSE;
}

__attribute__((used)) BOOL FsvPreSendMessageW(UINT_PTR,
                                              UINT_PTR msg,
                                              UINT_PTR,
                                              UINT_PTR,
                                              UINT_PTR*,
                                              UINT_PTR*) {
    if ((UINT)msg == kMsgFrameDone) {
        InFlight guard;
        if (g_ddBase) {
            FrameDone();
        }
    }
    return FALSE;
}

// DispatchMessageW (all of explorer; only the desktop thread is looked at).
// While a slide runs and no mouse button is held, mouse moves are not
// dispatched to the desktop: the page is animating, and after a flick every
// move held up the fence moves. The first mouse move after the slide brings
// hover state up to date.
__attribute__((used)) BOOL FsvPreDispatchMessageW(UINT_PTR msg,
                                                  UINT_PTR,
                                                  UINT_PTR,
                                                  UINT_PTR,
                                                  UINT_PTR*,
                                                  UINT_PTR* result) {
    const MSG* m = (const MSG*)msg;
    if (m && m->message == WM_MOUSEMOVE &&
        g_relActive.load(std::memory_order_relaxed) &&
        GetCurrentThreadId() == g_deskTid.load(std::memory_order_relaxed) &&
        (g_relMode.load(std::memory_order_relaxed) & kRelDropMouse) &&
        !(m->wParam &
          (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON | MK_XBUTTON1 | MK_XBUTTON2))) {
        *result = 0;
        return TRUE;
    }
    return FALSE;
}

// LoadLibraryExW (all of explorer): Fences may load DesktopDock64.dll after
// the mod. That load runs here, and the mod's thread patches the module once
// it is loaded (not here: Fences loads it from a DllMain, under the loader
// lock). Every other load goes straight to the original.
__attribute__((used)) BOOL FsvPreLoadLibraryExW(UINT_PTR name,
                                                UINT_PTR file,
                                                UINT_PTR flags,
                                                UINT_PTR,
                                                UINT_PTR*,
                                                UINT_PTR* result) {
    constexpr DWORD kDataFlags = LOAD_LIBRARY_AS_DATAFILE |
                                 LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                                 LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    if ((flags & kDataFlags) || !IsDesktopDockName((PCWSTR)name)) {
        return FALSE;
    }
    g_loadInFlight++;
    HMODULE module =
        g_fsvOrigLoadLibraryExW((PCWSTR)name, (HANDLE)file, (DWORD)flags);
    if (module && !g_unloading) {
        g_pendingDd = module;
        WakeWorker();
    }
    g_loadInFlight--;
    *result = (UINT_PTR)module;
    return TRUE;
}

FSV_HOOK_THUNK(FsvSleepThunk, FsvPreSleep, g_fsvOrigSleep);
FSV_HOOK_THUNK(FsvGetDCThunk, FsvPreGetDC, g_fsvOrigGetDC);
FSV_HOOK_THUNK(FsvUpdateWindowThunk, FsvPreUpdateWindow, g_fsvOrigUpdateWindow);
FSV_HOOK_THUNK(FsvRedrawWindowThunk, FsvPreRedrawWindow, g_fsvOrigRedrawWindow);
FSV_HOOK_THUNK(FsvGetWindowRectThunk,
               FsvPreGetWindowRect,
               g_fsvOrigGetWindowRect);
FSV_HOOK_THUNK(FsvEqualRectThunk, FsvPreEqualRect, g_fsvOrigEqualRect);
FSV_HOOK_THUNK(FsvPostMessageWThunk, FsvPrePostMessageW, g_fsvOrigPostMessageW);
FSV_HOOK_THUNK(FsvSendMessageWThunk, FsvPreSendMessageW, g_fsvOrigSendMessageW);
FSV_HOOK_THUNK(FsvDispatchMessageWThunk,
               FsvPreDispatchMessageW,
               g_fsvOrigDispatchMessageW);
FSV_HOOK_THUNK(FsvLoadLibraryExWThunk,
               FsvPreLoadLibraryExW,
               g_fsvOrigLoadLibraryExW);

// A drag frame's fence move: SendMessageTimeoutW(fence, 0x60A, 1, ...). The
// fence handler runs inside it on this thread, and the UpdateWindow and
// RedrawWindow hooks see that through t_inDragFence. Fences sends these with
// a 500 ms timeout.
__attribute__((used)) LRESULT WINAPI FsvSmtoFenceMove(HWND hwnd,
                                                      UINT msg,
                                                      WPARAM wp,
                                                      LPARAM lp,
                                                      UINT flags,
                                                      UINT timeout,
                                                      PDWORD_PTR result) {
    InFlight guard;
    t_inDragFence++;
    const LRESULT r =
        g_fsvOrigSendMessageTimeoutW(hwnd, msg, wp, lp, flags, timeout, result);
    t_inDragFence--;
    return r;
}

// Fence moves go to FsvSmtoFenceMove, with the caller's stack as it is; all
// other messages straight to the original. It never touches the stack (its
// unwind info is empty).
static_assert(kMsgFenceMove == 0x60A, "FsvSendMessageTimeoutWThunk");
void FsvSendMessageTimeoutWThunk();
__asm__(
    ".text\n"
    ".globl FsvSendMessageTimeoutWThunk\n"
    ".def FsvSendMessageTimeoutWThunk; .scl 2; .type 32; .endef\n"
    ".p2align 4\n"
    "FsvSendMessageTimeoutWThunk:\n"
    ".seh_proc FsvSendMessageTimeoutWThunk\n"
    ".seh_endprologue\n"
    "cmpl $0x60A, %edx\n"
    "jne 1f\n"
    "cmpq $1, %r8\n"
    "je FsvSmtoFenceMove\n"
    "1:\n"
    "jmpq *g_fsvOrigSendMessageTimeoutW(%rip)\n"
    ".seh_endproc\n");

}  // extern "C"

namespace {

// 6-byte "call [rip+disp32]" over the first instruction of a patched spot,
// through a pointer near Fences' code, with the original bytes kept for
// restoring. Both spots start with an 11-byte "mov dword [rsp+disp32],
// imm32", so no instruction starts inside the changed bytes, before or after
// the change.
constexpr size_t kPatchLen = 6;
struct CodePatch {
    BYTE* at;
    BYTE orig[kPatchLen];
    BYTE patch[kPatchLen];
    bool on;
};
CodePatch g_clearPatch;
CodePatch g_relPatch;
// The trampolines' addresses, within reach of the patches' rip-relative
// calls. Kept until the mod unloads.
void** g_nearSlots = nullptr;

// A page within 2 GB of `target`, below it if possible.
void* AllocNear(BYTE* target) {
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    const UINT_PTR gran = si.dwAllocationGranularity;
    const UINT_PTR t = (UINT_PTR)target;
    const UINT_PTR reach = 0x7FF00000;
    const UINT_PTR lo = std::max((UINT_PTR)si.lpMinimumApplicationAddress,
                                 t > reach ? t - reach : 0);
    const UINT_PTR hi =
        std::min((UINT_PTR)si.lpMaximumApplicationAddress, t + reach);
    auto allocAt = [&](UINT_PTR p) {
        return VirtualAlloc((void*)p, si.dwPageSize, MEM_RESERVE | MEM_COMMIT,
                            PAGE_READWRITE);
    };
    MEMORY_BASIC_INFORMATION mbi;
    for (UINT_PTR p = (t & ~(gran - 1)) - gran; p >= lo && p < t;) {
        if (!VirtualQuery((void*)p, &mbi, sizeof(mbi))) {
            break;
        }
        if (mbi.State != MEM_FREE) {
            p = ((UINT_PTR)mbi.AllocationBase & ~(gran - 1)) - gran;
        } else if (void* m = allocAt(p)) {
            return m;
        } else {
            p -= gran;
        }
    }
    for (UINT_PTR p = (t & ~(gran - 1)) + gran; p > t && p + gran <= hi;) {
        if (!VirtualQuery((void*)p, &mbi, sizeof(mbi))) {
            break;
        }
        if (mbi.State != MEM_FREE) {
            p = ((UINT_PTR)mbi.BaseAddress + mbi.RegionSize + gran - 1) &
                ~(gran - 1);
        } else if (void* m = allocAt(p)) {
            return m;
        } else {
            p += gran;
        }
    }
    return nullptr;
}

// A 2-byte store at any address, as one instruction.
void Store16(BYTE* p, USHORT value) {
    typedef USHORT __attribute__((aligned(1))) Unaligned16;
    *(volatile Unaligned16*)p = value;
}

void InitCodePatch(CodePatch& cp, BYTE* at, void** slot) {
    cp = {};
    // The guard below must be a single store: not across a cache line.
    if (!at || !slot || ((UINT_PTR)at & 63) == 63) {
        return;
    }
    const INT64 disp = (INT64)((UINT_PTR)slot - (UINT_PTR)(at + kPatchLen));
    if (disp != (INT32)disp) {
        return;
    }
    const INT32 disp32 = (INT32)disp;
    cp.at = at;
    memcpy(cp.orig, at, kPatchLen);
    cp.patch[0] = 0xFF;  // call [rip+disp32]
    cp.patch[1] = 0x15;
    memcpy(cp.patch + 2, &disp32, 4);
}

// Puts both patches in, or takes them out, while Fences keeps running and
// without suspending its threads, so that no thread ever decodes a
// half-changed instruction:
// 1. A 2-byte "jmp $" (EB FE) goes over the first 2 bytes, in one store.
//    FlushProcessWriteBuffers interrupts every processor that runs a thread
//    of explorer, so after it every thread sees the "jmp $": a thread that
//    gets there waits in place.
// 2. The other 4 bytes change, then the first 2.
void SetCodePatches(bool on) {
    CodePatch* const patches[] = {&g_clearPatch, &g_relPatch};
    DWORD prot[ARRAYSIZE(patches)];
    bool go[ARRAYSIZE(patches)] = {};
    bool any = false;
    for (size_t i = 0; i < ARRAYSIZE(patches); i++) {
        CodePatch& cp = *patches[i];
        // Leave a spot alone if something else changed it meanwhile.
        if (!cp.at || cp.on == on ||
            memcmp(cp.at, on ? cp.orig : cp.patch, kPatchLen) != 0 ||
            !VirtualProtect(cp.at, kPatchLen, PAGE_EXECUTE_READWRITE,
                            &prot[i])) {
            continue;
        }
        Store16(cp.at, 0xFEEB);
        go[i] = any = true;
    }
    if (!any) {
        return;
    }
    FlushProcessWriteBuffers();
    for (size_t i = 0; i < ARRAYSIZE(patches); i++) {
        if (go[i]) {
            const CodePatch& cp = *patches[i];
            memcpy(cp.at + 2, (on ? cp.patch : cp.orig) + 2, kPatchLen - 2);
        }
    }
    FlushProcessWriteBuffers();
    // In reverse, so that two spots on one page leave it as it was.
    for (size_t i = ARRAYSIZE(patches); i-- > 0;) {
        if (!go[i]) {
            continue;
        }
        CodePatch& cp = *patches[i];
        const BYTE* bytes = on ? cp.patch : cp.orig;
        Store16(cp.at, (USHORT)(bytes[0] | bytes[1] << 8));
        FlushInstructionCache(GetCurrentProcess(), cp.at, kPatchLen);
        VirtualProtect(cp.at, kPatchLen, prot[i], &prot[i]);
        cp.on = on;
    }
    FlushProcessWriteBuffers();
}

// ---------------------------------------------------------------------------
// Finding the code.
// ---------------------------------------------------------------------------

// IAT slot of an imported function, by name.
void** FindIatSlot(BYTE* base, const char* dll, const char* func) {
    auto* dos = (IMAGE_DOS_HEADER*)base;
    auto* nt = (IMAGE_NT_HEADERS64*)(base + dos->e_lfanew);
    auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) {
        return nullptr;
    }
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress);
         d->Name; d++) {
        if (_stricmp((char*)(base + d->Name), dll) != 0 ||
            !d->OriginalFirstThunk) {
            continue;
        }
        auto* names = (IMAGE_THUNK_DATA64*)(base + d->OriginalFirstThunk);
        auto* slots = (void**)(base + d->FirstThunk);
        for (int i = 0; names[i].u1.AddressOfData; i++) {
            if (IMAGE_SNAP_BY_ORDINAL64(names[i].u1.Ordinal)) {
                continue;
            }
            auto* ibn =
                (IMAGE_IMPORT_BY_NAME*)(base + names[i].u1.AddressOfData);
            if (strcmp((char*)ibn->Name, func) == 0) {
                return &slots[i];
            }
        }
    }
    return nullptr;
}

int HexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// The only match of a pattern (hex bytes, "??" = any byte) in [start, end),
// or nullptr if there is none or more than one.
BYTE* FindUnique(BYTE* start, BYTE* end, const char* pattern) {
    BYTE bytes[256];
    bool any[256];
    size_t len = 0;
    for (const char* p = pattern; *p;) {
        if (*p == ' ') {
            p++;
            continue;
        }
        if (len == ARRAYSIZE(bytes) || !p[1]) {
            return nullptr;
        }
        if (p[0] == '?' && p[1] == '?') {
            any[len] = true;
            bytes[len++] = 0;
        } else {
            const int hi = HexDigit(p[0]);
            const int lo = HexDigit(p[1]);
            if (hi < 0 || lo < 0) {
                return nullptr;
            }
            any[len] = false;
            bytes[len++] = (BYTE)(hi << 4 | lo);
        }
        p += 2;
    }
    if (len == 0 || end - start < (ptrdiff_t)len) {
        return nullptr;
    }
    BYTE* found = nullptr;
    for (BYTE* s = start; s + len <= end; s++) {
        size_t i = 0;
        while (i < len && (any[i] || s[i] == bytes[i])) {
            i++;
        }
        if (i == len) {
            if (found) {
                return nullptr;
            }
            found = s;
        }
    }
    return found;
}

// Target of a RIP-relative operand whose disp32 is at `disp` and whose
// instruction ends at `next`.
BYTE* RipTarget(BYTE* disp, BYTE* next) {
    INT32 d;
    memcpy(&d, disp, sizeof(d));
    return next + d;
}

// "call [rip+disp32]" through `slot` at p.
bool IsCallThrough(BYTE* p, void** slot) {
    return slot && p[0] == 0xFF && p[1] == 0x15 &&
           RipTarget(p + 2, p + 6) == (BYTE*)slot;
}

// Return address of the first, or with `last` the last, call through `slot`
// in [from, to).
BYTE* FindCallRet(BYTE* from, BYTE* to, void** slot, bool last) {
    BYTE* found = nullptr;
    for (BYTE* p = from; p + 6 <= to; p++) {
        if (IsCallThrough(p, slot)) {
            found = p + 6;
            if (!last) {
                break;
            }
        }
    }
    return found;
}

// Bounds of the function containing `inside`, from the exception directory.
bool FunctionBounds(BYTE* base, BYTE* inside, BYTE** begin, BYTE** end) {
    DWORD64 imageBase = 0;
    PRUNTIME_FUNCTION f =
        RtlLookupFunctionEntry((DWORD64)inside, &imageBase, nullptr);
    if (!f || (BYTE*)imageBase != base) {
        return false;
    }
    *begin = base + f->BeginAddress;
    *end = base + f->EndAddress;
    return true;
}

bool FindLayout(BYTE* base, Layout* L) {
    *L = {};
    auto* nt =
        (IMAGE_NT_HEADERS64*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    BYTE* const imageEnd = base + nt->OptionalHeader.SizeOfImage;
    BYTE* text = nullptr;
    BYTE* textEnd = nullptr;
    auto* sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (memcmp(sec[i].Name, ".text", 6) == 0) {
            text = base + sec[i].VirtualAddress;
            textEnd = text + sec[i].Misc.VirtualSize;
        }
    }
    if (!text) {
        Wh_Log(L"No .text section");
        return false;
    }
    auto inImage = [&](BYTE* p) { return p >= base && p + 8 <= imageEnd; };

    void** getDc = FindIatSlot(base, "user32.dll", "GetDC");
    void** send = FindIatSlot(base, "user32.dll", "SendMessageW");
    void** redraw = FindIatSlot(base, "user32.dll", "RedrawWindow");
    void** upd = FindIatSlot(base, "user32.dll", "UpdateWindow");
    void** gwr = FindIatSlot(base, "user32.dll", "GetWindowRect");
    void** eq = FindIatSlot(base, "user32.dll", "EqualRect");
    L->sleepSlot = FindIatSlot(base, "kernel32.dll", "Sleep");

    // Required: the slide's Sleep, the frame's GetDC and the drag flag.
    BYTE* p = FindUnique(text, textEnd, kPatReleaseSleep);
    if (p && IsCallThrough(p + kSleepCall, L->sleepSlot)) {
        L->sleepRet = p + kSleepCall + 6;
    }
    BYTE* frame = FindUnique(text, textEnd, kPatFrameClear);
    BYTE *frameBegin, *frameEnd;
    if (frame && FunctionBounds(base, frame, &frameBegin, &frameEnd)) {
        L->frameGetDcRet = FindCallRet(frameBegin, frame, getDc, true);
        p = FindUnique(frame, frameEnd, kPatDragNotify);
        if (p && IsCallThrough(p + kDragSendCall, send)) {
            L->dragging = RipTarget(p + kDragFlag, p + kDragFlag + 4);
        }
    }
    if (!L->sleepRet || !L->frameGetDcRet || !L->dragging ||
        !inImage(L->dragging)) {
        Wh_Log(
            L"Unknown Fences build: slide sleep %p, frame %p, frame "
            L"GetDC %p, drag flag %p; doing nothing",
            L->sleepRet, frame, L->frameGetDcRet, L->dragging);
        return false;
    }

    // Fast clear: both loads of width and height must agree with the loop,
    // and the loop must copy from the background into the frame buffer.
    auto rip = [](BYTE* disp) { return RipTarget(disp, disp + 4); };
    BYTE* w = rip(frame + kFrameWidth1);
    BYTE* h = rip(frame + kFrameHeight1);
    if (rip(frame + kFrameWidth2) == w && rip(frame + kClearWidth) == w &&
        rip(frame + kFrameHeight2) == h && rip(frame + kClearHeight) == h &&
        memcmp(frame + kClearDst, frame + kFrameDrawEnd, 4) == 0 &&
        memcmp(frame + kClearSrc, frame + kFrameBgEnd, 4) == 0 && inImage(w) &&
        inImage(h) && inImage(rip(frame + kFrameBgBits)) &&
        inImage(rip(frame + kFrameDrawBits))) {
        L->clearLoop = frame + kClearLoop;
        L->clearResume = frame + kClearResume;
        L->width = (int*)w;
        L->height = (int*)h;
        L->bgBits = (BYTE**)rip(frame + kFrameBgBits);
        L->drawBits = (BYTE**)rip(frame + kFrameDrawBits);
    }

    // One step per refresh: the step loop is in the function with the Sleep.
    BYTE *relBegin, *relEnd;
    if (FunctionBounds(base, L->sleepRet - 1, &relBegin, &relEnd)) {
        p = FindUnique(relBegin, relEnd, kPatReleaseInit);
        if (p) {
            L->relInit = p + kReleaseInit;
            L->relResume = p + kReleaseResume;
        }
    }

    // Fence handler: its first GetWindowRect starts the move; the EqualRect
    // after the repaint calls ends it, whether or not the fence moved.
    p = FindUnique(text, textEnd, kPatHandlerRepaint);
    BYTE *handlerBegin, *handlerEnd;
    if (p && IsCallThrough(p + kHandlerRedrawCall, redraw) &&
        IsCallThrough(p + kHandlerUpdCall, upd) &&
        FunctionBounds(base, p, &handlerBegin, &handlerEnd)) {
        BYTE* updRet = p + kHandlerUpdCall + 6;
        BYTE* gwrRet = FindCallRet(handlerBegin, p, gwr, false);
        BYTE* endRet = FindCallRet(updRet, handlerEnd, eq, false);
        if (gwrRet && endRet) {
            L->handlerGwrRet = gwrRet;
            L->handlerRedrawRet = p + kHandlerRedrawCall + 6;
            L->handlerUpdRet = updRet;
            L->handlerEndRet = endRet;
        }
    }

    Wh_Log(
        L"Found: slide sleep +%X, frame GetDC +%X, drag flag +%X, clear "
        L"loop +%X, slide start +%X, fence handler +%X..+%X",
        (DWORD)(L->sleepRet - base), (DWORD)(L->frameGetDcRet - base),
        (DWORD)(L->dragging - base),
        L->clearLoop ? (DWORD)(L->clearLoop - base) : 0,
        L->relInit ? (DWORD)(L->relInit - base) : 0,
        L->handlerGwrRet ? (DWORD)(L->handlerGwrRet - base) : 0,
        L->handlerEndRet ? (DWORD)(L->handlerEndRet - base) : 0);
    return true;
}

// ---------------------------------------------------------------------------
// Patching.
// ---------------------------------------------------------------------------

struct IatPatch {
    void** slot;
    void* orig;
    void* hook;
};
IatPatch g_iat[12];
int g_iatCount = 0;
void** g_sleepSlot = nullptr;
std::atomic<bool> g_dispatchHookSet{false};

bool SetIatSlot(void** slot, void* value) {
    DWORD oldProt;
    if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &oldProt)) {
        return false;
    }
    *slot = value;
    VirtualProtect(slot, sizeof(void*), oldProt, &oldProt);
    return true;
}

template <typename T>
bool HookIat(BYTE* base,
             const char* dll,
             const char* func,
             void (*hook)(),
             T* orig) {
    void** slot = FindIatSlot(base, dll, func);
    if (!slot || g_iatCount >= (int)ARRAYSIZE(g_iat)) {
        Wh_Log(L"IAT slot for %S not found", func);
        return false;
    }
    // The original is stored before the slot is switched, so a hook never
    // sees a null original.
    *orig = (T)*slot;
    if (!SetIatSlot(slot, (void*)hook)) {
        Wh_Log(L"VirtualProtect failed for %S: %u", func, GetLastError());
        return false;
    }
    g_iat[g_iatCount++] = {slot, (void*)*orig, (void*)hook};
    return true;
}

bool IsDesktopDockModule(HMODULE module) {
    WCHAR path[MAX_PATH];
    const DWORD n = GetModuleFileNameW(module, path, ARRAYSIZE(path));
    return n > 0 && n < ARRAYSIZE(path) && IsDesktopDockName(path);
}

// Caller holds g_patchLock. The patched instance is gone or was reloaded (our
// Sleep hook is not in its IAT any more): forget it, without touching its
// memory.
void ForgetStaleInstance() {
    HMODULE loaded = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT |
                               GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           (LPCWSTR)g_dd, &loaded) &&
        loaded == g_dd && IsDesktopDockModule(g_dd) &&
        *g_sleepSlot == (void*)FsvSleepThunk) {
        return;
    }
    Wh_Log(L"DesktopDock64.dll was unloaded");
    g_relActive = false;
    g_iatCount = 0;
    g_clearPatch = {};
    g_relPatch = {};
    g_dd = nullptr;
    g_ddBase = nullptr;
    g_sleepSlot = nullptr;
}

// Caller holds g_patchLock. True if DesktopDock64.dll was patched.
bool PatchLocked(HMODULE dd) {
    BYTE* base = (BYTE*)dd;
    Layout L;
    if (!FindLayout(base, &L)) {
        return false;
    }
    void* current = *L.sleepSlot;
    void* k32 =
        (void*)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "Sleep");
    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
    void* kbs = kb ? (void*)GetProcAddress(kb, "Sleep") : nullptr;
    if (!current || (current != k32 && current != kbs)) {
        Wh_Log(
            L"Sleep is already hooked by something else (%p); doing "
            L"nothing",
            current);
        return false;
    }

    // Hooks and stubs only run once the IAT and code are patched below.
    g_layout = L;
    g_fsvCopyResume = L.clearResume;
    g_fsvReleaseResume = L.relResume;
    g_ddBase = base;
    ReadModes();
    g_iatCount = 0;
    if (!HookIat(base, "kernel32.dll", "Sleep", FsvSleepThunk,
                 &g_fsvOrigSleep)) {
        g_ddBase = nullptr;
        return false;
    }
    g_sleepSlot = L.sleepSlot;
    g_dd = dd;

    if (!g_nearSlots && (L.clearLoop || L.relInit)) {
        g_nearSlots = (void**)AllocNear(L.clearLoop ? L.clearLoop : L.relInit);
        if (g_nearSlots) {
            g_nearSlots[0] = (void*)&FsvCopyTramp;
            g_nearSlots[1] = (void*)&FsvReleaseTramp;
            DWORD prot;
            VirtualProtect(g_nearSlots, 2 * sizeof(void*), PAGE_READONLY,
                           &prot);
        }
    }
    InitCodePatch(g_clearPatch, L.clearLoop, g_nearSlots);
    InitCodePatch(g_relPatch, L.relInit,
                  g_nearSlots ? g_nearSlots + 1 : nullptr);
    SetCodePatches(true);
    int hooks = 1;
    hooks +=
        HookIat(base, "user32.dll", "GetDC", FsvGetDCThunk, &g_fsvOrigGetDC);
    hooks += HookIat(base, "user32.dll", "UpdateWindow", FsvUpdateWindowThunk,
                     &g_fsvOrigUpdateWindow);
    hooks += HookIat(base, "user32.dll", "RedrawWindow", FsvRedrawWindowThunk,
                     &g_fsvOrigRedrawWindow);
    hooks += HookIat(base, "user32.dll", "GetWindowRect", FsvGetWindowRectThunk,
                     &g_fsvOrigGetWindowRect);
    hooks += HookIat(base, "user32.dll", "EqualRect", FsvEqualRectThunk,
                     &g_fsvOrigEqualRect);
    hooks += HookIat(base, "user32.dll", "PostMessageW", FsvPostMessageWThunk,
                     &g_fsvOrigPostMessageW);
    hooks += HookIat(base, "user32.dll", "SendMessageW", FsvSendMessageWThunk,
                     &g_fsvOrigSendMessageW);
    // Last: it changes behaviour.
    hooks +=
        HookIat(base, "user32.dll", "SendMessageTimeoutW",
                FsvSendMessageTimeoutWThunk, &g_fsvOrigSendMessageTimeoutW);
    Wh_Log(L"Patched: clear %d, slide start %d, hooks %d/9", g_clearPatch.on,
           g_relPatch.on, hooks);
    return true;
}

void TryPatch(HMODULE dd) {
    if (!dd || g_unloading) {
        return;
    }
    // Holds the module while it is examined and patched.
    HMODULE ref = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)dd,
                            &ref)) {
        return;
    }
    bool patched = false;
    AcquireSRWLockExclusive(&g_patchLock);
    if (g_dd) {
        ForgetStaleInstance();
    }
    if (!g_dd && ref == dd && !g_unloading && IsDesktopDockModule(dd)) {
        patched = PatchLocked(dd);
    }
    ReleaseSRWLockExclusive(&g_patchLock);
    FreeLibrary(ref);

    // Mouse moves are dropped during a slide in DispatchMessageW, hooked only
    // once a supported Fences build was found.
    if (patched && !g_dispatchHookSet.exchange(true)) {
        HMODULE u32 = GetModuleHandleW(L"user32.dll");
        void* dispatch =
            u32 ? (void*)GetProcAddress(u32, "DispatchMessageW") : nullptr;
        if (dispatch &&
            Wh_SetFunctionHook(dispatch, (void*)FsvDispatchMessageWThunk,
                               (void**)&g_fsvOrigDispatchMessageW)) {
            Wh_ApplyHookOperations();
        }
    }
}

void WaitInFlight() {
    for (int i = 0; i < 400 && g_inFlight.load() > 0; i++) {
        Sleep(5);
    }
}

void Unpatch() {
    AcquireSRWLockExclusive(&g_patchLock);
    if (g_dd) {
        ForgetStaleInstance();
    }
    if (g_dd) {
        for (int i = g_iatCount - 1; i >= 0; i--) {
            if (*g_iat[i].slot == g_iat[i].hook) {
                SetIatSlot(g_iat[i].slot, g_iat[i].orig);
            }
        }
        g_iatCount = 0;
        // No new calls reach the hooks now. Calls already doing work in one
        // (a paced wait, a drag frame's fence move) finish before the code
        // patches go: the GetDC hook can start a gesture.
        WaitInFlight();
        SetCodePatches(false);
        g_relActive = false;
        FlushDeferred();
    }
    g_dd = nullptr;
    g_sleepSlot = nullptr;
    ReleaseSRWLockExclusive(&g_patchLock);

    // A frame may still be inside a code patch stub, or a thread between a
    // thunk's first instruction and the counter.
    WaitInFlight();
    Sleep(20);
    g_ddBase = nullptr;
}

// ---------------------------------------------------------------------------
// The background thread.
// ---------------------------------------------------------------------------

HANDLE g_workerThread = nullptr;
HANDLE g_workerStop = nullptr;

// A gesture's statistics or a slide's held-back repaints still to look after.
bool WorkerBusy() {
    if (g_relActive.load()) {
        return true;
    }
    AcquireSRWLockShared(&g_deferLock);
    const bool pending = g_deferCount > 0;
    ReleaseSRWLockShared(&g_deferLock);
    AcquireSRWLockShared(&g_statsLock);
    const bool active = g_gs.active;
    ReleaseSRWLockShared(&g_statsLock);
    return pending || active;
}

DWORD WINAPI WorkerThreadProc(void*) {
    const HANDLE events[] = {g_workerStop, g_workerWake};
    DWORD timeout = INFINITE;
    for (;;) {
        const DWORD w = WaitForMultipleObjects(2, events, FALSE, timeout);
        if (w != WAIT_OBJECT_0 + 1 && w != WAIT_TIMEOUT) {
            break;
        }
        if (HMODULE dd = g_pendingDd.exchange(nullptr)) {
            TryPatch(dd);
        }
        const LONGLONG now = Qpc();
        // Safety net: a slide ended without its flush (no final placement,
        // or moves the end hook did not see). Not during a slide or drag.
        const LONGLONG lastDrag =
            std::max(g_lastDragFrameDone.load(), g_lastDragFrameStart.load());
        if (g_ddBase && now > g_relAnimUntil.load() + FromMs(150) &&
            now - lastDrag > FromMs(250)) {
            const bool wasActive = g_relActive.exchange(false);
            AcquireSRWLockShared(&g_deferLock);
            const bool pending = g_deferCount > 0;
            ReleaseSRWLockShared(&g_deferLock);
            if (wasActive || pending) {
                Wh_Log(L"Safety net: %d held-back fence repaint(s)%s",
                       FlushDeferred(),
                       wasActive ? L", slide ended without its flush" : L"");
            }
        }
        AcquireSRWLockExclusive(&g_statsLock);
        if (g_gs.active && now - g_gs.lastActivity > FromMs(400)) {
            FlushStatsLocked();
        }
        ReleaseSRWLockExclusive(&g_statsLock);
        timeout = WorkerBusy() ? 250 : INFINITE;
    }
    return 0;
}

// The worker never blocks for long, so it is waited for without a timeout.
void StopWorker() {
    if (g_workerThread) {
        SetEvent(g_workerStop);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
}

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    QueryPerformanceFrequency(&g_freq);
    g_dragPace.timer = CreatePaceTimer();
    g_relPace.timer = CreatePaceTimer();
    g_workerStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workerWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_workerStop && g_workerWake) {
        g_workerThread =
            CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    }

    HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
    void* lle = kb ? (void*)GetProcAddress(kb, "LoadLibraryExW") : nullptr;
    if (lle) {
        Wh_SetFunctionHook(lle, (void*)FsvLoadLibraryExWThunk,
                           (void**)&g_fsvOrigLoadLibraryExW);
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    TryPatch(GetModuleHandleW(L"DesktopDock64.dll"));
}

void Wh_ModSettingsChanged() {
    // Takes effect at the next drag or slide.
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    // The worker can patch a newly loaded DesktopDock64.dll and set the
    // DispatchMessageW hook, so it stops while hooks may still be set.
    g_unloading = true;
    StopWorker();
}

void Wh_ModUninit() {
    g_unloading = true;
    StopWorker();  // already stopped, unless Wh_ModBeforeUninit didn't run
    // Windhawk has already removed the LoadLibraryExW and DispatchMessageW
    // hooks. A DesktopDock64.dll load still running in one finishes first.
    for (int i = 0; i < 1000 && g_loadInFlight.load() > 0; i++) {
        Sleep(5);
    }
    Unpatch();
    // The patches are out, or their module is gone: nothing calls through the
    // slots any more.
    if (g_nearSlots && !g_clearPatch.on && !g_relPatch.on) {
        VirtualFree(g_nearSlots, 0, MEM_RELEASE);
        g_nearSlots = nullptr;
    }
    HANDLE wake = g_workerWake;
    g_workerWake = nullptr;
    if (wake) {
        CloseHandle(wake);
    }
    if (g_workerStop) {
        CloseHandle(g_workerStop);
        g_workerStop = nullptr;
    }
    for (PaceState* s : {&g_dragPace, &g_relPace}) {
        if (s->timer) {
            CloseHandle(s->timer);
            s->timer = nullptr;
        }
    }
}
