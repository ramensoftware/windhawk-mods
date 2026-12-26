// ==WindhawkMod==
// @id              window-resize-snap
// @name            Window Resize Snap
// @description     Snap window edges and slide smoothly while resizing (Slick-style inertia)
// @version         1.5.0
// @author          Nacho Domínguez López
// @github          https://github.com/nachonga
// @include         *
// @exclude         windhawk.exe
// @exclude         windhawk-ui.exe
// @exclude         conhost.exe
// @exclude         taskmgr.exe
// @exclude         mmc.exe
// @exclude         sihost.exe
// @exclude         LockApp.exe
// @exclude         SearchHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         TextInputHost.exe
// @exclude         backgroundTaskHost.exe
// @exclude         RuntimeBroker.exe
// @exclude         dllhost.exe
// @exclude         msedgewebview2.exe
// @compilerOptions -lcomctl32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Window Resize Snap

Snaps window edges to monitor/work-area boundaries (including taskbar edges)
and other visible windows while resizing, with optional Slick-style sliding
inertia animation on release.

![Window Resize Snap demo](https://i.imgur.com/QoYefVF.gif)

## How it differs from Slick Window Arrangement
- **Slick Window Arrangement** snaps and slides windows when **moving** them (`WM_MOVING`),
  and currently skips resizing.
- **Window Resize Snap** focuses specifically on **resizing** windows (`WM_SIZING`),
  so you can enable magnetic snapping and inertia when resizing with independent
  settings without changing how moving windows works.
- Move snapping is disabled by default (`Also snap when moving windows = false`) so both
  mods work side-by-side without conflicts, or you can enable it to use this mod standalone.

## Notes
- Excludes Windhawk UI, system shell/overlay hosts, and elevated/console tools (`conhost.exe`, `taskmgr.exe`, `mmc.exe`, etc.) to avoid interfering with critical system UI components.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- snapDistance: 25
  $name: Snap distance
  $description: Distance in pixels (at 96 DPI) within which edges snap
- snapToScreenEdges: true
  $name: Snap to screen and taskbar edges
  $description: Snap resized edges to monitor work area and screen borders
- snapToWindows: true
  $name: Snap to other windows
  $description: Snap resized edges to adjacent edges of other visible windows
- snapToAlignedEdges: true
  $name: Snap to aligned edges
  $description: Align matching edges (e.g. top-to-top, left-to-left) with other visible windows on the same monitor
- ignoreOccludedWindows: false
  $name: Ignore covered windows
  $description: Do not snap to window edges that are completely hidden behind windows in front of them
- slidingAnimation: true
  $name: Sliding animation
  $description: Continue gliding smoothly with inertia after releasing a resize drag
- snapWhenSliding: true
  $name: Snap when sliding
  $description: Catch and snap onto edges encountered while sliding
- slidingAnimationSlowdown: 15
  $name: Sliding animation slowdown
  $description: Higher values make the glide stop sooner (default 15, same as Slick Window Arrangement)
- snapOnMove: false
  $name: Also snap when moving windows
  $description: Enable snapping and sliding while moving windows too (keep disabled when using Slick Window Arrangement)
- disableKey: alt
  $name: Key to temporarily disable snapping
  $options:
  - none: None
  - alt: Alt
  - shift: Shift
  - ctrl: Ctrl
- invertDisableKey: false
  $name: Invert key behavior
  $description: Only snap while holding the selected key
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cwchar>
#include <mutex>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

// --- Centralized constants ---
constexpr int kDefaultSnapDistance = 25;
constexpr int kMinSnapDistance = 0;
constexpr int kMaxSnapDistance = 200;

constexpr int kDefaultAnimationSlowdown = 15;
constexpr int kMinAnimationSlowdown = 1;
constexpr int kMaxAnimationSlowdown = 99;

constexpr LONG kBaseDpi = 96;
constexpr LONG kMaxFrameInsetPx = 64;
constexpr LONG kMaxPhysicalInsetSanityPx = 256;
constexpr LONG kMinTargetWindowSizePx = 16;
constexpr LONG kMinWindowTrackFallback = 1;
constexpr size_t kClassNameBufferSize = 64;
constexpr SHORT kKeyDownMask = static_cast<SHORT>(0x8000);
constexpr DWORD kUninitPollIntervalMs = 1;

constexpr UINT kAnimTimerIntervalMs = 10;
constexpr double kReferenceFrameRate = 60.0;
constexpr double kMinStartVelocityPxPerSec = 80.0;
constexpr double kMaxVelocityPxPerSec = 5000.0;
constexpr double kVelocityStopThresholdPxPerSec = 18.0;
constexpr double kVelocityIdleCutoffSec = 0.065;
constexpr double kVelocitySmoothingAlpha = 0.45;
constexpr double kMinDragSampleDtSec = 0.001;
constexpr double kMaxDragSampleDtSec = 0.1;
constexpr double kMaxAnimStepDtSec = 0.05;

enum class DisableKey {
    None,
    Alt,
    Shift,
    Ctrl,
};

struct {
    std::atomic<int> snapDistance{kDefaultSnapDistance};
    std::atomic<bool> snapToScreenEdges{true};
    std::atomic<bool> snapToWindows{true};
    std::atomic<bool> snapToAlignedEdges{true};
    std::atomic<bool> ignoreOccludedWindows{false};
    std::atomic<bool> slidingAnimation{true};
    std::atomic<bool> snapWhenSliding{true};
    std::atomic<int> slidingAnimationSlowdown{kDefaultAnimationSlowdown};
    std::atomic<bool> snapOnMove{false};
    std::atomic<DisableKey> disableKey{DisableKey::Alt};
    std::atomic<bool> invertDisableKey{false};
} g_settings;

std::atomic<bool> g_uninitializing{false};
std::atomic<int> g_hookRefCount{0};

struct HookRefCountScope {
    HookRefCountScope() { g_hookRefCount.fetch_add(1, std::memory_order_acq_rel); }
    ~HookRefCountScope() { g_hookRefCount.fetch_sub(1, std::memory_order_acq_rel); }
};

thread_local bool g_threadHookAttempted = false;
thread_local HHOOK g_threadHook = nullptr;
std::mutex g_allThreadHooksMutex;
std::unordered_set<HHOOK> g_allThreadHooks;

std::mutex g_subclassedMutex;
std::unordered_set<HWND> g_subclassedWindows;

std::mutex g_minMaxMutex;
std::unordered_map<HWND, MINMAXINFO> g_minMaxCache;

struct MonitorBounds {
    RECT work;
    RECT monitor;
};

struct SnapContext {
    bool valid = false;
    HWND activeHwnd = nullptr;
    HMONITOR activeMonitor = nullptr;
    std::vector<MonitorBounds> monitors;
    std::vector<RECT> windowTargets;
};

struct EdgeVelocities {
    double left = 0.0;
    double top = 0.0;
    double right = 0.0;
    double bottom = 0.0;
};

struct DragTrackState {
    bool active = false;
    bool isSizing = false;
    bool isMoving = false;
    bool dragLeft = false;
    bool dragTop = false;
    bool dragRight = false;
    bool dragBottom = false;
    RECT lastRect{};
    double lastTimeSec = 0.0;
    EdgeVelocities vel{};
    SnapContext snapCtx{};
};

struct AnimState {
    bool running = false;
    bool isSizing = false;
    bool dragLeft = false;
    bool dragTop = false;
    bool dragRight = false;
    bool dragBottom = false;
    double left = 0.0;
    double top = 0.0;
    double right = 0.0;
    double bottom = 0.0;
    RECT lastAppliedRect{};
    double lastTimeSec = 0.0;
    EdgeVelocities vel{};
    SnapContext snapCtx{};
};

std::mutex g_animMutex;
std::unordered_map<HWND, DragTrackState> g_dragStates;
std::unordered_map<HWND, AnimState> g_animStates;

// Unique timer ID derived from DLL-local global address to avoid colliding with app timers
const UINT_PTR kAnimTimerId = reinterpret_cast<UINT_PTR>(&g_animStates);

double GetNowSeconds() {
    static const double invFreq = []() {
        LARGE_INTEGER freq{};
        QueryPerformanceFrequency(&freq);
        return (freq.QuadPart > 0) ? (1.0 / static_cast<double>(freq.QuadPart)) : 0.0;
    }();
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) * invFreq;
}

