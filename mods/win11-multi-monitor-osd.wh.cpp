// ==WindhawkMod==
// @id              win11-multi-monitor-osd
// @name            Windows 11 Multi-Monitor OSD
// @description     Show Windows 11's native volume, brightness, and keyboard-action OSD across multiple monitors with display mode, fullscreen hiding, and per-monitor filtering
// @version         1.0
// @author          stoilms
// @github          https://github.com/stoilms
// @twitter         https://x.com/stoilms
// @homepage        https://stoilms.com/
// @license         Apache-2.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lshcore -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 11 Multi-Monitor OSD

Mirrors Windows 11's native **"Indicators from keyboard actions"** On-Screen
Display (volume, brightness, keyboard brightness, mute, airplane mode, camera
privacy, etc.) onto secondary monitors using GPU-composited DWM live thumbnails.

![Windows 11 Multi-Monitor OSD](https://raw.githubusercontent.com/stoilms/windhawk-multi-monitor-osd/main/docs/screenshot.jpg)

## Features
- **100% native Windows 11 look & animations:** Preserves Fluent visuals, Light
  and Dark themes, High Contrast mode, Lottie animated icons, and fade
  animations across all native indicator types.
- **Follows Windows Settings:** Automatically respects **Settings → System →
  Notifications → Indicators from keyboard actions → Position of on-screen
  indicators** (*Bottom center*, *Top left*, *Top center*).
- **Per-monitor DPI & taskbar aware:** Scales size and edge margins for each
  monitor and anchors within each monitor's work area.
- **Shell Z-order band matched:** Runs inside `explorer.exe` and matches the
  native OSD's window band (`CreateWindowInBand`), appearing above secondary
  taskbars, Start Menu, and borderless fullscreen apps without stealing focus
  or clicks.
- **No private PDB symbols required:** Resilient across Windows 11 updates.

## Settings
*(Note: "Primary" below refers to the monitor where Windows displays the native OSD.)*
- **Display mode (live reload):**
  - **All monitors** *(default)*
  - **Primary + monitor with mouse cursor**
  - **Primary + monitor with active window**
  - **Only monitor with mouse cursor**
  - **Only monitor with active window**
- **Hide on fullscreen monitors (optional):** Automatically hides the OSD on
  any monitor currently running a borderless fullscreen video, game, or app.
  Also applies to the primary monitor regardless of the **Display mode**
  setting.
- **Per-monitor include/exclude filter (optional):** Exclude or include
  specific monitors using comma-separated monitor numbers ordered left-to-right,
  then top-to-bottom (e.g., `1, 2` or `2,3`). Also applies to the primary
  monitor regardless of the **Display mode** setting.

## Known Limitations
- **Mirrored OSDs are non-interactive:** Only the native OSD on the primary
  monitor is interactive (for example, clicking the volume icon with the mouse
  to mute/unmute). Mirrored OSDs on non-primary monitors are display-only and
  click-through.
- **Exclusive fullscreen apps:** Hardware-flipped exclusive DirectX/Vulkan
  fullscreen surfaces bypass DWM composition on secondary monitors, just like the
  native OSD on the primary monitor.

## Compatibility
- Windows 11 (22H2, 23H2, 24H2, 25H2, 26H2+).
- **Tested environment:** Only reliably tested by the author using Windhawk
  1.7.3 on Windows 11 26H2.

## Related Mods
- [Volume control open location](https://windhawk.net/mods/volume-control-open-location) moves the native OSD window itself to the mouse cursor monitor (or a chosen monitor), keeping it interactive and rendered at native DPI. If you only want a single interactive OSD on the cursor monitor, that mod is a better fit. This mod keeps the **Only monitor with mouse cursor** and **Only monitor with active window** modes so users who also want active-window targeting, **Hide on fullscreen monitors**, or **Per-monitor include/exclude filtering** can manage everything in one mod without running conflicting OSD mods.

## Links
- Source & docs: https://github.com/stoilms/windhawk-multi-monitor-osd
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- displayMode: allMonitors
  $name: Display mode
  $description: Choose which monitor(s) display the keyboard-action OSD.
  $options:
  - allMonitors: All monitors
  - primaryAndCursorMonitor: Primary + monitor with mouse cursor
  - primaryAndActiveWindowMonitor: Primary + monitor with active window
  - onlyCursorMonitor: Only monitor with mouse cursor
  - onlyActiveWindowMonitor: Only monitor with active window
- skipFullscreenMonitors: false
  $name: Hide on fullscreen monitors
  $description: Hide the OSD on monitors currently running a fullscreen video, game, or app. This also applies to the primary monitor regardless of the Display mode setting.
- monitorFilterMode: exclude
  $name: Monitor filter mode
  $description: Choose whether the monitor numbers below are excluded or exclusively included. Applies to all monitors (including the primary monitor) regardless of the Display mode setting.
  $options:
  - exclude: Exclude listed monitors
  - include: Only include listed monitors
- filteredMonitors: ""
  $name: Filtered monitor numbers
  $description: Comma-separated monitor numbers ordered left-to-right, then top-to-bottom (e.g. "1, 2" or "2,3"). Leave empty to disable filtering.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <windhawk_utils.h>

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

constexpr wchar_t kConfirmatorClassName[] = L"XamlExplorerHostIslandWindow";
constexpr wchar_t kConfirmatorClassNameWasdk[] = L"XamlExplorerHostIslandWindow_WASDK";
constexpr wchar_t kConfirmatorThreadDescSubstr[] = L"HardwareConfirmator";
constexpr wchar_t kConfirmatorTitleFallback[] = L"Hardware Confirmator";

constexpr wchar_t kCoordinatorClassName[] = L"WH_KeyboardActionOsdCoordinator";
constexpr wchar_t kMirrorClassName[] = L"WH_KeyboardActionOsdMirror";

constexpr wchar_t kConfirmatorPosRegPath[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\SystemSettings\\ConfirmatorPosition";
constexpr wchar_t kConfirmatorPosValueName[] = L"PositionIndex";

constexpr UINT WM_APP_SYNC = WM_APP + 1;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 2;

using GetThreadDescription_t = HRESULT(WINAPI*)(HANDLE hThread, PWSTR* ppszThreadDescription);
using GetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, PDWORD pdwBand);
using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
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
                                           LPVOID lpParam,
                                           DWORD dwBand);

using SetWindowPos_t = decltype(&SetWindowPos);
using MoveWindow_t = decltype(&MoveWindow);
using ShowWindow_t = decltype(&ShowWindow);
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
using DestroyWindow_t = decltype(&DestroyWindow);

SetWindowPos_t SetWindowPos_Original = nullptr;
MoveWindow_t MoveWindow_Original = nullptr;
ShowWindow_t ShowWindow_Original = nullptr;
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original = nullptr;
DestroyWindow_t DestroyWindow_Original = nullptr;

GetThreadDescription_t g_getThreadDescription = nullptr;
GetWindowBand_t g_getWindowBand = nullptr;
CreateWindowInBand_t g_createWindowInBand = nullptr;

enum class DisplayMode {
    AllMonitors,
    PrimaryAndCursorMonitor,
    PrimaryAndActiveWindowMonitor,
    OnlyCursorMonitor,
    OnlyActiveWindowMonitor,
};

enum class MonitorFilterMode {
    Exclude,
    Include,
};

DWORD g_currentPid = 0;
std::atomic<bool> g_uninitializing{false};
std::atomic<HWND> g_confirmatorHwnd{nullptr};
std::atomic<HWND> g_coordinatorHwnd{nullptr};
std::atomic<bool> g_syncPending{false};
std::atomic<DisplayMode> g_displayMode{DisplayMode::AllMonitors};
std::atomic<bool> g_skipFullscreenMonitors{false};
std::atomic<bool> g_invalidateFullscreenCache{false};

std::mutex g_filterSettingsMutex;
MonitorFilterMode g_monitorFilterMode = MonitorFilterMode::Exclude;
std::unordered_set<int> g_filteredMonitors;

HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_workerReadyEvent = nullptr;

struct MirrorEntry {
    HWND hwnd = nullptr;
    HTHUMBNAIL thumbnail = nullptr;
    HWND boundSource = nullptr;
    DWORD band = 0;
    bool visible = false;
};

// Owned exclusively by the worker UI thread.
constexpr ULONGLONG kFullscreenScanCacheMs = 400;
std::unordered_map<HMONITOR, MirrorEntry> g_mirrors;
bool g_lastSourceVisible = false;
bool g_weCloakedSource = false;
DWORD g_cachedPositionIndex = 1;
RECT g_lastSourceRect{};
HWINEVENTHOOK g_locationWinEventHook = nullptr;
std::unordered_set<HMONITOR> g_cachedFullscreenMonitors;
ULONGLONG g_lastFullscreenScanTick = 0;
bool g_fullscreenCacheValid = false;

HINSTANCE GetModInstance() {
    HMODULE hMod = nullptr;
    if (GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&GetModInstance),
            &hMod)) {
        return hMod;
    }
    return GetModuleHandleW(nullptr);
}

