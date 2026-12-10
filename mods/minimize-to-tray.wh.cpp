// ==WindhawkMod==
// @id              minimize-to-tray
// @name            Minimize to tray
// @description     Right-click a window's minimize button to hide it in the system tray.
// @version         1.2.1
// @author          0Allu
// @github          https://github.com/0Allu
// @homepage        https://github.com/0Allu/minimize-to-tray
// @donateUrl       https://ko-fi.com/0allu
// @include         windhawk.exe
// @compilerOptions -lshell32 -lshcore -lole32 -luuid -lbcrypt
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Minimize to tray

Right-click a window's minimize button to hide the window in the system tray.

![Minimize to tray demo](https://raw.githubusercontent.com/0Allu/minimize-to-tray/main/assets/minimize-to-tray-demo.gif)

## Usage

- Right-click a window's minimize button to send it to the tray.
- Left-click its tray icon to restore it.
- Right-click its tray icon to restore or close the window.

The application continues running while its window is hidden.

Enable **Show icons in the notification area** to ask Windows to show icons
next to the clock instead of in the overflow (^) menu. Explorer may not apply
the change on every Windows build. If an icon stays in overflow, you can drag
it next to the clock. The same executable gets the same tray icon identity
after a restart. If you hide several of its windows, each gets a separate
slot; slots are reused when windows are restored. Icons from older versions
may need to be moved once because their IDs didn't identify an application.

Turning the option off removes automatic pins the mod can still identify as
its own. If Windows has rewritten an icon's settings since it was pinned, the
mod leaves its current placement alone so it doesn't undo a manual pin.

## Custom title bars

Standard Windows minimize buttons work automatically. For applications which
draw their own title bar, the mod also uses an approximate Windows-style caption
button layout. This compatibility detection is enabled by default and can be
disabled in the mod settings if it conflicts with a particular application.

Custom rules can override the generic geometry for applications with unusual
title bars, such as Steam. A custom rule uses this format:

`executable|window class|height|min right|max right`

The three numeric values are in DPI-independent pixels. `height` is the maximum
distance below the top of the window, and `min right` / `max right` define the
button's distance from the right edge.

## Excluded processes

Add executable names (for example `notepad.exe`) to the exclusion list in the
mod settings to leave their minimize button alone. Right-clicking it then
should do nothing. Matching is case-insensitive and uses
the executable file name only.

## Compatibility

Windows 10 version 1703 or later is required.

Applications running with administrator privileges are not supported when the
mod is running at normal user privileges. This is due to Windows User Interface
Privilege Isolation (UIPI).

Custom title bar compatibility detection applies only to unowned top-level
application windows. Tool windows, non-activating windows, child windows,
dialogs and owned popups are ignored.

## Safety

A tray icon is created before a window is hidden. If the tray icon cannot be
created, the window is left visible. If the mod is disabled or unloaded
normally, restore requests are posted for all windows hidden by the mod. Hidden
windows are also recovered if the dedicated mod process restarts.

If the dedicated tool process is forcibly terminated and the mod is then
disabled before it can restart, recovery code cannot run. In that unusual case,
the affected application may need to be restarted manually.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableCustomTitleBarRules: true
  $name: Enable custom title bar detection
  $description: >-
    Uses an approximate Windows-style caption-button layout when an application
    does not expose a standard minimize button. Disable this if the heuristic
    conflicts with an application. Custom rules below can override the generic
    geometry for unusual title bars.

- customTitleBarRules:
  - steam.exe|SDL_app|48|68|115
  - steamwebhelper.exe|SDL_app|48|68|115
  $name: Custom title bar rules
  $description: >-
    One rule per application in the format executable|window class|height|min
    right|max right. Numeric values are DPI-independent pixels measured from
    the top and right edges of the window. Use * as the window class to match
    any class for the executable.

- excludedProcesses: [""]
  $name: Excluded processes
  $description: >-
    Executable names (for example notepad.exe) for which right-clicking the
    minimize button keeps its normal behavior. Matching is case-insensitive
    and uses the file name only.

- showIconsInNotificationArea: false
  $name: Show icons in the notification area
  $description: >-
    Ask Windows to show new icons next to the clock instead of in the
    overflow (^) menu. Existing Windows tray preferences take priority.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <bcrypt.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr UINT WM_TRAY_ICON = WM_APP + 100;
constexpr UINT WM_HIDE_WINDOW = WM_APP + 101;
constexpr UINT WM_RELOAD_SETTINGS = WM_APP + 102;
constexpr UINT WM_PROBE_POINT = WM_APP + 103;

constexpr UINT_PTR TIMER_CLEANUP = 1;
constexpr UINT_PTR TIMER_TRAY_PLACEMENT = 2;
constexpr UINT PLACEMENT_RETRY_MS = 100;
constexpr UINT PLACEMENT_ATTEMPTS = 15;

constexpr UINT MENU_RESTORE = 1;
constexpr UINT MENU_CLOSE = 2;

constexpr DWORD HIT_TEST_TIMEOUT_MS = 40;
constexpr DWORD WORKER_SHUTDOWN_TIMEOUT_MS = 5000;
constexpr DWORD DETECTION_VERDICT_MAX_AGE_MS = 30000;
constexpr int PROBE_MOVE_THRESHOLD_DIP = 6;
constexpr int GENERIC_CUSTOM_TITLE_HEIGHT_DIP = 48;
constexpr int GENERIC_CUSTOM_BUTTON_WIDTH_DIP = 46;

// uID routes clicks to a live window; guidItem identifies the icon to Explorer.
constexpr UINT TRAY_ID_BASE = 0x0A110000;

constexpr wchar_t HIDDEN_WINDOW_PROPERTY[] =
    L"Windhawk.MinimizeToTray.HiddenWindow.v1";
constexpr wchar_t CONTROLLER_CLASS[] = L"WindhawkMinimizeToTrayController";
constexpr wchar_t NOTIFY_ICON_SETTINGS_KEY[] =
    L"Control Panel\\NotifyIconSettings";
// Outside Explorer's keys: saving a receipt must not change the revision it
// describes. Each value is named after the exact NotifyIconSettings subkey.
constexpr wchar_t PROMOTION_RECEIPTS[] = L"Software\\Windhawk.MinimizeToTray\\Promotions";

struct PromotionReceipt {
    GUID guid;
    FILETIME revision;
};

struct PendingPromotion {
    std::wstring name;
    PromotionReceipt receipt;
    HKEY entry = nullptr;
    HKEY ledger = nullptr;
    HANDLE changed = nullptr;

    PendingPromotion(PCWSTR name, GUID guid) : name(name), receipt{guid, {}} {}
    PendingPromotion(PendingPromotion&& other) noexcept :
        name(std::move(other.name)), receipt(other.receipt),
        entry(std::exchange(other.entry, nullptr)),
        ledger(std::exchange(other.ledger, nullptr)),
        changed(std::exchange(other.changed, nullptr)) {}
    ~PendingPromotion() {
        if (entry) RegCloseKey(entry); // Cancel the watch before closing its event.
        if (changed) CloseHandle(changed);
        if (ledger) RegCloseKey(ledger);
    }
};

struct TrayItem {
    HWND hwnd = nullptr;
    DWORD processId = 0;
    UINT id = 0;
    GUID guid = {};
    HICON icon = nullptr;
    bool ownsIcon = false;
    bool iconAdded = false;
    bool registeredOnce = false;
    bool observedHidden = false;
    UINT placementAttemptsLeft = 0;
    std::wstring title;
};

struct CustomTitleBarRule {
    std::wstring executable;
    std::wstring windowClass;
    int heightDip = 0;
    int minRightDip = 0;
    int maxRightDip = 0;
};

struct CachedWindowIdentity {
    HWND hwnd = nullptr;
    DWORD processId = 0;
    std::wstring executable;
    std::wstring windowClass;
    ULONGLONG lastUsedTick = 0;
};

struct ProbeRequest {
    POINT point = {};
    ULONGLONG serial = 0;
};

struct DetectionVerdict {
    HWND hwnd = nullptr;
    DWORD processId = 0;
    RECT windowRect = {};
    RECT minimizeRect = {};
    ULONGLONG completedTick = 0;
    bool valid = false;
};

HWND g_controllerWindow = nullptr;
HHOOK g_mouseHook = nullptr;

HANDLE g_workerThread = nullptr;
HANDLE g_workerStartedEvent = nullptr;
bool g_workerStartedSuccessfully = false;

HANDLE g_hookThread = nullptr;
HANDLE g_hookStartedEvent = nullptr;
DWORD g_hookThreadId = 0;
bool g_hookStartedSuccessfully = false;

UINT g_taskbarCreatedMessage = 0;
UINT g_nextTrayId = 1;
// Tray placement, like g_trayItems, belongs to the controller thread.
bool g_showIconsInNotificationArea = false;
bool g_placementTimerRunning = false;
std::vector<PendingPromotion> g_pendingPromotions;

HWND g_rightClickWindow = nullptr;
DWORD g_rightClickProcessId = 0;
POINT g_rightClickPoint = {};
RECT g_rightClickMinimizeRect = {};

HWND g_lastProbeWindow = nullptr;
POINT g_lastProbePoint = {};
ULONGLONG g_lastProbePostTick = 0;

SRWLOCK g_detectionLock = SRWLOCK_INIT;
bool g_enableCustomTitleBarRules = false;
int g_maxCustomRuleHeightDip = 0;
int g_maxCustomRuleRightDip = 0;
std::vector<CustomTitleBarRule> g_customTitleBarRules;
std::vector<std::wstring> g_excludedProcesses;

SRWLOCK g_probeLock = SRWLOCK_INIT;
ProbeRequest g_pendingProbe;
DetectionVerdict g_detectionVerdict;
ULONGLONG g_nextProbeSerial = 1;
std::atomic<bool> g_probeMessagePending{false};

std::vector<CachedWindowIdentity> g_windowIdentityCache;
std::vector<TrayItem> g_trayItems;
// Only retry deletion of registrations actually made by this controller.
std::vector<NOTIFYICONIDENTIFIER> g_retiredIcons;

DWORD GetWindowProcessId(HWND hwnd) {
    DWORD processId = 0;
    if (hwnd) {
        GetWindowThreadProcessId(hwnd, &processId);
    }
    return processId;
}

UINT GetMonitorDpiSafe(HWND hwnd) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!monitor) {
        return 96;
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    if (SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
        dpiX) {
        return dpiX;
    }

    return 96;
}