void LoadSettings() {
    int dist = Wh_GetIntSetting(L"snapDistance");
    g_settings.snapDistance.store(
        std::clamp(dist, kMinSnapDistance, kMaxSnapDistance),
        std::memory_order_relaxed);
    g_settings.snapToScreenEdges.store(Wh_GetIntSetting(L"snapToScreenEdges") != 0, std::memory_order_relaxed);
    g_settings.snapToWindows.store(Wh_GetIntSetting(L"snapToWindows") != 0, std::memory_order_relaxed);
    g_settings.snapToAlignedEdges.store(Wh_GetIntSetting(L"snapToAlignedEdges") != 0, std::memory_order_relaxed);
    g_settings.ignoreOccludedWindows.store(Wh_GetIntSetting(L"ignoreOccludedWindows") != 0, std::memory_order_relaxed);
    g_settings.slidingAnimation.store(Wh_GetIntSetting(L"slidingAnimation") != 0, std::memory_order_relaxed);
    g_settings.snapWhenSliding.store(Wh_GetIntSetting(L"snapWhenSliding") != 0, std::memory_order_relaxed);

    int slowdown = Wh_GetIntSetting(L"slidingAnimationSlowdown");
    g_settings.slidingAnimationSlowdown.store(
        std::clamp(slowdown, kMinAnimationSlowdown, kMaxAnimationSlowdown),
        std::memory_order_relaxed);

    g_settings.snapOnMove.store(Wh_GetIntSetting(L"snapOnMove") != 0, std::memory_order_relaxed);
    g_settings.invertDisableKey.store(Wh_GetIntSetting(L"invertDisableKey") != 0, std::memory_order_relaxed);

    WindhawkUtils::StringSetting keyStr = WindhawkUtils::StringSetting::make(L"disableKey");
    DisableKey key = DisableKey::Alt;
    if (wcscmp(keyStr, L"none") == 0) {
        key = DisableKey::None;
    } else if (wcscmp(keyStr, L"shift") == 0) {
        key = DisableKey::Shift;
    } else if (wcscmp(keyStr, L"ctrl") == 0) {
        key = DisableKey::Ctrl;
    }
    g_settings.disableKey.store(key, std::memory_order_relaxed);
}

DPI_AWARENESS GetCurrentThreadDpiAwareness() {
    using GetThreadDpiAwarenessContext_t = DPI_AWARENESS_CONTEXT(WINAPI*)();
    using GetAwarenessFromDpiAwarenessContext_t = DPI_AWARENESS(WINAPI*)(DPI_AWARENESS_CONTEXT);
    static auto pGetCtx = reinterpret_cast<GetThreadDpiAwarenessContext_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetThreadDpiAwarenessContext"));
    static auto pGetAware = reinterpret_cast<GetAwarenessFromDpiAwarenessContext_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetAwarenessFromDpiAwarenessContext"));
    if (pGetCtx && pGetAware) {
        return pGetAware(pGetCtx());
    }
    return DPI_AWARENESS_UNAWARE;
}

UINT SafeGetDpiForCoordinateSpace(HWND hWnd) {
    DPI_AWARENESS awareness = GetCurrentThreadDpiAwareness();
    if (awareness == DPI_AWARENESS_UNAWARE) {
        return static_cast<UINT>(kBaseDpi);
    }

    if (awareness == DPI_AWARENESS_SYSTEM_AWARE) {
        using GetDpiForSystem_t = UINT(WINAPI*)();
        static auto pGetDpiForSystem = reinterpret_cast<GetDpiForSystem_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForSystem"));
        if (pGetDpiForSystem) {
            UINT dpi = pGetDpiForSystem();
            if (dpi > 0) return dpi;
        }
        return static_cast<UINT>(kBaseDpi);
    }

    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow) {
        UINT dpi = pGetDpiForWindow(hWnd);
        if (dpi > 0) return dpi;
    }
    return static_cast<UINT>(kBaseDpi);
}

bool IsSnappingActive() {
    DisableKey key = g_settings.disableKey.load(std::memory_order_relaxed);
    bool invert = g_settings.invertDisableKey.load(std::memory_order_relaxed);

    if (key == DisableKey::None) {
        return !invert;
    }

    int vk = 0;
    switch (key) {
        case DisableKey::Alt:
            vk = VK_MENU;
            break;
        case DisableKey::Shift:
            vk = VK_SHIFT;
            break;
        case DisableKey::Ctrl:
            vk = VK_CONTROL;
            break;
        default:
            break;
    }

    bool keyDown = (GetAsyncKeyState(vk) & kKeyDownMask) != 0;
    return invert ? keyDown : !keyDown;
}

bool IsWindowResizableTopLevel(HWND hWnd) {
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    return !(style & WS_CHILD) && !IsIconic(hWnd) && !IsZoomed(hWnd);
}

RECT GetVisibleBounds(const RECT& winRect, const RECT& border) {
    return {
        winRect.left + border.left,
        winRect.top + border.top,
        winRect.right - border.right,
        winRect.bottom - border.bottom,
    };
}

