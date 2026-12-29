// ==WindhawkMod==
// @id              gnome-like-windows
// @name            GNOME-like Windows
// @description     Brings a GNOME-style desktop to Windows 11 with a black top bar (activities indicator, centered clock, tray), intellihide Dash-to-Dock, bottom Start menu, and Activities overview
// @version         1.0
// @author          wdhairyaa
// @github          https://github.com/wdhairyaa
// @license         MIT
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwmapi -lgdi32 -lgdiplus -lole32 -loleaut32 -lruntimeobject -lshcore -lshell32 -lshlwapi -luser32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# GNOME-like Windows

Brings GNOME Shell's clean layout and Activities overview to Windows 11 (26H2 / build 26300+).

![Default desktop](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/gnome-like-windows/desktop.jpg)

![Activities overview (Blur my Shell off)](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/gnome-like-windows/overview-classic.jpg)

![Activities overview (Blur my Shell on)](https://raw.githubusercontent.com/wdhairyaa/windhawk-mod-assets/main/gnome-like-windows/overview-blur.jpg)

## Features

- **Top bar:** Black small top bar with an Activities virtual desktop indicator, active window label, single-line GNOME clock (`Centered` or `Left`), and native system tray.
- **Notification Center:** Optional toggle (on by default) to open `Win+N` top-center right below the top bar.
- **Dash-to-Dock:** Floating intellihide dock with pinned and running apps, running indicator dots, GTK-style context menu (`New window`, `Pin`/`Unpin`, `Close`, `End task`), and configurable Show Apps button (`Right`, `Left`, or `Off`).
- **Bottom Start menu:** Clicking Show Apps or pressing `Win` opens the native Windows 11 Start menu centered above the dock.
- **Activities overview (optional):** Click the Activities pill or press `Win+Tab` for live window previews, peeking desktops, workspace strip, drag-and-drop between desktops, arrow-key navigation, and `Enter`/`Esc` to dismiss. Turn off to keep native Task View.
- **Blur my Shell mode (optional):** Blurred overview wallpaper with Acrylic top bar and frosted dock pill that smoothly fade transparent in the overview.

## Notes

- **Taskbar Clock Customization:** Disable **Enable GNOME clock format** to use *Taskbar Clock Customization* alongside the top bar.
- **Recommended companion:** *GNOME-like dynamic virtual desktops* (`gnome-dynamic-desktops`) for GNOME's dynamic workspace workflow alongside the top bar indicator and Activities overview.
- **Primary monitor:** The custom top bar, dock, and overview target the primary monitor. Secondary taskbars move to the top via the native layout setting.
- **Compatibility:** Does not use XAML Diagnostics, so it stays compatible with *Taskbar Styler* and similar mods.
- **Notification Center conflicts:** Disable **Center Notification Center at top** if you use *Notification Center Follows Taskbar* or *Shell Flyout Positions*, as they hook the same flyout positioning APIs in `explorer.exe`.
- **Credits:** Top-center Notification Center positioning is integrated with permission ([Asteski/Windhawk-Mods#2](https://github.com/Asteski/Windhawk-Mods/issues/2#issuecomment-8182307381)) from [Notification Center Follows Taskbar](https://windhawk.net/mods/notification-center-follows-taskbar) by **Asteski** (top-center alignment only).
- **System changes:** Overrides `TaskbarLocation` in memory (via a `RegGetValueW` hook in `explorer.exe`, `ShellExperienceHost.exe`, and `ShellHost.exe`) and `TaskbarSize` in memory (in `explorer.exe` only) without writing to the registry. `Pin`/`Unpin` in the dock syncs directly with the Windows taskbar via `IPinnedList3::Modify`.
- **Elevated windows:** Windows UIPI blocks `Win+Tab` interception while an elevated window (e.g. Task Manager, Windhawk editor) is focused; click the Activities pill instead.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- topBar:
  - showActivitiesIndicator: true
    $name: Show Activities workspace indicator
    $description: Shows GNOME-style virtual desktop dots on the extreme left (active desktop morphs into a pill).
  - clockPosition: center
    $name: Clock position
    $description: Places the clock on the left or perfectly centered on the top bar (locked to centered when Show active window label is enabled)
    $options:
    - left: Left
    - center: Centered
  - showActiveWindowLabel: true
    $name: Show active window label
    $description: Displays the active window title (or "Desktop") on the left side of the top bar. Automatically locks Clock position to Centered.
  - enableGnomeClockFormat: true
    $name: Enable GNOME clock format
    $description: Displays date and time on one line in GNOME format (e.g. "Dec 26 02:00 PM"). Disable if using Taskbar Clock Customization.
  - centerNotificationCenter: true
    $name: Center Notification Center at top
    $description: Opens the Notification Center (Win+N) top-center below the top bar. Disable if using Notification Center Follows Taskbar or Shell Flyout Positions to avoid conflicts.
  $name: Top bar
- dock:
  - startButtonPosition: right
    $name: Show Apps / Start button position
    $description: Position of the Start / Show Apps button on the bottom dock
    $options:
    - off: Off
    - left: On the left
    - right: On the right
  - dockPadding: 6
    $name: Dock inner padding (px)
    $description: Symmetrical padding between the dock boundary and icons on all four sides (default 6)
  - dockBottomGap: 6
    $name: Dock bottom gap (px)
    $description: Gap between the floating dock and the bottom edge of the screen (default 6)
  - dockIconSize: 32
    $name: Dock icon size (px)
    $description: Icon size inside the bottom dock in pixels at 100% DPI (default 32)
  $name: Bottom dock
- overview:
  - enableActivitiesOverview: true
    $name: Enable GNOME Activities Overview
    $description: When enabled, clicking the Activities pill or pressing Win+Tab opens the GNOME-style overview (use arrow keys + Enter, or mouse). Disable to leave Windows Task View completely native.
  $name: Activities overview
- blurMyShell:
  - enable: false
    $name: Enable Blur my Shell mode
    $description: Master toggle for Blur my Shell effects (controls the individual element toggles below).
  - blurTopBar: true
    $name: Blur top bar
    $description: Applies live Acrylic blur to the top bar on the desktop and fades it smoothly to transparent inside the overview.
  - blurDock: true
    $name: Blur bottom dock
    $description: Applies a rounded frosted wallpaper blur pill to the bottom dock on the desktop and fades it smoothly to transparent inside the overview.
  - blurOverview: true
    $name: Blur overview background
    $description: Uses a blurred wallpaper backdrop in the Activities overview. When disabled, the classic dark gray backdrop is used (top bar and dock still fade transparent into it).
  $name: Blur my Shell
*/
// ==/WindhawkModSettings==

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000000
#endif

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <commoncontrols.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <objbase.h>
#include <objectarray.h>
#include <propsys.h>
#include <roapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <timeapi.h>
#include <windowsx.h>
#include <winstring.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace winrt::Windows::UI::Xaml;

// ============================================================================
// Process target & settings
// ============================================================================

enum class ProcessTarget {
    Explorer,
    StartMenuExperienceHost,
    FlyoutHost,
};

enum class StartButtonPos {
    Off,
    Left,
    Right,
};

enum class ClockPosition {
    Left,
    Center,
};

struct ModSettings {
    StartButtonPos startButtonPos = StartButtonPos::Right;
    int dockPadding = 6;
    int dockBottomGap = 6;
    int dockIconSize = 32;
    ClockPosition clockPosition = ClockPosition::Center;
    bool showActivitiesIndicator = true;
    bool enableActivitiesOverview = true;
    bool showActiveWindowLabel = true;
    bool enableGnomeClockFormat = true;
    bool centerNotificationCenter = true;
    bool enableBlurMyShell = false;
    bool blurTopBar = true;
    bool blurDock = true;
    bool blurOverview = true;
};

ProcessTarget g_target = ProcessTarget::Explorer;
ModSettings g_settings;
std::mutex g_settingsMutex;
std::atomic<bool> g_unloading = false;
std::atomic<bool> g_overviewEnabledAtomic{true};
std::atomic<bool> g_blurTopBarAtomic{false};
std::atomic<bool> g_blurDockAtomic{false};
std::atomic<bool> g_blurOverviewAtomic{false};
std::atomic<bool> g_centerNotifAtomic{true};
std::atomic<bool> g_overviewOpen{false};
std::atomic<float> g_overviewBlurFade{0.0f};  // 0.0 = desktop, 1.0 = fully in overview

float GetMonitorDpiScale(HMONITOR mon) {
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (mon && SUCCEEDED(GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) && dpiX > 0) {
        return static_cast<float>(dpiX) / 96.0f;
    }
    return 1.0f;
}

std::atomic<HWND> g_cachedTaskbarWnd{nullptr};

HWND FindCurrentProcessTaskbarWnd() {
    HWND cached = g_cachedTaskbarWnd.load(std::memory_order_relaxed);
    if (cached && IsWindow(cached)) {
        return cached;
    }
    struct EnumParam {
        HWND hwnd;
    } param{nullptr};
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            DWORD winPid = 0;
            WCHAR cls[32]{};
            if (GetWindowThreadProcessId(hwnd, &winPid) && winPid == GetCurrentProcessId() &&
                GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                reinterpret_cast<EnumParam*>(lParam)->hwnd = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&param));
    g_cachedTaskbarWnd.store(param.hwnd, std::memory_order_relaxed);
    return param.hwnd;
}

void LoadSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);

    auto pos = WindhawkUtils::StringSetting::make(L"dock.startButtonPosition");
    if (wcscmp(pos.get(), L"off") == 0) {
        g_settings.startButtonPos = StartButtonPos::Off;
    } else if (wcscmp(pos.get(), L"left") == 0) {
        g_settings.startButtonPos = StartButtonPos::Left;
    } else {
        g_settings.startButtonPos = StartButtonPos::Right;
    }

    auto clockPos = WindhawkUtils::StringSetting::make(L"topBar.clockPosition");
    if (wcscmp(clockPos.get(), L"left") == 0) {
        g_settings.clockPosition = ClockPosition::Left;
    } else {
        g_settings.clockPosition = ClockPosition::Center;
    }

    g_settings.dockPadding = std::clamp(Wh_GetIntSetting(L"dock.dockPadding"), 2, 16);
    g_settings.dockBottomGap = std::clamp(Wh_GetIntSetting(L"dock.dockBottomGap"), 0, 24);
    g_settings.dockIconSize = std::clamp(Wh_GetIntSetting(L"dock.dockIconSize"), 20, 48);
    g_settings.showActivitiesIndicator = Wh_GetIntSetting(L"topBar.showActivitiesIndicator") != 0;
    g_settings.enableActivitiesOverview =
        Wh_GetIntSetting(L"overview.enableActivitiesOverview") != 0;
    g_overviewEnabledAtomic.store(g_settings.enableActivitiesOverview, std::memory_order_relaxed);
    g_settings.showActiveWindowLabel = Wh_GetIntSetting(L"topBar.showActiveWindowLabel") != 0;
    g_settings.enableGnomeClockFormat = Wh_GetIntSetting(L"topBar.enableGnomeClockFormat") != 0;
    g_settings.centerNotificationCenter =
        Wh_GetIntSetting(L"topBar.centerNotificationCenter") != 0;
    g_centerNotifAtomic.store(g_settings.centerNotificationCenter, std::memory_order_relaxed);
    g_settings.enableBlurMyShell = Wh_GetIntSetting(L"blurMyShell.enable") != 0;
    g_settings.blurTopBar = Wh_GetIntSetting(L"blurMyShell.blurTopBar") != 0;
    g_settings.blurDock = Wh_GetIntSetting(L"blurMyShell.blurDock") != 0;
    g_settings.blurOverview = Wh_GetIntSetting(L"blurMyShell.blurOverview") != 0;
    g_blurTopBarAtomic.store(g_settings.enableBlurMyShell && g_settings.blurTopBar,
                             std::memory_order_relaxed);
    g_blurDockAtomic.store(g_settings.enableBlurMyShell && g_settings.blurDock,
                           std::memory_order_relaxed);
    g_blurOverviewAtomic.store(g_settings.enableBlurMyShell && g_settings.blurOverview,
                               std::memory_order_relaxed);
}

// ============================================================================
// Cross-thread UI dispatch (WH_CALLWNDPROC — safe across threads)
// ============================================================================

using WindowDispatchProc = void (*)(void* param);

static const UINT g_uiDispatchMsg =
    RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_gnome-like-windows");

struct UiDispatchParam {
    WindowDispatchProc proc;
    void* param;
};

LRESULT CALLBACK UiDispatchCallWndProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_uiDispatchMsg) {
            auto* data = reinterpret_cast<UiDispatchParam*>(cwp->lParam);
            if (data && data->proc) {
                data->proc(data->param);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool RunFromWindowThread(HWND hWnd, WindowDispatchProc proc, void* param) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }
    if (dwThreadId == GetCurrentThreadId()) {
        proc(param);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, UiDispatchCallWndProc, nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    UiDispatchParam data{proc, param};
    SendMessageW(hWnd, g_uiDispatchMsg, 0, reinterpret_cast<LPARAM>(&data));
    UnhookWindowsHookEx(hook);
    return true;
}

FrameworkElement FindChildByName(DependencyObject parent, std::wstring_view name) {
    if (!parent) {
        return nullptr;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (fe.Name() == name) {
                return fe;
            }
        }
        if (auto found = FindChildByName(child, name)) {
            return found;
        }
    }
    return nullptr;
}

FrameworkElement FindChildByClass(DependencyObject parent, std::wstring_view className) {
    if (!parent) {
        return nullptr;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (winrt::get_class_name(child) == className) {
                return fe;
            }
        }
        if (auto found = FindChildByClass(child, className)) {
            return found;
        }
    }
    return nullptr;
}

// ============================================================================
// Subsystem 1: StartMenuExperienceHost.exe (Bottom Start Menu positioning)
// ============================================================================

namespace StartMenuPositioner {

using RoGetActivationFactory_t = decltype(&RoGetActivationFactory);
RoGetActivationFactory_t RoGetActivationFactory_Original = nullptr;

winrt::weak_ref<DependencyObject> g_sizingFrameWeak;
winrt::weak_ref<DependencyObject> g_frameRootWeak;
winrt::event_token g_activatedToken{};
int64_t g_frameRootVAlignToken = 0;
int64_t g_frameRootMarginToken = 0;
int64_t g_sizingTopToken = 0;
int64_t g_sizingLeftToken = 0;
bool g_applying = false;
bool g_hookedCoreWindow = false;
std::optional<VerticalAlignment> g_origVertAlign;
std::optional<HorizontalAlignment> g_origHorizAlign;
std::optional<Thickness> g_origMargin;
std::optional<double> g_origSizingTop;
std::optional<double> g_origSizingLeft;

void UnregisterCallbacksOnUiThread() {
    if (auto cw = winrt::Windows::UI::Core::CoreWindow::GetForCurrentThread()) {
        if (g_activatedToken.value != 0) {
            cw.Activated(g_activatedToken);
            g_activatedToken = {};
        }
    }
    if (auto fr = g_frameRootWeak.get()) {
        if (g_frameRootVAlignToken != 0) {
            fr.UnregisterPropertyChangedCallback(FrameworkElement::VerticalAlignmentProperty(),
                                                 g_frameRootVAlignToken);
            g_frameRootVAlignToken = 0;
        }
        if (g_frameRootMarginToken != 0) {
            fr.UnregisterPropertyChangedCallback(FrameworkElement::MarginProperty(),
                                                 g_frameRootMarginToken);
            g_frameRootMarginToken = 0;
        }
    }
    g_frameRootWeak = nullptr;
    if (auto sf = g_sizingFrameWeak.get()) {
        if (g_sizingTopToken != 0) {
            sf.UnregisterPropertyChangedCallback(Controls::Canvas::TopProperty(), g_sizingTopToken);
            g_sizingTopToken = 0;
        }
        if (g_sizingLeftToken != 0) {
            sf.UnregisterPropertyChangedCallback(Controls::Canvas::LeftProperty(),
                                                 g_sizingLeftToken);
            g_sizingLeftToken = 0;
        }
    }
    g_sizingFrameWeak = nullptr;
    g_hookedCoreWindow = false;
}

BOOL CALLBACK EnumCoreWndProc(HWND hwnd, LPARAM lParam) {
    DWORD winPid = 0;
    GetWindowThreadProcessId(hwnd, &winPid);
    if (winPid != GetCurrentProcessId()) {
        return TRUE;
    }
    WCHAR cls[64]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
    }
    return TRUE;
}

HWND GetCoreWnd() {
    HWND result = nullptr;
    EnumWindows(EnumCoreWndProc, reinterpret_cast<LPARAM>(&result));
    return result;
}

void ApplyBottomPosition() {
    if (g_applying) {
        return;
    }
    g_applying = true;

    try {
        auto window = Window::Current();
        if (!window) {
            g_applying = false;
            return;
        }
        auto content = window.Content().try_as<FrameworkElement>();
        if (!content) {
            g_applying = false;
            return;
        }

        double dockReserve = 0.0;
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            dockReserve = (g_settings.dockIconSize + 12 + g_settings.dockPadding * 2 +
                           g_settings.dockBottomGap + 12);
        }

        if (auto frameRoot = FindChildByName(content, L"FrameRoot")) {
            auto margin = frameRoot.Margin();

            if (g_unloading) {
                if (g_origVertAlign) {
                    frameRoot.VerticalAlignment(*g_origVertAlign);
                    g_origVertAlign.reset();
                }
                if (g_origHorizAlign) {
                    frameRoot.HorizontalAlignment(*g_origHorizAlign);
                    g_origHorizAlign.reset();
                }
                if (g_origMargin) {
                    frameRoot.Margin(*g_origMargin);
                    g_origMargin.reset();
                }
            } else {
                if (!g_origVertAlign) {
                    g_origVertAlign = frameRoot.VerticalAlignment();
                }
                if (!g_origHorizAlign) {
                    g_origHorizAlign = frameRoot.HorizontalAlignment();
                }
                if (!g_origMargin) {
                    g_origMargin = margin;
                }

                frameRoot.VerticalAlignment(VerticalAlignment::Bottom);
                frameRoot.HorizontalAlignment(HorizontalAlignment::Center);
                margin.Top = 12;
                margin.Bottom = dockReserve;
                frameRoot.Margin(margin);

                if (!g_frameRootWeak.get()) {
                    auto depObj = frameRoot.as<DependencyObject>();
                    g_frameRootWeak = depObj;
                    g_frameRootVAlignToken = depObj.RegisterPropertyChangedCallback(
                        FrameworkElement::VerticalAlignmentProperty(),
                        [](DependencyObject, DependencyProperty) {
                            if (!g_applying && !g_unloading) {
                                ApplyBottomPosition();
                            }
                        });
                    g_frameRootMarginToken = depObj.RegisterPropertyChangedCallback(
                        FrameworkElement::MarginProperty(),
                        [](DependencyObject, DependencyProperty) {
                            if (!g_applying && !g_unloading) {
                                ApplyBottomPosition();
                            }
                        });
                }
            }
            if (g_unloading) {
                UnregisterCallbacksOnUiThread();
            }
            g_applying = false;
            return;
        }

        if (auto sizingFrame = FindChildByName(content, L"StartSizingFrame")) {
            if (g_unloading) {
                if (g_origSizingTop) {
                    Controls::Canvas::SetTop(sizingFrame, *g_origSizingTop);
                    g_origSizingTop.reset();
                }
                if (g_origSizingLeft) {
                    Controls::Canvas::SetLeft(sizingFrame, *g_origSizingLeft);
                    g_origSizingLeft.reset();
                }
                UnregisterCallbacksOnUiThread();
                g_applying = false;
                return;
            }
            HWND hCore = GetCoreWnd();
            HMONITOR mon = hCore ? MonitorFromWindow(hCore, MONITOR_DEFAULTTONEAREST) : nullptr;
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (mon && GetMonitorInfoW(mon, &mi)) {
                double scale = GetMonitorDpiScale(mon);
                double workW = (mi.rcWork.right - mi.rcWork.left) / scale;
                double workH = (mi.rcWork.bottom - mi.rcWork.top) / scale;

                double frameW = sizingFrame.ActualWidth();
                double frameH = sizingFrame.ActualHeight();

                if (!g_origSizingTop) {
                    g_origSizingTop = Controls::Canvas::GetTop(sizingFrame);
                }
                if (!g_origSizingLeft) {
                    g_origSizingLeft = Controls::Canvas::GetLeft(sizingFrame);
                }

                if (frameW > 0 && frameH > 0) {
                    double newTop = std::max(0.0, workH - frameH - dockReserve);
                    double newLeft = std::max(0.0, (workW - frameW) / 2.0);
                    Controls::Canvas::SetTop(sizingFrame, newTop);
                    Controls::Canvas::SetLeft(sizingFrame, newLeft);
                }

                if (!g_sizingFrameWeak.get()) {
                    auto depObj = sizingFrame.as<DependencyObject>();
                    g_sizingFrameWeak = depObj;
                    g_sizingTopToken = depObj.RegisterPropertyChangedCallback(
                        Controls::Canvas::TopProperty(),
                        [](DependencyObject, DependencyProperty) {
                            if (!g_applying && !g_unloading) {
                                ApplyBottomPosition();
                            }
                        });
                    g_sizingLeftToken = depObj.RegisterPropertyChangedCallback(
                        Controls::Canvas::LeftProperty(),
                        [](DependencyObject, DependencyProperty) {
                            if (!g_applying && !g_unloading) {
                                ApplyBottomPosition();
                            }
                        });
                }
            }
        } else if (g_unloading) {
            UnregisterCallbacksOnUiThread();
        }
    } catch (...) {
        Wh_Log(L"[StartMenu] ApplyBottomPosition error: %08X", winrt::to_hresult());
    }

    g_applying = false;
}

void InitUI() {
    if (g_hookedCoreWindow) {
        return;
    }
    try {
        auto coreWindow = winrt::Windows::UI::Core::CoreWindow::GetForCurrentThread();
        if (!coreWindow) {
            return;
        }
        g_hookedCoreWindow = true;
        g_activatedToken =
            coreWindow.Activated([](winrt::Windows::UI::Core::CoreWindow const&,
                                    winrt::Windows::UI::Core::WindowActivatedEventArgs const&) {
                if (!g_unloading) {
                    ApplyBottomPosition();
                }
            });
        ApplyBottomPosition();
    } catch (...) {
        Wh_Log(L"[StartMenu] InitUI error: %08X", winrt::to_hresult());
    }
}

HRESULT WINAPI RoGetActivationFactory_Hook(HSTRING activatableClassId, REFIID iid, void** factory) {
    HRESULT hr = RoGetActivationFactory_Original(activatableClassId, iid, factory);
    if (SUCCEEDED(hr) && !g_hookedCoreWindow) {
        PCWSTR classId = WindowsGetStringRawBuffer(activatableClassId, nullptr);
        if (classId && wcscmp(classId, L"Windows.UI.Xaml.Hosting.WindowsXamlManager") == 0) {
            InitUI();
        }
    }
    return hr;
}

}  // namespace StartMenuPositioner

// ============================================================================
// Subsystem 2: Top Bar (Native 26H2 settings + true left-anchored clock)
// ============================================================================

namespace TopBar {

constexpr wchar_t kAdvancedKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr double kLeftClockMarginPx = 10.0;
constexpr double kRightTrayMarginPx = 4.0;

std::atomic<bool> g_isShellProcess{false};

using RegGetValueW_t = decltype(&RegGetValueW);
RegGetValueW_t RegGetValueW_Original = nullptr;

LONG WINAPI RegGetValueW_Hook(HKEY hkey,
                              LPCWSTR lpSubKey,
                              LPCWSTR lpValue,
                              DWORD dwFlags,
                              LPDWORD pdwType,
                              PVOID pvData,
                              LPDWORD pcbData) {
    DWORD cbData = pcbData ? *pcbData : 0;
    LONG ret = RegGetValueW_Original(hkey, lpSubKey, lpValue, dwFlags, pdwType, pvData, pcbData);

    if (g_unloading || hkey != HKEY_CURRENT_USER || !lpSubKey ||
        _wcsicmp(lpSubKey, kAdvancedKey) != 0 || !lpValue || !(dwFlags & RRF_RT_REG_DWORD) ||
        !pvData || cbData < sizeof(DWORD)) {
        return ret;
    }

    bool isFlyoutHost = (g_target == ProcessTarget::FlyoutHost);
    if (!isFlyoutHost && !g_isShellProcess.load(std::memory_order_relaxed)) {
        return ret;
    }

    DWORD overrideVal = 0;
    if (_wcsicmp(lpValue, L"TaskbarLocation") == 0) {
        overrideVal = ABE_TOP;
    } else if (!isFlyoutHost && _wcsicmp(lpValue, L"TaskbarSize") == 0) {
        overrideVal = 1;  // Small taskbar size on Windows 11 26H2
    } else {
        return ret;
    }

    if (ret == ERROR_SUCCESS) {
        Wh_Log(L"[TopBar] In-memory override %s: %u -> %u", lpValue,
               *reinterpret_cast<DWORD*>(pvData), overrideVal);
    } else {
        Wh_Log(L"[TopBar] In-memory override %s: %u", lpValue, overrideVal);
    }

    *reinterpret_cast<DWORD*>(pvData) = overrideVal;
    if (pcbData) {
        *pcbData = sizeof(DWORD);
    }
    if (pdwType) {
        *pdwType = REG_DWORD;
    }
    return ERROR_SUCCESS;
}

void HookRegGetValueW() {
    if (RegGetValueW_Original) {
        return;
    }
    if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        auto pFn = reinterpret_cast<RegGetValueW_t>(GetProcAddress(kernelBase, "RegGetValueW"));
        if (pFn) {
            WindhawkUtils::SetFunctionHook(pFn, RegGetValueW_Hook, &RegGetValueW_Original);
        }
    }
}

DWORD GetStoredTaskbarLocation() {
    auto pFn = RegGetValueW_Original ? RegGetValueW_Original : RegGetValueW;
    DWORD edge = ABE_BOTTOM;
    DWORD cb = sizeof(edge);
    if (pFn(HKEY_CURRENT_USER, kAdvancedKey, L"TaskbarLocation", RRF_RT_REG_DWORD, nullptr, &edge,
            &cb) != ERROR_SUCCESS) {
        edge = ABE_BOTTOM;
    }
    return edge;
}

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original = nullptr;

bool g_taskbarDllResolved = false;

struct ModifiedElement {
    winrt::weak_ref<FrameworkElement> element;
    Visibility origVisibility = Visibility::Visible;
};

struct ModifiedShapeBrush {
    winrt::weak_ref<Shapes::Shape> shape;
    Media::Brush origFill{nullptr};
};

struct ModifiedBorderBrush {
    winrt::weak_ref<Controls::Border> border;
    Media::Brush origBackground{nullptr};
};

struct ModifiedTextAlign {
    winrt::weak_ref<Controls::TextBlock> textBlock;
    TextAlignment origTextAlign = TextAlignment::Right;
    HorizontalAlignment origHorizAlign = HorizontalAlignment::Right;
};

struct CustomClockTextBackup {
    winrt::weak_ref<Controls::TextBlock> textBlock;
    winrt::hstring origText;
    int64_t textChangedToken = 0;
};

// True left-anchored reparenting state: NotificationCenterButton is placed
// directly in TaskbarFrame > Grid#RootGrid with HorizontalAlignment::Left and
// Column=0, ColumnSpan=all. XAML itself anchors the left edge at kLeftClockMarginPx
// and lets the width grow/shrink strictly to the RIGHT with zero clipping, zero
// flicker, and full compatibility with Taskbar Clock Customization.
struct MovedClockState {
    winrt::weak_ref<FrameworkElement> clockButton;
    winrt::weak_ref<Controls::Panel> origParent;
    winrt::weak_ref<Controls::Grid> hostGrid;
    uint32_t origIndex = 0;
    int origColumn = 0;
    int origColumnSpan = 1;
    HorizontalAlignment origHorizAlign = HorizontalAlignment::Right;
    VerticalAlignment origVertAlign = VerticalAlignment::Stretch;
    HorizontalAlignment origHorizContentAlign = HorizontalAlignment::Center;
    Thickness origMargin{};
    double origMinWidth = 0.0;
    double origWidth = NAN;
    winrt::weak_ref<FrameworkElement> trayFrameGrid;
    Thickness origTrayMargin{};
    bool hasTrayMargin = false;
};

struct NativeBgStrokeState {
    winrt::weak_ref<FrameworkElement> element;
    VerticalAlignment origVertAlign = VerticalAlignment::Top;
    double origOpacity = 1.0;
    Visibility origVisibility = Visibility::Visible;
};

std::vector<ModifiedElement> g_hiddenElements;
[[clang::no_destroy]] std::optional<std::vector<ModifiedShapeBrush>> g_styledShapes{std::in_place};
[[clang::no_destroy]] std::optional<std::vector<ModifiedBorderBrush>> g_styledBorders{std::in_place};
std::vector<NativeBgStrokeState> g_nativeBgStrokes;
std::vector<ModifiedTextAlign> g_alignedTextBlocks;
CustomClockTextBackup g_clockTextBackup;
MovedClockState g_movedClock;
winrt::weak_ref<Controls::Border> g_activeLabelContainer;
winrt::weak_ref<Controls::TextBlock> g_activeWindowLabel;
winrt::weak_ref<Controls::Grid> g_activeLabelHostGrid;
std::wstring g_lastActiveLabelText;
bool g_updatingClockText = false;

constexpr wchar_t kActiveLabelContainerName[] = L"GnomeActiveWindowLabelContainer";
constexpr wchar_t kActivitiesContainerName[] = L"GnomeActivitiesIndicatorContainer";
constexpr double kDotSizePx = 6.0;
constexpr double kPillWidthPx = 22.0;
constexpr double kDotSpacingPx = 6.0;
constexpr double kActivitiesPadHPx = 8.0;
constexpr double kActivitiesRightGapPx = 10.0;

winrt::weak_ref<Controls::Border> g_activitiesContainer;
winrt::weak_ref<Controls::StackPanel> g_activitiesPanel;
winrt::weak_ref<Controls::Grid> g_activitiesHostGrid;
std::vector<winrt::weak_ref<Controls::Border>> g_activityDots;
std::vector<float> g_dotWeights;
int g_lastDesktopCount = 0;
int g_lastActiveDesktop = 0;
bool g_activitiesHovered = false;
bool g_activitiesPressed = false;
std::atomic<bool> g_activitiesAnimating{false};

// Live Windows 11 24H2/25H2/26H2 virtual desktop COM interface
// (verified on build 26300: VirtualDesktops registry CurrentVirtualDesktop
// stays stale on 26H2, whereas IVirtualDesktopManagerInternal is authoritative).
static const GUID kClsidImmersiveShell = {
    0xc2f03a33, 0x21f5, 0x47fa, {0xb4, 0xbb, 0x15, 0x63, 0x62, 0xa2, 0xf2, 0x39}};
static const GUID kClsidVDMI = {
    0xc5e0cdca, 0x7b6e, 0x41b2, {0x9f, 0xc4, 0xd9, 0x39, 0x75, 0xcc, 0x46, 0x7b}};
static const GUID kIidVDMI = {
    0x53f5ca0b, 0x158f, 0x4124, {0x90, 0x0c, 0x05, 0x71, 0x58, 0x06, 0x0b, 0x27}};
static const GUID kIidVD = {
    0x3f07f4be, 0xb107, 0x441a, {0xaf, 0x0f, 0x39, 0xd8, 0x25, 0x29, 0x07, 0x2c}};
static const GUID kClsidVdm = {
    0xaa509086, 0x5ca9, 0x4c25, {0x8f, 0x95, 0x58, 0x9d, 0x3c, 0x07, 0xb4, 0x8a}};
static const GUID kIidVdm = {
    0xa5cd92ff, 0x29be, 0x454c, {0x8d, 0x04, 0xd8, 0x28, 0x79, 0xfb, 0x3f, 0x1b}};
static const GUID kIidAppViewCollection = {
    0x1841c6d7, 0x4f9d, 0x42c0, {0xaf, 0x41, 0x87, 0x47, 0x53, 0x8f, 0x10, 0xe5}};

struct IWin11ApplicationViewCollection : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetViews(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByZOrder(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewsByAppUserModelId(PCWSTR, IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetViewForHwnd(HWND, IUnknown**) = 0;
};

struct IWin11VirtualDesktop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsViewVisible(IUnknown*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetId(GUID*) = 0;
};

struct IWin11VirtualDesktopManagerInternal : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveViewToDesktop(IUnknown*, IWin11VirtualDesktop*) = 0;
    virtual HRESULT STDMETHODCALLTYPE CanViewMoveDesktops(IUnknown*, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentDesktop(IWin11VirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDesktops(IObjectArray**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAdjacentDesktop(IWin11VirtualDesktop*, int,
                                                         IWin11VirtualDesktop**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwitchDesktop(IWin11VirtualDesktop*) = 0;
};

struct IMyVirtualDesktopManager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE IsWindowOnCurrentVirtualDesktop(HWND, BOOL*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetWindowDesktopId(HWND, GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveWindowToDesktop(HWND, REFGUID) = 0;
};

IWin11VirtualDesktopManagerInternal* g_pVdmi = nullptr;
IWin11ApplicationViewCollection* g_pViewCollection = nullptr;
IMyVirtualDesktopManager* g_pPublicVdm = nullptr;
std::atomic<int> g_vdCount{1};
std::atomic<int> g_vdActiveIndex{0};
int g_lastLoggedVdCount = -1;
int g_lastLoggedVdActive = -1;
int g_lastLoggedVdSource = -1;

void ReleaseVdmi() {
    if (g_pViewCollection) {
        g_pViewCollection->Release();
        g_pViewCollection = nullptr;
    }
    if (g_pVdmi) {
        g_pVdmi->Release();
        g_pVdmi = nullptr;
    }
    if (g_pPublicVdm) {
        g_pPublicVdm->Release();
        g_pPublicVdm = nullptr;
    }
}

bool MoveWindowToDesktopViaInternal(HWND hwnd, REFGUID targetDesktopId) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }
    if (g_pVdmi && g_pViewCollection) {
        IUnknown* view = nullptr;
        if (SUCCEEDED(g_pViewCollection->GetViewForHwnd(hwnd, &view)) && view) {
            IObjectArray* desktops = nullptr;
            bool moved = false;
            if (SUCCEEDED(g_pVdmi->GetDesktops(&desktops)) && desktops) {
                UINT count = 0;
                desktops->GetCount(&count);
                for (UINT i = 0; i < count; i++) {
                    IWin11VirtualDesktop* vd = nullptr;
                    if (SUCCEEDED(desktops->GetAt(i, kIidVD, reinterpret_cast<void**>(&vd))) &&
                        vd) {
                        GUID id{};
                        if (SUCCEEDED(vd->GetId(&id)) && IsEqualGUID(id, targetDesktopId)) {
                            HRESULT hrMove = g_pVdmi->MoveViewToDesktop(view, vd);
                            moved = SUCCEEDED(hrMove);
                            if (!moved) {
                                Wh_Log(L"[Overview] MoveViewToDesktop failed: 0x%08lX", hrMove);
                            }
                            vd->Release();
                            break;
                        }
                        vd->Release();
                    }
                }
                desktops->Release();
            }
            view->Release();
            if (moved) {
                return true;
            }
        }
    }
    if (g_pPublicVdm) {
        HRESULT hrPub = g_pPublicVdm->MoveWindowToDesktop(hwnd, targetDesktopId);
        if (SUCCEEDED(hrPub)) {
            return true;
        }
        Wh_Log(L"[Overview] MoveWindowToDesktop fallback failed: 0x%08lX", hrPub);
    }
    return false;
}

struct VirtualDesktopInfo {
    int count = 1;
    int activeIndex = 0;
};

// MUST run on the dock worker COM STA thread (never inside WH_CALLWNDPROC /
// SendMessageW, where COM rejects CLSCTX_LOCAL_SERVER calls with
// RPC_E_CANTCALLOUT_ININPUTSYNCCALL 0x8001010D).
void RefreshVirtualDesktopInfoOnWorkerThread() {
    if (!g_pVdmi || !g_pViewCollection) {
        IServiceProvider* sp = nullptr;
        HRESULT hrSp = CoCreateInstance(kClsidImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
                                        __uuidof(IServiceProvider),
                                        reinterpret_cast<void**>(&sp));
        if (SUCCEEDED(hrSp) && sp) {
            if (!g_pVdmi) {
                HRESULT hrQ = sp->QueryService(kClsidVDMI, kIidVDMI,
                                               reinterpret_cast<void**>(&g_pVdmi));
                if (FAILED(hrQ)) {
                    Wh_Log(L"[Activities] QueryService(VDMI) failed: 0x%08lX", hrQ);
                }
            }
            if (!g_pViewCollection) {
                sp->QueryService(kIidAppViewCollection, kIidAppViewCollection,
                                 reinterpret_cast<void**>(&g_pViewCollection));
            }
            sp->Release();
        } else if (g_lastLoggedVdSource != -2) {
            g_lastLoggedVdSource = -2;
            Wh_Log(L"[Activities] CoCreateInstance(ImmersiveShell) failed: 0x%08lX", hrSp);
        }
    }

    if (!g_pPublicVdm) {
        CoCreateInstance(kClsidVdm, nullptr, CLSCTX_INPROC_SERVER, kIidVdm,
                         reinterpret_cast<void**>(&g_pPublicVdm));
    }

    // Source 1: Live IVirtualDesktopManagerInternal
    std::vector<GUID> desktopIds;
    int vdmiCount = 0;
    int vdmiActive = -1;
    bool vdmiMatched = false;

    if (g_pVdmi) {
        IWin11VirtualDesktop* cur = nullptr;
        GUID curId{};
        bool gotCur = SUCCEEDED(g_pVdmi->GetCurrentDesktop(&cur)) && cur &&
                      SUCCEEDED(cur->GetId(&curId));
        if (cur) {
            cur->Release();
        }

        IObjectArray* arr = nullptr;
        if (SUCCEEDED(g_pVdmi->GetDesktops(&arr)) && arr) {
            UINT n = 0;
            if (SUCCEEDED(arr->GetCount(&n)) && n > 0) {
                vdmiCount = static_cast<int>(n);
                desktopIds.reserve(n);
                for (UINT i = 0; i < n; i++) {
                    IWin11VirtualDesktop* d = nullptr;
                    HRESULT hrAt = arr->GetAt(i, kIidVD, reinterpret_cast<void**>(&d));
                    if (FAILED(hrAt) || !d) {
                        IUnknown* unk = nullptr;
                        if (SUCCEEDED(arr->GetAt(i, __uuidof(IUnknown),
                                                 reinterpret_cast<void**>(&unk))) &&
                            unk) {
                            unk->QueryInterface(kIidVD, reinterpret_cast<void**>(&d));
                            unk->Release();
                        }
                    }
                    GUID id{};
                    if (d && SUCCEEDED(d->GetId(&id))) {
                        desktopIds.push_back(id);
                        if (gotCur && IsEqualGUID(id, curId)) {
                            vdmiActive = static_cast<int>(i);
                            vdmiMatched = true;
                        }
                    }
                    if (d) {
                        d->Release();
                    }
                }
            }
            arr->Release();
        } else {
            // Reset cached pointer if Explorer restarted or returned an error.
            ReleaseVdmi();
        }
    }

    // Source 2: Registry VirtualDesktopIDs / CurrentVirtualDesktop
    int regCount = 0;
    int regActive = -1;
    std::vector<GUID> regIds;
    {
        constexpr wchar_t kVdKey[] =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";
        DWORD idsSize = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"VirtualDesktopIDs", RRF_RT_REG_BINARY,
                         nullptr, nullptr, &idsSize) == ERROR_SUCCESS &&
            idsSize >= 16) {
            std::vector<BYTE> idsBuf(idsSize);
            if (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"VirtualDesktopIDs", RRF_RT_REG_BINARY,
                             nullptr, idsBuf.data(), &idsSize) == ERROR_SUCCESS) {
                regCount = static_cast<int>(idsSize / 16);
                regIds.resize(static_cast<size_t>(regCount));
                memcpy(regIds.data(), idsBuf.data(), static_cast<size_t>(regCount) * 16);

                GUID regCur{};
                DWORD curSize = sizeof(regCur);
                if (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"CurrentVirtualDesktop",
                                 RRF_RT_REG_BINARY, nullptr, &regCur,
                                 &curSize) == ERROR_SUCCESS &&
                    curSize == sizeof(regCur)) {
                    for (int i = 0; i < regCount; i++) {
                        if (IsEqualGUID(regIds[static_cast<size_t>(i)], regCur)) {
                            regActive = i;
                            break;
                        }
                    }
                }
            }
        }
    }

    // Source 3: Foreground window desktop ID (only used if sources 1 & 2 miss)
    int fgActive = -1;
    const auto& matchList = !desktopIds.empty() ? desktopIds : regIds;
    if (!vdmiMatched && regActive < 0 && g_pPublicVdm && !matchList.empty()) {
        HWND fg = GetForegroundWindow();
        GUID fgId{};
        if (fg && SUCCEEDED(g_pPublicVdm->GetWindowDesktopId(fg, &fgId))) {
            for (size_t i = 0; i < matchList.size(); i++) {
                if (IsEqualGUID(matchList[i], fgId)) {
                    fgActive = static_cast<int>(i);
                    break;
                }
            }
        }
    }

    int finalCount = 1;
    int finalActive = 0;
    int source = 0;  // 1=VDMI, 2=REG, 3=FG, 0=none

    if (vdmiCount > 0 && vdmiMatched) {
        finalCount = vdmiCount;
        finalActive = vdmiActive;
        source = 1;
    } else if (regCount > 0 && regActive >= 0) {
        finalCount = regCount;
        finalActive = regActive;
        source = 2;
    } else if (!matchList.empty() && fgActive >= 0) {
        finalCount = static_cast<int>(matchList.size());
        finalActive = fgActive;
        source = 3;
    } else if (vdmiCount > 0) {
        finalCount = vdmiCount;
        finalActive = std::clamp(g_vdActiveIndex.load(std::memory_order_relaxed), 0, finalCount - 1);
        source = 4;
    } else if (regCount > 0) {
        finalCount = regCount;
        finalActive = std::clamp(g_vdActiveIndex.load(std::memory_order_relaxed), 0, finalCount - 1);
        source = 5;
    }

    g_vdCount.store(finalCount, std::memory_order_relaxed);
    g_vdActiveIndex.store(finalActive, std::memory_order_relaxed);

    if (finalCount != g_lastLoggedVdCount || finalActive != g_lastLoggedVdActive ||
        source != g_lastLoggedVdSource) {
        g_lastLoggedVdCount = finalCount;
        g_lastLoggedVdActive = finalActive;
        g_lastLoggedVdSource = source;
        Wh_Log(L"[Activities] count=%d active=%d src=%d (vdmi=%d/%d reg=%d/%d fg=%d ids=%zu)",
               finalCount, finalActive, source, vdmiCount, vdmiActive, regCount, regActive,
               fgActive, desktopIds.size());
    }
}