bool IsTrayItemWindowValid(const TrayItem& item) {
    return IsWindow(item.hwnd) &&
           GetWindowProcessId(item.hwnd) == item.processId;
}

TrayItem* FindTrayItemByWindow(HWND hwnd) {
    DWORD processId = GetWindowProcessId(hwnd);

    for (auto& item : g_trayItems) {
        if (item.hwnd == hwnd && item.processId == processId) {
            return &item;
        }
    }

    return nullptr;
}

TrayItem* FindTrayItemById(UINT id) {
    for (auto& item : g_trayItems) {
        if (item.id == id) {
            return &item;
        }
    }

    return nullptr;
}

std::wstring GetWindowTitleSafe(HWND hwnd) {
    wchar_t title[256] = {};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));

    if (!title[0]) {
        return L"Minimized window";
    }

    return title;
}

HICON CopyWindowIcon(HWND hwnd, bool* ownsIcon) {
    if (ownsIcon) {
        *ownsIcon = false;
    }

    const WPARAM iconTypes[] = {ICON_SMALL2, ICON_SMALL, ICON_BIG};

    for (WPARAM iconType : iconTypes) {
        DWORD_PTR result = 0;

        if (SendMessageTimeoutW(hwnd, WM_GETICON, iconType, 0,
                                SMTO_ABORTIFHUNG, 50, &result) &&
            result) {
            HICON copiedIcon = CopyIcon(reinterpret_cast<HICON>(result));
            if (copiedIcon) {
                if (ownsIcon) {
                    *ownsIcon = true;
                }
                return copiedIcon;
            }
        }
    }

    HICON classIcon =
        reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
    if (!classIcon) {
        classIcon =
            reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    }

    if (classIcon) {
        HICON copiedIcon = CopyIcon(classIcon);
        if (copiedIcon) {
            if (ownsIcon) {
                *ownsIcon = true;
            }
            return copiedIcon;
        }
    }

    HICON fallback = LoadIconW(nullptr, IDI_APPLICATION);
    if (fallback) {
        HICON copiedIcon = CopyIcon(fallback);
        if (copiedIcon) {
            if (ownsIcon) {
                *ownsIcon = true;
            }
            return copiedIcon;
        }
    }

    return fallback;
}

bool IsExcludedWindow(HWND hwnd) {
    if (!hwnd || hwnd == g_controllerWindow || hwnd == GetDesktopWindow()) {
        return true;
    }

    wchar_t className[128] = {};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));

    return wcscmp(className, L"Shell_TrayWnd") == 0 ||
           wcscmp(className, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(className, L"Progman") == 0 ||
           wcscmp(className, L"WorkerW") == 0;
}

bool HasMinimizeFrame(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);

    if ((style & WS_CHILD) || (exStyle & WS_EX_NOACTIVATE)) {
        return false;
    }

    return (style & WS_MINIMIZEBOX) != 0 &&
           (style & WS_CAPTION) == WS_CAPTION;
}

bool IsCustomRuleWindowEligible(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);

    if ((style & WS_CHILD) ||
        (exStyle & (WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW))) {
        return false;
    }

    // Custom rules are intended for primary top-level application windows,
    // not owned dialogs, popouts or notification surfaces.
    return GetWindow(hwnd, GW_OWNER) == nullptr;
}

std::wstring GetProcessImagePath(DWORD processId) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }

    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD length = static_cast<DWORD>(path.size());
        if (QueryFullProcessImageNameW(process, 0, path.data(), &length)) {
            path.resize(length);
            break;
        }
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || path.size() >= 32768) {
            path.clear();
            break;
        }
        path.resize(std::min<size_t>(path.size() * 2, 32768));
    }
    CloseHandle(process);
    return path;
}

bool ResolveCachedWindowIdentity(HWND hwnd, CachedWindowIdentity* identity) {
    if (!identity) {
        return false;
    }

    DWORD processId = GetWindowProcessId(hwnd);
    if (!processId) {
        return false;
    }

    ULONGLONG now = GetTickCount64();

    for (auto it = g_windowIdentityCache.begin();
         it != g_windowIdentityCache.end();) {
        if (it->hwnd != hwnd) {
            ++it;
            continue;
        }

        if (it->processId == processId && IsWindow(hwnd)) {
            it->lastUsedTick = now;
            *identity = *it;
            return true;
        }

        it = g_windowIdentityCache.erase(it);
    }

    wchar_t className[128] = {};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }

    std::wstring imagePath = GetProcessImagePath(processId);
    if (imagePath.empty()) {
        return false;
    }

    CachedWindowIdentity entry;
    entry.hwnd = hwnd;
    entry.processId = processId;
    entry.executable = imagePath.substr(imagePath.find_last_of(L'\\') + 1);
    entry.windowClass = className;
    entry.lastUsedTick = now;

    g_windowIdentityCache.push_back(entry);
    *identity = std::move(entry);
    return true;
}

bool ResolveWindowIdentity(HWND hwnd, CachedWindowIdentity* identity) {
    if (!identity || !IsCustomRuleWindowEligible(hwnd)) {
        return false;
    }

    return ResolveCachedWindowIdentity(hwnd, identity);
}

void PruneWindowIdentityCache() {
    constexpr ULONGLONG kUnusedLifetimeMs = 10 * 60 * 1000;
    ULONGLONG now = GetTickCount64();

    g_windowIdentityCache.erase(
        std::remove_if(
            g_windowIdentityCache.begin(),
            g_windowIdentityCache.end(),
            [now](const CachedWindowIdentity& entry) {
                if (!IsWindow(entry.hwnd) ||
                    GetWindowProcessId(entry.hwnd) != entry.processId) {
                    return true;
                }

                return now - entry.lastUsedTick > kUnusedLifetimeMs;
            }),
        g_windowIdentityCache.end());
}

bool AreCustomRulesEnabled() {
    AcquireSRWLockShared(&g_detectionLock);
    bool enabled = g_enableCustomTitleBarRules;
    ReleaseSRWLockShared(&g_detectionLock);
    return enabled;
}

bool ParseCustomRule(const std::wstring& text, CustomTitleBarRule* rule) {
    std::vector<std::wstring> parts;
    size_t start = 0;

    while (true) {
        size_t separator = text.find(L'|', start);
        parts.push_back(text.substr(start, separator - start));
        if (separator == std::wstring::npos) {
            break;
        }
        start = separator + 1;
    }

    if (parts.size() != 5 || parts[0].empty() || parts[1].empty()) {
        return false;
    }

    wchar_t* end = nullptr;
    long height = wcstol(parts[2].c_str(), &end, 10);
    if (*end) {
        return false;
    }

    end = nullptr;
    long minRight = wcstol(parts[3].c_str(), &end, 10);
    if (*end) {
        return false;
    }

    end = nullptr;
    long maxRight = wcstol(parts[4].c_str(), &end, 10);
    if (*end) {
        return false;
    }

    if (height <= 0 || minRight < 0 || maxRight <= minRight ||
        height > 256 || maxRight > 1024) {
        return false;
    }

    rule->executable = parts[0];
    rule->windowClass = parts[1];
    rule->heightDip = static_cast<int>(height);
    rule->minRightDip = static_cast<int>(minRight);
    rule->maxRightDip = static_cast<int>(maxRight);
    return true;
}

