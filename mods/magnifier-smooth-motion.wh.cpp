// ==WindhawkMod==
// @id              magnifier-smooth-motion
// @name            Magnifier Smooth Motion
// @description     Restores and upgrades Windows 11 Magnifier animations with full refresh-rate VSync, sub-pixel DWM smoothness, per-monitor independent zoom support, and customizable edge-pan gap.
// @version         1.0.0
// @author          Zaid Salameh
// @github          https://github.com/zaid-a-salameh
// @license         MIT
// @include         Magnify.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Magnifier Smooth Motion

Fixes the Windows 11 Magnifier bug where enabling **"Zoom each display independently"**
breaks all animations (zoom in/out, text cursor/caret tracking, keyboard focus jumps,
and panning — even on a single monitor), and upgrades Magnifier motion to **full native
display refresh rate** with **sub-pixel precision**.

## What This Mod Does

- **Fixes Broken Per-Monitor Animations:** Restores smooth zoom in/out, text cursor
  (caret) tracking, keyboard focus transitions, and hotkey panning when Windows 11's
  *"Zoom each display independently"* setting is enabled.
- **Full Native Refresh Rate (`DwmFlush` VSync):** Synchronizes viewport updates directly
  with your display's actual refresh rate (60Hz, 120Hz, 144Hz, 165Hz, 240Hz+) for
  noticeably smoother motion than Magnifier's built-in animation engine.
- **Sub-Pixel Smoothness (`double` Precision):** Feeds double-precision coordinates
  directly to DWM's per-monitor compositor API (`SetMagnificationDesktopMonitorTransformList`)
  instead of integer pixel offsets, eliminating stair-stepping micro-stutter at high
  magnification levels.
- **Zero Focal-Point Drift:** Interpolates in inverse-scale (`1/scale`) space together
  with `(offsetX, offsetY)` so the cursor or text anchor stays locked in place while
  zooming in and out.
- **Customizable Edge-Pan Gap:** Lets you configure how close the mouse cursor gets to
  the viewport edge before Magnifier starts panning (0% to 50%, replacing Windows'
  hardcoded 15%), and optionally removes Windows' built-in 6px minimum step jump near
  edges.
- **Zero Idle CPU Usage:** The VSync pacer sleeps completely whenever all displays are
  settled.

## Requirements

- **Windows 11** with the **"Zoom each display independently"** Magnifier feature
  enabled (*Settings > Accessibility > Magnifier > Multiple display controls > Zoom each
  display independently*).

## Settings Overview

- **Animation curve:** Choose between *Smooth Ease-Out (Exponential)*, *Critically Damped
  Spring* (especially fluid on 120Hz+ monitors), or *Cubic Ease-Out*.
- **Zoom animation duration (ms):** Controls zoom in/out smoothness (default `200`).
- **Caret / Focus / Pan animation duration (ms):** Controls text cursor, keyboard focus,
  and hotkey pan smoothness (default `160`).
- **Mouse panning smoothness (ms):** Subtle glide when moving the mouse (default `35`;
  set to `0` for raw instant mouse tracking).
- **Edge pan gap (%):** Distance from the screen edge before panning starts (`0%` =
  touches edge, `15%` = Windows default, `25-35%` = wide breathing room, `50%` = keeps
  cursor centered).
- **Smooth micro-steps near screen edges:** Removes Windows' 6px minimum jump when moving
  slowly near edges.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- animationCurve: easeOut
  $name: Animation curve
  $description: Interpolation curve used for zoom and viewport transitions.
  $options:
  - easeOut: Smooth Ease-Out (Exponential - snappy & interruptible)
  - spring: Critically Damped Spring (Fluid start & stop, no overshoot)
  - cubic: Cubic Ease-Out (Fixed duration)
- zoomDurationMs: 200
  $name: Zoom animation duration (ms)
  $description: Smoothness duration for zooming in and out (50 - 1000 ms).
- caretPanDurationMs: 160
  $name: Caret / Focus / Pan animation duration (ms)
  $description: Smoothness duration for text cursor tracking, keyboard focus jumps, and hotkey panning (0 - 1000 ms).
- mouseSmoothMs: 35
  $name: Mouse panning smoothness (ms)
  $description: Subtle smoothing when panning with the mouse (0 = raw instant movement, 35 = silky glide, up to 300 ms).
- edgePanMarginPercent: 15
  $name: Edge pan gap (%)
  $description: Gap between the mouse cursor and the viewport edge before Magnifier starts moving (0% = touches edge, 15% = Windows default, 30% = wide breathing room, 50% = keeps cursor centered).
- removeEdgePanStepJump: true
  $name: Smooth micro-steps near screen edges
  $description: Removes Windows' built-in 6px minimum step jump when panning slowly near edges for smooth pixel-by-pixel motion.
- animateZoomOutTo100: true
  $name: Smoothly animate zooming back out to 100%
  $description: When enabled, zooming down to 100% animates smoothly instead of snapping immediately.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <windows.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <optional>
#include <thread>
#include <unordered_map>
#include <vector>

EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISMOD reinterpret_cast<HINSTANCE>(&__ImageBase)

// -----------------------------------------------------------------------------
// Windows 11 Per-Monitor Magnification Structures & API Signatures
// -----------------------------------------------------------------------------

struct DWM_MONITOR_MAG_TRANSFORM {
    HMONITOR hMonitor;  // +0x00
    double scaleX;      // +0x08
    double scaleY;      // +0x10
    double offsetX;     // +0x18
    double offsetY;     // +0x20
};
static_assert(sizeof(DWM_MONITOR_MAG_TRANSFORM) == 40,
              "DWM_MONITOR_MAG_TRANSFORM must be 40 bytes");