bool GetWindowThreadDesc(DWORD tid, std::wstring& outDesc) {
    outDesc.clear();
    if (!g_getThreadDescription || tid == 0) {
        return false;
    }

    HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!hThread) {
        return false;
    }

    PWSTR desc = nullptr;
    HRESULT hr = g_getThreadDescription(hThread, &desc);
    CloseHandle(hThread);

    if (SUCCEEDED(hr) && desc) {
        outDesc = desc;
        LocalFree(desc);
        return true;
    }

    return false;
}

bool IsHardwareConfirmatorWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (pid != g_currentPid) {
        return false;
    }

    wchar_t className[64] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0) {
        return false;
    }

    if (wcscmp(className, kConfirmatorClassName) != 0 &&
        wcscmp(className, kConfirmatorClassNameWasdk) != 0) {
        return false;
    }

    std::wstring threadDesc;
    if (GetWindowThreadDesc(tid, threadDesc) &&
        threadDesc.find(kConfirmatorThreadDescSubstr) != std::wstring::npos) {
        return true;
    }

    wchar_t title[64] = {};
    InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    if (wcscmp(title, kConfirmatorTitleFallback) == 0) {
        return true;
    }

    Wh_Log(L"Ignoring non-confirmator %ls hwnd=%p tid=%lu threadDesc='%ls' title='%ls'",
           className, hwnd, tid, threadDesc.c_str(), title);
    return false;
}

void RequestSync() {
    if (g_uninitializing.load(std::memory_order_acquire)) {
        return;
    }

    HWND coordinator = g_coordinatorHwnd.load(std::memory_order_acquire);
    if (!coordinator) {
        return;
    }

    bool expected = false;
    if (g_syncPending.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
        if (!PostMessageW(coordinator, WM_APP_SYNC, 0, 0)) {
            g_syncPending.store(false, std::memory_order_release);
        }
    }
}

void TrackIfConfirmatorAndSync(HWND hwnd) {
    if (!hwnd || g_uninitializing.load(std::memory_order_acquire)) {
        return;
    }

    HWND cached = g_confirmatorHwnd.load(std::memory_order_acquire);
    if (hwnd == cached) {
        RequestSync();
        return;
    }

    // If we already have a valid cached confirmator HWND, ignore unrelated windows quickly.
    if (cached && IsWindow(cached)) {
        return;
    }

    if (cached) {
        g_confirmatorHwnd.compare_exchange_strong(cached, nullptr, std::memory_order_acq_rel);
    }

    if (IsHardwareConfirmatorWindow(hwnd)) {
        g_confirmatorHwnd.store(hwnd, std::memory_order_release);
        Wh_Log(L"Detected Hardware Confirmator window: %p", hwnd);
        RequestSync();
    }
}

DWORD ReadConfirmatorPositionIndex() {
    DWORD value = 1;  // Default: 1 = Bottom center
    DWORD size = sizeof(value);
    DWORD type = 0;

    LSTATUS status = RegGetValueW(
        HKEY_CURRENT_USER,
        kConfirmatorPosRegPath,
        kConfirmatorPosValueName,
        RRF_RT_REG_DWORD,
        &type,
        &value,
        &size);

    if (status != ERROR_SUCCESS || value < 1 || value > 3) {
        return 1;
    }

    return value;
}

void GetMonitorDpiSafe(HMONITOR hMon, UINT& dpiX, UINT& dpiY) {
    dpiX = 96;
    dpiY = 96;
    if (!hMon) {
        return;
    }

    UINT x = 96;
    UINT y = 96;
    if (SUCCEEDED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &x, &y)) && x > 0 && y > 0) {
        dpiX = x;
        dpiY = y;
    }
}