void LoadSettings() {
    bool enableCustomTitleBarRules =
        Wh_GetIntSetting(L"enableCustomTitleBarRules") != 0;
    g_showIconsInNotificationArea =
        Wh_GetIntSetting(L"showIconsInNotificationArea") != 0;

    std::vector<CustomTitleBarRule> customTitleBarRules;
    std::vector<std::wstring> excludedProcesses;
    int maxCustomRuleHeightDip = 0;
    int maxCustomRuleRightDip = 0;

    for (int i = 0;; i++) {
        PCWSTR setting = Wh_GetStringSetting(L"customTitleBarRules[%d]", i);

        if (!*setting) {
            Wh_FreeStringSetting(setting);
            break;
        }

        CustomTitleBarRule rule;
        if (ParseCustomRule(setting, &rule)) {
            maxCustomRuleHeightDip =
                std::max(maxCustomRuleHeightDip, rule.heightDip);
            maxCustomRuleRightDip =
                std::max(maxCustomRuleRightDip, rule.maxRightDip);
            customTitleBarRules.push_back(std::move(rule));
        } else {
            Wh_Log(L"Ignoring invalid custom title bar rule: %s", setting);
        }

        Wh_FreeStringSetting(setting);
    }

    for (int i = 0;; i++) {
        PCWSTR setting = Wh_GetStringSetting(L"excludedProcesses[%d]", i);

        if (!*setting) {
            Wh_FreeStringSetting(setting);
            break;
        }

        std::wstring name = setting;
        size_t first = name.find_first_not_of(L" \t\"");
        size_t last = name.find_last_not_of(L" \t\"");

        if (first != std::wstring::npos) {
            excludedProcesses.push_back(name.substr(first, last - first + 1));
        }

        Wh_FreeStringSetting(setting);
    }

    AcquireSRWLockExclusive(&g_detectionLock);
    g_enableCustomTitleBarRules = enableCustomTitleBarRules;
    g_maxCustomRuleHeightDip = maxCustomRuleHeightDip;
    g_maxCustomRuleRightDip = maxCustomRuleRightDip;
    g_customTitleBarRules = std::move(customTitleBarRules);
    g_excludedProcesses = std::move(excludedProcesses);
    ReleaseSRWLockExclusive(&g_detectionLock);

    AcquireSRWLockExclusive(&g_probeLock);
    g_detectionVerdict = {};
    ReleaseSRWLockExclusive(&g_probeLock);
}

bool FindCustomRule(HWND hwnd, CustomTitleBarRule* matchedRule) {
    if (!matchedRule || !IsCustomRuleWindowEligible(hwnd)) {
        return false;
    }

    CachedWindowIdentity identity;
    if (!ResolveWindowIdentity(hwnd, &identity)) {
        return false;
    }

    AcquireSRWLockShared(&g_detectionLock);

    if (!g_enableCustomTitleBarRules) {
        ReleaseSRWLockShared(&g_detectionLock);
        return false;
    }

    for (const auto& rule : g_customTitleBarRules) {
        if (_wcsicmp(identity.executable.c_str(), rule.executable.c_str()) != 0) {
            continue;
        }

        if (rule.windowClass != L"*" &&
            _wcsicmp(identity.windowClass.c_str(),
                     rule.windowClass.c_str()) != 0) {
            continue;
        }

        *matchedRule = rule;
        ReleaseSRWLockShared(&g_detectionLock);
        return true;
    }

    ReleaseSRWLockShared(&g_detectionLock);
    return false;
}

bool GetCustomRuleRect(HWND hwnd,
                       const CustomTitleBarRule& rule,
                       RECT* minimizeRect) {
    if (!minimizeRect) {
        return false;
    }

    RECT windowRect = {};
    if (!GetWindowRect(hwnd, &windowRect)) {
        return false;
    }

    UINT dpi = GetMonitorDpiSafe(hwnd);
    int height = MulDiv(rule.heightDip, dpi, 96);
    int minRight = MulDiv(rule.minRightDip, dpi, 96);
    int maxRight = MulDiv(rule.maxRightDip, dpi, 96);

    minimizeRect->left = windowRect.right - maxRight;
    minimizeRect->top = windowRect.top;
    minimizeRect->right = windowRect.right - minRight + 1;
    minimizeRect->bottom = windowRect.top + height;

    return minimizeRect->right > minimizeRect->left &&
           minimizeRect->bottom > minimizeRect->top;
}

bool GetGenericCustomMinimizeRect(HWND hwnd, RECT* minimizeRect) {
    if (!minimizeRect || !IsCustomRuleWindowEligible(hwnd)) {
        return false;
    }

    RECT windowRect = {};
    if (!GetWindowRect(hwnd, &windowRect)) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    UINT dpi = GetMonitorDpiSafe(hwnd);

    int buttonWidth = std::max(
        GetSystemMetricsForDpi(SM_CXSIZE, dpi),
        MulDiv(GENERIC_CUSTOM_BUTTON_WIDTH_DIP, dpi, 96));
    int buttonHeight = GetSystemMetricsForDpi(SM_CYSIZE, dpi);
    int frameWidth = GetSystemMetricsForDpi(SM_CXSIZEFRAME, dpi);
    int frameHeight = GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi);
    int paddedBorder = GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);

    int titleBarHeight = std::max(
        buttonHeight + frameHeight + paddedBorder,
        MulDiv(GENERIC_CUSTOM_TITLE_HEIGHT_DIP, dpi, 96));

    bool rightToLeft = (exStyle & WS_EX_LAYOUTRTL) != 0;

    if (!rightToLeft) {
        int rightEdge = windowRect.right - frameWidth;
        minimizeRect->left = rightEdge - buttonWidth * 3;
        minimizeRect->right = rightEdge - buttonWidth * 2;
    } else {
        int leftEdge = windowRect.left + frameWidth;
        minimizeRect->left = leftEdge + buttonWidth * 2;
        minimizeRect->right = leftEdge + buttonWidth * 3;
    }

    minimizeRect->top = windowRect.top;
    minimizeRect->bottom = windowRect.top + titleBarHeight;

    return minimizeRect->right > minimizeRect->left &&
           minimizeRect->bottom > minimizeRect->top;
}

bool GetNativeMinimizeRect(HWND hwnd, RECT* minimizeRect) {
    if (!minimizeRect || !HasMinimizeFrame(hwnd)) {
        return false;
    }

    TITLEBARINFOEX titleBarInfo = {};
    titleBarInfo.cbSize = sizeof(titleBarInfo);

    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(
            hwnd, WM_GETTITLEBARINFOEX, 0,
            reinterpret_cast<LPARAM>(&titleBarInfo), SMTO_ABORTIFHUNG,
            HIT_TEST_TIMEOUT_MS, &result)) {
        return false;
    }

    // TITLEBARINFOEX index 2 is the minimize button. The rectangles are
    // returned in screen coordinates, which matches the LL-hook points.
    RECT rect = titleBarInfo.rgrect[2];
    if (rect.right <= rect.left || rect.bottom <= rect.top) {
        return false;
    }

    *minimizeRect = rect;
    return true;
}

// Cheap pre-filter. It only decides whether a click is near enough to a
// caption-button area to justify further inspection. It never triggers hiding.
bool IsPotentialCaptionClick(HWND hwnd, POINT screenPoint) {
    RECT windowRect = {};
    if (!GetWindowRect(hwnd, &windowRect)) {
        return false;
    }

    UINT dpi = GetMonitorDpiSafe(hwnd);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);

    int frameWidth = GetSystemMetricsForDpi(SM_CXSIZEFRAME, dpi);
    int frameHeight = GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi);
    int paddedBorder = GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
    int buttonWidth = GetSystemMetricsForDpi(SM_CXSIZE, dpi);

    // Be deliberately generous here. WM_NCHITTEST is the authority for native
    // caption buttons, so this band should avoid false negatives on maximized
    // and DWM-drawn windows rather than try to model the button exactly.
    int nativeHeight =
        GetSystemMetricsForDpi(SM_CYCAPTION, dpi) +
        2 * (frameHeight + paddedBorder);
    int nativeWidth = buttonWidth * 5 + 2 * frameWidth;

    bool customEnabled = false;
    int customHeight = 0;
    int customWidth = 0;

    AcquireSRWLockShared(&g_detectionLock);
    customEnabled = g_enableCustomTitleBarRules;
    if (customEnabled) {
        int customHeightDip = std::max(
            g_maxCustomRuleHeightDip, GENERIC_CUSTOM_TITLE_HEIGHT_DIP);
        int genericRightDip = GENERIC_CUSTOM_BUTTON_WIDTH_DIP * 3;
        int customRightDip = std::max(g_maxCustomRuleRightDip, genericRightDip);

        customHeight = MulDiv(customHeightDip, dpi, 96);
        customWidth = MulDiv(customRightDip, dpi, 96) + frameWidth;
    }
    ReleaseSRWLockShared(&g_detectionLock);

    bool rightToLeft = (exStyle & WS_EX_LAYOUTRTL) != 0;

    bool inNativeVerticalBand =
        screenPoint.y >= windowRect.top &&
        screenPoint.y < windowRect.top + nativeHeight;

    bool inNativeHorizontalBand = rightToLeft
        ? (screenPoint.x >= windowRect.left &&
           screenPoint.x < windowRect.left + nativeWidth)
        : (screenPoint.x >= windowRect.right - nativeWidth &&
           screenPoint.x < windowRect.right);

    if (inNativeVerticalBand && inNativeHorizontalBand) {
        return true;
    }

    // Custom rules are always expressed as offsets from the top-right corner,
    // independent of the window's RTL layout.
    if (customEnabled &&
        screenPoint.y >= windowRect.top &&
        screenPoint.y < windowRect.top + customHeight &&
        screenPoint.x >= windowRect.right - customWidth &&
        screenPoint.x < windowRect.right) {
        return true;
    }

    return false;
}