VirtualDesktopInfo QueryVirtualDesktopInfo() {
    VirtualDesktopInfo info;
    info.count = std::max(1, g_vdCount.load(std::memory_order_relaxed));
    info.activeIndex = std::clamp(g_vdActiveIndex.load(std::memory_order_relaxed), 0, info.count - 1);
    return info;
}

void TriggerTaskView() {
    INPUT inputs[4]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LWIN;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_TAB;
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_TAB;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_LWIN;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, inputs, sizeof(INPUT));
}

// Callback registered by BottomDock so clicking the Activities pill posts to
// the dock STA thread instead of invoking COM/UI directly inside WH_CALLWNDPROC.
void (*g_onActivitiesClick)() = nullptr;

void RemoveAllActivitiesContainers(Controls::Grid const& grid) {
    if (!grid) {
        return;
    }
    auto children = grid.Children();
    for (int i = static_cast<int>(children.Size()) - 1; i >= 0; i--) {
        if (auto fe = children.GetAt(static_cast<uint32_t>(i)).try_as<FrameworkElement>()) {
            if (fe.Name() == kActivitiesContainerName) {
                children.RemoveAt(static_cast<uint32_t>(i));
            }
        }
    }
}

void UpdateActivitiesPillHighlight(Controls::Border const& container) {
    if (!container) {
        return;
    }
    if (g_activitiesPressed) {
        container.Background(Media::SolidColorBrush(
            winrt::Windows::UI::ColorHelper::FromArgb(62, 255, 255, 255)));
    } else if (g_activitiesHovered) {
        container.Background(Media::SolidColorBrush(
            winrt::Windows::UI::ColorHelper::FromArgb(36, 255, 255, 255)));
    } else {
        container.Background(
            Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
    }
}

void RemoveActivitiesIndicator() {
    if (auto host = g_activitiesHostGrid.get()) {
        RemoveAllActivitiesContainers(host);
    }
    if (auto container = g_activitiesContainer.get()) {
        if (auto parent = Media::VisualTreeHelper::GetParent(container).try_as<Controls::Panel>()) {
            uint32_t idx = 0;
            if (parent.Children().IndexOf(container, idx)) {
                parent.Children().RemoveAt(idx);
            }
        }
    }
    g_activitiesContainer = {};
    g_activitiesPanel = {};
    g_activitiesHostGrid = {};
    g_activityDots.clear();
    g_dotWeights.clear();
    g_lastDesktopCount = 0;
    g_lastActiveDesktop = 0;
    g_activitiesHovered = false;
    g_activitiesPressed = false;
    g_activitiesAnimating = false;
}

double UpdateActivitiesIndicatorInRootGrid(Controls::Grid const& rootGrid, bool enabled) {
    if (!enabled || !rootGrid || g_unloading) {
        if (rootGrid) {
            RemoveAllActivitiesContainers(rootGrid);
        }
        RemoveActivitiesIndicator();
        return 0.0;
    }

    VirtualDesktopInfo vd = QueryVirtualDesktopInfo();

    Controls::Border container{nullptr};
    Controls::StackPanel panel{nullptr};
    if (auto existing = FindChildByName(rootGrid, kActivitiesContainerName)) {
        container = existing.try_as<Controls::Border>();
        if (container) {
            panel = container.Child().try_as<Controls::StackPanel>();
        }
    }

    bool needRebuild = (!container || !panel ||
                        static_cast<int>(g_activityDots.size()) != vd.count ||
                        static_cast<int>(g_dotWeights.size()) != vd.count ||
                        static_cast<int>(panel.Children().Size()) != vd.count);
    if (!needRebuild) {
        for (size_t i = 0; i < g_activityDots.size(); i++) {
            if (!g_activityDots[i].get()) {
                needRebuild = true;
                break;
            }
        }
    }
    if (needRebuild) {
        if (!container || !panel) {
            RemoveAllActivitiesContainers(rootGrid);

            Controls::StackPanel newPanel;
            newPanel.Orientation(Controls::Orientation::Horizontal);
            newPanel.Spacing(kDotSpacingPx);
            newPanel.VerticalAlignment(VerticalAlignment::Center);
            newPanel.HorizontalAlignment(HorizontalAlignment::Left);

            Controls::Border newContainer;
            newContainer.Name(kActivitiesContainerName);
            newContainer.Background(
                Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent()));
            newContainer.CornerRadius(CornerRadius{10, 10, 10, 10});
            newContainer.VerticalAlignment(VerticalAlignment::Stretch);
            newContainer.HorizontalAlignment(HorizontalAlignment::Left);
            newContainer.Padding(Thickness{kActivitiesPadHPx, 0, kActivitiesPadHPx, 0});
            newContainer.Margin(Thickness{kLeftClockMarginPx - 4.0, 4, 0, 4});
            newContainer.Child(newPanel);
            newContainer.PointerEntered(
                [](winrt::Windows::Foundation::IInspectable const& sender,
                   Input::PointerRoutedEventArgs const&) {
                    g_activitiesHovered = true;
                    if (auto b = sender.try_as<Controls::Border>()) {
                        UpdateActivitiesPillHighlight(b);
                    }
                });
            newContainer.PointerExited(
                [](winrt::Windows::Foundation::IInspectable const& sender,
                   Input::PointerRoutedEventArgs const&) {
                    g_activitiesHovered = false;
                    g_activitiesPressed = false;
                    if (auto b = sender.try_as<Controls::Border>()) {
                        UpdateActivitiesPillHighlight(b);
                    }
                });
            newContainer.PointerPressed(
                [](winrt::Windows::Foundation::IInspectable const& sender,
                   Input::PointerRoutedEventArgs const& e) {
                    e.Handled(true);
                    g_activitiesPressed = true;
                    if (auto b = sender.try_as<Controls::Border>()) {
                        UpdateActivitiesPillHighlight(b);
                    }
                    bool useOverview = g_overviewEnabledAtomic.load(std::memory_order_relaxed);
                    if (useOverview && g_onActivitiesClick) {
                        g_onActivitiesClick();
                    } else {
                        TriggerTaskView();
                    }
                });
            newContainer.PointerReleased(
                [](winrt::Windows::Foundation::IInspectable const& sender,
                   Input::PointerRoutedEventArgs const&) {
                    g_activitiesPressed = false;
                    if (auto b = sender.try_as<Controls::Border>()) {
                        UpdateActivitiesPillHighlight(b);
                    }
                });

            int colSpan = std::max(1, static_cast<int>(rootGrid.ColumnDefinitions().Size()));
            Controls::Grid::SetColumn(newContainer, 0);
            Controls::Grid::SetColumnSpan(newContainer, colSpan);
            rootGrid.Children().Append(newContainer);

            container = newContainer;
            panel = newPanel;
            g_activitiesContainer = newContainer;
            g_activitiesPanel = newPanel;
            g_activitiesHostGrid = rootGrid;
        }

        panel.Children().Clear();
        g_activityDots.clear();
        g_dotWeights.clear();

        for (int i = 0; i < vd.count; i++) {
            float w = (i == vd.activeIndex) ? 1.0f : 0.0f;
            Controls::Border dot;
            dot.Height(kDotSizePx);
            dot.Width(kDotSizePx + (kPillWidthPx - kDotSizePx) * w);
            dot.CornerRadius(CornerRadius{kDotSizePx / 2.0, kDotSizePx / 2.0, kDotSizePx / 2.0,
                                          kDotSizePx / 2.0});
            BYTE alpha = static_cast<BYTE>(120 + (255 - 120) * w);
            dot.Background(Media::SolidColorBrush(
                winrt::Windows::UI::ColorHelper::FromArgb(alpha, 255, 255, 255)));
            dot.VerticalAlignment(VerticalAlignment::Center);
            panel.Children().Append(dot);
            g_activityDots.push_back(dot);
            g_dotWeights.push_back(w);
        }

        g_lastDesktopCount = vd.count;
        g_lastActiveDesktop = vd.activeIndex;
        g_activitiesAnimating = false;
    } else if (vd.activeIndex != g_lastActiveDesktop) {
        g_lastActiveDesktop = vd.activeIndex;
        g_activitiesAnimating = true;
    } else if (!g_activitiesAnimating) {
        // Self-heal if any dot weight drifted from its target state.
        for (size_t i = 0; i < g_dotWeights.size(); i++) {
            float target = (static_cast<int>(i) == vd.activeIndex) ? 1.0f : 0.0f;
            if (std::fabs(g_dotWeights[i] - target) > 0.01f) {
                g_activitiesAnimating = true;
                break;
            }
        }
    }

    // Reserve exact total width for adjacent label/clock (pill + dots + padding).
    double totalW = kPillWidthPx + (vd.count - 1) * kDotSizePx +
                    (vd.count - 1) * kDotSpacingPx + (kActivitiesPadHPx * 2.0);
    return totalW;
}

void TickActivitiesMorphOnUiThread(void*) {
    if (g_unloading || !g_activitiesAnimating) {
        return;
    }
    try {
        bool stillMoving = false;
        int activeIdx = g_lastActiveDesktop;
        for (size_t i = 0; i < g_activityDots.size() && i < g_dotWeights.size(); i++) {
            float target = (static_cast<int>(i) == activeIdx) ? 1.0f : 0.0f;
            float w = g_dotWeights[i];
            float diff = target - w;
            if (std::fabs(diff) > 0.01f) {
                w += diff * 0.28f;
                stillMoving = true;
            } else {
                w = target;
            }
            g_dotWeights[i] = w;
            if (auto dot = g_activityDots[i].get()) {
                dot.Width(kDotSizePx + (kPillWidthPx - kDotSizePx) * w);
                BYTE alpha = static_cast<BYTE>(120 + (255 - 120) * w);
                dot.Background(Media::SolidColorBrush(
                    winrt::Windows::UI::ColorHelper::FromArgb(alpha, 255, 255, 255)));
            }
        }
        g_activitiesAnimating = stillMoving;
    } catch (...) {
        g_activitiesAnimating = false;
    }
}

std::wstring GetActiveWindowDisplayTitle() {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindow(fg)) {
        return L"Desktop";
    }

    WCHAR cls[64]{};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Progman") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"WindhawkGnomeLikeDockWnd") == 0 ||
            _wcsicmp(cls, L"WindhawkGnomeLikeMenuWnd") == 0) {
            return L"Desktop";
        }
    }

    WCHAR title[256]{};
    int len = InternalGetWindowText(fg, title, ARRAYSIZE(title));
    if (len <= 0) {
        return L"Desktop";
    }
    return std::wstring(title, len);
}

void RemoveAllActiveWindowLabels(Controls::Grid const& grid) {
    if (!grid) {
        return;
    }
    auto children = grid.Children();
    for (int i = static_cast<int>(children.Size()) - 1; i >= 0; i--) {
        if (auto fe = children.GetAt(static_cast<uint32_t>(i)).try_as<FrameworkElement>()) {
            if (fe.Name() == kActiveLabelContainerName) {
                children.RemoveAt(static_cast<uint32_t>(i));
            }
        }
    }
}

void RemoveActiveWindowLabel() {
    if (auto host = g_activeLabelHostGrid.get()) {
        RemoveAllActiveWindowLabels(host);
    }
    if (auto container = g_activeLabelContainer.get()) {
        if (auto parent = Media::VisualTreeHelper::GetParent(container).try_as<Controls::Panel>()) {
            uint32_t idx = 0;
            if (parent.Children().IndexOf(container, idx)) {
                parent.Children().RemoveAt(idx);
            }
        }
    }
    g_activeLabelContainer = {};
    g_activeWindowLabel = {};
    g_activeLabelHostGrid = {};
    g_lastActiveLabelText.clear();
}

void UpdateActiveWindowLabelInRootGrid(Controls::Grid const& rootGrid,
                                       FrameworkElement const& clockBtn,
                                       bool enabled,
                                       double leftOffsetPx) {
    if (!enabled || !rootGrid || g_unloading) {
        if (rootGrid) {
            RemoveAllActiveWindowLabels(rootGrid);
        }
        RemoveActiveWindowLabel();
        return;
    }

    // Look up existing container by Name so duplicate labels can never stack.
    Controls::Border container{nullptr};
    Controls::TextBlock label{nullptr};
    if (auto existing = FindChildByName(rootGrid, kActiveLabelContainerName)) {
        container = existing.try_as<Controls::Border>();
        if (container) {
            label = container.Child().try_as<Controls::TextBlock>();
        }
    }

    if (!container || !label) {
        RemoveAllActiveWindowLabels(rootGrid);

        Controls::TextBlock newLabel;
        newLabel.FontSize(12.0);
        newLabel.Foreground(Media::SolidColorBrush(winrt::Windows::UI::Colors::White()));
        newLabel.VerticalAlignment(VerticalAlignment::Center);
        newLabel.HorizontalAlignment(HorizontalAlignment::Left);
        newLabel.TextTrimming(TextTrimming::CharacterEllipsis);
        newLabel.IsHitTestVisible(false);

        Controls::Border newContainer;
        newContainer.Name(kActiveLabelContainerName);
        // Opaque black backing ensures XAML/composition cleanly clears previous
        // glyphs whenever the window title changes.
        bool labelTransparent = g_blurTopBarAtomic.load(std::memory_order_relaxed) ||
                                g_overviewOpen.load(std::memory_order_relaxed);
        newContainer.Background(Media::SolidColorBrush(
            labelTransparent ? winrt::Windows::UI::Colors::Transparent()
                             : winrt::Windows::UI::Colors::Black()));
        newContainer.VerticalAlignment(VerticalAlignment::Center);
        newContainer.HorizontalAlignment(HorizontalAlignment::Left);
        newContainer.Padding(Thickness{2, 2, 6, 2});
        newContainer.Margin(Thickness{leftOffsetPx, 0, 0, 0});
        newContainer.IsHitTestVisible(false);
        newContainer.Child(newLabel);

        int colSpan = std::max(1, static_cast<int>(rootGrid.ColumnDefinitions().Size()));
        Controls::Grid::SetColumn(newContainer, 0);
        Controls::Grid::SetColumnSpan(newContainer, colSpan);
        rootGrid.Children().Append(newContainer);

        container = newContainer;
        label = newLabel;
        g_activeLabelContainer = newContainer;
        g_activeWindowLabel = newLabel;
        g_activeLabelHostGrid = rootGrid;
        g_lastActiveLabelText.clear();
    } else {
        container.Margin(Thickness{leftOffsetPx, 0, 0, 0});
        bool labelTransparent = g_blurTopBarAtomic.load(std::memory_order_relaxed) ||
                                g_overviewOpen.load(std::memory_order_relaxed);
        container.Background(Media::SolidColorBrush(
            labelTransparent ? winrt::Windows::UI::Colors::Transparent()
                             : winrt::Windows::UI::Colors::Black()));
        g_activeLabelContainer = container;
        g_activeWindowLabel = label;
        g_activeLabelHostGrid = rootGrid;
    }

    double gridW = rootGrid.ActualWidth();
    double clockW = clockBtn ? clockBtn.ActualWidth() : 140.0;
    if (gridW > 200.0) {
        double maxW = std::max(80.0, (gridW - clockW) / 2.0 - leftOffsetPx - 14.0);
        container.MaxWidth(maxW);
        label.MaxWidth(maxW);
    }

    std::wstring title = GetActiveWindowDisplayTitle();
    if (title != g_lastActiveLabelText || label.Text() != title) {
        label.Text(title);
        g_lastActiveLabelText = std::move(title);
    }
}

std::wstring FormatGnomeClockText() {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    WCHAR dateBuf[64]{};
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"MMM d", dateBuf, ARRAYSIZE(dateBuf),
                    nullptr);

    WCHAR timeBuf[64]{};
    if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &st, nullptr, timeBuf,
                        ARRAYSIZE(timeBuf)) == 0) {
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"h':'mm tt", timeBuf,
                        ARRAYSIZE(timeBuf));
    }

    return std::wstring(dateBuf) + L" " + timeBuf;
}

std::wstring FormatDefaultWin11ClockText() {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    WCHAR timeBuf[64]{};
    if (GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &st, nullptr, timeBuf,
                        ARRAYSIZE(timeBuf)) == 0) {
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"h':'mm tt", timeBuf,
                        ARRAYSIZE(timeBuf));
    }
    return timeBuf;
}

void RestoreCustomClockTextIfAny() {
    g_updatingClockText = true;
    if (auto tb = g_clockTextBackup.textBlock.get()) {
        if (g_clockTextBackup.textChangedToken != 0) {
            tb.UnregisterPropertyChangedCallback(Controls::TextBlock::TextProperty(),
                                                 g_clockTextBackup.textChangedToken);
        }
        if (!g_clockTextBackup.origText.empty()) {
            tb.Text(g_clockTextBackup.origText);
        } else {
            tb.Text(FormatDefaultWin11ClockText());
        }
    }
    g_clockTextBackup = {};
    g_updatingClockText = false;
}

void ApplyCustomClockText(FrameworkElement const& clockBtn) {
    bool enabled = false;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        enabled = g_settings.enableGnomeClockFormat;
    }

    if (!enabled) {
        if (g_clockTextBackup.textBlock.get()) {
            RestoreCustomClockTextIfAny();
        }
        return;
    }

    auto dtContent = FindChildByClass(clockBtn, L"SystemTray.DateTimeIconContent");
    if (!dtContent) {
        return;
    }

    auto timeTb = FindChildByName(dtContent, L"TimeInnerTextBlock").try_as<Controls::TextBlock>();
    if (!timeTb) {
        timeTb = FindChildByClass(dtContent, L"Windows.UI.Xaml.Controls.TextBlock")
                     .try_as<Controls::TextBlock>();
    }
    if (!timeTb) {
        return;
    }

    std::wstring formatted = FormatGnomeClockText();
    if (g_clockTextBackup.textBlock.get() != timeTb) {
        if (auto oldTb = g_clockTextBackup.textBlock.get()) {
            if (g_clockTextBackup.textChangedToken != 0) {
                oldTb.UnregisterPropertyChangedCallback(Controls::TextBlock::TextProperty(),
                                                        g_clockTextBackup.textChangedToken);
            }
        }
        g_clockTextBackup.textBlock = timeTb;
        winrt::hstring current = timeTb.Text();
        g_clockTextBackup.origText =
            current.empty() ? winrt::hstring(FormatDefaultWin11ClockText()) : current;
        g_clockTextBackup.textChangedToken = timeTb.RegisterPropertyChangedCallback(
            Controls::TextBlock::TextProperty(),
            [](DependencyObject sender, DependencyProperty) {
                if (g_updatingClockText || g_unloading) {
                    return;
                }
                bool stillEnabled = false;
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    stillEnabled = g_settings.enableGnomeClockFormat;
                }
                if (!stillEnabled) {
                    return;
                }
                if (auto tb = sender.try_as<Controls::TextBlock>()) {
                    std::wstring desired = FormatGnomeClockText();
                    if (tb.Text() != desired) {
                        g_updatingClockText = true;
                        tb.Text(desired);
                        g_updatingClockText = false;
                    }
                }
            });
    }

    if (timeTb.Text() != formatted) {
        g_updatingClockText = true;
        timeTb.Text(formatted);
        g_updatingClockText = false;
    }
}

bool IsRuntimeClass(void* pThis, std::wstring_view className) {
    void* abi = pThis ? *reinterpret_cast<void**>(pThis) : nullptr;
    if (!abi) {
        return false;
    }
    static std::mutex s_mutex;
    static std::unordered_map<void*, winrt::hstring> s_cache;
    std::lock_guard<std::mutex> guard(s_mutex);
    auto [it, inserted] = s_cache.try_emplace(*reinterpret_cast<void**>(abi));
    if (inserted) {
        try {
            it->second = winrt::get_class_name(
                *reinterpret_cast<winrt::Windows::Foundation::IInspectable*>(pThis));
        } catch (...) {
        }
    }
    return it->second == className;
}

int OverrideTaskbarSettingsSize(void* pThis, int enumTaskbarSize) {
    // WindowsUdk.UI.Shell.TaskbarSize: 0 = Small, 1 = Regular, 2 = Large.
    if (g_unloading || !g_isShellProcess.load(std::memory_order_relaxed) ||
        enumTaskbarSize == 0 || !IsRuntimeClass(pThis, L"WindowsUdk.UI.Shell.TaskbarSettings")) {
        return enumTaskbarSize;
    }
    return 0;
}

using TaskbarSettings_Size_t = int(WINAPI*)(void* pThis);

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarDll_Original = nullptr;
int WINAPI TaskbarSettings_Size_TaskbarDll_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(pThis, TaskbarSettings_Size_TaskbarDll_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarView_Original = nullptr;
int WINAPI TaskbarSettings_Size_TaskbarView_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(pThis, TaskbarSettings_Size_TaskbarView_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_SystemTray_Original = nullptr;
int WINAPI TaskbarSettings_Size_SystemTray_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(pThis, TaskbarSettings_Size_SystemTray_Original(pThis));
}

using TaskbarConfiguration_GetFrameSize_t = double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original = nullptr;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    if (!g_unloading && g_isShellProcess.load(std::memory_order_relaxed) &&
        enumTaskbarSize != 0) {
        return TaskbarConfiguration_GetFrameSize_Original(0);
    }
    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}

using SystemTrayController_GetFrameSize_t = double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTrayController_GetFrameSize_t SystemTrayController_GetFrameSize_Original = nullptr;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis, int enumTaskbarSize) {
    if (!g_unloading && g_isShellProcess.load(std::memory_order_relaxed) &&
        enumTaskbarSize != 0) {
        return SystemTrayController_GetFrameSize_Original(pThis, 0);
    }
    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

using SystemTraySecondaryController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTraySecondaryController_GetFrameSize_t SystemTraySecondaryController_GetFrameSize_Original =
    nullptr;
double WINAPI SystemTraySecondaryController_GetFrameSize_Hook(void* pThis, int enumTaskbarSize) {
    if (!g_unloading && g_isShellProcess.load(std::memory_order_relaxed) &&
        enumTaskbarSize != 0) {
        return SystemTraySecondaryController_GetFrameSize_Original(pThis, 0);
    }
    return SystemTraySecondaryController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

std::atomic<bool> g_taskbarViewHooked{false};
std::atomic<bool> g_systemTrayHooked{false};

void TryHookSmallTaskbarSizeModules(bool applyNow = true) {
    bool hookedAny = false;
    if (!g_taskbarViewHooked.load(std::memory_order_relaxed)) {
        if (HMODULE hTv = GetModuleHandleW(L"Taskbar.View.dll")) {
            // Taskbar.View.dll
            WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
                {
                    {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
                    &TaskbarSettings_Size_TaskbarView_Original,
                    TaskbarSettings_Size_TaskbarView_Hook,
                    true,
                },
                {
                    {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                    &TaskbarConfiguration_GetFrameSize_Original,
                    TaskbarConfiguration_GetFrameSize_Hook,
                    true,
                },
                {
                    {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                    &SystemTrayController_GetFrameSize_Original,
                    SystemTrayController_GetFrameSize_Hook,
                    true,
                },
                {
                    {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                    &SystemTraySecondaryController_GetFrameSize_Original,
                    SystemTraySecondaryController_GetFrameSize_Hook,
                    true,
                },
            };
            bool ok = WindhawkUtils::HookSymbols(hTv, taskbarViewHooks,
                                                 ARRAYSIZE(taskbarViewHooks));
            g_taskbarViewHooked.store(ok, std::memory_order_relaxed);
            if (ok) {
                Wh_Log(L"[TopBar] Hooked Taskbar.View.dll GetFrameSize for small top bar");
                hookedAny = true;
            }
        }
    }
    if (!g_systemTrayHooked.load(std::memory_order_relaxed) &&
        !SystemTrayController_GetFrameSize_Original) {
        if (HMODULE hSt = GetModuleHandleW(L"SystemTray.dll")) {
            WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
                {
                    {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
                    &TaskbarSettings_Size_SystemTray_Original,
                    TaskbarSettings_Size_SystemTray_Hook,
                    true,
                },
                {
                    {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                    &SystemTrayController_GetFrameSize_Original,
                    SystemTrayController_GetFrameSize_Hook,
                    true,
                },
                {
                    {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                    &SystemTraySecondaryController_GetFrameSize_Original,
                    SystemTraySecondaryController_GetFrameSize_Hook,
                    true,
                },
            };
            bool ok = WindhawkUtils::HookSymbols(hSt, systemTrayDllHooks,
                                                 ARRAYSIZE(systemTrayDllHooks));
            g_systemTrayHooked.store(ok, std::memory_order_relaxed);
            if (ok) {
                Wh_Log(L"[TopBar] Hooked SystemTray.dll GetFrameSize for small top bar");
                hookedAny = true;
            }
        }
    }
    if (applyNow && hookedAny) {
        Wh_ApplyHookOperations();
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;
std::mutex g_sizeHooksMutex;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE mod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (mod && !g_unloading && g_target == ProcessTarget::Explorer && lpLibFileName &&
        (!g_taskbarViewHooked.load(std::memory_order_relaxed) ||
         !g_systemTrayHooked.load(std::memory_order_relaxed))) {
        PCWSTR base = PathFindFileNameW(lpLibFileName);
        if (base && (_wcsicmp(base, L"Taskbar.View.dll") == 0 ||
                     _wcsicmp(base, L"SystemTray.dll") == 0)) {
            std::lock_guard<std::mutex> lock(g_sizeHooksMutex);
            TryHookSmallTaskbarSizeModules(true);
        }
    }
    return mod;
}

void HookLoadLibraryExWForSizeModules() {
    if (LoadLibraryExW_Original) {
        return;
    }
    if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        auto pFn =
            reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kernelBase, "LoadLibraryExW"));
        if (pFn) {
            WindhawkUtils::SetFunctionHook(pFn, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
        }
    }
}

void ApplyNativeTopAndSmallSettings() {
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        g_isShellProcess.store(true, std::memory_order_relaxed);
        {
            std::lock_guard<std::mutex> lock(g_sizeHooksMutex);
            TryHookSmallTaskbarSizeModules(true);
        }
        SendMessageW(hTaskbarWnd, 0x5CA, 6, ABE_TOP);
        SendMessageW(hTaskbarWnd, WM_SETTINGCHANGE, 0,
                     reinterpret_cast<LPARAM>(L"TraySettings"));
    }
}

void RestoreNativeTopAndSmallSettings() {
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        DWORD restoreEdge = GetStoredTaskbarLocation();
        SendMessageW(hTaskbarWnd, 0x5CA, 6, restoreEdge);
        SendMessageW(hTaskbarWnd, WM_SETTINGCHANGE, 0,
                     reinterpret_cast<LPARAM>(L"TraySettings"));
    }
}

bool ResolveTaskbarDllSymbols() {
    if (g_taskbarDllResolved) {
        return true;
    }
    HMODULE mod = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod) {
        Wh_Log(L"[TopBar] Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_TaskbarDll_Original,
            TaskbarSettings_Size_TaskbarDll_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(mod, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"[TopBar] HookSymbols on taskbar.dll failed");
        return false;
    }

    g_taskbarDllResolved = true;
    return true;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!g_taskbarDllResolved || !hTaskbarWnd) {
        return nullptr;
    }
    HWND hTaskSwWnd = reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandSite = taskBand;
    for (int i = 0; *reinterpret_cast<void**>(taskBandSite) != CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBandSite = reinterpret_cast<void**>(taskBandSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t offset = 0x10;
#if defined(_M_X64)
    {
        const BYTE* b = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            offset = b[7];
        }
    }
#elif defined(_M_ARM64)
    {
        const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p && p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            offset = (p[3] >> 12) & 0xFF;
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *reinterpret_cast<IUnknown**>(reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + offset);
    FrameworkElement taskbarElement = nullptr;
    if (taskbarElementIUnknown) {
        taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                               winrt::put_abi(taskbarElement));
    }
    XamlRoot result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1] && std__Ref_count_base__Decref_Original) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }
    return result;
}

void PruneExpiredElementVectors() {
    std::erase_if(g_hiddenElements, [](const ModifiedElement& e) { return !e.element.get(); });
    std::erase_if(g_nativeBgStrokes, [](const NativeBgStrokeState& e) { return !e.element.get(); });
    std::erase_if(g_alignedTextBlocks,
                  [](const ModifiedTextAlign& e) { return !e.textBlock.get(); });
    if (g_styledShapes) {
        std::erase_if(*g_styledShapes, [](const ModifiedShapeBrush& e) { return !e.shape.get(); });
    }
    if (g_styledBorders) {
        std::erase_if(*g_styledBorders,
                      [](const ModifiedBorderBrush& e) { return !e.border.get(); });
    }
}

void HideElement(FrameworkElement const& fe) {
    if (!fe || fe.Visibility() == Visibility::Collapsed) {
        return;
    }
    for (auto const& item : g_hiddenElements) {
        if (item.element.get() == fe) {
            return;
        }
    }
    g_hiddenElements.push_back({fe, fe.Visibility()});
    fe.Visibility(Visibility::Collapsed);
}

void StyleShapeBlack(Shapes::Shape const& shape, Media::Brush const& blackBrush) {
    if (!shape || !g_styledShapes) {
        return;
    }
    for (auto const& s : *g_styledShapes) {
        if (s.shape.get() == shape) {
            shape.Fill(blackBrush);
            return;
        }
    }
    g_styledShapes->push_back({shape, shape.Fill()});
    shape.Fill(blackBrush);
}

void StyleBorderBlack(Controls::Border const& border, Media::Brush const& blackBrush) {
    if (!border || !g_styledBorders) {
        return;
    }
    for (auto const& b : *g_styledBorders) {
        if (b.border.get() == border) {
            border.Background(blackBrush);
            return;
        }
    }
    g_styledBorders->push_back({border, border.Background()});
    border.Background(blackBrush);
}

void AlignClockText(DependencyObject parent, bool centered) {
    if (!parent) {
        return;
    }
    TextAlignment ta = centered ? TextAlignment::Center : TextAlignment::Left;
    HorizontalAlignment ha = centered ? HorizontalAlignment::Center : HorizontalAlignment::Left;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i);
        if (auto tb = child.try_as<Controls::TextBlock>()) {
            bool tracked = false;
            for (auto const& item : g_alignedTextBlocks) {
                if (item.textBlock.get() == tb) {
                    tracked = true;
                    break;
                }
            }
            if (!tracked) {
                g_alignedTextBlocks.push_back(
                    {tb, tb.TextAlignment(), tb.HorizontalAlignment()});
            }
            tb.TextAlignment(ta);
            tb.HorizontalAlignment(ha);
        }
        AlignClockText(child, centered);
    }
}

void EnsureClockAutoFit(FrameworkElement const& clockBtn, bool centered) {
    if (!clockBtn || g_unloading) {
        return;
    }
    HorizontalAlignment ha = centered ? HorizontalAlignment::Center : HorizontalAlignment::Left;
    try {
        if (auto dtContent = FindChildByClass(clockBtn, L"SystemTray.DateTimeIconContent")) {
            dtContent.MinWidth(0.0);
            dtContent.Width(NAN);
            dtContent.HorizontalAlignment(ha);
            if (auto dateBlock = FindChildByName(dtContent, L"DateInnerTextBlock")) {
                HideElement(dateBlock);
            } else if (auto dateBlock2 = FindChildByName(dtContent, L"DateTextBlock")) {
                HideElement(dateBlock2);
            }
        }
        clockBtn.MinWidth(0.0);
        clockBtn.Width(NAN);
        clockBtn.HorizontalAlignment(ha);
        if (auto ctrl = clockBtn.try_as<Controls::Control>()) {
            ctrl.HorizontalContentAlignment(ha);
        }
    } catch (...) {
    }
}

void AnchorClockInRootGrid(Controls::Grid const& rootGrid,
                           FrameworkElement const& rootContent,
                           FrameworkElement const& clockBtn,
                           bool centered,
                           double leftMarginPx) {
    if (!rootGrid || !clockBtn || g_unloading) {
        return;
    }
    if (!clockBtn.IsLoaded()) {
        return;
    }

    HorizontalAlignment ha = centered ? HorizontalAlignment::Center : HorizontalAlignment::Left;
    Thickness targetMargin = centered ? Thickness{0, 0, 0, 0}
                                      : Thickness{leftMarginPx, 0, 0, 0};

    auto currentParent = Media::VisualTreeHelper::GetParent(clockBtn).try_as<Controls::Panel>();
    if (!currentParent) {
        return;
    }

    // Already anchored cleanly in rootGrid? Just apply alignment/margin.
    if (g_movedClock.clockButton.get() == clockBtn && currentParent == rootGrid) {
        int colSpan = std::max(1, static_cast<int>(rootGrid.ColumnDefinitions().Size()));
        Controls::Grid::SetColumn(clockBtn, 0);
        Controls::Grid::SetColumnSpan(clockBtn, colSpan);
        clockBtn.HorizontalAlignment(ha);
        clockBtn.Margin(targetMargin);
        return;
    }

    uint32_t idx = 0;
    if (!currentParent.Children().IndexOf(clockBtn, idx)) {
        return;
    }

    g_movedClock.clockButton = clockBtn;
    g_movedClock.origParent = currentParent;
    g_movedClock.hostGrid = rootGrid;
    g_movedClock.origIndex = idx;
    g_movedClock.origColumn = Controls::Grid::GetColumn(clockBtn);
    g_movedClock.origColumnSpan = Controls::Grid::GetColumnSpan(clockBtn);
    g_movedClock.origHorizAlign = clockBtn.HorizontalAlignment();
    g_movedClock.origVertAlign = clockBtn.VerticalAlignment();
    g_movedClock.origMargin = clockBtn.Margin();
    g_movedClock.origMinWidth = clockBtn.MinWidth();
    g_movedClock.origWidth = clockBtn.Width();
    if (auto ctrl = clockBtn.try_as<Controls::Control>()) {
        g_movedClock.origHorizContentAlign = ctrl.HorizontalContentAlignment();
    }

    currentParent.Children().RemoveAt(idx);

    int colSpan = std::max(1, static_cast<int>(rootGrid.ColumnDefinitions().Size()));
    Controls::Grid::SetColumn(clockBtn, 0);
    Controls::Grid::SetColumnSpan(clockBtn, colSpan);
    clockBtn.HorizontalAlignment(ha);
    clockBtn.VerticalAlignment(VerticalAlignment::Stretch);
    clockBtn.Margin(targetMargin);
    clockBtn.RenderTransform(nullptr);
    rootGrid.Children().Append(clockBtn);

    if (auto trayGrid = FindChildByName(rootContent, L"SystemTrayFrameGrid")) {
        if (!g_movedClock.hasTrayMargin) {
            g_movedClock.trayFrameGrid = trayGrid;
            g_movedClock.origTrayMargin = trayGrid.Margin();
            g_movedClock.hasTrayMargin = true;
        }
        Thickness tm = g_movedClock.origTrayMargin;
        tm.Right += kRightTrayMarginPx;
        trayGrid.Margin(tm);
    }

    Wh_Log(L"[TopBar] Anchored NotificationCenterButton in RootGrid (centered=%d)", centered ? 1 : 0);
}

struct TopBarAccentPolicy {
    int accentState;
    int accentFlags;
    DWORD gradientColor;
    int animationId;
};

struct TopBarWcaData {
    int attrib;
    void* pvData;
    SIZE_T cbData;
};

using SetWca_t = BOOL(WINAPI*)(HWND, TopBarWcaData*);
SetWca_t g_SetWca_Original = nullptr;
SetWca_t g_pSetWca = nullptr;