RECT ComputeMirrorRect(const RECT& srcRect,
                       const MONITORINFO& srcMonInfo,
                       const MONITORINFO& dstMonInfo,
                       UINT srcDpiX,
                       UINT srcDpiY,
                       UINT dstDpiX,
                       UINT dstDpiY,
                       DWORD positionIndex) {
    const int srcW = srcRect.right - srcRect.left;
    const int srcH = srcRect.bottom - srcRect.top;

    const double scaleX = static_cast<double>(dstDpiX) / static_cast<double>(srcDpiX);
    const double scaleY = static_cast<double>(dstDpiY) / static_cast<double>(srcDpiY);

    const int dstW = std::max(1, static_cast<int>(std::lround(srcW * scaleX)));
    const int dstH = std::max(1, static_cast<int>(std::lround(srcH * scaleY)));

    const RECT& srcWork = srcMonInfo.rcWork;
    const RECT& dstWork = dstMonInfo.rcWork;
    const int dstWorkW = dstWork.right - dstWork.left;

    int dstX = dstWork.left;
    int dstY = dstWork.top;

    if (positionIndex == 2) {
        // Top left
        const long marginLeft = std::max(0L, srcRect.left - srcWork.left);
        const long marginTop = std::max(0L, srcRect.top - srcWork.top);
        dstX = dstWork.left + static_cast<int>(std::lround(marginLeft * scaleX));
        dstY = dstWork.top + static_cast<int>(std::lround(marginTop * scaleY));
    } else if (positionIndex == 3) {
        // Top center
        const long marginTop = std::max(0L, srcRect.top - srcWork.top);
        dstX = dstWork.left + (dstWorkW - dstW) / 2;
        dstY = dstWork.top + static_cast<int>(std::lround(marginTop * scaleY));
    } else {
        // Bottom center (default: PositionIndex == 1)
        const long marginBottom = std::max(0L, srcWork.bottom - srcRect.bottom);
        dstX = dstWork.left + (dstWorkW - dstW) / 2;
        dstY = dstWork.bottom - static_cast<int>(std::lround(marginBottom * scaleY)) - dstH;
    }

    // Clamp to destination monitor bounds so the OSD is never clipped off-screen.
    const RECT& clampRect = dstMonInfo.rcMonitor;
    if (dstX < clampRect.left) {
        dstX = clampRect.left;
    } else if (dstX + dstW > clampRect.right) {
        dstX = std::max(clampRect.left, clampRect.right - dstW);
    }

    if (dstY < clampRect.top) {
        dstY = clampRect.top;
    } else if (dstY + dstH > clampRect.bottom) {
        dstY = std::max(clampRect.top, clampRect.bottom - dstH);
    }

    return RECT{dstX, dstY, dstX + dstW, dstY + dstH};
}

void DestroyMirrorEntry(MirrorEntry& entry) {
    if (entry.thumbnail) {
        DwmUnregisterThumbnail(entry.thumbnail);
        entry.thumbnail = nullptr;
    }
    entry.boundSource = nullptr;
    if (entry.hwnd && IsWindow(entry.hwnd)) {
        DestroyWindow(entry.hwnd);
    }
    entry.hwnd = nullptr;
    entry.visible = false;
    entry.band = 0;
}

void DestroyAllMirrors() {
    for (auto& [mon, entry] : g_mirrors) {
        DestroyMirrorEntry(entry);
    }
    g_mirrors.clear();
}

std::unordered_set<int> ParseMonitorNumberList(PCWSTR text) {
    std::unordered_set<int> result;
    if (!text || !*text) {
        return result;
    }

    const wchar_t* cursor = text;
    while (*cursor) {
        while (*cursor == L' ' || *cursor == L'\t' || *cursor == L',') {
            cursor++;
        }
        if (!*cursor) {
            break;
        }

        const wchar_t* segStart = cursor;
        while (*cursor && *cursor != L',') {
            cursor++;
        }
        const wchar_t* segEnd = cursor;
        while (segEnd > segStart && (*(segEnd - 1) == L' ' || *(segEnd - 1) == L'\t')) {
            segEnd--;
        }

        if (segEnd > segStart) {
            std::wstring token(segStart, segEnd);
            wchar_t* parseEnd = nullptr;
            long val = wcstol(token.c_str(), &parseEnd, 10);
            if (parseEnd != token.c_str() && *parseEnd == L'\0' && val >= 1 && val <= 1000) {
                result.insert(static_cast<int>(val));
            }
        }
    }

    return result;
}

void LoadSettings() {
    auto modeStr = WindhawkUtils::StringSetting::make(L"displayMode");
    DisplayMode mode = DisplayMode::AllMonitors;
    if (wcscmp(modeStr.get(), L"primaryAndCursorMonitor") == 0) {
        mode = DisplayMode::PrimaryAndCursorMonitor;
    } else if (wcscmp(modeStr.get(), L"primaryAndActiveWindowMonitor") == 0) {
        mode = DisplayMode::PrimaryAndActiveWindowMonitor;
    } else if (wcscmp(modeStr.get(), L"onlyCursorMonitor") == 0) {
        mode = DisplayMode::OnlyCursorMonitor;
    } else if (wcscmp(modeStr.get(), L"onlyActiveWindowMonitor") == 0) {
        mode = DisplayMode::OnlyActiveWindowMonitor;
    }
    g_displayMode.store(mode, std::memory_order_release);

    const bool skipFullscreen = Wh_GetIntSetting(L"skipFullscreenMonitors") != 0;
    g_skipFullscreenMonitors.store(skipFullscreen, std::memory_order_release);

    auto filterModeStr = WindhawkUtils::StringSetting::make(L"monitorFilterMode");
    MonitorFilterMode filterMode =
        (wcscmp(filterModeStr.get(), L"include") == 0)
            ? MonitorFilterMode::Include
            : MonitorFilterMode::Exclude;

    auto filteredStr = WindhawkUtils::StringSetting::make(L"filteredMonitors");
    std::unordered_set<int> parsedMonitors = ParseMonitorNumberList(filteredStr.get());

    {
        std::lock_guard<std::mutex> lock(g_filterSettingsMutex);
        g_monitorFilterMode = filterMode;
        g_filteredMonitors = parsedMonitors;
    }

    Wh_Log(L"Settings loaded: displayMode=%d, skipFullscreenMonitors=%d, monitorFilterMode=%ls, filteredMonitors='%ls' (count=%zu)",
           static_cast<int>(mode),
           skipFullscreen ? 1 : 0,
           filterMode == MonitorFilterMode::Include ? L"include" : L"exclude",
           filteredStr.get(),
           parsedMonitors.size());
}

