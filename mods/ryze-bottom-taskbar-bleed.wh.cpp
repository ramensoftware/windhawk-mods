// ==WindhawkMod==
// @id              ryze-bottom-taskbar-bleed
// @name            RyZe Bottom Taskbar Bleed
// @description     Matches each taskbar's background to the bottom edge of the maximized window on that monitor.
// @version         1.3.0.7
// @author          RyZe
// @github          https://github.com/FrZRyZe
// @homepage        https://github.com/FrZRyZe/ryze-bottom-taskbar-bleed
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -ldwmapi -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==
// SPDX-License-Identifier: GPL-3.0-only
// Source code is published under The GNU General Public License v3.0.
// This program comes without any warranty. Full license text follows at the end of this file.
//
// Modified by RyZe on 2026-12-31. This adaptation adds per-monitor color
// sampling, cached colors for app switches and less frequent idle updates.
// Original work: Taskbar Background Helper by m417z
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-background-helper.wh.cpp
// Upstream SHA-256 67C0C27DF717F7333D47DF8B3A6662C6B2D983A351933A1DD5A07E085626F285.

// ==WindhawkModReadme==
/*
# RyZe Bottom Taskbar Bleed

On each monitor, the taskbar picks up the dominant color along the bottom
of the maximized window above it. Bright colors are darkened for contrast.
When no window is maximized, the normal taskbar background returns.

## Setup

Disable **Taskbar Background Helper** if you use it, then install this mod.
Keep **Only when maximized** enabled for adaptive colors. Use a taskbar with
transparent areas so the background shows through.
[Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler)
can provide that styling separately.

The mod samples a narrow strip of visible screen pixels in memory. It keeps
recent colors to speed up app switches. It saves no screen images and sends
no data over the network.

Adapted from [Taskbar Background Helper](https://windhawk.net/mods/taskbar-background-helper)
by [m417z](https://github.com/m417z) under GPLv3.
[Report issues with this adaptation](https://github.com/FrZRyZe/ryze-bottom-taskbar-bleed/issues).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- backgroundStyle: blur
  $name: Background style
  $options:
  - blur: Blur
  - acrylicBlur: Acrylic blur
  - color: Color
- color:
  - red: 255
    $name: Red
  - green: 127
    $name: Green
  - blue: 39
    $name: Blue
  - accentColor: false
    $name: Current theme accent color
    $description: If enabled, the color values above are ignored
  - transparency: 128
    $name: Transparency
  $name: Custom color
  $description: Values are between 0 and 255
- onlyWhenMaximized: true
  $name: Only when maximized
  $description: >-
    Only apply the style when there's a maximized window on the monitor
- excludedPrograms: [""]
  $name: Excluded programs
  $description: >-
    If the "Only when maximized" option is enabled, these programs will be
    ignored when maximized.

    Entries can be process names, paths or application IDs, for example:

    mspaint.exe

    C:\Windows\System32\notepad.exe

    Microsoft.WindowsCalculator_8wekyb3d8bbwe!App
- styleForDarkMode:
  - use: false
    $name: Use a separate background for dark mode
  - backgroundStyle: blur
    $name: Background style
    $options:
    - blur: Blur
    - acrylicBlur: Acrylic blur
    - color: Color
  - color:
    - red: 255
      $name: Red
    - green: 127
      $name: Green
    - blue: 39
      $name: Blue
    - accentColor: false
      $name: Current theme accent color
      $description: If enabled, the color values above are ignored
    - transparency: 128
      $name: Transparency
    $name: Custom color
    $description: Values are between 0 and 255
  $name: Dark mode
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>

#include <winrt/Windows.UI.ViewManagement.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

enum class BackgroundStyle {
    blur,
    acrylicBlur,
    color,
};

struct TaskbarStyle {
    BackgroundStyle backgroundStyle;
    COLORREF color;
    bool accentColor;
};

struct {
    TaskbarStyle style;
    bool onlyWhenMaximized;
    std::unordered_set<std::wstring> excludedPrograms;
    std::optional<TaskbarStyle> darkModeStyle;
} g_settings;

std::mutex g_winEventHookThreadMutex;
std::atomic<HANDLE> g_winEventHookThread;
HANDLE g_stopEvent;
void RequestSample(HMONITOR monitor = nullptr);

#if __cplusplus < 202302L
// Missing in older MinGW headers.
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
WINOLEAPI CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* pCookie);
WINOLEAPI CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE Cookie);
#endif

// Missing in older MinGW headers.
#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

// Aero Peek events (Show desktop preview).
// Reference:
// https://github.com/TranslucentTB/TranslucentTB/blob/9cfa9eeed5c264f33c8f005512a6649124a69845/Common/undoc/winuser.hpp
static constexpr DWORD EVENT_SYSTEM_PEEKSTART = 0x0021;
static constexpr DWORD EVENT_SYSTEM_PEEKEND = 0x0022;

enum WINDOWCOMPOSITIONATTRIB {
    WCA_UNDEFINED = 0,
    WCA_NCRENDERING_ENABLED = 1,
    WCA_NCRENDERING_POLICY = 2,
    WCA_TRANSITIONS_FORCEDISABLED = 3,
    WCA_ALLOW_NCPAINT = 4,
    WCA_CAPTION_BUTTON_BOUNDS = 5,
    WCA_NONCLIENT_RTL_LAYOUT = 6,
    WCA_FORCE_ICONIC_REPRESENTATION = 7,
    WCA_EXTENDED_FRAME_BOUNDS = 8,
    WCA_HAS_ICONIC_BITMAP = 9,
    WCA_THEME_ATTRIBUTES = 10,
    WCA_NCRENDERING_EXILED = 11,
    WCA_NCADORNMENTINFO = 12,
    WCA_EXCLUDED_FROM_LIVEPREVIEW = 13,
    WCA_VIDEO_OVERLAY_ACTIVE = 14,
    WCA_FORCE_ACTIVEWINDOW_APPEARANCE = 15,
    WCA_DISALLOW_PEEK = 16,
    WCA_CLOAK = 17,
    WCA_CLOAKED = 18,
    WCA_ACCENT_POLICY = 19,
    WCA_FREEZE_REPRESENTATION = 20,
    WCA_EVER_UNCLOAKED = 21,
    WCA_VISUAL_OWNER = 22,
    WCA_HOLOGRAPHIC = 23,
    WCA_EXCLUDED_FROM_DDA = 24,
    WCA_PASSIVEUPDATEMODE = 25,
    WCA_USEDARKMODECOLORS = 26,
    WCA_CORNER_STYLE = 27,
    WCA_PART_COLOR = 28,
    WCA_DISABLE_MOVESIZE_FEEDBACK = 29,
    WCA_SYSTEMBACKDROP_TYPE = 30,
    WCA_SET_TAGGED_WINDOW_RECT = 31,
    WCA_CLEAR_TAGGED_WINDOW_RECT = 32,
    WCA_REMOTEAPP_POLICY = 33,
    WCA_HAS_ACCENT_POLICY = 34,
    WCA_REDIRECTIONBITMAP_FILL_COLOR = 35,
    WCA_REDIRECTIONBITMAP_ALPHA = 36,
    WCA_BORDER_MARGINS = 37,
    WCA_LAST = 38,
};

// Affects the rendering of the background of a window.
enum ACCENT_STATE {
    // Default value. Background is black.
    ACCENT_DISABLED = 0,
    // Background is GradientColor, alpha channel ignored.
    ACCENT_ENABLE_GRADIENT = 1,
    // Background is GradientColor.
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    // Background is GradientColor, with blur effect.
    ACCENT_ENABLE_BLURBEHIND = 3,
    // Background is GradientColor, with acrylic blur effect.
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    // Allows desktop apps to use Compositor.CreateHostBackdropBrush
    ACCENT_ENABLE_HOSTBACKDROP = 5,
    // Unknown. Seems to draw background fully transparent.
    ACCENT_INVALID_STATE = 6,
};

struct ACCENTPOLICY {
    ACCENT_STATE accentState;
    UINT accentFlags;
    COLORREF gradientColor;
    LONG animationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    WINDOWCOMPOSITIONATTRIB attrib;
    void* pvData;
    UINT cbData;
};

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND hWnd, const WINDOWCOMPOSITIONATTRIBDATA* pAttrData);
SetWindowCompositionAttribute_t SetWindowCompositionAttribute_Original;

// Private API for window band (z-order band).
// https://blog.adeltax.com/window-z-order-in-windows-10/
using GetWindowBand_t = BOOL(WINAPI*)(HWND hWnd, PDWORD pdwBand);
GetWindowBand_t pGetWindowBand;

// https://stackoverflow.com/a/51336913
bool IsWindowsDarkModeEnabled() {
    constexpr WCHAR kSubKeyPath[] =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

    DWORD value = 0;
    DWORD valueSize = sizeof(value);
    LONG result =
        RegGetValue(HKEY_CURRENT_USER, kSubKeyPath, L"AppsUseLightTheme",
                    RRF_RT_REG_DWORD, nullptr, &value, &valueSize);
    if (result != ERROR_SUCCESS) {
        return false;
    }

    return value == 0;
}

// https://devblogs.microsoft.com/oldnewthing/20200302-00/?p=103507
bool IsWindowCloaked(HWND hwnd) {
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked,
                                           sizeof(isCloaked))) &&
           isCloaked;
}

class MonitorState {
   public:
    struct MonitorChange {
        HMONITOR monitor;
        bool hasMaximized;
    };

    // Update window state, returns list of monitors whose state changed
    std::vector<MonitorChange> UpdateWindowState(HWND hWnd,
                                                 bool isActive,
                                                 HMONITOR monitor) {
        std::lock_guard<std::mutex> lock(m_mutex);
        return UpdateWindowStateInternal(hWnd, isActive, monitor);
    }

    // Remove window entirely (on destruction)
    std::vector<MonitorChange> RemoveWindow(HWND hWnd) {
        std::lock_guard<std::mutex> lock(m_mutex);
        return UpdateWindowStateInternal(hWnd, false, nullptr);
    }

    bool HasMaximizedWindow(HMONITOR monitor) const {
        std::lock_guard<std::mutex> lock(m_mutex);
        auto it = m_maximizedWindowsPerMonitor.find(monitor);
        return it != m_maximizedWindowsPerMonitor.end() && !it->second.empty();
    }

    bool AnyMaximized() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return !m_windowMonitor.empty();
    }

    void Clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_maximizedWindowsPerMonitor.clear();
        m_windowMonitor.clear();
    }

    // For atomic repopulation - clears state, updates cached values, and
    // returns a lock guard. Use AddWindowWhileLocked() to add windows while
    // holding the lock.
    [[nodiscard]] std::unique_lock<std::mutex> BeginRepopulate(
        DWORD dwTaskbarThreadId,
        HWND hShellWindow) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_maximizedWindowsPerMonitor.clear();
        m_windowMonitor.clear();
        m_taskbarThreadId = dwTaskbarThreadId;
        m_shellWindow = hShellWindow;
        return lock;
    }

    // Add a window while holding the lock from BeginRepopulate()
    void AddWindowWhileLocked(HWND hWnd, HMONITOR monitor) {
        m_windowMonitor[hWnd] = monitor;
        m_maximizedWindowsPerMonitor[monitor].insert(hWnd);
    }

    // Get cached values for event processing (single lock acquisition)
    void GetCachedState(DWORD* pdwTaskbarThreadId, HWND* phShellWindow) const {
        std::lock_guard<std::mutex> lock(m_mutex);
        *pdwTaskbarThreadId = m_taskbarThreadId;
        *phShellWindow = m_shellWindow;
    }

   private:
    std::vector<MonitorChange> UpdateWindowStateInternal(HWND hWnd,
                                                         bool isActive,
                                                         HMONITOR monitor) {
        std::vector<MonitorChange> changes;

        auto windowIt = m_windowMonitor.find(hWnd);
        HMONITOR oldMonitor =
            (windowIt != m_windowMonitor.end()) ? windowIt->second : nullptr;

        bool wasTracked = (oldMonitor != nullptr);
        bool sameMonitor = (oldMonitor == monitor);

        if (wasTracked && (!isActive || !sameMonitor)) RequestSample(oldMonitor);
        if (isActive && !sameMonitor) RequestSample(monitor);

        if (isActive) {
            // Window should be tracked
            if (!wasTracked) {
                // New window to track
                m_windowMonitor[hWnd] = monitor;
                auto& newSet = m_maximizedWindowsPerMonitor[monitor];
                newSet.insert(hWnd);
                if (newSet.size() == 1) {
                    changes.push_back({monitor, true});
                }
            } else if (!sameMonitor) {
                // Window moved to different monitor
                auto& oldSet = m_maximizedWindowsPerMonitor[oldMonitor];
                oldSet.erase(hWnd);
                if (oldSet.empty()) {
                    changes.push_back({oldMonitor, false});
                    m_maximizedWindowsPerMonitor.erase(oldMonitor);
                }

                m_windowMonitor[hWnd] = monitor;
                auto& newSet = m_maximizedWindowsPerMonitor[monitor];
                newSet.insert(hWnd);
                if (newSet.size() == 1) {
                    changes.push_back({monitor, true});
                }
            }
            // else: same monitor, still active - no change
        } else {
            // Window should not be tracked
            if (wasTracked) {
                auto& oldSet = m_maximizedWindowsPerMonitor[oldMonitor];
                oldSet.erase(hWnd);
                m_windowMonitor.erase(hWnd);
                if (oldSet.empty()) {
                    changes.push_back({oldMonitor, false});
                    m_maximizedWindowsPerMonitor.erase(oldMonitor);
                }
            }
        }

        return changes;
    }

    mutable std::mutex m_mutex;

    // Track which windows are "active" (maximized/fullscreen) per monitor
    std::unordered_map<HMONITOR, std::unordered_set<HWND>>
        m_maximizedWindowsPerMonitor;

    // Track each window's current monitor (for handling monitor changes)
    std::unordered_map<HWND, HMONITOR> m_windowMonitor;

    // Cached values to avoid expensive lookups in event processing
    DWORD m_taskbarThreadId = 0;
    HWND m_shellWindow = nullptr;
};

MonitorState g_monitorState;
std::mutex g_adaptiveMutex;
std::unordered_map<HWND, COLORREF> g_adaptiveColors;
std::optional<COLORREF> CachedAdaptiveColor(HWND taskbar) {
    std::lock_guard<std::mutex> guard(g_adaptiveMutex);
    auto it = g_adaptiveColors.find(taskbar);
    return it == g_adaptiveColors.end() ? std::nullopt : std::optional<COLORREF>{it->second};
}
void ClearAdaptiveColor(HWND taskbar) {
    std::lock_guard<std::mutex> guard(g_adaptiveMutex);
    g_adaptiveColors.erase(taskbar);
}

// Encapsulates special view modes (Peek, Multitasking View) that should
// temporarily reset taskbar style to non-maximized.
class SpecialViewModeState {
   public:
    enum class Mode { None, Peek, MultitaskingView };

    // Returns true if any special view mode is active.
    bool IsActive() const { return m_mode != Mode::None; }

    // Sets the special view mode. Returns true if mode changed.
    bool SetMode(Mode mode) {
        Mode expected = Mode::None;
        return m_mode.compare_exchange_strong(expected, mode);
    }

    // Clears a specific mode (only if it's the current mode).
    // Returns true if mode was cleared.
    bool ClearMode(Mode mode) {
        Mode expected = mode;
        return m_mode.compare_exchange_strong(expected, Mode::None);
    }

    void Reset() { m_mode = Mode::None; }

   private:
    std::atomic<Mode> m_mode{Mode::None};
};

SpecialViewModeState g_specialViewMode;

BOOL SetTaskbarStyle(HWND hWnd) {
    Wh_Log(L">");

    TaskbarStyle& style =
        (g_settings.darkModeStyle && IsWindowsDarkModeEnabled())
            ? *g_settings.darkModeStyle
            : g_settings.style;

    ACCENT_STATE accentState;
    UINT accentFlags = 0;
    switch (style.backgroundStyle) {
        case BackgroundStyle::blur:
            accentState = ACCENT_ENABLE_BLURBEHIND;
            break;

        case BackgroundStyle::acrylicBlur:
            accentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
            break;

        case BackgroundStyle::color:
            accentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
            accentFlags = 0x13;
            break;
    }

    COLORREF color = style.color;
    auto adaptive = CachedAdaptiveColor(hWnd);
    if (adaptive) {
        accentState = ACCENT_ENABLE_TRANSPARENTGRADIENT;
        accentFlags = 0x13;
        color = *adaptive | 0xFF000000;
    } else if (style.accentColor) {
        try {
            const winrt::Windows::UI::ViewManagement::UISettings uiSettings;
            const auto accentColor{uiSettings.GetColorValue(
                winrt::Windows::UI::ViewManagement::UIColorType::Accent)};

            color = (COLORREF)((BYTE)accentColor.R |
                               ((WORD)((BYTE)accentColor.G) << 8) |
                               (((DWORD)(BYTE)accentColor.B) << 16) |
                               (color & 0xFF000000));
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    ACCENTPOLICY policy = {accentState, accentFlags, color, 0};

    WINDOWCOMPOSITIONATTRIBDATA data = {WCA_ACCENT_POLICY, &policy,
                                        sizeof(policy)};
    return SetWindowCompositionAttribute_Original(hWnd, &data);
}

BOOL ResetTaskbarStyle(HWND hWnd) {
    ClearAdaptiveColor(hWnd);
    Wh_Log(L">");

    // TrayUI::_OnThemeChanged
    // TrayUI::OnShellModeChanged
    ACCENTPOLICY policy = {ACCENT_ENABLE_TRANSPARENTGRADIENT, 0x13, 0, 0};
    WINDOWCOMPOSITIONATTRIBDATA data = {WCA_ACCENT_POLICY, &policy,
                                        sizeof(policy)};
    return SetWindowCompositionAttribute_Original(hWnd, &data);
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

bool IsTaskbarWindow(HWND hWnd) {
    WCHAR szClassName[32];
    if (!GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName))) {
        return false;
    }

    return _wcsicmp(szClassName, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0;
}

HWND FindTaskbarWindows(std::unordered_set<HWND>* secondaryTaskbarWindows) {
    secondaryTaskbarWindows->clear();

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    DWORD taskbarThreadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
    if (!taskbarThreadId) {
        return nullptr;
    }

    auto enumWindowsProc = [&secondaryTaskbarWindows](HWND hWnd) -> BOOL {
        WCHAR szClassName[32];
        if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
            return TRUE;
        }

        if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
            secondaryTaskbarWindows->insert(hWnd);
        }

        return TRUE;
    };

    EnumThreadWindows(
        taskbarThreadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowsProc)*>(lParam);
            return proc(hWnd);
        },
        reinterpret_cast<LPARAM>(&enumWindowsProc));

    return hTaskbarWnd;
}

HWND GetTaskbarForMonitor(HMONITOR monitor) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    HMONITOR taskbarMonitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor");
    if (taskbarMonitor == monitor) {
        return hTaskbarWnd;
    }

    DWORD taskbarThreadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
    if (!taskbarThreadId) {
        return nullptr;
    }

    HWND hResultWnd = nullptr;

    auto enumWindowsProc = [monitor, &hResultWnd](HWND hWnd) -> BOOL {
        WCHAR szClassName[32];
        if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
            return TRUE;
        }

        if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") != 0) {
            return TRUE;
        }

        HMONITOR taskbarMonitor = (HMONITOR)GetProp(hWnd, L"TaskbarMonitor");
        if (taskbarMonitor != monitor) {
            return TRUE;
        }

        hResultWnd = hWnd;
        return FALSE;
    };

    EnumThreadWindows(
        taskbarThreadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowsProc)*>(lParam);
            return proc(hWnd);
        },
        reinterpret_cast<LPARAM>(&enumWindowsProc));

    return hResultWnd;
}

void UpdateTaskbarStyleForMonitor(HMONITOR monitor, bool hasMaximized) {
    HWND hMMTaskbarWnd = GetTaskbarForMonitor(monitor);
    if (!hMMTaskbarWnd) {
        return;
    }

    if (hasMaximized) {
        SetTaskbarStyle(hMMTaskbarWnd);
    } else {
        ResetTaskbarStyle(hMMTaskbarWnd);
    }
}

BOOL ApplyTaskbarStyleForWindow(HWND hWnd) {
    if (!g_settings.onlyWhenMaximized) {
        return SetTaskbarStyle(hWnd);
    }

    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    if (g_specialViewMode.IsActive() ||
        !g_monitorState.HasMaximizedWindow(monitor)) {
        return ResetTaskbarStyle(hWnd);
    }

    return SetTaskbarStyle(hWnd);
}

void EnsureMonitoringThreadStarted();

// Updates all taskbars based on current special view mode and maximized state.
void UpdateAllTaskbarStyles() {
    std::unordered_set<HWND> secondaryTaskbarWindows;
    HWND hTaskbarWnd = FindTaskbarWindows(&secondaryTaskbarWindows);
    if (!hTaskbarWnd) {
        return;
    }

    EnsureMonitoringThreadStarted();
    ApplyTaskbarStyleForWindow(hTaskbarWnd);

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        ApplyTaskbarStyleForWindow(hSecondaryWnd);
    }
}

// https://gist.github.com/m417z/451dfc2dad88d7ba88ed1814779a26b4
std::wstring GetWindowAppId(HWND hWnd) {
    // {c8900b66-a973-584b-8cae-355b7f55341b}
    constexpr winrt::guid CLSID_StartMenuCacheAndAppResolver{
        0x660b90c8,
        0x73a9,
        0x4b58,
        {0x8c, 0xae, 0x35, 0x5b, 0x7f, 0x55, 0x34, 0x1b}};

    // {de25675a-72de-44b4-9373-05170450c140}
    constexpr winrt::guid IID_IAppResolver_8{
        0xde25675a,
        0x72de,
        0x44b4,
        {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xc1, 0x40}};

    struct IAppResolver_8 : public IUnknown {
       public:
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut() = 0;
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject() = 0;
        virtual HRESULT STDMETHODCALLTYPE
        GetAppIDForWindow(HWND hWnd,
                          WCHAR** pszAppId,
                          void* pUnknown1,
                          void* pUnknown2,
                          void* pUnknown3) = 0;
        virtual HRESULT STDMETHODCALLTYPE
        GetAppIDForProcess(DWORD dwProcessId,
                           WCHAR** pszAppId,
                           void* pUnknown1,
                           void* pUnknown2,
                           void* pUnknown3) = 0;
    };

    HRESULT hr;
    std::wstring result;

    CO_MTA_USAGE_COOKIE cookie;
    bool mtaUsageIncreased = SUCCEEDED(CoIncrementMTAUsage(&cookie));

    winrt::com_ptr<IAppResolver_8> appResolver;
    hr = CoCreateInstance(CLSID_StartMenuCacheAndAppResolver, nullptr,
                          CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER,
                          IID_IAppResolver_8, appResolver.put_void());
    if (SUCCEEDED(hr)) {
        WCHAR* pszAppId;
        hr = appResolver->GetAppIDForWindow(hWnd, &pszAppId, nullptr, nullptr,
                                            nullptr);
        if (SUCCEEDED(hr)) {
            result = pszAppId;
            CoTaskMemFree(pszAppId);
        }
    }

    appResolver = nullptr;

    if (mtaUsageIncreased) {
        CoDecrementMTAUsage(cookie);
    }

    return result;
}

std::wstring GetProcessFileName(DWORD dwProcessId) {
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
    if (!hProcess) {
        return std::wstring{};
    }

    WCHAR processPath[MAX_PATH];

    DWORD dwSize = ARRAYSIZE(processPath);
    if (!QueryFullProcessImageName(hProcess, 0, processPath, &dwSize)) {
        CloseHandle(hProcess);
        return std::wstring{};
    }

    CloseHandle(hProcess);

    PCWSTR processFileNameUpper = wcsrchr(processPath, L'\\');
    if (!processFileNameUpper) {
        return std::wstring{};
    }

    processFileNameUpper++;
    return processFileNameUpper;
}

std::wstring GetWindowLogInfo(HWND hWnd) {
    DWORD dwProcessId = 0;
    GetWindowThreadProcessId(hWnd, &dwProcessId);
    std::wstring processName = GetProcessFileName(dwProcessId);

    WCHAR className[256];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        wcscpy_s(className, L"<unknown>");
    }

    WCHAR windowName[256];
    if (!GetWindowText(hWnd, windowName, ARRAYSIZE(windowName))) {
        windowName[0] = L'\0';
    }

    LONG style = GetWindowLong(hWnd, GWL_STYLE);
    LONG exStyle = GetWindowLong(hWnd, GWL_EXSTYLE);

    RECT rect{};
    GetWindowRect(hWnd, &rect);

    WCHAR buffer[1024];
    swprintf_s(buffer,
               L"window %08X: PID=%u, process=%s, class=%s, name=%s, "
               L"style=0x%08X, exStyle=0x%08X, rect={%d,%d,%d,%d}",
               (DWORD)(DWORD_PTR)hWnd, dwProcessId, processName.c_str(),
               className, windowName, style, exStyle, rect.left, rect.top,
               rect.right, rect.bottom);
    return buffer;
}

bool IsWindowExcluded(HWND hWnd) {
    if (g_settings.excludedPrograms.empty()) {
        return false;
    }

    DWORD resolvedWindowProcessPathLen = 0;
    WCHAR resolvedWindowProcessPath[MAX_PATH];
    WCHAR resolvedWindowProcessPathUpper[MAX_PATH];

    DWORD dwProcessId = 0;
    if (GetWindowThreadProcessId(hWnd, &dwProcessId)) {
        HANDLE hProcess =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
        if (hProcess) {
            DWORD dwSize = ARRAYSIZE(resolvedWindowProcessPath);
            if (QueryFullProcessImageName(hProcess, 0,
                                          resolvedWindowProcessPath, &dwSize)) {
                resolvedWindowProcessPathLen = dwSize;
            }

            CloseHandle(hProcess);
        }
    }

    if (resolvedWindowProcessPathLen > 0) {
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE,
                      resolvedWindowProcessPath,
                      resolvedWindowProcessPathLen + 1,
                      resolvedWindowProcessPathUpper,
                      resolvedWindowProcessPathLen + 1, nullptr, nullptr, 0);
    } else {
        *resolvedWindowProcessPath = L'\0';
        *resolvedWindowProcessPathUpper = L'\0';
    }

    if (resolvedWindowProcessPathLen > 0 &&
        g_settings.excludedPrograms.contains(resolvedWindowProcessPathUpper)) {
        return true;
    }

    if (PCWSTR programFileNameUpper =
            wcsrchr(resolvedWindowProcessPathUpper, L'\\')) {
        programFileNameUpper++;
        if (*programFileNameUpper &&
            g_settings.excludedPrograms.contains(programFileNameUpper)) {
            return true;
        }
    }

    std::wstring appId = GetWindowAppId(hWnd);
    LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, appId.data(),
                  appId.length(), appId.data(), appId.length(), nullptr,
                  nullptr, 0);
    if (g_settings.excludedPrograms.contains(appId.c_str())) {
        return true;
    }

    return false;
}

// Detects Win+Tab / Task View window.
// Uses ZBID_IMMERSIVE_APPCHROME band, MultitaskingView thread description, and
// taskbar process.
bool IsMultitaskingViewWindow(HWND hWnd) {
    // Must be in the current process (explorer.exe).
    DWORD dwProcessId = 0;
    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, &dwProcessId);
    if (!dwThreadId || dwProcessId != GetCurrentProcessId()) {
        return false;
    }

    // Check window band - must be ZBID_IMMERSIVE_APPCHROME (5).
    if (pGetWindowBand) {
        DWORD band = 0;
        if (!pGetWindowBand(hWnd, &band) || band != 5) {
            return false;
        }
    }

    // Check thread description for "MultitaskingView".
    HANDLE hThread =
        OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, dwThreadId);
    if (!hThread) {
        return false;
    }

    bool isMultitaskingView = false;
    PWSTR description = nullptr;
    if (SUCCEEDED(GetThreadDescription(hThread, &description)) && description) {
        isMultitaskingView = wcscmp(description, L"MultitaskingView") == 0;
        LocalFree(description);
    }

    CloseHandle(hThread);
    return isMultitaskingView;
}

bool IsWindowActiveCandidate(HWND hWnd,
                             DWORD dwTaskbarThreadId,
                             HWND hShellWindow) {
    DWORD dwProcessId = 0;
    if (GetWindowThreadProcessId(hWnd, &dwProcessId) == dwTaskbarThreadId) {
        return false;
    }

    if (!IsWindowVisible(hWnd) || IsIconic(hWnd) ||
        (GetWindowLong(hWnd, GWL_EXSTYLE) & WS_EX_NOACTIVATE) || IsWindowCloaked(hWnd)) {
        return false;
    }

    if (hWnd == hShellWindow || GetProp(hWnd, L"DesktopWindow")) {
        return false;
    }

    // Exclude DWM aero peek window.
    WCHAR className[256];
    if (GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"LivePreview") == 0) {
        return false;
    }

    // Check this after the other checks, as it's the most expensive one.
    if (IsWindowExcluded(hWnd)) {
        return false;
    }

    return true;
}

bool IsWindowMaximizedOrFullscreen(HWND hWnd, HMONITOR monitor) {
    WINDOWPLACEMENT wp{
        .length = sizeof(WINDOWPLACEMENT),
    };
    if (GetWindowPlacement(hWnd, &wp) && wp.showCmd == SW_SHOWMAXIMIZED) {
        Wh_Log(L"Maximized %s for monitor %p", GetWindowLogInfo(hWnd).c_str(),
               monitor);
        return true;
    }

    MONITORINFO monitorInfo{
        .cbSize = sizeof(monitorInfo),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    RECT windowRect{};
    DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &windowRect,
                          sizeof(windowRect));

    if (EqualRect(&windowRect, &monitorInfo.rcMonitor)) {
        // Spans across the whole monitor, e.g. Win+Tab view.
        Wh_Log(L"Fullscreen %s for monitor %p", GetWindowLogInfo(hWnd).c_str(),
               monitor);
        return true;
    }

    return false;
}


constexpr int kRows = 4;
constexpr int kColumns = 31;

struct Strip {
    HWND bar;
    HMONITOR monitor;
    RECT work;
    LONG top;
    HWND target;
    LONG x[kColumns];
    HWND roots[kColumns];
};

bool PrepareStrip(HWND bar, HMONITOR monitor, Strip& strip, HWND checkOnly = nullptr) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    const RECT& w = mi.rcWork;
    const int width = w.right - w.left;
    if (width < 32 || width > 32768 || w.bottom - w.top < 12 ||
        mi.rcMonitor.bottom - w.bottom < 4) return false;

    strip = {bar, monitor, w, w.bottom - 6};
    // Validate each distinct root once per pass, including rejected overlays.
    struct Root {
        HWND hwnd;
        RECT frame;
        int votes;
        bool valid;
    };
    Root roots[kColumns]{};
    int used = 0, best = 0;
    for (int i = 0; i < kColumns; ++i) {
        LONG x = strip.x[i] = w.left + (i + 1) * width / (kColumns + 1);
        HWND h = GetAncestor(WindowFromPoint({x, strip.top + 1}), GA_ROOT);
        if (!h) continue;
        int j = 0;
        while (j < used && roots[j].hwnd != h) ++j;
        Root& root = roots[j];
        if (j == used) {
            ++used;
            root.hwnd = h;
            DWORD affinity = 0;
            root.valid = IsWindowVisible(h) && IsZoomed(h) && !IsIconic(h) &&
                MonitorFromWindow(h, MONITOR_DEFAULTTONULL) == monitor &&
                !IsWindowCloaked(h) &&
                !(GetWindowDisplayAffinity(h, &affinity) && affinity) &&
                SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS,
                                                &root.frame, sizeof(root.frame))) &&
                root.frame.bottom < mi.rcMonitor.bottom &&
                root.frame.bottom >= strip.top + kRows && root.frame.top <= strip.top;
        }
        if (!root.valid || x < root.frame.left || x >= root.frame.right) continue;
        strip.roots[i] = h;
        if (++root.votes > best) {
            best = root.votes;
            strip.target = h;
            // A strict majority guarantees the winner. Only the cache check
            // can stop here. A real sample always needs all 31 columns.
            if (checkOnly && best > kColumns / 2) return h == checkOnly;
        }
    }
    return best >= 10;
}

COLORREF AdjustContrast(int r, int g, int b, bool light) {
    const int luma = (r * 54 + g * 183 + b * 19) / 256;
    if (!light && luma > 115) {
        r = r * 115 / luma;
        g = g * 115 / luma;
        b = b * 115 / luma;
    } else if (light && luma < 145) {
        const int a = 140 - luma;
        r = std::min(255, r + a);
        g = std::min(255, g + a);
        b = std::min(255, b + a);
    }
    return RGB(r, g, b);
}

std::optional<COLORREF> StripColor(const Strip& s, const unsigned* pixels,
                                   LONG left, int width, bool light) {
    // At most 124 distinct bins. Preserve traversal order and tie breaking.
    struct Bin { unsigned key; int n, r, g, b; };
    Bin bins[kColumns * kRows]{};
    int used = 0, best = 0;
    for (int i = 0; i < kColumns; ++i) {
        if (s.roots[i] != s.target ||
            GetAncestor(WindowFromPoint({s.x[i], s.top + 1}), GA_ROOT) != s.target)
            continue;
        for (int y = 0; y < kRows; ++y) {
            unsigned v = pixels[y * width + (s.x[i] - left)];
            int r = (v >> 16) & 255, g = (v >> 8) & 255, b = v & 255;
            unsigned key = ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
            int j = 0;
            while (j < used && bins[j].key != key) ++j;
            if (j == used) bins[used++].key = key;
            Bin& bin = bins[j];
            bin.r += r;
            bin.g += g;
            bin.b += b;
            if (++bin.n > bins[best].n) best = j;
        }
    }
    const Bin& bin = bins[best];
    if (bin.n < 12) return std::nullopt;
    return AdjustContrast(bin.r / bin.n, bin.g / bin.n, bin.b / bin.n, light);
}

// Used only by the event worker to decide whether an idle read can be skipped.
bool g_passUnchanged;

void ApplySample(const Strip& s, std::optional<COLORREF> color) {
    if (!color) g_passUnchanged = false;
    if (!color || g_specialViewMode.IsActive() ||
        !g_monitorState.HasMaximizedWindow(s.monitor) ||
        MonitorFromWindow(s.bar, MONITOR_DEFAULTTONULL) != s.monitor ||
        !IsTaskbarWindow(s.bar)) return;
    {
        std::lock_guard<std::mutex> lock(g_adaptiveMutex);
        auto it = g_adaptiveColors.find(s.bar);
        if (it != g_adaptiveColors.end() && it->second == *color) return;
        g_passUnchanged = false;
        g_adaptiveColors[s.bar] = *color;
    }
    if (!SetTaskbarStyle(s.bar)) ClearAdaptiveColor(s.bar);
}

// Worker-only. Keep one resolved color per recent window, never image data.
struct RecentColor {
    HWND window, bar;
    HMONITOR monitor;
    COLORREF color;
    ULONGLONG sampled;
};
RecentColor g_recent[8]{};

void RememberSample(const Strip& s, std::optional<COLORREF> color) {
    if (!color) return;
    auto* slot = &g_recent[0];
    for (auto& entry : g_recent) {
        if (entry.window == s.target) {
            slot = &entry;
            break;
        }
        if (entry.sampled < slot->sampled) slot = &entry;
    }
    *slot = {s.target, s.bar, s.monitor, *color, GetTickCount64()};
}

bool RestoreRecentColor(HWND window, HMONITOR monitor) {
    for (const auto& entry : g_recent) {
        if (entry.window != window || entry.monitor != monitor ||
            GetTickCount64() - entry.sampled > 120000) continue;
        // Recheck visible ownership, fullscreen and capture restrictions before reuse.
        Strip s;
        if (!PrepareStrip(entry.bar, monitor, s, window) || s.target != window ||
            GetForegroundWindow() != window) return false;
        ApplySample(s, entry.color);
        return true;
    }
    return false;
}

// A single transient DIB for contiguous strips. Never cross a gap or retain pixels.
bool CaptureStrips(const Strip& a, const Strip* b = nullptr) {
    LONG left = a.x[0], right = a.x[kColumns - 1];
    if (b) {
        left = std::min(left, b->x[0]);
        right = std::max(right, b->x[kColumns - 1]);
    }
    int width = right - left + 1;
    if (width > 32768) return false;
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -kRows;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bmp = mem ? CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
    HGDIOBJ prev = bmp ? SelectObject(mem, bmp) : nullptr;
    bool selected = prev && prev != HGDI_ERROR;
    bool ok = selected && bits &&
        BitBlt(mem, 0, 0, width, kRows, screen, left, a.top, SRCCOPY) && GdiFlush();
    std::optional<COLORREF> first, second;
    if (ok) {
        DWORD light = 0, size = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
        auto px = static_cast<const unsigned*>(bits);
        first = StripColor(a, px, left, width, light);
        if (b) second = StripColor(*b, px, left, width, light);
    }
    if (selected) SelectObject(mem, prev);
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    RememberSample(a, first);
    if (b) RememberSample(*b, second);
    ApplySample(a, first);
    if (b) ApplySample(*b, second);
    return ok;
}

void RefreshAdaptiveColors(HMONITOR only = nullptr) {
    if (g_specialViewMode.IsActive() || !g_monitorState.AnyMaximized()) return;
    std::optional<Strip> pending;
    auto visit = [&](HWND bar) {
        DWORD pid = 0;
        if (!GetWindowThreadProcessId(bar, &pid) || pid != GetCurrentProcessId()) return;
        HMONITOR mon = MonitorFromWindow(bar, MONITOR_DEFAULTTONULL);
        if (only && mon != only) return;
        if (!mon || !g_monitorState.HasMaximizedWindow(mon)) {
            ClearAdaptiveColor(bar);
            return;
        }
        Strip s;
        if (!PrepareStrip(bar, mon, s)) {
            g_passUnchanged = false;
            return;
        }
        if (pending) {
            if (pending->top == s.top &&
                (pending->work.right == s.work.left || s.work.right == pending->work.left) &&
                CaptureStrips(*pending, &s)) {
                pending.reset();
                return;
            }
            CaptureStrips(*pending);
        }
        pending = s;
    };
    if (HWND primary = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        visit(primary);
        if (only && pending) {
            CaptureStrips(*pending);
            return;
        }
    }
    HWND bar = nullptr;
    while ((bar = FindWindowExW(nullptr, bar, L"Shell_SecondaryTrayWnd", nullptr))) visit(bar);
    if (pending) CaptureStrips(*pending);
}

// Only the out-of-context WinEvent thread touches these deadlines. A move
// between monitors or multiple pending changes need a single combined pass.
ULONGLONG g_due, g_earliest, g_nextSwitch;
struct PendingCheck {
    HMONITOR monitor = nullptr;
    bool all = false;

    void Add(HMONITOR next) {
        if (!next || (monitor && monitor != next)) all = true;
        monitor = next;
    }
};
PendingCheck g_pending;

void RequestSample(HMONITOR monitor) {
    g_pending.Add(monitor);
    ULONGLONG deadline = std::max(GetTickCount64() + 65, g_earliest);
    if (!g_due || deadline < g_due) g_due = deadline;
}

struct PollState {
    ULONGLONG lastFull = 0;
    int stable = 0;

    void Run(ULONGLONG now, PendingCheck request) {
        const auto elapsed = now - lastFull;
        // Fold a due background check into the same capture. A run of rapid
        // switches must never starve another display of content updates.
        HMONITOR only = request.all || elapsed >= 750 ? nullptr : request.monitor;
        g_due = now + 750;
        if (!request.all && !request.monitor && stable >= 3 && elapsed < 1500) {
            LASTINPUTINFO input{sizeof(input)};
            if (GetLastInputInfo(&input) && GetTickCount() - input.dwTime >= 5000) {
                g_due = lastFull + 1500;
                return;
            }
        }
        g_passUnchanged = true;
        g_earliest = now + 150;
        RefreshAdaptiveColors(only);
        if (!only) {
            lastFull = now;
            stable = g_passUnchanged ? std::min(stable + 1, 3) : 0;
        } else if (!g_passUnchanged) {
            stable = 0;
        }
    }
};


void CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook,
                           DWORD event,
                           HWND hWnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD dwEventThread,
                           DWORD dwmsEventTime) {
    if (!hWnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF ||
        (GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD)) {
        return;
    }

    HWND hParentWnd = GetAncestor(hWnd, GA_PARENT);
    if (hParentWnd && hParentWnd != GetDesktopWindow()) {
        return;
    }

    if (event == EVENT_OBJECT_DESTROY) {
        for (auto& entry : g_recent) {
            if (entry.window == hWnd || entry.bar == hWnd) entry = {};
        }
    }
    if (IsTaskbarWindow(hWnd)) return;

    auto logEvent = [event, hWnd] {
        Wh_Log(
            L"Event %s for %s",
            [](DWORD event) -> PCWSTR {
                switch (event) {
                    case EVENT_SYSTEM_FOREGROUND:
                        return L"FOREGROUND";
                    case EVENT_OBJECT_CREATE:
                        return L"OBJECT_CREATE";
                    case EVENT_OBJECT_DESTROY:
                        return L"OBJECT_DESTROY";
                    case EVENT_OBJECT_SHOW:
                        return L"OBJECT_SHOW";
                    case EVENT_OBJECT_HIDE:
                        return L"OBJECT_HIDE";
                    case EVENT_OBJECT_LOCATIONCHANGE:
                        return L"OBJECT_LOCATIONCHANGE";
                    case EVENT_OBJECT_CLOAKED:
                        return L"OBJECT_CLOAKED";
                    case EVENT_OBJECT_UNCLOAKED:
                        return L"OBJECT_UNCLOAKED";
                    default:
                        return L"UNKNOWN";
                }
            }(event),
            GetWindowLogInfo(hWnd).c_str());
    };

    // Check for Multitasking View (Win+Tab) window state changes.
    if (event != EVENT_OBJECT_LOCATIONCHANGE && event != EVENT_SYSTEM_FOREGROUND &&
        IsMultitaskingViewWindow(hWnd)) {
        bool entering = event == EVENT_OBJECT_SHOW ||
                        event == EVENT_OBJECT_UNCLOAKED ||
                        event == EVENT_OBJECT_CREATE;
        bool leaving = event == EVENT_OBJECT_HIDE ||
                       event == EVENT_OBJECT_CLOAKED ||
                       event == EVENT_OBJECT_DESTROY;

        if (entering) {
            Wh_Log(L"MultitaskingView entering");
            if (g_specialViewMode.SetMode(
                    SpecialViewModeState::Mode::MultitaskingView)) {
                UpdateAllTaskbarStyles();
            }
        } else if (leaving) {
            Wh_Log(L"MultitaskingView leaving");
            if (g_specialViewMode.ClearMode(
                    SpecialViewModeState::Mode::MultitaskingView)) {
                UpdateAllTaskbarStyles();
                RequestSample();
            }
        }

        return;
    }

    std::vector<MonitorState::MonitorChange> changes;

    if (event == EVENT_OBJECT_DESTROY) {
        logEvent();

        // Window is being destroyed, remove it from tracking
        changes = g_monitorState.RemoveWindow(hWnd);
    } else if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_CLOAKED) {
        logEvent();

        // Window is being hidden or cloaked, mark it as inactive
        changes = g_monitorState.RemoveWindow(hWnd);
    } else {
        // Use cached taskbar thread ID and shell window for candidate check
        DWORD dwTaskbarThreadId;
        HWND hShellWindow;
        g_monitorState.GetCachedState(&dwTaskbarThreadId, &hShellWindow);

        HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);

        // Check if window is an active candidate (visible, not cloaked, etc.)
        bool isCandidate =
            IsWindowActiveCandidate(hWnd, dwTaskbarThreadId, hShellWindow);

        if (isCandidate) {
            logEvent();
        }

        // Check if window is maximized or fullscreen
        bool isActive =
            isCandidate && IsWindowMaximizedOrFullscreen(hWnd, monitor);

        changes = g_monitorState.UpdateWindowState(hWnd, isActive, monitor);
        if (event == EVENT_SYSTEM_FOREGROUND && !g_specialViewMode.IsActive() &&
            GetForegroundWindow() == hWnd) {
            if (isActive && IsZoomed(hWnd)) {
                g_pending.Add(monitor);
                bool known = RestoreRecentColor(hWnd, monitor);
                // Yield one tick for a known window. On first appearance allow
                // the app to paint over its initial blank surface. Coalesce bursts.
                ULONGLONG now = GetTickCount64();
                g_due = std::max(now + (known ? 1 : 24), g_nextSwitch);
                g_nextSwitch = now + 60;
            } else {
                RequestSample(monitor);
            }
        }
    }

    // Update taskbar style for each monitor that changed
    // (but not if in special view mode - handlers will restore when done)
    if (!g_specialViewMode.IsActive()) {
        for (const auto& change : changes) {
            Wh_Log(L"Monitor %p state changed to %s", change.monitor,
                   change.hasMaximized ? L"maximized" : L"not maximized");
            UpdateTaskbarStyleForMonitor(change.monitor, change.hasMaximized);
        }
    }
}

void CALLBACK PeekEventProc(HWINEVENTHOOK hWinEventHook,
                            DWORD event,
                            HWND hWnd,
                            LONG idObject,
                            LONG idChild,
                            DWORD dwEventThread,
                            DWORD dwmsEventTime) {
    bool entering = (event == EVENT_SYSTEM_PEEKSTART);
    Wh_Log(L"Peek %s", entering ? L"start" : L"end");

    if (entering) {
        if (g_specialViewMode.SetMode(SpecialViewModeState::Mode::Peek)) {
            UpdateAllTaskbarStyles();
        }
    } else {
        if (g_specialViewMode.ClearMode(SpecialViewModeState::Mode::Peek)) {
            UpdateAllTaskbarStyles();
            RequestSample();
        }
    }
}

DWORD WINAPI WinEventHookThread(LPVOID lpThreadParameter) {
    HWINEVENTHOOK winObjectEventHook1 =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook1) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winObjectEventHook2 = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook2) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winObjectEventHook3 =
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook3) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winPeekEventHook =
        SetWinEventHook(EVENT_SYSTEM_PEEKSTART, EVENT_SYSTEM_PEEKEND, nullptr,
                        PeekEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winPeekEventHook) {
        Wh_Log(L"Error: SetWinEventHook for PEEK");
    }

    HWINEVENTHOOK foreground = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    g_due = GetTickCount64();
    g_earliest = 0;
    g_nextSwitch = 0;
    g_pending = {};
    PollState poll;
    for (;;) {
        if (WaitForSingleObject(g_stopEvent, 0) != WAIT_TIMEOUT) break;
        // PeekMessage delivers out-of-context WinEvents even when it returns FALSE.
        MSG msg;
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        DWORD wait = INFINITE;
        if (!g_specialViewMode.IsActive() && g_monitorState.AnyMaximized()) {
            ULONGLONG now = GetTickCount64();
            if (!g_due || now >= g_due) {
                auto request = g_pending;
                g_pending = {};
                poll.Run(now, request);
                continue;
            }
            wait = static_cast<DWORD>(g_due - now);
        } else {
            g_due = 0;
            g_pending = {};
            poll = {};
        }
        DWORD result = MsgWaitForMultipleObjectsEx(
            1, &g_stopEvent, wait, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_FAILED) break;
    }

    if (foreground) UnhookWinEvent(foreground);
    for (auto& entry : g_recent) entry = {};
    {std::lock_guard<std::mutex> lock(g_adaptiveMutex);g_adaptiveColors.clear();}
    if (winObjectEventHook1) {
        UnhookWinEvent(winObjectEventHook1);
    }

    if (winObjectEventHook2) {
        UnhookWinEvent(winObjectEventHook2);
    }

    if (winObjectEventHook3) {
        UnhookWinEvent(winObjectEventHook3);
    }

    if (winPeekEventHook) {
        UnhookWinEvent(winPeekEventHook);
    }

    g_specialViewMode.Reset();
    g_monitorState.Clear();

    return 0;
}

void PopulateMonitorState() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    DWORD dwTaskbarThreadId =
        hTaskbarWnd ? GetWindowThreadProcessId(hTaskbarWnd, nullptr) : 0;
    HWND hShellWindow = GetShellWindow();

    // Hold the lock for the entire repopulation to ensure atomicity.
    // Also caches taskbar thread ID and shell window for event processing.
    auto lock = g_monitorState.BeginRepopulate(dwTaskbarThreadId, hShellWindow);

    auto enumWindowsProc = [&](HWND hWnd) -> BOOL {
        if (!IsWindowActiveCandidate(hWnd, dwTaskbarThreadId, hShellWindow)) {
            return TRUE;
        }

        HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
        if (IsWindowMaximizedOrFullscreen(hWnd, monitor)) {
            Wh_Log(L"Initial scan: tracking %s",
                   GetWindowLogInfo(hWnd).c_str());
            g_monitorState.AddWindowWhileLocked(hWnd, monitor);
        }

        return TRUE;
    };

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowsProc)*>(lParam);
            return proc(hWnd);
        },
        reinterpret_cast<LPARAM>(&enumWindowsProc));
}

void EnsureMonitoringThreadStarted() {
    if (!g_settings.onlyWhenMaximized || g_winEventHookThread) {
        return;
    }

    std::lock_guard<std::mutex> guard(g_winEventHookThreadMutex);
    if (!g_winEventHookThread) {
        g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_stopEvent) return;
        PopulateMonitorState();
        g_winEventHookThread =
            CreateThread(nullptr, 0, WinEventHookThread, nullptr, 0, nullptr);
        if (!g_winEventHookThread) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
    }
}

BOOL WINAPI SetWindowCompositionAttribute_Hook(
    HWND hWnd,
    const WINDOWCOMPOSITIONATTRIBDATA* pAttrData) {
    auto original = [=]() {
        return SetWindowCompositionAttribute_Original(hWnd, pAttrData);
    };

    if (pAttrData->attrib != WCA_ACCENT_POLICY) {
        return original();
    }

    DWORD dwProcessId = 0;
    if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
        dwProcessId != GetCurrentProcessId()) {
        return original();
    }

    if (!IsTaskbarWindow(hWnd)) {
        return original();
    }

    EnsureMonitoringThreadStarted();
    return ApplyTaskbarStyleForWindow(hWnd);
}

void LoadSettings() {
    PCWSTR backgroundStyle = Wh_GetStringSetting(L"backgroundStyle");
    g_settings.style.backgroundStyle = BackgroundStyle::blur;
    if (wcscmp(backgroundStyle, L"acrylicBlur") == 0) {
        g_settings.style.backgroundStyle = BackgroundStyle::acrylicBlur;
    } else if (wcscmp(backgroundStyle, L"color") == 0) {
        g_settings.style.backgroundStyle = BackgroundStyle::color;
    }
    Wh_FreeStringSetting(backgroundStyle);

    int red = Wh_GetIntSetting(L"color.red");
    int green = Wh_GetIntSetting(L"color.green");
    int blue = Wh_GetIntSetting(L"color.blue");
    bool accentColor = Wh_GetIntSetting(L"color.accentColor");
    int transparency = Wh_GetIntSetting(L"color.transparency");

    g_settings.style.color = (COLORREF)((BYTE)red | ((WORD)((BYTE)green) << 8) |
                                        (((DWORD)(BYTE)blue) << 16) |
                                        (((DWORD)(BYTE)transparency) << 24));
    g_settings.style.accentColor = accentColor;

    g_settings.onlyWhenMaximized = Wh_GetIntSetting(L"onlyWhenMaximized");

    g_settings.excludedPrograms.clear();

    for (int i = 0;; i++) {
        PCWSTR program = Wh_GetStringSetting(L"excludedPrograms[%d]", i);

        bool hasProgram = *program;
        if (hasProgram) {
            std::wstring programUpper = program;
            LCMapStringEx(
                LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, &programUpper[0],
                static_cast<int>(programUpper.length()), &programUpper[0],
                static_cast<int>(programUpper.length()), nullptr, nullptr, 0);

            g_settings.excludedPrograms.insert(std::move(programUpper));
        }

        Wh_FreeStringSetting(program);

        if (!hasProgram) {
            break;
        }
    }

    if (Wh_GetIntSetting(L"styleForDarkMode.use")) {
        TaskbarStyle style{};

        PCWSTR backgroundStyle =
            Wh_GetStringSetting(L"styleForDarkMode.backgroundStyle");
        style.backgroundStyle = BackgroundStyle::blur;
        if (wcscmp(backgroundStyle, L"acrylicBlur") == 0) {
            style.backgroundStyle = BackgroundStyle::acrylicBlur;
        } else if (wcscmp(backgroundStyle, L"color") == 0) {
            style.backgroundStyle = BackgroundStyle::color;
        }
        Wh_FreeStringSetting(backgroundStyle);

        int red = Wh_GetIntSetting(L"styleForDarkMode.color.red");
        int green = Wh_GetIntSetting(L"styleForDarkMode.color.green");
        int blue = Wh_GetIntSetting(L"styleForDarkMode.color.blue");
        int transparency =
            Wh_GetIntSetting(L"styleForDarkMode.color.transparency");
        style.accentColor = Wh_GetIntSetting(L"styleForDarkMode.color.accentColor");

        style.color = (COLORREF)((BYTE)red | ((WORD)((BYTE)green) << 8) |
                                 (((DWORD)(BYTE)blue) << 16) |
                                 (((DWORD)(BYTE)transparency) << 24));

        g_settings.darkModeStyle = std::move(style);
    } else {
        g_settings.darkModeStyle.reset();
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    HMODULE hUser32 =
        GetModuleHandleW(L"user32.dll");
    if (!hUser32) {
        Wh_Log(L"Error loading user32.dll");
        return FALSE;
    }

    SetWindowCompositionAttribute_t pSetWindowCompositionAttribute =
        (SetWindowCompositionAttribute_t)GetProcAddress(
            hUser32, "SetWindowCompositionAttribute");
    if (!pSetWindowCompositionAttribute) {
        Wh_Log(L"Error getting SetWindowCompositionAttribute");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(pSetWindowCompositionAttribute,
                                        SetWindowCompositionAttribute_Hook,
                                        &SetWindowCompositionAttribute_Original)) {
        return FALSE;
    }

    pGetWindowBand = (GetWindowBand_t)GetProcAddress(hUser32, "GetWindowBand");

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    WNDCLASS wndclass;
    if (GetClassInfo(GetModuleHandle(nullptr), L"Shell_TrayWnd", &wndclass)) {
        UpdateAllTaskbarStyles();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_winEventHookThread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_winEventHookThread, INFINITE);
        CloseHandle(g_winEventHookThread);
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        g_winEventHookThread = nullptr;
    }

    std::unordered_set<HWND> secondaryTaskbarWindows;
    HWND hWnd = FindTaskbarWindows(&secondaryTaskbarWindows);
    if (hWnd) {
        ResetTaskbarStyle(hWnd);
    }

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        ResetTaskbarStyle(hSecondaryWnd);
    }
}

// Let Windhawk reload this mod so settings are immutable for all readers.
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}

/*
                    GNU GENERAL PUBLIC LICENSE
                       Version 3, 29 June 2007

 Copyright (C) 2007 Free Software Foundation, Inc. <https://fsf.org/>
 Everyone is permitted to copy and distribute verbatim copies
 of this license document, but changing it is not allowed.

                            Preamble

  The GNU General Public License is a free, copyleft license for
software and other kinds of works.

  The licenses for most software and other practical works are designed
to take away your freedom to share and change the works.  By contrast,
the GNU General Public License is intended to guarantee your freedom to
share and change all versions of a program--to make sure it remains free
software for all its users.  We, the Free Software Foundation, use the
GNU General Public License for most of our software; it applies also to
any other work released this way by its authors.  You can apply it to
your programs, too.

  When we speak of free software, we are referring to freedom, not
price.  Our General Public Licenses are designed to make sure that you
have the freedom to distribute copies of free software (and charge for
them if you wish), that you receive source code or can get it if you
want it, that you can change the software or use pieces of it in new
free programs, and that you know you can do these things.

  To protect your rights, we need to prevent others from denying you
these rights or asking you to surrender the rights.  Therefore, you have
certain responsibilities if you distribute copies of the software, or if
you modify it: responsibilities to respect the freedom of others.

  For example, if you distribute copies of such a program, whether
gratis or for a fee, you must pass on to the recipients the same
freedoms that you received.  You must make sure that they, too, receive
or can get the source code.  And you must show them these terms so they
know their rights.

  Developers that use the GNU GPL protect your rights with two steps:
(1) assert copyright on the software, and (2) offer you this License
giving you legal permission to copy, distribute and/or modify it.

  For the developers' and authors' protection, the GPL clearly explains
that there is no warranty for this free software.  For both users' and
authors' sake, the GPL requires that modified versions be marked as
changed, so that their problems will not be attributed erroneously to
authors of previous versions.

  Some devices are designed to deny users access to install or run
modified versions of the software inside them, although the manufacturer
can do so.  This is fundamentally incompatible with the aim of
protecting users' freedom to change the software.  The systematic
pattern of such abuse occurs in the area of products for individuals to
use, which is precisely where it is most unacceptable.  Therefore, we
have designed this version of the GPL to prohibit the practice for those
products.  If such problems arise substantially in other domains, we
stand ready to extend this provision to those domains in future versions
of the GPL, as needed to protect the freedom of users.

  Finally, every program is threatened constantly by software patents.
States should not allow patents to restrict development and use of
software on general-purpose computers, but in those that do, we wish to
avoid the special danger that patents applied to a free program could
make it effectively proprietary.  To prevent this, the GPL assures that
patents cannot be used to render the program non-free.

  The precise terms and conditions for copying, distribution and
modification follow.

                       TERMS AND CONDITIONS

  0. Definitions.

  "This License" refers to version 3 of the GNU General Public License.

  "Copyright" also means copyright-like laws that apply to other kinds of
works, such as semiconductor masks.

  "The Program" refers to any copyrightable work licensed under this
License.  Each licensee is addressed as "you".  "Licensees" and
"recipients" may be individuals or organizations.

  To "modify" a work means to copy from or adapt all or part of the work
in a fashion requiring copyright permission, other than the making of an
exact copy.  The resulting work is called a "modified version" of the
earlier work or a work "based on" the earlier work.

  A "covered work" means either the unmodified Program or a work based
on the Program.

  To "propagate" a work means to do anything with it that, without
permission, would make you directly or secondarily liable for
infringement under applicable copyright law, except executing it on a
computer or modifying a private copy.  Propagation includes copying,
distribution (with or without modification), making available to the
public, and in some countries other activities as well.

  To "convey" a work means any kind of propagation that enables other
parties to make or receive copies.  Mere interaction with a user through
a computer network, with no transfer of a copy, is not conveying.

  An interactive user interface displays "Appropriate Legal Notices"
to the extent that it includes a convenient and prominently visible
feature that (1) displays an appropriate copyright notice, and (2)
tells the user that there is no warranty for the work (except to the
extent that warranties are provided), that licensees may convey the
work under this License, and how to view a copy of this License.  If
the interface presents a list of user commands or options, such as a
menu, a prominent item in the list meets this criterion.

  1. Source Code.

  The "source code" for a work means the preferred form of the work
for making modifications to it.  "Object code" means any non-source
form of a work.

  A "Standard Interface" means an interface that either is an official
standard defined by a recognized standards body, or, in the case of
interfaces specified for a particular programming language, one that
is widely used among developers working in that language.

  The "System Libraries" of an executable work include anything, other
than the work as a whole, that (a) is included in the normal form of
packaging a Major Component, but which is not part of that Major
Component, and (b) serves only to enable use of the work with that
Major Component, or to implement a Standard Interface for which an
implementation is available to the public in source code form.  A
"Major Component", in this context, means a major essential component
(kernel, window system, and so on) of the specific operating system
(if any) on which the executable work runs, or a compiler used to
produce the work, or an object code interpreter used to run it.

  The "Corresponding Source" for a work in object code form means all
the source code needed to generate, install, and (for an executable
work) run the object code and to modify the work, including scripts to
control those activities.  However, it does not include the work's
System Libraries, or general-purpose tools or generally available free
programs which are used unmodified in performing those activities but
which are not part of the work.  For example, Corresponding Source
includes interface definition files associated with source files for
the work, and the source code for shared libraries and dynamically
linked subprograms that the work is specifically designed to require,
such as by intimate data communication or control flow between those
subprograms and other parts of the work.

  The Corresponding Source need not include anything that users
can regenerate automatically from other parts of the Corresponding
Source.

  The Corresponding Source for a work in source code form is that
same work.

  2. Basic Permissions.

  All rights granted under this License are granted for the term of
copyright on the Program, and are irrevocable provided the stated
conditions are met.  This License explicitly affirms your unlimited
permission to run the unmodified Program.  The output from running a
covered work is covered by this License only if the output, given its
content, constitutes a covered work.  This License acknowledges your
rights of fair use or other equivalent, as provided by copyright law.

  You may make, run and propagate covered works that you do not
convey, without conditions so long as your license otherwise remains
in force.  You may convey covered works to others for the sole purpose
of having them make modifications exclusively for you, or provide you
with facilities for running those works, provided that you comply with
the terms of this License in conveying all material for which you do
not control copyright.  Those thus making or running the covered works
for you must do so exclusively on your behalf, under your direction
and control, on terms that prohibit them from making any copies of
your copyrighted material outside their relationship with you.

  Conveying under any other circumstances is permitted solely under
the conditions stated below.  Sublicensing is not allowed; section 10
makes it unnecessary.

  3. Protecting Users' Legal Rights From Anti-Circumvention Law.

  No covered work shall be deemed part of an effective technological
measure under any applicable law fulfilling obligations under article
11 of the WIPO copyright treaty adopted on 20 December 1996, or
similar laws prohibiting or restricting circumvention of such
measures.

  When you convey a covered work, you waive any legal power to forbid
circumvention of technological measures to the extent such circumvention
is effected by exercising rights under this License with respect to
the covered work, and you disclaim any intention to limit operation or
modification of the work as a means of enforcing, against the work's
users, your or third parties' legal rights to forbid circumvention of
technological measures.

  4. Conveying Verbatim Copies.

  You may convey verbatim copies of the Program's source code as you
receive it, in any medium, provided that you conspicuously and
appropriately publish on each copy an appropriate copyright notice;
keep intact all notices stating that this License and any
non-permissive terms added in accord with section 7 apply to the code;
keep intact all notices of the absence of any warranty; and give all
recipients a copy of this License along with the Program.

  You may charge any price or no price for each copy that you convey,
and you may offer support or warranty protection for a fee.

  5. Conveying Modified Source Versions.

  You may convey a work based on the Program, or the modifications to
produce it from the Program, in the form of source code under the
terms of section 4, provided that you also meet all of these conditions:

    a) The work must carry prominent notices stating that you modified
    it, and giving a relevant date.

    b) The work must carry prominent notices stating that it is
    released under this License and any conditions added under section
    7.  This requirement modifies the requirement in section 4 to
    "keep intact all notices".

    c) You must license the entire work, as a whole, under this
    License to anyone who comes into possession of a copy.  This
    License will therefore apply, along with any applicable section 7
    additional terms, to the whole of the work, and all its parts,
    regardless of how they are packaged.  This License gives no
    permission to license the work in any other way, but it does not
    invalidate such permission if you have separately received it.

    d) If the work has interactive user interfaces, each must display
    Appropriate Legal Notices; however, if the Program has interactive
    interfaces that do not display Appropriate Legal Notices, your
    work need not make them do so.

  A compilation of a covered work with other separate and independent
works, which are not by their nature extensions of the covered work,
and which are not combined with it such as to form a larger program,
in or on a volume of a storage or distribution medium, is called an
"aggregate" if the compilation and its resulting copyright are not
used to limit the access or legal rights of the compilation's users
beyond what the individual works permit.  Inclusion of a covered work
in an aggregate does not cause this License to apply to the other
parts of the aggregate.

  6. Conveying Non-Source Forms.

  You may convey a covered work in object code form under the terms
of sections 4 and 5, provided that you also convey the
machine-readable Corresponding Source under the terms of this License,
in one of these ways:

    a) Convey the object code in, or embodied in, a physical product
    (including a physical distribution medium), accompanied by the
    Corresponding Source fixed on a durable physical medium
    customarily used for software interchange.

    b) Convey the object code in, or embodied in, a physical product
    (including a physical distribution medium), accompanied by a
    written offer, valid for at least three years and valid for as
    long as you offer spare parts or customer support for that product
    model, to give anyone who possesses the object code either (1) a
    copy of the Corresponding Source for all the software in the
    product that is covered by this License, on a durable physical
    medium customarily used for software interchange, for a price no
    more than your reasonable cost of physically performing this
    conveying of source, or (2) access to copy the
    Corresponding Source from a network server at no charge.

    c) Convey individual copies of the object code with a copy of the
    written offer to provide the Corresponding Source.  This
    alternative is allowed only occasionally and noncommercially, and
    only if you received the object code with such an offer, in accord
    with subsection 6b.

    d) Convey the object code by offering access from a designated
    place (gratis or for a charge), and offer equivalent access to the
    Corresponding Source in the same way through the same place at no
    further charge.  You need not require recipients to copy the
    Corresponding Source along with the object code.  If the place to
    copy the object code is a network server, the Corresponding Source
    may be on a different server (operated by you or a third party)
    that supports equivalent copying facilities, provided you maintain
    clear directions next to the object code saying where to find the
    Corresponding Source.  Regardless of what server hosts the
    Corresponding Source, you remain obligated to ensure that it is
    available for as long as needed to satisfy these requirements.

    e) Convey the object code using peer-to-peer transmission, provided
    you inform other peers where the object code and Corresponding
    Source of the work are being offered to the general public at no
    charge under subsection 6d.

  A separable portion of the object code, whose source code is excluded
from the Corresponding Source as a System Library, need not be
included in conveying the object code work.

  A "User Product" is either (1) a "consumer product", which means any
tangible personal property which is normally used for personal, family,
or household purposes, or (2) anything designed or sold for incorporation
into a dwelling.  In determining whether a product is a consumer product,
doubtful cases shall be resolved in favor of coverage.  For a particular
product received by a particular user, "normally used" refers to a
typical or common use of that class of product, regardless of the status
of the particular user or of the way in which the particular user
actually uses, or expects or is expected to use, the product.  A product
is a consumer product regardless of whether the product has substantial
commercial, industrial or non-consumer uses, unless such uses represent
the only significant mode of use of the product.

  "Installation Information" for a User Product means any methods,
procedures, authorization keys, or other information required to install
and execute modified versions of a covered work in that User Product from
a modified version of its Corresponding Source.  The information must
suffice to ensure that the continued functioning of the modified object
code is in no case prevented or interfered with solely because
modification has been made.

  If you convey an object code work under this section in, or with, or
specifically for use in, a User Product, and the conveying occurs as
part of a transaction in which the right of possession and use of the
User Product is transferred to the recipient in perpetuity or for a
fixed term (regardless of how the transaction is characterized), the
Corresponding Source conveyed under this section must be accompanied
by the Installation Information.  But this requirement does not apply
if neither you nor any third party retains the ability to install
modified object code on the User Product (for example, the work has
been installed in ROM).

  The requirement to provide Installation Information does not include a
requirement to continue to provide support service, warranty, or updates
for a work that has been modified or installed by the recipient, or for
the User Product in which it has been modified or installed.  Access to a
network may be denied when the modification itself materially and
adversely affects the operation of the network or violates the rules and
protocols for communication across the network.

  Corresponding Source conveyed, and Installation Information provided,
in accord with this section must be in a format that is publicly
documented (and with an implementation available to the public in
source code form), and must require no special password or key for
unpacking, reading or copying.

  7. Additional Terms.

  "Additional permissions" are terms that supplement the terms of this
License by making exceptions from one or more of its conditions.
Additional permissions that are applicable to the entire Program shall
be treated as though they were included in this License, to the extent
that they are valid under applicable law.  If additional permissions
apply only to part of the Program, that part may be used separately
under those permissions, but the entire Program remains governed by
this License without regard to the additional permissions.

  When you convey a copy of a covered work, you may at your option
remove any additional permissions from that copy, or from any part of
it.  (Additional permissions may be written to require their own
removal in certain cases when you modify the work.)  You may place
additional permissions on material, added by you to a covered work,
for which you have or can give appropriate copyright permission.

  Notwithstanding any other provision of this License, for material you
add to a covered work, you may (if authorized by the copyright holders of
that material) supplement the terms of this License with terms:

    a) Disclaiming warranty or limiting liability differently from the
    terms of sections 15 and 16 of this License; or

    b) Requiring preservation of specified reasonable legal notices or
    author attributions in that material or in the Appropriate Legal
    Notices displayed by works containing it; or

    c) Prohibiting misrepresentation of the origin of that material, or
    requiring that modified versions of such material be marked in
    reasonable ways as different from the original version; or

    d) Limiting the use for publicity purposes of names of licensors or
    authors of the material; or

    e) Declining to grant rights under trademark law for use of some
    trade names, trademarks, or service marks; or

    f) Requiring indemnification of licensors and authors of that
    material by anyone who conveys the material (or modified versions of
    it) with contractual assumptions of liability to the recipient, for
    any liability that these contractual assumptions directly impose on
    those licensors and authors.

  All other non-permissive additional terms are considered "further
restrictions" within the meaning of section 10.  If the Program as you
received it, or any part of it, contains a notice stating that it is
governed by this License along with a term that is a further
restriction, you may remove that term.  If a license document contains
a further restriction but permits relicensing or conveying under this
License, you may add to a covered work material governed by the terms
of that license document, provided that the further restriction does
not survive such relicensing or conveying.

  If you add terms to a covered work in accord with this section, you
must place, in the relevant source files, a statement of the
additional terms that apply to those files, or a notice indicating
where to find the applicable terms.

  Additional terms, permissive or non-permissive, may be stated in the
form of a separately written license, or stated as exceptions;
the above requirements apply either way.

  8. Termination.

  You may not propagate or modify a covered work except as expressly
provided under this License.  Any attempt otherwise to propagate or
modify it is void, and will automatically terminate your rights under
this License (including any patent licenses granted under the third
paragraph of section 11).

  However, if you cease all violation of this License, then your
license from a particular copyright holder is reinstated (a)
provisionally, unless and until the copyright holder explicitly and
finally terminates your license, and (b) permanently, if the copyright
holder fails to notify you of the violation by some reasonable means
prior to 60 days after the cessation.

  Moreover, your license from a particular copyright holder is
reinstated permanently if the copyright holder notifies you of the
violation by some reasonable means, this is the first time you have
received notice of violation of this License (for any work) from that
copyright holder, and you cure the violation prior to 30 days after
your receipt of the notice.

  Termination of your rights under this section does not terminate the
licenses of parties who have received copies or rights from you under
this License.  If your rights have been terminated and not permanently
reinstated, you do not qualify to receive new licenses for the same
material under section 10.

  9. Acceptance Not Required for Having Copies.

  You are not required to accept this License in order to receive or
run a copy of the Program.  Ancillary propagation of a covered work
occurring solely as a consequence of using peer-to-peer transmission
to receive a copy likewise does not require acceptance.  However,
nothing other than this License grants you permission to propagate or
modify any covered work.  These actions infringe copyright if you do
not accept this License.  Therefore, by modifying or propagating a
covered work, you indicate your acceptance of this License to do so.

  10. Automatic Licensing of Downstream Recipients.

  Each time you convey a covered work, the recipient automatically
receives a license from the original licensors, to run, modify and
propagate that work, subject to this License.  You are not responsible
for enforcing compliance by third parties with this License.

  An "entity transaction" is a transaction transferring control of an
organization, or substantially all assets of one, or subdividing an
organization, or merging organizations.  If propagation of a covered
work results from an entity transaction, each party to that
transaction who receives a copy of the work also receives whatever
licenses to the work the party's predecessor in interest had or could
give under the previous paragraph, plus a right to possession of the
Corresponding Source of the work from the predecessor in interest, if
the predecessor has it or can get it with reasonable efforts.

  You may not impose any further restrictions on the exercise of the
rights granted or affirmed under this License.  For example, you may
not impose a license fee, royalty, or other charge for exercise of
rights granted under this License, and you may not initiate litigation
(including a cross-claim or counterclaim in a lawsuit) alleging that
any patent claim is infringed by making, using, selling, offering for
sale, or importing the Program or any portion of it.

  11. Patents.

  A "contributor" is a copyright holder who authorizes use under this
License of the Program or a work on which the Program is based.  The
work thus licensed is called the contributor's "contributor version".

  A contributor's "essential patent claims" are all patent claims
owned or controlled by the contributor, whether already acquired or
hereafter acquired, that would be infringed by some manner, permitted
by this License, of making, using, or selling its contributor version,
but do not include claims that would be infringed only as a
consequence of further modification of the contributor version.  For
purposes of this definition, "control" includes the right to grant
patent sublicenses in a manner consistent with the requirements of
this License.

  Each contributor grants you a non-exclusive, worldwide, royalty-free
patent license under the contributor's essential patent claims, to
make, use, sell, offer for sale, import and otherwise run, modify and
propagate the contents of its contributor version.

  In the following three paragraphs, a "patent license" is any express
agreement or commitment, however denominated, not to enforce a patent
(such as an express permission to practice a patent or covenant not to
sue for patent infringement).  To "grant" such a patent license to a
party means to make such an agreement or commitment not to enforce a
patent against the party.

  If you convey a covered work, knowingly relying on a patent license,
and the Corresponding Source of the work is not available for anyone
to copy, free of charge and under the terms of this License, through a
publicly available network server or other readily accessible means,
then you must either (1) cause the Corresponding Source to be so
available, or (2) arrange to deprive yourself of the benefit of the
patent license for this particular work, or (3) arrange, in a manner
consistent with the requirements of this License, to extend the patent
license to downstream recipients.  "Knowingly relying" means you have
actual knowledge that, but for the patent license, your conveying the
covered work in a country, or your recipient's use of the covered work
in a country, would infringe one or more identifiable patents in that
country that you have reason to believe are valid.

  If, pursuant to or in connection with a single transaction or
arrangement, you convey, or propagate by procuring conveyance of, a
covered work, and grant a patent license to some of the parties
receiving the covered work authorizing them to use, propagate, modify
or convey a specific copy of the covered work, then the patent license
you grant is automatically extended to all recipients of the covered
work and works based on it.

  A patent license is "discriminatory" if it does not include within
the scope of its coverage, prohibits the exercise of, or is
conditioned on the non-exercise of one or more of the rights that are
specifically granted under this License.  You may not convey a covered
work if you are a party to an arrangement with a third party that is
in the business of distributing software, under which you make payment
to the third party based on the extent of your activity of conveying
the work, and under which the third party grants, to any of the
parties who would receive the covered work from you, a discriminatory
patent license (a) in connection with copies of the covered work
conveyed by you (or copies made from those copies), or (b) primarily
for and in connection with specific products or compilations that
contain the covered work, unless you entered into that arrangement,
or that patent license was granted, prior to 28 March 2007.

  Nothing in this License shall be construed as excluding or limiting
any implied license or other defenses to infringement that may
otherwise be available to you under applicable patent law.

  12. No Surrender of Others' Freedom.

  If conditions are imposed on you (whether by court order, agreement or
otherwise) that contradict the conditions of this License, they do not
excuse you from the conditions of this License.  If you cannot convey a
covered work so as to satisfy simultaneously your obligations under this
License and any other pertinent obligations, then as a consequence you may
not convey it at all.  For example, if you agree to terms that obligate you
to collect a royalty for further conveying from those to whom you convey
the Program, the only way you could satisfy both those terms and this
License would be to refrain entirely from conveying the Program.

  13. Use with the GNU Affero General Public License.

  Notwithstanding any other provision of this License, you have
permission to link or combine any covered work with a work licensed
under version 3 of the GNU Affero General Public License into a single
combined work, and to convey the resulting work.  The terms of this
License will continue to apply to the part which is the covered work,
but the special requirements of the GNU Affero General Public License,
section 13, concerning interaction through a network will apply to the
combination as such.

  14. Revised Versions of this License.

  The Free Software Foundation may publish revised and/or new versions of
the GNU General Public License from time to time.  Such new versions will
be similar in spirit to the present version, but may differ in detail to
address new problems or concerns.

  Each version is given a distinguishing version number.  If the
Program specifies that a certain numbered version of the GNU General
Public License "or any later version" applies to it, you have the
option of following the terms and conditions either of that numbered
version or of any later version published by the Free Software
Foundation.  If the Program does not specify a version number of the
GNU General Public License, you may choose any version ever published
by the Free Software Foundation.

  If the Program specifies that a proxy can decide which future
versions of the GNU General Public License can be used, that proxy's
public statement of acceptance of a version permanently authorizes you
to choose that version for the Program.

  Later license versions may give you additional or different
permissions.  However, no additional obligations are imposed on any
author or copyright holder as a result of your choosing to follow a
later version.

  15. Disclaimer of Warranty.

  THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY
APPLICABLE LAW.  EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT
HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM "AS IS" WITHOUT WARRANTY
OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO,
THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM
IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF
ALL NECESSARY SERVICING, REPAIR OR CORRECTION.

  16. Limitation of Liability.

  IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING
WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES AND/OR CONVEYS
THE PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY
GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE
USE OR INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF
DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD
PARTIES OR A FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS),
EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF
SUCH DAMAGES.

  17. Interpretation of Sections 15 and 16.

  If the disclaimer of warranty and limitation of liability provided
above cannot be given local legal effect according to their terms,
reviewing courts shall apply local law that most closely approximates
an absolute waiver of all civil liability in connection with the
Program, unless a warranty or assumption of liability accompanies a
copy of the Program in return for a fee.

                     END OF TERMS AND CONDITIONS

            How to Apply These Terms to Your New Programs

  If you develop a new program, and you want it to be of the greatest
possible use to the public, the best way to achieve this is to make it
free software which everyone can redistribute and change under these terms.

  To do so, attach the following notices to the program.  It is safest
to attach them to the start of each source file to most effectively
state the exclusion of warranty; and each file should have at least
the "copyright" line and a pointer to where the full notice is found.

    <one line to give the program's name and a brief idea of what it does.>
    Copyright (C) <year>  <name of author>

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.

Also add information on how to contact you by electronic and paper mail.

  If the program does terminal interaction, make it output a short
notice like this when it starts in an interactive mode:

    <program>  Copyright (C) <year>  <name of author>
    This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'.
    This is free software, and you are welcome to redistribute it
    under certain conditions; type `show c' for details.

The hypothetical commands `show w' and `show c' should show the appropriate
parts of the General Public License.  Of course, your program's commands
might be different; for a GUI interface, you would use an "about box".

  You should also get your employer (if you work as a programmer) or school,
if any, to sign a "copyright disclaimer" for the program, if necessary.
For more information on this, and how to apply and follow the GNU GPL, see
<https://www.gnu.org/licenses/>.

  The GNU General Public License does not permit incorporating your program
into proprietary programs.  If your program is a subroutine library, you
may consider it more useful to permit linking proprietary applications with
the library.  If this is what you want to do, use the GNU Lesser General
Public License instead of this License.  But first, please read
<https://www.gnu.org/licenses/why-not-lgpl.html>.

*/