// Returns visible frame bounds and shadow insets normalized into the calling thread's coordinate space,
// even when the calling thread is DPI-unaware or system-DPI-aware on scaled/mixed-DPI monitors.
bool GetNormalizedFrameAndInsets(HWND hWnd, RECT* outVisibleRect, RECT* outInsets) {
    RECT callerWinRect{};
    if (!GetWindowRect(hWnd, &callerWinRect)) {
        return false;
    }

    DPI_AWARENESS awareness = GetCurrentThreadDpiAwareness();
    if (awareness == DPI_AWARENESS_PER_MONITOR_AWARE) {
        RECT frameRect{};
        if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frameRect, sizeof(frameRect)))) {
            auto clampInset = [](LONG inset) -> LONG {
                return (inset >= 0 && inset < kMaxFrameInsetPx) ? inset : 0;
            };
            outInsets->left   = clampInset(frameRect.left - callerWinRect.left);
            outInsets->top    = clampInset(frameRect.top - callerWinRect.top);
            outInsets->right  = clampInset(callerWinRect.right - frameRect.right);
            outInsets->bottom = clampInset(callerWinRect.bottom - frameRect.bottom);
            *outVisibleRect = GetVisibleBounds(callerWinRect, *outInsets);
            return true;
        }
        *outInsets = {0, 0, 0, 0};
        *outVisibleRect = callerWinRect;
        return true;
    }

    using SetThreadDpiAwarenessContext_t = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    static auto pSetThreadDpiCtx = reinterpret_cast<SetThreadDpiAwarenessContext_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));

    if (pSetThreadDpiCtx) {
        DPI_AWARENESS_CONTEXT prevCtx = pSetThreadDpiCtx(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        if (prevCtx) {
            RECT physWinRect{};
            RECT physFrameRect{};
            bool gotPhysWin = (GetWindowRect(hWnd, &physWinRect) != FALSE);
            bool gotPhysFrame = SUCCEEDED(
                DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &physFrameRect, sizeof(physFrameRect)));
            pSetThreadDpiCtx(prevCtx);

            if (gotPhysWin && gotPhysFrame) {
                LONG physW = physWinRect.right - physWinRect.left;
                LONG physH = physWinRect.bottom - physWinRect.top;
                LONG callerW = callerWinRect.right - callerWinRect.left;
                LONG callerH = callerWinRect.bottom - callerWinRect.top;

                auto scaleInset = [](LONG physInset, LONG callerDim, LONG physDim) -> LONG {
                    if (physDim <= 0 || callerDim <= 0 ||
                        physInset < 0 || physInset >= kMaxPhysicalInsetSanityPx) {
                        return 0;
                    }
                    return MulDiv(physInset, static_cast<int>(callerDim), static_cast<int>(physDim));
                };

                outInsets->left   = scaleInset(physFrameRect.left - physWinRect.left, callerW, physW);
                outInsets->top    = scaleInset(physFrameRect.top - physWinRect.top, callerH, physH);
                outInsets->right  = scaleInset(physWinRect.right - physFrameRect.right, callerW, physW);
                outInsets->bottom = scaleInset(physWinRect.bottom - physFrameRect.bottom, callerH, physH);
                *outVisibleRect = GetVisibleBounds(callerWinRect, *outInsets);
                return true;
            }
        }
    }

    *outInsets = {0, 0, 0, 0};
    *outVisibleRect = callerWinRect;
    return true;
}

RECT GetWindowFrameInsets(HWND hWnd) {
    RECT vis{}, insets{};
    if (GetNormalizedFrameAndInsets(hWnd, &vis, &insets)) {
        return insets;
    }
    return {0, 0, 0, 0};
}

bool IsIgnoredClassName(const WCHAR* className) {
    static constexpr const WCHAR* kIgnoredClasses[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"MultitaskingViewFrame",
        L"ForegroundStaging",
        L"ApplicationManager_DesktopShellWindow",
        L"EdgeUiInputTopWndClass",
        L"EdgeUiInputWndClass",
        L"NativeHWNDHost",
    };
    for (const WCHAR* ignored : kIgnoredClasses) {
        if (wcscmp(className, ignored) == 0) {
            return true;
        }
    }
    return false;
}

bool IsSegmentCovered(LONG start, LONG end, std::vector<std::pair<LONG, LONG>>& covered) {
    if (start >= end) return true;
    if (covered.empty()) return false;

    std::sort(covered.begin(), covered.end());
    LONG cur = start;
    for (const auto& seg : covered) {
        if (seg.first > cur) return false;
        cur = std::max(cur, seg.second);
        if (cur >= end) return true;
    }
    return cur >= end;
}

bool IsVerticalEdgeOccluded(LONG x, LONG y1, LONG y2, const std::vector<RECT>& occluders) {
    if (y1 >= y2) return true;
    std::vector<std::pair<LONG, LONG>> covered;
    for (const RECT& o : occluders) {
        if (o.left < x && x < o.right && o.top < y2 && o.bottom > y1) {
            covered.emplace_back(std::max(y1, o.top), std::min(y2, o.bottom));
        }
    }
    return IsSegmentCovered(y1, y2, covered);
}

bool IsHorizontalEdgeOccluded(LONG y, LONG x1, LONG x2, const std::vector<RECT>& occluders) {
    if (x1 >= x2) return true;
    std::vector<std::pair<LONG, LONG>> covered;
    for (const RECT& o : occluders) {
        if (o.top < y && y < o.bottom && o.left < x2 && o.right > x1) {
            covered.emplace_back(std::max(x1, o.left), std::min(x2, o.right));
        }
    }
    return IsSegmentCovered(x1, x2, covered);
}

BOOL CALLBACK EnumMonitorsProc(HMONITOR hMonitor, HDC, LPRECT, LPARAM lParam) {
    auto* monitors = reinterpret_cast<std::vector<MonitorBounds>*>(lParam);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMonitor, &mi)) {
        monitors->push_back({mi.rcWork, mi.rcMonitor});
    }
    return TRUE;
}

BOOL CALLBACK EnumSnapWindowsProc(HWND hWnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<SnapContext*>(lParam);
    if (hWnd == ctx->activeHwnd) {
        return TRUE;
    }

    if (!IsWindowVisible(hWnd) || IsIconic(hWnd)) {
        return TRUE;
    }

    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & (WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT))) {
        return TRUE;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }

    WCHAR className[kClassNameBufferSize] = {};
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 && IsIgnoredClassName(className)) {
        return TRUE;
    }

    RECT rc{}, dummyInsets{};
    if (!GetNormalizedFrameAndInsets(hWnd, &rc, &dummyInsets)) {
        return TRUE;
    }

    if ((rc.right - rc.left) < kMinTargetWindowSizePx ||
        (rc.bottom - rc.top) < kMinTargetWindowSizePx) {
        return TRUE;
    }

    ctx->windowTargets.push_back(rc);
    return TRUE;
}

SnapContext CollectSnapContext(HWND activeHwnd, const RECT& proposedVis) {
    SnapContext ctx;
    ctx.valid = true;
    ctx.activeHwnd = activeHwnd;
    ctx.activeMonitor = MonitorFromRect(&proposedVis, MONITOR_DEFAULTTONEAREST);

    if (g_settings.snapToScreenEdges.load(std::memory_order_relaxed)) {
        EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsProc, reinterpret_cast<LPARAM>(&ctx.monitors));
    }

    if (g_settings.snapToWindows.load(std::memory_order_relaxed) ||
        g_settings.snapToAlignedEdges.load(std::memory_order_relaxed)) {
        EnumWindows(EnumSnapWindowsProc, reinterpret_cast<LPARAM>(&ctx));
    }

    return ctx;
}

void GetMinMaxLimits(HWND hWnd, LONG* minW, LONG* minH, LONG* maxW, LONG* maxH) {
    MINMAXINFO mmi{};
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(g_minMaxMutex);
        auto it = g_minMaxCache.find(hWnd);
        if (it != g_minMaxCache.end()) {
            mmi = it->second;
            found = true;
        }
    }

    if (!found) {
        mmi.ptMinTrackSize.x = GetSystemMetrics(SM_CXMINTRACK);
        mmi.ptMinTrackSize.y = GetSystemMetrics(SM_CYMINTRACK);
        mmi.ptMaxTrackSize.x = GetSystemMetrics(SM_CXMAXTRACK);
        mmi.ptMaxTrackSize.y = GetSystemMetrics(SM_CYMAXTRACK);
        DefSubclassProc(hWnd, WM_GETMINMAXINFO, 0, reinterpret_cast<LPARAM>(&mmi));
        std::lock_guard<std::mutex> lock(g_minMaxMutex);
        if (!g_uninitializing.load(std::memory_order_relaxed)) {
            g_minMaxCache[hWnd] = mmi;
        }
    }

    *minW = std::max<LONG>(mmi.ptMinTrackSize.x, kMinWindowTrackFallback);
    *minH = std::max<LONG>(mmi.ptMinTrackSize.y, kMinWindowTrackFallback);
    *maxW = (mmi.ptMaxTrackSize.x > 0) ? mmi.ptMaxTrackSize.x : LONG_MAX;
    *maxH = (mmi.ptMaxTrackSize.y > 0) ? mmi.ptMaxTrackSize.y : LONG_MAX;
}

