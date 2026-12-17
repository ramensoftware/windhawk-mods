// ==WindhawkMod==
// @id              zalo-multi-monitor-notifications
// @name            Zalo Multi-Monitor Notifications
// @description     Display Zalo PC notification popups on all monitors (or selected/secondary monitors) with DWM live mirroring and click forwarding
// @version         1.0.0
// @author          Elmca
// @github          https://github.com/elmtrung
// @donateUrl       https://img.vietqr.io/image/VCB-9762550811-compact2.png?addInfo=Donate%20Zalo%20Multi%20Monitor%20Notifications
// @include         Zalo.exe
// @compilerOptions -luser32 -lgdi32 -ldwmapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Zalo Multi-Monitor Notifications

Displays Zalo PC notification popups simultaneously across all monitors (or on
selected/secondary monitors) without flickering.

## Features
- **All monitors (mirror simultaneously)** *(default)*: Keeps Zalo's native
  notification popup on your anchor monitor (primary by default) and mirrors
  live GPU-accelerated copies to every other monitor using Windows DWM
  Thumbnails (`DwmRegisterThumbnail`).
- **Secondary monitor only (relocate)**: Moves the native Zalo notification
  popup directly to the first secondary monitor before it appears.
- **Selected monitors**: Choose specific 1-based monitor numbers (e.g., `1,2`)
  matching `EnumDisplayMonitors` order.
- **Interactive Click Forwarding**: Left-click or right-click directly on any
  mirrored popup on a secondary monitor to interact with or dismiss the real
  Zalo notification.
- **Per-Monitor DPI & Stacked Popups**: Automatically scales mirrored popups
  across mixed-DPI monitors and preserves vertical stacking offsets when
  multiple notifications appear at once.
- **Zero Idle CPU Usage**: The lightweight sync timer runs only while a
  notification popup is visible on screen.

## Settings
- **Display mode**: `all`, `secondary`, or `selected`.
- **Selected monitors**: Comma-separated 1-based monitor numbers (used when
  Display mode is set to `Selected monitors`). Monitor numbers follow
  `EnumDisplayMonitors` order for the current session.
- **Anchor monitor**: Choose whether the real Zalo popup sits on the primary
  monitor or the first secondary monitor.
- **Margin (px)**: Edge margin used when relocating popups to the anchor
  monitor (`0`–`200`).
- **Forward clicks from mirrored popups**: Enables or disables click forwarding
  from mirrored overlays to the native Zalo popup.
- **Mirrored popup opacity**: Opacity of DWM mirror overlays (`50`–`255`).

## Support
If you find this mod useful, you can support the author via **VietQR**
(Vietcombank `9762550811`) using the donate link on this mod page.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- displayMode: all
  $name: Display mode
  $description: Choose whether notifications appear on all monitors, secondary monitor only, or selected monitors.
  $options:
  - all: All monitors (mirror simultaneously)
  - secondary: Secondary monitor only (relocate)
  - selected: Selected monitors
- selectedMonitors: "1,2"
  $name: Selected monitors
  $description: >-
    Comma-separated 1-based monitor numbers (e.g. 1,2), used only when Display mode is set to Selected monitors.
- anchorMonitor: primary
  $name: Anchor monitor
  $description: Monitor where the real Zalo notification popup is placed; other target monitors show live DWM mirrors.
  $options:
  - primary: Primary monitor
  - secondary: First secondary monitor
- margin: 16
  $name: Margin (px)
  $description: Distance in pixels from the monitor work area edge when relocating popups (0 - 200).
- enableClickForward: true
  $name: Forward clicks from mirrored popups
  $description: Forward left/right mouse clicks from mirrored popups on other monitors to the real Zalo notification.
- mirrorOpacity: 255
  $name: Mirrored popup opacity
  $description: Opacity of DWM mirror overlays from 50 to 255 (255 = fully opaque).
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <windows.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#ifndef DWMWA_TRANSITIONS_FORCEDISABLED
#define DWMWA_TRANSITIONS_FORCEDISABLED 3
#endif

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFE
#endif

namespace {

constexpr wchar_t kControllerClassName[] = L"ZaloMultiMonNotiController";
constexpr wchar_t kMirrorClassName[] = L"ZaloMultiMonNotiMirror";

constexpr UINT WM_APP_TRACK_POPUP = WM_APP + 101;
constexpr UINT WM_APP_HIDE_POPUP = WM_APP + 102;
constexpr UINT WM_APP_REMOVE_POPUP = WM_APP + 103;
constexpr UINT WM_APP_REFRESH_ALL = WM_APP + 104;

constexpr UINT_PTR IDT_SYNC_TIMER = 1001;
constexpr UINT kSyncTimerIntervalMs = 100;

enum class DisplayMode {
    All,
    SecondaryOnly,
    Selected,
};

enum class AnchorPreference {
    Primary,
    Secondary,
};

struct Settings {
    DisplayMode displayMode = DisplayMode::All;
    std::vector<int> selectedMonitors = {1, 2};
    AnchorPreference anchorMonitor = AnchorPreference::Primary;
    int margin = 16;
    bool enableClickForward = true;
    BYTE mirrorOpacity = 255;
};

struct MonitorEntry {
    HMONITOR hMonitor = nullptr;
    int index = 0;  // 1-based EnumDisplayMonitors index
    bool isPrimary = false;
    RECT rcMonitor = {};
    RECT rcWork = {};
    UINT dpi = 96;
};

struct MonitorPlan {
    bool hasAnchor = false;
    MonitorEntry anchorMon = {};
    std::vector<MonitorEntry> mirrorMonitors;
};

struct MirrorInstance {
    HMONITOR targetMonitor = nullptr;
    HWND hMirrorWnd = nullptr;
    HTHUMBNAIL hThumbnail = nullptr;
    RECT lastRect = {};
    BYTE lastOpacity = 0;
};

struct TrackedPopup {
    std::vector<MirrorInstance> mirrors;
};

struct ClickForwardArgs {
    HWND hRealWnd = nullptr;
    int targetX = 0;
    int targetY = 0;
    bool isRightClick = false;
};

using CreateWindowExW_t = HWND(WINAPI*)(DWORD dwExStyle,
                                        LPCWSTR lpClassName,
                                        LPCWSTR lpWindowName,
                                        DWORD dwStyle,
                                        int X,
                                        int Y,
                                        int nWidth,
                                        int nHeight,
                                        HWND hWndParent,
                                        HMENU hMenu,
                                        HINSTANCE hInstance,
                                        LPVOID lpParam);

using SetWindowPos_t = BOOL(WINAPI*)(HWND hWnd,
                                     HWND hWndInsertAfter,
                                     int X,
                                     int Y,
                                     int cx,
                                     int cy,
                                     UINT uFlags);

using MoveWindow_t = BOOL(WINAPI*)(HWND hWnd,
                                   int X,
                                   int Y,
                                   int nWidth,
                                   int nHeight,
                                   BOOL bRepaint);

using ShowWindow_t = BOOL(WINAPI*)(HWND hWnd, int nCmdShow);

using DestroyWindow_t = BOOL(WINAPI*)(HWND hWnd);

using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR hMonitor,
                                            int dpiType,
                                            UINT* dpiX,
                                            UINT* dpiY);