struct MAG_MONITOR_TRANSFORM {
    HMONITOR hMonitor;  // +0x00
    float magLevel;     // +0x08
    int xOffset;        // +0x0C
    int yOffset;        // +0x10
    uint32_t padding;   // +0x14
};
static_assert(sizeof(MAG_MONITOR_TRANSFORM) == 24,
              "MAG_MONITOR_TRANSFORM must be 24 bytes");

using SetMagnificationDesktopMonitorTransformList_t =
    BOOL(WINAPI*)(UINT count, const DWM_MONITOR_MAG_TRANSFORM* pTransforms);

using MagSetFullscreenTransformForMonitors_t =
    BOOL(WINAPI*)(UINT count, const MAG_MONITOR_TRANSFORM* pTransforms);

using MagGetFullscreenTransformForMonitor_t =
    BOOL(WINAPI*)(HMONITOR hMonitor,
                  float* pMagLevel,
                  int* pxOffset,
                  int* pyOffset);

using MagUninitialize_t = BOOL(WINAPI*)();

using EdgePan_t = int(__cdecl*)(int currentOffset,
                                int targetPos,
                                int monitorSize,
                                int viewportSize);

// -----------------------------------------------------------------------------
// Constants
// -----------------------------------------------------------------------------

constexpr UINT kMsgAnimTick = WM_APP + 0x41;
constexpr UINT kMsgFlushAndDestroy = WM_APP + 0x42;
constexpr UINT_PTR kWatchdogTimerId = 0x51A7;
constexpr UINT kWatchdogIntervalMs = 50;
constexpr PCWSTR kMsgWindowClass = L"WhMagnifierSmoothMotionMsgWnd";

// -----------------------------------------------------------------------------
// Settings
// -----------------------------------------------------------------------------

enum class AnimationCurve {
    EaseOut,
    Spring,
    Cubic,
};

struct ModSettings {
    AnimationCurve curve = AnimationCurve::EaseOut;
    int zoomDurationMs = 200;
    int caretPanDurationMs = 160;
    int mouseSmoothMs = 35;
    bool animateZoomOutTo100 = true;
};

// -----------------------------------------------------------------------------
// Per-Monitor Animation State
// -----------------------------------------------------------------------------

struct MonitorAnimState {
    // Current visual state displayed by DWM (stored in inverse-scale space).
    double curInvS = 1.0;
    double curX = 0.0;
    double curY = 0.0;

    // Target state requested by Magnify.exe.
    double targetInvS = 1.0;
    double targetX = 0.0;
    double targetY = 0.0;

    // Velocities for critically damped spring curve.
    double velInvS = 0.0;
    double velX = 0.0;
    double velY = 0.0;

    // Start snapshot for timed cubic ease-out curve.
    double startInvS = 1.0;
    double startX = 0.0;
    double startY = 0.0;
    double elapsedSec = 0.0;

    // Active animation durations in seconds.
    double scaleDurationSec = 0.20;
    double panDurationSec = 0.16;

    // Cached monitor dimensions in physical pixels for safe bounds clamping.
    double monWidth = 0.0;
    double monHeight = 0.0;
    double lastMonQuerySec = -10.0;

    bool animating = false;
    bool hasAppliedOnce = false;
};

// -----------------------------------------------------------------------------
// Globals
// -----------------------------------------------------------------------------

SetMagnificationDesktopMonitorTransformList_t
    g_origSetDesktopMonitorTransformList = nullptr;
MagSetFullscreenTransformForMonitors_t
    g_origMagSetFullscreenTransformForMonitors = nullptr;
MagGetFullscreenTransformForMonitor_t
    g_pfnMagGetFullscreenTransformForMonitor = nullptr;
MagUninitialize_t g_origMagUninitialize = nullptr;
EdgePan_t g_origEdgePan = nullptr;

// Use [[clang::no_destroy]] for synchronization primitives, monitor state map,
// and the pacer thread so process exit (where Windhawk does not call
// Wh_ModBeforeUninit/Wh_ModUninit) never triggers std::terminate() or destroys
// objects still referenced by the pacer thread during OS process teardown.
[[clang::no_destroy]] std::mutex g_mutex;
[[clang::no_destroy]] std::condition_variable g_cv;
[[clang::no_destroy]] std::unordered_map<HMONITOR, MonitorAnimState> g_monitors;
ModSettings g_settings;

std::atomic<int> g_edgePanMarginPercent{15};
std::atomic<bool> g_removeEdgePanStepJump{true};

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_tickPosted{false};
std::atomic<bool> g_fallbackPassthrough{false};
[[clang::no_destroy]] std::optional<std::thread> g_vsyncThread;

// Message-only window owned by Magnify.exe's UI thread so all DWM magnification
// syscalls execute strictly on the thread that owns the magnification context.
std::atomic<HWND> g_msgHwnd{nullptr};
std::atomic<DWORD> g_uiThreadId{0};
bool g_wndClassRegistered = false;
double g_lastStepSec = 0.0;
bool g_watchdogTimerActive = false;

// Protected by g_mutex.
POINT g_lastCursorPos = {0, 0};
bool g_hasLastCursorPos = false;
double g_lastCursorMoveSec = 0.0;

// Thread-local guards distinguishing Magnification.dll updates from direct
// reset calls and from our own UI-thread animation commits.
thread_local int t_magDllCallDepth = 0;
thread_local bool t_inInternalCommit = false;