LONG GetScaledSnapDistance(HWND hWnd) {
    int baseDist = g_settings.snapDistance.load(std::memory_order_relaxed);
    if (baseDist <= 0) return 0;
    UINT dpi = SafeGetDpiForCoordinateSpace(hWnd);
    return MulDiv(baseDist, static_cast<int>(dpi), kBaseDpi);
}

void DecodeSizingEdge(WPARAM edge, bool* dragLeft, bool* dragTop, bool* dragRight, bool* dragBottom) {
    *dragLeft   = (edge == WMSZ_LEFT || edge == WMSZ_TOPLEFT || edge == WMSZ_BOTTOMLEFT);
    *dragRight  = (edge == WMSZ_RIGHT || edge == WMSZ_TOPRIGHT || edge == WMSZ_BOTTOMRIGHT);
    *dragTop    = (edge == WMSZ_TOP || edge == WMSZ_TOPLEFT || edge == WMSZ_TOPRIGHT);
    *dragBottom = (edge == WMSZ_BOTTOM || edge == WMSZ_BOTTOMLEFT || edge == WMSZ_BOTTOMRIGHT);
}

struct SnapResult {
    bool snappedX = false;
    bool snappedY = false;
};

SnapResult ApplySizingSnap(
    HWND hWnd,
    bool dragLeft,
    bool dragTop,
    bool dragRight,
    bool dragBottom,
    RECT* lprc,
    SnapContext* cachedCtx) {
    SnapResult result{};
    LONG snapDist = GetScaledSnapDistance(hWnd);
    if (snapDist <= 0 || !IsWindowResizableTopLevel(hWnd)) return result;
    if (!dragLeft && !dragRight && !dragTop && !dragBottom) return result;

    RECT border = GetWindowFrameInsets(hWnd);
    RECT vis = GetVisibleBounds(*lprc, border);

    LONG minW = kMinWindowTrackFallback, minH = kMinWindowTrackFallback;
    LONG maxW = LONG_MAX, maxH = LONG_MAX;
    GetMinMaxLimits(hWnd, &minW, &minH, &maxW, &maxH);

    if (!cachedCtx->valid) {
        *cachedCtx = CollectSnapContext(hWnd, vis);
    } else {
        cachedCtx->activeMonitor = MonitorFromRect(&vis, MONITOR_DEFAULTTONEAREST);
    }
    const SnapContext& ctx = *cachedCtx;

    bool snapScreen = g_settings.snapToScreenEdges.load(std::memory_order_relaxed);
    bool snapWin = g_settings.snapToWindows.load(std::memory_order_relaxed);
    bool snapAlign = g_settings.snapToAlignedEdges.load(std::memory_order_relaxed);
    bool checkOcclusion = g_settings.ignoreOccludedWindows.load(std::memory_order_relaxed);

    auto isValidWidth = [&](LONG newWinLeft, LONG newWinRight) {
        LONG w = newWinRight - newWinLeft;
        return w >= minW && w <= maxW;
    };
    auto isValidHeight = [&](LONG newWinTop, LONG newWinBottom) {
        LONG h = newWinBottom - newWinTop;
        return h >= minH && h <= maxH;
    };

    if (dragLeft || dragRight) {
        LONG curX = dragLeft ? vis.left : vis.right;
        LONG bestDelta = snapDist + 1;
        LONG bestX = curX;

        auto considerX = [&](LONG candX) {
            LONG delta = std::abs(candX - curX);
            if (delta <= snapDist && delta < bestDelta) {
                LONG newWinLeft  = dragLeft  ? (candX - border.left)  : lprc->left;
                LONG newWinRight = dragRight ? (candX + border.right) : lprc->right;
                if (isValidWidth(newWinLeft, newWinRight)) {
                    bestDelta = delta;
                    bestX = candX;
                }
            }
        };

        if (snapScreen) {
            for (const auto& mon : ctx.monitors) {
                if (vis.top < mon.monitor.bottom + snapDist && vis.bottom > mon.monitor.top - snapDist) {
                    considerX(mon.work.left);
                    considerX(mon.work.right);
                    considerX(mon.monitor.left);
                    considerX(mon.monitor.right);
                }
            }
        }

        if (snapWin || snapAlign) {
            std::vector<RECT> occluders;
            occluders.reserve(ctx.windowTargets.size());

            for (const RECT& t : ctx.windowTargets) {
                bool vOverlap = (vis.top < t.bottom + snapDist && vis.bottom > t.top - snapDist);
                bool sameMon = (MonitorFromRect(&t, MONITOR_DEFAULTTONEAREST) == ctx.activeMonitor);

                if (snapWin && vOverlap) {
                    LONG adjX = dragLeft ? t.right : t.left;
                    LONG segTop = std::max(t.top, vis.top - snapDist);
                    LONG segBot = std::min(t.bottom, vis.bottom + snapDist);
                    if (!checkOcclusion || !IsVerticalEdgeOccluded(adjX, segTop, segBot, occluders)) {
                        considerX(adjX);
                    }
                }

                if (snapAlign && sameMon) {
                    LONG alignX = dragLeft ? t.left : t.right;
                    if (!checkOcclusion || !IsVerticalEdgeOccluded(alignX, t.top, t.bottom, occluders)) {
                        considerX(alignX);
                    }
                }

                if (checkOcclusion) {
                    occluders.push_back(t);
                }
            }
        }

        if (bestDelta <= snapDist) {
            if (dragLeft) {
                lprc->left = bestX - border.left;
            } else {
                lprc->right = bestX + border.right;
            }
            result.snappedX = true;
        }
    }

    if (dragTop || dragBottom) {
        LONG curY = dragTop ? vis.top : vis.bottom;
        LONG bestDelta = snapDist + 1;
        LONG bestY = curY;

        auto considerY = [&](LONG candY) {
            LONG delta = std::abs(candY - curY);
            if (delta <= snapDist && delta < bestDelta) {
                LONG newWinTop    = dragTop    ? (candY - border.top)    : lprc->top;
                LONG newWinBottom = dragBottom ? (candY + border.bottom) : lprc->bottom;
                if (isValidHeight(newWinTop, newWinBottom)) {
                    bestDelta = delta;
                    bestY = candY;
                }
            }
        };

        if (snapScreen) {
            for (const auto& mon : ctx.monitors) {
                if (vis.left < mon.monitor.right + snapDist && vis.right > mon.monitor.left - snapDist) {
                    considerY(mon.work.top);
                    considerY(mon.work.bottom);
                    considerY(mon.monitor.top);
                    considerY(mon.monitor.bottom);
                }
            }
        }

        if (snapWin || snapAlign) {
            std::vector<RECT> occluders;
            occluders.reserve(ctx.windowTargets.size());

            for (const RECT& t : ctx.windowTargets) {
                bool hOverlap = (vis.left < t.right + snapDist && vis.right > t.left - snapDist);
                bool sameMon = (MonitorFromRect(&t, MONITOR_DEFAULTTONEAREST) == ctx.activeMonitor);

                if (snapWin && hOverlap) {
                    LONG adjY = dragTop ? t.bottom : t.top;
                    LONG segLeft = std::max(t.left, vis.left - snapDist);
                    LONG segRight = std::min(t.right, vis.right + snapDist);
                    if (!checkOcclusion || !IsHorizontalEdgeOccluded(adjY, segLeft, segRight, occluders)) {
                        considerY(adjY);
                    }
                }

                if (snapAlign && sameMon) {
                    LONG alignY = dragTop ? t.top : t.bottom;
                    if (!checkOcclusion || !IsHorizontalEdgeOccluded(alignY, t.left, t.right, occluders)) {
                        considerY(alignY);
                    }
                }

                if (checkOcclusion) {
                    occluders.push_back(t);
                }
            }
        }

        if (bestDelta <= snapDist) {
            if (dragTop) {
                lprc->top = bestY - border.top;
            } else {
                lprc->bottom = bestY + border.bottom;
            }
            result.snappedY = true;
        }
    }

    return result;
}

