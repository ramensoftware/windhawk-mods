// ==WindhawkMod==
// @id              taskbar-auto-hide-hover-only
// @name            Taskbar Auto-Hide (Hover Only)
// @description     Smoothly auto-hides the Windows taskbar when not hovered. Supports multi-monitor, Floating Dock, and Smart Flyout Guard.
// @version         1.0.1
// @author          5456SoDa
// @github          https://github.com/5456SoDa
// @include         explorer.exe
// @compilerOptions -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Auto-Hide (Hover Only) v1.0.1
Automatically hides the Windows taskbar when the cursor is not hovering over it, and reveals it smoothly when the cursor touches the screen edge.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideDelayMs: 450
  $name: Hide delay (ms)
- showDelayMs: 40
  $name: Show delay (ms)
- triggerEdgePx: 4
  $name: Screen edge trigger thickness (px)
- hoverPaddingPx: 8
  $name: Taskbar hover padding (px)
- animationMode: slideFade
  $name: Animation mode
  $options:
  - slideFade: Slide + Fade (Recommended)
  - slide: Slide only
  - fade: Fade only (click-through when hidden)
  - instant: Instant (lowest CPU usage)
- animationDurationMs: 180
  $name: Animation duration (ms)
- multiMonitorPerScreen: true
  $name: Per-monitor independent hide/show
- keepVisibleOnFlyout: true
  $name: Keep visible on Start / Search / Tray flyouts
- pollIntervalMs: 50
  $name: Idle poll interval (ms)
*/
// ==/WindhawkModSettings==

#include <windows.h>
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
enum class AnimMode { SlideFade, Slide, Fade, Instant };
enum class DockEdge { Bottom, Top, Left, Right };

struct ModSettings {
    int hideDelayMs = 450;
    int showDelayMs = 40;
    int triggerEdgePx = 4;
    int hoverPaddingPx = 8;
    AnimMode animationMode = AnimMode::SlideFade;
    int animationDurationMs = 180;
    bool multiMonitorPerScreen = true;
    bool keepVisibleOnFlyout = true;
    int pollIntervalMs = 50;
};

struct TaskbarState {
    HWND hwnd = nullptr;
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
std::atomic<bool> g_stop{false};
HANDLE g_stopEvent = nullptr;
std::thread g_workerThread;

void LoadSettings() {
    ModSettings s;
    s.hideDelayMs = std::clamp(Wh_GetIntSetting(L"hideDelayMs"), 0, 5000);
    s.showDelayMs = std::clamp(Wh_GetIntSetting(L"showDelayMs"), 0, 1000);
    s.triggerEdgePx = std::clamp(Wh_GetIntSetting(L"triggerEdgePx"), 1, 32);
    s.hoverPaddingPx = std::clamp(Wh_GetIntSetting(L"hoverPaddingPx"), 0, 64);
    s.animationDurationMs = std::clamp(Wh_GetIntSetting(L"animationDurationMs"), 16, 1000);
    s.multiMonitorPerScreen = Wh_GetIntSetting(L"multiMonitorPerScreen") != 0;
    s.keepVisibleOnFlyout = Wh_GetIntSetting(L"keepVisibleOnFlyout") != 0;
    s.pollIntervalMs = std::clamp(Wh_GetIntSetting(L"pollIntervalMs"), 16, 250);
    PCWSTR modeStr = Wh_GetStringSetting(L"animationMode");
    if (modeStr) {
        if (wcscmp(modeStr, L"slide") == 0) s.animationMode = AnimMode::Slide;
        else if (wcscmp(modeStr, L"fade") == 0) s.animationMode = AnimMode::Fade;
        else if (wcscmp(modeStr, L"instant") == 0) s.animationMode = AnimMode::Instant;
        else s.animationMode = AnimMode::SlideFade;
        Wh_FreeStringSetting(modeStr);
    }
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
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
    if (height > width) return (std::abs(tb.left - mon.left) <= std::abs(mon.right - tb.right)) ? DockEdge::Left : DockEdge::Right;
    return (std::abs(tb.top - mon.top) < std::abs(mon.bottom - tb.bottom)) ? DockEdge::Top : DockEdge::Bottom;
}

bool IsSystemFlyoutOrMenuOpen(HWND targetTaskbar) {
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) || (GetAsyncKeyState(VK_RBUTTON) & 0x8000)) {
        POINT pt{};
        if (GetCursorPos(&pt) && MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST) == MonitorFromWindow(targetTaskbar, MONITOR_DEFAULTTONEAREST)) return true;
    }
    GUITHREADINFO gti{};
    gti.cbSize = sizeof(gti);
    if (GetGUIThreadInfo(0, &gti) && (gti.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE))) return true;
    HWND fg = GetForegroundWindow();
    if (!fg || fg == targetTaskbar) return false;
    wchar_t cls[128] = {};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
            wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
            wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
            wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
            wcscmp(cls, L"TaskListThumbnailWnd") == 0 ||
            wcscmp(cls, L"#32768") == 0 ||
            wcscmp(cls, L"ControlCenterWindow") == 0) {
            if (MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) == MonitorFromWindow(targetTaskbar, MONITOR_DEFAULTTONEAREST)) return true;
        }
    }
    return false;
}