// -----------------------------------------------------------------------------
// Timing & Math Helpers
// -----------------------------------------------------------------------------

double GetNowSeconds() {
    static const LARGE_INTEGER kFreq = []() {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) /
           static_cast<double>(kFreq.QuadPart);
}

void RefreshMonitorBoundsIfNeeded(HMONITOR hMon,
                                  MonitorAnimState& state,
                                  double nowSec) {
    if (state.monWidth > 0.0 && state.monHeight > 0.0 &&
        (nowSec - state.lastMonQuerySec) < 2.0) {
        return;
    }

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        state.monWidth =
            static_cast<double>(mi.rcMonitor.right - mi.rcMonitor.left);
        state.monHeight =
            static_cast<double>(mi.rcMonitor.bottom - mi.rcMonitor.top);
        state.lastMonQuerySec = nowSec;
    }
}

DWM_MONITOR_MAG_TRANSFORM BuildClampedDwmTransform(
    HMONITOR hMon,
    const MonitorAnimState& state) {
    double invS = std::clamp(state.curInvS, 1.0 / 4096.0, 1.0);
    double scale = 1.0 / invS;
    double outX = state.curX;
    double outY = state.curY;

    if (scale <= 1.00025) {
        scale = 1.0;
        outX = 0.0;
        outY = 0.0;
    } else if (state.monWidth > 0.0 && state.monHeight > 0.0 &&
               state.targetX >= 0.0 && state.targetY >= 0.0) {
        double maxX = std::max(0.0, state.monWidth * (1.0 - invS));
        double maxY = std::max(0.0, state.monHeight * (1.0 - invS));
        outX = std::clamp(outX, 0.0, maxX);
        outY = std::clamp(outY, 0.0, maxY);
    }

    DWM_MONITOR_MAG_TRANSFORM out{};
    out.hMonitor = hMon;
    out.scaleX = scale;
    out.scaleY = scale;
    out.offsetX = outX;
    out.offsetY = outY;
    return out;
}

void StepCriticallyDampedSpring(double& cur,
                                double& vel,
                                double target,
                                double omega,
                                double dt) {
    double d = cur - target;
    double expTerm = std::exp(-omega * dt);
    double c2 = vel + omega * d;
    cur = target + (d + c2 * dt) * expTerm;
    vel = (vel - omega * c2 * dt) * expTerm;
}

bool StepMonitorState(MonitorAnimState& st, AnimationCurve curve, double dt) {
    if (!st.animating) {
        return false;
    }

    bool scaleActive = std::fabs(st.curInvS - st.targetInvS) > 1e-5 ||
                       std::fabs(st.velInvS) > 1e-4;
    double effectivePanDur =
        scaleActive ? st.scaleDurationSec : st.panDurationSec;

    if (curve == AnimationCurve::EaseOut) {
        double tauScale = std::max(st.scaleDurationSec / 4.6, 0.004);
        double alphaScale = 1.0 - std::exp(-dt / tauScale);

        double alphaPan = 1.0;
        if (effectivePanDur > 0.001) {
            double tauPan = std::max(effectivePanDur / 4.6, 0.004);
            alphaPan = 1.0 - std::exp(-dt / tauPan);
        }

        // Lock pan alpha to scale alpha while zooming so the zoom anchor stays
        // mathematically stationary with zero drift.
        if (scaleActive) {
            alphaPan = alphaScale;
        }

        st.curInvS += (st.targetInvS - st.curInvS) * alphaScale;
        st.curX += (st.targetX - st.curX) * alphaPan;
        st.curY += (st.targetY - st.curY) * alphaPan;
        st.velInvS = 0.0;
        st.velX = 0.0;
        st.velY = 0.0;
    } else if (curve == AnimationCurve::Spring) {
        double durScale = std::max(st.scaleDurationSec, 0.02);
        double omegaScale = 6.5 / durScale;

        double durPan =
            scaleActive ? durScale : std::max(effectivePanDur, 0.015);
        double omegaPan = 6.5 / durPan;

        StepCriticallyDampedSpring(st.curInvS, st.velInvS, st.targetInvS,
                                   omegaScale, dt);
        if (!scaleActive && effectivePanDur <= 0.001) {
            st.curX = st.targetX;
            st.curY = st.targetY;
            st.velX = 0.0;
            st.velY = 0.0;
        } else {
            StepCriticallyDampedSpring(st.curX, st.velX, st.targetX, omegaPan,
                                       dt);
            StepCriticallyDampedSpring(st.curY, st.velY, st.targetY, omegaPan,
                                       dt);
        }
    } else {
        double dur = scaleActive ? st.scaleDurationSec : effectivePanDur;
        if (dur <= 0.001) {
            st.curInvS = st.targetInvS;
            st.curX = st.targetX;
            st.curY = st.targetY;
        } else {
            st.elapsedSec += dt;
            double u = std::clamp(st.elapsedSec / dur, 0.0, 1.0);
            double invU = 1.0 - u;
            double p = 1.0 - invU * invU * invU;
            st.curInvS = st.startInvS + (st.targetInvS - st.startInvS) * p;
            st.curX = st.startX + (st.targetX - st.startX) * p;
            st.curY = st.startY + (st.targetY - st.startY) * p;
        }
        st.velInvS = 0.0;
        st.velX = 0.0;
        st.velY = 0.0;
    }

    bool converged = std::fabs(st.curInvS - st.targetInvS) < 1.5e-4 &&
                     std::fabs(st.curX - st.targetX) < 0.2 &&
                     std::fabs(st.curY - st.targetY) < 0.2;

    if (converged && curve == AnimationCurve::Spring) {
        converged = std::fabs(st.velInvS) < 2e-3 &&
                    std::fabs(st.velX) < 3.0 &&
                    std::fabs(st.velY) < 3.0;
    }

    if (converged) {
        st.curInvS = st.targetInvS;
        st.curX = st.targetX;
        st.curY = st.targetY;
        st.velInvS = 0.0;
        st.velX = 0.0;
        st.velY = 0.0;
        st.animating = false;
    }

    st.hasAppliedOnce = true;
    return true;
}