CreateWindowExW_t CreateWindowExW_Original = nullptr;
SetWindowPos_t SetWindowPos_Original = nullptr;
MoveWindow_t MoveWindow_Original = nullptr;
ShowWindow_t ShowWindow_Original = nullptr;
DestroyWindow_t DestroyWindow_Original = nullptr;

GetDpiForMonitor_t g_getDpiForMonitor = nullptr;
HMODULE g_shcoreModule = nullptr;

std::mutex g_settingsMutex;
Settings g_settings;

std::atomic<bool> g_shuttingDown{false};
std::atomic<DWORD> g_mirrorThreadId{0};
std::atomic<HWND> g_controllerHwnd{nullptr};
std::atomic<bool> g_clickForwardBusy{false};

std::mutex g_clickWorkerMutex;
HANDLE g_clickWorkerThread = nullptr;

HANDLE g_mirrorThread = nullptr;
HANDLE g_threadReadyEvent = nullptr;

// Accessed only on the mirror manager thread.
std::map<HWND, TrackedPopup> g_trackedPopups;
bool g_timerRunning = false;

HINSTANCE GetCurrentModuleInstance() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetCurrentModuleInstance),
                       &hMod);
    return hMod ? hMod : GetModuleHandleW(nullptr);
}

HWND CallCreateWindowExW(DWORD dwExStyle,
                         LPCWSTR lpClassName,
                         LPCWSTR lpWindowName,
                         DWORD dwStyle,
                         int X,
                         int Y,
                         int nWidth,
                         int nHeight,
                         HWND hWndParent,
                         HMENU hMenu,
                         HINSTANCE hInstance,
                         LPVOID lpParam) {
    if (CreateWindowExW_Original) {
        return CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                        dwStyle, X, Y, nWidth, nHeight,
                                        hWndParent, hMenu, hInstance, lpParam);
    }
    return CreateWindowExW(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y,
                           nWidth, nHeight, hWndParent, hMenu, hInstance,
                           lpParam);
}

BOOL CallSetWindowPos(HWND hWnd,
                      HWND hWndInsertAfter,
                      int X,
                      int Y,
                      int cx,
                      int cy,
                      UINT uFlags) {
    if (SetWindowPos_Original) {
        return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                     uFlags);
    }
    return SetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

BOOL CallShowWindow(HWND hWnd, int nCmdShow) {
    if (ShowWindow_Original) {
        return ShowWindow_Original(hWnd, nCmdShow);
    }
    return ShowWindow(hWnd, nCmdShow);
}

BOOL CallDestroyWindow(HWND hWnd) {
    if (DestroyWindow_Original) {
        return DestroyWindow_Original(hWnd);
    }
    return DestroyWindow(hWnd);
}

Settings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

std::vector<int> ParseSelectedMonitors(PCWSTR str) {
    std::vector<int> result;
    if (!str) {
        return result;
    }

    int value = 0;
    bool inNumber = false;
    for (const wchar_t* p = str; *p != L'\0'; ++p) {
        if (*p >= L'0' && *p <= L'9') {
            inNumber = true;
            if (value < 1000) {
                value = value * 10 + (*p - L'0');
            }
        } else {
            if (inNumber && value > 0) {
                if (std::find(result.begin(), result.end(), value) ==
                    result.end()) {
                    result.push_back(value);
                }
            }
            value = 0;
            inNumber = false;
        }
    }
    if (inNumber && value > 0) {
        if (std::find(result.begin(), result.end(), value) == result.end()) {
            result.push_back(value);
        }
    }
    return result;
}

void LoadSettings() {
    Settings next;

    PCWSTR displayModeStr = Wh_GetStringSetting(L"displayMode");
    if (displayModeStr) {
        if (wcscmp(displayModeStr, L"secondary") == 0) {
            next.displayMode = DisplayMode::SecondaryOnly;
        } else if (wcscmp(displayModeStr, L"selected") == 0) {
            next.displayMode = DisplayMode::Selected;
        } else {
            next.displayMode = DisplayMode::All;
        }
        Wh_FreeStringSetting(displayModeStr);
    }

    PCWSTR selectedStr = Wh_GetStringSetting(L"selectedMonitors");
    if (selectedStr) {
        next.selectedMonitors = ParseSelectedMonitors(selectedStr);
        Wh_FreeStringSetting(selectedStr);
    }
    if (next.selectedMonitors.empty()) {
        next.selectedMonitors = {1, 2};
    }

    PCWSTR anchorStr = Wh_GetStringSetting(L"anchorMonitor");
    if (anchorStr) {
        if (wcscmp(anchorStr, L"secondary") == 0) {
            next.anchorMonitor = AnchorPreference::Secondary;
        } else {
            next.anchorMonitor = AnchorPreference::Primary;
        }
        Wh_FreeStringSetting(anchorStr);
    }

    int margin = Wh_GetIntSetting(L"margin");
    next.margin = (margin >= 0 && margin <= 200) ? margin : 16;

    next.enableClickForward = (Wh_GetIntSetting(L"enableClickForward") != 0);

    int opacity = Wh_GetIntSetting(L"mirrorOpacity");
    if (opacity < 50 || opacity > 255) {
        opacity = 255;
    }
    next.mirrorOpacity = static_cast<BYTE>(opacity);

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(next);
    }
}

UINT QueryMonitorDpi(HMONITOR hMonitor) {
    if (g_getDpiForMonitor && hMonitor) {
        UINT dpiX = 96;
        UINT dpiY = 96;
        if (SUCCEEDED(g_getDpiForMonitor(
                hMonitor, 0 /* MDT_EFFECTIVE_DPI */, &dpiX, &dpiY)) &&
            dpiX > 0) {
            return dpiX;
        }
    }
    return 96;
}

BOOL CALLBACK EnumMonitorsCallback(HMONITOR hMonitor,
                                     HDC hdcMonitor,
                                     LPRECT lprcMonitor,
                                     LPARAM dwData) {
    auto* list = reinterpret_cast<std::vector<MonitorEntry>*>(dwData);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hMonitor, &mi)) {
        return TRUE;
    }
    if (mi.rcWork.right <= mi.rcWork.left ||
        mi.rcWork.bottom <= mi.rcWork.top) {
        return TRUE;
    }

    MonitorEntry entry;
    entry.hMonitor = hMonitor;
    entry.index = static_cast<int>(list->size()) + 1;
    entry.isPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    entry.rcMonitor = mi.rcMonitor;
    entry.rcWork = mi.rcWork;
    entry.dpi = QueryMonitorDpi(hMonitor);
    list->push_back(entry);
    return TRUE;
}

