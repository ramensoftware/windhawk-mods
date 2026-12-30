// ==WindhawkMod==
// @id              taskbar-auto-hide-hover-only
// @name            Taskbar Auto-Hide (Hover Only)
// @description     Smoothly auto-hides the Windows taskbar when not hovered. Supports multi-monitor, Floating Dock, Smart Flyout Guard, Fullscreen detection, and instant desktop hide.
// @version         1.0.3
// @author          5456SoDa
// @github          https://github.com/5456SoDa
// @include         explorer.exe
// @compilerOptions -luser32 -ldwmapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Auto-Hide (Hover Only)

Automatically hides the Windows taskbar when the mouse cursor is not hovering
over it, and smoothly reveals it when touching the screen edge.

### Key Features
- **Zero Window Reflow:** Does not resize or jitter open windows; compatible
  with Floating Dock setups (e.g., Windows 11 Taskbar Styler).
- **Instant Hide on Desktop:** Automatically hides immediately (no click
  required) when moving the cursor off the taskbar on an empty desktop.
- **Cloaked-Window Aware Flyout Guard:** Uses DWM cloaking detection so hidden
  Windows 11 XAML/CoreWindow hosts never falsely lock the taskbar open.
- **Per-Monitor Auto-Hide:** Independent hide/show per display (supports
  horizontal and vertical taskbars and negative multi-monitor coordinates).
- **Fullscreen Detection:** Prevents accidental edge-trigger reveals while
  playing fullscreen games or watching fullscreen videos.
- **Ultra-Low CPU (~0% Idle):** Per-tick foreground caching, throttled monitor
  checks, and zero redundant Win32 calls while idle.
- **4 Animation Modes:** `slideFade`, `slide`, `fade` (click-through when
  hidden), and `instant`.
- **Safe Restoration:** Synchronously restores taskbar position, opacity, and
  window styles when disabled or uninstalled.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideDelayMs: 450
  $name: Hide delay (ms)
  $description: Time to wait after the cursor leaves the taskbar before hiding
- instantHideOnDesktop: true
  $name: Instant hide on empty desktop
  $description: Hide the taskbar immediately (0ms delay, no click needed) when leaving it on the desktop
- showDelayMs: 40
  $name: Show delay (ms)
  $description: Delay when touching the screen edge to avoid accidental triggers
- triggerEdgePx: 4
  $name: Screen edge trigger thickness (px)
  $description: Distance from the screen edge to reveal the taskbar
- hoverPaddingPx: 8
  $name: Taskbar hover padding (px)
  $description: Extra margin around the taskbar to prevent hiding too early
- animationMode: slideFade
  $name: Animation mode
  $description: Choose how the taskbar hides and appears
  $options:
  - slideFade: Slide + Fade (Recommended)
  - slide: Slide only
  - fade: Fade only (click-through when hidden)
  - instant: Instant (lowest CPU usage)
- animationDurationMs: 180
  $name: Animation duration (ms)
  $description: Duration of the slide/fade animation in milliseconds
- multiMonitorPerScreen: true
  $name: Per-monitor independent hide/show
  $description: Reveal the taskbar only on the monitor where the cursor is
- keepVisibleOnFlyout: true
  $name: Keep visible on Start / Search / Tray flyouts
  $description: Prevent hiding while interacting with system menus or popups
- disableInFullscreen: true
  $name: Suppress reveal in fullscreen apps/games
  $description: Prevent edge-trigger reveal when a fullscreen app covers the monitor