std::vector<HWND> EnumAllTaskbars() {
    std::vector<HWND> result;
    if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) result.push_back(primary);
    HWND sec = nullptr;
    while ((sec = FindWindowExW(nullptr, sec, L"Shell_SecondaryTrayWnd", nullptr)) != nullptr) result.push_back(sec);
    return result;
}

bool IsPointInPaddedRect(const POINT& pt, const RECT& r, int pad) {
    return pt.x >= (r.left - pad) && pt.x <= (r.right + pad) && pt.y >= (r.top - pad) && pt.y <= (r.bottom + pad);
}

bool IsPointOnTriggerEdge(const POINT& pt, const RECT& mon, DockEdge edge, int triggerPx) {
    if (pt.x < mon.left || pt.x > mon.right || pt.y < mon.top || pt.y > mon.bottom) return false;
    switch (edge) {
        case DockEdge::Bottom: return pt.y >= (mon.bottom - triggerPx);
        case DockEdge::Top:    return pt.y <= (mon.top + triggerPx);
        case DockEdge::Left:   return pt.x <= (mon.left + triggerPx);
        case DockEdge::Right:  return pt.x >= (mon.right - triggerPx);
    }
    return false;
}

void ApplyTaskbarVisual(TaskbarState& st, const ModSettings& cfg) {
    if (!IsWindow(st.hwnd)) return;
    float p = std::clamp(st.hideProgress, 0.0f, 1.0f);
    bool useSlide = (cfg.animationMode != AnimMode::Fade);
    bool useFade = (cfg.animationMode == AnimMode::Fade || cfg.animationMode == AnimMode::SlideFade);
    int targetX = st.baseRect.left, targetY = st.baseRect.top;
    if (useSlide) {
        int tbW = st.baseRect.right - st.baseRect.left, tbH = st.baseRect.bottom - st.baseRect.top;
        switch (st.edge) {
            case DockEdge::Bottom: targetY = st.baseRect.top + static_cast<int>(std::round((tbH + 4) * p)); break;
            case DockEdge::Top:    targetY = st.baseRect.top - static_cast<int>(std::round((tbH + 4) * p)); break;
            case DockEdge::Left:   targetX = st.baseRect.left - static_cast<int>(std::round((tbW + 4) * p)); break;
            case DockEdge::Right:  targetX = st.baseRect.left + static_cast<int>(std::round((tbW + 4) * p)); break;
        }
    }
    if (targetX != st.lastAppliedX || targetY != st.lastAppliedY) {
        SetWindowPos(st.hwnd, nullptr, targetX, targetY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        st.lastAppliedX = targetX; st.lastAppliedY = targetY;
    }
    BYTE targetAlpha = useFade ? static_cast<BYTE>(std::round(255.0f * (1.0f - p))) : 255;
    bool needClickThrough = (cfg.animationMode == AnimMode::Fade && p >= 0.98f);
    if (useFade || st.addedLayeredStyle) {
        LONG_PTR exStyle = GetWindowLongPtrW(st.hwnd, GWL_EXSTYLE), newExStyle = exStyle;
        if (useFade && !(exStyle & WS_EX_LAYERED)) { newExStyle |= WS_EX_LAYERED; st.addedLayeredStyle = true; }
        if (needClickThrough && !(newExStyle & WS_EX_TRANSPARENT)) { newExStyle |= WS_EX_TRANSPARENT; st.appliedClickThrough = true; }
        else if (!needClickThrough && st.appliedClickThrough) { newExStyle &= ~WS_EX_TRANSPARENT; st.appliedClickThrough = false; }
        if (newExStyle != exStyle) SetWindowLongPtrW(st.hwnd, GWL_EXSTYLE, newExStyle);
        if (targetAlpha != st.lastAppliedAlpha) { SetLayeredWindowAttributes(st.hwnd, 0, targetAlpha, LWA_ALPHA); st.lastAppliedAlpha = targetAlpha; }
    }
}

void RestoreTaskbar(TaskbarState& st) {
    if (!IsWindow(st.hwnd)) return;
    SetWindowPos(st.hwnd, nullptr, st.baseRect.left, st.baseRect.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    LONG_PTR exStyle = GetWindowLongPtrW(st.hwnd, GWL_EXSTYLE), newExStyle = exStyle;
    if (st.appliedClickThrough) { newExStyle &= ~WS_EX_TRANSPARENT; st.appliedClickThrough = false; }
    if (st.addedLayeredStyle) { SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA); newExStyle &= ~WS_EX_LAYERED; st.addedLayeredStyle = false; }
    else if (st.lastAppliedAlpha != 255) SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA);
    if (newExStyle != exStyle) SetWindowLongPtrW(st.hwnd, GWL_EXSTYLE, newExStyle);
}