std::atomic<HWND> g_shellTrayHwnd{nullptr};
std::atomic<int> g_desiredAccentState{0};
std::atomic<int> g_desiredAccentFlags{0};
std::atomic<DWORD> g_desiredGradientColor{0};
std::atomic<bool> g_desiredWcaValid{false};

HWND g_lastWcaHwnd = nullptr;
int g_lastWcaState = -1;
int g_lastWcaFlags = -1;
DWORD g_lastWcaColor = 0;
bool g_lastFillModeValid = false;
bool g_lastFillBlurMode = false;
thread_local bool t_inOurSetWca = false;

TopBarAccentPolicy ComputeDesiredAccentPolicy(bool enable, float bgVis) {
    TopBarAccentPolicy policy{};
    if (!enable) {
        policy.accentState = 0;   // ACCENT_DISABLED (classic solid black mode / unload)
    } else if (bgVis >= 0.99f) {
        // Resting desktop: live WinUI Acrylic blur behind the top bar (AABBGGRR format).
        policy.accentState = 4;   // ACCENT_ENABLE_ACRYLICBLURBEHIND
        policy.accentFlags = 2;
        policy.gradientColor = 0x73161618u;
    } else {
        // Animating or inside overview: crystal-clear surface so XAML tint opacity fades
        // smoothly at 60fps straight into the blurred overview wallpaper (zero blur snap!).
        policy.accentState = 2;   // ACCENT_ENABLE_TRANSPARENTGRADIENT
        policy.accentFlags = 2;
        policy.gradientColor = 0x00000000u;
    }
    return policy;
}

BOOL WINAPI SetWindowCompositionAttribute_Hook(HWND hwnd, TopBarWcaData* data) {
    if (!t_inOurSetWca && !g_unloading &&
        g_desiredWcaValid.load(std::memory_order_relaxed) && data &&
        data->attrib == 19 /* WCA_ACCENT_POLICY */ && data->pvData &&
        data->cbData >= sizeof(TopBarAccentPolicy)) {
        HWND tray = g_shellTrayHwnd.load(std::memory_order_relaxed);
        if (tray && hwnd == tray) {
            // Prevent Explorer from resetting Shell_TrayWnd's Acrylic backdrop to transparent
            // or default grey when Start Menu / Search activates (zero flicker!).
            TopBarAccentPolicy overridePolicy{};
            overridePolicy.accentState = g_desiredAccentState.load(std::memory_order_relaxed);
            overridePolicy.accentFlags = g_desiredAccentFlags.load(std::memory_order_relaxed);
            overridePolicy.gradientColor = g_desiredGradientColor.load(std::memory_order_relaxed);
            overridePolicy.animationId = 0;
            TopBarWcaData overrideData{19, &overridePolicy, sizeof(overridePolicy)};
            return g_SetWca_Original(hwnd, &overrideData);
        }
    }
    return g_SetWca_Original(hwnd, data);
}

void ApplyTaskbarAcrylic(HWND hTaskbarWnd, bool enable, float bgVis, bool force = false) {
    if (!hTaskbarWnd || !IsWindow(hTaskbarWnd)) {
        return;
    }
    g_shellTrayHwnd.store(hTaskbarWnd, std::memory_order_relaxed);

    SetWca_t fn = g_SetWca_Original ? g_SetWca_Original : g_pSetWca;
    if (!fn) {
        g_pSetWca = reinterpret_cast<SetWca_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute"));
        fn = g_pSetWca;
    }
    if (!fn) {
        return;
    }

    TopBarAccentPolicy policy = ComputeDesiredAccentPolicy(enable, bgVis);
    g_desiredAccentState.store(policy.accentState, std::memory_order_relaxed);
    g_desiredAccentFlags.store(policy.accentFlags, std::memory_order_relaxed);
    g_desiredGradientColor.store(policy.gradientColor, std::memory_order_relaxed);
    g_desiredWcaValid.store(enable, std::memory_order_relaxed);

    // Skip redundant DWM calls when the policy hasn't changed — repeated
    // ACCENT_ENABLE_ACRYLICBLURBEHIND calls tear down and recreate the blur surface!
    if (!force && g_lastWcaHwnd == hTaskbarWnd && g_lastWcaState == policy.accentState &&
        g_lastWcaFlags == policy.accentFlags && g_lastWcaColor == policy.gradientColor) {
        return;
    }

    g_lastWcaHwnd = hTaskbarWnd;
    g_lastWcaState = policy.accentState;
    g_lastWcaFlags = policy.accentFlags;
    g_lastWcaColor = policy.gradientColor;

    TopBarWcaData data{19 /* WCA_ACCENT_POLICY */, &policy, sizeof(policy)};
    t_inOurSetWca = true;
    fn(hTaskbarWnd, &data);
    t_inOurSetWca = false;
}

void ApplyNativeBgStrokeState(bool overviewOpen, double strokeOp) {
    bool hideBorder = overviewOpen || strokeOp <= 0.01;
    Visibility vis = hideBorder ? Visibility::Collapsed : Visibility::Visible;
    double targetOp = hideBorder ? 0.0 : strokeOp;
    for (auto const& item : g_nativeBgStrokes) {
        if (auto fe = item.element.get()) {
            try {
                if (fe.VerticalAlignment() != VerticalAlignment::Bottom) {
                    fe.VerticalAlignment(VerticalAlignment::Bottom);
                }
                if (fe.Visibility() != vis) {
                    fe.Visibility(vis);
                }
                if (fe.Opacity() != targetOp) {
                    fe.Opacity(targetOp);
                }
            } catch (...) {
            }
        }
    }
}

void CollectAndTrackNativeBgStrokes(DependencyObject const& root) {
    if (!root) {
        return;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(root, i);
        if (auto fe = child.try_as<FrameworkElement>()) {
            winrt::hstring name = fe.Name();
            if (name == L"BackgroundStroke" || name == L"ScreenEdgeStroke") {
                bool tracked = false;
                for (auto const& s : g_nativeBgStrokes) {
                    if (s.element.get() == fe) {
                        tracked = true;
                        break;
                    }
                }
                if (!tracked) {
                    g_nativeBgStrokes.push_back(
                        {fe, fe.VerticalAlignment(), fe.Opacity(), fe.Visibility()});
                }
            }
        }
        CollectAndTrackNativeBgStrokes(child);
    }
}

void ApplyBlurFadeOnUiThread(void*) {
    if (g_unloading) {
        return;
    }
    bool overviewOpen = g_overviewOpen.load(std::memory_order_relaxed);
    bool blurMode = g_blurTopBarAtomic.load(std::memory_order_relaxed);
    float fade = std::clamp(g_overviewBlurFade.load(std::memory_order_relaxed), 0.0f, 1.0f);
    float bgVis = 1.0f - fade;
    // Blur my Shell: keep XAML BackgroundFill strictly Opacity 0 (transparent!) so there is
    // ZERO dark-gray #161618 flash on overview open or close.
    bool useAcrylic = blurMode && !overviewOpen && bgVis >= 0.99f;
    double fillOp = blurMode ? 0.0 : static_cast<double>(bgVis);
    double strokeOp = static_cast<double>(bgVis);

    ApplyNativeBgStrokeState(overviewOpen, strokeOp);

    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        if (blurMode) {
            ApplyTaskbarAcrylic(hTaskbarWnd, true, useAcrylic ? 1.0f : 0.0f);
        } else if (overviewOpen || bgVis < 0.99f) {
            // Classic black top bar: switch native backdrop to transparent while fading
            // the XAML black fill out so the overview backdrop (blurred or gray) shows through.
            ApplyTaskbarAcrylic(hTaskbarWnd, true, 0.0f);
        } else {
            ApplyTaskbarAcrylic(hTaskbarWnd, false, 0.0f);
        }
    }
    try {
        if (g_styledShapes) {
            for (auto const& item : *g_styledShapes) {
                if (auto shape = item.shape.get()) {
                    shape.Opacity(fillOp);
                }
            }
        }
        if (g_styledBorders) {
            for (auto const& item : *g_styledBorders) {
                if (auto border = item.border.get()) {
                    border.Opacity(fillOp);
                }
            }
        }
        if (auto labelContainer = g_activeLabelContainer.get()) {
            BYTE labelA = (blurMode || overviewOpen)
                              ? 0
                              : static_cast<BYTE>(std::clamp(static_cast<int>(std::lround(bgVis * 255.0f)), 0, 255));
            labelContainer.Background(Media::SolidColorBrush(
                winrt::Windows::UI::Color{labelA, 0, 0, 0}));
        }
    } catch (...) {
    }
}

void ForceRefreshAcrylicOnUiThread(void*) {
    if (g_unloading || !g_blurTopBarAtomic.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return;
    }
    // Kick DWM out of any stale Acrylic fallback gray state after backdropHwnd hides
    // (single forced call — no TRANSPARENT flash!).
    g_lastWcaHwnd = nullptr;
    ApplyTaskbarAcrylic(hTaskbarWnd, true, 1.0f, true);
    SetWindowPos(hTaskbarWnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RedrawWindow(hTaskbarWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME);
}

void SyncBlurFade() {
    if (g_unloading || !g_taskbarDllResolved ||
        !g_isShellProcess.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && GetPropW(hTaskbarWnd, L"TaskbandHWND")) {
        RunFromWindowThread(hTaskbarWnd, ApplyBlurFadeOnUiThread, nullptr);
    }
}

void RestoreDesktopAcrylicAfterOverview() {
    if (g_unloading || !g_taskbarDllResolved ||
        !g_isShellProcess.load(std::memory_order_relaxed) ||
        !g_blurTopBarAtomic.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && GetPropW(hTaskbarWnd, L"TaskbandHWND")) {
        RunFromWindowThread(hTaskbarWnd, ForceRefreshAcrylicOnUiThread, nullptr);
    }
}

Media::Brush CreateTopBarFillBrush(bool blurMode) {
    if (!blurMode) {
        return Media::SolidColorBrush(winrt::Windows::UI::Colors::Black());
    }
    // Strictly transparent in Blur my Shell mode so no dark-gray flash ever appears.
    return Media::SolidColorBrush(winrt::Windows::UI::Colors::Transparent());
}

void ApplyTopBarOnUiThread(void*) {
    if (g_unloading) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return;
    }
    PruneExpiredElementVectors();

    try {
        XamlRoot xamlRoot = GetTaskbarXamlRoot(hTaskbarWnd);
        if (!xamlRoot) {
            return;
        }

        auto rootContent = xamlRoot.Content().try_as<FrameworkElement>();
        if (!rootContent) {
            return;
        }

        auto taskbarFrame = FindChildByClass(rootContent, L"Taskbar.TaskbarFrame");
        if (!taskbarFrame) {
            taskbarFrame = rootContent;
        }

        bool overviewOpen = g_overviewOpen.load(std::memory_order_relaxed);
        bool blurMode = g_blurTopBarAtomic.load(std::memory_order_relaxed);
        float fade = std::clamp(g_overviewBlurFade.load(std::memory_order_relaxed), 0.0f, 1.0f);
        float bgVis = 1.0f - fade;
        bool useAcrylic = blurMode && !overviewOpen && bgVis >= 0.99f;
        double fillOp = blurMode ? 0.0 : static_cast<double>(bgVis);
        double strokeOp = overviewOpen ? 0.0 : static_cast<double>(bgVis);
        bool fillModeChanged = !g_lastFillModeValid || g_lastFillBlurMode != blurMode;
        bool wantWca = blurMode || overviewOpen || bgVis < 0.99f;
        ApplyTaskbarAcrylic(hTaskbarWnd, wantWca, (blurMode && useAcrylic) ? 1.0f : 0.0f,
                            fillModeChanged);
        Media::Brush topBarBrush = fillModeChanged ? CreateTopBarFillBrush(blurMode) : Media::Brush{nullptr};
        if (fillModeChanged) {
            g_lastFillModeValid = true;
            g_lastFillBlurMode = blurMode;
        }

        Controls::Grid rootGrid{nullptr};
        if (auto rg = FindChildByName(taskbarFrame, L"RootGrid")) {
            rootGrid = rg.try_as<Controls::Grid>();
            if (auto bg = FindChildByClass(rg, L"Taskbar.TaskbarBackground")) {
                if (auto bgFill = FindChildByName(bg, L"BackgroundFill")) {
                    if (auto shape = bgFill.try_as<Shapes::Shape>()) {
                        bool tracked = false;
                        if (g_styledShapes) {
                            for (auto const& s : *g_styledShapes) {
                                if (s.shape.get() == shape) {
                                    tracked = true;
                                    break;
                                }
                            }
                        }
                        if (!tracked || fillModeChanged) {
                            StyleShapeBlack(shape, topBarBrush ? topBarBrush : CreateTopBarFillBrush(blurMode));
                        }
                        if (shape.Opacity() != fillOp) {
                            shape.Opacity(fillOp);
                        }
                    } else if (auto border = bgFill.try_as<Controls::Border>()) {
                        bool tracked = false;
                        if (g_styledBorders) {
                            for (auto const& b : *g_styledBorders) {
                                if (b.border.get() == border) {
                                    tracked = true;
                                    break;
                                }
                            }
                        }
                        if (!tracked || fillModeChanged) {
                            StyleBorderBlack(border, topBarBrush ? topBarBrush : CreateTopBarFillBrush(blurMode));
                        }
                        if (border.Opacity() != fillOp) {
                            border.Opacity(fillOp);
                        }
                    }
                }
                CollectAndTrackNativeBgStrokes(rootContent);
                ApplyNativeBgStrokeState(overviewOpen, strokeOp);
            }

            if (auto repeater = FindChildByName(rg, L"TaskbarFrameRepeater")) {
                int childCount = Media::VisualTreeHelper::GetChildrenCount(repeater);
                for (int i = 0; i < childCount; i++) {
                    auto child = Media::VisualTreeHelper::GetChild(repeater, i);
                    if (auto fe = child.try_as<FrameworkElement>()) {
                        winrt::hstring cls = winrt::get_class_name(child);
                        if (cls == L"Taskbar.ExperienceToggleButton" ||
                            cls == L"Taskbar.TaskListButton" ||
                            cls == L"Taskbar.OverflowToggleButton" ||
                            cls == L"Taskbar.SearchBoxButton") {
                            HideElement(fe);
                        }
                    }
                }
            }
        }

        bool showActivities = false;
        bool showLabel = false;
        bool centerClock = false;
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            showActivities = g_settings.showActivitiesIndicator;
            showLabel = g_settings.showActiveWindowLabel;
            centerClock = showLabel || (g_settings.clockPosition == ClockPosition::Center);
        }

        double activitiesW = UpdateActivitiesIndicatorInRootGrid(rootGrid, showActivities);
        double besideActivitiesX = showActivities ? (kLeftClockMarginPx - 2.0 + activitiesW + kActivitiesRightGapPx)
                                                  : (kLeftClockMarginPx + 2.0);
        double leftClockX = showActivities ? besideActivitiesX : kLeftClockMarginPx;

        auto clockBtn = FindChildByName(rootContent, L"NotificationCenterButton");
        if (clockBtn) {
            ApplyCustomClockText(clockBtn);
            EnsureClockAutoFit(clockBtn, centerClock);
            AlignClockText(clockBtn, centerClock);
            if (rootGrid) {
                AnchorClockInRootGrid(rootGrid, rootContent, clockBtn, centerClock, leftClockX);
            }
        }
        UpdateActiveWindowLabelInRootGrid(rootGrid, clockBtn, showLabel, besideActivitiesX);
    } catch (...) {
        Wh_Log(L"[TopBar] ApplyTopBar error: %08X", winrt::to_hresult());
    }
}

void RestoreTopBarOnUiThread(void*) {
    g_desiredWcaValid.store(false, std::memory_order_relaxed);
    g_lastWcaHwnd = nullptr;
    g_lastFillModeValid = false;
    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        ApplyTaskbarAcrylic(hTaskbarWnd, false, 0.0f, true);
    }
    try {
        RemoveActivitiesIndicator();
        RemoveActiveWindowLabel();
        RestoreCustomClockTextIfAny();

        if (auto clock = g_movedClock.clockButton.get()) {
            if (auto host = g_movedClock.hostGrid.get()) {
                uint32_t idx = 0;
                if (host.Children().IndexOf(clock, idx)) {
                    host.Children().RemoveAt(idx);
                }
            }
            clock.MinWidth(g_movedClock.origMinWidth);
            clock.Width(g_movedClock.origWidth);
            clock.HorizontalAlignment(g_movedClock.origHorizAlign);
            clock.VerticalAlignment(g_movedClock.origVertAlign);
            clock.Margin(g_movedClock.origMargin);
            Controls::Grid::SetColumn(clock, g_movedClock.origColumn);
            Controls::Grid::SetColumnSpan(clock, g_movedClock.origColumnSpan);
            if (auto ctrl = clock.try_as<Controls::Control>()) {
                ctrl.HorizontalContentAlignment(g_movedClock.origHorizContentAlign);
            }
            if (auto origParent = g_movedClock.origParent.get()) {
                uint32_t count = origParent.Children().Size();
                uint32_t insertAt =
                    g_movedClock.origIndex <= count ? g_movedClock.origIndex : count;
                origParent.Children().InsertAt(insertAt, clock);
            }
        }

        if (g_movedClock.hasTrayMargin) {
            if (auto trayGrid = g_movedClock.trayFrameGrid.get()) {
                trayGrid.Margin(g_movedClock.origTrayMargin);
            }
        }
        g_movedClock = {};

        for (auto const& item : g_nativeBgStrokes) {
            if (auto fe = item.element.get()) {
                fe.VerticalAlignment(item.origVertAlign);
                fe.Opacity(item.origOpacity);
                fe.Visibility(item.origVisibility);
            }
        }
        g_nativeBgStrokes.clear();

        for (auto const& item : g_hiddenElements) {
            if (auto fe = item.element.get()) {
                fe.Visibility(item.origVisibility);
            }
        }
        g_hiddenElements.clear();

        if (g_styledShapes) {
            for (auto const& item : *g_styledShapes) {
                if (auto shape = item.shape.get()) {
                    shape.Opacity(1.0);
                    shape.Fill(item.origFill);
                }
            }
            g_styledShapes.reset();
        }

        if (g_styledBorders) {
            for (auto const& item : *g_styledBorders) {
                if (auto border = item.border.get()) {
                    border.Opacity(1.0);
                    border.Background(item.origBackground);
                }
            }
            g_styledBorders.reset();
        }

        for (auto const& item : g_alignedTextBlocks) {
            if (auto tb = item.textBlock.get()) {
                tb.TextAlignment(item.origTextAlign);
                tb.HorizontalAlignment(item.origHorizAlign);
            }
        }
        g_alignedTextBlocks.clear();
    } catch (...) {
        Wh_Log(L"[TopBar] RestoreTopBar error: %08X", winrt::to_hresult());
    }
}

void UpdateLabelTextOnlyOnUiThread(void*) {
    if (g_unloading) {
        return;
    }
    bool showLabel = false;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        showLabel = g_settings.showActiveWindowLabel;
    }
    if (!showLabel) {
        return;
    }
    if (auto label = g_activeWindowLabel.get()) {
        std::wstring title = GetActiveWindowDisplayTitle();
        if (title != g_lastActiveLabelText || label.Text() != title) {
            label.Text(title);
            g_lastActiveLabelText = std::move(title);
        }
    }
}

void UpdateLabelTextOnly() {
    if (g_unloading || !g_taskbarDllResolved ||
        !g_isShellProcess.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd && GetPropW(hTaskbarWnd, L"TaskbandHWND")) {
        RunFromWindowThread(hTaskbarWnd, UpdateLabelTextOnlyOnUiThread, nullptr);
    }
}

void EnsureApplied() {
    if (g_unloading || !g_taskbarDllResolved ||
        !g_isShellProcess.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd || !GetPropW(hTaskbarWnd, L"TaskbandHWND")) {
        return;
    }
    RunFromWindowThread(hTaskbarWnd, ApplyTopBarOnUiThread, nullptr);
}

void TickActivitiesAnimation() {
    if (g_unloading || !g_activitiesAnimating ||
        !g_isShellProcess.load(std::memory_order_relaxed)) {
        return;
    }
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (hTaskbarWnd) {
        RunFromWindowThread(hTaskbarWnd, TickActivitiesMorphOnUiThread, nullptr);
    }
}

}  // namespace TopBar

// ============================================================================
// Subsystem 3: Dash-to-Dock Bottom Dock + GTK-Style Context Menu
// ============================================================================

namespace BottomDock {

struct DockItem {
    std::wstring id;
    std::wstring exeStem;
    std::wstring aumid;
    std::wstring title;
    std::wstring launchPath;
    std::wstring launchArgs;
    std::wstring lnkPath;
    bool isPinned = false;
    bool isStartButton = false;
    HICON icon = nullptr;
    std::shared_ptr<Gdiplus::Bitmap> cachedIconBmp;
    int cachedIconPx = 0;
    UINT cachedIconAge = 0;
    std::vector<HWND> windows;
    bool isActive = false;
};

constexpr PROPERTYKEY kPkeyAppUserModelId = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
    5,
};

constexpr wchar_t kDockClassName[] = L"WindhawkGnomeLikeDockWnd";
constexpr wchar_t kMenuClassName[] = L"WindhawkGnomeLikeMenuWnd";
constexpr wchar_t kOverviewBackdropClass[] = L"WindhawkGnomeLikeOverviewWnd";
constexpr wchar_t kOverviewChromeClass[] = L"WindhawkGnomeLikeOverviewChromeWnd";
constexpr UINT kMsgToggleOverview = WM_APP + 42;
constexpr UINT kMsgSwitchDesktopOffset = WM_APP + 43;
constexpr UINT kMsgOpenOverview = WM_APP + 44;
constexpr UINT kMsgCloseOverview = WM_APP + 45;
constexpr UINT kMsgEnsureOverviewOnTop = WM_APP + 46;
constexpr UINT kMsgSettingsChanged = WM_APP + 47;
constexpr UINT_PTR kTimerTickId = 1001;
constexpr UINT_PTR kOverviewAnimTimerId = 1002;
constexpr UINT_PTR kOverviewReflowTimerId = 1003;
constexpr UINT kTickIntervalFastMs = 16;
constexpr UINT kTickIntervalIdleMs = 150;

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HWND g_hwnd = nullptr;
ULONG_PTR g_gdiplusToken = 0;
std::atomic<bool> g_stopRequested = false;
std::atomic<HWND> g_dockHwndAtomic{nullptr};

std::vector<DockItem> g_items;
std::mutex g_itemsMutex;
int g_hoverIndex = -1;
bool g_cursorOverDock = false;
bool g_occludedByWindow = false;
bool g_dockVisible = true;
bool g_contextMenuOpen = false;
float g_slideProgress = 1.0f;
ULONGLONG g_leaveTimeMs = 0;
ULONGLONG g_lastScanMs = 0;
ULONGLONG g_lastActivitiesPollMs = 0;
ULONGLONG g_lastTopBarVerifyMs = 0;
UINT g_currentTimerMs = 0;

RECT g_dockRect{};
int g_tileSize = 44;
int g_tileGap = 4;
int g_padding = 6;
int g_bottomGap = 6;
int g_iconSize = 32;
int g_outerRadius = 18;
int g_tileRadius = 12;

std::wstring ToLower(std::wstring s) {
    for (auto& ch : s) {
        ch = towlower(ch);
    }
    return s;
}

std::wstring FileStemFromPath(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    std::wstring name = (slash == std::wstring::npos) ? path : path.substr(slash + 1);
    size_t dot = name.rfind(L'.');
    if (dot != std::wstring::npos) {
        name.resize(dot);
    }
    return ToLower(name);
}

bool IsProxyLauncherStem(std::wstring_view stem) {
    return stem == L"chrome_proxy" || stem == L"msedge_proxy" || stem == L"brave_proxy" ||
           stem == L"vivaldi_proxy" || stem == L"opera_proxy" || stem == L"chrome" ||
           stem == L"msedge" || stem == L"brave" || stem == L"firefox" || stem == L"update";
}

std::wstring GetWindowProcessPath(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!pid) {
        return {};
    }
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) {
        return {};
    }
    WCHAR buf[MAX_PATH]{};
    DWORD len = ARRAYSIZE(buf);
    std::wstring result;
    if (QueryFullProcessImageNameW(hProc, 0, buf, &len)) {
        result.assign(buf, len);
    }
    CloseHandle(hProc);
    return result;
}

std::wstring GetWindowAumid(HWND hwnd) {
    std::wstring result;
    IPropertyStore* pps = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&pps)))) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(pps->GetValue(kPkeyAppUserModelId, &pv)) && pv.vt == VT_LPWSTR &&
            pv.pwszVal) {
            result = ToLower(pv.pwszVal);
        }
        PropVariantClear(&pv);
        pps->Release();
    }
    return result;
}

bool IsWindowCloaked(HWND hwnd) {
    BOOL cloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
           cloaked;
}

bool IsTaskbarAppWindow(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || hwnd == g_hwnd) {
        return false;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) {
        return false;
    }
    // Skip floating helper toolbars (e.g. Snipping Tool "Recording toolbar")
    if ((exStyle & WS_EX_NOACTIVATE) && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }
    if (!(exStyle & WS_EX_APPWINDOW) && GetWindow(hwnd, GW_OWNER) != nullptr) {
        return false;
    }
    if (IsWindowCloaked(hwnd)) {
        return false;
    }
    WCHAR cls[64]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"Progman") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
            _wcsicmp(cls, kMenuClassName) == 0 ||
            _wcsicmp(cls, kOverviewBackdropClass) == 0 ||
            _wcsicmp(cls, kOverviewChromeClass) == 0) {
            return false;
        }
    }
    RECT rc{};
    if (!GetWindowRect(hwnd, &rc) || (rc.right - rc.left) <= 0 || (rc.bottom - rc.top) <= 0) {
        return false;
    }
    return true;
}

// Convert any HICON to a crisp, true-alpha PixelFormat32bppPARGB Gdiplus::Bitmap
// scaled with high-quality bicubic filtering (sharp even below 32px!).
std::unique_ptr<Gdiplus::Bitmap> IconToPARGBBitmap(HICON icon, int targetPx) {
    if (!icon || targetPx <= 0) {
        return nullptr;
    }
    ICONINFO ii{};
    if (!GetIconInfo(icon, &ii)) {
        return nullptr;
    }
    BITMAP bm{};
    int srcW = 0, srcH = 0;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) && bm.bmWidth > 0 &&
        bm.bmHeight > 0) {
        srcW = bm.bmWidth;
        srcH = bm.bmHeight;
    }

    std::unique_ptr<Gdiplus::Bitmap> srcBmp;
    if (srcW > 0 && srcH > 0) {
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = srcW;
        bmi.bmiHeader.biHeight = -srcH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        std::vector<uint32_t> colorPx(static_cast<size_t>(srcW) * static_cast<size_t>(srcH), 0);
        HDC hdc = GetDC(nullptr);
        bool gotColor =
            GetDIBits(hdc, ii.hbmColor, 0, static_cast<UINT>(srcH), colorPx.data(), &bmi,
                      DIB_RGB_COLORS) != 0;
        if (gotColor) {
            bool hasAlpha = false;
            for (uint32_t p : colorPx) {
                if ((p & 0xFF000000u) != 0) {
                    hasAlpha = true;
                    break;
                }
            }
            if (!hasAlpha && ii.hbmMask) {
                std::vector<uint32_t> maskPx(static_cast<size_t>(srcW) * static_cast<size_t>(srcH),
                                             0);
                if (GetDIBits(hdc, ii.hbmMask, 0, static_cast<UINT>(srcH), maskPx.data(), &bmi,
                              DIB_RGB_COLORS) != 0) {
                    for (size_t i = 0; i < colorPx.size(); i++) {
                        // In AND mask, 0x000000 = opaque, 0xFFFFFF = transparent.
                        uint32_t a = ((maskPx[i] & 0x00FFFFFFu) == 0) ? 0xFF000000u : 0x00000000u;
                        colorPx[i] = (colorPx[i] & 0x00FFFFFFu) | a;
                    }
                }
            }
            srcBmp = std::make_unique<Gdiplus::Bitmap>(srcW, srcH, PixelFormat32bppPARGB);
            Gdiplus::Rect lr(0, 0, srcW, srcH);
            Gdiplus::BitmapData bd{};
            if (srcBmp->LockBits(&lr, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) ==
                    Gdiplus::Ok &&
                bd.Scan0) {
                for (int y = 0; y < srcH; y++) {
                    uint8_t* dst = static_cast<uint8_t*>(bd.Scan0) + y * bd.Stride;
                    for (int x = 0; x < srcW; x++) {
                        uint32_t c = colorPx[static_cast<size_t>(y) * srcW + x];
                        uint32_t a = (c >> 24) & 0xFFu;
                        uint32_t r = ((c >> 16) & 0xFFu) * a / 255u;
                        uint32_t g = ((c >> 8) & 0xFFu) * a / 255u;
                        uint32_t b = (c & 0xFFu) * a / 255u;
                        dst[x * 4 + 0] = static_cast<uint8_t>(b);
                        dst[x * 4 + 1] = static_cast<uint8_t>(g);
                        dst[x * 4 + 2] = static_cast<uint8_t>(r);
                        dst[x * 4 + 3] = static_cast<uint8_t>(a);
                    }
                }
                srcBmp->UnlockBits(&bd);
            }
        }
        ReleaseDC(nullptr, hdc);
    }

    if (ii.hbmColor) {
        DeleteObject(ii.hbmColor);
    }
    if (ii.hbmMask) {
        DeleteObject(ii.hbmMask);
    }

    if (!srcBmp) {
        return nullptr;
    }

    // Detect Windows SHIL_JUMBO quirk where a small 48x48 icon sits in the top-left
    // corner of an otherwise empty 256x256 canvas — crop tightly to actual content!
    int cropX = 0, cropY = 0, cropW = srcW, cropH = srcH;
    if (srcW >= 128 && srcH >= 128) {
        Gdiplus::Rect lr(0, 0, srcW, srcH);
        Gdiplus::BitmapData bd{};
        if (srcBmp->LockBits(&lr, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &bd) ==
                Gdiplus::Ok &&
            bd.Scan0) {
            int maxX = 0, maxY = 0;
            for (int y = 0; y < srcH; y += 2) {
                const uint8_t* row = static_cast<const uint8_t*>(bd.Scan0) + y * bd.Stride;
                for (int x = 0; x < srcW; x += 2) {
                    if (row[x * 4 + 3] > 8) {
                        if (x > maxX) maxX = x;
                        if (y > maxY) maxY = y;
                    }
                }
            }
            srcBmp->UnlockBits(&bd);
            if (maxX > 0 && maxY > 0 && maxX < srcW / 2 && maxY < srcH / 2) {
                cropW = std::min(srcW, maxX + 2);
                cropH = std::min(srcH, maxY + 2);
            }
        }
    }

    if (cropX == 0 && cropY == 0 && cropW == targetPx && cropH == targetPx && srcW == targetPx &&
        srcH == targetPx) {
        return srcBmp;
    }

    auto out = std::make_unique<Gdiplus::Bitmap>(targetPx, targetPx, PixelFormat32bppPARGB);
    Gdiplus::Graphics g(out.get());
    g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));
    g.DrawImage(srcBmp.get(), Gdiplus::Rect(0, 0, targetPx, targetPx), cropX, cropY, cropW, cropH,
                Gdiplus::UnitPixel);
    return out;
}

HICON ExtractJumboIconFromPath(const std::wstring& path) {
    if (path.empty()) {
        return nullptr;
    }
    SHFILEINFOW sfi{};
    if (!SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_SYSICONINDEX)) {
        return nullptr;
    }
    // Try SHIL_JUMBO (256x256) first, then SHIL_EXTRALARGE (48x48).
    const int kLists[] = {4 /* SHIL_JUMBO */, 2 /* SHIL_EXTRALARGE */};
    for (int listId : kLists) {
        IImageList* il = nullptr;
        if (SUCCEEDED(SHGetImageList(listId, __uuidof(IImageList),
                                     reinterpret_cast<void**>(&il))) &&
            il) {
            HICON hIcon = nullptr;
            if (SUCCEEDED(il->GetIcon(sfi.iIcon, ILD_TRANSPARENT, &hIcon)) && hIcon) {
                il->Release();
                return hIcon;
            }
            il->Release();
        }
    }
    return nullptr;
}

HICON ExtractWindowIcon(HWND hwnd, const std::wstring& exePath) {
    // Prefer 256x256 SHIL_JUMBO shell icon so overview badges & small dock icons stay razor-sharp!
    // Skip proxy browser launchers (chrome_proxy.exe etc.) so PWAs keep their own app icon.
    if (!exePath.empty() && !IsProxyLauncherStem(FileStemFromPath(exePath))) {
        if (HICON hJumbo = ExtractJumboIconFromPath(exePath)) {
            return hJumbo;
        }
    }
    HICON hIcon = nullptr;
    SendMessageTimeoutW(hwnd, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 50,
                        reinterpret_cast<PDWORD_PTR>(&hIcon));
    if (!hIcon) {
        hIcon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    }
    if (!hIcon && !exePath.empty()) {
        if (HICON hJumbo = ExtractJumboIconFromPath(exePath)) {
            return hJumbo;
        }
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(exePath.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON)) {
            return sfi.hIcon;
        }
    }
    return hIcon ? CopyIcon(hIcon) : nullptr;
}

std::vector<std::wstring> GetOrderedPinnedLnkFiles(const std::wstring& folder) {
    std::vector<std::wstring> available;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW((folder + L"*.lnk").c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                available.emplace_back(fd.cFileName);
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    std::vector<BYTE> favBytes;
    DWORD cbData = 0;
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband",
                     L"Favorites", RRF_RT_REG_BINARY, nullptr, nullptr, &cbData) == ERROR_SUCCESS &&
        cbData > 0) {
        favBytes.resize(cbData);
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband",
                         L"Favorites", RRF_RT_REG_BINARY, nullptr, favBytes.data(),
                         &cbData) != ERROR_SUCCESS) {
            favBytes.clear();
        }
    }

    if (favBytes.size() < 4) {
        return available;
    }

    struct RankedFile {
        size_t pos;
        std::wstring name;
    };
    std::vector<RankedFile> ranked;

    const BYTE* base = favBytes.data();
    size_t len = favBytes.size();

    for (const auto& name : available) {
        size_t nameBytes = name.size() * sizeof(wchar_t);
        size_t foundPos = std::wstring::npos;
        if (nameBytes > 0 && len >= nameBytes) {
            for (size_t i = 0; i <= len - nameBytes; i++) {
                if (_wcsnicmp(reinterpret_cast<const wchar_t*>(base + i), name.c_str(),
                              name.size()) == 0) {
                    foundPos = i;
                    break;
                }
            }
        }
        if (foundPos != std::wstring::npos) {
            ranked.push_back({foundPos, name});
        }
    }

    std::sort(ranked.begin(), ranked.end(),
              [](const RankedFile& a, const RankedFile& b) { return a.pos < b.pos; });

    if (!ranked.empty()) {
        std::vector<std::wstring> ordered;
        ordered.reserve(ranked.size());
        for (auto& r : ranked) {
            ordered.push_back(std::move(r.name));
        }
        return ordered;
    }

    return available;
}

std::vector<DockItem> LoadPinnedShortcuts() {
    std::vector<DockItem> pinned;
    constexpr KNOWNFOLDERID kFolderIdRoamingAppData = {
        0x3eb685db, 0x65f9, 0x4cf6, {0xa0, 0x3a, 0xe3, 0xef, 0x65, 0x72, 0x9f, 0x3d}};
    PWSTR appDataPtr = nullptr;
    if (FAILED(SHGetKnownFolderPath(kFolderIdRoamingAppData, 0, nullptr, &appDataPtr)) ||
        !appDataPtr) {
        return pinned;
    }
    std::wstring folder = std::wstring(appDataPtr) +
                          L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar\\";
    CoTaskMemFree(appDataPtr);
    std::vector<std::wstring> orderedFiles = GetOrderedPinnedLnkFiles(folder);

    for (const auto& fileName : orderedFiles) {
        std::wstring lnkPath = folder + fileName;

        // Fresh IShellLinkW per file avoids cached IPropertyStore AUMID leaks.
        IShellLinkW* psl = nullptr;
        if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&psl)))) {
            continue;
        }

        IPersistFile* ppf = nullptr;
        if (SUCCEEDED(psl->QueryInterface(IID_PPV_ARGS(&ppf)))) {
            if (SUCCEEDED(ppf->Load(lnkPath.c_str(), STGM_READ))) {
                WCHAR target[MAX_PATH]{};
                WCHAR args[MAX_PATH]{};
                WCHAR iconLoc[MAX_PATH]{};
                int iconIdx = 0;
                psl->GetPath(target, ARRAYSIZE(target), nullptr, 0);
                psl->GetArguments(args, ARRAYSIZE(args));
                psl->GetIconLocation(iconLoc, ARRAYSIZE(iconLoc), &iconIdx);

                std::wstring aumid;
                IPropertyStore* pps = nullptr;
                if (SUCCEEDED(psl->QueryInterface(IID_PPV_ARGS(&pps)))) {
                    PROPVARIANT pv;
                    PropVariantInit(&pv);
                    if (SUCCEEDED(pps->GetValue(kPkeyAppUserModelId, &pv)) &&
                        pv.vt == VT_LPWSTR && pv.pwszVal) {
                        aumid = ToLower(pv.pwszVal);
                    }
                    PropVariantClear(&pv);
                    pps->Release();
                }

                DockItem item;
                item.launchPath = (target[0] != L'\0') ? target : lnkPath;
                item.launchArgs = args;
                item.lnkPath = lnkPath;
                item.id = ToLower(item.launchPath);
                item.aumid = aumid;
                item.isPinned = true;
                item.exeStem = FileStemFromPath(item.launchPath);

                std::wstring argsLower = ToLower(args);
                size_t procPos = argsLower.find(L"--processstart");
                if (procPos != std::wstring::npos) {
                    size_t exePos = argsLower.find(L".exe", procPos);
                    if (exePos != std::wstring::npos) {
                        size_t start = argsLower.rfind(L' ', exePos);
                        start = (start == std::wstring::npos) ? procPos + 14 : start + 1;
                        if (start < exePos + 4) {
                            std::wstring candidate = argsLower.substr(start, exePos + 4 - start);
                            candidate.erase(
                                std::remove(candidate.begin(), candidate.end(), L'"'),
                                candidate.end());
                            item.exeStem = FileStemFromPath(candidate);
                        }
                    }
                } else if (iconLoc[0] != L'\0') {
                    std::wstring iconLower = ToLower(iconLoc);
                    if (iconLower.ends_with(L".exe")) {
                        item.exeStem = FileStemFromPath(iconLower);
                    }
                }

                std::wstring name = fileName;
                size_t dot = name.rfind(L'.');
                if (dot != std::wstring::npos) {
                    name.resize(dot);
                }
                item.title = name;

                std::wstring normArgs = ToLower(item.launchArgs);
                bool duplicate = false;
                for (const auto& existing : pinned) {
                    if (!item.aumid.empty() && !existing.aumid.empty()) {
                        if (existing.aumid == item.aumid) {
                            duplicate = true;
                            break;
                        }
                    } else if (existing.id == item.id &&
                               ToLower(existing.launchArgs) == normArgs) {
                        duplicate = true;
                        break;
                    }
                }
                if (!duplicate) {
                    SHFILEINFOW sfi{};
                    if (SHGetFileInfoW(lnkPath.c_str(), 0, &sfi, sizeof(sfi),
                                       SHGFI_ICON | SHGFI_LARGEICON)) {
                        item.icon = sfi.hIcon;
                    }
                    pinned.push_back(std::move(item));
                }
            }
            ppf->Release();
        }
        psl->Release();
    }
    return pinned;
}