void SetSourceCloaked(HWND src, bool cloak, bool useOriginal = true) {
    if (cloak == g_weCloakedSource) {
        return;
    }

    if (!src || !IsWindow(src)) {
        g_weCloakedSource = false;
        return;
    }

    BOOL value = cloak ? TRUE : FALSE;
    HRESULT hr = (useOriginal && DwmSetWindowAttribute_Original)
                     ? DwmSetWindowAttribute_Original(src, DWMWA_CLOAK, &value, sizeof(value))
                     : DwmSetWindowAttribute(src, DWMWA_CLOAK, &value, sizeof(value));

    if (SUCCEEDED(hr)) {
        g_weCloakedSource = cloak;
        Wh_Log(L"%ls primary OSD window %p", cloak ? L"Cloaked" : L"Uncloaked", src);
    } else {
        Wh_Log(L"Failed to %ls primary OSD window %p (hr=0x%08lx)",
               cloak ? L"cloak" : L"uncloak", src, hr);
    }
}

HMONITOR ResolveTargetSecondaryMonitor(DisplayMode mode, HMONITOR srcMon) {
    if (mode == DisplayMode::PrimaryAndCursorMonitor || mode == DisplayMode::OnlyCursorMonitor) {
        POINT pt{};
        if (GetCursorPos(&pt)) {
            HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
            return (mon && mon != srcMon) ? mon : nullptr;
        }
        return nullptr;
    }

    if (mode == DisplayMode::PrimaryAndActiveWindowMonitor ||
        mode == DisplayMode::OnlyActiveWindowMonitor) {
        HWND fg = GetForegroundWindow();
        if (fg && IsWindow(fg)) {
            HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
            return (mon && mon != srcMon) ? mon : nullptr;
        }
        return nullptr;
    }

    return nullptr;
}

void HideMirrorEntry(MirrorEntry& entry) {
    if (entry.hwnd && IsWindow(entry.hwnd) && entry.visible) {
        ShowWindow(entry.hwnd, SW_HIDE);
        entry.visible = false;
    }
}

void HideAllMirrors() {
    for (auto& [mon, entry] : g_mirrors) {
        HideMirrorEntry(entry);
    }
}

HWND CreateMirrorWindow(DWORD targetBand) {
    const DWORD exStyle = WS_EX_TOPMOST |
                          WS_EX_TOOLWINDOW |
                          WS_EX_NOACTIVATE |
                          WS_EX_TRANSPARENT |
                          WS_EX_NOREDIRECTIONBITMAP;
    const DWORD style = WS_POPUP;
    HINSTANCE hInst = GetModInstance();

    HWND hwnd = nullptr;
    if (g_createWindowInBand && targetBand != 0) {
        hwnd = g_createWindowInBand(
            exStyle,
            kMirrorClassName,
            L"",
            style,
            0, 0, 1, 1,
            nullptr,
            nullptr,
            hInst,
            nullptr,
            targetBand);
        if (!hwnd) {
            Wh_Log(L"CreateWindowInBand(band=%lu) failed (err=%lu), falling back to CreateWindowExW",
                   targetBand, GetLastError());
        }
    }

    if (!hwnd) {
        hwnd = CreateWindowExW(
            exStyle,
            kMirrorClassName,
            L"",
            style,
            0, 0, 1, 1,
            nullptr,
            nullptr,
            hInst,
            nullptr);
    }

    if (hwnd) {
        // Ensure transparent composition for DWM thumbnail content.
        MARGINS margins = {-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);
    } else {
        Wh_Log(L"Failed to create mirror window (err=%lu)", GetLastError());
    }

    return hwnd;
}

struct MonitorRecord {
    HMONITOR hMon = nullptr;
    MONITORINFO info{};
    int number = 0;
};

BOOL CALLBACK EnumMonitorsCallback(HMONITOR hMon, HDC, LPRECT, LPARAM lParam) {
    auto* list = reinterpret_cast<std::vector<MonitorRecord>*>(lParam);
    MonitorRecord rec{};
    rec.hMon = hMon;
    rec.info.cbSize = sizeof(MONITORINFO);
    if (GetMonitorInfoW(hMon, &rec.info)) {
        list->push_back(rec);
    }
    return TRUE;
}

void EnumerateNumberedMonitors(std::vector<MonitorRecord>& outMonitors) {
    outMonitors.clear();
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorsCallback, reinterpret_cast<LPARAM>(&outMonitors));

    std::sort(outMonitors.begin(), outMonitors.end(), [](const MonitorRecord& a, const MonitorRecord& b) {
        const RECT& ra = a.info.rcMonitor;
        const RECT& rb = b.info.rcMonitor;
        if (ra.left != rb.left) {
            return ra.left < rb.left;
        }
        if (ra.top != rb.top) {
            return ra.top < rb.top;
        }
        if (ra.right != rb.right) {
            return ra.right < rb.right;
        }
        return ra.bottom < rb.bottom;
    });

    for (size_t i = 0; i < outMonitors.size(); i++) {
        outMonitors[i].number = static_cast<int>(i) + 1;
    }
}

void LogMonitorLayout(const std::vector<MonitorRecord>& monitors) {
    Wh_Log(L"Monitors (left-to-right, top-to-bottom): count=%zu", monitors.size());
    for (const auto& mon : monitors) {
        const RECT& r = mon.info.rcMonitor;
        const bool isPrimary = (mon.info.dwFlags & MONITORINFOF_PRIMARY) != 0;
        Wh_Log(L"  [%d] hMon=%p rect=(%ld,%ld)-(%ld,%ld) %ldx%ld%ls",
               mon.number,
               mon.hMon,
               r.left, r.top, r.right, r.bottom,
               r.right - r.left, r.bottom - r.top,
               isPrimary ? L" (primary)" : L"");
    }
}

bool IsMonitorFilteredOut(int monitorNumber,
                          MonitorFilterMode mode,
                          const std::unordered_set<int>& filteredList) {
    if (filteredList.empty()) {
        return false;
    }
    const bool inList = filteredList.find(monitorNumber) != filteredList.end();
    return (mode == MonitorFilterMode::Exclude) ? inList : !inList;
}