SnapResult ApplyMovingSnap(HWND hWnd, RECT* lprc, SnapContext* cachedCtx) {
    SnapResult result{};
    LONG snapDist = GetScaledSnapDistance(hWnd);
    if (snapDist <= 0 || !IsWindowResizableTopLevel(hWnd)) return result;

    RECT border = GetWindowFrameInsets(hWnd);
    RECT vis = GetVisibleBounds(*lprc, border);

    if (!cachedCtx->valid) {
        *cachedCtx = CollectSnapContext(hWnd, vis);
    } else {
        cachedCtx->activeMonitor = MonitorFromRect(&vis, MONITOR_DEFAULTTONEAREST);
    }
    const SnapContext& ctx = *cachedCtx;

    bool snapScreen = g_settings.snapToScreenEdges.load(std::memory_order_relaxed);
    bool snapWin = g_settings.snapToWindows.load(std::memory_order_relaxed);
    bool snapAlign = g_settings.snapToAlignedEdges.load(std::memory_order_relaxed);
    bool checkOcclusion = g_settings.ignoreOccludedWindows.load(std::memory_order_relaxed);

    LONG bestDeltaX = 0;
    LONG minAbsDeltaX = snapDist + 1;
    LONG bestDeltaY = 0;
    LONG minAbsDeltaY = snapDist + 1;

    auto considerDeltaX = [&](LONG delta) {
        LONG absD = std::abs(delta);
        if (absD <= snapDist && absD < minAbsDeltaX) {
            minAbsDeltaX = absD;
            bestDeltaX = delta;
        }
    };

    auto considerDeltaY = [&](LONG delta) {
        LONG absD = std::abs(delta);
        if (absD <= snapDist && absD < minAbsDeltaY) {
            minAbsDeltaY = absD;
            bestDeltaY = delta;
        }
    };

    if (snapScreen) {
        for (const auto& mon : ctx.monitors) {
            if (vis.top < mon.monitor.bottom + snapDist && vis.bottom > mon.monitor.top - snapDist) {
                considerDeltaX(mon.work.left - vis.left);
                considerDeltaX(mon.work.right - vis.right);
                considerDeltaX(mon.monitor.left - vis.left);
                considerDeltaX(mon.monitor.right - vis.right);
            }
            if (vis.left < mon.monitor.right + snapDist && vis.right > mon.monitor.left - snapDist) {
                considerDeltaY(mon.work.top - vis.top);
                considerDeltaY(mon.work.bottom - vis.bottom);
                considerDeltaY(mon.monitor.top - vis.top);
                considerDeltaY(mon.monitor.bottom - vis.bottom);
            }
        }
    }

    if (snapWin || snapAlign) {
        std::vector<RECT> occluders;
        occluders.reserve(ctx.windowTargets.size());

        for (const RECT& t : ctx.windowTargets) {
            bool vOverlap = (vis.top < t.bottom + snapDist && vis.bottom > t.top - snapDist);
            bool hOverlap = (vis.left < t.right + snapDist && vis.right > t.left - snapDist);
            bool sameMon = (MonitorFromRect(&t, MONITOR_DEFAULTTONEAREST) == ctx.activeMonitor);

            if (snapWin && vOverlap) {
                LONG segTop = std::max(t.top, vis.top - snapDist);
                LONG segBot = std::min(t.bottom, vis.bottom + snapDist);
                if (!checkOcclusion || !IsVerticalEdgeOccluded(t.right, segTop, segBot, occluders)) {
                    considerDeltaX(t.right - vis.left);
                }
                if (!checkOcclusion || !IsVerticalEdgeOccluded(t.left, segTop, segBot, occluders)) {
                    considerDeltaX(t.left - vis.right);
                }
            }

            if (snapAlign && sameMon) {
                if (!checkOcclusion || !IsVerticalEdgeOccluded(t.left, t.top, t.bottom, occluders)) {
                    considerDeltaX(t.left - vis.left);
                }
                if (!checkOcclusion || !IsVerticalEdgeOccluded(t.right, t.top, t.bottom, occluders)) {
                    considerDeltaX(t.right - vis.right);
                }
            }

            if (snapWin && hOverlap) {
                LONG segLeft = std::max(t.left, vis.left - snapDist);
                LONG segRight = std::min(t.right, vis.right + snapDist);
                if (!checkOcclusion || !IsHorizontalEdgeOccluded(t.bottom, segLeft, segRight, occluders)) {
                    considerDeltaY(t.bottom - vis.top);
                }
                if (!checkOcclusion || !IsHorizontalEdgeOccluded(t.top, segLeft, segRight, occluders)) {
                    considerDeltaY(t.top - vis.bottom);
                }
            }

            if (snapAlign && sameMon) {
                if (!checkOcclusion || !IsHorizontalEdgeOccluded(t.top, t.left, t.right, occluders)) {
                    considerDeltaY(t.top - vis.top);
                }
                if (!checkOcclusion || !IsHorizontalEdgeOccluded(t.bottom, t.left, t.right, occluders)) {
                    considerDeltaY(t.bottom - vis.bottom);
                }
            }

            if (checkOcclusion) {
                occluders.push_back(t);
            }
        }
    }

    if (minAbsDeltaX <= snapDist) {
        OffsetRect(lprc, bestDeltaX, 0);
        result.snappedX = true;
    }
    if (minAbsDeltaY <= snapDist) {
        OffsetRect(lprc, 0, bestDeltaY);
        result.snappedY = true;
    }

    return result;
}

LRESULT CALLBACK WindowSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR dwRefData);

void UnsubclassWindow(HWND hWnd) {
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        g_subclassedWindows.erase(hWnd);
    }
    {
        std::lock_guard<std::mutex> lock(g_minMaxMutex);
        g_minMaxCache.erase(hWnd);
    }
    if (IsWindow(hWnd)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, WindowSubclassProc);
    }
}

void StopAnimation(HWND hWnd, bool unsubclass) {
    bool wasRunning = false;
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        auto it = g_animStates.find(hWnd);
        if (it != g_animStates.end()) {
            wasRunning = it->second.running;
            g_animStates.erase(it);
        }
    }
    if (wasRunning && IsWindow(hWnd)) {
        KillTimer(hWnd, kAnimTimerId);
    }
    if (unsubclass) {
        UnsubclassWindow(hWnd);
    }
}

void ClearDragAndAnimState(HWND hWnd) {
    bool wasRunning = false;
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        g_dragStates.erase(hWnd);
        auto it = g_animStates.find(hWnd);
        if (it != g_animStates.end()) {
            wasRunning = it->second.running;
            g_animStates.erase(it);
        }
    }
    if (wasRunning && IsWindow(hWnd)) {
        KillTimer(hWnd, kAnimTimerId);
    }
}