std::vector<DockItem> g_cachedPins;
HANDLE g_pinDirNotify = INVALID_HANDLE_VALUE;
bool g_pinsDirty = true;
std::atomic<bool> g_dockRefreshPending{false};
std::atomic<bool> g_occlusionRefreshPending{false};
std::atomic<bool> g_labelRefreshPending{false};
std::atomic<bool> g_topBarRefreshPending{false};
HWND g_lastTopBarFg = nullptr;
int g_lastTopBarVdCount = -1;
int g_lastTopBarVdActive = -1;
HWINEVENTHOOK g_winEventHookSys = nullptr;
HWINEVENTHOOK g_winEventHookObj = nullptr;

std::wstring GetUserPinnedTaskbarFolder() {
    constexpr KNOWNFOLDERID kFolderIdRoamingAppData = {
        0x3eb685db, 0x65f9, 0x4cf6, {0xa0, 0x3a, 0xe3, 0xef, 0x65, 0x72, 0x9f, 0x3d}};
    PWSTR appDataPtr = nullptr;
    if (FAILED(SHGetKnownFolderPath(kFolderIdRoamingAppData, 0, nullptr, &appDataPtr)) ||
        !appDataPtr) {
        return L"";
    }
    std::wstring folder = std::wstring(appDataPtr) +
                          L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar\\";
    CoTaskMemFree(appDataPtr);
    return folder;
}

void ClearCachedPins() {
    for (auto& p : g_cachedPins) {
        if (p.icon) {
            DestroyIcon(p.icon);
            p.icon = nullptr;
        }
    }
    g_cachedPins.clear();
}

void RefreshDockItemsAndOcclusion() {
    // Check directory change notification on User Pinned\TaskBar (zero .lnk I/O when unchanged!).
    if (g_pinDirNotify != INVALID_HANDLE_VALUE &&
        WaitForSingleObject(g_pinDirNotify, 0) == WAIT_OBJECT_0) {
        g_pinsDirty = true;
        FindNextChangeNotification(g_pinDirNotify);
    }
    if (g_pinsDirty) {
        ClearCachedPins();
        g_cachedPins = LoadPinnedShortcuts();
        g_pinsDirty = false;
    }

    std::vector<DockItem> nextItems;
    nextItems.reserve(g_cachedPins.size() + 8);
    for (const auto& p : g_cachedPins) {
        DockItem copy;
        copy.id = p.id;
        copy.exeStem = p.exeStem;
        copy.aumid = p.aumid;
        copy.title = p.title;
        copy.launchPath = p.launchPath;
        copy.launchArgs = p.launchArgs;
        copy.lnkPath = p.lnkPath;
        copy.isPinned = p.isPinned;
        copy.isStartButton = p.isStartButton;
        copy.icon = p.icon ? CopyIcon(p.icon) : nullptr;
        copy.cachedIconBmp = p.cachedIconBmp;
        copy.cachedIconPx = p.cachedIconPx;
        nextItems.push_back(std::move(copy));
    }

    StartButtonPos startPos;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        startPos = g_settings.startButtonPos;
    }

    if (startPos == StartButtonPos::Left) {
        DockItem startItem;
        startItem.id = L"__start__";
        startItem.title = L"Start";
        startItem.isStartButton = true;
        nextItems.insert(nextItems.begin(), std::move(startItem));
    }

    HWND fg = GetForegroundWindow();

    struct EnumState {
        std::vector<DockItem>* items;
        HWND fg;
        bool occluded;
        RECT dockCheckRect;
    };

    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);

    int estimatedH = g_tileSize + g_padding * 2;
    RECT dockCheckRect{
        mi.rcMonitor.left,
        mi.rcMonitor.bottom - g_bottomGap - estimatedH,
        mi.rcMonitor.right,
        mi.rcMonitor.bottom,
    };

    EnumState state{&nextItems, fg, false, dockCheckRect};

    auto enumProc = [](HWND hwnd, LPARAM lParam) CALLBACK -> BOOL {
        auto* st = reinterpret_cast<EnumState*>(lParam);
        if (!IsTaskbarAppWindow(hwnd)) {
            return TRUE;
        }

        if (!IsIconic(hwnd)) {
            RECT wr{};
            if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) {
                GetWindowRect(hwnd, &wr);
            }
            RECT inter{};
            if (IntersectRect(&inter, &wr, &st->dockCheckRect)) {
                st->occluded = true;
            }
        }

        std::wstring exePath = GetWindowProcessPath(hwnd);
        if (exePath.empty()) {
            return TRUE;
        }
        std::wstring key = ToLower(exePath);
        std::wstring exeStem = FileStemFromPath(exePath);
        std::wstring winAumid = GetWindowAumid(hwnd);

        DockItem* matched = nullptr;
        if (!winAumid.empty()) {
            for (auto& item : *st->items) {
                if (!item.isStartButton && !item.aumid.empty() && item.aumid == winAumid) {
                    matched = &item;
                    break;
                }
            }
        }
        if (!matched && !IsProxyLauncherStem(exeStem)) {
            for (auto& item : *st->items) {
                if (item.isStartButton) {
                    continue;
                }
                if (item.id == key || (!exeStem.empty() && item.exeStem == exeStem)) {
                    matched = &item;
                    break;
                }
            }
        }
        if (!matched && IsProxyLauncherStem(exeStem)) {
            for (auto& item : *st->items) {
                if (!item.isStartButton && !item.isPinned && item.id == key) {
                    matched = &item;
                    break;
                }
            }
        }

        if (!matched) {
            DockItem newItem;
            newItem.id = key;
            newItem.exeStem = exeStem;
            newItem.aumid = winAumid;
            newItem.launchPath = exePath;
            WCHAR title[256]{};
            InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
            newItem.title = title;
            // Reuse existing icon for running apps instead of re-extracting 256px SHIL_JUMBO on every scan.
            HICON reusedIcon = nullptr;
            {
                std::lock_guard<std::mutex> lock(g_itemsMutex);
                for (const auto& prev : g_items) {
                    if (!prev.isStartButton && !prev.isPinned && prev.id == key && prev.icon) {
                        reusedIcon = CopyIcon(prev.icon);
                        break;
                    }
                }
            }
            newItem.icon = reusedIcon ? reusedIcon : ExtractWindowIcon(hwnd, exePath);
            st->items->push_back(std::move(newItem));
            matched = &st->items->back();
        }

        matched->windows.push_back(hwnd);
        if (hwnd == st->fg) {
            matched->isActive = true;
        }
        return TRUE;
    };
    EnumWindows(enumProc, reinterpret_cast<LPARAM>(&state));

    if (startPos == StartButtonPos::Right) {
        DockItem startItem;
        startItem.id = L"__start__";
        startItem.title = L"Start";
        startItem.isStartButton = true;
        nextItems.push_back(std::move(startItem));
    }

    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        // Carry forward cached PARGB icon bitmaps so animation ticks and scans never re-decode
        // unchanged icons at 256x256 every 240ms. Refresh periodically (~10s) to catch icon updates.
        for (auto& next : nextItems) {
            if (next.isStartButton) {
                continue;
            }
            for (auto& old : g_items) {
                if (old.id == next.id && old.cachedIconBmp && old.cachedIconPx == g_iconSize &&
                    old.cachedIconAge < 40) {
                    next.cachedIconBmp = std::move(old.cachedIconBmp);
                    next.cachedIconPx = old.cachedIconPx;
                    next.cachedIconAge = old.cachedIconAge + 1;
                    break;
                }
            }
        }
        for (auto& old : g_items) {
            if (old.icon) {
                DestroyIcon(old.icon);
            }
        }
        g_items = std::move(nextItems);
    }

    g_occludedByWindow = state.occluded;
}