bool IsProcessExcluded(HWND hwnd) {
    AcquireSRWLockShared(&g_detectionLock);
    bool hasExclusions = !g_excludedProcesses.empty();
    ReleaseSRWLockShared(&g_detectionLock);

    if (!hasExclusions) {
        return false;
    }

    // if process cant be identified (e.g. elevated), dont exclude it
    CachedWindowIdentity identity;
    if (!ResolveCachedWindowIdentity(hwnd, &identity)) {
        return false;
    }

    bool excluded = false;

    AcquireSRWLockShared(&g_detectionLock);
    for (const auto& name : g_excludedProcesses) {
        if (_wcsicmp(identity.executable.c_str(), name.c_str()) == 0) {
            excluded = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_detectionLock);

    return excluded;
}

HWND FindPotentialCaptionWindow(POINT screenPoint) {
    HWND hwnd = WindowFromPoint(screenPoint);
    if (!hwnd) {
        return nullptr;
    }

    hwnd = GetAncestor(hwnd, GA_ROOT);
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd) ||
        IsExcludedWindow(hwnd)) {
        return nullptr;
    }

    if (!IsPotentialCaptionClick(hwnd, screenPoint)) {
        return nullptr;
    }

    if (IsProcessExcluded(hwnd)) {
        return nullptr;
    }

    return hwnd;
}

bool ProbeMinimizeButton(HWND hwnd,
                         DWORD processId,
                         POINT screenPoint,
                         RECT* minimizeRect) {
    if (!minimizeRect || !IsWindow(hwnd) ||
        GetWindowProcessId(hwnd) != processId || !IsWindowVisible(hwnd) ||
        IsExcludedWindow(hwnd) ||
        !IsPotentialCaptionClick(hwnd, screenPoint)) {
        return false;
    }

    *minimizeRect = {};

    bool compatibilityDetectionEnabled = AreCustomRulesEnabled();

    // Explicit rules take priority when the current point is actually inside
    // their configured rectangle. A stale or inaccurate rule does not prevent
    // the generic fallback below from being tried.
    if (compatibilityDetectionEnabled) {
        CustomTitleBarRule rule;
        RECT customRect = {};
        if (FindCustomRule(hwnd, &rule) &&
            GetCustomRuleRect(hwnd, rule, &customRect) &&
            PtInRect(&customRect, screenPoint)) {
            *minimizeRect = customRect;
            return true;
        }
    }

    // Native hit testing remains the preferred path. TITLEBARINFOEX is used
    // only to widen the cached clickable rectangle after the window confirms
    // that the probe point is HTMINBUTTON.
    if (HasMinimizeFrame(hwnd)) {
        LPARAM pointParam = MAKELPARAM(static_cast<SHORT>(screenPoint.x),
                                       static_cast<SHORT>(screenPoint.y));
        DWORD_PTR hitTestResult = HTNOWHERE;

        if (SendMessageTimeoutW(hwnd, WM_NCHITTEST, 0, pointParam,
                                SMTO_ABORTIFHUNG, HIT_TEST_TIMEOUT_MS,
                                &hitTestResult) &&
            static_cast<LRESULT>(hitTestResult) == HTMINBUTTON) {
            RECT nativeRect = {};
            if (GetNativeMinimizeRect(hwnd, &nativeRect) &&
                PtInRect(&nativeRect, screenPoint)) {
                *minimizeRect = nativeRect;
                return true;
            }

            // Some windows report HTMINBUTTON correctly but don't expose a
            // useful TITLEBARINFOEX rectangle. Fall back to the conventional
            // caption geometry for the cached click region.
            RECT genericRect = {};
            if (GetGenericCustomMinimizeRect(hwnd, &genericRect) &&
                PtInRect(&genericRect, screenPoint)) {
                *minimizeRect = genericRect;
                return true;
            }
        }
    }

    // Compatibility fallback for Chromium/Electron and other custom-framed
    // applications which report the visual caption buttons as client area.
    // This is intentionally configurable and enabled by default to preserve
    // broad RBTray-style behavior.
    if (compatibilityDetectionEnabled) {
        RECT genericRect = {};
        if (GetGenericCustomMinimizeRect(hwnd, &genericRect) &&
            PtInRect(&genericRect, screenPoint)) {
            *minimizeRect = genericRect;
            return true;
        }
    }

    return false;
}

bool IsPointNear(POINT a, POINT b, int tolerance) {
    LONG deltaX = a.x - b.x;
    LONG deltaY = a.y - b.y;

    return deltaX >= -tolerance && deltaX <= tolerance &&
           deltaY >= -tolerance && deltaY <= tolerance;
}

void QueueDetectionProbe(POINT point) {
    if (!g_controllerWindow) {
        return;
    }

    AcquireSRWLockExclusive(&g_probeLock);
    g_pendingProbe.point = point;
    g_pendingProbe.serial = g_nextProbeSerial++;
    ReleaseSRWLockExclusive(&g_probeLock);

    bool expected = false;
    if (g_probeMessagePending.compare_exchange_strong(expected, true)) {
        if (!PostMessageW(g_controllerWindow, WM_PROBE_POINT, 0, 0)) {
            g_probeMessagePending.store(false);
        }
    }
}

void InvalidateDetectionVerdict() {
    AcquireSRWLockExclusive(&g_probeLock);
    g_detectionVerdict = {};
    ReleaseSRWLockExclusive(&g_probeLock);
}

void HandleDetectionProbe() {
    ProbeRequest request;

    AcquireSRWLockShared(&g_probeLock);
    request = g_pendingProbe;
    ReleaseSRWLockShared(&g_probeLock);

    if (!request.serial) {
        g_probeMessagePending.store(false);
        return;
    }

    HWND hwnd = FindPotentialCaptionWindow(request.point);
    if (!hwnd) {
        g_lastProbeWindow = nullptr;
        InvalidateDetectionVerdict();
    } else {
        UINT dpi = GetMonitorDpiSafe(hwnd);
        int moveThreshold = MulDiv(PROBE_MOVE_THRESHOLD_DIP, dpi, 96);
        ULONGLONG now = GetTickCount64();

        bool shouldProbe =
            hwnd != g_lastProbeWindow ||
            !IsPointNear(request.point, g_lastProbePoint, moveThreshold) ||
            now - g_lastProbePostTick >= 100;

        if (shouldProbe) {
            g_lastProbeWindow = hwnd;
            g_lastProbePoint = request.point;
            g_lastProbePostTick = now;

            DWORD processId = GetWindowProcessId(hwnd);
            RECT minimizeRect = {};
            RECT windowRect = {};
            bool haveWindowRect = GetWindowRect(hwnd, &windowRect) != FALSE;
            bool hasMinimizeTarget =
                processId &&
                ProbeMinimizeButton(hwnd, processId, request.point,
                                    &minimizeRect);

            DetectionVerdict verdict;
            verdict.hwnd = hwnd;
            verdict.processId = processId;
            verdict.windowRect = windowRect;
            verdict.minimizeRect = minimizeRect;
            verdict.completedTick = GetTickCount64();
            verdict.valid =
                haveWindowRect && hasMinimizeTarget &&
                minimizeRect.right > minimizeRect.left &&
                minimizeRect.bottom > minimizeRect.top;

            AcquireSRWLockExclusive(&g_probeLock);
            g_detectionVerdict = verdict;
            ReleaseSRWLockExclusive(&g_probeLock);
        }
    }

    g_probeMessagePending.store(false);

    ULONGLONG latestSerial;
    AcquireSRWLockShared(&g_probeLock);
    latestSerial = g_pendingProbe.serial;
    ReleaseSRWLockShared(&g_probeLock);

    if (latestSerial != request.serial) {
        bool expected = false;
        if (g_probeMessagePending.compare_exchange_strong(expected, true)) {
            if (!PostMessageW(g_controllerWindow, WM_PROBE_POINT, 0, 0)) {
                g_probeMessagePending.store(false);
            }
        }
    }
}

bool GetCachedMinimizeVerdict(POINT point,
                              HWND* hwnd,
                              DWORD* processId,
                              RECT* minimizeRect) {
    if (!hwnd || !processId || !minimizeRect) {
        return false;
    }

    DetectionVerdict verdict;

    AcquireSRWLockShared(&g_probeLock);
    verdict = g_detectionVerdict;
    ReleaseSRWLockShared(&g_probeLock);

    if (!verdict.valid ||
        GetTickCount64() - verdict.completedTick >
            DETECTION_VERDICT_MAX_AGE_MS ||
        !PtInRect(&verdict.windowRect, point) ||
        !PtInRect(&verdict.minimizeRect, point)) {
        return false;
    }

    *hwnd = verdict.hwnd;
    *processId = verdict.processId;
    *minimizeRect = verdict.minimizeRect;
    return true;
}