SnapContext GetOrCreateDragSnapContext(HWND hWnd, const RECT& winRect) {
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        auto it = g_dragStates.find(hWnd);
        if (it != g_dragStates.end() && it->second.snapCtx.valid) {
            return it->second.snapCtx;
        }
    }

    RECT vis = GetVisibleBounds(winRect, GetWindowFrameInsets(hWnd));
    SnapContext ctx = CollectSnapContext(hWnd, vis);

    std::lock_guard<std::mutex> lock(g_animMutex);
    if (!g_uninitializing.load(std::memory_order_relaxed)) {
        g_dragStates[hWnd].snapCtx = ctx;
    }
    return ctx;
}

void UpdateDragVelocity(
    HWND hWnd,
    bool isSizing,
    bool dragLeft,
    bool dragTop,
    bool dragRight,
    bool dragBottom,
    const RECT& rect,
    const SnapResult& snapRes) {
    if (!g_settings.slidingAnimation.load(std::memory_order_relaxed)) {
        return;
    }

    double now = GetNowSeconds();
    std::lock_guard<std::mutex> lock(g_animMutex);
    auto& drag = g_dragStates[hWnd];

    if (!drag.active) {
        drag.active = true;
        drag.lastRect = rect;
        drag.lastTimeSec = now;
        drag.vel = {};
    }

    drag.isSizing = isSizing;
    drag.isMoving = !isSizing;
    drag.dragLeft = dragLeft;
    drag.dragTop = dragTop;
    drag.dragRight = dragRight;
    drag.dragBottom = dragBottom;

    double dt = now - drag.lastTimeSec;
    if (dt >= kMinDragSampleDtSec && dt <= kMaxDragSampleDtSec) {
        auto updateEdge = [&](double& v, LONG cur, LONG prev) {
            double inst = std::clamp(static_cast<double>(cur - prev) / dt, -kMaxVelocityPxPerSec, kMaxVelocityPxPerSec);
            v = kVelocitySmoothingAlpha * inst + (1.0 - kVelocitySmoothingAlpha) * v;
        };

        if (isSizing) {
            if (dragLeft)   updateEdge(drag.vel.left,   rect.left,   drag.lastRect.left);
            if (dragRight)  updateEdge(drag.vel.right,  rect.right,  drag.lastRect.right);
            if (dragTop)    updateEdge(drag.vel.top,    rect.top,    drag.lastRect.top);
            if (dragBottom) updateEdge(drag.vel.bottom, rect.bottom, drag.lastRect.bottom);
        } else {
            updateEdge(drag.vel.left, rect.left, drag.lastRect.left);
            updateEdge(drag.vel.top,  rect.top,  drag.lastRect.top);
            drag.vel.right = drag.vel.left;
            drag.vel.bottom = drag.vel.top;
        }

        drag.lastRect = rect;
        drag.lastTimeSec = now;
    } else if (dt > kMaxDragSampleDtSec) {
        drag.vel = {};
        drag.lastRect = rect;
        drag.lastTimeSec = now;
    }

    if (snapRes.snappedX) {
        drag.vel.left = 0.0;
        drag.vel.right = 0.0;
    }
    if (snapRes.snappedY) {
        drag.vel.top = 0.0;
        drag.vel.bottom = 0.0;
    }
}

void OnEnterSizeMove(HWND hWnd) {
    StopAnimation(hWnd, false);
    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) return;

    std::lock_guard<std::mutex> lock(g_animMutex);
    if (g_uninitializing.load(std::memory_order_relaxed)) return;

    DragTrackState drag{};
    drag.active = true;
    drag.lastRect = rc;
    drag.lastTimeSec = GetNowSeconds();
    g_dragStates[hWnd] = std::move(drag);
}

bool OnExitSizeMove(HWND hWnd) {
    DragTrackState drag{};
    bool hasDrag = false;
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        auto it = g_dragStates.find(hWnd);
        if (it != g_dragStates.end()) {
            drag = std::move(it->second);
            hasDrag = true;
            g_dragStates.erase(it);
        }
    }

    if (!hasDrag || !drag.active || !g_settings.slidingAnimation.load(std::memory_order_relaxed)) {
        return false;
    }
    if (drag.isMoving && !g_settings.snapOnMove.load(std::memory_order_relaxed)) {
        return false;
    }
    if (!drag.isSizing && !drag.isMoving) {
        return false;
    }
    if (!IsWindowResizableTopLevel(hWnd)) {
        return false;
    }

    double now = GetNowSeconds();
    if ((now - drag.lastTimeSec) > kVelocityIdleCutoffSec) {
        return false;
    }

    double maxSpeed = std::max({
        std::abs(drag.vel.left),
        std::abs(drag.vel.top),
        std::abs(drag.vel.right),
        std::abs(drag.vel.bottom),
    });
    if (maxSpeed < kMinStartVelocityPxPerSec) {
        return false;
    }

    RECT rc{};
    if (!GetWindowRect(hWnd, &rc)) {
        return false;
    }

    AnimState anim{};
    anim.running = true;
    anim.isSizing = drag.isSizing;
    anim.dragLeft = drag.dragLeft;
    anim.dragTop = drag.dragTop;
    anim.dragRight = drag.dragRight;
    anim.dragBottom = drag.dragBottom;
    anim.left = static_cast<double>(rc.left);
    anim.top = static_cast<double>(rc.top);
    anim.right = static_cast<double>(rc.right);
    anim.bottom = static_cast<double>(rc.bottom);
    anim.lastAppliedRect = rc;
    anim.lastTimeSec = now;
    anim.vel = drag.vel;
    anim.snapCtx = std::move(drag.snapCtx);

    if (!anim.dragLeft)   anim.vel.left = 0.0;
    if (!anim.dragTop)    anim.vel.top = 0.0;
    if (!anim.dragRight)  anim.vel.right = 0.0;
    if (!anim.dragBottom) anim.vel.bottom = 0.0;
    if (!anim.isSizing) {
        anim.vel.left = drag.vel.left;
        anim.vel.top = drag.vel.top;
        anim.vel.right = drag.vel.left;
        anim.vel.bottom = drag.vel.top;
    }

    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        if (g_uninitializing.load(std::memory_order_relaxed)) return false;
        g_animStates[hWnd] = std::move(anim);
    }

    if (!SetTimer(hWnd, kAnimTimerId, kAnimTimerIntervalMs, nullptr)) {
        std::lock_guard<std::mutex> lock(g_animMutex);
        g_animStates.erase(hWnd);
        return false;
    }

    return true;
}