void AddRoundedRectPath(Gdiplus::GraphicsPath& path, Gdiplus::RectF rect, float radius) {
    float d = radius * 2.0f;
    if (d > rect.Width) d = rect.Width;
    if (d > rect.Height) d = rect.Height;
    path.AddArc(rect.X, rect.Y, d, d, 180, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270, 90);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

struct WallpaperSource {
    std::wstring path;
    std::wstring cacheKey;
};

std::wstring BuildWallpaperCacheKey(const std::wstring& path,
                                    const WIN32_FILE_ATTRIBUTE_DATA& fad) {
    WCHAR meta[128]{};
    swprintf_s(meta, L"|%lu:%lu|%lu:%lu",
               static_cast<unsigned long>(fad.nFileSizeHigh),
               static_cast<unsigned long>(fad.nFileSizeLow),
               static_cast<unsigned long>(fad.ftLastWriteTime.dwHighDateTime),
               static_cast<unsigned long>(fad.ftLastWriteTime.dwLowDateTime));
    return path + meta;
}

std::wstring GetTranscodedWallpaperPath() {
    constexpr KNOWNFOLDERID kFolderIdRoamingAppData = {
        0x3EB685DB, 0x65F9, 0x4CF6, {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}};
    PWSTR appDataPtr = nullptr;
    if (FAILED(SHGetKnownFolderPath(kFolderIdRoamingAppData, 0, nullptr, &appDataPtr)) ||
        !appDataPtr) {
        return {};
    }
    std::wstring result(appDataPtr);
    CoTaskMemFree(appDataPtr);
    result += L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper";
    return result;
}

std::optional<WallpaperSource> ResolveWallpaperSource() {
    // Check SPI_GETDESKWALLPAPER first so an empty path (solid-color background) never shows
    // a stale TranscodedWallpaper, and valid source files always win. Fall back to Windows'
    // cached TranscodedWallpaper only when SPI_GETDESKWALLPAPER is non-empty but missing
    // (e.g. the user moved, renamed, or deleted the original image after setting it).
    WCHAR spiPath[MAX_PATH]{};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(spiPath), spiPath, 0);
    if (spiPath[0] == L'\0') {
        return std::nullopt;
    }

    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (GetFileAttributesExW(spiPath, GetFileExInfoStandard, &fad) &&
        !(fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
        (fad.nFileSizeHigh > 0 || fad.nFileSizeLow > 0)) {
        std::wstring p(spiPath);
        return WallpaperSource{p, BuildWallpaperCacheKey(p, fad)};
    }

    std::wstring transcoded = GetTranscodedWallpaperPath();
    if (!transcoded.empty() &&
        GetFileAttributesExW(transcoded.c_str(), GetFileExInfoStandard, &fad) &&
        !(fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
        (fad.nFileSizeHigh > 0 || fad.nFileSizeLow > 0)) {
        return WallpaperSource{transcoded, BuildWallpaperCacheKey(transcoded, fad)};
    }
    return std::nullopt;
}

void ApplyExifOrientation(Gdiplus::Bitmap& bmp) {
    UINT size = bmp.GetPropertyItemSize(PropertyTagOrientation);
    if (size < sizeof(Gdiplus::PropertyItem)) {
        return;
    }
    std::vector<BYTE> buf(size);
    auto* item = reinterpret_cast<Gdiplus::PropertyItem*>(buf.data());
    if (bmp.GetPropertyItem(PropertyTagOrientation, size, item) != Gdiplus::Ok ||
        !item->value || item->length < sizeof(WORD)) {
        return;
    }
    WORD orient = *static_cast<const WORD*>(item->value);
    Gdiplus::RotateFlipType rf = Gdiplus::RotateNoneFlipNone;
    switch (orient) {
        case 2: rf = Gdiplus::RotateNoneFlipX; break;
        case 3: rf = Gdiplus::Rotate180FlipNone; break;
        case 4: rf = Gdiplus::Rotate180FlipX; break;
        case 5: rf = Gdiplus::Rotate90FlipX; break;
        case 6: rf = Gdiplus::Rotate90FlipNone; break;
        case 7: rf = Gdiplus::Rotate270FlipX; break;
        case 8: rf = Gdiplus::Rotate270FlipNone; break;
        default: break;
    }
    if (rf != Gdiplus::RotateNoneFlipNone) {
        bmp.RotateFlip(rf);
    }
}

std::unique_ptr<Gdiplus::Bitmap> LoadOrientedWallpaperBitmap(const std::wstring& primaryPath) {
    auto tryLoad = [](const std::wstring& path) -> std::unique_ptr<Gdiplus::Bitmap> {
        if (path.empty()) {
            return nullptr;
        }
        auto bmp = std::make_unique<Gdiplus::Bitmap>(path.c_str());
        if (bmp->GetLastStatus() != Gdiplus::Ok || bmp->GetWidth() == 0 ||
            bmp->GetHeight() == 0) {
            return nullptr;
        }
        ApplyExifOrientation(*bmp);
        return bmp;
    };

    if (auto bmp = tryLoad(primaryPath)) {
        return bmp;
    }
    // If primary (e.g. an unsupported format or mid-write file) fails, try TranscodedWallpaper.
    std::wstring transcoded = GetTranscodedWallpaperPath();
    if (!transcoded.empty() && _wcsicmp(transcoded.c_str(), primaryPath.c_str()) != 0) {
        return tryLoad(transcoded);
    }
    return nullptr;
}

// Fast silky Gaussian-like wallpaper blur (1/8x downscale + 3-pass box blur).
std::unique_ptr<Gdiplus::Bitmap> CreateBlurredWallpaperBitmap(int dstW, int dstH,
                                                              const std::wstring& wpPath) {
    int bw = std::max(64, dstW / 8);
    int bh = std::max(36, dstH / 8);
    auto small = std::make_unique<Gdiplus::Bitmap>(bw, bh, PixelFormat32bppARGB);
    {
        Gdiplus::Graphics g(small.get());
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
        auto raw = LoadOrientedWallpaperBitmap(wpPath);
        if (raw) {
            double srcAspect = static_cast<double>(raw->GetWidth()) / raw->GetHeight();
            double dstAspect = static_cast<double>(bw) / bh;
            double sx = 0, sy = 0, sw = raw->GetWidth(), sh = raw->GetHeight();
            if (srcAspect > dstAspect) {
                sw = raw->GetHeight() * dstAspect;
                sx = (raw->GetWidth() - sw) * 0.5;
            } else {
                sh = raw->GetWidth() / dstAspect;
                sy = (raw->GetHeight() - sh) * 0.5;
            }
            g.DrawImage(raw.get(), Gdiplus::Rect(0, 0, bw, bh), static_cast<INT>(sx),
                        static_cast<INT>(sy), static_cast<INT>(sw), static_cast<INT>(sh),
                        Gdiplus::UnitPixel);
        } else {
            Gdiplus::LinearGradientBrush grad(
                Gdiplus::Point(0, 0), Gdiplus::Point(bw, bh),
                Gdiplus::Color(255, 31, 78, 140), Gdiplus::Color(255, 19, 43, 79));
            g.FillRectangle(&grad, 0, 0, bw, bh);
        }
    }

    Gdiplus::Rect lockRc(0, 0, bw, bh);
    Gdiplus::BitmapData bd{};
    if (small->LockBits(&lockRc, Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite,
                        PixelFormat32bppARGB, &bd) == Gdiplus::Ok &&
        bd.Scan0) {
        std::vector<uint32_t> tmp(static_cast<size_t>(bw) * static_cast<size_t>(bh));
        uint8_t* px = static_cast<uint8_t*>(bd.Scan0);
        int stride = bd.Stride;
        constexpr int kRad = 4;
        for (int pass = 0; pass < 3; pass++) {
            // Horizontal pass
            for (int y = 0; y < bh; y++) {
                const uint8_t* row = px + y * stride;
                for (int x = 0; x < bw; x++) {
                    int sr = 0, sg = 0, sb = 0, cnt = 0;
                    for (int k = -kRad; k <= kRad; k++) {
                        int xx = std::clamp(x + k, 0, bw - 1);
                        sb += row[xx * 4 + 0];
                        sg += row[xx * 4 + 1];
                        sr += row[xx * 4 + 2];
                        cnt++;
                    }
                    tmp[static_cast<size_t>(y) * bw + x] =
                        (0xFFu << 24) | (static_cast<uint32_t>(sr / cnt) << 16) |
                        (static_cast<uint32_t>(sg / cnt) << 8) | static_cast<uint32_t>(sb / cnt);
                }
            }
            // Vertical pass
            for (int y = 0; y < bh; y++) {
                uint8_t* row = px + y * stride;
                for (int x = 0; x < bw; x++) {
                    int sr = 0, sg = 0, sb = 0, cnt = 0;
                    for (int k = -kRad; k <= kRad; k++) {
                        int yy = std::clamp(y + k, 0, bh - 1);
                        uint32_t c = tmp[static_cast<size_t>(yy) * bw + x];
                        sb += static_cast<int>(c & 0xFF);
                        sg += static_cast<int>((c >> 8) & 0xFF);
                        sr += static_cast<int>((c >> 16) & 0xFF);
                        cnt++;
                    }
                    row[x * 4 + 0] = static_cast<uint8_t>(sb / cnt);
                    row[x * 4 + 1] = static_cast<uint8_t>(sg / cnt);
                    row[x * 4 + 2] = static_cast<uint8_t>(sr / cnt);
                    row[x * 4 + 3] = 255;
                }
            }
        }
        small->UnlockBits(&bd);
    }
    return small;
}

std::wstring g_sharedBlurWpKey;
std::shared_ptr<Gdiplus::Bitmap> g_sharedBlurWallBmp;
int g_sharedBlurMonW = 0;
int g_sharedBlurMonH = 0;

std::shared_ptr<Gdiplus::Bitmap> GetSharedBlurredWallpaper(int monW, int monH,
                                                           const std::wstring& wpPath,
                                                           const std::wstring& wpKey) {
    if (g_sharedBlurWallBmp && g_sharedBlurWpKey == wpKey && g_sharedBlurMonW == monW &&
        g_sharedBlurMonH == monH) {
        return g_sharedBlurWallBmp;
    }
    g_sharedBlurWpKey = wpKey;
    g_sharedBlurMonW = monW;
    g_sharedBlurMonH = monH;
    auto bmp = CreateBlurredWallpaperBitmap(monW, monH, wpPath);
    g_sharedBlurWallBmp = bmp ? std::shared_ptr<Gdiplus::Bitmap>(bmp.release()) : nullptr;
    return g_sharedBlurWallBmp;
}

void InvalidateSharedBlurredWallpaper() {
    g_sharedBlurWallBmp.reset();
    g_sharedBlurWpKey.clear();
    g_sharedBlurMonW = 0;
    g_sharedBlurMonH = 0;
}

void EnsureDockBlurredWallpaper(int monW, int monH) {
    auto src = ResolveWallpaperSource();
    if (src) {
        GetSharedBlurredWallpaper(monW, monH, src->path, src->cacheKey);
    } else {
        GetSharedBlurredWallpaper(monW, monH, L"", L"__fallback__");
    }
}

void RenderAndPositionDock() {
    if (!g_hwnd || !IsWindow(g_hwnd)) {
        return;
    }

    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);

    float scale = GetMonitorDpiScale(mon);

    int padSetting, gapSetting, iconSetting;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        padSetting = g_settings.dockPadding;
        gapSetting = g_settings.dockBottomGap;
        iconSetting = g_settings.dockIconSize;
    }

    g_padding = static_cast<int>(std::lround(padSetting * scale));
    g_bottomGap = static_cast<int>(std::lround(gapSetting * scale));
    g_iconSize = static_cast<int>(std::lround(iconSetting * scale));
    g_tileSize = g_iconSize + static_cast<int>(std::lround(12 * scale));
    g_tileGap = static_cast<int>(std::lround(4 * scale));
    g_tileRadius = static_cast<int>(std::lround(12 * scale));
    g_outerRadius = g_tileRadius + g_padding;

    std::lock_guard<std::mutex> lock(g_itemsMutex);
    int count = static_cast<int>(g_items.size());
    if (count == 0) {
        ShowWindow(g_hwnd, SW_HIDE);
        return;
    }

    int dockW = g_padding * 2 + count * g_tileSize + (count - 1) * g_tileGap;
    int dockH = g_padding * 2 + g_tileSize;

    int monW = mi.rcMonitor.right - mi.rcMonitor.left;
    int dockX = mi.rcMonitor.left + (monW - dockW) / 2;
    int shownY = mi.rcMonitor.bottom - g_bottomGap - dockH;
    int hiddenY = mi.rcMonitor.bottom + 4;
    int currentY = static_cast<int>(std::lround(hiddenY + (shownY - hiddenY) * g_slideProgress));

    g_dockRect = RECT{dockX, currentY, dockX + dockW, currentY + dockH};

    if (g_slideProgress <= 0.01f) {
        ShowWindow(g_hwnd, SW_HIDE);
        return;
    }

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = dockW;
    bmi.bmiHeader.biHeight = -dockH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP hOldBmp = static_cast<HBITMAP>(SelectObject(hdcMem, hBmp));

    {
        Gdiplus::Graphics g(hdcMem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        // GNOME Dash-to-Dock pill: solid opaque #2A2A2C (classic) OR rounded frosted
        // blur-my-shell pill that fades smoothly to transparent inside the overview!
        Gdiplus::GraphicsPath pillPath;
        AddRoundedRectPath(
            pillPath,
            Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(dockW), static_cast<float>(dockH)),
            static_cast<float>(g_outerRadius));

        bool blurMode = g_blurDockAtomic.load(std::memory_order_relaxed);
        float bgVis =
            1.0f - std::clamp(g_overviewBlurFade.load(std::memory_order_relaxed), 0.0f, 1.0f);
        if (!blurMode) {
            BYTE bgA = static_cast<BYTE>(
                std::clamp(static_cast<int>(std::lround(bgVis * 255.0f)), 0, 255));
            if (bgA > 0) {
                Gdiplus::SolidBrush bgBrush(Gdiplus::Color(bgA, 42, 42, 44));
                g.FillPath(&bgBrush, &pillPath);
            }
        } else {
            if (bgVis > 0.01f) {
                int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
                EnsureDockBlurredWallpaper(monW, monH);
                if (g_sharedBlurWallBmp) {
                    float bw = static_cast<float>(g_sharedBlurWallBmp->GetWidth());
                    float bh = static_cast<float>(g_sharedBlurWallBmp->GetHeight());
                    float srcX = (static_cast<float>(dockX - mi.rcMonitor.left) /
                                  std::max(1, monW)) *
                                 bw;
                    float srcY = (static_cast<float>(currentY - mi.rcMonitor.top) /
                                  std::max(1, monH)) *
                                 bh;
                    float srcW = (static_cast<float>(dockW) / std::max(1, monW)) * bw;
                    float srcH = (static_cast<float>(dockH) / std::max(1, monH)) * bh;
                    Gdiplus::GraphicsState st = g.Save();
                    g.SetClip(&pillPath, Gdiplus::CombineModeIntersect);
                    Gdiplus::ColorMatrix cm = {{
                        {1.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                        {0.0f, 1.0f, 0.0f, 0.0f, 0.0f},
                        {0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
                        {0.0f, 0.0f, 0.0f, bgVis, 0.0f},
                        {0.0f, 0.0f, 0.0f, 0.0f, 1.0f},
                    }};
                    Gdiplus::ImageAttributes ia;
                    ia.SetColorMatrix(&cm);
                    g.DrawImage(g_sharedBlurWallBmp.get(),
                                Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(dockW),
                                               static_cast<float>(dockH)),
                                srcX, srcY, srcW, srcH, Gdiplus::UnitPixel, &ia);
                    g.Restore(st);
                }
                Gdiplus::SolidBrush frost(
                    Gdiplus::Color(static_cast<BYTE>(112.0f * bgVis), 22, 22, 26));
                g.FillPath(&frost, &pillPath);
            }
        }

        for (int i = 0; i < count; i++) {
            const auto& item = g_items[i];
            int tileX = g_padding + i * (g_tileSize + g_tileGap);
            int tileY = g_padding;

            if (i == g_hoverIndex || item.isActive) {
                Gdiplus::GraphicsPath tilePath;
                AddRoundedRectPath(
                    tilePath,
                    Gdiplus::RectF(static_cast<float>(tileX), static_cast<float>(tileY),
                                   static_cast<float>(g_tileSize), static_cast<float>(g_tileSize)),
                    static_cast<float>(g_tileRadius));
                BYTE alpha = item.isActive ? 42 : 30;
                Gdiplus::SolidBrush tileBrush(Gdiplus::Color(alpha, 255, 255, 255));
                g.FillPath(&tileBrush, &tilePath);
            }

            int iconX = tileX + (g_tileSize - g_iconSize) / 2;
            int iconY = tileY + (g_tileSize - g_iconSize) / 2;

            if (item.isStartButton) {
                Gdiplus::SolidBrush dotBrush(Gdiplus::Color(245, 255, 255, 255));
                float gridSize = g_iconSize * 0.62f;
                float startX = tileX + (g_tileSize - gridSize) / 2.0f;
                float startY = tileY + (g_tileSize - gridSize) / 2.0f;
                float step = gridSize / 3.0f;
                float dotR = std::max(2.0f, step * 0.30f);
                for (int r = 0; r < 3; r++) {
                    for (int c = 0; c < 3; c++) {
                        float cx = startX + c * step + (step - dotR * 2.0f) * 0.5f;
                        float cy = startY + r * step + (step - dotR * 2.0f) * 0.5f;
                        g.FillEllipse(&dotBrush, cx, cy, dotR * 2.0f, dotR * 2.0f);
                    }
                }
            } else if (item.icon) {
                // High-quality bicubic PARGB downscale (cached per item + g_iconSize!).
                if (!item.cachedIconBmp || item.cachedIconPx != g_iconSize) {
                    auto& mutItem = g_items[static_cast<size_t>(i)];
                    if (auto crisp = IconToPARGBBitmap(mutItem.icon, g_iconSize)) {
                        mutItem.cachedIconBmp = std::shared_ptr<Gdiplus::Bitmap>(crisp.release());
                        mutItem.cachedIconPx = g_iconSize;
                        mutItem.cachedIconAge = 0;
                        if (mutItem.isPinned) {
                            for (auto& cp : g_cachedPins) {
                                if (cp.id == mutItem.id) {
                                    cp.cachedIconBmp = mutItem.cachedIconBmp;
                                    cp.cachedIconPx = g_iconSize;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (item.cachedIconBmp) {
                    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
                    g.DrawImage(item.cachedIconBmp.get(), iconX, iconY, g_iconSize, g_iconSize);
                } else {
                    DrawIconEx(hdcMem, iconX, iconY, item.icon, g_iconSize, g_iconSize, 0, nullptr,
                               DI_NORMAL);
                }
            }

            if (!item.windows.empty()) {
                int dotCount = std::min<int>(3, static_cast<int>(item.windows.size()));
                float dotSize = std::max(3.0f, 3.8f * scale);
                float dotGap = std::max(2.0f, 2.5f * scale);
                float totalDotW = dotCount * dotSize + (dotCount - 1) * dotGap;
                float startDotX = tileX + (g_tileSize - totalDotW) / 2.0f;
                float dotY = tileY + g_tileSize - dotSize + std::max(1.0f, 1.5f * scale);
                Gdiplus::SolidBrush runBrush(item.isActive ? Gdiplus::Color(255, 255, 255, 255)
                                                           : Gdiplus::Color(200, 215, 215, 215));
                for (int d = 0; d < dotCount; d++) {
                    g.FillEllipse(&runBrush, startDotX + d * (dotSize + dotGap), dotY, dotSize,
                                  dotSize);
                }
            }
        }
    }

    POINT ptDst{dockX, currentY};
    SIZE szWnd{dockW, dockH};
    POINT ptSrc{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    // Respect other topmost overlays/OSDs (WinTips OSD, volume/brightness flyouts, toasts, etc.):
    // keep the dock in the WS_EX_TOPMOST band without repeatedly yanking it to the very front.
    bool isTopMost = (GetWindowLongPtrW(g_hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    UINT swpFlags = SWP_NOACTIVATE | SWP_SHOWWINDOW | (isTopMost ? SWP_NOZORDER : 0);
    SetWindowPos(g_hwnd, isTopMost ? nullptr : HWND_TOPMOST, dockX, currentY, dockW, dockH,
                 swpFlags);
    UpdateLayeredWindow(g_hwnd, hdcScreen, &ptDst, &szWnd, hdcMem, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(hdcMem, hOldBmp);
    DeleteObject(hBmp);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

void TriggerStartMenu() {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LWIN;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_LWIN;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

int HitTestTile(int clientX, int clientY) {
    if (clientY < g_padding || clientY > g_padding + g_tileSize) {
        return -1;
    }
    int relX = clientX - g_padding;
    if (relX < 0) {
        return -1;
    }
    int stride = g_tileSize + g_tileGap;
    int idx = relX / stride;
    if ((relX % stride) >= g_tileSize) {
        return -1;
    }
    std::lock_guard<std::mutex> lock(g_itemsMutex);
    if (idx >= 0 && idx < static_cast<int>(g_items.size())) {
        return idx;
    }
    return -1;
}

void LaunchNewInstance(const DockItem& item) {
    if (!item.launchPath.empty()) {
        ShellExecuteW(nullptr, L"open", item.launchPath.c_str(),
                      item.launchArgs.empty() ? nullptr : item.launchArgs.c_str(), nullptr,
                      SW_SHOWNORMAL);
    }
}

void HandleTileClick(int idx, bool forceNewInstance) {
    DockItem itemCopy;
    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        if (idx < 0 || idx >= static_cast<int>(g_items.size())) {
            return;
        }
        itemCopy = g_items[idx];
    }

    if (itemCopy.isStartButton) {
        TriggerStartMenu();
        return;
    }

    if (forceNewInstance || itemCopy.windows.empty()) {
        LaunchNewInstance(itemCopy);
        return;
    }

    if (itemCopy.windows.size() == 1) {
        HWND target = itemCopy.windows[0];
        if (GetForegroundWindow() == target && !IsIconic(target)) {
            ShowWindow(target, SW_MINIMIZE);
        } else {
            if (IsIconic(target)) {
                ShowWindow(target, SW_RESTORE);
            }
            SetForegroundWindow(target);
        }
        return;
    }

    HWND fg = GetForegroundWindow();
    size_t nextIdx = 0;
    for (size_t i = 0; i < itemCopy.windows.size(); i++) {
        if (itemCopy.windows[i] == fg) {
            nextIdx = (i + 1) % itemCopy.windows.size();
            break;
        }
    }
    HWND target = itemCopy.windows[nextIdx];
    if (IsIconic(target)) {
        ShowWindow(target, SW_RESTORE);
    }
    SetForegroundWindow(target);
}

static const CLSID kClsidTaskbandPin = {
    0x90AA3A4E, 0x1CBA, 0x4233, {0xB8, 0xBB, 0x53, 0x57, 0x73, 0xD4, 0x84, 0x49}};
static const IID kIidIPinnedList3 = {
    0x0DD79AE2, 0xD156, 0x45D4, {0x9E, 0xEB, 0x3B, 0x54, 0x97, 0x69, 0xE9, 0x40}};

using PinnedList3_Modify_t = HRESULT(STDMETHODCALLTYPE*)(void*, PCIDLIST_ABSOLUTE,
                                                         PCIDLIST_ABSOLUTE, int);

bool InvokePinnedList3Modify(PCIDLIST_ABSOLUTE pidlUnpin, PCIDLIST_ABSOLUTE pidlPin) {
    void* pPinned = nullptr;
    if (FAILED(CoCreateInstance(kClsidTaskbandPin, nullptr, CLSCTX_INPROC_SERVER,
                                kIidIPinnedList3, &pPinned)) ||
        !pPinned) {
        return false;
    }
    void** vtbl = *reinterpret_cast<void***>(pPinned);
    auto fnModify = reinterpret_cast<PinnedList3_Modify_t>(vtbl[16]);
    HRESULT hr = fnModify(pPinned, pidlUnpin, pidlPin, 4);
    reinterpret_cast<IUnknown*>(pPinned)->Release();
    return SUCCEEDED(hr);
}

bool PinItemToTaskbar(const DockItem& item) {
    if (item.launchPath.empty()) {
        return false;
    }
    WCHAR tempDir[MAX_PATH]{};
    DWORD n = GetTempPathW(ARRAYSIZE(tempDir), tempDir);
    if (n == 0 || n >= ARRAYSIZE(tempDir)) {
        return false;
    }
    std::wstring tempLnk = std::wstring(tempDir) + L"glw_pin_" +
                           std::to_wstring(GetCurrentProcessId()) + L"_" +
                           std::to_wstring(GetTickCount64()) + L".lnk";

    bool created = false;
    IShellLinkW* psl = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&psl)))) {
        psl->SetPath(item.launchPath.c_str());
        if (!item.launchArgs.empty()) {
            psl->SetArguments(item.launchArgs.c_str());
        }
        psl->SetIconLocation(item.launchPath.c_str(), 0);
        if (!item.aumid.empty()) {
            IPropertyStore* pps = nullptr;
            if (SUCCEEDED(psl->QueryInterface(IID_PPV_ARGS(&pps)))) {
                PROPVARIANT pv;
                PropVariantInit(&pv);
                pv.vt = VT_LPWSTR;
                pv.pwszVal = const_cast<LPWSTR>(item.aumid.c_str());
                pps->SetValue(kPkeyAppUserModelId, pv);
                pps->Commit();
                pps->Release();
            }
        }
        IPersistFile* ppf = nullptr;
        if (SUCCEEDED(psl->QueryInterface(IID_PPV_ARGS(&ppf)))) {
            created = SUCCEEDED(ppf->Save(tempLnk.c_str(), TRUE));
            ppf->Release();
        }
        psl->Release();
    }
    if (!created) {
        return false;
    }

    bool ok = false;
    if (PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(tempLnk.c_str())) {
        ok = InvokePinnedList3Modify(nullptr, pidl);
        ILFree(pidl);
    }
    DeleteFileW(tempLnk.c_str());
    return ok;
}

bool UnpinItemFromTaskbar(const DockItem& item) {
    if (item.lnkPath.empty()) {
        return false;
    }
    bool ok = false;
    if (PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(item.lnkPath.c_str())) {
        ok = InvokePinnedList3Modify(pidl, nullptr);
        ILFree(pidl);
    }
    return ok;
}

DWORD ResolveEndTaskPid(HWND w, DWORD selfPid) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid == 0 || pid == selfPid) {
        return 0;
    }
    // For UWP apps hosted inside ApplicationFrameHost.exe, target the child CoreWindow PID
    // so ending one UWP app never kills every other open UWP app.
    WCHAR cls[64]{};
    if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0 &&
        wcscmp(cls, L"ApplicationFrameWindow") == 0) {
        struct ChildPidState {
            DWORD hostPid;
            DWORD childPid;
        } st{pid, 0};
        EnumChildWindows(
            w,
            [](HWND child, LPARAM lp) CALLBACK -> BOOL {
                auto* s = reinterpret_cast<ChildPidState*>(lp);
                DWORD cpid = 0;
                GetWindowThreadProcessId(child, &cpid);
                if (cpid != 0 && cpid != s->hostPid) {
                    s->childPid = cpid;
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&st));
        if (st.childPid != 0 && st.childPid != selfPid) {
            return st.childPid;
        }
        return 0;  // Never terminate shared ApplicationFrameHost.exe directly.
    }
    return pid;
}

void EndTaskForItem(const DockItem& item) {
    DWORD selfPid = GetCurrentProcessId();
    for (HWND w : item.windows) {
        DWORD pid = ResolveEndTaskPid(w, selfPid);
        if (pid != 0) {
            if (HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, pid)) {
                TerminateProcess(hProc, 1);
                CloseHandle(hProc);
            }
        } else if (IsWindow(w)) {
            PostMessageW(w, WM_CLOSE, 0, 0);
        }
    }
}

// ----------------------------------------------------------------------------
// Custom GTK/GNOME Adwaita-styled Popover Context Menu
// ----------------------------------------------------------------------------

enum MenuCmd : UINT {
    kCmdNone = 0,
    kCmdNewWindow = 1,
    kCmdPin = 2,
    kCmdUnpin = 3,
    kCmdClose = 4,
    kCmdEndTask = 5,
};

struct MenuEntry {
    MenuCmd cmd = kCmdNone;
    std::wstring label;
    bool isSeparator = false;
    RECT rect{};
};

struct GtkMenuState {
    HWND hwnd = nullptr;
    std::vector<MenuEntry> entries;
    int hoverIdx = -1;
    MenuCmd chosenCmd = kCmdNone;
    bool done = false;
    int width = 180;
    int height = 100;
    int bodyHeight = 92;
    int caretH = 8;
    int caretW = 14;
    float scale = 1.0f;
};

GtkMenuState g_menu;

void RenderGtkMenu() {
    if (!g_menu.hwnd || !IsWindow(g_menu.hwnd)) {
        return;
    }
    int w = g_menu.width;
    int h = g_menu.height;
    float s = g_menu.scale;

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP hOldBmp = static_cast<HBITMAP>(SelectObject(hdcMem, hBmp));

    {
        Gdiplus::Graphics g(hdcMem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        float r = 12.0f * s;
        float bw = static_cast<float>(w - 1);
        float bh = static_cast<float>(g_menu.bodyHeight - 1);
        float cx = w / 2.0f;
        float cw = g_menu.caretW / 2.0f;
        float ch = static_cast<float>(g_menu.caretH);

        // Unified rounded popover path with centered bottom caret (like GNOME GTK).
        Gdiplus::GraphicsPath popPath;
        popPath.AddArc(0.5f, 0.5f, r * 2, r * 2, 180, 90);
        popPath.AddArc(bw - r * 2 + 0.5f, 0.5f, r * 2, r * 2, 270, 90);
        popPath.AddArc(bw - r * 2 + 0.5f, bh - r * 2 + 0.5f, r * 2, r * 2, 0, 90);
        popPath.AddLine(cx + cw, bh + 0.5f, cx, bh + ch - 0.5f);
        popPath.AddLine(cx, bh + ch - 0.5f, cx - cw, bh + 0.5f);
        popPath.AddArc(0.5f, bh - r * 2 + 0.5f, r * 2, r * 2, 90, 90);
        popPath.CloseFigure();

        Gdiplus::SolidBrush bgBrush(Gdiplus::Color(255, 48, 48, 50));
        g.FillPath(&bgBrush, &popPath);

        Gdiplus::Pen borderPen(Gdiplus::Color(35, 255, 255, 255), 1.0f);
        g.DrawPath(&borderPen, &popPath);

        Gdiplus::FontFamily fontFamily(L"Segoe UI");
        Gdiplus::Font font(&fontFamily, 13.0f * s, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush textBrush(Gdiplus::Color(245, 245, 245, 245));
        Gdiplus::SolidBrush sepBrush(Gdiplus::Color(35, 255, 255, 255));
        Gdiplus::SolidBrush hoverBrush(Gdiplus::Color(255, 68, 68, 72));

        Gdiplus::StringFormat sf;
        sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sf.SetAlignment(Gdiplus::StringAlignmentNear);

        for (size_t i = 0; i < g_menu.entries.size(); i++) {
            const auto& e = g_menu.entries[i];
            if (e.isSeparator) {
                float sy = (e.rect.top + e.rect.bottom) / 2.0f;
                g.FillRectangle(&sepBrush, 12.0f * s, sy, w - 24.0f * s, 1.0f);
                continue;
            }
            if (static_cast<int>(i) == g_menu.hoverIdx) {
                Gdiplus::GraphicsPath hp;
                AddRoundedRectPath(
                    hp,
                    Gdiplus::RectF(static_cast<float>(e.rect.left), static_cast<float>(e.rect.top),
                                   static_cast<float>(e.rect.right - e.rect.left),
                                   static_cast<float>(e.rect.bottom - e.rect.top)),
                    7.0f * s);
                g.FillPath(&hoverBrush, &hp);
            }
            Gdiplus::RectF textRect(e.rect.left + 12.0f * s, static_cast<float>(e.rect.top),
                                    (e.rect.right - e.rect.left) - 20.0f * s,
                                    static_cast<float>(e.rect.bottom - e.rect.top));
            g.DrawString(e.label.c_str(), -1, &font, textRect, &sf, &textBrush);
        }
    }

    RECT wr{};
    GetWindowRect(g_menu.hwnd, &wr);
    POINT ptDst{wr.left, wr.top};
    SIZE szWnd{w, h};
    POINT ptSrc{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_menu.hwnd, hdcScreen, &ptDst, &szWnd, hdcMem, &ptSrc, 0, &bf, ULW_ALPHA);

    SelectObject(hdcMem, hOldBmp);
    DeleteObject(hBmp);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

int HitTestMenu(int x, int y) {
    POINT pt{x, y};
    for (size_t i = 0; i < g_menu.entries.size(); i++) {
        if (!g_menu.entries[i].isSeparator && PtInRect(&g_menu.entries[i].rect, pt)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

LRESULT CALLBACK GtkMenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            int idx = HitTestMenu(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx != g_menu.hoverIdx) {
                g_menu.hoverIdx = idx;
                RenderGtkMenu();
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            return 0;
        }
        case WM_MOUSELEAVE: {
            if (g_menu.hoverIdx != -1) {
                g_menu.hoverIdx = -1;
                RenderGtkMenu();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            int idx = HitTestMenu(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx >= 0) {
                g_menu.chosenCmd = g_menu.entries[idx].cmd;
            }
            g_menu.done = true;
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                g_menu.done = true;
            }
            return 0;
        }
        case WM_ACTIVATE: {
            if (LOWORD(wParam) == WA_INACTIVE) {
                g_menu.done = true;
            }
            return 0;
        }
        case WM_KILLFOCUS: {
            g_menu.done = true;
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

MenuCmd ShowGtkContextMenu(const std::vector<MenuEntry>& rawEntries, int anchorX, int anchorY,
                           float scale) {
    g_menu = GtkMenuState{};
    g_menu.scale = scale;
    g_menu.entries = rawEntries;

    int padX = static_cast<int>(std::lround(6 * scale));
    int padY = static_cast<int>(std::lround(6 * scale));
    int rowH = static_cast<int>(std::lround(30 * scale));
    int sepH = static_cast<int>(std::lround(9 * scale));
    g_menu.width = static_cast<int>(std::lround(190 * scale));
    g_menu.caretH = static_cast<int>(std::lround(7 * scale));
    g_menu.caretW = static_cast<int>(std::lround(14 * scale));

    int y = padY;
    for (auto& e : g_menu.entries) {
        if (e.isSeparator) {
            e.rect = RECT{padX, y, g_menu.width - padX, y + sepH};
            y += sepH;
        } else {
            e.rect = RECT{padX, y, g_menu.width - padX, y + rowH};
            y += rowH;
        }
    }
    g_menu.bodyHeight = y + padY;
    g_menu.height = g_menu.bodyHeight + g_menu.caretH;

    int x = anchorX - g_menu.width / 2;
    int top = anchorY - g_menu.height;

    HMONITOR mon = MonitorFromPoint(POINT{anchorX, anchorY}, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(mon, &mi)) {
        x = std::clamp<int>(x, mi.rcMonitor.left + 4, mi.rcMonitor.right - g_menu.width - 4);
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = GtkMenuWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kMenuClassName;
    RegisterClassExW(&wc);

    g_menu.hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kMenuClassName, L"", WS_POPUP, x, top, g_menu.width, g_menu.height,
        g_hwnd, nullptr, wc.hInstance, nullptr);

    if (!g_menu.hwnd) {
        return kCmdNone;
    }

    RenderGtkMenu();
    ShowWindow(g_menu.hwnd, SW_SHOW);
    SetForegroundWindow(g_menu.hwnd);
    SetFocus(g_menu.hwnd);

    MSG msg{};
    while (!g_menu.done && !g_stopRequested && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    MenuCmd chosen = g_menu.chosenCmd;
    if (IsWindow(g_menu.hwnd)) {
        DestroyWindow(g_menu.hwnd);
    }
    g_menu.hwnd = nullptr;
    UnregisterClassW(kMenuClassName, wc.hInstance);
    return chosen;
}

void HandleTileRightClick(int idx) {
    DockItem itemCopy;
    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        if (idx < 0 || idx >= static_cast<int>(g_items.size())) {
            return;
        }
        itemCopy = g_items[idx];
    }

    if (itemCopy.isStartButton) {
        return;
    }

    std::vector<MenuEntry> entries;
    bool hasTopGroup = false;
    if (!itemCopy.launchPath.empty()) {
        entries.push_back({kCmdNewWindow, L"New window", false, {}});
        hasTopGroup = true;
    }
    if (itemCopy.isPinned && !itemCopy.lnkPath.empty()) {
        entries.push_back({kCmdUnpin, L"Unpin from taskbar", false, {}});
        hasTopGroup = true;
    } else if (!itemCopy.isPinned && !itemCopy.launchPath.empty()) {
        entries.push_back({kCmdPin, L"Pin to taskbar", false, {}});
        hasTopGroup = true;
    }

    if (!itemCopy.windows.empty()) {
        if (hasTopGroup) {
            entries.push_back({kCmdNone, L"", true, {}});
        }
        entries.push_back({kCmdClose,
                           itemCopy.windows.size() > 1 ? L"Close all windows" : L"Close window",
                           false,
                           {}});
        entries.push_back({kCmdEndTask, L"End task", false, {}});
    }

    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    float scale = GetMonitorDpiScale(mon);
    int anchorX = g_dockRect.left + g_padding + idx * (g_tileSize + g_tileGap) + g_tileSize / 2;
    int anchorY = g_dockRect.top - static_cast<int>(std::lround(4 * scale));

    g_contextMenuOpen = true;
    MenuCmd cmd = ShowGtkContextMenu(entries, anchorX, anchorY, scale);
    g_contextMenuOpen = false;

    switch (cmd) {
        case kCmdNewWindow:
            LaunchNewInstance(itemCopy);
            break;
        case kCmdPin:
            PinItemToTaskbar(itemCopy);
            g_pinsDirty = true;
            RefreshDockItemsAndOcclusion();
            RenderAndPositionDock();
            break;
        case kCmdUnpin:
            UnpinItemFromTaskbar(itemCopy);
            g_pinsDirty = true;
            RefreshDockItemsAndOcclusion();
            RenderAndPositionDock();
            break;
        case kCmdClose:
            for (HWND w : itemCopy.windows) {
                PostMessageW(w, WM_CLOSE, 0, 0);
            }
            break;
        case kCmdEndTask:
            EndTaskForItem(itemCopy);
            break;
        default:
            break;
    }
}

// ============================================================================
// GNOME-style Activities Overview (DWM Live Thumbnails + Wallpaper Card)
// ============================================================================

namespace ActivitiesOverview {

struct CachedBitmap {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    void* bits = nullptr;
    int w = 0;
    int h = 0;

    void Release() {
        if (dc) {
            if (old) {
                SelectObject(dc, old);
                old = nullptr;
            }
            if (bmp) {
                DeleteObject(bmp);
                bmp = nullptr;
            }
            DeleteDC(dc);
            dc = nullptr;
        }
        bits = nullptr;
        w = 0;
        h = 0;
    }

    bool Create(int width, int height) {
        if (dc && w == width && h == height) {
            return true;
        }
        Release();
        if (width <= 0 || height <= 0) {
            return false;
        }
        HDC screen = GetDC(nullptr);
        dc = CreateCompatibleDC(screen);
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        bmp = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        ReleaseDC(nullptr, screen);
        if (!dc || !bmp) {
            Release();
            return false;
        }
        old = SelectObject(dc, bmp);
        w = width;
        h = height;
        return true;
    }

    void ClearZero() {
        if (bits && w > 0 && h > 0) {
            memset(bits, 0, static_cast<size_t>(w) * static_cast<size_t>(h) * 4);
        }
    }

    void FillSolid(COLORREF rgb) {
        if (!dc || w <= 0 || h <= 0) {
            return;
        }
        RECT rc{0, 0, w, h};
        HBRUSH br = CreateSolidBrush(rgb);
        FillRect(dc, &rc, br);
        DeleteObject(br);
    }
};

constexpr COLORREF kBackdropColorRef = RGB(34, 34, 36);  // #222224 Adwaita dark

struct OvWindow {
    HWND hwnd = nullptr;
    std::wstring title;
    HICON icon = nullptr;
    std::unique_ptr<Gdiplus::Bitmap> badgeBmp;
    ID2D1Bitmap* d2dIconBmp = nullptr;
    HTHUMBNAIL thumb = nullptr;
    SIZE thumbSrcSize{};
    bool thumbHasSize = false;
    bool isMinimized = false;
    GUID desktopId{};
    int desktopIdx = -1;
    RECT origScreenRect{};
    Gdiplus::RectF startRect{};
    Gdiplus::RectF slotRect{};
    Gdiplus::RectF curRect{};
    Gdiplus::RectF closeBtnRect{};
};

struct OvDesktop {
    GUID id{};
    std::vector<int> windowIndices;
    RECT stripRectPx{};         // exact integer pixel bounds (prevents bottom/right clipping)
    Gdiplus::RectF cardRect{};  // updated each frame from carouselPos
    CachedBitmap stripBmp;      // pre-rendered strip thumbnail (baked onto #222224)
    CachedBitmap peekBmp;       // pre-rendered dimmed card + mini windows (NO shadow, NO border)
    CachedBitmap activeMockBmp; // pre-rendered bright card + exact slotRect mocks for GDI fallback
};

struct OverviewState {
    HWND backdropHwnd = nullptr;
    HWND chromeHwnd = nullptr;
    bool classesRegistered = false;
    bool visible = false;
    bool closing = false;
    bool syncingZOrder = false;
    bool timerResActive = false;
    float scale = 1.0f;
    RECT overlayScreenRect{};
    int width = 0;
    int height = 0;
    int dockReservePx = 80;
    int topBarOffsetPx = 0;

    // Layout metrics (computed once per Open/resize)
    float cardW = 0.0f;
    float cardH = 0.0f;
    float cardY = 0.0f;
    float cardGap = 32.0f;
    int stripThumbW = 0;
    int stripThumbH = 0;
    int stripTop = 22;
    int stripGap = 14;

    // Persistent full-screen offscreen buffers (allocated once, reused)
    CachedBitmap backdropBuf;
    CachedBitmap chromeBuf;

    // Cached wallpaper + pre-clipped rounded base bitmaps (rebuilt ONLY on wallpaper/size change)
    std::wstring wallpaperPath;
    std::unique_ptr<Gdiplus::Bitmap> wallpaperBmp;
    CachedBitmap fullWallpaperBmp;  // unclipped full-screen wallpaper for smooth open/close morph
    CachedBitmap blurredWallBmp;    // silky Gaussian-blurred wallpaper for Blur my Shell mode
    CachedBitmap baseCardBmp;       // full active wallpaper card (NO shadow, NO border)
    CachedBitmap basePeekBmp;   // dimmed wallpaper card (NO shadow, NO border)
    CachedBitmap baseStripBmp;  // rounded strip wallpaper base (NO shadow, NO border)
    int baseCardW = 0;
    int baseCardH = 0;
    int basePeekW = 0;
    int basePeekH = 0;
    int baseStripW = 0;
    int baseStripH = 0;

    // Hardware-accelerated Direct2D renderer for locked 60 FPS desktop shrink/expand
    ID2D1Factory* d2dFactory = nullptr;
    ID2D1HwndRenderTarget* d2dRT = nullptr;
    ID2D1SolidColorBrush* d2dBrush = nullptr;
    ID2D1Bitmap* d2dFullWallBmp = nullptr;
    ID2D1Bitmap* d2dBlurredWallBmp = nullptr;
    ID2D1BitmapBrush* d2dWallBrush = nullptr;
    bool d2dFailed = false;
    int d2dRtW = 0;
    int d2dRtH = 0;

    // Open/close animation (time-based wall-clock easing)
    float openProgress = 0.0f;
    float animStartProgress = 0.0f;
    float animTargetProgress = 0.0f;
    ULONGLONG openAnimStartMs = 0;
    bool openAnimating = false;
    bool openAnimAnchored = false;
    HWND pendingActivateHwnd = nullptr;
    HWND prevForegroundHwnd = nullptr;
    std::vector<HWND> openWindowsBeforeOverview;
    bool reflowMode = false;

    // Rigid horizontal desktop carousel animation
    float carouselPos = 0.0f;
    float carouselStartPos = 0.0f;
    float carouselTargetPos = 0.0f;
    ULONGLONG carouselAnimStartMs = 0;
    bool carouselAnimating = false;
    bool carouselAnimAnchored = false;
    int pendingSwitchIdx = -1;
    float thumbFadeIn = 1.0f;
    ULONGLONG thumbFadeStartMs = 0;
    bool thumbFadingIn = false;

    // State
    std::vector<OvDesktop> desktops;
    std::vector<OvWindow> windows;
    int activeDesktopIdx = 0;

    // Dirty flags so idle frames cost 0 CPU
    bool needBackdropPaint = false;
    bool needChromePaint = false;
    bool needThumbUpdate = false;
    bool chromeCleared = false;

    // Hover & drag state
    int hoverWinIdx = -1;
    bool hoverCloseBtn = false;
    int hoverStripIdx = -1;
    int hoverPeekIdx = -1;
    bool lbtnDown = false;
    bool dragging = false;
    int dragWinIdx = -1;
    int dragTargetDesktop = -1;
    POINT dragStartPt{};
    POINT cursorPt{};
    float dragW = 0.0f;
    float dragH = 0.0f;
};

OverviewState g_ov;

void SetHighResTimer(bool enable) {
    if (enable == g_ov.timerResActive) {
        return;
    }
    if (enable) {
        timeBeginPeriod(1);
        g_ov.timerResActive = true;
    } else {
        timeEndPeriod(1);
        g_ov.timerResActive = false;
    }
}

float EaseOutCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    float inv = 1.0f - t;
    return 1.0f - inv * inv * inv;
}

Gdiplus::RectF LerpRect(const Gdiplus::RectF& a, const Gdiplus::RectF& b, float t) {
    return Gdiplus::RectF(
        a.X + (b.X - a.X) * t,
        a.Y + (b.Y - a.Y) * t,
        a.Width + (b.Width - a.Width) * t,
        a.Height + (b.Height - a.Height) * t);
}

bool PtInRectF(const Gdiplus::RectF& r, float x, float y) {
    return x >= r.X && x <= (r.X + r.Width) && y >= r.Y && y <= (r.Y + r.Height);
}

bool PtInRectI(const RECT& r, float x, float y) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

void ClearThumbnails() {
    for (auto& w : g_ov.windows) {
        if (w.thumb) {
            DwmUnregisterThumbnail(w.thumb);
            w.thumb = nullptr;
        }
        w.thumbHasSize = false;
    }
}

void ReleaseD2DWindowIcons() {
    for (auto& w : g_ov.windows) {
        if (w.d2dIconBmp) {
            w.d2dIconBmp->Release();
            w.d2dIconBmp = nullptr;
        }
    }
}

void ReleaseD2DDesktopBitmaps() {
    ReleaseD2DWindowIcons();
}

void ReleaseD2DWallpaperBitmaps() {
    if (g_ov.d2dWallBrush) {
        g_ov.d2dWallBrush->Release();
        g_ov.d2dWallBrush = nullptr;
    }
    if (g_ov.d2dFullWallBmp) {
        g_ov.d2dFullWallBmp->Release();
        g_ov.d2dFullWallBmp = nullptr;
    }
    if (g_ov.d2dBlurredWallBmp) {
        g_ov.d2dBlurredWallBmp->Release();
        g_ov.d2dBlurredWallBmp = nullptr;
    }
}

void ReleaseD2DRenderTarget() {
    ReleaseD2DDesktopBitmaps();
    ReleaseD2DWallpaperBitmaps();
    if (g_ov.d2dBrush) {
        g_ov.d2dBrush->Release();
        g_ov.d2dBrush = nullptr;
    }
    if (g_ov.d2dRT) {
        g_ov.d2dRT->Release();
        g_ov.d2dRT = nullptr;
    }
    g_ov.d2dRtW = 0;
    g_ov.d2dRtH = 0;
}

void ReleaseD2DAll() {
    ReleaseD2DRenderTarget();
    if (g_ov.d2dFactory) {
        g_ov.d2dFactory->Release();
        g_ov.d2dFactory = nullptr;
    }
}

bool EnsureD2DRenderTarget() {
    if (g_ov.d2dFailed || !g_ov.backdropHwnd || g_ov.width <= 0 || g_ov.height <= 0) {
        return false;
    }
    if (!g_ov.d2dFactory) {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                     nullptr, reinterpret_cast<void**>(&g_ov.d2dFactory))) ||
            !g_ov.d2dFactory) {
            g_ov.d2dFailed = true;
            return false;
        }
    }
    if (g_ov.d2dRT && (g_ov.d2dRtW != g_ov.width || g_ov.d2dRtH != g_ov.height)) {
        ReleaseD2DRenderTarget();
    }
    if (!g_ov.d2dRT) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps = D2D1::HwndRenderTargetProperties(
            g_ov.backdropHwnd,
            D2D1::SizeU(static_cast<UINT32>(g_ov.width), static_cast<UINT32>(g_ov.height)),
            D2D1_PRESENT_OPTIONS_NONE);
        if (FAILED(g_ov.d2dFactory->CreateHwndRenderTarget(rtProps, hwndProps, &g_ov.d2dRT)) ||
            !g_ov.d2dRT) {
            g_ov.d2dFailed = true;
            return false;
        }
        g_ov.d2dRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        g_ov.d2dRT->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_ov.d2dBrush);
        g_ov.d2dRtW = g_ov.width;
        g_ov.d2dRtH = g_ov.height;
    }
    return g_ov.d2dRT && g_ov.d2dBrush;
}

ID2D1Bitmap* UploadCachedToD2D(const CachedBitmap& src) {
    if (!g_ov.d2dRT || !src.bits || src.w <= 0 || src.h <= 0) {
        return nullptr;
    }
    ID2D1Bitmap* bmp = nullptr;
    D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
    if (FAILED(g_ov.d2dRT->CreateBitmap(
            D2D1::SizeU(static_cast<UINT32>(src.w), static_cast<UINT32>(src.h)), src.bits,
            static_cast<UINT32>(src.w * 4), props, &bmp))) {
        return nullptr;
    }
    return bmp;
}

ID2D1Bitmap* UploadIconToD2D(HICON icon, int px) {
    if (!g_ov.d2dRT || !icon || px <= 0) {
        return nullptr;
    }
    // Use true premultiplied ARGB extraction (Graphics::GetHDC + DrawIconEx drops alpha to 0!).
    auto bmp = IconToPARGBBitmap(icon, px);
    if (!bmp) {
        return nullptr;
    }
    Gdiplus::Rect rc(0, 0, px, px);
    Gdiplus::BitmapData bd{};
    ID2D1Bitmap* out = nullptr;
    if (bmp->LockBits(&rc, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok &&
        bd.Scan0) {
        D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f,
            96.0f);
        g_ov.d2dRT->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(px), static_cast<UINT32>(px)),
                                 bd.Scan0, static_cast<UINT32>(bd.Stride), props, &out);
        bmp->UnlockBits(&bd);
    }
    return out;
}

void EnsureD2DBitmapsUploaded() {
    if (!EnsureD2DRenderTarget()) {
        return;
    }
    if (!g_ov.d2dFullWallBmp && g_ov.fullWallpaperBmp.bits) {
        g_ov.d2dFullWallBmp = UploadCachedToD2D(g_ov.fullWallpaperBmp);
        if (g_ov.d2dFullWallBmp) {
            D2D1_BITMAP_BRUSH_PROPERTIES bp = D2D1::BitmapBrushProperties(
                D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            g_ov.d2dRT->CreateBitmapBrush(g_ov.d2dFullWallBmp, bp, &g_ov.d2dWallBrush);
        }
    }
    if (!g_ov.d2dBlurredWallBmp && g_ov.blurredWallBmp.bits) {
        g_ov.d2dBlurredWallBmp = UploadCachedToD2D(g_ov.blurredWallBmp);
    }
    for (auto& w : g_ov.windows) {
        if (!w.d2dIconBmp && w.icon) {
            int iconPx = std::max(32, static_cast<int>(std::lround(48.0f * g_ov.scale)));
            w.d2dIconBmp = UploadIconToD2D(w.icon, iconPx);
        }
    }
}

void ClearDesktopBitmaps() {
    ReleaseD2DDesktopBitmaps();
    for (auto& d : g_ov.desktops) {
        d.stripBmp.Release();
        d.peekBmp.Release();
        d.activeMockBmp.Release();
    }
}

void ClearData() {
    ClearThumbnails();
    ClearDesktopBitmaps();
    for (auto& w : g_ov.windows) {
        w.badgeBmp.reset();
        if (w.icon) {
            DestroyIcon(w.icon);
            w.icon = nullptr;
        }
    }
    g_ov.windows.clear();
    g_ov.desktops.clear();
    g_ov.hoverWinIdx = -1;
    g_ov.hoverCloseBtn = false;
    g_ov.hoverStripIdx = -1;
    g_ov.hoverPeekIdx = -1;
    g_ov.dragging = false;
    g_ov.lbtnDown = false;
    g_ov.dragWinIdx = -1;
    g_ov.dragTargetDesktop = -1;
}

void InvalidateBaseCardBitmaps() {
    ReleaseD2DWallpaperBitmaps();
    g_ov.fullWallpaperBmp.Release();
    g_ov.blurredWallBmp.Release();
    g_ov.baseCardBmp.Release();
    g_ov.basePeekBmp.Release();
    g_ov.baseStripBmp.Release();
    g_ov.baseCardW = 0;
    g_ov.baseCardH = 0;
    g_ov.baseStripW = 0;
    g_ov.baseStripH = 0;
}

void EnsureWallpaperLoaded() {
    auto src = ResolveWallpaperSource();
    std::wstring wpPath = src ? src->path : L"";
    std::wstring wpKey = src ? src->cacheKey : L"__fallback__";
    if (g_ov.wallpaperBmp && g_ov.wallpaperPath == wpKey) {
        return;
    }
    g_ov.wallpaperBmp.reset();
    InvalidateBaseCardBitmaps();
    g_ov.wallpaperPath = wpKey;

    int dstW = std::max(320, g_ov.width);
    int dstH = std::max(180, g_ov.height);

    if (auto raw = LoadOrientedWallpaperBitmap(wpPath)) {
        auto scaled = std::make_unique<Gdiplus::Bitmap>(dstW, dstH, PixelFormat32bppPARGB);
        Gdiplus::Graphics g(scaled.get());
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        double srcAspect = static_cast<double>(raw->GetWidth()) / raw->GetHeight();
        double dstAspect = static_cast<double>(dstW) / dstH;
        double sx = 0, sy = 0, sw = raw->GetWidth(), sh = raw->GetHeight();
        if (srcAspect > dstAspect) {
            sw = raw->GetHeight() * dstAspect;
            sx = (raw->GetWidth() - sw) * 0.5;
        } else {
            sh = raw->GetWidth() / dstAspect;
            sy = (raw->GetHeight() - sh) * 0.5;
        }
        g.DrawImage(raw.get(), Gdiplus::Rect(0, 0, dstW, dstH), static_cast<INT>(sx),
                    static_cast<INT>(sy), static_cast<INT>(sw), static_cast<INT>(sh),
                    Gdiplus::UnitPixel);
        g_ov.wallpaperBmp = std::move(scaled);
    }

    if (!g_ov.wallpaperBmp) {
        auto fallback = std::make_unique<Gdiplus::Bitmap>(dstW, dstH, PixelFormat32bppPARGB);
        Gdiplus::Graphics g(fallback.get());
        Gdiplus::LinearGradientBrush grad(
            Gdiplus::Point(0, 0), Gdiplus::Point(dstW, dstH),
            Gdiplus::Color(255, 31, 78, 140), Gdiplus::Color(255, 19, 43, 79));
        g.FillRectangle(&grad, 0, 0, dstW, dstH);
        g_ov.wallpaperBmp = std::move(fallback);
    }

    // Mirror scaled wallpaper into a fast GDI DIB for 60fps open/close desktop shrink morph.
    if (g_ov.wallpaperBmp && g_ov.fullWallpaperBmp.Create(dstW, dstH)) {
        Gdiplus::Graphics g(g_ov.fullWallpaperBmp.dc);
        g.DrawImage(g_ov.wallpaperBmp.get(), 0, 0, dstW, dstH);
    }

    // Reuse the shared 1/8x 3-pass Gaussian blur bitmap cached with the bottom dock!
    auto smallBlur = GetSharedBlurredWallpaper(dstW, dstH, wpPath, wpKey);
    if (smallBlur && g_ov.blurredWallBmp.Create(smallBlur->GetWidth(), smallBlur->GetHeight())) {
        Gdiplus::Graphics g(g_ov.blurredWallBmp.dc);
        g.DrawImage(smallBlur.get(), 0, 0, smallBlur->GetWidth(), smallBlur->GetHeight());
    }
}

void DrawRoundedWallpaperInto(Gdiplus::Graphics& g, const Gdiplus::RectF& rect, float radius,
                              BYTE darkenAlpha) {
    Gdiplus::GraphicsPath path;
    AddRoundedRectPath(path, rect, radius);
    if (g_ov.wallpaperBmp) {
        Gdiplus::GraphicsState st = g.Save();
        g.SetClip(&path, Gdiplus::CombineModeIntersect);
        g.DrawImage(g_ov.wallpaperBmp.get(), rect);
        if (darkenAlpha > 0) {
            Gdiplus::SolidBrush dim(Gdiplus::Color(darkenAlpha, 0, 0, 0));
            g.FillRectangle(&dim, rect);
        }
        g.Restore(st);
    } else {
        Gdiplus::SolidBrush fill(Gdiplus::Color(255, 42, 74, 122));
        g.FillPath(&fill, &path);
    }
}

// Built ONCE per wallpaper / resolution change (zero shadow, zero border!).
void EnsureBaseCardBitmaps() {
    float s = g_ov.scale;
    int cw = std::max(1, static_cast<int>(std::lround(g_ov.cardW)));
    int ch = std::max(1, static_cast<int>(std::lround(g_ov.cardH)));
    int pw = std::max(1, static_cast<int>(std::lround(g_ov.cardW * 0.90f)));
    int ph = std::max(1, static_cast<int>(std::lround(g_ov.cardH * 0.90f)));
    int sw = std::max(1, g_ov.stripThumbW);
    int sh = std::max(1, g_ov.stripThumbH);

    if (!g_ov.baseCardBmp.dc || g_ov.baseCardW != cw || g_ov.baseCardH != ch ||
        g_ov.basePeekW != pw || g_ov.basePeekH != ph) {
        g_ov.baseCardW = cw;
        g_ov.baseCardH = ch;
        g_ov.basePeekW = pw;
        g_ov.basePeekH = ph;
        Gdiplus::RectF inner(0.5f, 0.5f, static_cast<float>(cw) - 1.0f,
                             static_cast<float>(ch) - 1.0f);
        float rad = 22.0f * s;

        if (g_ov.baseCardBmp.Create(cw, ch)) {
            g_ov.baseCardBmp.FillSolid(kBackdropColorRef);
            Gdiplus::Graphics g(g_ov.baseCardBmp.dc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
            DrawRoundedWallpaperInto(g, inner, rad, 18);
        }

        Gdiplus::RectF pInner(0.5f, 0.5f, static_cast<float>(pw) - 1.0f,
                              static_cast<float>(ph) - 1.0f);
        if (g_ov.basePeekBmp.Create(pw, ph)) {
            g_ov.basePeekBmp.FillSolid(kBackdropColorRef);
            Gdiplus::Graphics g(g_ov.basePeekBmp.dc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
            DrawRoundedWallpaperInto(g, pInner, 20.0f * s, 68);
        }
    }

    if (!g_ov.baseStripBmp.dc || g_ov.baseStripW != sw || g_ov.baseStripH != sh) {
        g_ov.baseStripW = sw;
        g_ov.baseStripH = sh;
        // 0.5px inset guarantees zero shaved bottom/right anti-aliased edge pixels.
        Gdiplus::RectF tr(0.5f, 0.5f, static_cast<float>(sw) - 1.0f,
                          static_cast<float>(sh) - 1.0f);
        if (g_ov.baseStripBmp.Create(sw, sh)) {
            g_ov.baseStripBmp.FillSolid(kBackdropColorRef);
            Gdiplus::Graphics g(g_ov.baseStripBmp.dc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBilinear);
            DrawRoundedWallpaperInto(g, tr, 7.0f * s, 28);
        }
    }
}

std::unique_ptr<Gdiplus::Bitmap> BuildIconBadgeBitmap(HICON icon, float scale) {
    if (!icon) {
        return nullptr;
    }
    int iconSz = std::max(16, static_cast<int>(std::lround(40.0f * scale)));
    int pad = std::max(3, static_cast<int>(std::lround(5.0f * scale)));
    int shadowPad = std::max(2, static_cast<int>(std::lround(4.0f * scale)));
    int bSz = iconSz + pad * 2;
    int bmpW = bSz + shadowPad * 2;
    int bmpH = bSz + shadowPad * 2;
    float radius = 12.0f * scale;

    auto bmp = std::make_unique<Gdiplus::Bitmap>(bmpW, bmpH, PixelFormat32bppPARGB);
    Gdiplus::Graphics g(bmp.get());
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.Clear(Gdiplus::Color(0, 0, 0, 0));

    {
        Gdiplus::RectF sh(static_cast<float>(shadowPad), static_cast<float>(shadowPad + 2 * scale),
                          static_cast<float>(bSz), static_cast<float>(bSz));
        Gdiplus::GraphicsPath sp;
        AddRoundedRectPath(sp, sh, radius);
        Gdiplus::SolidBrush sb(Gdiplus::Color(115, 0, 0, 0));
        g.FillPath(&sb, &sp);
    }

    {
        Gdiplus::RectF br(static_cast<float>(shadowPad), static_cast<float>(shadowPad),
                          static_cast<float>(bSz), static_cast<float>(bSz));
        Gdiplus::GraphicsPath bp;
        AddRoundedRectPath(bp, br, radius);
        Gdiplus::SolidBrush bb(Gdiplus::Color(255, 48, 48, 52));
        g.FillPath(&bb, &bp);
        Gdiplus::Pen bpEdge(Gdiplus::Color(60, 255, 255, 255), 1.0f * scale);
        g.DrawPath(&bpEdge, &bp);
    }

    if (auto crisp = IconToPARGBBitmap(icon, iconSz)) {
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        g.DrawImage(crisp.get(), shadowPad + pad, shadowPad + pad, iconSz, iconSz);
    } else {
        HDC hdc = g.GetHDC();
        DrawIconEx(hdc, shadowPad + pad, shadowPad + pad, icon, iconSz, iconSz, 0, nullptr,
                   DI_NORMAL);
        g.ReleaseHDC(hdc);
    }
    return bmp;
}

void DrawMiniWindowsOnto(Gdiplus::Graphics& g, const OvDesktop& d,
                         const Gdiplus::RectF& cardRect, float scaleFactor,
                         bool drawBadgeBacking = false) {
    float baseCardX = (static_cast<float>(g_ov.width) - g_ov.cardW) * 0.5f;
    float baseCardY = g_ov.cardY;
    float sx = (g_ov.cardW > 1.0f) ? (cardRect.Width / g_ov.cardW) : 1.0f;
    float sy = (g_ov.cardH > 1.0f) ? (cardRect.Height / g_ov.cardH) : 1.0f;

    for (int idx : d.windowIndices) {
        const auto& w = g_ov.windows[static_cast<size_t>(idx)];
        // Draw each mock window at its EXACT scaled GNOME slotRect so the
        // peeking card, strip thumbnail, and live DWM preview match 1:1!
        float rx = (w.slotRect.X - baseCardX) * sx;
        float ry = (w.slotRect.Y - baseCardY) * sy;
        float rw = w.slotRect.Width * sx;
        float rh = w.slotRect.Height * sy;
        Gdiplus::RectF mr(cardRect.X + rx, cardRect.Y + ry, rw, rh);
        Gdiplus::GraphicsPath mp;
        AddRoundedRectPath(mp, mr, std::max(2.0f, 8.0f * scaleFactor));
        Gdiplus::SolidBrush fill(Gdiplus::Color(255, 42, 42, 46));
        g.FillPath(&fill, &mp);
        if (w.icon) {
            if (drawBadgeBacking && mr.Width >= 32.0f && mr.Height >= 24.0f) {
                float iconSz = std::clamp(36.0f * scaleFactor, 16.0f, 40.0f * g_ov.scale);
                float pad = std::max(2.0f, 4.5f * scaleFactor);
                float bSz = iconSz + pad * 2.0f;
                float bx = mr.X + (mr.Width - bSz) * 0.5f;
                float by = mr.Y + mr.Height - bSz * 0.52f;
                Gdiplus::GraphicsPath bp;
                AddRoundedRectPath(bp, Gdiplus::RectF(bx, by, bSz, bSz),
                                   std::max(4.0f, 10.0f * scaleFactor));
                Gdiplus::SolidBrush bb(Gdiplus::Color(255, 48, 48, 52));
                g.FillPath(&bb, &bp);
                HDC hdc = g.GetHDC();
                DrawIconEx(hdc, static_cast<int>(bx + pad), static_cast<int>(by + pad), w.icon,
                           static_cast<int>(iconSz), static_cast<int>(iconSz), 0, nullptr,
                           DI_NORMAL);
                g.ReleaseHDC(hdc);
            } else {
                float ic = std::min(std::min(mr.Width, mr.Height) * 0.52f, 34.0f * scaleFactor);
                if (ic >= 8.0f) {
                    HDC hdc = g.GetHDC();
                    DrawIconEx(hdc, static_cast<int>(mr.X + (mr.Width - ic) * 0.5f),
                               static_cast<int>(mr.Y + (mr.Height - ic) * 0.5f), w.icon,
                               static_cast<int>(ic), static_cast<int>(ic), 0, nullptr, DI_NORMAL);
                    g.ReleaseHDC(hdc);
                }
            }
        }
    }
}

void BuildDesktopCachedBitmaps() {
    EnsureBaseCardBitmaps();
    float s = g_ov.scale;
    int cw = g_ov.baseCardW;
    int ch = g_ov.baseCardH;
    int pw = g_ov.basePeekW;
    int ph = g_ov.basePeekH;
    int sw = g_ov.baseStripW;
    int sh = g_ov.baseStripH;

    for (auto& d : g_ov.desktops) {
        // Pre-render bright active mock card for zero-stutter 60fps mock->live crossfade.
        if (d.activeMockBmp.Create(cw, ch) && g_ov.baseCardBmp.dc) {
            BitBlt(d.activeMockBmp.dc, 0, 0, cw, ch, g_ov.baseCardBmp.dc, 0, 0, SRCCOPY);
            if (!d.windowIndices.empty()) {
                Gdiplus::Graphics g(d.activeMockBmp.dc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                DrawMiniWindowsOnto(g, d,
                                    Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(cw),
                                                   static_cast<float>(ch)),
                                    s, true);
            }
        }

        // Clone base peek card (0.90x GNOME vertical size) via instant BitBlt.
        if (d.peekBmp.Create(pw, ph) && g_ov.basePeekBmp.dc) {
            BitBlt(d.peekBmp.dc, 0, 0, pw, ph, g_ov.basePeekBmp.dc, 0, 0, SRCCOPY);
            if (!d.windowIndices.empty()) {
                Gdiplus::Graphics g(d.peekBmp.dc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                DrawMiniWindowsOnto(g, d,
                                    Gdiplus::RectF(0.0f, 0.0f, static_cast<float>(pw),
                                                   static_cast<float>(ph)),
                                    0.90f * s, true);
            }
        }

        // Clone base strip thumbnail via instant BitBlt (<0.02ms!), then draw exact slot mini-cards.
        if (d.stripBmp.Create(sw, sh) && g_ov.baseStripBmp.dc) {
            BitBlt(d.stripBmp.dc, 0, 0, sw, sh, g_ov.baseStripBmp.dc, 0, 0, SRCCOPY);
            if (!d.windowIndices.empty()) {
                Gdiplus::Graphics g(d.stripBmp.dc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
                float stripScale = (g_ov.cardW > 1.0f) ? (static_cast<float>(sw) / g_ov.cardW) : 0.1f;
                DrawMiniWindowsOnto(g, d,
                                    Gdiplus::RectF(0.5f, 0.5f, static_cast<float>(sw) - 1.0f,
                                                   static_cast<float>(sh) - 1.0f),
                                    stripScale * 2.0f, false);
            }
        }
    }
}

RECT GetBestWindowRect(HWND hwnd, bool* outMinimized = nullptr) {
    bool iconic = IsIconic(hwnd) != FALSE;
    if (outMinimized) {
        *outMinimized = iconic;
    }
    if (iconic) {
        WINDOWPLACEMENT wp{};
        wp.length = sizeof(wp);
        if (GetWindowPlacement(hwnd, &wp)) {
            if (wp.showCmd == SW_SHOWMAXIMIZED || (wp.flags & WPF_RESTORETOMAXIMIZED)) {
                HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                if (GetMonitorInfoW(mon, &mi)) {
                    return mi.rcWork;
                }
            }
            HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(mon, &mi)) {
                int ox = mi.rcWork.left - mi.rcMonitor.left;
                int oy = mi.rcWork.top - mi.rcMonitor.top;
                RECT rc = wp.rcNormalPosition;
                OffsetRect(&rc, ox, oy);
                if (rc.right - rc.left >= 120 && rc.bottom - rc.top >= 80) {
                    return rc;
                }
            }
            return wp.rcNormalPosition;
        }
    }
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    return rc;
}

bool IsOverviewAppWindow(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd)) {
        return false;
    }
    if (hwnd == g_hwnd || hwnd == g_ov.backdropHwnd || hwnd == g_ov.chromeHwnd) {
        return false;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) {
        return false;
    }
    // Skip floating helper toolbars (e.g. Snipping Tool "Recording toolbar")
    if ((exStyle & WS_EX_NOACTIVATE) && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }
    if (!(exStyle & WS_EX_APPWINDOW) && GetWindow(hwnd, GW_OWNER) != nullptr) {
        return false;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        if (cloaked & 1) {
            return false;
        }
    }
    WCHAR cls[64]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
            _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            _wcsicmp(cls, L"Progman") == 0 ||
            _wcsicmp(cls, L"WorkerW") == 0 ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
            _wcsicmp(cls, L"XamlExplorerHostIslandWindow") == 0 ||
            _wcsicmp(cls, L"MultitaskingViewFrame") == 0 ||
            _wcsicmp(cls, kDockClassName) == 0 ||
            _wcsicmp(cls, kMenuClassName) == 0 ||
            _wcsicmp(cls, kOverviewBackdropClass) == 0 ||
            _wcsicmp(cls, kOverviewChromeClass) == 0) {
            return false;
        }
    }
    WCHAR title[128]{};
    int tlen = InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    if (tlen <= 0) {
        return false;
    }
    // Skip Snipping Tool's floating recording pill/bar.
    if (_wcsicmp(title, L"Recording toolbar") == 0) {
        return false;
    }
    RECT rc = GetBestWindowRect(hwnd);
    if ((rc.right - rc.left) < 60 || (rc.bottom - rc.top) < 40) {
        return false;
    }
    return true;
}

void ComputeMetricsAndSlots() {
    float s = g_ov.scale;
    float w = static_cast<float>(g_ov.width);
    float h = static_cast<float>(g_ov.height);
    float aspect = (h > 1.0f) ? (w / h) : (16.0f / 9.0f);

    // 1. Top workspace thumbnail strip (exact integer pixel rects so highlight is symmetrical!)
    g_ov.stripTop = g_ov.topBarOffsetPx + std::max(18, static_cast<int>(std::lround(22.0f * s)));
    float stripH = std::clamp(h * 0.084f, 52.0f * s, 74.0f * s);
    float thumbW = stripH * aspect;
    float stripGap = 16.0f * s;
    int deskCount = std::max(1, static_cast<int>(g_ov.desktops.size()));
    float totalStripW = deskCount * thumbW + (deskCount - 1) * stripGap;
    float maxStripW = w - 64.0f * s;
    if (totalStripW > maxStripW && deskCount > 0) {
        float fit = maxStripW / totalStripW;
        thumbW *= fit;
        stripH *= fit;
        stripGap *= fit;
    }
    g_ov.stripThumbW = std::max(32, static_cast<int>(std::lround(thumbW)));
    g_ov.stripThumbH = std::max(20, static_cast<int>(std::lround(stripH)));
    g_ov.stripGap = std::max(8, static_cast<int>(std::lround(stripGap)));

    int exactTotalW =
        deskCount * g_ov.stripThumbW + (deskCount - 1) * g_ov.stripGap;
    int stripStartX = (g_ov.width - exactTotalW) / 2;
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        int tx = stripStartX + i * (g_ov.stripThumbW + g_ov.stripGap);
        g_ov.desktops[static_cast<size_t>(i)].stripRectPx = {
            tx, g_ov.stripTop, tx + g_ov.stripThumbW, g_ov.stripTop + g_ov.stripThumbH};
    }

    // 2. Central card strictly between strip highlight bottom and resting dock top
    float cardAreaTop = static_cast<float>(g_ov.stripTop + g_ov.stripThumbH) + 24.0f * s;
    float cardAreaBottom = h - static_cast<float>(g_ov.dockReservePx);
    float availH = std::max(180.0f * s, cardAreaBottom - cardAreaTop);
    float sidePeek = std::clamp(w * 0.055f, 48.0f * s, 96.0f * s);
    g_ov.cardGap = 32.0f * s;
    float maxCardW = std::max(300.0f * s, w - (sidePeek + g_ov.cardGap) * 2.0f);
    float cardH = availH;
    float cardW = cardH * aspect;
    if (cardW > maxCardW) {
        cardW = maxCardW;
        cardH = cardW / aspect;
    }
    g_ov.cardW = std::round(cardW);
    g_ov.cardH = std::round(cardH);
    g_ov.cardY = std::round(cardAreaTop + (availH - g_ov.cardH) * 0.5f);

    // 3. Arrange EVERY desktop's windows in the exact same GNOME grid so peeking
    // cards, top strip thumbnails, and live DWM previews match 1:1 with zero jump!
    float centeredCardX = (w - g_ov.cardW) * 0.5f;
    for (size_t di = 0; di < g_ov.desktops.size(); di++) {
        const auto& deskIds = g_ov.desktops[di].windowIndices;
        int n = static_cast<int>(deskIds.size());
        if (n <= 0) {
            continue;
        }
        float padX = std::clamp(g_ov.cardW * 0.045f, 20.0f * s, 44.0f * s);
        float padTop = std::clamp(g_ov.cardH * 0.055f, 20.0f * s, 44.0f * s);
        float padBot = std::clamp(g_ov.cardH * 0.078f, 30.0f * s, 56.0f * s);
        float gap = std::clamp(22.0f * s, 14.0f * s, 28.0f * s);
        float innerW = std::max(100.0f, g_ov.cardW - padX * 2.0f);
        float innerH = std::max(100.0f, g_ov.cardH - padTop - padBot);

        int cols = 1;
        int rows = 1;
        if (n == 1) {
            cols = 1;
            rows = 1;
        } else if (n == 2) {
            cols = 2;
            rows = 1;
        } else if (n == 3) {
            cols = 3;
            rows = 1;
        } else if (n == 4) {
            cols = 2;
            rows = 2;
        } else if (n <= 6) {
            cols = 3;
            rows = 2;
        } else {
            cols = static_cast<int>(
                std::ceil(std::sqrt(static_cast<double>(n) * innerW / innerH)));
            cols = std::max(2, cols);
            rows = (n + cols - 1) / cols;
        }

        float cellW = (innerW - (cols - 1) * gap) / cols;
        float cellH = (innerH - (rows - 1) * gap) / rows;
        float maxSingleW = (n == 1) ? innerW * 0.80f : cellW;
        float maxSingleH = (n == 1) ? innerH * 0.84f : cellH;
        float badgePad = 14.0f * s;

        for (int k = 0; k < n; k++) {
            int r = k / cols;
            int c = k % cols;
            int colsInRow = (r == rows - 1) ? (n - r * cols) : cols;
            float rowW = colsInRow * cellW + (colsInRow - 1) * gap;
            float rowX = centeredCardX + padX + (innerW - rowW) * 0.5f;
            float totalGridH = rows * cellH + (rows - 1) * gap;
            float gridY = g_ov.cardY + padTop + (innerH - totalGridH) * 0.5f;

            float boxX = rowX + c * (cellW + gap);
            float boxY = gridY + r * (cellH + gap);

            auto& win = g_ov.windows[static_cast<size_t>(deskIds[static_cast<size_t>(k)])];
            float origW = static_cast<float>(
                std::max<LONG>(1, win.origScreenRect.right - win.origScreenRect.left));
            float origH = static_cast<float>(
                std::max<LONG>(1, win.origScreenRect.bottom - win.origScreenRect.top));
            if (win.thumbHasSize && win.thumbSrcSize.cx > 0 && win.thumbSrcSize.cy > 0) {
                origW = static_cast<float>(win.thumbSrcSize.cx);
                origH = static_cast<float>(win.thumbSrcSize.cy);
            }
            float availCellH = std::max(40.0f, maxSingleH - badgePad);
            float fitScale = std::min(maxSingleW / origW, availCellH / origH);
            fitScale = std::min(fitScale, 1.0f);
            float dstW = std::max(84.0f * s, origW * fitScale);
            float dstH = std::max(58.0f * s, origH * fitScale);
            float dstX = boxX + (cellW - dstW) * 0.5f;
            float dstY = boxY + (cellH - dstH - badgePad * 0.35f) * 0.5f;

            win.slotRect = Gdiplus::RectF(dstX, dstY, dstW, dstH);

            if (win.isMinimized) {
                win.startRect = Gdiplus::RectF(dstX + dstW * 0.25f, h - 48.0f * s, dstW * 0.5f,
                                               dstH * 0.5f);
            } else {
                float sx =
                    static_cast<float>(win.origScreenRect.left - g_ov.overlayScreenRect.left);
                float sy =
                    static_cast<float>(win.origScreenRect.top - g_ov.overlayScreenRect.top);
                float sw = static_cast<float>(
                    std::max<LONG>(1, win.origScreenRect.right - win.origScreenRect.left));
                float sh = static_cast<float>(
                    std::max<LONG>(1, win.origScreenRect.bottom - win.origScreenRect.top));
                win.startRect = Gdiplus::RectF(sx, sy, sw, sh);
            }
            win.curRect = win.slotRect;
        }
    }
}

float GetCarouselStride() {
    // 0.5*cardW + 0.5*(0.90*cardW) + gap -> constant gap, zero overlap!
    return g_ov.cardW * 0.95f + g_ov.cardGap;
}

void UpdateCardRectsFromCarousel() {
    float w = static_cast<float>(g_ov.width);
    float stride = GetCarouselStride();
    float centerX = w * 0.5f;
    float centerY = g_ov.cardY + g_ov.cardH * 0.5f;
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        float offset = static_cast<float>(i) - g_ov.carouselPos;
        float dist = std::min(1.0f, std::fabs(offset));
        float sc = 1.0f - 0.10f * dist;  // Active = 1.00, neighbor peeking = 0.90 (GNOME look!)
        float cw = g_ov.cardW * sc;
        float ch = g_ov.cardH * sc;
        float cx = centerX + offset * stride;
        g_ov.desktops[static_cast<size_t>(i)].cardRect =
            Gdiplus::RectF(cx - cw * 0.5f, centerY - ch * 0.5f, cw, ch);
    }
}

void RegisterActiveThumbnails() {
    ClearThumbnails();
    if (!g_ov.backdropHwnd || g_ov.activeDesktopIdx < 0 ||
        g_ov.activeDesktopIdx >= static_cast<int>(g_ov.desktops.size())) {
        return;
    }
    const auto& winIds = g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)].windowIndices;
    for (int idx : winIds) {
        auto& w = g_ov.windows[static_cast<size_t>(idx)];
        w.thumbSrcSize = {};
        if (!IsWindow(w.hwnd)) {
            continue;
        }
        HTHUMBNAIL ht = nullptr;
        if (SUCCEEDED(DwmRegisterThumbnail(g_ov.backdropHwnd, w.hwnd, &ht)) && ht) {
            w.thumb = ht;
            SIZE srcSz{};
            if (SUCCEEDED(DwmQueryThumbnailSourceSize(ht, &srcSz)) && srcSz.cx > 0 &&
                srcSz.cy > 0) {
                w.thumbSrcSize = srcSz;
                w.thumbHasSize = true;
            }
        }
    }
}