BOOL CommitTransformsOnCurrentThread(
    const std::vector<DWM_MONITOR_MAG_TRANSFORM>& batch) {
    if (batch.empty() || !g_origSetDesktopMonitorTransformList) {
        return TRUE;
    }

    t_inInternalCommit = true;
    SetLastError(0);
    BOOL ok = g_origSetDesktopMonitorTransformList(
        static_cast<UINT>(batch.size()), batch.data());
    DWORD err = ok ? 0 : GetLastError();
    t_inInternalCommit = false;

    if (!ok) {
        Wh_Log(
            L"SetMagnificationDesktopMonitorTransformList failed on tid=%lu "
            L"err=%lu (count=%zu, scale=%.3f, off=(%.1f,%.1f))",
            GetCurrentThreadId(), err, batch.size(), batch[0].scaleX,
            batch[0].offsetX, batch[0].offsetY);
    }
    return ok;
}

// Must be called on Magnify.exe's UI thread.
void FlushAllPendingTargetsOnUIThread() {
    std::vector<DWM_MONITOR_MAG_TRANSFORM> batch;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        double nowSec = GetNowSeconds();
        for (auto& kv : g_monitors) {
            HMONITOR hMon = kv.first;
            MonitorAnimState& st = kv.second;
            if (st.animating) {
                st.curInvS = st.targetInvS;
                st.curX = st.targetX;
                st.curY = st.targetY;
                st.velInvS = 0.0;
                st.velX = 0.0;
                st.velY = 0.0;
                st.animating = false;
                RefreshMonitorBoundsIfNeeded(hMon, st, nowSec);
                batch.push_back(BuildClampedDwmTransform(hMon, st));
            }
        }
    }

    if (g_watchdogTimerActive) {
        HWND hwnd = g_msgHwnd.load(std::memory_order_acquire);
        if (hwnd) {
            KillTimer(hwnd, kWatchdogTimerId);
        }
        g_watchdogTimerActive = false;
    }
    g_tickPosted.store(false, std::memory_order_release);

    CommitTransformsOnCurrentThread(batch);
}

// Runs strictly on Magnify.exe's UI thread when triggered by VSync or timer.
void StepAndCommitAnimationFrameOnUIThread(HWND hwnd) {
    double nowSec = GetNowSeconds();
    double dt = (g_lastStepSec > 0.0) ? (nowSec - g_lastStepSec) : 0.008;
    if (dt < 0.001) {
        return;
    }
    dt = std::clamp(dt, 0.001, 0.05);
    g_lastStepSec = nowSec;

    std::vector<DWM_MONITOR_MAG_TRANSFORM> batch;
    bool stillAnimating = false;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        AnimationCurve curve = g_settings.curve;

        for (auto& kv : g_monitors) {
            HMONITOR hMon = kv.first;
            MonitorAnimState& st = kv.second;
            if (!st.animating) {
                continue;
            }

            RefreshMonitorBoundsIfNeeded(hMon, st, nowSec);
            if (StepMonitorState(st, curve, dt)) {
                batch.push_back(BuildClampedDwmTransform(hMon, st));
            }
            if (st.animating) {
                stillAnimating = true;
            }
        }
    }

    if (!batch.empty()) {
        if (!CommitTransformsOnCurrentThread(batch)) {
            g_fallbackPassthrough.store(true, std::memory_order_release);
            FlushAllPendingTargetsOnUIThread();
            return;
        }
    }

    if (!stillAnimating) {
        if (g_watchdogTimerActive) {
            KillTimer(hwnd, kWatchdogTimerId);
            g_watchdogTimerActive = false;
        }
        g_lastStepSec = 0.0;
    }
}

// -----------------------------------------------------------------------------
// UI-Thread Message-Only Window (Owns All DWM Commits)
// -----------------------------------------------------------------------------