void WorkerLoop() {
    std::unordered_map<HWND, TaskbarState> states;
    ULONGLONG lastEnumTick = 0;
    while (!g_stop.load(std::memory_order_relaxed)) {
        ULONGLONG now = GetTickCount64();
        ModSettings cfg = GetSettingsSnapshot();
        if (now - lastEnumTick >= 1000 || states.empty()) {
            lastEnumTick = now;
            for (HWND hwnd : EnumAllTaskbars()) {
                if (states.find(hwnd) == states.end()) {
                    RECT rc{}; MONITORINFO mi{sizeof(mi)};
                    if (GetWindowRect(hwnd, &rc) && GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi)) {
                        TaskbarState st; st.hwnd = hwnd; st.baseRect = rc; st.monRect = mi.rcMonitor; st.edge = DetectDockEdge(rc, mi.rcMonitor);
                        states.emplace(hwnd, st);
                    }
                }
            }
            for (auto it = states.begin(); it != states.end();) { if (!IsWindow(it->first)) it = states.erase(it); else ++it; }
        }
        POINT cursor{}; bool hasCursor = GetCursorPos(&cursor) != 0; bool anyHoveredGlobal = false;
        if (hasCursor && !cfg.multiMonitorPerScreen) {
            for (const auto& [hwnd, st] : states) {
                if (((st.hideProgress < 0.85f) && IsPointInPaddedRect(cursor, st.baseRect, cfg.hoverPaddingPx)) || IsPointOnTriggerEdge(cursor, st.monRect, st.edge, cfg.triggerEdgePx)) { anyHoveredGlobal = true; break; }
            }
        }
        bool anyAnimating = false;
        for (auto& [hwnd, st] : states) {
            if (!IsWindow(hwnd)) continue;
            if (st.hideProgress == 0.0f && st.animTargetProgress == 0.0f) {
                RECT curRc{}; MONITORINFO mi{sizeof(mi)};
                if (GetWindowRect(hwnd, &curRc) && GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi)) {
                    if (!EqualRect(&curRc, &st.baseRect) || !EqualRect(&mi.rcMonitor, &st.monRect)) {
                        st.baseRect = curRc; st.monRect = mi.rcMonitor; st.edge = DetectDockEdge(curRc, mi.rcMonitor);
                        st.lastAppliedX = curRc.left; st.lastAppliedY = curRc.top;
                    }
                }
            }
            bool isHovering = hasCursor && (cfg.multiMonitorPerScreen ? ((st.hideProgress < 0.85f) && IsPointInPaddedRect(cursor, st.baseRect, cfg.hoverPaddingPx)) : anyHoveredGlobal);
            bool isTouchingEdge = hasCursor && (cfg.multiMonitorPerScreen ? IsPointOnTriggerEdge(cursor, st.monRect, st.edge, cfg.triggerEdgePx) : anyHoveredGlobal);
            bool shouldShow = isHovering || (cfg.keepVisibleOnFlyout && IsSystemFlyoutOrMenuOpen(hwnd));
            if (isTouchingEdge && !shouldShow) {
                if (st.edgeTouchTick == 0) st.edgeTouchTick = now;
                if (now - st.edgeTouchTick >= static_cast<ULONGLONG>(cfg.showDelayMs)) shouldShow = true;
            } else st.edgeTouchTick = 0;
            bool targetHidden = st.wantHidden;
            if (shouldShow) { st.leaveTick = 0; targetHidden = false; }
            else { if (st.leaveTick == 0) st.leaveTick = now; if (now - st.leaveTick >= static_cast<ULONGLONG>(cfg.hideDelayMs)) targetHidden = true; }
            if (targetHidden != st.wantHidden) { st.wantHidden = targetHidden; st.animStartProgress = st.hideProgress; st.animTargetProgress = targetHidden ? 1.0f : 0.0f; st.animStartTick = now; }
            if (st.hideProgress != st.animTargetProgress) {
                if (cfg.animationMode == AnimMode::Instant) st.hideProgress = st.animTargetProgress;
                else {
                    float t = static_cast<float>(now - st.animStartTick) / static_cast<float>(cfg.animationDurationMs);
                    if (t >= 1.0f) st.hideProgress = st.animTargetProgress;
                    else { st.hideProgress = st.animStartProgress + (st.animTargetProgress - st.animStartProgress) * EaseOutCubic(t); anyAnimating = true; }
                }
                ApplyTaskbarVisual(st, cfg);
            }
        }
        WaitForSingleObject(g_stopEvent, anyAnimating ? 16 : static_cast<DWORD>(cfg.pollIntervalMs));
    }
    for (auto& [hwnd, st] : states) RestoreTaskbar(st);
}
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_stop.store(false, std::memory_order_relaxed);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    g_workerThread = std::thread(WorkerLoop);
    return TRUE;
}
void Wh_ModUninit() {
    g_stop.store(true, std::memory_order_relaxed);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_workerThread.joinable()) g_workerThread.join();
    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
}
void Wh_ModSettingsChanged() { LoadSettings(); }