std::vector<MonitorEntry> EnumerateMonitors() {
    std::vector<MonitorEntry> monitors;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsCallback,
                        reinterpret_cast<LPARAM>(&monitors));
    return monitors;
}

const MonitorEntry* FindMonitorByHandle(
    const std::vector<MonitorEntry>& monitors,
    HMONITOR hMonitor) {
    if (!hMonitor) {
        return nullptr;
    }
    for (const auto& mon : monitors) {
        if (mon.hMonitor == hMonitor) {
            return &mon;
        }
    }
    return nullptr;
}

const MonitorEntry* FindPrimaryMonitor(
    const std::vector<MonitorEntry>& monitors) {
    for (const auto& mon : monitors) {
        if (mon.isPrimary) {
            return &mon;
        }
    }
    return monitors.empty() ? nullptr : &monitors.front();
}

const MonitorEntry* FindFirstSecondaryMonitor(
    const std::vector<MonitorEntry>& monitors) {
    for (const auto& mon : monitors) {
        if (!mon.isPrimary) {
            return &mon;
        }
    }
    return nullptr;
}

MonitorPlan ResolveMonitorPlan(const Settings& settings,
                                 const std::vector<MonitorEntry>& monitors) {
    MonitorPlan plan;
    if (monitors.empty()) {
        return plan;
    }

    if (settings.displayMode == DisplayMode::SecondaryOnly) {
        const MonitorEntry* sec = FindFirstSecondaryMonitor(monitors);
        const MonitorEntry* chosen =
            sec ? sec : FindPrimaryMonitor(monitors);
        if (chosen) {
            plan.hasAnchor = true;
            plan.anchorMon = *chosen;
        }
        return plan;
    }

    std::vector<MonitorEntry> pool;
    if (settings.displayMode == DisplayMode::Selected) {
        for (const auto& mon : monitors) {
            if (std::find(settings.selectedMonitors.begin(),
                          settings.selectedMonitors.end(),
                          mon.index) != settings.selectedMonitors.end()) {
                pool.push_back(mon);
            }
        }
        if (pool.empty()) {
            pool = monitors;
        }
    } else {
        pool = monitors;
    }

    const MonitorEntry* anchor = nullptr;
    if (settings.anchorMonitor == AnchorPreference::Secondary) {
        anchor = FindFirstSecondaryMonitor(pool);
        if (!anchor) {
            anchor = FindPrimaryMonitor(pool);
        }
    } else {
        anchor = FindPrimaryMonitor(pool);
    }

    if (!anchor) {
        return plan;
    }

    plan.hasAnchor = true;
    plan.anchorMon = *anchor;
    for (const auto& mon : pool) {
        if (mon.hMonitor != anchor->hMonitor) {
            plan.mirrorMonitors.push_back(mon);
        }
    }
    return plan;
}

bool IsZaloNotificationSize(int width, int height) {
    return width >= 250 && width <= 500 && height >= 40 && height <= 350;
}

bool IsExcludedClassName(LPCWSTR className) {
    if (!className || IS_INTRESOURCE(className)) {
        return false;
    }
    return _wcsicmp(className, L"Chrome_WidgetWin_0") == 0 ||
           _wcsicmp(className, L"Tooltips_class32") == 0 ||
           _wcsicmp(className, L"#32768") == 0 ||
           _wcsicmp(className, kControllerClassName) == 0 ||
           _wcsicmp(className, kMirrorClassName) == 0;
}

bool IsExcludedWindowClass(HWND hWnd) {
    wchar_t className[128] = {};
    if (GetClassNameW(hWnd, className, static_cast<int>(std::size(className))) <=
        0) {
        return false;
    }
    return IsExcludedClassName(className);
}

bool IsMirrorThreadWindow(HWND hWnd) {
    DWORD mirrorTid = g_mirrorThreadId.load(std::memory_order_acquire);
    if (!hWnd || mirrorTid == 0) {
        return false;
    }
    return GetWindowThreadProcessId(hWnd, nullptr) == mirrorTid;
}

bool ShouldRelocateToAnchor(const Settings& settings,
                            const MonitorPlan& plan,
                            HMONITOR incomingMonitor) {
    if (!plan.hasAnchor) {
        return false;
    }
    if (settings.displayMode == DisplayMode::SecondaryOnly) {
        return incomingMonitor != plan.anchorMon.hMonitor;
    }
    if (settings.anchorMonitor == AnchorPreference::Secondary) {
        return incomingMonitor != plan.anchorMon.hMonitor;
    }
    if (settings.displayMode == DisplayMode::Selected) {
        return incomingMonitor != plan.anchorMon.hMonitor;
    }
    // In DisplayMode::All with primary anchor, leave Zalo's native popup
    // placement untouched to preserve native stacking behavior.
    return false;
}

void ComputeRelocatedPosition(int srcX,
                              int srcY,
                              int width,
                              int height,
                              const Settings& settings,
                              const std::vector<MonitorEntry>& monitors,
                              const MonitorEntry& anchorMon,
                              int* outX,
                              int* outY) {
    int rightOffset = settings.margin;
    int bottomOffset = settings.margin;

    if (srcX != CW_USEDEFAULT && srcY != CW_USEDEFAULT) {
        POINT pt{srcX + width / 2, srcY + height / 2};
        HMONITOR srcHMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        const MonitorEntry* srcMon = FindMonitorByHandle(monitors, srcHMon);
        if (srcMon) {
            int rawRight = srcMon->rcWork.right - (srcX + width);
            int rawBottom = srcMon->rcWork.bottom - (srcY + height);
            if (rawRight >= 0 && rawRight <= 120 && rawBottom >= 0 &&
                rawBottom <= 600) {
                double scale =
                    static_cast<double>(anchorMon.dpi) /
                    static_cast<double>(srcMon->dpi > 0 ? srcMon->dpi : 96);
                rightOffset = static_cast<int>(std::lround(rawRight * scale));
                bottomOffset = static_cast<int>(std::lround(rawBottom * scale));
            }
        }
    }

    int targetX = anchorMon.rcWork.right - width - rightOffset;
    int targetY = anchorMon.rcWork.bottom - height - bottomOffset;

    if (targetX < anchorMon.rcWork.left) {
        targetX = anchorMon.rcWork.left;
    }
    if (targetY < anchorMon.rcWork.top) {
        targetY = anchorMon.rcWork.top;
    }
    if (targetX + width > anchorMon.rcWork.right) {
        targetX = anchorMon.rcWork.right - width;
    }
    if (targetY + height > anchorMon.rcWork.bottom) {
        targetY = anchorMon.rcWork.bottom - height;
    }

    *outX = targetX;
    *outY = targetY;
}