LRESULT CALLBACK AnimMsgWndProc(HWND hwnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    if (msg == kMsgAnimTick) {
        g_tickPosted.store(false, std::memory_order_release);
        if (!g_unloading.load(std::memory_order_acquire)) {
            StepAndCommitAnimationFrameOnUIThread(hwnd);
        }
        return 0;
    }

    if (msg == WM_TIMER && wParam == kWatchdogTimerId) {
        if (!g_unloading.load(std::memory_order_acquire)) {
            // Watchdog only fires a fallback step if VSync ticks stalled
            // (e.g., DwmFlush unavailable during RDP/driver reset), avoiding
            // mid-frame timer jitter during normal VSync-paced operation.
            double nowSec = GetNowSeconds();
            if (g_lastStepSec <= 0.0 || (nowSec - g_lastStepSec) >= 0.045) {
                g_tickPosted.store(false, std::memory_order_release);
                StepAndCommitAnimationFrameOnUIThread(hwnd);
            }
        }
        return 0;
    }

    if (msg == kMsgFlushAndDestroy) {
        FlushAllPendingTargetsOnUIThread();
        HWND expected = hwnd;
        g_msgHwnd.compare_exchange_strong(expected, nullptr,
                                          std::memory_order_acq_rel);
        if (g_uiThreadId.load(std::memory_order_acquire) ==
            GetCurrentThreadId()) {
            g_uiThreadId.store(0, std::memory_order_release);
        }
        DestroyWindow(hwnd);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Must be called on Magnify.exe's UI thread.
HWND EnsureMessageWindowOnCurrentThread() {
    DWORD curTid = GetCurrentThreadId();
    HWND existing = g_msgHwnd.load(std::memory_order_acquire);
    if (existing && IsWindow(existing)) {
        if (g_uiThreadId.load(std::memory_order_acquire) == curTid) {
            return existing;
        }
        // Magnify.exe switched UI threads; destroy the previous window
        // synchronously so it cannot outlive the mod or leak its class.
        SendMessageW(existing, kMsgFlushAndDestroy, 0, 0);
        g_msgHwnd.store(nullptr, std::memory_order_release);
        g_tickPosted.store(false, std::memory_order_release);
    }

    if (!g_wndClassRegistered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = AnimMsgWndProc;
        wc.hInstance = HINST_THISMOD;
        wc.lpszClassName = kMsgWindowClass;
        if (!RegisterClassExW(&wc)) {
            Wh_Log(L"RegisterClassExW failed on tid=%lu err=%lu", curTid,
                   GetLastError());
            return nullptr;
        }
        g_wndClassRegistered = true;
    }

    HWND hwnd = CreateWindowExW(0, kMsgWindowClass, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, HINST_THISMOD, nullptr);
    if (hwnd) {
        g_uiThreadId.store(curTid, std::memory_order_release);
        g_tickPosted.store(false, std::memory_order_release);
        g_msgHwnd.store(hwnd, std::memory_order_release);
        Wh_Log(L"Created UI-thread animation dispatch window 0x%p on tid=%lu",
               hwnd, curTid);
    } else {
        Wh_Log(L"Failed to create message window on tid=%lu err=%lu", curTid,
               GetLastError());
    }
    return hwnd;
}

// -----------------------------------------------------------------------------
// Lightweight VSync Pacer Thread (ONLY calls DwmFlush + PostMessageW)
// -----------------------------------------------------------------------------

void VSyncPacerThreadProc() {

    while (!g_unloading.load(std::memory_order_acquire)) {
        {
            std::unique_lock<std::mutex> lock(g_mutex);
            g_cv.wait(lock, []() {
                if (g_unloading.load(std::memory_order_acquire)) {
                    return true;
                }
                for (const auto& kv : g_monitors) {
                    if (kv.second.animating) {
                        return true;
                    }
                }
                return false;
            });

            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }
        }

        while (!g_unloading.load(std::memory_order_acquire)) {
            HRESULT hr = DwmFlush();
            if (FAILED(hr)) {
                Sleep(8);
            }

            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }

            bool anyActive = false;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                for (const auto& kv : g_monitors) {
                    if (kv.second.animating) {
                        anyActive = true;
                        break;
                    }
                }
            }

            if (!anyActive) {
                break;
            }

            HWND hwnd = g_msgHwnd.load(std::memory_order_acquire);
            if (hwnd) {
                if (!g_tickPosted.exchange(true, std::memory_order_acq_rel)) {
                    if (!PostMessageW(hwnd, kMsgAnimTick, 0, 0)) {
                        g_tickPosted.store(false, std::memory_order_release);
                    }
                }
            }
        }
    }
}

void StopPacerAndDestroyWindow() {
    g_unloading.store(true, std::memory_order_release);
    g_cv.notify_all();
    if (g_vsyncThread && g_vsyncThread->joinable()) {
        g_vsyncThread->join();
    }
    g_vsyncThread.reset();

    HWND hwnd = g_msgHwnd.load(std::memory_order_acquire);
    if (hwnd && IsWindow(hwnd)) {
        // Destroy synchronously on the UI thread before UnregisterClassW runs
        // so the window and its WndProc cannot outlive the unloaded mod image.
        SendMessageW(hwnd, kMsgFlushAndDestroy, 0, 0);
    }
}

// -----------------------------------------------------------------------------
// Hook Implementations
// -----------------------------------------------------------------------------

BOOL WINAPI Hook_MagSetFullscreenTransformForMonitors(
    UINT count,
    const MAG_MONITOR_TRANSFORM* pTransforms) {
    struct ScopeCounter {
        ScopeCounter() { ++t_magDllCallDepth; }
        ~ScopeCounter() { --t_magDllCallDepth; }
    } scope;

    return g_origMagSetFullscreenTransformForMonitors(count, pTransforms);
}