void RefreshSnapshot(bool syncCarouselToActive = true) {
    ClearData();
    TopBar::RefreshVirtualDesktopInfoOnWorkerThread();

    if (TopBar::g_pVdmi) {
        TopBar::IWin11VirtualDesktop* cur = nullptr;
        GUID curId{};
        bool gotCur = SUCCEEDED(TopBar::g_pVdmi->GetCurrentDesktop(&cur)) && cur &&
                      SUCCEEDED(cur->GetId(&curId));
        if (cur) {
            cur->Release();
        }
        IObjectArray* arr = nullptr;
        if (SUCCEEDED(TopBar::g_pVdmi->GetDesktops(&arr)) && arr) {
            UINT n = 0;
            arr->GetCount(&n);
            for (UINT i = 0; i < n; i++) {
                TopBar::IWin11VirtualDesktop* d = nullptr;
                HRESULT hrAt = arr->GetAt(i, TopBar::kIidVD, reinterpret_cast<void**>(&d));
                if (FAILED(hrAt) || !d) {
                    IUnknown* unk = nullptr;
                    if (SUCCEEDED(arr->GetAt(i, __uuidof(IUnknown),
                                             reinterpret_cast<void**>(&unk))) &&
                        unk) {
                        unk->QueryInterface(TopBar::kIidVD, reinterpret_cast<void**>(&d));
                        unk->Release();
                    }
                }
                if (d) {
                    GUID id{};
                    if (SUCCEEDED(d->GetId(&id))) {
                        OvDesktop od;
                        od.id = id;
                        if (gotCur && IsEqualGUID(id, curId)) {
                            g_ov.activeDesktopIdx = static_cast<int>(g_ov.desktops.size());
                        }
                        g_ov.desktops.push_back(std::move(od));
                    }
                    d->Release();
                }
            }
            arr->Release();
        }
    }

    if (g_ov.desktops.empty()) {
        constexpr wchar_t kVdKey[] =
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VirtualDesktops";
        DWORD idsSize = 0;
        if (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"VirtualDesktopIDs", RRF_RT_REG_BINARY,
                         nullptr, nullptr, &idsSize) == ERROR_SUCCESS &&
            idsSize >= 16) {
            std::vector<BYTE> buf(idsSize);
            if (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"VirtualDesktopIDs", RRF_RT_REG_BINARY,
                             nullptr, buf.data(), &idsSize) == ERROR_SUCCESS) {
                int cnt = static_cast<int>(idsSize / 16);
                GUID cur{};
                DWORD curCb = sizeof(cur);
                bool gotCur =
                    (RegGetValueW(HKEY_CURRENT_USER, kVdKey, L"CurrentVirtualDesktop",
                                  RRF_RT_REG_BINARY, nullptr, &cur, &curCb) == ERROR_SUCCESS &&
                     curCb == sizeof(cur));
                for (int i = 0; i < cnt; i++) {
                    OvDesktop od;
                    memcpy(&od.id, buf.data() + static_cast<size_t>(i) * 16, 16);
                    if (gotCur && IsEqualGUID(od.id, cur)) {
                        g_ov.activeDesktopIdx = i;
                    }
                    g_ov.desktops.push_back(std::move(od));
                }
            }
        }
    }

    if (g_ov.desktops.empty()) {
        g_ov.desktops.push_back(OvDesktop{});
        g_ov.activeDesktopIdx = 0;
    }
    g_ov.activeDesktopIdx =
        std::clamp(g_ov.activeDesktopIdx, 0, static_cast<int>(g_ov.desktops.size()) - 1);

    if (syncCarouselToActive) {
        g_ov.carouselPos = static_cast<float>(g_ov.activeDesktopIdx);
        g_ov.carouselTargetPos = g_ov.carouselPos;
        g_ov.carouselAnimating = false;
    }

    struct EnumCtx {
        std::vector<HWND> hwnds;
    } ctx;
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            if (IsOverviewAppWindow(hwnd)) {
                reinterpret_cast<EnumCtx*>(lp)->hwnds.push_back(hwnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    for (HWND w : ctx.hwnds) {
        int deskIdx = g_ov.activeDesktopIdx;
        GUID deskId{};
        if (TopBar::g_pPublicVdm &&
            SUCCEEDED(TopBar::g_pPublicVdm->GetWindowDesktopId(w, &deskId))) {
            bool found = false;
            for (size_t i = 0; i < g_ov.desktops.size(); i++) {
                if (IsEqualGUID(g_ov.desktops[i].id, deskId)) {
                    deskIdx = static_cast<int>(i);
                    found = true;
                    break;
                }
            }
            if (!found) {
                continue;
            }
        }

        bool isMin = false;
        RECT rc = GetBestWindowRect(w, &isMin);
        WCHAR titleBuf[256]{};
        InternalGetWindowText(w, titleBuf, ARRAYSIZE(titleBuf));
        std::wstring exePath = GetWindowProcessPath(w);
        HICON hIcon = ExtractWindowIcon(w, exePath);

        OvWindow ow;
        ow.hwnd = w;
        ow.title = titleBuf;
        ow.icon = hIcon;
        ow.badgeBmp = BuildIconBadgeBitmap(hIcon, g_ov.scale);
        ow.isMinimized = isMin;
        ow.desktopId = g_ov.desktops[static_cast<size_t>(deskIdx)].id;
        ow.desktopIdx = deskIdx;
        ow.origScreenRect = rc;

        int winIdx = static_cast<int>(g_ov.windows.size());
        g_ov.windows.push_back(std::move(ow));
        g_ov.desktops[static_cast<size_t>(deskIdx)].windowIndices.push_back(winIdx);
    }

    // Register DWM thumbnails FIRST so ComputeMetricsAndSlots uses exact live texture aspect ratio!
    RegisterActiveThumbnails();
    ComputeMetricsAndSlots();
    UpdateCardRectsFromCarousel();
    BuildDesktopCachedBitmaps();

    g_ov.needBackdropPaint = true;
    g_ov.needChromePaint = true;
    g_ov.needThumbUpdate = true;
    g_ov.chromeCleared = false;
}

void UpdateThumbnailPositions() {
    float p = g_ov.openProgress;
    float s = g_ov.scale;
    float closeSize = 24.0f * s;
    float stride = GetCarouselStride();
    float slideDx = (static_cast<float>(g_ov.activeDesktopIdx) - g_ov.carouselPos) * stride;

    if (g_ov.activeDesktopIdx < 0 ||
        g_ov.activeDesktopIdx >= static_cast<int>(g_ov.desktops.size())) {
        return;
    }
    HWND focusTarget =
        g_ov.closing ? (g_ov.pendingActivateHwnd ? g_ov.pendingActivateHwnd : g_ov.prevForegroundHwnd)
                     : nullptr;
    const auto& activeIds = g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)].windowIndices;
    for (int idx : activeIds) {
        auto& w = g_ov.windows[static_cast<size_t>(idx)];
        Gdiplus::RectF r = w.slotRect;

        if (g_ov.dragging && idx == g_ov.dragWinIdx) {
            r = Gdiplus::RectF(static_cast<float>(g_ov.cursorPt.x) - g_ov.dragW * 0.5f,
                               static_cast<float>(g_ov.cursorPt.y) - g_ov.dragH * 0.5f,
                               g_ov.dragW, g_ov.dragH);
        } else if (g_ov.reflowMode) {
            // Smooth slot-to-slot glide after closing/moving a window.
            r = LerpRect(w.startRect, w.slotRect, p);
        } else if (g_ov.closing && focusTarget && w.hwnd == focusTarget && !w.isMinimized) {
            // Only the target window zooms cleanly back to its real screen rect!
            r = LerpRect(w.startRect, w.slotRect, p);
        } else if (g_ov.closing) {
            // All other windows gently scale slightly down in place (never huge/overlapping!).
            float sc = 0.90f + 0.10f * p;
            float nw = w.slotRect.Width * sc;
            float nh = w.slotRect.Height * sc;
            r = Gdiplus::RectF(w.slotRect.X + (w.slotRect.Width - nw) * 0.5f,
                               w.slotRect.Y + (w.slotRect.Height - nh) * 0.5f, nw, nh);
        } else {
            // Opening zoom: crisp card-contained glide from 1.07x slot scale into slotRect
            // (zero absurdly huge overlapping windows spilling off the rounded card!).
            float sc = 1.07f - 0.07f * p;
            float nw = w.slotRect.Width * sc;
            float nh = w.slotRect.Height * sc;
            float pullX = ((w.startRect.X + w.startRect.Width * 0.5f) -
                           (w.slotRect.X + w.slotRect.Width * 0.5f)) *
                          0.08f * (1.0f - p);
            float pullY = ((w.startRect.Y + w.startRect.Height * 0.5f) -
                           (w.slotRect.Y + w.slotRect.Height * 0.5f)) *
                          0.08f * (1.0f - p);
            r = Gdiplus::RectF(w.slotRect.X + (w.slotRect.Width - nw) * 0.5f + pullX,
                               w.slotRect.Y + (w.slotRect.Height - nh) * 0.5f + pullY, nw, nh);
        }
        r.X += slideDx;
        w.curRect = r;
        w.closeBtnRect = Gdiplus::RectF(r.X + r.Width - closeSize * 0.65f,
                                        r.Y - closeSize * 0.35f, closeSize, closeSize);

        if (w.thumb) {
            BYTE opacity = 255;
            if (g_ov.dragging && idx == g_ov.dragWinIdx) {
                opacity = 220;
            } else if (g_ov.carouselAnimating) {
                opacity = 0;
            } else if (g_ov.thumbFadingIn) {
                opacity = static_cast<BYTE>(
                    std::clamp(static_cast<int>(g_ov.thumbFadeIn * 255.0f), 0, 255));
            } else if (g_ov.closing) {
                opacity = (focusTarget && w.hwnd == focusTarget)
                              ? 255
                              : static_cast<BYTE>(std::clamp(static_cast<int>(p * 255.0f), 0, 255));
            } else if (g_ov.reflowMode) {
                opacity = 255;
            } else {
                opacity = static_cast<BYTE>(
                    std::clamp(static_cast<int>((0.25f + 0.75f * p) * 255.0f), 0, 255));
            }

            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_OPACITY | DWM_TNP_VISIBLE |
                            DWM_TNP_SOURCECLIENTAREAONLY;
            props.fVisible = (opacity > 0 && w.thumbHasSize) ? TRUE : FALSE;
            props.fSourceClientAreaOnly = FALSE;
            props.opacity = opacity;
            props.rcDestination.left = static_cast<LONG>(std::lround(r.X));
            props.rcDestination.top = static_cast<LONG>(std::lround(r.Y));
            props.rcDestination.right = static_cast<LONG>(std::lround(r.X + r.Width));
            props.rcDestination.bottom = static_cast<LONG>(std::lround(r.Y + r.Height));
            DwmUpdateThumbnailProperties(w.thumb, &props);
        }
    }
}

void DrawD2DRoundedCardWithMocks(ID2D1HwndRenderTarget* rt, ID2D1SolidColorBrush* br,
                                 const OvDesktop& d, const D2D1_RECT_F& cr, float radius,
                                 float dimAlpha, bool drawBadgeBacking, float scaleFactor) {
    D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(cr, radius, radius);
    float cw = cr.right - cr.left;
    float ch = cr.bottom - cr.top;
    if (g_ov.d2dWallBrush && g_ov.d2dFullWallBmp) {
        D2D1_SIZE_F bmpSz = g_ov.d2dFullWallBmp->GetSize();
        g_ov.d2dWallBrush->SetTransform(
            D2D1::Matrix3x2F::Scale(cw / std::max(1.0f, bmpSz.width),
                                    ch / std::max(1.0f, bmpSz.height)) *
            D2D1::Matrix3x2F::Translation(cr.left, cr.top));
        rt->FillRoundedRectangle(rr, g_ov.d2dWallBrush);
    }
    if (dimAlpha > 0.001f) {
        br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, dimAlpha));
        rt->FillRoundedRectangle(rr, br);
    }

    float baseCardX = (static_cast<float>(g_ov.width) - g_ov.cardW) * 0.5f;
    float baseCardY = g_ov.cardY;
    float sx = (g_ov.cardW > 1.0f) ? (cw / g_ov.cardW) : 1.0f;
    float sy = (g_ov.cardH > 1.0f) ? (ch / g_ov.cardH) : 1.0f;

    for (int idx : d.windowIndices) {
        const auto& w = g_ov.windows[static_cast<size_t>(idx)];
        float rx = cr.left + (w.slotRect.X - baseCardX) * sx;
        float ry = cr.top + (w.slotRect.Y - baseCardY) * sy;
        float rw = w.slotRect.Width * sx;
        float rh = w.slotRect.Height * sy;
        float mrRad = std::max(2.0f, 8.0f * scaleFactor);
        D2D1_ROUNDED_RECT mr = D2D1::RoundedRect(D2D1::RectF(rx, ry, rx + rw, ry + rh), mrRad, mrRad);
        br->SetColor(D2D1::ColorF(42.0f / 255.0f, 42.0f / 255.0f, 46.0f / 255.0f, 1.0f));
        rt->FillRoundedRectangle(mr, br);

        if (w.d2dIconBmp) {
            if (drawBadgeBacking && rw >= 32.0f && rh >= 24.0f) {
                float iconSz = std::clamp(36.0f * scaleFactor, 16.0f, 40.0f * g_ov.scale);
                float pad = std::max(2.0f, 4.5f * scaleFactor);
                float bSz = iconSz + pad * 2.0f;
                float bx = rx + (rw - bSz) * 0.5f;
                float by = ry + rh - bSz * 0.52f;
                float brRad = std::max(4.0f, 10.0f * scaleFactor);
                br->SetColor(D2D1::ColorF(48.0f / 255.0f, 48.0f / 255.0f, 52.0f / 255.0f, 1.0f));
                rt->FillRoundedRectangle(
                    D2D1::RoundedRect(D2D1::RectF(bx, by, bx + bSz, by + bSz), brRad, brRad), br);
                rt->DrawBitmap(w.d2dIconBmp,
                               D2D1::RectF(bx + pad, by + pad, bx + pad + iconSz, by + pad + iconSz),
                               1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            } else {
                // Crisp, legible icon inside top strip mockup so every open app is identifiable!
                float ic = std::clamp(std::min(rw, rh) * 0.65f, 12.0f * g_ov.scale,
                                      26.0f * g_ov.scale);
                ic = std::min(ic, std::min(rw, rh) * 0.90f);
                if (ic >= 8.0f) {
                    float ix = rx + (rw - ic) * 0.5f;
                    float iy = ry + (rh - ic) * 0.5f;
                    rt->DrawBitmap(w.d2dIconBmp, D2D1::RectF(ix, iy, ix + ic, iy + ic), 1.0f,
                                   D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                }
            }
        }
    }
}

void PaintBackdropFast(HDC hdc) {
    if (g_ov.width <= 0 || g_ov.height <= 0 || !g_ov.backdropBuf.dc) {
        return;
    }

    UpdateCardRectsFromCarousel();
    if (EnsureD2DRenderTarget()) {
        EnsureD2DBitmapsUploaded();
        ID2D1HwndRenderTarget* rt = g_ov.d2dRT;
        ID2D1SolidColorBrush* br = g_ov.d2dBrush;
        float s = g_ov.scale;
        float p = g_ov.openProgress;
        bool deskMorph = (g_ov.openAnimating && !g_ov.reflowMode && p < 0.999f);
        float stripSlideY = deskMorph ? -(1.0f - p) * static_cast<float>(g_ov.stripTop +
                                                                         g_ov.stripThumbH + 14)
                                      : 0.0f;
        float sideSlide = deskMorph ? (1.0f - p) * (g_ov.basePeekW * 0.35f + 48.0f * s) : 0.0f;

        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(34.0f / 255.0f, 34.0f / 255.0f, 36.0f / 255.0f, 1.0f));

        // Blur my Shell overview background:
        // Draw the top bar strip at full alpha=1.0 so Shell_TrayWnd NEVER shows a #222224
        // dark-gray flash behind it at p=0 on open or close!
        bool blurMode = g_blurOverviewAtomic.load(std::memory_order_relaxed);
        if (blurMode && g_ov.d2dBlurredWallBmp) {
            float bgAlpha = deskMorph ? p : 1.0f;
            float fullW = static_cast<float>(g_ov.width);
            float fullH = static_cast<float>(g_ov.height);
            float topH = static_cast<float>(std::max(0, g_ov.topBarOffsetPx));
            rt->DrawBitmap(g_ov.d2dBlurredWallBmp,
                           D2D1::RectF(0.0f, 0.0f, fullW, fullH),
                           bgAlpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            br->SetColor(D2D1::ColorF(0.05f, 0.05f, 0.07f, 0.34f * bgAlpha));
            rt->FillRectangle(D2D1::RectF(0.0f, 0.0f, fullW, fullH), br);
            if (deskMorph && topH > 0.0f) {
                D2D1_SIZE_F bwSz = g_ov.d2dBlurredWallBmp->GetSize();
                float srcTopH = (topH / std::max(1.0f, fullH)) * bwSz.height;
                rt->DrawBitmap(g_ov.d2dBlurredWallBmp,
                               D2D1::RectF(0.0f, 0.0f, fullW, topH),
                               1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,
                               D2D1::RectF(0.0f, 0.0f, bwSz.width, srcTopH));
                br->SetColor(D2D1::ColorF(0.05f, 0.05f, 0.07f, 0.34f));
                rt->FillRectangle(D2D1::RectF(0.0f, 0.0f, fullW, topH), br);
            }
        }

        // 1. Peeking neighbor cards (pure GPU vector rounded rects — ZERO square corners!)
        for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
            if (i == g_ov.activeDesktopIdx && !g_ov.carouselAnimating) {
                continue;
            }
            const auto& d = g_ov.desktops[static_cast<size_t>(i)];
            float slideX = (i < g_ov.activeDesktopIdx) ? -sideSlide : sideSlide;
            D2D1_RECT_F dr = D2D1::RectF(d.cardRect.X + slideX, d.cardRect.Y,
                                         d.cardRect.X + slideX + d.cardRect.Width,
                                         d.cardRect.Y + d.cardRect.Height);
            if (dr.right < 0.0f || dr.left > static_cast<float>(g_ov.width)) {
                continue;
            }
            DrawD2DRoundedCardWithMocks(rt, br, d, dr, 20.0f * s, 68.0f / 255.0f, true, 0.90f * s);
        }

        // 2. Active desktop card: hardware anti-aliased rounded-rect wallpaper shrink/expand!
        if (!g_ov.carouselAnimating && g_ov.activeDesktopIdx >= 0 &&
            g_ov.activeDesktopIdx < static_cast<int>(g_ov.desktops.size())) {
            const auto& d = g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)];
            if (deskMorph && g_ov.d2dWallBrush && g_ov.d2dFullWallBmp) {
                Gdiplus::RectF fullRc(0.0f, static_cast<float>(g_ov.topBarOffsetPx),
                                      static_cast<float>(g_ov.width),
                                      static_cast<float>(g_ov.height - g_ov.topBarOffsetPx));
                Gdiplus::RectF animRc = LerpRect(fullRc, d.cardRect, p);
                float rad = 22.0f * s * p;
                D2D1_SIZE_F bmpSz = g_ov.d2dFullWallBmp->GetSize();
                g_ov.d2dWallBrush->SetTransform(
                    D2D1::Matrix3x2F::Scale(animRc.Width / std::max(1.0f, bmpSz.width),
                                            animRc.Height / std::max(1.0f, bmpSz.height)) *
                    D2D1::Matrix3x2F::Translation(animRc.X, animRc.Y));
                D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(
                    D2D1::RectF(animRc.X, animRc.Y, animRc.X + animRc.Width,
                                animRc.Y + animRc.Height),
                    rad, rad);
                rt->FillRoundedRectangle(rr, g_ov.d2dWallBrush);
                br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, (18.0f / 255.0f) * p));
                rt->FillRoundedRectangle(rr, br);
            } else if (g_ov.thumbFadingIn) {
                D2D1_RECT_F dr = D2D1::RectF(d.cardRect.X, d.cardRect.Y,
                                             d.cardRect.X + d.cardRect.Width,
                                             d.cardRect.Y + d.cardRect.Height);
                DrawD2DRoundedCardWithMocks(rt, br, d, dr, 22.0f * s, 18.0f / 255.0f, true, s);
            } else if (g_ov.d2dWallBrush && g_ov.d2dFullWallBmp) {
                float rad = 22.0f * s;
                D2D1_SIZE_F bmpSz = g_ov.d2dFullWallBmp->GetSize();
                g_ov.d2dWallBrush->SetTransform(
                    D2D1::Matrix3x2F::Scale(d.cardRect.Width / std::max(1.0f, bmpSz.width),
                                            d.cardRect.Height / std::max(1.0f, bmpSz.height)) *
                    D2D1::Matrix3x2F::Translation(d.cardRect.X, d.cardRect.Y));
                D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(
                    D2D1::RectF(d.cardRect.X, d.cardRect.Y, d.cardRect.X + d.cardRect.Width,
                                d.cardRect.Y + d.cardRect.Height),
                    rad, rad);
                rt->FillRoundedRectangle(rr, g_ov.d2dWallBrush);
                br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 18.0f / 255.0f));
                rt->FillRoundedRectangle(rr, br);
            }
        }

        // 3. Top workspace strip thumbnails (pure GPU vector rounded rects — ZERO square corners!)
        for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
            const auto& d = g_ov.desktops[static_cast<size_t>(i)];
            D2D1_RECT_F sr = D2D1::RectF(
                static_cast<float>(d.stripRectPx.left),
                static_cast<float>(d.stripRectPx.top) + stripSlideY,
                static_cast<float>(d.stripRectPx.right),
                static_cast<float>(d.stripRectPx.bottom) + stripSlideY);
            float stripScale =
                (g_ov.cardW > 1.0f) ? ((sr.right - sr.left) / g_ov.cardW) : 0.1f;
            DrawD2DRoundedCardWithMocks(rt, br, d, sr, 7.0f * s, 28.0f / 255.0f, false,
                                        stripScale * 2.0f);
        }

        // 4. Hardware anti-aliased highlight rings on strip + peeking card hover / drag target
        int highlightDesk = g_ov.carouselAnimating
                                ? static_cast<int>(std::lround(g_ov.carouselTargetPos))
                                : g_ov.activeDesktopIdx;
        float pad = 3.0f * s;
        float baseRad = 7.0f * s;
        for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
            const auto& d = g_ov.desktops[static_cast<size_t>(i)];
            D2D1_ROUNDED_RECT hr = D2D1::RoundedRect(
                D2D1::RectF(static_cast<float>(d.stripRectPx.left) - pad,
                            static_cast<float>(d.stripRectPx.top) + stripSlideY - pad,
                            static_cast<float>(d.stripRectPx.right) + pad,
                            static_cast<float>(d.stripRectPx.bottom) + stripSlideY + pad),
                baseRad + pad, baseRad + pad);
            if (g_ov.dragging && g_ov.dragTargetDesktop == i) {
                br->SetColor(D2D1::ColorF(53.0f / 255.0f, 132.0f / 255.0f, 228.0f / 255.0f, 1.0f));
                rt->DrawRoundedRectangle(hr, br, 2.5f * s);
                if (i != g_ov.activeDesktopIdx) {
                    D2D1_ROUNDED_RECT pr = D2D1::RoundedRect(
                        D2D1::RectF(d.cardRect.X, d.cardRect.Y, d.cardRect.X + d.cardRect.Width,
                                    d.cardRect.Y + d.cardRect.Height),
                        20.0f * s, 20.0f * s);
                    rt->DrawRoundedRectangle(pr, br, 2.5f * s);
                }
            } else {
                if (i == highlightDesk) {
                    br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.96f));
                    rt->DrawRoundedRectangle(hr, br, 2.0f * s);
                } else if (g_ov.hoverStripIdx == i && !deskMorph) {
                    br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.59f));
                    rt->DrawRoundedRectangle(hr, br, 1.5f * s);
                }
                if (!g_ov.carouselAnimating && !deskMorph && i != g_ov.activeDesktopIdx &&
                    g_ov.hoverPeekIdx == i) {
                    br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.71f));
                    D2D1_ROUNDED_RECT pr = D2D1::RoundedRect(
                        D2D1::RectF(d.cardRect.X, d.cardRect.Y, d.cardRect.X + d.cardRect.Width,
                                    d.cardRect.Y + d.cardRect.Height),
                        20.0f * s, 20.0f * s);
                    rt->DrawRoundedRectangle(pr, br, 2.0f * s);
                }
            }
        }

        HRESULT hr = rt->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            ReleaseD2DRenderTarget();
        }
        g_ov.needBackdropPaint = false;
        (void)hdc;
        return;
    }

    g_ov.backdropBuf.FillSolid(kBackdropColorRef);

    float s = g_ov.scale;
    float p = g_ov.openProgress;
    bool deskMorph = (g_ov.openAnimating && !g_ov.reflowMode && p < 0.999f);
    int stripSlideY = deskMorph ? static_cast<int>(std::lround(
                                      -(1.0f - p) * static_cast<float>(g_ov.stripTop +
                                                                       g_ov.stripThumbH + 14)))
                                : 0;
    float sideSlide = deskMorph ? (1.0f - p) * (g_ov.basePeekW * 0.35f + 48.0f * s) : 0.0f;

    // 1. Blit peeking neighbor cards first (slide smoothly in/out on open/close).
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        if (i == g_ov.activeDesktopIdx && !g_ov.carouselAnimating) {
            continue;
        }
        auto& d = g_ov.desktops[static_cast<size_t>(i)];
        float slideX = (i < g_ov.activeDesktopIdx) ? -sideSlide : sideSlide;
        int dstX = static_cast<int>(std::lround(d.cardRect.X + slideX));
        int dstY = static_cast<int>(std::lround(d.cardRect.Y));
        int dstW = static_cast<int>(std::lround(d.cardRect.Width));
        int dstH = static_cast<int>(std::lround(d.cardRect.Height));
        if (dstX + dstW < 0 || dstX > g_ov.width) {
            continue;
        }
        if (d.peekBmp.dc) {
            if (d.peekBmp.w == dstW && d.peekBmp.h == dstH) {
                BitBlt(g_ov.backdropBuf.dc, dstX, dstY, dstW, dstH, d.peekBmp.dc, 0, 0, SRCCOPY);
            } else {
                SetStretchBltMode(g_ov.backdropBuf.dc, COLORONCOLOR);
                StretchBlt(g_ov.backdropBuf.dc, dstX, dstY, dstW, dstH, d.peekBmp.dc, 0, 0,
                           d.peekBmp.w, d.peekBmp.h, SRCCOPY);
            }
        }
    }

    // 2. Active desktop card: smoothly shrinks from full-screen desktop (radius 0) into the
    //    rounded central card (radius 22*s) on open, and expands back out on close!
    if (!g_ov.carouselAnimating && g_ov.activeDesktopIdx >= 0 &&
        g_ov.activeDesktopIdx < static_cast<int>(g_ov.desktops.size())) {
        auto& d = g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)];
        if (deskMorph && g_ov.fullWallpaperBmp.dc) {
            Gdiplus::RectF fullRc(0.0f, 0.0f, static_cast<float>(g_ov.width),
                                  static_cast<float>(g_ov.height));
            Gdiplus::RectF animRc = LerpRect(fullRc, d.cardRect, p);
            int ax = static_cast<int>(std::lround(animRc.X));
            int ay = static_cast<int>(std::lround(animRc.Y));
            int aw = std::max(1, static_cast<int>(std::lround(animRc.Width)));
            int ah = std::max(1, static_cast<int>(std::lround(animRc.Height)));
            int rad = static_cast<int>(std::lround(22.0f * s * p));
            HRGN rgn = nullptr;
            if (rad > 1) {
                rgn = CreateRoundRectRgn(ax, ay, ax + aw + 1, ay + ah + 1, rad * 2, rad * 2);
                SelectClipRgn(g_ov.backdropBuf.dc, rgn);
            }
            SetStretchBltMode(g_ov.backdropBuf.dc, COLORONCOLOR);
            StretchBlt(g_ov.backdropBuf.dc, ax, ay, aw, ah, g_ov.fullWallpaperBmp.dc, 0, 0,
                       g_ov.fullWallpaperBmp.w, g_ov.fullWallpaperBmp.h, SRCCOPY);
            if (rgn) {
                SelectClipRgn(g_ov.backdropBuf.dc, nullptr);
                DeleteObject(rgn);
            }
        } else {
            int dstX = static_cast<int>(std::lround(d.cardRect.X));
            int dstY = static_cast<int>(std::lround(d.cardRect.Y));
            int dstW = static_cast<int>(std::lround(d.cardRect.Width));
            int dstH = static_cast<int>(std::lround(d.cardRect.Height));
            CachedBitmap& src =
                (g_ov.thumbFadingIn && d.activeMockBmp.dc) ? d.activeMockBmp : g_ov.baseCardBmp;
            if (src.dc) {
                if (src.w == dstW && src.h == dstH) {
                    BitBlt(g_ov.backdropBuf.dc, dstX, dstY, dstW, dstH, src.dc, 0, 0, SRCCOPY);
                } else {
                    SetStretchBltMode(g_ov.backdropBuf.dc, COLORONCOLOR);
                    StretchBlt(g_ov.backdropBuf.dc, dstX, dstY, dstW, dstH, src.dc, 0, 0, src.w,
                               src.h, SRCCOPY);
                }
            }
        }
    }

    // 3. Blit top workspace strip thumbnails (slides smoothly from/to top edge!)
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        auto& d = g_ov.desktops[static_cast<size_t>(i)];
        if (d.stripBmp.dc) {
            BitBlt(g_ov.backdropBuf.dc, d.stripRectPx.left, d.stripRectPx.top + stripSlideY,
                   d.stripBmp.w, d.stripBmp.h, d.stripBmp.dc, 0, 0, SRCCOPY);
        }
    }

    // 4. Symmetrical rounded highlight rings on top strip + peeking card hover / drag target
    {
        Gdiplus::Graphics g(g_ov.backdropBuf.dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        int highlightDesk = g_ov.carouselAnimating
                                ? static_cast<int>(std::lround(g_ov.carouselTargetPos))
                                : g_ov.activeDesktopIdx;
        float pad = 3.0f * s;
        float baseRad = 7.0f * s;
        for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
            const auto& d = g_ov.desktops[static_cast<size_t>(i)];
            Gdiplus::RectF hr(static_cast<float>(d.stripRectPx.left) - pad,
                              static_cast<float>(d.stripRectPx.top + stripSlideY) - pad,
                              static_cast<float>(d.stripRectPx.right - d.stripRectPx.left) +
                                  pad * 2.0f,
                              static_cast<float>(d.stripRectPx.bottom - d.stripRectPx.top) +
                                  pad * 2.0f);
            if (g_ov.dragging && g_ov.dragTargetDesktop == i) {
                Gdiplus::GraphicsPath tp;
                AddRoundedRectPath(tp, hr, baseRad + pad);
                Gdiplus::Pen bluePen(Gdiplus::Color(255, 53, 132, 228), 2.5f * s);
                g.DrawPath(&bluePen, &tp);

                if (i != g_ov.activeDesktopIdx) {
                    Gdiplus::GraphicsPath pp;
                    AddRoundedRectPath(pp, d.cardRect, 20.0f * s);
                    g.DrawPath(&bluePen, &pp);
                }
            } else {
                if (i == highlightDesk) {
                    Gdiplus::GraphicsPath tp;
                    AddRoundedRectPath(tp, hr, baseRad + pad);
                    Gdiplus::Pen whitePen(Gdiplus::Color(245, 255, 255, 255), 2.0f * s);
                    g.DrawPath(&whitePen, &tp);
                } else if (g_ov.hoverStripIdx == i && !deskMorph) {
                    Gdiplus::GraphicsPath tp;
                    AddRoundedRectPath(tp, hr, baseRad + pad);
                    Gdiplus::Pen hovPen(Gdiplus::Color(150, 255, 255, 255), 1.5f * s);
                    g.DrawPath(&hovPen, &tp);
                }

                // Peeking left/right card hover highlight border!
                if (!g_ov.carouselAnimating && !deskMorph && i != g_ov.activeDesktopIdx &&
                    g_ov.hoverPeekIdx == i) {
                    Gdiplus::GraphicsPath pp;
                    AddRoundedRectPath(pp, d.cardRect, 20.0f * s);
                    Gdiplus::Pen peekHov(Gdiplus::Color(180, 255, 255, 255), 2.0f * s);
                    g.DrawPath(&peekHov, &pp);
                }
            }
        }
    }

    BitBlt(hdc, 0, 0, g_ov.width, g_ov.height, g_ov.backdropBuf.dc, 0, 0, SRCCOPY);
    g_ov.needBackdropPaint = false;
}