void PostControllerMessage(UINT msg, HWND hRealWnd) {
    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return;
    }
    HWND hCtrl = g_controllerHwnd.load(std::memory_order_acquire);
    if (hCtrl && IsWindow(hCtrl)) {
        PostMessageW(hCtrl, msg, reinterpret_cast<WPARAM>(hRealWnd), 0);
    }
}

bool IsPopupMirrorable(HWND hRealWnd,
                       const Settings& settings,
                       const std::vector<MonitorEntry>& monitors,
                       RECT* outRect,
                       BYTE* outOpacity) {
    if (!hRealWnd || !IsWindow(hRealWnd) || !IsWindowVisible(hRealWnd) ||
        IsIconic(hRealWnd)) {
        return false;
    }
    if (IsMirrorThreadWindow(hRealWnd) || IsExcludedWindowClass(hRealWnd)) {
        return false;
    }

    LONG_PTR style = GetWindowLongPtrW(hRealWnd, GWL_STYLE);
    if ((style & WS_CHILD) != 0) {
        return false;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hRealWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }

    RECT rect = {};
    if (!GetWindowRect(hRealWnd, &rect)) {
        return false;
    }
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (!IsZaloNotificationSize(width, height)) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hRealWnd, GWL_EXSTYLE);
    bool hasPopupExStyle =
        (exStyle & (WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0;

    if (!hasPopupExStyle) {
        HMONITOR hMon = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
        const MonitorEntry* mon = FindMonitorByHandle(monitors, hMon);
        if (!mon) {
            return false;
        }
        bool nearBottomRight = (mon->rcWork.right - rect.right <= 120) &&
                               (mon->rcWork.bottom - rect.bottom <= 520);
        if (!nearBottomRight) {
            return false;
        }
    }

    BYTE effectiveOpacity = settings.mirrorOpacity;
    if ((exStyle & WS_EX_LAYERED) != 0) {
        BYTE wndAlpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hRealWnd, nullptr, &wndAlpha, &flags)) {
            if ((flags & LWA_ALPHA) != 0) {
                if (wndAlpha == 0) {
                    return false;
                }
                effectiveOpacity = static_cast<BYTE>(
                    (static_cast<int>(settings.mirrorOpacity) *
                     static_cast<int>(wndAlpha)) /
                    255);
                if (effectiveOpacity == 0) {
                    return false;
                }
            }
        }
    }

    *outRect = rect;
    *outOpacity = effectiveOpacity;
    return true;
}

void DestroyMirrorInstance(MirrorInstance& mirror) {
    if (mirror.hThumbnail) {
        DwmUnregisterThumbnail(mirror.hThumbnail);
        mirror.hThumbnail = nullptr;
    }
    if (mirror.hMirrorWnd) {
        if (IsWindow(mirror.hMirrorWnd)) {
            CallDestroyWindow(mirror.hMirrorWnd);
        }
        mirror.hMirrorWnd = nullptr;
    }
}

void DestroyAllMirrorsForPopup(TrackedPopup& tracked) {
    for (auto& mirror : tracked.mirrors) {
        DestroyMirrorInstance(mirror);
    }
    tracked.mirrors.clear();
}

void UpdateSyncTimerState() {
    HWND hCtrl = g_controllerHwnd.load(std::memory_order_acquire);
    if (!hCtrl || !IsWindow(hCtrl)) {
        g_timerRunning = false;
        return;
    }
    bool needTimer = !g_trackedPopups.empty() &&
                     !g_shuttingDown.load(std::memory_order_acquire);
    if (needTimer && !g_timerRunning) {
        SetTimer(hCtrl, IDT_SYNC_TIMER, kSyncTimerIntervalMs, nullptr);
        g_timerRunning = true;
    } else if (!needTimer && g_timerRunning) {
        KillTimer(hCtrl, IDT_SYNC_TIMER);
        g_timerRunning = false;
    }
}

bool CreateMirrorForTarget(HWND hRealWnd,
                           const MonitorEntry& targetMon,
                           const RECT& mirrorRect,
                           BYTE opacity,
                           MirrorInstance* outMirror) {
    int width = mirrorRect.right - mirrorRect.left;
    int height = mirrorRect.bottom - mirrorRect.top;

    HWND hMirror = CallCreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kMirrorClassName,
        L"", WS_POPUP, mirrorRect.left, mirrorRect.top, width, height, nullptr,
        nullptr, GetCurrentModuleInstance(), nullptr);
    if (!hMirror) {
        return false;
    }

    SetWindowLongPtrW(hMirror, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(hRealWnd));

    MARGINS margins = {-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(hMirror, &margins);

    BOOL disableTransitions = TRUE;
    DwmSetWindowAttribute(hMirror, DWMWA_TRANSITIONS_FORCEDISABLED,
                          &disableTransitions, sizeof(disableTransitions));

    COLORREF borderNone = DWMWA_COLOR_NONE;
    DwmSetWindowAttribute(hMirror, DWMWA_BORDER_COLOR, &borderNone,
                          sizeof(borderNone));

    HTHUMBNAIL hThumb = nullptr;
    if (FAILED(DwmRegisterThumbnail(hMirror, hRealWnd, &hThumb)) || !hThumb) {
        CallDestroyWindow(hMirror);
        return false;
    }

    DWM_THUMBNAIL_PROPERTIES props = {};
    props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                    DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
    props.rcDestination = {0, 0, width, height};
    props.fVisible = TRUE;
    props.opacity = opacity;
    props.fSourceClientAreaOnly = FALSE;

    if (FAILED(DwmUpdateThumbnailProperties(hThumb, &props))) {
        DwmUnregisterThumbnail(hThumb);
        CallDestroyWindow(hMirror);
        return false;
    }

    CallSetWindowPos(hMirror, HWND_TOPMOST, mirrorRect.left, mirrorRect.top,
                     width, height, SWP_NOACTIVATE | SWP_SHOWWINDOW);

    outMirror->targetMonitor = targetMon.hMonitor;
    outMirror->hMirrorWnd = hMirror;
    outMirror->hThumbnail = hThumb;
    outMirror->lastRect = mirrorRect;
    outMirror->lastOpacity = opacity;
    return true;
}