BOOL WINAPI Hook_SetMagnificationDesktopMonitorTransformList(
    UINT count,
    const DWM_MONITOR_MAG_TRANSFORM* pTransforms) {
    if (!g_origSetDesktopMonitorTransformList) {
        return FALSE;
    }

    if (t_inInternalCommit ||
        g_fallbackPassthrough.load(std::memory_order_acquire) ||
        g_unloading.load(std::memory_order_acquire) ||
        pTransforms == nullptr || count == 0) {
        return g_origSetDesktopMonitorTransformList(count, pTransforms);
    }

    // Direct call from Magnify.exe (not via Magnification.dll Ord 101) — e.g.,
    // ResetPerMonitorTransformsForMonitors on exit, hotplug, or toggle off.
    if (t_magDllCallDepth <= 0) {
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            for (UINT i = 0; i < count; ++i) {
                const auto& t = pTransforms[i];
                auto it = g_monitors.find(t.hMonitor);
                if (it != g_monitors.end()) {
                    if (t.scaleX <= 1.00025) {
                        g_monitors.erase(it);
                    } else {
                        double s = std::clamp(t.scaleX, 1.0, 4096.0);
                        double invS = 1.0 / s;
                        it->second.curInvS = invS;
                        it->second.curX = t.offsetX;
                        it->second.curY = t.offsetY;
                        it->second.targetInvS = invS;
                        it->second.targetX = t.offsetX;
                        it->second.targetY = t.offsetY;
                        it->second.velInvS = 0.0;
                        it->second.velX = 0.0;
                        it->second.velY = 0.0;
                        it->second.animating = false;
                        it->second.hasAppliedOnce = true;
                    }
                }
            }
        }
        return g_origSetDesktopMonitorTransformList(count, pTransforms);
    }

    HWND msgHwnd = EnsureMessageWindowOnCurrentThread();
    if (!msgHwnd) {
        return g_origSetDesktopMonitorTransformList(count, pTransforms);
    }

    double nowSec = GetNowSeconds();
    POINT curPt{};
    bool hasCurPt = GetPhysicalCursorPos(&curPt) != FALSE;

    std::vector<DWM_MONITOR_MAG_TRANSFORM> immediateBatch;
    bool wakeAnim = false;

    {
        std::lock_guard<std::mutex> lock(g_mutex);

        double cursorDist = 0.0;
        bool cursorMovedNow = false;
        if (hasCurPt) {
            if (g_hasLastCursorPos) {
                double dx = static_cast<double>(curPt.x - g_lastCursorPos.x);
                double dy = static_cast<double>(curPt.y - g_lastCursorPos.y);
                cursorDist = std::hypot(dx, dy);
                if (cursorDist > 0.5) {
                    cursorMovedNow = true;
                    g_lastCursorMoveSec = nowSec;
                }
            } else {
                g_lastCursorMoveSec = nowSec;
            }
            g_lastCursorPos = curPt;
            g_hasLastCursorPos = true;
        }
        double msSinceCursorMoved = (nowSec - g_lastCursorMoveSec) * 1000.0;

        for (UINT i = 0; i < count; ++i) {
            const auto& in = pTransforms[i];
            HMONITOR hMon = in.hMonitor;
            if (!hMon) {
                continue;
            }

            double newScale = std::clamp(in.scaleX, 1.0, 4096.0);
            double newInvS = 1.0 / newScale;
            double newX = (newScale <= 1.00025) ? 0.0 : in.offsetX;
            double newY = (newScale <= 1.00025) ? 0.0 : in.offsetY;

            auto it = g_monitors.find(hMon);
            if (it == g_monitors.end()) {
                MonitorAnimState initSt{};
                RefreshMonitorBoundsIfNeeded(hMon, initSt, nowSec);

                float existingScale = 1.0f;
                int existingX = 0;
                int existingY = 0;
                if (g_pfnMagGetFullscreenTransformForMonitor &&
                    g_pfnMagGetFullscreenTransformForMonitor(
                        hMon, &existingScale, &existingX, &existingY) &&
                    existingScale >= 1.0f && existingScale <= 4096.0f) {
                    initSt.curInvS = 1.0 / static_cast<double>(existingScale);
                    initSt.curX = static_cast<double>(existingX);
                    initSt.curY = static_cast<double>(existingY);
                } else {
                    initSt.curInvS = 1.0;
                    initSt.curX = 0.0;
                    initSt.curY = 0.0;
                }

                initSt.targetInvS = initSt.curInvS;
                initSt.targetX = initSt.curX;
                initSt.targetY = initSt.curY;
                it = g_monitors.emplace(hMon, initSt).first;
            }

            MonitorAnimState& st = it->second;
            RefreshMonitorBoundsIfNeeded(hMon, st, nowSec);

            bool targetChanged = std::fabs(newInvS - st.targetInvS) > 1e-6 ||
                                 std::fabs(newX - st.targetX) > 0.25 ||
                                 std::fabs(newY - st.targetY) > 0.25;

            if (!targetChanged) {
                if (!st.animating && !st.hasAppliedOnce) {
                    st.curInvS = newInvS;
                    st.curX = newX;
                    st.curY = newY;
                    st.hasAppliedOnce = true;
                    immediateBatch.push_back(
                        BuildClampedDwmTransform(hMon, st));
                }
                continue;
            }

            bool scaleTargetChanged =
                std::fabs(newInvS - st.targetInvS) > 1e-5;
            bool scaleStillAnimating =
                std::fabs(st.curInvS - st.targetInvS) > 3e-4;
            double offsetDelta =
                std::hypot(newX - st.targetX, newY - st.targetY);

            bool isZoomChange = scaleTargetChanged;
            bool isMouseStationary =
                (!cursorMovedNow && msSinceCursorMoved > 45.0);
            bool isLargeJump =
                (offsetDelta > 90.0 && offsetDelta > cursorDist * 3.0);

            int chosenDurationMs = g_settings.mouseSmoothMs;
            if (isZoomChange) {
                if (!g_settings.animateZoomOutTo100 && newScale <= 1.00025) {
                    chosenDurationMs = 0;
                } else {
                    chosenDurationMs = g_settings.zoomDurationMs;
                }
            } else if (isMouseStationary || isLargeJump) {
                chosenDurationMs = g_settings.caretPanDurationMs;
            }

            if (!isZoomChange && scaleStillAnimating) {
                st.targetX = newX;
                st.targetY = newY;
                if (g_settings.curve == AnimationCurve::Cubic) {
                    st.startInvS = st.curInvS;
                    st.startX = st.curX;
                    st.startY = st.curY;
                    st.elapsedSec = 0.0;
                }
                st.animating = true;
                wakeAnim = true;
                continue;
            }

            if (chosenDurationMs <= 0 && !st.animating) {
                st.curInvS = newInvS;
                st.curX = newX;
                st.curY = newY;
                st.targetInvS = newInvS;
                st.targetX = newX;
                st.targetY = newY;
                st.velInvS = 0.0;
                st.velX = 0.0;
                st.velY = 0.0;
                st.hasAppliedOnce = true;
                immediateBatch.push_back(BuildClampedDwmTransform(hMon, st));
                continue;
            }

            st.targetInvS = newInvS;
            st.targetX = newX;
            st.targetY = newY;

            double durSec = std::max(
                static_cast<double>(chosenDurationMs) / 1000.0, 0.001);
            if (isZoomChange) {
                st.scaleDurationSec = durSec;
                st.panDurationSec = durSec;
            } else {
                st.panDurationSec = durSec;
            }

            if (g_settings.curve == AnimationCurve::Cubic) {
                st.startInvS = st.curInvS;
                st.startX = st.curX;
                st.startY = st.curY;
                st.elapsedSec = 0.0;
            }

            st.animating = true;
            wakeAnim = true;
        }
    }

    if (!immediateBatch.empty()) {
        BOOL ok = CommitTransformsOnCurrentThread(immediateBatch);
        if (!ok && !wakeAnim) {
            return FALSE;
        }
    }

    if (wakeAnim) {
        if (g_lastStepSec <= 0.0) {
            g_lastStepSec = nowSec;
        }
        if (!g_watchdogTimerActive) {
            SetTimer(msgHwnd, kWatchdogTimerId, kWatchdogIntervalMs, nullptr);
            g_watchdogTimerActive = true;
        }
        g_cv.notify_one();
        if (!g_tickPosted.exchange(true, std::memory_order_acq_rel)) {
            if (!PostMessageW(msgHwnd, kMsgAnimTick, 0, 0)) {
                g_tickPosted.store(false, std::memory_order_release);
            }
        }
    }

    return TRUE;
}