- pollIntervalMs: 50
  $name: Idle poll interval (ms)
  $description: Higher values save CPU; lower values respond faster
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace {

enum class AnimMode {
    SlideFade,
    Slide,
    Fade,
    Instant,
};

enum class DockEdge {
    Bottom,
    Top,
    Left,
    Right,
};

struct ModSettings {
    int hideDelayMs = 450;
    bool instantHideOnDesktop = true;
    int showDelayMs = 40;
    int triggerEdgePx = 4;
    int hoverPaddingPx = 8;
    AnimMode animationMode = AnimMode::SlideFade;
    int animationDurationMs = 180;
    bool multiMonitorPerScreen = true;
    bool keepVisibleOnFlyout = true;
    bool disableInFullscreen = true;
    int pollIntervalMs = 50;
};

struct FrameContext {
    HWND fg = nullptr;
    wchar_t fgClass[128] = {};
    bool fgVisible = false;
    bool fgCloaked = false;
    RECT fgRect{};
    bool hasFgRect = false;
    HMONITOR fgMon = nullptr;
    bool inMenuMode = false;
    bool onEmptyDesktop = false;
};

struct TaskbarState {
    HWND hwnd = nullptr;
    HMONITOR hMon = nullptr;
    RECT baseRect{};
    RECT monRect{};
    DockEdge edge = DockEdge::Bottom;

    float hideProgress = 0.0f;
    float animStartProgress = 0.0f;
    float animTargetProgress = 0.0f;
    ULONGLONG animStartTick = 0;

    bool wantHidden = false;
    ULONGLONG leaveTick = 0;
    ULONGLONG edgeTouchTick = 0;

    int lastAppliedX = INT_MIN;
    int lastAppliedY = INT_MIN;
    BYTE lastAppliedAlpha = 255;
    bool addedLayeredStyle = false;
    bool appliedClickThrough = false;
};

std::mutex g_settingsMutex;
ModSettings g_settings;
std::atomic<uint64_t> g_settingsVersion{0};

std::atomic<bool> g_stop{false};
HANDLE g_stopEvent = nullptr;
std::thread g_workerThread;

void LoadSettings() {
    ModSettings s;
    s.hideDelayMs = std::clamp(Wh_GetIntSetting(L"hideDelayMs"), 0, 5000);
    s.instantHideOnDesktop = Wh_GetIntSetting(L"instantHideOnDesktop") != 0;
    s.showDelayMs = std::clamp(Wh_GetIntSetting(L"showDelayMs"), 0, 1000);
    s.triggerEdgePx = std::clamp(Wh_GetIntSetting(L"triggerEdgePx"), 1, 32);
    s.hoverPaddingPx = std::clamp(Wh_GetIntSetting(L"hoverPaddingPx"), 0, 64);
    s.animationDurationMs =
        std::clamp(Wh_GetIntSetting(L"animationDurationMs"), 16, 1000);
    s.multiMonitorPerScreen =
        Wh_GetIntSetting(L"multiMonitorPerScreen") != 0;
    s.keepVisibleOnFlyout = Wh_GetIntSetting(L"keepVisibleOnFlyout") != 0;
    s.disableInFullscreen = Wh_GetIntSetting(L"disableInFullscreen") != 0;
    s.pollIntervalMs = std::clamp(Wh_GetIntSetting(L"pollIntervalMs"), 16, 250);

    PCWSTR modeStr = Wh_GetStringSetting(L"animationMode");
    if (modeStr) {
        if (wcscmp(modeStr, L"slide") == 0) {
            s.animationMode = AnimMode::Slide;
        } else if (wcscmp(modeStr, L"fade") == 0) {
            s.animationMode = AnimMode::Fade;
        } else if (wcscmp(modeStr, L"instant") == 0) {
            s.animationMode = AnimMode::Instant;
        } else {
            s.animationMode = AnimMode::SlideFade;
        }
        Wh_FreeStringSetting(modeStr);
    }

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = s;
    }
    g_settingsVersion.fetch_add(1, std::memory_order_relaxed);
}

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

float EaseOutCubic(float t) {
    float inv = 1.0f - std::clamp(t, 0.0f, 1.0f);
    return 1.0f - inv * inv * inv;
}

DockEdge DetectDockEdge(const RECT& tb, const RECT& mon) {
    int width = tb.right - tb.left;
    int height = tb.bottom - tb.top;
    if (height > width) {
        int distLeft = std::abs(tb.left - mon.left);
        int distRight = std::abs(mon.right - tb.right);
        return (distLeft <= distRight) ? DockEdge::Left : DockEdge::Right;
    }

    int distTop = std::abs(tb.top - mon.top);
    int distBottom = std::abs(mon.bottom - tb.bottom);
    return (distTop < distBottom) ? DockEdge::Top : DockEdge::Bottom;
}

bool IsWindowCloaked(HWND hwnd) {
    DWORD cloaked = 0;
    HRESULT hr = DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                       sizeof(cloaked));
    return SUCCEEDED(hr) && cloaked != 0;
}