void FlushEmptyChromeLayer() {
    if (!g_ov.chromeHwnd || !g_ov.chromeBuf.dc || g_ov.chromeCleared) {
        return;
    }
    g_ov.chromeBuf.ClearZero();
    HDC hdcScreen = GetDC(nullptr);
    POINT ptDst{g_ov.overlayScreenRect.left, g_ov.overlayScreenRect.top};
    SIZE szWnd{g_ov.width, g_ov.height};
    POINT ptSrc{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ov.chromeHwnd, hdcScreen, &ptDst, &szWnd, g_ov.chromeBuf.dc, &ptSrc, 0,
                        &bf, ULW_ALPHA);
    ReleaseDC(nullptr, hdcScreen);
    g_ov.chromeCleared = true;
}

void RenderChromeLayerFast() {
    if (!g_ov.chromeHwnd || !g_ov.chromeBuf.dc || g_ov.width <= 0 || g_ov.height <= 0) {
        return;
    }

    float s = g_ov.scale;
    float p = g_ov.openProgress;
    bool drawWindowChrome = !g_ov.carouselAnimating && g_ov.activeDesktopIdx >= 0 &&
                            g_ov.activeDesktopIdx < static_cast<int>(g_ov.desktops.size()) &&
                            p > 0.12f;

    if (!drawWindowChrome) {
        FlushEmptyChromeLayer();
        g_ov.needChromePaint = false;
        return;
    }

    g_ov.chromeBuf.ClearZero();
    g_ov.chromeCleared = false;

    float chromeAlpha = g_ov.thumbFadingIn ? g_ov.thumbFadeIn : p;
    Gdiplus::Graphics g(g_ov.chromeBuf.dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    const auto& activeIds =
        g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)].windowIndices;
    for (int idx : activeIds) {
        const auto& w = g_ov.windows[static_cast<size_t>(idx)];
        const Gdiplus::RectF& r = w.curRect;

        if (!w.thumbHasSize) {
            Gdiplus::GraphicsPath mp;
            AddRoundedRectPath(mp, r, 10.0f * s);
            Gdiplus::SolidBrush mfill(
                Gdiplus::Color(static_cast<BYTE>(255 * chromeAlpha), 42, 42, 46));
            g.FillPath(&mfill, &mp);
            if (!w.title.empty() && r.Height > 70.0f * s) {
                Gdiplus::Font font(L"Segoe UI", 12.0f * s, Gdiplus::FontStyleRegular,
                                   Gdiplus::UnitPixel);
                Gdiplus::StringFormat sf;
                sf.SetAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                Gdiplus::SolidBrush tb(
                    Gdiplus::Color(static_cast<BYTE>(225 * chromeAlpha), 235, 235, 240));
                g.DrawString(w.title.c_str(), -1, &font,
                             Gdiplus::RectF(r.X + 12.0f * s, r.Y + r.Height * 0.5f - 14.0f * s,
                                            std::max(20.0f, r.Width - 24.0f * s), 28.0f * s),
                             &sf, &tb);
            }
        }

        bool isHovered = (!g_ov.dragging && !g_ov.closing && idx == g_ov.hoverWinIdx);
        if (isHovered) {
            Gdiplus::GraphicsPath hp;
            Gdiplus::RectF hr(r.X - 2.5f * s, r.Y - 2.5f * s, r.Width + 5.0f * s,
                              r.Height + 5.0f * s);
            AddRoundedRectPath(hp, hr, 10.0f * s);
            Gdiplus::Pen hpen(Gdiplus::Color(220, 255, 255, 255), 2.0f * s);
            g.DrawPath(&hpen, &hp);
        }

        if (w.badgeBmp && chromeAlpha > 0.10f &&
            !(g_ov.closing && w.hwnd == g_ov.pendingActivateHwnd && p < 0.6f)) {
            int bw = w.badgeBmp->GetWidth();
            int bh = w.badgeBmp->GetHeight();
            int bx = static_cast<int>(std::lround(r.X + (r.Width - bw) * 0.5f));
            int by = static_cast<int>(std::lround(r.Y + r.Height - bh * 0.52f));
            if (chromeAlpha < 0.99f) {
                Gdiplus::ColorMatrix cm = {{
                    {1.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                    {0.0f, 1.0f, 0.0f, 0.0f, 0.0f},
                    {0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
                    {0.0f, 0.0f, 0.0f, chromeAlpha, 0.0f},
                    {0.0f, 0.0f, 0.0f, 0.0f, 1.0f},
                }};
                Gdiplus::ImageAttributes ia;
                ia.SetColorMatrix(&cm);
                g.DrawImage(w.badgeBmp.get(), Gdiplus::Rect(bx, by, bw, bh), 0, 0, bw, bh,
                            Gdiplus::UnitPixel, &ia);
            } else {
                g.DrawImage(w.badgeBmp.get(), bx, by, bw, bh);
            }
        }

        if (isHovered && p >= 0.7f) {
            if (!w.title.empty()) {
                Gdiplus::Font font(L"Segoe UI", 12.0f * s, Gdiplus::FontStyleRegular,
                                   Gdiplus::UnitPixel);
                Gdiplus::StringFormat sf;
                sf.SetAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                Gdiplus::RectF measured;
                g.MeasureString(
                    w.title.c_str(), -1, &font,
                    Gdiplus::RectF(0, 0, std::max(80.0f, r.Width - 16.0f * s), 28.0f * s), &sf,
                    &measured);
                float pillW = std::min(std::max(60.0f * s, measured.Width + 20.0f * s),
                                       std::max(80.0f * s, r.Width));
                float pillH = 24.0f * s;
                float pillX = r.X + (r.Width - pillW) * 0.5f;
                float pillY = r.Y + 10.0f * s;
                Gdiplus::RectF pillR(pillX, pillY, pillW, pillH);
                Gdiplus::GraphicsPath pp;
                AddRoundedRectPath(pp, pillR, pillH * 0.5f);
                Gdiplus::SolidBrush pb(Gdiplus::Color(225, 28, 28, 30));
                g.FillPath(&pb, &pp);
                Gdiplus::SolidBrush tb(Gdiplus::Color(255, 255, 255, 255));
                g.DrawString(w.title.c_str(), -1, &font,
                             Gdiplus::RectF(pillX + 8.0f * s, pillY, pillW - 16.0f * s, pillH),
                             &sf, &tb);
            }

            const Gdiplus::RectF& cb = w.closeBtnRect;
            Gdiplus::SolidBrush cbg(g_ov.hoverCloseBtn ? Gdiplus::Color(255, 224, 27, 36)
                                                       : Gdiplus::Color(240, 56, 56, 60));
            g.FillEllipse(&cbg, cb);
            Gdiplus::Pen cpen(Gdiplus::Color(200, 255, 255, 255), 1.2f * s);
            g.DrawEllipse(&cpen, cb);
            float cx = cb.X + cb.Width * 0.5f;
            float cy = cb.Y + cb.Height * 0.5f;
            float cr = cb.Width * 0.22f;
            Gdiplus::Pen xpen(Gdiplus::Color(255, 255, 255, 255), 1.8f * s);
            g.DrawLine(&xpen, cx - cr, cy - cr, cx + cr, cy + cr);
            g.DrawLine(&xpen, cx + cr, cy - cr, cx - cr, cy + cr);
        }
    }

    HDC hdcScreen = GetDC(nullptr);
    POINT ptDst{g_ov.overlayScreenRect.left, g_ov.overlayScreenRect.top};
    SIZE szWnd{g_ov.width, g_ov.height};
    POINT ptSrc{0, 0};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ov.chromeHwnd, hdcScreen, &ptDst, &szWnd, g_ov.chromeBuf.dc, &ptSrc, 0,
                        &bf, ULW_ALPHA);
    ReleaseDC(nullptr, hdcScreen);
    g_ov.needChromePaint = false;
}