void StepWindowAnimation(HWND hWnd) {
    if (g_uninitializing.load(std::memory_order_relaxed) || !IsWindowResizableTopLevel(hWnd)) {
        StopAnimation(hWnd, true);
        return;
    }

    AnimState anim{};
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        auto it = g_animStates.find(hWnd);
        if (it == g_animStates.end() || !it->second.running) {
            return;
        }
        anim = std::move(it->second);
    }

    RECT curWinRect{};
    if (!GetWindowRect(hWnd, &curWinRect) || !EqualRect(&curWinRect, &anim.lastAppliedRect)) {
        // External move/resize (e.g. Win+Arrow or app self-resize): yield immediately
        StopAnimation(hWnd, true);
        return;
    }

    double now = GetNowSeconds();
    double dt = std::clamp(now - anim.lastTimeSec, kMinDragSampleDtSec, kMaxAnimStepDtSec);
    anim.lastTimeSec = now;

    int slowdown = g_settings.slidingAnimationSlowdown.load(std::memory_order_relaxed);
    double decay = std::pow((100.0 - static_cast<double>(slowdown)) / 100.0, dt * kReferenceFrameRate);

    auto stepVel = [&](double& v) {
        v *= decay;
        if (std::abs(v) < kVelocityStopThresholdPxPerSec) {
            v = 0.0;
        }
    };

    if (anim.isSizing) {
        if (anim.dragLeft) {
            stepVel(anim.vel.left);
            anim.left += anim.vel.left * dt;
        }
        if (anim.dragTop) {
            stepVel(anim.vel.top);
            anim.top += anim.vel.top * dt;
        }
        if (anim.dragRight) {
            stepVel(anim.vel.right);
            anim.right += anim.vel.right * dt;
        }
        if (anim.dragBottom) {
            stepVel(anim.vel.bottom);
            anim.bottom += anim.vel.bottom * dt;
        }
    } else {
        stepVel(anim.vel.left);
        stepVel(anim.vel.top);
        double dx = anim.vel.left * dt;
        double dy = anim.vel.top * dt;
        anim.left += dx;
        anim.right += dx;
        anim.top += dy;
        anim.bottom += dy;
        anim.vel.right = anim.vel.left;
        anim.vel.bottom = anim.vel.top;
    }

    RECT targetRect{
        std::lround(anim.left),
        std::lround(anim.top),
        std::lround(anim.right),
        std::lround(anim.bottom),
    };

    if (anim.isSizing) {
        LONG minW = kMinWindowTrackFallback, minH = kMinWindowTrackFallback;
        LONG maxW = LONG_MAX, maxH = LONG_MAX;
        GetMinMaxLimits(hWnd, &minW, &minH, &maxW, &maxH);

        if (anim.dragLeft) {
            LONG clampedW = std::clamp(targetRect.right - targetRect.left, minW, maxW);
            targetRect.left = targetRect.right - clampedW;
        }
        if (anim.dragRight) {
            LONG clampedW = std::clamp(targetRect.right - targetRect.left, minW, maxW);
            targetRect.right = targetRect.left + clampedW;
        }
        if (anim.dragTop) {
            LONG clampedH = std::clamp(targetRect.bottom - targetRect.top, minH, maxH);
            targetRect.top = targetRect.bottom - clampedH;
        }
        if (anim.dragBottom) {
            LONG clampedH = std::clamp(targetRect.bottom - targetRect.top, minH, maxH);
            targetRect.bottom = targetRect.top + clampedH;
        }
    }

    if (g_settings.snapWhenSliding.load(std::memory_order_relaxed) && IsSnappingActive()) {
        SnapResult snapRes{};
        if (anim.isSizing) {
            snapRes = ApplySizingSnap(
                hWnd, anim.dragLeft, anim.dragTop, anim.dragRight, anim.dragBottom, &targetRect, &anim.snapCtx);
        } else {
            snapRes = ApplyMovingSnap(hWnd, &targetRect, &anim.snapCtx);
        }

        if (snapRes.snappedX) {
            anim.left = static_cast<double>(targetRect.left);
            anim.right = static_cast<double>(targetRect.right);
            anim.vel.left = 0.0;
            anim.vel.right = 0.0;
        }
        if (snapRes.snappedY) {
            anim.top = static_cast<double>(targetRect.top);
            anim.bottom = static_cast<double>(targetRect.bottom);
            anim.vel.top = 0.0;
            anim.vel.bottom = 0.0;
        }
    }

    LONG newW = targetRect.right - targetRect.left;
    LONG newH = targetRect.bottom - targetRect.top;
    if (!EqualRect(&targetRect, &curWinRect)) {
        UINT swpFlags = SWP_NOZORDER | SWP_NOACTIVATE;
        if (targetRect.left == curWinRect.left && targetRect.top == curWinRect.top) {
            swpFlags |= SWP_NOMOVE;
        }
        if (newW == (curWinRect.right - curWinRect.left) &&
            newH == (curWinRect.bottom - curWinRect.top)) {
            swpFlags |= SWP_NOSIZE;
        }

        SetWindowPos(hWnd, nullptr, targetRect.left, targetRect.top, newW, newH, swpFlags);

        RECT actualRect{};
        if (GetWindowRect(hWnd, &actualRect)) {
            anim.lastAppliedRect = actualRect;
            if (anim.isSizing) {
                if (anim.dragLeft && actualRect.left != targetRect.left) {
                    anim.left = static_cast<double>(actualRect.left);
                    anim.vel.left = 0.0;
                }
                if (anim.dragTop && actualRect.top != targetRect.top) {
                    anim.top = static_cast<double>(actualRect.top);
                    anim.vel.top = 0.0;
                }
                if (anim.dragRight && actualRect.right != targetRect.right) {
                    anim.right = static_cast<double>(actualRect.right);
                    anim.vel.right = 0.0;
                }
                if (anim.dragBottom && actualRect.bottom != targetRect.bottom) {
                    anim.bottom = static_cast<double>(actualRect.bottom);
                    anim.vel.bottom = 0.0;
                }
            }
        }
    } else {
        anim.lastAppliedRect = curWinRect;
    }

    bool stillMoving = (std::abs(anim.vel.left) > 0.0 || std::abs(anim.vel.top) > 0.0 ||
                        std::abs(anim.vel.right) > 0.0 || std::abs(anim.vel.bottom) > 0.0);
    if (!stillMoving) {
        StopAnimation(hWnd, true);
        return;
    }

    std::lock_guard<std::mutex> lock(g_animMutex);
    auto it = g_animStates.find(hWnd);
    if (it != g_animStates.end()) {
        it->second = std::move(anim);
    }
}