bool IsIgnoredFullscreenClass(const wchar_t* className) {
    return wcscmp(className, kMirrorClassName) == 0 ||
           wcscmp(className, kCoordinatorClassName) == 0 ||
           wcscmp(className, kConfirmatorClassName) == 0 ||
           wcscmp(className, kConfirmatorClassNameWasdk) == 0 ||
           wcscmp(className, L"Progman") == 0 ||
           wcscmp(className, L"WorkerW") == 0 ||
           wcscmp(className, L"Shell_TrayWnd") == 0 ||
           wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0 ||
           wcscmp(className, L"EdgeUiInputTopWndClass") == 0 ||
           wcscmp(className, L"NativeHWNDHost") == 0 ||
           wcscmp(className, L"MultitaskingViewFrame") == 0 ||
           wcscmp(className, L"ForegroundStaging") == 0 ||
           wcscmp(className, L"ApplicationManager_DesktopShellWindow") == 0;
}

bool GetEffectiveWindowRect(HWND hwnd, RECT& outRect) {
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &outRect, sizeof(outRect)))) {
        return true;
    }
    return GetWindowRect(hwnd, &outRect) != FALSE;
}

struct FullscreenScanMonitor {
    MONITORINFO info{};
    bool decided = false;
    bool isFullscreen = false;
};

struct FullscreenScanContext {
    HWND confirmatorHwnd = nullptr;
    std::unordered_map<HMONITOR, FullscreenScanMonitor> monitors;
    size_t undecidedCount = 0;
};

BOOL CALLBACK FullscreenEnumWindowsProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FullscreenScanContext*>(lParam);
    if (ctx->undecidedCount == 0) {
        return FALSE;
    }

    if (!hwnd || hwnd == ctx->confirmatorHwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return TRUE;
    }

    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT)) != 0) {
        return TRUE;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }

    wchar_t className[64] = {};
    if (GetClassNameW(hwnd, className, ARRAYSIZE(className)) == 0 ||
        IsIgnoredFullscreenClass(className)) {
        return TRUE;
    }

    RECT winRect{};
    if (!GetEffectiveWindowRect(hwnd, winRect)) {
        return TRUE;
    }

    const LONG winW = winRect.right - winRect.left;
    const LONG winH = winRect.bottom - winRect.top;
    if (winW <= 0 || winH <= 0) {
        return TRUE;
    }

    HMONITOR winMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    auto it = ctx->monitors.find(winMon);
    if (it == ctx->monitors.end() || it->second.decided) {
        return TRUE;
    }

    FullscreenScanMonitor& monState = it->second;
    const RECT& monRect = monState.info.rcMonitor;
    const RECT& workRect = monState.info.rcWork;

    constexpr LONG kTolerance = 2;
    const bool coversMonitor =
        winRect.left <= monRect.left + kTolerance &&
        winRect.top <= monRect.top + kTolerance &&
        winRect.right >= monRect.right - kTolerance &&
        winRect.bottom >= monRect.bottom - kTolerance;

    const bool hasTaskbarInset =
        workRect.left != monRect.left ||
        workRect.top != monRect.top ||
        workRect.right != monRect.right ||
        workRect.bottom != monRect.bottom;

    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const bool looksLikeNormalMaximized =
        IsZoomed(hwnd) &&
        ((style & WS_CAPTION) == WS_CAPTION) &&
        ((style & WS_THICKFRAME) != 0);

    if (coversMonitor && (hasTaskbarInset || !looksLikeNormalMaximized)) {
        monState.decided = true;
        monState.isFullscreen = true;
        ctx->undecidedCount--;
        Wh_Log(L"Detected fullscreen window %p (class='%ls') on monitor %p", hwnd, className, winMon);
        return ctx->undecidedCount > 0 ? TRUE : FALSE;
    }

    // If a non-topmost substantial normal window is above any lower windows on this monitor,
    // treat this monitor as not running a fullscreen app.
    if ((exStyle & WS_EX_TOPMOST) == 0) {
        const LONG monW = monRect.right - monRect.left;
        const LONG monH = monRect.bottom - monRect.top;
        if (IsZoomed(hwnd) || (winW * 2 >= monW && winH * 2 >= monH)) {
            monState.decided = true;
            monState.isFullscreen = false;
            ctx->undecidedCount--;
            return ctx->undecidedCount > 0 ? TRUE : FALSE;
        }
    }

    return TRUE;
}

void DetectFullscreenMonitors(const std::vector<MonitorRecord>& monitors,
                              HWND confirmatorHwnd,
                              std::unordered_set<HMONITOR>& outFullscreenMonitors) {
    outFullscreenMonitors.clear();
    if (monitors.empty()) {
        return;
    }

    FullscreenScanContext ctx{};
    ctx.confirmatorHwnd = confirmatorHwnd;
    for (const auto& mon : monitors) {
        FullscreenScanMonitor state{};
        state.info = mon.info;
        ctx.monitors[mon.hMon] = state;
    }
    ctx.undecidedCount = ctx.monitors.size();

    EnumWindows(FullscreenEnumWindowsProc, reinterpret_cast<LPARAM>(&ctx));

    for (const auto& [hMon, state] : ctx.monitors) {
        if (state.isFullscreen) {
            outFullscreenMonitors.insert(hMon);
        }
    }
}