BOOL WINAPI Hook_MagUninitialize() {
    if (!g_unloading.load(std::memory_order_acquire)) {
        HWND hwnd = g_msgHwnd.load(std::memory_order_acquire);
        if (hwnd &&
            GetCurrentThreadId() ==
                g_uiThreadId.load(std::memory_order_acquire)) {
            FlushAllPendingTargetsOnUIThread();
        }
        std::lock_guard<std::mutex> lock(g_mutex);
        g_monitors.clear();
    }
    return g_origMagUninitialize();
}

// Reimplementation verified against Windows 11 Build 26300
// FullscreenMagnifier::EdgePan, which uses a hardcoded 15% margin
// ((viewportSize * 15) / 100) and a minimum 6px step when 1 <= |delta| <= 5.
int __cdecl Hook_EdgePan(int currentOffset,
                         int targetPos,
                         int monitorSize,
                         int viewportSize) {
    int marginPct =
        std::clamp(g_edgePanMarginPercent.load(std::memory_order_relaxed), 0,
                   50);
    bool removeStepJump =
        g_removeEdgePanStepJump.load(std::memory_order_relaxed);

    // When configured to stock Windows defaults, forward directly to the
    // original implementation.
    if (marginPct == 15 && !removeStepJump && g_origEdgePan) {
        return g_origEdgePan(currentOffset, targetPos, monitorSize,
                             viewportSize);
    }

    if (viewportSize <= 0 || monitorSize <= viewportSize) {
        return 0;
    }

    int maxOffset = monitorSize - viewportSize;
    int margin = (viewportSize * marginPct) / 100;

    // Keep raw relative position unclamped before margin check so 0% gap
    // still pans cleanly when the cursor pushes past the viewport edge.
    int rawRel = targetPos - currentOffset;

    int delta = 0;
    if (rawRel < margin) {
        delta = rawRel - margin;
    } else if (rawRel > viewportSize - margin) {
        delta = rawRel - (viewportSize - margin);
    }

    // Only apply Windows' 6px minimum step below 45% margin; near 50%
    // (centered mode), forcing a 6px step overshoots past center and causes
    // back-and-forth oscillation.
    if (!removeStepJump && marginPct < 45) {
        if (delta >= 1 && delta <= 5) {
            delta = 6;
        } else if (delta <= -1 && delta >= -5) {
            delta = -6;
        }
    }

    return std::clamp(currentOffset + delta, 0, maxOffset);
}

// -----------------------------------------------------------------------------
// Settings Loader
// -----------------------------------------------------------------------------