FrameContext CaptureFrameContext() {
    FrameContext ctx;

    GUITHREADINFO gti{};
    gti.cbSize = sizeof(gti);
    if (GetGUIThreadInfo(0, &gti) &&
        (gti.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE))) {
        ctx.inMenuMode = true;
    }

    ctx.fg = GetForegroundWindow();
    if (!ctx.fg) {
        ctx.onEmptyDesktop = true;
        return ctx;
    }

    ctx.fgVisible = IsWindowVisible(ctx.fg) != 0;
    ctx.fgCloaked = IsWindowCloaked(ctx.fg);
    GetClassNameW(ctx.fg, ctx.fgClass, ARRAYSIZE(ctx.fgClass));
    ctx.hasFgRect = GetWindowRect(ctx.fg, &ctx.fgRect) != 0;
    ctx.fgMon = MonitorFromWindow(ctx.fg, MONITOR_DEFAULTTONEAREST);

    if (!ctx.fgVisible || ctx.fgCloaked ||
        wcscmp(ctx.fgClass, L"Progman") == 0 ||
        wcscmp(ctx.fgClass, L"WorkerW") == 0 ||
        wcscmp(ctx.fgClass, L"Shell_TrayWnd") == 0 ||
        wcscmp(ctx.fgClass, L"Shell_SecondaryTrayWnd") == 0) {
        ctx.onEmptyDesktop = true;
    }

    return ctx;
}

bool IsFullscreenAppOnMonitor(const FrameContext& ctx,
                              const RECT& monRect,
                              HWND targetTaskbar) {
    if (!ctx.fg || ctx.fg == targetTaskbar || !ctx.fgVisible || ctx.fgCloaked ||
        !ctx.hasFgRect || ctx.onEmptyDesktop) {
        return false;
    }

    return ctx.fgRect.left <= monRect.left && ctx.fgRect.top <= monRect.top &&
           ctx.fgRect.right >= monRect.right &&
           ctx.fgRect.bottom >= monRect.bottom;
}