void SyncMirrorsOnWorkerThread() {
    g_syncPending.store(false, std::memory_order_release);

    HWND src = g_confirmatorHwnd.load(std::memory_order_acquire);
    if (!src || !IsWindow(src)) {
        g_weCloakedSource = false;
        g_lastSourceVisible = false;
        g_fullscreenCacheValid = false;
        g_cachedFullscreenMonitors.clear();
        if (src) {
            g_confirmatorHwnd.compare_exchange_strong(src, nullptr, std::memory_order_acq_rel);
        }
        DestroyAllMirrors();
        return;
    }

    const BOOL srcVisible = IsWindowVisible(src);
    DWORD cloaked = 0;
    DwmGetWindowAttribute(src, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    const bool cloakedBySystem = (cloaked != 0) && !g_weCloakedSource;

    RECT srcRect{};
    if (!srcVisible || cloakedBySystem || !GetWindowRect(src, &srcRect)) {
        if (g_lastSourceVisible) {
            Wh_Log(L"Primary OSD hidden/cloaked (visible=%d, cloaked=%lu)", srcVisible, cloaked);
            g_lastSourceVisible = false;
        }
        g_fullscreenCacheValid = false;
        g_cachedFullscreenMonitors.clear();
        SetSourceCloaked(src, false);
        HideAllMirrors();
        return;
    }

    const int srcW = srcRect.right - srcRect.left;
    const int srcH = srcRect.bottom - srcRect.top;
    if (srcW <= 0 || srcH <= 0) {
        if (g_lastSourceVisible) {
            g_lastSourceVisible = false;
        }
        g_fullscreenCacheValid = false;
        g_cachedFullscreenMonitors.clear();
        SetSourceCloaked(src, false);
        HideAllMirrors();
        return;
    }

    const bool justBecameVisible = !g_lastSourceVisible;
    if (justBecameVisible) {
        Wh_Log(L"Primary OSD shown: rect=(%ld,%ld)-(%ld,%ld) size=%dx%d",
               srcRect.left, srcRect.top, srcRect.right, srcRect.bottom, srcW, srcH);
        g_lastSourceVisible = true;
        g_lastSourceRect = srcRect;
        g_cachedPositionIndex = ReadConfirmatorPositionIndex();
    } else {
        const int prevW = g_lastSourceRect.right - g_lastSourceRect.left;
        const int prevH = g_lastSourceRect.bottom - g_lastSourceRect.top;
        if (srcW != prevW || srcH != prevH) {
            Wh_Log(L"Primary OSD resized: rect=(%ld,%ld)-(%ld,%ld) size=%dx%d",
                   srcRect.left, srcRect.top, srcRect.right, srcRect.bottom, srcW, srcH);
        }
        g_lastSourceRect = srcRect;
    }

    std::vector<MonitorRecord> monitors;
    EnumerateNumberedMonitors(monitors);

    HMONITOR srcMon = MonitorFromWindow(src, MONITOR_DEFAULTTONEAREST);
    MONITORINFO srcMonInfo{};
    srcMonInfo.cbSize = sizeof(MONITORINFO);
    if (!srcMon || !GetMonitorInfoW(srcMon, &srcMonInfo)) {
        g_fullscreenCacheValid = false;
        g_cachedFullscreenMonitors.clear();
        SetSourceCloaked(src, false);
        HideAllMirrors();
        return;
    }

    MonitorFilterMode filterMode = MonitorFilterMode::Exclude;
    std::unordered_set<int> filteredMonitors;
    {
        std::lock_guard<std::mutex> lock(g_filterSettingsMutex);
        filterMode = g_monitorFilterMode;
        filteredMonitors = g_filteredMonitors;
    }

    int srcMonNumber = 0;
    for (const auto& mon : monitors) {
        if (mon.hMon == srcMon) {
            srcMonNumber = mon.number;
            break;
        }
    }

    const bool skipFullscreen = g_skipFullscreenMonitors.load(std::memory_order_acquire);
    if (skipFullscreen) {
        const bool invalidated =
            g_invalidateFullscreenCache.exchange(false, std::memory_order_acq_rel);
        const ULONGLONG now = GetTickCount64();
        if (justBecameVisible ||
            invalidated ||
            !g_fullscreenCacheValid ||
            (now - g_lastFullscreenScanTick >= kFullscreenScanCacheMs)) {
            DetectFullscreenMonitors(monitors, src, g_cachedFullscreenMonitors);
            g_lastFullscreenScanTick = now;
            g_fullscreenCacheValid = true;
        }
    } else {
        g_invalidateFullscreenCache.store(false, std::memory_order_release);
        g_fullscreenCacheValid = false;
        g_cachedFullscreenMonitors.clear();
    }

    const bool primaryIsFullscreen =
        skipFullscreen && (g_cachedFullscreenMonitors.find(srcMon) != g_cachedFullscreenMonitors.end());
    const bool primaryFilteredOut =
        (srcMonNumber > 0) && IsMonitorFilteredOut(srcMonNumber, filterMode, filteredMonitors);

    if (monitors.size() <= 1) {
        SetSourceCloaked(src, primaryIsFullscreen || primaryFilteredOut);
        DestroyAllMirrors();
        return;
    }

    UINT srcDpiX = 96;
    UINT srcDpiY = 96;
    GetMonitorDpiSafe(srcMon, srcDpiX, srcDpiY);

    DWORD srcBand = 0;
    if (g_getWindowBand) {
        g_getWindowBand(src, &srcBand);
    }

    const DWORD positionIndex = g_cachedPositionIndex;
    const DisplayMode displayMode = g_displayMode.load(std::memory_order_acquire);
    const HMONITOR targetSecondaryMon = ResolveTargetSecondaryMonitor(displayMode, srcMon);

    const bool hidePrimary =
        primaryIsFullscreen ||
        primaryFilteredOut ||
        ((displayMode == DisplayMode::OnlyCursorMonitor ||
          displayMode == DisplayMode::OnlyActiveWindowMonitor) &&
         (targetSecondaryMon != nullptr));
    SetSourceCloaked(src, hidePrimary);

    // Remove stale mirrors (disconnected monitors or monitor that became primary).
    for (auto it = g_mirrors.begin(); it != g_mirrors.end();) {
        bool stillSecondary = false;
        for (const auto& m : monitors) {
            if (m.hMon == it->first && m.hMon != srcMon) {
                stillSecondary = true;
                break;
            }
        }
        if (!stillSecondary) {
            DestroyMirrorEntry(it->second);
            it = g_mirrors.erase(it);
        } else {
            ++it;
        }
    }

    // Update or create mirrors on matching secondary monitors.
    for (const auto& mon : monitors) {
        if (mon.hMon == srcMon) {
            continue;
        }

        const bool monitorIsFullscreen =
            skipFullscreen &&
            (g_cachedFullscreenMonitors.find(mon.hMon) != g_cachedFullscreenMonitors.end());
        const bool monitorFilteredOut =
            IsMonitorFilteredOut(mon.number, filterMode, filteredMonitors);
        const bool shouldShowOnMonitor =
            !monitorIsFullscreen &&
            !monitorFilteredOut &&
            ((displayMode == DisplayMode::AllMonitors) || (mon.hMon == targetSecondaryMon));

        if (!shouldShowOnMonitor) {
            auto it = g_mirrors.find(mon.hMon);
            if (it != g_mirrors.end()) {
                HideMirrorEntry(it->second);
            }
            continue;
        }

        MirrorEntry& entry = g_mirrors[mon.hMon];

        // Recreate if window is gone or Z-order band changed.
        if (!entry.hwnd || !IsWindow(entry.hwnd) || entry.band != srcBand) {
            DestroyMirrorEntry(entry);
            entry.hwnd = CreateMirrorWindow(srcBand);
            if (!entry.hwnd) {
                continue;
            }
            entry.band = srcBand;
            Wh_Log(L"Created mirror HWND %p for monitor %p (band=%lu)", entry.hwnd, mon.hMon, srcBand);
        }

        // Bind or rebind DWM thumbnail to the live Hardware Confirmator HWND.
        if (!entry.thumbnail || entry.boundSource != src) {
            if (entry.thumbnail) {
                DwmUnregisterThumbnail(entry.thumbnail);
                entry.thumbnail = nullptr;
            }
            HRESULT hr = DwmRegisterThumbnail(entry.hwnd, src, &entry.thumbnail);
            if (FAILED(hr) || !entry.thumbnail) {
                Wh_Log(L"DwmRegisterThumbnail failed (hr=0x%08lx) for mirror %p -> src %p",
                       hr, entry.hwnd, src);
                continue;
            }
            entry.boundSource = src;
        }

        UINT dstDpiX = 96;
        UINT dstDpiY = 96;
        GetMonitorDpiSafe(mon.hMon, dstDpiX, dstDpiY);

        RECT dstRect = ComputeMirrorRect(
            srcRect, srcMonInfo, mon.info, srcDpiX, srcDpiY, dstDpiX, dstDpiY, positionIndex);
        const int dstW = dstRect.right - dstRect.left;
        const int dstH = dstRect.bottom - dstRect.top;

        const UINT swpFlags = SWP_NOACTIVATE | SWP_SHOWWINDOW;
        SetWindowPos(entry.hwnd, HWND_TOPMOST, dstRect.left, dstRect.top, dstW, dstH, swpFlags);
        entry.visible = true;

        DWM_THUMBNAIL_PROPERTIES props{};
        props.dwFlags = DWM_TNP_RECTDESTINATION |
                        DWM_TNP_VISIBLE |
                        DWM_TNP_OPACITY |
                        DWM_TNP_SOURCECLIENTAREAONLY;
        props.rcDestination = RECT{0, 0, dstW, dstH};
        props.opacity = 255;
        props.fVisible = TRUE;
        props.fSourceClientAreaOnly = TRUE;

        HRESULT hr = DwmUpdateThumbnailProperties(entry.thumbnail, &props);
        if (FAILED(hr)) {
            Wh_Log(L"DwmUpdateThumbnailProperties failed (hr=0x%08lx), re-registering thumbnail", hr);
            DwmUnregisterThumbnail(entry.thumbnail);
            entry.thumbnail = nullptr;
            entry.boundSource = nullptr;
            if (SUCCEEDED(DwmRegisterThumbnail(entry.hwnd, src, &entry.thumbnail)) && entry.thumbnail) {
                entry.boundSource = src;
                DwmUpdateThumbnailProperties(entry.thumbnail, &props);
            }
        }
    }
}

LRESULT CALLBACK MirrorWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

LRESULT CALLBACK CoordinatorWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_SYNC:
            SyncMirrorsOnWorkerThread();
            return 0;
        case WM_DISPLAYCHANGE: {
            Wh_Log(L"WM_DISPLAYCHANGE received, re-syncing OSD mirrors");
            g_fullscreenCacheValid = false;
            std::vector<MonitorRecord> monitors;
            EnumerateNumberedMonitors(monitors);
            LogMonitorLayout(monitors);
            SyncMirrorsOnWorkerThread();
            return 0;
        }
        case WM_APP_SHUTDOWN:
            DestroyAllMirrors();
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

void CALLBACK LocationWinEventProc(HWINEVENTHOOK,
                                   DWORD event,
                                   HWND hwnd,
                                   LONG idObject,
                                   LONG idChild,
                                   DWORD,
                                   DWORD) {
    if (event != EVENT_OBJECT_LOCATIONCHANGE || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) {
        return;
    }
    if (hwnd && hwnd == g_confirmatorHwnd.load(std::memory_order_acquire)) {
        SyncMirrorsOnWorkerThread();
    }
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE hInst = GetModInstance();

    WNDCLASSEXW coordClass{};
    coordClass.cbSize = sizeof(coordClass);
    coordClass.lpfnWndProc = CoordinatorWndProc;
    coordClass.hInstance = hInst;
    coordClass.lpszClassName = kCoordinatorClassName;
    bool coordClassRegistered = (RegisterClassExW(&coordClass) != 0);
    if (!coordClassRegistered) {
        Wh_Log(L"Failed to register coordinator window class (err=%lu)", GetLastError());
    }

    WNDCLASSEXW mirrorClass{};
    mirrorClass.cbSize = sizeof(mirrorClass);
    mirrorClass.lpfnWndProc = MirrorWndProc;
    mirrorClass.hInstance = hInst;
    mirrorClass.lpszClassName = kMirrorClassName;
    bool mirrorClassRegistered = false;
    if (coordClassRegistered) {
        mirrorClassRegistered = (RegisterClassExW(&mirrorClass) != 0);
        if (!mirrorClassRegistered) {
            Wh_Log(L"Failed to register mirror window class (err=%lu)", GetLastError());
        }
    }

    HWND coordHwnd = nullptr;
    if (coordClassRegistered && mirrorClassRegistered) {
        // Use a regular hidden popup (not HWND_MESSAGE) so it receives WM_DISPLAYCHANGE broadcasts.
        coordHwnd = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kCoordinatorClassName,
            L"",
            WS_POPUP,
            0, 0, 0, 0,
            nullptr,
            nullptr,
            hInst,
            nullptr);
        if (!coordHwnd) {
            Wh_Log(L"Failed to create coordinator window (err=%lu)", GetLastError());
        }
    }

    g_coordinatorHwnd.store(coordHwnd, std::memory_order_release);

    if (coordHwnd) {
        std::vector<MonitorRecord> monitors;
        EnumerateNumberedMonitors(monitors);
        LogMonitorLayout(monitors);

        g_locationWinEventHook = SetWinEventHook(
            EVENT_OBJECT_LOCATIONCHANGE,
            EVENT_OBJECT_LOCATIONCHANGE,
            nullptr,
            LocationWinEventProc,
            g_currentPid,
            0,
            WINEVENT_OUTOFCONTEXT);
    }

    if (g_workerReadyEvent) {
        SetEvent(g_workerReadyEvent);
    }

    if (coordHwnd) {
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_locationWinEventHook) {
        UnhookWinEvent(g_locationWinEventHook);
        g_locationWinEventHook = nullptr;
    }

    SetSourceCloaked(g_confirmatorHwnd.load(std::memory_order_acquire), false, false);
    DestroyAllMirrors();
    g_coordinatorHwnd.store(nullptr, std::memory_order_release);

    if (mirrorClassRegistered) {
        UnregisterClassW(kMirrorClassName, hInst);
    }
    if (coordClassRegistered) {
        UnregisterClassW(kCoordinatorClassName, hInst);
    }
    return 0;
}