bool IsRightClickReleaseValid(POINT downPoint,
                              POINT upPoint,
                              const RECT& minimizeRect) {
    if (!PtInRect(&minimizeRect, upPoint)) {
        return false;
    }

    // Keep the gesture a click rather than a drag without doing any DPI or
    // window queries on the low-level input path. The button rectangle itself
    // already scales with the target monitor.
    int tolerance = std::max(8L, (minimizeRect.bottom - minimizeRect.top) / 2);
    LONG deltaX = upPoint.x - downPoint.x;
    LONG deltaY = upPoint.y - downPoint.y;

    return deltaX >= -tolerance && deltaX <= tolerance &&
           deltaY >= -tolerance && deltaY <= tolerance;
}

TrayItem* FindTrayItemByGuid(const GUID& guid) {
    for (auto& item : g_trayItems) {
        if (IsEqualGUID(item.guid, guid)) {
            return &item;
        }
    }
    return nullptr;
}

std::wstring NormalizeTrayPath(const std::wstring& imagePath) {
    if (imagePath.empty()) {
        return {};
    }
    int chars = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                              imagePath.c_str(), -1, nullptr, 0, nullptr, nullptr, 0);
    std::wstring path(chars, L'\0');
    if (!chars || !LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
            imagePath.c_str(), -1, path.data(), chars, nullptr, nullptr, 0)) {
        return {};
    }
    path.pop_back(); // Remove the terminator included by LCMapStringEx.
    return path;
}

bool SelectTrayGuid(const std::wstring& imagePath, UINT& slot, GUID& guid) {
    std::wstring path = NormalizeTrayPath(imagePath);
    // This encoding is part of the persisted identity. Never include a PID,
    // title or HWND. Slot zero is the usual, single-window case.
    for (; !path.empty(); ++slot) {
        std::wstring name = L"Windhawk.MinimizeToTray/v1:" +
                            std::to_wstring(slot) + L":" + path;
        UCHAR digest[32];
        if (!BCRYPT_SUCCESS(BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0,
                reinterpret_cast<PUCHAR>(name.data()),
                static_cast<ULONG>(name.size() * sizeof(wchar_t)), digest,
                sizeof(digest)))) {
            break;
        }
        GUID candidate;
        std::memcpy(&candidate, digest, sizeof(candidate));
        candidate.Data3 = (candidate.Data3 & 0x0fff) | 0x8000;  // UUIDv8
        candidate.Data4[0] = (candidate.Data4[0] & 0x3f) | 0x80;
        if (!FindTrayItemByGuid(candidate)) {
            guid = candidate;
            return true;
        }
    }
    // Unknown executable: keep the window restorable, but never borrow
    // another application's saved placement.
    return SUCCEEDED(CoCreateGuid(&guid));
}

void FillNotificationIconData(const TrayItem& item, NOTIFYICONDATAW* nid) {
    *nid = {};
    nid->cbSize = sizeof(*nid);
    nid->hWnd = g_controllerWindow;
    nid->uID = item.id;
    nid->guidItem = item.guid;
    nid->uFlags = NIF_GUID | NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid->uCallbackMessage = WM_TRAY_ICON;
    nid->hIcon = item.icon;
    wcsncpy_s(nid->szTip, ARRAYSIZE(nid->szTip), item.title.c_str(), _TRUNCATE);
}

std::wstring GetHostPath() {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD length = GetModuleFileNameW(nullptr, path.data(), path.size());
        if (length < path.size()) {
            path.resize(length);
            return path;
        }
        path.resize(path.size() * 2);
    }
}

std::wstring ReadRegistryPath(HKEY key, PCWSTR subKey, PCWSTR name,
                              DWORD flags = RRF_RT_REG_SZ) {
    DWORD bytes = 0;
    if (RegGetValueW(key, subKey, name, flags, nullptr, nullptr, &bytes) !=
            ERROR_SUCCESS || !bytes || bytes > 32768 * sizeof(wchar_t) ||
        bytes % sizeof(wchar_t) != 0) {
        return {};
    }
    std::wstring path(bytes / sizeof(wchar_t), L'\0');
    if (RegGetValueW(key, subKey, name, flags, nullptr, path.data(), &bytes) !=
        ERROR_SUCCESS) {
        return {};
    }
    if (bytes < sizeof(wchar_t) || bytes % sizeof(wchar_t) != 0 ||
        path.find(L'\0') != bytes / sizeof(wchar_t) - 1) {
        return {}; // Reject a truncated or multi-string "path".
    }
    path.resize(bytes / sizeof(wchar_t) - 1);
    return path;
}

bool MatchesHostPath(std::wstring path, const std::wstring& host) {
    if (path.empty() || host.empty()) {
        return false;
    }
    if (path.front() == L'{') {
        // Explorer can replace a directory prefix (e.g. Program Files) with
        // its known-folder ID. Never fall back to matching only the filename.
        if (path.size() <= 39 || path[37] != L'}' || path[38] != L'\\') {
            return false;
        }
        GUID id;
        if (FAILED(IIDFromString(path.substr(0, 38).c_str(), &id))) {
            return false;
        }
        PWSTR folder = nullptr;
        std::wstring prefix;
        if (SUCCEEDED(SHGetKnownFolderPath(id, KF_FLAG_DONT_VERIFY, nullptr,
                                           &folder))) {
            prefix = folder;
        } else if (IsEqualGUID(id, FOLDERID_ProgramFilesX64)) {
            // SHGetKnownFolderPath doesn't expose ProgramFilesX64 to WOW64
            // callers, but 64-bit Explorer can still use it in the tray key.
            prefix = ReadRegistryPath(HKEY_LOCAL_MACHINE,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion", L"ProgramFilesDir",
                RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY);
        }
        CoTaskMemFree(folder);
        if (prefix.empty()) {
            return false;
        }
        path.replace(0, 38, prefix);
    }
    return CompareStringOrdinal(path.c_str(), -1, host.c_str(), -1, TRUE) ==
           CSTR_EQUAL;
}

LSTATUS ReadDword(HKEY key, PCWSTR name, DWORD* value) {
    DWORD size = sizeof(*value);
    LSTATUS status = RegGetValueW(key, nullptr, name, RRF_RT_REG_DWORD,
                                  nullptr, value, &size);
    return status == ERROR_SUCCESS && size != sizeof(*value)
        ? ERROR_INVALID_DATA : status;
}

template <typename Callback>
void ForEachTrayEntry(Callback visit) {
    HKEY root;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, NOTIFY_ICON_SETTINGS_KEY, 0,
                      KEY_ENUMERATE_SUB_KEYS, &root) != ERROR_SUCCESS) {
        return;
    }
    for (DWORD index = 0;; ++index) {
        wchar_t name[256];
        DWORD length = ARRAYSIZE(name);
        LSTATUS status = RegEnumKeyExW(root, index, name, &length,
                                      nullptr, nullptr, nullptr, nullptr);
        if (status == ERROR_MORE_DATA) {
            continue;
        }
        if (status != ERROR_SUCCESS) {
            break;
        }
        HKEY entry;
        if (RegOpenKeyExW(root, name, 0, KEY_QUERY_VALUE | KEY_SET_VALUE,
                          &entry) == ERROR_SUCCESS) {
            visit(entry, name);
            RegCloseKey(entry);
        }
    }
    RegCloseKey(root);
}

LSTATUS ReadIconGuid(HKEY entry, GUID* guid) {
    wchar_t text[39] = {};
    DWORD size = sizeof(text);
    LSTATUS status = RegGetValueW(entry, nullptr, L"IconGuid", RRF_RT_REG_SZ,
                                  nullptr, text, &size);
    if (status != ERROR_SUCCESS) {
        return status;
    }
    return size == sizeof(text) && text[0] == L'{' && text[37] == L'}' &&
           SUCCEEDED(IIDFromString(text, guid)) ? ERROR_SUCCESS : ERROR_INVALID_DATA;
}

LSTATUS ReadRevision(HKEY key, FILETIME* revision) {
    return RegQueryInfoKeyW(key, nullptr, nullptr, nullptr, nullptr, nullptr,
                            nullptr, nullptr, nullptr, nullptr, nullptr, revision);
}

LSTATUS UndoPromotion(HKEY entry, const PromotionReceipt& receipt) {
    GUID icon;
    DWORD value;
    FILETIME revision;
    LSTATUS status = ReadIconGuid(entry, &icon);
    if (status != ERROR_SUCCESS) {
        return status;
    }
    if (!IsEqualGUID(icon, receipt.guid)) {
        return ERROR_SUCCESS; // Different icon now owns this key.
    }
    status = ReadDword(entry, L"IsPromoted", &value);
    if (status == ERROR_SUCCESS && value == 1) {
        status = ReadRevision(entry, &revision);
        if (status == ERROR_SUCCESS && CompareFileTime(&revision, &receipt.revision) == 0) {
            status = RegDeleteValueW(entry, L"IsPromoted");
        }
    }
    return status;
}