void LoadSettings() {
    ModSettings s{};

    auto curveSetting = WindhawkUtils::StringSetting::make(L"animationCurve");
    if (wcscmp(curveSetting.get(), L"spring") == 0) {
        s.curve = AnimationCurve::Spring;
    } else if (wcscmp(curveSetting.get(), L"cubic") == 0) {
        s.curve = AnimationCurve::Cubic;
    } else {
        s.curve = AnimationCurve::EaseOut;
    }

    s.zoomDurationMs = std::clamp(Wh_GetIntSetting(L"zoomDurationMs"), 50, 1000);
    s.caretPanDurationMs =
        std::clamp(Wh_GetIntSetting(L"caretPanDurationMs"), 0, 1000);
    s.mouseSmoothMs = std::clamp(Wh_GetIntSetting(L"mouseSmoothMs"), 0, 300);
    s.animateZoomOutTo100 = Wh_GetIntSetting(L"animateZoomOutTo100") != 0;

    int edgeMarginPct =
        std::clamp(Wh_GetIntSetting(L"edgePanMarginPercent"), 0, 50);
    bool removeStepJump = Wh_GetIntSetting(L"removeEdgePanStepJump") != 0;
    g_edgePanMarginPercent.store(edgeMarginPct, std::memory_order_relaxed);
    g_removeEdgePanStepJump.store(removeStepJump, std::memory_order_relaxed);

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_settings = s;
    }

    Wh_Log(
        L"Settings loaded: curve=%d zoom=%dms caret=%dms mouse=%dms "
        L"edgeGap=%d%% smoothSteps=%d anim100=%d",
        static_cast<int>(s.curve), s.zoomDurationMs, s.caretPanDurationMs,
        s.mouseSmoothMs, edgeMarginPct, removeStepJump ? 1 : 0,
        s.animateZoomOutTo100 ? 1 : 0);
}

// -----------------------------------------------------------------------------
// Windhawk Lifecycle Entry Points
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Magnifier Smooth Motion...");

    g_unloading.store(false, std::memory_order_release);
    g_fallbackPassthrough.store(false, std::memory_order_release);
    LoadSettings();

    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (!hUser32) {
        Wh_Log(L"Failed to get user32.dll handle");
        return FALSE;
    }

    auto pfnSetMonitorTransformList =
        reinterpret_cast<SetMagnificationDesktopMonitorTransformList_t>(
            GetProcAddress(hUser32,
                           "SetMagnificationDesktopMonitorTransformList"));
    if (!pfnSetMonitorTransformList) {
        Wh_Log(
            L"SetMagnificationDesktopMonitorTransformList not found in "
            L"user32.dll (requires Windows 11 with per-monitor zoom support)");
        return FALSE;
    }

    HMODULE hMag = GetModuleHandleW(L"Magnification.dll");
    if (!hMag) {
        hMag = LoadLibraryExW(L"Magnification.dll", nullptr,
                              LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!hMag) {
        Wh_Log(L"Failed to load Magnification.dll");
        return FALSE;
    }

    // Ordinal 100 = MagGetFullscreenTransformForMonitor
    g_pfnMagGetFullscreenTransformForMonitor =
        reinterpret_cast<MagGetFullscreenTransformForMonitor_t>(
            GetProcAddress(hMag, MAKEINTRESOURCEA(100)));

    // Ordinal 101 = MagSetFullscreenTransformForMonitors
    auto pfnMagSetMonitors =
        reinterpret_cast<MagSetFullscreenTransformForMonitors_t>(
            GetProcAddress(hMag, MAKEINTRESOURCEA(101)));
    if (!pfnMagSetMonitors) {
        Wh_Log(
            L"Magnification.dll Ordinal 101 "
            L"(MagSetFullscreenTransformForMonitors) not found");
        return FALSE;
    }

    auto pfnMagUninit = reinterpret_cast<MagUninitialize_t>(
        GetProcAddress(hMag, "MagUninitialize"));

    if (!WindhawkUtils::SetFunctionHook(
            pfnSetMonitorTransformList,
            Hook_SetMagnificationDesktopMonitorTransformList,
            &g_origSetDesktopMonitorTransformList)) {
        Wh_Log(L"Failed to hook SetMagnificationDesktopMonitorTransformList");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            pfnMagSetMonitors, Hook_MagSetFullscreenTransformForMonitors,
            &g_origMagSetFullscreenTransformForMonitors)) {
        Wh_Log(L"Failed to hook Magnification.dll Ordinal 101");
        return FALSE;
    }

    if (pfnMagUninit) {
        WindhawkUtils::SetFunctionHook(pfnMagUninit, Hook_MagUninitialize,
                                       &g_origMagUninitialize);
    }

    // Optional symbol hook for customizable Edge Pan Gap
    // (FullscreenMagnifier::EdgePan). Marked optional so smooth animations
    // remain active even if symbols are unavailable on future builds.
    HMODULE hMagnifyExe = GetModuleHandleW(nullptr);
    if (hMagnifyExe) {
        WindhawkUtils::SYMBOL_HOOK magnifyExeHooks[] = {
            {
                {L"private: static int __cdecl "
                 L"FullscreenMagnifier::EdgePan(int,int,int,int)"},
                &g_origEdgePan,
                Hook_EdgePan,
                true,
            },
        };
        if (WindhawkUtils::HookSymbols(hMagnifyExe, magnifyExeHooks,
                                       ARRAYSIZE(magnifyExeHooks)) &&
            g_origEdgePan != nullptr) {
            Wh_Log(L"Hooked FullscreenMagnifier::EdgePan successfully.");
        } else {
            Wh_Log(
                L"FullscreenMagnifier::EdgePan symbol not found; using Windows "
                L"default edge gap.");
        }
    }

    Wh_Log(L"Hooks registered successfully.");
    return TRUE;
}

void Wh_ModAfterInit() {
    g_vsyncThread.emplace(VSyncPacerThreadProc);
    Wh_Log(L"VSync animation pacer thread started.");
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Preparing to uninitialize Magnifier Smooth Motion...");
    StopPacerAndDestroyWindow();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Magnifier Smooth Motion...");
    StopPacerAndDestroyWindow();

    if (g_wndClassRegistered) {
        if (UnregisterClassW(kMsgWindowClass, HINST_THISMOD)) {
            g_wndClassRegistered = false;
        }
    }

    std::lock_guard<std::mutex> lock(g_mutex);
    g_monitors.clear();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