BOOL CALLBACK InitialEnumWindowsProc(HWND hwnd, LPARAM) {
    if (IsHardwareConfirmatorWindow(hwnd)) {
        g_confirmatorHwnd.store(hwnd, std::memory_order_release);
        Wh_Log(L"Found existing Hardware Confirmator window on init: %p", hwnd);
        return FALSE;
    }
    return TRUE;
}

// --- Win32 / DWM Hooks ---

BOOL WINAPI SetWindowPos_Hook(HWND hWnd,
                              HWND hWndInsertAfter,
                              int X,
                              int Y,
                              int cx,
                              int cy,
                              UINT uFlags) {
    BOOL result = SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    if (result && hWnd) {
        TrackIfConfirmatorAndSync(hWnd);
    }
    return result;
}

BOOL WINAPI MoveWindow_Hook(HWND hWnd,
                            int X,
                            int Y,
                            int nWidth,
                            int nHeight,
                            BOOL bRepaint) {
    BOOL result = MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
    if (result && hWnd) {
        TrackIfConfirmatorAndSync(hWnd);
    }
    return result;
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    BOOL result = ShowWindow_Original(hWnd, nCmdShow);
    if (hWnd) {
        TrackIfConfirmatorAndSync(hWnd);
    }
    return result;
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    HRESULT hr = DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute, cbAttribute);
    if (SUCCEEDED(hr) && dwAttribute == DWMWA_CLOAK && hwnd) {
        TrackIfConfirmatorAndSync(hwnd);
    }
    return hr;
}

BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    bool wasConfirmator = (hWnd && hWnd == g_confirmatorHwnd.load(std::memory_order_acquire));
    BOOL result = DestroyWindow_Original(hWnd);
    if (wasConfirmator) {
        HWND expected = hWnd;
        g_confirmatorHwnd.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);
        Wh_Log(L"Hardware Confirmator window destroyed: %p", hWnd);
        RequestSync();
    }
    return result;
}

void ShutdownWorkerThread() {
    g_uninitializing.store(true, std::memory_order_release);

    HWND coordHwnd = g_coordinatorHwnd.load(std::memory_order_acquire);
    if (coordHwnd) {
        if (!PostMessageW(coordHwnd, WM_APP_SHUTDOWN, 0, 0) && g_workerThreadId != 0) {
            PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        }
    } else if (g_workerThreadId != 0) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
    }

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    g_workerThreadId = 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Windows 11 Multi-Monitor OSD");

    g_currentPid = GetCurrentProcessId();
    g_uninitializing.store(false, std::memory_order_release);
    LoadSettings();

    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    if (kernel32) {
        g_getThreadDescription = reinterpret_cast<GetThreadDescription_t>(
            GetProcAddress(kernel32, "GetThreadDescription"));
    }

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        g_getWindowBand = reinterpret_cast<GetWindowBand_t>(
            GetProcAddress(user32, "GetWindowBand"));
        g_createWindowInBand = reinterpret_cast<CreateWindowInBand_t>(
            GetProcAddress(user32, "CreateWindowInBand"));
    }

    Wh_Log(L"APIs resolved: GetThreadDescription=%p, GetWindowBand=%p, CreateWindowInBand=%p",
           reinterpret_cast<void*>(g_getThreadDescription),
           reinterpret_cast<void*>(g_getWindowBand),
           reinterpret_cast<void*>(g_createWindowInBand));

    g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReadyEvent) {
        Wh_Log(L"Failed to create worker ready event (err=%lu)", GetLastError());
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"Failed to create worker thread (err=%lu)", GetLastError());
        CloseHandle(g_workerReadyEvent);
        g_workerReadyEvent = nullptr;
        g_workerThreadId = 0;
        return FALSE;
    }

    HANDLE waitHandles[] = {g_workerReadyEvent, g_workerThread};
    WaitForMultipleObjects(ARRAYSIZE(waitHandles), waitHandles, FALSE, INFINITE);
    CloseHandle(g_workerReadyEvent);
    g_workerReadyEvent = nullptr;

    if (!g_coordinatorHwnd.load(std::memory_order_acquire)) {
        Wh_Log(L"Worker coordinator window failed to initialize");
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        g_workerThreadId = 0;
        return FALSE;
    }

    // Scan for an already-created Hardware Confirmator window if enabled mid-session.
    EnumWindows(InitialEnumWindowsProc, 0);

    if (!WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original)) {
        Wh_Log(L"Failed to hook SetWindowPos");
        ShutdownWorkerThread();
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(MoveWindow, MoveWindow_Hook, &MoveWindow_Original)) {
        Wh_Log(L"Failed to hook MoveWindow");
        ShutdownWorkerThread();
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original)) {
        Wh_Log(L"Failed to hook ShowWindow");
        ShutdownWorkerThread();
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            DwmSetWindowAttribute, DwmSetWindowAttribute_Hook, &DwmSetWindowAttribute_Original)) {
        Wh_Log(L"Failed to hook DwmSetWindowAttribute");
        ShutdownWorkerThread();
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            DestroyWindow, DestroyWindow_Hook, &DestroyWindow_Original)) {
        Wh_Log(L"Failed to hook DestroyWindow");
        ShutdownWorkerThread();
        return FALSE;
    }

    if (g_confirmatorHwnd.load(std::memory_order_acquire)) {
        RequestSync();
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    LoadSettings();
    g_invalidateFullscreenCache.store(true, std::memory_order_release);
    RequestSync();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Windows 11 Multi-Monitor OSD");

    ShutdownWorkerThread();
    g_confirmatorHwnd.store(nullptr, std::memory_order_release);
}