bool SealPromotion(const PendingPromotion& p) {
    // Sample the *registry* clock on a different key. Two writes can share a
    // timestamp, so a revision alone is not proof until that tick has passed.
    FILETIME watermark;
    // Must differ from the empty reservation: Windows can elide an identical
    // write without updating the key's last-write time.
    constexpr BYTE sampling = 1;
    if (RegSetKeyValueW(p.ledger, nullptr, p.name.c_str(), REG_NONE,
                        &sampling, sizeof(sampling)) != ERROR_SUCCESS ||
        ReadRevision(p.ledger, &watermark) != ERROR_SUCCESS ||
        CompareFileTime(&watermark, &p.receipt.revision) <= 0 ||
        WaitForSingleObject(p.changed, 0) != WAIT_TIMEOUT) {
        return false;
    }
    return RegSetKeyValueW(p.ledger, nullptr, p.name.c_str(), REG_BINARY,
                           &p.receipt, sizeof(p.receipt)) == ERROR_SUCCESS;
}

// The watch covers the first registry tick; the sealed revision covers later
// changes, including while the tool is stopped. No idle polling or permanent
// per-icon handles. A crash before sealing cannot authorize a future deletion.
void FinishPendingPromotions(bool undo) {
    for (auto& p : g_pendingPromotions) {
        if (undo || !SealPromotion(p)) {
            // A signaled watch may mean a manual 1 -> 0 -> 1. Never undo it.
            if (WaitForSingleObject(p.changed, 0) == WAIT_TIMEOUT) {
                UndoPromotion(p.entry, p.receipt);
            }
            RegDeleteValueW(p.ledger, p.name.c_str());
        }
    }
    g_pendingPromotions.clear();
}

void RemoveOwnedPromotions() {
    FinishPendingPromotions(true);
    HKEY ledger;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, PROMOTION_RECEIPTS, 0,
                      KEY_QUERY_VALUE | KEY_SET_VALUE, &ledger) != ERROR_SUCCESS) {
        return;
    }
    // Enumerate our receipts, including ones whose icon was restored or whose
    // Explorer key no longer exists. Older UID/GUID-only markers don't prove
    // the current pin is ours, so they cannot authorize a deletion.
    for (DWORD i = 0;;) {
        wchar_t name[256];
        DWORD chars = ARRAYSIZE(name), type = 0, bytes = sizeof(PromotionReceipt);
        PromotionReceipt receipt{};
        LSTATUS status = RegEnumValueW(ledger, i, name, &chars, nullptr, &type,
                                       reinterpret_cast<BYTE*>(&receipt), &bytes);
        if (status == ERROR_MORE_DATA) {
            ++i;
            continue;
        }
        if (status != ERROR_SUCCESS) {
            break;
        }
        if (type == REG_BINARY && bytes == sizeof(receipt) && chars &&
            !wcschr(name, L'\\')) {
            std::wstring path = std::wstring(NOTIFY_ICON_SETTINGS_KEY) + L"\\" + name;
            HKEY entry;
            status = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0,
                                   KEY_QUERY_VALUE | KEY_SET_VALUE, &entry);
            if (status == ERROR_SUCCESS) {
                status = UndoPromotion(entry, receipt);
                RegCloseKey(entry);
            }
        }
        if ((status == ERROR_SUCCESS || status == ERROR_FILE_NOT_FOUND ||
             status == ERROR_PATH_NOT_FOUND || status == ERROR_KEY_DELETED ||
             status == ERROR_UNSUPPORTED_TYPE || status == ERROR_INVALID_DATA) &&
            RegDeleteValueW(ledger, name) == ERROR_SUCCESS) {
            continue; // Deleting the value shifts the next one into this index.
        }
        ++i; // Keep a receipt after an access error for the next cleanup.
    }
    RegCloseKey(ledger);
}

void TryApplyNotificationAreaVisibility(HKEY entry, PCWSTR name, TrayItem& item) {
    LSTATUS status = RegQueryValueExW(entry, L"IsPromoted", nullptr, nullptr, nullptr, nullptr);
    if (status == ERROR_SUCCESS) {
        item.placementAttemptsLeft = 0; // Existing preference (of any type) wins.
        return;
    }
    if (status != ERROR_FILE_NOT_FOUND) {
        return; // On failure keep the remaining, bounded retries.
    }
    PendingPromotion p(name, item.guid);
    if (RegOpenKeyExW(entry, nullptr, 0, KEY_QUERY_VALUE | KEY_SET_VALUE | KEY_NOTIFY,
                      &p.entry) != ERROR_SUCCESS) {
        return;
    }
    if (RegCreateKeyExW(HKEY_CURRENT_USER, PROMOTION_RECEIPTS, 0, nullptr, 0,
                        KEY_SET_VALUE | KEY_QUERY_VALUE, nullptr, &p.ledger,
                        nullptr) != ERROR_SUCCESS) {
        return;
    }
    p.changed = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    // Reserve the receipt before the write. An incomplete receipt can never
    // authorize cleanup, including if the tool dies between these operations.
    if (!p.changed ||
        RegSetKeyValueW(p.ledger, nullptr, name, REG_NONE, nullptr, 0) != ERROR_SUCCESS) {
        return;
    }
    const DWORD promoted = 1;
    status = RegQueryValueExW(entry, L"IsPromoted", nullptr, nullptr, nullptr, nullptr);
    if (status != ERROR_FILE_NOT_FOUND ||
        RegSetKeyValueW(entry, nullptr, L"IsPromoted", REG_DWORD, &promoted,
                        sizeof(promoted)) != ERROR_SUCCESS) {
        RegDeleteValueW(p.ledger, name);
        return;
    }
    if (RegNotifyChangeKeyValue(p.entry, FALSE, REG_NOTIFY_CHANGE_LAST_SET,
                                p.changed, TRUE) != ERROR_SUCCESS ||
        ReadRevision(entry, &p.receipt.revision) != ERROR_SUCCESS) {
        Wh_Log(L"Cannot prove ownership of placement for tray ID %u", item.id);
        return;
    }
    g_pendingPromotions.push_back(std::move(p));
}

void QueueTrayPlacement(TrayItem& item) {
    item.placementAttemptsLeft = 0;
    if (g_showIconsInNotificationArea && item.iconAdded) {
        if (!g_placementTimerRunning) {
            g_placementTimerRunning = SetTimer(g_controllerWindow,
                TIMER_TRAY_PLACEMENT, PLACEMENT_RETRY_MS, nullptr) != 0;
        }
        if (g_placementTimerRunning) {
            item.placementAttemptsLeft = PLACEMENT_ATTEMPTS;
        }
    }
}

void StopPlacementTimer() {
    KillTimer(g_controllerWindow, TIMER_TRAY_PLACEMENT);
    g_placementTimerRunning = false;
}

void ProcessTrayPlacement() {
    if (!g_placementTimerRunning) {
        return;  // A WM_TIMER can already be queued when the timer is killed.
    }
    static const std::wstring host = GetHostPath();
    FinishPendingPromotions(false);
    // One scan per tick, even if Explorer recreated every icon together.
    ForEachTrayEntry([](HKEY entry, PCWSTR name) {
        GUID guid;
        if (ReadIconGuid(entry, &guid) != ERROR_SUCCESS) {
            return;
        }
        TrayItem* item = FindTrayItemByGuid(guid);
        if (item && item->placementAttemptsLeft &&
            MatchesHostPath(ReadRegistryPath(entry, nullptr, L"ExecutablePath"), host)) {
            TryApplyNotificationAreaVisibility(entry, name, *item);
        }
    });
    bool pending = false;
    for (auto& item : g_trayItems) {
        if (item.placementAttemptsLeft) {
            if (--item.placementAttemptsLeft) {
                pending = true;
            } else {
                Wh_Log(L"Placement retry budget exhausted for tray ID %u", item.id);
            }
        }
    }
    if (!pending && g_pendingPromotions.empty()) {
        StopPlacementTimer();
    }
}

bool DeleteRegistration(const NOTIFYICONIDENTIFIER& ident) {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = ident.hWnd;
    nid.uID = ident.uID;
    nid.uFlags = NIF_GUID;
    nid.guidItem = ident.guidItem;
    return Shell_NotifyIconW(NIM_DELETE, &nid) != FALSE;
}

