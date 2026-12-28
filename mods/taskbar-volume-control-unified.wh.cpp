// ==WindhawkMod==
// @id              taskbar-volume-control-unified
// @name            Taskbar Volume Control Unified (System + Per-App)
// @description     Control per-app volume by scrolling over taskbar app icons and system volume by scrolling over empty taskbar space
// @version         1.0.0
// @author          Parth Mohnot
// @github          https://github.com/parm2006
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @include         SndVol.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lgdi32 -lntdll -lole32 -loleaut32 -lruntimeobject -lversion
// @license         GPL-3.0-only
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// Combined and adapted from upstream GPL-3.0-only mods by m417z:
// - Taskbar Volume Control (https://windhawk.net/mods/taskbar-volume-control)
// - Taskbar Volume Control Per-App (https://windhawk.net/mods/taskbar-volume-control-per-app)
//
// TaskbarAppResolver COM interface reference by m417z:
// https://gist.github.com/m417z/451dfc2dad88d7ba88ed1814779a26b4

// ==WindhawkModReadme==
/*
# Taskbar Volume Control Unified (System + Per-App)

A single combined mod for both **system volume** and **per-app volume** on the
Windows 11 taskbar, avoiding conflicts between separate scroll volume mods.

## How scrolling behaves

* **Over an app icon** (`Taskbar.TaskListButton`, including inside the overflow
  flyout): controls **that app's volume only** and never changes system volume.
  * Running app with an active audio session: adjusts that app's volume and
    shows a tooltip (`Volume: XX%` or `Muted`).
  * Running app without an active audio session: changes no volume and shows
    `No audio session` (configurable).
  * Pinned app that is not running: stays silent and changes no volume.
* **Over empty taskbar space** (or non-app regions such as the system tray,
  Start, Search, Task View, Widgets, or gaps between floating dock items):
  controls the **system volume** once, suppressing Windows' built-in tray scroll
  so it does not double-step.

## Features

* **Plain scrolling by default**: no modifier key required for either per-app
  or system volume scrolling.
* **App mute shortcut**: hold the configured modifier (`Ctrl` by default) and
  left-click an app's taskbar button to toggle mute for that app. Supports
  keyboard modifiers, Mouse 4, Mouse 5, or a custom virtual-key code.
* **System mute shortcut**: middle-click the system tray volume icon to toggle
  system mute.
* **Reliable app identity lookup**: falls back to exact `AutomationId` matching
  (`Window: 0x...` and `Appid: ...` via `TaskbarAppResolver`) and handles
  Chromium-based browser audio subprocesses.
* **System volume options**: Windows 11/10/7/no indicator, scroll area and
  custom regions, scroll-anywhere modifier keys, full-screen scrolling, and
  optional old-taskbar support.

## Differences from the standalone mods

Running [Taskbar Volume Control](https://windhawk.net/mods/taskbar-volume-control)
and [Taskbar Volume Control Per-App](https://windhawk.net/mods/taskbar-volume-control-per-app)
together requires limiting system volume scrolling to the notification area or
holding a modifier key to avoid conflicts. This unified mod uses Windows 11 XAML
hit-testing so plain scrolling controls an app's volume over its taskbar button
and controls system volume everywhere else on the taskbar. It also adds
configurable app-mute shortcuts, an `AutomationId` / `TaskbarAppResolver`
fallback for app lookup, and an option to hide the `No audio session` tooltip.

## Compatibility

Disable the standalone **Taskbar Volume Control** and **Taskbar Volume Control
Per-App** mods while this mod is enabled.

## Credits

Combined and adapted from **Taskbar Volume Control** and **Taskbar Volume
Control Per-App** by [m417z](https://github.com/m417z), published under GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appVolumeChangeStep: 5
  $name: Per-app volume change step
  $description: >-
    Volume change per mouse wheel notch when scrolling over a taskbar app icon.
- appScrollRequireModifier: false
  $name: Require modifier for per-app scrolling
  $description: >-
    When enabled, scrolling over an app icon changes that app's volume only
    while the configured Modifier is held (still never changes system volume).
    Turn this off to allow plain scrolling over app icons.
- enableAppMuteShortcut: true
  $name: Enable app mute shortcut
  $description: >-
    Use the configured mouse button and modifier on an app's taskbar icon to
    toggle mute. Mouse 4 and Mouse 5 are the mouse's Back and Forward buttons.
- muteButton: LEFT
  $name: App mute mouse button
  $options:
  - LEFT: Left click
  - RIGHT: Right click
  - MIDDLE: Middle click
  - MOUSE4: Mouse 4 (Back)
  - MOUSE5: Mouse 5 (Forward)
- controlModifier: CTRL
  $name: Modifier for per-app volume controls
  $options:
  - NONE: No modifier
  - CTRL: Ctrl
  - SHIFT: Shift
  - ALT: Alt
  - WIN: Windows key
  - MOUSE4: Mouse 4 (Back)
  - MOUSE5: Mouse 5 (Forward)
  - CUSTOM: Custom virtual-key code
  $description: >-
    Modifier held while clicking to mute an app, or while scrolling over an app
    icon when "Require modifier for per-app scrolling" is enabled. "No modifier"
    only applies to Middle, Mouse 4, or Mouse 5 click (never blocks plain left
    or right click).
- controlModifierKey: 17
  $name: Custom modifier virtual-key code
  $description: >-
    Used only when Custom virtual-key code is selected above. Use a Windows
    VK code from 1 to 254, for example 17 for Ctrl or 65 for A.
- terseFormat: false
  $name: Terse tooltip format
  $description: >-
    When enabled, the per-app tooltip shows a compact format with emojis instead
    of text (e.g., "🔊 64%" instead of "Volume: 64%").
- showNoAudioSessionTooltip: true
  $name: Show "No audio session" tooltip
  $description: >-
    Show a tooltip when scrolling over a running app that has no active audio
    session. Pinned non-running apps always stay silent.
- systemVolumeChangeStep: 2
  $name: System volume change step
  $description: >-
    Volume change per mouse wheel notch when scrolling over blank taskbar space
    (or other non-app regions). For the Windows 11 indicator, use a multiple of
    2.
- volumeIndicator: win11
  $name: System volume indicator
  $options:
  - win11: Windows 11
  - modern: Windows 10
  - classic: Windows 7
  - none: None
- scrollArea: taskbar
  $name: System volume scroll area
  $description: >-
    Region where scrolling changes the system volume. On Windows 11, taskbar app
    icons are always excluded and handled by per-app volume control.
  $options:
  - taskbar: The taskbar
  - notification_area: The tray area
  - taskbarWithoutNotificationArea: The taskbar without the tray area
  - none: None (only additional scroll regions)
- additionalScrollRegions: ""
  $name: Additional scroll regions
  $description: >-
    A comma-separated list of additional regions along the taskbar where
    scrolling over non-app space controls system volume. Each region is a range
    like "100-200" (pixels) or "20%-50%" (percentage of taskbar length).
- middleClickToMute: true
  $name: Middle click tray icon to mute system volume
  $description: >-
    With this option enabled, middle clicking the volume tray icon will
    mute/unmute the system volume (Windows 11 version 22H2 or newer).
- systemScrollRequireCtrl: false
  $name: Ctrl + Scroll for system volume
  $description: >-
    When enabled, scrolling over non-app taskbar space only changes system
    volume when Ctrl is held down.
- scrollAnywhereKeys:
  - shift: false
  - ctrl: false
  - alt: false
  - win: false
  $name: Scroll anywhere modifier keys (system volume)
  $description: >-
    A combination of modifier keys that, when held, allow controlling the system
    volume by scrolling the mouse wheel anywhere on the screen.
- fullScreenScrolling: disabled
  $name: Full screen scrolling (system volume)
  $description: >-
    Scroll at the taskbar position to control the system volume, even when the
    taskbar is covered by a full screen window.
  $options:
  - disabled: Disabled
  - withIndicator: Enabled with indicator
  - withoutIndicator: Enabled without indicator
- noAutomaticMuteToggle: false
  $name: No automatic mute toggle
  $description: >-
    For the Windows 11 system indicator, disables system volume scrolling when
    muted. For per-app volume and other indicators, prevents auto-muting at 0%
    and auto-unmuting above 0%.
- oldTaskbarOnWin11: false
  $name: Customize the old taskbar on Windows 11
  $description: >-
    Enable this option to customize the old taskbar on Windows 11 (if using
    ExplorerPatcher or a similar tool).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdint>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <audiopolicy.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <objbase.h>
#include <psapi.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <windowsx.h>
#include <winternl.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

using namespace winrt::Windows::UI::Xaml;

enum class VolumeIndicator {
    None,
    Classic,
    Modern,
    Win11,
};

enum class ScrollArea {
    taskbar,
    notificationArea,
    taskbarWithoutNotificationArea,
    none,
};

struct Region {
    bool isPercentage;
    int start;
    int end;
};

enum class FullScreenScrolling {
    disabled,
    withIndicator,
    withoutIndicator,
};

struct {
    // Per-app settings.
    int appVolumeChangeStep;
    bool appScrollRequireModifier;
    bool enableAppMuteShortcut;
    UINT muteButton;
    int controlModifier;
    bool terseFormat;
    bool showNoAudioSessionTooltip;

    // System volume settings.
    int systemVolumeChangeStep;
    VolumeIndicator volumeIndicator;
    ScrollArea scrollArea;
    std::vector<Region> additionalScrollRegions;
    bool middleClickToMute;
    bool systemScrollRequireCtrl;
    struct {
        bool shift;
        bool ctrl;
        bool alt;
        bool win;
    } scrollAnywhereKeys;
    FullScreenScrolling fullScreenScrolling;
    bool noAutomaticMuteToggle;
    bool oldTaskbarOnWin11;
} g_settings;

enum class Target {
    Explorer,
    ShellExperienceHost,
    SndVol,
};

Target g_target;

std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_initialized;
bool g_inputSiteProcHooked;
std::mutex g_additionalScrollRegionsMutex;
std::mutex g_secondaryTaskbarWindowsMutex;
std::unordered_set<HWND> g_secondaryTaskbarWindows;

UINT g_scrollAnywhereMsg =
    RegisterWindowMessage(L"Windhawk_ScrollAnywhere_" WH_MOD_ID);
HANDLE g_scrollAnywhereThread;

enum {
    WIN_VERSION_UNSUPPORTED = 0,
    WIN_VERSION_7,
    WIN_VERSION_8,
    WIN_VERSION_81,
    WIN_VERSION_811,
    WIN_VERSION_10_T1,        // 1507
    WIN_VERSION_10_T2,        // 1511
    WIN_VERSION_10_R1,        // 1607
    WIN_VERSION_10_R2,        // 1703
    WIN_VERSION_10_R3,        // 1709
    WIN_VERSION_10_R4,        // 1803
    WIN_VERSION_10_R5,        // 1809
    WIN_VERSION_10_19H1,      // 1903, 1909
    WIN_VERSION_10_20H1,      // 2004, 20H2, 21H1, 21H2
    WIN_VERSION_SERVER_2022,  // Server 2022
    WIN_VERSION_11_21H2,
    WIN_VERSION_11_22H2,
};

#if defined(__GNUC__) && __GNUC__ > 8
#define WINAPI_LAMBDA_RETURN(return_t) ->return_t WINAPI
#elif defined(__GNUC__)
#define WINAPI_LAMBDA_RETURN(return_t) WINAPI->return_t
#else
#define WINAPI_LAMBDA_RETURN(return_t) ->return_t
#endif

#ifndef WM_POINTERWHEEL
#define WM_POINTERWHEEL 0x024E
#endif

int g_nWinVersion;
int g_nExplorerVersion;
HWND g_hTaskbarWnd;
DWORD g_dwTaskbarThreadId;

// Shared audio endpoint enumerator (lazily created and destroyed on the
// taskbar UI thread).
IMMDeviceEnumerator* g_pDeviceEnumerator;

// Taskbar frame tracking for XAML hit-testing (taskbar UI thread only).
struct TaskbarFrameEntry {
    winrt::weak_ref<FrameworkElement> frame;
    HWND hBridgeWnd = nullptr;
};
// Cleared on the taskbar UI thread in Wh_ModUninit.
std::unordered_map<HWND, TaskbarFrameEntry> g_taskbarFrames;
std::unordered_map<void*, HWND> g_knownFramePtrs;

// Synchronous fallback flags when InputSite receives WM_POINTERWHEEL before
// any TaskbarFrame pointer event has registered the frame.
thread_local bool g_inInputSitePointerWheel = false;
thread_local bool g_wheelTargetedTaskListButton = false;

// Per-app volume: taskbar button integration.
thread_local bool g_captureTaskGroup;
thread_local void* g_capturedTaskGroup;

// Click sentinel pattern for getting native task item/group from WindowsUdk.
WCHAR g_clickSentinel[] = L"click-sentinel";
void* g_clickSentinel_TaskGroup = nullptr;
void* g_clickSentinel_TaskItem = nullptr;

#pragma region common_helpers

UINT GetDpiForWindowWithFallback(HWND hWnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND hwnd);
    static GetDpiForWindow_t pGetDpiForWindow = []() {
        HMODULE hUser32 = GetModuleHandle(L"user32.dll");
        if (hUser32) {
            return (GetDpiForWindow_t)GetProcAddress(hUser32,
                                                     "GetDpiForWindow");
        }

        return (GetDpiForWindow_t) nullptr;
    }();

    int iDpi = 96;
    if (pGetDpiForWindow) {
        iDpi = pGetDpiForWindow(hWnd);
    } else {
        HDC hdc = GetDC(NULL);
        if (hdc) {
            iDpi = GetDeviceCaps(hdc, LOGPIXELSX);
            ReleaseDC(NULL, hdc);
        }
    }

    return iDpi;
}

bool IsTaskbarWindow(HWND hWnd) {
    if (!hWnd) {
        return false;
    }

    WCHAR szClassName[32];
    if (!GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName))) {
        return false;
    }

    return _wcsicmp(szClassName, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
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

    RUN_FROM_WINDOW_THREAD_PARAM param{
        .proc = proc,
        .procParam = procParam,
    };
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

bool GetNotificationAreaRect(HWND hMMTaskbarWnd, RECT* rcResult) {
    if (hMMTaskbarWnd == g_hTaskbarWnd) {
        HWND hTrayNotifyWnd =
            FindWindowEx(hMMTaskbarWnd, NULL, L"TrayNotifyWnd", NULL);
        if (hTrayNotifyWnd && GetWindowRect(hTrayNotifyWnd, rcResult) &&
            !IsRectEmpty(rcResult)) {
            return true;
        }
    } else if (g_nExplorerVersion >= WIN_VERSION_11_21H2) {
        RECT rcTaskbar;
        if (GetWindowRect(hMMTaskbarWnd, &rcTaskbar)) {
            HWND hBridgeWnd = FindWindowEx(
                hMMTaskbarWnd, NULL,
                L"Windows.UI.Composition.DesktopWindowContentBridge", NULL);
            while (hBridgeWnd) {
                RECT rcBridge;
                if (!GetWindowRect(hBridgeWnd, &rcBridge)) {
                    break;
                }

                if (!EqualRect(&rcBridge, &rcTaskbar)) {
                    if (IsRectEmpty(&rcBridge)) {
                        break;
                    }

                    CopyRect(rcResult, &rcBridge);
                    return true;
                }

                hBridgeWnd = FindWindowEx(
                    hMMTaskbarWnd, hBridgeWnd,
                    L"Windows.UI.Composition.DesktopWindowContentBridge", NULL);
            }
        }
    } else if (g_nExplorerVersion >= WIN_VERSION_10_R1) {
        HWND hClockButtonWnd =
            FindWindowEx(hMMTaskbarWnd, NULL, L"ClockButton", NULL);
        if (hClockButtonWnd && GetWindowRect(hClockButtonWnd, rcResult) &&
            !IsRectEmpty(rcResult)) {
            return true;
        }
    } else {
        SetRectEmpty(rcResult);
        return true;
    }

    RECT rcTaskbar;
    if (!GetWindowRect(hMMTaskbarWnd, &rcTaskbar)) {
        return false;
    }

    int lastPixels = MulDiv(50, GetDpiForWindowWithFallback(hMMTaskbarWnd), 96);
    CopyRect(rcResult, &rcTaskbar);
    if (rcResult->right - rcResult->left > lastPixels) {
        if (GetWindowLong(hMMTaskbarWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) {
            rcResult->right = rcResult->left + lastPixels;
        } else {
            rcResult->left = rcResult->right - lastPixels;
        }
    }

    return true;
}

bool IsPointInsideTaskbarScrollArea(HWND hMMTaskbarWnd, POINT pt) {
    switch (g_settings.scrollArea) {
        case ScrollArea::taskbar: {
            RECT rc;
            return GetWindowRect(hMMTaskbarWnd, &rc) && PtInRect(&rc, pt);
        }

        case ScrollArea::notificationArea: {
            RECT rc;
            return GetNotificationAreaRect(hMMTaskbarWnd, &rc) &&
                   PtInRect(&rc, pt);
        }

        case ScrollArea::taskbarWithoutNotificationArea: {
            RECT rc;
            return GetWindowRect(hMMTaskbarWnd, &rc) && PtInRect(&rc, pt) &&
                   (!GetNotificationAreaRect(hMMTaskbarWnd, &rc) ||
                    !PtInRect(&rc, pt));
        }

        case ScrollArea::none:
            return false;
    }

    return false;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    HRSRC hResource;
    HGLOBAL hGlobal;
    void* pData;
    void* pFixedFileInfo;
    UINT uPtrLen;

    pFixedFileInfo = NULL;
    uPtrLen = 0;

    hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource != NULL) {
        hGlobal = LoadResource(hModule, hResource);
        if (hGlobal != NULL) {
            pData = LockResource(hGlobal);
            if (pData != NULL) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = NULL;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

BOOL WindowsVersionInit() {
    g_nWinVersion = WIN_VERSION_UNSUPPORTED;

    VS_FIXEDFILEINFO* pFixedFileInfo = GetModuleVersionInfo(NULL, NULL);
    if (!pFixedFileInfo) {
        return FALSE;
    }

    WORD nMajor = HIWORD(pFixedFileInfo->dwFileVersionMS);
    WORD nMinor = LOWORD(pFixedFileInfo->dwFileVersionMS);
    WORD nBuild = HIWORD(pFixedFileInfo->dwFileVersionLS);
    WORD nQFE = LOWORD(pFixedFileInfo->dwFileVersionLS);

    switch (nMajor) {
        case 6:
            switch (nMinor) {
                case 1:
                    g_nWinVersion = WIN_VERSION_7;
                    break;

                case 2:
                    g_nWinVersion = WIN_VERSION_8;
                    break;

                case 3:
                    if (nQFE < 17000) {
                        g_nWinVersion = WIN_VERSION_81;
                    } else {
                        g_nWinVersion = WIN_VERSION_811;
                    }
                    break;

                case 4:
                    g_nWinVersion = WIN_VERSION_10_T1;
                    break;
            }
            break;

        case 10:
            if (nBuild <= 10240) {
                g_nWinVersion = WIN_VERSION_10_T1;
            } else if (nBuild <= 10586) {
                g_nWinVersion = WIN_VERSION_10_T2;
            } else if (nBuild <= 14393) {
                g_nWinVersion = WIN_VERSION_10_R1;
            } else if (nBuild <= 15063) {
                g_nWinVersion = WIN_VERSION_10_R2;
            } else if (nBuild <= 16299) {
                g_nWinVersion = WIN_VERSION_10_R3;
            } else if (nBuild <= 17134) {
                g_nWinVersion = WIN_VERSION_10_R4;
            } else if (nBuild <= 17763) {
                g_nWinVersion = WIN_VERSION_10_R5;
            } else if (nBuild <= 18362) {
                g_nWinVersion = WIN_VERSION_10_19H1;
            } else if (nBuild <= 19041) {
                g_nWinVersion = WIN_VERSION_10_20H1;
            } else if (nBuild <= 20348) {
                g_nWinVersion = WIN_VERSION_SERVER_2022;
            } else if (nBuild <= 22000) {
                g_nWinVersion = WIN_VERSION_11_21H2;
            } else {
                g_nWinVersion = WIN_VERSION_11_22H2;
            }
            break;
    }

    return g_nWinVersion != WIN_VERSION_UNSUPPORTED;
}

#pragma endregion  // common_helpers

#pragma region regions

std::wstring_view TrimStringView(std::wstring_view s) {
    s.remove_prefix((std::min)(s.find_first_not_of(L" \t\r\v\n"), s.size()));
    s.remove_suffix((std::min)(
        s.size() - s.find_last_not_of(L" \t\r\v\n") - 1, s.size()));
    return s;
}

std::vector<std::wstring_view> SplitStringView(std::wstring_view s,
                                               std::wstring_view delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::wstring_view token;
    std::vector<std::wstring_view> res;

    while ((pos_end = s.find(delimiter, pos_start)) !=
           std::wstring_view::npos) {
        token = s.substr(pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back(token);
    }

    res.push_back(s.substr(pos_start));
    return res;
}

bool SvToInt(std::wstring_view s, int* result) {
    if (s.empty()) {
        return false;
    }

    int value = 0;
    for (WCHAR c : s) {
        if (c < L'0' || c > L'9') {
            return false;
        }
        int digit = c - L'0';
        if (value > (INT_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }

    *result = value;
    return true;
}

std::optional<Region> ParseRegion(std::wstring_view regionStr) {
    auto parts = SplitStringView(regionStr, L"-");
    if (parts.size() != 2) {
        Wh_Log(L"Invalid region (expected start-end): %.*s",
               (int)regionStr.size(), regionStr.data());
        return std::nullopt;
    }

    auto startStr = TrimStringView(parts[0]);
    auto endStr = TrimStringView(parts[1]);

    bool startIsPercentage = !startStr.empty() && startStr.back() == L'%';
    bool endIsPercentage = !endStr.empty() && endStr.back() == L'%';
    if (startIsPercentage != endIsPercentage) {
        Wh_Log(L"Invalid region (mixed percent and pixel): %.*s",
               (int)regionStr.size(), regionStr.data());
        return std::nullopt;
    }

    bool isPercentage = startIsPercentage;
    if (isPercentage) {
        startStr.remove_suffix(1);
        endStr.remove_suffix(1);
    }

    int start;
    int end;
    if (!SvToInt(startStr, &start) || !SvToInt(endStr, &end)) {
        Wh_Log(L"Invalid region (non-numeric values): %.*s",
               (int)regionStr.size(), regionStr.data());
        return std::nullopt;
    }

    if (start >= end) {
        Wh_Log(L"Invalid region (start must be less than end): %.*s",
               (int)regionStr.size(), regionStr.data());
        return std::nullopt;
    }

    return Region{isPercentage, start, end};
}

bool IsPointInsideAdditionalRegion(HWND hMMTaskbarWnd, POINT pt) {
    RECT rc;
    if (!GetWindowRect(hMMTaskbarWnd, &rc) || !PtInRect(&rc, pt)) {
        return false;
    }

    bool isHorizontal = (rc.right - rc.left) >= (rc.bottom - rc.top);
    int taskbarLength;
    int cursorOffset;
    if (isHorizontal) {
        taskbarLength = rc.right - rc.left;
        if (GetWindowLong(hMMTaskbarWnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) {
            cursorOffset = rc.right - 1 - pt.x;
        } else {
            cursorOffset = pt.x - rc.left;
        }
    } else {
        taskbarLength = rc.bottom - rc.top;
        cursorOffset = pt.y - rc.top;
    }

    UINT dpi = GetDpiForWindowWithFallback(hMMTaskbarWnd);

    std::lock_guard<std::mutex> lock(g_additionalScrollRegionsMutex);
    if (g_settings.additionalScrollRegions.empty()) {
        return false;
    }

    for (const auto& region : g_settings.additionalScrollRegions) {
        int start, end;
        if (region.isPercentage) {
            start = MulDiv(taskbarLength, region.start, 100);
            end = MulDiv(taskbarLength, region.end, 100);
        } else {
            start = MulDiv(region.start, dpi, 96);
            end = MulDiv(region.end, dpi, 96);
        }

        if (cursorOffset >= start && cursorOffset <= end) {
            return true;
        }
    }

    return false;
}

bool IsPointInsideScrollArea(HWND hMMTaskbarWnd, POINT pt) {
    return IsPointInsideTaskbarScrollArea(hMMTaskbarWnd, pt) ||
           IsPointInsideAdditionalRegion(hMMTaskbarWnd, pt);
}

#pragma endregion  // regions

#pragma region audio_core

const static GUID XIID_IMMDeviceEnumerator = {
    0xA95664D2,
    0x9614,
    0x4F35,
    {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
const static GUID XIID_MMDeviceEnumerator = {
    0xBCDE0395,
    0xE52F,
    0x467C,
    {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
const static GUID XIID_IAudioEndpointVolume = {
    0x5CDF2C82,
    0x841E,
    0x4546,
    {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
const static GUID XIID_IAudioSessionManager2 = {
    0x77AA99A0,
    0x1BD6,
    0x484F,
    {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};

bool EnsureDeviceEnumerator() {
    if (g_pDeviceEnumerator) {
        return true;
    }

    HRESULT hr = CoCreateInstance(
        XIID_MMDeviceEnumerator, NULL, CLSCTX_INPROC_SERVER,
        XIID_IMMDeviceEnumerator, (LPVOID*)&g_pDeviceEnumerator);
    if (FAILED(hr)) {
        g_pDeviceEnumerator = NULL;
        return false;
    }

    return true;
}

void SndVolUninit() {
    if (g_pDeviceEnumerator) {
        g_pDeviceEnumerator->Release();
        g_pDeviceEnumerator = NULL;
    }
}

BOOL IsDefaultAudioEndpointAvailable() {
    if (!EnsureDeviceEnumerator()) {
        return FALSE;
    }

    IMMDevice* defaultDevice = NULL;
    HRESULT hr = g_pDeviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                              &defaultDevice);
    if (SUCCEEDED(hr)) {
        defaultDevice->Release();
        return TRUE;
    }

    return FALSE;
}

BOOL IsVolMuted(BOOL* pbMuted) {
    if (!EnsureDeviceEnumerator()) {
        return FALSE;
    }

    IMMDevice* defaultDevice = NULL;
    IAudioEndpointVolume* endpointVolume = NULL;
    BOOL bSuccess = FALSE;

    HRESULT hr = g_pDeviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                              &defaultDevice);
    if (SUCCEEDED(hr)) {
        hr = defaultDevice->Activate(XIID_IAudioEndpointVolume,
                                     CLSCTX_INPROC_SERVER, NULL,
                                     (LPVOID*)&endpointVolume);
        if (SUCCEEDED(hr)) {
            if (SUCCEEDED(endpointVolume->GetMute(pbMuted))) {
                bSuccess = TRUE;
            }

            endpointVolume->Release();
        }

        defaultDevice->Release();
    }

    return bSuccess;
}

BOOL ToggleVolMuted() {
    if (!EnsureDeviceEnumerator()) {
        return FALSE;
    }

    IMMDevice* defaultDevice = NULL;
    IAudioEndpointVolume* endpointVolume = NULL;
    BOOL bMuted;
    BOOL bSuccess = FALSE;

    HRESULT hr = g_pDeviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                              &defaultDevice);
    if (SUCCEEDED(hr)) {
        hr = defaultDevice->Activate(XIID_IAudioEndpointVolume,
                                     CLSCTX_INPROC_SERVER, NULL,
                                     (LPVOID*)&endpointVolume);
        if (SUCCEEDED(hr)) {
            if (SUCCEEDED(endpointVolume->GetMute(&bMuted))) {
                if (SUCCEEDED(endpointVolume->SetMute(!bMuted, NULL))) {
                    bSuccess = TRUE;
                }
            }

            endpointVolume->Release();
        }

        defaultDevice->Release();
    }

    return bSuccess;
}

BOOL AddMasterVolumeLevelScalar(float fMasterVolumeAdd) {
    if (!EnsureDeviceEnumerator()) {
        return FALSE;
    }

    IMMDevice* defaultDevice = NULL;
    IAudioEndpointVolume* endpointVolume = NULL;
    float fMasterVolume;
    BOOL bSuccess = FALSE;

    HRESULT hr = g_pDeviceEnumerator->GetDefaultAudioEndpoint(eRender, eConsole,
                                                              &defaultDevice);
    if (SUCCEEDED(hr)) {
        hr = defaultDevice->Activate(XIID_IAudioEndpointVolume,
                                     CLSCTX_INPROC_SERVER, NULL,
                                     (LPVOID*)&endpointVolume);
        if (SUCCEEDED(hr)) {
            if (SUCCEEDED(endpointVolume->GetMasterVolumeLevelScalar(
                    &fMasterVolume))) {
                fMasterVolume += fMasterVolumeAdd;

                if (fMasterVolume < 0.0f) {
                    fMasterVolume = 0.0f;
                } else if (fMasterVolume > 1.0f) {
                    fMasterVolume = 1.0f;
                }

                if (SUCCEEDED(endpointVolume->SetMasterVolumeLevelScalar(
                        fMasterVolume, NULL))) {
                    bSuccess = TRUE;

                    if (!g_settings.noAutomaticMuteToggle) {
                        if (fMasterVolume < 0.005f) {
                            endpointVolume->SetMute(TRUE, NULL);
                        } else {
                            endpointVolume->SetMute(FALSE, NULL);
                        }
                    }
                }
            }

            endpointVolume->Release();
        }

        defaultDevice->Release();
    }

    return bSuccess;
}

#pragma endregion  // audio_core

#pragma region per_app_audio

using AudioSessionCallback =
    std::function<bool(DWORD pid, IAudioSessionControl2* sessionControl)>;

bool ForEachAudioSession(const AudioSessionCallback& callback) {
    if (!EnsureDeviceEnumerator()) {
        return false;
    }

    winrt::com_ptr<IMMDevice> defaultDevice;
    HRESULT hr = g_pDeviceEnumerator->GetDefaultAudioEndpoint(
        eRender, eConsole, defaultDevice.put());
    if (FAILED(hr)) {
        return false;
    }

    winrt::com_ptr<IAudioSessionManager2> sessionManager;
    hr = defaultDevice->Activate(XIID_IAudioSessionManager2, CLSCTX_ALL, NULL,
                                 sessionManager.put_void());
    if (FAILED(hr)) {
        return false;
    }

    winrt::com_ptr<IAudioSessionEnumerator> sessionEnumerator;
    hr = sessionManager->GetSessionEnumerator(sessionEnumerator.put());
    if (FAILED(hr)) {
        return false;
    }

    int sessionCount = 0;
    hr = sessionEnumerator->GetCount(&sessionCount);
    if (FAILED(hr)) {
        return false;
    }

    bool foundSession = false;

    for (int i = 0; i < sessionCount; i++) {
        winrt::com_ptr<IAudioSessionControl> sessionControl;
        hr = sessionEnumerator->GetSession(i, sessionControl.put());
        if (FAILED(hr)) {
            continue;
        }

        winrt::com_ptr<IAudioSessionControl2> sessionControl2;
        hr = sessionControl->QueryInterface(__uuidof(IAudioSessionControl2),
                                            sessionControl2.put_void());
        if (FAILED(hr)) {
            continue;
        }

        if (sessionControl2->IsSystemSoundsSession() == S_OK) {
            continue;
        }

        DWORD sessionPID = 0;
        hr = sessionControl2->GetProcessId(&sessionPID);
        if (FAILED(hr)) {
            continue;
        }

        foundSession = true;
        if (!callback(sessionPID, sessionControl2.get())) {
            break;
        }
    }

    return foundSession;
}

std::wstring GetProcessCommandLine(HANDLE hProcess) {
    PROCESS_BASIC_INFORMATION pbi;
    ULONG returnLength;
    NTSTATUS status = NtQueryInformationProcess(
        hProcess, ProcessBasicInformation, &pbi, sizeof(pbi), &returnLength);

    if (!NT_SUCCESS(status) || !pbi.PebBaseAddress) {
        return {};
    }

    PEB peb;
    if (!ReadProcessMemory(hProcess, pbi.PebBaseAddress, &peb, sizeof(peb),
                           nullptr)) {
        return {};
    }

    if (!peb.ProcessParameters) {
        return {};
    }

    RTL_USER_PROCESS_PARAMETERS params;
    if (!ReadProcessMemory(hProcess, peb.ProcessParameters, &params,
                           sizeof(params), nullptr)) {
        return {};
    }

    if (params.CommandLine.Length == 0 || !params.CommandLine.Buffer) {
        return {};
    }

    size_t wcharCount = params.CommandLine.Length / sizeof(WCHAR);
    if (wcharCount == 0) {
        return {};
    }

    std::wstring cmdLine(wcharCount, L'\0');
    if (!ReadProcessMemory(hProcess, params.CommandLine.Buffer, cmdLine.data(),
                           wcharCount * sizeof(WCHAR), nullptr)) {
        return {};
    }

    return cmdLine;
}

DWORD FindChromiumAudioSubprocessUncached(DWORD parentPID) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return 0;
    }

    DWORD audioSubprocessPID = 0;
    std::vector<DWORD> rendererPIDs;

    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(pe32);

    if (Process32First(snapshot, &pe32)) {
        do {
            if (pe32.th32ParentProcessID != parentPID) {
                continue;
            }

            HANDLE hProcess =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ,
                            FALSE, pe32.th32ProcessID);
            if (!hProcess) {
                continue;
            }

            std::wstring cmdLine = GetProcessCommandLine(hProcess);
            CloseHandle(hProcess);

            if (cmdLine.empty()) {
                continue;
            }

            int argc = 0;
            LPWSTR* argv = CommandLineToArgvW(cmdLine.c_str(), &argc);
            if (!argv) {
                continue;
            }

            bool isUtility = false;
            bool isAudioService = false;
            bool isRenderer = false;
            for (int i = 0; i < argc; i++) {
                if (wcscmp(argv[i], L"--type=utility") == 0) {
                    isUtility = true;
                } else if (wcscmp(argv[i],
                                  L"--utility-sub-type=audio.mojom."
                                  L"AudioService") == 0) {
                    isAudioService = true;
                } else if (wcscmp(argv[i], L"--type=renderer") == 0) {
                    isRenderer = true;
                }
            }

            LocalFree(argv);

            if (isUtility && isAudioService) {
                audioSubprocessPID = pe32.th32ProcessID;
                break;
            } else if (isRenderer) {
                rendererPIDs.push_back(pe32.th32ProcessID);
            }
        } while (Process32Next(snapshot, &pe32));
    }

    CloseHandle(snapshot);

    if (audioSubprocessPID) {
        return audioSubprocessPID;
    }

    if (rendererPIDs.empty()) {
        return 0;
    }

    DWORD rendererAudioPID = 0;
    ForEachAudioSession([&](DWORD sessionPID, IAudioSessionControl2*) {
        for (DWORD pid : rendererPIDs) {
            if (sessionPID == pid) {
                rendererAudioPID = pid;
                return false;
            }
        }
        return true;
    });
    return rendererAudioPID;
}

struct ChromiumAudioSubprocessCache {
    DWORD audioSubprocessPID;
    ULONGLONG timestamp;
};
std::unordered_map<DWORD, ChromiumAudioSubprocessCache>
    g_chromiumAudioSubprocessCache;
constexpr ULONGLONG kChromiumCacheTTL = 5000;

DWORD FindChromiumAudioSubprocess(DWORD parentPID) {
    ULONGLONG now = GetTickCount64();

    auto it = g_chromiumAudioSubprocessCache.find(parentPID);
    if (it != g_chromiumAudioSubprocessCache.end()) {
        if (now - it->second.timestamp < kChromiumCacheTTL) {
            return it->second.audioSubprocessPID;
        }
    }

    DWORD audioSubprocessPID = FindChromiumAudioSubprocessUncached(parentPID);

    for (auto cacheIt = g_chromiumAudioSubprocessCache.begin();
         cacheIt != g_chromiumAudioSubprocessCache.end();) {
        if (now - cacheIt->second.timestamp >= kChromiumCacheTTL) {
            cacheIt = g_chromiumAudioSubprocessCache.erase(cacheIt);
        } else {
            ++cacheIt;
        }
    }

    g_chromiumAudioSubprocessCache[parentPID] = {audioSubprocessPID, now};

    return audioSubprocessPID;
}

struct AppVolumeResult {
    int volume;  // 0-100.
    bool muted;
};

std::optional<AppVolumeResult> AdjustAppVolumeForPID(DWORD targetPID,
                                                     float fVolumeAdd) {
    std::optional<AppVolumeResult> result;

    ForEachAudioSession([&](DWORD pid, IAudioSessionControl2* sessionControl) {
        if (pid != targetPID) {
            return true;
        }

        winrt::com_ptr<ISimpleAudioVolume> vol;
        if (FAILED(sessionControl->QueryInterface(__uuidof(ISimpleAudioVolume),
                                                  vol.put_void()))) {
            return true;
        }

        float currentVolume = 0.0f;
        HRESULT hr = vol->GetMasterVolume(&currentVolume);
        if (FAILED(hr)) {
            return true;
        }

        float newVolume = currentVolume + fVolumeAdd;
        if (newVolume < 0.0f) {
            newVolume = 0.0f;
        } else if (newVolume > 1.0f) {
            newVolume = 1.0f;
        }

        hr = vol->SetMasterVolume(newVolume, NULL);
        if (SUCCEEDED(hr)) {
            AppVolumeResult r;
            r.volume = (int)(newVolume * 100.0f + 0.5f);

            if (!g_settings.noAutomaticMuteToggle) {
                if (newVolume < 0.005f) {
                    vol->SetMute(TRUE, NULL);
                    r.muted = true;
                } else {
                    vol->SetMute(FALSE, NULL);
                    r.muted = false;
                }
            } else {
                BOOL isMuted = FALSE;
                r.muted = SUCCEEDED(vol->GetMute(&isMuted)) && isMuted;
            }

            result = r;
        }

        return true;
    });

    return result;
}

std::optional<AppVolumeResult> AdjustAppVolume(DWORD targetPID,
                                               float fVolumeAdd) {
    auto result = AdjustAppVolumeForPID(targetPID, fVolumeAdd);
    if (result) {
        return result;
    }

    DWORD audioSubprocessPID = FindChromiumAudioSubprocess(targetPID);
    if (audioSubprocessPID) {
        result = AdjustAppVolumeForPID(audioSubprocessPID, fVolumeAdd);
    }

    return result;
}

std::optional<AppVolumeResult> ToggleAppMuteForPID(DWORD targetPID) {
    std::optional<AppVolumeResult> result;

    ForEachAudioSession([&](DWORD pid, IAudioSessionControl2* sessionControl) {
        if (pid != targetPID) {
            return true;
        }

        winrt::com_ptr<ISimpleAudioVolume> vol;
        if (FAILED(sessionControl->QueryInterface(__uuidof(ISimpleAudioVolume),
                                                  vol.put_void()))) {
            return true;
        }

        BOOL isMuted = FALSE;
        HRESULT hr = vol->GetMute(&isMuted);
        if (FAILED(hr)) {
            return true;
        }

        hr = vol->SetMute(!isMuted, NULL);
        if (SUCCEEDED(hr)) {
            AppVolumeResult r;
            r.muted = !isMuted;

            float currentVolume = 0.0f;
            if (SUCCEEDED(vol->GetMasterVolume(&currentVolume))) {
                r.volume = (int)(currentVolume * 100.0f + 0.5f);
            } else {
                r.volume = 0;
            }

            result = r;
        }

        return true;
    });

    return result;
}

std::optional<AppVolumeResult> ToggleAppMute(DWORD targetPID) {
    auto result = ToggleAppMuteForPID(targetPID);
    if (result) {
        return result;
    }

    DWORD audioSubprocessPID = FindChromiumAudioSubprocess(targetPID);
    if (audioSubprocessPID) {
        result = ToggleAppMuteForPID(audioSubprocessPID);
    }

    return result;
}

#pragma endregion  // per_app_audio

#pragma region taskbar_identity_and_tooltip

void* QueryViaVtable(void* object, void* vtable) {
    if (!object || !vtable) {
        return nullptr;
    }

    void** ptr = static_cast<void**>(object);
    for (int i = 0; i < 64; i++) {
        if (ptr[i] == vtable) {
            return &ptr[i];
        }
    }
    return nullptr;
}

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow;

using CImmersiveTaskItem_GetAppWindow_t = HWND(WINAPI*)(void* pThis);
CImmersiveTaskItem_GetAppWindow_t CImmersiveTaskItem_GetAppWindow;

void* CImmersiveTaskItem_vftable;
void* CImmersiveTaskItem_vftable_ITaskItem;

using TryGetItemFromContainer_TaskListWindowViewModel_t =
    void*(WINAPI*)(void** output, UIElement* container);
TryGetItemFromContainer_TaskListWindowViewModel_t
    TryGetItemFromContainer_TaskListWindowViewModel_Original;

using TaskListWindowViewModel_get_TaskItem_t = int(WINAPI*)(void* pThis,
                                                            void** taskItem);
TaskListWindowViewModel_get_TaskItem_t
    TaskListWindowViewModel_get_TaskItem_Original;

using TryGetItemFromContainer_TaskListGroupViewModel_t =
    void*(WINAPI*)(void** output, UIElement* container);
TryGetItemFromContainer_TaskListGroupViewModel_t
    TryGetItemFromContainer_TaskListGroupViewModel_Original;

using TaskListGroupViewModel_IsMultiWindow_t = bool(WINAPI*)(void* pThis);
TaskListGroupViewModel_IsMultiWindow_t
    TaskListGroupViewModel_IsMultiWindow_Original;

using ITaskGroup_IsRunning_t = bool(WINAPI*)(void* pThis);
ITaskGroup_IsRunning_t ITaskGroup_IsRunning_Original;
bool WINAPI ITaskGroup_IsRunning_Hook(void* pThis) {
    if (g_captureTaskGroup) {
        Wh_Log(L">");
        g_capturedTaskGroup = *(void**)pThis;
        return false;
    }

    return ITaskGroup_IsRunning_Original(pThis);
}

using CTaskGroup_GetNumItems_t = int(WINAPI*)(void* pThis);
CTaskGroup_GetNumItems_t CTaskGroup_GetNumItems;

HDPA GetTaskItemsArray(void* taskGroup) {
    if (!taskGroup) {
        return nullptr;
    }

    static size_t offset = []() {
        constexpr int kIntArraySize = 256;
        int arrayOfInts[kIntArraySize];
        int* arrayOfIntPtrs[kIntArraySize];
        for (int i = 0; i < kIntArraySize; i++) {
            arrayOfInts[i] = i;
            arrayOfIntPtrs[i] = &arrayOfInts[i];
        }

        int result = CTaskGroup_GetNumItems(arrayOfIntPtrs);
        return (result >= 0 && result < kIntArraySize)
                   ? static_cast<size_t>(result)
                   : SIZE_MAX;
    }();

    if (offset == SIZE_MAX) {
        return nullptr;
    }

    return (HDPA)((void**)taskGroup)[offset];
}

using CTaskListWnd_HandleClick_t = HRESULT(WINAPI*)(void* pThis,
                                                    void* taskGroup,
                                                    void* taskItem,
                                                    void** launcherOptions);
CTaskListWnd_HandleClick_t CTaskListWnd_HandleClick_Original;
HRESULT WINAPI CTaskListWnd_HandleClick_Hook(void* pThis,
                                             void* taskGroup,
                                             void* taskItem,
                                             void** launcherOptions) {
    if (launcherOptions && *launcherOptions == &g_clickSentinel) {
        Wh_Log(L"Click triggered by sentinel, taskGroup=%p, taskItem=%p",
               taskGroup, taskItem);
        g_clickSentinel_TaskGroup = taskGroup;
        g_clickSentinel_TaskItem = taskItem;
        return S_OK;
    }

    return CTaskListWnd_HandleClick_Original(pThis, taskGroup, taskItem,
                                             launcherOptions);
}

using TaskItem_ReportClicked_t = int(WINAPI*)(void* pThis, void* param);
TaskItem_ReportClicked_t TaskItem_ReportClicked_Original;

using TaskGroup_ReportClicked_t = int(WINAPI*)(void* pThis, void* param);
TaskGroup_ReportClicked_t TaskGroup_ReportClicked_Original;

void* GetNativeTaskItemFromWindowsUdkTaskItem(void* windowsUdkTaskItem) {
    g_clickSentinel_TaskItem = nullptr;
    TaskItem_ReportClicked_Original(windowsUdkTaskItem, &g_clickSentinel);
    return g_clickSentinel_TaskItem;
}

void* GetNativeTaskGroupFromWindowsUdkTaskGroup(void* windowsUdkTaskGroup) {
    g_clickSentinel_TaskGroup = nullptr;
    TaskGroup_ReportClicked_Original(windowsUdkTaskGroup, &g_clickSentinel);
    return g_clickSentinel_TaskGroup;
}

winrt::com_ptr<IUnknown> GetWindowsUdkTaskItemFromTaskListButton(
    UIElement element) {
    winrt::com_ptr<IUnknown> windowViewModel;
    TryGetItemFromContainer_TaskListWindowViewModel_Original(
        windowViewModel.put_void(), &element);
    if (!windowViewModel) {
        return nullptr;
    }

    winrt::com_ptr<IUnknown> windowsUdkTaskItem;
    TaskListWindowViewModel_get_TaskItem_Original(
        windowViewModel.get(), windowsUdkTaskItem.put_void());
    return windowsUdkTaskItem;
}

void* GetWindowsUdkTaskGroupFromTaskListButton(UIElement element) {
    winrt::com_ptr<IUnknown> groupViewModel = nullptr;
    TryGetItemFromContainer_TaskListGroupViewModel_Original(
        groupViewModel.put_void(), &element);
    if (!groupViewModel) {
        return nullptr;
    }

    g_capturedTaskGroup = nullptr;
    g_captureTaskGroup = true;
    TaskListGroupViewModel_IsMultiWindow_Original((void**)groupViewModel.get() -
                                                  1);
    g_captureTaskGroup = false;
    return g_capturedTaskGroup;
}

HWND GetWindowFromTaskItem(void* taskItem) {
    if (!taskItem) {
        return nullptr;
    }

    if (*(void**)taskItem == CImmersiveTaskItem_vftable_ITaskItem) {
        void* immersiveTaskItem =
            QueryViaVtable(taskItem, CImmersiveTaskItem_vftable);
        if (!immersiveTaskItem) {
            return nullptr;
        }
        return CImmersiveTaskItem_GetAppWindow(immersiveTaskItem);
    }

    return CWindowTaskItem_GetWindow(taskItem);
}

// Identity fallback: begin. Exact IDs only; never match visible window titles.
// App resolver interface documented by m417z:
// https://gist.github.com/m417z/451dfc2dad88d7ba88ed1814779a26b4
struct TaskbarAppResolver : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAppIDForWindow(
        HWND, PWSTR*, void*, void*, void*) = 0;
};

constexpr GUID kTaskbarAppResolverClass = {
    0x660b90c8, 0x73a9, 0x4b58,
    {0x8c, 0xae, 0x35, 0x5b, 0x7f, 0x55, 0x34, 0x1b}};
constexpr GUID kTaskbarAppResolverInterface = {
    0xde25675a, 0x72de, 0x44b4,
    {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xc1, 0x40}};

HWND WindowFromTaskbarAutomationId(std::wstring_view id) {
    constexpr std::wstring_view prefix = L"Window: 0x";
    if (!id.starts_with(prefix) || id.size() == prefix.size()) {
        return nullptr;
    }
    uintptr_t value = 0;
    for (wchar_t ch : id.substr(prefix.size())) {
        unsigned digit;
        if (ch >= L'0' && ch <= L'9') digit = ch - L'0';
        else if (ch >= L'a' && ch <= L'f') digit = ch - L'a' + 10;
        else if (ch >= L'A' && ch <= L'F') digit = ch - L'A' + 10;
        else return nullptr;
        if (value > (UINTPTR_MAX - digit) / 16) return nullptr;
        value = value * 16 + digit;
    }
    return reinterpret_cast<HWND>(value);
}

void RecordTaskbarProcessCandidate(DWORD candidate, DWORD& processId,
                                   bool& ambiguous) {
    if (!candidate) return;
    if (processId && processId != candidate) ambiguous = true;
    processId = candidate;
}

struct AppIdPidCacheEntry {
    DWORD processId;
    ULONGLONG timestamp;
};
constexpr ULONGLONG kAppIdCacheTTL = 1000;

// Released on the taskbar UI thread in Wh_ModUninit.
[[clang::no_destroy]] winrt::com_ptr<TaskbarAppResolver> g_taskbarAppResolver;
std::unordered_map<std::wstring, AppIdPidCacheEntry> g_appIdPidCache;

DWORD ProcessIdFromTaskbarAutomationId(std::wstring_view id) {
    if (HWND window = WindowFromTaskbarAutomationId(id)) {
        DWORD processId = 0;
        if (IsWindow(window)) GetWindowThreadProcessId(window, &processId);
        return processId;
    }
    constexpr std::wstring_view prefix = L"Appid: ";
    if (!id.starts_with(prefix) || id.size() == prefix.size()) return 0;

    std::wstring_view appId = id.substr(prefix.size());
    std::wstring cacheKey(appId);
    ULONGLONG now = GetTickCount64();

    if (auto it = g_appIdPidCache.find(cacheKey);
        it != g_appIdPidCache.end()) {
        if (now - it->second.timestamp < kAppIdCacheTTL) {
            return it->second.processId;
        }
    }

    if (!g_taskbarAppResolver) {
        if (FAILED(CoCreateInstance(kTaskbarAppResolverClass, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    kTaskbarAppResolverInterface,
                                    g_taskbarAppResolver.put_void()))) {
            return 0;
        }
    }

    struct Search {
        TaskbarAppResolver* resolver;
        std::wstring_view appId;
        DWORD processId = 0;
        bool ambiguous = false;
    } search{g_taskbarAppResolver.get(), appId};
    EnumWindows([](HWND window, LPARAM data) -> BOOL {
        auto& search = *reinterpret_cast<Search*>(data);
        if (!IsWindowVisible(window) ||
            (GetWindowLongPtr(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)) {
            return TRUE;
        }
        PWSTR windowAppId = nullptr;
        HRESULT hr = search.resolver->GetAppIDForWindow(
            window, &windowAppId, nullptr, nullptr, nullptr);
        if (SUCCEEDED(hr) && windowAppId && search.appId == windowAppId) {
            DWORD candidate = 0;
            GetWindowThreadProcessId(window, &candidate);
            RecordTaskbarProcessCandidate(candidate, search.processId,
                                          search.ambiguous);
        }
        CoTaskMemFree(windowAppId);
        return !search.ambiguous;
    }, reinterpret_cast<LPARAM>(&search));

    DWORD resultPid = search.ambiguous ? 0 : search.processId;
    for (auto it = g_appIdPidCache.begin(); it != g_appIdPidCache.end();) {
        if (now - it->second.timestamp >= kAppIdCacheTTL) {
            it = g_appIdPidCache.erase(it);
        } else {
            ++it;
        }
    }
    g_appIdPidCache[std::move(cacheKey)] = {resultPid, now};
    return resultPid;
}
// Identity fallback: end.

DWORD GetProcessIdFromTaskbarAutomationPeer(UIElement element) {
    try {
        auto peer = Automation::Peers::FrameworkElementAutomationPeer::
            CreatePeerForElement(element);
        if (!peer) return 0;
        auto id = peer.GetAutomationId();
        DWORD processId = ProcessIdFromTaskbarAutomationId(
            std::wstring_view(id.c_str(), id.size()));
        Wh_Log(L"Taskbar automation lookup PID=%u", processId);
        return processId;
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Taskbar automation lookup failed: 0x%08X", error.code().value);
        return 0;
    }
}

DWORD GetProcessIdFromTaskListButton(UIElement element) {
    auto windowsUdkTaskItem = GetWindowsUdkTaskItemFromTaskListButton(element);
    if (windowsUdkTaskItem) {
        void* nativeTaskItem =
            GetNativeTaskItemFromWindowsUdkTaskItem(windowsUdkTaskItem.get());
        if (nativeTaskItem) {
            HWND hWnd = GetWindowFromTaskItem(nativeTaskItem);
            if (hWnd) {
                DWORD processId = 0;
                GetWindowThreadProcessId(hWnd, &processId);
                return processId;
            }
        }
    }

    void* windowsUdkTaskGroup =
        GetWindowsUdkTaskGroupFromTaskListButton(element);
    if (windowsUdkTaskGroup) {
        void* nativeTaskGroup =
            GetNativeTaskGroupFromWindowsUdkTaskGroup(windowsUdkTaskGroup);
        if (nativeTaskGroup) {
            HDPA taskItemsArray = GetTaskItemsArray(nativeTaskGroup);
            if (taskItemsArray && DPA_GetPtrCount(taskItemsArray) > 0) {
                void* taskItem = DPA_GetPtr(taskItemsArray, 0);
                HWND hWnd = GetWindowFromTaskItem(taskItem);
                if (hWnd) {
                    DWORD processId = 0;
                    GetWindowThreadProcessId(hWnd, &processId);
                    return processId;
                }
            }
        }
    }

    return GetProcessIdFromTaskbarAutomationPeer(element);
}

struct VolumeTooltipState {
    Controls::Primitives::Popup popup = nullptr;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    bool vertical = false;
    // The cursor's monitor in root coordinates.
    winrt::Windows::Foundation::Rect monitorRect{};
    double cursorX = 0.0;
    double cursorY = 0.0;
    UINT_PTR hideTimer = 0;
};

// Released on the UI thread by HideVolumeTooltip.
[[clang::no_destroy]] VolumeTooltipState g_volumeTooltipState;

struct TaskbarFrameAncestorResult {
    FrameworkElement element = nullptr;
    bool isOverflowPopup = false;
};

TaskbarFrameAncestorResult FindTaskbarFrameAncestor(UIElement element) {
    auto parent = Media::VisualTreeHelper::GetParent(element);
    while (parent) {
        auto className = winrt::get_class_name(parent);
        if (className == L"Taskbar.TaskbarFrame") {
            return {parent.try_as<FrameworkElement>(), false};
        }
        if (className == L"Taskbar.FlyoutFrame") {
            return {parent.try_as<FrameworkElement>(), true};
        }
        parent = Media::VisualTreeHelper::GetParent(parent);
    }
    return {};
}

void CALLBACK HideVolumeTooltipTimerProc(HWND hwnd,
                                         UINT message,
                                         UINT_PTR idTimer,
                                         DWORD dwTime) {
    KillTimer(nullptr, g_volumeTooltipState.hideTimer);
    g_volumeTooltipState.hideTimer = 0;

    if (g_volumeTooltipState.popup) {
        g_volumeTooltipState.popup.IsOpen(false);
    }
}

constexpr int kTooltipOffset = 12;
constexpr int kTooltipOffsetTaskbarEdge = 4;

double GetRotationAngle(UIElement element) {
    auto transform = element.RenderTransform();
    if (!transform) {
        return 0.0;
    }

    if (auto rotateTransform = transform.try_as<Media::RotateTransform>()) {
        return rotateTransform.Angle();
    }

    if (auto transformGroup = transform.try_as<Media::TransformGroup>()) {
        for (auto child : transformGroup.Children()) {
            if (auto rotateTransform = child.try_as<Media::RotateTransform>()) {
                return rotateTransform.Angle();
            }
        }
    }

    return 0.0;
}

winrt::Windows::Foundation::Rect GetCursorMonitorRect(
    double cursorX,
    double cursorY,
    double rasterizationScale) {
    POINT pt;
    GetCursorPos(&pt);

    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST),
                   &monitorInfo);
    const RECT& rc = monitorInfo.rcMonitor;

    return {
        static_cast<float>(cursorX + (rc.left - pt.x) / rasterizationScale),
        static_cast<float>(cursorY + (rc.top - pt.y) / rasterizationScale),
        static_cast<float>((rc.right - rc.left) / rasterizationScale),
        static_cast<float>((rc.bottom - rc.top) / rasterizationScale),
    };
}

void UpdateTooltipPosition() {
    if (!g_volumeTooltipState.popup) {
        return;
    }

    auto popup = g_volumeTooltipState.popup;
    auto border = popup.Child().try_as<FrameworkElement>();
    double tooltipWidth = border ? border.ActualWidth() : 0;
    double tooltipHeight = border ? border.ActualHeight() : 0;

    double cursorX = g_volumeTooltipState.cursorX;
    double cursorY = g_volumeTooltipState.cursorY;
    const auto& monitorRect = g_volumeTooltipState.monitorRect;
    double monitorRight = monitorRect.X + monitorRect.Width;

    auto taskbarFrame = g_volumeTooltipState.taskbarFrame.get();
    if (!taskbarFrame) {
        double x = cursorX + kTooltipOffset;
        if (x + tooltipWidth > monitorRight) {
            x = cursorX - kTooltipOffset - tooltipWidth;
        }
        popup.HorizontalOffset(x);
        popup.VerticalOffset(cursorY - tooltipHeight / 2);
        return;
    }

    if (!g_volumeTooltipState.vertical) {
        auto transform = taskbarFrame.TransformToVisual(nullptr);
        auto frameOrigin = transform.TransformPoint({0, 0});

        double taskbarHeight = taskbarFrame.ActualHeight();
        popup.HorizontalOffset(cursorX + kTooltipOffset);
        popup.VerticalOffset(
            frameOrigin.Y +
            std::fmax((taskbarHeight - tooltipHeight) / 2,
                      static_cast<double>(kTooltipOffsetTaskbarEdge)));
    } else {
        bool dockedRight = cursorX > monitorRect.X + monitorRect.Width / 2;
        popup.HorizontalOffset(
            dockedRight ? monitorRight - kTooltipOffsetTaskbarEdge - tooltipWidth
                        : monitorRect.X + kTooltipOffsetTaskbarEdge);
        popup.VerticalOffset(cursorY + kTooltipOffset);
    }
}

void ShowVolumeTooltip(FrameworkElement taskbarFrame,
                       double cursorX,
                       double cursorY,
                       bool isOverflowPopup,
                       PCWSTR text) {
    auto xamlRoot = taskbarFrame ? taskbarFrame.XamlRoot() : nullptr;
    if (!xamlRoot) {
        return;
    }

    bool vertical = false;
    if (!isOverflowPopup) {
        auto xamlRootSize = xamlRoot.Size();
        auto xamlRootContent = xamlRoot.Content();
        vertical = xamlRootSize.Height > xamlRootSize.Width ||
                   (xamlRootContent &&
                    GetRotationAngle(xamlRootContent) != 0.0);
    }

    if (!g_volumeTooltipState.popup) {
        Controls::Border border;
        border.IsHitTestVisible(false);
        border.Padding(ThicknessHelper::FromLengths(12, 6, 12, 6));
        border.CornerRadius(CornerRadiusHelper::FromUniformRadius(4));

        Controls::TextBlock textBlock;
        textBlock.FontSize(12);
        border.Child(textBlock);

        Controls::Primitives::Popup popup;
        popup.IsHitTestVisible(false);
        if (isOverflowPopup || vertical) {
            popup.ShouldConstrainToRootBounds(false);
        }
        popup.Child(border);

        border.SizeChanged([](auto&&, auto&&) { UpdateTooltipPosition(); });

        g_volumeTooltipState.popup = popup;
    }

    g_volumeTooltipState.taskbarFrame =
        isOverflowPopup ? nullptr : taskbarFrame;
    g_volumeTooltipState.vertical = vertical;
    g_volumeTooltipState.monitorRect = GetCursorMonitorRect(
        cursorX, cursorY, xamlRoot.RasterizationScale());
    g_volumeTooltipState.cursorX = cursorX;
    g_volumeTooltipState.cursorY = cursorY;

    auto popup = g_volumeTooltipState.popup;
    auto border = popup.Child().try_as<Controls::Border>();

    if (auto textBlock = border.Child().try_as<Controls::TextBlock>()) {
        textBlock.Text(text);
    }

    winrt::Windows::UI::ViewManagement::UISettings uiSettings;
    auto accentColor = uiSettings.GetColorValue(
        winrt::Windows::UI::ViewManagement::UIColorType::Accent);
    border.Background(Media::SolidColorBrush(accentColor));

    if (auto textBlock = border.Child().try_as<Controls::TextBlock>()) {
        textBlock.Foreground(
            Media::SolidColorBrush(winrt::Windows::UI::Colors::White()));
    }

    popup.XamlRoot(xamlRoot);

    UpdateTooltipPosition();

    popup.IsOpen(true);

    if (g_volumeTooltipState.hideTimer) {
        KillTimer(nullptr, g_volumeTooltipState.hideTimer);
    }
    g_volumeTooltipState.hideTimer =
        SetTimer(nullptr, 0, 1000, HideVolumeTooltipTimerProc);
}

void HideVolumeTooltip() {
    if (g_volumeTooltipState.hideTimer) {
        KillTimer(nullptr, g_volumeTooltipState.hideTimer);
        g_volumeTooltipState.hideTimer = 0;
    }

    if (g_volumeTooltipState.popup) {
        g_volumeTooltipState.popup.IsOpen(false);
    }

    g_volumeTooltipState.popup = nullptr;
    g_volumeTooltipState.taskbarFrame = nullptr;
    g_volumeTooltipState.vertical = false;
    g_volumeTooltipState.monitorRect = {};
    g_volumeTooltipState.cursorX = 0.0;
}

void ShowVolumeResultTooltip(UIElement element,
                             Input::PointerRoutedEventArgs args,
                             std::optional<AppVolumeResult> volumeResult) {
    auto [taskbarFrame, isOverflowPopup] = FindTaskbarFrameAncestor(element);
    if (!taskbarFrame) {
        return;
    }

    auto point = args.GetCurrentPoint(taskbarFrame);
    auto transform = taskbarFrame.TransformToVisual(nullptr);
    auto rootPoint =
        transform.TransformPoint({static_cast<float>(point.Position().X),
                                  static_cast<float>(point.Position().Y)});
    double cursorX = rootPoint.X;
    double cursorY = rootPoint.Y;

    WCHAR tooltipText[64];
    if (!volumeResult) {
        wcscpy_s(tooltipText,
                 g_settings.terseFormat ? L"🔕" : L"No audio session");
    } else if (volumeResult->muted) {
        wcscpy_s(tooltipText, g_settings.terseFormat ? L"🔇" : L"Muted");
    } else {
        swprintf_s(tooltipText,
                   g_settings.terseFormat ? L"🔊 %d%%" : L"Volume: %d%%",
                   volumeResult->volume);
    }
    ShowVolumeTooltip(taskbarFrame, cursorX, cursorY, isOverflowPopup,
                      tooltipText);
}

#pragma endregion  // taskbar_identity_and_tooltip

#pragma region taskbar_frame_hittest

HWND FindBridgeAtPoint(HWND hRootWnd, POINT pt) {
    HWND hBridgeWnd = FindWindowEx(
        hRootWnd, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge",
        nullptr);
    HWND hFirstBridge = hBridgeWnd;
    while (hBridgeWnd) {
        RECT rcBridge;
        if (GetWindowRect(hBridgeWnd, &rcBridge) && PtInRect(&rcBridge, pt)) {
            return hBridgeWnd;
        }
        hBridgeWnd = FindWindowEx(
            hRootWnd, hBridgeWnd,
            L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
    }

    return hFirstBridge ? hFirstBridge : hRootWnd;
}

void RegisterTaskbarFrameIfNeeded(FrameworkElement const& taskbarFrame) {
    if (!taskbarFrame) {
        return;
    }

    try {
        void* frameKey = winrt::get_abi(taskbarFrame);
        auto knownIt = g_knownFramePtrs.find(frameKey);
        if (knownIt != g_knownFramePtrs.end()) {
            HWND hKnownRoot = knownIt->second;
            if (IsWindow(hKnownRoot)) {
                auto frameIt = g_taskbarFrames.find(hKnownRoot);
                if (frameIt != g_taskbarFrames.end() &&
                    frameIt->second.frame.get() == taskbarFrame) {
                    return;
                }
            }
        }

        DWORD msgPos = GetMessagePos();
        POINT pt = {GET_X_LPARAM(msgPos), GET_Y_LPARAM(msgPos)};
        HWND hPointWnd = WindowFromPoint(pt);
        HWND hRootWnd = hPointWnd ? GetAncestor(hPointWnd, GA_ROOT) : nullptr;
        if (!hRootWnd || !IsTaskbarWindow(hRootWnd)) {
            return;
        }

        g_taskbarFrames[hRootWnd] = {winrt::make_weak(taskbarFrame),
                                     FindBridgeAtPoint(hRootWnd, pt)};
        g_knownFramePtrs[frameKey] = hRootWnd;
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"RegisterTaskbarFrame failed: 0x%08X", err.code().value);
    }
}

bool IsElementInsideTaskListButton(DependencyObject element) {
    while (element) {
        auto className = winrt::get_class_name(element);
        if (className == L"Taskbar.TaskListButton") {
            return true;
        }
        if (className == L"Taskbar.TaskbarFrame" ||
            className == L"SystemTray.SystemTrayFrame") {
            break;
        }
        element = Media::VisualTreeHelper::GetParent(element);
    }

    return false;
}

std::optional<bool> IsPointOverTaskListButton(HWND hInputSiteWnd,
                                              HWND hRootWnd,
                                              POINT screenPt) {
    auto it = g_taskbarFrames.find(hRootWnd);
    if (it == g_taskbarFrames.end()) {
        return std::nullopt;
    }

    auto frame = it->second.frame.get();
    if (!frame) {
        return std::nullopt;
    }

    HWND hBridgeWnd = GetParent(hInputSiteWnd);
    if (!hBridgeWnd) {
        hBridgeWnd = hRootWnd;
    }

    // Separate tray-only bridge on multi-monitor setups cannot contain app
    // taskbar buttons.
    if (it->second.hBridgeWnd && hBridgeWnd != it->second.hBridgeWnd) {
        return false;
    }

    try {
        auto xamlRoot = frame.XamlRoot();
        if (!xamlRoot) {
            return std::nullopt;
        }

        auto rootContent = xamlRoot.Content();
        if (!rootContent) {
            return std::nullopt;
        }

        double scale = xamlRoot.RasterizationScale();
        if (scale <= 0.0) {
            scale = GetDpiForWindowWithFallback(hRootWnd) / 96.0;
        }

        RECT rcBridge;
        if (!GetWindowRect(hBridgeWnd, &rcBridge)) {
            return std::nullopt;
        }

        winrt::Windows::Foundation::Point dipPt{
            static_cast<float>((screenPt.x - rcBridge.left) / scale),
            static_cast<float>((screenPt.y - rcBridge.top) / scale)};

        auto elements = Media::VisualTreeHelper::FindElementsInHostCoordinates(
            dipPt, rootContent);
        for (const auto& el : elements) {
            if (IsElementInsideTaskListButton(el)) {
                return true;
            }
        }

        return false;
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"Hit-test failed: 0x%08X", err.code().value);
        return std::nullopt;
    }
}

void RemoveTrackedTaskbarFrame(HWND hWnd) {
    g_taskbarFrames.erase(hWnd);
    for (auto it = g_knownFramePtrs.begin(); it != g_knownFramePtrs.end();) {
        if (it->second == hWnd) {
            it = g_knownFramePtrs.erase(it);
        } else {
            ++it;
        }
    }
}

#pragma endregion  // taskbar_frame_hittest

#pragma region per_app_hooks

UINT ParseMuteButton(std::wstring_view value) {
    if (value == L"LEFT") return VK_LBUTTON;
    if (value == L"RIGHT") return VK_RBUTTON;
    if (value == L"MIDDLE") return VK_MBUTTON;
    if (value == L"MOUSE4") return VK_XBUTTON1;
    if (value == L"MOUSE5") return VK_XBUTTON2;
    return 0;
}

int ParseControlModifier(std::wstring_view value, int customKey) {
    if (value == L"NONE") return 0;
    if (value == L"CTRL") return VK_CONTROL;
    if (value == L"SHIFT") return VK_SHIFT;
    if (value == L"ALT") return VK_MENU;
    if (value == L"WIN") return VK_LWIN;
    if (value == L"MOUSE4") return VK_XBUTTON1;
    if (value == L"MOUSE5") return VK_XBUTTON2;
    if (value == L"CUSTOM" && customKey >= 1 && customKey <= 254) {
        return customKey;
    }
    return -1;
}

UINT PressedMouseButton(winrt::Windows::UI::Input::PointerUpdateKind kind) {
    using Kind = winrt::Windows::UI::Input::PointerUpdateKind;
    switch (kind) {
        case Kind::LeftButtonPressed: return VK_LBUTTON;
        case Kind::RightButtonPressed: return VK_RBUTTON;
        case Kind::MiddleButtonPressed: return VK_MBUTTON;
        case Kind::XButton1Pressed: return VK_XBUTTON1;
        case Kind::XButton2Pressed: return VK_XBUTTON2;
        default: return 0;
    }
}

bool ControlModifierIsDown(
    winrt::Windows::UI::Input::PointerPointProperties properties) {
    switch (g_settings.controlModifier) {
        case -1: return false;
        case 0: return true;
        case VK_LBUTTON: return properties.IsLeftButtonPressed();
        case VK_RBUTTON: return properties.IsRightButtonPressed();
        case VK_MBUTTON: return properties.IsMiddleButtonPressed();
        case VK_XBUTTON1: return properties.IsXButton1Pressed();
        case VK_XBUTTON2: return properties.IsXButton2Pressed();
        case VK_LWIN:
            return GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0;
        default: return GetKeyState(g_settings.controlModifier) < 0;
    }
}

bool IsMouseButtonModifier(int modifier) {
    return modifier == VK_LBUTTON || modifier == VK_RBUTTON ||
           modifier == VK_MBUTTON || modifier == VK_XBUTTON1 ||
           modifier == VK_XBUTTON2;
}

bool MatchesPerAppVolumeScroll(bool modifierDown) {
    return !g_settings.appScrollRequireModifier || modifierDown;
}

bool MatchesMuteGesture(winrt::Windows::UI::Input::PointerUpdateKind kind,
                        bool modifierDown) {
    if (!g_settings.enableAppMuteShortcut || !modifierDown) {
        return false;
    }
    if (g_settings.controlModifier == 0 &&
        (g_settings.muteButton == VK_LBUTTON ||
         g_settings.muteButton == VK_RBUTTON)) {
        return false;
    }
    UINT pressed = PressedMouseButton(kind);
    return pressed != 0 && pressed == g_settings.muteButton;
}

bool TryHandleMuteInput(UIElement element, Input::PointerRoutedEventArgs args) {
    if (!g_settings.enableAppMuteShortcut) {
        return false;
    }

    auto properties = args.GetCurrentPoint(element).Properties();
    if (!MatchesMuteGesture(properties.PointerUpdateKind(),
                            ControlModifierIsDown(properties))) {
        return false;
    }

    DWORD processId = GetProcessIdFromTaskListButton(element);
    if (!processId) {
        Wh_Log(L"Could not get process ID from taskbar button");
        return false;
    }

    Wh_Log(L"Configured mouse mute gesture: PID=%u", processId);
    auto muteResult = ToggleAppMute(processId);
    ShowVolumeResultTooltip(element, args, muteResult);
    args.Handled(true);
    return true;
}

using TaskbarFrame_OnPointerMoved_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original;
int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    try {
        FrameworkElement element = nullptr;
        ((IUnknown*)pThis)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(element));
        if (element &&
            winrt::get_class_name(element) == L"Taskbar.TaskbarFrame") {
            RegisterTaskbarFrameIfNeeded(element);
        }
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"TaskbarFrame_OnPointerMoved failed: 0x%08X", err.code().value);
    }

    return TaskbarFrame_OnPointerMoved_Original(pThis, pArgs);
}

using TaskListButton_OnPointerWheelChanged_t = int(WINAPI*)(void* pThis,
                                                            void* pArgs);
TaskListButton_OnPointerWheelChanged_t
    TaskListButton_OnPointerWheelChanged_Original;
int WINAPI TaskListButton_OnPointerWheelChanged_Hook(void* pThis, void* pArgs) {
    Wh_Log(L">");

    auto original = [=]() {
        return TaskListButton_OnPointerWheelChanged_Original(pThis, pArgs);
    };

    try {
        UIElement element = nullptr;
        ((IUnknown*)pThis)
            ->QueryInterface(winrt::guid_of<UIElement>(),
                             winrt::put_abi(element));
        if (!element) {
            return original();
        }

        auto className = winrt::get_class_name(element);
        if (className != L"Taskbar.TaskListButton") {
            return original();
        }

        if (g_inInputSitePointerWheel) {
            g_wheelTargetedTaskListButton = true;
        }

        auto [taskbarFrame, isOverflowPopup] =
            FindTaskbarFrameAncestor(element);
        if (!isOverflowPopup && taskbarFrame) {
            RegisterTaskbarFrameIfNeeded(taskbarFrame);
        }

        Input::PointerRoutedEventArgs args = nullptr;
        ((IUnknown*)pArgs)
            ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                             winrt::put_abi(args));
        if (!args) {
            return original();
        }

        auto properties = args.GetCurrentPoint(element).Properties();
        if (!MatchesPerAppVolumeScroll(ControlModifierIsDown(properties))) {
            args.Handled(true);
            return 0;
        }

        double delta = properties.MouseWheelDelta();
        if (!delta) {
            return original();
        }

        DWORD processId = GetProcessIdFromTaskListButton(element);
        if (!processId) {
            // Pinned non-running app: stay silent and do not change system
            // volume.
            Wh_Log(L"Taskbar button has no running PID; ignoring scroll");
            args.Handled(true);
            return 0;
        }

        Wh_Log(L"Per-app volume: PID=%u, delta=%f", processId, delta);

        int step = g_settings.appVolumeChangeStep;
        if (step <= 0) {
            step = 5;
        }
        float volumeChange = (float)delta * step * (0.01f / WHEEL_DELTA);

        auto volumeResult = AdjustAppVolume(processId, volumeChange);
        if (volumeResult || g_settings.showNoAudioSessionTooltip) {
            ShowVolumeResultTooltip(element, args, volumeResult);
        }

        args.Handled(true);
        return 0;
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"TaskListButton_OnPointerWheelChanged failed: 0x%08X",
               err.code().value);
        return original();
    }
}

using TaskListButton_OnPointerExited_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskListButton_OnPointerExited_t TaskListButton_OnPointerExited_Original;
int WINAPI TaskListButton_OnPointerExited_Hook(void* pThis, void* pArgs) {
    Wh_Log(L">");

    auto original = [=]() {
        return TaskListButton_OnPointerExited_Original(pThis, pArgs);
    };

    try {
        UIElement element = nullptr;
        ((IUnknown*)pThis)
            ->QueryInterface(winrt::guid_of<UIElement>(),
                             winrt::put_abi(element));
        if (!element) {
            return original();
        }

        auto className = winrt::get_class_name(element);
        if (className != L"Taskbar.TaskListButton") {
            return original();
        }

        HideVolumeTooltip();
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"TaskListButton_OnPointerExited failed: 0x%08X",
               err.code().value);
    }

    return original();
}

using TaskListButton_OnPointerMoved_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskListButton_OnPointerMoved_t TaskListButton_OnPointerMoved_Original;
int WINAPI TaskListButton_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    auto original = [=]() {
        return TaskListButton_OnPointerMoved_Original(pThis, pArgs);
    };

    try {
        bool needFrameRegistration = g_taskbarFrames.empty();
        bool needChordMuteCheck =
            g_settings.enableAppMuteShortcut &&
            IsMouseButtonModifier(g_settings.controlModifier);
        bool tooltipOpen =
            g_volumeTooltipState.popup && g_volumeTooltipState.popup.IsOpen();
        if (!needFrameRegistration && !needChordMuteCheck && !tooltipOpen) {
            return original();
        }

        UIElement element = nullptr;
        ((IUnknown*)pThis)
            ->QueryInterface(winrt::guid_of<UIElement>(),
                             winrt::put_abi(element));
        if (!element) {
            return original();
        }

        auto className = winrt::get_class_name(element);
        if (className != L"Taskbar.TaskListButton") {
            return original();
        }

        if (needFrameRegistration) {
            auto [taskbarFrame, isOverflowPopup] =
                FindTaskbarFrameAncestor(element);
            if (!isOverflowPopup && taskbarFrame) {
                RegisterTaskbarFrameIfNeeded(taskbarFrame);
            }
        }

        if (!needChordMuteCheck && !tooltipOpen) {
            return original();
        }

        Input::PointerRoutedEventArgs args = nullptr;
        ((IUnknown*)pArgs)
            ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                             winrt::put_abi(args));
        if (!args) {
            return original();
        }

        if (needChordMuteCheck && TryHandleMuteInput(element, args)) {
            return 0;
        }

        if (!tooltipOpen) {
            return original();
        }

        auto ancestorFrame = FindTaskbarFrameAncestor(element).element;
        if (ancestorFrame) {
            auto point = args.GetCurrentPoint(ancestorFrame);
            auto transform = ancestorFrame.TransformToVisual(nullptr);
            auto rootPoint = transform.TransformPoint(
                {static_cast<float>(point.Position().X),
                 static_cast<float>(point.Position().Y)});
            g_volumeTooltipState.cursorX = rootPoint.X;
            g_volumeTooltipState.cursorY = rootPoint.Y;
        }

        UpdateTooltipPosition();
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"TaskListButton_OnPointerMoved failed: 0x%08X",
               err.code().value);
    }

    return original();
}

using TaskListButton_OnPointerPressed_t = int(WINAPI*)(void* pThis,
                                                       void* pArgs);
TaskListButton_OnPointerPressed_t TaskListButton_OnPointerPressed_Original;
int WINAPI TaskListButton_OnPointerPressed_Hook(void* pThis, void* pArgs) {
    Wh_Log(L">");

    auto original = [=]() {
        return TaskListButton_OnPointerPressed_Original(pThis, pArgs);
    };

    if (!g_settings.enableAppMuteShortcut) {
        return original();
    }

    try {
        UIElement element = nullptr;
        ((IUnknown*)pThis)
            ->QueryInterface(winrt::guid_of<UIElement>(),
                             winrt::put_abi(element));
        if (!element) {
            return original();
        }

        auto className = winrt::get_class_name(element);
        if (className != L"Taskbar.TaskListButton") {
            return original();
        }

        Input::PointerRoutedEventArgs args = nullptr;
        ((IUnknown*)pArgs)
            ->QueryInterface(winrt::guid_of<Input::PointerRoutedEventArgs>(),
                             winrt::put_abi(args));
        if (!args) {
            return original();
        }

        return TryHandleMuteInput(element, args) ? 0 : original();
    } catch (winrt::hresult_error const& err) {
        Wh_Log(L"TaskListButton_OnPointerPressed failed: 0x%08X",
               err.code().value);
        return original();
    }
}

#pragma endregion  // per_app_hooks

#pragma region sndvol_win11

UINT g_uShellHookMsg = RegisterWindowMessage(L"SHELLHOOK");
DWORD g_lastScrollTime;
short g_lastScrollDeltaRemainder;

bool PostAppCommand(SHORT appCommand, int count) {
    if (!g_hTaskbarWnd) {
        return false;
    }

    HWND hReBarWindow32 =
        FindWindowEx(g_hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
    if (!hReBarWindow32) {
        return false;
    }

    HWND hMSTaskSwWClass =
        FindWindowEx(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
    if (!hMSTaskSwWClass) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        PostMessage(hMSTaskSwWClass, g_uShellHookMsg, HSHELL_APPCOMMAND,
                    MAKELPARAM(0, appCommand));
    }

    return true;
}

bool Win11IndicatorAdjustVolumeLevelWithMouseWheel(short delta) {
    BOOL muted;
    if (g_settings.noAutomaticMuteToggle && IsVolMuted(&muted) && muted) {
        return true;
    }

    if (GetTickCount() - g_lastScrollTime < 1000 * 5) {
        delta += g_lastScrollDeltaRemainder;
    }

    int clicks = delta / WHEEL_DELTA;
    Wh_Log(L"%d clicks (delta=%d)", clicks, delta);

    if (clicks) {
        SHORT appCommand = APPCOMMAND_VOLUME_UP;
        if (clicks < 0) {
            clicks = -clicks;
            appCommand = APPCOMMAND_VOLUME_DOWN;
        }

        if (g_settings.systemVolumeChangeStep) {
            int stepMultiplier = g_settings.systemVolumeChangeStep / 2;
            if (stepMultiplier < 1) {
                stepMultiplier = 1;
            }
            clicks *= stepMultiplier;
        }

        if (clicks > 1) {
            AddMasterVolumeLevelScalar(
                (appCommand == APPCOMMAND_VOLUME_UP ? 0.02f : -0.02f) *
                (float)(clicks - 1));
        }

        if (!PostAppCommand(appCommand, 1)) {
            return false;
        }
    }

    g_lastScrollTime = GetTickCount();
    g_lastScrollDeltaRemainder = delta % WHEEL_DELTA;

    return true;
}

#pragma endregion  // sndvol_win11

#pragma region sndvol

BOOL OpenScrollSndVol(WPARAM wParam, LPARAM lMousePosParam);
void SetSndVolTimer();
void KillSndVolTimer();
void CleanupSndVol();

static BOOL AdjustVolumeLevelWithMouseWheel(int nWheelDelta, int nStep);
static BOOL OpenScrollSndVolInternal(WPARAM wParam,
                                     LPARAM lMousePosParam,
                                     HWND hVolumeAppWnd,
                                     BOOL* pbOpened);
static BOOL ValidateSndVolProcess();
static BOOL ValidateSndVolWnd();
static void CALLBACK CloseSndVolTimerProc(HWND hWnd,
                                          UINT uMsg,
                                          UINT_PTR idEvent,
                                          DWORD dwTime);
static HWND GetSndVolDlg(HWND hVolumeAppWnd);
static BOOL CALLBACK EnumThreadFindSndVolWnd(HWND hWnd, LPARAM lParam);
static BOOL IsSndVolWndInitialized(HWND hWnd);
static BOOL MoveSndVolCenterMouse(HWND hWnd);

static BOOL CanUseModernIndicator();
static BOOL ShowSndVolModernIndicator();
static BOOL HideSndVolModernIndicator();
static void EndSndVolModernIndicatorSession();
static HWND GetOpenSndVolModernIndicatorWnd();
static HWND GetSndVolTrayControlWnd();
static BOOL CALLBACK EnumThreadFindSndVolTrayControlWnd(HWND hWnd,
                                                        LPARAM lParam);

static HANDLE hSndVolProcess;
static HWND hSndVolWnd;
static UINT_PTR nCloseSndVolTimer;
static int nCloseSndVolTimerCount;
static HWND hSndVolModernPreviousForegroundWnd;
static BOOL bSndVolModernLaunched;
static BOOL bSndVolModernAppeared;

BOOL OpenScrollSndVol(WPARAM wParam, LPARAM lMousePosParam) {
    HANDLE hMutex;
    HWND hVolumeAppWnd;
    DWORD dwProcessId;
    WCHAR szSndVolPath[MAX_PATH];
    WCHAR szCommandLine[MAX_PATH + 32];
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    if (g_settings.volumeIndicator == VolumeIndicator::Win11 &&
        g_nWinVersion >= WIN_VERSION_11_22H2) {
        return Win11IndicatorAdjustVolumeLevelWithMouseWheel(
            GET_WHEEL_DELTA_WPARAM(wParam));
    }

    if (g_settings.volumeIndicator == VolumeIndicator::None) {
        return AdjustVolumeLevelWithMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam),
                                               0);
    }

    if (CanUseModernIndicator()) {
        if (!AdjustVolumeLevelWithMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam),
                                             0)) {
            return FALSE;
        }

        ShowSndVolModernIndicator();
        SetSndVolTimer();
        return TRUE;
    }

    if (!IsDefaultAudioEndpointAvailable()) {
        return FALSE;
    }

    if (!AdjustVolumeLevelWithMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam), 0)) {
        return FALSE;
    }

    if (ValidateSndVolProcess()) {
        if (WaitForInputIdle(hSndVolProcess, 0) == 0) {
            if (ValidateSndVolWnd()) {
                return FALSE;
            }

            hVolumeAppWnd = FindWindow(L"Windows Volume App Window",
                                       L"Windows Volume App Window");
            if (hVolumeAppWnd) {
                GetWindowThreadProcessId(hVolumeAppWnd, &dwProcessId);

                if (GetProcessId(hSndVolProcess) == dwProcessId) {
                    BOOL bOpened;
                    if (OpenScrollSndVolInternal(wParam, lMousePosParam,
                                                 hVolumeAppWnd, &bOpened)) {
                        if (bOpened) {
                            SetSndVolTimer();
                        }

                        return bOpened;
                    }
                }
            }
        }

        return FALSE;
    }

    hMutex = OpenMutex(SYNCHRONIZE, FALSE, L"Windows Volume App Window");
    if (hMutex) {
        CloseHandle(hMutex);

        hVolumeAppWnd = FindWindow(L"Windows Volume App Window",
                                   L"Windows Volume App Window");
        if (hVolumeAppWnd) {
            GetWindowThreadProcessId(hVolumeAppWnd, &dwProcessId);

            hSndVolProcess =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE,
                            FALSE, dwProcessId);
            if (hSndVolProcess) {
                if (WaitForInputIdle(hSndVolProcess, 0) == 0) {
                    if (ValidateSndVolWnd()) {
                        return FALSE;
                    }

                    BOOL bOpened;
                    if (OpenScrollSndVolInternal(wParam, lMousePosParam,
                                                 hVolumeAppWnd, &bOpened)) {
                        if (bOpened) {
                            SetSndVolTimer();
                        }

                        return bOpened;
                    }
                }
            }
        }

        return FALSE;
    }

    UINT sysDirLen = GetSystemDirectoryW(szSndVolPath, ARRAYSIZE(szSndVolPath));
    if (sysDirLen == 0 || sysDirLen >= ARRAYSIZE(szSndVolPath) - 12) {
        return FALSE;
    }
    if (szSndVolPath[sysDirLen - 1] == L'\\') {
        sysDirLen--;
    }
    if (swprintf_s(szSndVolPath + sysDirLen,
                   ARRAYSIZE(szSndVolPath) - sysDirLen,
                   L"\\SndVol.exe") < 0) {
        return FALSE;
    }
    if (swprintf_s(szCommandLine, ARRAYSIZE(szCommandLine), L"\"%s\" -f %u",
                   szSndVolPath, (DWORD)lMousePosParam) < 0) {
        return FALSE;
    }

    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);

    if (!CreateProcessW(szSndVolPath, szCommandLine, NULL, NULL, FALSE,
                        ABOVE_NORMAL_PRIORITY_CLASS | CREATE_SUSPENDED, NULL,
                        NULL, &si, &pi)) {
        return FALSE;
    }

    if (g_nExplorerVersion <= WIN_VERSION_7) {
        SendMessage(g_hTaskbarWnd, WM_USER + 12, 0, 0);
    }

    AllowSetForegroundWindow(pi.dwProcessId);
    ResumeThread(pi.hThread);

    CloseHandle(pi.hThread);
    hSndVolProcess = pi.hProcess;

    SetSndVolTimer();

    return TRUE;
}

void SetSndVolTimer() {
    nCloseSndVolTimer =
        SetTimer(NULL, nCloseSndVolTimer, 100, CloseSndVolTimerProc);
    nCloseSndVolTimerCount = 0;
}

void KillSndVolTimer() {
    if (nCloseSndVolTimer != 0) {
        KillTimer(NULL, nCloseSndVolTimer);
        nCloseSndVolTimer = 0;
    }
}

void CleanupSndVol() {
    KillSndVolTimer();

    if (hSndVolProcess) {
        CloseHandle(hSndVolProcess);
        hSndVolProcess = NULL;
        hSndVolWnd = NULL;
    }
}

static BOOL AdjustVolumeLevelWithMouseWheel(int nWheelDelta, int nStep) {
    if (!nStep) {
        nStep = g_settings.systemVolumeChangeStep;
        if (nStep <= 0) {
            nStep = 2;
        }
    }

    return AddMasterVolumeLevelScalar((float)nWheelDelta * nStep *
                                      ((float)0.01 / 120));
}

static BOOL OpenScrollSndVolInternal(WPARAM wParam,
                                     LPARAM lMousePosParam,
                                     HWND hVolumeAppWnd,
                                     BOOL* pbOpened) {
    HWND hSndVolDlg = GetSndVolDlg(hVolumeAppWnd);
    if (hSndVolDlg) {
        if (GetWindowTextLength(hSndVolDlg) == 0) {
            if (IsSndVolWndInitialized(hSndVolDlg) &&
                MoveSndVolCenterMouse(hSndVolDlg)) {
                if (g_nExplorerVersion <= WIN_VERSION_7) {
                    SendMessage(g_hTaskbarWnd, WM_USER + 12, 0, 0);
                }

                SetForegroundWindow(hVolumeAppWnd);
                PostMessage(hVolumeAppWnd, WM_USER + 35, 0, 0);

                *pbOpened = TRUE;
                return TRUE;
            }
        } else if (IsWindowVisible(hSndVolDlg)) {
            if (g_nExplorerVersion <= WIN_VERSION_7) {
                SendMessage(g_hTaskbarWnd, WM_USER + 12, 0, 0);
            }

            SetForegroundWindow(hVolumeAppWnd);
            PostMessage(hVolumeAppWnd, WM_USER + 35, 0, 0);

            *pbOpened = FALSE;
            return TRUE;
        }
    }

    return FALSE;
}

static BOOL ValidateSndVolProcess() {
    if (!hSndVolProcess) {
        return FALSE;
    }

    if (WaitForSingleObject(hSndVolProcess, 0) != WAIT_TIMEOUT) {
        CloseHandle(hSndVolProcess);
        hSndVolProcess = NULL;
        hSndVolWnd = NULL;

        return FALSE;
    }

    return TRUE;
}

static BOOL ValidateSndVolWnd() {
    HWND hForegroundWnd = GetForegroundWindow();

    if (hSndVolWnd == hForegroundWnd) {
        return TRUE;
    }

    DWORD dwProcessId;
    GetWindowThreadProcessId(hForegroundWnd, &dwProcessId);

    if (GetProcessId(hSndVolProcess) == dwProcessId) {
        WCHAR szClass[sizeof("#32770") + 1];
        GetClassName(hForegroundWnd, szClass, sizeof("#32770") + 1);

        if (lstrcmp(szClass, L"#32770") == 0) {
            hSndVolWnd = hForegroundWnd;
            return TRUE;
        }
    }

    hSndVolWnd = NULL;
    return FALSE;
}

static void CALLBACK CloseSndVolTimerProc(HWND hWnd,
                                          UINT uMsg,
                                          UINT_PTR idEvent,
                                          DWORD dwTime) {
    if (CanUseModernIndicator()) {
        HWND hSndVolModernIndicatorWnd = GetOpenSndVolModernIndicatorWnd();
        if (!bSndVolModernAppeared) {
            if (hSndVolModernIndicatorWnd) {
                bSndVolModernAppeared = TRUE;
                nCloseSndVolTimerCount = 1;

                if (g_nWinVersion >= WIN_VERSION_11_21H2) {
                    PostMessage(hSndVolModernIndicatorWnd, WM_ACTIVATE,
                                MAKEWPARAM(WA_INACTIVE, FALSE), 0);
                }

                return;
            } else {
                nCloseSndVolTimerCount++;
                if (nCloseSndVolTimerCount < 10) {
                    return;
                }
            }
        } else {
            if (hSndVolModernIndicatorWnd) {
                POINT pt;
                GetCursorPos(&pt);
                HWND hPointWnd = GetAncestor(WindowFromPoint(pt), GA_ROOT);

                if (!hPointWnd) {
                    nCloseSndVolTimerCount++;
                } else if (hPointWnd == hSndVolModernIndicatorWnd) {
                    nCloseSndVolTimerCount = 0;
                } else if (IsTaskbarWindow(hPointWnd) &&
                           IsPointInsideScrollArea(hPointWnd, pt)) {
                    nCloseSndVolTimerCount = 0;
                } else {
                    nCloseSndVolTimerCount++;
                }

                if (nCloseSndVolTimerCount < 10) {
                    return;
                }

                HideSndVolModernIndicator();
            }
        }

        EndSndVolModernIndicatorSession();
    } else {
        if (ValidateSndVolProcess()) {
            if (WaitForInputIdle(hSndVolProcess, 0) != 0) {
                return;
            }

            if (ValidateSndVolWnd()) {
                POINT pt;
                GetCursorPos(&pt);
                HWND hPointWnd = GetAncestor(WindowFromPoint(pt), GA_ROOT);

                if (!hPointWnd) {
                    nCloseSndVolTimerCount++;
                } else if (hPointWnd == hSndVolWnd) {
                    nCloseSndVolTimerCount = 0;
                } else if (IsTaskbarWindow(hPointWnd) &&
                           IsPointInsideScrollArea(hPointWnd, pt)) {
                    nCloseSndVolTimerCount = 0;
                } else {
                    nCloseSndVolTimerCount++;
                }

                if (nCloseSndVolTimerCount < 10) {
                    return;
                }

                if (hPointWnd != hSndVolWnd) {
                    PostMessage(hSndVolWnd, WM_ACTIVATE,
                                MAKEWPARAM(WA_INACTIVE, FALSE), (LPARAM)NULL);
                }
            }
        }
    }

    KillTimer(NULL, nCloseSndVolTimer);
    nCloseSndVolTimer = 0;
}

static HWND GetSndVolDlg(HWND hVolumeAppWnd) {
    HWND hWnd = NULL;
    EnumThreadWindows(GetWindowThreadProcessId(hVolumeAppWnd, NULL),
                      EnumThreadFindSndVolWnd, (LPARAM)&hWnd);
    return hWnd;
}

static BOOL CALLBACK EnumThreadFindSndVolWnd(HWND hWnd, LPARAM lParam) {
    WCHAR szClass[16];

    GetClassName(hWnd, szClass, _countof(szClass));
    if (lstrcmp(szClass, L"#32770") == 0) {
        *(HWND*)lParam = hWnd;
        return FALSE;
    }

    return TRUE;
}

static BOOL IsSndVolWndInitialized(HWND hWnd) {
    HWND hChildDlg = FindWindowEx(hWnd, NULL, L"#32770", NULL);
    if (!hChildDlg) {
        return FALSE;
    }

    if (!(GetWindowLong(hChildDlg, GWL_STYLE) & WS_VISIBLE)) {
        return FALSE;
    }

    return TRUE;
}

static BOOL MoveSndVolCenterMouse(HWND hWnd) {
    NOTIFYICONIDENTIFIER notifyiconidentifier;
    BOOL bCompositionEnabled;
    POINT pt;
    SIZE size;
    RECT rc, rcExclude, rcInflate;
    int nInflate;

    ZeroMemory(&notifyiconidentifier, sizeof(NOTIFYICONIDENTIFIER));
    notifyiconidentifier.cbSize = sizeof(NOTIFYICONIDENTIFIER);
    memcpy(&notifyiconidentifier.guidItem,
           "\x73\xAE\x20\x78\xE3\x23\x29\x42\x82\xC1\xE4\x1C\xB6\x7D\x5B\x9C",
           sizeof(GUID));

    if (Shell_NotifyIconGetRect(&notifyiconidentifier, &rcExclude) != S_OK) {
        SetRectEmpty(&rcExclude);
    }

    GetCursorPos(&pt);
    GetWindowRect(hWnd, &rc);

    nInflate = 0;

    if (DwmIsCompositionEnabled(&bCompositionEnabled) == S_OK &&
        bCompositionEnabled) {
        memcpy(
            &notifyiconidentifier.guidItem,
            "\x43\x65\x4B\x96\xAD\xBB\xEE\x44\x84\x8A\x3A\x95\xD8\x59\x51\xEA",
            sizeof(GUID));

        if (Shell_NotifyIconGetRect(&notifyiconidentifier, &rcInflate) ==
            S_OK) {
            nInflate = rcInflate.bottom - rcInflate.top;
            InflateRect(&rc, nInflate, nInflate);
        }
    }

    size.cx = rc.right - rc.left;
    size.cy = rc.bottom - rc.top;

    if (!CalculatePopupWindowPosition(
            &pt, &size,
            TPM_CENTERALIGN | TPM_VCENTERALIGN | TPM_VERTICAL | TPM_WORKAREA,
            &rcExclude, &rc)) {
        return FALSE;
    }

    SetWindowPos(
        hWnd, NULL, rc.left + nInflate, rc.top + nInflate, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);

    return TRUE;
}

static BOOL CanUseModernIndicator() {
    if (g_nWinVersion < WIN_VERSION_10_T1 ||
        g_settings.volumeIndicator == VolumeIndicator::Classic) {
        return FALSE;
    }

    DWORD dwEnabled = 1;
    DWORD dwValueSize = sizeof(dwEnabled);
    DWORD dwError = RegGetValue(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\MTCUVC",
        L"EnableMTCUVC", RRF_RT_REG_DWORD, NULL, &dwEnabled, &dwValueSize);

    if (!dwError) {
        Wh_Log(L"%u", dwError);
    }

    return dwEnabled != 0;
}

static BOOL ShowSndVolModernIndicator() {
    if (bSndVolModernLaunched) {
        return TRUE;
    }

    HWND hSndVolModernIndicatorWnd = GetOpenSndVolModernIndicatorWnd();
    if (hSndVolModernIndicatorWnd) {
        return TRUE;
    }

    HWND hForegroundWnd = GetForegroundWindow();
    if (hForegroundWnd && hForegroundWnd != g_hTaskbarWnd) {
        hSndVolModernPreviousForegroundWnd = hForegroundWnd;
    }

    HWND hSndVolTrayControlWnd = GetSndVolTrayControlWnd();
    if (!hSndVolTrayControlWnd) {
        return FALSE;
    }

    if (!PostMessage(hSndVolTrayControlWnd, 0x460, 0,
                     MAKELPARAM(NIN_SELECT, 100))) {
        return FALSE;
    }

    bSndVolModernLaunched = TRUE;
    return TRUE;
}

static BOOL HideSndVolModernIndicator() {
    HWND hSndVolModernIndicatorWnd = GetOpenSndVolModernIndicatorWnd();
    if (hSndVolModernIndicatorWnd) {
        if (!hSndVolModernPreviousForegroundWnd ||
            !SetForegroundWindow(hSndVolModernPreviousForegroundWnd)) {
            SetForegroundWindow(g_hTaskbarWnd);
        }
    }

    return TRUE;
}

static void EndSndVolModernIndicatorSession() {
    hSndVolModernPreviousForegroundWnd = NULL;
    bSndVolModernLaunched = FALSE;
    bSndVolModernAppeared = FALSE;
}

static HWND GetOpenSndVolModernIndicatorWnd() {
    HWND hForegroundWnd = GetForegroundWindow();
    if (!hForegroundWnd) {
        return NULL;
    }

    WCHAR szBuffer[32];
    if (!GetClassName(hForegroundWnd, szBuffer, 32) ||
        wcscmp(szBuffer, L"Windows.UI.Core.CoreWindow") != 0) {
        return NULL;
    }

    WCHAR szVerifyPropName[sizeof(
        "ApplicationView_CustomWindowTitle#1234567890#MtcUvc")];
    if (swprintf_s(szVerifyPropName, ARRAYSIZE(szVerifyPropName),
                   L"ApplicationView_CustomWindowTitle#%u#MtcUvc",
                   (DWORD)(DWORD_PTR)hForegroundWnd) < 0) {
        return NULL;
    }

    SetLastError(0);
    GetProp(hForegroundWnd, szVerifyPropName);
    if (GetLastError() != 0) {
        return NULL;
    }

    return hForegroundWnd;
}

static HWND GetSndVolTrayControlWnd() {
    HWND hBluetoothNotificationWnd =
        FindWindow(L"BluetoothNotificationAreaIconWindowClass", NULL);
    if (!hBluetoothNotificationWnd) {
        return NULL;
    }

    HWND hWnd = NULL;
    EnumThreadWindows(GetWindowThreadProcessId(hBluetoothNotificationWnd, NULL),
                      EnumThreadFindSndVolTrayControlWnd, (LPARAM)&hWnd);
    return hWnd;
}

static BOOL CALLBACK EnumThreadFindSndVolTrayControlWnd(HWND hWnd,
                                                        LPARAM lParam) {
    HMODULE hInstance = (HMODULE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    if (hInstance && hInstance == GetModuleHandle(L"sndvolsso.dll")) {
        *(HWND*)lParam = hWnd;
        return FALSE;
    }

    return TRUE;
}

#pragma endregion  // sndvol

#pragma region system_wheel_and_hooks

bool OnSystemVolumeMouseWheel(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    if (GetCapture()) {
        return false;
    }

    if (g_settings.systemScrollRequireCtrl && GetKeyState(VK_CONTROL) >= 0) {
        return false;
    }

    POINT pt;
    pt.x = GET_X_LPARAM(lParam);
    pt.y = GET_Y_LPARAM(lParam);

    if (!IsPointInsideScrollArea(hWnd, pt)) {
        return false;
    }

    INPUT input;
    ZeroMemory(&input, sizeof(INPUT));
    SendInput(1, &input, sizeof(INPUT));

    OpenScrollSndVol(wParam, lParam);

    return true;
}

LRESULT CALLBACK TaskbarWindowSubclassProc(_In_ HWND hWnd,
                                           _In_ UINT uMsg,
                                           _In_ WPARAM wParam,
                                           _In_ LPARAM lParam,
                                           _In_ DWORD_PTR dwRefData) {
    LRESULT result = 0;

    switch (uMsg) {
        case WM_COPYDATA: {
            result = DefSubclassProc(hWnd, uMsg, wParam, lParam);

            typedef struct _notifyiconidentifier_internal {
                DWORD dwMagic;
                DWORD dwRequest;
                DWORD cbSize;
                DWORD hWndHigh;
                DWORD hWndLow;
                UINT uID;
                GUID guidItem;
            } NOTIFYICONIDENTIFIER_INTERNAL;

            COPYDATASTRUCT* p_copydata = (COPYDATASTRUCT*)lParam;

            if (result == 0 && p_copydata->dwData == 0x03 &&
                p_copydata->cbData == sizeof(NOTIFYICONIDENTIFIER_INTERNAL)) {
                NOTIFYICONIDENTIFIER_INTERNAL* p_icon_ident =
                    (NOTIFYICONIDENTIFIER_INTERNAL*)p_copydata->lpData;
                if (p_icon_ident->dwMagic == 0x34753423 &&
                    (p_icon_ident->dwRequest == 0x01 ||
                     p_icon_ident->dwRequest == 0x02) &&
                    p_icon_ident->cbSize == 0x20 &&
                    memcmp(&p_icon_ident->guidItem,
                           "\x73\xAE\x20\x78\xE3\x23\x29\x42\x82\xC1\xE4"
                           "\x1C\xB6\x7D\x5B\x9C",
                           sizeof(GUID)) == 0) {
                    RECT rc;
                    GetWindowRect(hWnd, &rc);

                    if (p_icon_ident->dwRequest == 0x01) {
                        result = MAKEWORD(rc.left, rc.top);
                    } else {
                        result =
                            MAKEWORD(rc.right - rc.left, rc.bottom - rc.top);
                    }
                }
            }
            break;
        }

        case WM_MOUSEWHEEL:
            if (g_nExplorerVersion < WIN_VERSION_11_21H2 &&
                OnSystemVolumeMouseWheel(hWnd, wParam, lParam)) {
                result = 0;
            } else {
                result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }
            break;

        case WM_NCDESTROY:
            result = DefSubclassProc(hWnd, uMsg, wParam, lParam);

            RemoveTrackedTaskbarFrame(hWnd);
            if (hWnd != g_hTaskbarWnd) {
                std::lock_guard<std::mutex> lock(
                    g_secondaryTaskbarWindowsMutex);
                g_secondaryTaskbarWindows.erase(hWnd);
            }
            break;

        default:
            if (uMsg == g_scrollAnywhereMsg) {
                if (LOWORD(wParam) == 1) {
                    AdjustVolumeLevelWithMouseWheel(
                        GET_WHEEL_DELTA_WPARAM(wParam), 0);
                } else {
                    OpenScrollSndVol(wParam, lParam);
                }
                result = 0;
            } else {
                result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            }
            break;
    }

    return result;
}

WNDPROC InputSiteWindowProc_Original;
LRESULT CALLBACK InputSiteWindowProc_Hook(HWND hWnd,
                                          UINT uMsg,
                                          WPARAM wParam,
                                          LPARAM lParam) {
    if (uMsg == WM_POINTERWHEEL) {
        HWND hRootWnd = GetAncestor(hWnd, GA_ROOT);
        if (IsTaskbarWindow(hRootWnd)) {
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            auto overApp = IsPointOverTaskListButton(hWnd, hRootWnd, pt);
            if (overApp.has_value()) {
                if (*overApp) {
                    // Cursor is over a taskbar app button: let XAML route it
                    // to TaskListButton_OnPointerWheelChanged_Hook and never
                    // adjust system volume.
                    return InputSiteWindowProc_Original(hWnd, uMsg, wParam,
                                                        lParam);
                }

                // Cursor is over non-app taskbar space: adjust system volume
                // and swallow WM_POINTERWHEEL so Windows' built-in tray scroll
                // does not double-step.
                if (OnSystemVolumeMouseWheel(hRootWnd, wParam, lParam)) {
                    return 0;
                }
                return InputSiteWindowProc_Original(hWnd, uMsg, wParam, lParam);
            }

            // Synchronous fallback before the first TaskbarFrame pointer event
            // registers the frame after mod load.
            g_inInputSitePointerWheel = true;
            g_wheelTargetedTaskListButton = false;
            LRESULT res =
                InputSiteWindowProc_Original(hWnd, uMsg, wParam, lParam);
            bool targetedApp = g_wheelTargetedTaskListButton;
            g_inInputSitePointerWheel = false;

            if (!targetedApp) {
                OnSystemVolumeMouseWheel(hRootWnd, wParam, lParam);
            }
            return res;
        }
    }

    return InputSiteWindowProc_Original(hWnd, uMsg, wParam, lParam);
}

void SubclassTaskbarWindow(HWND hWnd) {
    WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd,
                                                  TaskbarWindowSubclassProc, 0);
}

void UnsubclassTaskbarWindow(HWND hWnd) {
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd,
                                                     TaskbarWindowSubclassProc);
}

void HandleIdentifiedInputSiteWindow(HWND hWnd) {
    if (!g_dwTaskbarThreadId ||
        GetWindowThreadProcessId(hWnd, nullptr) != g_dwTaskbarThreadId) {
        return;
    }

    HWND hParentWnd = GetParent(hWnd);
    WCHAR szClassName[64];
    if (!hParentWnd ||
        !GetClassName(hParentWnd, szClassName, ARRAYSIZE(szClassName)) ||
        _wcsicmp(szClassName,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") != 0) {
        return;
    }

    hParentWnd = GetParent(hParentWnd);
    if (!hParentWnd || !IsTaskbarWindow(hParentWnd)) {
        return;
    }

    auto wndProc = (WNDPROC)GetWindowLongPtr(hWnd, GWLP_WNDPROC);
    WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook,
                                   &InputSiteWindowProc_Original);

    if (g_initialized) {
        Wh_ApplyHookOperations();
    }

    Wh_Log(L"Hooked InputSite wndproc %p", wndProc);
    g_inputSiteProcHooked = true;
}

void HandleIdentifiedTaskbarWindow(HWND hWnd) {
    g_hTaskbarWnd = hWnd;
    g_dwTaskbarThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    SubclassTaskbarWindow(hWnd);
    std::vector<HWND> secondaryWindows;
    {
        std::lock_guard<std::mutex> lock(g_secondaryTaskbarWindowsMutex);
        secondaryWindows.assign(g_secondaryTaskbarWindows.begin(),
                                g_secondaryTaskbarWindows.end());
    }
    for (HWND hSecondaryWnd : secondaryWindows) {
        SubclassTaskbarWindow(hSecondaryWnd);
    }

    if (g_nExplorerVersion >= WIN_VERSION_11_21H2 && !g_inputSiteProcHooked) {
        HWND hXamlIslandWnd = FindWindowEx(
            hWnd, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge",
            nullptr);
        if (hXamlIslandWnd) {
            HWND hInputSiteWnd = FindWindowEx(
                hXamlIslandWnd, nullptr,
                L"Windows.UI.Input.InputSite.WindowClass", nullptr);
            if (hInputSiteWnd) {
                HandleIdentifiedInputSiteWindow(hInputSiteWnd);
            }
        }
    }
}

void HandleIdentifiedSecondaryTaskbarWindow(HWND hWnd) {
    if (!g_dwTaskbarThreadId ||
        GetWindowThreadProcessId(hWnd, nullptr) != g_dwTaskbarThreadId) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_secondaryTaskbarWindowsMutex);
        g_secondaryTaskbarWindows.insert(hWnd);
    }
    SubclassTaskbarWindow(hWnd);

    if (g_nExplorerVersion >= WIN_VERSION_11_21H2 && !g_inputSiteProcHooked) {
        HWND hXamlIslandWnd = FindWindowEx(
            hWnd, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge",
            nullptr);
        if (hXamlIslandWnd) {
            HWND hInputSiteWnd = FindWindowEx(
                hXamlIslandWnd, nullptr,
                L"Windows.UI.Input.InputSite.WindowClass", nullptr);
            if (hInputSiteWnd) {
                HandleIdentifiedInputSiteWindow(hInputSiteWnd);
            }
        }
    }
}

HWND FindCurrentProcessTaskbarWindows(
    std::unordered_set<HWND>* secondaryTaskbarWindows) {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
        std::unordered_set<HWND>* secondaryTaskbarWindows;
    };

    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd, secondaryTaskbarWindows};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) WINAPI_LAMBDA_RETURN(BOOL) {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                *param.hWnd = hWnd;
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                param.secondaryTaskbarWindows->insert(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnd;
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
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
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd) {
        return hWnd;
    }

    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;

    if (bTextualClassName && _wcsicmp(lpClassName, L"Shell_TrayWnd") == 0) {
        Wh_Log(L"Taskbar window created: %08X", (DWORD)(ULONG_PTR)hWnd);
        HandleIdentifiedTaskbarWindow(hWnd);
    } else if (bTextualClassName &&
               _wcsicmp(lpClassName, L"Shell_SecondaryTrayWnd") == 0) {
        Wh_Log(L"Secondary taskbar window created: %08X",
               (DWORD)(ULONG_PTR)hWnd);
        HandleIdentifiedSecondaryTaskbarWindow(hWnd);
    }

    return hWnd;
}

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
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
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
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!hWnd) {
        return hWnd;
    }

    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;

    if (bTextualClassName &&
        _wcsicmp(lpClassName, L"Windows.UI.Input.InputSite.WindowClass") == 0) {
        Wh_Log(L"InputSite window created: %08X", (DWORD)(ULONG_PTR)hWnd);
        if (g_nExplorerVersion >= WIN_VERSION_11_21H2 &&
            !g_inputSiteProcHooked) {
            HandleIdentifiedInputSiteWindow(hWnd);
        }
    }

    return hWnd;
}

using ForceFocusBasedMouseWheelRouting_t = DWORD_PTR(WINAPI*)(BOOL enabled);
ForceFocusBasedMouseWheelRouting_t ForceFocusBasedMouseWheelRouting_Original;
DWORD_PTR WINAPI ForceFocusBasedMouseWheelRouting_Hook(BOOL enabled) {
    Wh_Log(L">");
    return ForceFocusBasedMouseWheelRouting_Original(FALSE);
}

using VolumeSystemTrayIconDataModel_OnIconClicked_t =
    int(WINAPI*)(void* pThis, void* param1);
VolumeSystemTrayIconDataModel_OnIconClicked_t
    VolumeSystemTrayIconDataModel_OnIconClicked_Original;
int WINAPI VolumeSystemTrayIconDataModel_OnIconClicked_Hook(void* pThis,
                                                            void* param1) {
    Wh_Log(L">");

    if (g_settings.middleClickToMute && GetKeyState(VK_MBUTTON) < 0) {
        ToggleVolMuted();
        return 0;
    }

    return VolumeSystemTrayIconDataModel_OnIconClicked_Original(pThis, param1);
}

#pragma endregion  // system_wheel_and_hooks

#pragma region symbol_hooking

bool HookTaskbarViewDllSymbols(HMODULE module, bool includeSystemTray) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerWheelChanged(void *))"},
            &TaskListButton_OnPointerWheelChanged_Original,
            TaskListButton_OnPointerWheelChanged_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
            &TaskListButton_OnPointerExited_Original,
            TaskListButton_OnPointerExited_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
            &TaskListButton_OnPointerMoved_Original,
            TaskListButton_OnPointerMoved_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerPressed(void *))"},
            &TaskListButton_OnPointerPressed_Original,
            TaskListButton_OnPointerPressed_Hook,
        },
        {
            {LR"(struct winrt::Taskbar::TaskListWindowViewModel __cdecl TryGetItemFromContainer<struct winrt::Taskbar::TaskListWindowViewModel>(struct winrt::Windows::UI::Xaml::UIElement const &))"},
            &TryGetItemFromContainer_TaskListWindowViewModel_Original,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListWindowViewModel,struct winrt::Taskbar::ITaskListWindowViewModel>::get_TaskItem(void * *))"},
            &TaskListWindowViewModel_get_TaskItem_Original,
        },
        {
            {LR"(struct winrt::Taskbar::TaskListGroupViewModel __cdecl TryGetItemFromContainer<struct winrt::Taskbar::TaskListGroupViewModel>(struct winrt::Windows::UI::Xaml::UIElement const &))"},
            &TryGetItemFromContainer_TaskListGroupViewModel_Original,
        },
        {
            {LR"(public: bool __cdecl winrt::Taskbar::implementation::TaskListGroupViewModel::IsMultiWindow(void)const )"},
            &TaskListGroupViewModel_IsMultiWindow_Original,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskGroup<struct winrt::WindowsUdk::UI::Shell::ITaskGroup>::IsRunning(void)const )"},
            &ITaskGroup_IsRunning_Original,
            ITaskGroup_IsRunning_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SystemTray::implementation::VolumeSystemTrayIconDataModel::OnIconClicked(struct winrt::SystemTray::IconClickedEventArgs const &))"},
            &VolumeSystemTrayIconDataModel_OnIconClicked_Original,
            VolumeSystemTrayIconDataModel_OnIconClicked_Hook,
            true,
        },
    };

    size_t hookCount = ARRAYSIZE(symbolHooks) - (includeSystemTray ? 0 : 1);
    return HookSymbols(module, symbolHooks, hookCount);
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load taskbar.dll for per-app volume");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl CTaskGroup::GetNumItems(void))"},
            &CTaskGroup_GetNumItems,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &CWindowTaskItem_GetWindow,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetAppWindow(void))"},
            &CImmersiveTaskItem_GetAppWindow,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable')"},
            &CImmersiveTaskItem_vftable,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &CImmersiveTaskItem_vftable_ITaskItem,
        },
        {
            {LR"(public: virtual long __cdecl CTaskListWnd::HandleClick(struct ITaskGroup *,struct ITaskItem *,struct winrt::Windows::System::LauncherOptions const &))"},
            &CTaskListWnd_HandleClick_Original,
            CTaskListWnd_HandleClick_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskItem,struct winrt::WindowsUdk::UI::Shell::ITaskItem>::ReportClicked(void *))"},
            &TaskItem_ReportClicked_Original,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::WindowsUdk::UI::Shell::implementation::TaskGroup,struct winrt::WindowsUdk::UI::Shell::ITaskGroup>::ReportClicked(void *))"},
            &TaskGroup_ReportClicked_Original,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::VolumeSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"},
            &VolumeSystemTrayIconDataModel_OnIconClicked_Original,
            VolumeSystemTrayIconDataModel_OnIconClicked_Hook,
            true,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed for SystemTray");
        return false;
    }

    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

bool ShouldHookTaskbarViewSymbols() {
    return g_nExplorerVersion >= WIN_VERSION_11_21H2;
}

bool ShouldHookSystemTraySymbols() {
    return g_nExplorerVersion >= WIN_VERSION_11_22H2 &&
           g_settings.middleClickToMute;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (ShouldHookTaskbarViewSymbols() && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        bool includeSystemTray = ShouldHookSystemTraySymbols() &&
                                 GetSystemTrayModuleHandle() == module &&
                                 !g_systemTrayModuleHooked.exchange(true);
        if (HookTaskbarViewDllSymbols(module, includeSystemTray)) {
            Wh_ApplyHookOperations();
        }
    }
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (ShouldHookSystemTraySymbols() && !g_systemTrayModuleHooked &&
        module == GetModuleHandle(L"SystemTray.dll") &&
        GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

bool IsExplorerPatcherModule(HMODULE module) {
    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(module, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            return false;
    }

    PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\');
    if (!moduleFileName) {
        return false;
    }

    moduleFileName++;

    if (_wcsnicmp(L"ep_taskbar.", moduleFileName, sizeof("ep_taskbar.") - 1) ==
        0) {
        Wh_Log(L"ExplorerPatcher taskbar module: %s", moduleFileName);
        return true;
    }

    return false;
}

void HandleLoadedExplorerPatcher() {
    HMODULE hMods[1024];
    DWORD cbNeeded;
    if (EnumProcessModules(GetCurrentProcess(), hMods, sizeof(hMods),
                           &cbNeeded)) {
        for (size_t i = 0; i < cbNeeded / sizeof(HMODULE); i++) {
            if (IsExplorerPatcherModule(hMods[i])) {
                if (g_nExplorerVersion >= WIN_VERSION_11_21H2) {
                    g_nExplorerVersion = WIN_VERSION_10_20H1;
                }
                break;
            }
        }
    }
}

void HandleLoadedModuleIfExplorerPatcher(HMODULE module) {
    if (module && !((ULONG_PTR)module & 3)) {
        if (IsExplorerPatcherModule(module)) {
            if (g_nExplorerVersion >= WIN_VERSION_11_21H2) {
                g_nExplorerVersion = WIN_VERSION_10_20H1;
            }
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfExplorerPatcher(module);
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

#pragma endregion  // symbol_hooking

#pragma region scroll_anywhere

bool IsScrollAnywhereEnabled() {
    return g_settings.scrollAnywhereKeys.shift ||
           g_settings.scrollAnywhereKeys.ctrl ||
           g_settings.scrollAnywhereKeys.alt ||
           g_settings.scrollAnywhereKeys.win;
}

bool IsMouseHookNeeded() {
    return IsScrollAnywhereEnabled() ||
           g_settings.fullScreenScrolling != FullScreenScrolling::disabled;
}

bool AreScrollAnywhereModifiersHeld() {
    bool shiftKeyState = GetAsyncKeyState(VK_SHIFT) < 0;
    bool ctrlKeyState = GetAsyncKeyState(VK_CONTROL) < 0;
    bool altKeyState = GetAsyncKeyState(VK_MENU) < 0;
    bool winKeyState =
        (GetAsyncKeyState(VK_LWIN) < 0) || (GetAsyncKeyState(VK_RWIN) < 0);

    return g_settings.scrollAnywhereKeys.shift == shiftKeyState &&
           g_settings.scrollAnywhereKeys.ctrl == ctrlKeyState &&
           g_settings.scrollAnywhereKeys.alt == altKeyState &&
           g_settings.scrollAnywhereKeys.win == winKeyState;
}

struct ModifierMaskState {
    bool down;
    bool usedForScroll;
};

ModifierMaskState g_winMaskState;
ModifierMaskState g_altMaskState;

bool MaskModifierKeyEvent(ModifierMaskState* state,
                          WPARAM wParam,
                          KBDLLHOOKSTRUCT* pKbdStruct) {
    if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
        if (!state->down) {
            state->down = true;
            state->usedForScroll = false;
        }
    } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
        state->down = false;

        if (state->usedForScroll && !(pKbdStruct->flags & LLKHF_INJECTED)) {
            state->usedForScroll = false;

            INPUT input[3] = {};
            input[0].type = INPUT_KEYBOARD;
            input[0].ki.wVk = 0xE8;
            input[1].type = INPUT_KEYBOARD;
            input[1].ki.wVk = 0xE8;
            input[1].ki.dwFlags = KEYEVENTF_KEYUP;
            input[2].type = INPUT_KEYBOARD;
            input[2].ki.wVk = (WORD)pKbdStruct->vkCode;
            input[2].ki.wScan = (WORD)pKbdStruct->scanCode;
            input[2].ki.dwFlags = KEYEVENTF_KEYUP;
            if (pKbdStruct->flags & LLKHF_EXTENDED) {
                input[2].ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
            }

            if (SendInput(ARRAYSIZE(input), input, sizeof(INPUT)) ==
                ARRAYSIZE(input)) {
                return true;
            }
        }
    }

    return false;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    KBDLLHOOKSTRUCT* pKbdStruct = (KBDLLHOOKSTRUCT*)lParam;

    ModifierMaskState* state = nullptr;
    switch (pKbdStruct->vkCode) {
        case VK_LWIN:
        case VK_RWIN:
            state = &g_winMaskState;
            break;
        case VK_LMENU:
        case VK_RMENU:
            state = &g_altMaskState;
            break;
    }

    if (state && MaskModifierKeyEvent(state, wParam, pKbdStruct)) {
        return 1;
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION || wParam != WM_MOUSEWHEEL) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    HWND hTaskbarWnd = g_hTaskbarWnd;
    if (!hTaskbarWnd) {
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }

    MSLLHOOKSTRUCT* pMouseStruct = (MSLLHOOKSTRUCT*)lParam;

    if (IsScrollAnywhereEnabled() && AreScrollAnywhereModifiersHeld()) {
        if (g_settings.scrollAnywhereKeys.win) {
            g_winMaskState.usedForScroll = true;
        }
        if (g_settings.scrollAnywhereKeys.alt) {
            g_altMaskState.usedForScroll = true;
        }
        PostMessage(hTaskbarWnd, g_scrollAnywhereMsg,
                    MAKEWPARAM(0, HIWORD(pMouseStruct->mouseData)),
                    MAKELPARAM(pMouseStruct->pt.x, pMouseStruct->pt.y));
        return 1;
    }

    if (g_settings.fullScreenScrolling != FullScreenScrolling::disabled) {
        POINT pt = pMouseStruct->pt;

        HWND hPointWnd = WindowFromPoint(pt);
        if (hPointWnd) {
            HWND hRootWnd = GetAncestor(hPointWnd, GA_ROOT);
            if (hRootWnd && IsTaskbarWindow(hRootWnd)) {
                return CallNextHookEx(nullptr, nCode, wParam, lParam);
            }
        }

        bool isInScrollArea = false;

        if (IsPointInsideScrollArea(hTaskbarWnd, pt)) {
            isInScrollArea = true;
        }

        if (!isInScrollArea) {
            DWORD dwTaskbarThreadId = g_dwTaskbarThreadId;
            if (dwTaskbarThreadId) {
                if (!EnumThreadWindows(
                        dwTaskbarThreadId,
                        [](HWND hWnd, LPARAM lParam)
                            WINAPI_LAMBDA_RETURN(BOOL) {
                                WCHAR szClassName[32];
                                if (GetClassName(hWnd, szClassName,
                                                 ARRAYSIZE(szClassName)) &&
                                    _wcsicmp(szClassName,
                                             L"Shell_SecondaryTrayWnd") == 0) {
                                    if (IsPointInsideScrollArea(
                                            hWnd, *(POINT*)lParam)) {
                                        return FALSE;
                                    }
                                }
                                return TRUE;
                            },
                        (LPARAM)&pt)) {
                    isInScrollArea = true;
                }
            }
        }

        if (isInScrollArea) {
            WORD mode = (g_settings.fullScreenScrolling ==
                         FullScreenScrolling::withoutIndicator)
                            ? 1
                            : 0;
            PostMessage(hTaskbarWnd, g_scrollAnywhereMsg,
                        MAKEWPARAM(mode, HIWORD(pMouseStruct->mouseData)),
                        MAKELPARAM(pt.x, pt.y));
            return 1;
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

DWORD WINAPI ScrollAnywhereThread(LPVOID lpParameter) {
    HANDLE hReadyEvent = (HANDLE)lpParameter;

    g_winMaskState = {};
    g_altMaskState = {};

    HHOOK mouseHook =
        SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);

    HHOOK keyboardHook = nullptr;
    if (g_settings.scrollAnywhereKeys.win ||
        g_settings.scrollAnywhereKeys.alt) {
        keyboardHook =
            SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    }

    SetEvent(hReadyEvent);

    if (!mouseHook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        if (keyboardHook) {
            UnhookWindowsHookEx(keyboardHook);
        }
        return 1;
    }

    BOOL bRet;
    MSG msg;
    while ((bRet = GetMessage(&msg, nullptr, 0, 0)) != 0) {
        if (bRet == -1) {
            break;
        }

        if (msg.hwnd == nullptr && msg.message == WM_APP) {
            PostQuitMessage(0);
            continue;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (keyboardHook) {
        UnhookWindowsHookEx(keyboardHook);
    }
    UnhookWindowsHookEx(mouseHook);
    return 0;
}

void ScrollAnywhereThreadInit() {
    if (g_scrollAnywhereThread) {
        return;
    }

    HANDLE hReadyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!hReadyEvent) {
        return;
    }

    g_scrollAnywhereThread =
        CreateThread(nullptr, 0, ScrollAnywhereThread, hReadyEvent, 0, nullptr);
    if (g_scrollAnywhereThread) {
        WaitForSingleObject(hReadyEvent, INFINITE);
    }

    CloseHandle(hReadyEvent);
}

void ScrollAnywhereThreadUninit() {
    if (g_scrollAnywhereThread) {
        PostThreadMessage(GetThreadId(g_scrollAnywhereThread), WM_APP, 0, 0);
        WaitForSingleObject(g_scrollAnywhereThread, INFINITE);
        CloseHandle(g_scrollAnywhereThread);
        g_scrollAnywhereThread = nullptr;
    }
}

#pragma endregion  // scroll_anywhere

#pragma region settings_and_entry_points

void LoadSettings() {
    // Per-app settings.
    g_settings.appVolumeChangeStep = Wh_GetIntSetting(L"appVolumeChangeStep");
    if (g_settings.appVolumeChangeStep <= 0) {
        g_settings.appVolumeChangeStep = 5;
    }
    g_settings.appScrollRequireModifier =
        Wh_GetIntSetting(L"appScrollRequireModifier");
    g_settings.enableAppMuteShortcut =
        Wh_GetIntSetting(L"enableAppMuteShortcut");
    auto muteButton = WindhawkUtils::StringSetting::make(L"muteButton");
    g_settings.muteButton = ParseMuteButton(muteButton.get());
    auto controlModifier =
        WindhawkUtils::StringSetting::make(L"controlModifier");
    g_settings.controlModifier = ParseControlModifier(
        controlModifier.get(), Wh_GetIntSetting(L"controlModifierKey"));
    g_settings.terseFormat = Wh_GetIntSetting(L"terseFormat");
    g_settings.showNoAudioSessionTooltip =
        Wh_GetIntSetting(L"showNoAudioSessionTooltip");

    // System volume settings.
    g_settings.systemVolumeChangeStep =
        Wh_GetIntSetting(L"systemVolumeChangeStep");
    if (g_settings.systemVolumeChangeStep <= 0) {
        g_settings.systemVolumeChangeStep = 2;
    }

    auto volumeIndicator =
        WindhawkUtils::StringSetting::make(L"volumeIndicator");
    g_settings.volumeIndicator = VolumeIndicator::Win11;
    if (wcscmp(volumeIndicator.get(), L"modern") == 0) {
        g_settings.volumeIndicator = VolumeIndicator::Modern;
    } else if (wcscmp(volumeIndicator.get(), L"classic") == 0) {
        g_settings.volumeIndicator = VolumeIndicator::Classic;
    } else if (wcscmp(volumeIndicator.get(), L"none") == 0 ||
               wcscmp(volumeIndicator.get(), L"tooltip") == 0) {
        g_settings.volumeIndicator = VolumeIndicator::None;
    }

    auto scrollArea = WindhawkUtils::StringSetting::make(L"scrollArea");
    g_settings.scrollArea = ScrollArea::taskbar;
    if (wcscmp(scrollArea.get(), L"notification_area") == 0) {
        g_settings.scrollArea = ScrollArea::notificationArea;
    } else if (wcscmp(scrollArea.get(), L"taskbarWithoutNotificationArea") ==
               0) {
        g_settings.scrollArea = ScrollArea::taskbarWithoutNotificationArea;
    } else if (wcscmp(scrollArea.get(), L"none") == 0) {
        g_settings.scrollArea = ScrollArea::none;
    }

    g_settings.middleClickToMute = Wh_GetIntSetting(L"middleClickToMute");
    g_settings.systemScrollRequireCtrl =
        Wh_GetIntSetting(L"systemScrollRequireCtrl");
    g_settings.scrollAnywhereKeys.shift =
        Wh_GetIntSetting(L"scrollAnywhereKeys.shift");
    g_settings.scrollAnywhereKeys.ctrl =
        Wh_GetIntSetting(L"scrollAnywhereKeys.ctrl");
    g_settings.scrollAnywhereKeys.alt =
        Wh_GetIntSetting(L"scrollAnywhereKeys.alt");
    g_settings.scrollAnywhereKeys.win =
        Wh_GetIntSetting(L"scrollAnywhereKeys.win");

    auto fullScreenScrolling =
        WindhawkUtils::StringSetting::make(L"fullScreenScrolling");
    g_settings.fullScreenScrolling = FullScreenScrolling::disabled;
    if (wcscmp(fullScreenScrolling.get(), L"withIndicator") == 0) {
        g_settings.fullScreenScrolling = FullScreenScrolling::withIndicator;
    } else if (wcscmp(fullScreenScrolling.get(), L"withoutIndicator") == 0) {
        g_settings.fullScreenScrolling = FullScreenScrolling::withoutIndicator;
    }

    g_settings.noAutomaticMuteToggle =
        Wh_GetIntSetting(L"noAutomaticMuteToggle");
    g_settings.oldTaskbarOnWin11 = Wh_GetIntSetting(L"oldTaskbarOnWin11");

    std::vector<Region> newRegions;
    auto additionalScrollRegions =
        WindhawkUtils::StringSetting::make(L"additionalScrollRegions");
    for (auto regionStr :
         SplitStringView(additionalScrollRegions.get(), L",")) {
        regionStr = TrimStringView(regionStr);
        if (regionStr.empty()) {
            continue;
        }
        if (auto region = ParseRegion(regionStr)) {
            newRegions.push_back(*region);
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_additionalScrollRegionsMutex);
        g_settings.additionalScrollRegions.swap(newRegions);
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (!WindowsVersionInit()) {
        Wh_Log(L"Unsupported Windows version");
        return FALSE;
    }

    g_target = Target::Explorer;

    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;

        default:
            if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
                moduleFileName++;
                if (_wcsicmp(moduleFileName, L"ShellExperienceHost.exe") == 0) {
                    g_target = Target::ShellExperienceHost;
                } else if (_wcsicmp(moduleFileName, L"SndVol.exe") == 0) {
                    g_target = Target::SndVol;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }

    if (g_target == Target::ShellExperienceHost || g_target == Target::SndVol) {
        if (g_settings.systemVolumeChangeStep == 2 &&
            !g_settings.noAutomaticMuteToggle) {
            return FALSE;
        }

        if (g_target == Target::ShellExperienceHost) {
            bool useModernIndicator =
                g_settings.volumeIndicator == VolumeIndicator::Modern &&
                CanUseModernIndicator();
            if (!useModernIndicator) {
                return FALSE;
            }
        } else if (g_target == Target::SndVol) {
            bool useClassicIndicator =
                g_settings.volumeIndicator == VolumeIndicator::Classic ||
                (g_settings.volumeIndicator == VolumeIndicator::Modern &&
                 !CanUseModernIndicator());
            if (!useClassicIndicator) {
                return FALSE;
            }
        }

        HMODULE user32Module = GetModuleHandle(L"user32.dll");
        if (user32Module) {
            auto pFunc = (ForceFocusBasedMouseWheelRouting_t)GetProcAddress(
                user32Module, MAKEINTRESOURCEA(2575));
            if (pFunc) {
                WindhawkUtils::SetFunctionHook(
                    pFunc, ForceFocusBasedMouseWheelRouting_Hook,
                    &ForceFocusBasedMouseWheelRouting_Original);
            }
        }

        return TRUE;
    }

    g_nExplorerVersion = g_nWinVersion;
    if (g_nExplorerVersion >= WIN_VERSION_11_21H2 &&
        g_settings.oldTaskbarOnWin11) {
        g_nExplorerVersion = WIN_VERSION_10_20H1;
    }

    if (ShouldHookTaskbarViewSymbols()) {
        if (!HookTaskbarDllSymbols()) {
            return FALSE;
        }

        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            g_taskbarViewDllLoaded = true;
            bool includeSystemTray =
                ShouldHookSystemTraySymbols() && !g_systemTrayModuleHooked &&
                GetSystemTrayModuleHandle() == taskbarViewModule;
            if (includeSystemTray) {
                g_systemTrayModuleHooked = true;
            }
            if (!HookTaskbarViewDllSymbols(taskbarViewModule,
                                           includeSystemTray)) {
                return FALSE;
            }
        } else {
            Wh_Log(L"Taskbar view module not loaded yet");
        }
    }

    if (ShouldHookSystemTraySymbols() && !g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle();
            systemTrayModule &&
            systemTrayModule == GetModuleHandle(L"SystemTray.dll")) {
            g_systemTrayModuleHooked = true;
            if (!HookSystemTraySymbols(systemTrayModule)) {
                return FALSE;
            }
        } else {
            Wh_Log(L"System tray module not loaded yet");
        }
    }

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    HMODULE user32Module =
        LoadLibraryEx(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (user32Module) {
        auto pCreateWindowInBand = (CreateWindowInBand_t)GetProcAddress(
            user32Module, "CreateWindowInBand");
        if (pCreateWindowInBand) {
            WindhawkUtils::SetFunctionHook(pCreateWindowInBand,
                                           CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }
    }

    HandleLoadedExplorerPatcher();

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);

    g_initialized = true;

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_target != Target::Explorer) {
        return;
    }

    if (ShouldHookTaskbarViewSymbols() && !g_taskbarViewDllLoaded) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoaded.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");

                bool includeSystemTray =
                    ShouldHookSystemTraySymbols() &&
                    GetSystemTrayModuleHandle() == taskbarViewModule &&
                    !g_systemTrayModuleHooked.exchange(true);
                if (HookTaskbarViewDllSymbols(taskbarViewModule,
                                              includeSystemTray)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (ShouldHookSystemTraySymbols() && !g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle();
            systemTrayModule &&
            systemTrayModule == GetModuleHandle(L"SystemTray.dll")) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got SystemTray.dll");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    HandleLoadedExplorerPatcher();

    WNDCLASS wndclass;
    if (GetClassInfo(GetModuleHandle(NULL), L"Shell_TrayWnd", &wndclass)) {
        std::unordered_set<HWND> foundSecondary;
        HWND hWnd = FindCurrentProcessTaskbarWindows(&foundSecondary);
        if (hWnd) {
            {
                std::lock_guard<std::mutex> lock(
                    g_secondaryTaskbarWindowsMutex);
                g_secondaryTaskbarWindows.insert(foundSecondary.begin(),
                                                 foundSecondary.end());
            }
            HandleIdentifiedTaskbarWindow(hWnd);
        }
    }

    if (IsMouseHookNeeded()) {
        ScrollAnywhereThreadInit();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_target != Target::Explorer) {
        return;
    }

    ScrollAnywhereThreadUninit();

    if (g_hTaskbarWnd) {
        UnsubclassTaskbarWindow(g_hTaskbarWnd);

        std::vector<HWND> secondaryWindows;
        {
            std::lock_guard<std::mutex> lock(g_secondaryTaskbarWindowsMutex);
            secondaryWindows.assign(g_secondaryTaskbarWindows.begin(),
                                    g_secondaryTaskbarWindows.end());
        }
        for (HWND hSecondaryWnd : secondaryWindows) {
            UnsubclassTaskbarWindow(hSecondaryWnd);
        }
    }

    HWND hTaskbarWnd =
        g_hTaskbarWnd ? g_hTaskbarWnd : FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                HideVolumeTooltip();
                g_taskbarFrames.clear();
                g_knownFramePtrs.clear();
                g_appIdPidCache.clear();
                g_taskbarAppResolver = nullptr;
                CleanupSndVol();
                SndVolUninit();
            },
            nullptr);
    } else {
        CleanupSndVol();
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    bool prevOldTaskbarOnWin11 = g_settings.oldTaskbarOnWin11;
    bool prevMiddleClickToMute = g_settings.middleClickToMute;

    LoadSettings();

    if (g_target == Target::ShellExperienceHost || g_target == Target::SndVol) {
        if (g_settings.systemVolumeChangeStep == 2 &&
            !g_settings.noAutomaticMuteToggle) {
            return FALSE;
        }

        if (g_target == Target::ShellExperienceHost) {
            bool useModernIndicator =
                g_settings.volumeIndicator == VolumeIndicator::Modern &&
                CanUseModernIndicator();
            if (!useModernIndicator) {
                return FALSE;
            }
        } else if (g_target == Target::SndVol) {
            bool useClassicIndicator =
                g_settings.volumeIndicator == VolumeIndicator::Classic ||
                (g_settings.volumeIndicator == VolumeIndicator::Modern &&
                 !CanUseModernIndicator());
            if (!useClassicIndicator) {
                return FALSE;
            }
        }

        return TRUE;
    }

    *bReload = g_settings.oldTaskbarOnWin11 != prevOldTaskbarOnWin11 ||
               g_settings.middleClickToMute != prevMiddleClickToMute;
    if (!*bReload) {
        ScrollAnywhereThreadUninit();
        if (IsMouseHookNeeded()) {
            ScrollAnywhereThreadInit();
        }
    }

    return TRUE;
}

#pragma endregion  // settings_and_entry_points