bool UpdateExistingMirror(MirrorInstance& mirror,
                          const RECT& mirrorRect,
                          BYTE opacity) {
    if (!mirror.hMirrorWnd || !IsWindow(mirror.hMirrorWnd) ||
        !mirror.hThumbnail) {
        return false;
    }

    int width = mirrorRect.right - mirrorRect.left;
    int height = mirrorRect.bottom - mirrorRect.top;

    bool rectChanged = mirror.lastRect.left != mirrorRect.left ||
                       mirror.lastRect.top != mirrorRect.top ||
                       mirror.lastRect.right != mirrorRect.right ||
                       mirror.lastRect.bottom != mirrorRect.bottom;

    if (rectChanged || !IsWindowVisible(mirror.hMirrorWnd)) {
        CallSetWindowPos(mirror.hMirrorWnd, HWND_TOPMOST, mirrorRect.left,
                         mirrorRect.top, width, height,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }

    if (rectChanged || mirror.lastOpacity != opacity) {
        DWM_THUMBNAIL_PROPERTIES props = {};
        props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                        DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
        props.rcDestination = {0, 0, width, height};
        props.fVisible = TRUE;
        props.opacity = opacity;
        props.fSourceClientAreaOnly = FALSE;
        if (FAILED(DwmUpdateThumbnailProperties(mirror.hThumbnail, &props))) {
            return false;
        }
        mirror.lastRect = mirrorRect;
        mirror.lastOpacity = opacity;
    }

    return true;
}

void SyncPopupMirrors(HWND hRealWnd) {
    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return;
    }

    Settings settings = GetSettingsCopy();
    std::vector<MonitorEntry> monitors = EnumerateMonitors();
    MonitorPlan plan = ResolveMonitorPlan(settings, monitors);

    RECT realRect = {};
    BYTE opacity = settings.mirrorOpacity;
    if (plan.mirrorMonitors.empty() ||
        !IsPopupMirrorable(hRealWnd, settings, monitors, &realRect, &opacity)) {
        auto it = g_trackedPopups.find(hRealWnd);
        if (it != g_trackedPopups.end()) {
            DestroyAllMirrorsForPopup(it->second);
            g_trackedPopups.erase(it);
        }
        UpdateSyncTimerState();
        return;
    }

    HMONITOR srcHMon = MonitorFromRect(&realRect, MONITOR_DEFAULTTONEAREST);
    const MonitorEntry* srcMon = FindMonitorByHandle(monitors, srcHMon);
    if (!srcMon) {
        srcMon = plan.hasAnchor ? &plan.anchorMon : FindPrimaryMonitor(monitors);
    }
    if (!srcMon) {
        return;
    }

    int realW = realRect.right - realRect.left;
    int realH = realRect.bottom - realRect.top;
    int offsetRight = srcMon->rcWork.right - realRect.right;
    int offsetBottom = srcMon->rcWork.bottom - realRect.bottom;

    TrackedPopup& tracked = g_trackedPopups[hRealWnd];
    std::vector<MirrorInstance> nextMirrors;

    for (const auto& targetMon : plan.mirrorMonitors) {
        if (targetMon.hMonitor == srcMon->hMonitor) {
            continue;
        }

        double scale = static_cast<double>(targetMon.dpi) /
                       static_cast<double>(srcMon->dpi > 0 ? srcMon->dpi : 96);
        int mirrorW = std::max(1, static_cast<int>(std::lround(realW * scale)));
        int mirrorH = std::max(1, static_cast<int>(std::lround(realH * scale)));
        int scaledRight = static_cast<int>(std::lround(offsetRight * scale));
        int scaledBottom = static_cast<int>(std::lround(offsetBottom * scale));

        int mirrorX = targetMon.rcWork.right - mirrorW - scaledRight;
        int mirrorY = targetMon.rcWork.bottom - mirrorH - scaledBottom;

        if (mirrorX < targetMon.rcWork.left) {
            mirrorX = targetMon.rcWork.left;
        }
        if (mirrorY < targetMon.rcWork.top) {
            mirrorY = targetMon.rcWork.top;
        }
        if (mirrorX + mirrorW > targetMon.rcWork.right) {
            mirrorX = targetMon.rcWork.right - mirrorW;
        }
        if (mirrorY + mirrorH > targetMon.rcWork.bottom) {
            mirrorY = targetMon.rcWork.bottom - mirrorH;
        }

        RECT mirrorRect = {mirrorX, mirrorY, mirrorX + mirrorW,
                           mirrorY + mirrorH};

        bool reused = false;
        for (auto it = tracked.mirrors.begin(); it != tracked.mirrors.end();
             ++it) {
            if (it->targetMonitor == targetMon.hMonitor) {
                if (UpdateExistingMirror(*it, mirrorRect, opacity)) {
                    nextMirrors.push_back(*it);
                    tracked.mirrors.erase(it);
                    reused = true;
                }
                break;
            }
        }

        if (!reused) {
            MirrorInstance created;
            if (CreateMirrorForTarget(hRealWnd, targetMon, mirrorRect, opacity,
                                      &created)) {
                nextMirrors.push_back(created);
            }
        }
    }

    for (auto& oldMirror : tracked.mirrors) {
        DestroyMirrorInstance(oldMirror);
    }
    tracked.mirrors = std::move(nextMirrors);

    if (tracked.mirrors.empty()) {
        g_trackedPopups.erase(hRealWnd);
    }
    UpdateSyncTimerState();
}

void RemovePopupMirrors(HWND hRealWnd) {
    auto it = g_trackedPopups.find(hRealWnd);
    if (it != g_trackedPopups.end()) {
        DestroyAllMirrorsForPopup(it->second);
        g_trackedPopups.erase(it);
    }
    UpdateSyncTimerState();
}

BOOL CALLBACK ScanProcessWindowsProc(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }
    if (IsMirrorThreadWindow(hWnd) || IsExcludedWindowClass(hWnd)) {
        return TRUE;
    }
    if (!IsWindowVisible(hWnd) ||
        (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) != 0) {
        return TRUE;
    }
    RECT rect = {};
    if (GetWindowRect(hWnd, &rect) &&
        IsZaloNotificationSize(rect.right - rect.left,
                               rect.bottom - rect.top)) {
        auto* found = reinterpret_cast<std::vector<HWND>*>(lParam);
        found->push_back(hWnd);
    }
    return TRUE;
}

void RefreshAllMirrors() {
    std::vector<HWND> existingKeys;
    existingKeys.reserve(g_trackedPopups.size());
    for (const auto& kv : g_trackedPopups) {
        existingKeys.push_back(kv.first);
    }

    std::vector<HWND> candidateWindows;
    EnumWindows(ScanProcessWindowsProc,
                reinterpret_cast<LPARAM>(&candidateWindows));

    for (HWND hWnd : existingKeys) {
        if (std::find(candidateWindows.begin(), candidateWindows.end(), hWnd) ==
            candidateWindows.end()) {
            candidateWindows.push_back(hWnd);
        }
    }

    for (HWND hWnd : candidateWindows) {
        SyncPopupMirrors(hWnd);
    }
}