bool AddNotificationIcon(TrayItem& item) {
    if (IsEqualGUID(item.guid, GUID_NULL)) {
        // Store slot + 1 in the existing recovery marker (old markers were 1).
        // This keeps simultaneous windows in their original slots even when
        // EnumWindows visits them in a different order after a tool restart.
        UINT marker = static_cast<UINT>(reinterpret_cast<UINT_PTR>(
            GetPropW(item.hwnd, HIDDEN_WINDOW_PROPERTY)));
        UINT slot = marker ? marker - 1 : 0;
        GUID guid{};
        if (!SelectTrayGuid(GetProcessImagePath(item.processId), slot, guid) ||
            slot == UINT_MAX) {
            return false;
        }
        if (slot + 1 != marker &&
            !SetPropW(item.hwnd, HIDDEN_WINDOW_PROPERTY,
                      reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(slot) + 1))) {
            return false; // No hide, or retry recovery with a fresh slot selection.
        }
        item.guid = guid;
    }

    NOTIFYICONDATAW nid = {};
    FillNotificationIconData(item, &nid);

    auto stale = std::find_if(g_retiredIcons.begin(), g_retiredIcons.end(),
        [&](const auto& ident) { return IsEqualGUID(ident.guidItem, item.guid); });
    if (stale != g_retiredIcons.end()) {
        DeleteRegistration(*stale);
    }
    item.iconAdded = Shell_NotifyIconW(NIM_ADD, &nid) != FALSE;
    if (item.iconAdded) {
        item.registeredOnce = true;
        if (stale != g_retiredIcons.end()) {
            g_retiredIcons.erase(stale);
        }
    }
    QueueTrayPlacement(item);

    return item.iconAdded;
}

bool VerifyNotificationIcon(TrayItem& item) {
    if (!item.registeredOnce) {
        return false;
    }

    NOTIFYICONDATAW nid = {};
    FillNotificationIconData(item, &nid);

    if (Shell_NotifyIconW(NIM_MODIFY, &nid)) {
        item.iconAdded = true;
        return true;
    }

    item.iconAdded = false;
    return false;
}

void DeleteNotificationIcon(TrayItem& item) {
    if (!item.registeredOnce) {
        return;
    }

    NOTIFYICONIDENTIFIER ident{sizeof(ident), g_controllerWindow, item.id, item.guid};
    if (!DeleteRegistration(ident)) {
        g_retiredIcons.push_back(ident);
    }
    item.registeredOnce = false;
    item.iconAdded = false;
}

void RecreateNotificationIcons() {
    for (auto& item : g_trayItems) {
        // A taskbar refresh doesn't necessarily discard the registration.
        // NIM_ADD on a surviving GUID fails even though the icon is usable.
        if (!VerifyNotificationIcon(item)) {
            AddNotificationIcon(item);
        }
    }
}

void AddTrayItem(HWND hwnd, bool hideWindow) {
    if (!IsWindow(hwnd)) {
        return;
    }

    if (TrayItem* existing = FindTrayItemByWindow(hwnd)) {
        if (!VerifyNotificationIcon(*existing)) {
            AddNotificationIcon(*existing);
        }

        if (hideWindow && existing->iconAdded) {
            existing->observedHidden = false;
            ShowWindowAsync(hwnd, SW_HIDE);
        }
        return;
    }

    TrayItem item;
    item.hwnd = hwnd;
    item.processId = GetWindowProcessId(hwnd);
    item.id = TRAY_ID_BASE + g_nextTrayId++;
    item.title = GetWindowTitleSafe(hwnd);
    item.icon = CopyWindowIcon(hwnd, &item.ownsIcon);
    item.observedHidden = !IsWindowVisible(hwnd);

    g_trayItems.push_back(item);
    TrayItem& addedItem = g_trayItems.back();

    if (!AddNotificationIcon(addedItem)) {
        if (hideWindow) {
            // A new hide request is cancelled if there is no restore path.
            if (!IsEqualGUID(addedItem.guid, GUID_NULL) && IsTrayItemWindowValid(addedItem)) {
                RemovePropW(hwnd, HIDDEN_WINDOW_PROPERTY);
            }

            if (addedItem.icon && addedItem.ownsIcon) {
                DestroyIcon(addedItem.icon);
            }

            g_trayItems.pop_back();
            Wh_Log(L"Failed to create tray icon for window %p", hwnd);
        }

        // Recovery keeps the marker and item. The timer and TaskbarCreated
        // handler will continue trying to recreate the icon.
        return;
    }

    if (hideWindow) {
        ShowWindowAsync(hwnd, SW_HIDE);
    }
}

void RemoveTrayItemByIndex(size_t index, bool restoreWindow) {
    if (index >= g_trayItems.size()) {
        return;
    }

    TrayItem item = g_trayItems[index];

    if (IsTrayItemWindowValid(item)) {
        RemovePropW(item.hwnd, HIDDEN_WINDOW_PROPERTY);

        if (restoreWindow) {
            // Cross-process restore must not block the tool's shutdown.
            ShowWindowAsync(item.hwnd, SW_SHOW);
        }
    }

    DeleteNotificationIcon(g_trayItems[index]);

    if (item.icon && item.ownsIcon) {
        DestroyIcon(item.icon);
    }

    g_trayItems.erase(g_trayItems.begin() + index);
}

void RestoreTrayItem(UINT id) {
    for (size_t i = 0; i < g_trayItems.size(); i++) {
        if (g_trayItems[i].id != id) {
            continue;
        }

        HWND hwnd = g_trayItems[i].hwnd;
        DWORD processId = g_trayItems[i].processId;

        RemoveTrayItemByIndex(i, true);

        if (IsWindow(hwnd) && GetWindowProcessId(hwnd) == processId) {
            SetForegroundWindow(hwnd);
        }
        return;
    }
}

void CloseTrayItem(UINT id) {
    TrayItem* item = FindTrayItemById(id);
    if (!item || !IsTrayItemWindowValid(*item)) {
        return;
    }

    PostMessageW(item->hwnd, WM_CLOSE, 0, 0);
}

void RestoreAllWindows() {
    // Post every restore first. Even if Explorer is busy while tray icons are
    // removed, no hidden window is left waiting behind that shell operation.
    for (auto& item : g_trayItems) {
        if (IsTrayItemWindowValid(item)) {
            RemovePropW(item.hwnd, HIDDEN_WINDOW_PROPERTY);
            ShowWindowAsync(item.hwnd, SW_SHOW);
        }
    }

    while (!g_trayItems.empty()) {
        TrayItem item = g_trayItems.back();
        DeleteNotificationIcon(g_trayItems.back());

        if (item.icon && item.ownsIcon) {
            DestroyIcon(item.icon);
        }

        g_trayItems.pop_back();
    }
}

void CleanupTrayItems() {
    PruneWindowIdentityCache();
    std::erase_if(g_retiredIcons, [](const auto& ident) {
        RECT rect;
        return DeleteRegistration(ident) || FAILED(Shell_NotifyIconGetRect(&ident, &rect));
    });

    for (size_t i = g_trayItems.size(); i > 0; i--) {
        size_t index = i - 1;
        TrayItem& item = g_trayItems[index];

        if (!IsTrayItemWindowValid(item)) {
            RemoveTrayItemByIndex(index, false);
            continue;
        }

        bool visible = IsWindowVisible(item.hwnd) != FALSE;

        // ShowWindowAsync only posts the hide request to the target thread.
        // Don't interpret a still-visible window as an external restore until
        // we've observed the window hidden at least once. Otherwise a busy app
        // could process SW_HIDE after we already deleted its icon and recovery
        // marker, leaving it unreachable.
        if (!item.observedHidden) {
            if (!visible) {
                item.observedHidden = true;
            }
        } else if (visible) {
            // Applications such as Steam and Discord can restore themselves
            // using their own tray icon. Remove our now-redundant item.
            RemoveTrayItemByIndex(index, false);
            continue;
        }

        // Verify the shell still knows about every icon. This recovers even if
        // TaskbarCreated was missed or filtered.
        if (!VerifyNotificationIcon(item)) {
            AddNotificationIcon(item);
        }
    }
}

BOOL CALLBACK RecoverWindowProc(HWND hwnd, LPARAM) {
    if (!GetPropW(hwnd, HIDDEN_WINDOW_PROPERTY)) {
        return TRUE;
    }

    if (IsWindowVisible(hwnd)) {
        RemovePropW(hwnd, HIDDEN_WINDOW_PROPERTY);
        return TRUE;
    }

    AddTrayItem(hwnd, false);
    return TRUE;
}

void ShowTrayMenu(UINT id) {
    if (!FindTrayItemById(id)) {
        return;
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }

    AppendMenuW(menu, MF_STRING, MENU_RESTORE, L"Restore");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, MENU_CLOSE, L"Close");

    POINT cursor = {};
    GetCursorPos(&cursor);

    SetForegroundWindow(g_controllerWindow);

    UINT command =
        TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                       cursor.x, cursor.y, 0, g_controllerWindow, nullptr);

    DestroyMenu(menu);
    PostMessageW(g_controllerWindow, WM_NULL, 0, 0);

    switch (command) {
        case MENU_RESTORE:
            RestoreTrayItem(id);
            break;

        case MENU_CLOSE:
            CloseTrayItem(id);
            break;
    }
}