LRESULT CALLBACK WindowSubclassProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    DWORD_PTR dwRefData) {
    HookRefCountScope refScope;

    if (uMsg == WM_NCDESTROY) {
        ClearDragAndAnimState(hWnd);
        {
            std::lock_guard<std::mutex> lock(g_subclassedMutex);
            g_subclassedWindows.erase(hWnd);
        }
        {
            std::lock_guard<std::mutex> lock(g_minMaxMutex);
            g_minMaxCache.erase(hWnd);
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_uninitializing.load(std::memory_order_relaxed)) {
        if (uMsg == WM_TIMER && wParam == kAnimTimerId) {
            KillTimer(hWnd, kAnimTimerId);
            return 0;
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    switch (uMsg) {
        case WM_GETMINMAXINFO: {
            LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (lParam) {
                std::lock_guard<std::mutex> lock(g_minMaxMutex);
                if (!g_uninitializing.load(std::memory_order_relaxed)) {
                    g_minMaxCache[hWnd] = *reinterpret_cast<const MINMAXINFO*>(lParam);
                }
            }
            return res;
        }

        case WM_ENTERSIZEMOVE: {
            OnEnterSizeMove(hWnd);
            break;
        }

        case WM_SIZING: {
            if (lParam) {
                auto* lprc = reinterpret_cast<RECT*>(lParam);
                bool dLeft = false, dTop = false, dRight = false, dBottom = false;
                DecodeSizingEdge(wParam, &dLeft, &dTop, &dRight, &dBottom);

                SnapContext ctx = GetOrCreateDragSnapContext(hWnd, *lprc);
                SnapResult snapRes{};
                if (IsSnappingActive()) {
                    snapRes = ApplySizingSnap(hWnd, dLeft, dTop, dRight, dBottom, lprc, &ctx);
                }
                UpdateDragVelocity(hWnd, true, dLeft, dTop, dRight, dBottom, *lprc, snapRes);
            }
            break;
        }

        case WM_MOVING: {
            if (lParam && g_settings.snapOnMove.load(std::memory_order_relaxed)) {
                auto* lprc = reinterpret_cast<RECT*>(lParam);
                SnapContext ctx = GetOrCreateDragSnapContext(hWnd, *lprc);
                SnapResult snapRes{};
                if (IsSnappingActive()) {
                    snapRes = ApplyMovingSnap(hWnd, lprc, &ctx);
                }
                UpdateDragVelocity(hWnd, false, true, true, true, true, *lprc, snapRes);
            }
            break;
        }

        case WM_EXITSIZEMOVE: {
            if (!OnExitSizeMove(hWnd)) {
                UnsubclassWindow(hWnd);
            }
            break;
        }

        case WM_SIZE: {
            if (wParam == SIZE_MINIMIZED || wParam == SIZE_MAXIMIZED) {
                StopAnimation(hWnd, true);
            }
            break;
        }

        case WM_TIMER: {
            if (wParam == kAnimTimerId) {
                StepWindowAnimation(hWnd);
                return 0;
            }
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void EnsureWindowSubclassed(HWND hWnd) {
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    if (style & WS_CHILD) {
        return;
    }

    WCHAR className[kClassNameBufferSize] = {};
    if (GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 && IsIgnoredClassName(className)) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        if (g_subclassedWindows.find(hWnd) != g_subclassedWindows.end()) {
            return;
        }
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, WindowSubclassProc, 0)) {
        bool removeNow = false;
        {
            std::lock_guard<std::mutex> lock(g_subclassedMutex);
            if (g_uninitializing.load(std::memory_order_relaxed)) {
                removeNow = true;
            } else {
                g_subclassedWindows.insert(hWnd);
            }
        }
        if (removeNow) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, WindowSubclassProc);
        }
    }
}

LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam) {
    HookRefCountScope refScope;

    if (nCode == HC_ACTION && !g_uninitializing.load(std::memory_order_relaxed)) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp && cwp->hwnd) {
            bool shouldSubclass = (cwp->message == WM_ENTERSIZEMOVE || cwp->message == WM_SIZING ||
                                   (cwp->message == WM_MOVING &&
                                    g_settings.snapOnMove.load(std::memory_order_relaxed)));
            if (shouldSubclass) {
                EnsureWindowSubclassed(cwp->hwnd);
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void EnsureCurrentThreadHook() {
    if (g_threadHookAttempted) {
        return;
    }
    g_threadHookAttempted = true;

    std::lock_guard<std::mutex> guard(g_allThreadHooksMutex);
    if (g_uninitializing.load(std::memory_order_relaxed)) {
        return;
    }
    g_threadHook = SetWindowsHookExW(WH_CALLWNDPROC, CallWndProc, nullptr, GetCurrentThreadId());
    if (g_threadHook) {
        g_allThreadHooks.insert(g_threadHook);
    }
}

using GetMessageW_t = decltype(&GetMessageW);
GetMessageW_t GetMessageW_Original;
BOOL WINAPI GetMessageW_Hook(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax) {
    if (!g_threadHookAttempted) {
        HookRefCountScope refScope;
        if (!g_uninitializing.load(std::memory_order_relaxed)) {
            EnsureCurrentThreadHook();
        }
    }
    [[clang::musttail]] return GetMessageW_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
}

using GetMessageA_t = decltype(&GetMessageA);
GetMessageA_t GetMessageA_Original;
BOOL WINAPI GetMessageA_Hook(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax) {
    if (!g_threadHookAttempted) {
        HookRefCountScope refScope;
        if (!g_uninitializing.load(std::memory_order_relaxed)) {
            EnsureCurrentThreadHook();
        }
    }
    [[clang::musttail]] return GetMessageA_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax);
}

using PeekMessageW_t = decltype(&PeekMessageW);
PeekMessageW_t PeekMessageW_Original;
BOOL WINAPI PeekMessageW_Hook(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg) {
    if (!g_threadHookAttempted) {
        HookRefCountScope refScope;
        if (!g_uninitializing.load(std::memory_order_relaxed)) {
            EnsureCurrentThreadHook();
        }
    }
    [[clang::musttail]] return PeekMessageW_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg);
}

using PeekMessageA_t = decltype(&PeekMessageA);
PeekMessageA_t PeekMessageA_Original;
BOOL WINAPI PeekMessageA_Hook(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg) {
    if (!g_threadHookAttempted) {
        HookRefCountScope refScope;
        if (!g_uninitializing.load(std::memory_order_relaxed)) {
            EnsureCurrentThreadHook();
        }
    }
    [[clang::musttail]] return PeekMessageA_Original(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg);
}

}  // namespace

BOOL WINAPI DllMain(HINSTANCE, DWORD fdwReason, LPVOID) {
    if (fdwReason == DLL_THREAD_DETACH && g_threadHook) {
        std::lock_guard<std::mutex> guard(g_allThreadHooksMutex);
        if (g_allThreadHooks.erase(g_threadHook)) {
            UnhookWindowsHookEx(g_threadHook);
        }
        g_threadHook = nullptr;
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    LoadSettings();

    if (!WindhawkUtils::SetFunctionHook(GetMessageW, GetMessageW_Hook, &GetMessageW_Original) ||
        !WindhawkUtils::SetFunctionHook(GetMessageA, GetMessageA_Hook, &GetMessageA_Original) ||
        !WindhawkUtils::SetFunctionHook(PeekMessageW, PeekMessageW_Hook, &PeekMessageW_Original) ||
        !WindhawkUtils::SetFunctionHook(PeekMessageA, PeekMessageA_Hook, &PeekMessageA_Original)) {
        Wh_Log(L"Failed to hook message loop functions");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    g_uninitializing.store(true, std::memory_order_release);

    std::vector<HWND> animHwnds;
    {
        std::lock_guard<std::mutex> lock(g_animMutex);
        animHwnds.reserve(g_animStates.size());
        for (const auto& [hWnd, state] : g_animStates) {
            if (state.running) {
                animHwnds.push_back(hWnd);
            }
        }
        g_animStates.clear();
        g_dragStates.clear();
    }
    for (HWND hWnd : animHwnds) {
        if (IsWindow(hWnd)) {
            KillTimer(hWnd, kAnimTimerId);
        }
    }

    {
        std::lock_guard<std::mutex> guard(g_allThreadHooksMutex);
        for (HHOOK hook : g_allThreadHooks) {
            UnhookWindowsHookEx(hook);
        }
        g_allThreadHooks.clear();
    }

    std::vector<HWND> windowsToUnsubclass;
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        windowsToUnsubclass.assign(g_subclassedWindows.begin(), g_subclassedWindows.end());
        g_subclassedWindows.clear();
    }
    for (HWND hWnd : windowsToUnsubclass) {
        if (IsWindow(hWnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, WindowSubclassProc);
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_minMaxMutex);
        g_minMaxCache.clear();
    }

    while (g_hookRefCount.load(std::memory_order_acquire) > 0) {
        Sleep(kUninitPollIntervalMs);
    }
}