void CleanupAllMirrors() {
    for (auto& kv : g_trackedPopups) {
        DestroyAllMirrorsForPopup(kv.second);
    }
    g_trackedPopups.clear();
    UpdateSyncTimerState();
}

struct ClickBusyGuard {
    ~ClickBusyGuard() {
        g_clickForwardBusy.store(false, std::memory_order_release);
    }
};

DWORD WINAPI ClickForwardThreadProc(LPVOID param) {
    std::unique_ptr<ClickForwardArgs> args(
        static_cast<ClickForwardArgs*>(param));
    ClickBusyGuard guard;

    if (!args || g_shuttingDown.load(std::memory_order_acquire)) {
        return 0;
    }
    if (!args->hRealWnd || !IsWindow(args->hRealWnd) ||
        !IsWindowVisible(args->hRealWnd)) {
        return 0;
    }

    POINT prevPos = {};
    BOOL hasPrevPos = GetCursorPos(&prevPos);

    CallSetWindowPos(args->hRealWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

    // Move cursor twice to cross differing DPI monitor boundaries reliably.
    SetCursorPos(args->targetX, args->targetY);
    Sleep(10);
    SetCursorPos(args->targetX, args->targetY);
    Sleep(20);

    if (!g_shuttingDown.load(std::memory_order_acquire) &&
        IsWindow(args->hRealWnd)) {
        INPUT downInput = {};
        downInput.type = INPUT_MOUSE;
        downInput.mi.dwFlags =
            args->isRightClick ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_LEFTDOWN;
        SendInput(1, &downInput, sizeof(INPUT));

        Sleep(15);

        INPUT upInput = {};
        upInput.type = INPUT_MOUSE;
        upInput.mi.dwFlags =
            args->isRightClick ? MOUSEEVENTF_RIGHTUP : MOUSEEVENTF_LEFTUP;
        SendInput(1, &upInput, sizeof(INPUT));
    }

    Sleep(25);
    if (hasPrevPos) {
        SetCursorPos(prevPos.x, prevPos.y);
        Sleep(5);
        SetCursorPos(prevPos.x, prevPos.y);
    }

    PostControllerMessage(WM_APP_REFRESH_ALL, nullptr);
    return 0;
}

void HandleMirrorClick(HWND hMirrorWnd, bool isRightClick, LPARAM lParam) {
    if (g_shuttingDown.load(std::memory_order_acquire)) {
        return;
    }
    if (!GetSettingsCopy().enableClickForward) {
        return;
    }

    HWND hRealWnd =
        reinterpret_cast<HWND>(GetWindowLongPtrW(hMirrorWnd, GWLP_USERDATA));
    if (!hRealWnd || !IsWindow(hRealWnd) || !IsWindowVisible(hRealWnd)) {
        return;
    }

    RECT clientRc = {};
    RECT realRc = {};
    if (!GetClientRect(hMirrorWnd, &clientRc) ||
        !GetWindowRect(hRealWnd, &realRc)) {
        return;
    }

    int clientW = clientRc.right - clientRc.left;
    int clientH = clientRc.bottom - clientRc.top;
    int realW = realRc.right - realRc.left;
    int realH = realRc.bottom - realRc.top;
    if (clientW <= 0 || clientH <= 0 || realW <= 0 || realH <= 0) {
        return;
    }

    int clickX = GET_X_LPARAM(lParam);
    int clickY = GET_Y_LPARAM(lParam);

    int targetX = realRc.left +
                  static_cast<int>(
                      std::lround(static_cast<double>(clickX) * realW / clientW));
    int targetY = realRc.top +
                  static_cast<int>(
                      std::lround(static_cast<double>(clickY) * realH / clientH));

    targetX = std::clamp(targetX, static_cast<int>(realRc.left),
                         static_cast<int>(realRc.right - 1));
    targetY = std::clamp(targetY, static_cast<int>(realRc.top),
                         static_cast<int>(realRc.bottom - 1));

    bool expected = false;
    if (!g_clickForwardBusy.compare_exchange_strong(
            expected, true, std::memory_order_acq_rel)) {
        return;
    }

    auto args = std::make_unique<ClickForwardArgs>(
        ClickForwardArgs{hRealWnd, targetX, targetY, isRightClick});

    std::lock_guard<std::mutex> lock(g_clickWorkerMutex);
    if (g_clickWorkerThread) {
        CloseHandle(g_clickWorkerThread);
        g_clickWorkerThread = nullptr;
    }

    HANDLE hThread = CreateThread(nullptr, 0, ClickForwardThreadProc,
                                  args.get(), 0, nullptr);
    if (hThread) {
        args.release();
        g_clickWorkerThread = hThread;
    } else {
        g_clickForwardBusy.store(false, std::memory_order_release);
    }
}

LRESULT CALLBACK MirrorWndProc(HWND hWnd,
                               UINT msg,
                               WPARAM wParam,
                               LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND: {
            RECT rc = {};
            GetClientRect(hWnd, &rc);
            FillRect(reinterpret_cast<HDC>(wParam), &rc,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            return 1;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT &&
                GetSettingsCopy().enableClickForward) {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
            break;
        case WM_LBUTTONUP:
            HandleMirrorClick(hWnd, false, lParam);
            return 0;
        case WM_RBUTTONUP:
            HandleMirrorClick(hWnd, true, lParam);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

LRESULT CALLBACK ControllerWndProc(HWND hWnd,
                                   UINT msg,
                                   WPARAM wParam,
                                   LPARAM lParam) {
    switch (msg) {
        case WM_APP_TRACK_POPUP:
            SyncPopupMirrors(reinterpret_cast<HWND>(wParam));
            return 0;
        case WM_APP_HIDE_POPUP:
        case WM_APP_REMOVE_POPUP:
            RemovePopupMirrors(reinterpret_cast<HWND>(wParam));
            return 0;
        case WM_APP_REFRESH_ALL:
            RefreshAllMirrors();
            return 0;
        case WM_TIMER:
            if (wParam == IDT_SYNC_TIMER) {
                std::vector<HWND> keys;
                keys.reserve(g_trackedPopups.size());
                for (const auto& kv : g_trackedPopups) {
                    keys.push_back(kv.first);
                }
                for (HWND hRealWnd : keys) {
                    SyncPopupMirrors(hRealWnd);
                }
                return 0;
            }
            break;
        case WM_DISPLAYCHANGE:
            RefreshAllMirrors();
            return 0;
        case WM_DESTROY:
            CleanupAllMirrors();
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

DWORD WINAPI MirrorManagerThreadProc(LPVOID) {
    HINSTANCE hInst = GetCurrentModuleInstance();

    bool ctrlClassRegisteredByUs = false;
    bool mirrorClassRegisteredByUs = false;

    WNDCLASSEXW ctrlWc = {};
    ctrlWc.cbSize = sizeof(ctrlWc);
    ctrlWc.lpfnWndProc = ControllerWndProc;
    ctrlWc.hInstance = hInst;
    ctrlWc.lpszClassName = kControllerClassName;
    if (RegisterClassExW(&ctrlWc)) {
        ctrlClassRegisteredByUs = true;
    } else if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Failed to register controller class (%lu)", GetLastError());
        if (g_threadReadyEvent) {
            SetEvent(g_threadReadyEvent);
        }
        return 0;
    }

    WNDCLASSEXW mirrorWc = {};
    mirrorWc.cbSize = sizeof(mirrorWc);
    mirrorWc.style = CS_HREDRAW | CS_VREDRAW;
    mirrorWc.lpfnWndProc = MirrorWndProc;
    mirrorWc.hInstance = hInst;
    mirrorWc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    mirrorWc.lpszClassName = kMirrorClassName;
    if (RegisterClassExW(&mirrorWc)) {
        mirrorClassRegisteredByUs = true;
    } else if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"Failed to register mirror class (%lu)", GetLastError());
        if (ctrlClassRegisteredByUs) {
            UnregisterClassW(kControllerClassName, hInst);
        }
        if (g_threadReadyEvent) {
            SetEvent(g_threadReadyEvent);
        }
        return 0;
    }

    HWND hCtrl = CallCreateWindowExW(0, kControllerClassName, L"", 0, 0, 0, 0,
                                     0, HWND_MESSAGE, nullptr, hInst, nullptr);

    g_controllerHwnd.store(hCtrl, std::memory_order_release);
    if (g_threadReadyEvent) {
        SetEvent(g_threadReadyEvent);
    }

    if (hCtrl) {
        RefreshAllMirrors();

        MSG msg = {};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        CleanupAllMirrors();
        if (IsWindow(hCtrl)) {
            CallDestroyWindow(hCtrl);
        }
    }

    g_controllerHwnd.store(nullptr, std::memory_order_release);
    CleanupAllMirrors();

    if (mirrorClassRegisteredByUs) {
        UnregisterClassW(kMirrorClassName, hInst);
    }
    if (ctrlClassRegisteredByUs) {
        UnregisterClassW(kControllerClassName, hInst);
    }
    return 0;
}

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    bool skipHook = g_shuttingDown.load(std::memory_order_acquire) ||
                    (GetCurrentThreadId() ==
                     g_mirrorThreadId.load(std::memory_order_acquire));

    bool candidate = !skipHook && (dwStyle & WS_CHILD) == 0 &&
                     !IsExcludedClassName(lpClassName) &&
                     IsZaloNotificationSize(nWidth, nHeight);

    if (candidate) {
        Settings settings = GetSettingsCopy();
        std::vector<MonitorEntry> monitors = EnumerateMonitors();
        MonitorPlan plan = ResolveMonitorPlan(settings, monitors);

        POINT pt{0, 0};
        if (X != CW_USEDEFAULT && Y != CW_USEDEFAULT) {
            pt = {X + nWidth / 2, Y + nHeight / 2};
        }
        HMONITOR incomingMon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);

        if (ShouldRelocateToAnchor(settings, plan, incomingMon)) {
            ComputeRelocatedPosition(X, Y, nWidth, nHeight, settings, monitors,
                                     plan.anchorMon, &X, &Y);
        }
    }

    HWND hWnd = CallCreateWindowExW(dwExStyle, lpClassName, lpWindowName,
                                    dwStyle, X, Y, nWidth, nHeight, hWndParent,
                                    hMenu, hInstance, lpParam);

    if (candidate && hWnd && (dwStyle & WS_VISIBLE) != 0) {
        PostControllerMessage(WM_APP_TRACK_POPUP, hWnd);
    }

    return hWnd;
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    bool skipHook = g_shuttingDown.load(std::memory_order_acquire) ||
                    (GetCurrentThreadId() ==
                     g_mirrorThreadId.load(std::memory_order_acquire)) ||
                    !hWnd || IsMirrorThreadWindow(hWnd);

    bool isCandidate = false;
    int width = cx;
    int height = cy;

    if (!skipHook && (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) == 0 &&
        !IsExcludedWindowClass(hWnd)) {
        RECT curRect = {};
        bool hasCurRect = GetWindowRect(hWnd, &curRect) != FALSE;

        if ((uFlags & SWP_NOSIZE) != 0) {
            if (hasCurRect) {
                width = curRect.right - curRect.left;
                height = curRect.bottom - curRect.top;
            } else {
                width = 0;
                height = 0;
            }
        }

        isCandidate = IsZaloNotificationSize(width, height);
        if (isCandidate && (uFlags & SWP_HIDEWINDOW) == 0) {
            Settings settings = GetSettingsCopy();
            std::vector<MonitorEntry> monitors = EnumerateMonitors();
            MonitorPlan plan = ResolveMonitorPlan(settings, monitors);

            int evalX =
                ((uFlags & SWP_NOMOVE) != 0 && hasCurRect) ? curRect.left : X;
            int evalY =
                ((uFlags & SWP_NOMOVE) != 0 && hasCurRect) ? curRect.top : Y;
            POINT pt{evalX + width / 2, evalY + height / 2};
            HMONITOR incomingMon =
                MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

            if (ShouldRelocateToAnchor(settings, plan, incomingMon)) {
                ComputeRelocatedPosition(evalX, evalY, width, height, settings,
                                         monitors, plan.anchorMon, &X, &Y);
                uFlags &= ~SWP_NOMOVE;
            }
        }
    }

    BOOL ok = SetWindowPos_Original
                  ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy,
                                          uFlags)
                  : SetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);

    if (ok && !skipHook) {
        if ((uFlags & SWP_HIDEWINDOW) != 0) {
            PostControllerMessage(WM_APP_HIDE_POPUP, hWnd);
        } else if (isCandidate &&
                   ((uFlags & SWP_SHOWWINDOW) != 0 || IsWindowVisible(hWnd))) {
            PostControllerMessage(WM_APP_TRACK_POPUP, hWnd);
        }
    }

    return ok;
}

BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    bool skipHook = g_shuttingDown.load(std::memory_order_acquire) ||
                    (GetCurrentThreadId() ==
                     g_mirrorThreadId.load(std::memory_order_acquire)) ||
                    !hWnd || IsMirrorThreadWindow(hWnd);

    bool isCandidate = false;
    if (!skipHook && (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) == 0 &&
        !IsExcludedWindowClass(hWnd) &&
        IsZaloNotificationSize(nWidth, nHeight)) {
        isCandidate = true;

        Settings settings = GetSettingsCopy();
        std::vector<MonitorEntry> monitors = EnumerateMonitors();
        MonitorPlan plan = ResolveMonitorPlan(settings, monitors);

        POINT pt{X + nWidth / 2, Y + nHeight / 2};
        HMONITOR incomingMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

        if (ShouldRelocateToAnchor(settings, plan, incomingMon)) {
            ComputeRelocatedPosition(X, Y, nWidth, nHeight, settings, monitors,
                                     plan.anchorMon, &X, &Y);
        }
    }

    BOOL ok = MoveWindow_Original
                  ? MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint)
                  : MoveWindow(hWnd, X, Y, nWidth, nHeight, bRepaint);

    if (ok && isCandidate && IsWindowVisible(hWnd)) {
        PostControllerMessage(WM_APP_TRACK_POPUP, hWnd);
    }

    return ok;
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    BOOL ok = CallShowWindow(hWnd, nCmdShow);

    if (!g_shuttingDown.load(std::memory_order_acquire) &&
        GetCurrentThreadId() !=
            g_mirrorThreadId.load(std::memory_order_acquire) &&
        hWnd && !IsMirrorThreadWindow(hWnd) &&
        (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) == 0 &&
        !IsExcludedWindowClass(hWnd)) {
        if (nCmdShow == SW_HIDE) {
            PostControllerMessage(WM_APP_HIDE_POPUP, hWnd);
        } else {
            RECT rect = {};
            if (IsWindowVisible(hWnd) && GetWindowRect(hWnd, &rect) &&
                IsZaloNotificationSize(rect.right - rect.left,
                                       rect.bottom - rect.top)) {
                PostControllerMessage(WM_APP_TRACK_POPUP, hWnd);
            }
        }
    }

    return ok;
}

BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    if (!g_shuttingDown.load(std::memory_order_acquire) &&
        GetCurrentThreadId() !=
            g_mirrorThreadId.load(std::memory_order_acquire) &&
        hWnd && !IsMirrorThreadWindow(hWnd)) {
        PostControllerMessage(WM_APP_REMOVE_POPUP, hWnd);
    }

    return CallDestroyWindow(hWnd);
}

}  // namespace

BOOL Wh_ModInit() {
    g_shuttingDown.store(false, std::memory_order_release);

    g_shcoreModule = LoadLibraryW(L"shcore.dll");
    if (g_shcoreModule) {
        g_getDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
            GetProcAddress(g_shcoreModule, "GetDpiForMonitor"));
    }

    LoadSettings();

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(CreateWindowExW),
                            reinterpret_cast<void*>(CreateWindowExW_Hook),
                            reinterpret_cast<void**>(&CreateWindowExW_Original))) {
        Wh_Log(L"Failed to hook CreateWindowExW");
        if (g_shcoreModule) {
            FreeLibrary(g_shcoreModule);
            g_shcoreModule = nullptr;
            g_getDpiForMonitor = nullptr;
        }
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(SetWindowPos),
                            reinterpret_cast<void*>(SetWindowPos_Hook),
                            reinterpret_cast<void**>(&SetWindowPos_Original))) {
        Wh_Log(L"Failed to hook SetWindowPos");
        if (g_shcoreModule) {
            FreeLibrary(g_shcoreModule);
            g_shcoreModule = nullptr;
            g_getDpiForMonitor = nullptr;
        }
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(MoveWindow),
                            reinterpret_cast<void*>(MoveWindow_Hook),
                            reinterpret_cast<void**>(&MoveWindow_Original))) {
        Wh_Log(L"Failed to hook MoveWindow");
        if (g_shcoreModule) {
            FreeLibrary(g_shcoreModule);
            g_shcoreModule = nullptr;
            g_getDpiForMonitor = nullptr;
        }
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(ShowWindow),
                            reinterpret_cast<void*>(ShowWindow_Hook),
                            reinterpret_cast<void**>(&ShowWindow_Original))) {
        Wh_Log(L"Failed to hook ShowWindow");
        if (g_shcoreModule) {
            FreeLibrary(g_shcoreModule);
            g_shcoreModule = nullptr;
            g_getDpiForMonitor = nullptr;
        }
        return FALSE;
    }

    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(DestroyWindow),
                            reinterpret_cast<void*>(DestroyWindow_Hook),
                            reinterpret_cast<void**>(&DestroyWindow_Original))) {
        Wh_Log(L"Failed to hook DestroyWindow");
        if (g_shcoreModule) {
            FreeLibrary(g_shcoreModule);
            g_shcoreModule = nullptr;
            g_getDpiForMonitor = nullptr;
        }
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    g_threadReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    DWORD threadId = 0;
    g_mirrorThread = CreateThread(nullptr, 0, MirrorManagerThreadProc, nullptr,
                                  CREATE_SUSPENDED, &threadId);
    if (g_mirrorThread) {
        g_mirrorThreadId.store(threadId, std::memory_order_release);
        ResumeThread(g_mirrorThread);
        if (g_threadReadyEvent) {
            WaitForSingleObject(g_threadReadyEvent, 2000);
        }
    } else {
        Wh_Log(L"Failed to create mirror manager thread (%lu)", GetLastError());
    }
}

void Wh_ModBeforeUninit() {
    g_shuttingDown.store(true, std::memory_order_release);

    DWORD tid = g_mirrorThreadId.load(std::memory_order_acquire);
    if (tid != 0) {
        PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }
}

void Wh_ModUninit() {
    g_shuttingDown.store(true, std::memory_order_release);

    DWORD tid = g_mirrorThreadId.load(std::memory_order_acquire);
    if (tid != 0) {
        PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }

    if (g_mirrorThread) {
        WaitForSingleObject(g_mirrorThread, 3000);
        CloseHandle(g_mirrorThread);
        g_mirrorThread = nullptr;
    }
    g_mirrorThreadId.store(0, std::memory_order_release);

    if (g_threadReadyEvent) {
        CloseHandle(g_threadReadyEvent);
        g_threadReadyEvent = nullptr;
    }

    HANDLE hClickThread = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_clickWorkerMutex);
        hClickThread = g_clickWorkerThread;
        g_clickWorkerThread = nullptr;
    }
    if (hClickThread) {
        WaitForSingleObject(hClickThread, 2000);
        CloseHandle(hClickThread);
    }

    if (g_shcoreModule) {
        FreeLibrary(g_shcoreModule);
        g_shcoreModule = nullptr;
        g_getDpiForMonitor = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    PostControllerMessage(WM_APP_REFRESH_ALL, nullptr);
}