// The low-level hook must stay non-blocking. It only publishes raw pointer
// positions, reads a cached rectangle verdict, and posts lightweight commands.
// All window hit-testing, DPI queries, cross-process messages and process
// identity work happen on the controller thread.
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION) {
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    const auto* mouseInfo = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
    // Added support for Touchpad Relaxed Hand Tracking
    if ((mouseInfo->flags & LLMHF_INJECTED) && mouseInfo->dwExtraInfo != 0x52484754) {
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }

    if (wParam == WM_MOUSEMOVE) {
        QueueDetectionProbe(mouseInfo->pt);
    } else if (wParam == WM_RBUTTONDOWN) {
        HWND hwnd = nullptr;
        DWORD processId = 0;
        RECT minimizeRect = {};

        if (GetCachedMinimizeVerdict(mouseInfo->pt, &hwnd, &processId,
                                     &minimizeRect)) {
            g_rightClickWindow = hwnd;
            g_rightClickProcessId = processId;
            g_rightClickPoint = mouseInfo->pt;
            g_rightClickMinimizeRect = minimizeRect;
            return 1;
        }

        // Warm the asynchronous cache for a possible subsequent click without
        // blocking or inspecting the target window on the system input path.
        QueueDetectionProbe(mouseInfo->pt);
        g_rightClickWindow = nullptr;
        g_rightClickProcessId = 0;
        g_rightClickMinimizeRect = {};
    } else if (wParam == WM_RBUTTONUP && g_rightClickWindow) {
        HWND originalWindow = g_rightClickWindow;
        DWORD originalProcessId = g_rightClickProcessId;
        POINT downPoint = g_rightClickPoint;
        RECT minimizeRect = g_rightClickMinimizeRect;

        g_rightClickWindow = nullptr;
        g_rightClickProcessId = 0;
        g_rightClickMinimizeRect = {};

        if (IsRightClickReleaseValid(downPoint, mouseInfo->pt, minimizeRect)) {
            PostMessageW(g_controllerWindow, WM_HIDE_WINDOW,
                         reinterpret_cast<WPARAM>(originalWindow),
                         static_cast<LPARAM>(originalProcessId));
        }

        return 1;
    }

    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}


DWORD WINAPI HookThreadProc(LPVOID) {
    // MSLLHOOKSTRUCT::pt uses per-monitor-aware screen coordinates. Publish
    // those physical-pixel points unchanged to the controller thread.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // Force creation of this thread's message queue before installing the hook.
    MSG message = {};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    g_hookThreadId = GetCurrentThreadId();
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);

    g_hookStartedSuccessfully = g_mouseHook != nullptr;
    if (!g_hookStartedSuccessfully) {
        Wh_Log(L"SetWindowsHookExW failed: %u", GetLastError());
    }

    SetEvent(g_hookStartedEvent);

    if (!g_hookStartedSuccessfully) {
        g_hookThreadId = 0;
        return 1;
    }

    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) != 0) {
        if (result == -1) {
            Wh_Log(L"Hook GetMessageW failed: %u", GetLastError());
            break;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
    g_hookThreadId = 0;

    return 0;
}

LRESULT CALLBACK ControllerWindowProc(HWND hwnd,
                                      UINT message,
                                      WPARAM wParam,
                                      LPARAM lParam) {
    if (g_taskbarCreatedMessage && message == g_taskbarCreatedMessage) {
        RecreateNotificationIcons();
        return 0;
    }

    switch (message) {
        case WM_HIDE_WINDOW: {
            HWND targetWindow = reinterpret_cast<HWND>(wParam);
            DWORD expectedProcessId = static_cast<DWORD>(lParam);

            if (IsWindow(targetWindow) && expectedProcessId &&
                GetWindowProcessId(targetWindow) == expectedProcessId) {
                AddTrayItem(targetWindow, true);
            }
            return 0;
        }

        case WM_RELOAD_SETTINGS: {
            bool wasEnabled = g_showIconsInNotificationArea;
            LoadSettings();
            if (wasEnabled != g_showIconsInNotificationArea) {
                if (!g_showIconsInNotificationArea) {
                    StopPlacementTimer();
                    RemoveOwnedPromotions();
                }
                for (auto& item : g_trayItems) {
                    QueueTrayPlacement(item);
                }
            }
            return 0;
        }

        case WM_PROBE_POINT:
            HandleDetectionProbe();
            return 0;

        case WM_TRAY_ICON: {
            UINT id = static_cast<UINT>(wParam);

            switch (LOWORD(lParam)) {
                case WM_LBUTTONUP:
                    RestoreTrayItem(id);
                    break;

                case WM_RBUTTONUP:
                    ShowTrayMenu(id);
                    break;
            }

            return 0;
        }

        case WM_TIMER:
            if (wParam == TIMER_CLEANUP) {
                CleanupTrayItems();
            } else if (wParam == TIMER_TRAY_PLACEMENT) {
                ProcessTrayPlacement();
            }
            return 0;

        case WM_CLOSE:
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            KillTimer(hwnd, TIMER_CLEANUP);
            g_controllerWindow = nullptr;
            return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    // All target-window discovery and detection probes run on this controller
    // thread, consuming physical screen points from the LL hook thread.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HINSTANCE instance = GetModuleHandleW(nullptr);
    bool classRegistered = false;
    bool startedEventSignaled = false;
    DWORD exitCode = 1;

    LoadSettings();
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = ControllerWindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = CONTROLLER_CLASS;

    if (!RegisterClassW(&windowClass)) {
        Wh_Log(L"RegisterClassW failed: %u", GetLastError());
        goto Cleanup;
    }
    classRegistered = true;

    g_controllerWindow = CreateWindowExW(
        WS_EX_TOOLWINDOW, CONTROLLER_CLASS, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
        nullptr, instance, nullptr);

    if (!g_controllerWindow) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
        goto Cleanup;
    }

    if (g_taskbarCreatedMessage) {
        ChangeWindowMessageFilterEx(g_controllerWindow, g_taskbarCreatedMessage,
                                    MSGFLT_ALLOW, nullptr);
    }

    SetTimer(g_controllerWindow, TIMER_CLEANUP, 2000, nullptr);
    if (!g_showIconsInNotificationArea) {
        RemoveOwnedPromotions();
    }

    // Do all startup recovery work before the low-level hook exists. Shell and
    // cross-process operations on this controller thread can therefore never
    // starve the hook's message pump.
    EnumWindows(RecoverWindowProc, 0);

    g_hookStartedSuccessfully = false;
    g_hookStartedEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hookStartedEvent) {
        Wh_Log(L"CreateEventW for hook thread failed: %u", GetLastError());
        goto Cleanup;
    }

    g_hookThread =
        CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, nullptr);
    if (!g_hookThread) {
        Wh_Log(L"CreateThread for hook thread failed: %u", GetLastError());
        goto Cleanup;
    }

    WaitForSingleObject(g_hookStartedEvent, INFINITE);
    CloseHandle(g_hookStartedEvent);
    g_hookStartedEvent = nullptr;

    if (!g_hookStartedSuccessfully) {
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
        goto Cleanup;
    }

    g_workerStartedSuccessfully = true;
    SetEvent(g_workerStartedEvent);
    startedEventSignaled = true;

    Wh_Log(L"Minimize to tray started");

    {
        MSG message;
        BOOL result;

        while ((result = GetMessageW(&message, nullptr, 0, 0)) != 0) {
            if (result == -1) {
                Wh_Log(L"Controller GetMessageW failed: %u", GetLastError());
                break;
            }

            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    exitCode = 0;

Cleanup:
    if (!startedEventSignaled && g_workerStartedEvent) {
        SetEvent(g_workerStartedEvent);
    }

    // Stop the input-only thread before destroying the controller window it
    // posts commands to. The hook thread performs no shell or tray work.
    if (g_hookThread) {
        if (g_hookThreadId) {
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        }

        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }

    if (g_hookStartedEvent) {
        CloseHandle(g_hookStartedEvent);
        g_hookStartedEvent = nullptr;
    }

    if (g_controllerWindow) {
        StopPlacementTimer();
        RestoreAllWindows();
        if (g_showIconsInNotificationArea) {
            RemoveOwnedPromotions();
        }
        DestroyWindow(g_controllerWindow);
        g_controllerWindow = nullptr;
    } else if (!g_trayItems.empty()) {
        RestoreAllWindows();
    }

    if (classRegistered) {
        UnregisterClassW(CONTROLLER_CLASS, instance);
    }

    return exitCode;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_workerStartedSuccessfully = false;

    g_workerStartedEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerStartedEvent) {
        Wh_Log(L"CreateEventW failed: %u", GetLastError());
        return FALSE;
    }

    g_workerThread =
        CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(g_workerStartedEvent);
        g_workerStartedEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(g_workerStartedEvent, INFINITE);
    CloseHandle(g_workerStartedEvent);
    g_workerStartedEvent = nullptr;

    if (!g_workerStartedSuccessfully) {
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_controllerWindow) {
        PostMessageW(g_controllerWindow, WM_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    if (g_controllerWindow) {
        PostMessageW(g_controllerWindow, WM_CLOSE, 0, 0);
    }

    if (g_workerThread) {
        DWORD waitResult =
            WaitForSingleObject(g_workerThread, WORKER_SHUTDOWN_TIMEOUT_MS);
        if (waitResult == WAIT_TIMEOUT) {
            Wh_Log(L"Worker thread did not stop within %u ms",
                   WORKER_SHUTDOWN_TIMEOUT_MS);
        }

        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
}

// clang-format off
////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
// clang-format on