bool IsSystemFlyoutOrMenuOpen(const FrameContext& ctx,
                              const TaskbarState& st) {
    if (ctx.inMenuMode) {
        return true;
    }

    if (!ctx.fg || ctx.fg == st.hwnd || !ctx.fgVisible || ctx.fgCloaked) {
        return false;
    }

    if (wcscmp(ctx.fgClass, L"Windows.UI.Core.CoreWindow") == 0 ||
        wcscmp(ctx.fgClass, L"XamlExplorerHostIslandWindow") == 0 ||
        wcscmp(ctx.fgClass, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
        wcscmp(ctx.fgClass, L"NotifyIconOverflowWindow") == 0 ||
        wcscmp(ctx.fgClass, L"TaskListThumbnailWnd") == 0 ||
        wcscmp(ctx.fgClass, L"#32768") == 0 ||
        wcscmp(ctx.fgClass, L"ControlCenterWindow") == 0) {
        return ctx.fgMon == st.hMon;
    }

    return false;
}

std::vector<HWND> EnumAllTaskbars() {
    std::vector<HWND> result;
    HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (primary) {
        result.push_back(primary);
    }

    HWND sec = nullptr;
    while ((sec = FindWindowExW(nullptr, sec, L"Shell_SecondaryTrayWnd",
                                nullptr)) != nullptr) {
        result.push_back(sec);
    }
    return result;
}

bool IsPointInPaddedRect(const POINT& pt, const RECT& r, int pad) {
    return pt.x >= (r.left - pad) && pt.x < (r.right + pad) &&
           pt.y >= (r.top - pad) && pt.y < (r.bottom + pad);
}

bool IsPointOnTriggerEdge(const POINT& pt,
                          const RECT& mon,
                          DockEdge edge,
                          int triggerPx) {
    if (pt.x < mon.left || pt.x >= mon.right || pt.y < mon.top ||
        pt.y >= mon.bottom) {
        return false;
    }

    switch (edge) {
        case DockEdge::Bottom:
            return pt.y >= (mon.bottom - triggerPx);
        case DockEdge::Top:
            return pt.y < (mon.top + triggerPx);
        case DockEdge::Left:
            return pt.x < (mon.left + triggerPx);
        case DockEdge::Right:
            return pt.x >= (mon.right - triggerPx);
    }
    return false;
}

void ApplyTaskbarVisual(TaskbarState& st, const ModSettings& cfg) {
    if (!IsWindow(st.hwnd)) {
        return;
    }

    float p = std::clamp(st.hideProgress, 0.0f, 1.0f);
    bool useSlide = (cfg.animationMode == AnimMode::Slide ||
                     cfg.animationMode == AnimMode::SlideFade ||
                     cfg.animationMode == AnimMode::Instant);
    bool useFade = (cfg.animationMode == AnimMode::Fade ||
                    cfg.animationMode == AnimMode::SlideFade);

    int targetX = st.baseRect.left;
    int targetY = st.baseRect.top;

    if (useSlide) {
        int tbW = st.baseRect.right - st.baseRect.left;
        int tbH = st.baseRect.bottom - st.baseRect.top;
        int offset = 0;

        switch (st.edge) {
            case DockEdge::Bottom:
                offset = static_cast<int>(std::round((tbH + 4) * p));
                targetY = st.baseRect.top + offset;
                break;
            case DockEdge::Top:
                offset = static_cast<int>(std::round((tbH + 4) * p));
                targetY = st.baseRect.top - offset;
                break;
            case DockEdge::Left:
                offset = static_cast<int>(std::round((tbW + 4) * p));
                targetX = st.baseRect.left - offset;
                break;
            case DockEdge::Right:
                offset = static_cast<int>(std::round((tbW + 4) * p));
                targetX = st.baseRect.left + offset;
                break;
        }
    }

    if (targetX != st.lastAppliedX || targetY != st.lastAppliedY) {
        SetWindowPos(
            st.hwnd, nullptr, targetX, targetY, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        st.lastAppliedX = targetX;
        st.lastAppliedY = targetY;
    }

    BYTE targetAlpha =
        useFade ? static_cast<BYTE>(std::round(255.0f * (1.0f - p))) : 255;
    bool needClickThrough = (cfg.animationMode == AnimMode::Fade && p >= 0.98f);
    bool needLayered = useFade && (targetAlpha < 255 || needClickThrough);

    if (needLayered || st.addedLayeredStyle || st.appliedClickThrough) {
        LONG_PTR exStyle = GetWindowLongPtrW(st.hwnd, GWL_EXSTYLE);
        LONG_PTR newExStyle = exStyle;

        if (needLayered && !(exStyle & WS_EX_LAYERED)) {
            newExStyle |= WS_EX_LAYERED;
            st.addedLayeredStyle = true;
        } else if (!needLayered && st.addedLayeredStyle) {
            if (st.lastAppliedAlpha != 255) {
                SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA);
                st.lastAppliedAlpha = 255;
            }
            newExStyle &= ~WS_EX_LAYERED;
            st.addedLayeredStyle = false;
        }

        if (needClickThrough && !(newExStyle & WS_EX_TRANSPARENT)) {
            newExStyle |= WS_EX_TRANSPARENT;
            st.appliedClickThrough = true;
        } else if (!needClickThrough && st.appliedClickThrough) {
            newExStyle &= ~WS_EX_TRANSPARENT;
            st.appliedClickThrough = false;
        }

        if (newExStyle != exStyle) {
            SetWindowLongPtrW(st.hwnd, GWL_EXSTYLE, newExStyle);
        }

        if (needLayered && targetAlpha != st.lastAppliedAlpha) {
            SetLayeredWindowAttributes(st.hwnd, 0, targetAlpha, LWA_ALPHA);
            st.lastAppliedAlpha = targetAlpha;
        }
    }
}

void RestoreTaskbar(TaskbarState& st) {
    if (!IsWindow(st.hwnd)) {
        return;
    }

    SetWindowPos(st.hwnd, nullptr, st.baseRect.left, st.baseRect.top, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

    LONG_PTR exStyle = GetWindowLongPtrW(st.hwnd, GWL_EXSTYLE);
    LONG_PTR newExStyle = exStyle;

    if (st.appliedClickThrough) {
        newExStyle &= ~WS_EX_TRANSPARENT;
        st.appliedClickThrough = false;
    }
    if (st.addedLayeredStyle) {
        SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA);
        newExStyle &= ~WS_EX_LAYERED;
        st.addedLayeredStyle = false;
    } else if (st.lastAppliedAlpha != 255) {
        SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA);
    }

    if (newExStyle != exStyle) {
        SetWindowLongPtrW(st.hwnd, GWL_EXSTYLE, newExStyle);
    }

    RedrawWindow(st.hwnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
}

void WorkerLoop() {
    std::unordered_map<HWND, TaskbarState> states;
    ULONGLONG lastEnumTick = 0;
    ULONGLONG lastGeomCheckTick = 0;
    uint64_t appliedSettingsVersion = 0;

    while (!g_stop.load(std::memory_order_relaxed)) {
        ULONGLONG now = GetTickCount64();
        ModSettings cfg = GetSettingsSnapshot();
        uint64_t curSettingsVersion =
            g_settingsVersion.load(std::memory_order_relaxed);
        bool settingsChanged = (curSettingsVersion != appliedSettingsVersion);
        if (settingsChanged) {
            appliedSettingsVersion = curSettingsVersion;
        }

        if (now - lastEnumTick >= 1000 || states.empty()) {
            lastEnumTick = now;
            auto currentTaskbars = EnumAllTaskbars();

            for (HWND hwnd : currentTaskbars) {
                if (states.find(hwnd) == states.end()) {
                    RECT rc{};
                    HMONITOR hMon =
                        MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                    MONITORINFO mi{};
                    mi.cbSize = sizeof(mi);
                    if (GetWindowRect(hwnd, &rc) &&
                        GetMonitorInfoW(hMon, &mi)) {
                        TaskbarState st;
                        st.hwnd = hwnd;
                        st.hMon = hMon;
                        st.baseRect = rc;
                        st.monRect = mi.rcMonitor;
                        st.edge = DetectDockEdge(rc, mi.rcMonitor);
                        states.emplace(hwnd, st);
                    }
                }
            }

            for (auto it = states.begin(); it != states.end();) {
                if (!IsWindow(it->first)) {
                    it = states.erase(it);
                } else {
                    ++it;
                }
            }
        }

        bool checkGeometry = (now - lastGeomCheckTick >= 500);
        if (checkGeometry) {
            lastGeomCheckTick = now;
        }

        FrameContext ctx = CaptureFrameContext();

        POINT cursor{};
        bool hasCursor = GetCursorPos(&cursor) != 0;
        bool anyHoveredGlobal = false;

        if (hasCursor && !cfg.multiMonitorPerScreen) {
            for (const auto& [hwnd, st] : states) {
                bool onBar =
                    (st.hideProgress < 0.85f) &&
                    IsPointInPaddedRect(cursor, st.baseRect,
                                        cfg.hoverPaddingPx);
                bool onEdge = IsPointOnTriggerEdge(cursor, st.monRect, st.edge,
                                                   cfg.triggerEdgePx);
                if (onBar || onEdge) {
                    anyHoveredGlobal = true;
                    break;
                }
            }
        }

        bool anyAnimating = false;

        for (auto& [hwnd, st] : states) {
            if (!IsWindow(hwnd)) {
                continue;
            }

            if (checkGeometry) {
                HMONITOR hMon =
                    MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                if (GetMonitorInfoW(hMon, &mi)) {
                    st.hMon = hMon;
                    if (!EqualRect(&mi.rcMonitor, &st.monRect)) {
                        RECT curRc{};
                        st.monRect = mi.rcMonitor;
                        if (st.hideProgress == 0.0f &&
                            GetWindowRect(hwnd, &curRc)) {
                            st.baseRect = curRc;
                            st.edge = DetectDockEdge(curRc, mi.rcMonitor);
                            st.lastAppliedX = curRc.left;
                            st.lastAppliedY = curRc.top;
                        } else {
                            RestoreTaskbar(st);
                            if (GetWindowRect(hwnd, &curRc)) {
                                st.baseRect = curRc;
                                st.edge = DetectDockEdge(curRc, mi.rcMonitor);
                                st.hideProgress = 0.0f;
                                st.animTargetProgress = 0.0f;
                                st.wantHidden = false;
                                st.lastAppliedX = curRc.left;
                                st.lastAppliedY = curRc.top;
                            }
                        }
                    } else if (st.hideProgress == 0.0f &&
                               st.animTargetProgress == 0.0f) {
                        RECT curRc{};
                        if (GetWindowRect(hwnd, &curRc) &&
                            !EqualRect(&curRc, &st.baseRect)) {
                            st.baseRect = curRc;
                            st.edge = DetectDockEdge(curRc, mi.rcMonitor);
                            st.lastAppliedX = curRc.left;
                            st.lastAppliedY = curRc.top;
                        }
                    }
                }
            }

            bool isHovering = false;
            bool isTouchingEdge = false;

            if (hasCursor) {
                if (cfg.multiMonitorPerScreen) {
                    isHovering =
                        (st.hideProgress < 0.85f) &&
                        IsPointInPaddedRect(cursor, st.baseRect,
                                            cfg.hoverPaddingPx);
                    isTouchingEdge = IsPointOnTriggerEdge(
                        cursor, st.monRect, st.edge, cfg.triggerEdgePx);
                } else {
                    isHovering = anyHoveredGlobal;
                    isTouchingEdge = anyHoveredGlobal;
                }
            }

            if (cfg.disableInFullscreen && isTouchingEdge && !isHovering &&
                IsFullscreenAppOnMonitor(ctx, st.monRect, hwnd)) {
                isTouchingEdge = false;
            }

            bool flyoutOpen =
                cfg.keepVisibleOnFlyout && IsSystemFlyoutOrMenuOpen(ctx, st);
            bool shouldShow = isHovering || flyoutOpen;

            if (isTouchingEdge && !shouldShow) {
                if (st.edgeTouchTick == 0) {
                    st.edgeTouchTick = now;
                }
                if (now - st.edgeTouchTick >=
                    static_cast<ULONGLONG>(cfg.showDelayMs)) {
                    shouldShow = true;
                }
            } else {
                st.edgeTouchTick = 0;
            }

            bool targetHidden = st.wantHidden;
            if (shouldShow) {
                st.leaveTick = 0;
                targetHidden = false;
            } else {
                ULONGLONG effectiveHideDelay =
                    (cfg.instantHideOnDesktop && ctx.onEmptyDesktop)
                        ? 0
                        : static_cast<ULONGLONG>(cfg.hideDelayMs);
                if (effectiveHideDelay == 0) {
                    st.leaveTick = 0;
                    targetHidden = true;
                } else {
                    if (st.leaveTick == 0) {
                        st.leaveTick = now;
                    }
                    if (now - st.leaveTick >= effectiveHideDelay) {
                        targetHidden = true;
                    }
                }
            }

            if (targetHidden != st.wantHidden) {
                st.wantHidden = targetHidden;
                st.animStartProgress = st.hideProgress;
                st.animTargetProgress = targetHidden ? 1.0f : 0.0f;
                st.animStartTick = now;
            }

            if (st.hideProgress != st.animTargetProgress || settingsChanged) {
                if (cfg.animationMode == AnimMode::Instant) {
                    st.hideProgress = st.animTargetProgress;
                } else if (st.hideProgress != st.animTargetProgress) {
                    float elapsed = static_cast<float>(now - st.animStartTick);
                    float t =
                        elapsed / static_cast<float>(cfg.animationDurationMs);
                    if (t >= 1.0f) {
                        st.hideProgress = st.animTargetProgress;
                    } else {
                        float eased = EaseOutCubic(t);
                        st.hideProgress =
                            st.animStartProgress +
                            (st.animTargetProgress - st.animStartProgress) *
                                eased;
                        anyAnimating = true;
                    }
                }
                ApplyTaskbarVisual(st, cfg);
            }
        }

        DWORD sleepMs =
            anyAnimating ? 16 : static_cast<DWORD>(cfg.pollIntervalMs);
        WaitForSingleObject(g_stopEvent, sleepMs);
    }

    for (auto& [hwnd, st] : states) {
        RestoreTaskbar(st);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Taskbar Auto-Hide (Hover Only) v1.0.3 initializing...");
    LoadSettings();

    g_stop.store(false, std::memory_order_relaxed);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }

    g_workerThread = std::thread(WorkerLoop);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Taskbar Auto-Hide (Hover Only) v1.0.3 uninitializing...");
    g_stop.store(true, std::memory_order_relaxed);
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_workerThread.joinable()) {
        g_workerThread.join();
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