void SyncZOrder() {
    if (!g_ov.visible || g_ov.syncingZOrder) {
        return;
    }
    g_ov.syncingZOrder = true;
    // Always promote strictly bottom -> top using HWND_TOPMOST so NONE of these
    // windows can ever be demoted behind normal app windows!
    if (g_ov.backdropHwnd && IsWindow(g_ov.backdropHwnd)) {
        SetWindowPos(g_ov.backdropHwnd, HWND_TOPMOST, g_ov.overlayScreenRect.left,
                     g_ov.overlayScreenRect.top, g_ov.width, g_ov.height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (g_ov.chromeHwnd && IsWindow(g_ov.chromeHwnd)) {
        SetWindowPos(g_ov.chromeHwnd, HWND_TOPMOST, g_ov.overlayScreenRect.left,
                     g_ov.overlayScreenRect.top, g_ov.width, g_ov.height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (HWND hTray = FindCurrentProcessTaskbarWnd()) {
        SetWindowPos(hTray, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (g_hwnd && IsWindow(g_hwnd)) {
        SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    g_ov.syncingZOrder = false;
}

void StartAnimTimer() {
    SetHighResTimer(true);
    if (g_ov.backdropHwnd) {
        // 8ms polling with timeBeginPeriod(1) hits every 16.6ms vsync cleanly without beat skips.
        SetTimer(g_ov.backdropHwnd, kOverviewAnimTimerId, 8, nullptr);
    }
}

void StopAnimTimer() {
    if (g_ov.backdropHwnd) {
        KillTimer(g_ov.backdropHwnd, kOverviewAnimTimerId);
    }
    SetHighResTimer(false);
}

int HitTestStrip(float x, float y) {
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        if (PtInRectI(g_ov.desktops[static_cast<size_t>(i)].stripRectPx, x, y)) {
            return i;
        }
    }
    return -1;
}

int HitTestPeek(float x, float y) {
    for (int i = 0; i < static_cast<int>(g_ov.desktops.size()); i++) {
        if (i == g_ov.activeDesktopIdx) {
            continue;
        }
        if (PtInRectF(g_ov.desktops[static_cast<size_t>(i)].cardRect, x, y)) {
            return i;
        }
    }
    return -1;
}

int HitTestWindow(float x, float y, bool* outCloseBtn = nullptr) {
    if (outCloseBtn) {
        *outCloseBtn = false;
    }
    if (g_ov.activeDesktopIdx < 0 ||
        g_ov.activeDesktopIdx >= static_cast<int>(g_ov.desktops.size())) {
        return -1;
    }
    const auto& activeIds = g_ov.desktops[static_cast<size_t>(g_ov.activeDesktopIdx)].windowIndices;
    for (int k = static_cast<int>(activeIds.size()) - 1; k >= 0; k--) {
        int idx = activeIds[static_cast<size_t>(k)];
        const auto& w = g_ov.windows[static_cast<size_t>(idx)];
        if (idx == g_ov.hoverWinIdx && PtInRectF(w.closeBtnRect, x, y)) {
            if (outCloseBtn) {
                *outCloseBtn = true;
            }
            return idx;
        }
        if (PtInRectF(w.curRect, x, y)) {
            return idx;
        }
    }
    return -1;
}

void SyncHoverToCursor() {
    if (!g_ov.backdropHwnd || g_ov.carouselAnimating || g_ov.closing || g_ov.dragging) {
        return;
    }
    POINT pt{};
    if (!GetCursorPos(&pt)) {
        return;
    }
    ScreenToClient(g_ov.backdropHwnd, &pt);
    float mx = static_cast<float>(pt.x);
    float my = static_cast<float>(pt.y);
    bool onClose = false;
    int wIdx = HitTestWindow(mx, my, &onClose);
    int sIdx = HitTestStrip(mx, my);
    int pIdx = HitTestPeek(mx, my);
    if (wIdx != g_ov.hoverWinIdx || onClose != g_ov.hoverCloseBtn) {
        g_ov.hoverWinIdx = wIdx;
        g_ov.hoverCloseBtn = onClose;
        g_ov.needChromePaint = true;
    }
    if (sIdx != g_ov.hoverStripIdx || pIdx != g_ov.hoverPeekIdx) {
        g_ov.hoverStripIdx = sIdx;
        g_ov.hoverPeekIdx = pIdx;
        g_ov.needBackdropPaint = true;
    }
}

void SwitchToDesktopIndex(int targetIdx) {
    if (targetIdx < 0 || targetIdx >= static_cast<int>(g_ov.desktops.size())) {
        return;
    }
    if (targetIdx == g_ov.activeDesktopIdx && !g_ov.carouselAnimating) {
        return;
    }
    g_ov.pendingSwitchIdx = targetIdx;
    g_ov.carouselStartPos = g_ov.carouselPos;
    g_ov.carouselTargetPos = static_cast<float>(targetIdx);
    g_ov.carouselAnimStartMs = GetTickCount64();
    g_ov.carouselAnimating = true;
    g_ov.carouselAnimAnchored = false;
    g_ov.thumbFadingIn = false;
    g_ov.hoverWinIdx = -1;
    g_ov.hoverCloseBtn = false;
    g_ov.needBackdropPaint = true;
    g_ov.needThumbUpdate = true;
    UpdateThumbnailPositions();
    FlushEmptyChromeLayer();
    StartAnimTimer();
}

void RefreshWithSmoothReflow() {
    std::vector<std::pair<HWND, Gdiplus::RectF>> prevRects;
    for (const auto& w : g_ov.windows) {
        if (w.desktopIdx == g_ov.activeDesktopIdx) {
            prevRects.emplace_back(w.hwnd, w.curRect);
        }
    }
    RefreshSnapshot(true);
    bool anyMoved = false;
    for (auto& w : g_ov.windows) {
        if (w.desktopIdx != g_ov.activeDesktopIdx) {
            continue;
        }
        for (const auto& [hw, oldRc] : prevRects) {
            if (hw == w.hwnd) {
                w.startRect = oldRc;
                anyMoved = true;
                break;
            }
        }
    }
    if (anyMoved) {
        g_ov.openProgress = 0.0f;
        g_ov.animStartProgress = 0.0f;
        g_ov.animTargetProgress = 1.0f;
        g_ov.openAnimating = true;
        g_ov.openAnimAnchored = false;
        g_ov.reflowMode = true;
        g_ov.closing = false;
        UpdateThumbnailPositions();
        HDC hdc = GetDC(g_ov.backdropHwnd);
        PaintBackdropFast(hdc);
        ReleaseDC(g_ov.backdropHwnd, hdc);
        RenderChromeLayerFast();
        StartAnimTimer();
    } else {
        UpdateThumbnailPositions();
        HDC hdc = GetDC(g_ov.backdropHwnd);
        PaintBackdropFast(hdc);
        ReleaseDC(g_ov.backdropHwnd, hdc);
        RenderChromeLayerFast();
    }
}

void CommitDesktopSwitch(int targetIdx) {
    int liveIdx = TopBar::g_vdActiveIndex.load(std::memory_order_relaxed);
    if (TopBar::g_pVdmi && liveIdx != targetIdx) {
        IObjectArray* arr = nullptr;
        if (SUCCEEDED(TopBar::g_pVdmi->GetDesktops(&arr)) && arr) {
            TopBar::IWin11VirtualDesktop* d = nullptr;
            if (SUCCEEDED(arr->GetAt(static_cast<UINT>(targetIdx), TopBar::kIidVD,
                                     reinterpret_cast<void**>(&d))) &&
                d) {
                TopBar::g_pVdmi->SwitchDesktop(d);
                d->Release();
            }
            arr->Release();
        }
    }
    g_ov.pendingSwitchIdx = -1;
    g_ov.carouselAnimating = false;
    RefreshSnapshot(true);
    // Update pre-overview target to the newly selected desktop so pressing Enter
    // closes cleanly on THIS desktop instead of pulling focus back to the previous one!
    g_ov.prevForegroundHwnd = nullptr;
    g_ov.openWindowsBeforeOverview.clear();
    for (const auto& w : g_ov.windows) {
        if (w.desktopIdx == g_ov.activeDesktopIdx && !w.isMinimized && IsWindow(w.hwnd)) {
            if (!g_ov.prevForegroundHwnd) {
                g_ov.prevForegroundHwnd = w.hwnd;
            }
            g_ov.openWindowsBeforeOverview.push_back(w.hwnd);
        }
    }
    g_ov.thumbFadeIn = 0.0f;
    g_ov.thumbFadeStartMs = GetTickCount64();
    g_ov.thumbFadingIn = true;
    UpdateThumbnailPositions();
    HDC hdc = GetDC(g_ov.backdropHwnd);
    PaintBackdropFast(hdc);
    ReleaseDC(g_ov.backdropHwnd, hdc);
    RenderChromeLayerFast();
    SetForegroundWindow(g_ov.backdropHwnd);
    SetFocus(g_ov.backdropHwnd);
    SyncZOrder();
    StartAnimTimer();
}

void BeginClose(HWND activateHwnd = nullptr) {
    if (!g_ov.visible || g_ov.closing) {
        return;
    }
    g_ov.closing = true;
    g_ov.reflowMode = false;
    g_ov.pendingActivateHwnd = activateHwnd;
    g_ov.animStartProgress = g_ov.openProgress;
    g_ov.animTargetProgress = 0.0f;
    g_ov.openAnimStartMs = GetTickCount64();
    g_ov.openAnimating = true;
    g_ov.openAnimAnchored = false;
    g_ov.carouselAnimating = false;
    g_ov.thumbFadingIn = false;
    g_ov.hoverWinIdx = -1;
    g_ov.hoverCloseBtn = false;
    StartAnimTimer();
}

void FinishClose() {
    if (g_ov.backdropHwnd) {
        KillTimer(g_ov.backdropHwnd, kOverviewReflowTimerId);
    }
    StopAnimTimer();

    HWND toActivate = g_ov.pendingActivateHwnd;
    HWND prevFg = g_ov.prevForegroundHwnd;
    std::vector<HWND> prevOpen = std::move(g_ov.openWindowsBeforeOverview);
    g_ov.pendingActivateHwnd = nullptr;
    g_ov.prevForegroundHwnd = nullptr;
    g_ov.openWindowsBeforeOverview.clear();
    g_ov.reflowMode = false;

    if (toActivate && IsWindow(toActivate)) {
        // User tapped a specific window: restore ONLY that window if minimized,
        // activate it, and leave all other windows in their existing state.
        if (IsIconic(toActivate)) {
            ShowWindow(toActivate, SW_RESTORE);
        }
        SetForegroundWindow(toActivate);
    } else {
        // User tapped empty desktop / pressed Esc / dismissed overview:
        // restore exact pre-overview state (rescue any open window if Show Desktop
        // tried to minimize it behind our back, and keep prevForegroundHwnd active!).
        for (HWND hw : prevOpen) {
            if (IsWindow(hw) && IsIconic(hw)) {
                ShowWindow(hw, SW_RESTORE);
            }
        }
        if (prevFg && IsWindow(prevFg)) {
            if (IsIconic(prevFg)) {
                ShowWindow(prevFg, SW_RESTORE);
            }
            SetForegroundWindow(prevFg);
        }
    }

    ClearData();
    ReleaseD2DRenderTarget();
    g_ov.backdropBuf.Release();
    g_ov.chromeBuf.Release();

    if (g_ov.chromeHwnd) {
        ShowWindow(g_ov.chromeHwnd, SW_HIDE);
    }
    if (g_ov.backdropHwnd) {
        ShowWindow(g_ov.backdropHwnd, SW_HIDE);
    }
    g_ov.visible = false;
    g_ov.closing = false;
    g_ov.openAnimating = false;
    g_ov.carouselAnimating = false;
    g_ov.thumbFadingIn = false;
    g_overviewOpen.store(false, std::memory_order_relaxed);
    g_overviewBlurFade.store(0.0f, std::memory_order_relaxed);
    TopBar::SyncBlurFade();
    if (g_blurTopBarAtomic.load(std::memory_order_relaxed)) {
        TopBar::RestoreDesktopAcrylicAfterOverview();
    }
    RenderAndPositionDock();
}

void EnsureClosedImmediate() {
    if (g_ov.backdropHwnd) {
        KillTimer(g_ov.backdropHwnd, kOverviewReflowTimerId);
    }
    StopAnimTimer();
    ClearData();
    ReleaseD2DAll();
    g_ov.backdropBuf.Release();
    g_ov.chromeBuf.Release();
    InvalidateBaseCardBitmaps();
    if (g_ov.chromeHwnd) {
        DestroyWindow(g_ov.chromeHwnd);
        g_ov.chromeHwnd = nullptr;
    }
    if (g_ov.backdropHwnd) {
        DestroyWindow(g_ov.backdropHwnd);
        g_ov.backdropHwnd = nullptr;
    }
    g_ov.wallpaperBmp.reset();
    g_ov.wallpaperPath.clear();
    g_ov.visible = false;
    g_ov.closing = false;
    g_ov.openAnimating = false;
    g_ov.carouselAnimating = false;
    g_ov.thumbFadingIn = false;
    g_overviewOpen.store(false, std::memory_order_relaxed);
}

LRESULT CALLBACK BackdropWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintBackdropFast(hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_WINDOWPOSCHANGING: {
            // Only constrain backdropHwnd below chromeHwnd/hTray when that sibling is
            // actually in the TOPMOST band (never demote the overview behind app windows!).
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && !(wp->flags & SWP_NOZORDER) && g_ov.visible && !g_ov.syncingZOrder) {
                HWND hChrome = g_ov.chromeHwnd;
                HWND hTray = FindCurrentProcessTaskbarWnd();
                if (hChrome && IsWindow(hChrome) &&
                    (GetWindowLongPtrW(hChrome, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0) {
                    wp->hwndInsertAfter = hChrome;
                } else if (hTray && IsWindow(hTray) &&
                           (GetWindowLongPtrW(hTray, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0) {
                    wp->hwndInsertAfter = hTray;
                } else {
                    wp->hwndInsertAfter = HWND_TOPMOST;
                }
            }
            return 0;
        }

        case WM_ACTIVATE: {
            if (LOWORD(wParam) != WA_INACTIVE && g_ov.visible) {
                SyncZOrder();
            }
            return 0;
        }

        case WM_TIMER: {
            if (wParam == kOverviewReflowTimerId) {
                KillTimer(hwnd, kOverviewReflowTimerId);
                if (g_ov.visible && !g_ov.closing) {
                    RefreshWithSmoothReflow();
                }
                return 0;
            }
            if (wParam != kOverviewAnimTimerId) {
                return 0;
            }
            ULONGLONG now = GetTickCount64();
            bool anyRunning = false;

            if (g_ov.openAnimating) {
                // Anchor start time on the first real timer tick so zero frames are dropped
                // regardless of whether triggered by Activities pill, Win+Tab, or touchpad!
                if (!g_ov.openAnimAnchored) {
                    g_ov.openAnimStartMs = now;
                    g_ov.openAnimAnchored = true;
                }
                float dur = g_ov.closing ? 280.0f : (g_ov.reflowMode ? 300.0f : 360.0f);
                float t = std::clamp(static_cast<float>(now - g_ov.openAnimStartMs) / dur, 0.0f, 1.0f);
                float eased = EaseOutCubic(t);
                g_ov.openProgress =
                    g_ov.animStartProgress + (g_ov.animTargetProgress - g_ov.animStartProgress) * eased;
                g_ov.needThumbUpdate = true;
                g_ov.needChromePaint = true;
                if (!g_ov.reflowMode) {
                    g_ov.needBackdropPaint = true;
                    g_overviewBlurFade.store(g_ov.openProgress, std::memory_order_relaxed);
                    TopBar::SyncBlurFade();
                    RenderAndPositionDock();
                }
                if (t >= 1.0f) {
                    g_ov.openAnimating = false;
                    g_ov.openAnimAnchored = false;
                    g_ov.reflowMode = false;
                    if (g_ov.closing) {
                        FinishClose();
                        return 0;
                    }
                    // Final resting frame locks in crisp anti-aliased baseCardBmp corners!
                    g_ov.needBackdropPaint = true;
                    g_overviewBlurFade.store(1.0f, std::memory_order_relaxed);
                    TopBar::SyncBlurFade();
                    RenderAndPositionDock();
                    // Immediately sync hover state at animation end so border/close button appear.
                    SyncHoverToCursor();
                } else {
                    anyRunning = true;
                }
            }

            if (g_ov.carouselAnimating) {
                if (!g_ov.carouselAnimAnchored) {
                    g_ov.carouselAnimStartMs = now;
                    g_ov.carouselAnimAnchored = true;
                }
                float t = std::clamp(static_cast<float>(now - g_ov.carouselAnimStartMs) / 340.0f,
                                     0.0f, 1.0f);
                float eased = EaseOutCubic(t);
                g_ov.carouselPos = g_ov.carouselStartPos +
                                   (g_ov.carouselTargetPos - g_ov.carouselStartPos) * eased;
                g_ov.needBackdropPaint = true;
                g_ov.needThumbUpdate = true;
                if (t >= 1.0f) {
                    int target = g_ov.pendingSwitchIdx;
                    g_ov.carouselAnimAnchored = false;
                    if (target >= 0) {
                        CommitDesktopSwitch(target);
                        return 0;
                    }
                    g_ov.carouselAnimating = false;
                } else {
                    anyRunning = true;
                }
            }

            if (g_ov.thumbFadingIn) {
                float t = std::clamp(static_cast<float>(now - g_ov.thumbFadeStartMs) / 280.0f,
                                     0.0f, 1.0f);
                g_ov.thumbFadeIn = EaseOutCubic(t);
                g_ov.needBackdropPaint = true;
                g_ov.needThumbUpdate = true;
                g_ov.needChromePaint = true;
                if (t >= 1.0f) {
                    g_ov.thumbFadingIn = false;
                    SyncHoverToCursor();
                } else {
                    anyRunning = true;
                }
            }

            if (g_ov.needThumbUpdate) {
                UpdateThumbnailPositions();
                g_ov.needThumbUpdate = false;
            }
            if (g_ov.needBackdropPaint) {
                HDC hdc = GetDC(hwnd);
                PaintBackdropFast(hdc);
                ReleaseDC(hwnd, hdc);
            }
            if (g_ov.needChromePaint && !g_ov.carouselAnimating) {
                RenderChromeLayerFast();
            }

            if (!anyRunning) {
                StopAnimTimer();
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            float mx = static_cast<float>(GET_X_LPARAM(lParam));
            float my = static_cast<float>(GET_Y_LPARAM(lParam));
            g_ov.cursorPt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);

            if (g_ov.lbtnDown && !g_ov.dragging && g_ov.dragWinIdx >= 0 && !g_ov.carouselAnimating) {
                int dx = g_ov.cursorPt.x - g_ov.dragStartPt.x;
                int dy = g_ov.cursorPt.y - g_ov.dragStartPt.y;
                if (dx * dx + dy * dy > 36) {
                    g_ov.dragging = true;
                    const auto& w = g_ov.windows[static_cast<size_t>(g_ov.dragWinIdx)];
                    g_ov.dragW = w.slotRect.Width * 0.48f;
                    g_ov.dragH = w.slotRect.Height * 0.48f;
                    SetCapture(hwnd);
                }
            }

            if (g_ov.dragging) {
                int target = HitTestStrip(mx, my);
                if (target < 0) {
                    target = HitTestPeek(mx, my);
                }
                if (target == g_ov.activeDesktopIdx) {
                    target = -1;
                }
                bool deskChanged = (target != g_ov.dragTargetDesktop);
                g_ov.dragTargetDesktop = target;
                UpdateThumbnailPositions();
                RenderChromeLayerFast();
                if (deskChanged) {
                    HDC hdc = GetDC(hwnd);
                    PaintBackdropFast(hdc);
                    ReleaseDC(hwnd, hdc);
                }
                return 0;
            }

            bool onClose = false;
            int wIdx = g_ov.carouselAnimating ? -1 : HitTestWindow(mx, my, &onClose);
            int sIdx = HitTestStrip(mx, my);
            int pIdx = HitTestPeek(mx, my);
            bool stripChanged = (sIdx != g_ov.hoverStripIdx || pIdx != g_ov.hoverPeekIdx);
            bool chromeChanged = (wIdx != g_ov.hoverWinIdx || onClose != g_ov.hoverCloseBtn);
            g_ov.hoverWinIdx = wIdx;
            g_ov.hoverCloseBtn = onClose;
            g_ov.hoverStripIdx = sIdx;
            g_ov.hoverPeekIdx = pIdx;
            if (stripChanged) {
                HDC hdc = GetDC(hwnd);
                PaintBackdropFast(hdc);
                ReleaseDC(hwnd, hdc);
            }
            if (chromeChanged) {
                RenderChromeLayerFast();
            }
            return 0;
        }

        case WM_MOUSELEAVE: {
            if (!g_ov.dragging &&
                (g_ov.hoverWinIdx != -1 || g_ov.hoverStripIdx != -1 || g_ov.hoverPeekIdx != -1)) {
                g_ov.hoverWinIdx = -1;
                g_ov.hoverCloseBtn = false;
                g_ov.hoverStripIdx = -1;
                g_ov.hoverPeekIdx = -1;
                HDC hdc = GetDC(hwnd);
                PaintBackdropFast(hdc);
                ReleaseDC(hwnd, hdc);
                RenderChromeLayerFast();
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            float mx = static_cast<float>(GET_X_LPARAM(lParam));
            float my = static_cast<float>(GET_Y_LPARAM(lParam));
            g_ov.lbtnDown = true;
            g_ov.dragging = false;
            g_ov.dragStartPt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            g_ov.cursorPt = g_ov.dragStartPt;
            bool onClose = false;
            int wIdx = g_ov.carouselAnimating ? -1 : HitTestWindow(mx, my, &onClose);
            g_ov.dragWinIdx = onClose ? -1 : wIdx;
            return 0;
        }

        case WM_LBUTTONUP: {
            float mx = static_cast<float>(GET_X_LPARAM(lParam));
            float my = static_cast<float>(GET_Y_LPARAM(lParam));
            if (g_ov.dragging) {
                ReleaseCapture();
                int srcWinIdx = g_ov.dragWinIdx;
                int targetDesk = g_ov.dragTargetDesktop;
                g_ov.dragging = false;
                g_ov.lbtnDown = false;
                g_ov.dragWinIdx = -1;
                g_ov.dragTargetDesktop = -1;
                if (srcWinIdx >= 0 && srcWinIdx < static_cast<int>(g_ov.windows.size()) &&
                    targetDesk >= 0 && targetDesk < static_cast<int>(g_ov.desktops.size()) &&
                    targetDesk != g_ov.activeDesktopIdx) {
                    HWND w = g_ov.windows[static_cast<size_t>(srcWinIdx)].hwnd;
                    GUID dstId = g_ov.desktops[static_cast<size_t>(targetDesk)].id;
                    if (TopBar::MoveWindowToDesktopViaInternal(w, dstId)) {
                        RefreshWithSmoothReflow();
                        return 0;
                    }
                }
                UpdateThumbnailPositions();
                HDC hdc = GetDC(hwnd);
                PaintBackdropFast(hdc);
                ReleaseDC(hwnd, hdc);
                RenderChromeLayerFast();
                return 0;
            }

            g_ov.lbtnDown = false;
            g_ov.dragWinIdx = -1;

            bool onClose = false;
            int wIdx = g_ov.carouselAnimating ? -1 : HitTestWindow(mx, my, &onClose);
            if (wIdx >= 0 && wIdx < static_cast<int>(g_ov.windows.size())) {
                HWND targetHwnd = g_ov.windows[static_cast<size_t>(wIdx)].hwnd;
                if (onClose) {
                    PostMessageW(targetHwnd, WM_CLOSE, 0, 0);
                    SetTimer(hwnd, kOverviewReflowTimerId, 110, nullptr);
                } else {
                    BeginClose(targetHwnd);
                }
                return 0;
            }

            int sIdx = HitTestStrip(mx, my);
            if (sIdx >= 0) {
                SwitchToDesktopIndex(sIdx);
                return 0;
            }

            int pIdx = HitTestPeek(mx, my);
            if (pIdx >= 0) {
                SwitchToDesktopIndex(pIdx);
                return 0;
            }

            BeginClose(nullptr);
            return 0;
        }

        case WM_MOUSEWHEEL: {
            short delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (delta > 0 && g_ov.activeDesktopIdx > 0) {
                SwitchToDesktopIndex(g_ov.activeDesktopIdx - 1);
            } else if (delta < 0 &&
                       g_ov.activeDesktopIdx + 1 < static_cast<int>(g_ov.desktops.size())) {
                SwitchToDesktopIndex(g_ov.activeDesktopIdx + 1);
            }
            return 0;
        }

        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE || wParam == VK_RETURN) {
                BeginClose(nullptr);
                return 0;
            } else if (wParam == VK_LEFT && g_ov.activeDesktopIdx > 0) {
                SwitchToDesktopIndex(g_ov.activeDesktopIdx - 1);
                return 0;
            } else if (wParam == VK_RIGHT &&
                       g_ov.activeDesktopIdx + 1 < static_cast<int>(g_ov.desktops.size())) {
                SwitchToDesktopIndex(g_ov.activeDesktopIdx + 1);
                return 0;
            }
            break;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void EnsureWindowsCreated() {
    HINSTANCE hInst = GetModuleHandleW(nullptr);
    if (!g_ov.classesRegistered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = BackdropWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kOverviewBackdropClass;
        RegisterClassExW(&wc);

        WNDCLASSEXW wc2{};
        wc2.cbSize = sizeof(wc2);
        wc2.lpfnWndProc = DefWindowProcW;
        wc2.hInstance = hInst;
        wc2.lpszClassName = kOverviewChromeClass;
        RegisterClassExW(&wc2);

        g_ov.classesRegistered = true;
    }

    if (!g_ov.backdropHwnd) {
        g_ov.backdropHwnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kOverviewBackdropClass, L"", WS_POPUP, 0, 0, 100,
            100, nullptr, nullptr, hInst, nullptr);
    }
    if (!g_ov.chromeHwnd) {
        g_ov.chromeHwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kOverviewChromeClass, L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, hInst, nullptr);
    }
}

void Open() {
    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);

    g_ov.scale = GetMonitorDpiScale(mon);

    int topBarH = (mi.rcWork.top > mi.rcMonitor.top) ? (mi.rcWork.top - mi.rcMonitor.top) : 0;
    // Extend overview background behind the fading top bar in BOTH Classic and Blur my Shell
    // modes so the top bar turns transparent seamlessly inside the overview. Keep height 1px
    // shorter than mi.rcMonitor so Windows 11 NEVER triggers F11 fullscreen taskbar hiding!
    int topY = mi.rcMonitor.top;
    int botY = mi.rcMonitor.bottom - 1;
    g_ov.topBarOffsetPx = topBarH;
    g_ov.overlayScreenRect = {mi.rcMonitor.left, topY, mi.rcMonitor.right, botY};
    g_ov.width = g_ov.overlayScreenRect.right - g_ov.overlayScreenRect.left;
    g_ov.height = g_ov.overlayScreenRect.bottom - g_ov.overlayScreenRect.top;

    // Deterministic resting dock height (independent of Intellihide state).
    int restingDockH = g_tileSize + g_padding * 2 + g_bottomGap;
    g_ov.dockReservePx = restingDockH + static_cast<int>(22.0f * g_ov.scale);

    EnsureWindowsCreated();
    EnsureWallpaperLoaded();

    g_ov.backdropBuf.Create(g_ov.width, g_ov.height);
    g_ov.chromeBuf.Create(g_ov.width, g_ov.height);

    // Capture exact pre-overview state so tapping empty desktop returns right back to it!
    g_ov.prevForegroundHwnd = nullptr;
    g_ov.openWindowsBeforeOverview.clear();
    HWND fg = GetForegroundWindow();
    if (fg && IsWindow(fg) && IsOverviewAppWindow(fg)) {
        g_ov.prevForegroundHwnd = fg;
    }

    g_ov.visible = true;
    g_ov.closing = false;
    g_ov.reflowMode = false;
    g_ov.openProgress = 0.0f;
    g_ov.animStartProgress = 0.0f;
    g_ov.animTargetProgress = 1.0f;
    g_ov.openAnimating = true;
    g_ov.openAnimAnchored = false;
    g_ov.carouselAnimating = false;
    g_ov.carouselAnimAnchored = false;
    g_ov.thumbFadingIn = false;
    g_overviewOpen.store(true, std::memory_order_relaxed);
    g_cursorOverDock = true;

    RefreshSnapshot(true);

    // Record which active-desktop windows were OPEN (not minimized) before overview.
    for (const auto& w : g_ov.windows) {
        if (w.desktopIdx == g_ov.activeDesktopIdx && !w.isMinimized && IsWindow(w.hwnd)) {
            g_ov.openWindowsBeforeOverview.push_back(w.hwnd);
        }
    }

    // Paint frame 0 immediately at progress = 0 AND show backdropHwnd BEFORE turning the
    // top bar transparent — eliminates the raw-wallpaper and #222224 dark-gray flashes!
    SyncZOrder();
    HDC hdc = GetDC(g_ov.backdropHwnd);
    PaintBackdropFast(hdc);
    ReleaseDC(g_ov.backdropHwnd, hdc);
    TopBar::SyncBlurFade();
    UpdateThumbnailPositions();
    RenderChromeLayerFast();

    SetForegroundWindow(g_ov.backdropHwnd);
    SetFocus(g_ov.backdropHwnd);
    // Keep chromeHwnd + dock strictly ABOVE backdropHwnd after SetForegroundWindow!
    SyncZOrder();

    // Start wall-clock timer AFTER heavy initialization so the opening zoom plays in full!
    g_ov.openAnimStartMs = GetTickCount64();
    StartAnimTimer();
}

void Toggle() {
    if (g_ov.visible && !g_ov.closing) {
        BeginClose(nullptr);
    } else if (!g_ov.visible) {
        Open();
    }
}

}  // namespace ActivitiesOverview

void PostToggleOverview() {
    if (g_hwnd && IsWindow(g_hwnd)) {
        PostMessageW(g_hwnd, kMsgToggleOverview, 0, 0);
    }
}

void PostOpenOverview() {
    if (g_hwnd && IsWindow(g_hwnd)) {
        PostMessageW(g_hwnd, kMsgOpenOverview, 0, 0);
    }
}

void PostCloseOverview() {
    if (g_hwnd && IsWindow(g_hwnd)) {
        PostMessageW(g_hwnd, kMsgCloseOverview, 0, 0);
    }
}

void PostEnsureOverviewOnTop() {
    if (g_hwnd && IsWindow(g_hwnd)) {
        PostMessageW(g_hwnd, kMsgEnsureOverviewOnTop, 0, 0);
    }
}

void PostSwitchDesktopOffset(int delta) {
    if (g_hwnd && IsWindow(g_hwnd)) {
        PostMessageW(g_hwnd, kMsgSwitchDesktopOffset, static_cast<WPARAM>(delta), 0);
    }
}

HHOOK g_kbHook = nullptr;
HANDLE g_kbThread = nullptr;
DWORD g_kbThreadId = 0;
std::atomic<ULONGLONG> g_lastWinTabMs{0};

// Track modifier state directly inside WH_KEYBOARD_LL for reliable Win+Tab detection.
bool g_llWinL = false;
bool g_llWinR = false;
bool g_llCtrlL = false;
bool g_llCtrlR = false;
bool g_llAltL = false;
bool g_llAltR = false;
bool g_swallowTabUp = false;
bool g_swallowLeftUp = false;
bool g_swallowRightUp = false;

void SendWinMaskKey() {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = 0xE8;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 0xE8;
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

// 100% lock-free & dedicated thread: never hits Windows' LowLevelHooksTimeout!
LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        bool isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);

        if (kb->vkCode == 0xE8) {
            return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
        }

        if (kb->vkCode == VK_LWIN) {
            g_llWinL = isDown;
        } else if (kb->vkCode == VK_RWIN) {
            g_llWinR = isDown;
        } else if (kb->vkCode == VK_LCONTROL) {
            g_llCtrlL = isDown;
        } else if (kb->vkCode == VK_RCONTROL) {
            g_llCtrlR = isDown;
        } else if (kb->vkCode == VK_CONTROL) {
            g_llCtrlL = isDown;
        } else if (kb->vkCode == VK_LMENU) {
            g_llAltL = isDown;
        } else if (kb->vkCode == VK_RMENU) {
            g_llAltR = isDown;
        } else if (kb->vkCode == VK_MENU) {
            g_llAltL = isDown;
        }

        if (isUp) {
            if (kb->vkCode == VK_TAB && g_swallowTabUp) {
                g_swallowTabUp = false;
                return 1;
            }
            if (kb->vkCode == VK_LEFT && g_swallowLeftUp) {
                g_swallowLeftUp = false;
                return 1;
            }
            if (kb->vkCode == VK_RIGHT && g_swallowRightUp) {
                g_swallowRightUp = false;
                return 1;
            }
        }

        if (isDown && g_overviewEnabledAtomic.load(std::memory_order_relaxed)) {
            bool winHeld = g_llWinL || g_llWinR ||
                           ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                           ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);
            bool ctrlHeld = g_llCtrlL || g_llCtrlR ||
                            ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0);
            bool altHeld = g_llAltL || g_llAltR ||
                           ((GetAsyncKeyState(VK_MENU) & 0x8000) != 0);

            // Intercept Win+Tab (touchpad gestures, Alt+Tab, and Win key stay native!).
            if (kb->vkCode == VK_TAB && winHeld && !ctrlHeld && !altHeld) {
                g_swallowTabUp = true;
                SendWinMaskKey();
                ULONGLONG now = GetTickCount64();
                if (now - g_lastWinTabMs.load(std::memory_order_relaxed) >= 220) {
                    g_lastWinTabMs.store(now, std::memory_order_relaxed);
                    PostToggleOverview();
                }
                return 1;
            }

            // ONLY while overview is open, override Win+Ctrl+Left/Right to switch overview desktops!
            if (g_overviewOpen.load(std::memory_order_relaxed) && winHeld && ctrlHeld && !altHeld) {
                if (kb->vkCode == VK_LEFT) {
                    g_swallowLeftUp = true;
                    PostSwitchDesktopOffset(-1);
                    return 1;
                }
                if (kb->vkCode == VK_RIGHT) {
                    g_swallowRightUp = true;
                    PostSwitchDesktopOffset(1);
                    return 1;
                }
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

DWORD WINAPI KeyboardHookThreadProc(void*) {
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    MSG msg;
    while (!g_stopRequested && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    return 0;
}

void StartKeyboardHookThread() {
    if (g_kbThread) {
        return;
    }
    g_kbThread = CreateThread(nullptr, 0, KeyboardHookThreadProc, nullptr, 0, &g_kbThreadId);
}

void StopKeyboardHookThread() {
    if (!g_kbThread) {
        return;
    }
    if (g_kbThreadId) {
        PostThreadMessageW(g_kbThreadId, WM_QUIT, 0, 0);
    }
    WaitForSingleObject(g_kbThread, INFINITE);
    CloseHandle(g_kbThread);
    g_kbThread = nullptr;
    g_kbThreadId = 0;
}

void RefreshOcclusionOnly() {
    HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    int estimatedH = g_tileSize + g_padding * 2;
    struct OccState {
        RECT checkRect;
        bool occluded;
    } st{{mi.rcMonitor.left, mi.rcMonitor.bottom - g_bottomGap - estimatedH, mi.rcMonitor.right,
          mi.rcMonitor.bottom},
         false};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            if (!IsTaskbarAppWindow(hwnd) || IsIconic(hwnd)) {
                return TRUE;
            }
            auto* s = reinterpret_cast<OccState*>(lp);
            RECT wr{};
            if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &wr,
                                                sizeof(wr))) ||
                GetWindowRect(hwnd, &wr)) {
                RECT inter{};
                if (IntersectRect(&inter, &wr, &s->checkRect)) {
                    s->occluded = true;
                    return FALSE;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&st));
    g_occludedByWindow = st.occluded;
}

LRESULT CALLBACK DockWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case kMsgToggleOverview:
            ActivitiesOverview::Toggle();
            return 0;

        case kMsgOpenOverview:
            if (!ActivitiesOverview::g_ov.visible) {
                ActivitiesOverview::Open();
            }
            return 0;

        case kMsgCloseOverview:
            if (ActivitiesOverview::g_ov.visible && !ActivitiesOverview::g_ov.closing) {
                ActivitiesOverview::BeginClose(nullptr);
            }
            return 0;

        case kMsgEnsureOverviewOnTop:
            if (ActivitiesOverview::g_ov.visible && !ActivitiesOverview::g_ov.closing) {
                ActivitiesOverview::SyncZOrder();
                if (ActivitiesOverview::g_ov.backdropHwnd) {
                    SetForegroundWindow(ActivitiesOverview::g_ov.backdropHwnd);
                    SetFocus(ActivitiesOverview::g_ov.backdropHwnd);
                    ActivitiesOverview::SyncZOrder();
                }
            }
            return 0;

        case kMsgSwitchDesktopOffset: {
            int delta = static_cast<int>(wParam);
            int base = ActivitiesOverview::g_ov.carouselAnimating
                           ? static_cast<int>(std::lround(ActivitiesOverview::g_ov.carouselTargetPos))
                           : ActivitiesOverview::g_ov.activeDesktopIdx;
            int target = base + delta;
            if (target >= 0 &&
                target < static_cast<int>(ActivitiesOverview::g_ov.desktops.size())) {
                ActivitiesOverview::SwitchToDesktopIndex(target);
            }
            return 0;
        }

        case kMsgSettingsChanged:
            g_pinsDirty = true;
            InvalidateSharedBlurredWallpaper();
            ActivitiesOverview::InvalidateBaseCardBitmaps();
            ActivitiesOverview::g_ov.wallpaperBmp.reset();
            ActivitiesOverview::g_ov.wallpaperPath.clear();
            TopBar::EnsureApplied();
            RefreshDockItemsAndOcclusion();
            RenderAndPositionDock();
            return 0;

        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            InvalidateSharedBlurredWallpaper();
            ActivitiesOverview::InvalidateBaseCardBitmaps();
            ActivitiesOverview::g_ov.wallpaperBmp.reset();
            ActivitiesOverview::g_ov.wallpaperPath.clear();
            RefreshDockItemsAndOcclusion();
            RenderAndPositionDock();
            return 0;

        case WM_SETTINGCHANGE:
            if (wParam == SPI_SETDESKWALLPAPER || wParam == SPI_SETWORKAREA ||
                (lParam != 0 &&
                 wcscmp(reinterpret_cast<PCWSTR>(lParam), L"ImmersiveColorSet") == 0)) {
                InvalidateSharedBlurredWallpaper();
                ActivitiesOverview::InvalidateBaseCardBitmaps();
                ActivitiesOverview::g_ov.wallpaperBmp.reset();
                ActivitiesOverview::g_ov.wallpaperPath.clear();
                RenderAndPositionDock();
            }
            return 0;

        case WM_TIMER: {
            if (wParam == kTimerTickId) {
                ULONGLONG now = GetTickCount64();
                bool needActivitiesPoll = (now - g_lastActivitiesPollMs >= 250);
                bool needHeartbeat = (now - g_lastTopBarVerifyMs >= 2000);
                bool needScan = g_dockRefreshPending.exchange(false, std::memory_order_relaxed) ||
                                (now - g_lastScanMs >= 2000);

                if (needActivitiesPoll) {
                    g_lastActivitiesPollMs = now;
                    TopBar::RefreshVirtualDesktopInfoOnWorkerThread();
                }
                TopBar::TickActivitiesAnimation();

                HWND fgNow = GetForegroundWindow();
                int vdCountNow = TopBar::g_vdCount.load(std::memory_order_relaxed);
                int vdActiveNow = TopBar::g_vdActiveIndex.load(std::memory_order_relaxed);
                bool topBarChanged =
                    g_topBarRefreshPending.exchange(false, std::memory_order_relaxed) ||
                    fgNow != g_lastTopBarFg || vdCountNow != g_lastTopBarVdCount ||
                    vdActiveNow != g_lastTopBarVdActive || needHeartbeat;
                if (topBarChanged) {
                    g_lastTopBarFg = fgNow;
                    g_lastTopBarVdCount = vdCountNow;
                    g_lastTopBarVdActive = vdActiveNow;
                    g_lastTopBarVerifyMs = now;
                    g_labelRefreshPending.store(false, std::memory_order_relaxed);
                    TopBar::EnsureApplied();
                } else if (g_labelRefreshPending.exchange(false, std::memory_order_relaxed)) {
                    TopBar::UpdateLabelTextOnly();
                }
                if (needScan) {
                    g_lastScanMs = now;
                    g_occlusionRefreshPending.store(false, std::memory_order_relaxed);
                    RefreshDockItemsAndOcclusion();
                } else if (g_occlusionRefreshPending.exchange(false, std::memory_order_relaxed)) {
                    RefreshOcclusionOnly();
                }

                POINT pt{};
                GetCursorPos(&pt);

                HMONITOR mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                GetMonitorInfoW(mon, &mi);

                bool atBottomEdge =
                    (pt.x >= mi.rcMonitor.left && pt.x <= mi.rcMonitor.right &&
                     pt.y >= mi.rcMonitor.bottom - 3 && pt.y <= mi.rcMonitor.bottom);
                bool insideDock = g_dockVisible && PtInRect(&g_dockRect, pt);

                if (atBottomEdge || insideDock) {
                    g_cursorOverDock = true;
                    g_leaveTimeMs = 0;
                } else if (g_cursorOverDock) {
                    if (g_leaveTimeMs == 0) {
                        g_leaveTimeMs = now;
                    } else if (now - g_leaveTimeMs > 250) {
                        g_cursorOverDock = false;
                    }
                }

                bool shouldShow = !g_occludedByWindow || g_cursorOverDock || g_contextMenuOpen ||
                                  g_overviewOpen.load(std::memory_order_relaxed);
                g_dockVisible = shouldShow;

                float target = shouldShow ? 1.0f : 0.0f;
                float prev = g_slideProgress;
                bool sliding = false;
                if (std::fabs(g_slideProgress - target) > 0.01f) {
                    g_slideProgress += (target - g_slideProgress) * 0.28f;
                    sliding = true;
                } else {
                    g_slideProgress = target;
                }

                if (std::fabs(g_slideProgress - prev) > 0.001f || needScan) {
                    RenderAndPositionDock();
                }

                // Adaptive timer cadence: 16ms while animating/interacting, 150ms when settled idle
                // (WinEvent hooks wake dock refreshes instantly on window/focus changes!).
                UINT desiredMs = (sliding || g_cursorOverDock ||
                                  TopBar::g_activitiesAnimating.load(std::memory_order_relaxed) ||
                                  g_overviewOpen.load(std::memory_order_relaxed))
                                     ? kTickIntervalFastMs
                                     : 150;
                if (desiredMs != g_currentTimerMs) {
                    g_currentTimerMs = desiredMs;
                    SetTimer(hwnd, kTimerTickId, desiredMs, nullptr);
                }
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            int idx = HitTestTile(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            if (idx != g_hoverIndex) {
                g_hoverIndex = idx;
                RenderAndPositionDock();
            }
            TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&tme);
            return 0;
        }

        case WM_MOUSELEAVE: {
            if (g_hoverIndex != -1) {
                g_hoverIndex = -1;
                RenderAndPositionDock();
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            int idx = HitTestTile(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            bool shiftHeld = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            HandleTileClick(idx, shiftHeld);
            return 0;
        }

        case WM_MBUTTONUP: {
            int idx = HitTestTile(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            HandleTileClick(idx, true);
            return 0;
        }

        case WM_RBUTTONUP: {
            int idx = HitTestTile(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            HandleTileRightClick(idx);
            return 0;
        }

        case WM_DESTROY: {
            KillTimer(hwnd, kTimerTickId);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool IsTrackedDockWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_itemsMutex);
    for (const auto& item : g_items) {
        for (HWND w : item.windows) {
            if (w == hwnd) {
                return true;
            }
        }
    }
    return false;
}

void CALLBACK DockWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                                 LONG idChild, DWORD, DWORD) {
    if (g_unloading || !hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) {
        return;
    }
    // Check DESTROY/HIDE against tracked dock HWNDs BEFORE top-level/visibility filters:
    // on out-of-context DESTROY the HWND is already dead (GetAncestor returns NULL), and on
    // HIDE IsTaskbarAppWindow fails because the window is no longer visible.
    if (event == EVENT_OBJECT_DESTROY || event == EVENT_OBJECT_HIDE) {
        if (IsTrackedDockWindow(hwnd)) {
            g_dockRefreshPending.store(true, std::memory_order_relaxed);
            return;
        }
        if (event == EVENT_OBJECT_DESTROY) {
            return;
        }
    }
    // Filter out non-top-level child controls and our own mod windows.
    if (GetAncestor(hwnd, GA_ROOT) != hwnd || hwnd == g_hwnd ||
        hwnd == ActivitiesOverview::g_ov.backdropHwnd ||
        hwnd == ActivitiesOverview::g_ov.chromeHwnd || hwnd == g_menu.hwnd) {
        return;
    }
    // Ignore transient tool/OSD overlays (WS_EX_TOOLWINDOW + WS_EX_NOACTIVATE).
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((ex & WS_EX_TOOLWINDOW) && (ex & WS_EX_NOACTIVATE)) {
        return;
    }
    if (event == EVENT_OBJECT_NAMECHANGE) {
        if (hwnd == GetForegroundWindow()) {
            g_labelRefreshPending.store(true, std::memory_order_relaxed);
        }
        return;
    }
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (IsTaskbarAppWindow(hwnd)) {
            g_occlusionRefreshPending.store(true, std::memory_order_relaxed);
        }
        return;
    }
    if (event == EVENT_SYSTEM_FOREGROUND) {
        g_topBarRefreshPending.store(true, std::memory_order_relaxed);
        g_dockRefreshPending.store(true, std::memory_order_relaxed);
        return;
    }
    if (IsTaskbarAppWindow(hwnd)) {
        g_dockRefreshPending.store(true, std::memory_order_relaxed);
    }
}

DWORD WINAPI DockThreadProc(void*) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdiplusInput;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr);

    std::wstring pinFolder = GetUserPinnedTaskbarFolder();
    if (!pinFolder.empty()) {
        g_pinDirNotify = FindFirstChangeNotificationW(
            pinFolder.c_str(), FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
    }
    // Do NOT pass WINEVENT_SKIPOWNPROCESS: File Explorer windows live inside shell explorer.exe!
    // Our own mod windows are filtered out explicitly inside DockWinEventProc.
    g_winEventHookSys = SetWinEventHook(
        EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_MINIMIZEEND, nullptr, DockWinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT);
    g_winEventHookObj = SetWinEventHook(
        EVENT_OBJECT_CREATE, EVENT_OBJECT_NAMECHANGE, nullptr, DockWinEventProc, 0, 0,
        WINEVENT_OUTOFCONTEXT);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DockWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kDockClassName;
    RegisterClassExW(&wc);

    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kDockClassName, L"", WS_POPUP, 0, 0, 100, 60, nullptr, nullptr,
        wc.hInstance, nullptr);

    if (g_hwnd) {
        g_dockHwndAtomic.store(g_hwnd, std::memory_order_release);
        TopBar::g_onActivitiesClick = PostToggleOverview;
        StartKeyboardHookThread();
        TopBar::RefreshVirtualDesktopInfoOnWorkerThread();
        TopBar::EnsureApplied();
        RefreshDockItemsAndOcclusion();
        RenderAndPositionDock();
        ULONGLONG now = GetTickCount64();
        g_lastScanMs = now;
        g_lastActivitiesPollMs = now;
        g_lastTopBarVerifyMs = now;
        g_currentTimerMs = kTickIntervalIdleMs;
        SetTimer(g_hwnd, kTimerTickId, g_currentTimerMs, nullptr);

        MSG msg;
        while (!g_stopRequested && GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        StopKeyboardHookThread();
        if (g_winEventHookSys) {
            UnhookWinEvent(g_winEventHookSys);
            g_winEventHookSys = nullptr;
        }
        if (g_winEventHookObj) {
            UnhookWinEvent(g_winEventHookObj);
            g_winEventHookObj = nullptr;
        }
        if (g_pinDirNotify != INVALID_HANDLE_VALUE) {
            FindCloseChangeNotification(g_pinDirNotify);
            g_pinDirNotify = INVALID_HANDLE_VALUE;
        }
        g_overviewBlurFade.store(0.0f, std::memory_order_relaxed);
        InvalidateSharedBlurredWallpaper();
        ActivitiesOverview::EnsureClosedImmediate();
        ActivitiesOverview::SetHighResTimer(false);
        TopBar::g_onActivitiesClick = nullptr;
        g_dockHwndAtomic.store(nullptr, std::memory_order_release);
        if (IsWindow(g_hwnd)) {
            DestroyWindow(g_hwnd);
        }
        g_hwnd = nullptr;
    }

    TopBar::ReleaseVdmi();
    ClearCachedPins();

    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        for (auto& item : g_items) {
            if (item.icon) {
                DestroyIcon(item.icon);
            }
        }
        g_items.clear();
    }

    UnregisterClassW(kOverviewBackdropClass, wc.hInstance);
    UnregisterClassW(kOverviewChromeClass, wc.hInstance);
    UnregisterClassW(kDockClassName, wc.hInstance);
    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

void Start() {
    if (g_thread) {
        return;
    }
    g_stopRequested = false;
    g_thread = CreateThread(nullptr, 0, DockThreadProc, nullptr, 0, &g_threadId);
}

void Stop() {
    if (!g_thread) {
        return;
    }
    g_stopRequested = true;
    if (HWND hDock = g_dockHwndAtomic.load(std::memory_order_acquire)) {
        PostMessageW(hDock, WM_CLOSE, 0, 0);
    } else if (g_threadId) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    }
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
    g_threadId = 0;
}

}  // namespace BottomDock

// ============================================================================
// Notification Center Top-Center Alignment (shell explorer.exe)
// ============================================================================
// Top-positioning approach adapted with permission from "Notification Center
// Follows Taskbar" by Asteski:
//   https://windhawk.net/mods/notification-center-follows-taskbar
//   Permission: https://github.com/Asteski/Windhawk-Mods/issues/2#issuecomment-8182307381
// Strictly limited to top-center placement (controlled by
// `topBar.centerNotificationCenter`). Uses SWP_ASYNCWINDOWPOS on restore so
// unload/toggle never blocks on a suspended ShellExperienceHost.exe.

namespace NotificationCenterPositioner {

struct ScopedKernelHandle {
    HANDLE handle = nullptr;
    explicit ScopedKernelHandle(HANDLE h) : handle(h) {}
    ~ScopedKernelHandle() {
        if (handle) {
            CloseHandle(handle);
        }
    }
    ScopedKernelHandle(const ScopedKernelHandle&) = delete;
    ScopedKernelHandle& operator=(const ScopedKernelHandle&) = delete;
    explicit operator bool() const { return handle != nullptr; }
};

struct FlyoutAnchor {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    POINT nativeOrigin{};
    bool active = false;
};

using DwmAttrFn = decltype(&DwmSetWindowAttribute);
using WinPosFn = decltype(&SetWindowPos);
using WinRgnFn = decltype(&SetWindowRgn);

DwmAttrFn g_origDwmSetAttr = nullptr;
WinPosFn g_origSetWinPos = nullptr;
WinRgnFn g_origSetWinRgn = nullptr;

std::mutex g_anchorLock;
FlyoutAnchor g_anchor;
std::atomic<HWND> g_awaitingLayout{nullptr};
std::atomic<HWND> g_activeFlyout{nullptr};
thread_local bool t_reentrant = false;

bool Enabled() {
    return !g_unloading && TopBar::g_isShellProcess.load(std::memory_order_relaxed) &&
           g_centerNotifAtomic.load(std::memory_order_relaxed);
}

bool MatchesActionCenterCoreWindow(HWND hwnd) {
    WCHAR cls[32]{};
    if (!hwnd || GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) == 0 ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }

    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    if (!tid || !pid) {
        return false;
    }

    ScopedKernelHandle proc(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!proc) {
        return false;
    }
    WCHAR exePath[MAX_PATH]{};
    DWORD exeLen = ARRAYSIZE(exePath);
    if (!QueryFullProcessImageNameW(proc.handle, 0, exePath, &exeLen)) {
        return false;
    }
    if (_wcsicmp(PathFindFileNameW(exePath), L"ShellExperienceHost.exe") != 0) {
        return false;
    }

    using GetThreadDescriptionFn = HRESULT(WINAPI*)(HANDLE, PWSTR*);
    static auto pGetThreadDesc = reinterpret_cast<GetThreadDescriptionFn>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
    if (!pGetThreadDesc) {
        return false;
    }
    ScopedKernelHandle thread(OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid));
    if (!thread) {
        return false;
    }
    PWSTR label = nullptr;
    bool isActionCenter =
        SUCCEEDED(pGetThreadDesc(thread.handle, &label)) && label &&
        wcscmp(label, L"ActionCenter") == 0;
    if (label) {
        LocalFree(label);
    }
    return isActionCenter;
}

std::optional<RECT> QueryVisibleClipBox(HWND hwnd) {
    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) {
        return std::nullopt;
    }
    std::optional<RECT> result;
    int rgnType = GetWindowRgn(hwnd, rgn);
    if (rgnType != ERROR && rgnType != NULLREGION) {
        RECT box{};
        int boxType = GetRgnBox(rgn, &box);
        if (boxType != ERROR && boxType != NULLREGION && box.right - box.left > 1 &&
            box.bottom - box.top > 1) {
            result = box;
        }
    }
    DeleteObject(rgn);
    return result;
}

std::optional<POINT> TargetOriginForFlyout(HWND hwnd,
                                           int x,
                                           int y,
                                           int w,
                                           int h,
                                           std::optional<RECT> clip) {
    if (w <= 1 || h <= 1) {
        return std::nullopt;
    }

    RECT probe{x, y, x + w, y + h};
    if (clip) {
        probe = {x + clip->left, y + clip->top, x + clip->right, y + clip->bottom};
    }

    HMONITOR mon = MonitorFromRect(&probe, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) {
        return std::nullopt;
    }

    constexpr int kTopGapDip = 12;
    UINT dpi = GetDpiForWindow(hwnd);
    LONG gapPx = MulDiv(kTopGapDip, dpi ? dpi : 96, 96);
    LONG workW = mi.rcWork.right - mi.rcWork.left;
    LONG topPx = std::max(mi.rcWork.top, mi.rcMonitor.top) + gapPx;

    if (clip) {
        LONG clipW = clip->right - clip->left;
        return POINT{
            mi.rcWork.left + (workW - clipW) / 2 - clip->left,
            topPx - clip->top,
        };
    }
    return POINT{
        mi.rcWork.left + (workW - w) / 2,
        topPx,
    };
}

void SnapshotNativeOrigin(HWND hwnd, LONG curX, LONG curY) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::lock_guard<std::mutex> lock(g_anchorLock);
    if (!g_anchor.active || g_anchor.hwnd != hwnd || g_anchor.pid != pid) {
        g_anchor = {hwnd, pid, {curX, curY}, true};
    }
    g_activeFlyout.store(hwnd, std::memory_order_relaxed);
}

void AlignFlyoutToTopCenter(HWND hwnd, std::optional<RECT> clip) {
    RECT winRect{};
    if (!GetWindowRect(hwnd, &winRect)) {
        return;
    }
    int w = winRect.right - winRect.left;
    int h = winRect.bottom - winRect.top;
    auto target = TargetOriginForFlyout(hwnd, winRect.left, winRect.top, w, h, clip);
    if (!target || (target->x == winRect.left && target->y == winRect.top)) {
        return;
    }

    SnapshotNativeOrigin(hwnd, winRect.left, winRect.top);
    t_reentrant = true;
    BOOL ok = g_origSetWinPos(hwnd, nullptr, target->x, target->y, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    t_reentrant = false;
    if (!ok) {
        std::lock_guard<std::mutex> lock(g_anchorLock);
        if (g_anchor.hwnd == hwnd) {
            g_anchor = {};
            g_activeFlyout.store(nullptr, std::memory_order_relaxed);
        }
    }
}

void RestoreAsync() {
    FlyoutAnchor saved{};
    {
        std::lock_guard<std::mutex> lock(g_anchorLock);
        saved = g_anchor;
        g_anchor = {};
    }
    g_awaitingLayout.store(nullptr, std::memory_order_relaxed);
    g_activeFlyout.store(nullptr, std::memory_order_relaxed);

    if (!saved.active || !saved.hwnd || !IsWindow(saved.hwnd)) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(saved.hwnd, &pid);
    if (pid != saved.pid) {
        return;
    }

    // Queue asynchronously so unload/toggle never blocks when ShellExperienceHost is suspended.
    constexpr UINT kRestoreFlags =
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS;
    t_reentrant = true;
    if (g_origSetWinPos) {
        g_origSetWinPos(saved.hwnd, nullptr, saved.nativeOrigin.x, saved.nativeOrigin.y, 0, 0,
                        kRestoreFlags);
    } else {
        SetWindowPos(saved.hwnd, nullptr, saved.nativeOrigin.x, saved.nativeOrigin.y, 0, 0,
                     kRestoreFlags);
    }
    t_reentrant = false;
}

BOOL WINAPI HookSetWindowPos(HWND hwnd,
                             HWND insertAfter,
                             int x,
                             int y,
                             int cx,
                             int cy,
                             UINT flags) {
    if (!t_reentrant && Enabled() && hwnd &&
        (hwnd == g_awaitingLayout.load(std::memory_order_relaxed) ||
         hwnd == g_activeFlyout.load(std::memory_order_relaxed)) &&
        ((flags & (SWP_NOSIZE | SWP_NOMOVE)) != (SWP_NOSIZE | SWP_NOMOVE))) {
        RECT cur{};
        bool haveCur = GetWindowRect(hwnd, &cur) != FALSE;
        int effX = (flags & SWP_NOMOVE) ? (haveCur ? cur.left : x) : x;
        int effY = (flags & SWP_NOMOVE) ? (haveCur ? cur.top : y) : y;
        int effW = ((flags & SWP_NOSIZE) && cx <= 0) ? (haveCur ? cur.right - cur.left : 0) : cx;
        int effH = ((flags & SWP_NOSIZE) && cy <= 0) ? (haveCur ? cur.bottom - cur.top : 0) : cy;

        if (effW > 1 && effH > 1 && MatchesActionCenterCoreWindow(hwnd)) {
            g_awaitingLayout.store(nullptr, std::memory_order_relaxed);
            auto clip = QueryVisibleClipBox(hwnd);
            if (auto target = TargetOriginForFlyout(hwnd, effX, effY, effW, effH, clip)) {
                SnapshotNativeOrigin(hwnd, effX, effY);
                flags &= ~SWP_NOMOVE;
                x = target->x;
                y = target->y;
            }
        }
    }
    return g_origSetWinPos(hwnd, insertAfter, x, y, cx, cy, flags);
}

int WINAPI HookSetWindowRgn(HWND hwnd, HRGN hrgn, BOOL redraw) {
    // Windows assumes ownership of hrgn after a successful call, so read bounds beforehand.
    if (!t_reentrant && Enabled() && hrgn && MatchesActionCenterCoreWindow(hwnd)) {
        RECT box{};
        int boxType = GetRgnBox(hrgn, &box);
        if (boxType != ERROR && boxType != NULLREGION && box.right - box.left > 1 &&
            box.bottom - box.top > 1) {
            AlignFlyoutToTopCenter(hwnd, box);
        }
    }
    return g_origSetWinRgn(hwnd, hrgn, redraw);
}

HRESULT WINAPI HookDwmSetWindowAttribute(HWND hwnd,
                                         DWORD attr,
                                         LPCVOID data,
                                         DWORD size) {
    if (!t_reentrant && Enabled() && attr == DWMWA_CLOAK && data && size == sizeof(BOOL) &&
        !*static_cast<const BOOL*>(data) && MatchesActionCenterCoreWindow(hwnd)) {
        RECT wr{};
        if (GetWindowRect(hwnd, &wr)) {
            if (wr.right - wr.left <= 1 || wr.bottom - wr.top <= 1) {
                g_awaitingLayout.store(hwnd, std::memory_order_relaxed);
            } else {
                g_awaitingLayout.store(nullptr, std::memory_order_relaxed);
                AlignFlyoutToTopCenter(hwnd, QueryVisibleClipBox(hwnd));
            }
        }
    }
    return g_origDwmSetAttr(hwnd, attr, data, size);
}

void InstallHooks() {
    if (HMODULE dwmapi = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        if (auto pFn = reinterpret_cast<DwmAttrFn>(GetProcAddress(dwmapi, "DwmSetWindowAttribute"))) {
            WindhawkUtils::SetFunctionHook(pFn, HookDwmSetWindowAttribute, &g_origDwmSetAttr);
        }
    }
    WindhawkUtils::SetFunctionHook(SetWindowPos, HookSetWindowPos, &g_origSetWinPos);
    WindhawkUtils::SetFunctionHook(SetWindowRgn, HookSetWindowRgn, &g_origSetWinRgn);
}

}  // namespace NotificationCenterPositioner

// ============================================================================
// Windhawk Entry Points
// ============================================================================

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;
std::atomic<bool> g_shellStarted{false};

void TryStartShellComponents() {
    if (g_unloading || g_shellStarted.exchange(true, std::memory_order_acq_rel)) {
        return;
    }
    TopBar::ApplyNativeTopAndSmallSettings();
    TopBar::EnsureApplied();
    BottomDock::Start();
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
    bool isShellTrayClass = lpClassName && !IS_INTRESOURCE(lpClassName) &&
                            _wcsicmp(lpClassName, L"Shell_TrayWnd") == 0;
    // Set shell flag BEFORE creating Shell_TrayWnd so initial TaskbarLocation/TaskbarSize reads
    // already see our in-memory overrides on boot / Explorer restart.
    if (isShellTrayClass && !g_unloading) {
        TopBar::g_isShellProcess.store(true, std::memory_order_relaxed);
    }
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y,
                                         nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
    if (hwnd && isShellTrayClass && !g_unloading) {
        g_cachedTaskbarWnd.store(hwnd, std::memory_order_relaxed);
        if (!g_shellStarted.load(std::memory_order_relaxed)) {
            TryStartShellComponents();
        }
    }
    return hwnd;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Wh_ModInit v%s", WH_MOD_VERSION);
    LoadSettings();

    WCHAR modulePath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, modulePath, ARRAYSIZE(modulePath));
    PCWSTR exeName = PathFindFileNameW(modulePath);

    if (_wcsicmp(exeName, L"StartMenuExperienceHost.exe") == 0) {
        g_target = ProcessTarget::StartMenuExperienceHost;
        HMODULE winrtMod = GetModuleHandleW(L"api-ms-win-core-winrt-l1-1-0.dll");
        auto pRoGetActivationFactory = reinterpret_cast<StartMenuPositioner::RoGetActivationFactory_t>(
            GetProcAddress(winrtMod, "RoGetActivationFactory"));
        if (!pRoGetActivationFactory ||
            !WindhawkUtils::SetFunctionHook(
                pRoGetActivationFactory, StartMenuPositioner::RoGetActivationFactory_Hook,
                &StartMenuPositioner::RoGetActivationFactory_Original)) {
            return FALSE;
        }
        return TRUE;
    }

    if (_wcsicmp(exeName, L"ShellExperienceHost.exe") == 0 ||
        _wcsicmp(exeName, L"ShellHost.exe") == 0) {
        g_target = ProcessTarget::FlyoutHost;
        TopBar::HookRegGetValueW();
        return TRUE;
    }

    g_target = ProcessTarget::Explorer;
    TopBar::ResolveTaskbarDllSymbols();
    TopBar::TryHookSmallTaskbarSizeModules(false);
    TopBar::HookLoadLibraryExWForSizeModules();
    TopBar::HookRegGetValueW();
    NotificationCenterPositioner::InstallHooks();
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        auto pSetWca = reinterpret_cast<TopBar::SetWca_t>(
            GetProcAddress(user32, "SetWindowCompositionAttribute"));
        if (pSetWca) {
            TopBar::g_pSetWca = pSetWca;
            WindhawkUtils::SetFunctionHook(pSetWca, TopBar::SetWindowCompositionAttribute_Hook,
                                           &TopBar::g_SetWca_Original);
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_target == ProcessTarget::StartMenuExperienceHost) {
        if (HWND hCore = StartMenuPositioner::GetCoreWnd()) {
            RunFromWindowThread(
                hCore, [](void*) { StartMenuPositioner::InitUI(); }, nullptr);
        }
    } else if (g_target == ProcessTarget::Explorer) {
        // Only run TopBar + BottomDock + WH_KEYBOARD_LL in the shell explorer.exe that owns
        // Shell_TrayWnd (never in separate-process folder windows or explorer.exe <path>!).
        // If Shell_TrayWnd doesn't exist yet at boot, CreateWindowExW_Hook triggers startup.
        if (FindCurrentProcessTaskbarWnd()) {
            TryStartShellComponents();
        }
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    if (g_target == ProcessTarget::StartMenuExperienceHost) {
        if (HWND hCore = StartMenuPositioner::GetCoreWnd()) {
            RunFromWindowThread(
                hCore,
                [](void*) {
                    StartMenuPositioner::ApplyBottomPosition();
                    StartMenuPositioner::UnregisterCallbacksOnUiThread();
                },
                nullptr);
        }
    } else if (g_target == ProcessTarget::Explorer) {
        BottomDock::Stop();
        NotificationCenterPositioner::RestoreAsync();
        if (HWND hTray = FindCurrentProcessTaskbarWnd()) {
            RunFromWindowThread(hTray, TopBar::RestoreTopBarOnUiThread, nullptr);
        }
        TopBar::RestoreNativeTopAndSmallSettings();
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Wh_ModUninit");
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_target == ProcessTarget::Explorer &&
        TopBar::g_isShellProcess.load(std::memory_order_relaxed)) {
        if (!g_centerNotifAtomic.load(std::memory_order_relaxed)) {
            NotificationCenterPositioner::RestoreAsync();
        }
        if (HWND hDock = BottomDock::g_dockHwndAtomic.load(std::memory_order_acquire)) {
            PostMessageW(hDock, BottomDock::kMsgSettingsChanged, 0, 0);
        } else {
            TopBar::EnsureApplied();
        }
    }
}
